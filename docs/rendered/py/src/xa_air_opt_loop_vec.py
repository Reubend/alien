# [Alien pure view (python) | 195 fns, 0 structs | 0 effectful]
from __future__ import annotations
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
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# True when indexed memory op scale `isc` and index `idx` access unit-strided lane `u` of stride `sc`: either
# untagged IV `u` with scale `sc`, or (for 8-byte lanes on a tagged IV) raw tagged bits `X` with scale 1.
def xa_air_opt_lv_idx_ok_p(idx, isc, sc: int, iv, fx):
    return al_or(
        (xa_air_opt_loop_u_p(idx, iv[1], iv[2], fx) if al_equal(isc, sc) else None),
        lambda: (
            (
                (xa_air_opt_loop_x_p(idx, iv[1], True, fx) if al_equal(isc, 1) else None)
                if al_truthy(iv[2])
                else None
            )
            if al_num_eq(sc, 8)
            else None
        )
    )

# True when `op` is a `l.loadx` reading a contiguous unit-indexed element of type `ety`, scale `sc`, offset `off`
# from an invariant vector/string with kind `kind`, using the loop's IV. Returns the base operand or nil.
def xa_air_opt_lv_loadx_base(ins, ety, sc: int, off: int, kind, lp, iv, fx):
    op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
    args = xa_air_inst_args(ins)
    if (al_equal(op, "l.loadx") and
        al_num_eq(xa_list_len(args), 5) and
        pairp(nth(0, args)) and
        al_eq(head(nth(0, args)), sym("imm-type")) and
        al_equal(str(nth(1, nth(0, args))), ety) and
        al_equal(xa_air_opt_loop_imm(nth(4, args)), off) and
        al_truthy(xa_air_opt_lv_idx_ok_p(nth(2, args), xa_air_opt_loop_imm(nth(3, args)), sc, iv, fx)) and
        al_truthy(xa_air_opt_licm_var_p(nth(1, args))) and
        al_truthy(xa_air_opt_loop_kind_p(xa_air_opt_licm_facts_of(nth(1, nth(1, args)), fx[2]), kind)) and
        al_truthy(xa_air_opt_loop_inv_p(nth(1, args), lp, fx))):
        return nth(1, args)
    else:
        return None

# True when operand `a` is `(l.loadx ...)` matching `xa-air-opt-lv-loadx-base`; returns base operand or nil.
def xa_air_opt_lv_loadx_op(a, ety, sc: int, off: int, kind, lp, iv, fx):
    ins = (xa_air_opt_loop_def(nth(1, a), fx) if al_truthy(xa_air_opt_licm_var_p(a)) else None)
    if (ins is None):
        return None
    else:
        return xa_air_opt_lv_loadx_base(ins, ety, sc, off, kind, lp, iv, fx)

# True when `a` is an `i64` zero-extension of a contiguous `i8` load from `kind` at offset `off`: returns (base .
# nil) for untagged `(l.zext i64 b)` or (base . t) for tagged `(l.shl (l.zext i64 b) 3)`, else nil.
def xa_air_opt_lv_byte_op(a, kind, off: int, lp, iv, fx):
    op = xa_air_opt_loop_def_op(a, fx)
    args = xa_air_opt_loop_def_args(a, fx)
    if (al_equal(op, "l.zext") and al_num_eq(xa_list_len(args), 2)):
        b = xa_air_opt_lv_loadx_op(nth(1, args), "i8", 1, off, kind, lp, iv, fx)
        if (b is None):
            return None
        else:
            return cons(b, None)
    elif (al_equal(op, "l.shl") and
        al_num_eq(xa_list_len(args), 2) and
        al_equal(xa_air_opt_loop_imm(nth(1, args)), 3)):
        z = nth(0, args)
        za = (xa_air_opt_loop_def_args(z, fx) if al_equal(xa_air_opt_loop_def_op(z, fx), "l.zext") else None)
        b = (
            xa_air_opt_lv_loadx_op(nth(1, za), "i8", 1, off, kind, lp, iv, fx)
            if (pairp(za) and al_num_eq(xa_list_len(za), 2))
            else None
        )
        if (b is None):
            return None
        else:
            return cons(b, True)
    else:
        return None

# Checks that every header parameter of `lp` other than `pidx` and the allowed varying indices `ok-idxs` is loop
# invariant (passed back unchanged by the latch).
def xa_air_opt_lv_other_inv_p(hps, k: int, pidx, ok_idxs, lp, fx):
    if (hps is None):
        return True
    elif (al_num_eq(k, pidx) or
        al_truthy(xa_air_opt_lv_mem_i64_p(k, ok_idxs)) or
        al_equal(nth(k, lp[6]), [sym("var"), nth(0, head(hps))])):
        return xa_air_opt_lv_other_inv_p(tail(hps), al_wrap((k + 1)), pidx, ok_idxs, lp, fx)
    else:
        return None

# True when integer `x` appears in list `xs`.
def xa_air_opt_lv_mem_i64_p(x: int, xs):
    if (xs is None):
        return None
    elif al_num_eq(x, head(xs)):
        return True
    else:
        return xa_air_opt_lv_mem_i64_p(x, tail(xs))

# Replaces element at index `idx` of list `xs` with `val`.
def xa_air_opt_lv_set_nth(xs, idx: int, val, k: int, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xa_air_opt_lv_set_nth(tail(xs), idx, val, al_wrap((k + 1)), cons((val if al_num_eq(k, idx) else head(xs)), acc))

# True when `op` is a pure integer/unsigned/float comparison producing `b1`.
def xa_air_opt_lv_cmp_op_p(op):
    return (
        al_equal(op, "l.eq") or
        (
            al_equal(op, "l.ne") or
            (
                al_equal(op, "l.lt") or
                (
                    al_equal(op, "l.le") or
                    (
                        al_equal(op, "l.gt") or
                        (
                            al_equal(op, "l.ge") or
                            (
                                al_equal(op, "l.ult") or
                                (
                                    al_equal(op, "l.ule") or
                                    (al_equal(op, "l.ugt") or (al_equal(op, "l.uge") or al_equal(op, "l.fcmp")))
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# True when a block contains no calls, allocs, stores, or region/sync ops (pure reads/ALU/comparisons only).
def xa_air_opt_lv_pure_blk_p(blk):
    return xa_air_opt_lv_pure_insts_p(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)))

# Tail-recursive instruction scan for xa-air-opt-lv-pure-blk-p.
def xa_air_opt_lv_pure_insts_p(insts, i: int, n: int):
    if (i >= n):
        return True
    else:
        op = xa_air_opt_licm_opstr(xa_air_inst_op(al_vec_ref(insts, i)))
        if (al_eq(xa_air_opt_licm_op_class(op), sym("pure")) or
            al_truthy(xa_air_opt_lv_cmp_op_p(op)) or
            al_equal(op, "l.load") or
            al_equal(op, "l.loadx") or
            al_equal(op, "l.mul.ovf")):
            return xa_air_opt_lv_pure_insts_p(insts, al_wrap((i + 1)), n)
        else:
            return None

# True when every non-cold block in `bids` is pure (no calls, allocs, stores, or region/sync ops).
def xa_air_opt_lv_noncold_pure_p(bids, blocks):
    if (bids is None):
        return True
    else:
        blk = al_vec_ref(blocks, head(bids))
        if (al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "cold")) or
            al_truthy(xa_air_opt_lv_pure_blk_p(blk))):
            return xa_air_opt_lv_noncold_pure_p(tail(bids), blocks)
        else:
            return None

# Counts `l.loadx` and `l.storex` instructions in `blk`: returns `(nloads . nstores)`.
def xa_air_opt_lv_mem_counts(insts, i: int, n: int, nl: int, ns: int):
    if (i >= n):
        return cons(nl, ns)
    else:
        op = xa_air_opt_licm_opstr(xa_air_inst_op(al_vec_ref(insts, i)))
        return xa_air_opt_lv_mem_counts(insts, al_wrap((i + 1)), n, (al_wrap((nl + 1)) if al_equal(op, "l.loadx") else nl), (al_wrap((ns + 1)) if al_equal(op, "l.storex") else ns))

# Builds the common vector loop header block `vhdr`: params copied from `H` (plus `extra-ps`), tests `X <= lim_v`,
# branches to `vbody` or `exit-ref`. Returns `(vhdr-blk vhdr-name h-vars extra-vars xv taken)`.
def xa_air_opt_lv_mk_vhdr(lp, iv, fx, lim_v, extra_ps, vbody_name, exit_ref_fn, taken):
    hps = xa_air_blk_params(al_vec_ref(fx[0], lp[0]))
    vn = xa_air_opt_loop_fresh_blk(lp[5], "_vec", 0, fx[1], taken)
    r = xa_air_opt_loop_name_vals(hps, fx, {}, map_put(taken, vn, True))
    vps = xa_air_opt_loop_ren_params(hps, head(r), None)
    hvars = xa_air_opt_loop_param_vars(vps, None)
    evars = xa_air_opt_loop_param_vars(extra_ps, None)
    ms0 = xa_air_opt_loop_ms(tail(r))
    ivop = nth(iv[0], hvars)
    xv = (
        xa_air_opt_loop_emit(ms0, "lv_vx", "i64", "l.val.bits", [ivop], fx)
        if al_truthy(iv[2])
        else cons(ivop, ms0)
    )
    cv = xa_air_opt_loop_emit(tail(xv), "lv_vc", "b1", "l.le", [head(xv), lim_v], fx)
    eref = (
        [sym("blk-ref"), exit_ref_fn, append(hvars, evars)]
        if stringp(exit_ref_fn)
        else [sym("blk-ref"), lp[5], hvars]
    )
    term = xa_air_mk_term("br", [head(cv), [sym("blk-ref"), vbody_name, None], eref], None, None)
    blk = xa_air_mk_blk(
        -1,
        vn,
        append(vps, extra_ps),
        xa_air_list_to_vec(reverse(tail(cv)[0])),
        term,
        ["loop-header"]
    )
    return [blk, vn, hvars, evars, head(xv), tail(cv)[1]]

# Emits the common vector preheader range checks (`b0 >= 0`, `lim_v = L - W*step`, `lim_v < L`, `b0 <= lim_v`, `L +
# step > L`, and `u_hi = untag(L - 1)`): returns `#(conds lim_v ml uhi ms)` or nil.
def xa_air_opt_lv_pre_range(lp, iv, fx, dk, w: int):
    am = dk[2]
    pval = iv[2]
    step = iv[5]
    wstep = al_wrap((w * step))
    b0 = xa_air_opt_loop_b0(iv, dk, xa_air_opt_loop_ms(dk[3]), fx)
    ml = xa_air_opt_loop_mat(iv[4], lp, fx, am, tail(b0), 0)
    if (ml is None):
        return None
    else:
        c1 = xa_air_opt_loop_emit(tail(ml), "lv_nn", "b1", "l.ge", [head(b0), [sym("imm-i"), 0]], fx)
        limv = xa_air_opt_loop_emit(tail(c1), "lv_vl", "i64", "l.sub", [head(ml), [sym("imm-i"), wstep]], fx)
        c2 = xa_air_opt_loop_emit(tail(limv), "lv_vw", "b1", "l.lt", [head(limv), head(ml)], fx)
        c3 = xa_air_opt_loop_emit(tail(c2), "lv_vt", "b1", "l.le", [head(b0), head(limv)], fx)
        lc = xa_air_opt_loop_emit(tail(c3), "lv_lc", "i64", "l.add", [head(ml), [sym("imm-i"), step]], fx)
        c4 = xa_air_opt_loop_emit(tail(lc), "lv_nw", "b1", "l.gt", [head(lc), head(ml)], fx)
        lm1 = xa_air_opt_loop_emit(tail(c4), "lv_m1", "i64", "l.sub", [head(ml), [sym("imm-i"), 1]], fx)
        uhi = (
            xa_air_opt_loop_emit(tail(lm1), "lv_uh", "i64", "l.sar", [head(lm1), [sym("imm-i"), 3]], fx)
            if al_truthy(pval)
            else lm1
        )
        return [[head(c1), head(c2), head(c3), head(c4)], head(limv), head(ml), head(uhi), tail(uhi)]

# Emits a bounds check `uhi < len(v)` for vector/string `v` (length offset `loff`: 3 for pvec, 6 for string): returns
# `(cond . state)`.
def xa_air_opt_lv_chk_len(v, loff: int, uhi, ms, fx):
    ln = xa_air_opt_loop_emit(
        ms,
        "lv_ln",
        "i64",
        "l.load",
        [[sym("imm-type"), "i64"], v, [sym("imm-i"), loff]],
        fx
    )
    return xa_air_opt_loop_emit(tail(ln), "lv_bl", "b1", "l.lt", [uhi, head(ln)], fx)

# Emits the vector IV advance `i_v + w*step` (re-tagged if `pval`): returns `(iv-next . state)`.
def xa_air_opt_lv_step_iv(xv, iv, w: int, ms, fx):
    xn = xa_air_opt_loop_emit(ms, "lv_vn", "i64", "l.add", [xv, [sym("imm-i"), al_wrap((w * iv[5]))]], fx)
    if al_truthy(iv[2]):
        return xa_air_opt_loop_emit(tail(xn), "lv_vf", "val", "l.fix.word", [head(xn)], fx)
    else:
        return xn

# Emits the byte offset `base_off + idx*sc` for vector load/store (`sc` in 1, 4, 8): returns `(off . state)`.
def xa_air_opt_lv_byte_off(xv, iv, sc: int, boff: int, ms, fx):
    if al_num_eq(sc, 8):
        if al_truthy(iv[2]):
            return xa_air_opt_loop_emit(ms, "lv_of", "i64", "l.add", [xv, [sym("imm-i"), boff]], fx)
        else:
            sh = xa_air_opt_loop_emit(ms, "lv_sh", "i64", "l.shl", [xv, [sym("imm-i"), 3]], fx)
            return xa_air_opt_loop_emit(tail(sh), "lv_of", "i64", "l.add", [head(sh), [sym("imm-i"), boff]], fx)
    elif al_num_eq(sc, 4):
        s = (
            xa_air_opt_loop_emit(ms, "lv_s4", "i64", "l.sar", [xv, [sym("imm-i"), 1]], fx)
            if al_truthy(iv[2])
            else xa_air_opt_loop_emit(ms, "lv_s4", "i64", "l.shl", [xv, [sym("imm-i"), 2]], fx)
        )
        return xa_air_opt_loop_emit(tail(s), "lv_of", "i64", "l.add", [head(s), [sym("imm-i"), boff]], fx)
    else:
        u = (
            xa_air_opt_loop_emit(ms, "lv_vu", "i64", "l.sar", [xv, [sym("imm-i"), 3]], fx)
            if al_truthy(iv[2])
            else cons(xv, ms)
        )
        return xa_air_opt_loop_emit(tail(u), "lv_of", "i64", "l.add", [head(u), [sym("imm-i"), boff]], fx)

# Resolves a single-predecessor non-header block parameter `(var vn)` inside `lp` to its unique incoming argument.
def xa_air_opt_lv_follow_1pred(op, lp, fx):
    if (not al_truthy(xa_air_opt_licm_var_p(op))):
        return op
    else:
        vn = nth(1, op)
        blocks = fx[0]
        hit = xa_air_opt_lv_find_bparam(lp[2], lp[0], blocks, vn)
        if (hit is None):
            return op
        else:
            arg = xa_air_opt_lv_uniq_edge_arg(lp[2], blocks, head(hit), tail(hit), None)
            if ((arg is None) or al_eq(arg, sym("many"))):
                return op
            else:
                return arg

# Finds non-header block `(bname . pidx)` defining block param `vn`, or nil.
def xa_air_opt_lv_find_bparam(bids, h, blocks, vn):
    if (bids is None):
        return None
    elif al_num_eq(head(bids), h):
        return xa_air_opt_lv_find_bparam(tail(bids), h, blocks, vn)
    else:
        blk = al_vec_ref(blocks, head(bids))
        idx = xa_air_opt_loop_param_idx(xa_air_blk_params(blk), vn, 0)
        if (idx >= 0):
            return cons(xa_air_blk_name(blk), idx)
        else:
            return xa_air_opt_lv_find_bparam(tail(bids), h, blocks, vn)

# Scans block refs in `bids` targeting `bname` and returns the unique `pidx`-th arg, nil if none, or 'many.
def xa_air_opt_lv_uniq_edge_arg(bids, blocks, bname, pidx: int, found):
    if (bids is None):
        return found
    else:
        r = xa_air_opt_lv_uniq_refs_arg(xa_air_opt_loop_blk_refs(al_vec_ref(blocks, head(bids))), bname, pidx, found)
        if al_eq(r, sym("many")):
            return sym("many")
        else:
            return xa_air_opt_lv_uniq_edge_arg(tail(bids), blocks, bname, pidx, r)

# Scans block refs list for edges targeting `bname` and extracts `pidx`-th arg.
def xa_air_opt_lv_uniq_refs_arg(refs, bname, pidx: int, found):
    if (refs is None):
        return found
    else:
        rf = head(refs)
        if al_equal(nth(1, rf), bname):
            if (not (found is None)):
                return sym("many")
            else:
                return xa_air_opt_lv_uniq_refs_arg(tail(refs), bname, pidx, nth(pidx, nth(2, rf)))
        else:
            return xa_air_opt_lv_uniq_refs_arg(tail(refs), bname, pidx, found)

# Matches an `i32-vec` load: untagged `(l.sext i64 (l.loadx i32 ...))` when `tag-p = nil`, or tagged `(l.shl ... 3)`
# when `tag-p = t`. Returns the base vector operand or nil.
def xa_air_opt_lv_i32_load(a, tag_p, lp, iv, fx):
    s = (
        (
            nth(0, xa_air_opt_loop_def_args(a, fx))
            if (al_equal(xa_air_opt_loop_def_op(a, fx), "l.shl") and
                al_equal(nth(1, xa_air_opt_loop_def_args(a, fx)), [sym("imm-i"), 3]))
            else None
        )
        if al_truthy(tag_p)
        else a
    )
    if ((not (s is None)) and
        al_equal(xa_air_opt_loop_def_op(s, fx), "l.sext") and
        al_num_eq(xa_list_len(xa_air_opt_loop_def_args(s, fx)), 2)):
        return xa_air_opt_lv_loadx_op(nth(1, xa_air_opt_loop_def_args(s, fx)), "i32", 4, 11, "i32-vec", lp, iv, fx)
    else:
        return None

# Matches an `f32-vec` load: `(l.cvt.f64.f32 (l.loadx f32 ...))` or direct `(l.loadx f32 ...)`. Returns base or nil.
def xa_air_opt_lv_f32_load(a, lp, iv, fx):
    op = xa_air_opt_loop_def_op(a, fx)
    args = xa_air_opt_loop_def_args(a, fx)
    if (al_equal(op, "l.cvt.f64.f32") and al_num_eq(xa_list_len(args), 1)):
        return xa_air_opt_lv_loadx_op(head(args), "f32", 4, 11, "f32-vec", lp, iv, fx)
    else:
        return xa_air_opt_lv_loadx_op(a, "f32", 4, 11, "f32-vec", lp, iv, fx)

# Extracts lane `k` of a `(vec i32 4)` and sign-extends it to `i64`: returns `(i64-op . state)`.
def xa_air_opt_lv_ext_i32(vop, k: int, ms, fx):
    e = xa_air_opt_loop_emit(
        ms,
        "lv_e32",
        "i32",
        "v.extract",
        [[sym("imm-type"), "i32"], vop, [sym("imm-i"), k]],
        fx
    )
    return xa_air_opt_loop_emit(tail(e), "lv_sx", "i64", "l.sext", [[sym("imm-type"), "i64"], head(e)], fx)

# Reduces all 4 lanes of a `(vec i32 4)` with `l.or` (or `l.add` when `rop = "l.add"`): returns `(i64-op . state)`.
def xa_air_opt_lv_red4_i32(vop, rop, ms, fx):
    e0 = xa_air_opt_lv_ext_i32(vop, 0, ms, fx)
    e1 = xa_air_opt_lv_ext_i32(vop, 1, tail(e0), fx)
    e2 = xa_air_opt_lv_ext_i32(vop, 2, tail(e1), fx)
    e3 = xa_air_opt_lv_ext_i32(vop, 3, tail(e2), fx)
    r0 = xa_air_opt_loop_emit(tail(e3), "lv_r0", "i64", rop, [head(e0), head(e1)], fx)
    r1 = xa_air_opt_loop_emit(tail(r0), "lv_r1", "i64", rop, [head(e2), head(e3)], fx)
    return xa_air_opt_loop_emit(tail(r1), "lv_r2", "i64", rop, [head(r0), head(r1)], fx)

# Select block `sel-nm` of a dual-width rewrite: `(l.cpu.has (sym avx2-fma))` picks the 256-bit arm `t-nm` or the
# 128-bit arm `f-nm`; marked `lv-avx2` for xa-air-opt-lv-avx2-strip-fn. Returns (blk . taken).
def xa_air_opt_lv_avx2_sel(sel_nm, t_nm, f_nm, taken, fx):
    e = xa_air_opt_loop_emit(
        xa_air_opt_loop_ms(taken),
        "lv_hx",
        "b1",
        "l.cpu.has",
        [[sym("imm-sym"), "avx2-fma"]],
        fx
    )
    return cons(
        xa_air_mk_blk(
            -1,
            sel_nm,
            None,
            xa_air_list_to_vec(reverse(tail(e)[0])),
            xa_air_mk_term(
                "br",
                [head(e), [sym("blk-ref"), t_nm, None], [sym("blk-ref"), f_nm, None]],
                None,
                None
            ),
            ["lv-avx2"]
        ),
        tail(e)[1]
    )

# Exit block `vz-nm` of a 256-bit arm: `v.zeroupper` (no YMM value is live past the loop), then the original loop
# header `href-nm` with the vector header's own parameters `hvars` (in scope: the header is the only predecessor), so
# any edge copies run after the upper halves are clean.
def xa_air_opt_lv_avx2_vz(vz_nm, href_nm, hvars):
    return xa_air_mk_blk(
        -1,
        vz_nm,
        None,
        [xa_air_mk_inst(None, "v.zeroupper", None, None, None, None)],
        xa_air_opt_loop_jump([sym("blk-ref"), href_nm, hvars]),
        None
    )

# Vector header block `b` (a `br c body exit`) with its exit edge redirected to the argument-free block `vz-nm`.
def xa_air_opt_lv_avx2_hexit(b, vz_nm):
    ta = xa_air_term_args(xa_air_blk_term(b))
    return xa_air_mk_blk(
        xa_air_blk_id(b),
        xa_air_blk_name(b),
        xa_air_blk_params(b),
        xa_air_blk_insts(b),
        xa_air_mk_term("br", [nth(0, ta), nth(1, ta), [sym("blk-ref"), vz_nm, None]], None, None),
        xa_air_blk_attrs(b)
    )

# Function `fn` (just given a dual-width rewrite) with the `sync` effect bit (128) of its `v.zeroupper` exit added to
# its declared effects, which must cover every effect its instructions use.
def xa_air_opt_lv_avx2_eff(fn):
    e = xa_air_fn_effects(fn)
    return xa_air_mk_fn(
        xa_air_fn_name(fn),
        xa_air_fn_params(fn),
        xa_air_fn_rets(fn),
        ((e if numberp(e) else 0) | 128),
        xa_air_fn_caps(fn),
        xa_air_fn_blocks(fn),
        xa_air_fn_valtbl(fn),
        xa_air_fn_valord(fn),
        xa_air_fn_blkidx(fn),
        xa_air_fn_attrs(fn)
    )

# True when AIR-L function `fn` holds a dual-width `lv-avx2` select.
def xa_air_opt_lv_avx2_p(fn):
    blocks = xa_air_fn_blocks(fn)
    return (xa_air_opt_loop_attr_any_p(blocks, 0, al_len(blocks), "lv-avx2") if vecp(blocks) else None)

# The blocks `b..nb-1` with every `lv-avx2` select `br c A F` replaced by an unmarked `jump F` (its 128-bit arm)
# keeping its instructions, as a list.
def xa_air_opt_lv_avx2_unsel(blocks, b: int, nb: int, acc):
    if (b >= nb):
        return reverse(acc)
    else:
        blk = al_vec_ref(blocks, b)
        term = xa_air_blk_term(blk)
        targs = (None if (term is None) else xa_air_term_args(term))
        return xa_air_opt_lv_avx2_unsel(blocks, al_wrap((b + 1)), nb, cons(
            (
                xa_air_mk_blk(
                    xa_air_blk_id(blk),
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    xa_air_blk_insts(blk),
                    xa_air_opt_loop_jump(nth(2, targs)),
                    None
                )
                if (al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "lv-avx2")) and
                    (not (term is None)) and
                    al_equal(xa_air_opt_licm_opstr(xa_air_term_op(term)), "br") and
                    al_num_eq(xa_list_len(targs), 3))
                else blk
            ),
            acc
        ))

# Function `fn` with every dual-width select statically sent to its 128-bit arm: the 256-bit loops become unreachable
# and are removed, and so is the dead CPU test. Run by every backend without 256-bit vectors (AArch64, wasm32) before
# lowering, and by x86-64 when a 256-bit value would not stay in a register. A 256-bit arm still reachable afterwards
# is a compiler error (fail closed).
def xa_air_opt_lv_avx2_strip_fn(fn):
    if (not al_truthy(xa_air_opt_lv_avx2_p(fn))):
        return fn
    else:
        blocks = xa_air_fn_blocks(fn)
        nb = al_len(blocks)
        rw = xa_air_opt_lv_avx2_names(blocks, 0, nb, {})
        f1 = xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn, xa_air_list_to_vec(xa_air_opt_lv_avx2_unsel(blocks, 0, nb, None))))
        b1 = xa_air_fn_blocks(f1)
        n1 = al_len(b1)
        if al_truthy(xa_air_opt_loop_attr_any_p(b1, 0, n1, "lv-avx2")):
            raise RuntimeError(("loop-opt: AVX2 select not removable in " + str(xa_air_fn_name(fn))))
        else:
            return xa_air_opt_rebuild_fn(
                f1,
                xa_air_list_to_vec(xa_air_opt_loop_dce_blks(b1, 0, n1, rw, xa_air_pwf_uses(b1, 0, n1, {}), None))
            )

# Names of the `lv-avx2` blocks of `b..nb-1` as a set.
def xa_air_opt_lv_avx2_names(blocks, b: int, nb: int, m):
    if (b >= nb):
        return m
    elif al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "lv-avx2")):
        return xa_air_opt_lv_avx2_names(blocks, al_wrap((b + 1)), nb, map_put(m, xa_air_blk_name(al_vec_ref(blocks, b)), True))
    else:
        return xa_air_opt_lv_avx2_names(blocks, al_wrap((b + 1)), nb, m)

# Matches an accumulator increment block `iblk`: computes `acc + step` (8 for tagged `val`, 1 for `i64`) and jumps to
# `jname` with that single result. Returns `acc-val-p` (t or nil) or 'no.
def xa_air_opt_lv_beq_inc_p(iblk, jname, acc_nm, acc_val, fx):
    term = xa_air_blk_term(iblk)
    args = (None if (term is None) else xa_air_term_args(term))
    if (not (al_truthy(xa_air_opt_lv_pure_blk_p(iblk)) and
        (not (term is None)) and
        al_equal(xa_air_opt_licm_opstr(xa_air_term_op(term)), "jump") and
        al_num_eq(xa_list_len(args), 1) and
        al_equal(nth(1, head(args)), jname) and
        al_num_eq(xa_list_len(nth(2, head(args))), 1))):
        return None
    else:
        v = head(nth(2, head(args)))
        st = xa_air_opt_loop_plain_step(v, acc_nm, acc_val, fx)
        return al_equal(st, (8 if al_truthy(acc_val) else 1))

# Recognizes a 16-wide byte-equal-count loop: returns `#(src tgt tagged-cmp off loff acc-idx acc-val)` or nil.
def xa_air_opt_lv_match_beq(lp, iv, fx):
    blocks = fx[0]
    blkidx = fx[1]
    bids = lp[2]
    tbid = blkidx.get(nth(1, iv[6]))
    tblk = (al_vec_ref(blocks, tbid) if numberp(tbid) else None)
    tterm = (None if (tblk is None) else xa_air_blk_term(tblk))
    targs = (None if (tterm is None) else xa_air_term_args(tterm))
    if (al_num_eq(xa_list_len(bids), 2) and numberp(tbid) and al_num_eq(tbid, lp[3])):
        return xa_air_opt_lv_match_beq_sel(lp, iv, fx, tblk, tterm)
    elif (not (al_num_eq(xa_list_len(bids), 4) and
        (not (tblk is None)) and
        al_truthy(xa_air_opt_lv_pure_blk_p(tblk)) and
        al_equal(xa_air_opt_lv_mem_counts(xa_air_blk_insts(tblk), 0, al_len(xa_air_blk_insts(tblk)), 0, 0), cons(1, 0)) and
        (not (tterm is None)) and
        al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tterm)), "br") and
        al_num_eq(xa_list_len(targs), 3) and
        al_equal(xa_air_opt_loop_def_op(nth(0, targs), fx), "l.eq"))):
        return None
    else:
        eqa = xa_air_opt_loop_def_args(nth(0, targs), fx)
        b0 = xa_air_opt_lv_byte_op(nth(0, eqa), "u8-vec", 11, lp, iv, fx)
        b1 = (xa_air_opt_lv_byte_op(nth(0, eqa), "string", 14, lp, iv, fx) if (b0 is None) else None)
        b2 = (
            xa_air_opt_lv_byte_op(nth(1, eqa), "u8-vec", 11, lp, iv, fx)
            if ((b0 is None) and (b1 is None))
            else None
        )
        b3 = (
            xa_air_opt_lv_byte_op(nth(1, eqa), "string", 14, lp, iv, fx)
            if ((b0 is None) and (b1 is None) and (b2 is None))
            else None
        )
        bt = (b0 if (not (b0 is None)) else (b1 if (not (b1 is None)) else (b2 if (not (b2 is None)) else b3)))
        str_p = (al_bool((not (b1 is None))) or al_bool((not (b3 is None))))
        tgt = (nth(1, eqa) if ((not (b0 is None)) or (not (b1 is None))) else nth(0, eqa))
        inm = nth(1, nth(1, targs))
        jnm = nth(1, nth(2, targs))
        jargs = nth(2, nth(2, targs))
        ibid = blkidx.get(inm)
        jbid = blkidx.get(jnm)
        jblk = (al_vec_ref(blocks, jbid) if numberp(jbid) else None)
        jps = (None if (jblk is None) else xa_air_blk_params(jblk))
        hps = xa_air_blk_params(al_vec_ref(blocks, lp[0]))
        if (not ((not (bt is None)) and
            al_truthy(xa_air_opt_loop_inv_i64_p(tgt, lp, fx)) and
            numberp(ibid) and
            numberp(jbid) and
            al_num_eq(jbid, lp[3]) and
            al_num_eq(xa_list_len(jps), 1) and
            al_num_eq(al_len(xa_air_blk_insts(jblk)), 0) and
            al_num_eq(xa_list_len(jargs), 1) and
            al_truthy(xa_air_opt_licm_var_p(head(jargs))))):
            return None
        else:
            anm = nth(1, head(jargs))
            aidx = xa_air_opt_loop_param_idx(hps, anm, 0)
            aty = (nth(1, nth(aidx, hps)) if (aidx >= 0) else None)
            aval = al_equal(aty, "val")
            if ((aidx >= 0) and
                (not al_num_eq(aidx, iv[0])) and
                (al_equal(aty, "i64") or
                    (al_truthy(aval) and al_truthy(xa_air_opt_loop_fix_param_p(anm, lp, fx)))) and
                al_equal(nth(aidx, lp[6]), [sym("var"), nth(0, head(jps))]) and
                al_truthy(xa_air_opt_lv_other_inv_p(hps, 0, iv[0], [aidx], lp, fx)) and
                al_truthy(xa_air_opt_lv_beq_inc_p(al_vec_ref(blocks, ibid), jnm, anm, aval, fx))):
                return [
                    head(bt),
                    tgt,
                    tail(bt),
                    (14 if al_truthy(str_p) else 11),
                    (6 if al_truthy(str_p) else 3),
                    aidx,
                    aval
                ]
            else:
                return None

# Emits the 16-wide `v16i8` byte-equal-count loop in front of `lp`: returns `(new-fn . vhdr-name)` or nil.
def xa_air_opt_lv_emit_beq(fn, fx, lp, iv, spec):
    dk = xa_air_opt_loop_disp(lp, fx, {})
    am = dk[2]
    pr = xa_air_opt_lv_pre_range(lp, iv, fx, dk, 16)
    msrc = (None if (pr is None) else xa_air_opt_loop_mat(spec[0], lp, fx, am, pr[4], 0))
    mtgt = (None if (msrc is None) else xa_air_opt_loop_mat(spec[1], lp, fx, am, tail(msrc), 0))
    if (mtgt is None):
        return None
    else:
        tlow = (
            xa_air_opt_loop_emit(tail(mtgt), "lv_tl", "i64", "l.and", [head(mtgt), [sym("imm-i"), 7]], fx)
            if al_truthy(spec[2])
            else cons(None, tail(mtgt))
        )
        ctag = (
            xa_air_opt_loop_emit(tail(tlow), "lv_tf", "b1", "l.eq", [head(tlow), [sym("imm-i"), 0]], fx)
            if al_truthy(spec[2])
            else cons(None, tail(tlow))
        )
        tgu = (
            xa_air_opt_loop_emit(tail(ctag), "lv_tu", "i64", "l.sar", [head(mtgt), [sym("imm-i"), 3]], fx)
            if al_truthy(spec[2])
            else mtgt
        )
        ct = xa_air_opt_loop_emit(tail(tgu), "lv_tb", "b1", "l.ult", [head(tgu), [sym("imm-i"), 256]], fx)
        cl = xa_air_opt_lv_chk_len(head(msrc), spec[4], pr[3], tail(ct), fx)
        vt = xa_air_opt_loop_emit(
            tail(cl),
            "lv_vt",
            [sym("vec"), "i8", 16],
            "v.broadcast",
            [[sym("imm-type"), [sym("vec"), "i8", 16]], head(tgu)],
            fx
        )
        cs0 = cons(head(ct), cons(head(cl), pr[0]))
        cs = (cons(head(ctag), cs0) if al_truthy(spec[2]) else cs0)
        all = xa_air_opt_loop_all(cs, tail(vt), fx)
        vb_nm = xa_air_opt_loop_fresh_blk(lp[5], "_vb", 0, fx[1], tail(all)[1])
        vh = xa_air_opt_lv_mk_vhdr(lp, iv, fx, pr[1], None, vb_nm, None, map_put(tail(all)[1], vb_nm, True))
        vbody = xa_air_opt_lv_beq_body(vb_nm, nth(1, vh), nth(2, vh), nth(4, vh), head(msrc), head(vt), iv, spec, fx, nth(5, vh))
        dps = xa_air_opt_loop_param_vars(dk[1], None)
        dterm = xa_air_mk_term(
            "br",
            [head(all), [sym("blk-ref"), nth(1, vh), dps], [sym("blk-ref"), lp[5], dps]],
            None,
            None
        )
        dblk = xa_air_opt_loop_disp_blk(dk, tail(all), dterm)
        return cons(xa_air_opt_loop_assemble(fn, fx, lp, {}, [dblk, nth(0, vh), vbody], dk[0]), nth(1, vh))

# Builds the 16-wide `v16i8` loop body block for byte-equal-count.
def xa_air_opt_lv_beq_body(vb_nm, vh_nm, hvars, xv, msrc, vt, iv, spec, fx, taken):
    ms0 = xa_air_opt_loop_ms(taken)
    u = (
        xa_air_opt_loop_emit(ms0, "lv_vu", "i64", "l.sar", [xv, [sym("imm-i"), 3]], fx)
        if al_truthy(iv[2])
        else cons(xv, ms0)
    )
    off = xa_air_opt_loop_emit(tail(u), "lv_vo", "i64", "l.add", [head(u), [sym("imm-i"), spec[3]]], fx)
    ld = xa_air_opt_loop_emit(
        tail(off),
        "lv_vl",
        [sym("vec"), "i8", 16],
        "v.load",
        [[sym("imm-type"), [sym("vec"), "i8", 16]], msrc, head(off)],
        fx
    )
    eq = xa_air_opt_loop_emit(tail(ld), "lv_ve", [sym("vec"), "i8", 16], "v.cmpeq", [head(ld), vt], fx)
    mk = xa_air_opt_loop_emit(
        tail(eq),
        "lv_vm",
        "i64",
        "v.movemask",
        [[sym("imm-type"), [sym("vec"), "i8", 16]], head(eq)],
        fx
    )
    pc = xa_air_opt_loop_emit(tail(mk), "lv_vp", "i64", "l.popcnt", [head(mk)], fx)
    aidx = spec[5]
    av = nth(aidx, hvars)
    an = (
        (
            lambda p8:
                (
                    lambda ab:
                        (
                            lambda as_:
                                xa_air_opt_loop_emit(tail(as_), "lv_af", "val", "l.fix.word", [head(as_)], fx)
                        )(xa_air_opt_loop_emit(tail(ab), "lv_as", "i64", "l.add", [head(ab), head(p8)], fx))
                )(xa_air_opt_loop_emit(tail(p8), "lv_ab", "i64", "l.val.bits", [av], fx))
        )(xa_air_opt_loop_emit(tail(pc), "lv_p8", "i64", "l.shl", [head(pc), [sym("imm-i"), 3]], fx))
        if al_truthy(spec[6])
        else xa_air_opt_loop_emit(tail(pc), "lv_as", "i64", "l.add", [av, head(pc)], fx)
    )
    in_ = xa_air_opt_lv_step_iv(xv, iv, 16, tail(an), fx)
    args1 = xa_air_opt_lv_set_nth(hvars, iv[0], head(in_), 0, None)
    args2 = xa_air_opt_lv_set_nth(args1, aidx, head(an), 0, None)
    return xa_air_mk_blk(
        -1,
        vb_nm,
        None,
        xa_air_list_to_vec(reverse(tail(in_)[0])),
        xa_air_opt_loop_jump([sym("blk-ref"), vh_nm, args2]),
        None
    )

# Maps scalar `i64` reduction op to its SIMD vector op, or nil.
def xa_air_opt_lv_red_vop(op):
    if al_equal(op, "l.add"):
        return "v.add"
    elif al_equal(op, "l.xor"):
        return "v.xor"
    elif al_equal(op, "l.and"):
        return "v.and"
    elif al_equal(op, "l.or"):
        return "v.or"
    else:
        return None

# Matches `acc OP elem` (or `elem OP acc`) for a direct reduction where `elem` is either `ld` (`i64`) or `(l.shl ld
# 3)` (tagged `val`): returns `(rop src acc-idx acc-val)` or nil.
def xa_air_opt_lv_match_red_direct(lp, iv, fx):
    blocks = fx[0]
    bids = lp[2]
    tbid = fx[1].get(nth(1, iv[6]))
    tblk = (al_vec_ref(blocks, tbid) if numberp(tbid) else None)
    hps = xa_air_blk_params(al_vec_ref(blocks, lp[0]))
    if (not (al_num_eq(xa_list_len(bids), 2) and
        numberp(tbid) and
        al_num_eq(tbid, lp[3]) and
        al_truthy(xa_air_opt_lv_pure_blk_p(tblk)) and
        al_equal(xa_air_opt_lv_mem_counts(xa_air_blk_insts(tblk), 0, al_len(xa_air_blk_insts(tblk)), 0, 0), cons(1, 0)))):
        return None
    else:
        return xa_air_opt_lv_find_red_param(hps, 0, lp, iv, fx, None)

# Finds the unique non-IV varying header parameter that reduces an `i64-vec` load via `add`/`xor`/`and`/`or`.
def xa_air_opt_lv_find_red_param(hps, k: int, lp, iv, fx, chk61_src):
    if (hps is None):
        return None
    else:
        p = head(hps)
        pn = nth(0, p)
        pty = nth(1, p)
        la = nth(k, lp[6])
        if (al_num_eq(k, iv[0]) or al_equal(la, [sym("var"), pn])):
            return xa_air_opt_lv_find_red_param(tail(hps), al_wrap((k + 1)), lp, iv, fx, chk61_src)
        else:
            aval = al_equal(pty, "val")
            w = (head(xa_air_opt_loop_def_args(la, fx)) if (al_truthy(aval) and al_equal(xa_air_opt_loop_def_op(la, fx), "l.fix.word")) else (la if al_equal(pty, "i64") else None))
            rop = (None if (w is None) else xa_air_opt_loop_def_op(w, fx))
            wa = (None if (rop is None) else xa_air_opt_loop_def_args(w, fx))
            hps0 = xa_air_blk_params(al_vec_ref(fx[0], lp[0]))
            if (not ((not (xa_air_opt_lv_red_vop(rop) is None)) and
                al_num_eq(xa_list_len(wa), 2) and
                ((not al_truthy(aval)) or al_truthy(xa_air_opt_loop_fix_param_p(pn, lp, fx))) and
                al_truthy(xa_air_opt_lv_other_inv_p(hps0, 0, iv[0], [k], lp, fx)))):
                return None
            else:
                a0 = nth(0, wa)
                a1 = nth(1, wa)
                o0 = xa_air_opt_loop_x_p(a0, pn, aval, fx)
                o1 = xa_air_opt_loop_x_p(a1, pn, aval, fx)
                eop = (a1 if al_truthy(o0) else (a0 if al_truthy(o1) else None))
                if (eop is None):
                    return None
                elif (not (chk61_src is None)):
                    if (al_truthy(aval) and al_equal(eop, nth(1, chk61_src))):
                        return [nth(0, chk61_src), rop, k, aval, True]
                    else:
                        return None
                else:
                    el = (
                        (
                            nth(0, xa_air_opt_loop_def_args(eop, fx))
                            if (al_equal(xa_air_opt_loop_def_op(eop, fx), "l.shl") and
                                al_equal(nth(1, xa_air_opt_loop_def_args(eop, fx)), [sym("imm-i"), 3]))
                            else None
                        )
                        if al_truthy(aval)
                        else eop
                    )
                    src = (None if (el is None) else xa_air_opt_lv_loadx_op(el, "i64", 8, 11, "i64-vec", lp, iv, fx))
                    if (src is None):
                        return None
                    else:
                        return [src, rop, k, aval, None]

# True when `cond-op` is `(l.eq (l.and rvar 7) 0)` (fixnum low-tag check).
def xa_air_opt_lv_fix_tag_cond_p(cond_op, rvar, fx):
    if (not al_equal(xa_air_opt_loop_def_op(cond_op, fx), "l.eq")):
        return None
    else:
        ea = xa_air_opt_loop_def_args(cond_op, fx)
        m = (nth(0, ea) if al_equal(nth(1, ea), [sym("imm-i"), 0]) else (nth(1, ea) if al_equal(nth(0, ea), [sym("imm-i"), 0]) else None))
        ma = (
            xa_air_opt_loop_def_args(m, fx)
            if ((not (m is None)) and al_equal(xa_air_opt_loop_def_op(m, fx), "l.and"))
            else None
        )
        return (
            al_bool((not (ma is None))) and
            (
                (al_equal(nth(0, ma), rvar) and al_equal(nth(1, ma), [sym("imm-i"), 7])) or
                (al_equal(nth(1, ma), rvar) and al_equal(nth(0, ma), [sym("imm-i"), 7]))
            )
        )

# Parses the 61-bit fixnum range branch `targs` of an `i64-vec-ref` load block: either the `l.mul.ovf ld 8` form
# (`(br ov cold ok)`) or the `l.eq (l.sar (l.shl ld 3) 3) ld` form (`(br ok ok cold)`). Returns `(src sh-op okb slb)`
# or nil.
def xa_air_opt_lv_chk61_branch(targs, lp, iv, fx):
    blkidx = fx[1]
    c = nth(0, targs)
    cop = xa_air_opt_loop_def_op(c, fx)
    if al_equal(cop, "l.mul.ovf"):
        cins = xa_air_opt_loop_def(nth(1, c), fx)
        ca = (None if (cins is None) else xa_air_inst_args(cins))
        ds = (None if (cins is None) else xa_air_inst_dsts(cins))
        ld_op = (
            nth(0, ca)
            if (al_num_eq(xa_list_len(ca), 2) and
                al_num_eq(xa_list_len(ds), 2) and
                al_equal(nth(0, nth(1, ds)), nth(1, c)) and
                al_equal(xa_air_opt_loop_imm(nth(1, ca)), 8))
            else None
        )
        src = (
            None
            if (ld_op is None)
            else xa_air_opt_lv_loadx_op(ld_op, "i64", 8, 11, "i64-vec", lp, iv, fx)
        )
        if (src is None):
            return None
        else:
            return [
                src,
                [sym("var"), nth(0, nth(0, ds))],
                blkidx.get(nth(1, nth(2, targs))),
                blkidx.get(nth(1, nth(1, targs)))
            ]
    elif al_equal(cop, "l.eq"):
        eqa = xa_air_opt_loop_def_args(c, fx)
        sar_op = nth(0, eqa)
        ld_op = nth(1, eqa)
        sh_op = (
            nth(0, xa_air_opt_loop_def_args(sar_op, fx))
            if (al_equal(xa_air_opt_loop_def_op(sar_op, fx), "l.sar") and
                al_equal(nth(1, xa_air_opt_loop_def_args(sar_op, fx)), [sym("imm-i"), 3]))
            else None
        )
        src = (
            xa_air_opt_lv_loadx_op(ld_op, "i64", 8, 11, "i64-vec", lp, iv, fx)
            if ((not (sh_op is None)) and
                al_equal(xa_air_opt_loop_def_op(sh_op, fx), "l.shl") and
                al_equal(nth(1, xa_air_opt_loop_def_args(sh_op, fx)), [sym("imm-i"), 3]) and
                al_equal(nth(0, xa_air_opt_loop_def_args(sh_op, fx)), ld_op))
            else None
        )
        if (src is None):
            return None
        else:
            return [src, sh_op, blkidx.get(nth(1, nth(1, targs))), blkidx.get(nth(1, nth(2, targs)))]
    else:
        return None

# Recognizes a user-level `i64-vec-ref` reduction with the 61-bit fixnum check (either the 6-block returning-call
# form `lb_3`/`lb_0`/`lb_1`/`lb_4`/`lb_5` or the 3-block direct-trap form): returns `#(src rop acc-idx t t)` or nil.
def xa_air_opt_lv_match_red_chk61(lp, iv, fx):
    blocks = fx[0]
    blkidx = fx[1]
    nb = xa_list_len(lp[2])
    tbid = blkidx.get(nth(1, iv[6]))
    tblk = (al_vec_ref(blocks, tbid) if numberp(tbid) else None)
    tterm = (None if (tblk is None) else xa_air_blk_term(tblk))
    targs = (None if (tterm is None) else xa_air_term_args(tterm))
    br61 = (
        xa_air_opt_lv_chk61_branch(targs, lp, iv, fx)
        if ((al_num_eq(nb, 6) or al_num_eq(nb, 3)) and
            (not (tblk is None)) and
            al_truthy(xa_air_opt_lv_noncold_pure_p(lp[2], blocks)) and
            al_equal(xa_air_opt_lv_mem_counts(xa_air_blk_insts(tblk), 0, al_len(xa_air_blk_insts(tblk)), 0, 0), cons(1, 0)) and
            (not (tterm is None)) and
            al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tterm)), "br"))
        else None
    )
    if (br61 is None):
        return None
    else:
        src = nth(0, br61)
        sh_op = nth(1, br61)
        okb = nth(2, br61)
        slb = nth(3, br61)
        lbid = lp[3]
        lblk = al_vec_ref(blocks, lbid)
        if (not ((not (src is None)) and
            numberp(okb) and
            numberp(slb) and
            al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_vec_ref(blocks, slb)), "cold")))):
            return None
        elif (al_num_eq(nb, 3) and al_num_eq(okb, lbid) and al_truthy(xa_air_opt_lv_trap_blk_p(slb, blocks))):
            return xa_air_opt_lv_find_red_param(xa_air_blk_params(al_vec_ref(blocks, lp[0])), 0, lp, iv, fx, [src, sh_op])
        elif (not al_num_eq(nb, 6)):
            return None
        else:
            okt = xa_air_blk_term(al_vec_ref(blocks, okb))
            ok_ref = (
                head(xa_air_term_args(okt))
                if ((not (okt is None)) and
                    al_equal(xa_air_opt_licm_opstr(xa_air_term_op(okt)), "jump") and
                    al_num_eq(xa_list_len(xa_air_term_args(okt)), 1))
                else None
            )
            ok_arg = (
                head(nth(2, ok_ref))
                if ((not (ok_ref is None)) and al_num_eq(xa_list_len(nth(2, ok_ref)), 1))
                else None
            )
            ok_box_p = (
                al_bool((not (ok_arg is None))) and
                (
                    al_equal(xa_air_opt_loop_def_op(ok_arg, fx), "l.fix.word") and
                    al_equal(xa_air_opt_loop_def_args(ok_arg, fx), [sh_op])
                )
            )
            jbid = (blkidx.get(nth(1, ok_ref)) if al_truthy(ok_box_p) else None)
            jblk = (al_vec_ref(blocks, jbid) if numberp(jbid) else None)
            jps = (None if (jblk is None) else xa_air_blk_params(jblk))
            jterm = (None if (jblk is None) else xa_air_blk_term(jblk))
            jargs = (None if (jterm is None) else xa_air_term_args(jterm))
            if (not ((not (jblk is None)) and
                al_num_eq(xa_list_len(jps), 1) and
                (not (jterm is None)) and
                al_equal(xa_air_opt_licm_opstr(xa_air_term_op(jterm)), "br") and
                al_equal(nth(1, nth(1, jargs)), xa_air_blk_name(lblk)) and
                al_truthy(xa_air_opt_lv_trap_blk_p(blkidx.get(nth(1, nth(2, jargs))), blocks)))):
                return None
            else:
                rvar = xa_air_opt_lv_find_val_bits(xa_air_blk_insts(jblk), 0, al_len(xa_air_blk_insts(jblk)), nth(0, head(jps)))
                if ((rvar is None) or (not al_truthy(xa_air_opt_lv_fix_tag_cond_p(nth(0, jargs), rvar, fx)))):
                    return None
                else:
                    return xa_air_opt_lv_find_red_param(xa_air_blk_params(al_vec_ref(blocks, lp[0])), 0, lp, iv, fx, [src, rvar])

# True when block id `bid` is a cold trap block (single `trap` terminator, no instructions).
def xa_air_opt_lv_trap_blk_p(bid, blocks):
    if (not numberp(bid)):
        return None
    else:
        blk = al_vec_ref(blocks, bid)
        term = xa_air_blk_term(blk)
        return (
            al_bool(al_num_eq(al_len(xa_air_blk_insts(blk)), 0)) and
            (
                al_bool((not (term is None))) and
                al_equal(xa_air_opt_licm_opstr(xa_air_term_op(term)), "trap")
            )
        )

# Finds `(l.val.bits vn)`.
def xa_air_opt_lv_find_val_bits(insts, i: int, n: int, vn):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(insts, i)
        if (al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.val.bits") and
            al_equal(head(xa_air_inst_args(ins)), [sym("var"), vn])):
            return [sym("var"), nth(0, head(xa_air_inst_dsts(ins)))]
        else:
            return xa_air_opt_lv_find_val_bits(insts, al_wrap((i + 1)), n, vn)

# Emits the 2-wide `v2i64` integer reduction loop in front of `lp`: returns `(new-fn . vhdr-name)` or nil.
def xa_air_opt_lv_emit_i64_red(fn, fx, lp, iv, spec):
    dk = xa_air_opt_loop_disp(lp, fx, {})
    am = dk[2]
    pr = xa_air_opt_lv_pre_range(lp, iv, fx, dk, 2)
    msrc = (None if (pr is None) else xa_air_opt_loop_mat(spec[0], lp, fx, am, pr[4], 0))
    if (msrc is None):
        return None
    else:
        cl = xa_air_opt_lv_chk_len(head(msrc), 3, pr[3], tail(msrc), fx)
        rop = spec[1]
        chk61 = spec[4]
        idv = (-1 if al_equal(rop, "l.and") else 0)
        vid = xa_air_opt_loop_emit(
            tail(cl),
            "lv_vi",
            [sym("vec"), "i64", 2],
            "v.broadcast",
            [[sym("imm-type"), [sym("vec"), "i64", 2]], [sym("imm-i"), idv]],
            fx
        )
        vb = (
            xa_air_opt_loop_emit(
                tail(vid),
                "lv_vb",
                [sym("vec"), "i64", 2],
                "v.broadcast",
                [[sym("imm-type"), [sym("vec"), "i64", 2]], [sym("imm-i"), 1152921504606846976]],
                fx
            )
            if al_truthy(chk61)
            else cons(None, tail(vid))
        )
        vz = (
            xa_air_opt_loop_emit(
                tail(vb),
                "lv_vz",
                [sym("vec"), "i64", 2],
                "v.broadcast",
                [[sym("imm-type"), [sym("vec"), "i64", 2]], [sym("imm-i"), 0]],
                fx
            )
            if al_truthy(chk61)
            else cons(None, tail(vb))
        )
        all = xa_air_opt_loop_all(cons(head(cl), pr[0]), tail(vz), fx)
        tk0 = tail(all)[1]
        vb_nm = xa_air_opt_loop_fresh_blk(lp[5], "_vb", 0, fx[1], tk0)
        ve_nm = xa_air_opt_loop_fresh_blk(lp[5], "_ve", 0, fx[1], map_put(tk0, vb_nm, True))
        va_nm = xa_air_opt_licm_fresh("lv_va", "_", 0, fx[2], map_put(map_put(tk0, vb_nm, True), ve_nm, True))
        vo_nm = (
            xa_air_opt_licm_fresh(
                "lv_vo",
                "_",
                0,
                fx[2],
                map_put(map_put(map_put(tk0, vb_nm, True), ve_nm, True), va_nm, True)
            )
            if al_truthy(chk61)
            else None
        )
        eps = (
            [[va_nm, [sym("vec"), "i64", 2]], [vo_nm, [sym("vec"), "i64", 2]]]
            if al_truthy(chk61)
            else [[va_nm, [sym("vec"), "i64", 2]]]
        )
        tk1 = (
            map_put(map_put(map_put(map_put(tk0, vb_nm, True), ve_nm, True), va_nm, True), vo_nm, True)
            if al_truthy(chk61)
            else map_put(map_put(map_put(tk0, vb_nm, True), ve_nm, True), va_nm, True)
        )
        vh = xa_air_opt_lv_mk_vhdr(lp, iv, fx, pr[1], eps, vb_nm, ve_nm, tk1)
        vbody = xa_air_opt_lv_i64_red_body(vb_nm, nth(1, vh), nth(2, vh), nth(3, vh), nth(4, vh), head(msrc), head(vb), iv, spec, fx, nth(5, vh))
        dps = xa_air_opt_loop_param_vars(dk[1], None)
        vexit = xa_air_opt_lv_i64_red_exit(ve_nm, lp, nth(2, vh), nth(3, vh), dps, iv, spec, fx, tail(vbody))
        init_e = ([head(vid), head(vz)] if al_truthy(chk61) else [head(vid)])
        dterm = xa_air_mk_term(
            "br",
            [head(all), [sym("blk-ref"), nth(1, vh), append(dps, init_e)], [sym("blk-ref"), lp[5], dps]],
            None,
            None
        )
        dblk = xa_air_opt_loop_disp_blk(dk, tail(all), dterm)
        return cons(
            xa_air_opt_loop_assemble(fn, fx, lp, {}, [dblk, nth(0, vh), head(vbody), vexit], dk[0]),
            nth(1, vh)
        )

# Builds the 2-wide `v2i64` loop body block for `i64-vec` reduction: returns `(blk . taken)`.
def xa_air_opt_lv_i64_red_body(vb_nm, vh_nm, hvars, evars, xv, msrc, vbias, iv, spec, fx, taken):
    ms0 = xa_air_opt_loop_ms(taken)
    boff = (
        xa_air_opt_loop_emit(ms0, "lv_of", "i64", "l.add", [xv, [sym("imm-i"), 11]], fx)
        if al_truthy(iv[2])
        else (
            lambda sh:
                xa_air_opt_loop_emit(tail(sh), "lv_of", "i64", "l.add", [head(sh), [sym("imm-i"), 11]], fx)
        )(xa_air_opt_loop_emit(ms0, "lv_sh", "i64", "l.shl", [xv, [sym("imm-i"), 3]], fx))
    )
    ld = xa_air_opt_loop_emit(
        tail(boff),
        "lv_ld",
        [sym("vec"), "i64", 2],
        "v.load",
        [[sym("imm-type"), [sym("vec"), "i64", 2]], msrc, head(boff)],
        fx
    )
    vop = xa_air_opt_lv_red_vop(spec[1])
    va2 = xa_air_opt_loop_emit(tail(ld), "lv_va", [sym("vec"), "i64", 2], vop, [nth(0, evars), head(ld)], fx)
    vo2 = (
        (
            lambda bt:
                xa_air_opt_loop_emit(
                    tail(bt),
                    "lv_vo",
                    [sym("vec"), "i64", 2],
                    "v.or",
                    [nth(1, evars), head(bt)],
                    fx
                )
        )(xa_air_opt_loop_emit(tail(va2), "lv_bt", [sym("vec"), "i64", 2], "v.add", [head(ld), vbias], fx))
        if al_truthy(spec[4])
        else cons(None, tail(va2))
    )
    in_ = xa_air_opt_lv_step_iv(xv, iv, 2, tail(vo2), fx)
    args1 = xa_air_opt_lv_set_nth(hvars, iv[0], head(in_), 0, None)
    eargs = ([head(va2), head(vo2)] if al_truthy(spec[4]) else [head(va2)])
    blk = xa_air_mk_blk(
        -1,
        vb_nm,
        None,
        xa_air_list_to_vec(reverse(tail(in_)[0])),
        xa_air_opt_loop_jump([sym("blk-ref"), vh_nm, append(args1, eargs)]),
        None
    )
    return cons(blk, tail(in_)[1])

# Builds the `v2i64` horizontal reduction + optional 61-bit trap-check exit block jumping to scalar `H`.
def xa_air_opt_lv_i64_red_exit(ve_nm, lp, hvars, evars, dps, iv, spec, fx, taken):
    hps = xa_air_blk_params(al_vec_ref(fx[0], lp[0]))
    r = xa_air_opt_loop_name_vals(hps, fx, {}, taken)
    eps0 = xa_air_opt_loop_ren_params(hps, head(r), None)
    hvs = xa_air_opt_loop_param_vars(eps0, None)
    va_n = xa_air_opt_licm_fresh("lv_ea", "_", 0, fx[2], tail(r))
    tk1 = map_put(tail(r), va_n, True)
    vo_n = (xa_air_opt_licm_fresh("lv_eo", "_", 0, fx[2], tk1) if al_truthy(spec[4]) else None)
    tk2 = (map_put(tk1, vo_n, True) if al_truthy(spec[4]) else tk1)
    epx = (
        [[va_n, [sym("vec"), "i64", 2]], [vo_n, [sym("vec"), "i64", 2]]]
        if al_truthy(spec[4])
        else [[va_n, [sym("vec"), "i64", 2]]]
    )
    ms0 = xa_air_opt_loop_ms(tk2)
    rop = spec[1]
    e0 = xa_air_opt_loop_emit(
        ms0,
        "lv_e0",
        "i64",
        "v.extract",
        [[sym("imm-type"), "i64"], [sym("var"), va_n], [sym("imm-i"), 0]],
        fx
    )
    e1 = xa_air_opt_loop_emit(
        tail(e0),
        "lv_e1",
        "i64",
        "v.extract",
        [[sym("imm-type"), "i64"], [sym("var"), va_n], [sym("imm-i"), 1]],
        fx
    )
    rd = xa_air_opt_loop_emit(tail(e1), "lv_rd", "i64", rop, [head(e0), head(e1)], fx)
    aidx = spec[2]
    av = nth(aidx, hvs)
    comb = (
        (
            lambda r8:
                (
                    lambda ab:
                        (
                            lambda ac:
                                xa_air_opt_loop_emit(tail(ac), "lv_af", "val", "l.fix.word", [head(ac)], fx)
                        )(xa_air_opt_loop_emit(tail(ab), "lv_ac", "i64", rop, [head(ab), head(r8)], fx))
                )(xa_air_opt_loop_emit(tail(r8), "lv_ab", "i64", "l.val.bits", [av], fx))
        )(xa_air_opt_loop_emit(tail(rd), "lv_r8", "i64", "l.shl", [head(rd), [sym("imm-i"), 3]], fx))
        if al_truthy(spec[3])
        else xa_air_opt_loop_emit(tail(rd), "lv_ac", "i64", rop, [av, head(rd)], fx)
    )
    rem_args = xa_air_opt_lv_set_nth(hvs, aidx, head(comb), 0, None)
    if (not al_truthy(spec[4])):
        return xa_air_mk_blk(
            -1,
            ve_nm,
            append(eps0, epx),
            xa_air_list_to_vec(reverse(tail(comb)[0])),
            xa_air_opt_loop_jump([sym("blk-ref"), lp[5], rem_args]),
            None
        )
    else:
        o0 = xa_air_opt_loop_emit(
            tail(comb),
            "lv_o0",
            "i64",
            "v.extract",
            [[sym("imm-type"), "i64"], [sym("var"), vo_n], [sym("imm-i"), 0]],
            fx
        )
        o1 = xa_air_opt_loop_emit(
            tail(o0),
            "lv_o1",
            "i64",
            "v.extract",
            [[sym("imm-type"), "i64"], [sym("var"), vo_n], [sym("imm-i"), 1]],
            fx
        )
        oo = xa_air_opt_loop_emit(tail(o1), "lv_oo", "i64", "l.or", [head(o0), head(o1)], fx)
        om = xa_air_opt_loop_emit(
            tail(oo),
            "lv_om",
            "i64",
            "l.and",
            [head(oo), [sym("imm-i"), -2305843009213693952]],
            fx
        )
        ok = xa_air_opt_loop_emit(tail(om), "lv_ok", "b1", "l.eq", [head(om), [sym("imm-i"), 0]], fx)
        return xa_air_mk_blk(
            -1,
            ve_nm,
            append(eps0, epx),
            xa_air_list_to_vec(reverse(tail(ok)[0])),
            xa_air_mk_term(
                "br",
                [head(ok), [sym("blk-ref"), lp[5], rem_args], [sym("blk-ref"), lp[5], dps]],
                None,
                None
            ),
            None
        )

# Maps scalar elementwise op to SIMD op for element type `ety`, or nil. `f64` lanes also map `l.fdiv` / `l.fsqrt` to
# `v.div` / `v.sqrt` (`divpd`/`sqrtpd`, `fdiv`/`fsqrt` .2d, `f64x2.div`/`.sqrt`), each lane exactly the scalar op.
def xa_air_opt_lv_map_vop(op, ety):
    if (al_equal(ety, "f64") and al_equal(op, "l.fdiv")):
        return "v.div"
    elif (al_equal(ety, "f64") and al_equal(op, "l.fsqrt")):
        return "v.sqrt"
    elif (al_equal(ety, "f64") or al_equal(ety, "f32")):
        if al_equal(op, "l.fadd"):
            return "v.add"
        elif al_equal(op, "l.fsub"):
            return "v.sub"
        elif al_equal(op, "l.fmul"):
            return "v.mul"
        elif al_equal(op, "l.fmin"):
            return "v.min"
        elif al_equal(op, "l.fmax"):
            return "v.max"
        elif al_equal(op, "l.fma"):
            return "v.fma"
        else:
            return None
    elif al_equal(ety, "i64"):
        if al_equal(op, "l.add"):
            return "v.add"
        elif al_equal(op, "l.sub"):
            return "v.sub"
        elif al_equal(op, "l.xor"):
            return "v.xor"
        elif al_equal(op, "l.and"):
            return "v.and"
        elif al_equal(op, "l.or"):
            return "v.or"
        else:
            return None
    elif al_equal(ety, "i32"):
        if al_equal(op, "l.add"):
            return "v.add"
        elif al_equal(op, "l.sub"):
            return "v.sub"
        elif al_equal(op, "l.mul"):
            return "v.mul"
        elif al_equal(op, "l.xor"):
            return "v.xor"
        elif al_equal(op, "l.and"):
            return "v.and"
        elif al_equal(op, "l.or"):
            return "v.or"
        else:
            return None
    elif al_equal(ety, "i8"):
        if al_equal(op, "l.xor"):
            return "v.xor"
        elif al_equal(op, "l.and"):
            return "v.and"
        elif al_equal(op, "l.or"):
            return "v.or"
        else:
            return None
    else:
        return None

# Matches one leaf of an elementwise map expression: `('vec base-op)` for a contiguous load or `('sc inv-op tag-p)`
# for a loop-invariant scalar, else nil.
def xa_air_opt_lv_map_leaf(a, ety, kind, sc: int, tag_p, lp, iv, fx):
    if al_equal(ety, "i8"):
        bo = xa_air_opt_lv_byte_op(a, kind, 11, lp, iv, fx)
        if ((not (bo is None)) and al_equal(tail(bo), tag_p)):
            return [sym("vec"), head(bo)]
        elif al_truthy(xa_air_opt_loop_inv_i64_p(a, lp, fx)):
            return [sym("sc"), a, tag_p]
        else:
            return None
    elif al_equal(ety, "f32"):
        b = xa_air_opt_lv_f32_load(a, lp, iv, fx)
        if (not (b is None)):
            return [sym("vec"), b]
        elif (((not al_truthy(xa_air_opt_licm_var_p(a))) or
                al_equal(xa_air_opt_licm_type_of(nth(1, a), fx[2]), "f64")) and
            al_truthy(xa_air_opt_loop_inv_p(a, lp, fx))):
            return [sym("sc"), a, None]
        else:
            return None
    elif al_equal(ety, "i32"):
        b = xa_air_opt_lv_i32_load(a, tag_p, lp, iv, fx)
        if (not (b is None)):
            return [sym("vec"), b]
        elif al_truthy(xa_air_opt_loop_inv_i64_p(a, lp, fx)):
            return [sym("sc"), a, tag_p]
        else:
            return None
    else:
        b = xa_air_opt_lv_loadx_op(a, ety, sc, 11, kind, lp, iv, fx)
        if (not (b is None)):
            return [sym("vec"), b]
        elif (((not al_truthy(xa_air_opt_licm_var_p(a))) or
                al_equal(xa_air_opt_licm_type_of(nth(1, a), fx[2]), ety)) and
            al_truthy(xa_air_opt_loop_inv_p(a, lp, fx))):
            return [sym("sc"), a, None]
        else:
            return None

# Sole argument of an exact typed conversion `a`, or nil; this checks the SSA destination type as well as the opcode.
def xa_air_opt_lv_cvt_arg(a, op, ty, fx):
    args = (
        xa_air_opt_loop_def_args(a, fx)
        if (al_truthy(xa_air_opt_licm_var_p(a)) and
            al_equal(xa_air_opt_licm_type_of(nth(1, a), fx[2]), ty) and
            al_equal(xa_air_opt_loop_def_op(a, fx), op))
        else None
    )
    if (pairp(args) and al_num_eq(xa_list_len(args), 1)):
        return head(args)
    else:
        return None

# Peel only the H2L store chain `f32(f64(f32 FMA/FMSUB))`, returning the fused value or nil. The widening is exact
# and the narrowing returns that f32 lane, with NaNs already quiet by the FMA. No instruction is changed or deleted.
def xa_air_opt_lv_f32_fused_root(a, lp, fx):
    w0 = xa_air_opt_lv_cvt_arg(a, "l.cvt.f32.f64", "f32", fx)
    w = (xa_air_opt_lv_follow_1pred(w0, lp, fx) if al_truthy(w0) else None)
    f0 = (xa_air_opt_lv_cvt_arg(w, "l.cvt.f64.f32", "f64", fx) if al_truthy(w) else None)
    f = (xa_air_opt_lv_follow_1pred(f0, lp, fx) if al_truthy(f0) else None)
    if (al_truthy(f) and
        al_truthy(xa_air_opt_licm_var_p(f)) and
        al_equal(xa_air_opt_licm_type_of(nth(1, f), fx[2]), "f32") and
        (al_equal(xa_air_opt_loop_def_op(f, fx), "l.fma") or
            al_equal(xa_air_opt_loop_def_op(f, fx), "l.fmsub"))):
        return f
    else:
        return None

# Matches a masked wrapping byte add `((a + b) & 255)` (or tagged `& 2040`) for `u8-vec` maps: returns `('bin "v.add" l0 l1)` or nil.
# local
def xa_air_opt_lv_match_u8_add(op, args, tag_p, lp, iv, fx):
    mask = (2040 if al_truthy(tag_p) else 255)
    m1 = (
        al_equal(op, "l.and") and
        (al_bool(al_num_eq(xa_list_len(args), 2)) and al_equal(xa_air_opt_loop_imm(nth(1, args)), mask))
    )
    m0 = (
        al_bool((not al_truthy(m1))) and
        (
            al_equal(op, "l.and") and
            (al_bool(al_num_eq(xa_list_len(args), 2)) and al_equal(xa_air_opt_loop_imm(nth(0, args)), mask))
        )
    )
    in_ = (nth(0, args) if al_truthy(m1) else (nth(1, args) if al_truthy(m0) else None))
    ia = (
        xa_air_opt_loop_def_args(in_, fx)
        if ((not (in_ is None)) and al_equal(xa_air_opt_loop_def_op(in_, fx), "l.add"))
        else None
    )
    if (not al_num_eq(xa_list_len(ia), 2)):
        return None
    else:
        l0 = xa_air_opt_lv_map_leaf(nth(0, ia), "i8", "u8-vec", 1, tag_p, lp, iv, fx)
        l1 = xa_air_opt_lv_map_leaf(nth(1, ia), "i8", "u8-vec", 1, tag_p, lp, iv, fx)
        if ((not (l0 is None)) and
            (not (l1 is None)) and
            (al_eq(head(l0), sym("vec")) or al_eq(head(l1), sym("vec")))):
            return [sym("bin"), "v.add", l0, l1]
        else:
            return None

# Matches an elementwise map expression tree: a binary op, unfused axpy, or an already fused ternary op. A fused op
# comes from an explicit builtin or fast H2L contraction, never from an unfused vector expression.
def xa_air_opt_lv_map_expr(val, ety, kind, sc: int, lp, iv, fx):
    v1 = xa_air_opt_lv_follow_1pred(val, lp, fx)
    cv_p = (al_equal(ety, "f32") and al_equal(xa_air_opt_loop_def_op(v1, fx), "l.cvt.f32.f64"))
    v2 = (
        xa_air_opt_lv_follow_1pred(head(xa_air_opt_loop_def_args(v1, fx)), lp, fx)
        if al_truthy(cv_p)
        else v1
    )
    tr_p = (
        (al_equal(ety, "i8") or al_equal(ety, "i32")) and
        al_equal(xa_air_opt_loop_def_op(v2, fx), "l.trunc")
    )
    ta = (nth(1, xa_air_opt_loop_def_args(v2, fx)) if al_truthy(tr_p) else v2)
    tag_p = (
        (
            al_equal(xa_air_opt_loop_def_op(ta, fx), "l.sar") and
            al_equal(nth(1, xa_air_opt_loop_def_args(ta, fx)), [sym("imm-i"), 3])
        )
        if al_truthy(tr_p)
        else None
    )
    fw = (xa_air_opt_lv_f32_fused_root(v1, lp, fx) if al_truthy(cv_p) else None)
    v0 = (fw if al_truthy(fw) else (nth(0, xa_air_opt_loop_def_args(ta, fx)) if al_truthy(tag_p) else ta))
    op = xa_air_opt_loop_def_op(v0, fx)
    vop = xa_air_opt_lv_map_vop(op, ety)
    args = xa_air_opt_loop_def_args(v0, fx)
    if ((al_equal(op, "l.fma") or al_equal(op, "l.fmsub")) and
        al_num_eq(xa_list_len(args), 3) and
        (al_equal(ety, "f64") or (al_equal(ety, "f32") and ((not al_truthy(cv_p)) or al_truthy(fw)))) and
        al_truthy(xa_air_opt_licm_var_p(v0)) and
        al_equal(xa_air_opt_licm_type_of(nth(1, v0), fx[2]), ety)):
        return xa_air_opt_lv_map_fused(op, args, ety, kind, sc, lp, iv, fx)
    elif (al_equal(ety, "i8") and
        al_truthy(tr_p) and
        al_equal(op, "l.and") and
        (not (xa_air_opt_lv_match_u8_add(op, args, tag_p, lp, iv, fx) is None))):
        return xa_air_opt_lv_match_u8_add(op, args, tag_p, lp, iv, fx)
    elif ((vop is None) or (not al_num_eq(xa_list_len(args), 2))):
        return None
    elif (al_equal(ety, "i32") and al_equal(op, "l.mul") and al_truthy(tag_p)):
        return xa_air_opt_lv_match_i32_mul(nth(0, args), nth(1, args), lp, iv, fx)
    else:
        l0 = xa_air_opt_lv_map_leaf(nth(0, args), ety, kind, sc, tag_p, lp, iv, fx)
        l1 = xa_air_opt_lv_map_leaf(nth(1, args), ety, kind, sc, tag_p, lp, iv, fx)
        if ((not (l0 is None)) and
            (not (l1 is None)) and
            (al_eq(head(l0), sym("vec")) or al_eq(head(l1), sym("vec")))):
            return [sym("bin"), vop, l0, l1]
        elif (al_equal(ety, "f64") and
            al_equal(op, "l.fadd") and
            (not (l1 is None)) and
            al_eq(head(l1), sym("vec"))):
            return xa_air_opt_lv_match_axpy(nth(0, args), nth(1, l1), ety, kind, sc, None, lp, iv, fx)
        elif (al_equal(ety, "f64") and
            al_equal(op, "l.fadd") and
            (not (l0 is None)) and
            al_eq(head(l0), sym("vec"))):
            return xa_air_opt_lv_match_axpy(nth(1, args), nth(1, l0), ety, kind, sc, True, lp, iv, fx)
        else:
            return None

# Recognize three ordered scalar lanes, requiring at least one contiguous load.
def xa_air_opt_lv_map_fused(op, args, ety, kind, sc: int, lp, iv, fx):
    ls = xa_air_opt_lv_map_fused_leaves(args, ety, kind, sc, lp, iv, fx, None)
    if (pairp(ls) and pairp(xa_air_opt_lv_fused_bases(ls, None))):
        return [sym("fused"), op, ls]
    else:
        return None

# Load base under the exact H2L f32 operand chain `f32(f64(l.loadx f32))`, or nil. A peeled lane must still quiet a
# signaling NaN before FMA's operand selection.
def xa_air_opt_lv_f32_fused_load(a, kind, sc: int, lp, iv, fx):
    w0 = xa_air_opt_lv_cvt_arg(a, "l.cvt.f32.f64", "f32", fx)
    w = (xa_air_opt_lv_follow_1pred(w0, lp, fx) if al_truthy(w0) else None)
    r0 = (xa_air_opt_lv_cvt_arg(w, "l.cvt.f64.f32", "f64", fx) if al_truthy(w) else None)
    r = (xa_air_opt_lv_follow_1pred(r0, lp, fx) if al_truthy(r0) else None)
    if al_truthy(r):
        return xa_air_opt_lv_loadx_op(r, "f32", sc, 11, kind, lp, iv, fx)
    else:
        return None

# One f32 fused leaf: a raw or exact-chain load, or an invariant f32 value retained as is (so an invariant
# `l.cvt.f32.f64` keeps scalar rounding and NaN quieting, and is materialized only if its input is invariant).
def xa_air_opt_lv_f32_fused_leaf(a, kind, sc: int, lp, iv, fx):
    base = xa_air_opt_lv_loadx_op(a, "f32", sc, 11, kind, lp, iv, fx)
    quiet_base = (None if al_truthy(base) else xa_air_opt_lv_f32_fused_load(a, kind, sc, lp, iv, fx))
    if al_truthy(base):
        return [sym("vec"), base]
    elif al_truthy(quiet_base):
        return [sym("vec"), quiet_base, True]
    elif (al_truthy(xa_air_opt_licm_var_p(a)) and
        al_equal(xa_air_opt_licm_type_of(nth(1, a), fx[2]), "f32") and
        al_truthy(xa_air_opt_loop_inv_p(a, lp, fx))):
        return [sym("sc"), a, None]
    else:
        return None

# Resolve the operands of an FMA map at its true lane width, preserving operand order.
def xa_air_opt_lv_map_fused_leaves(args, ety, kind, sc: int, lp, iv, fx, acc):
    if (args is None):
        return reverse(acc)
    else:
        a = xa_air_opt_lv_follow_1pred(head(args), lp, fx)
        l = (
            xa_air_opt_lv_f32_fused_leaf(a, kind, sc, lp, iv, fx)
            if al_equal(ety, "f32")
            else xa_air_opt_lv_map_leaf(a, ety, kind, sc, None, lp, iv, fx)
        )
        if (l is None):
            return None
        else:
            return xa_air_opt_lv_map_fused_leaves(tail(args), ety, kind, sc, lp, iv, fx, cons(l, acc))

# Collect fused map load bases in operand order for the ordinary range and alias checks.
def xa_air_opt_lv_fused_bases(ls, acc):
    if (ls is None):
        return reverse(acc)
    else:
        return xa_air_opt_lv_fused_bases(tail(ls), (cons(nth(1, head(ls)), acc) if al_eq(head(head(ls)), sym("vec")) else acc))

# Matches tagged `i32` `fx*` (`l.mul` with one untagged and one tagged operand): returns `('bin "v.mul" l0 l1)` or nil.
def xa_air_opt_lv_match_i32_mul(a0, a1, lp, iv, fx):
    u0 = xa_air_opt_lv_map_leaf(a0, "i32", "i32-vec", 4, None, lp, iv, fx)
    t1 = xa_air_opt_lv_map_leaf(a1, "i32", "i32-vec", 4, True, lp, iv, fx)
    if ((not (u0 is None)) and
        (not (t1 is None)) and
        (al_eq(head(u0), sym("vec")) or al_eq(head(t1), sym("vec")))):
        return [sym("bin"), "v.mul", u0, t1]
    else:
        t0 = xa_air_opt_lv_map_leaf(a0, "i32", "i32-vec", 4, True, lp, iv, fx)
        u1 = xa_air_opt_lv_map_leaf(a1, "i32", "i32-vec", 4, None, lp, iv, fx)
        if ((not (t0 is None)) and
            (not (u1 is None)) and
            (al_eq(head(t0), sym("vec")) or al_eq(head(u1), sym("vec")))):
            return [sym("bin"), "v.mul", t0, u1]
        else:
            return None

# Matches `fmul(alpha, a[i])` or `fmul(a[i], alpha)` inside `fadd(..., b[i])` for `f64` only (scalar `f32` saxpy
# widens to `f64` before adding and rounds once, whereas `mulps+addps` rounds the intermediate product), preserving
# scalar operand order for IEEE-754 NaN payload parity: returns `('axpy a b alpha mul-swap add-swap)` or nil.
def xa_air_opt_lv_match_axpy(mul_op, b_vec, ety, kind, sc: int, add_swap, lp, iv, fx):
    if ((not al_equal(ety, "f64")) or (not al_equal(xa_air_opt_loop_def_op(mul_op, fx), "l.fmul"))):
        return None
    else:
        ma = xa_air_opt_loop_def_args(mul_op, fx)
        m0 = xa_air_opt_lv_map_leaf(nth(0, ma), ety, kind, sc, None, lp, iv, fx)
        m1 = xa_air_opt_lv_map_leaf(nth(1, ma), ety, kind, sc, None, lp, iv, fx)
        if ((not (m0 is None)) and
            (not (m1 is None)) and
            al_eq(head(m0), sym("vec")) and
            al_eq(head(m1), sym("sc"))):
            return [sym("axpy"), nth(1, m0), b_vec, nth(1, m1), None, add_swap]
        elif ((not (m0 is None)) and
            (not (m1 is None)) and
            al_eq(head(m1), sym("vec")) and
            al_eq(head(m0), sym("sc"))):
            return [sym("axpy"), nth(1, m1), b_vec, nth(1, m0), True, add_swap]
        else:
            return None

# Finds the unique `l.storex` instruction inside blocks `bids`: returns `(blk-id . inst)` or nil if != 1 storex.
def xa_air_opt_lv_find_storex(bids, blocks, found):
    if (bids is None):
        return found
    else:
        blk = al_vec_ref(blocks, head(bids))
        r = xa_air_opt_lv_find_storex_insts(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)), head(bids), found)
        if al_eq(r, sym("many")):
            return None
        else:
            return xa_air_opt_lv_find_storex(tail(bids), blocks, r)

# Scans insts[i..n) for `l.storex`, returning 'many if more than one is found.
def xa_air_opt_lv_find_storex_insts(insts, i: int, n: int, bid, found):
    if (i >= n):
        return found
    else:
        ins = al_vec_ref(insts, i)
        if al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.storex"):
            if (found is None):
                return xa_air_opt_lv_find_storex_insts(insts, al_wrap((i + 1)), n, bid, cons(bid, ins))
            else:
                return sym("many")
        else:
            return xa_air_opt_lv_find_storex_insts(insts, al_wrap((i + 1)), n, bid, found)

# Recognizes an elementwise map loop (`f64-vec`, `f32-vec`, `i64-vec`, `i32-vec`, or `u8-vec`, either 1-block pure
# store or `pwf`-guarded FBIP loop) whose single store runs on every iteration: returns `#(ety kind sc lanes dst-op
# dst-idx pwf-idx expr)` or nil.
def xa_air_opt_lv_match_map(lp, iv, fx):
    blocks = fx[0]
    bids = lp[2]
    st = xa_air_opt_lv_find_storex(bids, blocks, None)
    if (st is None):
        return None
    else:
        sins = tail(st)
        sargs = xa_air_inst_args(sins)
        ety = (
            str(nth(1, nth(0, sargs)))
            if (al_num_eq(xa_list_len(sargs), 6) and
                pairp(nth(0, sargs)) and
                al_eq(head(nth(0, sargs)), sym("imm-type")))
            else None
        )
        sc = (8 if (al_equal(ety, "f64") or al_equal(ety, "i64")) else (4 if (al_equal(ety, "f32") or al_equal(ety, "i32")) else (1 if al_equal(ety, "i8") else 0)))
        kind = ("f64-vec" if al_equal(ety, "f64") else ("f32-vec" if al_equal(ety, "f32") else ("i64-vec" if al_equal(ety, "i64") else ("i32-vec" if al_equal(ety, "i32") else ("u8-vec" if al_equal(ety, "i8") else None)))))
        lanes = (16 if al_equal(ety, "i8") else (4 if (al_equal(ety, "f32") or al_equal(ety, "i32")) else 2))
        dstop = (nth(1, sargs) if (sc > 0) else None)
        hps = xa_air_blk_params(al_vec_ref(blocks, lp[0]))
        if (not ((sc > 0) and
            al_equal(xa_air_opt_loop_imm(nth(4, sargs)), 11) and
            al_truthy(xa_air_opt_lv_idx_ok_p(nth(2, sargs), xa_air_opt_loop_imm(nth(3, sargs)), sc, iv, fx)) and
            al_truthy(xa_air_opt_licm_var_p(dstop)) and
            al_truthy(xa_air_opt_loop_kind_p(xa_air_opt_licm_facts_of(nth(1, dstop), fx[2]), kind)))):
            return None
        else:
            didx = xa_air_opt_loop_param_idx(hps, nth(1, dstop), 0)
            pwf_idx = xa_air_opt_lv_find_pwf_idx(hps, 0, xa_air_blk_attrs(al_vec_ref(blocks, lp[0])))
            ok_idxs = ([didx, pwf_idx] if ((didx >= 0) and (pwf_idx >= 0)) else ([didx] if (didx >= 0) else None))
            dead = (xa_air_opt_lv_slow_blks(bids, st, lp, fx, {}) if (didx >= 0) else {})
            each = xa_air_opt_lv_store_each_iter_p(head(st), dead, lp, fx)
            inv_ok = (
                (
                    xa_air_opt_lv_body_safe_map_p(bids, blocks, {})
                    if al_truthy(xa_air_opt_loop_inv_p(dstop, lp, fx))
                    else None
                )
                if al_truthy(each)
                else None
            )
            pwf_ok = (
                (
                    xa_air_opt_lv_pwf_store_ok_p(head(st), nth(1, dstop), didx, dead, lp, fx)
                    if (didx >= 0)
                    else None
                )
                if al_truthy(each)
                else None
            )
            oinv = (xa_air_opt_lv_other_inv_p(hps, 0, iv[0], ok_idxs, lp, fx) if al_truthy(each) else None)
            e3 = (
                xa_air_opt_lv_map_expr(nth(5, sargs), ety, kind, sc, lp, iv, fx)
                if (al_truthy(oinv) and
                    (al_truthy(pwf_ok) or (al_truthy(inv_ok) and al_num_eq(xa_list_len(bids), 2))))
                else None
            )
            expr = (
                xa_air_opt_lv_mmt_expr(nth(5, sargs), ety, kind, sc, lp, iv, fx)
                if ((e3 is None) and
                    al_truthy(oinv) and
                    (al_truthy(pwf_ok) or (al_truthy(inv_ok) and al_num_eq(head(st), lp[3]))))
                else e3
            )
            if ((expr is None) or al_truthy(xa_air_opt_list_has_eq_p(xa_air_opt_lv_expr_vecs(expr), dstop))):
                return None
            else:
                return [ety, kind, sc, lanes, dstop, didx, pwf_idx, expr]

# Index of the `pwf` header parameter named by `(pwfc-<name>)` attribute, or -1.
def xa_air_opt_lv_find_pwf_idx(hps, k: int, attrs):
    if (hps is None):
        return -1
    elif al_truthy(xa_air_opt_licm_tag_p(attrs, ("pwfc-" + nth(0, head(hps))))):
        return k
    else:
        return xa_air_opt_lv_find_pwf_idx(tail(hps), al_wrap((k + 1)), attrs)

# Verifies that a `pwf`-guarded store block `sbid` jumps to the latch passing `(dst, 1)`, that the latch hands that
# value (or `dst` itself) back to header parameter `didx`, and that every body block outside `dead` (the proven-dead
# setter slow paths, xa-air-opt-lv-slow-blks) has no calls other than `rt_w1d_vec_writable`.
def xa_air_opt_lv_pwf_store_ok_p(sbid, dnm, didx: int, dead, lp, fx):
    blocks = fx[0]
    sblk = al_vec_ref(blocks, sbid)
    sterm = xa_air_blk_term(sblk)
    sargs = (None if (sterm is None) else xa_air_term_args(sterm))
    lbid = lp[3]
    lblk = al_vec_ref(blocks, lbid)
    lps = xa_air_blk_params(lblk)
    la = nth(didx, lp[6])
    return (
        (
            (
                (
                    (
                        (
                            xa_air_opt_lv_body_safe_map_p(lp[2], blocks, dead)
                            if (al_equal(la, [sym("var"), dnm]) or
                                (pairp(lps) and al_equal(la, [sym("var"), nth(0, head(lps))])))
                            else None
                        )
                        if (al_equal(nth(2, head(sargs)), [[sym("var"), dnm]]) or
                            al_equal(nth(2, head(sargs)), [[sym("var"), dnm], [sym("imm-i"), 1]]))
                        else None
                    )
                    if al_equal(nth(1, head(sargs)), xa_air_blk_name(lblk))
                    else None
                )
                if al_num_eq(xa_list_len(sargs), 1)
                else None
            )
            if al_equal(xa_air_opt_licm_opstr(xa_air_term_op(sterm)), "jump")
            else None
        )
        if (not (sterm is None))
        else None
    )

# True when every path from the header to the latch that avoids the proven-dead setter slow paths `dead` runs through
# store block `sbid`, so the store executes on every vector iteration and a conditional store such as `(if c
# (f64-vec-set v i x) v)` stays scalar. Any other cold block (a generic `vec-ref`, `at` or `vec-len` slow path that
# rejoins the body) is walked like a hot one, and xa-air-opt-lv-body-safe-map-p rejects its call.
def xa_air_opt_lv_store_each_iter_p(sbid, dead, lp, fx):
    h = lp[0]
    return xa_air_opt_lv_no_bypass_p(xa_air_opt_lv_succ_ids(h, fx), map_put(dead, h, True), sbid, lp, fx)

# Worklist walk of the loop body from the header that never enters `sbid` or a block of `seen` (the visited and the
# proven-dead ones): nil as soon as it reaches the latch (a path that skips the store), t when the worklist drains.
def xa_air_opt_lv_no_bypass_p(wl, seen, sbid, lp, fx):
    if (wl is None):
        return True
    else:
        b = head(wl)
        if ((b in seen) or al_num_eq(b, sbid) or (not (b in lp[1]))):
            return xa_air_opt_lv_no_bypass_p(tail(wl), seen, sbid, lp, fx)
        elif al_num_eq(b, lp[3]):
            return None
        else:
            return xa_air_opt_lv_no_bypass_p(append(xa_air_opt_lv_succ_ids(b, fx), tail(wl)), map_put(seen, b, True), sbid, lp, fx)

# Block ids of the targets of block `b`'s terminator (names missing from the block index are dropped).
def xa_air_opt_lv_succ_ids(b, fx):
    return xa_air_opt_lv_ref_ids(xa_air_opt_loop_blk_refs(al_vec_ref(fx[0], b)), fx[1], None)

# Tail-recursive block-reference to block-id mapping for xa-air-opt-lv-succ-ids.
def xa_air_opt_lv_ref_ids(refs, blkidx, acc):
    if (refs is None):
        return acc
    else:
        tid = blkidx.get(nth(1, head(refs)))
        return xa_air_opt_lv_ref_ids(tail(refs), blkidx, (cons(tid, acc) if numberp(tid) else acc))

# True when every block in `bids` outside `dead` (the proven-dead setter slow paths, xa-air-opt-lv-slow-blks), cold
# ones included, has no calls other than `rt_w1d_vec_writable` and no allocations: the vector loop runs none of the
# scalar body's blocks, so a cold block that calls a raising runtime routine (a generic `vec-ref` slow path) must
# keep the loop scalar.
def xa_air_opt_lv_body_safe_map_p(bids, blocks, dead):
    if (bids is None):
        return True
    elif ((head(bids) in dead) or
        al_truthy(xa_air_opt_lv_safe_map_insts_p(xa_air_blk_insts(al_vec_ref(blocks, head(bids))), 0, al_len(xa_air_blk_insts(al_vec_ref(blocks, head(bids))))))):
        return xa_air_opt_lv_body_safe_map_p(tail(bids), blocks, dead)
    else:
        return None

# Map of the blocks among `bids` that are the in-place setter's own slow path for map store `st` (`(sbid . storex)`):
# a cold `rt_fbip_<k>_vec_set` / `rt_b_<k>_vec_set` call on the stored container, after at most a boxing of the
# value, that rejoins the store block's successor and is entered only on the failure arm of guards the vector loop
# proves (xa-air-opt-lv-slow-guard-p). Such a block never runs in the vector range; no other block is exempt.
def xa_air_opt_lv_slow_blks(bids, st, lp, fx, acc):
    if (bids is None):
        return acc
    else:
        return xa_air_opt_lv_slow_blks(tail(bids), st, lp, fx, (
            map_put(acc, head(bids), True)
            if al_truthy(xa_air_opt_lv_slow_path_p(head(bids), st, lp, fx))
            else acc
        ))

# True when block id `b` is a setter slow path for map store `st` as described at xa-air-opt-lv-slow-blks.
def xa_air_opt_lv_slow_path_p(b: int, st, lp, fx):
    blocks = fx[0]
    blk = al_vec_ref(blocks, b)
    ins = xa_air_blk_insts(blk)
    n = al_len(ins)
    term = xa_air_blk_term(blk)
    sterm = xa_air_blk_term(al_vec_ref(blocks, head(st)))
    call = (al_vec_ref(ins, al_wrap((n - 1))) if (n > 0) else None)
    cargs = (None if (call is None) else xa_air_inst_args(call))
    return (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                (
                                                    xa_air_opt_lv_guarded_preds_p(fx[3].get(b), xa_air_blk_name(blk), st, lp, fx)
                                                    if al_equal(nth(1, head(xa_air_term_args(term))), nth(1, head(xa_air_term_args(sterm))))
                                                    else None
                                                )
                                                if al_equal(xa_air_opt_licm_opstr(xa_air_term_op(sterm)), "jump")
                                                else None
                                            )
                                            if al_equal(xa_air_opt_licm_opstr(xa_air_term_op(term)), "jump")
                                            else None
                                        )
                                        if (not (sterm is None))
                                        else None
                                    )
                                    if (not (term is None))
                                    else None
                                )
                                if al_truthy(xa_air_opt_lv_box_insts_p(ins, 0, al_wrap((n - 1))))
                                else None
                            )
                            if al_equal(nth(1, cargs), nth(1, xa_air_inst_args(tail(st))))
                            else None
                        )
                        if al_truthy(xa_air_opt_lv_setter_rt_p(xa_air_v_callee_name(cargs)))
                        else None
                    )
                    if al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(call)), "call.rt")
                    else None
                )
                if (not (call is None))
                else None
            )
            if al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "cold"))
            else None
        )
        if (not al_num_eq(b, head(st)))
        else None
    )

# True when runtime routine name `cn` is a packed-vector setter (`rt_fbip_<k>_vec_set` or `rt_b_<k>_vec_set`).
def xa_air_opt_lv_setter_rt_p(cn):
    return (
        al_equal(cn, "rt_fbip_f64_vec_set") or
        (
            al_equal(cn, "rt_fbip_f32_vec_set") or
            (
                al_equal(cn, "rt_fbip_i64_vec_set") or
                (
                    al_equal(cn, "rt_fbip_i32_vec_set") or
                    (
                        al_equal(cn, "rt_fbip_u8_vec_set") or
                        (
                            al_equal(cn, "rt_b_f64_vec_set") or
                            (
                                al_equal(cn, "rt_b_f32_vec_set") or
                                (
                                    al_equal(cn, "rt_b_i64_vec_set") or
                                    (al_equal(cn, "rt_b_i32_vec_set") or al_equal(cn, "rt_b_u8_vec_set"))
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# True when insts[i..n) only box the stored value (`l.alloc`, `l.store`.
def xa_air_opt_lv_box_insts_p(insts, i: int, n: int):
    if (i >= n):
        return True
    elif al_truthy((
        lambda op:
            (al_equal(op, "l.alloc") or (al_equal(op, "l.store") or al_equal(op, "l.tag")))
    )(xa_air_opt_licm_opstr(xa_air_inst_op(al_vec_ref(insts, i))))):
        return xa_air_opt_lv_box_insts_p(insts, al_wrap((i + 1)), n)
    else:
        return None

# True when every predecessor (ids `ps`) of the block named `bn` is a loop block ending in `(br c T bn)` with `bn`
# only on the failure arm (passing no values) of a guard `c` the vector loop proves for map store `st`.
def xa_air_opt_lv_guarded_preds_p(ps, bn, st, lp, fx):
    if (ps is None):
        return True
    else:
        pt = xa_air_blk_term(al_vec_ref(fx[0], head(ps)))
        pa = (None if (pt is None) else xa_air_term_args(pt))
        if ((head(ps) in lp[1]) and
            (not (pt is None)) and
            al_equal(xa_air_opt_licm_opstr(xa_air_term_op(pt)), "br") and
            al_num_eq(xa_list_len(pa), 3) and
            al_truthy(xa_air_opt_loop_ref_p(nth(1, pa))) and
            al_truthy(xa_air_opt_loop_ref_p(nth(2, pa))) and
            (not al_equal(nth(1, nth(1, pa)), bn)) and
            al_equal(nth(1, nth(2, pa)), bn) and
            (nth(2, nth(2, pa)) is None) and
            al_truthy(xa_air_opt_lv_slow_guard_p(nth(0, pa), st, fx))):
            return xa_air_opt_lv_guarded_preds_p(tail(ps), bn, st, lp, fx)
        else:
            return None

# True when branch condition `c` is a setter guard the vector map loop proves for store `st` on every vector
# iteration: `sandbox != 2` and the stored container's `rt_w1d_vec_writable` probe (checked by the preheader, no call
# in between), `index <u len(dst)` on the store index (the preheader's length check), or the stored value's byte
# (`<=u 255`) or `i32` range test (byte xor/and/or is closed; `i32` maps replay the scalar loop on overflow and range
# check their scalars in the preheader).
def xa_air_opt_lv_slow_guard_p(c, st, fx):
    sargs = xa_air_inst_args(tail(st))
    dst = nth(1, sargs)
    ety = str(nth(1, nth(0, sargs)))
    op = xa_air_opt_loop_def_op(c, fx)
    ca = xa_air_opt_loop_def_args(c, fx)
    k = (xa_air_opt_loop_imm(nth(1, ca)) if al_num_eq(xa_list_len(ca), 2) else None)
    vt = (
        nth(1, xa_air_opt_loop_def_args(nth(5, sargs), fx))
        if al_equal(xa_air_opt_loop_def_op(nth(5, sargs), fx), "l.trunc")
        else None
    )
    w = (nth(0, ca) if al_num_eq(xa_list_len(ca), 2) else None)
    wa = xa_air_opt_loop_def_args(w, fx)
    if (w is None):
        return None
    elif (al_equal(op, "l.ne") and al_equal(k, 2)):
        return xa_air_opt_licm_sandbox_tc_p(xa_air_opt_loop_def_op(w, fx), wa)
    elif (al_equal(op, "l.ne") and al_equal(k, 0)):
        return xa_air_opt_lv_probe_of_p(w, dst, fx)
    elif al_equal(op, "l.ult"):
        return (
            al_equal(w, nth(2, sargs)) and
            (
                al_equal(xa_air_opt_loop_def_op(nth(1, ca), fx), "l.load") and
                (
                    al_equal(nth(1, xa_air_opt_loop_def_args(nth(1, ca), fx)), dst) and
                    al_equal(xa_air_opt_loop_imm(nth(2, xa_air_opt_loop_def_args(nth(1, ca), fx))), 3)
                )
            )
        )
    elif (vt is None):
        return None
    elif al_equal(ety, "i8"):
        return (al_equal(op, "l.ule") and (al_equal(k, 255) and al_equal(w, vt)))
    elif al_equal(ety, "i32"):
        return (
            al_equal(w, vt) and
            (
                (al_equal(op, "l.ge") and al_equal(k, -2147483648)) or
                (al_equal(op, "l.le") and al_equal(k, 2147483647))
            )
        )
    else:
        return None

# True when `w` is `(call.rt rt_w1d_vec_writable (l.sub (l.val.bits dst) 5))`, the ownership probe of container `dst`.
def xa_air_opt_lv_probe_of_p(w, dst, fx):
    wa = xa_air_opt_loop_def_args(w, fx)
    q = (nth(1, wa) if al_num_eq(xa_list_len(wa), 2) else None)
    qa = xa_air_opt_loop_def_args(q, fx)
    return (
        al_equal(xa_air_opt_loop_def_op(w, fx), "call.rt") and
        (
            al_equal(xa_air_v_callee_name(wa), "rt_w1d_vec_writable") and
            (
                al_equal(xa_air_opt_loop_def_op(q, fx), "l.sub") and
                (
                    al_bool(al_num_eq(xa_list_len(qa), 2)) and
                    (
                        al_equal(xa_air_opt_loop_imm(nth(1, qa)), 5) and
                        (
                            al_equal(xa_air_opt_loop_def_op(nth(0, qa), fx), "l.val.bits") and
                            al_equal(xa_air_opt_loop_def_args(nth(0, qa), fx), [dst])
                        )
                    )
                )
            )
        )
    )

# Tail-recursive instruction check for xa-air-opt-lv-body-safe-map-p.
def xa_air_opt_lv_safe_map_insts_p(insts, i: int, n: int):
    if (i >= n):
        return True
    else:
        ins = al_vec_ref(insts, i)
        op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
        if (al_eq(xa_air_opt_licm_op_class(op), sym("pure")) or
            al_truthy(xa_air_opt_lv_cmp_op_p(op)) or
            al_equal(op, "l.load") or
            al_equal(op, "l.loadx") or
            al_equal(op, "l.storex") or
            al_equal(op, "l.tc.load") or
            (al_equal(op, "call.rt") and
                al_equal(xa_air_v_callee_name(xa_air_inst_args(ins)), "rt_w1d_vec_writable"))):
            return xa_air_opt_lv_safe_map_insts_p(insts, al_wrap((i + 1)), n)
        else:
            return None

# Collects all source vector operands referenced by a map expression `expr` (tree leaves in order for `'mmt`).
def xa_air_opt_lv_expr_vecs(expr):
    if al_eq(head(expr), sym("axpy")):
        return [nth(1, expr), nth(2, expr)]
    elif al_eq(head(expr), sym("fused")):
        return xa_air_opt_lv_fused_bases(nth(2, expr), None)
    elif al_eq(head(expr), sym("mmt")):
        return xa_air_opt_lv_mmt_bases(xa_air_opt_lv_mmt_leaves(nth(1, expr), sym("vec"), None), None)
    else:
        l0 = nth(2, expr)
        l1 = nth(3, expr)
        return append(
            ([nth(1, l0)] if al_eq(head(l0), sym("vec")) else None),
            ([nth(1, l1)] if al_eq(head(l1), sym("vec")) else None)
        )

# Base operands of `('vec base)` leaves vs (in reverse leaf order), prepended to acc so the result is in leaf order.
def xa_air_opt_lv_mmt_bases(vs, acc):
    if (vs is None):
        return acc
    else:
        return xa_air_opt_lv_mmt_bases(tail(vs), cons(nth(1, head(vs)), acc))

# Materializes all source vectors and emits bounds + pointer-disjointness (`dst != src`) checks: returns `(list
# mat-vecs conds state)` or nil.
def xa_air_opt_lv_mat_srcs(srcs, dst_bits, uhi, lp, fx, am, ms, mvs, conds):
    if (srcs is None):
        return [reverse(mvs), conds, ms]
    else:
        r = xa_air_opt_loop_mat(head(srcs), lp, fx, am, ms, 0)
        if (r is None):
            return None
        else:
            cl = xa_air_opt_lv_chk_len(head(r), 3, uhi, tail(r), fx)
            sb = xa_air_opt_loop_emit(tail(cl), "lv_sb", "i64", "l.val.bits", [head(r)], fx)
            cd = xa_air_opt_loop_emit(tail(sb), "lv_dj", "b1", "l.ne", [dst_bits, head(sb)], fx)
            return xa_air_opt_lv_mat_srcs(tail(srcs), dst_bits, uhi, lp, fx, am, tail(cd), cons(head(r), mvs), cons(head(cl), cons(head(cd), conds)))

# Emits FBIP writability checks (`sandbox != 2` and `rt_w1d_vec_writable`) when `didx >= 0`: returns `(conds . state)`.
def xa_air_opt_lv_map_wr_chks(didx: int, mdst, ms, fx, conds):
    if (didx < 0):
        return cons(conds, ms)
    else:
        sb = xa_air_opt_loop_emit(
            ms,
            "lv_sb",
            "i64",
            "l.tc.load",
            [[sym("imm-type"), "i64"], [sym("imm-sym"), "sandbox"]],
            fx
        )
        csb = xa_air_opt_loop_emit(tail(sb), "lv_ns", "b1", "l.ne", [head(sb), [sym("imm-i"), 2]], fx)
        db0 = xa_air_opt_loop_emit(tail(csb), "lv_d0", "i64", "l.val.bits", [mdst], fx)
        dp = xa_air_opt_loop_emit(tail(db0), "lv_dp", "i64", "l.sub", [head(db0), [sym("imm-i"), 5]], fx)
        wr = xa_air_opt_loop_emit(
            tail(dp),
            "lv_wr",
            "i64",
            "call.rt",
            [[sym("imm-sym"), "rt_w1d_vec_writable"], head(dp)],
            fx
        )
        cwr = xa_air_opt_loop_emit(tail(wr), "lv_cw", "b1", "l.ne", [head(wr), [sym("imm-i"), 0]], fx)
        return cons(cons(head(csb), cons(head(cwr), conds)), tail(cwr))

# Emits the 128-bit SIMD elementwise map loop in front of `lp`: returns `(new-fn . vhdr-name)` or nil.
def xa_air_opt_lv_emit_map(fn, fx, lp, iv, spec):
    dk = xa_air_opt_loop_disp(lp, fx, {})
    am = dk[2]
    lanes = spec[3]
    pr = xa_air_opt_lv_pre_range(lp, iv, fx, dk, lanes)
    didx = spec[5]
    mdst = (None if (pr is None) else (cons(am.get(nth(1, spec[4])), pr[4]) if (didx >= 0) else xa_air_opt_loop_mat(spec[4], lp, fx, am, pr[4], 0)))
    if (mdst is None):
        return None
    else:
        wc = xa_air_opt_lv_map_wr_chks(didx, head(mdst), tail(mdst), fx, pr[0])
        cdl = xa_air_opt_lv_chk_len(head(mdst), 3, pr[3], tail(wc), fx)
        db = xa_air_opt_loop_emit(tail(cdl), "lv_db", "i64", "l.val.bits", [head(mdst)], fx)
        sr = xa_air_opt_lv_mat_srcs(xa_air_opt_lv_expr_vecs(spec[7]), head(db), pr[3], lp, fx, am, tail(db), None, cons(head(cdl), head(wc)))
        if (sr is None):
            return None
        elif al_eq(head(spec[7]), sym("mmt")):
            return xa_air_opt_lv_emit_mmt_build(fn, fx, lp, iv, spec, dk, pr, head(mdst), nth(0, sr), nth(1, sr), nth(2, sr))
        else:
            return xa_air_opt_lv_emit_map_build(fn, fx, lp, iv, spec, dk, pr, head(mdst), nth(0, sr), nth(1, sr), nth(2, sr))

# Prepares and broadcasts a scalar operand for a map expression, adding exact-f32 or i32-range preheader guards:
# returns `(list vsc conds state)` or nil.
def xa_air_opt_lv_map_prep_sc(ety, vty, expr, lp, fx, am, conds, ms):
    sv = xa_air_opt_lv_map_sc_val(ety, expr, lp, fx, am, conds, ms)
    if (sv is None):
        return None
    elif (nth(0, sv) is None):
        return sv
    else:
        vsc = xa_air_opt_loop_emit(
            nth(2, sv),
            "lv_vs",
            vty,
            "v.broadcast",
            [[sym("imm-type"), vty], nth(0, sv)],
            fx
        )
        return [head(vsc), nth(1, sv), tail(vsc)]

# The loop-invariant scalar operand of map expression `expr` (an axpy multiplier or a `('sc op tag-p)` leaf)
# materialized in the preheader as the lane value every width broadcasts: an `f32` lane takes the scalar narrowed to
# `f32` (guarded by an exact round trip, so the scalar op is the lane op), an `i32` lane the untagged scalar (guarded
# to the `i32` range, or to 16 bits for a multiply), any other lane the scalar itself. Returns `(list scalar-or-nil
# conds state)`, the guards consed onto `conds`, or nil when it cannot be materialized.
def xa_air_opt_lv_map_sc_val(ety, expr, lp, fx, am, conds, ms):
    sc_info = ([nth(3, expr), None] if al_eq(head(expr), sym("axpy")) else ([nth(1, nth(2, expr)), nth(2, nth(2, expr))] if al_eq(head(nth(2, expr)), sym("sc")) else ([nth(1, nth(3, expr)), nth(2, nth(3, expr))] if al_eq(head(nth(3, expr)), sym("sc")) else None)))
    msc = (None if (sc_info is None) else xa_air_opt_loop_mat(nth(0, sc_info), lp, fx, am, ms, 0))
    if (sc_info is None):
        return [None, conds, ms]
    elif (msc is None):
        return None
    elif al_equal(ety, "f32"):
        f32s = xa_air_opt_loop_emit(tail(msc), "lv_sf", "f32", "l.cvt.f32.f64", [head(msc)], fx)
        f64b = xa_air_opt_loop_emit(tail(f32s), "lv_sb", "f64", "l.cvt.f64.f32", [head(f32s)], fx)
        ceq = xa_air_opt_loop_emit(
            tail(f64b),
            "lv_se",
            "b1",
            "l.fcmp",
            [[sym("imm-sym"), "oeq"], head(f64b), head(msc)],
            fx
        )
        return [head(f32s), cons(head(ceq), conds), tail(ceq)]
    elif al_equal(ety, "i32"):
        tag_p = nth(1, sc_info)
        su = (
            xa_air_opt_loop_emit(tail(msc), "lv_su", "i64", "l.sar", [head(msc), [sym("imm-i"), 3]], fx)
            if al_truthy(tag_p)
            else msc
        )
        mul_p = (al_eq(head(expr), sym("bin")) and al_equal(nth(1, expr), "v.mul"))
        lo = (-32768 if al_truthy(mul_p) else -2147483648)
        hi = (32767 if al_truthy(mul_p) else 2147483647)
        cge = xa_air_opt_loop_emit(tail(su), "lv_s1", "b1", "l.ge", [head(su), [sym("imm-i"), lo]], fx)
        cle = xa_air_opt_loop_emit(tail(cge), "lv_s2", "b1", "l.le", [head(su), [sym("imm-i"), hi]], fx)
        return [head(su), cons(head(cge), cons(head(cle), conds)), tail(cle)]
    elif al_equal(ety, "i8"):
        tag_p = nth(1, sc_info)
        tl = (
            xa_air_opt_loop_emit(tail(msc), "lv_tl", "i64", "l.and", [head(msc), [sym("imm-i"), 7]], fx)
            if al_truthy(tag_p)
            else None
        )
        ct = (
            xa_air_opt_loop_emit(tail(tl), "lv_tf", "b1", "l.eq", [head(tl), [sym("imm-i"), 0]], fx)
            if al_truthy(tag_p)
            else None
        )
        su = (
            xa_air_opt_loop_emit(tail(ct), "lv_su", "i64", "l.sar", [head(msc), [sym("imm-i"), 3]], fx)
            if al_truthy(tag_p)
            else msc
        )
        cs0 = (cons(head(ct), conds) if al_truthy(tag_p) else conds)
        wrap_p = (al_eq(head(expr), sym("bin")) and al_equal(nth(1, expr), "v.add"))
        if al_truthy(wrap_p):
            return [head(su), cs0, tail(su)]
        else:
            cu = xa_air_opt_loop_emit(tail(su), "lv_s8", "b1", "l.ult", [head(su), [sym("imm-i"), 256]], fx)
            return [head(su), cons(head(cu), cs0), tail(cu)]
    else:
        return [head(msc), conds, tail(msc)]

# Returns the `i32` overflow tracking kind for a map (`'add`, `'sub`, `'mul`), or nil when no overflow check is needed.
def xa_air_opt_lv_map_ovf_kind(ety, expr):
    if (al_equal(ety, "i32") and al_eq(head(expr), sym("bin"))):
        if al_equal(nth(1, expr), "v.add"):
            return sym("add")
        elif al_equal(nth(1, expr), "v.sub"):
            return sym("sub")
        elif al_equal(nth(1, expr), "v.mul"):
            return sym("mul")
        else:
            return None
    else:
        return None

# Builds the `v_ovf` exit check block for `i32-vec` add/sub/mul maps: jumps to scalar remainder `H(hvs)` on ok or
# replays scalar `H(dps)` if any lane overflowed (or exceeded 16-bit safe mul range).
def xa_air_opt_lv_map_ovf_exit(ve_nm, lp, dps, ovf_kind, fx, taken):
    hps = xa_air_blk_params(al_vec_ref(fx[0], lp[0]))
    r = xa_air_opt_loop_name_vals(hps, fx, {}, taken)
    eps0 = xa_air_opt_loop_ren_params(hps, head(r), None)
    hvs = xa_air_opt_loop_param_vars(eps0, None)
    vo_n = xa_air_opt_licm_fresh("lv_eo", "_", 0, fx[2], tail(r))
    epx = [[vo_n, [sym("vec"), "i32", 4]]]
    ms0 = xa_air_opt_loop_ms(map_put(tail(r), vo_n, True))
    oo = xa_air_opt_lv_red4_i32([sym("var"), vo_n], "l.or", ms0, fx)
    mask = (-65536 if al_eq(ovf_kind, sym("mul")) else -2147483648)
    om = xa_air_opt_loop_emit(tail(oo), "lv_om", "i64", "l.and", [head(oo), [sym("imm-i"), mask]], fx)
    ok = xa_air_opt_loop_emit(tail(om), "lv_ok", "b1", "l.eq", [head(om), [sym("imm-i"), 0]], fx)
    return xa_air_mk_blk(
        -1,
        ve_nm,
        append(eps0, epx),
        xa_air_list_to_vec(reverse(tail(ok)[0])),
        xa_air_mk_term(
            "br",
            [head(ok), [sym("blk-ref"), lp[5], hvs], [sym("blk-ref"), lp[5], dps]],
            None,
            None
        ),
        None
    )

# Second half of xa-air-opt-lv-emit-map: a map that also runs on 256-bit vectors (xa-air-opt-lv-map-wide) goes to
# xa-air-opt-lv-emit-map-dual; otherwise broadcasts any scalar operand and builds `vhdr`, `vbody`, optional `vexit`,
# and `dblk`.
def xa_air_opt_lv_emit_map_build(fn, fx, lp, iv, spec, dk, pr, mdst, msrcs, conds, ms):
    if (xa_air_opt_lv_map_wide(spec) > 0):
        return xa_air_opt_lv_emit_map_dual(fn, fx, lp, iv, spec, dk, pr, mdst, msrcs, conds, ms)
    else:
        return xa_air_opt_lv_emit_map_w2(fn, fx, lp, iv, spec, dk, pr, mdst, msrcs, conds, ms)

# Lanes of the 256-bit arm of a family 3 map, or 0 for a 128-bit-only map: every lane of the vector op must be
# exactly the scalar op and have a register-resident AVX2 form (xa-be-x64-v-binop-opc). `f64` takes 4 lanes for an
# add, sub, mul, div, axpy or fused FMA (`l.fmsub` and `min`/`max` keep the 2-lane form), `f32` 8 lanes for an add or
# mul (vaddps / vmulps, each lane correctly rounded like the scalar op it replaces), `i64` 4 lanes for a wrapping
# add, xor or or, and `i32` 8 or `i8` 32 lanes for an xor or or. An `i32` add, sub or mul, whose overflow tracking
# needs per-lane AND and SUB forms, keeps the 128-bit loop.
def xa_air_opt_lv_map_wide(spec):
    ety = spec[0]
    expr = spec[7]
    vop = (nth(1, expr) if al_eq(head(expr), sym("bin")) else "")
    bits_p = (al_equal(vop, "v.xor") or al_equal(vop, "v.or"))
    if al_equal(ety, "f64"):
        if (al_eq(head(expr), sym("axpy")) or
            (al_eq(head(expr), sym("fused")) and al_equal(nth(1, expr), "l.fma")) or
            al_equal(vop, "v.add") or
            al_equal(vop, "v.sub") or
            al_equal(vop, "v.mul") or
            al_equal(vop, "v.div")):
            return 4
        else:
            return 0
    elif al_equal(ety, "f32"):
        if (al_equal(vop, "v.add") or al_equal(vop, "v.mul")):
            return 8
        else:
            return 0
    elif al_equal(ety, "i64"):
        if (al_truthy(bits_p) or al_equal(vop, "v.add")):
            return 4
        else:
            return 0
    elif al_equal(ety, "i32"):
        if al_truthy(bits_p):
            return 8
        else:
            return 0
    elif al_equal(ety, "i8"):
        if al_truthy(bits_p):
            return 32
        else:
            return 0
    else:
        return 0

# Materialize each invariant scalar leaf of a fused FMA expression once in the dispatch block.
# local
def xa_air_opt_lv_fused_mat(ls, lp, fx, am, ms, acc):
    if (ls is None):
        return cons(reverse(acc), ms)
    elif al_eq(head(head(ls)), sym("vec")):
        return xa_air_opt_lv_fused_mat(tail(ls), lp, fx, am, ms, cons(None, acc))
    else:
        r = xa_air_opt_loop_mat(nth(1, head(ls)), lp, fx, am, ms, 0)
        if (r is None):
            return None
        else:
            return xa_air_opt_lv_fused_mat(tail(ls), lp, fx, am, tail(r), cons(head(r), acc))

# Broadcast each materialized scalar of a fused FMA expression at width `vty` in an arm preheader.
# local
def xa_air_opt_lv_fused_bcast(scs, vty, ms, fx, acc):
    if (scs is None):
        return cons(reverse(acc), ms)
    elif (head(scs) is None):
        return xa_air_opt_lv_fused_bcast(tail(scs), vty, ms, fx, cons(None, acc))
    else:
        b = xa_air_opt_loop_emit(ms, "lv_vs", vty, "v.broadcast", [[sym("imm-type"), vty], head(scs)], fx)
        return xa_air_opt_lv_fused_bcast(tail(scs), vty, tail(b), fx, cons(head(b), acc))

# One arm of a dual-width map at `w` lanes: the vector header `X <= lim` (exit redirected to the `v.zeroupper` block
# `vz-nm` when given), a preheader `pre-nm` broadcasting the prepared scalar `msc` (nil: none, see
# xa-air-opt-lv-map-sc-val) at that width, and the map body. Returns (list vhdr-blk pre-blk body-blk vh-name taken
# hvars).
def xa_air_opt_lv_map_arm(fx, lp, iv, spec, w: int, lim, msc, mdst, msrcs, pre_nm, vb_nm, vz_nm, vh_args, taken):
    vty = [sym("vec"), spec[0], w]
    vh = xa_air_opt_lv_mk_vhdr(lp, iv, fx, lim, None, vb_nm, None, taken)
    bc = (xa_air_opt_lv_fused_bcast(msc, vty, xa_air_opt_loop_ms(nth(5, vh)), fx, None) if al_eq(head(spec[7]), sym("fused")) else (cons(None, xa_air_opt_loop_ms(nth(5, vh))) if (msc is None) else xa_air_opt_loop_emit(
        xa_air_opt_loop_ms(nth(5, vh)),
        "lv_vs",
        vty,
        "v.broadcast",
        [[sym("imm-type"), vty], msc],
        fx
    )))
    spw = [spec[0], spec[1], spec[2], w, spec[4], spec[5], spec[6], spec[7]]
    body = xa_air_opt_lv_map_body(vb_nm, nth(1, vh), nth(2, vh), nth(3, vh), nth(4, vh), mdst, msrcs, head(bc), None, None, iv, spw, vty, fx, tail(bc)[1])
    return [
        (nth(0, vh) if (vz_nm is None) else xa_air_opt_lv_avx2_hexit(nth(0, vh), vz_nm)),
        xa_air_mk_blk(
            -1,
            pre_nm,
            None,
            xa_air_list_to_vec(reverse(tail(bc)[0])),
            xa_air_opt_loop_jump([sym("blk-ref"), nth(1, vh), vh_args]),
            None
        ),
        head(body),
        nth(1, vh),
        tail(body),
        nth(2, vh)
    ]

# Dual-width elementwise map: the dispatch of xa-air-opt-lv-emit-map (bounds, writability and disjointness) also
# prepares the scalar operand once (xa-air-opt-lv-map-sc-val, its guards joining the dispatch conditions) and the
# wide limit L - W step for the W = xa-air-opt-lv-map-wide lanes (exact: the 128-bit conditions give L >= W/2 step >=
# 0), then an `lv-avx2` select (xa-air-opt-lv-avx2-sel) picks the W-lane loop (its broadcast in its own preheader,
# exit through `v.zeroupper`) or the 128-bit loop; both leave fewer than one vector of iterations to the original
# scalar loop. Returns (new-fn . (vh2-name vh4-name)) or nil.
def xa_air_opt_lv_emit_map_dual(fn, fx, lp, iv, spec, dk, pr, mdst, msrcs, conds, ms):
    expr = spec[7]
    scv = (
        (
            lambda fm:
                (None if (fm is None) else [head(fm), conds, tail(fm)])
        )(xa_air_opt_lv_fused_mat(nth(2, expr), lp, fx, dk[2], ms, None))
        if al_eq(head(expr), sym("fused"))
        else xa_air_opt_lv_map_sc_val(spec[0], expr, lp, fx, dk[2], conds, ms)
    )
    wide = xa_air_opt_lv_map_wide(spec)
    if (scv is None):
        return None
    else:
        l4 = xa_air_opt_loop_emit(
            nth(2, scv),
            "lv_v4",
            "i64",
            "l.sub",
            [pr[2], [sym("imm-i"), al_wrap((wide * iv[5]))]],
            fx
        )
        all = xa_air_opt_loop_all(nth(1, scv), tail(l4), fx)
        nm = xa_air_opt_lv_u_dual_names(lp, fx, tail(all)[1])
        dps = xa_air_opt_loop_param_vars(dk[1], None)
        pwf_idx = spec[6]
        vh_args = (xa_air_opt_lv_set_nth(dps, pwf_idx, [sym("imm-i"), 1], 0, None) if (pwf_idx >= 0) else dps)
        arm2 = xa_air_opt_lv_map_arm(fx, lp, iv, spec, spec[3], pr[1], nth(0, scv), mdst, msrcs, nm[3], nm[5], None, vh_args, nm[7])
        arm4 = xa_air_opt_lv_map_arm(fx, lp, iv, spec, wide, head(l4), nth(0, scv), mdst, msrcs, nm[2], nm[4], nm[6], vh_args, nth(4, arm2))
        sel = xa_air_opt_lv_avx2_sel(nm[1], nm[2], nm[3], nth(4, arm4), fx)
        dblk = xa_air_opt_loop_disp_blk(
            dk,
            tail(all),
            xa_air_mk_term(
                "br",
                [head(all), [sym("blk-ref"), nm[1], None], [sym("blk-ref"), lp[5], dps]],
                None,
                None
            )
        )
        vz = xa_air_opt_lv_avx2_vz(nm[6], lp[5], nth(5, arm4))
        return cons(
            xa_air_opt_lv_avx2_eff(xa_air_opt_loop_assemble(
                fn,
                fx,
                lp,
                {},
                [
                    dblk,
                    head(sel),
                    nth(1, arm4),
                    nth(0, arm4),
                    nth(2, arm4),
                    vz,
                    nth(1, arm2),
                    nth(0, arm2),
                    nth(2, arm2)
                ],
                dk[0]
            )),
            [nth(3, arm2), nth(3, arm4)]
        )

# The 2-lane (or single-width) map build of xa-air-opt-lv-emit-map-build: broadcasts any scalar operand, builds
# `vhdr`, `vbody`, optional `vexit`, and `dblk`.
def xa_air_opt_lv_emit_map_w2(fn, fx, lp, iv, spec, dk, pr, mdst, msrcs, conds, ms):
    ety = spec[0]
    lanes = spec[3]
    vty = [sym("vec"), ety, lanes]
    expr = spec[7]
    ovf_k = xa_air_opt_lv_map_ovf_kind(ety, expr)
    scp = (
        xa_air_opt_lv_fused_broadcasts(nth(2, expr), vty, lp, fx, dk[2], conds, ms, None)
        if al_eq(head(expr), sym("fused"))
        else xa_air_opt_lv_map_prep_sc(ety, vty, expr, lp, fx, dk[2], conds, ms)
    )
    if (scp is None):
        return None
    else:
        vsc = nth(0, scp)
        vz = (
            xa_air_opt_loop_emit(
                nth(2, scp),
                "lv_vz",
                vty,
                "v.broadcast",
                [[sym("imm-type"), vty], [sym("imm-i"), 0]],
                fx
            )
            if (not (ovf_k is None))
            else cons(None, nth(2, scp))
        )
        vb = (
            xa_air_opt_loop_emit(
                tail(vz),
                "lv_vm",
                vty,
                "v.broadcast",
                [[sym("imm-type"), vty], [sym("imm-i"), 32768]],
                fx
            )
            if al_eq(ovf_k, sym("mul"))
            else cons(None, tail(vz))
        )
        all = xa_air_opt_loop_all(nth(1, scp), tail(vb), fx)
        tk0 = tail(all)[1]
        vb_nm = xa_air_opt_loop_fresh_blk(lp[5], "_vb", 0, fx[1], tk0)
        ve_nm = (
            xa_air_opt_loop_fresh_blk(lp[5], "_ve", 0, fx[1], map_put(tk0, vb_nm, True))
            if (not (ovf_k is None))
            else None
        )
        tk1 = (
            map_put(map_put(tk0, vb_nm, True), ve_nm, True)
            if (not (ovf_k is None))
            else map_put(tk0, vb_nm, True)
        )
        vo_nm = (xa_air_opt_licm_fresh("lv_vo", "_", 0, fx[2], tk1) if (not (ovf_k is None)) else None)
        eps = ([[vo_nm, vty]] if (not (ovf_k is None)) else None)
        tk2 = (map_put(tk1, vo_nm, True) if (not (ovf_k is None)) else tk1)
        vh = xa_air_opt_lv_mk_vhdr(lp, iv, fx, pr[1], eps, vb_nm, ve_nm, tk2)
        vbody_r = xa_air_opt_lv_map_body(vb_nm, nth(1, vh), nth(2, vh), nth(3, vh), nth(4, vh), mdst, msrcs, vsc, head(vb), ovf_k, iv, spec, vty, fx, nth(5, vh))
        dps = xa_air_opt_loop_param_vars(dk[1], None)
        pwf_idx = spec[6]
        vh_args0 = (xa_air_opt_lv_set_nth(dps, pwf_idx, [sym("imm-i"), 1], 0, None) if (pwf_idx >= 0) else dps)
        vh_args = (append(vh_args0, [head(vz)]) if (not (ovf_k is None)) else vh_args0)
        dterm = xa_air_mk_term(
            "br",
            [head(all), [sym("blk-ref"), nth(1, vh), vh_args], [sym("blk-ref"), lp[5], dps]],
            None,
            None
        )
        dblk = xa_air_opt_loop_disp_blk(dk, tail(all), dterm)
        new_blks = (
            [
                dblk,
                nth(0, vh),
                head(vbody_r),
                xa_air_opt_lv_map_ovf_exit(ve_nm, lp, dps, ovf_k, fx, tail(vbody_r))
            ]
            if (not (ovf_k is None))
            else [dblk, nth(0, vh), head(vbody_r)]
        )
        return cons(xa_air_opt_loop_assemble(fn, fx, lp, {}, new_blks, dk[0]), nth(1, vh))

# Materialize each invariant fused operand once, leaving a nil slot for each vector load.
def xa_air_opt_lv_fused_broadcasts(ls, vty, lp, fx, am, conds, ms, acc):
    if (ls is None):
        return [reverse(acc), conds, ms]
    elif al_eq(head(head(ls)), sym("vec")):
        return xa_air_opt_lv_fused_broadcasts(tail(ls), vty, lp, fx, am, conds, ms, cons(None, acc))
    else:
        r = xa_air_opt_loop_mat(nth(1, head(ls)), lp, fx, am, ms, 0)
        if (r is None):
            return None
        else:
            b = xa_air_opt_loop_emit(tail(r), "lv_vs", vty, "v.broadcast", [[sym("imm-type"), vty], head(r)], fx)
            return xa_air_opt_lv_fused_broadcasts(tail(ls), vty, lp, fx, am, conds, tail(b), cons(head(b), acc))

# Multiply peeled lanes by +1 before fusion to preserve the scalar conversions' NaN quieting order.
# local
def xa_air_opt_lv_fused_quiet(r, vty, fx):
    one = xa_air_opt_loop_emit(
        tail(r),
        "lv_f1",
        vty,
        "v.broadcast",
        [[sym("imm-type"), vty], [sym("imm-f"), "1.0"]],
        fx
    )
    return xa_air_opt_loop_emit(tail(one), "lv_fq", vty, "v.mul", [head(r), head(one)], fx)

# Assemble ordered FMA operands from vector loads and preheader broadcasts.
def xa_air_opt_lv_fused_loads(srcs, scs, leaves, off, vty, ms, fx, acc):
    if (scs is None):
        return cons(reverse(acc), ms)
    elif al_truthy(head(scs)):
        return xa_air_opt_lv_fused_loads(srcs, tail(scs), tail(leaves), off, vty, ms, fx, cons(head(scs), acc))
    else:
        r = xa_air_opt_loop_emit(ms, "lv_fl", vty, "v.load", [[sym("imm-type"), vty], head(srcs), off], fx)
        q = (xa_air_opt_lv_fused_quiet(r, vty, fx) if al_truthy(nth(2, head(leaves))) else r)
        return xa_air_opt_lv_fused_loads(tail(srcs), tail(scs), tail(leaves), off, vty, tail(q), fx, cons(head(q), acc))

# Lower a fused negative product per lane: no portable vector FMSUB, and negating a multiplicand changes NaN bits.
def xa_air_opt_lv_fmsub_stores(args, dst, off, vty, k: int, ms, fx):
    if al_num_eq(k, nth(2, vty)):
        return ms
    else:
        ety = nth(1, vty)
        ty = [sym("imm-type"), ety]
        ix = [sym("imm-i"), k]
        a = xa_air_opt_loop_emit(ms, "lv_fa", ety, "v.extract", [ty, nth(0, args), ix], fx)
        b = xa_air_opt_loop_emit(tail(a), "lv_fb", ety, "v.extract", [ty, nth(1, args), ix], fx)
        c = xa_air_opt_loop_emit(tail(b), "lv_fc", ety, "v.extract", [ty, nth(2, args), ix], fx)
        r = xa_air_opt_loop_emit(tail(c), "lv_fs", ety, "l.fmsub", [head(a), head(b), head(c)], fx)
        delta = al_wrap((k * (8 if al_equal(ety, "f64") else 4)))
        st = xa_air_mk_inst(
            None,
            "l.storex",
            [ty, dst, off, [sym("imm-i"), 1], [sym("imm-i"), delta], head(r)],
            None,
            None,
            None
        )
        m = tail(r)
        return xa_air_opt_lv_fmsub_stores(args, dst, off, vty, al_wrap((k + 1)), [cons(st, m[0]), m[1], m[2]], fx)

# Emit a fused map body after alias and bounds proofs, without changing the scalar epilogue.
def xa_air_opt_lv_fused_map_store(expr, msrcs, vsc, mdst, off, vty, fx):
    r = xa_air_opt_lv_fused_loads(msrcs, vsc, nth(2, expr), head(off), vty, tail(off), fx, None)
    if al_equal(nth(1, expr), "l.fmsub"):
        return xa_air_opt_lv_fmsub_stores(head(r), mdst, head(off), vty, 0, tail(r), fx)
    else:
        v = xa_air_opt_loop_emit(tail(r), "lv_fm", vty, "v.fma", head(r), fx)
        st = xa_air_mk_inst(
            None,
            "v.store",
            [[sym("imm-type"), vty], mdst, head(off), head(v)],
            None,
            None,
            None
        )
        m = tail(v)
        return [cons(st, m[0]), m[1], m[2]]

# Updates `v_ovf` in `i32-vec` add/sub/mul map bodies: returns `(vo2 . state)`.
def xa_air_opt_lv_map_ovf_step(ovf_k, vo, o0, o1, res, v32k, vty, ms, fx):
    if al_eq(ovf_k, sym("add")):
        x0 = xa_air_opt_loop_emit(ms, "lv_x0", vty, "v.xor", [o0, res], fx)
        x1 = xa_air_opt_loop_emit(tail(x0), "lv_x1", vty, "v.xor", [o1, res], fx)
        an = xa_air_opt_loop_emit(tail(x1), "lv_oa", vty, "v.and", [head(x0), head(x1)], fx)
        return xa_air_opt_loop_emit(tail(an), "lv_vo", vty, "v.or", [vo, head(an)], fx)
    elif al_eq(ovf_k, sym("sub")):
        x0 = xa_air_opt_loop_emit(ms, "lv_x0", vty, "v.xor", [o0, o1], fx)
        x1 = xa_air_opt_loop_emit(tail(x0), "lv_x1", vty, "v.xor", [o0, res], fx)
        an = xa_air_opt_loop_emit(tail(x1), "lv_oa", vty, "v.and", [head(x0), head(x1)], fx)
        return xa_air_opt_loop_emit(tail(an), "lv_vo", vty, "v.or", [vo, head(an)], fx)
    else:
        b0 = xa_air_opt_loop_emit(ms, "lv_b0", vty, "v.add", [o0, v32k], fx)
        b1 = xa_air_opt_loop_emit(tail(b0), "lv_b1", vty, "v.add", [o1, v32k], fx)
        or0 = xa_air_opt_loop_emit(tail(b1), "lv_or", vty, "v.or", [head(b0), head(b1)], fx)
        return xa_air_opt_loop_emit(tail(or0), "lv_vo", vty, "v.or", [vo, head(or0)], fx)

# Builds the 128-bit SIMD elementwise map body block: returns `(blk . taken)`.
def xa_air_opt_lv_map_body(vb_nm, vh_nm, hvars, evars, xv, mdst, msrcs, vsc, v32k, ovf_k, iv, spec, vty, fx, taken):
    ms0 = xa_air_opt_loop_ms(taken)
    sc = spec[2]
    lanes = spec[3]
    off = xa_air_opt_lv_byte_off(xv, iv, sc, 11, ms0, fx)
    expr = spec[7]
    comp = (None if al_eq(head(expr), sym("fused")) else ((
        lambda la:
            (
                lambda lb:
                    (
                        lambda margs:
                            (
                                lambda mp:
                                    (
                                        lambda aargs:
                                            (
                                                lambda ad:
                                                    [head(ad), head(la), head(lb), tail(ad)]
                                            )(xa_air_opt_loop_emit(tail(mp), "lv_ad", vty, "v.add", aargs, fx))
                                    )(([head(lb), head(mp)] if al_truthy(nth(5, expr)) else [head(mp), head(lb)]))
                            )(xa_air_opt_loop_emit(tail(lb), "lv_mp", vty, "v.mul", margs, fx))
                    )(([vsc, head(la)] if al_truthy(nth(4, expr)) else [head(la), vsc]))
            )(xa_air_opt_loop_emit(
                    tail(la),
                    "lv_lb",
                    vty,
                    "v.load",
                    [[sym("imm-type"), vty], nth(1, msrcs), head(off)],
                    fx
                ))
    )(xa_air_opt_loop_emit(
            tail(off),
            "lv_la",
            vty,
            "v.load",
            [[sym("imm-type"), vty], nth(0, msrcs), head(off)],
            fx
        )) if al_eq(head(expr), sym("axpy")) else (
        lambda l0:
            (
                lambda l1:
                    (
                        lambda o0:
                            (
                                lambda s1:
                                    (
                                        lambda o1:
                                            (
                                                lambda vr:
                                                    [head(vr), head(o0), head(o1), tail(vr)]
                                            )(xa_air_opt_loop_emit(tail(o1), "lv_vr", vty, nth(1, expr), [head(o0), head(o1)], fx))
                                    )((
                                            xa_air_opt_loop_emit(tail(o0), "lv_lb", vty, "v.load", [[sym("imm-type"), vty], s1, head(off)], fx)
                                            if al_eq(head(l1), sym("vec"))
                                            else cons(vsc, tail(o0))
                                        ))
                            )((nth(1, msrcs) if al_eq(head(l0), sym("vec")) else nth(0, msrcs)))
                    )((
                            xa_air_opt_loop_emit(
                                tail(off),
                                "lv_la",
                                vty,
                                "v.load",
                                [[sym("imm-type"), vty], nth(0, msrcs), head(off)],
                                fx
                            )
                            if al_eq(head(l0), sym("vec"))
                            else cons(vsc, tail(off))
                        ))
            )(nth(3, expr))
    )(nth(2, expr))))
    ms1 = (
        xa_air_opt_lv_fused_map_store(expr, msrcs, vsc, mdst, off, vty, fx)
        if (comp is None)
        else (
            lambda st_ins:
                [cons(st_ins, (nth(3, comp))[0]), (nth(3, comp))[1], (nth(3, comp))[2]]
        )(xa_air_mk_inst(
                None,
                "v.store",
                [[sym("imm-type"), vty], mdst, head(off), nth(0, comp)],
                None,
                None,
                None
            ))
    )
    vo2 = (
        xa_air_opt_lv_map_ovf_step(ovf_k, nth(0, evars), nth(1, comp), nth(2, comp), nth(0, comp), v32k, vty, ms1, fx)
        if (not (ovf_k is None))
        else cons(None, ms1)
    )
    in_ = xa_air_opt_lv_step_iv(xv, iv, lanes, tail(vo2), fx)
    args1 = xa_air_opt_lv_set_nth(hvars, iv[0], head(in_), 0, None)
    args2 = (append(args1, [head(vo2)]) if (not (ovf_k is None)) else args1)
    blk = xa_air_mk_blk(
        -1,
        vb_nm,
        None,
        xa_air_list_to_vec(reverse(tail(in_)[0])),
        xa_air_opt_loop_jump([sym("blk-ref"), vh_nm, args2]),
        None
    )
    return cons(blk, tail(in_)[1])

# Matches an `i32-vec` sum (1 load) or dot-product (2 loads) reduction loop: returns `#(kind srcA srcB aidx aval)` or nil.
def xa_air_opt_lv_match_i32_sumdot(lp, iv, fx):
    blocks = fx[0]
    bids = lp[2]
    tbid = fx[1].get(nth(1, iv[6]))
    tblk = (al_vec_ref(blocks, tbid) if numberp(tbid) else None)
    mc = (
        None
        if (tblk is None)
        else xa_air_opt_lv_mem_counts(xa_air_blk_insts(tblk), 0, al_len(xa_air_blk_insts(tblk)), 0, 0)
    )
    if (not (al_num_eq(xa_list_len(bids), 2) and
        numberp(tbid) and
        al_num_eq(tbid, lp[3]) and
        al_truthy(xa_air_opt_lv_pure_blk_p(tblk)) and
        (al_equal(mc, cons(1, 0)) or al_equal(mc, cons(2, 0))))):
        return None
    else:
        return xa_air_opt_lv_find_i32_sd_param(xa_air_blk_params(al_vec_ref(blocks, lp[0])), 0, head(mc), lp, iv, fx)

# Finds the unique non-IV varying header parameter that accumulates an `i32-vec` sum or dot-product.
def xa_air_opt_lv_find_i32_sd_param(hps, k: int, nl: int, lp, iv, fx):
    if (hps is None):
        return None
    else:
        p = head(hps)
        pn = nth(0, p)
        pty = nth(1, p)
        la = nth(k, lp[6])
        if (al_num_eq(k, iv[0]) or al_equal(la, [sym("var"), pn])):
            return xa_air_opt_lv_find_i32_sd_param(tail(hps), al_wrap((k + 1)), nl, lp, iv, fx)
        else:
            aval = al_equal(pty, "val")
            w = (head(xa_air_opt_loop_def_args(la, fx)) if (al_truthy(aval) and al_equal(xa_air_opt_loop_def_op(la, fx), "l.fix.word")) else (la if al_equal(pty, "i64") else None))
            wa = (
                xa_air_opt_loop_def_args(w, fx)
                if ((not (w is None)) and al_equal(xa_air_opt_loop_def_op(w, fx), "l.add"))
                else None
            )
            hps0 = xa_air_blk_params(al_vec_ref(fx[0], lp[0]))
            if (not ((not (wa is None)) and
                al_num_eq(xa_list_len(wa), 2) and
                ((not al_truthy(aval)) or al_truthy(xa_air_opt_loop_fix_param_p(pn, lp, fx))) and
                al_truthy(xa_air_opt_lv_other_inv_p(hps0, 0, iv[0], [k], lp, fx)))):
                return None
            else:
                o0 = xa_air_opt_loop_x_p(nth(0, wa), pn, aval, fx)
                o1 = xa_air_opt_loop_x_p(nth(1, wa), pn, aval, fx)
                eop = (nth(1, wa) if al_truthy(o0) else (nth(0, wa) if al_truthy(o1) else None))
                if (eop is None):
                    return None
                elif al_num_eq(nl, 1):
                    s = xa_air_opt_lv_i32_load(eop, aval, lp, iv, fx)
                    if (s is None):
                        return None
                    else:
                        return [sym("sum"), s, None, k, aval]
                elif al_equal(xa_air_opt_loop_def_op(eop, fx), "l.mul"):
                    ma = xa_air_opt_loop_def_args(eop, fx)
                    s0 = xa_air_opt_lv_i32_load(nth(0, ma), None, lp, iv, fx)
                    s1 = xa_air_opt_lv_i32_load(nth(1, ma), aval, lp, iv, fx)
                    t0 = (
                        xa_air_opt_lv_i32_load(nth(0, ma), True, lp, iv, fx)
                        if (al_truthy(aval) and ((s0 is None) or (s1 is None)))
                        else None
                    )
                    t1 = (xa_air_opt_lv_i32_load(nth(1, ma), None, lp, iv, fx) if (not (t0 is None)) else None)
                    if ((not (s0 is None)) and (not (s1 is None))):
                        return [sym("dot"), s0, s1, k, aval]
                    elif ((not (t0 is None)) and (not (t1 is None))):
                        return [sym("dot"), t0, t1, k, aval]
                    else:
                        return xa_air_opt_lv_match_u8_mul(ma, k, aval, lp, iv, fx)
                else:
                    return None

# Emits the 4-wide `v4i32` sum or dot-product loop with exact signed-32 overflow fallback to scalar `H(dps)`.
def xa_air_opt_lv_emit_i32_sumdot(fn, fx, lp, iv, spec):
    dk = xa_air_opt_loop_disp(lp, fx, {})
    am = dk[2]
    dot_p = al_eq(spec[0], sym("dot"))
    pr = xa_air_opt_lv_pre_range(lp, iv, fx, dk, 4)
    msa = (None if (pr is None) else xa_air_opt_loop_mat(spec[1], lp, fx, am, pr[4], 0))
    msb = (None if (msa is None) else (xa_air_opt_loop_mat(spec[2], lp, fx, am, tail(msa), 0) if al_truthy(dot_p) else cons(None, tail(msa))))
    if (msb is None):
        return None
    else:
        vty = [sym("vec"), "i32", 4]
        cla = xa_air_opt_lv_chk_len(head(msa), 3, pr[3], tail(msb), fx)
        clb = (
            xa_air_opt_lv_chk_len(head(msb), 3, pr[3], tail(cla), fx)
            if al_truthy(dot_p)
            else (
                lambda b0:
                    (
                        lambda tc:
                            xa_air_opt_loop_emit(
                                tail(tc),
                                "lv_cm",
                                "b1",
                                "l.le",
                                [head(tc), [sym("imm-i"), (2097152 if al_truthy(iv[2]) else 262144)]],
                                fx
                            )
                    )(xa_air_opt_loop_emit(tail(b0), "lv_tc", "i64", "l.sub", [pr[2], head(b0)], fx))
            )(xa_air_opt_loop_b0(iv, dk, tail(cla), fx))
        )
        vz = xa_air_opt_loop_emit(
            tail(clb),
            "lv_vz",
            vty,
            "v.broadcast",
            [[sym("imm-type"), vty], [sym("imm-i"), 0]],
            fx
        )
        vb = xa_air_opt_loop_emit(
            tail(vz),
            "lv_vb",
            vty,
            "v.broadcast",
            [[sym("imm-type"), vty], [sym("imm-i"), 32768]],
            fx
        )
        vg = (
            xa_air_opt_loop_emit(
                tail(vb),
                "lv_vg",
                vty,
                "v.broadcast",
                [[sym("imm-type"), vty], [sym("imm-i"), 1073741824]],
                fx
            )
            if al_truthy(dot_p)
            else cons(None, tail(vb))
        )
        cs = cons(head(clb), cons(head(cla), pr[0]))
        all = xa_air_opt_loop_all(cs, tail(vg), fx)
        tk0 = tail(all)[1]
        vb_nm = xa_air_opt_loop_fresh_blk(lp[5], "_vb", 0, fx[1], tk0)
        ve_nm = xa_air_opt_loop_fresh_blk(lp[5], "_ve", 0, fx[1], map_put(tk0, vb_nm, True))
        tk1 = map_put(map_put(tk0, vb_nm, True), ve_nm, True)
        va_n = xa_air_opt_licm_fresh("lv_va", "_", 0, fx[2], tk1)
        vo_n = xa_air_opt_licm_fresh("lv_vo", "_", 0, fx[2], map_put(tk1, va_n, True))
        vr_n = (
            xa_air_opt_licm_fresh("lv_vr", "_", 0, fx[2], map_put(map_put(tk1, va_n, True), vo_n, True))
            if al_truthy(dot_p)
            else None
        )
        eps = ([[va_n, vty], [vo_n, vty], [vr_n, vty]] if al_truthy(dot_p) else [[va_n, vty], [vo_n, vty]])
        tk2 = (
            map_put(map_put(map_put(tk1, va_n, True), vo_n, True), vr_n, True)
            if al_truthy(dot_p)
            else map_put(map_put(tk1, va_n, True), vo_n, True)
        )
        vh = xa_air_opt_lv_mk_vhdr(lp, iv, fx, pr[1], eps, vb_nm, ve_nm, tk2)
        vbody = xa_air_opt_lv_i32_sd_body(vb_nm, nth(1, vh), nth(2, vh), nth(3, vh), nth(4, vh), head(msa), head(msb), cons(head(vb), head(vg)), iv, dot_p, fx, nth(5, vh))
        dps = xa_air_opt_loop_param_vars(dk[1], None)
        vexit = xa_air_opt_lv_i32_sd_exit(ve_nm, lp, dps, spec, fx, tail(vbody))
        init_e = ([head(vz), head(vz), head(vz)] if al_truthy(dot_p) else [head(vz), head(vz)])
        dterm = xa_air_mk_term(
            "br",
            [head(all), [sym("blk-ref"), nth(1, vh), append(dps, init_e)], [sym("blk-ref"), lp[5], dps]],
            None,
            None
        )
        dblk = xa_air_opt_loop_disp_blk(dk, tail(all), dterm)
        return cons(
            xa_air_opt_loop_assemble(fn, fx, lp, {}, [dblk, nth(0, vh), head(vbody), vexit], dk[0]),
            nth(1, vh)
        )

# Builds the 4-wide `v4i32` sum/dot body block with overflow and range tracking.
def xa_air_opt_lv_i32_sd_body(vb_nm, vh_nm, hvars, evars, xv, msa, msb, vk, iv, dot_p, fx, taken):
    vty = [sym("vec"), "i32", 4]
    v32k = head(vk)
    ms0 = xa_air_opt_loop_ms(taken)
    off = xa_air_opt_lv_byte_off(xv, iv, 4, 11, ms0, fx)
    la = xa_air_opt_loop_emit(
        tail(off),
        "lv_la",
        vty,
        "v.load",
        [[sym("imm-type"), vty], msa, head(off)],
        fx
    )
    step = (
        (
            lambda lb:
                (
                    lambda pr:
                        (
                            lambda rn:
                                (
                                    lambda va2:
                                        (
                                            lambda ag:
                                                (
                                                    lambda vo2:
                                                        [[head(va2), head(vo2), head(rn)], tail(vo2)]
                                                )(xa_air_opt_loop_emit(tail(ag), "lv_vo", vty, "v.or", [nth(1, evars), head(ag)], fx))
                                        )(xa_air_opt_loop_emit(tail(va2), "lv_ag", vty, "v.add", [nth(0, evars), tail(vk)], fx))
                                )(xa_air_opt_loop_emit(tail(rn), "lv_va", vty, "v.add", [nth(0, evars), head(pr)], fx))
                        )(xa_air_opt_lv_map_ovf_step(sym("mul"), nth(2, evars), head(la), head(lb), head(pr), v32k, vty, tail(pr), fx))
                )(xa_air_opt_loop_emit(tail(lb), "lv_pr", vty, "v.mul", [head(la), head(lb)], fx))
        )(xa_air_opt_loop_emit(tail(la), "lv_lb", vty, "v.load", [[sym("imm-type"), vty], msb, head(off)], fx))
        if al_truthy(dot_p)
        else (
            lambda va2:
                (
                    lambda b0:
                        (
                            lambda vo2:
                                [[head(va2), head(vo2)], tail(vo2)]
                        )(xa_air_opt_loop_emit(tail(b0), "lv_vo", vty, "v.or", [nth(1, evars), head(b0)], fx))
                )(xa_air_opt_loop_emit(tail(va2), "lv_b0", vty, "v.add", [head(la), v32k], fx))
        )(xa_air_opt_loop_emit(tail(la), "lv_va", vty, "v.add", [nth(0, evars), head(la)], fx))
    )
    in_ = xa_air_opt_lv_step_iv(xv, iv, 4, nth(1, step), fx)
    args1 = xa_air_opt_lv_set_nth(hvars, iv[0], head(in_), 0, None)
    blk = xa_air_mk_blk(
        -1,
        vb_nm,
        None,
        xa_air_list_to_vec(reverse(tail(in_)[0])),
        xa_air_opt_loop_jump([sym("blk-ref"), vh_nm, append(args1, nth(0, step))]),
        None
    )
    return cons(blk, tail(in_)[1])

# Adds an untagged `i64` horizontal sum `sm` into raw or tagged-fixnum accumulator `av`.
def xa_air_opt_lv_add_acc(sm, av, aval, ms, fx):
    if al_truthy(aval):
        r8 = xa_air_opt_loop_emit(ms, "lv_r8", "i64", "l.shl", [sm, [sym("imm-i"), 3]], fx)
        ab = xa_air_opt_loop_emit(tail(r8), "lv_ab", "i64", "l.val.bits", [av], fx)
        ac = xa_air_opt_loop_emit(tail(ab), "lv_ac", "i64", "l.add", [head(ab), head(r8)], fx)
        return xa_air_opt_loop_emit(tail(ac), "lv_af", "val", "l.fix.word", [head(ac)], fx)
    else:
        return xa_air_opt_loop_emit(ms, "lv_ac", "i64", "l.add", [av, sm], fx)

# Builds the `v4i32` sum/dot horizontal reduction + overflow/range check exit block.
def xa_air_opt_lv_i32_sd_exit(ve_nm, lp, dps, spec, fx, taken):
    vty = [sym("vec"), "i32", 4]
    dot_p = al_eq(spec[0], sym("dot"))
    hps = xa_air_blk_params(al_vec_ref(fx[0], lp[0]))
    r = xa_air_opt_loop_name_vals(hps, fx, {}, taken)
    eps0 = xa_air_opt_loop_ren_params(hps, head(r), None)
    hvs = xa_air_opt_loop_param_vars(eps0, None)
    va_n = xa_air_opt_licm_fresh("lv_ea", "_", 0, fx[2], tail(r))
    vo_n = xa_air_opt_licm_fresh("lv_eo", "_", 0, fx[2], map_put(tail(r), va_n, True))
    vr_n = (
        xa_air_opt_licm_fresh("lv_er", "_", 0, fx[2], map_put(map_put(tail(r), va_n, True), vo_n, True))
        if al_truthy(dot_p)
        else None
    )
    epx = ([[va_n, vty], [vo_n, vty], [vr_n, vty]] if al_truthy(dot_p) else [[va_n, vty], [vo_n, vty]])
    tk1 = (
        map_put(map_put(map_put(tail(r), va_n, True), vo_n, True), vr_n, True)
        if al_truthy(dot_p)
        else map_put(map_put(tail(r), va_n, True), vo_n, True)
    )
    ms0 = xa_air_opt_loop_ms(tk1)
    sm = xa_air_opt_lv_red4_i32([sym("var"), va_n], "l.add", ms0, fx)
    aidx = spec[3]
    av = nth(aidx, hvs)
    comb = xa_air_opt_lv_add_acc(head(sm), av, spec[4], tail(sm), fx)
    rem_args = xa_air_opt_lv_set_nth(hvs, aidx, head(comb), 0, None)
    oo = xa_air_opt_lv_red4_i32([sym("var"), vo_n], "l.or", tail(comb), fx)
    om = xa_air_opt_loop_emit(
        tail(oo),
        "lv_om",
        "i64",
        "l.and",
        [head(oo), [sym("imm-i"), (-2147483648 if al_truthy(dot_p) else -65536)]],
        fx
    )
    chk = (
        (
            lambda ro:
                (
                    lambda rm:
                        xa_air_opt_loop_emit(tail(rm), "lv_ob", "i64", "l.or", [head(om), head(rm)], fx)
                )(xa_air_opt_loop_emit(tail(ro), "lv_rm", "i64", "l.and", [head(ro), [sym("imm-i"), -65536]], fx))
        )(xa_air_opt_lv_red4_i32([sym("var"), vr_n], "l.or", tail(om), fx))
        if al_truthy(dot_p)
        else om
    )
    ok = xa_air_opt_loop_emit(tail(chk), "lv_ok", "b1", "l.eq", [head(chk), [sym("imm-i"), 0]], fx)
    return xa_air_mk_blk(
        -1,
        ve_nm,
        append(eps0, epx),
        xa_air_list_to_vec(reverse(tail(ok)[0])),
        xa_air_mk_term(
            "br",
            [head(ok), [sym("blk-ref"), lp[5], rem_args], [sym("blk-ref"), lp[5], dps]],
            None,
            None
        ),
        None
    )

# Classifies `(br (cmp c0 c1) (J t-arg) (J f-arg))` as `("v.min" . acc-first-p)` or `("v.max" . acc-first-p)`, or nil.
def xa_air_opt_lv_mm_dir(cop, c0, c1, x_cmp, a_cmp, t_is_x):
    lt_p = (al_equal(cop, "l.lt") or (al_equal(cop, "l.le") or al_equal(cop, "olt")))
    gt_p = (al_equal(cop, "l.gt") or (al_equal(cop, "l.ge") or al_equal(cop, "ogt")))
    if (al_truthy(t_is_x) and al_equal(c0, x_cmp) and al_equal(c1, a_cmp)):
        if al_truthy(lt_p):
            return cons("v.min", None)
        elif al_truthy(gt_p):
            return cons("v.max", None)
        else:
            return None
    elif (al_truthy(t_is_x) and al_equal(c0, a_cmp) and al_equal(c1, x_cmp)):
        if al_truthy(gt_p):
            return cons("v.min", None)
        elif al_truthy(lt_p):
            return cons("v.max", None)
        else:
            return None
    elif ((not al_truthy(t_is_x)) and al_equal(c0, a_cmp) and al_equal(c1, x_cmp)):
        if al_truthy(lt_p):
            return cons("v.min", True)
        elif al_truthy(gt_p):
            return cons("v.max", True)
        else:
            return None
    elif ((not al_truthy(t_is_x)) and al_equal(c0, x_cmp) and al_equal(c1, a_cmp)):
        if al_truthy(gt_p):
            return cons("v.min", True)
        elif al_truthy(lt_p):
            return cons("v.max", True)
        else:
            return None
    else:
        return None

# Extracts integer compare `(cop c0 c1 x-val t-is-x acc-idx aval pn)` from a `br` diamond or if-converted `l.select` latch.
def xa_air_opt_lv_int_mm_br(cblk, lp, iv, fx):
    blocks = fx[0]
    blkidx = fx[1]
    cterm = xa_air_blk_term(cblk)
    cargs = (None if (cterm is None) else xa_air_term_args(cterm))
    lbid = lp[3]
    lblk = al_vec_ref(blocks, lbid)
    lps = xa_air_blk_params(lblk)
    if ((not (cterm is None)) and al_equal(xa_air_opt_licm_opstr(xa_air_term_op(cterm)), "jump")):
        return xa_air_opt_lv_int_mm_sel(cblk, lp, iv, fx)
    elif (not ((not (cterm is None)) and
        al_equal(xa_air_opt_licm_opstr(xa_air_term_op(cterm)), "br") and
        al_num_eq(xa_list_len(cargs), 3) and
        al_num_eq(xa_list_len(lps), 1) and
        al_num_eq(al_len(xa_air_blk_insts(lblk)), 0) and
        al_equal(nth(1, nth(1, cargs)), xa_air_blk_name(lblk)) and
        al_equal(nth(1, nth(2, cargs)), xa_air_blk_name(lblk)) and
        al_num_eq(xa_list_len(nth(2, nth(1, cargs))), 1) and
        al_num_eq(xa_list_len(nth(2, nth(2, cargs))), 1))):
        return None
    else:
        cop = xa_air_opt_loop_def_op(nth(0, cargs), fx)
        ca = xa_air_opt_loop_def_args(nth(0, cargs), fx)
        ta = head(nth(2, nth(1, cargs)))
        fa = head(nth(2, nth(2, cargs)))
        hps = xa_air_blk_params(al_vec_ref(blocks, lp[0]))
        aidx = xa_air_opt_lv_find_latch_param(hps, 0, nth(0, head(lps)), lp)
        if ((aidx < 0) or
            al_num_eq(aidx, iv[0]) or
            (not al_num_eq(xa_list_len(ca), 2)) or
            (not al_truthy(xa_air_opt_lv_other_inv_p(hps, 0, iv[0], [aidx], lp, fx)))):
            return None
        else:
            p = nth(aidx, hps)
            pn = nth(0, p)
            aval = al_equal(nth(1, p), "val")
            t_is_a = al_equal(ta, [sym("var"), pn])
            f_is_a = al_equal(fa, [sym("var"), pn])
            if (not ((al_equal(nth(1, p), "i64") or
                    (al_truthy(aval) and al_truthy(xa_air_opt_loop_fix_param_p(pn, lp, fx)))) and
                ((al_truthy(t_is_a) and (not al_truthy(f_is_a))) or
                    (al_truthy(f_is_a) and (not al_truthy(t_is_a)))))):
                return None
            else:
                return [cop, nth(0, ca), nth(1, ca), (ta if al_truthy(f_is_a) else fa), f_is_a, aidx, aval, pn]

# Finds the header parameter index whose latch arg is `(var vn)`, or -1.
def xa_air_opt_lv_find_latch_param(hps, k: int, vn, lp):
    if (hps is None):
        return -1
    elif al_equal(nth(k, lp[6]), [sym("var"), vn]):
        return k
    else:
        return xa_air_opt_lv_find_latch_param(tail(hps), al_wrap((k + 1)), vn, lp)

# Recognizes an `i32-vec` or `i64-vec` `min`/`max` reduction (direct 2/3-block or `i64` `chk61` 3/4/6/7-block): returns
# `#(ety vop src aidx aval chk61)` or nil.
def xa_air_opt_lv_match_int_mm(lp, iv, fx):
    blocks = fx[0]
    blkidx = fx[1]
    bids = lp[2]
    nb = xa_list_len(bids)
    tbid = blkidx.get(nth(1, iv[6]))
    tblk = (al_vec_ref(blocks, tbid) if numberp(tbid) else None)
    dres = (
        (
            lambda b:
                (
                    None
                    if (b is None)
                    else (
                        lambda xv:
                            (
                                lambda aval:
                                    (
                                        lambda pn:
                                            (
                                                lambda xb:
                                                    (
                                                        lambda a_cmp:
                                                            (
                                                                lambda dir:
                                                                    (
                                                                        lambda s32:
                                                                            (
                                                                                lambda s64:
                                                                                    (["i32", head(dir), s32, nth(5, b), aval, None] if (not (s32 is None)) else (["i64", head(dir), s64, nth(5, b), aval, None] if (not (s64 is None)) else None))
                                                                            )((
                                                                                    None
                                                                                    if ((dir is None) or (not (s32 is None)))
                                                                                    else (
                                                                                        lambda el:
                                                                                            (None if (el is None) else xa_air_opt_lv_loadx_op(el, "i64", 8, 11, "i64-vec", lp, iv, fx))
                                                                                    )((
                                                                                            (
                                                                                                nth(0, xa_air_opt_loop_def_args(xb, fx))
                                                                                                if (al_equal(xa_air_opt_loop_def_op(xb, fx), "l.shl") and
                                                                                                    al_equal(nth(1, xa_air_opt_loop_def_args(xb, fx)), [sym("imm-i"), 3]))
                                                                                                else None
                                                                                            )
                                                                                            if al_truthy(aval)
                                                                                            else xb
                                                                                        ))
                                                                                ))
                                                                    )((None if (dir is None) else xa_air_opt_lv_i32_load(xb, aval, lp, iv, fx)))
                                                            )((
                                                                    None
                                                                    if ((xb is None) or (a_cmp is None))
                                                                    else xa_air_opt_lv_mm_dir(nth(0, b), nth(1, b), nth(2, b), xb, a_cmp, nth(4, b))
                                                                ))
                                                    )((nth(1, b) if al_truthy(xa_air_opt_loop_x_p(nth(1, b), pn, aval, fx)) else (nth(2, b) if al_truthy(xa_air_opt_loop_x_p(nth(2, b), pn, aval, fx)) else None)))
                                            )((
                                                    (
                                                        head(xa_air_opt_loop_def_args(xv, fx))
                                                        if al_equal(xa_air_opt_loop_def_op(xv, fx), "l.fix.word")
                                                        else None
                                                    )
                                                    if al_truthy(aval)
                                                    else xv
                                                ))
                                    )(nth(7, b))
                            )(nth(6, b))
                    )(nth(3, b))
                )
        )(xa_air_opt_lv_int_mm_br(tblk, lp, iv, fx))
        if ((al_num_eq(nb, 2) or al_num_eq(nb, 3)) and
            (not (tblk is None)) and
            al_truthy(xa_air_opt_lv_pure_blk_p(tblk)) and
            al_eq(al_bool(al_num_eq(nb, 2)), al_bool(al_num_eq(tbid, lp[3]))) and
            al_equal(xa_air_opt_lv_mem_counts(xa_air_blk_insts(tblk), 0, al_len(xa_air_blk_insts(tblk)), 0, 0), cons(1, 0)))
        else None
    )
    if (not (dres is None)):
        return dres
    elif ((al_num_eq(nb, 3) or al_num_eq(nb, 4) or al_num_eq(nb, 6) or al_num_eq(nb, 7)) and
        (not (tblk is None)) and
        al_truthy(xa_air_opt_lv_noncold_pure_p(bids, blocks)) and
        al_equal(xa_air_opt_lv_mem_counts(xa_air_blk_insts(tblk), 0, al_len(xa_air_blk_insts(tblk)), 0, 0), cons(1, 0))):
        return xa_air_opt_lv_match_i64_mm_chk61(tblk, lp, iv, fx)
    else:
        return None

# Recognizes the 6/7-block (or 3/4-block direct-trap) user-level `i64-vec-ref` `min`/`max` reduction with 61-bit fixnum check.
def xa_air_opt_lv_match_i64_mm_chk61(tblk, lp, iv, fx):
    blocks = fx[0]
    blkidx = fx[1]
    nb = xa_list_len(lp[2])
    tterm = xa_air_blk_term(tblk)
    br61 = (
        xa_air_opt_lv_chk61_branch(xa_air_term_args(tterm), lp, iv, fx)
        if ((not (tterm is None)) and al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tterm)), "br"))
        else None
    )
    if (br61 is None):
        return None
    else:
        src = nth(0, br61)
        sh_op = nth(1, br61)
        okb = nth(2, br61)
        slb = nth(3, br61)
        if (not ((not (src is None)) and
            numberp(okb) and
            numberp(slb) and
            al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_vec_ref(blocks, slb)), "cold")))):
            return None
        elif ((al_num_eq(nb, 3) or al_num_eq(nb, 4)) and
            al_eq(al_bool(al_num_eq(nb, 3)), al_bool(al_num_eq(okb, lp[3]))) and
            al_truthy(xa_air_opt_lv_trap_blk_p(slb, blocks))):
            b = xa_air_opt_lv_int_mm_br(al_vec_ref(blocks, okb), lp, iv, fx)
            if ((b is None) or
                (not al_truthy(nth(6, b))) or
                (not (al_equal(xa_air_opt_loop_def_op(nth(3, b), fx), "l.fix.word") and
                    al_equal(xa_air_opt_loop_def_args(nth(3, b), fx), [sh_op])))):
                return None
            else:
                a_cmp = (nth(1, b) if al_truthy(xa_air_opt_loop_x_p(nth(1, b), nth(7, b), True, fx)) else (nth(2, b) if al_truthy(xa_air_opt_loop_x_p(nth(2, b), nth(7, b), True, fx)) else None))
                dir = (
                    None
                    if (a_cmp is None)
                    else xa_air_opt_lv_mm_dir(nth(0, b), nth(1, b), nth(2, b), sh_op, a_cmp, nth(4, b))
                )
                if (dir is None):
                    return None
                else:
                    return ["i64", head(dir), src, nth(5, b), True, True]
        elif (not (al_num_eq(nb, 6) or al_num_eq(nb, 7))):
            return None
        else:
            okt = xa_air_blk_term(al_vec_ref(blocks, okb))
            ok_ref = (
                head(xa_air_term_args(okt))
                if ((not (okt is None)) and al_equal(xa_air_opt_licm_opstr(xa_air_term_op(okt)), "jump"))
                else None
            )
            ok_arg = (
                head(nth(2, ok_ref))
                if ((not (ok_ref is None)) and al_num_eq(xa_list_len(nth(2, ok_ref)), 1))
                else None
            )
            ok_box = (
                al_bool((not (ok_arg is None))) and
                (
                    al_equal(xa_air_opt_loop_def_op(ok_arg, fx), "l.fix.word") and
                    al_equal(xa_air_opt_loop_def_args(ok_arg, fx), [sh_op])
                )
            )
            jbid = (blkidx.get(nth(1, ok_ref)) if al_truthy(ok_box) else None)
            jblk = (al_vec_ref(blocks, jbid) if numberp(jbid) else None)
            jps = (None if (jblk is None) else xa_air_blk_params(jblk))
            jterm = (None if (jblk is None) else xa_air_blk_term(jblk))
            jargs = (None if (jterm is None) else xa_air_term_args(jterm))
            cbid = (
                blkidx.get(nth(1, nth(1, jargs)))
                if ((not (jblk is None)) and
                    al_num_eq(xa_list_len(jps), 1) and
                    (not (jterm is None)) and
                    al_equal(xa_air_opt_licm_opstr(xa_air_term_op(jterm)), "br") and
                    al_truthy(xa_air_opt_lv_trap_blk_p(blkidx.get(nth(1, nth(2, jargs))), blocks)))
                else None
            )
            rvar = (
                xa_air_opt_lv_find_val_bits(xa_air_blk_insts(jblk), 0, al_len(xa_air_blk_insts(jblk)), nth(0, head(jps)))
                if (numberp(cbid) and al_eq(al_bool(al_num_eq(nb, 6)), al_bool(al_num_eq(cbid, lp[3]))))
                else None
            )
            if ((rvar is None) or (not al_truthy(xa_air_opt_lv_fix_tag_cond_p(nth(0, jargs), rvar, fx)))):
                return None
            else:
                b = xa_air_opt_lv_int_mm_br(al_vec_ref(blocks, cbid), lp, iv, fx)
                if ((b is None) or
                    (not al_truthy(nth(6, b))) or
                    (not al_equal(nth(3, b), [sym("var"), nth(0, head(jps))]))):
                    return None
                else:
                    a_cmp = (nth(1, b) if al_truthy(xa_air_opt_loop_x_p(nth(1, b), nth(7, b), True, fx)) else (nth(2, b) if al_truthy(xa_air_opt_loop_x_p(nth(2, b), nth(7, b), True, fx)) else None))
                    dir = (
                        None
                        if (a_cmp is None)
                        else xa_air_opt_lv_mm_dir(nth(0, b), nth(1, b), nth(2, b), rvar, a_cmp, nth(4, b))
                    )
                    if (dir is None):
                        return None
                    else:
                        return ["i64", head(dir), src, nth(5, b), True, True]

# Emits the 4-wide `v4i32` or 2-wide `v2i64` `min`/`max` reduction loop: returns `(new-fn . vhdr-name)` or nil.
def xa_air_opt_lv_emit_int_mm(fn, fx, lp, iv, spec):
    ety = spec[0]
    vop = spec[1]
    i32_p = al_equal(ety, "i32")
    lanes = (4 if al_truthy(i32_p) else 2)
    vty = [sym("vec"), ety, lanes]
    chk61 = spec[5]
    dk = xa_air_opt_loop_disp(lp, fx, {})
    am = dk[2]
    pr = xa_air_opt_lv_pre_range(lp, iv, fx, dk, lanes)
    msrc = (None if (pr is None) else xa_air_opt_loop_mat(spec[2], lp, fx, am, pr[4], 0))
    if (msrc is None):
        return None
    else:
        cl = xa_air_opt_lv_chk_len(head(msrc), 3, pr[3], tail(msrc), fx)
        dps = xa_air_opt_loop_param_vars(dk[1], None)
        va0 = (
            xa_air_opt_loop_emit(
                tail(cl),
                "lv_vi",
                vty,
                "v.broadcast",
                [[sym("imm-type"), vty], [sym("imm-i"), (2147483647 if al_equal(vop, "v.min") else -2147483648)]],
                fx
            )
            if al_truthy(i32_p)
            else (
                lambda a0:
                    (
                        lambda au:
                            xa_air_opt_loop_emit(tail(au), "lv_vi", vty, "v.broadcast", [[sym("imm-type"), vty], head(au)], fx)
                    )((
                            (
                                lambda ab:
                                    xa_air_opt_loop_emit(tail(ab), "lv_au", "i64", "l.sar", [head(ab), [sym("imm-i"), 3]], fx)
                            )(xa_air_opt_loop_emit(tail(cl), "lv_ab", "i64", "l.val.bits", [a0], fx))
                            if al_truthy(spec[4])
                            else cons(a0, tail(cl))
                        ))
            )(nth(spec[3], dps))
        )
        vb = (
            xa_air_opt_loop_emit(
                tail(va0),
                "lv_vb",
                vty,
                "v.broadcast",
                [[sym("imm-type"), vty], [sym("imm-i"), 1152921504606846976]],
                fx
            )
            if al_truthy(chk61)
            else cons(None, tail(va0))
        )
        vz = (
            xa_air_opt_loop_emit(
                tail(vb),
                "lv_vz",
                vty,
                "v.broadcast",
                [[sym("imm-type"), vty], [sym("imm-i"), 0]],
                fx
            )
            if al_truthy(chk61)
            else cons(None, tail(vb))
        )
        all = xa_air_opt_loop_all(cons(head(cl), pr[0]), tail(vz), fx)
        tk0 = tail(all)[1]
        vb_nm = xa_air_opt_loop_fresh_blk(lp[5], "_vb", 0, fx[1], tk0)
        ve_nm = xa_air_opt_loop_fresh_blk(lp[5], "_ve", 0, fx[1], map_put(tk0, vb_nm, True))
        tk1 = map_put(map_put(tk0, vb_nm, True), ve_nm, True)
        va_n = xa_air_opt_licm_fresh("lv_va", "_", 0, fx[2], tk1)
        vo_n = (
            xa_air_opt_licm_fresh("lv_vo", "_", 0, fx[2], map_put(tk1, va_n, True))
            if al_truthy(chk61)
            else None
        )
        eps = ([[va_n, vty], [vo_n, vty]] if al_truthy(chk61) else [[va_n, vty]])
        tk2 = (
            map_put(map_put(tk1, va_n, True), vo_n, True)
            if al_truthy(chk61)
            else map_put(tk1, va_n, True)
        )
        vh = xa_air_opt_lv_mk_vhdr(lp, iv, fx, pr[1], eps, vb_nm, ve_nm, tk2)
        vbody = xa_air_opt_lv_int_mm_body(vb_nm, nth(1, vh), nth(2, vh), nth(3, vh), nth(4, vh), head(msrc), head(vb), iv, spec, vty, lanes, fx, nth(5, vh))
        vexit = xa_air_opt_lv_int_mm_exit(ve_nm, lp, dps, spec, vty, fx, tail(vbody))
        init_e = ([head(va0), head(vz)] if al_truthy(chk61) else [head(va0)])
        dterm = xa_air_mk_term(
            "br",
            [head(all), [sym("blk-ref"), nth(1, vh), append(dps, init_e)], [sym("blk-ref"), lp[5], dps]],
            None,
            None
        )
        dblk = xa_air_opt_loop_disp_blk(dk, tail(all), dterm)
        return cons(
            xa_air_opt_loop_assemble(fn, fx, lp, {}, [dblk, nth(0, vh), head(vbody), vexit], dk[0]),
            nth(1, vh)
        )

# Builds the `i32`/`i64` `min`/`max` reduction loop body: returns `(blk . taken)`.
def xa_air_opt_lv_int_mm_body(vb_nm, vh_nm, hvars, evars, xv, msrc, vbias, iv, spec, vty, lanes: int, fx, taken):
    sc = (4 if al_num_eq(lanes, 4) else 8)
    ms0 = xa_air_opt_loop_ms(taken)
    off = xa_air_opt_lv_byte_off(xv, iv, sc, 11, ms0, fx)
    ld = xa_air_opt_loop_emit(
        tail(off),
        "lv_ld",
        vty,
        "v.load",
        [[sym("imm-type"), vty], msrc, head(off)],
        fx
    )
    va2 = xa_air_opt_loop_emit(tail(ld), "lv_va", vty, spec[1], [nth(0, evars), head(ld)], fx)
    vo2 = (
        (
            lambda bt:
                xa_air_opt_loop_emit(tail(bt), "lv_vo", vty, "v.or", [nth(1, evars), head(bt)], fx)
        )(xa_air_opt_loop_emit(tail(va2), "lv_bt", vty, "v.add", [head(ld), vbias], fx))
        if al_truthy(spec[5])
        else cons(None, tail(va2))
    )
    in_ = xa_air_opt_lv_step_iv(xv, iv, lanes, tail(vo2), fx)
    args1 = xa_air_opt_lv_set_nth(hvars, iv[0], head(in_), 0, None)
    eargs = ([head(va2), head(vo2)] if al_truthy(spec[5]) else [head(va2)])
    blk = xa_air_mk_blk(
        -1,
        vb_nm,
        None,
        xa_air_list_to_vec(reverse(tail(in_)[0])),
        xa_air_opt_loop_jump([sym("blk-ref"), vh_nm, append(args1, eargs)]),
        None
    )
    return cons(blk, tail(in_)[1])

# Emits scalar `i64` min/max of `a` and `b` via `l.lt`/`l.gt` + `l.select`: returns `(res . state)`.
def xa_air_opt_lv_sc_imm(min_p, a, b, ms, fx):
    c = xa_air_opt_loop_emit(ms, "lv_mc", "b1", ("l.lt" if al_truthy(min_p) else "l.gt"), [a, b], fx)
    return xa_air_opt_loop_emit(tail(c), "lv_ms", "i64", "l.select", [head(c), a, b], fx)

# Builds the `i32`/`i64` `min`/`max` horizontal reduction + optional `chk61` exit block.
def xa_air_opt_lv_int_mm_exit(ve_nm, lp, dps, spec, vty, fx, taken):
    i32_p = al_equal(spec[0], "i32")
    min_p = al_equal(spec[1], "v.min")
    chk61 = spec[5]
    hps = xa_air_blk_params(al_vec_ref(fx[0], lp[0]))
    r = xa_air_opt_loop_name_vals(hps, fx, {}, taken)
    eps0 = xa_air_opt_loop_ren_params(hps, head(r), None)
    hvs = xa_air_opt_loop_param_vars(eps0, None)
    va_n = xa_air_opt_licm_fresh("lv_ea", "_", 0, fx[2], tail(r))
    tk1 = map_put(tail(r), va_n, True)
    vo_n = (xa_air_opt_licm_fresh("lv_eo", "_", 0, fx[2], tk1) if al_truthy(chk61) else None)
    epx = ([[va_n, vty], [vo_n, vty]] if al_truthy(chk61) else [[va_n, vty]])
    ms0 = xa_air_opt_loop_ms((map_put(tk1, vo_n, True) if al_truthy(chk61) else tk1))
    e0 = (
        xa_air_opt_lv_ext_i32([sym("var"), va_n], 0, ms0, fx)
        if al_truthy(i32_p)
        else xa_air_opt_loop_emit(
            ms0,
            "lv_e0",
            "i64",
            "v.extract",
            [[sym("imm-type"), "i64"], [sym("var"), va_n], [sym("imm-i"), 0]],
            fx
        )
    )
    e1 = (
        xa_air_opt_lv_ext_i32([sym("var"), va_n], 1, tail(e0), fx)
        if al_truthy(i32_p)
        else xa_air_opt_loop_emit(
            tail(e0),
            "lv_e1",
            "i64",
            "v.extract",
            [[sym("imm-type"), "i64"], [sym("var"), va_n], [sym("imm-i"), 1]],
            fx
        )
    )
    r01 = xa_air_opt_lv_sc_imm(min_p, head(e0), head(e1), tail(e1), fx)
    rd = (
        (
            lambda e2:
                (
                    lambda e3:
                        (
                            lambda r23:
                                xa_air_opt_lv_sc_imm(min_p, head(r01), head(r23), tail(r23), fx)
                        )(xa_air_opt_lv_sc_imm(min_p, head(e2), head(e3), tail(e3), fx))
                )(xa_air_opt_lv_ext_i32([sym("var"), va_n], 3, tail(e2), fx))
        )(xa_air_opt_lv_ext_i32([sym("var"), va_n], 2, tail(r01), fx))
        if al_truthy(i32_p)
        else r01
    )
    aidx = spec[3]
    av = nth(aidx, hvs)
    comb = (
        (
            lambda r8:
                (
                    lambda ab:
                        (
                            lambda ac:
                                xa_air_opt_loop_emit(tail(ac), "lv_af", "val", "l.fix.word", [head(ac)], fx)
                        )(xa_air_opt_lv_sc_imm(min_p, head(r8), head(ab), tail(ab), fx))
                )(xa_air_opt_loop_emit(tail(r8), "lv_ab", "i64", "l.val.bits", [av], fx))
        )(xa_air_opt_loop_emit(tail(rd), "lv_r8", "i64", "l.shl", [head(rd), [sym("imm-i"), 3]], fx))
        if al_truthy(spec[4])
        else xa_air_opt_lv_sc_imm(min_p, head(rd), av, tail(rd), fx)
    )
    rem_args = xa_air_opt_lv_set_nth(hvs, aidx, head(comb), 0, None)
    if (not al_truthy(chk61)):
        return xa_air_mk_blk(
            -1,
            ve_nm,
            append(eps0, epx),
            xa_air_list_to_vec(reverse(tail(comb)[0])),
            xa_air_opt_loop_jump([sym("blk-ref"), lp[5], rem_args]),
            None
        )
    else:
        o0 = xa_air_opt_loop_emit(
            tail(comb),
            "lv_o0",
            "i64",
            "v.extract",
            [[sym("imm-type"), "i64"], [sym("var"), vo_n], [sym("imm-i"), 0]],
            fx
        )
        o1 = xa_air_opt_loop_emit(
            tail(o0),
            "lv_o1",
            "i64",
            "v.extract",
            [[sym("imm-type"), "i64"], [sym("var"), vo_n], [sym("imm-i"), 1]],
            fx
        )
        oo = xa_air_opt_loop_emit(tail(o1), "lv_oo", "i64", "l.or", [head(o0), head(o1)], fx)
        om = xa_air_opt_loop_emit(
            tail(oo),
            "lv_om",
            "i64",
            "l.and",
            [head(oo), [sym("imm-i"), -2305843009213693952]],
            fx
        )
        ok = xa_air_opt_loop_emit(tail(om), "lv_ok", "b1", "l.eq", [head(om), [sym("imm-i"), 0]], fx)
        return xa_air_mk_blk(
            -1,
            ve_nm,
            append(eps0, epx),
            xa_air_list_to_vec(reverse(tail(ok)[0])),
            xa_air_mk_term(
                "br",
                [head(ok), [sym("blk-ref"), lp[5], rem_args], [sym("blk-ref"), lp[5], dps]],
                None,
                None
            ),
            None
        )

# Match one element-first `f64`/`f32` `min`/`max` op on `(var pn)`: `(list vop xop)` for `l.fmin`/`l.fmax` or `l.select`.
# local
def xa_air_opt_lv_fmm2_op(la, pn, fx):
    op = xa_air_opt_loop_def_op(la, fx)
    args = xa_air_opt_loop_def_args(la, fx)
    av = [sym("var"), pn]
    if ((al_equal(op, "l.fmin") or al_equal(op, "l.fmax")) and
        al_num_eq(xa_list_len(args), 2) and
        al_equal(nth(1, args), av)):
        return [("v.min" if al_equal(op, "l.fmin") else "v.max"), nth(0, args)]
    elif (al_equal(op, "l.select") and
        al_num_eq(xa_list_len(args), 3) and
        al_equal(xa_air_opt_loop_def_op(nth(0, args), fx), "l.fcmp")):
        fa = xa_air_opt_loop_def_args(nth(0, args), fx)
        cc = (
            str(nth(1, nth(0, fa)))
            if (al_num_eq(xa_list_len(fa), 3) and
                pairp(nth(0, fa)) and
                al_eq(head(nth(0, fa)), sym("imm-sym")))
            else None
        )
        t_is_a = al_equal(nth(1, args), av)
        f_is_a = al_equal(nth(2, args), av)
        xop = (nth(1, args) if (al_truthy(f_is_a) and (not al_truthy(t_is_a))) else (nth(2, args) if (al_truthy(t_is_a) and (not al_truthy(f_is_a))) else None))
        dir = (
            xa_air_opt_lv_mm_dir(cc, nth(1, fa), nth(2, fa), xop, av, f_is_a)
            if ((al_equal(cc, "olt") or al_equal(cc, "ogt")) and (not (xop is None)))
            else None
        )
        if ((not (dir is None)) and (not al_truthy(tail(dir)))):
            return [head(dir), xop]
        else:
            return None
    else:
        return None

# Match `(l.loadx (type f64) base idx sc 11|19)` at lane `delta` (0 or 1) for unit-stride or 2x-unrolled `min`/`max`.
# local
def xa_air_opt_lv_fmm2_ld(xop, delta: int, lp, iv, fx):
    ins = (xa_air_opt_loop_def(nth(1, xop), fx) if al_truthy(xa_air_opt_licm_var_p(xop)) else None)
    as_ = (
        xa_air_inst_args(ins)
        if ((not (ins is None)) and al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.loadx"))
        else None
    )
    pval = iv[2]
    unit = (8 if al_truthy(pval) else 1)
    sc = (xa_air_opt_loop_imm(nth(3, as_)) if al_num_eq(xa_list_len(as_), 5) else None)
    disp = (xa_air_opt_loop_imm(nth(4, as_)) if al_num_eq(xa_list_len(as_), 5) else None)
    idx = (nth(2, as_) if al_num_eq(xa_list_len(as_), 5) else None)
    idx_ok = ((xa_air_opt_lv_idx_ok_p(idx, sc, 8, iv, fx) if al_equal(disp, 11) else None) if al_num_eq(delta, 0) else (True if (al_equal(disp, 19) and al_truthy(xa_air_opt_lv_idx_ok_p(idx, sc, 8, iv, fx))) else ((
        lambda ia:
            (
                al_or(
                    (
                        xa_air_opt_lv_idx_ok_p(nth(0, ia), sc, 8, iv, fx)
                        if al_equal(xa_air_opt_loop_imm(nth(1, ia)), unit)
                        else None
                    ),
                    lambda: (
                        xa_air_opt_lv_idx_ok_p(nth(1, ia), sc, 8, iv, fx)
                        if al_equal(xa_air_opt_loop_imm(nth(0, ia)), unit)
                        else None
                    )
                )
                if al_num_eq(xa_list_len(ia), 2)
                else None
            )
    )(xa_air_opt_loop_def_args(idx, fx)) if (al_equal(disp, 11) and
        al_equal(sc, (1 if al_truthy(pval) else 8)) and
        al_equal(xa_air_opt_loop_def_op(idx, fx), "l.add")) else None)))
    if (al_truthy(idx_ok) and
        pairp(nth(0, as_)) and
        al_eq(head(nth(0, as_)), sym("imm-type")) and
        al_equal(str(nth(1, nth(0, as_))), "f64") and
        al_truthy(xa_air_opt_licm_var_p(nth(1, as_))) and
        al_truthy(xa_air_opt_loop_kind_p(xa_air_opt_licm_facts_of(nth(1, nth(1, as_)), fx[2]), "f64-vec")) and
        al_truthy(xa_air_opt_loop_inv_p(nth(1, as_), lp, fx))):
        return nth(1, as_)
    else:
        return None

# Match 2x-unrolled same-acc `min(x[i+1], min(x[i], acc))` (or `max`) returning `(list "f64" vop src)` or nil.
# local
def xa_air_opt_lv_fmm2_s2(la, pn, lp, iv, fx):
    op = xa_air_opt_loop_def_op(la, fx)
    args = xa_air_opt_loop_def_args(la, fx)
    vop = ("v.min" if al_equal(op, "l.fmin") else ("v.max" if al_equal(op, "l.fmax") else None))
    s1 = (
        xa_air_opt_lv_fmm2_ld(nth(0, args), 1, lp, iv, fx)
        if ((not (vop is None)) and al_num_eq(xa_list_len(args), 2))
        else None
    )
    m0 = (None if (s1 is None) else xa_air_opt_lv_fmm2_op(nth(1, args), pn, fx))
    s0 = (
        xa_air_opt_lv_fmm2_ld(nth(1, m0), 0, lp, iv, fx)
        if ((not (m0 is None)) and al_equal(head(m0), vop))
        else None
    )
    if ((not (s0 is None)) and al_equal(s0, s1)):
        return ["f64", vop, s0]
    else:
        return None

# Scan 2-block header params for 1..4 element-first `f64`/`f32` `min`/`max` accumulators (and proven caches): spec or nil.
# local
def xa_air_opt_lv_find_fmm2_all(hps, k: int, step2_p, cmap, lp, iv, fx, ety, items, cidxs):
    if (hps is None):
        if (pairp(items) and
            (xa_list_len(items) <= 4) and
            al_truthy(xa_air_opt_lv_fmm_cidxs_ok_p(cidxs, items))):
            return [
                ety,
                reverse(items),
                reverse(cidxs),
                (1 if al_truthy(step2_p) else (4 if al_equal(ety, "f32") else 2))
            ]
        else:
            return None
    else:
        p = head(hps)
        pn = nth(0, p)
        la = nth(k, lp[6])
        if (al_num_eq(k, iv[0]) or al_equal(la, [sym("var"), pn])):
            return xa_air_opt_lv_find_fmm2_all(tail(hps), al_wrap((k + 1)), step2_p, cmap, lp, iv, fx, ety, items, cidxs)
        elif ((k in cmap) and al_truthy(xa_air_opt_lv_fmm_cache_la_ok_p(la, pn, cmap.get(k), lp, fx))):
            return xa_air_opt_lv_find_fmm2_all(tail(hps), al_wrap((k + 1)), step2_p, cmap, lp, iv, fx, ety, items, cons(cons(k, cmap.get(k)), cidxs))
        elif (not al_equal(nth(1, p), "f64")):
            return None
        elif al_truthy(step2_p):
            m2 = xa_air_opt_lv_fmm2_s2(la, pn, lp, iv, fx)
            if ((m2 is None) or ((not (ety is None)) and (not al_equal(ety, "f64")))):
                return None
            else:
                return xa_air_opt_lv_find_fmm2_all(tail(hps), al_wrap((k + 1)), step2_p, cmap, lp, iv, fx, "f64", cons([nth(1, m2), nth(2, m2), k], items), cidxs)
        else:
            m1 = xa_air_opt_lv_fmm2_op(la, pn, fx)
            s64 = (
                None
                if (m1 is None)
                else xa_air_opt_lv_loadx_op(nth(1, m1), "f64", 8, 11, "f64-vec", lp, iv, fx)
            )
            s32 = (
                None
                if ((m1 is None) or (not (s64 is None)))
                else xa_air_opt_lv_f32_load(nth(1, m1), lp, iv, fx)
            )
            nt = ("f64" if (not (s64 is None)) else ("f32" if (not (s32 is None)) else None))
            src = (s64 if (not (s64 is None)) else s32)
            if ((nt is None) or ((not (ety is None)) and (not al_equal(ety, nt)))):
                return None
            else:
                return xa_air_opt_lv_find_fmm2_all(tail(hps), al_wrap((k + 1)), step2_p, cmap, lp, iv, fx, nt, cons([head(m1), src, k], items), cidxs)

# Recognizes 1..4 element-first `f64-vec`/`f32-vec` `min`/`max` reductions (2-block `l.fmin`/`l.fmax`/`l.select`,
# including 2x-unrolled `step=2` and multi-value `(values lo hi ...)`, or 3-block `br l.fcmp`): `#(ety items cidxs step-k)`.
def xa_air_opt_lv_match_flt_mm(lp, iv, fx):
    blocks = fx[0]
    blkidx = fx[1]
    bids = lp[2]
    nb = xa_list_len(bids)
    unit = (8 if al_truthy(iv[2]) else 1)
    step2_p = al_bool(al_num_eq(iv[5], al_wrap((2 * unit))))
    tbid = blkidx.get(nth(1, iv[6]))
    tblk = (al_vec_ref(blocks, tbid) if numberp(tbid) else None)
    mc = (
        xa_air_opt_lv_mem_counts(xa_air_blk_insts(tblk), 0, al_len(xa_air_blk_insts(tblk)), 0, 0)
        if ((not (tblk is None)) and al_truthy(xa_air_opt_lv_pure_blk_p(tblk)))
        else None
    )
    if (not ((al_num_eq(nb, 2) or (al_num_eq(nb, 3) and (not al_truthy(step2_p)))) and
        pairp(mc) and
        (head(mc) >= 1) and
        al_num_eq(tail(mc), 0))):
        return None
    elif al_num_eq(nb, 2):
        if (head(mc) > 4):
            return None
        else:
            hps = xa_air_blk_params(al_vec_ref(blocks, lp[0]))
            cmap = xa_air_opt_lv_mv_cache_map(lp, iv, fx)
            return xa_air_opt_lv_find_fmm2_all(hps, 0, step2_p, cmap, lp, iv, fx, None, None, None)
    elif al_num_eq(head(mc), 1):
        return xa_air_opt_lv_match_flt_mm_3b(tblk, lp, iv, fx)
    else:
        return None

# Matches a 3-block element-first `br (l.fcmp olt/ogt ...)` float reduction loop; a second latch value `cidx` is
# accepted only as the proven boxed-`f64` cache of the accumulator (xa-air-opt-lv-fmm-cache-p), never as an argmin
# index, flag or other loop-carried value the vector exit would clobber.
def xa_air_opt_lv_match_flt_mm_3b(tblk, lp, iv, fx):
    blocks = fx[0]
    lbid = lp[3]
    lblk = al_vec_ref(blocks, lbid)
    lps = xa_air_blk_params(lblk)
    nlps = xa_list_len(lps)
    tterm = xa_air_blk_term(tblk)
    targs = (None if (tterm is None) else xa_air_term_args(tterm))
    if (not ((not (tterm is None)) and
        al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tterm)), "br") and
        al_num_eq(xa_list_len(targs), 3) and
        al_num_eq(al_len(xa_air_blk_insts(lblk)), 0) and
        (al_num_eq(nlps, 1) or al_num_eq(nlps, 2)) and
        al_equal(nth(1, nth(1, targs)), xa_air_blk_name(lblk)) and
        al_equal(nth(1, nth(2, targs)), xa_air_blk_name(lblk)) and
        al_equal(xa_air_opt_loop_def_op(nth(0, targs), fx), "l.fcmp"))):
        return None
    else:
        fa = xa_air_opt_loop_def_args(nth(0, targs), fx)
        cc = (
            str(nth(1, nth(0, fa)))
            if (al_num_eq(xa_list_len(fa), 3) and
                pairp(nth(0, fa)) and
                al_eq(head(nth(0, fa)), sym("imm-sym")))
            else None
        )
        t_as = nth(2, nth(1, targs))
        f_as = nth(2, nth(2, targs))
        hps = xa_air_blk_params(al_vec_ref(blocks, lp[0]))
        aidx = xa_air_opt_lv_find_latch_param(hps, 0, nth(0, nth(0, lps)), lp)
        cidx = (xa_air_opt_lv_find_latch_param(hps, 0, nth(0, nth(1, lps)), lp) if al_num_eq(nlps, 2) else -1)
        ok_is = ([aidx, cidx] if (cidx >= 0) else [aidx])
        if (not ((al_equal(cc, "olt") or al_equal(cc, "ogt")) and
            (aidx >= 0) and
            (not al_num_eq(aidx, iv[0])) and
            al_equal(nth(1, nth(aidx, hps)), "f64") and
            ((cidx < 0) or al_equal(nth(1, nth(cidx, hps)), "val")) and
            al_truthy(xa_air_opt_lv_other_inv_p(hps, 0, iv[0], ok_is, lp, fx)))):
            return None
        else:
            anm = nth(0, nth(aidx, hps))
            t_is_a = al_equal(nth(0, t_as), [sym("var"), anm])
            f_is_a = al_equal(nth(0, f_as), [sym("var"), anm])
            xop = (nth(0, t_as) if (al_truthy(f_is_a) and (not al_truthy(t_is_a))) else (nth(0, f_as) if (al_truthy(t_is_a) and (not al_truthy(f_is_a))) else None))
            dir = (
                None
                if (xop is None)
                else xa_air_opt_lv_mm_dir(cc, nth(1, fa), nth(2, fa), xop, [sym("var"), anm], f_is_a)
            )
            s64 = (
                None
                if ((dir is None) or al_truthy(tail(dir)))
                else xa_air_opt_lv_loadx_op(xop, "f64", 8, 11, "f64-vec", lp, iv, fx)
            )
            s32 = (
                None
                if ((dir is None) or al_truthy(tail(dir)) or (not (s64 is None)))
                else xa_air_opt_lv_f32_load(xop, lp, iv, fx)
            )
            if ((s64 is None) and (s32 is None)):
                return None
            elif ((cidx >= 0) and
                (not al_truthy(xa_air_opt_lv_fmm_cache_p(cidx, aidx, f_is_a, t_as, f_as, lp, iv, fx)))):
                return None
            elif (not (s64 is None)):
                return ["f64", [[head(dir), s64, aidx]], ([cons(cidx, aidx)] if (cidx >= 0) else None), 2]
            else:
                return ["f32", [[head(dir), s32, aidx]], ([cons(cidx, aidx)] if (cidx >= 0) else None), 4]

# True when the second latch value (header parameter `cidx`) is the boxed-`f64` cache h2l keeps beside the unboxed
# accumulator `aidx`, the only value the vector exit may reset to nil: the loop enters with a box whose payload the
# accumulator loads, the winning edge passes nil and the other edge the cache unchanged (so the cache is nil or a box
# of the accumulator's bits), and the exit only re-boxes the accumulator when it is nil (xa-air-opt-lv-fmm-rebox-p).
def xa_air_opt_lv_fmm_cache_p(cidx: int, aidx: int, f_is_a, t_as, f_as, lp, iv, fx):
    hps = xa_air_blk_params(al_vec_ref(fx[0], lp[0]))
    cnm = nth(0, nth(cidx, hps))
    win = (t_as if al_truthy(f_is_a) else f_as)
    keep = (f_as if al_truthy(f_is_a) else t_as)
    pc = nth(cidx, lp[7])
    pacc = nth(aidx, lp[7])
    la = xa_air_opt_loop_def_args(pacc, fx)
    return (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                (
                                                    (
                                                        xa_air_opt_lv_fmm_rebox_p(cnm, nth(0, nth(aidx, hps)), iv, fx)
                                                        if al_equal(xa_air_opt_loop_imm(nth(2, la)), 3)
                                                        else None
                                                    )
                                                    if al_equal(nth(1, la), pc)
                                                    else None
                                                )
                                                if al_equal(str(nth(1, nth(0, la))), "f64")
                                                else None
                                            )
                                            if al_eq(head(nth(0, la)), sym("imm-type"))
                                            else None
                                        )
                                        if pairp(nth(0, la))
                                        else None
                                    )
                                    if al_num_eq(xa_list_len(la), 3)
                                    else None
                                )
                                if al_equal(xa_air_opt_loop_def_op(pacc, fx), "l.load")
                                else None
                            )
                            if al_truthy(xa_air_opt_licm_var_p(pc))
                            else None
                        )
                        if al_equal(xa_air_opt_loop_def_args(nth(1, win), fx), [[sym("imm-nil")]])
                        else None
                    )
                    if al_equal(xa_air_opt_loop_def_op(nth(1, win), fx), "h.const")
                    else None
                )
                if al_equal(nth(1, keep), [sym("var"), cnm])
                else None
            )
            if al_num_eq(xa_list_len(keep), 2)
            else None
        )
        if al_num_eq(xa_list_len(win), 2)
        else None
    )

# True when the loop exit E (the guard's exit edge, passing no values) is `(br (l.eq (l.val.bits C) 7) N R)` with R
# `(ret C)` and N returning a fresh box of accumulator `anm`, and the cache C (header parameter `cnm`) has no use in
# the function besides E, R and the keeping latch edge, so the result is the same `f64` whether C is nil or the box.
def xa_air_opt_lv_fmm_rebox_p(cnm, anm, iv, fx):
    blocks = fx[0]
    blkidx = fx[1]
    eref = iv[7]
    eb = blkidx.get(nth(1, eref))
    eblk = (al_vec_ref(blocks, eb) if numberp(eb) else None)
    ins = (None if (eblk is None) else xa_air_blk_insts(eblk))
    eterm = (None if (eblk is None) else xa_air_blk_term(eblk))
    ta = (None if (eterm is None) else xa_air_term_args(eterm))
    cv = [sym("var"), cnm]
    return (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                (
                                                    (
                                                        (
                                                            (
                                                                (
                                                                    (
                                                                        al_bool(al_num_eq(xa_air_opt_lv_var_uses(blocks, 0, al_len(blocks), cv, 0), 3))
                                                                        if al_truthy(xa_air_opt_lv_box_blk_p(blkidx.get(nth(1, nth(1, ta))), anm, blocks))
                                                                        else None
                                                                    )
                                                                    if al_truthy(xa_air_opt_lv_ret_blk_p(blkidx.get(nth(1, nth(2, ta))), cv, blocks))
                                                                    else None
                                                                )
                                                                if (nth(2, nth(2, ta)) is None)
                                                                else None
                                                            )
                                                            if (nth(2, nth(1, ta)) is None)
                                                            else None
                                                        )
                                                        if al_truthy(xa_air_opt_loop_ref_p(nth(2, ta)))
                                                        else None
                                                    )
                                                    if al_truthy(xa_air_opt_loop_ref_p(nth(1, ta)))
                                                    else None
                                                )
                                                if al_equal(nth(0, ta), [sym("var"), nth(0, head(xa_air_inst_dsts(ins[1])))])
                                                else None
                                            )
                                            if al_num_eq(xa_list_len(ta), 3)
                                            else None
                                        )
                                        if al_equal(xa_air_opt_licm_opstr(xa_air_term_op(eterm)), "br")
                                        else None
                                    )
                                    if al_equal(xa_air_inst_args(ins[1]), [[sym("var"), nth(0, head(xa_air_inst_dsts(ins[0])))], [sym("imm-i"), 7]])
                                    else None
                                )
                                if al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins[1])), "l.eq")
                                else None
                            )
                            if al_equal(xa_air_inst_args(ins[0]), [cv])
                            else None
                        )
                        if al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins[0])), "l.val.bits")
                        else None
                    )
                    if al_num_eq(al_len(ins), 2)
                    else None
                )
                if (xa_air_blk_params(eblk) is None)
                else None
            )
            if (nth(2, eref) is None)
            else None
        )
        if (not (eblk is None))
        else None
    )

# True when block id `bid` has no parameters or instructions and ends in `(ret v)` with `v` the operand `cv`.
def xa_air_opt_lv_ret_blk_p(bid, cv, blocks):
    blk = (al_vec_ref(blocks, bid) if numberp(bid) else None)
    term = (None if (blk is None) else xa_air_blk_term(blk))
    return (
        al_bool((not (term is None))) and
        (
            al_bool((xa_air_blk_params(blk) is None)) and
            (
                al_bool(al_num_eq(al_len(xa_air_blk_insts(blk)), 0)) and
                (
                    al_equal(xa_air_opt_licm_opstr(xa_air_term_op(term)), "ret") and
                    al_equal(xa_air_term_args(term), [cv])
                )
            )
        )
    )

# True when block id `bid` has no parameters and is exactly `p = alloc; store f64 p+8 <- anm; b = tag p 5; ret b`,
# the re-boxing of accumulator `anm`.
def xa_air_opt_lv_box_blk_p(bid, anm, blocks):
    blk = (al_vec_ref(blocks, bid) if numberp(bid) else None)
    ins = (None if (blk is None) else xa_air_blk_insts(blk))
    term = (None if (blk is None) else xa_air_blk_term(blk))
    p = (
        [sym("var"), nth(0, head(xa_air_inst_dsts(ins[0])))]
        if ((not (ins is None)) and al_num_eq(al_len(ins), 3))
        else None
    )
    sa = (None if (p is None) else xa_air_inst_args(ins[1]))
    return (
        al_bool((not (p is None))) and
        (
            al_bool((not (term is None))) and
            (
                al_bool((xa_air_blk_params(blk) is None)) and
                (
                    al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins[0])), "l.alloc") and
                    (
                        al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins[1])), "l.store") and
                        (
                            al_bool(al_num_eq(xa_list_len(sa), 4)) and
                            (
                                pairp(nth(0, sa)) and
                                (
                                    al_equal(str(nth(1, nth(0, sa))), "f64") and
                                    (
                                        al_equal(nth(1, sa), p) and
                                        (
                                            al_equal(xa_air_opt_loop_imm(nth(2, sa)), 8) and
                                            (
                                                al_equal(nth(3, sa), [sym("var"), anm]) and
                                                (
                                                    al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins[2])), "l.tag") and
                                                    (
                                                        al_equal(xa_air_inst_args(ins[2]), [p, [sym("imm-i"), 5]]) and
                                                        (
                                                            al_equal(xa_air_opt_licm_opstr(xa_air_term_op(term)), "ret") and
                                                            al_equal(xa_air_term_args(term), [[sym("var"), nth(0, head(xa_air_inst_dsts(ins[2])))]])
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
        )
    )

# Number of operands equal to `cv` in the instructions and terminators (edge arguments included) of blocks b..nb-1.
def xa_air_opt_lv_var_uses(blocks, b: int, nb: int, cv, acc: int):
    if (b >= nb):
        return acc
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        term = xa_air_blk_term(blk)
        return xa_air_opt_lv_var_uses(blocks, al_wrap((b + 1)), nb, cv, xa_air_opt_lv_term_uses((None if (term is None) else xa_air_term_args(term)), cv, xa_air_opt_lv_inst_uses(insts, 0, al_len(insts), cv, acc)))

# Adds the operands equal to `cv` in the arguments.
def xa_air_opt_lv_inst_uses(insts, i: int, n: int, cv, acc: int):
    if (i >= n):
        return acc
    else:
        return xa_air_opt_lv_inst_uses(insts, al_wrap((i + 1)), n, cv, xa_air_opt_lv_flat_uses(xa_air_inst_args(al_vec_ref(insts, i)), cv, acc))

# Adds the terminator operands equal to `cv` to a count, edge arguments of block references and switch arms included.
def xa_air_opt_lv_term_uses(as_, cv, acc: int):
    if (as_ is None):
        return acc
    elif al_truthy(xa_air_opt_loop_ref_p(head(as_))):
        return xa_air_opt_lv_term_uses(tail(as_), cv, xa_air_opt_lv_flat_uses(nth(2, head(as_)), cv, acc))
    elif (pairp(head(as_)) and
        al_eq(head(head(as_)), sym("sw-arm")) and
        al_truthy(xa_air_opt_loop_ref_p(nth(2, head(as_))))):
        return xa_air_opt_lv_term_uses(tail(as_), cv, xa_air_opt_lv_flat_uses(nth(2, nth(2, head(as_))), cv, acc))
    else:
        return xa_air_opt_lv_term_uses(tail(as_), cv, (al_wrap((acc + 1)) if al_equal(head(as_), cv) else acc))

# Adds the elements of the flat operand list `as` equal to `cv` to a count.
def xa_air_opt_lv_flat_uses(as_, cv, acc: int):
    if (as_ is None):
        return acc
    elif al_equal(head(as_), cv):
        return xa_air_opt_lv_flat_uses(tail(as_), cv, al_wrap((acc + 1)))
    else:
        return xa_air_opt_lv_flat_uses(tail(as_), cv, acc)

# Materialize & length-check each unique source vector of `items` into `smap` (`(str src) -> msrc`): `(list smap conds ms)` or nil.
# local
def xa_air_opt_lv_fmm_srcs(items, hi, lp, fx, am, smap, conds, ms):
    if (items is None):
        return [smap, conds, ms]
    else:
        src = nth(1, head(items))
        k = str(src)
        if (k in smap):
            return xa_air_opt_lv_fmm_srcs(tail(items), hi, lp, fx, am, smap, conds, ms)
        else:
            msrc = xa_air_opt_loop_mat(src, lp, fx, am, ms, 0)
            if (msrc is None):
                return None
            else:
                cl = xa_air_opt_lv_chk_len(head(msrc), 3, hi, tail(msrc), fx)
                return xa_air_opt_lv_fmm_srcs(tail(items), hi, lp, fx, am, map_put(smap, k, head(msrc)), cons(head(cl), conds), tail(cl))

# Broadcast initial accumulators for `items` (with exact-`f32` guard when `f32-p`): `(list vinits conds ms)`.
# local
def xa_air_opt_lv_fmm_inits(items, dps, f32_p, vty, fx, vinits, conds, ms):
    if (items is None):
        return [reverse(vinits), conds, ms]
    else:
        a0 = nth(nth(2, head(items)), dps)
        if al_truthy(f32_p):
            sf = xa_air_opt_loop_emit(ms, "lv_sf", "f32", "l.cvt.f32.f64", [a0], fx)
            sb = xa_air_opt_loop_emit(tail(sf), "lv_sb", "f64", "l.cvt.f64.f32", [head(sf)], fx)
            ce = xa_air_opt_loop_emit(tail(sb), "lv_se", "b1", "l.fcmp", [[sym("imm-sym"), "oeq"], head(sb), a0], fx)
            va = xa_air_opt_loop_emit(tail(ce), "lv_vi", vty, "v.broadcast", [[sym("imm-type"), vty], head(sf)], fx)
            return xa_air_opt_lv_fmm_inits(tail(items), dps, f32_p, vty, fx, cons(head(va), vinits), cons(head(ce), conds), tail(va))
        else:
            va = xa_air_opt_loop_emit(ms, "lv_vi", vty, "v.broadcast", [[sym("imm-type"), vty], a0], fx)
            return xa_air_opt_lv_fmm_inits(tail(items), dps, f32_p, vty, fx, cons(head(va), vinits), conds, tail(va))

# Allocate fresh `(name vty)` params for `items`: `(eps . taken)`.
# local
def xa_air_opt_lv_fmm_eps(items, vty, fx, taken, acc):
    if (items is None):
        return cons(reverse(acc), taken)
    else:
        nm = xa_air_opt_licm_fresh("lv_va", "_", 0, fx[2], taken)
        return xa_air_opt_lv_fmm_eps(tail(items), vty, fx, map_put(taken, nm, True), cons([nm, vty], acc))

# Emits the 2-wide `v2f64` or 4-wide `v4f32` `min`/`max` reduction loop for 1..4 accumulators with D1 trip filter and exact exit guard.
def xa_air_opt_lv_emit_flt_mm(fn, fx, lp, iv, spec):
    ety = spec[0]
    items = spec[1]
    step_k = spec[3]
    f32_p = al_equal(ety, "f32")
    lanes = (4 if al_truthy(f32_p) else 2)
    vty = [sym("vec"), ety, lanes]
    dk = xa_air_opt_loop_disp(lp, fx, {})
    am = dk[2]
    pr = xa_air_opt_lv_pre_range(lp, iv, fx, dk, step_k)
    unit = (8 if al_truthy(iv[2]) else 1)
    min_d = al_wrap((8 * unit))
    b0 = (None if (pr is None) else xa_air_opt_loop_b0(iv, dk, pr[4], fx))
    mt = (
        None
        if (b0 is None)
        else xa_air_opt_loop_emit2(
            tail(b0),
            "lv_mt",
            "i64",
            "lv_mo",
            "b1",
            "l.sub.ovf",
            [pr[2], [sym("imm-i"), min_d]],
            fx
        )
    )
    mc = (
        None
        if (mt is None)
        else xa_air_opt_loop_emit(nth(2, mt), "lv_mc", "b1", "l.le", [head(b0), nth(0, mt)], fx)
    )
    nf = (
        None
        if (mc is None)
        else xa_air_opt_lv_u_noflags([nth(1, mt)], tail(mc), fx, cons(head(mc), pr[0]))
    )
    sr = (
        None
        if (nf is None)
        else xa_air_opt_lv_fmm_srcs(items, pr[3], lp, fx, am, {}, head(nf), tail(nf))
    )
    if (sr is None):
        return None
    else:
        dps = xa_air_opt_loop_param_vars(dk[1], None)
        prep = xa_air_opt_lv_fmm_inits(items, dps, f32_p, vty, fx, None, nth(1, sr), nth(2, sr))
        all = xa_air_opt_loop_all(nth(1, prep), nth(2, prep), fx)
        tk0 = tail(all)[1]
        vb_nm = xa_air_opt_loop_fresh_blk(lp[5], "_vb", 0, fx[1], tk0)
        ve_nm = xa_air_opt_loop_fresh_blk(lp[5], "_ve", 0, fx[1], map_put(tk0, vb_nm, True))
        epr = xa_air_opt_lv_fmm_eps(items, vty, fx, map_put(map_put(tk0, vb_nm, True), ve_nm, True), None)
        vh = xa_air_opt_lv_mk_vhdr(lp, iv, fx, pr[1], head(epr), vb_nm, ve_nm, tail(epr))
        vbody = xa_air_opt_lv_flt_mm_body(vb_nm, nth(1, vh), nth(2, vh), nth(3, vh), nth(4, vh), nth(0, sr), iv, spec, vty, lanes, fx, nth(5, vh))
        vexit = xa_air_opt_lv_flt_mm_exit(ve_nm, lp, dps, spec, vty, fx, tail(vbody))
        dterm = xa_air_mk_term(
            "br",
            [head(all), [sym("blk-ref"), nth(1, vh), append(dps, nth(0, prep))], [sym("blk-ref"), lp[5], dps]],
            None,
            None
        )
        dblk = xa_air_opt_loop_disp_blk(dk, tail(all), dterm)
        return cons(
            xa_air_opt_loop_assemble(fn, fx, lp, {}, [dblk, nth(0, vh), head(vbody), vexit], dk[0]),
            nth(1, vh)
        )

# Emit shared `v.load`s and element-first `v.min`/`v.max` updates for `items`: `(new-vas . ms)`.
# local
def xa_air_opt_lv_fmm_steps(items, evars, smap, off, vty, ms, fx, acc):
    if (items is None):
        return cons(reverse(acc), ms)
    else:
        it = head(items)
        k = str(nth(1, it))
        ld = (
            cons(ms[2].get(k), ms)
            if (k in ms[2])
            else (
                lambda r:
                    cons(head(r), [tail(r)[0], tail(r)[1], map_put(tail(r)[2], k, head(r))])
            )(xa_air_opt_loop_emit(ms, "lv_ld", vty, "v.load", [[sym("imm-type"), vty], smap.get(k), off], fx))
        )
        va2 = xa_air_opt_loop_emit(tail(ld), "lv_va", vty, nth(0, it), [head(ld), head(evars)], fx)
        return xa_air_opt_lv_fmm_steps(tail(items), tail(evars), smap, off, vty, tail(va2), fx, cons(head(va2), acc))

# Builds the element-first `f32`/`f64` `min`/`max` reduction loop body for 1..4 accumulators: returns `(blk . taken)`.
def xa_air_opt_lv_flt_mm_body(vb_nm, vh_nm, hvars, evars, xv, smap, iv, spec, vty, lanes: int, fx, taken):
    sc = (4 if al_num_eq(lanes, 4) else 8)
    ms0 = xa_air_opt_loop_ms(taken)
    off = xa_air_opt_lv_byte_off(xv, iv, sc, 11, ms0, fx)
    st = xa_air_opt_lv_fmm_steps(spec[1], evars, smap, head(off), vty, tail(off), fx, None)
    in_ = xa_air_opt_lv_step_iv(xv, iv, spec[3], tail(st), fx)
    args1 = xa_air_opt_lv_set_nth(hvars, iv[0], head(in_), 0, None)
    blk = xa_air_mk_blk(
        -1,
        vb_nm,
        None,
        xa_air_list_to_vec(reverse(tail(in_)[0])),
        xa_air_opt_loop_jump([sym("blk-ref"), vh_nm, append(args1, head(st))]),
        None
    )
    return cons(blk, tail(in_)[1])

# Extracts lane `k` of `vop` (`f64` or `f32` widened to `f64`) and combines element-first with `acc` via `l.fmin`/`l.fmax`.
def xa_air_opt_lv_flt_mm_lane(vop, k: int, f32_p, sop, acc, ms, fx):
    e0 = xa_air_opt_loop_emit(
        ms,
        "lv_el",
        ("f32" if al_truthy(f32_p) else "f64"),
        "v.extract",
        [[sym("imm-type"), ("f32" if al_truthy(f32_p) else "f64")], vop, [sym("imm-i"), k]],
        fx
    )
    ef = (
        xa_air_opt_loop_emit(tail(e0), "lv_ew", "f64", "l.cvt.f64.f32", [head(e0)], fx)
        if al_truthy(f32_p)
        else e0
    )
    return xa_air_opt_loop_emit(tail(ef), "lv_rd", "f64", sop, [head(ef), acc], fx)

# Horizontally reduce each accumulator in `items` and collect reduced float results `rfs`: `(list hvs rfs ms)`.
# local
def xa_air_opt_lv_fmm_ex_all(items, evars, f32_p, hvs, rfs, ms, fx):
    if (items is None):
        return [hvs, rfs, ms]
    else:
        it = head(items)
        sop = ("l.fmin" if al_equal(nth(0, it), "v.min") else "l.fmax")
        aidx = nth(2, it)
        vop = head(evars)
        r0 = xa_air_opt_lv_flt_mm_lane(vop, 0, f32_p, sop, nth(aidx, hvs), ms, fx)
        r1 = xa_air_opt_lv_flt_mm_lane(vop, 1, f32_p, sop, head(r0), tail(r0), fx)
        rf = (
            (
                lambda r2:
                    xa_air_opt_lv_flt_mm_lane(vop, 3, True, sop, head(r2), tail(r2), fx)
            )(xa_air_opt_lv_flt_mm_lane(vop, 2, True, sop, head(r1), tail(r1), fx))
            if al_truthy(f32_p)
            else r1
        )
        return xa_air_opt_lv_fmm_ex_all(tail(items), tail(evars), f32_p, xa_air_opt_lv_set_nth(hvs, aidx, head(rf), 0, None), cons(head(rf), rfs), tail(rf), fx)

# For each `(cidx . uidx)` pair in `cprs`, keep entry cache box when `uidx` is bit-identical to entry, else `nl`: `(hvs . ms)`.
# local
def xa_air_opt_lv_fmm_upd_cs(cprs, hvs0, hvs1, nl, ms, fx):
    if (cprs is None):
        return cons(hvs1, ms)
    else:
        ci = head(head(cprs))
        ui = tail(head(cprs))
        b0 = xa_air_opt_loop_emit(ms, "lv_c0", "i64", "l.bitcast", [[sym("imm-type"), "i64"], nth(ui, hvs0)], fx)
        b1 = xa_air_opt_loop_emit(
            tail(b0),
            "lv_c1",
            "i64",
            "l.bitcast",
            [[sym("imm-type"), "i64"], nth(ui, hvs1)],
            fx
        )
        eq = xa_air_opt_loop_emit(tail(b1), "lv_ce", "b1", "l.eq", [head(b0), head(b1)], fx)
        sv = xa_air_opt_loop_emit(tail(eq), "lv_cs", "val", "l.select", [head(eq), nth(ci, hvs0), nl], fx)
        return xa_air_opt_lv_fmm_upd_cs(tail(cprs), hvs0, xa_air_opt_lv_set_nth(hvs1, ci, head(sv), 0, None), nl, tail(sv), fx)

# Builds the `f32`/`f64` `min`/`max` horizontal reduction + signed-zero fallback exit block for 1..4 accumulators.
def xa_air_opt_lv_flt_mm_exit(ve_nm, lp, dps, spec, vty, fx, taken):
    f32_p = al_equal(spec[0], "f32")
    items = spec[1]
    cprs = spec[2]
    hps = xa_air_blk_params(al_vec_ref(fx[0], lp[0]))
    r = xa_air_opt_loop_name_vals(hps, fx, {}, taken)
    eps0 = xa_air_opt_loop_ren_params(hps, head(r), None)
    hvs = xa_air_opt_loop_param_vars(eps0, None)
    epr = xa_air_opt_lv_fmm_eps(items, vty, fx, tail(r), None)
    ex = xa_air_opt_lv_fmm_ex_all(items, xa_air_opt_loop_param_vars(head(epr), None), f32_p, hvs, None, xa_air_opt_loop_ms(tail(epr)), fx)
    cnil = (
        xa_air_opt_loop_emit(nth(2, ex), "lv_nl", "val", "h.const", [[sym("imm-nil")]], fx)
        if pairp(cprs)
        else cons(None, nth(2, ex))
    )
    cu = (
        xa_air_opt_lv_fmm_upd_cs(cprs, hvs, nth(0, ex), head(cnil), tail(cnil), fx)
        if pairp(cprs)
        else cons(nth(0, ex), tail(cnil))
    )
    cz = (
        xa_air_opt_loop_emit(
            tail(cu),
            "lv_cz",
            "b1",
            "l.fcmp",
            [[sym("imm-sym"), "oeq"], head(nth(1, ex)), [sym("imm-f"), "0.0"]],
            fx
        )
        if (tail(nth(1, ex)) is None)
        else (
            lambda zs:
                (
                    lambda o:
                        xa_air_opt_loop_emit(tail(o), "lv_az", "b1", "l.ne", [head(o), [sym("imm-i"), 0]], fx)
                )(xa_air_opt_loop_fold("l.or", head(zs), tail(zs), fx))
        )(xa_air_opt_lv_fmm_cz_all(nth(1, ex), None, tail(cu), fx))
    )
    return xa_air_mk_blk(
        -1,
        ve_nm,
        append(eps0, head(epr)),
        xa_air_list_to_vec(reverse(tail(cz)[0])),
        xa_air_mk_term(
            "br",
            [head(cz), [sym("blk-ref"), lp[5], dps], [sym("blk-ref"), lp[5], head(cu)]],
            None,
            None
        ),
        None
    )

# Emit `(l.fcmp (sym oeq) rf 0.0)` for every reduced float value in `rfs`: `(czs . ms)`.
# local
def xa_air_opt_lv_fmm_cz_all(rfs, acc, ms, fx):
    if (rfs is None):
        return cons(acc, ms)
    else:
        cz = xa_air_opt_loop_emit(
            ms,
            "lv_cz",
            "b1",
            "l.fcmp",
            [[sym("imm-sym"), "oeq"], head(rfs), [sym("imm-f"), "0.0"]],
            fx
        )
        return xa_air_opt_lv_fmm_cz_all(tail(rfs), cons(head(cz), acc), tail(cz), fx)

# Whether operand c is the compare-side form of phi argument arg: c itself (float diamonds), `(l.val.bits arg)`, the
# word of `(l.fix.word c)`, or the tagged immediate `8k` of a forwarded fixnum constant `('kconst k)`.
def xa_air_opt_lv_mmt_same_p(arg, c, fx):
    if (pairp(arg) and al_eq(head(arg), sym("kconst"))):
        return al_equal(c, [sym("imm-i"), (8 * nth(1, arg))])
    elif al_equal(arg, c):
        return True
    elif (al_equal(xa_air_opt_loop_def_op(c, fx), "l.val.bits") and
        al_equal(head(xa_air_opt_loop_def_args(c, fx)), arg)):
        return True
    else:
        return (
            al_equal(xa_air_opt_loop_def_op(arg, fx), "l.fix.word") and
            al_equal(head(xa_air_opt_loop_def_args(arg, fx)), c)
        )

# The compare operand (c0 or c1) standing for phi argument arg, or nil.
def xa_air_opt_lv_mmt_corr(arg, c0, c1, fx):
    if al_truthy(xa_air_opt_lv_mmt_same_p(arg, c0, fx)):
        return c0
    elif al_truthy(xa_air_opt_lv_mmt_same_p(arg, c1, fx)):
        return c1
    else:
        return None

# Loop blocks among bids whose terminator references block name jn.
def xa_air_opt_lv_mmt_preds(bids, blocks, jn, acc):
    if (bids is None):
        return acc
    else:
        blk = al_vec_ref(blocks, head(bids))
        return xa_air_opt_lv_mmt_preds(tail(bids), blocks, jn, (
            cons(blk, acc)
            if al_truthy(xa_air_opt_lv_mmt_ref_p(xa_air_opt_loop_blk_refs(blk), jn))
            else acc
        ))

# Whether any block reference in refs targets block name jn.
def xa_air_opt_lv_mmt_ref_p(refs, jn):
    if (refs is None):
        return None
    elif al_equal(nth(1, head(refs)), jn):
        return True
    else:
        return xa_air_opt_lv_mmt_ref_p(tail(refs), jn)

# Phi argument that branch target ref delivers to join jn: its one argument when ref targets jn, `('kconst k)` when
# it targets a forwarding block holding only `(h.const (i k))` and a jump to jn with that value, else nil.
def xa_air_opt_lv_mmt_edge_arg(ref, jn, fx):
    if al_equal(nth(1, ref), jn):
        if al_num_eq(xa_list_len(nth(2, ref)), 1):
            return head(nth(2, ref))
        else:
            return None
    else:
        eb = fx[1].get(nth(1, ref))
        blk = (al_vec_ref(fx[0], eb) if (numberp(eb) and (nth(2, ref) is None)) else None)
        ins = (
            xa_air_blk_insts(blk)[0]
            if ((not (blk is None)) and al_num_eq(al_len(xa_air_blk_insts(blk)), 1))
            else None
        )
        term = (None if (ins is None) else xa_air_blk_term(blk))
        ja = (
            head(xa_air_term_args(term))
            if ((not (term is None)) and al_equal(xa_air_opt_licm_opstr(xa_air_term_op(term)), "jump"))
            else None
        )
        ia = (None if (ins is None) else xa_air_inst_args(ins))
        dn = (None if (ins is None) else xa_air_inst_dsts(ins))
        if ((not (ja is None)) and
            al_equal(nth(1, ja), jn) and
            al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "h.const") and
            al_num_eq(xa_list_len(dn), 1) and
            al_equal(nth(2, ja), [[sym("var"), nth(0, head(dn))]]) and
            al_num_eq(xa_list_len(ia), 1) and
            al_eq(head(head(ia)), sym("imm-i")) and
            numberp(nth(1, head(ia))) and
            (nth(1, head(ia)) < 1073741824) and
            (nth(1, head(ia)) > -1073741824)):
            return [sym("kconst"), nth(1, head(ia))]
        else:
            return None

# Compare `(cop c0 c1)` of branch condition operand c (integer compares, or `l.fcmp` with its `olt`/`ogt` predicate).
def xa_air_opt_lv_mmt_cmp(c, fx):
    op = xa_air_opt_loop_def_op(c, fx)
    ca = xa_air_opt_loop_def_args(c, fx)
    if (al_equal(op, "l.fcmp") and
        al_num_eq(xa_list_len(ca), 3) and
        al_eq(head(head(ca)), sym("imm-sym"))):
        pr = string_downcase(str(nth(1, head(ca))))
        return [("olt" if al_equal(pr, "<") else ("ogt" if al_equal(pr, ">") else pr)), nth(1, ca), nth(2, ca)]
    elif (stringp(op) and al_num_eq(xa_list_len(ca), 2)):
        return [op, nth(0, ca), nth(1, ca)]
    else:
        return None

# The `(cop c0 c1 t-arg f-arg)` of join block jn (one parameter) whose loop predecessors are one block ending in `(br
# (cmp c0 c1) T F)` (T, F reaching jn directly or through a constant forwarding block), or nil.
def xa_air_opt_lv_mmt_dmd(jn, lp, fx):
    blocks = fx[0]
    jb = fx[1].get(jn)
    ps = xa_air_opt_lv_mmt_preds(lp[2], blocks, jn, None)
    br = (None if (not (numberp(jb) and al_num_eq(xa_list_len(xa_air_blk_params(al_vec_ref(blocks, jb))), 1))) else (head(ps) if al_num_eq(xa_list_len(ps), 1) else ((
        head(ps)
        if al_equal(xa_air_opt_licm_opstr(xa_air_term_op(xa_air_blk_term(head(ps)))), "br")
        else nth(1, ps)
    ) if al_num_eq(xa_list_len(ps), 2) else None)))
    term = (None if (br is None) else xa_air_blk_term(br))
    ta = (
        xa_air_term_args(term)
        if ((not (term is None)) and al_equal(xa_air_opt_licm_opstr(xa_air_term_op(term)), "br"))
        else None
    )
    cm = (xa_air_opt_lv_mmt_cmp(nth(0, ta), fx) if al_num_eq(xa_list_len(ta), 3) else None)
    t_arg = (None if (cm is None) else xa_air_opt_lv_mmt_edge_arg(nth(1, ta), jn, fx))
    f_arg = (None if (t_arg is None) else xa_air_opt_lv_mmt_edge_arg(nth(2, ta), jn, fx))
    fwd = al_wrap((2 - al_wrap(((1 if al_equal(nth(1, nth(1, ta)), jn) else 0) + (1 if al_equal(nth(1, nth(2, ta)), jn) else 0)))))
    if ((not (f_arg is None)) and
        (fwd < 2) and
        al_num_eq(xa_list_len(ps), al_wrap((1 + fwd))) and
        (al_num_eq(fwd, 0) or al_truthy(xa_air_opt_lv_mmt_fwd_ok_p(ta, jn, lp, fx)))):
        return [nth(0, cm), nth(1, cm), nth(2, cm), t_arg, f_arg]
    else:
        return None

# Whether every forwarding block of branch args ta (a target other than jn) has the branch block as its only loop
# predecessor.
def xa_air_opt_lv_mmt_fwd_ok_p(ta, jn, lp, fx):
    r1 = nth(1, ta)
    r2 = nth(2, ta)
    return (
        (
            al_equal(nth(1, r1), jn) or
            al_bool(al_num_eq(xa_list_len(xa_air_opt_lv_mmt_preds(lp[2], fx[0], nth(1, r1), None)), 1))
        ) and
        (
            al_equal(nth(1, r2), jn) or
            al_bool(al_num_eq(xa_list_len(xa_air_opt_lv_mmt_preds(lp[2], fx[0], nth(1, r2), None)), 1))
        )
    )

# Resolves a float operand: `l.fmin`/`l.fmax`, or a diamond join on `olt`/`ogt` (`(T < F) ? T : F` is exactly `v.min
# T F`), becomes `('mm vop A B)` (depth d left), else a float map leaf. An `f32` node needs a load or node first and
# an (exact-f32, so non-NaN) scalar second, so no NaN lane is ever selected.
def xa_air_opt_lv_mmt_flt(a, ety, kind, sc: int, d: int, lp, iv, fx):
    op = xa_air_opt_loop_def_op(a, fx)
    mm_p = (al_equal(op, "l.fmin") or al_equal(op, "l.fmax"))
    hit = (
        xa_air_opt_lv_find_bparam(lp[2], lp[0], fx[0], nth(1, a))
        if ((d > 0) and (not al_truthy(mm_p)) and al_truthy(xa_air_opt_licm_var_p(a)))
        else None
    )
    dm = (None if (hit is None) else xa_air_opt_lv_mmt_dmd(head(hit), lp, fx))
    dir = (
        None
        if ((dm is None) or
            (not al_truthy(xa_air_opt_licm_var_p(nth(3, dm)))) or
            al_equal(nth(3, dm), nth(4, dm)))
        else xa_air_opt_lv_mm_dir(nth(0, dm), nth(1, dm), nth(2, dm), nth(3, dm), nth(4, dm), True)
    )
    args = (xa_air_opt_loop_def_args(a, fx) if ((d > 0) and al_truthy(mm_p)) else ([nth(3, dm), nth(4, dm)] if (not (dir is None)) else None))
    vop = (head(dir) if (not (dir is None)) else ("v.min" if al_equal(op, "l.fmin") else "v.max"))
    if ((not (hit is None)) and (dir is None)):
        return None
    elif (args is None):
        return xa_air_opt_lv_map_leaf(a, ety, kind, sc, None, lp, iv, fx)
    else:
        return xa_air_opt_lv_mmt_flt_node(vop, args, ety, kind, sc, d, lp, iv, fx)

# `('mm vop A B)` over float operands args (resolved by xa-air-opt-lv-mmt-flt at depth d - 1, with the `f32`
# load-or-node-first, scalar-second rule), or nil.
def xa_air_opt_lv_mmt_flt_node(vop, args, ety, kind, sc: int, d: int, lp, iv, fx):
    na = xa_air_opt_lv_mmt_flt(nth(0, args), ety, kind, sc, al_wrap((d - 1)), lp, iv, fx)
    nb = (
        None
        if (na is None)
        else xa_air_opt_lv_mmt_flt(nth(1, args), ety, kind, sc, al_wrap((d - 1)), lp, iv, fx)
    )
    if ((na is None) or (nb is None)):
        return None
    elif (al_equal(ety, "f32") and (al_eq(head(na), sym("sc")) or (not al_eq(head(nb), sym("sc"))))):
        return None
    else:
        return [sym("mm"), vop, na, nb]

# Leaves of min/max tree node tagged k ('vec or 'sc) in reverse left-to-right order, prepended to acc.
def xa_air_opt_lv_mmt_leaves(node, k, acc):
    return xa_air_opt_lv_mmt_leaves_stk([node], k, acc)

# Explicit-stack walk of xa-air-opt-lv-mmt-leaves (left child popped first).
def xa_air_opt_lv_mmt_leaves_stk(stk, k, acc):
    if (stk is None):
        return acc
    elif al_eq(head(head(stk)), sym("mm")):
        return xa_air_opt_lv_mmt_leaves_stk(cons(nth(2, head(stk)), cons(nth(3, head(stk)), tail(stk))), k, acc)
    elif al_eq(head(head(stk)), k):
        return xa_air_opt_lv_mmt_leaves_stk(tail(stk), k, cons(head(stk), acc))
    else:
        return xa_air_opt_lv_mmt_leaves_stk(tail(stk), k, acc)

# Recognizes a min/max tree map value (strips the `i32` store's `trunc`/`sar 3` and the `f32` store's conversion):
# returns `('mmt tree)` for a depth 1..2 tree with at least one load and at most 3 scalars, or nil.
def xa_air_opt_lv_mmt_expr(val, ety, kind, sc: int, lp, iv, fx):
    v1 = xa_air_opt_lv_follow_1pred(val, lp, fx)
    cv_p = al_equal(xa_air_opt_loop_def_op(v1, fx), "l.cvt.f32.f64")
    v2 = (
        xa_air_opt_lv_follow_1pred(head(xa_air_opt_loop_def_args(v1, fx)), lp, fx)
        if al_truthy(cv_p)
        else v1
    )
    tr = (
        nth(1, xa_air_opt_loop_def_args(v2, fx))
        if al_equal(xa_air_opt_loop_def_op(v2, fx), "l.trunc")
        else None
    )
    tb = (
        nth(0, xa_air_opt_loop_def_args(tr, fx))
        if ((not (tr is None)) and
            al_equal(xa_air_opt_loop_def_op(tr, fx), "l.sar") and
            al_equal(nth(1, xa_air_opt_loop_def_args(tr, fx)), [sym("imm-i"), 3]))
        else None
    )
    tree = ((xa_air_opt_lv_mmt_i32(tb, 2, True, lp, iv, fx) if (not (tb is None)) else (xa_air_opt_lv_mmt_i32(tr, 2, None, lp, iv, fx) if (not (tr is None)) else None)) if al_equal(ety, "i32") else ((xa_air_opt_lv_mmt_flt(v2, ety, kind, sc, 2, lp, iv, fx) if al_truthy(cv_p) else None) if al_equal(ety, "f32") else (xa_air_opt_lv_mmt_flt(v2, ety, kind, sc, 2, lp, iv, fx) if al_equal(ety, "f64") else None)))
    if (pairp(tree) and
        al_eq(head(tree), sym("mm")) and
        pairp(xa_air_opt_lv_mmt_leaves(tree, sym("vec"), None)) and
        (xa_list_len(xa_air_opt_lv_mmt_leaves(tree, sym("sc"), None)) <= 3)):
        return [sym("mmt"), tree]
    else:
        return None

# Broadcasts the scalar leaves scs (with their `i32` range / exact-`f32` guards): returns `(vscs conds state)` or nil.
def xa_air_opt_lv_mmt_bcast(scs, ety, vty, lp, fx, am, conds, ms, acc):
    if (scs is None):
        return [reverse(acc), conds, ms]
    else:
        p = xa_air_opt_lv_map_prep_sc(ety, vty, [sym("bin"), "v.min", [sym("vec"), None], head(scs)], lp, fx, am, conds, ms)
        if (p is None):
            return None
        else:
            return xa_air_opt_lv_mmt_bcast(tail(scs), ety, vty, lp, fx, am, nth(1, p), nth(2, p), cons(nth(0, p), acc))

# Emits tree node in the vector body (loads of `msrcs` and broadcasts `vscs` consumed in leaf order): returns `(list
# vec-op msrcs vscs state)`.
def xa_air_opt_lv_mmt_emit(node, vty, msrcs, vscs, off, ms, fx):
    if al_eq(head(node), sym("vec")):
        l = xa_air_opt_loop_emit(ms, "lv_la", vty, "v.load", [[sym("imm-type"), vty], head(msrcs), off], fx)
        return [head(l), tail(msrcs), vscs, tail(l)]
    elif al_eq(head(node), sym("sc")):
        return [head(vscs), msrcs, tail(vscs), ms]
    else:
        return xa_air_opt_lv_mmt_emit_mm(node, vty, msrcs, vscs, off, ms, fx)

# Emits a `('mm vop A B)` node of xa-air-opt-lv-mmt-emit: A, then B, then `vop A B` in AIR operand order.
def xa_air_opt_lv_mmt_emit_mm(node, vty, msrcs, vscs, off, ms, fx):
    ra = xa_air_opt_lv_mmt_emit(nth(2, node), vty, msrcs, vscs, off, ms, fx)
    rb = xa_air_opt_lv_mmt_emit(nth(3, node), vty, nth(1, ra), nth(2, ra), off, nth(3, ra), fx)
    r = xa_air_opt_loop_emit(nth(3, rb), "lv_vr", vty, nth(1, node), [nth(0, ra), nth(0, rb)], fx)
    return [head(r), nth(1, rb), nth(2, rb), tail(r)]

# Builds the min/max tree map body block (loads, tree, `v.store`, IV step): returns `(blk . taken)`.
def xa_air_opt_lv_mmt_body(vb_nm, vh_nm, hvars, xv, mdst, msrcs, vscs, iv, spec, vty, fx, taken):
    ms0 = xa_air_opt_loop_ms(taken)
    off = xa_air_opt_lv_byte_off(xv, iv, spec[2], 11, ms0, fx)
    r = xa_air_opt_lv_mmt_emit(nth(1, spec[7]), vty, msrcs, vscs, head(off), tail(off), fx)
    st_ins = xa_air_mk_inst(
        None,
        "v.store",
        [[sym("imm-type"), vty], mdst, head(off), nth(0, r)],
        None,
        None,
        None
    )
    ms1 = [cons(st_ins, (nth(3, r))[0]), (nth(3, r))[1], (nth(3, r))[2]]
    in_ = xa_air_opt_lv_step_iv(xv, iv, spec[3], ms1, fx)
    blk = xa_air_mk_blk(
        -1,
        vb_nm,
        None,
        xa_air_list_to_vec(reverse(tail(in_)[0])),
        xa_air_opt_loop_jump([sym("blk-ref"), vh_nm, xa_air_opt_lv_set_nth(hvars, iv[0], head(in_), 0, None)]),
        None
    )
    return cons(blk, tail(in_)[1])

# Family 6 counterpart of xa-air-opt-lv-emit-map-build: broadcasts the tree's scalars, then builds `dblk`, `vhdr` and
# the body (no exit block: the vector header leaves to the untouched scalar loop).
def xa_air_opt_lv_emit_mmt_build(fn, fx, lp, iv, spec, dk, pr, mdst, msrcs, conds, ms):
    ety = spec[0]
    vty = [sym("vec"), ety, spec[3]]
    bp = xa_air_opt_lv_mmt_bcast(reverse(xa_air_opt_lv_mmt_leaves(nth(1, spec[7]), sym("sc"), None)), ety, vty, lp, fx, dk[2], conds, ms, None)
    if (bp is None):
        return None
    else:
        all = xa_air_opt_loop_all(nth(1, bp), nth(2, bp), fx)
        tk0 = tail(all)[1]
        vb_nm = xa_air_opt_loop_fresh_blk(lp[5], "_vb", 0, fx[1], tk0)
        vh = xa_air_opt_lv_mk_vhdr(lp, iv, fx, pr[1], None, vb_nm, None, map_put(tk0, vb_nm, True))
        vbody = xa_air_opt_lv_mmt_body(vb_nm, nth(1, vh), nth(2, vh), nth(4, vh), mdst, msrcs, nth(0, bp), iv, spec, vty, fx, nth(5, vh))
        dps = xa_air_opt_loop_param_vars(dk[1], None)
        pwf_idx = spec[6]
        vh_args = (xa_air_opt_lv_set_nth(dps, pwf_idx, [sym("imm-i"), 1], 0, None) if (pwf_idx >= 0) else dps)
        dterm = xa_air_mk_term(
            "br",
            [head(all), [sym("blk-ref"), nth(1, vh), vh_args], [sym("blk-ref"), lp[5], dps]],
            None,
            None
        )
        return cons(
            xa_air_opt_loop_assemble(
                fn,
                fx,
                lp,
                {},
                [xa_air_opt_loop_disp_blk(dk, tail(all), dterm), nth(0, vh), head(vbody)],
                dk[0]
            ),
            nth(1, vh)
        )

# True when every non-header successor of body blocks `bids` is either in `body` or a terminal `trap` block.
def xa_air_opt_lv_closed_or_trap_p(bids, h, body, blocks, blkidx):
    if (bids is None):
        return True
    elif al_num_eq(head(bids), h):
        return xa_air_opt_lv_closed_or_trap_p(tail(bids), h, body, blocks, blkidx)
    elif al_truthy(xa_air_opt_lv_refs_in_or_trap_p(xa_air_opt_loop_blk_refs(al_vec_ref(blocks, head(bids))), body, blocks, blkidx)):
        return xa_air_opt_lv_closed_or_trap_p(tail(bids), h, body, blocks, blkidx)
    else:
        return None

# True when every block reference targets either a body block or a terminal `trap` block.
def xa_air_opt_lv_refs_in_or_trap_p(refs, body, blocks, blkidx):
    if (refs is None):
        return True
    else:
        tid = blkidx.get(nth(1, head(refs)))
        if (numberp(tid) and ((tid in body) or al_truthy(xa_air_opt_lv_trap_blk_p(tid, blocks)))):
            return xa_air_opt_lv_refs_in_or_trap_p(tail(refs), body, blocks, blkidx)
        else:
            return None

# Attempts SIMD auto-vectorization on one canonical unit-stride or 2x-unrolled loop `lp`: `(new-fn . vhdr-name)` or nil.
def xa_air_opt_lv_try_loop(fn, fx, lp, iv):
    step = (8 if al_truthy(iv[2]) else 1)
    s1_p = al_bool(al_num_eq(iv[5], step))
    s2_p = al_bool(al_num_eq(iv[5], al_wrap((2 * step))))
    hblk = al_vec_ref(fx[0], lp[0])
    closed = xa_air_opt_loop_closed_p(lp[2], lp[0], lp[1], fx[0], fx[1])
    closed_trap = (
        closed
        if al_truthy(closed)
        else xa_air_opt_lv_closed_or_trap_p(lp[2], lp[0], lp[1], fx[0], fx[1])
    )
    no_map = xa_air_opt_licm_tag_p(xa_air_fn_attrs(fn), "acr-preempt")
    if (not (al_eq(iv[8], sym("add")) and
        (al_truthy(s1_p) or al_truthy(s2_p)) and
        al_truthy(xa_air_opt_lv_pure_blk_p(hblk)))):
        return None
    elif al_truthy(s2_p):
        mm2 = (xa_air_opt_lv_match_flt_mm(lp, iv, fx) if al_truthy(closed) else None)
        if (not (mm2 is None)):
            return xa_air_opt_lv_emit_flt_mm(fn, fx, lp, iv, mm2)
        else:
            fr2 = (xa_air_opt_lv_try_f64_red(fn, fx, lp, iv) if al_truthy(closed) else None)
            if (not (fr2 is None)):
                return fr2
            elif al_truthy(no_map):
                return None
            else:
                return xa_air_opt_lv_s_try(fn, fx, lp, iv)
    else:
        s1 = (xa_air_opt_lv_match_beq(lp, iv, fx) if al_truthy(closed) else None)
        if (not (s1 is None)):
            return xa_air_opt_lv_emit_beq(fn, fx, lp, iv, s1)
        else:
            s2 = (xa_air_opt_lv_match_red_direct(lp, iv, fx) if al_truthy(closed) else None)
            if (not (s2 is None)):
                return xa_air_opt_lv_emit_i64_red(fn, fx, lp, iv, s2)
            else:
                s3 = (xa_air_opt_lv_match_red_chk61(lp, iv, fx) if al_truthy(closed_trap) else None)
                if (not (s3 is None)):
                    return xa_air_opt_lv_emit_i64_red(fn, fx, lp, iv, s3)
                else:
                    s4 = (xa_air_opt_lv_match_i32_sumdot(lp, iv, fx) if al_truthy(closed) else None)
                    if (not (s4 is None)):
                        r4 = (
                            xa_air_opt_lv_emit_u8_sdot(fn, fx, lp, iv, s4)
                            if al_eq(s4[0], sym("u8sdot"))
                            else xa_air_opt_lv_emit_i32_sumdot(fn, fx, lp, iv, s4)
                        )
                        if (not (r4 is None)):
                            return r4
                        elif al_truthy(no_map):
                            return None
                        else:
                            return xa_air_opt_lv_s_try(fn, fx, lp, iv)
                    else:
                        s5 = (xa_air_opt_lv_match_int_mm(lp, iv, fx) if al_truthy(closed_trap) else None)
                        if (not (s5 is None)):
                            return xa_air_opt_lv_emit_int_mm(fn, fx, lp, iv, s5)
                        else:
                            s6 = (xa_air_opt_lv_match_flt_mm(lp, iv, fx) if al_truthy(closed) else None)
                            if (not (s6 is None)):
                                return xa_air_opt_lv_emit_flt_mm(fn, fx, lp, iv, s6)
                            else:
                                s6b = (xa_air_opt_lv_try_f64_red(fn, fx, lp, iv) if al_truthy(closed) else None)
                                if (not (s6b is None)):
                                    return s6b
                                else:
                                    s7 = (
                                        xa_air_opt_lv_match_map(lp, iv, fx)
                                        if (al_truthy(closed) and (not al_truthy(no_map)))
                                        else None
                                    )
                                    if (not (s7 is None)):
                                        return xa_air_opt_lv_emit_map(fn, fx, lp, iv, s7)
                                    elif al_truthy(no_map):
                                        return None
                                    else:
                                        return xa_air_opt_lv_s_try(fn, fx, lp, iv)

# Tries vectorization on the headers `hdrs` (inner loops first): returns `(fn done real-p)` or nil.
def xa_air_opt_lv_try_hdrs(hdrs, fn, fx, done):
    if (hdrs is None):
        return None
    else:
        h = head(hdrs)
        hn = xa_air_blk_name(al_vec_ref(fx[0], h))
        bi = fx[1]
        key = ("vec:" + hn)
        skip = (
            al_bool((key in done)) or
            (
                al_bool(((hn + "_lf0") in bi)) or
                (
                    al_bool(((hn + "_lvd0") in bi)) or
                    (al_bool(((hn + "_lve0") in bi)) or al_bool(((hn + "_vec0") in bi)))
                )
            )
        )
        lp = (None if al_truthy(skip) else xa_air_opt_loop_rec(h, fx))
        iv = (None if (lp is None) else xa_air_opt_loop_iv(lp, fx))
        if al_truthy(skip):
            return xa_air_opt_lv_try_hdrs(tail(hdrs), fn, fx, map_put(done, key, True))
        elif ((iv is None) and (not (lp is None))):
            return xa_air_opt_lv_try_hdrs(tail(hdrs), fn, fx, map_put(done, key, True))
        elif ((not (lp is None)) and al_eq(lp[4], sym("entry"))):
            return [xa_air_opt_loop_canon_entry(fn, fx), done, None]
        else:
            r = (xa_air_opt_lv_u_try(fn, fx, h) if (lp is None) else xa_air_opt_lv_try_loop(fn, fx, lp, iv))
            if al_eq(r, sym("entry")):
                return [xa_air_opt_loop_canon_entry(fn, fx), done, None]
            elif ((r is None) or (not al_truthy(xa_air_opt_loop_fn_ok_p(head(r))))):
                return xa_air_opt_lv_try_hdrs(tail(hdrs), fn, fx, map_put(done, key, True))
            else:
                return [
                    head(r),
                    xa_air_opt_lv_done_vhs(map_put(done, key, True), (tail(r) if pairp(tail(r)) else [tail(r)])),
                    True
                ]

# `done` with the vectorization, strength-reduction and unrolling keys of every new vector header name of `vhs` set,
# so later phases leave the vector loops (both arms of a dual-width rewrite) alone.
def xa_air_opt_lv_done_vhs(done, vhs):
    if (vhs is None):
        return done
    else:
        return xa_air_opt_lv_done_vhs(map_put(map_put(map_put(done, ("vec:" + head(vhs)), True), ("lsr:" + head(vhs)), True), ("unroll:" + head(vhs)), True), tail(vhs))

# Runs loop `f64` box unboxing once, then SIMD auto-vectorization until no candidate remains or `left` is spent.
def xa_air_opt_loop_vec_phase(fn0, done0, cnt: int, left: int):
    ub_p = al_bool((not ("ubx" in done0)))
    fn1 = (xa_air_opt_lv_unbox_f64_fn(fn0, 8) if al_truthy(ub_p) else fn0)
    fn = (fn0 if al_eq(fn1, fn0) else xa_air_opt_l_fn_core(fn1))
    cnt1 = (cnt if al_eq(fn1, fn0) else al_wrap((cnt + 1)))
    done = (map_put(done0, "ubx", True) if al_truthy(ub_p) else done0)
    fx = (None if ((left <= 0) or (al_len(xa_air_fn_blocks(fn)) > 600)) else xa_air_opt_loop_fcx(fn))
    if (fx is None):
        return [fn, done, cnt1]
    else:
        r = xa_air_opt_lv_try_hdrs(xa_air_opt_licm_headers(fx[4], fx[6], None), fn, fx, done)
        if (r is None):
            return [fn, done, cnt1]
        else:
            return xa_air_opt_loop_vec_phase(nth(0, r), nth(1, r), (al_wrap((cnt1 + 1)) if al_truthy(nth(2, r)) else cnt1), al_wrap((left - 1)))

# Map fixtures over a loop-carried `dst`: `lp_fcarry` stores on every iteration (vectorized), `lp_fcond` skips the
# store on odd `i` and `lp_fswap` hands another vector back to the header (both must stay scalar).
def xa_air_opt_lv_st_src():
    return (xa_air_opt_lv_st_fn("lp_fcarry", "      (jump st))\n", "(hdr mv i2)") + xa_air_opt_lv_st_fn("lp_fcond", "      (= (bt i64) (l.and i (i 1)))\n      (= (on b1) (l.eq bt (i 0)))\n      (br on st (lat dv)))\n", "(hdr mv i2)") + xa_air_opt_lv_st_fn("lp_fswap", "      (jump st))\n", "(hdr a i2)") + xa_air_opt_lv_st_fn("lp_fslow", ("      (= (el i64) (l.load (type i64) e (i 3)))\n      (= (ok b1) (l.ult i el))\n      (br ok st slow))\n" + "    (block slow () (attrs cold)\n      (= (r val) (call.rt (sym rt_b_vec_ref) e e))\n      (jump st))\n"), "(hdr mv i2)") + xa_air_opt_lv_st_fmm("lp_amin", "(lat x a)", "      (ret cv)))\n") + xa_air_opt_lv_st_fmm("lp_fcache", "(lat x nl)", ("      (= (cb i64) (l.val.bits cv))\n      (= (cn b1) (l.eq cb (i 7)))\n      (br cn rebox back))\n" + "    (block rebox ()\n      (= (p ptr) (l.alloc (i 16) (i 4312)))\n      (l.store (type f64) p (i 8) acc)\n" + "      (= (bx val) (l.tag p (i 5)))\n      (ret bx))\n    (block back ()\n      (ret cv)))\n")))

# One 3-block `f64` minimum fixture named `name` whose winning edge is the block reference text `win` (the other edge
# keeps the accumulator and the second value `cv`, entered as the box `b` the accumulator loads) and whose exit block
# `done` holds the text `exit`.
def xa_air_opt_lv_st_fmm(name, win, exit):
    return ("  (func " + name + " ((a val ((kind f64-vec))) (n i64) (b val ((kind f64)))) -> (val)\n" + "    (attrs (effects read write alloc move hp trap div) loop-opt)\n" + "    (block entry ((a val ((kind f64-vec))) (n i64) (b val ((kind f64))))\n" + "      (= (b0 f64) (l.load (type f64) b (i 3)))\n" + "      (jump (hdr (i 0) b0 b)))\n" + "    (block hdr ((i i64) (acc f64) (cv val)) (attrs loop-header)\n" + "      (= (c b1) (l.lt i n))\n" + "      (br c body done))\n" + "    (block body ()\n" + "      (= (x f64) (l.loadx (type f64) a i (i 8) (i 11)))\n" + "      (= (i2 i64) (l.add i (i 1)))\n" + "      (= (lt b1) (l.fcmp (sym olt) x acc))\n" + "      (= (nl val) (h.const nil))\n" + "      (br lt " + win + " (lat acc cv)))\n" + "    (block lat ((m f64) (cc val))\n" + "      (jump (hdr i2 m cc)))\n" + "    (block done ()\n" + exit)

# One `dst[i] = a[i] * k` fixture named `name` (with a spare generic vector `e`): the `body` block text runs after
# the header guard, block `st` stores and jumps to the latch `lat`, whose back edge is the block reference text
# `back`.
def xa_air_opt_lv_st_fn(name, body, back):
    return ("  (func " + name + " ((d val ((kind f64-vec))) (a val ((kind f64-vec))) (e val ((kind vec))) (n i64) (k f64)) -> (val)\n" + "    (attrs (effects read write alloc move hp trap div) loop-opt)\n" + "    (block entry ((d val ((kind f64-vec))) (a val ((kind f64-vec))) (e val ((kind vec))) (n i64) (k f64))\n" + "      (jump (hdr d (i 0))))\n" + "    (block hdr ((dv val ((kind f64-vec))) (i i64)) (attrs loop-header)\n" + "      (= (c b1) (l.lt i n))\n" + "      (br c body done))\n" + "    (block body ()\n" + body + "    (block st ()\n" + "      (= (xa f64) (l.loadx (type f64) a i (i 8) (i 11)))\n" + "      (= (xm f64) (l.fmul xa k))\n" + "      (l.storex (type f64) dv i (i 8) (i 11) xm)\n" + "      (jump (lat dv)))\n" + "    (block lat ((mv val ((kind f64-vec))))\n" + "      (= (i2 i64) (l.add i (i 1)))\n" + "      (jump " + back + "))\n" + "    (block done ()\n" + "      (ret dv)))\n")

# Carried-`dst` map (a dual-width `f64` map whose stripped form is the 2-lane loop), cold-call map, second-value
# min/max, and soundness guard checks over the transformed loop self-test module `m`: nil when all pass, else
# failures.
def xa_air_opt_lv_st_checks(m):
    return xa_air_opt_licm_st_fails(
        [
            xa_air_opt_licm_st_check(
                (
                    xa_air_opt_lv_st_dual_ok(m, "lp_fcarry", 2, 1)
                    if al_num_eq(xa_air_opt_loop_st_n(m, "lp_fcarry", "v.mul"), 2)
                    else None
                ),
                "loop-vec-carried-map"
            ),
            xa_air_opt_licm_st_check(
                al_bool(al_num_eq(xa_air_opt_loop_st_n(m, "lp_fcond", "v.mul"), 0)),
                "loop-vec-cond-store-kept"
            ),
            xa_air_opt_licm_st_check(
                al_bool(al_num_eq(xa_air_opt_loop_st_n(m, "lp_fswap", "v.mul"), 0)),
                "loop-vec-swapped-dst-kept"
            ),
            xa_air_opt_licm_st_check(
                al_bool(al_num_eq(xa_air_opt_loop_st_n(m, "lp_fslow", "v.mul"), 0)),
                "loop-vec-cold-call-kept"
            ),
            xa_air_opt_licm_st_check(
                al_bool(al_num_eq(xa_air_opt_loop_st_n(m, "lp_amin", "v.min"), 0)),
                "loop-vec-fmm-carry-kept"
            ),
            xa_air_opt_licm_st_check(
                al_bool(al_num_eq(xa_air_opt_loop_st_n(m, "lp_fcache", "v.min"), 1)),
                "loop-vec-fmm-cache"
            ),
            xa_air_opt_licm_st_check(xa_air_opt_lv_st_sar_ovf_ok_p(), "loop-sar-u-ovf-kept"),
            xa_air_opt_licm_st_check(xa_air_opt_lv_st_vsum_dom_ok_p(), "vsum-jump-dom-kept")
        ],
        None
    )

# Verify `xa-air-opt-loop-fn` does not BCE-version `(l.sub (l.sar (l.add x 80) 3) base)` where `x + 80` can wrap.
# local
def xa_air_opt_lv_st_sar_ovf_ok_p():
    s = "(air-module m (func f ((v val ((kind u8-vec))) (i0 val (fix)) (lim val (fix)) (base i64)) -> (i64) (attrs loop-opt) (block entry ((v val ((kind u8-vec))) (i0 val (fix)) (lim val (fix)) (base i64)) (= (ln i64) (l.load (type i64) v (i 3))) (jump hdr i0 (i 0))) (block hdr ((bi val (fix)) (acc i64)) (attrs loop-header) (= (x i64) (l.val.bits bi)) (= (lm i64) (l.val.bits lim)) (= (c b1) (l.lt x lm)) (br c bd done)) (block bd () (= (x1 i64) (l.add x (i 80))) (= (u1 i64) (l.sar x1 (i 3))) (= (idx i64) (l.sub u1 base)) (= (ok b1) (l.ult idx ln)) (br ok rd oob)) (block rd () (= (b i8) (l.loadx (type i8) v idx (i 1) (i 11))) (= (bu i64) (l.zext (type i64) b)) (= (nacc i64) (l.add acc bu)) (= (nx i64) (l.add x (i 8))) (= (nbi val) (l.fix.word nx) (attr tag0 t)) (jump hdr nbi nacc)) (block oob () (attrs cold) (trap (sym bounds))) (block done () (ret acc))))"
    m0 = tail(xa_air_parse_mod(head(xa_std_parse_lisp(s))))
    f1 = xa_air_opt_loop_fn(head(xa_air_mod_funcs(m0)))
    return al_bool(al_num_eq(xa_air_opt_loop_st_count(
        xa_air_fn_blocks(f1),
        0,
        al_len(xa_air_fn_blocks(f1)),
        sym("loop-header"),
        0
    ), 1))

# Verify `xa-air-opt-licm-vsum-fn` does not clone a `jump` exit block when the post-loop block uses header/exit defs.
# local
def xa_air_opt_lv_st_vsum_dom_ok_p():
    s = "(air-module m (func f ((v val ((kind u8-vec))) (n i64) (acc0 i64)) -> (i64) (attrs (effects read write alloc move hp trap div) loop-opt) (block entry ((v val ((kind u8-vec))) (n i64) (acc0 i64)) (jump hdr (i 0) acc0)) (block hdr ((i i64) (acc i64)) (attrs loop-header) (= (c b1) (l.ge i n)) (br c ex bd)) (block ex () (= (ev i64) (l.add acc (i 7))) (jump after)) (block after () (= (out i64) (l.add ev i)) (ret out)) (block bd () (= (s val) (call.rt (sym rt_b_u8_vec_sum) v)) (= (sw i64) (l.val.bits s)) (= (su i64) (l.sar sw (i 3))) (= (nacc i64) (l.add acc su)) (= (ni i64) (l.add i (i 1))) (jump hdr ni nacc))))"
    m0 = tail(xa_air_parse_mod(head(xa_std_parse_lisp(s))))
    f0 = head(xa_air_mod_funcs(m0))
    f1 = xa_air_opt_licm_vsum_fn(f0)
    m1 = xa_air_mk_mod(xa_air_mod_name(m0), xa_air_mod_attrs(m0), xa_air_mod_data(m0), [f1])
    return (head(xa_air_verify_mod(m1)) if al_eq(f1, f0) else None)

# Top-level `'u` linear form `(1 nil nil q+c)` for `(l.sar (l.add|l.sub X (8*q)) 3)` or that shift plus/minus a small
# constant `|c| <= 2^20` (no invariant terms or negative scale, so `0 <= u + q + c < len` guarantees `X + 8*q` never
# wraps).
def xa_air_opt_loop_idx_sar_u(i, iv, fx):
    op = xa_air_opt_loop_def_op(i, fx)
    as_ = xa_air_opt_loop_def_args(i, fx)
    if (not al_num_eq(xa_list_len(as_), 2)):
        return None
    elif (al_equal(op, "l.sar") and al_equal(xa_air_opt_loop_imm(nth(1, as_)), 3)):
        return xa_air_opt_loop_lin_sar_u(nth(0, as_), iv, fx)
    elif (al_equal(op, "l.add") or al_equal(op, "l.sub")):
        sub_p = al_equal(op, "l.sub")
        a0 = nth(0, as_)
        a1 = nth(1, as_)
        k0 = xa_air_opt_loop_imm(a0)
        k1 = xa_air_opt_loop_imm(a1)
        sr = (cons(a0, ((0 - k1) if al_truthy(sub_p) else k1)) if (numberp(k1) and (k1 >= -1048576) and (k1 <= 1048576)) else (cons(a1, k0) if ((not al_truthy(sub_p)) and numberp(k0) and (k0 >= -1048576) and (k0 <= 1048576)) else None))
        base = (None if (sr is None) else xa_air_opt_loop_idx_sar_u_base(head(sr), iv, fx))
        if (base is None):
            return None
        else:
            return [1, None, None, al_wrap((nth(3, base) + tail(sr)))]
    else:
        return None

# Unwrap `(l.sar x 3)` into `xa-air-opt-loop-lin-sar-u`, else nil.
# local
def xa_air_opt_loop_idx_sar_u_base(a, iv, fx):
    as_ = xa_air_opt_loop_def_args(a, fx)
    if (al_equal(xa_air_opt_loop_def_op(a, fx), "l.sar") and
        al_num_eq(xa_list_len(as_), 2) and
        al_equal(xa_air_opt_loop_imm(nth(1, as_)), 3)):
        return xa_air_opt_loop_lin_sar_u(nth(0, as_), iv, fx)
    else:
        return None

# Linear form `(1 nil nil q)` in `'u` for `(l.sar (l.add|l.sub X (8*q)) 3)` over a tagged IV `X` (`|q| <= 2^20`),
# unifying multi-word byte offsets (`bytes-u32-at s (+ i 4)` first & last-byte checks) into one BCE group.
def xa_air_opt_loop_lin_sar_u(x, iv, fx):
    op = xa_air_opt_loop_def_op(x, fx)
    as_ = xa_air_opt_loop_def_args(x, fx)
    sub_p = al_equal(op, "l.sub")
    if (not ((al_equal(op, "l.add") or al_truthy(sub_p)) and al_num_eq(xa_list_len(as_), 2))):
        return None
    else:
        a0 = nth(0, as_)
        a1 = nth(1, as_)
        k0 = xa_air_opt_loop_imm(a0)
        k1 = xa_air_opt_loop_imm(a1)
        pn = iv[1]
        k = (((0 - k1) if al_truthy(sub_p) else k1) if (numberp(k1) and al_truthy(xa_air_opt_loop_x_p(a0, pn, True, fx))) else (k0 if ((not al_truthy(sub_p)) and numberp(k0) and al_truthy(xa_air_opt_loop_x_p(a1, pn, True, fx))) else None))
        if (numberp(k) and al_num_eq((k & 7), 0)):
            q = (k >> 3)
            if ((q >= -1048576) and (q <= 1048576)):
                return [1, None, None, q]
            else:
                return None
        else:
            return None

# Collect all single-result `i64` SSA instruction defs across every block in the function (excluding block params).
def xa_air_s3_collect_defs(blocks: list[Any], b: int, nb: int, def_m):
    if (b >= nb):
        return def_m
    else:
        insts = xa_air_blk_insts(al_vec_ref(blocks, b))
        return xa_air_s3_collect_defs(blocks, al_wrap((b + 1)), nb, xa_air_s3_collect_insts(insts, 0, al_len(insts), def_m))

# local
def xa_air_s3_collect_insts(insts: list[Any], i: int, n: int, def_m):
    if (i >= n):
        return def_m
    else:
        ins = al_vec_ref(insts, i)
        ds = xa_air_inst_dsts(ins)
        return xa_air_s3_collect_insts(insts, al_wrap((i + 1)), n, (
            map_put(def_m, xa_air_v_dst_name(head(ds)), ins)
            if (pairp(ds) and (tail(ds) is None) and al_equal(str(xa_air_v_dst_type(head(ds))), "i64"))
            else def_m
        ))

# Bounded 3-round unsigned bit-width propagation over function-wide `def-m` (monotone, no phi cycles).
def xa_air_s3_prop_uw(blocks: list[Any], rounds: int, uw_m, valtbl):
    if (rounds <= 0):
        return uw_m
    else:
        return xa_air_s3_prop_uw(blocks, al_wrap((rounds - 1)), xa_air_s3_uw_blks(blocks, 0, al_len(blocks), uw_m, valtbl), valtbl)

# local
def xa_air_s3_uw_blks(blocks: list[Any], b: int, nb: int, uw_m, valtbl):
    if (b >= nb):
        return uw_m
    else:
        insts = xa_air_blk_insts(al_vec_ref(blocks, b))
        return xa_air_s3_uw_blks(blocks, al_wrap((b + 1)), nb, xa_air_s3_uw_insts(insts, 0, al_len(insts), uw_m, valtbl), valtbl)

# local
def xa_air_s3_uw_insts(insts: list[Any], i: int, n: int, uw_m, valtbl):
    if (i >= n):
        return uw_m
    else:
        ins = al_vec_ref(insts, i)
        ds = xa_air_inst_dsts(ins)
        if (pairp(ds) and (tail(ds) is None) and al_equal(str(xa_air_v_dst_type(head(ds))), "i64")):
            d0 = xa_air_v_dst_name(head(ds))
            nw = xa_air_s3_inst_uw(str(xa_air_inst_op(ins)), xa_air_inst_args(ins), uw_m, valtbl)
            cur = uw_m.get(d0)
            return xa_air_s3_uw_insts(insts, al_wrap((i + 1)), n, (map_put(uw_m, d0, nw) if ((nw >= 0) and (nw < 64) and ((cur is None) or (nw < cur))) else uw_m), valtbl)
        else:
            return xa_air_s3_uw_insts(insts, al_wrap((i + 1)), n, uw_m, valtbl)

# True when `op` is a signed/equality 64-bit integer comparison safe for `shl 3` cancellation under `fits60`.
def xa_air_s3_cmp_op_p(op):
    return (
        al_equal(op, "l.eq") or
        (
            al_equal(op, "l.ne") or
            (
                al_equal(op, "l.lt") or
                (al_equal(op, "l.le") or (al_equal(op, "l.gt") or al_equal(op, "l.ge")))
            )
        )
    )

# Match `(l.shl x (i 3))` with `fits60(x)` -> `x`, else nil.
def xa_air_s3_shl3_fit(v, def_m, uw_m, valtbl):
    ins = def_m.get(v)
    if (ins is None):
        return None
    else:
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        if (al_equal(op, "l.shl") and
            pairp(as_) and
            pairp(tail(as_)) and
            (tail(tail(as_)) is None) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(1, as_)), 3) and
            al_truthy(xa_air_s3_fits60_p(xa_air_v_op_arg1(nth(0, as_)), def_m, uw_m, valtbl))):
            return xa_air_v_op_arg1(nth(0, as_))
        else:
            return None

# Match `(l.and (l.shl x (i 3)) (i M))` (either order) with `M >= 0` and `(M & 7) == 0` -> `(cons x (fxshr M 3))`.
def xa_air_s3_and_shl3(v, def_m):
    ins = def_m.get(v)
    if (ins is None):
        return None
    else:
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        if (not (al_equal(op, "l.and") and pairp(as_) and pairp(tail(as_)) and (tail(tail(as_)) is None))):
            return None
        else:
            t0 = xa_air_v_op_tag(nth(0, as_))
            t1 = xa_air_v_op_tag(nth(1, as_))
            vp = (cons(xa_air_v_op_arg1(nth(0, as_)), xa_air_v_op_arg1(nth(1, as_))) if (al_eq(t0, sym("var")) and al_eq(t1, sym("imm-i"))) else (cons(xa_air_v_op_arg1(nth(1, as_)), xa_air_v_op_arg1(nth(0, as_))) if (al_eq(t1, sym("var")) and al_eq(t0, sym("imm-i"))) else None))
            if (vp is None):
                return None
            else:
                m = tail(vp)
                sins = def_m.get(head(vp))
                if (al_truthy(xa_air_s3_fixnum_p(m)) and
                    (m >= 0) and
                    al_num_eq((m & 7), 0) and
                    (not (sins is None)) and
                    al_equal(str(xa_air_inst_op(sins)), "l.shl") and
                    al_truthy((
                        lambda sas:
                            (
                                pairp(sas) and
                                (
                                    pairp(tail(sas)) and
                                    (
                                        al_bool((tail(tail(sas)) is None)) and
                                        (
                                            al_eq(xa_air_v_op_tag(nth(0, sas)), sym("var")) and
                                            (
                                                al_eq(xa_air_v_op_tag(nth(1, sas)), sym("imm-i")) and
                                                al_equal(xa_air_v_op_arg1(nth(1, sas)), 3)
                                            )
                                        )
                                    )
                                )
                            )
                    )(xa_air_inst_args(sins)))):
                    return cons(xa_air_v_op_arg1(nth(0, xa_air_inst_args(sins))), (m >> 3))
                else:
                    return None

# Peel up to `d` invariant `l.add` addends and optional +1 lane step from `idx` down to the IV: `(invs . delta)` or nil.
def xa_air_opt_lv_fr_peel_idx(idx, iv, lp, fx, invs, delta: int, d: int):
    pn = iv[1]
    pval = iv[2]
    unit = (8 if al_truthy(pval) else 1)
    if ((al_truthy(pval) and al_truthy(xa_air_opt_loop_x_p(idx, pn, True, fx))) or
        ((not al_truthy(pval)) and al_truthy(xa_air_opt_loop_u_p(idx, pn, None, fx)))):
        if (al_num_eq(delta, 0) or al_num_eq(delta, 1)):
            return cons(reverse(invs), delta)
        else:
            return None
    elif (d <= 0):
        return None
    elif (al_equal(xa_air_opt_loop_def_op(idx, fx), "l.add") and
        al_num_eq(xa_list_len(xa_air_opt_loop_def_args(idx, fx)), 2)):
        as_ = xa_air_opt_loop_def_args(idx, fx)
        a0 = nth(0, as_)
        a1 = nth(1, as_)
        k0 = xa_air_opt_loop_imm(a0)
        k1 = xa_air_opt_loop_imm(a1)
        if al_equal(k1, unit):
            return xa_air_opt_lv_fr_peel_idx(a0, iv, lp, fx, invs, al_wrap((delta + 1)), al_wrap((d - 1)))
        elif al_equal(k0, unit):
            return xa_air_opt_lv_fr_peel_idx(a1, iv, lp, fx, invs, al_wrap((delta + 1)), al_wrap((d - 1)))
        elif al_truthy(xa_air_opt_loop_inv_i64_p(a1, lp, fx)):
            return xa_air_opt_lv_fr_peel_idx(a0, iv, lp, fx, cons(a1, invs), delta, al_wrap((d - 1)))
        elif al_truthy(xa_air_opt_loop_inv_i64_p(a0, lp, fx)):
            return xa_air_opt_lv_fr_peel_idx(a1, iv, lp, fx, cons(a0, invs), delta, al_wrap((d - 1)))
        else:
            return None
    else:
        return None

# Match `(l.loadx (type f64) base idx sc 11|19)` from invariant `f64-vec`: `(list base invs delta)` or nil.
def xa_air_opt_lv_fr_ld(op, lp, iv, fx):
    ins = (xa_air_opt_loop_def(nth(1, op), fx) if al_truthy(xa_air_opt_licm_var_p(op)) else None)
    as_ = (
        xa_air_inst_args(ins)
        if ((not (ins is None)) and al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.loadx"))
        else None
    )
    sc = (xa_air_opt_loop_imm(nth(3, as_)) if al_num_eq(xa_list_len(as_), 5) else None)
    disp = (xa_air_opt_loop_imm(nth(4, as_)) if al_num_eq(xa_list_len(as_), 5) else None)
    want_sc = (1 if al_truthy(iv[2]) else 8)
    d0 = (0 if al_equal(disp, 11) else (1 if al_equal(disp, 19) else -1))
    if ((d0 >= 0) and
        al_equal(sc, want_sc) and
        pairp(nth(0, as_)) and
        al_eq(head(nth(0, as_)), sym("imm-type")) and
        al_equal(str(nth(1, nth(0, as_))), "f64") and
        al_truthy(xa_air_opt_licm_var_p(nth(1, as_))) and
        al_truthy(xa_air_opt_loop_kind_p(xa_air_opt_licm_facts_of(nth(1, nth(1, as_)), fx[2]), "f64-vec")) and
        al_truthy(xa_air_opt_loop_inv_p(nth(1, as_), lp, fx))):
        p = xa_air_opt_lv_fr_peel_idx(nth(2, as_), iv, lp, fx, None, d0, 4)
        if (p is None):
            return None
        else:
            return [nth(1, as_), head(p), tail(p)]
    else:
        return None

# Match a pure `f64` per-lane expression tree at lane `delta` (depth <= 6): `'ld`, `'sc`, `'un`, `'bin`, or `'fma`.
def xa_air_opt_lv_fr_tree(op, delta: int, lp, iv, fx, d: int):
    if ((d > 6) or
        (not al_truthy(xa_air_opt_licm_var_p(op))) or
        (not al_equal(xa_air_opt_licm_type_of(nth(1, op), fx[2]), "f64"))):
        return None
    elif al_truthy((
        lambda ld:
            (al_bool((not (ld is None))) and al_bool(al_num_eq(nth(2, ld), delta)))
    )(xa_air_opt_lv_fr_ld(op, lp, iv, fx))):
        ld = xa_air_opt_lv_fr_ld(op, lp, iv, fx)
        return [sym("ld"), nth(0, ld), nth(1, ld)]
    elif (al_truthy(xa_air_opt_loop_inv_p(op, lp, fx)) or
        (al_equal(xa_air_opt_loop_def_op(op, fx), "l.bitcast") and
            al_num_eq(xa_list_len(xa_air_opt_loop_def_args(op, fx)), 2) and
            numberp(xa_air_opt_loop_imm(nth(1, xa_air_opt_loop_def_args(op, fx)))))):
        return [sym("sc"), op]
    else:
        return xa_air_opt_lv_fr_tree_op(op, delta, lp, iv, fx, d)

# Arithmetic node case of `xa-air-opt-lv-fr-tree` (mutual helper, zero non-tail self-recursion).
def xa_air_opt_lv_fr_tree_op(op, delta: int, lp, iv, fx, d: int):
    iop = xa_air_opt_loop_def_op(op, fx)
    as_ = xa_air_opt_loop_def_args(op, fx)
    vop = xa_air_opt_lv_map_vop(iop, "f64")
    site = xa_air_opt_licm_site(nth(1, op), fx[2], fx[0])
    if ((vop is None) or
        al_equal(vop, "v.min") or
        al_equal(vop, "v.max") or
        (site is None) or
        (not (nth(0, site) in lp[1]))):
        return None
    elif (al_equal(vop, "v.sqrt") and al_num_eq(xa_list_len(as_), 1)):
        tx = xa_air_opt_lv_fr_tree(nth(0, as_), delta, lp, iv, fx, al_wrap((d + 1)))
        if al_truthy(tx):
            return [sym("un"), vop, tx]
        else:
            return None
    elif (al_equal(vop, "v.fma") and al_num_eq(xa_list_len(as_), 3)):
        tx = xa_air_opt_lv_fr_tree(nth(0, as_), delta, lp, iv, fx, al_wrap((d + 1)))
        ty = (
            xa_air_opt_lv_fr_tree(nth(1, as_), delta, lp, iv, fx, al_wrap((d + 1)))
            if al_truthy(tx)
            else None
        )
        tz = (
            xa_air_opt_lv_fr_tree(nth(2, as_), delta, lp, iv, fx, al_wrap((d + 1)))
            if al_truthy(ty)
            else None
        )
        if al_truthy(tz):
            return [sym("fma"), tx, ty, tz]
        else:
            return None
    elif al_num_eq(xa_list_len(as_), 2):
        tx = xa_air_opt_lv_fr_tree(nth(0, as_), delta, lp, iv, fx, al_wrap((d + 1)))
        ty = (
            xa_air_opt_lv_fr_tree(nth(1, as_), delta, lp, iv, fx, al_wrap((d + 1)))
            if al_truthy(tx)
            else None
        )
        if al_truthy(ty):
            return [sym("bin"), vop, tx, ty]
        else:
            return None
    else:
        return None

# Collect `(list lds scs has-ld nops)` from tree worklist `wl` (deduplicated).
def xa_air_opt_lv_fr_scan(wl, lds, scs, has_ld, nops: int):
    if (wl is None):
        return [lds, scs, has_ld, nops]
    else:
        nd = head(wl)
        tg = (head(nd) if pairp(nd) else None)
        if al_eq(tg, sym("ld")):
            lk = cons(nth(1, nd), nth(2, nd))
            return xa_air_opt_lv_fr_scan(tail(wl), (lds if al_truthy(xa_air_opt_lv_mem_op_p(lk, lds)) else cons(lk, lds)), scs, True, nops)
        elif al_eq(tg, sym("sc")):
            s = nth(1, nd)
            return xa_air_opt_lv_fr_scan(tail(wl), lds, (scs if al_truthy(xa_air_opt_lv_mem_op_p(s, scs)) else cons(s, scs)), has_ld, nops)
        elif al_eq(tg, sym("un")):
            return xa_air_opt_lv_fr_scan(cons(nth(2, nd), tail(wl)), lds, scs, has_ld, al_wrap((nops + 1)))
        elif al_eq(tg, sym("bin")):
            return xa_air_opt_lv_fr_scan(cons(nth(2, nd), cons(nth(3, nd), tail(wl))), lds, scs, has_ld, al_wrap((nops + 1)))
        elif al_eq(tg, sym("fma")):
            return xa_air_opt_lv_fr_scan(cons(nth(1, nd), cons(nth(2, nd), cons(nth(3, nd), tail(wl)))), lds, scs, has_ld, al_wrap((nops + 1)))
        else:
            return xa_air_opt_lv_fr_scan(tail(wl), lds, scs, has_ld, nops)

# True when latch arg `la` unconditionally resets cache param `cnm` to `nil` and `cnm` has no in-loop uses (2 exit uses).
def xa_air_opt_lv_fr_cache_la_ok_p(la, cnm, fx):
    blocks = fx[0]
    return (
        al_equal(xa_air_opt_loop_def_op(la, fx), "h.const") and
        (
            al_equal(xa_air_opt_loop_def_args(la, fx), [[sym("imm-nil")]]) and
            al_bool(al_num_eq(xa_air_opt_lv_var_uses(blocks, 0, al_len(blocks), [sym("var"), cnm], 0), 2))
        )
    )

# Classify header params `hps[k..]`: returns `(accs . cidxs)` when every param is IV, invariant, proven cache, or `f64` acc.
def xa_air_opt_lv_fr_params(hps, k: int, iv, lp, cmap, fx, accs, cidxs):
    if (hps is None):
        return cons(reverse(accs), reverse(cidxs))
    else:
        p = head(hps)
        pn = nth(0, p)
        la = nth(k, lp[6])
        if (al_num_eq(k, iv[0]) or al_equal(la, [sym("var"), pn])):
            return xa_air_opt_lv_fr_params(tail(hps), al_wrap((k + 1)), iv, lp, cmap, fx, accs, cidxs)
        elif ((k in cmap) and al_truthy(xa_air_opt_lv_fr_cache_la_ok_p(la, pn, fx))):
            return xa_air_opt_lv_fr_params(tail(hps), al_wrap((k + 1)), iv, lp, cmap, fx, accs, cons(k, cidxs))
        elif al_equal(nth(1, p), "f64"):
            return xa_air_opt_lv_fr_params(tail(hps), al_wrap((k + 1)), iv, lp, cmap, fx, cons(k, accs), cidxs)
        else:
            return None

# Match Mode A update of `f64` acc `(k, pn)` at lane `delta`: `('ufma tx ty)` or `('ubin vop af t)` or nil.
def xa_air_opt_lv_fr_upd_a(la, pn, delta: int, lp, iv, fx):
    op = xa_air_opt_loop_def_op(la, fx)
    as_ = xa_air_opt_loop_def_args(la, fx)
    av = [sym("var"), pn]
    if (al_equal(op, "l.fma") and al_num_eq(xa_list_len(as_), 3) and al_equal(nth(2, as_), av)):
        tx = xa_air_opt_lv_fr_tree(nth(0, as_), delta, lp, iv, fx, 0)
        ty = (xa_air_opt_lv_fr_tree(nth(1, as_), delta, lp, iv, fx, 0) if al_truthy(tx) else None)
        if (al_truthy(tx) and
            al_truthy(ty) and
            al_truthy(nth(2, xa_air_opt_lv_fr_scan([tx, ty], None, None, None, 0)))):
            return [sym("ufma"), tx, ty]
        else:
            return None
    elif (al_num_eq(xa_list_len(as_), 2) and
        (al_equal(op, "l.fadd") or al_equal(op, "l.fsub") or al_equal(op, "l.fmul"))):
        vop = xa_air_opt_lv_map_vop(op, "f64")
        af = al_equal(nth(0, as_), av)
        bs = al_equal(nth(1, as_), av)
        t0 = (xa_air_opt_lv_fr_tree(nth(1, as_), delta, lp, iv, fx, 0) if (al_truthy(af) and (not al_truthy(bs))) else (xa_air_opt_lv_fr_tree(nth(0, as_), delta, lp, iv, fx, 0) if (al_truthy(bs) and (not al_truthy(af))) else None))
        if (al_truthy(t0) and al_truthy(nth(2, xa_air_opt_lv_fr_scan([t0], None, None, None, 0)))):
            return [sym("ubin"), vop, af, t0]
        else:
            return None
    else:
        return None

# Partition `accs` into `(d0-list . d1-list)` of `(k . upd)` for Mode A, or nil.
def xa_air_opt_lv_fr_split_a(accs, hps, lp, iv, fx, d0, d1):
    if (accs is None):
        return cons(reverse(d0), reverse(d1))
    else:
        k = head(accs)
        pn = nth(0, nth(k, hps))
        la = nth(k, lp[6])
        u0 = xa_air_opt_lv_fr_upd_a(la, pn, 0, lp, iv, fx)
        u1 = (None if al_truthy(u0) else xa_air_opt_lv_fr_upd_a(la, pn, 1, lp, iv, fx))
        if (not (u0 is None)):
            return xa_air_opt_lv_fr_split_a(tail(accs), hps, lp, iv, fx, cons(cons(k, u0), d0), d1)
        elif (not (u1 is None)):
            return xa_air_opt_lv_fr_split_a(tail(accs), hps, lp, iv, fx, d0, cons(cons(k, u1), d1))
        else:
            return None

# Pair every `(k0 . upd)` in `d0` with an unused matching `(k1 . upd)` in `d1`: list of `(list k0 k1 upd)` or nil.
def xa_air_opt_lv_fr_pair_a(d0, d1, used, acc):
    if (d0 is None):
        if al_num_eq(al_len(used), xa_list_len(d1)):
            return reverse(acc)
        else:
            return None
    else:
        m = xa_air_opt_lv_fr_find_a(tail(head(d0)), d1, used)
        if (m is None):
            return None
        else:
            return xa_air_opt_lv_fr_pair_a(tail(d0), d1, map_put(used, m, True), cons([head(head(d0)), m, tail(head(d0))], acc))

# Find first unused `(k1 . u1)` in `d1` with `u1 == want`, returning `k1` or nil.
def xa_air_opt_lv_fr_find_a(want, d1, used):
    if (d1 is None):
        return None
    elif ((not (head(head(d1)) in used)) and al_equal(tail(head(d1)), want)):
        return head(head(d1))
    else:
        return xa_air_opt_lv_fr_find_a(want, tail(d1), used)

# Match Mode B updates for `accs` (`step = 1`, `2..4` accs): list of `(list k sop af tree)` or nil.
def xa_air_opt_lv_fr_match_b(accs, hps, lp, iv, fx, out):
    if (accs is None):
        return reverse(out)
    else:
        k = head(accs)
        pn = nth(0, nth(k, hps))
        av = [sym("var"), pn]
        la = nth(k, lp[6])
        op = xa_air_opt_loop_def_op(la, fx)
        as_ = xa_air_opt_loop_def_args(la, fx)
        ok = (al_bool(al_num_eq(xa_list_len(as_), 2)) and (al_equal(op, "l.fadd") or al_equal(op, "l.fsub")))
        af = (al_equal(nth(0, as_), av) if al_truthy(ok) else None)
        bs = ((al_equal(op, "l.fadd") and al_equal(nth(1, as_), av)) if al_truthy(ok) else None)
        t0 = (xa_air_opt_lv_fr_tree(nth(1, as_), 0, lp, iv, fx, 0) if (al_truthy(af) and (not al_truthy(bs))) else (xa_air_opt_lv_fr_tree(nth(0, as_), 0, lp, iv, fx, 0) if (al_truthy(bs) and (not al_truthy(af))) else None))
        if (al_truthy(t0) and al_truthy(nth(2, xa_air_opt_lv_fr_scan([t0], None, None, None, 0)))):
            return xa_air_opt_lv_fr_match_b(tail(accs), hps, lp, iv, fx, cons([k, op, af, t0], out))
        else:
            return None

