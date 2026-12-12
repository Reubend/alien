# [Alien pure view (python) | 82 fns, 0 structs | 0 effectful]
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
class AlienError(RuntimeError): pass
def raise_err(message): raise AlienError(message)
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)
def al_bool(x): return True if x else None  # Alien predicates return True or None (nil)
def al_num_eq(a, b): return type(a) is type(b) and type(a) in (int, float) and a == b  # =: strict numeric equality (bool != int, int != float)
def al_eq(a, b):  # eq: identity (integers by value; bool != int, int != float); returns True or None
    if a is b: return True
    if (a is None or a is False) and (b is None or b is False): return True
    return True if (type(a) is int and type(b) is int and a == b) else None
def al_equal(a, b):  # equal: structural (bool != int, int != float, NaN != NaN, type-exact dict keys); returns True or None
    if (a is None or a is False) and (b is None or b is False): return True
    if type(a) is not type(b): return None
    if type(a) is float: return True if a == b else None
    if isinstance(a, (list, tuple)): return True if len(a) == len(b) and all(al_equal(x, y) is True for x, y in zip(a, b)) else None
    if isinstance(a, dict):
        if len(a) != len(b): return None
        bm = {(type(bk), bk): (bk, bv) for bk, bv in b.items()}
        for k, v in a.items():
            hit = bm.get((type(k), k))
            if hit is None or al_equal(k, hit[0]) is not True or al_equal(v, hit[1]) is not True: return None
        return True
    if hasattr(a, "__dataclass_fields__"): return True if all(al_equal(getattr(a, f), getattr(b, f)) is True for f in a.__dataclass_fields__) else None
    return True if (a is b or a == b) else None
def al_div(a, b):  # integers: floored division; floats: IEEE 754 division; mixing int and float is an error
    if type(a) is int and type(b) is int: return a // b
    if type(a) is float and type(b) is float:
        if b == 0.0:
            if a == 0.0 or a != a: return float("nan")
            return float("-inf") if ((a < 0.0) != (str(b) == "-0.0")) else float("inf")
        return a / b
    raise TypeError("Cannot mix integer and float operands")
def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
    if v is None: return None
    return v.encode("utf-8", "surrogateescape")[i] if isinstance(v, str) else v[i]
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Pack a major.minor.patch Apple version tuple into LC_BUILD_VERSION u32 format.
def xa_macho_pack_ver(major, minor, patch):
    return (al_wrap(((major & 65535) << 16)) | (al_wrap(((minor & 255) << 8)) | (patch & 255)))

# Align a non-negative byte offset up to a power-of-two boundary.
def xa_macho_align_up(n, align):
    rem = (n & al_wrap((align - 1)))
    if al_num_eq(rem, 0):
        return n
    else:
        return al_wrap((n + al_wrap((align - rem))))

# Map an Apple OS string ("darwin", "ios", "ios-sim") to its Mach-O LC_BUILD_VERSION platform id.
def xa_macho_platform_id(os):
    if al_equal(os, "darwin"):
        return 1
    elif al_equal(os, "ios"):
        return 2
    elif al_equal(os, "ios-sim"):
        return 7
    else:
        raise RuntimeError(("xa-obj-macho-emit: unsupported Apple OS: " + str(os)))

# Return the default LC_BUILD_VERSION minos value for an Apple OS (14.0.0 macOS, 17.0.0 iOS/iOS-sim).
def xa_macho_default_minos(os):
    if al_equal(os, "darwin"):
        return xa_macho_pack_ver(14, 0, 0)
    else:
        return xa_macho_pack_ver(17, 0, 0)

# Map an ObjBundle section symbol (text, data, bss) to its 1-based Mach-O section ordinal.
def xa_macho_sec_ord(sec):
    if al_eq(sec, sym("text")):
        return 1
    elif al_eq(sec, sym("data")):
        return 2
    elif al_eq(sec, sym("bss")):
        return 3
    else:
        raise RuntimeError(("xa-obj-macho-emit: invalid section: " + str(sec)))

# Return the segment-relative virtual address base of a 1-based Mach-O section ordinal.
def xa_macho_sec_base(ord, data_addr, bss_addr):
    if al_num_eq(ord, 1):
        return 0
    elif al_num_eq(ord, 2):
        return data_addr
    elif al_num_eq(ord, 3):
        return bss_addr
    else:
        raise RuntimeError(("xa-obj-macho-emit: invalid section ordinal: " + str(ord)))

# Push a single unsigned byte onto a reversed byte accumulator.
def xa_macho_push_u8(v, acc):
    return cons((v & 255), acc)

# Push a 16-bit little-endian integer onto a reversed byte accumulator.
def xa_macho_push_u16(v, acc):
    return cons(((v >> 8) & 255), cons((v & 255), acc))

# Push a 32-bit little-endian integer onto a reversed byte accumulator.
def xa_macho_push_u32(v, acc):
    return cons(((v >> 24) & 255), cons(((v >> 16) & 255), cons(((v >> 8) & 255), cons((v & 255), acc))))

# Push a 64-bit little-endian integer onto a reversed byte accumulator (handles negative values via two's complement).
def xa_macho_push_u64(v, acc):
    lo = (v & 4294967295)
    hi = ((v >> 32) & 4294967295)
    return xa_macho_push_u32(hi, xa_macho_push_u32(lo, acc))

# Push `cnt` zero bytes onto a reversed byte accumulator.
def xa_macho_push_zeros(cnt, acc):
    if (cnt <= 0):
        return acc
    else:
        return xa_macho_push_zeros(al_wrap((cnt - 1)), cons(0, acc))

# Push ASCII characters of string `s` onto a reversed byte accumulator starting at index `i`.
def xa_macho_push_str_loop(s, i, n, acc):
    if (i >= n):
        return acc
    else:
        return xa_macho_push_str_loop(s, al_wrap((i + 1)), n, cons((al_at(s, i) & 255), acc))

# Push a fixed-width NUL-padded ASCII field (e.g. 16-byte segname/sectname) onto a reversed byte accumulator.
def xa_macho_push_fixed_str(s, width, acc):
    n = al_len(s)
    take = (width if (n > width) else n)
    a1 = xa_macho_push_str_loop(s, 0, take, acc)
    return xa_macho_push_zeros(al_wrap((width - take)), a1)

# Convert a vector of byte integers into a plain list of byte integers.
def xa_macho_vec_to_list_loop(v, i, n, acc):
    if (i >= n):
        return reverse(acc)
    else:
        return xa_macho_vec_to_list_loop(v, al_wrap((i + 1)), n, cons((al_vec_ref(v, i) & 255), acc))

# Close a reversed block of small byte strings into one string pushed onto the reversed done list (no-op when empty).
def xa_macho_close_blk(blk, done):
    if (blk is None):
        return done
    else:
        return cons(bytes_concat(reverse(blk)), done)

# Join a reversed list of finished chunk strings into one flat string ("" when empty).
def xa_macho_join_done(done):
    if (done is None):
        return ""
    else:
        return bytes_concat(reverse(done))

# Convert a byte-integer list into a flat string, packing 4 bytes per chunk and closing a 4 KiB block every 1024 chunks
# so the transient garbage stays bounded and only flat strings stay live (avoids OOM on multi-MB sections).
def xa_macho_blist_str_loop(bs, blk, nblk, done):
    if (bs is None):
        return xa_macho_join_done(xa_macho_close_blk(blk, done))
    elif (nblk >= 1024):
        return xa_macho_blist_str_loop(bs, None, 0, xa_macho_close_blk(blk, done))
    elif ((not (tail(bs) is None)) and
        (not (tail(tail(bs)) is None)) and
        (not (tail(tail(tail(bs))) is None))):
        w = ((head(bs) & 255) | (al_wrap(((head(tail(bs)) & 255) << 8)) | (al_wrap(((head(tail(tail(bs))) & 255) << 16)) | al_wrap(((head(tail(tail(tail(bs)))) & 255) << 24)))))
        return xa_macho_blist_str_loop(tail(tail(tail(tail(bs)))), cons(bytes_u32(w), blk), al_wrap((nblk + 1)), done)
    else:
        return xa_macho_blist_str_loop(tail(bs), cons(bytes_byte((head(bs) & 255)), blk), al_wrap((nblk + 1)), done)

# Convert raw section bytes (list of ints, vector of ints, or string) into a flat string.
def xa_macho_bytes_str(bs):
    if (bs is None):
        return ""
    elif stringp(bs):
        return bs
    elif vecp(bs):
        return xa_macho_blist_str_loop(xa_macho_vec_to_list_loop(bs, 0, al_len(bs), None), None, 0, None)
    elif pairp(bs):
        return xa_macho_blist_str_loop(bs, None, 0, None)
    else:
        raise RuntimeError("xa-obj-macho-emit: section bytes must be list, vec, or string")

# Return a string of n zero bytes (n is a small alignment pad).
def xa_macho_zeros_str(n):
    return xa_macho_blist_str_loop(xa_macho_push_zeros(n, None), None, 0, None)

# Return the 8-byte little-endian encoding of a 64-bit value (two's complement for negative addends).
def xa_macho_u64_str(v):
    if ((v >= -1152921504606846976) and (v <= 1152921504606846975)):
        return bytes_u64(v)
    else:
        u = ((v + 18446744073709551616) if (v < 0) else v)
        lo = (u % 4294967296)
        hi = (al_div((u - lo), 4294967296) % 4294967296)
        return bytes_concat([bytes_u32(lo), bytes_u32(hi)])

# Apply each ascending .data relocation patch to an already flat payload, copying only the gaps and addends.
# local
def xa_macho_patch_data_str(s, pos, pats, acc):
    if (pats is None):
        if (acc is None):
            return s
        else:
            return bytes_concat(reverse(cons(al_sub(s, pos, al_len(s)), acc)))
    else:
        p = head(pats)
        off = head(p)
        if (off < pos):
            raise RuntimeError(("xa-obj-macho-emit: overlapping .data relocations at offset " + str(off)))
        else:
            return xa_macho_patch_data_str(s, al_wrap((off + 8)), tail(pats), cons(xa_macho_u64_str(tail(p)), cons(al_sub(s, pos, off), acc)))

# Deduplicate and sort a list of strings in ascending lexicographic order (insertion/merge helper).
def xa_macho_dedup_strs_loop(xs, seen, acc):
    if (xs is None):
        return reverse(acc)
    else:
        s = head(xs)
        if (s in seen):
            return xa_macho_dedup_strs_loop(tail(xs), seen, acc)
        else:
            return xa_macho_dedup_strs_loop(tail(xs), map_put(seen, s, True), cons(s, acc))

# Merge two sorted string lists in ascending order.
def xa_macho_merge_strs(a, b, acc):
    if (a is None):
        return xa_append_fast(reverse(acc), b)
    elif (b is None):
        return xa_append_fast(reverse(acc), a)
    elif (xa_str_cmp(head(a), head(b)) <= 0):
        return xa_macho_merge_strs(tail(a), b, cons(head(a), acc))
    else:
        return xa_macho_merge_strs(a, tail(b), cons(head(b), acc))

# Pairwise bottom-up merge pass over a list of sorted string runs.
def xa_macho_merge_str_runs(runs, acc):
    if (runs is None):
        return reverse(acc)
    elif (tail(runs) is None):
        return reverse(cons(head(runs), acc))
    else:
        return xa_macho_merge_str_runs(tail(tail(runs)), cons(xa_macho_merge_strs(head(runs), head(tail(runs)), None), acc))

# Wrap each element in a singleton run for bottom-up merge sort.
def xa_macho_wrap_runs(xs, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xa_macho_wrap_runs(tail(xs), cons([head(xs)], acc))

# Bottom-up merge-sort driver for string runs.
def xa_macho_sort_str_runs(runs):
    if (runs is None):
        return None
    elif (tail(runs) is None):
        return head(runs)
    else:
        return xa_macho_sort_str_runs(xa_macho_merge_str_runs(runs, None))

# Sort and deduplicate a list of symbol name strings deterministically.
def xa_macho_sort_dedup_strs(xs):
    return xa_macho_sort_str_runs(xa_macho_wrap_runs(xa_macho_dedup_strs_loop(xs, {}, None), None))

# Compare two Mach-O relocation pairs (addr . word1) for strict descending r_address order.
# When addresses match, preserve original relative order (so ADDEND precedes PAGE21/PAGEOFF12).
def xa_macho_merge_relocs(a, b, acc):
    if (a is None):
        return xa_append_fast(reverse(acc), b)
    elif (b is None):
        return xa_append_fast(reverse(acc), a)
    elif (head(head(a)) >= head(head(b))):
        return xa_macho_merge_relocs(tail(a), b, cons(head(a), acc))
    else:
        return xa_macho_merge_relocs(a, tail(b), cons(head(b), acc))

# Pairwise bottom-up merge pass over sorted relocation runs.
def xa_macho_merge_reloc_runs(runs, acc):
    if (runs is None):
        return reverse(acc)
    elif (tail(runs) is None):
        return reverse(cons(head(runs), acc))
    else:
        return xa_macho_merge_reloc_runs(tail(tail(runs)), cons(xa_macho_merge_relocs(head(runs), head(tail(runs)), None), acc))

# Bottom-up merge-sort driver for relocation runs.
def xa_macho_sort_reloc_runs(runs):
    if (runs is None):
        return None
    elif (tail(runs) is None):
        return head(runs)
    else:
        return xa_macho_sort_reloc_runs(xa_macho_merge_reloc_runs(runs, None))

# Return true when relocation pairs (r_address . r_word1) are already in non-increasing r_address order.
def xa_macho_relocs_desc_p(xs, prev_k):
    if (xs is None):
        return True
    elif (head(head(xs)) > prev_k):
        return None
    else:
        return xa_macho_relocs_desc_p(tail(xs), head(head(xs)))

# Take all leading relocation entries whose r_address equals k, preserving their original relative order.
def xa_macho_take_eq_relocs(xs, k, acc):
    if ((not (xs is None)) and al_num_eq(head(head(xs)), k)):
        return xa_macho_take_eq_relocs(tail(xs), k, cons(head(xs), acc))
    else:
        return cons(reverse(acc), xs)

# Split relocation entries into maximal stable descending runs (one linear pass on ascending compiler output).
def xa_macho_reloc_runs_loop(xs, prev_k, cur_run, runs):
    if (xs is None):
        return reverse((runs if (cur_run is None) else cons(cur_run, runs)))
    else:
        k = head(head(xs))
        gr = xa_macho_take_eq_relocs(xs, k, None)
        grp = head(gr)
        rest = tail(gr)
        if (cur_run is None):
            return xa_macho_reloc_runs_loop(rest, k, grp, runs)
        elif (k > prev_k):
            return xa_macho_reloc_runs_loop(rest, k, xa_append_fast(grp, cur_run), runs)
        else:
            return xa_macho_reloc_runs_loop(rest, k, grp, cons(cur_run, runs))

# Sort relocation entries (list of (r_address . r_word1)) in descending r_address order,
# preserving ADDEND-before-target ordering at identical r_address.
def xa_macho_sort_relocs_desc(rels):
    if ((rels is None) or (tail(rels) is None)):
        return rels
    elif al_truthy(xa_macho_relocs_desc_p(tail(rels), head(head(rels)))):
        return rels
    else:
        return xa_macho_sort_reloc_runs(xa_macho_reloc_runs_loop(rels, 0, None, None))

# Merge two ascending integer lists, dropping duplicates.
def xa_macho_merge_ints_asc(a, b, acc):
    if (a is None):
        return xa_append_fast(reverse(acc), b)
    elif (b is None):
        return xa_append_fast(reverse(acc), a)
    elif (head(a) < head(b)):
        return xa_macho_merge_ints_asc(tail(a), b, cons(head(a), acc))
    elif (head(a) > head(b)):
        return xa_macho_merge_ints_asc(a, tail(b), cons(head(b), acc))
    else:
        return xa_macho_merge_ints_asc(tail(a), tail(b), cons(head(a), acc))

# Pairwise bottom-up merge pass over ascending integer runs.
def xa_macho_merge_int_runs(runs, acc):
    if (runs is None):
        return reverse(acc)
    elif (tail(runs) is None):
        return reverse(cons(head(runs), acc))
    else:
        return xa_macho_merge_int_runs(tail(tail(runs)), cons(xa_macho_merge_ints_asc(head(runs), head(tail(runs)), None), acc))

# Bottom-up merge-sort driver for ascending deduplicated integer lists.
def xa_macho_sort_int_runs(runs):
    if (runs is None):
        return None
    elif (tail(runs) is None):
        return head(runs)
    else:
        return xa_macho_sort_int_runs(xa_macho_merge_int_runs(runs, None))

# Sort and deduplicate a list of non-negative integers in strictly ascending order.
def xa_macho_sort_ints_asc(xs):
    return xa_macho_sort_int_runs(xa_macho_wrap_runs(xs, None))

# Merge two lists of (lo . hi) span pairs sorted ascending by lo.
def xa_macho_merge_spans_asc(a, b, acc):
    if (a is None):
        return xa_append_fast(reverse(acc), b)
    elif (b is None):
        return xa_append_fast(reverse(acc), a)
    elif (head(head(a)) <= head(head(b))):
        return xa_macho_merge_spans_asc(tail(a), b, cons(head(a), acc))
    else:
        return xa_macho_merge_spans_asc(a, tail(b), cons(head(b), acc))

# Pairwise bottom-up merge pass over sorted span runs.
def xa_macho_merge_span_runs(runs, acc):
    if (runs is None):
        return reverse(acc)
    elif (tail(runs) is None):
        return reverse(cons(head(runs), acc))
    else:
        return xa_macho_merge_span_runs(tail(tail(runs)), cons(xa_macho_merge_spans_asc(head(runs), head(tail(runs)), None), acc))

# Bottom-up merge-sort driver for span runs.
def xa_macho_sort_span_runs(runs):
    if (runs is None):
        return None
    elif (tail(runs) is None):
        return head(runs)
    else:
        return xa_macho_sort_span_runs(xa_macho_merge_span_runs(runs, None))

# Sort (lo . hi) span pairs in ascending order of lo.
def xa_macho_sort_spans_asc(xs):
    return xa_macho_sort_span_runs(xa_macho_wrap_runs(xs, None))

# Read a little-endian unsigned 32-bit word from flat byte string s at offset off.
def xa_macho_u32_at(s, off):
    return ((al_at(s, off) & 255) | (al_wrap(((al_at(s, al_wrap((off + 1))) & 255) << 8)) | (al_wrap(((al_at(s, al_wrap((off + 2))) & 255) << 16)) | al_wrap(((al_at(s, al_wrap((off + 3))) & 255) << 24)))))

# Sign-extend an unsigned bitfield v given sign-bit = 2^(bits-1) and mod-val = 2^bits.
def xa_macho_sext(v, sign_bit, mod_val):
    if (v >= sign_bit):
        return al_wrap((v - mod_val))
    else:
        return v

# Return true if AArch64 instruction word w cannot fall through (zero pad, RET, B, BR, BRK).
def xa_macho_a64_term_p(w):
    return (
        al_bool(al_num_eq(w, 0)) or
        (
            al_bool(al_num_eq((w & 4294966303), 3596550144)) or
            (
                al_bool(al_num_eq((w & 4227858432), 335544320)) or
                (
                    al_bool(al_num_eq((w & 4294966303), 3592355840)) or
                    al_bool(al_num_eq((w & 4292870175), 3558866944))
                )
            )
        )
    )

# Binary search loop for exact integer x in strictly ascending i64-vec v over inclusive [lo, hi].
def xa_macho_i64v_has_loop(v, x, lo, hi):
    if (lo > hi):
        return None
    else:
        mid = (al_wrap((lo + hi)) >> 1)
        mv = al_vec_ref(v, mid)
        if al_num_eq(mv, x):
            return True
        elif (mv < x):
            return xa_macho_i64v_has_loop(v, x, al_wrap((mid + 1)), hi)
        else:
            return xa_macho_i64v_has_loop(v, x, lo, al_wrap((mid - 1)))

# Return true if strictly ascending i64-vec v contains integer x.
def xa_macho_i64v_has_p(v, x):
    n = al_len(v)
    if (n <= 0):
        return None
    else:
        return xa_macho_i64v_has_loop(v, x, 0, al_wrap((n - 1)))

# Binary search loop for the largest element <= x in strictly ascending i64-vec v, or best if none.
def xa_macho_i64v_floor_loop(v, x, lo, hi, best):
    if (lo > hi):
        return best
    else:
        mid = (al_wrap((lo + hi)) >> 1)
        mv = al_vec_ref(v, mid)
        if (mv <= x):
            return xa_macho_i64v_floor_loop(v, x, al_wrap((mid + 1)), hi, mv)
        else:
            return xa_macho_i64v_floor_loop(v, x, lo, al_wrap((mid - 1)), best)

# Return the largest element <= x in strictly ascending i64-vec v, or -1 if v is empty or all elements > x.
def xa_macho_i64v_floor(v, x):
    n = al_len(v)
    if (n <= 0):
        return -1
    else:
        return xa_macho_i64v_floor_loop(v, x, 0, al_wrap((n - 1)), -1)

# Collect all explicit .text relocation byte offsets into a list.
def xa_macho_collect_trel_offs(trelocs, acc):
    if (trelocs is None):
        return acc
    else:
        return xa_macho_collect_trel_offs(tail(trelocs), cons(xa_obj_tr_off(head(trelocs)), acc))

# Advance sorted ascending integer list xs past any elements strictly less than pos.
def xa_macho_adv_ints(xs, pos):
    if (pairp(xs) and (head(xs) < pos)):
        return xa_macho_adv_ints(tail(xs), pos)
    else:
        return xs

# Collect offsets in [0, text-sz) for all text-section symbols in defs.
def xa_macho_collect_text_cands(defs, text_sz, acc):
    if (defs is None):
        return acc
    else:
        d = head(defs)
        sec = xa_obj_sym_sec(d)
        off = xa_obj_sym_off(d)
        if (al_eq(sec, sym("text")) and (off >= 0) and (off < text_sz)):
            return xa_macho_collect_text_cands(tail(defs), text_sz, cons(off, acc))
        else:
            return xa_macho_collect_text_cands(tail(defs), text_sz, acc)

# Record a non-relocatable branch span [min(pos,tgt), max(pos,tgt)] when it crosses [cur-start, cur-next).
def xa_macho_add_span(pos, tgt, cur_start, cur_next, spans):
    lo = (pos if (pos < tgt) else tgt)
    hi = (pos if (pos > tgt) else tgt)
    if ((lo < hi) and ((lo < cur_start) or (hi >= cur_next))):
        if (pairp(spans) and (head(head(spans)) <= lo) and (hi <= tail(head(spans)))):
            return spans
        else:
            return cons(cons(lo, hi), spans)
    else:
        return spans

# Decode a non-relocated AArch64 instruction at pos without allocating and record any cross-candidate merge span.
def xa_macho_scan_word_span(w, pos, end, cur_start, cur_next, cands_vec, spans):
    op6 = (w & 4227858432)
    if (al_num_eq(op6, 335544320) or al_num_eq(op6, 2483027968)):
        tgt = al_wrap((pos + al_wrap((xa_macho_sext((w & 67108863), 33554432, 67108864) * 4))))
        if ((tgt >= 0) and (tgt < end) and (not al_truthy(xa_macho_i64v_has_p(cands_vec, tgt)))):
            return xa_macho_add_span(pos, tgt, cur_start, cur_next, spans)
        else:
            return spans
    elif (al_num_eq((w & 4278190080), 1409286144) or
        al_num_eq((w & 2113929216), 872415232) or
        al_num_eq((w & 989855744), 402653184)):
        tgt = al_wrap((pos + al_wrap((xa_macho_sext(((w >> 5) & 524287), 262144, 524288) * 4))))
        if ((tgt >= 0) and (tgt < end)):
            return xa_macho_add_span(pos, tgt, cur_start, cur_next, spans)
        else:
            return spans
    elif al_num_eq((w & 2113929216), 905969664):
        tgt = al_wrap((pos + al_wrap((xa_macho_sext(((w >> 5) & 16383), 8192, 16384) * 4))))
        if ((tgt >= 0) and (tgt < end)):
            return xa_macho_add_span(pos, tgt, cur_start, cur_next, spans)
        else:
            return spans
    elif al_num_eq((w & 2667577344), 268435456):
        imm21 = (al_wrap((((w >> 5) & 524287) << 2)) | ((w >> 29) & 3))
        tgt = al_wrap((pos + xa_macho_sext(imm21, 1048576, 2097152)))
        if ((tgt >= 0) and (tgt < end)):
            return xa_macho_add_span(pos, tgt, cur_start, cur_next, spans)
        else:
            return spans
    else:
        return spans

# Scan __TEXT,__text in Pass 1 to collect fall-through and cross-candidate non-relocatable merge spans.
def xa_macho_scan_spans(s, pos, end, rem_cands, cur_start, cur_next, rem_trels, cands_vec, prev_w, spans):
    if (al_wrap((pos + 4)) > end):
        return spans
    else:
        hit_cand = (pairp(rem_cands) and al_bool(al_num_eq(pos, head(rem_cands))))
        spans0 = (
            cons(cons(al_wrap((pos - 4)), pos), spans)
            if (al_truthy(hit_cand) and (pos > 0) and (not al_truthy(xa_macho_a64_term_p(prev_w))))
            else spans
        )
        cur_start1 = (head(rem_cands) if al_truthy(hit_cand) else cur_start)
        rem1 = (tail(rem_cands) if al_truthy(hit_cand) else rem_cands)
        cur_next1 = ((head(rem1) if pairp(rem1) else end) if al_truthy(hit_cand) else cur_next)
        rem_tr1 = xa_macho_adv_ints(rem_trels, pos)
        has_trel = (pairp(rem_tr1) and al_bool(al_num_eq(head(rem_tr1), pos)))
        rem_tr2 = (tail(rem_tr1) if al_truthy(has_trel) else rem_tr1)
        w = xa_macho_u32_at(s, pos)
        spans1 = (
            spans0
            if al_truthy(has_trel)
            else xa_macho_scan_word_span(w, pos, end, cur_start1, cur_next1, cands_vec, spans0)
        )
        return xa_macho_scan_spans(s, al_wrap((pos + 4)), end, rem1, cur_start1, cur_next1, rem_tr2, cands_vec, w, spans1)

# Advance sorted spans whose lo < c and return (remaining-spans . updated-max-hi).
def xa_macho_adv_spans(spans, c, max_hi):
    if (pairp(spans) and (head(head(spans)) < c)):
        hi = tail(head(spans))
        return xa_macho_adv_spans(tail(spans), c, (hi if (hi > max_hi) else max_hi))
    else:
        return cons(spans, max_hi)

# Sweep sorted candidate offsets against sorted merge spans to produce ascending atom root offsets.
def xa_macho_sweep_roots(cands, spans, max_hi, roots_acc):
    if (cands is None):
        return reverse(roots_acc)
    else:
        c = head(cands)
        adv = xa_macho_adv_spans(spans, c, max_hi)
        sp1 = head(adv)
        mh1 = tail(adv)
        if (al_num_eq(c, 0) or (c > mh1)):
            return xa_macho_sweep_roots(tail(cands), sp1, mh1, cons(c, roots_acc))
        else:
            return xa_macho_sweep_roots(tail(cands), sp1, mh1, roots_acc)

# Decrement root index idx in strictly ascending roots-vec so roots-vec[idx] is the owning root for pos.
def xa_macho_dec_root_idx(roots_vec, idx, pos):
    if ((idx > 0) and (al_vec_ref(roots_vec, idx) > pos)):
        return xa_macho_dec_root_idx(roots_vec, al_wrap((idx - 1)), pos)
    else:
        return idx

# Emit all descending relocations in rem-tr with r_address >= pos into bounded 512-entry string blocks.
def xa_macho_drain_trels_ge(rem_tr, pos, has_eq, n_trel, rblk, rnblk, rdone):
    if ((rem_tr is None) or (head(head(rem_tr)) < pos)):
        return [rem_tr, has_eq, n_trel, rblk, rnblk, rdone]
    elif (rnblk >= 512):
        return xa_macho_drain_trels_ge(rem_tr, pos, has_eq, n_trel, None, 0, xa_macho_close_blk(rblk, rdone))
    else:
        r = head(rem_tr)
        ra = head(r)
        rblk1 = cons(bytes_u32((tail(r) & 4294967295)), cons(bytes_u32((ra & 4294967295)), rblk))
        return xa_macho_drain_trels_ge(tail(rem_tr), pos, (has_eq if al_truthy(has_eq) else al_bool(al_num_eq(ra, pos))), al_wrap((n_trel + 1)), rblk1, al_wrap((rnblk + 1)), rdone)

# Flush an ascending-order text patch block onto the ascending-order done list when non-empty.
# local
def xa_macho_close_tblk(tblk, tdone):
    if (tblk is None):
        return tdone
    else:
        return cons(bytes_concat(tblk), tdone)

# Stream __TEXT,__text backwards in Pass 2 (when >1 atom root), patching cross-atom B/BL words and merging
# BRANCH26 relocations directly with descending trel-base into flat string chunks (zero intermediate reloc/patch lists).
def xa_macho_stream_b26_back(s, pos, end, rem_tr, roots_vec, ridx, cands_vec, off_sym, next_end, tblk, tnblk, tdone, n_trel, rblk, rnblk, rdone):
    if (pos < 0):
        dr = xa_macho_drain_trels_ge(rem_tr, -1, None, n_trel, rblk, rnblk, rdone)
        nt1 = nth(2, dr)
        trel_str = xa_macho_join_done(xa_macho_close_blk(nth(3, dr), nth(5, dr)))
        text_str2 = (
            s
            if al_num_eq(next_end, end)
            else bytes_concat(xa_macho_close_tblk(cons(al_sub(s, 0, next_end), tblk), tdone))
        )
        return [text_str2, nt1, trel_str]
    else:
        dr = xa_macho_drain_trels_ge(rem_tr, pos, None, n_trel, rblk, rnblk, rdone)
        rem_tr1 = nth(0, dr)
        has_trel = nth(1, dr)
        nt1 = nth(2, dr)
        rblk1 = nth(3, dr)
        rnblk1 = nth(4, dr)
        rdone1 = nth(5, dr)
        ridx1 = xa_macho_dec_root_idx(roots_vec, ridx, pos)
        if al_truthy(has_trel):
            return xa_macho_stream_b26_back(s, al_wrap((pos - 4)), end, rem_tr1, roots_vec, ridx1, cands_vec, off_sym, next_end, tblk, tnblk, tdone, nt1, rblk1, rnblk1, rdone1)
        else:
            w = xa_macho_u32_at(s, pos)
            op6 = (w & 4227858432)
            if (al_num_eq(op6, 335544320) or al_num_eq(op6, 2483027968)):
                tgt = al_wrap((pos + al_wrap((xa_macho_sext((w & 67108863), 33554432, 67108864) * 4))))
                if ((tgt >= 0) and (tgt < end) and al_truthy(xa_macho_i64v_has_p(cands_vec, tgt))):
                    src_root = al_vec_ref(roots_vec, ridx1)
                    dst_root = xa_macho_i64v_floor(roots_vec, tgt)
                    if ((dst_root < 0) or al_num_eq(src_root, dst_root)):
                        return xa_macho_stream_b26_back(s, al_wrap((pos - 4)), end, rem_tr1, roots_vec, ridx1, cands_vec, off_sym, next_end, tblk, tnblk, tdone, nt1, rblk1, rnblk1, rdone1)
                    else:
                        sidx = off_sym.get(tgt)
                        w0 = (2483027968 if al_num_eq(op6, 2483027968) else 335544320)
                        w1 = xa_macho_reloc_word1(sidx, 1, 2, 1, 2)
                        tdone1 = (xa_macho_close_tblk(tblk, tdone) if (tnblk >= 1024) else tdone)
                        tblk0 = (None if (tnblk >= 1024) else tblk)
                        tnblk0 = (0 if (tnblk >= 1024) else tnblk)
                        tblk1 = cons(bytes_u32(w0), cons(al_sub(s, al_wrap((pos + 4)), next_end), tblk0))
                        rdone2 = (xa_macho_close_blk(rblk1, rdone1) if (rnblk1 >= 512) else rdone1)
                        rblk0 = (None if (rnblk1 >= 512) else rblk1)
                        rnblk0 = (0 if (rnblk1 >= 512) else rnblk1)
                        rblk2 = cons(bytes_u32((w1 & 4294967295)), cons(bytes_u32((pos & 4294967295)), rblk0))
                        return xa_macho_stream_b26_back(s, al_wrap((pos - 4)), end, rem_tr1, roots_vec, ridx1, cands_vec, off_sym, pos, tblk1, al_wrap((tnblk0 + 1)), tdone1, al_wrap((nt1 + 1)), rblk2, al_wrap((rnblk0 + 1)), rdone2)
                else:
                    return xa_macho_stream_b26_back(s, al_wrap((pos - 4)), end, rem_tr1, roots_vec, ridx1, cands_vec, off_sym, next_end, tblk, tnblk, tdone, nt1, rblk1, rnblk1, rdone1)
            else:
                return xa_macho_stream_b26_back(s, al_wrap((pos - 4)), end, rem_tr1, roots_vec, ridx1, cands_vec, off_sym, next_end, tblk, tnblk, tdone, nt1, rblk1, rnblk1, rdone1)

# Return true if any text-section symbol definition has a non-4-byte-aligned offset.
def xa_macho_has_unaligned_text_p(defs):
    if (defs is None):
        return None
    elif (al_eq(xa_obj_sym_sec(head(defs)), sym("text")) and
        (not al_num_eq((xa_obj_sym_off(head(defs)) & 3), 0))):
        return True
    else:
        return xa_macho_has_unaligned_text_p(tail(defs))

# Analyze __TEXT,__text to compute safe MH_SUBSECTIONS_VIA_SYMBOLS atom roots as flat i64-vecs (zero HAMT churn).
# Fails closed to root 0 only (with no BRANCH26 synthesis) if __text size or any text symbol is not 4-byte aligned.
def xa_macho_analyze_text(text_str, text_sz, locals, globals, trelocs):
    if (text_sz <= 0):
        return cons(list(None), list(None))
    elif ((not al_num_eq((text_sz & 3), 0)) or
        al_truthy(xa_macho_has_unaligned_text_p(locals)) or
        al_truthy(xa_macho_has_unaligned_text_p(globals))):
        return cons(list([0]), list(None))
    else:
        c0 = xa_macho_collect_text_cands(locals, text_sz, xa_macho_collect_text_cands(globals, text_sz, [0]))
        cands = xa_macho_sort_ints_asc(c0)
        cands_vec = list(cands)
        trel_offs = xa_macho_sort_ints_asc(xa_macho_collect_trel_offs(trelocs, None))
        c_next = (head(tail(cands)) if pairp(tail(cands)) else text_sz)
        spans0 = xa_macho_scan_spans(text_str, 0, text_sz, tail(cands), 0, c_next, trel_offs, cands_vec, 0, None)
        spans = xa_macho_sort_spans_asc(spans0)
        roots = xa_macho_sweep_roots(cands, spans, -1, None)
        return cons(list(roots), cands_vec)

# Encode a (section-ordinal, section-offset) pair into a unique non-negative integer key.
def xa_macho_pos_key(ord, off):
    return al_wrap((al_wrap((off << 2)) + ord))

# Scan symbol definitions to record which sections have symbols, whether offset 0 is defined, and global positions.
def xa_macho_scan_sym_defs(defs, is_glob, gpos, has_sym, has_zero):
    if (defs is None):
        return [gpos, has_sym, has_zero]
    else:
        d = head(defs)
        ord = xa_macho_sec_ord(xa_obj_sym_sec(d))
        off = xa_obj_sym_off(d)
        gpos1 = (map_put(gpos, xa_macho_pos_key(ord, off), True) if al_truthy(is_glob) else gpos)
        hs1 = map_put(has_sym, ord, True)
        hz1 = (map_put(has_zero, ord, True) if al_num_eq(off, 0) else has_zero)
        return xa_macho_scan_sym_defs(tail(defs), is_glob, gpos1, hs1, hz1)

# Return true if (ord, off) is an independent atom start under MH_SUBSECTIONS_VIA_SYMBOLS.
def xa_macho_atom_root_p(ord, off, roots_vec, text_sz):
    if al_num_eq(ord, 1):
        if al_num_eq(text_sz, 0):
            return al_bool(al_num_eq(off, 0))
        else:
            return xa_macho_i64v_has_p(roots_vec, off)
    else:
        return al_bool(al_num_eq(off, 0))

# Synthesize offset-0 local anchor symbols for non-empty sections that have symbols only at off > 0.
def xa_macho_add_anchors(ord, idx, data_addr, bss_addr, sec_szs, has_sym, has_zero, need_b26, prim_used, off_sym, syms_acc):
    if (ord > 3):
        return [idx, prim_used, off_sym, syms_acc]
    else:
        sz = xa_macho_sec_size(ord, sec_szs)
        if ((sz > 0) and (ord in has_sym) and (not (ord in has_zero))):
            val = xa_macho_sec_base(ord, data_addr, bss_addr)
            mname = ("l_xa_" + str(idx))
            pk = xa_macho_pos_key(ord, 0)
            os1 = (map_put(off_sym, 0, idx) if (al_truthy(need_b26) and al_num_eq(ord, 1)) else off_sym)
            return xa_macho_add_anchors(al_wrap((ord + 1)), al_wrap((idx + 1)), data_addr, bss_addr, sec_szs, has_sym, has_zero, need_b26, map_put(prim_used, pk, True), os1, cons([mname, 14, ord, 0, val], syms_acc))
        else:
            return xa_macho_add_anchors(al_wrap((ord + 1)), idx, data_addr, bss_addr, sec_szs, has_sym, has_zero, need_b26, prim_used, off_sym, syms_acc)

# Return the byte size of the Mach-O section identified by ordinal (1=.text, 2=.data, 3=.bss).
def xa_macho_sec_size(ord, sec_szs):
    if al_num_eq(ord, 1):
        return nth(0, sec_szs)
    elif al_num_eq(ord, 2):
        return nth(1, sec_szs)
    else:
        return nth(2, sec_szs)

# Build local N_SECT symbol entries, name -> (sym-idx sec-ord off) map, and text offset -> sym-idx map,
# marking non-root or shadowed local symbols with N_ALT_ENTRY (0x0200) for MH_SUBSECTIONS_VIA_SYMBOLS safety.
def xa_macho_build_locals(locals, idx, data_addr, bss_addr, sec_szs, roots_vec, need_b26, gpos, prim_used, off_sym, loc_map, syms_acc):
    if (locals is None):
        return [idx, loc_map, prim_used, off_sym, reverse(syms_acc)]
    else:
        d = head(locals)
        nm = xa_obj_sym_name(d)
        sec = xa_obj_sym_sec(d)
        off = xa_obj_sym_off(d)
        ord = xa_macho_sec_ord(sec)
        sec_sz = xa_macho_sec_size(ord, sec_szs)
        val = al_wrap((xa_macho_sec_base(ord, data_addr, bss_addr) + off))
        mname = ("l_xa_" + str(idx))
        pk = xa_macho_pos_key(ord, off)
        is_prim = (
            (al_bool((not (pk in gpos))) and al_bool((not (pk in prim_used))))
            if al_truthy(xa_macho_atom_root_p(ord, off, roots_vec, nth(0, sec_szs)))
            else None
        )
        ndesc = (0 if al_truthy(is_prim) else 512)
        pu1 = (map_put(prim_used, pk, True) if al_truthy(is_prim) else prim_used)
        os1 = (
            map_put(off_sym, off, idx)
            if (al_truthy(need_b26) and al_num_eq(ord, 1) and (not (off in off_sym)))
            else off_sym
        )
        if ((off < 0) or (off > sec_sz)):
            raise RuntimeError(("xa-obj-macho-emit: local symbol offset out of bounds: " + str(nm)))
        elif (nm in loc_map):
            raise RuntimeError(("xa-obj-macho-emit: duplicate local symbol: " + str(nm)))
        else:
            return xa_macho_build_locals(tail(locals), al_wrap((idx + 1)), data_addr, bss_addr, sec_szs, roots_vec, need_b26, gpos, pu1, os1, map_put(loc_map, nm, [idx, ord, off]), cons([mname, 14, ord, ndesc, val], syms_acc))

# Build external defined N_SECT|N_EXT symbol entries (with leading '_') and reject duplicate global symbols,
# marking non-root or duplicate-offset global symbols with N_ALT_ENTRY (0x0200).
def xa_macho_build_globals(globals, idx, data_addr, bss_addr, sec_szs, roots_vec, need_b26, prim_used, off_sym, glob_seen, syms_acc):
    if (globals is None):
        return [idx, glob_seen, off_sym, reverse(syms_acc)]
    else:
        d = head(globals)
        nm = xa_obj_sym_name(d)
        sec = xa_obj_sym_sec(d)
        off = xa_obj_sym_off(d)
        ord = xa_macho_sec_ord(sec)
        sec_sz = xa_macho_sec_size(ord, sec_szs)
        val = al_wrap((xa_macho_sec_base(ord, data_addr, bss_addr) + off))
        mname = ("_" + nm)
        pk = xa_macho_pos_key(ord, off)
        is_prim = (
            al_bool((not (pk in prim_used)))
            if al_truthy(xa_macho_atom_root_p(ord, off, roots_vec, nth(0, sec_szs)))
            else None
        )
        ndesc = (0 if al_truthy(is_prim) else 512)
        pu1 = (map_put(prim_used, pk, True) if al_truthy(is_prim) else prim_used)
        os1 = (
            map_put(off_sym, off, idx)
            if (al_truthy(need_b26) and al_num_eq(ord, 1) and (al_truthy(is_prim) or (not (off in off_sym))))
            else off_sym
        )
        if ((off < 0) or (off > sec_sz)):
            raise RuntimeError(("xa-obj-macho-emit: global symbol offset out of bounds: " + str(nm)))
        elif (nm in glob_seen):
            raise RuntimeError(("xa-obj-macho-emit: duplicate global symbol: " + str(nm)))
        else:
            return xa_macho_build_globals(tail(globals), al_wrap((idx + 1)), data_addr, bss_addr, sec_szs, roots_vec, need_b26, pu1, os1, map_put(glob_seen, nm, idx), cons([mname, 15, ord, ndesc, val], syms_acc))

# Build undefined external N_UNDF|N_EXT symbol entries (with leading '_') and name -> sym-idx map.
def xa_macho_build_exts(exts, idx, glob_seen, ext_map, syms_acc):
    if (exts is None):
        return [idx, ext_map, reverse(syms_acc)]
    else:
        nm = head(exts)
        mname = ("_" + nm)
        if (nm in glob_seen):
            raise RuntimeError(("xa-obj-macho-emit: external symbol collides with defined global: " + str(nm)))
        else:
            return xa_macho_build_exts(tail(exts), al_wrap((idx + 1)), glob_seen, map_put(ext_map, nm, idx), cons([mname, 1, 0, 0, 0], syms_acc))

# Pack the second 32-bit word of a Mach-O relocation_info entry, failing closed on 24-bit symbol/addend overflow.
def xa_macho_reloc_word1(symnum, pcrel, rlen, ext, rtype):
    if ((symnum < 0) or (symnum > 16777215)):
        raise RuntimeError(("xa-obj-macho-emit: relocation symbol/addend out of 24-bit range: " + str(symnum)))
    else:
        return ((symnum & 16777215) | (al_wrap(((pcrel & 1) << 24)) | (al_wrap(((rlen & 3) << 25)) | (al_wrap(((ext & 1) << 27)) | al_wrap(((rtype & 15) << 28))))))

# Validate that a signed addend fits in ARM64_RELOC_ADDEND's 24-bit signed field [-8388608, 8388607].
def xa_macho_chk_addend24(addend, sym_name):
    if ((addend >= -8388608) and (addend <= 8388607)):
        return (addend & 16777215)
    else:
        raise RuntimeError(("xa-obj-macho-emit: ARM64_RELOC_ADDEND out of 24-bit signed range (" + str(addend) + ") for symbol " + str(sym_name)))

# Resolve a relocation target (sym-kind, sym-name) to (sym-idx . base-off), failing closed if missing.
def xa_macho_resolve_target(skind, sname, loc_map, ext_map):
    if al_eq(skind, sym("ext")):
        eidx = ext_map.get(sname)
        if (eidx is None):
            raise RuntimeError(("xa-obj-macho-emit: missing external symbol in ext-syms: " + str(sname)))
        else:
            return cons(eidx, 0)
    elif (al_eq(skind, sym("text")) or al_eq(skind, sym("data")) or al_eq(skind, sym("bss"))):
        linfo = loc_map.get(sname)
        if (linfo is None):
            raise RuntimeError(("xa-obj-macho-emit: internal reloc target missing from local-defs: " + str(sname)))
        else:
            want_ord = xa_macho_sec_ord(skind)
            if (not al_num_eq(nth(1, linfo), want_ord)):
                raise RuntimeError(("xa-obj-macho-emit: local symbol section mismatch for " + str(sname)))
            else:
                return cons(nth(0, linfo), nth(2, linfo))
    else:
        raise RuntimeError(("xa-obj-macho-emit: invalid relocation sym-kind: " + str(skind)))

# Encode all .text relocations into Mach-O relocation_info pairs, validating ranges and alignments.
def xa_macho_encode_trelocs(trelocs, text_sz, loc_map, ext_map, acc):
    if (trelocs is None):
        return xa_macho_sort_relocs_desc(reverse(acc))
    else:
        r = head(trelocs)
        off = xa_obj_tr_off(r)
        kind = xa_obj_tr_kind(r)
        skind = xa_obj_tr_skind(r)
        sname = xa_obj_tr_sname(r)
        addend = xa_obj_tr_addend(r)
        if ((off < 0) or ((off + 4) > text_sz) or (not al_num_eq((off & 3), 0))):
            raise RuntimeError(("xa-obj-macho-emit: invalid .text reloc offset " + str(off) + " for " + str(sname)))
        else:
            tgt = xa_macho_resolve_target(skind, sname, loc_map, ext_map)
            sidx = head(tgt)
            base_off = tail(tgt)
            if (al_eq(kind, sym("a64-call26")) or al_eq(kind, sym("a64-jump26"))):
                if (not al_num_eq(addend, 0)):
                    raise RuntimeError(("xa-obj-macho-emit: non-zero addend on branch26 for " + str(sname)))
                else:
                    w1 = xa_macho_reloc_word1(sidx, 1, 2, 1, 2)
                    return xa_macho_encode_trelocs(tail(trelocs), text_sz, loc_map, ext_map, cons(cons(off, w1), acc))
            elif al_eq(kind, sym("a64-adrp")):
                w_pg = xa_macho_reloc_word1(sidx, 1, 2, 1, 3)
                acc1 = (
                    acc
                    if al_num_eq(addend, 0)
                    else (
                        lambda a24:
                            cons(cons(off, xa_macho_reloc_word1(a24, 0, 2, 0, 10)), acc)
                    )(xa_macho_chk_addend24(addend, sname))
                )
                return xa_macho_encode_trelocs(tail(trelocs), text_sz, loc_map, ext_map, cons(cons(off, w_pg), acc1))
            elif (al_eq(kind, sym("a64-add-lo12")) or
                al_eq(kind, sym("a64-ldst64-lo12")) or
                al_eq(kind, sym("a64-ldst32-lo12")) or
                al_eq(kind, sym("a64-ldst16-lo12")) or
                al_eq(kind, sym("a64-ldst8-lo12"))):
                eff_off = (base_off + addend)
                _al = ((
                    True
                    if al_num_eq((eff_off & 7), 0)
                    else raise_err(("xa-obj-macho-emit: unaligned ldst64-lo12 for " + str(sname)))
                ) if al_eq(kind, sym("a64-ldst64-lo12")) else ((
                    True
                    if al_num_eq((eff_off & 3), 0)
                    else raise_err(("xa-obj-macho-emit: unaligned ldst32-lo12 for " + str(sname)))
                ) if al_eq(kind, sym("a64-ldst32-lo12")) else ((
                    True
                    if al_num_eq((eff_off & 1), 0)
                    else raise_err(("xa-obj-macho-emit: unaligned ldst16-lo12 for " + str(sname)))
                ) if al_eq(kind, sym("a64-ldst16-lo12")) else True)))
                w_lo = xa_macho_reloc_word1(sidx, 0, 2, 1, 4)
                acc1 = (
                    acc
                    if al_num_eq(addend, 0)
                    else (
                        lambda a24:
                            cons(cons(off, xa_macho_reloc_word1(a24, 0, 2, 0, 10)), acc)
                    )(xa_macho_chk_addend24(addend, sname))
                )
                return xa_macho_encode_trelocs(tail(trelocs), text_sz, loc_map, ext_map, cons(cons(off, w_lo), acc1))
            else:
                raise RuntimeError(("xa-obj-macho-emit: unsupported AArch64 text reloc kind: " + str(kind)))

# Encode all .data 64-bit pointer relocations into ARM64_RELOC_UNSIGNED pairs and collect (off . addend) patches;
# returns (ascending-patches . descending-relocs).
def xa_macho_encode_drelocs(drelocs, data_sz, loc_map, ext_map, pm, acc):
    if (drelocs is None):
        return cons(reverse(xa_macho_sort_relocs_desc(reverse(pm))), xa_macho_sort_relocs_desc(reverse(acc)))
    else:
        r = head(drelocs)
        off = xa_obj_dr_off(r)
        skind = xa_obj_dr_skind(r)
        sname = xa_obj_dr_sname(r)
        addend = xa_obj_dr_addend(r)
        if ((off < 0) or ((off + 8) > data_sz)):
            raise RuntimeError(("xa-obj-macho-emit: invalid .data reloc offset " + str(off) + " for " + str(sname)))
        else:
            tgt = xa_macho_resolve_target(skind, sname, loc_map, ext_map)
            sidx = head(tgt)
            pm1 = cons(cons(off, addend), pm)
            w1 = xa_macho_reloc_word1(sidx, 0, 3, 1, 0)
            return xa_macho_encode_drelocs(tail(drelocs), data_sz, loc_map, ext_map, pm1, cons(cons(off, w1), acc))

# Build the NUL-terminated string table and assign n_strx offsets to each symbol record (name n_type n_sect n_desc n_value).
# str-acc is a reversed list of chunk strings; returns (size flat-string nlists).
def xa_macho_build_strtab(syms, cur_off, str_acc, nlist_acc):
    if (syms is None):
        pad = al_wrap((xa_macho_align_up(cur_off, 8) - cur_off))
        str_acc2 = cons(xa_macho_zeros_str(pad), str_acc)
        return [al_wrap((cur_off + pad)), bytes_concat(reverse(str_acc2)), reverse(nlist_acc)]
    else:
        s = head(syms)
        nm = nth(0, s)
        _nchk = (
            True
            if al_truthy(xa_obj_sym_name_valid_p(nm))
            else raise_err("xa-obj-macho-emit: symbol name must be non-empty and contain no NUL bytes")
        )
        nty = nth(1, s)
        nsec = nth(2, s)
        ndesc = nth(3, s)
        nval = nth(4, s)
        slen = al_wrap((al_len(nm) + 1))
        str_acc1 = cons(bytes_byte(0), cons(nm, str_acc))
        return xa_macho_build_strtab(tail(syms), al_wrap((cur_off + slen)), str_acc1, cons([cur_off, nty, nsec, ndesc, nval], nlist_acc))

# Push an 80-byte Mach-O section_64 header onto the reversed byte accumulator.
def xa_macho_push_sect64(sectname, segname, addr, sz, off, align, reloff, nreloc, flags, acc):
    __th_1 = acc
    __th_2 = xa_macho_push_fixed_str(sectname, 16, __th_1)
    __th_3 = xa_macho_push_fixed_str(segname, 16, __th_2)
    __th_4 = xa_macho_push_u64(addr, __th_3)
    __th_5 = xa_macho_push_u64(sz, __th_4)
    __th_6 = xa_macho_push_u32(off, __th_5)
    __th_7 = xa_macho_push_u32(align, __th_6)
    __th_8 = xa_macho_push_u32(reloff, __th_7)
    __th_9 = xa_macho_push_u32(nreloc, __th_8)
    __th_10 = xa_macho_push_u32(flags, __th_9)
    __th_11 = xa_macho_push_u32(0, __th_10)
    __th_12 = xa_macho_push_u32(0, __th_11)
    return xa_macho_push_u32(0, __th_12)

# Encode Mach-O relocation_info (r_address . r_word1) pairs as a flat string in bounded 512-entry blocks.
def xa_macho_relocs_str_loop(rels, blk, nblk, done):
    if (rels is None):
        return xa_macho_join_done(xa_macho_close_blk(blk, done))
    elif (nblk >= 512):
        return xa_macho_relocs_str_loop(rels, None, 0, xa_macho_close_blk(blk, done))
    else:
        r = head(rels)
        return xa_macho_relocs_str_loop(tail(rels), cons(bytes_u32((tail(r) & 4294967295)), cons(bytes_u32((head(r) & 4294967295)), blk)), al_wrap((nblk + 1)), done)

# Encode nlist_64 records (n_strx n_type n_sect n_desc n_value) as a flat string in bounded 512-entry blocks.
def xa_macho_nlists_str_loop(nlists, blk, nblk, done):
    if (nlists is None):
        return xa_macho_join_done(xa_macho_close_blk(blk, done))
    elif (nblk >= 512):
        return xa_macho_nlists_str_loop(nlists, None, 0, xa_macho_close_blk(blk, done))
    else:
        nl = head(nlists)
        ndesc = nth(3, nl)
        return xa_macho_nlists_str_loop(tail(nlists), cons(
            xa_macho_u64_str(nth(4, nl)),
            cons(
                bytes_byte(((ndesc >> 8) & 255)),
                cons(
                    bytes_byte((ndesc & 255)),
                    cons(
                        bytes_byte((nth(2, nl) & 255)),
                        cons(bytes_byte((nth(1, nl) & 255)), cons(bytes_u32((nth(0, nl) & 4294967295)), blk))
                    )
                )
            )
        ), al_wrap((nblk + 1)), done)

# Emit the Mach-O 64-bit header, load commands (with MH_SUBSECTIONS_VIA_SYMBOLS), and 8-byte pad: 480 bytes, or 560
# when `leaf` is `#(addr size off)` of the Wave 4A-1 `__ALIEN,__leaf` metadata section (a fourth `section_64` after
# `__bss`, `S_REGULAR | S_ATTR_DEBUG`, alignment 2^2, no relocations; Section 6.3).
def xa_macho_build_header(plat, minos, sdk, text_sz, data_addr, data_sz, data_off, bss_addr, bss_sz, vmsize, filesize, trel_off, n_trel, drel_off, n_drel, sym_off, nsyms, str_off, str_sz, n_loc, n_extdef, after_glob, n_undef, leaf):
    fo = (480 if (leaf is None) else 560)
    a0 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (
                                                lambda __th_6:
                                                    (
                                                        lambda __th_7:
                                                            (lambda __th_8: xa_macho_push_u32(0, __th_8))(xa_macho_push_u32(8192, __th_7))
                                                    )(xa_macho_push_u32(al_wrap((fo - 40)), __th_6))
                                            )(xa_macho_push_u32(4, __th_5))
                                    )(xa_macho_push_u32(1, __th_4))
                            )(xa_macho_push_u32(0, __th_3))
                    )(xa_macho_push_u32(16777228, __th_2))
            )(xa_macho_push_u32(4277009103, __th_1))
    )(None)
    a1 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (
                                                lambda __th_6:
                                                    (
                                                        lambda __th_7:
                                                            (
                                                                lambda __th_8:
                                                                    (
                                                                        lambda __th_9:
                                                                            (
                                                                                lambda __th_10:
                                                                                    (
                                                                                        lambda __th_11:
                                                                                            xa_macho_push_u32(0, __th_11)
                                                                                    )(xa_macho_push_u32((3 if (leaf is None) else 4), __th_10))
                                                                            )(xa_macho_push_u32(7, __th_9))
                                                                    )(xa_macho_push_u32(7, __th_8))
                                                            )(xa_macho_push_u64(filesize, __th_7))
                                                    )(xa_macho_push_u64(fo, __th_6))
                                            )(xa_macho_push_u64(vmsize, __th_5))
                                    )(xa_macho_push_u64(0, __th_4))
                            )(xa_macho_push_fixed_str("", 16, __th_3))
                    )(xa_macho_push_u32(al_wrap((fo - 168)), __th_2))
            )(xa_macho_push_u32(25, __th_1))
    )(a0)
    a2b = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            xa_macho_push_sect64("__bss", "__DATA", bss_addr, bss_sz, 0, 4, 0, 0, 1, __th_3)
                    )(xa_macho_push_sect64("__data", "__DATA", data_addr, data_sz, data_off, 4, drel_off, n_drel, 0, __th_2))
            )(xa_macho_push_sect64("__text", "__TEXT", 0, text_sz, fo, 4, trel_off, n_trel, 2147484672, __th_1))
    )(a1)
    a2 = (
        a2b
        if (leaf is None)
        else xa_macho_push_sect64("__leaf", "__ALIEN", al_at(leaf, 0), al_at(leaf, 1), al_at(leaf, 2), 2, 0, 0, 33554432, a2b)
    )
    a3 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (lambda __th_6: xa_macho_push_u32(0, __th_6))(xa_macho_push_u32(sdk, __th_5))
                                    )(xa_macho_push_u32(minos, __th_4))
                            )(xa_macho_push_u32(plat, __th_3))
                    )(xa_macho_push_u32(24, __th_2))
            )(xa_macho_push_u32(50, __th_1))
    )(a2)
    a4 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (lambda __th_6: xa_macho_push_u32(str_sz, __th_6))(xa_macho_push_u32(str_off, __th_5))
                                    )(xa_macho_push_u32(nsyms, __th_4))
                            )(xa_macho_push_u32(sym_off, __th_3))
                    )(xa_macho_push_u32(24, __th_2))
            )(xa_macho_push_u32(2, __th_1))
    )(a3)
    a5 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (
                                                lambda __th_6:
                                                    (
                                                        lambda __th_7:
                                                            (
                                                                lambda __th_8:
                                                                    (lambda __th_9: xa_macho_push_zeros(48, __th_9))(xa_macho_push_u32(n_undef, __th_8))
                                                            )(xa_macho_push_u32(after_glob, __th_7))
                                                    )(xa_macho_push_u32(n_extdef, __th_6))
                                            )(xa_macho_push_u32(n_loc, __th_5))
                                    )(xa_macho_push_u32(n_loc, __th_4))
                            )(xa_macho_push_u32(0, __th_3))
                    )(xa_macho_push_u32(80, __th_2))
            )(xa_macho_push_u32(11, __th_1))
    )(a4)
    return xa_macho_blist_str_loop(reverse(xa_macho_push_zeros(8, a5)), None, 0, None)

# Emit a standard Mach-O 64-bit ARM64 relocatable object (MH_OBJECT) with MH_SUBSECTIONS_VIA_SYMBOLS from an ObjBundle
# as one flat byte string (sections are packed into bounded string blocks, never one cons cell per output byte).
def xa_obj_macho_emit(bundle0):
    bundle = xa_obj_prune_bss_bundle(bundle0)
    arch = xa_obj_b_arch(bundle)
    os = xa_obj_b_os(bundle)
    _chk_arch = (
        True
        if al_equal(arch, "aarch64")
        else raise_err(("xa-obj-macho-emit: unsupported arch: " + str(arch)))
    )
    plat = xa_macho_platform_id(os)
    minos0 = xa_obj_b_minos(bundle)
    minos = (minos0 if (numberp(minos0) and (minos0 > 0)) else xa_macho_default_minos(os))
    sdk0 = xa_obj_b_sdk(bundle)
    sdk = (sdk0 if (numberp(sdk0) and (sdk0 > 0)) else 0)
    text_str = xa_macho_bytes_str(xa_obj_b_text(bundle))
    data_str = xa_macho_bytes_str(xa_obj_b_data(bundle))
    text_sz = al_len(text_str)
    data_sz = al_len(data_str)
    bss_raw = xa_obj_b_bss(bundle)
    leaf_str = xa_obj_b_leaf_meta(bundle)
    leaf_sz = (0 if (leaf_str is None) else al_len(leaf_str))
    _schk = (
        raise_err("xa-obj-macho-emit: section size out of 32-bit Mach-O range")
        if ((not numberp(bss_raw)) or
            (bss_raw < 0) or
            (text_sz > 2147483647) or
            (data_sz > 2147483647) or
            (bss_raw > 2147483647) or
            (leaf_sz > 2147483647))
        else True
    )
    bss_sz = bss_raw
    fileoff = (480 if (leaf_str is None) else 560)
    data_addr = xa_macho_align_up(text_sz, 16)
    text_pad = al_wrap((data_addr - text_sz))
    data_off = al_wrap((fileoff + data_addr))
    leaf_addr = xa_macho_align_up(al_wrap((data_addr + data_sz)), 4)
    leaf_pad = (0 if (leaf_str is None) else al_wrap((leaf_addr - al_wrap((data_addr + data_sz)))))
    bss_addr = xa_macho_align_up(al_wrap(((al_wrap((data_addr + data_sz)) if (leaf_str is None) else leaf_addr) + leaf_sz)), 16)
    vmsize = al_wrap((bss_addr + bss_sz))
    filesize = al_wrap((al_wrap((al_wrap((data_off + data_sz)) + al_wrap((leaf_pad + leaf_sz)))) - fileoff))
    locals_in = xa_obj_b_locals(bundle)
    globals_in = xa_obj_b_globals(bundle)
    trelocs_in = xa_obj_b_trelocs(bundle)
    sec_szs = [text_sz, data_sz, bss_sz]
    t_ana = xa_macho_analyze_text(text_str, text_sz, locals_in, globals_in, trelocs_in)
    roots_vec = head(t_ana)
    cands_vec = tail(t_ana)
    rlen = al_len(roots_vec)
    need_b26 = al_bool((rlen > 1))
    si0 = xa_macho_scan_sym_defs(globals_in, True, {}, {}, {})
    si1 = xa_macho_scan_sym_defs(locals_in, None, nth(0, si0), nth(1, si0), nth(2, si0))
    gpos = nth(0, si1)
    anc_res = xa_macho_add_anchors(1, 0, data_addr, bss_addr, sec_szs, nth(1, si1), nth(2, si1), need_b26, {}, {}, None)
    loc_res = xa_macho_build_locals(locals_in, nth(0, anc_res), data_addr, bss_addr, sec_szs, roots_vec, need_b26, gpos, nth(1, anc_res), nth(2, anc_res), {}, nth(3, anc_res))
    n_loc = nth(0, loc_res)
    loc_map = nth(1, loc_res)
    loc_syms = nth(4, loc_res)
    glob_res = xa_macho_build_globals(globals_in, n_loc, data_addr, bss_addr, sec_szs, roots_vec, need_b26, nth(2, loc_res), nth(3, loc_res), {}, None)
    after_glob = nth(0, glob_res)
    glob_seen = nth(1, glob_res)
    off_sym = nth(2, glob_res)
    n_extdef = al_wrap((after_glob - n_loc))
    glob_syms = nth(3, glob_res)
    exts_sorted = xa_macho_sort_dedup_strs(xa_obj_b_exts(bundle))
    ext_res = xa_macho_build_exts(exts_sorted, after_glob, glob_seen, {}, None)
    nsyms = nth(0, ext_res)
    ext_map = nth(1, ext_res)
    ext_syms = nth(2, ext_res)
    n_undef = al_wrap((nsyms - after_glob))
    all_syms = xa_append_fast(loc_syms, xa_append_fast(glob_syms, ext_syms))
    trel_base = xa_macho_encode_trelocs(trelocs_in, text_sz, loc_map, ext_map, None)
    trel_res = (
        xa_macho_stream_b26_back(text_str, al_wrap((text_sz - 4)), text_sz, trel_base, roots_vec, al_wrap((rlen - 1)), cands_vec, off_sym, text_sz, None, 0, None, 0, None, 0, None)
        if al_truthy(need_b26)
        else [text_str, xa_list_len(trel_base), xa_macho_relocs_str_loop(trel_base, None, 0, None)]
    )
    text_str2 = nth(0, trel_res)
    n_trel = nth(1, trel_res)
    trel_str = nth(2, trel_res)
    drel_res = xa_macho_encode_drelocs(xa_obj_b_drelocs(bundle), data_sz, loc_map, ext_map, None, None)
    data_pats = head(drel_res)
    drel_enc = tail(drel_res)
    n_drel = xa_list_len(drel_enc)
    after_data = al_wrap((al_wrap((data_off + data_sz)) + al_wrap((leaf_pad + leaf_sz))))
    rel_base = xa_macho_align_up(after_data, 8)
    rel_pad = al_wrap((rel_base - after_data))
    trel_off = (rel_base if (n_trel > 0) else 0)
    drel_base = al_wrap((rel_base + al_wrap((n_trel * 8))))
    drel_off = (drel_base if (n_drel > 0) else 0)
    sym_off = xa_macho_align_up(al_wrap((drel_base + al_wrap((n_drel * 8)))), 8)
    str_off = al_wrap((sym_off + al_wrap((nsyms * 16))))
    st_res = xa_macho_build_strtab(all_syms, 1, [bytes_byte(0)], None)
    str_sz = nth(0, st_res)
    _ochk = (
        raise_err("xa-obj-macho-emit: Mach-O symbol/string table exceeds 24/32-bit limits")
        if ((nsyms > 16777215) or
            (sym_off > 4294967295) or
            (str_off > 4294967295) or
            (str_sz > 4294967295))
        else True
    )
    str_bytes = nth(1, st_res)
    nlists = nth(2, st_res)
    hdr_str = xa_macho_build_header(plat, minos, sdk, text_sz, data_addr, data_sz, data_off, bss_addr, bss_sz, vmsize, filesize, trel_off, n_trel, drel_off, n_drel, sym_off, nsyms, str_off, str_sz, n_loc, n_extdef, after_glob, n_undef, (None if (leaf_str is None) else [leaf_addr, leaf_sz, al_wrap((fileoff + leaf_addr))]))
    return bytes_concat(
        [
            hdr_str,
            text_str2,
            xa_macho_zeros_str(text_pad),
            xa_macho_patch_data_str(data_str, 0, data_pats, None),
            xa_macho_zeros_str(leaf_pad),
            ("" if (leaf_str is None) else leaf_str),
            xa_macho_zeros_str(rel_pad),
            trel_str,
            xa_macho_relocs_str_loop(drel_enc, None, 0, None),
            xa_macho_nlists_str_loop(nlists, None, 0, None),
            str_bytes
        ]
    )

