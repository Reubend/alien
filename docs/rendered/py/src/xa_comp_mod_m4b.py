# [Alien pure view (python) | 221 fns, 0 structs | 0 effectful]
from __future__ import annotations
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
def al_or(a, b): return a if al_truthy(a) else b()  # Alien `or`: first non-nil operand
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

# Smallest cons-cell count shipped as a global-DAG static image; 16 packs medium quoted lists off the startup heap.
def xa_qs_min_cells():
    return 16

# Whether the global static quote DAG totals 64Ki+ cells, the compiler-sized case `xa-qs-prefault-ir` serves.
def xa_qs_prefault_p(ncells):
    return al_bool((ncells >= 65536))

# Direct-spine cons-cell counter for static quote eligibility: walks `x` with work stack `stk`, returning total cons
# cells or -1 at the first vector/map/other non-encodable value without pushing nil/atom tails onto `stk`.
# local
def xa_qs_cells_walk(x, stk, n: int) -> int:
    if pairp(x):
        hd = head(x)
        tl = tail(x)
        if al_truthy(xa_qs_marker_p(hd)):
            return -1
        elif pairp(hd):
            if pairp(tl):
                return xa_qs_cells_walk(hd, cons(tl, stk), al_wrap((n + 1)))
            elif ((tl is None) or numberp(tl) or f64p(tl) or stringp(tl) or symbolp(tl)):
                return xa_qs_cells_walk(hd, stk, al_wrap((n + 1)))
            else:
                return -1
        elif ((hd is None) or numberp(hd) or f64p(hd) or stringp(hd) or symbolp(hd)):
            if pairp(tl):
                return xa_qs_cells_walk(tl, stk, al_wrap((n + 1)))
            elif ((tl is None) or numberp(tl) or f64p(tl) or stringp(tl) or symbolp(tl)):
                if (stk is None):
                    return al_wrap((n + 1))
                else:
                    return xa_qs_cells_walk(head(stk), tail(stk), al_wrap((n + 1)))
            else:
                return -1
        else:
            return -1
    elif ((x is None) or numberp(x) or f64p(x) or stringp(x) or symbolp(x)):
        if (stk is None):
            return n
        else:
            return xa_qs_cells_walk(head(stk), tail(stk), n)
    else:
        return -1

# Count the cons cells of the quoted data on the work stack `stk` while every atom has a static encoding (nil,
# numbers, strings, symbols); -1 at the first vector or map literal or other value.
def xa_qs_cells_loop(stk, n):
    if (stk is None):
        return n
    else:
        return xa_qs_cells_walk(head(stk), tail(stk), n)

# True when quoted datum `qv` ships as a lazily unpacked static image: an encodable pair of at least
# `xa-qs-min-cells` cells.
def xa_qs_static_p(qv):
    return (pairp(qv) and al_bool((xa_qs_cells_loop([qv], 0) >= xa_qs_min_cells())))

# Static quote slot labels added to the quote list `qs` in front of the pre-compile list `old`.
def xa_qs_new_lbls(qs, old, mod, acc):
    if ((qs is None) or al_eq(qs, old)):
        return acc
    else:
        ent = head(qs)
        return xa_qs_new_lbls(tail(qs), old, mod, (cons(xa_obj_sym("xq_", head(ent), mod), acc) if al_truthy(xa_qs_static_p(tail(ent))) else acc))

# True when slot label `s` appears in `lbls`.
def xa_qs_lbl_in_p(s, lbls):
    if (lbls is None):
        return None
    elif al_equal(s, head(lbls)):
        return True
    else:
        return xa_qs_lbl_in_p(s, tail(lbls))

# True when an instruction's operand list `ops` references any static quote slot in `lbls`.
def xa_qs_ins_has_p(ops, lbls):
    if (not pairp(ops)):
        return None
    elif (stringp(head(ops)) and al_truthy(xa_qs_lbl_in_p(head(ops), lbls))):
        return True
    else:
        return xa_qs_ins_has_p(tail(ops), lbls)

# Rewrite one function's final IR so every instruction touching a static quote slot first runs `call xa_qs_chk`,
# which leaves the flags and all registers intact.
def xa_qs_rewrite_ir(ir, lbls, acc):
    if (ir is None):
        return reverse(acc)
    else:
        ins = head(ir)
        hit = (xa_qs_ins_has_p(tail(ins), lbls) if pairp(ins) else None)
        return xa_qs_rewrite_ir(tail(ir), lbls, cons(ins, (cons([9, "xa_qs_chk"], acc) if al_truthy(hit) else acc)))

# Resolve non-pair, non-nil, non-small-fixnum atom `x` to `(list lbl tag qmod1 wide-m1 wide-rev1 nwide1)` for `xa-qs-hc-u`.
# local
def xa_qs_atom_info(x, qmod, wide_m, wide_rev, nwide):
    if f64p(x):
        pr = xa_cmod_add_quote(x, qmod)
        return [xa_obj_sym("xq_", head(pr), tail(pr)), 2, tail(pr), wide_m, wide_rev, nwide]
    elif numberp(x):
        if al_truthy(xa_fixnum_fits(x)):
            hit = wide_m.get(x)
            if (not (hit is None)):
                return [hit, 2, qmod, wide_m, wide_rev, nwide]
            else:
                lbl = xa_obj_sym("xqw_", nwide, qmod)
                return [lbl, 2, qmod, map_put(wide_m, x, lbl), cons(cons(lbl, (x * 8)), wide_rev), al_wrap((nwide + 1))]
        else:
            pr = xa_cmod_intern_big(str(x), qmod)
            return [xa_obj_sym("xbig_", head(pr), tail(pr)), 2, tail(pr), wide_m, wide_rev, nwide]
    elif stringp(x):
        if al_num_eq(al_len(x), 0):
            return ["rt_val_empty_str", 2, qmod, wide_m, wide_rev, nwide]
        else:
            pr = xa_cmod_intern_str(x, qmod)
            return [xa_obj_sym("xstr_", head(pr), tail(pr)), 4, tail(pr), wide_m, wide_rev, nwide]
    else:
        low = string_downcase(str(x))
        if al_equal(low, "t"):
            return ["rt_val_t", 2, qmod, wide_m, wide_rev, nwide]
        else:
            pr = xa_cmod_intern_sym(low, qmod)
            return [xa_obj_sym("xsym_", head(pr), tail(pr)), 2, tail(pr), wide_m, wide_rev, nwide]

# Little-endian 8-byte image word for wide fixnum `w` (may exceed fixnum range, split into two 32-bit halves).
def xa_qs_word_bytes(w):
    if ((w >= -1152921504606846976) and (w <= 1152921504606846975)):
        return bytes_u64(w)
    else:
        lo = (w % 4294967296)
        hi = (al_div((w - lo), 4294967296) % 4294967296)
        return bytes_concat([bytes_u32(lo), bytes_u32(hi)])

# Append packed 8-byte little-endian `[car-w LE32][cdr-w LE32]` onto reversed chunk list `acc`.
# local
def xa_qs_push_cell(car_w, cdr_w, acc):
    if (cdr_w < 268435456):
        return cons(bytes_u64((car_w | al_wrap((cdr_w << 32)))), acc)
    else:
        return cons(bytes_u32(cdr_w), cons(bytes_u32(car_w), acc))

# Fused in-place `!map`/`!vec` bottom-up DAG hash-conser for static quotes using unique `(vec)` sentinel `mark`
# (collision-free since `xa-qs-static-p` rejects vectors), eliminating per-pair vector/HAMT copies and tag conses.
# local
# !unique: src_m: !map, hc_f: !map, hc_s: !map, misc: !vec
def xa_qs_hc_u(sq, roots_rev, qid, stk, w_stk, mark, src_m: dict[Any, Any], hc_f: dict[Any, Any], hc_s: dict[Any, Any], misc: list[Any], bytes_rev, ncells: int):
    if (stk is None):
        roots1 = cons(cons(qid, (head(w_stk) >> 3)), roots_rev)
        if (sq is None):
            return [
                reverse(roots1),
                [
                    al_at(misc, 0),
                    src_m,
                    al_at(misc, 1),
                    al_at(misc, 2),
                    al_at(misc, 3),
                    al_at(misc, 4),
                    al_at(misc, 5),
                    hc_f,
                    hc_s,
                    bytes_rev,
                    ncells
                ]
            ]
        else:
            ent = head(sq)
            return xa_qs_hc_u(tail(sq), roots1, head(ent), [tail(ent)], None, mark, src_m, hc_f, hc_s, misc, bytes_rev, ncells)
    else:
        top = head(stk)
        rem = tail(stk)
        if al_eq(top, mark):
            cdr_w = head(w_stk)
            w1 = tail(w_stk)
            car_w = head(w1)
            w2 = tail(w1)
            fast_p = (al_bool((car_w < 1073741824)) and al_bool((cdr_w < 1073741824)))
            k = ((al_wrap((car_w << 30)) | cdr_w) if al_truthy(fast_p) else ((car_w * 4294967296) + cdr_w))
            hit = (hc_f.get(k) if al_truthy(fast_p) else hc_s.get(k))
            if (not (hit is None)):
                return xa_qs_hc_u(sq, roots_rev, qid, rem, cons((al_wrap((hit << 3)) | 1), w2), mark, src_m, hc_f, hc_s, misc, bytes_rev, ncells)
            else:
                _chk = (raise_err("xa-qs-intern-pair: DAG cell index overflow") if (ncells >= 536870912) else None)
                return xa_qs_hc_u(sq, roots_rev, qid, rem, cons((al_wrap((ncells << 3)) | 1), w2), mark, src_m, (map_put(hc_f, k, ncells) if al_truthy(fast_p) else hc_f), (hc_s if al_truthy(fast_p) else map_put(hc_s, k, ncells)), misc, xa_qs_push_cell(car_w, cdr_w, bytes_rev), al_wrap((ncells + 1)))
        elif pairp(top):
            return xa_qs_hc_u(sq, roots_rev, qid, cons(head(top), cons(tail(top), cons(mark, rem))), w_stk, mark, src_m, hc_f, hc_s, misc, bytes_rev, ncells)
        elif (top is None):
            return xa_qs_hc_u(sq, roots_rev, qid, rem, cons(7, w_stk), mark, src_m, hc_f, hc_s, misc, bytes_rev, ncells)
        elif (numberp(top) and (not f64p(top)) and (top >= -268435456) and (top <= 268435455)):
            w0 = al_wrap((top * 8))
            return xa_qs_hc_u(sq, roots_rev, qid, rem, cons(((w0 + 4294967296) if (w0 < 0) else w0), w_stk), mark, src_m, hc_f, hc_s, misc, bytes_rev, ncells)
        else:
            info = xa_qs_atom_info(top, al_at(misc, 0), al_at(misc, 3), al_at(misc, 4), al_at(misc, 5))
            lbl = nth(0, info)
            tag = nth(1, info)
            m1: list[Any] = vec_set(
                vec_set(vec_set(vec_set(misc, 0, nth(2, info)), 3, nth(3, info)), 4, nth(4, info)),
                5,
                nth(5, info)
            )  # !unique
            hit = src_m.get(lbl)
            if (not (hit is None)):
                return xa_qs_hc_u(sq, roots_rev, qid, rem, cons((al_wrap((hit << 3)) | tag), w_stk), mark, src_m, hc_f, hc_s, m1, bytes_rev, ncells)
            else:
                idx = al_at(m1, 2)
                _chk = (raise_err("xa-qs-src-word: source table index overflow") if (idx >= 536870912) else None)
                m2: list[Any] = vec_set(vec_set(m1, 1, cons(lbl, al_at(m1, 1))), 2, al_wrap((idx + 1)))  # !unique
                return xa_qs_hc_u(sq, roots_rev, qid, rem, cons((al_wrap((idx << 3)) | tag), w_stk), mark, map_put(src_m, lbl, idx), hc_f, hc_s, m2, bytes_rev, ncells)

# Hash-cons every static quote of `sq` (`(qid . datum)` entries) into one shared DAG; returns `#(roots-fwd st)`.
def xa_qs_images_loop(sq, roots_rev, st):
    if (sq is None):
        return [reverse(roots_rev), st]
    else:
        ent = head(sq)
        s1 = al_at(st, 1)
        s7 = al_at(st, 7)
        s8 = al_at(st, 8)
        src_m: dict[Any, Any] = ({} if al_num_eq(al_len(s1), 0) else xa_air_copy_to_umap(map_keys(s1), s1, {}))  # !unique
        hc_f: dict[Any, Any] = ({} if al_num_eq(al_len(s7), 0) else xa_air_copy_to_umap(map_keys(s7), s7, {}))  # !unique
        hc_s: dict[Any, Any] = ({} if al_num_eq(al_len(s8), 0) else xa_air_copy_to_umap(map_keys(s8), s8, {}))  # !unique
        misc: list[Any] = [al_at(st, 0), al_at(st, 2), al_at(st, 3), al_at(st, 4), al_at(st, 5), al_at(st, 6)]  # !unique
        return xa_qs_hc_u(tail(sq), roots_rev, head(ent), [tail(ent)], None, [], src_m, hc_f, hc_s, misc, al_at(st, 9), al_at(st, 10))

# Static quote entries of the emission-ordered quote list `rquos`, kept in order.
def xa_qs_static_quos(rquos, acc):
    if (rquos is None):
        return reverse(acc)
    elif al_truthy(xa_qs_static_p(tail(head(rquos)))):
        return xa_qs_static_quos(tail(rquos), cons(head(rquos), acc))
    else:
        return xa_qs_static_quos(tail(rquos), acc)

# Build a map of static quote IDs for O(1) filtering in `xa-qs-eager-quos`.
def xa_qs_qid_set(sq, m):
    if (sq is None):
        return m
    else:
        return xa_qs_qid_set(tail(sq), map_put(m, head(head(sq)), True))

# The emission-ordered quote list `rquos` without the static entries in `sq-m`: the quotes `xa_init_program` builds.
def xa_qs_eager_quos(rquos, sq_m, acc):
    if (rquos is None):
        return reverse(acc)
    elif (head(head(rquos)) in sq_m):
        return xa_qs_eager_quos(tail(rquos), sq_m, acc)
    else:
        return xa_qs_eager_quos(tail(rquos), sq_m, cons(head(rquos), acc))

# Prepend wide-fixnum 8-byte data slots onto reversed data accumulator `acc`.
# local
def xa_qs_wide_items(ws, acc):
    if (ws is None):
        return acc
    else:
        w = head(ws)
        return xa_qs_wide_items(tail(ws), cons([48, xa_qs_word_bytes(tail(w))], cons([0, head(w)], acc)))

# Prepend `(root-byte-off+1, &xq_<qid>)` pairs for each static quote onto reversed data accumulator `acc`.
# local
def xa_qs_root_items(roots, mod, acc):
    if (roots is None):
        return acc
    else:
        r = head(roots)
        return xa_qs_root_items(tail(roots), mod, cons([47, xa_obj_sym("xq_", head(r), mod)], cons([46, al_wrap((al_wrap((tail(r) * 24)) + 1))], acc)))

# Prepend the source table entries (labels in index order) onto `acc`.
def xa_qs_src_items(lbls, acc):
    if (lbls is None):
        return acc
    else:
        return xa_qs_src_items(tail(lbls), cons([47, head(lbls)], acc))

# User-data records for the compact global DAG (`xa_qs_state`, wide fixnums, `xa_qs_src`, `xa_qs_roots`, `xqp_all`)
# followed by the 16-aligned `.bss` target buffer `xa_qs_cells` (moved to NOBITS by `xa-rt-bss-split`).
def xa_qs_data(roots, wide_rev, srcs, packed_bytes, ncells, mod):
    bss_bytes = (al_wrap((al_wrap((ncells * 24)) + 15)) & -16)
    return reverse(
        (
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
                                                                                (lambda __th_10: cons([49, bss_bytes], __th_10))(cons([0, "xa_qs_cells"], __th_9))
                                                                        )(cons([51], __th_8))
                                                                )(cons([48, packed_bytes], __th_7))
                                                        )(cons([0, "xqp_all"], __th_6))
                                                )(xa_qs_root_items(roots, mod, __th_5))
                                        )(cons([0, "xa_qs_roots"], __th_4))
                                )(xa_qs_src_items(srcs, __th_3))
                        )(cons([0, "xa_qs_src"], __th_2))
                )(xa_qs_wide_items(reverse(wide_rev), __th_1))
        )([
                [46, bss_bytes],
                [46, xa_list_len(roots)],
                [46, ncells],
                [46, 0],
                [46, 0],
                [46, 0],
                [0, "xa_qs_state"],
                [50]
            ])
    )

# Append one field unpack of `xa_qs_fix`: load u32 `[rdi+src-off]`, decode tag 1 (DAG cell), 2 (source slot),
# 4 (static string), or sign-extended small fixnum / nil (7), and store the 64-bit value at `[rdx+dst-off]`.
def xa_qs_fix_field_ir(src_off, dst_off, sfx, acc):
    la = (".Lxa_qs_fa" + sfx)
    lb = (".Lxa_qs_fb" + sfx)
    lc = (".Lxa_qs_fc" + sfx)
    le = (".Lxa_qs_fe" + sfx)
    return xa_asm(
        acc,
        mov_rm32(0, 7, src_off),
        mov_rr(9, 0),
        and_ri(9, 7),
        cmp_ri(9, 1),
        jcc("ne", la),
        shr_ri(0, 3),
        imul_rri(0, 0, 24),
        add_rr(0, 6),
        add_ri(0, 1),
        jmp(le),
        label(la),
        cmp_ri(9, 2),
        jcc("ne", lb),
        shr_ri(0, 3),
        mov_rx64(0, 8, 0),
        mov_rm(0, 0, 0),
        jmp(le),
        label(lb),
        cmp_ri(9, 4),
        jcc("ne", lc),
        shr_ri(0, 3),
        mov_rx64(0, 8, 0),
        add_ri(0, 2),
        jmp(le),
        label(lc),
        shl_ri(0, 32),
        sar_ri(0, 32),
        label(le),
        mov_mr(2, dst_off, 0)
    )

# Raw `xa_qs_chk` / `xa_qs_fix` routines (forward IR). `xa_qs_chk` returns immediately when `[xa_qs_state]` is set;
# otherwise it takes the spin lock at `[xa_qs_state+8]`, optionally kicks `rt_w2s_qs_pf_kick` on `xa_qs_cells`,
# runs `xa_qs_fix` to unpack `xqp_all` into `.bss` `xa_qs_cells` and populate all `xq_*` root slots, publishes the
# flag and unlocks while preserving flags and every register.
def xa_qs_routines_ir():
    pushfq = bytes_byte(156)
    popfq = bytes_byte(157)
    a0 = xa_asm(
        None,
        label("xa_qs_chk"),
        ascii(pushfq),
        push(0),
        mov_rrip(0, "xa_qs_state"),
        test_rr(0, 0),
        jcc("e", ".Lxa_qs_slow"),
        pop(0),
        ascii(popfq),
        ret(),
        label(".Lxa_qs_slow"),
        push(3),
        push(1),
        push(2),
        push(6),
        push(7),
        push(8),
        push(9),
        push(10),
        push(11),
        lea_rip(3, "xa_qs_state"),
        mov_rm(0, 3, 16),
        cmp_ri(0, 1),
        jcc("ne", ".Lxa_qs_retry"),
        mov_rgs(0, 224),
        push(0),
        mov_rr(3, 4),
        and_ri(4, -16),
        lea_rip(7, "xa_qs_state"),
        add_ri(7, 16),
        lea_rip(6, "xa_qs_cells"),
        mov_rm(2, 7, 24),
        add_rr(2, 6),
        call("rt_w2s_qs_pf_kick"),
        mov_rr(4, 3),
        pop(0),
        mov_gsr(224, 0),
        lea_rip(3, "xa_qs_state"),
        label(".Lxa_qs_retry"),
        mov_rm(0, 3, 0),
        test_rr(0, 0),
        jcc("ne", ".Lxa_qs_out"),
        mov_ri(0, 0),
        mov_ri(1, 1),
        lock_cmpxchg_mr(3, 8, 1),
        jcc("ne", ".Lxa_qs_spin"),
        mov_rm(0, 3, 0),
        test_rr(0, 0),
        jcc("ne", ".Lxa_qs_unlock"),
        call("xa_qs_fix"),
        mov_ri(0, 1),
        mov_mr(3, 0, 0),
        label(".Lxa_qs_unlock"),
        mov_ri(0, 0),
        mov_mr(3, 8, 0),
        jmp(".Lxa_qs_out"),
        label(".Lxa_qs_spin"),
        pause(),
        jmp(".Lxa_qs_retry"),
        label(".Lxa_qs_out"),
        pop(11),
        pop(10),
        pop(9),
        pop(8),
        pop(7),
        pop(6),
        pop(2),
        pop(1),
        pop(3),
        pop(0),
        ascii(popfq),
        ret()
    )
    return xa_qs_fix_ir(a0)

# Append leaf `xa_qs_fix` IR onto reversed accumulator `a0` and return the combined forward IR list.
# Unpacks `xqp_all` into `.bss` `xa_qs_cells` and populates `xa_qs_roots` without touching `rsp`/`rbp`/XMM.
def xa_qs_fix_ir(a0):
    a1 = xa_asm(
        a0,
        label("xa_qs_fix"),
        lea_rip(6, "xa_qs_cells"),
        mov_rr(2, 6),
        lea_rip(7, "xqp_all"),
        mov_rm(1, 3, 24),
        lea_rip(8, "xa_qs_src"),
        mov_ri(11, 6152),
        label(".Lxa_qs_cell"),
        test_rr(1, 1),
        jcc("e", ".Lxa_qs_roots"),
        mov_mr(2, 0, 11)
    )
    a2 = xa_qs_fix_field_ir(4, 16, "d", xa_qs_fix_field_ir(0, 8, "a", a1))
    return reverse(
        xa_asm(
            a2,
            add_ri(7, 8),
            add_ri(2, 24),
            sub_ri(1, 1),
            jmp(".Lxa_qs_cell"),
            label(".Lxa_qs_roots"),
            lea_rip(7, "xa_qs_roots"),
            mov_rm(1, 3, 32),
            label(".Lxa_qs_rloop"),
            test_rr(1, 1),
            jcc("e", ".Lxa_qs_done"),
            mov_rm(0, 7, 0),
            add_rr(0, 6),
            mov_rm(9, 7, 8),
            mov_mr(9, 0, 0),
            add_ri(7, 16),
            sub_ri(1, 1),
            jmp(".Lxa_qs_rloop"),
            label(".Lxa_qs_done"),
            ret()
        )
    )

# Startup IR run first in `xa_init_program` when the global DAG has 64Ki+ cells: it calls `rt_w2s_qs_prefault`
# over the `.bss` cell buffer `[xa_qs_cells, xa_qs_cells + bss_bytes)`.
def xa_qs_prefault_ir():
    return reverse(
        xa_asm(
            None,
            lea_rip(7, "xa_qs_state"),
            add_ri(7, 16),
            lea_rip(6, "xa_qs_cells"),
            mov_rm(2, 7, 24),
            add_rr(2, 6),
            call("rt_w2s_qs_prefault")
        )
    )

# `xa-air-m4b-compile-init-program` for the par-fused M4b paths, whose workers rewrote every static quote slot load
# (`xa-qs-rewrite-ir`). Returns `((cmod . sst) . qs-data)`: static quotes are hash-consed into one compact global
# DAG unpacked lazily into `.bss` `xa_qs_cells`, while small quotes stay in `xa_init_program`.
def xa_air_m4b_compile_init_program_qs(cmod, top_fn, sst):
    qmod0 = xa_cmod_upd(cmod, _code, None, _cold, None)
    sq = xa_qs_static_quos(reverse(xa_cmod_xcmquos(qmod0)), None)
    if (sq is None):
        return cons(xa_air_m4b_init_program_core(qmod0, reverse(xa_cmod_xcmquos(qmod0)), top_fn, sst, None), None)
    else:
        st0 = [qmod0, {}, None, 0, {}, None, 0, {}, {}, None, 0]
        ir = xa_qs_images_loop(sq, None, st0)
        st1 = al_at(ir, 1)
        qmod1 = al_at(st1, 0)
        ncells = al_at(st1, 10)
        pre_ir = (xa_qs_prefault_ir() if al_truthy(xa_qs_prefault_p(ncells)) else None)
        eager = xa_qs_eager_quos(reverse(xa_cmod_xcmquos(qmod1)), xa_qs_qid_set(sq, {}), None)
        ipr = xa_air_m4b_init_program_core(qmod1, eager, top_fn, sst, pre_ir)
        sst2 = xa_stream_add_ir(xa_qs_routines_ir(), 4194304, tail(ipr))
        packed = bytes_concat(reverse(al_at(st1, 9)))
        return cons(
            cons(head(ipr), sst2),
            xa_qs_data(al_at(ir, 0), al_at(st1, 5), reverse(al_at(st1, 2)), packed, ncells, qmod1)
        )

# Build pooled AOT data, then append the separately laid-out static quote images when present.
def xa_air_m4b_user_data_qs(mod, qsd):
    data = xa_build_user_data_pooled(mod)
    if (qsd is None):
        return data
    else:
        return xa_append_fast(data, qsd)

# Compile `xa_init_program` for M4b ELF binaries, honoring `rt_opt_sbworker` skip and 16-byte stack alignment.
def xa_air_m4b_compile_init_program(cmod, top_fn, sst):
    qmod0 = xa_cmod_upd(cmod, _code, None, _cold, None)
    return xa_air_m4b_init_program_core(qmod0, reverse(xa_cmod_xcmquos(qmod0)), top_fn, sst, None)

# Init program body over the code-reset module `qmod0`, building the emission-ordered quotes `rquos`; the forward
# IR `pre-ir` runs right after the prologue, before symbol interning.
def xa_air_m4b_init_program_core(qmod0, rquos, top_fn, sst, pre_ir):
    initregs = [3, 14, 15]
    ctx0 = make_xa_fnctx("", "", None, None, 0, 0, None, None, None, None, None, initregs, 0, None)
    if (xa_list_len(rquos) >= 16):
        pi = xa_init_preintern_quotes(rquos, 0, 0, 0, None, qmod0)
        maxs = nth(0, pi)
        totw = nth(1, pi)
        wquos = nth(2, pi)
        smod2 = nth(3, pi)
        nslots0 = (3 + maxs)
        nslots = (al_wrap((nslots0 + 1)) if al_num_eq((nslots0 & 1), 0) else nslots0)
        objpfx = xa_cmod_xcmobjpfx(smod2)
        pbuf0 = xa_asm(None, label("xa_init_program"))
        pbuf1 = xa_rt_pro_with(nslots, 0, pbuf0)
        pbuf2 = xa_init_syms_buf(reverse(xa_cmod_xcmsymord(smod2)), objpfx, xa_rev_prepend(pre_ir, pbuf1))
        pbuf3 = xa_init_bigs_buf(reverse(xa_cmod_xcmbigord(smod2)), objpfx, pbuf2)
        sst1 = xa_stream_add_ir(xa_peephole_for_mod(reverse(pbuf3), smod2), 4194304, sst)
        sst2 = xa_init_stream_par_quotes(wquos, rquos, totw, 0, xa_cmod_o2_p(smod2), smod2, 4194304, sst1)
        fbuf = xa_asm(None, call("rt_freeze_const_globals"))
        topcode = (None if (xa_cmod_xcmtops(smod2) is None) else xa_asm(None, call(("xfn_" + top_fn))))
        tpr = xa_emit_init_topcode(topcode, True, smod2, fbuf)
        smod2b = tail(tpr)
        tbuf = xa_rt_epi_onto(head(tpr))
        sst3 = xa_stream_add_ir(xa_peephole_for_mod(reverse(tbuf), smod2b), 4194304, sst2)
        smod3 = xa_cmod_upd(smod2b, _code, None)
        return cons(smod3, sst3)
    else:
        rq = xa_init_quotes_loop(rquos, ctx0, qmod0)
        ctx2 = head(rq)
        qmod1 = tail(rq)
        quocode = reverse(xa_cmod_xcmcode(qmod1))
        smod2 = xa_cmod_upd(qmod1, _code, None)
        objpfx = xa_cmod_xcmobjpfx(smod2)
        nslots0 = (3 + xa_fnctx_xfcmaxslot(ctx2))
        nslots = (al_wrap((nslots0 + 1)) if al_num_eq((nslots0 & 1), 0) else nslots0)
        buf = xa_asm(None, label("xa_init_program"))
        buf_2 = xa_rt_pro_with(nslots, 0, buf)
        buf_3 = xa_init_syms_buf(reverse(xa_cmod_xcmsymord(smod2)), objpfx, xa_rev_prepend(pre_ir, buf_2))
        buf_4 = xa_init_bigs_buf(reverse(xa_cmod_xcmbigord(smod2)), objpfx, buf_3)
        buf_5 = xa_rev_prepend(quocode, buf_4)
        buf_6 = xa_asm(buf_5, call("rt_freeze_const_globals"))
        topcode = (None if (xa_cmod_xcmtops(smod2) is None) else xa_asm(None, call(("xfn_" + top_fn))))
        tpr = xa_emit_init_topcode(topcode, True, smod2, buf_6)
        smod2b = tail(tpr)
        buf_7 = xa_rt_epi_onto(head(tpr))
        opt = xa_peephole_for_mod(reverse(buf_7), smod2b)
        sst2 = xa_stream_add_ir(opt, 4194304, sst)
        smod3 = xa_cmod_upd(smod2b, _code, None)
        return cons(smod3, sst2)

# Resolve referenced builtin closure labels (`rt_clo_*`) to their underlying runtime function names as tree-shaking roots.
def xa_air_m4b_bclo_target_fns(refs, tbl, acc):
    if (refs is None):
        return acc
    else:
        hit = xa_sb_get(head(refs), tbl)
        if (hit is None):
            return xa_air_m4b_bclo_target_fns(tail(refs), tbl, acc)
        else:
            return xa_air_m4b_bclo_target_fns(tail(refs), tbl, cons(nth(0, tail(hit)), acc))

# Deduplicate a concatenated list of builtin closure label names while preserving first-seen order.
def xa_air_m4b_merge_bclos_loop(xs, seen, acc):
    if (xs is None):
        return reverse(acc)
    else:
        x = head(xs)
        if (xa_sb_get(x, seen) is None):
            return xa_air_m4b_merge_bclos_loop(tail(xs), xa_sb_put(x, True, seen), cons(x, acc))
        else:
            return xa_air_m4b_merge_bclos_loop(tail(xs), seen, acc)

# Merge two builtin-closure reference lists without duplicates.
def xa_air_m4b_merge_bclos(a, b):
    return xa_air_m4b_merge_bclos_loop(xa_append_fast(a, b), {}, None)

# Runtime functions the fixed M4b trampolines, startup and CLI paths call in every static ELF, whatever the program.
def xa_air_m4b_static_rt_roots():
    return [
        "rt_gc_run",
        "rt_intern_buf",
        "rt_err_notfn",
        "rt_err_arity",
        "rt_err_arity_clo",
        "rt_err_type",
        "rt_err_i64_val",
        "rt_err_catch_depth",
        "rt_fatal_str",
        "rt_b_vec",
        "rt_arena_unwind_to",
        "rt_arena_unwind_to_depth",
        "rt_sigaction_ign_pipe",
        "rt_init_main_stk",
        "rt_w1s_init_heap",
        "rt_freeze_const_globals",
        "rt_find_export",
        "rt_write_cstr",
        "rt_write_all",
        "rt_w1s_str_from_cstr",
        "rt_b_cons",
        "rt_b_reverse",
        "rt_prim_oob",
        "rt_sb_stack_err",
        "rt_alloc",
        "rt_alloc_slow",
        "rt_rem_slot",
        "rt_cli_env_telemetry",
        "rt_print_profile"
    ]

# Minimal startup roots for compact shaken static ELFs (`dd-p` adds `m4b_parse_cli_dashdash` deps when `cli-args` is live).
def xa_air_m4b_static_rt_roots_compact(dd_p):
    base = [
        "rt_intern_buf",
        "rt_freeze_const_globals",
        "rt_sigaction_ign_pipe",
        "rt_init_main_stk",
        "rt_w1s_init_heap",
        "rt_find_export",
        "rt_write_cstr",
        "rt_write_all",
        "rt_cli_env_telemetry",
        "rt_print_profile",
        "rt_fatal_str",
        "rt_call_clo"
    ]
    if al_truthy(dd_p):
        return cons("rt_w1s_str_from_cstr", cons("rt_b_cons", base))
    else:
        return base

# Runtime calls only the generic startup dispatcher emits; an exported xa-cli-main already owns argument handling.
def xa_air_m4b_generic_cli_roots():
    return [
        "rt_cstr_to_num",
        "rt_b_parse_lisp",
        "rt_cli_args_list",
        "rt_apply_list",
        "rt_w1s_str_from_cstr",
        "rt_b_cons",
        "rt_b_reverse",
        "rt_cli_file_arg",
        "rt_cli_aln_file_arg",
        "rt_cli_aln_manifest",
        "rt_cli_validate_flags",
        "rt_cli_run_repl",
        "rt_cli_run_comp_daemon",
        "rt_cli_emit_result"
    ]

# Check every exported function in `names` against `funs`: mode `'zero` requires arity == 0, `'repl` checks arity == 2 or -1.
# local
def xa_air_m4b_exports_arity_loop(names, cmod, funs, mode):
    if (names is None):
        return al_eq(mode, sym("zero"))
    else:
        nm = head(names)
        if (not al_truthy(xa_air_m4b_export_p(cmod, nm))):
            return xa_air_m4b_exports_arity_loop(tail(names), cmod, funs, mode)
        else:
            rec = xa_sb_get_val(nm, funs)
            ar = (nth(1, rec) if pairp(rec) else -1)
            if al_eq(mode, sym("zero")):
                if (numberp(ar) and al_num_eq(ar, 0)):
                    return xa_air_m4b_exports_arity_loop(tail(names), cmod, funs, mode)
                else:
                    return None
            elif (numberp(ar) and (al_num_eq(ar, 2) or al_num_eq(ar, -1))):
                return True
            else:
                return xa_air_m4b_exports_arity_loop(tail(names), cmod, funs, mode)

# True when every exported function in `cmod` has fixed arity 0 (so CLI argument flags cannot invoke any export).
def xa_air_m4b_exports_all_zero_p(cmod):
    return (
        xa_air_m4b_exports_arity_loop(xa_cmod_xcmfunord(cmod), cmod, xa_cmod_xcmfuns(cmod), sym("zero"))
        if (not (cmod is None))
        else None
    )

# True when at least one exported function in `cmod` can serve as a 2-arg `--repl-step` handler (arity 2 or variadic).
def xa_air_m4b_exports_has_repl_step_p(cmod):
    return (
        xa_air_m4b_exports_arity_loop(xa_cmod_xcmfunord(cmod), cmod, xa_cmod_xcmfuns(cmod), sym("repl"))
        if (not (cmod is None))
        else None
    )

# Compute the shaken x86-64 trampoline bitmask from `cli-main-p`, kept runtime set `rt-kept`, `u-refs`, and `bclo-refs0`.
def xa_air_m4b_tramp_mask_from_kept(cli_main_p, rt_kept, u_refs, bclo_refs0):
    m0 = (1 if al_truthy(cli_main_p) else 0)
    m1 = ((m0 | 2) if al_truthy(xa_sb_has_p("rt_gc_run", rt_kept)) else m0)
    try_p = al_or(
        xa_sb_has_p("rt_b_xa_try", rt_kept),
        lambda: al_or(
            xa_air_rt_refs_use_try_p(u_refs),
            lambda: al_or(
                xa_sb_has_p("rt_w2p_try_fresh_arena", rt_kept),
                lambda: xa_sb_has_p("rt_w2p_exec_future_inline_try", rt_kept)
            )
        )
    )
    catch_p = (
        al_or(
            xa_sb_has_p("rt_catch_barrier", rt_kept),
            lambda: al_or(
                xa_sb_has_p("rt_unwind_return", rt_kept),
                lambda: al_or(
                    xa_sb_has_p("rt_bad_ret", rt_kept),
                    lambda: al_or(
                        xa_sb_has_p("rt_w2p_call_clo_barrier", rt_kept),
                        lambda: al_or(
                            xa_air_rt_in_list_p("rt_catch_barrier", u_refs),
                            lambda: xa_air_rt_in_list_p("rt_unwind_return", u_refs)
                        )
                    )
                )
            )
        )
        if (not al_truthy(try_p))
        else None
    )
    m2 = ((m1 | 4) if al_truthy(try_p) else ((m1 | 1024) if al_truthy(catch_p) else m1))
    m3 = (
        (m2 | 8)
        if (al_truthy(xa_sb_has_p("rt_clone_thread", rt_kept)) or
            al_truthy(xa_sb_has_p("rt_pal_spawn_thread", rt_kept)) or
            al_truthy(xa_sb_has_p("rt_pal_thread_spawn", rt_kept)))
        else m2
    )
    m4 = (
        (m3 | 32)
        if (al_truthy(xa_sb_has_p("rt_tail_guard", rt_kept)) or
            al_truthy(xa_sb_has_p("rt_tail_guard_chk", rt_kept)) or
            al_truthy(xa_air_rt_in_list_p("rt_tail_guard", u_refs)))
        else m3
    )
    m5 = (
        (m4 | 64)
        if (al_truthy(xa_sb_has_p("rt_call_clo_vec", rt_kept)) or
            al_truthy(xa_sb_has_p("rt_b_apply", rt_kept)) or
            al_truthy(xa_sb_has_p("rt_w1s_apply", rt_kept)) or
            al_truthy(xa_sb_has_p("rt_apply_list", rt_kept)) or
            al_truthy(xa_sb_has_p("rt_apply_list_plain", rt_kept)) or
            al_truthy(xa_sb_has_p("rt_w2p_task_vec_entry", rt_kept)) or
            al_truthy(xa_sb_has_p("rt_call_clo_task_vec", rt_kept)))
        else m4
    )
    m6 = (
        (m5 | 128)
        if (al_truthy(xa_sb_has_p("rt_b_cli_args", rt_kept)) or
            al_truthy(xa_air_rt_in_list_p("rt_b_cli_args", u_refs)) or
            al_truthy(xa_air_rt_in_list_p("rt_clo_cli_args", bclo_refs0)))
        else m5
    )
    sblj_p = (
        try_p
        if al_truthy(try_p)
        else al_or(
            xa_sb_has_p("rt_fatal_str", rt_kept),
            lambda: al_or(
                xa_sb_has_p("rt_b_error", rt_kept),
                lambda: al_or(
                    xa_sb_has_p("rt_w2s_error_uncaught", rt_kept),
                    lambda: al_or(
                        xa_sb_has_p("rt_sb_longjmp", rt_kept),
                        lambda: al_or(
                            xa_sb_has_p("rt_jit_invoke_tramp", rt_kept),
                            lambda: xa_sb_has_p("rt_w2p_actor_catch", rt_kept)
                        )
                    )
                )
            )
        )
    )
    m7 = ((m6 | 256) if al_truthy(sblj_p) else m6)
    m8 = (
        (m7 | 512)
        if (al_truthy(xa_sb_has_p("rt_crc32c_raw", rt_kept)) or
            al_truthy(xa_sb_has_p("rt_crc32c_hw", rt_kept)))
        else m7
    )
    m9 = (
        (m8 | 2048)
        if (al_truthy(xa_sb_has_p("rt_w1d_vec_writable", rt_kept)) or
            al_truthy(xa_sb_has_p("rt_x64_wr_slow", rt_kept)) or
            al_truthy(xa_air_rt_in_list_p("rt_w1d_vec_writable", u_refs)))
        else m8
    )
    m10 = (
        (m9 | 4096)
        if (al_truthy(xa_sb_has_p("rt_soft_f64_floor", rt_kept)) or
            al_truthy(xa_sb_has_p("rt_soft_f64_ceil", rt_kept)) or
            al_truthy(xa_sb_has_p("rt_soft_f64_trunc", rt_kept)) or
            al_truthy(xa_sb_has_p("rt_soft_f64_round", rt_kept)) or
            al_truthy(xa_sb_has_p("rt_b_f64_floor", rt_kept)) or
            al_truthy(xa_sb_has_p("rt_b_f64_ceil", rt_kept)) or
            al_truthy(xa_sb_has_p("rt_b_f64_trunc", rt_kept)) or
            al_truthy(xa_air_rt_in_list_p("rt_soft_f64_floor", u_refs)) or
            al_truthy(xa_air_rt_in_list_p("rt_soft_f64_ceil", u_refs)) or
            al_truthy(xa_air_rt_in_list_p("rt_soft_f64_trunc", u_refs)) or
            al_truthy(xa_air_rt_in_list_p("rt_has_sse41", u_refs)))
        else m9
    )
    if al_truthy(xa_air_rt_in_list_p("rt_has_avx512vl_dq", u_refs)):
        return (m10 | 8192)
    else:
        return m10

# Prove the startup lookup for export name `nm` succeeds using the exact export rules of `xa-build-user-data`.
def xa_air_m4b_export_p(cmod, nm):
    return (
        (
            (
                lambda exps:
                    (
                        al_bool((xa_sb_get_val(nm, xa_cmod_xcmlocals(cmod)) is None))
                        if (exps is None)
                        else xa_str_in_list_p(nm, exps)
                    )
            )(xa_cmod_xcmexports(cmod))
            if al_truthy(xa_str_in_list_p(nm, xa_cmod_xcmfunord(cmod)))
            else None
        )
        if al_truthy(xa_sb_has_p(nm, xa_cmod_xcmfuns(cmod)))
        else None
    )

# Prove the startup lookup succeeds using the same export rules as xa-build-user-data, not mere name presence.
def xa_air_m4b_main_export_p(cmod):
    return xa_air_m4b_export_p(cmod, "xa-cli-main")

# True when `cmod` exports both `--compile-daemon` hooks (`xa-daemon-prefix` and `xa-daemon-compile`).
def xa_air_m4b_daemon_export_p(cmod):
    return (
        xa_air_m4b_export_p(cmod, "xa-daemon-compile")
        if al_truthy(xa_air_m4b_export_p(cmod, "xa-daemon-prefix"))
        else None
    )

# Build the set of runtime functions directly called by M4b trampolines, quote/bignum init, and builtin closures for RT tree-shaking.
def xa_air_m4b_extra_roots_opts(cmod, bclo_refs, bclo_tbl, uses_jit_p):
    base = xa_air_m4b_static_rt_roots()
    r0a = (
        base
        if al_truthy(xa_air_m4b_main_export_p(cmod))
        else xa_rev_prepend(xa_air_m4b_generic_cli_roots(), base)
    )
    r0 = (
        cons("rt_sandbox_worker_main", cons("rt_w2s_jit_cli_exec", cons("rt_w2s_jit_cli_cleanup", r0a)))
        if al_truthy(uses_jit_p)
        else r0a
    )
    __th_1 = (r0 if (xa_cmod_xcmbigord(cmod) is None) else cons("rt_cstr_to_num", r0))
    __th_2 = xa_air_rt_scan_quos_roots(xa_cmod_xcmquos(cmod), None, __th_1)
    return xa_air_m4b_bclo_target_fns(bclo_refs, bclo_tbl, __th_2)

# True when the shaken runtime retains any SHA-256 routine that calls `rt_sha256_blocks_shani`.
# local
def xa_rt_shani_needed_p(rt_names):
    return xa_air_m4b_rt_shani_needed_p(rt_names)

# Emit minimal fallback stubs for shaken-out JIT/sandbox CLI entrypoints (`rt_sandbox_worker_main`, `rt_w2s_jit_cli_*`) in non-JIT M4b builds.
# `rt-names` is the name -> t membership map of the kept runtime routines.
def xa_air_m4b_nonjit_stubs_ir(rt_names):
    a0 = None
    a1 = (
        xa_asm(a0, label("rt_sandbox_worker_main"), mov_ri(7, 1), mov_ri(0, 231), syscall())
        if (xa_sb_has_p("rt_sandbox_worker_main", rt_names) is None)
        else a0
    )
    a2 = (
        xa_asm(a1, label("rt_w2s_jit_cli_exec"), mov_ri(7, 1), mov_ri(0, 231), syscall())
        if (not (al_truthy(xa_sb_has_p("rt_w2s_jit_cli_exec", rt_names)) or
            al_truthy(xa_sb_has_p("rt_aot_jit_cli_exec", rt_names))))
        else a1
    )
    a3 = (
        xa_asm(a2, label("rt_w2s_jit_cli_cleanup"), ret())
        if (xa_sb_has_p("rt_w2s_jit_cli_cleanup", rt_names) is None)
        else a2
    )
    base = reverse(xa_air_m4b_standalone_jit_stubs(xa_air_rt_standalone_jit_alts(), rt_names, a3))
    with_shani = (
        xa_append_fast(base, reverse(xa_air_m4b_tramp_shani_only_ir(None)))
        if al_truthy(xa_rt_shani_needed_p(rt_names))
        else base
    )
    with_aead = (
        xa_append_fast(with_shani, xa_rt_aead_x64_ir())
        if al_truthy(xa_rt_aead_needed_p(rt_names))
        else with_shani
    )
    with_ecc = (
        xa_append_fast(with_aead, xa_rt_ecc_x64_ir())
        if al_truthy(xa_rt_ecc_needed_p(rt_names))
        else with_aead
    )
    with_modexp = (
        xa_append_fast(with_ecc, xa_rt_modexp_x64_ir())
        if al_truthy(xa_rt_modexp_needed_p(rt_names))
        else with_ecc
    )
    if al_truthy(xa_rt_ffi_bmi2_needed_p(rt_names)):
        return xa_append_fast(with_modexp, xa_rt_ffi_bmi2_x64_ir())
    else:
        return with_modexp

# Emit the 16 `rt_err_i64_r0..15` compatibility stubs jumping to `rt_err_not_num` for JIT-emitted code in M4b binaries.
def xa_air_m4b_jit_err_i64_stubs(i, acc):
    if (i > 15):
        return acc
    else:
        return xa_air_m4b_jit_err_i64_stubs((i + 1), xa_asm(acc, label(("rt_err_i64_r" + str(i))), jmp("rt_err_not_num")))

# Emit JIT runtime compatibility bridges (`rt_bytes_notstr`, `rt_cons_slow`, `rt_f64_xmm0_to_int`, `rt_err_i64_r*`) and AEAD + ECC HW leaves for M4b.
def xa_air_m4b_jit_compat_ir():
    return xa_append_fast(
        reverse(
            xa_air_m4b_jit_err_i64_stubs(0, xa_asm(
                None,
                label("rt_bytes_notstr"),
                jmp("rt_err_not_str"),
                label("rt_f64_xmm0_to_int"),
                movq_rx(1, 0),
                shr_ri(1, 52),
                and_ri(1, 2047),
                cmp_ri(1, 2047),
                jcc("e", "rt_err_type"),
                cvttsd2si_rx(7, 0),
                mov_ri(1, 1),
                shl_ri(1, 63),
                cmp_rr(7, 1),
                jcc("ne", "rt_i64_to_val"),
                movq_rx(1, 0),
                mov_ri(2, 50144),
                shl_ri(2, 48),
                cmp_rr(1, 2),
                jcc("ne", "rt_err_type"),
                jmp("rt_i64_to_val")
            ))
        ),
        xa_append_fast(
            reverse(xa_air_m4b_tramp_shani_only_ir(None)),
            xa_append_fast(
                xa_rt_aead_x64_ir(),
                xa_append_fast(xa_rt_ecc_x64_ir(), xa_append_fast(xa_rt_modexp_x64_ir(), xa_rt_ffi_bmi2_x64_ir()))
            )
        )
    )

# Append unseen string references from `xs` into `acc` while updating the deduplication map `seen`.
def xa_air_m4b_dedup_refs_loop(xs, seen, acc):
    if (xs is None):
        return cons(seen, acc)
    else:
        x = head(xs)
        if (stringp(x) and (xa_sb_get(x, seen) is None)):
            return xa_air_m4b_dedup_refs_loop(tail(xs), xa_sb_put(x, True, seen), cons(x, acc))
        else:
            return xa_air_m4b_dedup_refs_loop(tail(xs), seen, acc)

# Scan newly prepended prefix `[cur .. stop)` of a bclo accumulator for full-runtime references in O(delta).
# local
def xa_air_m4b_any_full_rt_until_p(cur, stop):
    if ((cur is None) or al_eq(cur, stop)):
        return None
    elif al_truthy(xa_air_m4b_full_runtime_ref_p(head(cur))):
        return True
    else:
        return xa_air_m4b_any_full_rt_until_p(tail(cur), stop)

# Lower one fused worker chunk `hfuncs` through H-opt -> H2L -> L-opt -> optional `--profile` fid tag,
# collecting runtime-shaker refs, builtin-closure refs (or raw `"rt_clo_*"` candidates when `bclo-tbl` is `'raw`),
# optional `hrel` param metadata (`meta`), and JIT usage. Returns `(list lfuncs jit bseen bacc rt-acc meta)`.
# local
def xa_air_m4b_par_fused_lower_loop(hfuncs, data_kinds, bclo_tbl, jit_p, bclo_seen, bclo_acc, rt_seen, rt_acc, pctx, kd_ctx, meta, acc):
    if (hfuncs is None):
        return [reverse(acc), jit_p, bclo_seen, bclo_acc, rt_acc, meta]
    else:
        it = head(hfuncs)
        afn2 = (
            xa_air_opt_kd_apply_one(tail(it), kd_ctx)
            if al_eq(head(it), sym("ptw-l"))
            else xa_air_opt_kd_apply_one(
                xa_air_h2l_fn_with_data(xa_air_opt_h_fn_dk(it, data_kinds), data_kinds),
                kd_ctx
            )
        )
        meta1 = (None if (meta is None) else xa_air_m4b_hrel_meta_push(afn2, kd_ctx, meta))
        afn3 = (
            xa_air_m4b_opt_l_fn_post_ro(afn2, None)
            if al_eq(head(it), sym("ptw-l"))
            else xa_air_m4b_opt_l_fn(afn2)
        )
        afn4 = (afn3 if (pctx is None) else xa_air_attach_prof_fid_one(afn3, head(pctx), tail(pctx)))
        blks = xa_air_fn_blocks(afn3)
        nb = xa_air_v_nblks(blks)
        fn_refs = (None if al_truthy(jit_p) else xa_air_rt_shake_scan_blks(blks, 0, nb, None))
        br = (
            cons(bclo_seen, bclo_acc)
            if al_truthy(jit_p)
            else xa_air_m4b_collect_blks_bclos(blks, nb, bclo_tbl, bclo_seen, bclo_acc)
        )
        nb_seen = head(br)
        nb_acc = tail(br)
        jit1 = (
            jit_p
            if al_truthy(jit_p)
            else al_or(
                xa_air_rt_jit_fn_name_p(xa_air_fn_name(afn3)),
                lambda: al_or(
                    xa_air_m4b_any_full_runtime_ref_p(fn_refs),
                    lambda: xa_air_m4b_any_full_rt_until_p(nb_acc, bclo_acc)
                )
            )
        )
        rr = (
            cons(rt_seen, rt_acc)
            if al_truthy(jit1)
            else xa_air_m4b_dedup_refs_loop(fn_refs, rt_seen, rt_acc)
        )
        return xa_air_m4b_par_fused_lower_loop(tail(hfuncs), data_kinds, bclo_tbl, jit1, nb_seen, nb_acc, head(rr), tail(rr), pctx, kd_ctx, meta1, cons(afn4, acc))

# Compile and stream already-lowered chunk `lfuncs` with chunk-wide GC and no-heap-regs facts.
# local
def xa_air_m4b_par_fused_be_loop(lfuncs, fn_lbl_map, data_map, mod, sst, sdefs, target, nogc_fns, nhr_ctx):
    if (lfuncs is None):
        return [mod, sst, sdefs]
    else:
        res = xa_be_x64_compile_fn_with_facts_nhr(
            head(lfuncs),
            fn_lbl_map,
            data_map,
            mod,
            None,
            None,
            target,
            None,
            nogc_fns,
            nhr_ctx
        )
        if al_truthy(xa_air_err_p(res)):
            raise RuntimeError(tail(res))
        else:
            payload = tail(res)
            ir_list = nth(0, payload)
            new_mod = nth(1, payload)
            opt0 = xa_peephole_o2(ir_list)
            nq = xa_cmod_xcmquos(new_mod)
            qsl = (
                None
                if al_eq(nq, xa_cmod_xcmquos(mod))
                else xa_qs_new_lbls(nq, xa_cmod_xcmquos(mod), new_mod, None)
            )
            opt = (opt0 if (qsl is None) else xa_qs_rewrite_ir(opt0, qsl, None))
            streamed = xa_par_stream_fn(opt, sst, sdefs)
            nsst = head(streamed)
            nsdefs = tail(streamed)
            return xa_air_m4b_par_fused_be_loop(tail(lfuncs), fn_lbl_map, data_map, xa_par_reset_code(new_mod), nsst, nsdefs, target, nogc_fns, nhr_ctx)

# Fast 1-pass streaming fused M4b worker loop for known full-JIT builds (`jit-p` already true, `meta` nil), skipping dead
# runtime-shaker and builtin-closure scans per function while preserving exact output code and quote rewrites.
# local
def xa_air_m4b_par_fused_stream_jit_loop(hfuncs, data_kinds, fn_lbl_map, data_map, mod, sst, sdefs, target, ptw_nogc, nhr_ctx, bclo_seen, bclo_acc, rt_acc, pctx, kd_ctx):
    if (hfuncs is None):
        return [mod, sst, sdefs, True, bclo_seen, bclo_acc, rt_acc, None]
    else:
        it = head(hfuncs)
        afn2 = (
            (tail(it) if (kd_ctx is None) else xa_air_opt_kd_apply_one(tail(it), kd_ctx))
            if al_eq(head(it), sym("ptw-l"))
            else (
                lambda l0:
                    (l0 if (kd_ctx is None) else xa_air_opt_kd_apply_one(l0, kd_ctx))
            )(xa_air_h2l_fn_with_data(xa_air_opt_h_fn_dk(it, data_kinds), data_kinds))
        )
        afn3 = (
            xa_air_m4b_opt_l_fn_post_ro(afn2, None)
            if al_eq(head(it), sym("ptw-l"))
            else xa_air_m4b_opt_l_fn(afn2)
        )
        afn4 = (afn3 if (pctx is None) else xa_air_attach_prof_fid_one(afn3, head(pctx), tail(pctx)))
        res = xa_be_x64_compile_fn_with_facts_nhr(
            afn4,
            fn_lbl_map,
            data_map,
            mod,
            None,
            None,
            target,
            None,
            ptw_nogc,
            nhr_ctx
        )
        if al_truthy(xa_air_err_p(res)):
            raise RuntimeError(tail(res))
        else:
            payload = tail(res)
            ir_list = nth(0, payload)
            new_mod = nth(1, payload)
            opt0 = xa_peephole_o2(ir_list)
            nq = xa_cmod_xcmquos(new_mod)
            qsl = (
                None
                if al_eq(nq, xa_cmod_xcmquos(mod))
                else xa_qs_new_lbls(nq, xa_cmod_xcmquos(mod), new_mod, None)
            )
            opt = (opt0 if (qsl is None) else xa_qs_rewrite_ir(opt0, qsl, None))
            streamed = xa_par_stream_fn(opt, sst, sdefs)
            return xa_air_m4b_par_fused_stream_jit_loop(tail(hfuncs), data_kinds, fn_lbl_map, data_map, xa_par_reset_code(new_mod), head(streamed), tail(streamed), target, ptw_nogc, nhr_ctx, bclo_seen, bclo_acc, rt_acc, pctx, kd_ctx)

# Streaming 1-pass fused M4b worker loop for large chunks (>128 fns): drops each AIR-L function immediately after
# codegen so nursery/GC pressure stays O(1), while forwarding whole-PTW `ptw-nogc` + `nhr-ctx` facts.
# local
def xa_air_m4b_par_fused_stream_loop(hfuncs, data_kinds, fn_lbl_map, data_map, bclo_tbl, mod, sst, sdefs, target, ptw_nogc, nhr_ctx, jit_p, bclo_seen, bclo_acc, rt_seen, rt_acc, pctx, kd_ctx, meta):
    if (hfuncs is None):
        return [mod, sst, sdefs, jit_p, bclo_seen, bclo_acc, rt_acc, meta]
    elif (al_truthy(jit_p) and (meta is None)):
        return xa_air_m4b_par_fused_stream_jit_loop(hfuncs, data_kinds, fn_lbl_map, data_map, mod, sst, sdefs, target, ptw_nogc, nhr_ctx, bclo_seen, bclo_acc, rt_acc, pctx, kd_ctx)
    else:
        it = head(hfuncs)
        afn2 = (
            xa_air_opt_kd_apply_one(tail(it), kd_ctx)
            if al_eq(head(it), sym("ptw-l"))
            else xa_air_opt_kd_apply_one(
                xa_air_h2l_fn_with_data(xa_air_opt_h_fn_dk(it, data_kinds), data_kinds),
                kd_ctx
            )
        )
        meta1 = (None if (meta is None) else xa_air_m4b_hrel_meta_push(afn2, kd_ctx, meta))
        afn3 = (
            xa_air_m4b_opt_l_fn_post_ro(afn2, None)
            if al_eq(head(it), sym("ptw-l"))
            else xa_air_m4b_opt_l_fn(afn2)
        )
        afn4 = (afn3 if (pctx is None) else xa_air_attach_prof_fid_one(afn3, head(pctx), tail(pctx)))
        blks = xa_air_fn_blocks(afn3)
        nb = xa_air_v_nblks(blks)
        fn_refs = (None if al_truthy(jit_p) else xa_air_rt_shake_scan_blks(blks, 0, nb, None))
        br = (
            cons(bclo_seen, bclo_acc)
            if al_truthy(jit_p)
            else xa_air_m4b_collect_blks_bclos(blks, nb, bclo_tbl, bclo_seen, bclo_acc)
        )
        nb_seen = head(br)
        nb_acc = tail(br)
        jit1 = (
            jit_p
            if al_truthy(jit_p)
            else al_or(
                xa_air_rt_jit_fn_name_p(xa_air_fn_name(afn3)),
                lambda: al_or(
                    xa_air_m4b_any_full_runtime_ref_p(fn_refs),
                    lambda: xa_air_m4b_any_full_rt_until_p(nb_acc, bclo_acc)
                )
            )
        )
        rr = (
            cons(rt_seen, rt_acc)
            if al_truthy(jit1)
            else xa_air_m4b_dedup_refs_loop(fn_refs, rt_seen, rt_acc)
        )
        afn4b = (
            xa_air_opt_no_sb2_fn(afn4)
            if ((not al_truthy(jit_p)) and
                (not al_truthy(jit1)) and
                (not (kd_ctx is None)) and
                (xa_cmod_sandbox_p(mod) is None))
            else afn4
        )
        res = xa_be_x64_compile_fn_with_facts_nhr(
            afn4b,
            fn_lbl_map,
            data_map,
            mod,
            None,
            None,
            target,
            None,
            ptw_nogc,
            nhr_ctx
        )
        if al_truthy(xa_air_err_p(res)):
            raise RuntimeError(tail(res))
        else:
            payload = tail(res)
            ir_list = nth(0, payload)
            new_mod = nth(1, payload)
            opt0 = xa_peephole_o2(ir_list)
            nq = xa_cmod_xcmquos(new_mod)
            qsl = (
                None
                if al_eq(nq, xa_cmod_xcmquos(mod))
                else xa_qs_new_lbls(nq, xa_cmod_xcmquos(mod), new_mod, None)
            )
            opt = (opt0 if (qsl is None) else xa_qs_rewrite_ir(opt0, qsl, None))
            streamed = xa_par_stream_fn(opt, sst, sdefs)
            return xa_air_m4b_par_fused_stream_loop(tail(hfuncs), data_kinds, fn_lbl_map, data_map, bclo_tbl, xa_par_reset_code(new_mod), head(streamed), tail(streamed), target, ptw_nogc, nhr_ctx, jit1, nb_seen, nb_acc, head(rr), tail(rr), pctx, kd_ctx, meta1)

# Union two optional string-set maps (`a` and `b`), returning nil when both are empty.
# local
def xa_air_m4b_union_sets(a, b):
    if (a is None):
        return b
    elif (b is None):
        return a
    else:
        return xa_air_m4b_union_keys(map_keys(b), a)

# local
def xa_air_m4b_union_keys(ks, acc):
    if (ks is None):
        return acc
    else:
        return xa_air_m4b_union_keys(tail(ks), map_put(acc, head(ks), True))

# Merge chunk-local `nhr-ctx` with precomputed whole-PTW `nhr-m` (`nil` or map).
# local
def xa_air_m4b_merge_nhr_ctx(nhr_ctx, ptw_nhr, target):
    if (ptw_nhr is None):
        return nhr_ctx
    elif (pairp(nhr_ctx) and al_truthy(xa_cmod_map_p(head(nhr_ctx)))):
        return cons(xa_air_m4b_union_sets(head(nhr_ctx), ptw_nhr), tail(nhr_ctx))
    else:
        return cons(ptw_nhr, xa_air_ra_target_x64_for_nhr(target))

# Fused M4b worker inner loop with optional precomputed whole-PTW facts and optional `hrel` metadata capture (`want-meta`).
def xa_air_m4b_par_fused_chunk_loop_meta(hfuncs, data_kinds, fn_lbl_map, data_map, bclo_tbl, mod, sst, sdefs, target, jit_p, bclo_seen, bclo_acc, rt_seen, rt_acc, pctx, kd_ctx, ptw_facts, want_meta):
    ptw_nogc = (head(ptw_facts) if pairp(ptw_facts) else None)
    ptw_nhr = (tail(ptw_facts) if pairp(ptw_facts) else None)
    meta0 = ([sym("meta")] if al_truthy(want_meta) else None)
    if (xa_list_len(hfuncs) > 128):
        return xa_air_m4b_par_fused_stream_loop(hfuncs, data_kinds, fn_lbl_map, data_map, bclo_tbl, mod, sst, sdefs, target, ptw_nogc, (
            cons(sym("local"), xa_air_ra_target_x64_for_nhr(target))
            if (ptw_nhr is None)
            else cons(ptw_nhr, xa_air_ra_target_x64_for_nhr(target))
        ), jit_p, bclo_seen, bclo_acc, rt_seen, rt_acc, pctx, kd_ctx, meta0)
    else:
        lr = xa_air_m4b_par_fused_lower_loop(hfuncs, data_kinds, bclo_tbl, jit_p, bclo_seen, bclo_acc, rt_seen, rt_acc, pctx, kd_ctx, meta0, None)
        lfuncs0 = nth(0, lr)
        lfuncs = (
            xa_air_opt_no_sb2_fns(lfuncs0, None)
            if ((not al_truthy(jit_p)) and
                (not al_truthy(nth(1, lr))) and
                (not (kd_ctx is None)) and
                (xa_cmod_sandbox_p(mod) is None))
            else lfuncs0
        )
        nogc_fns = xa_air_m4b_union_sets(xa_be_x64_compute_nogc_fns(lfuncs), ptw_nogc)
        nhr_ctx = xa_air_m4b_merge_nhr_ctx(xa_be_x64_mk_nhr_ctx(lfuncs, target), ptw_nhr, target)
        br = xa_air_m4b_par_fused_be_loop(lfuncs, fn_lbl_map, data_map, mod, sst, sdefs, target, nogc_fns, nhr_ctx)
        return [nth(0, br), nth(1, br), nth(2, br), nth(1, lr), nth(2, lr), nth(3, lr), nth(4, lr), nth(5, lr)]

# Fused M4b worker inner loop with optional precomputed whole-PTW `(ptw-nogc . ptw-nhr)` facts.
def xa_air_m4b_par_fused_chunk_loop_ex(hfuncs, data_kinds, fn_lbl_map, data_map, bclo_tbl, mod, sst, sdefs, target, jit_p, bclo_seen, bclo_acc, rt_seen, rt_acc, pctx, kd_ctx, ptw_facts):
    return xa_air_m4b_par_fused_chunk_loop_meta(hfuncs, data_kinds, fn_lbl_map, data_map, bclo_tbl, mod, sst, sdefs, target, jit_p, bclo_seen, bclo_acc, rt_seen, rt_acc, pctx, kd_ctx, ptw_facts, None)

# Fused M4b worker inner loop (wrapper without precomputed PTW facts).
def xa_air_m4b_par_fused_chunk_loop(hfuncs, data_kinds, fn_lbl_map, data_map, bclo_tbl, mod, sst, sdefs, target, jit_p, bclo_seen, bclo_acc, rt_seen, rt_acc, pctx, kd_ctx):
    return xa_air_m4b_par_fused_chunk_loop_ex(hfuncs, data_kinds, fn_lbl_map, data_map, bclo_tbl, mod, sst, sdefs, target, jit_p, bclo_seen, bclo_acc, rt_seen, rt_acc, pctx, kd_ctx, None)

# Whether source-level instrumentation requires preserving M4b calls as written.
def xa_air_m4b_no_inline_p(cmod, prof):
    return (prof if al_truthy(prof) else al_or(xa_cmod_trace_fn(cmod), lambda: xa_cmod_contracts_p(cmod)))

# Find private inlinees using the -O2 inliner's 95-node AST screen, without admitting a self-recursive peel.
def xa_air_m4b_inline_candidates(names, funs, counts, utbl, acc):
    if (names is None):
        return acc
    else:
        name = head(names)
        count = xa_o2_cc_get(name, counts)
        rec = xa_sb_get_val(name, funs)
        body = nth(3, rec)
        uniq = tail(xa_uq_utbl_get(name, utbl))
        cost = (
            xa_o2_inline_ast_loop(body, name, funs, 0, 0, 0)
            if ((count > 0) and
                (count <= 3) and
                (nth(1, rec) <= 6) and
                pairp(body) and
                (tail(body) is None) and
                (uniq is None))
            else None
        )
        return xa_air_m4b_inline_candidates(tail(names), funs, counts, utbl, (
            map_put(acc, name, count)
            if (al_truthy(cost) and al_num_eq(nth(1, cost), 0) and (al_num_eq(count, 1) or (head(cost) <= 35)))
            else acc
        ))

# Thin inlinee screen over every definition the private screen did not pick: called at least once, non-recursive, at
# most 8 parameters, none unique, and a single-form body of at most 16 AST nodes (accessor-style getters and the thin
# wrappers a module exports over its private kernels). Maps a private name to 0 and any other name to -1; the lowered
# body must still fit the thin AIR budget (`xa-air-m4b-thin-fits-p`).
# local
def xa_air_m4b_inline_thin_cands(names, funs, counts, utbl, privs, acc):
    if (names is None):
        return acc
    else:
        name = head(names)
        rec = xa_sb_get_val(name, funs)
        body = nth(3, rec)
        cost = (
            xa_o2_inline_ast_loop(body, name, funs, 0, 0, 0)
            if ((not (name in acc)) and
                (xa_o2_cc_get(name, counts) > 0) and
                numberp(nth(1, rec)) and
                (nth(1, rec) <= 8) and
                pairp(body) and
                (tail(body) is None) and
                (tail(xa_uq_utbl_get(name, utbl)) is None))
            else None
        )
        return xa_air_m4b_inline_thin_cands(tail(names), funs, counts, utbl, privs, (
            map_put(acc, name, (0 if al_truthy(xa_sb_has_p(name, privs)) else -1))
            if (al_truthy(cost) and
                al_num_eq(nth(1, cost), 0) and
                (head(cost) <= (28 if al_truthy(xa_sb_has_p(name, privs)) else 16)))
            else acc
        ))

# Reuse the -O2 inliner's call-site cost estimate for private callees (count >= 1) and add the thin screen's entries
# (0 for private, -1 for exported names). Dead-definition removal separately proves there are no references.
def xa_air_m4b_inline_plan(cmod):
    locals = xa_cmod_xcmlocals(cmod)
    names = xa_cmod_xcmfunord(cmod)
    exports = xa_build_name_set(xa_cmod_xcmexports(cmod), None)
    private = xa_air_m4b_inline_private(names, locals, exports, None)
    funs = xa_cmod_xcmfuns(cmod)
    utbl = xa_cmod_utbl(cmod)
    counts = xa_o2_cc_defuns(names, funs, xa_o2_cc_scan(xa_cmod_xcmtops(cmod), "", funs, {}))
    return xa_air_m4b_inline_thin_cands(names, funs, counts, utbl, xa_build_name_set(private, None), ({} if (private is None) else xa_air_m4b_inline_candidates(private, funs, counts, utbl, {})))

# Collect only private definitions which are not named in an explicit export list.
def xa_air_m4b_inline_private(names, locals, exports, acc):
    if (names is None):
        return reverse(acc)
    else:
        name = head(names)
        return xa_air_m4b_inline_private(tail(names), locals, exports, (
            cons(name, acc)
            if (al_truthy(xa_sb_get_val(name, locals)) and (not al_truthy(xa_sb_has_p(name, exports))))
            else acc
        ))

# Reject context-sensitive ops and ownership facts before reusing the AIR-H instruction cloner.
def xa_air_m4b_inline_safe_insts(insts, i, n, vt, kinds):
    if (i >= n):
        return True
    else:
        ins = al_at(insts, i)
        op = xa_air_inst_op(ins)
        return (
            (
                (
                    (
                        (
                            xa_air_m4b_inline_safe_insts(insts, al_wrap((i + 1)), n, vt, kinds)
                            if al_truthy(xa_air_m4b_inline_data_ok_p(xa_air_inst_args(ins), kinds))
                            else None
                        )
                        if (not al_truthy(xa_air_opt_h_inline_dsts_unique_p(xa_air_inst_dsts(ins), vt)))
                        else None
                    )
                    if (not al_truthy(xa_air_v_has_fact_p(xa_air_inst_facts(ins), "unique")))
                    else None
                )
                if (not al_truthy(xa_air_v_is_consuming_p(ins)))
                else None
            )
            if (not (al_equal(op, "h.catch.enter") or
                al_equal(op, "h.catch.exit") or
                al_equal(op, "h.arena.enter") or
                al_equal(op, "h.arena.exit") or
                al_equal(op, "h.clo.new") or
                al_equal(op, "h.case") or
                al_equal(op, "call.clo") or
                al_equal(op, "h.mv.call") or
                (al_equal(op, "call.rt") and
                    al_truthy(xa_air_v_fbip_rt_p(xa_air_v_callee_name(xa_air_inst_args(ins)))))))
            else None
        )

# `xa-air-opt-h-inline-data-ok-p` that also admits a boxed `f64` literal (immutable shared data, as the single M4b data
# list makes every label module-wide), so an `f64` kernel comparing against `0.0` stays inlinable.
# local
def xa_air_m4b_inline_data_ok_p(args, kinds):
    if (args is None):
        return True
    elif (al_eq(xa_air_v_op_tag(head(args)), sym("imm-data")) and
        al_equal(kinds.get(str(xa_air_v_op_arg1(head(args)))), "f64")):
        return xa_air_m4b_inline_data_ok_p(tail(args), kinds)
    elif al_truthy(xa_air_opt_h_inline_data_ok_p([head(args)], kinds)):
        return xa_air_m4b_inline_data_ok_p(tail(args), kinds)
    else:
        return None

# Normalize a fixed-width forwarding tail call so each cloned exit can jump to the caller's continuation.
def xa_air_m4b_inline_returning_block(blk, sigs, nrets, rets, used, next):
    term = xa_air_blk_term(blk)
    args = xa_air_term_args(term)
    op = xa_air_term_op(term)
    sig = (xa_sb_get_val(xa_air_v_callee_name(args), sigs) if al_equal(op, "tailcall") else None)
    tret = (
        tail(nth(5, sig))
        if (al_truthy(sig) and (xa_list_len(sig) > 5) and pairp(nth(5, sig)))
        else "val"
    )
    if (not al_truthy(xa_air_v_tailcall_op_p(op))):
        return cons(blk, next)
    elif (al_truthy(sig) and
        (xa_air_term_attrs(term) is None) and
        al_num_eq(nth(1, sig), nrets) and
        ((al_num_eq(nrets, 1) and al_equal(tret, head(rets))) or
            ((nrets > 1) and al_truthy(nth(4, sig))))):
        fr = xa_air_m4b_inline_results(rets, used, next, None)
        dsts = head(fr)
        c = xa_air_mk_inst(
            dsts,
            "call",
            args,
            xa_air_m4b_inline_call_facts(sig, nrets, tret),
            xa_air_term_src(term),
            ([["mv-exact", True]] if (nrets > 1) else None)
        )
        insts = xa_air_blk_insts(blk)
        ni = xa_air_list_to_vec(reverse(cons(c, xa_air_opt_vec_to_rev_list(insts, 0, al_len(insts), None))))
        ret = xa_air_mk_term("ret", xa_air_m4b_inline_result_ops(dsts, None), xa_air_term_src(term), None)
        return cons(
            xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                ni,
                ret,
                xa_air_blk_attrs(blk)
            ),
            tail(fr)
        )
    else:
        return None

# The fact a normalized single-value `val` tail call's result carries: the one its target's single return guard proves
# (as `xa-air-l-emit-call1` gives every direct call), so a join of an inlined chain keeps the result's `f64` kind.
# local
def xa_air_m4b_inline_call_facts(sig, nrets, tret):
    rg = (nth(3, sig) if (al_num_eq(nrets, 1) and al_equal(tret, "val")) else None)
    f = (xa_air_l_retguard_fact(head(rg)) if (pairp(rg) and (tail(rg) is None)) else None)
    if (f is None):
        return None
    else:
        return [f]

# Make collision-free AIR destinations preserving exact return types for a fixed-width tail call.
def xa_air_m4b_inline_results(rets, used, next, acc):
    if (rets is None):
        return cons(reverse(acc), next)
    else:
        fr = xa_air_opt_fresh_var("inlret", next, used)
        return xa_air_m4b_inline_results(tail(rets), used, tail(fr), cons([head(fr), head(rets)], acc))

# Project SSA variables from a fixed-width result list.
def xa_air_m4b_inline_result_ops(dsts, acc):
    if (dsts is None):
        return reverse(acc)
    else:
        return xa_air_m4b_inline_result_ops(tail(dsts), cons([sym("var"), head(head(dsts))], acc))

# Validate an acyclic lowered body and normalize its fixed-width exits for the existing AIR cloner.
def xa_air_m4b_inline_callee_blocks(blocks, i, n, vt, kinds, sigs, nrets, rets, next, acc):
    if (i >= n):
        return reverse(acc)
    else:
        blk = al_at(blocks, i)
        ins = xa_air_blk_insts(blk)
        term = xa_air_blk_term(blk)
        op = xa_air_term_op(term)
        if ((not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))) and
            al_truthy(xa_air_opt_h_inline_params_ok_p(xa_air_blk_params(blk), vt)) and
            al_truthy(xa_air_m4b_inline_safe_insts(ins, 0, al_len(ins), vt, kinds)) and
            al_truthy((
                (
                    al_bool((xa_air_term_attrs(term) is None)) and
                    al_bool(al_num_eq(xa_list_len(xa_air_term_args(term)), nrets))
                )
                if al_equal(op, "ret")
                else (
                    True
                    if al_equal(op, "jump")
                    else (
                        True
                        if al_equal(op, "br")
                        else (
                            True
                            if al_equal(op, "switch")
                            else (True if al_equal(op, "trap") else xa_air_v_tailcall_op_p(op))
                        )
                    )
                )
            ))):
            r = xa_air_m4b_inline_returning_block(blk, sigs, nrets, rets, vt, next)
            if al_truthy(r):
                return xa_air_m4b_inline_callee_blocks(blocks, al_wrap((i + 1)), n, vt, kinds, sigs, nrets, rets, tail(r), cons(head(r), acc))
            else:
                return None
        else:
            return None

# Index private fixed-width callees with bounded, acyclic AIR bodies; keep all of their lowered type checks. A callee
# must also pass xa-air-m4b-inline-capfree-p (`fmap` maps names to functions), so a clone never moves a capability.
def xa_air_m4b_inline_air_candidates(fns, plan, sigs, kinds, fmap, acc):
    if (fns is None):
        return acc
    else:
        fn = head(fns)
        name = xa_air_fn_name(fn)
        sig = (xa_sb_get_val(name, sigs) if (name in plan) else None)
        blocks = xa_air_fn_blocks(fn)
        nb = al_len(blocks)
        rets = xa_air_fn_rets(fn)
        nrets = (nth(1, sig) if al_truthy(sig) else 0)
        new = (
            xa_air_m4b_inline_callee_blocks(blocks, 0, nb, xa_air_fn_valtbl(fn), kinds, sigs, nrets, rets, 0, None)
            if (al_truthy(sig) and
                (nrets > 0) and
                al_num_eq(xa_list_len(rets), nrets) and
                (al_num_eq(nrets, 1) or al_truthy(nth(4, sig))) and
                (nb <= 16) and
                al_num_eq(xa_air_fn_caps(fn), 0) and
                (not al_truthy(xa_air_opt_h_inline_fn_forbidden_attr_p(fn))) and
                al_truthy(xa_air_opt_h_inline_acyclic_p(blocks, xa_air_fn_blkidx(fn))) and
                al_truthy(xa_air_m4b_inline_capfree_p(fn, fmap)))
            else None
        )
        return xa_air_m4b_inline_air_candidates(tail(fns), plan, sigs, kinds, fmap, (
            map_put(acc, name, xa_air_opt_rebuild_fn(fn, xa_air_list_to_vec(new)))
            if al_truthy(new)
            else acc
        ))

# True when `fn` is pure under an empty capability grant: the AIR verifier's capability walk (xa-air-v-caps-eff-blks,
# zero caps, unprivileged) finds no `(cap ...)` / `(caps ...)` attribute, privileged op, unproven-pure dynamic call or
# call of a function holding a capability (`fmap` maps names to functions). Inlining such a body into any caller,
# under any `--caps` grant, adds no capability use to it.
# local
def xa_air_m4b_inline_capfree_p(fn, fmap):
    bs = xa_air_fn_blocks(fn)
    return al_bool((tail(xa_air_v_caps_eff_blks(bs, 0, al_len(bs), None, 0, fmap, xa_air_fn_name(fn), 0, None)) is None))

# The inline plan `acc` with the raw worker of each dual-entry function among `names` (the xa-air-l-dual-target of its
# signature in `sigs`) given its wrapper's plan entry: every direct call of the function enters the worker, so the
# inliner takes the worker there, and a call site it skips still passes `f64` arguments unboxed.
# local
def xa_air_m4b_inline_plan_duals(names, sigs, acc):
    if (names is None):
        return acc
    else:
        w = xa_air_l_dual_target(xa_sb_get_val(head(names), sigs))
        return xa_air_m4b_inline_plan_duals(tail(names), sigs, (map_put(acc, w, acc.get(head(names))) if stringp(w) else acc))

# Thin AIR budget: a normalized private `def-` inlinee of at most 20 instructions over at most 10 blocks (or an
# exported cross-module thin callee of at most 8 instructions over at most 8 blocks).
# local
def xa_air_m4b_thin_fits_p(fn, priv_p):
    blocks = xa_air_fn_blocks(fn)
    return (
        al_bool((al_len(blocks) <= (10 if al_truthy(priv_p) else 8))) and
        al_bool((xa_air_opt_h_inline_count_insts_blks(blocks, 0, al_len(blocks), 0) <= (20 if al_truthy(priv_p) else 8)))
    )

# Split the normalized candidates `cands` (names `names`): thin ones join the thin set and inline under the per-caller
# thin cap, other ones stay only when the private screen picked them (plan count >= 1). Returns `(cands . thin)`.
# local
def xa_air_m4b_inline_thin_split(names, cands, plan, acc, thin):
    if (names is None):
        return cons(acc, thin)
    else:
        nm = head(names)
        fn = cands.get(nm)
        pv = plan.get(nm)
        tp = xa_air_m4b_thin_fits_p(fn, (numberp(pv) and al_bool((pv >= 0))))
        return xa_air_m4b_inline_thin_split(tail(names), cands, plan, (map_put(acc, nm, fn) if (al_truthy(tp) or (numberp(pv) and (pv > 0))) else acc), (map_put(thin, nm, True) if al_truthy(tp) else thin))

# The entries of map `m` whose names `keep` holds.
# local
def xa_air_m4b_inline_sub_map(names, m, keep, acc):
    if (names is None):
        return acc
    elif (head(names) in keep):
        return xa_air_m4b_inline_sub_map(tail(names), m, keep, map_put(acc, head(names), m.get(head(names))))
    else:
        return xa_air_m4b_inline_sub_map(tail(names), m, keep, acc)

# Collapse thin-to-thin chains once, keeping an expanded body within the private (28/14) or exported (16/12) cap.
# local
def xa_air_m4b_inline_thin_chain(names, cands, thin, tcands, plan, acc):
    if (names is None):
        return acc
    else:
        nm = head(names)
        fn = cands.get(nm)
        pv = plan.get(nm)
        priv_p = (numberp(pv) and al_bool((pv >= 0)))
        nf = (head(xa_air_m4b_inline_air_fns([fn], tcands, thin, None)) if (nm in thin) else fn)
        nbs = xa_air_fn_blocks(nf)
        return xa_air_m4b_inline_thin_chain(tail(names), cands, thin, tcands, plan, map_put(acc, nm, (
            nf
            if ((not al_eq(nf, fn)) and
                (al_len(nbs) <= (14 if al_truthy(priv_p) else 12)) and
                (xa_air_opt_h_inline_count_insts_blks(nbs, 0, al_len(nbs), 0) <= (28 if al_truthy(priv_p) else 16)))
            else fn
        )))

# Final candidate set for one compile: the private picks plus thin callees with their thin chains collapsed.
# Returns `(cands . thin)`.
# local
def xa_air_m4b_inline_final_cands(cands0, plan):
    ct = xa_air_m4b_inline_thin_split(map_keys(cands0), cands0, plan, {}, {})
    cands = head(ct)
    thin = tail(ct)
    if al_num_eq(al_len(thin), 0):
        return ct
    else:
        return cons(
            xa_air_m4b_inline_thin_chain(map_keys(cands), cands, thin, xa_air_m4b_inline_sub_map(map_keys(cands), cands, thin, {}), plan, {}),
            thin
        )

# Pick an ordinary direct call whose result ABI agrees exactly with the normalized inlinee.
def xa_air_m4b_inline_call_candidate(ins, caller, candidates):
    args = xa_air_inst_args(ins)
    name = (xa_air_v_callee_name(args) if al_equal(xa_air_inst_op(ins), "call") else None)
    cand = (
        candidates.get(name)
        if (al_truthy(name) and (not al_equal(name, xa_air_fn_name(caller))))
        else None
    )
    attrs = xa_air_inst_attrs(ins)
    dsts = xa_air_inst_dsts(ins)
    vt = xa_air_fn_valtbl(caller)
    if (al_truthy(cand) and
        ((attrs is None) or al_equal(attrs, [["mv-exact", True]])) and
        (not al_truthy(xa_air_v_has_fact_p(xa_air_inst_facts(ins), "unique"))) and
        (not al_truthy(xa_air_opt_h_inline_dsts_unique_p(dsts, vt))) and
        al_truthy(xa_air_opt_h_inline_dsts_match_p(dsts, xa_air_fn_rets(cand))) and
        al_truthy(xa_air_opt_h_inline_args_match_p(tail(args), xa_air_fn_params(cand), vt))):
        return cand
    else:
        return None

# Split the original block once per selected call. Never rescan a cloned body, including mutual recursion.
# `ctx` is `(vt cnt used-bnames b-cnt out n-private thin n-thin cold)`: at most 3 private and 16 thin sites per caller,
# and no thin site in a cold block (`cold` marks the original block being scanned), where inlining buys nothing.
def xa_air_m4b_inline_block(ins, i, n, cur_name, params, attrs, term, caller, candidates, acc, ctx):
    if (i >= n):
        return [
            cons(xa_air_mk_blk(0, cur_name, params, xa_air_list_to_vec(reverse(acc)), term, attrs), nth(4, ctx)),
            nth(0, ctx),
            nth(1, ctx),
            nth(2, ctx),
            nth(3, ctx),
            nth(5, ctx),
            nth(7, ctx)
        ]
    else:
        site = al_at(ins, i)
        cand0 = xa_air_m4b_inline_call_candidate(site, caller, candidates)
        thin_p = (al_bool((xa_air_fn_name(cand0) in nth(6, ctx))) if al_truthy(cand0) else None)
        cand = (None if (cand0 is None) else ((cand0 if ((nth(7, ctx) < 16) and (not al_truthy(nth(8, ctx)))) else None) if al_truthy(thin_p) else (cand0 if (nth(5, ctx) < 3) else None)))
        if (cand is None):
            return xa_air_m4b_inline_block(ins, al_wrap((i + 1)), n, cur_name, params, attrs, term, caller, candidates, cons(site, acc), ctx)
        else:
            blocks = xa_air_fn_blocks(cand)
            src = xa_air_inst_src(site)
            abn = xa_air_opt_h_inline_alloc_bnames(blocks, 0, al_len(blocks), nth(2, ctx), nth(3, ctx), {})
            bmap = nth(2, abn)
            post = xa_air_opt_fresh_var("inljoin", nth(1, abn), nth(0, abn))
            entry = bmap.get(xa_air_blk_name(al_at(blocks, 0)))
            args = tail(xa_air_inst_args(site))
            bp = xa_air_opt_h_inline_bind_params(
                xa_air_fn_params(cand),
                args,
                src,
                nth(0, ctx),
                xa_air_fn_valtbl(caller),
                nth(1, ctx),
                {},
                acc,
                0
            )
            jmp = xa_air_mk_term("jump", [[sym("blk-ref"), entry, None]], src, None)
            pre = xa_air_mk_blk(0, cur_name, params, xa_air_list_to_vec(reverse(nth(4, bp))), jmp, attrs)
            crpo = head(xa_air_opt_blks_rpo(blocks, xa_air_fn_blkidx(cand)))
            cl = xa_air_opt_h_inline_clone_blks_rpo(
                crpo,
                blocks,
                bmap,
                head(post),
                xa_dws_inl_ctx(src, xa_air_fn_name(cand), head(post)),
                nth(0, bp),
                nth(1, bp),
                nth(2, bp),
                nth(3, bp),
                0,
                {}
            )
            out = xa_air_m4b_inline_clones(nth(5, cl), 0, nth(4, cl), cons(pre, nth(4, ctx)))
            post_params = xa_air_m4b_inline_post_params(xa_air_inst_dsts(site), xa_air_inst_facts(site), None)
            next = [
                nth(0, cl),
                nth(2, cl),
                map_put(nth(0, abn), head(post), True),
                tail(post),
                out,
                (nth(5, ctx) if al_truthy(thin_p) else al_wrap((nth(5, ctx) + 1))),
                nth(6, ctx),
                (al_wrap((nth(7, ctx) + 1)) if al_truthy(thin_p) else nth(7, ctx)),
                nth(8, ctx)
            ]
            return xa_air_m4b_inline_block(ins, al_wrap((i + 1)), n, head(post), post_params, None, term, caller, candidates, None, next)

# Append cloned CFG blocks in RPO to the reversed output; rebuild assigns the final block IDs.
def xa_air_m4b_inline_clones(blks, i, n, acc):
    if (i >= n):
        return acc
    else:
        return xa_air_m4b_inline_clones(blks, al_wrap((i + 1)), n, cons(blks.get(i), acc))

# Bind the original call result names, including all MV slots, on the continuation block.
def xa_air_m4b_inline_post_params(dsts, facts, acc):
    if (dsts is None):
        return reverse(acc)
    else:
        d = head(dsts)
        return xa_air_m4b_inline_post_params(tail(dsts), facts, cons([xa_air_v_dst_name(d), xa_air_v_dst_type(d), facts], acc))

# Walk only original blocks and preserve the original function when no call was changed.
def xa_air_m4b_inline_blocks(blocks, i, n, caller, candidates, ctx):
    if (i >= n):
        if (al_num_eq(nth(5, ctx), 0) and al_num_eq(nth(7, ctx), 0)):
            return caller
        else:
            return xa_air_opt_rebuild_fn(caller, xa_air_list_to_vec(reverse(nth(4, ctx))))
    else:
        blk = al_at(blocks, i)
        ins = xa_air_blk_insts(blk)
        r = xa_air_m4b_inline_block(ins, 0, al_len(ins), xa_air_blk_name(blk), xa_air_blk_params(blk), xa_air_blk_attrs(blk), xa_air_blk_term(blk), caller, candidates, None, ctx)
        return xa_air_m4b_inline_blocks(blocks, al_wrap((i + 1)), n, caller, candidates, [
            nth(1, r),
            nth(2, r),
            nth(3, r),
            nth(4, r),
            nth(0, r),
            nth(5, r),
            nth(6, ctx),
            nth(6, r),
            (
                xa_air_v_has_attr_p(xa_air_blk_attrs(al_at(blocks, al_wrap((i + 1)))), "cold")
                if (al_wrap((i + 1)) < n)
                else None
            )
        ])

# Rewrite one caller with a small per-function expansion budget (`thin` names thin callees) and jump merging,
# skipping callers with zero matching `call` sites before allocating block-name maps.
def xa_air_m4b_inline_air_one(fn, candidates, thin):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    if ((nb <= 0) or
        (not al_truthy(xa_air_opt_h_inline_has_site_p(blocks, 0, nb, candidates, xa_air_fn_name(fn))))):
        return fn
    else:
        nf = xa_air_m4b_inline_blocks(blocks, 0, nb, fn, candidates, [
            xa_air_fn_valtbl(fn),
            0,
            xa_air_opt_h_inline_seed_bnames(blocks, 0, nb, {}),
            0,
            None,
            0,
            thin,
            0,
            xa_air_v_has_attr_p(xa_air_blk_attrs(al_at(blocks, 0)), "cold")
        ])
        if al_eq(nf, fn):
            return fn
        else:
            return xa_air_m4b_merge_jumps(nf)

# Rewrite callers with a small per-function expansion budget (`thin` names the thin callees), retaining original
# exported definitions.
def xa_air_m4b_inline_air_fns(fns, candidates, thin, acc):
    if (fns is None):
        return reverse(acc)
    else:
        return xa_air_m4b_inline_air_fns(tail(fns), candidates, thin, cons(xa_air_m4b_inline_air_one(head(fns), candidates, thin), acc))

# Count each terminator edge into a block (`blk-ref`, also inside `sw-arm`) in `cnt`.
# local
def xa_air_m4b_mj_count(ops, cnt):
    if (ops is None):
        return cnt
    elif (pairp(head(ops)) and al_eq(head(head(ops)), sym("blk-ref"))):
        o = cnt.get(nth(1, head(ops)))
        return xa_air_m4b_mj_count(tail(ops), map_put(cnt, nth(1, head(ops)), (1 if (o is None) else al_wrap((o + 1)))))
    elif (pairp(head(ops)) and al_eq(head(head(ops)), sym("sw-arm"))):
        return xa_air_m4b_mj_count(cons(nth(2, head(ops)), tail(ops)), cnt)
    else:
        return xa_air_m4b_mj_count(tail(ops), cnt)

# True when an instruction of `insts` from `i` on opens or closes a catch or arena region or names a block (`h.case`).
# local
def xa_air_m4b_mj_region_p(insts, i, n):
    if (i >= n):
        return None
    elif al_truthy((
        lambda op:
            (
                al_equal(op, "h.catch.enter") or
                (
                    al_equal(op, "h.catch.exit") or
                    (al_equal(op, "h.arena.enter") or (al_equal(op, "h.arena.exit") or al_equal(op, "h.case")))
                )
            )
    )(str(xa_air_inst_op(al_vec_ref(insts, i))))):
        return True
    else:
        return xa_air_m4b_mj_region_p(insts, al_wrap((i + 1)), n)

# True when no instruction of `insts` from `i` on is pinned (`h.refine` or a flag-4 op): the AIR verifier keeps those
# in the leading prefix of their own block, justified by its entry edge.
# local
def xa_air_m4b_mj_unpinned_p(insts, i, n):
    if (i >= n):
        return True
    elif al_truthy((
        lambda op:
            (
                lambda info:
                    (
                        al_bool((info is None)) or
                        (al_equal(str(op), "h.refine") or al_bool((not al_num_eq((xa_air_v_op_flags(info) & 4), 0))))
                    )
            )(xa_air_op_info(op))
    )(xa_air_inst_op(al_vec_ref(insts, i)))):
        return None
    else:
        return xa_air_m4b_mj_unpinned_p(insts, al_wrap((i + 1)), n)

# Predecessor-edge count of every block name, and whether some instruction opens a region or names a block (such a
# function is left alone). Returns `(cnt . region)`.
# local
def xa_air_m4b_mj_scan(blocks, b, nb, cnt, region):
    if (b >= nb):
        return cons(cnt, region)
    else:
        blk = al_vec_ref(blocks, b)
        term = xa_air_blk_term(blk)
        insts = xa_air_blk_insts(blk)
        return xa_air_m4b_mj_scan(blocks, al_wrap((b + 1)), nb, (cnt if (term is None) else xa_air_m4b_mj_count(xa_air_term_args(term), cnt)), (region if al_truthy(region) else xa_air_m4b_mj_region_p(insts, 0, al_len(insts))))

# True when every fact of `pfs` (a block parameter's facts) is `equal` to one of `afs` (its argument's facts).
# local
def xa_air_m4b_mj_facts_in_p(pfs, afs):
    if (pfs is None):
        return True
    elif al_truthy(xa_air_m4b_mj_mem_p(head(pfs), afs)):
        return xa_air_m4b_mj_facts_in_p(tail(pfs), afs)
    else:
        return None

# True when `x` is `equal` to an element of `xs`.
# local
def xa_air_m4b_mj_mem_p(x, xs):
    if (xs is None):
        return None
    elif al_equal(x, head(xs)):
        return True
    else:
        return xa_air_m4b_mj_mem_p(x, tail(xs))

# Facts value `nm` is known to carry: its value-table facts, plus the kind an `h.check` defining it proves (the check
# traps otherwise), which AIR-H facts only record later.
# local
def xa_air_m4b_mj_arg_facts(nm, vt, blocks):
    ve = xa_air_v_val_entry(nm, vt)
    fs = nth(2, ve)
    ins = (
        al_vec_ref(xa_air_blk_insts(al_vec_ref(blocks, nth(3, ve))), nth(4, ve))
        if (pairp(ve) and al_equal(nth(5, ve), "h.check") and numberp(nth(3, ve)) and numberp(nth(4, ve)))
        else None
    )
    a0 = (None if (ins is None) else head(xa_air_inst_args(ins)))
    k = (
        str(xa_air_v_op_arg1(a0))
        if (pairp(a0) and al_eq(xa_air_v_op_tag(a0), sym("imm-kind")))
        else None
    )
    if (k is None):
        return fs
    elif al_equal(k, "fix"):
        return cons("fix", fs)
    else:
        return cons(["kind", k], fs)

# Bind the parameters `ps` of a block being absorbed to its edge arguments `args` (resolved through the substitution
# built so far) in `subst`; nil when an argument is not a variable or is not known (`xa-air-m4b-mj-arg-facts`) to carry
# a fact its parameter carries, so no fact is ever lost.
# local
def xa_air_m4b_mj_bind(ps, args, vt, blocks, subst):
    a = (xa_air_opt_subst_resolve(head(args), subst, 0) if pairp(args) else None)
    if ((ps is None) and (args is None)):
        return subst
    elif ((ps is None) or (args is None)):
        return None
    elif (not al_eq(xa_air_v_op_tag(a), sym("var"))):
        return None
    elif (not al_truthy(xa_air_m4b_mj_facts_in_p(nth(2, head(ps)), xa_air_m4b_mj_arg_facts(xa_air_v_op_arg1(a), vt, blocks)))):
        return None
    else:
        return xa_air_m4b_mj_bind(tail(ps), tail(args), vt, blocks, map_put(subst, nth(0, head(ps)), a))

# Index of the block that terminator `term` of block `self` may absorb: the target of an unconditional `jump` that no
# other edge enters, holding no pinned instruction, and neither the entry, a handler nor a loop header; else nil.
# local
def xa_air_m4b_mj_target(term, self, entry, blocks, blkidx, cnt, absorbed):
    targs = (
        xa_air_term_args(term)
        if ((not (term is None)) and al_equal(str(xa_air_term_op(term)), "jump"))
        else None
    )
    r = (
        head(targs)
        if (pairp(targs) and
            (tail(targs) is None) and
            pairp(head(targs)) and
            al_eq(head(head(targs)), sym("blk-ref")))
        else None
    )
    nm = (None if (r is None) else nth(1, r))
    ci = (None if (nm is None) else blkidx.get(nm))
    c = (None if (ci is None) else al_vec_ref(blocks, ci))
    if ((not (c is None)) and
        (not al_equal(nm, self)) and
        (not al_equal(nm, entry)) and
        al_equal(cnt.get(nm), 1) and
        (not (ci in absorbed)) and
        (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(c), "handler"))) and
        (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(c), "loop-header"))) and
        al_truthy(xa_air_m4b_mj_unpinned_p(xa_air_blk_insts(c), 0, al_len(xa_air_blk_insts(c))))):
        return ci
    else:
        return None

# Absorb the chain of single-entry jump targets that follows block `self` (reversed instructions `insts-rev`, current
# terminator `term`), at most `fuel` blocks. Returns `(insts-rev term absorbed subst)`.
# local
def xa_air_m4b_mj_chain(self, insts_rev, term, blocks, blkidx, entry, cnt, vt, absorbed, subst, fuel):
    ci = (
        None
        if (fuel <= 0)
        else xa_air_m4b_mj_target(term, self, entry, blocks, blkidx, cnt, absorbed)
    )
    c = (None if (ci is None) else al_vec_ref(blocks, ci))
    s2 = (
        None
        if (c is None)
        else xa_air_m4b_mj_bind(xa_air_blk_params(c), nth(2, head(xa_air_term_args(term))), vt, blocks, subst)
    )
    if (s2 is None):
        return [insts_rev, term, absorbed, subst]
    else:
        return xa_air_m4b_mj_chain(self, xa_air_opt_vec_to_rev_list(xa_air_blk_insts(c), 0, al_len(xa_air_blk_insts(c)), insts_rev), xa_air_blk_term(c), blocks, blkidx, entry, cnt, vt, map_put(absorbed, ci, True), s2, al_wrap((fuel - 1)))

# Visit the blocks of `rpo` in order, each absorbing its chain (absorbed blocks are skipped; a block's only
# predecessor precedes it in RPO). Returns `(rewritten-map absorbed subst)`.
# local
def xa_air_m4b_mj_loop(rpo, blocks, blkidx, entry, cnt, vt, out, absorbed, subst):
    if (rpo is None):
        return [out, absorbed, subst]
    elif (head(rpo) in absorbed):
        return xa_air_m4b_mj_loop(tail(rpo), blocks, blkidx, entry, cnt, vt, out, absorbed, subst)
    else:
        b = head(rpo)
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        r = xa_air_m4b_mj_chain(xa_air_blk_name(blk), xa_air_opt_vec_to_rev_list(insts, 0, al_len(insts), None), xa_air_blk_term(blk), blocks, blkidx, entry, cnt, vt, absorbed, subst, 64)
        return xa_air_m4b_mj_loop(tail(rpo), blocks, blkidx, entry, cnt, vt, (
            out
            if al_eq(nth(1, r), xa_air_blk_term(blk))
            else map_put(out, b, xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                xa_air_list_to_vec(reverse(nth(0, r))),
                nth(1, r),
                xa_air_blk_attrs(blk)
            ))
        ), nth(2, r), nth(3, r))

# Blocks `b`..`nb`-1 with the rewritten ones of `out`, dropping the absorbed ones.
# local
def xa_air_m4b_mj_keep(blocks, b, nb, out, absorbed, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    elif (b in absorbed):
        return xa_air_m4b_mj_keep(blocks, al_wrap((b + 1)), nb, out, absorbed, acc)
    else:
        return xa_air_m4b_mj_keep(blocks, al_wrap((b + 1)), nb, out, absorbed, cons((lambda o: (al_vec_ref(blocks, b) if (o is None) else o))(out.get(b)), acc))

# In a function the M4b inliner rewrote, merge every block that a single unconditional `jump` enters into the block
# ending in that jump, binding its parameters to the edge arguments. Inlining splits the caller around each clone; this
# removes the split, the clone's entry-to-body hand-off and a single-return continuation, so the f64 join analysis
# (`xa-air-h2l-fp-select`) sees no single-entry parameter that would keep an inlined helper's float boxed. A function
# with a catch, arena or `h.case` region is left unchanged.
# local
def xa_air_m4b_merge_jumps(fn):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    blkidx = xa_air_fn_blkidx(fn)
    sc = xa_air_m4b_mj_scan(blocks, 0, nb, {}, None)
    r = (
        [None, {}, None]
        if al_truthy(tail(sc))
        else xa_air_m4b_mj_loop(head(xa_air_opt_blks_rpo(blocks, blkidx)), blocks, blkidx, xa_air_blk_name(blocks[0]), head(sc), xa_air_fn_valtbl(fn), {}, {}, {})
    )
    if al_num_eq(al_len(nth(1, r)), 0):
        return fn
    else:
        kept = xa_air_m4b_mj_keep(blocks, 0, nb, nth(0, r), nth(1, r), None)
        return xa_air_m4b_f64_clean(xa_air_opt_rebuild_fn(fn, xa_air_opt_apply_subst_blks(kept, 0, al_len(kept), nth(2, r), None)), None)

# Direct-spine AST node weight walker skipping atoms and single-tail pushes, capping at `lim`.
# local
def xa_air_expr_weight_walk(x, stk, w: int, lim: int) -> int:
    if (w >= lim):
        return w
    elif pairp(x):
        hd = head(x)
        tl = tail(x)
        if al_eq(hd, sym("quote")):
            w2 = al_wrap((w + 2))
            if ((w2 >= lim) or (stk is None)):
                return w2
            else:
                return xa_air_expr_weight_walk(head(stk), tail(stk), w2, lim)
        elif pairp(hd):
            return xa_air_expr_weight_walk(hd, (cons(tl, stk) if pairp(tl) else stk), al_wrap((w + 1)), lim)
        elif pairp(tl):
            return xa_air_expr_weight_walk(tl, stk, al_wrap((w + 1)), lim)
        elif (stk is None):
            return al_wrap((w + 1))
        else:
            return xa_air_expr_weight_walk(head(stk), tail(stk), al_wrap((w + 1)), lim)
    elif (stk is None):
        return w
    else:
        return xa_air_expr_weight_walk(head(stk), tail(stk), w, lim)

# Estimate unquoted AST node weight of an expression, skipping inside `(quote ...)` and capping at `lim`.
def xa_air_expr_weight_loop(stk, w, lim):
    if ((stk is None) or (w >= lim)):
        return w
    else:
        return xa_air_expr_weight_walk(head(stk), tail(stk), w, lim)

# Compute unquoted AST compilation weight for a scanned definition record `(fname params retcnt caps body ...)`.
def xa_air_def_weight(d):
    return xa_air_expr_weight_loop([nth(4, d)], 1, 2500)

# Sum AIR block instruction counts across a function's block vector to weight parallel compilation chunks.
def xa_air_hfn_blks_weight(blks, i, n, acc):
    if (i >= n):
        return acc
    else:
        return xa_air_hfn_blks_weight(blks, al_wrap((i + 1)), n, al_wrap((acc + al_wrap((2 + al_len(xa_air_blk_insts(al_at(blks, i))))))))

# Compute total AIR instruction weight for an already-lowered AIR-H function (or `'ptw-l` pre-lowered entry).
def xa_air_hfn_weight(afn):
    blks = xa_air_fn_blocks((tail(afn) if al_eq(head(afn), sym("ptw-l")) else afn))
    return xa_air_hfn_blks_weight(blks, 0, al_len(blks), 1)

# Sum total AIR-H instruction counts across a list of lowered functions for O(n) inline size guarding.
def xa_air_m4b_count_fns_insts(fns, acc):
    if (fns is None):
        return acc
    else:
        return xa_air_m4b_count_fns_insts(tail(fns), al_wrap((acc + xa_air_hfn_weight(head(fns)))))

# Stable descending merge of two `(weight . item)` lists sorted by non-increasing fixnum weight.
def xa_air_wmerge_desc(a, b, acc):
    if (a is None):
        return xa_rev_prepend(acc, b)
    elif (b is None):
        return xa_rev_prepend(acc, a)
    elif (head(head(a)) >= head(head(b))):
        return xa_air_wmerge_desc(tail(a), b, cons(head(a), acc))
    else:
        return xa_air_wmerge_desc(a, tail(b), cons(head(b), acc))

# Merge adjacent pairs of descending sorted runs into a single pass of bottom-up merge sort.
def xa_air_wmerge_pass_desc(runs, acc):
    if (runs is None):
        return reverse(acc)
    elif (tail(runs) is None):
        return reverse(cons(head(runs), acc))
    else:
        return xa_air_wmerge_pass_desc(tail(tail(runs)), cons(xa_air_wmerge_desc(head(runs), nth(1, runs), None), acc))

# Split `(weight . item)` pairs into maximal non-increasing runs for bottom-up natural merge sort.
def xa_air_wruns_desc(xs, cur_rev, runs):
    if (xs is None):
        return reverse((runs if (cur_rev is None) else cons(reverse(cur_rev), runs)))
    elif ((cur_rev is None) or (head(head(cur_rev)) >= head(head(xs)))):
        return xa_air_wruns_desc(tail(xs), cons(head(xs), cur_rev), runs)
    else:
        return xa_air_wruns_desc(tail(xs), [head(xs)], cons(reverse(cur_rev), runs))

# Repeatedly merge descending run lists until a single globally sorted list remains.
def xa_air_wmsort_runs_desc(runs):
    if (runs is None):
        return None
    elif (tail(runs) is None):
        return head(runs)
    else:
        return xa_air_wmsort_runs_desc(xa_air_wmerge_pass_desc(runs, None))

# Deterministically sort `(weight . item)` pairs by non-increasing fixnum weight (preserving input order on ties).
def xa_air_wsort_desc(xs):
    return xa_air_wmsort_runs_desc(xa_air_wruns_desc(xs, None, None))

# Attach unquoted AST weights to scanned defs in module order.
def xa_air_weight_defs_loop(defs, acc):
    if (defs is None):
        return reverse(acc)
    else:
        d = head(defs)
        return xa_air_weight_defs_loop(tail(defs), cons(cons(xa_air_def_weight(d), d), acc))

# Attach AIR instruction weights to lowered AIR-H functions in module order.
def xa_air_weight_hfns_loop(hfns, acc):
    if (hfns is None):
        return reverse(acc)
    else:
        f = head(hfns)
        return xa_air_weight_hfns_loop(tail(hfns), cons(cons(xa_air_hfn_weight(f), f), acc))

# Maps each pre-certification function name to its original weight so LPT chunking preserves exact baseline layout.
# local
# !unique: acc: !map, -> !map
def xa_air_hfn_weight_map(hfns, acc: dict[Any, Any]) -> dict[Any, Any]:
    if (hfns is None):
        return acc
    else:
        f = head(hfns)
        return xa_air_hfn_weight_map(tail(hfns), map_put(acc, xa_air_fn_name(f), xa_air_hfn_weight(f)))

# Pairs each function in `hfns` with its pre-certification weight from `wmap` (falling back to current weight).
# local
def xa_air_weight_hfns_orig_loop(hfns, wmap, acc):
    if (hfns is None):
        return reverse(acc)
    else:
        f = head(hfns)
        af = (tail(f) if al_eq(head(f), sym("ptw-l")) else f)
        w0 = wmap.get(xa_air_fn_name(af))
        return xa_air_weight_hfns_orig_loop(tail(hfns), wmap, cons(cons((xa_air_hfn_weight(af) if (w0 is None) else w0), f), acc))

# Find the bucket index in `[0, k)` with minimum current load (breaking ties by smallest index).
def xa_air_lpt_min_idx(loads, i, k, best_i, best_v):
    if (i >= k):
        return best_i
    else:
        v = al_vec_ref(loads, i)
        if (v < best_v):
            return xa_air_lpt_min_idx(loads, al_wrap((i + 1)), k, i, v)
        else:
            return xa_air_lpt_min_idx(loads, al_wrap((i + 1)), k, best_i, best_v)

# Greedily assign descending weighted items to the lightest of `k` buckets (deterministic LPT scheduling).
def xa_air_lpt_assign(witems, loads, bmap, k):
    if (witems is None):
        return cons(loads, bmap)
    else:
        wi = head(witems)
        w = head(wi)
        it = tail(wi)
        bi = xa_air_lpt_min_idx(loads, 1, k, 0, loads[0])
        nloads = i64_vec_set(loads, bi, al_wrap((al_vec_ref(loads, bi) + w)))
        cur = xa_sb_get_val(bi, bmap)
        nbmap = xa_sb_put(bi, cons(it, cur), bmap)
        return xa_air_lpt_assign(tail(witems), nloads, nbmap, k)

# Collect non-empty LPT buckets as `(load . forward-items)` pairs for heaviest-first work-stealing ordering.
def xa_air_lpt_collect(loads, bmap, i, k, acc):
    if (i >= k):
        return reverse(acc)
    else:
        rev = xa_sb_get_val(i, bmap)
        if (rev is None):
            return xa_air_lpt_collect(loads, bmap, al_wrap((i + 1)), k, acc)
        else:
            return xa_air_lpt_collect(loads, bmap, al_wrap((i + 1)), k, cons(cons(al_vec_ref(loads, i), reverse(rev)), acc))

# Strip total-load keys from sorted LPT buckets to produce the final chunk list (heaviest chunk first).
def xa_air_lpt_strip_loads(wbuckets, acc):
    if (wbuckets is None):
        return reverse(acc)
    else:
        return xa_air_lpt_strip_loads(tail(wbuckets), cons(tail(head(wbuckets)), acc))

# Scan `!i64-vec` `loads[i..k)` for the lightest bucket, update `loads` and `!map` `bmap` in place, and continue `xa-air-lpt-assign-u`.
# local
# !unique: loads: !i64-vec, bmap: !map
def xa_air_lpt_scan_u(witems, loads: list[int], bmap: dict[Any, Any], i: int, k: int, bi: int, bv: int):
    if (i >= k):
        wi = head(witems)
        nw = al_wrap((bv + head(wi)))
        cur = bmap.get(bi)
        return xa_air_lpt_assign_u(tail(witems), i64_vec_set(loads, bi, nw), map_put(bmap, bi, cons(tail(wi), cur)), k)
    else:
        v = al_vec_ref(loads, i)
        if (v < bv):
            return xa_air_lpt_scan_u(witems, loads, bmap, al_wrap((i + 1)), k, i, v)
        else:
            return xa_air_lpt_scan_u(witems, loads, bmap, al_wrap((i + 1)), k, bi, bv)

# Greedily assign descending weighted items to the lightest of `k` buckets using in-place `!i64-vec` and `!map` updates.
# local
# !unique: loads: !i64-vec, bmap: !map
def xa_air_lpt_assign_u(witems, loads: list[int], bmap: dict[Any, Any], k: int):
    if (witems is None):
        return cons(loads, bmap)
    else:
        v0 = loads[0]
        return xa_air_lpt_scan_u(witems, loads, bmap, 1, k, 0, v0)

# Partition weighted items into up to `nchunks` (clamped >= 1) deterministic LPT buckets ordered heaviest-first for `pmap-vec`.
def xa_air_lpt_partition(witems, nchunks):
    if (witems is None):
        return None
    else:
        n = xa_list_len(witems)
        nc = (1 if (nchunks < 1) else nchunks)
        k = (n if (n < nc) else nc)
        sorted = xa_air_wsort_desc(witems)
        loads: list[int] = ([0] * k)  # !unique
        bmap: dict[Any, Any] = {}  # !unique
        res = xa_air_lpt_assign_u(sorted, loads, bmap, k)
        raw_b = xa_air_lpt_collect(head(res), tail(res), 0, k, None)
        return xa_air_lpt_strip_loads(xa_air_wsort_desc(raw_b), None)

# Choose deterministic user chunk count: compiler-scale unified-JIT builds use 64 chunks so each chunk stays
# L3-resident inside the 16 MiB worker nursery and avoids wave-tail stragglers; all non-JIT builds keep exact layout.
def xa_air_choose_nchunks(n, unified_jit_p):
    if (al_truthy(unified_jit_p) and (n >= 4096)):
        return 64
    elif (n >= 256):
        return 16
    elif (n >= 48):
        if al_truthy(unified_jit_p):
            return 11
        else:
            return 12
    elif al_truthy(unified_jit_p):
        return 7
    else:
        return 8

# Lower a list of scanned definitions to AIR-H, using LPT-balanced parallel chunks from 64 defs on.
def xa_air_m4b_lower_defs_par(defs, sigs, top_fn, pure_clo):
    n = xa_list_len(defs)
    if (n >= 64):
        k = (16 if (n >= 160) else 8)
        chunks = xa_air_lpt_partition(xa_air_weight_defs_loop(defs, None), k)
        tasks = xa_air_mk_lower_tasks(chunks, 0, sigs, top_fn, pure_clo, None)
        return xa_air_merge_lower_chunks(pmap_vec(xa_air_par_lower_chunk, tasks), 0, None, None)
    else:
        r = xa_air_par_lower_chunk([0, defs, sigs, top_fn, pure_clo])
        if al_truthy(xa_air_err_p(r)):
            raise RuntimeError(tail(r))
        else:
            return tail(r)

# Pack LPT def chunks into a vector of `xa-air-par-lower-chunk` tasks with disjoint data-label base IDs.
def xa_air_mk_lower_tasks(chunks, idx, sigs, top_fn, pure_clo, acc):
    if (chunks is None):
        return xa_air_list_to_vec(reverse(acc))
    else:
        return xa_air_mk_lower_tasks(tail(chunks), al_wrap((idx + 1)), sigs, top_fn, pure_clo, cons([(al_wrap((idx + 1)) * 1000000), head(chunks), sigs, top_fn, pure_clo], acc))

# Prove a private definition has no remaining direct call, tail call, or closure reference.
def xa_air_m4b_inline_live_name(op, args, candidates, live):
    if (al_truthy(xa_air_v_call_op_p(op)) or al_equal(op, "h.clo.new")):
        name = xa_air_v_callee_name(args)
        if (name in candidates):
            return map_put(live, name, True)
        else:
            return live
    else:
        return live

# Accumulate candidate references in one lowered instruction vector.
def xa_air_m4b_inline_live_insts(ins, i, n, candidates, live):
    if (i >= n):
        return live
    else:
        in_ = al_at(ins, i)
        return xa_air_m4b_inline_live_insts(ins, al_wrap((i + 1)), n, candidates, xa_air_m4b_inline_live_name(xa_air_inst_op(in_), xa_air_inst_args(in_), candidates, live))

# Include terminators so a surviving tail call keeps its target and closure metadata.
def xa_air_m4b_inline_live_blocks(blocks, i, n, candidates, live):
    if (i >= n):
        return live
    else:
        b = al_at(blocks, i)
        ins = xa_air_blk_insts(b)
        term = xa_air_blk_term(b)
        next = xa_air_m4b_inline_live_name(xa_air_term_op(term), xa_air_term_args(term), candidates, live)
        return xa_air_m4b_inline_live_blocks(blocks, al_wrap((i + 1)), n, candidates, xa_air_m4b_inline_live_insts(ins, 0, al_len(ins), candidates, next))

# Scan all rewritten functions, including top-level and lifted closures, before filtering any definitions.
def xa_air_m4b_inline_live_fns(fns, candidates, live):
    if (fns is None):
        return live
    else:
        blocks = xa_air_fn_blocks(head(fns))
        return xa_air_m4b_inline_live_fns(tail(fns), candidates, xa_air_m4b_inline_live_blocks(blocks, 0, al_len(blocks), candidates, live))

# Keep emitted code in order; retain runtime hooks even when they have no source-level callers.
def xa_air_m4b_inline_shake_fns(fns, candidates, live, dead, kept):
    if (fns is None):
        return cons(reverse(kept), dead)
    else:
        fn = head(fns)
        name = xa_air_fn_name(fn)
        if ((name in candidates) and
            (not (name in live)) and
            (not al_truthy(xa_fp_std_hook_p(name))) and
            (not al_truthy(xa_air_rt_jit_fn_name_p(name)))):
            return xa_air_m4b_inline_shake_fns(tail(fns), candidates, live, map_put(dead, name, True), kept)
        else:
            return xa_air_m4b_inline_shake_fns(tail(fns), candidates, live, dead, cons(fn, kept))

# Drop closure and backtrace data for the private definitions removed from codegen.
def xa_air_m4b_inline_keep_ord(names, dead, acc):
    if (names is None):
        return reverse(acc)
    else:
        return xa_air_m4b_inline_keep_ord(tail(names), dead, (acc if (head(names) in dead) else cons(head(names), acc)))

# Keep just the codegen flags and literal IDs that M4b fused workers consume; the parent retains analysis state.
def xa_air_m4b_worker_cmod(mod, prof):
    return make_xa_cmod(
        None,
        None,
        xa_cmod_xcmid(mod),
        (xa_cmod_xcmfuns(mod) if al_truthy(prof) else None),
        None,
        None,
        None,
        None,
        None,
        xa_cmod_xcmsyms(mod),
        None,
        xa_cmod_xcmstrs(mod),
        None,
        xa_cmod_xcmbigs(mod),
        None,
        None,
        None,
        None,
        None,
        None,
        None,
        xa_cmod_xcmprof(mod),
        xa_cmod_xcmobjpfx(mod),
        xa_cmod_xcmpure(mod),
        xa_cmod_o2_p(mod),
        xa_cmod_xcmqlbls(mod),
        xa_cmod_xcmdbg(mod)
    )

# Fused M4b parallel worker: lowers a slice of defs to AIR, specializes known local closures when inline-p is set,
# registers lifted lambdas, and compiles each function into a packed x86-64 chunk.
def xa_air_m4b_par_fused_chunk(task):
    k = nth(0, task)
    base_id = nth(1, task)
    base_did = nth(2, task)
    chunk_defs = nth(3, task)
    cmodp = nth(4, task)
    fn_sigs = nth(5, task)
    flm_in = nth(6, task)
    fn_lbl_map0 = (
        flm_in
        if ((not (flm_in is None)) and (sym("xa-fpx-preconditions") in flm_in))
        else xa_be_x64_fpx_label_map(flm_in)
    )
    top_fn = nth(7, task)
    wopts = nth(8, task)
    init_jit_p = nth(0, wopts)
    prof = nth(1, wopts)
    inline_p = nth(2, wopts)
    pure_clo = nth(3, wopts)
    wt4 = tail(tail(tail(tail(wopts))))
    hoist_bclo = (head(wt4) if pairp(wt4) else None)
    hoist_tgt = (head(tail(wt4)) if (pairp(wt4) and pairp(tail(wt4))) else None)
    o1_ctx = (
        head(tail(tail(wt4)))
        if (pairp(wt4) and pairp(tail(wt4)) and pairp(tail(tail(wt4))))
        else None
    )
    st0 = xa_air_l_mk_st(fn_sigs, {}, None, base_did)
    st0a = xa_air_l_st_set_opts(st0, pure_clo, None, None, top_fn)
    lr = xa_air_l_lower_defs_loop(chunk_defs, st0a, None)
    if al_truthy(xa_air_err_p(lr)):
        raise RuntimeError(tail(lr))
    else:
        hfuncs0 = head(tail(lr))
        chunk_data = tail(tail(lr))
        leaf_data = (None if (o1_ctx is None) else nth(2, o1_ctx))
        dm0 = xa_air_build_data_map_loop(chunk_data, {})
        data_map = (dm0 if (leaf_data is None) else xa_air_build_data_map_loop(leaf_data, dm0))
        dk0 = xa_air_h2l_build_data_kinds(chunk_data, {})
        data_kinds = (dk0 if (leaf_data is None) else xa_air_h2l_build_data_kinds(leaf_data, dk0))
        hfuncs1 = (xa_air_opt_h_known_clo_local(hfuncs0) if al_truthy(inline_p) else (xa_air_m4b_o1_chunk_opt(hfuncs0, o1_ctx, data_kinds) if (not (o1_ctx is None)) else hfuncs0))
        objpfx = xa_cat3("_c", str(k), "_")
        fn_lbl_map = xa_air_reg_lifted_lams_pfx_loop(hfuncs1, fn_lbl_map0, objpfx, 0)
        m0 = xa_cmod_upd(
            cmodp,
            _code,
            None,
            _cold,
            None,
            _id,
            base_id,
            _lams,
            None,
            _symord,
            None,
            _strord,
            None,
            _bigord,
            None,
            _quos,
            None,
            _data,
            xa_air_emit_lam_clos_loop(hfuncs1, fn_lbl_map, top_fn, fn_lbl_map0, None),
            _dbg,
            xa_dws_dbg_worker(xa_cmod_xcmdbg(cmodp), base_id)
        )
        bclo_tbl = ({} if al_truthy(init_jit_p) else (hoist_bclo if (not (hoist_bclo is None)) else xa_air_rt_bclo_table()))
        target = (xa_air_ra_target_x64() if (hoist_tgt is None) else hoist_tgt)
        pctx = (None if (prof is None) else cons(xa_cmod_xcmfuns(m0), top_fn))
        res = xa_air_m4b_par_fused_chunk_loop(hfuncs1, data_kinds, fn_lbl_map, data_map, bclo_tbl, m0, xa_stream_new(0, None), None, target, init_jit_p, {}, None, {}, None, pctx, None)
        mf = nth(0, res)
        csst = nth(1, res)
        sdefs = nth(2, res)
        jit0 = nth(3, res)
        bseen0 = nth(4, res)
        bacc0 = nth(5, res)
        rt_refs = nth(6, res)
        b1 = (
            cons(bseen0, bacc0)
            if (al_truthy(jit0) or (chunk_data is None))
            else xa_air_m4b_scan_sexp_bclos(chunk_data, bclo_tbl, bseen0, bacc0)
        )
        mfd = xa_cmod_xcmdata(mf)
        mfq = xa_cmod_xcmquos(mf)
        b2 = (
            b1
            if (al_truthy(jit0) or (mfd is None))
            else xa_air_m4b_scan_sexp_bclos(mfd, bclo_tbl, head(b1), tail(b1))
        )
        b3 = (
            b2
            if (al_truthy(jit0) or (mfq is None))
            else xa_air_m4b_scan_sexp_bclos(mfq, bclo_tbl, head(b2), tail(b2))
        )
        bclos = (None if al_truthy(jit0) else reverse(tail(b3)))
        jit_f = (jit0 if al_truthy(jit0) else xa_air_m4b_any_full_runtime_ref_p(bclos))
        cpos0 = head(csst)
        cpad = (xa_align32_pad(cpos0) if al_truthy(xa_cmod_o2_p(mf)) else 0)
        cpos = al_wrap((cpos0 + cpad))
        cacc = xa_push_nops(cpad, nth(2, csst))
        packed = xa_par_pack_cacc(cacc, 0, None, None)
        pchunk = [
            cpos,
            nth(0, packed),
            nth(1, packed),
            nth(2, packed),
            sdefs,
            xa_cmod_xcmcold(mf),
            xa_cmod_xcmsymord(mf),
            xa_cmod_xcmstrord(mf),
            xa_cmod_xcmbigord(mf),
            mfq,
            mfd,
            xa_cmod_xcmdbg(mf)
        ]
        return [pchunk, jit_f, bclos, (None if al_truthy(jit_f) else rt_refs)]

# Sum cons-cell counts of all static quote images (`>= xa-qs-min-cells` cells) in `(qid . qv)` list `quos`.
# local
def xa_air_m4b_qs_cells_sum(quos, acc):
    if (quos is None):
        return acc
    else:
        qv = tail(head(quos))
        n = (xa_qs_cells_loop([qv], 0) if pairp(qv) else -1)
        return xa_air_m4b_qs_cells_sum(tail(quos), (al_wrap((acc + n)) if (n >= xa_qs_min_cells()) else acc))

# True when `call.rt` callee `rtn` always allocates and returns a fresh boxed `f64` value (`rt_b_f64` is excluded
# because it returns an existing `f64` argument unchanged, preserving `eq` identity).
# local
def xa_air_m4b_f64_rt_fresh_p(op, args):
    return (
        (
            (
                (
                    lambda rtn:
                        (
                            al_equal(rtn, "rt_b_f64_add") or
                            (
                                al_equal(rtn, "rt_b_f64_sub") or
                                (
                                    al_equal(rtn, "rt_b_f64_mul") or
                                    (
                                        al_equal(rtn, "rt_b_f64_div") or
                                        (
                                            al_equal(rtn, "rt_b_f64_sqrt") or
                                            (
                                                al_equal(rtn, "rt_b_f64_floor") or
                                                (
                                                    al_equal(rtn, "rt_b_f64_ceil") or
                                                    (
                                                        al_equal(rtn, "rt_b_f64_trunc") or
                                                        (al_equal(rtn, "rt_b_f64_vec_ref") or al_equal(rtn, "rt_b_f32_vec_ref"))
                                                    )
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                )(str(xa_air_v_op_arg1(head(args))))
                if al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))
                else None
            )
            if pairp(args)
            else None
        )
        if al_equal(op, "call.rt")
        else None
    )

# True when `call.rt` callee `rtn` is guaranteed to return a boxed `f64` value (may alias its input, e.g. `rt_b_f64`).
# local
def xa_air_m4b_f64_rt_known_p(op, args):
    return al_or(
        xa_air_m4b_f64_rt_fresh_p(op, args),
        lambda: (
            al_equal(op, "call.rt") and
            (
                pairp(args) and
                (
                    al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) and
                    al_equal(str(xa_air_v_op_arg1(head(args))), "rt_b_f64")
                )
            )
        )
    )

# True when instruction `(op args)` consumes boxed `f64` operands without observing `eq` identity or escaping them.
# When `allow-unbox-p` is nil, `h.f64.unbox` is treated as escaping so Rule 2(b) leaves box->unbox chains for Rule 1.
# local
def xa_air_m4b_f64_rt_safe_use_p(op, args, allow_unbox_p):
    return al_or(
        (al_equal(op, "h.f64.unbox") if al_truthy(allow_unbox_p) else None),
        lambda: (
            (
                (
                    (
                        lambda rtn:
                            (
                                al_equal(rtn, "rt_b_f64_add") or
                                (
                                    al_equal(rtn, "rt_b_f64_sub") or
                                    (
                                        al_equal(rtn, "rt_b_f64_mul") or
                                        (
                                            al_equal(rtn, "rt_b_f64_div") or
                                            (
                                                al_equal(rtn, "rt_b_f64_sqrt") or
                                                (
                                                    al_equal(rtn, "rt_b_f64_floor") or
                                                    (
                                                        al_equal(rtn, "rt_b_f64_ceil") or
                                                        (
                                                            al_equal(rtn, "rt_b_f64_trunc") or
                                                            (
                                                                al_equal(rtn, "rt_b_f64_lt") or
                                                                (
                                                                    al_equal(rtn, "rt_b_f64_gt") or
                                                                    (
                                                                        al_equal(rtn, "rt_b_f64_eq") or
                                                                        (
                                                                            al_equal(rtn, "rt_b_f64_to_int") or
                                                                            (al_equal(rtn, "rt_b_f64_vec_set") or al_equal(rtn, "rt_b_f32_vec_set"))
                                                                        )
                                                                    )
                                                                )
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                    )(str(xa_air_v_op_arg1(head(args))))
                    if al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))
                    else None
                )
                if pairp(args)
                else None
            )
            if al_equal(op, "call.rt")
            else None
        )
    )

# Record every variable referenced in operand list `ops` (including inside `blk-ref` and `sw-arm`) into `esc`.
# local
def xa_air_m4b_mark_ops(ops, esc):
    if (ops is None):
        return esc
    else:
        o = head(ops)
        tg = xa_air_v_op_tag(o)
        if al_eq(tg, sym("var")):
            return xa_air_m4b_mark_ops(tail(ops), map_put(esc, xa_air_v_op_arg1(o), True))
        elif al_eq(tg, sym("blk-ref")):
            return xa_air_m4b_mark_ops(xa_append_fast(nth(2, o), tail(ops)), esc)
        elif (pairp(o) and al_eq(head(o), sym("sw-arm"))):
            return xa_air_m4b_mark_ops(cons(nth(2, o), tail(ops)), esc)
        else:
            return xa_air_m4b_mark_ops(tail(ops), esc)

# Record operands of instructions that may escape or observe identity on a `val` into `esc`.
# local
def xa_air_m4b_f64_esc_insts(insts, i, n, allow_unbox_p, esc):
    if (i >= n):
        return esc
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        return xa_air_m4b_f64_esc_insts(insts, al_wrap((i + 1)), n, allow_unbox_p, (
            esc
            if al_truthy(xa_air_m4b_f64_rt_safe_use_p(op, args, allow_unbox_p))
            else xa_air_m4b_mark_ops(args, esc)
        ))

# Collect all variables in `blocks` that reach a terminator or any non-f64-consumer instruction.
# local
def xa_air_m4b_f64_esc_blks(blocks, b, nb, allow_unbox_p, esc):
    if (b >= nb):
        return esc
    else:
        blk = al_vec_ref(blocks, b)
        iv = xa_air_blk_insts(blk)
        term = xa_air_blk_term(blk)
        e1 = xa_air_m4b_f64_esc_insts(iv, 0, al_len(iv), allow_unbox_p, esc)
        e2 = (e1 if (term is None) else xa_air_m4b_mark_ops(xa_air_term_args(term), e1))
        return xa_air_m4b_f64_esc_blks(blocks, al_wrap((b + 1)), nb, allow_unbox_p, e2)

# Live use count of `nm` from incremental map `rem` (falling back to initial `uses`).
# local
def xa_air_m4b_live_use(nm, uses, rem):
    c0 = rem.get(nm)
    c = (uses.get(nm) if (c0 is None) else c0)
    if numberp(c):
        return c
    else:
        return 0

# Update live use counts `rem` when folding instruction `d0 -> tgt` that consumed operand `consumed`.
# local
def xa_air_m4b_transfer_uses(d0, consumed, tgt, uses, rem):
    dc = xa_air_m4b_live_use(d0, uses, rem)
    cc = xa_air_m4b_live_use(consumed, uses, rem)
    r1 = map_put(rem, consumed, al_wrap((cc - 1)))
    tc = xa_air_m4b_live_use(tgt, uses, r1)
    return map_put(r1, tgt, al_wrap((tc + dc)))

# Fast check for whether any instruction in `blocks` is `h.f64.box` or `h.f64.unbox`.
# local
def xa_air_m4b_has_f64_box_insts_p(insts, i, n):
    if (i >= n):
        return None
    elif al_truthy((
        lambda op:
            (al_equal(op, "h.f64.box") or al_equal(op, "h.f64.unbox"))
    )(str(xa_air_inst_op(al_vec_ref(insts, i))))):
        return True
    else:
        return xa_air_m4b_has_f64_box_insts_p(insts, al_wrap((i + 1)), n)

# Fast scan across all blocks of a function to skip `xa-air-m4b-f64-clean` with zero allocations when absent.
# local
def xa_air_m4b_has_f64_box_p(blocks, b, nb):
    if (b >= nb):
        return None
    else:
        iv = xa_air_blk_insts(al_vec_ref(blocks, b))
        if al_truthy(xa_air_m4b_has_f64_box_insts_p(iv, 0, al_len(iv))):
            return True
        else:
            return xa_air_m4b_has_f64_box_p(blocks, al_wrap((b + 1)), nb)

# Fold same-block `(h.f64.unbox (h.f64.box raw))` and `(h.f64.box (h.f64.unbox x))` roundtrips in one block.
# `st` is `(box-src unb-src fresh-f64 known-f64 rem cand-dead sub chg)`. Returns `(insts-vec rem cand-dead sub chg)`.
# local
def xa_air_m4b_f64_clean_insts(insts, i, n, vt, kinds, uses, esc, st, acc):
    if (i >= n):
        return [xa_air_list_to_vec(reverse(acc)), nth(4, st), nth(5, st), nth(6, st), nth(7, st)]
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        sub = nth(6, st)
        args0 = xa_air_inst_args(ins)
        args = (args0 if al_num_eq(al_len(sub), 0) else xa_air_opt_subst_ops(args0, sub, None))
        ins1 = (
            ins
            if al_eq(args, args0)
            else xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                xa_air_inst_op(ins),
                args,
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            )
        )
        ds = xa_air_inst_dsts(ins)
        d0 = (xa_air_v_dst_name(head(ds)) if (pairp(ds) and (tail(ds) is None)) else None)
        uq = al_or(
            xa_air_v_has_fact_p(xa_air_inst_facts(ins), "unique"),
            lambda: (xa_air_opt_h_inline_dsts_unique_p(ds, vt) if al_truthy(d0) else None)
        )
        a0v = (
            xa_air_v_op_arg1(head(args))
            if (pairp(args) and (tail(args) is None) and al_eq(xa_air_v_op_tag(head(args)), sym("var")))
            else None
        )
        if (al_truthy(d0) and
            (not al_truthy(uq)) and
            al_truthy(a0v) and
            al_equal(op, "h.f64.unbox") and
            (a0v in nth(0, st))):
            raw = (nth(0, st)).get(a0v)
            rem1 = xa_air_m4b_transfer_uses(d0, a0v, raw, uses, nth(4, st))
            return xa_air_m4b_f64_clean_insts(insts, al_wrap((i + 1)), n, vt, kinds, uses, esc, [
                nth(0, st),
                nth(1, st),
                nth(2, st),
                nth(3, st),
                rem1,
                map_put(nth(5, st), a0v, True),
                map_put(sub, d0, [sym("var"), raw]),
                True
            ], acc)
        elif (al_truthy(d0) and
            (not al_truthy(uq)) and
            al_truthy(a0v) and
            al_equal(op, "h.f64.box") and
            (a0v in nth(1, st)) and
            al_truthy((
                lambda x:
                    (
                        (
                            True
                            if ((x in nth(2, st)) and
                                al_num_eq(xa_air_m4b_live_use(x, uses, nth(4, st)), 1) and
                                al_num_eq(xa_air_m4b_live_use(a0v, uses, nth(4, st)), 1))
                            else (
                                (True if (x in nth(3, st)) else xa_air_opt_h_facts_satisfy_p(xa_air_v_val_facts(x, vt), "f64"))
                                if (not (d0 in esc))
                                else None
                            )
                        )
                        if (not al_truthy(xa_air_v_has_fact_p(xa_air_v_val_facts(x, vt), "unique")))
                        else None
                    )
            )((nth(1, st)).get(a0v)))):
            x = (nth(1, st)).get(a0v)
            fr1 = (map_del(nth(2, st), x) if (x in nth(2, st)) else nth(2, st))
            rem1 = xa_air_m4b_transfer_uses(d0, a0v, x, uses, nth(4, st))
            return xa_air_m4b_f64_clean_insts(insts, al_wrap((i + 1)), n, vt, kinds, uses, esc, [
                nth(0, st),
                nth(1, st),
                fr1,
                nth(3, st),
                rem1,
                map_put(nth(5, st), a0v, True),
                map_put(sub, d0, [sym("var"), x]),
                True
            ], acc)
        else:
            bs1 = (
                map_put(nth(0, st), d0, a0v)
                if (al_truthy(d0) and (not al_truthy(uq)) and al_truthy(a0v) and al_equal(op, "h.f64.box"))
                else nth(0, st)
            )
            us1 = (
                map_put(nth(1, st), d0, a0v)
                if (al_truthy(d0) and (not al_truthy(uq)) and al_truthy(a0v) and al_equal(op, "h.f64.unbox"))
                else nth(1, st)
            )
            is_fr = (
                (
                    (True if al_equal(op, "h.f64.box") else xa_air_m4b_f64_rt_fresh_p(op, args))
                    if (not al_truthy(uq))
                    else None
                )
                if al_truthy(d0)
                else None
            )
            fr1 = (map_put(nth(2, st), d0, True) if al_truthy(is_fr) else nth(2, st))
            is_kn = (
                is_fr
                if al_truthy(is_fr)
                else al_or(
                    (
                        (xa_air_m4b_f64_rt_known_p(op, args) if (not al_truthy(uq)) else None)
                        if al_truthy(d0)
                        else None
                    ),
                    lambda: (
                        (
                            al_bool((not (kinds is None))) and
                            (
                                al_equal(op, "h.const") and
                                (
                                    pairp(args) and
                                    (
                                        al_eq(xa_air_v_op_tag(head(args)), sym("imm-data")) and
                                        al_equal(xa_sb_get_val(str(xa_air_v_op_arg1(head(args))), kinds), "f64")
                                    )
                                )
                            )
                        )
                        if al_truthy(d0)
                        else None
                    )
                )
            )
            kn1 = (map_put(nth(3, st), d0, True) if al_truthy(is_kn) else nth(3, st))
            return xa_air_m4b_f64_clean_insts(insts, al_wrap((i + 1)), n, vt, kinds, uses, esc, [bs1, us1, fr1, kn1, nth(4, st), nth(5, st), sub, nth(7, st)], cons(ins1, acc))

# Filter instructions of `iv` dropping any `cand-dead` def whose final post-substitution use count in `uses2` is 0.
# local
def xa_air_m4b_prune_dead_insts(iv, i, n, cand_dead, uses2, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        ins = al_vec_ref(iv, i)
        ds = xa_air_inst_dsts(ins)
        d0 = (xa_air_v_dst_name(head(ds)) if (pairp(ds) and (tail(ds) is None)) else None)
        drop = ((al_bool((d0 in cand_dead)) and al_bool((uses2.get(d0) is None))) if al_truthy(d0) else None)
        return xa_air_m4b_prune_dead_insts(iv, al_wrap((i + 1)), n, cand_dead, uses2, (acc if al_truthy(drop) else cons(ins, acc)))

# Drop truly dead `cand-dead` box/unbox instructions across all substituted blocks using exact post-subst `uses2`.
# local
def xa_air_m4b_prune_dead_blks(blocks, b, nb, cand_dead, uses2, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        blk = al_vec_ref(blocks, b)
        iv = xa_air_blk_insts(blk)
        niv = xa_air_m4b_prune_dead_insts(iv, 0, al_len(iv), cand_dead, uses2, None)
        return xa_air_m4b_prune_dead_blks(blocks, al_wrap((b + 1)), nb, cand_dead, uses2, cons(
            xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                niv,
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            ),
            acc
        ))

# Run same-block `h.f64.box`/`h.f64.unbox` cleanup over all blocks of a function.
# local
def xa_air_m4b_f64_clean_blks(blocks, b, nb, vt, kinds, uses, esc, rem, cdead, sub, chg, acc):
    if (b >= nb):
        return [xa_air_list_to_vec(reverse(acc)), cdead, sub, chg]
    else:
        blk = al_vec_ref(blocks, b)
        iv = xa_air_blk_insts(blk)
        r = xa_air_m4b_f64_clean_insts(iv, 0, al_len(iv), vt, kinds, uses, esc, [{}, {}, {}, {}, rem, cdead, sub, chg], None)
        sub1 = nth(3, r)
        term0 = xa_air_blk_term(blk)
        term1 = (term0 if al_num_eq(al_len(sub1), 0) else xa_air_opt_subst_term(term0, sub1))
        return xa_air_m4b_f64_clean_blks(blocks, al_wrap((b + 1)), nb, vt, kinds, uses, esc, nth(1, r), nth(2, r), sub1, nth(4, r), cons(
            xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                nth(0, r),
                term1,
                xa_air_blk_attrs(blk)
            ),
            acc
        ))

# Eliminate redundant same-block `h.f64.box`/`h.f64.unbox` pairs left by M4b jump merging or -O1 `_rmv` unboxing.
def xa_air_m4b_f64_clean(fn, kinds):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    if (not al_truthy(xa_air_m4b_has_f64_box_p(blocks, 0, nb))):
        return fn
    else:
        vt = xa_air_fn_valtbl(fn)
        uses = xa_air_opt_count_uses_blks(blocks, 0, nb, {})
        esc = xa_air_m4b_f64_esc_blks(blocks, 0, nb, None, {})
        r = xa_air_m4b_f64_clean_blks(blocks, 0, nb, vt, kinds, uses, esc, {}, {}, {}, None, None)
        if (not al_truthy(nth(3, r))):
            return fn
        else:
            bs1 = nth(0, r)
            cdead = nth(1, r)
            sub = nth(2, r)
            bs2 = (
                bs1
                if al_num_eq(al_len(sub), 0)
                else xa_air_opt_apply_subst_blks(bs1, 0, al_len(bs1), sub, None)
            )
            bs3 = (
                bs2
                if al_num_eq(al_len(cdead), 0)
                else xa_air_m4b_prune_dead_blks(bs2, 0, al_len(bs2), cdead, xa_air_opt_count_uses_blks(bs2, 0, al_len(bs2), {}), None)
            )
            return xa_air_opt_rebuild_fn(fn, bs3)

# True when `fn` is a closed-world `_rmv` / `_rmv6` multi-return worker eligible for in-place `f64` slot unboxing.
# local
def xa_air_m4b_rmv_worker_p(fn):
    nm = xa_air_fn_name(fn)
    rets = xa_air_fn_rets(fn)
    n = xa_list_len(rets)
    return (
        (
            ((xa_air_ipa_all_val_p(rets) if (n <= 8) else None) if (n >= 2) else None)
            if al_truthy(al_or(xa_air_w13b_ends_with_p(nm, "_rmv"), lambda: xa_air_w13b_ends_with_p(nm, "_rmv6")))
            else None
        )
        if al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "closed-world"))
        else None
    )

# True when `fns` contains at least one closed-world `_rmv` / `_rmv6` worker.
def xa_air_m4b_rmv_any_p(fns):
    if (fns is None):
        return None
    elif al_truthy((
        lambda nm:
            (
                al_or(xa_air_w13b_ends_with_p(nm, "_rmv"), lambda: xa_air_w13b_ends_with_p(nm, "_rmv6"))
                if al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(head(fns)), "closed-world"))
                else None
            )
    )(xa_air_fn_name(head(fns)))):
        return True
    else:
        return xa_air_m4b_rmv_any_p(tail(fns))

# True when any function in `fns` already carries the `raw-mv` attribute (indicating `xa-air-w13b-promote-mod` ran).
def xa_air_m4b_any_raw_mv_p(fns):
    if (fns is None):
        return None
    elif al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(head(fns)), "raw-mv")):
        return True
    else:
        return xa_air_m4b_any_raw_mv_p(tail(fns))

# True when S-expression worklist `stk` contains a `(values ...)` form anywhere outside quotes.
# local
def xa_air_m4b_sexp_has_values_p(stk):
    if (stk is None):
        return None
    else:
        x = head(stk)
        rem = tail(stk)
        if (not pairp(x)):
            return xa_air_m4b_sexp_has_values_p(rem)
        elif al_eq(head(x), sym("quote")):
            return xa_air_m4b_sexp_has_values_p(rem)
        elif (symbolp(head(x)) and
            al_equal(str(head(x)), "values") and
            pairp(tail(x)) and
            pairp(tail(tail(x)))):
            return True
        else:
            return xa_air_m4b_sexp_has_values_p(cons(head(x), cons(tail(x), rem)))

# True when any private `def-` in `names` contains a multi-value `(values ...)` form.
# local
def xa_air_m4b_priv_has_values_p(names, funs):
    if (names is None):
        return None
    elif al_truthy((
        lambda rec:
            (xa_air_m4b_sexp_has_values_p(nth(3, rec)) if pairp(rec) else None)
    )(xa_sb_get_val(head(names), funs))):
        return True
    else:
        return xa_air_m4b_priv_has_values_p(tail(names), funs)

# Fast AST check for whether `-O1` `cmod` can produce any closed-world `_rmv` workers.
def xa_air_m4b_o1_has_rmv_p(cmod):
    return (
        (
            lambda exports:
                (
                    lambda priv:
                        xa_air_m4b_priv_has_values_p(priv, xa_cmod_xcmfuns(cmod))
                )(xa_air_m4b_inline_private(xa_cmod_xcmfunord(cmod), xa_cmod_xcmlocals(cmod), exports, None))
        )(xa_build_name_set(xa_cmod_xcmexports(cmod), None))
        if al_truthy(xa_air_w13b_mode_on_p(cmod))
        else None
    )

# Collect eligible closed-world `_rmv` workers into map `acc`.
# local
def xa_air_m4b_rmv_collect_cands(fns, acc):
    if (fns is None):
        return acc
    else:
        fn = head(fns)
        return xa_air_m4b_rmv_collect_cands(tail(fns), (map_put(acc, xa_air_fn_name(fn), fn) if al_truthy(xa_air_m4b_rmv_worker_p(fn)) else acc))

# Bitmask of destination indices `j` in `dsts` whose variable appears in `esc` (cannot unbox `'const` slots).
# local
def xa_air_m4b_rmv_dst_esc_mask(dsts, j, esc, mask):
    if (dsts is None):
        return mask
    else:
        nm = xa_air_v_dst_name(head(dsts))
        return xa_air_m4b_rmv_dst_esc_mask(tail(dsts), al_wrap((j + 1)), esc, ((mask | al_wrap((1 << (j & 63)))) if (nm in esc) else mask))

# Scan instructions of one caller block for calls targeting `_rmv` candidates `cands`, updating `(bad . ncm)`.
# local
def xa_air_m4b_rmv_scan_insts(insts, i, n, vt, esc, cands, bad, ncm):
    if (i >= n):
        return cons(bad, ncm)
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        cname = (
            str(xa_air_v_op_arg1(head(args)))
            if ((al_equal(op, "call") or al_equal(op, "call.u")) and
                pairp(args) and
                al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")))
            else None
        )
        cfn = (None if (cname is None) else cands.get(cname))
        if (cfn is None):
            return xa_air_m4b_rmv_scan_insts(insts, al_wrap((i + 1)), n, vt, esc, cands, bad, ncm)
        else:
            ok = (
                (
                    (
                        (
                            (
                                xa_air_opt_h_inline_dsts_match_p(xa_air_inst_dsts(ins), xa_air_fn_rets(cfn))
                                if al_truthy(xa_air_opt_h_inline_args_match_p(tail(args), xa_air_fn_params(cfn), vt))
                                else None
                            )
                            if (xa_air_v_get_attr(xa_air_inst_attrs(ins), "abi") is None)
                            else None
                        )
                        if (xa_air_inst_facts(ins) is None)
                        else None
                    )
                    if al_truthy(xa_air_ipa_call_ok_p(ins, vt))
                    else None
                )
                if al_equal(op, "call")
                else None
            )
            nbad = (bad if al_truthy(ok) else map_put(bad, cname, True))
            m0 = (lambda v: (0 if (v is None) else v))(ncm.get(cname))
            m1 = xa_air_m4b_rmv_dst_esc_mask(xa_air_inst_dsts(ins), 0, esc, m0)
            return xa_air_m4b_rmv_scan_insts(insts, al_wrap((i + 1)), n, vt, esc, cands, nbad, map_put(ncm, cname, m1))

# Scan blocks of one caller for `_rmv` call safety and non-plain `tailcall` / `tailcall.u` into candidates.
# local
def xa_air_m4b_rmv_scan_blks(blocks, b, nb, vt, esc, cands, bad, ncm):
    if (b >= nb):
        return cons(bad, ncm)
    else:
        blk = al_vec_ref(blocks, b)
        iv = xa_air_blk_insts(blk)
        r = xa_air_m4b_rmv_scan_insts(iv, 0, al_len(iv), vt, esc, cands, bad, ncm)
        term = xa_air_blk_term(blk)
        top = ("" if (term is None) else str(xa_air_term_op(term)))
        targs = (None if (term is None) else xa_air_term_args(term))
        tc = (
            str(xa_air_v_op_arg1(head(targs)))
            if ((al_equal(top, "tailcall") or al_equal(top, "tailcall.u")) and
                pairp(targs) and
                al_eq(xa_air_v_op_tag(head(targs)), sym("imm-sym")))
            else None
        )
        nbad = (
            map_put(head(r), tc, True)
            if (al_truthy(tc) and
                (tc in cands) and
                (al_equal(top, "tailcall.u") or (not (xa_air_term_attrs(term) is None))))
            else head(r)
        )
        return xa_air_m4b_rmv_scan_blks(blocks, al_wrap((b + 1)), nb, vt, esc, cands, nbad, tail(r))

# Scan all callers in `fns` for unsafe `_rmv` sites and per-slot escape masks. Returns `(bad . ncm)`.
# local
def xa_air_m4b_rmv_scan_callers(fns, cands, bad, ncm):
    if (fns is None):
        return cons(bad, ncm)
    else:
        fn = head(fns)
        blks = xa_air_fn_blocks(fn)
        nb = al_len(blks)
        esc = xa_air_m4b_f64_esc_blks(blks, 0, nb, True, {})
        r = xa_air_m4b_rmv_scan_blks(blks, 0, nb, xa_air_fn_valtbl(fn), esc, cands, bad, ncm)
        return xa_air_m4b_rmv_scan_callers(tail(fns), cands, head(r), tail(r))

# True when operand `op` has exact use count 1 at every hop along single-edge params and checks back to a fresh
# non-aliasing producer (rejecting `rt_b_f64` and any box that also escapes into a list, vec, or sibling slot).
# local
def xa_air_m4b_rmv_unique_chain_p(op, vt, blocks, inc1, use_cnt, fuel):
    if ((fuel <= 0) or (not al_eq(xa_air_v_op_tag(op), sym("var")))):
        return None
    else:
        nm = xa_air_v_op_arg1(op)
        if (not al_equal(use_cnt.get(nm), 1)):
            return None
        else:
            ve = vt.get(nm)
            dop = ("" if (ve is None) else nth(5, ve))
            if al_equal(dop, "param"):
                blk = al_vec_ref(blocks, nth(3, ve))
                args = inc1.get(xa_air_blk_name(blk))
                j = (-1 if (args is None) else xa_air_ipa_param_idx(xa_air_blk_params(blk), nm, 0))
                if ((j < 0) or (j >= xa_list_len(args))):
                    return None
                else:
                    return xa_air_m4b_rmv_unique_chain_p(nth(j, args), vt, blocks, inc1, use_cnt, al_wrap((fuel - 1)))
            elif (al_equal(dop, "h.check") or al_equal(dop, "h.refine")):
                ins = xa_air_ipa_def_inst(nm, vt, blocks)
                args = (None if (ins is None) else xa_air_inst_args(ins))
                src = (nth(1, args) if al_equal(dop, "h.check") else head(args))
                if (src is None):
                    return None
                else:
                    return xa_air_m4b_rmv_unique_chain_p(src, vt, blocks, inc1, use_cnt, al_wrap((fuel - 1)))
            elif al_equal(dop, "call.rt"):
                ins = xa_air_ipa_def_inst(nm, vt, blocks)
                args = (None if (ins is None) else xa_air_inst_args(ins))
                return al_bool((not (pairp(args) and
                    al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) and
                    al_equal(str(xa_air_v_op_arg1(head(args))), "rt_b_f64"))))
            else:
                return True

# Classify slot `j` across all return `sites`: `'f64` when every site is uniquely-used fresh (or fresh/const with >=1
# uniquely-used fresh and `allow-const` true), else `'val`.
# local
def xa_air_m4b_rmv_slot_cls(sites, j, ctx, use_cnt, allow_const, has_fresh):
    if (sites is None):
        if al_truthy(has_fresh):
            return sym("f64")
        else:
            return sym("val")
    else:
        op = nth(j, nth(1, head(sites)))
        c = xa_air_ipa_f64_class(op, ctx)
        if (al_eq(c, sym("fresh")) and
            al_truthy(xa_air_m4b_rmv_unique_chain_p(op, nth(0, ctx), nth(1, ctx), nth(2, ctx), use_cnt, 16))):
            return xa_air_m4b_rmv_slot_cls(tail(sites), j, ctx, use_cnt, allow_const, True)
        elif (al_truthy(allow_const) and al_eq(c, sym("const"))):
            return xa_air_m4b_rmv_slot_cls(tail(sites), j, ctx, use_cnt, allow_const, has_fresh)
        else:
            return sym("val")

# Classify all `n` return slots of a candidate `_rmv` worker from `j` upward.
# local
def xa_air_m4b_rmv_cls_loop(sites, j, n, ctx, use_cnt, ncm, acc):
    if (j >= n):
        return reverse(acc)
    else:
        allow_c = al_bool(al_num_eq((ncm & al_wrap((1 << (j & 63)))), 0))
        return xa_air_m4b_rmv_cls_loop(sites, al_wrap((j + 1)), n, ctx, use_cnt, ncm, cons(xa_air_m4b_rmv_slot_cls(sites, j, ctx, use_cnt, allow_c, None), acc))

# True when `cls` fits `raw-mv` hardware registers (`ng <= 4`, `nf <= fp-lim`, `ng + nf <= 8`).
# local
def xa_air_m4b_rmv_lanes_ok_p(cls, fp_lim, ng, nf):
    if (cls is None):
        return (al_bool((ng <= 4)) and (al_bool((nf <= fp_lim)) and al_bool((al_wrap((ng + nf)) <= 8))))
    elif al_eq(head(cls), sym("f64")):
        return xa_air_m4b_rmv_lanes_ok_p(tail(cls), fp_lim, ng, al_wrap((nf + 1)))
    else:
        return xa_air_m4b_rmv_lanes_ok_p(tail(cls), fp_lim, al_wrap((ng + 1)), nf)

# Local multi-return `f64`-unboxing analysis of closed-world `_rmv` worker `fn` (`2..8` slots).
# local
def xa_air_m4b_rmv_local(fn, dk, ncm):
    nm = xa_air_fn_name(fn)
    rets = xa_air_fn_rets(fn)
    n = xa_list_len(rets)
    fp_lim = (6 if al_truthy(xa_air_w13b_ends_with_p(nm, "_rmv6")) else 8)
    if (not al_truthy(xa_air_ipa_callee_ok_p(fn, 600))):
        return None
    else:
        blocks = xa_air_fn_blocks(fn)
        nb = al_len(blocks)
        inc = xa_air_ipa_inc_blks(blocks, 0, nb, {})
        rc = xa_air_ipa_rj_cands(blocks, 0, nb, n, inc, {})
        joins = xa_air_ipa_rj_keep(map_keys(rc), rc, al_wrap((al_len(rc) + 1)), {})
        sf = xa_air_ipa_ret_sites(blocks, 0, nb, joins, None, None)
        if ((sf is None) or ((nth(0, sf) is None) and (nth(1, sf) is None))):
            return None
        else:
            vt = xa_air_fn_valtbl(fn)
            use_cnt = xa_air_opt_count_uses_blks(blocks, 0, nb, {})
            ctx = [vt, blocks, xa_air_ipa_inc1(map_keys(inc), inc, xa_air_blk_name(blocks[0]), {}), dk]
            cls = (
                None
                if (nth(0, sf) is None)
                else xa_air_m4b_rmv_cls_loop(nth(0, sf), 0, n, ctx, use_cnt, ncm, None)
            )
            sp = (
                [sym("mv"), cls]
                if (al_truthy(cls) and
                    al_truthy(xa_air_v_in_list_p(sym("f64"), cls)) and
                    al_truthy(xa_air_m4b_rmv_lanes_ok_p(cls, fp_lim, 0, 0)))
                else None
            )
            return [nth(0, sf), nth(1, sf), joins, sp, ctx, use_cnt]

# Analyze all non-escaped, non-bad `_rmv` candidates in `names` into `(lcs . specs)`.
# local
def xa_air_m4b_rmv_analyze(names, cands, esc, bad_mv, bad, nstail, ncm, dk, lcs, specs):
    if (names is None):
        return cons(lcs, specs)
    else:
        nm = head(names)
        skip = (al_bool((nm in esc)) or (al_bool((nm in bad_mv)) or al_bool((nm in bad))))
        mask = (-1 if (nm in nstail) else (lambda v: (0 if (v is None) else v))(ncm.get(nm)))
        lc = (None if al_truthy(skip) else xa_air_m4b_rmv_local(cands.get(nm), dk, mask))
        sp0 = (None if (lc is None) else nth(3, lc))
        return xa_air_m4b_rmv_analyze(tail(names), cands, esc, bad_mv, bad, nstail, ncm, dk, (lcs if (lc is None) else map_put(lcs, nm, lc)), (specs if (lc is None) else (map_put(specs, nm, sp0) if (not (sp0 is None)) else (map_put(specs, nm, sym("pending")) if (not (nth(1, lc) is None)) else specs))))

# Resolve forwarding `fwds` of candidate `nm` against `specs`: returns `cur`, `'pending`, or `nil` (reject).
# local
def xa_air_m4b_rmv_fwds_ok(fwds, nm, cur, specs):
    if (fwds is None):
        return cur
    else:
        tgt = nth(1, head(fwds))
        tsp = (cur if al_equal(tgt, nm) else specs.get(tgt))
        if al_equal(tgt, nm):
            return xa_air_m4b_rmv_fwds_ok(tail(fwds), nm, cur, specs)
        elif (tsp is None):
            return None
        elif al_eq(tsp, sym("pending")):
            return xa_air_m4b_rmv_fwds_ok(tail(fwds), nm, (sym("pending") if (cur is None) else cur), specs)
        elif ((cur is None) or al_eq(cur, sym("pending"))):
            return xa_air_m4b_rmv_fwds_ok(tail(fwds), nm, tsp, specs)
        elif al_equal(cur, tsp):
            return xa_air_m4b_rmv_fwds_ok(tail(fwds), nm, cur, specs)
        else:
            return None

# True when every tailcall target in `tgts` of caller `caller` agrees with `caller`'s spec in `specs`.
# local
def xa_air_m4b_rmv_tedge_ok_p(tgts, caller, csp, specs):
    if (tgts is None):
        return True
    elif al_truthy((
        lambda tgt:
            (
                lambda tsp:
                    (
                        (al_bool((not (csp is None))) and al_bool((not al_equal(csp, tsp)))) or
                        (al_bool((not (tsp is None))) and al_bool((not al_equal(csp, tsp))))
                    )
            )((None if symbolp(tgt) else specs.get(tgt)))
    )(head(tgts))):
        return None
    else:
        return xa_air_m4b_rmv_tedge_ok_p(tail(tgts), caller, csp, specs)

# Demote any candidate in `specs` touched by an inconsistent tailcall edge in `tkeys` / `tedges`.
# local
def xa_air_m4b_rmv_demote_tedges(tkeys, tedges, specs, chg):
    if (tkeys is None):
        return cons(specs, chg)
    else:
        caller = head(tkeys)
        tgts = tedges.get(caller)
        csp = specs.get(caller)
        if al_truthy(xa_air_m4b_rmv_tedge_ok_p(tgts, caller, csp, specs)):
            return xa_air_m4b_rmv_demote_tedges(tail(tkeys), tedges, specs, chg)
        else:
            s1 = (specs if (csp is None) else map_del(specs, caller))
            s2 = xa_air_m4b_rmv_del_tgts(tgts, s1)
            return xa_air_m4b_rmv_demote_tedges(tail(tkeys), tedges, s2, True)

# Remove every string target in `tgts` present in `specs`.
# local
def xa_air_m4b_rmv_del_tgts(tgts, specs):
    if (tgts is None):
        return specs
    else:
        t0 = head(tgts)
        return xa_air_m4b_rmv_del_tgts(tail(tgts), (map_del(specs, t0) if (stringp(t0) and (t0 in specs)) else specs))

# One pass resolving `fwds` and checking symmetric tailcall agreement across `lcs` and `tedges`.
# local
def xa_air_m4b_rmv_fix_step(names, lcs, specs, acc, chg):
    if (names is None):
        return cons(acc, chg)
    else:
        nm = head(names)
        old = specs.get(nm)
        lc = lcs.get(nm)
        cur = (nth(3, lc) if ((old is None) or al_eq(old, sym("pending"))) else old)
        nxt = (None if (old is None) else xa_air_m4b_rmv_fwds_ok(nth(1, lc), nm, cur, specs))
        return xa_air_m4b_rmv_fix_step(tail(names), lcs, specs, (acc if (nxt is None) else map_put(acc, nm, nxt)), (chg if al_truthy(chg) else al_bool((not al_equal(nxt, old)))))

# Drop any unresolved `'pending` entries from `specs`.
# local
def xa_air_m4b_rmv_drop_pending(names, specs, acc):
    if (names is None):
        return acc
    else:
        sp = specs.get(head(names))
        return xa_air_m4b_rmv_drop_pending(tail(names), specs, (map_put(acc, head(names), sp) if (pairp(sp) and al_eq(head(sp), sym("mv"))) else acc))

# Resolve forwarding `fwds` to fixpoint before dropping unresolved `'pending` entries.
# local
def xa_air_m4b_rmv_resolve_loop(names, lcs, specs, fuel):
    if (fuel <= 0):
        return xa_air_m4b_rmv_drop_pending(map_keys(specs), specs, {})
    else:
        r = xa_air_m4b_rmv_fix_step(names, lcs, specs, {}, None)
        if (not al_truthy(tail(r))):
            return xa_air_m4b_rmv_drop_pending(map_keys(head(r)), head(r), {})
        else:
            return xa_air_m4b_rmv_resolve_loop(names, lcs, head(r), al_wrap((fuel - 1)))

# Repeatedly demote any candidate in `specs` incident to an inconsistent tailcall edge until fixpoint.
# local
def xa_air_m4b_rmv_demote_loop(tkeys, tedges, specs, fuel):
    if (fuel <= 0):
        return specs
    else:
        r = xa_air_m4b_rmv_demote_tedges(tkeys, tedges, specs, None)
        if (not al_truthy(tail(r))):
            return head(r)
        else:
            return xa_air_m4b_rmv_demote_loop(tkeys, tedges, head(r), al_wrap((fuel - 1)))

# Iterate `_rmv` spec resolution first, then symmetric tailcall demotion to fixpoint.
# local
def xa_air_m4b_rmv_fix(names, tkeys, lcs, tedges, specs, fuel):
    sp1 = xa_air_m4b_rmv_resolve_loop(names, lcs, specs, fuel)
    return xa_air_m4b_rmv_demote_loop(tkeys, tedges, sp1, fuel)

# Identity map `nm -> nm` for in-place `_rmv` rewrites.
# local
def xa_air_m4b_id_map(names, acc):
    if (names is None):
        return acc
    else:
        return xa_air_m4b_id_map(tail(names), map_put(acc, head(names), head(names)))

# Rewrite one surviving `_rmv` worker in place to return raw `f64` lanes for its unboxed slots.
# local
def xa_air_m4b_rmv_rewrite_callee(fn, sp, lc, names, dk):
    blks = xa_air_fn_blocks(fn)
    sm = xa_air_ipa_by_blk(nth(0, lc), {})
    fwm = xa_air_ipa_by_blk(nth(1, lc), {})
    tys = xa_air_ipa_spec_rets(sp)
    nblks = xa_air_ipa_clone_blks(blks, 0, al_len(blks), fn, sp, lc, sm, fwm, names, tys, {}, None)
    eff = ((lambda e: (e if numberp(e) else 0))(xa_air_fn_effects(fn)) | xa_air_eff_bit("trap"))
    nf0 = xa_air_mk_fn(
        xa_air_fn_name(fn),
        xa_air_fn_params(fn),
        tys,
        eff,
        xa_air_fn_caps(fn),
        nblks,
        None,
        None,
        None,
        xa_air_fn_attrs(fn)
    )
    return xa_air_m4b_f64_clean(xa_air_opt_rebuild_fn(nf0, nblks), dk)

# Rewrite direct `call` sites targeting in-place unboxed `_rmv` workers in one block's instructions.
# local
def xa_air_m4b_rmv_rw_insts(insts, i, n, specs, used, cnt, chg, acc):
    if (i >= n):
        return [xa_air_list_to_vec(reverse(acc)), used, cnt, chg]
    else:
        ins = al_vec_ref(insts, i)
        args = xa_air_inst_args(ins)
        cname = (
            str(xa_air_v_op_arg1(head(args)))
            if (al_equal(str(xa_air_inst_op(ins)), "call") and
                pairp(args) and
                al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")))
            else None
        )
        sp = (None if (cname is None) else specs.get(cname))
        if (sp is None):
            return xa_air_m4b_rmv_rw_insts(insts, al_wrap((i + 1)), n, specs, used, cnt, chg, cons(ins, acc))
        else:
            src = xa_air_inst_src(ins)
            mr = xa_air_ipa_mv_dsts(nth(1, sp), xa_air_inst_dsts(ins), src, used, cnt, None, None)
            attrs0 = xa_air_inst_attrs(ins)
            attrs = (
                attrs0
                if al_truthy(xa_air_v_has_attr_p(attrs0, "mv-exact"))
                else cons(["mv-exact", True], attrs0)
            )
            ncall = xa_air_mk_inst(nth(0, mr), "call", args, None, src, attrs)
            return xa_air_m4b_rmv_rw_insts(insts, al_wrap((i + 1)), n, specs, nth(2, mr), nth(3, mr), True, xa_append_fast(nth(1, mr), cons(ncall, acc)))

# Rewrite all blocks of one caller for in-place unboxed `_rmv` callees in `specs`.
# local
def xa_air_m4b_rmv_rw_blks(blocks, b, nb, specs, used, cnt, chg, acc):
    if (b >= nb):
        return cons(xa_air_list_to_vec(reverse(acc)), chg)
    else:
        blk = al_vec_ref(blocks, b)
        iv = xa_air_blk_insts(blk)
        r = xa_air_m4b_rmv_rw_insts(iv, 0, al_len(iv), specs, used, cnt, chg, None)
        return xa_air_m4b_rmv_rw_blks(blocks, al_wrap((b + 1)), nb, specs, nth(1, r), nth(2, r), nth(3, r), cons(
            xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                nth(0, r),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            ),
            acc
        ))

# Rewrite one function in place: first its own return sites if in `specs`, then every direct call to `specs`.
# local
def xa_air_m4b_rmv_rw_fn(fn, specs, lcs, names, dk):
    nm = xa_air_fn_name(fn)
    sp = specs.get(nm)
    f1 = (fn if (sp is None) else xa_air_m4b_rmv_rewrite_callee(fn, sp, lcs.get(nm), names, dk))
    blks = xa_air_fn_blocks(f1)
    nb = al_len(blks)
    r = xa_air_m4b_rmv_rw_blks(blks, 0, nb, specs, xa_air_fn_valtbl(f1), 0, None, None)
    if (not al_truthy(tail(r))):
        return f1
    else:
        return xa_air_m4b_f64_clean(xa_air_opt_rebuild_fn(f1, head(r)), dk)

# Apply in-place `_rmv` rewrites to all functions of `fns`.
# local
def xa_air_m4b_rmv_rw_fns(fns, specs, lcs, names, dk, acc):
    if (fns is None):
        return reverse(acc)
    else:
        return xa_air_m4b_rmv_rw_fns(tail(fns), specs, lcs, names, dk, cons(xa_air_m4b_rmv_rw_fn(head(fns), specs, lcs, names, dk), acc))

# Strip `"closed-world"` from `attrs` so an excluded `_rmv` worker stays on legacy multi-return.
# local
def xa_air_m4b_drop_cw_attr(attrs, acc):
    if (attrs is None):
        return reverse(acc)
    elif (al_equal(head(attrs), "closed-world") or
        (symbolp(head(attrs)) and al_equal(symbol_to_string(head(attrs)), "closed-world"))):
        return xa_air_m4b_drop_cw_attr(tail(attrs), acc)
    else:
        return xa_air_m4b_drop_cw_attr(tail(attrs), cons(head(attrs), acc))

# Strip `"closed-world"` from any function in `fns` not in `allow` so cross-chunk callers keep their legacy ABI.
# local
def xa_air_m4b_rmv_keep_cw(fns, allow, acc):
    if (fns is None):
        return reverse(acc)
    else:
        fn = head(fns)
        return xa_air_m4b_rmv_keep_cw(tail(fns), allow, cons(
            (
                xa_air_mk_fn(
                    xa_air_fn_name(fn),
                    xa_air_fn_params(fn),
                    xa_air_fn_rets(fn),
                    xa_air_fn_effects(fn),
                    xa_air_fn_caps(fn),
                    xa_air_fn_blocks(fn),
                    xa_air_fn_valtbl(fn),
                    xa_air_fn_valord(fn),
                    xa_air_fn_blkidx(fn),
                    xa_air_m4b_drop_cw_attr(xa_air_fn_attrs(fn), None)
                )
                if (al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "closed-world")) and
                    (not (xa_air_fn_name(fn) in allow)))
                else fn
            ),
            acc
        ))

# Run closed-world in-place `_rmv` `f64` slot unboxing followed by `xa-air-w13b-promote-mod`.
# When `allow` is non-nil (chunk-0 parallel `-O1`), only workers in `allow` keep `"closed-world"` so non-co-located
# workers (such as `raw-f64-v2` helpers called from other chunks) keep their legacy ABI.
def xa_air_m4b_o1_unbox_rmv_fns_allow(fns, data_kinds, allow):
    fns0 = (fns if (allow is None) else xa_air_m4b_rmv_keep_cw(fns, allow, None))
    if (not al_truthy(xa_air_m4b_rmv_any_p(fns0))):
        if (allow is None):
            return xa_air_w13b_promote_mod(fns0, data_kinds)
        else:
            return fns0
    else:
        cands = xa_air_m4b_rmv_collect_cands(fns0, {})
        fns1 = (
            fns0
            if al_num_eq(al_len(cands), 0)
            else (
                lambda fm:
                    (
                        lambda sc:
                            (
                                lambda cr:
                                    (
                                        lambda an:
                                            (
                                                lambda lcs:
                                                    (
                                                        lambda specs:
                                                            (
                                                                fns0
                                                                if al_num_eq(al_len(specs), 0)
                                                                else xa_air_m4b_rmv_rw_fns(fns0, specs, lcs, xa_air_m4b_id_map(map_keys(specs), {}), data_kinds, None)
                                                            )
                                                    )(xa_air_m4b_rmv_fix(map_keys(lcs), map_keys(nth(2, sc)), lcs, nth(2, sc), tail(an), al_wrap((al_len(lcs) + 4))))
                                            )(head(an))
                                    )(xa_air_m4b_rmv_analyze(map_keys(cands), cands, nth(0, sc), nth(3, sc), head(cr), nth(1, sc), tail(cr), data_kinds, {}, {}))
                            )(xa_air_m4b_rmv_scan_callers(fns0, cands, {}, {}))
                    )(xa_air_w13b_scan_mod(fns0, fm, [{}, {}, {}, {}]))
            )(xa_air_l_build_fn_map(fns0, {}))
        )
        return xa_air_w13b_promote_mod(fns1, data_kinds)

# Run closed-world in-place `_rmv` `f64` slot unboxing followed by `xa-air-w13b-promote-mod` (`raw-mv` + `(attr abi ...)`).
def xa_air_m4b_o1_unbox_rmv_fns(fns, data_kinds):
    return xa_air_m4b_o1_unbox_rmv_fns_allow(fns, data_kinds, None)

# Fast AST screen for `-O1` tiny trap-free leaf helpers (pre-gated by `xa-air-expr-weight-loop` so large functions exit
# in <= 20 steps with zero full-AST walks): private `def-` (<= 6 args, <= 20 AST nodes) -> 0, exported (<= 4 args,
# <= 12 AST nodes) -> -1.
# local
def xa_air_m4b_o1_leaf_ast_loop(names, funs, utbl, privs, acc):
    if (names is None):
        return acc
    else:
        name = head(names)
        priv_p = xa_sb_has_p(name, privs)
        rec = xa_sb_get_val(name, funs)
        body = nth(3, rec)
        max_ar = (6 if al_truthy(priv_p) else 4)
        max_nd = (20 if al_truthy(priv_p) else 12)
        cost = (
            xa_o2_inline_ast_loop(body, name, funs, 0, 0, 0)
            if (numberp(nth(1, rec)) and
                (nth(1, rec) <= max_ar) and
                pairp(body) and
                (tail(body) is None) and
                (xa_air_expr_weight_loop(body, 0, al_wrap((max_nd + 1))) <= max_nd) and
                (not al_truthy(xa_uq_fn_has_uparam_p(name, utbl))))
            else None
        )
        return xa_air_m4b_o1_leaf_ast_loop(tail(names), funs, utbl, privs, (
            map_put(acc, name, (0 if al_truthy(priv_p) else -1))
            if (al_truthy(cost) and
                al_num_eq(nth(1, cost), 0) and
                al_num_eq(nth(2, cost), 0) and
                (head(cost) <= max_nd))
            else acc
        ))

# Build the `-O1` tiny leaf inline plan without any whole-module call-count scan.
def xa_air_m4b_o1_inline_plan(cmod):
    names = xa_cmod_xcmfunord(cmod)
    exports = xa_build_name_set(xa_cmod_xcmexports(cmod), None)
    privs = xa_build_name_set(xa_air_m4b_inline_private(names, xa_cmod_xcmlocals(cmod), exports, None), None)
    if (names is None):
        return {}
    else:
        return xa_air_m4b_o1_leaf_ast_loop(names, xa_cmod_xcmfuns(cmod), xa_cmod_utbl(cmod), privs, {})

# True when every instruction in `insts` is strictly trap-free (never traps at runtime, so `-O1` backtraces never drop
# a frame): pure arithmetic/compare on proven params, `h.const`, `h.f64.box`/`unbox`, and compiler struct `l.load`.
# local
def xa_air_m4b_o1_trapfree_insts_p(insts, i, n, vt):
    if (i >= n):
        return True
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        ok = (True if (al_equal(op, "h.const") or
            al_equal(op, "h.f64.box") or
            al_equal(op, "h.null?") or
            al_equal(op, "h.truthy?") or
            al_equal(op, "h.eq") or
            al_equal(op, "h.fx.add") or
            al_equal(op, "h.fx.sub") or
            al_equal(op, "h.fx.mul") or
            al_equal(op, "h.fx.and") or
            al_equal(op, "h.fx.or") or
            al_equal(op, "h.fx.xor") or
            al_equal(op, "h.fx.shl") or
            al_equal(op, "h.fx.shr") or
            al_equal(op, "h.fx.lt") or
            al_equal(op, "h.fx.le") or
            al_equal(op, "h.fx.gt") or
            al_equal(op, "h.fx.ge") or
            al_equal(op, "h.fx.eq")) else ((
            lambda v:
                (
                    lambda ve:
                        (
                            lambda dop:
                                (
                                    True
                                    if al_equal(dop, "h.f64.box")
                                    else (
                                        True
                                        if al_equal(dop, "call.rt")
                                        else xa_air_opt_h_facts_satisfy_p((None if (ve is None) else nth(2, ve)), "f64")
                                    )
                                )
                        )(("" if (ve is None) else nth(5, ve)))
                )(vt.get(v))
        )(xa_air_v_op_arg1(head(args))) if (al_equal(op, "h.f64.unbox") and pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("var"))) else (True if (al_equal(op, "l.load") and
            al_num_eq(xa_list_len(args), 3) and
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(1, args)), "__xa_sv")) else ((
            lambda rtn:
                (
                    al_equal(rtn, "rt_b_f64_add") or
                    (
                        al_equal(rtn, "rt_b_f64_sub") or
                        (
                            al_equal(rtn, "rt_b_f64_mul") or
                            (
                                al_equal(rtn, "rt_b_f64_div") or
                                (
                                    al_equal(rtn, "rt_b_f64_sqrt") or
                                    (
                                        al_equal(rtn, "rt_b_f64_floor") or
                                        (
                                            al_equal(rtn, "rt_b_f64_ceil") or
                                            (
                                                al_equal(rtn, "rt_b_f64_trunc") or
                                                (
                                                    al_equal(rtn, "rt_b_f64_lt") or
                                                    (
                                                        al_equal(rtn, "rt_b_f64_gt") or
                                                        (al_equal(rtn, "rt_b_f64_eq") or (al_equal(rtn, "rt_b_null") or al_equal(rtn, "rt_b_eq")))
                                                    )
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
        )(str(xa_air_v_op_arg1(head(args)))) if (al_equal(op, "call.rt") and pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))) else None))))
        if al_truthy(ok):
            return xa_air_m4b_o1_trapfree_insts_p(insts, al_wrap((i + 1)), n, vt)
        else:
            return None

# True when all blocks of `fn` use only strictly trap-free ops and non-trapping terminators.
# local
def xa_air_m4b_o1_leaf_blks_p(blocks, b, nb, vt):
    if (b >= nb):
        return True
    else:
        blk = al_vec_ref(blocks, b)
        iv = xa_air_blk_insts(blk)
        term = xa_air_blk_term(blk)
        top = ("" if (term is None) else str(xa_air_term_op(term)))
        if ((al_equal(top, "ret") or
                al_equal(top, "jump") or
                al_equal(top, "br") or
                al_equal(top, "switch")) and
            al_truthy(xa_air_m4b_o1_trapfree_insts_p(iv, 0, al_len(iv), vt))):
            return xa_air_m4b_o1_leaf_blks_p(blocks, al_wrap((b + 1)), nb, vt)
        else:
            return None

# True when every parameter of a trap-free `-O1` leaf has a statically proven scalar/struct type (never trapping on entry).
# local
def xa_air_m4b_o1_trapfree_params_p(ps):
    if (ps is None):
        return True
    elif (not pairp(head(ps))):
        return None
    elif al_truthy((
        lambda nm, ty, fs:
            (
                True
                if al_equal(ty, "f64")
                else (
                    True
                    if al_equal(ty, "i64")
                    else (
                        True
                        if al_equal(ty, "b1")
                        else al_or(
                            xa_air_v_has_fact_p(fs, "fix"),
                            lambda: al_or(
                                xa_air_opt_h_facts_satisfy_p(fs, "f64"),
                                lambda: (
                                    al_or(
                                        xa_air_opt_h_facts_satisfy_p(fs, "vec"),
                                        lambda: al_or(
                                            xa_air_opt_h_facts_satisfy_p(fs, "raw-f64-struct"),
                                            lambda: xa_air_opt_h_facts_satisfy_p(fs, "raw-i64-struct")
                                        )
                                    )
                                    if al_equal(nm, "__xa_sv")
                                    else None
                                )
                            )
                        )
                    )
                )
            )
    )(xa_air_v_param_name(head(ps)), str(xa_air_v_param_type(head(ps))), xa_air_v_param_facts(head(ps)))):
        return xa_air_m4b_o1_trapfree_params_p(tail(ps))
    else:
        return None

# Filter normalized AIR-H inline candidates `cands` into `(all . micro)` for `-O1`: strictly trap-free single-return
# leaves (`nb <= 2`, private `ni <= 10`, exported `ni <= 6`; `micro` holds size-neutral `ni <= 6` leaves).
def xa_air_m4b_o1_leaf_cands(names, cands, plan, all, micro):
    if (names is None):
        return cons(all, micro)
    else:
        nm = head(names)
        fn = cands.get(nm)
        pv = plan.get(nm)
        priv_p = (numberp(pv) and al_bool((pv >= 0)))
        bs = xa_air_fn_blocks(fn)
        nb = al_len(bs)
        ni = xa_air_opt_h_inline_count_insts_blks(bs, 0, nb, 0)
        nrets = xa_list_len(xa_air_fn_rets(fn))
        ok = (
            (
                (
                    (
                        xa_air_m4b_o1_leaf_blks_p(bs, 0, nb, xa_air_fn_valtbl(fn))
                        if al_truthy(xa_air_m4b_o1_trapfree_params_p(xa_air_fn_params(fn)))
                        else None
                    )
                    if (ni <= (10 if al_truthy(priv_p) else 6))
                    else None
                )
                if (nb <= 2)
                else None
            )
            if al_num_eq(nrets, 1)
            else None
        )
        mic_p = (al_bool((ni <= 6)) if al_truthy(ok) else None)
        return xa_air_m4b_o1_leaf_cands(tail(names), cands, plan, (map_put(all, nm, fn) if al_truthy(ok) else all), (map_put(micro, nm, fn) if al_truthy(mic_p) else micro))

# Build a name -> t set from list `names`.
def xa_air_m4b_name_set(names, acc):
    if (names is None):
        return acc
    else:
        return xa_air_m4b_name_set(tail(names), map_put(acc, head(names), True))

# Run `xa-air-m4b-f64-clean` with `kinds` on every function in `fns` whose identity changed during inlining.
def xa_air_m4b_f64_clean_changed(orig, cur, kinds, acc):
    if (cur is None):
        return reverse(acc)
    else:
        o = head(orig)
        c = head(cur)
        return xa_air_m4b_f64_clean_changed(tail(orig), tail(cur), kinds, cons((c if al_eq(o, c) else xa_air_m4b_f64_clean(c, kinds)), acc))

# Keep only scanned `defs` in `plan` that are single-return, cap-free, and already pass `xa-air-m4b-o1-trapfree-params-p`
# so untyped defs are never lowered unnecessarily on the parent thread.
def xa_air_m4b_filter_defs(defs, plan, acc):
    if (defs is None):
        return reverse(acc)
    else:
        d = head(defs)
        return xa_air_m4b_filter_defs(tail(defs), plan, (
            cons(d, acc)
            if ((nth(0, d) in plan) and
                al_equal(nth(2, d), 1) and
                al_truthy((lambda c: (al_bool((c is None)) or al_equal(c, 0)))(nth(3, d))) and
                al_truthy(xa_air_m4b_o1_trapfree_params_p(nth(1, d))))
            else acc
        ))

# Collect `_rmv` / `_rmv6` worker names present in `defs` into map `acc`.
# local
def xa_air_m4b_rmv_def_workers(defs, acc):
    if (defs is None):
        return acc
    else:
        nm = nth(0, head(defs))
        return xa_air_m4b_rmv_def_workers(tail(defs), (
            map_put(acc, nm, True)
            if (al_truthy(xa_air_w13b_ends_with_p(nm, "_rmv")) or
                al_truthy(xa_air_w13b_ends_with_p(nm, "_rmv6")))
            else acc
        ))

# Map every `_rmv` worker and its dual-entry owner name (and lowercased spelling) to its worker name in `acc`.
# local
def xa_air_m4b_rmv_owner_map(keys, sigs, rmv_w, acc):
    if (keys is None):
        return acc
    else:
        k = head(keys)
        w = xa_air_l_dual_target(xa_sb_get_val(k, sigs))
        if (stringp(w) and (w in rmv_w)):
            return xa_air_m4b_rmv_owner_map(tail(keys), sigs, rmv_w, map_put(map_put(map_put(map_put(acc, k, w), string_downcase(k), w), w, w), string_downcase(w), w))
        else:
            return xa_air_m4b_rmv_owner_map(tail(keys), sigs, rmv_w, acc)

# Collect every worker name in `omap` referenced by any symbol in S-expression worklist `stk`.
# local
def xa_air_m4b_sexp_hit_omap(stk, omap, acc):
    if (stk is None):
        return acc
    else:
        x = head(stk)
        rem = tail(stk)
        if symbolp(x):
            s = str(x)
            w0 = omap.get(s)
            w = (omap.get(string_downcase(s)) if (w0 is None) else w0)
            return xa_air_m4b_sexp_hit_omap(rem, omap, (acc if (w is None) else map_put(acc, w, True)))
        elif pairp(x):
            return xa_air_m4b_sexp_hit_omap(cons(head(x), cons(tail(x), rem)), omap, acc)
        else:
            return xa_air_m4b_sexp_hit_omap(rem, omap, acc)

# True when S-expression worklist `stk` contains any symbol present in `omap`.
# local
def xa_air_m4b_sexp_any_omap_p(stk, omap):
    if (stk is None):
        return None
    else:
        x = head(stk)
        rem = tail(stk)
        if symbolp(x):
            s = str(x)
            if ((s in omap) or (string_downcase(s) in omap)):
                return True
            else:
                return xa_air_m4b_sexp_any_omap_p(rem, omap)
        elif pairp(x):
            return xa_air_m4b_sexp_any_omap_p(cons(head(x), cons(tail(x), rem)), omap)
        else:
            return xa_air_m4b_sexp_any_omap_p(rem, omap)

# Partition `defs` into `(rmv-defs . rest-defs)`: any def naming or mentioning an `_rmv` worker/owner joins `rmv-defs`.
# local
def xa_air_m4b_split_rmv_defs(defs, omap, r_acc, o_acc):
    if (defs is None):
        return cons(reverse(r_acc), reverse(o_acc))
    else:
        d = head(defs)
        nm = nth(0, d)
        hit = (
            True
            if (nm in omap)
            else (True if (string_downcase(nm) in omap) else xa_air_m4b_sexp_any_omap_p([nth(4, d)], omap))
        )
        return xa_air_m4b_split_rmv_defs(tail(defs), omap, (cons(d, r_acc) if al_truthy(hit) else r_acc), (o_acc if al_truthy(hit) else cons(d, o_acc)))

# Collect any `_rmv` worker names mentioned by `top-defs` into `acc` (excluded from chunk-0 `_rmv` promotion).
# local
def xa_air_m4b_top_rmv_excl(top_defs, omap, acc):
    if (top_defs is None):
        return acc
    else:
        return xa_air_m4b_top_rmv_excl(tail(top_defs), omap, xa_air_m4b_sexp_hit_omap([nth(4, head(top_defs))], omap, acc))

# Collect `_rmv` / `_rmv6` worker names present in `omap` and not excluded by `rmv-excl` (safe to promote in chunk 0).
# local
def xa_air_m4b_rmv_allow_set(keys, omap, rmv_excl, acc):
    if (keys is None):
        return acc
    else:
        w = omap.get(head(keys))
        return xa_air_m4b_rmv_allow_set(tail(keys), omap, rmv_excl, (map_put(acc, w, True) if (stringp(w) and (not (w in rmv_excl))) else acc))

# Prepare `-O1` parallel fused-chunk metadata on the parent: lower only tiny trap-free leaf defs (with `base-did = 0`)
# and co-locate any `_rmv` workers with all of their referencing defs in chunk 0.
# Returns `(list u-chunks has-rmv-chunk o1-leaves o1-micro leaf-data rmv-allow)`.
def xa_air_m4b_o1_par_prep(cmod0, fn_sigs, defs, top_defs, top_fn, pure_clo, nchunks):
    plan0 = xa_air_m4b_o1_inline_plan(cmod0)
    plan = (
        plan0
        if al_num_eq(al_len(plan0), 0)
        else xa_air_m4b_inline_plan_duals(map_keys(plan0), fn_sigs, plan0)
    )
    ldefs = (None if al_num_eq(al_len(plan), 0) else xa_air_m4b_filter_defs(defs, plan, None))
    lres = (
        [{}, {}, None]
        if (ldefs is None)
        else (
            lambda lr:
                (
                    [{}, {}, None]
                    if al_truthy(xa_air_err_p(lr))
                    else (
                        lambda lfns:
                            (
                                lambda ldata:
                                    (
                                        lambda ldk:
                                            (
                                                lambda c0:
                                                    (
                                                        lambda cp:
                                                            [head(cp), tail(cp), (None if al_num_eq(al_len(head(cp)), 0) else ldata)]
                                                    )((
                                                            cons({}, {})
                                                            if al_num_eq(al_len(c0), 0)
                                                            else xa_air_m4b_o1_leaf_cands(map_keys(c0), c0, plan, {}, {})
                                                        ))
                                            )(xa_air_m4b_inline_air_candidates(lfns, plan, fn_sigs, ldk, xa_air_l_build_fn_map(lfns, {}), {}))
                                    )(xa_air_opt_h_inline_build_data_kinds(ldata, {}))
                            )(tail(tail(lr)))
                    )(head(tail(lr)))
                )
        )(xa_air_l_lower_defs_loop(
                ldefs,
                xa_air_l_st_set_opts(xa_air_l_mk_st(fn_sigs, {}, None, 0), pure_clo, None, None, top_fn),
                None
            ))
    )
    rmv_w = xa_air_m4b_rmv_def_workers(defs, {})
    omap = (
        {}
        if al_num_eq(al_len(rmv_w), 0)
        else xa_air_m4b_rmv_owner_map(map_keys(fn_sigs), fn_sigs, rmv_w, {})
    )
    rmv_excl = ({} if al_num_eq(al_len(omap), 0) else xa_air_m4b_top_rmv_excl(top_defs, omap, {}))
    rmv_allow = (
        {}
        if al_num_eq(al_len(omap), 0)
        else xa_air_m4b_rmv_allow_set(map_keys(omap), omap, rmv_excl, {})
    )
    sp = (None if al_num_eq(al_len(rmv_allow), 0) else xa_air_m4b_split_rmv_defs(defs, omap, None, None))
    use_rc = (
        al_bool((not (sp is None))) and
        (al_bool((not (head(sp) is None))) and al_bool((xa_list_len(head(sp)) <= 128)))
    )
    chunks = (
        (
            lambda rc:
                cons(head(sp), rc)
        )((
                None
                if (tail(sp) is None)
                else xa_air_lpt_partition(xa_air_weight_defs_loop(tail(sp), None), (al_wrap((nchunks - 1)) if (nchunks > 1) else 1))
            ))
        if al_truthy(use_rc)
        else xa_air_lpt_partition(xa_air_weight_defs_loop(defs, None), nchunks)
    )
    return [chunks, use_rc, nth(0, lres), nth(1, lres), nth(2, lres), rmv_allow]

# Run per-chunk `-O1` bounded trap-free tiny leaf inlining and (on chunk 0) closed-world `_rmv` unboxing in parallel.
def xa_air_m4b_o1_chunk_opt(hfuncs, o1_ctx, data_kinds):
    leaves = nth(0, o1_ctx)
    micro = nth(1, o1_ctx)
    rmv_p = nth(3, o1_ctx)
    rmv_allow = nth(4, o1_ctx)
    h1 = (
        hfuncs
        if al_num_eq(al_len(leaves), 0)
        else (
            lambda room:
                (
                    lambda p1:
                        (
                            lambda p2:
                                (
                                    xa_air_m4b_f64_clean_changed(hfuncs, nth(0, p2), data_kinds, None)
                                    if al_truthy(nth(2, p2))
                                    else hfuncs
                                )
                        )((
                                p1
                                if al_num_eq(al_len(micro), 0)
                                else xa_air_m4b_thin_pass(
                                    nth(0, p1),
                                    micro,
                                    xa_air_m4b_name_set(map_keys(micro), {}),
                                    None,
                                    nth(1, p1),
                                    nth(2, p1),
                                    None
                                )
                            ))
                )(xa_air_m4b_thin_pass(
                        hfuncs,
                        leaves,
                        xa_air_m4b_name_set(map_keys(leaves), {}),
                        True,
                        room,
                        None,
                        None
                    ))
        )(al_wrap((al_wrap((15 * al_wrap((xa_air_m4b_fns_insts(hfuncs, 0) + 200)))) // 1000)))
    )
    if al_truthy(rmv_p):
        return xa_air_m4b_o1_unbox_rmv_fns_allow(h1, data_kinds, rmv_allow)
    else:
        return h1

# True when `lbl` is an unseen `"rt_clo_*"` candidate string (zero `bclo-tbl` lookup inside parallel workers).
# local
def xa_air_m4b_raw_bclo_p(lbl, seen):
    return (
        (
            (
                al_bool((not al_truthy(xa_sb_has_p(lbl, seen))))
                if al_truthy(string_eq_at(lbl, 0, "rt_clo_"))
                else None
            )
            if al_num_eq(al_at(lbl, 0), 114)
            else None
        )
        if (al_len(lbl) >= 7)
        else None
    )

# Iteratively collect unseen `"rt_clo_*"` candidate strings from S-expression worklist `xs`/`stk` without `bclo-tbl`.
# local
def xa_air_m4b_scan_list_raw_bclos(xs, stk, seen, acc):
    if (xs is None):
        if (stk is None):
            return cons(seen, acc)
        else:
            return xa_air_m4b_scan_list_raw_bclos(head(stk), tail(stk), seen, acc)
    elif pairp(xs):
        hd = head(xs)
        tl = tail(xs)
        if pairp(hd):
            h1 = head(hd)
            h2 = tail(hd)
            if (pairp(h2) and (tail(h2) is None) and symbolp(h1) and al_truthy(xa_air_rt_air_tag_sym_p(h1))):
                v = head(h2)
                if stringp(v):
                    if al_truthy(xa_air_m4b_raw_bclo_p(v, seen)):
                        return xa_air_m4b_scan_list_raw_bclos(tl, stk, xa_sb_put(v, True, seen), cons(v, acc))
                    else:
                        return xa_air_m4b_scan_list_raw_bclos(tl, stk, seen, acc)
                elif (numberp(v) or (v is None) or f64p(v)):
                    return xa_air_m4b_scan_list_raw_bclos(tl, stk, seen, acc)
                else:
                    return xa_air_m4b_scan_list_raw_bclos(h2, (stk if (tl is None) else cons(tl, stk)), seen, acc)
            else:
                return xa_air_m4b_scan_list_raw_bclos(hd, (stk if (tl is None) else cons(tl, stk)), seen, acc)
        elif stringp(hd):
            if al_truthy(xa_air_m4b_raw_bclo_p(hd, seen)):
                return xa_air_m4b_scan_list_raw_bclos(tl, stk, xa_sb_put(hd, True, seen), cons(hd, acc))
            else:
                return xa_air_m4b_scan_list_raw_bclos(tl, stk, seen, acc)
        elif symbolp(hd):
            if al_truthy(xa_air_rt_air_tag_sym_p(hd)):
                return xa_air_m4b_scan_list_raw_bclos(tl, stk, seen, acc)
            else:
                s = symbol_to_string(hd)
                if al_truthy(xa_air_m4b_raw_bclo_p(s, seen)):
                    return xa_air_m4b_scan_list_raw_bclos(tl, stk, xa_sb_put(s, True, seen), cons(s, acc))
                else:
                    return xa_air_m4b_scan_list_raw_bclos(tl, stk, seen, acc)
        elif vecp(hd):
            return xa_air_m4b_scan_list_raw_bclos(xa_air_rt_push_vec_elems(hd, 0, al_len(hd), None), (stk if (tl is None) else cons(tl, stk)), seen, acc)
        else:
            return xa_air_m4b_scan_list_raw_bclos(tl, stk, seen, acc)
    elif (stringp(xs) or symbolp(xs) or vecp(xs)):
        return xa_air_m4b_scan_list_raw_bclos([xs], stk, seen, acc)
    else:
        return xa_air_m4b_scan_list_raw_bclos(None, stk, seen, acc)

# Collect unseen `"rt_clo_*"` candidates from block instructions `insts[i..n)` (including `h.clo.new` callees).
# local
def xa_air_m4b_collect_insts_raw_bclos(insts, i, n, seen, acc):
    if (i >= n):
        return cons(seen, acc)
    else:
        ins = xa_air_v_inst_at(insts, i)
        op0 = xa_air_inst_op(ins)
        op = (op0 if stringp(op0) else str(op0))
        args = xa_air_inst_args(ins)
        res1 = (
            (
                lambda lbl:
                    (
                        xa_air_m4b_scan_list_raw_bclos(args, None, xa_sb_put(lbl, True, seen), cons(lbl, acc))
                        if (stringp(lbl) and al_truthy(xa_air_m4b_raw_bclo_p(lbl, seen)))
                        else xa_air_m4b_scan_list_raw_bclos(args, None, seen, acc)
                    )
            )(xa_air_rt_resolve_clo_lbl(xa_air_v_callee_name(args)))
            if (al_num_eq(al_len(op), 9) and al_equal(op, "h.clo.new"))
            else xa_air_m4b_scan_list_raw_bclos(args, None, seen, acc)
        )
        return xa_air_m4b_collect_insts_raw_bclos(insts, al_wrap((i + 1)), n, head(res1), tail(res1))

# Collect unseen `"rt_clo_*"` candidates across all blocks and terminators `blks[b..nb)` without `bclo-tbl`.
# local
def xa_air_m4b_collect_blks_raw_bclos(blks, b, nb, seen, acc):
    if (b >= nb):
        return cons(seen, acc)
    else:
        blk = xa_air_v_blk_at(blks, b)
        insts = xa_air_blk_insts(blk)
        r0 = xa_air_m4b_collect_insts_raw_bclos(insts, 0, xa_air_v_ninsts(insts), seen, acc)
        tm = xa_air_blk_term(blk)
        r1 = (
            r0
            if (tm is None)
            else xa_air_m4b_scan_list_raw_bclos(xa_air_term_args(tm), None, head(r0), tail(r0))
        )
        return xa_air_m4b_collect_blks_raw_bclos(blks, al_wrap((b + 1)), nb, head(r1), tail(r1))

# Dispatch S-expression bclo scanning to raw `"rt_clo_*"` collection when `tbl` is `'raw`, else `xa-air-rt-scan-sexp-bclos`.
def xa_air_m4b_scan_sexp_bclos(stk, tbl, seen, acc):
    if al_eq(tbl, sym("raw")):
        return xa_air_m4b_scan_list_raw_bclos(stk, None, seen, acc)
    else:
        return xa_air_rt_scan_sexp_bclos(stk, tbl, seen, acc)

# Dispatch AIR block bclo scanning to raw `"rt_clo_*"` collection when `tbl` is `'raw`, else `xa-air-rt-collect-blks-bclos`.
def xa_air_m4b_collect_blks_bclos(blks, nb, tbl, seen, acc):
    if al_eq(tbl, sym("raw")):
        return xa_air_m4b_collect_blks_raw_bclos(blks, 0, nb, seen, acc)
    else:
        return xa_air_rt_collect_blks_bclos(blks, 0, nb, tbl, seen, acc)

# Filter worker raw `"rt_clo_*"` candidate list `xs` against parent `bclo-tbl` while preserving order.
def xa_air_m4b_filter_bclos(xs, tbl, acc):
    if (xs is None):
        return reverse(acc)
    else:
        x = head(xs)
        return xa_air_m4b_filter_bclos(tail(xs), tbl, (cons(x, acc) if al_truthy(xa_sb_has_p(x, tbl)) else acc))

# Strip trailing `"__pwf"` suffix from a PTW twin function name to match its base function's closed-world key.
def xa_air_m4b_base_nm(nm):
    n = al_len(nm)
    if ((n > 5) and al_truthy(string_eq_at(nm, al_wrap((n - 5)), "__pwf"))):
        return al_sub(nm, 0, al_wrap((n - 5)))
    else:
        return nm

# True when `fn` is an eligible non-entry, non-FFI `mod-local` candidate for closed-world KD/`hrel` seeding.
def xa_air_m4b_mod_local_ok_p(fn):
    a = xa_air_fn_attrs(fn)
    return (
        (
            al_bool((not al_truthy(xa_air_v_has_attr_p(a, "entry")))) and
            al_bool((not al_truthy(xa_air_v_has_attr_p(a, "ffi-export"))))
        )
        if al_truthy(xa_air_v_has_attr_p(a, "mod-local"))
        else None
    )

# Capture minimal `(nm fn-params b0-params)` metadata for post-wave `hrel` hit validation when `fn` is eligible.
# local
def xa_air_m4b_hrel_meta_push(fn, kd_ctx, meta):
    nm = str(xa_air_fn_name(fn))
    bnm = xa_air_m4b_base_nm(nm)
    blks = xa_air_fn_blocks(fn)
    nb = (al_len(blks) if vecp(blks) else 0)
    if ((nb > 0) and
        al_truthy(xa_air_opt_loop_enabled_p(fn)) and
        ((kd_ctx is None) or ((not (nm in head(kd_ctx))) and (not (bnm in head(kd_ctx))))) and
        (al_truthy(xa_air_m4b_mod_local_ok_p(fn)) or (not al_equal(nm, bnm)))):
        return cons([nm, xa_air_fn_params(fn), xa_air_blk_params(blks[0])], meta)
    else:
        return meta

# Collect block-index successor list from terminator operands `args` (`blk-ref` and `sw-arm` targets).
# local
def xa_air_m4b_term_succs(args, blkidx, acc):
    if (args is None):
        return acc
    else:
        a = head(args)
        tg = xa_air_v_op_tag(a)
        bref = (a if al_eq(tg, sym("blk-ref")) else (nth(2, a) if al_eq(tg, sym("sw-arm")) else None))
        tid = (
            blkidx.get(xa_air_v_op_arg1(bref))
            if (pairp(bref) and al_eq(head(bref), sym("blk-ref")))
            else None
        )
        return xa_air_m4b_term_succs(tail(args), blkidx, (cons(tid, acc) if numberp(tid) else acc))

# True when any instruction in `insts[i..n)` is `h.case` or references a block (`blk-ref`) via an abnormal edge.
# local
def xa_air_m4b_insts_abn_p(insts: list[Any], i: int, n: int):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        if (al_equal(op, "h.case") or al_equal(op, "h.catch.enter")):
            return True
        else:
            return xa_air_m4b_insts_abn_p(insts, al_wrap((i + 1)), n)

# Iterative 3-color DFS over `!i64-vec` `color` (0=white, 1=gray, 2=black) detecting any cycle reachable from block 0.
# local
# !unique: color: !i64-vec
def xa_air_m4b_dfs_cycle(stk, color: list[int], blocks: list[Any], blkidx):
    if (stk is None):
        return None
    else:
        top = head(stk)
        u = head(top)
        ss = tail(top)
        if (ss is None):
            return xa_air_m4b_dfs_cycle(tail(stk), i64_vec_set(color, u, 2), blocks, blkidx)
        else:
            v = head(ss)
            rem = tail(ss)
            cv = al_vec_ref(color, v)
            if al_num_eq(cv, 1):
                return True
            elif al_num_eq(cv, 2):
                return xa_air_m4b_dfs_cycle(cons(cons(u, rem), tail(stk)), color, blocks, blkidx)
            else:
                vblk = al_vec_ref(blocks, v)
                viv = xa_air_blk_insts(vblk)
                if al_truthy(xa_air_m4b_insts_abn_p(viv, 0, al_len(viv))):
                    return True
                else:
                    vtm = xa_air_blk_term(vblk)
                    vss = (None if (vtm is None) else xa_air_m4b_term_succs(xa_air_term_args(vtm), blkidx, None))
                    return xa_air_m4b_dfs_cycle(cons(cons(v, vss), cons(cons(u, rem), tail(stk))), i64_vec_set(color, v, 1), blocks, blkidx)

# True when `blocks` contains any reachable cycle or abnormal block-target op (`h.case`/`h.catch.enter`) from block 0.
# Uses `xa-air-opt-licm-has-retreat-p` first so forward-ordered DAGs return `nil` with zero `!i64-vec` allocations.
def xa_air_m4b_blks_has_cycle_p(blocks: list[Any], blkidx):
    nb = (al_len(blocks) if vecp(blocks) else 0)
    if ((nb <= 0) or
        (blkidx is None) or
        (not al_truthy(xa_air_opt_licm_has_retreat_p(blocks, 0, nb, blkidx)))):
        return None
    else:
        b0 = blocks[0]
        iv0 = xa_air_blk_insts(b0)
        if al_truthy(xa_air_m4b_insts_abn_p(iv0, 0, al_len(iv0))):
            return True
        else:
            tm0 = xa_air_blk_term(b0)
            s0 = (None if (tm0 is None) else xa_air_m4b_term_succs(xa_air_term_args(tm0), blkidx, None))
            return xa_air_m4b_dfs_cycle([cons(0, s0)], i64_vec_set(([0] * nb), 0, 1), blocks, blkidx)

# Scan instructions `insts[i..n)` setting feature bits: 4=l.sar, 8=l.ult, 16=l.loadx, 32=f64, 64=l.sdiv/udiv, 128=l.load, 256=or/xor/trunc.
# local
def xa_air_m4b_l_op_mask_insts(insts: list[Any], i: int, n: int, m: int) -> int:
    if ((i >= n) or al_num_eq((m & 508), 508)):
        return m
    else:
        op = str(xa_air_inst_op(al_vec_ref(insts, i)))
        bit = (4 if al_equal(op, "l.sar") else (8 if al_equal(op, "l.ult") else (16 if al_equal(op, "l.loadx") else (128 if al_equal(op, "l.load") else (256 if (al_equal(op, "l.or") or al_equal(op, "l.xor") or al_equal(op, "l.trunc")) else (64 if (al_equal(op, "l.sdiv") or al_equal(op, "l.udiv")) else (32 if (al_equal(op, "l.fcmp") or
            al_equal(op, "l.fmin") or
            al_equal(op, "l.fmax") or
            al_equal(op, "l.fsub") or
            al_equal(op, "l.fneg") or
            al_equal(op, "l.fabs") or
            al_equal(op, "l.fadd") or
            al_equal(op, "l.fmul") or
            al_equal(op, "l.fdiv") or
            al_equal(op, "l.fsqrt") or
            al_equal(op, "l.ffloor") or
            al_equal(op, "l.fceil") or
            al_equal(op, "l.ftrunc") or
            al_equal(op, "h.f64.box") or
            al_equal(op, "h.f64.unbox")) else 0)))))))
        return xa_air_m4b_l_op_mask_insts(insts, al_wrap((i + 1)), n, (m | bit))

# Single-pass O(insts) feature bitmask across `blocks[b..nb)` (bit 1=cold/pwf-cold, 2=loop-header, 4..256=opcodes).
# local
def xa_air_m4b_l_scan_mask_loop(blocks: list[Any], b: int, nb: int, m: int) -> int:
    if ((b >= nb) or al_num_eq(m, 511)):
        return m
    else:
        blk = al_vec_ref(blocks, b)
        ba = xa_air_blk_attrs(blk)
        m1 = (
            (m | 1)
            if (al_truthy(xa_air_v_has_attr_p(ba, "cold")) or al_truthy(xa_air_v_has_attr_p(ba, "pwf-cold")))
            else m
        )
        m2 = ((m1 | 2) if al_truthy(xa_air_v_has_attr_p(ba, "loop-header")) else m1)
        iv = xa_air_blk_insts(blk)
        return xa_air_m4b_l_scan_mask_loop(blocks, al_wrap((b + 1)), nb, xa_air_m4b_l_op_mask_insts(iv, 0, al_len(iv), m2))

# Prescanned bit-identical M4b twin of `xa-air-opt-l-fn-pre`: skips provably no-op loop/f64/bswap/str-bypass/O2 passes.
def xa_air_m4b_opt_l_fn_pre(fn0):
    f00 = xa_air_opt_l_fn_core(xa_air_wproof_peer_drop(fn0))
    b00 = xa_air_fn_blocks(f00)
    nb0 = (al_len(b00) if vecp(b00) else 0)
    loop_p = xa_air_opt_loop_enabled_p(f00)
    pm = (
        xa_air_m4b_l_scan_mask_loop(b00, 0, nb0, 0)
        if (nb0 >= (12 if al_truthy(loop_p) else 32))
        else 511
    )
    if (not al_truthy(loop_p)):
        fa1 = (f00 if al_num_eq((pm & 260), 0) else xa_air_opt_l_bswap_fn(f00))
        fa2 = xa_air_opt_l_unswitch_fn(fa1)
        f0a = (fa2 if (al_eq(fa2, f00) and al_num_eq((pm & 32), 0)) else xa_air_opt_l_fminmax_fn(fa2))
        cyc = xa_air_m4b_blks_has_cycle_p(xa_air_fn_blocks(f0a), xa_air_fn_blkidx(f0a))
        f1 = (xa_air_opt_licm_fn(xa_air_opt_licm_vsum_fn(f0a)) if al_truthy(cyc) else f0a)
        caps1 = xa_air_fn_caps(f1)
        f2 = (
            xa_air_opt_l_fn_core(f1)
            if ((not al_eq(f1, f0a)) and
                numberp(caps1) and
                (not al_num_eq((caps1 & 512), 0)) and
                (not al_num_eq(al_len(xa_air_fn_blocks(f1)), al_len(xa_air_fn_blocks(f0a)))))
            else f1
        )
        f2a = (xa_air_opt_l_hoist_imm64_fn(xa_air_opt_l_unroll_scan_fn(f2)) if al_truthy(cyc) else f2)
        return xa_air_opt_l_cse_imm64_fn(f2a)
    else:
        fa1 = (f00 if al_num_eq((pm & 260), 0) else xa_air_opt_l_bswap_fn(f00))
        fa2 = xa_air_opt_licm_sink_fn(fa1)
        fa3 = xa_air_opt_l_unswitch_fn(fa2)
        fa4 = (
            fa3
            if (al_eq(fa3, f00) and (al_num_eq((pm & 8), 0) or al_num_eq((pm & 128), 0)))
            else xa_air_opt_l_str_bypass_fn(fa3)
        )
        fa5 = (fa4 if (al_eq(fa4, f00) and al_num_eq((pm & 32), 0)) else xa_air_opt_l_fminmax_fn(fa4))
        f0 = xa_air_opt_l_alg_fold_fn(xa_air_opt_l_ifconv_fn(fa5))
        cyc = xa_air_m4b_blks_has_cycle_p(xa_air_fn_blocks(f0), xa_air_fn_blkidx(f0))
        f1 = (xa_air_opt_licm_fn(xa_air_opt_licm_vsum_fn(f0)) if al_truthy(cyc) else f0)
        caps1 = xa_air_fn_caps(f1)
        f2 = (
            xa_air_opt_l_fn_core(f1)
            if ((not al_eq(f1, f0)) and
                numberp(caps1) and
                (not al_num_eq((caps1 & 512), 0)) and
                (not al_num_eq(al_len(xa_air_fn_blocks(f1)), al_len(xa_air_fn_blocks(f0)))))
            else f1
        )
        if al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(f2), "opt-size")):
            return xa_air_opt_l_o2_post_pre(
                xa_air_opt_l_cse_imm64_fn(
                    (
                        xa_air_opt_l_hoist_imm64_fn(xa_air_opt_l_o2_pre(f2))
                        if al_truthy(cyc)
                        else xa_air_opt_l_o2_pre(f2)
                    )
                )
            )
        elif al_truthy(cyc):
            return xa_air_opt_l_o2_post_pre(xa_air_opt_l_cse_imm64_fn(xa_air_opt_l_hoist_imm64_fn(xa_air_opt_bw_fn(xa_air_opt_loop_fn(xa_air_opt_l_o2_pre(xa_air_opt_l_unroll_scan_fn(f2)))))))
        else:
            f2p = (f2 if (al_eq(f2, f00) and al_num_eq((pm & 40), 0)) else xa_air_opt_l_o2_pre(f2))
            f2b = (f2p if (al_eq(f2p, f00) and al_num_eq((pm & 8), 0)) else xa_air_opt_bw_fn(f2p))
            return xa_air_opt_l_o2_post_pre(xa_air_opt_l_cse_imm64_fn(f2b))

# Prescanned bit-identical M4b twin of `xa-air-opt-l-fn-post-ro`: skips provably no-op DAG `uiv2` rollback loops
# (`c-base == 0`), `-O1`-only skips, and idempotent `r1-sar3` / `r1-sink-br` re-runs.
def xa_air_m4b_opt_l_fn_post_ro(fn, ro_fns):
    nm = str(xa_air_fn_name(fn))
    bnm = xa_air_m4b_base_nm(nm)
    if (not al_equal(nm, bnm)):
        return xa_air_opt_l_fn_post_ro(fn, ro_fns)
    else:
        loop_p = xa_air_opt_loop_enabled_p(fn)
        blks = xa_air_fn_blocks(fn)
        nb = (al_len(blks) if vecp(blks) else 0)
        probe_p = (xa_air_pwf_any_probe_p(blks, 0, nb) if (nb >= 4) else None)
        cyc = (
            xa_air_m4b_blks_has_cycle_p(blks, xa_air_fn_blkidx(fn))
            if (al_truthy(loop_p) and (not al_truthy(probe_p)))
            else True
        )
        q0 = (xa_air_opt_pwf_fn_ro(fn, ro_fns) if al_truthy(probe_p) else fn)
        q1a = (q0 if (not al_truthy(loop_p)) else (xa_air_opt_l_shl_factor_fn(q0) if (al_truthy(probe_p) or al_truthy(cyc)) else (
            lambda fb0:
                (
                    lambda fb1:
                        (fb1 if (al_eq(fb0, q0) and al_eq(fb1, fb0)) else xa_air_opt_l_shl_factor_core(fb1))
                )(xa_air_opt_l_cold_sink_fn(fb0))
        )(xa_air_opt_l_shl_factor_core(q0))))
        q1 = (
            q1a
            if ((not al_truthy(loop_p)) or al_eq(q1a, q0))
            else xa_air_opt_l_demanded_mask_fn(xa_air_opt_l_idx_disp_fn(xa_air_opt_l_ovf_cse_fn(q1a)))
        )
        if (not al_truthy(loop_p)):
            q5 = xa_air_opt_br_select_fn(xa_air_opt_sb_batch_fn(q1))
            if (xa_air_wproof_calls_of(q5) is None):
                return q5
            else:
                return xa_air_wproof_l_check(q5)
        else:
            q6 = xa_air_opt_r1_dedup_phi_fn(xa_air_opt_br_select_fn(xa_air_opt_sb_batch_fn(xa_air_opt_lv_id_tramp_fn(q1))))
            qblks = xa_air_fn_blocks(q6)
            qnb = al_len(qblks)
            qm = (xa_air_m4b_l_scan_mask_loop(qblks, 0, qnb, 0) if (qnb >= 16) else 511)
            q7 = xa_air_opt_r1_sar3_fn(q6)
            s3f1 = al_eq(q7, q6)
            q8 = (q7 if al_num_eq((qm & 2), 0) else xa_air_opt_r1_unbox_lh_fn(q7))
            q9 = (
                q8
                if (al_eq(q8, q7) and (al_num_eq((qm & 4), 0) or al_num_eq((qm & 8), 0)))
                else xa_air_opt_r1_ult_add_fn(q8)
            )
            skip10 = ((al_eq(q8, q7) and al_eq(q9, q8)) if al_truthy(s3f1) else None)
            q10 = (q9 if al_truthy(skip10) else xa_air_opt_r1_sar3_fn(q9))
            s3f2 = (True if al_truthy(skip10) else al_eq(q10, q9))
            q11 = (q10 if (al_eq(q10, q6) and al_num_eq((qm & 8), 0)) else xa_air_opt_r1_bce_win_fn(q10))
            q12 = (q11 if (al_eq(q11, q6) and al_num_eq((qm & 4), 0)) else xa_air_opt_r1_untag_use_fn(q11))
            q13 = (
                q12
                if (al_truthy(s3f2) and al_eq(q11, q10) and al_eq(q12, q11))
                else xa_air_opt_r1_sar3_fn(q12)
            )
            q14 = xa_air_opt_r2_post_dom_fn(q13)
            q15 = xa_air_opt_r1_sink_br_fn(q14)
            q16 = (q15 if (al_eq(q15, q6) and al_num_eq((qm & 16), 0)) else xa_air_opt_r1_load2_win_fn(q15))
            q17 = (q16 if (al_eq(q15, q14) and al_eq(q16, q15)) else xa_air_opt_r1_sink_br_fn(q16))
            q18 = xa_air_opt_r1_sink_cold_fn(q17)
            if (xa_air_wproof_calls_of(q18) is None):
                return q18
            else:
                return xa_air_wproof_l_check(q18)

# Prescanned bit-identical M4b twin of `xa-air-opt-l-fn`.
def xa_air_m4b_opt_l_fn(fn0):
    return xa_air_m4b_opt_l_fn_post_ro(xa_air_m4b_opt_l_fn_pre(fn0), None)

