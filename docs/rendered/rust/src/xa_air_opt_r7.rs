// [Alien pure view (rust) | 226 fns, 0 structs | 0 effectful]
// Alien `int` is an exact integer; this Rust view spells it i128 (AlienInt): int arithmetic is checked and
// panics past the i128 range, and an integer literal outside it is a compile error.
pub type AlienInt = i128;
pub fn al_int_add(a: impl Into<AlienInt>, b: impl Into<AlienInt>) -> AlienInt {
    a.into().checked_add(b.into()).expect("Alien int overflow: exceeds the Rust view's i128 range")
}
pub fn al_int_sub(a: impl Into<AlienInt>, b: impl Into<AlienInt>) -> AlienInt {
    a.into().checked_sub(b.into()).expect("Alien int overflow: exceeds the Rust view's i128 range")
}
pub fn al_int_mul(a: impl Into<AlienInt>, b: impl Into<AlienInt>) -> AlienInt {
    a.into().checked_mul(b.into()).expect("Alien int overflow: exceeds the Rust view's i128 range")
}
// Alien `num` is any number: an exact integer or an f64; mixing the two in arithmetic or a comparison panics,
// as Alien raises a type error.
#[derive(Debug, Clone, Copy, PartialEq)]
pub enum AlienNum {
    Int(AlienInt),
    F64(f64),
}
impl From<i32> for AlienNum {
    fn from(x: i32) -> Self {
        AlienNum::Int(x as AlienInt)
    }
}
impl From<i64> for AlienNum {
    fn from(x: i64) -> Self {
        AlienNum::Int(x as AlienInt)
    }
}
impl From<i128> for AlienNum {
    fn from(x: i128) -> Self {
        AlienNum::Int(x)
    }
}
impl From<f64> for AlienNum {
    fn from(x: f64) -> Self {
        AlienNum::F64(x)
    }
}
impl PartialOrd for AlienNum {
    fn partial_cmp(&self, o: &Self) -> Option<std::cmp::Ordering> {
        match (self, o) {
            (AlienNum::Int(a), AlienNum::Int(b)) => a.partial_cmp(b),
            (AlienNum::F64(a), AlienNum::F64(b)) => a.partial_cmp(b),
            _ => panic!("Alien num comparison: cannot mix int and f64"),
        }
    }
}
impl std::fmt::Display for AlienNum {
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
        match self {
            AlienNum::Int(v) => write!(f, "{}", v),
            AlienNum::F64(v) => write!(f, "{:?}", v),
        }
    }
}
pub fn al_num_from<T: Into<AlienNum>>(x: T) -> AlienNum {
    x.into()
}
pub fn al_num_arith(a: AlienNum, b: AlienNum, op: char) -> AlienNum {
    match (a, b) {
        (AlienNum::Int(x), AlienNum::Int(y)) => AlienNum::Int(match op { '+' => al_int_add(x, y), '-' => al_int_sub(x, y), _ => al_int_mul(x, y) }),
        (AlienNum::F64(x), AlienNum::F64(y)) => AlienNum::F64(match op { '+' => x + y, '-' => x - y, _ => x * y }),
        _ => panic!("Alien num arithmetic: cannot mix int and f64 (Alien raises a type error)"),
    }
}
pub fn al_num_add(a: impl Into<AlienNum>, b: impl Into<AlienNum>) -> AlienNum {
    al_num_arith(a.into(), b.into(), '+')
}
impl std::ops::Add for AlienNum {
    type Output = AlienNum;
    fn add(self, o: AlienNum) -> AlienNum {
        al_num_arith(self, o, '+')
    }
}
pub fn al_num_sub(a: impl Into<AlienNum>, b: impl Into<AlienNum>) -> AlienNum {
    al_num_arith(a.into(), b.into(), '-')
}
impl std::ops::Sub for AlienNum {
    type Output = AlienNum;
    fn sub(self, o: AlienNum) -> AlienNum {
        al_num_arith(self, o, '-')
    }
}
pub fn al_num_mul(a: impl Into<AlienNum>, b: impl Into<AlienNum>) -> AlienNum {
    al_num_arith(a.into(), b.into(), '*')
}
impl std::ops::Mul for AlienNum {
    type Output = AlienNum;
    fn mul(self, o: AlienNum) -> AlienNum {
        al_num_arith(self, o, '*')
    }
}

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
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// AIR-L verifier helper for `v.pack` / `v.packh` (hosted in `xa_air_opt_r7` to keep `xa_air_verify` under 3000 LOC).
pub fn xa_air_v_check_pack(opstr: String, ndsts: i64, d0ty: Val, args: Val, valtbl: Val, fn_name: Val, blk_name: Val, src: Val, errs: Val) -> Val {
    let has_ty = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
    let mty = (if al_truthy(&(has_ty)) { xa_air_v_op_arg1(head(args)) } else { None });
    let a0 = (if (al_truthy(&(has_ty)) && (xa_list_len(args) == 3)) { nth(1, args) } else { None });
    let a1 = (if (al_truthy(&(has_ty)) && (xa_list_len(args) == 3)) { nth(2, args) } else { None });
    let t0 = (if a0.is_none() { None } else { xa_air_v_op_type(a0, valtbl) });
    let t1 = (if a1.is_none() { None } else { xa_air_v_op_type(a1, valtbl) });
    let e1 = if ((ndsts == 1) &&
            al_truthy(&(has_ty)) &&
            al_truthy(&(xa_air_v_vec_type_p(d0ty))) &&
            ((nth(1, d0ty)).to_string() == "f64") &&
            ((nth(2, d0ty) == 2) || ((opstr == "v.pack") && (nth(2, d0ty) == 4))) &&
            al_truthy(&(xa_air_type_eq_p(d0ty, mty)))) {
        errs
    } else {
        xa_air_v_push_err(
            errs,
            fn_name,
            blk_name,
            src,
            concat(opstr, " must produce (vec f64 2|4) matching imm-type")
        )
    };
    let v2ty = vec![sym("vec"), "f64", 2];
    let ok_lanes = (if (opstr == "v.packh") { if (!t0.is_none()) {
        if (!t1.is_none()) {
            (if al_truthy(&(xa_air_type_eq_p(t0, v2ty))) { xa_air_type_eq_p(t1, v2ty) } else { None })
        } else {
            None
        }
    } else {
        None
    } } else { (if (al_truthy(&(xa_air_v_vec_type_p(d0ty))) && (nth(2, d0ty) == 4)) { if (!t0.is_none()) {
        if (!t1.is_none()) {
            (if al_truthy(&(xa_air_type_eq_p(t0, v2ty))) { xa_air_type_eq_p(t1, v2ty) } else { None })
        } else {
            None
        }
    } else {
        None
    } } else { if (!t0.is_none()) {
        if (!t1.is_none()) {
            if ((t0.to_string() == "f64") && (t1.to_string() == "f64")) {
                true
            } else {
                (if al_truthy(&(xa_air_type_eq_p(t0, v2ty))) { xa_air_type_eq_p(t1, v2ty) } else { None })
            }
        } else {
            None
        }
    } else {
        None
    } }) });
    if al_truthy(&(ok_lanes)) {
        e1
    } else {
        xa_air_v_push_err(e1, fn_name, blk_name, src, concat(opstr, " operand type mismatch"))
    }
}

/// True when `vnm:i64` is directly defined by `(= (vnm i64) (l.sext (type i64) x:i32))` in `blocks`.
// local
fn xa_air_r16fw_sext32_p(vnm: String, valtbl: Val, blocks: Vec<Val>) -> bool {
    let se = valtbl.get(vnm);
    let sb = (if se.is_none() { -1 } else { nth(3, se) });
    let si = (if se.is_none() { -1 } else { nth(4, se) });
    if numberp(sb) {
        if (sb >= 0) {
            if numberp(si) {
                if (si >= 0) {
                    {
                        let sins = al_vec_ref(xa_air_blk_insts(al_vec_ref(blocks, sb)), si);
                        let sas = xa_air_inst_args(sins);
                        (
                            (xa_air_opt_licm_opstr(xa_air_inst_op(sins)) == "l.sext") &&
                            (
                                (xa_list_len(sas) == 2) &&
                                (
                                    al_eq(xa_air_v_op_tag(nth(0, sas)), sym("imm-type")) &&
                                    (
                                        ((xa_air_v_op_arg1(nth(0, sas))).to_string() == "i64") &&
                                        (
                                            al_eq(xa_air_v_op_tag(nth(1, sas)), sym("var")) &&
                                            ((xa_air_v_op_type(nth(1, sas), valtbl)).to_string() == "i32")
                                        )
                                    )
                                )
                            )
                        )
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

// local
fn xa_air_r16fw_op_i32_p(op: Val, valtbl: Val, blocks: Vec<Val>) -> bool {
    let tg = xa_air_v_op_tag(op);
    if al_eq(tg, sym("var")) {
        xa_air_r16fw_sext32_p(xa_air_v_op_arg1(op), valtbl, blocks)
    } else if (al_eq(tg, sym("imm-i")) && al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(op))))) {
        ((xa_air_v_op_arg1(op) >= -2147483648) && (xa_air_v_op_arg1(op) <= 2147483647))
    } else {
        None
    }
}

// local
fn xa_air_r16fw_pidx(ps: Val, nm: String, i: i64) -> i64 {
    if ps.is_none() {
        -1
    } else if (xa_air_v_param_name(head(ps)) == nm) {
        i
    } else {
        xa_air_r16fw_pidx(tail(ps), nm, al_wrap((i + 1)))
    }
}

// local
fn xa_air_r16fw_ops_ok(ops: Val, bnm: String, pidx: i64, valtbl: Val, blocks: Vec<Val>, cnt: i64) -> i64 {
    if ops.is_none() {
        cnt
    } else {
        let a = head(ops);
        let tg = xa_air_v_op_tag(a);
        if (al_eq(tg, sym("blk-ref")) && (xa_air_v_op_arg1(a).to_string() == bnm)) {
            let as_ = xa_air_v_op_arg2(a);
            if ((pidx < xa_list_len(as_)) &&
                al_truthy(&(xa_air_r16fw_op_i32_p(nth(pidx, as_), valtbl, blocks)))) {
                xa_air_r16fw_ops_ok(tail(ops), bnm, pidx, valtbl, blocks, al_wrap((cnt + 1)))
            } else {
                -1
            }
        } else if al_eq(tg, sym("sw-arm")) {
            xa_air_r16fw_ops_ok(cons(nth(2, a), tail(ops)), bnm, pidx, valtbl, blocks, cnt)
        } else {
            xa_air_r16fw_ops_ok(tail(ops), bnm, pidx, valtbl, blocks, cnt)
        }
    }
}

// local
fn xa_air_r16fw_edges_ok(blocks: Vec<Val>, b: i64, nb: i64, bnm: String, pidx: i64, valtbl: Val, cnt: i64) -> i64 {
    if (b >= nb) {
        cnt
    } else {
        let tm = xa_air_blk_term(al_vec_ref(blocks, b));
        if tm.is_none() {
            xa_air_r16fw_edges_ok(blocks, al_wrap((b + 1)), nb, bnm, pidx, valtbl, cnt)
        } else {
            let c1 = xa_air_r16fw_ops_ok(xa_air_term_args(tm), bnm, pidx, valtbl, blocks, cnt);
            if (c1 < 0) {
                -1
            } else {
                xa_air_r16fw_edges_ok(blocks, al_wrap((b + 1)), nb, bnm, pidx, valtbl, c1)
            }
        }
    }
}

/// True when `vnm:i64` is a non-entry, non-handler, non-inst-target block param whose EVERY incoming edge
/// passes a direct `sext32` var or `i32`-range immediate (`[-2^31, 2^31-1]`, zero cyclic self-refs).
// local
fn xa_air_r16fw_bp_i32_p(vnm: String, valtbl: Val, blocks: Vec<Val>) -> bool {
    let se = valtbl.get(vnm);
    let sb = (if se.is_none() { -1 } else { nth(3, se) });
    let si = (if se.is_none() { -1 } else { nth(4, se) });
    let nb = blocks.len();
    if (!(numberp(sb) && (sb > 0) && (sb < nb) && ((!numberp(si)) || (si < 0)))) {
        None
    } else {
        let blk = al_vec_ref(blocks, sb);
        let bnm = xa_air_blk_name(blk).to_string();
        let ps = xa_air_blk_params(blk);
        let pidx = xa_air_r16fw_pidx(ps, vnm, 0);
        (
            (pidx >= 0) &&
            (
                ((xa_air_v_param_type(nth(pidx, ps))).to_string() == "i64") &&
                (
                    (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))))) &&
                    (
                        (!((xa_air_dbp_inst_tgts_blks(blocks, 0, nb, HashMap::new())).contains_key(bnm))) &&
                        (xa_air_r16fw_edges_ok(blocks, 0, nb, bnm, pidx, valtbl, 0) >= 1)
                    )
                )
            )
        )
    }
}

/// True when `w-nm` (operand of `l.fix.word`) is `(= (w-nm i64) (l.shl sx (i 3)))` where `sx:i64` is provably in `[-2^31, 2^31-1]`.
pub fn xa_air_opt_r16_fixword_i32_p(w_nm: String, valtbl: Val, blocks: Vec<Val>) -> bool {
    let we = valtbl.get(w_nm);
    let wb = (if we.is_none() { -1 } else { nth(3, we) });
    let wi = (if we.is_none() { -1 } else { nth(4, we) });
    if numberp(wb) {
        if (wb >= 0) {
            if numberp(wi) {
                if (wi >= 0) {
                    {
                        let wins = al_vec_ref(xa_air_blk_insts(al_vec_ref(blocks, wb)), wi);
                        let wds = xa_air_inst_dsts(wins);
                        let was = xa_air_inst_args(wins);
                        if (xa_air_opt_licm_opstr(xa_air_inst_op(wins)) == "l.shl") {
                            if pairp(wds) {
                                if tail(wds).is_none() {
                                    if (xa_air_v_dst_type(head(wds)).to_string() == "i64") {
                                        if (xa_list_len(was) == 2) {
                                            if al_eq(xa_air_v_op_tag(nth(0, was)), sym("var")) {
                                                if al_eq(xa_air_v_op_tag(nth(1, was)), sym("imm-i")) {
                                                    if (xa_air_v_op_arg1(nth(1, was)) == 3) {
                                                        {
                                                            let sx = xa_air_v_op_arg1(nth(0, was));
                                                            al_or(xa_air_r16fw_sext32_p(sx, valtbl, blocks), || xa_air_r16fw_bp_i32_p(sx, valtbl, blocks))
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

/// True when `ins` is `(l.fix.word w)` with explicit `(attr tag0 t)` (proves low 3 bits == 0, i.e., `"fix"`).
pub fn xa_air_opt_r16_fixword_tag0_p(ins: Val) -> bool {
    if (xa_air_opt_licm_opstr(xa_air_inst_op(ins)) == "l.fix.word") {
        xa_air_r5ub_tag0_true_p(xa_air_inst_attrs(ins))
    } else {
        None
    }
}

// local
fn xa_air_r16il_small_cands(fns: Val, ptw_m: Val, bad_m: Val, acc: Val) -> Val {
    if fns.is_none() {
        acc
    } else {
        let fn_ = head(fns);
        let nm = xa_air_fn_name(fn_);
        let at = xa_air_fn_attrs(fn_);
        let blocks = xa_air_fn_blocks(fn_);
        let nb = blocks.len();
        let ok0 = if ptw_m.contains_key(nm) {
            if (!bad_m.contains_key(nm)) {
                if al_truthy(&(xa_air_opt_licm_tag_p(at, "loop-opt"))) {
                    (
                        (!(al_truthy(&(xa_air_v_has_attr_p(at, "opt-size"))))) &&
                        (
                            (!(al_truthy(&(xa_air_v_has_attr_p(at, "wproof-body"))))) &&
                            (
                                (!(al_truthy(&(xa_air_v_has_attr_p(at, "acr-preempt"))))) &&
                                (
                                    (!(al_truthy(&(xa_air_v_has_attr_p(at, "ffi-export"))))) &&
                                    (
                                        (!al_truthy(&(xa_air_opt_h_inline_fn_forbidden_attr_p(fn_)))) &&
                                        (
                                            (xa_list_len(xa_air_fn_rets(fn_)) == 1) &&
                                            (
                                                (nb >= 1) &&
                                                (
                                                    (nb <= 24) &&
                                                    (xa_list_len(xa_air_blk_params(blocks[0])) == xa_list_len(xa_air_fn_params(fn_)))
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
                }
            } else {
                None
            }
        } else {
            None
        };
        let ni = if al_truthy(&(ok0)) {
            xa_air_r3ip_blks_ok(blocks, 0, nb, xa_air_fn_valtbl(fn_), xa_air_fn_blkidx(fn_), 0)
        } else {
            -1
        };
        xa_air_r16il_small_cands(tail(fns), ptw_m, bad_m, (if ((ni >= 0) && (ni <= 80)) { map_put(acc, nm, cons(fn_, ni)) } else { acc }))
    }
}

// local
fn xa_air_r16il_loop(fn_: Val, cands: Val, rem: i64, budget: i64) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    let ceff = {
        let v = xa_air_fn_effects(fn_);
        if numberp(v) {
            v
        } else {
            0
        }
    };
    if ((rem <= 0) || (budget <= 0) || (nb > 4800)) {
        fn_
    } else {
        let h1 = xa_air_opt_ll_find_site_ex(
            0,
            nb,
            xa_air_fn_name(fn_),
            xa_air_fn_rets(fn_),
            ceff,
            blocks,
            xa_air_fn_valtbl(fn_),
            cands,
            budget,
            5200,
            true
        );
        let hit = if (!h1.is_none()) {
            h1
        } else {
            xa_air_opt_ll_find_site_ex(
                0,
                nb,
                xa_air_fn_name(fn_),
                xa_air_fn_rets(fn_),
                ceff,
                blocks,
                xa_air_fn_valtbl(fn_),
                cands,
                budget,
                5200,
                None
            )
        };
        if hit.is_none() {
            fn_
        } else {
            xa_air_r16il_loop(xa_air_opt_ll_apply_pub(fn_, hit), cands, al_wrap((rem - 1)), al_wrap((budget - nth(4, hit))))
        }
    }
}

/// Per-function R16 leaf-pwf inline task (order-preserving `pmap-vec` worker for >= 8 fns).
// local
fn xa_air_r16il_one(fn_: Val, ptw_m: Val, cands: Val) -> Val {
    let nm = xa_air_fn_name(fn_);
    let at = xa_air_fn_attrs(fn_);
    let blocks = xa_air_fn_blocks(fn_);
    let ok = if ptw_m.contains_key(nm) {
        if al_truthy(&(xa_air_opt_licm_tag_p(at, "loop-opt"))) {
            (
                (!(al_truthy(&(xa_air_v_has_attr_p(at, "opt-size"))))) &&
                (
                    (!(al_truthy(&(xa_air_v_has_attr_p(at, "wproof-body"))))) &&
                    (
                        (!(al_truthy(&(xa_air_v_has_attr_p(at, "acr-preempt"))))) &&
                        (
                            (!(al_truthy(&(xa_air_v_has_attr_p(at, "pure"))))) &&
                            (
                                (!(al_truthy(&(xa_air_v_has_attr_p(at, "noalloc"))))) &&
                                (
                                    (!(al_truthy(&(xa_air_v_has_attr_p(at, "total"))))) &&
                                    (!(al_truthy(&(xa_air_opt_has_handler_p(blocks, 0, blocks.len())))))
                                )
                            )
                        )
                    )
                )
            )
        } else {
            None
        }
    } else {
        None
    };
    let f1 = (if al_truthy(&(ok)) { xa_air_r16il_loop(fn_, cands, 64, 4800) } else { fn_ });
    if al_eq(f1, fn_) {
        fn_
    } else {
        xa_air_opt_l_cfg_dce(xa_air_opt_r5_stride_bce_fn(xa_air_opt_r6_vec_len_opt_fn(f1)))
    }
}

// local
fn xa_air_r16il_par_task(t0: Val) -> Val {
    xa_air_r16il_one(nth(0, t0), nth(1, t0), nth(2, t0))
}

// local
fn xa_air_r16il_mk_tasks(fns: Val, ptw_m: Val, cands: Val, acc: Val) -> Val {
    if fns.is_none() {
        xa_air_list_to_vec(reverse(acc))
    } else {
        xa_air_r16il_mk_tasks(tail(fns), ptw_m, cands, cons(vec![head(fns), ptw_m, cands], acc))
    }
}

// local
fn xa_air_r16il_map(fns: Val, ptw_m: Val, cands: Val, acc: Val) -> Val {
    if (acc.is_none() && (xa_list_len(fns) >= 8)) {
        xa_be_x64_vec_to_list(pmap_vec(xa_air_r16il_par_task, xa_air_r16il_mk_tasks(fns, ptw_m, cands, None)))
    } else if fns.is_none() {
        reverse(acc)
    } else {
        xa_air_r16il_map(tail(fns), ptw_m, cands, cons(xa_air_r16il_one(head(fns), ptw_m, cands), acc))
    }
}

pub fn xa_air_opt_r16_inl_leaf_pwf_fns(fns: Val, ptw_m: Val) -> Val {
    if (ptw_m.len() == 0) {
        fns
    } else {
        let bad0 = tail(xa_air_r3lp_scan_c_fns(fns, HashMap::new(), HashMap::new()));
        let cands = xa_air_r16il_small_cands(fns, ptw_m, bad0, HashMap::new());
        if (cands.len() == 0) {
            fns
        } else {
            xa_air_r16il_map(fns, ptw_m, cands, None)
        }
    }
}

// local
fn xa_air_r16ds_pure_or_load_p(ins: Val) -> bool {
    if xa_air_inst_facts(ins).is_none() {
        if xa_air_inst_attrs(ins).is_none() {
            {
                let op = xa_air_inst_op(ins).to_string();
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
                                        (op == "l.fneg") ||
                                        (
                                            (op == "l.fabs") ||
                                            (
                                                (op == "l.bitcast") ||
                                                (
                                                    (op == "l.load") ||
                                                    (
                                                        (op == "v.load") ||
                                                        (
                                                            (op == "v.add") ||
                                                            (
                                                                (op == "v.sub") ||
                                                                (
                                                                    (op == "v.mul") ||
                                                                    (
                                                                        (op == "v.div") ||
                                                                        (
                                                                            (op == "v.sqrt") ||
                                                                            (
                                                                                (op == "v.broadcast") ||
                                                                                (
                                                                                    (op == "v.pack") ||
                                                                                    (
                                                                                        (op == "v.packh") ||
                                                                                        (
                                                                                            (op == "v.extract") ||
                                                                                            (
                                                                                                (op == "l.add") ||
                                                                                                (
                                                                                                    (op == "l.sub") ||
                                                                                                    (
                                                                                                        (op == "l.mul") ||
                                                                                                        ((op == "l.sext") || ((op == "l.zext") || ((op == "l.trunc") || (op == "h.const"))))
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
        } else {
            None
        }
    } else {
        None
    }
}

// local
fn xa_air_r16ds_nostore_range_p(iv: Vec<Val>, lo: i64, hi: i64) -> bool {
    if (lo > hi) {
        true
    } else if (!(al_truthy(&(xa_air_r16ds_pure_or_load_p(al_vec_ref(iv, lo)))))) {
        None
    } else {
        xa_air_r16ds_nostore_range_p(iv, al_wrap((lo + 1)), hi)
    }
}

/// Recursively collect all SSA `var` names referenced anywhere in operand list `as`, descending into
/// composite CFG edge operands (`blk-ref` argument lists and `sw-arm` target refs) so `ext-m` never misses
/// a variable passed to a successor block parameter on `jump`, `br`, or `switch`!
// local
fn xa_air_r16ds_var_args(as_: Val, acc: Val) -> Val {
    if as_.is_none() {
        acc
    } else {
        let a = head(as_);
        let tg = xa_air_v_op_tag(a);
        if al_eq(tg, sym("var")) {
            xa_air_r16ds_var_args(tail(as_), cons(xa_air_v_op_arg1(a), acc))
        } else if al_eq(tg, sym("blk-ref")) {
            xa_air_r16ds_var_args(xa_append_fast(xa_air_v_op_arg2(a), tail(as_)), acc)
        } else if al_eq(tg, sym("sw-arm")) {
            xa_air_r16ds_var_args(cons(nth(2, a), tail(as_)), acc)
        } else {
            xa_air_r16ds_var_args(tail(as_), acc)
        }
    }
}

// local
fn xa_air_r16ds_add_uses(vs: Val, idx: i64, um: Val) -> Val {
    if vs.is_none() {
        um
    } else {
        let v = head(vs);
        let cur = um.get(v);
        xa_air_r16ds_add_uses(tail(vs), idx, map_put(um, v, cons(idx, cur)))
    }
}

// local
fn xa_air_r16ds_add_set(vs: Val, sm: Val) -> Val {
    if vs.is_none() {
        sm
    } else {
        xa_air_r16ds_add_set(tail(vs), map_put(sm, head(vs), true))
    }
}

// local
fn xa_air_r16ds_ext_blk(iv: Vec<Val>, i: i64, n: i64, sm: Val) -> Val {
    if (i >= n) {
        sm
    } else {
        xa_air_r16ds_ext_blk(iv, al_wrap((i + 1)), n, xa_air_r16ds_add_set(xa_air_r16ds_var_args(xa_air_inst_args(al_vec_ref(iv, i)), None), sm))
    }
}

// local
fn xa_air_r16ds_ext_uses(blks: Vec<Val>, k: i64, nb: i64, skip: i64, sm: Val) -> Val {
    if (k >= nb) {
        sm
    } else {
        let blk = al_vec_ref(blks, k);
        let tm = xa_air_blk_term(blk);
        let s1 = if tm.is_none() {
            sm
        } else {
            xa_air_r16ds_add_set(xa_air_r16ds_var_args(xa_air_term_args(tm), None), sm)
        };
        let s2 = if (k == skip) {
            s1
        } else {
            {
                let iv = xa_air_blk_insts(blk);
                xa_air_r16ds_ext_blk(iv, 0, iv.len(), s1)
            }
        };
        xa_air_r16ds_ext_uses(blks, al_wrap((k + 1)), nb, skip, s2)
    }
}

// local
fn xa_air_r16ds_scan_blk(iv: Vec<Val>, i: i64, n: i64, dm: Val, um: Val, nsq: i64, ndv: i64) -> Val {
    if (i >= n) {
        vec![dm, um, nsq, ndv]
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let ds = xa_air_inst_dsts(ins);
        let dm1 = if (pairp(ds) && tail(ds).is_none()) {
            map_put(dm, xa_air_v_dst_name(head(ds)), i)
        } else {
            dm
        };
        let um1 = xa_air_r16ds_add_uses(xa_air_r16ds_var_args(xa_air_inst_args(ins), None), i, um);
        xa_air_r16ds_scan_blk(iv, al_wrap((i + 1)), n, dm1, um1, (if (op == "l.fsqrt") { al_wrap((nsq + 1)) } else { nsq }), (if (op == "l.fdiv") { al_wrap((ndv + 1)) } else { ndv }))
    }
}

// local
fn xa_air_r16ds_f64_dst_nm(ins: Val) -> Val {
    let ds = xa_air_inst_dsts(ins);
    if (pairp(ds) &&
        tail(ds).is_none() &&
        (xa_air_v_dst_type(head(ds)).to_string() == "f64") &&
        xa_air_inst_facts(ins).is_none() &&
        xa_air_inst_attrs(ins).is_none()) {
        xa_air_v_dst_name(head(ds))
    } else {
        None
    }
}

// local
fn xa_air_r16ds_f64_var_nm(opnd: Val, vt: Val) -> Val {
    if (al_eq(xa_air_v_op_tag(opnd), sym("var")) &&
        ((xa_air_v_op_type(opnd, vt)).to_string() == "f64")) {
        xa_air_v_op_arg1(opnd)
    } else {
        None
    }
}

/// Backward intra-block slice `S` in `[lo..j-1]` needed to compute worklist `wl`; returns `nil` if it hits `<= lo`
/// (depends on lane 1 at `lo`), exceeds `24` insts, or hits any non-hoistable instruction.
// local
fn xa_air_r16ds_slice(iv: Vec<Val>, lo: i64, dm: Val, wl: Val, sl: Val, cnt: i64) -> Val {
    if (cnt > 24) {
        None
    } else if wl.is_none() {
        sl
    } else {
        let v = head(wl);
        let d = dm.get(v);
        if d.is_none() {
            xa_air_r16ds_slice(iv, lo, dm, tail(wl), sl, cnt)
        } else if (d < lo) {
            xa_air_r16ds_slice(iv, lo, dm, tail(wl), sl, cnt)
        } else if (d == lo) {
            None
        } else if sl.contains_key(d) {
            xa_air_r16ds_slice(iv, lo, dm, tail(wl), sl, cnt)
        } else if (!(al_truthy(&(xa_air_r16ds_pure_or_load_p(al_vec_ref(iv, d)))))) {
            None
        } else {
            xa_air_r16ds_slice(iv, lo, dm, xa_air_r16ds_var_args(xa_air_inst_args(al_vec_ref(iv, d)), tail(wl)), map_put(sl, d, true), al_wrap((cnt + 1)))
        }
    }
}

/// Return `(idx dst-nm)` if `v` has a single intra-block use (and zero external uses) matching `(l.fmul x v)` or `(l.fmul v x)`.
// local
fn xa_air_r16ds_match_mul(iv: Vec<Val>, v: String, x: String, um: Val, ext_m: Val, vt: Val) -> Val {
    if ext_m.contains_key(v) {
        None
    } else {
        let us = um.get(v);
        if (!(pairp(us) && tail(us).is_none())) {
            None
        } else {
            let k = head(us);
            let ins = al_vec_ref(iv, k);
            let dnm = xa_air_r16ds_f64_dst_nm(ins);
            let as_ = xa_air_inst_args(ins);
            if ((!dnm.is_none()) && (xa_air_inst_op(ins).to_string() == "l.fmul") && (xa_list_len(as_) == 2)) {
                let a0 = xa_air_r16ds_f64_var_nm(nth(0, as_), vt);
                let a1 = xa_air_r16ds_f64_var_nm(nth(1, as_), vt);
                if (((a0 == x) && (a1 == v)) || ((a0 == v) && (a1 == x))) {
                    vec![k, dnm]
                } else {
                    None
                }
            } else {
                None
            }
        }
    }
}

/// Return `(idx dst-nm num-nm)` if `v` has a single intra-block use (and zero external uses) matching `(l.fdiv num v)`.
// local
fn xa_air_r16ds_match_div(iv: Vec<Val>, v: String, um: Val, ext_m: Val, vt: Val) -> Val {
    if ext_m.contains_key(v) {
        None
    } else {
        let us = um.get(v);
        if (!(pairp(us) && tail(us).is_none())) {
            None
        } else {
            let k = head(us);
            let ins = al_vec_ref(iv, k);
            let dnm = xa_air_r16ds_f64_dst_nm(ins);
            let as_ = xa_air_inst_args(ins);
            if ((!dnm.is_none()) && (xa_air_inst_op(ins).to_string() == "l.fdiv") && (xa_list_len(as_) == 2)) {
                let a0 = xa_air_r16ds_f64_var_nm(nth(0, as_), vt);
                let a1 = xa_air_r16ds_f64_var_nm(nth(1, as_), vt);
                if ((!a0.is_none()) && (a1 == v)) {
                    vec![k, dnm, a0]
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
fn xa_air_r16ds_avail_p(v: String, i: i64, dm: Val, sl: Val) -> Val {
    let d = dm.get(v);
    (d.is_none() || ((d < i) || sl.contains_key(d)))
}

// local
fn xa_air_r16ds_const_mem_info(ins: Val) -> Val {
    let op = xa_air_inst_op(ins).to_string();
    let as_ = xa_air_inst_args(ins);
    if (((op == "l.store") || (op == "v.store")) &&
        (xa_list_len(as_) == 4) &&
        xa_air_inst_facts(ins).is_none() &&
        xa_air_inst_attrs(ins).is_none() &&
        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
        al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) &&
        al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(2, as_)))))) {
        let sz = xa_air_r2m_ty_sz(xa_air_v_op_arg1(nth(0, as_)));
        if (sz > 0) {
            vec![sym("st"), xa_air_v_op_arg1(nth(1, as_)), xa_air_v_op_arg1(nth(2, as_)), sz]
        } else {
            None
        }
    } else if (((op == "l.load") || (op == "v.load")) &&
        (xa_list_len(as_) == 3) &&
        xa_air_inst_facts(ins).is_none() &&
        xa_air_inst_attrs(ins).is_none() &&
        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
        al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) &&
        al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(2, as_)))))) {
        let sz = xa_air_r2m_ty_sz(xa_air_v_op_arg1(nth(0, as_)));
        if (sz > 0) {
            vec![sym("ld"), xa_air_v_op_arg1(nth(1, as_)), xa_air_v_op_arg1(nth(2, as_)), sz]
        } else {
            None
        }
    } else {
        None
    }
}

// local
fn xa_air_r16ds_scan_range_stores(iv: Vec<Val>, lo: i64, hi: i64, acc: Val) -> Val {
    if (lo > hi) {
        cons(true, acc)
    } else {
        let ins = al_vec_ref(iv, lo);
        if al_truthy(&(xa_air_r16ds_pure_or_load_p(ins))) {
            xa_air_r16ds_scan_range_stores(iv, al_wrap((lo + 1)), hi, acc)
        } else {
            let mi = xa_air_r16ds_const_mem_info(ins);
            if (pairp(mi) && al_eq(head(mi), sym("st"))) {
                xa_air_r16ds_scan_range_stores(iv, al_wrap((lo + 1)), hi, cons(mi, acc))
            } else {
                cons(None, None)
            }
        }
    }
}

/// Overflow-safe byte-interval disjointness: bounds offsets to `[0, 2^59]` (`<= 576460752303423488`)
/// and sizes to `(0, 64]` so `(fx+ off sz)` can never overflow Stage-0 fixnums (`[-2^60, 2^60-1]`).
// local
fn xa_air_r16ds_ld_disjoint_sts_p(ld_mi: Val, sts: Val) -> Val {
    if sts.is_none() {
        true
    } else {
        let st = head(sts);
        let lb = nth(1, ld_mi);
        let lo = nth(2, ld_mi);
        let ls = nth(3, ld_mi);
        let sb = nth(1, st);
        let so = nth(2, st);
        let ss = nth(3, st);
        if ((lb == sb) &&
            (lo >= 0) &&
            (lo <= 576460752303423488) &&
            (ls > 0) &&
            (ls <= 64) &&
            (so >= 0) &&
            (so <= 576460752303423488) &&
            (ss > 0) &&
            (ss <= 64) &&
            ((al_wrap((lo + ls)) <= so) || (al_wrap((so + ss)) <= lo))) {
            xa_air_r16ds_ld_disjoint_sts_p(ld_mi, tail(sts))
        } else {
            None
        }
    }
}

// local
fn xa_air_r16ds_slice_mem_ok_p(iv: Vec<Val>, ks: Val, sts: Val) -> Val {
    if ks.is_none() {
        true
    } else {
        let ins = al_vec_ref(iv, head(ks));
        let op = xa_air_inst_op(ins).to_string();
        if ((op == "l.load") || (op == "v.load")) {
            let mi = xa_air_r16ds_const_mem_info(ins);
            if (pairp(mi) &&
                al_eq(head(mi), sym("ld")) &&
                al_truthy(&(xa_air_r16ds_ld_disjoint_sts_p(mi, sts)))) {
                xa_air_r16ds_slice_mem_ok_p(iv, tail(ks), sts)
            } else {
                None
            }
        } else {
            xa_air_r16ds_slice_mem_ok_p(iv, tail(ks), sts)
        }
    }
}

// local
fn xa_air_r16ds_uses_in_set_p(us: Val, sl: Val, j: i64) -> bool {
    if us.is_none() {
        true
    } else {
        let u = head(us);
        if ((u == j) || sl.contains_key(u)) {
            xa_air_r16ds_uses_in_set_p(tail(us), sl, j)
        } else {
            None
        }
    }
}

// local
fn xa_air_r16ds_try_sqrt_pair(iv: Vec<Val>, i: i64, j: i64, dm: Val, um: Val, ext_m: Val, vt: Val) -> Val {
    let ins1 = al_vec_ref(iv, i);
    let ins2 = al_vec_ref(iv, j);
    let s1 = xa_air_r16ds_f64_dst_nm(ins1);
    let s2 = xa_air_r16ds_f64_dst_nm(ins2);
    let as1 = xa_air_inst_args(ins1);
    let as2 = xa_air_inst_args(ins2);
    let x1 = if ((!s1.is_none()) && (xa_list_len(as1) == 1)) {
        xa_air_r16ds_f64_var_nm(head(as1), vt)
    } else {
        None
    };
    let x2 = if ((!s2.is_none()) && (xa_list_len(as2) == 1)) {
        xa_air_r16ds_f64_var_nm(head(as2), vt)
    } else {
        None
    };
    let sr = if (x1.is_none() || x2.is_none()) {
        cons(None, None)
    } else {
        xa_air_r16ds_scan_range_stores(iv, al_wrap((i + 1)), al_wrap((j - 1)), None)
    };
    if (!al_truthy(&(head(sr)))) {
        None
    } else {
        let sl = xa_air_r16ds_slice(iv, i, dm, vec![x2], HashMap::new(), 0);
        if (sl.is_none() ||
            (pairp(tail(sr)) && (!(al_truthy(&(xa_air_r16ds_slice_mem_ok_p(iv, map_keys(sl), tail(sr)))))))) {
            None
        } else {
            let m1 = xa_air_r16ds_match_mul(iv, s1, x1, um, ext_m, vt);
            let m2 = (if m1.is_none() { None } else { xa_air_r16ds_match_mul(iv, s2, x2, um, ext_m, vt) });
            let use_mul = if (!m1.is_none()) {
                if (!m2.is_none()) {
                    head(xa_air_r16ds_scan_range_stores(iv, al_wrap((i + 1)), (if (head(m1) > head(m2)) { head(m1) } else { head(m2) }), None))
                } else {
                    None
                }
            } else {
                None
            };
            let d1 = (if al_truthy(&(use_mul)) { nth(1, m1) } else { s1 });
            let d2 = (if al_truthy(&(use_mul)) { nth(1, m2) } else { s2 });
            let dv1 = xa_air_r16ds_match_div(iv, d1, um, ext_m, vt);
            let dv2 = (if dv1.is_none() { None } else { xa_air_r16ds_match_div(iv, d2, um, ext_m, vt) });
            let use_div = if (!dv1.is_none()) {
                if (!dv2.is_none()) {
                    if al_truthy(&(xa_air_r16ds_avail_p(nth(2, dv1), i, dm, HashMap::new()))) {
                        if al_truthy(&(xa_air_r16ds_avail_p(nth(2, dv2), i, dm, sl))) {
                            head(xa_air_r16ds_scan_range_stores(iv, al_wrap((i + 1)), (if (head(dv1) > head(dv2)) { head(dv1) } else { head(dv2) }), None))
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
            vec![
                sym("sqrt"),
                i,
                j,
                sl,
                x1,
                x2,
                s1,
                s2,
                (if al_truthy(&(use_mul)) { m1 } else { None }),
                (if al_truthy(&(use_mul)) { m2 } else { None }),
                (if al_truthy(&(use_div)) { dv1 } else { None }),
                (if al_truthy(&(use_div)) { dv2 } else { None })
            ]
        }
    }
}

// local
fn xa_air_r16ds_find_j(iv: Vec<Val>, i: i64, j: i64, n: i64, dm: Val, um: Val, ext_m: Val, vt: Val) -> Val {
    if (j >= n) {
        None
    } else if ((xa_air_inst_op(al_vec_ref(iv, j))).to_string() == "l.fsqrt") {
        let h = xa_air_r16ds_try_sqrt_pair(iv, i, j, dm, um, ext_m, vt);
        if (!h.is_none()) {
            h
        } else {
            xa_air_r16ds_find_j(iv, i, al_wrap((j + 1)), n, dm, um, ext_m, vt)
        }
    } else {
        xa_air_r16ds_find_j(iv, i, al_wrap((j + 1)), n, dm, um, ext_m, vt)
    }
}

// local
fn xa_air_r16ds_find_pair(iv: Vec<Val>, i: i64, n: i64, dm: Val, um: Val, ext_m: Val, vt: Val) -> Val {
    if (i >= n) {
        None
    } else if ((xa_air_inst_op(al_vec_ref(iv, i))).to_string() == "l.fsqrt") {
        let h = xa_air_r16ds_find_j(iv, i, al_wrap((i + 1)), n, dm, um, ext_m, vt);
        if (!h.is_none()) {
            h
        } else {
            xa_air_r16ds_find_pair(iv, al_wrap((i + 1)), n, dm, um, ext_m, vt)
        }
    } else {
        xa_air_r16ds_find_pair(iv, al_wrap((i + 1)), n, dm, um, ext_m, vt)
    }
}

/// Compute exact moved subset `move-m` backwards from `j-1` down to `i+1`: an instruction `k` in `sl`
/// can be moved (deleted at its original site) iff it has zero external uses AND every intra-block use
/// is either `j` or another instruction ALREADY in `move-m`. Otherwise it is cloned in the hoisted slice
/// and kept in place after `i` so its inputs do not stay live across lane-1's body!
// local
fn xa_air_r16ds_calc_move(iv: Vec<Val>, k: i64, i: i64, j: i64, sl: Val, um: Val, ext_m: Val, move_m: Val) -> Val {
    if (k <= i) {
        move_m
    } else if (!sl.contains_key(k)) {
        xa_air_r16ds_calc_move(iv, al_wrap((k - 1)), i, j, sl, um, ext_m, move_m)
    } else {
        let ds = xa_air_inst_dsts(al_vec_ref(iv, k));
        let dnm = (if (pairp(ds) && tail(ds).is_none()) { xa_air_v_dst_name(head(ds)) } else { "" });
        let mv = if (!(dnm == "")) {
            if (!ext_m.contains_key(dnm)) {
                xa_air_r16ds_uses_in_set_p(um.get(dnm), move_m, j)
            } else {
                None
            }
        } else {
            None
        };
        xa_air_r16ds_calc_move(iv, al_wrap((k - 1)), i, j, sl, um, ext_m, (if al_truthy(&(mv)) { map_put(move_m, k, true) } else { move_m }))
    }
}

// local
fn xa_air_r16ds_emit_slice(iv: Vec<Val>, k: i64, j: i64, sl: Val, move_m: Val, vt: Val, taken: Val, csub: Val, acc: Val) -> Val {
    if (k >= j) {
        vec![acc, csub, taken]
    } else if (!sl.contains_key(k)) {
        xa_air_r16ds_emit_slice(iv, al_wrap((k + 1)), j, sl, move_m, vt, taken, csub, acc)
    } else {
        let ins0 = al_vec_ref(iv, k);
        let ds = xa_air_inst_dsts(ins0);
        let d0 = (if (pairp(ds) && tail(ds).is_none()) { head(ds) } else { None });
        let dnm = (if d0.is_none() { "" } else { xa_air_v_dst_name(d0) });
        let dty = (if d0.is_none() { None } else { xa_air_v_dst_type(d0) });
        let as1 = if (csub.len() == 0) {
            xa_air_inst_args(ins0)
        } else {
            xa_air_opt_subst_ops(xa_air_inst_args(ins0), csub, None)
        };
        if move_m.contains_key(k) {
            let ins1 = xa_air_mk_inst(ds, xa_air_inst_op(ins0), as1, None, None, None);
            xa_air_r16ds_emit_slice(iv, al_wrap((k + 1)), j, sl, move_m, vt, taken, csub, cons(ins1, acc))
        } else {
            let cnm = xa_air_opt_loop_fresh_blk("_r16c_", "", k, vt, taken);
            let ins1 = xa_air_mk_inst(vec![vec![cnm, dty]], xa_air_inst_op(ins0), as1, None, None, None);
            xa_air_r16ds_emit_slice(iv, al_wrap((k + 1)), j, sl, move_m, vt, map_put(taken, cnm, true), map_put(csub, dnm, vec![sym("var"), cnm]), cons(ins1, acc))
        }
    }
}

// local
fn xa_air_r16ds_copy_rest(iv: Vec<Val>, k: i64, n: i64, skip_m: Val, acc: Val) -> Val {
    if (k >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        xa_air_r16ds_copy_rest(iv, al_wrap((k + 1)), n, skip_m, (if skip_m.contains_key(k) { acc } else { cons(al_vec_ref(iv, k), acc) }))
    }
}

// local
fn xa_air_r16ds_copy_pre(iv: Vec<Val>, k: i64, hi: i64, acc: Val) -> Val {
    if (k >= hi) {
        acc
    } else {
        xa_air_r16ds_copy_pre(iv, al_wrap((k + 1)), hi, cons(al_vec_ref(iv, k), acc))
    }
}

// local
fn xa_air_r16ds_subst_nm(nm: String, csub: Val) -> Val {
    let v = csub.get(nm);
    if v.is_none() {
        nm
    } else {
        xa_air_v_op_arg1(v)
    }
}

// local
fn xa_air_r16ds_apply(iv: Vec<Val>, hit: Val, um: Val, ext_m: Val, vt: Val, taken: Val) -> Val {
    let i = nth(1, hit);
    let j = nth(2, hit);
    let sl = nth(3, hit);
    let x1 = nth(4, hit);
    let x20 = nth(5, hit);
    let s1 = nth(6, hit);
    let s2 = nth(7, hit);
    let m1 = nth(8, hit);
    let m2 = nth(9, hit);
    let dv1 = nth(10, hit);
    let dv2 = nth(11, hit);
    let vty = vec![sym("vec"), "f64", 2];
    let move_m = xa_air_r16ds_calc_move(iv, al_wrap((j - 1)), i, j, sl, um, ext_m, HashMap::new());
    let sr = xa_air_r16ds_emit_slice(iv, al_wrap((i + 1)), j, sl, move_m, vt, taken, HashMap::new(), xa_air_r16ds_copy_pre(iv, 0, i, None));
    let pre = nth(0, sr);
    let csub = nth(1, sr);
    let t0 = nth(2, sr);
    let x2 = xa_air_r16ds_subst_nm(x20, csub);
    let vx = xa_air_opt_loop_fresh_blk("_r16px_", "", i, vt, t0);
    let t1 = map_put(t0, vx, true);
    let vs = xa_air_opt_loop_fresh_blk("_r16sq_", "", i, vt, t1);
    let t2 = map_put(t1, vs, true);
    let i_pk = xa_air_mk_inst(
        vec![vec![vx, vty]],
        "v.pack",
        vec![vec![sym("imm-type"), vty], vec![sym("var"), x1], vec![sym("var"), x2]],
        None,
        None,
        None
    );
    let i_sq = xa_air_mk_inst(vec![vec![vs, vty]], "v.sqrt", vec![vec![sym("var"), vx]], None, None, None);
    let a0 = cons(i_sq, cons(i_pk, pre));
    let sk0 = map_put(map_put(move_m, i, true), j, true);
    let mr = if m1.is_none() {
        vec![vs, a0, sk0, t2]
    } else {
        {
            let vp = xa_air_opt_loop_fresh_blk("_r16mp_", "", i, vt, t2);
            let t3 = map_put(t2, vp, true);
            let i_mp = xa_air_mk_inst(
                vec![vec![vp, vty]],
                "v.mul",
                vec![vec![sym("var"), vx], vec![sym("var"), vs]],
                None,
                None,
                None
            );
            vec![vp, cons(i_mp, a0), map_put(map_put(sk0, head(m1), true), head(m2), true), t3]
        }
    };
    let vcur = nth(0, mr);
    let a1 = nth(1, mr);
    let sk1 = nth(2, mr);
    let t4 = nth(3, mr);
    let dr = if dv1.is_none() {
        {
            let o1 = (if m1.is_none() { s1 } else { nth(1, m1) });
            let o2 = (if m1.is_none() { s2 } else { nth(1, m2) });
            vec![vcur, o1, o2, a1, sk1, t4]
        }
    } else {
        {
            let n1 = nth(2, dv1);
            let n2 = xa_air_r16ds_subst_nm(nth(2, dv2), csub);
            let vn = xa_air_opt_loop_fresh_blk("_r16dn_", "", i, vt, t4);
            let t5 = map_put(t4, vn, true);
            let vm = xa_air_opt_loop_fresh_blk("_r16dv_", "", i, vt, t5);
            let t6 = map_put(t5, vm, true);
            let i_n = if (n1 == n2) {
                xa_air_mk_inst(
                    vec![vec![vn, vty]],
                    "v.broadcast",
                    vec![vec![sym("imm-type"), vty], vec![sym("var"), n1]],
                    None,
                    None,
                    None
                )
            } else {
                xa_air_mk_inst(
                    vec![vec![vn, vty]],
                    "v.pack",
                    vec![vec![sym("imm-type"), vty], vec![sym("var"), n1], vec![sym("var"), n2]],
                    None,
                    None,
                    None
                )
            };
            let i_dv = xa_air_mk_inst(
                vec![vec![vm, vty]],
                "v.div",
                vec![vec![sym("var"), vn], vec![sym("var"), vcur]],
                None,
                None,
                None
            );
            vec![
                vm,
                nth(1, dv1),
                nth(1, dv2),
                cons(i_dv, cons(i_n, a1)),
                map_put(map_put(sk1, head(dv1), true), head(dv2), true),
                t6
            ]
        }
    };
    let vf = nth(0, dr);
    let o1 = nth(1, dr);
    let o2 = nth(2, dr);
    let a2 = nth(3, dr);
    let sk2 = nth(4, dr);
    let t7 = nth(5, dr);
    let i_e0 = xa_air_mk_inst(
        vec![vec![o1, "f64"]],
        "v.extract",
        vec![vec![sym("imm-type"), "f64"], vec![sym("var"), vf], vec![sym("imm-i"), 0]],
        None,
        None,
        None
    );
    let i_e1 = xa_air_mk_inst(
        vec![vec![o2, "f64"]],
        "v.extract",
        vec![vec![sym("imm-type"), "f64"], vec![sym("var"), vf], vec![sym("imm-i"), 1]],
        None,
        None,
        None
    );
    cons(xa_air_r16ds_copy_rest(iv, al_wrap((i + 1)), iv.len(), sk2, cons(i_e1, cons(i_e0, a2))), t7)
}

// local
fn xa_air_r16ds_blk_rounds(iv: Vec<Val>, ext_m: Val, vt: Val, taken: Val, rem: i64, chg: Val) -> Val {
    if (rem <= 0) {
        vec![iv, taken, chg]
    } else {
        let sc = xa_air_r16ds_scan_blk(iv, 0, iv.len(), HashMap::new(), HashMap::new(), 0, 0);
        let hit = if (nth(2, sc) >= 2) {
            xa_air_r16ds_find_pair(iv, 0, iv.len(), nth(0, sc), nth(1, sc), ext_m, vt)
        } else {
            None
        };
        if hit.is_none() {
            vec![iv, taken, chg]
        } else {
            let r = xa_air_r16ds_apply(iv, hit, nth(1, sc), ext_m, vt, taken);
            xa_air_r16ds_blk_rounds(head(r), ext_m, vt, tail(r), al_wrap((rem - 1)), true)
        }
    }
}

/// Phase 2 of R16-3: Critical-Path FP Divider/Sqrt Grouping (`xa-air-r16ds-group-vsqrt`).
///   When a basic block contains multiple independent `(v.sqrt -> [v.mul] -> [v.div])` chains separated by
///   intervening non-aliasing FP work (e.g. velocity updates between unrolled body pairs), hoists each
///   subsequent chain (plus its minimal pure/load dependency slice, cloning any slice value also used
///   after the chain) right after the previous chain's `v.div`/`v.sqrt` while keeping `v.extract`s in place.
///   This packs all independent `sqrtpd`/`divpd` ops inside the CPU's FP register-file window so they
///   overlap back-to-back on the non-pipelined FP divider instead of serializing across 100+ intervening ops!
// local
fn xa_air_r16ds_find_vsqrt(iv: Vec<Val>, i: i64, n: i64) -> i64 {
    if (i >= n) {
        -1
    } else if ((xa_air_inst_op(al_vec_ref(iv, i))).to_string() == "v.sqrt") {
        i
    } else {
        xa_air_r16ds_find_vsqrt(iv, al_wrap((i + 1)), n)
    }
}

/// Match a strictly dataflow-linked `(vec f64 2)` chain starting at `v.sqrt` index `k`:
///   `k`: `sq = (v.sqrt vx)` -> optional `mp`: `p = (v.mul vx sq | sq vx)` -> optional `dn`+`dv`:
///   `n = (v.broadcast|v.pack ...)`, `d = (v.div n dcur)` (or `dv` directly without `dn`).
///   Never includes `dn` unless a matching `dv` consumes `dn`, and validates exact SSA linkage + types!
// local
fn xa_air_r16ds_v2f64_dst(ins: Val) -> Val {
    let ds = xa_air_inst_dsts(ins);
    if (pairp(ds) &&
        tail(ds).is_none() &&
        xa_air_inst_facts(ins).is_none() &&
        xa_air_inst_attrs(ins).is_none() &&
        al_truthy(&(xa_air_type_eq_p(xa_air_v_dst_type(head(ds)), vec![sym("vec"), "f64", 2])))) {
        xa_air_v_dst_name(head(ds))
    } else {
        None
    }
}

// local
fn xa_air_r16ds_vchain(iv: Vec<Val>, k: i64, n: i64, um: Val, ext_m: Val) -> Val {
    let i0 = al_vec_ref(iv, k);
    let sq = xa_air_r16ds_v2f64_dst(i0);
    let a0 = xa_air_inst_args(i0);
    let vx = if ((!sq.is_none()) && (xa_list_len(a0) == 1) && al_eq(xa_air_v_op_tag(head(a0)), sym("var"))) {
        xa_air_v_op_arg1(head(a0))
    } else {
        None
    };
    if vx.is_none() {
        None
    } else {
        let k1 = al_wrap((k + 1));
        let mp = if ((k1 < n) && al_truthy(&(xa_air_r16ds_one_use_p(sq, um, ext_m)))) {
            {
                let i1 = al_vec_ref(iv, k1);
                let m1 = xa_air_r16ds_v2f64_dst(i1);
                let a1 = xa_air_inst_args(i1);
                if ((!m1.is_none()) &&
                    (xa_air_inst_op(i1).to_string() == "v.mul") &&
                    (xa_list_len(a1) == 2) &&
                    al_eq(xa_air_v_op_tag(nth(0, a1)), sym("var")) &&
                    al_eq(xa_air_v_op_tag(nth(1, a1)), sym("var")) &&
                    (((xa_air_v_op_arg1(nth(0, a1)) == vx) && (xa_air_v_op_arg1(nth(1, a1)) == sq)) ||
                        ((xa_air_v_op_arg1(nth(0, a1)) == sq) && (xa_air_v_op_arg1(nth(1, a1)) == vx)))) {
                    k1
                } else {
                    -1
                }
            }
        } else {
            -1
        };
        let dcur = (if (mp >= 0) { xa_air_r16ds_v2f64_dst(al_vec_ref(iv, mp)) } else { sq });
        let k2 = (if (mp >= 0) { al_wrap((mp + 1)) } else { k1 });
        let cand_dn = if ((k2 < n) && al_truthy(&(xa_air_r16ds_one_use_p(dcur, um, ext_m)))) {
            {
                let i2 = al_vec_ref(iv, k2);
                let op2 = xa_air_inst_op(i2).to_string();
                let dn2 = xa_air_r16ds_v2f64_dst(i2);
                if ((!dn2.is_none()) &&
                    ((op2 == "v.broadcast") || (op2 == "v.pack")) &&
                    al_truthy(&(xa_air_r16ds_one_use_p(dn2, um, ext_m)))) {
                    k2
                } else {
                    -1
                }
            }
        } else {
            -1
        };
        let k3 = (if (cand_dn >= 0) { al_wrap((cand_dn + 1)) } else { k2 });
        let dv = if ((k3 < n) && al_truthy(&(xa_air_r16ds_one_use_p(dcur, um, ext_m)))) {
            {
                let i3 = al_vec_ref(iv, k3);
                let d3 = xa_air_r16ds_v2f64_dst(i3);
                let a3 = xa_air_inst_args(i3);
                if ((!d3.is_none()) &&
                    (xa_air_inst_op(i3).to_string() == "v.div") &&
                    (xa_list_len(a3) == 2) &&
                    al_eq(xa_air_v_op_tag(nth(0, a3)), sym("var")) &&
                    al_eq(xa_air_v_op_tag(nth(1, a3)), sym("var")) &&
                    (xa_air_v_op_arg1(nth(1, a3)) == dcur) &&
                    ((cand_dn < 0) ||
                        (xa_air_v_op_arg1(nth(0, a3)) == xa_air_r16ds_v2f64_dst(al_vec_ref(iv, cand_dn))))) {
                    k3
                } else {
                    -1
                }
            }
        } else {
            -1
        };
        let dn = (if (dv >= 0) { cand_dn } else { -1 });
        let end_i = (if (dv >= 0) { dv } else { (if (mp >= 0) { mp } else { k }) });
        vec![k, mp, dn, dv, end_i]
    }
}

// local
fn xa_air_r16ds_filter_not_in(vs: Val, skip_m: Val, acc: Val) -> Val {
    if vs.is_none() {
        acc
    } else {
        xa_air_r16ds_filter_not_in(tail(vs), skip_m, (if skip_m.contains_key(head(vs)) { acc } else { cons(head(vs), acc) }))
    }
}

/// Collect EVERY external (non-chain-defined) var operand of every instruction in `ch` (defense in depth!).
// local
fn xa_air_r16ds_chain_roots(iv: Vec<Val>, ch: Val) -> Val {
    let k = nth(0, ch);
    let mp = nth(1, ch);
    let dn = nth(2, ch);
    let dv = nth(3, ch);
    let ch_defs = {
        let m0 = map_put(HashMap::new(), xa_air_v_dst_name(head(xa_air_inst_dsts(al_vec_ref(iv, k)))), true);
        let m1 = if (mp >= 0) {
            map_put(m0, xa_air_v_dst_name(head(xa_air_inst_dsts(al_vec_ref(iv, mp)))), true)
        } else {
            m0
        };
        if (dn >= 0) {
            map_put(m1, xa_air_v_dst_name(head(xa_air_inst_dsts(al_vec_ref(iv, dn)))), true)
        } else {
            m1
        }
    };
    let r0 = xa_air_r16ds_var_args(xa_air_inst_args(al_vec_ref(iv, k)), None);
    let r1 = (if (mp >= 0) { xa_air_r16ds_var_args(xa_air_inst_args(al_vec_ref(iv, mp)), r0) } else { r0 });
    let r2 = (if (dn >= 0) { xa_air_r16ds_var_args(xa_air_inst_args(al_vec_ref(iv, dn)), r1) } else { r1 });
    let r3 = (if (dv >= 0) { xa_air_r16ds_var_args(xa_air_inst_args(al_vec_ref(iv, dv)), r2) } else { r2 });
    xa_air_r16ds_filter_not_in(r3, ch_defs, None)
}

/// Slice backward from `wl` within `[ins-pos .. k-1]`; rejects if any dep hits `>= k`, exceeds 32 insts, or is non-hoistable.
// local
fn xa_air_r16ds_gslice(iv: Vec<Val>, ins_pos: i64, k: i64, dm: Val, wl: Val, sl: Val, cnt: i64) -> Val {
    if (cnt > 32) {
        None
    } else if wl.is_none() {
        sl
    } else {
        let v = head(wl);
        let d = dm.get(v);
        if (d.is_none() || (d < ins_pos)) {
            xa_air_r16ds_gslice(iv, ins_pos, k, dm, tail(wl), sl, cnt)
        } else if (d >= k) {
            None
        } else if sl.contains_key(d) {
            xa_air_r16ds_gslice(iv, ins_pos, k, dm, tail(wl), sl, cnt)
        } else if (!(al_truthy(&(xa_air_r16ds_pure_or_load_p(al_vec_ref(iv, d)))))) {
            None
        } else {
            xa_air_r16ds_gslice(iv, ins_pos, k, dm, xa_air_r16ds_var_args(xa_air_inst_args(al_vec_ref(iv, d)), tail(wl)), map_put(sl, d, true), al_wrap((cnt + 1)))
        }
    }
}

// local
fn xa_air_r16ds_ch_map(ch: Val, m: Val) -> Val {
    let m0 = map_put(m, nth(0, ch), true);
    let m1 = (if (nth(1, ch) >= 0) { map_put(m0, nth(1, ch), true) } else { m0 });
    let m2 = (if (nth(2, ch) >= 0) { map_put(m1, nth(2, ch), true) } else { m1 });
    if (nth(3, ch) >= 0) {
        map_put(m2, nth(3, ch), true)
    } else {
        m2
    }
}

// local
fn xa_air_r16ds_uses_in_map_p(us: Val, mp: Val) -> bool {
    if us.is_none() {
        true
    } else if mp.contains_key(head(us)) {
        xa_air_r16ds_uses_in_map_p(tail(us), mp)
    } else {
        None
    }
}

// local
fn xa_air_r16ds_gcalc_move(iv: Vec<Val>, p: i64, ins_pos: i64, sl: Val, ch_m: Val, um: Val, ext_m: Val, move_m: Val) -> Val {
    if (p < ins_pos) {
        move_m
    } else if (!sl.contains_key(p)) {
        xa_air_r16ds_gcalc_move(iv, al_wrap((p - 1)), ins_pos, sl, ch_m, um, ext_m, move_m)
    } else {
        let ds = xa_air_inst_dsts(al_vec_ref(iv, p));
        let dnm = (if (pairp(ds) && tail(ds).is_none()) { xa_air_v_dst_name(head(ds)) } else { "" });
        let mv = if (!(dnm == "")) {
            if (!ext_m.contains_key(dnm)) {
                xa_air_r16ds_uses_in_map_p(um.get(dnm), xa_air_r16ds_union_m(move_m, ch_m))
            } else {
                None
            }
        } else {
            None
        };
        xa_air_r16ds_gcalc_move(iv, al_wrap((p - 1)), ins_pos, sl, ch_m, um, ext_m, (if al_truthy(&(mv)) { map_put(move_m, p, true) } else { move_m }))
    }
}

// local
fn xa_air_r16ds_union_m(a: Val, b: Val) -> Val {
    xa_air_r16ds_add_set(map_keys(a), b)
}

// local
fn xa_air_r16ds_emit_chain_is(iv: Vec<Val>, p: i64, hi: i64, ch_m: Val, csub: Val, acc: Val) -> Val {
    if (p > hi) {
        acc
    } else if (!ch_m.contains_key(p)) {
        xa_air_r16ds_emit_chain_is(iv, al_wrap((p + 1)), hi, ch_m, csub, acc)
    } else {
        let ins0 = al_vec_ref(iv, p);
        let as1 = if (csub.len() == 0) {
            xa_air_inst_args(ins0)
        } else {
            xa_air_opt_subst_ops(xa_air_inst_args(ins0), csub, None)
        };
        let ins1 = xa_air_mk_inst(
            xa_air_inst_dsts(ins0),
            xa_air_inst_op(ins0),
            as1,
            xa_air_inst_facts(ins0),
            xa_air_inst_src(ins0),
            xa_air_inst_attrs(ins0)
        );
        xa_air_r16ds_emit_chain_is(iv, al_wrap((p + 1)), hi, ch_m, csub, cons(ins1, acc))
    }
}

/// Phase 3 of R16-3: Pack paired 3D Euclidean norm-squared trees feeding `(= (vx (v f64 2)) (v.pack (type (v f64 2)) d2_1 d2_2))`:
///   When each `d2_k` is `l.fadd (v.extract vxy2_k 0) (l.fadd (v.extract vxy2_k 1) (l.fmul dz_k dz_k))` with all
///   five scalar intermediates dead outside `d2_k`, collapses the 11 scalar/extract/pack ops into 6 IEEE-754
///   bit-exact `(vec f64 2)` ops: `v.pack vxy2_1 vxy2_2`, `v.packh vxy2_1 vxy2_2`, `v.pack dz_1 dz_2`,
///   `v.mul vz vz`, `v.add vy2 vz2`, `v.add vx2 vsy`!
// local
fn xa_air_r16ds_one_use_p(nm: String, um: Val, ext_m: Val) -> bool {
    if (!ext_m.contains_key(nm)) {
        {
            let us = um.get(nm);
            (pairp(us) && tail(us).is_none())
        }
    } else {
        None
    }
}

/// Resolve SSA var type from current block `iv`/`dm` first (covers freshly cloned `_r16c_*` vars), then `vt`!
// local
fn xa_air_r16ds_var_ty(iv: Vec<Val>, opnd: Val, dm: Val, vt: Val) -> Val {
    if (!(al_eq(xa_air_v_op_tag(opnd), sym("var")))) {
        None
    } else {
        let nm = xa_air_v_op_arg1(opnd);
        let k = dm.get(nm);
        if k.is_none() {
            xa_air_v_op_type(opnd, vt)
        } else {
            let ds = xa_air_inst_dsts(al_vec_ref(iv, k));
            if (pairp(ds) && tail(ds).is_none()) {
                xa_air_v_dst_type(head(ds))
            } else {
                None
            }
        }
    }
}

/// Strictly typed matchers for Phase 3 (`xa-air-r16ds-pack-d2`): require exact `f64` scalar types and `(vec f64 2)` vector types!
// local
fn xa_air_r16ds_match_ext(iv: Vec<Val>, nm: String, lane: i64, dm: Val, um: Val, ext_m: Val, vt: Val) -> Val {
    if (!(al_truthy(&(xa_air_r16ds_one_use_p(nm, um, ext_m))))) {
        None
    } else {
        let k = dm.get(nm);
        if k.is_none() {
            None
        } else {
            let ins = al_vec_ref(iv, k);
            let as_ = xa_air_inst_args(ins);
            let dnm = xa_air_r16ds_f64_dst_nm(ins);
            if ((!dnm.is_none()) &&
                (xa_air_inst_op(ins).to_string() == "v.extract") &&
                (xa_list_len(as_) == 3) &&
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
                ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "f64") &&
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
                al_truthy(&(xa_air_type_eq_p(xa_air_r16ds_var_ty(iv, nth(1, as_), dm, vt), vec![sym("vec"), "f64", 2]))) &&
                al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) &&
                (xa_air_v_op_arg1(nth(2, as_)) == lane)) {
                cons(k, xa_air_v_op_arg1(nth(1, as_)))
            } else {
                None
            }
        }
    }
}

// local
fn xa_air_r16ds_match_sq(iv: Vec<Val>, nm: String, dm: Val, um: Val, ext_m: Val, vt: Val) -> Val {
    if (!(al_truthy(&(xa_air_r16ds_one_use_p(nm, um, ext_m))))) {
        None
    } else {
        let k = dm.get(nm);
        if k.is_none() {
            None
        } else {
            let ins = al_vec_ref(iv, k);
            let as_ = xa_air_inst_args(ins);
            let dnm = xa_air_r16ds_f64_dst_nm(ins);
            if ((!dnm.is_none()) &&
                (xa_air_inst_op(ins).to_string() == "l.fmul") &&
                (xa_list_len(as_) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
                ((xa_air_r16ds_var_ty(iv, nth(0, as_), dm, vt)).to_string() == "f64") &&
                (xa_air_v_op_arg1(nth(0, as_)) == xa_air_v_op_arg1(nth(1, as_)))) {
                cons(k, xa_air_v_op_arg1(nth(0, as_)))
            } else {
                None
            }
        }
    }
}

/// Match `d2:f64 = l.fadd(v.extract(vxy2:(vec f64 2), 0), l.fadd(v.extract(vxy2, 1), l.fmul(dz:f64, dz)))`.
// local
fn xa_air_r16ds_match_d2(iv: Vec<Val>, nm: String, dm: Val, um: Val, ext_m: Val, vt: Val) -> Val {
    if (!(al_truthy(&(xa_air_r16ds_one_use_p(nm, um, ext_m))))) {
        None
    } else {
        let kd = dm.get(nm);
        if kd.is_none() {
            None
        } else {
            let ins = al_vec_ref(iv, kd);
            let as_ = xa_air_inst_args(ins);
            let dnm = xa_air_r16ds_f64_dst_nm(ins);
            if (!((!dnm.is_none()) &&
                (xa_air_inst_op(ins).to_string() == "l.fadd") &&
                (xa_list_len(as_) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")))) {
                None
            } else {
                let e0 = xa_air_r16ds_match_ext(iv, xa_air_v_op_arg1(nth(0, as_)), 0, dm, um, ext_m, vt);
                let snm = xa_air_v_op_arg1(nth(1, as_));
                let ks = if ((!e0.is_none()) && al_truthy(&(xa_air_r16ds_one_use_p(snm, um, ext_m)))) {
                    dm.get(snm)
                } else {
                    None
                };
                if ks.is_none() {
                    None
                } else {
                    let sins = al_vec_ref(iv, ks);
                    let sas = xa_air_inst_args(sins);
                    let sdnm = xa_air_r16ds_f64_dst_nm(sins);
                    if (!((!sdnm.is_none()) &&
                        (xa_air_inst_op(sins).to_string() == "l.fadd") &&
                        (xa_list_len(sas) == 2) &&
                        al_eq(xa_air_v_op_tag(nth(0, sas)), sym("var")) &&
                        al_eq(xa_air_v_op_tag(nth(1, sas)), sym("var")))) {
                        None
                    } else {
                        let e1 = xa_air_r16ds_match_ext(iv, xa_air_v_op_arg1(nth(0, sas)), 1, dm, um, ext_m, vt);
                        let sq = xa_air_r16ds_match_sq(iv, xa_air_v_op_arg1(nth(1, sas)), dm, um, ext_m, vt);
                        if ((!e1.is_none()) && (!sq.is_none()) && (tail(e0) == tail(e1))) {
                            vec![tail(e0), tail(sq), vec![kd, ks, head(e0), head(e1), head(sq)]]
                        } else {
                            None
                        }
                    }
                }
            }
        }
    }
}

// local
fn xa_air_r16ds_pack_d2_scan(iv: Vec<Val>, i: i64, n: i64, dm: Val, um: Val, ext_m: Val, vt: Val, taken: Val, del_m: Val, rep_m: Val, chg: Val) -> Val {
    if (i >= n) {
        vec![del_m, rep_m, taken, chg]
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let ds = xa_air_inst_dsts(ins);
        let v2ty = vec![sym("vec"), "f64", 2];
        if ((op == "v.pack") &&
            (xa_list_len(as_) == 3) &&
            pairp(ds) &&
            tail(ds).is_none() &&
            xa_air_inst_facts(ins).is_none() &&
            xa_air_inst_attrs(ins).is_none() &&
            al_truthy(&(xa_air_type_eq_p(xa_air_v_dst_type(head(ds)), v2ty))) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
            al_truthy(&(xa_air_type_eq_p(xa_air_v_op_arg1(nth(0, as_)), v2ty))) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")) &&
            (!(xa_air_v_op_arg1(nth(1, as_)) == xa_air_v_op_arg1(nth(2, as_))))) {
            let m1 = xa_air_r16ds_match_d2(iv, xa_air_v_op_arg1(nth(1, as_)), dm, um, ext_m, vt);
            let m2 = if m1.is_none() {
                None
            } else {
                xa_air_r16ds_match_d2(iv, xa_air_v_op_arg1(nth(2, as_)), dm, um, ext_m, vt)
            };
            if (m1.is_none() || m2.is_none()) {
                xa_air_r16ds_pack_d2_scan(iv, al_wrap((i + 1)), n, dm, um, ext_m, vt, taken, del_m, rep_m, chg)
            } else {
                let vx2 = xa_air_opt_loop_fresh_blk("_r16x2_", "", i, vt, taken);
                let t1 = map_put(taken, vx2, true);
                let vy2 = xa_air_opt_loop_fresh_blk("_r16y2_", "", i, vt, t1);
                let t2 = map_put(t1, vy2, true);
                let vz = xa_air_opt_loop_fresh_blk("_r16z_", "", i, vt, t2);
                let t3 = map_put(t2, vz, true);
                let vz2 = xa_air_opt_loop_fresh_blk("_r16z2_", "", i, vt, t3);
                let t4 = map_put(t3, vz2, true);
                let vsy = xa_air_opt_loop_fresh_blk("_r16sy_", "", i, vt, t4);
                let t5 = map_put(t4, vsy, true);
                let is6 = vec![
                    xa_air_mk_inst(
                        vec![vec![vx2, v2ty]],
                        "v.pack",
                        vec![vec![sym("imm-type"), v2ty], vec![sym("var"), nth(0, m1)], vec![sym("var"), nth(0, m2)]],
                        None,
                        None,
                        None
                    ),
                    xa_air_mk_inst(
                        vec![vec![vy2, v2ty]],
                        "v.packh",
                        vec![vec![sym("imm-type"), v2ty], vec![sym("var"), nth(0, m1)], vec![sym("var"), nth(0, m2)]],
                        None,
                        None,
                        None
                    ),
                    xa_air_mk_inst(
                        vec![vec![vz, v2ty]],
                        "v.pack",
                        vec![vec![sym("imm-type"), v2ty], vec![sym("var"), nth(1, m1)], vec![sym("var"), nth(1, m2)]],
                        None,
                        None,
                        None
                    ),
                    xa_air_mk_inst(
                        vec![vec![vz2, v2ty]],
                        "v.mul",
                        vec![vec![sym("var"), vz], vec![sym("var"), vz]],
                        None,
                        None,
                        None
                    ),
                    xa_air_mk_inst(
                        vec![vec![vsy, v2ty]],
                        "v.add",
                        vec![vec![sym("var"), vy2], vec![sym("var"), vz2]],
                        None,
                        None,
                        None
                    ),
                    xa_air_mk_inst(ds, "v.add", vec![vec![sym("var"), vx2], vec![sym("var"), vsy]], None, None, None)
                ];
                let dm1 = xa_air_r16ds_add_set(nth(2, m1), xa_air_r16ds_add_set(nth(2, m2), del_m));
                xa_air_r16ds_pack_d2_scan(iv, al_wrap((i + 1)), n, dm, um, ext_m, vt, t5, dm1, map_put(rep_m, i, is6), true)
            }
        } else {
            xa_air_r16ds_pack_d2_scan(iv, al_wrap((i + 1)), n, dm, um, ext_m, vt, taken, del_m, rep_m, chg)
        }
    }
}

// local
fn xa_air_r16ds_pack_d2_emit(iv: Vec<Val>, i: i64, n: i64, del_m: Val, rep_m: Val, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else if del_m.contains_key(i) {
        xa_air_r16ds_pack_d2_emit(iv, al_wrap((i + 1)), n, del_m, rep_m, acc)
    } else if rep_m.contains_key(i) {
        xa_air_r16ds_pack_d2_emit(iv, al_wrap((i + 1)), n, del_m, rep_m, xa_append_fast(reverse(rep_m.get(i)), acc))
    } else {
        xa_air_r16ds_pack_d2_emit(iv, al_wrap((i + 1)), n, del_m, rep_m, cons(al_vec_ref(iv, i), acc))
    }
}

// local
fn xa_air_r16ds_pack_d2(iv: Vec<Val>, ext_m: Val, vt: Val, taken: Val) -> Val {
    let n = iv.len();
    let sc = xa_air_r16ds_scan_blk(iv, 0, n, HashMap::new(), HashMap::new(), 0, 0);
    let r = xa_air_r16ds_pack_d2_scan(iv, 0, n, nth(0, sc), nth(1, sc), ext_m, vt, taken, HashMap::new(), HashMap::new(), None);
    if (!(al_truthy(&(nth(3, r))))) {
        vec![iv, taken, None]
    } else {
        vec![xa_air_r16ds_pack_d2_emit(iv, 0, n, nth(0, r), nth(1, r), None), nth(2, r), true]
    }
}

// local
fn xa_air_r16ds_group_loop(iv: Vec<Val>, ins_pos: i64, ext_m: Val, vt: Val, taken: Val, rem: i64, chg: Val) -> Val {
    let n = iv.len();
    if ((rem <= 0) || (ins_pos >= n)) {
        vec![iv, taken, chg, ins_pos]
    } else {
        let k = xa_air_r16ds_find_vsqrt(iv, ins_pos, n);
        if (k < 0) {
            vec![iv, taken, chg, ins_pos]
        } else {
            let sc = xa_air_r16ds_scan_blk(iv, 0, n, HashMap::new(), HashMap::new(), 0, 0);
            let dm = nth(0, sc);
            let um = nth(1, sc);
            let ch = xa_air_r16ds_vchain(iv, k, n, um, ext_m);
            if ch.is_none() {
                vec![iv, taken, chg, ins_pos]
            } else {
                let end_i = nth(4, ch);
                let sr = xa_air_r16ds_scan_range_stores(iv, ins_pos, end_i, None);
                if (!al_truthy(&(head(sr)))) {
                    vec![iv, taken, chg, ins_pos]
                } else {
                    let sl = xa_air_r16ds_gslice(iv, ins_pos, k, dm, xa_air_r16ds_chain_roots(iv, ch), HashMap::new(), 0);
                    if (sl.is_none() ||
                        (pairp(tail(sr)) && (!(al_truthy(&(xa_air_r16ds_slice_mem_ok_p(iv, map_keys(sl), tail(sr)))))))) {
                        vec![iv, taken, chg, ins_pos]
                    } else {
                        let ch_m = xa_air_r16ds_ch_map(ch, HashMap::new());
                        let move_m = xa_air_r16ds_gcalc_move(iv, al_wrap((k - 1)), ins_pos, sl, ch_m, um, ext_m, HashMap::new());
                        let er = xa_air_r16ds_emit_slice(iv, ins_pos, k, sl, move_m, vt, taken, HashMap::new(), xa_air_r16ds_copy_pre(iv, 0, ins_pos, None));
                        let a1 = xa_air_r16ds_emit_chain_is(iv, k, end_i, ch_m, nth(1, er), nth(0, er));
                        let new_pos = xa_list_len(a1);
                        let skip_m = xa_air_r16ds_union_m(move_m, ch_m);
                        let niv = xa_air_r16ds_copy_rest(iv, ins_pos, n, skip_m, a1);
                        xa_air_r16ds_group_loop(niv, new_pos, ext_m, vt, nth(2, er), al_wrap((rem - 1)), true)
                    }
                }
            }
        }
    }
}

/// Phase 4 of R16-3: Sink pure `v.load`/`l.load` instructions in `[0 .. hi)` whose FIRST use is `>= hi` (strictly
/// after the grouped `v.sqrt`/`v.div` prefix!) right to `hi` whenever no aliasing store sits in `[0 .. hi)`.
/// Frees XMM registers that are only needed for post-divider updates so all grouped `sqrtpd`/`divpd` results stay in registers!
// local
fn xa_air_r16ds_first_use(us: Val, best: i64) -> i64 {
    if us.is_none() {
        best
    } else {
        let u = head(us);
        xa_air_r16ds_first_use(tail(us), (if (u < best) { u } else { best }))
    }
}

// local
fn xa_air_r16ds_sink_loads_scan(iv: Vec<Val>, i: i64, hi: i64, um: Val, ext_m: Val, sts: Val, sink_m: Val) -> Val {
    if (i >= hi) {
        sink_m
    } else {
        let ins = al_vec_ref(iv, i);
        let mi = xa_air_r16ds_const_mem_info(ins);
        let ds = xa_air_inst_dsts(ins);
        let dnm = (if (pairp(ds) && tail(ds).is_none()) { xa_air_v_dst_name(head(ds)) } else { None });
        if ((!dnm.is_none()) &&
            pairp(mi) &&
            al_eq(head(mi), sym("ld")) &&
            (sts.is_none() || al_truthy(&(xa_air_r16ds_ld_disjoint_sts_p(mi, sts)))) &&
            al_truthy(&({
                let us = um.get(dnm);
                (pairp(us) && (xa_air_r16ds_first_use(us, 999999999) >= hi))
            }))) {
            xa_air_r16ds_sink_loads_scan(iv, al_wrap((i + 1)), hi, um, ext_m, sts, map_put(sink_m, i, true))
        } else {
            xa_air_r16ds_sink_loads_scan(iv, al_wrap((i + 1)), hi, um, ext_m, sts, sink_m)
        }
    }
}

// local
fn xa_air_r16ds_sink_loads_emit(iv: Vec<Val>, i: i64, hi: i64, n: i64, sink_m: Val, sunk: Val, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else if (i == hi) {
        xa_air_r16ds_sink_loads_emit(iv, al_wrap((i + 1)), hi, n, sink_m, None, cons(al_vec_ref(iv, i), xa_append_fast(sunk, acc)))
    } else if ((i < hi) && sink_m.contains_key(i)) {
        xa_air_r16ds_sink_loads_emit(iv, al_wrap((i + 1)), hi, n, sink_m, cons(al_vec_ref(iv, i), sunk), acc)
    } else {
        xa_air_r16ds_sink_loads_emit(iv, al_wrap((i + 1)), hi, n, sink_m, sunk, cons(al_vec_ref(iv, i), acc))
    }
}

// local
fn xa_air_r16ds_sink_prefix_loads(iv: Vec<Val>, hi: i64, ext_m: Val) -> Val {
    let n = iv.len();
    let sr = xa_air_r16ds_scan_range_stores(iv, 0, al_wrap((hi - 1)), None);
    if ((hi <= 1) || (hi >= n) || (!al_truthy(&(head(sr))))) {
        cons(iv, None)
    } else {
        let sc = xa_air_r16ds_scan_blk(iv, 0, n, HashMap::new(), HashMap::new(), 0, 0);
        let sm = xa_air_r16ds_sink_loads_scan(iv, 0, hi, nth(1, sc), ext_m, tail(sr), HashMap::new());
        if (sm.len() == 0) {
            cons(iv, None)
        } else {
            cons(xa_air_r16ds_sink_loads_emit(iv, 0, hi, n, sm, None, None), true)
        }
    }
}

// local
fn xa_air_r16ds_blks(blks: Vec<Val>, b: i64, nb: i64, vt: Val, taken: Val, acc: Val, chg: Val) -> Val {
    if (b >= nb) {
        cons((if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { blks }), chg)
    } else {
        let blk = al_vec_ref(blks, b);
        let iv = xa_air_blk_insts(blk);
        let ni = iv.len();
        let sc = if ((ni >= 4) && (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")))))) {
            xa_air_r16ds_scan_blk(iv, 0, ni, HashMap::new(), HashMap::new(), 0, 0)
        } else {
            None
        };
        if (sc.is_none() || (nth(2, sc) < 2)) {
            xa_air_r16ds_blks(blks, al_wrap((b + 1)), nb, vt, taken, cons(blk, acc), chg)
        } else {
            let ext_m = xa_air_r16ds_ext_uses(blks, 0, nb, b, HashMap::new());
            let r = xa_air_r16ds_blk_rounds(iv, ext_m, vt, taken, 16, None);
            let iv1 = nth(0, r);
            let tk1 = nth(1, r);
            let ch1 = nth(2, r);
            let k0 = (if al_truthy(&(ch1)) { xa_air_r16ds_find_vsqrt(iv1, 0, iv1.len()) } else { -1 });
            let gr = if (k0 >= 0) {
                {
                    let sc0 = xa_air_r16ds_scan_blk(iv1, 0, iv1.len(), HashMap::new(), HashMap::new(), 0, 0);
                    let ch0 = xa_air_r16ds_vchain(iv1, k0, iv1.len(), nth(1, sc0), ext_m);
                    if ch0.is_none() {
                        vec![iv1, tk1, None, 0]
                    } else {
                        xa_air_r16ds_group_loop(iv1, al_wrap((nth(4, ch0) + 1)), ext_m, vt, tk1, 4, None)
                    }
                }
            } else {
                vec![iv1, tk1, None, 0]
            };
            let sk = if al_truthy(&(nth(2, gr))) {
                xa_air_r16ds_sink_prefix_loads(nth(0, gr), nth(3, gr), ext_m)
            } else {
                cons(nth(0, gr), None)
            };
            let dr = if (al_truthy(&(ch1)) || al_truthy(&(nth(2, gr)))) {
                xa_air_r16ds_pack_d2(head(sk), ext_m, vt, nth(1, gr))
            } else {
                vec![head(sk), nth(1, gr), None]
            };
            let iv2 = nth(0, dr);
            let tk2 = nth(1, dr);
            let ch2 = (if al_truthy(&(ch1)) { ch1 } else { al_or(nth(2, gr), || al_or(tail(sk), || nth(2, dr))) });
            let nblk = if al_truthy(&(ch2)) {
                xa_air_mk_blk(
                    b,
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    iv2,
                    xa_air_blk_term(blk),
                    xa_air_blk_attrs(blk)
                )
            } else {
                blk
            };
            xa_air_r16ds_blks(blks, al_wrap((b + 1)), nb, vt, tk2, cons(nblk, acc), (if al_truthy(&(chg)) { chg } else { ch2 }))
        }
    }
}

/// Match a full 4-inst `(vec f64 2)` chain starting at `k`: `v.sqrt`, `v.mul`, `v.broadcast`, `v.div`.
/// Returns `(k end-i vx-nm num-nm dv-dst-nm)` or `nil`.
// local
fn xa_air_r16a4_match_ch(iv: Vec<Val>, k: i64, n: i64, vt: Val) -> Val {
    if (al_wrap((k + 3)) > al_wrap((n - 1))) {
        None
    } else {
        let i0 = al_vec_ref(iv, k);
        let i1 = al_vec_ref(iv, al_wrap((k + 1)));
        let i2 = al_vec_ref(iv, al_wrap((k + 2)));
        let i3 = al_vec_ref(iv, al_wrap((k + 3)));
        let v2ty = vec![sym("vec"), "f64", 2];
        let sq = xa_air_r16ds_v2f64_dst(i0);
        let mp = xa_air_r16ds_v2f64_dst(i1);
        let dn = xa_air_r16ds_v2f64_dst(i2);
        let dv = xa_air_r16ds_v2f64_dst(i3);
        let a0 = xa_air_inst_args(i0);
        let a1 = xa_air_inst_args(i1);
        let a2 = xa_air_inst_args(i2);
        let a3 = xa_air_inst_args(i3);
        if ((!sq.is_none()) &&
            (!mp.is_none()) &&
            (!dn.is_none()) &&
            (!dv.is_none()) &&
            (xa_air_inst_op(i0).to_string() == "v.sqrt") &&
            (xa_air_inst_op(i1).to_string() == "v.mul") &&
            (xa_air_inst_op(i2).to_string() == "v.broadcast") &&
            (xa_air_inst_op(i3).to_string() == "v.div") &&
            (xa_list_len(a0) == 1) &&
            al_eq(xa_air_v_op_tag(head(a0)), sym("var")) &&
            (xa_list_len(a1) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, a1)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, a1)), sym("var")) &&
            (xa_list_len(a2) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, a2)), sym("imm-type")) &&
            al_truthy(&(xa_air_type_eq_p(xa_air_v_op_arg1(nth(0, a2)), v2ty))) &&
            al_eq(xa_air_v_op_tag(nth(1, a2)), sym("var")) &&
            ((xa_air_v_op_type(nth(1, a2), vt)).to_string() == "f64") &&
            (xa_list_len(a3) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, a3)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, a3)), sym("var"))) {
            let vx = xa_air_v_op_arg1(head(a0));
            let num = xa_air_v_op_arg1(nth(1, a2));
            if ((((xa_air_v_op_arg1(nth(0, a1)) == vx) && (xa_air_v_op_arg1(nth(1, a1)) == sq)) ||
                    ((xa_air_v_op_arg1(nth(0, a1)) == sq) && (xa_air_v_op_arg1(nth(1, a1)) == vx))) &&
                (xa_air_v_op_arg1(nth(0, a3)) == dn) &&
                (xa_air_v_op_arg1(nth(1, a3)) == mp)) {
                vec![k, al_wrap((k + 3)), vx, num, dv, sq, mp, dn]
            } else {
                None
            }
        } else {
            None
        }
    }
}

// local
fn xa_air_r16a4_uses_before_p(us: Val, lim: i64) -> bool {
    if us.is_none() {
        None
    } else if (head(us) <= lim) {
        true
    } else {
        xa_air_r16a4_uses_before_p(tail(us), lim)
    }
}

/// Find next pair of widenable adjacent 128-bit chains `(c1 c2)` in `iv` starting at `i`.
// local
fn xa_air_r16a4_find_pair(iv: Vec<Val>, i: i64, n: i64, um: Val, ext_m: Val, vt: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let c1 = xa_air_r16a4_match_ch(iv, i, n, vt);
        if (c1.is_none() ||
            (!(al_truthy(&(xa_air_r16ds_one_use_p(nth(5, c1), um, ext_m))))) ||
            (!(al_truthy(&(xa_air_r16ds_one_use_p(nth(6, c1), um, ext_m))))) ||
            (!(al_truthy(&(xa_air_r16ds_one_use_p(nth(7, c1), um, ext_m)))))) {
            xa_air_r16a4_find_pair(iv, al_wrap((i + 1)), n, um, ext_m, vt)
        } else {
            let k2 = xa_air_r16ds_find_vsqrt(iv, al_wrap((nth(1, c1) + 1)), n);
            if ((k2 < 0) || (al_wrap((k2 - nth(1, c1))) > 32)) {
                xa_air_r16a4_find_pair(iv, al_wrap((nth(1, c1) + 1)), n, um, ext_m, vt)
            } else {
                let c2 = xa_air_r16a4_match_ch(iv, k2, n, vt);
                if ((!c2.is_none()) &&
                    (nth(3, c1) == nth(3, c2)) &&
                    (!(al_truthy(&(xa_air_r16a4_uses_before_p(um.get(nth(4, c1)), nth(1, c2)))))) &&
                    al_truthy(&(xa_air_r16ds_one_use_p(nth(5, c2), um, ext_m))) &&
                    al_truthy(&(xa_air_r16ds_one_use_p(nth(6, c2), um, ext_m))) &&
                    al_truthy(&(xa_air_r16ds_one_use_p(nth(7, c2), um, ext_m)))) {
                    cons(c1, c2)
                } else {
                    xa_air_r16a4_find_pair(iv, al_wrap((nth(1, c1) + 1)), n, um, ext_m, vt)
                }
            }
        }
    }
}

// local
fn xa_air_r16a4_widen_one(iv: Vec<Val>, c1: Val, c2: Val, vt: Val, taken: Val) -> Val {
    let k1 = nth(0, c1);
    let k2 = nth(0, c2);
    let v4ty = vec![sym("vec"), "f64", 4];
    let v2ty = vec![sym("vec"), "f64", 2];
    let ypk = xa_air_opt_loop_fresh_blk("_a4pk_", "", k2, vt, taken);
    let t1 = map_put(taken, ypk, true);
    let ysq = xa_air_opt_loop_fresh_blk("_a4sq_", "", k2, vt, t1);
    let t2 = map_put(t1, ysq, true);
    let ymp = xa_air_opt_loop_fresh_blk("_a4mp_", "", k2, vt, t2);
    let t3 = map_put(t2, ymp, true);
    let ydn = xa_air_opt_loop_fresh_blk("_a4dn_", "", k2, vt, t3);
    let t4 = map_put(t3, ydn, true);
    let ydv = xa_air_opt_loop_fresh_blk("_a4dv_", "", k2, vt, t4);
    let t5 = map_put(t4, ydv, true);
    let i8 = vec![
        xa_air_mk_inst(
            vec![vec![ypk, v4ty]],
            "v.pack",
            vec![vec![sym("imm-type"), v4ty], vec![sym("var"), nth(2, c1)], vec![sym("var"), nth(2, c2)]],
            None,
            None,
            None
        ),
        xa_air_mk_inst(vec![vec![ysq, v4ty]], "v.sqrt", vec![vec![sym("var"), ypk]], None, None, None),
        xa_air_mk_inst(
            vec![vec![ymp, v4ty]],
            "v.mul",
            vec![vec![sym("var"), ypk], vec![sym("var"), ysq]],
            None,
            None,
            None
        ),
        xa_air_mk_inst(
            vec![vec![ydn, v4ty]],
            "v.broadcast",
            vec![vec![sym("imm-type"), v4ty], vec![sym("var"), nth(3, c1)]],
            None,
            None,
            None
        ),
        xa_air_mk_inst(
            vec![vec![ydv, v4ty]],
            "v.div",
            vec![vec![sym("var"), ydn], vec![sym("var"), ymp]],
            None,
            None,
            None
        ),
        xa_air_mk_inst(
            vec![vec![nth(4, c1), v2ty]],
            "v.extract",
            vec![vec![sym("imm-type"), v2ty], vec![sym("var"), ydv], vec![sym("imm-i"), 0]],
            None,
            None,
            None
        ),
        xa_air_mk_inst(
            vec![vec![nth(4, c2), v2ty]],
            "v.extract",
            vec![vec![sym("imm-type"), v2ty], vec![sym("var"), ydv], vec![sym("imm-i"), 1]],
            None,
            None,
            None
        ),
        xa_air_mk_inst(None, "v.zeroupper", None, None, None, None)
    ];
    let del_m = map_put(map_put(map_put(map_put(map_put(map_put(map_put(HashMap::new(), k1, true), al_wrap((k1 + 1)), true), al_wrap((k1 + 2)), true), al_wrap((k1 + 3)), true), al_wrap((k2 + 1)), true), al_wrap((k2 + 2)), true), al_wrap((k2 + 3)), true);
    cons(xa_air_r16ds_pack_d2_emit(iv, 0, iv.len(), del_m, map_put(HashMap::new(), k2, i8), None), t5)
}

// local
fn xa_air_r16a4_widen_iv(iv: Vec<Val>, ext_m: Val, vt: Val, taken: Val, rem: i64, cnt: i64) -> Val {
    if (rem <= 0) {
        vec![iv, taken, cnt]
    } else {
        let sc = xa_air_r16ds_scan_blk(iv, 0, iv.len(), HashMap::new(), HashMap::new(), 0, 0);
        let pr = xa_air_r16a4_find_pair(iv, 0, iv.len(), nth(1, sc), ext_m, vt);
        if pr.is_none() {
            vec![iv, taken, cnt]
        } else {
            let r = xa_air_r16a4_widen_one(iv, head(pr), tail(pr), vt, taken);
            xa_air_r16a4_widen_iv(head(r), ext_m, vt, tail(r), al_wrap((rem - 1)), al_wrap((cnt + 1)))
        }
    }
}

/// Rewrite one `len-lin` peer term list `(c v) ...` through SSA renaming map `sm`.
// local
fn xa_air_r16a4_ren_ll_terms(terms: Val, sm: Val, acc: Val) -> Val {
    if terms.is_none() {
        reverse(acc)
    } else {
        let tm = head(terms);
        let v = nth(1, tm);
        let r = sm.get(v);
        let v1 = (if (pairp(r) && al_eq(head(r), sym("var"))) { head(tail(r)) } else { v });
        xa_air_r16a4_ren_ll_terms(tail(terms), sm, cons(vec![nth(0, tm), v1], acc))
    }
}

/// Rewrite peer-referencing facts (`len-of` and `len-lin`) through SSA renaming map `sm`.
// local
fn xa_air_r16a4_ren_fact(f: Val, sm: Val) -> Val {
    if (!pairp(f)) {
        f
    } else if ((head(f) == "len-of") && pairp(tail(f))) {
        let r = sm.get(nth(1, f));
        if (pairp(r) && al_eq(head(r), sym("var"))) {
            vec!["len-of", head(tail(r))]
        } else {
            f
        }
    } else if ((head(f) == "len-lin") && pairp(tail(f)) && pairp(tail(tail(f)))) {
        cons("len-lin", cons(nth(1, f), xa_air_r16a4_ren_ll_terms(tail(tail(f)), sm, None)))
    } else {
        f
    }
}

/// Rewrite every fact in `fs` through SSA renaming map `sm`.
// local
fn xa_air_r16a4_ren_facts(fs: Val, sm: Val, acc: Val) -> Val {
    if fs.is_none() {
        reverse(acc)
    } else {
        xa_air_r16a4_ren_facts(tail(fs), sm, cons(xa_air_r16a4_ren_fact(head(fs), sm), acc))
    }
}

/// Rewrite operands in `ops` through `sm`, including `imm-fact` payloads (`h.refine`).
// local
fn xa_air_r16a4_ren_ops(ops: Val, sm: Val, acc: Val) -> Val {
    if ops.is_none() {
        reverse(acc)
    } else {
        let op = head(ops);
        let op1 = if al_eq(xa_air_v_op_tag(op), sym("imm-fact")) {
            vec![sym("imm-fact"), xa_air_r16a4_ren_fact(xa_air_v_op_arg1(op), sm)]
        } else {
            xa_air_opt_subst_op(op, sm)
        };
        xa_air_r16a4_ren_ops(tail(ops), sm, cons(op1, acc))
    }
}

/// Pass 1 of parameter renaming: allocate fresh names and populate `sm` for all parameters first.
// local
fn xa_air_r16a4_ren_ps_names(ps: Val, sfx: String, idx: i64, vt: Val, taken: Val, sm: Val, acc: Val) -> Val {
    if ps.is_none() {
        vec![reverse(acc), sm, taken]
    } else {
        let p = head(ps);
        let nm = xa_air_v_param_name(p);
        let nn = xa_air_opt_loop_fresh_blk(concat(nm, sfx), "", idx, vt, taken);
        xa_air_r16a4_ren_ps_names(tail(ps), sfx, al_wrap((idx + 1)), vt, map_put(taken, nn, true), map_put(sm, nm, vec![sym("var"), nn]), cons(vec![nn, xa_air_v_param_type(p), xa_air_v_param_facts(p)], acc))
    }
}

/// Pass 2 of parameter renaming: rewrite every parameter's relational facts through the complete `sm`.
// local
fn xa_air_r16a4_ren_ps_facts(ps: Val, sm: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        let p = head(ps);
        let fs = nth(2, p);
        xa_air_r16a4_ren_ps_facts(tail(ps), sm, cons(
            vec![nth(0, p), nth(1, p), (if fs.is_none() { None } else { xa_air_r16a4_ren_facts(fs, sm, None) })],
            acc
        ))
    }
}

/// Collision-free fresh renaming of every SSA var defined in `ps`/`iv` (including `len-of`/`len-lin` facts).
// local
fn xa_air_r16a4_ren_ps(ps: Val, sfx: String, idx: i64, vt: Val, taken: Val, sm: Val, acc: Val) -> Val {
    let r1 = xa_air_r16a4_ren_ps_names(ps, sfx, idx, vt, taken, sm, acc);
    vec![xa_air_r16a4_ren_ps_facts(nth(0, r1), nth(1, r1), None), nth(1, r1), nth(2, r1)]
}

// local
fn xa_air_r16a4_ren_ds(ds: Val, sfx: String, idx: i64, vt: Val, taken: Val, sm: Val, acc: Val) -> Val {
    if ds.is_none() {
        vec![reverse(acc), sm, taken]
    } else {
        let d = head(ds);
        let nm = xa_air_v_dst_name(d);
        let nn = xa_air_opt_loop_fresh_blk(concat(nm, sfx), "", idx, vt, taken);
        xa_air_r16a4_ren_ds(tail(ds), sfx, al_wrap((idx + 1)), vt, map_put(taken, nn, true), map_put(sm, nm, vec![sym("var"), nn]), cons(vec![nn, xa_air_v_dst_type(d)], acc))
    }
}

// local
fn xa_air_r16a4_ren_iv(iv: Vec<Val>, i: i64, n: i64, sfx: String, vt: Val, taken: Val, sm: Val, acc: Val) -> Val {
    if (i >= n) {
        vec![xa_air_list_to_vec(reverse(acc)), sm, taken]
    } else {
        let ins = al_vec_ref(iv, i);
        let as1 = xa_air_r16a4_ren_ops(xa_air_inst_args(ins), sm, None);
        let fs0 = xa_air_inst_facts(ins);
        let fs1 = (if fs0.is_none() { None } else { xa_air_r16a4_ren_facts(fs0, sm, None) });
        let dr = xa_air_r16a4_ren_ds(xa_air_inst_dsts(ins), sfx, i, vt, taken, sm, None);
        xa_air_r16a4_ren_iv(iv, al_wrap((i + 1)), n, sfx, vt, nth(2, dr), nth(1, dr), cons(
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
    }
}

// local
fn xa_air_r16a4_ren_ref(ref_: Val, old_nm: String, new_nm: String, sm: Val) -> Val {
    let tnm = xa_air_r16_ref_nm(ref_);
    let as1 = xa_air_opt_subst_ops(xa_air_r16_ref_args(ref_), sm, None);
    vec![sym("blk-ref"), (if (tnm == old_nm) { new_nm } else { tnm }), as1]
}

// local
fn xa_air_r16a4_pvars(ps: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        xa_air_r16a4_pvars(tail(ps), cons(vec![sym("var"), xa_air_v_param_name(head(ps))], acc))
    }
}

/// Dual-dispatch 3-block tail-loop `(entry -> br exit body, body -> jump entry)` behind `lv-avx2`!
pub fn xa_air_opt_r16_avx2_divsqrt_fn(fn_: Val) -> Val {
    let blks = xa_air_fn_blocks(fn_);
    let nb = blks.len();
    let at = xa_air_fn_attrs(fn_);
    if ((!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) ||
        (!(nb == 3)) ||
        al_truthy(&(xa_air_v_has_attr_p(at, "no-loop-vec"))) ||
        al_truthy(&(xa_air_v_has_attr_p(at, "opt-size"))) ||
        al_truthy(&(xa_air_v_has_attr_p(at, "wproof-body"))) ||
        al_truthy(&(xa_air_v_has_attr_p(at, "ffi-export"))) ||
        al_truthy(&(xa_air_opt_lv_avx2_p(fn_)))) {
        fn_
    } else {
        let b0 = blks[0];
        let b1 = blks[1];
        let b2 = blks[2];
        let t0 = xa_air_blk_term(b0);
        let t1 = xa_air_blk_term(b1);
        let t2 = xa_air_blk_term(b2);
        if (!((!t0.is_none()) &&
            (xa_air_term_op(t0).to_string() == "br") &&
            (xa_list_len(xa_air_term_args(t0)) == 3) &&
            (!t1.is_none()) &&
            (xa_air_term_op(t1).to_string() == "ret") &&
            (xa_air_blk_insts(b1).len() == 0) &&
            (!t2.is_none()) &&
            (xa_air_term_op(t2).to_string() == "jump") &&
            (xa_list_len(xa_air_term_args(t2)) == 1) &&
            (xa_air_r16_ref_nm(nth(1, xa_air_term_args(t0))) == xa_air_blk_name(b1).to_string()) &&
            (xa_air_r16_ref_nm(nth(2, xa_air_term_args(t0))) == xa_air_blk_name(b2).to_string()) &&
            xa_air_blk_params(b1).is_none() &&
            xa_air_blk_params(b2).is_none() &&
            (xa_air_r16_ref_nm(head(xa_air_term_args(t2))) == xa_air_blk_name(b0).to_string()))) {
            fn_
        } else {
            let vt = xa_air_fn_valtbl(fn_);
            let bi = xa_air_fn_blkidx(fn_);
            let ext_m = xa_air_r16ds_ext_uses(blks, 0, nb, 2, HashMap::new());
            let wr = xa_air_r16a4_widen_iv(xa_air_blk_insts(b2), ext_m, vt, bi, 8, 0);
            if (nth(2, wr) < 1) {
                fn_
            } else {
                let tk0 = nth(1, wr);
                let hnm = xa_air_blk_name(b0).to_string();
                let hs2 = xa_air_opt_loop_fresh_blk("_a4s2_", "", 0, vt, tk0);
                let tk1 = map_put(tk0, hs2, true);
                let ha4 = xa_air_opt_loop_fresh_blk("_a4h_", "", 0, vt, tk1);
                let tk2 = map_put(tk1, ha4, true);
                let ba4 = xa_air_opt_loop_fresh_blk("_a4b_", "", 0, vt, tk2);
                let tk3 = map_put(tk2, ba4, true);
                let ea4 = xa_air_opt_loop_fresh_blk("_a4e_", "", 0, vt, tk3);
                let tk4 = map_put(tk3, ea4, true);
                let hx = xa_air_opt_loop_fresh_blk("_a4hx_", "", 0, vt, tk4);
                let tk5 = map_put(tk4, hx, true);
                let ps0 = xa_air_blk_params(b0);
                let pv0 = xa_air_r16a4_pvars(ps0, None);
                let r_h0 = xa_air_r16a4_ren_ps(ps0, "_s2_", 0, vt, tk5, HashMap::new(), None);
                let r_h0i = xa_air_r16a4_ren_iv(xa_air_blk_insts(b0), 0, xa_air_blk_insts(b0).len(), "_s2_", vt, nth(2, r_h0), nth(1, r_h0), None);
                let sm_s2 = nth(1, r_h0i);
                let tk6 = nth(2, r_h0i);
                let b_hs2 = xa_air_mk_blk(
                    1,
                    hs2,
                    nth(0, r_h0),
                    nth(0, r_h0i),
                    xa_air_mk_term(
                        "br",
                        vec![
                            head(xa_air_opt_subst_ops(vec![nth(0, xa_air_term_args(t0))], sm_s2, None)),
                            nth(1, xa_air_term_args(t0)),
                            nth(2, xa_air_term_args(t0))
                        ],
                        xa_air_term_src(t0),
                        xa_air_term_attrs(t0)
                    ),
                    xa_air_blk_attrs(b0)
                );
                let b_e1 = xa_air_mk_blk(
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
                );
                let r_b2 = xa_air_r16a4_ren_iv(xa_air_blk_insts(b2), 0, xa_air_blk_insts(b2).len(), "_s2_", vt, tk6, sm_s2, None);
                let tk7 = nth(2, r_b2);
                let b_b2 = xa_air_mk_blk(
                    3,
                    xa_air_blk_name(b2),
                    None,
                    nth(0, r_b2),
                    xa_air_mk_term(
                        "jump",
                        vec![xa_air_r16a4_ren_ref(head(xa_air_term_args(t2)), hnm, hs2, nth(1, r_b2))],
                        xa_air_term_src(t2),
                        xa_air_term_attrs(t2)
                    ),
                    xa_air_blk_attrs(b2)
                );
                let r_ha = xa_air_r16a4_ren_ps(ps0, "_a4_", 0, vt, tk7, HashMap::new(), None);
                let r_hai = xa_air_r16a4_ren_iv(xa_air_blk_insts(b0), 0, xa_air_blk_insts(b0).len(), "_a4_", vt, nth(2, r_ha), nth(1, r_ha), None);
                let sm_a4 = nth(1, r_hai);
                let tk8 = nth(2, r_hai);
                let b_ha4 = xa_air_mk_blk(
                    4,
                    ha4,
                    nth(0, r_ha),
                    nth(0, r_hai),
                    xa_air_mk_term(
                        "br",
                        vec![
                            head(xa_air_opt_subst_ops(vec![nth(0, xa_air_term_args(t0))], sm_a4, None)),
                            vec![sym("blk-ref"), ea4, None],
                            vec![sym("blk-ref"), ba4, None]
                        ],
                        xa_air_term_src(t0),
                        xa_air_term_attrs(t0)
                    ),
                    xa_air_blk_attrs(b0)
                );
                let b_ea4 = xa_air_mk_blk(
                    5,
                    ea4,
                    None,
                    vec![xa_air_mk_inst(None, "v.zeroupper", None, None, None, None)],
                    xa_air_mk_term(
                        "ret",
                        xa_air_opt_subst_ops(xa_air_term_args(t1), sm_a4, None),
                        xa_air_term_src(t1),
                        xa_air_term_attrs(t1)
                    ),
                    None
                );
                let r_ba = xa_air_r16a4_ren_iv(nth(0, wr), 0, (nth(0, wr)).len(), "_a4_", vt, tk8, sm_a4, None);
                let b_ba4 = xa_air_mk_blk(
                    6,
                    ba4,
                    None,
                    nth(0, r_ba),
                    xa_air_mk_term(
                        "jump",
                        vec![xa_air_r16a4_ren_ref(head(xa_air_term_args(t2)), hnm, ha4, nth(1, r_ba))],
                        xa_air_term_src(t2),
                        xa_air_term_attrs(t2)
                    ),
                    xa_air_blk_attrs(b2)
                );
                let b_sel = xa_air_mk_blk(
                    0,
                    hnm,
                    ps0,
                    vec![
                        xa_air_mk_inst(
                            vec![vec![hx, "b1"]],
                            "l.cpu.has",
                            vec![vec![sym("imm-sym"), "avx2-fma"]],
                            None,
                            None,
                            None
                        )
                    ],
                    xa_air_mk_term(
                        "br",
                        vec![vec![sym("var"), hx], vec![sym("blk-ref"), ha4, pv0], vec![sym("blk-ref"), hs2, pv0]],
                        None,
                        None
                    ),
                    vec!["lv-avx2"]
                );
                xa_air_opt_lv_avx2_eff(xa_air_opt_rebuild_fn(fn_, vec![b_sel, b_hs2, b_e1, b_b2, b_ha4, b_ea4, b_ba4]))
            }
        }
    }
}

pub fn xa_air_opt_r16_f64_divsqrt_slp_fn(fn_: Val) -> Val {
    let at = xa_air_fn_attrs(fn_);
    if ((!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) ||
        al_truthy(&(xa_air_v_has_attr_p(at, "no-loop-vec"))) ||
        al_truthy(&(xa_air_v_has_attr_p(at, "opt-size"))) ||
        al_truthy(&(xa_air_v_has_attr_p(at, "wproof-body")))) {
        fn_
    } else {
        let blks = xa_air_fn_blocks(fn_);
        let nb = blks.len();
        let r = xa_air_r16ds_blks(blks, 0, nb, xa_air_fn_valtbl(fn_), HashMap::new(), None, None);
        if (!al_truthy(&(tail(r)))) {
            fn_
        } else {
            xa_air_opt_r16_avx2_divsqrt_fn(xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn_, head(r))))
        }
    }
}

// local
fn xa_air_r16_ref_nm(ref_: Val) -> Val {
    if al_eq(xa_air_v_op_tag(ref_), sym("blk-ref")) {
        xa_air_v_op_arg1(ref_).to_string()
    } else {
        ""
    }
}

// local
fn xa_air_r16_ref_args(ref_: Val) -> Val {
    if al_eq(xa_air_v_op_tag(ref_), sym("blk-ref")) {
        xa_air_v_op_arg2(ref_)
    } else {
        None
    }
}

/// Direct AIR-L text wrapper for `xa-air-opt-r16-f64-divsqrt-slp-fn` (used by unit tests).
pub fn xa_air_opt_r16_f64_divsqrt_slp_text(txt: String) -> String {
    let pr = xa_air_parse_str(txt);
    if head(pr).is_none() {
        panic!("{}", tail(pr));
    } else {
        let m = tail(pr);
        let fns = xa_air_mod_funcs(m);
        xa_air_print_mod(
            xa_air_mk_mod(
                xa_air_mod_name(m),
                xa_air_mod_data(m),
                xa_air_r16ds_map_fns(fns, None),
                xa_air_mod_attrs(m)
            )
        )
    }
}

// local
fn xa_air_r16ds_map_fns(fns: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        xa_air_r16ds_map_fns(tail(fns), cons(xa_air_opt_r16_f64_divsqrt_slp_fn(head(fns)), acc))
    }
}

/// True when `blk` has zero calls and is neither `handler` nor already `cold` nor a `loop-header`.
// local
fn xa_air_r17hl_plain_blk_p(blk: Val) -> bool {
    let at = xa_air_blk_attrs(blk);
    (
        (!(al_truthy(&(xa_air_v_has_attr_p(at, "handler"))))) &&
        (
            (!(al_truthy(&(xa_air_v_has_attr_p(at, "cold"))))) &&
            (!(al_truthy(&(xa_air_v_has_attr_p(at, "loop-header")))))
        )
    )
}

// local
fn xa_air_r17hl_no_call_p(iv: Vec<Val>, i: i64, n: i64) -> bool {
    if (i >= n) {
        true
    } else if al_truthy(&(xa_air_v_any_call_op_p((xa_air_inst_op(al_vec_ref(iv, i))).to_string()))) {
        None
    } else {
        xa_air_r17hl_no_call_p(iv, al_wrap((i + 1)), n)
    }
}

/// Tail-recursive 1..3-hop hot-continuation cost check: returns total insts to `hbid` (`<= 10`) or -1.
// local
fn xa_air_r17hl_hot_cost_wl(wl: Val, hbid: i64, blks: Vec<Val>, bi: Val, lset: Val) -> i64 {
    if wl.is_none() {
        -1
    } else {
        let it = head(wl);
        let bid = nth(0, it);
        let hops = nth(1, it);
        let acc = nth(2, it);
        let rest = tail(wl);
        if (bid == hbid) {
            acc
        } else if ((hops <= 0) || (acc > 10) || (!lset.contains_key(bid))) {
            xa_air_r17hl_hot_cost_wl(rest, hbid, blks, bi, lset)
        } else {
            let blk = al_vec_ref(blks, bid);
            let iv = xa_air_blk_insts(blk);
            let ni = iv.len();
            let tm = xa_air_blk_term(blk);
            let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
            let tas = (if tm.is_none() { None } else { xa_air_term_args(tm) });
            if ((ni > 6) ||
                (!al_truthy(&(xa_air_r17hl_plain_blk_p(blk)))) ||
                (!(al_truthy(&(xa_air_r17hl_no_call_p(iv, 0, ni)))))) {
                xa_air_r17hl_hot_cost_wl(rest, hbid, blks, bi, lset)
            } else if ((top == "jump") &&
                (xa_list_len(tas) == 1) &&
                al_eq(xa_air_v_op_tag(head(tas)), sym("blk-ref"))) {
                let ti = bi.get(xa_air_v_op_arg1(head(tas)).to_string());
                xa_air_r17hl_hot_cost_wl(if ti.is_none() {
                    rest
                } else {
                    cons(vec![ti, al_wrap((hops - 1)), al_wrap((acc + ni))], rest)
                }, hbid, blks, bi, lset)
            } else if ((top == "br") &&
                (xa_list_len(tas) == 3) &&
                al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) &&
                al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref"))) {
                let t1 = bi.get((xa_air_v_op_arg1(nth(1, tas))).to_string());
                let t2 = bi.get((xa_air_v_op_arg1(nth(2, tas))).to_string());
                let w1 = if t2.is_none() {
                    rest
                } else {
                    cons(vec![t2, al_wrap((hops - 1)), al_wrap((acc + ni))], rest)
                };
                let w2 = (if t1.is_none() { w1 } else { cons(vec![t1, al_wrap((hops - 1)), al_wrap((acc + ni))], w1) });
                xa_air_r17hl_hot_cost_wl(w2, hbid, blks, bi, lset)
            } else {
                xa_air_r17hl_hot_cost_wl(rest, hbid, blks, bi, lset)
            }
        }
    }
}

// local
fn xa_air_r17hl_hot_cost(bid: i64, hbid: i64, blks: Vec<Val>, bi: Val, lset: Val, hops: i64, acc: i64) -> i64 {
    xa_air_r17hl_hot_cost_wl(vec![vec![bid, hops, acc]], hbid, blks, bi, lset)
}

/// Collect total instructions reachable from `wl` inside `lset` (stopping at `hbid` and `hot-bid`), up to `fuel` blocks.
// local
fn xa_air_r17hl_cold_sub(wl: Val, hbid: i64, hot_bid: i64, blks: Vec<Val>, bi: Val, lset: Val, seen: Val, tot: i64, fuel: i64) -> Val {
    if (wl.is_none() || (fuel <= 0)) {
        cons(tot, seen)
    } else {
        let b = head(wl);
        if ((b == hbid) || (b == hot_bid) || (!lset.contains_key(b)) || seen.contains_key(b)) {
            xa_air_r17hl_cold_sub(tail(wl), hbid, hot_bid, blks, bi, lset, seen, tot, fuel)
        } else {
            let blk = al_vec_ref(blks, b);
            let iv = xa_air_blk_insts(blk);
            let tm = xa_air_blk_term(blk);
            let tgs = (if tm.is_none() { None } else { xa_air_r3db_targs(xa_air_term_args(tm), bi, None) });
            xa_air_r17hl_cold_sub(xa_rev_prepend(tgs, tail(wl)), hbid, hot_bid, blks, bi, lset, map_put(seen, b, true), al_wrap((tot + iv.len())), al_wrap((fuel - 1)))
        }
    }
}

/// True when every predecessor of `b` is inside `sub-m` (so marking `b` cold affects no hot path outside `cold-root`).
// local
fn xa_air_r17hl_all_in(ps: Val, sub_m: Val) -> Val {
    if ps.is_none() {
        true
    } else if sub_m.contains_key(head(ps)) {
        xa_air_r17hl_all_in(tail(ps), sub_m)
    } else {
        None
    }
}

/// Fixed-point filter of `sub-m`: keep `cold-root` plus every block in `sub-m` whose predecessors all lie in `owned-m`.
// local
fn xa_air_r17hl_grow_owned(ks: Val, preds_m: Val, owned_m: Val, chg: Val) -> Val {
    if ks.is_none() {
        cons(owned_m, chg)
    } else {
        let b = head(ks);
        if ((!owned_m.contains_key(b)) && al_truthy(&(xa_air_r17hl_all_in(preds_m.get(b), owned_m)))) {
            xa_air_r17hl_grow_owned(tail(ks), preds_m, map_put(owned_m, b, true), true)
        } else {
            xa_air_r17hl_grow_owned(tail(ks), preds_m, owned_m, chg)
        }
    }
}

// local
fn xa_air_r17hl_owned_fix(ks: Val, preds_m: Val, owned_m: Val, rem: i64) -> Val {
    if (rem <= 0) {
        owned_m
    } else {
        let r = xa_air_r17hl_grow_owned(ks, preds_m, owned_m, None);
        if (!al_truthy(&(tail(r)))) {
            head(r)
        } else {
            xa_air_r17hl_owned_fix(ks, preds_m, head(r), al_wrap((rem - 1)))
        }
    }
}

// local
fn xa_air_r17hl_mark_m(ks: Val, blks: Vec<Val>, cold_m: Val) -> Val {
    if ks.is_none() {
        cold_m
    } else {
        let b = head(ks);
        let blk = al_vec_ref(blks, b);
        xa_air_r17hl_mark_m(tail(ks), blks, if ((b > 0) && al_truthy(&(xa_air_r17hl_plain_blk_p(blk)))) {
            map_put(cold_m, b, true)
        } else {
            cold_m
        })
    }
}

// local
fn xa_air_r17hl_try_arm(b: i64, hot_bid: i64, cold_bid: i64, hbid: i64, blks: Vec<Val>, bi: Val, preds_m: Val, lset: Val, hm: Val, cold_m: Val) -> Val {
    let ps = preds_m.get(cold_bid);
    let hc = if ((!(b == hbid)) &&
            (!hm.contains_key(b)) &&
            (!hm.contains_key(cold_bid)) &&
            (!hm.contains_key(hot_bid)) &&
            lset.contains_key(hot_bid) &&
            lset.contains_key(cold_bid) &&
            pairp(ps) &&
            tail(ps).is_none() &&
            (head(ps) == b) &&
            (!(cold_bid == hbid)) &&
            (!(cold_bid == b)) &&
            al_truthy(&(xa_air_r17hl_plain_blk_p(al_vec_ref(blks, cold_bid))))) {
        xa_air_r17hl_hot_cost(hot_bid, hbid, blks, bi, lset, 3, 0)
    } else {
        -1
    };
    if ((hc < 0) || (hc > 10)) {
        cold_m
    } else {
        let sr = xa_air_r17hl_cold_sub(vec![cold_bid], hbid, hot_bid, blks, bi, lset, HashMap::new(), 0, 32);
        let ctot = head(sr);
        let sub_m = tail(sr);
        if ((ctot < 18) || (ctot < al_wrap((al_wrap((hc + 1)) * 2)))) {
            cold_m
        } else {
            let owned = xa_air_r17hl_owned_fix(map_keys(sub_m), preds_m, map_put(HashMap::new(), cold_bid, true), 12);
            xa_air_r17hl_mark_m(map_keys(owned), blks, cold_m)
        }
    }
}

// local
fn xa_air_r17hl_scan_loop(bids: Val, hbid: i64, blks: Vec<Val>, bi: Val, preds_m: Val, lset: Val, hm: Val, cold_m: Val) -> Val {
    if bids.is_none() {
        cold_m
    } else {
        let b = head(bids);
        let blk = al_vec_ref(blks, b);
        let tm = xa_air_blk_term(blk);
        let tas = (if tm.is_none() { None } else { xa_air_term_args(tm) });
        if (tm.is_none() ||
            (!(xa_air_term_op(tm).to_string() == "br")) ||
            (!(xa_list_len(tas) == 3)) ||
            (!(al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")))) ||
            (!(al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")))) ||
            cold_m.contains_key(b)) {
            xa_air_r17hl_scan_loop(tail(bids), hbid, blks, bi, preds_m, lset, hm, cold_m)
        } else {
            let t1 = bi.get((xa_air_v_op_arg1(nth(1, tas))).to_string());
            let t2 = bi.get((xa_air_v_op_arg1(nth(2, tas))).to_string());
            let m1 = if (t1.is_none() || t2.is_none() || (t1 == t2)) {
                cold_m
            } else {
                xa_air_r17hl_try_arm(b, t1, t2, hbid, blks, bi, preds_m, lset, hm, cold_m)
            };
            let m2 = if (t1.is_none() || t2.is_none() || (t1 == t2) || (!(al_eq(m1, cold_m)))) {
                m1
            } else {
                xa_air_r17hl_try_arm(b, t2, t1, hbid, blks, bi, preds_m, lset, hm, m1)
            };
            xa_air_r17hl_scan_loop(tail(bids), hbid, blks, bi, preds_m, lset, hm, m2)
        }
    }
}

// local
fn xa_air_r17hl_loops(hs: Val, hm: Val, blks: Vec<Val>, bi: Val, preds_m: Val, rn: Val, cold_m: Val) -> Val {
    if hs.is_none() {
        cold_m
    } else {
        let h = head(hs);
        let backs = hm.get(h);
        let lset = xa_air_opt_licm_body_wl(backs, map_put(HashMap::new(), h, true), preds_m, rn);
        let cm1 = if (lset.len() > 80) {
            cold_m
        } else {
            xa_air_r17hl_scan_loop(map_keys(lset), h, blks, bi, preds_m, lset, hm, cold_m)
        };
        xa_air_r17hl_loops(tail(hs), hm, blks, bi, preds_m, rn, cm1)
    }
}

// local
fn xa_air_r17hl_apply(blks: Vec<Val>, b: i64, nb: i64, cold_m: Val, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let blk = al_vec_ref(blks, b);
        let nblk = if (!cold_m.contains_key(b)) {
            blk
        } else {
            xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                xa_air_blk_insts(blk),
                xa_air_blk_term(blk),
                cons("cold", xa_air_blk_attrs(blk))
            )
        };
        xa_air_r17hl_apply(blks, al_wrap((b + 1)), nb, cold_m, cons(nblk, acc))
    }
}

pub fn xa_air_opt_r17_hot_layout_fn(fn_: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        let blks = xa_air_fn_blocks(fn_);
        let nb = blks.len();
        if (nb < 4) {
            fn_
        } else {
            let bi = xa_air_fn_blkidx(fn_);
            let pri = xa_air_opt_blks_pri(blks, bi);
            let preds_m = nth(0, pri);
            let rpo = nth(1, pri);
            let idom = nth(2, pri);
            if (!(xa_list_len(rpo) == nb)) {
                fn_
            } else {
                let hm = xa_air_opt_licm_backedges(rpo, blks, bi, idom, HashMap::new());
                let rn = xa_air_opt_build_rpo_num(rpo, 0, HashMap::new());
                let cold_m = xa_air_r17hl_loops(map_keys(hm), hm, blks, bi, preds_m, rn, HashMap::new());
                if (cold_m.len() == 0) {
                    fn_
                } else {
                    xa_air_opt_rebuild_fn(fn_, xa_air_r17hl_apply(blks, 0, nb, cold_m, None))
                }
            }
        }
    }
}

/// Build map of SSA names proven `>= 0` (either `(range lo hi)` param fact with `lo >= 0`, `l.ult v C` guard
/// true-edge, or `(l.shl nonneg k)` with `0 <= k <= 3` where `nonneg` has bounded range/ult).
// local
fn xa_air_r17sf_param_nn(ps: Val, m: Val) -> Val {
    if ps.is_none() {
        m
    } else {
        let p = head(ps);
        let nm = xa_air_v_param_name(p);
        let fs = (if (xa_list_len(p) >= 3) { nth(2, p) } else { None });
        let ok = xa_air_r17sf_facts_nn_p(fs);
        xa_air_r17sf_param_nn(tail(ps), (if al_truthy(&(ok)) { map_put(m, nm, true) } else { m }))
    }
}

/// True when `(range lo hi)` proves `0 <= x <= 2^26` (`67108864`), guaranteeing `((x << 3) + 1024) * 4 < 2^31`
/// with ZERO possibility of 64-bit scaled-index address wraparound!
// local
fn xa_air_r17sf_facts_nn_p(fs: Val) -> Val {
    if fs.is_none() {
        None
    } else if (pairp(head(fs)) &&
        (head(head(fs)).to_string() == "range") &&
        (xa_list_len(head(fs)) == 3) &&
        al_truthy(&(xa_air_s3_fixnum_p(nth(1, head(fs))))) &&
        al_truthy(&(xa_air_s3_fixnum_p(nth(2, head(fs))))) &&
        (nth(1, head(fs)) >= 0) &&
        (nth(2, head(fs)) <= 67108864)) {
        true
    } else {
        xa_air_r17sf_facts_nn_p(tail(fs))
    }
}

/// True when `tgt` is strictly edge-dominated by `b -> tgt` (single predecessor `b`, `tgt != b`, `tgt != other`).
// local
fn xa_air_r17sf_sole_edge_p(b: i64, tgt: Val, other: Val, preds_m: Val) -> bool {
    if (!tgt.is_none()) {
        if (!(tgt == b)) {
            if (other.is_none() || (!(tgt == other))) {
                {
                    let ps = preds_m.get(tgt);
                    (pairp(ps) && (tail(ps).is_none() && (head(ps) == b)))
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

/// Collect vars proven in `[0, C)` (`0 <= C <= 2^26`) -- CONVENTION: every `(cons blk C)` in `nn-m` stores an
/// EXCLUSIVE upper bound `C` (`0 <= v < C`, inclusive `[0, C-1]`). `dom-ub` returns inclusive `C-1`; `edge-ult-lim` converts back to `du+1`.
pub fn xa_air_r17sf_edge_ult_lim(p: i64, tb: i64, xnm: String, blks: Vec<Val>, bi: Val, def_m: Val, m: Val, idom: Val, nb: i64) -> i64 {
    let pblk = al_vec_ref(blks, p);
    let tm = xa_air_blk_term(pblk);
    let tas = (if tm.is_none() { None } else { xa_air_term_args(tm) });
    let direct = if ((!tm.is_none()) &&
            (xa_air_term_op(tm).to_string() == "br") &&
            (xa_list_len(tas) == 3) &&
            al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) &&
            al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")) &&
            (bi.get((xa_air_v_op_arg1(nth(1, tas))).to_string()) == tb) &&
            (!(bi.get((xa_air_v_op_arg1(nth(2, tas))).to_string()) == tb))) {
        {
            let ci = def_m.get(xa_air_v_op_arg1(nth(0, tas)));
            let cas = if ((!ci.is_none()) && (xa_air_inst_op(ci).to_string() == "l.ult")) {
                xa_air_inst_args(ci)
            } else {
                None
            };
            if ((xa_list_len(cas) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) &&
                (xa_air_v_op_arg1(nth(0, cas)) == xnm) &&
                al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i")) &&
                al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, cas))))) &&
                (xa_air_v_op_arg1(nth(1, cas)) >= 0) &&
                (xa_air_v_op_arg1(nth(1, cas)) <= 67108864)) {
                xa_air_v_op_arg1(nth(1, cas))
            } else {
                -1
            }
        }
    } else {
        -1
    };
    if (direct >= 0) {
        direct
    } else if m.contains_key(xnm) {
        let du = xa_air_r17sf_dom_ub(m.get(xnm), p, idom, nb, -1);
        if ((du >= 0) && (du < 67108864)) {
            al_wrap((du + 1))
        } else {
            -1
        }
    } else {
        -1
    }
}

// local
fn xa_air_r17sf_all_preds_lim(ps: Val, tb: i64, xnm: String, blks: Vec<Val>, bi: Val, def_m: Val, m: Val, idom: Val, nb: i64, hi: i64) -> i64 {
    if ps.is_none() {
        hi
    } else {
        let pl = xa_air_r17sf_edge_ult_lim(head(ps), tb, xnm, blks, bi, def_m, m, idom, nb);
        if (pl < 0) {
            -1
        } else {
            xa_air_r17sf_all_preds_lim(tail(ps), tb, xnm, blks, bi, def_m, m, idom, nb, (if (pl > hi) { pl } else { hi }))
        }
    }
}

// local
fn xa_air_r17sf_scan_and_iv(iv: Vec<Val>, i: i64, n: i64, b: i64, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let ds = xa_air_inst_dsts(ins);
        let m1 = if ((op == "l.and") &&
                (xa_list_len(as_) == 2) &&
                pairp(ds) &&
                tail(ds).is_none() &&
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
                al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))) &&
                (xa_air_v_op_arg1(nth(1, as_)) >= 0) &&
                (xa_air_v_op_arg1(nth(1, as_)) < 67108864)) {
            {
                let dn = xa_air_v_dst_name(head(ds));
                map_put(m, dn, cons(cons(b, al_wrap((xa_air_v_op_arg1(nth(1, as_)) + 1))), m.get(dn)))
            }
        } else {
            m
        };
        xa_air_r17sf_scan_and_iv(iv, al_wrap((i + 1)), n, b, m1)
    }
}

// local
fn xa_air_r17sf_scan_nn(blks: Vec<Val>, b: i64, nb: i64, bi: Val, preds_m: Val, def_m: Val, m: Val) -> Val {
    if (b >= nb) {
        m
    } else {
        let blk = al_vec_ref(blks, b);
        let iv = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        let tas = (if tm.is_none() { None } else { xa_air_term_args(tm) });
        let m0 = xa_air_r17sf_param_nn(xa_air_blk_params(blk), m);
        let m1 = xa_air_r17sf_scan_and_iv(iv, 0, iv.len(), b, m0);
        if (tm.is_none() ||
            (!(xa_air_term_op(tm).to_string() == "br")) ||
            (!(xa_list_len(tas) == 3)) ||
            (!(al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")))) ||
            (!(al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")))) ||
            (!(al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref"))))) {
            xa_air_r17sf_scan_nn(blks, al_wrap((b + 1)), nb, bi, preds_m, def_m, m1)
        } else {
            let cins = def_m.get(xa_air_v_op_arg1(nth(0, tas)));
            let cop = (if cins.is_none() { "" } else { xa_air_inst_op(cins).to_string() });
            let cas = (if cins.is_none() { None } else { xa_air_inst_args(cins) });
            let tb = bi.get((xa_air_v_op_arg1(nth(1, tas))).to_string());
            let fb = bi.get((xa_air_v_op_arg1(nth(2, tas))).to_string());
            let m2 = if ((cop == "l.ult") &&
                    (xa_list_len(cas) == 2) &&
                    al_truthy(&(xa_air_r17sf_sole_edge_p(b, tb, fb, preds_m))) &&
                    al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) &&
                    al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i")) &&
                    al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, cas))))) &&
                    (xa_air_v_op_arg1(nth(1, cas)) >= 0) &&
                    (xa_air_v_op_arg1(nth(1, cas)) <= 67108864)) {
                map_put(m1, xa_air_v_op_arg1(nth(0, cas)), cons(cons(tb, xa_air_v_op_arg1(nth(1, cas))), m1.get(xa_air_v_op_arg1(nth(0, cas)))))
            } else {
                m1
            };
            xa_air_r17sf_scan_nn(blks, al_wrap((b + 1)), nb, bi, preds_m, def_m, m2)
        }
    }
}

/// Second pass over multi-predecessor join blocks `b`: if EVERY predecessor of `b` proves `x in [0, C_p)` for some
/// `l.ult x C` targeting `b`, add `(cons b max(C_p))` to `nn-m`!
// local
fn xa_air_r17sf_scan_nn_joins(blks: Vec<Val>, b: i64, nb: i64, bi: Val, preds_m: Val, def_m: Val, idom: Val, m: Val) -> Val {
    if (b >= nb) {
        xa_air_r19_nn_bparams(blks, nb, bi, preds_m, def_m, idom, m, 3)
    } else {
        let blk = al_vec_ref(blks, b);
        let tm = xa_air_blk_term(blk);
        let tas = (if tm.is_none() { None } else { xa_air_term_args(tm) });
        let m1 = if ((!tm.is_none()) &&
                (xa_air_term_op(tm).to_string() == "br") &&
                (xa_list_len(tas) == 3) &&
                al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) &&
                al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) &&
                al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref"))) {
            {
                let cins = def_m.get(xa_air_v_op_arg1(nth(0, tas)));
                let cas = if ((!cins.is_none()) && (xa_air_inst_op(cins).to_string() == "l.ult")) {
                    xa_air_inst_args(cins)
                } else {
                    None
                };
                let tb = bi.get((xa_air_v_op_arg1(nth(1, tas))).to_string());
                let ps = (if ((!tb.is_none()) && (tb > 0)) { preds_m.get(tb) } else { None });
                if ((xa_list_len(cas) == 2) &&
                    al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) &&
                    pairp(ps) &&
                    pairp(tail(ps))) {
                    let xnm = xa_air_v_op_arg1(nth(0, cas));
                    let hl = xa_air_r17sf_all_preds_lim(ps, tb, xnm, blks, bi, def_m, m, idom, nb, 0);
                    if (hl > 0) {
                        map_put(m, xnm, cons(cons(tb, hl), m.get(xnm)))
                    } else {
                        m
                    }
                } else {
                    m
                }
            }
        } else {
            m
        };
        xa_air_r17sf_scan_nn_joins(blks, al_wrap((b + 1)), nb, bi, preds_m, def_m, idom, m1)
    }
}

/// Return tight proven upper bound `hi <= 67108864` (with `0 <= v <= hi`) at block `cur`, or `-1` if unproven!
pub fn xa_air_r17sf_dom_ub(bs: Val, cur: i64, idom: Val, nb: i64, best: i64) -> i64 {
    if bs.is_none() {
        best
    } else if al_eq(bs, true) {
        67108864
    } else {
        let pr = head(bs);
        let tb = head(pr);
        let lim = al_wrap((tail(pr) - 1));
        let nbest = if ((lim >= 0) && al_truthy(&(xa_air_r1_dom_p(tb, cur, idom, nb))) && ((best < 0) || (lim < best))) {
            lim
        } else {
            best
        };
        xa_air_r17sf_dom_ub(tail(bs), cur, idom, nb, nbest)
    }
}

/// Return proven upper bound `ub >= 0` (`0 <= v <= ub < 2^30`) at block `cur`, or `-1` if unproven.
/// Tail-recursive upper bound for `i64` `v` at `cur` via `(u << sh) + add-c`: requires `i64` width on every link and
/// enforces `<= 2^30` (`1073741824`) so `4 * idx + d` can never wrap 32-bit or 64-bit address arithmetic.
/// Strict tail-recursive worklist computing proven inclusive upper bound `0 <= v <= ub` at block `cur`,
/// walking through `l.shl`, `l.sar`/`l.shr`/`l.lshr`, `l.add` by non-negative imm, `l.select`, and non-negative imms.
/// Each work item is `(list op sh-l sh-r add-c depth)` evaluating `(((ub(op) >> sh-r) << sh-l) + add-c)`.
// local
fn xa_air_r17sf_ub_wl(wl: Val, cur: i64, vt: Val, nn_m: Val, def_m: Val, idom: Val, nb: i64, acc: i64) -> i64 {
    if wl.is_none() {
        acc
    } else {
        let it = head(wl);
        let op = nth(0, it);
        let shl = nth(1, it);
        let shr = nth(2, it);
        let addc = nth(3, it);
        let dp = nth(4, it);
        let tg = xa_air_v_op_tag(op);
        if ((dp <= 0) || (shl > 8) || (shr > 16) || (addc > 1048576)) {
            -1
        } else if (al_eq(tg, sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(op)))) &&
            (xa_air_v_op_arg1(op) >= 0) &&
            (xa_air_v_op_arg1(op) <= 67108864)) {
            let u0 = (xa_air_v_op_arg1(op) >> (shr & 63));
            let res = al_wrap((al_wrap((u0 << (shl & 63))) + addc));
            if (res > 1073741824) {
                -1
            } else {
                xa_air_r17sf_ub_wl(tail(wl), cur, vt, nn_m, def_m, idom, nb, (if (res > acc) { res } else { acc }))
            }
        } else if (!(al_eq(tg, sym("var")))) {
            -1
        } else {
            let v = xa_air_v_op_arg1(op);
            if (!((xa_air_v_op_type(op, vt)).to_string() == "i64")) {
                -1
            } else if nn_m.contains_key(v) {
                let ub = xa_air_r17sf_dom_ub(nn_m.get(v), cur, idom, nb, -1);
                if ((ub < 0) || (ub > 67108864)) {
                    -1
                } else {
                    let res = al_wrap((al_wrap(((ub >> (shr & 63)) << (shl & 63))) + addc));
                    if (res > 1073741824) {
                        -1
                    } else {
                        xa_air_r17sf_ub_wl(tail(wl), cur, vt, nn_m, def_m, idom, nb, (if (res > acc) { res } else { acc }))
                    }
                }
            } else {
                let ins = def_m.get(v);
                let iop = (if ins.is_none() { "" } else { xa_air_inst_op(ins).to_string() });
                let as_ = (if ins.is_none() { None } else { xa_air_inst_args(ins) });
                if ((iop == "l.shl") &&
                    (shr == 0) &&
                    (xa_list_len(as_) == 2) &&
                    al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                    al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
                    al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))) &&
                    (xa_air_v_op_arg1(nth(1, as_)) >= 0) &&
                    (xa_air_v_op_arg1(nth(1, as_)) <= 3)) {
                    xa_air_r17sf_ub_wl(cons(
                        vec![nth(0, as_), al_wrap((shl + xa_air_v_op_arg1(nth(1, as_)))), 0, addc, al_wrap((dp - 1))],
                        tail(wl)
                    ), cur, vt, nn_m, def_m, idom, nb, acc)
                } else if (((iop == "l.sar") || (iop == "l.shr") || (iop == "l.lshr")) &&
                    (xa_list_len(as_) == 2) &&
                    al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                    al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
                    al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))) &&
                    (xa_air_v_op_arg1(nth(1, as_)) >= 0) &&
                    (xa_air_v_op_arg1(nth(1, as_)) <= 16)) {
                    xa_air_r17sf_ub_wl(cons(
                        vec![nth(0, as_), shl, al_wrap((shr + xa_air_v_op_arg1(nth(1, as_)))), addc, al_wrap((dp - 1))],
                        tail(wl)
                    ), cur, vt, nn_m, def_m, idom, nb, acc)
                } else if ((iop == "l.select") && (xa_list_len(as_) == 3)) {
                    xa_air_r17sf_ub_wl(cons(
                        vec![nth(1, as_), shl, shr, addc, al_wrap((dp - 1))],
                        cons(vec![nth(2, as_), shl, shr, addc, al_wrap((dp - 1))], tail(wl))
                    ), cur, vt, nn_m, def_m, idom, nb, acc)
                } else if ((iop == "l.add") &&
                    (shr == 0) &&
                    (xa_list_len(as_) == 2) &&
                    al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                    al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
                    al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))) &&
                    (xa_air_v_op_arg1(nth(1, as_)) >= 0) &&
                    (xa_air_v_op_arg1(nth(1, as_)) <= 1024)) {
                    xa_air_r17sf_ub_wl(cons(
                        vec![
                            nth(0, as_),
                            shl,
                            0,
                            al_wrap((addc + al_wrap((xa_air_v_op_arg1(nth(1, as_)) << (shl & 63))))),
                            al_wrap((dp - 1))
                        ],
                        tail(wl)
                    ), cur, vt, nn_m, def_m, idom, nb, acc)
                } else {
                    -1
                }
            }
        }
    }
}

// local
fn xa_air_r17sf_ub_at(v: String, cur: i64, vt: Val, nn_m: Val, def_m: Val, idom: Val, nb: i64, depth: i64, sh: i64, add_c: i64) -> i64 {
    xa_air_r17sf_ub_wl(vec![vec![vec![sym("var"), v], sh, 0, add_c, depth]], cur, vt, nn_m, def_m, idom, nb, -1)
}

// local
fn xa_air_r17sf_nn_at_p(v: String, cur: i64, vt: Val, nn_m: Val, def_m: Val, idom: Val, nb: i64, depth: i64) -> bool {
    (xa_air_r17sf_ub_at(v, cur, vt, nn_m, def_m, idom, nb, depth, 0, 0) >= 0)
}

/// Kill `ents` (`(list base idx d val)`) on a constant-offset `(l.store T base o _)` ONLY if it may overlap!
/// Contract (matches `xa_air_lower_tvec.aln:383`, `xa_air_verify.aln:943`, `xa_air_opt_r3.aln:1406`): in Alien AIR-L,
/// `l.store`/`l.storex` are non-volatile, non-trapping raw stores onto already-verified RW GC-heap objects (frozen/readonly
/// checks run via header bit tests or `call.rt` BEFORE lowering to `l.store`/`l.storex`, and `imm-data` is statically rejected).
// local
fn xa_air_r17sf_kill_st(ents: Val, bstr: String, o: i64, sz: i64, cur: i64, vt: Val, nn_m: Val, def_m: Val, idom: Val, blks: Vec<Val>, nb: i64, acc: Val) -> Val {
    if ents.is_none() {
        reverse(acc)
    } else {
        let e = head(ents);
        let eb = nth(0, e);
        let ei = nth(1, e);
        let ed = nth(2, e);
        let disj = if (eb == bstr) {
            if ei.is_none() {
                if (o >= 0) {
                    if (ed >= 0) {
                        (if (o <= ed) { (al_wrap((ed - o)) >= sz) } else { (al_wrap((o - ed)) >= 4) })
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                al_or(
                    if (o >= 0) {
                        if (o <= ed) {
                            if (al_wrap((ed - o)) >= sz) {
                                xa_air_r17sf_nn_at_p(ei, cur, vt, nn_m, def_m, idom, nb, 4)
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    },
                    || (if (sz == 4) { xa_air_r17sp_stride_disj_p(ei, ed, o, def_m, blks, nb) } else { None })
                )
            }
        } else {
            None
        };
        xa_air_r17sf_kill_st(tail(ents), bstr, o, sz, cur, vt, nn_m, def_m, idom, blks, nb, (if al_truthy(&(disj)) { cons(e, acc) } else { acc }))
    }
}

// local
fn xa_air_r17sf_find(ents: Val, base: String, idx: Val, d: i64) -> Val {
    if ents.is_none() {
        None
    } else if ((nth(0, head(ents)) == base) && (nth(1, head(ents)) == idx) && (nth(2, head(ents)) == d)) {
        head(ents)
    } else {
        xa_air_r17sf_find(tail(ents), base, idx, d)
    }
}

/// Keep `(base, idx, d)` entries disjoint from `(l.storex i32 base2 idx2 4 d2 _)`:
/// identical `base` & `idx` with `|d2 - d| >= 4` (overflow-safe ordered subtraction on non-negative fixnums!) cannot overlap.
// local
fn xa_air_r17sf_kill_stx(ents: Val, bstr: String, istr: String, d2: i64, cur: i64, vt: Val, nn_m: Val, def_m: Val, idom: Val, blks: Vec<Val>, nb: i64, acc: Val) -> Val {
    if ents.is_none() {
        reverse(acc)
    } else {
        let e = head(ents);
        let eb = nth(0, e);
        let ei = nth(1, e);
        let ed = nth(2, e);
        let disj = if (eb == bstr) {
            if ei.is_none() {
                al_or(
                    if (ed >= 0) {
                        if (ed <= d2) {
                            if (al_wrap((d2 - ed)) >= 4) {
                                xa_air_r17sf_nn_at_p(istr, cur, vt, nn_m, def_m, idom, nb, 4)
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    },
                    || xa_air_r17sp_stride_disj_p(istr, d2, ed, def_m, blks, nb)
                )
            } else {
                if (ei == istr) {
                    if (d2 >= 0) {
                        if (ed >= 0) {
                            (if (d2 <= ed) { (al_wrap((ed - d2)) >= 4) } else { (al_wrap((d2 - ed)) >= 4) })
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
        xa_air_r17sf_kill_stx(tail(ents), bstr, istr, d2, cur, vt, nn_m, def_m, idom, blks, nb, (if al_truthy(&(disj)) { cons(e, acc) } else { acc }))
    }
}

// local
fn xa_air_r17sf_fwd_iv(iv: Vec<Val>, i: i64, n: i64, cur: i64, vt: Val, nn_m: Val, def_m: Val, idom: Val, blks: Vec<Val>, nb: i64, ents: Val, sub_m: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        vec![(if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { iv }), sub_m, chg, ents]
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        if ((op == "l.loadx") &&
            (xa_list_len(as_) == 5) &&
            xa_air_inst_attrs(ins).is_none() &&
            xa_air_inst_facts(ins).is_none() &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
            ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i32") &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            (al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")) ||
                (al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) &&
                    al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(2, as_))))) &&
                    (xa_air_v_op_arg1(nth(2, as_)) >= 0) &&
                    (xa_air_v_op_arg1(nth(2, as_)) <= 16777216))) &&
            al_eq(xa_air_v_op_tag(nth(3, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(3, as_)) == 4) &&
            al_eq(xa_air_v_op_tag(nth(4, as_)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(4, as_))))) &&
            (xa_air_v_op_arg1(nth(4, as_)) >= 0) &&
            pairp(xa_air_inst_dsts(ins)) &&
            tail(xa_air_inst_dsts(ins)).is_none()) {
            let base = xa_air_v_op_arg1(nth(1, as_));
            let is_c = al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i"));
            let idx = (if al_truthy(&(is_c)) { None } else { xa_air_v_op_arg1(nth(2, as_)) });
            let d = if al_truthy(&(is_c)) {
                al_wrap((xa_air_v_op_arg1(nth(4, as_)) + al_wrap((4 * xa_air_v_op_arg1(nth(2, as_))))))
            } else {
                xa_air_v_op_arg1(nth(4, as_))
            };
            let dnm = xa_air_v_dst_name(head(xa_air_inst_dsts(ins)));
            let hit = xa_air_r17sf_find(ents, base, idx, d);
            if (!hit.is_none()) {
                xa_air_r17sf_fwd_iv(iv, al_wrap((i + 1)), n, cur, vt, nn_m, def_m, idom, blks, nb, ents, map_put(sub_m, dnm, nth(3, hit)), acc, true)
            } else {
                let nins = if al_truthy(&(is_c)) {
                    xa_air_mk_inst(
                        xa_air_inst_dsts(ins),
                        "l.load",
                        vec![vec![sym("imm-type"), "i32"], nth(1, as_), vec![sym("imm-i"), d]],
                        None,
                        xa_air_inst_src(ins),
                        None
                    )
                } else {
                    ins
                };
                xa_air_r17sf_fwd_iv(iv, al_wrap((i + 1)), n, cur, vt, nn_m, def_m, idom, blks, nb, cons(vec![base, idx, d, vec![sym("var"), dnm]], ents), sub_m, cons(nins, acc), (if al_truthy(&(chg)) { chg } else { is_c }))
            }
        } else if ((op == "l.storex") &&
            (xa_list_len(as_) == 6) &&
            xa_air_inst_attrs(ins).is_none() &&
            xa_air_inst_facts(ins).is_none() &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
            ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i32") &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(3, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(3, as_)) == 4) &&
            al_eq(xa_air_v_op_tag(nth(4, as_)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(4, as_))))) &&
            (xa_air_v_op_arg1(nth(4, as_)) >= 0) &&
            al_eq(xa_air_v_op_tag(nth(5, as_)), sym("var")) &&
            ((xa_air_v_op_type(nth(5, as_), vt)).to_string() == "i32")) {
            let base = xa_air_v_op_arg1(nth(1, as_));
            let idx = xa_air_v_op_arg1(nth(2, as_));
            let d = xa_air_v_op_arg1(nth(4, as_));
            let vop = nth(5, as_);
            let hit = xa_air_r17sf_find(ents, base, idx, d);
            if ((!hit.is_none()) && (nth(3, hit) == vop)) {
                xa_air_r17sf_fwd_iv(iv, al_wrap((i + 1)), n, cur, vt, nn_m, def_m, idom, blks, nb, ents, sub_m, acc, true)
            } else {
                xa_air_r17sf_fwd_iv(iv, al_wrap((i + 1)), n, cur, vt, nn_m, def_m, idom, blks, nb, cons(
                    vec![base, idx, d, vop],
                    xa_air_r17sf_kill_stx(ents, base, idx, d, cur, vt, nn_m, def_m, idom, blks, nb, None)
                ), sub_m, cons(ins, acc), chg)
            }
        } else if ((op == "l.store") &&
            (xa_list_len(as_) == 4) &&
            xa_air_inst_attrs(ins).is_none() &&
            xa_air_inst_facts(ins).is_none() &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(2, as_)))))) {
            let sz = xa_air_r2m_ty_sz(xa_air_v_op_arg1(nth(0, as_)));
            let bstr = xa_air_v_op_arg1(nth(1, as_));
            let off = xa_air_v_op_arg1(nth(2, as_));
            let e1 = if (sz > 0) {
                xa_air_r17sf_kill_st(ents, bstr, off, sz, cur, vt, nn_m, def_m, idom, blks, nb, None)
            } else {
                None
            };
            let e2 = if (((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i32") &&
                    (off >= 0) &&
                    al_eq(xa_air_v_op_tag(nth(3, as_)), sym("var")) &&
                    ((xa_air_v_op_type(nth(3, as_), vt)).to_string() == "i32")) {
                cons(vec![bstr, None, off, nth(3, as_)], e1)
            } else {
                e1
            };
            xa_air_r17sf_fwd_iv(iv, al_wrap((i + 1)), n, cur, vt, nn_m, def_m, idom, blks, nb, e2, sub_m, cons(ins, acc), chg)
        } else if ((op == "l.load") ||
            (op == "l.val.bits") ||
            (op == "l.fix.word") ||
            (op == "l.bitcast") ||
            (op == "l.add") ||
            (op == "l.sub") ||
            (op == "l.mul") ||
            (op == "l.sar") ||
            (op == "l.shl") ||
            (op == "l.sext") ||
            (op == "l.zext") ||
            (op == "l.trunc") ||
            (op == "l.and") ||
            (op == "l.or") ||
            (op == "l.xor") ||
            (op == "l.eq") ||
            (op == "l.ne") ||
            (op == "l.lt") ||
            (op == "l.le") ||
            (op == "l.gt") ||
            (op == "l.ge") ||
            (op == "l.ult") ||
            (op == "l.ule") ||
            (op == "l.select") ||
            (op == "h.const")) {
            xa_air_r17sf_fwd_iv(iv, al_wrap((i + 1)), n, cur, vt, nn_m, def_m, idom, blks, nb, ents, sub_m, cons(ins, acc), chg)
        } else {
            xa_air_r17sf_fwd_iv(iv, al_wrap((i + 1)), n, cur, vt, nn_m, def_m, idom, blks, nb, None, sub_m, cons(ins, acc), chg)
        }
    }
}

/// Intersect `ents` lists across all predecessors of `b`: keep `(base, idx, d, val)` iff every pred is in `out-m`
/// and carries that exact `(base, idx, d, val)` tuple!
// local
fn xa_air_r17sf_in_ents(e: Val, ents: Val) -> bool {
    if ents.is_none() {
        None
    } else if (head(ents) == e) {
        true
    } else {
        xa_air_r17sf_in_ents(e, tail(ents))
    }
}

// local
fn xa_air_r17sf_inter2(e1: Val, e2: Val, acc: Val) -> Val {
    if e1.is_none() {
        reverse(acc)
    } else {
        xa_air_r17sf_inter2(tail(e1), e2, (if al_truthy(&(xa_air_r17sf_in_ents(head(e1), e2))) { cons(head(e1), acc) } else { acc }))
    }
}

// local
fn xa_air_r17sf_merge_preds(ps: Val, blks: Vec<Val>, bnm: String, bps: Val, out_m: Val, cur: Val) -> Val {
    if ps.is_none() {
        cur
    } else if (!out_m.contains_key(head(ps))) {
        None
    } else {
        let pe = xa_air_r17sf_pred_ents(head(ps), blks, bnm, bps, out_m);
        if pe.is_none() {
            None
        } else {
            xa_air_r17sf_merge_preds(tail(ps), blks, bnm, bps, out_m, xa_air_r17sf_inter2(cur, pe, None))
        }
    }
}

/// Extend R17-2 `l.storex`/`l.loadx` forwarding across RPO dominator/join paths (exact phi-translated pred intersection).
// local
fn xa_air_r17sf_blks_rpo(rpo: Val, blks: Vec<Val>, preds_m: Val, vt: Val, nn_m: Val, def_m: Val, idom: Val, nb: i64, out_m: Val, sub_m: Val, edits: Val, chg: Val) -> Val {
    if rpo.is_none() {
        vec![xa_air_r2_apply_edits(blks, 0, nb, edits, None), sub_m, chg]
    } else {
        let b = head(rpo);
        let blk = al_vec_ref(blks, b);
        let iv = xa_air_blk_insts(blk);
        let bnm = xa_air_blk_name(blk).to_string();
        let bps = xa_air_blk_params(blk);
        let ps = preds_m.get(b);
        let in_ents = if ((b > 0) &&
                (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))))) &&
                pairp(ps) &&
                out_m.contains_key(head(ps))) {
            {
                let e0 = xa_air_r17sf_pred_ents(head(ps), blks, bnm, bps, out_m);
                if tail(ps).is_none() {
                    e0
                } else {
                    xa_air_r17sf_merge_preds(tail(ps), blks, bnm, bps, out_m, e0)
                }
            }
        } else {
            None
        };
        let r = xa_air_r17sf_fwd_iv(iv, 0, iv.len(), b, vt, nn_m, def_m, idom, blks, nb, in_ents, HashMap::new(), None, None);
        let bchg = nth(2, r);
        let edits1 = if al_truthy(&(bchg)) {
            map_put(edits, b, xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                nth(0, r),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            ))
        } else {
            edits
        };
        let sm1 = if ((nth(1, r)).len() == 0) {
            sub_m
        } else {
            xa_air_r2m_merge_map(map_keys(nth(1, r)), nth(1, r), sub_m)
        };
        xa_air_r17sf_blks_rpo(tail(rpo), blks, preds_m, vt, nn_m, def_m, idom, nb, map_put(out_m, b, nth(3, r)), sm1, edits1, (if al_truthy(&(chg)) { chg } else { bchg }))
    }
}

pub fn xa_air_opt_r17_storex_fwd_fn(fn_: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        let blks = xa_air_fn_blocks(fn_);
        let nb = blks.len();
        let vt = xa_air_fn_valtbl(fn_);
        let bi = xa_air_fn_blkidx(fn_);
        let pri = xa_air_opt_blks_pri(blks, bi);
        let preds_m = nth(0, pri);
        let rpo = nth(1, pri);
        let idom = nth(2, pri);
        if (!(xa_list_len(rpo) == nb)) {
            fn_
        } else {
            let def_m = nth(
                0,
                xa_air_r1_scan_blks(blks, 0, nb, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new())
            );
            let nn0 = xa_air_r17sf_scan_nn(blks, 0, nb, bi, preds_m, def_m, xa_air_r17sf_param_nn(xa_air_fn_params(fn_), HashMap::new()));
            let nn_m = xa_air_r17sf_scan_nn_joins(blks, 0, nb, bi, preds_m, def_m, idom, nn0);
            let r = xa_air_r17sf_blks_rpo(rpo, blks, preds_m, vt, nn_m, def_m, idom, nb, HashMap::new(), HashMap::new(), HashMap::new(), None);
            if (!(al_truthy(&(nth(2, r))))) {
                fn_
            } else {
                let sm0 = nth(1, r);
                let n0 = sm0.len();
                let sm = if (n0 == 0) {
                    sm0
                } else {
                    xa_air_r2m_flatten(map_keys(sm0), sm0, al_wrap((n0 + 2)), HashMap::new())
                };
                if (sm.is_none() || ((sm.len() > 0) && (!(al_truthy(&(xa_air_r2u_facts_clean_p(fn_, blks, sm))))))) {
                    fn_
                } else {
                    let b2 = if (sm.len() == 0) {
                        nth(0, r)
                    } else {
                        xa_air_opt_apply_subst_blks(nth(0, r), 0, nb, sm, None)
                    };
                    xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn_, b2))
                }
            }
        }
    }
}

/// True when `fn` param `nm` is an `i32-vec` with `(len-is L)` proving `[off, off + 4)` strictly inside `[11, 11+4*L)`.
// local
fn xa_air_r17sp_param_len(ps: Val, nm: String) -> i64 {
    if ps.is_none() {
        -1
    } else {
        let p = head(ps);
        if (!(xa_air_v_param_name(p) == nm)) {
            xa_air_r17sp_param_len(tail(ps), nm)
        } else if (xa_list_len(p) < 3) {
            -1
        } else {
            xa_air_r17sp_facts_i32len(nth(2, p), None, -1)
        }
    }
}

// local
fn xa_air_r17sp_facts_i32len(fs: Val, kind_ok: Val, ln: i64) -> i64 {
    if fs.is_none() {
        if al_truthy(&(kind_ok)) {
            ln
        } else {
            -1
        }
    } else {
        let f = head(fs);
        if (pairp(f) &&
            (head(f).to_string() == "kind") &&
            (xa_list_len(f) == 2) &&
            ((nth(1, f)).to_string() == "i32-vec")) {
            xa_air_r17sp_facts_i32len(tail(fs), true, ln)
        } else if (pairp(f) &&
            (head(f).to_string() == "len-is") &&
            (xa_list_len(f) == 2) &&
            al_truthy(&(xa_air_s3_fixnum_p(nth(1, f)))) &&
            (nth(1, f) > 0)) {
            xa_air_r17sp_facts_i32len(tail(fs), kind_ok, nth(1, f))
        } else {
            xa_air_r17sp_facts_i32len(tail(fs), kind_ok, ln)
        }
    }
}

/// Return proven `i32-vec` length of `base` if `base` is an `i32-vec` fn-param, block-param (at a block dominating
/// `hbid`), or inst with `(len-is L)` / `call.rt rt_b_i32_vec_make` strictly dominating `hbid` (`db != hbid`)!
// local
fn xa_air_r17sp_var_len(fn_: Val, blks: Vec<Val>, base: String, hbid: i64, vt: Val, def_m: Val, idom: Val, nb: i64) -> i64 {
    let pl = xa_air_r17sp_param_len(xa_air_fn_params(fn_), base);
    if (pl > 0) {
        pl
    } else {
        let ve = vt.get(base);
        let db = (if ve.is_none() { -1 } else { nth(3, ve) });
        if ((!numberp(db)) || (db < 0) || (!(al_truthy(&(xa_air_r1_dom_p(db, hbid, idom, nb)))))) {
            -1
        } else {
            let bpl = xa_air_r17sp_param_len(xa_air_blk_params(al_vec_ref(blks, db)), base);
            if (bpl > 0) {
                bpl
            } else if (db == hbid) {
                -1
            } else {
                let ins = def_m.get(base);
                if ins.is_none() {
                    -1
                } else {
                    let fl = xa_air_r17sp_facts_i32len(xa_air_inst_facts(ins), None, -1);
                    if (fl > 0) {
                        fl
                    } else {
                        let op = xa_air_inst_op(ins).to_string();
                        let as_ = xa_air_inst_args(ins);
                        if ((op == "call.rt") &&
                            (xa_list_len(as_) >= 2) &&
                            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-sym")) &&
                            ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "rt_b_i32_vec_make") &&
                            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))) {
                            let ci = def_m.get(xa_air_v_op_arg1(nth(1, as_)));
                            let cop = (if ci.is_none() { "" } else { xa_air_inst_op(ci).to_string() });
                            let cas = (if ci.is_none() { None } else { xa_air_inst_args(ci) });
                            if ((cop == "h.const") &&
                                (xa_list_len(cas) == 1) &&
                                al_eq(xa_air_v_op_tag(head(cas)), sym("imm-i")) &&
                                al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(head(cas))))) &&
                                (xa_air_v_op_arg1(head(cas)) > 0) &&
                                ((xa_air_v_op_arg1(head(cas)) & 7) == 0)) {
                                (xa_air_v_op_arg1(head(cas)) >> 3)
                            } else {
                                -1
                            }
                        } else {
                            -1
                        }
                    }
                }
            }
        }
    }
}

/// Overflow-safe byte-end (`11 + 4 * ln`) for `0 < ln <= 2^28` (`268435456`, so `end-b <= 2^30 + 11 << FIXNUM_MAX`).
// local
fn xa_air_r17sp_end_b(ln: i64) -> i64 {
    if ((ln > 0) && (ln <= 268435456)) {
        al_wrap((11 + al_wrap((4 * ln))))
    } else {
        -1
    }
}

/// Overflow-safe ordered-subtraction range check: `[o, o + sz) subset [11, end-b)`.
// local
fn xa_air_r17sp_range_ok_p(o: i64, sz: i64, end_b: i64) -> bool {
    ((end_b >= 15) && ((sz >= 1) && ((o >= 11) && ((o <= end_b) && (al_wrap((end_b - o)) >= sz)))))
}

// local
fn xa_air_r17sp_inbounds_at_p(fn_: Val, blks: Vec<Val>, base: String, off: i64, hbid: i64, vt: Val, def_m: Val, idom: Val, nb: i64) -> bool {
    xa_air_r17sp_range_ok_p(off, 4, xa_air_r17sp_end_b(xa_air_r17sp_var_len(fn_, blks, base, hbid, vt, def_m, idom, nb)))
}

/// Pure non-memory allowlist for `F` blocks (forbids calls, allocs, barriers, unknown side effects).
pub fn xa_air_r17sp_pure_op_p(op: String) -> bool {
    (
        (op == "l.val.bits") ||
        (
            (op == "l.fix.word") ||
            (
                (op == "l.bitcast") ||
                (
                    (op == "h.const") ||
                    (
                        (op == "l.add") ||
                        (
                            (op == "l.sub") ||
                            (
                                (op == "l.mul") ||
                                (
                                    (op == "l.sar") ||
                                    (
                                        (op == "l.shl") ||
                                        (
                                            (op == "l.shr") ||
                                            (
                                                (op == "l.lshr") ||
                                                (
                                                    (op == "l.sext") ||
                                                    (
                                                        (op == "l.zext") ||
                                                        (
                                                            (op == "l.trunc") ||
                                                            (
                                                                (op == "l.and") ||
                                                                (
                                                                    (op == "l.or") ||
                                                                    (
                                                                        (op == "l.xor") ||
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
                                                                                                            (
                                                                                                                (op == "l.uge") ||
                                                                                                                (
                                                                                                                    (op == "l.select") ||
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
                                                                                                                                            (op == "l.feq") ||
                                                                                                                                            (
                                                                                                                                                (op == "l.flt") ||
                                                                                                                                                (
                                                                                                                                                    (op == "l.fle") ||
                                                                                                                                                    (
                                                                                                                                                        (op == "l.fgt") ||
                                                                                                                                                        (
                                                                                                                                                            (op == "l.fge") ||
                                                                                                                                                            ((op == "l.i2f") || ((op == "l.f2i") || ((op == "l.fneg") || (op == "l.fabs"))))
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
}

/// True when SSA var `v` is proven a multiple of `1 << k` (`1 <= k <= 4`): either directly `(l.shl _ (i k))`,
/// or a block param whose every incoming edge passes `(l.shl _ (i k))` or itself!
// local
fn xa_air_r17sp_shl_k(v: String, def_m: Val, blks: Vec<Val>, nb: i64) -> i64 {
    let ins = def_m.get(v);
    let op = (if ins.is_none() { "" } else { xa_air_inst_op(ins).to_string() });
    let as_ = (if ins.is_none() { None } else { xa_air_inst_args(ins) });
    if ((op == "l.shl") &&
        (xa_list_len(as_) == 2) &&
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
        al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))) &&
        (xa_air_v_op_arg1(nth(1, as_)) >= 1) &&
        (xa_air_v_op_arg1(nth(1, as_)) <= 4)) {
        xa_air_v_op_arg1(nth(1, as_))
    } else {
        xa_air_r17sp_param_shl_k(blks, 0, nb, v, def_m)
    }
}

pub fn xa_air_r17sp_find_pidx(ps: Val, v: String, k: i64) -> i64 {
    if ps.is_none() {
        -1
    } else if (xa_air_v_param_name(head(ps)) == v) {
        k
    } else {
        xa_air_r17sp_find_pidx(tail(ps), v, al_wrap((k + 1)))
    }
}

// local
fn xa_air_r17sp_edge_shl(ops: Val, bnm: String, pidx: i64, v: String, def_m: Val, k: i64) -> i64 {
    if ops.is_none() {
        k
    } else {
        let a = head(ops);
        if (al_eq(xa_air_v_op_tag(a), sym("blk-ref")) && (xa_air_v_op_arg1(a).to_string() == bnm)) {
            let ea = xa_air_v_op_arg2(a);
            if (pidx >= xa_list_len(ea)) {
                -1
            } else {
                let ev = nth(pidx, ea);
                if (!(al_eq(xa_air_v_op_tag(ev), sym("var")))) {
                    -1
                } else if (xa_air_v_op_arg1(ev) == v) {
                    xa_air_r17sp_edge_shl(tail(ops), bnm, pidx, v, def_m, k)
                } else {
                    let ins = def_m.get(xa_air_v_op_arg1(ev));
                    let op = (if ins.is_none() { "" } else { xa_air_inst_op(ins).to_string() });
                    let as_ = (if ins.is_none() { None } else { xa_air_inst_args(ins) });
                    if ((op == "l.shl") &&
                        (xa_list_len(as_) == 2) &&
                        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
                        al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))) &&
                        (xa_air_v_op_arg1(nth(1, as_)) >= 1) &&
                        (xa_air_v_op_arg1(nth(1, as_)) <= 4) &&
                        ((k == 0) || (k == xa_air_v_op_arg1(nth(1, as_))))) {
                        xa_air_r17sp_edge_shl(tail(ops), bnm, pidx, v, def_m, xa_air_v_op_arg1(nth(1, as_)))
                    } else {
                        -1
                    }
                }
            }
        } else if al_eq(xa_air_v_op_tag(a), sym("sw-arm")) {
            xa_air_r17sp_edge_shl(cons(nth(2, a), tail(ops)), bnm, pidx, v, def_m, k)
        } else {
            xa_air_r17sp_edge_shl(tail(ops), bnm, pidx, v, def_m, k)
        }
    }
}

// local
fn xa_air_r17sp_all_edges_shl(blks: Vec<Val>, b: i64, nb: i64, bnm: String, pidx: i64, v: String, def_m: Val, k: i64) -> i64 {
    if (b >= nb) {
        k
    } else {
        let tm = xa_air_blk_term(al_vec_ref(blks, b));
        let k1 = if tm.is_none() {
            k
        } else {
            xa_air_r17sp_edge_shl(xa_air_term_args(tm), bnm, pidx, v, def_m, k)
        };
        if (k1 < 0) {
            -1
        } else {
            xa_air_r17sp_all_edges_shl(blks, al_wrap((b + 1)), nb, bnm, pidx, v, def_m, k1)
        }
    }
}

// local
fn xa_air_r17sp_param_shl_k(blks: Vec<Val>, b: i64, nb: i64, v: String, def_m: Val) -> i64 {
    if (b >= nb) {
        0
    } else {
        let blk = al_vec_ref(blks, b);
        let pidx = xa_air_r17sp_find_pidx(xa_air_blk_params(blk), v, 0);
        if (pidx < 0) {
            xa_air_r17sp_param_shl_k(blks, al_wrap((b + 1)), nb, v, def_m)
        } else if (b == 0) {
            0
        } else {
            let k = xa_air_r17sp_all_edges_shl(blks, 0, nb, xa_air_blk_name(blk).to_string(), pidx, v, def_m, 0);
            if (k > 0) {
                k
            } else {
                0
            }
        }
    }
}

/// Check if `idx` has a power-of-2 byte stride `4 << k` (`1 <= k <= 4`) proving `[xoff+4*idx, +4)` cannot overlap `[off, +4)`.
pub fn xa_air_r17sp_stride_disj_p(idx: String, xoff: i64, off: i64, def_m: Val, blks: Vec<Val>, nb: i64) -> bool {
    let k = xa_air_r17sp_shl_k(idx, def_m, blks, nb);
    if (k >= 1) {
        if (k <= 4) {
            {
                let s = al_wrap((4 << (k & 63)));
                let r = (al_wrap((xoff - off)) & al_wrap((s - 1)));
                ((r >= 4) && (r <= al_wrap((s - 4))))
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Check if `idx` is a counted inner-loop IV (`b > 0`, sole-edge guarded `gb`, `>= 1` `(i 0)` init edge, and every
/// `(l.add pnm st)` backedge dominated by `gb`) proving `0 <= idx <= max_iv < lim` with zero wraparound!
// local
fn xa_air_r17sp_iv_hi_map(blks: Vec<Val>, b: i64, nb: i64, bi: Val, preds_m: Val, def_m: Val, idom: Val, m: Val) -> Val {
    if (b >= nb) {
        m
    } else {
        let blk = al_vec_ref(blks, b);
        let ps = xa_air_blk_params(blk);
        let tm = xa_air_blk_term(blk);
        let tas = (if tm.is_none() { None } else { xa_air_term_args(tm) });
        if ((b == 0) ||
            ps.is_none() ||
            tm.is_none() ||
            (!(xa_air_term_op(tm).to_string() == "br")) ||
            (!(xa_list_len(tas) == 3)) ||
            (!(al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")))) ||
            (!(al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")))) ||
            (!(al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref"))))) {
            xa_air_r17sp_iv_hi_map(blks, al_wrap((b + 1)), nb, bi, preds_m, def_m, idom, m)
        } else {
            let p0 = head(ps);
            let pnm = xa_air_v_param_name(p0);
            let cins = def_m.get(xa_air_v_op_arg1(nth(0, tas)));
            let cop = (if cins.is_none() { "" } else { xa_air_inst_op(cins).to_string() });
            let cas = (if cins.is_none() { None } else { xa_air_inst_args(cins) });
            let tb = bi.get((xa_air_v_op_arg1(nth(1, tas))).to_string());
            let fb = bi.get((xa_air_v_op_arg1(nth(2, tas))).to_string());
            let is_ge = (if (cop == "l.ge") { xa_air_r17sf_sole_edge_p(b, fb, tb, preds_m) } else { None });
            let is_lt = (if (cop == "l.lt") { xa_air_r17sf_sole_edge_p(b, tb, fb, preds_m) } else { None });
            let gb = (if al_truthy(&(is_ge)) { fb } else { (if al_truthy(&(is_lt)) { tb } else { -1 }) });
            let m1 = if ((al_truthy(&(is_ge)) || al_truthy(&(is_lt))) &&
                    (xa_list_len(cas) == 2) &&
                    al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) &&
                    (xa_air_v_op_arg1(nth(0, cas)) == pnm) &&
                    al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i")) &&
                    al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, cas))))) &&
                    (xa_air_v_op_arg1(nth(1, cas)) > 0) &&
                    (xa_air_v_op_arg1(nth(1, cas)) <= 1048576)) {
                {
                    let sr = xa_air_r17sp_param_step(blks, 0, nb, xa_air_blk_name(blk).to_string(), pnm, gb, def_m, idom, 0, None);
                    if ((head(sr) > 0) && al_truthy(&(tail(sr)))) {
                        let mx = al_wrap((head(sr) * al_div(al_wrap((xa_air_v_op_arg1(nth(1, cas)) - 1)), head(sr))));
                        map_put(m, pnm, cons(gb, mx))
                    } else {
                        m
                    }
                }
            } else {
                m
            };
            xa_air_r17sp_iv_hi_map(blks, al_wrap((b + 1)), nb, bi, preds_m, def_m, idom, m1)
        }
    }
}

/// Verify every incoming edge to param 0 of `hnm` passes either `(i 0)` or `(l.add pnm (i st))` from a block `src`
/// dominated by the `< lim` target `gb` (preventing unguarded increment wraparound!), returning `(cons st has-init0)`.
// local
fn xa_air_r17sp_edge_step(ops: Val, src: i64, hnm: String, pnm: String, gb: i64, def_m: Val, idom: Val, nb: i64, st: i64, hi0: Val) -> Val {
    if ops.is_none() {
        cons(st, hi0)
    } else {
        let a = head(ops);
        if (al_eq(xa_air_v_op_tag(a), sym("blk-ref")) && (xa_air_v_op_arg1(a).to_string() == hnm)) {
            let ea = xa_air_v_op_arg2(a);
            if ea.is_none() {
                cons(-1, None)
            } else {
                let v0 = head(ea);
                let tg = xa_air_v_op_tag(v0);
                if (al_eq(tg, sym("imm-i")) && (xa_air_v_op_arg1(v0) == 0)) {
                    xa_air_r17sp_edge_step(tail(ops), src, hnm, pnm, gb, def_m, idom, nb, st, true)
                } else if (al_eq(tg, sym("var")) && al_truthy(&(xa_air_r1_dom_p(gb, src, idom, nb)))) {
                    let ins = def_m.get(xa_air_v_op_arg1(v0));
                    let op = (if ins.is_none() { "" } else { xa_air_inst_op(ins).to_string() });
                    let as_ = (if ins.is_none() { None } else { xa_air_inst_args(ins) });
                    if ((op == "l.add") &&
                        (xa_list_len(as_) == 2) &&
                        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                        (xa_air_v_op_arg1(nth(0, as_)) == pnm) &&
                        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
                        al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))) &&
                        (xa_air_v_op_arg1(nth(1, as_)) > 0) &&
                        (xa_air_v_op_arg1(nth(1, as_)) <= 64) &&
                        ((st == 0) || (st == xa_air_v_op_arg1(nth(1, as_))))) {
                        xa_air_r17sp_edge_step(tail(ops), src, hnm, pnm, gb, def_m, idom, nb, xa_air_v_op_arg1(nth(1, as_)), hi0)
                    } else {
                        cons(-1, None)
                    }
                } else {
                    cons(-1, None)
                }
            }
        } else if al_eq(xa_air_v_op_tag(a), sym("sw-arm")) {
            xa_air_r17sp_edge_step(cons(nth(2, a), tail(ops)), src, hnm, pnm, gb, def_m, idom, nb, st, hi0)
        } else {
            xa_air_r17sp_edge_step(tail(ops), src, hnm, pnm, gb, def_m, idom, nb, st, hi0)
        }
    }
}

// local
fn xa_air_r17sp_param_step(blks: Vec<Val>, b: i64, nb: i64, hnm: String, pnm: String, gb: i64, def_m: Val, idom: Val, st: i64, hi0: Val) -> Val {
    if (b >= nb) {
        cons(st, hi0)
    } else {
        let tm = xa_air_blk_term(al_vec_ref(blks, b));
        let r1 = if tm.is_none() {
            cons(st, hi0)
        } else {
            xa_air_r17sp_edge_step(xa_air_term_args(tm), b, hnm, pnm, gb, def_m, idom, nb, st, hi0)
        };
        if (head(r1) < 0) {
            r1
        } else {
            xa_air_r17sp_param_step(blks, al_wrap((b + 1)), nb, hnm, pnm, gb, def_m, idom, head(r1), tail(r1))
        }
    }
}

/// Unwrap affine constant offset `idx = (l.add idx0 (i c))` (or `(l.add (i c) idx0)`, `0 <= c <= 65536`)
/// into `(cons idx0 (+ xo (* 4 c)))` when `idx0` is non-negative or strided, so `(l.loadx i32 b (l.add p*8 56) 4 11)`
/// exposes its exact effective byte offset `11 + 4*56 = 235`!
// local
fn xa_air_r17sp_unwrap_idx(idx: String, xo: i64, def_m: Val, depth: i64) -> Val {
    if (depth <= 0) {
        cons(idx, xo)
    } else {
        let ins = def_m.get(idx);
        let op = (if ins.is_none() { "" } else { xa_air_inst_op(ins).to_string() });
        let as_ = (if ins.is_none() { None } else { xa_air_inst_args(ins) });
        if ((op == "l.add") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))) &&
            (xa_air_v_op_arg1(nth(1, as_)) >= 0) &&
            (xa_air_v_op_arg1(nth(1, as_)) <= 65536)) {
            xa_air_r17sp_unwrap_idx(xa_air_v_op_arg1(nth(0, as_)), al_wrap((xo + al_wrap((4 * xa_air_v_op_arg1(nth(1, as_)))))), def_m, al_wrap((depth - 1)))
        } else if ((op == "l.add") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-i")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(0, as_))))) &&
            (xa_air_v_op_arg1(nth(0, as_)) >= 0) &&
            (xa_air_v_op_arg1(nth(0, as_)) <= 65536)) {
            xa_air_r17sp_unwrap_idx(xa_air_v_op_arg1(nth(1, as_)), al_wrap((xo + al_wrap((4 * xa_air_v_op_arg1(nth(0, as_)))))), def_m, al_wrap((depth - 1)))
        } else {
            cons(idx, xo)
        }
    }
}

/// True when block `b` is eligible for hot region `F` of slot `(base, off)` with proven `base` length `blen`:
/// EVERY memory op inside `F` must be BOTH provably non-trapping (strictly within `[11, 11+4*blen)` or header
/// length `l.load i64 base 3`) AND provably disjoint from `[off, off+4)` (or exact `i32` access to `(base, off)`).
// local
fn xa_air_r17sp_blk_ok_iv(iv: Vec<Val>, i: i64, n: i64, b: i64, base: String, blen: i64, off: i64, vt: Val, nn_m: Val, add_nn_m: Val, hi_m: Val, def_m: Val, idom: Val, blks: Vec<Val>, nb: i64, st_cnt: i64) -> i64 {
    if (i >= n) {
        st_cnt
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let end_b = xa_air_r17sp_end_b(blen);
        if (!(al_truthy(&(xa_air_r17sp_range_ok_p(off, 4, end_b))))) {
            -1
        } else if al_truthy(&(xa_air_r17sp_pure_op_p(op))) {
            xa_air_r17sp_blk_ok_iv(iv, al_wrap((i + 1)), n, b, base, blen, off, vt, nn_m, add_nn_m, hi_m, def_m, idom, blks, nb, st_cnt)
        } else if (((op == "l.load") || (op == "l.store")) &&
            xa_air_inst_attrs(ins).is_none() &&
            (xa_list_len(as_) >= 3) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == base) &&
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(2, as_)))))) {
            let ty = (xa_air_v_op_arg1(nth(0, as_))).to_string();
            let o2 = xa_air_v_op_arg1(nth(2, as_));
            let sz = xa_air_r2m_ty_sz(xa_air_v_op_arg1(nth(0, as_)));
            let ib = if ((op == "l.load") && (o2 == 3) && (sz == 8)) {
                true
            } else {
                xa_air_r17sp_range_ok_p(o2, sz, end_b)
            };
            if (!al_truthy(&(ib))) {
                -1
            } else if ((ty == "i32") && (o2 == off)) {
                if (op == "l.load") {
                    if (xa_air_inst_facts(ins).is_none() &&
                        pairp(xa_air_inst_dsts(ins)) &&
                        tail(xa_air_inst_dsts(ins)).is_none()) {
                        xa_air_r17sp_blk_ok_iv(iv, al_wrap((i + 1)), n, b, base, blen, off, vt, nn_m, add_nn_m, hi_m, def_m, idom, blks, nb, st_cnt)
                    } else {
                        -1
                    }
                } else if ((xa_list_len(as_) == 4) &&
                    al_eq(xa_air_v_op_tag(nth(3, as_)), sym("var")) &&
                    ((xa_air_v_op_type(nth(3, as_), vt)).to_string() == "i32")) {
                    xa_air_r17sp_blk_ok_iv(iv, al_wrap((i + 1)), n, b, base, blen, off, vt, nn_m, add_nn_m, hi_m, def_m, idom, blks, nb, al_wrap((st_cnt + 1)))
                } else {
                    -1
                }
            } else if al_truthy(&((if (o2 <= off) { (al_wrap((off - o2)) >= sz) } else { (al_wrap((o2 - off)) >= 4) }))) {
                xa_air_r17sp_blk_ok_iv(iv, al_wrap((i + 1)), n, b, base, blen, off, vt, nn_m, add_nn_m, hi_m, def_m, idom, blks, nb, st_cnt)
            } else {
                -1
            }
        } else if (((op == "l.loadx") || (op == "l.storex")) &&
            xa_air_inst_attrs(ins).is_none() &&
            (xa_list_len(as_) >= 5) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
            ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i32") &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == base) &&
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(3, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(3, as_)) == 4) &&
            al_eq(xa_air_v_op_tag(nth(4, as_)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(4, as_))))) &&
            (xa_air_v_op_arg1(nth(4, as_)) >= 11) &&
            (xa_air_v_op_arg1(nth(4, as_)) <= 1048576)) {
            let idx0 = xa_air_v_op_arg1(nth(2, as_));
            let xo0 = xa_air_v_op_arg1(nth(4, as_));
            let uw = xa_air_r17sp_unwrap_idx(idx0, xo0, def_m, 2);
            let idx = head(uw);
            let xo = tail(uw);
            let ub = xa_air_r17sf_ub_at(idx, b, vt, nn_m, def_m, idom, nb, 5, 0, 0);
            let span_a = (if ((ub >= 0) && (ub <= 268435456)) { al_wrap((al_wrap((4 * ub)) + 4)) } else { -1 });
            let ok_a = if (span_a > 0) {
                if al_truthy(&(xa_air_r17sp_range_ok_p(xo, span_a, end_b))) {
                    if ((xo >= off) && (al_wrap((xo - off)) >= 4)) {
                        true
                    } else {
                        if ((xo <= off) && (al_wrap((off - xo)) >= span_a)) {
                            true
                        } else {
                            xa_air_r17sp_stride_disj_p(idx, xo, off, def_m, blks, nb)
                        }
                    }
                } else {
                    None
                }
            } else {
                None
            };
            let ok_b = if (!al_truthy(&(ok_a))) {
                if al_truthy(&(xa_air_r20_add_nn_inbounds_p(idx0, xo0, b, end_b, nn_m, add_nn_m, idom, nb))) {
                    xa_air_r17sp_stride_disj_p(idx0, xo0, off, def_m, blks, nb)
                } else {
                    None
                }
            } else {
                None
            };
            let ok_c = if hi_m.contains_key(idx0) {
                {
                    let hp = hi_m.get(idx0);
                    let hlim = tail(hp);
                    let span_c = (if ((hlim >= 0) && (hlim <= 268435456)) { al_wrap((al_wrap((4 * hlim)) + 4)) } else { -1 });
                    if al_truthy(&(xa_air_r1_dom_p(head(hp), b, idom, nb))) {
                        if (span_c > 0) {
                            if al_truthy(&(xa_air_r17sp_range_ok_p(xo0, span_c, end_b))) {
                                (
                                    ((xo0 <= off) && (al_wrap((off - xo0)) >= span_c)) ||
                                    ((xo0 >= off) && (al_wrap((xo0 - off)) >= 4))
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
                }
            } else {
                None
            };
            if (al_truthy(&(ok_a)) || al_truthy(&(ok_b)) || al_truthy(&(ok_c))) {
                xa_air_r17sp_blk_ok_iv(iv, al_wrap((i + 1)), n, b, base, blen, off, vt, nn_m, add_nn_m, hi_m, def_m, idom, blks, nb, st_cnt)
            } else {
                -1
            }
        } else {
            -1
        }
    }
}

// local
fn xa_air_r17sp_blk_term_ok_p(blk: Val) -> bool {
    let tm = xa_air_blk_term(blk);
    let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
    (
        (!tm.is_none()) &&
        (xa_air_term_attrs(tm).is_none() && ((top == "jump") || ((top == "br") || (top == "ret"))))
    )
}

// local
fn xa_air_r17sp_grow_f(wl: Val, blks: Vec<Val>, bi: Val, base: String, blen: i64, off: i64, vt: Val, nn_m: Val, add_nn_m: Val, hi_m: Val, def_m: Val, idom: Val, nb: i64, it: Val, fset: Val, st_tot: i64) -> Val {
    if wl.is_none() {
        cons(fset, st_tot)
    } else {
        let b = head(wl);
        if fset.contains_key(b) {
            xa_air_r17sp_grow_f(tail(wl), blks, bi, base, blen, off, vt, nn_m, add_nn_m, hi_m, def_m, idom, nb, it, fset, st_tot)
        } else {
            let blk = al_vec_ref(blks, b);
            let at = xa_air_blk_attrs(blk);
            let iv = xa_air_blk_insts(blk);
            let ok_h = if (!(al_truthy(&(xa_air_v_has_attr_p(at, "handler"))))) {
                if (!it.contains_key(xa_air_blk_name(blk).to_string())) {
                    xa_air_r17sp_blk_term_ok_p(blk)
                } else {
                    None
                }
            } else {
                None
            };
            let sc = if al_truthy(&(ok_h)) {
                xa_air_r17sp_blk_ok_iv(iv, 0, iv.len(), b, base, blen, off, vt, nn_m, add_nn_m, hi_m, def_m, idom, blks, nb, 0)
            } else {
                -1
            };
            if (sc < 0) {
                xa_air_r17sp_grow_f(tail(wl), blks, bi, base, blen, off, vt, nn_m, add_nn_m, hi_m, def_m, idom, nb, it, fset, st_tot)
            } else {
                let tgs = xa_air_r3db_targs(xa_air_term_args(xa_air_blk_term(blk)), bi, None);
                xa_air_r17sp_grow_f(xa_rev_prepend(tgs, tail(wl)), blks, bi, base, blen, off, vt, nn_m, add_nn_m, hi_m, def_m, idom, nb, it, map_put(fset, b, true), al_wrap((st_tot + sc)))
            }
        }
    }
}

/// Unordered `map-fold` predecessor pruning (zero `map-keys` sort across up to 256 rounds!).
// local
fn xa_air_r17sp_prune_h_fix(hbid: i64, preds_m: Val, fset: Val, rem: i64) -> Val {
    if (rem <= 0) {
        HashMap::new()
    } else {
        let nf = al_map_fold((|acc, b, _v| {
            if ((b == hbid) || al_truthy(&(xa_air_r17hl_all_in(preds_m.get(b), fset)))) {
                map_put(acc, b, true)
            } else {
                acc
            }
        }), HashMap::new(), fset);
        if (nf.len() == fset.len()) {
            fset
        } else {
            xa_air_r17sp_prune_h_fix(hbid, preds_m, nf, al_wrap((rem - 1)))
        }
    }
}

/// Verify `base` is loop-invariant on EVERY internal backedge to `hnm` inside `fset` when `bpidx >= 0`.
// local
fn xa_air_r17sp_be_base_ops(ops: Val, hnm: String, base: String, bpidx: i64) -> bool {
    if ops.is_none() {
        true
    } else {
        let a = head(ops);
        if (al_eq(xa_air_v_op_tag(a), sym("blk-ref")) && (xa_air_v_op_arg1(a).to_string() == hnm)) {
            let ea = xa_air_v_op_arg2(a);
            if ((bpidx < xa_list_len(ea)) && (nth(bpidx, ea) == vec![sym("var"), base])) {
                xa_air_r17sp_be_base_ops(tail(ops), hnm, base, bpidx)
            } else {
                None
            }
        } else if al_eq(xa_air_v_op_tag(a), sym("sw-arm")) {
            xa_air_r17sp_be_base_ops(cons(nth(2, a), tail(ops)), hnm, base, bpidx)
        } else {
            xa_air_r17sp_be_base_ops(tail(ops), hnm, base, bpidx)
        }
    }
}

// local
fn xa_air_r17sp_base_inv_p(ks: Val, blks: Vec<Val>, hnm: String, base: String, bpidx: i64) -> bool {
    if (ks.is_none() || (bpidx < 0)) {
        true
    } else {
        let tm = xa_air_blk_term(al_vec_ref(blks, head(ks)));
        if (tm.is_none() || al_truthy(&(xa_air_r17sp_be_base_ops(xa_air_term_args(tm), hnm, base, bpidx)))) {
            xa_air_r17sp_base_inv_p(tail(ks), blks, hnm, base, bpidx)
        } else {
            None
        }
    }
}

/// Count stores to `(base, off)` remaining inside pruned `fset` (excluding `ret` blocks) and verify a backedge to `hbid`!
// local
fn xa_air_r17sp_fset_stats(ks: Val, hbid: i64, blks: Vec<Val>, bi: Val, base: String, off: i64, st_c: i64, has_be: Val) -> Val {
    if ks.is_none() {
        cons(st_c, has_be)
    } else {
        let b = head(ks);
        let blk = al_vec_ref(blks, b);
        let iv = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
        let tgs = (if tm.is_none() { None } else { xa_air_r3db_targs(xa_air_term_args(tm), bi, None) });
        let be1 = (if al_truthy(&(has_be)) { has_be } else { xa_air_r17sp_mem_i(tgs, hbid) });
        let sc1 = (if (top == "ret") { st_c } else { xa_air_r17sp_count_st(iv, 0, iv.len(), base, off, st_c) });
        xa_air_r17sp_fset_stats(tail(ks), hbid, blks, bi, base, off, sc1, be1)
    }
}

// local
fn xa_air_r17sp_mem_i(xs: Val, v: i64) -> bool {
    if xs.is_none() {
        None
    } else if (head(xs) == v) {
        true
    } else {
        xa_air_r17sp_mem_i(tail(xs), v)
    }
}

// local
fn xa_air_r17sp_count_st(iv: Vec<Val>, i: i64, n: i64, base: String, off: i64, c: i64) -> i64 {
    if (i >= n) {
        c
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let hit = (
            (op == "l.store") &&
            (
                (xa_list_len(as_) == 4) &&
                (
                    al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
                    (
                        ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i32") &&
                        (
                            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
                            (
                                (xa_air_v_op_arg1(nth(1, as_)) == base) &&
                                (al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) && (xa_air_v_op_arg1(nth(2, as_)) == off))
                            )
                        )
                    )
                )
            )
        );
        xa_air_r17sp_count_st(iv, al_wrap((i + 1)), n, base, off, (if al_truthy(&(hit)) { al_wrap((c + 1)) } else { c }))
    }
}

/// Collect candidate `(base . off)` pairs from all `(l.store i32 base (i off) v)` in non-ret blocks for header `hbid`.
// local
fn xa_air_r17sp_cands_iv(fn_: Val, blks: Vec<Val>, iv: Vec<Val>, i: i64, n: i64, hbid: i64, vt: Val, def_m: Val, idom: Val, nb: i64, done_m: Val, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        if ((op == "l.store") &&
            (xa_list_len(as_) == 4) &&
            xa_air_inst_attrs(ins).is_none() &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
            ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i32") &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(2, as_)))))) {
            let bstr = xa_air_v_op_arg1(nth(1, as_));
            let off = xa_air_v_op_arg1(nth(2, as_));
            let k = concat(bstr, concat(":", off.to_string()));
            if ((!done_m.contains_key(k)) &&
                al_truthy(&(xa_air_r17sp_inbounds_at_p(fn_, blks, bstr, off, hbid, vt, def_m, idom, nb)))) {
                xa_air_r17sp_cands_iv(fn_, blks, iv, al_wrap((i + 1)), n, hbid, vt, def_m, idom, nb, done_m, map_put(m, k, cons(bstr, off)))
            } else {
                xa_air_r17sp_cands_iv(fn_, blks, iv, al_wrap((i + 1)), n, hbid, vt, def_m, idom, nb, done_m, m)
            }
        } else {
            xa_air_r17sp_cands_iv(fn_, blks, iv, al_wrap((i + 1)), n, hbid, vt, def_m, idom, nb, done_m, m)
        }
    }
}

// local
fn xa_air_r17sp_cands(fn_: Val, blks: Vec<Val>, b: i64, nb: i64, hbid: i64, vt: Val, def_m: Val, idom: Val, done_m: Val, m: Val) -> Val {
    if (b >= nb) {
        m
    } else {
        let blk = al_vec_ref(blks, b);
        let tm = xa_air_blk_term(blk);
        let is_ret = ((!tm.is_none()) && (xa_air_term_op(tm).to_string() == "ret"));
        xa_air_r17sp_cands(fn_, blks, al_wrap((b + 1)), nb, hbid, vt, def_m, idom, done_m, if al_truthy(&(is_ret)) {
            m
        } else {
            xa_air_r17sp_cands_iv(fn_, blks, xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len(), hbid, vt, def_m, idom, nb, done_m, m)
        })
    }
}

// local
fn xa_air_r17sp_fset_ok_p(fset: Val, hbid: i64, blks: Vec<Val>, bi: Val, hnm: String, base: String, bpidx: i64, off: i64) -> bool {
    if ((!fset.contains_key(hbid)) || (fset.len() > 2400)) {
        None
    } else {
        let ks = map_keys(fset);
        let inv_ok = xa_air_r17sp_base_inv_p(ks, blks, hnm, base, bpidx);
        let st = if al_truthy(&(inv_ok)) {
            xa_air_r17sp_fset_stats(ks, hbid, blks, bi, base, off, 0, None)
        } else {
            cons(0, None)
        };
        if al_truthy(&(inv_ok)) {
            (if al_truthy(&(tail(st))) { (head(st) >= 1) } else { None })
        } else {
            None
        }
    }
}

/// Pick first candidate `(base . off)` for loop header `hbid` whose pruned hot region `F` contains `hbid`,
/// keeps `base` loop-invariant across every backedge, has a backedge to `hbid`, and `>= 1` non-ret store!
// local
fn xa_air_r17sp_pick_h(fn_: Val, ks: Val, cm: Val, hbid: i64, blks: Vec<Val>, bi: Val, preds_m: Val, vt: Val, nn_m: Val, add_nn_m: Val, hi_m: Val, def_m: Val, idom: Val, nb: i64, it: Val) -> Val {
    if ks.is_none() {
        None
    } else {
        let pr = cm.get(head(ks));
        let base = head(pr);
        let off = tail(pr);
        let blen = xa_air_r17sp_var_len(fn_, blks, base, hbid, vt, def_m, idom, nb);
        let gr = if (blen > 0) {
            xa_air_r17sp_grow_f(vec![hbid], blks, bi, base, blen, off, vt, nn_m, add_nn_m, hi_m, def_m, idom, nb, it, HashMap::new(), 0)
        } else {
            cons(HashMap::new(), 0)
        };
        let f0 = head(gr);
        if ((!f0.contains_key(hbid)) || (tail(gr) <= 0)) {
            xa_air_r17sp_pick_h(fn_, tail(ks), cm, hbid, blks, bi, preds_m, vt, nn_m, add_nn_m, hi_m, def_m, idom, nb, it)
        } else {
            let f1 = xa_air_r17sp_prune_h_fix(hbid, preds_m, f0, 256);
            let hblk = al_vec_ref(blks, hbid);
            let hnm = xa_air_blk_name(hblk).to_string();
            let bpidx = xa_air_r17sp_find_pidx(xa_air_blk_params(hblk), base, 0);
            if al_truthy(&(xa_air_r17sp_fset_ok_p(f1, hbid, blks, bi, hnm, base, bpidx, off))) {
                vec![hbid, base, off, f1, head(ks)]
            } else {
                xa_air_r17sp_pick_h(fn_, tail(ks), cm, hbid, blks, bi, preds_m, vt, nn_m, add_nn_m, hi_m, def_m, idom, nb, it)
            }
        }
    }
}

/// Scan candidate loop headers (`hbid = 0` or any block with `"loop-header"` attr having `>= 1` predecessor).
// local
fn xa_air_r17sp_find_hdr(fn_: Val, blks: Vec<Val>, h: i64, nb: i64, bi: Val, preds_m: Val, vt: Val, nn_m: Val, add_nn_m: Val, hi_m: Val, def_m: Val, idom: Val, it: Val, done_m: Val) -> Val {
    if (h >= nb) {
        None
    } else {
        let blk = al_vec_ref(blks, h);
        let is_hdr = if pairp(preds_m.get(h)) {
            (if (h == 0) { true } else { xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "loop-header") })
        } else {
            None
        };
        if (!al_truthy(&(is_hdr))) {
            xa_air_r17sp_find_hdr(fn_, blks, al_wrap((h + 1)), nb, bi, preds_m, vt, nn_m, add_nn_m, hi_m, def_m, idom, it, done_m)
        } else {
            let cm = xa_air_r17sp_cands(fn_, blks, 0, nb, h, vt, def_m, idom, done_m, HashMap::new());
            let hit = if (cm.len() == 0) {
                None
            } else {
                xa_air_r17sp_pick_h(fn_, map_keys(cm), cm, h, blks, bi, preds_m, vt, nn_m, add_nn_m, hi_m, def_m, idom, nb, it)
            };
            if (!hit.is_none()) {
                hit
            } else {
                xa_air_r17sp_find_hdr(fn_, blks, al_wrap((h + 1)), nb, bi, preds_m, vt, nn_m, add_nn_m, hi_m, def_m, idom, it, done_m)
            }
        }
    }
}

/// Build fresh SSA param name for each block `b in F`.
// local
fn xa_air_r17sp_pnames(ks: Val, vt: Val, pnm_m: Val, taken: Val) -> Val {
    if ks.is_none() {
        cons(pnm_m, taken)
    } else {
        let b = head(ks);
        let nm = xa_air_opt_loop_fresh_blk("_r17sp_", "", b, vt, taken);
        xa_air_r17sp_pnames(tail(ks), vt, map_put(pnm_m, b, nm), map_put(taken, nm, true))
    }
}

/// Rewrite instructions of one block `b in F`: replace `(l.load i32 base off)` with `cur`, drop `(l.store i32 base off v)`
/// updating `cur` to `v` (resolving transitively through `sub-m`).
// local
fn xa_air_r17sp_rw_iv(iv: Vec<Val>, i: i64, n: i64, base: String, off: i64, cur: Val, sub_m: Val, acc: Val) -> Val {
    if (i >= n) {
        vec![xa_air_list_to_vec(reverse(acc)), cur, sub_m]
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        if ((op == "l.load") &&
            (xa_list_len(as_) == 3) &&
            xa_air_inst_attrs(ins).is_none() &&
            xa_air_inst_facts(ins).is_none() &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
            ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i32") &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == base) &&
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(2, as_)) == off) &&
            pairp(xa_air_inst_dsts(ins)) &&
            tail(xa_air_inst_dsts(ins)).is_none()) {
            let dnm = xa_air_v_dst_name(head(xa_air_inst_dsts(ins)));
            xa_air_r17sp_rw_iv(iv, al_wrap((i + 1)), n, base, off, cur, map_put(sub_m, dnm, cur), acc)
        } else if ((op == "l.store") &&
            (xa_list_len(as_) == 4) &&
            xa_air_inst_attrs(ins).is_none() &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
            ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i32") &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == base) &&
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(2, as_)) == off)) {
            let nv = xa_air_r17sp_res(nth(3, as_), sub_m, 16);
            xa_air_r17sp_rw_iv(iv, al_wrap((i + 1)), n, base, off, nv, sub_m, acc)
        } else {
            xa_air_r17sp_rw_iv(iv, al_wrap((i + 1)), n, base, off, cur, sub_m, cons(ins, acc))
        }
    }
}

// local
fn xa_air_r17sp_res(op: Val, sub_m: Val, fuel: i64) -> Val {
    if ((fuel <= 0) || (!(al_eq(xa_air_v_op_tag(op), sym("var"))))) {
        op
    } else {
        let v = xa_air_v_op_arg1(op);
        if sub_m.contains_key(v) {
            xa_air_r17sp_res(sub_m.get(v), sub_m, al_wrap((fuel - 1)))
        } else {
            op
        }
    }
}

/// Emit guarded writeback stub `(old = l.load i32 base off; br (l.ne cur old) wb_do orig)` so zero memory writes
/// ever occur on 0-trip / frozen / read-only paths where memory already holds `cur` (and `cur != old` implies
/// a store occurred in the loop, proving `base` writable; zero extra live register across the loop!).
// local
fn xa_air_r17sp_rw_ref(ref_: Val, b: i64, bi: Val, fset: Val, base: String, off: i64, cur: Val, vt: Val, taken: Val, stubs: Val) -> Val {
    let tnm = xa_air_v_op_arg1(ref_).to_string();
    let targs = xa_air_v_op_arg2(ref_);
    let ti = bi.get(tnm);
    if ((!ti.is_none()) && fset.contains_key(ti)) {
        vec![vec![sym("blk-ref"), tnm, xa_append_fast(targs, vec![cur])], taken, stubs]
    } else {
        let cnm = xa_air_opt_loop_fresh_blk("_r17wc_", "", b, vt, taken);
        let tk1 = map_put(taken, cnm, true);
        let snm = xa_air_opt_loop_fresh_blk("_r17wb_", "", b, vt, tk1);
        let tk2 = map_put(tk1, snm, true);
        let onm = xa_air_opt_loop_fresh_blk("_r17wo_", "", b, vt, tk2);
        let tk3 = map_put(tk2, onm, true);
        let dnm = xa_air_opt_loop_fresh_blk("_r17wd_", "", b, vt, tk3);
        let tk4 = map_put(tk3, dnm, true);
        let ld_old = xa_air_mk_inst(
            vec![vec![onm, "i32"]],
            "l.load",
            vec![vec![sym("imm-type"), "i32"], vec![sym("var"), base], vec![sym("imm-i"), off]],
            None,
            None,
            None
        );
        let cmp_ins = xa_air_mk_inst(vec![vec![dnm, "b1"]], "l.ne", vec![cur, vec![sym("var"), onm]], None, None, None);
        let st_ins = xa_air_mk_inst(
            None,
            "l.store",
            vec![vec![sym("imm-type"), "i32"], vec![sym("var"), base], vec![sym("imm-i"), off], cur],
            None,
            None,
            None
        );
        let cblk = xa_air_mk_blk(
            -1,
            cnm,
            None,
            xa_air_list_to_vec(vec![ld_old, cmp_ins]),
            xa_air_mk_term("br", vec![vec![sym("var"), dnm], vec![sym("blk-ref"), snm, None], ref_], None, None),
            vec!["cold"]
        );
        let sblk = xa_air_mk_blk(
            -1,
            snm,
            None,
            xa_air_list_to_vec(vec![st_ins]),
            xa_air_mk_term("jump", vec![ref_], None, None),
            vec!["cold"]
        );
        vec![vec![sym("blk-ref"), cnm, None], tk4, cons(sblk, cons(cblk, stubs))]
    }
}

/// Rewrite one `blk-ref` inside an external (outside-`F`) block `b`: if target is `hnm`, split edge with reload stub!
/// When `base-pidx >= 0` (`base` is param `base-pidx` of `hbid`), reload from `(nth base-pidx targs)` (valid in `b`!).
// local
fn xa_air_r17sp_rw_ext_ref(ref_: Val, b: i64, hnm: String, base: String, base_pidx: i64, off: i64, vt: Val, taken: Val, stubs: Val) -> Val {
    if (!(al_eq(xa_air_v_op_tag(ref_), sym("blk-ref")) && (xa_air_v_op_arg1(ref_).to_string() == hnm))) {
        vec![ref_, taken, stubs]
    } else {
        let targs = xa_air_v_op_arg2(ref_);
        let bop = if ((base_pidx >= 0) && (base_pidx < xa_list_len(targs))) {
            nth(base_pidx, targs)
        } else {
            vec![sym("var"), base]
        };
        let snm = xa_air_opt_loop_fresh_blk("_r17rl_", "", b, vt, taken);
        let vnm = xa_air_opt_loop_fresh_blk("_r17rv_", "", b, vt, map_put(taken, snm, true));
        let ld_ins = xa_air_mk_inst(
            vec![vec![vnm, "i32"]],
            "l.load",
            vec![vec![sym("imm-type"), "i32"], bop, vec![sym("imm-i"), off]],
            None,
            None,
            None
        );
        let sblk = xa_air_mk_blk(
            -1,
            snm,
            None,
            xa_air_list_to_vec(vec![ld_ins]),
            xa_air_mk_term(
                "jump",
                vec![vec![sym("blk-ref"), hnm, xa_append_fast(targs, vec![vec![sym("var"), vnm]])]],
                None,
                None
            ),
            (if (b == 0) { None } else { vec!["cold"] })
        );
        vec![
            vec![sym("blk-ref"), snm, None],
            map_put(map_put(taken, snm, true), vnm, true),
            cons(sblk, stubs)
        ]
    }
}

// local
fn xa_air_r17sp_rw_ext_ops(ops: Val, b: i64, hnm: String, base: String, base_pidx: i64, off: i64, vt: Val, taken: Val, stubs: Val, acc: Val) -> Val {
    if ops.is_none() {
        vec![reverse(acc), taken, stubs]
    } else {
        let a = head(ops);
        if al_eq(xa_air_v_op_tag(a), sym("blk-ref")) {
            let r = xa_air_r17sp_rw_ext_ref(a, b, hnm, base, base_pidx, off, vt, taken, stubs);
            xa_air_r17sp_rw_ext_ops(tail(ops), b, hnm, base, base_pidx, off, vt, nth(1, r), nth(2, r), cons(nth(0, r), acc))
        } else if al_eq(xa_air_v_op_tag(a), sym("sw-arm")) {
            let r = xa_air_r17sp_rw_ext_ref(nth(2, a), b, hnm, base, base_pidx, off, vt, taken, stubs);
            xa_air_r17sp_rw_ext_ops(tail(ops), b, hnm, base, base_pidx, off, vt, nth(1, r), nth(2, r), cons(vec![sym("sw-arm"), nth(1, a), nth(0, r)], acc))
        } else {
            xa_air_r17sp_rw_ext_ops(tail(ops), b, hnm, base, base_pidx, off, vt, taken, stubs, cons(a, acc))
        }
    }
}

/// Rewrite all blocks `0..nb-1` for promoted slot `(base, off)` across hot region `fset`.
/// Guarded exit writeback compares `cur` against current memory `(l.load i32 base off)` so zero stores occur on frozen/0-trip paths!
// local
fn xa_air_r17sp_rw_blks(blks: Vec<Val>, b: i64, nb: i64, bi: Val, fset: Val, hnm: String, base: String, base_pidx: i64, off: i64, pnm_m: Val, vt: Val, taken: Val, sub_m: Val, stubs: Val, acc: Val) -> Val {
    if (b >= nb) {
        vec![reverse(acc), sub_m, reverse(stubs), taken]
    } else {
        let blk = al_vec_ref(blks, b);
        let iv = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
        let tas = (if tm.is_none() { None } else { xa_air_term_args(tm) });
        if (!fset.contains_key(b)) {
            if tm.is_none() {
                xa_air_r17sp_rw_blks(blks, al_wrap((b + 1)), nb, bi, fset, hnm, base, base_pidx, off, pnm_m, vt, taken, sub_m, stubs, cons(blk, acc))
            } else {
                let er = xa_air_r17sp_rw_ext_ops(tas, b, hnm, base, base_pidx, off, vt, taken, stubs, None);
                let ntm = xa_air_mk_term(top, nth(0, er), xa_air_term_src(tm), xa_air_term_attrs(tm));
                let nblk = xa_air_mk_blk(b, xa_air_blk_name(blk), xa_air_blk_params(blk), iv, ntm, xa_air_blk_attrs(blk));
                xa_air_r17sp_rw_blks(blks, al_wrap((b + 1)), nb, bi, fset, hnm, base, base_pidx, off, pnm_m, vt, nth(1, er), sub_m, nth(2, er), cons(nblk, acc))
            }
        } else {
            let pnm = pnm_m.get(b);
            let nps = xa_append_fast(xa_air_blk_params(blk), vec![vec![pnm, "i32"]]);
            let ir = xa_air_r17sp_rw_iv(iv, 0, iv.len(), base, off, vec![sym("var"), pnm], sub_m, None);
            let niv0 = nth(0, ir);
            let cur = nth(1, ir);
            let sm1 = nth(2, ir);
            if (top == "ret") {
                let wbnm = xa_air_opt_loop_fresh_blk("_r17rw_", "", b, vt, taken);
                let tk1 = map_put(taken, wbnm, true);
                let rtnm = xa_air_opt_loop_fresh_blk("_r17rt_", "", b, vt, tk1);
                let tk2 = map_put(tk1, rtnm, true);
                let onm = xa_air_opt_loop_fresh_blk("_r17ro_", "", b, vt, tk2);
                let tk3 = map_put(tk2, onm, true);
                let dnm = xa_air_opt_loop_fresh_blk("_r17rd_", "", b, vt, tk3);
                let tk4 = map_put(tk3, dnm, true);
                let ld_old = xa_air_mk_inst(
                    vec![vec![onm, "i32"]],
                    "l.load",
                    vec![vec![sym("imm-type"), "i32"], vec![sym("var"), base], vec![sym("imm-i"), off]],
                    None,
                    None,
                    None
                );
                let cmp_ins = xa_air_mk_inst(vec![vec![dnm, "b1"]], "l.ne", vec![cur, vec![sym("var"), onm]], None, None, None);
                let st_ins = xa_air_mk_inst(
                    None,
                    "l.store",
                    vec![vec![sym("imm-type"), "i32"], vec![sym("var"), base], vec![sym("imm-i"), off], cur],
                    None,
                    None,
                    None
                );
                let niv = xa_air_list_to_vec(xa_append_fast(reverse(xa_air_opt_gvn_prefix(niv0, 0, niv0.len(), None)), vec![ld_old, cmp_ins]));
                let ntm = xa_air_mk_term(
                    "br",
                    vec![vec![sym("var"), dnm], vec![sym("blk-ref"), wbnm, None], vec![sym("blk-ref"), rtnm, None]],
                    None,
                    None
                );
                let nblk = xa_air_mk_blk(b, xa_air_blk_name(blk), nps, niv, ntm, xa_air_blk_attrs(blk));
                let wb_blk = xa_air_mk_blk(
                    -1,
                    wbnm,
                    None,
                    xa_air_list_to_vec(vec![st_ins]),
                    xa_air_mk_term("jump", vec![vec![sym("blk-ref"), rtnm, None]], None, None),
                    None
                );
                let rt_blk = xa_air_mk_blk(-1, rtnm, None, xa_air_list_to_vec(None), tm, None);
                xa_air_r17sp_rw_blks(blks, al_wrap((b + 1)), nb, bi, fset, hnm, base, base_pidx, off, pnm_m, vt, tk4, sm1, cons(rt_blk, cons(wb_blk, stubs)), cons(nblk, acc))
            } else if (top == "jump") {
                let rr = xa_air_r17sp_rw_ref(nth(0, tas), b, bi, fset, base, off, cur, vt, taken, stubs);
                let ntm = xa_air_mk_term("jump", vec![nth(0, rr)], xa_air_term_src(tm), xa_air_term_attrs(tm));
                let nblk = xa_air_mk_blk(b, xa_air_blk_name(blk), nps, niv0, ntm, xa_air_blk_attrs(blk));
                xa_air_r17sp_rw_blks(blks, al_wrap((b + 1)), nb, bi, fset, hnm, base, base_pidx, off, pnm_m, vt, nth(1, rr), sm1, nth(2, rr), cons(nblk, acc))
            } else {
                let r1 = xa_air_r17sp_rw_ref(nth(1, tas), b, bi, fset, base, off, cur, vt, taken, stubs);
                let r2 = xa_air_r17sp_rw_ref(nth(2, tas), b, bi, fset, base, off, cur, vt, nth(1, r1), nth(2, r1));
                let ntm = xa_air_mk_term(
                    "br",
                    vec![nth(0, tas), nth(0, r1), nth(0, r2)],
                    xa_air_term_src(tm),
                    xa_air_term_attrs(tm)
                );
                let nblk = xa_air_mk_blk(b, xa_air_blk_name(blk), nps, niv0, ntm, xa_air_blk_attrs(blk));
                xa_air_r17sp_rw_blks(blks, al_wrap((b + 1)), nb, bi, fset, hnm, base, base_pidx, off, pnm_m, vt, nth(1, r2), sm1, nth(2, r2), cons(nblk, acc))
            }
        }
    }
}

// local
fn xa_air_r17sp_param_vars(ps: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        xa_air_r17sp_param_vars(tail(ps), cons(vec![sym("var"), xa_air_v_param_name(head(ps))], acc))
    }
}

/// Rewrite `len-of`/`len-lin` peer facts on renamed preheader params, keeping 2-element shape when facts are absent.
// local
fn xa_air_r17sp_pre_facts(ps: Val, sm: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        let p = head(ps);
        let np = if ((xa_list_len(p) >= 3) && pairp(nth(2, p))) {
            vec![nth(0, p), nth(1, p), xa_air_r16a4_ren_facts(nth(2, p), sm, None)]
        } else {
            p
        };
        xa_air_r17sp_pre_facts(tail(ps), sm, cons(np, acc))
    }
}

/// Pass 1 of entry preheader param renaming: allocate fresh names and build old -> new `sm` map.
// local
fn xa_air_r17sp_pre_params_go(ps: Val, vt: Val, taken: Val, sm: Val, pacc: Val, aacc: Val) -> Val {
    if ps.is_none() {
        vec![xa_air_r17sp_pre_facts(reverse(pacc), sm, None), reverse(aacc), taken]
    } else {
        let p = head(ps);
        let old = xa_air_v_param_name(p);
        let nm = xa_air_opt_loop_fresh_blk("_r17ep_", "", xa_list_len(pacc), vt, taken);
        let np = (if (xa_list_len(p) >= 3) { vec![nm, nth(1, p), nth(2, p)] } else { vec![nm, nth(1, p)] });
        xa_air_r17sp_pre_params_go(tail(ps), vt, map_put(taken, nm, true), map_put(sm, old, vec![sym("var"), nm]), cons(np, pacc), cons(vec![sym("var"), nm], aacc))
    }
}

/// Freshly rename block 0 params and their `len-of`/`len-lin` facts for the new entry preheader `_r17pre_`.
// local
fn xa_air_r17sp_pre_params(ps: Val, vt: Val, taken: Val, pacc: Val, aacc: Val) -> Val {
    xa_air_r17sp_pre_params_go(ps, vt, taken, HashMap::new(), pacc, aacc)
}

// local
fn xa_air_r17sp_find_pre_base(orig_ps: Val, pre_ps: Val, base: String) -> String {
    if orig_ps.is_none() {
        base
    } else if (xa_air_v_param_name(head(orig_ps)) == base) {
        xa_air_v_param_name(head(pre_ps))
    } else {
        xa_air_r17sp_find_pre_base(tail(orig_ps), tail(pre_ps), base)
    }
}

/// Single round of R17-1 generalized loop-header (`hbid == 0` OR interior `hbid > 0`) region scalar promotion.
// local
fn xa_air_r17sp_prom_one(fn_: Val, done_m: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        cons(fn_, done_m)
    } else {
        let blks = xa_air_fn_blocks(fn_);
        let nb = blks.len();
        if (nb < 3) {
            cons(fn_, done_m)
        } else {
            let bi = xa_air_fn_blkidx(fn_);
            let vt = xa_air_fn_valtbl(fn_);
            let pri = xa_air_opt_blks_pri(blks, bi);
            let preds_m = nth(0, pri);
            let rpo = nth(1, pri);
            let idom = nth(2, pri);
            if (!(xa_list_len(rpo) == nb)) {
                cons(fn_, done_m)
            } else {
                let def_m = nth(
                    0,
                    xa_air_r1_scan_blks(blks, 0, nb, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new())
                );
                let nn0 = xa_air_r17sf_scan_nn(blks, 0, nb, bi, preds_m, def_m, xa_air_r17sf_param_nn(xa_air_fn_params(fn_), HashMap::new()));
                let nn_m = xa_air_r17sf_scan_nn_joins(blks, 0, nb, bi, preds_m, def_m, idom, nn0);
                let add_nn_m = xa_air_r20_add_nn_map(nn_m, def_m);
                let hi_m = xa_air_r17sp_iv_hi_map(blks, 0, nb, bi, preds_m, def_m, idom, HashMap::new());
                let it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, HashMap::new());
                let hit = xa_air_r17sp_find_hdr(fn_, blks, 0, nb, bi, preds_m, vt, nn_m, add_nn_m, hi_m, def_m, idom, it, done_m);
                if hit.is_none() {
                    cons(fn_, done_m)
                } else {
                    let hbid = nth(0, hit);
                    let base = nth(1, hit);
                    let off = nth(2, hit);
                    let fset = nth(3, hit);
                    let dkey = nth(4, hit);
                    let hblk = al_vec_ref(blks, hbid);
                    let hnm = xa_air_blk_name(hblk).to_string();
                    let bpidx = xa_air_r17sp_find_pidx(xa_air_blk_params(hblk), base, 0);
                    let pnr = xa_air_r17sp_pnames(map_keys(fset), vt, HashMap::new(), bi);
                    let pnm_m = head(pnr);
                    let tk0 = tail(pnr);
                    let rr = xa_air_r17sp_rw_blks(blks, 0, nb, bi, fset, hnm, base, bpidx, off, pnm_m, vt, tk0, HashMap::new(), None, None);
                    let sm0 = nth(1, rr);
                    let n0 = sm0.len();
                    let sm = if (n0 == 0) {
                        sm0
                    } else {
                        xa_air_r2m_flatten(map_keys(sm0), sm0, al_wrap((n0 + 2)), HashMap::new())
                    };
                    if (sm.is_none() || ((sm.len() > 0) && (!(al_truthy(&(xa_air_r2u_facts_clean_p(fn_, blks, sm))))))) {
                        cons(fn_, done_m)
                    } else if (hbid > 0) {
                        let all_blks = xa_air_list_to_vec(xa_append_fast(nth(0, rr), nth(2, rr)));
                        let b2 = if (sm.len() == 0) {
                            all_blks
                        } else {
                            xa_air_opt_apply_subst_blks(all_blks, 0, all_blks.len(), sm, None)
                        };
                        cons(xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn_, b2)), map_put(done_m, dkey, true))
                    } else {
                        let tk1 = nth(3, rr);
                        let pre_nm = xa_air_opt_loop_fresh_blk("_r17pre_", "", 0, vt, tk1);
                        let vinit = xa_air_opt_loop_fresh_blk("_r17iv_", "", 0, vt, map_put(tk1, pre_nm, true));
                        let pp = xa_air_r17sp_pre_params(xa_air_fn_params(fn_), vt, map_put(map_put(tk1, pre_nm, true), vinit, true), None, None);
                        let pre_ps = nth(0, pp);
                        let pre_args = nth(1, pp);
                        let pre_base = xa_air_r17sp_find_pre_base(xa_air_fn_params(fn_), pre_ps, base);
                        let ld_init = xa_air_mk_inst(
                            vec![vec![vinit, "i32"]],
                            "l.load",
                            vec![vec![sym("imm-type"), "i32"], vec![sym("var"), pre_base], vec![sym("imm-i"), off]],
                            None,
                            None,
                            None
                        );
                        let pre_blk = xa_air_mk_blk(
                            0,
                            pre_nm,
                            pre_ps,
                            xa_air_list_to_vec(vec![ld_init]),
                            xa_air_mk_term(
                                "jump",
                                vec![vec![sym("blk-ref"), hnm, xa_append_fast(pre_args, vec![vec![sym("var"), vinit]])]],
                                None,
                                None
                            ),
                            None
                        );
                        let all_blks = xa_air_list_to_vec(cons(pre_blk, xa_append_fast(nth(0, rr), nth(2, rr))));
                        let b2 = if (sm.len() == 0) {
                            all_blks
                        } else {
                            xa_air_opt_apply_subst_blks(all_blks, 0, all_blks.len(), sm, None)
                        };
                        cons(
                            xa_air_opt_l_cfg_dce(
                                xa_air_opt_rebuild_fn(
                                    xa_air_mk_fn(
                                        xa_air_fn_name(fn_),
                                        pre_ps,
                                        xa_air_fn_rets(fn_),
                                        xa_air_fn_effects(fn_),
                                        xa_air_fn_caps(fn_),
                                        b2,
                                        xa_air_fn_valtbl(fn_),
                                        xa_air_fn_valord(fn_),
                                        xa_air_fn_blkidx(fn_),
                                        xa_air_fn_attrs(fn_)
                                    ),
                                    b2
                                )
                            ),
                            map_put(done_m, dkey, true)
                        )
                    }
                }
            }
        }
    }
}

// local
fn xa_air_r17sp_rounds(fn_: Val, done_m: Val, rem: i64) -> Val {
    if (rem <= 0) {
        fn_
    } else {
        let r = xa_air_r17sp_prom_one(fn_, done_m);
        if al_eq(head(r), fn_) {
            fn_
        } else {
            xa_air_r17sp_rounds(head(r), tail(r), al_wrap((rem - 1)))
        }
    }
}

pub fn xa_air_opt_r17_prom_entry_loop_fn(fn_: Val) -> Val {
    xa_air_r17sp_rounds(fn_, HashMap::new(), 6)
}

/// Edge-specific `nn-m` enrichment along `p -> k` (sound for any `pc[k] >= 1` because callers intersect ALL preds!).
// local
fn xa_air_r18lp_edge_nn(p: i64, k: i64, blks: Vec<Val>, def_m: Val, vt: Val, nn_m: Val, l1: Val) -> Val {
    let pblk = al_vec_ref(blks, p);
    let tm = xa_air_blk_term(pblk);
    let knm = (xa_air_blk_name(al_vec_ref(blks, k))).to_string();
    if (tm.is_none() || (!(xa_air_term_op(tm).to_string() == "br"))) {
        nn_m
    } else {
        let tas = xa_air_term_args(tm);
        let is_t = (
            (xa_list_len(tas) >= 3) &&
            (
                al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) &&
                (
                    ((xa_air_v_op_arg1(nth(1, tas))).to_string() == knm) &&
                    (
                        (!(al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")))) ||
                        (!((xa_air_v_op_arg1(nth(2, tas))).to_string() == knm))
                    )
                )
            )
        );
        let pr = (if al_truthy(&(is_t)) { xa_air_r3lp_br_ult_pair(nth(0, tas), def_m, vt) } else { None });
        if (!pr.is_none()) {
            let base = head(pr);
            let nn1 = map_put(nn_m, xa_air_r3lp_pair_key(base, tail(pr)), true);
            let ci = def_m.get(xa_air_v_op_arg1(nth(0, tas)));
            let a0 = (if (!ci.is_none()) { nth(0, xa_air_inst_args(ci)) } else { None });
            let ak = if ((!a0.is_none()) && al_eq(xa_air_v_op_tag(a0), sym("var"))) {
                xa_air_r6_r3lp_add_key(xa_air_v_op_arg1(a0), def_m)
            } else {
                None
            };
            let nn2 = (if ak.is_none() { nn1 } else { map_put(nn1, xa_air_r3lp_pair_key(base, ak), true) });
            let nn2b = if ((!a0.is_none()) && al_eq(xa_air_v_op_tag(a0), sym("var"))) {
                xa_air_r6_r3lp_add_mod8_hi(base, xa_air_v_op_arg1(a0), def_m, vt, nn2)
            } else {
                nn2
            };
            let ml = (if a0.is_none() { 0 } else { xa_air_r6_r3lp_ult_min_len(a0, def_m, vt) });
            let oml = nn2b.get(concat("ml:", base));
            if ((ml > 0) && (oml.is_none() || (ml > oml))) {
                map_put(nn2b, concat("ml:", base), ml)
            } else {
                nn2b
            }
        } else if (al_truthy(&(is_t)) && al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var"))) {
            let ci = def_m.get(xa_air_v_op_arg1(nth(0, tas)));
            let cas = if ((!ci.is_none()) && (xa_air_inst_op(ci).to_string() == "l.ult")) {
                xa_air_inst_args(ci)
            } else {
                None
            };
            if ((xa_list_len(cas) == 2) &&
                al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i")) &&
                al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, cas))))) &&
                (xa_air_v_op_arg1(nth(1, cas)) > 0)) {
                xa_air_r3lp_nn_const_ult(nth(0, cas), xa_air_v_op_arg1(nth(1, cas)), def_m, vt, nn_m, l1)
            } else if (xa_list_len(cas) == 2) {
                xa_air_r6_r3lp_add_wg_ult(nth(0, cas), nth(1, cas), def_m, vt, nn_m)
            } else {
                nn_m
            }
        } else {
            nn_m
        }
    }
}

/// Intersect two `nn-m` maps soundly via unordered `map-fold` over the smaller map (zero `map-keys` sort):
/// pointer-eq / exact equality for `t`/pair values, `min` for numeric `ml:`/`d:` bounds!
// local
fn xa_air_r18lp_inter_maps(m1: Val, m2: Val) -> Val {
    let sw = (m1.len() > m2.len());
    let sm = (if al_truthy(&(sw)) { m2 } else { m1 });
    let bg = (if al_truthy(&(sw)) { m1 } else { m2 });
    if (sm.len() == 0) {
        HashMap::new()
    } else {
        al_map_fold((|acc, k, v1| {
            let v2 = bg.get(k);
            if v2.is_none() {
                acc
            } else if (al_eq(v1, v2) || (v1 == v2)) {
                map_put(acc, k, v1)
            } else if (al_truthy(&(xa_air_s3_fixnum_p(v1))) && al_truthy(&(xa_air_s3_fixnum_p(v2)))) {
                map_put(acc, k, (if (v1 < v2) { v1 } else { v2 }))
            } else {
                acc
            }
        }), HashMap::new(), sm)
    }
}

// local
fn xa_air_r18lp_merge_preds(ps: Val, b: i64, blks: Vec<Val>, def_m: Val, vt: Val, out_m: Val, l1: Val, cur: Val) -> Val {
    if ps.is_none() {
        cur
    } else {
        let p = head(ps);
        let po = out_m.get(p);
        if po.is_none() {
            None
        } else {
            let em = xa_air_r18lp_edge_nn(p, b, blks, def_m, vt, po, l1);
            xa_air_r18lp_merge_preds(tail(ps), b, blks, def_m, vt, out_m, l1, (if cur.is_none() { em } else { xa_air_r18lp_inter_maps(cur, em) }))
        }
    }
}

/// Extended header-safety check: when `allow-fbip-p` is true (ONLY for `lpres-m` length-preservation), also permits
/// fixed-length `rt_fbip_*_vec_set`, read-only `rt_w1d_vec_writable`, and `l.tc.load` -- strictly rejecting resizing ops!
// local
fn xa_air_r18lp_insts_safe_p(iv: Vec<Val>, i: i64, n: i64, lp_m: Val, vt: Val, nn_m: Val, l1: Val, m8: Val, allow_fbip_p: Val) -> bool {
    if (i >= n) {
        true
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        if ((op == "call") || (op == "call.u")) {
            if ((xa_list_len(as_) >= 2) &&
                al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) &&
                lp_m.contains_key(xa_air_v_op_arg1(head(as_)).to_string())) {
                xa_air_r18lp_insts_safe_p(iv, al_wrap((i + 1)), n, lp_m, vt, nn_m, l1, m8, allow_fbip_p)
            } else {
                None
            }
        } else if ((op == "call.rt") &&
            pairp(as_) &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) &&
            al_truthy(&({
                let sn = xa_air_v_op_arg1(head(as_)).to_string();
                al_or(
                    xa_be_x64_noreturn_rt_p(sn),
                    || if al_truthy(&(allow_fbip_p)) {
                        al_or(xa_air_r18al_fbip_set_rt_p(sn), || (sn == "rt_w1d_vec_writable"))
                    } else {
                        None
                    }
                )
            }))) {
            xa_air_r18lp_insts_safe_p(iv, al_wrap((i + 1)), n, lp_m, vt, nn_m, l1, m8, allow_fbip_p)
        } else if (al_truthy(&(allow_fbip_p)) && (op == "l.tc.load")) {
            xa_air_r18lp_insts_safe_p(iv, al_wrap((i + 1)), n, lp_m, vt, nn_m, l1, m8, allow_fbip_p)
        } else if al_truthy(&(xa_air_r3lp_hdr_safe_op_p(op, as_, vt, nn_m, l1, m8))) {
            xa_air_r18lp_insts_safe_p(iv, al_wrap((i + 1)), n, lp_m, vt, nn_m, l1, m8, allow_fbip_p)
        } else {
            None
        }
    }
}

// local
fn xa_air_r18lp_rpo_safe_p(rpo: Val, blks: Vec<Val>, nb: i64, preds_m: Val, idom: Val, pc: Val, def_m: Val, lp_m: Val, vt: Val, l1: Val, m8: Val, allow_fbip_p: Val, pvk_m0: Val, out_m: Val) -> bool {
    if rpo.is_none() {
        true
    } else {
        let b = head(rpo);
        let blk = al_vec_ref(blks, b);
        let ps = preds_m.get(b);
        let nn0 = (if (b == 0) { pvk_m0 } else { (if pairp(ps) { {
            let mg = xa_air_r18lp_merge_preds(ps, b, blks, def_m, vt, out_m, l1, None);
            if (!mg.is_none()) {
                mg
            } else {
                let id = (if vecp(idom) { al_vec_ref(idom, b) } else { idom.get(b) });
                let io = (if ((!id.is_none()) && (id >= 0)) { out_m.get(id) } else { None });
                if io.is_none() {
                    pvk_m0
                } else {
                    io
                }
            }
        } } else { pvk_m0 }) });
        let nn1 = if (b > 0) {
            xa_air_r3lp_nn_add_ps(
                xa_air_blk_params(blk),
                0,
                blks,
                ps,
                xa_air_blk_name(blk).to_string(),
                idom,
                pc,
                def_m,
                vt,
                nn0,
                l1
            )
        } else {
            nn0
        };
        let iv = xa_air_blk_insts(blk);
        if (!(al_truthy(&(xa_air_r18lp_insts_safe_p(iv, 0, iv.len(), lp_m, vt, nn1, l1, m8, allow_fbip_p))))) {
            None
        } else {
            xa_air_r18lp_rpo_safe_p(tail(rpo), blks, nb, preds_m, idom, pc, def_m, lp_m, vt, l1, m8, allow_fbip_p, pvk_m0, map_put(out_m, b, nn1))
        }
    }
}

pub fn xa_air_r18lp_hdr_safe_p_ex(fn_: Val, blks: Vec<Val>, nb: i64, lp_m: Val, allow_fbip_p: Val) -> bool {
    let bi = xa_air_fn_blkidx(fn_);
    let vt = xa_air_fn_valtbl(fn_);
    let pri = xa_air_opt_blks_pri(blks, bi);
    let preds_m = nth(0, pri);
    let rpo = nth(1, pri);
    let idom = nth(2, pri);
    if (!(xa_list_len(rpo) == nb)) {
        None
    } else {
        let pc = xa_air_opt_l_dp_pred_counts(blks, 0, nb, bi, HashMap::new());
        let def_m = nth(
            0,
            xa_air_r1_scan_blks(blks, 0, nb, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new())
        );
        let m8_m = xa_air_r6_r3lp_collect_m8(blks, nb, def_m, vt);
        let pvk_m0 = map_put(HashMap::new(), "x00pvk", xa_air_r3lp_pvk_of(vt, None));
        xa_air_r18lp_rpo_safe_p(rpo, blks, nb, preds_m, idom, pc, def_m, lp_m, vt, None, m8_m, allow_fbip_p, pvk_m0, HashMap::new())
    }
}

pub fn xa_air_r18lp_hdr_safe_p(fn_: Val, blks: Vec<Val>, nb: i64, lp_m: Val) -> bool {
    xa_air_r18lp_hdr_safe_p_ex(fn_, blks, nb, lp_m, None)
}

/// Parallel Jacobi step for `xa-air-r18lp-collect` (monotone least fixed point; exact when `rem >= |fns|`).
// local
fn xa_air_r18lp_check_one(t0: Val) -> Val {
    let fn_ = nth(0, t0);
    let ptw_m = nth(1, t0);
    let bad_m = nth(2, t0);
    let lp_m = nth(3, t0);
    let nm = xa_air_fn_name(fn_);
    let at = xa_air_fn_attrs(fn_);
    let blks = xa_air_fn_blocks(fn_);
    let nb = blks.len();
    let ps0 = (if (nb >= 1) { xa_air_blk_params(blks[0]) } else { None });
    let p0nm = (if pairp(ps0) { xa_air_v_param_name(head(ps0)) } else { None });
    let vis_ok = if (!bad_m.contains_key(nm)) {
        if (!(al_truthy(&(xa_air_v_has_attr_p(at, "ffi-export"))))) {
            if ptw_m.contains_key(nm) {
                true
            } else {
                al_or(xa_air_v_has_attr_p(at, "mod-local"), || xa_air_v_has_attr_p(at, "closed-world"))
            }
        } else {
            None
        }
    } else {
        None
    };
    let ok0 = if al_truthy(&(vis_ok)) {
        if (!lp_m.contains_key(nm)) {
            if (xa_list_len(xa_air_fn_rets(fn_)) == 1) {
                (if (!p0nm.is_none()) { xa_air_r18lp_hdr_safe_p(fn_, blks, nb, lp_m) } else { None })
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    let pm = if al_truthy(&(ok0)) {
        xa_air_r3lp_scan_blks(blks, 0, nb, xa_air_fn_blkidx(fn_), HashMap::new())
    } else {
        None
    };
    let eqm = if al_truthy(&(ok0)) {
        xa_air_r3lp_eq_fix(blks, nb, lp_m, map_keys(pm), pm, map_put(HashMap::new(), p0nm, true), 8)
    } else {
        None
    };
    let p0_eds = if al_truthy(&(ok0)) {
        xa_air_uiv_in_edges(blks, 0, nb, xa_air_blk_name(blks[0]).to_string(), 0, None)
    } else {
        None
    };
    let b0_ok = (if p0_eds.is_none() { true } else { xa_air_r3lp_eds_in_eqm_p(p0_eds, eqm) });
    if (al_truthy(&(ok0)) &&
        al_truthy(&(b0_ok)) &&
        al_truthy(&(xa_air_r3lp_blks_ret0_p(blks, 0, nb, nm, lp_m, eqm)))) {
        nm
    } else {
        None
    }
}

// local
fn xa_air_r18lp_collect_mk(fns: Val, ptw_m: Val, bad_m: Val, lp_m: Val, acc: Val) -> Val {
    if fns.is_none() {
        xa_air_list_to_vec(reverse(acc))
    } else {
        xa_air_r18lp_collect_mk(tail(fns), ptw_m, bad_m, lp_m, cons(vec![head(fns), ptw_m, bad_m, lp_m], acc))
    }
}

// local
fn xa_air_r18lp_collect_unp(v: Vec<Val>, i: i64, n: i64, lp_m: Val, chg: Val) -> Val {
    if (i >= n) {
        cons(lp_m, chg)
    } else {
        let nm = al_vec_ref(v, i);
        xa_air_r18lp_collect_unp(v, al_wrap((i + 1)), n, (if nm.is_none() { lp_m } else { map_put(lp_m, nm, true) }), (if al_truthy(&(chg)) { chg } else { (!nm.is_none()) }))
    }
}

// local
fn xa_air_r18lp_collect_step(fns: Val, ptw_m: Val, bad_m: Val, lp_m: Val, chg: Val) -> Val {
    if (chg.is_none() && (xa_list_len(fns) >= 8)) {
        let rv = pmap_vec(xa_air_r18lp_check_one, xa_air_r18lp_collect_mk(fns, ptw_m, bad_m, lp_m, None));
        xa_air_r18lp_collect_unp(rv, 0, rv.len(), lp_m, None)
    } else if fns.is_none() {
        cons(lp_m, chg)
    } else {
        let nm = xa_air_r18lp_check_one(vec![head(fns), ptw_m, bad_m, lp_m]);
        xa_air_r18lp_collect_step(tail(fns), ptw_m, bad_m, (if nm.is_none() { lp_m } else { map_put(lp_m, nm, true) }), (if al_truthy(&(chg)) { chg } else { (!nm.is_none()) }))
    }
}

pub fn xa_air_r18lp_collect(fns: Val, ptw_m: Val, bad_m: Val, lp_m: Val, rem: i64) -> Val {
    if (rem <= 0) {
        lp_m
    } else {
        let r = xa_air_r18lp_collect_step(fns, ptw_m, bad_m, lp_m, None);
        if al_truthy(&(tail(r))) {
            xa_air_r18lp_collect(fns, ptw_m, bad_m, head(r), al_wrap((rem - 1)))
        } else {
            head(r)
        }
    }
}

// local
fn xa_air_r18al_eqm(fn_: Val, blks: Vec<Val>, nb: i64, lp_m: Val) -> Val {
    let ps = xa_air_fn_params(fn_);
    if ((nb < 1) || ps.is_none() || (!(al_truthy(&(xa_air_r18lp_hdr_safe_p(fn_, blks, nb, lp_m)))))) {
        HashMap::new()
    } else {
        let p0nm = xa_air_v_param_name(head(ps));
        let pm = xa_air_r3lp_scan_blks(blks, 0, nb, xa_air_fn_blkidx(fn_), HashMap::new());
        xa_air_r3lp_eq_fix(blks, nb, lp_m, map_keys(pm), pm, map_put(HashMap::new(), p0nm, true), 8)
    }
}

// local
fn xa_air_r18al_scan_call(caller: String, eqm: Val, p0lv: i64, hdr_ok: Val, as_: Val, vt: Val, acc_m: Val) -> Val {
    if (as_.is_none() || (!(al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")))) || tail(as_).is_none()) {
        acc_m
    } else {
        let cnm = xa_air_v_op_arg1(head(as_)).to_string();
        let a0 = nth(1, as_);
        if (al_truthy(&(hdr_ok)) &&
            (cnm == caller) &&
            al_eq(xa_air_v_op_tag(a0), sym("var")) &&
            eqm.contains_key(xa_air_v_op_arg1(a0))) {
            acc_m
        } else {
            let anm = (if al_eq(xa_air_v_op_tag(a0), sym("var")) { xa_air_v_op_arg1(a0) } else { "" });
            let lv0 = if (al_truthy(&(hdr_ok)) && (anm.len() > 0)) {
                xa_air_r9al_len_val(xa_air_v_val_facts(anm, vt))
            } else {
                -1
            };
            let lv = if (lv0 >= 0) {
                lv0
            } else {
                (if (al_truthy(&(hdr_ok)) && (p0lv >= 0) && eqm.contains_key(anm)) { p0lv } else { -1 })
            };
            xa_air_r9al_merge(acc_m, cnm, lv)
        }
    }
}

// local
fn xa_air_r18al_scan_iv(iv: Vec<Val>, i: i64, n: i64, caller: String, eqm: Val, p0lv: i64, hdr_ok: Val, vt: Val, acc_m: Val) -> Val {
    if (i >= n) {
        acc_m
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        xa_air_r18al_scan_iv(iv, al_wrap((i + 1)), n, caller, eqm, p0lv, hdr_ok, vt, if ((op == "call") || (op == "call.u")) {
            xa_air_r18al_scan_call(caller, eqm, p0lv, hdr_ok, xa_air_inst_args(ins), vt, acc_m)
        } else {
            acc_m
        })
    }
}

// local
fn xa_air_r18al_scan_blks(blks: Vec<Val>, b: i64, nb: i64, caller: String, eqm: Val, p0lv: i64, hdr_ok: Val, vt: Val, acc_m: Val) -> Val {
    if (b >= nb) {
        acc_m
    } else {
        let blk = al_vec_ref(blks, b);
        let iv = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
        let m1 = xa_air_r18al_scan_iv(iv, 0, iv.len(), caller, eqm, p0lv, hdr_ok, vt, acc_m);
        let m2 = if ((top == "tailcall") || (top == "tailcall.u")) {
            xa_air_r18al_scan_call(caller, eqm, p0lv, hdr_ok, xa_air_term_args(tm), vt, m1)
        } else {
            m1
        };
        xa_air_r18al_scan_blks(blks, al_wrap((b + 1)), nb, caller, eqm, p0lv, hdr_ok, vt, m2)
    }
}

/// True when runtime helper `sn` is a fixed-length typed-vector element mutator (`rt_fbip_*_vec_set`):
/// always returns a typed vector of the EXACT same runtime length and kind as its arg 0 (never resizes!).
// local
fn xa_air_r18al_fbip_set_rt_p(sn: String) -> bool {
    (
        (sn == "rt_fbip_i32_vec_set") ||
        (
            (sn == "rt_fbip_i64_vec_set") ||
            (
                (sn == "rt_fbip_f64_vec_set") ||
                ((sn == "rt_fbip_f32_vec_set") || (sn == "rt_fbip_u8_vec_set"))
            )
        )
    )
}

/// Extend `eqm` (vars proven same runtime length as `p0nm`) through `lp-m` calls, `rt_fbip_*_vec_set` calls,
/// `l.select`, and non-entry merge block params (used ONLY for `(len-is N)` call-argument propagation, never
/// to relax header-safety `xa-air-r18lp-hdr-safe-p`!).
// local
fn xa_air_r18al_leq_iv(iv: Vec<Val>, i: i64, n: i64, lpres_m: Val, eqm: Val, chg: Val) -> Val {
    if (i >= n) {
        cons(eqm, chg)
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let ds = xa_air_inst_dsts(ins);
        let dnm = (if (pairp(ds) && tail(ds).is_none()) { xa_air_v_dst_name(head(ds)) } else { None });
        let hit = if (!dnm.is_none()) {
            if (!eqm.contains_key(dnm)) {
                (if (((op == "call") || (op == "call.u")) &&
                    (xa_list_len(as_) >= 2) &&
                    al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) &&
                    lpres_m.contains_key(xa_air_v_op_arg1(head(as_)).to_string()) &&
                    al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
                    eqm.contains_key(xa_air_v_op_arg1(nth(1, as_)))) { true } else { (if ((op == "call.rt") &&
                    (xa_list_len(as_) >= 2) &&
                    al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) &&
                    al_truthy(&(xa_air_r18al_fbip_set_rt_p(xa_air_v_op_arg1(head(as_)).to_string()))) &&
                    al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
                    eqm.contains_key(xa_air_v_op_arg1(nth(1, as_)))) { true } else { (if ((op == "l.select") &&
                    (xa_list_len(as_) == 3) &&
                    al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
                    eqm.contains_key(xa_air_v_op_arg1(nth(1, as_))) &&
                    al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")) &&
                    eqm.contains_key(xa_air_v_op_arg1(nth(2, as_)))) { true } else { None }) }) })
            } else {
                None
            }
        } else {
            None
        };
        xa_air_r18al_leq_iv(iv, al_wrap((i + 1)), n, lpres_m, (if al_truthy(&(hit)) { map_put(eqm, dnm, true) } else { eqm }), (if al_truthy(&(chg)) { chg } else { hit }))
    }
}

// local
fn xa_air_r18al_leq_blks(blks: Vec<Val>, b: i64, nb: i64, lpres_m: Val, eqm: Val, chg: Val) -> Val {
    if (b >= nb) {
        cons(eqm, chg)
    } else {
        let iv = xa_air_blk_insts(al_vec_ref(blks, b));
        let r = xa_air_r18al_leq_iv(iv, 0, iv.len(), lpres_m, eqm, chg);
        xa_air_r18al_leq_blks(blks, al_wrap((b + 1)), nb, lpres_m, head(r), tail(r))
    }
}

// local
fn xa_air_r18al_pnames(ps: Val, m: Val) -> Val {
    if ps.is_none() {
        m
    } else {
        xa_air_r18al_pnames(tail(ps), map_put(m, xa_air_v_param_name(head(ps)), true))
    }
}

/// Propagate `eqm` ONLY across NON-ENTRY merge block params (`(not (has b0-ps k))`): entry-block params receive
/// external caller arguments not represented in `pm` and must NEVER be equated to `p0nm` via backedges alone!
// local
fn xa_air_r18al_leq_phis(pks: Val, pm: Val, b0_ps: Val, eqm: Val, chg: Val) -> Val {
    if pks.is_none() {
        cons(eqm, chg)
    } else {
        let k = head(pks);
        let eds = pm.get(k);
        let ok = if (!b0_ps.contains_key(k)) {
            if (!eqm.contains_key(k)) {
                (if pairp(eds) { xa_air_r18al_eds_ok_p(eds, k, eqm) } else { None })
            } else {
                None
            }
        } else {
            None
        };
        xa_air_r18al_leq_phis(tail(pks), pm, b0_ps, (if al_truthy(&(ok)) { map_put(eqm, k, true) } else { eqm }), (if al_truthy(&(chg)) { chg } else { ok }))
    }
}

// local
fn xa_air_r18al_eds_ok_p(eds: Val, self_: String, eqm: Val) -> bool {
    if eds.is_none() {
        true
    } else if (al_eq(xa_air_v_op_tag(head(eds)), sym("var")) &&
        al_truthy(&({
            let vn = xa_air_v_op_arg1(head(eds));
            ((vn == self_) || eqm.contains_key(vn))
        }))) {
        xa_air_r18al_eds_ok_p(tail(eds), self_, eqm)
    } else {
        None
    }
}

// local
fn xa_air_r18al_leq_fix(blks: Vec<Val>, nb: i64, lpres_m: Val, pks: Val, pm: Val, b0_ps: Val, eqm: Val, rem: i64) -> Val {
    if (rem <= 0) {
        eqm
    } else {
        let r1 = xa_air_r18al_leq_blks(blks, 0, nb, lpres_m, eqm, None);
        let r2 = xa_air_r18al_leq_phis(pks, pm, b0_ps, head(r1), tail(r1));
        if al_truthy(&(tail(r2))) {
            xa_air_r18al_leq_fix(blks, nb, lpres_m, pks, pm, b0_ps, head(r2), al_wrap((rem - 1)))
        } else {
            head(r2)
        }
    }
}

/// Parallel Jacobi step for `xa-air-r18al-lpres-collect` (monotone least fixed point; exact when `rem >= |fns|`).
// local
fn xa_air_r18al_lpres_one(t0: Val) -> Val {
    let fn_ = nth(0, t0);
    let ptw_m = nth(1, t0);
    let bad_m = nth(2, t0);
    let lpres_m = nth(3, t0);
    let nm = xa_air_fn_name(fn_).to_string();
    let at = xa_air_fn_attrs(fn_);
    let blks = xa_air_fn_blocks(fn_);
    let nb = blks.len();
    let ps0 = (if (nb >= 1) { xa_air_blk_params(blks[0]) } else { None });
    let p0nm = (if pairp(ps0) { xa_air_v_param_name(head(ps0)) } else { None });
    let vis_ok = if (!bad_m.contains_key(nm)) {
        if (!(al_truthy(&(xa_air_v_has_attr_p(at, "ffi-export"))))) {
            if ptw_m.contains_key(nm) {
                true
            } else {
                al_or(xa_air_v_has_attr_p(at, "mod-local"), || xa_air_v_has_attr_p(at, "closed-world"))
            }
        } else {
            None
        }
    } else {
        None
    };
    let ok0 = if al_truthy(&(vis_ok)) {
        if (!lpres_m.contains_key(nm)) {
            if (xa_list_len(xa_air_fn_rets(fn_)) == 1) {
                if (!p0nm.is_none()) {
                    xa_air_r18lp_hdr_safe_p_ex(fn_, blks, nb, lpres_m, true)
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
    let pm = if al_truthy(&(ok0)) {
        xa_air_r3lp_scan_blks(blks, 0, nb, xa_air_fn_blkidx(fn_), HashMap::new())
    } else {
        None
    };
    let eqm = if al_truthy(&(ok0)) {
        xa_air_r18al_leq_fix(blks, nb, lpres_m, map_keys(pm), pm, xa_air_r18al_pnames(ps0, HashMap::new()), map_put(HashMap::new(), p0nm, true), 8)
    } else {
        None
    };
    let p0_eds = if al_truthy(&(ok0)) {
        xa_air_uiv_in_edges(blks, 0, nb, xa_air_blk_name(blks[0]).to_string(), 0, None)
    } else {
        None
    };
    let b0_ok = (if p0_eds.is_none() { true } else { xa_air_r3lp_eds_in_eqm_p(p0_eds, eqm) });
    if (al_truthy(&(ok0)) &&
        al_truthy(&(b0_ok)) &&
        al_truthy(&(xa_air_r3lp_blks_ret0_p(blks, 0, nb, nm, lpres_m, eqm)))) {
        nm
    } else {
        None
    }
}

// local
fn xa_air_r18al_lpres_step(fns: Val, ptw_m: Val, bad_m: Val, lpres_m: Val, chg: Val) -> Val {
    if (chg.is_none() && (xa_list_len(fns) >= 8)) {
        let rv = pmap_vec(xa_air_r18al_lpres_one, xa_air_r18lp_collect_mk(fns, ptw_m, bad_m, lpres_m, None));
        xa_air_r18lp_collect_unp(rv, 0, rv.len(), lpres_m, None)
    } else if fns.is_none() {
        cons(lpres_m, chg)
    } else {
        let nm = xa_air_r18al_lpres_one(vec![head(fns), ptw_m, bad_m, lpres_m]);
        xa_air_r18al_lpres_step(tail(fns), ptw_m, bad_m, (if nm.is_none() { lpres_m } else { map_put(lpres_m, nm, true) }), (if al_truthy(&(chg)) { chg } else { (!nm.is_none()) }))
    }
}

// local
fn xa_air_r18al_lpres_collect(fns: Val, ptw_m: Val, bad_m: Val, lpres_m: Val, rem: i64) -> Val {
    if (rem <= 0) {
        lpres_m
    } else {
        let r = xa_air_r18al_lpres_step(fns, ptw_m, bad_m, lpres_m, None);
        if al_truthy(&(tail(r))) {
            xa_air_r18al_lpres_collect(fns, ptw_m, bad_m, head(r), al_wrap((rem - 1)))
        } else {
            head(r)
        }
    }
}

// local
fn xa_air_r18al_scan_fns(fns: Val, lpres_m: Val, dead_m: Val, acc_m: Val) -> Val {
    if fns.is_none() {
        acc_m
    } else {
        let fn_ = head(fns);
        let nm = xa_air_fn_name(fn_).to_string();
        if dead_m.contains_key(nm) {
            xa_air_r18al_scan_fns(tail(fns), lpres_m, dead_m, acc_m)
        } else {
            let ps = xa_air_fn_params(fn_);
            let blks = xa_air_fn_blocks(fn_);
            let nb = blks.len();
            let p0lv = (if pairp(ps) { xa_air_r9al_len_val(xa_air_v_param_facts(head(ps))) } else { -1 });
            let hdr_ok = if pairp(ps) {
                (if (nb >= 1) { xa_air_r18lp_hdr_safe_p_ex(fn_, blks, nb, lpres_m, true) } else { None })
            } else {
                None
            };
            let eqm = if al_truthy(&(hdr_ok)) {
                {
                    let p0nm = xa_air_v_param_name(head(ps));
                    let b0_ps = xa_air_r18al_pnames(xa_air_blk_params(blks[0]), HashMap::new());
                    let pm = xa_air_r3lp_scan_blks(blks, 0, nb, xa_air_fn_blkidx(fn_), HashMap::new());
                    xa_air_r18al_leq_fix(blks, nb, lpres_m, map_keys(pm), pm, b0_ps, map_put(HashMap::new(), p0nm, true), 8)
                }
            } else {
                HashMap::new()
            };
            xa_air_r18al_scan_fns(tail(fns), lpres_m, dead_m, xa_air_r18al_scan_blks(blks, 0, nb, nm, eqm, (if al_truthy(&(hdr_ok)) { p0lv } else { -1 }), hdr_ok, xa_air_fn_valtbl(fn_), acc_m))
        }
    }
}

/// Collect SSA variable names referenced as operand 0 of `h.refine` in `iv` (cannot be deleted via imm substitution).
// local
fn xa_air_r18_href_iv(iv: Vec<Val>, i: i64, n: i64, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        let ins = al_vec_ref(iv, i);
        let as_ = xa_air_inst_args(ins);
        let m1 = if ((xa_air_inst_op(ins).to_string() == "h.refine") &&
                pairp(as_) &&
                al_eq(xa_air_v_op_tag(head(as_)), sym("var"))) {
            map_put(m, xa_air_v_op_arg1(head(as_)), true)
        } else {
            m
        };
        xa_air_r18_href_iv(iv, al_wrap((i + 1)), n, m1)
    }
}

/// Collect SSA variable names referenced as operand 0 of `h.refine` across `blks`.
// local
fn xa_air_r18_href_blks(blks: Vec<Val>, b: i64, nb: i64, m: Val) -> Val {
    if (b >= nb) {
        m
    } else {
        let iv = xa_air_blk_insts(al_vec_ref(blks, b));
        xa_air_r18_href_blks(blks, al_wrap((b + 1)), nb, xa_air_r18_href_iv(iv, 0, iv.len(), m))
    }
}

/// Fold `(l.load (type i64) v (i 3))` -> `(i lv)` across all `v` in `eqm` (safe under `xa-air-r18lp-hdr-safe-p`).
// local
fn xa_air_r18al_fold_iv(iv: Vec<Val>, i: i64, n: i64, eqm: Val, href_m: Val, lv: i64, sub_m: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        vec![(if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { iv }), sub_m, chg]
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let ds = xa_air_inst_dsts(ins);
        if ((op == "l.load") &&
            (xa_list_len(as_) == 3) &&
            xa_air_inst_attrs(ins).is_none() &&
            xa_air_inst_facts(ins).is_none() &&
            pairp(ds) &&
            tail(ds).is_none() &&
            (!href_m.contains_key(xa_air_v_dst_name(head(ds)))) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
            ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i64") &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            eqm.contains_key(xa_air_v_op_arg1(nth(1, as_))) &&
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(2, as_)) == 3)) {
            xa_air_r18al_fold_iv(iv, al_wrap((i + 1)), n, eqm, href_m, lv, map_put(sub_m, xa_air_v_dst_name(head(ds)), vec![sym("imm-i"), lv]), acc, true)
        } else {
            xa_air_r18al_fold_iv(iv, al_wrap((i + 1)), n, eqm, href_m, lv, sub_m, cons(ins, acc), chg)
        }
    }
}

// local
fn xa_air_r18al_fold_blks(blks: Vec<Val>, b: i64, nb: i64, eqm: Val, href_m: Val, lv: i64, sub_m: Val, acc: Val, chg: Val) -> Val {
    if (b >= nb) {
        if (!al_truthy(&(chg))) {
            blks
        } else {
            let bv = xa_air_list_to_vec(reverse(acc));
            xa_air_opt_apply_subst_blks(bv, 0, nb, sub_m, None)
        }
    } else {
        let blk = al_vec_ref(blks, b);
        let iv = xa_air_blk_insts(blk);
        let r = xa_air_r18al_fold_iv(iv, 0, iv.len(), eqm, href_m, lv, sub_m, None, None);
        let nbk = if al_truthy(&(nth(2, r))) {
            xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                nth(0, r),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            )
        } else {
            blk
        };
        xa_air_r18al_fold_blks(blks, al_wrap((b + 1)), nb, eqm, href_m, lv, nth(1, r), cons(nbk, acc), (if al_truthy(&(chg)) { chg } else { nth(2, r) }))
    }
}

// local
fn xa_air_r18al_apply_fn(fn_: Val, lv: i64, lp_m: Val) -> Val {
    let blks = xa_air_fn_blocks(fn_);
    let nb = blks.len();
    let ps = xa_air_fn_params(fn_);
    if ((nb < 1) || ps.is_none()) {
        fn_
    } else {
        let p0 = head(ps);
        let p0fs = xa_air_v_param_facts(p0);
        let b0 = blks[0];
        let b0ps = xa_air_blk_params(b0);
        if (b0ps.is_none() || (!(xa_air_v_param_name(head(b0ps)) == xa_air_v_param_name(p0)))) {
            fn_
        } else {
            let it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, HashMap::new());
            let b0nm = xa_air_blk_name(b0).to_string();
            let p0nm = xa_air_v_param_name(p0);
            let p0_eds = xa_air_uiv_in_edges(blks, 0, nb, b0nm, 0, None);
            let has_be = pairp(p0_eds);
            let eqm = xa_air_r18al_eqm(fn_, blks, nb, lp_m);
            let be_ok = if (!al_truthy(&(has_be))) {
                true
            } else {
                al_or(
                    xa_air_r5ua_param_alias_of(blks, 0, nb, b0nm, 0, p0nm, p0nm),
                    || (if (eqm.len() > 0) { xa_air_r3lp_eds_in_eqm_p(p0_eds, eqm) } else { None })
                )
            };
            if (it.contains_key(b0nm) || (!al_truthy(&(be_ok)))) {
                fn_
            } else {
                let lf = vec!["len-is", lv];
                let np0 = vec![p0nm, xa_air_v_param_type(p0), cons(lf, p0fs)];
                let nps = cons(np0, tail(ps));
                let nb0p0 = vec![p0nm, xa_air_v_param_type(head(b0ps)), cons(lf, xa_air_v_param_facts(head(b0ps)))];
                let nb0 = xa_air_mk_blk(
                    0,
                    b0nm,
                    cons(nb0p0, tail(b0ps)),
                    xa_air_blk_insts(b0),
                    xa_air_blk_term(b0),
                    xa_air_blk_attrs(b0)
                );
                let nblks0 = xa_air_r2_apply_edits(blks, 0, nb, map_put(HashMap::new(), 0, nb0), None);
                let nblks = if (eqm.len() > 0) {
                    xa_air_r18al_fold_blks(nblks0, 0, nb, eqm, xa_air_r18_href_blks(nblks0, 0, nb, HashMap::new()), lv, HashMap::new(), None, None)
                } else {
                    nblks0
                };
                let nf0 = xa_air_mk_fn(
                    xa_air_fn_name(fn_),
                    nps,
                    xa_air_fn_rets(fn_),
                    xa_air_fn_effects(fn_),
                    xa_air_fn_caps(fn_),
                    nblks,
                    HashMap::new(),
                    None,
                    HashMap::new(),
                    xa_air_fn_attrs(fn_)
                );
                let nf1 = xa_air_opt_rebuild_fn(nf0, nblks);
                if al_truthy(&(xa_air_ptw_cold_wrap_p(nf1))) {
                    nf1
                } else {
                    xa_air_opt_r17_post_mod_fn(xa_air_opt_l_cfg_dce(xa_air_opt_r5_stride_bce_fn(xa_air_opt_l_fn_core(xa_air_opt_r6_vec_len_opt_fn_ex(nf1, lp_m)))))
                }
            }
        }
    }
}

// local
fn xa_air_r18al_map_fns(fns: Val, pwf_m: Val, lp_m: Val, esc_m: Val, len_m: Val, acc: Val, chg: Val) -> Val {
    if fns.is_none() {
        cons((if al_truthy(&(chg)) { reverse(acc) } else { fns }), chg)
    } else {
        let fn_ = head(fns);
        let nm = xa_air_fn_name(fn_).to_string();
        let lv = len_m.get(nm);
        let ps = xa_air_fn_params(fn_);
        let ok = if (!lv.is_none()) {
            if (lv >= 0) {
                if (!esc_m.contains_key(nm)) {
                    if (!(nm == "main")) {
                        if al_truthy(&(xa_air_opt_loop_enabled_p(fn_))) {
                            if al_truthy(&(xa_air_r9al_vis_ok_p(xa_air_fn_attrs(fn_), pwf_m, nm))) {
                                if pairp(ps) {
                                    if (xa_air_v_param_type(head(ps)).to_string() == "val") {
                                        {
                                            let pfs = xa_air_v_param_facts(head(ps));
                                            ((xa_air_r9al_len_val(pfs) < 0) && (!xa_air_r6m_kind_fact(pfs).is_none()))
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
        };
        let nfn = (if al_truthy(&(ok)) { xa_air_r18al_apply_fn(fn_, lv, lp_m) } else { fn_ });
        xa_air_r18al_map_fns(tail(fns), pwf_m, lp_m, esc_m, len_m, cons(nfn, acc), (if al_truthy(&(chg)) { chg } else { (!(al_eq(nfn, fn_))) }))
    }
}

// local
fn xa_air_r18al_rounds(fns: Val, pwf_m: Val, lp_m: Val, lpres_m: Val, esc_m: Val, dead_m: Val, rem: i64) -> Val {
    if (rem <= 0) {
        fns
    } else {
        let len_m = xa_air_r18al_scan_fns(fns, lpres_m, dead_m, HashMap::new());
        if (len_m.len() == 0) {
            fns
        } else {
            let r = xa_air_r18al_map_fns(fns, pwf_m, lp_m, esc_m, len_m, None, None);
            if (!al_truthy(&(tail(r)))) {
                fns
            } else {
                xa_air_r18al_rounds(head(r), pwf_m, lp_m, lpres_m, esc_m, dead_m, al_wrap((rem - 1)))
            }
        }
    }
}

pub fn xa_air_opt_r18_prop_arg_len_fns_data(fns: Val, ptw_m: Val, lp_m: Val, dead_m: Val, mod_data: Val) -> Val {
    let dref = if mod_data.is_none() {
        HashMap::new()
    } else {
        xa_air_ipa2_scan_data(mod_data, HashMap::new())
    };
    let esc_m = xa_air_r9al_esc_fns(fns, dref);
    let bad_m = tail(xa_air_r3lp_scan_c_fns(fns, HashMap::new(), dref));
    let lpres_m = xa_air_r18al_lpres_collect(fns, ptw_m, bad_m, lp_m, xa_list_len(fns));
    let dead2 = xa_air_r9al_dead_priv(fns, ptw_m, xa_air_r7m_ref_fns(fns, dref), dead_m);
    xa_air_r18al_rounds(fns, ptw_m, lp_m, lpres_m, esc_m, dead2, 6)
}

/// Post-R10 interprocedural `(len-is N)` pass: re-runs `xa-air-r18lp-collect` + `xa-air-opt-r18-prop-arg-len-fns-data`
/// after `r10-thread-hot-ult` & `r13-scale-guard` simplify bounds guards, unlocking `(len-is N)` across mutually calling
/// header-safe `__pwf` functions and their PTW wrappers!
pub fn xa_air_opt_r18_post_r10_len_data(fns: Val, mod_data: Val) -> Val {
    let dref = if mod_data.is_none() {
        HashMap::new()
    } else {
        xa_air_ipa2_scan_data(mod_data, HashMap::new())
    };
    let ptw_m = xa_air_r3_ptw_twins_map(fns);
    let bad0 = tail(xa_air_r3lp_scan_c_fns(fns, HashMap::new(), dref));
    let lp_m = xa_air_r18lp_collect(fns, ptw_m, bad0, HashMap::new(), xa_list_len(fns));
    let dead_m = xa_air_r7m_dead_ptw_map_data(fns, ptw_m, mod_data);
    xa_air_opt_r18_prop_arg_len_fns_data(fns, ptw_m, lp_m, dead_m, mod_data)
}

// local
fn xa_air_r18rf_op_rng(op: Val, rm: Val) -> Val {
    if al_eq(xa_air_v_op_tag(op), sym("imm-i")) {
        let k = xa_air_v_op_arg1(op);
        if al_truthy(&(xa_air_s3_fixnum_p(k))) {
            cons(k, k)
        } else {
            None
        }
    } else if al_eq(xa_air_v_op_tag(op), sym("var")) {
        rm.get(xa_air_v_op_arg1(op))
    } else {
        None
    }
}

// local
fn xa_air_r18rf_range_fact(fs: Val) -> Val {
    if fs.is_none() {
        None
    } else if (pairp(head(fs)) &&
        (head(head(fs)).to_string() == "range") &&
        (xa_list_len(head(fs)) == 3) &&
        al_truthy(&(xa_air_s3_fixnum_p(nth(1, head(fs))))) &&
        al_truthy(&(xa_air_s3_fixnum_p(nth(2, head(fs))))) &&
        (nth(1, head(fs)) <= nth(2, head(fs)))) {
        cons(nth(1, head(fs)), nth(2, head(fs)))
    } else {
        xa_air_r18rf_range_fact(tail(fs))
    }
}

// local
fn xa_air_r18rf_seed_params(ps: Val, rm: Val) -> Val {
    if ps.is_none() {
        rm
    } else {
        let p = head(ps);
        let pnm = xa_air_v_param_name(p);
        let pty = xa_air_v_param_type(p).to_string();
        let r = (if (pty == "i64") { xa_air_r18rf_range_fact(xa_air_v_param_facts(p)) } else { None });
        xa_air_r18rf_seed_params(tail(ps), (if pairp(r) { map_put(rm, pnm, r) } else { rm }))
    }
}

/// Recognize exact non-negative Granlund-Montgomery signed remainder `x - q * d` (`2 <= d <= 65536`, non-pow2):
/// verifies `(M, s) == (xa-air-opt-sdiv-magic d)` and `0 <= lo(x) <= hi(x) <= 2^50` -> exact range `[0, d - 1]`.
// local
fn xa_air_r18rf_srem_d(xnm: String, qdnm: String, def_m: Val, rm: Val) -> i64 {
    let xr = rm.get(xnm);
    let qdi = def_m.get(qdnm);
    if (xr.is_none() ||
        (head(xr) < 0) ||
        (tail(xr) > 1125899906842624) ||
        qdi.is_none() ||
        (!(xa_air_inst_op(qdi).to_string() == "l.mul"))) {
        -1
    } else {
        let qas = xa_air_inst_args(qdi);
        if (!((xa_list_len(qas) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, qas)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, qas)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, qas))))))) {
            -1
        } else {
            let d = xa_air_v_op_arg1(nth(1, qas));
            let qnm = xa_air_v_op_arg1(nth(0, qas));
            if ((d < 2) || (d > 65536) || (xa_air_opt_u64_pow2_exp(d) >= 1)) {
                -1
            } else {
                let mg = xa_air_opt_sdiv_magic(d);
                let s = head(mg);
                let ms = xa_air_opt_i64_wrap(tail(mg));
                let qi = def_m.get(qnm);
                let v1nm = (if (s == 0) { qnm } else { (if ((!qi.is_none()) &&
                    (xa_air_inst_op(qi).to_string() == "l.sar") &&
                    (xa_list_len(xa_air_inst_args(qi)) == 2) &&
                    al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(qi))), sym("var")) &&
                    al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(qi))), sym("imm-i")) &&
                    (xa_air_v_op_arg1(nth(1, xa_air_inst_args(qi))) == s)) { xa_air_v_op_arg1(nth(0, xa_air_inst_args(qi))) } else { None }) });
                let v1i = (if v1nm.is_none() { None } else { def_m.get(v1nm) });
                let v0nm = (if v1nm.is_none() { None } else { (if (ms >= 0) { v1nm } else { (if ((!v1i.is_none()) &&
                    (xa_air_inst_op(v1i).to_string() == "l.add") &&
                    (xa_list_len(xa_air_inst_args(v1i)) == 2) &&
                    al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(v1i))), sym("var")) &&
                    al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(v1i))), sym("var")) &&
                    (xa_air_v_op_arg1(nth(1, xa_air_inst_args(v1i))) == xnm)) { xa_air_v_op_arg1(nth(0, xa_air_inst_args(v1i))) } else { None }) }) });
                let v0i = (if v0nm.is_none() { None } else { def_m.get(v0nm) });
                if ((!v0i.is_none()) &&
                    (xa_air_inst_op(v0i).to_string() == "l.mulh") &&
                    (xa_list_len(xa_air_inst_args(v0i)) == 2) &&
                    al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(v0i))), sym("var")) &&
                    (xa_air_v_op_arg1(nth(0, xa_air_inst_args(v0i))) == xnm) &&
                    al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(v0i))), sym("imm-i")) &&
                    (xa_air_v_op_arg1(nth(1, xa_air_inst_args(v0i))) == ms)) {
                    d
                } else {
                    -1
                }
            }
        }
    }
}

// local
fn xa_air_r18rf_inst_rng(op: String, as_: Val, vt: Val, def_m: Val, rm: Val) -> Val {
    if ((op == "l.and") &&
        (xa_list_len(as_) == 2) &&
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
        al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))) &&
        (xa_air_v_op_arg1(nth(1, as_)) >= 0)) {
        cons(0, xa_air_v_op_arg1(nth(1, as_)))
    } else if ((op == "l.sar") &&
        (xa_list_len(as_) == 2) &&
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
        al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))))) {
        let r0 = xa_air_r18rf_op_rng(nth(0, as_), rm);
        let s = xa_air_v_op_arg1(nth(1, as_));
        if (pairp(r0) && (s >= 0) && (s <= 63)) {
            cons((head(r0) >> (s & 63)), (tail(r0) >> (s & 63)))
        } else {
            None
        }
    } else if ((op == "l.shl") &&
        (xa_list_len(as_) == 2) &&
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
        al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))))) {
        let r0 = xa_air_r18rf_op_rng(nth(0, as_), rm);
        let s = xa_air_v_op_arg1(nth(1, as_));
        if (pairp(r0) &&
            (s >= 0) &&
            (s <= 3) &&
            (head(r0) >= -144115188075855872) &&
            (tail(r0) <= 144115188075855871)) {
            cons(al_wrap((head(r0) << (s & 63))), al_wrap((tail(r0) << (s & 63))))
        } else {
            None
        }
    } else if ((op == "l.add") && (xa_list_len(as_) == 2)) {
        let r0 = xa_air_r18rf_op_rng(nth(0, as_), rm);
        let r1 = xa_air_r18rf_op_rng(nth(1, as_), rm);
        if (pairp(r0) &&
            pairp(r1) &&
            (head(r0) >= -288230376151711744) &&
            (tail(r0) <= 288230376151711743) &&
            (head(r1) >= -288230376151711744) &&
            (tail(r1) <= 288230376151711743)) {
            cons(al_wrap((head(r0) + head(r1))), al_wrap((tail(r0) + tail(r1))))
        } else {
            None
        }
    } else if ((op == "l.sub") && (xa_list_len(as_) == 2)) {
        let d = if (al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))) {
            xa_air_r18rf_srem_d(xa_air_v_op_arg1(nth(0, as_)), xa_air_v_op_arg1(nth(1, as_)), def_m, rm)
        } else {
            -1
        };
        if (d > 0) {
            cons(0, al_wrap((d - 1)))
        } else {
            let r0 = xa_air_r18rf_op_rng(nth(0, as_), rm);
            let r1 = xa_air_r18rf_op_rng(nth(1, as_), rm);
            if (pairp(r0) &&
                pairp(r1) &&
                (head(r0) >= -288230376151711744) &&
                (tail(r0) <= 288230376151711743) &&
                (head(r1) >= -288230376151711744) &&
                (tail(r1) <= 288230376151711743)) {
                cons(al_wrap((head(r0) - tail(r1))), al_wrap((tail(r0) - head(r1))))
            } else {
                None
            }
        }
    } else if ((op == "l.sext") &&
        (xa_list_len(as_) == 2) &&
        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
        ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i64") &&
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
        ((xa_air_v_op_type(nth(1, as_), vt)).to_string() == "i32")) {
        cons(-2147483648, 2147483647)
    } else if ((op == "l.zext") &&
        (xa_list_len(as_) == 2) &&
        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
        ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i64") &&
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
        ((xa_air_v_op_type(nth(1, as_), vt)).to_string() == "i32")) {
        cons(0, 4294967295)
    } else {
        None
    }
}

// local
fn xa_air_r18rf_fold_iv(iv: Vec<Val>, i: i64, n: i64, vt: Val, def_m: Val, href_m: Val, rm: Val, sub_m: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        vec![(if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { iv }), rm, sub_m, chg]
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let ds = xa_air_inst_dsts(ins);
        let one_d = (
            pairp(ds) &&
            (tail(ds).is_none() && (xa_air_inst_attrs(ins).is_none() && xa_air_inst_facts(ins).is_none()))
        );
        let dnm = (if al_truthy(&(one_d)) { xa_air_v_dst_name(head(ds)) } else { "" });
        let dty = (if al_truthy(&(one_d)) { xa_air_v_dst_type(head(ds)).to_string() } else { "" });
        let repl = (if (!al_truthy(&(one_d))) { None } else { (if ((op == "l.sar") &&
            (dty == "i64") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i"))) { {
            let xnm = xa_air_v_op_arg1(nth(0, as_));
            let s = xa_air_v_op_arg1(nth(1, as_));
            let xr = rm.get(xnm);
            let xi = def_m.get(xnm);
            if ((s == 63) && pairp(xr) && (head(xr) >= 0)) {
                vec![sym("imm-i"), 0]
            } else if (al_truthy(&(xa_air_s3_fixnum_p(s))) &&
                (s >= 1) &&
                (s <= 3) &&
                (!xi.is_none()) &&
                (xa_air_inst_op(xi).to_string() == "l.shl") &&
                (xa_list_len(xa_air_inst_args(xi)) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(xi))), sym("var")) &&
                al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(xi))), sym("imm-i")) &&
                (xa_air_v_op_arg1(nth(1, xa_air_inst_args(xi))) == s)) {
                let wnm = xa_air_v_op_arg1(nth(0, xa_air_inst_args(xi)));
                let wr = rm.get(wnm);
                if (pairp(wr) && (head(wr) >= -144115188075855872) && (tail(wr) <= 144115188075855871)) {
                    vec![sym("var"), wnm]
                } else {
                    None
                }
            } else if (al_truthy(&(xa_air_s3_fixnum_p(s))) &&
                (s >= 1) &&
                (s <= 3) &&
                (!xi.is_none()) &&
                ((xa_air_inst_op(xi).to_string() == "l.add") || (xa_air_inst_op(xi).to_string() == "l.sub")) &&
                (xa_list_len(xa_air_inst_args(xi)) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(xi))), sym("var")) &&
                al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(xi))), sym("imm-i")) &&
                al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, xa_air_inst_args(xi))))))) {
                let aop = xa_air_inst_op(xi).to_string();
                let shnm = xa_air_v_op_arg1(nth(0, xa_air_inst_args(xi)));
                let k2 = xa_air_v_op_arg1(nth(1, xa_air_inst_args(xi)));
                let msk = al_wrap((al_wrap((1 << (s & 63))) - 1));
                let shi = def_m.get(shnm);
                if (((k2 & msk) == 0) &&
                    (k2 >= -1152921504606846976) &&
                    (k2 <= 1152921504606846975) &&
                    (!shi.is_none()) &&
                    (xa_air_inst_op(shi).to_string() == "l.shl") &&
                    (xa_list_len(xa_air_inst_args(shi)) == 2) &&
                    al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(shi))), sym("var")) &&
                    al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(shi))), sym("imm-i")) &&
                    (xa_air_v_op_arg1(nth(1, xa_air_inst_args(shi))) == s)) {
                    let wnm = xa_air_v_op_arg1(nth(0, xa_air_inst_args(shi)));
                    let wr = rm.get(wnm);
                    let k = (k2 >> (s & 63));
                    if (pairp(wr) &&
                        (head(wr) >= -72057594037927936) &&
                        (tail(wr) <= 72057594037927935) &&
                        (k >= -72057594037927936) &&
                        (k <= 72057594037927935)) {
                        vec![sym("inst"), aop, vec![vec![sym("var"), wnm], vec![sym("imm-i"), k]]]
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } } else { (if ((op == "l.sext") &&
            (dty == "i64") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) &&
            ((xa_air_v_op_arg1(nth(0, as_))).to_string() == "i64") &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))) { {
            let ti = def_m.get(xa_air_v_op_arg1(nth(1, as_)));
            if ((!ti.is_none()) &&
                (xa_air_inst_op(ti).to_string() == "l.trunc") &&
                (xa_list_len(xa_air_inst_args(ti)) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(ti))), sym("imm-type")) &&
                ((xa_air_v_op_arg1(nth(0, xa_air_inst_args(ti)))).to_string() == "i32") &&
                al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(ti))), sym("var"))) {
                let xnm = xa_air_v_op_arg1(nth(1, xa_air_inst_args(ti)));
                let xr = rm.get(xnm);
                if (pairp(xr) && (head(xr) >= -2147483648) && (tail(xr) <= 2147483647)) {
                    vec![sym("var"), xnm]
                } else {
                    None
                }
            } else {
                None
            }
        } } else { (if ((op == "l.eq") &&
            (dty == "b1") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))) { {
            let a0 = xa_air_v_op_arg1(nth(0, as_));
            let a1 = xa_air_v_op_arg1(nth(1, as_));
            let i0 = def_m.get(a0);
            let r1 = rm.get(a1);
            if (pairp(r1) &&
                (head(r1) >= -2147483648) &&
                (tail(r1) <= 2147483647) &&
                (!i0.is_none()) &&
                (xa_air_inst_op(i0).to_string() == "l.sext") &&
                (xa_list_len(xa_air_inst_args(i0)) == 2) &&
                al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(i0))), sym("var"))) {
                let ti = def_m.get(xa_air_v_op_arg1(nth(1, xa_air_inst_args(i0))));
                if ((!ti.is_none()) &&
                    (xa_air_inst_op(ti).to_string() == "l.trunc") &&
                    (xa_list_len(xa_air_inst_args(ti)) == 2) &&
                    al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(ti))), sym("imm-type")) &&
                    ((xa_air_v_op_arg1(nth(0, xa_air_inst_args(ti)))).to_string() == "i32") &&
                    (nth(1, xa_air_inst_args(ti)) == vec![sym("var"), a1])) {
                    sym("b1-true")
                } else {
                    None
                }
            } else {
                None
            }
        } } else { (if (((op == "l.le") || (op == "l.ge") || (op == "l.lt") || (op == "l.ult")) &&
            (dty == "b1") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))))) { {
            let r0 = rm.get(xa_air_v_op_arg1(nth(0, as_)));
            let k = xa_air_v_op_arg1(nth(1, as_));
            if r0.is_none() {
                None
            } else if ((op == "l.le") && (tail(r0) <= k)) {
                sym("b1-true")
            } else if ((op == "l.ge") && (head(r0) >= k)) {
                sym("b1-true")
            } else if ((op == "l.lt") && (head(r0) >= k)) {
                sym("b1-false")
            } else if ((op == "l.ult") && (k >= 0) && (head(r0) >= 0) && (tail(r0) < k)) {
                sym("b1-true")
            } else {
                None
            }
        } } else { None }) }) }) }) });
        if (al_eq(repl, sym("b1-true")) || al_eq(repl, sym("b1-false"))) {
            let ni = xa_air_mk_inst(
                ds,
                "l.eq",
                if al_eq(repl, sym("b1-true")) {
                    vec![vec![sym("imm-i"), 0], vec![sym("imm-i"), 0]]
                } else {
                    vec![vec![sym("imm-i"), 0], vec![sym("imm-i"), 1]]
                },
                None,
                xa_air_inst_src(ins),
                None
            );
            xa_air_r18rf_fold_iv(iv, al_wrap((i + 1)), n, vt, def_m, href_m, rm, sub_m, cons(ni, acc), true)
        } else if (pairp(repl) && al_eq(head(repl), sym("inst"))) {
            let ni = xa_air_mk_inst(ds, nth(1, repl), nth(2, repl), None, xa_air_inst_src(ins), None);
            let nr = xa_air_r18rf_inst_rng(nth(1, repl), nth(2, repl), vt, def_m, rm);
            xa_air_r18rf_fold_iv(iv, al_wrap((i + 1)), n, vt, def_m, href_m, (if pairp(nr) { map_put(rm, dnm, nr) } else { rm }), sub_m, cons(ni, acc), true)
        } else if ((!repl.is_none()) &&
            ((!href_m.contains_key(dnm)) ||
                al_eq(xa_air_v_op_tag(xa_air_opt_subst_resolve(repl, sub_m, 0)), sym("var")))) {
            let nr = xa_air_r18rf_op_rng(repl, rm);
            xa_air_r18rf_fold_iv(iv, al_wrap((i + 1)), n, vt, def_m, href_m, (if pairp(nr) { map_put(rm, dnm, nr) } else { rm }), map_put(sub_m, dnm, repl), acc, true)
        } else {
            let nr = if (al_truthy(&(one_d)) && (dty == "i64")) {
                xa_air_r18rf_inst_rng(op, as_, vt, def_m, rm)
            } else {
                None
            };
            xa_air_r18rf_fold_iv(iv, al_wrap((i + 1)), n, vt, def_m, href_m, (if pairp(nr) { map_put(rm, dnm, nr) } else { rm }), sub_m, cons(ins, acc), chg)
        }
    }
}

// local
fn xa_air_r18rf_rpo(rpo: Val, blks: Vec<Val>, bi: Val, preds_m: Val, idom: Val, vt: Val, def_m: Val, href_m: Val, nb: i64, rm_entry: Val, out_rm_m: Val, sub_m: Val, edits: Val, chg: Val) -> Val {
    if rpo.is_none() {
        vec![xa_air_r2_apply_edits(blks, 0, nb, edits, None), sub_m, chg]
    } else {
        let b = head(rpo);
        let blk = al_vec_ref(blks, b);
        let iv = xa_air_blk_insts(blk);
        let rm_in = if (b == 0) {
            rm_entry
        } else {
            xa_air_r20_rf_edge_rm(b, blks, bi, preds_m, def_m, vt, out_rm_m, idom)
        };
        let rm0 = xa_air_r18rf_seed_params(xa_air_blk_params(blk), rm_in);
        let r = xa_air_r18rf_fold_iv(iv, 0, iv.len(), vt, def_m, href_m, rm0, sub_m, None, None);
        let bchg = nth(3, r);
        let edits1 = if al_truthy(&(bchg)) {
            map_put(edits, b, xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                nth(0, r),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            ))
        } else {
            edits
        };
        xa_air_r18rf_rpo(tail(rpo), blks, bi, preds_m, idom, vt, def_m, href_m, nb, rm_entry, map_put(out_rm_m, b, nth(1, r)), nth(2, r), edits1, (if al_truthy(&(chg)) { chg } else { bchg }))
    }
}

pub fn xa_air_opt_r18_range_fold_fn(fn_: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        let blks = xa_air_fn_blocks(fn_);
        let nb = blks.len();
        let vt = xa_air_fn_valtbl(fn_);
        let bi = xa_air_fn_blkidx(fn_);
        let pri = xa_air_opt_blks_pri(blks, bi);
        let preds_m = nth(0, pri);
        let rpo = nth(1, pri);
        let idom = nth(2, pri);
        if (!(xa_list_len(rpo) == nb)) {
            fn_
        } else {
            let def_m = nth(
                0,
                xa_air_r1_scan_blks(blks, 0, nb, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new())
            );
            let href_m = xa_air_r18_href_blks(blks, 0, nb, HashMap::new());
            let rm0 = xa_air_r18rf_seed_params(xa_air_fn_params(fn_), HashMap::new());
            let r = xa_air_r18rf_rpo(rpo, blks, bi, preds_m, idom, vt, def_m, href_m, nb, rm0, HashMap::new(), HashMap::new(), HashMap::new(), None);
            if (!(al_truthy(&(nth(2, r))))) {
                fn_
            } else {
                let b1 = xa_air_opt_apply_subst_blks(nth(0, r), 0, nb, nth(1, r), None);
                let nf = xa_air_opt_rebuild_fn(fn_, b1);
                xa_air_opt_l_cfg_dce(xa_air_opt_l_fn_core(nf))
            }
        }
    }
}

/// Match `abs_v = (l.select (l.lt v 0) (l.sub 0 v) v)` (or flipped `(l.ge v 0)`); returns `(cons v neg_v)` or nil.
// local
fn xa_air_r18as_match_abs(anm: String, def_m: Val) -> Val {
    let ai = def_m.get(anm);
    if (ai.is_none() ||
        (!(xa_air_inst_op(ai).to_string() == "l.select")) ||
        (!(xa_list_len(xa_air_inst_args(ai)) == 3))) {
        None
    } else {
        let as_ = xa_air_inst_args(ai);
        let co = nth(0, as_);
        let to = nth(1, as_);
        let fo = nth(2, as_);
        if (!(al_eq(xa_air_v_op_tag(co), sym("var")) &&
            al_eq(xa_air_v_op_tag(to), sym("var")) &&
            al_eq(xa_air_v_op_tag(fo), sym("var")))) {
            None
        } else {
            let ci = def_m.get(xa_air_v_op_arg1(co));
            let cop = (if ci.is_none() { "" } else { xa_air_inst_op(ci).to_string() });
            let cas = (if ci.is_none() { None } else { xa_air_inst_args(ci) });
            let tnm = xa_air_v_op_arg1(to);
            let fnm = xa_air_v_op_arg1(fo);
            if (!((xa_list_len(cas) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) &&
                al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i")) &&
                (xa_air_v_op_arg1(nth(1, cas)) == 0))) {
                None
            } else {
                let vnm = xa_air_v_op_arg1(nth(0, cas));
                let negnm = (if ((cop == "l.lt") && (fnm == vnm)) { tnm } else { (if ((cop == "l.ge") && (tnm == vnm)) { fnm } else { None }) });
                let ni = (if negnm.is_none() { None } else { def_m.get(negnm) });
                if ((!ni.is_none()) &&
                    (xa_air_inst_op(ni).to_string() == "l.sub") &&
                    (xa_list_len(xa_air_inst_args(ni)) == 2) &&
                    (nth(0, xa_air_inst_args(ni)) == vec![sym("imm-i"), 0]) &&
                    (nth(1, xa_air_inst_args(ni)) == vec![sym("var"), vnm])) {
                    cons(vnm, negnm)
                } else {
                    None
                }
            }
        }
    }
}

// local
fn xa_air_r18as_is_neg_of(nnm: String, xnm: String, def_m: Val) -> bool {
    let ni = def_m.get(nnm);
    (
        (!ni.is_none()) &&
        (
            (xa_air_inst_op(ni).to_string() == "l.sub") &&
            (
                (xa_list_len(xa_air_inst_args(ni)) == 2) &&
                (
                    (nth(0, xa_air_inst_args(ni)) == vec![sym("imm-i"), 0]) &&
                    (nth(1, xa_air_inst_args(ni)) == vec![sym("var"), xnm])
                )
            )
        )
    )
}

// local
fn xa_air_r18as_rw_iv(iv: Vec<Val>, i: i64, n: i64, def_m: Val, vt: Val, fid: i64, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        vec![(if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { iv }), fid, chg]
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let ds = xa_air_inst_dsts(ins);
        if (!((op == "l.select") &&
            (xa_list_len(as_) == 3) &&
            xa_air_inst_attrs(ins).is_none() &&
            xa_air_inst_facts(ins).is_none() &&
            pairp(ds) &&
            tail(ds).is_none() &&
            (xa_air_v_dst_type(head(ds)).to_string() == "i64") &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")))) {
            xa_air_r18as_rw_iv(iv, al_wrap((i + 1)), n, def_m, vt, fid, cons(ins, acc), chg)
        } else {
            let cnm = xa_air_v_op_arg1(nth(0, as_));
            let tnm = xa_air_v_op_arg1(nth(1, as_));
            let fnm = xa_air_v_op_arg1(nth(2, as_));
            let ci = def_m.get(cnm);
            let cop = (if ci.is_none() { "" } else { xa_air_inst_op(ci).to_string() });
            let cas = (if ci.is_none() { None } else { xa_air_inst_args(ci) });
            let c_ok = (
                ((cop == "l.ge") || (cop == "l.lt")) &&
                (
                    (xa_list_len(cas) == 2) &&
                    (
                        al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) &&
                        (
                            ((xa_air_v_op_type(nth(0, cas), vt)).to_string() == "i64") &&
                            (al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i")) && (xa_air_v_op_arg1(nth(1, cas)) == 0))
                        )
                    )
                )
            );
            let m1 = if (al_truthy(&(c_ok)) && al_truthy(&(xa_air_r18as_is_neg_of(tnm, fnm, def_m)))) {
                xa_air_r18as_match_abs(fnm, def_m)
            } else {
                None
            };
            let m2 = if (al_truthy(&(c_ok)) && m1.is_none() && al_truthy(&(xa_air_r18as_is_neg_of(fnm, tnm, def_m)))) {
                xa_air_r18as_match_abs(tnm, def_m)
            } else {
                None
            };
            let mp = (if (!m1.is_none()) { m1 } else { m2 });
            if mp.is_none() {
                xa_air_r18as_rw_iv(iv, al_wrap((i + 1)), n, def_m, vt, fid, cons(ins, acc), chg)
            } else {
                let ynm = xa_air_v_op_arg1(nth(0, cas));
                let vnm = head(mp);
                let negnm = tail(mp);
                let neg_on_ge = (if (!m1.is_none()) { (cop == "l.ge") } else { (cop == "l.lt") });
                let src = xa_air_inst_src(ins);
                let r1 = xa_air_opt_fresh_var("_r18sx_", fid, vt);
                let xv = head(r1);
                let r2 = xa_air_opt_fresh_var("_r18sc_", tail(r1), vt);
                let cv = head(r2);
                let ix = xa_air_mk_inst(
                    vec![vec![xv, "i64"]],
                    "l.xor",
                    vec![vec![sym("var"), ynm], vec![sym("var"), vnm]],
                    None,
                    src,
                    None
                );
                let ic = xa_air_mk_inst(
                    vec![vec![cv, "b1"]],
                    (if al_truthy(&(neg_on_ge)) { "l.ge" } else { "l.lt" }),
                    vec![vec![sym("var"), xv], vec![sym("imm-i"), 0]],
                    None,
                    src,
                    None
                );
                let is = xa_air_mk_inst(
                    ds,
                    "l.select",
                    vec![vec![sym("var"), cv], vec![sym("var"), negnm], vec![sym("var"), vnm]],
                    None,
                    src,
                    None
                );
                xa_air_r18as_rw_iv(iv, al_wrap((i + 1)), n, def_m, vt, tail(r2), cons(is, cons(ic, cons(ix, acc))), true)
            }
        }
    }
}

// local
fn xa_air_r18as_blks(blks: Vec<Val>, b: i64, nb: i64, def_m: Val, vt: Val, fid: i64, acc: Val, chg: Val) -> Val {
    if (b >= nb) {
        cons((if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { blks }), chg)
    } else {
        let blk = al_vec_ref(blks, b);
        let iv = xa_air_blk_insts(blk);
        let r = xa_air_r18as_rw_iv(iv, 0, iv.len(), def_m, vt, fid, None, None);
        let nbk = if al_truthy(&(nth(2, r))) {
            xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                nth(0, r),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            )
        } else {
            blk
        };
        xa_air_r18as_blks(blks, al_wrap((b + 1)), nb, def_m, vt, nth(1, r), cons(nbk, acc), (if al_truthy(&(chg)) { chg } else { nth(2, r) }))
    }
}

pub fn xa_air_opt_r18_alg_sel_fn(fn_: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        let blks = xa_air_fn_blocks(fn_);
        let nb = blks.len();
        let vt = xa_air_fn_valtbl(fn_);
        let def_m = nth(
            0,
            xa_air_r1_scan_blks(blks, 0, nb, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new())
        );
        let r = xa_air_r18as_blks(blks, 0, nb, def_m, vt, 0, None, None);
        if (!al_truthy(&(tail(r)))) {
            fn_
        } else {
            xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn_, head(r)))
        }
    }
}

/// Direct AIR-L text wrapper for `xa-air-opt-r18-post-r10-len-data` (tags functions `mod-local` like `xa-air-r7m-dead-ptw-text`).
pub fn xa_air_opt_r18_prop_len_text(txt: String) -> String {
    let pr = xa_air_parse_str(txt);
    if head(pr).is_none() {
        panic!("{}", tail(pr));
    } else {
        let m = tail(pr);
        let fns = xa_air_r7m_tag_ml(xa_air_mod_funcs(m), None);
        let out = xa_air_opt_r18_post_r10_len_data(fns, xa_air_mod_data(m));
        xa_air_print_mod(xa_air_mk_mod(xa_air_mod_name(m), xa_air_mod_data(m), out, xa_air_mod_attrs(m)))
    }
}

/// Direct AIR-L text wrapper for `xa-air-opt-r17-post-mod-fn` (used by R17/R18 unit tests).
pub fn xa_air_opt_r17_post_mod_text(txt: String) -> String {
    let pr = xa_air_parse_str(txt);
    if head(pr).is_none() {
        panic!("{}", tail(pr));
    } else {
        let m = tail(pr);
        let fns = xa_air_mod_funcs(m);
        xa_air_print_mod(
            xa_air_mk_mod(
                xa_air_mod_name(m),
                xa_air_mod_data(m),
                xa_air_r17_map_fns(fns, None),
                xa_air_mod_attrs(m)
            )
        )
    }
}

// local
fn xa_air_r17_map_fns(fns: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        xa_air_r17_map_fns(tail(fns), cons(xa_air_opt_r17_post_mod_fn(head(fns)), acc))
    }
}

pub fn xa_air_opt_r17_post_mod_fn(fn_: Val) -> Val {
    if al_truthy(&(xa_air_ptw_cold_wrap_p(fn_))) {
        fn_
    } else {
        let u0 = xa_air_opt_r17_unroll_const_fn(fn_);
        let u1 = (if al_eq(u0, fn_) { fn_ } else { xa_air_r2j_loop(u0, 16) });
        let u2 = xa_air_opt_r17_untag_select_fn(u1);
        let u3 = if al_eq(u2, fn_) {
            fn_
        } else {
            xa_air_opt_l_cfg_dce(xa_air_opt_r5_stride_bce_fn(xa_air_opt_r6_vec_len_opt_fn(u2)))
        };
        let rf1 = xa_air_opt_r18_range_fold_fn(u3);
        let mid = xa_air_opt_r17_storex_fwd_fn(xa_air_opt_r22_fn(xa_air_opt_r20_dup_disp_fn(xa_air_opt_r18_alg_sel_fn(xa_air_opt_r17_prom_entry_loop_fn(xa_air_opt_r17_inv_bparam_fn(rf1))))));
        let rf2 = (if al_eq(mid, rf1) { mid } else { xa_air_opt_r18_range_fold_fn(mid) });
        xa_air_opt_r19_simd_early_exit_fn(xa_air_opt_r19_sentinel_bce_fn(xa_air_opt_r17_hot_layout_fn(xa_air_opt_r17_stlf_sink_fn(rf2))))
    }
}

