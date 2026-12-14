// [Alien pure view (rust) | 219 fns, 0 structs | 0 effectful]
fn cons<A, B, A0: Into<A>, B0: Into<B>>(a: A0, b: B0) -> (A, B) { (a.into(), b.into()) }
fn concat(a: impl AsRef<str>, b: impl AsRef<str>) -> String { format!("{}{}", a.as_ref(), b.as_ref()) }
// Alien semantics helpers used below
// al_truthy(v): false only for nil (0, "", empty vec are true); al_or(a, f): first non-nil
// al_eq(a, b): identity (numbers by value); al_equal: structural; al_at(v, i): string -> byte, i < 0 counts from the end
// al_vec_ref(v, i): negative i counts from the end, out of range is an error
// al_map_get_or(m, k, d): lookup preserving nil; al_map_fold(fn, init, m): unordered entry fold; al_vec_get_or(v, i, d): safe indexed get; al_list_head_or(xs, d): head or default
pub trait AlienTruthy { fn is_alien_truthy(&self) -> bool; } // nil is the only false value
impl AlienTruthy for bool { fn is_alien_truthy(&self) -> bool { *self } }
impl<T> AlienTruthy for Option<T> { fn is_alien_truthy(&self) -> bool { self.is_some() } } // nil is spelled None
impl<T> AlienTruthy for Vec<T> { fn is_alien_truthy(&self) -> bool { true } } // an empty vec is true in Alien
impl<T> AlienTruthy for [T] { fn is_alien_truthy(&self) -> bool { true } }
impl<T: AlienTruthy + ?Sized> AlienTruthy for &T { fn is_alien_truthy(&self) -> bool { (**self).is_alien_truthy() } }
macro_rules! alien_truthy_always { ($($t:ty),+) => { $(impl AlienTruthy for $t { fn is_alien_truthy(&self) -> bool { true } })+ }; }
alien_truthy_always!(i8, i16, i32, i64, i128, isize, u8, u16, u32, u64, u128, usize, f32, f64, char, str, String);
fn al_truthy<T: AlienTruthy + ?Sized>(x: &T) -> bool { x.is_alien_truthy() }
fn al_or<T: AlienTruthy>(a: T, b: impl FnOnce() -> T) -> T { if a.is_alien_truthy() { a } else { b() } } // first non-nil operand
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// True when outlined shadow-frame prologue/epilogue helpers may be emitted strictly as a matched pair.
/// Disabled for functions with catch/try handlers (`has-hnd`) so `$fp`/`tprev` always use local-based restoration.
pub fn xa_be_wasm_outlined_frame_p(fx: Val, mc: Val) -> Val {
    let ng = fx.get("noguard");
    (
        (!al_truthy(&(fx.get("has-hnd")))) &&
        (
            (!((xa_be_wasm_fn_info("__wasm_epi", mc)).is_none())) &&
            (
                (!((xa_be_wasm_fn_info("__wasm_epi1", mc)).is_none())) &&
                (
                    (!((xa_be_wasm_fn_info((if al_truthy(&(ng)) { "__wasm_pro_ng" } else { "__wasm_pro" }), mc)).is_none())) &&
                    (!((xa_be_wasm_fn_info((if al_truthy(&(ng)) { "__wasm_pro0_ng" } else { "__wasm_pro0" }), mc)).is_none()))
                )
            )
        )
    )
}

/// Emit the frame epilogue (`$ssp += nat` for `ssp-only`, `__wasm_epi` for outlined frames, else inline restore).
pub fn xa_be_wasm_epi(fx: Val, mc: Val, acc: Val) -> Val {
    if (!al_truthy(&(fx.get("framed")))) {
        acc
    } else if al_truthy(&(fx.get("ssp-only"))) {
        let nat = fx.get("nat");
        let f384 = fx.get("ssp384");
        let cmp = xa_be_wasm_o(mc, "compact");
        let use_out = (if al_truthy(&(cmp)) { cmp } else { (fx.get("nb") > 8) });
        let e384 = if (al_truthy(&(use_out)) && al_truthy(&(f384))) {
            xa_be_wasm_fn_info("__wasm_epi_ssp384", mc)
        } else {
            None
        };
        let es = if (al_truthy(&(cmp)) && e384.is_none()) {
            xa_be_wasm_fn_info("__wasm_epi_ssp", mc)
        } else {
            None
        };
        if (!e384.is_none()) {
            xa_obj_wasm_call(nth(0, e384), acc)
        } else if (!es.is_none()) {
            xa_be_wasm_asm(acc, i32(nat), call(nth(0, es)))
        } else {
            xa_be_wasm_asm(
                acc,
                gget(xa_be_wasm_g_ssp()),
                i64((if al_truthy(&(f384)) { 384 } else { nat })),
                op(124),
                gset(xa_be_wasm_g_ssp())
            )
        }
    } else if al_truthy(&(xa_be_wasm_outlined_frame_p(fx, mc))) {
        xa_obj_wasm_call(nth(0, xa_be_wasm_fn_info("__wasm_epi", mc)), acc)
    } else {
        let a1 = xa_be_wasm_asm(
            acc,
            lget(fx.get("tprev")),
            gset(xa_be_wasm_g_fp()),
            lget(fx.get("tsb")),
            op(173),
            i64(al_wrap((8 * al_wrap((fx.get("N") + 2))))),
            op(124),
            gset(xa_be_wasm_g_ssp())
        );
        if al_truthy(&(xa_be_wasm_o(mc, "compact"))) {
            xa_be_wasm_sync_tsb_from_fp(fx.get("ti"), a1)
        } else {
            a1
        }
    }
}

/// True when runtime callee `nm` is a non-recursive fatal error leaf (bounded one-shot exit depth, safe for `noframe-nat`).
// local
fn xa_be_wasm_nf_fatal_rt_p(nm: Val) -> Val {
    (
        (nm == "rt_err_i64_val") ||
        (
            (nm == "rt_err_not_num") ||
            ((nm == "rt_err_type") || ((nm == "rt_err_pair") || (nm == "rt_wasm_error_str")))
        )
    )
}

/// Scan instructions of one block for acyclic bounded-depth `noframe-nat` analysis: tracks `(all-bad all-cs hot-bad hot-cs)`.
/// Under `cold-wrap`, safepoints in `(attrs cold)` blocks push their own `__wasm_pro`, so they are excluded from `hot-cs`.
pub fn xa_be_wasm_nf_scan_insts(insts: Val, i: Val, n: Val, cold_p: Val, known: Val, nogc: Val, ab: Val, ac: Val, hb: Val, hc: Val) -> Val {
    if (i >= n) {
        vec![ab, ac, hb, hc]
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        if (!al_truthy(&(xa_be_a64_ev_call_op_p(op)))) {
            xa_be_wasm_nf_scan_insts(insts, al_wrap((i + 1)), n, cold_p, known, nogc, ab, ac, hb, hc)
        } else {
            let dir_p = ((op == "call") || ((op == "call.u") || (op == "call.rt")));
            let nm = (if al_truthy(&(dir_p)) { xa_air_v_callee_name(xa_air_inst_args(ins)) } else { None });
            let rt_leaf = if (op == "call.rt") {
                if stringp(nm) {
                    al_or(xa_be_wasm_rt_nogc_p(nm), || xa_be_wasm_nf_fatal_rt_p(nm))
                } else {
                    None
                }
            } else {
                None
            };
            let known_p = (if al_truthy(&(dir_p)) { (stringp(nm) && (!known.get(nm).is_none())) } else { None });
            let cwrap_sp = (if al_truthy(&(cold_p)) { xa_be_wasm_safepoint_p(ins, nogc) } else { None });
            let ab1 = (if al_truthy(&(ab)) { ab } else { ((!al_truthy(&(rt_leaf))) && (!al_truthy(&(known_p)))) });
            let ac1 = (if (al_truthy(&(known_p)) && (!al_truthy(&(rt_leaf)))) { cons(nm, ac) } else { ac });
            let hb1 = if al_truthy(&(cwrap_sp)) {
                hb
            } else {
                (if al_truthy(&(hb)) { hb } else { ((!al_truthy(&(rt_leaf))) && (!al_truthy(&(known_p)))) })
            };
            let hc1 = if (al_truthy(&(cwrap_sp)) || al_truthy(&(rt_leaf)) || (!al_truthy(&(known_p)))) {
                hc
            } else {
                cons(nm, hc)
            };
            xa_be_wasm_nf_scan_insts(insts, al_wrap((i + 1)), n, cold_p, known, nogc, ab1, ac1, hb1, hc1)
        }
    }
}

/// Scan one terminator for `xa-be-wasm-noframe-nat-set`: tracks `(all-bad all-cs hot-bad hot-cs tail-cs)`.
/// Any tailcall lowered to `call` + `return` (under `--wasm-no-tail-call`, retguard, return-valtype mismatch, or
/// variadic callee) grows the native stack and goes into `all-cs`/`hot-cs`; true `return_call` edges go into `tail-cs`.
pub fn xa_be_wasm_nf_scan_term(tm: Val, fn_res: Val, no_tc_p: Val, mc: Val, known: Val, ab: Val, ac: Val, hb: Val, hc: Val, tc: Val) -> Val {
    if tm.is_none() {
        vec![ab, ac, hb, hc, tc]
    } else {
        let op = xa_air_term_op(tm).to_string();
        if ((op == "tailcall") || (op == "tailcall.u") || (op == "tailcall.rt")) {
            let nm = xa_air_v_callee_name(xa_air_term_args(tm));
            let rt_leaf = if (op == "tailcall.rt") {
                (if stringp(nm) { xa_be_wasm_rt_nogc_p(nm) } else { None })
            } else {
                None
            };
            let known_p = (stringp(nm) && (!known.get(nm).is_none()));
            let bad = ((!al_truthy(&(rt_leaf))) && (!al_truthy(&(known_p))));
            let info = (if stringp(nm) { xa_be_wasm_fn_info(nm, mc) } else { None });
            let tg = xa_be_wasm_retguard(xa_air_term_attrs(tm));
            let real_tc = (
                (!al_truthy(&(no_tc_p))) &&
                (
                    (!info.is_none()) &&
                    (
                        tg.is_none() &&
                        ((fn_res == xa_be_wasm_info_rvts(info)) && (!(al_truthy(&(xa_be_wasm_variadic_p(nm, mc))))))
                    )
                )
            );
            if (!tg.is_none()) {
                vec![
                    true,
                    (if (al_truthy(&(known_p)) && (!al_truthy(&(rt_leaf)))) { cons(nm, ac) } else { ac }),
                    true,
                    (if (al_truthy(&(known_p)) && (!al_truthy(&(rt_leaf)))) { cons(nm, hc) } else { hc }),
                    tc
                ]
            } else if (!al_truthy(&(real_tc))) {
                let ac1 = (if (al_truthy(&(known_p)) && (!al_truthy(&(rt_leaf)))) { cons(nm, ac) } else { ac });
                let hc1 = (if (al_truthy(&(known_p)) && (!al_truthy(&(rt_leaf)))) { cons(nm, hc) } else { hc });
                vec![
                    (if al_truthy(&(ab)) { ab } else { bad }),
                    ac1,
                    (if al_truthy(&(hb)) { hb } else { bad }),
                    hc1,
                    tc
                ]
            } else {
                let tc1 = (if (al_truthy(&(known_p)) && (!al_truthy(&(rt_leaf)))) { cons(nm, tc) } else { tc });
                vec![
                    (if al_truthy(&(ab)) { ab } else { bad }),
                    ac,
                    (if al_truthy(&(hb)) { hb } else { bad }),
                    hc,
                    tc1
                ]
            }
        } else if (op == "tailcall.clo") {
            vec![true, ac, true, hc, tc]
        } else {
            vec![ab, ac, hb, hc, tc]
        }
    }
}

/// Scan all blocks of one function for `xa-be-wasm-noframe-nat-set`.
pub fn xa_be_wasm_nf_scan_blks(blks: Val, i: Val, n: Val, fn_res: Val, no_tc_p: Val, mc: Val, known: Val, nogc: Val, ab: Val, ac: Val, hb: Val, hc: Val, tc: Val) -> Val {
    if (i >= n) {
        vec![ab, ac, hb, hc, tc]
    } else {
        let b = xa_air_v_blk_at(blks, i);
        let cold_p = xa_air_v_has_attr_p(xa_air_blk_attrs(b), "cold");
        let insts = xa_air_blk_insts(b);
        let r1 = xa_be_wasm_nf_scan_insts(insts, 0, xa_air_v_ninsts(insts), cold_p, known, nogc, ab, ac, hb, hc);
        let r2 = xa_be_wasm_nf_scan_term(xa_air_blk_term(b), fn_res, no_tc_p, mc, known, nth(0, r1), nth(1, r1), nth(2, r1), nth(3, r1), tc);
        xa_be_wasm_nf_scan_blks(blks, al_wrap((i + 1)), n, fn_res, no_tc_p, mc, known, nogc, nth(0, r2), nth(1, r2), nth(2, r2), nth(3, r2), nth(4, r2))
    }
}

/// Build per-function call-depth summaries `(name all-bad all-cs hot-bad hot-cs tail-cs)` across `fns`.
pub fn xa_be_wasm_nf_summaries(fns: Val, known: Val, nogc: Val, no_tc_p: Val, mc: Val, acc: Val) -> Val {
    if fns.is_none() {
        acc
    } else {
        let f = head(fns);
        let fnm = xa_air_fn_name(f);
        let info = (if mc.get("fns").is_none() { None } else { xa_be_wasm_fn_info(fnm, mc) });
        let fn_res = if info.is_none() {
            xa_be_wasm_res_vts(xa_air_fn_rets(f))
        } else {
            xa_be_wasm_info_rvts(info)
        };
        let blks = xa_air_fn_blocks(f);
        let r = xa_be_wasm_nf_scan_blks(blks, 0, xa_air_v_nblks(blks), fn_res, no_tc_p, mc, known, nogc, None, None, None, None, None);
        xa_be_wasm_nf_summaries(tail(fns), known, nogc, no_tc_p, mc, cons(cons(fnm, r), acc))
    }
}

/// True when every callee name in `cs` is present in set `prev`.
pub fn xa_be_wasm_nf_all_in_p(cs: Val, prev: Val) -> Val {
    if cs.is_none() {
        true
    } else if prev.get(head(cs)).is_none() {
        None
    } else {
        xa_be_wasm_nf_all_in_p(tail(cs), prev)
    }
}

/// Build reverse tail-call adjacency map `callee -> (callers ...)` from summaries `sums`.
pub fn xa_be_wasm_nf_tail_rev(sums: Val, rev: Val) -> Val {
    if sums.is_none() {
        rev
    } else {
        let s = head(sums);
        xa_be_wasm_nf_tail_rev(tail(sums), xa_be_wasm_gc_add_callers(nth(5, s), nth(0, s), rev))
    }
}

/// Collect summary names absent from candidate set `cand` as worklist seeds for tail-closure pruning.
pub fn xa_be_wasm_nf_outside_seeds(sums: Val, cand: Val, acc: Val) -> Val {
    if sums.is_none() {
        acc
    } else {
        let nm = nth(0, head(sums));
        xa_be_wasm_nf_outside_seeds(tail(sums), cand, (if cand.get(nm).is_none() { cons(nm, acc) } else { acc }))
    }
}

/// Greatest-fixpoint tail closure of `cand`: removes every function that can reach a node outside `cand` via
/// zero-weight tail-call edges (rejecting mixed `call` + `return_call` cycles like `F -> call G -> return_call F`).
pub fn xa_be_wasm_nf_tail_close(sums: Val, cand: Val, tail_rev: Val) -> Val {
    let seeds = xa_be_wasm_nf_outside_seeds(sums, cand, None);
    let bad = xa_be_wasm_gc_close(seeds, tail_rev, HashMap::new());
    xa_be_wasm_nf_keep_not_bad(sums, bad, HashMap::new())
}

/// Keep every summary name in `sums` absent from pruned set `bad`.
pub fn xa_be_wasm_nf_keep_not_bad(sums: Val, bad: Val, acc: Val) -> Val {
    if sums.is_none() {
        acc
    } else {
        let nm = nth(0, head(sums));
        xa_be_wasm_nf_keep_not_bad(tail(sums), bad, (if bad.get(nm).is_none() { map_put(acc, nm, true) } else { acc }))
    }
}

/// One bottom-up bounded-depth step (`use-hot` selects hot-only non-tail edges for `cold-wrap`), closed under tail edges.
pub fn xa_be_wasm_nf_step(sums: Val, prev: Val, use_hot: Val, tail_rev: Val) -> Val {
    xa_be_wasm_nf_tail_close(sums, xa_be_wasm_nf_step_raw(sums, prev, use_hot, HashMap::new()), tail_rev)
}

/// Raw local depth check before tail-edge closure.
pub fn xa_be_wasm_nf_step_raw(sums: Val, prev: Val, use_hot: Val, acc: Val) -> Val {
    if sums.is_none() {
        acc
    } else {
        let s = head(sums);
        let nm = nth(0, s);
        let bad = (if al_truthy(&(use_hot)) { nth(3, s) } else { nth(1, s) });
        let cs = (if al_truthy(&(use_hot)) { nth(4, s) } else { nth(2, s) });
        xa_be_wasm_nf_step_raw(tail(sums), prev, use_hot, if ((!al_truthy(&(bad))) && al_truthy(&(xa_be_wasm_nf_all_in_p(cs, prev)))) {
            map_put(acc, nm, true)
        } else {
            acc
        })
    }
}

/// Inter-procedural acyclic bounded-depth non-tail call sets `(hot-d0 hot-d2 all-d2)` for Wasm32 shadow-frame
/// elision (with zero-weight tail-edge closure so mixed call/tailcall cycles keep frames): `all-d2` needs zero
/// `nat` reserve when `K=S=R=0`; `hot-d0` (zero hot calls) and `hot-d2` (depth `<= 2`) enable cold-only shrink-wrap.
pub fn xa_be_wasm_noframe_nat_set(fns: Val, nogc: Val, mc: Val) -> Val {
    let known = xa_be_wasm_fn_name_set(fns, HashMap::new());
    let no_tc_p = xa_be_wasm_o(mc, "no-tail-call");
    let sums = xa_be_wasm_nf_summaries(fns, known, nogc, no_tc_p, mc, None);
    let trev = xa_be_wasm_nf_tail_rev(sums, HashMap::new());
    let d0 = xa_be_wasm_nf_step(sums, HashMap::new(), None, trev);
    let d1 = xa_be_wasm_nf_step(sums, d0, None, trev);
    let d2 = xa_be_wasm_nf_step(sums, d1, None, trev);
    let hd0 = xa_be_wasm_nf_step(sums, HashMap::new(), true, trev);
    let hd2 = xa_be_wasm_nf_step(sums, d1, true, trev);
    vec![hd0, hd2, d2]
}

/// True when no instruction in `insts` is a safepoint under `nogc`.
pub fn xa_be_wasm_insts_no_sp_p(insts: Val, i: Val, n: Val, nogc: Val) -> Val {
    if (i >= n) {
        true
    } else if al_truthy(&(xa_be_wasm_safepoint_p(xa_air_v_inst_at(insts, i), nogc))) {
        None
    } else {
        xa_be_wasm_insts_no_sp_p(insts, al_wrap((i + 1)), n, nogc)
    }
}

/// True when every safepoint in `blks` lies inside an `(attrs cold)` block and no terminator has a ret-guard or
/// `tailcall.clo` (safe to shrink-wrap `__wasm_pro` / `__wasm_epi` strictly around cold safepoint instructions).
pub fn xa_be_wasm_all_sp_cold_p(blks: Val, i: Val, n: Val, nogc: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let b = xa_air_v_blk_at(blks, i);
        let cold_p = xa_air_v_has_attr_p(xa_air_blk_attrs(b), "cold");
        let tm = xa_air_blk_term(b);
        let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
        let tm_bad = (
            (!tm.is_none()) &&
            ((top == "tailcall.clo") || (!xa_be_wasm_retguard(xa_air_term_attrs(tm)).is_none()))
        );
        let insts = xa_air_blk_insts(b);
        if al_truthy(&(tm_bad)) {
            None
        } else if ((!al_truthy(&(cold_p))) &&
            (!(al_truthy(&(xa_be_wasm_insts_no_sp_p(insts, 0, xa_air_v_ninsts(insts), nogc)))))) {
            None
        } else {
            xa_be_wasm_all_sp_cold_p(blks, al_wrap((i + 1)), n, nogc)
        }
    }
}

/// Emit the frame prologue via outlined `__wasm_pro0` (strictly N=0, R=0, tot=16) or `__wasm_pro`, paired with epilogue.
pub fn xa_be_wasm_pro(fx: Val, mc: Val, acc: Val) -> Val {
    if (!al_truthy(&(fx.get("framed")))) {
        acc
    } else {
        let n = fx.get("N");
        let rb = fx.get("R");
        let tot = al_wrap((al_wrap((8 * al_wrap((n + 2)))) + rb));
        let ng = fx.get("noguard");
        let out_p = xa_be_wasm_outlined_frame_p(fx, mc);
        if (al_truthy(&(out_p)) && (n == 0) && (rb == 0)) {
            let _chk = (if (tot == 16) { true } else { panic!("{}", "xa-be-wasm: __wasm_pro0 requires tot == 16") });
            xa_obj_wasm_call(
                nth(0, xa_be_wasm_fn_info((if al_truthy(&(ng)) { "__wasm_pro0_ng" } else { "__wasm_pro0" }), mc)),
                acc
            )
        } else if (al_truthy(&(out_p)) && al_truthy(&(fx.get("ssp-only"))) && al_truthy(&(fx.get("ssp384")))) {
            xa_obj_wasm_call(
                nth(
                    0,
                    xa_be_wasm_fn_info(
                        (if al_truthy(&(ng)) { "__wasm_pro_ssp384_ng" } else { "__wasm_pro_ssp384" }),
                        mc
                    )
                ),
                acc
            )
        } else if (al_truthy(&(out_p)) && al_truthy(&(fx.get("ssp-only")))) {
            xa_be_wasm_asm(
                acc,
                i32(fx.get("nat")),
                call(
                    nth(
                        0,
                        xa_be_wasm_fn_info((if al_truthy(&(ng)) { "__wasm_pro_nat_ng" } else { "__wasm_pro_nat" }), mc)
                    )
                )
            )
        } else if al_truthy(&(out_p)) {
            let pinfo = xa_be_wasm_fn_info((if al_truthy(&(ng)) { "__wasm_pro_ng" } else { "__wasm_pro" }), mc);
            let a0 = xa_be_wasm_asm(acc, i32(rb), i32(n), call(nth(0, pinfo)));
            if ((rb > 0) && (fx.get("alloca").len() > 0)) {
                xa_be_wasm_asm(a0, ltee(fx.get("tsb")), i32(rb), op(107), lset(fx.get("tlow")))
            } else {
                xa_obj_wasm_local_set(fx.get("tsb"), a0)
            }
        } else {
            let ta = fx.get("ta");
            let lim = (if al_truthy(&(ng)) { xa_be_wasm_shadow_lo_mc(mc) } else { xa_be_wasm_shadow_soft_mc(mc) });
            let err = xa_be_wasm_fidx((if al_truthy(&(ng)) { "rt_wasm_stack_trap" } else { "rt_sb_stack_err" }), mc);
            let a0 = xa_be_wasm_asm(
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
            );
            let a1 = if (n > 0) {
                xa_be_wasm_asm(a0, lget(fx.get("tsb")), i32(0), i32(al_wrap((8 * n))), mfill())
            } else {
                a0
            };
            let __th_1 = a1;
            let __th_2 = xa_obj_wasm_local_get(fx.get("tsb"), __th_1);
            let __th_3 = xa_obj_wasm_op(173, __th_2);
            let __th_4 = xa_obj_wasm_i64_const(al_wrap((8 * al_wrap((n + 1)))), __th_3);
            let __th_5 = xa_obj_wasm_op(124, __th_4);
            let __th_6 = xa_obj_wasm_global_set(xa_be_wasm_g_fp(), __th_5);
            let __th_7 = xa_obj_wasm_local_get(ta, __th_6);
            xa_obj_wasm_global_set(xa_be_wasm_g_ssp(), __th_7)
        }
    }
}

/// Index of an edge target in the emitted block order.
pub fn xa_be_wasm_edge_idx(bref: Val, fx: Val) -> Val {
    fx.get("bidx").get(xa_air_v_op_arg1(bref))
}

/// Number of structured labels already closed upon entering b.
pub fn xa_be_wasm_label_level(fx: Val, b: Val) -> Val {
    fx.get("label-levels").get(b)
}

/// Translate a forward edge into its Wasm label depth, using `lstack` under structured CFG or failing closed.
pub fn xa_be_wasm_fwd_depth(bi: Val, j: Val, d: Val, fx: Val) -> Val {
    let ls = fx.get("lstack");
    if (!ls.is_none()) {
        xa_be_wasm_scfg_depth(sym("blk"), j, d, ls)
    } else {
        let level = xa_be_wasm_label_level(fx, j);
        if (level <= xa_be_wasm_label_level(fx, al_wrap((j - 1)))) {
            panic!("{}", "xa-be-wasm: missing forward branch label");
        } else {
            al_wrap((al_wrap((al_wrap((level - xa_be_wasm_label_level(fx, bi))) - 1)) + d))
        }
    }
}

/// Emit the copy of an edge (sequential direct stores when conflict-free, else parallel stack copy).
pub fn xa_be_wasm_edge_copy(bref: Val, j: Val, fx: Val, mc: Val, acc: Val) -> Val {
    xa_be_wasm_edge_copy_opt(xa_air_v_op_arg2(bref), fx.get("bparams").get(j), fx, mc, acc)
}

/// Assign block-parameter locals and branch, omitting the jump on a top-level fallthrough.
pub fn xa_be_wasm_edge(bref: Val, bi: Val, d: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let j = xa_be_wasm_edge_idx(bref, fx);
    let r = xa_be_wasm_edge_copy(bref, j, fx, mc, acc);
    let a1 = head(r);
    cons(
        (if ((j == al_wrap((bi + 1))) && (d == 0)) { a1 } else { (if (j > bi) { xa_obj_wasm_br(xa_be_wasm_fwd_depth(bi, j, d, fx), a1) } else { xa_be_wasm_back_edge(bi, j, d, fx, a1) }) }),
        tail(r)
    )
}

/// Jump back to the enclosing Wasm loop directly under structured CFG, or via `$tpc` dispatch for irreducible CFGs.
pub fn xa_be_wasm_back_edge(bi: Val, j: Val, d: Val, fx: Val, acc: Val) -> Val {
    let ls = fx.get("lstack");
    if (!ls.is_none()) {
        xa_obj_wasm_br(xa_be_wasm_scfg_depth(sym("loop"), j, d, ls), acc)
    } else {
        let route = fx.get("dispatch");
        let a1 = if route.is_none() {
            acc
        } else {
            xa_obj_wasm_local_set(fx.get("tpc"), xa_obj_wasm_i32_const(route.get(j), acc))
        };
        let depth = al_wrap((fx.get("nlabels") - xa_be_wasm_label_level(fx, bi)));
        xa_obj_wasm_br(al_wrap((depth + d)), a1)
    }
}

/// Push edge arguments converted to the target parameters' valtypes.
pub fn xa_be_wasm_edge_push(eargs: Val, params: Val, fx: Val, mc: Val, acc: Val) -> Val {
    if (eargs.is_none() && params.is_none()) {
        cons(acc, mc)
    } else if (eargs.is_none() || params.is_none()) {
        panic!("{}", concat("xa-be-wasm: block argument count mismatch in ", fx.get("name").to_string()));
    } else {
        let r = xa_be_wasm_op(head(eargs), xa_be_wasm_lvt(head(params), fx), None, fx, mc, acc);
        xa_be_wasm_edge_push(tail(eargs), tail(params), fx, tail(r), head(r))
    }
}

/// Pop edge values into the target parameter locals or shadow slots (reverse order).
pub fn xa_be_wasm_edge_pop(rparams: Val, fx: Val, acc: Val) -> Val {
    if rparams.is_none() {
        acc
    } else {
        let nm = head(rparams);
        let srm = fx.get("slot-res");
        let sk = (if srm.is_none() { None } else { srm.get(nm) });
        if (!sk.is_none()) {
            let wm = fx.get("wslot-m");
            let wf = (if wm.is_none() { None } else { wm.get(sk) });
            xa_be_wasm_edge_pop(tail(rparams), fx, if (!wf.is_none()) {
                xa_obj_wasm_call(wf, acc)
            } else {
                {
                    let ta = fx.get("ta");
                    let __th_1 = acc;
                    let __th_2 = xa_obj_wasm_local_set(ta, __th_1);
                    let __th_3 = xa_obj_wasm_local_get(fx.get("tsb"), __th_2);
                    let __th_4 = xa_obj_wasm_local_get(ta, __th_3);
                    xa_obj_wasm_mem(55, 3, al_wrap((8 * sk)), __th_4)
                }
            })
        } else {
            xa_be_wasm_edge_pop(tail(rparams), fx, xa_obj_wasm_local_set(xa_be_wasm_loc(nm, fx), acc))
        }
    }
}

/// A no-argument forward non-fallthrough edge (or structured back-edge) can branch on i32 directly via `br_if`.
pub fn xa_be_wasm_brif_p(bref: Val, bi: Val, fx: Val) -> Val {
    let j = xa_be_wasm_edge_idx(bref, fx);
    (
        xa_air_v_op_arg2(bref).is_none() &&
        ((j > al_wrap((bi + 1))) || ((!fx.get("lstack").is_none()) && (j <= bi)))
    )
}

/// Emit `br_if` to the compact label of a no-argument forward edge or structured loop header.
pub fn xa_be_wasm_brif(bref: Val, bi: Val, d: Val, fx: Val, acc: Val) -> Val {
    let j = xa_be_wasm_edge_idx(bref, fx);
    if (j <= bi) {
        xa_obj_wasm_br_if(xa_be_wasm_scfg_depth(sym("loop"), j, d, fx.get("lstack")), acc)
    } else {
        xa_obj_wasm_br_if(xa_be_wasm_fwd_depth(bi, j, d, fx), acc)
    }
}

/// An edge to the next emitted block can fall through after assigning its arguments.
pub fn xa_be_wasm_fall_p(bref: Val, bi: Val, fx: Val) -> Val {
    (xa_be_wasm_edge_idx(bref, fx) == al_wrap((bi + 1)))
}

/// Emit a conditional arm, treating the immediate successor as fallthrough out of the `if`.
pub fn xa_be_wasm_br_arm(bref: Val, bi: Val, d: Val, fx: Val, mc: Val, acc: Val) -> Val {
    if al_truthy(&(xa_be_wasm_fall_p(bref, bi, fx))) {
        xa_be_wasm_edge_copy(bref, al_wrap((bi + 1)), fx, mc, acc)
    } else {
        xa_be_wasm_edge(bref, bi, d, fx, mc, acc)
    }
}

/// Emit a top-level conditional terminator, folding same-target `select`, negated treed comparisons, and `br_if` polarity.
pub fn xa_be_wasm_emit_br(args: Val, bi: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let c0 = nth(0, args);
    let bt = nth(1, args);
    let bf = nth(2, args);
    let sel = xa_be_wasm_emit_br_select(c0, bt, bf, bi, fx, mc, acc);
    if (!sel.is_none()) {
        sel
    } else {
        let tf = xa_be_wasm_fall_p(bt, bi, fx);
        let ff = xa_be_wasm_fall_p(bf, bi, fx);
        let bt_bi = xa_be_wasm_brif_p(bt, bi, fx);
        let bf_bi = xa_be_wasm_brif_p(bf, bi, fx);
        if (al_truthy(&(bt_bi)) && al_truthy(&(bf_bi)) && al_truthy(&(xa_be_wasm_br_prefer_inv_p(c0, fx)))) {
            let r0 = xa_be_wasm_push_br_cond(c0, true, fx, mc, acc);
            xa_be_wasm_edge(bt, bi, 0, fx, tail(r0), xa_be_wasm_brif(bf, bi, 0, fx, head(r0)))
        } else if al_truthy(&(bt_bi)) {
            let r0 = xa_be_wasm_push_br_cond(c0, None, fx, mc, acc);
            xa_be_wasm_edge(bf, bi, 0, fx, tail(r0), xa_be_wasm_brif(bt, bi, 0, fx, head(r0)))
        } else if al_truthy(&(bf_bi)) {
            let r0 = xa_be_wasm_push_br_cond(c0, true, fx, mc, acc);
            xa_be_wasm_edge(bt, bi, 0, fx, tail(r0), xa_be_wasm_brif(bf, bi, 0, fx, head(r0)))
        } else if (al_truthy(&(ff)) && xa_air_v_op_arg2(bf).is_none()) {
            let r0 = xa_be_wasm_push_br_cond(c0, None, fx, mc, acc);
            let r1 = xa_be_wasm_br_arm(bt, bi, 1, fx, tail(r0), xa_obj_wasm_if(64, head(r0)));
            cons(xa_obj_wasm_end(head(r1)), tail(r1))
        } else if (al_truthy(&(tf)) && xa_air_v_op_arg2(bt).is_none()) {
            let r0 = xa_be_wasm_push_br_cond(c0, true, fx, mc, acc);
            let r1 = xa_be_wasm_br_arm(bf, bi, 1, fx, tail(r0), xa_obj_wasm_if(64, head(r0)));
            cons(xa_obj_wasm_end(head(r1)), tail(r1))
        } else {
            let r0 = xa_be_wasm_push_br_cond(c0, None, fx, mc, acc);
            let r1 = xa_be_wasm_br_arm(bt, bi, 1, fx, tail(r0), xa_obj_wasm_if(64, head(r0)));
            let r2 = xa_be_wasm_br_arm(bf, bi, 1, fx, tail(r1), xa_obj_wasm_else(head(r1)));
            let a1 = xa_obj_wasm_end(head(r2));
            cons(
                (if (al_truthy(&(tf)) || al_truthy(&(ff))) { a1 } else { xa_obj_wasm_unreachable(a1) }),
                tail(r2)
            )
        }
    }
}

/// Lower `ret vals`: primary result, extra results into $mv globals, $mvn, frame pop, return.
pub fn xa_be_wasm_emit_ret(vals: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let res = fx.get("res");
    let r0 = (if res.is_none() { cons(acc, mc) } else { (if vals.is_none() { cons(xa_be_wasm_conv(126, head(res), xa_obj_wasm_i64_const(7, acc)), mc) } else { xa_be_wasm_op(head(vals), head(res), None, fx, mc, acc) }) });
    let r1 = xa_be_wasm_ret_extra((if vals.is_none() { None } else { tail(vals) }), 1, fx, tail(r0), head(r0));
    let cnt = (if vals.is_none() { 1 } else { xa_list_len(vals) });
    let skip_mvn = if (cnt == 1) {
        if res.is_none() {
            true
        } else {
            if (head(res) == 124) {
                true
            } else {
                if (head(res) == 125) {
                    true
                } else {
                    al_or(fx.get("sv-nomv"), || (!al_truthy(&(fx.get("mvn-obs")))))
                }
            }
        }
    } else {
        None
    };
    let e1 = if (al_truthy(&(fx.get("framed"))) &&
            (!al_truthy(&(fx.get("ssp-only")))) &&
            (cnt == 1) &&
            (!al_truthy(&(skip_mvn))) &&
            al_truthy(&(xa_be_wasm_outlined_frame_p(fx, tail(r1))))) {
        xa_be_wasm_fn_info("__wasm_epi1", tail(r1))
    } else {
        None
    };
    if (!e1.is_none()) {
        cons(xa_obj_wasm_return(xa_obj_wasm_call(nth(0, e1), head(r1))), tail(r1))
    } else if al_truthy(&(skip_mvn)) {
        cons(xa_obj_wasm_return(xa_be_wasm_epi(fx, tail(r1), head(r1))), tail(r1))
    } else {
        cons(
            {
                let __th_1 = head(r1);
                let __th_2 = xa_obj_wasm_i32_const(cnt, __th_1);
                let __th_3 = xa_obj_wasm_global_set(xa_be_wasm_g_mvn(), __th_2);
                let __th_4 = xa_be_wasm_epi(fx, tail(r1), __th_3);
                xa_obj_wasm_return(__th_4)
            },
            tail(r1)
        )
    }
}

/// Store extra results into $mv_k (as raw 64-bit words).
pub fn xa_be_wasm_ret_extra(vals: Val, k: Val, fx: Val, mc: Val, acc: Val) -> Val {
    if (vals.is_none() || (k > 7)) {
        cons(acc, mc)
    } else {
        let vt = xa_be_wasm_vt(xa_be_wasm_opty(head(vals), fx));
        let r = xa_be_wasm_op(head(vals), (if (vt == 124) { 124 } else { 126 }), None, fx, mc, acc);
        let a1 = xa_obj_wasm_global_set(xa_be_wasm_g_mv(k), (if (vt == 124) { cons(189, head(r)) } else { head(r) }));
        xa_be_wasm_ret_extra(tail(vals), al_wrap((k + 1)), fx, tail(r), a1)
    }
}

/// After a non-tail call left a primary result of valtype pvt, convert it to this function's result and return.
pub fn xa_be_wasm_ret_after_call(pvt: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let res = fx.get("res");
    let a1 = (if res.is_none() { (if pvt.is_none() { acc } else { xa_obj_wasm_drop(acc) }) } else { (if pvt.is_none() { xa_be_wasm_conv(126, head(res), xa_obj_wasm_i64_const(7, acc)) } else { xa_be_wasm_conv(pvt, head(res), acc) }) });
    let __th_1 = a1;
    let __th_2 = xa_be_wasm_epi(fx, mc, __th_1);
    xa_obj_wasm_return(__th_2)
}

/// Retguard code for a tailcall attribute list (0 = MV truncation only, nil = none).
pub fn xa_be_wasm_retguard(attrs: Val) -> Val {
    xa_be_a64_retguard_code(attrs)
}

/// Tail call f: `return_call`, or `call` + `return` under --wasm-no-tail-call (hosts without the tail-call proposal).
pub fn xa_be_wasm_rcall(f: Val, mc: Val, acc: Val) -> Val {
    if al_truthy(&(xa_be_wasm_o(mc, "no-tail-call"))) {
        xa_obj_wasm_return(xa_obj_wasm_call(f, acc))
    } else {
        xa_obj_wasm_return_call(f, acc)
    }
}

/// Tail call through the closure table at type ty: `return_call_indirect`, or `call_indirect` + `return`.
pub fn xa_be_wasm_ricall(ty: Val, mc: Val, acc: Val) -> Val {
    if al_truthy(&(xa_be_wasm_o(mc, "no-tail-call"))) {
        xa_obj_wasm_return(xa_obj_wasm_call_indirect(ty, acc))
    } else {
        xa_obj_wasm_return_call_indirect(ty, acc)
    }
}

/// Lower tailcall / tailcall.u: wasm `return_call` (call + return under --wasm-no-tail-call) when result types
/// match, O(1) guarded tailcall when `tg` is set and tail calls are enabled, else call + return.
pub fn xa_be_wasm_emit_tailcall(tm: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let args = xa_air_term_args(tm);
    let nm = xa_air_v_callee_name(args);
    let info = xa_be_wasm_fn_info(nm, mc);
    let _ = if info.is_none() {
        panic!("{}", concat("unsupported on wasm32: tail call to unknown function ", nm.to_string()))
    } else {
        true
    };
    let res = fx.get("res");
    let same = (res == xa_be_wasm_info_rvts(info));
    let tg = xa_be_wasm_retguard(xa_air_term_attrs(tm));
    let non_var = (!(al_truthy(&(xa_be_wasm_variadic_p(nm, mc)))));
    if (al_truthy(&(same)) && tg.is_none() && al_truthy(&(non_var))) {
        let r = xa_be_wasm_ops(tail(args), xa_be_wasm_info_pvts(info), fx, mc, acc);
        if al_truthy(&(xa_be_wasm_o(tail(r), "no-tail-call"))) {
            cons(
                {
                    let __th_1 = head(r);
                    let __th_2 = xa_obj_wasm_call(nth(0, info), __th_1);
                    let __th_3 = xa_be_wasm_epi(fx, tail(r), __th_2);
                    xa_obj_wasm_return(__th_3)
                },
                tail(r)
            )
        } else {
            cons(xa_obj_wasm_return_call(nth(0, info), xa_be_wasm_epi(fx, tail(r), head(r))), tail(r))
        }
    } else if (al_truthy(&(same)) &&
        (!tg.is_none()) &&
        al_truthy(&(non_var)) &&
        (!(al_truthy(&(xa_be_wasm_o(mc, "no-tail-call"))))) &&
        (res == vec![126]) &&
        al_truthy(&(xa_be_wasm_has_tg_p(mc)))) {
        let a0 = xa_be_wasm_asm(acc, gget(xa_be_wasm_g_tg_ssp()), xa_be_wasm_tg_after_ssp(fx), op(81), if_(64));
        let r1 = xa_be_wasm_ops(tail(args), xa_be_wasm_info_pvts(info), fx, mc, a0);
        let a1 = {
            let __th_1 = head(r1);
            let __th_2 = xa_be_wasm_epi(fx, tail(r1), __th_1);
            let __th_3 = xa_be_wasm_tg_upd(tg, __th_2);
            let __th_4 = xa_obj_wasm_return_call(nth(0, info), __th_3);
            xa_obj_wasm_end(__th_4)
        };
        let r2 = xa_be_wasm_ops(tail(args), xa_be_wasm_info_pvts(info), fx, tail(r1), a1);
        let a2 = {
            let __th_1 = head(r2);
            let __th_2 = xa_be_wasm_epi(fx, tail(r2), __th_1);
            let __th_3 = xa_be_wasm_tg_owner_enter(tg, fx, __th_2);
            let __th_4 = xa_obj_wasm_call(nth(0, info), __th_3);
            xa_be_wasm_tg_owner_exit(fx, tail(r2), __th_4)
        };
        cons(a2, tail(r2))
    } else {
        let cr = xa_be_wasm_emit_call_core(nm, tail(args), fx, mc, acc);
        cons(
            xa_be_wasm_guard_ret(tg, nth(2, cr), fx, nth(1, cr), xa_be_wasm_call_legacy(info, nth(0, cr))),
            nth(1, cr)
        )
    }
}

/// Apply an optional return guard to the call result on the stack, then return it.
pub fn xa_be_wasm_guard_ret(tg: Val, pvt: Val, fx: Val, mc: Val, acc: Val) -> Val {
    if (tg.is_none() || pvt.is_none()) {
        xa_be_wasm_ret_after_call(pvt, fx, mc, acc)
    } else {
        let a1 = if (tg == 0) {
            acc
        } else {
            {
                let __th_1 = acc;
                let __th_2 = xa_be_wasm_conv(pvt, 126, __th_1);
                let __th_3 = xa_obj_wasm_i64_const(tg, __th_2);
                xa_obj_wasm_call(nth(0, xa_be_wasm_fn_info("rt_wasm_retguard", mc)), __th_3)
            }
        };
        let __th_1 = a1;
        let __th_2 = xa_obj_wasm_i32_const(1, __th_1);
        let __th_3 = xa_obj_wasm_global_set(xa_be_wasm_g_mvn(), __th_2);
        xa_be_wasm_ret_after_call((if (tg == 0) { pvt } else { 126 }), fx, mc, __th_3)
    }
}

/// Stage a tail-call handoff. The thunk consumes this buffer before the next safepoint.
pub fn xa_be_wasm_stage_tail(args: Val, j: Val, fx: Val, mc: Val, acc: Val) -> Val {
    if args.is_none() {
        cons(acc, mc)
    } else {
        let a0 = xa_be_wasm_addr32("rt_wasm_tail_argv", (8 * j), acc);
        let r = xa_be_wasm_op(head(args), 126, None, fx, mc, a0);
        xa_be_wasm_stage_tail(tail(args), al_wrap((j + 1)), fx, tail(r), xa_obj_wasm_mem(55, 3, 0, head(r)))
    }
}

/// Lower tailcall.clo: true `return_call_indirect` (including O(1) guarded chains), or guarded call + return.
pub fn xa_be_wasm_emit_tailcall_clo(tm: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let args = xa_air_term_args(tm);
    let cargs = tail(args);
    let tg = xa_be_wasm_retguard(xa_air_term_attrs(tm));
    let argc = xa_list_len(cargs);
    let can_tc = (
        (!(al_truthy(&(xa_be_wasm_o(mc, "no-tail-call"))))) &&
        ((argc <= 1024) && (fx.get("res") == vec![126]))
    );
    let tail_p = (if al_truthy(&(can_tc)) { tg.is_none() } else { None });
    let tg_tc = if al_truthy(&(can_tc)) {
        (if (!tg.is_none()) { xa_be_wasm_has_tg_p(mc) } else { None })
    } else {
        None
    };
    let r1 = if (al_truthy(&(tail_p)) || al_truthy(&(tg_tc))) {
        xa_be_wasm_stage_tail(cargs, 0, fx, mc, acc)
    } else {
        xa_be_wasm_stage(cargs, 0, fx, mc, acc)
    };
    let r2 = xa_be_wasm_clo_callee(
        head(args),
        argc,
        (if al_truthy(&(tail_p)) { tail_p } else { tg_tc }),
        fx,
        tail(r1),
        head(r1)
    );
    if al_truthy(&(tail_p)) {
        cons(
            xa_be_wasm_ricall(xa_be_wasm_clo_type(), tail(r2), xa_be_wasm_epi(fx, tail(r2), head(r2))),
            tail(r2)
        )
    } else if al_truthy(&(tg_tc)) {
        let ta = fx.get("ta");
        let ti2 = fx.get("ti2");
        let cty = xa_be_wasm_clo_type();
        cons(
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
    } else {
        cons(
            xa_be_wasm_guard_ret(tg, 126, fx, tail(r2), xa_obj_wasm_call_indirect(xa_be_wasm_clo_type(), head(r2))),
            tail(r2)
        )
    }
}

/// Map a trap kind to its runtime error routine.
pub fn xa_be_wasm_trap_fn(kind: Val) -> Val {
    if (kind == "user_str") {
        "rt_wasm_error_str"
    } else {
        xa_be_a64_trap_label(kind)
    }
}

/// Lower a block's terminator at the outer level of its structured body.
pub fn xa_be_wasm_lower_term(tm: Val, bi: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let op = xa_air_term_op(tm).to_string();
    let args = xa_air_term_args(tm);
    if (op == "jump") {
        xa_be_wasm_edge(head(args), bi, 0, fx, mc, acc)
    } else if (op == "br") {
        xa_be_wasm_emit_br(args, bi, fx, mc, acc)
    } else if (op == "switch") {
        xa_be_wasm_emit_switch(args, bi, 0, fx, mc, acc)
    } else if (op == "ret") {
        let res = fx.get("res");
        if (!pairp(tail(res))) {
            xa_be_wasm_emit_ret(args, fx, mc, acc)
        } else {
            let r = xa_be_wasm_ops(args, res, fx, mc, acc);
            cons(xa_obj_wasm_return(xa_be_wasm_epi(fx, tail(r), head(r))), tail(r))
        }
    } else if ((op == "tailcall") || (op == "tailcall.u")) {
        xa_be_wasm_emit_tailcall(tm, fx, mc, acc)
    } else if (op == "tailcall.rt") {
        xa_be_wasm_emit_tailcall(tm, fx, mc, acc)
    } else if (op == "tailcall.clo") {
        xa_be_wasm_emit_tailcall_clo(tm, fx, mc, acc)
    } else if (op == "trap") {
        let kind = xa_air_v_op_arg1(head(args)).to_string();
        if (kind == "user") {
            let targs = tail(args);
            let r = xa_be_wasm_stage(targs, 0, fx, mc, acc);
            cons(
                {
                    let __th_1 = head(r);
                    let __th_2 = xa_obj_wasm_i64_const(xa_list_len(targs), __th_1);
                    let __th_3 = xa_be_wasm_argv32(fx, __th_2);
                    let __th_4 = xa_obj_wasm_op(173, __th_3);
                    let __th_5 = xa_obj_wasm_call(nth(0, xa_be_wasm_fn_info("rt_b_error", tail(r))), __th_4);
                    xa_obj_wasm_unreachable(__th_5)
                },
                tail(r)
            )
        } else {
            let fnm = xa_be_wasm_trap_fn(kind);
            let info = xa_be_wasm_fn_info(fnm, mc);
            let _ = if info.is_none() {
                panic!("{}", concat("unsupported on wasm32: trap stub ", fnm))
            } else {
                true
            };
            let np = xa_list_len(nth(1, info));
            let r = xa_be_wasm_ops(xa_be_wasm_take_pad(tail(args), np, None), xa_be_wasm_info_pvts(info), fx, mc, acc);
            let a1 = xa_obj_wasm_call(nth(0, info), head(r));
            let a2 = (if xa_be_wasm_info_rvt(info).is_none() { a1 } else { xa_obj_wasm_drop(a1) });
            cons(xa_obj_wasm_unreachable(a2), tail(r))
        }
    } else if (op == "unreachable") {
        cons(
            xa_obj_wasm_unreachable(xa_obj_wasm_call(nth(0, xa_be_wasm_fn_info("rt_err_type", mc)), acc)),
            mc
        )
    } else {
        panic!("{}", concat("unsupported on wasm32: AIR terminator ", op));
    }
}

/// True when a switch edge `bref` has no edge args and a direct Wasm label depth (forward incl. `bi + 1`, or structured loop).
// local
fn xa_be_wasm_sw_direct_p(bref: Val, bi: Val, fx: Val) -> Val {
    let j = xa_be_wasm_edge_idx(bref, fx);
    (xa_air_v_op_arg2(bref).is_none() && ((j > bi) || ((!fx.get("lstack").is_none()) && (j <= bi))))
}

/// Compute the Wasm branch depth of direct switch edge `bref` from block `bi` at extra nesting `d`.
// local
fn xa_be_wasm_sw_depth(bref: Val, bi: Val, d: Val, fx: Val) -> Val {
    let j = xa_be_wasm_edge_idx(bref, fx);
    if (j <= bi) {
        xa_be_wasm_scfg_depth(sym("loop"), j, d, fx.get("lstack"))
    } else {
        xa_be_wasm_fwd_depth(bi, j, d, fx)
    }
}

/// Scan switch arms for `br_table` eligibility: returns `(list km min-k max-k)` or nil.
// local
fn xa_be_wasm_sw_scan(arms: Val, valp: Val, bi: Val, fx: Val, km: Val, lo: Val, hi: Val) -> Val {
    if arms.is_none() {
        if ((km.len() >= 4) &&
            (!lo.is_none()) &&
            (!hi.is_none()) &&
            ((hi - lo) <= 255) &&
            ((hi - lo) <= al_wrap((3 * km.len())))) {
            vec![km, lo, hi]
        } else {
            None
        }
    } else {
        let arm = head(arms);
        let key = xa_air_v_op_arg1(arm);
        let bref = xa_air_v_op_arg2(arm);
        if (numberp(key) &&
            (!f64p(key)) &&
            ((!al_truthy(&(valp))) || al_truthy(&(xa_be_a64_fixnum_fits(key)))) &&
            al_truthy(&(xa_be_wasm_sw_direct_p(bref, bi, fx)))) {
            let km2 = (if km.get(key).is_none() { map_put(km, key, bref) } else { km });
            let lo2 = (if (lo.is_none() || (key < lo)) { key } else { lo });
            let hi2 = (if (hi.is_none() || (key > hi)) { key } else { hi });
            xa_be_wasm_sw_scan(tail(arms), valp, bi, fx, km2, lo2, hi2)
        } else {
            None
        }
    }
}

/// Build dense `br_table` depth list for keys `k .. hi` in order, using `def-d` for gaps.
// local
fn xa_be_wasm_sw_depths(k: Val, hi: Val, km: Val, bi: Val, d2: Val, def_d: Val, fx: Val, acc: Val) -> Val {
    if (k > hi) {
        reverse(acc)
    } else {
        let bref = km.get(k);
        let dp = (if bref.is_none() { def_d } else { xa_be_wasm_sw_depth(bref, bi, d2, fx) });
        xa_be_wasm_sw_depths((k + 1), hi, km, bi, d2, def_d, fx, cons(dp, acc))
    }
}

/// Emit O(1) `br_table` dispatch for dense integer or tagged-fixnum `switch` (using `i64.rotr 3` for `val` tags).
// local
fn xa_be_wasm_sw_emit_table(scrut: Val, valp: Val, plan: Val, dflt: Val, bi: Val, d: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let km = nth(0, plan);
    let lo = nth(1, plan);
    let hi = nth(2, plan);
    let span = (hi - lo);
    let dir_def = xa_be_wasm_sw_direct_p(dflt, bi, fx);
    let d2 = (if al_truthy(&(dir_def)) { d } else { al_wrap((d + 1)) });
    let def_d = (if al_truthy(&(dir_def)) { xa_be_wasm_sw_depth(dflt, bi, d, fx) } else { 0 });
    let depths = xa_be_wasm_sw_depths(lo, hi, km, bi, d2, def_d, fx, None);
    let ta = fx.get("ta");
    let a0 = (if al_truthy(&(dir_def)) { acc } else { xa_obj_wasm_block(64, acc) });
    let r0 = xa_be_wasm_op(scrut, 126, None, fx, mc, a0);
    let base = (if al_truthy(&(valp)) { (lo * 8) } else { lo });
    let a1 = (if (base == 0) { head(r0) } else { cons(125, xa_obj_wasm_i64_const(base, head(r0))) });
    let a2 = (if al_truthy(&(valp)) { cons(138, xa_obj_wasm_i64_const(3, a1)) } else { a1 });
    let a3 = xa_be_wasm_asm(
        a2,
        ltee(ta),
        i64(span),
        op(86),
        xa_obj_wasm_br_if(def_d),
        lget(ta),
        op(167),
        xa_obj_wasm_br_table(depths, def_d)
    );
    if al_truthy(&(dir_def)) {
        cons(a3, tail(r0))
    } else {
        xa_be_wasm_edge(dflt, bi, d, fx, tail(r0), xa_obj_wasm_end(a3))
    }
}

/// Lower `switch scrut arm... default`: O(1) `br_table` for dense integer/fixnum tables, else compare chain.
pub fn xa_be_wasm_emit_switch(args: Val, bi: Val, d: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let scrut = head(args);
    let rev_rest = reverse(tail(args));
    let dflt = head(rev_rest);
    let arms = reverse(tail(rev_rest));
    let valp = (xa_be_wasm_opty(scrut, fx) == "val");
    let plan = xa_be_wasm_sw_scan(arms, valp, bi, fx, HashMap::new(), None, None);
    if (!plan.is_none()) {
        xa_be_wasm_sw_emit_table(scrut, valp, plan, dflt, bi, d, fx, mc, acc)
    } else {
        xa_be_wasm_switch_arms(scrut, valp, arms, dflt, bi, d, fx, mc, acc)
    }
}

/// Emit each switch arm test (direct `br_if` when arm has no edge args), then the default edge.
pub fn xa_be_wasm_switch_arms(scrut: Val, valp: Val, arms: Val, dflt: Val, bi: Val, d: Val, fx: Val, mc: Val, acc: Val) -> Val {
    if arms.is_none() {
        xa_be_wasm_edge(dflt, bi, d, fx, mc, acc)
    } else {
        let arm = head(arms);
        let key = xa_air_v_op_arg1(arm);
        let bref = xa_air_v_op_arg2(arm);
        let r0 = xa_be_wasm_op(scrut, 126, None, fx, mc, acc);
        let r1 = (if stringp(key) { xa_be_wasm_sym_const(key, tail(r0), head(r0)) } else { (if al_truthy(&(valp)) { xa_be_wasm_int_val(key, tail(r0), head(r0)) } else { cons(xa_obj_wasm_i64_const(key, head(r0)), tail(r0)) }) });
        if al_truthy(&(xa_be_wasm_brif_p(bref, bi, fx))) {
            xa_be_wasm_switch_arms(scrut, valp, tail(arms), dflt, bi, d, fx, tail(r1), xa_be_wasm_brif(bref, bi, d, fx, cons(81, head(r1))))
        } else {
            let r2 = xa_be_wasm_edge(bref, bi, al_wrap((d + 1)), fx, tail(r1), xa_obj_wasm_if(64, cons(81, head(r1))));
            xa_be_wasm_switch_arms(scrut, valp, tail(arms), dflt, bi, d, fx, tail(r2), xa_obj_wasm_end(head(r2)))
        }
    }
}

/// Ops the lowering dispatcher implements (used by the fail-closed pre-scan).
pub fn xa_be_wasm_op_supported_p(op: Val) -> Val {
    if (op == "h.const") {
        true
    } else {
        if (op == "h.refine") {
            true
        } else {
            if (op == "h.clo.new") {
                true
            } else {
                if (op == "h.arena.enter") {
                    true
                } else {
                    if (op == "h.arena.exit") {
                        true
                    } else {
                        if (op == "h.mv.call") {
                            true
                        } else {
                            if (op == "call") {
                                true
                            } else {
                                if (op == "call.u") {
                                    true
                                } else {
                                    if (op == "call.rt") {
                                        true
                                    } else {
                                        if (op == "call.clo") {
                                            true
                                        } else {
                                            if (op == "call.ext") {
                                                true
                                            } else {
                                                if (op == "call.ext.raw") {
                                                    true
                                                } else {
                                                    if (op == "v.load") {
                                                        true
                                                    } else {
                                                        if (op == "v.store") {
                                                            true
                                                        } else {
                                                            if (op == "v.zeroupper") {
                                                                true
                                                            } else {
                                                                al_or(
                                                                    xa_be_wasm_simd_op_p(op),
                                                                    || (
                                                                        (op.len() >= 2) &&
                                                                        (
                                                                            ((&op[0..2] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "l.") &&
                                                                            (
                                                                                (!xa_air_op_info(op).is_none()) &&
                                                                                (
                                                                                    (!(op == "l.alloca.dyn")) &&
                                                                                    ((!(op == "l.load.vol")) && ((!(op == "l.store.vol")) && (!(op == "l.isa"))))
                                                                                )
                                                                            )
                                                                        )
                                                                    )
                                                                )
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

/// Return an "unsupported on wasm32" message for the first unsupported construct of a function, or nil.
pub fn xa_be_wasm_fn_unsup(fn_: Val, mc: Val) -> Val {
    let blks = xa_air_fn_blocks(fn_);
    xa_be_wasm_unsup_blks(blks, 0, xa_air_v_nblks(blks), mc)
}

/// Scan blocks for unsupported constructs.
pub fn xa_be_wasm_unsup_blks(blks: Val, i: Val, n: Val, mc: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let b = xa_air_v_blk_at(blks, i);
        let insts = xa_air_blk_insts(b);
        let m1 = xa_be_wasm_unsup_insts(insts, 0, xa_air_v_ninsts(insts), mc);
        if (!m1.is_none()) {
            m1
        } else {
            let m2 = xa_be_wasm_unsup_term(xa_air_blk_term(b), mc);
            if (!m2.is_none()) {
                m2
            } else {
                xa_be_wasm_unsup_blks(blks, al_wrap((i + 1)), n, mc)
            }
        }
    }
}

/// Format a user-facing reason for calling a native-only runtime routine on wasm32.
pub fn xa_be_wasm_unsup_rt_msg(nm: Val, kind: Val) -> Val {
    if (nm == "rt_b_xa_try") {
        "xa-try"
    } else {
        concat(kind, " to native-only routine ", nm.to_string())
    }
}

/// Scan instructions for unsupported constructs.
pub fn xa_be_wasm_unsup_insts(insts: Val, i: Val, n: Val, mc: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        let m = (if (!al_truthy(&(xa_be_wasm_op_supported_p(op)))) { concat("AIR-L op ", op) } else { (if (al_truthy(&(xa_be_wasm_vop_p(op))) &&
            (!(op == "v.zeroupper")) &&
            al_truthy(&(xa_be_wasm_o(mc, "no-simd")))) { concat("SIMD op ", op, " under --wasm-no-simd") } else { (if (al_truthy(&(xa_be_wasm_vop_p(op))) &&
            al_truthy(&(xa_be_wasm_v_wide_p(op, args, xa_air_inst_dsts(ins))))) { concat(op, " of a vector that is not 128 bits wide") } else { (if ((op == "l.fence") && al_truthy(&(xa_air_v_io_fence_ord(args, xa_air_inst_attrs(ins))))) { "native hardware I/O fence" } else { (if (op == "call.ext.raw") { concat("native-only call.ext.raw ", xa_air_v_op_arg1(head(args)).to_string()) } else { (if (op == "call.ext") { {
            let s = xa_air_v_op_arg1(head(args)).to_string();
            let imp = mc.get("imports").get(s);
            if (imp.is_none() ||
                (!(xa_air_v_op_arg1(nth(1, args)) == 0)) ||
                (!(xa_list_len(tail(tail(args))) == xa_list_len(nth(1, imp))))) {
                concat("undeclared or mismatched host import ", s)
            } else {
                None
            }
        } } else { (if ((op == "call") || (op == "call.u") || (op == "call.rt")) { {
            let nm = xa_air_v_callee_name(args);
            if (xa_be_wasm_fn_info(nm, mc)).is_none() {
                xa_be_wasm_unsup_rt_msg(nm, "call")
            } else {
                None
            }
        } } else { (if (op == "l.sym.addr") { {
            let s = xa_air_v_op_arg1(head(args)).to_string();
            if ((xa_be_wasm_code_lbl_name(s, mc)).is_none() &&
                (!(al_truthy(&(xa_be_wasm_data_lbl_known_p(s, mc)))))) {
                concat("address of native-only symbol ", s)
            } else {
                None
            }
        } } else { (if ((op == "h.clo.new") && tail(args).is_none()) { if (xa_be_x64_clo_lbl(xa_air_v_callee_name(args), mc.get("flm-any"))).is_none() {
            concat("closure of ", xa_air_v_callee_name(args))
        } else {
            None
        } } else { None }) }) }) }) }) }) }) }) });
        if (!m.is_none()) {
            m
        } else {
            xa_be_wasm_unsup_insts(insts, al_wrap((i + 1)), n, mc)
        }
    }
}

/// Scan a terminator for unsupported constructs.
pub fn xa_be_wasm_unsup_term(tm: Val, mc: Val) -> Val {
    if tm.is_none() {
        None
    } else {
        let op = xa_air_term_op(tm).to_string();
        let args = xa_air_term_args(tm);
        if ((op == "jump") ||
            (op == "br") ||
            (op == "switch") ||
            (op == "ret") ||
            (op == "unreachable") ||
            (op == "tailcall.clo")) {
            None
        } else if ((op == "tailcall") || (op == "tailcall.u") || (op == "tailcall.rt")) {
            let nm = xa_air_v_callee_name(args);
            if (xa_be_wasm_fn_info(nm, mc)).is_none() {
                xa_be_wasm_unsup_rt_msg(nm, "tail call")
            } else {
                None
            }
        } else if (op == "trap") {
            let kind = xa_air_v_op_arg1(head(args)).to_string();
            if ((kind == "user") || (!((xa_be_wasm_fn_info(xa_be_wasm_trap_fn(kind), mc)).is_none()))) {
                None
            } else {
                concat("trap stub ", xa_be_wasm_trap_fn(kind))
            }
        } else {
            concat("AIR terminator ", op)
        }
    }
}

/// Is `s` a data label the image will define (runtime/user data, cmod-interned labels, or wasm pseudo labels)?
pub fn xa_be_wasm_data_lbl_known_p(s: Val, mc: Val) -> Val {
    (!mc.get("data-lbls").get(s).is_none())
}

/// Assign wasm locals: params first, then block params and instruction destinations, returning (loc lvt next ltypes-rev).
pub fn xa_be_wasm_assign_locals(blks: Val, i: Val, n: Val, loc: Val, lvt: Val, next: Val, lts: Val) -> Val {
    if (i >= n) {
        vec![loc, lvt, next, lts]
    } else {
        let b = xa_air_v_blk_at(blks, i);
        let r1 = if (i == 0) {
            vec![loc, lvt, next, lts]
        } else {
            xa_be_wasm_assign_params(xa_air_blk_params(b), loc, lvt, next, lts)
        };
        let insts = xa_air_blk_insts(b);
        let r2 = xa_be_wasm_assign_dsts(insts, 0, xa_air_v_ninsts(insts), nth(0, r1), nth(1, r1), nth(2, r1), nth(3, r1));
        xa_be_wasm_assign_locals(blks, al_wrap((i + 1)), n, nth(0, r2), nth(1, r2), nth(2, r2), nth(3, r2))
    }
}

/// Assign locals to block parameters.
pub fn xa_be_wasm_assign_params(ps: Val, loc: Val, lvt: Val, next: Val, lts: Val) -> Val {
    if ps.is_none() {
        vec![loc, lvt, next, lts]
    } else {
        let nm = xa_air_v_param_name(head(ps));
        let vt = xa_be_wasm_vt(xa_air_v_param_type(head(ps)));
        if (!loc.get(nm).is_none()) {
            xa_be_wasm_assign_params(tail(ps), loc, lvt, next, lts)
        } else {
            xa_be_wasm_assign_params(tail(ps), map_put(loc, nm, next), map_put(lvt, nm, vt), al_wrap((next + 1)), cons(vt, lts))
        }
    }
}

/// Assign locals to instruction destinations of a block.
pub fn xa_be_wasm_assign_dsts(insts: Val, i: Val, n: Val, loc: Val, lvt: Val, next: Val, lts: Val) -> Val {
    if (i >= n) {
        vec![loc, lvt, next, lts]
    } else {
        let r = xa_be_wasm_assign_dlist(xa_air_inst_dsts(xa_air_v_inst_at(insts, i)), loc, lvt, next, lts);
        xa_be_wasm_assign_dsts(insts, al_wrap((i + 1)), n, nth(0, r), nth(1, r), nth(2, r), nth(3, r))
    }
}

/// Assign locals to one destination list.
pub fn xa_be_wasm_assign_dlist(ds: Val, loc: Val, lvt: Val, next: Val, lts: Val) -> Val {
    if ds.is_none() {
        vec![loc, lvt, next, lts]
    } else {
        let nm = xa_air_v_dst_name(head(ds));
        let vt = xa_be_wasm_vt(xa_air_v_param_type(head(ds)));
        if (!loc.get(nm).is_none()) {
            xa_be_wasm_assign_dlist(tail(ds), loc, lvt, next, lts)
        } else {
            xa_be_wasm_assign_dlist(tail(ds), map_put(loc, nm, next), map_put(lvt, nm, vt), al_wrap((next + 1)), cons(vt, lts))
        }
    }
}

/// Seed param locals (function params, aliased by the entry block's parameter names).
pub fn xa_be_wasm_seed_params(fps: Val, eps: Val, i: Val, loc: Val, lvt: Val) -> Val {
    if fps.is_none() {
        cons(loc, lvt)
    } else {
        let vt = xa_be_wasm_vt(xa_air_v_param_type(head(fps)));
        let l1 = map_put(loc, xa_air_v_param_name(head(fps)), i);
        let v1 = map_put(lvt, xa_air_v_param_name(head(fps)), vt);
        let l2 = (if pairp(eps) { map_put(l1, xa_air_v_param_name(head(eps)), i) } else { l1 });
        let v2 = (if pairp(eps) { map_put(v1, xa_air_v_param_name(head(eps)), vt) } else { v1 });
        xa_be_wasm_seed_params(tail(fps), (if pairp(eps) { tail(eps) } else { None }), al_wrap((i + 1)), l2, v2)
    }
}

/// Peak stage-slot need of one instruction.
pub fn xa_be_wasm_inst_stage(ins: Val, mc: Val) -> Val {
    let op = xa_air_inst_op(ins).to_string();
    let args = xa_air_inst_args(ins);
    if ((op == "call.clo") || (op == "h.mv.call")) {
        al_wrap((xa_list_len(args) - 1))
    } else if ((op == "call.rt") || (op == "call") || (op == "call.u")) {
        if al_truthy(&(xa_be_wasm_variadic_p(xa_air_v_callee_name(args), mc))) {
            al_wrap((xa_list_len(args) - 1))
        } else {
            0
        }
    } else if (op == "h.arena.exit") {
        if (xa_list_len(xa_air_inst_dsts(ins)) > 1) {
            xa_list_len(args)
        } else {
            0
        }
    } else {
        0
    }
}

/// Peak stage-slot need of a terminator.
pub fn xa_be_wasm_term_stage(tm: Val, mc: Val) -> Val {
    if tm.is_none() {
        0
    } else {
        let op = xa_air_term_op(tm).to_string();
        let args = xa_air_term_args(tm);
        if (op == "tailcall.clo") {
            al_wrap((xa_list_len(args) - 1))
        } else if ((op == "tailcall.rt") || (op == "tailcall") || (op == "tailcall.u")) {
            if al_truthy(&(xa_be_wasm_variadic_p(xa_air_v_callee_name(args), mc))) {
                al_wrap((xa_list_len(args) - 1))
            } else {
                0
            }
        } else if ((op == "trap") && (xa_air_v_op_arg1(head(args)).to_string() == "user")) {
            al_wrap((xa_list_len(args) - 1))
        } else {
            0
        }
    }
}

/// True when terminator `tm` lowers to a Wasm `call`/`call_indirect` (not `return_call*`) that keeps the caller's
/// engine frame live on the native stack (under `--wasm-no-tail-call`, retguard, return-valtype mismatch, variadic
/// callee, or `tailcall.clo` with >1024 args / non-i64 return).
pub fn xa_be_wasm_term_calls_p(tm: Val, fn_res: Val, mc: Val) -> Val {
    if tm.is_none() {
        None
    } else {
        let op = xa_air_term_op(tm).to_string();
        if ((op == "tailcall") || (op == "tailcall.u") || (op == "tailcall.rt")) {
            let nm = xa_air_v_callee_name(xa_air_term_args(tm));
            let info = (if stringp(nm) { xa_be_wasm_fn_info(nm, mc) } else { None });
            let tg = xa_be_wasm_retguard(xa_air_term_attrs(tm));
            (!((!(al_truthy(&(xa_be_wasm_o(mc, "no-tail-call"))))) &&
                (!info.is_none()) &&
                tg.is_none() &&
                (fn_res == xa_be_wasm_info_rvts(info)) &&
                (!(al_truthy(&(xa_be_wasm_variadic_p(nm, mc)))))))
        } else if (op == "tailcall.clo") {
            let args = xa_air_term_args(tm);
            let tg = xa_be_wasm_retguard(xa_air_term_attrs(tm));
            let argc = al_wrap((xa_list_len(args) - 1));
            al_or(
                xa_be_wasm_o(mc, "no-tail-call"),
                || ((!tg.is_none()) || ((argc > 1024) || (!(fn_res == vec![126]))))
            )
        } else {
            None
        }
    }
}

/// Scan a function for stage need, alloca offsets (16-byte aligned), fp.get use and non-tail calls:
/// (S R alloca-map fp-p calls-p).
pub fn xa_be_wasm_scan_fn(blks: Val, i: Val, n: Val, fn_res: Val, mc: Val, s: Val, r: Val, am: Val, fpp: Val, cp: Val) -> Val {
    if (i >= n) {
        vec![s, r, am, fpp, cp]
    } else {
        let b = xa_air_v_blk_at(blks, i);
        let insts = xa_air_blk_insts(b);
        let tm = xa_air_blk_term(b);
        let res = xa_be_wasm_scan_insts(insts, 0, xa_air_v_ninsts(insts), mc, s, r, am, fpp, cp);
        let s2 = {
            let ts = xa_be_wasm_term_stage(tm, mc);
            if (ts > nth(0, res)) {
                ts
            } else {
                nth(0, res)
            }
        };
        let cp2 = al_or(nth(4, res), || xa_be_wasm_term_calls_p(tm, fn_res, mc));
        xa_be_wasm_scan_fn(blks, al_wrap((i + 1)), n, fn_res, mc, s2, nth(1, res), nth(2, res), nth(3, res), cp2)
    }
}

/// Shadow-stack bytes a function that makes calls reserves for its own engine frame: 10 bytes per wasm param or local
/// plus 128, 16-aligned. V8's baseline frames measure about 8.3 bytes per local, so the 960 KiB above the red zone
/// holds less recursion than V8's default 984 KiB stack, and deep Alien recursion raises the recoverable Stack overflow
/// error before the engine could raise an uncatchable RangeError that skips every export-c cleanup.
pub fn xa_be_wasm_native_reserve(nvars: Val) -> Val {
    xa_be_wasm_align(al_wrap((al_wrap((10 * nvars)) + 128)), 16)
}

/// Scan blocks `i..n-1` of a `nogc` function for bounded-depth `nat-leaf` eligibility given already-proven `ok-callees`:
/// returns `(ok-p . tail-callees)`. Every non-tail call must target a noreturn trap, `rt_wasm_*`, or `ok-callees`.
// local
fn xa_be_wasm_nl_blk_calls_ok_p(insts: Val, i: Val, n: Val, ok_callees: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        if (!al_truthy(&(xa_be_a64_ev_call_op_p(op)))) {
            xa_be_wasm_nl_blk_calls_ok_p(insts, al_wrap((i + 1)), n, ok_callees)
        } else {
            let nm = if ((op == "call") || (op == "call.u") || (op == "call.rt")) {
                xa_air_v_callee_name(xa_air_inst_args(ins))
            } else {
                None
            };
            if (stringp(nm) &&
                (((!ok_callees.is_none()) && (!ok_callees.get(nm).is_none())) ||
                    ((op == "call.rt") &&
                        (al_truthy(&(xa_be_a64_csp_ev_noreturn_p(nm))) ||
                            ((nm.len() >= 8) &&
                                ((&nm[0..8] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "rt_wasm_") &&
                                (!(nm == "rt_wasm_retguard")) &&
                                (!(nm == "rt_wasm_retguard_state"))))))) {
                xa_be_wasm_nl_blk_calls_ok_p(insts, al_wrap((i + 1)), n, ok_callees)
            } else {
                None
            }
        }
    }
}

/// Scan blocks `i..n-1` of a `nogc` function for `nat-leaf` eligibility: returns `(ok-p . tail-callees)`.
// local
fn xa_be_wasm_nl_scan_blks(blks: Val, i: Val, n: Val, known: Val, ok_callees: Val, ok: Val, tc: Val) -> Val {
    if ((!al_truthy(&(ok))) || (i >= n)) {
        cons(ok, tc)
    } else {
        let b = xa_air_v_blk_at(blks, i);
        let insts = xa_air_blk_insts(b);
        if (!(al_truthy(&(xa_be_wasm_nl_blk_calls_ok_p(insts, 0, xa_air_v_ninsts(insts), ok_callees))))) {
            cons(None, None)
        } else {
            let tm = xa_air_blk_term(b);
            let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
            if ((top == "tailcall") || (top == "tailcall.u") || (top == "tailcall.rt")) {
                let nm = xa_air_v_callee_name(xa_air_term_args(tm));
                if (!stringp(nm)) {
                    cons(None, None)
                } else if ((top == "tailcall.rt") && al_truthy(&(xa_be_a64_csp_ev_noreturn_p(nm)))) {
                    xa_be_wasm_nl_scan_blks(blks, al_wrap((i + 1)), n, known, ok_callees, ok, tc)
                } else if (!known.get(nm).is_none()) {
                    xa_be_wasm_nl_scan_blks(blks, al_wrap((i + 1)), n, known, ok_callees, ok, cons(nm, tc))
                } else {
                    cons(None, None)
                }
            } else if ((top == "jump") ||
                (top == "br") ||
                (top == "br.cond") ||
                (top == "switch") ||
                (top == "trap") ||
                (top == "unreachable") ||
                (top == "ret") ||
                (top == "ret.u")) {
                xa_be_wasm_nl_scan_blks(blks, al_wrap((i + 1)), n, known, ok_callees, ok, tc)
            } else {
                cons(None, None)
            }
        }
    }
}

/// Seed `nat-leaf` candidate map and reverse tail-call edges over all functions `fns` for one bounded-depth layer.
// local
fn xa_be_wasm_nl_seed(fns: Val, nogc: Val, ok_callees: Val, bad: Val, rev: Val) -> Val {
    if fns.is_none() {
        cons(bad, rev)
    } else {
        let f = head(fns);
        let nm = xa_air_fn_name(f);
        if nogc.get(nm).is_none() {
            xa_be_wasm_nl_seed(tail(fns), nogc, ok_callees, cons(nm, bad), rev)
        } else {
            let blks = xa_air_fn_blocks(f);
            let r = xa_be_wasm_nl_scan_blks(blks, 0, xa_air_v_nblks(blks), nogc, ok_callees, true, None);
            if al_truthy(&(head(r))) {
                xa_be_wasm_nl_seed(tail(fns), nogc, ok_callees, bad, xa_be_wasm_gc_add_callers(tail(r), nm, rev))
            } else {
                xa_be_wasm_nl_seed(tail(fns), nogc, ok_callees, cons(nm, bad), rev)
            }
        }
    }
}

/// Compute one bounded-depth `nat-leaf` layer from already-proven lower-layer set `ok-callees`.
// local
fn xa_be_wasm_nl_layer(fns: Val, nogc: Val, ok_callees: Val) -> Val {
    let sd = xa_be_wasm_nl_seed(fns, nogc, ok_callees, None, HashMap::new());
    let bad_m = xa_be_wasm_gc_close(head(sd), tail(sd), HashMap::new());
    xa_be_wasm_gc_complement(fns, bad_m, HashMap::new())
}

/// Compute the inter-procedural bounded-depth `nat-leaf` set: `nogc` functions executing in O(1) engine stack depth
/// (acyclic non-tail call DAG of depth <= 2, closed under tailcalls). Callers calling only `nat-leaf` need no stack guard.
pub fn xa_be_wasm_nat_leaf_set(fns: Val, nogc: Val) -> Val {
    let __th_1 = xa_be_wasm_nl_layer(fns, nogc, HashMap::new());
    let __th_2 = xa_be_wasm_nl_layer(fns, nogc, __th_1);
    xa_be_wasm_nl_layer(fns, nogc, __th_2)
}

/// Scan instructions of one block (see xa-be-wasm-scan-fn).
pub fn xa_be_wasm_scan_insts(insts: Val, i: Val, n: Val, mc: Val, s: Val, r: Val, am: Val, fpp: Val, cp: Val) -> Val {
    if (i >= n) {
        vec![s, r, am, fpp, cp]
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let st = xa_be_wasm_inst_stage(ins, mc);
        let s1 = (if (st > s) { st } else { s });
        let alloca_p = (op == "l.alloca");
        let asz = if al_truthy(&(alloca_p)) {
            {
                let a0 = head(xa_air_inst_args(ins));
                xa_be_wasm_align(
                    (if al_eq(xa_air_v_op_tag(a0), sym("imm-i")) { xa_air_v_op_arg1(a0) } else { 8 }),
                    16
                )
            }
        } else {
            0
        };
        let am1 = if al_truthy(&(alloca_p)) {
            map_put(am, xa_air_v_dst_name(head(xa_air_inst_dsts(ins))), r)
        } else {
            am
        };
        xa_be_wasm_scan_insts(insts, al_wrap((i + 1)), n, mc, s1, al_wrap((r + asz)), am1, (if al_truthy(&(fpp)) { fpp } else { (op == "l.fp.get") }), (if al_truthy(&(cp)) { cp } else { xa_be_a64_ev_call_op_p(op) }))
    }
}

/// Map block index -> parameter names (entry block uses its own parameter names, aliased to function params).
pub fn xa_be_wasm_bparams(blks: Val, i: Val, n: Val, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        xa_be_wasm_bparams(blks, al_wrap((i + 1)), n, map_put(m, i, xa_be_x64_leaf_names(xa_air_blk_params(xa_air_v_blk_at(blks, i)), None)))
    }
}

/// Mark forward targets that need a label and backward targets that need a dispatcher case, excluding entry.
pub fn xa_be_wasm_label_targets(succs: Val, i: Val, min_j: Val, marks: Val, back: Val) -> Val {
    if succs.is_none() {
        cons(marks, back)
    } else {
        let j = head(succs);
        if (j <= i) {
            xa_be_wasm_label_targets(tail(succs), i, min_j, (if (j == 0) { marks } else { map_put(marks, j, true) }), map_put(back, j, true))
        } else if (j >= min_j) {
            xa_be_wasm_label_targets(tail(succs), i, min_j, map_put(marks, j, true), back)
        } else {
            xa_be_wasm_label_targets(tail(succs), i, min_j, marks, back)
        }
    }
}

/// Ignore normal fallthroughs and native 2-block loop bodies. An immediate successor of a switch can still be the target of a nested arm.
pub fn xa_be_wasm_label_marks(blks: Val, infos: Val, nlb: Val, i: Val, n: Val, layout: Val) -> Val {
    if (i >= n) {
        layout
    } else if (!nlb.get(i).is_none()) {
        xa_be_wasm_label_marks(blks, infos, nlb, al_wrap((i + 1)), n, layout)
    } else {
        let tm = xa_air_blk_term(xa_air_v_blk_at(blks, i));
        let min_j = if ((!tm.is_none()) && (xa_air_term_op(tm).to_string() == "switch")) {
            al_wrap((i + 1))
        } else {
            al_wrap((i + 2))
        };
        xa_be_wasm_label_marks(blks, infos, nlb, al_wrap((i + 1)), n, xa_be_wasm_label_targets(nth(0, infos.get(i)), i, min_j, head(layout), tail(layout)))
    }
}

/// Map each block to the prefix count of used labels through its entry.
pub fn xa_be_wasm_label_levels(marks: Val, i: Val, n: Val, level: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let level1 = (if marks.get(i).is_none() { level } else { al_wrap((level + 1)) });
        xa_be_wasm_label_levels(marks, al_wrap((i + 1)), n, level1, map_put(acc, i, level1))
    }
}

/// Assign compact PCs to actual backward targets. The extra innermost block gives entry label depth 0.
pub fn xa_be_wasm_dispatch_plan(back: Val, levels: Val, i: Val, n: Val, pc: Val, routes: Val, depths: Val) -> Val {
    if (i >= n) {
        cons(routes, reverse(depths))
    } else if ((i == 0) || (!back.get(i).is_none())) {
        xa_be_wasm_dispatch_plan(back, levels, al_wrap((i + 1)), n, al_wrap((pc + 1)), map_put(routes, i, pc), cons(levels.get(i), depths))
    } else {
        xa_be_wasm_dispatch_plan(back, levels, al_wrap((i + 1)), n, pc, routes, depths)
    }
}

/// True when any instruction in block `insts` is a catch/try handler op requiring local-based frame epilogues.
pub fn xa_be_wasm_insts_has_hnd_p(insts: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let op = (xa_air_inst_op(xa_air_v_inst_at(insts, i))).to_string();
        if ((op == "h.catch.enter") ||
            (op == "h.catch.exit") ||
            (op == "l.catch.enter") ||
            (op == "h.try") ||
            (op == "l.try")) {
            true
        } else {
            xa_be_wasm_insts_has_hnd_p(insts, al_wrap((i + 1)), n)
        }
    }
}

/// True when any block in `blks` is a catch handler or contains a catch/try handler instruction.
pub fn xa_be_wasm_fn_has_hnd_p(blks: Val, bi: Val, nb: Val) -> Val {
    if (bi >= nb) {
        None
    } else {
        let blk = xa_air_v_blk_at(blks, bi);
        let insts = xa_air_blk_insts(blk);
        if (al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))) ||
            al_truthy(&(xa_be_wasm_insts_has_hnd_p(insts, 0, xa_air_v_ninsts(insts))))) {
            true
        } else {
            xa_be_wasm_fn_has_hnd_p(blks, al_wrap((bi + 1)), nb)
        }
    }
}

/// Build the function context map (locals, liveness, slots, frame layout, structured CFG, bounds plan) for an AIR fn.
pub fn xa_be_wasm_mk_fx(fn_: Val, dm: Val, flm: Val, rt_p: Val, mc: Val) -> Val {
    let blks0 = xa_air_fn_blocks(fn_);
    let nb0 = xa_air_v_nblks(blks0);
    let has_hnd = xa_be_wasm_fn_has_hnd_p(blks0, 0, nb0);
    let scfg = xa_be_wasm_scfg_plan(blks0, nb0, has_hnd);
    let blks = (if scfg.is_none() { blks0 } else { nth(0, scfg) });
    let nb = xa_air_v_nblks(blks);
    let valtbl = xa_air_fn_valtbl(fn_);
    let fps = xa_air_fn_params(fn_);
    let np = xa_list_len(fps);
    let eps = (if (nb > 0) { xa_air_blk_params(xa_air_v_blk_at(blks, 0)) } else { None });
    let sp = xa_be_wasm_seed_params(fps, eps, 0, HashMap::new(), HashMap::new());
    let al = xa_be_wasm_assign_locals(blks, 0, nb, head(sp), tail(sp), np, None);
    let next = nth(2, al);
    let uses = xa_be_wasm_kconst_uses(blks, 0, nb, HashMap::new());
    let kcs = xa_be_wasm_kconst_map(blks, nb, nth(1, al), dm);
    let kc = head(kcs);
    let lvtbl = if (tail(kcs).len() == 0) {
        valtbl
    } else {
        xa_be_wasm_kconst_valtbl(map_keys(tail(kcs)), valtbl)
    };
    let cfg = xa_be_wasm_cfg_info(blks, lvtbl);
    let infos = nth(2, cfg);
    let nloops = if scfg.is_none() {
        xa_be_wasm_nloops(blks, infos, nth(1, cfg), nb)
    } else {
        cons(HashMap::new(), HashMap::new())
    };
    let layout = if scfg.is_none() {
        xa_be_wasm_label_marks(blks, infos, tail(nloops), 0, nb, cons(HashMap::new(), HashMap::new()))
    } else {
        cons(nth(2, scfg), HashMap::new())
    };
    let levels = if scfg.is_none() {
        xa_be_wasm_label_levels(head(layout), 0, nb, 0, HashMap::new())
    } else {
        HashMap::new()
    };
    let back = tail(layout);
    let entry_only = ((!scfg.is_none()) || al_eq(back.len(), (if back.get(0).is_none() { 0 } else { 1 })));
    let dispatch = if al_truthy(&(entry_only)) {
        None
    } else {
        xa_be_wasm_dispatch_plan(back, levels, 0, nb, 0, HashMap::new(), None)
    };
    let livein = xa_be_wasm_live_fix(infos, HashMap::new(), nb);
    let across = xa_be_wasm_across_all(blks, infos, livein, 0, nb, lvtbl, mc.get("nogc"), HashMap::new());
    let sl = xa_be_wasm_assign_slots(map_keys(across), across, HashMap::new(), 0);
    let bparams = xa_be_wasm_bparams(blks, 0, nb, HashMap::new());
    let ssync0 = xa_be_wasm_ssync_skip(blks, infos, nb, across, bparams, head(sl));
    let rskip0 = if al_truthy(&(has_hnd)) {
        HashMap::new()
    } else {
        xa_be_wasm_rskip_plan(blks, nb, across, ssync0)
    };
    let ilb = (if scfg.is_none() { None } else { nth(4, scfg) });
    let srm = xa_be_wasm_slot_res_map_opt(head(sl), across, rskip0, uses, blks, ilb, xa_be_wasm_o(mc, "compact"));
    let vpair = xa_be_wasm_vpair_plan(blks, nb, nth(1, al), valtbl, uses, srm, head(sl));
    let mchk = xa_be_wasm_mchk_plan(blks, infos, nb, scfg, xa_be_wasm_mc_nogrow(mc), valtbl, head(vpair));
    let use_tlim8 = (
        (!(al_truthy(&(xa_be_wasm_o(mc, "compact"))))) &&
        ((!al_truthy(&(rt_p))) && ((!ilb.is_none()) && (ilb.len() > 0)))
    );
    let k = tail(sl);
    let fn_nm = xa_air_fn_name(fn_);
    let rets = xa_air_fn_rets(fn_);
    let fn_res = {
        let info = (if mc.get("fns").is_none() { None } else { xa_be_wasm_fn_info(fn_nm, mc) });
        if info.is_none() {
            xa_be_wasm_res_vts(rets)
        } else {
            xa_be_wasm_info_rvts(info)
        }
    };
    let scan = xa_be_wasm_scan_fn(blks, 0, nb, fn_res, mc, 0, 0, HashMap::new(), None, None);
    let s = nth(0, scan);
    let r = nth(1, scan);
    let has_v128 = al_or(
        xa_be_wasm_has_v128_local_p(nth(3, al)),
        || al_or(
            xa_be_wasm_fn_has_sdot_p(blks, 0, nb),
            || if (!(al_truthy(&(xa_be_wasm_o(mc, "no-simd"))))) {
                if (!(al_truthy(&(xa_be_wasm_o(mc, "compact"))))) {
                    (if (!al_truthy(&(rt_p))) { xa_be_wasm_fn_has_f64_loadx_p(blks, 0, nb) } else { None })
                } else {
                    None
                }
            } else {
                None
            }
        )
    );
    let temps = if al_truthy(&(has_v128)) {
        vec![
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
    } else {
        vec![126, 126, 126, 124, 124, 125, 125, 127, 127, 127, 127, 127, 126, 126, 127, 127, 127]
    };
    let trees0 = xa_be_wasm_build_trees(blks, nb, kc, srm, head(sl));
    let est_loc = xa_be_wasm_est_nlocals(xa_list_len(nth(3, al)), kc, srm, trees0);
    let np_pad = (if (np > 4) { al_wrap((2 * al_wrap((np - 4)))) } else { 0 });
    let nat0 = if al_truthy(&(nth(4, scan))) {
        xa_be_wasm_native_reserve(al_wrap((np + al_wrap((np_pad + al_wrap((xa_list_len(temps) + est_loc)))))))
    } else {
        0
    };
    let nf_sets = mc.get("noframe-nat");
    let no_nat_pure = (
        (al_wrap((k + s)) == 0) &&
        (
            (r == 0) &&
            (
                (!(al_truthy(&(nth(3, scan))))) &&
                ((nat0 <= 2048) && (pairp(nf_sets) && (!(((nth(2, nf_sets)).get(fn_nm)).is_none()))))
            )
        )
    );
    let cw_nf_ok = (
        pairp(nf_sets) &&
        (
            (!(((nth(0, nf_sets)).get(fn_nm)).is_none())) ||
            ((nat0 <= 2048) && (!(((nth(1, nf_sets)).get(fn_nm)).is_none())))
        )
    );
    let cold_wrap = if (!al_truthy(&(no_nat_pure))) {
        if (!al_truthy(&(rt_p))) {
            if (k > 0) {
                if (s == 0) {
                    if (r == 0) {
                        if (!(al_truthy(&(nth(3, scan))))) {
                            if (!al_truthy(&(has_hnd))) {
                                if al_truthy(&(cw_nf_ok)) {
                                    xa_be_wasm_all_sp_cold_p(blks, 0, nb, mc.get("nogc"))
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    let nat = (if al_truthy(&(no_nat_pure)) { 0 } else { nat0 });
    let srm1 = (if al_truthy(&(cold_wrap)) { HashMap::new() } else { srm });
    let trees = if (al_truthy(&(cold_wrap)) && (srm.len() > 0)) {
        xa_be_wasm_build_trees(blks, nb, kc, srm1, head(sl))
    } else {
        trees0
    };
    let framed = if al_truthy(&(cold_wrap)) {
        None
    } else {
        if (al_wrap((k + s)) > 0) {
            true
        } else {
            (if (r > 0) { true } else { al_or(nth(3, scan), || (nat > 0)) })
        }
    };
    let ng = xa_air_v_has_attr_p(xa_air_fn_attrs(fn_), "noguard");
    let ssp_only = if al_truthy(&(framed)) {
        (
            (!al_truthy(&(has_hnd))) &&
            (
                (!(al_truthy(&(nth(3, scan))))) &&
                (
                    (al_wrap((k + s)) == 0) &&
                    (
                        (r == 0) &&
                        (
                            (nat > 0) &&
                            (
                                (!((xa_be_wasm_fn_info((if al_truthy(&(ng)) { "__wasm_pro_nat_ng" } else { "__wasm_pro_nat" }), mc)).is_none())) &&
                                (
                                    (!((xa_be_wasm_fn_info("__wasm_epi", mc)).is_none())) &&
                                    (
                                        (!((xa_be_wasm_fn_info("__wasm_epi1", mc)).is_none())) &&
                                        (
                                            (!((xa_be_wasm_fn_info((if al_truthy(&(ng)) { "__wasm_pro_ng" } else { "__wasm_pro" }), mc)).is_none())) &&
                                            (!((xa_be_wasm_fn_info((if al_truthy(&(ng)) { "__wasm_pro0_ng" } else { "__wasm_pro0" }), mc)).is_none()))
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    } else {
        None
    };
    let ssp384 = if al_truthy(&(ssp_only)) {
        (
            (nat <= 384) &&
            (
                (!((xa_be_wasm_fn_info(
                    (if al_truthy(&(ng)) { "__wasm_pro_ssp384_ng" } else { "__wasm_pro_ssp384" }),
                    mc
                )).is_none())) &&
                (!((xa_be_wasm_fn_info("__wasm_epi_ssp384", mc)).is_none()))
            )
        )
    } else {
        None
    };
    let mo_set = mc.get("mvn-obs");
    let mvn_obs = (if mo_set.is_none() { true } else { (!mo_set.get(fn_nm).is_none()) });
    let __th_1 = HashMap::new();
    let __th_2 = xa_be_wasm_mput("name", fn_nm, __th_1);
    let __th_3 = xa_be_wasm_mput("valtbl", valtbl, __th_2);
    let __th_4 = xa_be_wasm_mput("kconst", kc, __th_3);
    let __th_5 = xa_be_wasm_mput("tree", trees, __th_4);
    let __th_6 = xa_be_wasm_mput("vpair-pos", head(vpair), __th_5);
    let __th_7 = xa_be_wasm_mput("dead-add16", tail(vpair), __th_6);
    let __th_8 = xa_be_wasm_mput("nloop-hdr", head(nloops), __th_7);
    let __th_9 = xa_be_wasm_mput("nloop-body", tail(nloops), __th_8);
    let __th_10 = xa_be_wasm_mput("scfg", scfg, __th_9);
    let __th_11 = xa_be_wasm_mput("in-loop-blks", ilb, __th_10);
    let __th_12 = xa_be_wasm_mput("use-tlim8", use_tlim8, __th_11);
    let __th_13 = xa_be_wasm_mput("mchk-skip", head(mchk), __th_12);
    let __th_14 = xa_be_wasm_mput("mchk-span", tail(mchk), __th_13);
    let __th_15 = xa_be_wasm_mput("lvtbl", lvtbl, __th_14);
    let __th_16 = xa_be_wasm_mput("loc", nth(0, al), __th_15);
    let __th_17 = xa_be_wasm_mput("lvt", nth(1, al), __th_16);
    let __th_18 = xa_be_wasm_mput("ltypes", xa_obj_wasm_bs(temps, nth(3, al)), __th_17);
    let __th_19 = xa_be_wasm_mput("ta", next, __th_18);
    let __th_20 = xa_be_wasm_mput("tb", al_wrap((next + 1)), __th_19);
    let __th_21 = xa_be_wasm_mput("tc", al_wrap((next + 2)), __th_20);
    let __th_22 = xa_be_wasm_mput("tf", al_wrap((next + 3)), __th_21);
    let __th_23 = xa_be_wasm_mput("tf2", al_wrap((next + 4)), __th_22);
    let __th_24 = xa_be_wasm_mput("tg", al_wrap((next + 5)), __th_23);
    let __th_25 = xa_be_wasm_mput("tg2", al_wrap((next + 6)), __th_24);
    let __th_26 = xa_be_wasm_mput("ti", al_wrap((next + 7)), __th_25);
    let __th_27 = xa_be_wasm_mput("ti2", al_wrap((next + 8)), __th_26);
    let __th_28 = xa_be_wasm_mput("tpc", al_wrap((next + 9)), __th_27);
    let __th_29 = xa_be_wasm_mput("tsb", al_wrap((next + 10)), __th_28);
    let __th_30 = xa_be_wasm_mput("tlow", al_wrap((next + 11)), __th_29);
    let __th_31 = xa_be_wasm_mput("tprev", al_wrap((next + 12)), __th_30);
    let __th_32 = xa_be_wasm_mput("tlim8", al_wrap((next + 13)), __th_31);
    let __th_33 = xa_be_wasm_mput("tb32a", al_wrap((next + 14)), __th_32);
    let __th_34 = xa_be_wasm_mput("tb32b", al_wrap((next + 15)), __th_33);
    let __th_35 = xa_be_wasm_mput("tiv32", al_wrap((next + 16)), __th_34);
    let __th_36 = xa_be_wasm_mput("tv0", (if al_truthy(&(has_v128)) { al_wrap((next + 17)) } else { None }), __th_35);
    let __th_37 = xa_be_wasm_mput("tv1", (if al_truthy(&(has_v128)) { al_wrap((next + 18)) } else { None }), __th_36);
    let __th_38 = xa_be_wasm_mput("tv2", (if al_truthy(&(has_v128)) { al_wrap((next + 19)) } else { None }), __th_37);
    let __th_39 = xa_be_wasm_mput("tv3", (if al_truthy(&(has_v128)) { al_wrap((next + 20)) } else { None }), __th_38);
    let __th_40 = xa_be_wasm_mput("slots", head(sl), __th_39);
    let __th_41 = xa_be_wasm_mput("slot-res", srm1, __th_40);
    let __th_42 = xa_be_wasm_mput("K", k, __th_41);
    let __th_43 = xa_be_wasm_mput("S", s, __th_42);
    let __th_44 = xa_be_wasm_mput("N", al_wrap((k + s)), __th_43);
    let __th_45 = xa_be_wasm_mput("R", al_wrap((xa_be_wasm_align(r, 16) + nat)), __th_44);
    let __th_46 = xa_be_wasm_mput("nat", nat, __th_45);
    let __th_47 = xa_be_wasm_mput("rb-alloca", xa_be_wasm_align(r, 16), __th_46);
    let __th_48 = xa_be_wasm_mput("alloca", nth(2, scan), __th_47);
    let __th_49 = xa_be_wasm_mput("framed", framed, __th_48);
    let __th_50 = xa_be_wasm_mput("ssp-only", ssp_only, __th_49);
    let __th_51 = xa_be_wasm_mput("ssp384", ssp384, __th_50);
    let __th_52 = xa_be_wasm_mput("mvn-obs", mvn_obs, __th_51);
    let __th_53 = xa_be_wasm_mput("cold-wrap", cold_wrap, __th_52);
    let __th_54 = xa_be_wasm_mput("has-hnd", has_hnd, __th_53);
    let __th_55 = xa_be_wasm_mput("noguard", ng, __th_54);
    let __th_56 = xa_be_wasm_mput("sv-nomv", xa_air_v_has_attr_p(xa_air_fn_attrs(fn_), "sv-nomv"), __th_55);
    let __th_57 = xa_be_wasm_mput("across", across, __th_56);
    let __th_58 = xa_be_wasm_mput("ssync", (if al_truthy(&(cold_wrap)) { HashMap::new() } else { ssync0 }), __th_57);
    let __th_59 = xa_be_wasm_mput("rskip", (if al_truthy(&(cold_wrap)) { HashMap::new() } else { rskip0 }), __th_58);
    let __th_60 = xa_be_wasm_mput("bidx", nth(1, cfg), __th_59);
    let __th_61 = xa_be_wasm_mput("bparams", bparams, __th_60);
    let __th_62 = xa_be_wasm_mput("nb", nb, __th_61);
    let __th_63 = xa_be_wasm_mput("back", (back.len() > 0), __th_62);
    let __th_64 = xa_be_wasm_mput("dispatch", head(dispatch), __th_63);
    let __th_65 = xa_be_wasm_mput("dispatch-depths", tail(dispatch), __th_64);
    let __th_66 = xa_be_wasm_mput("label-levels", levels, __th_65);
    let __th_67 = xa_be_wasm_mput("nlabels", head(layout).len(), __th_66);
    let __th_68 = xa_be_wasm_mput("res", fn_res, __th_67);
    let __th_69 = xa_be_wasm_mput("rets", rets, __th_68);
    let __th_70 = xa_be_wasm_mput("dm", dm, __th_69);
    let __th_71 = xa_be_wasm_mput("flm", flm, __th_70);
    let __th_72 = xa_be_wasm_mput("rt-p", rt_p, __th_71);
    let __th_73 = xa_be_wasm_mput(
        "rslot-m",
        {
            let ng_2 = xa_air_v_has_attr_p(xa_air_fn_attrs(fn_), "noguard");
            if (al_truthy(&(framed)) &&
                (!al_truthy(&(has_hnd))) &&
                al_truthy(&(xa_be_wasm_o(mc, "compact"))) &&
                (!((xa_be_wasm_fn_info("__wasm_epi", mc)).is_none())) &&
                (!((xa_be_wasm_fn_info("__wasm_epi1", mc)).is_none())) &&
                (!((xa_be_wasm_fn_info((if al_truthy(&(ng_2)) { "__wasm_pro_ng" } else { "__wasm_pro" }), mc)).is_none())) &&
                (!((xa_be_wasm_fn_info((if al_truthy(&(ng_2)) { "__wasm_pro0_ng" } else { "__wasm_pro0" }), mc)).is_none()))) {
                xa_be_wasm_slot_fidx_map("__wasm_r", 0, 16, mc, HashMap::new())
            } else {
                None
            }
        },
        __th_72
    );
    xa_be_wasm_mput(
        "wslot-m",
        {
            let ng_2 = xa_air_v_has_attr_p(xa_air_fn_attrs(fn_), "noguard");
            if (al_truthy(&(framed)) &&
                (!al_truthy(&(has_hnd))) &&
                al_truthy(&(xa_be_wasm_o(mc, "compact"))) &&
                (!((xa_be_wasm_fn_info("__wasm_epi", mc)).is_none())) &&
                (!((xa_be_wasm_fn_info("__wasm_epi1", mc)).is_none())) &&
                (!((xa_be_wasm_fn_info((if al_truthy(&(ng_2)) { "__wasm_pro_ng" } else { "__wasm_pro" }), mc)).is_none())) &&
                (!((xa_be_wasm_fn_info((if al_truthy(&(ng_2)) { "__wasm_pro0_ng" } else { "__wasm_pro0" }), mc)).is_none()))) {
                xa_be_wasm_slot_fidx_map("__wasm_w", 0, 16, mc, HashMap::new())
            } else {
                None
            }
        },
        __th_73
    )
}

/// Emit one block's instructions and terminator, wrapping native 2-block loops in a direct Wasm `loop ... br 0 ... end`.
pub fn xa_be_wasm_emit_blk(b: Val, bi: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let hdr = fx.get("nloop-hdr").get(bi);
    let body_h = fx.get("nloop-body").get(bi);
    let a0 = (if hdr.is_none() { acc } else { xa_obj_wasm_loop(64, acc) });
    let insts = xa_air_blk_insts(b);
    let r = xa_be_wasm_emit_insts(insts, 0, xa_air_v_ninsts(insts), bi, fx, mc, a0);
    let tm = xa_air_blk_term(b);
    let r1 = (if tm.is_none() { cons(xa_obj_wasm_unreachable(head(r)), tail(r)) } else { (if (!hdr.is_none()) { xa_be_wasm_emit_nloop_br(tm, bi, fx, tail(r), head(r)) } else { (if (!body_h.is_none()) { xa_be_wasm_emit_nloop_back(tm, body_h, fx, tail(r), head(r)) } else { xa_be_wasm_lower_term(tm, bi, fx, tail(r), head(r)) }) }) });
    if body_h.is_none() {
        r1
    } else {
        cons(xa_obj_wasm_end(head(r1)), tail(r1))
    }
}

/// Emit a block's instructions in order (skipping treed or fused-add16 defs, and fusing paired 2x128-bit vector accesses).
pub fn xa_be_wasm_emit_insts(insts: Val, i: Val, n: Val, bi: Val, fx: Val, mc: Val, acc: Val) -> Val {
    if (i >= n) {
        cons(acc, mc)
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let ds = xa_air_inst_dsts(ins);
        let dn = (if (pairp(ds) && tail(ds).is_none()) { xa_air_v_dst_name(head(ds)) } else { None });
        if ((!dn.is_none()) &&
            ((!((xa_be_wasm_tree_of(dn, fx)).is_none())) || (!fx.get("dead-add16").get(dn).is_none()))) {
            xa_be_wasm_emit_insts(insts, al_wrap((i + 1)), n, bi, fx, mc, acc)
        } else if (!((fx.get("vpair-pos").get(al_wrap((al_wrap((bi * 4294967296)) + i)))).is_none())) {
            let r = xa_be_wasm_emit_vpair(ins, xa_air_v_inst_at(insts, al_wrap((i + 1))), bi, i, fx, mc, acc);
            xa_be_wasm_emit_insts(insts, al_wrap((i + 2)), n, bi, fx, tail(r), head(r))
        } else {
            let src = xa_air_inst_src(ins);
            let acc0 = if ((!src.is_none()) && (!((xa_be_wasm_o(mc, "dbg")).is_none()))) {
                cons(vec![sym("dbg"), src], acc)
            } else {
                acc
            };
            let cw = if al_truthy(&(fx.get("cold-wrap"))) {
                xa_be_wasm_safepoint_p(ins, mc.get("nogc"))
            } else {
                None
            };
            let acc1 = (if al_truthy(&(cw)) { xa_be_wasm_pro(map_put(fx, "framed", true), mc, acc0) } else { acc0 });
            let r = xa_be_wasm_lower_inst(ins, bi, i, fx, mc, acc1);
            let a0 = if al_truthy(&(cw)) {
                xa_be_wasm_epi(map_put(fx, "framed", true), tail(r), head(r))
            } else {
                head(r)
            };
            let a1 = if (al_truthy(&(fx.get("use-tlim8"))) &&
                    al_truthy(&(xa_be_wasm_may_grow_p(ins, xa_be_wasm_mc_nogrow(tail(r)))))) {
                xa_obj_wasm_local_set(fx.get("tlim8"), xa_obj_wasm_global_get(xa_be_wasm_g_lim(8), a0))
            } else {
                a0
            };
            xa_be_wasm_emit_insts(insts, al_wrap((i + 1)), n, bi, fx, tail(r), a1)
        }
    }
}

/// Emit all blocks in order, closing a Wasm label only when the next block has one.
pub fn xa_be_wasm_emit_blks(blks: Val, i: Val, n: Val, fx: Val, mc: Val, acc: Val) -> Val {
    if (i >= n) {
        cons(acc, mc)
    } else {
        let r = xa_be_wasm_emit_blk(xa_air_v_blk_at(blks, i), i, fx, mc, acc);
        let close = (
            (i < al_wrap((n - 1))) &&
            (xa_be_wasm_label_level(fx, i) < xa_be_wasm_label_level(fx, al_wrap((i + 1))))
        );
        let a1 = (if al_truthy(&(close)) { xa_obj_wasm_end(head(r)) } else { head(r) });
        xa_be_wasm_emit_blks(blks, al_wrap((i + 1)), n, fx, tail(r), a1)
    }
}

/// Open k nested void blocks.
pub fn xa_be_wasm_open_blocks(k: Val, acc: Val) -> Val {
    if (k <= 0) {
        acc
    } else {
        xa_be_wasm_open_blocks(al_wrap((k - 1)), xa_obj_wasm_block(64, acc))
    }
}

/// Force a collection at the slow allocator boundary when the host enables the test mode.
pub fn xa_be_wasm_alloc_pro(nm: Val, mc: Val, acc: Val) -> Val {
    if (nm == "rt_alloc") {
        let __th_1 = acc;
        let __th_2 = xa_obj_wasm_global_get(xa_be_wasm_g_gc_stress(), __th_1);
        let __th_3 = xa_obj_wasm_if(64, __th_2);
        let __th_4 = xa_obj_wasm_local_get(0, __th_3);
        let __th_5 = xa_be_wasm_rcall(xa_be_wasm_fidx("rt_alloc_slow", mc), mc, __th_4);
        xa_obj_wasm_end(__th_5)
    } else if (nm == "rt_b_cons") {
        let __th_1 = acc;
        let __th_2 = xa_obj_wasm_global_get(xa_be_wasm_g_gc_stress(), __th_1);
        let __th_3 = xa_obj_wasm_if(64, __th_2);
        let __th_4 = xa_obj_wasm_local_get(0, __th_3);
        let __th_5 = xa_obj_wasm_local_get(1, __th_4);
        let __th_6 = xa_be_wasm_rcall(xa_be_wasm_fidx("rt_cons_slow", mc), mc, __th_5);
        xa_obj_wasm_end(__th_6)
    } else if (nm == "rt_alloc_slow") {
        let __th_1 = acc;
        let __th_2 = xa_obj_wasm_global_get(xa_be_wasm_g_gc_stress(), __th_1);
        let __th_3 = xa_obj_wasm_if(64, __th_2);
        let __th_4 = xa_obj_wasm_call(xa_be_wasm_fidx("rt_gc_entry", mc), __th_3);
        let __th_5 = xa_obj_wasm_global_get(xa_be_wasm_g_gc_stress_count(), __th_4);
        let __th_6 = xa_obj_wasm_i64_const(1, __th_5);
        let __th_7 = xa_obj_wasm_op(124, __th_6);
        let __th_8 = xa_obj_wasm_global_set(xa_be_wasm_g_gc_stress_count(), __th_7);
        xa_obj_wasm_end(__th_8)
    } else {
        acc
    }
}

/// Enter the loop's first block or the block selected by a previously taken backward edge.
pub fn xa_be_wasm_emit_dispatch(fx: Val, acc: Val) -> Val {
    let depths = fx.get("dispatch-depths");
    if depths.is_none() {
        acc
    } else {
        let __th_1 = acc;
        let __th_2 = xa_obj_wasm_block(64, __th_1);
        let __th_3 = xa_obj_wasm_local_get(fx.get("tpc"), __th_2);
        let __th_4 = xa_obj_wasm_br_table(depths, 0, __th_3);
        xa_obj_wasm_end(__th_4)
    }
}

/// Emit one slot-resident entry-parameter store via outlined `__wasm_w<k>` when available, else inline `i64.store`.
// local
fn xa_be_wasm_init_slot_store(k: Val, i: Val, tsb: Val, wm: Val, acc: Val) -> Val {
    let wf = (if wm.is_none() { None } else { wm.get(k) });
    if (!wf.is_none()) {
        xa_obj_wasm_call(wf, xa_obj_wasm_local_get(i, acc))
    } else {
        let __th_1 = acc;
        let __th_2 = xa_obj_wasm_local_get(tsb, __th_1);
        let __th_3 = xa_obj_wasm_local_get(i, __th_2);
        xa_obj_wasm_mem(55, 3, al_wrap((8 * k)), __th_3)
    }
}

/// Tail-recursive worker of xa-be-wasm-init-slot-params.
// local
fn xa_be_wasm_init_slot_params_loop(fps: Val, eps: Val, i: Val, srm: Val, tsb: Val, wm: Val, acc: Val) -> Val {
    if fps.is_none() {
        acc
    } else {
        let fnm = xa_air_v_param_name(head(fps));
        let enm = (if pairp(eps) { xa_air_v_param_name(head(eps)) } else { None });
        let k1 = srm.get(fnm);
        let k2 = (if ((!enm.is_none()) && (!(enm == fnm))) { srm.get(enm) } else { None });
        let a1 = (if k1.is_none() { acc } else { xa_be_wasm_init_slot_store(k1, i, tsb, wm, acc) });
        let a2 = (if k2.is_none() { a1 } else { xa_be_wasm_init_slot_store(k2, i, tsb, wm, a1) });
        xa_be_wasm_init_slot_params_loop(tail(fps), (if pairp(eps) { tail(eps) } else { None }), al_wrap((i + 1)), srm, tsb, wm, a2)
    }
}

/// Spill any slot-resident entry parameters into their shadow slots before entering the CFG loop.
pub fn xa_be_wasm_init_slot_params(fn_: Val, fx: Val, acc: Val) -> Val {
    let srm = fx.get("slot-res");
    if (srm.is_none() || (srm.len() == 0)) {
        acc
    } else {
        let blks = xa_air_fn_blocks(fn_);
        let eps = (if (xa_air_v_nblks(blks) > 0) { xa_air_blk_params(xa_air_v_blk_at(blks, 0)) } else { None });
        xa_be_wasm_init_slot_params_loop(xa_air_fn_params(fn_), eps, 0, srm, fx.get("tsb"), fx.get("wslot-m"), acc)
    }
}

/// Emit the whole function body (prologue + structured reducible CFG or fallback dispatcher), returning (body-rev . mc).
pub fn xa_be_wasm_emit_body(fn_: Val, fx: Val, mc: Val) -> Val {
    if (!fx.get("scfg").is_none()) {
        xa_be_wasm_scfg_emit_body(fn_, fx, mc)
    } else {
        let blks = xa_air_fn_blocks(fn_);
        let a0 = xa_be_wasm_init_slot_params(fn_, fx, xa_be_wasm_pro(fx, mc, xa_be_wasm_alloc_pro(xa_air_fn_name(fn_), mc, None)));
        let back = fx.get("back");
        let a1 = xa_be_wasm_open_blocks(fx.get("nlabels"), (if al_truthy(&(back)) { xa_obj_wasm_loop(64, a0) } else { a0 }));
        let r = xa_be_wasm_emit_blks(blks, 0, fx.get("nb"), fx, mc, xa_be_wasm_emit_dispatch(fx, a1));
        let a2 = (if al_truthy(&(back)) { xa_obj_wasm_end(head(r)) } else { head(r) });
        cons(xa_obj_wasm_unreachable(a2), tail(r))
    }
}

/// Compile one AIR function to (list name type-params type-results locals body-rev), threading mc. Dual-width AVX2
/// selects legalize to 2x128-bit SIMD128 loops (failing closed to xa-air-opt-lv-avx2-strip-fn on unsupported shapes);
/// under --wasm-no-simd they strip to 128-bit, scalarize 128-bit copies, and reject any remaining v128 value.
pub fn xa_be_wasm_compile_fn(fn00: Val, dm: Val, flm: Val, rt_p: Val, mc: Val) -> Val {
    let ns = xa_be_wasm_o(mc, "no-simd");
    let leaf = (if al_truthy(&(rt_p)) { xa_be_wasm_media_leaf_rec(xa_air_fn_name(fn00), ns) } else { None });
    if (!leaf.is_none()) {
        cons(leaf, mc)
    } else {
        let fn0 = if al_truthy(&(ns)) {
            xa_air_opt_lv_avx2_strip_fn(fn00)
        } else {
            xa_be_wasm_w256_fn(fn00, mc)
        };
        let fn1 = (if al_truthy(&(ns)) { xa_be_wasm_nosimd_fn(fn0) } else { fn0 });
        let fn_ = xa_be_wasm_prune_fn(fn1);
        let nm = xa_air_fn_name(fn_);
        let pv = xa_be_wasm_param_vts(xa_air_fn_params(fn_), None);
        let msg = xa_be_wasm_fn_unsup(fn_, mc);
        if (!msg.is_none()) {
            panic!("{}", concat("unsupported on wasm32: ", msg, " in ", nm.to_string()));
        } else {
            let fx = xa_be_wasm_mk_fx(fn_, dm, flm, rt_p, mc);
            let _ = if (al_truthy(&(ns)) &&
                    (al_truthy(&(xa_air_v_in_list_p(123, pv))) ||
                        al_truthy(&(xa_air_v_in_list_p(123, fx.get("res")))) ||
                        al_truthy(&(xa_air_v_in_list_p(123, fx.get("ltypes")))))) {
                panic!("{}", concat("unsupported on wasm32 with --wasm-no-simd: v128 value in ", nm.to_string()))
            } else {
                true
            };
            let r = xa_be_wasm_emit_body(fn_, fx, mc);
            let mc1 = xa_obj_wasm_rec_dbg_vmap(tail(r), rt_p, nm, fn_, fx, pv);
            let nspec = xa_be_wasm_nat_patch_spec(fx, mc1);
            cons(
                if nspec.is_none() {
                    vec![nm, pv, fx.get("res"), reverse(fx.get("ltypes")), head(r)]
                } else {
                    vec![nm, pv, fx.get("res"), reverse(fx.get("ltypes")), head(r), nspec]
                },
                mc1
            )
        }
    }
}

/// --wasm-no-simd use counts of a block's instructions, threading (all references, v.store value references, names
/// defined by 128-bit v.load).
pub fn xa_be_wasm_ns_count_insts(insts: Val, i: Val, n: Val, c: Val) -> Val {
    if (i >= n) {
        c
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        let d = head(xa_air_inst_dsts(ins));
        let v = (if (op == "v.store") { nth(3, args) } else { None });
        xa_be_wasm_ns_count_insts(insts, al_wrap((i + 1)), n, vec![
            xa_air_ra_chk_cc_count_vids(xa_be_wasm_ops_vars(args, None), nth(0, c)),
            if al_eq(xa_air_v_op_tag(v), sym("var")) {
                xa_air_ra_chk_cc_count_vids(vec![nth(1, v)], nth(1, c))
            } else {
                nth(1, c)
            },
            if ((op == "v.load") && al_truthy(&(xa_be_wasm_v128_ty_p(xa_air_v_param_type(d))))) {
                map_put(nth(2, c), xa_air_v_dst_name(d), true)
            } else {
                nth(2, c)
            }
        ])
    }
}

/// Use counts of all blocks, terminator operands included.
pub fn xa_be_wasm_ns_count(blks: Val, i: Val, n: Val, c: Val) -> Val {
    if (i >= n) {
        c
    } else {
        let b = xa_air_v_blk_at(blks, i);
        let insts = xa_air_blk_insts(b);
        let c1 = xa_be_wasm_ns_count_insts(insts, 0, xa_air_v_ninsts(insts), c);
        let tm = xa_air_blk_term(b);
        xa_be_wasm_ns_count(blks, al_wrap((i + 1)), n, if tm.is_none() {
            c1
        } else {
            cons(
                xa_air_ra_chk_cc_count_vids(xa_be_wasm_ops_vars(xa_air_term_args(tm), None), head(c1)),
                tail(c1)
            )
        })
    }
}

/// Whether 128-bit value nm is scalarized: a v.load result whose every reference is a v.store value.
pub fn xa_be_wasm_ns_p(nm: Val, c: Val) -> Val {
    if (!nm.is_none()) {
        if al_truthy(&((nth(2, c)).get(nm))) {
            ((nth(0, c)).get(nm) == (nth(1, c)).get(nm))
        } else {
            None
        }
    } else {
        None
    }
}

/// Rewrite a scalarized v.load (v.store) into two i64 l.load (l.store) at off and off + 8, adding the offset in a
/// fresh i64 when it is not an immediate. Returns (insts-rev . valtbl).
pub fn xa_be_wasm_ns_split(ins: Val, nm: Val, bi: Val, i: Val, vt: Val, acc: Val) -> Val {
    let args = xa_air_inst_args(ins);
    let ld = (xa_air_inst_op(ins).to_string() == "v.load");
    let off = nth(2, args);
    let imm = al_eq(xa_air_v_op_tag(off), sym("imm-i"));
    let tmp = concat(nm.to_string(), concat("%o", concat(bi.to_string(), concat("_", i.to_string()))));
    let off8 = (if al_truthy(&(imm)) { vec![sym("imm-i"), (nth(1, off) + 8)] } else { vec![sym("var"), tmp] });
    let pre = if al_truthy(&(imm)) {
        acc
    } else {
        cons(
            xa_air_mk_inst(vec![vec![tmp, "i64"]], "l.add", vec![off, vec![sym("imm-i"), 8]], None, None, None),
            acc
        )
    };
    let lo = concat(nm.to_string(), "%lo");
    let hi = concat(nm.to_string(), "%hi");
    let ty = vec![sym("imm-type"), "i64"];
    let base = nth(1, args);
    let vt0 = (if al_truthy(&(imm)) { vt } else { xa_be_wasm_mput(tmp, vec![tmp, "i64", None], vt) });
    let vt1 = {
        let __th_1 = vt0;
        let __th_2 = xa_be_wasm_mput(lo, vec![lo, "i64", None], __th_1);
        xa_be_wasm_mput(hi, vec![hi, "i64", None], __th_2)
    };
    cons(
        if al_truthy(&(ld)) {
            cons(
                xa_air_mk_inst(vec![vec![hi, "i64"]], "l.load", vec![ty, base, off8], None, None, None),
                cons(xa_air_mk_inst(vec![vec![lo, "i64"]], "l.load", vec![ty, base, off], None, None, None), pre)
            )
        } else {
            cons(
                xa_air_mk_inst(None, "l.store", vec![ty, base, off8, vec![sym("var"), hi]], None, None, None),
                cons(
                    xa_air_mk_inst(None, "l.store", vec![ty, base, off, vec![sym("var"), lo]], None, None, None),
                    pre
                )
            )
        },
        vt1
    )
}

/// Scalarize one block's instructions. Returns (insts-rev . valtbl).
pub fn xa_be_wasm_ns_insts(insts: Val, i: Val, n: Val, bi: Val, c: Val, vt: Val, acc: Val) -> Val {
    if (i >= n) {
        cons(acc, vt)
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let v = nth(3, xa_air_inst_args(ins));
        let nm = (if (op == "v.load") { xa_air_v_dst_name(head(xa_air_inst_dsts(ins))) } else { (if ((op == "v.store") && al_eq(xa_air_v_op_tag(v), sym("var"))) { nth(1, v) } else { None }) });
        let r = if al_truthy(&(xa_be_wasm_ns_p(nm, c))) {
            xa_be_wasm_ns_split(ins, nm, bi, i, vt, acc)
        } else {
            cons(cons(ins, acc), vt)
        };
        xa_be_wasm_ns_insts(insts, al_wrap((i + 1)), n, bi, c, tail(r), head(r))
    }
}

/// Scalarize every block. Returns (blocks-rev . valtbl).
pub fn xa_be_wasm_ns_blks(blks: Val, i: Val, n: Val, c: Val, vt: Val, acc: Val) -> Val {
    if (i >= n) {
        cons(acc, vt)
    } else {
        let b = xa_air_v_blk_at(blks, i);
        let insts = xa_air_blk_insts(b);
        let r = xa_be_wasm_ns_insts(insts, 0, xa_air_v_ninsts(insts), i, c, vt, None);
        let b1 = xa_air_mk_blk(
            xa_air_blk_id(b),
            xa_air_blk_name(b),
            xa_air_blk_params(b),
            xa_air_list_to_vec(reverse(head(r))),
            xa_air_blk_term(b),
            xa_air_blk_attrs(b)
        );
        xa_be_wasm_ns_blks(blks, al_wrap((i + 1)), n, c, tail(r), cons(b1, acc))
    }
}

/// --wasm-no-simd: lower the 128-bit copies of the runtime (a v.load feeding only v.stores, as in the GC's object
/// moves) to scalar i64 loads and stores; any other vector code is left for the fail-closed pre-scan.
pub fn xa_be_wasm_nosimd_fn(fn_: Val) -> Val {
    let blks = xa_air_fn_blocks(fn_);
    let nb = xa_air_v_nblks(blks);
    let c = xa_be_wasm_ns_count(blks, 0, nb, vec![HashMap::new(), HashMap::new(), HashMap::new()]);
    if ((nth(2, c)).len() == 0) {
        fn_
    } else {
        let r = xa_be_wasm_ns_blks(blks, 0, nb, c, {
            let vt = xa_air_fn_valtbl(fn_);
            if vt.is_none() {
                HashMap::new()
            } else {
                vt
            }
        }, None);
        xa_air_mk_fn(
            xa_air_fn_name(fn_),
            xa_air_fn_params(fn_),
            xa_air_fn_rets(fn_),
            xa_air_fn_effects(fn_),
            xa_air_fn_caps(fn_),
            xa_air_list_to_vec(reverse(head(r))),
            tail(r),
            xa_air_fn_valord(fn_),
            xa_air_fn_blkidx(fn_),
            xa_air_fn_attrs(fn_)
        )
    }
}

/// Compile a list of AIR functions, accumulating compiled records (reversed).
pub fn xa_be_wasm_compile_fns(fns: Val, dm: Val, flm: Val, rt_p: Val, mc: Val, acc: Val) -> Val {
    if fns.is_none() {
        cons(acc, mc)
    } else {
        let r = xa_be_wasm_compile_fn(head(fns), dm, flm, rt_p, mc);
        xa_be_wasm_compile_fns(tail(fns), dm, flm, rt_p, tail(r), cons(head(r), acc))
    }
}

/// (ety lanes lane-bytes bytes) of a 16-byte AIR vector type, failing closed on any other type or width: wasm32
/// SIMD128 has only 128-bit vectors (256-bit AIR vectors are x86-64 AVX only).
pub fn xa_be_wasm_vinfo(vty: Val) -> Val {
    if (pairp(vty) && al_eq(head(vty), sym("vec")) && (nth(3, xa_be_x64_vec_info(vty)) == 16)) {
        xa_be_x64_vec_info(vty)
    } else {
        panic!("{}", concat("unsupported on wasm32: ", concat(format_sexp(vty), " is not a 128-bit vector type")));
    }
}

/// Declared AIR type of operand op (a vector variable's (vec T N) type).
pub fn xa_be_wasm_vop_ty(op: Val, fx: Val) -> Val {
    xa_air_v_op_type(op, fx.get("valtbl"))
}

/// Whether a lane element type is f32 or f64.
pub fn xa_be_wasm_vfl_p(ety: Val) -> Val {
    ((ety == "f32") || (ety == "f64"))
}

/// SIMD128 sub-opcode of a lane-wise binary AIR op on element type ety, or nil where the op needs an expansion
/// (float and i64 min/max, i8 multiply). Integer compares and min/max are signed.
pub fn xa_be_wasm_vbin_code(op: Val, ety: Val) -> Val {
    let k = (if (ety == "i8") { 0 } else { (if (ety == "i16") { 1 } else { (if (ety == "i32") { 2 } else { (if (ety == "i64") { 3 } else { (if (ety == "f32") { 4 } else { 5 }) }) }) }) });
    xa_be_wasm_str_case(
        op,
        "v.add"(nth(k, vec![110, 142, 174, 206, 228, 240])),
        "v.sub"(nth(k, vec![113, 145, 177, 209, 229, 241])),
        "v.mul"(nth(k, vec![None, 149, 181, 213, 230, 242])),
        "v.div"(nth(k, vec![None, None, None, None, 231, 243])),
        "v.cmpeq"(nth(k, vec![35, 45, 55, 214, 65, 71])),
        "v.cmpgt"(nth(k, vec![39, 49, 59, 217, 68, 74])),
        "v.min"(nth(k, vec![118, 150, 182, None, None, None])),
        "v.max"(nth(k, vec![120, 152, 184, None, None, None])),
        "v.and"(78),
        "v.or"(80),
        "v.xor"(81),
        else_(None)
    )
}

/// Push vector operands x then y and apply SIMD128 sub-opcode code. Returns (acc . mc).
pub fn xa_be_wasm_vpush2(x: Val, y: Val, code: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let r0 = xa_be_wasm_op(x, 123, None, fx, mc, acc);
    let r1 = xa_be_wasm_op(y, 123, None, fx, tail(r0), head(r0));
    cons(xa_obj_wasm_simd(code, head(r1)), tail(r1))
}

/// pmin/pmax sub-opcode for f32/f64 lanes, applied to (b, a): pmin(b, a) = (a < b) ? a : b and pmax(b, a) =
/// (a > b) ? a : b, exactly AIR float v.min/v.max (b on NaN or equal lanes, like minps/maxps with a as destination).
pub fn xa_be_wasm_vfmm_code(min_p: Val, ety: Val) -> Val {
    if (ety == "f32") {
        if al_truthy(&(min_p)) {
            234
        } else {
            235
        }
    } else if al_truthy(&(min_p)) {
        246
    } else {
        247
    }
}

/// i64x2 signed min/max: v128.bitselect(a, b, i64x2.gt_s(b, a)) for min, bitselect(a, b, gt_s(a, b)) for max.
pub fn xa_be_wasm_emit_v_i64mm(min_p: Val, a: Val, b: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let r0 = xa_be_wasm_op(a, 123, None, fx, mc, acc);
    let r1 = xa_be_wasm_op(b, 123, None, fx, tail(r0), head(r0));
    let r2 = if al_truthy(&(min_p)) {
        xa_be_wasm_vpush2(b, a, 217, fx, tail(r1), head(r1))
    } else {
        xa_be_wasm_vpush2(a, b, 217, fx, tail(r1), head(r1))
    };
    cons(xa_obj_wasm_simd(82, head(r2)), tail(r2))
}

/// i8x16 wrapping multiply: the even (low) bytes of the i16x8.extmul_low/high_i8x16_s products, by one shuffle.
pub fn xa_be_wasm_emit_v_i8mul(a: Val, b: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let r0 = xa_be_wasm_vpush2(a, b, 156, fx, mc, acc);
    let r1 = xa_be_wasm_vpush2(a, b, 157, fx, tail(r0), head(r0));
    cons(
        xa_obj_wasm_simd_bytes(
            13,
            vec![0, 2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30],
            head(r1)
        ),
        tail(r1)
    )
}

/// Push a lane-wise binary v.* op (add sub mul div min max and or xor cmpeq cmpgt) onto the Wasm stack, keeping
/// the exact AIR operand order of every float op so NaN payload selection matches the scalar -O1 code.
pub fn xa_be_wasm_push_vbin(ins: Val, op: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let args = xa_air_inst_args(ins);
    let a = nth(0, args);
    let b = nth(1, args);
    let ety = nth(0, xa_be_wasm_vinfo(xa_be_wasm_vop_ty(a, fx)));
    let code = xa_be_wasm_vbin_code(op, ety);
    let mm = ((op == "v.min") || (op == "v.max"));
    if (!code.is_none()) {
        xa_be_wasm_vpush2(a, b, code, fx, mc, acc)
    } else if (al_truthy(&(mm)) && al_truthy(&(xa_be_wasm_vfl_p(ety)))) {
        xa_be_wasm_vpush2(b, a, xa_be_wasm_vfmm_code((op == "v.min"), ety), fx, mc, acc)
    } else if (al_truthy(&(mm)) && (ety == "i64")) {
        xa_be_wasm_emit_v_i64mm((op == "v.min"), a, b, fx, mc, acc)
    } else if ((op == "v.mul") && (ety == "i8")) {
        xa_be_wasm_emit_v_i8mul(a, b, fx, mc, acc)
    } else {
        panic!("{}", concat("unsupported on wasm32: ", concat(op, concat(" on ", ety))));
    }
}

/// Lower a lane-wise binary v.* op into its v128 destination.
pub fn xa_be_wasm_emit_vbin(ins: Val, op: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let d0 = xa_air_v_dst_name(head(xa_air_inst_dsts(ins)));
    let r = xa_be_wasm_push_vbin(ins, op, fx, mc, acc);
    cons(xa_be_wasm_set(d0, 123, fx, head(r)), tail(r))
}

/// Push `v.sqrt` of `(vec f32 4)` (`f32x4.sqrt`, 227) or `(vec f64 2)` (`f64x2.sqrt`, 239) onto the Wasm stack.
pub fn xa_be_wasm_push_vsqrt(ins: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let src = head(xa_air_inst_args(ins));
    let ety = nth(0, xa_be_wasm_vinfo(xa_be_wasm_vop_ty(src, fx)));
    let code = (if (ety == "f32") { 227 } else { (if (ety == "f64") { 239 } else { panic!("{}", concat("unsupported on wasm32: v.sqrt on ", ety)) }) });
    let r = xa_be_wasm_op(src, 123, None, fx, mc, acc);
    cons(xa_obj_wasm_simd(code, head(r)), tail(r))
}

/// Lower `v.sqrt` into its v128 destination, lane-wise IEEE-754 exactly like `l.fsqrt`.
pub fn xa_be_wasm_emit_vsqrt(ins: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let d0 = xa_air_v_dst_name(head(xa_air_inst_dsts(ins)));
    let r = xa_be_wasm_push_vsqrt(ins, fx, mc, acc);
    cons(xa_be_wasm_set(d0, 123, fx, head(r)), tail(r))
}

/// Push lane k of float vector op as an f64 (f32 lanes promoted exactly). Returns (acc . mc).
pub fn xa_be_wasm_vlane_f64(op: Val, ety: Val, k: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let r = xa_be_wasm_op(op, 123, None, fx, mc, acc);
    cons(
        if (ety == "f32") {
            cons(187, xa_obj_wasm_simd_lane(31, k, head(r)))
        } else {
            xa_obj_wasm_simd_lane(33, k, head(r))
        },
        tail(r)
    )
}

/// Push lane k of integer vector op as an i64, sign-extended from the lane width. Returns (acc . mc).
pub fn xa_be_wasm_vlane_i64(op: Val, ety: Val, k: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let r = xa_be_wasm_op(op, 123, None, fx, mc, acc);
    cons(
        xa_be_wasm_str_case(
            ety,
            "i8"(cons(172, xa_obj_wasm_simd_lane(21, k, head(r)))),
            "i16"(cons(172, xa_obj_wasm_simd_lane(24, k, head(r)))),
            "i32"(cons(172, xa_obj_wasm_simd_lane(27, k, head(r)))),
            else_(xa_obj_wasm_simd_lane(29, k, head(r)))
        ),
        tail(r)
    )
}

/// Prepend n lanes of the eb-byte little-endian two's-complement image of integer v (v128.const immediate bytes).
pub fn xa_be_wasm_vconst_rep(v: Val, eb: Val, n: Val, acc: Val) -> Val {
    if (n <= 0) {
        acc
    } else {
        xa_be_wasm_vconst_rep(v, eb, al_wrap((n - 1)), xa_obj_wasm_le(v, eb, acc))
    }
}

/// Lower v.broadcast: an integer immediate on integer lanes becomes v128.const (the low lane bits of the value), any
/// other source a splat (i64 sources wrapped to i32 for i8/i16/i32 lanes, which keeps the low lane bits exactly).
pub fn xa_be_wasm_emit_vpack(ins: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let op = xa_air_inst_op(ins).to_string();
    let args = xa_air_inst_args(ins);
    let rem = (if al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")) { tail(args) } else { args });
    let a0 = nth(0, rem);
    let a1 = nth(1, rem);
    let d = head(xa_air_inst_dsts(ins));
    let hi_p = (op == "v.packh");
    let vec_p = (if al_truthy(&(hi_p)) { hi_p } else { xa_air_v_vec_type_p(xa_be_wasm_vop_ty(a0, fx)) });
    if al_truthy(&(vec_p)) {
        let r0 = xa_be_wasm_op(a0, 123, None, fx, mc, acc);
        let r1 = xa_be_wasm_op(a1, 123, None, fx, tail(r0), head(r0));
        let lanes = if al_truthy(&(hi_p)) {
            vec![8, 9, 10, 11, 12, 13, 14, 15, 24, 25, 26, 27, 28, 29, 30, 31]
        } else {
            vec![0, 1, 2, 3, 4, 5, 6, 7, 16, 17, 18, 19, 20, 21, 22, 23]
        };
        let s1 = xa_obj_wasm_simd_bytes(13, lanes, head(r1));
        cons(xa_be_wasm_set(xa_air_v_dst_name(d), 123, fx, s1), tail(r1))
    } else {
        let r0 = xa_be_wasm_op(a0, 124, None, fx, mc, acc);
        let s0 = xa_obj_wasm_simd(20, head(r0));
        let r1 = xa_be_wasm_op(a1, 124, None, fx, tail(r0), s0);
        let s1 = xa_obj_wasm_simd_lane(34, 1, head(r1));
        cons(xa_be_wasm_set(xa_air_v_dst_name(d), 123, fx, s1), tail(r1))
    }
}

pub fn xa_be_wasm_emit_vbcast(ins: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let args = xa_air_inst_args(ins);
    let has_ty = al_eq(xa_air_v_op_tag(head(args)), sym("imm-type"));
    let src = (if al_truthy(&(has_ty)) { nth(1, args) } else { head(args) });
    let d = head(xa_air_inst_dsts(ins));
    let vi = xa_be_wasm_vinfo((if al_truthy(&(has_ty)) { xa_air_v_op_arg1(head(args)) } else { xa_air_v_param_type(d) }));
    let ety = nth(0, vi);
    let fl = xa_be_wasm_vfl_p(ety);
    let r = if (al_eq(xa_air_v_op_tag(src), sym("imm-i")) && (!al_truthy(&(fl)))) {
        cons(
            xa_be_wasm_vconst_rep(xa_air_v_op_arg1(src), nth(2, vi), nth(1, vi), xa_obj_wasm_simd(12, acc)),
            mc
        )
    } else {
        {
            let r0 = xa_be_wasm_op(
                src,
                (if (ety == "f64") { 124 } else { (if (ety == "f32") { 125 } else { 126 }) }),
                None,
                fx,
                mc,
                acc
            );
            let a0 = (if (al_truthy(&(fl)) || (ety == "i64")) { head(r0) } else { cons(167, head(r0)) });
            cons(
                xa_obj_wasm_simd(
                    xa_be_wasm_str_case(ety, "i8"(15), "i16"(16), "i32"(17), "i64"(18), "f32"(19), else_(20)),
                    a0
                ),
                tail(r0)
            )
        }
    };
    cons(xa_be_wasm_set(xa_air_v_dst_name(d), 123, fx, head(r)), tail(r))
}

/// Lower v.extract of scalar lane k: integer lanes sign-extended into the i64 local (the canonical narrow form, as
/// AArch64 SMOV), float lanes into their f32/f64 local. Vector-part extraction needs a 256-bit source and fails closed.
pub fn xa_be_wasm_emit_vextract(ins: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let args = xa_air_inst_args(ins);
    let rem = (if al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")) { tail(args) } else { args });
    let src = nth(0, rem);
    let k = xa_air_v_op_arg1(nth(1, rem));
    let d = head(xa_air_inst_dsts(ins));
    let vi = xa_be_wasm_vinfo(xa_be_wasm_vop_ty(src, fx));
    let ety = nth(0, vi);
    let chk = if (pairp(xa_air_v_param_type(d)) || (!numberp(k)) || (k < 0) || (k >= nth(1, vi))) {
        panic!("{}", concat("unsupported on wasm32: v.extract lane ", format_sexp(nth(1, rem))))
    } else {
        true
    };
    let r = if al_truthy(&(xa_be_wasm_vfl_p(ety))) {
        xa_be_wasm_op(src, 123, None, fx, mc, acc)
    } else {
        xa_be_wasm_vlane_i64(src, ety, k, fx, mc, acc)
    };
    let pr = (if (ety == "f32") { cons(125, xa_obj_wasm_simd_lane(31, k, head(r))) } else { (if (ety == "f64") { cons(124, xa_obj_wasm_simd_lane(33, k, head(r))) } else { cons(126, head(r)) }) });
    cons(xa_be_wasm_set(xa_air_v_dst_name(d), head(pr), fx, tail(pr)), tail(r))
}

/// Lower v.movemask: the lane sign bits in lane order (bit i from lane i, like pmovmskb / movmskps) through
/// i8x16/i16x8/i32x4/i64x2.bitmask, zero-extended to the i64 destination.
pub fn xa_be_wasm_emit_vmovemask(ins: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let args = xa_air_inst_args(ins);
    let src = (if al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")) { nth(1, args) } else { head(args) });
    let ety = nth(0, xa_be_wasm_vinfo(xa_be_wasm_vop_ty(src, fx)));
    let code = (if (ety == "i8") { 100 } else { (if (ety == "i16") { 132 } else { (if ((ety == "i32") || (ety == "f32")) { 164 } else { 196 }) }) });
    let r = xa_be_wasm_op(src, 123, None, fx, mc, acc);
    cons(
        xa_be_wasm_set(
            xa_air_v_dst_name(head(xa_air_inst_dsts(ins))),
            126,
            fx,
            cons(173, xa_obj_wasm_simd(code, head(r)))
        ),
        tail(r)
    )
}

/// Lower v.widen of the low lanes to double width (the verified forms): i64x2.extend_low_i32x4_s for i32 -> i64 and
/// f64x2.promote_low_f32x4 for f32 -> f64.
pub fn xa_be_wasm_emit_vwiden(ins: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let args = xa_air_inst_args(ins);
    let has_ty = al_eq(xa_air_v_op_tag(head(args)), sym("imm-type"));
    let src = (if al_truthy(&(has_ty)) { nth(1, args) } else { head(args) });
    let d = head(xa_air_inst_dsts(ins));
    let dety = nth(
        0,
        xa_be_wasm_vinfo((if al_truthy(&(has_ty)) { xa_air_v_op_arg1(head(args)) } else { xa_air_v_param_type(d) }))
    );
    let sety = nth(0, xa_be_wasm_vinfo(xa_be_wasm_vop_ty(src, fx)));
    let code = (if ((dety == "i64") && (sety == "i32")) { 199 } else { (if ((dety == "f64") && (sety == "f32")) { 95 } else { panic!("{}", concat("unsupported on wasm32: v.widen ", concat(sety, concat(" -> ", dety)))) }) });
    let r = xa_be_wasm_op(src, 123, None, fx, mc, acc);
    cons(xa_be_wasm_set(xa_air_v_dst_name(d), 123, fx, xa_obj_wasm_simd(code, head(r))), tail(r))
}

/// Fold integer lanes k..n-1 of src into the i64 accumulator local tb with reduction rop (min/max select the lane
/// on lane < acc / lane > acc, as the AArch64 csel fold).
pub fn xa_be_wasm_vred_i(rop: Val, src: Val, ety: Val, k: Val, n: Val, fx: Val, mc: Val, acc: Val) -> Val {
    if (k >= n) {
        cons(acc, mc)
    } else {
        let tb = fx.get("tb");
        let tc = fx.get("tc");
        let r = xa_be_wasm_vlane_i64(src, ety, k, fx, mc, acc);
        let a1 = if ((rop == "min") || (rop == "max")) {
            xa_be_wasm_asm(
                head(r),
                lset(tc),
                lget(tc),
                lget(tb),
                lget(tc),
                lget(tb),
                op((if (rop == "min") { 83 } else { 85 })),
                select(),
                lset(tb)
            )
        } else {
            xa_be_wasm_asm(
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
                        else_(panic!("{}", concat("unsupported on wasm32: v.reduce ", rop)))
                    )
                ),
                lset(tb)
            )
        };
        xa_be_wasm_vred_i(rop, src, ety, al_wrap((k + 1)), n, fx, tail(r), a1)
    }
}

/// Fold float lanes k..n-1 of src into the f64 accumulator local tf: add/mul in lane order, min/max keeping a NaN
/// accumulator, else taking a NaN lane, else the ordered min/max (the AArch64 kit's fold, bit for bit).
pub fn xa_be_wasm_vred_f(rop: Val, src: Val, ety: Val, k: Val, n: Val, fx: Val, mc: Val, acc: Val) -> Val {
    if (k >= n) {
        cons(acc, mc)
    } else {
        let tf = fx.get("tf");
        let tf2 = fx.get("tf2");
        let r = xa_be_wasm_vlane_f64(src, ety, k, fx, mc, acc);
        let a1 = if ((rop == "min") || (rop == "max")) {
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
                op((if (rop == "min") { 101 } else { 102 })),
                op(114),
                select(),
                lset(tf)
            )
        } else {
            xa_be_wasm_asm(
                head(r),
                lset(tf2),
                lget(tf),
                lget(tf2),
                op(
                    xa_be_wasm_str_case(
                        rop,
                        "mul"(162),
                        "add"(160),
                        else_(panic!("{}", concat("unsupported on wasm32: v.reduce ", rop)))
                    )
                ),
                lset(tf)
            )
        };
        xa_be_wasm_vred_f(rop, src, ety, al_wrap((k + 1)), n, fx, tail(r), a1)
    }
}

/// Keep the reduction accumulator on the stack in lane order, including f32's wide intermediate.
pub fn xa_be_wasm_vred_stack(code: Val, src: Val, ety: Val, k: Val, n: Val, fx: Val, mc: Val, acc: Val) -> Val {
    if (k >= n) {
        cons(acc, mc)
    } else {
        let r = if al_truthy(&(xa_be_wasm_vfl_p(ety))) {
            xa_be_wasm_vlane_f64(src, ety, k, fx, mc, acc)
        } else {
            xa_be_wasm_vlane_i64(src, ety, k, fx, mc, acc)
        };
        xa_be_wasm_vred_stack(code, src, ety, al_wrap((k + 1)), n, fx, tail(r), (if (k == 0) { head(r) } else { cons(code, head(r)) }))
    }
}

/// Select a stack-fold instruction only where the scalar lane order and operand types stay unchanged.
pub fn xa_be_wasm_vred_stack_op(rop: Val, ety: Val) -> Val {
    if al_truthy(&(xa_be_wasm_vfl_p(ety))) {
        xa_be_wasm_str_case(rop, "add"(160), "mul"(162), else_(None))
    } else {
        xa_be_wasm_str_case(rop, "add"(124), "mul"(126), "and"(131), "or"(132), "xor"(133), else_(None))
    }
}

/// Lower v.reduce (add mul and or xor min max, default add) of all lanes in lane order: integer lanes in i64 then
/// wrapped to the lane width, float lanes in f64 with one final rounding for f32.
pub fn xa_be_wasm_emit_vreduce(ins: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let args = xa_air_inst_args(ins);
    let has_rop = al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"));
    let rop = if al_truthy(&(has_rop)) {
        string_downcase(xa_air_v_op_arg1(head(args)).to_string())
    } else {
        "add"
    };
    let rem = (if al_truthy(&(has_rop)) { tail(args) } else { args });
    let src = (if al_eq(xa_air_v_op_tag(head(rem)), sym("imm-type")) { nth(1, rem) } else { head(rem) });
    let vi = xa_be_wasm_vinfo(xa_be_wasm_vop_ty(src, fx));
    let ety = nth(0, vi);
    let d0 = xa_air_v_dst_name(head(xa_air_inst_dsts(ins)));
    let code = xa_be_wasm_vred_stack_op(rop, ety);
    if (!code.is_none()) {
        let r = xa_be_wasm_vred_stack(code, src, ety, 0, nth(1, vi), fx, mc, acc);
        let a = head(r);
        cons(
            (if (ety == "f32") { xa_be_wasm_set(d0, 125, fx, cons(182, a)) } else { (if (ety == "f64") { xa_be_wasm_set(d0, 124, fx, a) } else { xa_be_wasm_set(d0, 126, fx, xa_be_wasm_wrap(ety, a)) }) }),
            tail(r)
        )
    } else if al_truthy(&(xa_be_wasm_vfl_p(ety))) {
        let tf = fx.get("tf");
        let r0 = xa_be_wasm_vlane_f64(src, ety, 0, fx, mc, acc);
        let r1 = xa_be_wasm_vred_f(rop, src, ety, 1, nth(1, vi), fx, tail(r0), xa_obj_wasm_local_set(tf, head(r0)));
        let a2 = xa_obj_wasm_local_get(tf, head(r1));
        cons(
            if (ety == "f32") {
                xa_be_wasm_set(d0, 125, fx, cons(182, a2))
            } else {
                xa_be_wasm_set(d0, 124, fx, a2)
            },
            tail(r1)
        )
    } else {
        let tb = fx.get("tb");
        let r0 = xa_be_wasm_vlane_i64(src, ety, 0, fx, mc, acc);
        let r1 = xa_be_wasm_vred_i(rop, src, ety, 1, nth(1, vi), fx, tail(r0), xa_obj_wasm_local_set(tb, head(r0)));
        cons(
            xa_be_wasm_set(d0, 126, fx, xa_be_wasm_wrap(ety, xa_obj_wasm_local_get(tb, head(r1)))),
            tail(r1)
        )
    }
}

/// SIMD128-lowered v.* ops beyond v.load / v.store / v.zeroupper (used by the fail-closed pre-scan).
pub fn xa_be_wasm_simd_op_p(op: Val) -> Val {
    (
        (op == "v.add") ||
        (
            (op == "v.sub") ||
            (
                (op == "v.mul") ||
                (
                    (op == "v.min") ||
                    (
                        (op == "v.max") ||
                        (
                            (op == "v.and") ||
                            (
                                (op == "v.or") ||
                                (
                                    (op == "v.xor") ||
                                    (
                                        (op == "v.cmpeq") ||
                                        (
                                            (op == "v.cmpgt") ||
                                            (
                                                (op == "v.fma") ||
                                                (
                                                    (op == "v.sdot") ||
                                                    (
                                                        (op == "v.broadcast") ||
                                                        (
                                                            (op == "v.pack") ||
                                                            (
                                                                (op == "v.packh") ||
                                                                (
                                                                    (op == "v.extract") ||
                                                                    (
                                                                        (op == "v.movemask") ||
                                                                        (
                                                                            (op == "v.widen") ||
                                                                            (
                                                                                (op == "v.reduce") ||
                                                                                ((op == "v.div") || ((op == "v.sqrt") || ((op == "v.f16.widen") || (op == "v.f16.narrow"))))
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
}

/// Whether op is a v.* vector op (the fail-closed pre-scan width-checks every one of them).
pub fn xa_be_wasm_vop_p(op: Val) -> Val {
    (
        stringp(op) &&
        (
            (op.len() > 2) &&
            ((&op[0..2] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "v.")
        )
    )
}

/// Whether vector type ty is a 16-byte (vec T N), the only width SIMD128 holds in one v128.
pub fn xa_be_wasm_v128_ty_p(ty: Val) -> Val {
    (pairp(ty) && (al_eq(head(ty), sym("vec")) && (nth(3, xa_be_x64_vec_info(ty)) == 16)))
}

/// Whether any vector type among the dsts types is not 16 bytes wide.
pub fn xa_be_wasm_v_wide_dsts_p(dsts: Val) -> Val {
    if dsts.is_none() {
        None
    } else if al_truthy(&(xa_be_wasm_v_wide_ty_p(xa_air_v_param_type(head(dsts))))) {
        true
    } else {
        xa_be_wasm_v_wide_dsts_p(tail(dsts))
    }
}

/// Whether ty is a (vec T N) type that is not 16 bytes wide (scalar types are never wide).
pub fn xa_be_wasm_v_wide_ty_p(ty: Val) -> Val {
    (pairp(ty) && (al_eq(head(ty), sym("vec")) && (!al_truthy(&(xa_be_wasm_v128_ty_p(ty))))))
}

/// Whether v.* op names a vector type SIMD128 cannot hold: a v.load / v.store whose leading imm-type is not a 16-byte
/// vector, any other v.* op whose leading imm-type or result is a vector of another width (every vector operand is
/// some v.* op's result, so checking all of them covers every operand too).
pub fn xa_be_wasm_v_wide_p(op: Val, args: Val, dsts: Val) -> Val {
    let a0 = (if pairp(args) { head(args) } else { None });
    let ty = (if al_eq(xa_air_v_op_tag(a0), sym("imm-type")) { xa_air_v_op_arg1(a0) } else { None });
    if ((op == "v.load") || (op == "v.store")) {
        (!al_truthy(&(xa_be_wasm_v128_ty_p(ty))))
    } else if al_truthy(&(xa_be_wasm_v_wide_ty_p(ty))) {
        true
    } else {
        xa_be_wasm_v_wide_dsts_p(dsts)
    }
}

/// Pass 1 of bytecode peephole: elide single-use `local.set L; local.get L`, self-copy `local.get L; local.set L`,
/// dead `local.tee L` (0 gets), and turn dead `local.set L` into `drop`.
pub fn xa_be_wasm_peep_dead_rw(xs: Val, np: Val, gc: Val, sc: Val, tc: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if pairp(head(xs)) {
        xa_be_wasm_peep_dead_rw(tail(xs), np, gc, sc, tc, cons(head(xs), acc))
    } else if (head(xs) == 34) {
        let r1 = xa_obj_wasm_pp_uleb(tail(xs), 0, 1);
        let idx = head(r1);
        if ((idx >= np) && gc.get(idx).is_none()) {
            xa_be_wasm_peep_dead_rw(tail(r1), np, gc, sc, tc, acc)
        } else {
            let cp = xa_obj_wasm_pp_copy_imm(34, tail(xs), cons(34, acc));
            xa_be_wasm_peep_dead_rw(head(cp), np, gc, sc, tc, tail(cp))
        }
    } else if (head(xs) == 32) {
        let r1 = xa_obj_wasm_pp_uleb(tail(xs), 0, 1);
        let idx = head(r1);
        let sk = xa_obj_wasm_pp_skip_dbg(tail(r1), acc);
        let r2 = head(sk);
        if (pairp(r2) &&
            (!pairp(head(r2))) &&
            (head(r2) == 33) &&
            (head(xa_obj_wasm_pp_uleb(tail(r2), 0, 1)) == idx)) {
            xa_be_wasm_peep_dead_rw(tail(xa_obj_wasm_pp_uleb(tail(r2), 0, 1)), np, gc, sc, tc, tail(sk))
        } else {
            let cp = xa_obj_wasm_pp_copy_imm(32, tail(xs), cons(32, acc));
            xa_be_wasm_peep_dead_rw(head(cp), np, gc, sc, tc, tail(cp))
        }
    } else if (head(xs) == 33) {
        let r1 = xa_obj_wasm_pp_uleb(tail(xs), 0, 1);
        let idx = head(r1);
        let rest = tail(r1);
        if ((idx >= np) && gc.get(idx).is_none() && tc.get(idx).is_none()) {
            xa_be_wasm_peep_dead_rw(rest, np, gc, sc, tc, cons(26, acc))
        } else if ((idx >= np) && (sc.get(idx) == 1) && (gc.get(idx) == 1) && tc.get(idx).is_none()) {
            let sk = xa_obj_wasm_pp_skip_dbg(rest, acc);
            let rest2 = head(sk);
            if (pairp(rest2) && (!pairp(head(rest2))) && (head(rest2) == 32)) {
                let r2 = xa_obj_wasm_pp_uleb(tail(rest2), 0, 1);
                if (head(r2) == idx) {
                    xa_be_wasm_peep_dead_rw(tail(r2), np, gc, sc, tc, tail(sk))
                } else {
                    let cp = xa_obj_wasm_pp_copy_imm(33, tail(xs), cons(33, acc));
                    xa_be_wasm_peep_dead_rw(head(cp), np, gc, sc, tc, tail(cp))
                }
            } else {
                let cp = xa_obj_wasm_pp_copy_imm(33, tail(xs), cons(33, acc));
                xa_be_wasm_peep_dead_rw(head(cp), np, gc, sc, tc, tail(cp))
            }
        } else {
            let cp = xa_obj_wasm_pp_copy_imm(33, tail(xs), cons(33, acc));
            xa_be_wasm_peep_dead_rw(head(cp), np, gc, sc, tc, tail(cp))
        }
    } else {
        let cp = xa_obj_wasm_pp_copy_imm(head(xs), tail(xs), cons(head(xs), acc));
        xa_be_wasm_peep_dead_rw(head(cp), np, gc, sc, tc, tail(cp))
    }
}

/// Fold identity `i32.const 1; i32.and` (after bool), `i32.const -1; i32.and`, or `i64.const -1; i64.and`.
pub fn xa_be_wasm_peep_and_id(and_op: Val, next_prev: Val, rest: Val, acc: Val) -> Val {
    let sk = xa_obj_wasm_pp_skip_dbg(rest, acc);
    let r = head(sk);
    if (pairp(r) && (!pairp(head(r))) && (head(r) == and_op)) {
        vec![tail(r), next_prev, tail(sk)]
    } else {
        None
    }
}

/// Match `i64.const 3; i64.shl; [i64.const 8*K; i64.add/sub;] i64.const 3; i64.shr_s` right after a 32-bit or
/// narrower i64 producer (`i64.extend_i32_{s,u}` or `i64.load{8,16,32}_{s,u}`), unscaling `8*K -> K` (saving 6+ B).
pub fn xa_be_wasm_peep_narrow_unscale(after_prod: Val, acc_prod: Val) -> Val {
    let sk1 = xa_obj_wasm_pp_skip_dbg(after_prod, acc_prod);
    let r1 = head(sk1);
    if (!(pairp(r1) &&
        (!pairp(head(r1))) &&
        (head(r1) == 66) &&
        pairp(tail(r1)) &&
        (!pairp(head(tail(r1)))) &&
        (head(tail(r1)) == 3))) {
        None
    } else {
        let sk2 = xa_obj_wasm_pp_skip_dbg(tail(tail(r1)), tail(sk1));
        let r2 = head(sk2);
        if (!(pairp(r2) && (!pairp(head(r2))) && (head(r2) == 134))) {
            None
        } else {
            let sk3 = xa_obj_wasm_pp_skip_dbg(tail(r2), tail(sk2));
            let r3 = head(sk3);
            if (!(pairp(r3) && (!pairp(head(r3))) && (head(r3) == 66) && pairp(tail(r3)))) {
                None
            } else {
                let sl = xa_be_wasm_peep_sleb(tail(r3), 0, 1);
                let cv = head(sl);
                let sk4 = xa_obj_wasm_pp_skip_dbg(tail(sl), tail(sk3));
                let r4 = head(sk4);
                if ((cv == 3) && pairp(r4) && (!pairp(head(r4))) && (head(r4) == 135)) {
                    vec![tail(r4), None, tail(sk4)]
                } else if (numberp(cv) &&
                    (cv >= -2147483648) &&
                    (cv <= 2147483640) &&
                    ((cv & 7) == 0) &&
                    pairp(r4) &&
                    (!pairp(head(r4))) &&
                    ((head(r4) == 124) || (head(r4) == 125))) {
                    let aop = head(r4);
                    let sk5 = xa_obj_wasm_pp_skip_dbg(tail(r4), tail(sk4));
                    let r5 = head(sk5);
                    if (!(pairp(r5) &&
                        (!pairp(head(r5))) &&
                        (head(r5) == 66) &&
                        pairp(tail(r5)) &&
                        (!pairp(head(tail(r5)))) &&
                        (head(tail(r5)) == 3))) {
                        None
                    } else {
                        let sk6 = xa_obj_wasm_pp_skip_dbg(tail(tail(r5)), tail(sk5));
                        let r6 = head(sk6);
                        if (pairp(r6) && (!pairp(head(r6))) && (head(r6) == 135)) {
                            let k = (cv >> 3);
                            let a1 = (if (k == 0) { tail(sk6) } else { cons(aop, xa_obj_wasm_i64_const(k, tail(sk6))) });
                            vec![tail(r6), None, a1]
                        } else {
                            None
                        }
                    }
                } else {
                    None
                }
            }
        }
    }
}

/// Classify function name `nm` + approximate token count `ntok` into a 1-char LZ77 cluster prefix:
/// "0" = runtime `rt_*`, "1" = small getters/stubs (`<= 45` tokens), "2" = `make-*` constructors, "3" = other.
// local
fn xa_be_wasm_kind_pfx(nm: Val, ntok: Val) -> Val {
    let n = nm.len();
    if ((n >= 3) &&
        ((&nm[0..3] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "rt_")) {
        "0"
    } else if (ntok <= 45) {
        "1"
    } else if al_truthy(&({
        let sl = string_find(nm, "/make-", 0);
        (
            (sl >= 0) ||
            (
                (n >= 5) &&
                ((&nm[0..5] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "make-")
            )
        )
    })) {
        "2"
    } else {
        "3"
    }
}

/// Build map `old-idx -> func-name` from `nms` starting at `i`.
pub fn xa_be_wasm_nm_map(nms: Val, i: Val, m: Val) -> Val {
    if nms.is_none() {
        m
    } else {
        xa_be_wasm_nm_map(tail(nms), al_wrap((i + 1)), map_put(m, i, head(nms)))
    }
}

/// Lexicographic byte comparison `a < b` (tail-recursive, Stage-0 safe).
// local
fn xa_be_wasm_str_lt(a: Val, b: Val, i: Val, na: Val, nb: Val) -> Val {
    if (i >= na) {
        (na < nb)
    } else if (i >= nb) {
        None
    } else {
        let ca = al_at(a, i);
        let cb = al_at(b, i);
        if (ca == cb) {
            xa_be_wasm_str_lt(a, b, al_wrap((i + 1)), na, nb)
        } else {
            (ca < cb)
        }
    }
}

/// Compare two `(name . (old-idx . fn-rec))` entries by `(name, old-idx)` ascending.
// local
fn xa_be_wasm_nm_lt(a: Val, b: Val) -> Val {
    let sa = head(a);
    let sb = head(b);
    if (sa == sb) {
        (head(tail(a)) < head(tail(b)))
    } else {
        xa_be_wasm_str_lt(sa, sb, 0, sa.len(), sb.len())
    }
}

/// Merge two name-sorted entry lists.
// local
fn xa_be_wasm_nm_merge(a: Val, b: Val, acc: Val) -> Val {
    if a.is_none() {
        xa_obj_wasm_bs(b, acc)
    } else if b.is_none() {
        xa_obj_wasm_bs(a, acc)
    } else if al_truthy(&(xa_be_wasm_nm_lt(head(a), head(b)))) {
        xa_be_wasm_nm_merge(tail(a), b, cons(head(a), acc))
    } else {
        xa_be_wasm_nm_merge(a, tail(b), cons(head(b), acc))
    }
}

/// Merge adjacent sorted run pairs in one tail-recursive pass.
// local
fn xa_be_wasm_nm_pass(runs: Val, acc: Val) -> Val {
    if runs.is_none() {
        acc
    } else if tail(runs).is_none() {
        cons(head(runs), acc)
    } else {
        xa_be_wasm_nm_pass(tail(tail(runs)), cons(reverse(xa_be_wasm_nm_merge(head(runs), head(tail(runs)), None)), acc))
    }
}

/// Repeatedly merge name-sorted runs until one sorted list remains (tail-recursive, Stage-0 safe).
// local
fn xa_be_wasm_nm_fold(runs: Val) -> Val {
    if runs.is_none() {
        None
    } else if tail(runs).is_none() {
        head(runs)
    } else {
        xa_be_wasm_nm_fold(xa_be_wasm_nm_pass(runs, None))
    }
}

/// Count non-`dbg` tokens in a reversed body so `-g` DWARF markers never alter LZ77 function clustering.
// local
fn xa_be_wasm_nodbg_len(xs: Val, n: Val) -> Val {
    if xs.is_none() {
        n
    } else if (pairp(head(xs)) && al_eq(head(head(xs)), sym("dbg"))) {
        xa_be_wasm_nodbg_len(tail(xs), n)
    } else {
        xa_be_wasm_nodbg_len(tail(xs), al_wrap((n + 1)))
    }
}

/// Re-key cold hot-entries with `((cat kind-pfx nm) . (old-idx . fn-rec))` for LZ77-friendly clustering.
// local
fn xa_be_wasm_rekey_nm(es: Val, nm_m: Val, acc: Val) -> Val {
    if es.is_none() {
        reverse(acc)
    } else {
        let e = head(es);
        let idx = head(tail(e));
        let rev_body = nth(2, tail(tail(e)));
        let nm = {
            let v = nm_m.get(idx);
            if v.is_none() {
                ""
            } else {
                v
            }
        };
        let k = concat(xa_be_wasm_kind_pfx(nm, xa_be_wasm_nodbg_len(rev_body, 0)), nm);
        xa_be_wasm_rekey_nm(tail(es), nm_m, cons(cons(k, tail(e)), acc))
    }
}

/// Partition hot-entries `es` into `(cons named unnamed)` using `nm-m`, keeping unnamed thunks for the contiguous tail.
// local
fn xa_be_wasm_split_named(es: Val, nm_m: Val, named: Val, unnamed: Val) -> Val {
    if es.is_none() {
        cons(reverse(named), reverse(unnamed))
    } else {
        let e = head(es);
        let idx = head(tail(e));
        if xa_be_wasm_debug_name(nm_m.get(idx)).is_none() {
            xa_be_wasm_split_named(tail(es), nm_m, named, cons(cons("", tail(e)), unnamed))
        } else {
            xa_be_wasm_split_named(tail(es), nm_m, cons(e, named), unnamed)
        }
    }
}

/// Order surviving functions for `--wasm-compact`: top `128 - nimp` hottest named callees in 1-byte ULEB128 indices,
/// remaining named functions clustered by `(kind, name)` for Gzip LZ77 matches, and unnamed thunks at the tail.
// local
fn xa_be_wasm_compact_order(fs: Val, nimp: Val, seen: Val, all_nms: Val) -> Val {
    let cnts = xa_obj_wasm_pp_call_counts(fs, nimp, seen, HashMap::new());
    let sorted = xa_obj_wasm_pp_sort_hot(xa_obj_wasm_pp_hot_ents(fs, nimp, seen, cnts, None));
    let nm_m = xa_be_wasm_nm_map(all_nms, 0, HashMap::new());
    let part = xa_be_wasm_split_named(sorted, nm_m, None, None);
    let sp = xa_obj_wasm_pp_split(head(part), al_wrap((128 - nimp)), None);
    let hot = head(sp);
    let cold = xa_be_wasm_nm_fold(xa_obj_elf_singletons(xa_be_wasm_rekey_nm(tail(sp), nm_m, None), None));
    let thunks = xa_be_wasm_nm_fold(xa_obj_elf_singletons(tail(part), None));
    xa_append_fast(hot, xa_append_fast(cold, thunks))
}

/// Compact Wasm32 shaker: places the top `128 - nimp` hottest named callees in 1-byte ULEB128 indices `nimp..127`,
/// clusters remaining named functions by `(kind, name)` for Gzip LZ77 matches, and keeps unnamed thunks at the tail.
pub fn xa_be_wasm_shake_compact(fs: Val, nimp: Val, roots: Val, all_nms: Val) -> Val {
    let seen = xa_obj_wasm_pp_reach(roots, xa_obj_wasm_pp_callmap(fs, nimp, HashMap::new()), HashMap::new());
    let imp_m = xa_obj_wasm_pp_imp_map(0, nimp, HashMap::new());
    if (al_wrap((nimp + seen.len())) <= 128) {
        let remap = xa_obj_wasm_pp_renum(fs, nimp, nimp, seen, imp_m);
        cons(xa_obj_wasm_pp_keep(fs, nimp, seen, remap, None), remap)
    } else {
        let ordered = xa_be_wasm_compact_order(fs, nimp, seen, all_nms);
        let remap = xa_obj_wasm_pp_hot_renum(ordered, nimp, imp_m);
        cons(xa_obj_wasm_pp_hot_keep(ordered, remap, None), remap)
    }
}

/// Like `xa-be-wasm-shake-compact`, returning `(list funcs remap exact-dbg-rows lmaps)` so `-g` preserves exact Code bytes.
pub fn xa_be_wasm_shake_compact_dbg(fs: Val, nimp: Val, roots: Val, all_nms: Val) -> Val {
    let seen = xa_obj_wasm_pp_reach(roots, xa_obj_wasm_pp_callmap(fs, nimp, HashMap::new()), HashMap::new());
    let imp_m = xa_obj_wasm_pp_imp_map(0, nimp, HashMap::new());
    if (al_wrap((nimp + seen.len())) <= 128) {
        let remap = xa_obj_wasm_pp_renum(fs, nimp, nimp, seen, imp_m);
        let kr = xa_obj_wasm_pp_keep_dbg(fs, nimp, seen, remap, None, None, None);
        vec![nth(0, kr), remap, nth(1, kr), nth(2, kr)]
    } else {
        let ordered = xa_be_wasm_compact_order(fs, nimp, seen, all_nms);
        let remap = xa_obj_wasm_pp_hot_renum(ordered, nimp, imp_m);
        let kr = xa_obj_wasm_pp_hot_keep_dbg(ordered, remap, None, None, None);
        vec![nth(0, kr), remap, nth(1, kr), nth(2, kr)]
    }
}

/// True when operand `opnd` is a non-heap-pointer immediate (`imm-i` within 61-bit fixnum range, or `imm-nil`/`imm-true`/`imm-bool`).
/// Rejects wide BigInt `imm-i` constants (which lower to heap BigInt objects via `xbig_*` and MUST stay GC-rooted).
// local
fn xa_be_wasm_imm_const_opnd_p(opnd: Val) -> Val {
    let tg = xa_air_v_op_tag(opnd);
    if (al_eq(tg, sym("imm-nil")) || al_eq(tg, sym("imm-true")) || al_eq(tg, sym("imm-bool"))) {
        true
    } else if al_eq(tg, sym("imm-i")) {
        let v = xa_air_v_op_arg1(opnd);
        (numberp(v) && ((!f64p(v)) && ((v >= -1152921504606846976) && (v <= 1152921504606846975))))
    } else {
        None
    }
}

/// True when any block in `blks[i..nb-1]` carries the `"handler"` attribute (in-function catch handler).
// local
fn xa_be_wasm_imm_has_hnd_p(blks: Val, i: i64, nb: i64) -> Val {
    if (i >= nb) {
        None
    } else if al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(xa_air_v_blk_at(blks, i)), "handler"))) {
        true
    } else {
        xa_be_wasm_imm_has_hnd_p(blks, al_wrap((i + 1)), nb)
    }
}

/// Scan instructions of one block to collect proven non-heap-pointer (`fix` / `nil` / `t`) `val` names.
/// In block 0 before any GC safepoint (and only when `has-hnd` is false, so failed `chk_i64` cannot jump to an
/// in-function catch handler), `call.rt rt_wasm_chk_i64(v)` proves `v` is a tagged fixnum for its lifetime.
// local
fn xa_be_wasm_imm_insts(insts: Val, i: Val, n: Val, imm_m: Val, imm_fns: Val, blk0_p: Val, has_hnd: Val, safe_seen: Val, empty_ng: Val) -> Val {
    if (i >= n) {
        imm_m
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        let dst = xa_air_sroa_dst1(ins);
        let m1 = (if (al_truthy(&(dst)) &&
            (op == "h.const") &&
            pairp(args) &&
            al_truthy(&(xa_be_wasm_imm_const_opnd_p(head(args))))) { map_put(imm_m, dst, true) } else { (if (al_truthy(&(dst)) && (op == "l.tag.fix")) { map_put(imm_m, dst, true) } else { (if ((op == "call.rt") && pairp(args)) { {
            let cn = xa_air_v_callee_name(args);
            if (al_truthy(&(dst)) && (!al_truthy(&(has_hnd))) && (cn == "rt_wasm_sget_i64")) {
                map_put(imm_m, dst, true)
            } else if (al_truthy(&(blk0_p)) &&
                (!al_truthy(&(has_hnd))) &&
                (!al_truthy(&(safe_seen))) &&
                (cn == "rt_wasm_chk_i64") &&
                (xa_list_len(args) == 2) &&
                al_eq(xa_air_v_op_tag(nth(1, args)), sym("var"))) {
                map_put(imm_m, xa_air_v_op_arg1(nth(1, args)), true)
            } else {
                imm_m
            }
        } } else { (if (al_truthy(&(dst)) &&
            ((op == "call") || (op == "call.u")) &&
            pairp(args) &&
            (!imm_fns.get(xa_air_v_callee_name(args)).is_none())) { map_put(imm_m, dst, true) } else { imm_m }) }) }) });
        let ss1 = if al_truthy(&(safe_seen)) {
            safe_seen
        } else {
            (if al_truthy(&(blk0_p)) { xa_be_wasm_safepoint_p(ins, empty_ng) } else { None })
        };
        xa_be_wasm_imm_insts(insts, al_wrap((i + 1)), n, m1, imm_fns, blk0_p, has_hnd, ss1, empty_ng)
    }
}

/// Scan all blocks of `fn` to collect proven non-heap-pointer `val` names.
// local
fn xa_be_wasm_imm_blks(blks: Val, bi: Val, nb: Val, imm_m: Val, imm_fns: Val, has_hnd: Val, empty_ng: Val) -> Val {
    if (bi >= nb) {
        imm_m
    } else {
        let b = xa_air_v_blk_at(blks, bi);
        let insts = xa_air_blk_insts(b);
        let m1 = xa_be_wasm_imm_insts(insts, 0, xa_air_v_ninsts(insts), imm_m, imm_fns, (bi == 0), has_hnd, None, empty_ng);
        xa_be_wasm_imm_blks(blks, al_wrap((bi + 1)), nb, m1, imm_fns, has_hnd, empty_ng)
    }
}

/// True when every return terminator across `blks` yields a proven non-heap-pointer immediate (rejecting unknown forms).
// local
fn xa_be_wasm_imm_rets_ok_p(blks: Val, bi: Val, nb: Val, imm_m: Val, imm_fns: Val) -> Val {
    if (bi >= nb) {
        true
    } else {
        let b = xa_air_v_blk_at(blks, bi);
        let tm = xa_air_blk_term(b);
        let op = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
        let ta = (if tm.is_none() { None } else { xa_air_term_args(tm) });
        let ok = (if (op == "ret") { if (xa_list_len(ta) == 1) {
            al_or(
                xa_be_wasm_imm_const_opnd_p(head(ta)),
                || (
                    al_eq(xa_air_v_op_tag(head(ta)), sym("var")) &&
                    (!imm_m.get(xa_air_v_op_arg1(head(ta))).is_none())
                )
            )
        } else {
            None
        } } else { (if (op == "tailcall.rt") { (pairp(ta) && (xa_air_v_callee_name(ta) == "rt_wasm_sget_i64")) } else { (if ((op == "tailcall") || (op == "tailcall.u")) { (pairp(ta) && (!imm_fns.get(xa_air_v_callee_name(ta)).is_none())) } else { (if ((op == "jump") ||
            (op == "br") ||
            (op == "switch") ||
            (op == "trap") ||
            (op == "unreachable") ||
            (op == "h.case")) { true } else { None }) }) }) });
        if al_truthy(&(ok)) {
            xa_be_wasm_imm_rets_ok_p(blks, al_wrap((bi + 1)), nb, imm_m, imm_fns)
        } else {
            None
        }
    }
}

/// Collect names of 1-val-return functions in `fns` whose return value is proven immediate (`fix`/`nil`/`t`).
pub fn xa_be_wasm_imm_ret_round(fns: Val, imm_fns: Val, acc: Val, empty_ng: Val) -> Val {
    if fns.is_none() {
        acc
    } else {
        let fn_ = head(fns);
        let rets = xa_air_fn_rets(fn_);
        let blks = xa_air_fn_blocks(fn_);
        let nb = xa_air_v_nblks(blks);
        let ok = if (xa_list_len(rets) == 1) {
            if (head(rets) == "val") {
                if (nb > 0) {
                    {
                        let hh = xa_be_wasm_imm_has_hnd_p(blks, 0, nb);
                        let im = xa_be_wasm_imm_blks(blks, 0, nb, HashMap::new(), imm_fns, hh, empty_ng);
                        xa_be_wasm_imm_rets_ok_p(blks, 0, nb, im, imm_fns)
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        };
        xa_be_wasm_imm_ret_round(tail(fns), imm_fns, (if al_truthy(&(ok)) { map_put(acc, xa_air_fn_name(fn_), true) } else { acc }), empty_ng)
    }
}

/// Stamp `"nogc-imm"` fact onto proven immediate `val` entries in `vt` while preserving all 6 SSA metadata fields.
// local
fn xa_be_wasm_stamp_vt(ks: Val, vt: Val) -> Val {
    if ks.is_none() {
        vt
    } else {
        let k = head(ks);
        let e = vt.get(k);
        let vt1 = if (pairp(e) &&
                (xa_be_wasm_tyname(nth(1, e)) == "val") &&
                (!(al_truthy(&(xa_air_v_has_fact_p(nth(2, e), "fix"))))) &&
                (!(al_truthy(&(xa_air_v_has_fact_p(nth(2, e), "nogc-imm")))))) {
            map_put(vt, k, cons(nth(0, e), cons(nth(1, e), cons(cons("nogc-imm", nth(2, e)), tail(tail(tail(e)))))))
        } else {
            vt
        };
        xa_be_wasm_stamp_vt(tail(ks), vt1)
    }
}

/// Stamp "nogc-imm" across all functions in `fns` using `imm-fns`.
pub fn xa_be_wasm_stamp_imm_fns(fns: Val, imm_fns: Val, empty_ng: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        let fn_ = head(fns);
        let blks = xa_air_fn_blocks(fn_);
        let nb = xa_air_v_nblks(blks);
        let im = if (nb > 0) {
            xa_be_wasm_imm_blks(blks, 0, nb, HashMap::new(), imm_fns, xa_be_wasm_imm_has_hnd_p(blks, 0, nb), empty_ng)
        } else {
            HashMap::new()
        };
        let fn1 = if (im.len() == 0) {
            fn_
        } else {
            {
                let vt0 = xa_air_fn_valtbl(fn_);
                let vt1 = xa_be_wasm_stamp_vt(map_keys(im), vt0);
                xa_air_mk_fn(
                    xa_air_fn_name(fn_),
                    xa_air_fn_params(fn_),
                    xa_air_fn_rets(fn_),
                    xa_air_fn_effects(fn_),
                    xa_air_fn_caps(fn_),
                    blks,
                    vt1,
                    xa_air_fn_valord(fn_),
                    xa_air_fn_blkidx(fn_),
                    xa_air_fn_attrs(fn_)
                )
            }
        };
        xa_be_wasm_stamp_imm_fns(tail(fns), imm_fns, empty_ng, cons(fn1, acc))
    }
}

/// Recompute cached `$g_tsb` from restored `$fp` (0 when `$fp == 0`, else `(fp - 8) - 8 * load_i32(fp - 8)`),
/// using i32 scratch local `tmp` so unwind/host-return/reset paths never leave `$g_tsb` pointing at an unwound frame.
pub fn xa_be_wasm_sync_tsb_from_fp(tmp: Val, acc: Val) -> Val {
    xa_be_wasm_asm(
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
}

/// Write `$g_tsb` from local `loc` strictly in `--wasm-compact` mode (zero readers exist in default mode).
pub fn xa_be_wasm_set_tsb_opt(loc: Val, mc: Val, acc: Val) -> Val {
    if al_truthy(&(xa_be_wasm_o(mc, "compact"))) {
        xa_be_wasm_asm(acc, lget(loc), gset(xa_be_wasm_g_tsb()))
    } else {
        acc
    }
}

/// Zero `n` 8-byte GC shadow slots at `tsb`: direct `i64.store 0` for `n <= 4` avoids V8/JSC dynamic `memory.fill` stubs.
pub fn xa_be_wasm_pro_zero_slots(tsb: Val, n: Val, nb: Val, acc: Val) -> Val {
    xa_be_wasm_asm(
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
}

/// Sync `$g_tsb` from restored `$fp` strictly in `--wasm-compact` mode.
pub fn xa_be_wasm_sync_tsb_opt(tmp: Val, mc: Val, acc: Val) -> Val {
    if al_truthy(&(xa_be_wasm_o(mc, "compact"))) {
        xa_be_wasm_sync_tsb_from_fp(tmp, acc)
    } else {
        acc
    }
}

/// Estimate post-treeing local count before coloring for `no-nat-pure` / `cold-wrap` eligibility.
pub fn xa_be_wasm_est_nlocals(ntot: Val, kc: Val, srm: Val, trees: Val) -> Val {
    let d = al_wrap((ntot - al_wrap((kc.len() + al_wrap((srm.len() + trees.len()))))));
    if (d < 0) {
        0
    } else {
        d
    }
}

/// Seed `mchk` with proven linear-memory span `[0, align8(N))` right after a constant-size `l.alloc`.
pub fn xa_be_wasm_mchk_alloc_seed(ins: Val) -> Val {
    if (!(xa_air_inst_op(ins).to_string() == "l.alloc")) {
        HashMap::new()
    } else {
        let args = xa_air_inst_args(ins);
        let ds = xa_air_inst_dsts(ins);
        if (pairp(args) && pairp(ds) && al_truthy(&(xa_be_wasm_alloc_imm_p(nth(0, args))))) {
            let sz = xa_be_wasm_align(xa_air_v_op_arg1(nth(0, args)), 8);
            if (sz >= 8) {
                map_put(HashMap::new(), xa_air_v_dst_name(head(ds)).to_string(), map_put(HashMap::new(), 0, sz))
            } else {
                HashMap::new()
            }
        } else {
            HashMap::new()
        }
    }
}

/// Map both `flbl` and `clbl` entries of `fn-lbl-map` to their AIR function names in `m`.
// local
fn xa_be_wasm_mvn_flm_map(ks: Val, flm: Val, m: Val) -> Val {
    if ks.is_none() {
        m
    } else {
        let nm = head(ks);
        let h = flm.get(nm);
        let m1 = (if (pairp(h) && stringp(nth(0, h))) { map_put(m, nth(0, h), nm) } else { m });
        let m2 = if (pairp(h) && pairp(tail(h)) && stringp(nth(1, h))) {
            map_put(m1, nth(1, h), nm)
        } else {
            m1
        };
        xa_be_wasm_mvn_flm_map(tail(ks), flm, map_put(m2, nm, nm))
    }
}

/// Map runtime label map `rt-name -> flbl` into `lbl->fn` map `m`.
// local
fn xa_be_wasm_mvn_rlm_map(ks: Val, rlm: Val, m: Val) -> Val {
    if ks.is_none() {
        m
    } else {
        let nm = head(ks);
        let l = rlm.get(nm);
        xa_be_wasm_mvn_rlm_map(tail(ks), rlm, (if stringp(l) { map_put(map_put(m, l, nm), nm, nm) } else { map_put(m, nm, nm) }))
    }
}

/// Record identity entries `name -> name` for all AIR functions in `fns`.
// local
fn xa_be_wasm_mvn_fn_ids(fns: Val, m: Val) -> Val {
    if fns.is_none() {
        m
    } else {
        xa_be_wasm_mvn_fn_ids(tail(fns), map_put(m, xa_air_fn_name(head(fns)), xa_air_fn_name(head(fns))))
    }
}

/// Seed any operand whose symbol/label resolves to a function in `l2n` (recursing into `blk-ref`/`sw-arm`).
// local
fn xa_be_wasm_mvn_seed_ops(ops: Val, l2n: Val, seeds: Val) -> Val {
    if ops.is_none() {
        seeds
    } else {
        let o = head(ops);
        let tg = xa_air_v_op_tag(o);
        if (al_eq(tg, sym("imm-sym")) ||
            al_eq(tg, sym("imm-str")) ||
            al_eq(tg, sym("sym")) ||
            al_eq(tg, sym("lbl")) ||
            al_eq(tg, sym("imm-s"))) {
            let a1 = xa_air_v_op_arg1(o);
            let hit = (if ((!a1.is_none()) && (stringp(a1) || symbolp(a1))) { l2n.get(a1.to_string()) } else { None });
            xa_be_wasm_mvn_seed_ops(tail(ops), l2n, (if hit.is_none() { seeds } else { map_put(seeds, hit, true) }))
        } else if al_eq(tg, sym("blk-ref")) {
            xa_be_wasm_mvn_seed_ops(xa_append_fast(xa_air_v_op_arg2(o), tail(ops)), l2n, seeds)
        } else if al_eq(tg, sym("sw-arm")) {
            xa_be_wasm_mvn_seed_ops(cons(xa_air_v_op_arg2(o), tail(ops)), l2n, seeds)
        } else {
            xa_be_wasm_mvn_seed_ops(tail(ops), l2n, seeds)
        }
    }
}

/// Scan instructions of one block seeding closure-addressed functions into `seeds`.
// local
fn xa_be_wasm_mvn_scan_insts(insts: Val, i: Val, n: Val, l2n: Val, seeds: Val) -> Val {
    if (i >= n) {
        seeds
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        let s1 = (if (op == "h.clo.new") { {
            let cn = xa_air_v_callee_name(args);
            let hit = (if stringp(cn) { l2n.get(cn) } else { None });
            let s0 = xa_be_wasm_mvn_seed_ops(tail(args), l2n, seeds);
            if hit.is_none() {
                if stringp(cn) {
                    map_put(s0, cn, true)
                } else {
                    s0
                }
            } else {
                map_put(s0, hit, true)
            }
        } } else { (if ((op == "call") || (op == "call.u") || (op == "call.rt")) { {
            let ds = xa_air_inst_dsts(ins);
            let s0 = xa_be_wasm_mvn_seed_ops(tail(args), l2n, seeds);
            if (pairp(ds) && pairp(tail(ds))) {
                let cn = xa_air_v_callee_name(args);
                let hit = (if stringp(cn) { l2n.get(cn) } else { None });
                if hit.is_none() {
                    if stringp(cn) {
                        map_put(s0, cn, true)
                    } else {
                        s0
                    }
                } else {
                    map_put(s0, hit, true)
                }
            } else {
                s0
            }
        } } else { xa_be_wasm_mvn_seed_ops(args, l2n, seeds) }) });
        xa_be_wasm_mvn_scan_insts(insts, al_wrap((i + 1)), n, l2n, s1)
    }
}

/// Scan all blocks of function `nm` collecting `$mvn` seeds and forward tail-call adjacency `tadj`.
// local
fn xa_be_wasm_mvn_scan_blks(nm: Val, blks: Val, i: Val, n: Val, l2n: Val, seeds: Val, tadj: Val) -> Val {
    if (i >= n) {
        cons(seeds, tadj)
    } else {
        let b = xa_air_v_blk_at(blks, i);
        let insts = xa_air_blk_insts(b);
        let s1 = xa_be_wasm_mvn_scan_insts(insts, 0, xa_air_v_ninsts(insts), l2n, seeds);
        let tm = xa_air_blk_term(b);
        let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
        if ((top == "tailcall") || (top == "tailcall.u") || (top == "tailcall.rt")) {
            let targs = xa_air_term_args(tm);
            let cal0 = xa_air_v_callee_name(targs);
            let cal = if stringp(cal0) {
                {
                    let h = l2n.get(cal0);
                    if h.is_none() {
                        cal0
                    } else {
                        h
                    }
                }
            } else {
                None
            };
            let s2 = xa_be_wasm_mvn_seed_ops(tail(targs), l2n, s1);
            let ta2 = (if stringp(cal) { map_put(tadj, nm, cons(cal, tadj.get(nm))) } else { tadj });
            xa_be_wasm_mvn_scan_blks(nm, blks, al_wrap((i + 1)), n, l2n, s2, ta2)
        } else {
            let s2 = (if tm.is_none() { s1 } else { xa_be_wasm_mvn_seed_ops(xa_air_term_args(tm), l2n, s1) });
            xa_be_wasm_mvn_scan_blks(nm, blks, al_wrap((i + 1)), n, l2n, s2, tadj)
        }
    }
}

/// Scan all functions in `fns` for `var-results`/multi-result, closure address-taken seeds, and forward tail-call edges.
// local
fn xa_be_wasm_mvn_scan_fns(fns: Val, l2n: Val, seeds: Val, tadj: Val) -> Val {
    if fns.is_none() {
        cons(seeds, tadj)
    } else {
        let f = head(fns);
        let nm = xa_air_fn_name(f);
        let s0 = if (al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(f), "var-results"))) ||
                pairp(tail(xa_air_fn_rets(f)))) {
            map_put(seeds, nm, true)
        } else {
            seeds
        };
        let blks = xa_air_fn_blocks(f);
        let r = xa_be_wasm_mvn_scan_blks(nm, blks, 0, xa_air_v_nblks(blks), l2n, s0, tadj);
        xa_be_wasm_mvn_scan_fns(tail(fns), l2n, head(r), tail(r))
    }
}

/// Seed functions whose labels appear in a list of label strings `lbls` or `(47 lbl)` data IR directives.
// local
fn xa_be_wasm_mvn_seed_lbls(lbls: Val, l2n: Val, seeds: Val) -> Val {
    if lbls.is_none() {
        seeds
    } else {
        let hit = l2n.get(head(lbls).to_string());
        xa_be_wasm_mvn_seed_lbls(tail(lbls), l2n, (if hit.is_none() { seeds } else { map_put(seeds, hit, true) }))
    }
}

/// Seed functions referenced by `(47 lbl)` quad-label directives in normalized data IR `ins`.
// local
fn xa_be_wasm_mvn_seed_data(ins: Val, l2n: Val, seeds: Val) -> Val {
    if ins.is_none() {
        seeds
    } else {
        let x = head(ins);
        let hit = (if (pairp(x) && (head(x) == 47) && stringp(nth(1, x))) { l2n.get(nth(1, x)) } else { None });
        xa_be_wasm_mvn_seed_data(tail(ins), l2n, (if hit.is_none() { seeds } else { map_put(seeds, hit, true) }))
    }
}

/// Compute closed-world set of AIR functions whose `$mvn` global can ever be read (`var-results`, thunks, tail-callees).
pub fn xa_be_wasm_mvn_obs_set(fns: Val, bclo_flbls: Val, cmod: Val, flm: Val, rlm: Val) -> Val {
    let l0 = xa_be_wasm_mvn_fn_ids(fns, HashMap::new());
    let l1 = (if mapp(flm) { xa_be_wasm_mvn_flm_map(map_keys(flm), flm, l0) } else { l0 });
    let l2n = (if mapp(rlm) { xa_be_wasm_mvn_rlm_map(map_keys(rlm), rlm, l1) } else { l1 });
    let sc = xa_be_wasm_mvn_scan_fns(fns, l2n, HashMap::new(), HashMap::new());
    let s1 = xa_be_wasm_mvn_seed_lbls(bclo_flbls, l2n, head(sc));
    let s2 = if cmod.is_none() {
        s1
    } else {
        xa_be_wasm_mvn_seed_data(xa_norm_insts(xa_cmod_xcmdata(cmod)), l2n, s1)
    };
    xa_obj_wasm_pp_reach(map_keys(s2), tail(sc), HashMap::new())
}

/// Build optional post-coloring `nat` patch descriptor for `xa-be-wasm-finish-one`, or nil when inapplicable.
pub fn xa_be_wasm_nat_patch_spec(fx: Val, mc: Val) -> Val {
    let nat = fx.get("nat");
    let ng = fx.get("noguard");
    if ((!al_truthy(&(fx.get("framed")))) ||
        nat.is_none() ||
        (nat <= 0) ||
        al_truthy(&(fx.get("ssp384"))) ||
        al_truthy(&(xa_be_wasm_o(mc, "no-tail-call"))) ||
        (!(al_truthy(&(xa_be_wasm_outlined_frame_p(fx, mc)))))) {
        None
    } else if al_truthy(&(fx.get("ssp-only"))) {
        let pf = nth(
            0,
            xa_be_wasm_fn_info((if al_truthy(&(ng)) { "__wasm_pro_nat_ng" } else { "__wasm_pro_nat" }), mc)
        );
        let ef = if al_truthy(&(xa_be_wasm_o(mc, "compact"))) {
            {
                let ei = xa_be_wasm_fn_info("__wasm_epi_ssp", mc);
                if ei.is_none() {
                    None
                } else {
                    nth(0, ei)
                }
            }
        } else {
            None
        };
        vec![sym("ssp"), nat, 0, 0, pf, ef, None]
    } else if al_truthy(&(xa_be_wasm_o(mc, "compact"))) {
        let rb0 = fx.get("rb-alloca");
        let pf = nth(0, xa_be_wasm_fn_info((if al_truthy(&(ng)) { "__wasm_pro_ng" } else { "__wasm_pro" }), mc));
        let pvi = xa_be_wasm_fn_info((if al_truthy(&(ng)) { "__wasm_pro_v_ng" } else { "__wasm_pro_v" }), mc);
        vec![
            sym("pro"),
            nat,
            0,
            rb0,
            pf,
            (if pvi.is_none() { None } else { nth(0, pvi) }),
            (fx.get("alloca").len() > 0)
        ]
    } else {
        None
    }
}

/// Skip `(dbg src)` markers from forward stream `xs`, prepending them onto `acc`: `(rest . acc)`.
// local
fn xa_be_wasm_pn_dbg(xs: Val, acc: Val) -> Val {
    if (pairp(xs) && pairp(head(xs)) && al_eq(head(head(xs)), sym("dbg"))) {
        xa_be_wasm_pn_dbg(tail(xs), cons(head(xs), acc))
    } else {
        cons(xs, acc)
    }
}

/// Match `i32.const v` (op 65) at head of `xs`, returning `(rest . dbg-acc)` if value equals `want`, else nil.
// local
fn xa_be_wasm_pn_i32(xs: Val, want: Val, acc: Val) -> Val {
    let sk = xa_be_wasm_pn_dbg(xs, acc);
    let r = head(sk);
    if (pairp(r) && (!pairp(head(r))) && (head(r) == 65)) {
        let sl = xa_be_wasm_peep_sleb(tail(r), 0, 1);
        if (head(sl) == want) {
            cons(tail(sl), tail(sk))
        } else {
            None
        }
    } else {
        None
    }
}

/// Match `(call 16 fidx)` at head of `xs`, returning `(rest . dbg-acc)` or nil.
// local
fn xa_be_wasm_pn_call(xs: Val, fidx: Val, acc: Val) -> Val {
    let sk = xa_be_wasm_pn_dbg(xs, acc);
    let r = head(sk);
    if (pairp(r) &&
        pairp(head(r)) &&
        al_eq(head(head(r)), sym("call")) &&
        (nth(1, head(r)) == 16) &&
        (nth(2, head(r)) == fidx)) {
        cons(tail(r), tail(sk))
    } else {
        None
    }
}

/// Patch `'ssp` prologue `i32.const old; call pro` and every `$ssp` epilogue (`old -> new`) in forward stream `xs`.
// local
fn xa_be_wasm_pn_ssp(xs: Val, old: Val, new: Val, pf: Val, ef: Val, pcnt: Val, acc: Val) -> Val {
    if xs.is_none() {
        if (pcnt == 1) {
            acc
        } else {
            None
        }
    } else if pairp(head(xs)) {
        xa_be_wasm_pn_ssp(tail(xs), old, new, pf, ef, pcnt, cons(head(xs), acc))
    } else if (head(xs) == 65) {
        let sl = xa_be_wasm_peep_sleb(tail(xs), 0, 1);
        if (!(head(sl) == old)) {
            let cp = xa_obj_wasm_pp_copy_imm(65, tail(xs), cons(65, acc));
            xa_be_wasm_pn_ssp(head(cp), old, new, pf, ef, pcnt, tail(cp))
        } else {
            let mp = xa_be_wasm_pn_call(tail(sl), pf, None);
            let me = (if ef.is_none() { None } else { xa_be_wasm_pn_call(tail(sl), ef, None) });
            if (!mp.is_none()) {
                xa_be_wasm_pn_ssp(head(mp), old, new, pf, ef, al_wrap((pcnt + 1)), cons(vec![sym("call"), 16, pf], xa_obj_wasm_bs(reverse(tail(mp)), xa_obj_wasm_i32_const(new, acc))))
            } else if (!me.is_none()) {
                xa_be_wasm_pn_ssp(head(me), old, new, pf, ef, pcnt, cons(vec![sym("call"), 16, ef], xa_obj_wasm_bs(reverse(tail(me)), xa_obj_wasm_i32_const(new, acc))))
            } else {
                let cp = xa_obj_wasm_pp_copy_imm(65, tail(xs), cons(65, acc));
                xa_be_wasm_pn_ssp(head(cp), old, new, pf, ef, pcnt, tail(cp))
            }
        }
    } else if (ef.is_none() &&
        (head(xs) == 35) &&
        pairp(tail(xs)) &&
        (!pairp(head(tail(xs)))) &&
        (head(tail(xs)) == xa_be_wasm_g_ssp())) {
        let gs = xa_be_wasm_g_ssp();
        let sk1 = xa_be_wasm_pn_dbg(tail(tail(xs)), None);
        let r1 = head(sk1);
        if (pairp(r1) && (!pairp(head(r1))) && (head(r1) == 66)) {
            let sl = xa_be_wasm_peep_sleb(tail(r1), 0, 1);
            let sk2 = (if (head(sl) == old) { xa_be_wasm_pn_dbg(tail(sl), None) } else { None });
            let r2 = (if sk2.is_none() { None } else { head(sk2) });
            let sk3 = if (pairp(r2) && (!pairp(head(r2))) && (head(r2) == 124)) {
                xa_be_wasm_pn_dbg(tail(r2), None)
            } else {
                None
            };
            let r3 = (if sk3.is_none() { None } else { head(sk3) });
            if (pairp(r3) &&
                (!pairp(head(r3))) &&
                (head(r3) == 36) &&
                pairp(tail(r3)) &&
                (!pairp(head(tail(r3)))) &&
                (head(tail(r3)) == gs)) {
                let a1 = xa_obj_wasm_bs(reverse(tail(sk1)), cons(gs, cons(35, acc)));
                let a2 = xa_obj_wasm_bs(reverse(tail(sk2)), xa_obj_wasm_i64_const(new, a1));
                let a3 = xa_obj_wasm_bs(reverse(tail(sk3)), cons(124, a2));
                xa_be_wasm_pn_ssp(tail(tail(r3)), old, new, pf, ef, pcnt, cons(gs, cons(36, a3)))
            } else {
                let cp = xa_obj_wasm_pp_copy_imm(35, tail(xs), cons(35, acc));
                xa_be_wasm_pn_ssp(head(cp), old, new, pf, ef, pcnt, tail(cp))
            }
        } else {
            let cp = xa_obj_wasm_pp_copy_imm(35, tail(xs), cons(35, acc));
            xa_be_wasm_pn_ssp(head(cp), old, new, pf, ef, pcnt, tail(cp))
        }
    } else {
        let cp = xa_obj_wasm_pp_copy_imm(head(xs), tail(xs), cons(head(xs), acc));
        xa_be_wasm_pn_ssp(head(cp), old, new, pf, ef, pcnt, tail(cp))
    }
}

/// Patch `'pro` prologue `i32.const old-rb; i32.const n; call (pf|pfv)` (+ alloca sub if `has-al`).
// local
fn xa_be_wasm_pn_pro(xs: Val, old_rb: Val, new_rb: Val, pf: Val, pfv: Val, has_al: Val, acc: Val) -> Val {
    if xs.is_none() {
        None
    } else if pairp(head(xs)) {
        xa_be_wasm_pn_pro(tail(xs), old_rb, new_rb, pf, pfv, has_al, cons(head(xs), acc))
    } else if (head(xs) == 65) {
        let m2 = xa_be_wasm_pn_i32(xs, old_rb, None);
        if m2.is_none() {
            let cp = xa_obj_wasm_pp_copy_imm(65, tail(xs), cons(65, acc));
            xa_be_wasm_pn_pro(head(cp), old_rb, new_rb, pf, pfv, has_al, tail(cp))
        } else {
            let sk3 = xa_be_wasm_pn_dbg(head(m2), None);
            let r3 = head(sk3);
            let sl3 = if (pairp(r3) && (!pairp(head(r3))) && (head(r3) == 65)) {
                xa_be_wasm_peep_sleb(tail(r3), 0, 1)
            } else {
                None
            };
            let m4a = (if sl3.is_none() { None } else { xa_be_wasm_pn_call(tail(sl3), pf, None) });
            let m4b = if ((!m4a.is_none()) || sl3.is_none() || pfv.is_none()) {
                None
            } else {
                xa_be_wasm_pn_call(tail(sl3), pfv, None)
            };
            let m4 = (if (!m4a.is_none()) { m4a } else { m4b });
            let cf = (if (!m4a.is_none()) { pf } else { pfv });
            if m4.is_none() {
                let cp = xa_obj_wasm_pp_copy_imm(65, tail(xs), cons(65, acc));
                xa_be_wasm_pn_pro(head(cp), old_rb, new_rb, pf, pfv, has_al, tail(cp))
            } else {
                let a2 = xa_obj_wasm_i32_const(new_rb, xa_obj_wasm_bs(reverse(tail(m2)), acc));
                let a3 = xa_obj_wasm_i32_const(head(sl3), xa_obj_wasm_bs(reverse(tail(sk3)), a2));
                let a4 = cons(vec![sym("call"), 16, cf], xa_obj_wasm_bs(reverse(tail(m4)), a3));
                if (!al_truthy(&(has_al))) {
                    xa_rev_prepend(head(m4), a4)
                } else {
                    let sk5 = xa_be_wasm_pn_dbg(head(m4), a4);
                    let r5 = head(sk5);
                    if (pairp(r5) && pairp(head(r5)) && al_eq(head(head(r5)), sym("loc")) && (nth(1, head(r5)) == 34)) {
                        let m6 = xa_be_wasm_pn_i32(tail(r5), old_rb, cons(head(r5), tail(sk5)));
                        if m6.is_none() {
                            None
                        } else {
                            xa_rev_prepend(head(m6), xa_obj_wasm_i32_const(new_rb, tail(m6)))
                        }
                    } else {
                        None
                    }
                }
            }
        }
    } else {
        let cp = xa_obj_wasm_pp_copy_imm(head(xs), tail(xs), cons(head(xs), acc));
        xa_be_wasm_pn_pro(head(cp), old_rb, new_rb, pf, pfv, has_al, tail(cp))
    }
}

/// Refine `nat` frame reservation in post-coloring reversed body `crev` using exact emitted Wasm var count `3*np + nloc`.
pub fn xa_be_wasm_patch_nat(crev: Val, np: Val, nloc: Val, spec: Val) -> Val {
    if spec.is_none() {
        crev
    } else {
        let kind = nth(0, spec);
        let old_nat = nth(1, spec);
        let exact_nat = xa_be_wasm_native_reserve(al_wrap((al_wrap((3 * np)) + nloc)));
        if (exact_nat == old_nat) {
            crev
        } else {
            let patched = if al_eq(kind, sym("ssp")) {
                xa_be_wasm_pn_ssp(reverse(crev), old_nat, exact_nat, nth(4, spec), nth(5, spec), 0, None)
            } else {
                xa_be_wasm_pn_pro(reverse(crev), al_wrap((nth(3, spec) + old_nat)), al_wrap((nth(3, spec) + exact_nat)), nth(4, spec), nth(5, spec), nth(6, spec), None)
            };
            if patched.is_none() {
                crev
            } else {
                patched
            }
        }
    }
}

/// Filter out trivial self-moves `(var p) -> p`, returning `(arg . param)` pairs in reverse order so newest args peel first.
// local
fn xa_be_wasm_topo_filter(eargs: Val, params: Val, acc: Val) -> Val {
    if (eargs.is_none() || params.is_none()) {
        acc
    } else {
        let a = head(eargs);
        let p = head(params);
        xa_be_wasm_topo_filter(tail(eargs), tail(params), if (al_eq(xa_air_v_op_tag(a), sym("var")) && (xa_air_v_op_arg1(a) == p)) {
            acc
        } else {
            cons(cons(a, p), acc)
        })
    }
}

/// True when operand list `ops` (recursively expanding `tree` defs) references variable `target`.
// local
fn xa_be_wasm_topo_uses_var_p(ops: Val, target: Val, fx: Val) -> Val {
    if ops.is_none() {
        None
    } else {
        let o = head(ops);
        if al_eq(xa_air_v_op_tag(o), sym("var")) {
            let nm = xa_air_v_op_arg1(o);
            if (nm == target) {
                true
            } else {
                let tr = xa_be_wasm_tree_of(nm, fx);
                xa_be_wasm_topo_uses_var_p((if tr.is_none() { tail(ops) } else { xa_append_fast(xa_air_inst_args(tr), tail(ops)) }), target, fx)
            }
        } else {
            xa_be_wasm_topo_uses_var_p(tail(ops), target, fx)
        }
    }
}

/// Collect all arg operands from move pairs `ps` excluding pair `skip`.
// local
fn xa_be_wasm_topo_other_args(ps: Val, skip: Val, acc: Val) -> Val {
    if ps.is_none() {
        acc
    } else if al_eq(head(ps), skip) {
        xa_be_wasm_topo_other_args(tail(ps), skip, acc)
    } else {
        xa_be_wasm_topo_other_args(tail(ps), skip, cons(head(head(ps)), acc))
    }
}

/// Find a move pair `(a . p)` in `ps` whose destination `p` is unread by all other pairs in `all`, returning `(pair . rest)` or nil.
// local
fn xa_be_wasm_topo_pick(ps: Val, all: Val, fx: Val, prev: Val) -> Val {
    if ps.is_none() {
        None
    } else {
        let pr = head(ps);
        if (!(al_truthy(&(xa_be_wasm_topo_uses_var_p(xa_be_wasm_topo_other_args(all, pr, None), tail(pr), fx))))) {
            cons(pr, xa_rev_prepend(prev, tail(ps)))
        } else {
            xa_be_wasm_topo_pick(tail(ps), all, fx, cons(pr, prev))
        }
    }
}

/// Split move pairs `ps` into `(args . params)` lists for parallel stack copy of remaining cycles.
// local
fn xa_be_wasm_topo_unzip(ps: Val, aacc: Val, pacc: Val) -> Val {
    if ps.is_none() {
        cons(reverse(aacc), reverse(pacc))
    } else {
        xa_be_wasm_topo_unzip(tail(ps), cons(head(head(ps)), aacc), cons(tail(head(ps)), pacc))
    }
}

/// Peel conflict-free sequential moves one by one, then parallel stack-copy any remaining permutation cycles.
// local
fn xa_be_wasm_topo_loop(ps: Val, fx: Val, mc: Val, acc: Val) -> Val {
    if ps.is_none() {
        cons(acc, mc)
    } else {
        let pk = xa_be_wasm_topo_pick(ps, ps, fx, None);
        if (!pk.is_none()) {
            let pr = head(pk);
            let nm = tail(pr);
            let sk = xa_be_wasm_slot_of(nm, fx);
            let vt = (if sk.is_none() { xa_be_wasm_lvt(nm, fx) } else { 126 });
            let r = xa_be_wasm_op(head(pr), vt, None, fx, mc, xa_be_wasm_slot_pre(sk, fx, acc));
            xa_be_wasm_topo_loop(tail(pk), fx, tail(r), xa_be_wasm_set_pre(nm, sk, vt, fx, head(r)))
        } else {
            let uz = xa_be_wasm_topo_unzip(ps, None, None);
            let r = xa_be_wasm_edge_push(head(uz), tail(uz), fx, mc, acc);
            cons(xa_be_wasm_edge_pop(reverse(tail(uz)), fx, head(r)), tail(r))
        }
    }
}

/// Emit edge copy dropping trivial self-copies, peeling sequential moves, and stack-copying only genuine cycles.
pub fn xa_be_wasm_edge_copy_topo(eargs: Val, params: Val, fx: Val, mc: Val, acc: Val) -> Val {
    xa_be_wasm_topo_loop(xa_be_wasm_topo_filter(eargs, params, None), fx, mc, acc)
}

/// True when every instruction in `insts` is already skipped at emission (`kconst` or `tree`), so `mid` has 0 side effects.
pub fn xa_be_wasm_inlif_all_skipped_p(insts: Val, i: Val, n: Val, fx: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let ds = xa_air_inst_dsts(ins);
        let dn = (if (pairp(ds) && tail(ds).is_none()) { xa_air_v_dst_name(head(ds)) } else { None });
        if ((!dn.is_none()) &&
            ((!fx.get("kconst").get(dn).is_none()) || (!((xa_be_wasm_tree_of(dn, fx)).is_none())))) {
            xa_be_wasm_inlif_all_skipped_p(insts, al_wrap((i + 1)), n, fx)
        } else {
            None
        }
    }
}

/// Emit branchless Wasm `select` for a pure 1-parameter `inlif` diamond, or return nil to fall back to `if 64`.
pub fn xa_be_wasm_scfg_try_select(bm: Val, join: Val, ej: Val, c0: Val, inv_p: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let tm = xa_air_blk_term(bm);
    let jparams = fx.get("bparams").get(join);
    if (!((!tm.is_none()) &&
        (xa_air_term_op(tm).to_string() == "jump") &&
        pairp(jparams) &&
        tail(jparams).is_none())) {
        None
    } else {
        let im = xa_air_blk_insts(bm);
        let ej_args = xa_air_v_op_arg2(ej);
        let em_args = xa_air_v_op_arg2(head(xa_air_term_args(tm)));
        let p = head(jparams);
        let sk = xa_be_wasm_slot_of(p, fx);
        let vt = (if sk.is_none() { xa_be_wasm_lvt(p, fx) } else { 126 });
        if (!(pairp(ej_args) &&
            tail(ej_args).is_none() &&
            pairp(em_args) &&
            tail(em_args).is_none() &&
            (!(vt == 123)) &&
            al_truthy(&(xa_be_wasm_inlif_all_skipped_p(im, 0, xa_air_v_ninsts(im), fx))))) {
            None
        } else {
            let aj = head(ej_args);
            let am = head(em_args);
            let a0 = xa_be_wasm_slot_pre(sk, fx, acc);
            let v1 = (if al_truthy(&(inv_p)) { aj } else { am });
            let v2 = (if al_truthy(&(inv_p)) { am } else { aj });
            let r1 = xa_be_wasm_op(v1, vt, None, fx, mc, a0);
            let r2 = xa_be_wasm_op(v2, vt, None, fx, tail(r1), head(r1));
            let r3 = xa_be_wasm_push_br_cond(c0, None, fx, tail(r2), head(r2));
            cons(xa_be_wasm_set_pre(p, sk, vt, fx, cons(27, head(r3))), tail(r3))
        }
    }
}

/// Fold `i64.load{8,16,32}_s` + zero-extend mask into `i64.load{8,16,32}_u`, drop redundant `i64.extend{8,16,32}_s`,
/// and chain into `xa-be-wasm-peep-narrow-unscale`.
pub fn xa_be_wasm_peep_narrow_load(op: Val, rest: Val, acc: Val) -> Val {
    let cp = xa_obj_wasm_pp_copy_imm(op, rest, None);
    let after = head(cp);
    let imm_fwd = reverse(tail(cp));
    let sk1 = xa_obj_wasm_pp_skip_dbg(after, None);
    let r1 = head(sk1);
    let d1 = tail(sk1);
    let hit = (if ((op == 48) && pairp(r1) && (!pairp(head(r1))) && (head(r1) == 66)) { {
        let sl = xa_be_wasm_peep_sleb(tail(r1), 0, 1);
        let sk2 = (if (head(sl) == 255) { xa_obj_wasm_pp_skip_dbg(tail(sl), d1) } else { None });
        let r2 = (if sk2.is_none() { None } else { head(sk2) });
        if (pairp(r2) && (!pairp(head(r2))) && (head(r2) == 131)) {
            vec![49, tail(r2), tail(sk2)]
        } else {
            None
        }
    } } else { (if ((op == 50) && pairp(r1) && (!pairp(head(r1))) && (head(r1) == 66)) { {
        let sl = xa_be_wasm_peep_sleb(tail(r1), 0, 1);
        let sk2 = (if (head(sl) == 65535) { xa_obj_wasm_pp_skip_dbg(tail(sl), d1) } else { None });
        let r2 = (if sk2.is_none() { None } else { head(sk2) });
        if (pairp(r2) && (!pairp(head(r2))) && (head(r2) == 131)) {
            vec![51, tail(r2), tail(sk2)]
        } else {
            None
        }
    } } else { (if ((op == 52) && pairp(r1) && (!pairp(head(r1))) && (head(r1) == 167)) { {
        let sk2 = xa_obj_wasm_pp_skip_dbg(tail(r1), d1);
        let r2 = head(sk2);
        if (pairp(r2) && (!pairp(head(r2))) && (head(r2) == 173)) {
            vec![53, tail(r2), tail(sk2)]
        } else {
            None
        }
    } } else { (if (pairp(r1) &&
        (!pairp(head(r1))) &&
        (((op == 48) && (head(r1) == 194)) ||
            ((op == 50) && (head(r1) == 195)) ||
            ((op == 52) && (head(r1) == 196)))) { vec![op, tail(r1), d1] } else { None }) }) }) });
    if hit.is_none() {
        xa_be_wasm_peep_narrow_unscale(after, xa_obj_wasm_bs(imm_fwd, cons(op, acc)))
    } else {
        let a1 = xa_obj_wasm_bs(reverse(nth(2, hit)), xa_obj_wasm_bs(imm_fwd, cons(nth(0, hit), acc)));
        let u = xa_be_wasm_peep_narrow_unscale(nth(1, hit), a1);
        if (!u.is_none()) {
            u
        } else {
            vec![nth(1, hit), None, a1]
        }
    }
}

/// Drop redundant `i64.extend32_s` / `i64.extend{8,16,32}_s` immediately after an identical sign-extension.
pub fn xa_be_wasm_peep_ext_dup(op: Val, rest: Val, acc: Val) -> Val {
    let sk = xa_obj_wasm_pp_skip_dbg(rest, cons(op, acc));
    let r = head(sk);
    if (pairp(r) &&
        (!pairp(head(r))) &&
        ((((op == 172) || (op == 196)) && (head(r) == 196)) ||
            ((op == 194) && (head(r) == 194)) ||
            ((op == 195) && (head(r) == 195)))) {
        vec![tail(r), None, tail(sk)]
    } else {
        None
    }
}

/// Fold `i64.const` identity ops (`+0/-0/|0/^0/<<0/>>0/*1`), chained `add/sub/and`, and constant binary ops.
pub fn xa_be_wasm_peep_i64_const(rest: Val, acc: Val) -> Val {
    let sl1 = xa_be_wasm_peep_sleb(rest, 0, 1);
    let k1 = head(sl1);
    let sk1 = xa_obj_wasm_pp_skip_dbg(tail(sl1), acc);
    let r1 = head(sk1);
    if (!(pairp(r1) && (!pairp(head(r1))))) {
        None
    } else {
        let op1 = head(r1);
        if ((k1 == 0) &&
            ((op1 == 124) ||
                (op1 == 125) ||
                (op1 == 132) ||
                (op1 == 133) ||
                (op1 == 134) ||
                (op1 == 135) ||
                (op1 == 136))) {
            vec![tail(r1), None, tail(sk1)]
        } else if ((k1 == 1) && (op1 == 126)) {
            vec![tail(r1), None, tail(sk1)]
        } else if (((op1 == 124) || (op1 == 125)) && (k1 >= -1125899906842624) && (k1 <= 1125899906842624)) {
            let sk2 = xa_obj_wasm_pp_skip_dbg(tail(r1), tail(sk1));
            let r2 = head(sk2);
            if (!(pairp(r2) && (!pairp(head(r2))) && (head(r2) == 66))) {
                None
            } else {
                let sl2 = xa_be_wasm_peep_sleb(tail(r2), 0, 1);
                let k2 = head(sl2);
                let sk3 = xa_obj_wasm_pp_skip_dbg(tail(sl2), tail(sk2));
                let r3 = head(sk3);
                if (pairp(r3) &&
                    (!pairp(head(r3))) &&
                    ((head(r3) == 124) || (head(r3) == 125)) &&
                    (k2 >= -1125899906842624) &&
                    (k2 <= 1125899906842624)) {
                    let d1 = (if (op1 == 124) { k1 } else { (0 - k1) });
                    let d2 = (if (head(r3) == 124) { k2 } else { (0 - k2) });
                    let sum_2 = (d1 + d2);
                    if (sum_2 == 0) {
                        vec![tail(r3), None, tail(sk3)]
                    } else if ((sum_2 < 0) && ((0 - sum_2) <= 63)) {
                        vec![tail(r3), None, cons(125, xa_obj_wasm_i64_const((0 - sum_2), tail(sk3)))]
                    } else {
                        vec![tail(r3), None, cons(124, xa_obj_wasm_i64_const(sum_2, tail(sk3)))]
                    }
                } else {
                    None
                }
            }
        } else if ((op1 == 131) && (k1 >= 0) && (k1 <= 1125899906842623)) {
            let sk2 = xa_obj_wasm_pp_skip_dbg(tail(r1), tail(sk1));
            let r2 = head(sk2);
            if (!(pairp(r2) && (!pairp(head(r2))) && (head(r2) == 66))) {
                None
            } else {
                let sl2 = xa_be_wasm_peep_sleb(tail(r2), 0, 1);
                let k2 = head(sl2);
                let sk3 = xa_obj_wasm_pp_skip_dbg(tail(sl2), tail(sk2));
                let r3 = head(sk3);
                if (pairp(r3) && (!pairp(head(r3))) && (head(r3) == 131) && (k2 >= 0) && (k2 <= 1125899906842623)) {
                    vec![tail(r3), None, cons(131, xa_obj_wasm_i64_const((k1 & k2), tail(sk3)))]
                } else {
                    None
                }
            }
        } else if ((op1 == 66) && (k1 >= -1073741824) && (k1 <= 1073741824)) {
            let sl2 = xa_be_wasm_peep_sleb(tail(r1), 0, 1);
            let k2 = head(sl2);
            let sk2 = xa_obj_wasm_pp_skip_dbg(tail(sl2), tail(sk1));
            let r2 = head(sk2);
            if (!(pairp(r2) && (!pairp(head(r2))) && (k2 >= -1073741824) && (k2 <= 1073741824))) {
                None
            } else {
                let op2 = head(r2);
                if (op2 == 124) {
                    vec![tail(r2), None, xa_obj_wasm_i64_const((k1 + k2), tail(sk2))]
                } else if (op2 == 125) {
                    vec![tail(r2), None, xa_obj_wasm_i64_const((k1 - k2), tail(sk2))]
                } else if ((op2 == 131) && (k1 >= 0) && (k2 >= 0)) {
                    vec![tail(r2), None, xa_obj_wasm_i64_const((k1 & k2), tail(sk2))]
                } else if ((op2 == 132) && (k1 >= 0) && (k2 >= 0)) {
                    vec![tail(r2), None, xa_obj_wasm_i64_const((k1 | k2), tail(sk2))]
                } else if ((op2 == 133) && (k1 >= 0) && (k2 >= 0)) {
                    vec![tail(r2), None, xa_obj_wasm_i64_const((k1 ^ k2), tail(sk2))]
                } else {
                    None
                }
            }
        } else {
            None
        }
    }
}

/// Extend interval end `e` past every loop `(ls . le)` entered from before `ls`.
pub fn xa_be_wasm_clr_ext_loops2(loops: Val, s: Val, e: Val) -> Val {
    if loops.is_none() {
        e
    } else {
        let lp = head(loops);
        let ls = head(lp);
        let le = tail(lp);
        let e2 = (if ((s < ls) && (e >= ls) && (le > e)) { le } else { e });
        xa_be_wasm_clr_ext_loops2(tail(loops), s, e2)
    }
}

/// Record symmetric copy-affinity edge `a <-> b` in map `aff`.
// local
fn xa_be_wasm_clr_add_aff(a: Val, b: Val, aff: Val) -> Val {
    map_put(map_put(aff, a, cons(b, aff.get(a))), b, cons(a, aff.get(b)))
}

/// Scan forward `pp-body-rw` stream with identical `pos` steps to `xa-be-wasm-clr-scan`, returning `(pinfo . aff)`.
pub fn xa_be_wasm_clr_scan_aff(xs: Val, np: Val, pos: Val, pg: Val, pinfo: Val, aff: Val) -> Val {
    if xs.is_none() {
        cons(pinfo, aff)
    } else {
        let x = head(xs);
        if pairp(x) {
            if al_eq(head(x), sym("dbg")) {
                xa_be_wasm_clr_scan_aff(tail(xs), np, pos, pg, pinfo, aff)
            } else if al_eq(head(x), sym("loc")) {
                let op = nth(1, x);
                let v = nth(2, x);
                let pi2 = (if (v < np) { map_put(pinfo, v, pos) } else { pinfo });
                let aff2 = if ((op == 33) && (pg >= 0) && (!(pg == v))) {
                    xa_be_wasm_clr_add_aff(pg, v, aff)
                } else {
                    aff
                };
                let pg2 = (if (op == 32) { v } else { -1 });
                xa_be_wasm_clr_scan_aff(tail(xs), np, al_wrap((pos + 1)), pg2, pi2, aff2)
            } else {
                xa_be_wasm_clr_scan_aff(tail(xs), np, al_wrap((pos + 1)), -1, pinfo, aff)
            }
        } else {
            let rest = head(xa_obj_wasm_pp_copy_imm(x, tail(xs), None));
            xa_be_wasm_clr_scan_aff(rest, np, al_wrap((pos + 1)), -1, pinfo, aff)
        }
    }
}

/// Pre-seed initial color buckets `(end . param-idx)` for function parameters of valtype `vt`.
// local
fn xa_be_wasm_clr_param_buckets(pvts: Val, idx: Val, vt: Val, pinfo: Val, loops: Val, acc: Val) -> Val {
    if pvts.is_none() {
        reverse(acc)
    } else {
        let acc2 = if (head(pvts) == vt) {
            {
                let lp = pinfo.get(idx);
                let pe = (if lp.is_none() { -1 } else { xa_be_wasm_clr_ext_loops2(loops, -1, lp) });
                cons(cons(pe, idx), acc)
            }
        } else {
            acc
        };
        xa_be_wasm_clr_param_buckets(tail(pvts), al_wrap((idx + 1)), vt, pinfo, loops, acc2)
    }
}

/// Try to reuse specific color bucket `want` when its `end < s`, returning `(want . new-buckets)` or nil.
// local
fn xa_be_wasm_clr_try_bucket(want: Val, s: Val, e: Val, buckets: Val, prev: Val) -> Val {
    if buckets.is_none() {
        None
    } else {
        let b = head(buckets);
        if ((tail(b) == want) && (head(b) < s)) {
            cons(want, xa_rev_prepend(prev, cons(cons(e, want), tail(buckets))))
        } else {
            xa_be_wasm_clr_try_bucket(want, s, e, tail(buckets), cons(b, prev))
        }
    }
}

/// Try each copy-affinity partner `u` of `v` for an available same-type bucket (`end < s`).
// local
fn xa_be_wasm_clr_alloc_aff(ps: Val, s: Val, e: Val, buckets: Val, cmap: Val, np: Val) -> Val {
    if ps.is_none() {
        None
    } else {
        let u = head(ps);
        let c = (if (u < np) { u } else { cmap.get(u) });
        let hit = (if c.is_none() { None } else { xa_be_wasm_clr_try_bucket(c, s, e, buckets, None) });
        if (!hit.is_none()) {
            hit
        } else {
            xa_be_wasm_clr_alloc_aff(tail(ps), s, e, buckets, cmap, np)
        }
    }
}

/// First-fit fallback bucket allocation (`end < s`) or new bucket for `v`.
// local
fn xa_be_wasm_clr_alloc_ff(s: Val, v: Val, e: Val, buckets: Val, prev: Val) -> Val {
    if buckets.is_none() {
        cons(v, xa_rev_prepend(prev, vec![cons(e, v)]))
    } else {
        let b = head(buckets);
        if (head(b) < s) {
            cons(tail(b), xa_rev_prepend(prev, cons(cons(e, tail(b)), tail(buckets))))
        } else {
            xa_be_wasm_clr_alloc_ff(s, v, e, tail(buckets), cons(b, prev))
        }
    }
}

/// Affinity-aware linear-scan coloring for one valtype's start-sorted intervals with optional dead-param buckets.
// local
fn xa_be_wasm_clr_assign_vt_aff(ivs: Val, buckets: Val, aff: Val, np: Val, cmap: Val, changed: Val) -> Val {
    if ivs.is_none() {
        cons(cmap, changed)
    } else {
        let iv = tail(head(ivs));
        let s = nth(0, iv);
        let v = nth(1, iv);
        let e = nth(2, iv);
        let hit = xa_be_wasm_clr_alloc_aff(aff.get(v), s, e, buckets, cmap, np);
        let al = (if (!hit.is_none()) { hit } else { xa_be_wasm_clr_alloc_ff(s, v, e, buckets, None) });
        let c = head(al);
        xa_be_wasm_clr_assign_vt_aff(tail(ivs), tail(al), aff, np, map_put(cmap, v, c), (if al_truthy(&(changed)) { changed } else { (!(c == v)) }))
    }
}

/// Run affinity-aware linear-scan local coloring with dead-param reuse across all Wasm valtypes.
pub fn xa_be_wasm_clr_assign_aff(vts: Val, by_vt: Val, pvts: Val, pinfo: Val, aff: Val, loops: Val, np: Val, cmap: Val, changed: Val) -> Val {
    if vts.is_none() {
        cons(cmap, changed)
    } else {
        let vt = head(vts);
        let ivs = by_vt.get(vt);
        let pb = if pvts.is_none() {
            None
        } else {
            xa_be_wasm_clr_param_buckets(pvts, 0, vt, pinfo, loops, None)
        };
        if (ivs.is_none() || (tail(ivs).is_none() && pb.is_none())) {
            xa_be_wasm_clr_assign_aff(tail(vts), by_vt, pvts, pinfo, aff, loops, np, cmap, changed)
        } else {
            let r = xa_be_wasm_clr_assign_vt_aff(xa_air_ra_sort_car(ivs), pb, aff, np, cmap, changed);
            xa_be_wasm_clr_assign_aff(tail(vts), by_vt, pvts, pinfo, aff, loops, np, head(r), tail(r))
        }
    }
}

/// Invert IEEE-754 float `eq`/`ne` (91<->92, 97<->98) across trailing `i32.eqz` (69), NaN-exact.
pub fn xa_be_wasm_peep_feq_eqz(op: Val, rest: Val, acc: Val) -> Val {
    let sk = xa_obj_wasm_pp_skip_dbg(rest, acc);
    let r = head(sk);
    if (pairp(r) && (!pairp(head(r))) && (head(r) == 69)) {
        let inv = (if (op == 91) { 92 } else { (if (op == 92) { 91 } else { (if (op == 97) { 98 } else { 97 }) }) });
        vec![tail(r), sym("bool"), cons(inv, tail(sk))]
    } else {
        None
    }
}

/// True when safepoint instruction `ins` unconditionally reloads `across` (excludes fast-path `l.alloc` and static `h.clo.new`).
// local
fn xa_be_wasm_rskip_uncond_p(ins: Val) -> Val {
    let op = xa_air_inst_op(ins).to_string();
    let args = xa_air_inst_args(ins);
    (
        (!((op == "l.alloc") && pairp(args) && al_truthy(&(xa_be_wasm_alloc_imm_p(head(args)))))) &&
        (!((op == "h.clo.new") && pairp(args) && tail(args).is_none()))
    )
}

/// True when safepoint `ins` reads operands AFTER its reload (`l.alloc`, `l.alloc.fill`, `h.clo.new`).
// local
fn xa_be_wasm_rskip_post_read_p(op: Val) -> Val {
    ((op == "l.alloc") || ((op == "l.alloc.fill") || (op == "h.clo.new")))
}

/// Collect names in `xs` safe to skip reloading at `(bi, i)`: unread before `next-sp`, live & `ssync`ed at `next-sp`.
// local
fn xa_be_wasm_rskip_pick(xs: Val, uread: Val, post_m: Val, nxs: Val, nss: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        let v = head(xs);
        xa_be_wasm_rskip_pick(tail(xs), uread, post_m, nxs, nss, if (uread.get(v).is_none() &&
                post_m.get(v).is_none() &&
                (!nxs.get(v).is_none()) &&
                (!nss.get(v).is_none())) {
            map_put(acc, v, true)
        } else {
            acc
        })
    }
}

/// Backward O(N) scan of instructions `i` down to `0` of block `bi` recording dead intermediate reloads in `rskip`.
// local
fn xa_be_wasm_rskip_blk(insts: Val, i: Val, bi: Val, across: Val, ssync: Val, uread: Val, next_sp: Val, rskip: Val) -> Val {
    if (i < 0) {
        rskip
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let avars = xa_be_wasm_ops_vars(xa_air_inst_args(ins), None);
        let k = al_wrap((al_wrap((bi * 100000)) + i));
        let xs = across.get(k);
        let rskip1 = if (pairp(xs) && (!next_sp.is_none())) {
            {
                let post_m = if al_truthy(&(xa_be_wasm_rskip_post_read_p(op))) {
                    xa_obj_x64_str_set(avars, HashMap::new())
                } else {
                    HashMap::new()
                };
                let sk = xa_be_wasm_rskip_pick(xs, uread, post_m, head(next_sp), tail(next_sp), HashMap::new());
                if (sk.len() > 0) {
                    map_put(rskip, k, sk)
                } else {
                    rskip
                }
            }
        } else {
            rskip
        };
        if (pairp(xs) && al_truthy(&(xa_be_wasm_rskip_uncond_p(ins)))) {
            let ss = ssync.get(k);
            let nsp = cons(xa_obj_x64_str_set(xs, HashMap::new()), (if ss.is_none() { HashMap::new() } else { ss }));
            let ur2 = xa_obj_x64_str_set(avars, HashMap::new());
            xa_be_wasm_rskip_blk(insts, al_wrap((i - 1)), bi, across, ssync, ur2, nsp, rskip1)
        } else {
            xa_be_wasm_rskip_blk(insts, al_wrap((i - 1)), bi, across, ssync, xa_obj_x64_str_set(avars, uread), next_sp, rskip1)
        }
    }
}

/// Plan dead intra-block shadow-stack reloads across blocks `bi..nb-1` (sound for `!has-hnd && !cold-wrap`).
// local
fn xa_be_wasm_rskip_blks(blks: Val, bi: Val, nb: Val, across: Val, ssync: Val, rskip: Val) -> Val {
    if (bi >= nb) {
        rskip
    } else {
        let insts = xa_air_blk_insts(xa_air_v_blk_at(blks, bi));
        let n = xa_air_v_ninsts(insts);
        xa_be_wasm_rskip_blks(blks, al_wrap((bi + 1)), nb, across, ssync, xa_be_wasm_rskip_blk(insts, al_wrap((n - 1)), bi, across, ssync, HashMap::new(), None, rskip))
    }
}

/// Build map `(bi*100000 + ii) -> skipped-reload-set` eliminating dead reloads between consecutive safepoints in a block.
pub fn xa_be_wasm_rskip_plan(blks: Val, nb: Val, across: Val, ssync: Val) -> Val {
    if ((across.len() == 0) || (ssync.len() == 0)) {
        HashMap::new()
    } else {
        xa_be_wasm_rskip_blks(blks, 0, nb, across, ssync, HashMap::new())
    }
}

/// Collect variable names read inside any non-cold loop block `ilb` for loop-aware `slot-res` placement.
// local
fn xa_be_wasm_loop_use_insts(insts: Val, i: Val, n: Val, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        xa_be_wasm_loop_use_insts(insts, al_wrap((i + 1)), n, xa_obj_x64_str_set(xa_be_wasm_ops_vars(xa_air_inst_args(xa_air_v_inst_at(insts, i)), None), m))
    }
}

/// Collect all variables read inside non-cold loop blocks `ilb` across `bi..nb-1`.
// local
fn xa_be_wasm_loop_uses(blks: Val, bi: Val, nb: Val, ilb: Val, m: Val) -> Val {
    if (bi >= nb) {
        m
    } else if ilb.get(bi).is_none() {
        xa_be_wasm_loop_uses(blks, al_wrap((bi + 1)), nb, ilb, m)
    } else {
        let b = xa_air_v_blk_at(blks, bi);
        let insts = xa_air_blk_insts(b);
        let tm = xa_air_blk_term(b);
        let m1 = xa_be_wasm_loop_use_insts(insts, 0, xa_air_v_ninsts(insts), m);
        let m2 = if tm.is_none() {
            m1
        } else {
            xa_obj_x64_str_set(xa_be_wasm_ops_vars(xa_air_term_args(tm), None), m1)
        };
        xa_be_wasm_loop_uses(blks, al_wrap((bi + 1)), nb, ilb, m2)
    }
}

/// Count effective (non-rskip) reloads per variable across all `across` keys.
// local
fn xa_be_wasm_eff_acnt_names(xs: Val, sk: Val, m: Val) -> Val {
    if xs.is_none() {
        m
    } else {
        let v = head(xs);
        xa_be_wasm_eff_acnt_names(tail(xs), sk, if ((!sk.is_none()) && (!sk.get(v).is_none())) {
            m
        } else {
            map_put(m, v, al_wrap((1 + {
                let c = m.get(v);
                if c.is_none() {
                    0
                } else {
                    c
                }
            })))
        })
    }
}

/// Accumulate effective (non-rskip) reload counts across `ks` of `across` (skipping cold blocks).
// local
fn xa_be_wasm_eff_acnt(ks: Val, across: Val, rskip: Val, blks: Val, m: Val) -> Val {
    if ks.is_none() {
        m
    } else {
        let k = head(ks);
        let bi = al_wrap(al_div(k, 100000));
        let cold = if (bi >= 0) {
            if (bi < xa_air_v_nblks(blks)) {
                xa_air_v_has_attr_p(xa_air_blk_attrs(xa_air_v_blk_at(blks, bi)), "cold")
            } else {
                None
            }
        } else {
            None
        };
        xa_be_wasm_eff_acnt(tail(ks), across, rskip, blks, (if al_truthy(&(cold)) { m } else { xa_be_wasm_eff_acnt_names(across.get(k), rskip.get(k), m) }))
    }
}

/// Choose exclusive shadow-slot-resident vals with `rskip`-adjusted reload counts, loop awareness, and compact stub sizing.
// local
fn xa_be_wasm_slot_res_opt_loop(names: Val, slots: Val, mult: Val, acnt: Val, uses: Val, luses: Val, compact_p: Val, m: Val) -> Val {
    if names.is_none() {
        m
    } else {
        let nm = head(names);
        let sl = slots.get(nm);
        let s = {
            let v = acnt.get(nm);
            if v.is_none() {
                0
            } else {
                v
            }
        };
        let u = {
            let v = uses.get(nm);
            if v.is_none() {
                0
            } else {
                v
            }
        };
        let in_lp = (!luses.get(nm).is_none());
        let ok = if (mult.get(sl) == 1) {
            if (s >= 1) {
                if al_truthy(&(compact_p)) {
                    ((sl < 16) || (al_wrap((3 * u)) <= al_wrap((7 * s))))
                } else {
                    (((!al_truthy(&(in_lp))) || (u <= 4)) && (al_wrap((3 * u)) <= al_wrap((7 * s))))
                }
            } else {
                None
            }
        } else {
            None
        };
        xa_be_wasm_slot_res_opt_loop(tail(names), slots, mult, acnt, uses, luses, compact_p, (if al_truthy(&(ok)) { map_put(m, nm, sl) } else { m }))
    }
}

/// Build mode- and loop-aware exclusive slot-resident map (`val-name -> shadow slot index`).
pub fn xa_be_wasm_slot_res_map_opt(slots: Val, across: Val, rskip: Val, uses: Val, blks: Val, ilb: Val, compact_p: Val) -> Val {
    let ks = map_keys(slots);
    if ks.is_none() {
        HashMap::new()
    } else {
        let mult = xa_be_wasm_slot_mult(ks, slots, HashMap::new());
        let acnt = xa_be_wasm_eff_acnt(map_keys(across), across, rskip, blks, HashMap::new());
        let luses = if (ilb.is_none() || (ilb.len() == 0)) {
            HashMap::new()
        } else {
            xa_be_wasm_loop_uses(blks, 0, xa_air_v_nblks(blks), ilb, HashMap::new())
        };
        xa_be_wasm_slot_res_opt_loop(ks, slots, mult, acnt, uses, luses, compact_p, HashMap::new())
    }
}

/// Compact Wasm32 `rt_w1d_strbuf_push_i64` and `rt_fbip_strbuf_push_i64` (replaces 4 KiB unrolled SWAR8).
pub fn xa_be_wasm_diet_strbuf_i64_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_strbuf_push_i64",
            vec![vec![sym("sb"), sym("val")], vec![sym("value"), sym("val")], vec![sym("unique"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("x"), sym("i64"), vec![sym("call"), "rt_w1d_val_to_i64", sym("value")]],
                    vec![sym("neg"), sym("i64"), vec![sym("if"), vec![sym("<"), sym("x"), 0], 1, 0]],
                    vec![
                        sym("u"),
                        sym("i64"),
                        vec![sym("if"), vec![sym("<"), sym("x"), 0], vec![sym("-"), 0, sym("x")], sym("x")]
                    ],
                    vec![sym("buf"), sym("ptr"), vec![sym("alloca"), 24]],
                    vec![sym("idx"), sym("i64"), 24]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("u"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("set!"), sym("idx"), 23],
                        vec![sym("store"), sym("i8"), sym("buf"), 23, vec![sym("trunc"), sym("i8"), 48]]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("!="), sym("u"), 0],
                        vec![sym("set!"), sym("idx"), vec![sym("-"), sym("idx"), 1]],
                        vec![
                            sym("store"),
                            sym("i8"),
                            sym("buf"),
                            sym("idx"),
                            vec![sym("trunc"), sym("i8"), vec![sym("+"), vec![sym("urem"), sym("u"), 10], 48]]
                        ],
                        vec![sym("set!"), sym("u"), vec![sym("udiv"), sym("u"), 10]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("neg"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("set!"), sym("idx"), vec![sym("-"), sym("idx"), 1]],
                        vec![sym("store"), sym("i8"), sym("buf"), sym("idx"), vec![sym("trunc"), sym("i8"), 45]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("cnt"), sym("i64"), vec![sym("-"), 24, sym("idx")]]],
                    vec![
                        sym("let-mv"),
                        vec![vec![sym("out"), sym("val")], vec![sym("n"), sym("i64")]],
                        vec![sym("call"), "rt_w1d_strbuf_reserve", sym("sb"), sym("cnt"), sym("unique")],
                        vec![
                            sym("let"),
                            vec![vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("out")]]]],
                            vec![
                                sym("memcpy"),
                                vec![sym("ptr+"), sym("p"), vec![sym("+"), sym("n"), 19]],
                                vec![sym("ptr+"), sym("buf"), sym("idx")],
                                sym("cnt")
                            ],
                            vec![sym("store"), sym("i64"), sym("p"), 3, vec![sym("+"), sym("n"), sym("cnt")]],
                            vec![sym("ret"), sym("out")]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_fbip_strbuf_push_i64",
            vec![vec![sym("sb"), sym("val")], vec![sym("x"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("tailcall"), "rt_w1d_strbuf_push_i64", sym("sb"), sym("x"), 1]
        ]
    ]
}

/// Frameless struct-getter helpers (`rt_wasm_sget_*`) for `--wasm-compact` 1-block getter outlining.
pub fn xa_be_wasm_diet_sget_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_wasm_sget_any",
            vec![
                vec![sym("v"), sym("val")],
                vec![sym("len_fx"), sym("i64")],
                vec![sym("sym"), sym("val")],
                vec![sym("off"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("call-void"), "rt_wasm_chk_struct", sym("v"), sym("len_fx"), sym("sym")],
            vec![
                sym("ret"),
                vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("v")]], sym("off")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_wasm_sget_i64",
            vec![
                vec![sym("v"), sym("val")],
                vec![sym("len_fx"), sym("i64")],
                vec![sym("sym"), sym("val")],
                vec![sym("off"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("call-void"), "rt_wasm_chk_struct", sym("v"), sym("len_fx"), sym("sym")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("r"),
                        sym("val"),
                        vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("v")]], sym("off")]
                    ]
                ],
                vec![sym("call-void"), "rt_wasm_chk_i64", sym("r")],
                vec![sym("ret"), sym("r")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_wasm_sget_int",
            vec![
                vec![sym("v"), sym("val")],
                vec![sym("len_fx"), sym("i64")],
                vec![sym("sym"), sym("val")],
                vec![sym("off"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("call-void"), "rt_wasm_chk_struct", sym("v"), sym("len_fx"), sym("sym")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("r"),
                        sym("val"),
                        vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("v")]], sym("off")]
                    ]
                ],
                vec![sym("call-void"), "rt_wasm_chk_int", sym("r")],
                vec![sym("ret"), sym("r")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_wasm_sget_tag2",
            vec![
                vec![sym("v"), sym("val")],
                vec![sym("len_fx"), sym("i64")],
                vec![sym("sym"), sym("val")],
                vec![sym("off"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("call-void"), "rt_wasm_chk_struct", sym("v"), sym("len_fx"), sym("sym")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("r"),
                        sym("val"),
                        vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("v")]], sym("off")]
                    ]
                ],
                vec![sym("call-void"), "rt_wasm_chk_tag2", sym("r")],
                vec![sym("ret"), sym("r")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_wasm_sget_pair",
            vec![
                vec![sym("v"), sym("val")],
                vec![sym("len_fx"), sym("i64")],
                vec![sym("sym"), sym("val")],
                vec![sym("off"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("call-void"), "rt_wasm_chk_struct", sym("v"), sym("len_fx"), sym("sym")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("r"),
                        sym("val"),
                        vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("v")]], sym("off")]
                    ]
                ],
                vec![sym("call-void"), "rt_wasm_chk_pair", sym("r")],
                vec![sym("ret"), sym("r")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_wasm_sget_sub",
            vec![
                vec![sym("v"), sym("val")],
                vec![sym("len_fx"), sym("i64")],
                vec![sym("sym"), sym("val")],
                vec![sym("off"), sym("i64")],
                vec![sym("sub"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("call-void"), "rt_wasm_chk_struct", sym("v"), sym("len_fx"), sym("sym")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("r"),
                        sym("val"),
                        vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("v")]], sym("off")]
                    ]
                ],
                vec![sym("call-void"), "rt_wasm_chk_sub", sym("r"), sym("sub")],
                vec![sym("ret"), sym("r")]
            ]
        ]
    ]
}

/// True when any parameter `(name . ty)` in `params` has FFI type string `want`.
// local
fn xa_be_wasm_params_has_ty_p(params: Val, want: Val) -> Val {
    if params.is_none() {
        None
    } else {
        let p = head(params);
        let ty = (if pairp(p) { tail(p).to_string() } else { p.to_string() });
        if (ty == want) {
            true
        } else {
            xa_be_wasm_params_has_ty_p(tail(params), want)
        }
    }
}

/// True when any `export-c` declaration in `exps` takes a parameter of FFI type `want` (e.g. `"c-bytes"`).
pub fn xa_be_wasm_exps_has_ty_p(exps: Val, want: Val) -> Val {
    if exps.is_none() {
        None
    } else if al_truthy(&(xa_be_wasm_params_has_ty_p(xa_ffi_exp_params(head(exps)), want))) {
        true
    } else {
        xa_be_wasm_exps_has_ty_p(tail(exps), want)
    }
}

/// Convert each export parameter into a val stored in frame slot si (consuming 2 i32 locals for `c-bytes`).
pub fn xa_be_wasm_exp_params_at(ps: Val, si: Val, li: Val, fx: Val, mc: Val, acc: Val) -> Val {
    if ps.is_none() {
        acc
    } else {
        let ty = tail(head(ps)).to_string();
        if ((ty == "c-bytes") || (ty == "c-mut-bytes")) {
            let rfn = (if (ty == "c-mut-bytes") { "rt_ffi_cmutbytes_to_val" } else { "rt_ffi_cbytes_to_val" });
            let push = xa_be_wasm_asm(None, lget(li), op(173), lget(al_wrap((li + 1))), op(173), call_fn(rfn, mc));
            xa_be_wasm_exp_params_at(tail(ps), al_wrap((si + 1)), al_wrap((li + 2)), fx, mc, xa_be_wasm_slot_put(si, push, fx, acc))
        } else {
            xa_be_wasm_exp_params_at(tail(ps), al_wrap((si + 1)), al_wrap((li + 1)), fx, mc, xa_be_wasm_slot_put(si, xa_be_wasm_ffi_in(ty, mc, xa_obj_wasm_local_get(li, None)), fx, acc))
        }
    }
}

/// Convert each export parameter into a val stored in frame slot i.
pub fn xa_be_wasm_exp_params(ps: Val, i: Val, fx: Val, mc: Val, acc: Val) -> Val {
    xa_be_wasm_exp_params_at(ps, i, i, fx, mc, acc)
}

/// Wasm valtypes of FFI parameters (`c-bytes` expands to two `i32` params: ptr, len).
pub fn xa_be_wasm_ffi_pvts(ps: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        let ty = tail(head(ps)).to_string();
        if ((ty == "c-bytes") || (ty == "c-mut-bytes")) {
            xa_be_wasm_ffi_pvts(tail(ps), cons(127, cons(127, acc)))
        } else {
            xa_be_wasm_ffi_pvts(tail(ps), cons(xa_be_wasm_ffi_vt(ty), acc))
        }
    }
}

