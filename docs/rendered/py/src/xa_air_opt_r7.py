# [Alien pure view (python) | 83 fns, 0 structs | 0 effectful]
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

# AIR-L verifier helper for `v.pack` / `v.packh` (hosted in `xa_air_opt_r7` to keep `xa_air_verify` under 3000 LOC).
def xa_air_v_check_pack(opstr: str, ndsts: int, d0ty, args, valtbl, fn_name, blk_name, src, errs):
    has_ty = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
    mty = (xa_air_v_op_arg1(head(args)) if al_truthy(has_ty) else None)
    a0 = (nth(1, args) if (al_truthy(has_ty) and al_num_eq(xa_list_len(args), 3)) else None)
    a1 = (nth(2, args) if (al_truthy(has_ty) and al_num_eq(xa_list_len(args), 3)) else None)
    t0 = (None if (a0 is None) else xa_air_v_op_type(a0, valtbl))
    t1 = (None if (a1 is None) else xa_air_v_op_type(a1, valtbl))
    e1 = (
        errs
        if (al_num_eq(ndsts, 1) and
            al_truthy(has_ty) and
            al_truthy(xa_air_v_vec_type_p(d0ty)) and
            al_equal(str(nth(1, d0ty)), "f64") and
            (al_equal(nth(2, d0ty), 2) or (al_equal(opstr, "v.pack") and al_equal(nth(2, d0ty), 4))) and
            al_truthy(xa_air_type_eq_p(d0ty, mty)))
        else xa_air_v_push_err(
            errs,
            fn_name,
            blk_name,
            src,
            (opstr + " must produce (vec f64 2|4) matching imm-type")
        )
    )
    v2ty = [sym("vec"), "f64", 2]
    ok_lanes = ((
        (
            (xa_air_type_eq_p(t1, v2ty) if al_truthy(xa_air_type_eq_p(t0, v2ty)) else None)
            if (not (t1 is None))
            else None
        )
        if (not (t0 is None))
        else None
    ) if al_equal(opstr, "v.packh") else ((
        (
            (xa_air_type_eq_p(t1, v2ty) if al_truthy(xa_air_type_eq_p(t0, v2ty)) else None)
            if (not (t1 is None))
            else None
        )
        if (not (t0 is None))
        else None
    ) if (al_truthy(xa_air_v_vec_type_p(d0ty)) and al_equal(nth(2, d0ty), 4)) else (
        (
            (
                True
                if (al_equal(str(t0), "f64") and al_equal(str(t1), "f64"))
                else (xa_air_type_eq_p(t1, v2ty) if al_truthy(xa_air_type_eq_p(t0, v2ty)) else None)
            )
            if (not (t1 is None))
            else None
        )
        if (not (t0 is None))
        else None
    )))
    if al_truthy(ok_lanes):
        return e1
    else:
        return xa_air_v_push_err(e1, fn_name, blk_name, src, (opstr + " operand type mismatch"))

# True when `vnm:i64` is directly defined by `(= (vnm i64) (l.sext (type i64) x:i32))` in `blocks`.
# local
def xa_air_r16fw_sext32_p(vnm: str, valtbl, blocks: list[Any]) -> bool:
    se = valtbl.get(vnm)
    sb = (-1 if (se is None) else nth(3, se))
    si = (-1 if (se is None) else nth(4, se))
    return (
        (
            (
                (
                    (
                        lambda sins:
                            (
                                lambda sas:
                                    (
                                        al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(sins)), "l.sext") and
                                        (
                                            al_bool(al_num_eq(xa_list_len(sas), 2)) and
                                            (
                                                al_eq(xa_air_v_op_tag(nth(0, sas)), sym("imm-type")) and
                                                (
                                                    al_equal(str(xa_air_v_op_arg1(nth(0, sas))), "i64") and
                                                    (
                                                        al_eq(xa_air_v_op_tag(nth(1, sas)), sym("var")) and
                                                        al_equal(str(xa_air_v_op_type(nth(1, sas), valtbl)), "i32")
                                                    )
                                                )
                                            )
                                        )
                                    )
                            )(xa_air_inst_args(sins))
                    )(al_vec_ref(xa_air_blk_insts(al_vec_ref(blocks, sb)), si))
                    if (si >= 0)
                    else None
                )
                if numberp(si)
                else None
            )
            if (sb >= 0)
            else None
        )
        if numberp(sb)
        else None
    )

# local
def xa_air_r16fw_op_i32_p(op, valtbl, blocks: list[Any]) -> bool:
    tg = xa_air_v_op_tag(op)
    if al_eq(tg, sym("var")):
        return xa_air_r16fw_sext32_p(xa_air_v_op_arg1(op), valtbl, blocks)
    elif (al_eq(tg, sym("imm-i")) and al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(op)))):
        return (
            al_bool((xa_air_v_op_arg1(op) >= -2147483648)) and
            al_bool((xa_air_v_op_arg1(op) <= 2147483647))
        )
    else:
        return None

# local
def xa_air_r16fw_pidx(ps, nm: str, i: int) -> int:
    if (ps is None):
        return -1
    elif al_equal(xa_air_v_param_name(head(ps)), nm):
        return i
    else:
        return xa_air_r16fw_pidx(tail(ps), nm, al_wrap((i + 1)))

# local
def xa_air_r16fw_ops_ok(ops, bnm: str, pidx: int, valtbl, blocks: list[Any], cnt: int) -> int:
    if (ops is None):
        return cnt
    else:
        a = head(ops)
        tg = xa_air_v_op_tag(a)
        if (al_eq(tg, sym("blk-ref")) and al_equal(str(xa_air_v_op_arg1(a)), bnm)):
            as_ = xa_air_v_op_arg2(a)
            if ((pidx < xa_list_len(as_)) and al_truthy(xa_air_r16fw_op_i32_p(nth(pidx, as_), valtbl, blocks))):
                return xa_air_r16fw_ops_ok(tail(ops), bnm, pidx, valtbl, blocks, al_wrap((cnt + 1)))
            else:
                return -1
        elif al_eq(tg, sym("sw-arm")):
            return xa_air_r16fw_ops_ok(cons(nth(2, a), tail(ops)), bnm, pidx, valtbl, blocks, cnt)
        else:
            return xa_air_r16fw_ops_ok(tail(ops), bnm, pidx, valtbl, blocks, cnt)

# local
def xa_air_r16fw_edges_ok(blocks: list[Any], b: int, nb: int, bnm: str, pidx: int, valtbl, cnt: int) -> int:
    if (b >= nb):
        return cnt
    else:
        tm = xa_air_blk_term(al_vec_ref(blocks, b))
        if (tm is None):
            return xa_air_r16fw_edges_ok(blocks, al_wrap((b + 1)), nb, bnm, pidx, valtbl, cnt)
        else:
            c1 = xa_air_r16fw_ops_ok(xa_air_term_args(tm), bnm, pidx, valtbl, blocks, cnt)
            if (c1 < 0):
                return -1
            else:
                return xa_air_r16fw_edges_ok(blocks, al_wrap((b + 1)), nb, bnm, pidx, valtbl, c1)

# True when `vnm:i64` is a non-entry, non-handler, non-inst-target block param whose EVERY incoming edge
# passes a direct `sext32` var or `i32`-range immediate (`[-2^31, 2^31-1]`, zero cyclic self-refs).
# local
def xa_air_r16fw_bp_i32_p(vnm: str, valtbl, blocks: list[Any]) -> bool:
    se = valtbl.get(vnm)
    sb = (-1 if (se is None) else nth(3, se))
    si = (-1 if (se is None) else nth(4, se))
    nb = al_len(blocks)
    if (not (numberp(sb) and (sb > 0) and (sb < nb) and ((not numberp(si)) or (si < 0)))):
        return None
    else:
        blk = al_vec_ref(blocks, sb)
        bnm = str(xa_air_blk_name(blk))
        ps = xa_air_blk_params(blk)
        pidx = xa_air_r16fw_pidx(ps, vnm, 0)
        return (
            al_bool((pidx >= 0)) and
            (
                al_equal(str(xa_air_v_param_type(nth(pidx, ps))), "i64") and
                (
                    al_bool((not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")))) and
                    (
                        al_bool((not (bnm in xa_air_dbp_inst_tgts_blks(blocks, 0, nb, {})))) and
                        al_bool((xa_air_r16fw_edges_ok(blocks, 0, nb, bnm, pidx, valtbl, 0) >= 1))
                    )
                )
            )
        )

# True when `w-nm` (operand of `l.fix.word`) is `(= (w-nm i64) (l.shl sx (i 3)))` where `sx:i64` is provably in `[-2^31, 2^31-1]`.
def xa_air_opt_r16_fixword_i32_p(w_nm: str, valtbl, blocks: list[Any]) -> bool:
    we = valtbl.get(w_nm)
    wb = (-1 if (we is None) else nth(3, we))
    wi = (-1 if (we is None) else nth(4, we))
    return (
        (
            (
                (
                    (
                        lambda wins:
                            (
                                lambda wds:
                                    (
                                        lambda was:
                                            (
                                                (
                                                    (
                                                        (
                                                            (
                                                                (
                                                                    (
                                                                        (
                                                                            (
                                                                                lambda sx:
                                                                                    al_or(
                                                                                        xa_air_r16fw_sext32_p(sx, valtbl, blocks),
                                                                                        lambda: xa_air_r16fw_bp_i32_p(sx, valtbl, blocks)
                                                                                    )
                                                                            )(xa_air_v_op_arg1(nth(0, was)))
                                                                            if al_equal(xa_air_v_op_arg1(nth(1, was)), 3)
                                                                            else None
                                                                        )
                                                                        if al_eq(xa_air_v_op_tag(nth(1, was)), sym("imm-i"))
                                                                        else None
                                                                    )
                                                                    if al_eq(xa_air_v_op_tag(nth(0, was)), sym("var"))
                                                                    else None
                                                                )
                                                                if al_num_eq(xa_list_len(was), 2)
                                                                else None
                                                            )
                                                            if al_equal(str(xa_air_v_dst_type(head(wds))), "i64")
                                                            else None
                                                        )
                                                        if (tail(wds) is None)
                                                        else None
                                                    )
                                                    if pairp(wds)
                                                    else None
                                                )
                                                if al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(wins)), "l.shl")
                                                else None
                                            )
                                    )(xa_air_inst_args(wins))
                            )(xa_air_inst_dsts(wins))
                    )(al_vec_ref(xa_air_blk_insts(al_vec_ref(blocks, wb)), wi))
                    if (wi >= 0)
                    else None
                )
                if numberp(wi)
                else None
            )
            if (wb >= 0)
            else None
        )
        if numberp(wb)
        else None
    )

# True when `ins` is `(l.fix.word w)` with explicit `(attr tag0 t)` (proves low 3 bits == 0, i.e., `"fix"`).
def xa_air_opt_r16_fixword_tag0_p(ins) -> bool:
    return (
        xa_air_r5ub_tag0_true_p(xa_air_inst_attrs(ins))
        if al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.fix.word")
        else None
    )

# local
def xa_air_r16il_small_cands(fns, ptw_m, bad_m, acc):
    if (fns is None):
        return acc
    else:
        fn = head(fns)
        nm = xa_air_fn_name(fn)
        at = xa_air_fn_attrs(fn)
        blocks = xa_air_fn_blocks(fn)
        nb = al_len(blocks)
        ok0 = (
            (
                (
                    (
                        al_bool((not al_truthy(xa_air_v_has_attr_p(at, "opt-size")))) and
                        (
                            al_bool((not al_truthy(xa_air_v_has_attr_p(at, "wproof-body")))) and
                            (
                                al_bool((not al_truthy(xa_air_v_has_attr_p(at, "acr-preempt")))) and
                                (
                                    al_bool((not al_truthy(xa_air_v_has_attr_p(at, "ffi-export")))) and
                                    (
                                        al_bool((not al_truthy(xa_air_opt_h_inline_fn_forbidden_attr_p(fn)))) and
                                        (
                                            al_bool(al_num_eq(xa_list_len(xa_air_fn_rets(fn)), 1)) and
                                            (
                                                al_bool((nb >= 1)) and
                                                (
                                                    al_bool((nb <= 24)) and
                                                    al_bool(al_num_eq(xa_list_len(xa_air_blk_params(blocks[0])), xa_list_len(xa_air_fn_params(fn))))
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                    if al_truthy(xa_air_opt_licm_tag_p(at, "loop-opt"))
                    else None
                )
                if (not (nm in bad_m))
                else None
            )
            if (nm in ptw_m)
            else None
        )
        ni = (
            xa_air_r3ip_blks_ok(blocks, 0, nb, xa_air_fn_valtbl(fn), xa_air_fn_blkidx(fn), 0)
            if al_truthy(ok0)
            else -1
        )
        return xa_air_r16il_small_cands(tail(fns), ptw_m, bad_m, (map_put(acc, nm, cons(fn, ni)) if ((ni >= 0) and (ni <= 80)) else acc))

# local
def xa_air_r16il_loop(fn, cands, rem: int, budget: int):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    ceff = (lambda v: (v if numberp(v) else 0))(xa_air_fn_effects(fn))
    if ((rem <= 0) or (budget <= 0) or (nb > 2400)):
        return fn
    else:
        hit = xa_air_opt_ll_find_site_ex(
            0,
            nb,
            xa_air_fn_name(fn),
            xa_air_fn_rets(fn),
            ceff,
            blocks,
            xa_air_fn_valtbl(fn),
            cands,
            budget,
            2600,
            None
        )
        if (hit is None):
            return fn
        else:
            return xa_air_r16il_loop(xa_air_opt_ll_apply_pub(fn, hit), cands, al_wrap((rem - 1)), al_wrap((budget - nth(4, hit))))

# local
def xa_air_r16il_map(fns, ptw_m, cands, acc):
    if (fns is None):
        return reverse(acc)
    else:
        fn = head(fns)
        nm = xa_air_fn_name(fn)
        at = xa_air_fn_attrs(fn)
        blocks = xa_air_fn_blocks(fn)
        ok = (
            (
                (
                    al_bool((not al_truthy(xa_air_v_has_attr_p(at, "opt-size")))) and
                    (
                        al_bool((not al_truthy(xa_air_v_has_attr_p(at, "wproof-body")))) and
                        (
                            al_bool((not al_truthy(xa_air_v_has_attr_p(at, "acr-preempt")))) and
                            (
                                al_bool((not al_truthy(xa_air_v_has_attr_p(at, "pure")))) and
                                (
                                    al_bool((not al_truthy(xa_air_v_has_attr_p(at, "noalloc")))) and
                                    (
                                        al_bool((not al_truthy(xa_air_v_has_attr_p(at, "total")))) and
                                        al_bool((not al_truthy(xa_air_opt_has_handler_p(blocks, 0, al_len(blocks)))))
                                    )
                                )
                            )
                        )
                    )
                )
                if al_truthy(xa_air_opt_licm_tag_p(at, "loop-opt"))
                else None
            )
            if (nm in ptw_m)
            else None
        )
        f1 = (xa_air_r16il_loop(fn, cands, 24, 1600) if al_truthy(ok) else fn)
        f2 = (
            fn
            if al_eq(f1, fn)
            else xa_air_opt_l_cfg_dce(xa_air_opt_r5_stride_bce_fn(xa_air_opt_r6_vec_len_opt_fn(f1)))
        )
        return xa_air_r16il_map(tail(fns), ptw_m, cands, cons(f2, acc))

def xa_air_opt_r16_inl_leaf_pwf_fns(fns, ptw_m):
    if al_num_eq(al_len(ptw_m), 0):
        return fns
    else:
        bad0 = tail(xa_air_r3lp_scan_c_fns(fns, {}, {}))
        cands = xa_air_r16il_small_cands(fns, ptw_m, bad0, {})
        if al_num_eq(al_len(cands), 0):
            return fns
        else:
            return xa_air_r16il_map(fns, ptw_m, cands, None)

# local
def xa_air_r16ds_pure_or_load_p(ins) -> bool:
    return (
        (
            (
                lambda op:
                    (
                        al_equal(op, "l.fadd") or
                        (
                            al_equal(op, "l.fsub") or
                            (
                                al_equal(op, "l.fmul") or
                                (
                                    al_equal(op, "l.fdiv") or
                                    (
                                        al_equal(op, "l.fsqrt") or
                                        (
                                            al_equal(op, "l.fneg") or
                                            (
                                                al_equal(op, "l.fabs") or
                                                (
                                                    al_equal(op, "l.bitcast") or
                                                    (
                                                        al_equal(op, "l.load") or
                                                        (
                                                            al_equal(op, "v.load") or
                                                            (
                                                                al_equal(op, "v.add") or
                                                                (
                                                                    al_equal(op, "v.sub") or
                                                                    (
                                                                        al_equal(op, "v.mul") or
                                                                        (
                                                                            al_equal(op, "v.div") or
                                                                            (
                                                                                al_equal(op, "v.sqrt") or
                                                                                (
                                                                                    al_equal(op, "v.broadcast") or
                                                                                    (
                                                                                        al_equal(op, "v.pack") or
                                                                                        (
                                                                                            al_equal(op, "v.packh") or
                                                                                            (
                                                                                                al_equal(op, "v.extract") or
                                                                                                (
                                                                                                    al_equal(op, "l.add") or
                                                                                                    (
                                                                                                        al_equal(op, "l.sub") or
                                                                                                        (
                                                                                                            al_equal(op, "l.mul") or
                                                                                                            (
                                                                                                                al_equal(op, "l.sext") or
                                                                                                                (al_equal(op, "l.zext") or (al_equal(op, "l.trunc") or al_equal(op, "h.const")))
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
                                                    )
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
            )(str(xa_air_inst_op(ins)))
            if (xa_air_inst_attrs(ins) is None)
            else None
        )
        if (xa_air_inst_facts(ins) is None)
        else None
    )

# local
def xa_air_r16ds_nostore_range_p(iv: list[Any], lo: int, hi: int) -> bool:
    if (lo > hi):
        return True
    elif (not al_truthy(xa_air_r16ds_pure_or_load_p(al_vec_ref(iv, lo)))):
        return None
    else:
        return xa_air_r16ds_nostore_range_p(iv, al_wrap((lo + 1)), hi)

# Recursively collect all SSA `var` names referenced anywhere in operand list `as`, descending into
# composite CFG edge operands (`blk-ref` argument lists and `sw-arm` target refs) so `ext-m` never misses
# a variable passed to a successor block parameter on `jump`, `br`, or `switch`!
# local
def xa_air_r16ds_var_args(as_, acc):
    if (as_ is None):
        return acc
    else:
        a = head(as_)
        tg = xa_air_v_op_tag(a)
        if al_eq(tg, sym("var")):
            return xa_air_r16ds_var_args(tail(as_), cons(xa_air_v_op_arg1(a), acc))
        elif al_eq(tg, sym("blk-ref")):
            return xa_air_r16ds_var_args(xa_append_fast(xa_air_v_op_arg2(a), tail(as_)), acc)
        elif al_eq(tg, sym("sw-arm")):
            return xa_air_r16ds_var_args(cons(nth(2, a), tail(as_)), acc)
        else:
            return xa_air_r16ds_var_args(tail(as_), acc)

# local
def xa_air_r16ds_add_uses(vs, idx: int, um):
    if (vs is None):
        return um
    else:
        v = head(vs)
        cur = um.get(v)
        return xa_air_r16ds_add_uses(tail(vs), idx, map_put(um, v, cons(idx, cur)))

# local
def xa_air_r16ds_add_set(vs, sm):
    if (vs is None):
        return sm
    else:
        return xa_air_r16ds_add_set(tail(vs), map_put(sm, head(vs), True))

# local
def xa_air_r16ds_ext_blk(iv: list[Any], i: int, n: int, sm):
    if (i >= n):
        return sm
    else:
        return xa_air_r16ds_ext_blk(iv, al_wrap((i + 1)), n, xa_air_r16ds_add_set(xa_air_r16ds_var_args(xa_air_inst_args(al_vec_ref(iv, i)), None), sm))

# local
def xa_air_r16ds_ext_uses(blks: list[Any], k: int, nb: int, skip: int, sm):
    if (k >= nb):
        return sm
    else:
        blk = al_vec_ref(blks, k)
        tm = xa_air_blk_term(blk)
        s1 = (
            sm
            if (tm is None)
            else xa_air_r16ds_add_set(xa_air_r16ds_var_args(xa_air_term_args(tm), None), sm)
        )
        s2 = (
            s1
            if al_num_eq(k, skip)
            else (lambda iv: xa_air_r16ds_ext_blk(iv, 0, al_len(iv), s1))(xa_air_blk_insts(blk))
        )
        return xa_air_r16ds_ext_uses(blks, al_wrap((k + 1)), nb, skip, s2)

# local
def xa_air_r16ds_scan_blk(iv: list[Any], i: int, n: int, dm, um, nsq: int, ndv: int):
    if (i >= n):
        return [dm, um, nsq, ndv]
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        ds = xa_air_inst_dsts(ins)
        dm1 = (map_put(dm, xa_air_v_dst_name(head(ds)), i) if (pairp(ds) and (tail(ds) is None)) else dm)
        um1 = xa_air_r16ds_add_uses(xa_air_r16ds_var_args(xa_air_inst_args(ins), None), i, um)
        return xa_air_r16ds_scan_blk(iv, al_wrap((i + 1)), n, dm1, um1, (al_wrap((nsq + 1)) if al_equal(op, "l.fsqrt") else nsq), (al_wrap((ndv + 1)) if al_equal(op, "l.fdiv") else ndv))

# local
def xa_air_r16ds_f64_dst_nm(ins):
    ds = xa_air_inst_dsts(ins)
    if (pairp(ds) and
        (tail(ds) is None) and
        al_equal(str(xa_air_v_dst_type(head(ds))), "f64") and
        (xa_air_inst_facts(ins) is None) and
        (xa_air_inst_attrs(ins) is None)):
        return xa_air_v_dst_name(head(ds))
    else:
        return None

# local
def xa_air_r16ds_f64_var_nm(opnd, vt):
    if (al_eq(xa_air_v_op_tag(opnd), sym("var")) and al_equal(str(xa_air_v_op_type(opnd, vt)), "f64")):
        return xa_air_v_op_arg1(opnd)
    else:
        return None

# Backward intra-block slice `S` in `[lo..j-1]` needed to compute worklist `wl`; returns `nil` if it hits `<= lo`
# (depends on lane 1 at `lo`), exceeds `24` insts, or hits any non-hoistable instruction.
# local
def xa_air_r16ds_slice(iv: list[Any], lo: int, dm, wl, sl, cnt: int):
    if (cnt > 24):
        return None
    elif (wl is None):
        return sl
    else:
        v = head(wl)
        d = dm.get(v)
        if (d is None):
            return xa_air_r16ds_slice(iv, lo, dm, tail(wl), sl, cnt)
        elif (d < lo):
            return xa_air_r16ds_slice(iv, lo, dm, tail(wl), sl, cnt)
        elif al_num_eq(d, lo):
            return None
        elif (d in sl):
            return xa_air_r16ds_slice(iv, lo, dm, tail(wl), sl, cnt)
        elif (not al_truthy(xa_air_r16ds_pure_or_load_p(al_vec_ref(iv, d)))):
            return None
        else:
            return xa_air_r16ds_slice(iv, lo, dm, xa_air_r16ds_var_args(xa_air_inst_args(al_vec_ref(iv, d)), tail(wl)), map_put(sl, d, True), al_wrap((cnt + 1)))

# Return `(idx dst-nm)` if `v` has a single intra-block use (and zero external uses) matching `(l.fmul x v)` or `(l.fmul v x)`.
# local
def xa_air_r16ds_match_mul(iv: list[Any], v: str, x: str, um, ext_m, vt):
    if (v in ext_m):
        return None
    else:
        us = um.get(v)
        if (not (pairp(us) and (tail(us) is None))):
            return None
        else:
            k = head(us)
            ins = al_vec_ref(iv, k)
            dnm = xa_air_r16ds_f64_dst_nm(ins)
            as_ = xa_air_inst_args(ins)
            if ((not (dnm is None)) and
                al_equal(str(xa_air_inst_op(ins)), "l.fmul") and
                al_num_eq(xa_list_len(as_), 2)):
                a0 = xa_air_r16ds_f64_var_nm(nth(0, as_), vt)
                a1 = xa_air_r16ds_f64_var_nm(nth(1, as_), vt)
                if ((al_equal(a0, x) and al_equal(a1, v)) or (al_equal(a0, v) and al_equal(a1, x))):
                    return [k, dnm]
                else:
                    return None
            else:
                return None

# Return `(idx dst-nm num-nm)` if `v` has a single intra-block use (and zero external uses) matching `(l.fdiv num v)`.
# local
def xa_air_r16ds_match_div(iv: list[Any], v: str, um, ext_m, vt):
    if (v in ext_m):
        return None
    else:
        us = um.get(v)
        if (not (pairp(us) and (tail(us) is None))):
            return None
        else:
            k = head(us)
            ins = al_vec_ref(iv, k)
            dnm = xa_air_r16ds_f64_dst_nm(ins)
            as_ = xa_air_inst_args(ins)
            if ((not (dnm is None)) and
                al_equal(str(xa_air_inst_op(ins)), "l.fdiv") and
                al_num_eq(xa_list_len(as_), 2)):
                a0 = xa_air_r16ds_f64_var_nm(nth(0, as_), vt)
                a1 = xa_air_r16ds_f64_var_nm(nth(1, as_), vt)
                if ((not (a0 is None)) and al_equal(a1, v)):
                    return [k, dnm, a0]
                else:
                    return None
            else:
                return None

# local
def xa_air_r16ds_avail_p(v: str, i: int, dm, sl):
    d = dm.get(v)
    return (al_bool((d is None)) or (al_bool((d < i)) or al_bool((d in sl))))

# local
def xa_air_r16ds_const_mem_info(ins):
    op = str(xa_air_inst_op(ins))
    as_ = xa_air_inst_args(ins)
    if ((al_equal(op, "l.store") or al_equal(op, "v.store")) and
        al_num_eq(xa_list_len(as_), 4) and
        (xa_air_inst_facts(ins) is None) and
        (xa_air_inst_attrs(ins) is None) and
        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
        al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) and
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(2, as_))))):
        sz = xa_air_r2m_ty_sz(xa_air_v_op_arg1(nth(0, as_)))
        if (sz > 0):
            return [sym("st"), xa_air_v_op_arg1(nth(1, as_)), xa_air_v_op_arg1(nth(2, as_)), sz]
        else:
            return None
    elif ((al_equal(op, "l.load") or al_equal(op, "v.load")) and
        al_num_eq(xa_list_len(as_), 3) and
        (xa_air_inst_facts(ins) is None) and
        (xa_air_inst_attrs(ins) is None) and
        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
        al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) and
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(2, as_))))):
        sz = xa_air_r2m_ty_sz(xa_air_v_op_arg1(nth(0, as_)))
        if (sz > 0):
            return [sym("ld"), xa_air_v_op_arg1(nth(1, as_)), xa_air_v_op_arg1(nth(2, as_)), sz]
        else:
            return None
    else:
        return None

# local
def xa_air_r16ds_scan_range_stores(iv: list[Any], lo: int, hi: int, acc):
    if (lo > hi):
        return cons(True, acc)
    else:
        ins = al_vec_ref(iv, lo)
        if al_truthy(xa_air_r16ds_pure_or_load_p(ins)):
            return xa_air_r16ds_scan_range_stores(iv, al_wrap((lo + 1)), hi, acc)
        else:
            mi = xa_air_r16ds_const_mem_info(ins)
            if (pairp(mi) and al_eq(head(mi), sym("st"))):
                return xa_air_r16ds_scan_range_stores(iv, al_wrap((lo + 1)), hi, cons(mi, acc))
            else:
                return cons(None, None)

# Overflow-safe byte-interval disjointness: bounds offsets to `[0, 2^59]` (`<= 576460752303423488`)
# and sizes to `(0, 64]` so `(fx+ off sz)` can never overflow Stage-0 fixnums (`[-2^60, 2^60-1]`).
# local
def xa_air_r16ds_ld_disjoint_sts_p(ld_mi, sts):
    if (sts is None):
        return True
    else:
        st = head(sts)
        lb = nth(1, ld_mi)
        lo = nth(2, ld_mi)
        ls = nth(3, ld_mi)
        sb = nth(1, st)
        so = nth(2, st)
        ss = nth(3, st)
        if (al_equal(lb, sb) and
            (lo >= 0) and
            (lo <= 576460752303423488) and
            (ls > 0) and
            (ls <= 64) and
            (so >= 0) and
            (so <= 576460752303423488) and
            (ss > 0) and
            (ss <= 64) and
            ((al_wrap((lo + ls)) <= so) or (al_wrap((so + ss)) <= lo))):
            return xa_air_r16ds_ld_disjoint_sts_p(ld_mi, tail(sts))
        else:
            return None

# local
def xa_air_r16ds_slice_mem_ok_p(iv: list[Any], ks, sts):
    if (ks is None):
        return True
    else:
        ins = al_vec_ref(iv, head(ks))
        op = str(xa_air_inst_op(ins))
        if (al_equal(op, "l.load") or al_equal(op, "v.load")):
            mi = xa_air_r16ds_const_mem_info(ins)
            if (pairp(mi) and
                al_eq(head(mi), sym("ld")) and
                al_truthy(xa_air_r16ds_ld_disjoint_sts_p(mi, sts))):
                return xa_air_r16ds_slice_mem_ok_p(iv, tail(ks), sts)
            else:
                return None
        else:
            return xa_air_r16ds_slice_mem_ok_p(iv, tail(ks), sts)

# local
def xa_air_r16ds_uses_in_set_p(us, sl, j: int) -> bool:
    if (us is None):
        return True
    else:
        u = head(us)
        if (al_num_eq(u, j) or (u in sl)):
            return xa_air_r16ds_uses_in_set_p(tail(us), sl, j)
        else:
            return None

# local
def xa_air_r16ds_try_sqrt_pair(iv: list[Any], i: int, j: int, dm, um, ext_m, vt):
    ins1 = al_vec_ref(iv, i)
    ins2 = al_vec_ref(iv, j)
    s1 = xa_air_r16ds_f64_dst_nm(ins1)
    s2 = xa_air_r16ds_f64_dst_nm(ins2)
    as1 = xa_air_inst_args(ins1)
    as2 = xa_air_inst_args(ins2)
    x1 = (
        xa_air_r16ds_f64_var_nm(head(as1), vt)
        if ((not (s1 is None)) and al_num_eq(xa_list_len(as1), 1))
        else None
    )
    x2 = (
        xa_air_r16ds_f64_var_nm(head(as2), vt)
        if ((not (s2 is None)) and al_num_eq(xa_list_len(as2), 1))
        else None
    )
    sr = (
        cons(None, None)
        if ((x1 is None) or (x2 is None))
        else xa_air_r16ds_scan_range_stores(iv, al_wrap((i + 1)), al_wrap((j - 1)), None)
    )
    if (not al_truthy(head(sr))):
        return None
    else:
        sl = xa_air_r16ds_slice(iv, i, dm, [x2], {}, 0)
        if ((sl is None) or
            (pairp(tail(sr)) and (not al_truthy(xa_air_r16ds_slice_mem_ok_p(iv, map_keys(sl), tail(sr)))))):
            return None
        else:
            m1 = xa_air_r16ds_match_mul(iv, s1, x1, um, ext_m, vt)
            m2 = (None if (m1 is None) else xa_air_r16ds_match_mul(iv, s2, x2, um, ext_m, vt))
            use_mul = (
                (
                    head(xa_air_r16ds_scan_range_stores(iv, al_wrap((i + 1)), (head(m1) if (head(m1) > head(m2)) else head(m2)), None))
                    if (not (m2 is None))
                    else None
                )
                if (not (m1 is None))
                else None
            )
            d1 = (nth(1, m1) if al_truthy(use_mul) else s1)
            d2 = (nth(1, m2) if al_truthy(use_mul) else s2)
            dv1 = xa_air_r16ds_match_div(iv, d1, um, ext_m, vt)
            dv2 = (None if (dv1 is None) else xa_air_r16ds_match_div(iv, d2, um, ext_m, vt))
            use_div = (
                (
                    (
                        (
                            head(xa_air_r16ds_scan_range_stores(iv, al_wrap((i + 1)), (head(dv1) if (head(dv1) > head(dv2)) else head(dv2)), None))
                            if al_truthy(xa_air_r16ds_avail_p(nth(2, dv2), i, dm, sl))
                            else None
                        )
                        if al_truthy(xa_air_r16ds_avail_p(nth(2, dv1), i, dm, {}))
                        else None
                    )
                    if (not (dv2 is None))
                    else None
                )
                if (not (dv1 is None))
                else None
            )
            return [
                sym("sqrt"),
                i,
                j,
                sl,
                x1,
                x2,
                s1,
                s2,
                (m1 if al_truthy(use_mul) else None),
                (m2 if al_truthy(use_mul) else None),
                (dv1 if al_truthy(use_div) else None),
                (dv2 if al_truthy(use_div) else None)
            ]

# local
def xa_air_r16ds_find_j(iv: list[Any], i: int, j: int, n: int, dm, um, ext_m, vt):
    if (j >= n):
        return None
    elif al_equal(str(xa_air_inst_op(al_vec_ref(iv, j))), "l.fsqrt"):
        h = xa_air_r16ds_try_sqrt_pair(iv, i, j, dm, um, ext_m, vt)
        if (not (h is None)):
            return h
        else:
            return xa_air_r16ds_find_j(iv, i, al_wrap((j + 1)), n, dm, um, ext_m, vt)
    else:
        return xa_air_r16ds_find_j(iv, i, al_wrap((j + 1)), n, dm, um, ext_m, vt)

# local
def xa_air_r16ds_find_pair(iv: list[Any], i: int, n: int, dm, um, ext_m, vt):
    if (i >= n):
        return None
    elif al_equal(str(xa_air_inst_op(al_vec_ref(iv, i))), "l.fsqrt"):
        h = xa_air_r16ds_find_j(iv, i, al_wrap((i + 1)), n, dm, um, ext_m, vt)
        if (not (h is None)):
            return h
        else:
            return xa_air_r16ds_find_pair(iv, al_wrap((i + 1)), n, dm, um, ext_m, vt)
    else:
        return xa_air_r16ds_find_pair(iv, al_wrap((i + 1)), n, dm, um, ext_m, vt)

# Compute exact moved subset `move-m` backwards from `j-1` down to `i+1`: an instruction `k` in `sl`
# can be moved (deleted at its original site) iff it has zero external uses AND every intra-block use
# is either `j` or another instruction ALREADY in `move-m`. Otherwise it is cloned in the hoisted slice
# and kept in place after `i` so its inputs do not stay live across lane-1's body!
# local
def xa_air_r16ds_calc_move(iv: list[Any], k: int, i: int, j: int, sl, um, ext_m, move_m):
    if (k <= i):
        return move_m
    elif (not (k in sl)):
        return xa_air_r16ds_calc_move(iv, al_wrap((k - 1)), i, j, sl, um, ext_m, move_m)
    else:
        ds = xa_air_inst_dsts(al_vec_ref(iv, k))
        dnm = (xa_air_v_dst_name(head(ds)) if (pairp(ds) and (tail(ds) is None)) else "")
        mv = (
            (xa_air_r16ds_uses_in_set_p(um.get(dnm), move_m, j) if (not (dnm in ext_m)) else None)
            if (not al_equal(dnm, ""))
            else None
        )
        return xa_air_r16ds_calc_move(iv, al_wrap((k - 1)), i, j, sl, um, ext_m, (map_put(move_m, k, True) if al_truthy(mv) else move_m))

# local
def xa_air_r16ds_emit_slice(iv: list[Any], k: int, j: int, sl, move_m, vt, taken, csub, acc):
    if (k >= j):
        return [acc, csub, taken]
    elif (not (k in sl)):
        return xa_air_r16ds_emit_slice(iv, al_wrap((k + 1)), j, sl, move_m, vt, taken, csub, acc)
    else:
        ins0 = al_vec_ref(iv, k)
        ds = xa_air_inst_dsts(ins0)
        d0 = (head(ds) if (pairp(ds) and (tail(ds) is None)) else None)
        dnm = ("" if (d0 is None) else xa_air_v_dst_name(d0))
        dty = (None if (d0 is None) else xa_air_v_dst_type(d0))
        as1 = (
            xa_air_inst_args(ins0)
            if al_num_eq(al_len(csub), 0)
            else xa_air_opt_subst_ops(xa_air_inst_args(ins0), csub, None)
        )
        if (k in move_m):
            ins1 = xa_air_mk_inst(ds, xa_air_inst_op(ins0), as1, None, None, None)
            return xa_air_r16ds_emit_slice(iv, al_wrap((k + 1)), j, sl, move_m, vt, taken, csub, cons(ins1, acc))
        else:
            cnm = xa_air_opt_loop_fresh_blk("_r16c_", "", k, vt, taken)
            ins1 = xa_air_mk_inst([[cnm, dty]], xa_air_inst_op(ins0), as1, None, None, None)
            return xa_air_r16ds_emit_slice(iv, al_wrap((k + 1)), j, sl, move_m, vt, map_put(taken, cnm, True), map_put(csub, dnm, [sym("var"), cnm]), cons(ins1, acc))

# local
def xa_air_r16ds_copy_rest(iv: list[Any], k: int, n: int, skip_m, acc):
    if (k >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        return xa_air_r16ds_copy_rest(iv, al_wrap((k + 1)), n, skip_m, (acc if (k in skip_m) else cons(al_vec_ref(iv, k), acc)))

# local
def xa_air_r16ds_copy_pre(iv: list[Any], k: int, hi: int, acc):
    if (k >= hi):
        return acc
    else:
        return xa_air_r16ds_copy_pre(iv, al_wrap((k + 1)), hi, cons(al_vec_ref(iv, k), acc))

# local
def xa_air_r16ds_subst_nm(nm: str, csub):
    v = csub.get(nm)
    if (v is None):
        return nm
    else:
        return xa_air_v_op_arg1(v)

# local
def xa_air_r16ds_apply(iv: list[Any], hit, um, ext_m, vt, taken):
    i = nth(1, hit)
    j = nth(2, hit)
    sl = nth(3, hit)
    x1 = nth(4, hit)
    x20 = nth(5, hit)
    s1 = nth(6, hit)
    s2 = nth(7, hit)
    m1 = nth(8, hit)
    m2 = nth(9, hit)
    dv1 = nth(10, hit)
    dv2 = nth(11, hit)
    vty = [sym("vec"), "f64", 2]
    move_m = xa_air_r16ds_calc_move(iv, al_wrap((j - 1)), i, j, sl, um, ext_m, {})
    sr = xa_air_r16ds_emit_slice(iv, al_wrap((i + 1)), j, sl, move_m, vt, taken, {}, xa_air_r16ds_copy_pre(iv, 0, i, None))
    pre = nth(0, sr)
    csub = nth(1, sr)
    t0 = nth(2, sr)
    x2 = xa_air_r16ds_subst_nm(x20, csub)
    vx = xa_air_opt_loop_fresh_blk("_r16px_", "", i, vt, t0)
    t1 = map_put(t0, vx, True)
    vs = xa_air_opt_loop_fresh_blk("_r16sq_", "", i, vt, t1)
    t2 = map_put(t1, vs, True)
    i_pk = xa_air_mk_inst(
        [[vx, vty]],
        "v.pack",
        [[sym("imm-type"), vty], [sym("var"), x1], [sym("var"), x2]],
        None,
        None,
        None
    )
    i_sq = xa_air_mk_inst([[vs, vty]], "v.sqrt", [[sym("var"), vx]], None, None, None)
    a0 = cons(i_sq, cons(i_pk, pre))
    sk0 = map_put(map_put(move_m, i, True), j, True)
    mr = (
        [vs, a0, sk0, t2]
        if (m1 is None)
        else (
            lambda vp:
                (
                    lambda t3:
                        (
                            lambda i_mp:
                                [vp, cons(i_mp, a0), map_put(map_put(sk0, head(m1), True), head(m2), True), t3]
                        )(xa_air_mk_inst([[vp, vty]], "v.mul", [[sym("var"), vx], [sym("var"), vs]], None, None, None))
                )(map_put(t2, vp, True))
        )(xa_air_opt_loop_fresh_blk("_r16mp_", "", i, vt, t2))
    )
    vcur = nth(0, mr)
    a1 = nth(1, mr)
    sk1 = nth(2, mr)
    t4 = nth(3, mr)
    dr = (
        (
            lambda o1, o2:
                [vcur, o1, o2, a1, sk1, t4]
        )((s1 if (m1 is None) else nth(1, m1)), (s2 if (m1 is None) else nth(1, m2)))
        if (dv1 is None)
        else (
            lambda n1:
                (
                    lambda n2:
                        (
                            lambda vn:
                                (
                                    lambda t5:
                                        (
                                            lambda vm:
                                                (
                                                    lambda t6:
                                                        (
                                                            lambda i_n:
                                                                (
                                                                    lambda i_dv:
                                                                        [
                                                                            vm,
                                                                            nth(1, dv1),
                                                                            nth(1, dv2),
                                                                            cons(i_dv, cons(i_n, a1)),
                                                                            map_put(map_put(sk1, head(dv1), True), head(dv2), True),
                                                                            t6
                                                                        ]
                                                                )(xa_air_mk_inst([[vm, vty]], "v.div", [[sym("var"), vn], [sym("var"), vcur]], None, None, None))
                                                        )((
                                                                xa_air_mk_inst(
                                                                    [[vn, vty]],
                                                                    "v.broadcast",
                                                                    [[sym("imm-type"), vty], [sym("var"), n1]],
                                                                    None,
                                                                    None,
                                                                    None
                                                                )
                                                                if al_equal(n1, n2)
                                                                else xa_air_mk_inst(
                                                                    [[vn, vty]],
                                                                    "v.pack",
                                                                    [[sym("imm-type"), vty], [sym("var"), n1], [sym("var"), n2]],
                                                                    None,
                                                                    None,
                                                                    None
                                                                )
                                                            ))
                                                )(map_put(t5, vm, True))
                                        )(xa_air_opt_loop_fresh_blk("_r16dv_", "", i, vt, t5))
                                )(map_put(t4, vn, True))
                        )(xa_air_opt_loop_fresh_blk("_r16dn_", "", i, vt, t4))
                )(xa_air_r16ds_subst_nm(nth(2, dv2), csub))
        )(nth(2, dv1))
    )
    vf = nth(0, dr)
    o1 = nth(1, dr)
    o2 = nth(2, dr)
    a2 = nth(3, dr)
    sk2 = nth(4, dr)
    t7 = nth(5, dr)
    i_e0 = xa_air_mk_inst(
        [[o1, "f64"]],
        "v.extract",
        [[sym("imm-type"), "f64"], [sym("var"), vf], [sym("imm-i"), 0]],
        None,
        None,
        None
    )
    i_e1 = xa_air_mk_inst(
        [[o2, "f64"]],
        "v.extract",
        [[sym("imm-type"), "f64"], [sym("var"), vf], [sym("imm-i"), 1]],
        None,
        None,
        None
    )
    return cons(xa_air_r16ds_copy_rest(iv, al_wrap((i + 1)), al_len(iv), sk2, cons(i_e1, cons(i_e0, a2))), t7)

# local
def xa_air_r16ds_blk_rounds(iv: list[Any], ext_m, vt, taken, rem: int, chg):
    if (rem <= 0):
        return [iv, taken, chg]
    else:
        sc = xa_air_r16ds_scan_blk(iv, 0, al_len(iv), {}, {}, 0, 0)
        hit = (
            xa_air_r16ds_find_pair(iv, 0, al_len(iv), nth(0, sc), nth(1, sc), ext_m, vt)
            if (nth(2, sc) >= 2)
            else None
        )
        if (hit is None):
            return [iv, taken, chg]
        else:
            r = xa_air_r16ds_apply(iv, hit, nth(1, sc), ext_m, vt, taken)
            return xa_air_r16ds_blk_rounds(head(r), ext_m, vt, tail(r), al_wrap((rem - 1)), True)

# Phase 2 of R16-3: Critical-Path FP Divider/Sqrt Grouping (`xa-air-r16ds-group-vsqrt`).
#   When a basic block contains multiple independent `(v.sqrt -> [v.mul] -> [v.div])` chains separated by
#   intervening non-aliasing FP work (e.g. velocity updates between unrolled body pairs), hoists each
#   subsequent chain (plus its minimal pure/load dependency slice, cloning any slice value also used
#   after the chain) right after the previous chain's `v.div`/`v.sqrt` while keeping `v.extract`s in place.
#   This packs all independent `sqrtpd`/`divpd` ops inside the CPU's FP register-file window so they
#   overlap back-to-back on the non-pipelined FP divider instead of serializing across 100+ intervening ops!
# local
def xa_air_r16ds_find_vsqrt(iv: list[Any], i: int, n: int) -> int:
    if (i >= n):
        return -1
    elif al_equal(str(xa_air_inst_op(al_vec_ref(iv, i))), "v.sqrt"):
        return i
    else:
        return xa_air_r16ds_find_vsqrt(iv, al_wrap((i + 1)), n)

# Match a strictly dataflow-linked `(vec f64 2)` chain starting at `v.sqrt` index `k`:
#   `k`: `sq = (v.sqrt vx)` -> optional `mp`: `p = (v.mul vx sq | sq vx)` -> optional `dn`+`dv`:
#   `n = (v.broadcast|v.pack ...)`, `d = (v.div n dcur)` (or `dv` directly without `dn`).
#   Never includes `dn` unless a matching `dv` consumes `dn`, and validates exact SSA linkage + types!
# local
def xa_air_r16ds_v2f64_dst(ins):
    ds = xa_air_inst_dsts(ins)
    if (pairp(ds) and
        (tail(ds) is None) and
        (xa_air_inst_facts(ins) is None) and
        (xa_air_inst_attrs(ins) is None) and
        al_truthy(xa_air_type_eq_p(xa_air_v_dst_type(head(ds)), [sym("vec"), "f64", 2]))):
        return xa_air_v_dst_name(head(ds))
    else:
        return None

# local
def xa_air_r16ds_vchain(iv: list[Any], k: int, n: int, um, ext_m):
    i0 = al_vec_ref(iv, k)
    sq = xa_air_r16ds_v2f64_dst(i0)
    a0 = xa_air_inst_args(i0)
    vx = (
        xa_air_v_op_arg1(head(a0))
        if ((not (sq is None)) and
            al_num_eq(xa_list_len(a0), 1) and
            al_eq(xa_air_v_op_tag(head(a0)), sym("var")))
        else None
    )
    if (vx is None):
        return None
    else:
        k1 = al_wrap((k + 1))
        mp = (
            (
                lambda i1:
                    (
                        lambda m1:
                            (
                                lambda a1:
                                    (
                                        k1
                                        if ((not (m1 is None)) and
                                            al_equal(str(xa_air_inst_op(i1)), "v.mul") and
                                            al_num_eq(xa_list_len(a1), 2) and
                                            al_eq(xa_air_v_op_tag(nth(0, a1)), sym("var")) and
                                            al_eq(xa_air_v_op_tag(nth(1, a1)), sym("var")) and
                                            ((al_equal(xa_air_v_op_arg1(nth(0, a1)), vx) and al_equal(xa_air_v_op_arg1(nth(1, a1)), sq)) or
                                                (al_equal(xa_air_v_op_arg1(nth(0, a1)), sq) and al_equal(xa_air_v_op_arg1(nth(1, a1)), vx))))
                                        else -1
                                    )
                            )(xa_air_inst_args(i1))
                    )(xa_air_r16ds_v2f64_dst(i1))
            )(al_vec_ref(iv, k1))
            if ((k1 < n) and al_truthy(xa_air_r16ds_one_use_p(sq, um, ext_m)))
            else -1
        )
        dcur = (xa_air_r16ds_v2f64_dst(al_vec_ref(iv, mp)) if (mp >= 0) else sq)
        k2 = (al_wrap((mp + 1)) if (mp >= 0) else k1)
        cand_dn = (
            (
                lambda i2:
                    (
                        lambda op2:
                            (
                                lambda dn2:
                                    (
                                        k2
                                        if ((not (dn2 is None)) and
                                            (al_equal(op2, "v.broadcast") or al_equal(op2, "v.pack")) and
                                            al_truthy(xa_air_r16ds_one_use_p(dn2, um, ext_m)))
                                        else -1
                                    )
                            )(xa_air_r16ds_v2f64_dst(i2))
                    )(str(xa_air_inst_op(i2)))
            )(al_vec_ref(iv, k2))
            if ((k2 < n) and al_truthy(xa_air_r16ds_one_use_p(dcur, um, ext_m)))
            else -1
        )
        k3 = (al_wrap((cand_dn + 1)) if (cand_dn >= 0) else k2)
        dv = (
            (
                lambda i3:
                    (
                        lambda d3:
                            (
                                lambda a3:
                                    (
                                        k3
                                        if ((not (d3 is None)) and
                                            al_equal(str(xa_air_inst_op(i3)), "v.div") and
                                            al_num_eq(xa_list_len(a3), 2) and
                                            al_eq(xa_air_v_op_tag(nth(0, a3)), sym("var")) and
                                            al_eq(xa_air_v_op_tag(nth(1, a3)), sym("var")) and
                                            al_equal(xa_air_v_op_arg1(nth(1, a3)), dcur) and
                                            ((cand_dn < 0) or
                                                al_equal(xa_air_v_op_arg1(nth(0, a3)), xa_air_r16ds_v2f64_dst(al_vec_ref(iv, cand_dn)))))
                                        else -1
                                    )
                            )(xa_air_inst_args(i3))
                    )(xa_air_r16ds_v2f64_dst(i3))
            )(al_vec_ref(iv, k3))
            if ((k3 < n) and al_truthy(xa_air_r16ds_one_use_p(dcur, um, ext_m)))
            else -1
        )
        dn = (cand_dn if (dv >= 0) else -1)
        end_i = (dv if (dv >= 0) else (mp if (mp >= 0) else k))
        return [k, mp, dn, dv, end_i]

# local
def xa_air_r16ds_filter_not_in(vs, skip_m, acc):
    if (vs is None):
        return acc
    else:
        return xa_air_r16ds_filter_not_in(tail(vs), skip_m, (acc if (head(vs) in skip_m) else cons(head(vs), acc)))

# Collect EVERY external (non-chain-defined) var operand of every instruction in `ch` (defense in depth!).
# local
def xa_air_r16ds_chain_roots(iv: list[Any], ch):
    k = nth(0, ch)
    mp = nth(1, ch)
    dn = nth(2, ch)
    dv = nth(3, ch)
    ch_defs = (
        lambda m0:
            (
                lambda m1:
                    (
                        map_put(m1, xa_air_v_dst_name(head(xa_air_inst_dsts(al_vec_ref(iv, dn)))), True)
                        if (dn >= 0)
                        else m1
                    )
            )((
                    map_put(m0, xa_air_v_dst_name(head(xa_air_inst_dsts(al_vec_ref(iv, mp)))), True)
                    if (mp >= 0)
                    else m0
                ))
    )(map_put({}, xa_air_v_dst_name(head(xa_air_inst_dsts(al_vec_ref(iv, k)))), True))
    r0 = xa_air_r16ds_var_args(xa_air_inst_args(al_vec_ref(iv, k)), None)
    r1 = (xa_air_r16ds_var_args(xa_air_inst_args(al_vec_ref(iv, mp)), r0) if (mp >= 0) else r0)
    r2 = (xa_air_r16ds_var_args(xa_air_inst_args(al_vec_ref(iv, dn)), r1) if (dn >= 0) else r1)
    r3 = (xa_air_r16ds_var_args(xa_air_inst_args(al_vec_ref(iv, dv)), r2) if (dv >= 0) else r2)
    return xa_air_r16ds_filter_not_in(r3, ch_defs, None)

# Slice backward from `wl` within `[ins-pos .. k-1]`; rejects if any dep hits `>= k`, exceeds 32 insts, or is non-hoistable.
# local
def xa_air_r16ds_gslice(iv: list[Any], ins_pos: int, k: int, dm, wl, sl, cnt: int):
    if (cnt > 32):
        return None
    elif (wl is None):
        return sl
    else:
        v = head(wl)
        d = dm.get(v)
        if ((d is None) or (d < ins_pos)):
            return xa_air_r16ds_gslice(iv, ins_pos, k, dm, tail(wl), sl, cnt)
        elif (d >= k):
            return None
        elif (d in sl):
            return xa_air_r16ds_gslice(iv, ins_pos, k, dm, tail(wl), sl, cnt)
        elif (not al_truthy(xa_air_r16ds_pure_or_load_p(al_vec_ref(iv, d)))):
            return None
        else:
            return xa_air_r16ds_gslice(iv, ins_pos, k, dm, xa_air_r16ds_var_args(xa_air_inst_args(al_vec_ref(iv, d)), tail(wl)), map_put(sl, d, True), al_wrap((cnt + 1)))

# local
def xa_air_r16ds_ch_map(ch, m):
    m0 = map_put(m, nth(0, ch), True)
    m1 = (map_put(m0, nth(1, ch), True) if (nth(1, ch) >= 0) else m0)
    m2 = (map_put(m1, nth(2, ch), True) if (nth(2, ch) >= 0) else m1)
    if (nth(3, ch) >= 0):
        return map_put(m2, nth(3, ch), True)
    else:
        return m2

# local
def xa_air_r16ds_uses_in_map_p(us, mp) -> bool:
    if (us is None):
        return True
    elif (head(us) in mp):
        return xa_air_r16ds_uses_in_map_p(tail(us), mp)
    else:
        return None

# local
def xa_air_r16ds_gcalc_move(iv: list[Any], p: int, ins_pos: int, sl, ch_m, um, ext_m, move_m):
    if (p < ins_pos):
        return move_m
    elif (not (p in sl)):
        return xa_air_r16ds_gcalc_move(iv, al_wrap((p - 1)), ins_pos, sl, ch_m, um, ext_m, move_m)
    else:
        ds = xa_air_inst_dsts(al_vec_ref(iv, p))
        dnm = (xa_air_v_dst_name(head(ds)) if (pairp(ds) and (tail(ds) is None)) else "")
        mv = (
            (
                xa_air_r16ds_uses_in_map_p(um.get(dnm), xa_air_r16ds_union_m(move_m, ch_m))
                if (not (dnm in ext_m))
                else None
            )
            if (not al_equal(dnm, ""))
            else None
        )
        return xa_air_r16ds_gcalc_move(iv, al_wrap((p - 1)), ins_pos, sl, ch_m, um, ext_m, (map_put(move_m, p, True) if al_truthy(mv) else move_m))

# local
def xa_air_r16ds_union_m(a, b):
    return xa_air_r16ds_add_set(map_keys(a), b)

# local
def xa_air_r16ds_emit_chain_is(iv: list[Any], p: int, hi: int, ch_m, csub, acc):
    if (p > hi):
        return acc
    elif (not (p in ch_m)):
        return xa_air_r16ds_emit_chain_is(iv, al_wrap((p + 1)), hi, ch_m, csub, acc)
    else:
        ins0 = al_vec_ref(iv, p)
        as1 = (
            xa_air_inst_args(ins0)
            if al_num_eq(al_len(csub), 0)
            else xa_air_opt_subst_ops(xa_air_inst_args(ins0), csub, None)
        )
        ins1 = xa_air_mk_inst(
            xa_air_inst_dsts(ins0),
            xa_air_inst_op(ins0),
            as1,
            xa_air_inst_facts(ins0),
            xa_air_inst_src(ins0),
            xa_air_inst_attrs(ins0)
        )
        return xa_air_r16ds_emit_chain_is(iv, al_wrap((p + 1)), hi, ch_m, csub, cons(ins1, acc))

# Phase 3 of R16-3: Pack paired 3D Euclidean norm-squared trees feeding `(= (vx (v f64 2)) (v.pack (type (v f64 2)) d2_1 d2_2))`:
#   When each `d2_k` is `l.fadd (v.extract vxy2_k 0) (l.fadd (v.extract vxy2_k 1) (l.fmul dz_k dz_k))` with all
#   five scalar intermediates dead outside `d2_k`, collapses the 11 scalar/extract/pack ops into 6 IEEE-754
#   bit-exact `(vec f64 2)` ops: `v.pack vxy2_1 vxy2_2`, `v.packh vxy2_1 vxy2_2`, `v.pack dz_1 dz_2`,
#   `v.mul vz vz`, `v.add vy2 vz2`, `v.add vx2 vsy`!
# local
def xa_air_r16ds_one_use_p(nm: str, um, ext_m) -> bool:
    return (
        (lambda us: (pairp(us) and al_bool((tail(us) is None))))(um.get(nm))
        if (not (nm in ext_m))
        else None
    )

# Resolve SSA var type from current block `iv`/`dm` first (covers freshly cloned `_r16c_*` vars), then `vt`!
# local
def xa_air_r16ds_var_ty(iv: list[Any], opnd, dm, vt):
    if (not al_eq(xa_air_v_op_tag(opnd), sym("var"))):
        return None
    else:
        nm = xa_air_v_op_arg1(opnd)
        k = dm.get(nm)
        if (k is None):
            return xa_air_v_op_type(opnd, vt)
        else:
            ds = xa_air_inst_dsts(al_vec_ref(iv, k))
            if (pairp(ds) and (tail(ds) is None)):
                return xa_air_v_dst_type(head(ds))
            else:
                return None

# Strictly typed matchers for Phase 3 (`xa-air-r16ds-pack-d2`): require exact `f64` scalar types and `(vec f64 2)` vector types!
# local
def xa_air_r16ds_match_ext(iv: list[Any], nm: str, lane: int, dm, um, ext_m, vt):
    if (not al_truthy(xa_air_r16ds_one_use_p(nm, um, ext_m))):
        return None
    else:
        k = dm.get(nm)
        if (k is None):
            return None
        else:
            ins = al_vec_ref(iv, k)
            as_ = xa_air_inst_args(ins)
            dnm = xa_air_r16ds_f64_dst_nm(ins)
            if ((not (dnm is None)) and
                al_equal(str(xa_air_inst_op(ins)), "v.extract") and
                al_num_eq(xa_list_len(as_), 3) and
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
                al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "f64") and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
                al_truthy(xa_air_type_eq_p(xa_air_r16ds_var_ty(iv, nth(1, as_), dm, vt), [sym("vec"), "f64", 2])) and
                al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) and
                al_equal(xa_air_v_op_arg1(nth(2, as_)), lane)):
                return cons(k, xa_air_v_op_arg1(nth(1, as_)))
            else:
                return None

# local
def xa_air_r16ds_match_sq(iv: list[Any], nm: str, dm, um, ext_m, vt):
    if (not al_truthy(xa_air_r16ds_one_use_p(nm, um, ext_m))):
        return None
    else:
        k = dm.get(nm)
        if (k is None):
            return None
        else:
            ins = al_vec_ref(iv, k)
            as_ = xa_air_inst_args(ins)
            dnm = xa_air_r16ds_f64_dst_nm(ins)
            if ((not (dnm is None)) and
                al_equal(str(xa_air_inst_op(ins)), "l.fmul") and
                al_num_eq(xa_list_len(as_), 2) and
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
                al_equal(str(xa_air_r16ds_var_ty(iv, nth(0, as_), dm, vt)), "f64") and
                al_equal(xa_air_v_op_arg1(nth(0, as_)), xa_air_v_op_arg1(nth(1, as_)))):
                return cons(k, xa_air_v_op_arg1(nth(0, as_)))
            else:
                return None

# Match `d2:f64 = l.fadd(v.extract(vxy2:(vec f64 2), 0), l.fadd(v.extract(vxy2, 1), l.fmul(dz:f64, dz)))`.
# local
def xa_air_r16ds_match_d2(iv: list[Any], nm: str, dm, um, ext_m, vt):
    if (not al_truthy(xa_air_r16ds_one_use_p(nm, um, ext_m))):
        return None
    else:
        kd = dm.get(nm)
        if (kd is None):
            return None
        else:
            ins = al_vec_ref(iv, kd)
            as_ = xa_air_inst_args(ins)
            dnm = xa_air_r16ds_f64_dst_nm(ins)
            if (not ((not (dnm is None)) and
                al_equal(str(xa_air_inst_op(ins)), "l.fadd") and
                al_num_eq(xa_list_len(as_), 2) and
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")))):
                return None
            else:
                e0 = xa_air_r16ds_match_ext(iv, xa_air_v_op_arg1(nth(0, as_)), 0, dm, um, ext_m, vt)
                snm = xa_air_v_op_arg1(nth(1, as_))
                ks = (
                    dm.get(snm)
                    if ((not (e0 is None)) and al_truthy(xa_air_r16ds_one_use_p(snm, um, ext_m)))
                    else None
                )
                if (ks is None):
                    return None
                else:
                    sins = al_vec_ref(iv, ks)
                    sas = xa_air_inst_args(sins)
                    sdnm = xa_air_r16ds_f64_dst_nm(sins)
                    if (not ((not (sdnm is None)) and
                        al_equal(str(xa_air_inst_op(sins)), "l.fadd") and
                        al_num_eq(xa_list_len(sas), 2) and
                        al_eq(xa_air_v_op_tag(nth(0, sas)), sym("var")) and
                        al_eq(xa_air_v_op_tag(nth(1, sas)), sym("var")))):
                        return None
                    else:
                        e1 = xa_air_r16ds_match_ext(iv, xa_air_v_op_arg1(nth(0, sas)), 1, dm, um, ext_m, vt)
                        sq = xa_air_r16ds_match_sq(iv, xa_air_v_op_arg1(nth(1, sas)), dm, um, ext_m, vt)
                        if ((not (e1 is None)) and (not (sq is None)) and al_equal(tail(e0), tail(e1))):
                            return [tail(e0), tail(sq), [kd, ks, head(e0), head(e1), head(sq)]]
                        else:
                            return None

# local
def xa_air_r16ds_pack_d2_scan(iv: list[Any], i: int, n: int, dm, um, ext_m, vt, taken, del_m, rep_m, chg):
    if (i >= n):
        return [del_m, rep_m, taken, chg]
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        ds = xa_air_inst_dsts(ins)
        v2ty = [sym("vec"), "f64", 2]
        if (al_equal(op, "v.pack") and
            al_num_eq(xa_list_len(as_), 3) and
            pairp(ds) and
            (tail(ds) is None) and
            (xa_air_inst_facts(ins) is None) and
            (xa_air_inst_attrs(ins) is None) and
            al_truthy(xa_air_type_eq_p(xa_air_v_dst_type(head(ds)), v2ty)) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
            al_truthy(xa_air_type_eq_p(xa_air_v_op_arg1(nth(0, as_)), v2ty)) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")) and
            (not al_equal(xa_air_v_op_arg1(nth(1, as_)), xa_air_v_op_arg1(nth(2, as_))))):
            m1 = xa_air_r16ds_match_d2(iv, xa_air_v_op_arg1(nth(1, as_)), dm, um, ext_m, vt)
            m2 = (
                None
                if (m1 is None)
                else xa_air_r16ds_match_d2(iv, xa_air_v_op_arg1(nth(2, as_)), dm, um, ext_m, vt)
            )
            if ((m1 is None) or (m2 is None)):
                return xa_air_r16ds_pack_d2_scan(iv, al_wrap((i + 1)), n, dm, um, ext_m, vt, taken, del_m, rep_m, chg)
            else:
                vx2 = xa_air_opt_loop_fresh_blk("_r16x2_", "", i, vt, taken)
                t1 = map_put(taken, vx2, True)
                vy2 = xa_air_opt_loop_fresh_blk("_r16y2_", "", i, vt, t1)
                t2 = map_put(t1, vy2, True)
                vz = xa_air_opt_loop_fresh_blk("_r16z_", "", i, vt, t2)
                t3 = map_put(t2, vz, True)
                vz2 = xa_air_opt_loop_fresh_blk("_r16z2_", "", i, vt, t3)
                t4 = map_put(t3, vz2, True)
                vsy = xa_air_opt_loop_fresh_blk("_r16sy_", "", i, vt, t4)
                t5 = map_put(t4, vsy, True)
                is6 = [
                    xa_air_mk_inst(
                        [[vx2, v2ty]],
                        "v.pack",
                        [[sym("imm-type"), v2ty], [sym("var"), nth(0, m1)], [sym("var"), nth(0, m2)]],
                        None,
                        None,
                        None
                    ),
                    xa_air_mk_inst(
                        [[vy2, v2ty]],
                        "v.packh",
                        [[sym("imm-type"), v2ty], [sym("var"), nth(0, m1)], [sym("var"), nth(0, m2)]],
                        None,
                        None,
                        None
                    ),
                    xa_air_mk_inst(
                        [[vz, v2ty]],
                        "v.pack",
                        [[sym("imm-type"), v2ty], [sym("var"), nth(1, m1)], [sym("var"), nth(1, m2)]],
                        None,
                        None,
                        None
                    ),
                    xa_air_mk_inst([[vz2, v2ty]], "v.mul", [[sym("var"), vz], [sym("var"), vz]], None, None, None),
                    xa_air_mk_inst([[vsy, v2ty]], "v.add", [[sym("var"), vy2], [sym("var"), vz2]], None, None, None),
                    xa_air_mk_inst(ds, "v.add", [[sym("var"), vx2], [sym("var"), vsy]], None, None, None)
                ]
                dm1 = xa_air_r16ds_add_set(nth(2, m1), xa_air_r16ds_add_set(nth(2, m2), del_m))
                return xa_air_r16ds_pack_d2_scan(iv, al_wrap((i + 1)), n, dm, um, ext_m, vt, t5, dm1, map_put(rep_m, i, is6), True)
        else:
            return xa_air_r16ds_pack_d2_scan(iv, al_wrap((i + 1)), n, dm, um, ext_m, vt, taken, del_m, rep_m, chg)

# local
def xa_air_r16ds_pack_d2_emit(iv: list[Any], i: int, n: int, del_m, rep_m, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        if (i in del_m):
            return xa_air_r16ds_pack_d2_emit(iv, al_wrap((i + 1)), n, del_m, rep_m, acc)
        elif (i in rep_m):
            return xa_air_r16ds_pack_d2_emit(iv, al_wrap((i + 1)), n, del_m, rep_m, xa_append_fast(reverse(rep_m.get(i)), acc))
        else:
            return xa_air_r16ds_pack_d2_emit(iv, al_wrap((i + 1)), n, del_m, rep_m, cons(al_vec_ref(iv, i), acc))

# local
def xa_air_r16ds_pack_d2(iv: list[Any], ext_m, vt, taken):
    n = al_len(iv)
    sc = xa_air_r16ds_scan_blk(iv, 0, n, {}, {}, 0, 0)
    r = xa_air_r16ds_pack_d2_scan(iv, 0, n, nth(0, sc), nth(1, sc), ext_m, vt, taken, {}, {}, None)
    if (not al_truthy(nth(3, r))):
        return [iv, taken, None]
    else:
        return [xa_air_r16ds_pack_d2_emit(iv, 0, n, nth(0, r), nth(1, r), None), nth(2, r), True]

# local
def xa_air_r16ds_group_loop(iv: list[Any], ins_pos: int, ext_m, vt, taken, rem: int, chg):
    n = al_len(iv)
    if ((rem <= 0) or (ins_pos >= n)):
        return [iv, taken, chg, ins_pos]
    else:
        k = xa_air_r16ds_find_vsqrt(iv, ins_pos, n)
        if (k < 0):
            return [iv, taken, chg, ins_pos]
        else:
            sc = xa_air_r16ds_scan_blk(iv, 0, n, {}, {}, 0, 0)
            dm = nth(0, sc)
            um = nth(1, sc)
            ch = xa_air_r16ds_vchain(iv, k, n, um, ext_m)
            if (ch is None):
                return [iv, taken, chg, ins_pos]
            else:
                end_i = nth(4, ch)
                sr = xa_air_r16ds_scan_range_stores(iv, ins_pos, end_i, None)
                if (not al_truthy(head(sr))):
                    return [iv, taken, chg, ins_pos]
                else:
                    sl = xa_air_r16ds_gslice(iv, ins_pos, k, dm, xa_air_r16ds_chain_roots(iv, ch), {}, 0)
                    if ((sl is None) or
                        (pairp(tail(sr)) and (not al_truthy(xa_air_r16ds_slice_mem_ok_p(iv, map_keys(sl), tail(sr)))))):
                        return [iv, taken, chg, ins_pos]
                    else:
                        ch_m = xa_air_r16ds_ch_map(ch, {})
                        move_m = xa_air_r16ds_gcalc_move(iv, al_wrap((k - 1)), ins_pos, sl, ch_m, um, ext_m, {})
                        er = xa_air_r16ds_emit_slice(iv, ins_pos, k, sl, move_m, vt, taken, {}, xa_air_r16ds_copy_pre(iv, 0, ins_pos, None))
                        a1 = xa_air_r16ds_emit_chain_is(iv, k, end_i, ch_m, nth(1, er), nth(0, er))
                        new_pos = xa_list_len(a1)
                        skip_m = xa_air_r16ds_union_m(move_m, ch_m)
                        niv = xa_air_r16ds_copy_rest(iv, ins_pos, n, skip_m, a1)
                        return xa_air_r16ds_group_loop(niv, new_pos, ext_m, vt, nth(2, er), al_wrap((rem - 1)), True)

# Phase 4 of R16-3: Sink pure `v.load`/`l.load` instructions in `[0 .. hi)` whose FIRST use is `>= hi` (strictly
# after the grouped `v.sqrt`/`v.div` prefix!) right to `hi` whenever no aliasing store sits in `[0 .. hi)`.
# Frees XMM registers that are only needed for post-divider updates so all grouped `sqrtpd`/`divpd` results stay in registers!
# local
def xa_air_r16ds_first_use(us, best: int) -> int:
    if (us is None):
        return best
    else:
        u = head(us)
        return xa_air_r16ds_first_use(tail(us), (u if (u < best) else best))

# local
def xa_air_r16ds_sink_loads_scan(iv: list[Any], i: int, hi: int, um, ext_m, sts, sink_m):
    if (i >= hi):
        return sink_m
    else:
        ins = al_vec_ref(iv, i)
        mi = xa_air_r16ds_const_mem_info(ins)
        ds = xa_air_inst_dsts(ins)
        dnm = (xa_air_v_dst_name(head(ds)) if (pairp(ds) and (tail(ds) is None)) else None)
        if ((not (dnm is None)) and
            pairp(mi) and
            al_eq(head(mi), sym("ld")) and
            ((sts is None) or al_truthy(xa_air_r16ds_ld_disjoint_sts_p(mi, sts))) and
            al_truthy((lambda us: (pairp(us) and al_bool((xa_air_r16ds_first_use(us, 999999999) >= hi))))(um.get(dnm)))):
            return xa_air_r16ds_sink_loads_scan(iv, al_wrap((i + 1)), hi, um, ext_m, sts, map_put(sink_m, i, True))
        else:
            return xa_air_r16ds_sink_loads_scan(iv, al_wrap((i + 1)), hi, um, ext_m, sts, sink_m)

# local
def xa_air_r16ds_sink_loads_emit(iv: list[Any], i: int, hi: int, n: int, sink_m, sunk, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    elif al_num_eq(i, hi):
        return xa_air_r16ds_sink_loads_emit(iv, al_wrap((i + 1)), hi, n, sink_m, None, cons(al_vec_ref(iv, i), xa_append_fast(sunk, acc)))
    elif ((i < hi) and (i in sink_m)):
        return xa_air_r16ds_sink_loads_emit(iv, al_wrap((i + 1)), hi, n, sink_m, cons(al_vec_ref(iv, i), sunk), acc)
    else:
        return xa_air_r16ds_sink_loads_emit(iv, al_wrap((i + 1)), hi, n, sink_m, sunk, cons(al_vec_ref(iv, i), acc))

# local
def xa_air_r16ds_sink_prefix_loads(iv: list[Any], hi: int, ext_m):
    n = al_len(iv)
    sr = xa_air_r16ds_scan_range_stores(iv, 0, al_wrap((hi - 1)), None)
    if ((hi <= 1) or (hi >= n) or (not al_truthy(head(sr)))):
        return cons(iv, None)
    else:
        sc = xa_air_r16ds_scan_blk(iv, 0, n, {}, {}, 0, 0)
        sm = xa_air_r16ds_sink_loads_scan(iv, 0, hi, nth(1, sc), ext_m, tail(sr), {})
        if al_num_eq(al_len(sm), 0):
            return cons(iv, None)
        else:
            return cons(xa_air_r16ds_sink_loads_emit(iv, 0, hi, n, sm, None, None), True)

# local
def xa_air_r16ds_blks(blks: list[Any], b: int, nb: int, vt, taken, acc, chg):
    if (b >= nb):
        return cons((xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else blks), chg)
    else:
        blk = al_vec_ref(blks, b)
        iv = xa_air_blk_insts(blk)
        ni = al_len(iv)
        sc = (
            xa_air_r16ds_scan_blk(iv, 0, ni, {}, {}, 0, 0)
            if ((ni >= 4) and (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))))
            else None
        )
        if ((sc is None) or (nth(2, sc) < 2)):
            return xa_air_r16ds_blks(blks, al_wrap((b + 1)), nb, vt, taken, cons(blk, acc), chg)
        else:
            ext_m = xa_air_r16ds_ext_uses(blks, 0, nb, b, {})
            r = xa_air_r16ds_blk_rounds(iv, ext_m, vt, taken, 16, None)
            iv1 = nth(0, r)
            tk1 = nth(1, r)
            ch1 = nth(2, r)
            k0 = (xa_air_r16ds_find_vsqrt(iv1, 0, al_len(iv1)) if al_truthy(ch1) else -1)
            gr = (
                (
                    lambda sc0:
                        (
                            lambda ch0:
                                (
                                    [iv1, tk1, None, 0]
                                    if (ch0 is None)
                                    else xa_air_r16ds_group_loop(iv1, al_wrap((nth(4, ch0) + 1)), ext_m, vt, tk1, 4, None)
                                )
                        )(xa_air_r16ds_vchain(iv1, k0, al_len(iv1), nth(1, sc0), ext_m))
                )(xa_air_r16ds_scan_blk(iv1, 0, al_len(iv1), {}, {}, 0, 0))
                if (k0 >= 0)
                else [iv1, tk1, None, 0]
            )
            sk = (
                xa_air_r16ds_sink_prefix_loads(nth(0, gr), nth(3, gr), ext_m)
                if al_truthy(nth(2, gr))
                else cons(nth(0, gr), None)
            )
            dr = (
                xa_air_r16ds_pack_d2(head(sk), ext_m, vt, nth(1, gr))
                if (al_truthy(ch1) or al_truthy(nth(2, gr)))
                else [head(sk), nth(1, gr), None]
            )
            iv2 = nth(0, dr)
            tk2 = nth(1, dr)
            ch2 = (ch1 if al_truthy(ch1) else al_or(nth(2, gr), lambda: al_or(tail(sk), lambda: nth(2, dr))))
            nblk = (
                xa_air_mk_blk(
                    b,
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    iv2,
                    xa_air_blk_term(blk),
                    xa_air_blk_attrs(blk)
                )
                if al_truthy(ch2)
                else blk
            )
            return xa_air_r16ds_blks(blks, al_wrap((b + 1)), nb, vt, tk2, cons(nblk, acc), (chg if al_truthy(chg) else ch2))

# Match a full 4-inst `(vec f64 2)` chain starting at `k`: `v.sqrt`, `v.mul`, `v.broadcast`, `v.div`.
# Returns `(k end-i vx-nm num-nm dv-dst-nm)` or `nil`.
# local
def xa_air_r16a4_match_ch(iv: list[Any], k: int, n: int, vt):
    if (al_wrap((k + 3)) > al_wrap((n - 1))):
        return None
    else:
        i0 = al_vec_ref(iv, k)
        i1 = al_vec_ref(iv, al_wrap((k + 1)))
        i2 = al_vec_ref(iv, al_wrap((k + 2)))
        i3 = al_vec_ref(iv, al_wrap((k + 3)))
        v2ty = [sym("vec"), "f64", 2]
        sq = xa_air_r16ds_v2f64_dst(i0)
        mp = xa_air_r16ds_v2f64_dst(i1)
        dn = xa_air_r16ds_v2f64_dst(i2)
        dv = xa_air_r16ds_v2f64_dst(i3)
        a0 = xa_air_inst_args(i0)
        a1 = xa_air_inst_args(i1)
        a2 = xa_air_inst_args(i2)
        a3 = xa_air_inst_args(i3)
        if ((not (sq is None)) and
            (not (mp is None)) and
            (not (dn is None)) and
            (not (dv is None)) and
            al_equal(str(xa_air_inst_op(i0)), "v.sqrt") and
            al_equal(str(xa_air_inst_op(i1)), "v.mul") and
            al_equal(str(xa_air_inst_op(i2)), "v.broadcast") and
            al_equal(str(xa_air_inst_op(i3)), "v.div") and
            al_num_eq(xa_list_len(a0), 1) and
            al_eq(xa_air_v_op_tag(head(a0)), sym("var")) and
            al_num_eq(xa_list_len(a1), 2) and
            al_eq(xa_air_v_op_tag(nth(0, a1)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, a1)), sym("var")) and
            al_num_eq(xa_list_len(a2), 2) and
            al_eq(xa_air_v_op_tag(nth(0, a2)), sym("imm-type")) and
            al_truthy(xa_air_type_eq_p(xa_air_v_op_arg1(nth(0, a2)), v2ty)) and
            al_eq(xa_air_v_op_tag(nth(1, a2)), sym("var")) and
            al_equal(str(xa_air_v_op_type(nth(1, a2), vt)), "f64") and
            al_num_eq(xa_list_len(a3), 2) and
            al_eq(xa_air_v_op_tag(nth(0, a3)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, a3)), sym("var"))):
            vx = xa_air_v_op_arg1(head(a0))
            num = xa_air_v_op_arg1(nth(1, a2))
            if (((al_equal(xa_air_v_op_arg1(nth(0, a1)), vx) and al_equal(xa_air_v_op_arg1(nth(1, a1)), sq)) or
                    (al_equal(xa_air_v_op_arg1(nth(0, a1)), sq) and al_equal(xa_air_v_op_arg1(nth(1, a1)), vx))) and
                al_equal(xa_air_v_op_arg1(nth(0, a3)), dn) and
                al_equal(xa_air_v_op_arg1(nth(1, a3)), mp)):
                return [k, al_wrap((k + 3)), vx, num, dv, sq, mp, dn]
            else:
                return None
        else:
            return None

# local
def xa_air_r16a4_uses_before_p(us, lim: int) -> bool:
    if (us is None):
        return None
    elif (head(us) <= lim):
        return True
    else:
        return xa_air_r16a4_uses_before_p(tail(us), lim)

# Find next pair of widenable adjacent 128-bit chains `(c1 c2)` in `iv` starting at `i`.
# local
def xa_air_r16a4_find_pair(iv: list[Any], i: int, n: int, um, ext_m, vt):
    if (i >= n):
        return None
    else:
        c1 = xa_air_r16a4_match_ch(iv, i, n, vt)
        if ((c1 is None) or
            (not al_truthy(xa_air_r16ds_one_use_p(nth(5, c1), um, ext_m))) or
            (not al_truthy(xa_air_r16ds_one_use_p(nth(6, c1), um, ext_m))) or
            (not al_truthy(xa_air_r16ds_one_use_p(nth(7, c1), um, ext_m)))):
            return xa_air_r16a4_find_pair(iv, al_wrap((i + 1)), n, um, ext_m, vt)
        else:
            k2 = xa_air_r16ds_find_vsqrt(iv, al_wrap((nth(1, c1) + 1)), n)
            if ((k2 < 0) or (al_wrap((k2 - nth(1, c1))) > 32)):
                return xa_air_r16a4_find_pair(iv, al_wrap((nth(1, c1) + 1)), n, um, ext_m, vt)
            else:
                c2 = xa_air_r16a4_match_ch(iv, k2, n, vt)
                if ((not (c2 is None)) and
                    al_equal(nth(3, c1), nth(3, c2)) and
                    (not al_truthy(xa_air_r16a4_uses_before_p(um.get(nth(4, c1)), nth(1, c2)))) and
                    al_truthy(xa_air_r16ds_one_use_p(nth(5, c2), um, ext_m)) and
                    al_truthy(xa_air_r16ds_one_use_p(nth(6, c2), um, ext_m)) and
                    al_truthy(xa_air_r16ds_one_use_p(nth(7, c2), um, ext_m))):
                    return cons(c1, c2)
                else:
                    return xa_air_r16a4_find_pair(iv, al_wrap((nth(1, c1) + 1)), n, um, ext_m, vt)

# local
def xa_air_r16a4_widen_one(iv: list[Any], c1, c2, vt, taken):
    k1 = nth(0, c1)
    k2 = nth(0, c2)
    v4ty = [sym("vec"), "f64", 4]
    v2ty = [sym("vec"), "f64", 2]
    ypk = xa_air_opt_loop_fresh_blk("_a4pk_", "", k2, vt, taken)
    t1 = map_put(taken, ypk, True)
    ysq = xa_air_opt_loop_fresh_blk("_a4sq_", "", k2, vt, t1)
    t2 = map_put(t1, ysq, True)
    ymp = xa_air_opt_loop_fresh_blk("_a4mp_", "", k2, vt, t2)
    t3 = map_put(t2, ymp, True)
    ydn = xa_air_opt_loop_fresh_blk("_a4dn_", "", k2, vt, t3)
    t4 = map_put(t3, ydn, True)
    ydv = xa_air_opt_loop_fresh_blk("_a4dv_", "", k2, vt, t4)
    t5 = map_put(t4, ydv, True)
    i8 = [
        xa_air_mk_inst(
            [[ypk, v4ty]],
            "v.pack",
            [[sym("imm-type"), v4ty], [sym("var"), nth(2, c1)], [sym("var"), nth(2, c2)]],
            None,
            None,
            None
        ),
        xa_air_mk_inst([[ysq, v4ty]], "v.sqrt", [[sym("var"), ypk]], None, None, None),
        xa_air_mk_inst([[ymp, v4ty]], "v.mul", [[sym("var"), ypk], [sym("var"), ysq]], None, None, None),
        xa_air_mk_inst(
            [[ydn, v4ty]],
            "v.broadcast",
            [[sym("imm-type"), v4ty], [sym("var"), nth(3, c1)]],
            None,
            None,
            None
        ),
        xa_air_mk_inst([[ydv, v4ty]], "v.div", [[sym("var"), ydn], [sym("var"), ymp]], None, None, None),
        xa_air_mk_inst(
            [[nth(4, c1), v2ty]],
            "v.extract",
            [[sym("imm-type"), v2ty], [sym("var"), ydv], [sym("imm-i"), 0]],
            None,
            None,
            None
        ),
        xa_air_mk_inst(
            [[nth(4, c2), v2ty]],
            "v.extract",
            [[sym("imm-type"), v2ty], [sym("var"), ydv], [sym("imm-i"), 1]],
            None,
            None,
            None
        ),
        xa_air_mk_inst(None, "v.zeroupper", None, None, None, None)
    ]
    del_m = map_put(map_put(map_put(map_put(map_put(map_put(map_put({}, k1, True), al_wrap((k1 + 1)), True), al_wrap((k1 + 2)), True), al_wrap((k1 + 3)), True), al_wrap((k2 + 1)), True), al_wrap((k2 + 2)), True), al_wrap((k2 + 3)), True)
    return cons(xa_air_r16ds_pack_d2_emit(iv, 0, al_len(iv), del_m, map_put({}, k2, i8), None), t5)

# local
def xa_air_r16a4_widen_iv(iv: list[Any], ext_m, vt, taken, rem: int, cnt: int):
    if (rem <= 0):
        return [iv, taken, cnt]
    else:
        sc = xa_air_r16ds_scan_blk(iv, 0, al_len(iv), {}, {}, 0, 0)
        pr = xa_air_r16a4_find_pair(iv, 0, al_len(iv), nth(1, sc), ext_m, vt)
        if (pr is None):
            return [iv, taken, cnt]
        else:
            r = xa_air_r16a4_widen_one(iv, head(pr), tail(pr), vt, taken)
            return xa_air_r16a4_widen_iv(head(r), ext_m, vt, tail(r), al_wrap((rem - 1)), al_wrap((cnt + 1)))

# Collision-free fresh renaming of every SSA var defined in `ps`/`iv` via `xa-air-opt-loop-fresh-blk`!
# local
def xa_air_r16a4_ren_ps(ps, sfx: str, idx: int, vt, taken, sm, acc):
    if (ps is None):
        return [reverse(acc), sm, taken]
    else:
        p = head(ps)
        nm = xa_air_v_param_name(p)
        nn = xa_air_opt_loop_fresh_blk((nm + sfx), "", idx, vt, taken)
        return xa_air_r16a4_ren_ps(tail(ps), sfx, al_wrap((idx + 1)), vt, map_put(taken, nn, True), map_put(sm, nm, [sym("var"), nn]), cons([nn, xa_air_v_param_type(p), xa_air_v_param_facts(p)], acc))

# local
def xa_air_r16a4_ren_ds(ds, sfx: str, idx: int, vt, taken, sm, acc):
    if (ds is None):
        return [reverse(acc), sm, taken]
    else:
        d = head(ds)
        nm = xa_air_v_dst_name(d)
        nn = xa_air_opt_loop_fresh_blk((nm + sfx), "", idx, vt, taken)
        return xa_air_r16a4_ren_ds(tail(ds), sfx, al_wrap((idx + 1)), vt, map_put(taken, nn, True), map_put(sm, nm, [sym("var"), nn]), cons([nn, xa_air_v_dst_type(d)], acc))

# local
def xa_air_r16a4_ren_iv(iv: list[Any], i: int, n: int, sfx: str, vt, taken, sm, acc):
    if (i >= n):
        return [xa_air_list_to_vec(reverse(acc)), sm, taken]
    else:
        ins = al_vec_ref(iv, i)
        as1 = xa_air_opt_subst_ops(xa_air_inst_args(ins), sm, None)
        dr = xa_air_r16a4_ren_ds(xa_air_inst_dsts(ins), sfx, i, vt, taken, sm, None)
        return xa_air_r16a4_ren_iv(iv, al_wrap((i + 1)), n, sfx, vt, nth(2, dr), nth(1, dr), cons(
            xa_air_mk_inst(
                nth(0, dr),
                xa_air_inst_op(ins),
                as1,
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            ),
            acc
        ))

# local
def xa_air_r16a4_ren_ref(ref, old_nm: str, new_nm: str, sm):
    tnm = xa_air_r16_ref_nm(ref)
    as1 = xa_air_opt_subst_ops(xa_air_r16_ref_args(ref), sm, None)
    return [sym("blk-ref"), (new_nm if al_equal(tnm, old_nm) else tnm), as1]

# local
def xa_air_r16a4_pvars(ps, acc):
    if (ps is None):
        return reverse(acc)
    else:
        return xa_air_r16a4_pvars(tail(ps), cons([sym("var"), xa_air_v_param_name(head(ps))], acc))

# Dual-dispatch 3-block tail-loop `(entry -> br exit body, body -> jump entry)` behind `lv-avx2`!
def xa_air_opt_r16_avx2_divsqrt_fn(fn):
    blks = xa_air_fn_blocks(fn)
    nb = al_len(blks)
    at = xa_air_fn_attrs(fn)
    if ((not al_truthy(xa_air_opt_loop_enabled_p(fn))) or
        (not al_num_eq(nb, 3)) or
        al_truthy(xa_air_v_has_attr_p(at, "opt-size")) or
        al_truthy(xa_air_v_has_attr_p(at, "wproof-body")) or
        al_truthy(xa_air_v_has_attr_p(at, "ffi-export")) or
        al_truthy(xa_air_opt_lv_avx2_p(fn))):
        return fn
    else:
        b0 = blks[0]
        b1 = blks[1]
        b2 = blks[2]
        t0 = xa_air_blk_term(b0)
        t1 = xa_air_blk_term(b1)
        t2 = xa_air_blk_term(b2)
        if (not ((not (t0 is None)) and
            al_equal(str(xa_air_term_op(t0)), "br") and
            al_num_eq(xa_list_len(xa_air_term_args(t0)), 3) and
            (not (t1 is None)) and
            al_equal(str(xa_air_term_op(t1)), "ret") and
            al_num_eq(al_len(xa_air_blk_insts(b1)), 0) and
            (not (t2 is None)) and
            al_equal(str(xa_air_term_op(t2)), "jump") and
            al_num_eq(xa_list_len(xa_air_term_args(t2)), 1) and
            al_equal(xa_air_r16_ref_nm(nth(1, xa_air_term_args(t0))), str(xa_air_blk_name(b1))) and
            al_equal(xa_air_r16_ref_nm(nth(2, xa_air_term_args(t0))), str(xa_air_blk_name(b2))) and
            (xa_air_blk_params(b1) is None) and
            (xa_air_blk_params(b2) is None) and
            al_equal(xa_air_r16_ref_nm(head(xa_air_term_args(t2))), str(xa_air_blk_name(b0))))):
            return fn
        else:
            vt = xa_air_fn_valtbl(fn)
            bi = xa_air_fn_blkidx(fn)
            ext_m = xa_air_r16ds_ext_uses(blks, 0, nb, 2, {})
            wr = xa_air_r16a4_widen_iv(xa_air_blk_insts(b2), ext_m, vt, bi, 8, 0)
            if (nth(2, wr) < 1):
                return fn
            else:
                tk0 = nth(1, wr)
                hnm = str(xa_air_blk_name(b0))
                hs2 = xa_air_opt_loop_fresh_blk("_a4s2_", "", 0, vt, tk0)
                tk1 = map_put(tk0, hs2, True)
                ha4 = xa_air_opt_loop_fresh_blk("_a4h_", "", 0, vt, tk1)
                tk2 = map_put(tk1, ha4, True)
                ba4 = xa_air_opt_loop_fresh_blk("_a4b_", "", 0, vt, tk2)
                tk3 = map_put(tk2, ba4, True)
                ea4 = xa_air_opt_loop_fresh_blk("_a4e_", "", 0, vt, tk3)
                tk4 = map_put(tk3, ea4, True)
                hx = xa_air_opt_loop_fresh_blk("_a4hx_", "", 0, vt, tk4)
                tk5 = map_put(tk4, hx, True)
                ps0 = xa_air_blk_params(b0)
                pv0 = xa_air_r16a4_pvars(ps0, None)
                r_h0 = xa_air_r16a4_ren_ps(ps0, "_s2_", 0, vt, tk5, {}, None)
                r_h0i = xa_air_r16a4_ren_iv(xa_air_blk_insts(b0), 0, al_len(xa_air_blk_insts(b0)), "_s2_", vt, nth(2, r_h0), nth(1, r_h0), None)
                sm_s2 = nth(1, r_h0i)
                tk6 = nth(2, r_h0i)
                b_hs2 = xa_air_mk_blk(
                    1,
                    hs2,
                    nth(0, r_h0),
                    nth(0, r_h0i),
                    xa_air_mk_term(
                        "br",
                        [
                            head(xa_air_opt_subst_ops([nth(0, xa_air_term_args(t0))], sm_s2, None)),
                            nth(1, xa_air_term_args(t0)),
                            nth(2, xa_air_term_args(t0))
                        ],
                        xa_air_term_src(t0),
                        xa_air_term_attrs(t0)
                    ),
                    xa_air_blk_attrs(b0)
                )
                b_e1 = xa_air_mk_blk(
                    2,
                    xa_air_blk_name(b1),
                    None,
                    xa_air_blk_insts(b1),
                    xa_air_mk_term(
                        "ret",
                        xa_air_opt_subst_ops(xa_air_term_args(t1), sm_s2, None),
                        xa_air_term_src(t1),
                        xa_air_term_attrs(t1)
                    ),
                    xa_air_blk_attrs(b1)
                )
                r_b2 = xa_air_r16a4_ren_iv(xa_air_blk_insts(b2), 0, al_len(xa_air_blk_insts(b2)), "_s2_", vt, tk6, sm_s2, None)
                tk7 = nth(2, r_b2)
                b_b2 = xa_air_mk_blk(
                    3,
                    xa_air_blk_name(b2),
                    None,
                    nth(0, r_b2),
                    xa_air_mk_term(
                        "jump",
                        [xa_air_r16a4_ren_ref(head(xa_air_term_args(t2)), hnm, hs2, nth(1, r_b2))],
                        xa_air_term_src(t2),
                        xa_air_term_attrs(t2)
                    ),
                    xa_air_blk_attrs(b2)
                )
                r_ha = xa_air_r16a4_ren_ps(ps0, "_a4_", 0, vt, tk7, {}, None)
                r_hai = xa_air_r16a4_ren_iv(xa_air_blk_insts(b0), 0, al_len(xa_air_blk_insts(b0)), "_a4_", vt, nth(2, r_ha), nth(1, r_ha), None)
                sm_a4 = nth(1, r_hai)
                tk8 = nth(2, r_hai)
                b_ha4 = xa_air_mk_blk(
                    4,
                    ha4,
                    nth(0, r_ha),
                    nth(0, r_hai),
                    xa_air_mk_term(
                        "br",
                        [
                            head(xa_air_opt_subst_ops([nth(0, xa_air_term_args(t0))], sm_a4, None)),
                            [sym("blk-ref"), ea4, None],
                            [sym("blk-ref"), ba4, None]
                        ],
                        xa_air_term_src(t0),
                        xa_air_term_attrs(t0)
                    ),
                    xa_air_blk_attrs(b0)
                )
                b_ea4 = xa_air_mk_blk(
                    5,
                    ea4,
                    None,
                    [xa_air_mk_inst(None, "v.zeroupper", None, None, None, None)],
                    xa_air_mk_term(
                        "ret",
                        xa_air_opt_subst_ops(xa_air_term_args(t1), sm_a4, None),
                        xa_air_term_src(t1),
                        xa_air_term_attrs(t1)
                    ),
                    None
                )
                r_ba = xa_air_r16a4_ren_iv(nth(0, wr), 0, al_len(nth(0, wr)), "_a4_", vt, tk8, sm_a4, None)
                b_ba4 = xa_air_mk_blk(
                    6,
                    ba4,
                    None,
                    nth(0, r_ba),
                    xa_air_mk_term(
                        "jump",
                        [xa_air_r16a4_ren_ref(head(xa_air_term_args(t2)), hnm, ha4, nth(1, r_ba))],
                        xa_air_term_src(t2),
                        xa_air_term_attrs(t2)
                    ),
                    xa_air_blk_attrs(b2)
                )
                b_sel = xa_air_mk_blk(
                    0,
                    hnm,
                    ps0,
                    [xa_air_mk_inst([[hx, "b1"]], "l.cpu.has", [[sym("imm-sym"), "avx2-fma"]], None, None, None)],
                    xa_air_mk_term(
                        "br",
                        [[sym("var"), hx], [sym("blk-ref"), ha4, pv0], [sym("blk-ref"), hs2, pv0]],
                        None,
                        None
                    ),
                    ["lv-avx2"]
                )
                return xa_air_opt_lv_avx2_eff(xa_air_opt_rebuild_fn(fn, [b_sel, b_hs2, b_e1, b_b2, b_ha4, b_ea4, b_ba4]))

def xa_air_opt_r16_f64_divsqrt_slp_fn(fn):
    if ((not al_truthy(xa_air_opt_loop_enabled_p(fn))) or
        al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "opt-size")) or
        al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "wproof-body"))):
        return fn
    else:
        blks = xa_air_fn_blocks(fn)
        nb = al_len(blks)
        r = xa_air_r16ds_blks(blks, 0, nb, xa_air_fn_valtbl(fn), {}, None, None)
        if (not al_truthy(tail(r))):
            return fn
        else:
            return xa_air_opt_r16_avx2_divsqrt_fn(xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn, head(r))))

# local
def xa_air_r16_ref_nm(ref):
    if al_eq(xa_air_v_op_tag(ref), sym("blk-ref")):
        return str(xa_air_v_op_arg1(ref))
    else:
        return ""

# local
def xa_air_r16_ref_args(ref):
    if al_eq(xa_air_v_op_tag(ref), sym("blk-ref")):
        return xa_air_v_op_arg2(ref)
    else:
        return None

# Direct AIR-L text wrapper for `xa-air-opt-r16-f64-divsqrt-slp-fn` (used by unit tests).
def xa_air_opt_r16_f64_divsqrt_slp_text(txt: str) -> str:
    pr = xa_air_parse_str(txt)
    if (head(pr) is None):
        raise RuntimeError(tail(pr))
    else:
        m = tail(pr)
        fns = xa_air_mod_funcs(m)
        return xa_air_print_mod(
            xa_air_mk_mod(
                xa_air_mod_name(m),
                xa_air_mod_data(m),
                xa_air_r16ds_map_fns(fns, None),
                xa_air_mod_attrs(m)
            )
        )

# local
def xa_air_r16ds_map_fns(fns, acc):
    if (fns is None):
        return reverse(acc)
    else:
        return xa_air_r16ds_map_fns(tail(fns), cons(xa_air_opt_r16_f64_divsqrt_slp_fn(head(fns)), acc))

