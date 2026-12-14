# [Alien pure view (python) | 226 fns, 0 structs | 0 effectful]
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
def al_div(a, b):  # integers: floored division; floats: IEEE 754 division; mixing int and float is an error
    if type(a) is int and type(b) is int: return a // b
    if type(a) is float and type(b) is float:
        if b == 0.0:
            if a == 0.0 or a != a: return float("nan")
            return float("-inf") if ((a < 0.0) != (str(b) == "-0.0")) else float("inf")
        return a / b
    raise TypeError("Cannot mix integer and float operands")
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_map_fold(fn, init, m):  # unordered fold calling fn(acc, k, v) for each entry
    if not callable(fn): raise TypeError("map-fold: expected function")
    if not isinstance(m, dict): raise TypeError("map-fold: expected map")
    acc = init
    for k, v in m.items(): acc = fn(acc, k, v)
    return acc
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
    if ((rem <= 0) or (budget <= 0) or (nb > 4800)):
        return fn
    else:
        h1 = xa_air_opt_ll_find_site_ex(
            0,
            nb,
            xa_air_fn_name(fn),
            xa_air_fn_rets(fn),
            ceff,
            blocks,
            xa_air_fn_valtbl(fn),
            cands,
            budget,
            5200,
            True
        )
        hit = (
            h1
            if (not (h1 is None))
            else xa_air_opt_ll_find_site_ex(
                0,
                nb,
                xa_air_fn_name(fn),
                xa_air_fn_rets(fn),
                ceff,
                blocks,
                xa_air_fn_valtbl(fn),
                cands,
                budget,
                5200,
                None
            )
        )
        if (hit is None):
            return fn
        else:
            return xa_air_r16il_loop(xa_air_opt_ll_apply_pub(fn, hit), cands, al_wrap((rem - 1)), al_wrap((budget - nth(4, hit))))

# Per-function R16 leaf-pwf inline task (order-preserving `pmap-vec` worker for >= 8 fns).
# local
def xa_air_r16il_one(fn, ptw_m, cands):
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
    f1 = (xa_air_r16il_loop(fn, cands, 64, 4800) if al_truthy(ok) else fn)
    if al_eq(f1, fn):
        return fn
    else:
        return xa_air_opt_l_cfg_dce(xa_air_opt_r5_stride_bce_fn(xa_air_opt_r6_vec_len_opt_fn(f1)))

# local
def xa_air_r16il_par_task(t0):
    return xa_air_r16il_one(nth(0, t0), nth(1, t0), nth(2, t0))

# local
def xa_air_r16il_mk_tasks(fns, ptw_m, cands, acc):
    if (fns is None):
        return xa_air_list_to_vec(reverse(acc))
    else:
        return xa_air_r16il_mk_tasks(tail(fns), ptw_m, cands, cons([head(fns), ptw_m, cands], acc))

# local
def xa_air_r16il_map(fns, ptw_m, cands, acc):
    if ((acc is None) and (xa_list_len(fns) >= 8)):
        return xa_be_x64_vec_to_list(pmap_vec(xa_air_r16il_par_task, xa_air_r16il_mk_tasks(fns, ptw_m, cands, None)))
    elif (fns is None):
        return reverse(acc)
    else:
        return xa_air_r16il_map(tail(fns), ptw_m, cands, cons(xa_air_r16il_one(head(fns), ptw_m, cands), acc))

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
    elif (i in del_m):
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

# Rewrite one `len-lin` peer term list `(c v) ...` through SSA renaming map `sm`.
# local
def xa_air_r16a4_ren_ll_terms(terms, sm, acc):
    if (terms is None):
        return reverse(acc)
    else:
        tm = head(terms)
        v = nth(1, tm)
        r = sm.get(v)
        v1 = (head(tail(r)) if (pairp(r) and al_eq(head(r), sym("var"))) else v)
        return xa_air_r16a4_ren_ll_terms(tail(terms), sm, cons([nth(0, tm), v1], acc))

# Rewrite peer-referencing facts (`len-of` and `len-lin`) through SSA renaming map `sm`.
# local
def xa_air_r16a4_ren_fact(f, sm):
    if (not pairp(f)):
        return f
    elif (al_equal(head(f), "len-of") and pairp(tail(f))):
        r = sm.get(nth(1, f))
        if (pairp(r) and al_eq(head(r), sym("var"))):
            return ["len-of", head(tail(r))]
        else:
            return f
    elif (al_equal(head(f), "len-lin") and pairp(tail(f)) and pairp(tail(tail(f)))):
        return cons("len-lin", cons(nth(1, f), xa_air_r16a4_ren_ll_terms(tail(tail(f)), sm, None)))
    else:
        return f

# Rewrite every fact in `fs` through SSA renaming map `sm`.
# local
def xa_air_r16a4_ren_facts(fs, sm, acc):
    if (fs is None):
        return reverse(acc)
    else:
        return xa_air_r16a4_ren_facts(tail(fs), sm, cons(xa_air_r16a4_ren_fact(head(fs), sm), acc))

# Rewrite operands in `ops` through `sm`, including `imm-fact` payloads (`h.refine`).
# local
def xa_air_r16a4_ren_ops(ops, sm, acc):
    if (ops is None):
        return reverse(acc)
    else:
        op = head(ops)
        op1 = (
            [sym("imm-fact"), xa_air_r16a4_ren_fact(xa_air_v_op_arg1(op), sm)]
            if al_eq(xa_air_v_op_tag(op), sym("imm-fact"))
            else xa_air_opt_subst_op(op, sm)
        )
        return xa_air_r16a4_ren_ops(tail(ops), sm, cons(op1, acc))

# Pass 1 of parameter renaming: allocate fresh names and populate `sm` for all parameters first.
# local
def xa_air_r16a4_ren_ps_names(ps, sfx: str, idx: int, vt, taken, sm, acc):
    if (ps is None):
        return [reverse(acc), sm, taken]
    else:
        p = head(ps)
        nm = xa_air_v_param_name(p)
        nn = xa_air_opt_loop_fresh_blk((nm + sfx), "", idx, vt, taken)
        return xa_air_r16a4_ren_ps_names(tail(ps), sfx, al_wrap((idx + 1)), vt, map_put(taken, nn, True), map_put(sm, nm, [sym("var"), nn]), cons([nn, xa_air_v_param_type(p), xa_air_v_param_facts(p)], acc))

# Pass 2 of parameter renaming: rewrite every parameter's relational facts through the complete `sm`.
# local
def xa_air_r16a4_ren_ps_facts(ps, sm, acc):
    if (ps is None):
        return reverse(acc)
    else:
        p = head(ps)
        fs = nth(2, p)
        return xa_air_r16a4_ren_ps_facts(tail(ps), sm, cons([nth(0, p), nth(1, p), (None if (fs is None) else xa_air_r16a4_ren_facts(fs, sm, None))], acc))

# Collision-free fresh renaming of every SSA var defined in `ps`/`iv` (including `len-of`/`len-lin` facts).
# local
def xa_air_r16a4_ren_ps(ps, sfx: str, idx: int, vt, taken, sm, acc):
    r1 = xa_air_r16a4_ren_ps_names(ps, sfx, idx, vt, taken, sm, acc)
    return [xa_air_r16a4_ren_ps_facts(nth(0, r1), nth(1, r1), None), nth(1, r1), nth(2, r1)]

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
        as1 = xa_air_r16a4_ren_ops(xa_air_inst_args(ins), sm, None)
        fs0 = xa_air_inst_facts(ins)
        fs1 = (None if (fs0 is None) else xa_air_r16a4_ren_facts(fs0, sm, None))
        dr = xa_air_r16a4_ren_ds(xa_air_inst_dsts(ins), sfx, i, vt, taken, sm, None)
        return xa_air_r16a4_ren_iv(iv, al_wrap((i + 1)), n, sfx, vt, nth(2, dr), nth(1, dr), cons(
            xa_air_mk_inst(
                nth(0, dr),
                xa_air_inst_op(ins),
                as1,
                fs1,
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
        al_truthy(xa_air_v_has_attr_p(at, "no-loop-vec")) or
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
    at = xa_air_fn_attrs(fn)
    if ((not al_truthy(xa_air_opt_loop_enabled_p(fn))) or
        al_truthy(xa_air_v_has_attr_p(at, "no-loop-vec")) or
        al_truthy(xa_air_v_has_attr_p(at, "opt-size")) or
        al_truthy(xa_air_v_has_attr_p(at, "wproof-body"))):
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

# True when `blk` has zero calls and is neither `handler` nor already `cold` nor a `loop-header`.
# local
def xa_air_r17hl_plain_blk_p(blk) -> bool:
    at = xa_air_blk_attrs(blk)
    return (
        al_bool((not al_truthy(xa_air_v_has_attr_p(at, "handler")))) and
        (
            al_bool((not al_truthy(xa_air_v_has_attr_p(at, "cold")))) and
            al_bool((not al_truthy(xa_air_v_has_attr_p(at, "loop-header"))))
        )
    )

# local
def xa_air_r17hl_no_call_p(iv: list[Any], i: int, n: int) -> bool:
    if (i >= n):
        return True
    elif al_truthy(xa_air_v_any_call_op_p(str(xa_air_inst_op(al_vec_ref(iv, i))))):
        return None
    else:
        return xa_air_r17hl_no_call_p(iv, al_wrap((i + 1)), n)

# Tail-recursive 1..3-hop hot-continuation cost check: returns total insts to `hbid` (`<= 10`) or -1.
# local
def xa_air_r17hl_hot_cost_wl(wl, hbid: int, blks: list[Any], bi, lset) -> int:
    if (wl is None):
        return -1
    else:
        it = head(wl)
        bid = nth(0, it)
        hops = nth(1, it)
        acc = nth(2, it)
        rest = tail(wl)
        if al_num_eq(bid, hbid):
            return acc
        elif ((hops <= 0) or (acc > 10) or (not (bid in lset))):
            return xa_air_r17hl_hot_cost_wl(rest, hbid, blks, bi, lset)
        else:
            blk = al_vec_ref(blks, bid)
            iv = xa_air_blk_insts(blk)
            ni = al_len(iv)
            tm = xa_air_blk_term(blk)
            top = ("" if (tm is None) else str(xa_air_term_op(tm)))
            tas = (None if (tm is None) else xa_air_term_args(tm))
            if ((ni > 6) or
                (not al_truthy(xa_air_r17hl_plain_blk_p(blk))) or
                (not al_truthy(xa_air_r17hl_no_call_p(iv, 0, ni)))):
                return xa_air_r17hl_hot_cost_wl(rest, hbid, blks, bi, lset)
            elif (al_equal(top, "jump") and
                al_num_eq(xa_list_len(tas), 1) and
                al_eq(xa_air_v_op_tag(head(tas)), sym("blk-ref"))):
                ti = bi.get(str(xa_air_v_op_arg1(head(tas))))
                return xa_air_r17hl_hot_cost_wl((rest if (ti is None) else cons([ti, al_wrap((hops - 1)), al_wrap((acc + ni))], rest)), hbid, blks, bi, lset)
            elif (al_equal(top, "br") and
                al_num_eq(xa_list_len(tas), 3) and
                al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) and
                al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref"))):
                t1 = bi.get(str(xa_air_v_op_arg1(nth(1, tas))))
                t2 = bi.get(str(xa_air_v_op_arg1(nth(2, tas))))
                w1 = (rest if (t2 is None) else cons([t2, al_wrap((hops - 1)), al_wrap((acc + ni))], rest))
                w2 = (w1 if (t1 is None) else cons([t1, al_wrap((hops - 1)), al_wrap((acc + ni))], w1))
                return xa_air_r17hl_hot_cost_wl(w2, hbid, blks, bi, lset)
            else:
                return xa_air_r17hl_hot_cost_wl(rest, hbid, blks, bi, lset)

# local
def xa_air_r17hl_hot_cost(bid: int, hbid: int, blks: list[Any], bi, lset, hops: int, acc: int) -> int:
    return xa_air_r17hl_hot_cost_wl([[bid, hops, acc]], hbid, blks, bi, lset)

# Collect total instructions reachable from `wl` inside `lset` (stopping at `hbid` and `hot-bid`), up to `fuel` blocks.
# local
def xa_air_r17hl_cold_sub(wl, hbid: int, hot_bid: int, blks: list[Any], bi, lset, seen, tot: int, fuel: int):
    if ((wl is None) or (fuel <= 0)):
        return cons(tot, seen)
    else:
        b = head(wl)
        if (al_num_eq(b, hbid) or al_num_eq(b, hot_bid) or (not (b in lset)) or (b in seen)):
            return xa_air_r17hl_cold_sub(tail(wl), hbid, hot_bid, blks, bi, lset, seen, tot, fuel)
        else:
            blk = al_vec_ref(blks, b)
            iv = xa_air_blk_insts(blk)
            tm = xa_air_blk_term(blk)
            tgs = (None if (tm is None) else xa_air_r3db_targs(xa_air_term_args(tm), bi, None))
            return xa_air_r17hl_cold_sub(xa_rev_prepend(tgs, tail(wl)), hbid, hot_bid, blks, bi, lset, map_put(seen, b, True), al_wrap((tot + al_len(iv))), al_wrap((fuel - 1)))

# True when every predecessor of `b` is inside `sub-m` (so marking `b` cold affects no hot path outside `cold-root`).
# local
def xa_air_r17hl_all_in(ps, sub_m):
    if (ps is None):
        return True
    elif (head(ps) in sub_m):
        return xa_air_r17hl_all_in(tail(ps), sub_m)
    else:
        return None

# Fixed-point filter of `sub-m`: keep `cold-root` plus every block in `sub-m` whose predecessors all lie in `owned-m`.
# local
def xa_air_r17hl_grow_owned(ks, preds_m, owned_m, chg):
    if (ks is None):
        return cons(owned_m, chg)
    else:
        b = head(ks)
        if ((not (b in owned_m)) and al_truthy(xa_air_r17hl_all_in(preds_m.get(b), owned_m))):
            return xa_air_r17hl_grow_owned(tail(ks), preds_m, map_put(owned_m, b, True), True)
        else:
            return xa_air_r17hl_grow_owned(tail(ks), preds_m, owned_m, chg)

# local
def xa_air_r17hl_owned_fix(ks, preds_m, owned_m, rem: int):
    if (rem <= 0):
        return owned_m
    else:
        r = xa_air_r17hl_grow_owned(ks, preds_m, owned_m, None)
        if (not al_truthy(tail(r))):
            return head(r)
        else:
            return xa_air_r17hl_owned_fix(ks, preds_m, head(r), al_wrap((rem - 1)))

# local
def xa_air_r17hl_mark_m(ks, blks: list[Any], cold_m):
    if (ks is None):
        return cold_m
    else:
        b = head(ks)
        blk = al_vec_ref(blks, b)
        return xa_air_r17hl_mark_m(tail(ks), blks, (map_put(cold_m, b, True) if ((b > 0) and al_truthy(xa_air_r17hl_plain_blk_p(blk))) else cold_m))

# local
def xa_air_r17hl_try_arm(b: int, hot_bid: int, cold_bid: int, hbid: int, blks: list[Any], bi, preds_m, lset, hm, cold_m):
    ps = preds_m.get(cold_bid)
    hc = (
        xa_air_r17hl_hot_cost(hot_bid, hbid, blks, bi, lset, 3, 0)
        if ((not al_num_eq(b, hbid)) and
            (not (b in hm)) and
            (not (cold_bid in hm)) and
            (not (hot_bid in hm)) and
            (hot_bid in lset) and
            (cold_bid in lset) and
            pairp(ps) and
            (tail(ps) is None) and
            al_num_eq(head(ps), b) and
            (not al_num_eq(cold_bid, hbid)) and
            (not al_num_eq(cold_bid, b)) and
            al_truthy(xa_air_r17hl_plain_blk_p(al_vec_ref(blks, cold_bid))))
        else -1
    )
    if ((hc < 0) or (hc > 10)):
        return cold_m
    else:
        sr = xa_air_r17hl_cold_sub([cold_bid], hbid, hot_bid, blks, bi, lset, {}, 0, 32)
        ctot = head(sr)
        sub_m = tail(sr)
        if ((ctot < 18) or (ctot < al_wrap((al_wrap((hc + 1)) * 2)))):
            return cold_m
        else:
            owned = xa_air_r17hl_owned_fix(map_keys(sub_m), preds_m, map_put({}, cold_bid, True), 12)
            return xa_air_r17hl_mark_m(map_keys(owned), blks, cold_m)

# local
def xa_air_r17hl_scan_loop(bids, hbid: int, blks: list[Any], bi, preds_m, lset, hm, cold_m):
    if (bids is None):
        return cold_m
    else:
        b = head(bids)
        blk = al_vec_ref(blks, b)
        tm = xa_air_blk_term(blk)
        tas = (None if (tm is None) else xa_air_term_args(tm))
        if ((tm is None) or
            (not al_equal(str(xa_air_term_op(tm)), "br")) or
            (not al_num_eq(xa_list_len(tas), 3)) or
            (not al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref"))) or
            (not al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref"))) or
            (b in cold_m)):
            return xa_air_r17hl_scan_loop(tail(bids), hbid, blks, bi, preds_m, lset, hm, cold_m)
        else:
            t1 = bi.get(str(xa_air_v_op_arg1(nth(1, tas))))
            t2 = bi.get(str(xa_air_v_op_arg1(nth(2, tas))))
            m1 = (
                cold_m
                if ((t1 is None) or (t2 is None) or al_num_eq(t1, t2))
                else xa_air_r17hl_try_arm(b, t1, t2, hbid, blks, bi, preds_m, lset, hm, cold_m)
            )
            m2 = (
                m1
                if ((t1 is None) or (t2 is None) or al_num_eq(t1, t2) or (not al_eq(m1, cold_m)))
                else xa_air_r17hl_try_arm(b, t2, t1, hbid, blks, bi, preds_m, lset, hm, m1)
            )
            return xa_air_r17hl_scan_loop(tail(bids), hbid, blks, bi, preds_m, lset, hm, m2)

# local
def xa_air_r17hl_loops(hs, hm, blks: list[Any], bi, preds_m, rn, cold_m):
    if (hs is None):
        return cold_m
    else:
        h = head(hs)
        backs = hm.get(h)
        lset = xa_air_opt_licm_body_wl(backs, map_put({}, h, True), preds_m, rn)
        cm1 = (
            cold_m
            if (al_len(lset) > 80)
            else xa_air_r17hl_scan_loop(map_keys(lset), h, blks, bi, preds_m, lset, hm, cold_m)
        )
        return xa_air_r17hl_loops(tail(hs), hm, blks, bi, preds_m, rn, cm1)

# local
def xa_air_r17hl_apply(blks: list[Any], b: int, nb: int, cold_m, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        blk = al_vec_ref(blks, b)
        nblk = (
            blk
            if (not (b in cold_m))
            else xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                xa_air_blk_insts(blk),
                xa_air_blk_term(blk),
                cons("cold", xa_air_blk_attrs(blk))
            )
        )
        return xa_air_r17hl_apply(blks, al_wrap((b + 1)), nb, cold_m, cons(nblk, acc))

def xa_air_opt_r17_hot_layout_fn(fn):
    if (not al_truthy(xa_air_opt_loop_enabled_p(fn))):
        return fn
    else:
        blks = xa_air_fn_blocks(fn)
        nb = al_len(blks)
        if (nb < 4):
            return fn
        else:
            bi = xa_air_fn_blkidx(fn)
            pri = xa_air_opt_blks_pri(blks, bi)
            preds_m = nth(0, pri)
            rpo = nth(1, pri)
            idom = nth(2, pri)
            if (not al_num_eq(xa_list_len(rpo), nb)):
                return fn
            else:
                hm = xa_air_opt_licm_backedges(rpo, blks, bi, idom, {})
                rn = xa_air_opt_build_rpo_num(rpo, 0, {})
                cold_m = xa_air_r17hl_loops(map_keys(hm), hm, blks, bi, preds_m, rn, {})
                if al_num_eq(al_len(cold_m), 0):
                    return fn
                else:
                    return xa_air_opt_rebuild_fn(fn, xa_air_r17hl_apply(blks, 0, nb, cold_m, None))

# Build map of SSA names proven `>= 0` (either `(range lo hi)` param fact with `lo >= 0`, `l.ult v C` guard
# true-edge, or `(l.shl nonneg k)` with `0 <= k <= 3` where `nonneg` has bounded range/ult).
# local
def xa_air_r17sf_param_nn(ps, m):
    if (ps is None):
        return m
    else:
        p = head(ps)
        nm = xa_air_v_param_name(p)
        fs = (nth(2, p) if (xa_list_len(p) >= 3) else None)
        ok = xa_air_r17sf_facts_nn_p(fs)
        return xa_air_r17sf_param_nn(tail(ps), (map_put(m, nm, True) if al_truthy(ok) else m))

# True when `(range lo hi)` proves `0 <= x <= 2^26` (`67108864`), guaranteeing `((x << 3) + 1024) * 4 < 2^31`
# with ZERO possibility of 64-bit scaled-index address wraparound!
# local
def xa_air_r17sf_facts_nn_p(fs):
    if (fs is None):
        return None
    elif (pairp(head(fs)) and
        al_equal(str(head(head(fs))), "range") and
        al_num_eq(xa_list_len(head(fs)), 3) and
        al_truthy(xa_air_s3_fixnum_p(nth(1, head(fs)))) and
        al_truthy(xa_air_s3_fixnum_p(nth(2, head(fs)))) and
        (nth(1, head(fs)) >= 0) and
        (nth(2, head(fs)) <= 67108864)):
        return True
    else:
        return xa_air_r17sf_facts_nn_p(tail(fs))

# True when `tgt` is strictly edge-dominated by `b -> tgt` (single predecessor `b`, `tgt != b`, `tgt != other`).
# local
def xa_air_r17sf_sole_edge_p(b: int, tgt, other, preds_m) -> bool:
    return (
        (
            (
                (
                    lambda ps:
                        (pairp(ps) and (al_bool((tail(ps) is None)) and al_bool(al_num_eq(head(ps), b))))
                )(preds_m.get(tgt))
                if ((other is None) or (not al_num_eq(tgt, other)))
                else None
            )
            if (not al_num_eq(tgt, b))
            else None
        )
        if (not (tgt is None))
        else None
    )

# Collect vars proven in `[0, C)` (`0 <= C <= 2^26`) -- CONVENTION: every `(cons blk C)` in `nn-m` stores an
# EXCLUSIVE upper bound `C` (`0 <= v < C`, inclusive `[0, C-1]`). `dom-ub` returns inclusive `C-1`; `edge-ult-lim` converts back to `du+1`.
def xa_air_r17sf_edge_ult_lim(p: int, tb: int, xnm: str, blks: list[Any], bi, def_m, m, idom, nb: int) -> int:
    pblk = al_vec_ref(blks, p)
    tm = xa_air_blk_term(pblk)
    tas = (None if (tm is None) else xa_air_term_args(tm))
    direct = (
        (
            lambda ci:
                (
                    lambda cas:
                        (
                            xa_air_v_op_arg1(nth(1, cas))
                            if (al_num_eq(xa_list_len(cas), 2) and
                                al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) and
                                al_equal(xa_air_v_op_arg1(nth(0, cas)), xnm) and
                                al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i")) and
                                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, cas)))) and
                                (xa_air_v_op_arg1(nth(1, cas)) >= 0) and
                                (xa_air_v_op_arg1(nth(1, cas)) <= 67108864))
                            else -1
                        )
                )((
                        xa_air_inst_args(ci)
                        if ((not (ci is None)) and al_equal(str(xa_air_inst_op(ci)), "l.ult"))
                        else None
                    ))
        )(def_m.get(xa_air_v_op_arg1(nth(0, tas))))
        if ((not (tm is None)) and
            al_equal(str(xa_air_term_op(tm)), "br") and
            al_num_eq(xa_list_len(tas), 3) and
            al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) and
            al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")) and
            al_equal(bi.get(str(xa_air_v_op_arg1(nth(1, tas)))), tb) and
            (not al_equal(bi.get(str(xa_air_v_op_arg1(nth(2, tas)))), tb)))
        else -1
    )
    if (direct >= 0):
        return direct
    elif (xnm in m):
        du = xa_air_r17sf_dom_ub(m.get(xnm), p, idom, nb, -1)
        if ((du >= 0) and (du < 67108864)):
            return al_wrap((du + 1))
        else:
            return -1
    else:
        return -1

# local
def xa_air_r17sf_all_preds_lim(ps, tb: int, xnm: str, blks: list[Any], bi, def_m, m, idom, nb: int, hi: int) -> int:
    if (ps is None):
        return hi
    else:
        pl = xa_air_r17sf_edge_ult_lim(head(ps), tb, xnm, blks, bi, def_m, m, idom, nb)
        if (pl < 0):
            return -1
        else:
            return xa_air_r17sf_all_preds_lim(tail(ps), tb, xnm, blks, bi, def_m, m, idom, nb, (pl if (pl > hi) else hi))

# local
def xa_air_r17sf_scan_and_iv(iv: list[Any], i: int, n: int, b: int, m):
    if (i >= n):
        return m
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        ds = xa_air_inst_dsts(ins)
        m1 = (
            (
                lambda dn:
                    map_put(m, dn, cons(cons(b, al_wrap((xa_air_v_op_arg1(nth(1, as_)) + 1))), m.get(dn)))
            )(xa_air_v_dst_name(head(ds)))
            if (al_equal(op, "l.and") and
                al_num_eq(xa_list_len(as_), 2) and
                pairp(ds) and
                (tail(ds) is None) and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))) and
                (xa_air_v_op_arg1(nth(1, as_)) >= 0) and
                (xa_air_v_op_arg1(nth(1, as_)) < 67108864))
            else m
        )
        return xa_air_r17sf_scan_and_iv(iv, al_wrap((i + 1)), n, b, m1)

# local
def xa_air_r17sf_scan_nn(blks: list[Any], b: int, nb: int, bi, preds_m, def_m, m):
    if (b >= nb):
        return m
    else:
        blk = al_vec_ref(blks, b)
        iv = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        tas = (None if (tm is None) else xa_air_term_args(tm))
        m0 = xa_air_r17sf_param_nn(xa_air_blk_params(blk), m)
        m1 = xa_air_r17sf_scan_and_iv(iv, 0, al_len(iv), b, m0)
        if ((tm is None) or
            (not al_equal(str(xa_air_term_op(tm)), "br")) or
            (not al_num_eq(xa_list_len(tas), 3)) or
            (not al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var"))) or
            (not al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref"))) or
            (not al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")))):
            return xa_air_r17sf_scan_nn(blks, al_wrap((b + 1)), nb, bi, preds_m, def_m, m1)
        else:
            cins = def_m.get(xa_air_v_op_arg1(nth(0, tas)))
            cop = ("" if (cins is None) else str(xa_air_inst_op(cins)))
            cas = (None if (cins is None) else xa_air_inst_args(cins))
            tb = bi.get(str(xa_air_v_op_arg1(nth(1, tas))))
            fb = bi.get(str(xa_air_v_op_arg1(nth(2, tas))))
            m2 = (
                map_put(m1, xa_air_v_op_arg1(nth(0, cas)), cons(cons(tb, xa_air_v_op_arg1(nth(1, cas))), m1.get(xa_air_v_op_arg1(nth(0, cas)))))
                if (al_equal(cop, "l.ult") and
                    al_num_eq(xa_list_len(cas), 2) and
                    al_truthy(xa_air_r17sf_sole_edge_p(b, tb, fb, preds_m)) and
                    al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) and
                    al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i")) and
                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, cas)))) and
                    (xa_air_v_op_arg1(nth(1, cas)) >= 0) and
                    (xa_air_v_op_arg1(nth(1, cas)) <= 67108864))
                else m1
            )
            return xa_air_r17sf_scan_nn(blks, al_wrap((b + 1)), nb, bi, preds_m, def_m, m2)

# Second pass over multi-predecessor join blocks `b`: if EVERY predecessor of `b` proves `x in [0, C_p)` for some
# `l.ult x C` targeting `b`, add `(cons b max(C_p))` to `nn-m`!
# local
def xa_air_r17sf_scan_nn_joins(blks: list[Any], b: int, nb: int, bi, preds_m, def_m, idom, m):
    if (b >= nb):
        return xa_air_r19_nn_bparams(blks, nb, bi, preds_m, def_m, idom, m, 3)
    else:
        blk = al_vec_ref(blks, b)
        tm = xa_air_blk_term(blk)
        tas = (None if (tm is None) else xa_air_term_args(tm))
        m1 = (
            (
                lambda cins:
                    (
                        lambda cas:
                            (
                                lambda tb:
                                    (
                                        lambda ps:
                                            (
                                                (
                                                    lambda xnm:
                                                        (
                                                            lambda hl:
                                                                (map_put(m, xnm, cons(cons(tb, hl), m.get(xnm))) if (hl > 0) else m)
                                                        )(xa_air_r17sf_all_preds_lim(ps, tb, xnm, blks, bi, def_m, m, idom, nb, 0))
                                                )(xa_air_v_op_arg1(nth(0, cas)))
                                                if (al_num_eq(xa_list_len(cas), 2) and
                                                    al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) and
                                                    pairp(ps) and
                                                    pairp(tail(ps)))
                                                else m
                                            )
                                    )((preds_m.get(tb) if ((not (tb is None)) and (tb > 0)) else None))
                            )(bi.get(str(xa_air_v_op_arg1(nth(1, tas)))))
                    )((
                            xa_air_inst_args(cins)
                            if ((not (cins is None)) and al_equal(str(xa_air_inst_op(cins)), "l.ult"))
                            else None
                        ))
            )(def_m.get(xa_air_v_op_arg1(nth(0, tas))))
            if ((not (tm is None)) and
                al_equal(str(xa_air_term_op(tm)), "br") and
                al_num_eq(xa_list_len(tas), 3) and
                al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) and
                al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")))
            else m
        )
        return xa_air_r17sf_scan_nn_joins(blks, al_wrap((b + 1)), nb, bi, preds_m, def_m, idom, m1)

# Return tight proven upper bound `hi <= 67108864` (with `0 <= v <= hi`) at block `cur`, or `-1` if unproven!
def xa_air_r17sf_dom_ub(bs, cur: int, idom, nb: int, best: int) -> int:
    if (bs is None):
        return best
    elif al_eq(bs, True):
        return 67108864
    else:
        pr = head(bs)
        tb = head(pr)
        lim = al_wrap((tail(pr) - 1))
        nbest = (
            lim
            if ((lim >= 0) and al_truthy(xa_air_r1_dom_p(tb, cur, idom, nb)) and ((best < 0) or (lim < best)))
            else best
        )
        return xa_air_r17sf_dom_ub(tail(bs), cur, idom, nb, nbest)

# Return proven upper bound `ub >= 0` (`0 <= v <= ub < 2^30`) at block `cur`, or `-1` if unproven.
# Tail-recursive upper bound for `i64` `v` at `cur` via `(u << sh) + add-c`: requires `i64` width on every link and
# enforces `<= 2^30` (`1073741824`) so `4 * idx + d` can never wrap 32-bit or 64-bit address arithmetic.
# Strict tail-recursive worklist computing proven inclusive upper bound `0 <= v <= ub` at block `cur`,
# walking through `l.shl`, `l.sar`/`l.shr`/`l.lshr`, `l.add` by non-negative imm, `l.select`, and non-negative imms.
# Each work item is `(list op sh-l sh-r add-c depth)` evaluating `(((ub(op) >> sh-r) << sh-l) + add-c)`.
# local
def xa_air_r17sf_ub_wl(wl, cur: int, vt, nn_m, def_m, idom, nb: int, acc: int) -> int:
    if (wl is None):
        return acc
    else:
        it = head(wl)
        op = nth(0, it)
        shl = nth(1, it)
        shr = nth(2, it)
        addc = nth(3, it)
        dp = nth(4, it)
        tg = xa_air_v_op_tag(op)
        if ((dp <= 0) or (shl > 8) or (shr > 16) or (addc > 1048576)):
            return -1
        elif (al_eq(tg, sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(op))) and
            (xa_air_v_op_arg1(op) >= 0) and
            (xa_air_v_op_arg1(op) <= 67108864)):
            u0 = (xa_air_v_op_arg1(op) >> (shr & 63))
            res = al_wrap((al_wrap((u0 << (shl & 63))) + addc))
            if (res > 1073741824):
                return -1
            else:
                return xa_air_r17sf_ub_wl(tail(wl), cur, vt, nn_m, def_m, idom, nb, (res if (res > acc) else acc))
        elif (not al_eq(tg, sym("var"))):
            return -1
        else:
            v = xa_air_v_op_arg1(op)
            if (not al_equal(str(xa_air_v_op_type(op, vt)), "i64")):
                return -1
            elif (v in nn_m):
                ub = xa_air_r17sf_dom_ub(nn_m.get(v), cur, idom, nb, -1)
                if ((ub < 0) or (ub > 67108864)):
                    return -1
                else:
                    res = al_wrap((al_wrap(((ub >> (shr & 63)) << (shl & 63))) + addc))
                    if (res > 1073741824):
                        return -1
                    else:
                        return xa_air_r17sf_ub_wl(tail(wl), cur, vt, nn_m, def_m, idom, nb, (res if (res > acc) else acc))
            else:
                ins = def_m.get(v)
                iop = ("" if (ins is None) else str(xa_air_inst_op(ins)))
                as_ = (None if (ins is None) else xa_air_inst_args(ins))
                if (al_equal(iop, "l.shl") and
                    al_num_eq(shr, 0) and
                    al_num_eq(xa_list_len(as_), 2) and
                    al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                    al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))) and
                    (xa_air_v_op_arg1(nth(1, as_)) >= 0) and
                    (xa_air_v_op_arg1(nth(1, as_)) <= 3)):
                    return xa_air_r17sf_ub_wl(cons(
                        [nth(0, as_), al_wrap((shl + xa_air_v_op_arg1(nth(1, as_)))), 0, addc, al_wrap((dp - 1))],
                        tail(wl)
                    ), cur, vt, nn_m, def_m, idom, nb, acc)
                elif ((al_equal(iop, "l.sar") or al_equal(iop, "l.shr") or al_equal(iop, "l.lshr")) and
                    al_num_eq(xa_list_len(as_), 2) and
                    al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                    al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))) and
                    (xa_air_v_op_arg1(nth(1, as_)) >= 0) and
                    (xa_air_v_op_arg1(nth(1, as_)) <= 16)):
                    return xa_air_r17sf_ub_wl(cons(
                        [nth(0, as_), shl, al_wrap((shr + xa_air_v_op_arg1(nth(1, as_)))), addc, al_wrap((dp - 1))],
                        tail(wl)
                    ), cur, vt, nn_m, def_m, idom, nb, acc)
                elif (al_equal(iop, "l.select") and al_num_eq(xa_list_len(as_), 3)):
                    return xa_air_r17sf_ub_wl(cons(
                        [nth(1, as_), shl, shr, addc, al_wrap((dp - 1))],
                        cons([nth(2, as_), shl, shr, addc, al_wrap((dp - 1))], tail(wl))
                    ), cur, vt, nn_m, def_m, idom, nb, acc)
                elif (al_equal(iop, "l.add") and
                    al_num_eq(shr, 0) and
                    al_num_eq(xa_list_len(as_), 2) and
                    al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                    al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))) and
                    (xa_air_v_op_arg1(nth(1, as_)) >= 0) and
                    (xa_air_v_op_arg1(nth(1, as_)) <= 1024)):
                    return xa_air_r17sf_ub_wl(cons(
                        [
                            nth(0, as_),
                            shl,
                            0,
                            al_wrap((addc + al_wrap((xa_air_v_op_arg1(nth(1, as_)) << (shl & 63))))),
                            al_wrap((dp - 1))
                        ],
                        tail(wl)
                    ), cur, vt, nn_m, def_m, idom, nb, acc)
                else:
                    return -1

# local
def xa_air_r17sf_ub_at(v: str, cur: int, vt, nn_m, def_m, idom, nb: int, depth: int, sh: int, add_c: int) -> int:
    return xa_air_r17sf_ub_wl([[[sym("var"), v], sh, 0, add_c, depth]], cur, vt, nn_m, def_m, idom, nb, -1)

# local
def xa_air_r17sf_nn_at_p(v: str, cur: int, vt, nn_m, def_m, idom, nb: int, depth: int) -> bool:
    return al_bool((xa_air_r17sf_ub_at(v, cur, vt, nn_m, def_m, idom, nb, depth, 0, 0) >= 0))

# Kill `ents` (`(list base idx d val)`) on a constant-offset `(l.store T base o _)` ONLY if it may overlap!
# Contract (matches `xa_air_lower_tvec.aln:383`, `xa_air_verify.aln:943`, `xa_air_opt_r3.aln:1406`): in Alien AIR-L,
# `l.store`/`l.storex` are non-volatile, non-trapping raw stores onto already-verified RW GC-heap objects (frozen/readonly
# checks run via header bit tests or `call.rt` BEFORE lowering to `l.store`/`l.storex`, and `imm-data` is statically rejected).
# local
def xa_air_r17sf_kill_st(ents, bstr: str, o: int, sz: int, cur: int, vt, nn_m, def_m, idom, blks: list[Any], nb: int, acc):
    if (ents is None):
        return reverse(acc)
    else:
        e = head(ents)
        eb = nth(0, e)
        ei = nth(1, e)
        ed = nth(2, e)
        disj = (
            (
                (
                    (
                        (al_bool((al_wrap((ed - o)) >= sz)) if (o <= ed) else al_bool((al_wrap((o - ed)) >= 4)))
                        if (ed >= 0)
                        else None
                    )
                    if (o >= 0)
                    else None
                )
                if (ei is None)
                else al_or(
                    (
                        (
                            (
                                xa_air_r17sf_nn_at_p(ei, cur, vt, nn_m, def_m, idom, nb, 4)
                                if (al_wrap((ed - o)) >= sz)
                                else None
                            )
                            if (o <= ed)
                            else None
                        )
                        if (o >= 0)
                        else None
                    ),
                    lambda: (xa_air_r17sp_stride_disj_p(ei, ed, o, def_m, blks, nb) if al_num_eq(sz, 4) else None)
                )
            )
            if al_equal(eb, bstr)
            else None
        )
        return xa_air_r17sf_kill_st(tail(ents), bstr, o, sz, cur, vt, nn_m, def_m, idom, blks, nb, (cons(e, acc) if al_truthy(disj) else acc))

# local
def xa_air_r17sf_find(ents, base: str, idx, d: int):
    if (ents is None):
        return None
    elif (al_equal(nth(0, head(ents)), base) and
        al_equal(nth(1, head(ents)), idx) and
        al_num_eq(nth(2, head(ents)), d)):
        return head(ents)
    else:
        return xa_air_r17sf_find(tail(ents), base, idx, d)

# Keep `(base, idx, d)` entries disjoint from `(l.storex i32 base2 idx2 4 d2 _)`:
# identical `base` & `idx` with `|d2 - d| >= 4` (overflow-safe ordered subtraction on non-negative fixnums!) cannot overlap.
# local
def xa_air_r17sf_kill_stx(ents, bstr: str, istr: str, d2: int, cur: int, vt, nn_m, def_m, idom, blks: list[Any], nb: int, acc):
    if (ents is None):
        return reverse(acc)
    else:
        e = head(ents)
        eb = nth(0, e)
        ei = nth(1, e)
        ed = nth(2, e)
        disj = (
            (
                al_or(
                    (
                        (
                            (
                                xa_air_r17sf_nn_at_p(istr, cur, vt, nn_m, def_m, idom, nb, 4)
                                if (al_wrap((d2 - ed)) >= 4)
                                else None
                            )
                            if (ed <= d2)
                            else None
                        )
                        if (ed >= 0)
                        else None
                    ),
                    lambda: xa_air_r17sp_stride_disj_p(istr, d2, ed, def_m, blks, nb)
                )
                if (ei is None)
                else (
                    (
                        (
                            (al_bool((al_wrap((ed - d2)) >= 4)) if (d2 <= ed) else al_bool((al_wrap((d2 - ed)) >= 4)))
                            if (ed >= 0)
                            else None
                        )
                        if (d2 >= 0)
                        else None
                    )
                    if al_equal(ei, istr)
                    else None
                )
            )
            if al_equal(eb, bstr)
            else None
        )
        return xa_air_r17sf_kill_stx(tail(ents), bstr, istr, d2, cur, vt, nn_m, def_m, idom, blks, nb, (cons(e, acc) if al_truthy(disj) else acc))

# local
def xa_air_r17sf_fwd_iv(iv: list[Any], i: int, n: int, cur: int, vt, nn_m, def_m, idom, blks: list[Any], nb: int, ents, sub_m, acc, chg):
    if (i >= n):
        return [(xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else iv), sub_m, chg, ents]
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        if (al_equal(op, "l.loadx") and
            al_num_eq(xa_list_len(as_), 5) and
            (xa_air_inst_attrs(ins) is None) and
            (xa_air_inst_facts(ins) is None) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
            al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "i32") and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            (al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")) or
                (al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) and
                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(2, as_)))) and
                    (xa_air_v_op_arg1(nth(2, as_)) >= 0) and
                    (xa_air_v_op_arg1(nth(2, as_)) <= 16777216))) and
            al_eq(xa_air_v_op_tag(nth(3, as_)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(3, as_)), 4) and
            al_eq(xa_air_v_op_tag(nth(4, as_)), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(4, as_)))) and
            (xa_air_v_op_arg1(nth(4, as_)) >= 0) and
            pairp(xa_air_inst_dsts(ins)) and
            (tail(xa_air_inst_dsts(ins)) is None)):
            base = xa_air_v_op_arg1(nth(1, as_))
            is_c = al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i"))
            idx = (None if al_truthy(is_c) else xa_air_v_op_arg1(nth(2, as_)))
            d = (
                al_wrap((xa_air_v_op_arg1(nth(4, as_)) + al_wrap((4 * xa_air_v_op_arg1(nth(2, as_))))))
                if al_truthy(is_c)
                else xa_air_v_op_arg1(nth(4, as_))
            )
            dnm = xa_air_v_dst_name(head(xa_air_inst_dsts(ins)))
            hit = xa_air_r17sf_find(ents, base, idx, d)
            if (not (hit is None)):
                return xa_air_r17sf_fwd_iv(iv, al_wrap((i + 1)), n, cur, vt, nn_m, def_m, idom, blks, nb, ents, map_put(sub_m, dnm, nth(3, hit)), acc, True)
            else:
                nins = (
                    xa_air_mk_inst(
                        xa_air_inst_dsts(ins),
                        "l.load",
                        [[sym("imm-type"), "i32"], nth(1, as_), [sym("imm-i"), d]],
                        None,
                        xa_air_inst_src(ins),
                        None
                    )
                    if al_truthy(is_c)
                    else ins
                )
                return xa_air_r17sf_fwd_iv(iv, al_wrap((i + 1)), n, cur, vt, nn_m, def_m, idom, blks, nb, cons([base, idx, d, [sym("var"), dnm]], ents), sub_m, cons(nins, acc), (chg if al_truthy(chg) else is_c))
        elif (al_equal(op, "l.storex") and
            al_num_eq(xa_list_len(as_), 6) and
            (xa_air_inst_attrs(ins) is None) and
            (xa_air_inst_facts(ins) is None) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
            al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "i32") and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(3, as_)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(3, as_)), 4) and
            al_eq(xa_air_v_op_tag(nth(4, as_)), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(4, as_)))) and
            (xa_air_v_op_arg1(nth(4, as_)) >= 0) and
            al_eq(xa_air_v_op_tag(nth(5, as_)), sym("var")) and
            al_equal(str(xa_air_v_op_type(nth(5, as_), vt)), "i32")):
            base = xa_air_v_op_arg1(nth(1, as_))
            idx = xa_air_v_op_arg1(nth(2, as_))
            d = xa_air_v_op_arg1(nth(4, as_))
            vop = nth(5, as_)
            hit = xa_air_r17sf_find(ents, base, idx, d)
            if ((not (hit is None)) and al_equal(nth(3, hit), vop)):
                return xa_air_r17sf_fwd_iv(iv, al_wrap((i + 1)), n, cur, vt, nn_m, def_m, idom, blks, nb, ents, sub_m, acc, True)
            else:
                return xa_air_r17sf_fwd_iv(iv, al_wrap((i + 1)), n, cur, vt, nn_m, def_m, idom, blks, nb, cons(
                    [base, idx, d, vop],
                    xa_air_r17sf_kill_stx(ents, base, idx, d, cur, vt, nn_m, def_m, idom, blks, nb, None)
                ), sub_m, cons(ins, acc), chg)
        elif (al_equal(op, "l.store") and
            al_num_eq(xa_list_len(as_), 4) and
            (xa_air_inst_attrs(ins) is None) and
            (xa_air_inst_facts(ins) is None) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(2, as_))))):
            sz = xa_air_r2m_ty_sz(xa_air_v_op_arg1(nth(0, as_)))
            bstr = xa_air_v_op_arg1(nth(1, as_))
            off = xa_air_v_op_arg1(nth(2, as_))
            e1 = (
                xa_air_r17sf_kill_st(ents, bstr, off, sz, cur, vt, nn_m, def_m, idom, blks, nb, None)
                if (sz > 0)
                else None
            )
            e2 = (
                cons([bstr, None, off, nth(3, as_)], e1)
                if (al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "i32") and
                    (off >= 0) and
                    al_eq(xa_air_v_op_tag(nth(3, as_)), sym("var")) and
                    al_equal(str(xa_air_v_op_type(nth(3, as_), vt)), "i32"))
                else e1
            )
            return xa_air_r17sf_fwd_iv(iv, al_wrap((i + 1)), n, cur, vt, nn_m, def_m, idom, blks, nb, e2, sub_m, cons(ins, acc), chg)
        elif (al_equal(op, "l.load") or
            al_equal(op, "l.val.bits") or
            al_equal(op, "l.fix.word") or
            al_equal(op, "l.bitcast") or
            al_equal(op, "l.add") or
            al_equal(op, "l.sub") or
            al_equal(op, "l.mul") or
            al_equal(op, "l.sar") or
            al_equal(op, "l.shl") or
            al_equal(op, "l.sext") or
            al_equal(op, "l.zext") or
            al_equal(op, "l.trunc") or
            al_equal(op, "l.and") or
            al_equal(op, "l.or") or
            al_equal(op, "l.xor") or
            al_equal(op, "l.eq") or
            al_equal(op, "l.ne") or
            al_equal(op, "l.lt") or
            al_equal(op, "l.le") or
            al_equal(op, "l.gt") or
            al_equal(op, "l.ge") or
            al_equal(op, "l.ult") or
            al_equal(op, "l.ule") or
            al_equal(op, "l.select") or
            al_equal(op, "h.const")):
            return xa_air_r17sf_fwd_iv(iv, al_wrap((i + 1)), n, cur, vt, nn_m, def_m, idom, blks, nb, ents, sub_m, cons(ins, acc), chg)
        else:
            return xa_air_r17sf_fwd_iv(iv, al_wrap((i + 1)), n, cur, vt, nn_m, def_m, idom, blks, nb, None, sub_m, cons(ins, acc), chg)

# Intersect `ents` lists across all predecessors of `b`: keep `(base, idx, d, val)` iff every pred is in `out-m`
# and carries that exact `(base, idx, d, val)` tuple!
# local
def xa_air_r17sf_in_ents(e, ents) -> bool:
    if (ents is None):
        return None
    elif al_equal(head(ents), e):
        return True
    else:
        return xa_air_r17sf_in_ents(e, tail(ents))

# local
def xa_air_r17sf_inter2(e1, e2, acc):
    if (e1 is None):
        return reverse(acc)
    else:
        return xa_air_r17sf_inter2(tail(e1), e2, (cons(head(e1), acc) if al_truthy(xa_air_r17sf_in_ents(head(e1), e2)) else acc))

# local
def xa_air_r17sf_merge_preds(ps, blks: list[Any], bnm: str, bps, out_m, cur):
    if (ps is None):
        return cur
    elif (not (head(ps) in out_m)):
        return None
    else:
        pe = xa_air_r17sf_pred_ents(head(ps), blks, bnm, bps, out_m)
        if (pe is None):
            return None
        else:
            return xa_air_r17sf_merge_preds(tail(ps), blks, bnm, bps, out_m, xa_air_r17sf_inter2(cur, pe, None))

# Extend R17-2 `l.storex`/`l.loadx` forwarding across RPO dominator/join paths (exact phi-translated pred intersection).
# local
def xa_air_r17sf_blks_rpo(rpo, blks: list[Any], preds_m, vt, nn_m, def_m, idom, nb: int, out_m, sub_m, edits, chg):
    if (rpo is None):
        return [xa_air_r2_apply_edits(blks, 0, nb, edits, None), sub_m, chg]
    else:
        b = head(rpo)
        blk = al_vec_ref(blks, b)
        iv = xa_air_blk_insts(blk)
        bnm = str(xa_air_blk_name(blk))
        bps = xa_air_blk_params(blk)
        ps = preds_m.get(b)
        in_ents = (
            (
                lambda e0:
                    (e0 if (tail(ps) is None) else xa_air_r17sf_merge_preds(tail(ps), blks, bnm, bps, out_m, e0))
            )(xa_air_r17sf_pred_ents(head(ps), blks, bnm, bps, out_m))
            if ((b > 0) and
                (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))) and
                pairp(ps) and
                (head(ps) in out_m))
            else None
        )
        r = xa_air_r17sf_fwd_iv(iv, 0, al_len(iv), b, vt, nn_m, def_m, idom, blks, nb, in_ents, {}, None, None)
        bchg = nth(2, r)
        edits1 = (
            map_put(edits, b, xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                nth(0, r),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            ))
            if al_truthy(bchg)
            else edits
        )
        sm1 = (
            sub_m
            if al_num_eq(al_len(nth(1, r)), 0)
            else xa_air_r2m_merge_map(map_keys(nth(1, r)), nth(1, r), sub_m)
        )
        return xa_air_r17sf_blks_rpo(tail(rpo), blks, preds_m, vt, nn_m, def_m, idom, nb, map_put(out_m, b, nth(3, r)), sm1, edits1, (chg if al_truthy(chg) else bchg))

def xa_air_opt_r17_storex_fwd_fn(fn):
    if (not al_truthy(xa_air_opt_loop_enabled_p(fn))):
        return fn
    else:
        blks = xa_air_fn_blocks(fn)
        nb = al_len(blks)
        vt = xa_air_fn_valtbl(fn)
        bi = xa_air_fn_blkidx(fn)
        pri = xa_air_opt_blks_pri(blks, bi)
        preds_m = nth(0, pri)
        rpo = nth(1, pri)
        idom = nth(2, pri)
        if (not al_num_eq(xa_list_len(rpo), nb)):
            return fn
        else:
            def_m = nth(0, xa_air_r1_scan_blks(blks, 0, nb, {}, {}, {}, {}))
            nn0 = xa_air_r17sf_scan_nn(blks, 0, nb, bi, preds_m, def_m, xa_air_r17sf_param_nn(xa_air_fn_params(fn), {}))
            nn_m = xa_air_r17sf_scan_nn_joins(blks, 0, nb, bi, preds_m, def_m, idom, nn0)
            r = xa_air_r17sf_blks_rpo(rpo, blks, preds_m, vt, nn_m, def_m, idom, nb, {}, {}, {}, None)
            if (not al_truthy(nth(2, r))):
                return fn
            else:
                sm0 = nth(1, r)
                n0 = al_len(sm0)
                sm = (sm0 if al_num_eq(n0, 0) else xa_air_r2m_flatten(map_keys(sm0), sm0, al_wrap((n0 + 2)), {}))
                if ((sm is None) or ((al_len(sm) > 0) and (not al_truthy(xa_air_r2u_facts_clean_p(fn, blks, sm))))):
                    return fn
                else:
                    b2 = (
                        nth(0, r)
                        if al_num_eq(al_len(sm), 0)
                        else xa_air_opt_apply_subst_blks(nth(0, r), 0, nb, sm, None)
                    )
                    return xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn, b2))

# True when `fn` param `nm` is an `i32-vec` with `(len-is L)` proving `[off, off + 4)` strictly inside `[11, 11+4*L)`.
# local
def xa_air_r17sp_param_len(ps, nm: str) -> int:
    if (ps is None):
        return -1
    else:
        p = head(ps)
        if (not al_equal(xa_air_v_param_name(p), nm)):
            return xa_air_r17sp_param_len(tail(ps), nm)
        elif (xa_list_len(p) < 3):
            return -1
        else:
            return xa_air_r17sp_facts_i32len(nth(2, p), None, -1)

# local
def xa_air_r17sp_facts_i32len(fs, kind_ok, ln: int) -> int:
    if (fs is None):
        if al_truthy(kind_ok):
            return ln
        else:
            return -1
    else:
        f = head(fs)
        if (pairp(f) and
            al_equal(str(head(f)), "kind") and
            al_num_eq(xa_list_len(f), 2) and
            al_equal(str(nth(1, f)), "i32-vec")):
            return xa_air_r17sp_facts_i32len(tail(fs), True, ln)
        elif (pairp(f) and
            al_equal(str(head(f)), "len-is") and
            al_num_eq(xa_list_len(f), 2) and
            al_truthy(xa_air_s3_fixnum_p(nth(1, f))) and
            (nth(1, f) > 0)):
            return xa_air_r17sp_facts_i32len(tail(fs), kind_ok, nth(1, f))
        else:
            return xa_air_r17sp_facts_i32len(tail(fs), kind_ok, ln)

# Return proven `i32-vec` length of `base` if `base` is an `i32-vec` fn-param, block-param (at a block dominating
# `hbid`), or inst with `(len-is L)` / `call.rt rt_b_i32_vec_make` strictly dominating `hbid` (`db != hbid`)!
# local
def xa_air_r17sp_var_len(fn, blks: list[Any], base: str, hbid: int, vt, def_m, idom, nb: int) -> int:
    pl = xa_air_r17sp_param_len(xa_air_fn_params(fn), base)
    if (pl > 0):
        return pl
    else:
        ve = vt.get(base)
        db = (-1 if (ve is None) else nth(3, ve))
        if ((not numberp(db)) or (db < 0) or (not al_truthy(xa_air_r1_dom_p(db, hbid, idom, nb)))):
            return -1
        else:
            bpl = xa_air_r17sp_param_len(xa_air_blk_params(al_vec_ref(blks, db)), base)
            if (bpl > 0):
                return bpl
            elif al_num_eq(db, hbid):
                return -1
            else:
                ins = def_m.get(base)
                if (ins is None):
                    return -1
                else:
                    fl = xa_air_r17sp_facts_i32len(xa_air_inst_facts(ins), None, -1)
                    if (fl > 0):
                        return fl
                    else:
                        op = str(xa_air_inst_op(ins))
                        as_ = xa_air_inst_args(ins)
                        if (al_equal(op, "call.rt") and
                            (xa_list_len(as_) >= 2) and
                            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-sym")) and
                            al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "rt_b_i32_vec_make") and
                            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))):
                            ci = def_m.get(xa_air_v_op_arg1(nth(1, as_)))
                            cop = ("" if (ci is None) else str(xa_air_inst_op(ci)))
                            cas = (None if (ci is None) else xa_air_inst_args(ci))
                            if (al_equal(cop, "h.const") and
                                al_num_eq(xa_list_len(cas), 1) and
                                al_eq(xa_air_v_op_tag(head(cas)), sym("imm-i")) and
                                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(head(cas)))) and
                                (xa_air_v_op_arg1(head(cas)) > 0) and
                                al_num_eq((xa_air_v_op_arg1(head(cas)) & 7), 0)):
                                return (xa_air_v_op_arg1(head(cas)) >> 3)
                            else:
                                return -1
                        else:
                            return -1

# Overflow-safe byte-end (`11 + 4 * ln`) for `0 < ln <= 2^28` (`268435456`, so `end-b <= 2^30 + 11 << FIXNUM_MAX`).
# local
def xa_air_r17sp_end_b(ln: int) -> int:
    if ((ln > 0) and (ln <= 268435456)):
        return al_wrap((11 + al_wrap((4 * ln))))
    else:
        return -1

# Overflow-safe ordered-subtraction range check: `[o, o + sz) subset [11, end-b)`.
# local
def xa_air_r17sp_range_ok_p(o: int, sz: int, end_b: int) -> bool:
    return (
        al_bool((end_b >= 15)) and
        (
            al_bool((sz >= 1)) and
            (al_bool((o >= 11)) and (al_bool((o <= end_b)) and al_bool((al_wrap((end_b - o)) >= sz))))
        )
    )

# local
def xa_air_r17sp_inbounds_at_p(fn, blks: list[Any], base: str, off: int, hbid: int, vt, def_m, idom, nb: int) -> bool:
    return xa_air_r17sp_range_ok_p(off, 4, xa_air_r17sp_end_b(xa_air_r17sp_var_len(fn, blks, base, hbid, vt, def_m, idom, nb)))

# Pure non-memory allowlist for `F` blocks (forbids calls, allocs, barriers, unknown side effects).
def xa_air_r17sp_pure_op_p(op: str) -> bool:
    return (
        al_equal(op, "l.val.bits") or
        (
            al_equal(op, "l.fix.word") or
            (
                al_equal(op, "l.bitcast") or
                (
                    al_equal(op, "h.const") or
                    (
                        al_equal(op, "l.add") or
                        (
                            al_equal(op, "l.sub") or
                            (
                                al_equal(op, "l.mul") or
                                (
                                    al_equal(op, "l.sar") or
                                    (
                                        al_equal(op, "l.shl") or
                                        (
                                            al_equal(op, "l.shr") or
                                            (
                                                al_equal(op, "l.lshr") or
                                                (
                                                    al_equal(op, "l.sext") or
                                                    (
                                                        al_equal(op, "l.zext") or
                                                        (
                                                            al_equal(op, "l.trunc") or
                                                            (
                                                                al_equal(op, "l.and") or
                                                                (
                                                                    al_equal(op, "l.or") or
                                                                    (
                                                                        al_equal(op, "l.xor") or
                                                                        (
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
                                                                                                        (
                                                                                                            al_equal(op, "l.ugt") or
                                                                                                            (
                                                                                                                al_equal(op, "l.uge") or
                                                                                                                (
                                                                                                                    al_equal(op, "l.select") or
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
                                                                                                                                            al_equal(op, "l.feq") or
                                                                                                                                            (
                                                                                                                                                al_equal(op, "l.flt") or
                                                                                                                                                (
                                                                                                                                                    al_equal(op, "l.fle") or
                                                                                                                                                    (
                                                                                                                                                        al_equal(op, "l.fgt") or
                                                                                                                                                        (
                                                                                                                                                            al_equal(op, "l.fge") or
                                                                                                                                                            (
                                                                                                                                                                al_equal(op, "l.i2f") or
                                                                                                                                                                (al_equal(op, "l.f2i") or (al_equal(op, "l.fneg") or al_equal(op, "l.fabs")))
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

# True when SSA var `v` is proven a multiple of `1 << k` (`1 <= k <= 4`): either directly `(l.shl _ (i k))`,
# or a block param whose every incoming edge passes `(l.shl _ (i k))` or itself!
# local
def xa_air_r17sp_shl_k(v: str, def_m, blks: list[Any], nb: int) -> int:
    ins = def_m.get(v)
    op = ("" if (ins is None) else str(xa_air_inst_op(ins)))
    as_ = (None if (ins is None) else xa_air_inst_args(ins))
    if (al_equal(op, "l.shl") and
        al_num_eq(xa_list_len(as_), 2) and
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))) and
        (xa_air_v_op_arg1(nth(1, as_)) >= 1) and
        (xa_air_v_op_arg1(nth(1, as_)) <= 4)):
        return xa_air_v_op_arg1(nth(1, as_))
    else:
        return xa_air_r17sp_param_shl_k(blks, 0, nb, v, def_m)

def xa_air_r17sp_find_pidx(ps, v: str, k: int) -> int:
    if (ps is None):
        return -1
    elif al_equal(xa_air_v_param_name(head(ps)), v):
        return k
    else:
        return xa_air_r17sp_find_pidx(tail(ps), v, al_wrap((k + 1)))

# local
def xa_air_r17sp_edge_shl(ops, bnm: str, pidx: int, v: str, def_m, k: int) -> int:
    if (ops is None):
        return k
    else:
        a = head(ops)
        if (al_eq(xa_air_v_op_tag(a), sym("blk-ref")) and al_equal(str(xa_air_v_op_arg1(a)), bnm)):
            ea = xa_air_v_op_arg2(a)
            if (pidx >= xa_list_len(ea)):
                return -1
            else:
                ev = nth(pidx, ea)
                if (not al_eq(xa_air_v_op_tag(ev), sym("var"))):
                    return -1
                elif al_equal(xa_air_v_op_arg1(ev), v):
                    return xa_air_r17sp_edge_shl(tail(ops), bnm, pidx, v, def_m, k)
                else:
                    ins = def_m.get(xa_air_v_op_arg1(ev))
                    op = ("" if (ins is None) else str(xa_air_inst_op(ins)))
                    as_ = (None if (ins is None) else xa_air_inst_args(ins))
                    if (al_equal(op, "l.shl") and
                        al_num_eq(xa_list_len(as_), 2) and
                        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
                        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))) and
                        (xa_air_v_op_arg1(nth(1, as_)) >= 1) and
                        (xa_air_v_op_arg1(nth(1, as_)) <= 4) and
                        (al_num_eq(k, 0) or al_num_eq(k, xa_air_v_op_arg1(nth(1, as_))))):
                        return xa_air_r17sp_edge_shl(tail(ops), bnm, pidx, v, def_m, xa_air_v_op_arg1(nth(1, as_)))
                    else:
                        return -1
        elif al_eq(xa_air_v_op_tag(a), sym("sw-arm")):
            return xa_air_r17sp_edge_shl(cons(nth(2, a), tail(ops)), bnm, pidx, v, def_m, k)
        else:
            return xa_air_r17sp_edge_shl(tail(ops), bnm, pidx, v, def_m, k)

# local
def xa_air_r17sp_all_edges_shl(blks: list[Any], b: int, nb: int, bnm: str, pidx: int, v: str, def_m, k: int) -> int:
    if (b >= nb):
        return k
    else:
        tm = xa_air_blk_term(al_vec_ref(blks, b))
        k1 = (k if (tm is None) else xa_air_r17sp_edge_shl(xa_air_term_args(tm), bnm, pidx, v, def_m, k))
        if (k1 < 0):
            return -1
        else:
            return xa_air_r17sp_all_edges_shl(blks, al_wrap((b + 1)), nb, bnm, pidx, v, def_m, k1)

# local
def xa_air_r17sp_param_shl_k(blks: list[Any], b: int, nb: int, v: str, def_m) -> int:
    if (b >= nb):
        return 0
    else:
        blk = al_vec_ref(blks, b)
        pidx = xa_air_r17sp_find_pidx(xa_air_blk_params(blk), v, 0)
        if (pidx < 0):
            return xa_air_r17sp_param_shl_k(blks, al_wrap((b + 1)), nb, v, def_m)
        elif al_num_eq(b, 0):
            return 0
        else:
            k = xa_air_r17sp_all_edges_shl(blks, 0, nb, str(xa_air_blk_name(blk)), pidx, v, def_m, 0)
            if (k > 0):
                return k
            else:
                return 0

# Check if `idx` has a power-of-2 byte stride `4 << k` (`1 <= k <= 4`) proving `[xoff+4*idx, +4)` cannot overlap `[off, +4)`.
def xa_air_r17sp_stride_disj_p(idx: str, xoff: int, off: int, def_m, blks: list[Any], nb: int) -> bool:
    k = xa_air_r17sp_shl_k(idx, def_m, blks, nb)
    return (
        (
            (
                lambda s:
                    (
                        lambda r:
                            (al_bool((r >= 4)) and al_bool((r <= al_wrap((s - 4)))))
                    )((al_wrap((xoff - off)) & al_wrap((s - 1))))
            )(al_wrap((4 << (k & 63))))
            if (k <= 4)
            else None
        )
        if (k >= 1)
        else None
    )

# Check if `idx` is a counted inner-loop IV (`b > 0`, sole-edge guarded `gb`, `>= 1` `(i 0)` init edge, and every
# `(l.add pnm st)` backedge dominated by `gb`) proving `0 <= idx <= max_iv < lim` with zero wraparound!
# local
def xa_air_r17sp_iv_hi_map(blks: list[Any], b: int, nb: int, bi, preds_m, def_m, idom, m):
    if (b >= nb):
        return m
    else:
        blk = al_vec_ref(blks, b)
        ps = xa_air_blk_params(blk)
        tm = xa_air_blk_term(blk)
        tas = (None if (tm is None) else xa_air_term_args(tm))
        if (al_num_eq(b, 0) or
            (ps is None) or
            (tm is None) or
            (not al_equal(str(xa_air_term_op(tm)), "br")) or
            (not al_num_eq(xa_list_len(tas), 3)) or
            (not al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var"))) or
            (not al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref"))) or
            (not al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")))):
            return xa_air_r17sp_iv_hi_map(blks, al_wrap((b + 1)), nb, bi, preds_m, def_m, idom, m)
        else:
            p0 = head(ps)
            pnm = xa_air_v_param_name(p0)
            cins = def_m.get(xa_air_v_op_arg1(nth(0, tas)))
            cop = ("" if (cins is None) else str(xa_air_inst_op(cins)))
            cas = (None if (cins is None) else xa_air_inst_args(cins))
            tb = bi.get(str(xa_air_v_op_arg1(nth(1, tas))))
            fb = bi.get(str(xa_air_v_op_arg1(nth(2, tas))))
            is_ge = (xa_air_r17sf_sole_edge_p(b, fb, tb, preds_m) if al_equal(cop, "l.ge") else None)
            is_lt = (xa_air_r17sf_sole_edge_p(b, tb, fb, preds_m) if al_equal(cop, "l.lt") else None)
            gb = (fb if al_truthy(is_ge) else (tb if al_truthy(is_lt) else -1))
            m1 = (
                (
                    lambda sr:
                        (
                            (
                                lambda mx:
                                    map_put(m, pnm, cons(gb, mx))
                            )(al_wrap((head(sr) * al_div(al_wrap((xa_air_v_op_arg1(nth(1, cas)) - 1)), head(sr)))))
                            if ((head(sr) > 0) and al_truthy(tail(sr)))
                            else m
                        )
                )(xa_air_r17sp_param_step(blks, 0, nb, str(xa_air_blk_name(blk)), pnm, gb, def_m, idom, 0, None))
                if ((al_truthy(is_ge) or al_truthy(is_lt)) and
                    al_num_eq(xa_list_len(cas), 2) and
                    al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) and
                    al_equal(xa_air_v_op_arg1(nth(0, cas)), pnm) and
                    al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i")) and
                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, cas)))) and
                    (xa_air_v_op_arg1(nth(1, cas)) > 0) and
                    (xa_air_v_op_arg1(nth(1, cas)) <= 1048576))
                else m
            )
            return xa_air_r17sp_iv_hi_map(blks, al_wrap((b + 1)), nb, bi, preds_m, def_m, idom, m1)

# Verify every incoming edge to param 0 of `hnm` passes either `(i 0)` or `(l.add pnm (i st))` from a block `src`
# dominated by the `< lim` target `gb` (preventing unguarded increment wraparound!), returning `(cons st has-init0)`.
# local
def xa_air_r17sp_edge_step(ops, src: int, hnm: str, pnm: str, gb: int, def_m, idom, nb: int, st: int, hi0):
    if (ops is None):
        return cons(st, hi0)
    else:
        a = head(ops)
        if (al_eq(xa_air_v_op_tag(a), sym("blk-ref")) and al_equal(str(xa_air_v_op_arg1(a)), hnm)):
            ea = xa_air_v_op_arg2(a)
            if (ea is None):
                return cons(-1, None)
            else:
                v0 = head(ea)
                tg = xa_air_v_op_tag(v0)
                if (al_eq(tg, sym("imm-i")) and al_equal(xa_air_v_op_arg1(v0), 0)):
                    return xa_air_r17sp_edge_step(tail(ops), src, hnm, pnm, gb, def_m, idom, nb, st, True)
                elif (al_eq(tg, sym("var")) and al_truthy(xa_air_r1_dom_p(gb, src, idom, nb))):
                    ins = def_m.get(xa_air_v_op_arg1(v0))
                    op = ("" if (ins is None) else str(xa_air_inst_op(ins)))
                    as_ = (None if (ins is None) else xa_air_inst_args(ins))
                    if (al_equal(op, "l.add") and
                        al_num_eq(xa_list_len(as_), 2) and
                        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                        al_equal(xa_air_v_op_arg1(nth(0, as_)), pnm) and
                        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
                        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))) and
                        (xa_air_v_op_arg1(nth(1, as_)) > 0) and
                        (xa_air_v_op_arg1(nth(1, as_)) <= 64) and
                        (al_num_eq(st, 0) or al_num_eq(st, xa_air_v_op_arg1(nth(1, as_))))):
                        return xa_air_r17sp_edge_step(tail(ops), src, hnm, pnm, gb, def_m, idom, nb, xa_air_v_op_arg1(nth(1, as_)), hi0)
                    else:
                        return cons(-1, None)
                else:
                    return cons(-1, None)
        elif al_eq(xa_air_v_op_tag(a), sym("sw-arm")):
            return xa_air_r17sp_edge_step(cons(nth(2, a), tail(ops)), src, hnm, pnm, gb, def_m, idom, nb, st, hi0)
        else:
            return xa_air_r17sp_edge_step(tail(ops), src, hnm, pnm, gb, def_m, idom, nb, st, hi0)

# local
def xa_air_r17sp_param_step(blks: list[Any], b: int, nb: int, hnm: str, pnm: str, gb: int, def_m, idom, st: int, hi0):
    if (b >= nb):
        return cons(st, hi0)
    else:
        tm = xa_air_blk_term(al_vec_ref(blks, b))
        r1 = (
            cons(st, hi0)
            if (tm is None)
            else xa_air_r17sp_edge_step(xa_air_term_args(tm), b, hnm, pnm, gb, def_m, idom, nb, st, hi0)
        )
        if (head(r1) < 0):
            return r1
        else:
            return xa_air_r17sp_param_step(blks, al_wrap((b + 1)), nb, hnm, pnm, gb, def_m, idom, head(r1), tail(r1))

# Unwrap affine constant offset `idx = (l.add idx0 (i c))` (or `(l.add (i c) idx0)`, `0 <= c <= 65536`)
# into `(cons idx0 (+ xo (* 4 c)))` when `idx0` is non-negative or strided, so `(l.loadx i32 b (l.add p*8 56) 4 11)`
# exposes its exact effective byte offset `11 + 4*56 = 235`!
# local
def xa_air_r17sp_unwrap_idx(idx: str, xo: int, def_m, depth: int):
    if (depth <= 0):
        return cons(idx, xo)
    else:
        ins = def_m.get(idx)
        op = ("" if (ins is None) else str(xa_air_inst_op(ins)))
        as_ = (None if (ins is None) else xa_air_inst_args(ins))
        if (al_equal(op, "l.add") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))) and
            (xa_air_v_op_arg1(nth(1, as_)) >= 0) and
            (xa_air_v_op_arg1(nth(1, as_)) <= 65536)):
            return xa_air_r17sp_unwrap_idx(xa_air_v_op_arg1(nth(0, as_)), al_wrap((xo + al_wrap((4 * xa_air_v_op_arg1(nth(1, as_)))))), def_m, al_wrap((depth - 1)))
        elif (al_equal(op, "l.add") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-i")) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(0, as_)))) and
            (xa_air_v_op_arg1(nth(0, as_)) >= 0) and
            (xa_air_v_op_arg1(nth(0, as_)) <= 65536)):
            return xa_air_r17sp_unwrap_idx(xa_air_v_op_arg1(nth(1, as_)), al_wrap((xo + al_wrap((4 * xa_air_v_op_arg1(nth(0, as_)))))), def_m, al_wrap((depth - 1)))
        else:
            return cons(idx, xo)

# True when block `b` is eligible for hot region `F` of slot `(base, off)` with proven `base` length `blen`:
# EVERY memory op inside `F` must be BOTH provably non-trapping (strictly within `[11, 11+4*blen)` or header
# length `l.load i64 base 3`) AND provably disjoint from `[off, off+4)` (or exact `i32` access to `(base, off)`).
# local
def xa_air_r17sp_blk_ok_iv(iv: list[Any], i: int, n: int, b: int, base: str, blen: int, off: int, vt, nn_m, add_nn_m, hi_m, def_m, idom, blks: list[Any], nb: int, st_cnt: int) -> int:
    if (i >= n):
        return st_cnt
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        end_b = xa_air_r17sp_end_b(blen)
        if (not al_truthy(xa_air_r17sp_range_ok_p(off, 4, end_b))):
            return -1
        elif al_truthy(xa_air_r17sp_pure_op_p(op)):
            return xa_air_r17sp_blk_ok_iv(iv, al_wrap((i + 1)), n, b, base, blen, off, vt, nn_m, add_nn_m, hi_m, def_m, idom, blks, nb, st_cnt)
        elif ((al_equal(op, "l.load") or al_equal(op, "l.store")) and
            (xa_air_inst_attrs(ins) is None) and
            (xa_list_len(as_) >= 3) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(1, as_)), base) and
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(2, as_))))):
            ty = str(xa_air_v_op_arg1(nth(0, as_)))
            o2 = xa_air_v_op_arg1(nth(2, as_))
            sz = xa_air_r2m_ty_sz(xa_air_v_op_arg1(nth(0, as_)))
            ib = (
                True
                if (al_equal(op, "l.load") and al_num_eq(o2, 3) and al_num_eq(sz, 8))
                else xa_air_r17sp_range_ok_p(o2, sz, end_b)
            )
            if (not al_truthy(ib)):
                return -1
            elif (al_equal(ty, "i32") and al_num_eq(o2, off)):
                if al_equal(op, "l.load"):
                    if ((xa_air_inst_facts(ins) is None) and
                        pairp(xa_air_inst_dsts(ins)) and
                        (tail(xa_air_inst_dsts(ins)) is None)):
                        return xa_air_r17sp_blk_ok_iv(iv, al_wrap((i + 1)), n, b, base, blen, off, vt, nn_m, add_nn_m, hi_m, def_m, idom, blks, nb, st_cnt)
                    else:
                        return -1
                elif (al_num_eq(xa_list_len(as_), 4) and
                    al_eq(xa_air_v_op_tag(nth(3, as_)), sym("var")) and
                    al_equal(str(xa_air_v_op_type(nth(3, as_), vt)), "i32")):
                    return xa_air_r17sp_blk_ok_iv(iv, al_wrap((i + 1)), n, b, base, blen, off, vt, nn_m, add_nn_m, hi_m, def_m, idom, blks, nb, al_wrap((st_cnt + 1)))
                else:
                    return -1
            elif al_truthy((al_bool((al_wrap((off - o2)) >= sz)) if (o2 <= off) else al_bool((al_wrap((o2 - off)) >= 4)))):
                return xa_air_r17sp_blk_ok_iv(iv, al_wrap((i + 1)), n, b, base, blen, off, vt, nn_m, add_nn_m, hi_m, def_m, idom, blks, nb, st_cnt)
            else:
                return -1
        elif ((al_equal(op, "l.loadx") or al_equal(op, "l.storex")) and
            (xa_air_inst_attrs(ins) is None) and
            (xa_list_len(as_) >= 5) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
            al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "i32") and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(1, as_)), base) and
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(3, as_)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(3, as_)), 4) and
            al_eq(xa_air_v_op_tag(nth(4, as_)), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(4, as_)))) and
            (xa_air_v_op_arg1(nth(4, as_)) >= 11) and
            (xa_air_v_op_arg1(nth(4, as_)) <= 1048576)):
            idx0 = xa_air_v_op_arg1(nth(2, as_))
            xo0 = xa_air_v_op_arg1(nth(4, as_))
            uw = xa_air_r17sp_unwrap_idx(idx0, xo0, def_m, 2)
            idx = head(uw)
            xo = tail(uw)
            ub = xa_air_r17sf_ub_at(idx, b, vt, nn_m, def_m, idom, nb, 5, 0, 0)
            span_a = (al_wrap((al_wrap((4 * ub)) + 4)) if ((ub >= 0) and (ub <= 268435456)) else -1)
            ok_a = (
                (
                    (
                        True
                        if ((xo >= off) and (al_wrap((xo - off)) >= 4))
                        else (
                            True
                            if ((xo <= off) and (al_wrap((off - xo)) >= span_a))
                            else xa_air_r17sp_stride_disj_p(idx, xo, off, def_m, blks, nb)
                        )
                    )
                    if al_truthy(xa_air_r17sp_range_ok_p(xo, span_a, end_b))
                    else None
                )
                if (span_a > 0)
                else None
            )
            ok_b = (
                (
                    xa_air_r17sp_stride_disj_p(idx0, xo0, off, def_m, blks, nb)
                    if al_truthy(xa_air_r20_add_nn_inbounds_p(idx0, xo0, b, end_b, nn_m, add_nn_m, idom, nb))
                    else None
                )
                if (not al_truthy(ok_a))
                else None
            )
            ok_c = (
                (
                    lambda hp:
                        (
                            lambda hlim:
                                (
                                    lambda span_c:
                                        (
                                            (
                                                (
                                                    (
                                                        (al_bool((xo0 <= off)) and al_bool((al_wrap((off - xo0)) >= span_c))) or
                                                        (al_bool((xo0 >= off)) and al_bool((al_wrap((xo0 - off)) >= 4)))
                                                    )
                                                    if al_truthy(xa_air_r17sp_range_ok_p(xo0, span_c, end_b))
                                                    else None
                                                )
                                                if (span_c > 0)
                                                else None
                                            )
                                            if al_truthy(xa_air_r1_dom_p(head(hp), b, idom, nb))
                                            else None
                                        )
                                )((al_wrap((al_wrap((4 * hlim)) + 4)) if ((hlim >= 0) and (hlim <= 268435456)) else -1))
                        )(tail(hp))
                )(hi_m.get(idx0))
                if (idx0 in hi_m)
                else None
            )
            if (al_truthy(ok_a) or al_truthy(ok_b) or al_truthy(ok_c)):
                return xa_air_r17sp_blk_ok_iv(iv, al_wrap((i + 1)), n, b, base, blen, off, vt, nn_m, add_nn_m, hi_m, def_m, idom, blks, nb, st_cnt)
            else:
                return -1
        else:
            return -1

# local
def xa_air_r17sp_blk_term_ok_p(blk) -> bool:
    tm = xa_air_blk_term(blk)
    top = ("" if (tm is None) else str(xa_air_term_op(tm)))
    return (
        al_bool((not (tm is None))) and
        (
            al_bool((xa_air_term_attrs(tm) is None)) and
            (al_equal(top, "jump") or (al_equal(top, "br") or al_equal(top, "ret")))
        )
    )

# local
def xa_air_r17sp_grow_f(wl, blks: list[Any], bi, base: str, blen: int, off: int, vt, nn_m, add_nn_m, hi_m, def_m, idom, nb: int, it, fset, st_tot: int):
    if (wl is None):
        return cons(fset, st_tot)
    else:
        b = head(wl)
        if (b in fset):
            return xa_air_r17sp_grow_f(tail(wl), blks, bi, base, blen, off, vt, nn_m, add_nn_m, hi_m, def_m, idom, nb, it, fset, st_tot)
        else:
            blk = al_vec_ref(blks, b)
            at = xa_air_blk_attrs(blk)
            iv = xa_air_blk_insts(blk)
            ok_h = (
                (xa_air_r17sp_blk_term_ok_p(blk) if (not (str(xa_air_blk_name(blk)) in it)) else None)
                if (not al_truthy(xa_air_v_has_attr_p(at, "handler")))
                else None
            )
            sc = (
                xa_air_r17sp_blk_ok_iv(iv, 0, al_len(iv), b, base, blen, off, vt, nn_m, add_nn_m, hi_m, def_m, idom, blks, nb, 0)
                if al_truthy(ok_h)
                else -1
            )
            if (sc < 0):
                return xa_air_r17sp_grow_f(tail(wl), blks, bi, base, blen, off, vt, nn_m, add_nn_m, hi_m, def_m, idom, nb, it, fset, st_tot)
            else:
                tgs = xa_air_r3db_targs(xa_air_term_args(xa_air_blk_term(blk)), bi, None)
                return xa_air_r17sp_grow_f(xa_rev_prepend(tgs, tail(wl)), blks, bi, base, blen, off, vt, nn_m, add_nn_m, hi_m, def_m, idom, nb, it, map_put(fset, b, True), al_wrap((st_tot + sc)))

# Unordered `map-fold` predecessor pruning (zero `map-keys` sort across up to 256 rounds!).
# local
def xa_air_r17sp_prune_h_fix(hbid: int, preds_m, fset, rem: int):
    if (rem <= 0):
        return {}
    else:
        nf = al_map_fold((lambda acc, b, _v: (
            map_put(acc, b, True)
            if (al_num_eq(b, hbid) or al_truthy(xa_air_r17hl_all_in(preds_m.get(b), fset)))
            else acc
        )), {}, fset)
        if al_num_eq(al_len(nf), al_len(fset)):
            return fset
        else:
            return xa_air_r17sp_prune_h_fix(hbid, preds_m, nf, al_wrap((rem - 1)))

# Verify `base` is loop-invariant on EVERY internal backedge to `hnm` inside `fset` when `bpidx >= 0`.
# local
def xa_air_r17sp_be_base_ops(ops, hnm: str, base: str, bpidx: int) -> bool:
    if (ops is None):
        return True
    else:
        a = head(ops)
        if (al_eq(xa_air_v_op_tag(a), sym("blk-ref")) and al_equal(str(xa_air_v_op_arg1(a)), hnm)):
            ea = xa_air_v_op_arg2(a)
            if ((bpidx < xa_list_len(ea)) and al_equal(nth(bpidx, ea), [sym("var"), base])):
                return xa_air_r17sp_be_base_ops(tail(ops), hnm, base, bpidx)
            else:
                return None
        elif al_eq(xa_air_v_op_tag(a), sym("sw-arm")):
            return xa_air_r17sp_be_base_ops(cons(nth(2, a), tail(ops)), hnm, base, bpidx)
        else:
            return xa_air_r17sp_be_base_ops(tail(ops), hnm, base, bpidx)

# local
def xa_air_r17sp_base_inv_p(ks, blks: list[Any], hnm: str, base: str, bpidx: int) -> bool:
    if ((ks is None) or (bpidx < 0)):
        return True
    else:
        tm = xa_air_blk_term(al_vec_ref(blks, head(ks)))
        if ((tm is None) or al_truthy(xa_air_r17sp_be_base_ops(xa_air_term_args(tm), hnm, base, bpidx))):
            return xa_air_r17sp_base_inv_p(tail(ks), blks, hnm, base, bpidx)
        else:
            return None

# Count stores to `(base, off)` remaining inside pruned `fset` (excluding `ret` blocks) and verify a backedge to `hbid`!
# local
def xa_air_r17sp_fset_stats(ks, hbid: int, blks: list[Any], bi, base: str, off: int, st_c: int, has_be):
    if (ks is None):
        return cons(st_c, has_be)
    else:
        b = head(ks)
        blk = al_vec_ref(blks, b)
        iv = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        top = ("" if (tm is None) else str(xa_air_term_op(tm)))
        tgs = (None if (tm is None) else xa_air_r3db_targs(xa_air_term_args(tm), bi, None))
        be1 = (has_be if al_truthy(has_be) else xa_air_r17sp_mem_i(tgs, hbid))
        sc1 = (st_c if al_equal(top, "ret") else xa_air_r17sp_count_st(iv, 0, al_len(iv), base, off, st_c))
        return xa_air_r17sp_fset_stats(tail(ks), hbid, blks, bi, base, off, sc1, be1)

# local
def xa_air_r17sp_mem_i(xs, v: int) -> bool:
    if (xs is None):
        return None
    elif al_num_eq(head(xs), v):
        return True
    else:
        return xa_air_r17sp_mem_i(tail(xs), v)

# local
def xa_air_r17sp_count_st(iv: list[Any], i: int, n: int, base: str, off: int, c: int) -> int:
    if (i >= n):
        return c
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        hit = (
            al_equal(op, "l.store") and
            (
                al_bool(al_num_eq(xa_list_len(as_), 4)) and
                (
                    al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
                    (
                        al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "i32") and
                        (
                            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
                            (
                                al_equal(xa_air_v_op_arg1(nth(1, as_)), base) and
                                (
                                    al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) and
                                    al_equal(xa_air_v_op_arg1(nth(2, as_)), off)
                                )
                            )
                        )
                    )
                )
            )
        )
        return xa_air_r17sp_count_st(iv, al_wrap((i + 1)), n, base, off, (al_wrap((c + 1)) if al_truthy(hit) else c))

# Collect candidate `(base . off)` pairs from all `(l.store i32 base (i off) v)` in non-ret blocks for header `hbid`.
# local
def xa_air_r17sp_cands_iv(fn, blks: list[Any], iv: list[Any], i: int, n: int, hbid: int, vt, def_m, idom, nb: int, done_m, m):
    if (i >= n):
        return m
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        if (al_equal(op, "l.store") and
            al_num_eq(xa_list_len(as_), 4) and
            (xa_air_inst_attrs(ins) is None) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
            al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "i32") and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(2, as_))))):
            bstr = xa_air_v_op_arg1(nth(1, as_))
            off = xa_air_v_op_arg1(nth(2, as_))
            k = (bstr + (":" + str(off)))
            if ((not (k in done_m)) and
                al_truthy(xa_air_r17sp_inbounds_at_p(fn, blks, bstr, off, hbid, vt, def_m, idom, nb))):
                return xa_air_r17sp_cands_iv(fn, blks, iv, al_wrap((i + 1)), n, hbid, vt, def_m, idom, nb, done_m, map_put(m, k, cons(bstr, off)))
            else:
                return xa_air_r17sp_cands_iv(fn, blks, iv, al_wrap((i + 1)), n, hbid, vt, def_m, idom, nb, done_m, m)
        else:
            return xa_air_r17sp_cands_iv(fn, blks, iv, al_wrap((i + 1)), n, hbid, vt, def_m, idom, nb, done_m, m)

# local
def xa_air_r17sp_cands(fn, blks: list[Any], b: int, nb: int, hbid: int, vt, def_m, idom, done_m, m):
    if (b >= nb):
        return m
    else:
        blk = al_vec_ref(blks, b)
        tm = xa_air_blk_term(blk)
        is_ret = (al_bool((not (tm is None))) and al_equal(str(xa_air_term_op(tm)), "ret"))
        return xa_air_r17sp_cands(fn, blks, al_wrap((b + 1)), nb, hbid, vt, def_m, idom, done_m, (
            m
            if al_truthy(is_ret)
            else xa_air_r17sp_cands_iv(fn, blks, xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)), hbid, vt, def_m, idom, nb, done_m, m)
        ))

# local
def xa_air_r17sp_fset_ok_p(fset, hbid: int, blks: list[Any], bi, hnm: str, base: str, bpidx: int, off: int) -> bool:
    if ((not (hbid in fset)) or (al_len(fset) > 2400)):
        return None
    else:
        ks = map_keys(fset)
        inv_ok = xa_air_r17sp_base_inv_p(ks, blks, hnm, base, bpidx)
        st = (
            xa_air_r17sp_fset_stats(ks, hbid, blks, bi, base, off, 0, None)
            if al_truthy(inv_ok)
            else cons(0, None)
        )
        return ((al_bool((head(st) >= 1)) if al_truthy(tail(st)) else None) if al_truthy(inv_ok) else None)

# Pick first candidate `(base . off)` for loop header `hbid` whose pruned hot region `F` contains `hbid`,
# keeps `base` loop-invariant across every backedge, has a backedge to `hbid`, and `>= 1` non-ret store!
# local
def xa_air_r17sp_pick_h(fn, ks, cm, hbid: int, blks: list[Any], bi, preds_m, vt, nn_m, add_nn_m, hi_m, def_m, idom, nb: int, it):
    if (ks is None):
        return None
    else:
        pr = cm.get(head(ks))
        base = head(pr)
        off = tail(pr)
        blen = xa_air_r17sp_var_len(fn, blks, base, hbid, vt, def_m, idom, nb)
        gr = (
            xa_air_r17sp_grow_f([hbid], blks, bi, base, blen, off, vt, nn_m, add_nn_m, hi_m, def_m, idom, nb, it, {}, 0)
            if (blen > 0)
            else cons({}, 0)
        )
        f0 = head(gr)
        if ((not (hbid in f0)) or (tail(gr) <= 0)):
            return xa_air_r17sp_pick_h(fn, tail(ks), cm, hbid, blks, bi, preds_m, vt, nn_m, add_nn_m, hi_m, def_m, idom, nb, it)
        else:
            f1 = xa_air_r17sp_prune_h_fix(hbid, preds_m, f0, 256)
            hblk = al_vec_ref(blks, hbid)
            hnm = str(xa_air_blk_name(hblk))
            bpidx = xa_air_r17sp_find_pidx(xa_air_blk_params(hblk), base, 0)
            if al_truthy(xa_air_r17sp_fset_ok_p(f1, hbid, blks, bi, hnm, base, bpidx, off)):
                return [hbid, base, off, f1, head(ks)]
            else:
                return xa_air_r17sp_pick_h(fn, tail(ks), cm, hbid, blks, bi, preds_m, vt, nn_m, add_nn_m, hi_m, def_m, idom, nb, it)

# Scan candidate loop headers (`hbid = 0` or any block with `"loop-header"` attr having `>= 1` predecessor).
# local
def xa_air_r17sp_find_hdr(fn, blks: list[Any], h: int, nb: int, bi, preds_m, vt, nn_m, add_nn_m, hi_m, def_m, idom, it, done_m):
    if (h >= nb):
        return None
    else:
        blk = al_vec_ref(blks, h)
        is_hdr = (
            (True if al_num_eq(h, 0) else xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "loop-header"))
            if pairp(preds_m.get(h))
            else None
        )
        if (not al_truthy(is_hdr)):
            return xa_air_r17sp_find_hdr(fn, blks, al_wrap((h + 1)), nb, bi, preds_m, vt, nn_m, add_nn_m, hi_m, def_m, idom, it, done_m)
        else:
            cm = xa_air_r17sp_cands(fn, blks, 0, nb, h, vt, def_m, idom, done_m, {})
            hit = (
                None
                if al_num_eq(al_len(cm), 0)
                else xa_air_r17sp_pick_h(fn, map_keys(cm), cm, h, blks, bi, preds_m, vt, nn_m, add_nn_m, hi_m, def_m, idom, nb, it)
            )
            if (not (hit is None)):
                return hit
            else:
                return xa_air_r17sp_find_hdr(fn, blks, al_wrap((h + 1)), nb, bi, preds_m, vt, nn_m, add_nn_m, hi_m, def_m, idom, it, done_m)

# Build fresh SSA param name for each block `b in F`.
# local
def xa_air_r17sp_pnames(ks, vt, pnm_m, taken):
    if (ks is None):
        return cons(pnm_m, taken)
    else:
        b = head(ks)
        nm = xa_air_opt_loop_fresh_blk("_r17sp_", "", b, vt, taken)
        return xa_air_r17sp_pnames(tail(ks), vt, map_put(pnm_m, b, nm), map_put(taken, nm, True))

# Rewrite instructions of one block `b in F`: replace `(l.load i32 base off)` with `cur`, drop `(l.store i32 base off v)`
# updating `cur` to `v` (resolving transitively through `sub-m`).
# local
def xa_air_r17sp_rw_iv(iv: list[Any], i: int, n: int, base: str, off: int, cur, sub_m, acc):
    if (i >= n):
        return [xa_air_list_to_vec(reverse(acc)), cur, sub_m]
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        if (al_equal(op, "l.load") and
            al_num_eq(xa_list_len(as_), 3) and
            (xa_air_inst_attrs(ins) is None) and
            (xa_air_inst_facts(ins) is None) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
            al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "i32") and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(1, as_)), base) and
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(2, as_)), off) and
            pairp(xa_air_inst_dsts(ins)) and
            (tail(xa_air_inst_dsts(ins)) is None)):
            dnm = xa_air_v_dst_name(head(xa_air_inst_dsts(ins)))
            return xa_air_r17sp_rw_iv(iv, al_wrap((i + 1)), n, base, off, cur, map_put(sub_m, dnm, cur), acc)
        elif (al_equal(op, "l.store") and
            al_num_eq(xa_list_len(as_), 4) and
            (xa_air_inst_attrs(ins) is None) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
            al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "i32") and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(1, as_)), base) and
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(2, as_)), off)):
            nv = xa_air_r17sp_res(nth(3, as_), sub_m, 16)
            return xa_air_r17sp_rw_iv(iv, al_wrap((i + 1)), n, base, off, nv, sub_m, acc)
        else:
            return xa_air_r17sp_rw_iv(iv, al_wrap((i + 1)), n, base, off, cur, sub_m, cons(ins, acc))

# local
def xa_air_r17sp_res(op, sub_m, fuel: int):
    if ((fuel <= 0) or (not al_eq(xa_air_v_op_tag(op), sym("var")))):
        return op
    else:
        v = xa_air_v_op_arg1(op)
        if (v in sub_m):
            return xa_air_r17sp_res(sub_m.get(v), sub_m, al_wrap((fuel - 1)))
        else:
            return op

# Emit guarded writeback stub `(old = l.load i32 base off; br (l.ne cur old) wb_do orig)` so zero memory writes
# ever occur on 0-trip / frozen / read-only paths where memory already holds `cur` (and `cur != old` implies
# a store occurred in the loop, proving `base` writable; zero extra live register across the loop!).
# local
def xa_air_r17sp_rw_ref(ref, b: int, bi, fset, base: str, off: int, cur, vt, taken, stubs):
    tnm = str(xa_air_v_op_arg1(ref))
    targs = xa_air_v_op_arg2(ref)
    ti = bi.get(tnm)
    if ((not (ti is None)) and (ti in fset)):
        return [[sym("blk-ref"), tnm, xa_append_fast(targs, [cur])], taken, stubs]
    else:
        cnm = xa_air_opt_loop_fresh_blk("_r17wc_", "", b, vt, taken)
        tk1 = map_put(taken, cnm, True)
        snm = xa_air_opt_loop_fresh_blk("_r17wb_", "", b, vt, tk1)
        tk2 = map_put(tk1, snm, True)
        onm = xa_air_opt_loop_fresh_blk("_r17wo_", "", b, vt, tk2)
        tk3 = map_put(tk2, onm, True)
        dnm = xa_air_opt_loop_fresh_blk("_r17wd_", "", b, vt, tk3)
        tk4 = map_put(tk3, dnm, True)
        ld_old = xa_air_mk_inst(
            [[onm, "i32"]],
            "l.load",
            [[sym("imm-type"), "i32"], [sym("var"), base], [sym("imm-i"), off]],
            None,
            None,
            None
        )
        cmp_ins = xa_air_mk_inst([[dnm, "b1"]], "l.ne", [cur, [sym("var"), onm]], None, None, None)
        st_ins = xa_air_mk_inst(
            None,
            "l.store",
            [[sym("imm-type"), "i32"], [sym("var"), base], [sym("imm-i"), off], cur],
            None,
            None,
            None
        )
        cblk = xa_air_mk_blk(
            -1,
            cnm,
            None,
            xa_air_list_to_vec([ld_old, cmp_ins]),
            xa_air_mk_term("br", [[sym("var"), dnm], [sym("blk-ref"), snm, None], ref], None, None),
            ["cold"]
        )
        sblk = xa_air_mk_blk(
            -1,
            snm,
            None,
            xa_air_list_to_vec([st_ins]),
            xa_air_mk_term("jump", [ref], None, None),
            ["cold"]
        )
        return [[sym("blk-ref"), cnm, None], tk4, cons(sblk, cons(cblk, stubs))]

# Rewrite one `blk-ref` inside an external (outside-`F`) block `b`: if target is `hnm`, split edge with reload stub!
# When `base-pidx >= 0` (`base` is param `base-pidx` of `hbid`), reload from `(nth base-pidx targs)` (valid in `b`!).
# local
def xa_air_r17sp_rw_ext_ref(ref, b: int, hnm: str, base: str, base_pidx: int, off: int, vt, taken, stubs):
    if (not (al_eq(xa_air_v_op_tag(ref), sym("blk-ref")) and al_equal(str(xa_air_v_op_arg1(ref)), hnm))):
        return [ref, taken, stubs]
    else:
        targs = xa_air_v_op_arg2(ref)
        bop = (
            nth(base_pidx, targs)
            if ((base_pidx >= 0) and (base_pidx < xa_list_len(targs)))
            else [sym("var"), base]
        )
        snm = xa_air_opt_loop_fresh_blk("_r17rl_", "", b, vt, taken)
        vnm = xa_air_opt_loop_fresh_blk("_r17rv_", "", b, vt, map_put(taken, snm, True))
        ld_ins = xa_air_mk_inst(
            [[vnm, "i32"]],
            "l.load",
            [[sym("imm-type"), "i32"], bop, [sym("imm-i"), off]],
            None,
            None,
            None
        )
        sblk = xa_air_mk_blk(
            -1,
            snm,
            None,
            xa_air_list_to_vec([ld_ins]),
            xa_air_mk_term(
                "jump",
                [[sym("blk-ref"), hnm, xa_append_fast(targs, [[sym("var"), vnm]])]],
                None,
                None
            ),
            (None if al_num_eq(b, 0) else ["cold"])
        )
        return [[sym("blk-ref"), snm, None], map_put(map_put(taken, snm, True), vnm, True), cons(sblk, stubs)]

# local
def xa_air_r17sp_rw_ext_ops(ops, b: int, hnm: str, base: str, base_pidx: int, off: int, vt, taken, stubs, acc):
    if (ops is None):
        return [reverse(acc), taken, stubs]
    else:
        a = head(ops)
        if al_eq(xa_air_v_op_tag(a), sym("blk-ref")):
            r = xa_air_r17sp_rw_ext_ref(a, b, hnm, base, base_pidx, off, vt, taken, stubs)
            return xa_air_r17sp_rw_ext_ops(tail(ops), b, hnm, base, base_pidx, off, vt, nth(1, r), nth(2, r), cons(nth(0, r), acc))
        elif al_eq(xa_air_v_op_tag(a), sym("sw-arm")):
            r = xa_air_r17sp_rw_ext_ref(nth(2, a), b, hnm, base, base_pidx, off, vt, taken, stubs)
            return xa_air_r17sp_rw_ext_ops(tail(ops), b, hnm, base, base_pidx, off, vt, nth(1, r), nth(2, r), cons([sym("sw-arm"), nth(1, a), nth(0, r)], acc))
        else:
            return xa_air_r17sp_rw_ext_ops(tail(ops), b, hnm, base, base_pidx, off, vt, taken, stubs, cons(a, acc))

# Rewrite all blocks `0..nb-1` for promoted slot `(base, off)` across hot region `fset`.
# Guarded exit writeback compares `cur` against current memory `(l.load i32 base off)` so zero stores occur on frozen/0-trip paths!
# local
def xa_air_r17sp_rw_blks(blks: list[Any], b: int, nb: int, bi, fset, hnm: str, base: str, base_pidx: int, off: int, pnm_m, vt, taken, sub_m, stubs, acc):
    if (b >= nb):
        return [reverse(acc), sub_m, reverse(stubs), taken]
    else:
        blk = al_vec_ref(blks, b)
        iv = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        top = ("" if (tm is None) else str(xa_air_term_op(tm)))
        tas = (None if (tm is None) else xa_air_term_args(tm))
        if (not (b in fset)):
            if (tm is None):
                return xa_air_r17sp_rw_blks(blks, al_wrap((b + 1)), nb, bi, fset, hnm, base, base_pidx, off, pnm_m, vt, taken, sub_m, stubs, cons(blk, acc))
            else:
                er = xa_air_r17sp_rw_ext_ops(tas, b, hnm, base, base_pidx, off, vt, taken, stubs, None)
                ntm = xa_air_mk_term(top, nth(0, er), xa_air_term_src(tm), xa_air_term_attrs(tm))
                nblk = xa_air_mk_blk(b, xa_air_blk_name(blk), xa_air_blk_params(blk), iv, ntm, xa_air_blk_attrs(blk))
                return xa_air_r17sp_rw_blks(blks, al_wrap((b + 1)), nb, bi, fset, hnm, base, base_pidx, off, pnm_m, vt, nth(1, er), sub_m, nth(2, er), cons(nblk, acc))
        else:
            pnm = pnm_m.get(b)
            nps = xa_append_fast(xa_air_blk_params(blk), [[pnm, "i32"]])
            ir = xa_air_r17sp_rw_iv(iv, 0, al_len(iv), base, off, [sym("var"), pnm], sub_m, None)
            niv0 = nth(0, ir)
            cur = nth(1, ir)
            sm1 = nth(2, ir)
            if al_equal(top, "ret"):
                wbnm = xa_air_opt_loop_fresh_blk("_r17rw_", "", b, vt, taken)
                tk1 = map_put(taken, wbnm, True)
                rtnm = xa_air_opt_loop_fresh_blk("_r17rt_", "", b, vt, tk1)
                tk2 = map_put(tk1, rtnm, True)
                onm = xa_air_opt_loop_fresh_blk("_r17ro_", "", b, vt, tk2)
                tk3 = map_put(tk2, onm, True)
                dnm = xa_air_opt_loop_fresh_blk("_r17rd_", "", b, vt, tk3)
                tk4 = map_put(tk3, dnm, True)
                ld_old = xa_air_mk_inst(
                    [[onm, "i32"]],
                    "l.load",
                    [[sym("imm-type"), "i32"], [sym("var"), base], [sym("imm-i"), off]],
                    None,
                    None,
                    None
                )
                cmp_ins = xa_air_mk_inst([[dnm, "b1"]], "l.ne", [cur, [sym("var"), onm]], None, None, None)
                st_ins = xa_air_mk_inst(
                    None,
                    "l.store",
                    [[sym("imm-type"), "i32"], [sym("var"), base], [sym("imm-i"), off], cur],
                    None,
                    None,
                    None
                )
                niv = xa_air_list_to_vec(xa_append_fast(reverse(xa_air_opt_gvn_prefix(niv0, 0, al_len(niv0), None)), [ld_old, cmp_ins]))
                ntm = xa_air_mk_term(
                    "br",
                    [[sym("var"), dnm], [sym("blk-ref"), wbnm, None], [sym("blk-ref"), rtnm, None]],
                    None,
                    None
                )
                nblk = xa_air_mk_blk(b, xa_air_blk_name(blk), nps, niv, ntm, xa_air_blk_attrs(blk))
                wb_blk = xa_air_mk_blk(
                    -1,
                    wbnm,
                    None,
                    xa_air_list_to_vec([st_ins]),
                    xa_air_mk_term("jump", [[sym("blk-ref"), rtnm, None]], None, None),
                    None
                )
                rt_blk = xa_air_mk_blk(-1, rtnm, None, xa_air_list_to_vec(None), tm, None)
                return xa_air_r17sp_rw_blks(blks, al_wrap((b + 1)), nb, bi, fset, hnm, base, base_pidx, off, pnm_m, vt, tk4, sm1, cons(rt_blk, cons(wb_blk, stubs)), cons(nblk, acc))
            elif al_equal(top, "jump"):
                rr = xa_air_r17sp_rw_ref(nth(0, tas), b, bi, fset, base, off, cur, vt, taken, stubs)
                ntm = xa_air_mk_term("jump", [nth(0, rr)], xa_air_term_src(tm), xa_air_term_attrs(tm))
                nblk = xa_air_mk_blk(b, xa_air_blk_name(blk), nps, niv0, ntm, xa_air_blk_attrs(blk))
                return xa_air_r17sp_rw_blks(blks, al_wrap((b + 1)), nb, bi, fset, hnm, base, base_pidx, off, pnm_m, vt, nth(1, rr), sm1, nth(2, rr), cons(nblk, acc))
            else:
                r1 = xa_air_r17sp_rw_ref(nth(1, tas), b, bi, fset, base, off, cur, vt, taken, stubs)
                r2 = xa_air_r17sp_rw_ref(nth(2, tas), b, bi, fset, base, off, cur, vt, nth(1, r1), nth(2, r1))
                ntm = xa_air_mk_term(
                    "br",
                    [nth(0, tas), nth(0, r1), nth(0, r2)],
                    xa_air_term_src(tm),
                    xa_air_term_attrs(tm)
                )
                nblk = xa_air_mk_blk(b, xa_air_blk_name(blk), nps, niv0, ntm, xa_air_blk_attrs(blk))
                return xa_air_r17sp_rw_blks(blks, al_wrap((b + 1)), nb, bi, fset, hnm, base, base_pidx, off, pnm_m, vt, nth(1, r2), sm1, nth(2, r2), cons(nblk, acc))

# local
def xa_air_r17sp_param_vars(ps, acc):
    if (ps is None):
        return reverse(acc)
    else:
        return xa_air_r17sp_param_vars(tail(ps), cons([sym("var"), xa_air_v_param_name(head(ps))], acc))

# Rewrite `len-of`/`len-lin` peer facts on renamed preheader params, keeping 2-element shape when facts are absent.
# local
def xa_air_r17sp_pre_facts(ps, sm, acc):
    if (ps is None):
        return reverse(acc)
    else:
        p = head(ps)
        np = (
            [nth(0, p), nth(1, p), xa_air_r16a4_ren_facts(nth(2, p), sm, None)]
            if ((xa_list_len(p) >= 3) and pairp(nth(2, p)))
            else p
        )
        return xa_air_r17sp_pre_facts(tail(ps), sm, cons(np, acc))

# Pass 1 of entry preheader param renaming: allocate fresh names and build old -> new `sm` map.
# local
def xa_air_r17sp_pre_params_go(ps, vt, taken, sm, pacc, aacc):
    if (ps is None):
        return [xa_air_r17sp_pre_facts(reverse(pacc), sm, None), reverse(aacc), taken]
    else:
        p = head(ps)
        old = xa_air_v_param_name(p)
        nm = xa_air_opt_loop_fresh_blk("_r17ep_", "", xa_list_len(pacc), vt, taken)
        np = ([nm, nth(1, p), nth(2, p)] if (xa_list_len(p) >= 3) else [nm, nth(1, p)])
        return xa_air_r17sp_pre_params_go(tail(ps), vt, map_put(taken, nm, True), map_put(sm, old, [sym("var"), nm]), cons(np, pacc), cons([sym("var"), nm], aacc))

# Freshly rename block 0 params and their `len-of`/`len-lin` facts for the new entry preheader `_r17pre_`.
# local
def xa_air_r17sp_pre_params(ps, vt, taken, pacc, aacc):
    return xa_air_r17sp_pre_params_go(ps, vt, taken, {}, pacc, aacc)

# local
def xa_air_r17sp_find_pre_base(orig_ps, pre_ps, base: str) -> str:
    if (orig_ps is None):
        return base
    elif al_equal(xa_air_v_param_name(head(orig_ps)), base):
        return xa_air_v_param_name(head(pre_ps))
    else:
        return xa_air_r17sp_find_pre_base(tail(orig_ps), tail(pre_ps), base)

# Single round of R17-1 generalized loop-header (`hbid == 0` OR interior `hbid > 0`) region scalar promotion.
# local
def xa_air_r17sp_prom_one(fn, done_m):
    if (not al_truthy(xa_air_opt_loop_enabled_p(fn))):
        return cons(fn, done_m)
    else:
        blks = xa_air_fn_blocks(fn)
        nb = al_len(blks)
        if (nb < 3):
            return cons(fn, done_m)
        else:
            bi = xa_air_fn_blkidx(fn)
            vt = xa_air_fn_valtbl(fn)
            pri = xa_air_opt_blks_pri(blks, bi)
            preds_m = nth(0, pri)
            rpo = nth(1, pri)
            idom = nth(2, pri)
            if (not al_num_eq(xa_list_len(rpo), nb)):
                return cons(fn, done_m)
            else:
                def_m = nth(0, xa_air_r1_scan_blks(blks, 0, nb, {}, {}, {}, {}))
                nn0 = xa_air_r17sf_scan_nn(blks, 0, nb, bi, preds_m, def_m, xa_air_r17sf_param_nn(xa_air_fn_params(fn), {}))
                nn_m = xa_air_r17sf_scan_nn_joins(blks, 0, nb, bi, preds_m, def_m, idom, nn0)
                add_nn_m = xa_air_r20_add_nn_map(nn_m, def_m)
                hi_m = xa_air_r17sp_iv_hi_map(blks, 0, nb, bi, preds_m, def_m, idom, {})
                it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, {})
                hit = xa_air_r17sp_find_hdr(fn, blks, 0, nb, bi, preds_m, vt, nn_m, add_nn_m, hi_m, def_m, idom, it, done_m)
                if (hit is None):
                    return cons(fn, done_m)
                else:
                    hbid = nth(0, hit)
                    base = nth(1, hit)
                    off = nth(2, hit)
                    fset = nth(3, hit)
                    dkey = nth(4, hit)
                    hblk = al_vec_ref(blks, hbid)
                    hnm = str(xa_air_blk_name(hblk))
                    bpidx = xa_air_r17sp_find_pidx(xa_air_blk_params(hblk), base, 0)
                    pnr = xa_air_r17sp_pnames(map_keys(fset), vt, {}, bi)
                    pnm_m = head(pnr)
                    tk0 = tail(pnr)
                    rr = xa_air_r17sp_rw_blks(blks, 0, nb, bi, fset, hnm, base, bpidx, off, pnm_m, vt, tk0, {}, None, None)
                    sm0 = nth(1, rr)
                    n0 = al_len(sm0)
                    sm = (sm0 if al_num_eq(n0, 0) else xa_air_r2m_flatten(map_keys(sm0), sm0, al_wrap((n0 + 2)), {}))
                    if ((sm is None) or ((al_len(sm) > 0) and (not al_truthy(xa_air_r2u_facts_clean_p(fn, blks, sm))))):
                        return cons(fn, done_m)
                    elif (hbid > 0):
                        all_blks = xa_air_list_to_vec(xa_append_fast(nth(0, rr), nth(2, rr)))
                        b2 = (
                            all_blks
                            if al_num_eq(al_len(sm), 0)
                            else xa_air_opt_apply_subst_blks(all_blks, 0, al_len(all_blks), sm, None)
                        )
                        return cons(xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn, b2)), map_put(done_m, dkey, True))
                    else:
                        tk1 = nth(3, rr)
                        pre_nm = xa_air_opt_loop_fresh_blk("_r17pre_", "", 0, vt, tk1)
                        vinit = xa_air_opt_loop_fresh_blk("_r17iv_", "", 0, vt, map_put(tk1, pre_nm, True))
                        pp = xa_air_r17sp_pre_params(xa_air_fn_params(fn), vt, map_put(map_put(tk1, pre_nm, True), vinit, True), None, None)
                        pre_ps = nth(0, pp)
                        pre_args = nth(1, pp)
                        pre_base = xa_air_r17sp_find_pre_base(xa_air_fn_params(fn), pre_ps, base)
                        ld_init = xa_air_mk_inst(
                            [[vinit, "i32"]],
                            "l.load",
                            [[sym("imm-type"), "i32"], [sym("var"), pre_base], [sym("imm-i"), off]],
                            None,
                            None,
                            None
                        )
                        pre_blk = xa_air_mk_blk(
                            0,
                            pre_nm,
                            pre_ps,
                            xa_air_list_to_vec([ld_init]),
                            xa_air_mk_term(
                                "jump",
                                [[sym("blk-ref"), hnm, xa_append_fast(pre_args, [[sym("var"), vinit]])]],
                                None,
                                None
                            ),
                            None
                        )
                        all_blks = xa_air_list_to_vec(cons(pre_blk, xa_append_fast(nth(0, rr), nth(2, rr))))
                        b2 = (
                            all_blks
                            if al_num_eq(al_len(sm), 0)
                            else xa_air_opt_apply_subst_blks(all_blks, 0, al_len(all_blks), sm, None)
                        )
                        return cons(
                            xa_air_opt_l_cfg_dce(
                                xa_air_opt_rebuild_fn(
                                    xa_air_mk_fn(
                                        xa_air_fn_name(fn),
                                        pre_ps,
                                        xa_air_fn_rets(fn),
                                        xa_air_fn_effects(fn),
                                        xa_air_fn_caps(fn),
                                        b2,
                                        xa_air_fn_valtbl(fn),
                                        xa_air_fn_valord(fn),
                                        xa_air_fn_blkidx(fn),
                                        xa_air_fn_attrs(fn)
                                    ),
                                    b2
                                )
                            ),
                            map_put(done_m, dkey, True)
                        )

# local
def xa_air_r17sp_rounds(fn, done_m, rem: int):
    if (rem <= 0):
        return fn
    else:
        r = xa_air_r17sp_prom_one(fn, done_m)
        if al_eq(head(r), fn):
            return fn
        else:
            return xa_air_r17sp_rounds(head(r), tail(r), al_wrap((rem - 1)))

def xa_air_opt_r17_prom_entry_loop_fn(fn):
    return xa_air_r17sp_rounds(fn, {}, 6)

# Edge-specific `nn-m` enrichment along `p -> k` (sound for any `pc[k] >= 1` because callers intersect ALL preds!).
# local
def xa_air_r18lp_edge_nn(p: int, k: int, blks: list[Any], def_m, vt, nn_m, l1):
    pblk = al_vec_ref(blks, p)
    tm = xa_air_blk_term(pblk)
    knm = str(xa_air_blk_name(al_vec_ref(blks, k)))
    if ((tm is None) or (not al_equal(str(xa_air_term_op(tm)), "br"))):
        return nn_m
    else:
        tas = xa_air_term_args(tm)
        is_t = (
            al_bool((xa_list_len(tas) >= 3)) and
            (
                al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) and
                (
                    al_equal(str(xa_air_v_op_arg1(nth(1, tas))), knm) and
                    (
                        al_bool((not al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")))) or
                        al_bool((not al_equal(str(xa_air_v_op_arg1(nth(2, tas))), knm)))
                    )
                )
            )
        )
        pr = (xa_air_r3lp_br_ult_pair(nth(0, tas), def_m, vt) if al_truthy(is_t) else None)
        if (not (pr is None)):
            base = head(pr)
            nn1 = map_put(nn_m, xa_air_r3lp_pair_key(base, tail(pr)), True)
            ci = def_m.get(xa_air_v_op_arg1(nth(0, tas)))
            a0 = (nth(0, xa_air_inst_args(ci)) if (not (ci is None)) else None)
            ak = (
                xa_air_r6_r3lp_add_key(xa_air_v_op_arg1(a0), def_m)
                if ((not (a0 is None)) and al_eq(xa_air_v_op_tag(a0), sym("var")))
                else None
            )
            nn2 = (nn1 if (ak is None) else map_put(nn1, xa_air_r3lp_pair_key(base, ak), True))
            nn2b = (
                xa_air_r6_r3lp_add_mod8_hi(base, xa_air_v_op_arg1(a0), def_m, vt, nn2)
                if ((not (a0 is None)) and al_eq(xa_air_v_op_tag(a0), sym("var")))
                else nn2
            )
            ml = (0 if (a0 is None) else xa_air_r6_r3lp_ult_min_len(a0, def_m, vt))
            oml = nn2b.get(("ml:" + base))
            if ((ml > 0) and ((oml is None) or (ml > oml))):
                return map_put(nn2b, ("ml:" + base), ml)
            else:
                return nn2b
        elif (al_truthy(is_t) and al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var"))):
            ci = def_m.get(xa_air_v_op_arg1(nth(0, tas)))
            cas = (
                xa_air_inst_args(ci)
                if ((not (ci is None)) and al_equal(str(xa_air_inst_op(ci)), "l.ult"))
                else None
            )
            if (al_num_eq(xa_list_len(cas), 2) and
                al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i")) and
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, cas)))) and
                (xa_air_v_op_arg1(nth(1, cas)) > 0)):
                return xa_air_r3lp_nn_const_ult(nth(0, cas), xa_air_v_op_arg1(nth(1, cas)), def_m, vt, nn_m, l1)
            elif al_num_eq(xa_list_len(cas), 2):
                return xa_air_r6_r3lp_add_wg_ult(nth(0, cas), nth(1, cas), def_m, vt, nn_m)
            else:
                return nn_m
        else:
            return nn_m

# Intersect two `nn-m` maps soundly via unordered `map-fold` over the smaller map (zero `map-keys` sort):
# pointer-eq / exact equality for `t`/pair values, `min` for numeric `ml:`/`d:` bounds!
# local
def xa_air_r18lp_inter_maps(m1, m2):
    sw = al_bool((al_len(m1) > al_len(m2)))
    sm = (m2 if al_truthy(sw) else m1)
    bg = (m1 if al_truthy(sw) else m2)
    if al_num_eq(al_len(sm), 0):
        return {}
    else:
        return al_map_fold((lambda acc, k, v1: (
            lambda v2:
                (acc if (v2 is None) else (map_put(acc, k, v1) if (al_eq(v1, v2) or al_equal(v1, v2)) else (map_put(acc, k, (v1 if (v1 < v2) else v2)) if (al_truthy(xa_air_s3_fixnum_p(v1)) and al_truthy(xa_air_s3_fixnum_p(v2))) else acc)))
        )(bg.get(k))), {}, sm)

# local
def xa_air_r18lp_merge_preds(ps, b: int, blks: list[Any], def_m, vt, out_m, l1, cur):
    if (ps is None):
        return cur
    else:
        p = head(ps)
        po = out_m.get(p)
        if (po is None):
            return None
        else:
            em = xa_air_r18lp_edge_nn(p, b, blks, def_m, vt, po, l1)
            return xa_air_r18lp_merge_preds(tail(ps), b, blks, def_m, vt, out_m, l1, (em if (cur is None) else xa_air_r18lp_inter_maps(cur, em)))

# Extended header-safety check: when `allow-fbip-p` is true (ONLY for `lpres-m` length-preservation), also permits
# fixed-length `rt_fbip_*_vec_set`, read-only `rt_w1d_vec_writable`, and `l.tc.load` -- strictly rejecting resizing ops!
# local
def xa_air_r18lp_insts_safe_p(iv: list[Any], i: int, n: int, lp_m, vt, nn_m, l1, m8, allow_fbip_p) -> bool:
    if (i >= n):
        return True
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        if (al_equal(op, "call") or al_equal(op, "call.u")):
            if ((xa_list_len(as_) >= 2) and
                al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) and
                (str(xa_air_v_op_arg1(head(as_))) in lp_m)):
                return xa_air_r18lp_insts_safe_p(iv, al_wrap((i + 1)), n, lp_m, vt, nn_m, l1, m8, allow_fbip_p)
            else:
                return None
        elif (al_equal(op, "call.rt") and
            pairp(as_) and
            al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) and
            al_truthy((
                lambda sn:
                    al_or(
                        xa_be_x64_noreturn_rt_p(sn),
                        lambda: (
                            al_or(xa_air_r18al_fbip_set_rt_p(sn), lambda: al_equal(sn, "rt_w1d_vec_writable"))
                            if al_truthy(allow_fbip_p)
                            else None
                        )
                    )
            )(str(xa_air_v_op_arg1(head(as_)))))):
            return xa_air_r18lp_insts_safe_p(iv, al_wrap((i + 1)), n, lp_m, vt, nn_m, l1, m8, allow_fbip_p)
        elif (al_truthy(allow_fbip_p) and al_equal(op, "l.tc.load")):
            return xa_air_r18lp_insts_safe_p(iv, al_wrap((i + 1)), n, lp_m, vt, nn_m, l1, m8, allow_fbip_p)
        elif al_truthy(xa_air_r3lp_hdr_safe_op_p(op, as_, vt, nn_m, l1, m8)):
            return xa_air_r18lp_insts_safe_p(iv, al_wrap((i + 1)), n, lp_m, vt, nn_m, l1, m8, allow_fbip_p)
        else:
            return None

# local
def xa_air_r18lp_rpo_safe_p(rpo, blks: list[Any], nb: int, preds_m, idom, pc, def_m, lp_m, vt, l1, m8, allow_fbip_p, pvk_m0, out_m) -> bool:
    if (rpo is None):
        return True
    else:
        b = head(rpo)
        blk = al_vec_ref(blks, b)
        ps = preds_m.get(b)
        nn0 = (pvk_m0 if al_num_eq(b, 0) else ((
            lambda mg:
                (
                    mg
                    if (not (mg is None))
                    else (
                        lambda id:
                            (
                                lambda io:
                                    (pvk_m0 if (io is None) else io)
                            )((out_m.get(id) if ((not (id is None)) and (id >= 0)) else None))
                    )((al_vec_ref(idom, b) if vecp(idom) else idom.get(b)))
                )
        )(xa_air_r18lp_merge_preds(ps, b, blks, def_m, vt, out_m, l1, None)) if pairp(ps) else pvk_m0))
        nn1 = (
            xa_air_r3lp_nn_add_ps(
                xa_air_blk_params(blk),
                0,
                blks,
                ps,
                str(xa_air_blk_name(blk)),
                idom,
                pc,
                def_m,
                vt,
                nn0,
                l1
            )
            if (b > 0)
            else nn0
        )
        iv = xa_air_blk_insts(blk)
        if (not al_truthy(xa_air_r18lp_insts_safe_p(iv, 0, al_len(iv), lp_m, vt, nn1, l1, m8, allow_fbip_p))):
            return None
        else:
            return xa_air_r18lp_rpo_safe_p(tail(rpo), blks, nb, preds_m, idom, pc, def_m, lp_m, vt, l1, m8, allow_fbip_p, pvk_m0, map_put(out_m, b, nn1))

def xa_air_r18lp_hdr_safe_p_ex(fn, blks: list[Any], nb: int, lp_m, allow_fbip_p) -> bool:
    bi = xa_air_fn_blkidx(fn)
    vt = xa_air_fn_valtbl(fn)
    pri = xa_air_opt_blks_pri(blks, bi)
    preds_m = nth(0, pri)
    rpo = nth(1, pri)
    idom = nth(2, pri)
    if (not al_num_eq(xa_list_len(rpo), nb)):
        return None
    else:
        pc = xa_air_opt_l_dp_pred_counts(blks, 0, nb, bi, {})
        def_m = nth(0, xa_air_r1_scan_blks(blks, 0, nb, {}, {}, {}, {}))
        m8_m = xa_air_r6_r3lp_collect_m8(blks, nb, def_m, vt)
        pvk_m0 = map_put({}, "x00pvk", xa_air_r3lp_pvk_of(vt, None))
        return xa_air_r18lp_rpo_safe_p(rpo, blks, nb, preds_m, idom, pc, def_m, lp_m, vt, None, m8_m, allow_fbip_p, pvk_m0, {})

def xa_air_r18lp_hdr_safe_p(fn, blks: list[Any], nb: int, lp_m) -> bool:
    return xa_air_r18lp_hdr_safe_p_ex(fn, blks, nb, lp_m, None)

# Parallel Jacobi step for `xa-air-r18lp-collect` (monotone least fixed point; exact when `rem >= |fns|`).
# local
def xa_air_r18lp_check_one(t0):
    fn = nth(0, t0)
    ptw_m = nth(1, t0)
    bad_m = nth(2, t0)
    lp_m = nth(3, t0)
    nm = xa_air_fn_name(fn)
    at = xa_air_fn_attrs(fn)
    blks = xa_air_fn_blocks(fn)
    nb = al_len(blks)
    ps0 = (xa_air_blk_params(blks[0]) if (nb >= 1) else None)
    p0nm = (xa_air_v_param_name(head(ps0)) if pairp(ps0) else None)
    vis_ok = (
        (
            (
                True
                if (nm in ptw_m)
                else al_or(xa_air_v_has_attr_p(at, "mod-local"), lambda: xa_air_v_has_attr_p(at, "closed-world"))
            )
            if (not al_truthy(xa_air_v_has_attr_p(at, "ffi-export")))
            else None
        )
        if (not (nm in bad_m))
        else None
    )
    ok0 = (
        (
            (
                (xa_air_r18lp_hdr_safe_p(fn, blks, nb, lp_m) if (not (p0nm is None)) else None)
                if al_num_eq(xa_list_len(xa_air_fn_rets(fn)), 1)
                else None
            )
            if (not (nm in lp_m))
            else None
        )
        if al_truthy(vis_ok)
        else None
    )
    pm = (xa_air_r3lp_scan_blks(blks, 0, nb, xa_air_fn_blkidx(fn), {}) if al_truthy(ok0) else None)
    eqm = (
        xa_air_r3lp_eq_fix(blks, nb, lp_m, map_keys(pm), pm, map_put({}, p0nm, True), 8)
        if al_truthy(ok0)
        else None
    )
    p0_eds = (
        xa_air_uiv_in_edges(blks, 0, nb, str(xa_air_blk_name(blks[0])), 0, None)
        if al_truthy(ok0)
        else None
    )
    b0_ok = (True if (p0_eds is None) else xa_air_r3lp_eds_in_eqm_p(p0_eds, eqm))
    if (al_truthy(ok0) and
        al_truthy(b0_ok) and
        al_truthy(xa_air_r3lp_blks_ret0_p(blks, 0, nb, nm, lp_m, eqm))):
        return nm
    else:
        return None

# local
def xa_air_r18lp_collect_mk(fns, ptw_m, bad_m, lp_m, acc):
    if (fns is None):
        return xa_air_list_to_vec(reverse(acc))
    else:
        return xa_air_r18lp_collect_mk(tail(fns), ptw_m, bad_m, lp_m, cons([head(fns), ptw_m, bad_m, lp_m], acc))

# local
def xa_air_r18lp_collect_unp(v: list[Any], i: int, n: int, lp_m, chg):
    if (i >= n):
        return cons(lp_m, chg)
    else:
        nm = al_vec_ref(v, i)
        return xa_air_r18lp_collect_unp(v, al_wrap((i + 1)), n, (lp_m if (nm is None) else map_put(lp_m, nm, True)), (chg if al_truthy(chg) else al_bool((not (nm is None)))))

# local
def xa_air_r18lp_collect_step(fns, ptw_m, bad_m, lp_m, chg):
    if ((chg is None) and (xa_list_len(fns) >= 8)):
        rv = pmap_vec(xa_air_r18lp_check_one, xa_air_r18lp_collect_mk(fns, ptw_m, bad_m, lp_m, None))
        return xa_air_r18lp_collect_unp(rv, 0, al_len(rv), lp_m, None)
    elif (fns is None):
        return cons(lp_m, chg)
    else:
        nm = xa_air_r18lp_check_one([head(fns), ptw_m, bad_m, lp_m])
        return xa_air_r18lp_collect_step(tail(fns), ptw_m, bad_m, (lp_m if (nm is None) else map_put(lp_m, nm, True)), (chg if al_truthy(chg) else al_bool((not (nm is None)))))

def xa_air_r18lp_collect(fns, ptw_m, bad_m, lp_m, rem: int):
    if (rem <= 0):
        return lp_m
    else:
        r = xa_air_r18lp_collect_step(fns, ptw_m, bad_m, lp_m, None)
        if al_truthy(tail(r)):
            return xa_air_r18lp_collect(fns, ptw_m, bad_m, head(r), al_wrap((rem - 1)))
        else:
            return head(r)

# local
def xa_air_r18al_eqm(fn, blks: list[Any], nb: int, lp_m):
    ps = xa_air_fn_params(fn)
    if ((nb < 1) or (ps is None) or (not al_truthy(xa_air_r18lp_hdr_safe_p(fn, blks, nb, lp_m)))):
        return {}
    else:
        p0nm = xa_air_v_param_name(head(ps))
        pm = xa_air_r3lp_scan_blks(blks, 0, nb, xa_air_fn_blkidx(fn), {})
        return xa_air_r3lp_eq_fix(blks, nb, lp_m, map_keys(pm), pm, map_put({}, p0nm, True), 8)

# local
def xa_air_r18al_scan_call(caller: str, eqm, p0lv: int, hdr_ok, as_, vt, acc_m):
    if ((as_ is None) or
        (not al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym"))) or
        (tail(as_) is None)):
        return acc_m
    else:
        cnm = str(xa_air_v_op_arg1(head(as_)))
        a0 = nth(1, as_)
        if (al_truthy(hdr_ok) and
            al_equal(cnm, caller) and
            al_eq(xa_air_v_op_tag(a0), sym("var")) and
            (xa_air_v_op_arg1(a0) in eqm)):
            return acc_m
        else:
            anm = (xa_air_v_op_arg1(a0) if al_eq(xa_air_v_op_tag(a0), sym("var")) else "")
            lv0 = (
                xa_air_r9al_len_val(xa_air_v_val_facts(anm, vt))
                if (al_truthy(hdr_ok) and (al_len(anm) > 0))
                else -1
            )
            lv = (lv0 if (lv0 >= 0) else (p0lv if (al_truthy(hdr_ok) and (p0lv >= 0) and (anm in eqm)) else -1))
            return xa_air_r9al_merge(acc_m, cnm, lv)

# local
def xa_air_r18al_scan_iv(iv: list[Any], i: int, n: int, caller: str, eqm, p0lv: int, hdr_ok, vt, acc_m):
    if (i >= n):
        return acc_m
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        return xa_air_r18al_scan_iv(iv, al_wrap((i + 1)), n, caller, eqm, p0lv, hdr_ok, vt, (
            xa_air_r18al_scan_call(caller, eqm, p0lv, hdr_ok, xa_air_inst_args(ins), vt, acc_m)
            if (al_equal(op, "call") or al_equal(op, "call.u"))
            else acc_m
        ))

# local
def xa_air_r18al_scan_blks(blks: list[Any], b: int, nb: int, caller: str, eqm, p0lv: int, hdr_ok, vt, acc_m):
    if (b >= nb):
        return acc_m
    else:
        blk = al_vec_ref(blks, b)
        iv = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        top = ("" if (tm is None) else str(xa_air_term_op(tm)))
        m1 = xa_air_r18al_scan_iv(iv, 0, al_len(iv), caller, eqm, p0lv, hdr_ok, vt, acc_m)
        m2 = (
            xa_air_r18al_scan_call(caller, eqm, p0lv, hdr_ok, xa_air_term_args(tm), vt, m1)
            if (al_equal(top, "tailcall") or al_equal(top, "tailcall.u"))
            else m1
        )
        return xa_air_r18al_scan_blks(blks, al_wrap((b + 1)), nb, caller, eqm, p0lv, hdr_ok, vt, m2)

# True when runtime helper `sn` is a fixed-length typed-vector element mutator (`rt_fbip_*_vec_set`):
# always returns a typed vector of the EXACT same runtime length and kind as its arg 0 (never resizes!).
# local
def xa_air_r18al_fbip_set_rt_p(sn: str) -> bool:
    return (
        al_equal(sn, "rt_fbip_i32_vec_set") or
        (
            al_equal(sn, "rt_fbip_i64_vec_set") or
            (
                al_equal(sn, "rt_fbip_f64_vec_set") or
                (al_equal(sn, "rt_fbip_f32_vec_set") or al_equal(sn, "rt_fbip_u8_vec_set"))
            )
        )
    )

# Extend `eqm` (vars proven same runtime length as `p0nm`) through `lp-m` calls, `rt_fbip_*_vec_set` calls,
# `l.select`, and non-entry merge block params (used ONLY for `(len-is N)` call-argument propagation, never
# to relax header-safety `xa-air-r18lp-hdr-safe-p`!).
# local
def xa_air_r18al_leq_iv(iv: list[Any], i: int, n: int, lpres_m, eqm, chg):
    if (i >= n):
        return cons(eqm, chg)
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        ds = xa_air_inst_dsts(ins)
        dnm = (xa_air_v_dst_name(head(ds)) if (pairp(ds) and (tail(ds) is None)) else None)
        hit = (
            (
                (True if ((al_equal(op, "call") or al_equal(op, "call.u")) and
                    (xa_list_len(as_) >= 2) and
                    al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) and
                    (str(xa_air_v_op_arg1(head(as_))) in lpres_m) and
                    al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
                    (xa_air_v_op_arg1(nth(1, as_)) in eqm)) else (True if (al_equal(op, "call.rt") and
                    (xa_list_len(as_) >= 2) and
                    al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) and
                    al_truthy(xa_air_r18al_fbip_set_rt_p(str(xa_air_v_op_arg1(head(as_))))) and
                    al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
                    (xa_air_v_op_arg1(nth(1, as_)) in eqm)) else (True if (al_equal(op, "l.select") and
                    al_num_eq(xa_list_len(as_), 3) and
                    al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
                    (xa_air_v_op_arg1(nth(1, as_)) in eqm) and
                    al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")) and
                    (xa_air_v_op_arg1(nth(2, as_)) in eqm)) else None)))
                if (not (dnm in eqm))
                else None
            )
            if (not (dnm is None))
            else None
        )
        return xa_air_r18al_leq_iv(iv, al_wrap((i + 1)), n, lpres_m, (map_put(eqm, dnm, True) if al_truthy(hit) else eqm), (chg if al_truthy(chg) else hit))

# local
def xa_air_r18al_leq_blks(blks: list[Any], b: int, nb: int, lpres_m, eqm, chg):
    if (b >= nb):
        return cons(eqm, chg)
    else:
        iv = xa_air_blk_insts(al_vec_ref(blks, b))
        r = xa_air_r18al_leq_iv(iv, 0, al_len(iv), lpres_m, eqm, chg)
        return xa_air_r18al_leq_blks(blks, al_wrap((b + 1)), nb, lpres_m, head(r), tail(r))

# local
def xa_air_r18al_pnames(ps, m):
    if (ps is None):
        return m
    else:
        return xa_air_r18al_pnames(tail(ps), map_put(m, xa_air_v_param_name(head(ps)), True))

# Propagate `eqm` ONLY across NON-ENTRY merge block params (`(not (has b0-ps k))`): entry-block params receive
# external caller arguments not represented in `pm` and must NEVER be equated to `p0nm` via backedges alone!
# local
def xa_air_r18al_leq_phis(pks, pm, b0_ps, eqm, chg):
    if (pks is None):
        return cons(eqm, chg)
    else:
        k = head(pks)
        eds = pm.get(k)
        ok = (
            ((xa_air_r18al_eds_ok_p(eds, k, eqm) if pairp(eds) else None) if (not (k in eqm)) else None)
            if (not (k in b0_ps))
            else None
        )
        return xa_air_r18al_leq_phis(tail(pks), pm, b0_ps, (map_put(eqm, k, True) if al_truthy(ok) else eqm), (chg if al_truthy(chg) else ok))

# local
def xa_air_r18al_eds_ok_p(eds, self: str, eqm) -> bool:
    if (eds is None):
        return True
    elif (al_eq(xa_air_v_op_tag(head(eds)), sym("var")) and
        al_truthy((lambda vn: (al_equal(vn, self) or al_bool((vn in eqm))))(xa_air_v_op_arg1(head(eds))))):
        return xa_air_r18al_eds_ok_p(tail(eds), self, eqm)
    else:
        return None

# local
def xa_air_r18al_leq_fix(blks: list[Any], nb: int, lpres_m, pks, pm, b0_ps, eqm, rem: int):
    if (rem <= 0):
        return eqm
    else:
        r1 = xa_air_r18al_leq_blks(blks, 0, nb, lpres_m, eqm, None)
        r2 = xa_air_r18al_leq_phis(pks, pm, b0_ps, head(r1), tail(r1))
        if al_truthy(tail(r2)):
            return xa_air_r18al_leq_fix(blks, nb, lpres_m, pks, pm, b0_ps, head(r2), al_wrap((rem - 1)))
        else:
            return head(r2)

# Parallel Jacobi step for `xa-air-r18al-lpres-collect` (monotone least fixed point; exact when `rem >= |fns|`).
# local
def xa_air_r18al_lpres_one(t0):
    fn = nth(0, t0)
    ptw_m = nth(1, t0)
    bad_m = nth(2, t0)
    lpres_m = nth(3, t0)
    nm = str(xa_air_fn_name(fn))
    at = xa_air_fn_attrs(fn)
    blks = xa_air_fn_blocks(fn)
    nb = al_len(blks)
    ps0 = (xa_air_blk_params(blks[0]) if (nb >= 1) else None)
    p0nm = (xa_air_v_param_name(head(ps0)) if pairp(ps0) else None)
    vis_ok = (
        (
            (
                True
                if (nm in ptw_m)
                else al_or(xa_air_v_has_attr_p(at, "mod-local"), lambda: xa_air_v_has_attr_p(at, "closed-world"))
            )
            if (not al_truthy(xa_air_v_has_attr_p(at, "ffi-export")))
            else None
        )
        if (not (nm in bad_m))
        else None
    )
    ok0 = (
        (
            (
                (xa_air_r18lp_hdr_safe_p_ex(fn, blks, nb, lpres_m, True) if (not (p0nm is None)) else None)
                if al_num_eq(xa_list_len(xa_air_fn_rets(fn)), 1)
                else None
            )
            if (not (nm in lpres_m))
            else None
        )
        if al_truthy(vis_ok)
        else None
    )
    pm = (xa_air_r3lp_scan_blks(blks, 0, nb, xa_air_fn_blkidx(fn), {}) if al_truthy(ok0) else None)
    eqm = (
        xa_air_r18al_leq_fix(blks, nb, lpres_m, map_keys(pm), pm, xa_air_r18al_pnames(ps0, {}), map_put({}, p0nm, True), 8)
        if al_truthy(ok0)
        else None
    )
    p0_eds = (
        xa_air_uiv_in_edges(blks, 0, nb, str(xa_air_blk_name(blks[0])), 0, None)
        if al_truthy(ok0)
        else None
    )
    b0_ok = (True if (p0_eds is None) else xa_air_r3lp_eds_in_eqm_p(p0_eds, eqm))
    if (al_truthy(ok0) and
        al_truthy(b0_ok) and
        al_truthy(xa_air_r3lp_blks_ret0_p(blks, 0, nb, nm, lpres_m, eqm))):
        return nm
    else:
        return None

# local
def xa_air_r18al_lpres_step(fns, ptw_m, bad_m, lpres_m, chg):
    if ((chg is None) and (xa_list_len(fns) >= 8)):
        rv = pmap_vec(xa_air_r18al_lpres_one, xa_air_r18lp_collect_mk(fns, ptw_m, bad_m, lpres_m, None))
        return xa_air_r18lp_collect_unp(rv, 0, al_len(rv), lpres_m, None)
    elif (fns is None):
        return cons(lpres_m, chg)
    else:
        nm = xa_air_r18al_lpres_one([head(fns), ptw_m, bad_m, lpres_m])
        return xa_air_r18al_lpres_step(tail(fns), ptw_m, bad_m, (lpres_m if (nm is None) else map_put(lpres_m, nm, True)), (chg if al_truthy(chg) else al_bool((not (nm is None)))))

# local
def xa_air_r18al_lpres_collect(fns, ptw_m, bad_m, lpres_m, rem: int):
    if (rem <= 0):
        return lpres_m
    else:
        r = xa_air_r18al_lpres_step(fns, ptw_m, bad_m, lpres_m, None)
        if al_truthy(tail(r)):
            return xa_air_r18al_lpres_collect(fns, ptw_m, bad_m, head(r), al_wrap((rem - 1)))
        else:
            return head(r)

# local
def xa_air_r18al_scan_fns(fns, lpres_m, dead_m, acc_m):
    if (fns is None):
        return acc_m
    else:
        fn = head(fns)
        nm = str(xa_air_fn_name(fn))
        if (nm in dead_m):
            return xa_air_r18al_scan_fns(tail(fns), lpres_m, dead_m, acc_m)
        else:
            ps = xa_air_fn_params(fn)
            blks = xa_air_fn_blocks(fn)
            nb = al_len(blks)
            p0lv = (xa_air_r9al_len_val(xa_air_v_param_facts(head(ps))) if pairp(ps) else -1)
            hdr_ok = (
                (xa_air_r18lp_hdr_safe_p_ex(fn, blks, nb, lpres_m, True) if (nb >= 1) else None)
                if pairp(ps)
                else None
            )
            eqm = (
                (
                    lambda p0nm:
                        (
                            lambda b0_ps:
                                (
                                    lambda pm:
                                        xa_air_r18al_leq_fix(blks, nb, lpres_m, map_keys(pm), pm, b0_ps, map_put({}, p0nm, True), 8)
                                )(xa_air_r3lp_scan_blks(blks, 0, nb, xa_air_fn_blkidx(fn), {}))
                        )(xa_air_r18al_pnames(xa_air_blk_params(blks[0]), {}))
                )(xa_air_v_param_name(head(ps)))
                if al_truthy(hdr_ok)
                else {}
            )
            return xa_air_r18al_scan_fns(tail(fns), lpres_m, dead_m, xa_air_r18al_scan_blks(blks, 0, nb, nm, eqm, (p0lv if al_truthy(hdr_ok) else -1), hdr_ok, xa_air_fn_valtbl(fn), acc_m))

# Collect SSA variable names referenced as operand 0 of `h.refine` in `iv` (cannot be deleted via imm substitution).
# local
def xa_air_r18_href_iv(iv: list[Any], i: int, n: int, m):
    if (i >= n):
        return m
    else:
        ins = al_vec_ref(iv, i)
        as_ = xa_air_inst_args(ins)
        m1 = (
            map_put(m, xa_air_v_op_arg1(head(as_)), True)
            if (al_equal(str(xa_air_inst_op(ins)), "h.refine") and
                pairp(as_) and
                al_eq(xa_air_v_op_tag(head(as_)), sym("var")))
            else m
        )
        return xa_air_r18_href_iv(iv, al_wrap((i + 1)), n, m1)

# Collect SSA variable names referenced as operand 0 of `h.refine` across `blks`.
# local
def xa_air_r18_href_blks(blks: list[Any], b: int, nb: int, m):
    if (b >= nb):
        return m
    else:
        iv = xa_air_blk_insts(al_vec_ref(blks, b))
        return xa_air_r18_href_blks(blks, al_wrap((b + 1)), nb, xa_air_r18_href_iv(iv, 0, al_len(iv), m))

# Fold `(l.load (type i64) v (i 3))` -> `(i lv)` across all `v` in `eqm` (safe under `xa-air-r18lp-hdr-safe-p`).
# local
def xa_air_r18al_fold_iv(iv: list[Any], i: int, n: int, eqm, href_m, lv: int, sub_m, acc, chg):
    if (i >= n):
        return [(xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else iv), sub_m, chg]
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        ds = xa_air_inst_dsts(ins)
        if (al_equal(op, "l.load") and
            al_num_eq(xa_list_len(as_), 3) and
            (xa_air_inst_attrs(ins) is None) and
            (xa_air_inst_facts(ins) is None) and
            pairp(ds) and
            (tail(ds) is None) and
            (not (xa_air_v_dst_name(head(ds)) in href_m)) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
            al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "i64") and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            (xa_air_v_op_arg1(nth(1, as_)) in eqm) and
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(2, as_)), 3)):
            return xa_air_r18al_fold_iv(iv, al_wrap((i + 1)), n, eqm, href_m, lv, map_put(sub_m, xa_air_v_dst_name(head(ds)), [sym("imm-i"), lv]), acc, True)
        else:
            return xa_air_r18al_fold_iv(iv, al_wrap((i + 1)), n, eqm, href_m, lv, sub_m, cons(ins, acc), chg)

# local
def xa_air_r18al_fold_blks(blks: list[Any], b: int, nb: int, eqm, href_m, lv: int, sub_m, acc, chg):
    if (b >= nb):
        if (not al_truthy(chg)):
            return blks
        else:
            bv = xa_air_list_to_vec(reverse(acc))
            return xa_air_opt_apply_subst_blks(bv, 0, nb, sub_m, None)
    else:
        blk = al_vec_ref(blks, b)
        iv = xa_air_blk_insts(blk)
        r = xa_air_r18al_fold_iv(iv, 0, al_len(iv), eqm, href_m, lv, sub_m, None, None)
        nbk = (
            xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                nth(0, r),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            )
            if al_truthy(nth(2, r))
            else blk
        )
        return xa_air_r18al_fold_blks(blks, al_wrap((b + 1)), nb, eqm, href_m, lv, nth(1, r), cons(nbk, acc), (chg if al_truthy(chg) else nth(2, r)))

# local
def xa_air_r18al_apply_fn(fn, lv: int, lp_m):
    blks = xa_air_fn_blocks(fn)
    nb = al_len(blks)
    ps = xa_air_fn_params(fn)
    if ((nb < 1) or (ps is None)):
        return fn
    else:
        p0 = head(ps)
        p0fs = xa_air_v_param_facts(p0)
        b0 = blks[0]
        b0ps = xa_air_blk_params(b0)
        if ((b0ps is None) or (not al_equal(xa_air_v_param_name(head(b0ps)), xa_air_v_param_name(p0)))):
            return fn
        else:
            it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, {})
            b0nm = str(xa_air_blk_name(b0))
            p0nm = xa_air_v_param_name(p0)
            p0_eds = xa_air_uiv_in_edges(blks, 0, nb, b0nm, 0, None)
            has_be = pairp(p0_eds)
            eqm = xa_air_r18al_eqm(fn, blks, nb, lp_m)
            be_ok = (
                True
                if (not al_truthy(has_be))
                else al_or(
                    xa_air_r5ua_param_alias_of(blks, 0, nb, b0nm, 0, p0nm, p0nm),
                    lambda: (xa_air_r3lp_eds_in_eqm_p(p0_eds, eqm) if (al_len(eqm) > 0) else None)
                )
            )
            if ((b0nm in it) or (not al_truthy(be_ok))):
                return fn
            else:
                lf = ["len-is", lv]
                np0 = [p0nm, xa_air_v_param_type(p0), cons(lf, p0fs)]
                nps = cons(np0, tail(ps))
                nb0p0 = [p0nm, xa_air_v_param_type(head(b0ps)), cons(lf, xa_air_v_param_facts(head(b0ps)))]
                nb0 = xa_air_mk_blk(
                    0,
                    b0nm,
                    cons(nb0p0, tail(b0ps)),
                    xa_air_blk_insts(b0),
                    xa_air_blk_term(b0),
                    xa_air_blk_attrs(b0)
                )
                nblks0 = xa_air_r2_apply_edits(blks, 0, nb, map_put({}, 0, nb0), None)
                nblks = (
                    xa_air_r18al_fold_blks(nblks0, 0, nb, eqm, xa_air_r18_href_blks(nblks0, 0, nb, {}), lv, {}, None, None)
                    if (al_len(eqm) > 0)
                    else nblks0
                )
                nf0 = xa_air_mk_fn(
                    xa_air_fn_name(fn),
                    nps,
                    xa_air_fn_rets(fn),
                    xa_air_fn_effects(fn),
                    xa_air_fn_caps(fn),
                    nblks,
                    {},
                    None,
                    {},
                    xa_air_fn_attrs(fn)
                )
                nf1 = xa_air_opt_rebuild_fn(nf0, nblks)
                if al_truthy(xa_air_ptw_cold_wrap_p(nf1)):
                    return nf1
                else:
                    return xa_air_opt_r17_post_mod_fn(xa_air_opt_l_cfg_dce(xa_air_opt_r5_stride_bce_fn(xa_air_opt_l_fn_core(xa_air_opt_r6_vec_len_opt_fn_ex(nf1, lp_m)))))

# local
def xa_air_r18al_map_fns(fns, pwf_m, lp_m, esc_m, len_m, acc, chg):
    if (fns is None):
        return cons((reverse(acc) if al_truthy(chg) else fns), chg)
    else:
        fn = head(fns)
        nm = str(xa_air_fn_name(fn))
        lv = len_m.get(nm)
        ps = xa_air_fn_params(fn)
        ok = (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            lambda pfs:
                                                (al_bool((xa_air_r9al_len_val(pfs) < 0)) and al_bool((not (xa_air_r6m_kind_fact(pfs) is None))))
                                        )(xa_air_v_param_facts(head(ps)))
                                        if al_equal(str(xa_air_v_param_type(head(ps))), "val")
                                        else None
                                    )
                                    if pairp(ps)
                                    else None
                                )
                                if al_truthy(xa_air_r9al_vis_ok_p(xa_air_fn_attrs(fn), pwf_m, nm))
                                else None
                            )
                            if al_truthy(xa_air_opt_loop_enabled_p(fn))
                            else None
                        )
                        if (not al_equal(nm, "main"))
                        else None
                    )
                    if (not (nm in esc_m))
                    else None
                )
                if (lv >= 0)
                else None
            )
            if (not (lv is None))
            else None
        )
        nfn = (xa_air_r18al_apply_fn(fn, lv, lp_m) if al_truthy(ok) else fn)
        return xa_air_r18al_map_fns(tail(fns), pwf_m, lp_m, esc_m, len_m, cons(nfn, acc), (chg if al_truthy(chg) else al_bool((not al_eq(nfn, fn)))))

# local
def xa_air_r18al_rounds(fns, pwf_m, lp_m, lpres_m, esc_m, dead_m, rem: int):
    if (rem <= 0):
        return fns
    else:
        len_m = xa_air_r18al_scan_fns(fns, lpres_m, dead_m, {})
        if al_num_eq(al_len(len_m), 0):
            return fns
        else:
            r = xa_air_r18al_map_fns(fns, pwf_m, lp_m, esc_m, len_m, None, None)
            if (not al_truthy(tail(r))):
                return fns
            else:
                return xa_air_r18al_rounds(head(r), pwf_m, lp_m, lpres_m, esc_m, dead_m, al_wrap((rem - 1)))

def xa_air_opt_r18_prop_arg_len_fns_data(fns, ptw_m, lp_m, dead_m, mod_data):
    dref = ({} if (mod_data is None) else xa_air_ipa2_scan_data(mod_data, {}))
    esc_m = xa_air_r9al_esc_fns(fns, dref)
    bad_m = tail(xa_air_r3lp_scan_c_fns(fns, {}, dref))
    lpres_m = xa_air_r18al_lpres_collect(fns, ptw_m, bad_m, lp_m, xa_list_len(fns))
    dead2 = xa_air_r9al_dead_priv(fns, ptw_m, xa_air_r7m_ref_fns(fns, dref), dead_m)
    return xa_air_r18al_rounds(fns, ptw_m, lp_m, lpres_m, esc_m, dead2, 6)

# Post-R10 interprocedural `(len-is N)` pass: re-runs `xa-air-r18lp-collect` + `xa-air-opt-r18-prop-arg-len-fns-data`
# after `r10-thread-hot-ult` & `r13-scale-guard` simplify bounds guards, unlocking `(len-is N)` across mutually calling
# header-safe `__pwf` functions and their PTW wrappers!
def xa_air_opt_r18_post_r10_len_data(fns, mod_data):
    dref = ({} if (mod_data is None) else xa_air_ipa2_scan_data(mod_data, {}))
    ptw_m = xa_air_r3_ptw_twins_map(fns)
    bad0 = tail(xa_air_r3lp_scan_c_fns(fns, {}, dref))
    lp_m = xa_air_r18lp_collect(fns, ptw_m, bad0, {}, xa_list_len(fns))
    dead_m = xa_air_r7m_dead_ptw_map_data(fns, ptw_m, mod_data)
    return xa_air_opt_r18_prop_arg_len_fns_data(fns, ptw_m, lp_m, dead_m, mod_data)

# local
def xa_air_r18rf_op_rng(op, rm):
    if al_eq(xa_air_v_op_tag(op), sym("imm-i")):
        k = xa_air_v_op_arg1(op)
        if al_truthy(xa_air_s3_fixnum_p(k)):
            return cons(k, k)
        else:
            return None
    elif al_eq(xa_air_v_op_tag(op), sym("var")):
        return rm.get(xa_air_v_op_arg1(op))
    else:
        return None

# local
def xa_air_r18rf_range_fact(fs):
    if (fs is None):
        return None
    elif (pairp(head(fs)) and
        al_equal(str(head(head(fs))), "range") and
        al_num_eq(xa_list_len(head(fs)), 3) and
        al_truthy(xa_air_s3_fixnum_p(nth(1, head(fs)))) and
        al_truthy(xa_air_s3_fixnum_p(nth(2, head(fs)))) and
        (nth(1, head(fs)) <= nth(2, head(fs)))):
        return cons(nth(1, head(fs)), nth(2, head(fs)))
    else:
        return xa_air_r18rf_range_fact(tail(fs))

# local
def xa_air_r18rf_seed_params(ps, rm):
    if (ps is None):
        return rm
    else:
        p = head(ps)
        pnm = xa_air_v_param_name(p)
        pty = str(xa_air_v_param_type(p))
        r = (xa_air_r18rf_range_fact(xa_air_v_param_facts(p)) if al_equal(pty, "i64") else None)
        return xa_air_r18rf_seed_params(tail(ps), (map_put(rm, pnm, r) if pairp(r) else rm))

# Recognize exact non-negative Granlund-Montgomery signed remainder `x - q * d` (`2 <= d <= 65536`, non-pow2):
# verifies `(M, s) == (xa-air-opt-sdiv-magic d)` and `0 <= lo(x) <= hi(x) <= 2^50` -> exact range `[0, d - 1]`.
# local
def xa_air_r18rf_srem_d(xnm: str, qdnm: str, def_m, rm) -> int:
    xr = rm.get(xnm)
    qdi = def_m.get(qdnm)
    if ((xr is None) or
        (head(xr) < 0) or
        (tail(xr) > 1125899906842624) or
        (qdi is None) or
        (not al_equal(str(xa_air_inst_op(qdi)), "l.mul"))):
        return -1
    else:
        qas = xa_air_inst_args(qdi)
        if (not (al_num_eq(xa_list_len(qas), 2) and
            al_eq(xa_air_v_op_tag(nth(0, qas)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, qas)), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, qas)))))):
            return -1
        else:
            d = xa_air_v_op_arg1(nth(1, qas))
            qnm = xa_air_v_op_arg1(nth(0, qas))
            if ((d < 2) or (d > 65536) or (xa_air_opt_u64_pow2_exp(d) >= 1)):
                return -1
            else:
                mg = xa_air_opt_sdiv_magic(d)
                s = head(mg)
                ms = xa_air_opt_i64_wrap(tail(mg))
                qi = def_m.get(qnm)
                v1nm = (qnm if al_num_eq(s, 0) else (xa_air_v_op_arg1(nth(0, xa_air_inst_args(qi))) if ((not (qi is None)) and
                    al_equal(str(xa_air_inst_op(qi)), "l.sar") and
                    al_num_eq(xa_list_len(xa_air_inst_args(qi)), 2) and
                    al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(qi))), sym("var")) and
                    al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(qi))), sym("imm-i")) and
                    al_equal(xa_air_v_op_arg1(nth(1, xa_air_inst_args(qi))), s)) else None))
                v1i = (None if (v1nm is None) else def_m.get(v1nm))
                v0nm = (None if (v1nm is None) else (v1nm if (ms >= 0) else (xa_air_v_op_arg1(nth(0, xa_air_inst_args(v1i))) if ((not (v1i is None)) and
                    al_equal(str(xa_air_inst_op(v1i)), "l.add") and
                    al_num_eq(xa_list_len(xa_air_inst_args(v1i)), 2) and
                    al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(v1i))), sym("var")) and
                    al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(v1i))), sym("var")) and
                    al_equal(xa_air_v_op_arg1(nth(1, xa_air_inst_args(v1i))), xnm)) else None)))
                v0i = (None if (v0nm is None) else def_m.get(v0nm))
                if ((not (v0i is None)) and
                    al_equal(str(xa_air_inst_op(v0i)), "l.mulh") and
                    al_num_eq(xa_list_len(xa_air_inst_args(v0i)), 2) and
                    al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(v0i))), sym("var")) and
                    al_equal(xa_air_v_op_arg1(nth(0, xa_air_inst_args(v0i))), xnm) and
                    al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(v0i))), sym("imm-i")) and
                    al_equal(xa_air_v_op_arg1(nth(1, xa_air_inst_args(v0i))), ms)):
                    return d
                else:
                    return -1

# local
def xa_air_r18rf_inst_rng(op: str, as_, vt, def_m, rm):
    if (al_equal(op, "l.and") and
        al_num_eq(xa_list_len(as_), 2) and
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))) and
        (xa_air_v_op_arg1(nth(1, as_)) >= 0)):
        return cons(0, xa_air_v_op_arg1(nth(1, as_)))
    elif (al_equal(op, "l.sar") and
        al_num_eq(xa_list_len(as_), 2) and
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))):
        r0 = xa_air_r18rf_op_rng(nth(0, as_), rm)
        s = xa_air_v_op_arg1(nth(1, as_))
        if (pairp(r0) and (s >= 0) and (s <= 63)):
            return cons((head(r0) >> (s & 63)), (tail(r0) >> (s & 63)))
        else:
            return None
    elif (al_equal(op, "l.shl") and
        al_num_eq(xa_list_len(as_), 2) and
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))):
        r0 = xa_air_r18rf_op_rng(nth(0, as_), rm)
        s = xa_air_v_op_arg1(nth(1, as_))
        if (pairp(r0) and
            (s >= 0) and
            (s <= 3) and
            (head(r0) >= -144115188075855872) and
            (tail(r0) <= 144115188075855871)):
            return cons(al_wrap((head(r0) << (s & 63))), al_wrap((tail(r0) << (s & 63))))
        else:
            return None
    elif (al_equal(op, "l.add") and al_num_eq(xa_list_len(as_), 2)):
        r0 = xa_air_r18rf_op_rng(nth(0, as_), rm)
        r1 = xa_air_r18rf_op_rng(nth(1, as_), rm)
        if (pairp(r0) and
            pairp(r1) and
            (head(r0) >= -288230376151711744) and
            (tail(r0) <= 288230376151711743) and
            (head(r1) >= -288230376151711744) and
            (tail(r1) <= 288230376151711743)):
            return cons(al_wrap((head(r0) + head(r1))), al_wrap((tail(r0) + tail(r1))))
        else:
            return None
    elif (al_equal(op, "l.sub") and al_num_eq(xa_list_len(as_), 2)):
        d = (
            xa_air_r18rf_srem_d(xa_air_v_op_arg1(nth(0, as_)), xa_air_v_op_arg1(nth(1, as_)), def_m, rm)
            if (al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")))
            else -1
        )
        if (d > 0):
            return cons(0, al_wrap((d - 1)))
        else:
            r0 = xa_air_r18rf_op_rng(nth(0, as_), rm)
            r1 = xa_air_r18rf_op_rng(nth(1, as_), rm)
            if (pairp(r0) and
                pairp(r1) and
                (head(r0) >= -288230376151711744) and
                (tail(r0) <= 288230376151711743) and
                (head(r1) >= -288230376151711744) and
                (tail(r1) <= 288230376151711743)):
                return cons(al_wrap((head(r0) - tail(r1))), al_wrap((tail(r0) - head(r1))))
            else:
                return None
    elif (al_equal(op, "l.sext") and
        al_num_eq(xa_list_len(as_), 2) and
        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
        al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "i64") and
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
        al_equal(str(xa_air_v_op_type(nth(1, as_), vt)), "i32")):
        return cons(-2147483648, 2147483647)
    elif (al_equal(op, "l.zext") and
        al_num_eq(xa_list_len(as_), 2) and
        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
        al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "i64") and
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
        al_equal(str(xa_air_v_op_type(nth(1, as_), vt)), "i32")):
        return cons(0, 4294967295)
    else:
        return None

# local
def xa_air_r18rf_fold_iv(iv: list[Any], i: int, n: int, vt, def_m, href_m, rm, sub_m, acc, chg):
    if (i >= n):
        return [(xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else iv), rm, sub_m, chg]
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        ds = xa_air_inst_dsts(ins)
        one_d = (
            pairp(ds) and
            (
                al_bool((tail(ds) is None)) and
                (al_bool((xa_air_inst_attrs(ins) is None)) and al_bool((xa_air_inst_facts(ins) is None)))
            )
        )
        dnm = (xa_air_v_dst_name(head(ds)) if al_truthy(one_d) else "")
        dty = (str(xa_air_v_dst_type(head(ds))) if al_truthy(one_d) else "")
        repl = (None if (not al_truthy(one_d)) else ((
            lambda xnm:
                (
                    lambda s:
                        (
                            lambda xr:
                                (
                                    lambda xi:
                                        ([sym("imm-i"), 0] if (al_equal(s, 63) and pairp(xr) and (head(xr) >= 0)) else ((
                                            lambda wnm:
                                                (
                                                    lambda wr:
                                                        (
                                                            [sym("var"), wnm]
                                                            if (pairp(wr) and (head(wr) >= -144115188075855872) and (tail(wr) <= 144115188075855871))
                                                            else None
                                                        )
                                                )(rm.get(wnm))
                                        )(xa_air_v_op_arg1(nth(0, xa_air_inst_args(xi)))) if (al_truthy(xa_air_s3_fixnum_p(s)) and
                                            (s >= 1) and
                                            (s <= 3) and
                                            (not (xi is None)) and
                                            al_equal(str(xa_air_inst_op(xi)), "l.shl") and
                                            al_num_eq(xa_list_len(xa_air_inst_args(xi)), 2) and
                                            al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(xi))), sym("var")) and
                                            al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(xi))), sym("imm-i")) and
                                            al_equal(xa_air_v_op_arg1(nth(1, xa_air_inst_args(xi))), s)) else ((
                                            lambda aop:
                                                (
                                                    lambda shnm:
                                                        (
                                                            lambda k2:
                                                                (
                                                                    lambda msk:
                                                                        (
                                                                            lambda shi:
                                                                                (
                                                                                    (
                                                                                        lambda wnm:
                                                                                            (
                                                                                                lambda wr:
                                                                                                    (
                                                                                                        lambda k:
                                                                                                            (
                                                                                                                [sym("inst"), aop, [[sym("var"), wnm], [sym("imm-i"), k]]]
                                                                                                                if (pairp(wr) and
                                                                                                                    (head(wr) >= -72057594037927936) and
                                                                                                                    (tail(wr) <= 72057594037927935) and
                                                                                                                    (k >= -72057594037927936) and
                                                                                                                    (k <= 72057594037927935))
                                                                                                                else None
                                                                                                            )
                                                                                                    )((k2 >> (s & 63)))
                                                                                            )(rm.get(wnm))
                                                                                    )(xa_air_v_op_arg1(nth(0, xa_air_inst_args(shi))))
                                                                                    if (al_num_eq((k2 & msk), 0) and
                                                                                        (k2 >= -1152921504606846976) and
                                                                                        (k2 <= 1152921504606846975) and
                                                                                        (not (shi is None)) and
                                                                                        al_equal(str(xa_air_inst_op(shi)), "l.shl") and
                                                                                        al_num_eq(xa_list_len(xa_air_inst_args(shi)), 2) and
                                                                                        al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(shi))), sym("var")) and
                                                                                        al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(shi))), sym("imm-i")) and
                                                                                        al_equal(xa_air_v_op_arg1(nth(1, xa_air_inst_args(shi))), s))
                                                                                    else None
                                                                                )
                                                                        )(def_m.get(shnm))
                                                                )(al_wrap((al_wrap((1 << (s & 63))) - 1)))
                                                        )(xa_air_v_op_arg1(nth(1, xa_air_inst_args(xi))))
                                                )(xa_air_v_op_arg1(nth(0, xa_air_inst_args(xi))))
                                        )(str(xa_air_inst_op(xi))) if (al_truthy(xa_air_s3_fixnum_p(s)) and
                                            (s >= 1) and
                                            (s <= 3) and
                                            (not (xi is None)) and
                                            (al_equal(str(xa_air_inst_op(xi)), "l.add") or al_equal(str(xa_air_inst_op(xi)), "l.sub")) and
                                            al_num_eq(xa_list_len(xa_air_inst_args(xi)), 2) and
                                            al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(xi))), sym("var")) and
                                            al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(xi))), sym("imm-i")) and
                                            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, xa_air_inst_args(xi)))))) else None)))
                                )(def_m.get(xnm))
                        )(rm.get(xnm))
                )(xa_air_v_op_arg1(nth(1, as_)))
        )(xa_air_v_op_arg1(nth(0, as_))) if (al_equal(op, "l.sar") and
            al_equal(dty, "i64") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i"))) else ((
            lambda ti:
                (
                    (
                        lambda xnm:
                            (
                                lambda xr:
                                    (
                                        [sym("var"), xnm]
                                        if (pairp(xr) and (head(xr) >= -2147483648) and (tail(xr) <= 2147483647))
                                        else None
                                    )
                            )(rm.get(xnm))
                    )(xa_air_v_op_arg1(nth(1, xa_air_inst_args(ti))))
                    if ((not (ti is None)) and
                        al_equal(str(xa_air_inst_op(ti)), "l.trunc") and
                        al_num_eq(xa_list_len(xa_air_inst_args(ti)), 2) and
                        al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(ti))), sym("imm-type")) and
                        al_equal(str(xa_air_v_op_arg1(nth(0, xa_air_inst_args(ti)))), "i32") and
                        al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(ti))), sym("var")))
                    else None
                )
        )(def_m.get(xa_air_v_op_arg1(nth(1, as_)))) if (al_equal(op, "l.sext") and
            al_equal(dty, "i64") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
            al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "i64") and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))) else ((
            lambda a0:
                (
                    lambda a1:
                        (
                            lambda i0:
                                (
                                    lambda r1:
                                        (
                                            (
                                                lambda ti:
                                                    (
                                                        sym("b1-true")
                                                        if ((not (ti is None)) and
                                                            al_equal(str(xa_air_inst_op(ti)), "l.trunc") and
                                                            al_num_eq(xa_list_len(xa_air_inst_args(ti)), 2) and
                                                            al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(ti))), sym("imm-type")) and
                                                            al_equal(str(xa_air_v_op_arg1(nth(0, xa_air_inst_args(ti)))), "i32") and
                                                            al_equal(nth(1, xa_air_inst_args(ti)), [sym("var"), a1]))
                                                        else None
                                                    )
                                            )(def_m.get(xa_air_v_op_arg1(nth(1, xa_air_inst_args(i0)))))
                                            if (pairp(r1) and
                                                (head(r1) >= -2147483648) and
                                                (tail(r1) <= 2147483647) and
                                                (not (i0 is None)) and
                                                al_equal(str(xa_air_inst_op(i0)), "l.sext") and
                                                al_num_eq(xa_list_len(xa_air_inst_args(i0)), 2) and
                                                al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(i0))), sym("var")))
                                            else None
                                        )
                                )(rm.get(a1))
                        )(def_m.get(a0))
                )(xa_air_v_op_arg1(nth(1, as_)))
        )(xa_air_v_op_arg1(nth(0, as_))) if (al_equal(op, "l.eq") and
            al_equal(dty, "b1") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))) else ((
            lambda r0, k:
                (None if (r0 is None) else (sym("b1-true") if (al_equal(op, "l.le") and (tail(r0) <= k)) else (sym("b1-true") if (al_equal(op, "l.ge") and (head(r0) >= k)) else (sym("b1-false") if (al_equal(op, "l.lt") and (head(r0) >= k)) else (sym("b1-true") if (al_equal(op, "l.ult") and (k >= 0) and (head(r0) >= 0) and (tail(r0) < k)) else None)))))
        )(rm.get(xa_air_v_op_arg1(nth(0, as_))), xa_air_v_op_arg1(nth(1, as_))) if ((al_equal(op, "l.le") or al_equal(op, "l.ge") or al_equal(op, "l.lt") or al_equal(op, "l.ult")) and
            al_equal(dty, "b1") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))) else None)))))
        if (al_eq(repl, sym("b1-true")) or al_eq(repl, sym("b1-false"))):
            ni = xa_air_mk_inst(
                ds,
                "l.eq",
                (
                    [[sym("imm-i"), 0], [sym("imm-i"), 0]]
                    if al_eq(repl, sym("b1-true"))
                    else [[sym("imm-i"), 0], [sym("imm-i"), 1]]
                ),
                None,
                xa_air_inst_src(ins),
                None
            )
            return xa_air_r18rf_fold_iv(iv, al_wrap((i + 1)), n, vt, def_m, href_m, rm, sub_m, cons(ni, acc), True)
        elif (pairp(repl) and al_eq(head(repl), sym("inst"))):
            ni = xa_air_mk_inst(ds, nth(1, repl), nth(2, repl), None, xa_air_inst_src(ins), None)
            nr = xa_air_r18rf_inst_rng(nth(1, repl), nth(2, repl), vt, def_m, rm)
            return xa_air_r18rf_fold_iv(iv, al_wrap((i + 1)), n, vt, def_m, href_m, (map_put(rm, dnm, nr) if pairp(nr) else rm), sub_m, cons(ni, acc), True)
        elif ((not (repl is None)) and
            ((not (dnm in href_m)) or
                al_eq(xa_air_v_op_tag(xa_air_opt_subst_resolve(repl, sub_m, 0)), sym("var")))):
            nr = xa_air_r18rf_op_rng(repl, rm)
            return xa_air_r18rf_fold_iv(iv, al_wrap((i + 1)), n, vt, def_m, href_m, (map_put(rm, dnm, nr) if pairp(nr) else rm), map_put(sub_m, dnm, repl), acc, True)
        else:
            nr = (
                xa_air_r18rf_inst_rng(op, as_, vt, def_m, rm)
                if (al_truthy(one_d) and al_equal(dty, "i64"))
                else None
            )
            return xa_air_r18rf_fold_iv(iv, al_wrap((i + 1)), n, vt, def_m, href_m, (map_put(rm, dnm, nr) if pairp(nr) else rm), sub_m, cons(ins, acc), chg)

# local
def xa_air_r18rf_rpo(rpo, blks: list[Any], bi, preds_m, idom, vt, def_m, href_m, nb: int, rm_entry, out_rm_m, sub_m, edits, chg):
    if (rpo is None):
        return [xa_air_r2_apply_edits(blks, 0, nb, edits, None), sub_m, chg]
    else:
        b = head(rpo)
        blk = al_vec_ref(blks, b)
        iv = xa_air_blk_insts(blk)
        rm_in = (
            rm_entry
            if al_num_eq(b, 0)
            else xa_air_r20_rf_edge_rm(b, blks, bi, preds_m, def_m, vt, out_rm_m, idom)
        )
        rm0 = xa_air_r18rf_seed_params(xa_air_blk_params(blk), rm_in)
        r = xa_air_r18rf_fold_iv(iv, 0, al_len(iv), vt, def_m, href_m, rm0, sub_m, None, None)
        bchg = nth(3, r)
        edits1 = (
            map_put(edits, b, xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                nth(0, r),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            ))
            if al_truthy(bchg)
            else edits
        )
        return xa_air_r18rf_rpo(tail(rpo), blks, bi, preds_m, idom, vt, def_m, href_m, nb, rm_entry, map_put(out_rm_m, b, nth(1, r)), nth(2, r), edits1, (chg if al_truthy(chg) else bchg))

def xa_air_opt_r18_range_fold_fn(fn):
    if (not al_truthy(xa_air_opt_loop_enabled_p(fn))):
        return fn
    else:
        blks = xa_air_fn_blocks(fn)
        nb = al_len(blks)
        vt = xa_air_fn_valtbl(fn)
        bi = xa_air_fn_blkidx(fn)
        pri = xa_air_opt_blks_pri(blks, bi)
        preds_m = nth(0, pri)
        rpo = nth(1, pri)
        idom = nth(2, pri)
        if (not al_num_eq(xa_list_len(rpo), nb)):
            return fn
        else:
            def_m = nth(0, xa_air_r1_scan_blks(blks, 0, nb, {}, {}, {}, {}))
            href_m = xa_air_r18_href_blks(blks, 0, nb, {})
            rm0 = xa_air_r18rf_seed_params(xa_air_fn_params(fn), {})
            r = xa_air_r18rf_rpo(rpo, blks, bi, preds_m, idom, vt, def_m, href_m, nb, rm0, {}, {}, {}, None)
            if (not al_truthy(nth(2, r))):
                return fn
            else:
                b1 = xa_air_opt_apply_subst_blks(nth(0, r), 0, nb, nth(1, r), None)
                nf = xa_air_opt_rebuild_fn(fn, b1)
                return xa_air_opt_l_cfg_dce(xa_air_opt_l_fn_core(nf))

# Match `abs_v = (l.select (l.lt v 0) (l.sub 0 v) v)` (or flipped `(l.ge v 0)`); returns `(cons v neg_v)` or nil.
# local
def xa_air_r18as_match_abs(anm: str, def_m):
    ai = def_m.get(anm)
    if ((ai is None) or
        (not al_equal(str(xa_air_inst_op(ai)), "l.select")) or
        (not al_num_eq(xa_list_len(xa_air_inst_args(ai)), 3))):
        return None
    else:
        as_ = xa_air_inst_args(ai)
        co = nth(0, as_)
        to = nth(1, as_)
        fo = nth(2, as_)
        if (not (al_eq(xa_air_v_op_tag(co), sym("var")) and
            al_eq(xa_air_v_op_tag(to), sym("var")) and
            al_eq(xa_air_v_op_tag(fo), sym("var")))):
            return None
        else:
            ci = def_m.get(xa_air_v_op_arg1(co))
            cop = ("" if (ci is None) else str(xa_air_inst_op(ci)))
            cas = (None if (ci is None) else xa_air_inst_args(ci))
            tnm = xa_air_v_op_arg1(to)
            fnm = xa_air_v_op_arg1(fo)
            if (not (al_num_eq(xa_list_len(cas), 2) and
                al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i")) and
                al_equal(xa_air_v_op_arg1(nth(1, cas)), 0))):
                return None
            else:
                vnm = xa_air_v_op_arg1(nth(0, cas))
                negnm = (tnm if (al_equal(cop, "l.lt") and al_equal(fnm, vnm)) else (fnm if (al_equal(cop, "l.ge") and al_equal(tnm, vnm)) else None))
                ni = (None if (negnm is None) else def_m.get(negnm))
                if ((not (ni is None)) and
                    al_equal(str(xa_air_inst_op(ni)), "l.sub") and
                    al_num_eq(xa_list_len(xa_air_inst_args(ni)), 2) and
                    al_equal(nth(0, xa_air_inst_args(ni)), [sym("imm-i"), 0]) and
                    al_equal(nth(1, xa_air_inst_args(ni)), [sym("var"), vnm])):
                    return cons(vnm, negnm)
                else:
                    return None

# local
def xa_air_r18as_is_neg_of(nnm: str, xnm: str, def_m) -> bool:
    ni = def_m.get(nnm)
    return (
        al_bool((not (ni is None))) and
        (
            al_equal(str(xa_air_inst_op(ni)), "l.sub") and
            (
                al_bool(al_num_eq(xa_list_len(xa_air_inst_args(ni)), 2)) and
                (
                    al_equal(nth(0, xa_air_inst_args(ni)), [sym("imm-i"), 0]) and
                    al_equal(nth(1, xa_air_inst_args(ni)), [sym("var"), xnm])
                )
            )
        )
    )

# local
def xa_air_r18as_rw_iv(iv: list[Any], i: int, n: int, def_m, vt, fid: int, acc, chg):
    if (i >= n):
        return [(xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else iv), fid, chg]
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        ds = xa_air_inst_dsts(ins)
        if (not (al_equal(op, "l.select") and
            al_num_eq(xa_list_len(as_), 3) and
            (xa_air_inst_attrs(ins) is None) and
            (xa_air_inst_facts(ins) is None) and
            pairp(ds) and
            (tail(ds) is None) and
            al_equal(str(xa_air_v_dst_type(head(ds))), "i64") and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")))):
            return xa_air_r18as_rw_iv(iv, al_wrap((i + 1)), n, def_m, vt, fid, cons(ins, acc), chg)
        else:
            cnm = xa_air_v_op_arg1(nth(0, as_))
            tnm = xa_air_v_op_arg1(nth(1, as_))
            fnm = xa_air_v_op_arg1(nth(2, as_))
            ci = def_m.get(cnm)
            cop = ("" if (ci is None) else str(xa_air_inst_op(ci)))
            cas = (None if (ci is None) else xa_air_inst_args(ci))
            c_ok = (
                (al_equal(cop, "l.ge") or al_equal(cop, "l.lt")) and
                (
                    al_bool(al_num_eq(xa_list_len(cas), 2)) and
                    (
                        al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) and
                        (
                            al_equal(str(xa_air_v_op_type(nth(0, cas), vt)), "i64") and
                            (
                                al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i")) and
                                al_equal(xa_air_v_op_arg1(nth(1, cas)), 0)
                            )
                        )
                    )
                )
            )
            m1 = (
                xa_air_r18as_match_abs(fnm, def_m)
                if (al_truthy(c_ok) and al_truthy(xa_air_r18as_is_neg_of(tnm, fnm, def_m)))
                else None
            )
            m2 = (
                xa_air_r18as_match_abs(tnm, def_m)
                if (al_truthy(c_ok) and (m1 is None) and al_truthy(xa_air_r18as_is_neg_of(fnm, tnm, def_m)))
                else None
            )
            mp = (m1 if (not (m1 is None)) else m2)
            if (mp is None):
                return xa_air_r18as_rw_iv(iv, al_wrap((i + 1)), n, def_m, vt, fid, cons(ins, acc), chg)
            else:
                ynm = xa_air_v_op_arg1(nth(0, cas))
                vnm = head(mp)
                negnm = tail(mp)
                neg_on_ge = (al_equal(cop, "l.ge") if (not (m1 is None)) else al_equal(cop, "l.lt"))
                src = xa_air_inst_src(ins)
                r1 = xa_air_opt_fresh_var("_r18sx_", fid, vt)
                xv = head(r1)
                r2 = xa_air_opt_fresh_var("_r18sc_", tail(r1), vt)
                cv = head(r2)
                ix = xa_air_mk_inst([[xv, "i64"]], "l.xor", [[sym("var"), ynm], [sym("var"), vnm]], None, src, None)
                ic = xa_air_mk_inst(
                    [[cv, "b1"]],
                    ("l.ge" if al_truthy(neg_on_ge) else "l.lt"),
                    [[sym("var"), xv], [sym("imm-i"), 0]],
                    None,
                    src,
                    None
                )
                is_ = xa_air_mk_inst(
                    ds,
                    "l.select",
                    [[sym("var"), cv], [sym("var"), negnm], [sym("var"), vnm]],
                    None,
                    src,
                    None
                )
                return xa_air_r18as_rw_iv(iv, al_wrap((i + 1)), n, def_m, vt, tail(r2), cons(is_, cons(ic, cons(ix, acc))), True)

# local
def xa_air_r18as_blks(blks: list[Any], b: int, nb: int, def_m, vt, fid: int, acc, chg):
    if (b >= nb):
        return cons((xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else blks), chg)
    else:
        blk = al_vec_ref(blks, b)
        iv = xa_air_blk_insts(blk)
        r = xa_air_r18as_rw_iv(iv, 0, al_len(iv), def_m, vt, fid, None, None)
        nbk = (
            xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                nth(0, r),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            )
            if al_truthy(nth(2, r))
            else blk
        )
        return xa_air_r18as_blks(blks, al_wrap((b + 1)), nb, def_m, vt, nth(1, r), cons(nbk, acc), (chg if al_truthy(chg) else nth(2, r)))

def xa_air_opt_r18_alg_sel_fn(fn):
    if (not al_truthy(xa_air_opt_loop_enabled_p(fn))):
        return fn
    else:
        blks = xa_air_fn_blocks(fn)
        nb = al_len(blks)
        vt = xa_air_fn_valtbl(fn)
        def_m = nth(0, xa_air_r1_scan_blks(blks, 0, nb, {}, {}, {}, {}))
        r = xa_air_r18as_blks(blks, 0, nb, def_m, vt, 0, None, None)
        if (not al_truthy(tail(r))):
            return fn
        else:
            return xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, head(r)))

# Direct AIR-L text wrapper for `xa-air-opt-r18-post-r10-len-data` (tags functions `mod-local` like `xa-air-r7m-dead-ptw-text`).
def xa_air_opt_r18_prop_len_text(txt: str) -> str:
    pr = xa_air_parse_str(txt)
    if (head(pr) is None):
        raise RuntimeError(tail(pr))
    else:
        m = tail(pr)
        fns = xa_air_r7m_tag_ml(xa_air_mod_funcs(m), None)
        out = xa_air_opt_r18_post_r10_len_data(fns, xa_air_mod_data(m))
        return xa_air_print_mod(xa_air_mk_mod(xa_air_mod_name(m), xa_air_mod_data(m), out, xa_air_mod_attrs(m)))

# Direct AIR-L text wrapper for `xa-air-opt-r17-post-mod-fn` (used by R17/R18 unit tests).
def xa_air_opt_r17_post_mod_text(txt: str) -> str:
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
                xa_air_r17_map_fns(fns, None),
                xa_air_mod_attrs(m)
            )
        )

# local
def xa_air_r17_map_fns(fns, acc):
    if (fns is None):
        return reverse(acc)
    else:
        return xa_air_r17_map_fns(tail(fns), cons(xa_air_opt_r17_post_mod_fn(head(fns)), acc))

def xa_air_opt_r17_post_mod_fn(fn):
    if al_truthy(xa_air_ptw_cold_wrap_p(fn)):
        return fn
    else:
        u0 = xa_air_opt_r17_unroll_const_fn(fn)
        u1 = (fn if al_eq(u0, fn) else xa_air_r2j_loop(u0, 16))
        u2 = xa_air_opt_r17_untag_select_fn(u1)
        u3 = (
            fn
            if al_eq(u2, fn)
            else xa_air_opt_l_cfg_dce(xa_air_opt_r5_stride_bce_fn(xa_air_opt_r6_vec_len_opt_fn(u2)))
        )
        rf1 = xa_air_opt_r18_range_fold_fn(u3)
        mid = xa_air_opt_r17_storex_fwd_fn(xa_air_opt_r22_fn(xa_air_opt_r20_dup_disp_fn(xa_air_opt_r18_alg_sel_fn(xa_air_opt_r17_prom_entry_loop_fn(xa_air_opt_r17_inv_bparam_fn(rf1))))))
        rf2 = (mid if al_eq(mid, rf1) else xa_air_opt_r18_range_fold_fn(mid))
        return xa_air_opt_r19_simd_early_exit_fn(xa_air_opt_r19_sentinel_bce_fn(xa_air_opt_r17_hot_layout_fn(xa_air_opt_r17_stlf_sink_fn(rf2))))

