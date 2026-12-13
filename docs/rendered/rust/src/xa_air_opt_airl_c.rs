// [Alien pure view (rust) | 194 fns, 0 structs | 0 effectful]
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

/// Mask limit 2^58 (strictly inside 61-bit positive fixnums so all mask ops stay fixnum-exact).
// local
fn xa_air_opt_l_dm_lim() -> Val {
    288230376151711744
}

/// Trailing-zero bitmask `(2^k - 1)` for non-negative `i64` constant `c` (`0 < c < 2^58`); 0 for odd, `2^58 - 1` for 0.
/// True when `v` is an unboxed Alien fixnum integer (never an f64 or bignum, safe for `fx*` ops).
// local
fn xa_air_opt_l_dm_fx_p(v: Val) -> Val {
    (if numberp(v) { (if (!f64p(v)) { xa_air_l_fixnum_fits(v) } else { None }) } else { None })
}

/// Bitmask of guaranteed trailing zeros of constant `c` within `[0, 2^58)`, or `0` otherwise.
// local
fn xa_air_opt_l_dm_tzm(c: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_l_dm_fx_p(c)))) {
        0
    } else if (c == 0) {
        al_wrap((xa_air_opt_l_dm_lim() - 1))
    } else if ((c < 0) || (c >= xa_air_opt_l_dm_lim())) {
        0
    } else {
        al_wrap(((c & al_wrap((0 - c))) - 1))
    }
}

/// Fill all bits below MSB of positive mask `m < 2^58` -> `(2^(msb(m)+1) - 1)`, or `'all` if outside range.
// local
fn xa_air_opt_l_dm_fill_low(m: Val) -> Val {
    if al_eq(m, sym("all")) {
        sym("all")
    } else if (m == 0) {
        0
    } else if ((m < 0) || (m >= xa_air_opt_l_dm_lim())) {
        sym("all")
    } else {
        let x1 = (m | (m >> 1));
        let x2 = (x1 | (x1 >> 2));
        let x3 = (x2 | (x2 >> 4));
        let x4 = (x3 | (x3 >> 8));
        let x5 = (x4 | (x4 >> 16));
        (x5 | (x5 >> 32))
    }
}

/// Trailing-zero mask of operand `opnd` from `lzm`, or 0.
// local
fn xa_air_opt_l_dm_op_lz(opnd: Val, lzm: Val) -> Val {
    let tg = xa_air_v_op_tag(opnd);
    if al_eq(tg, sym("imm-i")) {
        xa_air_opt_l_dm_tzm(xa_air_v_op_arg1(opnd))
    } else if al_eq(tg, sym("var")) {
        let z = lzm.get(xa_air_v_op_arg1(opnd));
        if numberp(z) {
            z
        } else {
            0
        }
    } else {
        0
    }
}

/// True when fact list `fl` contains any `(range ...)` fact (so narrow demand must not drop high-bit masks).
// local
fn xa_air_opt_l_dm_has_range_p(fl: Val) -> Val {
    if fl.is_none() {
        None
    } else if (pairp(head(fl)) && (head(head(fl)) == "range")) {
        true
    } else {
        xa_air_opt_l_dm_has_range_p(tail(fl))
    }
}

/// Forward pass over instructions `i..n-1` recording guaranteed trailing-zero masks in `lzm`.
// local
fn xa_air_opt_l_dm_lz_insts(insts: Val, i: Val, n: Val, valtbl: Val, lzm: Val) -> Val {
    if (i >= n) {
        lzm
    } else {
        let ins = al_vec_ref(insts, i);
        let dsts = xa_air_inst_dsts(ins);
        let op0 = xa_air_inst_op(ins);
        let op = (if stringp(op0) { op0 } else { op0.to_string() });
        let args = xa_air_inst_args(ins);
        let d0 = (if (pairp(dsts) && tail(dsts).is_none()) { head(dsts) } else { None });
        let dnm = (if d0.is_none() { None } else { xa_air_v_dst_name(d0) });
        let dty = (if d0.is_none() { "" } else { xa_air_v_dst_type(d0).to_string() });
        let z = (if dnm.is_none() { 0 } else { (if ((op == "l.fix.word") && (dty == "val") && pairp(args)) { (xa_air_opt_l_dm_op_lz(head(args), lzm) | 7) } else { (if ((op == "l.select") &&
            ((dty == "i64") || (dty == "val")) &&
            pairp(args) &&
            pairp(tail(args)) &&
            pairp(tail(tail(args)))) { (xa_air_opt_l_dm_op_lz(nth(1, args), lzm) & xa_air_opt_l_dm_op_lz(nth(2, args), lzm)) } else { (if (!(dty == "i64")) { 0 } else { (if ((op == "l.val.bits") && pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("var"))) { {
            let z0 = xa_air_opt_l_dm_op_lz(head(args), lzm);
            let fxp = xa_air_v_has_fact_p(xa_air_v_val_facts(xa_air_v_op_arg1(head(args)), valtbl), "fix");
            if al_truthy(&(fxp)) {
                (z0 | 7)
            } else {
                z0
            }
        } } else { (if (((op == "l.add") || (op == "l.sub") || (op == "l.or") || (op == "l.xor")) &&
            pairp(args) &&
            pairp(tail(args))) { (xa_air_opt_l_dm_op_lz(nth(0, args), lzm) & xa_air_opt_l_dm_op_lz(nth(1, args), lzm)) } else { (if ((op == "l.mul") && pairp(args) && pairp(tail(args))) { (xa_air_opt_l_dm_op_lz(nth(0, args), lzm) | xa_air_opt_l_dm_op_lz(nth(1, args), lzm)) } else { (if ((op == "l.and") && pairp(args) && pairp(tail(args))) { (xa_air_opt_l_dm_op_lz(nth(0, args), lzm) | xa_air_opt_l_dm_op_lz(nth(1, args), lzm)) } else { (if ((op == "l.shl") &&
            pairp(args) &&
            pairp(tail(args)) &&
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i"))) { {
            let k = xa_air_v_op_arg1(nth(1, args));
            if (al_truthy(&(xa_air_opt_l_dm_fx_p(k))) && (k >= 0) && (k < 57)) {
                let lim1 = al_wrap((xa_air_opt_l_dm_lim() - 1));
                let z0 = xa_air_opt_l_dm_op_lz(nth(0, args), lzm);
                let low = al_wrap((al_wrap((1 << (k & 63))) - 1));
                let hi = al_wrap(((z0 & (lim1 >> (k & 63))) << (k & 63)));
                (low | hi)
            } else {
                0
            }
        } } else { 0 }) }) }) }) }) }) }) }) });
        xa_air_opt_l_dm_lz_insts(insts, al_wrap((i + 1)), n, valtbl, (if (z > 0) { map_put(lzm, dnm, z) } else { lzm }))
    }
}

/// If block `blk` ends in a fixnum entry-guard (`l.and x 7 == 0` branching to `next` vs `trap`), record `x -> 7` in `lzm`.
// local
fn xa_air_opt_l_dm_lz_guard(blk: Val, blocks: Val, blkidx: Val, lzm: Val) -> Val {
    let g = xa_air_opt_l_sl_fix_guard(blk, blocks, blkidx);
    if g.is_none() {
        lzm
    } else {
        let d0 = head(xa_air_inst_dsts(nth(2, g)));
        map_put(lzm, xa_air_v_dst_name(d0), 7)
    }
}

/// Compute forward trailing-zero map across all blocks `b..nb-1`.
// local
fn xa_air_opt_l_dm_lz_blks(blocks: Val, b: Val, nb: Val, blkidx: Val, valtbl: Val, lzm: Val) -> Val {
    if (b >= nb) {
        lzm
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let __th_1 = lzm;
        let __th_2 = xa_air_opt_l_dm_lz_insts(insts, 0, insts.len(), valtbl, __th_1);
        let __th_3 = xa_air_opt_l_dm_lz_guard(blk, blocks, blkidx, __th_2);
        xa_air_opt_l_dm_lz_blks(blocks, al_wrap((b + 1)), nb, blkidx, valtbl, __th_3)
    }
}

/// Merge demand `d` into demand map `dm` for SSA var `nm` (`'all` dominates); returns `(dm . changed)`.
// local
fn xa_air_opt_l_dm_add(dm: Val, nm: Val, d: Val, chg: Val) -> Val {
    let cur = dm.get(nm);
    if al_eq(cur, sym("all")) {
        cons(dm, chg)
    } else if al_eq(d, sym("all")) {
        cons(map_put(dm, nm, sym("all")), true)
    } else if (d == 0) {
        cons(dm, chg)
    } else if cur.is_none() {
        cons(map_put(dm, nm, d), true)
    } else {
        let nv = (cur | d);
        if (nv == cur) {
            cons(dm, chg)
        } else {
            cons(map_put(dm, nm, nv), true)
        }
    }
}

/// Merge demand `d` onto a flat list of `'var` operands `vs` (used inside `'blk-ref` args).
// local
fn xa_air_opt_l_dm_mark_vars(vs: Val, d: Val, dm: Val, chg: Val) -> Val {
    if vs.is_none() {
        cons(dm, chg)
    } else {
        let o = head(vs);
        if al_eq(xa_air_v_op_tag(o), sym("var")) {
            let r = xa_air_opt_l_dm_add(dm, xa_air_v_op_arg1(o), d, chg);
            xa_air_opt_l_dm_mark_vars(tail(vs), d, head(r), tail(r))
        } else {
            xa_air_opt_l_dm_mark_vars(tail(vs), d, dm, chg)
        }
    }
}

/// Merge demand `d` onto all `'var` operands in `ops`; returns `(dm . changed)`.
// local
fn xa_air_opt_l_dm_mark_ops(ops: Val, d: Val, dm: Val, chg: Val) -> Val {
    if ops.is_none() {
        cons(dm, chg)
    } else {
        let o = head(ops);
        let tg = xa_air_v_op_tag(o);
        if al_eq(tg, sym("var")) {
            let r = xa_air_opt_l_dm_add(dm, xa_air_v_op_arg1(o), d, chg);
            xa_air_opt_l_dm_mark_ops(tail(ops), d, head(r), tail(r))
        } else if al_eq(tg, sym("blk-ref")) {
            let r = xa_air_opt_l_dm_mark_vars(nth(2, o), d, dm, chg);
            xa_air_opt_l_dm_mark_ops(tail(ops), d, head(r), tail(r))
        } else if (al_eq(tg, sym("sw-arm")) && pairp(nth(2, o)) && al_eq(head(nth(2, o)), sym("blk-ref"))) {
            let r = xa_air_opt_l_dm_mark_vars(nth(2, nth(2, o)), d, dm, chg);
            xa_air_opt_l_dm_mark_ops(tail(ops), d, head(r), tail(r))
        } else {
            xa_air_opt_l_dm_mark_ops(tail(ops), d, dm, chg)
        }
    }
}

/// Propagate backward bit demand across one instruction `ins`; returns `(dm . changed)`.
// local
fn xa_air_opt_l_dm_back_inst(ins: Val, valtbl: Val, dm: Val, chg: Val) -> Val {
    let dsts = xa_air_inst_dsts(ins);
    let op0 = xa_air_inst_op(ins);
    let op = (if stringp(op0) { op0 } else { op0.to_string() });
    let args = xa_air_inst_args(ins);
    let d0 = (if (pairp(dsts) && tail(dsts).is_none()) { head(dsts) } else { None });
    let dnm = (if d0.is_none() { None } else { xa_air_v_dst_name(d0) });
    let dty = (if d0.is_none() { "" } else { xa_air_v_dst_type(d0).to_string() });
    let od0 = if dnm.is_none() {
        sym("all")
    } else {
        {
            let v = dm.get(dnm);
            if v.is_none() {
                0
            } else {
                v
            }
        }
    };
    let od = if (stringp(dnm) && al_truthy(&(xa_air_opt_l_dm_has_range_p(xa_air_v_val_facts(dnm, valtbl))))) {
        sym("all")
    } else {
        od0
    };
    if dnm.is_none() {
        xa_air_opt_l_dm_mark_ops(args, sym("all"), dm, chg)
    } else if ((op == "l.fix.word") && (dty == "val") && pairp(args)) {
        let nd = (if numberp(od) { (od | 7) } else { sym("all") });
        xa_air_opt_l_dm_mark_ops(vec![nth(0, args)], nd, dm, chg)
    } else if ((op == "l.val.bits") && (dty == "i64") && pairp(args)) {
        xa_air_opt_l_dm_mark_ops(vec![nth(0, args)], od, dm, chg)
    } else if ((op == "l.select") &&
        ((dty == "i64") || (dty == "val")) &&
        pairp(args) &&
        pairp(tail(args)) &&
        pairp(tail(tail(args)))) {
        let r1 = xa_air_opt_l_dm_mark_ops(vec![nth(0, args)], sym("all"), dm, chg);
        xa_air_opt_l_dm_mark_ops(tail(args), od, head(r1), tail(r1))
    } else if (!(dty == "i64")) {
        xa_air_opt_l_dm_mark_ops(args, sym("all"), dm, chg)
    } else if ((op == "l.and") &&
        pairp(args) &&
        pairp(tail(args)) &&
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i"))) {
        let c = xa_air_v_op_arg1(nth(1, args));
        if (al_truthy(&(xa_air_opt_l_dm_fx_p(c))) && (c >= 0) && (c < xa_air_opt_l_dm_lim())) {
            let nd = (if al_eq(od, sym("all")) { c } else { (od & c) });
            xa_air_opt_l_dm_mark_ops(vec![nth(0, args)], nd, dm, chg)
        } else {
            xa_air_opt_l_dm_mark_ops(args, sym("all"), dm, chg)
        }
    } else if (((op == "l.or") || (op == "l.xor")) && pairp(args) && pairp(tail(args))) {
        xa_air_opt_l_dm_mark_ops(args, od, dm, chg)
    } else if (((op == "l.add") || (op == "l.sub") || (op == "l.mul") || (op == "l.neg")) && pairp(args)) {
        xa_air_opt_l_dm_mark_ops(args, xa_air_opt_l_dm_fill_low(od), dm, chg)
    } else if ((op == "l.shl") &&
        pairp(args) &&
        pairp(tail(args)) &&
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i"))) {
        let k = xa_air_v_op_arg1(nth(1, args));
        if (al_truthy(&(xa_air_opt_l_dm_fx_p(k))) && (k >= 0) && (k < 58) && numberp(od)) {
            xa_air_opt_l_dm_mark_ops(vec![nth(0, args)], (od >> (k & 63)), dm, chg)
        } else {
            xa_air_opt_l_dm_mark_ops(args, sym("all"), dm, chg)
        }
    } else {
        xa_air_opt_l_dm_mark_ops(args, sym("all"), dm, chg)
    }
}

/// Backward pass over instructions `i` down to `0`; returns `(dm . changed)`.
// local
fn xa_air_opt_l_dm_back_insts(insts: Val, i: Val, valtbl: Val, dm: Val, chg: Val) -> Val {
    if (i < 0) {
        cons(dm, chg)
    } else {
        let r = xa_air_opt_l_dm_back_inst(al_vec_ref(insts, i), valtbl, dm, chg);
        xa_air_opt_l_dm_back_insts(insts, al_wrap((i - 1)), valtbl, head(r), tail(r))
    }
}

/// Backward pass over blocks `b` down to `0`; returns `(dm . changed)`.
// local
fn xa_air_opt_l_dm_back_blks(blocks: Val, b: Val, valtbl: Val, dm: Val, chg: Val) -> Val {
    if (b < 0) {
        cons(dm, chg)
    } else {
        let blk = al_vec_ref(blocks, b);
        let tm = xa_air_blk_term(blk);
        let r1 = if tm.is_none() {
            cons(dm, chg)
        } else {
            xa_air_opt_l_dm_mark_ops(xa_air_term_args(tm), sym("all"), dm, chg)
        };
        let insts = xa_air_blk_insts(blk);
        let r2 = xa_air_opt_l_dm_back_insts(insts, al_wrap((insts.len() - 1)), valtbl, head(r1), tail(r1));
        xa_air_opt_l_dm_back_blks(blocks, al_wrap((b - 1)), valtbl, head(r2), tail(r2))
    }
}

/// Run backward demand propagation to fixpoint (up to `left` sweeps); returns converged map or nil if unconverged.
// local
fn xa_air_opt_l_dm_back_fix(blocks: Val, nb: Val, valtbl: Val, dm: Val, left: Val) -> Val {
    if (left <= 0) {
        None
    } else {
        let r = xa_air_opt_l_dm_back_blks(blocks, al_wrap((nb - 1)), valtbl, dm, None);
        if tail(r).is_none() {
            head(r)
        } else {
            xa_air_opt_l_dm_back_fix(blocks, nb, valtbl, head(r), al_wrap((left - 1)))
        }
    }
}

/// Find the FIRST redundant `(= (v i64) (l.and x (i M)))` in `insts[i..n-1]`; returns `(cons vnm x-op)` or nil.
/// Committing one mask removal per sweep and recomputing `lzm`/`dm` prevents simultaneous removals from invalidating each other.
// local
fn xa_air_opt_l_dm_find_one_insts(insts: Val, i: Val, n: Val, lzm: Val, dm: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(insts, i);
        let dsts = xa_air_inst_dsts(ins);
        let op0 = xa_air_inst_op(ins);
        let op = (if stringp(op0) { op0 } else { op0.to_string() });
        let args = xa_air_inst_args(ins);
        if ((op == "l.and") &&
            pairp(dsts) &&
            tail(dsts).is_none() &&
            (xa_air_v_dst_type(head(dsts)).to_string() == "i64") &&
            pairp(args) &&
            pairp(tail(args)) &&
            al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i"))) {
            let vnm = xa_air_v_dst_name(head(dsts));
            let m = xa_air_v_op_arg1(nth(1, args));
            let d = dm.get(vnm);
            if (al_truthy(&(xa_air_opt_l_dm_fx_p(m))) &&
                (m > 0) &&
                (m < xa_air_opt_l_dm_lim()) &&
                numberp(d) &&
                (d > 0) &&
                (d < xa_air_opt_l_dm_lim())) {
                let cleared = al_wrap((d - (d & m)));
                let lzx = xa_air_opt_l_dm_op_lz(nth(0, args), lzm);
                if ((cleared & lzx) == cleared) {
                    cons(vnm, nth(0, args))
                } else {
                    xa_air_opt_l_dm_find_one_insts(insts, al_wrap((i + 1)), n, lzm, dm)
                }
            } else {
                xa_air_opt_l_dm_find_one_insts(insts, al_wrap((i + 1)), n, lzm, dm)
            }
        } else {
            xa_air_opt_l_dm_find_one_insts(insts, al_wrap((i + 1)), n, lzm, dm)
        }
    }
}

/// Find the FIRST redundant mask across blocks `b..nb-1`; returns `(cons vnm x-op)` or nil.
// local
fn xa_air_opt_l_dm_find_one_blks(blocks: Val, b: Val, nb: Val, lzm: Val, dm: Val) -> Val {
    if (b >= nb) {
        None
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
        let hit = xa_air_opt_l_dm_find_one_insts(insts, 0, insts.len(), lzm, dm);
        if (!hit.is_none()) {
            hit
        } else {
            xa_air_opt_l_dm_find_one_blks(blocks, al_wrap((b + 1)), nb, lzm, dm)
        }
    }
}

/// Drop the single dead `(= (vnm ...) ...)` definition across blocks `b..nb-1` immediately after substituting `vnm -> x`.
// local
fn xa_air_opt_l_dm_drop_def_insts(insts: Val, i: Val, n: Val, vnm: Val, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let ins = al_vec_ref(insts, i);
        let dsts = xa_air_inst_dsts(ins);
        let match_p = (pairp(dsts) && (tail(dsts).is_none() && (xa_air_v_dst_name(head(dsts)) == vnm)));
        xa_air_opt_l_dm_drop_def_insts(insts, al_wrap((i + 1)), n, vnm, (if al_truthy(&(match_p)) { acc } else { cons(ins, acc) }))
    }
}

// local
fn xa_air_opt_l_dm_drop_def_blks(blocks: Val, b: Val, nb: Val, vnm: Val, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let blk = al_vec_ref(blocks, b);
        let ni = xa_air_opt_l_dm_drop_def_insts(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len(), vnm, None);
        xa_air_opt_l_dm_drop_def_blks(blocks, al_wrap((b + 1)), nb, vnm, cons(
            xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                ni,
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            ),
            acc
        ))
    }
}

/// Iterate single-mask removals up to `rem` sweeps, recomputing `lzm` and `dm` fresh after every removal.
// local
fn xa_air_opt_l_dm_elim_iter(blocks: Val, nb: Val, blkidx: Val, vt: Val, rem: Val, chg: Val) -> Val {
    if (rem <= 0) {
        cons(blocks, chg)
    } else {
        let lzm = xa_air_opt_l_dm_lz_blks(blocks, 0, nb, blkidx, vt, HashMap::new());
        let dm1 = xa_air_opt_l_dm_back_fix(blocks, nb, vt, HashMap::new(), 8);
        let hit = (if dm1.is_none() { None } else { xa_air_opt_l_dm_find_one_blks(blocks, 0, nb, lzm, dm1) });
        if hit.is_none() {
            cons(blocks, chg)
        } else {
            let rep = map_put(HashMap::new(), head(hit), tail(hit));
            let b1 = xa_air_opt_l_sl_apply_sm(blocks, 0, nb, rep, None);
            let b2 = xa_air_opt_l_dm_drop_def_blks(b1, 0, nb, head(hit), None);
            xa_air_opt_l_dm_elim_iter(b2, nb, blkidx, vt, al_wrap((rem - 1)), true)
        }
    }
}

/// Stamp `(attr tag0 t)` onto any `(l.fix.word x)` lacking `tag0` whose input `x` has proven `lz >= 7` in `lzm`.
// local
fn xa_air_opt_l_dm_tag0_insts(insts: Val, i: Val, n: Val, lzm: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        cons((if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { insts }), chg)
    } else {
        let ins = al_vec_ref(insts, i);
        let op0 = xa_air_inst_op(ins);
        let op = (if stringp(op0) { op0 } else { op0.to_string() });
        let args = xa_air_inst_args(ins);
        let at = xa_air_inst_attrs(ins);
        let add_t0 = (
            (op == "l.fix.word") &&
            (
                pairp(args) &&
                (
                    (!(al_truthy(&(xa_air_v_has_attr_p(at, "tag0"))))) &&
                    ((xa_air_opt_l_dm_op_lz(head(args), lzm) & 7) == 7)
                )
            )
        );
        let nins = if al_truthy(&(add_t0)) {
            xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                op0,
                args,
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                cons(vec!["tag0", true], at)
            )
        } else {
            ins
        };
        xa_air_opt_l_dm_tag0_insts(insts, al_wrap((i + 1)), n, lzm, cons(nins, acc), (if al_truthy(&(chg)) { chg } else { add_t0 }))
    }
}

/// Apply `xa-air-opt-l-dm-tag0-insts` across blocks `b..nb-1`; returns `(blocks1 . changed)`.
// local
fn xa_air_opt_l_dm_tag0_blks(blocks: Val, b: Val, nb: Val, lzm: Val, acc: Val, chg: Val) -> Val {
    if (b >= nb) {
        cons((if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { blocks }), chg)
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let r = xa_air_opt_l_dm_tag0_insts(insts, 0, insts.len(), lzm, None, None);
        let nblk = if al_truthy(&(tail(r))) {
            xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                head(r),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            )
        } else {
            blk
        };
        xa_air_opt_l_dm_tag0_blks(blocks, al_wrap((b + 1)), nb, lzm, cons(nblk, acc), (if al_truthy(&(chg)) { chg } else { tail(r) }))
    }
}

/// Public AIR-L pass: eliminate `i64` `l.and x (i M)` masks one-at-a-time with fresh demand/known-zero recomputation,
/// then compute fresh `lzm` on the rewritten IR before re-stamping proven `(attr tag0 t)` on `l.fix.word`.
pub fn xa_air_opt_l_demanded_mask_fn(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    if (nb <= 0) {
        fn_
    } else {
        let vt = xa_air_fn_valtbl(fn_);
        let bi = xa_air_fn_blkidx(fn_);
        let er = xa_air_opt_l_dm_elim_iter(blocks, nb, bi, vt, 64, None);
        let b1 = head(er);
        let lzm_final = xa_air_opt_l_dm_lz_blks(b1, 0, nb, bi, vt, HashMap::new());
        let t0r = xa_air_opt_l_dm_tag0_blks(b1, 0, nb, lzm_final, None, None);
        if (tail(er).is_none() && tail(t0r).is_none()) {
            fn_
        } else {
            xa_air_opt_dce_fn(xa_air_opt_rebuild_fn_bi(fn_, head(t0r), bi))
        }
    }
}

/// Check if block `blk` is a pure 3-inst fixnum type-guard (`l.val.bits p; l.and 7; l.eq 0; br c next trap`).
/// Returns `(list pnm next-id bits-inst m1-nm c2-nm)` or nil.
pub fn xa_air_opt_l_sl_fix_guard(blk: Val, blks: Val, blkidx: Val) -> Val {
    let insts = xa_air_blk_insts(blk);
    let tm = xa_air_blk_term(blk);
    if ((!(insts.len() == 3)) ||
        tm.is_none() ||
        al_truthy(&(xa_air_opt_tags_has_p(xa_air_blk_attrs(blk), "handler"))) ||
        (!(xa_air_term_op(tm).to_string() == "br"))) {
        None
    } else {
        let i0 = insts[0];
        let i1 = insts[1];
        let i2 = insts[2];
        let targs = xa_air_term_args(tm);
        if ((xa_air_inst_op(i0).to_string() == "l.val.bits") &&
            (xa_air_inst_op(i1).to_string() == "l.and") &&
            (xa_air_inst_op(i2).to_string() == "l.eq") &&
            (xa_list_len(targs) == 3) &&
            al_eq(xa_air_v_op_tag(nth(1, targs)), sym("blk-ref")) &&
            (nth(2, nth(1, targs))).is_none() &&
            al_eq(xa_air_v_op_tag(nth(2, targs)), sym("blk-ref")) &&
            (nth(2, nth(2, targs))).is_none() &&
            pairp(xa_air_inst_args(i0)) &&
            al_eq(xa_air_v_op_tag(head(xa_air_inst_args(i0))), sym("var"))) {
            let b0 = xa_air_v_dst_name(head(xa_air_inst_dsts(i0)));
            let a1 = xa_air_inst_args(i1);
            let m1 = xa_air_v_dst_name(head(xa_air_inst_dsts(i1)));
            let a2 = xa_air_inst_args(i2);
            let c2 = xa_air_v_dst_name(head(xa_air_inst_dsts(i2)));
            let tid = blkidx.get(nth(1, nth(1, targs)));
            let fid = blkidx.get(nth(1, nth(2, targs)));
            if (pairp(a1) &&
                pairp(tail(a1)) &&
                (nth(0, a1) == vec![sym("var"), b0]) &&
                (nth(1, a1) == vec![sym("imm-i"), 7]) &&
                pairp(a2) &&
                pairp(tail(a2)) &&
                (nth(0, a2) == vec![sym("var"), m1]) &&
                (nth(1, a2) == vec![sym("imm-i"), 0]) &&
                (nth(0, targs) == vec![sym("var"), c2]) &&
                numberp(tid) &&
                numberp(fid) &&
                al_truthy(&({
                    let fb = al_vec_ref(blks, fid);
                    let ft = xa_air_blk_term(fb);
                    (
                        (xa_air_blk_insts(fb).len() == 0) &&
                        ((!ft.is_none()) && (xa_air_term_op(ft).to_string() == "trap"))
                    )
                }))) {
                vec![xa_air_v_op_arg1(head(xa_air_inst_args(i0))), tid, i0, m1, c2]
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// True when none of the dropped peeled-guard temporary SSA names in `drops` are referenced by `insts` or `rv`.
// local
fn xa_air_opt_l_sl_drops_unused_p(drops: Val, insts: Val, rv: Val) -> Val {
    if drops.is_none() {
        true
    } else if (al_truthy(&(xa_air_opt_l_ic_ops_use_p(vec![rv], head(drops)))) ||
        al_truthy(&(xa_air_opt_l_ic_vec_uses_p(insts, 0, insts.len(), head(drops))))) {
        None
    } else {
        xa_air_opt_l_sl_drops_unused_p(tail(drops), insts, rv)
    }
}

/// Walk linear fixnum entry-guard blocks from `bid` to a single pure straight-line body block.
/// Returns `(list body-blk guarded-pnames-set hoisted-bits-insts-fwd)` or nil.
// local
fn xa_air_opt_l_sl_peel_guards(bid: Val, blks: Val, blkidx: Val, left: Val, gp_m: Val, bits_acc: Val, drops: Val) -> Val {
    if (left <= 0) {
        None
    } else {
        let blk = al_vec_ref(blks, bid);
        let rv = xa_air_opt_l_ic_ret1(blk);
        if (!rv.is_none()) {
            let insts = xa_air_blk_insts(blk);
            if ((insts.len() <= 280) &&
                al_eq(xa_air_v_op_tag(rv), sym("var")) &&
                (!(al_truthy(&(xa_air_opt_tags_has_p(xa_air_blk_attrs(blk), "handler"))))) &&
                al_truthy(&(xa_air_opt_l_ic_arm_ok_p(insts, 0, insts.len()))) &&
                al_truthy(&(xa_air_opt_l_sl_drops_unused_p(drops, insts, rv)))) {
                vec![blk, gp_m, reverse(bits_acc)]
            } else {
                None
            }
        } else {
            let g = xa_air_opt_l_sl_fix_guard(blk, blks, blkidx);
            if g.is_none() {
                None
            } else {
                xa_air_opt_l_sl_peel_guards(nth(1, g), blks, blkidx, al_wrap((left - 1)), map_put(gp_m, nth(0, g), true), cons(nth(2, g), bits_acc), cons(nth(3, g), cons(nth(4, g), drops)))
            }
        }
    }
}

/// True when fact list `fs` contains only `"fix"` and/or `("range" lo hi)` facts (never var-referencing facts like `len-of`).
/// Allow `"fix"`, `(range lo hi)`, `(len-is K)`, and `(kind T)` facts on loop-splice candidates.
// local
fn xa_air_opt_l_sl_facts_ok_p(fs: Val) -> Val {
    if fs.is_none() {
        true
    } else if (head(fs).to_string() == "fix") {
        xa_air_opt_l_sl_facts_ok_p(tail(fs))
    } else if (pairp(head(fs)) &&
        (head(head(fs)).to_string() == "range") &&
        pairp(tail(head(fs))) &&
        pairp(tail(tail(head(fs)))) &&
        numberp(nth(1, head(fs))) &&
        numberp(nth(2, head(fs)))) {
        xa_air_opt_l_sl_facts_ok_p(tail(fs))
    } else if (pairp(head(fs)) &&
        (head(head(fs)).to_string() == "len-is") &&
        pairp(tail(head(fs))) &&
        tail(tail(head(fs))).is_none() &&
        numberp(nth(1, head(fs)))) {
        xa_air_opt_l_sl_facts_ok_p(tail(fs))
    } else if (pairp(head(fs)) &&
        (head(head(fs)).to_string() == "kind") &&
        pairp(tail(head(fs))) &&
        tail(tail(head(fs))).is_none()) {
        xa_air_opt_l_sl_facts_ok_p(tail(fs))
    } else {
        None
    }
}

/// Seed `gp-m` with every parameter in `ps` that carries `"fix"`, returning `'reject` on any non-fix/non-range fact.
// local
fn xa_air_opt_l_sl_seed_param_fix(ps: Val, gp_m: Val) -> Val {
    if ps.is_none() {
        gp_m
    } else {
        let p = head(ps);
        let fs = xa_air_v_param_facts(p);
        if fs.is_none() {
            xa_air_opt_l_sl_seed_param_fix(tail(ps), gp_m)
        } else if al_truthy(&(xa_air_opt_l_sl_facts_ok_p(fs))) {
            xa_air_opt_l_sl_seed_param_fix(tail(ps), if al_truthy(&(xa_air_v_has_fact_p(fs, "fix"))) {
                map_put(gp_m, xa_air_v_param_name(p), true)
            } else {
                gp_m
            })
        } else {
            sym("reject")
        }
    }
}

/// True when every parameter in `ps` carries only plain, `(fix)`, or `(range lo hi)` facts.
// local
fn xa_air_opt_l_sl_params_fix_only_p(ps: Val) -> Val {
    (!(al_eq(xa_air_opt_l_sl_seed_param_fix(ps, HashMap::new()), sym("reject"))))
}

/// Collect `l.fix.word` and fixnum `h.const` definitions across `insts[i..n-1]` into `gp`.
// local
fn xa_air_opt_l_sl_fix_insts(insts: Val, i: Val, n: Val, gp: Val) -> Val {
    if (i >= n) {
        gp
    } else {
        let ins = al_vec_ref(insts, i);
        let op0 = xa_air_inst_op(ins);
        let op = (if stringp(op0) { op0 } else { op0.to_string() });
        let dsts = xa_air_inst_dsts(ins);
        let args = xa_air_inst_args(ins);
        let d0 = (if (pairp(dsts) && tail(dsts).is_none()) { head(dsts) } else { None });
        let dnm = (if d0.is_none() { None } else { xa_air_v_dst_name(d0) });
        let is_fx = if stringp(dnm) {
            if (op == "l.fix.word") {
                true
            } else {
                if (op == "h.const") {
                    if pairp(args) {
                        if al_eq(xa_air_v_op_tag(head(args)), sym("imm-i")) {
                            if numberp(xa_air_v_op_arg1(head(args))) {
                                xa_air_l_fixnum_fits(xa_air_v_op_arg1(head(args)))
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
            }
        } else {
            None
        };
        xa_air_opt_l_sl_fix_insts(insts, al_wrap((i + 1)), n, (if al_truthy(&(is_fx)) { map_put(gp, dnm, true) } else { gp }))
    }
}

/// Collect `l.fix.word` and fixnum `h.const` definitions across `blks[b..nb-1]` into `gp`.
// local
fn xa_air_opt_l_sl_fix_blks(blks: Val, b: Val, nb: Val, gp: Val) -> Val {
    if (b >= nb) {
        gp
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blks, b));
        xa_air_opt_l_sl_fix_blks(blks, al_wrap((b + 1)), nb, xa_air_opt_l_sl_fix_insts(insts, 0, insts.len(), gp))
    }
}

/// Candidate descriptor `(list fn body-blk gp-m bits-insts)` for a straight-line pure helper, or nil.
// local
fn xa_air_opt_l_sl_cand_desc(fn_: Val) -> Val {
    let blks = xa_air_fn_blocks(fn_);
    let nb = blks.len();
    let vt = xa_air_fn_valtbl(fn_);
    if ((nb <= 0) ||
        (!mapp(xa_air_fn_blkidx(fn_))) ||
        (!mapp(vt)) ||
        (!(xa_air_fn_caps(fn_) == 0)) ||
        al_truthy(&(xa_air_opt_h_inline_fn_forbidden_attr_p(fn_))) ||
        (!(al_truthy(&(xa_air_opt_h_inline_params_ok_p(xa_air_fn_params(fn_), vt))))) ||
        (!(xa_list_len(xa_air_fn_rets(fn_)) == 1))) {
        None
    } else {
        let ep = xa_air_blk_params(blks[0]);
        let bps = (if ep.is_none() { xa_air_fn_params(fn_) } else { ep });
        let gp0 = xa_air_opt_l_sl_seed_param_fix(bps, HashMap::new());
        if al_eq(gp0, sym("reject")) {
            None
        } else {
            let r = xa_air_opt_l_sl_peel_guards(0, blks, xa_air_fn_blkidx(fn_), 8, gp0, None, None);
            if r.is_none() {
                None
            } else {
                vec![fn_, nth(0, r), nth(1, r), nth(2, r)]
            }
        }
    }
}

/// Index pure straight-line helpers (incl. guarded `ffi-export` helpers) by function name.
// local
fn xa_air_opt_l_sl_collect(fns: Val, m: Val) -> Val {
    if fns.is_none() {
        m
    } else {
        let d = xa_air_opt_l_sl_cand_desc(head(fns));
        xa_air_opt_l_sl_collect(tail(fns), (if d.is_none() { m } else { map_put(m, xa_air_fn_name(head(fns)).to_string(), d) }))
    }
}

/// Check that every caller argument's type in `caller-vt` matches its corresponding callee parameter type.
// local
fn xa_air_opt_l_sl_args_ty_ok_p(ps: Val, args: Val, caller_vt: Val) -> Val {
    if (ps.is_none() && args.is_none()) {
        true
    } else if (ps.is_none() || args.is_none()) {
        None
    } else {
        let aty = xa_air_v_op_type(head(args), caller_vt);
        if ((!aty.is_none()) && (aty.to_string() == xa_air_v_param_type(head(ps)).to_string())) {
            xa_air_opt_l_sl_args_ty_ok_p(tail(ps), tail(args), caller_vt)
        } else {
            None
        }
    }
}

/// Walk linear single-pred entry fixnum guards of a caller function to collect entry-proved fixnum params.
// local
fn xa_air_opt_l_sl_entry_fix_walk(bid: Val, blks: Val, blkidx: Val, ic: Val, seen: Val, left: Val, fm: Val) -> Val {
    if ((left <= 0) || seen.contains_key(bid)) {
        fm
    } else {
        let g = xa_air_opt_l_sl_fix_guard(al_vec_ref(blks, bid), blks, blkidx);
        if g.is_none() {
            fm
        } else {
            let nid = nth(1, g);
            if ((nid == 0) || (!(ic.get(nid) == 1))) {
                fm
            } else {
                xa_air_opt_l_sl_entry_fix_walk(nid, blks, blkidx, ic, map_put(seen, bid, true), al_wrap((left - 1)), map_put(fm, nth(0, g), true))
            }
        }
    }
}

/// Collect vars in `insts[i..n-1]` statically known to hold tagged fixnums (`l.fix.word`, integer `h.const`, or `l.select`).
// local
fn xa_air_opt_l_sl_insts_fix(insts: Val, i: Val, n: Val, fm: Val) -> Val {
    if (i >= n) {
        fm
    } else {
        let ins = al_vec_ref(insts, i);
        let dsts = xa_air_inst_dsts(ins);
        if (!(pairp(dsts) && tail(dsts).is_none())) {
            xa_air_opt_l_sl_insts_fix(insts, al_wrap((i + 1)), n, fm)
        } else {
            let dn = xa_air_v_dst_name(head(dsts));
            let op0 = xa_air_inst_op(ins);
            let op = (if stringp(op0) { op0 } else { op0.to_string() });
            let args = xa_air_inst_args(ins);
            let is_fx = (if (op == "l.fix.word") { true } else { (if ((op == "h.const") &&
                pairp(args) &&
                al_eq(xa_air_v_op_tag(head(args)), sym("imm-i")) &&
                al_truthy(&({
                    let k = xa_air_v_op_arg1(head(args));
                    (numberp(k) && ((!f64p(k)) && ((k >= -1152921504606846976) && (k <= 1152921504606846975))))
                }))) { true } else { (if ((op == "l.select") &&
                (xa_list_len(args) == 3) &&
                al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) &&
                fm.contains_key(xa_air_v_op_arg1(nth(1, args))) &&
                al_eq(xa_air_v_op_tag(nth(2, args)), sym("var")) &&
                fm.contains_key(xa_air_v_op_arg1(nth(2, args)))) { true } else { None }) }) });
            xa_air_opt_l_sl_insts_fix(insts, al_wrap((i + 1)), n, (if al_truthy(&(is_fx)) { map_put(fm, dn, true) } else { fm }))
        }
    }
}

/// Sweep all blocks `b..nb-1` to collect known-fixnum SSA vars into `fm`.
// local
fn xa_air_opt_l_sl_blks_fix(blks: Val, b: Val, nb: Val, fm: Val) -> Val {
    if (b >= nb) {
        fm
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blks, b));
        xa_air_opt_l_sl_blks_fix(blks, al_wrap((b + 1)), nb, xa_air_opt_l_sl_insts_fix(insts, 0, insts.len(), fm))
    }
}

/// Build caller known-fixnum var map (entry-guarded params when no catch handler exists + `l.fix.word` + int `h.const` + `l.select`).
/// Note: `xa-air-opt-l-sl-fix-guard` requires every failure edge to be an empty 0-inst `(trap ...)` block with 0 successors,
/// and each peeled guard block has strictly 3 pure ALU ops (0 calls), so every call in `fn` is strictly dominated by all peeled guards.
// local
fn xa_air_opt_l_sl_caller_fix_map(fn_: Val, blks: Val, nb: Val) -> Val {
    let bi = xa_air_fn_blkidx(fn_);
    let ic = xa_air_opt_l_ic_incnts(blks, 0, nb, bi, HashMap::new());
    let __th_1 = if ((nb > 0) && (!(al_truthy(&(xa_air_opt_has_handler_p(blks, 0, nb)))))) {
        xa_air_opt_l_sl_entry_fix_walk(0, blks, bi, ic, HashMap::new(), 8, HashMap::new())
    } else {
        HashMap::new()
    };
    let __th_2 = xa_air_opt_l_sl_blks_fix(blks, 0, nb, __th_1);
    xa_air_opt_l_sl_blks_fix(blks, 0, nb, __th_2)
}

/// Check that every guarded or `(fix)`-annotated parameter in `gp-m` receives a caller argument proven `fix` in `caller-vt` or `caller-fm`.
// local
fn xa_air_opt_l_sl_args_fix_p(ps: Val, args: Val, gp_m: Val, caller_vt: Val, caller_fm: Val) -> Val {
    if (ps.is_none() || args.is_none()) {
        true
    } else if gp_m.contains_key(xa_air_v_param_name(head(ps))) {
        if (al_eq(xa_air_v_op_tag(head(args)), sym("var")) &&
            al_truthy(&({
                let an = xa_air_v_op_arg1(head(args));
                if caller_fm.contains_key(an) {
                    true
                } else {
                    xa_air_v_has_fact_p(xa_air_v_val_facts(an, caller_vt), "fix")
                }
            }))) {
            xa_air_opt_l_sl_args_fix_p(tail(ps), tail(args), gp_m, caller_vt, caller_fm)
        } else {
            None
        }
    } else {
        xa_air_opt_l_sl_args_fix_p(tail(ps), tail(args), gp_m, caller_vt, caller_fm)
    }
}

/// Substitute one AIR operand through var-replacement map `sm` (var-name -> operand).
// local
fn xa_air_opt_l_sl_sub_op(o: Val, sm: Val) -> Val {
    let tg = xa_air_v_op_tag(o);
    if al_eq(tg, sym("var")) {
        let h = sm.get(xa_air_v_op_arg1(o));
        if h.is_none() {
            o
        } else {
            h
        }
    } else if al_eq(tg, sym("blk-ref")) {
        vec![sym("blk-ref"), nth(1, o), xa_air_opt_l_sl_sub_ops(nth(2, o), sm, None)]
    } else if (al_eq(tg, sym("sw-arm")) && pairp(nth(2, o)) && al_eq(head(nth(2, o)), sym("blk-ref"))) {
        let br = nth(2, o);
        vec![
            sym("sw-arm"),
            nth(1, o),
            vec![sym("blk-ref"), nth(1, br), xa_air_opt_l_sl_sub_ops(nth(2, br), sm, None)]
        ]
    } else {
        o
    }
}

/// Substitute an operand list through `sm`.
// local
fn xa_air_opt_l_sl_sub_ops(ops: Val, sm: Val, acc: Val) -> Val {
    if ops.is_none() {
        reverse(acc)
    } else {
        xa_air_opt_l_sl_sub_ops(tail(ops), sm, cons(xa_air_opt_l_sl_sub_op(head(ops), sm), acc))
    }
}

/// Seed parameter substitution map `p_i -> arg_i`.
// local
fn xa_air_opt_l_sl_bind_params(ps: Val, args: Val, sm: Val) -> Val {
    if (ps.is_none() || args.is_none()) {
        sm
    } else {
        xa_air_opt_l_sl_bind_params(tail(ps), tail(args), map_put(sm, xa_air_v_param_name(head(ps)), head(args)))
    }
}

/// Splice renamed callee instructions `i..n-1` onto `acc`, extending local rename map `lm`.
// local
fn xa_air_opt_l_sl_splice(cinsts: Val, i: Val, n: Val, pfx: Val, lm: Val, acc: Val) -> Val {
    if (i >= n) {
        cons(acc, lm)
    } else {
        let ins = al_vec_ref(cinsts, i);
        let d0 = head(xa_air_inst_dsts(ins));
        let onm = xa_air_v_dst_name(d0);
        let nnm = concat(pfx, onm);
        let nargs = xa_air_opt_l_sl_sub_ops(xa_air_inst_args(ins), lm, None);
        let nins = xa_air_mk_inst(
            vec![vec![nnm, xa_air_v_dst_type(d0)]],
            xa_air_inst_op(ins),
            nargs,
            xa_air_inst_facts(ins),
            xa_air_inst_src(ins),
            xa_air_inst_attrs(ins)
        );
        xa_air_opt_l_sl_splice(cinsts, al_wrap((i + 1)), n, pfx, map_put(lm, onm, vec![sym("var"), nnm]), cons(nins, acc))
    }
}

/// Splice renamed callee list instructions onto `acc`, extending local rename map `lm`.
// local
fn xa_air_opt_l_sl_splice_list(xs: Val, pfx: Val, lm: Val, acc: Val) -> Val {
    if xs.is_none() {
        cons(acc, lm)
    } else {
        let ins = head(xs);
        let d0 = head(xa_air_inst_dsts(ins));
        let onm = xa_air_v_dst_name(d0);
        let nnm = concat(pfx, onm);
        let nargs = xa_air_opt_l_sl_sub_ops(xa_air_inst_args(ins), lm, None);
        let nins = xa_air_mk_inst(
            vec![vec![nnm, xa_air_v_dst_type(d0)]],
            xa_air_inst_op(ins),
            nargs,
            xa_air_inst_facts(ins),
            xa_air_inst_src(ins),
            xa_air_inst_attrs(ins)
        );
        xa_air_opt_l_sl_splice_list(tail(xs), pfx, map_put(lm, onm, vec![sym("var"), nnm]), cons(nins, acc))
    }
}

/// True when no key in `ks` starts with string prefix `pfx`.
// local
fn xa_air_opt_l_sl_pfx_free_keys_p(ks: Val, pfx: Val, plen: Val) -> Val {
    if ks.is_none() {
        true
    } else if al_truthy(&({
        let k = head(ks);
        if stringp(k) {
            (if (k.len() >= plen) { string_eq_at(k, 0, pfx) } else { None })
        } else {
            None
        }
    })) {
        None
    } else {
        xa_air_opt_l_sl_pfx_free_keys_p(tail(ks), pfx, plen)
    }
}

/// Choose a fresh prefix `<base><k>_` guaranteed unused as a prefix of any SSA var or block label in `fn`.
// local
fn xa_air_opt_l_sl_fresh_pfx(base: Val, vks: Val, bks: Val, k: Val) -> Val {
    let pfx = concat(base, concat(k.to_string(), "_"));
    if (al_truthy(&(xa_air_opt_l_sl_pfx_free_keys_p(vks, pfx, pfx.len()))) &&
        al_truthy(&(xa_air_opt_l_sl_pfx_free_keys_p(bks, pfx, pfx.len())))) {
        pfx
    } else {
        xa_air_opt_l_sl_fresh_pfx(base, vks, bks, al_wrap((k + 1)))
    }
}

/// True when a direct `call`/`call.u` instruction has no attributes or ownership facts blocking AIR-L splicing
/// (a `(ret-guard "fix")` attr is allowed iff the callee's return value is independently proved `"fix"` at the splice site).
// local
fn xa_air_opt_l_sl_call_attrs_ok_p(ins: Val, caller_vt: Val) -> Val {
    let attrs = xa_air_inst_attrs(ins);
    let facts = xa_air_inst_facts(ins);
    let rg = xa_air_v_get_attr(attrs, "ret-guard");
    (
        (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "noinline"))))) &&
        (
            (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "cap"))))) &&
            (
                (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "caps"))))) &&
                (
                    (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "abi"))))) &&
                    (
                        (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "handler"))))) &&
                        (
                            (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "safepoint"))))) &&
                            (
                                (rg.is_none() || (tail(rg) == "fix")) &&
                                (
                                    (!(al_truthy(&(xa_air_v_has_fact_p(facts, "unique"))))) &&
                                    (
                                        (!(al_truthy(&(xa_air_v_has_fact_p(facts, "consuming"))))) &&
                                        (!(al_truthy(&(xa_air_opt_h_inline_dsts_unique_p(xa_air_inst_dsts(ins), caller_vt)))))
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

/// True when any parameter in `ps` carries declared AIR facts that caller arguments must cover.
// local
fn xa_air_opt_l_sl_params_have_facts_p(ps: Val) -> Val {
    if ps.is_none() {
        None
    } else if (!xa_air_v_param_facts(head(ps)).is_none()) {
        true
    } else {
        xa_air_opt_l_sl_params_have_facts_p(tail(ps))
    }
}

/// Tighten `[lo . hi]` range `r` of var `vn` using dominating single-pred branch bounds `(lo-m . hi-m)` in `dom-b`.
// local
fn xa_air_opt_l_sl_apply_dom_b(vn: Val, r: Val, dom_b: Val) -> Val {
    if (r.is_none() || dom_b.is_none()) {
        r
    } else {
        let lo_m = head(dom_b);
        let hi_m = tail(dom_b);
        let lo0 = head(r);
        let hi0 = tail(r);
        let lo1 = if lo_m.contains_key(vn) {
            {
                let dl = lo_m.get(vn);
                if (dl > lo0) {
                    dl
                } else {
                    lo0
                }
            }
        } else {
            lo0
        };
        let hi1 = if hi_m.contains_key(vn) {
            {
                let dh = hi_m.get(vn);
                if (dh < hi0) {
                    dh
                } else {
                    hi0
                }
            }
        } else {
            hi0
        };
        if (lo1 <= hi1) {
            cons(lo1, hi1)
        } else {
            r
        }
    }
}

/// Extract proven `[lo . hi]` untagged fixnum range from a leaf `i64` bits operand (`l.val.bits` or `imm-i` mult-of-8).
// local
fn xa_air_opt_l_sl_bits_leaf(opnd: Val, valtbl: Val, blocks: Val, dom_b: Val) -> Val {
    let tg = xa_air_v_op_tag(opnd);
    if al_eq(tg, sym("imm-i")) {
        let k = xa_air_v_op_arg1(opnd);
        if (numberp(k) && (!f64p(k)) && (al_mod(k, 8) == 0) && al_truthy(&(xa_air_opt_l_af_s60_p(k)))) {
            cons(al_div(k, 8), al_div(k, 8))
        } else {
            None
        }
    } else if al_eq(tg, sym("var")) {
        let ve = xa_air_v_val_entry(xa_air_v_op_arg1(opnd), valtbl);
        let b = (if ve.is_none() { -1 } else { nth(3, ve) });
        let idx = (if ve.is_none() { -1 } else { nth(4, ve) });
        if (!(numberp(b) && (b >= 0) && numberp(idx) && (idx >= 0))) {
            None
        } else {
            let ins = al_vec_ref(xa_air_blk_insts(al_vec_ref(blocks, b)), idx);
            let op = xa_air_inst_op(ins).to_string();
            let as_ = xa_air_inst_args(ins);
            if ((op == "l.val.bits") && pairp(as_) && al_eq(xa_air_v_op_tag(head(as_)), sym("var"))) {
                let vn = xa_air_v_op_arg1(head(as_));
                xa_air_opt_l_sl_apply_dom_b(vn, xa_air_opt_kb_param_rng(xa_air_v_val_facts(vn, valtbl)), dom_b)
            } else {
                None
            }
        }
    } else {
        None
    }
}

/// Extract proven `[lo . hi]` untagged fixnum range from a leaf or `l.add`/`l.sub` of two leaf `i64` bits operands.
// local
fn xa_air_opt_l_sl_bits_range(opnd: Val, valtbl: Val, blocks: Val, dom_b: Val) -> Val {
    let r0 = xa_air_opt_l_sl_bits_leaf(opnd, valtbl, blocks, dom_b);
    if pairp(r0) {
        r0
    } else if (!(al_eq(xa_air_v_op_tag(opnd), sym("var")))) {
        None
    } else {
        let ve = xa_air_v_val_entry(xa_air_v_op_arg1(opnd), valtbl);
        let b = (if ve.is_none() { -1 } else { nth(3, ve) });
        let idx = (if ve.is_none() { -1 } else { nth(4, ve) });
        if (!(numberp(b) && (b >= 0) && numberp(idx) && (idx >= 0))) {
            None
        } else {
            let ins = al_vec_ref(xa_air_blk_insts(al_vec_ref(blocks, b)), idx);
            let op = xa_air_inst_op(ins).to_string();
            let as_ = xa_air_inst_args(ins);
            if (((op == "l.add") || (op == "l.sub")) && (xa_list_len(as_) == 2)) {
                let r1 = xa_air_opt_l_sl_bits_leaf(nth(0, as_), valtbl, blocks, dom_b);
                let r2 = xa_air_opt_l_sl_bits_leaf(nth(1, as_), valtbl, blocks, dom_b);
                if (pairp(r1) && pairp(r2)) {
                    let nlo = (if (op == "l.add") { (head(r1) + head(r2)) } else { (head(r1) - tail(r2)) });
                    let nhi = (if (op == "l.add") { (tail(r1) + tail(r2)) } else { (tail(r1) - head(r2)) });
                    if (al_truthy(&(xa_air_opt_l_af_s60_p(nlo))) && al_truthy(&(xa_air_opt_l_af_s60_p(nhi)))) {
                        cons(nlo, nhi)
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
}

/// Extract proven `[lo . hi]` fixnum range from constant `h.const`/`imm-i`, `l.fix.word (l.and _ (i 8*m))`,
/// or `l.fix.word` of ranged `l.val.bits` / `l.add`/`l.sub` expression (tightened by `dom-b`), or nil.
// local
fn xa_air_opt_l_sl_arg_range_leaf(a: Val, valtbl: Val, blocks: Val, dom_b: Val) -> Val {
    if (al_eq(xa_air_v_op_tag(a), sym("imm-i")) &&
        al_truthy(&(xa_air_opt_l_af_s60_p(xa_air_v_op_arg1(a))))) {
        cons(xa_air_v_op_arg1(a), xa_air_v_op_arg1(a))
    } else if al_eq(xa_air_v_op_tag(a), sym("var")) {
        let an = xa_air_v_op_arg1(a);
        let pr = xa_air_opt_l_sl_apply_dom_b(an, xa_air_opt_kb_param_rng(xa_air_v_val_facts(an, valtbl)), dom_b);
        if pairp(pr) {
            pr
        } else {
            let ve = xa_air_v_val_entry(an, valtbl);
            let b = (if ve.is_none() { -1 } else { nth(3, ve) });
            let idx = (if ve.is_none() { -1 } else { nth(4, ve) });
            if (numberp(b) && (b >= 0) && numberp(idx) && (idx >= 0)) {
                let ins = al_vec_ref(xa_air_blk_insts(al_vec_ref(blocks, b)), idx);
                let op = xa_air_inst_op(ins).to_string();
                let as_ = xa_air_inst_args(ins);
                if ((op == "h.const") &&
                    pairp(as_) &&
                    al_eq(xa_air_v_op_tag(head(as_)), sym("imm-i")) &&
                    al_truthy(&(xa_air_opt_l_af_s60_p(xa_air_v_op_arg1(head(as_)))))) {
                    cons(xa_air_v_op_arg1(head(as_)), xa_air_v_op_arg1(head(as_)))
                } else if ((op == "l.fix.word") && pairp(as_) && al_eq(xa_air_v_op_tag(head(as_)), sym("var"))) {
                    let br = xa_air_opt_l_sl_bits_range(head(as_), valtbl, blocks, dom_b);
                    if pairp(br) {
                        br
                    } else {
                        let ve2 = xa_air_v_val_entry(xa_air_v_op_arg1(head(as_)), valtbl);
                        let b2 = (if ve2.is_none() { -1 } else { nth(3, ve2) });
                        let i2 = (if ve2.is_none() { -1 } else { nth(4, ve2) });
                        if (numberp(b2) && (b2 >= 0) && numberp(i2) && (i2 >= 0)) {
                            let in2 = al_vec_ref(xa_air_blk_insts(al_vec_ref(blocks, b2)), i2);
                            let vi = if (xa_air_inst_op(in2).to_string() == "l.and") {
                                xa_air_opt_l_af_var_imm(xa_air_inst_args(in2))
                            } else {
                                None
                            };
                            if ((!vi.is_none()) && al_truthy(&(xa_air_opt_l_af_u60_p(tail(vi)))) && (al_mod(tail(vi), 8) == 0)) {
                                cons(0, al_div(tail(vi), 8))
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
            } else {
                None
            }
        }
    } else {
        None
    }
}

/// Extend `xa-air-opt-l-sl-arg-range-leaf` by one `l.select` join (`min(lo1, lo2) .. max(hi1, hi2)`).
// local
fn xa_air_opt_l_sl_arg_range_dh(a: Val, valtbl: Val, blocks: Val, dom_hi: Val) -> Val {
    let r0 = xa_air_opt_l_sl_arg_range_leaf(a, valtbl, blocks, dom_hi);
    if (!r0.is_none()) {
        r0
    } else if (!(al_eq(xa_air_v_op_tag(a), sym("var")))) {
        None
    } else {
        let ve = xa_air_v_val_entry(xa_air_v_op_arg1(a), valtbl);
        let b = (if ve.is_none() { -1 } else { nth(3, ve) });
        let idx = (if ve.is_none() { -1 } else { nth(4, ve) });
        if (!(numberp(b) && (b >= 0) && numberp(idx) && (idx >= 0))) {
            None
        } else {
            let ins = al_vec_ref(xa_air_blk_insts(al_vec_ref(blocks, b)), idx);
            let as_ = xa_air_inst_args(ins);
            if ((xa_air_inst_op(ins).to_string() == "l.select") && (xa_list_len(as_) == 3)) {
                let r1 = xa_air_opt_l_sl_arg_range_leaf(nth(1, as_), valtbl, blocks, dom_hi);
                let r2 = xa_air_opt_l_sl_arg_range_leaf(nth(2, as_), valtbl, blocks, dom_hi);
                if ((!r1.is_none()) && (!r2.is_none())) {
                    cons(
                        (if (head(r1) < head(r2)) { head(r1) } else { head(r2) }),
                        (if (tail(r1) > tail(r2)) { tail(r1) } else { tail(r2) })
                    )
                } else {
                    None
                }
            } else {
                None
            }
        }
    }
}

// local
fn xa_air_opt_l_sl_arg_range(a: Val, valtbl: Val, blocks: Val) -> Val {
    xa_air_opt_l_sl_arg_range_dh(a, valtbl, blocks, None)
}

/// True when every fact in `need` is covered by `caller-fm` (`"fix"`), proven range `cr` (`(range lo hi)`/`"fix"`), or `caller-vt`.
// local
fn xa_air_opt_l_sl_need_covered_p(need: Val, a: Val, bp: Val, caller_vt: Val, caller_blks: Val, caller_fm: Val, cr: Val) -> Val {
    if need.is_none() {
        true
    } else {
        let f = head(need);
        if (((f == "fix") &&
                ((!cr.is_none()) ||
                    (al_eq(xa_air_v_op_tag(a), sym("var")) && caller_fm.contains_key(xa_air_v_op_arg1(a))))) ||
            ((!cr.is_none()) &&
                pairp(f) &&
                (head(f).to_string() == "range") &&
                (xa_list_len(f) == 3) &&
                numberp(nth(1, f)) &&
                numberp(nth(2, f)) &&
                (head(cr) >= nth(1, f)) &&
                (tail(cr) <= nth(2, f))) ||
            (al_eq(xa_air_v_op_tag(a), sym("var")) &&
                al_truthy(&(xa_air_opt_licm_facts_sub_p(vec![f], xa_air_v_val_facts(xa_air_v_op_arg1(a), caller_vt)))))) {
            xa_air_opt_l_sl_need_covered_p(tail(need), a, bp, caller_vt, caller_blks, caller_fm, cr)
        } else {
            None
        }
    }
}

/// Verify caller arguments cover callee parameter facts (with optional dominating-guard `dom-hi` range tightening).
// local
fn xa_air_opt_l_sl_args_facts_ok_dh(cargs: Val, bps: Val, caller_vt: Val, caller_blks: Val, caller_fm: Val, dom_hi: Val) -> Val {
    if (cargs.is_none() || bps.is_none()) {
        (cargs.is_none() && bps.is_none())
    } else {
        let a = head(cargs);
        let bp = head(bps);
        let need = xa_air_v_param_facts(bp);
        let aty = xa_air_v_op_type(a, caller_vt);
        let pty = xa_air_v_param_type(bp);
        let cr = if need.is_none() {
            None
        } else {
            xa_air_opt_l_sl_arg_range_dh(a, caller_vt, caller_blks, dom_hi)
        };
        if ((!aty.is_none()) &&
            al_truthy(&(xa_air_type_eq_p(aty, pty))) &&
            (need.is_none() ||
                al_truthy(&(xa_air_opt_ll_args_ok_p(vec![a], vec![bp], caller_vt, caller_blks))) ||
                al_truthy(&(xa_air_opt_l_sl_need_covered_p(need, a, bp, caller_vt, caller_blks, caller_fm, cr))))) {
            xa_air_opt_l_sl_args_facts_ok_dh(tail(cargs), tail(bps), caller_vt, caller_blks, caller_fm, dom_hi)
        } else {
            None
        }
    }
}

// local
fn xa_air_opt_l_sl_args_facts_ok_p(cargs: Val, bps: Val, caller_vt: Val, caller_blks: Val, caller_fm: Val) -> Val {
    xa_air_opt_l_sl_args_facts_ok_dh(cargs, bps, caller_vt, caller_blks, caller_fm, None)
}

/// Verify caller arguments cover callee parameter facts (when any parameter declares facts).
// local
fn xa_air_opt_l_sl_pfs_ok_p(bps: Val, cargs: Val, caller_vt: Val, caller_blks: Val, caller_fm: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_l_sl_params_have_facts_p(bps)))) {
        true
    } else {
        xa_air_opt_l_sl_args_facts_ok_p(cargs, bps, caller_vt, caller_blks, caller_fm)
    }
}

/// True when `need` destination facts on a call are covered by the callee's return operand or its substituted caller var.
// local
fn xa_air_opt_l_sl_ret_facts_ok_p(need: Val, rv_cal: Val, rv_sub: Val, callee: Val, caller_vt: Val) -> Val {
    let callee_vt = xa_air_fn_valtbl(callee);
    let cblks = xa_air_fn_blocks(callee);
    if need.is_none() {
        true
    } else if (al_eq(xa_air_v_op_tag(rv_cal), sym("var")) &&
        al_truthy(&(xa_air_opt_l_sl_need_covered_p(need, rv_cal, None, callee_vt, cblks, xa_air_opt_l_sl_caller_fix_map(callee, cblks, cblks.len()), xa_air_opt_l_sl_arg_range(rv_cal, callee_vt, cblks))))) {
        true
    } else if (al_eq(xa_air_v_op_tag(rv_sub), sym("var")) &&
        al_truthy(&(xa_air_opt_licm_facts_sub_p(need, xa_air_v_val_facts(xa_air_v_op_arg1(rv_sub), caller_vt))))) {
        true
    } else {
        None
    }
}

/// Scan one block's instructions `i..n-1`, splicing calls to straight-line pure helpers in `cands`.
// local
fn xa_air_opt_l_sl_blk_insts(insts: Val, i: Val, n: Val, cands: Val, self_nm: Val, caller_vt: Val, caller_blks: Val, caller_fm: Val, max_sz: Val, pfx0: Val, sm: Val, cnt: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        vec![xa_air_list_to_vec(reverse(acc)), sm, cnt, chg, caller_fm]
    } else {
        let ins = al_vec_ref(insts, i);
        let op0 = xa_air_inst_op(ins);
        let op = (if stringp(op0) { op0 } else { op0.to_string() });
        let dsts = xa_air_inst_dsts(ins);
        let args = xa_air_inst_args(ins);
        let cal_nm = if (((op == "call") || (op == "call.u")) &&
                pairp(dsts) &&
                tail(dsts).is_none() &&
                pairp(args) &&
                al_truthy(&(xa_air_opt_l_sl_call_attrs_ok_p(ins, caller_vt)))) {
            xa_air_v_callee_name(args)
        } else {
            None
        };
        let desc = (if (stringp(cal_nm) && (!(cal_nm == self_nm))) { cands.get(cal_nm) } else { None });
        let callee = (if desc.is_none() { None } else { nth(0, desc) });
        let cargs = (if desc.is_none() { None } else { xa_air_opt_l_sl_sub_ops(tail(args), sm, None) });
        let bps = if desc.is_none() {
            None
        } else {
            {
                let cb0 = xa_air_fn_blocks(callee)[0];
                let ep = xa_air_blk_params(cb0);
                if ep.is_none() {
                    xa_air_fn_params(callee)
                } else {
                    ep
                }
            }
        };
        let body_b = (if desc.is_none() { None } else { nth(1, desc) });
        let rv0 = (if body_b.is_none() { None } else { xa_air_opt_l_ic_ret1(body_b) });
        let need_f0 = xa_air_inst_facts(ins);
        let need_f = if ((!((xa_air_v_get_attr(xa_air_inst_attrs(ins), "ret-guard")).is_none())) &&
                (!(al_truthy(&(xa_air_v_has_fact_p(need_f0, "fix")))))) {
            cons("fix", need_f0)
        } else {
            need_f0
        };
        if ((!desc.is_none()) &&
            ((xa_air_blk_insts(nth(1, desc))).len() <= max_sz) &&
            (xa_list_len(cargs) == xa_list_len(bps)) &&
            (xa_air_v_dst_type(head(dsts)).to_string() == head(xa_air_fn_rets(callee)).to_string()) &&
            al_truthy(&(xa_air_opt_l_sl_args_ty_ok_p(bps, tail(args), caller_vt))) &&
            al_truthy(&(xa_air_opt_l_sl_args_fix_p(bps, cargs, nth(2, desc), caller_vt, caller_fm))) &&
            al_truthy(&(xa_air_opt_l_sl_pfs_ok_p(bps, cargs, caller_vt, caller_blks, caller_fm))) &&
            al_truthy(&(xa_air_opt_l_sl_ret_facts_ok_p(need_f, rv0, xa_air_opt_l_sl_sub_op(rv0, xa_air_opt_l_sl_bind_params(bps, cargs, HashMap::new())), callee, caller_vt)))) {
            let lm0 = xa_air_opt_l_sl_bind_params(bps, cargs, HashMap::new());
            let pfx = concat(pfx0, concat(cnt.to_string(), "_"));
            let sp0 = xa_air_opt_l_sl_splice_list(nth(3, desc), pfx, lm0, acc);
            let sp = xa_air_opt_l_sl_splice(xa_air_blk_insts(body_b), 0, xa_air_blk_insts(body_b).len(), pfx, tail(sp0), head(sp0));
            let rv = xa_air_opt_l_sl_sub_op(rv0, tail(sp));
            if al_eq(xa_air_v_op_tag(rv), sym("var")) {
                let fm1 = if al_truthy(&(xa_air_opt_l_sl_ret_facts_ok_p(vec!["fix"], rv0, xa_air_opt_l_sl_sub_op(rv0, lm0), callee, caller_vt))) {
                    map_put(caller_fm, xa_air_v_op_arg1(rv), true)
                } else {
                    caller_fm
                };
                xa_air_opt_l_sl_blk_insts(insts, al_wrap((i + 1)), n, cands, self_nm, caller_vt, caller_blks, fm1, max_sz, pfx0, map_put(sm, xa_air_v_dst_name(head(dsts)), rv), al_wrap((cnt + 1)), head(sp), true)
            } else {
                let nins = if (sm.len() == 0) {
                    ins
                } else {
                    xa_air_mk_inst(
                        dsts,
                        op0,
                        xa_air_opt_l_sl_sub_ops(args, sm, None),
                        need_f0,
                        xa_air_inst_src(ins),
                        xa_air_inst_attrs(ins)
                    )
                };
                xa_air_opt_l_sl_blk_insts(insts, al_wrap((i + 1)), n, cands, self_nm, caller_vt, caller_blks, caller_fm, max_sz, pfx0, sm, cnt, cons(nins, acc), chg)
            }
        } else {
            let nins = if (sm.len() == 0) {
                ins
            } else {
                xa_air_mk_inst(
                    dsts,
                    op0,
                    xa_air_opt_l_sl_sub_ops(args, sm, None),
                    need_f0,
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                )
            };
            xa_air_opt_l_sl_blk_insts(insts, al_wrap((i + 1)), n, cands, self_nm, caller_vt, caller_blks, caller_fm, max_sz, pfx0, sm, cnt, cons(nins, acc), chg)
        }
    }
}

/// Apply accumulated substitution `sm` across all blocks of `fn` when any splice occurred.
// local
fn xa_air_opt_l_sl_apply_sm(blocks: Val, b: Val, nb: Val, sm: Val, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let ni = insts.len();
        let ninsts = xa_air_opt_l_sl_apply_insts(insts, 0, ni, sm, None);
        let tm = xa_air_blk_term(blk);
        let ntm = if tm.is_none() {
            None
        } else {
            xa_air_mk_term(
                xa_air_term_op(tm),
                xa_air_opt_l_sl_sub_ops(xa_air_term_args(tm), sm, None),
                xa_air_term_src(tm),
                xa_air_term_attrs(tm)
            )
        };
        xa_air_opt_l_sl_apply_sm(blocks, al_wrap((b + 1)), nb, sm, cons(
            xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                ninsts,
                ntm,
                xa_air_blk_attrs(blk)
            ),
            acc
        ))
    }
}

/// Helper for `xa-air-opt-l-sl-apply-sm` over one block's instructions.
// local
fn xa_air_opt_l_sl_apply_insts(insts: Val, i: Val, n: Val, sm: Val, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let ins = al_vec_ref(insts, i);
        xa_air_opt_l_sl_apply_insts(insts, al_wrap((i + 1)), n, sm, cons(
            xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                xa_air_inst_op(ins),
                xa_air_opt_l_sl_sub_ops(xa_air_inst_args(ins), sm, None),
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            ),
            acc
        ))
    }
}

/// Inline a plain `tailcall`/`tailcall.u` terminator (no `ret-guard`/ABI/handler attrs) into `blk` if its callee is in `cands`.
// local
fn xa_air_opt_l_sl_try_tail(blk: Val, cands: Val, self_nm: Val, caller_vt: Val, caller_blks: Val, caller_fm: Val, max_sz: Val, caller_ret: Val, pfx0: Val, sm: Val, cnt: Val) -> Val {
    let tm = xa_air_blk_term(blk);
    let top = if tm.is_none() {
        ""
    } else {
        {
            let o = xa_air_term_op(tm);
            if stringp(o) {
                o
            } else {
                o.to_string()
            }
        }
    };
    let targs = (if tm.is_none() { None } else { xa_air_term_args(tm) });
    if (!(((top == "tailcall") || (top == "tailcall.u")) &&
        xa_air_term_attrs(tm).is_none() &&
        pairp(targs) &&
        stringp(caller_ret))) {
        None
    } else {
        let cal_nm = xa_air_v_callee_name(targs);
        let desc = (if (stringp(cal_nm) && (!(cal_nm == self_nm))) { cands.get(cal_nm) } else { None });
        let callee = (if desc.is_none() { None } else { nth(0, desc) });
        let cargs = (if desc.is_none() { None } else { xa_air_opt_l_sl_sub_ops(tail(targs), sm, None) });
        let bps = if desc.is_none() {
            None
        } else {
            {
                let cb0 = xa_air_fn_blocks(callee)[0];
                let ep = xa_air_blk_params(cb0);
                if ep.is_none() {
                    xa_air_fn_params(callee)
                } else {
                    ep
                }
            }
        };
        if ((!desc.is_none()) &&
            ((xa_air_blk_insts(nth(1, desc))).len() <= max_sz) &&
            (xa_list_len(cargs) == xa_list_len(bps)) &&
            (caller_ret == head(xa_air_fn_rets(callee)).to_string()) &&
            al_truthy(&(xa_air_opt_l_sl_args_ty_ok_p(bps, tail(targs), caller_vt))) &&
            al_truthy(&(xa_air_opt_l_sl_args_fix_p(bps, cargs, nth(2, desc), caller_vt, caller_fm))) &&
            al_truthy(&(xa_air_opt_l_sl_pfs_ok_p(bps, cargs, caller_vt, caller_blks, caller_fm)))) {
            let body_b = nth(1, desc);
            let lm0 = xa_air_opt_l_sl_bind_params(bps, cargs, HashMap::new());
            let pfx = concat(pfx0, concat(cnt.to_string(), "_"));
            let cur_i = xa_air_blk_insts(blk);
            let acc0 = xa_air_opt_l_ic_push_vec(cur_i, 0, cur_i.len(), None);
            let sp0 = xa_air_opt_l_sl_splice_list(nth(3, desc), pfx, lm0, acc0);
            let sp = xa_air_opt_l_sl_splice(xa_air_blk_insts(body_b), 0, xa_air_blk_insts(body_b).len(), pfx, tail(sp0), head(sp0));
            let rv = xa_air_opt_l_sl_sub_op(xa_air_opt_l_ic_ret1(body_b), tail(sp));
            let nblk = xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                xa_air_list_to_vec(reverse(head(sp))),
                xa_air_mk_term("ret", vec![rv], xa_air_term_src(tm), None),
                xa_air_blk_attrs(blk)
            );
            vec![nblk, al_wrap((cnt + 1)), true]
        } else {
            None
        }
    }
}

/// Transitively resolve variable substitution chain `sm` (so out-of-order block vectors `[entry, use, def]` never leave dangling deleted defs).
// local
fn xa_air_opt_l_sl_res_op(o: Val, sm: Val, left: Val) -> Val {
    if (!(al_eq(xa_air_v_op_tag(o), sym("var")))) {
        o
    } else {
        let h = sm.get(xa_air_v_op_arg1(o));
        if h.is_none() {
            o
        } else if (left <= 0) {
            None
        } else {
            xa_air_opt_l_sl_res_op(h, sm, al_wrap((left - 1)))
        }
    }
}

/// Flatten `sm` so every mapped key resolves directly to its final non-deleted operand.
// local
fn xa_air_opt_l_sl_flatten_sm(ks: Val, sm: Val, lim: Val, out: Val) -> Val {
    if ks.is_none() {
        out
    } else {
        let rv = xa_air_opt_l_sl_res_op(sm.get(head(ks)), sm, lim);
        if rv.is_none() {
            None
        } else {
            xa_air_opt_l_sl_flatten_sm(tail(ks), sm, lim, map_put(out, head(ks), rv))
        }
    }
}

/// Inline straight-line pure-ALU helpers across one caller function, then run ifconv + algebraic + demanded-mask cleanup.
// local
fn xa_air_opt_l_sl_inline_fn(fn_: Val, cands: Val) -> Val {
    if ((!(al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(fn_), "loop-opt"))))) ||
        (!mapp(xa_air_fn_valtbl(fn_))) ||
        (!mapp(xa_air_fn_blkidx(fn_)))) {
        fn_
    } else {
        let blks = xa_air_fn_blocks(fn_);
        let nb = blks.len();
        let self_nm = xa_air_fn_name(fn_).to_string();
        let caller_vt = xa_air_fn_valtbl(fn_);
        let caller_bi = xa_air_fn_blkidx(fn_);
        let caller_fm = xa_air_opt_l_sl_caller_fix_map(fn_, blks, nb);
        let max_sz = if al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(fn_), "wasm-compact"))) {
            240
        } else {
            280
        };
        let rets = xa_air_fn_rets(fn_);
        let caller_ret = (if (pairp(rets) && tail(rets).is_none()) { head(rets).to_string() } else { None });
        let pfx0 = xa_air_opt_l_sl_fresh_pfx("_sl", map_keys(caller_vt), map_keys(caller_bi), 0);
        let r = xa_air_opt_l_sl_blks(blks, 0, nb, cands, self_nm, caller_vt, caller_fm, max_sz, caller_ret, pfx0, HashMap::new(), 0, None, None);
        if (nth(2, r)).is_none() {
            fn_
        } else {
            let b1 = xa_air_list_to_vec(reverse(nth(0, r)));
            let sm0 = nth(1, r);
            let sm_n = sm0.len();
            let sm1 = if (sm_n == 0) {
                sm0
            } else {
                xa_air_opt_l_sl_flatten_sm(map_keys(sm0), sm0, al_wrap((sm_n + 1)), HashMap::new())
            };
            if sm1.is_none() {
                fn_
            } else {
                let b2 = (if (sm_n == 0) { b1 } else { xa_air_opt_l_sl_apply_sm(b1, 0, nb, sm1, None) });
                xa_air_opt_l_demanded_mask_fn(xa_air_opt_l_alg_fold_fn(xa_air_opt_l_ifconv_fn(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn_bi(fn_, b2, caller_bi)))))
            }
        }
    }
}

/// Loop over blocks `b..nb-1` splicing calls and tailcalls to straight-line pure helpers.
// local
fn xa_air_opt_l_sl_blks(blks: Val, b: Val, nb: Val, cands: Val, self_nm: Val, caller_vt: Val, caller_fm: Val, max_sz: Val, caller_ret: Val, pfx0: Val, sm: Val, cnt: Val, acc: Val, chg: Val) -> Val {
    if (b >= nb) {
        vec![acc, sm, chg]
    } else {
        let blk = al_vec_ref(blks, b);
        let r = xa_air_opt_l_sl_blk_insts(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len(), cands, self_nm, caller_vt, blks, caller_fm, max_sz, pfx0, sm, cnt, None, None);
        let nblk0 = xa_air_mk_blk(
            xa_air_blk_id(blk),
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            nth(0, r),
            xa_air_blk_term(blk),
            xa_air_blk_attrs(blk)
        );
        let tr = xa_air_opt_l_sl_try_tail(nblk0, cands, self_nm, caller_vt, blks, nth(4, r), max_sz, caller_ret, pfx0, nth(1, r), nth(2, r));
        let nblk = (if tr.is_none() { nblk0 } else { nth(0, tr) });
        let cnt1 = (if tr.is_none() { nth(2, r) } else { nth(1, tr) });
        let chg1 = (if al_truthy(&(chg)) { chg } else { al_or(nth(3, r), || (!tr.is_none())) });
        xa_air_opt_l_sl_blks(blks, al_wrap((b + 1)), nb, cands, self_nm, caller_vt, nth(4, r), max_sz, caller_ret, pfx0, nth(1, r), cnt1, cons(nblk, acc), chg1)
    }
}

/// One sweep of straight-line pure-ALU helper inlining across `fns`; returns `(fns1 . changed)`.
// local
fn xa_air_opt_l_sl_mod_sweep(fns: Val, cands: Val, acc: Val, chg: Val) -> Val {
    if fns.is_none() {
        cons(reverse(acc), chg)
    } else {
        let f0 = head(fns);
        let f1 = xa_air_opt_l_sl_inline_fn(f0, cands);
        xa_air_opt_l_sl_mod_sweep(tail(fns), cands, cons(f1, acc), (if al_truthy(&(chg)) { chg } else { (!(al_eq(f1, f0))) }))
    }
}

/// True when AIR-L opcode string `op` is a safe `nogc` memory/FP/ALU op allowed inside spliced loops.
// local
fn xa_air_opt_l_sl_mem_op_p(op: Val) -> Val {
    (
        (op == "l.load") ||
        (
            (op == "l.loadx") ||
            (
                (op == "l.store") ||
                (
                    (op == "l.storex") ||
                    (
                        (op == "l.fadd") ||
                        (
                            (op == "l.fsub") ||
                            (
                                (op == "l.fmul") ||
                                (
                                    (op == "l.fdiv") ||
                                    (
                                        (op == "l.fsqrt") ||
                                        (
                                            (op == "l.ffloor") ||
                                            (
                                                (op == "l.fceil") ||
                                                (
                                                    (op == "l.ftrunc") ||
                                                    (
                                                        (op == "l.fma") ||
                                                        (
                                                            (op == "l.fmsub") ||
                                                            (
                                                                (op == "l.fmin") ||
                                                                (
                                                                    (op == "l.fmax") ||
                                                                    (
                                                                        (op == "l.fcmp") ||
                                                                        (
                                                                            (op == "l.bitcast") ||
                                                                            (
                                                                                (op == "l.cvt.f64.i64") ||
                                                                                (
                                                                                    (op == "l.cvt.i64.f64") ||
                                                                                    ((op == "l.add.ovf") || ((op == "l.sub.ovf") || ((op == "l.umulh") || (op == "l.mulh"))))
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
}

/// Build unique-predecessor map `tid -> pred-bid` (or `-1` if multi-pred) for dominating-guard range tightening.
/// Sound because callers with handlers or catch/arena regions are rejected by `xa-air-opt-l-sl-tail-loop-fn`.
// local
fn xa_air_opt_l_sl_pred_ops(ops: Val, b: Val, blkidx: Val, pm: Val) -> Val {
    if ops.is_none() {
        pm
    } else {
        let o = head(ops);
        let tg = xa_air_v_op_tag(o);
        if al_eq(tg, sym("blk-ref")) {
            let tid = blkidx.get(nth(1, o));
            xa_air_opt_l_sl_pred_ops(tail(ops), b, blkidx, (if tid.is_none() { pm } else { map_put(pm, tid, (if pm.contains_key(tid) { -1 } else { b })) }))
        } else if (al_eq(tg, sym("sw-arm")) && pairp(nth(2, o))) {
            xa_air_opt_l_sl_pred_ops(cons(nth(2, o), tail(ops)), b, blkidx, pm)
        } else {
            xa_air_opt_l_sl_pred_ops(tail(ops), b, blkidx, pm)
        }
    }
}

/// Map each block ID in `blks[b..nb-1]` to its unique CFG predecessor block ID, or `-1` if multi-pred.
// local
fn xa_air_opt_l_sl_uniq_preds(blks: Val, b: Val, nb: Val, blkidx: Val, pm: Val) -> Val {
    if (b >= nb) {
        pm
    } else {
        let tm = xa_air_blk_term(al_vec_ref(blks, b));
        xa_air_opt_l_sl_uniq_preds(blks, al_wrap((b + 1)), nb, blkidx, (if tm.is_none() { pm } else { xa_air_opt_l_sl_pred_ops(xa_air_term_args(tm), b, blkidx, pm) }))
    }
}

/// Extract `(list dir var-name bound)` (`'hi` or `'lo`) proved on the false edge of `br c other child`.
// local
fn xa_air_opt_l_sl_br_false_bnd(pblk: Val, child_nm: Val, blks: Val, valtbl: Val) -> Val {
    let tm = xa_air_blk_term(pblk);
    let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
    let ta = (if tm.is_none() { None } else { xa_air_term_args(tm) });
    if (!((top == "br") &&
        (xa_list_len(ta) == 3) &&
        al_eq(xa_air_v_op_tag(nth(0, ta)), sym("var")) &&
        al_eq(xa_air_v_op_tag(nth(2, ta)), sym("blk-ref")) &&
        ((nth(1, nth(2, ta))).to_string() == child_nm))) {
        None
    } else {
        let ve = xa_air_v_val_entry(xa_air_v_op_arg1(nth(0, ta)), valtbl);
        let cb = (if ve.is_none() { -1 } else { nth(3, ve) });
        let ci = (if ve.is_none() { -1 } else { nth(4, ve) });
        if (!(numberp(cb) && (cb >= 0) && numberp(ci) && (ci >= 0))) {
            None
        } else {
            let cins = al_vec_ref(xa_air_blk_insts(al_vec_ref(blks, cb)), ci);
            let cop = xa_air_inst_op(cins).to_string();
            let cas = xa_air_inst_args(cins);
            if (!(((cop == "l.gt") || (cop == "l.ge") || (cop == "l.eq") || (cop == "l.lt") || (cop == "l.le")) &&
                (xa_list_len(cas) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) &&
                al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i")))) {
                None
            } else {
                let k = xa_air_v_op_arg1(nth(1, cas));
                if (!(al_truthy(&(xa_air_opt_l_af_s60_p(k))) && (al_mod(k, 8) == 0))) {
                    None
                } else {
                    let ve2 = xa_air_v_val_entry(xa_air_v_op_arg1(nth(0, cas)), valtbl);
                    let b2 = (if ve2.is_none() { -1 } else { nth(3, ve2) });
                    let i2 = (if ve2.is_none() { -1 } else { nth(4, ve2) });
                    if (!(numberp(b2) && (b2 >= 0) && numberp(i2) && (i2 >= 0))) {
                        None
                    } else {
                        let bi = al_vec_ref(xa_air_blk_insts(al_vec_ref(blks, b2)), i2);
                        let bas = xa_air_inst_args(bi);
                        if (!((xa_air_inst_op(bi).to_string() == "l.val.bits") &&
                            pairp(bas) &&
                            al_eq(xa_air_v_op_tag(head(bas)), sym("var")))) {
                            None
                        } else {
                            let vn = xa_air_v_op_arg1(head(bas));
                            let qk = al_div(k, 8);
                            if (cop == "l.gt") {
                                vec![sym("hi"), vn, qk]
                            } else if (cop == "l.ge") {
                                vec![sym("hi"), vn, (qk - 1)]
                            } else if (cop == "l.lt") {
                                vec![sym("lo"), vn, qk]
                            } else if (cop == "l.le") {
                                vec![sym("lo"), vn, (qk + 1)]
                            } else if (cop == "l.eq") {
                                let pr = xa_air_opt_kb_param_rng(xa_air_v_val_facts(vn, valtbl));
                                if (pairp(pr) && (head(pr) == qk)) {
                                    vec![sym("lo"), vn, (qk + 1)]
                                } else if (pairp(pr) && (tail(pr) == qk)) {
                                    vec![sym("hi"), vn, (qk - 1)]
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        }
                    }
                }
            }
        }
    }
}

/// Walk up single-pred chain (up to `left` hops) from block `bid`, accumulating `(lo-m . hi-m)` dominating bounds.
// local
fn xa_air_opt_l_sl_dom_hi_walk(bid: Val, blks: Val, upred: Val, valtbl: Val, left: Val, bnds: Val) -> Val {
    if ((left <= 0) || (bid <= 0)) {
        bnds
    } else {
        let pb = upred.get(bid);
        if (pb.is_none() || (pb < 0)) {
            bnds
        } else {
            let h = xa_air_opt_l_sl_br_false_bnd(al_vec_ref(blks, pb), (xa_air_blk_name(al_vec_ref(blks, bid))).to_string(), blks, valtbl);
            let lo_m = head(bnds);
            let hi_m = tail(bnds);
            let bnds1 = (if h.is_none() { bnds } else { (if al_eq(nth(0, h), sym("hi")) { {
                let old = hi_m.get(nth(1, h));
                cons(
                    lo_m,
                    (if (old.is_none() || (nth(2, h) < old)) { map_put(hi_m, nth(1, h), nth(2, h)) } else { hi_m })
                )
            } } else { {
                let old = lo_m.get(nth(1, h));
                cons(
                    (if (old.is_none() || (nth(2, h) > old)) { map_put(lo_m, nth(1, h), nth(2, h)) } else { lo_m }),
                    hi_m
                )
            } }) });
            xa_air_opt_l_sl_dom_hi_walk(pb, blks, upred, valtbl, al_wrap((left - 1)), bnds1)
        }
    }
}

/// Verify all instructions in `insts[i..n-1]` are safe `nogc` ALU/mem/FP ops (or optional mutual call to `mut-cal`).
/// Returns `(cons ok-p mut-callee-name-or-nil)` where `mut-callee` is `'none` (no calls), a string (1 target), or `'bad`.
// local
fn xa_air_opt_l_sl_mem_insts_ok_p(insts: Val, i: Val, n: Val, allow_mut_p: Val, mut_tgt: Val) -> Val {
    if (i >= n) {
        cons(true, mut_tgt)
    } else {
        let ins = al_vec_ref(insts, i);
        let op0 = xa_air_inst_op(ins);
        let op = (if stringp(op0) { op0 } else { op0.to_string() });
        if (al_truthy(&(xa_air_opt_l_ic_op_ok_p(op))) || al_truthy(&(xa_air_opt_l_sl_mem_op_p(op)))) {
            xa_air_opt_l_sl_mem_insts_ok_p(insts, al_wrap((i + 1)), n, allow_mut_p, mut_tgt)
        } else if (al_truthy(&(allow_mut_p)) &&
            ((op == "call") || (op == "call.u")) &&
            pairp(xa_air_inst_args(ins))) {
            let cnm = xa_air_v_callee_name(xa_air_inst_args(ins));
            if (stringp(cnm) && (al_eq(mut_tgt, sym("none")) || (mut_tgt == cnm))) {
                xa_air_opt_l_sl_mem_insts_ok_p(insts, al_wrap((i + 1)), n, allow_mut_p, cnm)
            } else {
                cons(None, sym("bad"))
            }
        } else {
            cons(None, sym("bad"))
        }
    }
}

/// Verify all blocks `bi..nb-1` of a loop candidate contain only allowed ops, safe param facts, and valid terms.
/// Returns `(cons ok-p mut-tgt)` (`'none` = 0 calls; string = tail-only mutual call target).
// local
fn xa_air_opt_l_sl_loop_blks_ok_p(blks: Val, bi: Val, nb: Val, tot: Val, max_ins: Val, allow_mem_p: Val, mut_tgt: Val) -> Val {
    if (bi >= nb) {
        cons((tot <= max_ins), mut_tgt)
    } else {
        let blk = al_vec_ref(blks, bi);
        let insts = xa_air_blk_insts(blk);
        let ni = insts.len();
        let tm = xa_air_blk_term(blk);
        let top = if tm.is_none() {
            ""
        } else {
            {
                let o = xa_air_term_op(tm);
                if stringp(o) {
                    o
                } else {
                    o.to_string()
                }
            }
        };
        let targs = (if tm.is_none() { None } else { xa_air_term_args(tm) });
        let tok = if ((top == "ret") && pairp(targs) && tail(targs).is_none()) {
            true
        } else {
            if ((top == "jump") &&
                    pairp(targs) &&
                    tail(targs).is_none() &&
                    al_eq(xa_air_v_op_tag(head(targs)), sym("blk-ref"))) {
                true
            } else {
                if ((top == "br") &&
                        (xa_list_len(targs) == 3) &&
                        al_eq(xa_air_v_op_tag(nth(1, targs)), sym("blk-ref")) &&
                        al_eq(xa_air_v_op_tag(nth(2, targs)), sym("blk-ref"))) {
                    true
                } else {
                    if al_truthy(&(allow_mem_p)) {
                        al_or(xa_air_opt_nonuser_trap_p(top, targs), || (top == "unreachable"))
                    } else {
                        None
                    }
                }
            }
        };
        let ir = if al_truthy(&(allow_mem_p)) {
            xa_air_opt_l_sl_mem_insts_ok_p(insts, 0, ni, true, mut_tgt)
        } else {
            cons(xa_air_opt_l_ic_arm_ok_p(insts, 0, ni), sym("none"))
        };
        if (al_truthy(&(tok)) &&
            al_truthy(&(head(ir))) &&
            al_truthy(&(xa_air_opt_l_sl_params_fix_only_p(xa_air_blk_params(blk)))) &&
            al_truthy(&({
                let ba = xa_air_blk_attrs(blk);
                (!(al_truthy(&(xa_air_opt_tags_has_p(ba, "handler"))) ||
                    al_truthy(&(xa_air_opt_tags_has_p(ba, "lv-wfh"))) ||
                    al_truthy(&(xa_air_opt_tags_has_p(ba, "lv-wdisp")))))
            }))) {
            xa_air_opt_l_sl_loop_blks_ok_p(blks, al_wrap((bi + 1)), nb, al_wrap((tot + ni)), max_ins, allow_mem_p, tail(ir))
        } else {
            cons(None, sym("bad"))
        }
    }
}

/// Increment call-site count for `nm` in `cm`.
// local
fn xa_air_opt_l_sl_cc_inc(cm: Val, nm: Val) -> Val {
    if (!stringp(nm)) {
        cm
    } else {
        let v = cm.get(nm);
        map_put(cm, nm, (if v.is_none() { 1 } else { al_wrap((v + 1)) }))
    }
}

/// Count direct calls across `insts[i..n-1]`.
// local
fn xa_air_opt_l_sl_cc_insts(insts: Val, i: Val, n: Val, cm: Val) -> Val {
    if (i >= n) {
        cm
    } else {
        let ins = al_vec_ref(insts, i);
        let op0 = xa_air_inst_op(ins);
        let op = (if stringp(op0) { op0 } else { op0.to_string() });
        let cm1 = if ((op == "call") || (op == "call.u")) {
            xa_air_opt_l_sl_cc_inc(cm, xa_air_v_callee_name(xa_air_inst_args(ins)))
        } else {
            cm
        };
        xa_air_opt_l_sl_cc_insts(insts, al_wrap((i + 1)), n, cm1)
    }
}

/// Count direct calls and tailcalls across `blks[b..nb-1]`.
// local
fn xa_air_opt_l_sl_cc_blks(blks: Val, b: Val, nb: Val, cm: Val) -> Val {
    if (b >= nb) {
        cm
    } else {
        let blk = al_vec_ref(blks, b);
        let insts = xa_air_blk_insts(blk);
        let cm1 = xa_air_opt_l_sl_cc_insts(insts, 0, insts.len(), cm);
        let tm = xa_air_blk_term(blk);
        let top = if tm.is_none() {
            ""
        } else {
            {
                let o = xa_air_term_op(tm);
                if stringp(o) {
                    o
                } else {
                    o.to_string()
                }
            }
        };
        let cm2 = if ((top == "tailcall") || (top == "tailcall.u")) {
            xa_air_opt_l_sl_cc_inc(cm1, xa_air_v_callee_name(xa_air_term_args(tm)))
        } else {
            cm1
        };
        xa_air_opt_l_sl_cc_blks(blks, al_wrap((b + 1)), nb, cm2)
    }
}

/// Count total direct call/tailcall sites per callee across `fns`.
// local
fn xa_air_opt_l_sl_call_counts(fns: Val, cm: Val) -> Val {
    if fns.is_none() {
        cm
    } else {
        let blks = xa_air_fn_blocks(head(fns));
        xa_air_opt_l_sl_call_counts(tail(fns), xa_air_opt_l_sl_cc_blks(blks, 0, blks.len(), cm))
    }
}

/// True when `nm` ends in `"__pwf"` (PTW fast twin whose sole extra site is the wrapper tailcall).
// local
fn xa_air_opt_l_sl_pwf_name_p(nm: Val) -> Val {
    if stringp(nm) {
        (if (nm.len() >= 5) { string_eq_at(nm, al_wrap((nm.len() - 5)), "__pwf") } else { None })
    } else {
        None
    }
}

/// Structural `nogc` proof for a function `fn` in mutual pair `{self-nm, partner-nm}`:
/// verifies every block contains zero allocations, zero GC runtime calls (only cold `rt_err_*`/`rt_prim_*` before
/// `unreachable`), and zero calls/tailcalls outside `{self-nm, partner-nm}`.
// local
fn xa_air_opt_l_sl_insts_nogc_p(insts: Val, i: Val, n: Val, self_nm: Val, partner_nm: Val, term_unreach_p: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        if (al_truthy(&(xa_air_opt_l_ic_op_ok_p(op))) || al_truthy(&(xa_air_opt_l_sl_mem_op_p(op)))) {
            xa_air_opt_l_sl_insts_nogc_p(insts, al_wrap((i + 1)), n, self_nm, partner_nm, term_unreach_p)
        } else if (((op == "call") || (op == "call.u")) && pairp(as_)) {
            let cnm = xa_air_v_callee_name(as_);
            if (stringp(cnm) && ((cnm == self_nm) || (cnm == partner_nm))) {
                xa_air_opt_l_sl_insts_nogc_p(insts, al_wrap((i + 1)), n, self_nm, partner_nm, term_unreach_p)
            } else {
                None
            }
        } else if (al_truthy(&(term_unreach_p)) && (op == "call.rt") && (al_wrap((i + 1)) == n) && pairp(as_)) {
            let rtn = xa_air_v_callee_name(as_);
            if stringp(rtn) {
                al_or(string_eq_at(rtn, 0, "rt_err_"), || string_eq_at(rtn, 0, "rt_prim_"))
            } else {
                None
            }
        } else {
            None
        }
    }
}

// local
fn xa_air_opt_l_sl_blks_nogc_p(blks: Val, bi: Val, nb: Val, self_nm: Val, partner_nm: Val) -> Val {
    if (bi >= nb) {
        true
    } else {
        let blk = al_vec_ref(blks, bi);
        let insts = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
        let targs = (if tm.is_none() { None } else { xa_air_term_args(tm) });
        let tok = (if ((top == "ret") ||
            (top == "jump") ||
            (top == "br") ||
            (top == "trap") ||
            (top == "unreachable")) { true } else { (if (((top == "tailcall") || (top == "tailcall.u")) && pairp(targs)) { {
            let cnm = xa_air_v_callee_name(targs);
            (stringp(cnm) && ((cnm == self_nm) || (cnm == partner_nm)))
        } } else { None }) });
        if (al_truthy(&(tok)) &&
            (!(al_truthy(&(xa_air_opt_tags_has_p(xa_air_blk_attrs(blk), "handler"))))) &&
            al_truthy(&(xa_air_opt_l_sl_insts_nogc_p(insts, 0, insts.len(), self_nm, partner_nm, (top == "unreachable"))))) {
            xa_air_opt_l_sl_blks_nogc_p(blks, al_wrap((bi + 1)), nb, self_nm, partner_nm)
        } else {
            None
        }
    }
}

// local
fn xa_air_opt_l_sl_fn_nogc_p(fn_: Val, self_nm: Val, partner_nm: Val) -> Val {
    let blks = xa_air_fn_blocks(fn_);
    xa_air_opt_l_sl_blks_nogc_p(blks, 0, blks.len(), self_nm, partner_nm)
}

/// Collect pure-scalar & structurally verified `nogc` memory-loop helpers for tail/single-site splicing.
/// Note: splicing clones the callee without deleting it; `pwf-twin-p` (`__pwf`, `cnt == 2`) keeps the wrapper's tailcall intact.
// local
fn xa_air_opt_l_sl_loop_collect(fns: Val, cc: Val, m: Val) -> Val {
    if fns.is_none() {
        m
    } else {
        let f = head(fns);
        let nm = xa_air_fn_name(f).to_string();
        let blks = xa_air_fn_blocks(f);
        let nb = blks.len();
        let at = xa_air_fn_attrs(f);
        let vt = xa_air_fn_valtbl(f);
        let cnt = {
            let v = cc.get(nm);
            if v.is_none() {
                0
            } else {
                v
            }
        };
        let single_p = (cnt == 1);
        let pwf_twin_p = (if al_truthy(&(xa_air_opt_l_sl_pwf_name_p(nm))) { (cnt == 2) } else { None });
        let mem_p = (if al_truthy(&(single_p)) { single_p } else { pwf_twin_p });
        let max_b = (if al_truthy(&(mem_p)) { 20 } else { 16 });
        let max_i = (if al_truthy(&(mem_p)) { 160 } else { 140 });
        let bps = (if (nb <= 0) { None } else { xa_air_opt_l_sl_callee_bps(f) });
        let gp_m = (if (nb >= 2) { xa_air_opt_l_sl_seed_param_fix(bps, HashMap::new()) } else { sym("reject") });
        let br = if ((nb >= 2) &&
                (nb <= max_b) &&
                mapp(vt) &&
                (!(al_eq(gp_m, sym("reject")))) &&
                (xa_air_fn_caps(f) == 0) &&
                (!al_truthy(&(xa_air_opt_h_inline_fn_forbidden_attr_p(f)))) &&
                (!(al_truthy(&(xa_air_v_has_attr_p(at, "ffi-export"))))) &&
                al_truthy(&(xa_air_opt_h_inline_params_ok_p(xa_air_fn_params(f), vt))) &&
                (xa_list_len(xa_air_fn_rets(f)) == 1)) {
            xa_air_opt_l_sl_loop_blks_ok_p(blks, 0, nb, 0, max_i, mem_p, sym("none"))
        } else {
            cons(None, sym("bad"))
        };
        let ok = if al_truthy(&(head(br))) {
            (al_eq(tail(br), sym("none")) || (stringp(tail(br)) && (!(tail(br) == nm))))
        } else {
            None
        };
        xa_air_opt_l_sl_loop_collect(tail(fns), cc, if al_truthy(&(ok)) {
            map_put(m, nm, vec![
                f,
                (if al_truthy(&(mem_p)) { al_eq(tail(br), sym("none")) } else { None }),
                bps,
                gp_m,
                tail(br)
            ])
        } else {
            m
        })
    }
}

/// Prefix block-ref target names (with disjoint `"b_"` namespace) and SSA var names across an operand for loop splicing.
// local
fn xa_air_opt_l_sl_ren_op(o: Val, pfx: Val) -> Val {
    let tg = xa_air_v_op_tag(o);
    if al_eq(tg, sym("var")) {
        vec![sym("var"), concat(pfx, xa_air_v_op_arg1(o))]
    } else if al_eq(tg, sym("blk-ref")) {
        vec![
            sym("blk-ref"),
            concat(pfx, concat("b_", nth(1, o))),
            xa_air_opt_l_sl_ren_ops(nth(2, o), pfx, None)
        ]
    } else {
        o
    }
}

/// Prefix all operands in `ops` with `pfx`.
// local
fn xa_air_opt_l_sl_ren_ops(ops: Val, pfx: Val, acc: Val) -> Val {
    if ops.is_none() {
        reverse(acc)
    } else {
        xa_air_opt_l_sl_ren_ops(tail(ops), pfx, cons(xa_air_opt_l_sl_ren_op(head(ops), pfx), acc))
    }
}

/// Filter param facts keeping verified `"fix"`, `(len-is K)`, and `(kind T)` (dropping `(range ...)`).
// local
fn xa_air_opt_l_sl_keep_facts(fs: Val, acc: Val) -> Val {
    if fs.is_none() {
        reverse(acc)
    } else {
        let f = head(fs);
        xa_air_opt_l_sl_keep_facts(tail(fs), if ((f.to_string() == "fix") ||
                (pairp(f) && ((head(f).to_string() == "len-is") || (head(f).to_string() == "kind")))) {
            cons(f, acc)
        } else {
            acc
        })
    }
}

/// Prefix all parameter names in `ps` with `pfx`, preserving only verified `"fix"` / `(len-is K)` / `(kind T)` facts.
// local
fn xa_air_opt_l_sl_ren_params(ps: Val, pfx: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        let p = head(ps);
        let nnm = concat(pfx, xa_air_v_param_name(p));
        let ty = xa_air_v_param_type(p);
        let kfs = xa_air_opt_l_sl_keep_facts(xa_air_v_param_facts(p), None);
        let np = (if kfs.is_none() { vec![nnm, ty] } else { vec![nnm, ty, kfs] });
        xa_air_opt_l_sl_ren_params(tail(ps), pfx, cons(np, acc))
    }
}

/// Prefix every dst descriptor in `ds` (handles 0-dst stores, 1-dst ops, and 2-dst `l.*.ovf`).
// local
fn xa_air_opt_l_sl_ren_dsts(ds: Val, pfx: Val, acc: Val) -> Val {
    if ds.is_none() {
        reverse(acc)
    } else {
        let d = head(ds);
        xa_air_opt_l_sl_ren_dsts(tail(ds), pfx, cons(vec![concat(pfx, xa_air_v_dst_name(d)), xa_air_v_dst_type(d)], acc))
    }
}

/// Prefix dst names and operand names across `insts[i..n-1]`.
// local
fn xa_air_opt_l_sl_ren_insts(insts: Val, i: Val, n: Val, pfx: Val, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let ins = al_vec_ref(insts, i);
        let ndsts = xa_air_opt_l_sl_ren_dsts(xa_air_inst_dsts(ins), pfx, None);
        let nins = xa_air_mk_inst(
            ndsts,
            xa_air_inst_op(ins),
            xa_air_opt_l_sl_ren_ops(xa_air_inst_args(ins), pfx, None),
            xa_air_inst_facts(ins),
            xa_air_inst_src(ins),
            xa_air_inst_attrs(ins)
        );
        xa_air_opt_l_sl_ren_insts(insts, al_wrap((i + 1)), n, pfx, cons(nins, acc))
    }
}

/// Clone callee blocks `bi..nb-1` with prefix `pfx` and IDs from `next-id`; if `ret-cont` is non-nil, rewrite `ret v` -> `jump ret-cont v`.
// local
fn xa_air_opt_l_sl_clone_loop_blks(cblks: Val, bi: Val, nb: Val, pfx: Val, fn_ps: Val, ret_cont: Val, next_id: Val, acc: Val) -> Val {
    if (bi >= nb) {
        reverse(acc)
    } else {
        let b = al_vec_ref(cblks, bi);
        let bps0 = (if ((bi == 0) && xa_air_blk_params(b).is_none()) { fn_ps } else { xa_air_blk_params(b) });
        let nbps = xa_air_opt_l_sl_ren_params(bps0, pfx, None);
        let ninsts = xa_air_opt_l_sl_ren_insts(xa_air_blk_insts(b), 0, xa_air_blk_insts(b).len(), pfx, None);
        let tm = xa_air_blk_term(b);
        let top0 = xa_air_term_op(tm);
        let top = (if stringp(top0) { top0 } else { top0.to_string() });
        let rargs = xa_air_opt_l_sl_ren_ops(xa_air_term_args(tm), pfx, None);
        let ntm = if (stringp(ret_cont) && (top == "ret")) {
            xa_air_mk_term("jump", vec![vec![sym("blk-ref"), ret_cont, rargs]], xa_air_term_src(tm), None)
        } else {
            xa_air_mk_term(top0, rargs, xa_air_term_src(tm), xa_air_term_attrs(tm))
        };
        let nb1 = xa_air_mk_blk(
            next_id,
            concat(pfx, concat("b_", xa_air_blk_name(b))),
            nbps,
            ninsts,
            ntm,
            xa_air_blk_attrs(b)
        );
        xa_air_opt_l_sl_clone_loop_blks(cblks, al_wrap((bi + 1)), nb, pfx, fn_ps, ret_cont, al_wrap((next_id + 1)), cons(nb1, acc))
    }
}

/// Copy slice `insts[i..end-1]` into a vector.
// local
fn xa_air_opt_l_sl_slice_insts(insts: Val, i: Val, end: Val, acc: Val) -> Val {
    if (i >= end) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        xa_air_opt_l_sl_slice_insts(insts, al_wrap((i + 1)), end, cons(al_vec_ref(insts, i), acc))
    }
}

/// True when any instruction in `insts[i..n-1]` opens/closes a catch/arena region or is an `h.case`.
// local
fn xa_air_opt_l_sl_insts_region_p(insts: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        None
    } else if al_truthy(&({
        let o = xa_air_inst_op(al_vec_ref(insts, i));
        let s = (if stringp(o) { o } else { o.to_string() });
        if (s == "h.case") {
            true
        } else {
            al_or(string_eq_at(s, 0, "h.catch"), || string_eq_at(s, 0, "h.arena"))
        }
    })) {
        true
    } else {
        xa_air_opt_l_sl_insts_region_p(insts, al_wrap((i + 1)), n)
    }
}

/// True when any block in `blks[b..nb-1]` contains a catch/arena region or `h.case` instruction.
// local
fn xa_air_opt_l_sl_has_region_p(blks: Val, b: Val, nb: Val) -> Val {
    if (b >= nb) {
        None
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blks, b));
        if al_truthy(&(xa_air_opt_l_sl_insts_region_p(insts, 0, insts.len()))) {
            true
        } else {
            xa_air_opt_l_sl_has_region_p(blks, al_wrap((b + 1)), nb)
        }
    }
}

/// Return entry block parameters of `callee`, falling back to function-level parameters when entry block omits them.
// local
fn xa_air_opt_l_sl_callee_bps(callee: Val) -> Val {
    let ep = xa_air_blk_params(xa_air_fn_blocks(callee)[0]);
    if ep.is_none() {
        xa_air_fn_params(callee)
    } else {
        ep
    }
}

/// Verify every `ret` operand across `cblks[bi..cnb-1]` covers `need` facts after `ren-params` cloning.
// local
fn xa_air_opt_l_sl_loop_rets_ok_p(cblks: Val, bi: Val, cnb: Val, callee_vt: Val, need: Val) -> Val {
    if (need.is_none() || (bi >= cnb)) {
        true
    } else {
        let rv = xa_air_opt_l_ic_ret1(al_vec_ref(cblks, bi));
        if rv.is_none() {
            xa_air_opt_l_sl_loop_rets_ok_p(cblks, al_wrap((bi + 1)), cnb, callee_vt, need)
        } else if al_eq(xa_air_v_op_tag(rv), sym("var")) {
            let ve = xa_air_v_val_entry(xa_air_v_op_arg1(rv), callee_vt);
            let fs = (if ve.is_none() { None } else { nth(2, ve) });
            let idx = (if ve.is_none() { -1 } else { nth(4, ve) });
            let pfs = (if (numberp(idx) && (idx >= 0)) { fs } else { xa_air_opt_l_sl_keep_facts(fs, None) });
            if al_truthy(&(xa_air_opt_licm_facts_sub_p(need, pfs))) {
                xa_air_opt_l_sl_loop_rets_ok_p(cblks, al_wrap((bi + 1)), cnb, callee_vt, need)
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Find the first non-tail `(call (sym single-site-loop) ...)` in `insts[i..n-1]`; returns `(list i callee dst args facts)` or nil.
// local
fn xa_air_opt_l_sl_find_nt_loop(insts: Val, i: Val, n: Val, lcands: Val, self_nm: Val, caller_vt: Val, caller_blks: Val, caller_fm: Val, dom_hi: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(insts, i);
        let op0 = xa_air_inst_op(ins);
        let op = (if stringp(op0) { op0 } else { op0.to_string() });
        let dsts = xa_air_inst_dsts(ins);
        let args = xa_air_inst_args(ins);
        if (((op == "call") || (op == "call.u")) &&
            pairp(dsts) &&
            tail(dsts).is_none() &&
            pairp(args) &&
            al_truthy(&(xa_air_opt_l_sl_call_attrs_ok_p(ins, caller_vt)))) {
            let cnm = xa_air_v_callee_name(args);
            let ent = (if (stringp(cnm) && (!(cnm == self_nm))) { lcands.get(cnm) } else { None });
            let d0 = head(dsts);
            if (pairp(ent) &&
                (!((nth(1, ent)).is_none())) &&
                al_truthy(&({
                    let cfn = nth(0, ent);
                    let bps = nth(2, ent);
                    let gp_m = nth(3, ent);
                    let cblks = xa_air_fn_blocks(cfn);
                    if (xa_list_len(tail(args)) == xa_list_len(bps)) {
                        if (xa_air_v_dst_type(d0).to_string() == head(xa_air_fn_rets(cfn)).to_string()) {
                            if al_truthy(&(xa_air_opt_l_sl_args_ty_ok_p(bps, tail(args), caller_vt))) {
                                if al_truthy(&(xa_air_opt_l_sl_args_fix_p(bps, tail(args), gp_m, caller_vt, caller_fm))) {
                                    if al_truthy(&(xa_air_opt_l_sl_args_facts_ok_dh(tail(args), bps, caller_vt, caller_blks, caller_fm, dom_hi))) {
                                        xa_air_opt_l_sl_loop_rets_ok_p(cblks, 0, cblks.len(), xa_air_fn_valtbl(cfn), xa_air_inst_facts(ins))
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
                vec![i, nth(0, ent), d0, tail(args), xa_air_inst_facts(ins)]
            } else {
                xa_air_opt_l_sl_find_nt_loop(insts, al_wrap((i + 1)), n, lcands, self_nm, caller_vt, caller_blks, caller_fm, dom_hi)
            }
        } else {
            xa_air_opt_l_sl_find_nt_loop(insts, al_wrap((i + 1)), n, lcands, self_nm, caller_vt, caller_blks, caller_fm, dom_hi)
        }
    }
}

/// Merge effects of all spliced cyclic callees in `cfns` onto `fn` (including `div` bit 64 unless `fn` is `total`).
// local
fn xa_air_opt_l_sl_merge_effs(fn_: Val, cfns: Val) -> Val {
    if cfns.is_none() {
        fn_
    } else {
        xa_air_opt_l_sl_merge_effs(xa_air_opt_ll_merge_eff(fn_, head(cfns)), tail(cfns))
    }
}

/// Splice pure-scalar / single-site `nogc` memory-loop tailcalls and non-tail loop calls into `fn`.
// local
fn xa_air_opt_l_sl_tail_loop_fn(fn_: Val, lcands: Val) -> Val {
    let blks = xa_air_fn_blocks(fn_);
    let nb = blks.len();
    if ((!(al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(fn_), "loop-opt"))))) ||
        al_truthy(&(xa_air_ipa_top_init_p(fn_))) ||
        (!mapp(xa_air_fn_valtbl(fn_))) ||
        (!mapp(xa_air_fn_blkidx(fn_))) ||
        (nb > 56) ||
        al_truthy(&(xa_air_opt_has_handler_p(blks, 0, nb))) ||
        al_truthy(&(xa_air_opt_l_sl_has_region_p(blks, 0, nb)))) {
        fn_
    } else {
        let self_nm = xa_air_fn_name(fn_).to_string();
        let caller_vt = xa_air_fn_valtbl(fn_);
        let caller_bi = xa_air_fn_blkidx(fn_);
        let caller_fm = xa_air_opt_l_sl_caller_fix_map(fn_, blks, nb);
        let upred = xa_air_opt_l_sl_uniq_preds(blks, 0, nb, caller_bi, HashMap::new());
        let rets = xa_air_fn_rets(fn_);
        let cret = (if (pairp(rets) && tail(rets).is_none()) { head(rets).to_string() } else { None });
        let pfx0 = xa_air_opt_l_sl_fresh_pfx("_lp", map_keys(caller_vt), map_keys(caller_bi), 0);
        let r = xa_air_opt_l_sl_tl_scan(fn_, blks, 0, nb, lcands, self_nm, caller_vt, caller_fm, upred, cret, pfx0, nb, 0, None, None, None, None);
        if (nth(2, r)).is_none() {
            fn_
        } else {
            let all_b = xa_air_list_to_vec(xa_append_fast(reverse(nth(0, r)), nth(1, r)));
            let fn1 = xa_air_opt_l_sl_merge_effs(xa_air_opt_rebuild_fn(fn_, all_b), nth(2, r));
            let fn2 = xa_air_opt_l_fn_core(fn1);
            let fn3 = (if al_truthy(&(nth(3, r))) { fn2 } else { xa_air_opt_licm_fn(fn2) });
            xa_air_opt_unbox_tag_iv_fn(xa_air_opt_l_demanded_mask_fn(xa_air_opt_l_alg_fold_fn(fn3)))
        }
    }
}

/// Scan blocks `b..nb-1` for single-site non-tail loop calls or plain/mutual tailcall loops; returns `(list upd-rev app-fwd cfns has-mut-call)`.
// local
fn xa_air_opt_l_sl_tl_scan(caller_fn: Val, blks: Val, b: Val, nb: Val, lcands: Val, self_nm: Val, caller_vt: Val, caller_fm: Val, upred: Val, cret: Val, pfx0: Val, next_id: Val, cnt: Val, bacc: Val, app_acc: Val, cfns: Val, has_mut: Val) -> Val {
    if (b >= nb) {
        vec![bacc, app_acc, cfns, has_mut]
    } else {
        let blk = al_vec_ref(blks, b);
        let insts = xa_air_blk_insts(blk);
        let ni = insts.len();
        let dom_hi = xa_air_opt_l_sl_dom_hi_walk(b, blks, upred, caller_vt, 4, cons(HashMap::new(), HashMap::new()));
        let nt = if (next_id < 60) {
            xa_air_opt_l_sl_find_nt_loop(insts, 0, ni, lcands, self_nm, caller_vt, blks, caller_fm, dom_hi)
        } else {
            None
        };
        if (!nt.is_none()) {
            let ci = nth(0, nt);
            let callee = nth(1, nt);
            let d0 = nth(2, nt);
            let cargs = nth(3, nt);
            let dfacts = nth(4, nt);
            let cblks = xa_air_fn_blocks(callee);
            let cnb = cblks.len();
            let pfx = concat(pfx0, concat(cnt.to_string(), "_"));
            let cont_nm = concat(pfx, "_cont");
            let cloned = xa_air_opt_l_sl_clone_loop_blks(cblks, 0, cnb, pfx, xa_air_fn_params(callee), cont_nm, next_id, None);
            let b0_nm = concat(pfx, concat("b_", xa_air_blk_name(cblks[0])));
            let b_pre = xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                xa_air_opt_l_sl_slice_insts(insts, 0, ci, None),
                xa_air_mk_term("jump", vec![vec![sym("blk-ref"), b0_nm, cargs]], None, None),
                xa_air_blk_attrs(blk)
            );
            let cparam = if dfacts.is_none() {
                vec![xa_air_v_dst_name(d0), xa_air_v_dst_type(d0)]
            } else {
                vec![xa_air_v_dst_name(d0), xa_air_v_dst_type(d0), dfacts]
            };
            let b_cont = xa_air_mk_blk(
                al_wrap((next_id + cnb)),
                cont_nm,
                vec![cparam],
                xa_air_opt_l_sl_slice_insts(insts, al_wrap((ci + 1)), ni, None),
                xa_air_blk_term(blk),
                None
            );
            xa_air_opt_l_sl_tl_scan(caller_fn, blks, al_wrap((b + 1)), nb, lcands, self_nm, caller_vt, caller_fm, upred, cret, pfx0, al_wrap((al_wrap((next_id + cnb)) + 1)), al_wrap((cnt + 1)), cons(b_pre, bacc), xa_append_fast(app_acc, xa_append_fast(cloned, vec![b_cont])), cons(callee, cfns), has_mut)
        } else {
            let tm = xa_air_blk_term(blk);
            let top = if tm.is_none() {
                ""
            } else {
                {
                    let o = xa_air_term_op(tm);
                    if stringp(o) {
                        o
                    } else {
                        o.to_string()
                    }
                }
            };
            let targs = (if tm.is_none() { None } else { xa_air_term_args(tm) });
            let cal_nm = if (((top == "tailcall") || (top == "tailcall.u")) &&
                    xa_air_term_attrs(tm).is_none() &&
                    pairp(targs) &&
                    stringp(cret)) {
                xa_air_v_callee_name(targs)
            } else {
                None
            };
            let ent = if (stringp(cal_nm) && (!(cal_nm == self_nm)) && (next_id < 60)) {
                lcands.get(cal_nm)
            } else {
                None
            };
            let callee = (if pairp(ent) { nth(0, ent) } else { None });
            let bps = (if pairp(ent) { nth(2, ent) } else { None });
            let gp_m = (if pairp(ent) { nth(3, ent) } else { None });
            let mut_tgt = (if pairp(ent) { nth(4, ent) } else { sym("bad") });
            let mut_ok = if al_eq(mut_tgt, sym("none")) {
                true
            } else {
                if (mut_tgt == self_nm) {
                    if al_truthy(&(xa_air_opt_l_sl_fn_nogc_p(caller_fn, self_nm, cal_nm))) {
                        xa_air_opt_l_sl_fn_nogc_p(callee, cal_nm, self_nm)
                    } else {
                        None
                    }
                } else {
                    None
                }
            };
            if ((!callee.is_none()) &&
                al_truthy(&(mut_ok)) &&
                (xa_list_len(tail(targs)) == xa_list_len(bps)) &&
                (cret == head(xa_air_fn_rets(callee)).to_string()) &&
                al_truthy(&(xa_air_opt_l_sl_args_ty_ok_p(bps, tail(targs), caller_vt))) &&
                al_truthy(&(xa_air_opt_l_sl_args_fix_p(bps, tail(targs), gp_m, caller_vt, caller_fm))) &&
                al_truthy(&(xa_air_opt_l_sl_args_facts_ok_dh(tail(targs), bps, caller_vt, blks, caller_fm, dom_hi)))) {
                let cblks = xa_air_fn_blocks(callee);
                let cnb = cblks.len();
                let pfx = concat(pfx0, concat(cnt.to_string(), "_"));
                let cloned = xa_air_opt_l_sl_clone_loop_blks(cblks, 0, cnb, pfx, xa_air_fn_params(callee), None, next_id, None);
                let b0_nm = concat(pfx, concat("b_", xa_air_blk_name(cblks[0])));
                let nblk = xa_air_mk_blk(
                    xa_air_blk_id(blk),
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    insts,
                    xa_air_mk_term("jump", vec![vec![sym("blk-ref"), b0_nm, tail(targs)]], xa_air_term_src(tm), None),
                    xa_air_blk_attrs(blk)
                );
                xa_air_opt_l_sl_tl_scan(caller_fn, blks, al_wrap((b + 1)), nb, lcands, self_nm, caller_vt, caller_fm, upred, cret, pfx0, al_wrap((next_id + cnb)), al_wrap((cnt + 1)), cons(nblk, bacc), xa_append_fast(app_acc, cloned), cons(callee, cfns), (if al_truthy(&(has_mut)) { has_mut } else { (!(al_eq(mut_tgt, sym("none")))) }))
            } else {
                xa_air_opt_l_sl_tl_scan(caller_fn, blks, al_wrap((b + 1)), nb, lcands, self_nm, caller_vt, caller_fm, upred, cret, pfx0, next_id, cnt, cons(blk, bacc), app_acc, cfns, has_mut)
            }
        }
    }
}

/// One sweep of loop splicing across `fns`.
// local
fn xa_air_opt_l_sl_tl_sweep(fns: Val, lcands: Val, acc: Val, chg: Val) -> Val {
    if fns.is_none() {
        cons(reverse(acc), chg)
    } else {
        let f0 = head(fns);
        let f1 = xa_air_opt_l_sl_tail_loop_fn(f0, lcands);
        xa_air_opt_l_sl_tl_sweep(tail(fns), lcands, cons(f1, acc), (if al_truthy(&(chg)) { chg } else { (!(al_eq(f1, f0))) }))
    }
}

/// Bounded loop splice fixpoint (up to `rem` sweeps so nested pure loops collapse into their entry export).
// local
fn xa_air_opt_l_sl_tl_iter(fns: Val, rem: Val) -> Val {
    if (rem <= 0) {
        fns
    } else {
        let cc = xa_air_opt_l_sl_call_counts(fns, HashMap::new());
        let lc = xa_air_opt_l_sl_loop_collect(fns, cc, HashMap::new());
        if (lc.len() == 0) {
            fns
        } else {
            let r = xa_air_opt_l_sl_tl_sweep(fns, lc, None, None);
            if tail(r).is_none() {
                head(r)
            } else {
                xa_air_opt_l_sl_tl_iter(head(r), al_wrap((rem - 1)))
            }
        }
    }
}

/// Bounded straight-line inlining fixpoint (up to `rem` sweeps so 3-4 level pure-ALU helper chains collapse completely).
// local
fn xa_air_opt_l_sl_mod_iter(fns: Val, rem: Val) -> Val {
    if (rem <= 0) {
        fns
    } else {
        let cands = xa_air_opt_l_sl_collect(fns, HashMap::new());
        if (cands.len() == 0) {
            fns
        } else {
            let s = xa_air_opt_l_sl_mod_sweep(fns, cands, None, None);
            if tail(s).is_none() {
                head(s)
            } else {
                xa_air_opt_l_sl_mod_iter(head(s), al_wrap((rem - 1)))
            }
        }
    }
}

/// Post-PTW/loop-versioning/splice algebraic fold + unbox-tag-iv pass over `fns`.
// local
fn xa_air_opt_l_sl_post_alg(fns: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        let f0 = head(fns);
        let f1 = xa_air_opt_l_alg_fold_fn(f0);
        let f2 = xa_air_opt_unbox_tag_iv_fn(f1);
        let f3 = (if al_eq(f2, f1) { f2 } else { xa_air_opt_l_alg_fold_fn(f2) });
        xa_air_opt_l_sl_post_alg(tail(fns), cons(f3, acc))
    }
}

/// Pre-splice tagged-IV unboxing pass over `fns` so loop callees unbox while retaining IPA `(range ...)` facts.
// local
fn xa_air_opt_l_sl_pre_uiv(fns: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        xa_air_opt_l_sl_pre_uiv(tail(fns), cons(xa_air_opt_unbox_tag_iv_fn(head(fns)), acc))
    }
}

/// Module pass: inline pure-ALU straight-line helpers, pre-unbox tagged IVs, splice loops, and run post-LV/PTW algebraic folds.
pub fn xa_air_opt_l_inline_straight_mod(fns: Val) -> Val {
    xa_air_opt_l_sl_post_alg(xa_air_opt_l_sl_tl_iter(xa_air_opt_l_sl_pre_uiv(xa_air_opt_l_sl_mod_iter(fns, 4), None), 4), None)
}

/// Whitelist of pure, trap-free, cheap scalar ALU opcodes safe to speculate across a branch into `l.select`.
// local
fn xa_air_opt_l_ic_op_ok_p(op: Val) -> Val {
    (
        (op == "h.const") ||
        (
            (op == "l.val.bits") ||
            (
                (op == "l.fix.word") ||
                (
                    (op == "l.select") ||
                    (
                        (op == "l.add") ||
                        (
                            (op == "l.sub") ||
                            (
                                (op == "l.mul") ||
                                (
                                    (op == "l.and") ||
                                    (
                                        (op == "l.or") ||
                                        (
                                            (op == "l.xor") ||
                                            (
                                                (op == "l.shl") ||
                                                (
                                                    (op == "l.shr") ||
                                                    (
                                                        (op == "l.sar") ||
                                                        (
                                                            (op == "l.neg") ||
                                                            (
                                                                (op == "l.not") ||
                                                                (
                                                                    (op == "l.eq") ||
                                                                    (
                                                                        (op == "l.ne") ||
                                                                        (
                                                                            (op == "l.lt") ||
                                                                            (
                                                                                (op == "l.le") ||
                                                                                (
                                                                                    (op == "l.gt") ||
                                                                                    (
                                                                                        (op == "l.ge") ||
                                                                                        (
                                                                                            (op == "l.ult") ||
                                                                                            (
                                                                                                (op == "l.ule") ||
                                                                                                (
                                                                                                    (op == "l.ugt") ||
                                                                                                    ((op == "l.uge") || ((op == "l.zext") || ((op == "l.sext") || (op == "l.trunc"))))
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
}

/// Scalar value types accepted by `l.select` across x86-64, AArch64, and Wasm32 backends.
// local
fn xa_air_opt_l_ic_sel_ty_p(ty: Val) -> Val {
    let ts = (if stringp(ty) { ty } else { ty.to_string() });
    (
        (ts == "i64") ||
        (
            (ts == "i32") ||
            (
                (ts == "i16") ||
                (
                    (ts == "i8") ||
                    ((ts == "b1") || ((ts == "val") || ((ts == "ptr") || ((ts == "f64") || (ts == "f32")))))
                )
            )
        )
    )
}

/// True when `op` is an integer comparison whose output fuses with an immediately following `l.select`.
// local
fn xa_air_opt_l_ic_cmp_op_p(op: Val) -> Val {
    (
        (op == "l.eq") ||
        (
            (op == "l.ne") ||
            (
                (op == "l.lt") ||
                (
                    (op == "l.le") ||
                    (
                        (op == "l.gt") ||
                        (
                            (op == "l.ge") ||
                            ((op == "l.ult") || ((op == "l.ule") || ((op == "l.ugt") || (op == "l.uge"))))
                        )
                    )
                )
            )
        )
    )
}

/// Verify all instructions `i..n-1` of a candidate arm are pure, single-dst, trap-free scalar ALU ops.
// local
fn xa_air_opt_l_ic_arm_ok_p(insts: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let ins = al_vec_ref(insts, i);
        let op0 = xa_air_inst_op(ins);
        let op = (if stringp(op0) { op0 } else { op0.to_string() });
        let dsts = xa_air_inst_dsts(ins);
        let args = xa_air_inst_args(ins);
        if (!(pairp(dsts) && tail(dsts).is_none())) {
            None
        } else if (!al_truthy(&(xa_air_opt_l_ic_op_ok_p(op)))) {
            None
        } else if (op == "h.const") {
            let a0 = (if pairp(args) { head(args) } else { None });
            if (pairp(a0) &&
                (al_eq(head(a0), sym("imm-i")) ||
                    al_eq(head(a0), sym("imm-nil")) ||
                    al_eq(head(a0), sym("imm-t")))) {
                xa_air_opt_l_ic_arm_ok_p(insts, al_wrap((i + 1)), n)
            } else {
                None
            }
        } else if ((op == "l.shl") || (op == "l.shr") || (op == "l.sar")) {
            let a1 = (if (pairp(args) && pairp(tail(args))) { nth(1, args) } else { None });
            if (pairp(a1) &&
                al_eq(head(a1), sym("imm-i")) &&
                al_truthy(&(xa_air_opt_l_dm_fx_p(nth(1, a1)))) &&
                (nth(1, a1) >= 0) &&
                (nth(1, a1) < 64)) {
                xa_air_opt_l_ic_arm_ok_p(insts, al_wrap((i + 1)), n)
            } else {
                None
            }
        } else {
            xa_air_opt_l_ic_arm_ok_p(insts, al_wrap((i + 1)), n)
        }
    }
}

/// Strip branch-predicated facts/attrs from hoisted instructions (except unconditional `h.const` facts).
// local
fn xa_air_opt_l_ic_strip_inst(ins: Val) -> Val {
    let op0 = xa_air_inst_op(ins);
    let op = (if stringp(op0) { op0 } else { op0.to_string() });
    if (op == "h.const") {
        ins
    } else {
        xa_air_mk_inst(xa_air_inst_dsts(ins), op0, xa_air_inst_args(ins), None, xa_air_inst_src(ins), None)
    }
}

/// True when any operand in `ops` is `(var nm)`.
// local
fn xa_air_opt_l_ic_ops_use_p(ops: Val, nm: Val) -> Val {
    if ops.is_none() {
        None
    } else if (al_eq(xa_air_v_op_tag(head(ops)), sym("var")) && (xa_air_v_op_arg1(head(ops)) == nm)) {
        true
    } else {
        xa_air_opt_l_ic_ops_use_p(tail(ops), nm)
    }
}

/// True when any instruction in `insts[i..n-1]` uses `(var nm)`.
// local
fn xa_air_opt_l_ic_vec_uses_p(insts: Val, i: Val, n: Val, nm: Val) -> Val {
    if (i >= n) {
        None
    } else if al_truthy(&(xa_air_opt_l_ic_ops_use_p(xa_air_inst_args(al_vec_ref(insts, i)), nm))) {
        true
    } else {
        xa_air_opt_l_ic_vec_uses_p(insts, al_wrap((i + 1)), n, nm)
    }
}

/// Collect single-dst type bindings from an arm instruction vector into `tm`.
// local
fn xa_air_opt_l_ic_arm_types(insts: Val, i: Val, n: Val, tm: Val) -> Val {
    if (i >= n) {
        tm
    } else {
        let d0 = head(xa_air_inst_dsts(al_vec_ref(insts, i)));
        xa_air_opt_l_ic_arm_types(insts, al_wrap((i + 1)), n, map_put(tm, xa_air_v_dst_name(d0), xa_air_v_dst_type(d0).to_string()))
    }
}

/// Resolve type string of `'var` operand `opnd` from `valtbl` or hoisted-arm type map `tm`, else nil.
// local
fn xa_air_opt_l_ic_var_ty(opnd: Val, valtbl: Val, tm: Val) -> Val {
    if (!(al_eq(xa_air_v_op_tag(opnd), sym("var")))) {
        None
    } else {
        let nm = xa_air_v_op_arg1(opnd);
        let t0 = tm.get(nm);
        if stringp(t0) {
            t0
        } else {
            let ty = xa_air_v_op_type(opnd, valtbl);
            if ty.is_none() {
                None
            } else if stringp(ty) {
                ty
            } else {
                ty.to_string()
            }
        }
    }
}

/// First fresh SSA name `ic_s_<n>` absent from `valtbl`, `blkidx`, and `used`.
// local
fn xa_air_opt_l_ic_fresh(n: Val, valtbl: Val, blkidx: Val, used: Val) -> Val {
    let nm = concat("ic_s_", n.to_string());
    if ((!valtbl.get(nm).is_none()) || (!blkidx.get(nm).is_none()) || used.contains_key(nm)) {
        xa_air_opt_l_ic_fresh(al_wrap((n + 1)), valtbl, blkidx, used)
    } else {
        cons(nm, al_wrap((n + 1)))
    }
}

/// True when `opnd` is proven `fix` in `valtbl` or `fm` (from `l.fix.word` / integer `h.const`).
// local
fn xa_air_opt_l_ic_fix_p(opnd: Val, valtbl: Val, fm: Val) -> Val {
    if al_eq(xa_air_v_op_tag(opnd), sym("var")) {
        {
            let nm = xa_air_v_op_arg1(opnd);
            if fm.contains_key(nm) {
                true
            } else {
                xa_air_v_has_fact_p(xa_air_v_val_facts(nm, valtbl), "fix")
            }
        }
    } else {
        None
    }
}

/// Collect proven-`fix` dst names from pure arm instructions `i..n-1` into `fm`.
// local
fn xa_air_opt_l_ic_arm_fix(insts: Val, i: Val, n: Val, valtbl: Val, fm: Val) -> Val {
    if (i >= n) {
        fm
    } else {
        let ins = al_vec_ref(insts, i);
        let op0 = xa_air_inst_op(ins);
        let op = (if stringp(op0) { op0 } else { op0.to_string() });
        let dnm = xa_air_v_dst_name(head(xa_air_inst_dsts(ins)));
        let args = xa_air_inst_args(ins);
        let is_fx = if (op == "l.fix.word") {
            true
        } else {
            al_or(
                if (op == "h.const") {
                    if pairp(args) {
                        if al_eq(xa_air_v_op_tag(head(args)), sym("imm-i")) {
                            xa_air_l_fixnum_fits(xa_air_v_op_arg1(head(args)))
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                },
                || if (op == "l.select") {
                    if pairp(args) {
                        if pairp(tail(args)) {
                            if pairp(tail(tail(args))) {
                                if al_truthy(&(xa_air_opt_l_ic_fix_p(nth(1, args), valtbl, fm))) {
                                    xa_air_opt_l_ic_fix_p(nth(2, args), valtbl, fm)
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
            )
        };
        xa_air_opt_l_ic_arm_fix(insts, al_wrap((i + 1)), n, valtbl, (if al_truthy(&(is_fx)) { map_put(fm, dnm, true) } else { fm }))
    }
}

/// Build select instructions and final arg list for join parameters `jps`, true-args `tas`, false-args `fas`.
/// Returns `(list sel-insts-fwd final-args next-n used1)` or nil if any operand pair is incompatible.
// local
fn xa_air_opt_l_ic_build_sels(c_op: Val, jps: Val, tas: Val, fas: Val, src: Val, valtbl: Val, blkidx: Val, tm: Val, fm: Val, n: Val, used: Val, sels: Val, args: Val) -> Val {
    if jps.is_none() {
        vec![reverse(sels), reverse(args), n, used]
    } else if (tas.is_none() || fas.is_none()) {
        None
    } else {
        let ta = head(tas);
        let fa = head(fas);
        let pty = (if stringp(head(jps)) { head(jps) } else { xa_air_v_param_type(head(jps)).to_string() });
        if (ta == fa) {
            xa_air_opt_l_ic_build_sels(c_op, tail(jps), tail(tas), tail(fas), src, valtbl, blkidx, tm, fm, n, used, sels, cons(ta, args))
        } else {
            let tt = xa_air_opt_l_ic_var_ty(ta, valtbl, tm);
            let ft = xa_air_opt_l_ic_var_ty(fa, valtbl, tm);
            if (stringp(tt) &&
                stringp(ft) &&
                (tt == pty) &&
                (ft == pty) &&
                al_truthy(&(xa_air_opt_l_ic_sel_ty_p(pty)))) {
                let fr = xa_air_opt_l_ic_fresh(n, valtbl, blkidx, used);
                let snm = head(fr);
                let fcts = if ((pty == "val") &&
                        al_truthy(&(xa_air_opt_l_ic_fix_p(ta, valtbl, fm))) &&
                        al_truthy(&(xa_air_opt_l_ic_fix_p(fa, valtbl, fm)))) {
                    vec!["fix"]
                } else {
                    None
                };
                let si = xa_air_mk_inst(vec![vec![snm, pty]], "l.select", vec![c_op, ta, fa], fcts, src, None);
                xa_air_opt_l_ic_build_sels(c_op, tail(jps), tail(tas), tail(fas), src, valtbl, blkidx, tm, (if pairp(fcts) { map_put(fm, snm, true) } else { fm }), tail(fr), map_put(used, snm, true), cons(si, sels), cons(vec![sym("var"), snm], args))
            } else {
                None
            }
        }
    }
}

/// Append stripped instructions from `vec[i..n-1]` onto reversed accumulator `acc`.
// local
fn xa_air_opt_l_ic_push_arm(v: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        xa_air_opt_l_ic_push_arm(v, al_wrap((i + 1)), n, cons(xa_air_opt_l_ic_strip_inst(al_vec_ref(v, i)), acc))
    }
}

/// Push list `xs` in order onto reversed accumulator `acc`.
// local
fn xa_air_opt_l_ic_push_list(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xa_air_opt_l_ic_push_list(tail(xs), cons(head(xs), acc))
    }
}

/// Push vector slice `v[i..n-1]` verbatim onto reversed accumulator `acc`.
pub fn xa_air_opt_l_ic_push_vec(v: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        xa_air_opt_l_ic_push_vec(v, al_wrap((i + 1)), n, cons(al_vec_ref(v, i), acc))
    }
}

/// Combine `p-insts` with hoisted `t-insts`/`e-insts` and `sel-insts`, placing arms before a trailing `c = l.<cmp>`
/// when neither arm references `c` so backends fuse `cmp` + `cmovcc`/`csel` directly.
// local
fn xa_air_opt_l_ic_splice_insts(p_insts: Val, c_name: Val, t_insts: Val, e_insts: Val, sel_insts: Val) -> Val {
    let np = p_insts.len();
    let nt = (if t_insts.is_none() { 0 } else { t_insts.len() });
    let ne = (if e_insts.is_none() { 0 } else { e_insts.len() });
    let last_i = (if (np > 0) { al_vec_ref(p_insts, al_wrap((np - 1))) } else { None });
    let l_dsts = (if last_i.is_none() { None } else { xa_air_inst_dsts(last_i) });
    let l_op = if last_i.is_none() {
        ""
    } else {
        {
            let o = xa_air_inst_op(last_i);
            if stringp(o) {
                o
            } else {
                o.to_string()
            }
        }
    };
    let hoist_before_cmp = if (np > 0) {
        if pairp(l_dsts) {
            if tail(l_dsts).is_none() {
                if (xa_air_v_dst_name(head(l_dsts)) == c_name) {
                    if al_truthy(&(xa_air_opt_l_ic_cmp_op_p(l_op))) {
                        (
                            ((nt == 0) || (!(al_truthy(&(xa_air_opt_l_ic_vec_uses_p(t_insts, 0, nt, c_name)))))) &&
                            ((ne == 0) || (!(al_truthy(&(xa_air_opt_l_ic_vec_uses_p(e_insts, 0, ne, c_name))))))
                        )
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
    if al_truthy(&(hoist_before_cmp)) {
        let a0 = xa_air_opt_l_ic_push_vec(p_insts, 0, al_wrap((np - 1)), None);
        let a1 = (if (nt == 0) { a0 } else { xa_air_opt_l_ic_push_arm(t_insts, 0, nt, a0) });
        let __th_1 = (if (ne == 0) { a1 } else { xa_air_opt_l_ic_push_arm(e_insts, 0, ne, a1) });
        let __th_2 = cons(last_i, __th_1);
        let __th_3 = xa_air_opt_l_ic_push_list(sel_insts, __th_2);
        let __th_4 = reverse(__th_3);
        xa_air_list_to_vec(__th_4)
    } else {
        let a0 = xa_air_opt_l_ic_push_vec(p_insts, 0, np, None);
        let a1 = (if (nt == 0) { a0 } else { xa_air_opt_l_ic_push_arm(t_insts, 0, nt, a0) });
        let __th_1 = (if (ne == 0) { a1 } else { xa_air_opt_l_ic_push_arm(e_insts, 0, ne, a1) });
        let __th_2 = xa_air_opt_l_ic_push_list(sel_insts, __th_1);
        let __th_3 = reverse(__th_2);
        xa_air_list_to_vec(__th_3)
    }
}

/// True when block `blk` (id `bid`) is a valid single-predecessor pure-ALU arm (`<= 5` insts, no params/attrs).
// local
fn xa_air_opt_l_ic_valid_arm_p(blk: Val, bid: Val, p_id: Val, ic: Val, dead: Val, mod_m: Val) -> Val {
    if (!(bid == p_id)) {
        if (!(bid == 0)) {
            if (!dead.contains_key(bid)) {
                if (!mod_m.contains_key(bid)) {
                    if (ic.get(bid) == 1) {
                        if xa_air_blk_params(blk).is_none() {
                            if al_truthy(&(xa_air_opt_l_fd_plain_blk_p(blk))) {
                                {
                                    let ni = xa_air_blk_insts(blk).len();
                                    (if (ni <= 18) { xa_air_opt_l_ic_arm_ok_p(xa_air_blk_insts(blk), 0, ni) } else { None })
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
}

/// If `blk` is a shared (`ic > 1`) plain 0-param block whose sole instruction is `(= (d val) (h.const (i K)))`
/// ending in `(ret d)`, clone that single const instruction with a fresh SSA name; returns `(list insts-vec ret-op next-n used1)` or nil.
// local
fn xa_air_opt_l_ic_shared_cret(blk: Val, bid: Val, p_id: Val, dead: Val, mod_m: Val, valtbl: Val, blkidx: Val, n: Val, used: Val) -> Val {
    if ((bid == p_id) ||
        (bid == 0) ||
        dead.contains_key(bid) ||
        mod_m.contains_key(bid) ||
        (!xa_air_blk_params(blk).is_none()) ||
        (!al_truthy(&(xa_air_opt_l_fd_plain_blk_p(blk))))) {
        None
    } else {
        let rv = xa_air_opt_l_ic_ret1(blk);
        let insts = xa_air_blk_insts(blk);
        if ((!rv.is_none()) && al_eq(xa_air_v_op_tag(rv), sym("var")) && (insts.len() == 1)) {
            let ins = insts[0];
            let dsts = xa_air_inst_dsts(ins);
            let op0 = xa_air_inst_op(ins);
            let op = (if stringp(op0) { op0 } else { op0.to_string() });
            let args = xa_air_inst_args(ins);
            if ((op == "h.const") &&
                pairp(dsts) &&
                tail(dsts).is_none() &&
                (xa_air_v_dst_name(head(dsts)) == xa_air_v_op_arg1(rv)) &&
                pairp(args) &&
                al_eq(head(head(args)), sym("imm-i"))) {
                let fr = xa_air_opt_l_ic_fresh(n, valtbl, blkidx, used);
                let fnm = head(fr);
                let nins = xa_air_mk_inst(
                    vec![vec![fnm, xa_air_v_dst_type(head(dsts))]],
                    xa_air_inst_op(ins),
                    args,
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                );
                vec![xa_air_list_to_vec(vec![nins]), vec![sym("var"), fnm], tail(fr), map_put(used, fnm, true)]
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Handle 2-ret if-conversion where at least one arm is a shared 1-inst `h.const` ret block (cloned with a fresh SSA name).
// local
fn xa_air_opt_l_ic_try_ret2_shared(blk: Val, b: Val, bt: Val, be: Val, t_id: Val, e_id: Val, t_ok: Val, e_ok: Val, c_op: Val, c_name: Val, src: Val, valtbl: Val, blkidx: Val, dead: Val, mod_m: Val, n: Val, used: Val) -> Val {
    let vt0 = (if al_truthy(&(t_ok)) { xa_air_opt_l_ic_ret1(bt) } else { None });
    let ve0 = (if al_truthy(&(e_ok)) { xa_air_opt_l_ic_ret1(be) } else { None });
    let ct = if (!vt0.is_none()) {
        None
    } else {
        xa_air_opt_l_ic_shared_cret(bt, t_id, b, dead, mod_m, valtbl, blkidx, n, used)
    };
    let n1 = (if ct.is_none() { n } else { nth(2, ct) });
    let u1 = (if ct.is_none() { used } else { nth(3, ct) });
    let ce = if (!ve0.is_none()) {
        None
    } else {
        xa_air_opt_l_ic_shared_cret(be, e_id, b, dead, mod_m, valtbl, blkidx, n1, u1)
    };
    if ((t_id == e_id) || (vt0.is_none() && ct.is_none()) || (ve0.is_none() && ce.is_none())) {
        None
    } else {
        let ti = (if ct.is_none() { xa_air_blk_insts(bt) } else { nth(0, ct) });
        let ei = (if ce.is_none() { xa_air_blk_insts(be) } else { nth(0, ce) });
        let vt = (if ct.is_none() { vt0 } else { nth(1, ct) });
        let ve = (if ce.is_none() { ve0 } else { nth(1, ce) });
        let n2 = (if ce.is_none() { n1 } else { nth(2, ce) });
        let u2 = (if ce.is_none() { u1 } else { nth(3, ce) });
        let dids = xa_append_fast(
            (if ct.is_none() { vec![t_id] } else { None }),
            (if ce.is_none() { vec![e_id] } else { None })
        );
        if (al_wrap((ti.len() + ei.len())) > 28) {
            None
        } else {
            let tm1 = xa_air_opt_l_ic_arm_types(ei, 0, ei.len(), xa_air_opt_l_ic_arm_types(ti, 0, ti.len(), HashMap::new()));
            let fm1 = xa_air_opt_l_ic_arm_fix(ei, 0, ei.len(), valtbl, xa_air_opt_l_ic_arm_fix(ti, 0, ti.len(), valtbl, HashMap::new()));
            let rty = xa_air_opt_l_ic_var_ty(vt, valtbl, tm1);
            let sr = if stringp(rty) {
                xa_air_opt_l_ic_build_sels(c_op, vec![rty], vec![vt], vec![ve], src, valtbl, blkidx, tm1, fm1, n2, u2, None, None)
            } else {
                None
            };
            if sr.is_none() {
                None
            } else {
                let ninsts = xa_air_opt_l_ic_splice_insts(xa_air_blk_insts(blk), c_name, ti, ei, nth(0, sr));
                let nterm = xa_air_mk_term("ret", nth(1, sr), src, None);
                vec![
                    xa_air_mk_blk(
                        xa_air_blk_id(blk),
                        xa_air_blk_name(blk),
                        xa_air_blk_params(blk),
                        ninsts,
                        nterm,
                        xa_air_blk_attrs(blk)
                    ),
                    dids,
                    nth(2, sr),
                    nth(3, sr)
                ]
            }
        }
    }
}

/// Single-value `ret` operand of `blk`, or nil.
// local
fn xa_air_opt_l_ic_ret1(blk: Val) -> Val {
    let tm = xa_air_blk_term(blk);
    let op = if tm.is_none() {
        ""
    } else {
        {
            let o = xa_air_term_op(tm);
            if stringp(o) {
                o
            } else {
                o.to_string()
            }
        }
    };
    let args = (if tm.is_none() { None } else { xa_air_term_args(tm) });
    if ((op == "ret") && pairp(args) && tail(args).is_none()) {
        head(args)
    } else {
        None
    }
}

/// Attempt to if-convert block `b` into straight-line `l.select` (diamond to J, triangle to J, or 2-ret diamond).
/// Returns `(list new-blk dead-ids next-n used1)` or nil.
// local
fn xa_air_opt_l_ic_try_blk(blk: Val, b: Val, blocks: Val, blkidx: Val, valtbl: Val, ic: Val, dead: Val, mod_m: Val, n: Val, used: Val) -> Val {
    let tm = xa_air_blk_term(blk);
    let op = if tm.is_none() {
        ""
    } else {
        {
            let o = xa_air_term_op(tm);
            if stringp(o) {
                o
            } else {
                o.to_string()
            }
        }
    };
    let targs = (if (op == "br") { xa_air_term_args(tm) } else { None });
    if (!(pairp(targs) &&
        (xa_list_len(targs) == 3) &&
        al_eq(xa_air_v_op_tag(nth(0, targs)), sym("var")) &&
        al_eq(xa_air_v_op_tag(nth(1, targs)), sym("blk-ref")) &&
        al_eq(xa_air_v_op_tag(nth(2, targs)), sym("blk-ref")))) {
        None
    } else {
        let c_op = nth(0, targs);
        let c_name = xa_air_v_op_arg1(c_op);
        let t_ref = nth(1, targs);
        let e_ref = nth(2, targs);
        let t_id = blkidx.get(nth(1, t_ref));
        let e_id = blkidx.get(nth(1, e_ref));
        let t_ea = nth(2, t_ref);
        let e_ea = nth(2, e_ref);
        let src = xa_air_term_src(tm);
        if (t_id.is_none() || e_id.is_none() || (t_id == b) || (e_id == b)) {
            None
        } else {
            let bt = al_vec_ref(blocks, t_id);
            let be = al_vec_ref(blocks, e_id);
            let t_ok = (if t_ea.is_none() { xa_air_opt_l_ic_valid_arm_p(bt, t_id, b, ic, dead, mod_m) } else { None });
            let e_ok = (if e_ea.is_none() { xa_air_opt_l_ic_valid_arm_p(be, e_id, b, ic, dead, mod_m) } else { None });
            let tj = (if al_truthy(&(t_ok)) { xa_air_opt_l_fd_jump(bt, blkidx) } else { None });
            let ej = (if al_truthy(&(e_ok)) { xa_air_opt_l_fd_jump(be, blkidx) } else { None });
            if (al_truthy(&(t_ok)) &&
                al_truthy(&(e_ok)) &&
                (!(t_id == e_id)) &&
                (!tj.is_none()) &&
                (!ej.is_none()) &&
                (head(tj) == head(ej))) {
                let j_id = head(tj);
                let bj = al_vec_ref(blocks, j_id);
                let jps = xa_air_blk_params(bj);
                let ti = xa_air_blk_insts(bt);
                let ei = xa_air_blk_insts(be);
                if ((!(j_id == b)) &&
                    (!(j_id == 0)) &&
                    (!(j_id == t_id)) &&
                    (!(j_id == e_id)) &&
                    pairp(jps) &&
                    (xa_list_len(jps) <= 2) &&
                    (al_wrap((ti.len() + ei.len())) <= 14)) {
                    let tm1 = xa_air_opt_l_ic_arm_types(ei, 0, ei.len(), xa_air_opt_l_ic_arm_types(ti, 0, ti.len(), HashMap::new()));
                    let fm1 = xa_air_opt_l_ic_arm_fix(ei, 0, ei.len(), valtbl, xa_air_opt_l_ic_arm_fix(ti, 0, ti.len(), valtbl, HashMap::new()));
                    let sr = xa_air_opt_l_ic_build_sels(c_op, jps, tail(tj), tail(ej), src, valtbl, blkidx, tm1, fm1, n, used, None, None);
                    if sr.is_none() {
                        None
                    } else {
                        let ninsts = xa_air_opt_l_ic_splice_insts(xa_air_blk_insts(blk), c_name, ti, ei, nth(0, sr));
                        let nterm = xa_air_mk_term("jump", vec![vec![sym("blk-ref"), xa_air_blk_name(bj), nth(1, sr)]], src, None);
                        vec![
                            xa_air_mk_blk(
                                xa_air_blk_id(blk),
                                xa_air_blk_name(blk),
                                xa_air_blk_params(blk),
                                ninsts,
                                nterm,
                                xa_air_blk_attrs(blk)
                            ),
                            vec![t_id, e_id],
                            nth(2, sr),
                            nth(3, sr)
                        ]
                    }
                } else {
                    None
                }
            } else if (t_ea.is_none() &&
                e_ea.is_none() &&
                (!(t_id == e_id)) &&
                (!xa_air_opt_l_ic_ret1(bt).is_none()) &&
                (!xa_air_opt_l_ic_ret1(be).is_none())) {
                xa_air_opt_l_ic_try_ret2_shared(blk, b, bt, be, t_id, e_id, t_ok, e_ok, c_op, c_name, src, valtbl, blkidx, dead, mod_m, n, used)
            } else if (al_truthy(&(t_ok)) && (!tj.is_none()) && (head(tj) == e_id) && (!(e_id == 0))) {
                let bj = be;
                let jps = xa_air_blk_params(bj);
                let ti = xa_air_blk_insts(bt);
                if (pairp(jps) && (xa_list_len(jps) <= 2)) {
                    let tm1 = xa_air_opt_l_ic_arm_types(ti, 0, ti.len(), HashMap::new());
                    let fm1 = xa_air_opt_l_ic_arm_fix(ti, 0, ti.len(), valtbl, HashMap::new());
                    let sr = xa_air_opt_l_ic_build_sels(c_op, jps, tail(tj), e_ea, src, valtbl, blkidx, tm1, fm1, n, used, None, None);
                    if sr.is_none() {
                        None
                    } else {
                        let ninsts = xa_air_opt_l_ic_splice_insts(xa_air_blk_insts(blk), c_name, ti, None, nth(0, sr));
                        let nterm = xa_air_mk_term("jump", vec![vec![sym("blk-ref"), xa_air_blk_name(bj), nth(1, sr)]], src, None);
                        vec![
                            xa_air_mk_blk(
                                xa_air_blk_id(blk),
                                xa_air_blk_name(blk),
                                xa_air_blk_params(blk),
                                ninsts,
                                nterm,
                                xa_air_blk_attrs(blk)
                            ),
                            vec![t_id],
                            nth(2, sr),
                            nth(3, sr)
                        ]
                    }
                } else {
                    None
                }
            } else if (al_truthy(&(e_ok)) && (!ej.is_none()) && (head(ej) == t_id) && (!(t_id == 0))) {
                let bj = bt;
                let jps = xa_air_blk_params(bj);
                let ei = xa_air_blk_insts(be);
                if (pairp(jps) && (xa_list_len(jps) <= 2)) {
                    let tm1 = xa_air_opt_l_ic_arm_types(ei, 0, ei.len(), HashMap::new());
                    let fm1 = xa_air_opt_l_ic_arm_fix(ei, 0, ei.len(), valtbl, HashMap::new());
                    let sr = xa_air_opt_l_ic_build_sels(c_op, jps, t_ea, tail(ej), src, valtbl, blkidx, tm1, fm1, n, used, None, None);
                    if sr.is_none() {
                        None
                    } else {
                        let ninsts = xa_air_opt_l_ic_splice_insts(xa_air_blk_insts(blk), c_name, None, ei, nth(0, sr));
                        let nterm = xa_air_mk_term("jump", vec![vec![sym("blk-ref"), xa_air_blk_name(bj), nth(1, sr)]], src, None);
                        vec![
                            xa_air_mk_blk(
                                xa_air_blk_id(blk),
                                xa_air_blk_name(blk),
                                xa_air_blk_params(blk),
                                ninsts,
                                nterm,
                                xa_air_blk_attrs(blk)
                            ),
                            vec![e_id],
                            nth(2, sr),
                            nth(3, sr)
                        ]
                    }
                } else {
                    None
                }
            } else if ((t_id == e_id) && (!(t_id == 0))) {
                let bj = bt;
                let jps = xa_air_blk_params(bj);
                if (pairp(jps) && (xa_list_len(jps) <= 2)) {
                    let sr = xa_air_opt_l_ic_build_sels(c_op, jps, t_ea, e_ea, src, valtbl, blkidx, HashMap::new(), HashMap::new(), n, used, None, None);
                    if sr.is_none() {
                        None
                    } else {
                        let ninsts = xa_air_opt_l_ic_splice_insts(xa_air_blk_insts(blk), c_name, None, None, nth(0, sr));
                        let nterm = xa_air_mk_term("jump", vec![vec![sym("blk-ref"), xa_air_blk_name(bj), nth(1, sr)]], src, None);
                        vec![
                            xa_air_mk_blk(
                                xa_air_blk_id(blk),
                                xa_air_blk_name(blk),
                                xa_air_blk_params(blk),
                                ninsts,
                                nterm,
                                xa_air_blk_attrs(blk)
                            ),
                            None,
                            nth(2, sr),
                            nth(3, sr)
                        ]
                    }
                } else {
                    None
                }
            } else {
                None
            }
        }
    }
}

/// Add block IDs in `ids` to map `m`.
// local
fn xa_air_opt_l_ic_mark_dead(ids: Val, m: Val) -> Val {
    if ids.is_none() {
        m
    } else {
        xa_air_opt_l_ic_mark_dead(tail(ids), map_put(m, head(ids), true))
    }
}

/// Compute incoming edge count map across all blocks `b..nb-1`.
pub fn xa_air_opt_l_ic_incnts(blocks: Val, b: Val, nb: Val, blkidx: Val, ic: Val) -> Val {
    if (b >= nb) {
        ic
    } else {
        let tm = xa_air_blk_term(al_vec_ref(blocks, b));
        xa_air_opt_l_ic_incnts(blocks, al_wrap((b + 1)), nb, blkidx, (if tm.is_none() { ic } else { xa_air_opt_l_fd_incnt_ops(xa_air_term_args(tm), blkidx, ic) }))
    }
}

/// Scan all blocks for one if-conversion pass: `(list blks-m changed)`.
// local
fn xa_air_opt_l_ic_scan(blocks: Val, b: Val, nb: Val, blkidx: Val, valtbl: Val, ic: Val, dead: Val, mod_m: Val, n: Val, used: Val, chg: Val) -> Val {
    if (b >= nb) {
        cons(mod_m, chg)
    } else if dead.contains_key(b) {
        xa_air_opt_l_ic_scan(blocks, al_wrap((b + 1)), nb, blkidx, valtbl, ic, dead, mod_m, n, used, chg)
    } else {
        let r = xa_air_opt_l_ic_try_blk(al_vec_ref(blocks, b), b, blocks, blkidx, valtbl, ic, dead, mod_m, n, used);
        if r.is_none() {
            xa_air_opt_l_ic_scan(blocks, al_wrap((b + 1)), nb, blkidx, valtbl, ic, dead, mod_m, n, used, chg)
        } else {
            xa_air_opt_l_ic_scan(blocks, al_wrap((b + 1)), nb, blkidx, valtbl, ic, xa_air_opt_l_ic_mark_dead(nth(1, r), dead), map_put(mod_m, b, nth(0, r)), nth(2, r), nth(3, r), true)
        }
    }
}

/// One bounded fixpoint iteration of pure-ALU diamond/triangle/2-ret if-conversion on `fn`.
/// True when any block in `blocks[b..nb-1]` contains an `h.case` body-edge instruction.
// local
fn xa_air_opt_l_ic_insts_hcase_p(insts: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        None
    } else if al_truthy(&({
        let o = xa_air_inst_op(al_vec_ref(insts, i));
        ((if stringp(o) { o } else { o.to_string() }) == "h.case")
    })) {
        true
    } else {
        xa_air_opt_l_ic_insts_hcase_p(insts, al_wrap((i + 1)), n)
    }
}

pub fn xa_air_opt_l_ic_has_hcase_p(blocks: Val, b: Val, nb: Val) -> Val {
    if (b >= nb) {
        None
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
        if al_truthy(&(xa_air_opt_l_ic_insts_hcase_p(insts, 0, insts.len()))) {
            true
        } else {
            xa_air_opt_l_ic_has_hcase_p(blocks, al_wrap((b + 1)), nb)
        }
    }
}

// local
fn xa_air_opt_l_ifconv_iter(fn_: Val, left: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    if ((left <= 0) ||
        (nb < 3) ||
        al_truthy(&(xa_air_opt_has_handler_p(blocks, 0, nb))) ||
        al_truthy(&(xa_air_opt_l_ic_has_hcase_p(blocks, 0, nb)))) {
        fn_
    } else {
        let blkidx = xa_air_fn_blkidx(fn_);
        let valtbl = xa_air_fn_valtbl(fn_);
        let ic = xa_air_opt_l_ic_incnts(blocks, 0, nb, blkidx, HashMap::new());
        let r = xa_air_opt_l_ic_scan(blocks, 0, nb, blkidx, valtbl, ic, HashMap::new(), HashMap::new(), 0, HashMap::new(), None);
        if tail(r).is_none() {
            fn_
        } else {
            let nblks = xa_air_opt_l_fd_rebuild(blocks, 0, nb, head(r), None);
            let fn1 = xa_air_opt_l_fn_core(xa_air_opt_prune_unreachable(xa_air_opt_rebuild_fn_bi(fn_, nblks, blkidx)));
            xa_air_opt_l_ifconv_iter(fn1, al_wrap((left - 1)))
        }
    }
}

/// Public AIR-L pass: convert small pure-ALU diamonds, triangles, and 2-ret diamonds into branchless `l.select`.
pub fn xa_air_opt_l_ifconv_fn(fn_: Val) -> Val {
    if (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(fn_), "loop-opt"))))) {
        fn_
    } else {
        xa_air_opt_l_ifconv_iter(fn_, 6)
    }
}

/// Self-test Cycle 3 AIR-L straight-line/loop-splice guards: forged `(fix)` param facts and immediate-return identity calls stay sound.
pub fn xa_air_opt_l_c3_selftest() -> Val {
    let s1 = concat("(air-module c3_sl_fix\n", "  (func h_fix ((x val (fix))) -> (val) (attrs loop-opt)\n", "    (block e ((x val (fix))) (= (b i64) (l.val.bits x)) (= (r val) (l.fix.word b) (attr tag0 t)) (ret r)))\n", "  (func id_i ((x i64)) -> (i64) (attrs loop-opt)\n", "    (block e ((x i64)) (ret x)))\n", "  (func lp_fix ((x val (fix)) (n i64)) -> (val) (attrs (effects div) loop-opt)\n", "    (block e ((x val (fix)) (n i64)) (jump (h x n)))\n", "    (block h ((px val (fix)) (pn i64)) (attrs loop-header) (= (c b1) (l.le pn (i 0))) (br c d s))\n", "    (block s () (= (nn i64) (l.sub pn (i 1))) (jump (h px nn)))\n", "    (block d () (ret px)))\n", "  (func caller ((v val) (c b1) (y i64) (n i64)) -> (val) (attrs (effects trap div) loop-opt)\n", "    (block e ((v val) (c b1) (y i64) (n i64))\n", "      (= (a val) (call (sym h_fix) v))\n", "      (= (k i64) (call (sym id_i) (i 42)))\n", "      (= (z i64) (l.select c k y))\n", "      (= (b val) (call (sym lp_fix) a z))\n", "      (ret b))))\n");
    let p1 = xa_air_parse_str(s1);
    let fns1 = if al_truthy(&(xa_air_err_p(p1))) {
        None
    } else {
        xa_air_opt_l_inline_straight_mod(xa_air_mod_funcs(tail(p1)))
    };
    let fc = (if fns1.is_none() { None } else { xa_air_opt_st_find_fn_loop(fns1, "caller") });
    let vr = if fns1.is_none() {
        None
    } else {
        xa_air_verify_mod(xa_air_mk_mod("c3_sl_fix", None, fns1, None))
    };
    let ok = (
        (!fc.is_none()) &&
        (
            (!vr.is_none()) &&
            (
                (!head(vr).is_none()) &&
                (
                    (xa_air_opt_st_count_callee(fc, "h_fix") == 1) &&
                    (
                        (xa_air_opt_st_count_callee(fc, "id_i") == 1) &&
                        (xa_air_opt_st_count_callee(fc, "lp_fix") == 1)
                    )
                )
            )
        )
    );
    append(
        xa_air_opt_licm_st_fails(vec![xa_air_opt_licm_st_check(ok, "c3-sl-fix-imm-loop-guards")], None),
        xa_air_opt_r2_selftest()
    )
}

/// True when `v` is a non-negative 60-bit fixnum safe for `fxand`/`fxor` (bitwise OR) without sign/bignum overflow.
// local
fn xa_air_opt_l_af_u60_p(v: Val) -> Val {
    (numberp(v) && ((!f64p(v)) && ((v >= 0) && (v <= 1152921504606846975))))
}

/// True when `v` is a signed 60-bit fixnum.
pub fn xa_air_opt_l_af_s60_p(v: Val) -> Val {
    (numberp(v) && ((!f64p(v)) && ((v >= -1152921504606846976) && (v <= 1152921504606846975))))
}

/// True when `m` is an exact power of two in `[1, 2^60 - 1]`.
// local
fn xa_air_opt_l_af_pow2_p(m: Val) -> Val {
    if al_truthy(&(xa_air_opt_l_af_u60_p(m))) {
        ((m > 0) && ((m & al_wrap((m - 1))) == 0))
    } else {
        None
    }
}

/// Shift non-negative 60-bit mask `m` left by `sh` bits (`0 < sh < 60`), returning nil on overflow past bit 59.
// local
fn xa_air_opt_l_af_shl_u60(m: Val, sh: Val) -> Val {
    if ((!al_truthy(&(xa_air_opt_l_af_u60_p(m)))) ||
        (!numberp(sh)) ||
        f64p(sh) ||
        (sh <= 0) ||
        (sh >= 60)) {
        None
    } else if (m <= (1152921504606846975 >> (sh & 63))) {
        al_wrap((m << (sh & 63)))
    } else {
        None
    }
}

/// Allocate a fresh SSA name `_af_<k>` absent from `valtbl` and `used`. Returns `(list name next-k used1)`.
// local
fn xa_air_opt_l_af_fresh(pfx: Val, k: Val, valtbl: Val, used: Val) -> Val {
    let nm = concat(pfx, k.to_string());
    if (valtbl.contains_key(nm) || used.contains_key(nm)) {
        xa_air_opt_l_af_fresh(pfx, al_wrap((k + 1)), valtbl, used)
    } else {
        vec![nm, al_wrap((k + 1)), map_put(used, nm, true)]
    }
}

/// Build function-wide single-dst SSA definition map `var-name -> inst` across blocks `b..nb-1`.
// local
fn xa_air_opt_l_af_fdef_insts(insts: Val, i: Val, n: Val, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        let ins = al_vec_ref(insts, i);
        let dsts = xa_air_inst_dsts(ins);
        xa_air_opt_l_af_fdef_insts(insts, al_wrap((i + 1)), n, if (pairp(dsts) && tail(dsts).is_none()) {
            map_put(m, xa_air_v_dst_name(head(dsts)), ins)
        } else {
            m
        })
    }
}

pub fn xa_air_opt_l_af_fdef_blks(blks: Val, b: Val, nb: Val, m: Val) -> Val {
    if (b >= nb) {
        m
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blks, b));
        xa_air_opt_l_af_fdef_blks(blks, al_wrap((b + 1)), nb, xa_air_opt_l_af_fdef_insts(insts, 0, insts.len(), m))
    }
}

/// Match `(var, imm-i)` in either order of binary `args`; returns `(cons var-name imm-val)` or nil.
pub fn xa_air_opt_l_af_var_imm(args: Val) -> Val {
    if (!(pairp(args) && pairp(tail(args)) && tail(tail(args)).is_none())) {
        None
    } else {
        let a0 = nth(0, args);
        let a1 = nth(1, args);
        if (al_eq(xa_air_v_op_tag(a0), sym("var")) && al_eq(xa_air_v_op_tag(a1), sym("imm-i"))) {
            cons(xa_air_v_op_arg1(a0), xa_air_v_op_arg1(a1))
        } else if (al_eq(xa_air_v_op_tag(a1), sym("var")) && al_eq(xa_air_v_op_tag(a0), sym("imm-i"))) {
            cons(xa_air_v_op_arg1(a1), xa_air_v_op_arg1(a0))
        } else {
            None
        }
    }
}

/// Tail-recursively decompose `opnd` into `(list base-var mask-bits const-bits)` over `l.and`/`l.or` with u60 masks.
// local
fn xa_air_opt_l_af_or_decomp_wl(wl: Val, fdef: Val, x_acc: Val, m_acc: Val, k_acc: Val, rem: Val) -> Val {
    if wl.is_none() {
        vec![x_acc, m_acc, k_acc]
    } else if (rem <= 0) {
        None
    } else {
        let opnd = head(wl);
        let rest = tail(wl);
        let tg = xa_air_v_op_tag(opnd);
        if al_eq(tg, sym("imm-i")) {
            let k = xa_air_v_op_arg1(opnd);
            if al_truthy(&(xa_air_opt_l_af_u60_p(k))) {
                xa_air_opt_l_af_or_decomp_wl(rest, fdef, x_acc, m_acc, (k_acc | k), al_wrap((rem - 1)))
            } else {
                None
            }
        } else if al_eq(tg, sym("var")) {
            let di = fdef.get(xa_air_v_op_arg1(opnd));
            if di.is_none() {
                None
            } else {
                let op0 = xa_air_inst_op(di);
                let op = (if stringp(op0) { op0 } else { op0.to_string() });
                let as_ = xa_air_inst_args(di);
                if (op == "l.and") {
                    let vi = xa_air_opt_l_af_var_imm(as_);
                    if ((!vi.is_none()) &&
                        al_truthy(&(xa_air_opt_l_af_u60_p(tail(vi)))) &&
                        (x_acc.is_none() || (x_acc == head(vi)))) {
                        xa_air_opt_l_af_or_decomp_wl(rest, fdef, head(vi), (m_acc | tail(vi)), k_acc, al_wrap((rem - 1)))
                    } else {
                        None
                    }
                } else if ((op == "l.or") && (xa_list_len(as_) == 2)) {
                    xa_air_opt_l_af_or_decomp_wl(cons(nth(0, as_), cons(nth(1, as_), rest)), fdef, x_acc, m_acc, k_acc, al_wrap((rem - 1)))
                } else {
                    None
                }
            }
        } else {
            None
        }
    }
}

// local
fn xa_air_opt_l_af_or_decomp(opnd: Val, fdef: Val, depth: Val) -> Val {
    xa_air_opt_l_af_or_decomp_wl(vec![opnd], fdef, None, 0, 0, al_wrap((depth * 4)))
}

/// Try 4A.1 OR-mask merge on `ins`; returns `(list rev-new-insts next-k used1)` or nil.
// local
fn xa_air_opt_l_af_try_or_mask(ins: Val, d0: Val, fdef: Val, valtbl: Val, k: Val, used: Val) -> Val {
    let as_ = xa_air_inst_args(ins);
    if (!((xa_air_v_dst_type(d0).to_string() == "i64") && (xa_list_len(as_) == 2))) {
        None
    } else {
        let r0 = xa_air_opt_l_af_or_decomp(nth(0, as_), fdef, 10);
        if r0.is_none() {
            None
        } else {
            let r1 = xa_air_opt_l_af_or_decomp(nth(1, as_), fdef, 10);
            if r1.is_none() {
                None
            } else {
                let x0 = nth(0, r0);
                let x1 = nth(0, r1);
                let x = (if x0.is_none() { x1 } else { x0 });
                if (x.is_none() || ((!x0.is_none()) && (!x1.is_none()) && (!(x0 == x1)))) {
                    None
                } else {
                    let m_raw = (nth(1, r0) | nth(1, r1));
                    let k0 = nth(2, r0);
                    let k1 = nth(2, r1);
                    let k_raw = (k0 | k1);
                    let m_eff = al_wrap((m_raw - (m_raw & k_raw)));
                    let worth = (
                        ((!x0.is_none()) && (!x1.is_none())) ||
                        ((!((m_raw & k_raw) == 0)) || ((!(k0 == 0)) && (!(k1 == 0))))
                    );
                    let src = xa_air_inst_src(ins);
                    let dsts = xa_air_inst_dsts(ins);
                    if (!al_truthy(&(worth))) {
                        None
                    } else if (m_eff == 0) {
                        vec![
                            vec![
                                xa_air_mk_inst(
                                    dsts,
                                    "l.or",
                                    vec![vec![sym("imm-i"), k_raw], vec![sym("imm-i"), 0]],
                                    None,
                                    src,
                                    None
                                )
                            ],
                            k,
                            used
                        ]
                    } else if (k_raw == 0) {
                        vec![
                            vec![xa_air_mk_inst(dsts, "l.and", vec![vec![sym("var"), x], vec![sym("imm-i"), m_eff]], None, src, None)],
                            k,
                            used
                        ]
                    } else {
                        let fr = xa_air_opt_l_af_fresh("_af_", k, valtbl, used);
                        let i1 = xa_air_mk_inst(
                            vec![vec![nth(0, fr), "i64"]],
                            "l.and",
                            vec![vec![sym("var"), x], vec![sym("imm-i"), m_eff]],
                            None,
                            src,
                            None
                        );
                        let i2 = xa_air_mk_inst(
                            dsts,
                            "l.or",
                            vec![vec![sym("var"), nth(0, fr)], vec![sym("imm-i"), k_raw]],
                            None,
                            src,
                            None
                        );
                        vec![vec![i2, i1], nth(1, fr), nth(2, fr)]
                    }
                }
            }
        }
    }
}

/// Try 4A.2 shifted single-bit equality fold `((x >> sh) & m) == {0, m}` -> `(x & (m << sh)) {==, !=} 0`.
// local
fn xa_air_opt_l_af_try_shbit(ins: Val, op: Val, d0: Val, fdef: Val, valtbl: Val, k: Val, used: Val) -> Val {
    let vi = xa_air_opt_l_af_var_imm(xa_air_inst_args(ins));
    if (vi.is_none() || (!(xa_air_v_dst_type(d0).to_string() == "b1"))) {
        None
    } else {
        let kv = tail(vi);
        let ai = fdef.get(head(vi));
        let aop = if ai.is_none() {
            ""
        } else {
            {
                let o = xa_air_inst_op(ai);
                if stringp(o) {
                    o
                } else {
                    o.to_string()
                }
            }
        };
        if (!(aop == "l.and")) {
            None
        } else {
            let avi = xa_air_opt_l_af_var_imm(xa_air_inst_args(ai));
            if (avi.is_none() ||
                (!al_truthy(&(xa_air_opt_l_af_pow2_p(tail(avi))))) ||
                (!((kv == 0) || (kv == tail(avi))))) {
                None
            } else {
                let m = tail(avi);
                let si = fdef.get(head(avi));
                let sop = if si.is_none() {
                    ""
                } else {
                    {
                        let o = xa_air_inst_op(si);
                        if stringp(o) {
                            o
                        } else {
                            o.to_string()
                        }
                    }
                };
                let sas = (if si.is_none() { None } else { xa_air_inst_args(si) });
                if (!(((sop == "l.sar") || (sop == "l.shr")) &&
                    (xa_list_len(sas) == 2) &&
                    al_eq(xa_air_v_op_tag(nth(0, sas)), sym("var")) &&
                    al_eq(xa_air_v_op_tag(nth(1, sas)), sym("imm-i")))) {
                    None
                } else {
                    let xv = xa_air_v_op_arg1(nth(0, sas));
                    let sh = xa_air_v_op_arg1(nth(1, sas));
                    let m2 = if ((xa_air_v_op_type(nth(0, sas), valtbl)).to_string() == "i64") {
                        xa_air_opt_l_af_shl_u60(m, sh)
                    } else {
                        None
                    };
                    if m2.is_none() {
                        None
                    } else {
                        let fr = xa_air_opt_l_af_fresh("_af_", k, valtbl, used);
                        let src = xa_air_inst_src(ins);
                        let nop = (if (kv == 0) { op } else { (if (op == "l.eq") { "l.ne" } else { "l.eq" }) });
                        let i1 = xa_air_mk_inst(
                            vec![vec![nth(0, fr), "i64"]],
                            "l.and",
                            vec![vec![sym("var"), xv], vec![sym("imm-i"), m2]],
                            None,
                            src,
                            None
                        );
                        let i2 = xa_air_mk_inst(
                            xa_air_inst_dsts(ins),
                            nop,
                            vec![vec![sym("var"), nth(0, fr)], vec![sym("imm-i"), 0]],
                            None,
                            src,
                            None
                        );
                        vec![vec![i2, i1], nth(1, fr), nth(2, fr)]
                    }
                }
            }
        }
    }
}

/// Match a constant `0` or `1` operand of type `val` (`h.const (i 0|1)`) or `i64` (`imm-i 0|1`).
// local
fn xa_air_opt_l_af_const_01(opnd: Val, ty: Val, fdef: Val) -> Val {
    if (ty == "i64") {
        if (al_eq(xa_air_v_op_tag(opnd), sym("imm-i")) &&
            ((xa_air_v_op_arg1(opnd) == 0) || (xa_air_v_op_arg1(opnd) == 1))) {
            xa_air_v_op_arg1(opnd)
        } else {
            None
        }
    } else if ((ty == "val") && al_eq(xa_air_v_op_tag(opnd), sym("var"))) {
        let di = fdef.get(xa_air_v_op_arg1(opnd));
        if ((!di.is_none()) &&
            (xa_air_inst_op(di).to_string() == "h.const") &&
            pairp(xa_air_inst_args(di)) &&
            al_eq(xa_air_v_op_tag(head(xa_air_inst_args(di))), sym("imm-i"))) {
            let v = xa_air_v_op_arg1(head(xa_air_inst_args(di)));
            if ((v == 0) || (v == 1)) {
                v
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

/// Walk a conjunction `l.select` chain rooted at `ins` returning `{1, 0}` of type `ty` (`val` or `i64`).
/// Returns reversed list of `b1` condition var-names (len >= 2) or nil.
// local
fn xa_air_opt_l_af_sel_chain(ins: Val, ty: Val, bdef: Val, acc: Val, depth: Val) -> Val {
    if (ins.is_none() || (depth <= 0)) {
        None
    } else {
        let op0 = xa_air_inst_op(ins);
        let op = (if stringp(op0) { op0 } else { op0.to_string() });
        let as_ = xa_air_inst_args(ins);
        if (!((op == "l.select") &&
            (xa_list_len(as_) == 3) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")))) {
            None
        } else {
            let cn = xa_air_v_op_arg1(nth(0, as_));
            let ta = nth(1, as_);
            let fa = nth(2, as_);
            if (!(xa_air_opt_l_af_const_01(fa, ty, bdef) == 0)) {
                None
            } else {
                let tv = xa_air_opt_l_af_const_01(ta, ty, bdef);
                if (tv == 1) {
                    if pairp(acc) {
                        cons(cn, acc)
                    } else {
                        None
                    }
                } else if al_eq(xa_air_v_op_tag(ta), sym("var")) {
                    xa_air_opt_l_af_sel_chain(bdef.get(xa_air_v_op_arg1(ta)), ty, bdef, cons(cn, acc), al_wrap((depth - 1)))
                } else {
                    None
                }
            }
        }
    }
}

/// Collect inner `l.select` var names consumed by another `l.select` in the same block so only chain roots rewrite.
// local
fn xa_air_opt_l_af_sel_inner(insts: Val, i: Val, n: Val, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        let ins = al_vec_ref(insts, i);
        let op0 = xa_air_inst_op(ins);
        let op = (if stringp(op0) { op0 } else { op0.to_string() });
        let as_ = xa_air_inst_args(ins);
        xa_air_opt_l_af_sel_inner(insts, al_wrap((i + 1)), n, if ((op == "l.select") &&
                (xa_list_len(as_) == 3) &&
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))) {
            map_put(m, xa_air_v_op_arg1(nth(1, as_)), true)
        } else {
            m
        })
    }
}

/// Match `c = (l.ge (var x) (imm-i 0))` or `(l.le (imm-i 0) (var x))` on `i64` `x`; returns `x` or nil.
// local
fn xa_air_opt_l_af_ge0_var(cn: Val, fdef: Val, valtbl: Val) -> Val {
    let di = fdef.get(cn);
    if di.is_none() {
        None
    } else {
        let op0 = xa_air_inst_op(di);
        let op = (if stringp(op0) { op0 } else { op0.to_string() });
        let as_ = xa_air_inst_args(di);
        if ((op == "l.ge") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            (nth(1, as_) == vec![sym("imm-i"), 0]) &&
            ((xa_air_v_op_type(nth(0, as_), valtbl)).to_string() == "i64")) {
            xa_air_v_op_arg1(nth(0, as_))
        } else if ((op == "l.le") &&
            (xa_list_len(as_) == 2) &&
            (nth(0, as_) == vec![sym("imm-i"), 0]) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            ((xa_air_v_op_type(nth(1, as_), valtbl)).to_string() == "i64")) {
            xa_air_v_op_arg1(nth(1, as_))
        } else {
            None
        }
    }
}

/// Partition condition vars `cs` into `(cons ge0-xs other-cs)`.
// local
fn xa_air_opt_l_af_part_ge0(cs: Val, fdef: Val, valtbl: Val, gx: Val, oc: Val) -> Val {
    if cs.is_none() {
        cons(reverse(gx), reverse(oc))
    } else {
        let x = xa_air_opt_l_af_ge0_var(head(cs), fdef, valtbl);
        if x.is_none() {
            xa_air_opt_l_af_part_ge0(tail(cs), fdef, valtbl, gx, cons(head(cs), oc))
        } else {
            xa_air_opt_l_af_part_ge0(tail(cs), fdef, valtbl, cons(x, gx), oc)
        }
    }
}

/// Emit `l.or` chain over `xs` (`len >= 2`) onto `acc`; returns `(list res-var rev-acc next-k used1)`.
// local
fn xa_air_opt_l_af_emit_or_xs(cur: Val, xs: Val, src: Val, valtbl: Val, k: Val, used: Val, acc: Val) -> Val {
    if xs.is_none() {
        vec![cur, acc, k, used]
    } else {
        let fr = xa_air_opt_l_af_fresh("_af_", k, valtbl, used);
        let ni = xa_air_mk_inst(
            vec![vec![nth(0, fr), "i64"]],
            "l.or",
            vec![vec![sym("var"), cur], vec![sym("var"), head(xs)]],
            None,
            src,
            None
        );
        xa_air_opt_l_af_emit_or_xs(nth(0, fr), tail(xs), src, valtbl, nth(1, fr), nth(2, fr), cons(ni, acc))
    }
}

/// Emit `l.zext b1 -> i64` + `l.and` conjunction over `cs` (`len >= 1`); returns `(list res-var rev-acc next-k used1)`.
// local
fn xa_air_opt_l_af_emit_and_cs(cur: Val, cs: Val, src: Val, valtbl: Val, k: Val, used: Val, acc: Val) -> Val {
    if cs.is_none() {
        vec![cur, acc, k, used]
    } else {
        let f1 = xa_air_opt_l_af_fresh("_af_", k, valtbl, used);
        let iz = xa_air_mk_inst(
            vec![vec![nth(0, f1), "i64"]],
            "l.zext",
            vec![vec![sym("imm-type"), "i64"], vec![sym("var"), head(cs)]],
            None,
            src,
            None
        );
        if cur.is_none() {
            xa_air_opt_l_af_emit_and_cs(nth(0, f1), tail(cs), src, valtbl, nth(1, f1), nth(2, f1), cons(iz, acc))
        } else {
            let f2 = xa_air_opt_l_af_fresh("_af_", nth(1, f1), valtbl, nth(2, f1));
            let ia = xa_air_mk_inst(
                vec![vec![nth(0, f2), "i64"]],
                "l.and",
                vec![vec![sym("var"), cur], vec![sym("var"), nth(0, f1)]],
                None,
                src,
                None
            );
            xa_air_opt_l_af_emit_and_cs(nth(0, f2), tail(cs), src, valtbl, nth(1, f2), nth(2, f2), cons(ia, cons(iz, acc)))
        }
    }
}

/// Try 4A.4 boolean `l.select` conjunction + sign-bit OR fold on root `ins`.
// local
fn xa_air_opt_l_af_try_bool_sel(ins: Val, d0: Val, bdef: Val, fdef: Val, inner: Val, valtbl: Val, k: Val, used: Val) -> Val {
    let dn = xa_air_v_dst_name(d0);
    let ty = xa_air_v_dst_type(d0).to_string();
    if (inner.contains_key(dn) || (!((ty == "val") || (ty == "i64")))) {
        None
    } else {
        let cs = xa_air_opt_l_af_sel_chain(ins, ty, bdef, None, 16);
        if (cs.is_none() || (xa_list_len(cs) < 2)) {
            None
        } else {
            let pt = xa_air_opt_l_af_part_ge0(cs, fdef, valtbl, None, None);
            let gx = head(pt);
            let oc = tail(pt);
            let src = xa_air_inst_src(ins);
            let r_ge = if (xa_list_len(gx) >= 2) {
                {
                    let ro = xa_air_opt_l_af_emit_or_xs(head(gx), tail(gx), src, valtbl, k, used, None);
                    let fc = xa_air_opt_l_af_fresh("_af_", nth(2, ro), valtbl, nth(3, ro));
                    let ic = xa_air_mk_inst(
                        vec![vec![nth(0, fc), "b1"]],
                        "l.ge",
                        vec![vec![sym("var"), nth(0, ro)], vec![sym("imm-i"), 0]],
                        None,
                        src,
                        None
                    );
                    vec![cons(nth(0, fc), oc), cons(ic, nth(1, ro)), nth(1, fc), nth(2, fc)]
                }
            } else {
                vec![cs, None, k, used]
            };
            let ra = xa_air_opt_l_af_emit_and_cs(None, nth(0, r_ge), src, valtbl, nth(2, r_ge), nth(3, r_ge), nth(1, r_ge));
            if (ty == "i64") {
                let icp = xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    "l.or",
                    vec![vec![sym("var"), nth(0, ra)], vec![sym("imm-i"), 0]],
                    None,
                    src,
                    None
                );
                vec![cons(icp, nth(1, ra)), nth(2, ra), nth(3, ra)]
            } else {
                let fsh = xa_air_opt_l_af_fresh("_af_", nth(2, ra), valtbl, nth(3, ra));
                let ish = xa_air_mk_inst(
                    vec![vec![nth(0, fsh), "i64"]],
                    "l.shl",
                    vec![vec![sym("var"), nth(0, ra)], vec![sym("imm-i"), 3]],
                    None,
                    src,
                    None
                );
                let ifx = xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    "l.fix.word",
                    vec![vec![sym("var"), nth(0, fsh)]],
                    vec!["fix"],
                    src,
                    vec![vec!["tag0", true]]
                );
                vec![cons(ifx, cons(ish, nth(1, ra))), nth(1, fsh), nth(2, fsh)]
            }
        }
    }
}

/// Try B2.1 two-constant `l.add.ovf`/`l.sub.ovf` fold (s60 operands guarantee zero 64-bit signed overflow).
// local
fn xa_air_opt_l_af_try_const_ovf(ins: Val, op: Val, dsts: Val, k: Val, used: Val) -> Val {
    let as_ = xa_air_inst_args(ins);
    if (!(((op == "l.add.ovf") || (op == "l.sub.ovf")) &&
        (xa_list_len(dsts) == 2) &&
        (xa_list_len(as_) == 2) &&
        xa_air_inst_facts(ins).is_none() &&
        xa_air_inst_attrs(ins).is_none() &&
        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-i")) &&
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
        ((xa_air_v_dst_type(nth(0, dsts))).to_string() == "i64") &&
        ((xa_air_v_dst_type(nth(1, dsts))).to_string() == "b1"))) {
        None
    } else {
        let a = xa_air_v_op_arg1(nth(0, as_));
        let b = xa_air_v_op_arg1(nth(1, as_));
        if (!(al_truthy(&(xa_air_opt_l_af_s60_p(a))) && al_truthy(&(xa_air_opt_l_af_s60_p(b))))) {
            None
        } else {
            let res = (if (op == "l.add.ovf") { (a + b) } else { (a - b) });
            let src = xa_air_inst_src(ins);
            let i1 = xa_air_mk_inst(
                vec![nth(0, dsts)],
                "l.or",
                vec![vec![sym("imm-i"), res], vec![sym("imm-i"), 0]],
                None,
                src,
                None
            );
            let i2 = xa_air_mk_inst(
                vec![nth(1, dsts)],
                "l.ne",
                vec![vec![sym("imm-i"), 0], vec![sym("imm-i"), 0]],
                None,
                src,
                None
            );
            vec![vec![i2, i1], k, used]
        }
    }
}

/// True when `vn` is defined by `(l.sext (type i64) i32_var)` (strictly `[-2^31, 2^31-1]`).
// local
fn xa_air_opt_l_af_sext32_p(vn: Val, fdef: Val, valtbl: Val) -> Val {
    let di = fdef.get(vn);
    if (!di.is_none()) {
        if (xa_air_inst_op(di).to_string() == "l.sext") {
            {
                let as_ = xa_air_inst_args(di);
                (
                    (xa_list_len(as_) == 2) &&
                    (
                        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
                        ((xa_air_v_op_type(nth(1, as_), valtbl)).to_string() == "i32")
                    )
                )
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Strictly tail-recursive worklist check that every var in `wl` lies in `[-2^32, 2^32]`
/// (`sext i32`, `add`/`sub` of two `sext i32`, negated, or `l.select` of two).
// local
fn xa_air_opt_l_af_s32x_wl(wl: Val, fdef: Val, valtbl: Val, rem: Val) -> Val {
    if wl.is_none() {
        true
    } else if (rem <= 0) {
        None
    } else if al_truthy(&(xa_air_opt_l_af_sext32_p(head(wl), fdef, valtbl))) {
        xa_air_opt_l_af_s32x_wl(tail(wl), fdef, valtbl, al_wrap((rem - 1)))
    } else {
        let di = fdef.get(head(wl));
        if di.is_none() {
            None
        } else {
            let op = xa_air_inst_op(di).to_string();
            let as_ = xa_air_inst_args(di);
            if (((op == "l.add") || (op == "l.sub")) &&
                (xa_list_len(as_) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
                al_truthy(&(xa_air_opt_l_af_sext32_p(xa_air_v_op_arg1(nth(0, as_)), fdef, valtbl))) &&
                al_truthy(&(xa_air_opt_l_af_sext32_p(xa_air_v_op_arg1(nth(1, as_)), fdef, valtbl)))) {
                xa_air_opt_l_af_s32x_wl(tail(wl), fdef, valtbl, al_wrap((rem - 1)))
            } else if ((op == "l.sub") &&
                (xa_list_len(as_) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-i")) &&
                (xa_air_v_op_arg1(nth(0, as_)) == 0) &&
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))) {
                xa_air_opt_l_af_s32x_wl(cons(xa_air_v_op_arg1(nth(1, as_)), tail(wl)), fdef, valtbl, al_wrap((rem - 1)))
            } else if ((op == "l.select") &&
                (xa_list_len(as_) == 3) &&
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
                al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var"))) {
                xa_air_opt_l_af_s32x_wl(cons(xa_air_v_op_arg1(nth(1, as_)), cons(xa_air_v_op_arg1(nth(2, as_)), tail(wl))), fdef, valtbl, al_wrap((rem - 1)))
            } else {
                None
            }
        }
    }
}

// local
fn xa_air_opt_l_af_s32x_p(vn: Val, fdef: Val, valtbl: Val) -> Val {
    xa_air_opt_l_af_s32x_wl(vec![vn], fdef, valtbl, 16)
}

/// If `vn` is `(l.shl src (i 3))` with `s32x` `src`, return `src` var name; else nil.
// local
fn xa_air_opt_l_af_shl3_s32x(vn: Val, fdef: Val, valtbl: Val) -> Val {
    let di = fdef.get(vn);
    if di.is_none() {
        None
    } else {
        let op = xa_air_inst_op(di).to_string();
        let as_ = xa_air_inst_args(di);
        if ((op == "l.shl") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == 3) &&
            al_truthy(&(xa_air_opt_l_af_s32x_p(xa_air_v_op_arg1(nth(0, as_)), fdef, valtbl)))) {
            xa_air_v_op_arg1(nth(0, as_))
        } else {
            None
        }
    }
}

/// Try B2.3 `sext i32` + `l.shl _ 3` shift cancellation (`add`/`sub 0`/`select`/`sar`/`cmp`).
// local
fn xa_air_opt_l_af_try_shl3(ins: Val, op: Val, d0: Val, fdef: Val, valtbl: Val, k: Val, used: Val) -> Val {
    let as_ = xa_air_inst_args(ins);
    let src = xa_air_inst_src(ins);
    let dsts = xa_air_inst_dsts(ins);
    if ((op == "l.add") &&
        (xa_air_v_dst_type(d0).to_string() == "i64") &&
        (xa_list_len(as_) == 2) &&
        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))) {
        let a = xa_air_opt_l_af_shl3_s32x(xa_air_v_op_arg1(nth(0, as_)), fdef, valtbl);
        let b = xa_air_opt_l_af_shl3_s32x(xa_air_v_op_arg1(nth(1, as_)), fdef, valtbl);
        if ((!a.is_none()) &&
            (!b.is_none()) &&
            al_truthy(&(xa_air_opt_l_af_sext32_p(a, fdef, valtbl))) &&
            al_truthy(&(xa_air_opt_l_af_sext32_p(b, fdef, valtbl)))) {
            let fr = xa_air_opt_l_af_fresh("_af_", k, valtbl, used);
            let i1 = xa_air_mk_inst(
                vec![vec![nth(0, fr), "i64"]],
                "l.add",
                vec![vec![sym("var"), a], vec![sym("var"), b]],
                None,
                src,
                None
            );
            let i2 = xa_air_mk_inst(
                dsts,
                "l.shl",
                vec![vec![sym("var"), nth(0, fr)], vec![sym("imm-i"), 3]],
                None,
                src,
                None
            );
            vec![vec![i2, i1], nth(1, fr), nth(2, fr)]
        } else {
            None
        }
    } else if ((op == "l.sub") &&
        (xa_air_v_dst_type(d0).to_string() == "i64") &&
        (xa_list_len(as_) == 2) &&
        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-i")) &&
        (xa_air_v_op_arg1(nth(0, as_)) == 0) &&
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))) {
        let a = xa_air_opt_l_af_shl3_s32x(xa_air_v_op_arg1(nth(1, as_)), fdef, valtbl);
        if a.is_none() {
            None
        } else {
            let fr = xa_air_opt_l_af_fresh("_af_", k, valtbl, used);
            let i1 = xa_air_mk_inst(
                vec![vec![nth(0, fr), "i64"]],
                "l.sub",
                vec![vec![sym("imm-i"), 0], vec![sym("var"), a]],
                None,
                src,
                None
            );
            let i2 = xa_air_mk_inst(
                dsts,
                "l.shl",
                vec![vec![sym("var"), nth(0, fr)], vec![sym("imm-i"), 3]],
                None,
                src,
                None
            );
            vec![vec![i2, i1], nth(1, fr), nth(2, fr)]
        }
    } else if ((op == "l.select") &&
        (xa_air_v_dst_type(d0).to_string() == "i64") &&
        (xa_list_len(as_) == 3) &&
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
        al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var"))) {
        let a = xa_air_opt_l_af_shl3_s32x(xa_air_v_op_arg1(nth(1, as_)), fdef, valtbl);
        let b = xa_air_opt_l_af_shl3_s32x(xa_air_v_op_arg1(nth(2, as_)), fdef, valtbl);
        if ((!a.is_none()) && (!b.is_none())) {
            let fr = xa_air_opt_l_af_fresh("_af_", k, valtbl, used);
            let i1 = xa_air_mk_inst(
                vec![vec![nth(0, fr), "i64"]],
                "l.select",
                vec![nth(0, as_), vec![sym("var"), a], vec![sym("var"), b]],
                None,
                src,
                None
            );
            let i2 = xa_air_mk_inst(
                dsts,
                "l.shl",
                vec![vec![sym("var"), nth(0, fr)], vec![sym("imm-i"), 3]],
                None,
                src,
                None
            );
            vec![vec![i2, i1], nth(1, fr), nth(2, fr)]
        } else {
            None
        }
    } else if ((op == "l.sar") &&
        (xa_air_v_dst_type(d0).to_string() == "i64") &&
        (xa_list_len(as_) == 2) &&
        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
        (xa_air_v_op_arg1(nth(1, as_)) == 3)) {
        let a = xa_air_opt_l_af_shl3_s32x(xa_air_v_op_arg1(nth(0, as_)), fdef, valtbl);
        if a.is_none() {
            None
        } else {
            vec![
                vec![xa_air_mk_inst(dsts, "l.or", vec![vec![sym("var"), a], vec![sym("imm-i"), 0]], None, src, None)],
                k,
                used
            ]
        }
    } else if ((xa_air_v_dst_type(d0).to_string() == "b1") &&
        (xa_list_len(as_) == 2) &&
        ((op == "l.ge") ||
            (op == "l.le") ||
            (op == "l.gt") ||
            (op == "l.lt") ||
            (op == "l.eq") ||
            (op == "l.ne") ||
            (op == "l.ule") ||
            (op == "l.ult")) &&
        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i"))) {
        let a = xa_air_opt_l_af_shl3_s32x(xa_air_v_op_arg1(nth(0, as_)), fdef, valtbl);
        let kv = xa_air_v_op_arg1(nth(1, as_));
        if ((!a.is_none()) &&
            al_truthy(&(xa_air_opt_l_af_s60_p(kv))) &&
            (al_mod(kv, 8) == 0) &&
            ((!((op == "l.ule") || (op == "l.ult"))) || (kv >= 0))) {
            vec![
                vec![
                    xa_air_mk_inst(
                        dsts,
                        op,
                        vec![vec![sym("var"), a], vec![sym("imm-i"), al_div(kv, 8)]],
                        None,
                        src,
                        None
                    )
                ],
                k,
                used
            ]
        } else {
            None
        }
    } else {
        None
    }
}

/// Rewrite instructions `i..n-1` of one block with 4A.1 (OR-mask), 4A.2 (shifted bit cmp), 4A.4 (bool select),
/// B2.1 (two-const `l.add.ovf`/`l.sub.ovf`), and B2.3 (`sext i32` + `l.shl 3` cancellation).
// local
fn xa_air_opt_l_af_rw_insts(insts: Val, i: Val, n: Val, bdef: Val, fdef: Val, inner: Val, valtbl: Val, k: Val, used: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        vec![xa_air_list_to_vec(reverse(acc)), fdef, k, used, chg]
    } else {
        let ins = al_vec_ref(insts, i);
        let dsts = xa_air_inst_dsts(ins);
        let one = (pairp(dsts) && tail(dsts).is_none());
        let d0 = (if al_truthy(&(one)) { head(dsts) } else { None });
        let op0 = xa_air_inst_op(ins);
        let op = (if stringp(op0) { op0 } else { op0.to_string() });
        let rw = (if (!al_truthy(&(one))) { xa_air_opt_l_af_try_const_ovf(ins, op, dsts, k, used) } else { (if (op == "l.or") { xa_air_opt_l_af_try_or_mask(ins, d0, fdef, valtbl, k, used) } else { (if ((op == "l.eq") || (op == "l.ne")) { al_or(
            xa_air_opt_l_af_try_shbit(ins, op, d0, fdef, valtbl, k, used),
            || xa_air_opt_l_af_try_shl3(ins, op, d0, fdef, valtbl, k, used)
        ) } else { (if (op == "l.select") { al_or(
            xa_air_opt_l_af_try_bool_sel(ins, d0, bdef, fdef, inner, valtbl, k, used),
            || xa_air_opt_l_af_try_shl3(ins, op, d0, fdef, valtbl, k, used)
        ) } else { (if ((op == "l.add") ||
            (op == "l.sub") ||
            (op == "l.sar") ||
            (op == "l.ge") ||
            (op == "l.le") ||
            (op == "l.gt") ||
            (op == "l.lt") ||
            (op == "l.ule") ||
            (op == "l.ult")) { xa_air_opt_l_af_try_shl3(ins, op, d0, fdef, valtbl, k, used) } else { None }) }) }) }) });
        if rw.is_none() {
            xa_air_opt_l_af_rw_insts(insts, al_wrap((i + 1)), n, bdef, fdef, inner, valtbl, k, used, cons(ins, acc), chg)
        } else {
            let rnew = nth(0, rw);
            let fdef1 = xa_air_opt_l_af_fdef_list(rnew, fdef);
            xa_air_opt_l_af_rw_insts(insts, al_wrap((i + 1)), n, bdef, fdef1, inner, valtbl, nth(1, rw), nth(2, rw), xa_append_fast(rnew, acc), true)
        }
    }
}

/// Add newly generated instructions in list `xs` to `fdef`.
// local
fn xa_air_opt_l_af_fdef_list(xs: Val, m: Val) -> Val {
    if xs.is_none() {
        m
    } else {
        let ins = head(xs);
        let dsts = xa_air_inst_dsts(ins);
        xa_air_opt_l_af_fdef_list(tail(xs), if (pairp(dsts) && tail(dsts).is_none()) {
            map_put(m, xa_air_v_dst_name(head(dsts)), ins)
        } else {
            m
        })
    }
}

/// Sweep all blocks `b..nb-1` for algebraic instruction folds (4A.1, 4A.2, 4A.4).
// local
fn xa_air_opt_l_af_inst_blks(blks: Val, b: Val, nb: Val, fdef: Val, valtbl: Val, k: Val, used: Val, acc: Val, chg: Val) -> Val {
    if (b >= nb) {
        vec![xa_air_list_to_vec(reverse(acc)), chg]
    } else {
        let blk = al_vec_ref(blks, b);
        let insts = xa_air_blk_insts(blk);
        let ni = insts.len();
        let bdef = xa_air_opt_l_af_fdef_insts(insts, 0, ni, HashMap::new());
        let inner = xa_air_opt_l_af_sel_inner(insts, 0, ni, HashMap::new());
        let r = xa_air_opt_l_af_rw_insts(insts, 0, ni, bdef, fdef, inner, valtbl, k, used, None, None);
        let nblk = if al_truthy(&(nth(4, r))) {
            xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                nth(0, r),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            )
        } else {
            blk
        };
        xa_air_opt_l_af_inst_blks(blks, al_wrap((b + 1)), nb, nth(1, r), valtbl, nth(2, r), nth(3, r), cons(nblk, acc), (if al_truthy(&(chg)) { chg } else { nth(4, r) }))
    }
}

/// Count references to SSA var names inside operand list `ops` (strictly tail-recursive over `blk-ref`/`sw-arm`).
// local
fn xa_air_opt_l_af_add_op_uses(ops: Val, bid: Val, m: Val) -> Val {
    if ops.is_none() {
        m
    } else {
        let o = head(ops);
        let tg = xa_air_v_op_tag(o);
        if al_eq(tg, sym("var")) {
            let vn = xa_air_v_op_arg1(o);
            let old = m.get(vn);
            xa_air_opt_l_af_add_op_uses(tail(ops), bid, map_put(m, vn, (if old.is_none() { bid } else { (if (old == bid) { bid } else { -1 }) })))
        } else if al_eq(tg, sym("blk-ref")) {
            xa_air_opt_l_af_add_op_uses(xa_append_fast(nth(2, o), tail(ops)), bid, m)
        } else if (al_eq(tg, sym("sw-arm")) && pairp(nth(2, o)) && al_eq(head(nth(2, o)), sym("blk-ref"))) {
            xa_air_opt_l_af_add_op_uses(xa_append_fast(nth(2, nth(2, o)), tail(ops)), bid, m)
        } else {
            xa_air_opt_l_af_add_op_uses(tail(ops), bid, m)
        }
    }
}

// local
fn xa_air_opt_l_af_blk_uses_i(insts: Val, i: Val, n: Val, bid: Val, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        xa_air_opt_l_af_blk_uses_i(insts, al_wrap((i + 1)), n, bid, xa_air_opt_l_af_add_op_uses(xa_air_inst_args(al_vec_ref(insts, i)), bid, m))
    }
}

/// Map each used var to its sole using block index, or `-1` if used in multiple blocks.
pub fn xa_air_opt_l_af_var_ublk(blks: Val, b: Val, nb: Val, m: Val) -> Val {
    if (b >= nb) {
        m
    } else {
        let blk = al_vec_ref(blks, b);
        let insts = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        let m1 = xa_air_opt_l_af_blk_uses_i(insts, 0, insts.len(), b, m);
        let m2 = (if tm.is_none() { m1 } else { xa_air_opt_l_af_add_op_uses(xa_air_term_args(tm), b, m1) });
        xa_air_opt_l_af_var_ublk(blks, al_wrap((b + 1)), nb, m2)
    }
}

/// Verify all instructions in block `bid` are pure bit-test ops whose defs are never used outside `bid`.
// local
fn xa_air_opt_l_af_pure_local_p(insts: Val, i: Val, n: Val, bid: Val, ublk: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let ins = al_vec_ref(insts, i);
        let op0 = xa_air_inst_op(ins);
        let op = (if stringp(op0) { op0 } else { op0.to_string() });
        let dsts = xa_air_inst_dsts(ins);
        if (((op == "l.and") || (op == "l.eq") || (op == "l.ne") || (op == "l.val.bits")) &&
            pairp(dsts) &&
            tail(dsts).is_none() &&
            al_truthy(&({
                let u = ublk.get(xa_air_v_dst_name(head(dsts)));
                (u.is_none() || (u == bid))
            }))) {
            xa_air_opt_l_af_pure_local_p(insts, al_wrap((i + 1)), n, bid, ublk)
        } else {
            None
        }
    }
}

/// Extract normalized bit-test `(list x m k)` meaning `jump-target iff (x & m) != k`, for condition `cn`
/// with `jump-on-true-p`. Supports `(x & m) != k`, `(x & m) == k` (flipped), and single-bit `(x & m) == 0`.
// local
fn xa_air_opt_l_af_bittest_of(cn: Val, jump_on_true_p: Val, fdef: Val, valtbl: Val) -> Val {
    let ci = fdef.get(cn);
    if ci.is_none() {
        None
    } else {
        let op0 = xa_air_inst_op(ci);
        let op = (if stringp(op0) { op0 } else { op0.to_string() });
        let vi = if ((op == "l.eq") || (op == "l.ne")) {
            xa_air_opt_l_af_var_imm(xa_air_inst_args(ci))
        } else {
            None
        };
        if (vi.is_none() || (!al_truthy(&(xa_air_opt_l_af_u60_p(tail(vi)))))) {
            None
        } else {
            let ai = fdef.get(head(vi));
            let aop = if ai.is_none() {
                ""
            } else {
                {
                    let o = xa_air_inst_op(ai);
                    if stringp(o) {
                        o
                    } else {
                        o.to_string()
                    }
                }
            };
            let avi = (if (aop == "l.and") { xa_air_opt_l_af_var_imm(xa_air_inst_args(ai)) } else { None });
            if (avi.is_none() ||
                (!al_truthy(&(xa_air_opt_l_af_u60_p(tail(avi))))) ||
                (!((xa_air_v_op_type(vec![sym("var"), head(avi)], valtbl)).to_string() == "i64"))) {
                None
            } else {
                let x = head(avi);
                let m = tail(avi);
                let kv = tail(vi);
                let ne_jump = (if al_truthy(&(jump_on_true_p)) { (op == "l.ne") } else { (op == "l.eq") });
                if (al_truthy(&(ne_jump)) && ((kv & m) == kv)) {
                    vec![x, m, kv]
                } else if ((!al_truthy(&(ne_jump))) && (kv == 0) && al_truthy(&(xa_air_opt_l_af_pow2_p(m)))) {
                    vec![x, m, m]
                } else if ((!al_truthy(&(ne_jump))) && (kv == m) && al_truthy(&(xa_air_opt_l_af_pow2_p(m)))) {
                    vec![x, m, 0]
                } else {
                    None
                }
            }
        }
    }
}

/// Try 4A.3 disjoint bit-test branch fusion on block `b`. Returns `(list new-blk dead-nid next-k used1)` or nil.
// local
fn xa_air_opt_l_af_try_btbr(blk: Val, b: Val, blks: Val, blkidx: Val, ic: Val, ublk: Val, fdef: Val, valtbl: Val, dead: Val, k: Val, used: Val) -> Val {
    let tm = xa_air_blk_term(blk);
    let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
    let ta = (if tm.is_none() { None } else { xa_air_term_args(tm) });
    if (!((top == "br") &&
        (xa_list_len(ta) == 3) &&
        al_eq(xa_air_v_op_tag(nth(0, ta)), sym("var")) &&
        al_eq(xa_air_v_op_tag(nth(1, ta)), sym("blk-ref")) &&
        al_eq(xa_air_v_op_tag(nth(2, ta)), sym("blk-ref")))) {
        None
    } else {
        let cn1 = xa_air_v_op_arg1(nth(0, ta));
        let tref = nth(1, ta);
        let eref = nth(2, ta);
        al_or(
            xa_air_opt_l_af_btbr_dir(blk, b, cn1, true, tref, eref, blks, blkidx, ic, ublk, fdef, valtbl, dead, k, used),
            || xa_air_opt_l_af_btbr_dir(blk, b, cn1, None, eref, tref, blks, blkidx, ic, ublk, fdef, valtbl, dead, k, used)
        )
    }
}

/// Directional helper for 4A.3: `b` jumps to `tref` when `cn1 == jtrue1`, else falls to single-pred `nref`.
// local
fn xa_air_opt_l_af_btbr_dir(blk: Val, b: Val, cn1: Val, jtrue1: Val, tref: Val, nref: Val, blks: Val, blkidx: Val, ic: Val, ublk: Val, fdef: Val, valtbl: Val, dead: Val, k: Val, used: Val) -> Val {
    if (!((nth(2, nref)).is_none())) {
        None
    } else {
        let nid = blkidx.get(nth(1, nref));
        if (nid.is_none() || (nid == b) || (nid == 0) || dead.contains_key(nid) || (!(ic.get(nid) == 1))) {
            None
        } else {
            let nb = al_vec_ref(blks, nid);
            let ninsts = xa_air_blk_insts(nb);
            let ntm = xa_air_blk_term(nb);
            let ntop = (if ntm.is_none() { "" } else { xa_air_term_op(ntm).to_string() });
            let nta = (if ntm.is_none() { None } else { xa_air_term_args(ntm) });
            if (!(xa_air_blk_params(nb).is_none() &&
                (ntop == "br") &&
                (xa_list_len(nta) == 3) &&
                al_eq(xa_air_v_op_tag(nth(0, nta)), sym("var")) &&
                al_truthy(&(xa_air_opt_l_af_pure_local_p(ninsts, 0, ninsts.len(), nid, ublk))))) {
                None
            } else {
                let bt1 = xa_air_opt_l_af_bittest_of(cn1, jtrue1, fdef, valtbl);
                let nt1 = nth(1, nta);
                let ne1 = nth(2, nta);
                let m_true = (nt1 == tref);
                let m_false = ((!al_truthy(&(m_true))) && (ne1 == tref));
                if (bt1.is_none() || ((!al_truthy(&(m_true))) && (!al_truthy(&(m_false))))) {
                    None
                } else {
                    let bt2 = xa_air_opt_l_af_bittest_of(xa_air_v_op_arg1(nth(0, nta)), m_true, fdef, valtbl);
                    let fin_ref = (if al_truthy(&(m_true)) { ne1 } else { nt1 });
                    if (bt2.is_none() ||
                        (!((nth(2, fin_ref)).is_none())) ||
                        (!((nth(2, tref)).is_none())) ||
                        (!(nth(0, bt1) == nth(0, bt2))) ||
                        (!((nth(1, bt1) & nth(1, bt2)) == 0)) ||
                        (nth(1, fin_ref) == xa_air_blk_name(nb))) {
                        None
                    } else {
                        let f1 = xa_air_opt_l_af_fresh("_af_", k, valtbl, used);
                        let f2 = xa_air_opt_l_af_fresh("_af_", nth(1, f1), valtbl, nth(2, f1));
                        let src = xa_air_term_src(xa_air_blk_term(blk));
                        let ia = xa_air_mk_inst(
                            vec![vec![nth(0, f1), "i64"]],
                            "l.and",
                            vec![vec![sym("var"), nth(0, bt1)], vec![sym("imm-i"), (nth(1, bt1) | nth(1, bt2))]],
                            None,
                            src,
                            None
                        );
                        let icm = xa_air_mk_inst(
                            vec![vec![nth(0, f2), "b1"]],
                            "l.ne",
                            vec![vec![sym("var"), nth(0, f1)], vec![sym("imm-i"), (nth(2, bt1) | nth(2, bt2))]],
                            None,
                            src,
                            None
                        );
                        let bi = xa_air_blk_insts(blk);
                        let nvec = xa_air_list_to_vec(reverse(cons(icm, cons(ia, xa_air_opt_l_ic_push_vec(bi, 0, bi.len(), None)))));
                        let nterm = xa_air_mk_term("br", vec![vec![sym("var"), nth(0, f2)], tref, fin_ref], src, None);
                        vec![
                            xa_air_mk_blk(
                                xa_air_blk_id(blk),
                                xa_air_blk_name(blk),
                                xa_air_blk_params(blk),
                                nvec,
                                nterm,
                                xa_air_blk_attrs(blk)
                            ),
                            nid,
                            nth(1, f2),
                            nth(2, f2)
                        ]
                    }
                }
            }
        }
    }
}

/// Try B2.2 signed-range unsigned compare fusion `(x >= 0) && (x <= K)` -> `(l.ule x (i K))` (or `< K` -> `l.ult`).
// local
fn xa_air_opt_l_af_try_rngbr(blk: Val, b: Val, blks: Val, blkidx: Val, ic: Val, ublk: Val, fdef: Val, valtbl: Val, dead: Val, k: Val, used: Val) -> Val {
    let tm = xa_air_blk_term(blk);
    let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
    let ta = (if tm.is_none() { None } else { xa_air_term_args(tm) });
    if (!((top == "br") &&
        (xa_list_len(ta) == 3) &&
        al_eq(xa_air_v_op_tag(nth(0, ta)), sym("var")) &&
        al_eq(xa_air_v_op_tag(nth(1, ta)), sym("blk-ref")) &&
        al_eq(xa_air_v_op_tag(nth(2, ta)), sym("blk-ref")) &&
        (nth(2, nth(1, ta))).is_none())) {
        None
    } else {
        let cn1 = xa_air_v_op_arg1(nth(0, ta));
        let nref = nth(1, ta);
        let fref = nth(2, ta);
        let ci1 = fdef.get(cn1);
        let nid = blkidx.get(nth(1, nref));
        if (ci1.is_none() ||
            nid.is_none() ||
            (nid == b) ||
            (nid == 0) ||
            dead.contains_key(nid) ||
            (!(ic.get(nid) == 1))) {
            None
        } else {
            let op1 = xa_air_inst_op(ci1).to_string();
            let as1 = xa_air_inst_args(ci1);
            let x = (if ((op1 == "l.ge") &&
                (xa_list_len(as1) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, as1)), sym("var")) &&
                al_eq(xa_air_v_op_tag(nth(1, as1)), sym("imm-i")) &&
                (xa_air_v_op_arg1(nth(1, as1)) == 0)) { xa_air_v_op_arg1(nth(0, as1)) } else { (if ((op1 == "l.gt") &&
                (xa_list_len(as1) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, as1)), sym("var")) &&
                al_eq(xa_air_v_op_tag(nth(1, as1)), sym("imm-i")) &&
                (xa_air_v_op_arg1(nth(1, as1)) == -1)) { xa_air_v_op_arg1(nth(0, as1)) } else { None }) });
            let nb = al_vec_ref(blks, nid);
            let ninsts = xa_air_blk_insts(nb);
            let ntm = xa_air_blk_term(nb);
            let ntop = (if ntm.is_none() { "" } else { xa_air_term_op(ntm).to_string() });
            let nta = (if ntm.is_none() { None } else { xa_air_term_args(ntm) });
            if (x.is_none() ||
                (!((xa_air_v_op_type(vec![sym("var"), x], valtbl)).to_string() == "i64")) ||
                (!xa_air_blk_params(nb).is_none()) ||
                (!xa_air_blk_attrs(nb).is_none()) ||
                (!(ninsts.len() == 1)) ||
                (!(ntop == "br")) ||
                (!(xa_list_len(nta) == 3)) ||
                (!(al_eq(xa_air_v_op_tag(nth(0, nta)), sym("var")))) ||
                (!(al_eq(xa_air_v_op_tag(nth(1, nta)), sym("blk-ref")))) ||
                (!((nth(2, nth(1, nta))).is_none())) ||
                (!((nth(2, fref)).is_none())) ||
                (!(nth(2, nta) == fref)) ||
                (nth(1, nth(1, nta)) == xa_air_blk_name(nb))) {
                None
            } else {
                let ci2 = ninsts[0];
                let ds2 = xa_air_inst_dsts(ci2);
                let cn2 = xa_air_v_op_arg1(nth(0, nta));
                let op2 = xa_air_inst_op(ci2).to_string();
                let as2 = xa_air_inst_args(ci2);
                if (!(pairp(ds2) &&
                    tail(ds2).is_none() &&
                    (xa_air_v_dst_name(head(ds2)) == cn2) &&
                    al_truthy(&({
                        let u = ublk.get(cn2);
                        (u.is_none() || (u == nid))
                    })) &&
                    ((op2 == "l.le") || (op2 == "l.lt")) &&
                    (xa_list_len(as2) == 2) &&
                    al_eq(xa_air_v_op_tag(nth(0, as2)), sym("var")) &&
                    (xa_air_v_op_arg1(nth(0, as2)) == x) &&
                    al_eq(xa_air_v_op_tag(nth(1, as2)), sym("imm-i")))) {
                    None
                } else {
                    let kv = xa_air_v_op_arg1(nth(1, as2));
                    if (!(al_truthy(&(xa_air_opt_l_af_s60_p(kv))) &&
                        al_truthy(&((if (op2 == "l.le") { (kv >= 0) } else { (kv > 0) }))))) {
                        None
                    } else {
                        let fr = xa_air_opt_l_af_fresh("_af_", k, valtbl, used);
                        let src = xa_air_term_src(tm);
                        let uop = (if (op2 == "l.le") { "l.ule" } else { "l.ult" });
                        let icm = xa_air_mk_inst(
                            vec![vec![nth(0, fr), "b1"]],
                            uop,
                            vec![vec![sym("var"), x], vec![sym("imm-i"), kv]],
                            None,
                            src,
                            None
                        );
                        let bi = xa_air_blk_insts(blk);
                        let nvec = xa_air_list_to_vec(reverse(cons(icm, xa_air_opt_l_ic_push_vec(bi, 0, bi.len(), None))));
                        let nterm = xa_air_mk_term("br", vec![vec![sym("var"), nth(0, fr)], nth(1, nta), fref], src, None);
                        vec![
                            xa_air_mk_blk(
                                xa_air_blk_id(blk),
                                xa_air_blk_name(blk),
                                xa_air_blk_params(blk),
                                nvec,
                                nterm,
                                xa_air_blk_attrs(blk)
                            ),
                            nid,
                            nth(1, fr),
                            nth(2, fr)
                        ]
                    }
                }
            }
        }
    }
}

/// One pass of 4A.3 disjoint bit-test branch fusion + B2.2 signed-range unsigned fusion across `blks[b..nb-1]`.
// local
fn xa_air_opt_l_af_btbr_scan(blks: Val, b: Val, nb: Val, blkidx: Val, ic: Val, ublk: Val, fdef: Val, valtbl: Val, dead: Val, mod_m: Val, k: Val, used: Val, chg: Val) -> Val {
    if (b >= nb) {
        cons(mod_m, chg)
    } else if dead.contains_key(b) {
        xa_air_opt_l_af_btbr_scan(blks, al_wrap((b + 1)), nb, blkidx, ic, ublk, fdef, valtbl, dead, mod_m, k, used, chg)
    } else {
        let r = al_or(
            xa_air_opt_l_af_try_btbr(al_vec_ref(blks, b), b, blks, blkidx, ic, ublk, fdef, valtbl, dead, k, used),
            || xa_air_opt_l_af_try_rngbr(al_vec_ref(blks, b), b, blks, blkidx, ic, ublk, fdef, valtbl, dead, k, used)
        );
        if r.is_none() {
            xa_air_opt_l_af_btbr_scan(blks, al_wrap((b + 1)), nb, blkidx, ic, ublk, fdef, valtbl, dead, mod_m, k, used, chg)
        } else {
            xa_air_opt_l_af_btbr_scan(blks, al_wrap((b + 1)), nb, blkidx, ic, ublk, fdef, valtbl, map_put(dead, nth(1, r), true), map_put(mod_m, b, nth(0, r)), nth(2, r), nth(3, r), true)
        }
    }
}

// local
fn xa_air_opt_l_af_btbr_iter(fn_: Val, left: Val) -> Val {
    let blks = xa_air_fn_blocks(fn_);
    let nb = blks.len();
    if ((left <= 0) || (nb < 3)) {
        fn_
    } else {
        let bi = xa_air_fn_blkidx(fn_);
        let vt = xa_air_fn_valtbl(fn_);
        let ic = xa_air_opt_l_ic_incnts(blks, 0, nb, bi, HashMap::new());
        let ub = xa_air_opt_l_af_var_ublk(blks, 0, nb, HashMap::new());
        let fdef = xa_air_opt_l_af_fdef_blks(blks, 0, nb, HashMap::new());
        let r = xa_air_opt_l_af_btbr_scan(blks, 0, nb, bi, ic, ub, fdef, vt, HashMap::new(), HashMap::new(), 0, HashMap::new(), None);
        if tail(r).is_none() {
            fn_
        } else {
            let nblks = xa_air_opt_l_fd_rebuild(blks, 0, nb, head(r), None);
            let fn1 = xa_air_opt_dce_fn(xa_air_opt_prune_unreachable(xa_air_opt_rebuild_fn_bi(fn_, nblks, bi)));
            xa_air_opt_l_af_btbr_iter(fn1, al_wrap((left - 1)))
        }
    }
}

/// Match a block's final `br` as `(list scrut-var key-imm arm-ref next-ref cond-name)` for 4A.5, or nil.
// local
fn xa_air_opt_l_af_eq_br(blk: Val, b: Val, fdef: Val, valtbl: Val, ublk: Val, single_inst_p: Val) -> Val {
    let insts = xa_air_blk_insts(blk);
    let ni = insts.len();
    let tm = xa_air_blk_term(blk);
    let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
    let ta = (if tm.is_none() { None } else { xa_air_term_args(tm) });
    if (!((top == "br") &&
        (xa_list_len(ta) == 3) &&
        al_eq(xa_air_v_op_tag(nth(0, ta)), sym("var")) &&
        al_eq(xa_air_v_op_tag(nth(1, ta)), sym("blk-ref")) &&
        al_eq(xa_air_v_op_tag(nth(2, ta)), sym("blk-ref")) &&
        al_truthy(&((if al_truthy(&(single_inst_p)) { (ni == 1) } else { (ni >= 1) }))))) {
        None
    } else {
        let cn = xa_air_v_op_arg1(nth(0, ta));
        let ci = (if al_truthy(&(single_inst_p)) { insts[0] } else { fdef.get(cn) });
        let cop = if ci.is_none() {
            ""
        } else {
            {
                let o = xa_air_inst_op(ci);
                if stringp(o) {
                    o
                } else {
                    o.to_string()
                }
            }
        };
        let vi = if ((cop == "l.eq") || (cop == "l.ne")) {
            xa_air_opt_l_af_var_imm(xa_air_inst_args(ci))
        } else {
            None
        };
        if (vi.is_none() ||
            (!al_truthy(&(xa_air_opt_l_af_s60_p(tail(vi))))) ||
            (!((xa_air_v_op_type(vec![sym("var"), head(vi)], valtbl)).to_string() == "i64")) ||
            (al_truthy(&(single_inst_p)) &&
                al_truthy(&({
                    let ds = xa_air_inst_dsts(ci);
                    (!(pairp(ds) &&
                        tail(ds).is_none() &&
                        (xa_air_v_dst_name(head(ds)) == cn) &&
                        al_truthy(&({
                            let u = ublk.get(cn);
                            (u.is_none() || (u == b))
                        }))))
                })))) {
            None
        } else if (cop == "l.eq") {
            vec![head(vi), tail(vi), nth(1, ta), nth(2, ta), cn]
        } else {
            vec![head(vi), tail(vi), nth(2, ta), nth(1, ta), cn]
        }
    }
}

/// Walk linear `l.eq` chain from `nid` collecting `(arms-rev chain-ids-map default-ref)`.
// local
fn xa_air_opt_l_af_eq_walk(nid: Val, scrut: Val, blks: Val, blkidx: Val, ic: Val, fdef: Val, valtbl: Val, ublk: Val, keys: Val, arms: Val, cids: Val) -> Val {
    let blk = al_vec_ref(blks, nid);
    if ((nid == 0) ||
        cids.contains_key(nid) ||
        (!(ic.get(nid) == 1)) ||
        (!xa_air_blk_params(blk).is_none())) {
        vec![arms, cids, vec![sym("blk-ref"), xa_air_blk_name(blk), None]]
    } else {
        let eb = xa_air_opt_l_af_eq_br(blk, nid, fdef, valtbl, ublk, true);
        if (eb.is_none() ||
            (!(nth(0, eb) == scrut)) ||
            keys.contains_key(nth(1, eb)) ||
            (!((nth(2, nth(2, eb))).is_none())) ||
            (!((nth(2, nth(3, eb))).is_none()))) {
            vec![arms, cids, vec![sym("blk-ref"), xa_air_blk_name(blk), None]]
        } else {
            let nref = nth(3, eb);
            let arms1 = cons(cons(nth(1, eb), nth(2, eb)), arms);
            let cids1 = map_put(cids, nid, true);
            let keys1 = map_put(keys, nth(1, eb), true);
            let nxt = blkidx.get(nth(1, nref));
            if nxt.is_none() {
                vec![arms1, cids1, nref]
            } else {
                xa_air_opt_l_af_eq_walk(nxt, scrut, blks, blkidx, ic, fdef, valtbl, ublk, keys1, arms1, cids1)
            }
        }
    }
}

/// Tail-recursive insertion-sort for `(key . arm-ref)` pairs in ascending `key` order.
// local
fn xa_air_opt_l_af_ins_arm(item: Val, xs: Val, pref: Val) -> Val {
    if xs.is_none() {
        xa_rev_prepend(pref, vec![item])
    } else if (head(item) < head(head(xs))) {
        xa_rev_prepend(pref, cons(item, xs))
    } else {
        xa_air_opt_l_af_ins_arm(item, tail(xs), cons(head(xs), pref))
    }
}

pub fn xa_air_opt_l_af_sort_arms(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xa_air_opt_l_af_sort_arms(tail(xs), xa_air_opt_l_af_ins_arm(head(xs), acc, None))
    }
}

/// Verify no arm or default target jumps back into any consumed chain block in `cids`.
pub fn xa_air_opt_l_af_targets_safe_p(arms: Val, dref: Val, cids: Val, blkidx: Val) -> Val {
    if arms.is_none() {
        let id = blkidx.get(nth(1, dref));
        (id.is_none() || (!cids.contains_key(id)))
    } else {
        let id = blkidx.get(nth(1, tail(head(arms))));
        if ((!id.is_none()) && cids.contains_key(id)) {
            None
        } else {
            xa_air_opt_l_af_targets_safe_p(tail(arms), dref, cids, blkidx)
        }
    }
}

/// Allocate a fresh block name `_afb_<k>` absent from `blkidx` and `bused`.
// local
fn xa_air_opt_l_af_fresh_blk(k: Val, blkidx: Val, bused: Val) -> Val {
    let nm = concat("_afb_", k.to_string());
    if (blkidx.contains_key(nm) || bused.contains_key(nm)) {
        xa_air_opt_l_af_fresh_blk(al_wrap((k + 1)), blkidx, bused)
    } else {
        vec![nm, al_wrap((k + 1)), map_put(bused, nm, true)]
    }
}

/// Split list `xs` at index `n` into `(cons prefix suffix)`.
// local
fn xa_air_opt_l_af_split_n(xs: Val, n: Val, acc: Val) -> Val {
    if ((n <= 0) || xs.is_none()) {
        cons(reverse(acc), xs)
    } else {
        xa_air_opt_l_af_split_n(tail(xs), al_wrap((n - 1)), cons(head(xs), acc))
    }
}

/// Tail-recursive worklist builder for balanced binary decision tree over sorted `arms` (`len >= 1`).
/// Each work item is `(list is-root bid bnm sub-arms)`. Returns `(list root-insts root-term new-blks-rev)`.
// local
fn xa_air_opt_l_af_bt_wl(wl: Val, scrut: Val, dref: Val, src: Val, nbid: Val, vk: Val, bk: Val, vt: Val, blkidx: Val, vused: Val, bused: Val, r_insts: Val, r_term: Val, blks_acc: Val) -> Val {
    if wl.is_none() {
        vec![r_insts, r_term, blks_acc]
    } else {
        let it = head(wl);
        let rest = tail(wl);
        let is_root = nth(0, it);
        let bid = nth(1, it);
        let bnm = nth(2, it);
        let arms = nth(3, it);
        let len_a = xa_list_len(arms);
        if (len_a == 1) {
            let fc = xa_air_opt_l_af_fresh("_af_", vk, vt, vused);
            let ic = xa_air_mk_inst(
                vec![vec![nth(0, fc), "b1"]],
                "l.eq",
                vec![vec![sym("var"), scrut], vec![sym("imm-i"), head(head(arms))]],
                None,
                src,
                None
            );
            let tm = xa_air_mk_term("br", vec![vec![sym("var"), nth(0, fc)], tail(head(arms)), dref], src, None);
            if al_truthy(&(is_root)) {
                xa_air_opt_l_af_bt_wl(rest, scrut, dref, src, nbid, nth(1, fc), bk, vt, blkidx, nth(2, fc), bused, vec![ic], tm, blks_acc)
            } else {
                let nb = xa_air_mk_blk(bid, bnm, None, xa_air_list_to_vec(vec![ic]), tm, None);
                xa_air_opt_l_af_bt_wl(rest, scrut, dref, src, nbid, nth(1, fc), bk, vt, blkidx, nth(2, fc), bused, r_insts, r_term, cons(nb, blks_acc))
            }
        } else if (len_a == 2) {
            let rb = xa_air_opt_l_af_fresh_blk(bk, blkidx, bused);
            let rnm = nth(0, rb);
            let rid = nbid;
            let fc = xa_air_opt_l_af_fresh("_af_", vk, vt, vused);
            let ic = xa_air_mk_inst(
                vec![vec![nth(0, fc), "b1"]],
                "l.eq",
                vec![vec![sym("var"), scrut], vec![sym("imm-i"), head(head(arms))]],
                None,
                src,
                None
            );
            let tm = xa_air_mk_term(
                "br",
                vec![vec![sym("var"), nth(0, fc)], tail(head(arms)), vec![sym("blk-ref"), rnm, None]],
                src,
                None
            );
            let wl1 = cons(vec![None, rid, rnm, tail(arms)], rest);
            if al_truthy(&(is_root)) {
                xa_air_opt_l_af_bt_wl(wl1, scrut, dref, src, al_wrap((nbid + 1)), nth(1, fc), nth(1, rb), vt, blkidx, nth(2, fc), nth(2, rb), vec![ic], tm, blks_acc)
            } else {
                let nb = xa_air_mk_blk(bid, bnm, None, xa_air_list_to_vec(vec![ic]), tm, None);
                xa_air_opt_l_af_bt_wl(wl1, scrut, dref, src, al_wrap((nbid + 1)), nth(1, fc), nth(1, rb), vt, blkidx, nth(2, fc), nth(2, rb), r_insts, r_term, cons(nb, blks_acc))
            }
        } else {
            let sp = xa_air_opt_l_af_split_n(arms, al_wrap(al_div(len_a, 2)), None);
            let l_arms = head(sp);
            let r_arms = tail(sp);
            let piv = head(head(r_arms));
            let lb = xa_air_opt_l_af_fresh_blk(bk, blkidx, bused);
            let rb = xa_air_opt_l_af_fresh_blk(nth(1, lb), blkidx, nth(2, lb));
            let lnm = nth(0, lb);
            let rnm = nth(0, rb);
            let lid = nbid;
            let rid = al_wrap((nbid + 1));
            let fc = xa_air_opt_l_af_fresh("_af_", vk, vt, vused);
            let ic = xa_air_mk_inst(
                vec![vec![nth(0, fc), "b1"]],
                "l.lt",
                vec![vec![sym("var"), scrut], vec![sym("imm-i"), piv]],
                None,
                src,
                None
            );
            let tm = xa_air_mk_term(
                "br",
                vec![vec![sym("var"), nth(0, fc)], vec![sym("blk-ref"), lnm, None], vec![sym("blk-ref"), rnm, None]],
                src,
                None
            );
            let wl1 = cons(vec![None, lid, lnm, l_arms], cons(vec![None, rid, rnm, r_arms], rest));
            if al_truthy(&(is_root)) {
                xa_air_opt_l_af_bt_wl(wl1, scrut, dref, src, al_wrap((nbid + 2)), nth(1, fc), nth(1, rb), vt, blkidx, nth(2, fc), nth(2, rb), vec![ic], tm, blks_acc)
            } else {
                let nb = xa_air_mk_blk(bid, bnm, None, xa_air_list_to_vec(vec![ic]), tm, None);
                xa_air_opt_l_af_bt_wl(wl1, scrut, dref, src, al_wrap((nbid + 2)), nth(1, fc), nth(1, rb), vt, blkidx, nth(2, fc), nth(2, rb), r_insts, r_term, cons(nb, blks_acc))
            }
        }
    }
}

/// Try 4A.5 balanced binary search tree conversion on linear `>= 5`-arm `l.eq` chain rooted at `b`.
// local
fn xa_air_opt_l_af_bsearch_scan(blks: Val, b: Val, nb: Val, blkidx: Val, ic: Val, fdef: Val, vt: Val, ublk: Val) -> Val {
    if (b >= nb) {
        None
    } else {
        let blk = al_vec_ref(blks, b);
        let eb = xa_air_opt_l_af_eq_br(blk, b, fdef, vt, ublk, None);
        if (eb.is_none() || (!((nth(2, nth(2, eb))).is_none())) || (!((nth(2, nth(3, eb))).is_none()))) {
            xa_air_opt_l_af_bsearch_scan(blks, al_wrap((b + 1)), nb, blkidx, ic, fdef, vt, ublk)
        } else {
            let nid = blkidx.get(nth(1, nth(3, eb)));
            if nid.is_none() {
                xa_air_opt_l_af_bsearch_scan(blks, al_wrap((b + 1)), nb, blkidx, ic, fdef, vt, ublk)
            } else {
                let wk = xa_air_opt_l_af_eq_walk(nid, nth(0, eb), blks, blkidx, ic, fdef, vt, ublk, map_put(HashMap::new(), nth(1, eb), true), vec![cons(nth(1, eb), nth(2, eb))], map_put(HashMap::new(), b, true));
                let arms = nth(0, wk);
                let cids = nth(1, wk);
                let dref = nth(2, wk);
                if ((xa_list_len(arms) >= 5) &&
                    al_truthy(&(xa_air_opt_l_af_targets_safe_p(arms, dref, cids, blkidx)))) {
                    vec![b, nth(0, eb), xa_air_opt_l_af_sort_arms(arms, None), dref]
                } else {
                    xa_air_opt_l_af_bsearch_scan(blks, al_wrap((b + 1)), nb, blkidx, ic, fdef, vt, ublk)
                }
            }
        }
    }
}

// local
fn xa_air_opt_l_af_bsearch_fn(fn_: Val) -> Val {
    let blks = xa_air_fn_blocks(fn_);
    let nb = blks.len();
    if (nb < 6) {
        fn_
    } else {
        let bi = xa_air_fn_blkidx(fn_);
        let vt = xa_air_fn_valtbl(fn_);
        let ic = xa_air_opt_l_ic_incnts(blks, 0, nb, bi, HashMap::new());
        let fdef = xa_air_opt_l_af_fdef_blks(blks, 0, nb, HashMap::new());
        let ub = xa_air_opt_l_af_var_ublk(blks, 0, nb, HashMap::new());
        let hit = xa_air_opt_l_af_bsearch_scan(blks, 0, nb, bi, ic, fdef, vt, ub);
        if hit.is_none() {
            fn_
        } else {
            let b0 = nth(0, hit);
            let blk = al_vec_ref(blks, b0);
            let bt = xa_air_opt_l_af_bt_wl(vec![vec![true, b0, xa_air_blk_name(blk), nth(2, hit)]], nth(1, hit), nth(3, hit), xa_air_term_src(xa_air_blk_term(blk)), nb, 0, 0, vt, bi, HashMap::new(), HashMap::new(), None, None, None);
            let bi0 = xa_air_blk_insts(blk);
            let ni0 = xa_air_list_to_vec(xa_append_fast(reverse(xa_air_opt_l_ic_push_vec(bi0, 0, bi0.len(), None)), nth(0, bt)));
            let nblk0 = xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                ni0,
                nth(1, bt),
                xa_air_blk_attrs(blk)
            );
            let base = xa_air_opt_l_fd_rebuild(blks, 0, nb, map_put(HashMap::new(), b0, nblk0), None);
            let all_b = xa_air_list_to_vec(xa_append_fast(reverse(xa_air_opt_l_ic_push_vec(base, 0, base.len(), None)), reverse(nth(2, bt))));
            xa_air_opt_dce_fn(xa_air_opt_prune_unreachable(xa_air_opt_rebuild_fn(fn_, all_b)))
        }
    }
}

/// Sink single-use `br` comparison `cn` to the end of `blk` past pure intervening instructions (restores cmp+jcc fusion).
// local
fn xa_air_opt_l_af_sink_brcmp_blk(blk: Val) -> Val {
    let insts = xa_air_blk_insts(blk);
    let ni = insts.len();
    let tm = xa_air_blk_term(blk);
    let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
    let ta = (if tm.is_none() { None } else { xa_air_term_args(tm) });
    if (!((ni >= 2) &&
        (top == "br") &&
        (xa_list_len(ta) == 3) &&
        al_eq(xa_air_v_op_tag(nth(0, ta)), sym("var")))) {
        None
    } else {
        let cn = xa_air_v_op_arg1(nth(0, ta));
        let last_i = al_vec_ref(insts, al_wrap((ni - 1)));
        let lds = xa_air_inst_dsts(last_i);
        if (pairp(lds) && tail(lds).is_none() && (xa_air_v_dst_name(head(lds)) == cn)) {
            None
        } else {
            let ci = xa_air_opt_l_af_find_cmp_idx(insts, 0, al_wrap((ni - 1)), cn);
            if ((ci < 0) ||
                (!(al_truthy(&(xa_air_opt_l_af_tail_pure_no_use_p(insts, al_wrap((ci + 1)), ni, cn)))))) {
                None
            } else {
                let cins = al_vec_ref(insts, ci);
                let pre = xa_air_opt_l_ic_push_vec(insts, 0, ci, None);
                let mid = xa_air_opt_l_ic_push_vec(insts, al_wrap((ci + 1)), ni, pre);
                let nvec = xa_air_list_to_vec(reverse(cons(cins, mid)));
                xa_air_mk_blk(
                    xa_air_blk_id(blk),
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    nvec,
                    tm,
                    xa_air_blk_attrs(blk)
                )
            }
        }
    }
}

// local
fn xa_air_opt_l_af_find_cmp_idx(insts: Val, i: Val, lim: Val, cn: Val) -> Val {
    if (i >= lim) {
        -1
    } else {
        let ins = al_vec_ref(insts, i);
        let ds = xa_air_inst_dsts(ins);
        if (pairp(ds) &&
            tail(ds).is_none() &&
            (xa_air_v_dst_name(head(ds)) == cn) &&
            al_truthy(&(xa_air_opt_l_cmp_op_p(xa_air_inst_op(ins).to_string())))) {
            i
        } else {
            xa_air_opt_l_af_find_cmp_idx(insts, al_wrap((i + 1)), lim, cn)
        }
    }
}

// local
fn xa_air_opt_l_af_tail_pure_no_use_p(insts: Val, i: Val, n: Val, cn: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        if (al_truthy(&(xa_air_opt_l_ic_op_ok_p(op))) &&
            (!(al_truthy(&(xa_air_uiv_ops_mention_p(xa_air_inst_args(ins), cn, "__none__")))))) {
            xa_air_opt_l_af_tail_pure_no_use_p(insts, al_wrap((i + 1)), n, cn)
        } else {
            None
        }
    }
}

// local
fn xa_air_opt_l_af_sink_blks(blks: Val, b: Val, nb: Val, acc: Val, chg: Val) -> Val {
    if (b >= nb) {
        cons(xa_air_list_to_vec(reverse(acc)), chg)
    } else {
        let blk = al_vec_ref(blks, b);
        let nb1 = xa_air_opt_l_af_sink_brcmp_blk(blk);
        xa_air_opt_l_af_sink_blks(blks, al_wrap((b + 1)), nb, cons((if nb1.is_none() { blk } else { nb1 }), acc), (if al_truthy(&(chg)) { chg } else { (!nb1.is_none()) }))
    }
}

/// Public AIR-L pass: algebraic folds (OR-mask merge, shifted bit-test, bool select + sign-bit OR,
/// two-const `l.*.ovf`, `sext i32` + `l.shl 3` cancellation, disjoint bit-test & signed-range branch fusion,
/// balanced binary search for dense `l.eq` chains, and branch-compare sinking).
pub fn xa_air_opt_l_alg_fold_fn(fn_: Val) -> Val {
    let blks = xa_air_fn_blocks(fn_);
    let nb = blks.len();
    if ((!(al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(fn_), "loop-opt"))))) ||
        (nb <= 0) ||
        al_truthy(&(xa_air_opt_has_handler_p(blks, 0, nb))) ||
        al_truthy(&(xa_air_opt_l_ic_has_hcase_p(blks, 0, nb)))) {
        fn_
    } else {
        let fdef = xa_air_opt_l_af_fdef_blks(blks, 0, nb, HashMap::new());
        let vt = xa_air_fn_valtbl(fn_);
        let r1 = xa_air_opt_l_af_inst_blks(blks, 0, nb, fdef, vt, 0, HashMap::new(), None, None);
        let fn1 = if al_truthy(&(nth(1, r1))) {
            xa_air_opt_dce_fn(xa_air_opt_rebuild_fn_bi(fn_, nth(0, r1), xa_air_fn_blkidx(fn_)))
        } else {
            fn_
        };
        let fn2 = xa_air_opt_l_af_btbr_iter(fn1, 4);
        let fn3 = xa_air_opt_l_af_bsearch_fn(fn2);
        let fn4 = if (al_eq(fn1, fn_) && al_eq(fn2, fn1) && al_eq(fn3, fn2)) {
            fn_
        } else {
            xa_air_opt_l_fn_core(fn3)
        };
        let b4 = xa_air_fn_blocks(fn4);
        let sr = xa_air_opt_l_af_sink_blks(b4, 0, b4.len(), None, None);
        if al_truthy(&(tail(sr))) {
            xa_air_opt_rebuild_fn_bi(fn4, head(sr), xa_air_fn_blkidx(fn4))
        } else {
            fn4
        }
    }
}

/// Rewrite the cloned `l.eq`/`l.ne` loop guard instruction `cn` to `l.uge`/`l.ult` with IV `xn` on the left.
// local
fn xa_air_opt_loop_eq2u_insts(insts: Val, i: i64, n: i64, cn: Val, xn: Val, eop: Val, nop: Val, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let ins = al_vec_ref(insts, i);
        let ds = xa_air_inst_dsts(ins);
        let d0 = (if (pairp(ds) && tail(ds).is_none()) { xa_air_v_dst_name(head(ds)) } else { None });
        let op = (if (d0 == cn) { xa_air_opt_licm_opstr(xa_air_inst_op(ins)) } else { None });
        let as_ = (if (op == eop) { xa_air_inst_args(ins) } else { None });
        let nins = (if ((xa_list_len(as_) == 2) &&
            al_truthy(&(xa_air_opt_licm_var_p(nth(0, as_)))) &&
            (nth(1, nth(0, as_)) == xn)) { xa_air_mk_inst(ds, nop, as_, xa_air_inst_facts(ins), xa_air_inst_src(ins), None) } else { (if ((xa_list_len(as_) == 2) &&
            al_truthy(&(xa_air_opt_licm_var_p(nth(1, as_)))) &&
            (nth(1, nth(1, as_)) == xn)) { xa_air_mk_inst(
            ds,
            nop,
            vec![nth(1, as_), nth(0, as_)],
            xa_air_inst_facts(ins),
            xa_air_inst_src(ins),
            None
        ) } else { ins }) });
        xa_air_opt_loop_eq2u_insts(insts, al_wrap((i + 1)), n, cn, xn, eop, nop, cons(nins, acc))
    }
}

/// Walk fast-clone blocks `blks` to rewrite guard block `gbn`'s `l.eq`/`l.ne` guard to `l.uge`/`l.ult`.
// local
fn xa_air_opt_loop_eq2u_blks(blks: Val, gbn: Val, cn: Val, xn: Val, eop: Val, nop: Val, acc: Val) -> Val {
    if blks.is_none() {
        reverse(acc)
    } else {
        let b = head(blks);
        let b1 = if (xa_air_blk_name(b) == gbn) {
            {
                let is = xa_air_blk_insts(b);
                xa_air_mk_blk(
                    xa_air_blk_id(b),
                    xa_air_blk_name(b),
                    xa_air_blk_params(b),
                    xa_air_opt_loop_eq2u_insts(is, 0, is.len(), cn, xn, eop, nop, None),
                    xa_air_blk_term(b),
                    xa_air_blk_attrs(b)
                )
            }
        } else {
            b
        };
        xa_air_opt_loop_eq2u_blks(tail(blks), gbn, cn, xn, eop, nop, cons(b1, acc))
    }
}

/// Rewrite the cloned `l.eq`/`l.ne` loop guard in `cblks` to `l.uge`/`l.ult` once the BCE dispatch proved
/// `0 <= b0 < lim`, `lim + c > lim`, and `(lim - b0) & (c - 1) = 0`, exposing `0 <=u iv <u lim` to AIR-L/MIR CT checks.
pub fn xa_air_opt_loop_eq_to_u(cblks: Val, lp: Val, iv: Val, dk: Val, fx: Val, blocks: Val, bmap: Val, vmap: Val) -> Val {
    let gbn = if (al_truthy(&(iv[15])) && iv[13].is_none() && (iv[14] == 0)) {
        bmap.get(xa_air_blk_name(al_vec_ref(blocks, iv[12])))
    } else {
        None
    };
    let cv = (if gbn.is_none() { None } else { vmap.get(iv[10]) });
    let cn = (if al_truthy(&(xa_air_opt_licm_var_p(cv))) { nth(1, cv) } else { None });
    let x = iv[3];
    let xn = if ((!cn.is_none()) && al_truthy(&(xa_air_opt_licm_var_p(x)))) {
        {
            let rx = vmap.get(nth(1, x));
            if al_truthy(&(xa_air_opt_licm_var_p(rx))) {
                nth(1, rx)
            } else {
                nth(1, x)
            }
        }
    } else {
        None
    };
    if xn.is_none() {
        cblks
    } else {
        let inv = iv[11];
        xa_air_opt_loop_eq2u_blks(cblks, gbn, cn, xn, (if al_truthy(&(inv)) { "l.eq" } else { "l.ne" }), (if al_truthy(&(inv)) { "l.uge" } else { "l.ult" }), None)
    }
}

