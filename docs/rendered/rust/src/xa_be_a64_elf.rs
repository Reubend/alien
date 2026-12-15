// [Alien pure view (rust) | 135 fns, 0 structs | 0 effectful]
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
fn al_vec_ref<T: Clone>(v: impl AsRef<[T]>, i: i64) -> T { let s = v.as_ref(); let k = if i < 0 { (s.len() as i64) + i } else { i }; s[k as usize].clone() }
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Read a block's 29-bit live-in mask from either a dense `i64-vec` or sparse map (`0` when unset/oob).
// local
fn xa_be_a64_peep_lin_ref(lin_tbl: Val, bid: Val) -> Val {
    if mapp(lin_tbl) {
        let v = lin_tbl.get(bid);
        if v.is_none() {
            0
        } else {
            v
        }
    } else if ((bid >= 0) && (bid < lin_tbl.len())) {
        let v = al_vec_ref(lin_tbl, bid);
        if (v < 0) {
            0
        } else {
            v
        }
    } else {
        0
    }
}

/// Compute the 29-bit `live-out` mask of a block from its successor labels, fallthrough, `trap-live`, `call-use-m`, and `live-in` table.
pub fn xa_be_a64_peep_blk_live_out(succ_lbls: Val, exit_live: Val, ft_p: Val, next_bid: Val, lbl_m: Val, lin_m: Val, trap_live: Val, call_use_m: Val) -> Val {
    let m0 = if al_truthy(&(ft_p)) {
        (exit_live | xa_be_a64_peep_lin_ref(lin_m, next_bid))
    } else {
        exit_live
    };
    if succ_lbls.is_none() {
        m0
    } else {
        let l = head(succ_lbls);
        let tbid = lbl_m.get(l);
        if (!tbid.is_none()) {
            (m0 | xa_be_a64_peep_lin_ref(lin_m, tbid))
        } else if al_truthy(&(xa_be_a64_peep_noreturn_trap_p(l))) {
            (m0 | trap_live)
        } else if ((!call_use_m.is_none()) && call_use_m.contains_key(l)) {
            let v = call_use_m.get(l);
            (m0 | (536346624 | (if pairp(v) { head(v) } else { v })))
        } else {
            536870911
        }
    }
}

/// Populate `lin-m` with conservative `ALL29` for every block when fixed-point iteration hits its cap.
pub fn xa_be_a64_peep_live_all29(rev_blks: Val, lin_m: Val) -> Val {
    if rev_blks.is_none() {
        lin_m
    } else {
        xa_be_a64_peep_live_all29(tail(rev_blks), map_put(lin_m, nth(0, head(rev_blks)), 536870911))
    }
}

/// Pre-resolve each block's successor bid and constant exit-live mask once before liveness fixpoint sweeps.
// local
fn xa_be_a64_peep_live_prep(rev_blks: Val, lbl_m: Val, trap_live: Val, call_use_m: Val, acc: Val) -> Val {
    if rev_blks.is_none() {
        reverse(acc)
    } else {
        let blk = head(rev_blks);
        let bid = nth(0, blk);
        let bu = nth(2, blk);
        let nkill = (536870911 ^ nth(3, blk));
        let succ_lbls = nth(4, blk);
        let exit_live = nth(5, blk);
        let ft_bid = (if al_truthy(&(nth(6, blk))) { al_wrap((bid + 1)) } else { -1 });
        let sl = (if succ_lbls.is_none() { None } else { head(succ_lbls) });
        let tbid0 = (if sl.is_none() { None } else { lbl_m.get(sl) });
        let tgt_bid = (if tbid0.is_none() { -1 } else { tbid0 });
        let const_out = (if (sl.is_none() || (!tbid0.is_none())) { exit_live } else { (if al_truthy(&(xa_be_a64_peep_noreturn_trap_p(sl))) { (exit_live | trap_live) } else { (if ((!call_use_m.is_none()) && call_use_m.contains_key(sl)) { {
            let v = call_use_m.get(sl);
            (exit_live | (536346624 | (if pairp(v) { head(v) } else { v })))
        } } else { 536870911 }) }) });
        xa_be_a64_peep_live_prep(tail(rev_blks), lbl_m, trap_live, call_use_m, cons(vec![bid, bu, nkill, ft_bid, tgt_bid, const_out], acc))
    }
}

/// Perform one backward sweep over pre-resolved block summaries `lsums` without re-querying `lbl-m`/`call-use-m`.
// local
fn xa_be_a64_peep_live_sweep_fast(lsums: Val, lin_m: Val, changed: Val) -> Val {
    if lsums.is_none() {
        cons(changed, lin_m)
    } else {
        let s = head(lsums);
        let bid = nth(0, s);
        let fb = nth(3, s);
        let tb = nth(4, s);
        let m0 = nth(5, s);
        let m1 = if (fb >= 0) {
            {
                let v = lin_m.get(fb);
                if v.is_none() {
                    m0
                } else {
                    (m0 | v)
                }
            }
        } else {
            m0
        };
        let lout = if (tb >= 0) {
            {
                let v = lin_m.get(tb);
                if v.is_none() {
                    m1
                } else {
                    (m1 | v)
                }
            }
        } else {
            m1
        };
        let nlin = ((lout & nth(2, s)) | nth(1, s));
        let old = lin_m.get(bid);
        if ((!old.is_none()) && (old == nlin)) {
            xa_be_a64_peep_live_sweep_fast(tail(lsums), lin_m, changed)
        } else {
            xa_be_a64_peep_live_sweep_fast(tail(lsums), map_put(lin_m, bid, nlin), true)
        }
    }
}

/// Iterate pre-resolved 29-bit liveness sweeps up to `iters`, falling back safely to `ALL29`.
// local
fn xa_be_a64_peep_live_solve_fast(lsums: Val, rev_blks: Val, lin_m: Val, iters: Val) -> Val {
    if (iters <= 0) {
        xa_be_a64_peep_live_all29(rev_blks, lin_m)
    } else {
        let r = xa_be_a64_peep_live_sweep_fast(lsums, lin_m, None);
        if (!al_truthy(&(head(r)))) {
            tail(r)
        } else {
            xa_be_a64_peep_live_solve_fast(lsums, rev_blks, tail(r), al_wrap((iters - 1)))
        }
    }
}

/// Single tail-recursive dense backward liveness solver updating `!i64-vec` `lv` in place with zero per-sweep allocation.
// local
// !unique: lv: !i64-vec
fn xa_be_a64_peep_live_dense(cur: Val, lsums: Val, lv: Vec<i64>, nb: Val, iters: Val, chg: Val) -> Val {
    if cur.is_none() {
        if (!al_truthy(&(chg))) {
            lv
        } else if (iters <= 1) {
            vec![536870911; (nb) as usize]
        } else {
            xa_be_a64_peep_live_dense(lsums, lsums, lv, nb, al_wrap((iters - 1)), None)
        }
    } else {
        let s = head(cur);
        let bid = nth(0, s);
        let fb = nth(3, s);
        let tb = nth(4, s);
        let m0 = nth(5, s);
        let m1 = if ((fb >= 0) && (fb < nb)) {
            {
                let v = al_vec_ref(lv, fb);
                if (v < 0) {
                    m0
                } else {
                    (m0 | v)
                }
            }
        } else {
            m0
        };
        let lout = if ((tb >= 0) && (tb < nb)) {
            {
                let v = al_vec_ref(lv, tb);
                if (v < 0) {
                    m1
                } else {
                    (m1 | v)
                }
            }
        } else {
            m1
        };
        let nlin = ((lout & nth(2, s)) | nth(1, s));
        let old = al_vec_ref(lv, bid);
        if (old == nlin) {
            xa_be_a64_peep_live_dense(tail(cur), lsums, lv, nb, iters, chg)
        } else {
            xa_be_a64_peep_live_dense(tail(cur), lsums, i64_vec_set(lv, bid, nlin), nb, iters, true)
        }
    }
}

/// Run bounded backward 29-bit liveness fixed point (dense `!i64-vec` for `<= 256` blocks, sparse map otherwise).
pub fn xa_be_a64_peep_live_solve(rev_blks: Val, lbl_m: Val, lin_m: Val, trap_live: Val, call_use_m: Val, iters: Val) -> Val {
    let lsums = xa_be_a64_peep_live_prep(rev_blks, lbl_m, trap_live, call_use_m, None);
    let nb = (if rev_blks.is_none() { 0 } else { al_wrap((head(head(rev_blks)) + 1)) });
    if ((nb > 0) && (nb <= 256) && (lin_m.len() == 0)) {
        if (iters <= 0) {
            vec![536870911; (nb) as usize]
        } else {
            xa_be_a64_peep_live_dense(lsums, lsums, vec![-1; (nb) as usize], nb, iters, None)
        }
    } else {
        xa_be_a64_peep_live_solve_fast(lsums, rev_blks, lin_m, iters)
    }
}

/// Check whether an instruction is a control-flow or call barrier that cross-insn retargeting must not cross.
pub fn xa_be_a64_peep_retgt_barrier_p(op: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("lbl") || __xar_case_k == sym("b") || __xar_case_k == sym("b-far") || __xar_case_k == sym("bcond") || __xar_case_k == sym("bcond-far") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbz-far") || __xar_case_k == sym("cbnz") || __xar_case_k == sym("cbnz-far") || __xar_case_k == sym("tbz") || __xar_case_k == sym("tbz-far") || __xar_case_k == sym("tbnz") || __xar_case_k == sym("tbnz-far") || __xar_case_k == sym("bl") || __xar_case_k == sym("blr") || __xar_case_k == sym("br") || __xar_case_k == sym("ret") || __xar_case_k == sym("svc") || __xar_case_k == sym("brk") {
        true
    } else {
        None
    }
}

/// Adjust prefix live masks when splicing out `(mov-rr rd2 d)` and retargeting producer from `d` to `rd2`.
pub fn xa_be_a64_peep_fix_lout(pref_lout: Val, dbit: Val, rd2bit: Val, acc: Val) -> Val {
    if pref_lout.is_none() {
        acc
    } else {
        let m = head(pref_lout);
        xa_be_a64_peep_fix_lout(tail(pref_lout), dbit, rd2bit, cons(((m & (536870911 ^ dbit)) | rd2bit), acc))
    }
}

/// Zero-alloc read-only check whether a candidate `(mov-rr rd2 d)` exists within `fuel` steps before a barrier.
pub fn xa_be_a64_peep_has_retgt_mov_p(d: Val, out: Val, fuel: Val) -> Val {
    if (out.is_none() || (fuel <= 0)) {
        None
    } else {
        let cand = head(out);
        let op = head(cand);
        if (al_eq(op, sym("mov-rr")) && (nth(2, cand) == d)) {
            true
        } else if al_truthy(&(xa_be_a64_peep_retgt_barrier_p(op))) {
            None
        } else {
            xa_be_a64_peep_has_retgt_mov_p(d, tail(out), al_wrap((fuel - 1)))
        }
    }
}

/// Search up to `fuel` non-interfering instructions in `out` for `(mov-rr rd2 d)` with `d` dead after it.
/// Returns `(rd2 new-out new-lout)` or nil.
pub fn xa_be_a64_peep_find_retgt_mov(d: Val, dbit: Val, out: Val, lout: Val, bl_use: Val, trap_live: Val, call_use_m: Val, fuel: Val, pref_out: Val, pref_lout: Val) -> Val {
    if (out.is_none() || (fuel <= 0)) {
        None
    } else {
        let cand = head(out);
        let op = head(cand);
        let clive = head(lout);
        if (al_eq(op, sym("mov-rr")) && (nth(2, cand) == d)) {
            let rd2 = nth(1, cand);
            if ((rd2 >= 0) &&
                (rd2 <= 28) &&
                (!(rd2 == d)) &&
                ((clive & dbit) == 0) &&
                al_truthy(&(xa_be_a64_peep_pref_no_touch_p(pref_out, xa_be_a64_peep_gbit(rd2), bl_use, trap_live, call_use_m)))) {
                let rd2bit = xa_be_a64_peep_gbit(rd2);
                let nout = xa_obj_wasm_bs(pref_out, tail(out));
                let nlout = xa_be_a64_peep_fix_lout(pref_lout, dbit, rd2bit, tail(lout));
                vec![rd2, nout, nlout]
            } else {
                None
            }
        } else if al_truthy(&(xa_be_a64_peep_retgt_barrier_p(op))) {
            None
        } else {
            let ud = xa_be_a64_peep_live_ud(cand, bl_use, trap_live, call_use_m);
            let touch = ((ud & 536870911) | (ud >> 29));
            if (!((touch & dbit) == 0)) {
                None
            } else {
                xa_be_a64_peep_find_retgt_mov(d, dbit, tail(out), tail(lout), bl_use, trap_live, call_use_m, al_wrap((fuel - 1)), cons(cand, pref_out), cons(clive, pref_lout))
            }
        }
    }
}

/// Verify no instruction in `rev-pref` reads or writes GPR bit `rbit`.
pub fn xa_be_a64_peep_pref_no_touch_p(rev_pref: Val, rbit: Val, bl_use: Val, trap_live: Val, call_use_m: Val) -> Val {
    if rev_pref.is_none() {
        true
    } else {
        let ud = xa_be_a64_peep_live_ud(head(rev_pref), bl_use, trap_live, call_use_m);
        let touch = ((ud & 536870911) | (ud >> 29));
        if (!((touch & rbit) == 0)) {
            None
        } else {
            xa_be_a64_peep_pref_no_touch_p(tail(rev_pref), rbit, bl_use, trap_live, call_use_m)
        }
    }
}

/// Extract `(sk . sh)` for a pure shift `ubfm`/`sbfm` instruction, or nil.
pub fn xa_be_a64_peep_shift_kind(ins: Val) -> Val {
    let op = head(ins);
    if (al_eq(op, sym("ubfm")) && (nth(4, ins) == 63)) {
        cons(sym("lsr"), nth(3, ins))
    } else if (al_eq(op, sym("sbfm")) && (nth(4, ins) == 63)) {
        cons(sym("asr"), nth(3, ins))
    } else if (al_eq(op, sym("ubfm")) && (nth(3, ins) >= 1) && (nth(4, ins) == al_wrap((nth(3, ins) - 1)))) {
        cons(sym("lsl"), al_wrap((64 - nth(3, ins))))
    } else {
        None
    }
}

/// Map `add-i`/`sub-i` + following load/store with dead address temp into a single folded offset load/store.
pub fn xa_be_a64_peep_bwd_fold_add_mem(ins: Val, ins1: Val, d_dead1: Val) -> Val {
    let op = head(ins);
    let d = nth(1, ins);
    let base = nth(2, ins);
    let imm = nth(3, ins);
    let op1 = head(ins1);
    let delta = (if al_eq(op, sym("sub-i")) { al_wrap((0 - imm)) } else { imm });
    if (!((d < 29) && (base < 31) && (nth(2, ins1) == d))) {
        None
    } else {
        let lwk = xa_be_a64_peep_load_wk(op1);
        if ((!lwk.is_none()) && (al_truthy(&(d_dead1)) || (nth(1, ins1) == d))) {
            let sum_2 = al_wrap((delta + nth(3, ins1)));
            let sc = xa_be_a64_wk_scale(lwk);
            if ((sum_2 >= 0) && (sum_2 <= al_wrap((4095 * sc))) && (al_mod(sum_2, sc) == 0)) {
                vec![xa_be_a64_ld_scaled_op(lwk), nth(1, ins1), base, sum_2]
            } else if ((sum_2 >= -256) && (sum_2 <= 255)) {
                vec![xa_be_a64_ld_unscaled_op(lwk), nth(1, ins1), base, sum_2]
            } else {
                None
            }
        } else {
            let swk = {
                let __xar_case_k = op1;
                if __xar_case_k == sym("str-x") || __xar_case_k == sym("stur-x") {
                    sym("x")
                } else if __xar_case_k == sym("str-w") || __xar_case_k == sym("stur-w") {
                    sym("w")
                } else if __xar_case_k == sym("str-h") || __xar_case_k == sym("stur-h") {
                    sym("h")
                } else if __xar_case_k == sym("str-b") || __xar_case_k == sym("stur-b") {
                    sym("b")
                } else {
                    None
                }
            };
            if ((!swk.is_none()) && al_truthy(&(d_dead1)) && (!(nth(1, ins1) == d))) {
                let sum_2 = al_wrap((delta + nth(3, ins1)));
                let sc = xa_be_a64_wk_scale(swk);
                if ((sum_2 >= 0) && (sum_2 <= al_wrap((4095 * sc))) && (al_mod(sum_2, sc) == 0)) {
                    vec![xa_be_a64_st_scaled_op(swk), nth(1, ins1), base, sum_2]
                } else if ((sum_2 >= -256) && (sum_2 <= 255)) {
                    vec![xa_be_a64_st_unscaled_op(swk), nth(1, ins1), base, sum_2]
                } else {
                    None
                }
            } else {
                None
            }
        }
    }
}

/// True when condition `cc` ignores the carry flag (every code except cs/cc/hi/ls), so its outcome is the same after
/// `cmp x, #0` (C=1, V=0) and after `tst`/`ands` (C=0, V=0) of operands with equal N and Z.
pub fn xa_be_a64_peep_c_free_cc_p(cc: Val) -> Val {
    let code = xa_be_a64_cc_code(cc);
    (!((code == 2) || (code == 3) || (code == 8) || (code == 9)))
}

/// Scan up to `fuel` instructions after a `cmp x, #0` that would become `tst`, proving every NZCV reader before the
/// next flag sink uses a carry-free condition and no control transfer carries the flags to an unknown reader
/// (local targets must be in `flag-m`; falling off the block end needs `ft-fdead`). nil when unsure.
pub fn xa_be_a64_peep_c_free_readers_p(rest: Val, flag_m: Val, ft_fdead: Val, fuel: Val) -> Val {
    if rest.is_none() {
        ft_fdead
    } else if (fuel <= 0) {
        None
    } else {
        let ins = head(rest);
        let op = head(ins);
        if al_truthy(&(xa_be_a64_peep_flag_sink_p(op))) {
            true
        } else if (al_eq(op, sym("bcond")) || al_eq(op, sym("bcond-far"))) {
            if (al_truthy(&(xa_be_a64_peep_c_free_cc_p(nth(1, ins)))) &&
                ((!(al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(2, ins)))))) ||
                    ((!flag_m.is_none()) && flag_m.contains_key(nth(2, ins))))) {
                xa_be_a64_peep_c_free_readers_p(tail(rest), flag_m, ft_fdead, al_wrap((fuel - 1)))
            } else {
                None
            }
        } else if al_eq(op, sym("cset")) {
            if al_truthy(&(xa_be_a64_peep_c_free_cc_p(nth(2, ins)))) {
                xa_be_a64_peep_c_free_readers_p(tail(rest), flag_m, ft_fdead, al_wrap((fuel - 1)))
            } else {
                None
            }
        } else if (al_eq(op, sym("csel")) ||
            al_eq(op, sym("csinc")) ||
            al_eq(op, sym("csinv")) ||
            al_eq(op, sym("csneg"))) {
            if al_truthy(&(xa_be_a64_peep_c_free_cc_p(nth(4, ins)))) {
                xa_be_a64_peep_c_free_readers_p(tail(rest), flag_m, ft_fdead, al_wrap((fuel - 1)))
            } else {
                None
            }
        } else if al_eq(op, sym("ccmp-i")) {
            xa_be_a64_peep_c_free_cc_p(nth(4, ins))
        } else if al_truthy(&(xa_be_a64_peep_flag_reader_p(op))) {
            None
        } else if al_eq(op, sym("b")) {
            ((!flag_m.is_none()) && flag_m.contains_key(nth(1, ins)))
        } else if (al_eq(op, sym("cbz")) ||
            al_eq(op, sym("cbnz")) ||
            al_eq(op, sym("cbz-far")) ||
            al_eq(op, sym("cbnz-far"))) {
            if ((!flag_m.is_none()) &&
                ((!(al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(2, ins)))))) || flag_m.contains_key(nth(2, ins)))) {
                xa_be_a64_peep_c_free_readers_p(tail(rest), flag_m, ft_fdead, al_wrap((fuel - 1)))
            } else {
                None
            }
        } else if (al_eq(op, sym("tbz")) ||
            al_eq(op, sym("tbnz")) ||
            al_eq(op, sym("tbz-far")) ||
            al_eq(op, sym("tbnz-far"))) {
            if ((!flag_m.is_none()) &&
                ((!(al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(3, ins)))))) || flag_m.contains_key(nth(3, ins)))) {
                xa_be_a64_peep_c_free_readers_p(tail(rest), flag_m, ft_fdead, al_wrap((fuel - 1)))
            } else {
                None
            }
        } else if (al_eq(op, sym("b-far")) || al_eq(op, sym("br")) || al_eq(op, sym("lbl"))) {
            None
        } else {
            xa_be_a64_peep_c_free_readers_p(tail(rest), flag_m, ft_fdead, al_wrap((fuel - 1)))
        }
    }
}

/// Attempt 2-instruction backward dead-temp fusion between `ins` and `ins1` (`(car out)`), given `d-dead1`; `rest`
/// (the instructions after `ins1`), `flag-m` and `ft-fdead` let flag-changing folds prove the readers unaffected.
pub fn xa_be_a64_peep_bwd_fuse2(ins: Val, ins1: Val, d_dead1: Val, rest: Val, flag_m: Val, ft_fdead: Val) -> Val {
    let op = head(ins);
    let op1 = head(ins1);
    let d = nth(1, ins);
    let __xar_case_k = op;
    if __xar_case_k == sym("movz") {
        let imm = nth(2, ins);
        let hw = nth(3, ins);
        if ((hw == 0) && al_truthy(&(d_dead1)) && (imm == 0)) {
            let __xar_case_k_2 = op1;
            if __xar_case_k_2 == sym("str-x") || __xar_case_k_2 == sym("stur-x") || __xar_case_k_2 == sym("str-w") || __xar_case_k_2 == sym("stur-w") || __xar_case_k_2 == sym("str-h") || __xar_case_k_2 == sym("stur-h") || __xar_case_k_2 == sym("str-b") || __xar_case_k_2 == sym("stur-b") {
                if ((nth(1, ins1) == d) && (!(nth(2, ins1) == d))) {
                    vec![op1, 31, nth(2, ins1), nth(3, ins1)]
                } else {
                    None
                }
            } else if __xar_case_k_2 == sym("str-rx") || __xar_case_k_2 == sym("str-rw") || __xar_case_k_2 == sym("str-rh") || __xar_case_k_2 == sym("str-rb") {
                if ((nth(1, ins1) == d) && (!(nth(2, ins1) == d)) && (!(nth(3, ins1) == d))) {
                    vec![op1, 31, nth(2, ins1), nth(3, ins1), nth(4, ins1)]
                } else {
                    None
                }
            } else if __xar_case_k_2 == sym("stp-off") {
                if ((!(nth(3, ins1) == d)) && ((nth(1, ins1) == d) || (nth(2, ins1) == d))) {
                    vec![
                        sym("stp-off"),
                        (if (nth(1, ins1) == d) { 31 } else { nth(1, ins1) }),
                        (if (nth(2, ins1) == d) { 31 } else { nth(2, ins1) }),
                        nth(3, ins1),
                        nth(4, ins1)
                    ]
                } else {
                    None
                }
            } else if __xar_case_k_2 == sym("cmp-r") {
                if ((nth(2, ins1) == d) && (!(nth(1, ins1) == d)) && (nth(1, ins1) < 31)) {
                    vec![sym("cmp-i"), nth(1, ins1), 0]
                } else {
                    None
                }
            } else if __xar_case_k_2 == sym("add-r") {
                let dst = nth(1, ins1);
                let a = nth(2, ins1);
                let b = nth(3, ins1);
                if (!(dst < 31)) {
                    None
                } else if ((a == d) && (!(b == d)) && (b < 31)) {
                    vec![sym("mov-rr"), dst, b]
                } else if ((b == d) && (!(a == d)) && (a < 31)) {
                    vec![sym("mov-rr"), dst, a]
                } else {
                    None
                }
            } else if __xar_case_k_2 == sym("sub-r") {
                let dst = nth(1, ins1);
                let a = nth(2, ins1);
                let b = nth(3, ins1);
                if ((dst < 31) && (b == d) && (!(a == d)) && (a < 31)) {
                    vec![sym("mov-rr"), dst, a]
                } else {
                    None
                }
            } else {
                None
            }
        } else if ((hw == 0) && (imm <= 4095)) {
            let __xar_case_k_2 = op1;
            if __xar_case_k_2 == sym("cmp-r") {
                if (al_truthy(&(d_dead1)) && (nth(2, ins1) == d) && (!(nth(1, ins1) == d)) && (nth(1, ins1) < 31)) {
                    vec![sym("cmp-i"), nth(1, ins1), imm]
                } else {
                    None
                }
            } else if __xar_case_k_2 == sym("add-r") {
                let dst = nth(1, ins1);
                let a = nth(2, ins1);
                let b = nth(3, ins1);
                if ((!(dst < 31)) || (!(al_truthy(&(d_dead1)) || (dst == d)))) {
                    None
                } else if ((a == d) && (!(b == d)) && (b < 31)) {
                    if (imm == 0) {
                        vec![sym("mov-rr"), dst, b]
                    } else {
                        vec![sym("add-i"), dst, b, imm]
                    }
                } else if ((b == d) && (!(a == d)) && (a < 31)) {
                    if (imm == 0) {
                        vec![sym("mov-rr"), dst, a]
                    } else {
                        vec![sym("add-i"), dst, a, imm]
                    }
                } else {
                    None
                }
            } else if __xar_case_k_2 == sym("sub-r") {
                let dst = nth(1, ins1);
                let a = nth(2, ins1);
                let b = nth(3, ins1);
                if ((dst < 31) && (al_truthy(&(d_dead1)) || (dst == d)) && (b == d) && (!(a == d)) && (a < 31)) {
                    if (imm == 0) {
                        vec![sym("mov-rr"), dst, a]
                    } else {
                        vec![sym("sub-i"), dst, a, imm]
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else if (((hw == 0) && (imm > 4095) && ((imm & 4095) == 0)) ||
            ((hw == 1) && (imm >= 1) && (imm <= 255))) {
            let sh12 = (if (hw == 0) { (imm >> 12) } else { al_wrap((imm << 4)) });
            let __xar_case_k_2 = op1;
            if __xar_case_k_2 == sym("cmp-r") {
                if (al_truthy(&(d_dead1)) && (nth(2, ins1) == d) && (!(nth(1, ins1) == d)) && (nth(1, ins1) < 31)) {
                    vec![sym("cmp-i12"), nth(1, ins1), sh12]
                } else {
                    None
                }
            } else if __xar_case_k_2 == sym("add-r") {
                let dst = nth(1, ins1);
                let a = nth(2, ins1);
                let b = nth(3, ins1);
                if (!((dst < 31) && (al_truthy(&(d_dead1)) || (dst == d)))) {
                    None
                } else if ((a == d) && (!(b == d)) && (b < 31)) {
                    vec![sym("add-i12"), dst, b, sh12]
                } else if ((b == d) && (!(a == d)) && (a < 31)) {
                    vec![sym("add-i12"), dst, a, sh12]
                } else {
                    None
                }
            } else if __xar_case_k_2 == sym("sub-r") {
                let dst = nth(1, ins1);
                let a = nth(2, ins1);
                let b = nth(3, ins1);
                if ((dst < 31) && (al_truthy(&(d_dead1)) || (dst == d)) && (b == d) && (!(a == d)) && (a < 31)) {
                    vec![sym("sub-i12"), dst, a, sh12]
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else if __xar_case_k == sym("movn") {
        let imm = nth(2, ins);
        let hw = nth(3, ins);
        if (!(hw == 0)) {
            None
        } else if ((imm == 0) && al_eq(op1, sym("eor-r")) && (al_truthy(&(d_dead1)) || (nth(1, ins1) == d))) {
            let dst = nth(1, ins1);
            let a = nth(2, ins1);
            let b = nth(3, ins1);
            if ((a == d) && (!(b == d)) && (b < 31)) {
                vec![sym("mvn-r"), dst, b]
            } else if ((b == d) && (!(a == d)) && (a < 31)) {
                vec![sym("mvn-r"), dst, a]
            } else {
                None
            }
        } else if ((imm >= 0) && (imm <= 4094)) {
            let k = al_wrap((imm + 1));
            let __xar_case_k_2 = op1;
            if __xar_case_k_2 == sym("cmp-r") {
                if (al_truthy(&(d_dead1)) && (nth(2, ins1) == d) && (!(nth(1, ins1) == d)) && (nth(1, ins1) < 31)) {
                    vec![sym("cmn-i"), nth(1, ins1), k]
                } else {
                    None
                }
            } else if __xar_case_k_2 == sym("add-r") {
                let dst = nth(1, ins1);
                let a = nth(2, ins1);
                let b = nth(3, ins1);
                if (!((dst < 31) && (al_truthy(&(d_dead1)) || (dst == d)))) {
                    None
                } else if ((a == d) && (!(b == d)) && (b < 31)) {
                    vec![sym("sub-i"), dst, b, k]
                } else if ((b == d) && (!(a == d)) && (a < 31)) {
                    vec![sym("sub-i"), dst, a, k]
                } else {
                    None
                }
            } else if __xar_case_k_2 == sym("sub-r") {
                let dst = nth(1, ins1);
                let a = nth(2, ins1);
                let b = nth(3, ins1);
                if ((dst < 31) && (al_truthy(&(d_dead1)) || (dst == d)) && (b == d) && (!(a == d)) && (a < 31)) {
                    vec![sym("add-i"), dst, a, k]
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else if __xar_case_k == sym("cset") {
        let cc = nth(2, ins);
        if (xa_be_a64_cc_code(cc) >= 14) {
            None
        } else {
            let __xar_case_k_2 = op1;
            if __xar_case_k_2 == sym("cbz") || __xar_case_k_2 == sym("cbnz") {
                if (al_truthy(&(d_dead1)) && (nth(1, ins1) == d)) {
                    vec![
                        sym("bcond"),
                        (if al_eq(op1, sym("cbz")) { xa_be_a64_invert_cc(cc) } else { cc }),
                        nth(2, ins1)
                    ]
                } else {
                    None
                }
            } else if __xar_case_k_2 == sym("add-r") {
                let dst = nth(1, ins1);
                let a = nth(2, ins1);
                let b = nth(3, ins1);
                if (!(al_truthy(&(d_dead1)) || (dst == d))) {
                    None
                } else if ((a == d) && (!(b == d)) && (b < 31)) {
                    vec![sym("csinc"), dst, b, b, xa_be_a64_invert_cc(cc)]
                } else if ((b == d) && (!(a == d)) && (a < 31)) {
                    vec![sym("csinc"), dst, a, a, xa_be_a64_invert_cc(cc)]
                } else {
                    None
                }
            } else {
                None
            }
        }
    } else {
        xa_be_a64_peep_bwd_fuse2_g2(ins, ins1, d_dead1, rest, flag_m, ft_fdead, op, op1, d)
    }
}

/// Dispatch group 2 of `xa-be-a64-peep-bwd-fuse2` covering the `neg-r` through `ubfm sbfm` arms, split out to
/// respect the function size cap; unmatched keys fall through to `xa-be-a64-peep-bwd-fuse2-g3`.
// local
fn xa_be_a64_peep_bwd_fuse2_g2(ins: Val, ins1: Val, d_dead1: Val, rest: Val, flag_m: Val, ft_fdead: Val, op: Val, op1: Val, d: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("neg-r") {
        if (al_eq(op1, sym("csel")) && (al_truthy(&(d_dead1)) || (nth(1, ins1) == d))) {
            xa_be_a64_peep_fold_csel_op(ins, ins1)
        } else {
            None
        }
    } else if __xar_case_k == sym("mvn-r") {
        let s = nth(2, ins);
        if (al_eq(op1, sym("and-r")) && (s < 31) && (al_truthy(&(d_dead1)) || (nth(1, ins1) == d))) {
            let dst = nth(1, ins1);
            let a = nth(2, ins1);
            let b = nth(3, ins1);
            if ((a == d) && (!(b == d)) && (b < 31)) {
                vec![sym("bic-r"), dst, b, s]
            } else if ((b == d) && (!(a == d)) && (a < 31)) {
                vec![sym("bic-r"), dst, a, s]
            } else {
                None
            }
        } else if (al_eq(op1, sym("csel")) && (al_truthy(&(d_dead1)) || (nth(1, ins1) == d))) {
            xa_be_a64_peep_fold_csel_op(ins, ins1)
        } else {
            None
        }
    } else if __xar_case_k == sym("add-i") || __xar_case_k == sym("sub-i") {
        let cf = if (al_eq(op, sym("add-i")) &&
                al_eq(op1, sym("csel")) &&
                (al_truthy(&(d_dead1)) || (nth(1, ins1) == d))) {
            xa_be_a64_peep_fold_csel_op(ins, ins1)
        } else {
            None
        };
        if (!cf.is_none()) {
            cf
        } else {
            xa_be_a64_peep_bwd_fold_add_mem(ins, ins1, d_dead1)
        }
    } else if __xar_case_k == sym("add-r") || __xar_case_k == sym("add-r-lsl") {
        let rn = nth(2, ins);
        let rm = nth(3, ins);
        let sh = (if al_eq(op, sym("add-r-lsl")) { nth(4, ins) } else { 0 });
        if (!((rn < 31) && (rm < 31) && (nth(2, ins1) == d) && (nth(3, ins1) == 0))) {
            None
        } else {
            let li = xa_be_a64_peep_load_rx_info(op1);
            if ((!li.is_none()) &&
                al_truthy(&(if al_truthy(&(xa_be_a64_peep_fp_rx_op_p(head(li)))) {
                    d_dead1
                } else {
                    (if al_truthy(&(d_dead1)) { d_dead1 } else { (nth(1, ins1) == d) })
                }))) {
                if (sh == 0) {
                    vec![head(li), nth(1, ins1), rn, rm, 0]
                } else if ((tail(li) > 0) && (sh == tail(li))) {
                    vec![head(li), nth(1, ins1), rn, rm, 1]
                } else {
                    None
                }
            } else {
                let si = xa_be_a64_peep_store_rx_info(op1);
                if ((!si.is_none()) &&
                    al_truthy(&(d_dead1)) &&
                    (al_truthy(&(xa_be_a64_peep_fp_rx_op_p(head(si)))) || (!(nth(1, ins1) == d)))) {
                    if (sh == 0) {
                        vec![head(si), nth(1, ins1), rn, rm, 0]
                    } else if ((tail(si) > 0) && (sh == tail(si))) {
                        vec![head(si), nth(1, ins1), rn, rm, 1]
                    } else {
                        None
                    }
                } else {
                    None
                }
            }
        }
    } else if __xar_case_k == sym("and-bm") || __xar_case_k == sym("and-bm0") {
        let rn = nth(2, ins);
        let immr = nth(3, ins);
        let imms = nth(4, ins);
        if (!(rn < 31)) {
            None
        } else {
            let __xar_case_k_2 = op1;
            if __xar_case_k_2 == sym("cbz") || __xar_case_k_2 == sym("cbnz") {
                if (al_eq(op, sym("and-bm")) && (imms == 0) && al_truthy(&(d_dead1)) && (nth(1, ins1) == d)) {
                    vec![
                        (if al_eq(op1, sym("cbz")) { sym("tbz") } else { sym("tbnz") }),
                        rn,
                        (al_wrap((64 - immr)) & 63),
                        nth(2, ins1)
                    ]
                } else {
                    None
                }
            } else if __xar_case_k_2 == sym("cmp-i") {
                if (al_truthy(&(d_dead1)) &&
                    (nth(1, ins1) == d) &&
                    (nth(2, ins1) == 0) &&
                    al_truthy(&(xa_be_a64_peep_c_free_readers_p(rest, flag_m, ft_fdead, 16)))) {
                    vec![(if al_eq(op, sym("and-bm")) { sym("tst-bm") } else { sym("tst-bm0") }), rn, immr, imms]
                } else {
                    None
                }
            } else if __xar_case_k_2 == sym("ubfm") {
                if (al_eq(op, sym("and-bm")) &&
                    (nth(2, ins1) == d) &&
                    (nth(4, ins1) == 63) &&
                    (al_truthy(&(d_dead1)) || (nth(1, ins1) == d))) {
                    let r = (al_wrap((64 - immr)) & 63);
                    let w = al_wrap((imms + 1));
                    let sh = nth(3, ins1);
                    if ((al_wrap((r + w)) <= 64) && (r <= sh) && (sh < al_wrap((r + w)))) {
                        vec![sym("ubfm"), nth(1, ins1), rn, sh, al_wrap((al_wrap((r + w)) - 1))]
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        }
    } else if __xar_case_k == sym("ubfm") || __xar_case_k == sym("sbfm") {
        let sk = xa_be_a64_peep_shift_kind(ins);
        let rn = nth(2, ins);
        if (sk.is_none() || (!(rn < 31))) {
            None
        } else if ((al_eq(head(sk), sym("lsr")) || al_eq(head(sk), sym("asr"))) &&
            al_eq(op1, sym("and-bm")) &&
            (nth(2, ins1) == d) &&
            (nth(3, ins1) == 0) &&
            (al_truthy(&(d_dead1)) || (nth(1, ins1) == d)) &&
            (al_wrap((tail(sk) + nth(4, ins1))) <= 63)) {
            vec![sym("ubfm"), nth(1, ins1), rn, tail(sk), al_wrap((tail(sk) + nth(4, ins1)))]
        } else if (al_eq(head(sk), sym("lsl")) &&
            (al_eq(op1, sym("sbfm")) || al_eq(op1, sym("ubfm"))) &&
            (nth(2, ins1) == d) &&
            (nth(4, ins1) == 63) &&
            (nth(3, ins1) >= tail(sk)) &&
            (al_truthy(&(d_dead1)) || (nth(1, ins1) == d))) {
            vec![op1, nth(1, ins1), rn, al_wrap((nth(3, ins1) - tail(sk))), al_wrap((63 - tail(sk)))]
        } else if (al_eq(head(sk), sym("asr")) &&
            al_eq(op1, sym("sbfm")) &&
            (nth(2, ins1) == d) &&
            (nth(3, ins1) == 0) &&
            (al_truthy(&(d_dead1)) || (nth(1, ins1) == d)) &&
            (al_wrap((tail(sk) + nth(4, ins1))) <= 63)) {
            vec![sym("sbfm"), nth(1, ins1), rn, tail(sk), al_wrap((tail(sk) + nth(4, ins1)))]
        } else if (al_eq(op1, sym("cmp-r")) &&
            al_truthy(&(d_dead1)) &&
            (nth(2, ins1) == d) &&
            (!(nth(1, ins1) == d)) &&
            (nth(1, ins1) < 31)) {
            vec![
                {
                    let __xar_case_k_2 = head(sk);
                    if __xar_case_k_2 == sym("lsl") {
                        sym("cmp-r-lsl")
                    } else if __xar_case_k_2 == sym("lsr") {
                        sym("cmp-r-lsr")
                    } else {
                        sym("cmp-r-asr")
                    }
                },
                nth(1, ins1),
                rn,
                tail(sk)
            ]
        } else if (al_eq(op1, sym("tst-r")) && al_truthy(&(d_dead1))) {
            let a = nth(1, ins1);
            let b = nth(2, ins1);
            let top = {
                let __xar_case_k_2 = head(sk);
                if __xar_case_k_2 == sym("lsl") {
                    sym("tst-r-lsl")
                } else if __xar_case_k_2 == sym("lsr") {
                    sym("tst-r-lsr")
                } else {
                    sym("tst-r-asr")
                }
            };
            if ((b == d) && (!(a == d)) && (a < 31)) {
                vec![top, a, rn, tail(sk)]
            } else if ((a == d) && (!(b == d)) && (b < 31)) {
                vec![top, b, rn, tail(sk)]
            } else {
                None
            }
        } else {
            let mop = xa_be_a64_peep_sh_op(op1, head(sk));
            if (mop.is_none() || (!(al_truthy(&(d_dead1)) || (nth(1, ins1) == d)))) {
                None
            } else {
                let dst = nth(1, ins1);
                let a = nth(2, ins1);
                let b = nth(3, ins1);
                if ((b == d) && (!(a == d)) && (a < 31)) {
                    vec![mop, dst, a, rn, tail(sk)]
                } else if ((!(al_eq(op1, sym("sub-r")))) && (a == d) && (!(b == d)) && (b < 31)) {
                    vec![mop, dst, b, rn, tail(sk)]
                } else {
                    None
                }
            }
        }
    } else {
        xa_be_a64_peep_bwd_fuse2_g3(ins, ins1, d_dead1, op, op1, d)
    }
}

/// Dispatch group 3 of `xa-be-a64-peep-bwd-fuse2` covering the `mul` through `adr-lbl` arms, split out to
/// respect the function size cap; it also holds the original fallback.
// local
fn xa_be_a64_peep_bwd_fuse2_g3(ins: Val, ins1: Val, d_dead1: Val, op: Val, op1: Val, d: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("mul") {
        if (!(al_truthy(&(d_dead1)) ||
            ((al_eq(op1, sym("add-r")) || al_eq(op1, sym("sub-r"))) && (nth(1, ins1) == d)))) {
            None
        } else if al_eq(op1, sym("add-r")) {
            let dst = nth(1, ins1);
            let a = nth(2, ins1);
            let b = nth(3, ins1);
            if ((a == d) && (!(b == d)) && (b < 31)) {
                vec![sym("madd"), dst, nth(2, ins), nth(3, ins), b]
            } else if ((b == d) && (!(a == d)) && (a < 31)) {
                vec![sym("madd"), dst, nth(2, ins), nth(3, ins), a]
            } else {
                None
            }
        } else if al_eq(op1, sym("sub-r")) {
            let dst = nth(1, ins1);
            let a = nth(2, ins1);
            let b = nth(3, ins1);
            if ((b == d) && (!(a == d)) && (a < 31)) {
                vec![sym("msub"), dst, nth(2, ins), nth(3, ins), a]
            } else {
                None
            }
        } else {
            None
        }
    } else if __xar_case_k == sym("adr-lbl") {
        let lbl = nth(2, ins);
        if (!al_truthy(&(xa_be_a64_peep_aligned8_lbl_p(lbl)))) {
            None
        } else {
            let __xar_case_k_2 = op1;
            if __xar_case_k_2 == sym("ldr-x") || __xar_case_k_2 == sym("ldur-x") {
                if ((nth(2, ins1) == d) &&
                    (nth(3, ins1) == 0) &&
                    (nth(1, ins1) < 31) &&
                    (al_truthy(&(d_dead1)) || (nth(1, ins1) == d))) {
                    vec![sym("adr-ldr-x"), nth(1, ins1), lbl]
                } else {
                    None
                }
            } else if __xar_case_k_2 == sym("str-x") || __xar_case_k_2 == sym("stur-x") {
                if (al_truthy(&(d_dead1)) && (nth(2, ins1) == d) && (nth(3, ins1) == 0) && (!(nth(1, ins1) == d))) {
                    vec![sym("adr-str-x"), nth(1, ins1), d, lbl]
                } else {
                    None
                }
            } else if __xar_case_k_2 == sym("add-i") {
                if ((nth(2, ins1) == d) &&
                    (nth(1, ins1) < 31) &&
                    (nth(3, ins1) >= 0) &&
                    (nth(3, ins1) <= 7) &&
                    (al_truthy(&(d_dead1)) || (nth(1, ins1) == d))) {
                    vec![sym("adr-lbl-add"), nth(1, ins1), lbl, nth(3, ins1)]
                } else {
                    None
                }
            } else {
                None
            }
        }
    } else {
        None
    }
}

/// Like `xa-be-a64-peep-flags-dead-blk-p`, but uses `ft-fdead` on block fallthrough and steps past flag-transparent
/// `cbz`/`cbnz`/`tbz`/`tbnz` when the branch target also kills NZCV.
// local
fn xa_be_a64_peep_flags_dead_blk_ft_p(rest: Val, flag_m: Val, ft_fdead: Val, fuel: Val) -> Val {
    if (fuel <= 0) {
        None
    } else if rest.is_none() {
        ft_fdead
    } else {
        let ins = head(rest);
        let op = head(ins);
        if al_truthy(&(xa_be_a64_peep_flag_sink_p(op))) {
            true
        } else if al_truthy(&(xa_be_a64_peep_flag_reader_p(op))) {
            None
        } else if al_eq(op, sym("b")) {
            (
                (!(al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, ins)))))) ||
                ((!flag_m.is_none()) && flag_m.contains_key(nth(1, ins)))
            )
        } else if (al_eq(op, sym("cbz")) ||
            al_eq(op, sym("cbnz")) ||
            al_eq(op, sym("cbz-far")) ||
            al_eq(op, sym("cbnz-far"))) {
            let tgt = nth(2, ins);
            if ((!al_truthy(&(xa_be_x64_peep_local_lbl_p(tgt)))) ||
                ((!flag_m.is_none()) && flag_m.contains_key(tgt))) {
                xa_be_a64_peep_flags_dead_blk_ft_p(tail(rest), flag_m, ft_fdead, al_wrap((fuel - 1)))
            } else {
                None
            }
        } else if (al_eq(op, sym("tbz")) ||
            al_eq(op, sym("tbnz")) ||
            al_eq(op, sym("tbz-far")) ||
            al_eq(op, sym("tbnz-far"))) {
            let tgt = nth(3, ins);
            if ((!al_truthy(&(xa_be_x64_peep_local_lbl_p(tgt)))) ||
                ((!flag_m.is_none()) && flag_m.contains_key(tgt))) {
                xa_be_a64_peep_flags_dead_blk_ft_p(tail(rest), flag_m, ft_fdead, al_wrap((fuel - 1)))
            } else {
                None
            }
        } else if (al_eq(op, sym("lbl")) || al_eq(op, sym("b-far")) || al_eq(op, sym("br"))) {
            None
        } else {
            xa_be_a64_peep_flags_dead_blk_ft_p(tail(rest), flag_m, ft_fdead, al_wrap((fuel - 1)))
        }
    }
}

/// Fold `cset r cc; [neg-r t s;] cmp-i r 0; csel/csinc/csinv/csneg/bcond ... eq/ne` when `r` and NZCV flags are dead.
/// Returns `(fused-ins tail-out tail-lout)` or nil.
pub fn xa_be_a64_peep_bwd_fuse_cset_cmp(ins: Val, out: Val, lout: Val, flag_m: Val, ft_fdead: Val) -> Val {
    let r = nth(1, ins);
    let cc = nth(2, ins);
    if ((r < 0) || (r > 25) || (xa_be_a64_cc_code(cc) >= 14) || (!(pairp(out) && pairp(tail(out))))) {
        None
    } else {
        let o0 = head(out);
        let o1 = head(tail(out));
        let rbit = xa_be_a64_peep_gbit(r);
        if (al_eq(head(o0), sym("cmp-i")) &&
            (nth(1, o0) == r) &&
            (nth(2, o0) == 0) &&
            (al_eq(head(o1), sym("csel")) ||
                al_eq(head(o1), sym("csinc")) ||
                al_eq(head(o1), sym("csinv")) ||
                al_eq(head(o1), sym("csneg"))) &&
            ((nth(4, o1) == "ne") || (nth(4, o1) == "eq")) &&
            (!(nth(2, o1) == r)) &&
            (!(nth(3, o1) == r))) {
            let live_aft = head(tail(lout));
            let tail_out = tail(tail(out));
            let tail_lout = tail(tail(lout));
            if (((nth(1, o1) == r) || ((live_aft & rbit) == 0)) &&
                al_truthy(&(xa_be_a64_peep_flags_dead_blk_ft_p(tail_out, flag_m, ft_fdead, 16)))) {
                let eff_cc = (if (nth(4, o1) == "ne") { cc } else { xa_be_a64_invert_cc(cc) });
                vec![vec![head(o1), nth(1, o1), nth(2, o1), nth(3, o1), eff_cc], tail_out, tail_lout]
            } else {
                None
            }
        } else if (al_eq(head(o0), sym("cmp-i")) &&
            (nth(1, o0) == r) &&
            (nth(2, o0) == 0) &&
            al_eq(head(o1), sym("bcond")) &&
            ((nth(1, o1) == "ne") || (nth(1, o1) == "eq"))) {
            let live_aft = head(tail(lout));
            let tail_out = tail(tail(out));
            let tail_lout = tail(tail(lout));
            let tgt = nth(2, o1);
            if (((live_aft & rbit) == 0) &&
                al_truthy(&(xa_be_a64_peep_flags_dead_blk_ft_p(tail_out, flag_m, ft_fdead, 16))) &&
                ((!al_truthy(&(xa_be_x64_peep_local_lbl_p(tgt)))) || flag_m.contains_key(tgt))) {
                let eff_cc = (if (nth(1, o1) == "ne") { cc } else { xa_be_a64_invert_cc(cc) });
                vec![vec![sym("bcond"), eff_cc, tgt], tail_out, tail_lout]
            } else {
                None
            }
        } else if (al_eq(head(o0), sym("neg-r")) &&
            pairp(tail(tail(out))) &&
            al_truthy(&({
                let o2 = head(tail(tail(out)));
                (
                    al_eq(head(o1), sym("cmp-i")) &&
                    (
                        (nth(1, o1) == r) &&
                        (
                            (nth(2, o1) == 0) &&
                            (al_eq(head(o2), sym("csel")) && ((nth(4, o2) == "ne") || (nth(4, o2) == "eq")))
                        )
                    )
                )
            }))) {
            let treg = nth(1, o0);
            let sreg = nth(2, o0);
            let o2 = head(tail(tail(out)));
            let dst = nth(1, o2);
            let a = nth(2, o2);
            let b = nth(3, o2);
            let c2 = nth(4, o2);
            let live_aft = head(tail(tail(lout)));
            let tail_out = tail(tail(tail(out)));
            let tail_lout = tail(tail(tail(lout)));
            if ((treg >= 0) &&
                (treg <= 25) &&
                (!(treg == r)) &&
                (!(sreg == r)) &&
                (!(treg == sreg)) &&
                (sreg < 31) &&
                ((dst == r) || ((live_aft & rbit) == 0)) &&
                ((dst == treg) || ((live_aft & xa_be_a64_peep_gbit(treg)) == 0)) &&
                al_truthy(&(xa_be_a64_peep_flags_dead_blk_p(tail_out, flag_m, 16)))) {
                let eff_cc = (if (c2 == "ne") { cc } else { xa_be_a64_invert_cc(cc) });
                if ((a == treg) && (b == sreg)) {
                    vec![vec![sym("csneg"), dst, sreg, sreg, xa_be_a64_invert_cc(eff_cc)], tail_out, tail_lout]
                } else if ((a == sreg) && (b == treg)) {
                    vec![vec![sym("csneg"), dst, sreg, sreg, eff_cc], tail_out, tail_lout]
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Check whether `op` is a pure flag-only compare/test opcode safe to delete when immediately overwritten by a flag sink.
pub fn xa_be_a64_peep_pure_cmp_p(op: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("cmp-i") || __xar_case_k == sym("cmn-i") || __xar_case_k == sym("cmp-i12") || __xar_case_k == sym("cmn-i12") || __xar_case_k == sym("cmp-r") || __xar_case_k == sym("cmp-r-lsl") || __xar_case_k == sym("cmp-r-lsr") || __xar_case_k == sym("cmp-r-asr") || __xar_case_k == sym("tst-bm") || __xar_case_k == sym("tst-bm0") || __xar_case_k == sym("tst-r") || __xar_case_k == sym("tst-r-lsl") || __xar_case_k == sym("tst-r-lsr") || __xar_case_k == sym("tst-r-asr") {
        true
    } else {
        None
    }
}

/// Return the highest zero-extended bit index for a narrow zero-extending load opcode (`ldr-b/h/w`), or -1.
pub fn xa_be_a64_peep_zload_top(op: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("ldr-b") || __xar_case_k == sym("ldur-b") || __xar_case_k == sym("ldr-rb") {
        7
    } else if __xar_case_k == sym("ldr-h") || __xar_case_k == sym("ldur-h") || __xar_case_k == sym("ldr-rh") {
        15
    } else if __xar_case_k == sym("ldr-w") || __xar_case_k == sym("ldur-w") || __xar_case_k == sym("ldr-rw") {
        31
    } else {
        -1
    }
}

/// Fold an address add across one independent ordinary load without changing memory order.
/// The load must neither consume the address temporary nor overwrite either component of the address.
pub fn xa_be_a64_peep_bwd_fold_addr_middle(ins: Val, mid: Val, mem: Val, laft: Val) -> Val {
    let d = nth(1, ins);
    let rn = nth(2, ins);
    let rm = nth(3, ins);
    let op = head(mid);
    if ((d >= 0) &&
        (d <= 25) &&
        ((!xa_be_a64_peep_load_wk(op).is_none()) ||
            al_truthy(&({
                let __xar_case_k = op;
                if __xar_case_k == sym("ldr-rx") || __xar_case_k == sym("ldr-rw") || __xar_case_k == sym("ldrsw-rx") || __xar_case_k == sym("ldr-rh") || __xar_case_k == sym("ldrsh-rx") || __xar_case_k == sym("ldr-rb") || __xar_case_k == sym("ldrsb-rx") {
                    true
                } else {
                    None
                }
            }))) &&
        (!(nth(1, mid) == rn)) &&
        (!(nth(1, mid) == rm)) &&
        (!(nth(1, mid) == d)) &&
        (!(nth(2, mid) == d)) &&
        ((!xa_be_a64_peep_load_wk(op).is_none()) || (!(nth(3, mid) == d))) &&
        pairp(tail(tail(mem))) &&
        (nth(2, mem) == d)) {
        xa_be_a64_peep_bwd_fuse2(ins, mem, ((laft & xa_be_a64_peep_gbit(d)) == 0), None, None, None)
    } else {
        None
    }
}

/// Fold 3-instruction backward patterns, returning `(kind ins-a ins-b tail-out tail-lout laft)` or nil.
/// Keep independent loads in place when eliding an address calculation or a shifted comparison temporary.
pub fn xa_be_a64_peep_bwd_fuse3(ins: Val, out: Val, lout: Val, flag_m: Val, ft_fdead: Val) -> Val {
    if (!(pairp(out) && pairp(tail(out)))) {
        None
    } else {
        let op = head(ins);
        let o0 = head(out);
        let o1 = head(tail(out));
        let tail_out = tail(tail(out));
        let tail_lout = tail(tail(lout));
        if (al_eq(op, sym("add-r")) || al_eq(op, sym("add-r-lsl"))) {
            let laft = head(tail(lout));
            let fused = xa_be_a64_peep_bwd_fold_addr_middle(ins, o0, o1, laft);
            if fused.is_none() {
                None
            } else {
                vec![sym("addr"), o0, fused, tail_out, tail_lout, laft]
            }
        } else if ((al_eq(op, sym("ubfm")) || al_eq(op, sym("sbfm"))) &&
            al_eq(head(o0), sym("cmp-r")) &&
            al_eq(head(o1), sym("bcond"))) {
            let d = nth(1, ins);
            let rn = nth(2, ins);
            let sk = xa_be_a64_peep_shift_kind(ins);
            let b = nth(2, o0);
            let cc = nth(1, o1);
            let tgt = nth(2, o1);
            let sw = xa_be_a64_swap_cc(cc);
            if ((!sk.is_none()) &&
                (!sw.is_none()) &&
                (d >= 0) &&
                (d <= 25) &&
                (rn < 31) &&
                (nth(1, o0) == d) &&
                (!(b == d)) &&
                (b < 31) &&
                ((head(lout) & xa_be_a64_peep_gbit(d)) == 0) &&
                al_truthy(&(if tail_out.is_none() {
                    ft_fdead
                } else {
                    xa_be_a64_peep_flags_dead_blk_p(tail_out, flag_m, 16)
                })) &&
                ((!al_truthy(&(xa_be_x64_peep_local_lbl_p(tgt)))) || flag_m.contains_key(tgt))) {
                let cop = {
                    let __xar_case_k = head(sk);
                    if __xar_case_k == sym("lsl") {
                        sym("cmp-r-lsl")
                    } else if __xar_case_k == sym("lsr") {
                        sym("cmp-r-lsr")
                    } else {
                        sym("cmp-r-asr")
                    }
                };
                vec![
                    sym("shcmp"),
                    vec![cop, b, rn, tail(sk)],
                    vec![sym("bcond"), sw, tgt],
                    tail_out,
                    tail_lout,
                    head(tail(lout))
                ]
            } else {
                None
            }
        } else if al_eq(op, sym("mul")) {
            let d = nth(1, ins);
            let rn = nth(2, ins);
            let rm = nth(3, ins);
            let op1 = head(o1);
            let laft = head(tail(lout));
            if ((d >= 0) &&
                (d <= 25) &&
                (rn < 31) &&
                (rm < 31) &&
                (al_eq(op1, sym("add-r")) || al_eq(op1, sym("sub-r"))) &&
                al_truthy(&(xa_be_a64_peep_pure_reg_mid_p(o0))) &&
                al_truthy(&({
                    let md = nth(1, o0);
                    (
                        (!(md == d)) &&
                        ((!(md == rn)) && ((!(md == rm)) && (!(al_truthy(&(xa_be_a64_peep_mid_reads_p(o0, d)))))))
                    )
                })) &&
                ((nth(1, o1) == d) || ((laft & xa_be_a64_peep_gbit(d)) == 0))) {
                let fused = xa_be_a64_peep_bwd_fuse2(ins, o1, ((laft & xa_be_a64_peep_gbit(d)) == 0), None, None, None);
                if fused.is_none() {
                    None
                } else {
                    vec![sym("madd"), o0, fused, tail_out, tail_lout, laft]
                }
            } else {
                None
            }
        } else if ((xa_be_a64_peep_zload_top(op) >= 0) &&
            al_eq(head(o0), sym("ubfm")) &&
            (al_eq(head(o1), sym("cmp-i")) || al_eq(head(o1), sym("sub-i")))) {
            let ztop = xa_be_a64_peep_zload_top(op);
            let d = nth(1, ins);
            let d2 = nth(1, o0);
            let immr = nth(3, o0);
            let imms = nth(4, o0);
            let is_lsl = ((immr >= 1) && (imms == al_wrap((immr - 1))));
            let k = (if al_truthy(&(is_lsl)) { al_wrap((64 - immr)) } else { 0 });
            let laft = head(tail(lout));
            if (al_eq(head(o1), sym("cmp-i")) &&
                al_truthy(&(is_lsl)) &&
                (d >= 0) &&
                (d <= 25) &&
                (d2 >= 0) &&
                (d2 <= 25) &&
                (nth(2, o0) == d) &&
                (nth(1, o1) == d2) &&
                (al_wrap((ztop + k)) <= 62) &&
                ((laft & xa_be_a64_peep_gbit(d2)) == 0) &&
                al_truthy(&({
                    let imm = nth(2, o1);
                    if (k >= 12) {
                        (imm == 0)
                    } else {
                        ((imm & al_wrap((al_wrap((1 << (k & 63))) - 1))) == 0)
                    }
                }))) {
                let imm = nth(2, o1);
                vec![
                    sym("zcmp"),
                    ins,
                    vec![sym("cmp-i"), d, (if (k >= 12) { 0 } else { (imm >> (k & 63)) })],
                    tail_out,
                    tail_lout,
                    laft
                ]
            } else if (al_eq(head(o1), sym("sub-i")) &&
                al_truthy(&(is_lsl)) &&
                (k < 12) &&
                (d >= 0) &&
                (d <= 25) &&
                (d2 >= 0) &&
                (d2 <= 25) &&
                (nth(2, o0) == d) &&
                (nth(2, o1) == d2) &&
                (al_wrap((ztop + k)) <= 62) &&
                ((laft & xa_be_a64_peep_gbit(d2)) == 0) &&
                pairp(tail_out) &&
                pairp(tail(tail_out)) &&
                al_truthy(&({
                    let dst = nth(1, o1);
                    let o2 = head(tail_out);
                    let o3 = head(tail(tail_out));
                    let lo = nth(3, o1);
                    let mask = al_wrap((al_wrap((1 << (k & 63))) - 1));
                    if (dst >= 0) {
                        if (dst <= 25) {
                            if (!(dst == d)) {
                                if al_eq(head(o2), sym("cmp-i")) {
                                    if (nth(1, o2) == dst) {
                                        if ((lo & mask) == 0) {
                                            if ((nth(2, o2) & mask) == 0) {
                                                if ((head(tail_lout) & xa_be_a64_peep_gbit(dst)) == 0) {
                                                    if al_eq(head(o3), sym("bcond")) {
                                                        if al_truthy(&({
                                                                let cc = nth(1, o3);
                                                                (
                                                                    (cc == "ls") ||
                                                                    (
                                                                        (cc == "hi") ||
                                                                        (
                                                                            (cc == "cc") ||
                                                                            ((cc == "lo") || ((cc == "cs") || ((cc == "hs") || ((cc == "eq") || (cc == "ne")))))
                                                                        )
                                                                    )
                                                                )
                                                            })) {
                                                            {
                                                                let after_o3 = tail(tail(tail_out));
                                                                let tgt = nth(2, o3);
                                                                if al_truthy(&(if after_o3.is_none() {
                                                                        ft_fdead
                                                                    } else {
                                                                        xa_be_a64_peep_flags_dead_blk_p(after_o3, flag_m, 16)
                                                                    })) {
                                                                    ((!al_truthy(&(xa_be_x64_peep_local_lbl_p(tgt)))) || flag_m.contains_key(tgt))
                                                                } else {
                                                                    None
                                                                }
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
                }))) {
                let dst = nth(1, o1);
                let o2 = head(tail_out);
                let lo2 = (nth(3, o1) >> (k & 63));
                let span2 = (nth(2, o2) >> (k & 63));
                let l_after_o2 = head(tail_lout);
                let l_before_o2 = (l_after_o2 | xa_be_a64_peep_gbit(dst));
                vec![
                    sym("zrng"),
                    ins,
                    vec![sym("sub-i"), dst, d, lo2],
                    cons(vec![sym("cmp-i"), dst, span2], tail(tail_out)),
                    tail_lout,
                    l_before_o2
                ]
            } else {
                None
            }
        } else if al_eq(op, sym("cset")) {
            let r = nth(1, ins);
            let cc = nth(2, ins);
            if ((r < 0) ||
                (r > 25) ||
                (xa_be_a64_cc_code(cc) >= 14) ||
                (!(al_eq(head(o0), sym("cmp-i")) && (nth(1, o0) == r) && (nth(2, o0) == 0)))) {
                None
            } else {
                let op1 = head(o1);
                let laft = head(tail(lout));
                if ((al_eq(op1, sym("csel")) ||
                        al_eq(op1, sym("csinc")) ||
                        al_eq(op1, sym("csinv")) ||
                        al_eq(op1, sym("csneg"))) &&
                    ((nth(4, o1) == "ne") || (nth(4, o1) == "eq")) &&
                    al_truthy(&(xa_be_a64_peep_flags_dead_blk_ft_p(tail_out, flag_m, ft_fdead, 16)))) {
                    let eff_cc = (if (nth(4, o1) == "ne") { cc } else { xa_be_a64_invert_cc(cc) });
                    vec![
                        sym("cset2"),
                        ins,
                        vec![op1, nth(1, o1), nth(2, o1), nth(3, o1), eff_cc],
                        tail_out,
                        tail_lout,
                        laft
                    ]
                } else if (al_eq(op1, sym("bcond")) &&
                    ((nth(1, o1) == "ne") || (nth(1, o1) == "eq")) &&
                    al_truthy(&({
                        let tgt = nth(2, o1);
                        if al_truthy(&(xa_be_a64_peep_flags_dead_blk_ft_p(tail_out, flag_m, ft_fdead, 16))) {
                            ((!al_truthy(&(xa_be_x64_peep_local_lbl_p(tgt)))) || flag_m.contains_key(tgt))
                        } else {
                            None
                        }
                    }))) {
                    let eff_cc = (if (nth(1, o1) == "ne") { cc } else { xa_be_a64_invert_cc(cc) });
                    vec![sym("cset2"), ins, vec![sym("bcond"), eff_cc, nth(2, o1)], tail_out, tail_lout, laft]
                } else {
                    None
                }
            }
        } else if (al_eq(op, sym("neg-r")) ||
            al_eq(op, sym("mvn-r")) ||
            al_eq(op, sym("add-i")) ||
            al_eq(op, sym("movz")) ||
            al_eq(op, sym("movn"))) {
            xa_be_a64_peep_fold_csel_fuse3(ins, out, lout)
        } else {
            None
        }
    }
}

/// Drop a redundant exact-equal pure compare `ins` appearing after 1..3 non-flag-writing conditional ops
/// (`cset`/`csel`/`csinc`/`csinv`/`csneg`) that leave `ins`'s operand GPR(s) untouched. Returns `(out . lout)` or nil.
// local
fn xa_be_a64_peep_drop_dup_cmp_loop(ins: Val, r1: Val, r2: Val, out: Val, lout: Val, steps: Val, acc_o: Val, acc_l: Val) -> Val {
    if (out.is_none() || (steps <= 0)) {
        None
    } else {
        let cur = head(out);
        let cop = head(cur);
        if (cur == ins) {
            cons(xa_rev_prepend(acc_o, tail(out)), xa_rev_prepend(acc_l, tail(lout)))
        } else if ((al_eq(cop, sym("cset")) ||
                al_eq(cop, sym("csel")) ||
                al_eq(cop, sym("csinc")) ||
                al_eq(cop, sym("csinv")) ||
                al_eq(cop, sym("csneg"))) &&
            (!(nth(1, cur) == r1)) &&
            (!(nth(1, cur) == r2))) {
            xa_be_a64_peep_drop_dup_cmp_loop(ins, r1, r2, tail(out), tail(lout), al_wrap((steps - 1)), cons(cur, acc_o), cons(head(lout), acc_l))
        } else {
            None
        }
    }
}

// local
fn xa_be_a64_peep_drop_dup_cmp(ins: Val, out: Val, lout: Val) -> Val {
    let op = head(ins);
    let __xar_case_k = op;
    if __xar_case_k == sym("cmp-r") || __xar_case_k == sym("tst-r") {
        xa_be_a64_peep_drop_dup_cmp_loop(ins, nth(1, ins), nth(2, ins), out, lout, 4, None, None)
    } else if __xar_case_k == sym("cmp-i") || __xar_case_k == sym("cmn-i") || __xar_case_k == sym("tst-bm") || __xar_case_k == sym("tst-bm0") {
        xa_be_a64_peep_drop_dup_cmp_loop(ins, nth(1, ins), -1, out, lout, 4, None, None)
    } else {
        None
    }
}

/// Compute the distance (`0..4`) to the first `(mov-rr ...)` in `out` before any barrier, or `5` when none exists.
// local
fn xa_be_a64_peep_mov_dist(out: Val, idx: Val) -> Val {
    if (out.is_none() || (idx >= 5)) {
        5
    } else {
        let op = head(head(out));
        if al_eq(op, sym("mov-rr")) {
            idx
        } else if al_truthy(&(xa_be_a64_peep_retgt_barrier_p(op))) {
            5
        } else {
            xa_be_a64_peep_mov_dist(tail(out), al_wrap((idx + 1)))
        }
    }
}

/// Advance `dmov` when prepending instruction with opcode `op` onto `out`.
// local
fn xa_be_a64_peep_next_dmov(op: Val, dmov: Val) -> Val {
    if al_eq(op, sym("mov-rr")) {
        0
    } else if al_truthy(&(xa_be_a64_peep_retgt_barrier_p(op))) {
        5
    } else if (dmov < 5) {
        al_wrap((dmov + 1))
    } else {
        5
    }
}

/// Fast 6-arg backward single-block pass with exact `dmov` tracking and packed `bcfg = (vec bl-use trap-live call-use-m flag-m ft-fdead)`.
// local
fn xa_be_a64_peep_bwd_blk_fast(rev_insns: Val, live: Val, out: Val, lout: Val, dmov: Val, bcfg: Val) -> Val {
    if rev_insns.is_none() {
        out
    } else {
        let ins = head(rev_insns);
        let rem = tail(rev_insns);
        let op = head(ins);
        let bl_use = al_at(bcfg, 0);
        let trap_live = al_at(bcfg, 1);
        let call_use_m = al_at(bcfg, 2);
        let __xar_case_k = op;
        if __xar_case_k == sym("lbl") || __xar_case_k == sym("b") || __xar_case_k == sym("b-far") || __xar_case_k == sym("bcond") || __xar_case_k == sym("bcond-far") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbnz") || __xar_case_k == sym("cbz-far") || __xar_case_k == sym("cbnz-far") || __xar_case_k == sym("tbz") || __xar_case_k == sym("tbnz") || __xar_case_k == sym("tbz-far") || __xar_case_k == sym("tbnz-far") || __xar_case_k == sym("str-x") || __xar_case_k == sym("stur-x") || __xar_case_k == sym("str-w") || __xar_case_k == sym("stur-w") || __xar_case_k == sym("str-h") || __xar_case_k == sym("stur-h") || __xar_case_k == sym("str-b") || __xar_case_k == sym("stur-b") || __xar_case_k == sym("str-d") || __xar_case_k == sym("stur-d") || __xar_case_k == sym("str-s") || __xar_case_k == sym("stur-s") || __xar_case_k == sym("str-q") || __xar_case_k == sym("stur-q") || __xar_case_k == sym("stp-off") || __xar_case_k == sym("stp-pre") || __xar_case_k == sym("stp-d-off") || __xar_case_k == sym("stp-q-off") || __xar_case_k == sym("ldp-off") || __xar_case_k == sym("ldp-post") || __xar_case_k == sym("ldp-d-off") || __xar_case_k == sym("ldp-q-off") || __xar_case_k == sym("bl") || __xar_case_k == sym("blr") || __xar_case_k == sym("br") || __xar_case_k == sym("ret") || __xar_case_k == sym("svc") || __xar_case_k == sym("brk") || __xar_case_k == sym("nop") {
            let ud = xa_be_a64_peep_live_ud(ins, bl_use, trap_live, call_use_m);
            let nlive = ((live & (536870911 ^ (ud >> 29))) | (ud & 536870911));
            xa_be_a64_peep_bwd_blk_fast(rem, nlive, cons(ins, out), cons(live, lout), xa_be_a64_peep_next_dmov(op, dmov), bcfg)
        } else {
            if (al_truthy(&(xa_be_a64_peep_pure_dce_p(ins))) &&
                ((live & xa_be_a64_peep_gbit(head(tail(ins)))) == 0)) {
                xa_be_a64_peep_bwd_blk_fast(rem, live, out, lout, dmov, bcfg)
            } else if (pairp(out) &&
                al_truthy(&(xa_be_a64_peep_pure_cmp_p(op))) &&
                al_truthy(&(xa_be_a64_peep_flag_sink_p(head(head(out)))))) {
                xa_be_a64_peep_bwd_blk_fast(rem, live, out, lout, dmov, bcfg)
            } else if (pairp(out) &&
                al_truthy(&(xa_be_a64_peep_pure_cmp_p(op))) &&
                (!((xa_be_a64_peep_drop_dup_cmp(ins, out, lout)).is_none()))) {
                let dc = xa_be_a64_peep_drop_dup_cmp(ins, out, lout);
                let out1 = head(dc);
                let lout1 = tail(dc);
                let ud = xa_be_a64_peep_live_ud(ins, bl_use, trap_live, call_use_m);
                let nlive = ((live & (536870911 ^ (ud >> 29))) | (ud & 536870911));
                let nout = cons(ins, out1);
                xa_be_a64_peep_bwd_blk_fast(rem, nlive, nout, cons(live, lout1), xa_be_a64_peep_mov_dist(nout, 0), bcfg)
            } else if out.is_none() {
                let ud = xa_be_a64_peep_live_ud(ins, bl_use, trap_live, call_use_m);
                let nlive = ((live & (536870911 ^ (ud >> 29))) | (ud & 536870911));
                xa_be_a64_peep_bwd_blk_fast(rem, nlive, cons(ins, out), cons(live, lout), xa_be_a64_peep_next_dmov(op, 5), bcfg)
            } else {
                let flag_m = al_at(bcfg, 3);
                let ft_fdead = al_at(bcfg, 4);
                let fr = if al_eq(op, sym("cset")) {
                    xa_be_a64_peep_bwd_fuse_cset_cmp(ins, out, lout, flag_m, ft_fdead)
                } else {
                    None
                };
                if (!fr.is_none()) {
                    let fins = nth(0, fr);
                    let tout = nth(1, fr);
                    let tlout = nth(2, fr);
                    let laft = (if al_eq(head(head(out)), sym("neg-r")) { nth(2, lout) } else { nth(1, lout) });
                    let ud = xa_be_a64_peep_live_ud(fins, bl_use, trap_live, call_use_m);
                    let nlive = ((laft & (536870911 ^ (ud >> 29))) | (ud & 536870911));
                    let nout = cons(fins, tout);
                    xa_be_a64_peep_bwd_blk_fast(rem, nlive, nout, cons(laft, tlout), xa_be_a64_peep_mov_dist(nout, 0), bcfg)
                } else {
                    let f3 = if al_truthy(&({
                            let __xar_case_k_2 = op;
                            if __xar_case_k_2 == sym("add-r") || __xar_case_k_2 == sym("add-r-lsl") || __xar_case_k_2 == sym("mul") || __xar_case_k_2 == sym("ubfm") || __xar_case_k_2 == sym("sbfm") || __xar_case_k_2 == sym("ldr-b") || __xar_case_k_2 == sym("ldur-b") || __xar_case_k_2 == sym("ldr-rb") || __xar_case_k_2 == sym("ldr-h") || __xar_case_k_2 == sym("ldur-h") || __xar_case_k_2 == sym("ldr-rh") || __xar_case_k_2 == sym("ldr-w") || __xar_case_k_2 == sym("ldur-w") || __xar_case_k_2 == sym("ldr-rw") || __xar_case_k_2 == sym("cset") || __xar_case_k_2 == sym("neg-r") || __xar_case_k_2 == sym("mvn-r") || __xar_case_k_2 == sym("add-i") || __xar_case_k_2 == sym("movz") || __xar_case_k_2 == sym("movn") {
                                true
                            } else {
                                None
                            }
                        })) {
                        xa_be_a64_peep_bwd_fuse3(ins, out, lout, flag_m, ft_fdead)
                    } else {
                        None
                    };
                    if (!f3.is_none()) {
                        let ia = nth(1, f3);
                        let ib = nth(2, f3);
                        let tout = nth(3, f3);
                        let tlout = nth(4, f3);
                        let laft = nth(5, f3);
                        let udb = xa_be_a64_peep_live_ud(ib, bl_use, trap_live, call_use_m);
                        let lmid = ((laft & (536870911 ^ (udb >> 29))) | (udb & 536870911));
                        let uda = xa_be_a64_peep_live_ud(ia, bl_use, trap_live, call_use_m);
                        let nlive = ((lmid & (536870911 ^ (uda >> 29))) | (uda & 536870911));
                        let nout = cons(ia, cons(ib, tout));
                        xa_be_a64_peep_bwd_blk_fast(rem, nlive, nout, cons(lmid, cons(laft, tlout)), xa_be_a64_peep_mov_dist(nout, 0), bcfg)
                    } else {
                        let f2 = if (al_truthy(&({
                                    let __xar_case_k_2 = op;
                                    if __xar_case_k_2 == sym("movz") || __xar_case_k_2 == sym("movn") || __xar_case_k_2 == sym("cset") || __xar_case_k_2 == sym("neg-r") || __xar_case_k_2 == sym("mvn-r") || __xar_case_k_2 == sym("add-i") || __xar_case_k_2 == sym("sub-i") || __xar_case_k_2 == sym("add-r") || __xar_case_k_2 == sym("add-r-lsl") || __xar_case_k_2 == sym("and-bm") || __xar_case_k_2 == sym("and-bm0") || __xar_case_k_2 == sym("ubfm") || __xar_case_k_2 == sym("sbfm") || __xar_case_k_2 == sym("mul") || __xar_case_k_2 == sym("adr-lbl") {
                                        true
                                    } else {
                                        None
                                    }
                                })) &&
                                (head(tail(ins)) >= 0) &&
                                (head(tail(ins)) <= 25)) {
                            xa_be_a64_peep_bwd_fuse2(ins, head(out), ((head(lout) & xa_be_a64_peep_gbit(head(tail(ins)))) == 0), tail(out), flag_m, ft_fdead)
                        } else {
                            None
                        };
                        if (!f2.is_none()) {
                            let laft = head(lout);
                            if (al_eq(head(f2), sym("mov-rr")) && (head(tail(f2)) == nth(2, f2))) {
                                let nout = tail(out);
                                xa_be_a64_peep_bwd_blk_fast(rem, laft, nout, tail(lout), xa_be_a64_peep_mov_dist(nout, 0), bcfg)
                            } else {
                                let ud = xa_be_a64_peep_live_ud(f2, bl_use, trap_live, call_use_m);
                                let nlive = ((laft & (536870911 ^ (ud >> 29))) | (ud & 536870911));
                                let nout = cons(f2, tail(out));
                                xa_be_a64_peep_bwd_blk_fast(rem, nlive, nout, cons(laft, tail(lout)), xa_be_a64_peep_mov_dist(nout, 0), bcfg)
                            }
                        } else {
                            let rm = if ((dmov < 5) &&
                                    al_truthy(&(xa_be_a64_peep_retargetable_p(ins))) &&
                                    al_truthy(&(xa_be_a64_peep_has_retgt_mov_p(head(tail(ins)), out, 5)))) {
                                xa_be_a64_peep_find_retgt_mov(head(tail(ins)), xa_be_a64_peep_gbit(head(tail(ins))), out, lout, bl_use, trap_live, call_use_m, 5, None, None)
                            } else {
                                None
                            };
                            if (!rm.is_none()) {
                                let d = head(tail(ins));
                                let dbit = xa_be_a64_peep_gbit(d);
                                let rd2 = nth(0, rm);
                                let rd2bit = xa_be_a64_peep_gbit(rd2);
                                let nout = nth(1, rm);
                                let nlout = nth(2, rm);
                                let rins = cons(op, cons(rd2, tail(tail(ins))));
                                let laft = ((live & (536870911 ^ dbit)) | rd2bit);
                                if (al_eq(op, sym("mov-rr")) && (rd2 == nth(2, ins))) {
                                    xa_be_a64_peep_bwd_blk_fast(rem, laft, nout, nlout, xa_be_a64_peep_mov_dist(nout, 0), bcfg)
                                } else {
                                    let ud = xa_be_a64_peep_live_ud(rins, bl_use, trap_live, call_use_m);
                                    let nlive = ((laft & (536870911 ^ (ud >> 29))) | (ud & 536870911));
                                    let nout1 = cons(rins, nout);
                                    xa_be_a64_peep_bwd_blk_fast(rem, nlive, nout1, cons(laft, nlout), xa_be_a64_peep_mov_dist(nout1, 0), bcfg)
                                }
                            } else {
                                let ud = xa_be_a64_peep_live_ud(ins, bl_use, trap_live, call_use_m);
                                let nlive = ((live & (536870911 ^ (ud >> 29))) | (ud & 536870911));
                                xa_be_a64_peep_bwd_blk_fast(rem, nlive, cons(ins, out), cons(live, lout), xa_be_a64_peep_next_dmov(op, dmov), bcfg)
                            }
                        }
                    }
                }
            }
        }
    }
}

/// Backward single-block pass performing dead pure-def/dead-cmp elimination, dead-temp fusion, and 0..4-insn retargeting.
pub fn xa_be_a64_peep_bwd_blk(rev_insns: Val, live: Val, out: Val, lout: Val, bl_use: Val, trap_live: Val, call_use_m: Val, flag_m: Val, ft_fdead: Val) -> Val {
    xa_be_a64_peep_bwd_blk_fast(rev_insns, live, out, lout, (if out.is_none() { 5 } else { xa_be_a64_peep_mov_dist(out, 0) }), vec![bl_use, trap_live, call_use_m, flag_m, ft_fdead])
}

/// Rewrite every basic block in `rev-blks` using solved `lin-m` and concatenate blocks back into forward IR order.
pub fn xa_be_a64_peep_bwd_all(rev_blks: Val, lbl_m: Val, lin_m: Val, bl_use: Val, trap_live: Val, call_use_m: Val, flag_m: Val, acc: Val) -> Val {
    if rev_blks.is_none() {
        acc
    } else {
        let blk = head(rev_blks);
        let bid = nth(0, blk);
        let rins = nth(1, blk);
        let lout = xa_be_a64_peep_blk_live_out(nth(4, blk), nth(5, blk), nth(6, blk), al_wrap((bid + 1)), lbl_m, lin_m, trap_live, call_use_m);
        let ft_fdead = if (al_truthy(&(nth(6, blk))) && pairp(rins) && al_eq(head(head(rins)), sym("bcond"))) {
            xa_be_a64_peep_flags_dead_next_p(acc, flag_m, 16)
        } else {
            (!(al_truthy(&(nth(6, blk)))))
        };
        let bout = xa_be_a64_peep_bwd_blk(rins, lout, None, None, bl_use, trap_live, call_use_m, flag_m, ft_fdead);
        xa_be_a64_peep_bwd_all(tail(rev_blks), lbl_m, lin_m, bl_use, trap_live, call_use_m, flag_m, xa_append_fast(bout, acc))
    }
}

/// Mark entry block 0 plus any block with multiple leading labels or a non-local label as forbidden `sink-movz` targets.
// local
fn xa_be_a64_peep_sink_bad_lbls(ks: Val, lbl_m: Val, seen: Val, bad: Val) -> Val {
    if ks.is_none() {
        bad
    } else {
        let l = head(ks);
        let b = lbl_m.get(l);
        let bad1 = if (seen.contains_key(b) || (!al_truthy(&(xa_be_x64_peep_local_lbl_p(l))))) {
            map_put(bad, b, true)
        } else {
            bad
        };
        xa_be_a64_peep_sink_bad_lbls(tail(ks), lbl_m, map_put(seen, b, true), bad1)
    }
}

/// Count local branch references, mark fallthrough targets, and detect indirect `br` across `rev-blks` for `sink-movz`.
pub fn xa_be_a64_peep_sink_scan(rev_blks: Val, ref_cnt: Val, fall_m: Val, has_br: Val) -> Val {
    if rev_blks.is_none() {
        vec![ref_cnt, fall_m, has_br]
    } else {
        let blk = head(rev_blks);
        let bid = nth(0, blk);
        let rins = nth(1, blk);
        let succs = nth(4, blk);
        let ft_p = nth(6, blk);
        let br_p = if al_truthy(&(has_br)) {
            has_br
        } else {
            (pairp(rins) && al_eq(head(head(rins)), sym("br")))
        };
        let fm1 = (if al_truthy(&(ft_p)) { map_put(fall_m, al_wrap((bid + 1)), true) } else { fall_m });
        let rc1 = if pairp(succs) {
            {
                let l = head(succs);
                let c = ref_cnt.get(l);
                map_put(ref_cnt, l, (if c.is_none() { 1 } else { al_wrap((c + 1)) }))
            }
        } else {
            ref_cnt
        };
        xa_be_a64_peep_sink_scan(tail(rev_blks), rc1, fm1, br_p)
    }
}

/// Search up to `fuel` instructions before a conditional branch in reversed block `rem` for a dead-on-fallthrough
/// `(movz/movn d imm hw)` (`0 <= d <= 25`) safe to sink into unique target `tbid`; returns `(cons mov-ins new-rem)` or nil.
pub fn xa_be_a64_peep_sink_find(rem: Val, br_read: Val, ft_live: Val, tgt_live: Val, bl_use: Val, trap_live: Val, call_use_m: Val, fuel: Val, mids_touch: Val, skipped_rev: Val) -> Val {
    if (rem.is_none() || (fuel <= 0)) {
        None
    } else {
        let ins = head(rem);
        let op = head(ins);
        if (al_eq(op, sym("movz")) || al_eq(op, sym("movn"))) {
            let d = head(tail(ins));
            let dbit = xa_be_a64_peep_gbit(d);
            if ((d >= 0) &&
                (d <= 25) &&
                ((br_read & dbit) == 0) &&
                ((mids_touch & dbit) == 0) &&
                ((ft_live & dbit) == 0) &&
                (!((tgt_live & dbit) == 0))) {
                cons(ins, xa_rev_prepend(skipped_rev, tail(rem)))
            } else {
                None
            }
        } else if (al_truthy(&(xa_be_a64_peep_pure_cmp_p(op))) ||
            al_truthy(&(xa_be_a64_peep_pure_reg_mid_p(ins)))) {
            let ud = xa_be_a64_peep_live_ud(ins, bl_use, trap_live, call_use_m);
            let mt = (mids_touch | ((ud & 536870911) | (ud >> 29)));
            xa_be_a64_peep_sink_find(tail(rem), br_read, ft_live, tgt_live, bl_use, trap_live, call_use_m, al_wrap((fuel - 1)), mt, cons(ins, skipped_rev))
        } else {
            None
        }
    }
}

/// Splice `mov-ins` right after the single leading `(lbl ...)` of forward list `fwd`, returning reversed block instructions.
pub fn xa_be_a64_peep_splice_fwd(fwd: Val, mov_ins: Val, acc: Val) -> Val {
    if (pairp(fwd) && al_eq(head(head(fwd)), sym("lbl"))) {
        xa_rev_prepend(tail(fwd), cons(mov_ins, cons(head(fwd), acc)))
    } else {
        xa_rev_prepend(fwd, cons(mov_ins, acc))
    }
}

/// First pass of `sink-movz`: strip sinkable `movz`/`movn` from source blocks and collect `tbid -> mov-ins` in `splice-m`.
/// Refuses entry block 0, fallthrough targets, multi-label/non-local blocks (`fall-m`), and blocks with no fallthrough successor.
pub fn xa_be_a64_peep_sink_collect(rev_blks: Val, max_bid: Val, lbl_m: Val, lin_m: Val, ref_cnt: Val, fall_m: Val, bl_use: Val, trap_live: Val, call_use_m: Val, splice_m: Val, acc: Val) -> Val {
    if rev_blks.is_none() {
        cons(reverse(acc), splice_m)
    } else {
        let blk = head(rev_blks);
        let bid = nth(0, blk);
        let rins = nth(1, blk);
        let succs = nth(4, blk);
        let ft_p = nth(6, blk);
        let tgt = if (al_truthy(&(ft_p)) && (bid < max_bid) && pairp(succs) && tail(succs).is_none()) {
            head(succs)
        } else {
            None
        };
        let tbid = if (al_truthy(&(xa_be_x64_peep_local_lbl_p(tgt))) && (ref_cnt.get(tgt) == 1)) {
            lbl_m.get(tgt)
        } else {
            None
        };
        if ((!tbid.is_none()) &&
            (!(tbid == bid)) &&
            (!fall_m.contains_key(tbid)) &&
            (!splice_m.contains_key(tbid)) &&
            pairp(rins) &&
            pairp(tail(rins))) {
            let br = head(rins);
            let br_read = (xa_be_a64_peep_live_ud(br, bl_use, trap_live, call_use_m) & 536870911);
            let fl0 = xa_be_a64_peep_lin_ref(lin_m, al_wrap((bid + 1)));
            let tl0 = xa_be_a64_peep_lin_ref(lin_m, tbid);
            let hit = xa_be_a64_peep_sink_find(tail(rins), br_read, fl0, tl0, bl_use, trap_live, call_use_m, 3, 0, None);
            if hit.is_none() {
                xa_be_a64_peep_sink_collect(tail(rev_blks), max_bid, lbl_m, lin_m, ref_cnt, fall_m, bl_use, trap_live, call_use_m, splice_m, cons(blk, acc))
            } else {
                let nblk = vec![bid, cons(br, tail(hit)), nth(2, blk), nth(3, blk), succs, nth(5, blk), ft_p];
                xa_be_a64_peep_sink_collect(tail(rev_blks), max_bid, lbl_m, lin_m, ref_cnt, fall_m, bl_use, trap_live, call_use_m, map_put(splice_m, tbid, head(hit)), cons(nblk, acc))
            }
        } else {
            xa_be_a64_peep_sink_collect(tail(rev_blks), max_bid, lbl_m, lin_m, ref_cnt, fall_m, bl_use, trap_live, call_use_m, splice_m, cons(blk, acc))
        }
    }
}

/// Second pass of `sink-movz`: insert each sunk `movz`/`movn` at the entry of its unique target block.
pub fn xa_be_a64_peep_sink_apply(rev_blks: Val, splice_m: Val, acc: Val) -> Val {
    if rev_blks.is_none() {
        reverse(acc)
    } else {
        let blk = head(rev_blks);
        let bid = nth(0, blk);
        if splice_m.contains_key(bid) {
            let nrins = xa_be_a64_peep_splice_fwd(reverse(nth(1, blk)), splice_m.get(bid), None);
            let nblk = vec![bid, nrins, nth(2, blk), nth(3, blk), nth(4, blk), nth(5, blk), nth(6, blk)];
            xa_be_a64_peep_sink_apply(tail(rev_blks), splice_m, cons(nblk, acc))
        } else {
            xa_be_a64_peep_sink_apply(tail(rev_blks), splice_m, cons(blk, acc))
        }
    }
}

/// Sink dead-on-fallthrough `movz`/`movn` across `0..2` pure ops + conditional branch into single-label unique-pred targets.
pub fn xa_be_a64_peep_sink_movz(rev_blks: Val, lbl_m: Val, lin_m: Val, bl_use: Val, trap_live: Val, call_use_m: Val) -> Val {
    if rev_blks.is_none() {
        rev_blks
    } else {
        let max_bid = nth(0, head(rev_blks));
        let bad0 = xa_be_a64_peep_sink_bad_lbls(map_keys(lbl_m), lbl_m, HashMap::new(), map_put(HashMap::new(), 0, true));
        let sc = xa_be_a64_peep_sink_scan(rev_blks, HashMap::new(), bad0, None);
        if al_truthy(&(nth(2, sc))) {
            rev_blks
        } else {
            let col = xa_be_a64_peep_sink_collect(rev_blks, max_bid, lbl_m, lin_m, nth(0, sc), nth(1, sc), bl_use, trap_live, call_use_m, HashMap::new(), None);
            if (tail(col).len() == 0) {
                rev_blks
            } else {
                xa_be_a64_peep_sink_apply(head(col), tail(col), None)
            }
        }
    }
}

/// Global 29-bit fixnum liveness + backward DCE + cross-insn retargeting + dead-temp fusion + movz sinking pass.
/// Non-catch `bl`/`blr`/traps keep GC roots `x19..x22` and `x26..x28` live (`477630463`/`477626369`; `rt_gc_entry` scans them); catch adds `x23..x25`.
/// `raw-mv-p` keeps `x1..x7` live at every `(ret)` even when `(str-x 31 28 224)` ran earlier in the same block.
pub fn xa_be_a64_peep_dce_retarget_ex(ir: Val, flag_m: Val, call_use_m: Val, raw_mv_p: Val) -> Val {
    let sp0 = xa_be_a64_peep_split_blks_ex(
        ir,
        0,
        None,
        None,
        None,
        0,
        0,
        477630463,
        477626369,
        call_use_m,
        raw_mv_p,
        None,
        HashMap::new(),
        None
    );
    let ladr_p = nth(2, sp0);
    let bl_use = (if al_truthy(&(ladr_p)) { 536350719 } else { 477630463 });
    let trap_live = (if al_truthy(&(ladr_p)) { 536346625 } else { 477626369 });
    let sp = if al_truthy(&(ladr_p)) {
        xa_be_a64_peep_split_blks_ex(
            ir,
            0,
            None,
            None,
            None,
            0,
            0,
            536350719,
            536346625,
            call_use_m,
            raw_mv_p,
            None,
            HashMap::new(),
            None
        )
    } else {
        sp0
    };
    let rev_blks = nth(0, sp);
    let lbl_m = nth(1, sp);
    if rev_blks.is_none() {
        ir
    } else if (tail(rev_blks).is_none() && (nth(4, head(rev_blks))).is_none()) {
        xa_be_a64_peep_bwd_blk(nth(1, head(rev_blks)), nth(5, head(rev_blks)), None, None, bl_use, trap_live, call_use_m, flag_m, true)
    } else {
        let lin_m = xa_be_a64_peep_live_solve(rev_blks, lbl_m, HashMap::new(), trap_live, call_use_m, 8);
        let rblks1 = if al_truthy(&(ladr_p)) {
            rev_blks
        } else {
            xa_be_a64_peep_sink_movz(rev_blks, lbl_m, lin_m, bl_use, trap_live, call_use_m)
        };
        xa_be_a64_peep_bwd_all(rblks1, lbl_m, lin_m, bl_use, trap_live, call_use_m, flag_m, None)
    }
}

/// Fast pre-scan for `[x28+224]` MV-marker CFG pass: returns `(cons has-clr-p x28-escaped-p)`.
pub fn xa_be_a64_mv_prescan(xs: Val, has_clr: Val) -> Val {
    if xs.is_none() {
        cons(has_clr, None)
    } else {
        let ins = head(xs);
        let op = head(ins);
        if (al_eq(op, sym("str-x")) && (nth(1, ins) == 31) && (nth(2, ins) == 28) && (nth(3, ins) == 224)) {
            xa_be_a64_mv_prescan(tail(xs), true)
        } else if al_truthy(&({
            let __xar_case_k = op;
            if __xar_case_k == sym("mov-rr") || __xar_case_k == sym("add-i") || __xar_case_k == sym("sub-i") || __xar_case_k == sym("add-i12") || __xar_case_k == sym("sub-i12") || __xar_case_k == sym("adds-i") || __xar_case_k == sym("subs-i") || __xar_case_k == sym("adds-i12") || __xar_case_k == sym("subs-i12") {
                (nth(2, ins) == 28)
            } else if __xar_case_k == sym("add-r") || __xar_case_k == sym("sub-r") || __xar_case_k == sym("adds-r") || __xar_case_k == sym("subs-r") || __xar_case_k == sym("add-ext") || __xar_case_k == sym("sub-ext") || __xar_case_k == sym("add-r-lsl") || __xar_case_k == sym("add-r-lsr") || __xar_case_k == sym("add-r-asr") || __xar_case_k == sym("sub-r-lsl") || __xar_case_k == sym("sub-r-lsr") || __xar_case_k == sym("sub-r-asr") {
                ((nth(2, ins) == 28) || (nth(3, ins) == 28))
            } else if __xar_case_k == sym("str-x") || __xar_case_k == sym("stur-x") {
                ((nth(1, ins) == 28) && (!(nth(2, ins) == 29)))
            } else {
                None
            }
        })) {
            cons(None, true)
        } else {
            xa_be_a64_mv_prescan(tail(xs), has_clr)
        }
    }
}

/// Split IR into basic blocks `(bid fwd-insns succ-lbls ft-p term-kind)` + `(lbl-m . bad-in-m)` for MV-clear CFG analysis.
/// `term-kind`: `'normal`, `'ret`, `'ext-jmp`, `'brk`, `'br`.
pub fn xa_be_a64_mv_split(xs: Val, bid: Val, cur_rev: Val, cur_nonlbl: Val, lbl_m: Val, bad_m: Val, acc: Val) -> Val {
    if xs.is_none() {
        let acc1 = if cur_rev.is_none() {
            acc
        } else {
            cons(vec![bid, reverse(cur_rev), None, None, sym("ext-jmp")], acc)
        };
        vec![reverse(acc1), lbl_m, bad_m]
    } else {
        let ins = head(xs);
        let r1 = tail(xs);
        let op = head(ins);
        let __xar_case_k = op;
        if __xar_case_k == sym("lbl") {
            let l = nth(1, ins);
            let bm1 = (if (!al_truthy(&(xa_be_x64_peep_local_lbl_p(l)))) { map_put(bad_m, l, true) } else { bad_m });
            if al_truthy(&(cur_nonlbl)) {
                let nbid = al_wrap((bid + 1));
                xa_be_a64_mv_split(r1, nbid, vec![ins], None, map_put(lbl_m, l, nbid), bm1, cons(vec![bid, reverse(cur_rev), None, true, sym("normal")], acc))
            } else {
                xa_be_a64_mv_split(r1, bid, cons(ins, cur_rev), None, map_put(lbl_m, l, bid), bm1, acc)
            }
        } else if __xar_case_k == sym("b") || __xar_case_k == sym("b-far") {
            xa_be_a64_mv_split(r1, al_wrap((bid + 1)), None, None, lbl_m, bad_m, cons(vec![bid, reverse(cons(ins, cur_rev)), vec![nth(1, ins)], None, sym("normal")], acc))
        } else if __xar_case_k == sym("bcond") || __xar_case_k == sym("bcond-far") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbz-far") || __xar_case_k == sym("cbnz") || __xar_case_k == sym("cbnz-far") || __xar_case_k == sym("tbz") || __xar_case_k == sym("tbz-far") || __xar_case_k == sym("tbnz") || __xar_case_k == sym("tbnz-far") {
            let tgt = if (al_eq(op, sym("tbz")) ||
                    al_eq(op, sym("tbz-far")) ||
                    al_eq(op, sym("tbnz")) ||
                    al_eq(op, sym("tbnz-far"))) {
                nth(3, ins)
            } else {
                nth(2, ins)
            };
            xa_be_a64_mv_split(r1, al_wrap((bid + 1)), None, None, lbl_m, bad_m, cons(vec![bid, reverse(cons(ins, cur_rev)), vec![tgt], true, sym("normal")], acc))
        } else if __xar_case_k == sym("ret") {
            xa_be_a64_mv_split(r1, al_wrap((bid + 1)), None, None, lbl_m, bad_m, cons(vec![bid, reverse(cons(ins, cur_rev)), None, None, sym("ret")], acc))
        } else if __xar_case_k == sym("brk") {
            xa_be_a64_mv_split(r1, al_wrap((bid + 1)), None, None, lbl_m, bad_m, cons(vec![bid, reverse(cons(ins, cur_rev)), None, None, sym("brk")], acc))
        } else if __xar_case_k == sym("br") {
            xa_be_a64_mv_split(r1, al_wrap((bid + 1)), None, None, lbl_m, bad_m, cons(vec![bid, reverse(cons(ins, cur_rev)), None, None, sym("br")], acc))
        } else if __xar_case_k == sym("adr-lbl") || __xar_case_k == sym("adr-lbl-add") || __xar_case_k == sym("adr-ldr-x") {
            xa_be_a64_mv_split(r1, bid, cons(ins, cur_rev), true, lbl_m, map_put(bad_m, nth(2, ins), true), acc)
        } else if __xar_case_k == sym("adr-str-x") {
            xa_be_a64_mv_split(r1, bid, cons(ins, cur_rev), true, lbl_m, map_put(bad_m, nth(3, ins), true), acc)
        } else if __xar_case_k == sym("u64-lbl") || __xar_case_k == sym("addr") {
            xa_be_a64_mv_split(r1, bid, cons(ins, cur_rev), true, lbl_m, map_put(bad_m, nth(1, ins), true), acc)
        } else {
            xa_be_a64_mv_split(r1, bid, cons(ins, cur_rev), true, lbl_m, bad_m, acc)
        }
    }
}

/// Check whether `ins` is a non-frame store that conservatively clears forward `mvclr`.
pub fn xa_be_a64_mv_nonfp_store_p(ins: Val) -> Val {
    let op = head(ins);
    let __xar_case_k = op;
    if __xar_case_k == sym("str-x") || __xar_case_k == sym("stur-x") || __xar_case_k == sym("str-w") || __xar_case_k == sym("stur-w") || __xar_case_k == sym("str-h") || __xar_case_k == sym("stur-h") || __xar_case_k == sym("str-b") || __xar_case_k == sym("stur-b") || __xar_case_k == sym("str-d") || __xar_case_k == sym("stur-d") || __xar_case_k == sym("str-s") || __xar_case_k == sym("stur-s") || __xar_case_k == sym("str-q") || __xar_case_k == sym("stur-q") || __xar_case_k == sym("stlr-x") || __xar_case_k == sym("stlr-w") || __xar_case_k == sym("stlr-h") || __xar_case_k == sym("stlr-b") || __xar_case_k == sym("stlxr-x") || __xar_case_k == sym("stlxr-w") || __xar_case_k == sym("stlxr-h") || __xar_case_k == sym("stlxr-b") {
        (!(nth(2, ins) == 29))
    } else if __xar_case_k == sym("str-rx") || __xar_case_k == sym("str-rw") || __xar_case_k == sym("str-rh") || __xar_case_k == sym("str-rb") || __xar_case_k == sym("str-rd") || __xar_case_k == sym("str-rs") || __xar_case_k == sym("str-rq") || __xar_case_k == sym("adr-str-x") {
        true
    } else if __xar_case_k == sym("stp-off") || __xar_case_k == sym("stp-d-off") || __xar_case_k == sym("stp-q-off") {
        (!(nth(3, ins) == 29))
    } else {
        None
    }
}

/// Check whether any leading `(lbl ...)` of `fwd` is marked in `bad-m`.
pub fn xa_be_a64_mv_leading_bad_p(fwd: Val, bad_m: Val) -> Val {
    if (fwd.is_none() || (!(al_eq(head(head(fwd)), sym("lbl"))))) {
        None
    } else if bad_m.contains_key(nth(1, head(fwd))) {
        true
    } else {
        xa_be_a64_mv_leading_bad_p(tail(fwd), bad_m)
    }
}

/// Check whether all predecessors of `bid` currently have `out[pred] == t`.
pub fn xa_be_a64_mv_all_preds_t_p(ps: Val, out_m: Val) -> Val {
    if ps.is_none() {
        true
    } else if (!al_truthy(&(out_m.get(head(ps))))) {
        None
    } else {
        xa_be_a64_mv_all_preds_t_p(tail(ps), out_m)
    }
}

/// Initialize forward `mvclr` in/out maps optimistically (`t` for non-entry blocks with >=1 pred, else `nil`).
pub fn xa_be_a64_mv_fwd_init(sums: Val, preds_m: Val, bad_bids: Val, in_m: Val, out_m: Val) -> Val {
    if sums.is_none() {
        cons(in_m, out_m)
    } else {
        let s = head(sums);
        let bid = nth(0, s);
        let v_in = ((!bad_bids.contains_key(bid)) && pairp(preds_m.get(bid)));
        let v_out = (if al_truthy(&(v_in)) { nth(2, s) } else { nth(1, s) });
        xa_be_a64_mv_fwd_init(tail(sums), preds_m, bad_bids, map_put(in_m, bid, v_in), map_put(out_m, bid, v_out))
    }
}

/// One forward monotone sweep updating `in-m` and `out-m`, returning `(list changed-p in-m out-m)`.
pub fn xa_be_a64_mv_fwd_sweep(sums: Val, preds_m: Val, bad_bids: Val, in_m: Val, out_m: Val, chg: Val) -> Val {
    if sums.is_none() {
        vec![chg, in_m, out_m]
    } else {
        let s = head(sums);
        let bid = nth(0, s);
        let old_in = in_m.get(bid);
        let new_in = if (!bad_bids.contains_key(bid)) {
            if pairp(preds_m.get(bid)) {
                xa_be_a64_mv_all_preds_t_p(preds_m.get(bid), out_m)
            } else {
                None
            }
        } else {
            None
        };
        let new_out = (if al_truthy(&(new_in)) { nth(2, s) } else { nth(1, s) });
        let old_out = out_m.get(bid);
        if (al_eq(old_in, new_in) && al_eq(old_out, new_out)) {
            xa_be_a64_mv_fwd_sweep(tail(sums), preds_m, bad_bids, in_m, out_m, chg)
        } else {
            xa_be_a64_mv_fwd_sweep(tail(sums), preds_m, bad_bids, map_put(in_m, bid, new_in), map_put(out_m, bid, new_out), true)
        }
    }
}

/// Iterate forward `mvclr` fixpoint up to `iters` sweeps, falling back safely to all-nil on non-convergence.
pub fn xa_be_a64_mv_fwd_solve(sums: Val, preds_m: Val, bad_bids: Val, in_m: Val, out_m: Val, iters: Val) -> Val {
    if (iters <= 0) {
        HashMap::new()
    } else {
        let r = xa_be_a64_mv_fwd_sweep(sums, preds_m, bad_bids, in_m, out_m, None);
        if (!(al_truthy(&(nth(0, r))))) {
            nth(1, r)
        } else {
            xa_be_a64_mv_fwd_solve(sums, preds_m, bad_bids, nth(1, r), nth(2, r), al_wrap((iters - 1)))
        }
    }
}

/// Backward `[x28+224]` liveness transfer across one reversed instruction list; drops dead `(str-x 31 28 224)` when `rewrite-p`.
pub fn xa_be_a64_mv_bwd_blk(rev_insns: Val, live: Val, sv_m: Val, rewrite_p: Val, out: Val) -> Val {
    if rev_insns.is_none() {
        cons(live, out)
    } else {
        let ins = head(rev_insns);
        let op = head(ins);
        if (al_eq(op, sym("str-x")) && (nth(2, ins) == 28) && (nth(3, ins) == 224)) {
            let is_clr = (nth(1, ins) == 31);
            if (al_truthy(&(rewrite_p)) && al_truthy(&(is_clr)) && (!al_truthy(&(live)))) {
                xa_be_a64_mv_bwd_blk(tail(rev_insns), None, sv_m, rewrite_p, out)
            } else {
                xa_be_a64_mv_bwd_blk(tail(rev_insns), None, sv_m, rewrite_p, (if al_truthy(&(rewrite_p)) { cons(ins, out) } else { out }))
            }
        } else if (al_eq(op, sym("stur-x")) && (nth(2, ins) == 28) && (nth(3, ins) == 224)) {
            xa_be_a64_mv_bwd_blk(tail(rev_insns), None, sv_m, rewrite_p, (if al_truthy(&(rewrite_p)) { cons(ins, out) } else { out }))
        } else if ((al_eq(op, sym("ldr-x")) || al_eq(op, sym("ldur-x"))) &&
            (nth(2, ins) == 28) &&
            (nth(3, ins) == 224)) {
            xa_be_a64_mv_bwd_blk(tail(rev_insns), true, sv_m, rewrite_p, (if al_truthy(&(rewrite_p)) { cons(ins, out) } else { out }))
        } else if (al_eq(op, sym("ldp-off")) &&
            (nth(3, ins) == 28) &&
            ((nth(4, ins) == 28) || (nth(4, ins) == 27))) {
            xa_be_a64_mv_bwd_blk(tail(rev_insns), true, sv_m, rewrite_p, (if al_truthy(&(rewrite_p)) { cons(ins, out) } else { out }))
        } else if al_eq(op, sym("bl")) {
            let tgt = nth(1, ins);
            let nlive = (if al_truthy(&(xa_be_a64_peep_noreturn_trap_p(tgt))) { None } else { (if (al_truthy(&(xa_be_a64_peep_rt_sv_p(tgt))) ||
                ((!sv_m.is_none()) && (!(al_eq(sv_m, true))) && sv_m.contains_key(tgt))) { None } else { (if (stringp(tgt) && al_truthy(&(xa_be_a64_str_pfx_p(tgt, "xfn_")))) { live } else { true }) }) });
            xa_be_a64_mv_bwd_blk(tail(rev_insns), nlive, sv_m, rewrite_p, (if al_truthy(&(rewrite_p)) { cons(ins, out) } else { out }))
        } else if (al_eq(op, sym("blr")) || al_eq(op, sym("svc"))) {
            xa_be_a64_mv_bwd_blk(tail(rev_insns), true, sv_m, rewrite_p, (if al_truthy(&(rewrite_p)) { cons(ins, out) } else { out }))
        } else {
            xa_be_a64_mv_bwd_blk(tail(rev_insns), live, sv_m, rewrite_p, (if al_truthy(&(rewrite_p)) { cons(ins, out) } else { out }))
        }
    }
}

/// Read one block's 1-bit `[x28+224]` live-in boolean from either a dense `i64-vec` or sparse map.
// local
fn xa_be_a64_mv_lin_p(lin_tbl: Val, bid: Val) -> Val {
    if mapp(lin_tbl) {
        (!lin_tbl.get(bid).is_none())
    } else {
        ((bid >= 0) && ((bid < lin_tbl.len()) && (!(al_vec_ref(lin_tbl, bid) == 0))))
    }
}

/// Compute backward `[x28+224]` `live-out` for one block.
pub fn xa_be_a64_mv_bwd_lout(blk: Val, lbl_m: Val, lin_m: Val) -> Val {
    let tk = nth(4, blk);
    if al_eq(tk, sym("brk")) {
        None
    } else if (al_eq(tk, sym("ret")) || al_eq(tk, sym("ext-jmp")) || al_eq(tk, sym("br"))) {
        true
    } else {
        let ft_live = if al_truthy(&(nth(3, blk))) {
            xa_be_a64_mv_lin_p(lin_m, al_wrap((nth(0, blk) + 1)))
        } else {
            None
        };
        let succs = nth(2, blk);
        if succs.is_none() {
            ft_live
        } else {
            let tbid = lbl_m.get(head(succs));
            if (!tbid.is_none()) {
                (if al_truthy(&(ft_live)) { ft_live } else { xa_be_a64_mv_lin_p(lin_m, tbid) })
            } else if al_truthy(&(xa_be_a64_peep_noreturn_trap_p(head(succs)))) {
                ft_live
            } else {
                true
            }
        }
    }
}

/// Single-pass split for MV-clear CFG analysis storing reversed per-block instructions to avoid repeated `reverse`.
/// Each block is `(bid rev-insns succ-lbls ft-p term-kind)`.
// local
fn xa_be_a64_mv_split_rev(xs: Val, bid: Val, cur_rev: Val, cur_nonlbl: Val, lbl_m: Val, bad_m: Val, acc: Val) -> Val {
    if xs.is_none() {
        let acc1 = if cur_rev.is_none() {
            acc
        } else {
            cons(vec![bid, cur_rev, None, None, sym("ext-jmp")], acc)
        };
        vec![acc1, lbl_m, bad_m]
    } else {
        let ins = head(xs);
        let r1 = tail(xs);
        let op = head(ins);
        let __xar_case_k = op;
        if __xar_case_k == sym("lbl") {
            let l = head(tail(ins));
            let bm1 = (if (!al_truthy(&(xa_be_x64_peep_local_lbl_p(l)))) { map_put(bad_m, l, true) } else { bad_m });
            if al_truthy(&(cur_nonlbl)) {
                let nbid = al_wrap((bid + 1));
                xa_be_a64_mv_split_rev(r1, nbid, vec![ins], None, map_put(lbl_m, l, nbid), bm1, cons(vec![bid, cur_rev, None, true, sym("normal")], acc))
            } else {
                xa_be_a64_mv_split_rev(r1, bid, cons(ins, cur_rev), None, map_put(lbl_m, l, bid), bm1, acc)
            }
        } else if __xar_case_k == sym("b") || __xar_case_k == sym("b-far") {
            xa_be_a64_mv_split_rev(r1, al_wrap((bid + 1)), None, None, lbl_m, bad_m, cons(vec![bid, cons(ins, cur_rev), vec![head(tail(ins))], None, sym("normal")], acc))
        } else if __xar_case_k == sym("bcond") || __xar_case_k == sym("bcond-far") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbz-far") || __xar_case_k == sym("cbnz") || __xar_case_k == sym("cbnz-far") || __xar_case_k == sym("tbz") || __xar_case_k == sym("tbz-far") || __xar_case_k == sym("tbnz") || __xar_case_k == sym("tbnz-far") {
            let tgt = if (al_eq(op, sym("tbz")) ||
                    al_eq(op, sym("tbz-far")) ||
                    al_eq(op, sym("tbnz")) ||
                    al_eq(op, sym("tbnz-far"))) {
                nth(3, ins)
            } else {
                nth(2, ins)
            };
            xa_be_a64_mv_split_rev(r1, al_wrap((bid + 1)), None, None, lbl_m, bad_m, cons(vec![bid, cons(ins, cur_rev), vec![tgt], true, sym("normal")], acc))
        } else if __xar_case_k == sym("ret") {
            xa_be_a64_mv_split_rev(r1, al_wrap((bid + 1)), None, None, lbl_m, bad_m, cons(vec![bid, cons(ins, cur_rev), None, None, sym("ret")], acc))
        } else if __xar_case_k == sym("brk") {
            xa_be_a64_mv_split_rev(r1, al_wrap((bid + 1)), None, None, lbl_m, bad_m, cons(vec![bid, cons(ins, cur_rev), None, None, sym("brk")], acc))
        } else if __xar_case_k == sym("br") {
            xa_be_a64_mv_split_rev(r1, al_wrap((bid + 1)), None, None, lbl_m, bad_m, cons(vec![bid, cons(ins, cur_rev), None, None, sym("br")], acc))
        } else if __xar_case_k == sym("adr-lbl") || __xar_case_k == sym("adr-lbl-add") || __xar_case_k == sym("adr-ldr-x") {
            xa_be_a64_mv_split_rev(r1, bid, cons(ins, cur_rev), true, lbl_m, map_put(bad_m, nth(2, ins), true), acc)
        } else if __xar_case_k == sym("adr-str-x") {
            xa_be_a64_mv_split_rev(r1, bid, cons(ins, cur_rev), true, lbl_m, map_put(bad_m, nth(3, ins), true), acc)
        } else if __xar_case_k == sym("u64-lbl") || __xar_case_k == sym("addr") {
            xa_be_a64_mv_split_rev(r1, bid, cons(ins, cur_rev), true, lbl_m, map_put(bad_m, head(tail(ins)), true), acc)
        } else {
            xa_be_a64_mv_split_rev(r1, bid, cons(ins, cur_rev), true, lbl_m, bad_m, acc)
        }
    }
}

/// Check whether any leading `(lbl ...)` of reversed block `rev-insns` (at the tail of `rev-insns`) is in `bad-m`.
/// Walk `rev-insns` once from end to start, recording the last-seen label badness and the first non-id forward effect:
/// returns `(list has-bad-lbl fwd-eff has-clr-p)` where `fwd-eff` is `'t`, `'nil`, or `'id`.
// local
fn xa_be_a64_mv_rev_summary(rins: Val, bad_m: Val, sv_m: Val, eff: Val, has_clr: Val) -> Val {
    if rins.is_none() {
        vec![None, eff, has_clr]
    } else {
        let ins = head(rins);
        let op = head(ins);
        if al_eq(op, sym("lbl")) {
            if bad_m.contains_key(head(tail(ins))) {
                vec![true, eff, has_clr]
            } else {
                xa_be_a64_mv_rev_summary(tail(rins), bad_m, sv_m, eff, has_clr)
            }
        } else if (al_eq(op, sym("str-x")) &&
            (head(tail(ins)) == 31) &&
            (nth(2, ins) == 28) &&
            (nth(3, ins) == 224)) {
            xa_be_a64_mv_rev_summary(tail(rins), bad_m, sv_m, (if al_eq(eff, sym("id")) { true } else { eff }), true)
        } else if (!(al_eq(eff, sym("id")))) {
            xa_be_a64_mv_rev_summary(tail(rins), bad_m, sv_m, eff, has_clr)
        } else if al_eq(op, sym("bl")) {
            let tgt = head(tail(ins));
            let ne = if (al_truthy(&(xa_be_a64_peep_rt_sv_p(tgt))) ||
                    ((!sv_m.is_none()) && (!(al_eq(sv_m, true))) && sv_m.contains_key(tgt))) {
                true
            } else {
                None
            };
            xa_be_a64_mv_rev_summary(tail(rins), bad_m, sv_m, ne, has_clr)
        } else if (al_eq(op, sym("blr")) ||
            al_eq(op, sym("svc")) ||
            al_truthy(&(xa_be_a64_mv_nonfp_store_p(ins)))) {
            xa_be_a64_mv_rev_summary(tail(rins), bad_m, sv_m, None, has_clr)
        } else {
            xa_be_a64_mv_rev_summary(tail(rins), bad_m, sv_m, eff, has_clr)
        }
    }
}

/// Forward MV-marker rewrite returning reversed block instructions directly (avoids double `reverse`).
// local
fn xa_be_a64_mv_fwd_blk_rev(insns: Val, mv: Val, sv_m: Val, acc: Val) -> Val {
    if insns.is_none() {
        acc
    } else {
        let ins = head(insns);
        let op = head(ins);
        if (al_eq(op, sym("str-x")) &&
            (head(tail(ins)) == 31) &&
            (nth(2, ins) == 28) &&
            (nth(3, ins) == 224)) {
            if al_truthy(&(mv)) {
                xa_be_a64_mv_fwd_blk_rev(tail(insns), true, sv_m, acc)
            } else {
                xa_be_a64_mv_fwd_blk_rev(tail(insns), true, sv_m, cons(ins, acc))
            }
        } else if al_eq(op, sym("bl")) {
            let tgt = head(tail(ins));
            let mv1 = al_or(
                xa_be_a64_peep_rt_sv_p(tgt),
                || ((!sv_m.is_none()) && ((!(al_eq(sv_m, true))) && sv_m.contains_key(tgt)))
            );
            xa_be_a64_mv_fwd_blk_rev(tail(insns), mv1, sv_m, cons(ins, acc))
        } else if (al_eq(op, sym("blr")) ||
            al_eq(op, sym("svc")) ||
            al_truthy(&(xa_be_a64_mv_nonfp_store_p(ins)))) {
            xa_be_a64_mv_fwd_blk_rev(tail(insns), None, sv_m, cons(ins, acc))
        } else {
            xa_be_a64_mv_fwd_blk_rev(tail(insns), mv, sv_m, cons(ins, acc))
        }
    }
}

/// Build forward summaries, predecessor map, conservative `bad-bids`, and `has-clr` block set in one pass over `rev-blks`.
// local
fn xa_be_a64_mv_fwd_prep(rev_blks: Val, lbl_m: Val, bad_m: Val, sv_m: Val, preds_m: Val, bad_bids: Val, clr_m: Val, sums: Val) -> Val {
    if rev_blks.is_none() {
        vec![preds_m, bad_bids, sums, clr_m]
    } else {
        let blk = head(rev_blks);
        let bid = nth(0, blk);
        let rins = nth(1, blk);
        let succs = nth(2, blk);
        let ft_p = nth(3, blk);
        let sum_2 = xa_be_a64_mv_rev_summary(rins, bad_m, sv_m, sym("id"), None);
        let bad_lbl_p = nth(0, sum_2);
        let eff = nth(1, sum_2);
        let has_clr = nth(2, sum_2);
        let r0 = al_eq(eff, true);
        let r1 = (!(al_eq(eff, None)));
        let bb1 = (if ((bid == 0) || al_truthy(&(bad_lbl_p))) { map_put(bad_bids, bid, true) } else { bad_bids });
        let cm1 = (if al_truthy(&(has_clr)) { map_put(clr_m, bid, true) } else { clr_m });
        let pm1 = if al_truthy(&(ft_p)) {
            {
                let nb = al_wrap((bid + 1));
                map_put(preds_m, nb, cons(bid, preds_m.get(nb)))
            }
        } else {
            preds_m
        };
        let pm2 = if pairp(succs) {
            {
                let tbid = lbl_m.get(head(succs));
                if tbid.is_none() {
                    pm1
                } else {
                    map_put(pm1, tbid, cons(bid, pm1.get(tbid)))
                }
            }
        } else {
            pm1
        };
        xa_be_a64_mv_fwd_prep(tail(rev_blks), lbl_m, bad_m, sv_m, pm2, bb1, cm1, cons(vec![bid, r0, r1], sums))
    }
}

/// Rewrite `rev-blks` forward only on blocks present in `clr-m` (containing `(str-x 31 28 224)`), keeping reversed insns.
// local
fn xa_be_a64_mv_fwd_rewrite_rev(rev_blks: Val, in_m: Val, clr_m: Val, sv_m: Val, acc: Val) -> Val {
    if rev_blks.is_none() {
        reverse(acc)
    } else {
        let blk = head(rev_blks);
        let bid = nth(0, blk);
        if (!clr_m.contains_key(bid)) {
            xa_be_a64_mv_fwd_rewrite_rev(tail(rev_blks), in_m, clr_m, sv_m, cons(blk, acc))
        } else {
            let nrins = xa_be_a64_mv_fwd_blk_rev(reverse(nth(1, blk)), (!in_m.get(bid).is_none()), sv_m, None);
            let nblk = vec![bid, nrins, nth(2, blk), nth(3, blk), nth(4, blk)];
            xa_be_a64_mv_fwd_rewrite_rev(tail(rev_blks), in_m, clr_m, sv_m, cons(nblk, acc))
        }
    }
}

/// Summarize one reversed block's backward `[x28+224]` liveness transfer as `'live`, `'dead`, or `'pass`.
// local
fn xa_be_a64_mv_bwd_blk_eff(rev_insns: Val, st: Val, sv_m: Val) -> Val {
    if rev_insns.is_none() {
        st
    } else {
        let ins = head(rev_insns);
        let op = head(ins);
        if (al_eq(op, sym("str-x")) && (nth(2, ins) == 28) && (nth(3, ins) == 224)) {
            xa_be_a64_mv_bwd_blk_eff(tail(rev_insns), sym("dead"), sv_m)
        } else if (al_eq(op, sym("stur-x")) && (nth(2, ins) == 28) && (nth(3, ins) == 224)) {
            xa_be_a64_mv_bwd_blk_eff(tail(rev_insns), sym("dead"), sv_m)
        } else if ((al_eq(op, sym("ldr-x")) || al_eq(op, sym("ldur-x"))) &&
            (nth(2, ins) == 28) &&
            (nth(3, ins) == 224)) {
            xa_be_a64_mv_bwd_blk_eff(tail(rev_insns), sym("live"), sv_m)
        } else if (al_eq(op, sym("ldp-off")) &&
            (nth(3, ins) == 28) &&
            ((nth(4, ins) == 28) || (nth(4, ins) == 27))) {
            xa_be_a64_mv_bwd_blk_eff(tail(rev_insns), sym("live"), sv_m)
        } else if al_eq(op, sym("bl")) {
            let tgt = head(tail(ins));
            let nst = (if al_truthy(&(xa_be_a64_peep_noreturn_trap_p(tgt))) { sym("dead") } else { (if (al_truthy(&(xa_be_a64_peep_rt_sv_p(tgt))) ||
                ((!sv_m.is_none()) && (!(al_eq(sv_m, true))) && sv_m.contains_key(tgt))) { sym("dead") } else { (if (stringp(tgt) && al_truthy(&(xa_be_a64_str_pfx_p(tgt, "xfn_")))) { st } else { sym("live") }) }) });
            xa_be_a64_mv_bwd_blk_eff(tail(rev_insns), nst, sv_m)
        } else if (al_eq(op, sym("blr")) || al_eq(op, sym("svc"))) {
            xa_be_a64_mv_bwd_blk_eff(tail(rev_insns), sym("live"), sv_m)
        } else {
            xa_be_a64_mv_bwd_blk_eff(tail(rev_insns), st, sv_m)
        }
    }
}

/// Precompute backward liveness summaries `(bid eff ft-bid tgt-bid const-lout)` once per block before fixpoint sweeps.
// local
fn xa_be_a64_mv_bwd_prep(rev_blks: Val, lbl_m: Val, sv_m: Val, acc: Val) -> Val {
    if rev_blks.is_none() {
        reverse(acc)
    } else {
        let blk = head(rev_blks);
        let bid = nth(0, blk);
        let eff = xa_be_a64_mv_bwd_blk_eff(nth(1, blk), sym("pass"), sv_m);
        let tk = nth(4, blk);
        let ft_bid = (if (al_eq(tk, sym("normal")) && al_truthy(&(nth(3, blk)))) { al_wrap((bid + 1)) } else { -1 });
        let succs = nth(2, blk);
        let tbid0 = (if (al_eq(tk, sym("normal")) && pairp(succs)) { lbl_m.get(head(succs)) } else { None });
        let tgt_bid = (if tbid0.is_none() { -1 } else { tbid0 });
        let const_lout = (if al_eq(tk, sym("brk")) { None } else { (if (al_eq(tk, sym("ret")) || al_eq(tk, sym("ext-jmp")) || al_eq(tk, sym("br"))) { true } else { (if (pairp(succs) &&
            tbid0.is_none() &&
            (!al_truthy(&(xa_be_a64_peep_noreturn_trap_p(head(succs)))))) { true } else { None }) }) });
        xa_be_a64_mv_bwd_prep(tail(rev_blks), lbl_m, sv_m, cons(vec![bid, eff, ft_bid, tgt_bid, const_lout], acc))
    }
}

/// One backward sweep over precomputed block summaries without rescanning or reversing block instructions.
// local
fn xa_be_a64_mv_bwd_sweep_sum(bsums: Val, lin_m: Val, chg: Val) -> Val {
    if bsums.is_none() {
        cons(chg, lin_m)
    } else {
        let bs = head(bsums);
        let bid = nth(0, bs);
        let eff = nth(1, bs);
        let nlin = (if al_eq(eff, sym("live")) { true } else { (if al_eq(eff, sym("dead")) { None } else { (if al_truthy(&(nth(4, bs))) { true } else { {
            let fb = nth(2, bs);
            let tb = nth(3, bs);
            (((fb >= 0) && (!lin_m.get(fb).is_none())) || ((tb >= 0) && (!lin_m.get(tb).is_none())))
        } }) }) });
        let old = (!lin_m.get(bid).is_none());
        if al_eq(old, nlin) {
            xa_be_a64_mv_bwd_sweep_sum(tail(bsums), lin_m, chg)
        } else {
            xa_be_a64_mv_bwd_sweep_sum(tail(bsums), map_put(lin_m, bid, nlin), true)
        }
    }
}

/// Single tail-recursive dense backward `[x28+224]` liveness solver updating `!i64-vec` `lv` in place.
// local
// !unique: lv: !i64-vec
fn xa_be_a64_mv_bwd_dense(cur: Val, bsums: Val, lv: Vec<i64>, nb: Val, iters: Val, chg: Val) -> Val {
    if cur.is_none() {
        if (!al_truthy(&(chg))) {
            lv
        } else if (iters <= 1) {
            None
        } else {
            xa_be_a64_mv_bwd_dense(bsums, bsums, lv, nb, al_wrap((iters - 1)), None)
        }
    } else {
        let bs = head(cur);
        let bid = nth(0, bs);
        let eff = nth(1, bs);
        let nval = (if al_eq(eff, sym("live")) { 1 } else { (if al_eq(eff, sym("dead")) { 0 } else { (if al_truthy(&(nth(4, bs))) { 1 } else { {
            let fb = nth(2, bs);
            let tb = nth(3, bs);
            if (((fb >= 0) && (fb < nb) && (!(al_vec_ref(lv, fb) == 0))) ||
                ((tb >= 0) && (tb < nb) && (!(al_vec_ref(lv, tb) == 0)))) {
                1
            } else {
                0
            }
        } }) }) });
        let old = al_vec_ref(lv, bid);
        if (old == nval) {
            xa_be_a64_mv_bwd_dense(tail(cur), bsums, lv, nb, iters, chg)
        } else {
            xa_be_a64_mv_bwd_dense(tail(cur), bsums, i64_vec_set(lv, bid, nval), nb, iters, true)
        }
    }
}

/// Solve backward `[x28+224]` liveness fixpoint over precomputed summaries (dense `!i64-vec` for `<= 256` blocks).
// local
fn xa_be_a64_mv_bwd_solve_sum(bsums: Val, lin_m: Val, iters: Val) -> Val {
    let nb = (if bsums.is_none() { 0 } else { al_wrap((head(head(bsums)) + 1)) });
    if (iters <= 0) {
        None
    } else if ((nb > 0) && (nb <= 256) && (lin_m.len() == 0)) {
        xa_be_a64_mv_bwd_dense(bsums, bsums, vec![0; (nb) as usize], nb, iters, None)
    } else {
        let r = xa_be_a64_mv_bwd_sweep_sum(bsums, lin_m, None);
        if (!al_truthy(&(head(r)))) {
            tail(r)
        } else {
            xa_be_a64_mv_bwd_solve_sum(bsums, tail(r), al_wrap((iters - 1)))
        }
    }
}

/// Rewrite all reversed blocks backward dropping dead `(str-x 31 28 224)` directly onto forward accumulator `acc`.
// local
fn xa_be_a64_mv_bwd_emit_rev(rev_blks: Val, lbl_m: Val, lin_m: Val, sv_m: Val, acc: Val) -> Val {
    if rev_blks.is_none() {
        acc
    } else {
        let blk = head(rev_blks);
        let lout = xa_be_a64_mv_bwd_lout(blk, lbl_m, lin_m);
        let res = xa_be_a64_mv_bwd_blk(nth(1, blk), lout, sv_m, true, acc);
        xa_be_a64_mv_bwd_emit_rev(tail(rev_blks), lbl_m, lin_m, sv_m, tail(res))
    }
}

/// Flatten reversed blocks (each holding reversed instructions) directly onto forward accumulator `acc`.
// local
fn xa_be_a64_mv_flatten_rev(rev_blks: Val, acc: Val) -> Val {
    if rev_blks.is_none() {
        acc
    } else {
        xa_be_a64_mv_flatten_rev(tail(rev_blks), xa_rev_prepend(nth(1, head(rev_blks)), acc))
    }
}

/// Forward + backward CFG elimination of redundant and dead `[x28+224]` MV-marker clears (`str xzr, [x28, #224]`).
pub fn xa_be_a64_peep_mvclr_opt(ir: Val, sv_m: Val) -> Val {
    let ps = xa_be_a64_mv_prescan(ir, None);
    if ((!al_truthy(&(head(ps)))) || al_truthy(&(tail(ps)))) {
        ir
    } else {
        let sp = xa_be_a64_mv_split_rev(ir, 0, None, None, HashMap::new(), HashMap::new(), None);
        let rev_blks = nth(0, sp);
        let lbl_m = nth(1, sp);
        let bad_m = nth(2, sp);
        if rev_blks.is_none() {
            ir
        } else {
            let fp = xa_be_a64_mv_fwd_prep(rev_blks, lbl_m, bad_m, sv_m, HashMap::new(), HashMap::new(), HashMap::new(), None);
            let preds_m = nth(0, fp);
            let bad_bids = nth(1, fp);
            let sums = nth(2, fp);
            let clr_m = nth(3, fp);
            let fi = xa_be_a64_mv_fwd_init(sums, preds_m, bad_bids, HashMap::new(), HashMap::new());
            let fin_m = xa_be_a64_mv_fwd_solve(sums, preds_m, bad_bids, head(fi), tail(fi), 10);
            let rev_blks1 = xa_be_a64_mv_fwd_rewrite_rev(rev_blks, fin_m, clr_m, sv_m, None);
            let bsums = xa_be_a64_mv_bwd_prep(rev_blks1, lbl_m, sv_m, None);
            let lin_m = xa_be_a64_mv_bwd_solve_sum(bsums, HashMap::new(), 10);
            if lin_m.is_none() {
                xa_be_a64_mv_flatten_rev(rev_blks1, None)
            } else {
                xa_be_a64_mv_bwd_emit_rev(rev_blks1, lbl_m, lin_m, sv_m, None)
            }
        }
    }
}

/// Recognize a short, side-effect-free loop test followed by the fallthrough body label.
pub fn xa_be_a64_peep_loop_test(xs: Val, fuel: Val, rev_test: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        let ins = head(xs);
        let rest = tail(xs);
        let exit_lbl = xa_be_a64_peep_br_tgt(ins);
        if (al_truthy(&(xa_be_x64_peep_local_lbl_p(exit_lbl))) &&
            pairp(rest) &&
            al_eq(head(head(rest)), sym("lbl")) &&
            al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, head(rest))))) &&
            (!(al_truthy(&(xa_be_a64_peep_leading_lbl_p(rest, exit_lbl)))))) {
            let back = xa_be_a64_peep_invert_br(ins, nth(1, head(rest)));
            if back.is_none() {
                None
            } else {
                vec![rev_test, back, exit_lbl, rest]
            }
        } else if ((fuel > 0) && al_truthy(&(xa_be_a64_peep_pure_cmp_p(head(ins))))) {
            xa_be_a64_peep_loop_test(rest, al_wrap((fuel - 1)), cons(ins, rev_test))
        } else {
            None
        }
    }
}

/// Find a nearby backedge to the test whose new fallthrough is the original exit.
pub fn xa_be_a64_peep_loop_latch(xs: Val, hdr: Val, exit_lbl: Val, fuel: Val, rev_body: Val) -> Val {
    if (xs.is_none() || (fuel <= 0)) {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        let rest = tail(xs);
        if (al_eq(op, sym("b")) &&
            (nth(1, ins) == hdr) &&
            al_truthy(&(xa_be_a64_peep_leading_lbl_p(rest, exit_lbl)))) {
            cons(rev_body, rest)
        } else if (al_eq(op, sym("align8")) ||
            al_eq(op, sym("align16")) ||
            al_eq(op, sym("align32")) ||
            al_eq(op, sym("zeros")) ||
            al_eq(op, sym("u64-lbl")) ||
            al_eq(op, sym("addr")) ||
            al_eq(op, sym("u32")) ||
            al_eq(op, sym("u64")) ||
            (al_eq(op, sym("lbl")) && (!(al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, ins)))))))) {
            None
        } else {
            xa_be_a64_peep_loop_latch(rest, hdr, exit_lbl, al_wrap((fuel - 1)), cons(ins, rev_body))
        }
    }
}

/// Zero-alloc prescan checking whether `xs` contains any rotatable loop header before copying.
// local
fn xa_be_a64_peep_has_rot_loop_p(xs: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        let ins = head(xs);
        let rest = tail(xs);
        if (al_eq(head(ins), sym("lbl")) &&
            al_truthy(&({
                let hdr = head(tail(ins));
                if al_truthy(&(xa_be_x64_peep_local_lbl_p(hdr))) {
                    {
                        let test = xa_be_a64_peep_loop_test(rest, 2, None);
                        (
                            (!test.is_none()) &&
                            (
                                (!(hdr == nth(2, test))) &&
                                (!((xa_be_a64_peep_loop_latch(nth(3, test), hdr, nth(2, test), 96, None)).is_none()))
                            )
                        )
                    }
                } else {
                    None
                }
            }))) {
            true
        } else {
            xa_be_a64_peep_has_rot_loop_p(rest)
        }
    }
}

/// Rewrite loop headers to their latches after confirming at least one loop qualifies.
// local
fn xa_be_a64_peep_rotate_loops_go(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let rest = tail(xs);
        let hdr = (if al_eq(head(ins), sym("lbl")) { head(tail(ins)) } else { None });
        let test = if al_truthy(&(xa_be_x64_peep_local_lbl_p(hdr))) {
            xa_be_a64_peep_loop_test(rest, 2, None)
        } else {
            None
        };
        let exit_lbl = (if test.is_none() { None } else { nth(2, test) });
        let latch = if (test.is_none() || (hdr == exit_lbl)) {
            None
        } else {
            xa_be_a64_peep_loop_latch(nth(3, test), hdr, exit_lbl, 96, None)
        };
        if latch.is_none() {
            xa_be_a64_peep_rotate_loops_go(rest, cons(ins, acc))
        } else {
            let prev = (if acc.is_none() { None } else { head(head(acc)) });
            let entry = if al_truthy(&({
                    let __xar_case_k = prev;
                    if __xar_case_k == sym("b") || __xar_case_k == sym("b-far") || __xar_case_k == sym("br") || __xar_case_k == sym("ret") || __xar_case_k == sym("brk") {
                        true
                    } else {
                        None
                    }
                })) {
                acc
            } else {
                cons(vec![sym("b"), hdr], acc)
            };
            let body = xa_append_fast(head(latch), entry);
            let end = cons(nth(1, test), xa_append_fast(nth(0, test), cons(ins, body)));
            xa_be_a64_peep_rotate_loops_go(tail(latch), end)
        }
    }
}

/// Move the header to its latch: initial entry jumps to the same test, while a body iteration falls into it.
/// The loop's taken edge still tests the same values; no instruction, frame transition or safepoint is duplicated.
pub fn xa_be_a64_peep_rotate_loops(xs: Val, acc: Val) -> Val {
    if (acc.is_none() && (!al_truthy(&(xa_be_a64_peep_has_rot_loop_p(xs))))) {
        xs
    } else {
        xa_be_a64_peep_rotate_loops_go(xs, acc)
    }
}

/// Traverse dense blocks with a visited bitmap; the unknown destination of an indirect branch is handled by the caller.
// local
// !unique: bits: !i64-vec
fn xa_be_a64_peep_reach_bits(wl: Val, blk_v: Val, nb: Val, lbl_m: Val, bits: Vec<i64>, nseen: Val) -> Val {
    if wl.is_none() {
        cons(nseen, bits)
    } else {
        let bid = head(wl);
        let rem = tail(wl);
        let word = (bid >> 5);
        let mask = al_wrap((1 << ((bid & 31) & 63)));
        if ((bid >= nb) || (!((al_vec_ref(bits, word) & mask) == 0))) {
            xa_be_a64_peep_reach_bits(rem, blk_v, nb, lbl_m, bits, nseen)
        } else {
            let blk = al_vec_ref(blk_v, bid);
            let succs = nth(2, blk);
            let w1 = (if al_truthy(&(nth(3, blk))) { cons(al_wrap((bid + 1)), rem) } else { rem });
            let tbid = (if succs.is_none() { None } else { lbl_m.get(head(succs)) });
            let w2 = (if tbid.is_none() { w1 } else { cons(tbid, w1) });
            xa_be_a64_peep_reach_bits(w2, blk_v, nb, lbl_m, i64_vec_set(bits, word, (al_vec_ref(bits, word) | mask)), al_wrap((nseen + 1)))
        }
    }
}

/// Collect roots (entry, public labels, address-taken labels) or bail out on an indirect branch.
// local
fn xa_be_a64_peep_dead_roots(blks: Val, bad_m: Val, roots: Val) -> Val {
    if blks.is_none() {
        roots
    } else if al_eq(nth(4, head(blks)), sym("br")) {
        None
    } else {
        let blk = head(blks);
        let bid = nth(0, blk);
        let root_p = (if (bid == 0) { true } else { xa_be_a64_mv_leading_bad_p(nth(1, blk), bad_m) });
        xa_be_a64_peep_dead_roots(tail(blks), bad_m, (if al_truthy(&(root_p)) { cons(bid, roots) } else { roots }))
    }
}

/// Reassemble only marked blocks, preserving their original instruction order.
// local
fn xa_be_a64_peep_emit_reach(blks: Val, bits: Val, acc: Val) -> Val {
    if blks.is_none() {
        acc
    } else {
        let blk = head(blks);
        let bid = head(blk);
        let live = (al_vec_ref(bits, (bid >> 5)) & al_wrap((1 << ((bid & 31) & 63))));
        xa_be_a64_peep_emit_reach(tail(blks), bits, (if (live == 0) { acc } else { xa_append_fast(nth(1, blk), acc) }))
    }
}

/// Single-pass inductive reachability proof: if every block after an unconditional terminator starts with a
/// non-local label or a label already targeted by an earlier (hence reachable) block, all blocks are reachable.
/// `after-st`: `nil` (normal), `'term` (after unconditional terminator), `'lbl-bad` (unreferenced local lbl after term), `'lbl-ok`.
// local
fn xa_be_a64_ddb_all_reach_p(xs: Val, after_st: Val, fwd_refs: Val) -> Val {
    if xs.is_none() {
        (!(al_eq(after_st, sym("lbl-bad"))))
    } else {
        let ins = head(xs);
        let rest = tail(xs);
        let op = head(ins);
        let __xar_case_k = op;
        if __xar_case_k == sym("lbl") {
            let l = head(tail(ins));
            let nst = (if after_st.is_none() { None } else { (if al_eq(after_st, sym("lbl-ok")) { sym("lbl-ok") } else { (if ((!al_truthy(&(xa_be_x64_peep_local_lbl_p(l)))) || fwd_refs.contains_key(l)) { sym("lbl-ok") } else { sym("lbl-bad") }) }) });
            xa_be_a64_ddb_all_reach_p(rest, nst, fwd_refs)
        } else if __xar_case_k == sym("br") {
            true
        } else if __xar_case_k == sym("b") || __xar_case_k == sym("b-far") {
            if (al_eq(after_st, sym("term")) || al_eq(after_st, sym("lbl-bad"))) {
                None
            } else {
                let l = head(tail(ins));
                xa_be_a64_ddb_all_reach_p(rest, sym("term"), (if fwd_refs.contains_key(l) { fwd_refs } else { map_put(fwd_refs, l, true) }))
            }
        } else if __xar_case_k == sym("ret") || __xar_case_k == sym("brk") {
            if (al_eq(after_st, sym("term")) || al_eq(after_st, sym("lbl-bad"))) {
                None
            } else {
                xa_be_a64_ddb_all_reach_p(rest, sym("term"), fwd_refs)
            }
        } else if __xar_case_k == sym("bcond") || __xar_case_k == sym("bcond-far") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbz-far") || __xar_case_k == sym("cbnz") || __xar_case_k == sym("cbnz-far") || __xar_case_k == sym("adr-lbl") || __xar_case_k == sym("adr-lbl-add") || __xar_case_k == sym("adr-ldr-x") {
            if (al_eq(after_st, sym("term")) || al_eq(after_st, sym("lbl-bad"))) {
                None
            } else {
                let l = nth(2, ins);
                xa_be_a64_ddb_all_reach_p(rest, None, (if fwd_refs.contains_key(l) { fwd_refs } else { map_put(fwd_refs, l, true) }))
            }
        } else if __xar_case_k == sym("tbz") || __xar_case_k == sym("tbz-far") || __xar_case_k == sym("tbnz") || __xar_case_k == sym("tbnz-far") || __xar_case_k == sym("adr-str-x") {
            if (al_eq(after_st, sym("term")) || al_eq(after_st, sym("lbl-bad"))) {
                None
            } else {
                let l = nth(3, ins);
                xa_be_a64_ddb_all_reach_p(rest, None, (if fwd_refs.contains_key(l) { fwd_refs } else { map_put(fwd_refs, l, true) }))
            }
        } else if __xar_case_k == sym("u64-lbl") || __xar_case_k == sym("addr") {
            if (al_eq(after_st, sym("term")) || al_eq(after_st, sym("lbl-bad"))) {
                None
            } else {
                let l = head(tail(ins));
                xa_be_a64_ddb_all_reach_p(rest, None, (if fwd_refs.contains_key(l) { fwd_refs } else { map_put(fwd_refs, l, true) }))
            }
        } else {
            if (al_eq(after_st, sym("term")) || al_eq(after_st, sym("lbl-bad"))) {
                None
            } else {
                xa_be_a64_ddb_all_reach_p(rest, None, fwd_refs)
            }
        }
    }
}

/// Strip blocks made unreachable by static branch folding (preserving entry, non-local/address-taken targets, and `br` functions).
pub fn xa_be_a64_peep_strip_dead_blks(ir: Val) -> Val {
    if (ir.is_none() || al_truthy(&(xa_be_a64_ddb_all_reach_p(ir, None, HashMap::new())))) {
        ir
    } else {
        let sp = xa_be_a64_mv_split(ir, 0, None, None, HashMap::new(), HashMap::new(), None);
        let blks = nth(0, sp);
        let lbl_m = nth(1, sp);
        let bad_m = nth(2, sp);
        if (blks.is_none() || tail(blks).is_none()) {
            ir
        } else {
            let roots = xa_be_a64_peep_dead_roots(blks, bad_m, None);
            if roots.is_none() {
                ir
            } else {
                let blk_v = xa_air_list_to_vec(blks);
                let nb = blk_v.len();
                let live = xa_be_a64_peep_reach_bits(roots, blk_v, nb, lbl_m, vec![0; ((al_wrap((nb + 31)) >> 5)) as usize], 0);
                if (head(live) == nb) {
                    ir
                } else {
                    xa_be_a64_peep_emit_reach(reverse(blks), tail(live), None)
                }
            }
        }
    }
}

/// Collect block labels whose AIR block carries block parameters (so jump-threading never bypasses `csp-v1` renames).
pub fn xa_be_a64_bp_lbl_map(blks: Val, i: Val, n: Val, blk_lbl_map: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let blk = xa_air_v_blk_at(blks, i);
        xa_be_a64_bp_lbl_map(blks, al_wrap((i + 1)), n, blk_lbl_map, if pairp(xa_air_blk_params(blk)) {
            map_put(acc, xa_be_x64_block_label(blk_lbl_map, i), true)
        } else {
            acc
        })
    }
}

/// True when `r1` (tail after a local `(lbl L)`) begins with a threadable label/branch hitting a label in `bp-lbls`.
// local
fn xa_be_a64_bp_next_hits_p(r1: Val, bp_lbls: Val) -> Val {
    if r1.is_none() {
        None
    } else {
        let nxt = head(r1);
        let nop = head(nxt);
        let aft = tail(r1);
        let fl = (if (pairp(aft) && al_eq(head(head(aft)), sym("lbl"))) { nth(1, head(aft)) } else { None });
        let __xar_case_k = nop;
        if __xar_case_k == sym("lbl") || __xar_case_k == sym("b") {
            bp_lbls.contains_key(nth(1, nxt))
        } else if __xar_case_k == sym("cbz") || __xar_case_k == sym("cbnz") {
            (bp_lbls.contains_key(nth(2, nxt)) || ((!fl.is_none()) && bp_lbls.contains_key(fl)))
        } else if __xar_case_k == sym("tbz") || __xar_case_k == sym("tbnz") {
            (bp_lbls.contains_key(nth(3, nxt)) || ((!fl.is_none()) && bp_lbls.contains_key(fl)))
        } else {
            None
        }
    }
}

/// True when `(lbl L)` followed by `r1` must be guarded against jump-threading across a block-parameter edge.
// local
fn xa_be_a64_bp_lbl_guard_p(ins: Val, r1: Val, bp_lbls: Val) -> Val {
    if al_eq(head(ins), sym("lbl")) {
        if pairp(r1) {
            {
                let nop = head(head(r1));
                if (al_eq(nop, sym("lbl")) ||
                        al_eq(nop, sym("b")) ||
                        al_eq(nop, sym("cbz")) ||
                        al_eq(nop, sym("cbnz")) ||
                        al_eq(nop, sym("tbz")) ||
                        al_eq(nop, sym("tbnz"))) {
                    (if bp_lbls.contains_key(nth(1, ins)) { true } else { xa_be_a64_bp_next_hits_p(r1, bp_lbls) })
                } else {
                    None
                }
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// True when any local `(lbl L)` in `xs` needs a temporary guard against jump-threading across a block-param edge.
// local
fn xa_be_a64_bp_guard_needed_p(xs: Val, bp_lbls: Val) -> Val {
    if (xs.is_none() || tail(xs).is_none()) {
        None
    } else if al_truthy(&(xa_be_a64_bp_lbl_guard_p(head(xs), tail(xs), bp_lbls))) {
        true
    } else {
        xa_be_a64_bp_guard_needed_p(tail(xs), bp_lbls)
    }
}

/// Insert sentinel `tok` (`(nop)`) right after every threadable label that enters or leaves a `bp-lbls` edge.
// local
fn xa_be_a64_bp_guard_insert(xs: Val, bp_lbls: Val, tok: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let r1 = tail(xs);
        if al_truthy(&(xa_be_a64_bp_lbl_guard_p(ins, r1, bp_lbls))) {
            xa_be_a64_bp_guard_insert(r1, bp_lbls, tok, cons(tok, cons(ins, acc)))
        } else {
            xa_be_a64_bp_guard_insert(r1, bp_lbls, tok, cons(ins, acc))
        }
    }
}

/// Strip sentinel `tok` (by `eq` identity) from `xs`, preserving object identity on every real instruction.
// local
fn xa_be_a64_bp_guard_strip(xs: Val, tok: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        xa_be_a64_bp_guard_strip(tail(xs), tok, (if al_eq(ins, tok) { acc } else { cons(ins, acc) }))
    }
}

/// Run `xa-be-a64-peep-pair-ldst-ex-bp` while preventing `merge-epilogues` from threading or deduping across any `bp-lbls` edge.
pub fn xa_be_a64_peep_pair_ldst_bp(xs: Val, fp_only: Val, bp_lbls: Val) -> Val {
    if (al_truthy(&(fp_only)) || bp_lbls.is_none() || (bp_lbls.len() == 0)) {
        xa_be_a64_peep_pair_ldst_ex_bp(xs, None, fp_only, bp_lbls)
    } else if (!(al_truthy(&(xa_be_a64_bp_guard_needed_p(xs, bp_lbls))))) {
        xa_be_a64_peep_pair_ldst_ex_bp(xs, None, fp_only, bp_lbls)
    } else {
        let tok = vec![sym("nop")];
        xa_be_a64_bp_guard_strip(xa_be_a64_peep_pair_ldst_ex_bp(
            xa_be_a64_bp_guard_insert(xs, bp_lbls, tok, None),
            None,
            fp_only,
            bp_lbls
        ), tok, None)
    }
}

/// Keep only entries of `m` whose key and target label(s) are not in `drop-m` (tail-recursive helper over `ks`).
// local
fn xa_be_a64_peep_drop_keys_loop(ks: Val, m: Val, drop_m: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let k = head(ks);
        let v = m.get(k);
        let hit = if drop_m.contains_key(k) {
            true
        } else {
            if pairp(v) {
                (
                    drop_m.contains_key(nth(3, v)) ||
                    ((!((nth(4, v)).is_none())) && drop_m.contains_key(nth(4, v)))
                )
            } else {
                drop_m.contains_key(v)
            }
        };
        xa_be_a64_peep_drop_keys_loop(tail(ks), m, drop_m, (if al_truthy(&(hit)) { acc } else { map_put(acc, k, v) }))
    }
}

/// Return `m` with every key in `drop-m` (or targeting a label in `drop-m`) removed.
pub fn xa_be_a64_peep_drop_keys(m: Val, drop_m: Val) -> Val {
    if (m.is_none() || drop_m.is_none() || (m.len() == 0) || (drop_m.len() == 0)) {
        m
    } else {
        xa_be_a64_peep_drop_keys_loop(map_keys(m), m, drop_m, HashMap::new())
    }
}

/// Thread local `L: b M` chains and known-condition branches without bypassing any block-parameter label in `bp-lbls`.
pub fn xa_be_a64_peep_thread_jmps_bp(ir_list: Val, bp_lbls: Val) -> Val {
    let r = xa_be_a64_peep_build_jmp_map_ex(ir_list, HashMap::new(), HashMap::new(), None);
    let jm = xa_be_a64_peep_drop_keys(nth(0, r), bp_lbls);
    let cm = xa_be_a64_peep_drop_keys(nth(1, r), bp_lbls);
    let has_jm = (jm.len() > 0);
    let has_cm = (cm.len() > 0);
    if (al_truthy(&(has_jm)) || al_truthy(&(has_cm)) || al_truthy(&(nth(2, r)))) {
        xa_be_a64_peep_rewrite_jmps_ex(
            ir_list,
            (if al_truthy(&(has_jm)) { jm } else { None }),
            (if al_truthy(&(has_cm)) { cm } else { None }),
            None
        )
    } else {
        ir_list
    }
}

/// Run loop layout, jump-threading (preserving `bp-lbls`), label stripping, forward edge/const/tag/range peephole,
/// unreachable-block stripping, global 29-bit liveness DCE/retarget/fusion/movz-sinking, and CFG `[x28+224]` MV-clear DSE.
/// When `raw-mv-p` is true, suppresses single-GPR `ret1-m` folds and preserves `x1..x7` at every `(ret)`.
pub fn xa_be_a64_peephole_core_sv_bp(ir_list: Val, safe_slot_min: Val, has_jtbl_p: Val, call_use_m: Val, sv_m: Val, raw_mv_p: Val, bp_lbls: Val) -> Val {
    if ir_list.is_none() {
        ir_list
    } else {
        let ir0 = (if al_truthy(&(has_jtbl_p)) { ir_list } else { xa_be_a64_peep_rotate_loops(ir_list, None) });
        let ir1 = xa_be_a64_peep_thread_jmps_bp(ir0, bp_lbls);
        let info = xa_be_a64_peep_label_info_ex(
            ir1,
            HashMap::new(),
            HashMap::new(),
            HashMap::new(),
            HashMap::new(),
            HashMap::new()
        );
        let ir1s = xa_be_a64_peep_strip_unref_lbls(ir1, nth(0, info));
        let x16_ok = (!(al_truthy(&(xa_be_a64_peep_x16_ue_p(ir1s, None)))));
        let cfg = vec![
            nth(0, info),
            nth(1, info),
            (if al_truthy(&(raw_mv_p)) { HashMap::new() } else { nth(2, info) }),
            nth(3, info),
            sv_m,
            x16_ok
        ];
        let ir2 = xa_be_a64_peep_run_r6(
            ir1s,
            cfg,
            safe_slot_min,
            xa_be_a64_peep_fpd_env(ir1s, safe_slot_min),
            0,
            None,
            None,
            None,
            None,
            None,
            cons(None, None),
            None,
            None,
            HashMap::new(),
            None
        );
        let ir2d = xa_be_a64_peep_strip_dead_blks(ir2);
        let flag_m2 = nth(
            1,
            xa_be_a64_peep_label_info_ex(
                ir2d,
                HashMap::new(),
                HashMap::new(),
                HashMap::new(),
                HashMap::new(),
                HashMap::new()
            )
        );
        let ir3 = xa_be_a64_peep_dce_retarget_ex(ir2d, flag_m2, call_use_m, raw_mv_p);
        xa_be_a64_peep_mvclr_opt(ir3, sv_m)
    }
}

/// Streaming & packed AArch64 assembler (fn-local ltbl, *-far external widening, NOP=0xd503201f)
/// Initialize a streaming per-function packed AArch64 assembler state `(pos gtbl acc rels widx sdefs)`.
pub fn xa_be_a64_stream_new(start_pos: Val, seed_gtbl: Val) -> Val {
    vec![start_pos, (if seed_gtbl.is_none() { HashMap::new() } else { seed_gtbl }), None, None, 0, None]
}

/// Collect string labels defined inside a single function so inter-function branches can be identified.
pub fn xa_be_a64_fn_collect_str_lbls(forms: Val, tbl: Val) -> Val {
    if forms.is_none() {
        tbl
    } else {
        let f = head(forms);
        if (pairp(f) && al_eq(head(f), sym("lbl")) && stringp(nth(1, f))) {
            xa_be_a64_fn_collect_str_lbls(tail(forms), map_put(tbl, nth(1, f), true))
        } else {
            xa_be_a64_fn_collect_str_lbls(tail(forms), tbl)
        }
    }
}

/// Check whether any conditional branch targets an external string label outside `fn-str-lbls`.
pub fn xa_be_a64_fn_has_ext_br_p(forms: Val, fn_str_lbls: Val) -> Val {
    if forms.is_none() {
        None
    } else {
        let f = head(forms);
        let op = head(f);
        if ((al_eq(op, sym("bcond")) || al_eq(op, sym("cbz")) || al_eq(op, sym("cbnz"))) &&
            stringp(nth(2, f)) &&
            (!(fn_str_lbls.contains_key(nth(2, f))))) {
            true
        } else if ((al_eq(op, sym("tbz")) || al_eq(op, sym("tbnz"))) &&
            stringp(nth(3, f)) &&
            (!(fn_str_lbls.contains_key(nth(3, f))))) {
            true
        } else {
            xa_be_a64_fn_has_ext_br_p(tail(forms), fn_str_lbls)
        }
    }
}

/// Pre-widen conditional branches targeting external string labels to `*-far` so chunk linking only needs 26-bit relocs.
pub fn xa_be_a64_fn_widen_ext_br_loop(forms: Val, fn_str_lbls: Val, acc: Val) -> Val {
    if forms.is_none() {
        reverse(acc)
    } else {
        let f = head(forms);
        let op = head(f);
        let nf = (if ((al_eq(op, sym("bcond")) || al_eq(op, sym("cbz")) || al_eq(op, sym("cbnz"))) &&
            stringp(nth(2, f)) &&
            (!(fn_str_lbls.contains_key(nth(2, f))))) { vec![
            {
                let __xar_case_k = op;
                if __xar_case_k == sym("bcond") {
                    sym("bcond-far")
                } else if __xar_case_k == sym("cbz") {
                    sym("cbz-far")
                } else {
                    sym("cbnz-far")
                }
            },
            nth(1, f),
            nth(2, f)
        ] } else { (if ((al_eq(op, sym("tbz")) || al_eq(op, sym("tbnz"))) &&
            stringp(nth(3, f)) &&
            (!(fn_str_lbls.contains_key(nth(3, f))))) { vec![
            (if al_eq(op, sym("tbz")) { sym("tbz-far") } else { sym("tbnz-far") }),
            nth(1, f),
            nth(2, f),
            nth(3, f)
        ] } else { f }) });
        xa_be_a64_fn_widen_ext_br_loop(tail(forms), fn_str_lbls, cons(nf, acc))
    }
}

/// Pre-widen external conditional branches only when present, avoiding list copying on leaf/noguard functions.
pub fn xa_be_a64_fn_widen_ext_br(forms: Val, fn_str_lbls: Val, acc: Val) -> Val {
    if (acc.is_none() && (!(al_truthy(&(xa_be_a64_fn_has_ext_br_p(forms, fn_str_lbls)))))) {
        forms
    } else {
        xa_be_a64_fn_widen_ext_br_loop(forms, fn_str_lbls, acc)
    }
}

/// Bind numeric labels into function-local `ltbl` and string labels into chunk `fn-gtbl` + export `sdefs`.
pub fn xa_be_a64_fn_bind_pending(pending: Val, pos: Val, vbase: Val, ltbl: Val, fn_gtbl: Val, sdefs: Val) -> Val {
    if pending.is_none() {
        vec![ltbl, fn_gtbl, sdefs]
    } else {
        let nm = head(pending);
        let vaddr = (vbase + pos);
        if numberp(nm) {
            if ltbl.contains_key(nm) {
                panic!("{}", concat("Duplicate AArch64 local label: ", nm.to_string()));
            } else {
                xa_be_a64_fn_bind_pending(tail(pending), pos, vbase, map_put(ltbl, nm, cons(vaddr, true)), fn_gtbl, sdefs)
            }
        } else if fn_gtbl.contains_key(nm) {
            panic!("{}", concat("Duplicate AArch64 label: ", nm.to_string()));
        } else {
            xa_be_a64_fn_bind_pending(tail(pending), pos, vbase, ltbl, map_put(fn_gtbl, nm, cons(vaddr, true)), cons(cons(nm, pos), sdefs))
        }
    }
}

/// Return a reachable in-chunk target label (`lbl` itself or chunk-private veneer `".L_a64ven_<lbl>"`) in `gtbl`
/// within 900 KiB behind `fn-vaddr` for a `< 32 KiB` function so `bcond`/`cbz`/`cbnz` stays 4 bytes (`±1 MiB`).
// local
fn xa_be_a64_ext_br_short_tgt(lbl: Val, fn_vaddr: Val, gtbl: Val) -> Val {
    if gtbl.is_none() {
        None
    } else {
        let e0 = (if gtbl.contains_key(lbl) { gtbl.get(lbl) } else { None });
        if ((!e0.is_none()) &&
            al_truthy(&(tail(e0))) &&
            (fn_vaddr >= head(e0)) &&
            ((fn_vaddr - head(e0)) <= 900000)) {
            lbl
        } else {
            let vk = concat(".L_a64ven_", lbl);
            let e1 = (if gtbl.contains_key(vk) { gtbl.get(vk) } else { None });
            if ((!e1.is_none()) &&
                al_truthy(&(tail(e1))) &&
                (fn_vaddr >= head(e1)) &&
                ((fn_vaddr - head(e1)) <= 900000)) {
                vk
            } else {
                None
            }
        }
    }
}

/// Compute per-function instruction offsets and bind local/string labels in streaming packed assembly,
/// sizing external `bcond`/`cbz`/`cbnz` to 4 bytes when an in-chunk target/veneer is within 900 KiB in `gtbl-in`, else 8.
// local
fn xa_be_a64_fn_layout_loop_ext(forms: Val, pos: Val, vbase: Val, pending: Val, ltbl: Val, fn_gtbl: Val, sdefs: Val, fn_str_lbls: Val, fn_vaddr: Val, gtbl_in: Val) -> Val {
    if forms.is_none() {
        if pending.is_none() {
            vec![pos, ltbl, fn_gtbl, sdefs]
        } else {
            let bs = xa_be_a64_fn_bind_pending(pending, pos, vbase, ltbl, fn_gtbl, sdefs);
            vec![pos, nth(0, bs), nth(1, bs), nth(2, bs)]
        }
    } else {
        let form = head(forms);
        let op = head(form);
        if al_eq(op, sym("lbl")) {
            xa_be_a64_fn_layout_loop_ext(tail(forms), pos, vbase, cons(head(tail(form)), pending), ltbl, fn_gtbl, sdefs, fn_str_lbls, fn_vaddr, gtbl_in)
        } else if (al_eq(op, sym("align8")) || al_eq(op, sym("align16")) || al_eq(op, sym("align32"))) {
            let pad = xa_be_a64_align_pad(
                pos,
                (if al_eq(op, sym("align32")) { 32 } else { (if al_eq(op, sym("align16")) { 16 } else { 8 }) })
            );
            xa_be_a64_fn_layout_loop_ext(tail(forms), al_wrap((pos + pad)), vbase, pending, ltbl, fn_gtbl, sdefs, fn_str_lbls, fn_vaddr, gtbl_in)
        } else if al_eq(op, sym("zeros")) {
            let cnt = head(tail(form));
            let sz = (if (cnt > 0) { xa_be_a64_align_up(cnt, 4) } else { 0 });
            xa_be_a64_fn_layout_loop_ext(tail(forms), al_wrap((pos + sz)), vbase, pending, ltbl, fn_gtbl, sdefs, fn_str_lbls, fn_vaddr, gtbl_in)
        } else {
            if (!((pos & 3) == 0)) {
                panic!("{}", concat("Unaligned AArch64 instruction at ", pos.to_string()));
            } else {
                let sz = {
                    let __xar_case_k = op;
                    if __xar_case_k == sym("adr-lbl") || __xar_case_k == sym("adr-lbl-add") || __xar_case_k == sym("adr-ldr-x") || __xar_case_k == sym("adr-str-x") || __xar_case_k == sym("bcond-far") || __xar_case_k == sym("cbz-far") || __xar_case_k == sym("cbnz-far") || __xar_case_k == sym("tbz-far") || __xar_case_k == sym("tbnz-far") {
                        8
                    } else if __xar_case_k == sym("qs-chk") {
                        12
                    } else if __xar_case_k == sym("bcond") {
                        let lbl = nth(2, form);
                        if (stringp(lbl) && (!fn_str_lbls.contains_key(lbl))) {
                            if ((xa_be_a64_cc_code(nth(1, form)) < 14) &&
                                (!((xa_be_a64_ext_br_short_tgt(lbl, fn_vaddr, gtbl_in)).is_none()))) {
                                4
                            } else {
                                8
                            }
                        } else {
                            4
                        }
                    } else if __xar_case_k == sym("cbz") || __xar_case_k == sym("cbnz") {
                        let lbl = nth(2, form);
                        if (stringp(lbl) && (!fn_str_lbls.contains_key(lbl))) {
                            if (!((xa_be_a64_ext_br_short_tgt(lbl, fn_vaddr, gtbl_in)).is_none())) {
                                4
                            } else {
                                8
                            }
                        } else {
                            4
                        }
                    } else if __xar_case_k == sym("tbz") || __xar_case_k == sym("tbnz") {
                        let lbl = nth(3, form);
                        if (stringp(lbl) && (!fn_str_lbls.contains_key(lbl))) {
                            8
                        } else {
                            4
                        }
                    } else {
                        4
                    }
                };
                if pending.is_none() {
                    xa_be_a64_fn_layout_loop_ext(tail(forms), al_wrap((pos + sz)), vbase, None, ltbl, fn_gtbl, sdefs, fn_str_lbls, fn_vaddr, gtbl_in)
                } else {
                    let bs = xa_be_a64_fn_bind_pending(pending, pos, vbase, ltbl, fn_gtbl, sdefs);
                    xa_be_a64_fn_layout_loop_ext(tail(forms), al_wrap((pos + sz)), vbase, None, nth(0, bs), nth(1, bs), nth(2, bs), fn_str_lbls, fn_vaddr, gtbl_in)
                }
            }
        }
    }
}

/// Compute per-function instruction offsets and bind local/string labels in streaming packed assembly.
pub fn xa_be_a64_fn_layout_loop(forms: Val, pos: Val, vbase: Val, pending: Val, ltbl: Val, fn_gtbl: Val, sdefs: Val) -> Val {
    if forms.is_none() {
        if pending.is_none() {
            vec![pos, ltbl, fn_gtbl, sdefs]
        } else {
            let bs = xa_be_a64_fn_bind_pending(pending, pos, vbase, ltbl, fn_gtbl, sdefs);
            vec![pos, nth(0, bs), nth(1, bs), nth(2, bs)]
        }
    } else {
        let form = head(forms);
        let op = head(form);
        if al_eq(op, sym("lbl")) {
            xa_be_a64_fn_layout_loop(tail(forms), pos, vbase, cons(nth(1, form), pending), ltbl, fn_gtbl, sdefs)
        } else if (al_eq(op, sym("align8")) || al_eq(op, sym("align16")) || al_eq(op, sym("align32"))) {
            let pad = xa_be_a64_align_pad(
                pos,
                (if al_eq(op, sym("align32")) { 32 } else { (if al_eq(op, sym("align16")) { 16 } else { 8 }) })
            );
            xa_be_a64_fn_layout_loop(tail(forms), al_wrap((pos + pad)), vbase, pending, ltbl, fn_gtbl, sdefs)
        } else if al_eq(op, sym("zeros")) {
            let cnt = nth(1, form);
            let sz = (if (cnt > 0) { xa_be_a64_align_up(cnt, 4) } else { 0 });
            xa_be_a64_fn_layout_loop(tail(forms), al_wrap((pos + sz)), vbase, pending, ltbl, fn_gtbl, sdefs)
        } else {
            if (!((pos & 3) == 0)) {
                panic!("{}", concat("Unaligned AArch64 instruction at ", pos.to_string()));
            } else {
                let sz = {
                    let __xar_case_k = op;
                    if __xar_case_k == sym("adr-lbl") || __xar_case_k == sym("adr-lbl-add") || __xar_case_k == sym("adr-ldr-x") || __xar_case_k == sym("adr-str-x") || __xar_case_k == sym("bcond-far") || __xar_case_k == sym("cbz-far") || __xar_case_k == sym("cbnz-far") || __xar_case_k == sym("tbz-far") || __xar_case_k == sym("tbnz-far") {
                        8
                    } else if __xar_case_k == sym("qs-chk") {
                        12
                    } else {
                        4
                    }
                };
                if pending.is_none() {
                    xa_be_a64_fn_layout_loop(tail(forms), al_wrap((pos + sz)), vbase, None, ltbl, fn_gtbl, sdefs)
                } else {
                    let bs = xa_be_a64_fn_bind_pending(pending, pos, vbase, ltbl, fn_gtbl, sdefs);
                    xa_be_a64_fn_layout_loop(tail(forms), al_wrap((pos + sz)), vbase, None, nth(0, bs), nth(1, bs), nth(2, bs))
                }
            }
        }
    }
}

/// Check whether any function-local `tbz`/`tbnz` exceeds ±32 KiB during streaming function layout.
pub fn xa_be_a64_fn_has_oob_tbz_p(forms: Val, pos: Val, vbase: Val, ltbl: Val, fn_gtbl: Val) -> Val {
    if forms.is_none() {
        None
    } else {
        let form = head(forms);
        let op = head(form);
        let sz = (if al_eq(op, sym("zeros")) { (if (nth(1, form) > 0) { xa_be_a64_align_up(nth(1, form), 4) } else { 0 }) } else { xa_be_a64_form_size(form, pos) });
        if ((al_eq(op, sym("tbz")) || al_eq(op, sym("tbnz"))) &&
            al_truthy(&({
                let lbl = nth(3, form);
                let tbl = (if numberp(lbl) { ltbl } else { fn_gtbl });
                let delta = (xa_be_a64_lookup_lbl(lbl, tbl, true) - (vbase + pos));
                ((delta < -32768) || (delta >= 32768))
            }))) {
            true
        } else {
            xa_be_a64_fn_has_oob_tbz_p(tail(forms), (pos + sz), vbase, ltbl, fn_gtbl)
        }
    }
}

/// Widen out-of-range function-local `bcond`/`cbz`/`cbnz`/`tbz`/`tbnz` to `*-far` in streaming assembly.
pub fn xa_be_a64_fn_widen_bcond_loop(forms: Val, pos: Val, vbase: Val, ltbl: Val, fn_gtbl: Val, changed: Val, acc: Val) -> Val {
    if forms.is_none() {
        cons(changed, reverse(acc))
    } else {
        let form = head(forms);
        let op = head(form);
        let sz = (if al_eq(op, sym("zeros")) { (if (nth(1, form) > 0) { xa_be_a64_align_up(nth(1, form), 4) } else { 0 }) } else { xa_be_a64_form_size(form, pos) });
        if (al_eq(op, sym("bcond")) || al_eq(op, sym("cbz")) || al_eq(op, sym("cbnz"))) {
            let lbl = nth(2, form);
            let tbl = (if numberp(lbl) { ltbl } else { fn_gtbl });
            let tgt = xa_be_a64_lookup_lbl(lbl, tbl, true);
            let delta = (tgt - (vbase + pos));
            if ((delta < -1048576) || (delta >= 1048576)) {
                let far_op = {
                    let __xar_case_k = op;
                    if __xar_case_k == sym("bcond") {
                        sym("bcond-far")
                    } else if __xar_case_k == sym("cbz") {
                        sym("cbz-far")
                    } else {
                        sym("cbnz-far")
                    }
                };
                xa_be_a64_fn_widen_bcond_loop(tail(forms), (pos + sz), vbase, ltbl, fn_gtbl, true, cons(vec![far_op, nth(1, form), lbl], acc))
            } else {
                xa_be_a64_fn_widen_bcond_loop(tail(forms), (pos + sz), vbase, ltbl, fn_gtbl, changed, cons(form, acc))
            }
        } else if (al_eq(op, sym("tbz")) || al_eq(op, sym("tbnz"))) {
            let lbl = nth(3, form);
            let tbl = (if numberp(lbl) { ltbl } else { fn_gtbl });
            let tgt = xa_be_a64_lookup_lbl(lbl, tbl, true);
            let delta = (tgt - (vbase + pos));
            if ((delta < -32768) || (delta >= 32768)) {
                let far_op = (if al_eq(op, sym("tbz")) { sym("tbz-far") } else { sym("tbnz-far") });
                xa_be_a64_fn_widen_bcond_loop(tail(forms), (pos + sz), vbase, ltbl, fn_gtbl, true, cons(vec![far_op, nth(1, form), nth(2, form), lbl], acc))
            } else {
                xa_be_a64_fn_widen_bcond_loop(tail(forms), (pos + sz), vbase, ltbl, fn_gtbl, changed, cons(form, acc))
            }
        } else {
            xa_be_a64_fn_widen_bcond_loop(tail(forms), (pos + sz), vbase, ltbl, fn_gtbl, changed, cons(form, acc))
        }
    }
}

/// Run per-function layout + branch-widening fixpoint using split local/global label tables.
pub fn xa_be_a64_fn_layout_fixpoint(forms: Val, start_pos: Val, vbase: Val, gtbl: Val, sdefs: Val) -> Val {
    let lay = xa_be_a64_fn_layout_loop(forms, start_pos, vbase, None, HashMap::new(), gtbl, sdefs);
    let end_pos = nth(0, lay);
    let ltbl = nth(1, lay);
    let fn_gtbl = nth(2, lay);
    let sdefs1 = nth(3, lay);
    let span = (end_pos - start_pos);
    if (span < 32768) {
        vec![end_pos, ltbl, fn_gtbl, sdefs1, forms]
    } else if ((span < 1048576) &&
        (!(al_truthy(&(xa_be_a64_fn_has_oob_tbz_p(forms, start_pos, vbase, ltbl, fn_gtbl)))))) {
        vec![end_pos, ltbl, fn_gtbl, sdefs1, forms]
    } else {
        let wr = xa_be_a64_fn_widen_bcond_loop(forms, start_pos, vbase, ltbl, fn_gtbl, None, None);
        if al_truthy(&(head(wr))) {
            xa_be_a64_fn_layout_fixpoint(tail(wr), start_pos, vbase, gtbl, sdefs)
        } else {
            vec![end_pos, ltbl, fn_gtbl, sdefs1, forms]
        }
    }
}

/// Encode a `B`/`BL` immediately when its target is already known, else emit a placeholder + `'b26` relocation.
pub fn xa_be_a64_fn_enc_rel_br(base: Val, lbl: Val, pc_vaddr: Val, ltbl: Val, gtbl: Val, widx: Val, acc: Val, rels: Val) -> Val {
    let is_num = numberp(lbl);
    let tbl = (if al_truthy(&(is_num)) { ltbl } else { gtbl });
    if (al_truthy(&(is_num)) || tbl.contains_key(lbl)) {
        let w = xa_be_a64_branch_word(base, lbl, pc_vaddr, tbl);
        cons(cons(xa_pk_u32(w), acc), rels)
    } else {
        cons(cons(xa_pk_u32(0), acc), cons(vec![sym("b26"), widx, lbl, base], rels))
    }
}

/// Encode a 2-word far conditional branch (`b.!cc +8; b lbl` or `b lbl; nop`) into `(acc . rels)`.
// local
fn xa_be_a64_fn_enc_bcond_far(cc: Val, lbl: Val, pos: Val, fenv: Val, widx: Val, acc: Val, rels: Val) -> Val {
    if (xa_be_a64_cc_code(cc) >= 14) {
        let pr = xa_be_a64_fn_enc_rel_br(335544320, lbl, al_wrap((fenv[0] + pos)), fenv[1], fenv[2], widx, acc, rels);
        cons(cons(xa_pk_u32(3573751839), head(pr)), tail(pr))
    } else {
        let inv = xa_be_a64_cc_code(xa_be_a64_invert_cc(cc));
        let w0 = xa_be_a64_u32((1409286144 | (al_wrap((2 << 5)) | inv)));
        xa_be_a64_fn_enc_rel_br(335544320, lbl, al_wrap((al_wrap((fenv[0] + pos)) + 4)), fenv[1], fenv[2], al_wrap((widx + 1)), cons(xa_pk_u32(w0), acc), rels)
    }
}

/// Encode `bcond` in streaming assembly, reusing a reachable in-chunk target/veneer (4B) or widening (8B + recording veneer).
/// Returns `(list next-pos acc rels next-widx ven-gtbl)`.
// local
fn xa_be_a64_fn_enc_bcond_ext(form: Val, pos: Val, fenv: Val, acc: Val, rels: Val, widx: Val, ven_gtbl: Val) -> Val {
    let cc = head(tail(form));
    let lbl = nth(2, form);
    let vbase = fenv[0];
    let fn_str = fenv[3];
    if ((!fn_str.is_none()) && stringp(lbl) && (!fn_str.contains_key(lbl))) {
        let gtbl_in = fenv[5];
        let stgt = if (xa_be_a64_cc_code(cc) < 14) {
            xa_be_a64_ext_br_short_tgt(lbl, fenv[4], gtbl_in)
        } else {
            None
        };
        if (!stgt.is_none()) {
            let w = xa_be_a64_inst_word(vec![sym("bcond"), cc, stgt], al_wrap((vbase + pos)), gtbl_in);
            vec![al_wrap((pos + 4)), cons(xa_pk_u32(w), acc), rels, al_wrap((widx + 1)), ven_gtbl]
        } else {
            let pr = xa_be_a64_fn_enc_bcond_far(cc, lbl, pos, fenv, widx, acc, rels);
            let vg1 = if (xa_be_a64_cc_code(cc) < 14) {
                map_put(ven_gtbl, concat(".L_a64ven_", lbl), cons(al_wrap((vbase + al_wrap((pos + 4)))), true))
            } else {
                ven_gtbl
            };
            vec![al_wrap((pos + 8)), head(pr), tail(pr), al_wrap((widx + 2)), vg1]
        }
    } else {
        let tbl = (if numberp(lbl) { fenv[1] } else { fenv[2] });
        let w = xa_be_a64_inst_word(form, al_wrap((vbase + pos)), tbl);
        vec![al_wrap((pos + 4)), cons(xa_pk_u32(w), acc), rels, al_wrap((widx + 1)), ven_gtbl]
    }
}

/// Encode `cbz`/`cbnz` in streaming assembly, reusing a reachable in-chunk target/veneer (4B) or widening (8B + recording veneer).
/// Returns `(list next-pos acc rels next-widx ven-gtbl)`.
// local
fn xa_be_a64_fn_enc_cbz_ext(form: Val, pos: Val, fenv: Val, acc: Val, rels: Val, widx: Val, ven_gtbl: Val) -> Val {
    let op = head(form);
    let lbl = nth(2, form);
    let vbase = fenv[0];
    let fn_str = fenv[3];
    if ((!fn_str.is_none()) && stringp(lbl) && (!fn_str.contains_key(lbl))) {
        let gtbl_in = fenv[5];
        let stgt = xa_be_a64_ext_br_short_tgt(lbl, fenv[4], gtbl_in);
        if (!stgt.is_none()) {
            let w = xa_be_a64_inst_word(vec![op, head(tail(form)), stgt], al_wrap((vbase + pos)), gtbl_in);
            vec![al_wrap((pos + 4)), cons(xa_pk_u32(w), acc), rels, al_wrap((widx + 1)), ven_gtbl]
        } else {
            let inv_base = (if al_eq(op, sym("cbnz")) { 3019898880 } else { 3036676096 });
            let r = xa_be_a64_chk_reg31(head(tail(form)), "cbz rt");
            let w0 = xa_be_a64_u32((inv_base | (al_wrap((2 << 5)) | r)));
            let pr = xa_be_a64_fn_enc_rel_br(335544320, lbl, al_wrap((al_wrap((vbase + pos)) + 4)), fenv[1], fenv[2], al_wrap((widx + 1)), cons(xa_pk_u32(w0), acc), rels);
            let vg1 = map_put(ven_gtbl, concat(".L_a64ven_", lbl), cons(al_wrap((vbase + al_wrap((pos + 4)))), true));
            vec![al_wrap((pos + 8)), head(pr), tail(pr), al_wrap((widx + 2)), vg1]
        }
    } else {
        let tbl = (if numberp(lbl) { fenv[1] } else { fenv[2] });
        let w = xa_be_a64_inst_word(form, al_wrap((vbase + pos)), tbl);
        vec![al_wrap((pos + 4)), cons(xa_pk_u32(w), acc), rels, al_wrap((widx + 1)), ven_gtbl]
    }
}

/// Compact inner loop encoding one laid-out function into packed 32-bit instruction words plus deferred relocations and updated veneers.
// local
fn xa_be_a64_fn_encode_loop_env(forms: Val, pos: Val, fenv: Val, acc: Val, rels: Val, widx: Val, ven_gtbl: Val) -> Val {
    if forms.is_none() {
        vec![acc, rels, widx, ven_gtbl]
    } else {
        let form = head(forms);
        let op = head(form);
        let __xar_case_k = op;
        if __xar_case_k == sym("lbl") {
            xa_be_a64_fn_encode_loop_env(tail(forms), pos, fenv, acc, rels, widx, ven_gtbl)
        } else if __xar_case_k == sym("align8") || __xar_case_k == sym("align16") || __xar_case_k == sym("align32") {
            let pad = xa_be_a64_align_pad(
                pos,
                (if al_eq(op, sym("align32")) { 32 } else { (if al_eq(op, sym("align16")) { 16 } else { 8 }) })
            );
            let nw = (pad >> 2);
            xa_be_a64_fn_encode_loop_env(tail(forms), al_wrap((pos + pad)), fenv, xa_be_a64_push_nops_enc(nw, acc), rels, al_wrap((widx + nw)), ven_gtbl)
        } else if __xar_case_k == sym("zeros") {
            let cnt = head(tail(form));
            let nw = (if (cnt > 0) { (xa_be_a64_align_up(cnt, 4) >> 2) } else { 0 });
            xa_be_a64_fn_encode_loop_env(tail(forms), al_wrap((pos + al_wrap((nw << 2)))), fenv, xa_be_a64_push_nops_enc(nw, acc), rels, al_wrap((widx + nw)), ven_gtbl)
        } else if __xar_case_k == sym("adr-lbl") {
            let albl = nth(2, form);
            let arel = if numberp(albl) {
                vec![
                    sym("adrp2-off"),
                    widx,
                    (xa_be_a64_lookup_lbl(albl, fenv[1], None) - fenv[0]),
                    head(tail(form))
                ]
            } else {
                vec![sym("adrp2"), widx, albl, head(tail(form))]
            };
            xa_be_a64_fn_encode_loop_env(tail(forms), al_wrap((pos + 8)), fenv, cons(xa_pk_u32(0), cons(xa_pk_u32(0), acc)), cons(arel, rels), al_wrap((widx + 2)), ven_gtbl)
        } else if __xar_case_k == sym("adr-lbl-add") {
            let albl = nth(2, form);
            let extra = cons(head(tail(form)), nth(3, form));
            let arel = if numberp(albl) {
                vec![sym("adrp2-add-off"), widx, (xa_be_a64_lookup_lbl(albl, fenv[1], None) - fenv[0]), extra]
            } else {
                vec![sym("adrp2-add"), widx, albl, extra]
            };
            xa_be_a64_fn_encode_loop_env(tail(forms), al_wrap((pos + 8)), fenv, cons(xa_pk_u32(0), cons(xa_pk_u32(0), acc)), cons(arel, rels), al_wrap((widx + 2)), ven_gtbl)
        } else if __xar_case_k == sym("adr-ldr-x") {
            let albl = nth(2, form);
            let arel = if numberp(albl) {
                vec![
                    sym("adrp2-ldr-off"),
                    widx,
                    (xa_be_a64_lookup_lbl(albl, fenv[1], None) - fenv[0]),
                    head(tail(form))
                ]
            } else {
                vec![sym("adrp2-ldr"), widx, albl, head(tail(form))]
            };
            xa_be_a64_fn_encode_loop_env(tail(forms), al_wrap((pos + 8)), fenv, cons(xa_pk_u32(0), cons(xa_pk_u32(0), acc)), cons(arel, rels), al_wrap((widx + 2)), ven_gtbl)
        } else if __xar_case_k == sym("adr-str-x") {
            let albl = nth(3, form);
            let extra = cons(head(tail(form)), nth(2, form));
            let arel = if numberp(albl) {
                vec![sym("adrp2-str-off"), widx, (xa_be_a64_lookup_lbl(albl, fenv[1], None) - fenv[0]), extra]
            } else {
                vec![sym("adrp2-str"), widx, albl, extra]
            };
            xa_be_a64_fn_encode_loop_env(tail(forms), al_wrap((pos + 8)), fenv, cons(xa_pk_u32(0), cons(xa_pk_u32(0), acc)), cons(arel, rels), al_wrap((widx + 2)), ven_gtbl)
        } else if __xar_case_k == sym("qs-chk") {
            let w_stp = xa_pk_u32(xa_be_a64_inst_word(vec![sym("stp-pre"), 29, 30, 31, -2], 0, None));
            let w_ldp = xa_pk_u32(xa_be_a64_inst_word(vec![sym("ldp-post"), 29, 30, 31, 2], 0, None));
            xa_be_a64_fn_encode_loop_env(tail(forms), al_wrap((pos + 12)), fenv, cons(w_ldp, cons(xa_pk_u32(0), cons(w_stp, acc))), cons(vec![sym("qs-chk"), widx, head(tail(form)), None], rels), al_wrap((widx + 3)), ven_gtbl)
        } else if __xar_case_k == sym("bcond-far") {
            let pr = xa_be_a64_fn_enc_bcond_far(head(tail(form)), nth(2, form), pos, fenv, widx, acc, rels);
            xa_be_a64_fn_encode_loop_env(tail(forms), al_wrap((pos + 8)), fenv, head(pr), tail(pr), al_wrap((widx + 2)), ven_gtbl)
        } else if __xar_case_k == sym("cbz-far") || __xar_case_k == sym("cbnz-far") {
            let inv_base = (if al_eq(op, sym("cbnz-far")) { 3019898880 } else { 3036676096 });
            let r = xa_be_a64_chk_reg31(head(tail(form)), "cbz rt");
            let w0 = xa_be_a64_u32((inv_base | (al_wrap((2 << 5)) | r)));
            let pr = xa_be_a64_fn_enc_rel_br(335544320, nth(2, form), al_wrap((al_wrap((fenv[0] + pos)) + 4)), fenv[1], fenv[2], al_wrap((widx + 1)), cons(xa_pk_u32(w0), acc), rels);
            xa_be_a64_fn_encode_loop_env(tail(forms), al_wrap((pos + 8)), fenv, head(pr), tail(pr), al_wrap((widx + 2)), ven_gtbl)
        } else if __xar_case_k == sym("tbz-far") || __xar_case_k == sym("tbnz-far") {
            let inv_base = (if al_eq(op, sym("tbnz-far")) { 905969664 } else { 922746880 });
            let b = xa_be_a64_chk_u(nth(2, form), 63, "tbz bit");
            let b5 = (b >> 5);
            let b40 = (b & 31);
            let r = xa_be_a64_chk_reg31(head(tail(form)), "tbz rt");
            let w0 = xa_be_a64_u32((inv_base | (al_wrap((b5 << 31)) | (al_wrap((b40 << 19)) | (al_wrap((2 << 5)) | r)))));
            let pr = xa_be_a64_fn_enc_rel_br(335544320, nth(3, form), al_wrap((al_wrap((fenv[0] + pos)) + 4)), fenv[1], fenv[2], al_wrap((widx + 1)), cons(xa_pk_u32(w0), acc), rels);
            xa_be_a64_fn_encode_loop_env(tail(forms), al_wrap((pos + 8)), fenv, head(pr), tail(pr), al_wrap((widx + 2)), ven_gtbl)
        } else if __xar_case_k == sym("b") || __xar_case_k == sym("bl") {
            let base = (if al_eq(op, sym("b")) { 335544320 } else { 2483027968 });
            let pr = xa_be_a64_fn_enc_rel_br(base, head(tail(form)), al_wrap((fenv[0] + pos)), fenv[1], fenv[2], widx, acc, rels);
            xa_be_a64_fn_encode_loop_env(tail(forms), al_wrap((pos + 4)), fenv, head(pr), tail(pr), al_wrap((widx + 1)), ven_gtbl)
        } else if __xar_case_k == sym("bcond") {
            let er = xa_be_a64_fn_enc_bcond_ext(form, pos, fenv, acc, rels, widx, ven_gtbl);
            xa_be_a64_fn_encode_loop_env(tail(forms), nth(0, er), fenv, nth(1, er), nth(2, er), nth(3, er), nth(4, er))
        } else if __xar_case_k == sym("cbz") || __xar_case_k == sym("cbnz") {
            let er = xa_be_a64_fn_enc_cbz_ext(form, pos, fenv, acc, rels, widx, ven_gtbl);
            xa_be_a64_fn_encode_loop_env(tail(forms), nth(0, er), fenv, nth(1, er), nth(2, er), nth(3, er), nth(4, er))
        } else if __xar_case_k == sym("tbz") || __xar_case_k == sym("tbnz") {
            let lbl = nth(3, form);
            if ((!fenv[3].is_none()) && stringp(lbl) && (!fenv[3].contains_key(lbl))) {
                let inv_base = (if al_eq(op, sym("tbnz")) { 905969664 } else { 922746880 });
                let b = xa_be_a64_chk_u(nth(2, form), 63, "tbz bit");
                let b5 = (b >> 5);
                let b40 = (b & 31);
                let r = xa_be_a64_chk_reg31(head(tail(form)), "tbz rt");
                let w0 = xa_be_a64_u32((inv_base | (al_wrap((b5 << 31)) | (al_wrap((b40 << 19)) | (al_wrap((2 << 5)) | r)))));
                let pr = xa_be_a64_fn_enc_rel_br(335544320, lbl, al_wrap((al_wrap((fenv[0] + pos)) + 4)), fenv[1], fenv[2], al_wrap((widx + 1)), cons(xa_pk_u32(w0), acc), rels);
                xa_be_a64_fn_encode_loop_env(tail(forms), al_wrap((pos + 8)), fenv, head(pr), tail(pr), al_wrap((widx + 2)), ven_gtbl)
            } else {
                let tbl = (if numberp(lbl) { fenv[1] } else { fenv[2] });
                let w = xa_be_a64_inst_word(form, al_wrap((fenv[0] + pos)), tbl);
                xa_be_a64_fn_encode_loop_env(tail(forms), al_wrap((pos + 4)), fenv, cons(xa_pk_u32(w), acc), rels, al_wrap((widx + 1)), ven_gtbl)
            }
        } else {
            let w = xa_be_a64_inst_word(form, al_wrap((fenv[0] + pos)), None);
            xa_be_a64_fn_encode_loop_env(tail(forms), al_wrap((pos + 4)), fenv, cons(xa_pk_u32(w), acc), rels, al_wrap((widx + 1)), ven_gtbl)
        }
    }
}

/// Encode one laid-out function into packed 32-bit instruction words plus deferred `'b26`/`'adrp2` relocations,
/// reusing in-chunk veneers for external `bcond`/`cbz`/`cbnz` when `fn-str-lbls` is non-nil.
// local
fn xa_be_a64_fn_encode_loop_ext(forms: Val, pos: Val, vbase: Val, ltbl: Val, gtbl: Val, fn_str_lbls: Val, fn_vaddr: Val, gtbl_in: Val, acc: Val, rels: Val, widx: Val) -> Val {
    xa_be_a64_fn_encode_loop_env(forms, pos, vec![vbase, ltbl, gtbl, fn_str_lbls, fn_vaddr, gtbl_in], acc, rels, widx, gtbl)
}

/// Encode one laid-out function into packed 32-bit instruction words plus deferred `'b26`/`'adrp2` relocations.
pub fn xa_be_a64_fn_encode_loop(forms: Val, pos: Val, vbase: Val, ltbl: Val, gtbl: Val, acc: Val, rels: Val, widx: Val) -> Val {
    let r = xa_be_a64_fn_encode_loop_ext(forms, pos, vbase, ltbl, gtbl, None, 0, None, acc, rels, widx);
    vec![nth(0, r), nth(1, r), nth(2, r)]
}

/// Insert `(qs-chk lbl)` before every `(adr-ldr-x reg lbl)` targeting an exact static quote label in `qsl`;
/// fail closed if any other non-label instruction references a label in `qsl`.
// local
fn xa_be_a64_qs_guard_lbls_loop(forms: Val, qsl: Val, acc: Val) -> Val {
    if forms.is_none() {
        reverse(acc)
    } else {
        let f = head(forms);
        if (pairp(f) &&
            al_eq(head(f), sym("adr-ldr-x")) &&
            al_truthy(&(xa_air_dual_str_mem_p(nth(2, f), qsl)))) {
            xa_be_a64_qs_guard_lbls_loop(tail(forms), qsl, cons(f, cons(vec![sym("qs-chk"), nth(2, f)], acc)))
        } else if (pairp(f) && (!(al_eq(head(f), sym("lbl")))) && al_truthy(&(xa_qs_ins_has_p(tail(f), qsl)))) {
            panic!("{}", concat("xa-be-a64-qs-guard-fn-ir: unguarded static quote op: ", head(f).to_string()));
        } else {
            xa_be_a64_qs_guard_lbls_loop(tail(forms), qsl, cons(f, acc))
        }
    }
}

/// Guard static quote loads in one compiled function's IR using the exact static quote labels added between
/// `old-mod` and `new-mod` (`xa-qs-new-lbls`); returns `forms` unchanged when sandboxed or no static quotes exist.
pub fn xa_be_a64_qs_guard_fn_ir(forms: Val, new_mod: Val, old_mod: Val) -> Val {
    if al_truthy(&(xa_cmod_sandbox_p(new_mod))) {
        forms
    } else {
        let qsl = xa_qs_new_lbls(xa_cmod_xcmquos(new_mod), xa_cmod_xcmquos(old_mod), new_mod, None);
        if qsl.is_none() {
            forms
        } else {
            xa_be_a64_qs_guard_lbls_loop(forms, qsl, None)
        }
    }
}

/// Assemble one function's IR into a streaming chunk (in-chunk veneer reuse for <32 KiB spans, fixpoint fallback above).
pub fn xa_be_a64_stream_add_fn_ir(forms: Val, vbase: Val, sst: Val) -> Val {
    let pos = nth(0, sst);
    let gtbl = nth(1, sst);
    let acc = nth(2, sst);
    let rels = nth(3, sst);
    let widx = nth(4, sst);
    let sdefs = nth(5, sst);
    let fn_vaddr = (vbase + pos);
    let fn_str_lbls = xa_be_a64_fn_collect_str_lbls(forms, HashMap::new());
    let lay0 = xa_be_a64_fn_layout_loop_ext(forms, pos, vbase, None, HashMap::new(), gtbl, sdefs, fn_str_lbls, fn_vaddr, gtbl);
    let end_pos0 = nth(0, lay0);
    if ((end_pos0 - pos) < 32768) {
        let enc = xa_be_a64_fn_encode_loop_ext(forms, pos, vbase, nth(1, lay0), nth(2, lay0), fn_str_lbls, fn_vaddr, gtbl, acc, rels, widx);
        vec![end_pos0, nth(3, enc), nth(0, enc), nth(1, enc), nth(2, enc), nth(3, lay0)]
    } else {
        let pforms = xa_be_a64_fn_widen_ext_br(forms, fn_str_lbls, None);
        let lay = xa_be_a64_fn_layout_fixpoint(pforms, pos, vbase, gtbl, sdefs);
        let end_pos = nth(0, lay);
        let ltbl = nth(1, lay);
        let gtbl1 = nth(2, lay);
        let sdefs1 = nth(3, lay);
        let wforms = nth(4, lay);
        let enc = xa_be_a64_fn_encode_loop(wforms, pos, vbase, ltbl, gtbl1, acc, rels, widx);
        vec![end_pos, gtbl1, nth(0, enc), nth(1, enc), nth(2, enc), sdefs1]
    }
}

/// Pad a streaming code chunk to 32-byte alignment with NOPs and pack its words into an `i64-vec`.
pub fn xa_be_a64_stream_finish_chunk(sst: Val) -> Val {
    let cpos0 = nth(0, sst);
    let acc0 = nth(2, sst);
    let cpad = xa_be_a64_align_pad(cpos0, 32);
    let nw = al_div(cpad, 4);
    let cpos = (cpos0 + cpad);
    let acc1 = xa_be_a64_push_nops_enc(nw, acc0);
    let pvec = reverse(acc1).clone();
    let rels = reverse(nth(3, sst));
    let sdefs = reverse(nth(5, sst));
    vec![cpos, pvec, rels, sdefs]
}

/// Shift a chunk's relative string label offsets by its final virtual base address into the global symbol table.
pub fn xa_be_a64_shift_sdefs(sdefs: Val, cvbase: Val, gtbl: Val) -> Val {
    if sdefs.is_none() {
        gtbl
    } else {
        let ent = head(sdefs);
        let nm = head(ent);
        let vaddr = (cvbase + tail(ent));
        if gtbl.contains_key(nm) {
            panic!("{}", concat("Duplicate AArch64 label: ", nm.to_string()));
        } else {
            xa_be_a64_shift_sdefs(tail(sdefs), cvbase, map_put(gtbl, nm, cons(vaddr, true)))
        }
    }
}

/// Place all parallel-compiled packed code chunks contiguously starting at `code-off` and build the global symbol table.
pub fn xa_be_a64_shift_chunks_loop(chunks: Val, pos: Val, vbase: Val, gtbl: Val, rev_placed: Val) -> Val {
    if chunks.is_none() {
        vec![pos, gtbl, reverse(rev_placed)]
    } else {
        let ch = head(chunks);
        let cpos = nth(0, ch);
        let pvec = nth(1, ch);
        let rels = nth(2, ch);
        let sdefs = nth(3, ch);
        let cvbase = (vbase + pos);
        let gtbl1 = xa_be_a64_shift_sdefs(sdefs, cvbase, gtbl);
        xa_be_a64_shift_chunks_loop(tail(chunks), (pos + cpos), vbase, gtbl1, cons(vec![pvec, rels, cvbase], rev_placed))
    }
}

/// Fail closed when a `'qs-chk` guard relocation was not immediately paired with its static quote load.
// local
fn xa_be_a64_qs_chk_unpaired(prev_qs: Val) -> Val {
    if (!prev_qs.is_none()) {
        panic!("{}", concat("xa-be-a64-resolve-rels: unpaired qs-chk guard for: ", tail(prev_qs).to_string()));
    } else {
        None
    }
}

/// Resolve a chunk's `'b26`, `'qs-chk`, `'adrp2`, and `'adrp2-off` relocations into `(word-idx, patched-u32)` pairs.
/// Fails closed if a `'qs-chk` targets a non-static quote or is unpaired, or if any static quote ref is unguarded.
pub fn xa_be_a64_resolve_rels_loop(rels: Val, cvbase: Val, tbl3: Val, qs_set: Val, prev_qs: Val, racc: Val) -> Val {
    if rels.is_none() {
        let _u = xa_be_a64_qs_chk_unpaired(prev_qs);
        reverse(racc).clone()
    } else {
        let rel = head(rels);
        let kind = nth(0, rel);
        let widx = nth(1, rel);
        let lbl = nth(2, rel);
        let extra = nth(3, rel);
        let pc = (cvbase + al_wrap((widx * 4)));
        if al_eq(kind, sym("qs-chk")) {
            let _u = xa_be_a64_qs_chk_unpaired(prev_qs);
            let _q = if qs_set.contains_key(lbl) {
                None
            } else {
                panic!("{}", concat("xa-be-a64-resolve-rels: unexpected qs-chk for non-static quote: ", lbl.to_string()))
            };
            let tgt = xa_be_a64_lookup_lbl("xa_qs_chk", tbl3, true);
            let w = xa_be_a64_branch_delta_word(2483027968, (tgt - (pc + 4)), "xa_qs_chk");
            xa_be_a64_resolve_rels_loop(tail(rels), cvbase, tbl3, qs_set, cons(widx, lbl), cons(xa_pk_u32(w), cons(al_wrap((widx + 1)), racc)))
        } else if al_eq(kind, sym("adrp2-ldr")) {
            let _g = if qs_set.contains_key(lbl) {
                if ((!prev_qs.is_none()) && (al_wrap((head(prev_qs) + 3)) == widx) && (tail(prev_qs) == lbl)) {
                    None
                } else {
                    panic!("{}", concat("xa-be-a64-resolve-rels: unguarded static quote load: ", lbl.to_string()))
                }
            } else {
                xa_be_a64_qs_chk_unpaired(prev_qs)
            };
            let ws = xa_be_a64_adrp_ldr_words(extra, lbl, pc, tbl3);
            xa_be_a64_resolve_rels_loop(tail(rels), cvbase, tbl3, qs_set, None, cons(xa_pk_u32(tail(ws)), cons(al_wrap((widx + 1)), cons(xa_pk_u32(head(ws)), cons(widx, racc)))))
        } else {
            let _u = xa_be_a64_qs_chk_unpaired(prev_qs);
            if al_eq(kind, sym("b26")) {
                let tgt = xa_be_a64_lookup_lbl(lbl, tbl3, true);
                let w = xa_be_a64_branch_delta_word(extra, (tgt - pc), lbl);
                xa_be_a64_resolve_rels_loop(tail(rels), cvbase, tbl3, qs_set, None, cons(xa_pk_u32(w), cons(widx, racc)))
            } else if al_eq(kind, sym("adrp2-off")) {
                let ws = xa_be_a64_adrp_words_addr(extra, (cvbase + lbl), pc);
                xa_be_a64_resolve_rels_loop(tail(rels), cvbase, tbl3, qs_set, None, cons(xa_pk_u32(tail(ws)), cons(al_wrap((widx + 1)), cons(xa_pk_u32(head(ws)), cons(widx, racc)))))
            } else if al_eq(kind, sym("adrp2-add")) {
                let _q = if qs_set.contains_key(lbl) {
                    panic!("{}", concat("xa-be-a64-resolve-rels: unguarded static quote ref: ", lbl.to_string()))
                } else {
                    None
                };
                let ws = xa_be_a64_adrp_add_words(head(extra), lbl, tail(extra), pc, tbl3);
                xa_be_a64_resolve_rels_loop(tail(rels), cvbase, tbl3, qs_set, None, cons(xa_pk_u32(tail(ws)), cons(al_wrap((widx + 1)), cons(xa_pk_u32(head(ws)), cons(widx, racc)))))
            } else if al_eq(kind, sym("adrp2-add-off")) {
                let ws = xa_be_a64_adrp_add_words_addr(head(extra), (cvbase + lbl), tail(extra), pc);
                xa_be_a64_resolve_rels_loop(tail(rels), cvbase, tbl3, qs_set, None, cons(xa_pk_u32(tail(ws)), cons(al_wrap((widx + 1)), cons(xa_pk_u32(head(ws)), cons(widx, racc)))))
            } else if al_eq(kind, sym("adrp2-ldr-off")) {
                let ws = xa_be_a64_adrp_ldr_words_addr(extra, (cvbase + lbl), pc);
                xa_be_a64_resolve_rels_loop(tail(rels), cvbase, tbl3, qs_set, None, cons(xa_pk_u32(tail(ws)), cons(al_wrap((widx + 1)), cons(xa_pk_u32(head(ws)), cons(widx, racc)))))
            } else if al_eq(kind, sym("adrp2-str")) {
                let _q = if qs_set.contains_key(lbl) {
                    panic!("{}", concat("xa-be-a64-resolve-rels: unguarded static quote ref: ", lbl.to_string()))
                } else {
                    None
                };
                let ws = xa_be_a64_adrp_str_words(head(extra), tail(extra), lbl, pc, tbl3);
                xa_be_a64_resolve_rels_loop(tail(rels), cvbase, tbl3, qs_set, None, cons(xa_pk_u32(tail(ws)), cons(al_wrap((widx + 1)), cons(xa_pk_u32(head(ws)), cons(widx, racc)))))
            } else if al_eq(kind, sym("adrp2-str-off")) {
                let ws = xa_be_a64_adrp_str_words_addr(head(extra), tail(extra), (cvbase + lbl), pc);
                xa_be_a64_resolve_rels_loop(tail(rels), cvbase, tbl3, qs_set, None, cons(xa_pk_u32(tail(ws)), cons(al_wrap((widx + 1)), cons(xa_pk_u32(head(ws)), cons(widx, racc)))))
            } else {
                let _q = if qs_set.contains_key(lbl) {
                    panic!("{}", concat("xa-be-a64-resolve-rels: unguarded static quote ref: ", lbl.to_string()))
                } else {
                    None
                };
                let ws = xa_be_a64_adrp_words(extra, lbl, pc, tbl3);
                xa_be_a64_resolve_rels_loop(tail(rels), cvbase, tbl3, qs_set, None, cons(xa_pk_u32(tail(ws)), cons(al_wrap((widx + 1)), cons(xa_pk_u32(head(ws)), cons(widx, racc)))))
            }
        }
    }
}

/// Attach each placed code chunk's resolved relocation patch vector for streaming ELF emission (avoids cloning `tbl3`).
pub fn xa_be_a64_push_resolved_chunks(placed: Val, tbl3: Val, qs_set: Val, acc: Val) -> Val {
    if placed.is_none() {
        acc
    } else {
        let pl = head(placed);
        let pvec = nth(0, pl);
        let rels = nth(1, pl);
        let cvbase = nth(2, pl);
        let acc1 = if (pvec.len() == 0) {
            acc
        } else {
            cons(vec![pvec, xa_be_a64_resolve_rels_loop(rels, cvbase, tbl3, qs_set, None, None)], acc)
        };
        xa_be_a64_push_resolved_chunks(tail(placed), tbl3, qs_set, acc1)
    }
}

/// Bind zero-fill runtime buffer labels before resolving packed code and data relocations.
// local
fn xa_be_a64_bind_bss_labels(labels: Val, base: Val, tbl: Val) -> Val {
    if labels.is_none() {
        tbl
    } else {
        let ent = head(labels);
        xa_be_a64_bind_bss_labels(tail(labels), base, map_put(tbl, head(ent), cons((base + tail(ent)), None)))
    }
}

/// Link packed code with initialized data and an optional tail of zero-fill runtime buffers.
/// Keep `xa_bss_base` at the original caller-owned BSS, before the separately aligned runtime buffers.
// local
fn xa_be_a64_par_merge_packed_bss(code_chunks: Val, data_forms: Val, bss_size: Val, jit_note_p: Val, rt_bss_size: Val, rt_bss_labels: Val) -> Val {
    al_at(xa_be_a64_par_merge_packed_parts(code_chunks, data_forms, bss_size, jit_note_p, rt_bss_size, rt_bss_labels), 0)
}

/// Linker body of `xa-be-a64-par-merge-packed-bss`: `#(elf labels code-end data-off data-size data-memsize
/// jit-note-p data-vaddr)`, elf being the packed `(total-bytes . chunks)` image; `-g` builds read the layout from it.
pub fn xa_be_a64_par_merge_packed_parts(code_chunks: Val, data_forms: Val, bss_size: Val, jit_note_p: Val, rt_bss_size: Val, rt_bss_labels: Val) -> Val {
    let vbase = 4194304;
    let code_off = (if al_truthy(&(jit_note_p)) { xa_elf_air_jit_code_off() } else { xa_elf_code_off() });
    let sh = xa_be_a64_shift_chunks_loop(code_chunks, code_off, vbase, HashMap::new(), None);
    let code_end = nth(0, sh);
    let tbl1 = nth(1, sh);
    let placed = nth(2, sh);
    let dseg = xa_be_a64_data_seg_layout(code_end, vbase);
    let data_off = head(dseg);
    let data_vaddr = tail(dseg);
    let dlay = xa_be_a64_layout_loop(data_forms, 0, data_vaddr, None, tbl1);
    let data_sz = head(dlay);
    let tbl2 = tail(dlay);
    let bss_pad = xa_be_a64_align_pad(data_sz, 8);
    let bss_vaddr = ((data_vaddr + data_sz) + bss_pad);
    let bss_end = ((data_sz + bss_pad) + bss_size);
    let rt_bss_off = (if (rt_bss_size == 0) { bss_end } else { xa_be_a64_align_up(bss_end, 16) });
    let tbl3 = xa_be_a64_bind_bss_labels(rt_bss_labels, (data_vaddr + rt_bss_off), map_put(tbl2, "xa_bss_base", cons(bss_vaddr, None)));
    let entry = xa_be_a64_lookup_lbl("_start", tbl3, true);
    let dmemsz = (rt_bss_off + rt_bss_size);
    let r0 = xa_be_a64_push_ehdr(entry, (if al_truthy(&(jit_note_p)) { 3 } else { 2 }), None);
    let r1 = xa_be_a64_push_phdr(5, 0, vbase, code_end, code_end, 65536, r0);
    let r2 = xa_be_a64_push_phdr(6, data_off, data_vaddr, data_sz, dmemsz, 65536, r1);
    let r2b = xa_push_zeros_raw(
        xa_elf_hdr_pad(code_off, (if al_truthy(&(jit_note_p)) { 272 } else { 176 })),
        if al_truthy(&(jit_note_p)) {
            xa_push_air_jit_note_raw(vbase, concat("A64_AIR_", "JIT_V01"), r2)
        } else {
            r2
        }
    );
    let qs_set = xa_be_a64_qs_roots_set(data_forms, None, HashMap::new());
    let r3 = xa_be_a64_push_resolved_chunks(placed, tbl3, qs_set, r2b);
    let gap = (data_off - code_end);
    let r4 = xa_push_zeros_raw(gap, r3);
    let r5 = xa_be_a64_encode_loop_ex(data_forms, 0, data_vaddr, tbl3, None, r4);
    let tot_bytes = (data_off + data_sz);
    vec![
        cons(tot_bytes, reverse(r5)),
        tbl3,
        code_end,
        data_off,
        data_sz,
        dmemsz,
        jit_note_p,
        data_vaddr
    ]
}

/// Split allowlisted zero-fill buffers (runtime tables and `xa_qs_cells`) out of both runtime and user data.
// local
fn xa_be_a64_link_split_data(rt_data: Val, user_data: Val) -> Val {
    let rs = xa_rt_bss_split(rt_data, sym("lbl"), sym("zeros"));
    let us = xa_rt_bss_split(user_data, sym("lbl"), sym("zeros"));
    let r_sz = head(tail(rs));
    let u_sz = head(tail(us));
    let u_base = (if (u_sz > 0) { xa_be_a64_align_up(r_sz, 16) } else { r_sz });
    let bss_lbls = if (u_sz > 0) {
        xa_be_a64_qs_shift_bss_pairs(tail(tail(us)), u_base, tail(tail(rs)))
    } else {
        tail(tail(rs))
    };
    vec![xa_append_fast(head(rs), head(us)), al_wrap((u_base + u_sz)), bss_lbls]
}

/// Link initialized runtime and user data, moving only allowlisted zero buffers into the RW segment's NOBITS tail.
pub fn xa_be_a64_link_runtime_packed(code_chunks: Val, rt_data: Val, user_data: Val, jit_note_p: Val) -> Val {
    let sp = xa_be_a64_link_split_data(rt_data, user_data);
    xa_be_a64_par_merge_packed_bss(code_chunks, nth(0, sp), 0, jit_note_p, nth(1, sp), nth(2, sp))
}

/// `xa-be-a64-link-runtime-packed` returning the linker parts of `xa-be-a64-par-merge-packed-parts` (`-g` builds).
pub fn xa_be_a64_link_runtime_parts(code_chunks: Val, rt_data: Val, user_data: Val, jit_note_p: Val) -> Val {
    let sp = xa_be_a64_link_split_data(rt_data, user_data);
    xa_be_a64_par_merge_packed_parts(code_chunks, nth(0, sp), 0, jit_note_p, nth(1, sp), nth(2, sp))
}

/// Count `(cons all-refs uncond-b-refs)` per label across an AArch64 IR list (including inline data label refs).
// local
fn xa_be_a64_rot_count_refs(xs: Val, all_m: Val, b_m: Val) -> Val {
    if xs.is_none() {
        cons(all_m, b_m)
    } else {
        let ins = head(xs);
        let op = head(ins);
        let tgt = {
            let __xar_case_k = op;
            if __xar_case_k == sym("b") || __xar_case_k == sym("b-far") || __xar_case_k == sym("bl") || __xar_case_k == sym("u64-lbl") || __xar_case_k == sym("addr") {
                head(tail(ins))
            } else if __xar_case_k == sym("bcond") || __xar_case_k == sym("bcond-far") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbz-far") || __xar_case_k == sym("cbnz") || __xar_case_k == sym("cbnz-far") || __xar_case_k == sym("adr-lbl") || __xar_case_k == sym("adr-lbl-add") || __xar_case_k == sym("adr-ldr-x") {
                nth(2, ins)
            } else if __xar_case_k == sym("tbz") || __xar_case_k == sym("tbz-far") || __xar_case_k == sym("tbnz") || __xar_case_k == sym("tbnz-far") || __xar_case_k == sym("adr-str-x") {
                nth(3, ins)
            } else {
                None
            }
        };
        xa_be_a64_rot_count_refs(tail(xs), if tgt.is_none() {
            all_m
        } else {
            map_put(all_m, tgt, al_wrap(((if all_m.contains_key(tgt) { all_m.get(tgt) } else { 0 }) + 1)))
        }, if (al_eq(op, sym("b")) && (!tgt.is_none())) {
            map_put(b_m, tgt, al_wrap(((if b_m.contains_key(tgt) { b_m.get(tgt) } else { 0 }) + 1)))
        } else {
            b_m
        })
    }
}

/// True when `ins` is a side-effect-free single-instruction flag setter safe to rotate to a loop back-edge.
// local
fn xa_be_a64_rot_cmp_p(ins: Val) -> Val {
    let __xar_case_k = head(ins);
    if __xar_case_k == sym("cmp-r") || __xar_case_k == sym("cmp-i") || __xar_case_k == sym("cmn-i") || __xar_case_k == sym("cmp-i12") || __xar_case_k == sym("cmn-i12") || __xar_case_k == sym("tst-r") || __xar_case_k == sym("tst-bm") || __xar_case_k == sym("tst-bm0") || __xar_case_k == sym("cmp-r-lsl") || __xar_case_k == sym("cmp-r-lsr") || __xar_case_k == sym("cmp-r-asr") || __xar_case_k == sym("tst-r-lsl") || __xar_case_k == sym("tst-r-lsr") || __xar_case_k == sym("tst-r-asr") {
        true
    } else {
        None
    }
}

/// True when `ins` is a single-instruction zero/bit conditional branch safe to rotate to a loop back-edge.
// local
fn xa_be_a64_rot_br1_p(ins: Val) -> Val {
    let __xar_case_k = head(ins);
    if __xar_case_k == sym("cbz") || __xar_case_k == sym("cbnz") || __xar_case_k == sym("tbz") || __xar_case_k == sym("tbnz") {
        true
    } else {
        None
    }
}

/// True when `op` is an unconditional terminator so the next `(lbl ...)` is NOT entered by fallthrough.
// local
fn xa_be_a64_rot_uncond_term_p(op: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("b") || __xar_case_k == sym("b-far") || __xar_case_k == sym("br") || __xar_case_k == sym("ret") || __xar_case_k == sym("brk") {
        true
    } else {
        None
    }
}

/// True when `xs` contains `(b tgt)` later in the IR list (ensures `tgt` is a genuine loop back-edge).
// local
fn xa_be_a64_rot_has_b_after_p(xs: Val, tgt: Val) -> Val {
    if xs.is_none() {
        None
    } else if (al_eq(head(head(xs)), sym("b")) && (head(tail(head(xs))) == tgt)) {
        true
    } else {
        xa_be_a64_rot_has_b_after_p(tail(xs), tgt)
    }
}

/// True when `lh` is a single-pred local loop header referenced solely by one unconditional `(b lh)` back-edge.
// local
fn xa_be_a64_rot_hdr_ok_p(lh: Val, all_refs: Val, b_refs: Val) -> Val {
    if al_truthy(&(xa_be_x64_peep_local_lbl_p(lh))) {
        (
            all_refs.contains_key(lh) &&
            ((all_refs.get(lh) == 1) && (b_refs.contains_key(lh) && (b_refs.get(lh) == 1)))
        )
    } else {
        None
    }
}

/// Rotate single-pred top-tested loops into bottom-tested form: handles both `CMP + bcond` and 1-insn
/// `cbz`/`cbnz`/`tbz`/`tbnz` headers in shrink-wrapped `(b Lb) (lbl Lh) ... (lbl Lb)` and fallthrough forms.
// local
fn xa_be_a64_rot_collect(xs: Val, all_refs: Val, b_refs: Val, rot_m: Val, acc: Val) -> Val {
    if xs.is_none() {
        cons(reverse(acc), rot_m)
    } else {
        let ins = head(xs);
        let r1 = tail(xs);
        if (al_eq(head(ins), sym("b")) &&
            pairp(r1) &&
            al_eq(head(head(r1)), sym("lbl")) &&
            al_truthy(&(xa_be_a64_rot_hdr_ok_p(head(tail(head(r1))), all_refs, b_refs))) &&
            pairp(tail(r1)) &&
            al_truthy(&(xa_be_a64_rot_cmp_p(head(tail(r1))))) &&
            pairp(tail(tail(r1))) &&
            al_eq(head(nth(2, r1)), sym("bcond")) &&
            pairp(tail(tail(tail(r1)))) &&
            al_eq(head(nth(3, r1)), sym("lbl")) &&
            (head(tail(ins)) == head(tail(nth(3, r1)))) &&
            (!(head(tail(head(r1))) == head(tail(ins)))) &&
            (!(head(tail(head(r1))) == nth(2, nth(2, r1)))) &&
            al_truthy(&({
                let cc = nth(1, nth(2, r1));
                ((!(cc == "al")) && (!(cc == "nv")))
            }))) {
            let lh = head(tail(head(r1)));
            let cmp_ins = head(tail(r1));
            let br_ins = nth(2, r1);
            let lb = head(tail(ins));
            let inv_cc = xa_be_a64_invert_cc(nth(1, br_ins));
            let lx = nth(2, br_ins);
            xa_be_a64_rot_collect(tail(tail(tail(r1))), all_refs, b_refs, map_put(rot_m, lh, vec![cmp_ins, vec![sym("bcond"), inv_cc, lb], vec![sym("b"), lx]]), acc)
        } else if (al_eq(head(ins), sym("b")) &&
            pairp(r1) &&
            al_eq(head(head(r1)), sym("lbl")) &&
            al_truthy(&(xa_be_a64_rot_hdr_ok_p(head(tail(head(r1))), all_refs, b_refs))) &&
            pairp(tail(r1)) &&
            al_truthy(&(xa_be_a64_rot_br1_p(head(tail(r1))))) &&
            pairp(tail(tail(r1))) &&
            al_eq(head(nth(2, r1)), sym("lbl")) &&
            (head(tail(ins)) == head(tail(nth(2, r1)))) &&
            (!(head(tail(head(r1))) == head(tail(ins)))) &&
            (!(head(tail(head(r1))) == xa_be_a64_peep_br_tgt(head(tail(r1))))) &&
            (!((xa_be_a64_peep_invert_br(head(tail(r1)), head(tail(ins)))).is_none()))) {
            let lh = head(tail(head(r1)));
            let br_ins = head(tail(r1));
            let lb = head(tail(ins));
            let inv = xa_be_a64_peep_invert_br(br_ins, lb);
            let lx = xa_be_a64_peep_br_tgt(br_ins);
            xa_be_a64_rot_collect(tail(tail(r1)), all_refs, b_refs, map_put(rot_m, lh, vec![inv, vec![sym("b"), lx]]), acc)
        } else if (al_eq(head(ins), sym("lbl")) &&
            pairp(acc) &&
            (!al_truthy(&(xa_be_a64_rot_uncond_term_p(head(head(acc)))))) &&
            al_truthy(&(xa_be_a64_rot_hdr_ok_p(head(tail(ins)), all_refs, b_refs))) &&
            pairp(r1) &&
            al_truthy(&(xa_be_a64_rot_cmp_p(head(r1)))) &&
            pairp(tail(r1)) &&
            al_eq(head(head(tail(r1))), sym("bcond")) &&
            al_truthy(&({
                let cc = nth(1, head(tail(r1)));
                let lh = head(tail(ins));
                if (!(cc == "al")) {
                    if (!(cc == "nv")) {
                        if (!(lh == nth(2, head(tail(r1))))) {
                            xa_be_a64_rot_has_b_after_p(tail(tail(r1)), lh)
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            }))) {
            let lh = head(tail(ins));
            let cmp_ins = head(r1);
            let br_ins = head(tail(r1));
            let inv_cc = xa_be_a64_invert_cc(nth(1, br_ins));
            let lx = nth(2, br_ins);
            xa_be_a64_rot_collect(tail(tail(r1)), all_refs, b_refs, map_put(rot_m, lh, vec![cmp_ins, vec![sym("bcond"), inv_cc, lh], vec![sym("b"), lx]]), cons(ins, cons(br_ins, cons(cmp_ins, acc))))
        } else if (al_eq(head(ins), sym("lbl")) &&
            pairp(acc) &&
            (!al_truthy(&(xa_be_a64_rot_uncond_term_p(head(head(acc)))))) &&
            al_truthy(&(xa_be_a64_rot_hdr_ok_p(head(tail(ins)), all_refs, b_refs))) &&
            pairp(r1) &&
            al_truthy(&(xa_be_a64_rot_br1_p(head(r1)))) &&
            al_truthy(&({
                let lh = head(tail(ins));
                let br_ins = head(r1);
                if (!(lh == xa_be_a64_peep_br_tgt(br_ins))) {
                    if (!((xa_be_a64_peep_invert_br(br_ins, lh)).is_none())) {
                        xa_be_a64_rot_has_b_after_p(tail(r1), lh)
                    } else {
                        None
                    }
                } else {
                    None
                }
            }))) {
            let lh = head(tail(ins));
            let br_ins = head(r1);
            let inv = xa_be_a64_peep_invert_br(br_ins, lh);
            let lx = xa_be_a64_peep_br_tgt(br_ins);
            xa_be_a64_rot_collect(tail(r1), all_refs, b_refs, map_put(rot_m, lh, vec![inv, vec![sym("b"), lx]]), cons(ins, cons(br_ins, acc)))
        } else {
            xa_be_a64_rot_collect(r1, all_refs, b_refs, rot_m, cons(ins, acc))
        }
    }
}

/// Substitute rotated `(b Lh)` back-edges using `rot-m` from `xa-be-a64-rot-collect`.
// local
fn xa_be_a64_rot_apply(xs: Val, rot_m: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        if (al_eq(head(ins), sym("b")) && rot_m.contains_key(head(tail(ins)))) {
            xa_be_a64_rot_apply(tail(xs), rot_m, xa_rev_prepend(rot_m.get(head(tail(ins))), acc))
        } else {
            xa_be_a64_rot_apply(tail(xs), rot_m, cons(ins, acc))
        }
    }
}

/// Rotate eligible single-pred top-tested loops in `ir` into bottom-tested form.
pub fn xa_be_a64_rot_run(ir: Val) -> Val {
    let refs = xa_be_a64_rot_count_refs(ir, HashMap::new(), HashMap::new());
    let rc = xa_be_a64_rot_collect(ir, head(refs), tail(refs), HashMap::new(), None);
    if (tail(rc).len() == 0) {
        ir
    } else {
        xa_be_a64_rot_apply(head(rc), tail(rc), None)
    }
}

/// True when ARMv8 condition `cc` depends only on Z and/or N flags (exact for `tst` vs `and + cmp #0`).
pub fn xa_be_a64_pp_zn_cc_p(cc: Val) -> Val {
    ((cc == "eq") || ((cc == "e") || ((cc == "ne") || ((cc == "mi") || (cc == "pl")))))
}

/// Try folding `(and-bm/and-bm0/and-r d ...); (cmp-i d 0); <Z/N consumer>` using exact global liveness and `flag-m`.
pub fn xa_be_a64_pp_fold_and_cmp0(ins: Val, r1: Val, lbl_m: Val, lin_m: Val, flag_m: Val, call_use_m: Val, single_ret_p: Val, raw_mv_p: Val) -> Val {
    if (flag_m.is_none() ||
        (!pairp(r1)) ||
        (!pairp(tail(r1))) ||
        (!(al_eq(head(head(r1)), sym("cmp-i")))) ||
        (!(nth(2, head(r1)) == 0))) {
        None
    } else {
        let op = head(ins);
        let d = nth(1, ins);
        let c0 = head(r1);
        let ins2 = head(tail(r1));
        let op2 = head(ins2);
        let tail_2 = tail(tail(r1));
        if ((!numberp(d)) ||
            (d >= 31) ||
            (!(nth(1, c0) == d)) ||
            (!(al_truthy(&(xa_be_a64_pp_dead_after_p(
                d,
                tail(r1),
                lbl_m,
                lin_m,
                call_use_m,
                single_ret_p,
                single_ret_p,
                raw_mv_p,
                32
            )))))) {
            None
        } else {
            let tst_ins = (if (al_eq(op, sym("and-bm")) && (nth(2, ins) < 31)) { vec![sym("tst-bm"), nth(2, ins), nth(3, ins), nth(4, ins)] } else { (if (al_eq(op, sym("and-bm0")) && (nth(2, ins) < 31)) { vec![sym("tst-bm0"), nth(2, ins), nth(3, ins), nth(4, ins)] } else { (if (al_eq(op, sym("and-r")) && (nth(2, ins) < 31) && (nth(3, ins) < 31)) { vec![sym("tst-r"), nth(2, ins), nth(3, ins)] } else { None }) }) });
            if tst_ins.is_none() {
                None
            } else if (al_eq(op2, sym("bcond")) &&
                al_truthy(&(xa_be_a64_pp_zn_cc_p(nth(1, ins2)))) &&
                al_truthy(&(xa_be_a64_peep_flags_dead_both_p(tail_2, nth(2, ins2), flag_m)))) {
                if (al_eq(op, sym("and-bm")) &&
                    (nth(4, ins) == 0) &&
                    ((nth(1, ins2) == "eq") || (nth(1, ins2) == "e") || (nth(1, ins2) == "ne"))) {
                    cons(
                        vec![
                            (if (nth(1, ins2) == "ne") { sym("tbnz") } else { sym("tbz") }),
                            nth(2, ins),
                            (al_wrap((64 - nth(3, ins))) & 63),
                            nth(2, ins2)
                        ],
                        tail_2
                    )
                } else {
                    cons(tst_ins, tail(r1))
                }
            } else if ((al_eq(op2, sym("cset")) ||
                    al_eq(op2, sym("csel")) ||
                    al_eq(op2, sym("csinc")) ||
                    al_eq(op2, sym("csinv")) ||
                    al_eq(op2, sym("csneg"))) &&
                al_truthy(&(xa_be_a64_pp_zn_cc_p((if al_eq(op2, sym("cset")) { nth(2, ins2) } else { nth(4, ins2) })))) &&
                al_truthy(&(xa_be_a64_peep_flags_dead_next_p(tail_2, flag_m, 32)))) {
                cons(tst_ins, tail(r1))
            } else {
                None
            }
        }
    }
}

/// True when `ins` is a non-flag-touching op that neither reads nor writes GPR `r` (safe between chained `csel*` consumers).
// local
fn xa_be_a64_pp_chain_skip_p(ins: Val, r: Val) -> Val {
    let op = head(ins);
    let __xar_case_k = op;
    if __xar_case_k == sym("ldur-x") || __xar_case_k == sym("ldr-x") || __xar_case_k == sym("ldur-w") || __xar_case_k == sym("ldr-w") || __xar_case_k == sym("ldur-h") || __xar_case_k == sym("ldr-h") || __xar_case_k == sym("ldur-b") || __xar_case_k == sym("ldr-b") || __xar_case_k == sym("mov-rr") || __xar_case_k == sym("add-i") || __xar_case_k == sym("sub-i") {
        ((!(nth(1, ins) == r)) && (!(nth(2, ins) == r)))
    } else if __xar_case_k == sym("ldur-d") || __xar_case_k == sym("ldr-d") {
        (!(nth(2, ins) == r))
    } else if __xar_case_k == sym("movz") || __xar_case_k == sym("movk") {
        (!(nth(1, ins) == r))
    } else {
        None
    }
}

/// Walk a chain of 1..6 `csel`/`csinc`/`csinv`/`csneg` consumers (with optional non-flag loads/movs) of `(cset r cc); (cmp-i r 0)`.
/// Returns `(cons rewritten-insns-list rest-tail)` when `r` and NZCV both die cleanly at the end of the chain, else nil.
// local
fn xa_be_a64_pp_cset_chain_loop(xs: Val, r: Val, cc: Val, r_killed: Val, matched: Val, out: Val, lbl_m: Val, lin_m: Val, flag_m: Val, call_use_m: Val, single_ret_p: Val, raw_mv_p: Val, fuel: Val) -> Val {
    if (xs.is_none() || (fuel <= 0)) {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        let rest = tail(xs);
        if ((al_eq(op, sym("csel")) ||
                al_eq(op, sym("csinc")) ||
                al_eq(op, sym("csinv")) ||
                al_eq(op, sym("csneg"))) &&
            (!(nth(2, ins) == r)) &&
            (!(nth(3, ins) == r)) &&
            ((nth(4, ins) == "ne") || (nth(4, ins) == "eq") || (nth(4, ins) == "e"))) {
            let ncc = (if (nth(4, ins) == "ne") { cc } else { xa_be_a64_invert_cc(cc) });
            let nins = vec![op, nth(1, ins), nth(2, ins), nth(3, ins), ncc];
            let rk1 = (if al_truthy(&(r_killed)) { r_killed } else { (nth(1, ins) == r) });
            let out1 = cons(nins, out);
            if ((al_truthy(&(rk1)) ||
                    al_truthy(&(xa_be_a64_pp_dead_after_p(
                        r,
                        rest,
                        lbl_m,
                        lin_m,
                        call_use_m,
                        single_ret_p,
                        single_ret_p,
                        raw_mv_p,
                        32
                    )))) &&
                al_truthy(&(xa_be_a64_peep_flags_dead_next_p(rest, flag_m, 32)))) {
                cons(reverse(out1), rest)
            } else {
                xa_be_a64_pp_cset_chain_loop(rest, r, cc, rk1, true, out1, lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p, al_wrap((fuel - 1)))
            }
        } else if (al_truthy(&(matched)) && al_truthy(&(xa_be_a64_pp_chain_skip_p(ins, r)))) {
            xa_be_a64_pp_cset_chain_loop(rest, r, cc, r_killed, true, cons(ins, out), lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p, al_wrap((fuel - 1)))
        } else {
            None
        }
    }
}

/// Try folding `(cset r cc); (cmp-i r 0); <csel* chain>` into direct `csel*` ops when `r` and NZCV die at chain end.
pub fn xa_be_a64_pp_fold_cset_csel(ins: Val, r1: Val, lbl_m: Val, lin_m: Val, flag_m: Val, call_use_m: Val, single_ret_p: Val, raw_mv_p: Val) -> Val {
    if (flag_m.is_none() || (!pairp(r1)) || (!pairp(tail(r1)))) {
        None
    } else {
        let r = nth(1, ins);
        let cc = nth(2, ins);
        let c0 = head(r1);
        if ((r < 31) &&
            (xa_be_a64_cc_code(cc) < 14) &&
            al_eq(head(c0), sym("cmp-i")) &&
            (nth(1, c0) == r) &&
            (nth(2, c0) == 0)) {
            xa_be_a64_pp_cset_chain_loop(tail(r1), r, cc, None, None, None, lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p, 6)
        } else {
            None
        }
    }
}

/// Fold `(cmp-i x 0)` + `(bcond eff-cc tgt)` into `cbz`/`cbnz`/`tbnz`/`tbz` when `eff-cc` matches, else nil.
pub fn xa_be_a64_pp_cmp0_br(cmp_ins: Val, eff_cc: Val, tgt: Val) -> Val {
    if (al_eq(head(cmp_ins), sym("cmp-i")) && (nth(2, cmp_ins) == 0) && (nth(1, cmp_ins) < 31)) {
        let x = nth(1, cmp_ins);
        if ((eff_cc == "eq") || (eff_cc == "e")) {
            vec![sym("cbz"), x, tgt]
        } else if (eff_cc == "ne") {
            vec![sym("cbnz"), x, tgt]
        } else if (eff_cc == "lt") {
            vec![sym("tbnz"), x, 63, tgt]
        } else if (eff_cc == "ge") {
            vec![sym("tbz"), x, 63, tgt]
        } else {
            None
        }
    } else {
        None
    }
}

