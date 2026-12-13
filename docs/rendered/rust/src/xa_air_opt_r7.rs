// [Alien pure view (rust) | 83 fns, 0 structs | 0 effectful]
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
    if ((rem <= 0) || (budget <= 0) || (nb > 2400)) {
        fn_
    } else {
        let hit = xa_air_opt_ll_find_site_ex(
            0,
            nb,
            xa_air_fn_name(fn_),
            xa_air_fn_rets(fn_),
            ceff,
            blocks,
            xa_air_fn_valtbl(fn_),
            cands,
            budget,
            2600,
            None
        );
        if hit.is_none() {
            fn_
        } else {
            xa_air_r16il_loop(xa_air_opt_ll_apply_pub(fn_, hit), cands, al_wrap((rem - 1)), al_wrap((budget - nth(4, hit))))
        }
    }
}

// local
fn xa_air_r16il_map(fns: Val, ptw_m: Val, cands: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        let fn_ = head(fns);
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
        let f1 = (if al_truthy(&(ok)) { xa_air_r16il_loop(fn_, cands, 24, 1600) } else { fn_ });
        let f2 = if al_eq(f1, fn_) {
            fn_
        } else {
            xa_air_opt_l_cfg_dce(xa_air_opt_r5_stride_bce_fn(xa_air_opt_r6_vec_len_opt_fn(f1)))
        };
        xa_air_r16il_map(tail(fns), ptw_m, cands, cons(f2, acc))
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
    } else {
        if del_m.contains_key(i) {
            xa_air_r16ds_pack_d2_emit(iv, al_wrap((i + 1)), n, del_m, rep_m, acc)
        } else if rep_m.contains_key(i) {
            xa_air_r16ds_pack_d2_emit(iv, al_wrap((i + 1)), n, del_m, rep_m, xa_append_fast(reverse(rep_m.get(i)), acc))
        } else {
            xa_air_r16ds_pack_d2_emit(iv, al_wrap((i + 1)), n, del_m, rep_m, cons(al_vec_ref(iv, i), acc))
        }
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

/// Collision-free fresh renaming of every SSA var defined in `ps`/`iv` via `xa-air-opt-loop-fresh-blk`!
// local
fn xa_air_r16a4_ren_ps(ps: Val, sfx: String, idx: i64, vt: Val, taken: Val, sm: Val, acc: Val) -> Val {
    if ps.is_none() {
        vec![reverse(acc), sm, taken]
    } else {
        let p = head(ps);
        let nm = xa_air_v_param_name(p);
        let nn = xa_air_opt_loop_fresh_blk(concat(nm, sfx), "", idx, vt, taken);
        xa_air_r16a4_ren_ps(tail(ps), sfx, al_wrap((idx + 1)), vt, map_put(taken, nn, true), map_put(sm, nm, vec![sym("var"), nn]), cons(vec![nn, xa_air_v_param_type(p), xa_air_v_param_facts(p)], acc))
    }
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
        let as1 = xa_air_opt_subst_ops(xa_air_inst_args(ins), sm, None);
        let dr = xa_air_r16a4_ren_ds(xa_air_inst_dsts(ins), sfx, i, vt, taken, sm, None);
        xa_air_r16a4_ren_iv(iv, al_wrap((i + 1)), n, sfx, vt, nth(2, dr), nth(1, dr), cons(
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
    if ((!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) ||
        al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(fn_), "opt-size"))) ||
        al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(fn_), "wproof-body")))) {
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

