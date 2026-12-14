# [Alien pure view (python) | 219 fns, 0 structs | 0 effectful]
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
def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
    if v is None: return None
    return v.encode("utf-8", "surrogateescape")[i] if isinstance(v, str) else v[i]
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# True when outlined shadow-frame prologue/epilogue helpers may be emitted strictly as a matched pair.
# Disabled for functions with catch/try handlers (`has-hnd`) so `$fp`/`tprev` always use local-based restoration.
def xa_be_wasm_outlined_frame_p(fx, mc):
    ng = fx.get("noguard")
    return (
        al_bool((not al_truthy(fx.get("has-hnd")))) and
        (
            al_bool((not (xa_be_wasm_fn_info("__wasm_epi", mc) is None))) and
            (
                al_bool((not (xa_be_wasm_fn_info("__wasm_epi1", mc) is None))) and
                (
                    al_bool((not (xa_be_wasm_fn_info(("__wasm_pro_ng" if al_truthy(ng) else "__wasm_pro"), mc) is None))) and
                    al_bool((not (xa_be_wasm_fn_info(("__wasm_pro0_ng" if al_truthy(ng) else "__wasm_pro0"), mc) is None)))
                )
            )
        )
    )

# Emit the frame epilogue (`$ssp += nat` for `ssp-only`, `__wasm_epi` for outlined frames, else inline restore).
def xa_be_wasm_epi(fx, mc, acc):
    if (not al_truthy(fx.get("framed"))):
        return acc
    elif al_truthy(fx.get("ssp-only")):
        nat = fx.get("nat")
        f384 = fx.get("ssp384")
        cmp = xa_be_wasm_o(mc, "compact")
        use_out = (cmp if al_truthy(cmp) else al_bool((fx.get("nb") > 8)))
        e384 = (
            xa_be_wasm_fn_info("__wasm_epi_ssp384", mc)
            if (al_truthy(use_out) and al_truthy(f384))
            else None
        )
        es = (xa_be_wasm_fn_info("__wasm_epi_ssp", mc) if (al_truthy(cmp) and (e384 is None)) else None)
        if (not (e384 is None)):
            return xa_obj_wasm_call(nth(0, e384), acc)
        elif (not (es is None)):
            return xa_be_wasm_asm(acc, i32(nat), call(nth(0, es)))
        else:
            return xa_be_wasm_asm(
                acc,
                gget(xa_be_wasm_g_ssp()),
                i64((384 if al_truthy(f384) else nat)),
                op(124),
                gset(xa_be_wasm_g_ssp())
            )
    elif al_truthy(xa_be_wasm_outlined_frame_p(fx, mc)):
        return xa_obj_wasm_call(nth(0, xa_be_wasm_fn_info("__wasm_epi", mc)), acc)
    else:
        a1 = xa_be_wasm_asm(
            acc,
            lget(fx.get("tprev")),
            gset(xa_be_wasm_g_fp()),
            lget(fx.get("tsb")),
            op(173),
            i64(al_wrap((8 * al_wrap((fx.get("N") + 2))))),
            op(124),
            gset(xa_be_wasm_g_ssp())
        )
        if al_truthy(xa_be_wasm_o(mc, "compact")):
            return xa_be_wasm_sync_tsb_from_fp(fx.get("ti"), a1)
        else:
            return a1

# True when runtime callee `nm` is a non-recursive fatal error leaf (bounded one-shot exit depth, safe for `noframe-nat`).
# local
def xa_be_wasm_nf_fatal_rt_p(nm):
    return (
        al_equal(nm, "rt_err_i64_val") or
        (
            al_equal(nm, "rt_err_not_num") or
            (
                al_equal(nm, "rt_err_type") or
                (al_equal(nm, "rt_err_pair") or al_equal(nm, "rt_wasm_error_str"))
            )
        )
    )

# Scan instructions of one block for acyclic bounded-depth `noframe-nat` analysis: tracks `(all-bad all-cs hot-bad hot-cs)`.
# Under `cold-wrap`, safepoints in `(attrs cold)` blocks push their own `__wasm_pro`, so they are excluded from `hot-cs`.
def xa_be_wasm_nf_scan_insts(insts, i, n, cold_p, known, nogc, ab, ac, hb, hc):
    if (i >= n):
        return [ab, ac, hb, hc]
    else:
        ins = xa_air_v_inst_at(insts, i)
        op = str(xa_air_inst_op(ins))
        if (not al_truthy(xa_be_a64_ev_call_op_p(op))):
            return xa_be_wasm_nf_scan_insts(insts, al_wrap((i + 1)), n, cold_p, known, nogc, ab, ac, hb, hc)
        else:
            dir_p = (al_equal(op, "call") or (al_equal(op, "call.u") or al_equal(op, "call.rt")))
            nm = (xa_air_v_callee_name(xa_air_inst_args(ins)) if al_truthy(dir_p) else None)
            rt_leaf = (
                (al_or(xa_be_wasm_rt_nogc_p(nm), lambda: xa_be_wasm_nf_fatal_rt_p(nm)) if stringp(nm) else None)
                if al_equal(op, "call.rt")
                else None
            )
            known_p = ((stringp(nm) and al_bool((not (known.get(nm) is None)))) if al_truthy(dir_p) else None)
            cwrap_sp = (xa_be_wasm_safepoint_p(ins, nogc) if al_truthy(cold_p) else None)
            ab1 = (
                ab
                if al_truthy(ab)
                else (al_bool((not al_truthy(rt_leaf))) and al_bool((not al_truthy(known_p))))
            )
            ac1 = (cons(nm, ac) if (al_truthy(known_p) and (not al_truthy(rt_leaf))) else ac)
            hb1 = (
                hb
                if al_truthy(cwrap_sp)
                else (
                    hb
                    if al_truthy(hb)
                    else (al_bool((not al_truthy(rt_leaf))) and al_bool((not al_truthy(known_p))))
                )
            )
            hc1 = (
                hc
                if (al_truthy(cwrap_sp) or al_truthy(rt_leaf) or (not al_truthy(known_p)))
                else cons(nm, hc)
            )
            return xa_be_wasm_nf_scan_insts(insts, al_wrap((i + 1)), n, cold_p, known, nogc, ab1, ac1, hb1, hc1)

# Scan one terminator for `xa-be-wasm-noframe-nat-set`: tracks `(all-bad all-cs hot-bad hot-cs tail-cs)`.
# Any tailcall lowered to `call` + `return` (under `--wasm-no-tail-call`, retguard, return-valtype mismatch, or
# variadic callee) grows the native stack and goes into `all-cs`/`hot-cs`; true `return_call` edges go into `tail-cs`.
def xa_be_wasm_nf_scan_term(tm, fn_res, no_tc_p, mc, known, ab, ac, hb, hc, tc):
    if (tm is None):
        return [ab, ac, hb, hc, tc]
    else:
        op = str(xa_air_term_op(tm))
        if (al_equal(op, "tailcall") or al_equal(op, "tailcall.u") or al_equal(op, "tailcall.rt")):
            nm = xa_air_v_callee_name(xa_air_term_args(tm))
            rt_leaf = ((xa_be_wasm_rt_nogc_p(nm) if stringp(nm) else None) if al_equal(op, "tailcall.rt") else None)
            known_p = (stringp(nm) and al_bool((not (known.get(nm) is None))))
            bad = (al_bool((not al_truthy(rt_leaf))) and al_bool((not al_truthy(known_p))))
            info = (xa_be_wasm_fn_info(nm, mc) if stringp(nm) else None)
            tg = xa_be_wasm_retguard(xa_air_term_attrs(tm))
            real_tc = (
                al_bool((not al_truthy(no_tc_p))) and
                (
                    al_bool((not (info is None))) and
                    (
                        al_bool((tg is None)) and
                        (
                            al_equal(fn_res, xa_be_wasm_info_rvts(info)) and
                            al_bool((not al_truthy(xa_be_wasm_variadic_p(nm, mc))))
                        )
                    )
                )
            )
            if (not (tg is None)):
                return [
                    True,
                    (cons(nm, ac) if (al_truthy(known_p) and (not al_truthy(rt_leaf))) else ac),
                    True,
                    (cons(nm, hc) if (al_truthy(known_p) and (not al_truthy(rt_leaf))) else hc),
                    tc
                ]
            elif (not al_truthy(real_tc)):
                ac1 = (cons(nm, ac) if (al_truthy(known_p) and (not al_truthy(rt_leaf))) else ac)
                hc1 = (cons(nm, hc) if (al_truthy(known_p) and (not al_truthy(rt_leaf))) else hc)
                return [(ab if al_truthy(ab) else bad), ac1, (hb if al_truthy(hb) else bad), hc1, tc]
            else:
                tc1 = (cons(nm, tc) if (al_truthy(known_p) and (not al_truthy(rt_leaf))) else tc)
                return [(ab if al_truthy(ab) else bad), ac, (hb if al_truthy(hb) else bad), hc, tc1]
        elif al_equal(op, "tailcall.clo"):
            return [True, ac, True, hc, tc]
        else:
            return [ab, ac, hb, hc, tc]

# Scan all blocks of one function for `xa-be-wasm-noframe-nat-set`.
def xa_be_wasm_nf_scan_blks(blks, i, n, fn_res, no_tc_p, mc, known, nogc, ab, ac, hb, hc, tc):
    if (i >= n):
        return [ab, ac, hb, hc, tc]
    else:
        b = xa_air_v_blk_at(blks, i)
        cold_p = xa_air_v_has_attr_p(xa_air_blk_attrs(b), "cold")
        insts = xa_air_blk_insts(b)
        r1 = xa_be_wasm_nf_scan_insts(insts, 0, xa_air_v_ninsts(insts), cold_p, known, nogc, ab, ac, hb, hc)
        r2 = xa_be_wasm_nf_scan_term(xa_air_blk_term(b), fn_res, no_tc_p, mc, known, nth(0, r1), nth(1, r1), nth(2, r1), nth(3, r1), tc)
        return xa_be_wasm_nf_scan_blks(blks, al_wrap((i + 1)), n, fn_res, no_tc_p, mc, known, nogc, nth(0, r2), nth(1, r2), nth(2, r2), nth(3, r2), nth(4, r2))

# Build per-function call-depth summaries `(name all-bad all-cs hot-bad hot-cs tail-cs)` across `fns`.
def xa_be_wasm_nf_summaries(fns, known, nogc, no_tc_p, mc, acc):
    if (fns is None):
        return acc
    else:
        f = head(fns)
        fnm = xa_air_fn_name(f)
        info = (None if (mc.get("fns") is None) else xa_be_wasm_fn_info(fnm, mc))
        fn_res = (xa_be_wasm_res_vts(xa_air_fn_rets(f)) if (info is None) else xa_be_wasm_info_rvts(info))
        blks = xa_air_fn_blocks(f)
        r = xa_be_wasm_nf_scan_blks(blks, 0, xa_air_v_nblks(blks), fn_res, no_tc_p, mc, known, nogc, None, None, None, None, None)
        return xa_be_wasm_nf_summaries(tail(fns), known, nogc, no_tc_p, mc, cons(cons(fnm, r), acc))

# True when every callee name in `cs` is present in set `prev`.
def xa_be_wasm_nf_all_in_p(cs, prev):
    if (cs is None):
        return True
    elif (prev.get(head(cs)) is None):
        return None
    else:
        return xa_be_wasm_nf_all_in_p(tail(cs), prev)

# Build reverse tail-call adjacency map `callee -> (callers ...)` from summaries `sums`.
def xa_be_wasm_nf_tail_rev(sums, rev):
    if (sums is None):
        return rev
    else:
        s = head(sums)
        return xa_be_wasm_nf_tail_rev(tail(sums), xa_be_wasm_gc_add_callers(nth(5, s), nth(0, s), rev))

# Collect summary names absent from candidate set `cand` as worklist seeds for tail-closure pruning.
def xa_be_wasm_nf_outside_seeds(sums, cand, acc):
    if (sums is None):
        return acc
    else:
        nm = nth(0, head(sums))
        return xa_be_wasm_nf_outside_seeds(tail(sums), cand, (cons(nm, acc) if (cand.get(nm) is None) else acc))

# Greatest-fixpoint tail closure of `cand`: removes every function that can reach a node outside `cand` via
# zero-weight tail-call edges (rejecting mixed `call` + `return_call` cycles like `F -> call G -> return_call F`).
def xa_be_wasm_nf_tail_close(sums, cand, tail_rev):
    seeds = xa_be_wasm_nf_outside_seeds(sums, cand, None)
    bad = xa_be_wasm_gc_close(seeds, tail_rev, {})
    return xa_be_wasm_nf_keep_not_bad(sums, bad, {})

# Keep every summary name in `sums` absent from pruned set `bad`.
def xa_be_wasm_nf_keep_not_bad(sums, bad, acc):
    if (sums is None):
        return acc
    else:
        nm = nth(0, head(sums))
        return xa_be_wasm_nf_keep_not_bad(tail(sums), bad, (map_put(acc, nm, True) if (bad.get(nm) is None) else acc))

# One bottom-up bounded-depth step (`use-hot` selects hot-only non-tail edges for `cold-wrap`), closed under tail edges.
def xa_be_wasm_nf_step(sums, prev, use_hot, tail_rev):
    return xa_be_wasm_nf_tail_close(sums, xa_be_wasm_nf_step_raw(sums, prev, use_hot, {}), tail_rev)

# Raw local depth check before tail-edge closure.
def xa_be_wasm_nf_step_raw(sums, prev, use_hot, acc):
    if (sums is None):
        return acc
    else:
        s = head(sums)
        nm = nth(0, s)
        bad = (nth(3, s) if al_truthy(use_hot) else nth(1, s))
        cs = (nth(4, s) if al_truthy(use_hot) else nth(2, s))
        return xa_be_wasm_nf_step_raw(tail(sums), prev, use_hot, (
            map_put(acc, nm, True)
            if ((not al_truthy(bad)) and al_truthy(xa_be_wasm_nf_all_in_p(cs, prev)))
            else acc
        ))

# Inter-procedural acyclic bounded-depth non-tail call sets `(hot-d0 hot-d2 all-d2)` for Wasm32 shadow-frame
# elision (with zero-weight tail-edge closure so mixed call/tailcall cycles keep frames): `all-d2` needs zero
# `nat` reserve when `K=S=R=0`; `hot-d0` (zero hot calls) and `hot-d2` (depth `<= 2`) enable cold-only shrink-wrap.
def xa_be_wasm_noframe_nat_set(fns, nogc, mc):
    known = xa_be_wasm_fn_name_set(fns, {})
    no_tc_p = xa_be_wasm_o(mc, "no-tail-call")
    sums = xa_be_wasm_nf_summaries(fns, known, nogc, no_tc_p, mc, None)
    trev = xa_be_wasm_nf_tail_rev(sums, {})
    d0 = xa_be_wasm_nf_step(sums, {}, None, trev)
    d1 = xa_be_wasm_nf_step(sums, d0, None, trev)
    d2 = xa_be_wasm_nf_step(sums, d1, None, trev)
    hd0 = xa_be_wasm_nf_step(sums, {}, True, trev)
    hd2 = xa_be_wasm_nf_step(sums, d1, True, trev)
    return [hd0, hd2, d2]

# True when no instruction in `insts` is a safepoint under `nogc`.
def xa_be_wasm_insts_no_sp_p(insts, i, n, nogc):
    if (i >= n):
        return True
    elif al_truthy(xa_be_wasm_safepoint_p(xa_air_v_inst_at(insts, i), nogc)):
        return None
    else:
        return xa_be_wasm_insts_no_sp_p(insts, al_wrap((i + 1)), n, nogc)

# True when every safepoint in `blks` lies inside an `(attrs cold)` block and no terminator has a ret-guard or
# `tailcall.clo` (safe to shrink-wrap `__wasm_pro` / `__wasm_epi` strictly around cold safepoint instructions).
def xa_be_wasm_all_sp_cold_p(blks, i, n, nogc):
    if (i >= n):
        return True
    else:
        b = xa_air_v_blk_at(blks, i)
        cold_p = xa_air_v_has_attr_p(xa_air_blk_attrs(b), "cold")
        tm = xa_air_blk_term(b)
        top = ("" if (tm is None) else str(xa_air_term_op(tm)))
        tm_bad = (
            al_bool((not (tm is None))) and
            (
                al_equal(top, "tailcall.clo") or
                al_bool((not (xa_be_wasm_retguard(xa_air_term_attrs(tm)) is None)))
            )
        )
        insts = xa_air_blk_insts(b)
        if al_truthy(tm_bad):
            return None
        elif ((not al_truthy(cold_p)) and
            (not al_truthy(xa_be_wasm_insts_no_sp_p(insts, 0, xa_air_v_ninsts(insts), nogc)))):
            return None
        else:
            return xa_be_wasm_all_sp_cold_p(blks, al_wrap((i + 1)), n, nogc)

# Emit the frame prologue via outlined `__wasm_pro0` (strictly N=0, R=0, tot=16) or `__wasm_pro`, paired with epilogue.
def xa_be_wasm_pro(fx, mc, acc):
    if (not al_truthy(fx.get("framed"))):
        return acc
    else:
        n = fx.get("N")
        rb = fx.get("R")
        tot = al_wrap((al_wrap((8 * al_wrap((n + 2)))) + rb))
        ng = fx.get("noguard")
        out_p = xa_be_wasm_outlined_frame_p(fx, mc)
        if (al_truthy(out_p) and al_num_eq(n, 0) and al_num_eq(rb, 0)):
            _chk = (True if al_num_eq(tot, 16) else raise_err("xa-be-wasm: __wasm_pro0 requires tot == 16"))
            return xa_obj_wasm_call(
                nth(0, xa_be_wasm_fn_info(("__wasm_pro0_ng" if al_truthy(ng) else "__wasm_pro0"), mc)),
                acc
            )
        elif (al_truthy(out_p) and al_truthy(fx.get("ssp-only")) and al_truthy(fx.get("ssp384"))):
            return xa_obj_wasm_call(
                nth(0, xa_be_wasm_fn_info(("__wasm_pro_ssp384_ng" if al_truthy(ng) else "__wasm_pro_ssp384"), mc)),
                acc
            )
        elif (al_truthy(out_p) and al_truthy(fx.get("ssp-only"))):
            return xa_be_wasm_asm(
                acc,
                i32(fx.get("nat")),
                call(nth(0, xa_be_wasm_fn_info(("__wasm_pro_nat_ng" if al_truthy(ng) else "__wasm_pro_nat"), mc)))
            )
        elif al_truthy(out_p):
            pinfo = xa_be_wasm_fn_info(("__wasm_pro_ng" if al_truthy(ng) else "__wasm_pro"), mc)
            a0 = xa_be_wasm_asm(acc, i32(rb), i32(n), call(nth(0, pinfo)))
            if ((rb > 0) and (al_len(fx.get("alloca")) > 0)):
                return xa_be_wasm_asm(a0, ltee(fx.get("tsb")), i32(rb), op(107), lset(fx.get("tlow")))
            else:
                return xa_obj_wasm_local_set(fx.get("tsb"), a0)
        else:
            ta = fx.get("ta")
            lim = (xa_be_wasm_shadow_lo_mc(mc) if al_truthy(ng) else xa_be_wasm_shadow_soft_mc(mc))
            err = xa_be_wasm_fidx(("rt_wasm_stack_trap" if al_truthy(ng) else "rt_sb_stack_err"), mc)
            a0 = xa_be_wasm_asm(
                acc,
                gget(xa_be_wasm_g_ssp()),
                i64(tot),
                op(125),
                ltee(ta),
                i64(lim),
                op(83),
                if_(64),
                call(err),
                unreach(),
                end(),
                lget(ta),
                op(167),
                lset(fx.get("tlow")),
                lget(ta),
                i64(rb),
                op(124),
                op(167),
                lset(fx.get("tsb")),
                gget(xa_be_wasm_g_fp()),
                lset(fx.get("tprev")),
                lget(fx.get("tsb")),
                lget(fx.get("tprev")),
                mem(55, 3, al_wrap((8 * al_wrap((n + 1))))),
                lget(fx.get("tsb")),
                i64(n),
                mem(55, 3, al_wrap((8 * n)))
            )
            a1 = (
                xa_be_wasm_asm(a0, lget(fx.get("tsb")), i32(0), i32(al_wrap((8 * n))), mfill())
                if (n > 0)
                else a0
            )
            __th_1 = a1
            __th_2 = xa_obj_wasm_local_get(fx.get("tsb"), __th_1)
            __th_3 = xa_obj_wasm_op(173, __th_2)
            __th_4 = xa_obj_wasm_i64_const(al_wrap((8 * al_wrap((n + 1)))), __th_3)
            __th_5 = xa_obj_wasm_op(124, __th_4)
            __th_6 = xa_obj_wasm_global_set(xa_be_wasm_g_fp(), __th_5)
            __th_7 = xa_obj_wasm_local_get(ta, __th_6)
            return xa_obj_wasm_global_set(xa_be_wasm_g_ssp(), __th_7)

# Index of an edge target in the emitted block order.
def xa_be_wasm_edge_idx(bref, fx):
    return fx.get("bidx").get(xa_air_v_op_arg1(bref))

# Number of structured labels already closed upon entering b.
def xa_be_wasm_label_level(fx, b):
    return fx.get("label-levels").get(b)

# Translate a forward edge into its Wasm label depth, using `lstack` under structured CFG or failing closed.
def xa_be_wasm_fwd_depth(bi, j, d, fx):
    ls = fx.get("lstack")
    if (not (ls is None)):
        return xa_be_wasm_scfg_depth(sym("blk"), j, d, ls)
    else:
        level = xa_be_wasm_label_level(fx, j)
        if (level <= xa_be_wasm_label_level(fx, al_wrap((j - 1)))):
            raise RuntimeError("xa-be-wasm: missing forward branch label")
        else:
            return al_wrap((al_wrap((al_wrap((level - xa_be_wasm_label_level(fx, bi))) - 1)) + d))

# Emit the copy of an edge (sequential direct stores when conflict-free, else parallel stack copy).
def xa_be_wasm_edge_copy(bref, j, fx, mc, acc):
    return xa_be_wasm_edge_copy_opt(xa_air_v_op_arg2(bref), fx.get("bparams").get(j), fx, mc, acc)

# Assign block-parameter locals and branch, omitting the jump on a top-level fallthrough.
def xa_be_wasm_edge(bref, bi, d, fx, mc, acc):
    j = xa_be_wasm_edge_idx(bref, fx)
    r = xa_be_wasm_edge_copy(bref, j, fx, mc, acc)
    a1 = head(r)
    return cons(
        (a1 if (al_num_eq(j, al_wrap((bi + 1))) and al_num_eq(d, 0)) else (xa_obj_wasm_br(xa_be_wasm_fwd_depth(bi, j, d, fx), a1) if (j > bi) else xa_be_wasm_back_edge(bi, j, d, fx, a1))),
        tail(r)
    )

# Jump back to the enclosing Wasm loop directly under structured CFG, or via `$tpc` dispatch for irreducible CFGs.
def xa_be_wasm_back_edge(bi, j, d, fx, acc):
    ls = fx.get("lstack")
    if (not (ls is None)):
        return xa_obj_wasm_br(xa_be_wasm_scfg_depth(sym("loop"), j, d, ls), acc)
    else:
        route = fx.get("dispatch")
        a1 = (
            acc
            if (route is None)
            else xa_obj_wasm_local_set(fx.get("tpc"), xa_obj_wasm_i32_const(route.get(j), acc))
        )
        depth = al_wrap((fx.get("nlabels") - xa_be_wasm_label_level(fx, bi)))
        return xa_obj_wasm_br(al_wrap((depth + d)), a1)

# Push edge arguments converted to the target parameters' valtypes.
def xa_be_wasm_edge_push(eargs, params, fx, mc, acc):
    if ((eargs is None) and (params is None)):
        return cons(acc, mc)
    elif ((eargs is None) or (params is None)):
        raise RuntimeError(("xa-be-wasm: block argument count mismatch in " + str(fx.get("name"))))
    else:
        r = xa_be_wasm_op(head(eargs), xa_be_wasm_lvt(head(params), fx), None, fx, mc, acc)
        return xa_be_wasm_edge_push(tail(eargs), tail(params), fx, tail(r), head(r))

# Pop edge values into the target parameter locals or shadow slots (reverse order).
def xa_be_wasm_edge_pop(rparams, fx, acc):
    if (rparams is None):
        return acc
    else:
        nm = head(rparams)
        srm = fx.get("slot-res")
        sk = (None if (srm is None) else srm.get(nm))
        if (not (sk is None)):
            wm = fx.get("wslot-m")
            wf = (None if (wm is None) else wm.get(sk))
            return xa_be_wasm_edge_pop(tail(rparams), fx, (
                xa_obj_wasm_call(wf, acc)
                if (not (wf is None))
                else (
                    lambda ta:
                        (
                            lambda __th_1:
                                (
                                    lambda __th_2:
                                        (
                                            lambda __th_3:
                                                (
                                                    lambda __th_4:
                                                        xa_obj_wasm_mem(55, 3, al_wrap((8 * sk)), __th_4)
                                                )(xa_obj_wasm_local_get(ta, __th_3))
                                        )(xa_obj_wasm_local_get(fx.get("tsb"), __th_2))
                                )(xa_obj_wasm_local_set(ta, __th_1))
                        )(acc)
                )(fx.get("ta"))
            ))
        else:
            return xa_be_wasm_edge_pop(tail(rparams), fx, xa_obj_wasm_local_set(xa_be_wasm_loc(nm, fx), acc))

# A no-argument forward non-fallthrough edge (or structured back-edge) can branch on i32 directly via `br_if`.
def xa_be_wasm_brif_p(bref, bi, fx):
    j = xa_be_wasm_edge_idx(bref, fx)
    return (
        al_bool((xa_air_v_op_arg2(bref) is None)) and
        (
            al_bool((j > al_wrap((bi + 1)))) or
            (al_bool((not (fx.get("lstack") is None))) and al_bool((j <= bi)))
        )
    )

# Emit `br_if` to the compact label of a no-argument forward edge or structured loop header.
def xa_be_wasm_brif(bref, bi, d, fx, acc):
    j = xa_be_wasm_edge_idx(bref, fx)
    if (j <= bi):
        return xa_obj_wasm_br_if(xa_be_wasm_scfg_depth(sym("loop"), j, d, fx.get("lstack")), acc)
    else:
        return xa_obj_wasm_br_if(xa_be_wasm_fwd_depth(bi, j, d, fx), acc)

# An edge to the next emitted block can fall through after assigning its arguments.
def xa_be_wasm_fall_p(bref, bi, fx):
    return al_bool(al_num_eq(xa_be_wasm_edge_idx(bref, fx), al_wrap((bi + 1))))

# Emit a conditional arm, treating the immediate successor as fallthrough out of the `if`.
def xa_be_wasm_br_arm(bref, bi, d, fx, mc, acc):
    if al_truthy(xa_be_wasm_fall_p(bref, bi, fx)):
        return xa_be_wasm_edge_copy(bref, al_wrap((bi + 1)), fx, mc, acc)
    else:
        return xa_be_wasm_edge(bref, bi, d, fx, mc, acc)

# Emit a top-level conditional terminator, folding same-target `select`, negated treed comparisons, and `br_if` polarity.
def xa_be_wasm_emit_br(args, bi, fx, mc, acc):
    c0 = nth(0, args)
    bt = nth(1, args)
    bf = nth(2, args)
    sel = xa_be_wasm_emit_br_select(c0, bt, bf, bi, fx, mc, acc)
    if (not (sel is None)):
        return sel
    else:
        tf = xa_be_wasm_fall_p(bt, bi, fx)
        ff = xa_be_wasm_fall_p(bf, bi, fx)
        bt_bi = xa_be_wasm_brif_p(bt, bi, fx)
        bf_bi = xa_be_wasm_brif_p(bf, bi, fx)
        if (al_truthy(bt_bi) and al_truthy(bf_bi) and al_truthy(xa_be_wasm_br_prefer_inv_p(c0, fx))):
            r0 = xa_be_wasm_push_br_cond(c0, True, fx, mc, acc)
            return xa_be_wasm_edge(bt, bi, 0, fx, tail(r0), xa_be_wasm_brif(bf, bi, 0, fx, head(r0)))
        elif al_truthy(bt_bi):
            r0 = xa_be_wasm_push_br_cond(c0, None, fx, mc, acc)
            return xa_be_wasm_edge(bf, bi, 0, fx, tail(r0), xa_be_wasm_brif(bt, bi, 0, fx, head(r0)))
        elif al_truthy(bf_bi):
            r0 = xa_be_wasm_push_br_cond(c0, True, fx, mc, acc)
            return xa_be_wasm_edge(bt, bi, 0, fx, tail(r0), xa_be_wasm_brif(bf, bi, 0, fx, head(r0)))
        elif (al_truthy(ff) and (xa_air_v_op_arg2(bf) is None)):
            r0 = xa_be_wasm_push_br_cond(c0, None, fx, mc, acc)
            r1 = xa_be_wasm_br_arm(bt, bi, 1, fx, tail(r0), xa_obj_wasm_if(64, head(r0)))
            return cons(xa_obj_wasm_end(head(r1)), tail(r1))
        elif (al_truthy(tf) and (xa_air_v_op_arg2(bt) is None)):
            r0 = xa_be_wasm_push_br_cond(c0, True, fx, mc, acc)
            r1 = xa_be_wasm_br_arm(bf, bi, 1, fx, tail(r0), xa_obj_wasm_if(64, head(r0)))
            return cons(xa_obj_wasm_end(head(r1)), tail(r1))
        else:
            r0 = xa_be_wasm_push_br_cond(c0, None, fx, mc, acc)
            r1 = xa_be_wasm_br_arm(bt, bi, 1, fx, tail(r0), xa_obj_wasm_if(64, head(r0)))
            r2 = xa_be_wasm_br_arm(bf, bi, 1, fx, tail(r1), xa_obj_wasm_else(head(r1)))
            a1 = xa_obj_wasm_end(head(r2))
            return cons((a1 if (al_truthy(tf) or al_truthy(ff)) else xa_obj_wasm_unreachable(a1)), tail(r2))

# Lower `ret vals`: primary result, extra results into $mv globals, $mvn, frame pop, return.
def xa_be_wasm_emit_ret(vals, fx, mc, acc):
    res = fx.get("res")
    r0 = (cons(acc, mc) if (res is None) else (cons(xa_be_wasm_conv(126, head(res), xa_obj_wasm_i64_const(7, acc)), mc) if (vals is None) else xa_be_wasm_op(head(vals), head(res), None, fx, mc, acc)))
    r1 = xa_be_wasm_ret_extra((None if (vals is None) else tail(vals)), 1, fx, tail(r0), head(r0))
    cnt = (1 if (vals is None) else xa_list_len(vals))
    skip_mvn = (
        (
            True
            if (res is None)
            else (
                True
                if al_num_eq(head(res), 124)
                else (
                    True
                    if al_num_eq(head(res), 125)
                    else al_or(fx.get("sv-nomv"), lambda: al_bool((not al_truthy(fx.get("mvn-obs")))))
                )
            )
        )
        if al_num_eq(cnt, 1)
        else None
    )
    e1 = (
        xa_be_wasm_fn_info("__wasm_epi1", tail(r1))
        if (al_truthy(fx.get("framed")) and
            (not al_truthy(fx.get("ssp-only"))) and
            al_num_eq(cnt, 1) and
            (not al_truthy(skip_mvn)) and
            al_truthy(xa_be_wasm_outlined_frame_p(fx, tail(r1))))
        else None
    )
    if (not (e1 is None)):
        return cons(xa_obj_wasm_return(xa_obj_wasm_call(nth(0, e1), head(r1))), tail(r1))
    elif al_truthy(skip_mvn):
        return cons(xa_obj_wasm_return(xa_be_wasm_epi(fx, tail(r1), head(r1))), tail(r1))
    else:
        return cons(
            (
                lambda __th_1:
                    (
                        lambda __th_2:
                            (
                                lambda __th_3:
                                    (lambda __th_4: xa_obj_wasm_return(__th_4))(xa_be_wasm_epi(fx, tail(r1), __th_3))
                            )(xa_obj_wasm_global_set(xa_be_wasm_g_mvn(), __th_2))
                    )(xa_obj_wasm_i32_const(cnt, __th_1))
            )(head(r1)),
            tail(r1)
        )

# Store extra results into $mv_k (as raw 64-bit words).
def xa_be_wasm_ret_extra(vals, k, fx, mc, acc):
    if ((vals is None) or (k > 7)):
        return cons(acc, mc)
    else:
        vt = xa_be_wasm_vt(xa_be_wasm_opty(head(vals), fx))
        r = xa_be_wasm_op(head(vals), (124 if al_num_eq(vt, 124) else 126), None, fx, mc, acc)
        a1 = xa_obj_wasm_global_set(xa_be_wasm_g_mv(k), (cons(189, head(r)) if al_num_eq(vt, 124) else head(r)))
        return xa_be_wasm_ret_extra(tail(vals), al_wrap((k + 1)), fx, tail(r), a1)

# After a non-tail call left a primary result of valtype pvt, convert it to this function's result and return.
def xa_be_wasm_ret_after_call(pvt, fx, mc, acc):
    res = fx.get("res")
    a1 = ((acc if (pvt is None) else xa_obj_wasm_drop(acc)) if (res is None) else (xa_be_wasm_conv(126, head(res), xa_obj_wasm_i64_const(7, acc)) if (pvt is None) else xa_be_wasm_conv(pvt, head(res), acc)))
    __th_1 = a1
    __th_2 = xa_be_wasm_epi(fx, mc, __th_1)
    return xa_obj_wasm_return(__th_2)

# Retguard code for a tailcall attribute list (0 = MV truncation only, nil = none).
def xa_be_wasm_retguard(attrs):
    return xa_be_a64_retguard_code(attrs)

# Tail call f: `return_call`, or `call` + `return` under --wasm-no-tail-call (hosts without the tail-call proposal).
def xa_be_wasm_rcall(f, mc, acc):
    if al_truthy(xa_be_wasm_o(mc, "no-tail-call")):
        return xa_obj_wasm_return(xa_obj_wasm_call(f, acc))
    else:
        return xa_obj_wasm_return_call(f, acc)

# Tail call through the closure table at type ty: `return_call_indirect`, or `call_indirect` + `return`.
def xa_be_wasm_ricall(ty, mc, acc):
    if al_truthy(xa_be_wasm_o(mc, "no-tail-call")):
        return xa_obj_wasm_return(xa_obj_wasm_call_indirect(ty, acc))
    else:
        return xa_obj_wasm_return_call_indirect(ty, acc)

# Lower tailcall / tailcall.u: wasm `return_call` (call + return under --wasm-no-tail-call) when result types
# match, O(1) guarded tailcall when `tg` is set and tail calls are enabled, else call + return.
def xa_be_wasm_emit_tailcall(tm, fx, mc, acc):
    args = xa_air_term_args(tm)
    nm = xa_air_v_callee_name(args)
    info = xa_be_wasm_fn_info(nm, mc)
    _ = (
        raise_err(("unsupported on wasm32: tail call to unknown function " + str(nm)))
        if (info is None)
        else True
    )
    res = fx.get("res")
    same = al_equal(res, xa_be_wasm_info_rvts(info))
    tg = xa_be_wasm_retguard(xa_air_term_attrs(tm))
    non_var = al_bool((not al_truthy(xa_be_wasm_variadic_p(nm, mc))))
    if (al_truthy(same) and (tg is None) and al_truthy(non_var)):
        r = xa_be_wasm_ops(tail(args), xa_be_wasm_info_pvts(info), fx, mc, acc)
        if al_truthy(xa_be_wasm_o(tail(r), "no-tail-call")):
            return cons(
                (
                    lambda __th_1:
                        (
                            lambda __th_2:
                                (lambda __th_3: xa_obj_wasm_return(__th_3))(xa_be_wasm_epi(fx, tail(r), __th_2))
                        )(xa_obj_wasm_call(nth(0, info), __th_1))
                )(head(r)),
                tail(r)
            )
        else:
            return cons(xa_obj_wasm_return_call(nth(0, info), xa_be_wasm_epi(fx, tail(r), head(r))), tail(r))
    elif (al_truthy(same) and
        (not (tg is None)) and
        al_truthy(non_var) and
        (not al_truthy(xa_be_wasm_o(mc, "no-tail-call"))) and
        al_equal(res, [126]) and
        al_truthy(xa_be_wasm_has_tg_p(mc))):
        a0 = xa_be_wasm_asm(acc, gget(xa_be_wasm_g_tg_ssp()), xa_be_wasm_tg_after_ssp(fx), op(81), if_(64))
        r1 = xa_be_wasm_ops(tail(args), xa_be_wasm_info_pvts(info), fx, mc, a0)
        a1 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (lambda __th_4: xa_obj_wasm_end(__th_4))(xa_obj_wasm_return_call(nth(0, info), __th_3))
                        )(xa_be_wasm_tg_upd(tg, __th_2))
                )(xa_be_wasm_epi(fx, tail(r1), __th_1))
        )(head(r1))
        r2 = xa_be_wasm_ops(tail(args), xa_be_wasm_info_pvts(info), fx, tail(r1), a1)
        a2 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        xa_be_wasm_tg_owner_exit(fx, tail(r2), __th_4)
                                )(xa_obj_wasm_call(nth(0, info), __th_3))
                        )(xa_be_wasm_tg_owner_enter(tg, fx, __th_2))
                )(xa_be_wasm_epi(fx, tail(r2), __th_1))
        )(head(r2))
        return cons(a2, tail(r2))
    else:
        cr = xa_be_wasm_emit_call_core(nm, tail(args), fx, mc, acc)
        return cons(
            xa_be_wasm_guard_ret(tg, nth(2, cr), fx, nth(1, cr), xa_be_wasm_call_legacy(info, nth(0, cr))),
            nth(1, cr)
        )

# Apply an optional return guard to the call result on the stack, then return it.
def xa_be_wasm_guard_ret(tg, pvt, fx, mc, acc):
    if ((tg is None) or (pvt is None)):
        return xa_be_wasm_ret_after_call(pvt, fx, mc, acc)
    else:
        a1 = (
            acc
            if al_num_eq(tg, 0)
            else (
                lambda __th_1:
                    (
                        lambda __th_2:
                            (
                                lambda __th_3:
                                    xa_obj_wasm_call(nth(0, xa_be_wasm_fn_info("rt_wasm_retguard", mc)), __th_3)
                            )(xa_obj_wasm_i64_const(tg, __th_2))
                    )(xa_be_wasm_conv(pvt, 126, __th_1))
            )(acc)
        )
        __th_1 = a1
        __th_2 = xa_obj_wasm_i32_const(1, __th_1)
        __th_3 = xa_obj_wasm_global_set(xa_be_wasm_g_mvn(), __th_2)
        return xa_be_wasm_ret_after_call((pvt if al_num_eq(tg, 0) else 126), fx, mc, __th_3)

# Stage a tail-call handoff. The thunk consumes this buffer before the next safepoint.
def xa_be_wasm_stage_tail(args, j, fx, mc, acc):
    if (args is None):
        return cons(acc, mc)
    else:
        a0 = xa_be_wasm_addr32("rt_wasm_tail_argv", (8 * j), acc)
        r = xa_be_wasm_op(head(args), 126, None, fx, mc, a0)
        return xa_be_wasm_stage_tail(tail(args), al_wrap((j + 1)), fx, tail(r), xa_obj_wasm_mem(55, 3, 0, head(r)))

# Lower tailcall.clo: true `return_call_indirect` (including O(1) guarded chains), or guarded call + return.
def xa_be_wasm_emit_tailcall_clo(tm, fx, mc, acc):
    args = xa_air_term_args(tm)
    cargs = tail(args)
    tg = xa_be_wasm_retguard(xa_air_term_attrs(tm))
    argc = xa_list_len(cargs)
    can_tc = (
        al_bool((not al_truthy(xa_be_wasm_o(mc, "no-tail-call")))) and
        (al_bool((argc <= 1024)) and al_equal(fx.get("res"), [126]))
    )
    tail_p = (al_bool((tg is None)) if al_truthy(can_tc) else None)
    tg_tc = ((xa_be_wasm_has_tg_p(mc) if (not (tg is None)) else None) if al_truthy(can_tc) else None)
    r1 = (
        xa_be_wasm_stage_tail(cargs, 0, fx, mc, acc)
        if (al_truthy(tail_p) or al_truthy(tg_tc))
        else xa_be_wasm_stage(cargs, 0, fx, mc, acc)
    )
    r2 = xa_be_wasm_clo_callee(
        head(args),
        argc,
        (tail_p if al_truthy(tail_p) else tg_tc),
        fx,
        tail(r1),
        head(r1)
    )
    if al_truthy(tail_p):
        return cons(
            xa_be_wasm_ricall(xa_be_wasm_clo_type(), tail(r2), xa_be_wasm_epi(fx, tail(r2), head(r2))),
            tail(r2)
        )
    elif al_truthy(tg_tc):
        ta = fx.get("ta")
        ti2 = fx.get("ti2")
        cty = xa_be_wasm_clo_type()
        return cons(
            xa_be_wasm_asm(
                head(r2),
                lset(ti2),
                op(26),
                op(26),
                op(26),
                xa_be_wasm_epi(fx, tail(r2)),
                gget(xa_be_wasm_g_tg_ssp()),
                gget(xa_be_wasm_g_ssp()),
                op(81),
                if_(64),
                xa_be_wasm_tg_upd(tg),
                lget(ta),
                xa_be_wasm_addr32("rt_wasm_tail_argv", 0),
                i32(argc),
                lget(ti2),
                xa_obj_wasm_return_call_indirect(cty),
                end(),
                xa_be_wasm_tg_owner_enter(tg, fx),
                lget(ta),
                xa_be_wasm_addr32("rt_wasm_tail_argv", 0),
                i32(argc),
                lget(ti2),
                xa_obj_wasm_call_indirect(cty),
                xa_be_wasm_tg_owner_exit(fx, tail(r2))
            ),
            tail(r2)
        )
    else:
        return cons(
            xa_be_wasm_guard_ret(tg, 126, fx, tail(r2), xa_obj_wasm_call_indirect(xa_be_wasm_clo_type(), head(r2))),
            tail(r2)
        )

# Map a trap kind to its runtime error routine.
def xa_be_wasm_trap_fn(kind):
    if al_equal(kind, "user_str"):
        return "rt_wasm_error_str"
    else:
        return xa_be_a64_trap_label(kind)

# Lower a block's terminator at the outer level of its structured body.
def xa_be_wasm_lower_term(tm, bi, fx, mc, acc):
    op = str(xa_air_term_op(tm))
    args = xa_air_term_args(tm)
    if al_equal(op, "jump"):
        return xa_be_wasm_edge(head(args), bi, 0, fx, mc, acc)
    elif al_equal(op, "br"):
        return xa_be_wasm_emit_br(args, bi, fx, mc, acc)
    elif al_equal(op, "switch"):
        return xa_be_wasm_emit_switch(args, bi, 0, fx, mc, acc)
    elif al_equal(op, "ret"):
        res = fx.get("res")
        if (not pairp(tail(res))):
            return xa_be_wasm_emit_ret(args, fx, mc, acc)
        else:
            r = xa_be_wasm_ops(args, res, fx, mc, acc)
            return cons(xa_obj_wasm_return(xa_be_wasm_epi(fx, tail(r), head(r))), tail(r))
    elif (al_equal(op, "tailcall") or al_equal(op, "tailcall.u")):
        return xa_be_wasm_emit_tailcall(tm, fx, mc, acc)
    elif al_equal(op, "tailcall.rt"):
        return xa_be_wasm_emit_tailcall(tm, fx, mc, acc)
    elif al_equal(op, "tailcall.clo"):
        return xa_be_wasm_emit_tailcall_clo(tm, fx, mc, acc)
    elif al_equal(op, "trap"):
        kind = str(xa_air_v_op_arg1(head(args)))
        if al_equal(kind, "user"):
            targs = tail(args)
            r = xa_be_wasm_stage(targs, 0, fx, mc, acc)
            return cons(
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
                                                        xa_obj_wasm_unreachable(__th_5)
                                                )(xa_obj_wasm_call(nth(0, xa_be_wasm_fn_info("rt_b_error", tail(r))), __th_4))
                                        )(xa_obj_wasm_op(173, __th_3))
                                )(xa_be_wasm_argv32(fx, __th_2))
                        )(xa_obj_wasm_i64_const(xa_list_len(targs), __th_1))
                )(head(r)),
                tail(r)
            )
        else:
            fnm = xa_be_wasm_trap_fn(kind)
            info = xa_be_wasm_fn_info(fnm, mc)
            _ = (raise_err(("unsupported on wasm32: trap stub " + fnm)) if (info is None) else True)
            np = xa_list_len(nth(1, info))
            r = xa_be_wasm_ops(xa_be_wasm_take_pad(tail(args), np, None), xa_be_wasm_info_pvts(info), fx, mc, acc)
            a1 = xa_obj_wasm_call(nth(0, info), head(r))
            a2 = (a1 if (xa_be_wasm_info_rvt(info) is None) else xa_obj_wasm_drop(a1))
            return cons(xa_obj_wasm_unreachable(a2), tail(r))
    elif al_equal(op, "unreachable"):
        return cons(
            xa_obj_wasm_unreachable(xa_obj_wasm_call(nth(0, xa_be_wasm_fn_info("rt_err_type", mc)), acc)),
            mc
        )
    else:
        raise RuntimeError(("unsupported on wasm32: AIR terminator " + op))

# True when a switch edge `bref` has no edge args and a direct Wasm label depth (forward incl. `bi + 1`, or structured loop).
# local
def xa_be_wasm_sw_direct_p(bref, bi, fx):
    j = xa_be_wasm_edge_idx(bref, fx)
    return (
        al_bool((xa_air_v_op_arg2(bref) is None)) and
        (al_bool((j > bi)) or (al_bool((not (fx.get("lstack") is None))) and al_bool((j <= bi))))
    )

# Compute the Wasm branch depth of direct switch edge `bref` from block `bi` at extra nesting `d`.
# local
def xa_be_wasm_sw_depth(bref, bi, d, fx):
    j = xa_be_wasm_edge_idx(bref, fx)
    if (j <= bi):
        return xa_be_wasm_scfg_depth(sym("loop"), j, d, fx.get("lstack"))
    else:
        return xa_be_wasm_fwd_depth(bi, j, d, fx)

# Scan switch arms for `br_table` eligibility: returns `(list km min-k max-k)` or nil.
# local
def xa_be_wasm_sw_scan(arms, valp, bi, fx, km, lo, hi):
    if (arms is None):
        if ((al_len(km) >= 4) and
            (not (lo is None)) and
            (not (hi is None)) and
            ((hi - lo) <= 255) and
            ((hi - lo) <= al_wrap((3 * al_len(km))))):
            return [km, lo, hi]
        else:
            return None
    else:
        arm = head(arms)
        key = xa_air_v_op_arg1(arm)
        bref = xa_air_v_op_arg2(arm)
        if (numberp(key) and
            (not f64p(key)) and
            ((not al_truthy(valp)) or al_truthy(xa_be_a64_fixnum_fits(key))) and
            al_truthy(xa_be_wasm_sw_direct_p(bref, bi, fx))):
            km2 = (map_put(km, key, bref) if (km.get(key) is None) else km)
            lo2 = (key if ((lo is None) or (key < lo)) else lo)
            hi2 = (key if ((hi is None) or (key > hi)) else hi)
            return xa_be_wasm_sw_scan(tail(arms), valp, bi, fx, km2, lo2, hi2)
        else:
            return None

# Build dense `br_table` depth list for keys `k .. hi` in order, using `def-d` for gaps.
# local
def xa_be_wasm_sw_depths(k, hi, km, bi, d2, def_d, fx, acc):
    if (k > hi):
        return reverse(acc)
    else:
        bref = km.get(k)
        dp = (def_d if (bref is None) else xa_be_wasm_sw_depth(bref, bi, d2, fx))
        return xa_be_wasm_sw_depths((k + 1), hi, km, bi, d2, def_d, fx, cons(dp, acc))

# Emit O(1) `br_table` dispatch for dense integer or tagged-fixnum `switch` (using `i64.rotr 3` for `val` tags).
# local
def xa_be_wasm_sw_emit_table(scrut, valp, plan, dflt, bi, d, fx, mc, acc):
    km = nth(0, plan)
    lo = nth(1, plan)
    hi = nth(2, plan)
    span = (hi - lo)
    dir_def = xa_be_wasm_sw_direct_p(dflt, bi, fx)
    d2 = (d if al_truthy(dir_def) else al_wrap((d + 1)))
    def_d = (xa_be_wasm_sw_depth(dflt, bi, d, fx) if al_truthy(dir_def) else 0)
    depths = xa_be_wasm_sw_depths(lo, hi, km, bi, d2, def_d, fx, None)
    ta = fx.get("ta")
    a0 = (acc if al_truthy(dir_def) else xa_obj_wasm_block(64, acc))
    r0 = xa_be_wasm_op(scrut, 126, None, fx, mc, a0)
    base = ((lo * 8) if al_truthy(valp) else lo)
    a1 = (head(r0) if al_num_eq(base, 0) else cons(125, xa_obj_wasm_i64_const(base, head(r0))))
    a2 = (cons(138, xa_obj_wasm_i64_const(3, a1)) if al_truthy(valp) else a1)
    a3 = xa_be_wasm_asm(
        a2,
        ltee(ta),
        i64(span),
        op(86),
        xa_obj_wasm_br_if(def_d),
        lget(ta),
        op(167),
        xa_obj_wasm_br_table(depths, def_d)
    )
    if al_truthy(dir_def):
        return cons(a3, tail(r0))
    else:
        return xa_be_wasm_edge(dflt, bi, d, fx, tail(r0), xa_obj_wasm_end(a3))

# Lower `switch scrut arm... default`: O(1) `br_table` for dense integer/fixnum tables, else compare chain.
def xa_be_wasm_emit_switch(args, bi, d, fx, mc, acc):
    scrut = head(args)
    rev_rest = reverse(tail(args))
    dflt = head(rev_rest)
    arms = reverse(tail(rev_rest))
    valp = al_equal(xa_be_wasm_opty(scrut, fx), "val")
    plan = xa_be_wasm_sw_scan(arms, valp, bi, fx, {}, None, None)
    if (not (plan is None)):
        return xa_be_wasm_sw_emit_table(scrut, valp, plan, dflt, bi, d, fx, mc, acc)
    else:
        return xa_be_wasm_switch_arms(scrut, valp, arms, dflt, bi, d, fx, mc, acc)

# Emit each switch arm test (direct `br_if` when arm has no edge args), then the default edge.
def xa_be_wasm_switch_arms(scrut, valp, arms, dflt, bi, d, fx, mc, acc):
    if (arms is None):
        return xa_be_wasm_edge(dflt, bi, d, fx, mc, acc)
    else:
        arm = head(arms)
        key = xa_air_v_op_arg1(arm)
        bref = xa_air_v_op_arg2(arm)
        r0 = xa_be_wasm_op(scrut, 126, None, fx, mc, acc)
        r1 = (xa_be_wasm_sym_const(key, tail(r0), head(r0)) if stringp(key) else (xa_be_wasm_int_val(key, tail(r0), head(r0)) if al_truthy(valp) else cons(xa_obj_wasm_i64_const(key, head(r0)), tail(r0))))
        if al_truthy(xa_be_wasm_brif_p(bref, bi, fx)):
            return xa_be_wasm_switch_arms(scrut, valp, tail(arms), dflt, bi, d, fx, tail(r1), xa_be_wasm_brif(bref, bi, d, fx, cons(81, head(r1))))
        else:
            r2 = xa_be_wasm_edge(bref, bi, al_wrap((d + 1)), fx, tail(r1), xa_obj_wasm_if(64, cons(81, head(r1))))
            return xa_be_wasm_switch_arms(scrut, valp, tail(arms), dflt, bi, d, fx, tail(r2), xa_obj_wasm_end(head(r2)))

# Ops the lowering dispatcher implements (used by the fail-closed pre-scan).
def xa_be_wasm_op_supported_p(op):
    return (
        True
        if al_equal(op, "h.const")
        else (
            True
            if al_equal(op, "h.refine")
            else (
                True
                if al_equal(op, "h.clo.new")
                else (
                    True
                    if al_equal(op, "h.arena.enter")
                    else (
                        True
                        if al_equal(op, "h.arena.exit")
                        else (
                            True
                            if al_equal(op, "h.mv.call")
                            else (
                                True
                                if al_equal(op, "call")
                                else (
                                    True
                                    if al_equal(op, "call.u")
                                    else (
                                        True
                                        if al_equal(op, "call.rt")
                                        else (
                                            True
                                            if al_equal(op, "call.clo")
                                            else (
                                                True
                                                if al_equal(op, "call.ext")
                                                else (
                                                    True
                                                    if al_equal(op, "call.ext.raw")
                                                    else (
                                                        True
                                                        if al_equal(op, "v.load")
                                                        else (
                                                            True
                                                            if al_equal(op, "v.store")
                                                            else (
                                                                True
                                                                if al_equal(op, "v.zeroupper")
                                                                else al_or(
                                                                    xa_be_wasm_simd_op_p(op),
                                                                    lambda: (
                                                                        al_bool((al_len(op) >= 2)) and
                                                                        (
                                                                            al_equal(al_sub(op, 0, 2), "l.") and
                                                                            (
                                                                                al_bool((not (xa_air_op_info(op) is None))) and
                                                                                (
                                                                                    al_bool((not al_equal(op, "l.alloca.dyn"))) and
                                                                                    (
                                                                                        al_bool((not al_equal(op, "l.load.vol"))) and
                                                                                        (al_bool((not al_equal(op, "l.store.vol"))) and al_bool((not al_equal(op, "l.isa"))))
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

# Return an "unsupported on wasm32" message for the first unsupported construct of a function, or nil.
def xa_be_wasm_fn_unsup(fn, mc):
    blks = xa_air_fn_blocks(fn)
    return xa_be_wasm_unsup_blks(blks, 0, xa_air_v_nblks(blks), mc)

# Scan blocks for unsupported constructs.
def xa_be_wasm_unsup_blks(blks, i, n, mc):
    if (i >= n):
        return None
    else:
        b = xa_air_v_blk_at(blks, i)
        insts = xa_air_blk_insts(b)
        m1 = xa_be_wasm_unsup_insts(insts, 0, xa_air_v_ninsts(insts), mc)
        if (not (m1 is None)):
            return m1
        else:
            m2 = xa_be_wasm_unsup_term(xa_air_blk_term(b), mc)
            if (not (m2 is None)):
                return m2
            else:
                return xa_be_wasm_unsup_blks(blks, al_wrap((i + 1)), n, mc)

# Format a user-facing reason for calling a native-only runtime routine on wasm32.
def xa_be_wasm_unsup_rt_msg(nm, kind):
    if al_equal(nm, "rt_b_xa_try"):
        return "xa-try"
    else:
        return (kind + " to native-only routine " + str(nm))

# Scan instructions for unsupported constructs.
def xa_be_wasm_unsup_insts(insts, i, n, mc):
    if (i >= n):
        return None
    else:
        ins = xa_air_v_inst_at(insts, i)
        op = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        m = (("AIR-L op " + op) if (not al_truthy(xa_be_wasm_op_supported_p(op))) else (("SIMD op " + op + " under --wasm-no-simd") if (al_truthy(xa_be_wasm_vop_p(op)) and
            (not al_equal(op, "v.zeroupper")) and
            al_truthy(xa_be_wasm_o(mc, "no-simd"))) else ((op + " of a vector that is not 128 bits wide") if (al_truthy(xa_be_wasm_vop_p(op)) and
            al_truthy(xa_be_wasm_v_wide_p(op, args, xa_air_inst_dsts(ins)))) else ("native hardware I/O fence" if (al_equal(op, "l.fence") and al_truthy(xa_air_v_io_fence_ord(args, xa_air_inst_attrs(ins)))) else (("native-only call.ext.raw " + str(xa_air_v_op_arg1(head(args)))) if al_equal(op, "call.ext.raw") else ((
            lambda s:
                (
                    lambda imp:
                        (
                            ("undeclared or mismatched host import " + s)
                            if ((imp is None) or
                                (not al_num_eq(xa_air_v_op_arg1(nth(1, args)), 0)) or
                                (not al_num_eq(xa_list_len(tail(tail(args))), xa_list_len(nth(1, imp)))))
                            else None
                        )
                )(mc.get("imports").get(s))
        )(str(xa_air_v_op_arg1(head(args)))) if al_equal(op, "call.ext") else ((
            lambda nm:
                (xa_be_wasm_unsup_rt_msg(nm, "call") if (xa_be_wasm_fn_info(nm, mc) is None) else None)
        )(xa_air_v_callee_name(args)) if (al_equal(op, "call") or al_equal(op, "call.u") or al_equal(op, "call.rt")) else ((
            lambda s:
                (
                    ("address of native-only symbol " + s)
                    if ((xa_be_wasm_code_lbl_name(s, mc) is None) and
                        (not al_truthy(xa_be_wasm_data_lbl_known_p(s, mc))))
                    else None
                )
        )(str(xa_air_v_op_arg1(head(args)))) if al_equal(op, "l.sym.addr") else ((
            ("closure of " + xa_air_v_callee_name(args))
            if (xa_be_x64_clo_lbl(xa_air_v_callee_name(args), mc.get("flm-any")) is None)
            else None
        ) if (al_equal(op, "h.clo.new") and (tail(args) is None)) else None)))))))))
        if (not (m is None)):
            return m
        else:
            return xa_be_wasm_unsup_insts(insts, al_wrap((i + 1)), n, mc)

# Scan a terminator for unsupported constructs.
def xa_be_wasm_unsup_term(tm, mc):
    if (tm is None):
        return None
    else:
        op = str(xa_air_term_op(tm))
        args = xa_air_term_args(tm)
        if (al_equal(op, "jump") or
            al_equal(op, "br") or
            al_equal(op, "switch") or
            al_equal(op, "ret") or
            al_equal(op, "unreachable") or
            al_equal(op, "tailcall.clo")):
            return None
        elif (al_equal(op, "tailcall") or al_equal(op, "tailcall.u") or al_equal(op, "tailcall.rt")):
            nm = xa_air_v_callee_name(args)
            if (xa_be_wasm_fn_info(nm, mc) is None):
                return xa_be_wasm_unsup_rt_msg(nm, "tail call")
            else:
                return None
        elif al_equal(op, "trap"):
            kind = str(xa_air_v_op_arg1(head(args)))
            if (al_equal(kind, "user") or (not (xa_be_wasm_fn_info(xa_be_wasm_trap_fn(kind), mc) is None))):
                return None
            else:
                return ("trap stub " + xa_be_wasm_trap_fn(kind))
        else:
            return ("AIR terminator " + op)

# Is `s` a data label the image will define (runtime/user data, cmod-interned labels, or wasm pseudo labels)?
def xa_be_wasm_data_lbl_known_p(s, mc):
    return al_bool((not (mc.get("data-lbls").get(s) is None)))

# Assign wasm locals: params first, then block params and instruction destinations, returning (loc lvt next ltypes-rev).
def xa_be_wasm_assign_locals(blks, i, n, loc, lvt, next, lts):
    if (i >= n):
        return [loc, lvt, next, lts]
    else:
        b = xa_air_v_blk_at(blks, i)
        r1 = (
            [loc, lvt, next, lts]
            if al_num_eq(i, 0)
            else xa_be_wasm_assign_params(xa_air_blk_params(b), loc, lvt, next, lts)
        )
        insts = xa_air_blk_insts(b)
        r2 = xa_be_wasm_assign_dsts(insts, 0, xa_air_v_ninsts(insts), nth(0, r1), nth(1, r1), nth(2, r1), nth(3, r1))
        return xa_be_wasm_assign_locals(blks, al_wrap((i + 1)), n, nth(0, r2), nth(1, r2), nth(2, r2), nth(3, r2))

# Assign locals to block parameters.
def xa_be_wasm_assign_params(ps, loc, lvt, next, lts):
    if (ps is None):
        return [loc, lvt, next, lts]
    else:
        nm = xa_air_v_param_name(head(ps))
        vt = xa_be_wasm_vt(xa_air_v_param_type(head(ps)))
        if (not (loc.get(nm) is None)):
            return xa_be_wasm_assign_params(tail(ps), loc, lvt, next, lts)
        else:
            return xa_be_wasm_assign_params(tail(ps), map_put(loc, nm, next), map_put(lvt, nm, vt), al_wrap((next + 1)), cons(vt, lts))

# Assign locals to instruction destinations of a block.
def xa_be_wasm_assign_dsts(insts, i, n, loc, lvt, next, lts):
    if (i >= n):
        return [loc, lvt, next, lts]
    else:
        r = xa_be_wasm_assign_dlist(xa_air_inst_dsts(xa_air_v_inst_at(insts, i)), loc, lvt, next, lts)
        return xa_be_wasm_assign_dsts(insts, al_wrap((i + 1)), n, nth(0, r), nth(1, r), nth(2, r), nth(3, r))

# Assign locals to one destination list.
def xa_be_wasm_assign_dlist(ds, loc, lvt, next, lts):
    if (ds is None):
        return [loc, lvt, next, lts]
    else:
        nm = xa_air_v_dst_name(head(ds))
        vt = xa_be_wasm_vt(xa_air_v_param_type(head(ds)))
        if (not (loc.get(nm) is None)):
            return xa_be_wasm_assign_dlist(tail(ds), loc, lvt, next, lts)
        else:
            return xa_be_wasm_assign_dlist(tail(ds), map_put(loc, nm, next), map_put(lvt, nm, vt), al_wrap((next + 1)), cons(vt, lts))

# Seed param locals (function params, aliased by the entry block's parameter names).
def xa_be_wasm_seed_params(fps, eps, i, loc, lvt):
    if (fps is None):
        return cons(loc, lvt)
    else:
        vt = xa_be_wasm_vt(xa_air_v_param_type(head(fps)))
        l1 = map_put(loc, xa_air_v_param_name(head(fps)), i)
        v1 = map_put(lvt, xa_air_v_param_name(head(fps)), vt)
        l2 = (map_put(l1, xa_air_v_param_name(head(eps)), i) if pairp(eps) else l1)
        v2 = (map_put(v1, xa_air_v_param_name(head(eps)), vt) if pairp(eps) else v1)
        return xa_be_wasm_seed_params(tail(fps), (tail(eps) if pairp(eps) else None), al_wrap((i + 1)), l2, v2)

# Peak stage-slot need of one instruction.
def xa_be_wasm_inst_stage(ins, mc):
    op = str(xa_air_inst_op(ins))
    args = xa_air_inst_args(ins)
    if (al_equal(op, "call.clo") or al_equal(op, "h.mv.call")):
        return al_wrap((xa_list_len(args) - 1))
    elif (al_equal(op, "call.rt") or al_equal(op, "call") or al_equal(op, "call.u")):
        if al_truthy(xa_be_wasm_variadic_p(xa_air_v_callee_name(args), mc)):
            return al_wrap((xa_list_len(args) - 1))
        else:
            return 0
    elif al_equal(op, "h.arena.exit"):
        if (xa_list_len(xa_air_inst_dsts(ins)) > 1):
            return xa_list_len(args)
        else:
            return 0
    else:
        return 0

# Peak stage-slot need of a terminator.
def xa_be_wasm_term_stage(tm, mc):
    if (tm is None):
        return 0
    else:
        op = str(xa_air_term_op(tm))
        args = xa_air_term_args(tm)
        if al_equal(op, "tailcall.clo"):
            return al_wrap((xa_list_len(args) - 1))
        elif (al_equal(op, "tailcall.rt") or al_equal(op, "tailcall") or al_equal(op, "tailcall.u")):
            if al_truthy(xa_be_wasm_variadic_p(xa_air_v_callee_name(args), mc)):
                return al_wrap((xa_list_len(args) - 1))
            else:
                return 0
        elif (al_equal(op, "trap") and al_equal(str(xa_air_v_op_arg1(head(args))), "user")):
            return al_wrap((xa_list_len(args) - 1))
        else:
            return 0

# True when terminator `tm` lowers to a Wasm `call`/`call_indirect` (not `return_call*`) that keeps the caller's
# engine frame live on the native stack (under `--wasm-no-tail-call`, retguard, return-valtype mismatch, variadic
# callee, or `tailcall.clo` with >1024 args / non-i64 return).
def xa_be_wasm_term_calls_p(tm, fn_res, mc):
    if (tm is None):
        return None
    else:
        op = str(xa_air_term_op(tm))
        if (al_equal(op, "tailcall") or al_equal(op, "tailcall.u") or al_equal(op, "tailcall.rt")):
            nm = xa_air_v_callee_name(xa_air_term_args(tm))
            info = (xa_be_wasm_fn_info(nm, mc) if stringp(nm) else None)
            tg = xa_be_wasm_retguard(xa_air_term_attrs(tm))
            return al_bool((not ((not al_truthy(xa_be_wasm_o(mc, "no-tail-call"))) and
                (not (info is None)) and
                (tg is None) and
                al_equal(fn_res, xa_be_wasm_info_rvts(info)) and
                (not al_truthy(xa_be_wasm_variadic_p(nm, mc))))))
        elif al_equal(op, "tailcall.clo"):
            args = xa_air_term_args(tm)
            tg = xa_be_wasm_retguard(xa_air_term_attrs(tm))
            argc = al_wrap((xa_list_len(args) - 1))
            return al_or(
                xa_be_wasm_o(mc, "no-tail-call"),
                lambda: (
                    al_bool((not (tg is None))) or
                    (al_bool((argc > 1024)) or al_bool((not al_equal(fn_res, [126]))))
                )
            )
        else:
            return None

# Scan a function for stage need, alloca offsets (16-byte aligned), fp.get use and non-tail calls:
# (S R alloca-map fp-p calls-p).
def xa_be_wasm_scan_fn(blks, i, n, fn_res, mc, s, r, am, fpp, cp):
    if (i >= n):
        return [s, r, am, fpp, cp]
    else:
        b = xa_air_v_blk_at(blks, i)
        insts = xa_air_blk_insts(b)
        tm = xa_air_blk_term(b)
        res = xa_be_wasm_scan_insts(insts, 0, xa_air_v_ninsts(insts), mc, s, r, am, fpp, cp)
        s2 = (lambda ts: (ts if (ts > nth(0, res)) else nth(0, res)))(xa_be_wasm_term_stage(tm, mc))
        cp2 = al_or(nth(4, res), lambda: xa_be_wasm_term_calls_p(tm, fn_res, mc))
        return xa_be_wasm_scan_fn(blks, al_wrap((i + 1)), n, fn_res, mc, s2, nth(1, res), nth(2, res), nth(3, res), cp2)

# Shadow-stack bytes a function that makes calls reserves for its own engine frame: 10 bytes per wasm param or local
# plus 128, 16-aligned. V8's baseline frames measure about 8.3 bytes per local, so the 960 KiB above the red zone
# holds less recursion than V8's default 984 KiB stack, and deep Alien recursion raises the recoverable Stack overflow
# error before the engine could raise an uncatchable RangeError that skips every export-c cleanup.
def xa_be_wasm_native_reserve(nvars):
    return xa_be_wasm_align(al_wrap((al_wrap((10 * nvars)) + 128)), 16)

# Scan blocks `i..n-1` of a `nogc` function for bounded-depth `nat-leaf` eligibility given already-proven `ok-callees`:
# returns `(ok-p . tail-callees)`. Every non-tail call must target a noreturn trap, `rt_wasm_*`, or `ok-callees`.
# local
def xa_be_wasm_nl_blk_calls_ok_p(insts, i, n, ok_callees):
    if (i >= n):
        return True
    else:
        ins = xa_air_v_inst_at(insts, i)
        op = str(xa_air_inst_op(ins))
        if (not al_truthy(xa_be_a64_ev_call_op_p(op))):
            return xa_be_wasm_nl_blk_calls_ok_p(insts, al_wrap((i + 1)), n, ok_callees)
        else:
            nm = (
                xa_air_v_callee_name(xa_air_inst_args(ins))
                if (al_equal(op, "call") or al_equal(op, "call.u") or al_equal(op, "call.rt"))
                else None
            )
            if (stringp(nm) and
                (((not (ok_callees is None)) and (not (ok_callees.get(nm) is None))) or
                    (al_equal(op, "call.rt") and
                        (al_truthy(xa_be_a64_csp_ev_noreturn_p(nm)) or
                            ((al_len(nm) >= 8) and
                                al_equal(al_sub(nm, 0, 8), "rt_wasm_") and
                                (not al_equal(nm, "rt_wasm_retguard")) and
                                (not al_equal(nm, "rt_wasm_retguard_state"))))))):
                return xa_be_wasm_nl_blk_calls_ok_p(insts, al_wrap((i + 1)), n, ok_callees)
            else:
                return None

# Scan blocks `i..n-1` of a `nogc` function for `nat-leaf` eligibility: returns `(ok-p . tail-callees)`.
# local
def xa_be_wasm_nl_scan_blks(blks, i, n, known, ok_callees, ok, tc):
    if ((not al_truthy(ok)) or (i >= n)):
        return cons(ok, tc)
    else:
        b = xa_air_v_blk_at(blks, i)
        insts = xa_air_blk_insts(b)
        if (not al_truthy(xa_be_wasm_nl_blk_calls_ok_p(insts, 0, xa_air_v_ninsts(insts), ok_callees))):
            return cons(None, None)
        else:
            tm = xa_air_blk_term(b)
            top = ("" if (tm is None) else str(xa_air_term_op(tm)))
            if (al_equal(top, "tailcall") or al_equal(top, "tailcall.u") or al_equal(top, "tailcall.rt")):
                nm = xa_air_v_callee_name(xa_air_term_args(tm))
                if (not stringp(nm)):
                    return cons(None, None)
                elif (al_equal(top, "tailcall.rt") and al_truthy(xa_be_a64_csp_ev_noreturn_p(nm))):
                    return xa_be_wasm_nl_scan_blks(blks, al_wrap((i + 1)), n, known, ok_callees, ok, tc)
                elif (not (known.get(nm) is None)):
                    return xa_be_wasm_nl_scan_blks(blks, al_wrap((i + 1)), n, known, ok_callees, ok, cons(nm, tc))
                else:
                    return cons(None, None)
            elif (al_equal(top, "jump") or
                al_equal(top, "br") or
                al_equal(top, "br.cond") or
                al_equal(top, "switch") or
                al_equal(top, "trap") or
                al_equal(top, "unreachable") or
                al_equal(top, "ret") or
                al_equal(top, "ret.u")):
                return xa_be_wasm_nl_scan_blks(blks, al_wrap((i + 1)), n, known, ok_callees, ok, tc)
            else:
                return cons(None, None)

# Seed `nat-leaf` candidate map and reverse tail-call edges over all functions `fns` for one bounded-depth layer.
# local
def xa_be_wasm_nl_seed(fns, nogc, ok_callees, bad, rev):
    if (fns is None):
        return cons(bad, rev)
    else:
        f = head(fns)
        nm = xa_air_fn_name(f)
        if (nogc.get(nm) is None):
            return xa_be_wasm_nl_seed(tail(fns), nogc, ok_callees, cons(nm, bad), rev)
        else:
            blks = xa_air_fn_blocks(f)
            r = xa_be_wasm_nl_scan_blks(blks, 0, xa_air_v_nblks(blks), nogc, ok_callees, True, None)
            if al_truthy(head(r)):
                return xa_be_wasm_nl_seed(tail(fns), nogc, ok_callees, bad, xa_be_wasm_gc_add_callers(tail(r), nm, rev))
            else:
                return xa_be_wasm_nl_seed(tail(fns), nogc, ok_callees, cons(nm, bad), rev)

# Compute one bounded-depth `nat-leaf` layer from already-proven lower-layer set `ok-callees`.
# local
def xa_be_wasm_nl_layer(fns, nogc, ok_callees):
    sd = xa_be_wasm_nl_seed(fns, nogc, ok_callees, None, {})
    bad_m = xa_be_wasm_gc_close(head(sd), tail(sd), {})
    return xa_be_wasm_gc_complement(fns, bad_m, {})

# Compute the inter-procedural bounded-depth `nat-leaf` set: `nogc` functions executing in O(1) engine stack depth
# (acyclic non-tail call DAG of depth <= 2, closed under tailcalls). Callers calling only `nat-leaf` need no stack guard.
def xa_be_wasm_nat_leaf_set(fns, nogc):
    __th_1 = xa_be_wasm_nl_layer(fns, nogc, {})
    __th_2 = xa_be_wasm_nl_layer(fns, nogc, __th_1)
    return xa_be_wasm_nl_layer(fns, nogc, __th_2)

# Scan instructions of one block (see xa-be-wasm-scan-fn).
def xa_be_wasm_scan_insts(insts, i, n, mc, s, r, am, fpp, cp):
    if (i >= n):
        return [s, r, am, fpp, cp]
    else:
        ins = xa_air_v_inst_at(insts, i)
        op = str(xa_air_inst_op(ins))
        st = xa_be_wasm_inst_stage(ins, mc)
        s1 = (st if (st > s) else s)
        alloca_p = al_equal(op, "l.alloca")
        asz = (
            (
                lambda a0:
                    xa_be_wasm_align((xa_air_v_op_arg1(a0) if al_eq(xa_air_v_op_tag(a0), sym("imm-i")) else 8), 16)
            )(head(xa_air_inst_args(ins)))
            if al_truthy(alloca_p)
            else 0
        )
        am1 = (map_put(am, xa_air_v_dst_name(head(xa_air_inst_dsts(ins))), r) if al_truthy(alloca_p) else am)
        return xa_be_wasm_scan_insts(insts, al_wrap((i + 1)), n, mc, s1, al_wrap((r + asz)), am1, (fpp if al_truthy(fpp) else al_equal(op, "l.fp.get")), (cp if al_truthy(cp) else xa_be_a64_ev_call_op_p(op)))

# Map block index -> parameter names (entry block uses its own parameter names, aliased to function params).
def xa_be_wasm_bparams(blks, i, n, m):
    if (i >= n):
        return m
    else:
        return xa_be_wasm_bparams(blks, al_wrap((i + 1)), n, map_put(m, i, xa_be_x64_leaf_names(xa_air_blk_params(xa_air_v_blk_at(blks, i)), None)))

# Mark forward targets that need a label and backward targets that need a dispatcher case, excluding entry.
def xa_be_wasm_label_targets(succs, i, min_j, marks, back):
    if (succs is None):
        return cons(marks, back)
    else:
        j = head(succs)
        if (j <= i):
            return xa_be_wasm_label_targets(tail(succs), i, min_j, (marks if al_num_eq(j, 0) else map_put(marks, j, True)), map_put(back, j, True))
        elif (j >= min_j):
            return xa_be_wasm_label_targets(tail(succs), i, min_j, map_put(marks, j, True), back)
        else:
            return xa_be_wasm_label_targets(tail(succs), i, min_j, marks, back)

# Ignore normal fallthroughs and native 2-block loop bodies. An immediate successor of a switch can still be the target of a nested arm.
def xa_be_wasm_label_marks(blks, infos, nlb, i, n, layout):
    if (i >= n):
        return layout
    elif (not (nlb.get(i) is None)):
        return xa_be_wasm_label_marks(blks, infos, nlb, al_wrap((i + 1)), n, layout)
    else:
        tm = xa_air_blk_term(xa_air_v_blk_at(blks, i))
        min_j = (
            al_wrap((i + 1))
            if ((not (tm is None)) and al_equal(str(xa_air_term_op(tm)), "switch"))
            else al_wrap((i + 2))
        )
        return xa_be_wasm_label_marks(blks, infos, nlb, al_wrap((i + 1)), n, xa_be_wasm_label_targets(nth(0, infos.get(i)), i, min_j, head(layout), tail(layout)))

# Map each block to the prefix count of used labels through its entry.
def xa_be_wasm_label_levels(marks, i, n, level, acc):
    if (i >= n):
        return acc
    else:
        level1 = (level if (marks.get(i) is None) else al_wrap((level + 1)))
        return xa_be_wasm_label_levels(marks, al_wrap((i + 1)), n, level1, map_put(acc, i, level1))

# Assign compact PCs to actual backward targets. The extra innermost block gives entry label depth 0.
def xa_be_wasm_dispatch_plan(back, levels, i, n, pc, routes, depths):
    if (i >= n):
        return cons(routes, reverse(depths))
    elif (al_num_eq(i, 0) or (not (back.get(i) is None))):
        return xa_be_wasm_dispatch_plan(back, levels, al_wrap((i + 1)), n, al_wrap((pc + 1)), map_put(routes, i, pc), cons(levels.get(i), depths))
    else:
        return xa_be_wasm_dispatch_plan(back, levels, al_wrap((i + 1)), n, pc, routes, depths)

# True when any instruction in block `insts` is a catch/try handler op requiring local-based frame epilogues.
def xa_be_wasm_insts_has_hnd_p(insts, i, n):
    if (i >= n):
        return None
    else:
        op = str(xa_air_inst_op(xa_air_v_inst_at(insts, i)))
        if (al_equal(op, "h.catch.enter") or
            al_equal(op, "h.catch.exit") or
            al_equal(op, "l.catch.enter") or
            al_equal(op, "h.try") or
            al_equal(op, "l.try")):
            return True
        else:
            return xa_be_wasm_insts_has_hnd_p(insts, al_wrap((i + 1)), n)

# True when any block in `blks` is a catch handler or contains a catch/try handler instruction.
def xa_be_wasm_fn_has_hnd_p(blks, bi, nb):
    if (bi >= nb):
        return None
    else:
        blk = xa_air_v_blk_at(blks, bi)
        insts = xa_air_blk_insts(blk)
        if (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")) or
            al_truthy(xa_be_wasm_insts_has_hnd_p(insts, 0, xa_air_v_ninsts(insts)))):
            return True
        else:
            return xa_be_wasm_fn_has_hnd_p(blks, al_wrap((bi + 1)), nb)

# Build the function context map (locals, liveness, slots, frame layout, structured CFG, bounds plan) for an AIR fn.
def xa_be_wasm_mk_fx(fn, dm, flm, rt_p, mc):
    blks0 = xa_air_fn_blocks(fn)
    nb0 = xa_air_v_nblks(blks0)
    has_hnd = xa_be_wasm_fn_has_hnd_p(blks0, 0, nb0)
    scfg = xa_be_wasm_scfg_plan(blks0, nb0, has_hnd)
    blks = (blks0 if (scfg is None) else nth(0, scfg))
    nb = xa_air_v_nblks(blks)
    valtbl = xa_air_fn_valtbl(fn)
    fps = xa_air_fn_params(fn)
    np = xa_list_len(fps)
    eps = (xa_air_blk_params(xa_air_v_blk_at(blks, 0)) if (nb > 0) else None)
    sp = xa_be_wasm_seed_params(fps, eps, 0, {}, {})
    al = xa_be_wasm_assign_locals(blks, 0, nb, head(sp), tail(sp), np, None)
    next = nth(2, al)
    uses = xa_be_wasm_kconst_uses(blks, 0, nb, {})
    kcs = xa_be_wasm_kconst_map(blks, nb, nth(1, al), dm)
    kc = head(kcs)
    lvtbl = (
        valtbl
        if al_num_eq(al_len(tail(kcs)), 0)
        else xa_be_wasm_kconst_valtbl(map_keys(tail(kcs)), valtbl)
    )
    cfg = xa_be_wasm_cfg_info(blks, lvtbl)
    infos = nth(2, cfg)
    nloops = (xa_be_wasm_nloops(blks, infos, nth(1, cfg), nb) if (scfg is None) else cons({}, {}))
    layout = (
        xa_be_wasm_label_marks(blks, infos, tail(nloops), 0, nb, cons({}, {}))
        if (scfg is None)
        else cons(nth(2, scfg), {})
    )
    levels = (xa_be_wasm_label_levels(head(layout), 0, nb, 0, {}) if (scfg is None) else {})
    back = tail(layout)
    entry_only = (al_bool((not (scfg is None))) or al_eq(al_len(back), (0 if (back.get(0) is None) else 1)))
    dispatch = (None if al_truthy(entry_only) else xa_be_wasm_dispatch_plan(back, levels, 0, nb, 0, {}, None))
    livein = xa_be_wasm_live_fix(infos, {}, nb)
    across = xa_be_wasm_across_all(blks, infos, livein, 0, nb, lvtbl, mc.get("nogc"), {})
    sl = xa_be_wasm_assign_slots(map_keys(across), across, {}, 0)
    bparams = xa_be_wasm_bparams(blks, 0, nb, {})
    ssync0 = xa_be_wasm_ssync_skip(blks, infos, nb, across, bparams, head(sl))
    rskip0 = ({} if al_truthy(has_hnd) else xa_be_wasm_rskip_plan(blks, nb, across, ssync0))
    ilb = (None if (scfg is None) else nth(4, scfg))
    srm = xa_be_wasm_slot_res_map_opt(head(sl), across, rskip0, uses, blks, ilb, xa_be_wasm_o(mc, "compact"))
    vpair = xa_be_wasm_vpair_plan(blks, nb, nth(1, al), valtbl, uses, srm, head(sl))
    mchk = xa_be_wasm_mchk_plan(blks, infos, nb, scfg, xa_be_wasm_mc_nogrow(mc), valtbl, head(vpair))
    use_tlim8 = (
        al_bool((not al_truthy(xa_be_wasm_o(mc, "compact")))) and
        (
            al_bool((not al_truthy(rt_p))) and
            (al_bool((not (ilb is None))) and al_bool((al_len(ilb) > 0)))
        )
    )
    k = tail(sl)
    fn_nm = xa_air_fn_name(fn)
    rets = xa_air_fn_rets(fn)
    fn_res = (
        lambda info:
            (xa_be_wasm_res_vts(rets) if (info is None) else xa_be_wasm_info_rvts(info))
    )((None if (mc.get("fns") is None) else xa_be_wasm_fn_info(fn_nm, mc)))
    scan = xa_be_wasm_scan_fn(blks, 0, nb, fn_res, mc, 0, 0, {}, None, None)
    s = nth(0, scan)
    r = nth(1, scan)
    has_v128 = al_or(
        xa_be_wasm_has_v128_local_p(nth(3, al)),
        lambda: al_or(
            xa_be_wasm_fn_has_sdot_p(blks, 0, nb),
            lambda: (
                (
                    (xa_be_wasm_fn_has_f64_loadx_p(blks, 0, nb) if (not al_truthy(rt_p)) else None)
                    if (not al_truthy(xa_be_wasm_o(mc, "compact")))
                    else None
                )
                if (not al_truthy(xa_be_wasm_o(mc, "no-simd")))
                else None
            )
        )
    )
    temps = (
        [
            126,
            126,
            126,
            124,
            124,
            125,
            125,
            127,
            127,
            127,
            127,
            127,
            126,
            126,
            127,
            127,
            127,
            123,
            123,
            123,
            123
        ]
        if al_truthy(has_v128)
        else [126, 126, 126, 124, 124, 125, 125, 127, 127, 127, 127, 127, 126, 126, 127, 127, 127]
    )
    trees0 = xa_be_wasm_build_trees(blks, nb, kc, srm, head(sl))
    est_loc = xa_be_wasm_est_nlocals(xa_list_len(nth(3, al)), kc, srm, trees0)
    np_pad = (al_wrap((2 * al_wrap((np - 4)))) if (np > 4) else 0)
    nat0 = (
        xa_be_wasm_native_reserve(al_wrap((np + al_wrap((np_pad + al_wrap((xa_list_len(temps) + est_loc)))))))
        if al_truthy(nth(4, scan))
        else 0
    )
    nf_sets = mc.get("noframe-nat")
    no_nat_pure = (
        al_bool(al_num_eq(al_wrap((k + s)), 0)) and
        (
            al_bool(al_num_eq(r, 0)) and
            (
                al_bool((not al_truthy(nth(3, scan)))) and
                (
                    al_bool((nat0 <= 2048)) and
                    (pairp(nf_sets) and al_bool((not ((nth(2, nf_sets)).get(fn_nm) is None))))
                )
            )
        )
    )
    cw_nf_ok = (
        pairp(nf_sets) and
        (
            al_bool((not ((nth(0, nf_sets)).get(fn_nm) is None))) or
            (al_bool((nat0 <= 2048)) and al_bool((not ((nth(1, nf_sets)).get(fn_nm) is None))))
        )
    )
    cold_wrap = (
        (
            (
                (
                    (
                        (
                            (
                                (xa_be_wasm_all_sp_cold_p(blks, 0, nb, mc.get("nogc")) if al_truthy(cw_nf_ok) else None)
                                if (not al_truthy(has_hnd))
                                else None
                            )
                            if (not al_truthy(nth(3, scan)))
                            else None
                        )
                        if al_num_eq(r, 0)
                        else None
                    )
                    if al_num_eq(s, 0)
                    else None
                )
                if (k > 0)
                else None
            )
            if (not al_truthy(rt_p))
            else None
        )
        if (not al_truthy(no_nat_pure))
        else None
    )
    nat = (0 if al_truthy(no_nat_pure) else nat0)
    srm1 = ({} if al_truthy(cold_wrap) else srm)
    trees = (
        xa_be_wasm_build_trees(blks, nb, kc, srm1, head(sl))
        if (al_truthy(cold_wrap) and (al_len(srm) > 0))
        else trees0
    )
    framed = (
        None
        if al_truthy(cold_wrap)
        else (
            True
            if (al_wrap((k + s)) > 0)
            else (True if (r > 0) else al_or(nth(3, scan), lambda: al_bool((nat > 0))))
        )
    )
    ng = xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "noguard")
    ssp_only = (
        (
            al_bool((not al_truthy(has_hnd))) and
            (
                al_bool((not al_truthy(nth(3, scan)))) and
                (
                    al_bool(al_num_eq(al_wrap((k + s)), 0)) and
                    (
                        al_bool(al_num_eq(r, 0)) and
                        (
                            al_bool((nat > 0)) and
                            (
                                al_bool((not (xa_be_wasm_fn_info(("__wasm_pro_nat_ng" if al_truthy(ng) else "__wasm_pro_nat"), mc) is None))) and
                                (
                                    al_bool((not (xa_be_wasm_fn_info("__wasm_epi", mc) is None))) and
                                    (
                                        al_bool((not (xa_be_wasm_fn_info("__wasm_epi1", mc) is None))) and
                                        (
                                            al_bool((not (xa_be_wasm_fn_info(("__wasm_pro_ng" if al_truthy(ng) else "__wasm_pro"), mc) is None))) and
                                            al_bool((not (xa_be_wasm_fn_info(("__wasm_pro0_ng" if al_truthy(ng) else "__wasm_pro0"), mc) is None)))
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
        if al_truthy(framed)
        else None
    )
    ssp384 = (
        (
            al_bool((nat <= 384)) and
            (
                al_bool((not (xa_be_wasm_fn_info(("__wasm_pro_ssp384_ng" if al_truthy(ng) else "__wasm_pro_ssp384"), mc) is None))) and
                al_bool((not (xa_be_wasm_fn_info("__wasm_epi_ssp384", mc) is None)))
            )
        )
        if al_truthy(ssp_only)
        else None
    )
    mo_set = mc.get("mvn-obs")
    mvn_obs = (True if (mo_set is None) else al_bool((not (mo_set.get(fn_nm) is None))))
    __th_1 = {}
    __th_2 = xa_be_wasm_mput("name", fn_nm, __th_1)
    __th_3 = xa_be_wasm_mput("valtbl", valtbl, __th_2)
    __th_4 = xa_be_wasm_mput("kconst", kc, __th_3)
    __th_5 = xa_be_wasm_mput("tree", trees, __th_4)
    __th_6 = xa_be_wasm_mput("vpair-pos", head(vpair), __th_5)
    __th_7 = xa_be_wasm_mput("dead-add16", tail(vpair), __th_6)
    __th_8 = xa_be_wasm_mput("nloop-hdr", head(nloops), __th_7)
    __th_9 = xa_be_wasm_mput("nloop-body", tail(nloops), __th_8)
    __th_10 = xa_be_wasm_mput("scfg", scfg, __th_9)
    __th_11 = xa_be_wasm_mput("in-loop-blks", ilb, __th_10)
    __th_12 = xa_be_wasm_mput("use-tlim8", use_tlim8, __th_11)
    __th_13 = xa_be_wasm_mput("mchk-skip", head(mchk), __th_12)
    __th_14 = xa_be_wasm_mput("mchk-span", tail(mchk), __th_13)
    __th_15 = xa_be_wasm_mput("lvtbl", lvtbl, __th_14)
    __th_16 = xa_be_wasm_mput("loc", nth(0, al), __th_15)
    __th_17 = xa_be_wasm_mput("lvt", nth(1, al), __th_16)
    __th_18 = xa_be_wasm_mput("ltypes", xa_obj_wasm_bs(temps, nth(3, al)), __th_17)
    __th_19 = xa_be_wasm_mput("ta", next, __th_18)
    __th_20 = xa_be_wasm_mput("tb", al_wrap((next + 1)), __th_19)
    __th_21 = xa_be_wasm_mput("tc", al_wrap((next + 2)), __th_20)
    __th_22 = xa_be_wasm_mput("tf", al_wrap((next + 3)), __th_21)
    __th_23 = xa_be_wasm_mput("tf2", al_wrap((next + 4)), __th_22)
    __th_24 = xa_be_wasm_mput("tg", al_wrap((next + 5)), __th_23)
    __th_25 = xa_be_wasm_mput("tg2", al_wrap((next + 6)), __th_24)
    __th_26 = xa_be_wasm_mput("ti", al_wrap((next + 7)), __th_25)
    __th_27 = xa_be_wasm_mput("ti2", al_wrap((next + 8)), __th_26)
    __th_28 = xa_be_wasm_mput("tpc", al_wrap((next + 9)), __th_27)
    __th_29 = xa_be_wasm_mput("tsb", al_wrap((next + 10)), __th_28)
    __th_30 = xa_be_wasm_mput("tlow", al_wrap((next + 11)), __th_29)
    __th_31 = xa_be_wasm_mput("tprev", al_wrap((next + 12)), __th_30)
    __th_32 = xa_be_wasm_mput("tlim8", al_wrap((next + 13)), __th_31)
    __th_33 = xa_be_wasm_mput("tb32a", al_wrap((next + 14)), __th_32)
    __th_34 = xa_be_wasm_mput("tb32b", al_wrap((next + 15)), __th_33)
    __th_35 = xa_be_wasm_mput("tiv32", al_wrap((next + 16)), __th_34)
    __th_36 = xa_be_wasm_mput("tv0", (al_wrap((next + 17)) if al_truthy(has_v128) else None), __th_35)
    __th_37 = xa_be_wasm_mput("tv1", (al_wrap((next + 18)) if al_truthy(has_v128) else None), __th_36)
    __th_38 = xa_be_wasm_mput("tv2", (al_wrap((next + 19)) if al_truthy(has_v128) else None), __th_37)
    __th_39 = xa_be_wasm_mput("tv3", (al_wrap((next + 20)) if al_truthy(has_v128) else None), __th_38)
    __th_40 = xa_be_wasm_mput("slots", head(sl), __th_39)
    __th_41 = xa_be_wasm_mput("slot-res", srm1, __th_40)
    __th_42 = xa_be_wasm_mput("K", k, __th_41)
    __th_43 = xa_be_wasm_mput("S", s, __th_42)
    __th_44 = xa_be_wasm_mput("N", al_wrap((k + s)), __th_43)
    __th_45 = xa_be_wasm_mput("R", al_wrap((xa_be_wasm_align(r, 16) + nat)), __th_44)
    __th_46 = xa_be_wasm_mput("nat", nat, __th_45)
    __th_47 = xa_be_wasm_mput("rb-alloca", xa_be_wasm_align(r, 16), __th_46)
    __th_48 = xa_be_wasm_mput("alloca", nth(2, scan), __th_47)
    __th_49 = xa_be_wasm_mput("framed", framed, __th_48)
    __th_50 = xa_be_wasm_mput("ssp-only", ssp_only, __th_49)
    __th_51 = xa_be_wasm_mput("ssp384", ssp384, __th_50)
    __th_52 = xa_be_wasm_mput("mvn-obs", mvn_obs, __th_51)
    __th_53 = xa_be_wasm_mput("cold-wrap", cold_wrap, __th_52)
    __th_54 = xa_be_wasm_mput("has-hnd", has_hnd, __th_53)
    __th_55 = xa_be_wasm_mput("noguard", ng, __th_54)
    __th_56 = xa_be_wasm_mput("sv-nomv", xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "sv-nomv"), __th_55)
    __th_57 = xa_be_wasm_mput("across", across, __th_56)
    __th_58 = xa_be_wasm_mput("ssync", ({} if al_truthy(cold_wrap) else ssync0), __th_57)
    __th_59 = xa_be_wasm_mput("rskip", ({} if al_truthy(cold_wrap) else rskip0), __th_58)
    __th_60 = xa_be_wasm_mput("bidx", nth(1, cfg), __th_59)
    __th_61 = xa_be_wasm_mput("bparams", bparams, __th_60)
    __th_62 = xa_be_wasm_mput("nb", nb, __th_61)
    __th_63 = xa_be_wasm_mput("back", al_bool((al_len(back) > 0)), __th_62)
    __th_64 = xa_be_wasm_mput("dispatch", head(dispatch), __th_63)
    __th_65 = xa_be_wasm_mput("dispatch-depths", tail(dispatch), __th_64)
    __th_66 = xa_be_wasm_mput("label-levels", levels, __th_65)
    __th_67 = xa_be_wasm_mput("nlabels", al_len(head(layout)), __th_66)
    __th_68 = xa_be_wasm_mput("res", fn_res, __th_67)
    __th_69 = xa_be_wasm_mput("rets", rets, __th_68)
    __th_70 = xa_be_wasm_mput("dm", dm, __th_69)
    __th_71 = xa_be_wasm_mput("flm", flm, __th_70)
    __th_72 = xa_be_wasm_mput("rt-p", rt_p, __th_71)
    __th_73 = xa_be_wasm_mput(
        "rslot-m",
        (
            lambda ng_2:
                (
                    xa_be_wasm_slot_fidx_map("__wasm_r", 0, 16, mc, {})
                    if (al_truthy(framed) and
                        (not al_truthy(has_hnd)) and
                        al_truthy(xa_be_wasm_o(mc, "compact")) and
                        (not (xa_be_wasm_fn_info("__wasm_epi", mc) is None)) and
                        (not (xa_be_wasm_fn_info("__wasm_epi1", mc) is None)) and
                        (not (xa_be_wasm_fn_info(("__wasm_pro_ng" if al_truthy(ng_2) else "__wasm_pro"), mc) is None)) and
                        (not (xa_be_wasm_fn_info(("__wasm_pro0_ng" if al_truthy(ng_2) else "__wasm_pro0"), mc) is None)))
                    else None
                )
        )(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "noguard")),
        __th_72
    )
    return xa_be_wasm_mput(
        "wslot-m",
        (
            lambda ng_2:
                (
                    xa_be_wasm_slot_fidx_map("__wasm_w", 0, 16, mc, {})
                    if (al_truthy(framed) and
                        (not al_truthy(has_hnd)) and
                        al_truthy(xa_be_wasm_o(mc, "compact")) and
                        (not (xa_be_wasm_fn_info("__wasm_epi", mc) is None)) and
                        (not (xa_be_wasm_fn_info("__wasm_epi1", mc) is None)) and
                        (not (xa_be_wasm_fn_info(("__wasm_pro_ng" if al_truthy(ng_2) else "__wasm_pro"), mc) is None)) and
                        (not (xa_be_wasm_fn_info(("__wasm_pro0_ng" if al_truthy(ng_2) else "__wasm_pro0"), mc) is None)))
                    else None
                )
        )(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "noguard")),
        __th_73
    )

# Emit one block's instructions and terminator, wrapping native 2-block loops in a direct Wasm `loop ... br 0 ... end`.
def xa_be_wasm_emit_blk(b, bi, fx, mc, acc):
    hdr = fx.get("nloop-hdr").get(bi)
    body_h = fx.get("nloop-body").get(bi)
    a0 = (acc if (hdr is None) else xa_obj_wasm_loop(64, acc))
    insts = xa_air_blk_insts(b)
    r = xa_be_wasm_emit_insts(insts, 0, xa_air_v_ninsts(insts), bi, fx, mc, a0)
    tm = xa_air_blk_term(b)
    r1 = (cons(xa_obj_wasm_unreachable(head(r)), tail(r)) if (tm is None) else (xa_be_wasm_emit_nloop_br(tm, bi, fx, tail(r), head(r)) if (not (hdr is None)) else (xa_be_wasm_emit_nloop_back(tm, body_h, fx, tail(r), head(r)) if (not (body_h is None)) else xa_be_wasm_lower_term(tm, bi, fx, tail(r), head(r)))))
    if (body_h is None):
        return r1
    else:
        return cons(xa_obj_wasm_end(head(r1)), tail(r1))

# Emit a block's instructions in order (skipping treed or fused-add16 defs, and fusing paired 2x128-bit vector accesses).
def xa_be_wasm_emit_insts(insts, i, n, bi, fx, mc, acc):
    if (i >= n):
        return cons(acc, mc)
    else:
        ins = xa_air_v_inst_at(insts, i)
        ds = xa_air_inst_dsts(ins)
        dn = (xa_air_v_dst_name(head(ds)) if (pairp(ds) and (tail(ds) is None)) else None)
        if ((not (dn is None)) and
            ((not (xa_be_wasm_tree_of(dn, fx) is None)) or (not (fx.get("dead-add16").get(dn) is None)))):
            return xa_be_wasm_emit_insts(insts, al_wrap((i + 1)), n, bi, fx, mc, acc)
        elif (not (fx.get("vpair-pos").get(al_wrap((al_wrap((bi * 4294967296)) + i))) is None)):
            r = xa_be_wasm_emit_vpair(ins, xa_air_v_inst_at(insts, al_wrap((i + 1))), bi, i, fx, mc, acc)
            return xa_be_wasm_emit_insts(insts, al_wrap((i + 2)), n, bi, fx, tail(r), head(r))
        else:
            src = xa_air_inst_src(ins)
            acc0 = (
                cons([sym("dbg"), src], acc)
                if ((not (src is None)) and (not (xa_be_wasm_o(mc, "dbg") is None)))
                else acc
            )
            cw = (xa_be_wasm_safepoint_p(ins, mc.get("nogc")) if al_truthy(fx.get("cold-wrap")) else None)
            acc1 = (xa_be_wasm_pro(map_put(fx, "framed", True), mc, acc0) if al_truthy(cw) else acc0)
            r = xa_be_wasm_lower_inst(ins, bi, i, fx, mc, acc1)
            a0 = (xa_be_wasm_epi(map_put(fx, "framed", True), tail(r), head(r)) if al_truthy(cw) else head(r))
            a1 = (
                xa_obj_wasm_local_set(fx.get("tlim8"), xa_obj_wasm_global_get(xa_be_wasm_g_lim(8), a0))
                if (al_truthy(fx.get("use-tlim8")) and
                    al_truthy(xa_be_wasm_may_grow_p(ins, xa_be_wasm_mc_nogrow(tail(r)))))
                else a0
            )
            return xa_be_wasm_emit_insts(insts, al_wrap((i + 1)), n, bi, fx, tail(r), a1)

# Emit all blocks in order, closing a Wasm label only when the next block has one.
def xa_be_wasm_emit_blks(blks, i, n, fx, mc, acc):
    if (i >= n):
        return cons(acc, mc)
    else:
        r = xa_be_wasm_emit_blk(xa_air_v_blk_at(blks, i), i, fx, mc, acc)
        close = (
            al_bool((i < al_wrap((n - 1)))) and
            al_bool((xa_be_wasm_label_level(fx, i) < xa_be_wasm_label_level(fx, al_wrap((i + 1)))))
        )
        a1 = (xa_obj_wasm_end(head(r)) if al_truthy(close) else head(r))
        return xa_be_wasm_emit_blks(blks, al_wrap((i + 1)), n, fx, tail(r), a1)

# Open k nested void blocks.
def xa_be_wasm_open_blocks(k, acc):
    if (k <= 0):
        return acc
    else:
        return xa_be_wasm_open_blocks(al_wrap((k - 1)), xa_obj_wasm_block(64, acc))

# Force a collection at the slow allocator boundary when the host enables the test mode.
def xa_be_wasm_alloc_pro(nm, mc, acc):
    if al_equal(nm, "rt_alloc"):
        __th_1 = acc
        __th_2 = xa_obj_wasm_global_get(xa_be_wasm_g_gc_stress(), __th_1)
        __th_3 = xa_obj_wasm_if(64, __th_2)
        __th_4 = xa_obj_wasm_local_get(0, __th_3)
        __th_5 = xa_be_wasm_rcall(xa_be_wasm_fidx("rt_alloc_slow", mc), mc, __th_4)
        return xa_obj_wasm_end(__th_5)
    elif al_equal(nm, "rt_b_cons"):
        __th_1 = acc
        __th_2 = xa_obj_wasm_global_get(xa_be_wasm_g_gc_stress(), __th_1)
        __th_3 = xa_obj_wasm_if(64, __th_2)
        __th_4 = xa_obj_wasm_local_get(0, __th_3)
        __th_5 = xa_obj_wasm_local_get(1, __th_4)
        __th_6 = xa_be_wasm_rcall(xa_be_wasm_fidx("rt_cons_slow", mc), mc, __th_5)
        return xa_obj_wasm_end(__th_6)
    elif al_equal(nm, "rt_alloc_slow"):
        __th_1 = acc
        __th_2 = xa_obj_wasm_global_get(xa_be_wasm_g_gc_stress(), __th_1)
        __th_3 = xa_obj_wasm_if(64, __th_2)
        __th_4 = xa_obj_wasm_call(xa_be_wasm_fidx("rt_gc_entry", mc), __th_3)
        __th_5 = xa_obj_wasm_global_get(xa_be_wasm_g_gc_stress_count(), __th_4)
        __th_6 = xa_obj_wasm_i64_const(1, __th_5)
        __th_7 = xa_obj_wasm_op(124, __th_6)
        __th_8 = xa_obj_wasm_global_set(xa_be_wasm_g_gc_stress_count(), __th_7)
        return xa_obj_wasm_end(__th_8)
    else:
        return acc

# Enter the loop's first block or the block selected by a previously taken backward edge.
def xa_be_wasm_emit_dispatch(fx, acc):
    depths = fx.get("dispatch-depths")
    if (depths is None):
        return acc
    else:
        __th_1 = acc
        __th_2 = xa_obj_wasm_block(64, __th_1)
        __th_3 = xa_obj_wasm_local_get(fx.get("tpc"), __th_2)
        __th_4 = xa_obj_wasm_br_table(depths, 0, __th_3)
        return xa_obj_wasm_end(__th_4)

# Emit one slot-resident entry-parameter store via outlined `__wasm_w<k>` when available, else inline `i64.store`.
# local
def xa_be_wasm_init_slot_store(k, i, tsb, wm, acc):
    wf = (None if (wm is None) else wm.get(k))
    if (not (wf is None)):
        return xa_obj_wasm_call(wf, xa_obj_wasm_local_get(i, acc))
    else:
        __th_1 = acc
        __th_2 = xa_obj_wasm_local_get(tsb, __th_1)
        __th_3 = xa_obj_wasm_local_get(i, __th_2)
        return xa_obj_wasm_mem(55, 3, al_wrap((8 * k)), __th_3)

# Tail-recursive worker of xa-be-wasm-init-slot-params.
# local
def xa_be_wasm_init_slot_params_loop(fps, eps, i, srm, tsb, wm, acc):
    if (fps is None):
        return acc
    else:
        fnm = xa_air_v_param_name(head(fps))
        enm = (xa_air_v_param_name(head(eps)) if pairp(eps) else None)
        k1 = srm.get(fnm)
        k2 = (srm.get(enm) if ((not (enm is None)) and (not al_equal(enm, fnm))) else None)
        a1 = (acc if (k1 is None) else xa_be_wasm_init_slot_store(k1, i, tsb, wm, acc))
        a2 = (a1 if (k2 is None) else xa_be_wasm_init_slot_store(k2, i, tsb, wm, a1))
        return xa_be_wasm_init_slot_params_loop(tail(fps), (tail(eps) if pairp(eps) else None), al_wrap((i + 1)), srm, tsb, wm, a2)

# Spill any slot-resident entry parameters into their shadow slots before entering the CFG loop.
def xa_be_wasm_init_slot_params(fn, fx, acc):
    srm = fx.get("slot-res")
    if ((srm is None) or al_num_eq(al_len(srm), 0)):
        return acc
    else:
        blks = xa_air_fn_blocks(fn)
        eps = (xa_air_blk_params(xa_air_v_blk_at(blks, 0)) if (xa_air_v_nblks(blks) > 0) else None)
        return xa_be_wasm_init_slot_params_loop(xa_air_fn_params(fn), eps, 0, srm, fx.get("tsb"), fx.get("wslot-m"), acc)

# Emit the whole function body (prologue + structured reducible CFG or fallback dispatcher), returning (body-rev . mc).
def xa_be_wasm_emit_body(fn, fx, mc):
    if (not (fx.get("scfg") is None)):
        return xa_be_wasm_scfg_emit_body(fn, fx, mc)
    else:
        blks = xa_air_fn_blocks(fn)
        a0 = xa_be_wasm_init_slot_params(fn, fx, xa_be_wasm_pro(fx, mc, xa_be_wasm_alloc_pro(xa_air_fn_name(fn), mc, None)))
        back = fx.get("back")
        a1 = xa_be_wasm_open_blocks(fx.get("nlabels"), (xa_obj_wasm_loop(64, a0) if al_truthy(back) else a0))
        r = xa_be_wasm_emit_blks(blks, 0, fx.get("nb"), fx, mc, xa_be_wasm_emit_dispatch(fx, a1))
        a2 = (xa_obj_wasm_end(head(r)) if al_truthy(back) else head(r))
        return cons(xa_obj_wasm_unreachable(a2), tail(r))

# Compile one AIR function to (list name type-params type-results locals body-rev), threading mc. Dual-width AVX2
# selects legalize to 2x128-bit SIMD128 loops (failing closed to xa-air-opt-lv-avx2-strip-fn on unsupported shapes);
# under --wasm-no-simd they strip to 128-bit, scalarize 128-bit copies, and reject any remaining v128 value.
def xa_be_wasm_compile_fn(fn00, dm, flm, rt_p, mc):
    ns = xa_be_wasm_o(mc, "no-simd")
    leaf = (xa_be_wasm_media_leaf_rec(xa_air_fn_name(fn00), ns) if al_truthy(rt_p) else None)
    if (not (leaf is None)):
        return cons(leaf, mc)
    else:
        fn0 = (xa_air_opt_lv_avx2_strip_fn(fn00) if al_truthy(ns) else xa_be_wasm_w256_fn(fn00, mc))
        fn1 = (xa_be_wasm_nosimd_fn(fn0) if al_truthy(ns) else fn0)
        fn = xa_be_wasm_prune_fn(fn1)
        nm = xa_air_fn_name(fn)
        pv = xa_be_wasm_param_vts(xa_air_fn_params(fn), None)
        msg = xa_be_wasm_fn_unsup(fn, mc)
        if (not (msg is None)):
            raise RuntimeError(("unsupported on wasm32: " + msg + " in " + str(nm)))
        else:
            fx = xa_be_wasm_mk_fx(fn, dm, flm, rt_p, mc)
            _ = (
                raise_err(("unsupported on wasm32 with --wasm-no-simd: v128 value in " + str(nm)))
                if (al_truthy(ns) and
                    (al_truthy(xa_air_v_in_list_p(123, pv)) or
                        al_truthy(xa_air_v_in_list_p(123, fx.get("res"))) or
                        al_truthy(xa_air_v_in_list_p(123, fx.get("ltypes")))))
                else True
            )
            r = xa_be_wasm_emit_body(fn, fx, mc)
            mc1 = xa_obj_wasm_rec_dbg_vmap(tail(r), rt_p, nm, fn, fx, pv)
            nspec = xa_be_wasm_nat_patch_spec(fx, mc1)
            return cons(
                (
                    [nm, pv, fx.get("res"), reverse(fx.get("ltypes")), head(r)]
                    if (nspec is None)
                    else [nm, pv, fx.get("res"), reverse(fx.get("ltypes")), head(r), nspec]
                ),
                mc1
            )

# --wasm-no-simd use counts of a block's instructions, threading (all references, v.store value references, names
# defined by 128-bit v.load).
def xa_be_wasm_ns_count_insts(insts, i, n, c):
    if (i >= n):
        return c
    else:
        ins = xa_air_v_inst_at(insts, i)
        op = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        d = head(xa_air_inst_dsts(ins))
        v = (nth(3, args) if al_equal(op, "v.store") else None)
        return xa_be_wasm_ns_count_insts(insts, al_wrap((i + 1)), n, [
            xa_air_ra_chk_cc_count_vids(xa_be_wasm_ops_vars(args, None), nth(0, c)),
            (
                xa_air_ra_chk_cc_count_vids([nth(1, v)], nth(1, c))
                if al_eq(xa_air_v_op_tag(v), sym("var"))
                else nth(1, c)
            ),
            (
                map_put(nth(2, c), xa_air_v_dst_name(d), True)
                if (al_equal(op, "v.load") and al_truthy(xa_be_wasm_v128_ty_p(xa_air_v_param_type(d))))
                else nth(2, c)
            )
        ])

# Use counts of all blocks, terminator operands included.
def xa_be_wasm_ns_count(blks, i, n, c):
    if (i >= n):
        return c
    else:
        b = xa_air_v_blk_at(blks, i)
        insts = xa_air_blk_insts(b)
        c1 = xa_be_wasm_ns_count_insts(insts, 0, xa_air_v_ninsts(insts), c)
        tm = xa_air_blk_term(b)
        return xa_be_wasm_ns_count(blks, al_wrap((i + 1)), n, (
            c1
            if (tm is None)
            else cons(
                xa_air_ra_chk_cc_count_vids(xa_be_wasm_ops_vars(xa_air_term_args(tm), None), head(c1)),
                tail(c1)
            )
        ))

# Whether 128-bit value nm is scalarized: a v.load result whose every reference is a v.store value.
def xa_be_wasm_ns_p(nm, c):
    return (
        (al_equal((nth(0, c)).get(nm), (nth(1, c)).get(nm)) if al_truthy((nth(2, c)).get(nm)) else None)
        if (not (nm is None))
        else None
    )

# Rewrite a scalarized v.load (v.store) into two i64 l.load (l.store) at off and off + 8, adding the offset in a
# fresh i64 when it is not an immediate. Returns (insts-rev . valtbl).
def xa_be_wasm_ns_split(ins, nm, bi, i, vt, acc):
    args = xa_air_inst_args(ins)
    ld = al_equal(str(xa_air_inst_op(ins)), "v.load")
    off = nth(2, args)
    imm = al_eq(xa_air_v_op_tag(off), sym("imm-i"))
    tmp = (str(nm) + ("%o" + (str(bi) + ("_" + str(i)))))
    off8 = ([sym("imm-i"), (nth(1, off) + 8)] if al_truthy(imm) else [sym("var"), tmp])
    pre = (
        acc
        if al_truthy(imm)
        else cons(xa_air_mk_inst([[tmp, "i64"]], "l.add", [off, [sym("imm-i"), 8]], None, None, None), acc)
    )
    lo = (str(nm) + "%lo")
    hi = (str(nm) + "%hi")
    ty = [sym("imm-type"), "i64"]
    base = nth(1, args)
    vt0 = (vt if al_truthy(imm) else xa_be_wasm_mput(tmp, [tmp, "i64", None], vt))
    vt1 = (
        lambda __th_1:
            (
                lambda __th_2:
                    xa_be_wasm_mput(hi, [hi, "i64", None], __th_2)
            )(xa_be_wasm_mput(lo, [lo, "i64", None], __th_1))
    )(vt0)
    return cons(
        (
            cons(
                xa_air_mk_inst([[hi, "i64"]], "l.load", [ty, base, off8], None, None, None),
                cons(xa_air_mk_inst([[lo, "i64"]], "l.load", [ty, base, off], None, None, None), pre)
            )
            if al_truthy(ld)
            else cons(
                xa_air_mk_inst(None, "l.store", [ty, base, off8, [sym("var"), hi]], None, None, None),
                cons(xa_air_mk_inst(None, "l.store", [ty, base, off, [sym("var"), lo]], None, None, None), pre)
            )
        ),
        vt1
    )

# Scalarize one block's instructions. Returns (insts-rev . valtbl).
def xa_be_wasm_ns_insts(insts, i, n, bi, c, vt, acc):
    if (i >= n):
        return cons(acc, vt)
    else:
        ins = xa_air_v_inst_at(insts, i)
        op = str(xa_air_inst_op(ins))
        v = nth(3, xa_air_inst_args(ins))
        nm = (xa_air_v_dst_name(head(xa_air_inst_dsts(ins))) if al_equal(op, "v.load") else (nth(1, v) if (al_equal(op, "v.store") and al_eq(xa_air_v_op_tag(v), sym("var"))) else None))
        r = (
            xa_be_wasm_ns_split(ins, nm, bi, i, vt, acc)
            if al_truthy(xa_be_wasm_ns_p(nm, c))
            else cons(cons(ins, acc), vt)
        )
        return xa_be_wasm_ns_insts(insts, al_wrap((i + 1)), n, bi, c, tail(r), head(r))

# Scalarize every block. Returns (blocks-rev . valtbl).
def xa_be_wasm_ns_blks(blks, i, n, c, vt, acc):
    if (i >= n):
        return cons(acc, vt)
    else:
        b = xa_air_v_blk_at(blks, i)
        insts = xa_air_blk_insts(b)
        r = xa_be_wasm_ns_insts(insts, 0, xa_air_v_ninsts(insts), i, c, vt, None)
        b1 = xa_air_mk_blk(
            xa_air_blk_id(b),
            xa_air_blk_name(b),
            xa_air_blk_params(b),
            xa_air_list_to_vec(reverse(head(r))),
            xa_air_blk_term(b),
            xa_air_blk_attrs(b)
        )
        return xa_be_wasm_ns_blks(blks, al_wrap((i + 1)), n, c, tail(r), cons(b1, acc))

# --wasm-no-simd: lower the 128-bit copies of the runtime (a v.load feeding only v.stores, as in the GC's object
# moves) to scalar i64 loads and stores; any other vector code is left for the fail-closed pre-scan.
def xa_be_wasm_nosimd_fn(fn):
    blks = xa_air_fn_blocks(fn)
    nb = xa_air_v_nblks(blks)
    c = xa_be_wasm_ns_count(blks, 0, nb, [{}, {}, {}])
    if al_num_eq(al_len(nth(2, c)), 0):
        return fn
    else:
        r = xa_be_wasm_ns_blks(blks, 0, nb, c, (lambda vt: ({} if (vt is None) else vt))(xa_air_fn_valtbl(fn)), None)
        return xa_air_mk_fn(
            xa_air_fn_name(fn),
            xa_air_fn_params(fn),
            xa_air_fn_rets(fn),
            xa_air_fn_effects(fn),
            xa_air_fn_caps(fn),
            xa_air_list_to_vec(reverse(head(r))),
            tail(r),
            xa_air_fn_valord(fn),
            xa_air_fn_blkidx(fn),
            xa_air_fn_attrs(fn)
        )

# Compile a list of AIR functions, accumulating compiled records (reversed).
def xa_be_wasm_compile_fns(fns, dm, flm, rt_p, mc, acc):
    if (fns is None):
        return cons(acc, mc)
    else:
        r = xa_be_wasm_compile_fn(head(fns), dm, flm, rt_p, mc)
        return xa_be_wasm_compile_fns(tail(fns), dm, flm, rt_p, tail(r), cons(head(r), acc))

# (ety lanes lane-bytes bytes) of a 16-byte AIR vector type, failing closed on any other type or width: wasm32
# SIMD128 has only 128-bit vectors (256-bit AIR vectors are x86-64 AVX only).
def xa_be_wasm_vinfo(vty):
    if (pairp(vty) and al_eq(head(vty), sym("vec")) and al_num_eq(nth(3, xa_be_x64_vec_info(vty)), 16)):
        return xa_be_x64_vec_info(vty)
    else:
        raise RuntimeError(("unsupported on wasm32: " + (format_sexp(vty) + " is not a 128-bit vector type")))

# Declared AIR type of operand op (a vector variable's (vec T N) type).
def xa_be_wasm_vop_ty(op, fx):
    return xa_air_v_op_type(op, fx.get("valtbl"))

# Whether a lane element type is f32 or f64.
def xa_be_wasm_vfl_p(ety):
    return (al_equal(ety, "f32") or al_equal(ety, "f64"))

# SIMD128 sub-opcode of a lane-wise binary AIR op on element type ety, or nil where the op needs an expansion
# (float and i64 min/max, i8 multiply). Integer compares and min/max are signed.
def xa_be_wasm_vbin_code(op, ety):
    k = (0 if al_equal(ety, "i8") else (1 if al_equal(ety, "i16") else (2 if al_equal(ety, "i32") else (3 if al_equal(ety, "i64") else (4 if al_equal(ety, "f32") else 5)))))
    return xa_be_wasm_str_case(
        op,
        "v.add"(nth(k, [110, 142, 174, 206, 228, 240])),
        "v.sub"(nth(k, [113, 145, 177, 209, 229, 241])),
        "v.mul"(nth(k, [None, 149, 181, 213, 230, 242])),
        "v.div"(nth(k, [None, None, None, None, 231, 243])),
        "v.cmpeq"(nth(k, [35, 45, 55, 214, 65, 71])),
        "v.cmpgt"(nth(k, [39, 49, 59, 217, 68, 74])),
        "v.min"(nth(k, [118, 150, 182, None, None, None])),
        "v.max"(nth(k, [120, 152, 184, None, None, None])),
        "v.and"(78),
        "v.or"(80),
        "v.xor"(81),
        else_(None)
    )

# Push vector operands x then y and apply SIMD128 sub-opcode code. Returns (acc . mc).
def xa_be_wasm_vpush2(x, y, code, fx, mc, acc):
    r0 = xa_be_wasm_op(x, 123, None, fx, mc, acc)
    r1 = xa_be_wasm_op(y, 123, None, fx, tail(r0), head(r0))
    return cons(xa_obj_wasm_simd(code, head(r1)), tail(r1))

# pmin/pmax sub-opcode for f32/f64 lanes, applied to (b, a): pmin(b, a) = (a < b) ? a : b and pmax(b, a) =
# (a > b) ? a : b, exactly AIR float v.min/v.max (b on NaN or equal lanes, like minps/maxps with a as destination).
def xa_be_wasm_vfmm_code(min_p, ety):
    if al_equal(ety, "f32"):
        if al_truthy(min_p):
            return 234
        else:
            return 235
    elif al_truthy(min_p):
        return 246
    else:
        return 247

# i64x2 signed min/max: v128.bitselect(a, b, i64x2.gt_s(b, a)) for min, bitselect(a, b, gt_s(a, b)) for max.
def xa_be_wasm_emit_v_i64mm(min_p, a, b, fx, mc, acc):
    r0 = xa_be_wasm_op(a, 123, None, fx, mc, acc)
    r1 = xa_be_wasm_op(b, 123, None, fx, tail(r0), head(r0))
    r2 = (
        xa_be_wasm_vpush2(b, a, 217, fx, tail(r1), head(r1))
        if al_truthy(min_p)
        else xa_be_wasm_vpush2(a, b, 217, fx, tail(r1), head(r1))
    )
    return cons(xa_obj_wasm_simd(82, head(r2)), tail(r2))

# i8x16 wrapping multiply: the even (low) bytes of the i16x8.extmul_low/high_i8x16_s products, by one shuffle.
def xa_be_wasm_emit_v_i8mul(a, b, fx, mc, acc):
    r0 = xa_be_wasm_vpush2(a, b, 156, fx, mc, acc)
    r1 = xa_be_wasm_vpush2(a, b, 157, fx, tail(r0), head(r0))
    return cons(
        xa_obj_wasm_simd_bytes(13, [0, 2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30], head(r1)),
        tail(r1)
    )

# Push a lane-wise binary v.* op (add sub mul div min max and or xor cmpeq cmpgt) onto the Wasm stack, keeping
# the exact AIR operand order of every float op so NaN payload selection matches the scalar -O1 code.
def xa_be_wasm_push_vbin(ins, op, fx, mc, acc):
    args = xa_air_inst_args(ins)
    a = nth(0, args)
    b = nth(1, args)
    ety = nth(0, xa_be_wasm_vinfo(xa_be_wasm_vop_ty(a, fx)))
    code = xa_be_wasm_vbin_code(op, ety)
    mm = (al_equal(op, "v.min") or al_equal(op, "v.max"))
    if (not (code is None)):
        return xa_be_wasm_vpush2(a, b, code, fx, mc, acc)
    elif (al_truthy(mm) and al_truthy(xa_be_wasm_vfl_p(ety))):
        return xa_be_wasm_vpush2(b, a, xa_be_wasm_vfmm_code(al_equal(op, "v.min"), ety), fx, mc, acc)
    elif (al_truthy(mm) and al_equal(ety, "i64")):
        return xa_be_wasm_emit_v_i64mm(al_equal(op, "v.min"), a, b, fx, mc, acc)
    elif (al_equal(op, "v.mul") and al_equal(ety, "i8")):
        return xa_be_wasm_emit_v_i8mul(a, b, fx, mc, acc)
    else:
        raise RuntimeError(("unsupported on wasm32: " + (op + (" on " + ety))))

# Lower a lane-wise binary v.* op into its v128 destination.
def xa_be_wasm_emit_vbin(ins, op, fx, mc, acc):
    d0 = xa_air_v_dst_name(head(xa_air_inst_dsts(ins)))
    r = xa_be_wasm_push_vbin(ins, op, fx, mc, acc)
    return cons(xa_be_wasm_set(d0, 123, fx, head(r)), tail(r))

# Push `v.sqrt` of `(vec f32 4)` (`f32x4.sqrt`, 227) or `(vec f64 2)` (`f64x2.sqrt`, 239) onto the Wasm stack.
def xa_be_wasm_push_vsqrt(ins, fx, mc, acc):
    src = head(xa_air_inst_args(ins))
    ety = nth(0, xa_be_wasm_vinfo(xa_be_wasm_vop_ty(src, fx)))
    code = (227 if al_equal(ety, "f32") else (239 if al_equal(ety, "f64") else raise_err(("unsupported on wasm32: v.sqrt on " + ety))))
    r = xa_be_wasm_op(src, 123, None, fx, mc, acc)
    return cons(xa_obj_wasm_simd(code, head(r)), tail(r))

# Lower `v.sqrt` into its v128 destination, lane-wise IEEE-754 exactly like `l.fsqrt`.
def xa_be_wasm_emit_vsqrt(ins, fx, mc, acc):
    d0 = xa_air_v_dst_name(head(xa_air_inst_dsts(ins)))
    r = xa_be_wasm_push_vsqrt(ins, fx, mc, acc)
    return cons(xa_be_wasm_set(d0, 123, fx, head(r)), tail(r))

# Push lane k of float vector op as an f64 (f32 lanes promoted exactly). Returns (acc . mc).
def xa_be_wasm_vlane_f64(op, ety, k, fx, mc, acc):
    r = xa_be_wasm_op(op, 123, None, fx, mc, acc)
    return cons(
        (
            cons(187, xa_obj_wasm_simd_lane(31, k, head(r)))
            if al_equal(ety, "f32")
            else xa_obj_wasm_simd_lane(33, k, head(r))
        ),
        tail(r)
    )

# Push lane k of integer vector op as an i64, sign-extended from the lane width. Returns (acc . mc).
def xa_be_wasm_vlane_i64(op, ety, k, fx, mc, acc):
    r = xa_be_wasm_op(op, 123, None, fx, mc, acc)
    return cons(
        xa_be_wasm_str_case(
            ety,
            "i8"(cons(172, xa_obj_wasm_simd_lane(21, k, head(r)))),
            "i16"(cons(172, xa_obj_wasm_simd_lane(24, k, head(r)))),
            "i32"(cons(172, xa_obj_wasm_simd_lane(27, k, head(r)))),
            else_(xa_obj_wasm_simd_lane(29, k, head(r)))
        ),
        tail(r)
    )

# Prepend n lanes of the eb-byte little-endian two's-complement image of integer v (v128.const immediate bytes).
def xa_be_wasm_vconst_rep(v, eb, n, acc):
    if (n <= 0):
        return acc
    else:
        return xa_be_wasm_vconst_rep(v, eb, al_wrap((n - 1)), xa_obj_wasm_le(v, eb, acc))

# Lower v.broadcast: an integer immediate on integer lanes becomes v128.const (the low lane bits of the value), any
# other source a splat (i64 sources wrapped to i32 for i8/i16/i32 lanes, which keeps the low lane bits exactly).
def xa_be_wasm_emit_vpack(ins, fx, mc, acc):
    op = str(xa_air_inst_op(ins))
    args = xa_air_inst_args(ins)
    rem = (tail(args) if al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")) else args)
    a0 = nth(0, rem)
    a1 = nth(1, rem)
    d = head(xa_air_inst_dsts(ins))
    hi_p = al_equal(op, "v.packh")
    vec_p = (hi_p if al_truthy(hi_p) else xa_air_v_vec_type_p(xa_be_wasm_vop_ty(a0, fx)))
    if al_truthy(vec_p):
        r0 = xa_be_wasm_op(a0, 123, None, fx, mc, acc)
        r1 = xa_be_wasm_op(a1, 123, None, fx, tail(r0), head(r0))
        lanes = (
            [8, 9, 10, 11, 12, 13, 14, 15, 24, 25, 26, 27, 28, 29, 30, 31]
            if al_truthy(hi_p)
            else [0, 1, 2, 3, 4, 5, 6, 7, 16, 17, 18, 19, 20, 21, 22, 23]
        )
        s1 = xa_obj_wasm_simd_bytes(13, lanes, head(r1))
        return cons(xa_be_wasm_set(xa_air_v_dst_name(d), 123, fx, s1), tail(r1))
    else:
        r0 = xa_be_wasm_op(a0, 124, None, fx, mc, acc)
        s0 = xa_obj_wasm_simd(20, head(r0))
        r1 = xa_be_wasm_op(a1, 124, None, fx, tail(r0), s0)
        s1 = xa_obj_wasm_simd_lane(34, 1, head(r1))
        return cons(xa_be_wasm_set(xa_air_v_dst_name(d), 123, fx, s1), tail(r1))

def xa_be_wasm_emit_vbcast(ins, fx, mc, acc):
    args = xa_air_inst_args(ins)
    has_ty = al_eq(xa_air_v_op_tag(head(args)), sym("imm-type"))
    src = (nth(1, args) if al_truthy(has_ty) else head(args))
    d = head(xa_air_inst_dsts(ins))
    vi = xa_be_wasm_vinfo((xa_air_v_op_arg1(head(args)) if al_truthy(has_ty) else xa_air_v_param_type(d)))
    ety = nth(0, vi)
    fl = xa_be_wasm_vfl_p(ety)
    r = (
        cons(
            xa_be_wasm_vconst_rep(xa_air_v_op_arg1(src), nth(2, vi), nth(1, vi), xa_obj_wasm_simd(12, acc)),
            mc
        )
        if (al_eq(xa_air_v_op_tag(src), sym("imm-i")) and (not al_truthy(fl)))
        else (
            lambda r0:
                (
                    lambda a0:
                        cons(
                            xa_obj_wasm_simd(
                                xa_be_wasm_str_case(ety, "i8"(15), "i16"(16), "i32"(17), "i64"(18), "f32"(19), else_(20)),
                                a0
                            ),
                            tail(r0)
                        )
                )((head(r0) if (al_truthy(fl) or al_equal(ety, "i64")) else cons(167, head(r0))))
        )(xa_be_wasm_op(
                src,
                (124 if al_equal(ety, "f64") else (125 if al_equal(ety, "f32") else 126)),
                None,
                fx,
                mc,
                acc
            ))
    )
    return cons(xa_be_wasm_set(xa_air_v_dst_name(d), 123, fx, head(r)), tail(r))

# Lower v.extract of scalar lane k: integer lanes sign-extended into the i64 local (the canonical narrow form, as
# AArch64 SMOV), float lanes into their f32/f64 local. Vector-part extraction needs a 256-bit source and fails closed.
def xa_be_wasm_emit_vextract(ins, fx, mc, acc):
    args = xa_air_inst_args(ins)
    rem = (tail(args) if al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")) else args)
    src = nth(0, rem)
    k = xa_air_v_op_arg1(nth(1, rem))
    d = head(xa_air_inst_dsts(ins))
    vi = xa_be_wasm_vinfo(xa_be_wasm_vop_ty(src, fx))
    ety = nth(0, vi)
    chk = (
        raise_err(("unsupported on wasm32: v.extract lane " + format_sexp(nth(1, rem))))
        if (pairp(xa_air_v_param_type(d)) or (not numberp(k)) or (k < 0) or (k >= nth(1, vi)))
        else True
    )
    r = (
        xa_be_wasm_op(src, 123, None, fx, mc, acc)
        if al_truthy(xa_be_wasm_vfl_p(ety))
        else xa_be_wasm_vlane_i64(src, ety, k, fx, mc, acc)
    )
    pr = (cons(125, xa_obj_wasm_simd_lane(31, k, head(r))) if al_equal(ety, "f32") else (cons(124, xa_obj_wasm_simd_lane(33, k, head(r))) if al_equal(ety, "f64") else cons(126, head(r))))
    return cons(xa_be_wasm_set(xa_air_v_dst_name(d), head(pr), fx, tail(pr)), tail(r))

# Lower v.movemask: the lane sign bits in lane order (bit i from lane i, like pmovmskb / movmskps) through
# i8x16/i16x8/i32x4/i64x2.bitmask, zero-extended to the i64 destination.
def xa_be_wasm_emit_vmovemask(ins, fx, mc, acc):
    args = xa_air_inst_args(ins)
    src = (nth(1, args) if al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")) else head(args))
    ety = nth(0, xa_be_wasm_vinfo(xa_be_wasm_vop_ty(src, fx)))
    code = (100 if al_equal(ety, "i8") else (132 if al_equal(ety, "i16") else (164 if (al_equal(ety, "i32") or al_equal(ety, "f32")) else 196)))
    r = xa_be_wasm_op(src, 123, None, fx, mc, acc)
    return cons(
        xa_be_wasm_set(
            xa_air_v_dst_name(head(xa_air_inst_dsts(ins))),
            126,
            fx,
            cons(173, xa_obj_wasm_simd(code, head(r)))
        ),
        tail(r)
    )

# Lower v.widen of the low lanes to double width (the verified forms): i64x2.extend_low_i32x4_s for i32 -> i64 and
# f64x2.promote_low_f32x4 for f32 -> f64.
def xa_be_wasm_emit_vwiden(ins, fx, mc, acc):
    args = xa_air_inst_args(ins)
    has_ty = al_eq(xa_air_v_op_tag(head(args)), sym("imm-type"))
    src = (nth(1, args) if al_truthy(has_ty) else head(args))
    d = head(xa_air_inst_dsts(ins))
    dety = nth(
        0,
        xa_be_wasm_vinfo((xa_air_v_op_arg1(head(args)) if al_truthy(has_ty) else xa_air_v_param_type(d)))
    )
    sety = nth(0, xa_be_wasm_vinfo(xa_be_wasm_vop_ty(src, fx)))
    code = (199 if (al_equal(dety, "i64") and al_equal(sety, "i32")) else (95 if (al_equal(dety, "f64") and al_equal(sety, "f32")) else raise_err(("unsupported on wasm32: v.widen " + (sety + (" -> " + dety))))))
    r = xa_be_wasm_op(src, 123, None, fx, mc, acc)
    return cons(xa_be_wasm_set(xa_air_v_dst_name(d), 123, fx, xa_obj_wasm_simd(code, head(r))), tail(r))

# Fold integer lanes k..n-1 of src into the i64 accumulator local tb with reduction rop (min/max select the lane
# on lane < acc / lane > acc, as the AArch64 csel fold).
def xa_be_wasm_vred_i(rop, src, ety, k, n, fx, mc, acc):
    if (k >= n):
        return cons(acc, mc)
    else:
        tb = fx.get("tb")
        tc = fx.get("tc")
        r = xa_be_wasm_vlane_i64(src, ety, k, fx, mc, acc)
        a1 = (
            xa_be_wasm_asm(
                head(r),
                lset(tc),
                lget(tc),
                lget(tb),
                lget(tc),
                lget(tb),
                op((83 if al_equal(rop, "min") else 85)),
                select(),
                lset(tb)
            )
            if (al_equal(rop, "min") or al_equal(rop, "max"))
            else xa_be_wasm_asm(
                head(r),
                lget(tb),
                op(
                    xa_be_wasm_str_case(
                        rop,
                        "mul"(126),
                        "and"(131),
                        "or"(132),
                        "xor"(133),
                        "add"(124),
                        else_(raise_err(("unsupported on wasm32: v.reduce " + rop)))
                    )
                ),
                lset(tb)
            )
        )
        return xa_be_wasm_vred_i(rop, src, ety, al_wrap((k + 1)), n, fx, tail(r), a1)

# Fold float lanes k..n-1 of src into the f64 accumulator local tf: add/mul in lane order, min/max keeping a NaN
# accumulator, else taking a NaN lane, else the ordered min/max (the AArch64 kit's fold, bit for bit).
def xa_be_wasm_vred_f(rop, src, ety, k, n, fx, mc, acc):
    if (k >= n):
        return cons(acc, mc)
    else:
        tf = fx.get("tf")
        tf2 = fx.get("tf2")
        r = xa_be_wasm_vlane_f64(src, ety, k, fx, mc, acc)
        a1 = (
            xa_be_wasm_asm(
                head(r),
                lset(tf2),
                lget(tf),
                lget(tf2),
                lget(tf),
                lget(tf),
                op(98),
                lget(tf),
                lget(tf2),
                op((101 if al_equal(rop, "min") else 102)),
                op(114),
                select(),
                lset(tf)
            )
            if (al_equal(rop, "min") or al_equal(rop, "max"))
            else xa_be_wasm_asm(
                head(r),
                lset(tf2),
                lget(tf),
                lget(tf2),
                op(
                    xa_be_wasm_str_case(
                        rop,
                        "mul"(162),
                        "add"(160),
                        else_(raise_err(("unsupported on wasm32: v.reduce " + rop)))
                    )
                ),
                lset(tf)
            )
        )
        return xa_be_wasm_vred_f(rop, src, ety, al_wrap((k + 1)), n, fx, tail(r), a1)

# Keep the reduction accumulator on the stack in lane order, including f32's wide intermediate.
def xa_be_wasm_vred_stack(code, src, ety, k, n, fx, mc, acc):
    if (k >= n):
        return cons(acc, mc)
    else:
        r = (
            xa_be_wasm_vlane_f64(src, ety, k, fx, mc, acc)
            if al_truthy(xa_be_wasm_vfl_p(ety))
            else xa_be_wasm_vlane_i64(src, ety, k, fx, mc, acc)
        )
        return xa_be_wasm_vred_stack(code, src, ety, al_wrap((k + 1)), n, fx, tail(r), (head(r) if al_num_eq(k, 0) else cons(code, head(r))))

# Select a stack-fold instruction only where the scalar lane order and operand types stay unchanged.
def xa_be_wasm_vred_stack_op(rop, ety):
    if al_truthy(xa_be_wasm_vfl_p(ety)):
        return xa_be_wasm_str_case(rop, "add"(160), "mul"(162), else_(None))
    else:
        return xa_be_wasm_str_case(rop, "add"(124), "mul"(126), "and"(131), "or"(132), "xor"(133), else_(None))

# Lower v.reduce (add mul and or xor min max, default add) of all lanes in lane order: integer lanes in i64 then
# wrapped to the lane width, float lanes in f64 with one final rounding for f32.
def xa_be_wasm_emit_vreduce(ins, fx, mc, acc):
    args = xa_air_inst_args(ins)
    has_rop = al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))
    rop = (string_downcase(str(xa_air_v_op_arg1(head(args)))) if al_truthy(has_rop) else "add")
    rem = (tail(args) if al_truthy(has_rop) else args)
    src = (nth(1, rem) if al_eq(xa_air_v_op_tag(head(rem)), sym("imm-type")) else head(rem))
    vi = xa_be_wasm_vinfo(xa_be_wasm_vop_ty(src, fx))
    ety = nth(0, vi)
    d0 = xa_air_v_dst_name(head(xa_air_inst_dsts(ins)))
    code = xa_be_wasm_vred_stack_op(rop, ety)
    if (not (code is None)):
        r = xa_be_wasm_vred_stack(code, src, ety, 0, nth(1, vi), fx, mc, acc)
        a = head(r)
        return cons(
            (xa_be_wasm_set(d0, 125, fx, cons(182, a)) if al_equal(ety, "f32") else (xa_be_wasm_set(d0, 124, fx, a) if al_equal(ety, "f64") else xa_be_wasm_set(d0, 126, fx, xa_be_wasm_wrap(ety, a)))),
            tail(r)
        )
    elif al_truthy(xa_be_wasm_vfl_p(ety)):
        tf = fx.get("tf")
        r0 = xa_be_wasm_vlane_f64(src, ety, 0, fx, mc, acc)
        r1 = xa_be_wasm_vred_f(rop, src, ety, 1, nth(1, vi), fx, tail(r0), xa_obj_wasm_local_set(tf, head(r0)))
        a2 = xa_obj_wasm_local_get(tf, head(r1))
        return cons(
            (
                xa_be_wasm_set(d0, 125, fx, cons(182, a2))
                if al_equal(ety, "f32")
                else xa_be_wasm_set(d0, 124, fx, a2)
            ),
            tail(r1)
        )
    else:
        tb = fx.get("tb")
        r0 = xa_be_wasm_vlane_i64(src, ety, 0, fx, mc, acc)
        r1 = xa_be_wasm_vred_i(rop, src, ety, 1, nth(1, vi), fx, tail(r0), xa_obj_wasm_local_set(tb, head(r0)))
        return cons(
            xa_be_wasm_set(d0, 126, fx, xa_be_wasm_wrap(ety, xa_obj_wasm_local_get(tb, head(r1)))),
            tail(r1)
        )

# SIMD128-lowered v.* ops beyond v.load / v.store / v.zeroupper (used by the fail-closed pre-scan).
def xa_be_wasm_simd_op_p(op):
    return (
        al_equal(op, "v.add") or
        (
            al_equal(op, "v.sub") or
            (
                al_equal(op, "v.mul") or
                (
                    al_equal(op, "v.min") or
                    (
                        al_equal(op, "v.max") or
                        (
                            al_equal(op, "v.and") or
                            (
                                al_equal(op, "v.or") or
                                (
                                    al_equal(op, "v.xor") or
                                    (
                                        al_equal(op, "v.cmpeq") or
                                        (
                                            al_equal(op, "v.cmpgt") or
                                            (
                                                al_equal(op, "v.fma") or
                                                (
                                                    al_equal(op, "v.sdot") or
                                                    (
                                                        al_equal(op, "v.broadcast") or
                                                        (
                                                            al_equal(op, "v.pack") or
                                                            (
                                                                al_equal(op, "v.packh") or
                                                                (
                                                                    al_equal(op, "v.extract") or
                                                                    (
                                                                        al_equal(op, "v.movemask") or
                                                                        (
                                                                            al_equal(op, "v.widen") or
                                                                            (
                                                                                al_equal(op, "v.reduce") or
                                                                                (
                                                                                    al_equal(op, "v.div") or
                                                                                    (al_equal(op, "v.sqrt") or (al_equal(op, "v.f16.widen") or al_equal(op, "v.f16.narrow")))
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

# Whether op is a v.* vector op (the fail-closed pre-scan width-checks every one of them).
def xa_be_wasm_vop_p(op):
    return (stringp(op) and (al_bool((al_len(op) > 2)) and al_equal(al_sub(op, 0, 2), "v.")))

# Whether vector type ty is a 16-byte (vec T N), the only width SIMD128 holds in one v128.
def xa_be_wasm_v128_ty_p(ty):
    return (
        pairp(ty) and
        (al_eq(head(ty), sym("vec")) and al_bool(al_num_eq(nth(3, xa_be_x64_vec_info(ty)), 16)))
    )

# Whether any vector type among the dsts types is not 16 bytes wide.
def xa_be_wasm_v_wide_dsts_p(dsts):
    if (dsts is None):
        return None
    elif al_truthy(xa_be_wasm_v_wide_ty_p(xa_air_v_param_type(head(dsts)))):
        return True
    else:
        return xa_be_wasm_v_wide_dsts_p(tail(dsts))

# Whether ty is a (vec T N) type that is not 16 bytes wide (scalar types are never wide).
def xa_be_wasm_v_wide_ty_p(ty):
    return (
        pairp(ty) and
        (al_eq(head(ty), sym("vec")) and al_bool((not al_truthy(xa_be_wasm_v128_ty_p(ty)))))
    )

# Whether v.* op names a vector type SIMD128 cannot hold: a v.load / v.store whose leading imm-type is not a 16-byte
# vector, any other v.* op whose leading imm-type or result is a vector of another width (every vector operand is
# some v.* op's result, so checking all of them covers every operand too).
def xa_be_wasm_v_wide_p(op, args, dsts):
    a0 = (head(args) if pairp(args) else None)
    ty = (xa_air_v_op_arg1(a0) if al_eq(xa_air_v_op_tag(a0), sym("imm-type")) else None)
    if (al_equal(op, "v.load") or al_equal(op, "v.store")):
        return al_bool((not al_truthy(xa_be_wasm_v128_ty_p(ty))))
    elif al_truthy(xa_be_wasm_v_wide_ty_p(ty)):
        return True
    else:
        return xa_be_wasm_v_wide_dsts_p(dsts)

# Pass 1 of bytecode peephole: elide single-use `local.set L; local.get L`, self-copy `local.get L; local.set L`,
# dead `local.tee L` (0 gets), and turn dead `local.set L` into `drop`.
def xa_be_wasm_peep_dead_rw(xs, np, gc, sc, tc, acc):
    if (xs is None):
        return reverse(acc)
    elif pairp(head(xs)):
        return xa_be_wasm_peep_dead_rw(tail(xs), np, gc, sc, tc, cons(head(xs), acc))
    elif al_num_eq(head(xs), 34):
        r1 = xa_obj_wasm_pp_uleb(tail(xs), 0, 1)
        idx = head(r1)
        if ((idx >= np) and (gc.get(idx) is None)):
            return xa_be_wasm_peep_dead_rw(tail(r1), np, gc, sc, tc, acc)
        else:
            cp = xa_obj_wasm_pp_copy_imm(34, tail(xs), cons(34, acc))
            return xa_be_wasm_peep_dead_rw(head(cp), np, gc, sc, tc, tail(cp))
    elif al_num_eq(head(xs), 32):
        r1 = xa_obj_wasm_pp_uleb(tail(xs), 0, 1)
        idx = head(r1)
        sk = xa_obj_wasm_pp_skip_dbg(tail(r1), acc)
        r2 = head(sk)
        if (pairp(r2) and
            (not pairp(head(r2))) and
            al_num_eq(head(r2), 33) and
            al_num_eq(head(xa_obj_wasm_pp_uleb(tail(r2), 0, 1)), idx)):
            return xa_be_wasm_peep_dead_rw(tail(xa_obj_wasm_pp_uleb(tail(r2), 0, 1)), np, gc, sc, tc, tail(sk))
        else:
            cp = xa_obj_wasm_pp_copy_imm(32, tail(xs), cons(32, acc))
            return xa_be_wasm_peep_dead_rw(head(cp), np, gc, sc, tc, tail(cp))
    elif al_num_eq(head(xs), 33):
        r1 = xa_obj_wasm_pp_uleb(tail(xs), 0, 1)
        idx = head(r1)
        rest = tail(r1)
        if ((idx >= np) and (gc.get(idx) is None) and (tc.get(idx) is None)):
            return xa_be_wasm_peep_dead_rw(rest, np, gc, sc, tc, cons(26, acc))
        elif ((idx >= np) and
            al_equal(sc.get(idx), 1) and
            al_equal(gc.get(idx), 1) and
            (tc.get(idx) is None)):
            sk = xa_obj_wasm_pp_skip_dbg(rest, acc)
            rest2 = head(sk)
            if (pairp(rest2) and (not pairp(head(rest2))) and al_num_eq(head(rest2), 32)):
                r2 = xa_obj_wasm_pp_uleb(tail(rest2), 0, 1)
                if al_num_eq(head(r2), idx):
                    return xa_be_wasm_peep_dead_rw(tail(r2), np, gc, sc, tc, tail(sk))
                else:
                    cp = xa_obj_wasm_pp_copy_imm(33, tail(xs), cons(33, acc))
                    return xa_be_wasm_peep_dead_rw(head(cp), np, gc, sc, tc, tail(cp))
            else:
                cp = xa_obj_wasm_pp_copy_imm(33, tail(xs), cons(33, acc))
                return xa_be_wasm_peep_dead_rw(head(cp), np, gc, sc, tc, tail(cp))
        else:
            cp = xa_obj_wasm_pp_copy_imm(33, tail(xs), cons(33, acc))
            return xa_be_wasm_peep_dead_rw(head(cp), np, gc, sc, tc, tail(cp))
    else:
        cp = xa_obj_wasm_pp_copy_imm(head(xs), tail(xs), cons(head(xs), acc))
        return xa_be_wasm_peep_dead_rw(head(cp), np, gc, sc, tc, tail(cp))

# Fold identity `i32.const 1; i32.and` (after bool), `i32.const -1; i32.and`, or `i64.const -1; i64.and`.
def xa_be_wasm_peep_and_id(and_op, next_prev, rest, acc):
    sk = xa_obj_wasm_pp_skip_dbg(rest, acc)
    r = head(sk)
    if (pairp(r) and (not pairp(head(r))) and al_num_eq(head(r), and_op)):
        return [tail(r), next_prev, tail(sk)]
    else:
        return None

# Match `i64.const 3; i64.shl; [i64.const 8*K; i64.add/sub;] i64.const 3; i64.shr_s` right after a 32-bit or
# narrower i64 producer (`i64.extend_i32_{s,u}` or `i64.load{8,16,32}_{s,u}`), unscaling `8*K -> K` (saving 6+ B).
def xa_be_wasm_peep_narrow_unscale(after_prod, acc_prod):
    sk1 = xa_obj_wasm_pp_skip_dbg(after_prod, acc_prod)
    r1 = head(sk1)
    if (not (pairp(r1) and
        (not pairp(head(r1))) and
        al_num_eq(head(r1), 66) and
        pairp(tail(r1)) and
        (not pairp(head(tail(r1)))) and
        al_num_eq(head(tail(r1)), 3))):
        return None
    else:
        sk2 = xa_obj_wasm_pp_skip_dbg(tail(tail(r1)), tail(sk1))
        r2 = head(sk2)
        if (not (pairp(r2) and (not pairp(head(r2))) and al_num_eq(head(r2), 134))):
            return None
        else:
            sk3 = xa_obj_wasm_pp_skip_dbg(tail(r2), tail(sk2))
            r3 = head(sk3)
            if (not (pairp(r3) and (not pairp(head(r3))) and al_num_eq(head(r3), 66) and pairp(tail(r3)))):
                return None
            else:
                sl = xa_be_wasm_peep_sleb(tail(r3), 0, 1)
                cv = head(sl)
                sk4 = xa_obj_wasm_pp_skip_dbg(tail(sl), tail(sk3))
                r4 = head(sk4)
                if (al_equal(cv, 3) and pairp(r4) and (not pairp(head(r4))) and al_num_eq(head(r4), 135)):
                    return [tail(r4), None, tail(sk4)]
                elif (numberp(cv) and
                    (cv >= -2147483648) and
                    (cv <= 2147483640) and
                    al_num_eq((cv & 7), 0) and
                    pairp(r4) and
                    (not pairp(head(r4))) and
                    (al_num_eq(head(r4), 124) or al_num_eq(head(r4), 125))):
                    aop = head(r4)
                    sk5 = xa_obj_wasm_pp_skip_dbg(tail(r4), tail(sk4))
                    r5 = head(sk5)
                    if (not (pairp(r5) and
                        (not pairp(head(r5))) and
                        al_num_eq(head(r5), 66) and
                        pairp(tail(r5)) and
                        (not pairp(head(tail(r5)))) and
                        al_num_eq(head(tail(r5)), 3))):
                        return None
                    else:
                        sk6 = xa_obj_wasm_pp_skip_dbg(tail(tail(r5)), tail(sk5))
                        r6 = head(sk6)
                        if (pairp(r6) and (not pairp(head(r6))) and al_num_eq(head(r6), 135)):
                            k = (cv >> 3)
                            a1 = (tail(sk6) if al_num_eq(k, 0) else cons(aop, xa_obj_wasm_i64_const(k, tail(sk6))))
                            return [tail(r6), None, a1]
                        else:
                            return None
                else:
                    return None

# Classify function name `nm` + approximate token count `ntok` into a 1-char LZ77 cluster prefix:
# "0" = runtime `rt_*`, "1" = small getters/stubs (`<= 45` tokens), "2" = `make-*` constructors, "3" = other.
# local
def xa_be_wasm_kind_pfx(nm, ntok):
    n = al_len(nm)
    if ((n >= 3) and al_equal(al_sub(nm, 0, 3), "rt_")):
        return "0"
    elif (ntok <= 45):
        return "1"
    elif al_truthy((
        lambda sl:
            (al_bool((sl >= 0)) or (al_bool((n >= 5)) and al_equal(al_sub(nm, 0, 5), "make-")))
    )(string_find(nm, "/make-", 0))):
        return "2"
    else:
        return "3"

# Build map `old-idx -> func-name` from `nms` starting at `i`.
def xa_be_wasm_nm_map(nms, i, m):
    if (nms is None):
        return m
    else:
        return xa_be_wasm_nm_map(tail(nms), al_wrap((i + 1)), map_put(m, i, head(nms)))

# Lexicographic byte comparison `a < b` (tail-recursive, Stage-0 safe).
# local
def xa_be_wasm_str_lt(a, b, i, na, nb):
    if (i >= na):
        return al_bool((na < nb))
    elif (i >= nb):
        return None
    else:
        ca = al_at(a, i)
        cb = al_at(b, i)
        if al_num_eq(ca, cb):
            return xa_be_wasm_str_lt(a, b, al_wrap((i + 1)), na, nb)
        else:
            return al_bool((ca < cb))

# Compare two `(name . (old-idx . fn-rec))` entries by `(name, old-idx)` ascending.
# local
def xa_be_wasm_nm_lt(a, b):
    sa = head(a)
    sb = head(b)
    if al_equal(sa, sb):
        return al_bool((head(tail(a)) < head(tail(b))))
    else:
        return xa_be_wasm_str_lt(sa, sb, 0, al_len(sa), al_len(sb))

# Merge two name-sorted entry lists.
# local
def xa_be_wasm_nm_merge(a, b, acc):
    if (a is None):
        return xa_obj_wasm_bs(b, acc)
    elif (b is None):
        return xa_obj_wasm_bs(a, acc)
    elif al_truthy(xa_be_wasm_nm_lt(head(a), head(b))):
        return xa_be_wasm_nm_merge(tail(a), b, cons(head(a), acc))
    else:
        return xa_be_wasm_nm_merge(a, tail(b), cons(head(b), acc))

# Merge adjacent sorted run pairs in one tail-recursive pass.
# local
def xa_be_wasm_nm_pass(runs, acc):
    if (runs is None):
        return acc
    elif (tail(runs) is None):
        return cons(head(runs), acc)
    else:
        return xa_be_wasm_nm_pass(tail(tail(runs)), cons(reverse(xa_be_wasm_nm_merge(head(runs), head(tail(runs)), None)), acc))

# Repeatedly merge name-sorted runs until one sorted list remains (tail-recursive, Stage-0 safe).
# local
def xa_be_wasm_nm_fold(runs):
    if (runs is None):
        return None
    elif (tail(runs) is None):
        return head(runs)
    else:
        return xa_be_wasm_nm_fold(xa_be_wasm_nm_pass(runs, None))

# Count non-`dbg` tokens in a reversed body so `-g` DWARF markers never alter LZ77 function clustering.
# local
def xa_be_wasm_nodbg_len(xs, n):
    if (xs is None):
        return n
    elif (pairp(head(xs)) and al_eq(head(head(xs)), sym("dbg"))):
        return xa_be_wasm_nodbg_len(tail(xs), n)
    else:
        return xa_be_wasm_nodbg_len(tail(xs), al_wrap((n + 1)))

# Re-key cold hot-entries with `((cat kind-pfx nm) . (old-idx . fn-rec))` for LZ77-friendly clustering.
# local
def xa_be_wasm_rekey_nm(es, nm_m, acc):
    if (es is None):
        return reverse(acc)
    else:
        e = head(es)
        idx = head(tail(e))
        rev_body = nth(2, tail(tail(e)))
        nm = (lambda v: ("" if (v is None) else v))(nm_m.get(idx))
        k = (xa_be_wasm_kind_pfx(nm, xa_be_wasm_nodbg_len(rev_body, 0)) + nm)
        return xa_be_wasm_rekey_nm(tail(es), nm_m, cons(cons(k, tail(e)), acc))

# Partition hot-entries `es` into `(cons named unnamed)` using `nm-m`, keeping unnamed thunks for the contiguous tail.
# local
def xa_be_wasm_split_named(es, nm_m, named, unnamed):
    if (es is None):
        return cons(reverse(named), reverse(unnamed))
    else:
        e = head(es)
        idx = head(tail(e))
        if (xa_be_wasm_debug_name(nm_m.get(idx)) is None):
            return xa_be_wasm_split_named(tail(es), nm_m, named, cons(cons("", tail(e)), unnamed))
        else:
            return xa_be_wasm_split_named(tail(es), nm_m, cons(e, named), unnamed)

# Order surviving functions for `--wasm-compact`: top `128 - nimp` hottest named callees in 1-byte ULEB128 indices,
# remaining named functions clustered by `(kind, name)` for Gzip LZ77 matches, and unnamed thunks at the tail.
# local
def xa_be_wasm_compact_order(fs, nimp, seen, all_nms):
    cnts = xa_obj_wasm_pp_call_counts(fs, nimp, seen, {})
    sorted = xa_obj_wasm_pp_sort_hot(xa_obj_wasm_pp_hot_ents(fs, nimp, seen, cnts, None))
    nm_m = xa_be_wasm_nm_map(all_nms, 0, {})
    part = xa_be_wasm_split_named(sorted, nm_m, None, None)
    sp = xa_obj_wasm_pp_split(head(part), al_wrap((128 - nimp)), None)
    hot = head(sp)
    cold = xa_be_wasm_nm_fold(xa_obj_elf_singletons(xa_be_wasm_rekey_nm(tail(sp), nm_m, None), None))
    thunks = xa_be_wasm_nm_fold(xa_obj_elf_singletons(tail(part), None))
    return xa_append_fast(hot, xa_append_fast(cold, thunks))

# Compact Wasm32 shaker: places the top `128 - nimp` hottest named callees in 1-byte ULEB128 indices `nimp..127`,
# clusters remaining named functions by `(kind, name)` for Gzip LZ77 matches, and keeps unnamed thunks at the tail.
def xa_be_wasm_shake_compact(fs, nimp, roots, all_nms):
    seen = xa_obj_wasm_pp_reach(roots, xa_obj_wasm_pp_callmap(fs, nimp, {}), {})
    imp_m = xa_obj_wasm_pp_imp_map(0, nimp, {})
    if (al_wrap((nimp + al_len(seen))) <= 128):
        remap = xa_obj_wasm_pp_renum(fs, nimp, nimp, seen, imp_m)
        return cons(xa_obj_wasm_pp_keep(fs, nimp, seen, remap, None), remap)
    else:
        ordered = xa_be_wasm_compact_order(fs, nimp, seen, all_nms)
        remap = xa_obj_wasm_pp_hot_renum(ordered, nimp, imp_m)
        return cons(xa_obj_wasm_pp_hot_keep(ordered, remap, None), remap)

# Like `xa-be-wasm-shake-compact`, returning `(list funcs remap exact-dbg-rows lmaps)` so `-g` preserves exact Code bytes.
def xa_be_wasm_shake_compact_dbg(fs, nimp, roots, all_nms):
    seen = xa_obj_wasm_pp_reach(roots, xa_obj_wasm_pp_callmap(fs, nimp, {}), {})
    imp_m = xa_obj_wasm_pp_imp_map(0, nimp, {})
    if (al_wrap((nimp + al_len(seen))) <= 128):
        remap = xa_obj_wasm_pp_renum(fs, nimp, nimp, seen, imp_m)
        kr = xa_obj_wasm_pp_keep_dbg(fs, nimp, seen, remap, None, None, None)
        return [nth(0, kr), remap, nth(1, kr), nth(2, kr)]
    else:
        ordered = xa_be_wasm_compact_order(fs, nimp, seen, all_nms)
        remap = xa_obj_wasm_pp_hot_renum(ordered, nimp, imp_m)
        kr = xa_obj_wasm_pp_hot_keep_dbg(ordered, remap, None, None, None)
        return [nth(0, kr), remap, nth(1, kr), nth(2, kr)]

# True when operand `opnd` is a non-heap-pointer immediate (`imm-i` within 61-bit fixnum range, or `imm-nil`/`imm-true`/`imm-bool`).
# Rejects wide BigInt `imm-i` constants (which lower to heap BigInt objects via `xbig_*` and MUST stay GC-rooted).
# local
def xa_be_wasm_imm_const_opnd_p(opnd):
    tg = xa_air_v_op_tag(opnd)
    if (al_eq(tg, sym("imm-nil")) or al_eq(tg, sym("imm-true")) or al_eq(tg, sym("imm-bool"))):
        return True
    elif al_eq(tg, sym("imm-i")):
        v = xa_air_v_op_arg1(opnd)
        return (
            numberp(v) and
            (
                al_bool((not f64p(v))) and
                (al_bool((v >= -1152921504606846976)) and al_bool((v <= 1152921504606846975)))
            )
        )
    else:
        return None

# True when any block in `blks[i..nb-1]` carries the `"handler"` attribute (in-function catch handler).
# local
def xa_be_wasm_imm_has_hnd_p(blks, i: int, nb: int):
    if (i >= nb):
        return None
    elif al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(xa_air_v_blk_at(blks, i)), "handler")):
        return True
    else:
        return xa_be_wasm_imm_has_hnd_p(blks, al_wrap((i + 1)), nb)

# Scan instructions of one block to collect proven non-heap-pointer (`fix` / `nil` / `t`) `val` names.
# In block 0 before any GC safepoint (and only when `has-hnd` is false, so failed `chk_i64` cannot jump to an
# in-function catch handler), `call.rt rt_wasm_chk_i64(v)` proves `v` is a tagged fixnum for its lifetime.
# local
def xa_be_wasm_imm_insts(insts, i, n, imm_m, imm_fns, blk0_p, has_hnd, safe_seen, empty_ng):
    if (i >= n):
        return imm_m
    else:
        ins = xa_air_v_inst_at(insts, i)
        op = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        dst = xa_air_sroa_dst1(ins)
        m1 = (map_put(imm_m, dst, True) if (al_truthy(dst) and
            al_equal(op, "h.const") and
            pairp(args) and
            al_truthy(xa_be_wasm_imm_const_opnd_p(head(args)))) else (map_put(imm_m, dst, True) if (al_truthy(dst) and al_equal(op, "l.tag.fix")) else ((
            lambda cn:
                (map_put(imm_m, dst, True) if (al_truthy(dst) and (not al_truthy(has_hnd)) and al_equal(cn, "rt_wasm_sget_i64")) else (map_put(imm_m, xa_air_v_op_arg1(nth(1, args)), True) if (al_truthy(blk0_p) and
                    (not al_truthy(has_hnd)) and
                    (not al_truthy(safe_seen)) and
                    al_equal(cn, "rt_wasm_chk_i64") and
                    al_num_eq(xa_list_len(args), 2) and
                    al_eq(xa_air_v_op_tag(nth(1, args)), sym("var"))) else imm_m))
        )(xa_air_v_callee_name(args)) if (al_equal(op, "call.rt") and pairp(args)) else (map_put(imm_m, dst, True) if (al_truthy(dst) and
            (al_equal(op, "call") or al_equal(op, "call.u")) and
            pairp(args) and
            (not (imm_fns.get(xa_air_v_callee_name(args)) is None))) else imm_m))))
        ss1 = (
            safe_seen
            if al_truthy(safe_seen)
            else (xa_be_wasm_safepoint_p(ins, empty_ng) if al_truthy(blk0_p) else None)
        )
        return xa_be_wasm_imm_insts(insts, al_wrap((i + 1)), n, m1, imm_fns, blk0_p, has_hnd, ss1, empty_ng)

# Scan all blocks of `fn` to collect proven non-heap-pointer `val` names.
# local
def xa_be_wasm_imm_blks(blks, bi, nb, imm_m, imm_fns, has_hnd, empty_ng):
    if (bi >= nb):
        return imm_m
    else:
        b = xa_air_v_blk_at(blks, bi)
        insts = xa_air_blk_insts(b)
        m1 = xa_be_wasm_imm_insts(insts, 0, xa_air_v_ninsts(insts), imm_m, imm_fns, al_bool(al_num_eq(bi, 0)), has_hnd, None, empty_ng)
        return xa_be_wasm_imm_blks(blks, al_wrap((bi + 1)), nb, m1, imm_fns, has_hnd, empty_ng)

# True when every return terminator across `blks` yields a proven non-heap-pointer immediate (rejecting unknown forms).
# local
def xa_be_wasm_imm_rets_ok_p(blks, bi, nb, imm_m, imm_fns):
    if (bi >= nb):
        return True
    else:
        b = xa_air_v_blk_at(blks, bi)
        tm = xa_air_blk_term(b)
        op = ("" if (tm is None) else str(xa_air_term_op(tm)))
        ta = (None if (tm is None) else xa_air_term_args(tm))
        ok = ((
            al_or(
                xa_be_wasm_imm_const_opnd_p(head(ta)),
                lambda: (
                    al_eq(xa_air_v_op_tag(head(ta)), sym("var")) and
                    al_bool((not (imm_m.get(xa_air_v_op_arg1(head(ta))) is None)))
                )
            )
            if al_num_eq(xa_list_len(ta), 1)
            else None
        ) if al_equal(op, "ret") else ((pairp(ta) and al_equal(xa_air_v_callee_name(ta), "rt_wasm_sget_i64")) if al_equal(op, "tailcall.rt") else ((pairp(ta) and al_bool((not (imm_fns.get(xa_air_v_callee_name(ta)) is None)))) if (al_equal(op, "tailcall") or al_equal(op, "tailcall.u")) else (True if (al_equal(op, "jump") or
            al_equal(op, "br") or
            al_equal(op, "switch") or
            al_equal(op, "trap") or
            al_equal(op, "unreachable") or
            al_equal(op, "h.case")) else None))))
        if al_truthy(ok):
            return xa_be_wasm_imm_rets_ok_p(blks, al_wrap((bi + 1)), nb, imm_m, imm_fns)
        else:
            return None

# Collect names of 1-val-return functions in `fns` whose return value is proven immediate (`fix`/`nil`/`t`).
def xa_be_wasm_imm_ret_round(fns, imm_fns, acc, empty_ng):
    if (fns is None):
        return acc
    else:
        fn = head(fns)
        rets = xa_air_fn_rets(fn)
        blks = xa_air_fn_blocks(fn)
        nb = xa_air_v_nblks(blks)
        ok = (
            (
                (
                    (
                        lambda hh:
                            (
                                lambda im:
                                    xa_be_wasm_imm_rets_ok_p(blks, 0, nb, im, imm_fns)
                            )(xa_be_wasm_imm_blks(blks, 0, nb, {}, imm_fns, hh, empty_ng))
                    )(xa_be_wasm_imm_has_hnd_p(blks, 0, nb))
                    if (nb > 0)
                    else None
                )
                if al_equal(head(rets), "val")
                else None
            )
            if al_num_eq(xa_list_len(rets), 1)
            else None
        )
        return xa_be_wasm_imm_ret_round(tail(fns), imm_fns, (map_put(acc, xa_air_fn_name(fn), True) if al_truthy(ok) else acc), empty_ng)

# Stamp `"nogc-imm"` fact onto proven immediate `val` entries in `vt` while preserving all 6 SSA metadata fields.
# local
def xa_be_wasm_stamp_vt(ks, vt):
    if (ks is None):
        return vt
    else:
        k = head(ks)
        e = vt.get(k)
        vt1 = (
            map_put(vt, k, cons(nth(0, e), cons(nth(1, e), cons(cons("nogc-imm", nth(2, e)), tail(tail(tail(e)))))))
            if (pairp(e) and
                al_equal(xa_be_wasm_tyname(nth(1, e)), "val") and
                (not al_truthy(xa_air_v_has_fact_p(nth(2, e), "fix"))) and
                (not al_truthy(xa_air_v_has_fact_p(nth(2, e), "nogc-imm"))))
            else vt
        )
        return xa_be_wasm_stamp_vt(tail(ks), vt1)

# Stamp "nogc-imm" across all functions in `fns` using `imm-fns`.
def xa_be_wasm_stamp_imm_fns(fns, imm_fns, empty_ng, acc):
    if (fns is None):
        return reverse(acc)
    else:
        fn = head(fns)
        blks = xa_air_fn_blocks(fn)
        nb = xa_air_v_nblks(blks)
        im = (
            xa_be_wasm_imm_blks(blks, 0, nb, {}, imm_fns, xa_be_wasm_imm_has_hnd_p(blks, 0, nb), empty_ng)
            if (nb > 0)
            else {}
        )
        fn1 = (
            fn
            if al_num_eq(al_len(im), 0)
            else (
                lambda vt0:
                    (
                        lambda vt1:
                            xa_air_mk_fn(
                                xa_air_fn_name(fn),
                                xa_air_fn_params(fn),
                                xa_air_fn_rets(fn),
                                xa_air_fn_effects(fn),
                                xa_air_fn_caps(fn),
                                blks,
                                vt1,
                                xa_air_fn_valord(fn),
                                xa_air_fn_blkidx(fn),
                                xa_air_fn_attrs(fn)
                            )
                    )(xa_be_wasm_stamp_vt(map_keys(im), vt0))
            )(xa_air_fn_valtbl(fn))
        )
        return xa_be_wasm_stamp_imm_fns(tail(fns), imm_fns, empty_ng, cons(fn1, acc))

# Recompute cached `$g_tsb` from restored `$fp` (0 when `$fp == 0`, else `(fp - 8) - 8 * load_i32(fp - 8)`),
# using i32 scratch local `tmp` so unwind/host-return/reset paths never leave `$g_tsb` pointing at an unwound frame.
def xa_be_wasm_sync_tsb_from_fp(tmp, acc):
    return xa_be_wasm_asm(
        acc,
        gget(xa_be_wasm_g_fp()),
        op(167),
        ltee(tmp),
        if_(64),
        lget(tmp),
        i32(8),
        op(107),
        ltee(tmp),
        lget(tmp),
        mem(40, 2, 0),
        i32(3),
        op(116),
        op(107),
        gset(xa_be_wasm_g_tsb()),
        else_(),
        i32(0),
        gset(xa_be_wasm_g_tsb()),
        end()
    )

# Write `$g_tsb` from local `loc` strictly in `--wasm-compact` mode (zero readers exist in default mode).
def xa_be_wasm_set_tsb_opt(loc, mc, acc):
    if al_truthy(xa_be_wasm_o(mc, "compact")):
        return xa_be_wasm_asm(acc, lget(loc), gset(xa_be_wasm_g_tsb()))
    else:
        return acc

# Zero `n` 8-byte GC shadow slots at `tsb`: direct `i64.store 0` for `n <= 4` avoids V8/JSC dynamic `memory.fill` stubs.
def xa_be_wasm_pro_zero_slots(tsb, n, nb, acc):
    return xa_be_wasm_asm(
        acc,
        lget(n),
        if_(64),
        lget(n),
        i32(4),
        op(77),
        if_(64),
        lget(tsb),
        i64(0),
        mem(55, 3, 0),
        lget(n),
        i32(2),
        op(79),
        if_(64),
        lget(tsb),
        i64(0),
        mem(55, 3, 8),
        lget(n),
        i32(3),
        op(79),
        if_(64),
        lget(tsb),
        i64(0),
        mem(55, 3, 16),
        lget(n),
        i32(4),
        op(70),
        if_(64),
        lget(tsb),
        i64(0),
        mem(55, 3, 24),
        end(),
        end(),
        end(),
        else_(),
        lget(tsb),
        i32(0),
        lget(nb),
        mfill(),
        end(),
        end()
    )

# Sync `$g_tsb` from restored `$fp` strictly in `--wasm-compact` mode.
def xa_be_wasm_sync_tsb_opt(tmp, mc, acc):
    if al_truthy(xa_be_wasm_o(mc, "compact")):
        return xa_be_wasm_sync_tsb_from_fp(tmp, acc)
    else:
        return acc

# Estimate post-treeing local count before coloring for `no-nat-pure` / `cold-wrap` eligibility.
def xa_be_wasm_est_nlocals(ntot, kc, srm, trees):
    d = al_wrap((ntot - al_wrap((al_len(kc) + al_wrap((al_len(srm) + al_len(trees)))))))
    if (d < 0):
        return 0
    else:
        return d

# Seed `mchk` with proven linear-memory span `[0, align8(N))` right after a constant-size `l.alloc`.
def xa_be_wasm_mchk_alloc_seed(ins):
    if (not al_equal(str(xa_air_inst_op(ins)), "l.alloc")):
        return {}
    else:
        args = xa_air_inst_args(ins)
        ds = xa_air_inst_dsts(ins)
        if (pairp(args) and pairp(ds) and al_truthy(xa_be_wasm_alloc_imm_p(nth(0, args)))):
            sz = xa_be_wasm_align(xa_air_v_op_arg1(nth(0, args)), 8)
            if (sz >= 8):
                return map_put({}, str(xa_air_v_dst_name(head(ds))), map_put({}, 0, sz))
            else:
                return {}
        else:
            return {}

# Map both `flbl` and `clbl` entries of `fn-lbl-map` to their AIR function names in `m`.
# local
def xa_be_wasm_mvn_flm_map(ks, flm, m):
    if (ks is None):
        return m
    else:
        nm = head(ks)
        h = flm.get(nm)
        m1 = (map_put(m, nth(0, h), nm) if (pairp(h) and stringp(nth(0, h))) else m)
        m2 = (map_put(m1, nth(1, h), nm) if (pairp(h) and pairp(tail(h)) and stringp(nth(1, h))) else m1)
        return xa_be_wasm_mvn_flm_map(tail(ks), flm, map_put(m2, nm, nm))

# Map runtime label map `rt-name -> flbl` into `lbl->fn` map `m`.
# local
def xa_be_wasm_mvn_rlm_map(ks, rlm, m):
    if (ks is None):
        return m
    else:
        nm = head(ks)
        l = rlm.get(nm)
        return xa_be_wasm_mvn_rlm_map(tail(ks), rlm, (map_put(map_put(m, l, nm), nm, nm) if stringp(l) else map_put(m, nm, nm)))

# Record identity entries `name -> name` for all AIR functions in `fns`.
# local
def xa_be_wasm_mvn_fn_ids(fns, m):
    if (fns is None):
        return m
    else:
        return xa_be_wasm_mvn_fn_ids(tail(fns), map_put(m, xa_air_fn_name(head(fns)), xa_air_fn_name(head(fns))))

# Seed any operand whose symbol/label resolves to a function in `l2n` (recursing into `blk-ref`/`sw-arm`).
# local
def xa_be_wasm_mvn_seed_ops(ops, l2n, seeds):
    if (ops is None):
        return seeds
    else:
        o = head(ops)
        tg = xa_air_v_op_tag(o)
        if (al_eq(tg, sym("imm-sym")) or
            al_eq(tg, sym("imm-str")) or
            al_eq(tg, sym("sym")) or
            al_eq(tg, sym("lbl")) or
            al_eq(tg, sym("imm-s"))):
            a1 = xa_air_v_op_arg1(o)
            hit = (l2n.get(str(a1)) if ((not (a1 is None)) and (stringp(a1) or symbolp(a1))) else None)
            return xa_be_wasm_mvn_seed_ops(tail(ops), l2n, (seeds if (hit is None) else map_put(seeds, hit, True)))
        elif al_eq(tg, sym("blk-ref")):
            return xa_be_wasm_mvn_seed_ops(xa_append_fast(xa_air_v_op_arg2(o), tail(ops)), l2n, seeds)
        elif al_eq(tg, sym("sw-arm")):
            return xa_be_wasm_mvn_seed_ops(cons(xa_air_v_op_arg2(o), tail(ops)), l2n, seeds)
        else:
            return xa_be_wasm_mvn_seed_ops(tail(ops), l2n, seeds)

# Scan instructions of one block seeding closure-addressed functions into `seeds`.
# local
def xa_be_wasm_mvn_scan_insts(insts, i, n, l2n, seeds):
    if (i >= n):
        return seeds
    else:
        ins = xa_air_v_inst_at(insts, i)
        op = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        s1 = ((
            lambda cn:
                (
                    lambda hit:
                        (
                            lambda s0:
                                ((map_put(s0, cn, True) if stringp(cn) else s0) if (hit is None) else map_put(s0, hit, True))
                        )(xa_be_wasm_mvn_seed_ops(tail(args), l2n, seeds))
                )((l2n.get(cn) if stringp(cn) else None))
        )(xa_air_v_callee_name(args)) if al_equal(op, "h.clo.new") else ((
            lambda ds:
                (
                    lambda s0:
                        (
                            (
                                lambda cn:
                                    (
                                        lambda hit:
                                            ((map_put(s0, cn, True) if stringp(cn) else s0) if (hit is None) else map_put(s0, hit, True))
                                    )((l2n.get(cn) if stringp(cn) else None))
                            )(xa_air_v_callee_name(args))
                            if (pairp(ds) and pairp(tail(ds)))
                            else s0
                        )
                )(xa_be_wasm_mvn_seed_ops(tail(args), l2n, seeds))
        )(xa_air_inst_dsts(ins)) if (al_equal(op, "call") or al_equal(op, "call.u") or al_equal(op, "call.rt")) else xa_be_wasm_mvn_seed_ops(args, l2n, seeds)))
        return xa_be_wasm_mvn_scan_insts(insts, al_wrap((i + 1)), n, l2n, s1)

# Scan all blocks of function `nm` collecting `$mvn` seeds and forward tail-call adjacency `tadj`.
# local
def xa_be_wasm_mvn_scan_blks(nm, blks, i, n, l2n, seeds, tadj):
    if (i >= n):
        return cons(seeds, tadj)
    else:
        b = xa_air_v_blk_at(blks, i)
        insts = xa_air_blk_insts(b)
        s1 = xa_be_wasm_mvn_scan_insts(insts, 0, xa_air_v_ninsts(insts), l2n, seeds)
        tm = xa_air_blk_term(b)
        top = ("" if (tm is None) else str(xa_air_term_op(tm)))
        if (al_equal(top, "tailcall") or al_equal(top, "tailcall.u") or al_equal(top, "tailcall.rt")):
            targs = xa_air_term_args(tm)
            cal0 = xa_air_v_callee_name(targs)
            cal = ((lambda h: (cal0 if (h is None) else h))(l2n.get(cal0)) if stringp(cal0) else None)
            s2 = xa_be_wasm_mvn_seed_ops(tail(targs), l2n, s1)
            ta2 = (map_put(tadj, nm, cons(cal, tadj.get(nm))) if stringp(cal) else tadj)
            return xa_be_wasm_mvn_scan_blks(nm, blks, al_wrap((i + 1)), n, l2n, s2, ta2)
        else:
            s2 = (s1 if (tm is None) else xa_be_wasm_mvn_seed_ops(xa_air_term_args(tm), l2n, s1))
            return xa_be_wasm_mvn_scan_blks(nm, blks, al_wrap((i + 1)), n, l2n, s2, tadj)

# Scan all functions in `fns` for `var-results`/multi-result, closure address-taken seeds, and forward tail-call edges.
# local
def xa_be_wasm_mvn_scan_fns(fns, l2n, seeds, tadj):
    if (fns is None):
        return cons(seeds, tadj)
    else:
        f = head(fns)
        nm = xa_air_fn_name(f)
        s0 = (
            map_put(seeds, nm, True)
            if (al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(f), "var-results")) or
                pairp(tail(xa_air_fn_rets(f))))
            else seeds
        )
        blks = xa_air_fn_blocks(f)
        r = xa_be_wasm_mvn_scan_blks(nm, blks, 0, xa_air_v_nblks(blks), l2n, s0, tadj)
        return xa_be_wasm_mvn_scan_fns(tail(fns), l2n, head(r), tail(r))

# Seed functions whose labels appear in a list of label strings `lbls` or `(47 lbl)` data IR directives.
# local
def xa_be_wasm_mvn_seed_lbls(lbls, l2n, seeds):
    if (lbls is None):
        return seeds
    else:
        hit = l2n.get(str(head(lbls)))
        return xa_be_wasm_mvn_seed_lbls(tail(lbls), l2n, (seeds if (hit is None) else map_put(seeds, hit, True)))

# Seed functions referenced by `(47 lbl)` quad-label directives in normalized data IR `ins`.
# local
def xa_be_wasm_mvn_seed_data(ins, l2n, seeds):
    if (ins is None):
        return seeds
    else:
        x = head(ins)
        hit = (l2n.get(nth(1, x)) if (pairp(x) and al_num_eq(head(x), 47) and stringp(nth(1, x))) else None)
        return xa_be_wasm_mvn_seed_data(tail(ins), l2n, (seeds if (hit is None) else map_put(seeds, hit, True)))

# Compute closed-world set of AIR functions whose `$mvn` global can ever be read (`var-results`, thunks, tail-callees).
def xa_be_wasm_mvn_obs_set(fns, bclo_flbls, cmod, flm, rlm):
    l0 = xa_be_wasm_mvn_fn_ids(fns, {})
    l1 = (xa_be_wasm_mvn_flm_map(map_keys(flm), flm, l0) if mapp(flm) else l0)
    l2n = (xa_be_wasm_mvn_rlm_map(map_keys(rlm), rlm, l1) if mapp(rlm) else l1)
    sc = xa_be_wasm_mvn_scan_fns(fns, l2n, {}, {})
    s1 = xa_be_wasm_mvn_seed_lbls(bclo_flbls, l2n, head(sc))
    s2 = (
        s1
        if (cmod is None)
        else xa_be_wasm_mvn_seed_data(xa_norm_insts(xa_cmod_xcmdata(cmod)), l2n, s1)
    )
    return xa_obj_wasm_pp_reach(map_keys(s2), tail(sc), {})

# Build optional post-coloring `nat` patch descriptor for `xa-be-wasm-finish-one`, or nil when inapplicable.
def xa_be_wasm_nat_patch_spec(fx, mc):
    nat = fx.get("nat")
    ng = fx.get("noguard")
    if ((not al_truthy(fx.get("framed"))) or
        (nat is None) or
        (nat <= 0) or
        al_truthy(fx.get("ssp384")) or
        al_truthy(xa_be_wasm_o(mc, "no-tail-call")) or
        (not al_truthy(xa_be_wasm_outlined_frame_p(fx, mc)))):
        return None
    elif al_truthy(fx.get("ssp-only")):
        pf = nth(0, xa_be_wasm_fn_info(("__wasm_pro_nat_ng" if al_truthy(ng) else "__wasm_pro_nat"), mc))
        ef = (
            (lambda ei: (None if (ei is None) else nth(0, ei)))(xa_be_wasm_fn_info("__wasm_epi_ssp", mc))
            if al_truthy(xa_be_wasm_o(mc, "compact"))
            else None
        )
        return [sym("ssp"), nat, 0, 0, pf, ef, None]
    elif al_truthy(xa_be_wasm_o(mc, "compact")):
        rb0 = fx.get("rb-alloca")
        pf = nth(0, xa_be_wasm_fn_info(("__wasm_pro_ng" if al_truthy(ng) else "__wasm_pro"), mc))
        pvi = xa_be_wasm_fn_info(("__wasm_pro_v_ng" if al_truthy(ng) else "__wasm_pro_v"), mc)
        return [
            sym("pro"),
            nat,
            0,
            rb0,
            pf,
            (None if (pvi is None) else nth(0, pvi)),
            al_bool((al_len(fx.get("alloca")) > 0))
        ]
    else:
        return None

# Skip `(dbg src)` markers from forward stream `xs`, prepending them onto `acc`: `(rest . acc)`.
# local
def xa_be_wasm_pn_dbg(xs, acc):
    if (pairp(xs) and pairp(head(xs)) and al_eq(head(head(xs)), sym("dbg"))):
        return xa_be_wasm_pn_dbg(tail(xs), cons(head(xs), acc))
    else:
        return cons(xs, acc)

# Match `i32.const v` (op 65) at head of `xs`, returning `(rest . dbg-acc)` if value equals `want`, else nil.
# local
def xa_be_wasm_pn_i32(xs, want, acc):
    sk = xa_be_wasm_pn_dbg(xs, acc)
    r = head(sk)
    if (pairp(r) and (not pairp(head(r))) and al_num_eq(head(r), 65)):
        sl = xa_be_wasm_peep_sleb(tail(r), 0, 1)
        if al_equal(head(sl), want):
            return cons(tail(sl), tail(sk))
        else:
            return None
    else:
        return None

# Match `(call 16 fidx)` at head of `xs`, returning `(rest . dbg-acc)` or nil.
# local
def xa_be_wasm_pn_call(xs, fidx, acc):
    sk = xa_be_wasm_pn_dbg(xs, acc)
    r = head(sk)
    if (pairp(r) and
        pairp(head(r)) and
        al_eq(head(head(r)), sym("call")) and
        al_num_eq(nth(1, head(r)), 16) and
        al_num_eq(nth(2, head(r)), fidx)):
        return cons(tail(r), tail(sk))
    else:
        return None

# Patch `'ssp` prologue `i32.const old; call pro` and every `$ssp` epilogue (`old -> new`) in forward stream `xs`.
# local
def xa_be_wasm_pn_ssp(xs, old, new, pf, ef, pcnt, acc):
    if (xs is None):
        if al_num_eq(pcnt, 1):
            return acc
        else:
            return None
    elif pairp(head(xs)):
        return xa_be_wasm_pn_ssp(tail(xs), old, new, pf, ef, pcnt, cons(head(xs), acc))
    elif al_num_eq(head(xs), 65):
        sl = xa_be_wasm_peep_sleb(tail(xs), 0, 1)
        if (not al_equal(head(sl), old)):
            cp = xa_obj_wasm_pp_copy_imm(65, tail(xs), cons(65, acc))
            return xa_be_wasm_pn_ssp(head(cp), old, new, pf, ef, pcnt, tail(cp))
        else:
            mp = xa_be_wasm_pn_call(tail(sl), pf, None)
            me = (None if (ef is None) else xa_be_wasm_pn_call(tail(sl), ef, None))
            if (not (mp is None)):
                return xa_be_wasm_pn_ssp(head(mp), old, new, pf, ef, al_wrap((pcnt + 1)), cons([sym("call"), 16, pf], xa_obj_wasm_bs(reverse(tail(mp)), xa_obj_wasm_i32_const(new, acc))))
            elif (not (me is None)):
                return xa_be_wasm_pn_ssp(head(me), old, new, pf, ef, pcnt, cons([sym("call"), 16, ef], xa_obj_wasm_bs(reverse(tail(me)), xa_obj_wasm_i32_const(new, acc))))
            else:
                cp = xa_obj_wasm_pp_copy_imm(65, tail(xs), cons(65, acc))
                return xa_be_wasm_pn_ssp(head(cp), old, new, pf, ef, pcnt, tail(cp))
    elif ((ef is None) and
        al_num_eq(head(xs), 35) and
        pairp(tail(xs)) and
        (not pairp(head(tail(xs)))) and
        al_num_eq(head(tail(xs)), xa_be_wasm_g_ssp())):
        gs = xa_be_wasm_g_ssp()
        sk1 = xa_be_wasm_pn_dbg(tail(tail(xs)), None)
        r1 = head(sk1)
        if (pairp(r1) and (not pairp(head(r1))) and al_num_eq(head(r1), 66)):
            sl = xa_be_wasm_peep_sleb(tail(r1), 0, 1)
            sk2 = (xa_be_wasm_pn_dbg(tail(sl), None) if al_equal(head(sl), old) else None)
            r2 = (None if (sk2 is None) else head(sk2))
            sk3 = (
                xa_be_wasm_pn_dbg(tail(r2), None)
                if (pairp(r2) and (not pairp(head(r2))) and al_num_eq(head(r2), 124))
                else None
            )
            r3 = (None if (sk3 is None) else head(sk3))
            if (pairp(r3) and
                (not pairp(head(r3))) and
                al_num_eq(head(r3), 36) and
                pairp(tail(r3)) and
                (not pairp(head(tail(r3)))) and
                al_num_eq(head(tail(r3)), gs)):
                a1 = xa_obj_wasm_bs(reverse(tail(sk1)), cons(gs, cons(35, acc)))
                a2 = xa_obj_wasm_bs(reverse(tail(sk2)), xa_obj_wasm_i64_const(new, a1))
                a3 = xa_obj_wasm_bs(reverse(tail(sk3)), cons(124, a2))
                return xa_be_wasm_pn_ssp(tail(tail(r3)), old, new, pf, ef, pcnt, cons(gs, cons(36, a3)))
            else:
                cp = xa_obj_wasm_pp_copy_imm(35, tail(xs), cons(35, acc))
                return xa_be_wasm_pn_ssp(head(cp), old, new, pf, ef, pcnt, tail(cp))
        else:
            cp = xa_obj_wasm_pp_copy_imm(35, tail(xs), cons(35, acc))
            return xa_be_wasm_pn_ssp(head(cp), old, new, pf, ef, pcnt, tail(cp))
    else:
        cp = xa_obj_wasm_pp_copy_imm(head(xs), tail(xs), cons(head(xs), acc))
        return xa_be_wasm_pn_ssp(head(cp), old, new, pf, ef, pcnt, tail(cp))

# Patch `'pro` prologue `i32.const old-rb; i32.const n; call (pf|pfv)` (+ alloca sub if `has-al`).
# local
def xa_be_wasm_pn_pro(xs, old_rb, new_rb, pf, pfv, has_al, acc):
    if (xs is None):
        return None
    elif pairp(head(xs)):
        return xa_be_wasm_pn_pro(tail(xs), old_rb, new_rb, pf, pfv, has_al, cons(head(xs), acc))
    elif al_num_eq(head(xs), 65):
        m2 = xa_be_wasm_pn_i32(xs, old_rb, None)
        if (m2 is None):
            cp = xa_obj_wasm_pp_copy_imm(65, tail(xs), cons(65, acc))
            return xa_be_wasm_pn_pro(head(cp), old_rb, new_rb, pf, pfv, has_al, tail(cp))
        else:
            sk3 = xa_be_wasm_pn_dbg(head(m2), None)
            r3 = head(sk3)
            sl3 = (
                xa_be_wasm_peep_sleb(tail(r3), 0, 1)
                if (pairp(r3) and (not pairp(head(r3))) and al_num_eq(head(r3), 65))
                else None
            )
            m4a = (None if (sl3 is None) else xa_be_wasm_pn_call(tail(sl3), pf, None))
            m4b = (
                None
                if ((not (m4a is None)) or (sl3 is None) or (pfv is None))
                else xa_be_wasm_pn_call(tail(sl3), pfv, None)
            )
            m4 = (m4a if (not (m4a is None)) else m4b)
            cf = (pf if (not (m4a is None)) else pfv)
            if (m4 is None):
                cp = xa_obj_wasm_pp_copy_imm(65, tail(xs), cons(65, acc))
                return xa_be_wasm_pn_pro(head(cp), old_rb, new_rb, pf, pfv, has_al, tail(cp))
            else:
                a2 = xa_obj_wasm_i32_const(new_rb, xa_obj_wasm_bs(reverse(tail(m2)), acc))
                a3 = xa_obj_wasm_i32_const(head(sl3), xa_obj_wasm_bs(reverse(tail(sk3)), a2))
                a4 = cons([sym("call"), 16, cf], xa_obj_wasm_bs(reverse(tail(m4)), a3))
                if (not al_truthy(has_al)):
                    return xa_rev_prepend(head(m4), a4)
                else:
                    sk5 = xa_be_wasm_pn_dbg(head(m4), a4)
                    r5 = head(sk5)
                    if (pairp(r5) and
                        pairp(head(r5)) and
                        al_eq(head(head(r5)), sym("loc")) and
                        al_num_eq(nth(1, head(r5)), 34)):
                        m6 = xa_be_wasm_pn_i32(tail(r5), old_rb, cons(head(r5), tail(sk5)))
                        if (m6 is None):
                            return None
                        else:
                            return xa_rev_prepend(head(m6), xa_obj_wasm_i32_const(new_rb, tail(m6)))
                    else:
                        return None
    else:
        cp = xa_obj_wasm_pp_copy_imm(head(xs), tail(xs), cons(head(xs), acc))
        return xa_be_wasm_pn_pro(head(cp), old_rb, new_rb, pf, pfv, has_al, tail(cp))

# Refine `nat` frame reservation in post-coloring reversed body `crev` using exact emitted Wasm var count `3*np + nloc`.
def xa_be_wasm_patch_nat(crev, np, nloc, spec):
    if (spec is None):
        return crev
    else:
        kind = nth(0, spec)
        old_nat = nth(1, spec)
        exact_nat = xa_be_wasm_native_reserve(al_wrap((al_wrap((3 * np)) + nloc)))
        if al_num_eq(exact_nat, old_nat):
            return crev
        else:
            patched = (
                xa_be_wasm_pn_ssp(reverse(crev), old_nat, exact_nat, nth(4, spec), nth(5, spec), 0, None)
                if al_eq(kind, sym("ssp"))
                else xa_be_wasm_pn_pro(reverse(crev), al_wrap((nth(3, spec) + old_nat)), al_wrap((nth(3, spec) + exact_nat)), nth(4, spec), nth(5, spec), nth(6, spec), None)
            )
            if (patched is None):
                return crev
            else:
                return patched

# Filter out trivial self-moves `(var p) -> p`, returning `(arg . param)` pairs in reverse order so newest args peel first.
# local
def xa_be_wasm_topo_filter(eargs, params, acc):
    if ((eargs is None) or (params is None)):
        return acc
    else:
        a = head(eargs)
        p = head(params)
        return xa_be_wasm_topo_filter(tail(eargs), tail(params), (
            acc
            if (al_eq(xa_air_v_op_tag(a), sym("var")) and al_equal(xa_air_v_op_arg1(a), p))
            else cons(cons(a, p), acc)
        ))

# True when operand list `ops` (recursively expanding `tree` defs) references variable `target`.
# local
def xa_be_wasm_topo_uses_var_p(ops, target, fx):
    if (ops is None):
        return None
    else:
        o = head(ops)
        if al_eq(xa_air_v_op_tag(o), sym("var")):
            nm = xa_air_v_op_arg1(o)
            if al_equal(nm, target):
                return True
            else:
                tr = xa_be_wasm_tree_of(nm, fx)
                return xa_be_wasm_topo_uses_var_p((tail(ops) if (tr is None) else xa_append_fast(xa_air_inst_args(tr), tail(ops))), target, fx)
        else:
            return xa_be_wasm_topo_uses_var_p(tail(ops), target, fx)

# Collect all arg operands from move pairs `ps` excluding pair `skip`.
# local
def xa_be_wasm_topo_other_args(ps, skip, acc):
    if (ps is None):
        return acc
    elif al_eq(head(ps), skip):
        return xa_be_wasm_topo_other_args(tail(ps), skip, acc)
    else:
        return xa_be_wasm_topo_other_args(tail(ps), skip, cons(head(head(ps)), acc))

# Find a move pair `(a . p)` in `ps` whose destination `p` is unread by all other pairs in `all`, returning `(pair . rest)` or nil.
# local
def xa_be_wasm_topo_pick(ps, all, fx, prev):
    if (ps is None):
        return None
    else:
        pr = head(ps)
        if (not al_truthy(xa_be_wasm_topo_uses_var_p(xa_be_wasm_topo_other_args(all, pr, None), tail(pr), fx))):
            return cons(pr, xa_rev_prepend(prev, tail(ps)))
        else:
            return xa_be_wasm_topo_pick(tail(ps), all, fx, cons(pr, prev))

# Split move pairs `ps` into `(args . params)` lists for parallel stack copy of remaining cycles.
# local
def xa_be_wasm_topo_unzip(ps, aacc, pacc):
    if (ps is None):
        return cons(reverse(aacc), reverse(pacc))
    else:
        return xa_be_wasm_topo_unzip(tail(ps), cons(head(head(ps)), aacc), cons(tail(head(ps)), pacc))

# Peel conflict-free sequential moves one by one, then parallel stack-copy any remaining permutation cycles.
# local
def xa_be_wasm_topo_loop(ps, fx, mc, acc):
    if (ps is None):
        return cons(acc, mc)
    else:
        pk = xa_be_wasm_topo_pick(ps, ps, fx, None)
        if (not (pk is None)):
            pr = head(pk)
            nm = tail(pr)
            sk = xa_be_wasm_slot_of(nm, fx)
            vt = (xa_be_wasm_lvt(nm, fx) if (sk is None) else 126)
            r = xa_be_wasm_op(head(pr), vt, None, fx, mc, xa_be_wasm_slot_pre(sk, fx, acc))
            return xa_be_wasm_topo_loop(tail(pk), fx, tail(r), xa_be_wasm_set_pre(nm, sk, vt, fx, head(r)))
        else:
            uz = xa_be_wasm_topo_unzip(ps, None, None)
            r = xa_be_wasm_edge_push(head(uz), tail(uz), fx, mc, acc)
            return cons(xa_be_wasm_edge_pop(reverse(tail(uz)), fx, head(r)), tail(r))

# Emit edge copy dropping trivial self-copies, peeling sequential moves, and stack-copying only genuine cycles.
def xa_be_wasm_edge_copy_topo(eargs, params, fx, mc, acc):
    return xa_be_wasm_topo_loop(xa_be_wasm_topo_filter(eargs, params, None), fx, mc, acc)

# True when every instruction in `insts` is already skipped at emission (`kconst` or `tree`), so `mid` has 0 side effects.
def xa_be_wasm_inlif_all_skipped_p(insts, i, n, fx):
    if (i >= n):
        return True
    else:
        ins = xa_air_v_inst_at(insts, i)
        ds = xa_air_inst_dsts(ins)
        dn = (xa_air_v_dst_name(head(ds)) if (pairp(ds) and (tail(ds) is None)) else None)
        if ((not (dn is None)) and
            ((not (fx.get("kconst").get(dn) is None)) or (not (xa_be_wasm_tree_of(dn, fx) is None)))):
            return xa_be_wasm_inlif_all_skipped_p(insts, al_wrap((i + 1)), n, fx)
        else:
            return None

# Emit branchless Wasm `select` for a pure 1-parameter `inlif` diamond, or return nil to fall back to `if 64`.
def xa_be_wasm_scfg_try_select(bm, join, ej, c0, inv_p, fx, mc, acc):
    tm = xa_air_blk_term(bm)
    jparams = fx.get("bparams").get(join)
    if (not ((not (tm is None)) and
        al_equal(str(xa_air_term_op(tm)), "jump") and
        pairp(jparams) and
        (tail(jparams) is None))):
        return None
    else:
        im = xa_air_blk_insts(bm)
        ej_args = xa_air_v_op_arg2(ej)
        em_args = xa_air_v_op_arg2(head(xa_air_term_args(tm)))
        p = head(jparams)
        sk = xa_be_wasm_slot_of(p, fx)
        vt = (xa_be_wasm_lvt(p, fx) if (sk is None) else 126)
        if (not (pairp(ej_args) and
            (tail(ej_args) is None) and
            pairp(em_args) and
            (tail(em_args) is None) and
            (not al_num_eq(vt, 123)) and
            al_truthy(xa_be_wasm_inlif_all_skipped_p(im, 0, xa_air_v_ninsts(im), fx)))):
            return None
        else:
            aj = head(ej_args)
            am = head(em_args)
            a0 = xa_be_wasm_slot_pre(sk, fx, acc)
            v1 = (aj if al_truthy(inv_p) else am)
            v2 = (am if al_truthy(inv_p) else aj)
            r1 = xa_be_wasm_op(v1, vt, None, fx, mc, a0)
            r2 = xa_be_wasm_op(v2, vt, None, fx, tail(r1), head(r1))
            r3 = xa_be_wasm_push_br_cond(c0, None, fx, tail(r2), head(r2))
            return cons(xa_be_wasm_set_pre(p, sk, vt, fx, cons(27, head(r3))), tail(r3))

# Fold `i64.load{8,16,32}_s` + zero-extend mask into `i64.load{8,16,32}_u`, drop redundant `i64.extend{8,16,32}_s`,
# and chain into `xa-be-wasm-peep-narrow-unscale`.
def xa_be_wasm_peep_narrow_load(op, rest, acc):
    cp = xa_obj_wasm_pp_copy_imm(op, rest, None)
    after = head(cp)
    imm_fwd = reverse(tail(cp))
    sk1 = xa_obj_wasm_pp_skip_dbg(after, None)
    r1 = head(sk1)
    d1 = tail(sk1)
    hit = ((
        lambda sl:
            (
                lambda sk2:
                    (
                        lambda r2:
                            (
                                [49, tail(r2), tail(sk2)]
                                if (pairp(r2) and (not pairp(head(r2))) and al_num_eq(head(r2), 131))
                                else None
                            )
                    )((None if (sk2 is None) else head(sk2)))
            )((xa_obj_wasm_pp_skip_dbg(tail(sl), d1) if al_equal(head(sl), 255) else None))
    )(xa_be_wasm_peep_sleb(tail(r1), 0, 1)) if (al_num_eq(op, 48) and pairp(r1) and (not pairp(head(r1))) and al_num_eq(head(r1), 66)) else ((
        lambda sl:
            (
                lambda sk2:
                    (
                        lambda r2:
                            (
                                [51, tail(r2), tail(sk2)]
                                if (pairp(r2) and (not pairp(head(r2))) and al_num_eq(head(r2), 131))
                                else None
                            )
                    )((None if (sk2 is None) else head(sk2)))
            )((xa_obj_wasm_pp_skip_dbg(tail(sl), d1) if al_equal(head(sl), 65535) else None))
    )(xa_be_wasm_peep_sleb(tail(r1), 0, 1)) if (al_num_eq(op, 50) and pairp(r1) and (not pairp(head(r1))) and al_num_eq(head(r1), 66)) else ((
        lambda sk2:
            (
                lambda r2:
                    (
                        [53, tail(r2), tail(sk2)]
                        if (pairp(r2) and (not pairp(head(r2))) and al_num_eq(head(r2), 173))
                        else None
                    )
            )(head(sk2))
    )(xa_obj_wasm_pp_skip_dbg(tail(r1), d1)) if (al_num_eq(op, 52) and pairp(r1) and (not pairp(head(r1))) and al_num_eq(head(r1), 167)) else ([op, tail(r1), d1] if (pairp(r1) and
        (not pairp(head(r1))) and
        ((al_num_eq(op, 48) and al_num_eq(head(r1), 194)) or
            (al_num_eq(op, 50) and al_num_eq(head(r1), 195)) or
            (al_num_eq(op, 52) and al_num_eq(head(r1), 196)))) else None))))
    if (hit is None):
        return xa_be_wasm_peep_narrow_unscale(after, xa_obj_wasm_bs(imm_fwd, cons(op, acc)))
    else:
        a1 = xa_obj_wasm_bs(reverse(nth(2, hit)), xa_obj_wasm_bs(imm_fwd, cons(nth(0, hit), acc)))
        u = xa_be_wasm_peep_narrow_unscale(nth(1, hit), a1)
        if (not (u is None)):
            return u
        else:
            return [nth(1, hit), None, a1]

# Drop redundant `i64.extend32_s` / `i64.extend{8,16,32}_s` immediately after an identical sign-extension.
def xa_be_wasm_peep_ext_dup(op, rest, acc):
    sk = xa_obj_wasm_pp_skip_dbg(rest, cons(op, acc))
    r = head(sk)
    if (pairp(r) and
        (not pairp(head(r))) and
        (((al_num_eq(op, 172) or al_num_eq(op, 196)) and al_num_eq(head(r), 196)) or
            (al_num_eq(op, 194) and al_num_eq(head(r), 194)) or
            (al_num_eq(op, 195) and al_num_eq(head(r), 195)))):
        return [tail(r), None, tail(sk)]
    else:
        return None

# Fold `i64.const` identity ops (`+0/-0/|0/^0/<<0/>>0/*1`), chained `add/sub/and`, and constant binary ops.
def xa_be_wasm_peep_i64_const(rest, acc):
    sl1 = xa_be_wasm_peep_sleb(rest, 0, 1)
    k1 = head(sl1)
    sk1 = xa_obj_wasm_pp_skip_dbg(tail(sl1), acc)
    r1 = head(sk1)
    if (not (pairp(r1) and (not pairp(head(r1))))):
        return None
    else:
        op1 = head(r1)
        if (al_num_eq(k1, 0) and
            (al_num_eq(op1, 124) or
                al_num_eq(op1, 125) or
                al_num_eq(op1, 132) or
                al_num_eq(op1, 133) or
                al_num_eq(op1, 134) or
                al_num_eq(op1, 135) or
                al_num_eq(op1, 136))):
            return [tail(r1), None, tail(sk1)]
        elif (al_num_eq(k1, 1) and al_num_eq(op1, 126)):
            return [tail(r1), None, tail(sk1)]
        elif ((al_num_eq(op1, 124) or al_num_eq(op1, 125)) and
            (k1 >= -1125899906842624) and
            (k1 <= 1125899906842624)):
            sk2 = xa_obj_wasm_pp_skip_dbg(tail(r1), tail(sk1))
            r2 = head(sk2)
            if (not (pairp(r2) and (not pairp(head(r2))) and al_num_eq(head(r2), 66))):
                return None
            else:
                sl2 = xa_be_wasm_peep_sleb(tail(r2), 0, 1)
                k2 = head(sl2)
                sk3 = xa_obj_wasm_pp_skip_dbg(tail(sl2), tail(sk2))
                r3 = head(sk3)
                if (pairp(r3) and
                    (not pairp(head(r3))) and
                    (al_num_eq(head(r3), 124) or al_num_eq(head(r3), 125)) and
                    (k2 >= -1125899906842624) and
                    (k2 <= 1125899906842624)):
                    d1 = (k1 if al_num_eq(op1, 124) else (0 - k1))
                    d2 = (k2 if al_num_eq(head(r3), 124) else (0 - k2))
                    sum_2 = (d1 + d2)
                    if al_num_eq(sum_2, 0):
                        return [tail(r3), None, tail(sk3)]
                    elif ((sum_2 < 0) and ((0 - sum_2) <= 63)):
                        return [tail(r3), None, cons(125, xa_obj_wasm_i64_const((0 - sum_2), tail(sk3)))]
                    else:
                        return [tail(r3), None, cons(124, xa_obj_wasm_i64_const(sum_2, tail(sk3)))]
                else:
                    return None
        elif (al_num_eq(op1, 131) and (k1 >= 0) and (k1 <= 1125899906842623)):
            sk2 = xa_obj_wasm_pp_skip_dbg(tail(r1), tail(sk1))
            r2 = head(sk2)
            if (not (pairp(r2) and (not pairp(head(r2))) and al_num_eq(head(r2), 66))):
                return None
            else:
                sl2 = xa_be_wasm_peep_sleb(tail(r2), 0, 1)
                k2 = head(sl2)
                sk3 = xa_obj_wasm_pp_skip_dbg(tail(sl2), tail(sk2))
                r3 = head(sk3)
                if (pairp(r3) and
                    (not pairp(head(r3))) and
                    al_num_eq(head(r3), 131) and
                    (k2 >= 0) and
                    (k2 <= 1125899906842623)):
                    return [tail(r3), None, cons(131, xa_obj_wasm_i64_const((k1 & k2), tail(sk3)))]
                else:
                    return None
        elif (al_num_eq(op1, 66) and (k1 >= -1073741824) and (k1 <= 1073741824)):
            sl2 = xa_be_wasm_peep_sleb(tail(r1), 0, 1)
            k2 = head(sl2)
            sk2 = xa_obj_wasm_pp_skip_dbg(tail(sl2), tail(sk1))
            r2 = head(sk2)
            if (not (pairp(r2) and (not pairp(head(r2))) and (k2 >= -1073741824) and (k2 <= 1073741824))):
                return None
            else:
                op2 = head(r2)
                if al_num_eq(op2, 124):
                    return [tail(r2), None, xa_obj_wasm_i64_const((k1 + k2), tail(sk2))]
                elif al_num_eq(op2, 125):
                    return [tail(r2), None, xa_obj_wasm_i64_const((k1 - k2), tail(sk2))]
                elif (al_num_eq(op2, 131) and (k1 >= 0) and (k2 >= 0)):
                    return [tail(r2), None, xa_obj_wasm_i64_const((k1 & k2), tail(sk2))]
                elif (al_num_eq(op2, 132) and (k1 >= 0) and (k2 >= 0)):
                    return [tail(r2), None, xa_obj_wasm_i64_const((k1 | k2), tail(sk2))]
                elif (al_num_eq(op2, 133) and (k1 >= 0) and (k2 >= 0)):
                    return [tail(r2), None, xa_obj_wasm_i64_const((k1 ^ k2), tail(sk2))]
                else:
                    return None
        else:
            return None

# Extend interval end `e` past every loop `(ls . le)` entered from before `ls`.
def xa_be_wasm_clr_ext_loops2(loops, s, e):
    if (loops is None):
        return e
    else:
        lp = head(loops)
        ls = head(lp)
        le = tail(lp)
        e2 = (le if ((s < ls) and (e >= ls) and (le > e)) else e)
        return xa_be_wasm_clr_ext_loops2(tail(loops), s, e2)

# Record symmetric copy-affinity edge `a <-> b` in map `aff`.
# local
def xa_be_wasm_clr_add_aff(a, b, aff):
    return map_put(map_put(aff, a, cons(b, aff.get(a))), b, cons(a, aff.get(b)))

# Scan forward `pp-body-rw` stream with identical `pos` steps to `xa-be-wasm-clr-scan`, returning `(pinfo . aff)`.
def xa_be_wasm_clr_scan_aff(xs, np, pos, pg, pinfo, aff):
    if (xs is None):
        return cons(pinfo, aff)
    else:
        x = head(xs)
        if pairp(x):
            if al_eq(head(x), sym("dbg")):
                return xa_be_wasm_clr_scan_aff(tail(xs), np, pos, pg, pinfo, aff)
            elif al_eq(head(x), sym("loc")):
                op = nth(1, x)
                v = nth(2, x)
                pi2 = (map_put(pinfo, v, pos) if (v < np) else pinfo)
                aff2 = (
                    xa_be_wasm_clr_add_aff(pg, v, aff)
                    if (al_num_eq(op, 33) and (pg >= 0) and (not al_num_eq(pg, v)))
                    else aff
                )
                pg2 = (v if al_num_eq(op, 32) else -1)
                return xa_be_wasm_clr_scan_aff(tail(xs), np, al_wrap((pos + 1)), pg2, pi2, aff2)
            else:
                return xa_be_wasm_clr_scan_aff(tail(xs), np, al_wrap((pos + 1)), -1, pinfo, aff)
        else:
            rest = head(xa_obj_wasm_pp_copy_imm(x, tail(xs), None))
            return xa_be_wasm_clr_scan_aff(rest, np, al_wrap((pos + 1)), -1, pinfo, aff)

# Pre-seed initial color buckets `(end . param-idx)` for function parameters of valtype `vt`.
# local
def xa_be_wasm_clr_param_buckets(pvts, idx, vt, pinfo, loops, acc):
    if (pvts is None):
        return reverse(acc)
    else:
        acc2 = (
            (
                lambda lp:
                    (
                        lambda pe:
                            cons(cons(pe, idx), acc)
                    )((-1 if (lp is None) else xa_be_wasm_clr_ext_loops2(loops, -1, lp)))
            )(pinfo.get(idx))
            if al_num_eq(head(pvts), vt)
            else acc
        )
        return xa_be_wasm_clr_param_buckets(tail(pvts), al_wrap((idx + 1)), vt, pinfo, loops, acc2)

# Try to reuse specific color bucket `want` when its `end < s`, returning `(want . new-buckets)` or nil.
# local
def xa_be_wasm_clr_try_bucket(want, s, e, buckets, prev):
    if (buckets is None):
        return None
    else:
        b = head(buckets)
        if (al_num_eq(tail(b), want) and (head(b) < s)):
            return cons(want, xa_rev_prepend(prev, cons(cons(e, want), tail(buckets))))
        else:
            return xa_be_wasm_clr_try_bucket(want, s, e, tail(buckets), cons(b, prev))

# Try each copy-affinity partner `u` of `v` for an available same-type bucket (`end < s`).
# local
def xa_be_wasm_clr_alloc_aff(ps, s, e, buckets, cmap, np):
    if (ps is None):
        return None
    else:
        u = head(ps)
        c = (u if (u < np) else cmap.get(u))
        hit = (None if (c is None) else xa_be_wasm_clr_try_bucket(c, s, e, buckets, None))
        if (not (hit is None)):
            return hit
        else:
            return xa_be_wasm_clr_alloc_aff(tail(ps), s, e, buckets, cmap, np)

# First-fit fallback bucket allocation (`end < s`) or new bucket for `v`.
# local
def xa_be_wasm_clr_alloc_ff(s, v, e, buckets, prev):
    if (buckets is None):
        return cons(v, xa_rev_prepend(prev, [cons(e, v)]))
    else:
        b = head(buckets)
        if (head(b) < s):
            return cons(tail(b), xa_rev_prepend(prev, cons(cons(e, tail(b)), tail(buckets))))
        else:
            return xa_be_wasm_clr_alloc_ff(s, v, e, tail(buckets), cons(b, prev))

# Affinity-aware linear-scan coloring for one valtype's start-sorted intervals with optional dead-param buckets.
# local
def xa_be_wasm_clr_assign_vt_aff(ivs, buckets, aff, np, cmap, changed):
    if (ivs is None):
        return cons(cmap, changed)
    else:
        iv = tail(head(ivs))
        s = nth(0, iv)
        v = nth(1, iv)
        e = nth(2, iv)
        hit = xa_be_wasm_clr_alloc_aff(aff.get(v), s, e, buckets, cmap, np)
        al = (hit if (not (hit is None)) else xa_be_wasm_clr_alloc_ff(s, v, e, buckets, None))
        c = head(al)
        return xa_be_wasm_clr_assign_vt_aff(tail(ivs), tail(al), aff, np, map_put(cmap, v, c), (changed if al_truthy(changed) else al_bool((not al_num_eq(c, v)))))

# Run affinity-aware linear-scan local coloring with dead-param reuse across all Wasm valtypes.
def xa_be_wasm_clr_assign_aff(vts, by_vt, pvts, pinfo, aff, loops, np, cmap, changed):
    if (vts is None):
        return cons(cmap, changed)
    else:
        vt = head(vts)
        ivs = by_vt.get(vt)
        pb = (None if (pvts is None) else xa_be_wasm_clr_param_buckets(pvts, 0, vt, pinfo, loops, None))
        if ((ivs is None) or ((tail(ivs) is None) and (pb is None))):
            return xa_be_wasm_clr_assign_aff(tail(vts), by_vt, pvts, pinfo, aff, loops, np, cmap, changed)
        else:
            r = xa_be_wasm_clr_assign_vt_aff(xa_air_ra_sort_car(ivs), pb, aff, np, cmap, changed)
            return xa_be_wasm_clr_assign_aff(tail(vts), by_vt, pvts, pinfo, aff, loops, np, head(r), tail(r))

# Invert IEEE-754 float `eq`/`ne` (91<->92, 97<->98) across trailing `i32.eqz` (69), NaN-exact.
def xa_be_wasm_peep_feq_eqz(op, rest, acc):
    sk = xa_obj_wasm_pp_skip_dbg(rest, acc)
    r = head(sk)
    if (pairp(r) and (not pairp(head(r))) and al_num_eq(head(r), 69)):
        inv = (92 if al_num_eq(op, 91) else (91 if al_num_eq(op, 92) else (98 if al_num_eq(op, 97) else 97)))
        return [tail(r), sym("bool"), cons(inv, tail(sk))]
    else:
        return None

# True when safepoint instruction `ins` unconditionally reloads `across` (excludes fast-path `l.alloc` and static `h.clo.new`).
# local
def xa_be_wasm_rskip_uncond_p(ins):
    op = str(xa_air_inst_op(ins))
    args = xa_air_inst_args(ins)
    return (
        al_bool((not (al_equal(op, "l.alloc") and pairp(args) and al_truthy(xa_be_wasm_alloc_imm_p(head(args)))))) and
        al_bool((not (al_equal(op, "h.clo.new") and pairp(args) and (tail(args) is None))))
    )

# True when safepoint `ins` reads operands AFTER its reload (`l.alloc`, `l.alloc.fill`, `h.clo.new`).
# local
def xa_be_wasm_rskip_post_read_p(op):
    return (al_equal(op, "l.alloc") or (al_equal(op, "l.alloc.fill") or al_equal(op, "h.clo.new")))

# Collect names in `xs` safe to skip reloading at `(bi, i)`: unread before `next-sp`, live & `ssync`ed at `next-sp`.
# local
def xa_be_wasm_rskip_pick(xs, uread, post_m, nxs, nss, acc):
    if (xs is None):
        return acc
    else:
        v = head(xs)
        return xa_be_wasm_rskip_pick(tail(xs), uread, post_m, nxs, nss, (
            map_put(acc, v, True)
            if ((uread.get(v) is None) and
                (post_m.get(v) is None) and
                (not (nxs.get(v) is None)) and
                (not (nss.get(v) is None)))
            else acc
        ))

# Backward O(N) scan of instructions `i` down to `0` of block `bi` recording dead intermediate reloads in `rskip`.
# local
def xa_be_wasm_rskip_blk(insts, i, bi, across, ssync, uread, next_sp, rskip):
    if (i < 0):
        return rskip
    else:
        ins = xa_air_v_inst_at(insts, i)
        op = str(xa_air_inst_op(ins))
        avars = xa_be_wasm_ops_vars(xa_air_inst_args(ins), None)
        k = al_wrap((al_wrap((bi * 100000)) + i))
        xs = across.get(k)
        rskip1 = (
            (
                lambda post_m:
                    (
                        lambda sk:
                            (map_put(rskip, k, sk) if (al_len(sk) > 0) else rskip)
                    )(xa_be_wasm_rskip_pick(xs, uread, post_m, head(next_sp), tail(next_sp), {}))
            )((xa_obj_x64_str_set(avars, {}) if al_truthy(xa_be_wasm_rskip_post_read_p(op)) else {}))
            if (pairp(xs) and (not (next_sp is None)))
            else rskip
        )
        if (pairp(xs) and al_truthy(xa_be_wasm_rskip_uncond_p(ins))):
            ss = ssync.get(k)
            nsp = cons(xa_obj_x64_str_set(xs, {}), ({} if (ss is None) else ss))
            ur2 = xa_obj_x64_str_set(avars, {})
            return xa_be_wasm_rskip_blk(insts, al_wrap((i - 1)), bi, across, ssync, ur2, nsp, rskip1)
        else:
            return xa_be_wasm_rskip_blk(insts, al_wrap((i - 1)), bi, across, ssync, xa_obj_x64_str_set(avars, uread), next_sp, rskip1)

# Plan dead intra-block shadow-stack reloads across blocks `bi..nb-1` (sound for `!has-hnd && !cold-wrap`).
# local
def xa_be_wasm_rskip_blks(blks, bi, nb, across, ssync, rskip):
    if (bi >= nb):
        return rskip
    else:
        insts = xa_air_blk_insts(xa_air_v_blk_at(blks, bi))
        n = xa_air_v_ninsts(insts)
        return xa_be_wasm_rskip_blks(blks, al_wrap((bi + 1)), nb, across, ssync, xa_be_wasm_rskip_blk(insts, al_wrap((n - 1)), bi, across, ssync, {}, None, rskip))

# Build map `(bi*100000 + ii) -> skipped-reload-set` eliminating dead reloads between consecutive safepoints in a block.
def xa_be_wasm_rskip_plan(blks, nb, across, ssync):
    if (al_num_eq(al_len(across), 0) or al_num_eq(al_len(ssync), 0)):
        return {}
    else:
        return xa_be_wasm_rskip_blks(blks, 0, nb, across, ssync, {})

# Collect variable names read inside any non-cold loop block `ilb` for loop-aware `slot-res` placement.
# local
def xa_be_wasm_loop_use_insts(insts, i, n, m):
    if (i >= n):
        return m
    else:
        return xa_be_wasm_loop_use_insts(insts, al_wrap((i + 1)), n, xa_obj_x64_str_set(xa_be_wasm_ops_vars(xa_air_inst_args(xa_air_v_inst_at(insts, i)), None), m))

# Collect all variables read inside non-cold loop blocks `ilb` across `bi..nb-1`.
# local
def xa_be_wasm_loop_uses(blks, bi, nb, ilb, m):
    if (bi >= nb):
        return m
    elif (ilb.get(bi) is None):
        return xa_be_wasm_loop_uses(blks, al_wrap((bi + 1)), nb, ilb, m)
    else:
        b = xa_air_v_blk_at(blks, bi)
        insts = xa_air_blk_insts(b)
        tm = xa_air_blk_term(b)
        m1 = xa_be_wasm_loop_use_insts(insts, 0, xa_air_v_ninsts(insts), m)
        m2 = (
            m1
            if (tm is None)
            else xa_obj_x64_str_set(xa_be_wasm_ops_vars(xa_air_term_args(tm), None), m1)
        )
        return xa_be_wasm_loop_uses(blks, al_wrap((bi + 1)), nb, ilb, m2)

# Count effective (non-rskip) reloads per variable across all `across` keys.
# local
def xa_be_wasm_eff_acnt_names(xs, sk, m):
    if (xs is None):
        return m
    else:
        v = head(xs)
        return xa_be_wasm_eff_acnt_names(tail(xs), sk, (
            m
            if ((not (sk is None)) and (not (sk.get(v) is None)))
            else map_put(m, v, al_wrap((1 + (lambda c: (0 if (c is None) else c))(m.get(v)))))
        ))

# Accumulate effective (non-rskip) reload counts across `ks` of `across` (skipping cold blocks).
# local
def xa_be_wasm_eff_acnt(ks, across, rskip, blks, m):
    if (ks is None):
        return m
    else:
        k = head(ks)
        bi = al_wrap((k // 100000))
        cold = (
            (
                xa_air_v_has_attr_p(xa_air_blk_attrs(xa_air_v_blk_at(blks, bi)), "cold")
                if (bi < xa_air_v_nblks(blks))
                else None
            )
            if (bi >= 0)
            else None
        )
        return xa_be_wasm_eff_acnt(tail(ks), across, rskip, blks, (m if al_truthy(cold) else xa_be_wasm_eff_acnt_names(across.get(k), rskip.get(k), m)))

# Choose exclusive shadow-slot-resident vals with `rskip`-adjusted reload counts, loop awareness, and compact stub sizing.
# local
def xa_be_wasm_slot_res_opt_loop(names, slots, mult, acnt, uses, luses, compact_p, m):
    if (names is None):
        return m
    else:
        nm = head(names)
        sl = slots.get(nm)
        s = (lambda v: (0 if (v is None) else v))(acnt.get(nm))
        u = (lambda v: (0 if (v is None) else v))(uses.get(nm))
        in_lp = al_bool((not (luses.get(nm) is None)))
        ok = (
            (
                (
                    (al_bool((sl < 16)) or al_bool((al_wrap((3 * u)) <= al_wrap((7 * s)))))
                    if al_truthy(compact_p)
                    else (
                        (al_bool((not al_truthy(in_lp))) or al_bool((u <= 4))) and
                        al_bool((al_wrap((3 * u)) <= al_wrap((7 * s))))
                    )
                )
                if (s >= 1)
                else None
            )
            if al_num_eq(mult.get(sl), 1)
            else None
        )
        return xa_be_wasm_slot_res_opt_loop(tail(names), slots, mult, acnt, uses, luses, compact_p, (map_put(m, nm, sl) if al_truthy(ok) else m))

# Build mode- and loop-aware exclusive slot-resident map (`val-name -> shadow slot index`).
def xa_be_wasm_slot_res_map_opt(slots, across, rskip, uses, blks, ilb, compact_p):
    ks = map_keys(slots)
    if (ks is None):
        return {}
    else:
        mult = xa_be_wasm_slot_mult(ks, slots, {})
        acnt = xa_be_wasm_eff_acnt(map_keys(across), across, rskip, blks, {})
        luses = (
            {}
            if ((ilb is None) or al_num_eq(al_len(ilb), 0))
            else xa_be_wasm_loop_uses(blks, 0, xa_air_v_nblks(blks), ilb, {})
        )
        return xa_be_wasm_slot_res_opt_loop(ks, slots, mult, acnt, uses, luses, compact_p, {})

# Compact Wasm32 `rt_w1d_strbuf_push_i64` and `rt_fbip_strbuf_push_i64` (replaces 4 KiB unrolled SWAR8).
def xa_be_wasm_diet_strbuf_i64_routines():
    return [
        [
            sym("routine"),
            "rt_w1d_strbuf_push_i64",
            [[sym("sb"), sym("val")], [sym("value"), sym("val")], [sym("unique"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [
                sym("let*"),
                [
                    [sym("x"), sym("i64"), [sym("call"), "rt_w1d_val_to_i64", sym("value")]],
                    [sym("neg"), sym("i64"), [sym("if"), [sym("<"), sym("x"), 0], 1, 0]],
                    [sym("u"), sym("i64"), [sym("if"), [sym("<"), sym("x"), 0], [sym("-"), 0, sym("x")], sym("x")]],
                    [sym("buf"), sym("ptr"), [sym("alloca"), 24]],
                    [sym("idx"), sym("i64"), 24]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("u"), 0],
                    [
                        sym("progn"),
                        [sym("set!"), sym("idx"), 23],
                        [sym("store"), sym("i8"), sym("buf"), 23, [sym("trunc"), sym("i8"), 48]]
                    ],
                    [
                        sym("while"),
                        [sym("!="), sym("u"), 0],
                        [sym("set!"), sym("idx"), [sym("-"), sym("idx"), 1]],
                        [
                            sym("store"),
                            sym("i8"),
                            sym("buf"),
                            sym("idx"),
                            [sym("trunc"), sym("i8"), [sym("+"), [sym("urem"), sym("u"), 10], 48]]
                        ],
                        [sym("set!"), sym("u"), [sym("udiv"), sym("u"), 10]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("neg"), 0],
                    [
                        sym("progn"),
                        [sym("set!"), sym("idx"), [sym("-"), sym("idx"), 1]],
                        [sym("store"), sym("i8"), sym("buf"), sym("idx"), [sym("trunc"), sym("i8"), 45]]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("cnt"), sym("i64"), [sym("-"), 24, sym("idx")]]],
                    [
                        sym("let-mv"),
                        [[sym("out"), sym("val")], [sym("n"), sym("i64")]],
                        [sym("call"), "rt_w1d_strbuf_reserve", sym("sb"), sym("cnt"), sym("unique")],
                        [
                            sym("let"),
                            [[sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), sym("out")]]]],
                            [
                                sym("memcpy"),
                                [sym("ptr+"), sym("p"), [sym("+"), sym("n"), 19]],
                                [sym("ptr+"), sym("buf"), sym("idx")],
                                sym("cnt")
                            ],
                            [sym("store"), sym("i64"), sym("p"), 3, [sym("+"), sym("n"), sym("cnt")]],
                            [sym("ret"), sym("out")]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_fbip_strbuf_push_i64",
            [[sym("sb"), sym("val")], [sym("x"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [sym("tailcall"), "rt_w1d_strbuf_push_i64", sym("sb"), sym("x"), 1]
        ]
    ]

# Frameless struct-getter helpers (`rt_wasm_sget_*`) for `--wasm-compact` 1-block getter outlining.
def xa_be_wasm_diet_sget_routines():
    return [
        [
            sym("routine"),
            "rt_wasm_sget_any",
            [
                [sym("v"), sym("val")],
                [sym("len_fx"), sym("i64")],
                [sym("sym"), sym("val")],
                [sym("off"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [sym("call-void"), "rt_wasm_chk_struct", sym("v"), sym("len_fx"), sym("sym")],
            [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("val->i64"), sym("v")]], sym("off")]]
        ],
        [
            sym("routine"),
            "rt_wasm_sget_i64",
            [
                [sym("v"), sym("val")],
                [sym("len_fx"), sym("i64")],
                [sym("sym"), sym("val")],
                [sym("off"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [sym("call-void"), "rt_wasm_chk_struct", sym("v"), sym("len_fx"), sym("sym")],
            [
                sym("let"),
                [
                    [
                        sym("r"),
                        sym("val"),
                        [sym("load"), sym("val"), [sym("i64->ptr"), [sym("val->i64"), sym("v")]], sym("off")]
                    ]
                ],
                [sym("call-void"), "rt_wasm_chk_i64", sym("r")],
                [sym("ret"), sym("r")]
            ]
        ],
        [
            sym("routine"),
            "rt_wasm_sget_int",
            [
                [sym("v"), sym("val")],
                [sym("len_fx"), sym("i64")],
                [sym("sym"), sym("val")],
                [sym("off"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [sym("call-void"), "rt_wasm_chk_struct", sym("v"), sym("len_fx"), sym("sym")],
            [
                sym("let"),
                [
                    [
                        sym("r"),
                        sym("val"),
                        [sym("load"), sym("val"), [sym("i64->ptr"), [sym("val->i64"), sym("v")]], sym("off")]
                    ]
                ],
                [sym("call-void"), "rt_wasm_chk_int", sym("r")],
                [sym("ret"), sym("r")]
            ]
        ],
        [
            sym("routine"),
            "rt_wasm_sget_tag2",
            [
                [sym("v"), sym("val")],
                [sym("len_fx"), sym("i64")],
                [sym("sym"), sym("val")],
                [sym("off"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [sym("call-void"), "rt_wasm_chk_struct", sym("v"), sym("len_fx"), sym("sym")],
            [
                sym("let"),
                [
                    [
                        sym("r"),
                        sym("val"),
                        [sym("load"), sym("val"), [sym("i64->ptr"), [sym("val->i64"), sym("v")]], sym("off")]
                    ]
                ],
                [sym("call-void"), "rt_wasm_chk_tag2", sym("r")],
                [sym("ret"), sym("r")]
            ]
        ],
        [
            sym("routine"),
            "rt_wasm_sget_pair",
            [
                [sym("v"), sym("val")],
                [sym("len_fx"), sym("i64")],
                [sym("sym"), sym("val")],
                [sym("off"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [sym("call-void"), "rt_wasm_chk_struct", sym("v"), sym("len_fx"), sym("sym")],
            [
                sym("let"),
                [
                    [
                        sym("r"),
                        sym("val"),
                        [sym("load"), sym("val"), [sym("i64->ptr"), [sym("val->i64"), sym("v")]], sym("off")]
                    ]
                ],
                [sym("call-void"), "rt_wasm_chk_pair", sym("r")],
                [sym("ret"), sym("r")]
            ]
        ],
        [
            sym("routine"),
            "rt_wasm_sget_sub",
            [
                [sym("v"), sym("val")],
                [sym("len_fx"), sym("i64")],
                [sym("sym"), sym("val")],
                [sym("off"), sym("i64")],
                [sym("sub"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [sym("call-void"), "rt_wasm_chk_struct", sym("v"), sym("len_fx"), sym("sym")],
            [
                sym("let"),
                [
                    [
                        sym("r"),
                        sym("val"),
                        [sym("load"), sym("val"), [sym("i64->ptr"), [sym("val->i64"), sym("v")]], sym("off")]
                    ]
                ],
                [sym("call-void"), "rt_wasm_chk_sub", sym("r"), sym("sub")],
                [sym("ret"), sym("r")]
            ]
        ]
    ]

# True when any parameter `(name . ty)` in `params` has FFI type string `want`.
# local
def xa_be_wasm_params_has_ty_p(params, want):
    if (params is None):
        return None
    else:
        p = head(params)
        ty = (str(tail(p)) if pairp(p) else str(p))
        if al_equal(ty, want):
            return True
        else:
            return xa_be_wasm_params_has_ty_p(tail(params), want)

# True when any `export-c` declaration in `exps` takes a parameter of FFI type `want` (e.g. `"c-bytes"`).
def xa_be_wasm_exps_has_ty_p(exps, want):
    if (exps is None):
        return None
    elif al_truthy(xa_be_wasm_params_has_ty_p(xa_ffi_exp_params(head(exps)), want)):
        return True
    else:
        return xa_be_wasm_exps_has_ty_p(tail(exps), want)

# Convert each export parameter into a val stored in frame slot si (consuming 2 i32 locals for `c-bytes`).
def xa_be_wasm_exp_params_at(ps, si, li, fx, mc, acc):
    if (ps is None):
        return acc
    else:
        ty = str(tail(head(ps)))
        if (al_equal(ty, "c-bytes") or al_equal(ty, "c-mut-bytes")):
            rfn = ("rt_ffi_cmutbytes_to_val" if al_equal(ty, "c-mut-bytes") else "rt_ffi_cbytes_to_val")
            push = xa_be_wasm_asm(None, lget(li), op(173), lget(al_wrap((li + 1))), op(173), call_fn(rfn, mc))
            return xa_be_wasm_exp_params_at(tail(ps), al_wrap((si + 1)), al_wrap((li + 2)), fx, mc, xa_be_wasm_slot_put(si, push, fx, acc))
        else:
            return xa_be_wasm_exp_params_at(tail(ps), al_wrap((si + 1)), al_wrap((li + 1)), fx, mc, xa_be_wasm_slot_put(si, xa_be_wasm_ffi_in(ty, mc, xa_obj_wasm_local_get(li, None)), fx, acc))

# Convert each export parameter into a val stored in frame slot i.
def xa_be_wasm_exp_params(ps, i, fx, mc, acc):
    return xa_be_wasm_exp_params_at(ps, i, i, fx, mc, acc)

# Wasm valtypes of FFI parameters (`c-bytes` expands to two `i32` params: ptr, len).
def xa_be_wasm_ffi_pvts(ps, acc):
    if (ps is None):
        return reverse(acc)
    else:
        ty = str(tail(head(ps)))
        if (al_equal(ty, "c-bytes") or al_equal(ty, "c-mut-bytes")):
            return xa_be_wasm_ffi_pvts(tail(ps), cons(127, cons(127, acc)))
        else:
            return xa_be_wasm_ffi_pvts(tail(ps), cons(xa_be_wasm_ffi_vt(ty), acc))

