// [Alien pure view (rust) | 138 fns, 0 structs | 3 effectful]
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
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Push a pure unary op expression onto the Wasm stack; returns `(list acc mc valtype)`.
// local
fn xa_be_wasm_push_unary(ins: Val, op: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let args = xa_air_inst_args(ins);
    let ty = xa_be_wasm_imm_type(args);
    let src = (if ty.is_none() { head(args) } else { nth(1, args) });
    let d = head(xa_air_inst_dsts(ins));
    let dt = xa_be_wasm_tyname(xa_air_v_dst_type(d));
    let sty = xa_be_wasm_opty(src, fx);
    xa_be_wasm_str_case(
        op,
        "l.zext"(
            if (sty == "b1") {
                {
                    let r = xa_be_wasm_op(src, 127, None, fx, mc, acc);
                    vec![cons(173, head(r)), tail(r), 126]
                }
            } else {
                {
                    let r = xa_be_wasm_op(src, 126, None, fx, mc, acc);
                    let zm = xa_be_wasm_zmask(sty);
                    vec![
                        (if zm.is_none() { head(r) } else { (if (zm == 4294967295) { cons(173, cons(167, head(r))) } else { cons(131, xa_obj_wasm_i64_const(zm, head(r))) }) }),
                        tail(r),
                        126
                    ]
                }
            }
        ),
        "l.sext"(
            if (sty == "b1") {
                {
                    let r = xa_be_wasm_op(src, 127, None, fx, mc, xa_obj_wasm_i64_const(0, acc));
                    vec![cons(125, cons(173, head(r))), tail(r), 126]
                }
            } else {
                {
                    let r = xa_be_wasm_op(src, 126, None, fx, mc, acc);
                    vec![xa_be_wasm_wrap(dt, xa_be_wasm_wrap(sty, head(r))), tail(r), 126]
                }
            }
        ),
        "l.trunc"(
            if (dt == "b1") {
                {
                    let r = xa_be_wasm_op(src, 126, None, fx, mc, acc);
                    vec![cons(113, xa_obj_wasm_i32_const(1, cons(167, head(r)))), tail(r), 127]
                }
            } else {
                {
                    let r = xa_be_wasm_op(src, 126, None, fx, mc, acc);
                    vec![xa_be_wasm_wrap(dt, head(r)), tail(r), 126]
                }
            }
        ),
        "l.bitcast"(
            {
                let svt = xa_be_wasm_vt(sty);
                let dvt = xa_be_wasm_vt(dt);
                if (al_eq(xa_air_v_op_tag(src), sym("imm-i")) && (dvt == 124)) {
                    vec![xa_obj_wasm_f64_const_bits(xa_air_v_op_arg1(src), acc), mc, 124]
                } else if (al_eq(xa_air_v_op_tag(src), sym("imm-i")) && (dvt == 125)) {
                    vec![xa_obj_wasm_f32_const_bits(xa_air_v_op_arg1(src), acc), mc, 125]
                } else {
                    let r = xa_be_wasm_op(src, svt, None, fx, mc, acc);
                    let a1 = (if ((svt == 125) && (dvt == 126)) { cons(172, cons(188, head(r))) } else { (if ((svt == 126) && (dvt == 125)) { cons(190, cons(167, head(r))) } else { xa_be_wasm_conv(svt, dvt, head(r)) }) });
                    let a2 = (if ((dvt == 126) && (dt == "i32") && (!(svt == 125))) { cons(196, a1) } else { a1 });
                    vec![a2, tail(r), dvt]
                }
            }
        ),
        "l.not"(
            if (dt == "b1") {
                {
                    let r = xa_be_wasm_op(src, 127, None, fx, mc, acc);
                    vec![cons(69, head(r)), tail(r), 127]
                }
            } else {
                {
                    let r = xa_be_wasm_op(src, 126, None, fx, mc, acc);
                    vec![xa_be_wasm_wrap(dt, cons(133, xa_obj_wasm_i64_const(-1, head(r)))), tail(r), 126]
                }
            }
        ),
        "l.neg"(
            {
                let r = xa_be_wasm_op(src, 126, None, fx, mc, xa_obj_wasm_i64_const(0, acc));
                vec![xa_be_wasm_wrap(dt, cons(125, head(r))), tail(r), 126]
            }
        ),
        "l.clz"(
            {
                let r = xa_be_wasm_op(src, 126, None, fx, mc, acc);
                vec![cons(121, head(r)), tail(r), 126]
            }
        ),
        "l.ctz"(
            {
                let r = xa_be_wasm_op(src, 126, None, fx, mc, acc);
                vec![cons(122, head(r)), tail(r), 126]
            }
        ),
        "l.popcnt"(
            {
                let r = xa_be_wasm_op(src, 126, None, fx, mc, acc);
                let zm = xa_be_wasm_zmask(dt);
                let a1 = (if zm.is_none() { head(r) } else { cons(131, xa_obj_wasm_i64_const(zm, head(r))) });
                vec![cons(123, a1), tail(r), 126]
            }
        ),
        "l.fsqrt"(
            {
                let f32p = (dt == "f32");
                let r = xa_be_wasm_op(src, (if al_truthy(&(f32p)) { 125 } else { 124 }), None, fx, mc, acc);
                vec![
                    cons((if al_truthy(&(f32p)) { 145 } else { 159 }), head(r)),
                    tail(r),
                    (if al_truthy(&(f32p)) { 125 } else { 124 })
                ]
            }
        ),
        ("l.ffloor"("l.fceil", "l.ftrunc"))(
            {
                let r = xa_be_wasm_op(src, 124, None, fx, mc, acc);
                let wop = (if (op == "l.fceil") { 155 } else { (if (op == "l.ffloor") { 156 } else { 157 }) });
                vec![cons(wop, head(r)), tail(r), 124]
            }
        ),
        "l.cvt.f64.i64"(
            {
                let f32p = (dt == "f32");
                let r = xa_be_wasm_op(src, 126, None, fx, mc, acc);
                vec![
                    cons((if al_truthy(&(f32p)) { 180 } else { 185 }), head(r)),
                    tail(r),
                    (if al_truthy(&(f32p)) { 125 } else { 124 })
                ]
            }
        ),
        "l.cvt.f32.f64"(
            {
                let r = xa_be_wasm_op(src, 124, None, fx, mc, acc);
                vec![cons(182, head(r)), tail(r), 125]
            }
        ),
        "l.cvt.f64.f32"(
            {
                let r = xa_be_wasm_op(src, 125, None, fx, mc, acc);
                vec![cons(187, head(r)), tail(r), 124]
            }
        ),
        else_(panic!("{}", concat("xa-be-wasm-push-unary: unexpected op ", op)))
    )
}

/// Push an integer comparison (`l.eq`..`l.uge`, optionally inverted for `br`), emitting 1-byte `i64.eqz`/`i32.eqz` for `== 0`.
pub fn xa_be_wasm_push_cmp(op: Val, args: Val, invert_p: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let eff = if (!al_truthy(&(invert_p))) {
        op
    } else {
        xa_be_wasm_str_case(
            op,
            "l.eq"("l.ne"),
            "l.ne"("l.eq"),
            "l.lt"("l.ge"),
            "l.ge"("l.lt"),
            "l.le"("l.gt"),
            "l.gt"("l.le"),
            "l.ult"("l.uge"),
            "l.uge"("l.ult"),
            "l.ule"("l.ugt"),
            "l.ugt"("l.ule"),
            else_(op)
        )
    };
    let vt = xa_be_wasm_cmp_vt(args, fx);
    let a0 = nth(0, args);
    let a1 = nth(1, args);
    if ((eff == "l.eq") && al_eq(xa_air_v_op_tag(a1), sym("imm-i")) && (xa_air_v_op_arg1(a1) == 0)) {
        let r = xa_be_wasm_op(a0, vt, None, fx, mc, acc);
        cons(cons((if (vt == 127) { 69 } else { 80 }), head(r)), tail(r))
    } else if ((eff == "l.eq") && al_eq(xa_air_v_op_tag(a0), sym("imm-i")) && (xa_air_v_op_arg1(a0) == 0)) {
        let r = xa_be_wasm_op(a1, vt, None, fx, mc, acc);
        cons(cons((if (vt == 127) { 69 } else { 80 }), head(r)), tail(r))
    } else {
        let r = xa_be_wasm_op2(args, vt, fx, mc, acc);
        let o64 = xa_be_wasm_str_case(
            eff,
            "l.eq"(81),
            "l.ne"(82),
            "l.lt"(83),
            "l.le"(87),
            "l.gt"(85),
            "l.ge"(89),
            "l.ult"(84),
            "l.ule"(88),
            "l.ugt"(86),
            else_(90)
        );
        let o32 = xa_be_wasm_str_case(
            eff,
            "l.eq"(70),
            "l.ne"(71),
            "l.lt"(72),
            "l.le"(76),
            "l.gt"(74),
            "l.ge"(78),
            "l.ult"(73),
            "l.ule"(77),
            "l.ugt"(75),
            else_(79)
        );
        cons(cons((if (vt == 127) { o32 } else { o64 }), head(r)), tail(r))
    }
}

/// Push a branch condition (optionally inverted), folding negated treed comparisons and `l.not` directly.
pub fn xa_be_wasm_push_br_cond(cond_op: Val, invert_p: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let tr = if al_eq(xa_air_v_op_tag(cond_op), sym("var")) {
        xa_be_wasm_tree_of(xa_air_v_op_arg1(cond_op), fx)
    } else {
        None
    };
    let top = (if tr.is_none() { "" } else { xa_air_inst_op(tr).to_string() });
    if ((top == "l.not") && (xa_be_wasm_tyname(xa_air_v_dst_type(head(xa_air_inst_dsts(tr)))) == "b1")) {
        xa_be_wasm_push_br_cond(head(xa_air_inst_args(tr)), (!al_truthy(&(invert_p))), fx, mc, acc)
    } else if ((top == "l.eq") ||
        (top == "l.ne") ||
        (top == "l.lt") ||
        (top == "l.le") ||
        (top == "l.gt") ||
        (top == "l.ge") ||
        (top == "l.ult") ||
        (top == "l.ule") ||
        (top == "l.ugt") ||
        (top == "l.uge")) {
        xa_be_wasm_push_cmp(top, xa_air_inst_args(tr), invert_p, fx, mc, acc)
    } else {
        let r = xa_be_wasm_op(cond_op, 127, None, fx, mc, acc);
        cons((if al_truthy(&(invert_p)) { cons(69, head(r)) } else { head(r) }), tail(r))
    }
}

/// Emit a treed single-use pure instruction inline onto the Wasm stack, converted to valtype `want`.
pub fn xa_be_wasm_emit_tree(ins: Val, want: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let op = xa_air_inst_op(ins).to_string();
    let args = xa_air_inst_args(ins);
    let d = head(xa_air_inst_dsts(ins));
    let dn = xa_air_v_dst_name(d);
    let dt = xa_be_wasm_tyname(xa_air_v_dst_type(d));
    let res = xa_be_wasm_str_case(
        op,
        "l.add"(xa_be_wasm_push_alu(ins, 124, 106, fx, mc, acc)),
        "l.sub"(xa_be_wasm_push_alu(ins, 125, 107, fx, mc, acc)),
        "l.mul"(xa_be_wasm_push_alu(ins, 126, 108, fx, mc, acc)),
        "l.and"(xa_be_wasm_push_alu(ins, 131, 113, fx, mc, acc)),
        "l.or"(xa_be_wasm_push_alu(ins, 132, 114, fx, mc, acc)),
        "l.xor"(xa_be_wasm_push_alu(ins, 133, 115, fx, mc, acc)),
        ("l.eq"("l.ne", "l.lt", "l.le", "l.gt", "l.ge", "l.ult", "l.ule", "l.ugt", "l.uge"))(
            {
                let r = xa_be_wasm_push_cmp(op, args, None, fx, mc, acc);
                vec![head(r), tail(r), 127]
            }
        ),
        ("l.shl"("l.shr", "l.sar"))(
            {
                let r0 = xa_be_wasm_op(nth(0, args), 126, None, fx, mc, acc);
                let zm = xa_be_wasm_zmask(dt);
                let a1 = (if ((op == "l.shr") && (!zm.is_none())) { if (zm == 4294967295) {
                    cons(173, cons(167, head(r0)))
                } else {
                    cons(131, xa_obj_wasm_i64_const(zm, head(r0)))
                } } else { (if ((op == "l.sar") && (!zm.is_none())) { xa_be_wasm_wrap(dt, head(r0)) } else { head(r0) }) });
                let r1 = xa_be_wasm_op(nth(1, args), 126, None, fx, tail(r0), a1);
                let opc = (if (op == "l.shl") { 134 } else { (if (op == "l.shr") { 136 } else { 135 }) });
                vec![xa_be_wasm_wrap(dt, cons(opc, head(r1))), tail(r1), 126]
            }
        ),
        ("l.fadd"("l.fsub", "l.fmul", "l.fdiv"))(
            {
                let f32p = (dt == "f32");
                let vt = (if al_truthy(&(f32p)) { 125 } else { 124 });
                let r = xa_be_wasm_op2(args, vt, fx, mc, acc);
                let opc = xa_be_wasm_str_case(
                    op,
                    "l.fadd"((if al_truthy(&(f32p)) { 146 } else { 160 })),
                    "l.fsub"((if al_truthy(&(f32p)) { 147 } else { 161 })),
                    "l.fmul"((if al_truthy(&(f32p)) { 148 } else { 162 })),
                    else_((if al_truthy(&(f32p)) { 149 } else { 163 }))
                );
                vec![cons(opc, head(r)), tail(r), vt]
            }
        ),
        ("l.val.bits"("l.ptr.to.i64", "l.i64.to.ptr", "l.val.from.i64", "h.refine"))(
            {
                let vt = xa_be_wasm_vt(dt);
                let r = xa_be_wasm_op(head(args), vt, None, fx, mc, acc);
                vec![head(r), tail(r), vt]
            }
        ),
        "l.fix.word"(
            {
                let r = xa_be_wasm_op(head(args), 126, None, fx, mc, acc);
                vec![
                    if (!((xa_air_v_get_attr(xa_air_inst_attrs(ins), "tag0")).is_none())) {
                        head(r)
                    } else {
                        cons(131, xa_obj_wasm_i64_const(-8, head(r)))
                    },
                    tail(r),
                    126
                ]
            }
        ),
        "l.tag"(
            {
                let r = xa_be_wasm_op(head(args), 126, None, fx, mc, acc);
                vec![cons(124, xa_obj_wasm_i64_const(xa_air_v_op_arg1(nth(1, args)), head(r))), tail(r), 126]
            }
        ),
        "l.addr"(
            {
                let r = xa_be_wasm_op(head(args), 126, None, fx, mc, acc);
                vec![cons(131, xa_obj_wasm_i64_const(-8, head(r))), tail(r), 126]
            }
        ),
        "l.select"(
            {
                let vt = xa_be_wasm_vt(dt);
                let r0 = xa_be_wasm_op(nth(1, args), vt, None, fx, mc, acc);
                let r1 = xa_be_wasm_op(nth(2, args), vt, None, fx, tail(r0), head(r0));
                let r2 = xa_be_wasm_op(nth(0, args), 127, None, fx, tail(r1), head(r1));
                vec![xa_obj_wasm_select(head(r2)), tail(r2), vt]
            }
        ),
        "l.rotr32"(
            {
                let r0 = xa_be_wasm_op(nth(0, args), 127, None, fx, mc, acc);
                let r1 = xa_be_wasm_op(nth(1, args), 127, None, fx, tail(r0), head(r0));
                vec![cons((if (dt == "i32") { 172 } else { 173 }), cons(120, head(r1))), tail(r1), 126]
            }
        ),
        "l.alloca"(
            {
                let off = fx.get("alloca").get(dn);
                vec![
                    if (off == 0) {
                        xa_be_wasm_asm(acc, lget(fx.get("tlow")), op(173))
                    } else {
                        xa_be_wasm_asm(acc, lget(fx.get("tlow")), op(173), i64(off), op(124))
                    },
                    mc,
                    126
                ]
            }
        ),
        "l.sym.addr"(
            {
                let lbl = xa_air_v_op_arg1(head(args)).to_string();
                let fnm = xa_be_wasm_code_lbl_name(lbl, mc);
                vec![
                    if fnm.is_none() {
                        xa_be_wasm_addr64(lbl, 0, acc)
                    } else {
                        cons(vec![sym("tslot"), fnm], acc)
                    },
                    mc,
                    126
                ]
            }
        ),
        ("v.add"("v.sub", "v.mul", "v.div", "v.min", "v.max", "v.and", "v.or", "v.xor", "v.cmpeq", "v.cmpgt"))(
            {
                let r = xa_be_wasm_push_vbin(ins, op, fx, mc, acc);
                vec![head(r), tail(r), 123]
            }
        ),
        "v.sqrt"(
            {
                let r = xa_be_wasm_push_vsqrt(ins, fx, mc, acc);
                vec![head(r), tail(r), 123]
            }
        ),
        else_(xa_be_wasm_push_unary(ins, op, fx, mc, acc))
    );
    cons(xa_be_wasm_conv(nth(2, res), want, nth(0, res)), nth(1, res))
}

/// Count `local.get` (32), `local.set` (33), and `local.tee` (34) occurrences per local in a resolved body.
// local
fn xa_be_wasm_peep_count(xs: Val, gc: Val, sc: Val, tc: Val) -> Val {
    if xs.is_none() {
        vec![gc, sc, tc]
    } else if pairp(head(xs)) {
        xa_be_wasm_peep_count(tail(xs), gc, sc, tc)
    } else if (head(xs) == 32) {
        let r = xa_obj_wasm_pp_uleb(tail(xs), 0, 1);
        let idx = head(r);
        let c = gc.get(idx);
        xa_be_wasm_peep_count(tail(r), map_put(gc, idx, (if c.is_none() { 1 } else { al_wrap((c + 1)) })), sc, tc)
    } else if (head(xs) == 33) {
        let r = xa_obj_wasm_pp_uleb(tail(xs), 0, 1);
        let idx = head(r);
        let c = sc.get(idx);
        xa_be_wasm_peep_count(tail(r), gc, map_put(sc, idx, (if c.is_none() { 1 } else { al_wrap((c + 1)) })), tc)
    } else if (head(xs) == 34) {
        let r = xa_obj_wasm_pp_uleb(tail(xs), 0, 1);
        let idx = head(r);
        let c = tc.get(idx);
        xa_be_wasm_peep_count(tail(r), gc, sc, map_put(tc, idx, (if c.is_none() { 1 } else { al_wrap((c + 1)) })))
    } else {
        xa_be_wasm_peep_count(head(xa_obj_wasm_pp_copy_imm(head(xs), tail(xs), None)), gc, sc, tc)
    }
}

/// Wave 2 outlined compact helper stub specs (registered at low indices < 128 for 2-byte calls).
pub fn xa_be_wasm_diet_stub_specs() -> Val {
    vec![
        vec!["__wasm_pro_nat", vec!["i32"], None, vec![127], None],
        vec!["__wasm_pro_nat_ng", vec!["i32"], None, vec![127], None],
        vec!["__wasm_epi_ssp", vec!["i32"], None, vec![127], None],
        vec!["__wasm_pro_ssp384", None, None, None, None],
        vec!["__wasm_pro_ssp384_ng", None, None, None, None],
        vec!["__wasm_epi_ssp384", None, None, None, None],
        vec!["__wasm_ld32", vec!["i64"], vec!["i64"], vec![126], vec![126]],
        vec!["__wasm_ld32_o", vec!["i64", "i64"], vec!["i64"], vec![126, 126], vec![126]],
        vec!["__wasm_st32", vec!["i64", "i64"], None, vec![126, 126], None],
        vec!["__wasm_st32_o", vec!["i64", "i64", "i64"], None, vec![126, 126, 126], None],
        vec!["__wasm_ld64_x8", vec!["i64", "i64", "i64"], vec!["i64"], vec![126, 126, 126], vec![126]],
        vec!["__wasm_st64_x8", vec!["i64", "i64", "i64", "i64"], None, vec![126, 126, 126, 126], None],
        vec!["__wasm_ld64_x8_11", vec!["i64", "i64"], vec!["i64"], vec![126, 126], vec![126]],
        vec!["__wasm_st64_x8_11", vec!["i64", "i64", "i64"], None, vec![126, 126, 126], None],
        vec!["__wasm_ld32_x4", vec!["i64", "i64", "i64"], vec!["i64"], vec![126, 126, 126], vec![126]],
        vec!["__wasm_st32_x4", vec!["i64", "i64", "i64", "i64"], None, vec![126, 126, 126, 126], None],
        vec!["__wasm_ld32_x4_11", vec!["i64", "i64"], vec!["i64"], vec![126, 126], vec![126]],
        vec!["__wasm_st32_x4_11", vec!["i64", "i64", "i64"], None, vec![126, 126, 126], None],
        vec!["__wasm_ld8u", vec!["i64"], vec!["i64"], vec![126], vec![126]],
        vec!["__wasm_ld8u_o", vec!["i64", "i64"], vec!["i64"], vec![126, 126], vec![126]],
        vec!["__wasm_ld8_x1_14", vec!["i64", "i64"], vec!["i64"], vec![126, 126], vec![126]],
        vec!["__wasm_ld8u_x1_14", vec!["i64", "i64"], vec!["i64"], vec![126, 126], vec![126]],
        vec!["__wasm_ld8_x1_11", vec!["i64", "i64"], vec!["i64"], vec![126, 126], vec![126]],
        vec!["__wasm_ld8u_x1_11", vec!["i64", "i64"], vec!["i64"], vec![126, 126], vec![126]],
        vec!["__wasm_st8_x1_11", vec!["i64", "i64", "i64"], None, vec![126, 126, 126], None],
        vec!["__wasm_st8_x1_19", vec!["i64", "i64", "i64"], None, vec![126, 126, 126], None],
        vec!["__wasm_tag1_ne", vec!["i64"], vec!["i32"], vec![126], vec![127]],
        vec!["__wasm_tag1_eq", vec!["i64"], vec!["i32"], vec![126], vec![127]],
        vec!["__wasm_tag5_ne", vec!["i64"], vec!["i32"], vec![126], vec![127]],
        vec!["__wasm_tag5_eq", vec!["i64"], vec!["i32"], vec![126], vec![127]],
        vec!["__wasm_tag2_ne", vec!["i64"], vec!["i32"], vec![126], vec![127]],
        vec!["__wasm_tag2_eq", vec!["i64"], vec!["i32"], vec![126], vec![127]],
        vec!["__wasm_vec_wr", vec!["i64"], vec!["i64"], vec![126], vec![126]],
        vec!["__wasm_shl3_ovf", vec!["i64"], vec!["i32", "i64"], vec![126], vec![127, 126]],
        vec!["__wasm_shl3_ok", vec!["i64"], vec!["i32", "i64"], vec![126], vec![127, 126]],
        vec!["__wasm_sdiv", vec!["i64", "i64"], vec!["i64"], vec![126, 126], vec![126]],
        vec!["__wasm_udiv", vec!["i64", "i64"], vec!["i64"], vec![126, 126], vec![126]],
        vec!["__wasm_srem", vec!["i64", "i64"], vec!["i64"], vec![126, 126], vec![126]],
        vec!["__wasm_urem", vec!["i64", "i64"], vec!["i64"], vec![126, 126], vec![126]],
        vec!["__wasm_f64_to_i64", vec!["f64"], vec!["i64"], vec![124], vec![126]],
        vec!["__wasm_memcpy", vec!["i64", "i64", "i64"], None, vec![126, 126, 126], None],
        vec!["__wasm_memset", vec!["i64", "i32", "i64"], None, vec![126, 127, 126], None],
        vec!["__wasm_chk32", vec!["i64"], vec!["i32"], vec![126], vec![127]],
        vec!["__wasm_chk32_off", vec!["i64", "i64"], vec!["i32"], vec![126, 126], vec![127]],
        vec![
            "rt_wasm_qs_unpack",
            vec!["i32", "i32", "i32", "i32", "i32", "i32"],
            None,
            vec![127, 127, 127, 127, 127, 127],
            None
        ],
        vec!["__wasm_r0", None, vec!["i64"], None, vec![126]],
        vec!["__wasm_r1", None, vec!["i64"], None, vec![126]],
        vec!["__wasm_r2", None, vec!["i64"], None, vec![126]],
        vec!["__wasm_r3", None, vec!["i64"], None, vec![126]],
        vec!["__wasm_r4", None, vec!["i64"], None, vec![126]],
        vec!["__wasm_r5", None, vec!["i64"], None, vec![126]],
        vec!["__wasm_r6", None, vec!["i64"], None, vec![126]],
        vec!["__wasm_r7", None, vec!["i64"], None, vec![126]],
        vec!["__wasm_r8", None, vec!["i64"], None, vec![126]],
        vec!["__wasm_r9", None, vec!["i64"], None, vec![126]],
        vec!["__wasm_r10", None, vec!["i64"], None, vec![126]],
        vec!["__wasm_r11", None, vec!["i64"], None, vec![126]],
        vec!["__wasm_r12", None, vec!["i64"], None, vec![126]],
        vec!["__wasm_r13", None, vec!["i64"], None, vec![126]],
        vec!["__wasm_r14", None, vec!["i64"], None, vec![126]],
        vec!["__wasm_r15", None, vec!["i64"], None, vec![126]],
        vec!["__wasm_w0", vec!["i64"], None, vec![126], None],
        vec!["__wasm_w1", vec!["i64"], None, vec![126], None],
        vec!["__wasm_w2", vec!["i64"], None, vec![126], None],
        vec!["__wasm_w3", vec!["i64"], None, vec![126], None],
        vec!["__wasm_w4", vec!["i64"], None, vec![126], None],
        vec!["__wasm_w5", vec!["i64"], None, vec![126], None],
        vec!["__wasm_w6", vec!["i64"], None, vec![126], None],
        vec!["__wasm_w7", vec!["i64"], None, vec![126], None],
        vec!["__wasm_w8", vec!["i64"], None, vec![126], None],
        vec!["__wasm_w9", vec!["i64"], None, vec![126], None],
        vec!["__wasm_w10", vec!["i64"], None, vec![126], None],
        vec!["__wasm_w11", vec!["i64"], None, vec![126], None],
        vec!["__wasm_w12", vec!["i64"], None, vec![126], None],
        vec!["__wasm_w13", vec!["i64"], None, vec![126], None],
        vec!["__wasm_w14", vec!["i64"], None, vec![126], None],
        vec!["__wasm_w15", vec!["i64"], None, vec![126], None],
        vec!["__wasm_r01", None, vec!["i64", "i64"], None, vec![126, 126]],
        vec!["__wasm_r012", None, vec!["i64", "i64", "i64"], None, vec![126, 126, 126]],
        vec!["__wasm_r23", None, vec!["i64", "i64"], None, vec![126, 126]],
        vec!["__wasm_w01", vec!["i64", "i64"], None, vec![126, 126], None],
        vec!["__wasm_w012", vec!["i64", "i64", "i64"], None, vec![126, 126, 126], None],
        vec!["__wasm_w23", vec!["i64", "i64"], None, vec![126, 126], None]
    ]
}

/// Body of outlined shadow-stack root load `__wasm_r<k>` `() -> (i64)`: loads `[$g_tsb + 8*k]`.
// local
fn xa_be_wasm_rslot_body(k: Val) -> Val {
    vec![None, xa_be_wasm_asm(None, gget(xa_be_wasm_g_tsb()), mem(41, 3, al_wrap((8 * k))))]
}

/// Body of outlined shadow-stack root store `__wasm_w<k>` `(i64) -> ()`: stores `arg0` to `[$g_tsb + 8*k]`.
// local
fn xa_be_wasm_wslot_body(k: Val) -> Val {
    vec![None, xa_be_wasm_asm(None, gget(xa_be_wasm_g_tsb()), lget(0), mem(55, 3, al_wrap((8 * k))))]
}

/// Build map `k -> fidx` for outlined shadow-stack load/store helpers (`__wasm_r0..15` / `__wasm_w0..11`).
pub fn xa_be_wasm_slot_fidx_map(pfx: Val, k: Val, lim: Val, mc: Val, m: Val) -> Val {
    if (k >= lim) {
        m
    } else {
        let info = xa_be_wasm_fn_info(concat(pfx, k.to_string()), mc);
        xa_be_wasm_slot_fidx_map(pfx, al_wrap((k + 1)), lim, mc, (if info.is_none() { m } else { map_put(m, k, nth(0, info)) }))
    }
}

/// Body of `__wasm_pro_nat` / `__wasm_pro_nat_ng`: `$ssp`-only stack reserve for `N=0, alloca=0, !fp.get` fns.
// local
fn xa_be_wasm_pro_nat_body(ng: Val, mc: Val) -> Val {
    let lim = (if al_truthy(&(ng)) { xa_be_wasm_shadow_lo_mc(mc) } else { xa_be_wasm_shadow_soft_mc(mc) });
    let err = if (al_truthy(&(ng)) || (xa_be_wasm_fn_info("rt_sb_stack_err", mc)).is_none()) {
        "rt_wasm_stack_trap"
    } else {
        "rt_sb_stack_err"
    };
    vec![
        vec![126],
        xa_be_wasm_asm(
            None,
            gget(xa_be_wasm_g_ssp()),
            lget(0),
            op(173),
            op(125),
            ltee(1),
            i64(lim),
            op(83),
            trap_if(err, mc),
            lget(1),
            gset(xa_be_wasm_g_ssp())
        )
    ]
}

/// Body of 0-arg `__wasm_pro_ssp384` / `__wasm_pro_ssp384_ng`: fixed 384-byte `$ssp` reserve for small `N=0` fns.
// local
fn xa_be_wasm_pro_ssp384_body(ng: Val, mc: Val) -> Val {
    let lim = (if al_truthy(&(ng)) { xa_be_wasm_shadow_lo_mc(mc) } else { xa_be_wasm_shadow_soft_mc(mc) });
    let err = if (al_truthy(&(ng)) || (xa_be_wasm_fn_info("rt_sb_stack_err", mc)).is_none()) {
        "rt_wasm_stack_trap"
    } else {
        "rt_sb_stack_err"
    };
    vec![
        vec![126],
        xa_be_wasm_asm(
            None,
            gget(xa_be_wasm_g_ssp()),
            i64(384),
            op(125),
            ltee(0),
            i64(lim),
            op(83),
            trap_if(err, mc),
            lget(0),
            gset(xa_be_wasm_g_ssp())
        )
    ]
}

/// Bodies of Wave 2 outlined compact helper stubs (`pro_nat`, `ld32`/`st32`, `x8`/`x4`, `div`/`rem`, `f64_to_i64`, `memcpy`/`memset`).
pub fn xa_be_wasm_diet_stub_body(nm: Val, mc: Val) -> Val {
    xa_be_wasm_str_case(
        nm,
        "rt_wasm_qs_unpack"(xa_be_wasm_qs_unpack_body()),
        "__wasm_r0"(xa_be_wasm_rslot_body(0)),
        "__wasm_r1"(xa_be_wasm_rslot_body(1)),
        "__wasm_r2"(xa_be_wasm_rslot_body(2)),
        "__wasm_r3"(xa_be_wasm_rslot_body(3)),
        "__wasm_r4"(xa_be_wasm_rslot_body(4)),
        "__wasm_r5"(xa_be_wasm_rslot_body(5)),
        "__wasm_r6"(xa_be_wasm_rslot_body(6)),
        "__wasm_r7"(xa_be_wasm_rslot_body(7)),
        "__wasm_r8"(xa_be_wasm_rslot_body(8)),
        "__wasm_r9"(xa_be_wasm_rslot_body(9)),
        "__wasm_r10"(xa_be_wasm_rslot_body(10)),
        "__wasm_r11"(xa_be_wasm_rslot_body(11)),
        "__wasm_r12"(xa_be_wasm_rslot_body(12)),
        "__wasm_r13"(xa_be_wasm_rslot_body(13)),
        "__wasm_r14"(xa_be_wasm_rslot_body(14)),
        "__wasm_r15"(xa_be_wasm_rslot_body(15)),
        "__wasm_w0"(xa_be_wasm_wslot_body(0)),
        "__wasm_w1"(xa_be_wasm_wslot_body(1)),
        "__wasm_w2"(xa_be_wasm_wslot_body(2)),
        "__wasm_w3"(xa_be_wasm_wslot_body(3)),
        "__wasm_w4"(xa_be_wasm_wslot_body(4)),
        "__wasm_w5"(xa_be_wasm_wslot_body(5)),
        "__wasm_w6"(xa_be_wasm_wslot_body(6)),
        "__wasm_w7"(xa_be_wasm_wslot_body(7)),
        "__wasm_w8"(xa_be_wasm_wslot_body(8)),
        "__wasm_w9"(xa_be_wasm_wslot_body(9)),
        "__wasm_w10"(xa_be_wasm_wslot_body(10)),
        "__wasm_w11"(xa_be_wasm_wslot_body(11)),
        "__wasm_w12"(xa_be_wasm_wslot_body(12)),
        "__wasm_w13"(xa_be_wasm_wslot_body(13)),
        "__wasm_w14"(xa_be_wasm_wslot_body(14)),
        "__wasm_w15"(xa_be_wasm_wslot_body(15)),
        "__wasm_r01"(xa_be_wasm_rslot2_body(0, 1)),
        "__wasm_r012"(xa_be_wasm_rslot3_body(0, 1, 2)),
        "__wasm_r23"(xa_be_wasm_rslot2_body(2, 3)),
        "__wasm_w01"(xa_be_wasm_wslot2_body(0, 1)),
        "__wasm_w012"(xa_be_wasm_wslot3_body(0, 1, 2)),
        "__wasm_w23"(xa_be_wasm_wslot2_body(2, 3)),
        "__wasm_pro_nat"(xa_be_wasm_pro_nat_body(None, mc)),
        "__wasm_pro_nat_ng"(xa_be_wasm_pro_nat_body(true, mc)),
        "__wasm_epi_ssp"(
            vec![
                None,
                xa_be_wasm_asm(None, gget(xa_be_wasm_g_ssp()), lget(0), op(173), op(124), gset(xa_be_wasm_g_ssp()))
            ]
        ),
        "__wasm_pro_ssp384"(xa_be_wasm_pro_ssp384_body(None, mc)),
        "__wasm_pro_ssp384_ng"(xa_be_wasm_pro_ssp384_body(true, mc)),
        "__wasm_epi_ssp384"(
            vec![
                None,
                xa_be_wasm_asm(None, gget(xa_be_wasm_g_ssp()), i64(384), op(124), gset(xa_be_wasm_g_ssp()))
            ]
        ),
        "__wasm_ld32"(xa_be_wasm_ld_k_body(0, 4, 52, 2, mc)),
        "__wasm_ld32_o"(xa_be_wasm_ld_o_body(4, 52, 2, mc)),
        "__wasm_st32"(xa_be_wasm_st_k_body(0, 4, 62, 2, mc)),
        "__wasm_st32_o"(xa_be_wasm_st_o_body(4, 62, 2, mc)),
        "__wasm_ld64_x8"(xa_be_wasm_ldx_o_body(3, 8, 41, 3, mc)),
        "__wasm_st64_x8"(xa_be_wasm_stx_o_body(3, 8, 55, 3, mc)),
        "__wasm_ld64_x8_11"(xa_be_wasm_ldx_k_body(3, 11, 8, 41, 3, mc)),
        "__wasm_st64_x8_11"(xa_be_wasm_stx_k_body(3, 11, 8, 55, 3, mc)),
        "__wasm_ld32_x4"(xa_be_wasm_ldx_o_body(2, 4, 52, 2, mc)),
        "__wasm_st32_x4"(xa_be_wasm_stx_o_body(2, 4, 62, 2, mc)),
        "__wasm_ld32_x4_11"(xa_be_wasm_ldx_k_body(2, 11, 4, 52, 2, mc)),
        "__wasm_st32_x4_11"(xa_be_wasm_stx_k_body(2, 11, 4, 62, 2, mc)),
        "__wasm_ld8u"(xa_be_wasm_ld_k_body(0, 1, 49, 0, mc)),
        "__wasm_ld8u_o"(xa_be_wasm_ld_o_body(1, 49, 0, mc)),
        "__wasm_ld8_x1_14"(xa_be_wasm_ldx_k_body(0, 14, 1, 48, 0, mc)),
        "__wasm_ld8u_x1_14"(xa_be_wasm_ldx_k_body(0, 14, 1, 49, 0, mc)),
        "__wasm_ld8_x1_11"(xa_be_wasm_ldx_k_body(0, 11, 1, 48, 0, mc)),
        "__wasm_ld8u_x1_11"(xa_be_wasm_ldx_k_body(0, 11, 1, 49, 0, mc)),
        "__wasm_st8_x1_11"(xa_be_wasm_stx_k_body(0, 11, 1, 60, 0, mc)),
        "__wasm_st8_x1_19"(xa_be_wasm_stx_k_body(0, 19, 1, 60, 0, mc)),
        "__wasm_tag1_ne"(xa_be_wasm_tag_chk_body(1, 82)),
        "__wasm_tag1_eq"(xa_be_wasm_tag_chk_body(1, 81)),
        "__wasm_tag5_ne"(xa_be_wasm_tag_chk_body(5, 82)),
        "__wasm_tag5_eq"(xa_be_wasm_tag_chk_body(5, 81)),
        "__wasm_tag2_ne"(xa_be_wasm_tag_chk_body(2, 82)),
        "__wasm_tag2_eq"(xa_be_wasm_tag_chk_body(2, 81)),
        "__wasm_vec_wr"(xa_be_wasm_vec_wr_body(mc)),
        "__wasm_shl3_ovf"(xa_be_wasm_shl3_chk_body(82)),
        "__wasm_shl3_ok"(xa_be_wasm_shl3_chk_body(81)),
        "__wasm_udiv"(
            vec![
                None,
                xa_be_wasm_asm(None, lget(1), op(80), trap_if("rt_div_zero", mc), lget(0), lget(1), op(128))
            ]
        ),
        "__wasm_urem"(
            vec![
                None,
                xa_be_wasm_asm(None, lget(1), op(80), trap_if("rt_div_zero", mc), lget(0), lget(1), op(130))
            ]
        ),
        "__wasm_sdiv"(
            vec![
                None,
                xa_be_wasm_asm(
                    None,
                    lget(1),
                    op(80),
                    trap_if("rt_div_zero", mc),
                    lget(1),
                    i64(-1),
                    op(81),
                    if_(126),
                    i64(0),
                    lget(0),
                    op(125),
                    else_(),
                    lget(0),
                    lget(1),
                    op(127),
                    end()
                )
            ]
        ),
        "__wasm_srem"(
            vec![
                None,
                xa_be_wasm_asm(
                    None,
                    lget(1),
                    op(80),
                    trap_if("rt_div_zero", mc),
                    lget(1),
                    i64(-1),
                    op(81),
                    if_(126),
                    i64(0),
                    else_(),
                    lget(0),
                    lget(1),
                    op(129),
                    end()
                )
            ]
        ),
        "__wasm_f64_to_i64"(
            vec![
                None,
                xa_be_wasm_asm(
                    None,
                    lget(0),
                    lget(0),
                    op(97),
                    lget(0),
                    f64b(-4332462841530417152),
                    op(102),
                    op(113),
                    lget(0),
                    f64b(4890909195324358656),
                    op(99),
                    op(113),
                    if_(126),
                    lget(0),
                    op(176),
                    else_(),
                    i64(-9223372036854775808),
                    end()
                )
            ]
        ),
        "__wasm_memcpy"(
            vec![
                vec![126],
                xa_be_wasm_asm(
                    None,
                    lget(2),
                    i64(0),
                    op(85),
                    if_(64),
                    lget(2),
                    gget(xa_be_wasm_g_memlim()),
                    op(86),
                    trap_if("rt_wasm_oob_trap", mc),
                    gget(xa_be_wasm_g_memlim()),
                    lget(2),
                    op(125),
                    ltee(3),
                    lget(0),
                    i64(4096),
                    op(125),
                    op(84),
                    trap_if("rt_wasm_oob_trap", mc),
                    lget(1),
                    i64(4096),
                    op(125),
                    lget(3),
                    op(86),
                    trap_if("rt_wasm_oob_trap", mc),
                    lget(0),
                    op(167),
                    lget(1),
                    op(167),
                    lget(2),
                    op(167),
                    mcopy(),
                    end()
                )
            ]
        ),
        "__wasm_memset"(
            vec![
                None,
                xa_be_wasm_asm(
                    None,
                    lget(2),
                    i64(0),
                    op(85),
                    if_(64),
                    lget(2),
                    gget(xa_be_wasm_g_memlim()),
                    op(86),
                    trap_if("rt_wasm_oob_trap", mc),
                    lget(0),
                    i64(4096),
                    op(125),
                    gget(xa_be_wasm_g_memlim()),
                    lget(2),
                    op(125),
                    op(86),
                    trap_if("rt_wasm_oob_trap", mc),
                    lget(0),
                    op(167),
                    lget(1),
                    lget(2),
                    op(167),
                    mfill(),
                    end()
                )
            ]
        ),
        "__wasm_chk32"(
            vec![
                None,
                xa_be_wasm_asm(
                    None,
                    lget(0),
                    i64(4096),
                    op(125),
                    gget(xa_be_wasm_g_lim(16)),
                    i64(16),
                    op(125),
                    op(86),
                    trap_if("rt_wasm_oob_trap", mc),
                    lget(0),
                    op(167)
                )
            ]
        ),
        "__wasm_chk32_off"(
            vec![
                None,
                xa_be_wasm_asm(
                    None,
                    lget(0),
                    lget(1),
                    op(125),
                    gget(xa_be_wasm_g_lim(16)),
                    i64(16),
                    op(125),
                    op(86),
                    trap_if("rt_wasm_oob_trap", mc),
                    lget(0),
                    op(167)
                )
            ]
        ),
        else_(panic!("{}", concat("xa-be-wasm: no stub body for ", nm)))
    )
}

/// Normalize a division/remainder operand on the Wasm stack to the signed or unsigned width of `dt`.
pub fn xa_be_wasm_divrem_norm(unsigned: Val, dt: Val, zm: Val, acc: Val) -> Val {
    if (al_truthy(&(unsigned)) && al_truthy(&(zm))) {
        if (zm == 4294967295) {
            cons(173, cons(167, acc))
        } else {
            cons(131, xa_obj_wasm_i64_const(zm, acc))
        }
    } else if ((!al_truthy(&(unsigned))) && al_truthy(&(zm))) {
        xa_be_wasm_wrap(dt, acc)
    } else {
        acc
    }
}

/// Compact division/remainder lowering: inline constant non-zero divisors (3B), else call 2-byte outlined stub.
pub fn xa_be_wasm_divrem_diet(ins: Val, kind: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let args = xa_air_inst_args(ins);
    let d = head(xa_air_inst_dsts(ins));
    let dt = xa_be_wasm_tyname(xa_air_v_dst_type(d));
    let zm = xa_be_wasm_zmask(dt);
    let unsigned = ((kind == "udiv") || (kind == "urem"));
    let bop = nth(1, args);
    let imm_k0 = (if al_eq(xa_air_v_op_tag(bop), sym("imm-i")) { xa_air_v_op_arg1(bop) } else { None });
    let imm_k = (if (!numberp(imm_k0)) { None } else { (if (al_truthy(&(unsigned)) && al_truthy(&(zm))) { al_mod(imm_k0, (zm + 1)) } else { (if al_truthy(&(unsigned)) { al_mod(imm_k0, 18446744073709551616i128) } else { xa_be_wasm_pconst_wrap(imm_k0, dt) }) }) });
    let safe_imm = if numberp(imm_k) {
        if (!(imm_k == 0)) {
            (if al_truthy(&(unsigned)) { unsigned } else { (!(imm_k == -1)) })
        } else {
            None
        }
    } else {
        None
    };
    let stub_nm = concat("__wasm_", kind);
    let stub_info = xa_be_wasm_fn_info(stub_nm, mc);
    let r0 = xa_be_wasm_op(nth(0, args), 126, None, fx, mc, acc);
    let a0 = xa_be_wasm_divrem_norm(unsigned, dt, zm, head(r0));
    if al_truthy(&(safe_imm)) {
        let opc = xa_be_wasm_str_case(kind, "sdiv"(127), "udiv"(128), "srem"(129), else_(130));
        cons(
            xa_be_wasm_set(
                xa_air_v_dst_name(d),
                126,
                fx,
                xa_be_wasm_wrap(dt, cons(opc, xa_obj_wasm_i64_const(imm_k, a0)))
            ),
            tail(r0)
        )
    } else if (!stub_info.is_none()) {
        let r1 = xa_be_wasm_op(bop, 126, None, fx, tail(r0), a0);
        let a1 = xa_be_wasm_divrem_norm(unsigned, dt, zm, head(r1));
        cons(
            xa_be_wasm_set(
                xa_air_v_dst_name(d),
                126,
                fx,
                xa_be_wasm_wrap(dt, xa_obj_wasm_call(nth(0, stub_info), a1))
            ),
            tail(r1)
        )
    } else {
        xa_be_wasm_divrem_fallback(ins, kind, fx, mc, acc)
    }
}

/// Compact `l.loadx` lowering using outlined single-level indexed stubs (`_11`/`_14` fixed-offset and general).
pub fn xa_be_wasm_emit_loadx_diet(ins: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let args = xa_air_inst_args(ins);
    let ty = xa_be_wasm_imm_type(args);
    let rest = (if ty.is_none() { args } else { tail(args) });
    let d = head(xa_air_inst_dsts(ins));
    let dn = xa_air_v_dst_name(d);
    let dsk = xa_be_wasm_slot_of(dn, fx);
    let a0 = xa_be_wasm_slot_pre(dsk, fx, acc);
    let mty = (if ty.is_none() { xa_be_wasm_tyname(xa_air_v_dst_type(d)) } else { ty });
    let scale = nth(2, rest);
    let off = (if (xa_list_len(rest) >= 4) { nth(3, rest) } else { vec![sym("imm-i"), 0] });
    let sk = (if al_eq(xa_air_v_op_tag(scale), sym("imm-i")) { xa_air_v_op_arg1(scale) } else { 0 });
    let ok = (if al_eq(xa_air_v_op_tag(off), sym("imm-i")) { xa_air_v_op_arg1(off) } else { None });
    let spec = xa_be_wasm_ldx_spec_stub(mty, sk, ok, mc);
    let stub = (if (!spec.is_none()) { None } else { xa_be_wasm_ldx_gen_stub(mty, sk, mc) });
    if (!spec.is_none()) {
        let r0 = xa_be_wasm_op(nth(0, rest), 126, None, fx, mc, a0);
        let r1 = xa_be_wasm_op(nth(1, rest), 126, None, fx, tail(r0), head(r0));
        cons(xa_be_wasm_set_pre(dn, dsk, 126, fx, xa_obj_wasm_call(nth(0, spec), head(r1))), tail(r1))
    } else if (!stub.is_none()) {
        let r0 = xa_be_wasm_op(nth(0, rest), 126, None, fx, mc, a0);
        let r1 = xa_be_wasm_op(nth(1, rest), 126, None, fx, tail(r0), head(r0));
        let r2 = xa_be_wasm_op(off, 126, None, fx, tail(r1), head(r1));
        cons(xa_be_wasm_set_pre(dn, dsk, 126, fx, xa_obj_wasm_call(nth(0, stub), head(r2))), tail(r2))
    } else if (!((xa_be_wasm_fn_info("__wasm_chk8", mc)).is_none())) {
        let r = xa_be_wasm_addrx(nth(0, rest), nth(1, rest), scale, off, xa_be_wasm_mem_width(mty), fx, mc, a0);
        cons(
            xa_be_wasm_set_pre(dn, dsk, xa_be_wasm_mem_vt(mty), fx, xa_be_wasm_load_ty(mty, head(r))),
            tail(r)
        )
    } else {
        let r = xa_be_wasm_addrx_b(nth(0, rest), nth(1, rest), scale, off, xa_be_wasm_mem_width(mty), fx, mc, a0);
        cons(
            xa_be_wasm_set_pre(
                dn,
                dsk,
                xa_be_wasm_mem_vt(mty),
                fx,
                xa_be_wasm_load_ty_o(mty, xa_be_wasm_moff(off), head(r))
            ),
            tail(r)
        )
    }
}

/// Lower l.fcmp (pred a b) producing b1, directly on the stack for simple IEEE predicates and `ord x x`.
pub fn xa_be_wasm_fcmp_diet(ins: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let args = xa_air_inst_args(ins);
    let has_pred = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")));
    let p0 = (if al_truthy(&(has_pred)) { string_downcase(xa_air_v_op_arg1(head(args))) } else { "eq" });
    let pred = xa_be_wasm_str_case(
        p0,
        "=="("eq"),
        "!="("une"),
        "<"("olt"),
        "<="("ole"),
        ">"("ogt"),
        ">="("oge"),
        else_(p0)
    );
    let rem = (if al_truthy(&(has_pred)) { tail(args) } else { args });
    let f32p = ((xa_be_wasm_opty(nth(0, rem), fx) == "f32") || (xa_be_wasm_opty(nth(1, rem), fx) == "f32"));
    let vt = (if al_truthy(&(f32p)) { 125 } else { 124 });
    let o = (if al_truthy(&(f32p)) { -6 } else { 0 });
    let dn = xa_air_v_dst_name(head(xa_air_inst_dsts(ins)));
    if ((pred == "eq") ||
        (pred == "oeq") ||
        (pred == "ne") ||
        (pred == "une") ||
        (pred == "lt") ||
        (pred == "olt") ||
        (pred == "gt") ||
        (pred == "ogt") ||
        (pred == "le") ||
        (pred == "ole") ||
        (pred == "ge") ||
        (pred == "oge") ||
        (pred == "ult") ||
        (pred == "ule") ||
        (pred == "ugt") ||
        (pred == "uge")) {
        let r = xa_be_wasm_op2(rem, vt, fx, mc, acc);
        let a2 = xa_be_wasm_str_case(
            pred,
            "eq"("oeq")(cons((97 + o), head(r))),
            "ne"("une")(cons((98 + o), head(r))),
            "lt"("olt")(cons((99 + o), head(r))),
            "gt"("ogt")(cons((100 + o), head(r))),
            "le"("ole")(cons((101 + o), head(r))),
            "ge"("oge")(cons((102 + o), head(r))),
            "ult"(cons(69, cons((102 + o), head(r)))),
            "ule"(cons(69, cons((100 + o), head(r)))),
            "ugt"(cons(69, cons((101 + o), head(r)))),
            else_(cons(69, cons((99 + o), head(r))))
        );
        cons(xa_be_wasm_set(dn, 127, fx, a2), tail(r))
    } else if (((pred == "ord") || (pred == "uno")) && (nth(0, rem) == nth(1, rem))) {
        let tf = (if al_truthy(&(f32p)) { fx.get("tg") } else { fx.get("tf") });
        let r0 = xa_be_wasm_op(nth(0, rem), vt, None, fx, mc, acc);
        let a1 = xa_be_wasm_asm(head(r0), ltee(tf), lget(tf), cons(((if (pred == "ord") { 97 } else { 98 }) + o)));
        cons(xa_be_wasm_set(dn, 127, fx, a1), tail(r0))
    } else {
        let tf = (if al_truthy(&(f32p)) { fx.get("tg") } else { fx.get("tf") });
        let tf2 = (if al_truthy(&(f32p)) { fx.get("tg2") } else { fx.get("tf2") });
        let r0 = xa_be_wasm_op(nth(0, rem), vt, None, fx, mc, acc);
        let a0 = xa_obj_wasm_local_set(tf, head(r0));
        let r1 = xa_be_wasm_op(nth(1, rem), vt, None, fx, tail(r0), a0);
        let a1 = xa_obj_wasm_local_set(tf2, head(r1));
        let ord = xa_be_wasm_asm(
            None,
            lget(tf),
            lget(tf),
            cons((97 + o)),
            lget(tf2),
            lget(tf2),
            cons((97 + o)),
            cons(113)
        );
        let one = xa_be_wasm_asm(
            None,
            lget(tf),
            lget(tf2),
            cons((99 + o)),
            lget(tf),
            lget(tf2),
            cons((100 + o)),
            cons(114)
        );
        let a2 = xa_be_wasm_str_case(
            pred,
            "ord"(xa_be_wasm_acc_append(ord, a1)),
            "uno"(xa_be_wasm_acc_append(cons(69, ord), a1)),
            "one"(xa_be_wasm_acc_append(one, a1)),
            "ueq"(xa_be_wasm_acc_append(cons(69, one), a1)),
            else_(panic!("{}", concat("unsupported on wasm32: fcmp predicate ", pred)))
        );
        cons(xa_be_wasm_set(dn, 127, fx, a2), tail(r1))
    }
}

/// Compact `l.storex` lowering using outlined single-level indexed stubs (`_11`/`_19` fixed-offset and general).
pub fn xa_be_wasm_emit_storex_diet(ins: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let args = xa_air_inst_args(ins);
    let ty = xa_be_wasm_imm_type(args);
    let rest = (if ty.is_none() { args } else { tail(args) });
    let n = xa_list_len(rest);
    let vop = nth(al_wrap((n - 1)), rest);
    let scale = nth(2, rest);
    let off = (if (n >= 5) { nth(3, rest) } else { vec![sym("imm-i"), 0] });
    let mty = (if ty.is_none() { xa_be_wasm_opty(vop, fx) } else { ty });
    let sk = (if al_eq(xa_air_v_op_tag(scale), sym("imm-i")) { xa_air_v_op_arg1(scale) } else { 0 });
    let ok = (if al_eq(xa_air_v_op_tag(off), sym("imm-i")) { xa_air_v_op_arg1(off) } else { None });
    let spec = xa_be_wasm_stx_spec_stub(mty, sk, ok, mc);
    let stub = (if (!spec.is_none()) { None } else { xa_be_wasm_stx_gen_stub(mty, sk, mc) });
    if (!spec.is_none()) {
        let r0 = xa_be_wasm_op(nth(0, rest), 126, None, fx, mc, acc);
        let r1 = xa_be_wasm_op(nth(1, rest), 126, None, fx, tail(r0), head(r0));
        let r2 = xa_be_wasm_op(vop, 126, None, fx, tail(r1), head(r1));
        cons(xa_obj_wasm_call(nth(0, spec), head(r2)), tail(r2))
    } else if (!stub.is_none()) {
        let r0 = xa_be_wasm_op(nth(0, rest), 126, None, fx, mc, acc);
        let r1 = xa_be_wasm_op(nth(1, rest), 126, None, fx, tail(r0), head(r0));
        let r2 = xa_be_wasm_op(off, 126, None, fx, tail(r1), head(r1));
        let r3 = xa_be_wasm_op(vop, 126, None, fx, tail(r2), head(r2));
        cons(xa_obj_wasm_call(nth(0, stub), head(r3)), tail(r3))
    } else if (!((xa_be_wasm_fn_info("__wasm_chk8", mc)).is_none())) {
        let r0 = xa_be_wasm_addrx(nth(0, rest), nth(1, rest), scale, off, xa_be_wasm_mem_width(mty), fx, mc, acc);
        let r1 = xa_be_wasm_op(vop, xa_be_wasm_mem_vt(mty), None, fx, tail(r0), head(r0));
        cons(xa_be_wasm_store_ty(mty, head(r1)), tail(r1))
    } else {
        let r0 = xa_be_wasm_addrx_b(nth(0, rest), nth(1, rest), scale, off, xa_be_wasm_mem_width(mty), fx, mc, acc);
        let r1 = xa_be_wasm_op(vop, xa_be_wasm_mem_vt(mty), None, fx, tail(r0), head(r0));
        cons(xa_be_wasm_store_ty_o(mty, xa_be_wasm_moff(off), head(r1)), tail(r1))
    }
}

/// True when a wide vector instruction `ins` uses only ops Wasm32 SIMD128 can lower after 2x128-bit splitting.
// local
fn xa_be_wasm_w256_inst_ok_p(ins: Val, valtbl: Val, mc: Val) -> Val {
    let op = xa_air_inst_op(ins).to_string();
    let ds = xa_air_inst_dsts(ins);
    let d0 = (if pairp(ds) { head(ds) } else { None });
    let dty = (if d0.is_none() { None } else { xa_air_v_dst_type(d0) });
    let has_w = al_or(xa_be_a64_v_wide_ty_p(dty), || xa_be_a64_v_wide_ops_p(xa_air_inst_args(ins), valtbl));
    if (!al_truthy(&(has_w))) {
        true
    } else if ((op == "v.div") || (op == "v.sqrt")) {
        (if pairp(dty) { xa_be_wasm_vfl_p((nth(1, dty)).to_string()) } else { None })
    } else if (op == "v.fma") {
        if (pairp(dty) && al_truthy(&(xa_be_wasm_vfl_p((nth(1, dty)).to_string())))) {
            (!((xa_be_wasm_fn_info(xa_be_wasm_fma_helper(((nth(1, dty)).to_string() == "f32"), None), mc)).is_none()))
        } else {
            true
        }
    } else {
        true
    }
}

/// Check Wasm32 SIMD128 lowering support across instructions `i..n-1` of one block.
// local
fn xa_be_wasm_w256_insts_ok_p(insts: Val, i: Val, n: Val, valtbl: Val, mc: Val) -> Val {
    if (i >= n) {
        true
    } else if al_truthy(&(xa_be_wasm_w256_inst_ok_p(xa_air_v_inst_at(insts, i), valtbl, mc))) {
        xa_be_wasm_w256_insts_ok_p(insts, al_wrap((i + 1)), n, valtbl, mc)
    } else {
        None
    }
}

/// Check Wasm32 SIMD128 lowering support across all blocks `b..nb-1` before 2x128-bit legalization.
// local
fn xa_be_wasm_w256_blks_ok_p(blks: Val, b: Val, nb: Val, valtbl: Val, mc: Val) -> Val {
    if (b >= nb) {
        true
    } else {
        let insts = xa_air_blk_insts(xa_air_v_blk_at(blks, b));
        if al_truthy(&(xa_be_wasm_w256_insts_ok_p(insts, 0, xa_air_v_ninsts(insts), valtbl, mc))) {
            xa_be_wasm_w256_blks_ok_p(blks, al_wrap((b + 1)), nb, valtbl, mc)
        } else {
            None
        }
    }
}

/// Legalize dual-width `lv-avx2` 256-bit arms into 2x128-bit Wasm32 SIMD128 loops via `xa-be-a64-neon-w256-fn`,
/// failing closed to `xa-air-opt-lv-avx2-strip-fn` on any unsupported op or malformed select.
pub fn xa_be_wasm_w256_fn(fn_: Val, mc: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_lv_avx2_p(fn_)))) {
        fn_
    } else {
        let blks = xa_air_fn_blocks(fn_);
        if al_truthy(&(xa_be_wasm_w256_blks_ok_p(blks, 0, xa_air_v_nblks(blks), xa_air_fn_valtbl(fn_), mc))) {
            xa_be_a64_neon_w256_fn(fn_)
        } else {
            xa_air_opt_lv_avx2_strip_fn(fn_)
        }
    }
}

/// True when operand `op` has an i64-backed Wasm representation suitable for offset+16 matching.
// local
fn xa_be_wasm_vpair_i64_op_p(op: Val, lvt: Val) -> Val {
    let tg = xa_air_v_op_tag(op);
    if al_eq(tg, sym("imm-i")) {
        true
    } else {
        if al_eq(tg, sym("var")) {
            {
                let v = lvt.get(xa_air_v_op_arg1(op));
                (v.is_none() || (v == 126))
            }
        } else {
            None
        }
    }
}

/// Collect same-block `v = l.add off0 (imm-i 16)` definitions of i64 type into `m` (`v -> off0`).
// local
fn xa_be_wasm_vpair_blk_add16(insts: Val, i: Val, n: Val, lvt: Val, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let ds = xa_air_inst_dsts(ins);
        let args = xa_air_inst_args(ins);
        let m1 = if ((op == "l.add") &&
                pairp(ds) &&
                tail(ds).is_none() &&
                (xa_be_wasm_tyname(xa_air_v_dst_type(head(ds))) == "i64") &&
                pairp(args) &&
                pairp(tail(args))) {
            {
                let a0 = nth(0, args);
                let a1 = nth(1, args);
                let dn = xa_air_v_dst_name(head(ds));
                if (al_eq(xa_air_v_op_tag(a1), sym("imm-i")) &&
                    (xa_air_v_op_arg1(a1) == 16) &&
                    al_truthy(&(xa_be_wasm_vpair_i64_op_p(a0, lvt)))) {
                    map_put(m, dn, a0)
                } else if (al_eq(xa_air_v_op_tag(a0), sym("imm-i")) &&
                    (xa_air_v_op_arg1(a0) == 16) &&
                    al_truthy(&(xa_be_wasm_vpair_i64_op_p(a1, lvt)))) {
                    map_put(m, dn, a1)
                } else {
                    m
                }
            }
        } else {
            m
        };
        xa_be_wasm_vpair_blk_add16(insts, al_wrap((i + 1)), n, lvt, m1)
    }
}

/// True when offset `off1` equals `off0 + 16` via immediate arithmetic or a same-block `add16` definition.
// local
fn xa_be_wasm_vpair_off16_p(off0: Val, off1: Val, add16: Val) -> Val {
    if (al_eq(xa_air_v_op_tag(off0), sym("imm-i")) && al_eq(xa_air_v_op_tag(off1), sym("imm-i"))) {
        let k0 = xa_air_v_op_arg1(off0);
        let k1 = xa_air_v_op_arg1(off1);
        ((k0 >= -9223372036854775808) && ((k0 <= 9223372036854775791) && (k1 == (k0 + 16))))
    } else if al_eq(xa_air_v_op_tag(off1), sym("var")) {
        let src = add16.get(xa_air_v_op_arg1(off1));
        ((!src.is_none()) && (src == off0))
    } else {
        None
    }
}

/// True when consecutive instructions `ins0` and `ins1` form a fusible 2x128-bit `v.load` or `v.store` pair.
// local
fn xa_be_wasm_vpair_match_p(ins0: Val, ins1: Val, add16: Val, valtbl: Val) -> Val {
    let op0 = xa_air_inst_op(ins0).to_string();
    let op1 = xa_air_inst_op(ins1).to_string();
    let a0 = xa_air_inst_args(ins0);
    let a1 = xa_air_inst_args(ins1);
    if ((op0 == "v.load") && (op1 == "v.load")) {
        let d0 = head(xa_air_inst_dsts(ins0));
        let d1 = head(xa_air_inst_dsts(ins1));
        if (nth(1, a0) == nth(1, a1)) {
            if al_truthy(&(xa_be_wasm_vpair_off16_p(nth(2, a0), nth(2, a1), add16))) {
                if al_truthy(&(xa_be_wasm_v128_ty_p(xa_air_v_dst_type(d0)))) {
                    if al_truthy(&(xa_be_wasm_v128_ty_p(xa_air_v_dst_type(d1)))) {
                        (!(xa_air_v_dst_name(d0) == xa_air_v_dst_name(d1)))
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
    } else if ((op0 == "v.store") && (op1 == "v.store")) {
        if (nth(1, a0) == nth(1, a1)) {
            if al_truthy(&(xa_be_wasm_vpair_off16_p(nth(2, a0), nth(2, a1), add16))) {
                if al_truthy(&(xa_be_wasm_v128_ty_p(xa_air_v_op_type(nth(3, a0), valtbl)))) {
                    xa_be_wasm_v128_ty_p(xa_air_v_op_type(nth(3, a1), valtbl))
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

/// Greedily match adjacent 2x128-bit load/store pairs in block `bi`, recording pair positions and fused `add16` uses.
// local
fn xa_be_wasm_vpair_scan_insts(insts: Val, i: Val, n: Val, bi: Val, add16: Val, valtbl: Val, ppos: Val, fused: Val) -> Val {
    if (i >= n) {
        cons(ppos, fused)
    } else if ((al_wrap((i + 1)) < n) &&
        al_truthy(&(xa_be_wasm_vpair_match_p(xa_air_v_inst_at(insts, i), xa_air_v_inst_at(insts, al_wrap((i + 1))), add16, valtbl)))) {
        let off1 = nth(2, xa_air_inst_args(xa_air_v_inst_at(insts, al_wrap((i + 1)))));
        let v1 = (if al_eq(xa_air_v_op_tag(off1), sym("var")) { xa_air_v_op_arg1(off1) } else { None });
        let fused1 = if ((!v1.is_none()) && (!add16.get(v1).is_none())) {
            {
                let c = fused.get(v1);
                map_put(fused, v1, (if c.is_none() { 1 } else { al_wrap((c + 1)) }))
            }
        } else {
            fused
        };
        xa_be_wasm_vpair_scan_insts(insts, al_wrap((i + 2)), n, bi, add16, valtbl, map_put(ppos, al_wrap((al_wrap((bi * 4294967296)) + i)), true), fused1)
    } else {
        xa_be_wasm_vpair_scan_insts(insts, al_wrap((i + 1)), n, bi, add16, valtbl, ppos, fused)
    }
}

/// Scan all blocks `bi..nb-1` for paired 2x128-bit accesses, accumulating `(ppos . fused)`.
// local
fn xa_be_wasm_vpair_scan_blks(blks: Val, bi: Val, nb: Val, lvt: Val, valtbl: Val, ppos: Val, fused: Val) -> Val {
    if (bi >= nb) {
        cons(ppos, fused)
    } else {
        let insts = xa_air_blk_insts(xa_air_v_blk_at(blks, bi));
        let n = xa_air_v_ninsts(insts);
        let add16 = xa_be_wasm_vpair_blk_add16(insts, 0, n, lvt, HashMap::new());
        let r = xa_be_wasm_vpair_scan_insts(insts, 0, n, bi, add16, valtbl, ppos, fused);
        xa_be_wasm_vpair_scan_blks(blks, al_wrap((bi + 1)), nb, lvt, valtbl, head(r), tail(r))
    }
}

/// Select `add16` variables whose every use across the function was absorbed into paired `offset=16` accesses.
// local
fn xa_be_wasm_vpair_dead(ks: Val, fused: Val, uses: Val, srm: Val, slots: Val, dead: Val) -> Val {
    if ks.is_none() {
        dead
    } else {
        let k = head(ks);
        let ok = ((fused.get(k) == uses.get(k)) && (srm.get(k).is_none() && slots.get(k).is_none()));
        xa_be_wasm_vpair_dead(tail(ks), fused, uses, srm, slots, (if al_truthy(&(ok)) { map_put(dead, k, true) } else { dead }))
    }
}

/// Plan paired 2x128-bit `v.load`/`v.store` fusion for a function: returns `(cons pair-positions dead-add16-set)`.
pub fn xa_be_wasm_vpair_plan(blks: Val, nb: Val, lvt: Val, valtbl: Val, uses: Val, srm: Val, slots: Val) -> Val {
    let r = xa_be_wasm_vpair_scan_blks(blks, 0, nb, lvt, valtbl, HashMap::new(), HashMap::new());
    let fused = tail(r);
    cons(head(r), xa_be_wasm_vpair_dead(map_keys(fused), fused, uses, srm, slots, HashMap::new()))
}

/// Check a 32-byte vector access span `[base + off, base + off + 32)` once, folding `1..4080` into memarg offsets.
// local
fn xa_be_wasm_vmem_addr32(base: Val, off: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let k = (if al_eq(xa_air_v_op_tag(off), sym("imm-i")) { xa_air_v_op_arg1(off) } else { 0 });
    let ioff = xa_be_wasm_fn_info("__wasm_chk32_off", mc);
    let ichk = xa_be_wasm_fn_info("__wasm_chk32", mc);
    if ((!ioff.is_none()) && (1 <= k) && (k <= 4080)) {
        let r = xa_be_wasm_op(base, 126, None, fx, mc, acc);
        vec![xa_obj_wasm_call(nth(0, ioff), xa_obj_wasm_i64_const((4096 - k), head(r))), tail(r), k]
    } else {
        let r0 = xa_be_wasm_op(base, 126, None, fx, mc, acc);
        let r1 = if (al_eq(xa_air_v_op_tag(off), sym("imm-i")) && (xa_air_v_op_arg1(off) == 0)) {
            r0
        } else {
            {
                let r = xa_be_wasm_op(off, 126, None, fx, tail(r0), head(r0));
                cons(cons(124, head(r)), tail(r))
            }
        };
        let a = if (!ichk.is_none()) {
            xa_obj_wasm_call(nth(0, ichk), head(r1))
        } else {
            xa_be_wasm_chk_addr(32, fx, tail(r1), head(r1))
        };
        vec![a, tail(r1), 0]
    }
}

/// True when the 32-byte `vpair` access at instruction key `k0` is proven in-bounds by a hoisted loop preheader.
// local
fn xa_be_wasm_vpair_skip_p(k0: Val, fx: Val) -> Val {
    let vp1 = fx.get("vp-skip");
    let sp = fx.get("mchk-span");
    let vp2 = (if sp.is_none() { None } else { sp.get("vp-skip") });
    (
        ((!vp1.is_none()) && (!vp1.get(k0).is_none())) ||
        ((!vp2.is_none()) && (!vp2.get(k0).is_none()))
    )
}

/// Emit a fused 2x128-bit `v.load` or `v.store` pair sharing one checked (or preheader-proven) i32 pointer.
pub fn xa_be_wasm_emit_vpair(ins0: Val, ins1: Val, bi: Val, ii: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let op = xa_air_inst_op(ins0).to_string();
    let a0 = xa_air_inst_args(ins0);
    let a1 = xa_air_inst_args(ins1);
    let ti = fx.get("ti");
    let bop = nth(1, a0);
    let oop = nth(2, a0);
    let skip = fx.get("mchk-skip");
    let k0 = al_wrap((al_wrap((bi * 4294967296)) + ii));
    let unck = (
        (!skip.is_none()) &&
        ((!skip.get(k0).is_none()) && (!((skip.get(al_wrap((k0 + 1)))).is_none())))
    );
    let r0 = (if al_truthy(&(xa_be_wasm_vpair_skip_p(k0, fx))) { {
        let rb = xa_be_wasm_op(bop, 126, None, fx, mc, acc);
        let ro = xa_be_wasm_op(oop, 126, None, fx, tail(rb), xa_obj_wasm_op(167, head(rb)));
        vec![xa_obj_wasm_op(106, xa_obj_wasm_op(167, head(ro))), tail(ro), 0]
    } } else { (if al_truthy(&(unck)) { xa_be_wasm_vmem_addr_unck(bop, oop, 4080, fx, mc, acc) } else { xa_be_wasm_vmem_addr32(bop, oop, fx, mc, acc) }) });
    let mo = nth(2, r0);
    if (op == "v.load") {
        let d0 = xa_air_v_dst_name(head(xa_air_inst_dsts(ins0)));
        let d1 = xa_air_v_dst_name(head(xa_air_inst_dsts(ins1)));
        let a = {
            let __th_1 = nth(0, r0);
            let __th_2 = xa_obj_wasm_local_tee(ti, __th_1);
            let __th_3 = xa_be_wasm_load_ty_o("vec", mo, __th_2);
            let __th_4 = xa_be_wasm_set(d0, 123, fx, __th_3);
            let __th_5 = xa_obj_wasm_local_get(ti, __th_4);
            let __th_6 = xa_be_wasm_load_ty_o("vec", al_wrap((mo + 16)), __th_5);
            xa_be_wasm_set(d1, 123, fx, __th_6)
        };
        cons(a, nth(1, r0))
    } else {
        let r1 = xa_be_wasm_op(nth(3, a0), 123, None, fx, nth(1, r0), xa_obj_wasm_local_tee(ti, nth(0, r0)));
        let a_st0 = xa_obj_wasm_local_get(ti, xa_be_wasm_store_ty_o("vec", mo, head(r1)));
        let r2 = xa_be_wasm_op(nth(3, a1), 123, None, fx, tail(r1), a_st0);
        cons(xa_be_wasm_store_ty_o("vec", al_wrap((mo + 16)), head(r2)), tail(r2))
    }
}

/// True when every predecessor `p` of loop header `h` is either a forward entry `< h` or the loop body `b`.
// local
fn xa_be_wasm_nloop_preds_ok_p(ps: Val, h: Val, b: Val) -> Val {
    if ps.is_none() {
        true
    } else if ((head(ps) < h) || (head(ps) == b)) {
        xa_be_wasm_nloop_preds_ok_p(tail(ps), h, b)
    } else {
        None
    }
}

/// Detect consecutive 2-block natural loops `(h, h+1)` eligible for a native reducible Wasm `loop ... br 0 ... end`.
// local
fn xa_be_wasm_nloops_scan(blks: Val, bidx: Val, preds: Val, h: Val, nb: Val, hdrs: Val, bodies: Val) -> Val {
    if (al_wrap((h + 1)) >= nb) {
        cons(hdrs, bodies)
    } else {
        let b = al_wrap((h + 1));
        let bh = xa_air_v_blk_at(blks, h);
        let bb = xa_air_v_blk_at(blks, b);
        let th = xa_air_blk_term(bh);
        let tb = xa_air_blk_term(bb);
        let ok_t = if (!th.is_none()) {
            if (xa_air_term_op(th).to_string() == "br") {
                if xa_air_blk_params(bb).is_none() {
                    if (!tb.is_none()) {
                        if (xa_air_term_op(tb).to_string() == "jump") {
                            if (bidx.get(xa_air_v_op_arg1(head(xa_air_term_args(tb)))) == h) {
                                (if (preds.get(b) == vec![h]) { xa_be_wasm_nloop_preds_ok_p(preds.get(h), h, b) } else { None })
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
        if (!al_truthy(&(ok_t))) {
            xa_be_wasm_nloops_scan(blks, bidx, preds, al_wrap((h + 1)), nb, hdrs, bodies)
        } else {
            let targs = xa_air_term_args(th);
            let bt = nth(1, targs);
            let bf = nth(2, targs);
            let ti = bidx.get(xa_air_v_op_arg1(bt));
            let fi = bidx.get(xa_air_v_op_arg1(bf));
            let is_t = ((ti == b) && (xa_air_v_op_arg2(bt).is_none() && ((fi < h) || (fi > b))));
            let is_f = ((fi == b) && (xa_air_v_op_arg2(bf).is_none() && ((ti < h) || (ti > b))));
            if (al_truthy(&(is_t)) || al_truthy(&(is_f))) {
                xa_be_wasm_nloops_scan(blks, bidx, preds, al_wrap((h + 2)), nb, map_put(hdrs, h, cons(b, is_t)), map_put(bodies, b, h))
            } else {
                xa_be_wasm_nloops_scan(blks, bidx, preds, al_wrap((h + 1)), nb, hdrs, bodies)
            }
        }
    }
}

/// Plan native reducible 2-block Wasm loops for a function: returns `(cons hdr-map body-map)`.
pub fn xa_be_wasm_nloops(blks: Val, infos: Val, bidx: Val, nb: Val) -> Val {
    xa_be_wasm_nloops_scan(blks, bidx, xa_be_wasm_ssync_preds(infos, 0, nb, HashMap::new()), 0, nb, HashMap::new(), HashMap::new())
}

/// Emit the header branch of a native 2-block loop, exiting out of `loop` (depth +1/+2) and falling through to body `h+1`.
pub fn xa_be_wasm_emit_nloop_br(tm: Val, bi: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let args = xa_air_term_args(tm);
    let c0 = nth(0, args);
    let bt = nth(1, args);
    let bf = nth(2, args);
    let body_is_t = tail(fx.get("nloop-hdr").get(bi));
    let ex = (if al_truthy(&(body_is_t)) { bf } else { bt });
    let j = xa_be_wasm_edge_idx(ex, fx);
    if ((j > bi) && xa_air_v_op_arg2(ex).is_none()) {
        let r0 = xa_be_wasm_push_br_cond(c0, body_is_t, fx, mc, acc);
        cons(xa_be_wasm_brif(ex, bi, 1, fx, head(r0)), tail(r0))
    } else {
        let r0 = xa_be_wasm_push_br_cond(c0, body_is_t, fx, mc, acc);
        let r1 = xa_be_wasm_edge(ex, bi, 2, fx, tail(r0), xa_obj_wasm_if(64, head(r0)));
        cons(xa_obj_wasm_end(head(r1)), tail(r1))
    }
}

/// Emit the back-edge jump of a native 2-block loop body directly to its enclosing `loop` (`br 0`).
pub fn xa_be_wasm_emit_nloop_back(tm: Val, h: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let r = xa_be_wasm_edge_copy(head(xa_air_term_args(tm)), h, fx, mc, acc);
    cons(xa_obj_wasm_br(0, head(r)), tail(r))
}

/// True when forward Wasm byte list `bs` contains contiguous 4-byte sequence `(b0 b1 b2 b3)`.
// local
fn xa_be_wasm_bytes_has4_p(bs: Val, b0: Val, b1: Val, b2: Val, b3: Val) -> Val {
    if (bs.is_none() ||
        tail(bs).is_none() ||
        tail(tail(bs)).is_none() ||
        tail(tail(tail(bs))).is_none()) {
        None
    } else if ((nth(0, bs) == b0) && (nth(1, bs) == b1) && (nth(2, bs) == b2) && (nth(3, bs) == b3)) {
        true
    } else {
        xa_be_wasm_bytes_has4_p(tail(bs), b0, b1, b2, b3)
    }
}

/// True when forward Wasm byte list `bs` contains contiguous 3-byte sequence `(b0 b1 b2)`.
// local
fn xa_be_wasm_bytes_has3_p(bs: Val, b0: Val, b1: Val, b2: Val) -> Val {
    if (bs.is_none() || tail(bs).is_none() || tail(tail(bs)).is_none()) {
        None
    } else if ((nth(0, bs) == b0) && (nth(1, bs) == b1) && (nth(2, bs) == b2)) {
        true
    } else {
        xa_be_wasm_bytes_has3_p(tail(bs), b0, b1, b2)
    }
}

/// Minimal `f32` `v.div` + `v.sqrt` AIR-L module verifying `f32x4.div` (231) and `f32x4.sqrt` (227) emission.
// local
fn xa_be_wasm_f32_divsqrt_src() -> Val {
    concat("(air-module wasm_f32_ds\n", "  (func f32_ds ((d val ((kind f32-vec))) (a val ((kind f32-vec))) (b val ((kind f32-vec)))) -> (val)\n", "    (attrs (effects read write) loop-opt)\n", "    (block entry ((d val ((kind f32-vec))) (a val ((kind f32-vec))) (b val ((kind f32-vec))))\n", "      (= (va (vec f32 4)) (v.load (type (vec f32 4)) a (i 11)))\n", "      (= (vb (vec f32 4)) (v.load (type (vec f32 4)) b (i 11)))\n", "      (= (vs (vec f32 4)) (v.sqrt va))\n", "      (= (vr (vec f32 4)) (v.div vs vb))\n", "      (v.store (type (vec f32 4)) d (i 11) vr)\n", "      (ret d))))\n")
}

/// Minimal dual-width `lv-avx2` f64 add map fixture for `xa-be-wasm-w256-selftest`.
// local
fn xa_be_wasm_w256_st_src() -> Val {
    concat("(air-module wasm_w256\n", "  (func w256_add ((d val ((kind f64-vec))) (a val ((kind f64-vec))) (b val ((kind f64-vec))) (n i64)) -> (val)\n", "    (attrs (effects read write div sync) loop-opt)\n", "    (block entry ((d val ((kind f64-vec))) (a val ((kind f64-vec))) (b val ((kind f64-vec))) (n i64))\n", "      (= (l4 i64) (l.sub n (i 4))) (= (l2 i64) (l.sub n (i 2))) (jump sel))\n", "    (block sel () (attrs lv-avx2) (= (hx b1) (l.cpu.has (sym avx2-fma))) (br hx (h4 (i 0)) (h2 (i 0))))\n", "    (block h4 ((i4 i64)) (attrs loop-header) (= (c4 b1) (l.le i4 l4)) (br c4 b4 vz))\n", "    (block b4 () (= (s4 i64) (l.shl i4 (i 3))) (= (o4 i64) (l.add s4 (i 11)))\n", "      (= (va (vec f64 4)) (v.load (type (vec f64 4)) a o4)) (= (vb (vec f64 4)) (v.load (type (vec f64 4)) b o4))\n", "      (= (vr (vec f64 4)) (v.add va vb)) (v.store (type (vec f64 4)) d o4 vr) (= (n4 i64) (l.add i4 (i 4))) (jump h4 n4))\n", "    (block vz () (v.zeroupper) (jump done i4))\n", "    (block h2 ((i2 i64)) (attrs loop-header) (= (c2 b1) (l.le i2 l2)) (br c2 b2 (done i2)))\n", "    (block b2 () (= (s2 i64) (l.shl i2 (i 3))) (= (o2 i64) (l.add s2 (i 11)))\n", "      (= (va2 (vec f64 2)) (v.load (type (vec f64 2)) a o2)) (= (vb2 (vec f64 2)) (v.load (type (vec f64 2)) b o2))\n", "      (= (vr2 (vec f64 2)) (v.add va2 vb2)) (v.store (type (vec f64 2)) d o2 vr2) (= (n2 i64) (l.add i2 (i 2))) (jump h2 n2))\n", "    (block done ((ix i64)) (ret d))))\n")
}

/// Mismatched-exit `lv-avx2` fixture (`vz` exits to `done`, `h2` exits to `done2`): must fail closed to 128-bit strip.
// local
fn xa_be_wasm_w256_bad_src() -> Val {
    concat("(air-module wasm_w256_bad\n", "  (func w256_bad ((d val ((kind f64-vec))) (a val ((kind f64-vec))) (n i64)) -> (val)\n", "    (attrs (effects read write div sync) loop-opt)\n", "    (block entry ((d val ((kind f64-vec))) (a val ((kind f64-vec))) (n i64))\n", "      (= (l4 i64) (l.sub n (i 4))) (= (l2 i64) (l.sub n (i 2))) (jump sel))\n", "    (block sel () (attrs lv-avx2) (= (hx b1) (l.cpu.has (sym avx2-fma))) (br hx (h4 (i 0)) (h2 (i 0))))\n", "    (block h4 ((i4 i64)) (attrs loop-header) (= (c4 b1) (l.le i4 l4)) (br c4 b4 vz))\n", "    (block b4 () (= (s4 i64) (l.shl i4 (i 3))) (= (o4 i64) (l.add s4 (i 11)))\n", "      (= (va (vec f64 4)) (v.load (type (vec f64 4)) a o4)) (v.store (type (vec f64 4)) d o4 va) (= (n4 i64) (l.add i4 (i 4))) (jump h4 n4))\n", "    (block vz () (v.zeroupper) (jump done i4))\n", "    (block h2 ((i2 i64)) (attrs loop-header) (= (c2 b1) (l.le i2 l2)) (br c2 b2 (done2 i2)))\n", "    (block b2 () (= (s2 i64) (l.shl i2 (i 3))) (= (o2 i64) (l.add s2 (i 11)))\n", "      (= (va2 (vec f64 2)) (v.load (type (vec f64 2)) a o2)) (v.store (type (vec f64 2)) d o2 va2) (= (n2 i64) (l.add i2 (i 2))) (jump h2 n2))\n", "    (block done ((ix i64)) (ret d))\n", "    (block done2 ((iy i64)) (ret a))))\n")
}

/// Unit self-test for Wasm32 2x128-bit SIMD128 legalization, `offset=16` fusion, fail-closed bad-exit, and f32 div/sqrt.
pub fn xa_be_wasm_w256_selftest() -> Val {
    let infos = map_put(map_put(map_put(map_put(HashMap::new(), "rt_wasm_oob_trap", vec![0]), "__wasm_chk16", vec![1]), "__wasm_chk32", vec![2]), "__wasm_chk32_off", vec![3]);
    let mc = map_put(map_put(HashMap::new(), "nogc", HashMap::new()), "fns", infos);
    let pr = xa_air_parse_str(xa_be_wasm_w256_st_src());
    let fn0 = (if al_truthy(&(head(pr))) { head(xa_air_mod_funcs(tail(pr))) } else { None });
    let fn1 = (if fn0.is_none() { None } else { xa_be_wasm_w256_fn(fn0, mc) });
    let rec = (if fn1.is_none() { None } else { head(xa_be_wasm_compile_fn(fn0, None, None, None, mc)) });
    let body = (if rec.is_none() { None } else { reverse(nth(4, rec)) });
    let has_ld16 = xa_be_wasm_bytes_has4_p(body, 253, 0, 4, 16);
    let has_st16 = xa_be_wasm_bytes_has4_p(body, 253, 11, 4, 16);
    let has_nloop = xa_be_wasm_bytes_has3_p(body, 12, 0, 11);
    let bpr = xa_air_parse_str(xa_be_wasm_w256_bad_src());
    let bfn0 = (if al_truthy(&(head(bpr))) { head(xa_air_mod_funcs(tail(bpr))) } else { None });
    let bfn1 = (if bfn0.is_none() { None } else { xa_be_wasm_w256_fn(bfn0, mc) });
    let bad_ok = (
        (!bfn1.is_none()) &&
        ((!al_truthy(&(xa_air_opt_lv_avx2_p(bfn1)))) && xa_air_fn_blkidx(bfn1).get("h4").is_none())
    );
    let dpr = xa_air_parse_str(xa_be_wasm_f32_divsqrt_src());
    let dfn0 = (if al_truthy(&(head(dpr))) { head(xa_air_mod_funcs(tail(dpr))) } else { None });
    let drec = (if dfn0.is_none() { None } else { head(xa_be_wasm_compile_fn(dfn0, None, None, None, mc)) });
    let dbody = (if drec.is_none() { None } else { reverse(nth(4, drec)) });
    let has_f32_sqrt = xa_be_wasm_bytes_has3_p(dbody, 253, 227, 1);
    let has_f32_div = xa_be_wasm_bytes_has3_p(dbody, 253, 231, 1);
    let ok = if (!fn1.is_none()) {
        if (!al_truthy(&(xa_air_opt_lv_avx2_p(fn1)))) {
            if al_truthy(&(has_ld16)) {
                if al_truthy(&(has_st16)) {
                    if al_truthy(&(has_nloop)) {
                        if al_truthy(&(bad_ok)) {
                            (if al_truthy(&(has_f32_sqrt)) { has_f32_div } else { None })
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
    if al_truthy(&(ok)) {
        true
    } else {
        panic!("{}", concat("wasm-w256 selftest: ", format_sexp(
    vec![
        sym("ld16"),
        has_ld16,
        sym("st16"),
        has_st16,
        sym("nloop"),
        has_nloop,
        sym("bad"),
        bad_ok,
        sym("f32-sqrt"),
        has_f32_sqrt,
        sym("f32-div"),
        has_f32_div
    ]
)));
    }
}

/// CLI entry point for `xa-be-wasm-w256-selftest` (`--call xa-be-wasm-w256-selftest-cli`).
// !caps: !io
pub fn xa_be_wasm_w256_selftest_cli() -> Val {
    xa_be_wasm_w256_selftest();
    print("[PASS] wasm32 2x128 SIMD128 legalization, offset=16 fusion, native loop, bad-exit & f32 div/sqrt");
    0
}

/// Count SSA var uses in operand worklist `stk` into map `uc` (100% tail-recursive).
// local
fn xa_be_wasm_gd_use_ops(stk: Val, uc: Val) -> Val {
    if (!pairp(stk)) {
        uc
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if (!pairp(x)) {
            xa_be_wasm_gd_use_ops(rem, uc)
        } else if al_eq(head(x), sym("var")) {
            let vn = nth(1, x);
            let c = uc.get(vn);
            xa_be_wasm_gd_use_ops(rem, map_put(uc, vn, (if c.is_none() { 1 } else { al_wrap((c + 1)) })))
        } else if al_eq(head(x), sym("blk-ref")) {
            xa_be_wasm_gd_use_ops(cons(nth(2, x), rem), uc)
        } else if symbolp(head(x)) {
            xa_be_wasm_gd_use_ops(cons(tail(x), rem), uc)
        } else {
            xa_be_wasm_gd_use_ops(cons(head(x), cons(tail(x), rem)), uc)
        }
    }
}

/// Count SSA var uses across instructions `i..n-1` into map `uc`.
// local
fn xa_be_wasm_gd_use_insts(insts: Val, i: Val, n: Val, uc: Val) -> Val {
    if (i >= n) {
        uc
    } else {
        xa_be_wasm_gd_use_insts(insts, al_wrap((i + 1)), n, xa_be_wasm_gd_use_ops(xa_air_inst_args(xa_air_v_inst_at(insts, i)), uc))
    }
}

/// Count SSA var uses and build `bmap` (`blk-name -> blk`) across `blks[bi..nb-1]`.
pub fn xa_be_wasm_gd_scan_blks(blks: Val, bi: Val, nb: Val, bmap: Val, uc: Val) -> Val {
    if (bi >= nb) {
        cons(bmap, uc)
    } else {
        let b = xa_air_v_blk_at(blks, bi);
        let insts = xa_air_blk_insts(b);
        let uc1 = xa_be_wasm_gd_use_insts(insts, 0, xa_air_v_ninsts(insts), uc);
        let tm = xa_air_blk_term(b);
        let uc2 = (if tm.is_none() { uc1 } else { xa_be_wasm_gd_use_ops(xa_air_term_args(tm), uc1) });
        xa_be_wasm_gd_scan_blks(blks, al_wrap((bi + 1)), nb, map_put(bmap, xa_air_blk_name(b), b), uc2)
    }
}

/// Return single destination var name of instruction `ins`, or nil.
pub fn xa_be_wasm_gd_dst(ins: Val) -> Val {
    let ds = xa_air_inst_dsts(ins);
    if (pairp(ds) && tail(ds).is_none()) {
        xa_air_v_dst_name(head(ds))
    } else {
        None
    }
}

/// True when `dm[dlbl]` is the canonical `"Runtime type error\n"` string.
// local
fn xa_be_wasm_gd_is_rtype_err_p(dlbl: Val, dm: Val) -> Val {
    let e = (if dm.is_none() { None } else { dm.get(dlbl) });
    (pairp(e) && ((nth(0, e) == "string") && (nth(1, e) == "Runtime type error\n")))
}

/// Return `(list v bv av cv K)` if `insts[ni-3..ni-1]` is `(l.val.bits v) / (l.and bv 7) / (l.eq av K)`, else nil.
pub fn xa_be_wasm_gd_tag_tail(insts: Val, ni: Val) -> Val {
    if (ni < 3) {
        None
    } else {
        let i0 = xa_air_v_inst_at(insts, al_wrap((ni - 3)));
        let i1 = xa_air_v_inst_at(insts, al_wrap((ni - 2)));
        let i2 = xa_air_v_inst_at(insts, al_wrap((ni - 1)));
        let bv = xa_be_wasm_gd_dst(i0);
        let av = xa_be_wasm_gd_dst(i1);
        let cv = xa_be_wasm_gd_dst(i2);
        let a0 = xa_air_inst_args(i0);
        let a1 = xa_air_inst_args(i1);
        let a2 = xa_air_inst_args(i2);
        if (al_truthy(&(bv)) &&
            al_truthy(&(av)) &&
            al_truthy(&(cv)) &&
            (xa_air_inst_op(i0).to_string() == "l.val.bits") &&
            pairp(a0) &&
            al_eq(xa_air_v_op_tag(head(a0)), sym("var")) &&
            (xa_air_inst_op(i1).to_string() == "l.and") &&
            (xa_list_len(a1) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, a1)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, a1)) == bv) &&
            al_eq(xa_air_v_op_tag(nth(1, a1)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, a1)) == 7) &&
            (xa_air_inst_op(i2).to_string() == "l.eq") &&
            (xa_list_len(a2) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, a2)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, a2)) == av) &&
            al_eq(xa_air_v_op_tag(nth(1, a2)), sym("imm-i"))) {
            vec![xa_air_v_op_arg1(head(a0)), bv, av, cv, xa_air_v_op_arg1(nth(1, a2))]
        } else {
            None
        }
    }
}

/// Return `imm-data` label if `eb` is a 0-param non-handler block doing `h.const (imm-data K)` + `trap user_str`, else nil.
pub fn xa_be_wasm_gd_err_str(eb: Val) -> Val {
    if (eb.is_none() ||
        pairp(xa_air_blk_params(eb)) ||
        al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(eb), "handler")))) {
        None
    } else {
        let is = xa_air_blk_insts(eb);
        let tm = xa_air_blk_term(eb);
        if ((xa_air_v_ninsts(is) == 1) && (!tm.is_none()) && (xa_air_term_op(tm).to_string() == "trap")) {
            let i0 = xa_air_v_inst_at(is, 0);
            let dn = xa_be_wasm_gd_dst(i0);
            let a0 = xa_air_inst_args(i0);
            let ta = xa_air_term_args(tm);
            if (al_truthy(&(dn)) &&
                (xa_air_inst_op(i0).to_string() == "h.const") &&
                pairp(a0) &&
                al_eq(xa_air_v_op_tag(head(a0)), sym("imm-data")) &&
                (xa_list_len(ta) == 2) &&
                ((xa_air_v_op_arg1(nth(0, ta))).to_string() == "user_str") &&
                al_eq(xa_air_v_op_tag(nth(1, ta)), sym("var")) &&
                (xa_air_v_op_arg1(nth(1, ta)) == dn)) {
                xa_air_v_op_arg1(head(a0))
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// True when `blk` is a 0-param non-handler block with 0 instructions whose terminator is `(jump (blk-ref tgt nil))`.
// local
fn xa_be_wasm_gd_jump_only_p(blk: Val, tgt: Val) -> Val {
    if (!blk.is_none()) {
        if xa_air_blk_params(blk).is_none() {
            if (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))))) {
                if (xa_air_v_ninsts(xa_air_blk_insts(blk)) == 0) {
                    {
                        let tm = xa_air_blk_term(blk);
                        let ta = if ((!tm.is_none()) && (xa_air_term_op(tm).to_string() == "jump")) {
                            xa_air_term_args(tm)
                        } else {
                            None
                        };
                        (
                            (xa_list_len(ta) == 1) &&
                            (
                                al_eq(head(head(ta)), sym("blk-ref")) &&
                                ((nth(1, head(ta)) == tgt) && (nth(2, head(ta))).is_none())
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

/// Return `b_len_name` if `b_sub` is the exact `sub == 104` guard for `v` -> `err` (accepting `-O2` direct collapse,
/// `-O1` post-CFG-collapse `b_s152 -> (jump err)`, or legacy `b_s120 -> b_s152` chains), else nil.
// local
fn xa_be_wasm_gd_match_sub104(b_sub: Val, v: Val, err: Val, bmap: Val, uc: Val) -> Val {
    if (b_sub.is_none() ||
        pairp(xa_air_blk_params(b_sub)) ||
        al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(b_sub), "handler"))) ||
        (!(xa_air_v_ninsts(xa_air_blk_insts(b_sub)) == 3))) {
        None
    } else {
        let is = xa_air_blk_insts(b_sub);
        let tm = xa_air_blk_term(b_sub);
        let i0 = xa_air_v_inst_at(is, 0);
        let i1 = xa_air_v_inst_at(is, 1);
        let i2 = xa_air_v_inst_at(is, 2);
        let hv = xa_be_wasm_gd_dst(i0);
        let sv = xa_be_wasm_gd_dst(i1);
        let c1 = xa_be_wasm_gd_dst(i2);
        let a0 = xa_air_inst_args(i0);
        let a1 = xa_air_inst_args(i1);
        let a2 = xa_air_inst_args(i2);
        let ta = if ((!tm.is_none()) && (xa_air_term_op(tm).to_string() == "br")) {
            xa_air_term_args(tm)
        } else {
            None
        };
        let svu = (if sv.is_none() { 0 } else { uc.get(sv) });
        if (al_truthy(&(hv)) &&
            al_truthy(&(sv)) &&
            al_truthy(&(c1)) &&
            (uc.get(hv) == 1) &&
            (uc.get(c1) == 1) &&
            (xa_air_inst_op(i0).to_string() == "l.load") &&
            (xa_list_len(a0) == 3) &&
            (xa_air_v_op_arg1(nth(0, a0)) == "i64") &&
            al_eq(xa_air_v_op_tag(nth(1, a0)), sym("var")) &&
            (xa_air_v_op_arg1(nth(1, a0)) == v) &&
            al_eq(xa_air_v_op_tag(nth(2, a0)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(2, a0)) == -5) &&
            (xa_air_inst_op(i1).to_string() == "l.and") &&
            (xa_list_len(a1) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, a1)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, a1)) == hv) &&
            al_eq(xa_air_v_op_tag(nth(1, a1)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, a1)) == 248) &&
            (xa_air_inst_op(i2).to_string() == "l.eq") &&
            (xa_list_len(a2) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, a2)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, a2)) == sv) &&
            al_eq(xa_air_v_op_tag(nth(1, a2)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, a2)) == 104) &&
            (xa_list_len(ta) == 3) &&
            al_eq(xa_air_v_op_tag(nth(0, ta)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, ta)) == c1) &&
            (nth(2, nth(1, ta))).is_none() &&
            (nth(2, nth(2, ta))).is_none()) {
            let ok_nm = nth(1, nth(1, ta));
            let f1 = nth(1, nth(2, ta));
            if ((svu == 1) && ((f1 == err) || al_truthy(&(xa_be_wasm_gd_jump_only_p(bmap.get(f1), err))))) {
                ok_nm
            } else if ((svu == 2) || (svu == 3)) {
                let b120 = bmap.get(f1);
                if ((!b120.is_none()) &&
                    xa_air_blk_params(b120).is_none() &&
                    (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(b120), "handler"))))) &&
                    (xa_air_v_ninsts(xa_air_blk_insts(b120)) == 1) &&
                    (!xa_air_blk_term(b120).is_none())) {
                    let j0 = xa_air_v_inst_at(xa_air_blk_insts(b120), 0);
                    let c2 = xa_be_wasm_gd_dst(j0);
                    let ja = xa_air_inst_args(j0);
                    let jtm = xa_air_blk_term(b120);
                    let jop = xa_air_term_op(jtm).to_string();
                    let jta = xa_air_term_args(jtm);
                    let eq120 = if al_truthy(&(c2)) {
                        (
                            (xa_air_inst_op(j0).to_string() == "l.eq") &&
                            (
                                (xa_list_len(ja) == 2) &&
                                (
                                    al_eq(xa_air_v_op_tag(nth(0, ja)), sym("var")) &&
                                    (
                                        (xa_air_v_op_arg1(nth(0, ja)) == sv) &&
                                        (al_eq(xa_air_v_op_tag(nth(1, ja)), sym("imm-i")) && (xa_air_v_op_arg1(nth(1, ja)) == 120))
                                    )
                                )
                            )
                        )
                    } else {
                        None
                    };
                    let jmp_err = if al_truthy(&(eq120)) {
                        (
                            (svu == 2) &&
                            (
                                uc.get(c2).is_none() &&
                                (
                                    (jop == "jump") &&
                                    (
                                        (xa_list_len(jta) == 1) &&
                                        (
                                            al_eq(head(head(jta)), sym("blk-ref")) &&
                                            ((nth(1, head(jta)) == err) && (nth(2, head(jta))).is_none())
                                        )
                                    )
                                )
                            )
                        )
                    } else {
                        None
                    };
                    let f2 = if (al_truthy(&(eq120)) &&
                            (uc.get(c2) == 1) &&
                            (jop == "br") &&
                            (xa_list_len(jta) == 3) &&
                            al_eq(xa_air_v_op_tag(nth(0, jta)), sym("var")) &&
                            (xa_air_v_op_arg1(nth(0, jta)) == c2) &&
                            (nth(1, nth(1, jta)) == err) &&
                            (nth(2, nth(1, jta))).is_none() &&
                            (nth(2, nth(2, jta))).is_none()) {
                        nth(1, nth(2, jta))
                    } else {
                        None
                    };
                    if al_truthy(&(jmp_err)) {
                        ok_nm
                    } else if f2.is_none() {
                        None
                    } else if (svu == 2) {
                        if ((f2 == err) || al_truthy(&(xa_be_wasm_gd_jump_only_p(bmap.get(f2), err)))) {
                            ok_nm
                        } else {
                            None
                        }
                    } else {
                        let b152 = bmap.get(f2);
                        if ((!b152.is_none()) &&
                            xa_air_blk_params(b152).is_none() &&
                            (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(b152), "handler"))))) &&
                            (xa_air_v_ninsts(xa_air_blk_insts(b152)) == 1) &&
                            (xa_air_term_op(xa_air_blk_term(b152)).to_string() == "br")) {
                            let k0 = xa_air_v_inst_at(xa_air_blk_insts(b152), 0);
                            let c3 = xa_be_wasm_gd_dst(k0);
                            let ka = xa_air_inst_args(k0);
                            let kta = xa_air_term_args(xa_air_blk_term(b152));
                            if (al_truthy(&(c3)) &&
                                (uc.get(c3) == 1) &&
                                (xa_air_inst_op(k0).to_string() == "l.eq") &&
                                (xa_list_len(ka) == 2) &&
                                al_eq(xa_air_v_op_tag(nth(0, ka)), sym("var")) &&
                                (xa_air_v_op_arg1(nth(0, ka)) == sv) &&
                                al_eq(xa_air_v_op_tag(nth(1, ka)), sym("imm-i")) &&
                                (xa_air_v_op_arg1(nth(1, ka)) == 152) &&
                                (xa_list_len(kta) == 3) &&
                                al_eq(xa_air_v_op_tag(nth(0, kta)), sym("var")) &&
                                (xa_air_v_op_arg1(nth(0, kta)) == c3) &&
                                (nth(1, nth(1, kta)) == err) &&
                                (nth(2, nth(1, kta))).is_none() &&
                                (nth(1, nth(2, kta)) == err) &&
                                (nth(2, nth(2, kta))).is_none()) {
                                ok_nm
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
    }
}

/// Match struct guard tail `(b_len -> b_tag -> ok)` for `v` and `err` (supporting both `l.shl 3 + l.eq` and `-O2`
/// strength-reduced unshifted `l.eq`); return `(list len_fx sym ok)` or nil.
// local
fn xa_be_wasm_gd_match_struct(b_len: Val, v: Val, err: Val, bmap: Val, uc: Val) -> Val {
    let ni = if (b_len.is_none() ||
            pairp(xa_air_blk_params(b_len)) ||
            al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(b_len), "handler")))) {
        -1
    } else {
        xa_air_v_ninsts(xa_air_blk_insts(b_len))
    };
    if ((!(ni == 3)) && (!(ni == 2))) {
        None
    } else {
        let is = xa_air_blk_insts(b_len);
        let tm = xa_air_blk_term(b_len);
        let i0 = xa_air_v_inst_at(is, 0);
        let a0 = xa_air_inst_args(i0);
        let lv = xa_be_wasm_gd_dst(i0);
        let ta = if ((!tm.is_none()) && (xa_air_term_op(tm).to_string() == "br")) {
            xa_air_term_args(tm)
        } else {
            None
        };
        let len_fx = if (al_truthy(&(lv)) &&
                (uc.get(lv) == 1) &&
                (xa_air_inst_op(i0).to_string() == "l.load") &&
                (xa_list_len(a0) == 3) &&
                (xa_air_v_op_arg1(nth(0, a0)) == "i64") &&
                al_eq(xa_air_v_op_tag(nth(1, a0)), sym("var")) &&
                (xa_air_v_op_arg1(nth(1, a0)) == v) &&
                al_eq(xa_air_v_op_tag(nth(2, a0)), sym("imm-i")) &&
                (xa_air_v_op_arg1(nth(2, a0)) == 3) &&
                (xa_list_len(ta) == 3) &&
                al_eq(xa_air_v_op_tag(nth(0, ta)), sym("var")) &&
                (nth(2, nth(1, ta))).is_none() &&
                (nth(1, nth(2, ta)) == err) &&
                (nth(2, nth(2, ta))).is_none()) {
            if (ni == 3) {
                {
                    let i1 = xa_air_v_inst_at(is, 1);
                    let i2 = xa_air_v_inst_at(is, 2);
                    let lfx = xa_be_wasm_gd_dst(i1);
                    let cl = xa_be_wasm_gd_dst(i2);
                    let a1 = xa_air_inst_args(i1);
                    let a2 = xa_air_inst_args(i2);
                    if (al_truthy(&(lfx)) &&
                        al_truthy(&(cl)) &&
                        (uc.get(lfx) == 1) &&
                        (uc.get(cl) == 1) &&
                        (xa_air_inst_op(i1).to_string() == "l.shl") &&
                        (xa_list_len(a1) == 2) &&
                        al_eq(xa_air_v_op_tag(nth(0, a1)), sym("var")) &&
                        (xa_air_v_op_arg1(nth(0, a1)) == lv) &&
                        al_eq(xa_air_v_op_tag(nth(1, a1)), sym("imm-i")) &&
                        (xa_air_v_op_arg1(nth(1, a1)) == 3) &&
                        (xa_air_inst_op(i2).to_string() == "l.eq") &&
                        (xa_list_len(a2) == 2) &&
                        al_eq(xa_air_v_op_tag(nth(0, a2)), sym("var")) &&
                        (xa_air_v_op_arg1(nth(0, a2)) == lfx) &&
                        al_eq(xa_air_v_op_tag(nth(1, a2)), sym("imm-i")) &&
                        (xa_air_v_op_arg1(nth(0, ta)) == cl)) {
                        let c = xa_air_v_op_arg1(nth(1, a2));
                        if (numberp(c) && (!f64p(c))) {
                            c
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                }
            } else {
                {
                    let i1 = xa_air_v_inst_at(is, 1);
                    let cl = xa_be_wasm_gd_dst(i1);
                    let a1 = xa_air_inst_args(i1);
                    let rl = (if (xa_list_len(a1) == 2) { xa_air_v_op_arg1(nth(1, a1)) } else { None });
                    if (al_truthy(&(cl)) &&
                        (uc.get(cl) == 1) &&
                        (xa_air_inst_op(i1).to_string() == "l.eq") &&
                        (xa_list_len(a1) == 2) &&
                        al_eq(xa_air_v_op_tag(nth(0, a1)), sym("var")) &&
                        (xa_air_v_op_arg1(nth(0, a1)) == lv) &&
                        al_eq(xa_air_v_op_tag(nth(1, a1)), sym("imm-i")) &&
                        numberp(rl) &&
                        (!f64p(rl)) &&
                        (rl >= 0) &&
                        (rl <= 144115188075855871) &&
                        (xa_air_v_op_arg1(nth(0, ta)) == cl)) {
                        al_wrap((rl << 3))
                    } else {
                        None
                    }
                }
            }
        } else {
            None
        };
        if (!len_fx.is_none()) {
            let bt = bmap.get(nth(1, nth(1, ta)));
            if ((!bt.is_none()) &&
                xa_air_blk_params(bt).is_none() &&
                (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(bt), "handler"))))) &&
                (xa_air_v_ninsts(xa_air_blk_insts(bt)) == 5) &&
                (xa_air_term_op(xa_air_blk_term(bt)).to_string() == "br")) {
                let tis = xa_air_blk_insts(bt);
                let tta = xa_air_term_args(xa_air_blk_term(bt));
                let t0 = xa_air_v_inst_at(tis, 0);
                let t1 = xa_air_v_inst_at(tis, 1);
                let t2 = xa_air_v_inst_at(tis, 2);
                let t3 = xa_air_v_inst_at(tis, 3);
                let t4 = xa_air_v_inst_at(tis, 4);
                let tv = xa_be_wasm_gd_dst(t0);
                let sv = xa_be_wasm_gd_dst(t1);
                let tb = xa_be_wasm_gd_dst(t2);
                let sb = xa_be_wasm_gd_dst(t3);
                let ct = xa_be_wasm_gd_dst(t4);
                if (al_truthy(&(tv)) &&
                    al_truthy(&(sv)) &&
                    al_truthy(&(tb)) &&
                    al_truthy(&(sb)) &&
                    al_truthy(&(ct)) &&
                    (uc.get(tv) == 1) &&
                    (uc.get(sv) == 1) &&
                    (uc.get(tb) == 1) &&
                    (uc.get(sb) == 1) &&
                    (uc.get(ct) == 1) &&
                    (xa_air_inst_op(t0).to_string() == "l.load") &&
                    (xa_air_v_op_arg1(nth(0, xa_air_inst_args(t0))) == "val") &&
                    al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(t0))), sym("var")) &&
                    (xa_air_v_op_arg1(nth(1, xa_air_inst_args(t0))) == v) &&
                    al_eq(xa_air_v_op_tag(nth(2, xa_air_inst_args(t0))), sym("imm-i")) &&
                    (xa_air_v_op_arg1(nth(2, xa_air_inst_args(t0))) == 11) &&
                    (xa_air_inst_op(t1).to_string() == "h.const") &&
                    al_eq(xa_air_v_op_tag(head(xa_air_inst_args(t1))), sym("imm-sym")) &&
                    (xa_air_inst_op(t2).to_string() == "l.val.bits") &&
                    (xa_air_v_op_arg1(head(xa_air_inst_args(t2))) == tv) &&
                    (xa_air_inst_op(t3).to_string() == "l.val.bits") &&
                    (xa_air_v_op_arg1(head(xa_air_inst_args(t3))) == sv) &&
                    (xa_air_inst_op(t4).to_string() == "l.eq") &&
                    (xa_air_v_op_arg1(nth(0, xa_air_inst_args(t4))) == tb) &&
                    (xa_air_v_op_arg1(nth(1, xa_air_inst_args(t4))) == sb) &&
                    (xa_list_len(tta) == 3) &&
                    al_eq(xa_air_v_op_tag(nth(0, tta)), sym("var")) &&
                    (xa_air_v_op_arg1(nth(0, tta)) == ct) &&
                    (nth(2, nth(1, tta))).is_none() &&
                    (nth(1, nth(2, tta)) == err) &&
                    (nth(2, nth(2, tta))).is_none()) {
                    vec![len_fx, xa_air_v_op_arg1(head(xa_air_inst_args(t1))), nth(1, nth(1, tta))]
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

/// Match ADT guard tail `(b_len -> b_t0 -> b_lo -> b_hi -> ok)` for `v` and `err` (supporting `-O1` `l.ge lfx 8`
/// and `-O2` strength-reduced `l.ge lv 1` with or without live `lfx`/`lv`); return `(list lfx-or-nil lo_w hi_w ok lv-or-nil)` or nil.
// local
fn xa_be_wasm_gd_match_adt(b_len: Val, v: Val, err: Val, bmap: Val, uc: Val) -> Val {
    let ni = if (b_len.is_none() ||
            pairp(xa_air_blk_params(b_len)) ||
            al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(b_len), "handler")))) {
        -1
    } else {
        xa_air_v_ninsts(xa_air_blk_insts(b_len))
    };
    if ((!(ni == 3)) && (!(ni == 2))) {
        None
    } else {
        let is = xa_air_blk_insts(b_len);
        let tm = xa_air_blk_term(b_len);
        let i0 = xa_air_v_inst_at(is, 0);
        let a0 = xa_air_inst_args(i0);
        let lv = xa_be_wasm_gd_dst(i0);
        let ta = if ((!tm.is_none()) && (xa_air_term_op(tm).to_string() == "br")) {
            xa_air_term_args(tm)
        } else {
            None
        };
        let len_ok = if al_truthy(&(lv)) {
            (
                (xa_air_inst_op(i0).to_string() == "l.load") &&
                (
                    (xa_list_len(a0) == 3) &&
                    (
                        (xa_air_v_op_arg1(nth(0, a0)) == "i64") &&
                        (
                            al_eq(xa_air_v_op_tag(nth(1, a0)), sym("var")) &&
                            (
                                (xa_air_v_op_arg1(nth(1, a0)) == v) &&
                                (
                                    al_eq(xa_air_v_op_tag(nth(2, a0)), sym("imm-i")) &&
                                    (
                                        (xa_air_v_op_arg1(nth(2, a0)) == 3) &&
                                        (
                                            (xa_list_len(ta) == 3) &&
                                            (
                                                al_eq(xa_air_v_op_tag(nth(0, ta)), sym("var")) &&
                                                (
                                                    (nth(2, nth(1, ta))).is_none() &&
                                                    ((nth(1, nth(2, ta)) == err) && (nth(2, nth(2, ta))).is_none())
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
        } else {
            None
        };
        let lv_u = (if al_truthy(&(lv)) { uc.get(lv) } else { 0 });
        let lfx_res = (if (!al_truthy(&(len_ok))) { None } else { (if (ni == 3) { {
            let i1 = xa_air_v_inst_at(is, 1);
            let i2 = xa_air_v_inst_at(is, 2);
            let lfx = xa_be_wasm_gd_dst(i1);
            let cl = xa_be_wasm_gd_dst(i2);
            let a1 = xa_air_inst_args(i1);
            let a2 = xa_air_inst_args(i2);
            if (al_truthy(&(lfx)) &&
                al_truthy(&(cl)) &&
                (uc.get(cl) == 1) &&
                (xa_air_inst_op(i1).to_string() == "l.shl") &&
                (xa_list_len(a1) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, a1)), sym("var")) &&
                (xa_air_v_op_arg1(nth(0, a1)) == lv) &&
                al_eq(xa_air_v_op_tag(nth(1, a1)), sym("imm-i")) &&
                (xa_air_v_op_arg1(nth(1, a1)) == 3) &&
                (xa_air_inst_op(i2).to_string() == "l.ge") &&
                (xa_list_len(a2) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, a2)), sym("var")) &&
                al_eq(xa_air_v_op_tag(nth(1, a2)), sym("imm-i")) &&
                (xa_air_v_op_arg1(nth(0, ta)) == cl)) {
                if ((xa_air_v_op_arg1(nth(0, a2)) == lfx) && (xa_air_v_op_arg1(nth(1, a2)) == 8) && (lv_u >= 1)) {
                    cons(lfx, (if (lv_u > 1) { lv } else { None }))
                } else if ((xa_air_v_op_arg1(nth(0, a2)) == lv) && (xa_air_v_op_arg1(nth(1, a2)) == 1) && (lv_u >= 2)) {
                    cons(lfx, (if (lv_u > 2) { lv } else { None }))
                } else {
                    None
                }
            } else {
                None
            }
        } } else { {
            let i1 = xa_air_v_inst_at(is, 1);
            let cl = xa_be_wasm_gd_dst(i1);
            let a1 = xa_air_inst_args(i1);
            if (al_truthy(&(cl)) &&
                (lv_u >= 1) &&
                (uc.get(cl) == 1) &&
                (xa_air_inst_op(i1).to_string() == "l.ge") &&
                (xa_list_len(a1) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, a1)), sym("var")) &&
                (xa_air_v_op_arg1(nth(0, a1)) == lv) &&
                al_eq(xa_air_v_op_tag(nth(1, a1)), sym("imm-i")) &&
                (xa_air_v_op_arg1(nth(1, a1)) == 1) &&
                (xa_air_v_op_arg1(nth(0, ta)) == cl)) {
                cons(None, (if (lv_u > 1) { lv } else { None }))
            } else {
                None
            }
        } }) });
        if (!lfx_res.is_none()) {
            let lfx = head(lfx_res);
            let live_lv = tail(lfx_res);
            let bt0 = bmap.get(nth(1, nth(1, ta)));
            if ((!bt0.is_none()) &&
                xa_air_blk_params(bt0).is_none() &&
                (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(bt0), "handler"))))) &&
                (xa_air_v_ninsts(xa_air_blk_insts(bt0)) == 4) &&
                (xa_air_term_op(xa_air_blk_term(bt0)).to_string() == "br")) {
                let tis = xa_air_blk_insts(bt0);
                let tta = xa_air_term_args(xa_air_blk_term(bt0));
                let t0 = xa_air_v_inst_at(tis, 0);
                let t1 = xa_air_v_inst_at(tis, 1);
                let t2 = xa_air_v_inst_at(tis, 2);
                let t3 = xa_air_v_inst_at(tis, 3);
                let tv = xa_be_wasm_gd_dst(t0);
                let tb = xa_be_wasm_gd_dst(t1);
                let ta_v = xa_be_wasm_gd_dst(t2);
                let ct0 = xa_be_wasm_gd_dst(t3);
                let cse_ct = (if al_truthy(&(ct0)) { (uc.get(ct0) == 4) } else { None });
                let lb1_ct = (if al_truthy(&(ct0)) { (uc.get(ct0) == 1) } else { None });
                let blo = if (al_truthy(&(tv)) &&
                        al_truthy(&(tb)) &&
                        al_truthy(&(ta_v)) &&
                        al_truthy(&(ct0)) &&
                        (uc.get(tv) == 4) &&
                        (uc.get(tb) == 4) &&
                        ((al_truthy(&(cse_ct)) && (uc.get(ta_v) == 2)) ||
                            (al_truthy(&(lb1_ct)) && ((uc.get(ta_v) == 3) || (uc.get(ta_v) == 4)))) &&
                        (xa_air_inst_op(t0).to_string() == "l.load") &&
                        (xa_air_v_op_arg1(nth(0, xa_air_inst_args(t0))) == "val") &&
                        al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(t0))), sym("var")) &&
                        (xa_air_v_op_arg1(nth(1, xa_air_inst_args(t0))) == v) &&
                        al_eq(xa_air_v_op_tag(nth(2, xa_air_inst_args(t0))), sym("imm-i")) &&
                        (xa_air_v_op_arg1(nth(2, xa_air_inst_args(t0))) == 11) &&
                        (xa_air_inst_op(t1).to_string() == "l.val.bits") &&
                        (xa_air_v_op_arg1(head(xa_air_inst_args(t1))) == tv) &&
                        (xa_air_inst_op(t2).to_string() == "l.and") &&
                        (xa_air_v_op_arg1(nth(0, xa_air_inst_args(t2))) == tb) &&
                        (xa_air_v_op_arg1(nth(1, xa_air_inst_args(t2))) == 7) &&
                        (xa_air_inst_op(t3).to_string() == "l.eq") &&
                        (xa_air_v_op_arg1(nth(0, xa_air_inst_args(t3))) == ta_v) &&
                        (xa_air_v_op_arg1(nth(1, xa_air_inst_args(t3))) == 0) &&
                        (xa_list_len(tta) == 3) &&
                        al_eq(xa_air_v_op_tag(nth(0, tta)), sym("var")) &&
                        (xa_air_v_op_arg1(nth(0, tta)) == ct0) &&
                        (nth(2, nth(1, tta))).is_none() &&
                        (nth(2, nth(2, tta))).is_none()) {
                    bmap.get(nth(1, nth(1, tta)))
                } else {
                    None
                };
                if ((!blo.is_none()) &&
                    xa_air_blk_params(blo).is_none() &&
                    (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blo), "handler"))))) &&
                    (xa_air_v_ninsts(xa_air_blk_insts(blo)) == 1) &&
                    (xa_air_term_op(xa_air_blk_term(blo)).to_string() == "br")) {
                    let lo0 = xa_air_v_inst_at(xa_air_blk_insts(blo), 0);
                    let clo = xa_be_wasm_gd_dst(lo0);
                    let lota = xa_air_term_args(xa_air_blk_term(blo));
                    let lo_w = xa_air_v_op_arg1(nth(1, xa_air_inst_args(lo0)));
                    let lo_fa = (if (xa_list_len(lota) == 3) { nth(2, nth(2, lota)) } else { None });
                    let bhi = if (al_truthy(&(clo)) &&
                            (uc.get(clo) == 1) &&
                            (xa_air_inst_op(lo0).to_string() == "l.ge") &&
                            (xa_air_v_op_arg1(nth(0, xa_air_inst_args(lo0))) == tb) &&
                            al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(lo0))), sym("imm-i")) &&
                            numberp(lo_w) &&
                            (!f64p(lo_w)) &&
                            (lo_w >= 0) &&
                            (lo_w <= 1152921504606846975) &&
                            ((lo_w & 7) == 0) &&
                            (xa_list_len(lota) == 3) &&
                            (xa_air_v_op_arg1(nth(0, lota)) == clo) &&
                            (nth(2, nth(1, lota))).is_none() &&
                            al_truthy(&(if al_truthy(&(cse_ct)) {
                                (
                                    (xa_list_len(lo_fa) == 1) &&
                                    (al_eq(xa_air_v_op_tag(head(lo_fa)), sym("var")) && (xa_air_v_op_arg1(head(lo_fa)) == ct0))
                                )
                            } else {
                                lo_fa.is_none()
                            }))) {
                        bmap.get(nth(1, nth(1, lota)))
                    } else {
                        None
                    };
                    if ((!bhi.is_none()) &&
                        xa_air_blk_params(bhi).is_none() &&
                        (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(bhi), "handler"))))) &&
                        (xa_air_v_ninsts(xa_air_blk_insts(bhi)) == 1) &&
                        (xa_air_term_op(xa_air_blk_term(bhi)).to_string() == "br")) {
                        let hi0 = xa_air_v_inst_at(xa_air_blk_insts(bhi), 0);
                        let chi = xa_be_wasm_gd_dst(hi0);
                        let hita = xa_air_term_args(xa_air_blk_term(bhi));
                        let hi_w = xa_air_v_op_arg1(nth(1, xa_air_inst_args(hi0)));
                        let hi_fa = (if (xa_list_len(hita) == 3) { nth(2, nth(2, hita)) } else { None });
                        let ok = (if (xa_list_len(hita) == 3) { nth(1, nth(1, hita)) } else { None });
                        let bj_nm = (if (xa_list_len(hita) == 3) { nth(1, nth(2, hita)) } else { None });
                        if (al_truthy(&(chi)) &&
                            (uc.get(chi) == 1) &&
                            (xa_air_inst_op(hi0).to_string() == "l.lt") &&
                            (xa_air_v_op_arg1(nth(0, xa_air_inst_args(hi0))) == tb) &&
                            al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(hi0))), sym("imm-i")) &&
                            numberp(hi_w) &&
                            (!f64p(hi_w)) &&
                            (hi_w >= lo_w) &&
                            (hi_w <= 1152921504606846975) &&
                            ((hi_w & 7) == 0) &&
                            (xa_list_len(hita) == 3) &&
                            (xa_air_v_op_arg1(nth(0, hita)) == chi) &&
                            (nth(2, nth(1, hita))).is_none() &&
                            (bj_nm == nth(1, nth(2, lota))) &&
                            al_truthy(&(if al_truthy(&(cse_ct)) {
                                (
                                    (xa_list_len(hi_fa) == 1) &&
                                    (al_eq(xa_air_v_op_tag(head(hi_fa)), sym("var")) && (xa_air_v_op_arg1(head(hi_fa)) == ct0))
                                )
                            } else {
                                hi_fa.is_none()
                            })) &&
                            al_truthy(&(xa_be_wasm_gd_adt_slow_ok_p(
                                bmap.get(nth(1, nth(2, tta))),
                                bmap.get(bj_nm),
                                bj_nm,
                                tv,
                                tb,
                                ta_v,
                                ct0,
                                lo_w,
                                hi_w,
                                ok,
                                err,
                                bmap,
                                uc
                            )))) {
                            vec![lfx, lo_w, hi_w, ok, live_lv]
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
}

/// Copy `insts[0..end-1]` into a reversed list `acc`.
pub fn xa_be_wasm_gd_prefix_rev(insts: Val, i: Val, end: Val, acc: Val) -> Val {
    if (i >= end) {
        acc
    } else {
        xa_be_wasm_gd_prefix_rev(insts, al_wrap((i + 1)), end, cons(xa_air_v_inst_at(insts, i), acc))
    }
}

/// Keep any of the last 3 tag-tail instructions (`bv`, `av`, `cv`) whose SSA def has external uses, preserving backward dependency closure.
pub fn xa_be_wasm_gd_keep_tail(insts: Val, ni: Val, bv: Val, av: Val, cv: Val, uc: Val, acc: Val) -> Val {
    let kcv = ({
        let c = uc.get(cv);
        if c.is_none() {
            0
        } else {
            c
        }
    } > 1);
    let kav = if al_truthy(&(kcv)) {
        kcv
    } else {
        ({
            let c = uc.get(av);
            if c.is_none() {
                0
            } else {
                c
            }
        } > 1)
    };
    let kbv = if al_truthy(&(kav)) {
        kav
    } else {
        ({
            let c = uc.get(bv);
            if c.is_none() {
                0
            } else {
                c
            }
        } > 1)
    };
    let a0 = (if al_truthy(&(kbv)) { cons(xa_air_v_inst_at(insts, al_wrap((ni - 3))), acc) } else { acc });
    let a1 = (if al_truthy(&(kav)) { cons(xa_air_v_inst_at(insts, al_wrap((ni - 2))), a0) } else { a0 });
    if al_truthy(&(kcv)) {
        cons(xa_air_v_inst_at(insts, al_wrap((ni - 1))), a1)
    } else {
        a1
    }
}

/// Match `k` consecutive `(l.store (type val) p (off) (var v_j))` starting at `insts[idx]` with offsets `off, off+8, ...`.
/// Returns `(cons vals-list t)` on match, else nil.
// local
fn xa_be_wasm_gd_match_vstores(insts: Val, idx: Val, k: Val, p: Val, off: Val, acc: Val) -> Val {
    if (k <= 0) {
        reverse(acc)
    } else {
        let ins = xa_air_v_inst_at(insts, idx);
        let args = xa_air_inst_args(ins);
        if ((xa_air_inst_op(ins).to_string() == "l.store") &&
            (xa_list_len(args) == 4) &&
            (xa_air_v_op_arg1(nth(0, args)) == "val") &&
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) &&
            (xa_air_v_op_arg1(nth(1, args)) == p) &&
            al_eq(xa_air_v_op_tag(nth(2, args)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(2, args)) == off) &&
            al_eq(xa_air_v_op_tag(nth(3, args)), sym("var"))) {
            xa_be_wasm_gd_match_vstores(insts, al_wrap((idx + 1)), al_wrap((k - 1)), p, al_wrap((off + 8)), cons(nth(3, args), acc))
        } else {
            None
        }
    }
}

/// Return runtime helper name for fixed-size plain vector allocation `k` (`1..8`).
// local
fn xa_be_wasm_gd_vec_rt_name(k: Val) -> Val {
    if (k == 1) {
        "rt_alloc_vec1_wasm"
    } else if (k == 2) {
        "rt_alloc_vec2_wasm"
    } else if (k == 3) {
        "rt_alloc_vec3_wasm"
    } else if (k == 4) {
        "rt_alloc_vec4_wasm"
    } else if (k == 5) {
        "rt_alloc_vec5_wasm"
    } else if (k == 6) {
        "rt_alloc_vec6_wasm"
    } else if (k == 7) {
        "rt_alloc_vec7_wasm"
    } else {
        "rt_alloc_vec8_wasm"
    }
}

/// Outline inline `cons` and 1..8-slot `vec` allocations in `insts[i..n-1]` into `rt_b_cons` / `rt_alloc_vec{1..8}_wasm`.
// local
fn xa_be_wasm_gd_alloc_insts(insts: Val, i: Val, n: Val, uc: Val, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let i0 = xa_air_v_inst_at(insts, i);
        let op0 = xa_air_inst_op(i0).to_string();
        let p = (if (op0 == "l.alloc") { xa_be_wasm_gd_dst(i0) } else { None });
        let a0 = (if p.is_none() { None } else { xa_air_inst_args(i0) });
        let sz = if ((xa_list_len(a0) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, a0)), sym("imm-i")) &&
                al_eq(xa_air_v_op_tag(nth(1, a0)), sym("imm-i"))) {
            xa_air_v_op_arg1(nth(0, a0))
        } else {
            -1
        };
        let hdr = (if (sz >= 0) { xa_air_v_op_arg1(nth(1, a0)) } else { -1 });
        if ((sz == 24) && (hdr == 6152) && (al_wrap((i + 4)) <= n) && (uc.get(p) == 3)) {
            let vs = xa_be_wasm_gd_match_vstores(insts, al_wrap((i + 1)), 2, p, 8, None);
            let it = xa_air_v_inst_at(insts, al_wrap((i + 3)));
            let ta = xa_air_inst_args(it);
            if ((!vs.is_none()) &&
                (xa_air_inst_op(it).to_string() == "l.tag") &&
                (xa_list_len(ta) == 2) &&
                (xa_air_v_op_arg1(nth(0, ta)) == p) &&
                (xa_air_v_op_arg1(nth(1, ta)) == 1)) {
                xa_be_wasm_gd_alloc_insts(insts, al_wrap((i + 4)), n, uc, cons(
                    xa_air_mk_inst(
                        xa_air_inst_dsts(it),
                        "call.rt",
                        cons(vec![sym("imm-sym"), "rt_b_cons"], vs),
                        xa_air_inst_facts(it),
                        xa_air_inst_src(it),
                        xa_air_inst_attrs(it)
                    ),
                    acc
                ))
            } else {
                xa_be_wasm_gd_alloc_insts(insts, al_wrap((i + 1)), n, uc, cons(i0, acc))
            }
        } else if ((sz >= 24) && (sz <= 80) && ((sz & 7) == 0) && (hdr == (al_wrap((sz << 8)) | 104))) {
            let k = (al_wrap((sz - 16)) >> 3);
            let end = al_wrap((i + al_wrap((k + 3))));
            if ((end <= n) && (uc.get(p) == al_wrap((k + 2)))) {
                let i1 = xa_air_v_inst_at(insts, al_wrap((i + 1)));
                let a1 = xa_air_inst_args(i1);
                let vs = if ((xa_air_inst_op(i1).to_string() == "l.store") &&
                        (xa_list_len(a1) == 4) &&
                        (xa_air_v_op_arg1(nth(0, a1)) == "i64") &&
                        (xa_air_v_op_arg1(nth(1, a1)) == p) &&
                        (xa_air_v_op_arg1(nth(2, a1)) == 8) &&
                        al_eq(xa_air_v_op_tag(nth(3, a1)), sym("imm-i")) &&
                        (xa_air_v_op_arg1(nth(3, a1)) == k)) {
                    xa_be_wasm_gd_match_vstores(insts, al_wrap((i + 2)), k, p, 16, None)
                } else {
                    None
                };
                let it = xa_air_v_inst_at(insts, al_wrap((end - 1)));
                let ta = xa_air_inst_args(it);
                if ((!vs.is_none()) &&
                    (xa_air_inst_op(it).to_string() == "l.tag") &&
                    (xa_list_len(ta) == 2) &&
                    (xa_air_v_op_arg1(nth(0, ta)) == p) &&
                    (xa_air_v_op_arg1(nth(1, ta)) == 5)) {
                    xa_be_wasm_gd_alloc_insts(insts, end, n, uc, cons(
                        xa_air_mk_inst(
                            xa_air_inst_dsts(it),
                            "call.rt",
                            cons(vec![sym("imm-sym"), xa_be_wasm_gd_vec_rt_name(k)], vs),
                            xa_air_inst_facts(it),
                            xa_air_inst_src(it),
                            xa_air_inst_attrs(it)
                        ),
                        acc
                    ))
                } else {
                    xa_be_wasm_gd_alloc_insts(insts, al_wrap((i + 1)), n, uc, cons(i0, acc))
                }
            } else {
                xa_be_wasm_gd_alloc_insts(insts, al_wrap((i + 1)), n, uc, cons(i0, acc))
            }
        } else {
            xa_be_wasm_gd_alloc_insts(insts, al_wrap((i + 1)), n, uc, cons(i0, acc))
        }
    }
}

/// First `<pfx><n>` (n >= nid) that no valtbl entry or SSA use already names (user params keep source names), as `(name . n+1)`.
pub fn xa_be_wasm_gd_fresh(pfx: Val, vt: Val, uc: Val, nid: Val) -> Val {
    let nm = concat(pfx, nid.to_string());
    if ((!vt.get(nm).is_none()) || (!uc.get(nm).is_none())) {
        xa_be_wasm_gd_fresh(pfx, vt, uc, al_wrap((nid + 1)))
    } else {
        cons(nm, al_wrap((nid + 1)))
    }
}

/// Outline struct, ADT, scalar tag guards, and inline cons/vec1..8 allocations across `blks[bi..nb-1]`.
// local
fn xa_be_wasm_gd_outline_blks(blks: Val, bi: Val, nb: Val, bmap: Val, uc: Val, dm: Val, vt: Val, nid: Val, acc: Val) -> Val {
    if (bi >= nb) {
        vec![xa_air_list_to_vec(reverse(acc)), vt, nid]
    } else {
        let b = xa_air_v_blk_at(blks, bi);
        let bn = xa_air_blk_name(b);
        let insts0 = xa_air_blk_insts(b);
        let insts = xa_be_wasm_gd_alloc_insts(insts0, 0, xa_air_v_ninsts(insts0), uc, None);
        let ni = xa_air_v_ninsts(insts);
        let tm = xa_air_blk_term(b);
        let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
        let ta = (if tm.is_none() { None } else { xa_air_term_args(tm) });
        let tsrc = (if tm.is_none() { None } else { xa_air_term_src(tm) });
        let tt = if ((top == "br") &&
                (xa_list_len(ta) == 3) &&
                (nth(2, nth(1, ta))).is_none() &&
                (nth(2, nth(2, ta))).is_none()) {
            xa_be_wasm_gd_tag_tail(insts, ni)
        } else {
            None
        };
        if ((top == "br") && (xa_list_len(ta) == 3) && (nth(1, ta) == nth(2, ta))) {
            xa_be_wasm_gd_outline_blks(blks, al_wrap((bi + 1)), nb, bmap, uc, dm, vt, nid, cons(
                xa_air_mk_blk(
                    xa_air_blk_id(b),
                    bn,
                    xa_air_blk_params(b),
                    insts,
                    xa_air_mk_term("jump", vec![nth(1, ta)], tsrc, xa_air_term_attrs(tm)),
                    xa_air_blk_attrs(b)
                ),
                acc
            ))
        } else if ((!tt.is_none()) &&
            al_eq(xa_air_v_op_tag(nth(0, ta)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, ta)) == nth(3, tt))) {
            let v = nth(0, tt);
            let bv = nth(1, tt);
            let av = nth(2, tt);
            let cv = nth(3, tt);
            let k = nth(4, tt);
            let ok = nth(1, nth(1, ta));
            let err = nth(1, nth(2, ta));
            let eb = bmap.get(err);
            let estr = xa_be_wasm_gd_err_str(eb);
            let rtype_p = (if (!estr.is_none()) { xa_be_wasm_gd_is_rtype_err_p(estr, dm) } else { None });
            let sub_len = if ((k == 5) && al_truthy(&(rtype_p))) {
                xa_be_wasm_gd_match_sub104(bmap.get(ok), v, err, bmap, uc)
            } else {
                None
            };
            let st_m = if sub_len.is_none() {
                None
            } else {
                xa_be_wasm_gd_match_struct(bmap.get(sub_len), v, err, bmap, uc)
            };
            let adt_m = if (sub_len.is_none() || (!st_m.is_none())) {
                None
            } else {
                xa_be_wasm_gd_match_adt(bmap.get(sub_len), v, err, bmap, uc)
            };
            let etrap = if ((!eb.is_none()) &&
                    xa_air_blk_params(eb).is_none() &&
                    (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(eb), "handler"))))) &&
                    (xa_air_v_ninsts(xa_air_blk_insts(eb)) == 0) &&
                    (!xa_air_blk_term(eb).is_none()) &&
                    (xa_air_term_op(xa_air_blk_term(eb)).to_string() == "trap")) {
                xa_air_term_args(xa_air_blk_term(eb))
            } else {
                None
            };
            let ekind = (if pairp(etrap) { xa_air_v_op_arg1(head(etrap)).to_string() } else { "" });
            if (!st_m.is_none()) {
                let fr = xa_be_wasm_gd_fresh("__wgd_", vt, uc, nid);
                let svar = head(fr);
                let p0 = xa_be_wasm_gd_keep_tail(insts, ni, bv, av, cv, uc, xa_be_wasm_gd_prefix_rev(insts, 0, al_wrap((ni - 3)), None));
                let p1 = cons(
                    xa_air_mk_inst(
                        None,
                        "call.rt",
                        vec![
                            vec![sym("imm-sym"), "rt_wasm_chk_struct"],
                            vec![sym("var"), v],
                            vec![sym("imm-i"), nth(0, st_m)],
                            vec![sym("var"), svar]
                        ],
                        None,
                        tsrc,
                        None
                    ),
                    cons(
                        xa_air_mk_inst(
                            vec![vec![svar, "val"]],
                            "h.const",
                            vec![vec![sym("imm-sym"), nth(1, st_m)]],
                            None,
                            tsrc,
                            None
                        ),
                        p0
                    )
                );
                xa_be_wasm_gd_outline_blks(blks, al_wrap((bi + 1)), nb, bmap, uc, dm, map_put(vt, svar, vec![svar, "val", None]), tail(fr), cons(
                    xa_air_mk_blk(
                        xa_air_blk_id(b),
                        bn,
                        xa_air_blk_params(b),
                        xa_air_list_to_vec(reverse(p1)),
                        xa_air_mk_term("jump", vec![vec![sym("blk-ref"), nth(2, st_m), None]], tsrc, None),
                        xa_air_blk_attrs(b)
                    ),
                    acc
                ))
            } else if (!adt_m.is_none()) {
                let lfx0 = nth(0, adt_m);
                let live_lv = nth(4, adt_m);
                let fr = (if lfx0.is_none() { xa_be_wasm_gd_fresh("__wgd_", vt, uc, nid) } else { cons(lfx0, nid) });
                let dvar = head(fr);
                let vt1 = (if lfx0.is_none() { map_put(vt, dvar, vec![dvar, "i64", None]) } else { vt });
                let nid1 = tail(fr);
                let p0 = xa_be_wasm_gd_keep_tail(insts, ni, bv, av, cv, uc, xa_be_wasm_gd_prefix_rev(insts, 0, al_wrap((ni - 3)), None));
                let p1 = cons(
                    xa_air_mk_inst(
                        vec![vec![dvar, "i64"]],
                        "call.rt",
                        vec![
                            vec![sym("imm-sym"), "rt_wasm_chk_adt"],
                            vec![sym("var"), v],
                            vec![sym("imm-i"), nth(1, adt_m)],
                            vec![sym("imm-i"), nth(2, adt_m)]
                        ],
                        None,
                        tsrc,
                        None
                    ),
                    p0
                );
                let p2 = if live_lv.is_none() {
                    p1
                } else {
                    cons(
                        xa_air_mk_inst(
                            vec![vec![live_lv, "i64"]],
                            "l.load",
                            vec![vec![sym("imm-type"), "i64"], vec![sym("var"), v], vec![sym("imm-i"), 3]],
                            None,
                            tsrc,
                            None
                        ),
                        p1
                    )
                };
                xa_be_wasm_gd_outline_blks(blks, al_wrap((bi + 1)), nb, bmap, uc, dm, vt1, nid1, cons(
                    xa_air_mk_blk(
                        xa_air_blk_id(b),
                        bn,
                        xa_air_blk_params(b),
                        xa_air_list_to_vec(reverse(p2)),
                        xa_air_mk_term("jump", vec![vec![sym("blk-ref"), nth(3, adt_m), None]], tsrc, None),
                        xa_air_blk_attrs(b)
                    ),
                    acc
                ))
            } else if (((k == 2) && (ekind == "type") && (xa_list_len(etrap) == 1)) ||
                ((k == 1) && (ekind == "pair") && (xa_list_len(etrap) == 1)) ||
                ((k == 0) && (ekind == "int") && (xa_list_len(etrap) == 1)) ||
                ((k == 0) &&
                    (ekind == "i64") &&
                    (xa_list_len(etrap) == 2) &&
                    al_eq(xa_air_v_op_tag(nth(1, etrap)), sym("var")) &&
                    (xa_air_v_op_arg1(nth(1, etrap)) == v))) {
                let rnm = (if (k == 2) { "rt_wasm_chk_tag2" } else { (if (k == 1) { "rt_wasm_chk_pair" } else { (if (ekind == "i64") { "rt_wasm_chk_i64" } else { "rt_wasm_chk_int" }) }) });
                let p0 = xa_be_wasm_gd_keep_tail(insts, ni, bv, av, cv, uc, xa_be_wasm_gd_prefix_rev(insts, 0, al_wrap((ni - 3)), None));
                let p1 = cons(
                    xa_air_mk_inst(
                        None,
                        "call.rt",
                        vec![vec![sym("imm-sym"), rnm], vec![sym("var"), v]],
                        None,
                        tsrc,
                        None
                    ),
                    p0
                );
                xa_be_wasm_gd_outline_blks(blks, al_wrap((bi + 1)), nb, bmap, uc, dm, vt, nid, cons(
                    xa_air_mk_blk(
                        xa_air_blk_id(b),
                        bn,
                        xa_air_blk_params(b),
                        xa_air_list_to_vec(reverse(p1)),
                        xa_air_mk_term("jump", vec![vec![sym("blk-ref"), ok, None]], tsrc, None),
                        xa_air_blk_attrs(b)
                    ),
                    acc
                ))
            } else if ((k == 5) &&
                (ekind == "type") &&
                (xa_list_len(etrap) == 1) &&
                (!((xa_be_wasm_gd_match_chk_sub(bmap.get(ok), v, err, uc)).is_none()))) {
                let sm = xa_be_wasm_gd_match_chk_sub(bmap.get(ok), v, err, uc);
                let p0 = xa_be_wasm_gd_keep_tail(insts, ni, bv, av, cv, uc, xa_be_wasm_gd_prefix_rev(insts, 0, al_wrap((ni - 3)), None));
                let p1 = cons(
                    xa_air_mk_inst(
                        None,
                        "call.rt",
                        vec![vec![sym("imm-sym"), "rt_wasm_chk_sub"], vec![sym("var"), v], vec![sym("imm-i"), head(sm)]],
                        None,
                        tsrc,
                        None
                    ),
                    p0
                );
                xa_be_wasm_gd_outline_blks(blks, al_wrap((bi + 1)), nb, bmap, uc, dm, vt, nid, cons(
                    xa_air_mk_blk(
                        xa_air_blk_id(b),
                        bn,
                        xa_air_blk_params(b),
                        xa_air_list_to_vec(reverse(p1)),
                        xa_air_mk_term("jump", vec![vec![sym("blk-ref"), tail(sm), None]], tsrc, None),
                        xa_air_blk_attrs(b)
                    ),
                    acc
                ))
            } else if ((!estr.is_none()) && (!(k == 5))) {
                let fr = xa_be_wasm_gd_fresh("__wgd_", vt, uc, nid);
                let mvar = head(fr);
                let p0 = xa_be_wasm_gd_keep_tail(insts, ni, bv, av, cv, uc, xa_be_wasm_gd_prefix_rev(insts, 0, al_wrap((ni - 3)), None));
                let p1 = cons(
                    xa_air_mk_inst(
                        None,
                        "call.rt",
                        vec![
                            vec![sym("imm-sym"), "rt_wasm_chk_tag_msg"],
                            vec![sym("var"), v],
                            vec![sym("imm-i"), k],
                            vec![sym("var"), mvar]
                        ],
                        None,
                        tsrc,
                        None
                    ),
                    cons(
                        xa_air_mk_inst(
                            vec![vec![mvar, "val"]],
                            "h.const",
                            vec![vec![sym("imm-data"), estr]],
                            None,
                            tsrc,
                            None
                        ),
                        p0
                    )
                );
                xa_be_wasm_gd_outline_blks(blks, al_wrap((bi + 1)), nb, bmap, uc, dm, map_put(vt, mvar, vec![mvar, "val", None]), tail(fr), cons(
                    xa_air_mk_blk(
                        xa_air_blk_id(b),
                        bn,
                        xa_air_blk_params(b),
                        xa_air_list_to_vec(reverse(p1)),
                        xa_air_mk_term("jump", vec![vec![sym("blk-ref"), ok, None]], tsrc, None),
                        xa_air_blk_attrs(b)
                    ),
                    acc
                ))
            } else {
                xa_be_wasm_gd_outline_blks(blks, al_wrap((bi + 1)), nb, bmap, uc, dm, vt, nid, cons(xa_air_mk_blk(xa_air_blk_id(b), bn, xa_air_blk_params(b), insts, tm, xa_air_blk_attrs(b)), acc))
            }
        } else {
            let mg = xa_be_wasm_gd_match_map_raw(insts, ni, tm, bmap, uc, blks, nb);
            if (!mg.is_none()) {
                let p0 = xa_be_wasm_gd_prefix_rev(insts, 0, al_wrap((ni - 3)), None);
                let p1 = cons(nth(0, mg), p0);
                xa_be_wasm_gd_outline_blks(blks, al_wrap((bi + 1)), nb, bmap, uc, dm, vt, nid, cons(
                    xa_air_mk_blk(
                        xa_air_blk_id(b),
                        bn,
                        xa_air_blk_params(b),
                        xa_air_list_to_vec(reverse(p1)),
                        xa_air_mk_term(
                            "jump",
                            vec![vec![sym("blk-ref"), nth(1, mg), vec![vec![sym("var"), nth(2, mg)]]]],
                            tsrc,
                            None
                        ),
                        xa_air_blk_attrs(b)
                    ),
                    acc
                ))
            } else {
                xa_be_wasm_gd_outline_blks(blks, al_wrap((bi + 1)), nb, bmap, uc, dm, vt, nid, cons(xa_air_mk_blk(xa_air_blk_id(b), bn, xa_air_blk_params(b), insts, tm, xa_air_blk_attrs(b)), acc))
            }
        }
    }
}

/// Match `tag == 5` subtype guard `b_sub` (`[h.refine v] + l.load -5 + l.and 248 + l.eq sub -> br ok err`); return `(cons sub ok)` or nil.
// local
fn xa_be_wasm_gd_match_chk_sub(b_sub: Val, v: Val, err: Val, uc: Val) -> Val {
    let ni = if (b_sub.is_none() ||
            pairp(xa_air_blk_params(b_sub)) ||
            al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(b_sub), "handler")))) {
        -1
    } else {
        xa_air_v_ninsts(xa_air_blk_insts(b_sub))
    };
    if ((!(ni == 3)) && (!(ni == 4))) {
        None
    } else {
        let is = xa_air_blk_insts(b_sub);
        let tm = xa_air_blk_term(b_sub);
        let o = al_wrap((ni - 3));
        let rf = (if (ni == 4) { xa_air_v_inst_at(is, 0) } else { None });
        let rfd = (if rf.is_none() { v } else { xa_be_wasm_gd_dst(rf) });
        let rf_ok = if rf.is_none() {
            true
        } else {
            if al_truthy(&(rfd)) {
                (
                    (uc.get(rfd) == 1) &&
                    (
                        (xa_air_inst_op(rf).to_string() == "h.refine") &&
                        (
                            pairp(xa_air_inst_args(rf)) &&
                            (
                                al_eq(xa_air_v_op_tag(head(xa_air_inst_args(rf))), sym("var")) &&
                                (xa_air_v_op_arg1(head(xa_air_inst_args(rf))) == v)
                            )
                        )
                    )
                )
            } else {
                None
            }
        };
        let i0 = xa_air_v_inst_at(is, o);
        let i1 = xa_air_v_inst_at(is, al_wrap((o + 1)));
        let i2 = xa_air_v_inst_at(is, al_wrap((o + 2)));
        let hv = xa_be_wasm_gd_dst(i0);
        let sv = xa_be_wasm_gd_dst(i1);
        let c1 = xa_be_wasm_gd_dst(i2);
        let a0 = xa_air_inst_args(i0);
        let a1 = xa_air_inst_args(i1);
        let a2 = xa_air_inst_args(i2);
        let ta = if ((!tm.is_none()) && (xa_air_term_op(tm).to_string() == "br")) {
            xa_air_term_args(tm)
        } else {
            None
        };
        if (al_truthy(&(rf_ok)) &&
            al_truthy(&(hv)) &&
            al_truthy(&(sv)) &&
            al_truthy(&(c1)) &&
            (uc.get(hv) == 1) &&
            (uc.get(sv) == 1) &&
            (uc.get(c1) == 1) &&
            (xa_air_inst_op(i0).to_string() == "l.load") &&
            (xa_list_len(a0) == 3) &&
            (xa_air_v_op_arg1(nth(0, a0)) == "i64") &&
            al_eq(xa_air_v_op_tag(nth(1, a0)), sym("var")) &&
            (xa_air_v_op_arg1(nth(1, a0)) == rfd) &&
            al_eq(xa_air_v_op_tag(nth(2, a0)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(2, a0)) == -5) &&
            (xa_air_inst_op(i1).to_string() == "l.and") &&
            (xa_list_len(a1) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, a1)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, a1)) == hv) &&
            al_eq(xa_air_v_op_tag(nth(1, a1)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, a1)) == 248) &&
            (xa_air_inst_op(i2).to_string() == "l.eq") &&
            (xa_list_len(a2) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, a2)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, a2)) == sv) &&
            al_eq(xa_air_v_op_tag(nth(1, a2)), sym("imm-i")) &&
            (xa_list_len(ta) == 3) &&
            al_eq(xa_air_v_op_tag(nth(0, ta)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, ta)) == c1) &&
            (nth(2, nth(1, ta))).is_none() &&
            (nth(1, nth(2, ta)) == err) &&
            (nth(2, nth(2, ta))).is_none()) {
            cons(xa_air_v_op_arg1(nth(1, a2)), nth(1, nth(1, ta)))
        } else {
            None
        }
    }
}

/// Encode `(tag, payload)` as length-prefixed `<tag>:<byte-len>:<payload>;` so distinct operand tuples never collide.
// local
fn xa_be_wasm_gd_lp_field(tag: Val, payload: Val) -> Val {
    let s = payload.to_string();
    concat(tag, concat(":", concat(s.len().to_string(), concat(":", concat(s, ";")))))
}

/// Return injective length-prefixed key for a non-float `h.const` operand, or nil if unsupported.
// local
fn xa_be_wasm_gd_const_op_key(op: Val) -> Val {
    let tg = xa_air_v_op_tag(op);
    if al_eq(tg, sym("imm-i")) {
        xa_be_wasm_gd_lp_field("i", xa_air_v_op_arg1(op))
    } else if al_eq(tg, sym("imm-data")) {
        xa_be_wasm_gd_lp_field("d", xa_air_v_op_arg1(op))
    } else if al_eq(tg, sym("imm-sym")) {
        xa_be_wasm_gd_lp_field("s", xa_air_v_op_arg1(op))
    } else if al_eq(tg, sym("imm-nil")) {
        "nil:0:;"
    } else if al_eq(tg, sym("imm-t")) {
        "t:0:;"
    } else {
        None
    }
}

/// Collect `h.const` keys across `insts[i..end-1]` into map `cm`; return `cm` or nil if any inst is non-const.
// local
fn xa_be_wasm_gd_collect_hconsts(insts: Val, i: Val, end: Val, cm: Val) -> Val {
    if (i >= end) {
        cm
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let dn = xa_be_wasm_gd_dst(ins);
        let a = xa_air_inst_args(ins);
        let k = if (al_truthy(&(dn)) && (xa_air_inst_op(ins).to_string() == "h.const") && (xa_list_len(a) == 1)) {
            xa_be_wasm_gd_const_op_key(head(a))
        } else {
            None
        };
        if k.is_none() {
            None
        } else {
            xa_be_wasm_gd_collect_hconsts(insts, al_wrap((i + 1)), end, map_put(cm, dn, k))
        }
    }
}

/// Concatenate length-prefixed const-map keys for every `(var d)` operand in `ops`, or return nil if any operand is non-const.
// local
fn xa_be_wasm_gd_join_const_args(ops: Val, cm: Val, acc: Val) -> Val {
    if ops.is_none() {
        acc
    } else {
        let op = head(ops);
        let k = (if al_eq(xa_air_v_op_tag(op), sym("var")) { cm.get(xa_air_v_op_arg1(op)) } else { None });
        if k.is_none() {
            None
        } else {
            xa_be_wasm_gd_join_const_args(tail(ops), cm, concat(acc, k))
        }
    }
}

/// Return injective canonical key for a 0-param pure-constant `(ret (var rv))` block (direct const or `rt_b_cons`/`rt_alloc_vec*`), else nil.
// local
fn xa_be_wasm_gd_const_ret_key(b: Val) -> Val {
    let tm = xa_air_blk_term(b);
    let is = xa_air_blk_insts(b);
    let ni = xa_air_v_ninsts(is);
    let ta = if ((!tm.is_none()) && (xa_air_term_op(tm).to_string() == "ret")) {
        xa_air_term_args(tm)
    } else {
        None
    };
    let rv = if ((xa_list_len(ta) == 1) && al_eq(xa_air_v_op_tag(head(ta)), sym("var"))) {
        xa_air_v_op_arg1(head(ta))
    } else {
        None
    };
    if (rv.is_none() || (ni <= 0) || (ni > 9)) {
        None
    } else if (ni == 1) {
        let cm = xa_be_wasm_gd_collect_hconsts(is, 0, 1, HashMap::new());
        if ((!cm.is_none()) && (!cm.get(rv).is_none())) {
            concat("cret:", cm.get(rv))
        } else {
            None
        }
    } else {
        let cm = xa_be_wasm_gd_collect_hconsts(is, 0, al_wrap((ni - 1)), HashMap::new());
        let last = (if cm.is_none() { None } else { xa_air_v_inst_at(is, al_wrap((ni - 1))) });
        let la = (if last.is_none() { None } else { xa_air_inst_args(last) });
        let rnm = if ((!last.is_none()) &&
                (xa_be_wasm_gd_dst(last) == rv) &&
                (xa_air_inst_op(last).to_string() == "call.rt") &&
                pairp(la) &&
                al_eq(xa_air_v_op_tag(head(la)), sym("imm-sym"))) {
            xa_air_v_op_arg1(head(la)).to_string()
        } else {
            None
        };
        if (rnm.is_none() ||
            ((!(rnm == "rt_b_cons")) && (!(al_truthy(&(string_eq_at(rnm, 0, "rt_alloc_vec"))))))) {
            None
        } else {
            let ak = xa_be_wasm_gd_join_const_args(tail(la), cm, "");
            if ak.is_none() {
                None
            } else {
                concat(xa_be_wasm_gd_lp_field("calret", rnm), ak)
            }
        }
    }
}

/// Return canonical signature key for a 0-param cold trap or pure-constant return block `b`, or nil if not deduplicable.
/// Skips constant-return merging when `dbg-p` (`-g`) is enabled so DWARF line attribution is never shifted.
// local
fn xa_be_wasm_gd_trap_key(b: Val, dbg_p: Val) -> Val {
    if (pairp(xa_air_blk_params(b)) ||
        al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(b), "handler")))) {
        None
    } else {
        let es = xa_be_wasm_gd_err_str(b);
        if (!es.is_none()) {
            xa_be_wasm_gd_lp_field("ustr", es)
        } else {
            let tm = xa_air_blk_term(b);
            if ((xa_air_v_ninsts(xa_air_blk_insts(b)) == 0) &&
                (!tm.is_none()) &&
                (xa_air_term_op(tm).to_string() == "trap") &&
                (xa_list_len(xa_air_term_args(tm)) == 1)) {
                xa_be_wasm_gd_lp_field("trap", xa_air_v_op_arg1(head(xa_air_term_args(tm))))
            } else if al_truthy(&(dbg_p)) {
                None
            } else {
                xa_be_wasm_gd_const_ret_key(b)
            }
        }
    }
}

/// Build redirect map `redir` scanning from `bi` down to 0 so the canonical trap block is always the highest-index copy.
// local
fn xa_be_wasm_gd_trap_redir(blks: Val, bi: Val, entry: Val, dbg_p: Val, seen: Val, redir: Val) -> Val {
    if (bi < 0) {
        redir
    } else {
        let b = xa_air_v_blk_at(blks, bi);
        let bn = xa_air_blk_name(b);
        let k = (if (bn == entry) { None } else { xa_be_wasm_gd_trap_key(b, dbg_p) });
        if k.is_none() {
            xa_be_wasm_gd_trap_redir(blks, al_wrap((bi - 1)), entry, dbg_p, seen, redir)
        } else {
            let c = seen.get(k);
            if c.is_none() {
                xa_be_wasm_gd_trap_redir(blks, al_wrap((bi - 1)), entry, dbg_p, map_put(seen, k, bn), redir)
            } else {
                xa_be_wasm_gd_trap_redir(blks, al_wrap((bi - 1)), entry, dbg_p, seen, map_put(redir, bn, c))
            }
        }
    }
}

/// Rewrite `(blk-ref tgt args)` targets in operand list `ops` using redirect map `redir`.
// local
fn xa_be_wasm_gd_rew_ops(ops: Val, redir: Val, acc: Val) -> Val {
    if ops.is_none() {
        reverse(acc)
    } else {
        let x = head(ops);
        xa_be_wasm_gd_rew_ops(tail(ops), redir, cons(
            if (pairp(x) && al_eq(head(x), sym("blk-ref"))) {
                {
                    let r = redir.get(nth(1, x));
                    if r.is_none() {
                        x
                    } else {
                        vec![sym("blk-ref"), r, nth(2, x)]
                    }
                }
            } else {
                x
            },
            acc
        ))
    }
}

/// Apply trap-block redirect map `redir` to terminators of `blks[bi..nb-1]`.
// local
fn xa_be_wasm_gd_apply_redir(blks: Val, bi: Val, nb: Val, redir: Val, acc: Val) -> Val {
    if (bi >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let b = xa_air_v_blk_at(blks, bi);
        let tm = xa_air_blk_term(b);
        xa_be_wasm_gd_apply_redir(blks, al_wrap((bi + 1)), nb, redir, cons(
            if tm.is_none() {
                b
            } else {
                xa_air_mk_blk(
                    xa_air_blk_id(b),
                    xa_air_blk_name(b),
                    xa_air_blk_params(b),
                    xa_air_blk_insts(b),
                    xa_air_mk_term(
                        xa_air_term_op(tm),
                        xa_be_wasm_gd_rew_ops(xa_air_term_args(tm), redir, None),
                        xa_air_term_src(tm),
                        xa_air_term_attrs(tm)
                    ),
                    xa_air_blk_attrs(b)
                )
            },
            acc
        ))
    }
}

/// Count incoming terminator edges across `blks[i..nb-1]` targeting block name `tgt` (capped at 2).
// local
fn xa_be_wasm_gd_pred_of_ops(args: Val, tgt: Val, c: i64) -> Val {
    if ((!pairp(args)) || (c >= 2)) {
        c
    } else if (pairp(head(args)) && al_eq(head(head(args)), sym("blk-ref")) && (nth(1, head(args)) == tgt)) {
        xa_be_wasm_gd_pred_of_ops(tail(args), tgt, al_wrap((c + 1)))
    } else if (pairp(head(args)) &&
        al_eq(head(head(args)), sym("sw-arm")) &&
        pairp(nth(2, head(args))) &&
        (nth(1, nth(2, head(args))) == tgt)) {
        xa_be_wasm_gd_pred_of_ops(tail(args), tgt, al_wrap((c + 1)))
    } else {
        xa_be_wasm_gd_pred_of_ops(tail(args), tgt, c)
    }
}

/// Count incoming edges to block name `tgt` across `blks[i..nb-1]` (capped at 2).
// local
fn xa_be_wasm_gd_pred_of(blks: Val, i: i64, nb: i64, tgt: Val, c: i64) -> Val {
    if ((i >= nb) || (c >= 2)) {
        c
    } else {
        let tm = xa_air_blk_term(xa_air_v_blk_at(blks, i));
        let c1 = (if tm.is_none() { c } else { xa_be_wasm_gd_pred_of_ops(xa_air_term_args(tm), tgt, c) });
        xa_be_wasm_gd_pred_of(blks, al_wrap((i + 1)), nb, tgt, c1)
    }
}

/// Collapse empty-root diamond around `rt_b_map_get_raw` / `rt_b_map_has_raw` (which already return `nil` on empty root),
/// strictly requiring both arms to have a single incoming edge so hoisting never creates duplicate SSA defs.
/// Returns `(list call-inst join-blk res-var)` or nil.
// local
fn xa_be_wasm_gd_match_map_raw(insts: Val, ni: Val, tm: Val, bmap: Val, uc: Val, blks: Val, nb: Val) -> Val {
    if ((ni < 3) || tm.is_none() || (!(xa_air_term_op(tm).to_string() == "br"))) {
        None
    } else {
        let ta = xa_air_term_args(tm);
        let i0 = xa_air_v_inst_at(insts, al_wrap((ni - 3)));
        let i1 = xa_air_v_inst_at(insts, al_wrap((ni - 2)));
        let i2 = xa_air_v_inst_at(insts, al_wrap((ni - 1)));
        let r0 = xa_be_wasm_gd_dst(i0);
        let r1 = xa_be_wasm_gd_dst(i1);
        let r2 = xa_be_wasm_gd_dst(i2);
        let a0 = xa_air_inst_args(i0);
        let a1 = xa_air_inst_args(i1);
        let a2 = xa_air_inst_args(i2);
        if (al_truthy(&(r0)) &&
            al_truthy(&(r1)) &&
            al_truthy(&(r2)) &&
            (xa_list_len(ta) == 3) &&
            al_eq(xa_air_v_op_tag(nth(0, ta)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, ta)) == r2) &&
            (nth(2, nth(1, ta))).is_none() &&
            (nth(2, nth(2, ta))).is_none() &&
            (uc.get(r0) == 1) &&
            (uc.get(r1) == 1) &&
            (uc.get(r2) == 1) &&
            (xa_air_inst_op(i0).to_string() == "l.load") &&
            (xa_list_len(a0) == 3) &&
            (xa_air_v_op_arg1(nth(0, a0)) == "val") &&
            (xa_air_v_op_arg1(nth(2, a0)) == 11) &&
            (xa_air_inst_op(i1).to_string() == "l.val.bits") &&
            (xa_list_len(a1) == 1) &&
            al_eq(xa_air_v_op_tag(nth(0, a1)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, a1)) == r0) &&
            (xa_air_inst_op(i2).to_string() == "l.eq") &&
            (xa_list_len(a2) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, a2)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, a2)) == r1) &&
            al_eq(xa_air_v_op_tag(nth(1, a2)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, a2)) == 7)) {
            let eb_nm = nth(1, nth(1, ta));
            let sb_nm = nth(1, nth(2, ta));
            let eb = bmap.get(eb_nm);
            let sb = bmap.get(sb_nm);
            if ((!eb.is_none()) &&
                (!sb.is_none()) &&
                (!(eb_nm == sb_nm)) &&
                (xa_be_wasm_gd_pred_of(blks, 0, nb, eb_nm, 0) == 1) &&
                (xa_be_wasm_gd_pred_of(blks, 0, nb, sb_nm, 0) == 1) &&
                xa_air_blk_params(eb).is_none() &&
                xa_air_blk_params(sb).is_none() &&
                (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(eb), "handler"))))) &&
                (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(sb), "handler"))))) &&
                (xa_air_v_ninsts(xa_air_blk_insts(sb)) == 1) &&
                (!xa_air_blk_term(eb).is_none()) &&
                (xa_air_term_op(xa_air_blk_term(eb)).to_string() == "jump") &&
                (!xa_air_blk_term(sb).is_none()) &&
                (xa_air_term_op(xa_air_blk_term(sb)).to_string() == "jump")) {
                let ea = xa_air_term_args(xa_air_blk_term(eb));
                let sa = xa_air_term_args(xa_air_blk_term(sb));
                let ej = nth(1, head(ea));
                let sj = nth(1, head(sa));
                let eops = nth(2, head(ea));
                let sops = nth(2, head(sa));
                let sc = xa_air_v_inst_at(xa_air_blk_insts(sb), 0);
                let scn = if (xa_air_inst_op(sc).to_string() == "call.rt") {
                    xa_air_v_callee_name(xa_air_inst_args(sc))
                } else {
                    None
                };
                let sdst = xa_be_wasm_gd_dst(sc);
                let eni = xa_air_v_ninsts(xa_air_blk_insts(eb));
                let e_nil_p = (if ((eni == 0) && (xa_list_len(eops) == 1) && al_eq(xa_air_v_op_tag(head(eops)), sym("imm-nil"))) { true } else { (if ((eni == 1) && (xa_list_len(eops) == 1) && al_eq(xa_air_v_op_tag(head(eops)), sym("var"))) { {
                    let ei0 = xa_air_v_inst_at(xa_air_blk_insts(eb), 0);
                    (
                        (xa_air_inst_op(ei0).to_string() == "h.const") &&
                        (
                            (xa_be_wasm_gd_dst(ei0) == xa_air_v_op_arg1(head(eops))) &&
                            al_eq(xa_air_v_op_tag(head(xa_air_inst_args(ei0))), sym("imm-nil"))
                        )
                    )
                } } else { None }) });
                if (al_truthy(&(e_nil_p)) &&
                    (ej == sj) &&
                    al_truthy(&(sdst)) &&
                    ((scn == "rt_b_map_get_raw") || (scn == "rt_b_map_has_raw")) &&
                    (xa_list_len(xa_air_inst_args(sc)) == 3) &&
                    (nth(1, xa_air_inst_args(sc)) == nth(1, a0)) &&
                    (xa_list_len(sops) == 1) &&
                    al_eq(xa_air_v_op_tag(head(sops)), sym("var")) &&
                    (xa_air_v_op_arg1(head(sops)) == sdst)) {
                    vec![sc, sj, sdst]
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

/// Rewrite a 1-block struct field getter (`chk_struct` + `l.load` + optional `chk_*` + `ret`) to a frameless
/// `tailcall.rt rt_wasm_sget_*`, eliminating `__wasm_pro_nat`, `__wasm_epi1`, and locals.
// local
fn xa_be_wasm_gd_sget_blks(fn_: Val, blks: Val) -> Val {
    if ((!(xa_air_v_nblks(blks) == 1)) ||
        (!(xa_list_len(xa_air_fn_params(fn_)) == 1)) ||
        (!(xa_list_len(xa_air_fn_rets(fn_)) == 1)) ||
        (!(head(xa_air_fn_rets(fn_)) == "val"))) {
        blks
    } else {
        let b = xa_air_v_blk_at(blks, 0);
        let insts = xa_air_blk_insts(b);
        let ni = xa_air_v_ninsts(insts);
        let tm = xa_air_blk_term(b);
        if (((!(ni == 3)) && (!(ni == 4))) ||
            tm.is_none() ||
            (!(xa_air_term_op(tm).to_string() == "ret")) ||
            (!(xa_list_len(xa_air_term_args(tm)) == 1)) ||
            (!(al_eq(xa_air_v_op_tag(head(xa_air_term_args(tm))), sym("var"))))) {
            blks
        } else {
            let p0 = xa_air_v_param_name(head(xa_air_fn_params(fn_)));
            let rv = xa_air_v_op_arg1(head(xa_air_term_args(tm)));
            let i0 = xa_air_v_inst_at(insts, 0);
            let i1 = xa_air_v_inst_at(insts, 1);
            let i2 = xa_air_v_inst_at(insts, 2);
            let svar = xa_be_wasm_gd_dst(i0);
            let a1 = xa_air_inst_args(i1);
            let a2 = xa_air_inst_args(i2);
            let fv = xa_be_wasm_gd_dst(i2);
            let ok0 = if al_truthy(&(svar)) {
                if al_truthy(&(fv)) {
                    (
                        (fv == rv) &&
                        (
                            (xa_air_inst_op(i0).to_string() == "h.const") &&
                            (
                                (xa_air_inst_op(i1).to_string() == "call.rt") &&
                                (
                                    (xa_air_v_callee_name(a1) == "rt_wasm_chk_struct") &&
                                    (
                                        (xa_list_len(a1) == 4) &&
                                        (
                                            al_eq(xa_air_v_op_tag(nth(1, a1)), sym("var")) &&
                                            (
                                                (xa_air_v_op_arg1(nth(1, a1)) == p0) &&
                                                (
                                                    al_eq(xa_air_v_op_tag(nth(2, a1)), sym("imm-i")) &&
                                                    (
                                                        al_eq(xa_air_v_op_tag(nth(3, a1)), sym("var")) &&
                                                        (
                                                            (xa_air_v_op_arg1(nth(3, a1)) == svar) &&
                                                            (
                                                                (xa_air_inst_op(i2).to_string() == "l.load") &&
                                                                (
                                                                    (xa_list_len(a2) == 3) &&
                                                                    (
                                                                        (xa_air_v_op_arg1(nth(0, a2)) == "val") &&
                                                                        (
                                                                            al_eq(xa_air_v_op_tag(nth(1, a2)), sym("var")) &&
                                                                            ((xa_air_v_op_arg1(nth(1, a2)) == p0) && al_eq(xa_air_v_op_tag(nth(2, a2)), sym("imm-i")))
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
                } else {
                    None
                }
            } else {
                None
            };
            if (!al_truthy(&(ok0))) {
                blks
            } else {
                let base_args = vec![vec![sym("var"), p0], nth(2, a1), vec![sym("var"), svar], nth(2, a2)];
                let tcall = if (ni == 3) {
                    cons(vec![sym("imm-sym"), "rt_wasm_sget_any"], base_args)
                } else {
                    {
                        let i3 = xa_air_v_inst_at(insts, 3);
                        let a3 = xa_air_inst_args(i3);
                        let c3 = (if (xa_air_inst_op(i3).to_string() == "call.rt") { xa_air_v_callee_name(a3) } else { None });
                        if ((c3 == "rt_wasm_chk_i64") &&
                            (xa_list_len(a3) == 2) &&
                            al_eq(xa_air_v_op_tag(nth(1, a3)), sym("var")) &&
                            (xa_air_v_op_arg1(nth(1, a3)) == fv)) {
                            cons(vec![sym("imm-sym"), "rt_wasm_sget_i64"], base_args)
                        } else if ((c3 == "rt_wasm_chk_int") &&
                            (xa_list_len(a3) == 2) &&
                            al_eq(xa_air_v_op_tag(nth(1, a3)), sym("var")) &&
                            (xa_air_v_op_arg1(nth(1, a3)) == fv)) {
                            cons(vec![sym("imm-sym"), "rt_wasm_sget_int"], base_args)
                        } else if ((c3 == "rt_wasm_chk_tag2") &&
                            (xa_list_len(a3) == 2) &&
                            al_eq(xa_air_v_op_tag(nth(1, a3)), sym("var")) &&
                            (xa_air_v_op_arg1(nth(1, a3)) == fv)) {
                            cons(vec![sym("imm-sym"), "rt_wasm_sget_tag2"], base_args)
                        } else if ((c3 == "rt_wasm_chk_pair") &&
                            (xa_list_len(a3) == 2) &&
                            al_eq(xa_air_v_op_tag(nth(1, a3)), sym("var")) &&
                            (xa_air_v_op_arg1(nth(1, a3)) == fv)) {
                            cons(vec![sym("imm-sym"), "rt_wasm_sget_pair"], base_args)
                        } else if ((c3 == "rt_wasm_chk_sub") &&
                            (xa_list_len(a3) == 3) &&
                            al_eq(xa_air_v_op_tag(nth(1, a3)), sym("var")) &&
                            (xa_air_v_op_arg1(nth(1, a3)) == fv) &&
                            al_eq(xa_air_v_op_tag(nth(2, a3)), sym("imm-i"))) {
                            cons(vec![sym("imm-sym"), "rt_wasm_sget_sub"], xa_append_fast(base_args, vec![nth(2, a3)]))
                        } else {
                            None
                        }
                    }
                };
                if tcall.is_none() {
                    blks
                } else {
                    xa_air_list_to_vec(
                        vec![
                            xa_air_mk_blk(
                                xa_air_blk_id(b),
                                xa_air_blk_name(b),
                                xa_air_blk_params(b),
                                xa_air_list_to_vec(vec![i0]),
                                xa_air_mk_term("tailcall.rt", tcall, xa_air_term_src(tm), None),
                                xa_air_blk_attrs(b)
                            )
                        ]
                    )
                }
            }
        }
    }
}

/// Run guard/alloc outlining, 2-arm ADT match outlining, cold-trap/const-ret dedup, and jump-chain merging on `fn`.
// local
fn xa_be_wasm_diet_guards_fn(fn_: Val, dm: Val, dbg_p: Val) -> Val {
    let blks0 = xa_air_fn_blocks(fn_);
    let nb0 = xa_air_v_nblks(blks0);
    if (nb0 <= 0) {
        fn_
    } else {
        let sc = xa_be_wasm_gd_scan_blks(blks0, 0, nb0, HashMap::new(), HashMap::new());
        let vt0 = {
            let v = xa_air_fn_valtbl(fn_);
            if v.is_none() {
                HashMap::new()
            } else {
                v
            }
        };
        let ol = xa_be_wasm_gd_outline_blks(blks0, 0, nb0, head(sc), tail(sc), dm, vt0, 0, None);
        let blks1 = nth(0, ol);
        let vt1 = nth(1, ol);
        let entry = xa_air_blk_name(xa_air_v_blk_at(blks1, 0));
        let redir = xa_be_wasm_gd_trap_redir(blks1, al_wrap((nb0 - 1)), entry, dbg_p, HashMap::new(), HashMap::new());
        let blks2 = (if (redir.len() == 0) { blks1 } else { xa_be_wasm_gd_apply_redir(blks1, 0, nb0, redir, None) });
        let st = xa_be_wasm_sf_blks(
            blks2,
            0,
            nb0,
            None,
            HashMap::new(),
            HashMap::new(),
            HashMap::new(),
            HashMap::new()
        );
        let reach = xa_be_wasm_cfg_reach(vec![entry], HashMap::new(), nth(3, st));
        let rcfg = xa_be_wasm_build_reach_cfg(
            blks2,
            0,
            nb0,
            reach,
            nth(3, st),
            HashMap::new(),
            HashMap::new(),
            HashMap::new()
        );
        let blks3 = xa_be_wasm_gd_prune_merge(
            blks2,
            0,
            nb0,
            entry,
            reach,
            nth(2, st),
            nth(0, rcfg),
            HashMap::new(),
            HashMap::new(),
            None
        );
        let nb3 = xa_air_v_nblks(blks3);
        let sc3 = xa_be_wasm_gd_scan_blks(blks3, 0, nb3, HashMap::new(), HashMap::new());
        let in3 = xa_be_wasm_gd_pred_counts(blks3, 0, nb3, HashMap::new());
        let m2r = xa_be_wasm_gd_match2_blks(blks3, 0, nb3, entry, head(sc3), tail(sc3), in3, vt1, 0, None);
        let blks4 = nth(0, m2r);
        let __th_1 = if (nth(2, m2r) == 0) {
            blks4
        } else {
            {
                let st4 = xa_be_wasm_sf_blks(
                    blks4,
                    0,
                    nb3,
                    None,
                    HashMap::new(),
                    HashMap::new(),
                    HashMap::new(),
                    HashMap::new()
                );
                let r4 = xa_be_wasm_cfg_reach(vec![entry], HashMap::new(), nth(3, st4));
                let rc4 = xa_be_wasm_build_reach_cfg(
                    blks4,
                    0,
                    nb3,
                    r4,
                    nth(3, st4),
                    HashMap::new(),
                    HashMap::new(),
                    HashMap::new()
                );
                xa_be_wasm_gd_prune_merge(
                    blks4,
                    0,
                    nb3,
                    entry,
                    r4,
                    nth(2, st4),
                    nth(0, rc4),
                    HashMap::new(),
                    HashMap::new(),
                    None
                )
            }
        };
        let __th_2 = xa_be_wasm_gd_sget_blks(fn_, __th_1);
        xa_air_opt_rebuild_fn(fn_, __th_2)
    }
}

/// Map `xa-be-wasm-diet-guards-fn` over function list `fns`.
// local
fn xa_be_wasm_diet_guards_fns(fns: Val, dm: Val, dbg_p: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        xa_be_wasm_diet_guards_fns(tail(fns), dm, dbg_p, cons(xa_be_wasm_diet_guards_fn(head(fns), dm, dbg_p), acc))
    }
}

/// Apply compact Wasm32 guard/alloc outlining, cold-trap dedup, jump-chain merging, and immediate non-rooting.
pub fn xa_be_wasm_diet_guards_mod(lmod: Val, dm: Val, dbg_p: Val) -> Val {
    let fns1 = xa_be_wasm_diet_guards_fns(xa_air_mod_funcs(lmod), dm, dbg_p, None);
    let eng = HashMap::new();
    let if1 = xa_be_wasm_imm_ret_round(fns1, HashMap::new(), HashMap::new(), eng);
    let if2 = xa_be_wasm_imm_ret_round(fns1, if1, if1, eng);
    let fns2 = xa_be_wasm_stamp_imm_fns(fns1, if2, eng, None);
    xa_air_mk_mod(xa_air_mod_name(lmod), xa_air_mod_data(lmod), fns2, xa_air_mod_attrs(lmod))
}

/// Map Wasm section ID to its canonical Wasm spec order rank (0 for custom, -1 for unknown).
// local
fn xa_be_wasm_v_sec_rank(id: Val) -> Val {
    if (id == 0) {
        0
    } else if ((id >= 1) && (id <= 5)) {
        id
    } else if (id == 13) {
        6
    } else if ((id >= 6) && (id <= 9)) {
        al_wrap((id + 1))
    } else if (id == 12) {
        11
    } else if (id == 10) {
        12
    } else if (id == 11) {
        13
    } else {
        -1
    }
}

/// Read integer counter `k` from binary-verifier state map `st` (defaulting to 0).
// local
fn xa_be_wasm_v_sget(st: Val, k: Val) -> Val {
    let v = st.get(k);
    if v.is_none() {
        0
    } else {
        v
    }
}

/// True when Wasm options map `wo` enables flag `k`.
// local
fn xa_be_wasm_v_wo(wo: Val, k: Val) -> Val {
    ((!wo.is_none()) && (!wo.get(k).is_none()))
}

/// Decode an unsigned LEB128 integer (up to 5 bytes, <= 2^32-1) from byte vector `bv[pos..end)`; returns `(val . next-pos)` or error string.
// local
fn xa_be_wasm_v_uleb(bv: Val, pos: Val, end: Val, sh: Val, acc: Val) -> Val {
    if (pos >= end) {
        "truncated ULEB128"
    } else if (sh > 28) {
        "overlong ULEB128 (>5 bytes)"
    } else {
        let b = al_vec_ref(bv, pos);
        let lo = (b & 127);
        let v = (acc | al_wrap((lo << (sh & 63))));
        if ((sh == 28) && (lo >= 16)) {
            "ULEB128 exceeds u32"
        } else if ((b & 128) == 0) {
            cons(v, al_wrap((pos + 1)))
        } else {
            xa_be_wasm_v_uleb(bv, al_wrap((pos + 1)), end, al_wrap((sh + 7)), v)
        }
    }
}

/// Decode a signed LEB128 i32 immediate (up to 5 bytes, validating 5th-byte sign bits) from `bv[pos..end)`.
// local
fn xa_be_wasm_v_sleb32(bv: Val, pos: Val, end: Val, sh: Val, acc: Val) -> Val {
    if (pos >= end) {
        "truncated SLEB128"
    } else if (sh > 28) {
        "overlong SLEB128 (>5 bytes)"
    } else {
        let b = al_vec_ref(bv, pos);
        let lo = (b & 127);
        let v = (acc | al_wrap((lo << (sh & 63))));
        if ((sh == 28) && (!((b & 128) == 0))) {
            "overlong SLEB128 (>5 bytes)"
        } else if ((sh == 28) && (!(((b & 120) == 0) || ((b & 120) == 120)))) {
            "SLEB128 5th byte has invalid sign extension bits"
        } else if ((b & 128) == 0) {
            let ns = al_wrap((sh + 7));
            let sv = (if (sh == 28) { {
                let u32 = (v & 4294967295);
                if (!((b & 8) == 0)) {
                    (u32 - 4294967296)
                } else {
                    u32
                }
            } } else { (if ((ns < 32) && (!((b & 64) == 0))) { al_wrap((v - al_wrap((1 << (ns & 63))))) } else { v }) });
            cons(sv, al_wrap((pos + 1)))
        } else {
            xa_be_wasm_v_sleb32(bv, al_wrap((pos + 1)), end, al_wrap((sh + 7)), v)
        }
    }
}

/// Skip a signed LEB128 i64 immediate (up to 10 bytes, validating 10th-byte sign bits) from `bv[pos..end)`; returns next offset or error string.
// local
fn xa_be_wasm_v_skip_sleb64(bv: Val, pos: Val, end: Val, k: Val) -> Val {
    if (pos >= end) {
        "truncated SLEB64"
    } else if (k >= 10) {
        "overlong SLEB64 (>10 bytes)"
    } else {
        let b = al_vec_ref(bv, pos);
        if ((k == 9) && (!((b & 128) == 0))) {
            "overlong SLEB64 (>10 bytes)"
        } else if ((k == 9) && (!((b == 0) || (b == 127)))) {
            "SLEB64 10th byte has invalid sign extension bits"
        } else if ((b & 128) == 0) {
            al_wrap((pos + 1))
        } else {
            xa_be_wasm_v_skip_sleb64(bv, al_wrap((pos + 1)), end, al_wrap((k + 1)))
        }
    }
}

/// True when `vt` is a valid Wasm value type byte (i32/i64/f32/f64/v128/funcref/externref).
// local
fn xa_be_wasm_v_valtype_p(vt: Val) -> Val {
    (
        (vt == 127) ||
        ((vt == 126) || ((vt == 125) || ((vt == 124) || ((vt == 123) || ((vt == 112) || (vt == 111))))))
    )
}

/// True when `vt` is a valid Wasm value type allowed under options `wo` (rejecting `v128` under `--wasm-no-simd`).
// local
fn xa_be_wasm_v_valtype_ok_p(vt: Val, wo: Val) -> Val {
    if al_truthy(&(xa_be_wasm_v_valtype_p(vt))) {
        ((!(vt == 123)) || (!(al_truthy(&(xa_be_wasm_v_wo(wo, "no-simd"))))))
    } else {
        None
    }
}

/// True when `rt` is a valid Wasm reference type byte (`funcref` 0x70 or `externref` 0x6F).
// local
fn xa_be_wasm_v_reftype_p(rt: Val) -> Val {
    ((rt == 112) || (rt == 111))
}

/// Skip `rem` value type bytes in `bv[pos..end)`, validating each against `wo`; returns next offset or error string.
// local
fn xa_be_wasm_v_valtypes(bv: Val, pos: Val, end: Val, rem: Val, wo: Val) -> Val {
    if (rem <= 0) {
        pos
    } else if (pos >= end) {
        "truncated valtype vector"
    } else if (!(al_truthy(&(xa_be_wasm_v_valtype_ok_p(al_vec_ref(bv, pos), wo))))) {
        concat("invalid or forbidden valtype byte ", (al_vec_ref(bv, pos)).to_string())
    } else {
        xa_be_wasm_v_valtypes(bv, al_wrap((pos + 1)), end, al_wrap((rem - 1)), wo)
    }
}

/// Verify all `rem` function type entries in Wasm Type section (`id == 1`); returns nil or error string.
// local
fn xa_be_wasm_v_types(bv: Val, pos: Val, end: Val, rem: Val, wo: Val) -> Val {
    if (rem <= 0) {
        if (pos == end) {
            None
        } else {
            "trailing bytes in Type section"
        }
    } else if (pos >= end) {
        "truncated Type section entry"
    } else if (!(al_vec_ref(bv, pos) == 96)) {
        concat("invalid Type section form byte ", (al_vec_ref(bv, pos)).to_string())
    } else {
        let pr = xa_be_wasm_v_uleb(bv, al_wrap((pos + 1)), end, 0, 0);
        if stringp(pr) {
            concat("Type params: ", pr)
        } else {
            let p1 = xa_be_wasm_v_valtypes(bv, tail(pr), end, head(pr), wo);
            if stringp(p1) {
                concat("Type params: ", p1)
            } else {
                let rr = xa_be_wasm_v_uleb(bv, p1, end, 0, 0);
                if stringp(rr) {
                    concat("Type results: ", rr)
                } else {
                    let p2 = xa_be_wasm_v_valtypes(bv, tail(rr), end, head(rr), wo);
                    if stringp(p2) {
                        concat("Type results: ", p2)
                    } else {
                        xa_be_wasm_v_types(bv, p2, end, al_wrap((rem - 1)), wo)
                    }
                }
            }
        }
    }
}

/// Skip `rem` local-declaration `(count, valtype)` entries inside a Wasm Code body; checks valtypes and u32 total cap.
// local
fn xa_be_wasm_v_skip_locals(bv: Val, pos: Val, end: Val, rem: Val, tot: Val, wo: Val) -> Val {
    if (rem <= 0) {
        pos
    } else {
        let cr = xa_be_wasm_v_uleb(bv, pos, end, 0, 0);
        if stringp(cr) {
            cr
        } else {
            let p1 = tail(cr);
            let ntot = (tot + head(cr));
            if (ntot > 4294967295) {
                "local count sum exceeds u32 in Code body"
            } else if (p1 >= end) {
                "truncated local valtype in Code body"
            } else if (!(al_truthy(&(xa_be_wasm_v_valtype_ok_p(al_vec_ref(bv, p1), wo))))) {
                concat("invalid or forbidden local valtype byte ", (al_vec_ref(bv, p1)).to_string())
            } else {
                xa_be_wasm_v_skip_locals(bv, al_wrap((p1 + 1)), end, al_wrap((rem - 1)), ntot, wo)
            }
        }
    }
}

/// Verify `rem` ULEB128 type indices inside the Wasm Function section against `ntypes` and exact section boundary.
// local
fn xa_be_wasm_v_func_sec(bv: Val, pos: Val, end: Val, rem: Val, ntypes: Val) -> Val {
    if (rem <= 0) {
        if (pos == end) {
            None
        } else {
            "trailing bytes in Function section"
        }
    } else {
        let tr = xa_be_wasm_v_uleb(bv, pos, end, 0, 0);
        if stringp(tr) {
            concat("Function section type index: ", tr)
        } else if (head(tr) >= ntypes) {
            concat("Function section type index ", concat(head(tr).to_string(), concat(" out of bounds (ntypes=", concat(ntypes.to_string(), ")"))))
        } else {
            xa_be_wasm_v_func_sec(bv, tail(tr), end, al_wrap((rem - 1)), ntypes)
        }
    }
}

/// Verify Wasm limits `(flag min [max])` at `bv[pos..end)` with upper bound `max-lim`; returns `(min . next-pos)` or error string.
// local
fn xa_be_wasm_v_limits(bv: Val, pos: Val, end: Val, allow_shared: Val, max_lim: Val) -> Val {
    if (pos >= end) {
        "truncated limits flag"
    } else {
        let fl = al_vec_ref(bv, pos);
        let has_max = (if (fl == 1) { true } else { (if al_truthy(&(allow_shared)) { (fl == 3) } else { None }) });
        let ok_fl = if (fl == 0) {
            true
        } else {
            (if (fl == 1) { true } else { (if al_truthy(&(allow_shared)) { (fl == 3) } else { None }) })
        };
        if (!al_truthy(&(ok_fl))) {
            concat("invalid limits flag ", fl.to_string())
        } else {
            let rmin = xa_be_wasm_v_uleb(bv, al_wrap((pos + 1)), end, 0, 0);
            if stringp(rmin) {
                concat("limits min: ", rmin)
            } else if (head(rmin) > max_lim) {
                concat("limits min exceeds ", max_lim.to_string())
            } else if (!al_truthy(&(has_max))) {
                cons(head(rmin), tail(rmin))
            } else {
                let rmax = xa_be_wasm_v_uleb(bv, tail(rmin), end, 0, 0);
                if stringp(rmax) {
                    concat("limits max: ", rmax)
                } else if (head(rmax) > max_lim) {
                    concat("limits max exceeds ", max_lim.to_string())
                } else if (head(rmin) > head(rmax)) {
                    "limits min exceeds max"
                } else {
                    cons(head(rmin), tail(rmax))
                }
            }
        }
    }
}

/// Skip a UTF-8 length-prefixed name in `bv[pos..end)`; returns next offset or error string.
// local
fn xa_be_wasm_v_skip_name(bv: Val, pos: Val, end: Val) -> Val {
    let lr = xa_be_wasm_v_uleb(bv, pos, end, 0, 0);
    if stringp(lr) {
        concat("name: ", lr)
    } else {
        let p1 = al_wrap((tail(lr) + head(lr)));
        if (p1 > end) {
            "name overruns section"
        } else {
            p1
        }
    }
}

/// Collect bytes `bv[pos..end)` into a forward byte list for injective export-name deduplication.
// local
fn xa_be_wasm_v_slice_bs(bv: Val, pos: Val, end: Val, acc: Val) -> Val {
    if (pos >= end) {
        reverse(acc)
    } else {
        xa_be_wasm_v_slice_bs(bv, al_wrap((pos + 1)), end, cons(al_vec_ref(bv, pos), acc))
    }
}

/// Verify a Custom section (`id == 0`) name framing and `--wasm-strip` `"name"` omission.
// local
fn xa_be_wasm_v_custom(bv: Val, p0: Val, p1: Val, wo: Val) -> Val {
    let lr = xa_be_wasm_v_uleb(bv, p0, p1, 0, 0);
    if stringp(lr) {
        concat("Custom section name: ", lr)
    } else {
        let nlen = head(lr);
        let ns = tail(lr);
        let ne = al_wrap((ns + nlen));
        if (ne > p1) {
            "Custom section name overruns section"
        } else if (al_truthy(&(xa_be_wasm_v_wo(wo, "strip"))) &&
            (nlen == 4) &&
            (al_vec_ref(bv, ns) == 110) &&
            (al_vec_ref(bv, al_wrap((ns + 1))) == 97) &&
            (al_vec_ref(bv, al_wrap((ns + 2))) == 109) &&
            (al_vec_ref(bv, al_wrap((ns + 3))) == 101)) {
            "Custom \"name\" section emitted under --wasm-strip"
        } else {
            None
        }
    }
}

/// Parse `rem` Import section entries (`id == 2`), validating descriptors, type indices, and single-memory uniqueness.
// local
fn xa_be_wasm_v_imports(bv: Val, pos: Val, end: Val, rem: Val, st: Val, wo: Val) -> Val {
    if (rem <= 0) {
        if (pos == end) {
            st
        } else {
            "trailing bytes in Import section"
        }
    } else {
        let p1 = xa_be_wasm_v_skip_name(bv, pos, end);
        if stringp(p1) {
            concat("import module ", p1)
        } else {
            let p2 = xa_be_wasm_v_skip_name(bv, p1, end);
            if stringp(p2) {
                concat("import field ", p2)
            } else if (p2 >= end) {
                "truncated import descriptor"
            } else {
                let kind = al_vec_ref(bv, p2);
                let p3 = al_wrap((p2 + 1));
                let ntypes = xa_be_wasm_v_sget(st, "ntypes");
                if (kind == 0) {
                    let tr = xa_be_wasm_v_uleb(bv, p3, end, 0, 0);
                    if stringp(tr) {
                        tr
                    } else if (head(tr) >= ntypes) {
                        "function import type index out of bounds"
                    } else {
                        xa_be_wasm_v_imports(bv, tail(tr), end, al_wrap((rem - 1)), map_put(st, "nimp-fn", al_wrap((xa_be_wasm_v_sget(st, "nimp-fn") + 1))), wo)
                    }
                } else if (kind == 1) {
                    if (p3 >= end) {
                        "truncated table import"
                    } else if (!(al_truthy(&(xa_be_wasm_v_reftype_p(al_vec_ref(bv, p3)))))) {
                        "invalid table import reftype"
                    } else {
                        let lr = xa_be_wasm_v_limits(bv, al_wrap((p3 + 1)), end, None, 4294967295);
                        if stringp(lr) {
                            lr
                        } else {
                            xa_be_wasm_v_imports(bv, tail(lr), end, al_wrap((rem - 1)), map_put(st, "nimp-tab", al_wrap((xa_be_wasm_v_sget(st, "nimp-tab") + 1))), wo)
                        }
                    }
                } else if (kind == 2) {
                    if (xa_be_wasm_v_sget(st, "nmem") > 0) {
                        "multiple linear memories declared/imported"
                    } else {
                        let lr = xa_be_wasm_v_limits(bv, p3, end, true, 65536);
                        if stringp(lr) {
                            lr
                        } else {
                            xa_be_wasm_v_imports(bv, tail(lr), end, al_wrap((rem - 1)), map_put(map_put(st, "nmem", 1), "min-pages", head(lr)), wo)
                        }
                    }
                } else if (kind == 3) {
                    if (al_wrap((p3 + 2)) > end) {
                        "truncated global import"
                    } else if (!(al_truthy(&(xa_be_wasm_v_valtype_ok_p(al_vec_ref(bv, p3), wo))))) {
                        "invalid or forbidden global import valtype"
                    } else if ((!(al_vec_ref(bv, al_wrap((p3 + 1))) == 0)) && (!(al_vec_ref(bv, al_wrap((p3 + 1))) == 1))) {
                        "invalid global import mutability flag"
                    } else {
                        xa_be_wasm_v_imports(bv, al_wrap((p3 + 2)), end, al_wrap((rem - 1)), map_put(st, "nimp-glob", al_wrap((xa_be_wasm_v_sget(st, "nimp-glob") + 1))), wo)
                    }
                } else if (kind == 4) {
                    if al_truthy(&(xa_be_wasm_v_wo(wo, "no-eh"))) {
                        "tag import emitted under --wasm-no-eh"
                    } else if (p3 >= end) {
                        "truncated tag import"
                    } else if (!(al_vec_ref(bv, p3) == 0)) {
                        "invalid tag import attribute byte"
                    } else {
                        let tr = xa_be_wasm_v_uleb(bv, al_wrap((p3 + 1)), end, 0, 0);
                        if stringp(tr) {
                            tr
                        } else if (head(tr) >= ntypes) {
                            "tag import type index out of bounds"
                        } else {
                            xa_be_wasm_v_imports(bv, tail(tr), end, al_wrap((rem - 1)), map_put(st, "ntag", al_wrap((xa_be_wasm_v_sget(st, "ntag") + 1))), wo)
                        }
                    }
                } else {
                    concat("unknown import kind ", kind.to_string())
                }
            }
        }
    }
}

/// Verify `rem` Table section (`id == 4`) entries; returns nil or error string.
// local
fn xa_be_wasm_v_tables(bv: Val, pos: Val, end: Val, rem: Val) -> Val {
    if (rem <= 0) {
        if (pos == end) {
            None
        } else {
            "trailing bytes in Table section"
        }
    } else if (pos >= end) {
        "truncated Table entry"
    } else if (!(al_truthy(&(xa_be_wasm_v_reftype_p(al_vec_ref(bv, pos)))))) {
        "invalid Table reftype byte"
    } else {
        let lr = xa_be_wasm_v_limits(bv, al_wrap((pos + 1)), end, None, 4294967295);
        if stringp(lr) {
            concat("Table limits: ", lr)
        } else {
            xa_be_wasm_v_tables(bv, tail(lr), end, al_wrap((rem - 1)))
        }
    }
}

/// Verify `rem` Tag section (`id == 13`) entries against `ntypes` and `--wasm-no-eh`; returns nil or error string.
// local
fn xa_be_wasm_v_tags(bv: Val, pos: Val, end: Val, rem: Val, ntypes: Val, wo: Val) -> Val {
    if al_truthy(&(xa_be_wasm_v_wo(wo, "no-eh"))) {
        "Tag section emitted under --wasm-no-eh"
    } else if (rem <= 0) {
        if (pos == end) {
            None
        } else {
            "trailing bytes in Tag section"
        }
    } else if (pos >= end) {
        "truncated Tag entry"
    } else if (!(al_vec_ref(bv, pos) == 0)) {
        "invalid Tag attribute byte"
    } else {
        let tr = xa_be_wasm_v_uleb(bv, al_wrap((pos + 1)), end, 0, 0);
        if stringp(tr) {
            concat("Tag type index: ", tr)
        } else if (head(tr) >= ntypes) {
            "Tag type index out of bounds"
        } else {
            xa_be_wasm_v_tags(bv, tail(tr), end, al_wrap((rem - 1)), ntypes, wo)
        }
    }
}

/// Verify one constant expression in `bv[pos..end)` ending in `0x0B`; returns next offset after `0x0B` or error string.
// local
fn xa_be_wasm_v_const_expr(bv: Val, pos: Val, end: Val, st: Val, wo: Val) -> Val {
    if (pos >= end) {
        "truncated constant expression"
    } else {
        let op = al_vec_ref(bv, pos);
        let p1 = al_wrap((pos + 1));
        if (op == 11) {
            p1
        } else if (op == 65) {
            let r = xa_be_wasm_v_sleb32(bv, p1, end, 0, 0);
            if stringp(r) {
                r
            } else {
                xa_be_wasm_v_const_expr(bv, tail(r), end, st, wo)
            }
        } else if (op == 66) {
            let p2 = xa_be_wasm_v_skip_sleb64(bv, p1, end, 0);
            if stringp(p2) {
                p2
            } else {
                xa_be_wasm_v_const_expr(bv, p2, end, st, wo)
            }
        } else if (op == 67) {
            if (al_wrap((p1 + 4)) > end) {
                "truncated f32.const"
            } else {
                xa_be_wasm_v_const_expr(bv, al_wrap((p1 + 4)), end, st, wo)
            }
        } else if (op == 68) {
            if (al_wrap((p1 + 8)) > end) {
                "truncated f64.const"
            } else {
                xa_be_wasm_v_const_expr(bv, al_wrap((p1 + 8)), end, st, wo)
            }
        } else if (op == 35) {
            let r = xa_be_wasm_v_uleb(bv, p1, end, 0, 0);
            if stringp(r) {
                r
            } else if (head(r) >= xa_be_wasm_v_sget(st, "nimp-glob")) {
                "const expr global.get out of imported-global bounds"
            } else {
                xa_be_wasm_v_const_expr(bv, tail(r), end, st, wo)
            }
        } else if (op == 208) {
            if ((p1 >= end) || (!(al_truthy(&(xa_be_wasm_v_reftype_p(al_vec_ref(bv, p1))))))) {
                "invalid ref.null reftype in const expr"
            } else {
                xa_be_wasm_v_const_expr(bv, al_wrap((p1 + 1)), end, st, wo)
            }
        } else if (op == 210) {
            let r = xa_be_wasm_v_uleb(bv, p1, end, 0, 0);
            let nf = al_wrap((xa_be_wasm_v_sget(st, "nimp-fn") + xa_be_wasm_v_sget(st, "nfunc")));
            if stringp(r) {
                r
            } else if (head(r) >= nf) {
                "const expr ref.func index out of bounds"
            } else {
                xa_be_wasm_v_const_expr(bv, tail(r), end, st, wo)
            }
        } else if (op == 253) {
            if al_truthy(&(xa_be_wasm_v_wo(wo, "no-simd"))) {
                "SIMD v128.const emitted under --wasm-no-simd"
            } else if ((p1 >= end) || (!(al_vec_ref(bv, p1) == 12)) || (al_wrap((p1 + 17)) > end)) {
                "invalid or truncated SIMD const expr"
            } else {
                xa_be_wasm_v_const_expr(bv, al_wrap((p1 + 17)), end, st, wo)
            }
        } else {
            concat("invalid opcode ", concat(op.to_string(), " in constant expression"))
        }
    }
}

/// Verify `rem` Global section (`id == 6`) entries; returns nil or error string.
// local
fn xa_be_wasm_v_globals(bv: Val, pos: Val, end: Val, rem: Val, st: Val, wo: Val) -> Val {
    if (rem <= 0) {
        if (pos == end) {
            None
        } else {
            "trailing bytes in Global section"
        }
    } else if (al_wrap((pos + 2)) > end) {
        "truncated Global entry"
    } else if (!(al_truthy(&(xa_be_wasm_v_valtype_ok_p(al_vec_ref(bv, pos), wo))))) {
        "invalid or forbidden Global valtype"
    } else if ((!(al_vec_ref(bv, al_wrap((pos + 1))) == 0)) && (!(al_vec_ref(bv, al_wrap((pos + 1))) == 1))) {
        "invalid Global mutability flag"
    } else {
        let p2 = xa_be_wasm_v_const_expr(bv, al_wrap((pos + 2)), end, st, wo);
        if stringp(p2) {
            concat("Global init: ", p2)
        } else {
            xa_be_wasm_v_globals(bv, p2, end, al_wrap((rem - 1)), st, wo)
        }
    }
}

/// Verify `rem` Export section (`id == 7`) entries: unique names, valid kind, and in-bounds index.
// local
fn xa_be_wasm_v_exports(bv: Val, pos: Val, end: Val, rem: Val, st: Val, seen: Val) -> Val {
    if (rem <= 0) {
        if (pos == end) {
            None
        } else {
            "trailing bytes in Export section"
        }
    } else {
        let lr = xa_be_wasm_v_uleb(bv, pos, end, 0, 0);
        if stringp(lr) {
            concat("Export name: ", lr)
        } else {
            let ns = tail(lr);
            let ne = al_wrap((ns + head(lr)));
            if (ne > end) {
                "Export name overruns section"
            } else if (ne >= end) {
                "truncated Export descriptor"
            } else {
                let nk = format_sexp(xa_be_wasm_v_slice_bs(bv, ns, ne, None));
                let kind = al_vec_ref(bv, ne);
                let ir = xa_be_wasm_v_uleb(bv, al_wrap((ne + 1)), end, 0, 0);
                if (!seen.get(nk).is_none()) {
                    "duplicate Export name"
                } else if stringp(ir) {
                    concat("Export index: ", ir)
                } else {
                    let idx = head(ir);
                    let lim = (if (kind == 0) { al_wrap((xa_be_wasm_v_sget(st, "nimp-fn") + xa_be_wasm_v_sget(st, "nfunc"))) } else { (if (kind == 1) { al_wrap((xa_be_wasm_v_sget(st, "nimp-tab") + xa_be_wasm_v_sget(st, "ntab"))) } else { (if (kind == 2) { xa_be_wasm_v_sget(st, "nmem") } else { (if (kind == 3) { al_wrap((xa_be_wasm_v_sget(st, "nimp-glob") + xa_be_wasm_v_sget(st, "nglob"))) } else { (if (kind == 4) { xa_be_wasm_v_sget(st, "ntag") } else { -1 }) }) }) }) });
                    if (lim < 0) {
                        concat("unknown Export kind ", kind.to_string())
                    } else if (idx >= lim) {
                        concat("Export index ", concat(idx.to_string(), concat(" out of bounds for kind ", kind.to_string())))
                    } else {
                        xa_be_wasm_v_exports(bv, tail(ir), end, al_wrap((rem - 1)), st, map_put(seen, nk, true))
                    }
                }
            }
        }
    }
}

/// Verify `rem` function indices in an Element segment against total function count `nf`.
// local
fn xa_be_wasm_v_elem_fidxs(bv: Val, pos: Val, end: Val, rem: Val, nf: Val) -> Val {
    if (rem <= 0) {
        pos
    } else {
        let fr = xa_be_wasm_v_uleb(bv, pos, end, 0, 0);
        if stringp(fr) {
            concat("Element func index: ", fr)
        } else if (head(fr) >= nf) {
            "Element func index out of bounds"
        } else {
            xa_be_wasm_v_elem_fidxs(bv, tail(fr), end, al_wrap((rem - 1)), nf)
        }
    }
}

/// Verify `rem` active Element segments (`id == 9`); returns nil or error string.
// local
fn xa_be_wasm_v_elems(bv: Val, pos: Val, end: Val, rem: Val, st: Val) -> Val {
    if (rem <= 0) {
        if (pos == end) {
            None
        } else {
            "trailing bytes in Element section"
        }
    } else if (al_wrap((xa_be_wasm_v_sget(st, "nimp-tab") + xa_be_wasm_v_sget(st, "ntab"))) <= 0) {
        "Element segment present without table"
    } else {
        let fr = xa_be_wasm_v_uleb(bv, pos, end, 0, 0);
        if stringp(fr) {
            concat("Element flag: ", fr)
        } else if (!(head(fr) == 0)) {
            "unsupported non-active Element segment flag"
        } else if ((tail(fr) >= end) || (!(al_vec_ref(bv, tail(fr)) == 65))) {
            "Element segment expected i32.const offset"
        } else {
            let or1 = xa_be_wasm_v_sleb32(bv, al_wrap((tail(fr) + 1)), end, 0, 0);
            if stringp(or1) {
                concat("Element offset: ", or1)
            } else if ((tail(or1) >= end) || (!(al_vec_ref(bv, tail(or1)) == 11))) {
                "Element offset missing 0x0B end"
            } else {
                let nr = xa_be_wasm_v_uleb(bv, al_wrap((tail(or1) + 1)), end, 0, 0);
                if stringp(nr) {
                    concat("Element func count: ", nr)
                } else {
                    let p2 = xa_be_wasm_v_elem_fidxs(bv, tail(nr), end, head(nr), al_wrap((xa_be_wasm_v_sget(st, "nimp-fn") + xa_be_wasm_v_sget(st, "nfunc"))));
                    if stringp(p2) {
                        p2
                    } else {
                        xa_be_wasm_v_elems(bv, p2, end, al_wrap((rem - 1)), st)
                    }
                }
            }
        }
    }
}

/// Verify `rem` ULEB128 branch labels in `br_table` are each `< depth`; returns next offset or error string.
// local
fn xa_be_wasm_v_br_tbl(bv: Val, pos: Val, end: Val, rem: Val, depth: Val) -> Val {
    if (rem <= 0) {
        pos
    } else {
        let lr = xa_be_wasm_v_uleb(bv, pos, end, 0, 0);
        if stringp(lr) {
            concat("br_table label: ", lr)
        } else if (head(lr) >= depth) {
            "br_table label exceeds block nesting depth"
        } else {
            xa_be_wasm_v_br_tbl(bv, tail(lr), end, al_wrap((rem - 1)), depth)
        }
    }
}

/// Verify 16 `i8x16.shuffle` lane bytes in `bv[pos..pos+16)` are all `< 32`; returns `pos+16` or error string.
// local
fn xa_be_wasm_v_shuf_lanes(bv: Val, pos: Val, end: Val, k: Val) -> Val {
    if (k >= 16) {
        pos
    } else if (pos >= end) {
        "truncated i8x16.shuffle lane mask"
    } else if (al_vec_ref(bv, pos) >= 32) {
        "i8x16.shuffle lane index >= 32"
    } else {
        xa_be_wasm_v_shuf_lanes(bv, al_wrap((pos + 1)), end, al_wrap((k + 1)))
    }
}

/// Maximum valid lane index for a SIMD128 lane extract/replace/load/store sub-opcode, or 0 if not a lane op.
// local
fn xa_be_wasm_v_simd_lane_max(sub: Val) -> Val {
    if (((sub >= 21) && (sub <= 23)) || (sub == 84) || (sub == 88)) {
        16
    } else if (((sub >= 24) && (sub <= 26)) || (sub == 85) || (sub == 89)) {
        8
    } else if (((sub >= 27) && (sub <= 28)) || ((sub >= 31) && (sub <= 32)) || (sub == 86) || (sub == 90)) {
        4
    } else if (((sub >= 29) && (sub <= 30)) || ((sub >= 33) && (sub <= 34)) || (sub == 87) || (sub == 91)) {
        2
    } else {
        0
    }
}

/// Verify immediates of a `0xFD` SIMD128 instruction starting after `0xFD`; returns next offset or error string.
// local
fn xa_be_wasm_v_inst_simd(bv: Val, pos: Val, end: Val, st: Val, wo: Val) -> Val {
    if al_truthy(&(xa_be_wasm_v_wo(wo, "no-simd"))) {
        "SIMD128 opcode emitted under --wasm-no-simd"
    } else {
        let sr = xa_be_wasm_v_uleb(bv, pos, end, 0, 0);
        if stringp(sr) {
            concat("SIMD sub-opcode: ", sr)
        } else {
            let sub = head(sr);
            let p = tail(sr);
            let nmem = xa_be_wasm_v_sget(st, "nmem");
            if ((sub <= 11) || (sub == 92) || (sub == 93)) {
                if (nmem <= 0) {
                    "SIMD memory op without linear memory"
                } else {
                    let r1 = xa_be_wasm_v_uleb(bv, p, end, 0, 0);
                    if stringp(r1) {
                        r1
                    } else {
                        let r2 = xa_be_wasm_v_uleb(bv, tail(r1), end, 0, 0);
                        if stringp(r2) {
                            r2
                        } else {
                            tail(r2)
                        }
                    }
                }
            } else if (sub == 12) {
                if (al_wrap((p + 16)) > end) {
                    "truncated v128.const"
                } else {
                    al_wrap((p + 16))
                }
            } else if (sub == 13) {
                xa_be_wasm_v_shuf_lanes(bv, p, end, 0)
            } else if ((sub >= 21) && (sub <= 34)) {
                if (p >= end) {
                    "truncated SIMD lane immediate"
                } else if (al_vec_ref(bv, p) >= xa_be_wasm_v_simd_lane_max(sub)) {
                    "SIMD lane index out of range"
                } else {
                    al_wrap((p + 1))
                }
            } else if ((sub >= 84) && (sub <= 91)) {
                if (nmem <= 0) {
                    "SIMD lane memory op without linear memory"
                } else {
                    let r1 = xa_be_wasm_v_uleb(bv, p, end, 0, 0);
                    if stringp(r1) {
                        r1
                    } else {
                        let r2 = xa_be_wasm_v_uleb(bv, tail(r1), end, 0, 0);
                        if stringp(r2) {
                            r2
                        } else if (tail(r2) >= end) {
                            "truncated SIMD memory lane byte"
                        } else if (al_vec_ref(bv, tail(r2)) >= xa_be_wasm_v_simd_lane_max(sub)) {
                            "SIMD memory lane out of range"
                        } else {
                            al_wrap((tail(r2) + 1))
                        }
                    }
                }
            } else if (sub <= 255) {
                p
            } else {
                concat("unknown SIMD128 sub-opcode ", sub.to_string())
            }
        }
    }
}

/// Verify immediates of a `0xFC` prefixed instruction starting after `0xFC`; returns next offset or error string.
// local
fn xa_be_wasm_v_inst_fc(bv: Val, pos: Val, end: Val, st: Val) -> Val {
    let sr = xa_be_wasm_v_uleb(bv, pos, end, 0, 0);
    if stringp(sr) {
        concat("0xFC sub-opcode: ", sr)
    } else {
        let sub = head(sr);
        let p = tail(sr);
        let nmem = xa_be_wasm_v_sget(st, "nmem");
        if (sub <= 7) {
            p
        } else if (sub == 8) {
            if (nmem <= 0) {
                "memory.init without linear memory"
            } else {
                let r1 = xa_be_wasm_v_uleb(bv, p, end, 0, 0);
                if stringp(r1) {
                    r1
                } else if ((tail(r1) >= end) || (!(al_vec_ref(bv, tail(r1)) == 0))) {
                    "bad memory.init memidx"
                } else {
                    al_wrap((tail(r1) + 1))
                }
            }
        } else if (sub == 9) {
            let r1 = xa_be_wasm_v_uleb(bv, p, end, 0, 0);
            if stringp(r1) {
                r1
            } else {
                tail(r1)
            }
        } else if (sub == 10) {
            if (nmem <= 0) {
                "memory.copy without linear memory"
            } else if ((al_wrap((p + 2)) > end) ||
                (!(al_vec_ref(bv, p) == 0)) ||
                (!(al_vec_ref(bv, al_wrap((p + 1))) == 0))) {
                "bad memory.copy memidx"
            } else {
                al_wrap((p + 2))
            }
        } else if (sub == 11) {
            if (nmem <= 0) {
                "memory.fill without linear memory"
            } else if ((p >= end) || (!(al_vec_ref(bv, p) == 0))) {
                "bad memory.fill memidx"
            } else {
                al_wrap((p + 1))
            }
        } else {
            concat("unknown 0xFC sub-opcode ", sub.to_string())
        }
    }
}

/// Verify block-type immediate of `block`/`loop`/`if`/`try` at `bv[pos..end)`; returns next offset or error string.
// local
fn xa_be_wasm_v_blocktype(bv: Val, pos: Val, end: Val, st: Val, wo: Val) -> Val {
    if (pos >= end) {
        "truncated blocktype"
    } else {
        let b = al_vec_ref(bv, pos);
        if ((b == 64) || al_truthy(&(xa_be_wasm_v_valtype_ok_p(b, wo)))) {
            al_wrap((pos + 1))
        } else if (b == 123) {
            "v128 blocktype emitted under --wasm-no-simd"
        } else {
            let sr = xa_be_wasm_v_sleb32(bv, pos, end, 0, 0);
            if stringp(sr) {
                concat("blocktype: ", sr)
            } else if ((head(sr) < 0) || (head(sr) >= xa_be_wasm_v_sget(st, "ntypes"))) {
                "blocktype type index out of bounds"
            } else {
                tail(sr)
            }
        }
    }
}

/// Decode and verify one non-structural Wasm instruction at `bv[pos..end)` with opcode `op`; returns next offset or error string.
// local
fn xa_be_wasm_v_inst_step(op: Val, bv: Val, p1: Val, end: Val, depth: Val, st: Val, wo: Val) -> Val {
    let nf = al_wrap((xa_be_wasm_v_sget(st, "nimp-fn") + xa_be_wasm_v_sget(st, "nfunc")));
    let ntab = al_wrap((xa_be_wasm_v_sget(st, "nimp-tab") + xa_be_wasm_v_sget(st, "ntab")));
    let nglob = al_wrap((xa_be_wasm_v_sget(st, "nimp-glob") + xa_be_wasm_v_sget(st, "nglob")));
    let ntypes = xa_be_wasm_v_sget(st, "ntypes");
    let ntag = xa_be_wasm_v_sget(st, "ntag");
    if ((op <= 1) ||
        (op == 15) ||
        (op == 26) ||
        (op == 27) ||
        (op == 209) ||
        ((op >= 69) && (op <= 196))) {
        p1
    } else if (op == 28) {
        let cr = xa_be_wasm_v_uleb(bv, p1, end, 0, 0);
        if stringp(cr) {
            cr
        } else {
            xa_be_wasm_v_valtypes(bv, tail(cr), end, head(cr), wo)
        }
    } else if ((op == 12) || (op == 13) || (op == 9)) {
        if ((op == 9) && al_truthy(&(xa_be_wasm_v_wo(wo, "no-eh")))) {
            "rethrow emitted under --wasm-no-eh"
        } else {
            let r = xa_be_wasm_v_uleb(bv, p1, end, 0, 0);
            if stringp(r) {
                r
            } else if (head(r) >= depth) {
                "branch label exceeds nesting depth"
            } else {
                tail(r)
            }
        }
    } else if (op == 14) {
        let cr = xa_be_wasm_v_uleb(bv, p1, end, 0, 0);
        if stringp(cr) {
            cr
        } else {
            xa_be_wasm_v_br_tbl(bv, tail(cr), end, al_wrap((head(cr) + 1)), depth)
        }
    } else if (op == 8) {
        if al_truthy(&(xa_be_wasm_v_wo(wo, "no-eh"))) {
            "throw emitted under --wasm-no-eh"
        } else {
            let r = xa_be_wasm_v_uleb(bv, p1, end, 0, 0);
            if stringp(r) {
                r
            } else if (head(r) >= ntag) {
                "throw tag index out of bounds"
            } else {
                tail(r)
            }
        }
    } else if ((op == 16) || (op == 18) || (op == 210)) {
        if ((op == 18) && al_truthy(&(xa_be_wasm_v_wo(wo, "no-tail-call")))) {
            "return_call emitted under --wasm-no-tail-call"
        } else {
            let r = xa_be_wasm_v_uleb(bv, p1, end, 0, 0);
            if stringp(r) {
                r
            } else if (head(r) >= nf) {
                "call/ref.func function index out of bounds"
            } else {
                tail(r)
            }
        }
    } else if ((op == 17) || (op == 19)) {
        if ((op == 19) && al_truthy(&(xa_be_wasm_v_wo(wo, "no-tail-call")))) {
            "return_call_indirect emitted under --wasm-no-tail-call"
        } else {
            let r1 = xa_be_wasm_v_uleb(bv, p1, end, 0, 0);
            if stringp(r1) {
                r1
            } else if (head(r1) >= ntypes) {
                "call_indirect type index out of bounds"
            } else {
                let r2 = xa_be_wasm_v_uleb(bv, tail(r1), end, 0, 0);
                if stringp(r2) {
                    r2
                } else if (head(r2) >= ntab) {
                    "call_indirect table index out of bounds"
                } else {
                    tail(r2)
                }
            }
        }
    } else if ((op >= 32) && (op <= 34)) {
        let r = xa_be_wasm_v_uleb(bv, p1, end, 0, 0);
        if stringp(r) {
            r
        } else {
            tail(r)
        }
    } else if ((op == 35) || (op == 36)) {
        let r = xa_be_wasm_v_uleb(bv, p1, end, 0, 0);
        if stringp(r) {
            r
        } else if (head(r) >= nglob) {
            "global.get/set index out of bounds"
        } else {
            tail(r)
        }
    } else if ((op == 37) || (op == 38)) {
        let r = xa_be_wasm_v_uleb(bv, p1, end, 0, 0);
        if stringp(r) {
            r
        } else if (head(r) >= ntab) {
            "table.get/set index out of bounds"
        } else {
            tail(r)
        }
    } else if ((op >= 40) && (op <= 62)) {
        if (xa_be_wasm_v_sget(st, "nmem") <= 0) {
            "memory load/store without linear memory"
        } else {
            let r1 = xa_be_wasm_v_uleb(bv, p1, end, 0, 0);
            if stringp(r1) {
                r1
            } else {
                let r2 = xa_be_wasm_v_uleb(bv, tail(r1), end, 0, 0);
                if stringp(r2) {
                    r2
                } else {
                    tail(r2)
                }
            }
        }
    } else if ((op == 63) || (op == 64)) {
        if (xa_be_wasm_v_sget(st, "nmem") <= 0) {
            "memory.size/grow without linear memory"
        } else if ((p1 >= end) || (!(al_vec_ref(bv, p1) == 0))) {
            "invalid memory.size/grow index"
        } else {
            al_wrap((p1 + 1))
        }
    } else if (op == 65) {
        let r = xa_be_wasm_v_sleb32(bv, p1, end, 0, 0);
        if stringp(r) {
            r
        } else {
            tail(r)
        }
    } else if (op == 66) {
        xa_be_wasm_v_skip_sleb64(bv, p1, end, 0)
    } else if (op == 67) {
        if (al_wrap((p1 + 4)) > end) {
            "truncated f32.const"
        } else {
            al_wrap((p1 + 4))
        }
    } else if (op == 68) {
        if (al_wrap((p1 + 8)) > end) {
            "truncated f64.const"
        } else {
            al_wrap((p1 + 8))
        }
    } else if (op == 208) {
        if ((p1 >= end) || (!(al_truthy(&(xa_be_wasm_v_reftype_p(al_vec_ref(bv, p1))))))) {
            "invalid ref.null"
        } else {
            al_wrap((p1 + 1))
        }
    } else if (op == 252) {
        xa_be_wasm_v_inst_fc(bv, p1, end, st)
    } else if (op == 253) {
        xa_be_wasm_v_inst_simd(bv, p1, end, st, wo)
    } else {
        concat("unknown Wasm opcode ", op.to_string())
    }
}

/// Independently walk and verify a function body's instruction stream `bv[pos..end)` checking opcodes, immediates,
/// control-flow block nesting, index bounds, and `--wasm-no-*` feature gates.
// local
fn xa_be_wasm_v_code_insts(bv: Val, pos: Val, end: Val, depth: Val, st: Val, wo: Val) -> Val {
    if (pos >= end) {
        "unterminated Wasm function body (missing end opcode)"
    } else {
        let op = al_vec_ref(bv, pos);
        let p1 = al_wrap((pos + 1));
        if ((op == 2) || (op == 3) || (op == 4) || (op == 6)) {
            if ((op == 6) && al_truthy(&(xa_be_wasm_v_wo(wo, "no-eh")))) {
                "try opcode emitted under --wasm-no-eh"
            } else {
                let p2 = xa_be_wasm_v_blocktype(bv, p1, end, st, wo);
                if stringp(p2) {
                    p2
                } else {
                    xa_be_wasm_v_code_insts(bv, p2, end, al_wrap((depth + 1)), st, wo)
                }
            }
        } else if ((op == 5) || (op == 25)) {
            if ((op == 25) && al_truthy(&(xa_be_wasm_v_wo(wo, "no-eh")))) {
                "catch_all emitted under --wasm-no-eh"
            } else if (depth < 2) {
                "else/catch_all outside structured block"
            } else {
                xa_be_wasm_v_code_insts(bv, p1, end, depth, st, wo)
            }
        } else if (op == 7) {
            if al_truthy(&(xa_be_wasm_v_wo(wo, "no-eh"))) {
                "catch emitted under --wasm-no-eh"
            } else if (depth < 2) {
                "catch outside try block"
            } else {
                let r = xa_be_wasm_v_uleb(bv, p1, end, 0, 0);
                if stringp(r) {
                    r
                } else if (head(r) >= xa_be_wasm_v_sget(st, "ntag")) {
                    "catch tag index out of bounds"
                } else {
                    xa_be_wasm_v_code_insts(bv, tail(r), end, depth, st, wo)
                }
            }
        } else if (op == 24) {
            if al_truthy(&(xa_be_wasm_v_wo(wo, "no-eh"))) {
                "delegate emitted under --wasm-no-eh"
            } else if (depth < 2) {
                "delegate outside try block"
            } else {
                let r = xa_be_wasm_v_uleb(bv, p1, end, 0, 0);
                if stringp(r) {
                    r
                } else if (head(r) >= al_wrap((depth - 1))) {
                    "delegate depth out of bounds"
                } else {
                    xa_be_wasm_v_code_insts(bv, tail(r), end, al_wrap((depth - 1)), st, wo)
                }
            }
        } else if (op == 11) {
            let nd = al_wrap((depth - 1));
            if (nd == 0) {
                if (p1 == end) {
                    None
                } else {
                    "trailing bytes after function body end"
                }
            } else {
                xa_be_wasm_v_code_insts(bv, p1, end, nd, st, wo)
            }
        } else {
            let p2 = xa_be_wasm_v_inst_step(op, bv, p1, end, depth, st, wo);
            if stringp(p2) {
                p2
            } else {
                xa_be_wasm_v_code_insts(bv, p2, end, depth, st, wo)
            }
        }
    }
}

/// Verify all `rem` function bodies in Wasm Code section `bv[pos..end)`: framing, locals, and full instruction walk.
// local
fn xa_be_wasm_v_code_bodies(bv: Val, pos: Val, end: Val, rem: Val, idx: Val, st: Val, wo: Val) -> Val {
    if (rem <= 0) {
        if (pos == end) {
            None
        } else {
            "trailing bytes in Wasm Code section"
        }
    } else {
        let sr = xa_be_wasm_v_uleb(bv, pos, end, 0, 0);
        if stringp(sr) {
            concat("Code body ", concat(idx.to_string(), concat(": ", sr)))
        } else {
            let bsz = head(sr);
            let bstart = tail(sr);
            let bend = al_wrap((bstart + bsz));
            if ((bsz <= 0) || (bend > end)) {
                concat("Code body ", concat(idx.to_string(), " size out of section bounds"))
            } else if (!(al_vec_ref(bv, al_wrap((bend - 1))) == 11)) {
                concat("Code body ", concat(idx.to_string(), " missing trailing 0x0B end opcode"))
            } else {
                let lr = xa_be_wasm_v_uleb(bv, bstart, bend, 0, 0);
                if stringp(lr) {
                    concat("Code body ", concat(idx.to_string(), concat(" locals: ", lr)))
                } else {
                    let pcode = xa_be_wasm_v_skip_locals(bv, tail(lr), bend, head(lr), 0, wo);
                    if stringp(pcode) {
                        concat("Code body ", concat(idx.to_string(), concat(": ", pcode)))
                    } else if (pcode >= bend) {
                        concat("Code body ", concat(idx.to_string(), " has empty instruction stream"))
                    } else {
                        let ierr = xa_be_wasm_v_code_insts(bv, pcode, bend, 1, st, wo);
                        if (!ierr.is_none()) {
                            concat("Code body ", concat(idx.to_string(), concat(": ", ierr)))
                        } else {
                            xa_be_wasm_v_code_bodies(bv, bend, end, al_wrap((rem - 1)), al_wrap((idx + 1)), st, wo)
                        }
                    }
                }
            }
        }
    }
}

/// Verify Wasm Memory section (`id == 5`) limits and single-memory / `--wasm-import-memory` invariants.
// local
fn xa_be_wasm_v_memory(bv: Val, pos: Val, end: Val, st: Val, wo: Val) -> Val {
    if al_truthy(&(xa_be_wasm_v_wo(wo, "import-memory"))) {
        "Memory section emitted under --wasm-import-memory"
    } else if (xa_be_wasm_v_sget(st, "nmem") > 0) {
        "Memory section present alongside imported linear memory"
    } else {
        let cr = xa_be_wasm_v_uleb(bv, pos, end, 0, 0);
        if stringp(cr) {
            concat("Memory section: ", cr)
        } else if (!(head(cr) == 1)) {
            "Memory section must declare exactly 1 memory"
        } else {
            let lr = xa_be_wasm_v_limits(bv, tail(cr), end, true, 65536);
            if stringp(lr) {
                concat("Memory section: ", lr)
            } else if (!(tail(lr) == end)) {
                "trailing bytes in Memory section"
            } else {
                map_put(map_put(st, "nmem", 1), "min-pages", head(lr))
            }
        }
    }
}

/// Verify active Data segments (`id == 11`) stay within initial memory `min-bytes` (`min-pages * 65536`); returns nil or error string.
// local
fn xa_be_wasm_v_datas(bv: Val, pos: Val, end: Val, rem: Val, min_bytes: Val, idx: Val) -> Val {
    if (rem <= 0) {
        if (pos == end) {
            None
        } else {
            "trailing bytes in Data section"
        }
    } else {
        let fr = xa_be_wasm_v_uleb(bv, pos, end, 0, 0);
        if stringp(fr) {
            concat("Data segment ", concat(idx.to_string(), concat(": ", fr)))
        } else if (!(head(fr) == 0)) {
            concat("Data segment ", concat(idx.to_string(), " unsupported non-active flag"))
        } else if (min_bytes < 0) {
            concat("Data segment ", concat(idx.to_string(), " active segment without declared/imported memory"))
        } else if ((tail(fr) >= end) || (!(al_vec_ref(bv, tail(fr)) == 65))) {
            concat("Data segment ", concat(idx.to_string(), " expected i32.const offset expression"))
        } else {
            let or1 = xa_be_wasm_v_sleb32(bv, al_wrap((tail(fr) + 1)), end, 0, 0);
            if stringp(or1) {
                concat("Data segment ", concat(idx.to_string(), concat(" offset: ", or1)))
            } else if ((tail(or1) >= end) || (!(al_vec_ref(bv, tail(or1)) == 11))) {
                concat("Data segment ", concat(idx.to_string(), " offset expr missing 0x0B end"))
            } else {
                let lr = xa_be_wasm_v_uleb(bv, al_wrap((tail(or1) + 1)), end, 0, 0);
                if stringp(lr) {
                    concat("Data segment ", concat(idx.to_string(), concat(" len: ", lr)))
                } else {
                    let off = head(or1);
                    let dlen = head(lr);
                    let dend = al_wrap((tail(lr) + dlen));
                    if (off < 0) {
                        concat("Data segment ", concat(idx.to_string(), " has negative i32 offset"))
                    } else if (dend > end) {
                        concat("Data segment ", concat(idx.to_string(), " payload out of section bounds"))
                    } else if ((off + dlen) > min_bytes) {
                        concat("Data segment ", concat(idx.to_string(), " exceeds initial memory min-pages limit"))
                    } else {
                        xa_be_wasm_v_datas(bv, dend, end, al_wrap((rem - 1)), min_bytes, al_wrap((idx + 1)))
                    }
                }
            }
        }
    }
}

/// Verify one Wasm section payload `bv[p0..p1)` with section `id`; returns updated state map `st` or error string.
// local
fn xa_be_wasm_v_sec_body(id: Val, bv: Val, p0: Val, p1: Val, st: Val, wo: Val) -> Val {
    if (id == 0) {
        let e = xa_be_wasm_v_custom(bv, p0, p1, wo);
        if e.is_none() {
            st
        } else {
            e
        }
    } else if (id == 1) {
        let r = xa_be_wasm_v_uleb(bv, p0, p1, 0, 0);
        if stringp(r) {
            concat("Type section: ", r)
        } else {
            let e = xa_be_wasm_v_types(bv, tail(r), p1, head(r), wo);
            if e.is_none() {
                map_put(st, "ntypes", head(r))
            } else {
                e
            }
        }
    } else if (id == 2) {
        let r = xa_be_wasm_v_uleb(bv, p0, p1, 0, 0);
        if stringp(r) {
            concat("Import section: ", r)
        } else {
            xa_be_wasm_v_imports(bv, tail(r), p1, head(r), st, wo)
        }
    } else if (id == 3) {
        let r = xa_be_wasm_v_uleb(bv, p0, p1, 0, 0);
        if stringp(r) {
            concat("Function section: ", r)
        } else {
            let e = xa_be_wasm_v_func_sec(bv, tail(r), p1, head(r), xa_be_wasm_v_sget(st, "ntypes"));
            if e.is_none() {
                map_put(st, "nfunc", head(r))
            } else {
                e
            }
        }
    } else if (id == 4) {
        let r = xa_be_wasm_v_uleb(bv, p0, p1, 0, 0);
        if stringp(r) {
            concat("Table section: ", r)
        } else {
            let e = xa_be_wasm_v_tables(bv, tail(r), p1, head(r));
            if e.is_none() {
                map_put(st, "ntab", head(r))
            } else {
                e
            }
        }
    } else if (id == 5) {
        xa_be_wasm_v_memory(bv, p0, p1, st, wo)
    } else if (id == 13) {
        let r = xa_be_wasm_v_uleb(bv, p0, p1, 0, 0);
        if stringp(r) {
            concat("Tag section: ", r)
        } else {
            let e = xa_be_wasm_v_tags(bv, tail(r), p1, head(r), xa_be_wasm_v_sget(st, "ntypes"), wo);
            if e.is_none() {
                map_put(st, "ntag", al_wrap((xa_be_wasm_v_sget(st, "ntag") + head(r))))
            } else {
                e
            }
        }
    } else if (id == 6) {
        let r = xa_be_wasm_v_uleb(bv, p0, p1, 0, 0);
        if stringp(r) {
            concat("Global section: ", r)
        } else {
            let e = xa_be_wasm_v_globals(bv, tail(r), p1, head(r), st, wo);
            if e.is_none() {
                map_put(st, "nglob", head(r))
            } else {
                e
            }
        }
    } else if (id == 7) {
        let r = xa_be_wasm_v_uleb(bv, p0, p1, 0, 0);
        if stringp(r) {
            concat("Export section: ", r)
        } else {
            let e = xa_be_wasm_v_exports(bv, tail(r), p1, head(r), st, HashMap::new());
            if e.is_none() {
                st
            } else {
                e
            }
        }
    } else if (id == 8) {
        let r = xa_be_wasm_v_uleb(bv, p0, p1, 0, 0);
        let nf = al_wrap((xa_be_wasm_v_sget(st, "nimp-fn") + xa_be_wasm_v_sget(st, "nfunc")));
        if stringp(r) {
            concat("Start section: ", r)
        } else if (!(tail(r) == p1)) {
            "trailing bytes in Start section"
        } else if (head(r) >= nf) {
            "Start section function index out of bounds"
        } else {
            st
        }
    } else if (id == 9) {
        let r = xa_be_wasm_v_uleb(bv, p0, p1, 0, 0);
        if stringp(r) {
            concat("Element section: ", r)
        } else {
            let e = xa_be_wasm_v_elems(bv, tail(r), p1, head(r), st);
            if e.is_none() {
                st
            } else {
                e
            }
        }
    } else if (id == 12) {
        let r = xa_be_wasm_v_uleb(bv, p0, p1, 0, 0);
        if stringp(r) {
            concat("DataCount section: ", r)
        } else if (!(tail(r) == p1)) {
            "trailing bytes in DataCount section"
        } else {
            map_put(st, "ndcnt", head(r))
        }
    } else if (id == 10) {
        let r = xa_be_wasm_v_uleb(bv, p0, p1, 0, 0);
        if stringp(r) {
            concat("Code section: ", r)
        } else {
            let e = xa_be_wasm_v_code_bodies(bv, tail(r), p1, head(r), 0, st, wo);
            if e.is_none() {
                map_put(st, "ncode", head(r))
            } else {
                e
            }
        }
    } else if (id == 11) {
        let r = xa_be_wasm_v_uleb(bv, p0, p1, 0, 0);
        let ndcnt = st.get("ndcnt");
        if stringp(r) {
            concat("Data section: ", r)
        } else if ((!ndcnt.is_none()) && (!(head(r) == ndcnt))) {
            "DataCount section count != Data section count"
        } else {
            let nmem = xa_be_wasm_v_sget(st, "nmem");
            let mb = (if (nmem > 0) { (xa_be_wasm_v_sget(st, "min-pages") * 65536) } else { -1 });
            let e = xa_be_wasm_v_datas(bv, tail(r), p1, head(r), mb, 0);
            if e.is_none() {
                map_put(st, "ndata", head(r))
            } else {
                e
            }
        }
    } else {
        st
    }
}

/// Walk all Wasm sections in `bv[pos..n)` checking canonical order, section contents, cross-section counts, and options.
// local
fn xa_be_wasm_v_secs(bv: Val, pos: Val, n: Val, prev_rk: Val, st: Val, wo: Val) -> Val {
    if (pos == n) {
        let nfunc = xa_be_wasm_v_sget(st, "nfunc");
        let ncode = xa_be_wasm_v_sget(st, "ncode");
        let ndcnt = st.get("ndcnt");
        let ndata = xa_be_wasm_v_sget(st, "ndata");
        if (!(nfunc == ncode)) {
            concat("Function section count (", concat(nfunc.to_string(), concat(") != Code section count (", concat(ncode.to_string(), ")"))))
        } else if ((!ndcnt.is_none()) && (!(ndcnt == ndata))) {
            "DataCount section count != Data section count"
        } else if (al_truthy(&(xa_be_wasm_v_wo(wo, "import-memory"))) && (xa_be_wasm_v_sget(st, "nmem") <= 0)) {
            "--wasm-import-memory enabled but no imported linear memory found"
        } else {
            None
        }
    } else {
        let id = al_vec_ref(bv, pos);
        let rk = xa_be_wasm_v_sec_rank(id);
        let sr = xa_be_wasm_v_uleb(bv, al_wrap((pos + 1)), n, 0, 0);
        if (rk < 0) {
            concat("unknown Wasm section id ", id.to_string())
        } else if ((rk > 0) && (rk <= prev_rk)) {
            concat("Wasm section id ", concat(id.to_string(), " violates canonical section order"))
        } else if stringp(sr) {
            concat("section ", concat(id.to_string(), concat(" size: ", sr)))
        } else {
            let p0 = tail(sr);
            let p1 = al_wrap((p0 + head(sr)));
            let nrk = (if (rk > 0) { rk } else { prev_rk });
            if (p1 > n) {
                concat("section ", concat(id.to_string(), " overruns EOF"))
            } else {
                let st1 = xa_be_wasm_v_sec_body(id, bv, p0, p1, st, wo);
                if stringp(st1) {
                    st1
                } else {
                    xa_be_wasm_v_secs(bv, p1, n, nrk, st1, wo)
                }
            }
        }
    }
}

/// Convert string bytes `s[i..n)` into a byte vector for `xa-be-wasm-verify-bin`.
// local
fn xa_be_wasm_v_str_to_vec(s: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        xa_be_wasm_v_str_to_vec(s, al_wrap((i + 1)), n, cons(al_at(s, i), acc))
    }
}

/// Independently verify a Wasm32 binary byte list or string under optional Wasm flags `wo`; returns nil on pass or error string.
pub fn xa_be_wasm_verify_bin_opts(bytes: Val, wo: Val) -> Val {
    let bv = if stringp(bytes) {
        {
            let n = bytes.len();
            xa_be_wasm_v_str_to_vec(bytes, 0, n, None)
        }
    } else {
        xa_air_list_to_vec(bytes)
    };
    let n = bv.len();
    if (n < 8) {
        "Wasm binary shorter than 8-byte header"
    } else if (!((bv[0] == 0) &&
        (bv[1] == 97) &&
        (bv[2] == 115) &&
        (bv[3] == 109) &&
        (bv[4] == 1) &&
        (bv[5] == 0) &&
        (bv[6] == 0) &&
        (bv[7] == 0))) {
        "invalid Wasm magic/version header"
    } else {
        xa_be_wasm_v_secs(bv, 8, n, 0, HashMap::new(), wo)
    }
}

/// Independently verify a Wasm32 binary byte list or string with default options; returns nil on pass or an error description string.
pub fn xa_be_wasm_verify_bin(bytes: Val) -> Val {
    xa_be_wasm_verify_bin_opts(bytes, None)
}

/// Independently bound every lowered user AIR-L function's total `val` SSA defs against target shadow-stack `max-slots`.
// local
fn xa_be_wasm_v_count_vals(ks: Val, vt: Val, n: Val) -> Val {
    if ks.is_none() {
        n
    } else if al_truthy(&(xa_be_wasm_val_p(head(ks), vt))) {
        xa_be_wasm_v_count_vals(tail(ks), vt, al_wrap((n + 1)))
    } else {
        xa_be_wasm_v_count_vals(tail(ks), vt, n)
    }
}

/// Verify one lowered AIR-L function `f` against `max-slots` and optional target total shadow-frame cap `avail-bytes`.
// local
fn xa_be_wasm_v_shadow_one(f: Val, max_slots: Val, avail_bytes: Val, mc: Val) -> Val {
    let vt = xa_air_fn_valtbl(f);
    let nv = xa_be_wasm_v_count_vals(map_keys(vt), vt, 0);
    let blks = xa_air_fn_blocks(f);
    let nb = xa_air_v_nblks(blks);
    let nogc = if mc.is_none() {
        HashMap::new()
    } else {
        {
            let g = mc.get("nogc");
            if g.is_none() {
                HashMap::new()
            } else {
                g
            }
        }
    };
    let fn_res = {
        let info = if (mc.is_none() || mc.get("fns").is_none()) {
            None
        } else {
            xa_be_wasm_fn_info(xa_air_fn_name(f), mc)
        };
        if info.is_none() {
            xa_be_wasm_res_vts(xa_air_fn_rets(f))
        } else {
            xa_be_wasm_info_rvts(info)
        }
    };
    let scan = if (avail_bytes <= 0) {
        None
    } else {
        xa_be_wasm_scan_fn(blks, 0, nb, fn_res, mc, 0, 0, HashMap::new(), None, None)
    };
    let s = (if scan.is_none() { 0 } else { nth(0, scan) });
    let r = (if scan.is_none() { 0 } else { nth(1, scan) });
    let has_call = (if scan.is_none() { None } else { nth(4, scan) });
    let nat = if (!al_truthy(&(has_call))) {
        0
    } else {
        {
            let fps = xa_air_fn_params(f);
            let np = xa_list_len(fps);
            let eps = (if (nb > 0) { xa_air_blk_params(xa_air_v_blk_at(blks, 0)) } else { None });
            let sp = xa_be_wasm_seed_params(fps, eps, 0, HashMap::new(), HashMap::new());
            let al = xa_be_wasm_assign_locals(blks, 0, nb, head(sp), tail(sp), np, None);
            let ntemp = if (al_truthy(&(xa_be_wasm_has_v128_local_p(nth(3, al)))) ||
                    al_truthy(&(xa_be_wasm_fn_has_sdot_p(blks, 0, nb))) ||
                    al_truthy(&(xa_be_wasm_fn_has_f64_loadx_p(blks, 0, nb)))) {
                21
            } else {
                17
            };
            xa_be_wasm_native_reserve(al_wrap((np + al_wrap((ntemp + xa_list_len(nth(3, al)))))))
        }
    };
    let rb = al_wrap((xa_be_wasm_align(r, 16) + nat));
    let worst_tot = al_wrap((al_wrap((8 * al_wrap((al_wrap((nv + s)) + 2)))) + rb));
    if ((nv <= max_slots) && ((avail_bytes <= 0) || (worst_tot <= avail_bytes))) {
        None
    } else {
        let cfg = xa_be_wasm_cfg_info(blks, vt);
        let livein = xa_be_wasm_live_fix(nth(2, cfg), HashMap::new(), nb);
        let across = xa_be_wasm_across_all(blks, nth(2, cfg), livein, 0, nb, vt, nogc, HashMap::new());
        let k = tail(xa_be_wasm_assign_slots(map_keys(across), across, HashMap::new(), 0));
        let tot = al_wrap((al_wrap((8 * al_wrap((al_wrap((k + s)) + 2)))) + rb));
        if (k > max_slots) {
            concat("function ", concat(xa_air_fn_name(f).to_string(), concat(" requires ", concat(k.to_string(), concat(" shadow slots exceeding target cap ", max_slots.to_string())))))
        } else if ((avail_bytes > 0) && (tot > avail_bytes)) {
            concat("function ", concat(xa_air_fn_name(f).to_string(), concat(" requires ", concat(tot.to_string(), concat(" shadow-frame bytes exceeding target cap ", avail_bytes.to_string())))))
        } else {
            None
        }
    }
}

/// Verify every lowered user AIR-L function's shadow-root slots and total shadow-frame bytes fit within target limits.
// local
fn xa_be_wasm_v_shadow_fns_mc(fns: Val, max_slots: Val, avail_bytes: Val, mc: Val) -> Val {
    if fns.is_none() {
        None
    } else {
        let err = xa_be_wasm_v_shadow_one(head(fns), max_slots, avail_bytes, mc);
        if (!err.is_none()) {
            err
        } else {
            xa_be_wasm_v_shadow_fns_mc(tail(fns), max_slots, avail_bytes, mc)
        }
    }
}

/// Verify every lowered user AIR-L function's worst-case shadow-stack slot demand fits within `max-slots`.
// local
fn xa_be_wasm_v_shadow_fns(fns: Val, max_slots: Val) -> Val {
    xa_be_wasm_v_shadow_fns_mc(fns, max_slots, 0, None)
}

/// Compute the target shadow-stack slot cap for Wasm options context `mc` (default 61,438; compact 8,190; MCU 1,534).
pub fn xa_be_wasm_v_max_slots(mc: Val) -> Val {
    al_wrap(((al_wrap((xa_be_wasm_shadow_hi(mc) - xa_be_wasm_shadow_soft_mc(mc))) >> 4) - 2))
}

/// Compute the usable shadow-stack byte cap (leaving 16 KiB headroom above `shadow-soft`, matching `xa-be-wasm-q-check-cap`).
pub fn xa_be_wasm_v_avail_bytes(mc: Val) -> Val {
    al_wrap((al_wrap((xa_be_wasm_shadow_hi(mc) - xa_be_wasm_shadow_soft_mc(mc))) - 16384))
}

/// Fail-closed `--verify-ir` post-lowering gate for Wasm32: bounds lowered functions' shadow frames (roots + staging +
/// alloca + native reserve) against the target's actual shadow stack and independently verifies emitted `.wasm` binary
/// sections, instruction streams, index bounds, and `--wasm-*` feature gates.
pub fn xa_be_wasm_verify_ir_mod(ufns: Val, wasm_bytes: Val, mc: Val) -> Val {
    let max_slots = xa_be_wasm_v_max_slots(mc);
    let avail_bytes = xa_be_wasm_v_avail_bytes(mc);
    let serr = xa_be_wasm_v_shadow_fns_mc(ufns, max_slots, avail_bytes, mc);
    let berr = (if serr.is_none() { xa_be_wasm_verify_bin_opts(wasm_bytes, mc.get("wo")) } else { serr });
    if (!berr.is_none()) {
        panic!("{}", concat("Wasm --verify-ir failed: ", berr));
    } else {
        true
    }
}

/// Run the extra binary-mutant checks (sections, instruction stream, index bounds, and `--wasm-*` feature gates).
// local
fn xa_be_wasm_v_selftest_extra() -> Val {
    let bad_dnomem = vec![0, 97, 115, 109, 1, 0, 0, 0, 11, 7, 1, 0, 65, 16, 11, 1, 42];
    let bad_dupmem = vec![0, 97, 115, 109, 1, 0, 0, 0, 2, 10, 1, 3, 101, 110, 118, 1, 109, 2, 0, 1, 5, 3, 1, 0, 1];
    let bad_tidx = vec![0, 97, 115, 109, 1, 0, 0, 0, 1, 4, 1, 96, 0, 0, 3, 2, 1, 5, 10, 4, 1, 2, 0, 11];
    let bad_tform = vec![0, 97, 115, 109, 1, 0, 0, 0, 1, 4, 1, 97, 0, 0];
    let bad_tval = vec![0, 97, 115, 109, 1, 0, 0, 0, 1, 5, 1, 96, 1, 153, 0];
    let bad_opc = vec![0, 97, 115, 109, 1, 0, 0, 0, 1, 4, 1, 96, 0, 0, 3, 2, 1, 0, 10, 5, 1, 3, 0, 255, 11];
    let bad_unbal = vec![0, 97, 115, 109, 1, 0, 0, 0, 1, 4, 1, 96, 0, 0, 3, 2, 1, 0, 10, 6, 1, 4, 0, 2, 64, 11];
    let bad_dupexp = vec![
        0,
        97,
        115,
        109,
        1,
        0,
        0,
        0,
        1,
        4,
        1,
        96,
        0,
        0,
        3,
        2,
        1,
        0,
        7,
        9,
        2,
        1,
        102,
        0,
        0,
        1,
        102,
        0,
        0,
        10,
        4,
        1,
        2,
        0,
        11
    ];
    let bad_oobexp = vec![
        0,
        97,
        115,
        109,
        1,
        0,
        0,
        0,
        1,
        4,
        1,
        96,
        0,
        0,
        3,
        2,
        1,
        0,
        7,
        5,
        1,
        1,
        102,
        0,
        99,
        10,
        4,
        1,
        2,
        0,
        11
    ];
    let bad_cust = vec![0, 97, 115, 109, 1, 0, 0, 0, 0, 1, 10];
    let bad_oobcall = vec![0, 97, 115, 109, 1, 0, 0, 0, 1, 4, 1, 96, 0, 0, 3, 2, 1, 0, 10, 6, 1, 4, 0, 16, 99, 11];
    let bad_loovf = vec![
        0,
        97,
        115,
        109,
        1,
        0,
        0,
        0,
        1,
        4,
        1,
        96,
        0,
        0,
        3,
        2,
        1,
        0,
        10,
        12,
        1,
        10,
        2,
        255,
        255,
        255,
        255,
        15,
        127,
        1,
        127,
        11
    ];
    let bad_dcnt = vec![0, 97, 115, 109, 1, 0, 0, 0, 5, 3, 1, 0, 1, 12, 1, 2, 11, 7, 1, 0, 65, 16, 11, 1, 42];
    let has_rcall = vec![0, 97, 115, 109, 1, 0, 0, 0, 1, 4, 1, 96, 0, 0, 3, 2, 1, 0, 10, 6, 1, 4, 0, 18, 0, 11];
    let has_simd = vec![
        0,
        97,
        115,
        109,
        1,
        0,
        0,
        0,
        1,
        4,
        1,
        96,
        0,
        0,
        3,
        2,
        1,
        0,
        10,
        23,
        1,
        21,
        0,
        253,
        12,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        26,
        11
    ];
    let has_tag = vec![0, 97, 115, 109, 1, 0, 0, 0, 1, 4, 1, 96, 0, 0, 13, 3, 1, 0, 0];
    let pr_alloca = xa_air_parse_mod(
        vec![
            sym("air-module"),
            sym("m"),
            vec![
                sym("func"),
                sym("big_a"),
                None,
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), vec![sym("effects")]],
                vec![
                    sym("block"),
                    sym("entry"),
                    None,
                    vec![sym("="), vec![sym("p"), sym("ptr")], vec![sym("l.alloca"), vec![sym("i"), 200000]]],
                    vec![sym("="), vec![sym("x"), sym("i64")], vec![sym("l.ptr.to.i64"), sym("p")]],
                    vec![sym("ret"), sym("x")]
                ]
            ]
        ]
    );
    let fns_a = (if al_truthy(&(xa_air_err_p(pr_alloca))) { None } else { xa_air_mod_funcs(tail(pr_alloca)) });
    let mc_cmp = map_put(HashMap::new(), "wo", map_put(HashMap::new(), "compact", true));
    let alloca_rej = if fns_a.is_none() {
        None
    } else {
        xa_be_wasm_v_shadow_fns_mc(fns_a, xa_be_wasm_v_max_slots(mc_cmp), xa_be_wasm_v_avail_bytes(mc_cmp), mc_cmp)
    };
    (
        stringp(xa_be_wasm_verify_bin(bad_dnomem)) &&
        (
            stringp(xa_be_wasm_verify_bin(bad_dupmem)) &&
            (
                stringp(xa_be_wasm_verify_bin(bad_tidx)) &&
                (
                    stringp(xa_be_wasm_verify_bin(bad_tform)) &&
                    (
                        stringp(xa_be_wasm_verify_bin(bad_tval)) &&
                        (
                            stringp(xa_be_wasm_verify_bin(bad_opc)) &&
                            (
                                stringp(xa_be_wasm_verify_bin(bad_unbal)) &&
                                (
                                    stringp(xa_be_wasm_verify_bin(bad_dupexp)) &&
                                    (
                                        stringp(xa_be_wasm_verify_bin(bad_oobexp)) &&
                                        (
                                            stringp(xa_be_wasm_verify_bin(bad_cust)) &&
                                            (
                                                stringp(xa_be_wasm_verify_bin(bad_oobcall)) &&
                                                (
                                                    stringp(xa_be_wasm_verify_bin(bad_loovf)) &&
                                                    (
                                                        stringp(xa_be_wasm_verify_bin(bad_dcnt)) &&
                                                        (
                                                            (xa_be_wasm_verify_bin_opts(has_rcall, None)).is_none() &&
                                                            (
                                                                stringp(xa_be_wasm_verify_bin_opts(has_rcall, map_put(HashMap::new(), "no-tail-call", true))) &&
                                                                (
                                                                    (xa_be_wasm_verify_bin_opts(has_simd, None)).is_none() &&
                                                                    (
                                                                        stringp(xa_be_wasm_verify_bin_opts(has_simd, map_put(HashMap::new(), "no-simd", true))) &&
                                                                        (
                                                                            (xa_be_wasm_verify_bin_opts(has_tag, None)).is_none() &&
                                                                            (
                                                                                stringp(xa_be_wasm_verify_bin_opts(has_tag, map_put(HashMap::new(), "no-eh", true))) &&
                                                                                (
                                                                                    stringp(alloca_rej) &&
                                                                                    (string_find(alloca_rej, "shadow-frame bytes exceeding target cap", 0) >= 0)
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

/// CLI self-test (`--call xa-be-wasm-verify-bin-selftest-cli`) verifying valid Wasm, 26 binary/feature mutants, and shadow-frame cap enforcement.
// !caps: (!io !try)
pub fn xa_be_wasm_verify_bin_selftest_cli() -> Val {
    let valid = vec![
        0,
        97,
        115,
        109,
        1,
        0,
        0,
        0,
        1,
        4,
        1,
        96,
        0,
        0,
        3,
        2,
        1,
        0,
        5,
        4,
        1,
        1,
        2,
        4,
        10,
        4,
        1,
        2,
        0,
        11,
        11,
        7,
        1,
        0,
        65,
        16,
        11,
        1,
        42
    ];
    let bad_magic = vec![0, 97, 115, 108, 1, 0, 0, 0];
    let bad_trunc = vec![0, 97, 115, 109, 1, 0, 0, 0, 1, 10, 1, 96];
    let bad_order = vec![0, 97, 115, 109, 1, 0, 0, 0, 3, 2, 1, 0, 1, 4, 1, 96, 0, 0];
    let bad_count = vec![0, 97, 115, 109, 1, 0, 0, 0, 1, 4, 1, 96, 0, 0, 3, 3, 2, 0, 0, 10, 4, 1, 2, 0, 11];
    let bad_end = vec![0, 97, 115, 109, 1, 0, 0, 0, 1, 4, 1, 96, 0, 0, 3, 2, 1, 0, 10, 4, 1, 2, 0, 1];
    let bad_mem = vec![0, 97, 115, 109, 1, 0, 0, 0, 5, 4, 1, 1, 8, 4];
    let bad_sleb5 = vec![
        0,
        97,
        115,
        109,
        1,
        0,
        0,
        0,
        5,
        4,
        1,
        1,
        2,
        4,
        11,
        11,
        1,
        0,
        65,
        255,
        255,
        255,
        255,
        64,
        11,
        1,
        42
    ];
    let bad_dmin = vec![0, 97, 115, 109, 1, 0, 0, 0, 5, 4, 1, 1, 1, 4, 11, 9, 1, 0, 65, 128, 128, 4, 11, 1, 42];
    let bad_ftrail = vec![0, 97, 115, 109, 1, 0, 0, 0, 1, 4, 1, 96, 0, 0, 3, 3, 1, 0, 99, 10, 4, 1, 2, 0, 11];
    let bad_ltype = vec![0, 97, 115, 109, 1, 0, 0, 0, 1, 4, 1, 96, 0, 0, 3, 2, 1, 0, 10, 6, 1, 4, 1, 1, 99, 11];
    let cap_def = xa_be_wasm_v_max_slots(map_put(HashMap::new(), "wo", HashMap::new()));
    let cap_cmp = xa_be_wasm_v_max_slots(map_put(HashMap::new(), "wo", map_put(HashMap::new(), "compact", true)));
    let pr_sh = xa_air_parse_mod(
        vec![
            sym("air-module"),
            sym("m"),
            vec![
                sym("func"),
                sym("live4"),
                vec![
                    vec![sym("a"), sym("val")],
                    vec![sym("b"), sym("val")],
                    vec![sym("c"), sym("val")],
                    vec![sym("d"), sym("val")]
                ],
                sym("->"),
                vec![sym("val")],
                vec![sym("attrs"), vec![sym("effects"), sym("alloc")]],
                vec![
                    sym("block"),
                    sym("entry"),
                    vec![
                        vec![sym("a"), sym("val")],
                        vec![sym("b"), sym("val")],
                        vec![sym("c"), sym("val")],
                        vec![sym("d"), sym("val")]
                    ],
                    vec![
                        sym("="),
                        vec![sym("r"), sym("val")],
                        vec![sym("call.rt"), vec![sym("sym"), sym("rt_b_cons")], sym("a"), sym("b")]
                    ],
                    vec![
                        sym("="),
                        vec![sym("r2"), sym("val")],
                        vec![sym("call.rt"), vec![sym("sym"), sym("rt_b_cons")], sym("r"), sym("c")]
                    ],
                    vec![
                        sym("="),
                        vec![sym("r3"), sym("val")],
                        vec![sym("call.rt"), vec![sym("sym"), sym("rt_b_cons")], sym("r2"), sym("d")]
                    ],
                    vec![sym("ret"), sym("r3")]
                ]
            ]
        ]
    );
    let fns_sh = (if al_truthy(&(xa_air_err_p(pr_sh))) { None } else { xa_air_mod_funcs(tail(pr_sh)) });
    let sh_rej = (if fns_sh.is_none() { None } else { xa_be_wasm_v_shadow_fns(fns_sh, 1) });
    let sh_ok = (if fns_sh.is_none() { "parse-err" } else { xa_be_wasm_v_shadow_fns(fns_sh, 2) });
    let irv_bad = xa_try(
        (|| {
            xa_be_wasm_verify_ir_mod(None, bad_end, map_put(HashMap::new(), "wo", HashMap::new()))
        })
    );
    let extra_ok = xa_be_wasm_v_selftest_extra();
    let ok = if xa_be_wasm_verify_bin(valid).is_none() {
        if stringp(xa_be_wasm_verify_bin(bad_magic)) {
            if stringp(xa_be_wasm_verify_bin(bad_trunc)) {
                if stringp(xa_be_wasm_verify_bin(bad_order)) {
                    if stringp(xa_be_wasm_verify_bin(bad_count)) {
                        if stringp(xa_be_wasm_verify_bin(bad_end)) {
                            if stringp(xa_be_wasm_verify_bin(bad_mem)) {
                                if stringp(xa_be_wasm_verify_bin(bad_sleb5)) {
                                    if stringp(xa_be_wasm_verify_bin(bad_dmin)) {
                                        if stringp(xa_be_wasm_verify_bin(bad_ftrail)) {
                                            if stringp(xa_be_wasm_verify_bin(bad_ltype)) {
                                                if (cap_cmp < cap_def) {
                                                    if stringp(sh_rej) {
                                                        if (string_find(sh_rej, "shadow slots exceeding target cap", 0) >= 0) {
                                                            if sh_ok.is_none() {
                                                                (if al_eq(al_at(irv_bad, 0), sym("err")) { extra_ok } else { None })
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
    if al_truthy(&(ok)) {
        print("[PASS] xa-be-wasm-verify-bin positive + 26 binary/feature mutants + shadow-frame cap reject/fallback");
        0
    } else {
        print(
            concat("[FAIL] xa-be-wasm-verify-bin self-test failed: ", format_sexp(
                vec![
                    sym("v"),
                    xa_be_wasm_verify_bin(valid),
                    sym("dmin"),
                    xa_be_wasm_verify_bin(bad_dmin),
                    sym("sleb"),
                    xa_be_wasm_verify_bin(bad_sleb5),
                    sym("ft"),
                    xa_be_wasm_verify_bin(bad_ftrail),
                    sym("lt"),
                    xa_be_wasm_verify_bin(bad_ltype),
                    sym("pr"),
                    head(pr_sh),
                    sym("rej"),
                    sh_rej,
                    sym("ok"),
                    sh_ok,
                    sym("irv"),
                    irv_bad,
                    sym("extra"),
                    extra_ok
                ]
            ))
        );
        1
    }
}

/// Add all peers of `u` in `xs` (except `u` itself) to interference adjacency set `adj[u]`.
pub fn xa_be_wasm_adj_peers(u: Val, xs: Val, s: Val) -> Val {
    if xs.is_none() {
        s
    } else if (head(xs) == u) {
        xa_be_wasm_adj_peers(u, tail(xs), s)
    } else {
        xa_be_wasm_adj_peers(u, tail(xs), map_put(s, head(xs), true))
    }
}

/// Record pairwise interference among every `val` name in one safepoint `across` set `xs`.
pub fn xa_be_wasm_adj_set(rem: Val, xs: Val, adj: Val) -> Val {
    if rem.is_none() {
        adj
    } else {
        let u = head(rem);
        let cur = {
            let v = adj.get(u);
            if v.is_none() {
                HashMap::new()
            } else {
                v
            }
        };
        xa_be_wasm_adj_set(tail(rem), xs, map_put(adj, u, xa_be_wasm_adj_peers(u, xs, cur)))
    }
}

/// Build the complete safepoint interference graph `val-name -> neighbor-set` over all `across` sets.
pub fn xa_be_wasm_build_adj(keys: Val, across: Val, adj: Val) -> Val {
    if keys.is_none() {
        adj
    } else {
        let xs = across.get(head(keys));
        xa_be_wasm_build_adj(tail(keys), across, xa_be_wasm_adj_set(xs, xs, adj))
    }
}

/// Collect the set of shadow slot indices already assigned to any interfering neighbor in `nbrs`.
pub fn xa_be_wasm_used_colors(nbrs: Val, m: Val, used: Val) -> Val {
    if nbrs.is_none() {
        used
    } else {
        let c = m.get(head(nbrs));
        xa_be_wasm_used_colors(tail(nbrs), m, (if c.is_none() { used } else { map_put(used, c, true) }))
    }
}

/// Find the smallest non-negative shadow slot index absent from `used`.
pub fn xa_be_wasm_first_free_color(c: Val, used: Val) -> Val {
    if used.get(c).is_none() {
        c
    } else {
        xa_be_wasm_first_free_color(al_wrap((c + 1)), used)
    }
}

/// Greedily color all unassigned `val` names in `names` using interference graph `adj` starting at `base`, preserving pre-assigned entries in `m`.
pub fn xa_be_wasm_color_loop(names: Val, adj: Val, m: Val, base: Val, k: Val) -> Val {
    if names.is_none() {
        cons(m, k)
    } else if (!m.get(head(names)).is_none()) {
        xa_be_wasm_color_loop(tail(names), adj, m, base, k)
    } else {
        let u = head(names);
        let nbrs = {
            let v = adj.get(u);
            if v.is_none() {
                None
            } else {
                map_keys(v)
            }
        };
        let used = xa_be_wasm_used_colors(nbrs, m, HashMap::new());
        let c = xa_be_wasm_first_free_color(base, used);
        let k1 = (if (c >= k) { al_wrap((c + 1)) } else { k });
        xa_be_wasm_color_loop(tail(names), adj, map_put(m, u, c), base, k1)
    }
}

/// Build map `slot-idx -> owner-val-name` for all variables in safepoint `xs`.
pub fn xa_be_wasm_ssync_owners(xs: Val, slots: Val, m: Val) -> Val {
    if xs.is_none() {
        m
    } else {
        let sl = slots.get(head(xs));
        xa_be_wasm_ssync_owners(tail(xs), slots, (if sl.is_none() { m } else { map_put(m, sl, head(xs)) }))
    }
}

/// Drop any variable `u` in `ks` whose shadow slot is overwritten by a different variable in `owners`.
pub fn xa_be_wasm_ssync_kill_clob(ks: Val, s: Val, slots: Val, owners: Val) -> Val {
    if ks.is_none() {
        s
    } else {
        let u = head(ks);
        let sl = slots.get(u);
        let ow = (if sl.is_none() { None } else { owners.get(sl) });
        xa_be_wasm_ssync_kill_clob(tail(ks), (if ((!ow.is_none()) && (!(ow == u))) { map_del(s, u) } else { s }), slots, owners)
    }
}

/// CLI self-test (`--call xa-be-wasm-slot-compact-selftest-cli`) verifying shadow-slot interference coloring,
/// same-slot `ssync` invalidation, `--wasm-stack-size` bounds, and XIF1 `raw-f64-v2`/`raw-mv` `abi-entry` parity.
// !caps: !io
pub fn xa_be_wasm_slot_compact_selftest_cli() -> Val {
    let seq_ac = {
        let __th_1 = HashMap::new();
        let __th_2 = xa_be_wasm_mput(1, vec!["v0"], __th_1);
        let __th_3 = xa_be_wasm_mput(2, vec!["v1"], __th_2);
        let __th_4 = xa_be_wasm_mput(3, vec!["v2"], __th_3);
        let __th_5 = xa_be_wasm_mput(4, vec!["v3"], __th_4);
        let __th_6 = xa_be_wasm_mput(5, vec!["v4"], __th_5);
        let __th_7 = xa_be_wasm_mput(6, vec!["v5"], __th_6);
        let __th_8 = xa_be_wasm_mput(7, vec!["v6"], __th_7);
        let __th_9 = xa_be_wasm_mput(8, vec!["v7"], __th_8);
        let __th_10 = xa_be_wasm_mput(9, vec!["v8"], __th_9);
        xa_be_wasm_mput(10, vec!["v9"], __th_10)
    };
    let r_seq = xa_be_wasm_assign_slots(map_keys(seq_ac), seq_ac, HashMap::new(), 0);
    let sim_ac = map_put(map_put(HashMap::new(), 1, vec!["a", "b", "c", "d"]), 2, vec!["b", "e"]);
    let r_sim = xa_be_wasm_assign_slots(map_keys(sim_ac), sim_ac, HashMap::new(), 0);
    let sl_sim = head(r_sim);
    let sl_sh = map_put(map_put(map_put(HashMap::new(), "v0", 0), "v1", 0), "v2", 1);
    let s_init = map_put(map_put(HashMap::new(), "v0", true), "v2", true);
    let ac_sp = map_put(HashMap::new(), 5, vec!["v1"]);
    let fake_call = xa_air_mk_inst(None, "call.rt", vec![vec![sym("imm-sym"), "rt_b_cons"]], None, None, None);
    let fake_alloc = xa_air_mk_inst(None, "l.alloc", vec![vec![sym("imm-i"), 16]], None, None, None);
    let s_after_call = xa_be_wasm_ssync_step(fake_call, 5, s_init, ac_sp, sl_sh);
    let s_after_alloc = xa_be_wasm_ssync_step(fake_alloc, 5, s_init, ac_sp, sl_sh);
    let hi_512 = xa_be_wasm_shadow_hi(map_put(HashMap::new(), "wo", map_put(HashMap::new(), "stack-kib", 512)));
    let hi_2048 = xa_be_wasm_shadow_hi(map_put(HashMap::new(), "wo", map_put(HashMap::new(), "stack-kib", 2048)));
    let obj = "0000000000000000000000000000000000000000000000000000000000000000";
    let e_v2 = xa_xif_abi_entry_mk(
        "k10",
        "m1",
        "raw-f64-v2",
        vec![
            sym("f64"),
            sym("f64"),
            sym("f64"),
            sym("f64"),
            sym("f64"),
            sym("f64"),
            sym("f64"),
            sym("f64"),
            sym("f64"),
            sym("f64")
        ],
        vec![sym("f64")],
        None,
        "x86_64-linux",
        "o2",
        obj
    );
    let e_mv = xa_xif_abi_entry_mk(
        "pair2",
        "m1",
        "raw-mv",
        vec![sym("i64"), sym("i64")],
        vec![sym("i64"), sym("i64")],
        None,
        "aarch64-linux",
        "o2",
        obj
    );
    let e_bad = xa_xif_abi_entry_mk(
        "badk",
        "m1",
        "bogus-abi",
        vec![sym("val")],
        vec![sym("val")],
        None,
        "x86_64-linux",
        "o2",
        obj
    );
    let e_bad_mv = xa_xif_abi_entry_mk(
        "badmv",
        "m1",
        "raw-mv",
        vec![sym("i64")],
        vec![sym("i64")],
        None,
        "aarch64-linux",
        "o2",
        obj
    );
    let e_bad_v2 = xa_xif_abi_entry_mk(
        "badv2",
        "m1",
        "raw-f64-v2",
        vec![sym("val"), sym("val")],
        vec![sym("val")],
        None,
        "x86_64-linux",
        "o2",
        obj
    );
    let ok = if (tail(r_seq) == 1) {
        if (tail(r_sim) == 4) {
            if (!(sl_sim.get("a") == sl_sim.get("b"))) {
                if (!(sl_sim.get("b") == sl_sim.get("e"))) {
                    if s_after_call.get("v0").is_none() {
                        if (!s_after_call.get("v1").is_none()) {
                            if (!s_after_call.get("v2").is_none()) {
                                if s_after_alloc.get("v0").is_none() {
                                    if s_after_alloc.get("v1").is_none() {
                                        if (!s_after_alloc.get("v2").is_none()) {
                                            if (hi_512 == al_wrap((xa_be_wasm_shadow_lo() + al_wrap((512 * 1024))))) {
                                                if (hi_2048 == al_wrap((xa_be_wasm_shadow_lo() + al_wrap((2048 * 1024))))) {
                                                    if al_truthy(&(xa_xif_abi_entry_valid_p(e_v2))) {
                                                        if al_truthy(&(xa_xif_abi_entry_valid_p(e_mv))) {
                                                            (
                                                                (!al_truthy(&(xa_xif_abi_entry_valid_p(e_bad)))) &&
                                                                (
                                                                    (!al_truthy(&(xa_xif_abi_entry_valid_p(e_bad_mv)))) &&
                                                                    (!al_truthy(&(xa_xif_abi_entry_valid_p(e_bad_v2))))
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
    } else {
        None
    };
    if al_truthy(&(ok)) {
        print("[PASS] Wasm32 slot compaction (10->1, 4->4), ssync kill, stack-kib & XIF1 raw-f64-v2/raw-mv");
        0
    } else {
        print("[FAIL] xa-be-wasm-slot-compact-selftest-cli failed");
        1
    }
}

