# [Alien pure view (python) | 66 fns, 0 structs | 0 effectful]
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)
def al_bool(x): return True if x else None  # Alien predicates return True or None (nil)
def al_num_eq(a, b): return type(a) is type(b) and type(a) in (int, float) and a == b  # =: strict numeric equality (bool != int, int != float)
def al_or(a, b): return a if al_truthy(a) else b()  # Alien `or`: first non-nil operand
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
def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
    if v is None: return None
    return v.encode("utf-8", "surrogateescape")[i] if isinstance(v, str) else v[i]
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Abort an air-m4b compile on a malformed template table instead of linking wrong code.
def xa_air_m4b_tmpl_corrupt():
    raise RuntimeError("Corrupt AIR M4b x86-64 runtime template table (run make templates)")

# Map a byte to its 6-bit table value, or 64 when it is not a table character.
def xa_air_m4b_tmpl_b64_val(c):
    if ((c >= 65) and (c <= 90)):
        return al_wrap((c - 65))
    elif ((c >= 97) and (c <= 122)):
        return al_wrap((c - 71))
    elif ((c >= 48) and (c <= 57)):
        return al_wrap((c + 4))
    elif al_num_eq(c, 43):
        return 62
    elif al_num_eq(c, 47):
        return 63
    else:
        return 64

# Build the 256-byte lookup string that maps every byte to its table value (64 for non-table bytes).
def xa_air_m4b_tmpl_lut(c, acc):
    if (c < 0):
        return bytes_concat(acc)
    else:
        return xa_air_m4b_tmpl_lut(al_wrap((c - 1)), cons(bytes_byte(xa_air_m4b_tmpl_b64_val(c)), acc))

# Look up the 6-bit value of the table character at offset i; a non-table byte means the table is corrupt.
def xa_air_m4b_tmpl_ch(lut, s, i):
    v = al_at(lut, al_at(s, i))
    if (v > 63):
        return xa_air_m4b_tmpl_corrupt()
    else:
        return v

# Read the two-character little-endian dictionary or pool index at offset i.
def xa_air_m4b_tmpl_idx(lut, s, i):
    return (xa_air_m4b_tmpl_ch(lut, s, i) | al_wrap((xa_air_m4b_tmpl_ch(lut, s, al_wrap((i + 1))) << 6)))

# Accumulate the decimal digits of [i, j); a non-digit byte means the table is corrupt.
def xa_air_m4b_tmpl_num_loop(s, i, j, acc):
    if (i >= j):
        return acc
    else:
        d = al_wrap((al_at(s, i) - 48))
        if ((d >= 0) and (d <= 9)):
            return xa_air_m4b_tmpl_num_loop(s, al_wrap((i + 1)), j, al_wrap((al_wrap((acc * 10)) + d)))
        else:
            return xa_air_m4b_tmpl_corrupt()

# Parse the non-empty unsigned decimal number occupying [i, j).
def xa_air_m4b_tmpl_num(s, i, j):
    if (i < j):
        return xa_air_m4b_tmpl_num_loop(s, i, j, 0)
    else:
        return xa_air_m4b_tmpl_corrupt()

# Test whether [i, j) holds only decimal digits.
def xa_air_m4b_tmpl_digits_p(s, i, j):
    if (i >= j):
        return True
    elif al_truthy((lambda c: (al_bool((c >= 48)) and al_bool((c <= 57))))(al_at(s, i))):
        return xa_air_m4b_tmpl_digits_p(s, al_wrap((i + 1)), j)
    else:
        return None

# Parse the signed decimal 64-bit data word in [i, j) (at most 19 digits); its value may exceed the fixnum range.
def xa_air_m4b_tmpl_int(s, i, j):
    d = (al_wrap((i + 1)) if ((i < j) and al_num_eq(al_at(s, i), 45)) else i)
    if ((d < j) and (al_wrap((j - d)) <= 19) and al_truthy(xa_air_m4b_tmpl_digits_p(s, d, j))):
        return string_to_number(al_sub(s, i, j))
    else:
        return xa_air_m4b_tmpl_corrupt()

# Return the end of the space-delimited token starting at i, bounded by the end of its line.
def xa_air_m4b_tmpl_tok_end(s, i, end):
    sp = string_find(s, " ", i)
    if ((sp < 0) or (sp > end)):
        return end
    else:
        return sp

# Decode eight table characters at i into one 48-bit little-endian value (six code bytes); the values are checked
# together, since any non-table byte maps to 64 or more.
def xa_air_m4b_tmpl_w48(lut, s, i):
    v0 = al_at(lut, al_at(s, i))
    v1 = al_at(lut, al_at(s, al_wrap((i + 1))))
    v2 = al_at(lut, al_at(s, al_wrap((i + 2))))
    v3 = al_at(lut, al_at(s, al_wrap((i + 3))))
    v4 = al_at(lut, al_at(s, al_wrap((i + 4))))
    v5 = al_at(lut, al_at(s, al_wrap((i + 5))))
    v6 = al_at(lut, al_at(s, al_wrap((i + 6))))
    v7 = al_at(lut, al_at(s, al_wrap((i + 7))))
    if ((v0 | (v1 | (v2 | (v3 | (v4 | (v5 | (v6 | v7))))))) > 63):
        return xa_air_m4b_tmpl_corrupt()
    else:
        return (v0 | (al_wrap((v1 << 6)) | (al_wrap((v2 << 12)) | (al_wrap((v3 << 18)) | (al_wrap((v4 << 24)) | (al_wrap((v5 << 30)) | (al_wrap((v6 << 36)) | al_wrap((v7 << 42)))))))))

# Accumulate the characters of a final partial group [i, j) little-endian, starting at bit `shift`.
def xa_air_m4b_tmpl_wpart(lut, s, i, j, shift, acc):
    if (i >= j):
        return acc
    else:
        return xa_air_m4b_tmpl_wpart(lut, s, al_wrap((i + 1)), j, al_wrap((shift + 6)), (acc | al_wrap((xa_air_m4b_tmpl_ch(lut, s, i) << (shift & 63)))))

# Return the number of bytes held by the code run [i, j).
def xa_air_m4b_tmpl_run_len(i, j):
    return (al_wrap((al_wrap((j - i)) * 3)) >> 2)

# Decode the code run [i, j) onto a reversed chunk accumulator as packed words of six bytes (fewer for the tail),
# rejecting impossible tail lengths and non-canonical padding bits.
def xa_air_m4b_tmpl_run(lut, s, i, j, acc):
    if (al_wrap((i + 8)) <= j):
        return xa_air_m4b_tmpl_run(lut, s, al_wrap((i + 8)), j, cons((432345564227567616 | xa_air_m4b_tmpl_w48(lut, s, i)), acc))
    else:
        nc = al_wrap((j - i))
        if al_num_eq(nc, 0):
            return acc
        else:
            nb = (al_wrap((nc * 3)) >> 2)
            w = xa_air_m4b_tmpl_wpart(lut, s, i, j, 0, 0)
            if (al_num_eq(nb, (al_wrap((al_wrap((nc - 1)) * 3)) >> 2)) or
                (w >= al_wrap((1 << (al_wrap((nb * 8)) & 63))))):
                return xa_air_m4b_tmpl_corrupt()
            else:
                return cons((al_wrap((nb << 56)) | w), acc)

# Decode the table characters [i, j) into a byte string.
def xa_air_m4b_tmpl_bytes(lut, s, i, j):
    return xa_chunks_to_bytes(reverse(xa_air_m4b_tmpl_run(lut, s, i, j, None)))

# Collect the space-separated words of [i, end) in order.
def xa_air_m4b_tmpl_words(s, i, end, acc):
    if (i >= end):
        return reverse(acc)
    else:
        j = xa_air_m4b_tmpl_tok_end(s, i, end)
        return xa_air_m4b_tmpl_words(s, al_wrap((j + 1)), end, cons(al_sub(s, i, j), acc))

# Decode reusable pool pieces once before workers link records, storing packed words in forward order.
def xa_air_m4b_tmpl_pieces(lut, s, i, end, acc):
    if (i >= end):
        return xa_air_list_to_vec(reverse(acc))
    else:
        j = xa_air_m4b_tmpl_tok_end(s, i, end)
        words = reverse(xa_air_m4b_tmpl_run(lut, s, i, j, None))
        return xa_air_m4b_tmpl_pieces(lut, s, al_wrap((j + 1)), end, cons(cons(xa_air_m4b_tmpl_run_len(i, j), words), acc))

# Map each routine name to the start of its record (after the * of an -O2 variant line): the record's byte offset
# shifted up by 4 bits with the shard number below it, so one map hit locates both. Returns (o1 . o2) maps.
def xa_air_m4b_tmpl_records(lut, s, i, n, dict_2, shard, acc, acc2):
    if (i >= n):
        return cons(acc, acc2)
    else:
        eol = string_find(s, "\n", i)
        o2 = al_bool(al_num_eq(al_at(s, i), 42))
        st = (al_wrap((i + 1)) if al_truthy(o2) else i)
        if (eol < al_wrap((st + 3))):
            return xa_air_m4b_tmpl_corrupt()
        else:
            name = al_at(dict_2, xa_air_m4b_tmpl_idx(lut, s, st))
            start = al_wrap((al_wrap((st << 4)) + shard))
            if al_truthy(o2):
                return xa_air_m4b_tmpl_records(lut, s, al_wrap((eol + 1)), n, dict_2, shard, acc, xa_sb_put(name, start, acc2))
            else:
                return xa_air_m4b_tmpl_records(lut, s, al_wrap((eol + 1)), n, dict_2, shard, xa_sb_put(name, start, acc), acc2)

# Return how many shards a record start can address, so adding one past the limit fails closed instead of aliasing.
def xa_air_m4b_tmpl_max_shards():
    return 16

# Return the offset of the optional link line at line offset i (its first byte is =), or -1 when records start there.
def xa_air_m4b_tmpl_link_at(s, i, n):
    if ((i < n) and al_num_eq(al_at(s, i), 61)):
        return i
    else:
        return -1

# Read the optional feature-precondition lines between link metadata and machine records (public: the MIR
# emitter in src/xa_comp_mod_mir.aln reads them too, so a per-module XAO build must link it).
def xa_air_m4b_tmpl_read_fpre(text, i, n, p):
    if ((i >= n) or (not al_truthy(string_eq_at(text, i, "(fpre ")))):
        return cons(i, p)
    else:
        start = al_wrap((i + 6))
        e = string_find(text, " ", start)
        eol = string_find(text, "\n", start)
        name = (al_sub(text, start, e) if (e > start) else "")
        if (al_equal(name, "") or
            (not al_num_eq(eol, al_wrap((e + 10)))) or
            (not al_truthy(string_eq_at(text, e, " avx2-fma)"))) or
            al_truthy(xa_sb_get_val(name, p))):
            return xa_air_m4b_tmpl_corrupt()
        else:
            return xa_air_m4b_tmpl_read_fpre(text, al_wrap((eol + 1)), n, xa_sb_put(name, True, p))

# Parse the shard sub-index and extend the shared record and feature-precondition name maps.
def xa_air_m4b_tmpl_shard(lut, text, shard, o1, o2, fpre):
    n = al_len(text)
    if al_num_eq(n, 0):
        return [[text, [], [], -1], o1, o2, fpre]
    else:
        e1 = string_find(text, "\n", 0)
        e2 = (-1 if (e1 < 0) else string_find(text, "\n", al_wrap((e1 + 1))))
        if ((e2 < 0) or (not al_num_eq(al_at(text, al_wrap((n - 1))), 10))):
            return xa_air_m4b_tmpl_corrupt()
        else:
            lk = xa_air_m4b_tmpl_link_at(text, al_wrap((e2 + 1)), n)
            r0 = (al_wrap((e2 + 1)) if (lk < 0) else al_wrap((string_find(text, "\n", lk) + 1)))
            dict_2 = xa_air_list_to_vec(xa_air_m4b_tmpl_words(text, 0, e1, None))
            features = xa_air_m4b_tmpl_read_fpre(text, r0, n, fpre)
            recs = xa_air_m4b_tmpl_records(lut, text, head(features), n, dict_2, shard, o1, o2)
            return [
                [text, dict_2, xa_air_m4b_tmpl_pieces(lut, text, al_wrap((e1 + 1)), e2, None), lk],
                head(recs),
                tail(recs),
                tail(features)
            ]

# Parse the shard tables in order, numbering them exactly as the record starts encode them.
def xa_air_m4b_tmpl_index_loop(lut, texts, shard, subs, o1, o2, fpre):
    if (texts is None):
        return [xa_air_list_to_vec(reverse(subs)), None, None, o1, lut, o2, fpre]
    elif (shard >= xa_air_m4b_tmpl_max_shards()):
        return xa_air_m4b_tmpl_corrupt()
    else:
        r = xa_air_m4b_tmpl_shard(lut, head(texts), shard, o1, o2, fpre)
        return xa_air_m4b_tmpl_index_loop(lut, tail(texts), al_wrap((shard + 1)), cons(head(r), subs), nth(1, r), nth(2, r), nth(3, r))

# Parse every shard's dictionary, pool and record starts once per air-m4b compile; the runtime workers share the
# result. Empty shards have no records, so their routines compile live.
def xa_air_m4b_tmpl_index(texts):
    return xa_air_m4b_tmpl_index_loop(xa_air_m4b_tmpl_lut(255, None), texts, 0, None, {}, {}, {})

# Expose shard feature metadata for whole-runtime equality checks.
def xa_air_m4b_tmpl_fpre_table(index):
    return al_at(index, 6)

# Read only the generated feature metadata without decoding machine records or allocating the large label dictionaries.
def xa_air_m4b_tmpl_fpre_only(texts, p):
    if (texts is None):
        return p
    else:
        s = head(texts)
        n = al_len(s)
        e1 = (string_find(s, "\n", 0) if (n > 0) else -1)
        e2 = (string_find(s, "\n", al_wrap((e1 + 1))) if (e1 >= 0) else -1)
        lk = (xa_air_m4b_tmpl_link_at(s, al_wrap((e2 + 1)), n) if (e2 >= 0) else -1)
        r0 = (al_wrap((string_find(s, "\n", lk) + 1)) if (lk >= 0) else al_wrap((e2 + 1)))
        next = (tail(xa_air_m4b_tmpl_read_fpre(s, r0, n, p)) if (e2 >= 0) else p)
        return xa_air_m4b_tmpl_fpre_only(tail(texts), next)

# True when the shard records a computed AVX2/FMA precondition for this routine.
def xa_air_m4b_tmpl_fpre_p(index, name):
    return xa_sb_has_p(name, xa_air_m4b_tmpl_fpre_table(index))

# Return the packed start of the record to link for a routine into module `mod`: its -O2 variant when the module
# compiles at -O2 and the routine has one, else its plain record; nil when the routine has no template.
def xa_air_m4b_tmpl_find(index, name, mod):
    o1 = xa_sb_get_val(name, al_at(index, 3))
    if ((not (o1 is None)) and al_truthy(xa_cmod_o2_p(mod))):
        o2 = xa_sb_get_val(name, al_at(index, 5))
        if (o2 is None):
            return o1
        else:
            return o2
    else:
        return o1

# Test whether an x86-64 IR opcode (numeric or mnemonic) is an align8/align16 directive.
def xa_air_m4b_tmpl_align_op_p(op):
    id = (op if numberp(op) else xa_op_id(op))
    return (al_bool(al_num_eq(id, 50)) or al_bool(al_num_eq(id, 51)))

# Test whether a routine's IR contains alignment directives, whose padding depends on the routine's entry address.
# Tracks the maximum required alignment (0, 16, 32, or 64) across the whole routine; only 64 can short-circuit.
# local
def xa_air_m4b_tmpl_align_kind_loop(ir, best):
    if (ir is None):
        return best
    elif (numberp(head(head(ir))) and al_num_eq(head(head(ir)), 267)):
        return 64
    elif (numberp(head(head(ir))) and al_num_eq(head(head(ir)), 191)):
        return xa_air_m4b_tmpl_align_kind_loop(tail(ir), (32 if (best < 32) else best))
    elif al_truthy(xa_air_m4b_tmpl_align_op_p(head(head(ir)))):
        return xa_air_m4b_tmpl_align_kind_loop(tail(ir), (16 if (best < 16) else best))
    else:
        return xa_air_m4b_tmpl_align_kind_loop(tail(ir), best)

# Return the entry alignment requirement (0, 16, 32, or 64) of a runtime routine's IR (64 for op 267, 32 for op 191).
def xa_air_m4b_tmpl_align_kind(ir):
    return xa_air_m4b_tmpl_align_kind_loop(ir, 0)

# Backward-compatible predicate: true when the routine holds any alignment directive.
def xa_air_m4b_tmpl_align_p(ir):
    return al_bool((xa_air_m4b_tmpl_align_kind(ir) > 0))

# Compute runtime routine padding for kind (65='A': 32B at -O2 / 16B at -O1; 66='B': 32B always; 85='U': 0).
def xa_air_m4b_rt_align_pad(kind, mod, pos):
    if al_num_eq(kind, 66):
        return xa_align32_pad(pos)
    elif al_num_eq(kind, 65):
        if al_truthy(xa_cmod_o2_p(mod)):
            return xa_align32_pad(pos)
        else:
            return (al_wrap((16 - (pos & 15))) & 15)
    elif al_num_eq(kind, 85):
        return 0
    else:
        return xa_air_m4b_tmpl_corrupt()

# Pad a runtime chunk's stream with NOPs according to alignment requirement ak (0, 16, 32, or 64) and module tier.
def xa_air_m4b_tmpl_align_ak(sst, ak, mod):
    pos = head(sst)
    pad = (xa_align64_pad(pos) if al_num_eq(ak, 64) else (xa_align32_pad(pos) if al_num_eq(ak, 32) else ((xa_align32_pad(pos) if al_truthy(xa_cmod_o2_p(mod)) else (al_wrap((16 - (pos & 15))) & 15)) if al_num_eq(ak, 16) else 0)))
    if al_num_eq(pad, 0):
        return sst
    else:
        return [al_wrap((pos + pad)), nth(1, sst), xa_push_nops_raw(pad, nth(2, sst))]

# Pad a runtime chunk's stream with NOPs up to the next 32-byte boundary.
def xa_air_m4b_tmpl_align(sst):
    pos = head(sst)
    pad = xa_align32_pad(pos)
    if al_num_eq(pad, 0):
        return sst
    else:
        return [al_wrap((pos + pad)), nth(1, sst), xa_push_nops_raw(pad, nth(2, sst))]

# Apply one event at generator id `id` to a module whose counter already skipped the generator's other allocations:
# Functionally replace the monotonic id counter (3rd cons slot) of an xa-cmod without relying on late macros.
def xa_air_m4b_cmod_set_id(mod, nid):
    r1 = tail(mod)
    return cons(head(mod), cons(head(r1), cons(nid, tail(tail(r1)))))

# $ interns a string (a hit consumes no id, exactly as in live lowering), ' adds an f64 quote and & allocates a label.
# Returns (label-prefix id mod) for the label the event names.
def xa_air_m4b_tmpl_event(lut, s, c, colon, j, dict_2, mod):
    if al_num_eq(c, 36):
        r = xa_cmod_intern_str(xa_air_m4b_tmpl_bytes(lut, s, al_wrap((colon + 1)), j), mod)
        return ["xstr_", head(r), tail(r)]
    elif al_num_eq(c, 39):
        r = xa_cmod_add_quote(f64(al_sub(s, al_wrap((colon + 1)), j)), mod)
        return ["xq_", head(r), tail(r)]
    elif al_num_eq(al_wrap((j - colon)), 3):
        r = xa_cmod_next_id(mod)
        return [al_at(dict_2, xa_air_m4b_tmpl_idx(lut, s, al_wrap((colon + 1)))), head(r), tail(r)]
    else:
        return xa_air_m4b_tmpl_corrupt()

# Replay a record's events in increasing generator id order, advancing the label-id counter over the generator's
# other allocations between them. Returns (i mod labels next-id), where labels maps each label the generator named
# for an event (xstr_ID, xq_ID or PFX<id>) to this module's label for the same event.
def xa_air_m4b_tmpl_events(lut, s, i, end, dict_2, next_id, mod, labels):
    c = (al_at(s, i) if (i < end) else 0)
    if (not (al_num_eq(c, 36) or al_num_eq(c, 39) or al_num_eq(c, 38))):
        return [i, mod, labels, next_id]
    else:
        j = xa_air_m4b_tmpl_tok_end(s, i, end)
        colon = string_find(s, ":", i)
        id = (-1 if ((colon < 0) or (colon > j)) else xa_air_m4b_tmpl_num(s, al_wrap((i + 1)), colon))
        if (id < next_id):
            return xa_air_m4b_tmpl_corrupt()
        else:
            ev = xa_air_m4b_tmpl_event(lut, s, c, colon, j, dict_2, xa_air_m4b_cmod_set_id(mod, al_wrap((xa_cmod_xcmid(mod) + al_wrap((id - next_id))))))
            pfx = head(ev)
            m1 = nth(2, ev)
            return xa_air_m4b_tmpl_events(lut, s, al_wrap((j + 1)), end, dict_2, al_wrap((id + 1)), m1, xa_sb_put((pfx + str(id)), xa_obj_sym(pfx, nth(1, ev), m1), labels))

# Map a dictionary label through an event label map.
def xa_air_m4b_tmpl_label(dict_2, k, labels):
    g = al_at(dict_2, k)
    hit = xa_sb_get_val(g, labels)
    if (hit is None):
        return g
    else:
        return hit

# Collect a record's builtin-closure labels in order. Returns (i . labels).
def xa_air_m4b_tmpl_bclos(lut, s, i, end, dict_2, acc):
    if ((i >= end) or (not al_num_eq(al_at(s, i), 37))):
        return cons(i, reverse(acc))
    else:
        j = xa_air_m4b_tmpl_tok_end(s, i, end)
        if al_num_eq(al_wrap((j - i)), 3):
            return xa_air_m4b_tmpl_bclos(lut, s, al_wrap((j + 1)), end, dict_2, cons(al_at(dict_2, xa_air_m4b_tmpl_idx(lut, s, al_wrap((i + 1)))), acc))
        else:
            return xa_air_m4b_tmpl_corrupt()

# Define a record's string labels relative to the routine's entry, extending the worker's label map and the chunk's
# definition list in the same order as a live worker. Returns (i labels defs).
def xa_air_m4b_tmpl_defs(lut, s, i, end, dict_2, labels, pos, gtbl, sdefs):
    if ((i >= end) or (not al_num_eq(al_at(s, i), 33))):
        return [i, gtbl, sdefs]
    else:
        j = xa_air_m4b_tmpl_tok_end(s, i, end)
        label = xa_air_m4b_tmpl_label(dict_2, xa_air_m4b_tmpl_idx(lut, s, al_wrap((i + 1))), labels)
        addr = al_wrap((pos + xa_air_m4b_tmpl_num(s, al_wrap((i + 3)), j)))
        return xa_air_m4b_tmpl_defs(lut, s, al_wrap((j + 1)), end, dict_2, labels, pos, xa_lbl_put(label, addr, gtbl), cons(cons(label, addr), sdefs))

# Decode one data token [i, j) into the x86-64 data instruction a live compile of the routine appends.
def xa_air_m4b_tmpl_data_ins(lut, s, i, j, dict_2, labels):
    k = (al_at(s, al_wrap((i + 1))) if (al_wrap((i + 1)) < j) else 0)
    if (al_num_eq(k, 65) and al_num_eq(j, al_wrap((i + 2)))):
        return [50]
    elif (al_num_eq(k, 76) and al_num_eq(j, al_wrap((i + 4)))):
        return [0, xa_air_m4b_tmpl_label(dict_2, xa_air_m4b_tmpl_idx(lut, s, al_wrap((i + 2))), labels)]
    elif (al_num_eq(k, 82) and al_num_eq(j, al_wrap((i + 4)))):
        return [47, xa_air_m4b_tmpl_label(dict_2, xa_air_m4b_tmpl_idx(lut, s, al_wrap((i + 2))), labels)]
    elif al_num_eq(k, 78):
        return [46, xa_air_m4b_tmpl_int(s, al_wrap((i + 2)), j)]
    elif al_num_eq(k, 83):
        return [48, xa_air_m4b_tmpl_bytes(lut, s, al_wrap((i + 2)), j)]
    elif al_num_eq(k, 90):
        return [49, xa_air_m4b_tmpl_num(s, al_wrap((i + 2)), j)]
    else:
        return xa_air_m4b_tmpl_corrupt()

# Append a record's static data items to the module in order, as the live compile does. Returns (i . mod).
def xa_air_m4b_tmpl_data(lut, s, i, end, dict_2, labels, mod):
    if ((i >= end) or (not al_num_eq(al_at(s, i), 46))):
        return cons(i, mod)
    else:
        j = xa_air_m4b_tmpl_tok_end(s, i, end)
        return xa_air_m4b_tmpl_data(lut, s, al_wrap((j + 1)), end, dict_2, labels, xa_cmod_emit_data(xa_air_m4b_tmpl_data_ins(lut, s, i, j, dict_2, labels), mod))

# Locate the end of the optional dependency token at record offset i.
def xa_air_m4b_tmpl_skip_deps(s, i, end):
    if ((i < end) and al_num_eq(al_at(s, i), 94)):
        return al_wrap((xa_air_m4b_tmpl_tok_end(s, i, end) + 1))
    else:
        return i

# Return the end of the token at i, its next space or newline byte (every table line ends with a newline), without
# scanning the rest of a long record line.
def xa_air_m4b_tmpl_tok_end_nl(s, i):
    c = al_at(s, i)
    if (al_num_eq(c, 32) or al_num_eq(c, 10)):
        return i
    else:
        return xa_air_m4b_tmpl_tok_end_nl(s, al_wrap((i + 1)))

# Prepend decoded dependencies to the link worklist; all tokens are compiler-generated label indices.
def xa_air_m4b_tmpl_push_deps(lut, dict_2, s, i, end, wl):
    if al_num_eq(i, end):
        return wl
    elif (al_wrap((i + 2)) > end):
        return xa_air_m4b_tmpl_corrupt()
    else:
        return xa_air_m4b_tmpl_push_deps(lut, dict_2, s, al_wrap((i + 2)), end, cons(al_at(dict_2, xa_air_m4b_tmpl_idx(lut, s, i)), wl))

# Read a routine's target-specific dependency prefix without decoding code, data, or events.
# A missing record/prefix (live bootstrap or an older table) requires the raw-body scanner.
def xa_air_m4b_tmpl_deps(index, name, wl):
    start = (None if (index is None) else xa_sb_get_val(name, al_at(index, 3)))
    if (start is None):
        return None
    else:
        return xa_air_m4b_tmpl_start_deps(index, start, wl)

# Prepend the dependency prefix of the record packed in `start` to wl, returning (t . wl1), or nil without a prefix.
def xa_air_m4b_tmpl_start_deps(index, start, wl):
    sub = al_at(al_at(index, 0), (start & 15))
    s = al_at(sub, 0)
    h = xa_air_m4b_tmpl_tok_end_nl(s, al_wrap(((start >> 4) + 3)))
    if (al_num_eq(al_at(s, h), 32) and al_num_eq(al_at(s, al_wrap((h + 1))), 94)):
        return cons(
            True,
            xa_air_m4b_tmpl_push_deps(al_at(index, 4), al_at(sub, 1), s, al_wrap((h + 2)), xa_air_m4b_tmpl_tok_end_nl(s, al_wrap((h + 1))), wl)
        )
    else:
        return None

# Add the ~CANON ALIAS tokens of a link line, from the delimiter at i (a space, or the line's newline) on, to the
# alias -> routine map acc.
def xa_air_m4b_tmpl_link_aliases(lut, dict_2, s, i, acc):
    if al_num_eq(al_at(s, i), 10):
        return acc
    else:
        j = xa_air_m4b_tmpl_tok_end_nl(s, al_wrap((i + 1)))
        if (al_num_eq(al_wrap((j - i)), 6) and al_num_eq(al_at(s, al_wrap((i + 1))), 126)):
            return xa_air_m4b_tmpl_link_aliases(lut, dict_2, s, j, xa_sb_put(
                al_at(dict_2, xa_air_m4b_tmpl_idx(lut, s, al_wrap((i + 4)))),
                al_at(dict_2, xa_air_m4b_tmpl_idx(lut, s, al_wrap((i + 2)))),
                acc
            ))
        else:
            return xa_air_m4b_tmpl_corrupt()

# Collect every shard's link line from shard k on: (merged-order routine names, reversed . alias map), or nil when a
# shard has none (a stubbed live-path or older table), so the caller falls back to the raw routine forms.
def xa_air_m4b_tmpl_link_info(index, k, names, als):
    subs = al_at(index, 0)
    if (k >= al_len(subs)):
        return cons(names, als)
    else:
        sub = al_at(subs, k)
        lk = (al_at(sub, 3) if (al_len(sub) > 3) else -1)
        if (lk < 0):
            return None
        else:
            s = al_at(sub, 0)
            e = xa_air_m4b_tmpl_tok_end_nl(s, al_wrap((lk + 1)))
            return xa_air_m4b_tmpl_link_info(index, al_wrap((k + 1)), xa_air_m4b_tmpl_push_deps(al_at(index, 4), al_at(sub, 1), s, al_wrap((lk + 1)), e, names), xa_air_m4b_tmpl_link_aliases(al_at(index, 4), al_at(sub, 1), s, e, als))

# Fail back to live runtime lowering until all alternatives are represented in the template shards.
# local
def xa_air_m4b_tmpl_have_jit_alts_p(alts, recs):
    return (
        True
        if (alts is None)
        else (
            xa_air_m4b_tmpl_have_jit_alts_p(tail(alts), recs)
            if al_truthy(xa_sb_has_p(cdar(alts), recs))
            else None
        )
    )

# Return (routine-names aliases records), binding the given alias list `alts` when non-nil and present in shards.
def xa_air_m4b_tmpl_standalone_link_info_alts(index, alts):
    li = xa_air_m4b_tmpl_link_info(index, 0, None, {})
    recs = al_at(index, 3)
    if (li is None):
        return None
    elif (alts is None):
        return [head(li), tail(li), recs]
    elif al_truthy(xa_air_m4b_tmpl_have_jit_alts_p(alts, recs)):
        link = xa_air_rt_standalone_jit_aliases(alts, recs, tail(li))
        return [head(li), tail(link), head(link)]
    else:
        return None

# Return (routine-names aliases records), optionally binding the compact static alternatives.
def xa_air_m4b_tmpl_standalone_link_info(index, compact_p):
    return xa_air_m4b_tmpl_standalone_link_info_alts(index, (xa_air_rt_standalone_jit_alts() if al_truthy(compact_p) else None))

# Emit original runtime entry labels for the alternatives reached by the standalone dependency walk.
def xa_air_m4b_standalone_jit_stubs(alts, rt_names, acc):
    if (alts is None):
        return acc
    else:
        edge = head(alts)
        a = (
            xa_asm(acc, label(head(edge)), jmp(tail(edge)))
            if al_truthy(xa_sb_has_p(tail(edge), rt_names))
            else acc
        )
        return xa_air_m4b_standalone_jit_stubs(tail(alts), rt_names, a)

# Prepend the routine names starting with rt_err_ (runtime error entry points every shaken runtime keeps) onto acc.
def xa_air_m4b_tmpl_err_roots(names, acc):
    if (names is None):
        return acc
    else:
        return xa_air_m4b_tmpl_err_roots(tail(names), (cons(head(names), acc) if al_truthy(string_eq_at(head(names), 0, "rt_err_")) else acc))

# Raw runtime reachability from template dependency prefixes alone, reaching the same set as
# xa-air-rt-raw-worklist-indexed: a name is a routine when the -O1 record map recs holds it, an alias in als stands for
# its routine, and an rt_clo_* label reaches its builtin's target. Returns the visited set (routine names plus the
# other labels they reference, for static-data liveness), or nil when a reached routine has no dependency prefix.
def xa_air_m4b_tmpl_reach(wl, visited, recs, als, bclo_tbl, index):
    if (wl is None):
        return visited
    else:
        sym_2 = head(wl)
        rest = tail(wl)
        if ((not stringp(sym_2)) or al_truthy(xa_sb_has_p(sym_2, visited))):
            return xa_air_m4b_tmpl_reach(rest, visited, recs, als, bclo_tbl, index)
        else:
            start0 = xa_sb_get_val(sym_2, recs)
            canon = (xa_sb_get_val(sym_2, als) if (start0 is None) else None)
            key = (sym_2 if (canon is None) else canon)
            start = (start0 if (canon is None) else xa_sb_get_val(canon, recs))
            if ((not (canon is None)) and al_truthy(xa_sb_has_p(key, visited))):
                return xa_air_m4b_tmpl_reach(rest, visited, recs, als, bclo_tbl, index)
            elif (start is None):
                clo = (xa_sb_get_val(key, bclo_tbl) if al_truthy(string_eq_at(key, 0, "rt_clo_")) else None)
                rest1 = (xa_air_rt_tramp_deps(key, rest) if (clo is None) else cons(head(clo), rest))
                return xa_air_m4b_tmpl_reach(rest1, xa_sb_put(key, True, visited), recs, als, bclo_tbl, index)
            else:
                deps = xa_air_m4b_tmpl_start_deps(index, start, rest)
                if (deps is None):
                    return None
                else:
                    return xa_air_m4b_tmpl_reach(tail(deps), xa_sb_put(key, True, visited), recs, als, bclo_tbl, index)

# Keep the reached routines of the reversed merged-order name list in forward merged order. Returns nil when a reached
# routine has no -O1 record, so it would have to be lowered live from its raw form.
def xa_air_m4b_tmpl_kept(rnames, visited, recs, acc):
    if (rnames is None):
        return acc
    elif (not al_truthy(xa_sb_has_p(head(rnames), visited))):
        return xa_air_m4b_tmpl_kept(tail(rnames), visited, recs, acc)
    elif al_truthy(xa_sb_has_p(head(rnames), recs)):
        return xa_air_m4b_tmpl_kept(tail(rnames), visited, recs, cons(head(rnames), acc))
    else:
        return None

# Append a record's code runs, pool pieces and deferred rel32 references at the chunk position, reading the labels
# and pool of the record's own shard sub-index. Returns (pos . acc).
def xa_air_m4b_tmpl_code(lut, s, i, end, sub, pos, labels, acc):
    if (i >= end):
        return cons(pos, acc)
    else:
        j = xa_air_m4b_tmpl_tok_end(s, i, end)
        c = al_at(s, i)
        if al_num_eq(c, 64):
            if al_num_eq(al_wrap((j - i)), 3):
                label = xa_air_m4b_tmpl_label(al_at(sub, 1), xa_air_m4b_tmpl_idx(lut, s, al_wrap((i + 1))), labels)
                next = al_wrap((pos + 4))
                return xa_air_m4b_tmpl_code(lut, s, al_wrap((j + 1)), end, sub, next, labels, cons(cons(label, next), acc))
            else:
                return xa_air_m4b_tmpl_corrupt()
        elif al_num_eq(c, 35):
            if al_num_eq(al_wrap((j - i)), 3):
                piece = al_at(al_at(sub, 2), xa_air_m4b_tmpl_idx(lut, s, al_wrap((i + 1))))
                return xa_air_m4b_tmpl_code(lut, s, al_wrap((j + 1)), end, sub, al_wrap((pos + head(piece))), labels, xa_rev_prepend(tail(piece), acc))
            else:
                return xa_air_m4b_tmpl_corrupt()
        else:
            return xa_air_m4b_tmpl_code(lut, s, al_wrap((j + 1)), end, sub, al_wrap((pos + xa_air_m4b_tmpl_run_len(i, j))), labels, xa_air_m4b_tmpl_run(lut, s, i, j, acc))

# Link the record packed in `start` into a runtime worker's chunk, with the same stream, labels, definitions,
# interned strings, quotes, static data and label-id counter as live emission of the routine. The low 4 bits of
# `start` select the shard sub-index and the rest is the record's byte offset in it. Returns (mod sst sdefs bclos).
def xa_air_m4b_tmpl_link(index, start, mod, sst, sdefs):
    sub = al_at(al_at(index, 0), (start & 15))
    s = al_at(sub, 0)
    dict_2 = al_at(sub, 1)
    lut = al_at(index, 4)
    off = (start >> 4)
    end = string_find(s, "\n", off)
    h = al_wrap((off + 3))
    hend = xa_air_m4b_tmpl_tok_end(s, h, end)
    kind = al_at(s, h)
    ev = xa_air_m4b_tmpl_events(lut, s, xa_air_m4b_tmpl_skip_deps(s, al_wrap((hend + 1)), end), end, dict_2, 1, mod, None)
    labels = nth(2, ev)
    bc = xa_air_m4b_tmpl_bclos(lut, s, head(ev), end, dict_2, None)
    sst1 = xa_air_m4b_tmpl_align_ak(sst, (32 if al_num_eq(kind, 66) else (16 if al_num_eq(kind, 65) else (0 if al_num_eq(kind, 85) else xa_air_m4b_tmpl_corrupt()))), mod)
    pos = head(sst1)
    df = xa_air_m4b_tmpl_defs(lut, s, head(bc), end, dict_2, labels, pos, nth(1, sst1), sdefs)
    dt = xa_air_m4b_tmpl_data(lut, s, head(df), end, dict_2, labels, nth(1, ev))
    code = xa_air_m4b_tmpl_code(lut, s, head(dt), end, sub, pos, labels, nth(2, sst1))
    m1 = tail(dt)
    gap = al_wrap((xa_air_m4b_tmpl_num(s, al_wrap((h + 1)), hend) - nth(3, ev)))
    if (gap < 0):
        return xa_air_m4b_tmpl_corrupt()
    else:
        return [
            xa_air_m4b_cmod_set_id(m1, al_wrap((xa_cmod_xcmid(m1) + gap))),
            [head(code), nth(1, df), tail(code)],
            nth(2, df),
            tail(bc)
        ]

# Return every generated shard table in the order the packed record starts number them: one shard per portable
# runtime source module, so a regeneration rewrites only the shards whose routines changed.
def xa_air_m4b_tmpl_texts():
    return [
        xa_air_m4b_tmpl_text_core(),
        xa_air_m4b_tmpl_text_num(),
        xa_air_m4b_tmpl_text_data(),
        xa_air_m4b_tmpl_text_sys(),
        xa_air_m4b_tmpl_text_sb(),
        xa_air_m4b_tmpl_text_par(),
        xa_air_m4b_tmpl_text_pal()
    ]

# Test whether any shard still holds a table, so a stubbed (all-empty) build lowers every routine live.
def xa_air_m4b_tmpl_any_text_p(texts):
    if (texts is None):
        return None
    elif (al_len(head(texts)) > 0):
        return True
    else:
        return xa_air_m4b_tmpl_any_text_p(tail(texts))

# Test whether an air-m4b compile can link preassembled records instead of lowering the whole runtime.
def xa_air_m4b_tmpl_have_p():
    return xa_air_m4b_tmpl_any_text_p(xa_air_m4b_tmpl_texts())

# An xa-jit-call reference by itself does not make a standalone ELF a JIT host. It checks the
# immutable export table for xa-jit-compile BEFORE building or consuming the runtime symbol table.
# Keep the builtin itself (and its diagnostic) via normal reachability. Any compiler hook or other
# JIT/sandbox capability still takes the full-runtime path.
def xa_air_m4b_full_runtime_ref_p(ref):
    return (
        (
            al_bool((not al_equal(ref, "rt_b_xa_jit_call"))) and
            al_bool((not al_equal(ref, "rt_clo_xa_jit_call")))
        )
        if al_truthy(xa_air_rt_jit_ref_p(ref))
        else None
    )

# Detect runtime references that require the reflective export table, not just a JIT-related name.
def xa_air_m4b_any_full_runtime_ref_p(refs):
    if (refs is None):
        return None
    elif al_truthy(xa_air_m4b_full_runtime_ref_p(head(refs))):
        return True
    else:
        return xa_air_m4b_any_full_runtime_ref_p(tail(refs))

# Use the same policy in unfused AIR-L compiles, retaining the full set for embedded compiler hooks.
def xa_air_m4b_mod_uses_jit_p(lmod, bclos):
    return al_or(
        xa_air_rt_any_jit_fn_p(xa_air_mod_funcs(lmod)),
        lambda: al_or(
            xa_air_m4b_any_full_runtime_ref_p(xa_air_rt_shake_scan_mod_fns(xa_air_mod_funcs(lmod), None)),
            lambda: xa_air_m4b_any_full_runtime_ref_p(bclos)
        )
    )

# Preserve the no-compiler --jit-aln diagnostic for a binary that refers to xa-jit-call but cannot host JIT.
# A plain call cannot launch an isolated worker; the actual isolated builtin roots its worker separately.
def xa_air_m4b_unbacked_jit_roots(refs, bclos, roots, compact_p):
    if (al_truthy(xa_air_rt_m4b_str_in_p("rt_b_xa_jit_call", refs)) or
        al_truthy(xa_air_rt_m4b_str_in_p("rt_clo_xa_jit_call", bclos))):
        return cons(
            "rt_w2s_jit_cli_exec",
            (roots if al_truthy(compact_p) else cons("rt_w2s_jit_cli_cleanup", roots))
        )
    else:
        return roots

