# [Alien pure view (python) | 72 fns, 0 structs | 0 effectful]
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

# True when string s starts with prefix p.
def xa_be_leaf_md_prefix_p(s, p):
    return ((string_eq_at(s, 0, p) if (al_len(s) >= al_len(p)) else None) if stringp(s) else None)

# Label of a label instruction (x86-64 `(0 l)`, AArch64 `(lbl l)`), or nil.
def xa_be_leaf_md_lbl(ins, isa):
    if (pairp(ins) and al_equal(head(ins), (0 if al_equal(isa, "x86-64") else sym("lbl")))):
        return nth(1, ins)
    else:
        return None

# Collect `(c-sym . fast-insts)` for every `xa_lf_fast_<c-sym>` body of code (instructions after the fast label up to
# the `xa_lf_slow_<c-sym>` label).
def xa_be_leaf_md_bodies(code, isa, acc):
    if (code is None):
        return reverse(acc)
    else:
        l = xa_be_leaf_md_lbl(head(code), isa)
        if al_truthy(xa_be_leaf_md_prefix_p(l, "xa_lf_fast_")):
            c = al_sub(l, 11, al_len(l))
            r = xa_be_leaf_md_until(tail(code), isa, xa_be_leaf_slow_lbl(c), None)
            return xa_be_leaf_md_bodies(tail(r), isa, (acc if (head(r) is None) else cons(cons(c, head(r)), acc)))
        else:
            return xa_be_leaf_md_bodies(tail(code), isa, acc)

# `(insts . rest)`: the instructions of xs before label stop (insts nil when stop never appears).
def xa_be_leaf_md_until(xs, isa, stop, acc):
    if (xs is None):
        return cons(None, None)
    elif al_equal(xa_be_leaf_md_lbl(head(xs), isa), stop):
        return cons(reverse(acc), xs)
    else:
        return xa_be_leaf_md_until(tail(xs), isa, stop, cons(head(xs), acc))

# Instructions of xs after label l (nil when absent).
def xa_be_leaf_md_after(xs, isa, l):
    if (xs is None):
        return None
    elif al_equal(xa_be_leaf_md_lbl(head(xs), isa), l):
        return tail(xs)
    else:
        return xa_be_leaf_md_after(tail(xs), isa, l)

# x86-64 save slots `(kind reg off)` read from the bailout stub's restores (`mov r, [rbp+off]` / `movsd x, [rbp+off]`).
def xa_be_x64_leaf_md_restores(xs, acc):
    if (pairp(xs) and al_equal(head(head(xs)), 2) and al_equal(nth(2, head(xs)), 5)):
        return xa_be_x64_leaf_md_restores(tail(xs), cons([sym("g"), nth(1, head(xs)), nth(3, head(xs))], acc))
    elif (pairp(xs) and al_equal(head(head(xs)), 95) and al_equal(nth(2, head(xs)), 5)):
        return xa_be_x64_leaf_md_restores(tail(xs), cons([sym("f"), nth(1, head(xs)), nth(3, head(xs))], acc))
    else:
        return reverse(acc)

# AArch64 save slots read from the bailout stub's `ldur-x` / `ldur-d` restores via x29.
def xa_be_a64_leaf_md_restores(xs, acc):
    if (pairp(xs) and al_eq(head(head(xs)), sym("ldur-x")) and al_equal(nth(2, head(xs)), 29)):
        return xa_be_a64_leaf_md_restores(tail(xs), cons([sym("g"), nth(1, head(xs)), nth(3, head(xs))], acc))
    elif (pairp(xs) and al_eq(head(head(xs)), sym("ldur-d")) and al_equal(nth(2, head(xs)), 29)):
        return xa_be_a64_leaf_md_restores(tail(xs), cons([sym("f"), nth(1, head(xs)), nth(3, head(xs))], acc))
    else:
        return reverse(acc)

# x86-64 pushes after `push rbp; mov rbp, rsp` (callee-saved set in push order).
def xa_be_x64_leaf_md_pushes(xs, acc):
    if (pairp(xs) and al_equal(head(head(xs)), 18)):
        return xa_be_x64_leaf_md_pushes(tail(xs), cons(nth(1, head(xs)), acc))
    else:
        return reverse(acc)

# AArch64 callee-saved registers of the `stp-off r1 r2 29 k` pairs after the allocation (an xzr partner skipped).
def xa_be_a64_leaf_md_pairs(xs, acc):
    if (pairp(xs) and al_eq(head(head(xs)), sym("stp-off")) and al_equal(nth(3, head(xs)), 29)):
        return xa_be_a64_leaf_md_pairs(tail(xs), (
            lambda a1:
                (a1 if al_equal(nth(2, head(xs)), 31) else cons(nth(2, head(xs)), a1))
        )(cons(nth(1, head(xs)), acc)))
    else:
        return reverse(acc)

# Recover and check the descriptor of a fast body: `#(desc tier)` or nil. The descriptor is rebuilt from the
# canonical prologue / stub, regenerated by the template emitter and compared exactly, and checked by
# `xa-be-leaf-desc-ok-p`.
def xa_be_leaf_md_desc(insts, c_sym, isa, abi):
    bail = xa_be_leaf_bail_lbl(c_sym)
    stub = xa_be_leaf_md_after(insts, isa, bail)
    tier = (2 if al_truthy(xa_be_leaf_md_has_lbl_p(insts, isa, bail)) else 1)
    x64_p = al_equal(isa, "x86-64")
    if (al_truthy(x64_p) and (not al_equal(head(insts), [18, 5]))):
        return [xa_be_leaf_frameless_desc(isa, abi), tier]
    elif ((not al_truthy(x64_p)) and (not al_equal(head(insts), [sym("stp-pre"), 29, 30, 31, -2]))):
        return [xa_be_leaf_frameless_desc(isa, abi), tier]
    else:
        saves = (
            (
                xa_be_x64_leaf_md_restores(stub, None)
                if al_truthy(x64_p)
                else xa_be_a64_leaf_md_restores(stub, None)
            )
            if al_num_eq(tier, 2)
            else None
        )
        a64_sub_p = (
            (
                lambda si:
                    (
                        pairp(si) and
                        (al_eq(head(si), sym("sub-i")) and (al_equal(nth(1, si), 31) and al_equal(nth(2, si), 31)))
                    )
            )(xa_be_leaf_md_nth(insts, 2))
            if (not al_truthy(x64_p))
            else None
        )
        cs = (
            xa_be_x64_leaf_md_pushes(tail(tail(insts)), None)
            if al_truthy(x64_p)
            else xa_be_a64_leaf_md_pairs((tail(tail(tail(insts))) if al_truthy(a64_sub_p) else tail(tail(insts))), None)
        )
        k = xa_list_len(cs)
        sub_ins = (
            xa_be_leaf_md_nth(insts, al_wrap((2 + k)))
            if al_truthy(x64_p)
            else xa_be_leaf_md_nth(insts, 2)
        )
        n = (nth(2, sub_ins) if (al_truthy(x64_p) and
            pairp(sub_ins) and
            al_equal(head(sub_ins), 12) and
            al_equal(nth(1, sub_ins), 4)) else (0 if al_truthy(x64_p) else (nth(3, sub_ins) if al_truthy(a64_sub_p) else 0)))
        d = xa_be_leaf_mk_desc(isa, abi, True, al_bool(al_num_eq(tier, 2)), cs, n, saves)
        pro = (xa_be_x64_leaf_prologue(d) if al_truthy(x64_p) else xa_be_a64_leaf_prologue(d))
        if ((n >= 0) and
            al_truthy(xa_be_leaf_md_starts_p(insts, pro)) and
            al_truthy(xa_be_leaf_desc_ok_p(d, tier))):
            return [d, tier]
        else:
            return None

# True when label l is defined in xs.
def xa_be_leaf_md_has_lbl_p(xs, isa, l):
    if (xs is None):
        return None
    elif al_equal(xa_be_leaf_md_lbl(head(xs), isa), l):
        return True
    else:
        return xa_be_leaf_md_has_lbl_p(tail(xs), isa, l)

# Element i of xs, or nil.
def xa_be_leaf_md_nth(xs, i):
    if (i < xa_list_len(xs)):
        return nth(i, xs)
    else:
        return None

# True when list xs begins with list p.
def xa_be_leaf_md_starts_p(xs, p):
    if (p is None):
        return True
    elif (xs is None):
        return None
    elif al_equal(head(xs), head(p)):
        return xa_be_leaf_md_starts_p(tail(xs), tail(p))
    else:
        return None

# Byte size of instruction ins at absolute text offset pos.
def xa_be_leaf_md_size(ins, pos, isa):
    if al_equal(isa, "x86-64"):
        return xa_inst_size_opts(ins, pos, None)
    else:
        return xa_be_a64_form_size(ins, pos)

# Vector of the end offset (relative to base) of every instruction of xs, starting at absolute offset base.
def xa_be_leaf_md_ends(xs, isa, base, pos, acc):
    if (xs is None):
        return xa_air_list_to_vec(reverse(acc))
    else:
        np = al_wrap((pos + xa_be_leaf_md_size(head(xs), pos, isa)))
        return xa_be_leaf_md_ends(tail(xs), isa, base, np, cons(al_wrap((np - base)), acc))

# Number of prologue instructions that change the CFA or save a nonvolatile: x86-64 `push rbp`, `mov rbp, rsp`,
# the k pushes and the allocation when n > 0; AArch64 `stp x29, x30`, `mov x29, sp`, optional `sub sp`, and pairs.
def xa_be_leaf_md_npro(d):
    k = xa_list_len(xa_be_leaf_desc_cs(d))
    alloc_p = al_bool((xa_be_leaf_desc_n(d) > 0))
    if (not al_truthy(xa_be_leaf_desc_framed_p(d))):
        return 0
    elif al_equal(xa_be_leaf_desc_isa(d), "x86-64"):
        return al_wrap((2 + al_wrap((k + (1 if al_truthy(alloc_p) else 0)))))
    else:
        return al_wrap((2 + al_wrap(((1 if al_truthy(alloc_p) else 0) + (al_wrap((k + 1)) >> 1)))))

# Epilogue instruction count before the tail (x86-64 `[add] pops pop-rbp`; AArch64 `ldp pairs, mov sp, ldp-post`).
def xa_be_leaf_md_epi_n(d):
    k = xa_list_len(xa_be_leaf_desc_cs(d))
    if al_equal(xa_be_leaf_desc_isa(d), "x86-64"):
        return al_wrap((k + (2 if (xa_be_leaf_desc_n(d) > 0) else 1)))
    else:
        return al_wrap(((al_wrap((k + 1)) >> 1) + 2))

# Epilogues `(kind start ends)` of the code vector: one per `ret` or bailout jump to slow (framed bodies only).
def xa_be_leaf_md_epis(code, ends, i, d, slow, acc):
    if (i >= al_len(code)):
        return reverse(acc)
    else:
        ins = al_vec_ref(code, i)
        isa = xa_be_leaf_desc_isa(d)
        ret_p = al_equal(ins, ([21] if al_equal(isa, "x86-64") else [sym("ret")]))
        bail_p = al_equal(ins, ([7, slow] if al_equal(isa, "x86-64") else [sym("b"), slow]))
        m = xa_be_leaf_md_epi_n(d)
        if ((al_truthy(ret_p) or al_truthy(bail_p)) and (i >= m)):
            return xa_be_leaf_md_epis(code, ends, al_wrap((i + 1)), d, slow, cons(
                [
                    (0 if al_truthy(ret_p) else 1),
                    (al_vec_ref(ends, al_wrap((al_wrap((i - m)) - 1))) if (al_wrap((i - m)) > 0) else 0),
                    xa_be_leaf_md_slice(ends, al_wrap((i - m)), al_wrap((i + 1)), None)
                ],
                acc
            ))
        else:
            return xa_be_leaf_md_epis(code, ends, al_wrap((i + 1)), d, slow, acc)

# Elements [i, j) of vector v as a list.
def xa_be_leaf_md_slice(v, i, j, acc):
    if (i >= j):
        return reverse(acc)
    else:
        return xa_be_leaf_md_slice(v, al_wrap((i + 1)), j, cons(al_vec_ref(v, i), acc))

# Offset of the text symbol named nm among ObjBundle symbol records defs, or -1.
def xa_be_leaf_md_off(defs, nm):
    if (defs is None):
        return -1
    elif (al_equal(xa_obj_sym_name(head(defs)), nm) and al_eq(xa_obj_sym_sec(head(defs)), sym("text"))):
        return xa_obj_sym_off(head(defs))
    else:
        return xa_be_leaf_md_off(tail(defs), nm)

# Smallest offset > off of a non-dot text symbol of defs (the next owner), else lim.
def xa_be_leaf_md_next(defs, off, lim):
    if (defs is None):
        return lim
    elif al_truthy((
        lambda d:
            (
                al_eq(xa_obj_sym_sec(d), sym("text")) and
                (
                    al_bool((xa_obj_sym_off(d) > off)) and
                    (
                        al_bool((xa_obj_sym_off(d) < lim)) and
                        (stringp(xa_obj_sym_name(d)) and al_bool((not al_truthy(xa_obj_dot_lbl_p(xa_obj_sym_name(d))))))
                    )
                )
            )
    )(head(defs))):
        return xa_be_leaf_md_next(tail(defs), off, xa_obj_sym_off(head(defs)))
    else:
        return xa_be_leaf_md_next(tail(defs), off, lim)

# x86-64 instruction end offsets (relative to fast-off) of every MIR instruction of insts, read from the ENCODED
# bytes of text (the assembler may shorten branches, so MIR sizes are not used): each non-label instruction consumes
# one decoded instruction, alignment padding consumes decoded NOPs up to the next 16-byte boundary, labels are empty.
# Returns the vector of ends, or nil unless the walk ends exactly at slow-off.
def xa_be_leaf_md_x64_ends(insts, text, pos, fast_off, slow_off, acc):
    if (insts is None):
        if al_num_eq(pos, slow_off):
            return xa_air_list_to_vec(reverse(acc))
        else:
            return None
    else:
        op = head(head(insts))
        if al_equal(op, 0):
            return xa_be_leaf_md_x64_ends(tail(insts), text, pos, fast_off, slow_off, cons(al_wrap((pos - fast_off)), acc))
        elif (al_equal(op, 51) or al_equal(op, 191)):
            np = xa_be_leaf_md_x64_pad(text, pos, slow_off)
            if (np < 0):
                return None
            else:
                return xa_be_leaf_md_x64_ends(tail(insts), text, np, fast_off, slow_off, cons(al_wrap((np - fast_off)), acc))
        else:
            n = (xa_dwc_pk_len(xa_dwc_decode(text, pos, slow_off)) if (pos < slow_off) else 0)
            if (n <= 0):
                return None
            else:
                return xa_be_leaf_md_x64_ends(tail(insts), text, al_wrap((pos + n)), fast_off, slow_off, cons(al_wrap((al_wrap((pos + n)) - fast_off)), acc))

# Skip decoded padding instructions from pos to the next 16-byte boundary (-1 when it overshoots the range).
def xa_be_leaf_md_x64_pad(text, pos, lim):
    if al_num_eq((pos & 15), 0):
        return pos
    elif (pos >= lim):
        return -1
    else:
        n = xa_dwc_pk_len(xa_dwc_decode(text, pos, lim))
        if (n <= 0):
            return -1
        else:
            return xa_be_leaf_md_x64_pad(text, al_wrap((pos + n)), lim)

# One record `#(c-sym c-off fast-off slow-off slow-end isa abi tier desc pro-ends epis)` or nil.
def xa_be_leaf_md_record(c_sym, insts, defs, text_sz, isa, abi, text):
    c_off = xa_be_leaf_md_off(defs, c_sym)
    fast_off = xa_be_leaf_md_off(defs, xa_be_leaf_fast_lbl(c_sym))
    slow_off = xa_be_leaf_md_off(defs, xa_be_leaf_slow_lbl(c_sym))
    dt = (
        None
        if ((c_off < 0) or (fast_off < 0) or (slow_off < 0) or (insts is None))
        else xa_be_leaf_md_desc(insts, c_sym, isa, abi)
    )
    if (dt is None):
        return None
    else:
        d = dt[0]
        code = xa_air_list_to_vec(insts)
        ends = (
            xa_be_leaf_md_x64_ends(insts, text, fast_off, fast_off, slow_off, None)
            if al_equal(isa, "x86-64")
            else xa_be_leaf_md_ends(insts, isa, fast_off, fast_off, None)
        )
        total = (al_vec_ref(ends, al_wrap((al_len(ends) - 1))) if (vecp(ends) and (al_len(ends) > 0)) else -1)
        if ((ends is None) or (not al_num_eq(al_wrap((fast_off + total)), slow_off)) or (c_off > fast_off)):
            return None
        else:
            return [
                c_sym,
                c_off,
                fast_off,
                slow_off,
                xa_be_leaf_md_next(defs, slow_off, text_sz),
                isa,
                abi,
                dt[1],
                d,
                xa_be_leaf_md_slice(ends, 0, xa_be_leaf_md_npro(d), None),
                (
                    xa_be_leaf_md_epis(code, ends, 0, d, xa_be_leaf_slow_lbl(c_sym), None)
                    if al_truthy(xa_be_leaf_desc_framed_p(d))
                    else None
                )
            ]

# Records of every fast body of code in a bundle (isa "x86-64" or "aarch64").
def xa_be_leaf_md_records(bodies, defs, text_sz, isa, abi, text, acc):
    if (bodies is None):
        return reverse(acc)
    else:
        r = xa_be_leaf_md_record(head(head(bodies)), tail(head(bodies)), defs, text_sz, isa, abi, text)
        return xa_be_leaf_md_records(tail(bodies), defs, text_sz, isa, abi, text, (acc if (r is None) else cons(r, acc)))

# Byte length of an ObjBundle text payload.
def xa_be_leaf_md_text_len(p):
    if stringp(p):
        return al_len(p)
    else:
        return xa_obj_elf_payload_len(p)

# Attach the leaf metadata of the final code: ObjBundle field 16 gets the Section 6.3 gate payload (one record per
# export of exps, see `src/xa_be_leaf_meta.aln`) and field 17 the per-PC unwind descriptors of the accepted fast
# bodies (read only by the `-g` post-passes). A bundle with neither is returned unchanged, so its bytes do not change.
def xa_obj_leaf_attach(bundle, code, isa, exps):
    bodies = xa_be_leaf_md_bodies(code, isa, None)
    abi = ("aapcs64" if (not al_equal(isa, "x86-64")) else ("win64" if al_equal(xa_obj_b_fmt(bundle), "coff64") else "sysv"))
    recs = (
        None
        if (bodies is None)
        else xa_be_leaf_md_records(bodies, xa_append_fast(xa_obj_b_locals(bundle), xa_obj_b_globals(bundle)), xa_be_leaf_md_text_len(xa_obj_b_text(bundle)), isa, abi, (xa_obj_elf_payload_str(xa_obj_b_text(bundle)) if al_equal(isa, "x86-64") else ""), None)
    )
    unw = (None if (recs is None) else xa_be_leaf_md_encode(recs))
    gate = xa_be_leaf_gm_payload(bundle, code, isa, exps)
    if ((unw is None) and (gate is None)):
        return bundle
    else:
        return xa_be_leaf_gm_set(bundle, gate, unw)

# List xs with element n replaced by v.
def xa_be_leaf_md_set_nth(xs, n, v, i, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xa_be_leaf_md_set_nth(tail(xs), n, v, al_wrap((i + 1)), cons((v if al_num_eq(i, n) else head(xs)), acc))

# The leaf metadata bytes of a bundle (field 16), or nil.
def xa_obj_b_leaf_meta(b):
    if (xa_list_len(b) > 16):
        m = nth(16, b)
        if (stringp(m) and (al_len(m) > 0)):
            return m
        else:
            return None
    else:
        return None

# Push the little-endian bytes of v (n bytes) onto reversed byte list acc.
def xa_be_leaf_md_u(v, n, acc):
    if (n <= 0):
        return acc
    else:
        return xa_be_leaf_md_u((v >> 8), al_wrap((n - 1)), cons((v & 255), acc))

# Push a list of u16 values.
def xa_be_leaf_md_u16s(xs, acc):
    if (xs is None):
        return acc
    else:
        return xa_be_leaf_md_u16s(tail(xs), xa_be_leaf_md_u(head(xs), 2, acc))

# Push the bytes of string s.
def xa_be_leaf_md_str(s, i, acc):
    if (i >= al_len(s)):
        return acc
    else:
        return xa_be_leaf_md_str(s, al_wrap((i + 1)), cons(al_at(s, i), acc))

# Push zero padding until the byte count n is a multiple of 4.
def xa_be_leaf_md_pad4(n, acc):
    if al_num_eq((n & 3), 0):
        return acc
    else:
        return xa_be_leaf_md_pad4(al_wrap((n + 1)), cons(0, acc))

# Encode one record onto reversed acc.
def xa_be_leaf_md_enc_rec(r, acc):
    d = r[8]
    cs = xa_be_leaf_desc_cs(d)
    sv = xa_be_leaf_desc_saves(d)
    pro = r[9]
    epis = r[10]
    fl = ((1 if al_truthy(xa_be_leaf_desc_framed_p(d)) else 0) | ((2 if al_truthy(xa_be_leaf_desc_raw_p(d)) else 0) | (4 if al_num_eq(r[7], 2) else 0)))
    __th_1 = (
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
                                                                                            (
                                                                                                lambda __th_12:
                                                                                                    (
                                                                                                        lambda __th_13:
                                                                                                            (
                                                                                                                lambda __th_14:
                                                                                                                    (lambda __th_15: xa_be_leaf_md_str(r[0], 0, __th_15))(xa_be_leaf_md_u(al_len(r[0]), 2, __th_14))
                                                                                                            )(cons(xa_list_len(epis), __th_13))
                                                                                                    )(cons(xa_list_len(pro), __th_12))
                                                                                            )(cons(xa_list_len(sv), __th_11))
                                                                                    )(cons(xa_list_len(cs), __th_10))
                                                                            )(xa_be_leaf_md_u(xa_be_leaf_desc_n(d), 4, __th_9))
                                                                    )(cons(fl, __th_8))
                                                            )(cons(r[7], __th_7))
                                                    )(cons((2 if al_equal(r[6], "win64") else (3 if al_equal(r[6], "aapcs64") else 1)), __th_6))
                                            )(cons((1 if al_equal(r[5], "x86-64") else 2), __th_5))
                                    )(xa_be_leaf_md_u(r[4], 4, __th_4))
                            )(xa_be_leaf_md_u(r[3], 4, __th_3))
                    )(xa_be_leaf_md_u(r[2], 4, __th_2))
            )(xa_be_leaf_md_u(r[1], 4, __th_1))
    )(acc)
    __th_2 = xa_be_leaf_md_enc_bytes(cs, __th_1)
    __th_3 = xa_be_leaf_md_enc_saves(sv, __th_2)
    __th_4 = xa_be_leaf_md_u16s(pro, __th_3)
    return xa_be_leaf_md_enc_epis(epis, __th_4)

def xa_be_leaf_md_enc_bytes(xs, acc):
    if (xs is None):
        return acc
    else:
        return xa_be_leaf_md_enc_bytes(tail(xs), cons(head(xs), acc))

def xa_be_leaf_md_enc_saves(sv, acc):
    if (sv is None):
        return acc
    else:
        return xa_be_leaf_md_enc_saves(tail(sv), xa_be_leaf_md_u((nth(2, head(sv)) & 65535), 2, cons(nth(1, head(sv)), cons((0 if al_eq(nth(0, head(sv)), sym("g")) else 1), acc))))

def xa_be_leaf_md_enc_epis(es, acc):
    if (es is None):
        return acc
    else:
        e = head(es)
        return xa_be_leaf_md_enc_epis(tail(es), xa_be_leaf_md_u16s(nth(2, e), xa_be_leaf_md_u(nth(1, e), 2, cons(xa_list_len(nth(2, e)), cons(nth(0, e), acc)))))

# Encode records as the metadata desc bytes (header + records + padding).
def xa_be_leaf_md_encode(recs):
    body = xa_be_leaf_md_enc_recs(recs, xa_be_leaf_md_u(xa_list_len(recs), 4, xa_be_leaf_md_u(1, 4, None)))
    padded = xa_be_leaf_md_pad4(xa_list_len(body), body)
    return xa_dwc_bytes(padded)

def xa_be_leaf_md_enc_recs(rs, acc):
    if (rs is None):
        return acc
    else:
        return xa_be_leaf_md_enc_recs(tail(rs), xa_be_leaf_md_enc_rec(head(rs), acc))

# Little-endian unsigned n-byte read of string s at off.
def xa_be_leaf_md_rd(s, off, n):
    return xa_be_leaf_md_rd_loop(s, off, al_wrap((n - 1)), 0)

def xa_be_leaf_md_rd_loop(s, off, i, acc):
    if (i < 0):
        return acc
    else:
        return xa_be_leaf_md_rd_loop(s, off, al_wrap((i - 1)), (al_wrap((acc << 8)) | al_at(s, al_wrap((off + i)))))

# Decode metadata desc bytes into records `#(name c-off fast-off slow-off slow-end isa abi tier flags n cs saves pro
# epis)` (cs a list, saves `(kind reg off)`, pro a list of ends, epis `(kind start ends)`), or nil when malformed.
def xa_be_leaf_md_decode(s):
    if ((not stringp(s)) or (al_len(s) < 8) or (not al_num_eq(xa_be_leaf_md_rd(s, 0, 4), 1))):
        return None
    else:
        return xa_be_leaf_md_dec_recs(s, 8, xa_be_leaf_md_rd(s, 4, 4), None)

def xa_be_leaf_md_dec_recs(s, p, k, acc):
    sz = al_len(s)
    if (k <= 0):
        return reverse(acc)
    elif (al_wrap((p + 30)) > sz):
        return None
    else:
        ncs = al_at(s, al_wrap((p + 24)))
        nsv = al_at(s, al_wrap((p + 25)))
        npro = al_at(s, al_wrap((p + 26)))
        nepi = al_at(s, al_wrap((p + 27)))
        nl = xa_be_leaf_md_rd(s, al_wrap((p + 28)), 2)
        q0 = al_wrap((p + 30))
        q1 = al_wrap((q0 + nl))
        q2 = al_wrap((q1 + ncs))
        q3 = al_wrap((q2 + al_wrap((4 * nsv))))
        q4 = al_wrap((q3 + al_wrap((2 * npro))))
        if (q4 > sz):
            return None
        else:
            er = xa_be_leaf_md_dec_epis(s, q4, nepi, sz, None)
            if al_eq(er, sym("bad")):
                return None
            else:
                return xa_be_leaf_md_dec_recs(s, tail(er), al_wrap((k - 1)), cons(
                    [
                        al_sub(s, q0, q1),
                        xa_be_leaf_md_rd(s, p, 4),
                        xa_be_leaf_md_rd(s, al_wrap((p + 4)), 4),
                        xa_be_leaf_md_rd(s, al_wrap((p + 8)), 4),
                        xa_be_leaf_md_rd(s, al_wrap((p + 12)), 4),
                        ("x86-64" if al_num_eq(al_at(s, al_wrap((p + 16))), 1) else "aarch64"),
                        al_at(s, al_wrap((p + 17))),
                        al_at(s, al_wrap((p + 18))),
                        al_at(s, al_wrap((p + 19))),
                        xa_be_leaf_md_rd(s, al_wrap((p + 20)), 4),
                        xa_be_leaf_md_dec_bytes(s, q1, ncs, None),
                        xa_be_leaf_md_dec_saves(s, q2, nsv, None),
                        xa_be_leaf_md_dec_u16s(s, q3, npro, None),
                        head(er)
                    ],
                    acc
                ))

def xa_be_leaf_md_dec_bytes(s, p, n, acc):
    if (n <= 0):
        return reverse(acc)
    else:
        return xa_be_leaf_md_dec_bytes(s, al_wrap((p + 1)), al_wrap((n - 1)), cons(al_at(s, p), acc))

def xa_be_leaf_md_dec_u16s(s, p, n, acc):
    if (n <= 0):
        return reverse(acc)
    else:
        return xa_be_leaf_md_dec_u16s(s, al_wrap((p + 2)), al_wrap((n - 1)), cons(xa_be_leaf_md_rd(s, p, 2), acc))

def xa_be_leaf_md_dec_saves(s, p, n, acc):
    if (n <= 0):
        return reverse(acc)
    else:
        o = xa_be_leaf_md_rd(s, al_wrap((p + 2)), 2)
        return xa_be_leaf_md_dec_saves(s, al_wrap((p + 4)), al_wrap((n - 1)), cons(
            [
                (sym("g") if al_num_eq(al_at(s, p), 0) else sym("f")),
                al_at(s, al_wrap((p + 1))),
                (al_wrap((o - 65536)) if (o >= 32768) else o)
            ],
            acc
        ))

def xa_be_leaf_md_dec_epis(s, p, n, sz, acc):
    if (n <= 0):
        return cons(reverse(acc), p)
    elif (al_wrap((p + 4)) > sz):
        return sym("bad")
    else:
        m = al_at(s, al_wrap((p + 1)))
        nxt = al_wrap((al_wrap((p + 4)) + al_wrap((2 * m))))
        if (nxt > sz):
            return sym("bad")
        else:
            return xa_be_leaf_md_dec_epis(s, nxt, al_wrap((n - 1)), sz, cons(
                [
                    al_at(s, p),
                    xa_be_leaf_md_rd(s, al_wrap((p + 2)), 2),
                    xa_be_leaf_md_dec_u16s(s, al_wrap((p + 4)), m, None)
                ],
                acc
            ))

# DWARF register number of x86-64 register id r (Alien ids rax rcx rdx rbx rsp rbp rsi rdi r8..r15).
def xa_be_leaf_cfi_x64_dw(r):
    if (r < 8):
        return nth(r, [0, 2, 1, 3, 7, 6, 4, 5])
    else:
        return r

# Push a ULEB128 value onto the reversed op list.
def xa_be_leaf_cfi_uleb(v, acc):
    return xa_dwc_uleb(v, acc)

# `DW_CFA_same_value r` (0x08) for each register of rs.
def xa_be_leaf_cfi_same(rs, acc):
    if (rs is None):
        return acc
    else:
        return xa_be_leaf_cfi_same(tail(rs), xa_be_leaf_cfi_uleb(head(rs), cons(8, acc)))

# `DW_CFA_offset r, f` (0x80 | r) with factored offset f.
def xa_be_leaf_cfi_off(r, f, acc):
    return xa_be_leaf_cfi_uleb(f, cons((128 | r), acc))

# Advance from loc to pc (code units of `unit` bytes): `(new-loc . acc)`.
def xa_be_leaf_cfi_adv(loc, pc, unit, acc):
    if (pc <= loc):
        return cons(loc, acc)
    else:
        return cons(pc, xa_dwc_emit_advance(al_div(al_wrap((pc - loc)), unit), acc))

# Reversed CFI ops of a decoded record (see `xa-be-leaf-md-decode`): a frameless body keeps the CIE rule (one
# `DW_CFA_nop`); a framed body gets the initial same_value rows, per-prologue rows and per-epilogue rows.
def xa_be_leaf_cfi_ops(r):
    if al_num_eq((r[8] & 1), 0):
        return [0]
    elif al_equal(r[5], "x86-64"):
        return xa_be_leaf_cfi_x64(r)
    else:
        return xa_be_leaf_cfi_a64(r)

# x86-64: initial same_value rbp + <cs>; after `push rbp`: def_cfa_offset 16, offset rbp at CFA-16; after
# `mov rbp, rsp`: def_cfa_register rbp; after each `push <cs_i>` (1-based i): offset <cs_i> at CFA-(16+8i).
def xa_be_leaf_cfi_x64(r):
    cs = xa_be_leaf_cfi_x64_dws(r[10], None)
    pro = r[12]
    a0 = xa_be_leaf_cfi_same(cons(6, cs), None)
    s1 = xa_be_leaf_cfi_adv(0, nth(0, pro), 1, a0)
    a1 = xa_be_leaf_cfi_off(6, 2, xa_be_leaf_cfi_uleb(16, cons(14, tail(s1))))
    s2 = xa_be_leaf_cfi_adv(head(s1), nth(1, pro), 1, a1)
    a2 = xa_be_leaf_cfi_uleb(6, cons(13, tail(s2)))
    s3 = xa_be_leaf_cfi_x64_pushes(cs, tail(tail(pro)), 3, head(s2), a2)
    return tail(xa_be_leaf_cfi_x64_epis(r[13], cs, head(s3), tail(s3)))

def xa_be_leaf_cfi_x64_dws(rs, acc):
    if (rs is None):
        return reverse(acc)
    else:
        return xa_be_leaf_cfi_x64_dws(tail(rs), cons(xa_be_leaf_cfi_x64_dw(head(rs)), acc))

def xa_be_leaf_cfi_x64_pushes(cs, pro, f, loc, acc):
    if ((cs is None) or (pro is None)):
        return cons(loc, acc)
    else:
        s = xa_be_leaf_cfi_adv(loc, head(pro), 1, acc)
        return xa_be_leaf_cfi_x64_pushes(tail(cs), tail(pro), al_wrap((f + 1)), head(s), xa_be_leaf_cfi_off(head(cs), f, tail(s)))

# x86-64 epilogues: remember_state at the start; after `add rsp, N` no change; after each `pop <cs>` same_value;
# after `pop rbp` def_cfa rsp+8 and same_value rbp; restore_state after the `ret` / `jmp xa_lf_slow_<c-sym>`.
def xa_be_leaf_cfi_x64_epis(es, cs, loc, acc):
    if (es is None):
        return cons(loc, acc)
    else:
        e = head(es)
        ends = nth(2, e)
        m = xa_list_len(ends)
        s0 = xa_be_leaf_cfi_adv(loc, nth(1, e), 1, acc)
        nalloc = al_wrap((al_wrap((m - 2)) - xa_list_len(cs)))
        s1 = xa_be_leaf_cfi_x64_pops(reverse(cs), xa_be_leaf_md_drop(ends, nalloc), head(s0), cons(10, tail(s0)))
        pr = head(xa_be_leaf_md_drop(ends, al_wrap((nalloc + xa_list_len(cs)))))
        s2 = xa_be_leaf_cfi_adv(head(s1), pr, 1, tail(s1))
        a2 = xa_be_leaf_cfi_same([6], xa_be_leaf_cfi_uleb(8, xa_be_leaf_cfi_uleb(7, cons(12, tail(s2)))))
        s3 = xa_be_leaf_cfi_adv(head(s2), nth(al_wrap((m - 1)), ends), 1, a2)
        return xa_be_leaf_cfi_x64_epis(tail(es), cs, head(s3), cons(11, tail(s3)))

def xa_be_leaf_cfi_x64_pops(rs, ends, loc, acc):
    if ((rs is None) or (ends is None)):
        return cons(loc, acc)
    else:
        s = xa_be_leaf_cfi_adv(loc, head(ends), 1, acc)
        return xa_be_leaf_cfi_x64_pops(tail(rs), tail(ends), head(s), xa_be_leaf_cfi_same([head(rs)], tail(s)))

# The list xs without its first n elements.
def xa_be_leaf_md_drop(xs, n):
    if ((xs is None) or (n <= 0)):
        return xs
    else:
        return xa_be_leaf_md_drop(tail(xs), al_wrap((n - 1)))

# AArch64: initial same_value x29, x30, <cs>; after `stp x29, x30, [sp, #-16]!`: def_cfa_offset 16, offset x29 at
# CFA-16, x30 at CFA-8; after `mov x29, sp`: def_cfa_register x29; after pair j (`[x29, #-16(j+1)]`): offsets of its
# registers at CFA-(32+16j) and CFA-(24+16j) (an xzr partner gets no row).
def xa_be_leaf_cfi_a64(r):
    cs = r[10]
    pro = r[12]
    a0 = xa_be_leaf_cfi_same(cons(29, cons(30, cs)), None)
    s1 = xa_be_leaf_cfi_adv(0, nth(0, pro), 4, a0)
    a1 = xa_be_leaf_cfi_off(30, 1, xa_be_leaf_cfi_off(29, 2, xa_be_leaf_cfi_uleb(16, cons(14, tail(s1)))))
    s2 = xa_be_leaf_cfi_adv(head(s1), nth(1, pro), 4, a1)
    a2 = xa_be_leaf_cfi_uleb(29, cons(13, tail(s2)))
    s3 = xa_be_leaf_cfi_a64_pairs(cs, xa_be_leaf_md_drop(pro, (3 if (r[9] > 0) else 2)), 4, head(s2), a2)
    return tail(xa_be_leaf_cfi_a64_epis(r[13], cs, head(s3), tail(s3)))

def xa_be_leaf_cfi_a64_pairs(cs, pro, f, loc, acc):
    if ((cs is None) or (pro is None)):
        return cons(loc, acc)
    else:
        s = xa_be_leaf_cfi_adv(loc, head(pro), 4, acc)
        a1 = xa_be_leaf_cfi_off(head(cs), f, tail(s))
        a2 = (xa_be_leaf_cfi_off(head(tail(cs)), al_wrap((f - 1)), a1) if pairp(tail(cs)) else a1)
        return xa_be_leaf_cfi_a64_pairs((tail(tail(cs)) if pairp(tail(cs)) else None), tail(pro), al_wrap((f + 2)), head(s), a2)

# AArch64 epilogues: remember_state; after each `ldp` pair same_value for its registers; after `mov sp, x29`
# def_cfa sp+16; after `ldp x29, x30, [sp], #16` def_cfa_offset 0 + same_value x29 + same_value x30; restore_state
# after the `ret` / `b xa_lf_slow_<c-sym>` (an advance past that 4-byte instruction precedes it).
def xa_be_leaf_cfi_a64_epis(es, cs, loc, acc):
    if (es is None):
        return cons(loc, acc)
    else:
        e = head(es)
        ends = nth(2, e)
        m = xa_list_len(ends)
        np = (al_wrap((xa_list_len(cs) + 1)) >> 1)
        s0 = xa_be_leaf_cfi_adv(loc, nth(1, e), 4, acc)
        s1 = xa_be_leaf_cfi_a64_lpairs(cs, ends, head(s0), cons(10, tail(s0)))
        s2 = xa_be_leaf_cfi_adv(head(s1), nth(np, ends), 4, tail(s1))
        a2 = xa_be_leaf_cfi_uleb(16, xa_be_leaf_cfi_uleb(31, cons(12, tail(s2))))
        s3 = xa_be_leaf_cfi_adv(head(s2), nth(al_wrap((np + 1)), ends), 4, a2)
        a3 = xa_be_leaf_cfi_same([29, 30], xa_be_leaf_cfi_uleb(0, cons(14, tail(s3))))
        s4 = xa_be_leaf_cfi_adv(head(s3), nth(al_wrap((m - 1)), ends), 4, a3)
        return xa_be_leaf_cfi_a64_epis(tail(es), cs, head(s4), cons(11, tail(s4)))

def xa_be_leaf_cfi_a64_lpairs(cs, ends, loc, acc):
    if ((cs is None) or (ends is None)):
        return cons(loc, acc)
    else:
        s = xa_be_leaf_cfi_adv(loc, head(ends), 4, acc)
        return xa_be_leaf_cfi_a64_lpairs((tail(tail(cs)) if pairp(tail(cs)) else None), tail(ends), head(s), xa_be_leaf_cfi_same(([head(cs), head(tail(cs))] if pairp(tail(cs)) else [head(cs)]), tail(s)))

# Replace the CFI seed of every function record `(off len seed)` that starts a fast body of recs with that body's
# descriptor-driven op list, and of every record that starts its frameless `c-sym` guard with the fast body's initial
# `DW_CFA_same_value` rows (Section 3.6: the guard writes none of the tracked registers; Sol R1 B2), both consumed by
# `xa-dw-fn-ops` for `.debug_frame` and `.eh_frame` alike; other functions keep their seed.
def xa_be_leaf_cfi_funcs(cf, recs, acc):
    if (cf is None):
        return reverse(acc)
    else:
        f = head(cf)
        r = xa_be_leaf_cfi_find(recs, nth(0, f), 2)
        g = xa_be_leaf_cfi_find(recs, nth(0, f), 1)
        return xa_be_leaf_cfi_funcs(tail(cf), recs, cons(
            ([nth(0, f), nth(1, f), xa_be_leaf_cfi_ops(r)] if (al_truthy(r) and al_num_eq(nth(1, f), al_wrap((r[3] - r[2])))) else ([nth(0, f), nth(1, f), xa_be_leaf_cfi_guard_ops(g)] if (al_truthy(g) and al_num_eq(nth(1, f), al_wrap((g[2] - g[1])))) else f)),
            acc
        ))

def xa_be_leaf_cfi_find(recs, off, k):
    if (recs is None):
        return None
    elif al_num_eq(al_vec_ref(head(recs), k), off):
        return head(recs)
    else:
        return xa_be_leaf_cfi_find(tail(recs), off, k)

# Reversed CFI ops of the frameless `c-sym` guard of record r: the initial `DW_CFA_same_value` rows of its framed fast
# body (x86-64 rbp and every `<cs_i>`, AArch64 x29, x30 and every `<cs_i>`), or the CIE rule for a frameless fast body.
def xa_be_leaf_cfi_guard_ops(r):
    if al_num_eq((r[8] & 1), 0):
        return [0]
    elif al_equal(r[5], "x86-64"):
        return xa_be_leaf_cfi_same(cons(6, xa_be_leaf_cfi_x64_dws(r[10], None)), None)
    else:
        return xa_be_leaf_cfi_same(cons(29, cons(30, r[10])), None)

# ELF note of the gate payload desc: namesz 6 ("Alien\0" padded to 8), descsz, type 1 (`NT_ALIEN_LEAF`), then the
# desc padded with zero bytes to a multiple of 4 (the padding lies outside descsz).
def xa_obj_leaf_elf_note(desc):
    acc = xa_be_leaf_md_str("Alien", 0, xa_be_leaf_md_u(1, 4, xa_be_leaf_md_u(al_len(desc), 4, xa_be_leaf_md_u(6, 4, None))))
    hdr = xa_dwc_bytes(cons(0, cons(0, cons(0, acc))))
    return bytes_concat([hdr, desc, xa_dwc_bytes(xa_be_leaf_md_pad4(al_len(desc), None))])

# COFF metadata section record `(name data patches relocs flags)` appended LAST after any DWARF sections:
# IMAGE_SCN_CNT_INITIALIZED_DATA | LNK_REMOVE | ALIGN_4BYTES | MEM_DISCARDABLE | MEM_READ (0x42300840), never loaded.
def xa_obj_leaf_coff_dsecs(bundle, dsecs):
    m = xa_obj_b_leaf_meta(bundle)
    if (m is None):
        return dsecs
    else:
        return xa_append_fast(dsecs, [[".alienlf", m, {}, None, 1110444096]])

# Push the ELF section header of the optional `.note.alien.leaf` section (SHT_NOTE, no flags, align 4) onto acc.
def xa_be_leaf_elf_note_shdr(note, nm, off, acc):
    if (note is None):
        return acc
    else:
        return xa_obj_elf_push_shdr(nm, 7, 0, 0, off, al_len(note), 0, 0, 4, 0, acc)

# The elements of xs that are not nil (in order).
def xa_be_leaf_drop_nils(xs, acc):
    if (xs is None):
        return reverse(acc)
    elif (head(xs) is None):
        return xa_be_leaf_drop_nils(tail(xs), acc)
    else:
        return xa_be_leaf_drop_nils(tail(xs), cons(head(xs), acc))

# The desc bytes of an ELF `NT_ALIEN_LEAF` note section payload (12-byte header, 8-byte "Alien" name), or nil.
def xa_be_leaf_note_desc(s):
    if ((not stringp(s)) or (al_len(s) < 20) or (not al_num_eq(xa_be_leaf_md_rd(s, 0, 4), 6))):
        return None
    else:
        n = xa_be_leaf_md_rd(s, 4, 4)
        if (al_wrap((20 + n)) > al_len(s)):
            return None
        else:
            return al_sub(s, 20, al_wrap((20 + n)))

# Decoded per-PC unwind records carried in slot 4 of a `-g` post-pass `extra` vector (ObjBundle field 17; the
# object's metadata section holds only the Section 6.3 gate payload), or nil.
def xa_be_leaf_extra_recs(extra):
    if (vecp(extra) and (al_len(extra) > 4) and stringp(extra[4])):
        return xa_be_leaf_md_decode(extra[4])
    else:
        return None

