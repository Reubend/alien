// [Alien pure view (rust) | 46 fns, 0 structs | 0 effectful]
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
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Whether an AIR type is a vector wider than 16 bytes (a 256-bit AVX value).
pub fn xa_be_x64_wide_ty_p(ty: Val) -> Val {
    (xa_be_x64_v_bytes(ty) > 16)
}

/// Whether any operand is a 256-bit vector: an `imm-type` payload, or a variable whose declared type is one.
pub fn xa_be_x64_wide_ops_p(ops: Val, valtbl: Val) -> Val {
    if (!pairp(ops)) {
        None
    } else if al_truthy(&({
        let op = head(ops);
        if pairp(op) {
            al_or(
                if al_eq(xa_air_v_op_tag(op), sym("imm-type")) {
                    xa_be_x64_wide_ty_p(xa_air_v_op_arg1(op))
                } else {
                    None
                },
                || if al_eq(xa_air_v_op_tag(op), sym("var")) {
                    xa_be_x64_wide_ty_p(xa_air_v_op_type(op, valtbl))
                } else {
                    None
                }
            )
        } else {
            None
        }
    })) {
        true
    } else {
        xa_be_x64_wide_ops_p(tail(ops), valtbl)
    }
}

/// Whether any parameter entry has a 256-bit vector type.
pub fn xa_be_x64_wide_params_p(ps: Val) -> Val {
    if (!pairp(ps)) {
        None
    } else if al_truthy(&(xa_be_x64_wide_ty_p(xa_air_v_param_type(head(ps))))) {
        true
    } else {
        xa_be_x64_wide_params_p(tail(ps))
    }
}

/// Whether any type of a list is a 256-bit vector.
pub fn xa_be_x64_wide_tys_p(ts: Val) -> Val {
    if (!pairp(ts)) {
        None
    } else if al_truthy(&(xa_be_x64_wide_ty_p(head(ts)))) {
        true
    } else {
        xa_be_x64_wide_tys_p(tail(ts))
    }
}

/// Whether any (name type) destination has a 256-bit vector type.
pub fn xa_be_x64_wide_dsts_p(ds: Val) -> Val {
    if (!pairp(ds)) {
        None
    } else if al_truthy(&(xa_be_x64_wide_ty_p(xa_air_v_dst_type(head(ds))))) {
        true
    } else {
        xa_be_x64_wide_dsts_p(tail(ds))
    }
}

/// Whether an AIR-L instruction op transfers values through the call ABI (arguments in registers or gs:[512..]).
pub fn xa_be_x64_call_op_p(opstr: Val) -> Val {
    (
        (opstr == "call") ||
        (
            (opstr == "call.u") ||
            (
                (opstr == "call.rt") ||
                (
                    (opstr == "call.clo") ||
                    ((opstr == "call.ext") || ((opstr == "call.ext.raw") || (opstr == "h.mv.call")))
                )
            )
        )
    )
}

/// Names the first place where air-fn would pass a 256-bit vector across a function boundary (a parameter, a return
/// type, a call argument or result, a tail-call or return operand), or returns nil. The SysV parameter, return and
/// overflow-slot lowering moves at most 128 bits per SIMD value, so such code fails closed (256-bit values are
/// leaf-local: register-resident inside one function, crossing only block edges).
pub fn xa_be_x64_wide_abi_site(air_fn: Val) -> Val {
    let valtbl = xa_air_fn_valtbl(air_fn);
    let blks = xa_air_fn_blocks(air_fn);
    if al_truthy(&(xa_be_x64_wide_params_p(xa_air_fn_params(air_fn)))) {
        "a parameter"
    } else if al_truthy(&(xa_be_x64_wide_tys_p(xa_air_fn_rets(air_fn)))) {
        "a return value"
    } else {
        xa_be_x64_wide_abi_blks(blks, 0, xa_air_v_nblks(blks), valtbl)
    }
}

/// Scans blocks b..nb-1 for a call, tail-call or return that would carry a 256-bit vector; returns its description.
pub fn xa_be_x64_wide_abi_blks(blks: Val, b: Val, nb: Val, valtbl: Val) -> Val {
    if (b >= nb) {
        None
    } else {
        let blk = xa_air_v_blk_at(blks, b);
        let insts = xa_air_blk_insts(blk);
        let hit = xa_be_x64_wide_abi_insts(insts, 0, xa_air_v_ninsts(insts), valtbl);
        let tm = xa_air_blk_term(blk);
        let top = (if (!tm.is_none()) { xa_air_term_op(tm).to_string() } else { "" });
        if (!hit.is_none()) {
            hit
        } else if (((top == "ret") || al_truthy(&(xa_air_v_tailcall_op_p(top)))) &&
            al_truthy(&(xa_be_x64_wide_ops_p(xa_air_term_args(tm), valtbl)))) {
            concat("a ", concat(top, " operand"))
        } else {
            xa_be_x64_wide_abi_blks(blks, al_wrap((b + 1)), nb, valtbl)
        }
    }
}

/// Scans instructions i..n-1 for a call whose argument or result is a 256-bit vector; returns its description.
pub fn xa_be_x64_wide_abi_insts(insts: Val, i: Val, n: Val, valtbl: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let opstr = xa_air_inst_op(ins).to_string();
        if (al_truthy(&(xa_be_x64_call_op_p(opstr))) &&
            (al_truthy(&(xa_be_x64_wide_dsts_p(xa_air_inst_dsts(ins)))) ||
                al_truthy(&(xa_be_x64_wide_ops_p(xa_air_inst_args(ins), valtbl))))) {
            concat("a ", concat(opstr, " argument or result"))
        } else {
            xa_be_x64_wide_abi_insts(insts, al_wrap((i + 1)), n, valtbl)
        }
    }
}

/// Check whether an `l.cas` AIR-L instruction operates on a full 64-bit word (not sub-64-bit).
pub fn xa_be_x64_cas64_p(ins: Val) -> Val {
    let args = xa_air_inst_args(ins);
    let dsts = xa_air_inst_dsts(ins);
    let has_ty = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
    let mty = (if al_truthy(&(has_ty)) { xa_air_v_op_arg1(head(args)).to_string() } else { (if pairp(dsts) { xa_air_v_dst_type(head(dsts)).to_string() } else { "i64" }) });
    (!((mty == "b1") || (mty == "i8") || (mty == "i16") || (mty == "i32") || (mty == "f32")))
}

/// Emit a 64-bit `lock cmpxchg` and store the previous value to `d0-xloc`, leaving ZF=1 on success.
/// Uses direct `[base+off]` addressing and avoids `tmp0` temp-save spills when `base`/`new` are in non-RAX GPRs.
pub fn xa_be_x64_emit_cas64_core(d0_xloc: Val, op_base: Val, op_off: Val, op_old: Val, op_new: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let bg = if al_eq(xa_air_v_op_tag(op_base), sym("var")) {
        xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_base), loc_map, vmap, fr))
    } else {
        -1
    };
    let off_imm = if (al_eq(xa_air_v_op_tag(op_off), sym("imm-i")) &&
            al_truthy(&(xa_be_x64_i32_fits(xa_air_v_op_arg1(op_off))))) {
        xa_air_v_op_arg1(op_off)
    } else {
        None
    };
    let ng = if al_eq(xa_air_v_op_tag(op_new), sym("var")) {
        xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_new), loc_map, vmap, fr))
    } else {
        -1
    };
    let direct_base_p = (
        (bg >= 0) &&
        (
            (!(bg == 0)) &&
            (
                (!(bg == 4)) &&
                ((!(bg == 5)) && ((!(bg == 11)) && ((!(bg == 12)) && ((!(bg == 13)) && (!off_imm.is_none())))))
            )
        )
    );
    let direct_new_p = ((ng >= 0) && ((!(ng == 0)) && (!(ng == 11))));
    if (al_truthy(&(direct_base_p)) && al_truthy(&(direct_new_p))) {
        let __th_1 = st;
        let __th_2 = xa_be_x64_load_op_gpr(op_old, 0, loc_map, vmap, fr, None, data_map, __th_1);
        let __th_3 = xa_be_x64_emit(vec![74, bg, off_imm, ng], __th_2);
        xa_be_x64_store_gpr(d0_xloc, 0, __th_3)
    } else if al_truthy(&(direct_base_p)) {
        let __th_1 = st;
        let __th_2 = xa_be_x64_load_op_gpr(op_new, 11, loc_map, vmap, fr, None, data_map, __th_1);
        let __th_3 = xa_be_x64_load_op_gpr(op_old, 0, loc_map, vmap, fr, None, data_map, __th_2);
        let __th_4 = xa_be_x64_emit(vec![74, bg, off_imm, 11], __th_3);
        xa_be_x64_store_gpr(d0_xloc, 0, __th_4)
    } else if al_truthy(&(direct_new_p)) {
        let __th_1 = st;
        let __th_2 = xa_be_x64_emit_addr_add(11, op_base, op_off, loc_map, vmap, fr, data_map, __th_1);
        let __th_3 = xa_be_x64_load_op_gpr(op_old, 0, loc_map, vmap, fr, None, data_map, __th_2);
        let __th_4 = xa_be_x64_emit(vec![74, 11, 0, ng], __th_3);
        xa_be_x64_store_gpr(d0_xloc, 0, __th_4)
    } else {
        let og = if al_eq(xa_air_v_op_tag(op_old), sym("var")) {
            xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_old), loc_map, vmap, fr))
        } else {
            -1
        };
        let t0 = xa_be_x64_pick_gpr_temp((if (og >= 0) { vec![0, og] } else { vec![0] }));
        let tmp0 = xa_be_x64_fr_tmp0(fr);
        let __th_1 = st;
        let __th_2 = xa_be_x64_emit(vec![3, 5, tmp0, t0], __th_1);
        let __th_3 = xa_be_x64_emit_addr_add(11, op_base, op_off, loc_map, vmap, fr, data_map, __th_2);
        let __th_4 = xa_be_x64_load_op_gpr(op_new, t0, loc_map, vmap, fr, None, data_map, __th_3);
        let __th_5 = xa_be_x64_load_op_gpr(op_old, 0, loc_map, vmap, fr, None, data_map, __th_4);
        let __th_6 = xa_be_x64_emit(vec![74, 11, 0, t0], __th_5);
        let __th_7 = xa_be_x64_emit(vec![2, t0, 5, tmp0], __th_6);
        xa_be_x64_store_gpr(d0_xloc, 0, __th_7)
    }
}

/// Lower a single instruction for callers that do not already have its decoded opcode.
pub fn xa_be_x64_lower_inst(ins: Val, ipos: Val, air_fn: Val, ctx: Val, st: Val) -> Val {
    let op0 = xa_air_inst_op(ins);
    let opstr = (if stringp(op0) { op0 } else { op0.to_string() });
    let n = opstr.len();
    let c0 = (if (n > 0) { al_at(opstr, 0) } else { 0 });
    let c2 = (if (n > 2) { al_at(opstr, 2) } else { 0 });
    xa_be_x64_lower_inst_op(ins, ipos, air_fn, ctx, st, opstr, c0, c2)
}

/// Dispatch on the first opcode byte without re-reading the AIR instruction in the block hot loop.
pub fn xa_be_x64_lower_inst_op(ins: Val, ipos: Val, air_fn: Val, ctx: Vec<Val>, st: Val, opstr: Val, c0: Val, c2: Val) -> Val {
    let args = xa_air_inst_args(ins);
    let dsts = xa_air_inst_dsts(ins);
    let data_map = ctx[1];
    let loc_map = ctx[2];
    let vmap = ctx[3];
    let fr = ctx[4];
    let valtbl = xa_air_fn_valtbl(air_fn);
    let has_d0 = pairp(dsts);
    let d0 = (if al_truthy(&(has_d0)) { head(dsts) } else { None });
    let d0_ty = (if al_truthy(&(has_d0)) { xa_air_v_dst_type(d0) } else { "val" });
    let d0_xloc = if al_truthy(&(has_d0)) {
        xa_be_x64_vreg_loc(xa_air_v_dst_name(d0), loc_map, vmap, fr)
    } else {
        None
    };
    if (c0 == 99) {
        xa_be_x64_lower_inst_op_c(
            ins,
            ipos,
            air_fn,
            ctx,
            st,
            opstr,
            c0,
            c2,
            args,
            dsts,
            data_map,
            loc_map,
            vmap,
            fr,
            valtbl,
            has_d0,
            d0,
            d0_ty,
            d0_xloc
        )
    } else if (c0 == 104) {
        xa_be_x64_lower_inst_op_h(ins, ipos, air_fn, ctx, st, opstr, c0, c2, args, dsts, data_map, loc_map, vmap, fr, valtbl, has_d0, d0, d0_ty, d0_xloc)
    } else if (c0 == 118) {
        xa_be_x64_lower_inst_op_v(ins, ipos, air_fn, ctx, st, opstr, c0, c2, args, dsts, data_map, loc_map, vmap, fr, valtbl, has_d0, d0, d0_ty, d0_xloc)
    } else if (c0 == 108) {
        match c2 {
            108 => {
                xa_be_x64_lower_inst_op_ll(ins, ipos, air_fn, ctx, st, opstr, c0, c2, args, dsts, data_map, loc_map, vmap, fr, valtbl, has_d0, d0, d0_ty, d0_xloc)
            }
            97 => {
                xa_be_x64_lower_inst_op_la(ins, ipos, air_fn, ctx, st, opstr, c0, c2, args, dsts, data_map, loc_map, vmap, fr, valtbl, has_d0, d0, d0_ty, d0_xloc)
            }
            115 => {
                xa_be_x64_lower_inst_op_ls(ins, ipos, air_fn, ctx, st, opstr, c0, c2, args, dsts, data_map, loc_map, vmap, fr, valtbl, has_d0, d0, d0_ty, d0_xloc)
            }
            118 => {
                if ((opstr == "l.val.bits") || (opstr == "l.val.from.i64")) {
                    xa_be_x64_move_op_to_xloc(d0_xloc, head(args), loc_map, vmap, fr, None, data_map, st)
                } else {
                    panic!("{}", concat("Unsupported AIR-L instruction in xa_be_x64: ", opstr));
                }
            }
            116 => {
                xa_be_x64_lower_inst_op_lt(ins, ipos, air_fn, ctx, st, opstr, c0, c2, args, dsts, data_map, loc_map, vmap, fr, valtbl, has_d0, d0, d0_ty, d0_xloc)
            }
            101 => {
                if (opstr == "l.eq") {
                    xa_be_x64_emit_cmp_b1("e", d0_xloc, nth(0, args), nth(1, args), loc_map, vmap, fr, data_map, st)
                } else {
                    panic!("{}", concat("Unsupported AIR-L instruction in xa_be_x64: ", opstr));
                }
            }
            110 => {
                xa_be_x64_lower_inst_op_ln(ins, ipos, air_fn, ctx, st, opstr, c0, c2, args, dsts, data_map, loc_map, vmap, fr, valtbl, has_d0, d0, d0_ty, d0_xloc)
            }
            112 => {
                xa_be_x64_lower_inst_op_lp(ins, ipos, air_fn, ctx, st, opstr, c0, c2, args, dsts, data_map, loc_map, vmap, fr, valtbl, has_d0, d0, d0_ty, d0_xloc)
            }
            103 => {
                if (opstr == "l.gt") {
                    xa_be_x64_emit_cmp_b1("g", d0_xloc, nth(0, args), nth(1, args), loc_map, vmap, fr, data_map, st)
                } else if (opstr == "l.ge") {
                    xa_be_x64_emit_cmp_b1("ge", d0_xloc, nth(0, args), nth(1, args), loc_map, vmap, fr, data_map, st)
                } else {
                    panic!("{}", concat("Unsupported AIR-L instruction in xa_be_x64: ", opstr));
                }
            }
            117 => {
                xa_be_x64_lower_inst_op_lu(ins, ipos, air_fn, ctx, st, opstr, c0, c2, args, dsts, data_map, loc_map, vmap, fr, valtbl, has_d0, d0, d0_ty, d0_xloc)
            }
            122 => {
                xa_be_x64_lower_inst_op_lz(ins, ipos, air_fn, ctx, st, opstr, c0, c2, args, dsts, data_map, loc_map, vmap, fr, valtbl, has_d0, d0, d0_ty, d0_xloc)
            }
            111 => {
                if (opstr == "l.or") {
                    xa_be_x64_emit_alu_gpr(
                        25,
                        32,
                        d0_xloc,
                        nth(0, args),
                        nth(1, args),
                        d0_ty.to_string(),
                        loc_map,
                        vmap,
                        fr,
                        data_map,
                        st
                    )
                } else {
                    panic!("{}", concat("Unsupported AIR-L instruction in xa_be_x64: ", opstr));
                }
            }
            120 => {
                xa_be_x64_lower_inst_op_lx(ins, ipos, air_fn, ctx, st, opstr, c0, c2, args, dsts, data_map, loc_map, vmap, fr, valtbl, has_d0, d0, d0_ty, d0_xloc)
            }
            109 => {
                xa_be_x64_lower_inst_op_lm(ins, ipos, air_fn, ctx, st, opstr, c0, c2, args, dsts, data_map, loc_map, vmap, fr, valtbl, has_d0, d0, d0_ty, d0_xloc)
            }
            102 => {
                xa_be_x64_lower_inst_op_lf(ins, ipos, air_fn, ctx, st, opstr, c0, c2, args, dsts, data_map, loc_map, vmap, fr, valtbl, has_d0, d0, d0_ty, d0_xloc)
            }
            99 => {
                xa_be_x64_lower_inst_op_lc(ins, ipos, air_fn, ctx, st, opstr, c0, c2, args, dsts, data_map, loc_map, vmap, fr, valtbl, has_d0, d0, d0_ty, d0_xloc)
            }
            104 => {
                if (opstr == "l.hp.get") {
                    xa_be_x64_store_gpr(d0_xloc, 12, st)
                } else if (opstr == "l.hp.set") {
                    xa_be_x64_load_op_gpr(head(args), 12, loc_map, vmap, fr, None, data_map, st)
                } else if (opstr == "l.hl.get") {
                    xa_be_x64_store_gpr(d0_xloc, 13, st)
                } else if (opstr == "l.hl.set") {
                    xa_be_x64_load_op_gpr(head(args), 13, loc_map, vmap, fr, None, data_map, st)
                } else {
                    panic!("{}", concat("Unsupported AIR-L instruction in xa_be_x64: ", opstr));
                }
            }
            105 => {
                if (opstr == "l.i64.to.ptr") {
                    xa_be_x64_move_op_to_xloc(d0_xloc, head(args), loc_map, vmap, fr, None, data_map, st)
                } else if (opstr == "l.icache.flush") {
                    st
                } else if (opstr == "l.isa") {
                    xa_be_x64_lower_isa(ins, dsts, args, loc_map, vmap, fr, data_map, st)
                } else {
                    panic!("{}", concat("Unsupported AIR-L instruction in xa_be_x64: ", opstr));
                }
            }
            98 => {
                xa_be_x64_lower_inst_op_lb(ins, ipos, air_fn, ctx, st, opstr, c0, c2, args, dsts, data_map, loc_map, vmap, fr, valtbl, has_d0, d0, d0_ty, d0_xloc)
            }
            114 => {
                xa_be_x64_lower_inst_op_lr(ins, ipos, air_fn, ctx, st, opstr, c0, c2, args, dsts, data_map, loc_map, vmap, fr, valtbl, has_d0, d0, d0_ty, d0_xloc)
            }
            _ => {
                panic!("{}", concat("Unsupported AIR-L instruction in xa_be_x64: ", opstr));
            }
        }
    } else {
        panic!("{}", concat("Unsupported AIR-L instruction in xa_be_x64: ", opstr));
    }
}

/// Map a symbolic Linux x86-64 syscall name (read, mmap, statx, close_range, etc.) to its ABI syscall number.
pub fn xa_be_x64_sys_num(sname: Val) -> Val {
    if (sname == "read") {
        0
    } else if (sname == "write") {
        1
    } else if (sname == "open") {
        2
    } else if (sname == "close") {
        3
    } else if (sname == "stat") {
        4
    } else if (sname == "fstat") {
        5
    } else if (sname == "lstat") {
        6
    } else if (sname == "poll") {
        7
    } else if (sname == "lseek") {
        8
    } else if (sname == "mmap") {
        9
    } else if (sname == "mprotect") {
        10
    } else if (sname == "munmap") {
        11
    } else if (sname == "madvise") {
        28
    } else if (sname == "mlock") {
        149
    } else if (sname == "brk") {
        12
    } else if (sname == "rt_sigaction") {
        13
    } else if (sname == "ioctl") {
        16
    } else if (sname == "pread64") {
        17
    } else if (sname == "pwrite64") {
        18
    } else if (sname == "pipe") {
        22
    } else if (sname == "sched_yield") {
        24
    } else if (sname == "dup") {
        32
    } else if (sname == "dup2") {
        33
    } else if (sname == "nanosleep") {
        35
    } else if (sname == "getpid") {
        39
    } else if (sname == "socket") {
        41
    } else if (sname == "connect") {
        42
    } else if (sname == "accept") {
        43
    } else if (sname == "sendto") {
        44
    } else if (sname == "recvfrom") {
        45
    } else if (sname == "shutdown") {
        48
    } else if (sname == "bind") {
        49
    } else if (sname == "listen") {
        50
    } else if (sname == "setsockopt") {
        54
    } else if (sname == "getsockopt") {
        55
    } else if (sname == "clone") {
        56
    } else if (sname == "fork") {
        57
    } else if (sname == "execve") {
        59
    } else if (sname == "exit") {
        60
    } else if (sname == "wait4") {
        61
    } else if (sname == "kill") {
        62
    } else if (sname == "fcntl") {
        72
    } else if (sname == "flock") {
        73
    } else if (sname == "fsync") {
        74
    } else if (sname == "fdatasync") {
        75
    } else if (sname == "io_uring_setup") {
        425
    } else if (sname == "io_uring_enter") {
        426
    } else if (sname == "ftruncate") {
        77
    } else if (sname == "fallocate") {
        285
    } else if (sname == "getcwd") {
        79
    } else if (sname == "chdir") {
        80
    } else if (sname == "rename") {
        82
    } else if (sname == "mkdir") {
        83
    } else if (sname == "rmdir") {
        84
    } else if (sname == "unlink") {
        87
    } else if (sname == "readlink") {
        89
    } else if (sname == "chmod") {
        90
    } else if (sname == "fchmod") {
        91
    } else if (sname == "umask") {
        95
    } else if (sname == "getrlimit") {
        97
    } else if (sname == "getuid") {
        102
    } else if (sname == "getgid") {
        104
    } else if (sname == "geteuid") {
        107
    } else if (sname == "getegid") {
        108
    } else if (sname == "setpgid") {
        109
    } else if (sname == "waitid") {
        247
    } else if (sname == "getppid") {
        110
    } else if (sname == "prctl") {
        157
    } else if (sname == "arch_prctl") {
        158
    } else if (sname == "gettid") {
        186
    } else if (sname == "futex") {
        202
    } else if (sname == "getdents64") {
        217
    } else if (sname == "clock_gettime") {
        228
    } else if (sname == "exit_group") {
        231
    } else if (sname == "openat") {
        257
    } else if (sname == "mkdirat") {
        258
    } else if (sname == "newfstatat") {
        262
    } else if (sname == "unlinkat") {
        263
    } else if (sname == "renameat") {
        264
    } else if (sname == "readlinkat") {
        267
    } else if (sname == "fchmodat") {
        268
    } else if (sname == "ppoll") {
        271
    } else if (sname == "accept4") {
        288
    } else if (sname == "dup3") {
        292
    } else if (sname == "pipe2") {
        293
    } else if (sname == "prlimit64") {
        302
    } else if (sname == "renameat2") {
        316
    } else if (sname == "seccomp") {
        317
    } else if (sname == "getrandom") {
        318
    } else if (sname == "statx") {
        332
    } else if (sname == "close_range") {
        436
    } else {
        None
    }
}

/// `l.r*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
pub fn xa_be_x64_lower_inst_op_lr(ins: Val, ipos: Val, air_fn: Val, ctx: Val, st: Val, opstr: Val, c0: Val, c2: Val, args: Val, dsts: Val, data_map: Val, loc_map: Val, vmap: Val, fr: Val, valtbl: Val, has_d0: Val, d0: Val, d0_ty: Val, d0_xloc: Val) -> Val {
    if (opstr == "l.rotr32") {
        let dg = xa_be_x64_op_gpr_id(d0_xloc);
        let r_d = (if ((dg >= 0) && (!(dg == 1))) { dg } else { 11 });
        let dty = d0_ty.to_string();
        let wrap_ty = (if (dty == "i32") { "i32" } else { "i64" });
        if al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) {
            let ri = (if (dg >= 0) { dg } else { 11 });
            let __th_1 = st;
            let __th_2 = xa_be_x64_load_op_gpr(nth(0, args), ri, loc_map, vmap, fr, None, data_map, __th_1);
            let __th_3 = xa_be_x64_emit(vec![137, ri, al_mod(xa_air_v_op_arg1(nth(1, args)), 32)], __th_2);
            let __th_4 = xa_be_x64_wrap_reg_width(ri, wrap_ty, true, __th_3);
            xa_be_x64_store_gpr(d0_xloc, ri, __th_4)
        } else {
            let a_xloc = if al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) {
                xa_be_x64_vreg_loc(xa_air_v_op_arg1(nth(0, args)), loc_map, vmap, fr)
            } else {
                None
            };
            let b_xloc = if al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) {
                xa_be_x64_vreg_loc(xa_air_v_op_arg1(nth(1, args)), loc_map, vmap, fr)
            } else {
                None
            };
            let ag = (if a_xloc.is_none() { -1 } else { xa_be_x64_op_gpr_id(a_xloc) });
            let bg = (if b_xloc.is_none() { -1 } else { xa_be_x64_op_gpr_id(b_xloc) });
            let f0 = (if (bg >= 0) { vec![r_d, 1, bg] } else { vec![r_d, 1] });
            let forb = (if (ag >= 0) { cons(ag, f0) } else { f0 });
            let t0 = xa_be_x64_pick_gpr_temp(forb);
            let tmp0 = xa_be_x64_fr_tmp0(fr);
            let tmp1 = xa_be_x64_fr_tmp1(fr);
            let need_save_rcx = (!(dg == 1));
            let s0 = xa_be_x64_emit(vec![3, 5, tmp0, t0], st);
            let s1 = (if al_truthy(&(need_save_rcx)) { xa_be_x64_emit(vec![3, 5, tmp1, 1], s0) } else { s0 });
            let s2 = {
                let __th_1 = s1;
                let __th_2 = xa_be_x64_load_op_gpr(nth(0, args), t0, loc_map, vmap, fr, None, data_map, __th_1);
                let __th_3 = xa_be_x64_emit(vec![56, t0, t0], __th_2);
                let __th_4 = xa_be_x64_load_op_gpr(nth(1, args), 1, loc_map, vmap, fr, None, data_map, __th_3);
                let __th_5 = xa_be_x64_emit(vec![31, 1, 31], __th_4);
                let __th_6 = xa_be_x64_emit(vec![1, r_d, t0], __th_5);
                let __th_7 = xa_be_x64_emit(vec![58, r_d], __th_6);
                let __th_8 = xa_be_x64_emit(vec![61, 1], __th_7);
                let __th_9 = xa_be_x64_emit(vec![11, 1, 32], __th_8);
                let __th_10 = xa_be_x64_emit(vec![31, 1, 31], __th_9);
                let __th_11 = xa_be_x64_emit(vec![57, t0], __th_10);
                let __th_12 = xa_be_x64_emit(vec![56, t0, t0], __th_11);
                let __th_13 = xa_be_x64_emit(vec![25, r_d, t0], __th_12);
                xa_be_x64_wrap_reg_width(r_d, wrap_ty, true, __th_13)
            };
            let s3 = (if al_truthy(&(need_save_rcx)) { xa_be_x64_emit(vec![2, 1, 5, tmp1], s2) } else { s2 });
            let __th_1 = s3;
            let __th_2 = xa_be_x64_emit(vec![2, t0, 5, tmp0], __th_1);
            xa_be_x64_store_gpr(d0_xloc, r_d, __th_2)
        }
    } else {
        panic!("{}", concat("Unsupported AIR-L instruction in xa_be_x64: ", opstr));
    }
}

/// `l.b*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
pub fn xa_be_x64_lower_inst_op_lb(ins: Val, ipos: Val, air_fn: Val, ctx: Val, st: Val, opstr: Val, c0: Val, c2: Val, args: Val, dsts: Val, data_map: Val, loc_map: Val, vmap: Val, fr: Val, valtbl: Val, has_d0: Val, d0: Val, d0_ty: Val, d0_xloc: Val) -> Val {
    if (opstr == "l.bitcast") {
        let has_ty = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
        let src_op = (if al_truthy(&(has_ty)) { nth(1, args) } else { head(args) });
        let dty = d0_ty.to_string();
        if ((dty == "f64") &&
            (xa_be_x64_op_xmm_id(d0_xloc) >= 0) &&
            (al_eq(xa_air_v_op_tag(src_op), sym("imm-i")) || al_eq(xa_air_v_op_tag(src_op), sym("imm-f")))) {
            let a1 = xa_air_v_op_arg1(src_op);
            let bits = (if al_eq(xa_air_v_op_tag(src_op), sym("imm-f")) { xa_be_a64_imm_f_bits(a1) } else { a1 });
            xa_be_x64_emit_f64_bits_xmm(bits, xa_be_x64_op_xmm_id(d0_xloc), st)
        } else if ((dty == "f32") && al_eq(xa_air_v_op_tag(src_op), sym("imm-f"))) {
            let dx = xa_be_x64_op_xmm_id(d0_xloc);
            let tx = (if (dx >= 0) { dx } else { xa_be_x64_pick_xmm_temp(fr, None) });
            let tmp0 = xa_be_x64_fr_tmp0(fr);
            let s0 = (if (dx < 0) { xa_be_x64_emit_xmm_tmp_save(fr, 5, tmp0, tx, st) } else { st });
            let s1 = {
                let __th_1 = s0;
                let __th_2 = xa_be_x64_load_op_xmm_typed(src_op, "f32", tx, loc_map, vmap, fr, data_map, __th_1);
                xa_be_x64_store_xmm(d0_xloc, tx, fr, __th_2)
            };
            if (dx < 0) {
                xa_be_x64_emit_xmm_tmp_rest(fr, tx, 5, tmp0, s1)
            } else {
                s1
            }
        } else if (dty == "i32") {
            let s1 = xa_be_x64_move_op_to_xloc(d0_xloc, src_op, loc_map, vmap, fr, None, data_map, st);
            let dg = xa_be_x64_op_gpr_id(d0_xloc);
            if (dg >= 0) {
                xa_be_x64_wrap_reg_width(dg, "i32", true, s1)
            } else {
                let __th_1 = s1;
                let __th_2 = xa_be_x64_load_gpr(d0_xloc, 11, __th_1);
                let __th_3 = xa_be_x64_wrap_reg_width(11, "i32", true, __th_2);
                xa_be_x64_store_gpr(d0_xloc, 11, __th_3)
            }
        } else {
            xa_be_x64_move_op_to_xloc(d0_xloc, src_op, loc_map, vmap, fr, None, data_map, st)
        }
    } else if (opstr == "l.bswap") {
        let r_d = (if (xa_be_x64_op_gpr_id(d0_xloc) >= 0) { xa_be_x64_op_gpr_id(d0_xloc) } else { 11 });
        let dty = d0_ty.to_string();
        if (dty == "i8") {
            let __th_1 = st;
            let __th_2 = xa_be_x64_load_op_gpr(head(args), r_d, loc_map, vmap, fr, None, data_map, __th_1);
            let __th_3 = xa_be_x64_wrap_reg_width(r_d, "i8", true, __th_2);
            xa_be_x64_store_gpr(d0_xloc, r_d, __th_3)
        } else if (dty == "i16") {
            let __th_1 = st;
            let __th_2 = xa_be_x64_load_op_gpr(head(args), r_d, loc_map, vmap, fr, None, data_map, __th_1);
            let __th_3 = xa_be_x64_emit(vec![138, r_d], __th_2);
            let __th_4 = xa_be_x64_emit(vec![35, r_d, 16], __th_3);
            let __th_5 = xa_be_x64_wrap_reg_width(r_d, "i16", true, __th_4);
            xa_be_x64_store_gpr(d0_xloc, r_d, __th_5)
        } else if (dty == "i32") {
            let __th_1 = st;
            let __th_2 = xa_be_x64_load_op_gpr(head(args), r_d, loc_map, vmap, fr, None, data_map, __th_1);
            let __th_3 = xa_be_x64_emit(vec![138, r_d], __th_2);
            let __th_4 = xa_be_x64_wrap_reg_width(r_d, "i32", true, __th_3);
            xa_be_x64_store_gpr(d0_xloc, r_d, __th_4)
        } else {
            let __th_1 = st;
            let __th_2 = xa_be_x64_load_op_gpr(head(args), r_d, loc_map, vmap, fr, None, data_map, __th_1);
            let __th_3 = xa_be_x64_emit(vec![207, r_d], __th_2);
            xa_be_x64_store_gpr(d0_xloc, r_d, __th_3)
        }
    } else {
        panic!("{}", concat("Unsupported AIR-L instruction in xa_be_x64: ", opstr));
    }
}

/// `l.c*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
pub fn xa_be_x64_lower_inst_op_lc(ins: Val, ipos: Val, air_fn: Val, ctx: Val, st: Val, opstr: Val, c0: Val, c2: Val, args: Val, dsts: Val, data_map: Val, loc_map: Val, vmap: Val, fr: Val, valtbl: Val, has_d0: Val, d0: Val, d0_ty: Val, d0_xloc: Val) -> Val {
    if (opstr == "l.clo.self") {
        st
    } else if (opstr == "l.ctz") {
        let r_d = (if (xa_be_x64_op_gpr_id(d0_xloc) >= 0) { xa_be_x64_op_gpr_id(d0_xloc) } else { 11 });
        let op_a = head(args);
        let ag = if al_eq(xa_air_v_op_tag(op_a), sym("var")) {
            xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_a), loc_map, vmap, fr))
        } else {
            -1
        };
        let src_r = (if (ag >= 0) { ag } else { 11 });
        let lzero_r = xa_be_x64_new_lbl(".Lctz0_", st);
        let lzero = head(lzero_r);
        let ldn_r = xa_be_x64_new_lbl(".Lctzd_", tail(lzero_r));
        let ldn = head(ldn_r);
        let st0 = if (src_r == ag) {
            tail(ldn_r)
        } else {
            xa_be_x64_load_op_gpr(op_a, 11, loc_map, vmap, fr, None, data_map, tail(ldn_r))
        };
        if al_truthy(&(xa_be_x64_nz_ctz_p(ctx, d0))) {
            let __th_1 = (if (r_d == src_r) { st0 } else { xa_be_x64_emit(vec![163, r_d, r_d], st0) });
            let __th_2 = xa_be_x64_emit(vec![189, r_d, src_r], __th_1);
            xa_be_x64_store_gpr(d0_xloc, r_d, __th_2)
        } else if ((!(r_d == 11)) && (!(src_r == 11))) {
            let __th_1 = st0;
            let __th_2 = xa_be_x64_emit(vec![4, 11, 64], __th_1);
            let __th_3 = xa_be_x64_emit(vec![78, r_d, src_r], __th_2);
            let __th_4 = xa_be_x64_emit(vec![76, "e", r_d, 11], __th_3);
            xa_be_x64_store_gpr(d0_xloc, r_d, __th_4)
        } else if (!(r_d == 11)) {
            let __th_1 = st0;
            let __th_2 = xa_be_x64_emit(vec![4, r_d, 64], __th_1);
            let __th_3 = xa_be_x64_emit(vec![78, 11, 11], __th_2);
            let __th_4 = xa_be_x64_emit(vec![76, "ne", r_d, 11], __th_3);
            xa_be_x64_store_gpr(d0_xloc, r_d, __th_4)
        } else {
            let __th_1 = st0;
            let __th_2 = xa_be_x64_emit(vec![28, src_r, src_r], __th_1);
            let __th_3 = xa_be_x64_emit(vec![5, "e", lzero], __th_2);
            let __th_4 = xa_be_x64_emit(vec![78, r_d, src_r], __th_3);
            let __th_5 = xa_be_x64_emit(vec![7, ldn], __th_4);
            let __th_6 = xa_be_x64_emit(vec![0, lzero], __th_5);
            let __th_7 = xa_be_x64_emit(vec![4, r_d, 64], __th_6);
            let __th_8 = xa_be_x64_emit(vec![0, ldn], __th_7);
            xa_be_x64_store_gpr(d0_xloc, r_d, __th_8)
        }
    } else if (opstr == "l.clz") {
        xa_be_x64_emit_clz_clean(d0_xloc, head(args), loc_map, vmap, fr, data_map, st)
    } else if (opstr == "l.cvt.i64.f64") {
        let dx = xa_be_x64_op_gpr_id(d0_xloc);
        let r_d = (if (dx >= 0) { dx } else { 11 });
        let sx = xa_be_x64_v_op_xid(head(args), loc_map, vmap, fr);
        let tx = xa_be_x64_pick_xmm_temp(fr, None);
        let tmp0 = xa_be_x64_fr_tmp0(fr);
        let s0 = if (sx >= 0) {
            xa_be_x64_emit(vec![93, r_d, sx], st)
        } else {
            {
                let __th_1 = st;
                let __th_2 = xa_be_x64_emit_xmm_tmp_save(fr, 5, tmp0, tx, __th_1);
                let __th_3 = xa_be_x64_load_op_xmm(head(args), tx, loc_map, vmap, fr, data_map, __th_2);
                let __th_4 = xa_be_x64_emit(vec![93, r_d, tx], __th_3);
                xa_be_x64_emit_xmm_tmp_rest(fr, tx, 5, tmp0, __th_4)
            }
        };
        xa_be_x64_store_gpr(d0_xloc, r_d, s0)
    } else if (opstr == "l.cvt.f64.i64") {
        let dx = xa_be_x64_op_xmm_id(d0_xloc);
        let tx = (if (dx >= 0) { dx } else { xa_be_x64_pick_xmm_temp(fr, None) });
        let tmp0 = xa_be_x64_fr_tmp0(fr);
        let s0 = (if (dx < 0) { xa_be_x64_emit_xmm_tmp_save(fr, 5, tmp0, tx, st) } else { st });
        let s1 = {
            let __th_1 = s0;
            let __th_2 = xa_be_x64_load_op_gpr(head(args), 11, loc_map, vmap, fr, None, data_map, __th_1);
            let __th_3 = xa_be_x64_emit(vec![92, tx, 11], __th_2);
            xa_be_x64_store_xmm(d0_xloc, tx, fr, __th_3)
        };
        if (dx < 0) {
            xa_be_x64_emit_xmm_tmp_rest(fr, tx, 5, tmp0, s1)
        } else {
            s1
        }
    } else if (opstr == "l.cvt.f32.f64") {
        let dx = xa_be_x64_op_xmm_id(d0_xloc);
        let tx = (if (dx >= 0) { dx } else { xa_be_x64_pick_xmm_temp(fr, None) });
        let tmp0 = xa_be_x64_fr_tmp0(fr);
        let s0 = (if (dx < 0) { xa_be_x64_emit_xmm_tmp_save(fr, 5, tmp0, tx, st) } else { st });
        let s1 = {
            let __th_1 = s0;
            let __th_2 = xa_be_x64_load_op_xmm(head(args), tx, loc_map, vmap, fr, data_map, __th_1);
            let __th_3 = xa_be_x64_emit(vec![117, tx, tx], __th_2);
            xa_be_x64_store_xmm(d0_xloc, tx, fr, __th_3)
        };
        if (dx < 0) {
            xa_be_x64_emit_xmm_tmp_rest(fr, tx, 5, tmp0, s1)
        } else {
            s1
        }
    } else if (opstr == "l.cvt.f64.f32") {
        let dx = xa_be_x64_op_xmm_id(d0_xloc);
        let tx = (if (dx >= 0) { dx } else { xa_be_x64_pick_xmm_temp(fr, None) });
        let tmp0 = xa_be_x64_fr_tmp0(fr);
        let s0 = (if (dx < 0) { xa_be_x64_emit_xmm_tmp_save(fr, 5, tmp0, tx, st) } else { st });
        let s1 = {
            let __th_1 = s0;
            let __th_2 = xa_be_x64_load_op_xmm(head(args), tx, loc_map, vmap, fr, data_map, __th_1);
            let __th_3 = xa_be_x64_emit(vec![116, tx, tx], __th_2);
            xa_be_x64_store_xmm(d0_xloc, tx, fr, __th_3)
        };
        if (dx < 0) {
            xa_be_x64_emit_xmm_tmp_rest(fr, tx, 5, tmp0, s1)
        } else {
            s1
        }
    } else if (opstr == "l.cas") {
        let has_ty = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
        let mty = if al_truthy(&(has_ty)) {
            xa_air_v_op_arg1(head(args)).to_string()
        } else {
            d0_ty.to_string()
        };
        let rem = (if al_truthy(&(has_ty)) { tail(args) } else { args });
        if ((mty == "b1") || (mty == "i8") || (mty == "i16") || (mty == "i32") || (mty == "f32")) {
            xa_be_x64_emit_sub64_atomic("cas", mty, dsts, rem, loc_map, vmap, fr, data_map, st)
        } else {
            let s1 = xa_be_x64_emit_cas64_core(d0_xloc, nth(0, rem), nth(1, rem), nth(2, rem), nth(3, rem), loc_map, vmap, fr, data_map, st);
            if (xa_list_len(dsts) >= 2) {
                let d1_xloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(nth(1, dsts)), loc_map, vmap, fr);
                let d1g = xa_be_x64_op_gpr_id(d1_xloc);
                if (d1g >= 0) {
                    let __th_1 = s1;
                    let __th_2 = xa_be_x64_emit(vec![140, "e", d1g], __th_1);
                    xa_be_x64_emit(vec![141, d1g], __th_2)
                } else {
                    let t0 = xa_be_x64_pick_gpr_temp(vec![0]);
                    let tmp0 = xa_be_x64_fr_tmp0(fr);
                    let __th_1 = s1;
                    let __th_2 = xa_be_x64_emit(vec![3, 5, tmp0, t0], __th_1);
                    let __th_3 = xa_be_x64_emit(vec![140, "e", t0], __th_2);
                    let __th_4 = xa_be_x64_emit(vec![141, t0], __th_3);
                    let __th_5 = xa_be_x64_store_gpr(d1_xloc, t0, __th_4);
                    xa_be_x64_emit(vec![2, t0, 5, tmp0], __th_5)
                }
            } else {
                s1
            }
        }
    } else if (opstr == "l.cycles") {
        let __th_1 = st;
        let __th_2 = xa_be_x64_emit(vec![68], __th_1);
        let __th_3 = xa_be_x64_emit(vec![34, 2, 32], __th_2);
        let __th_4 = xa_be_x64_emit(vec![25, 0, 2], __th_3);
        xa_be_x64_store_gpr(d0_xloc, 0, __th_4)
    } else if (opstr == "l.cpu.has") {
        xa_be_x64_emit_cpu_has(d0_xloc, args, fr, st)
    } else {
        panic!("{}", concat("Unsupported AIR-L instruction in xa_be_x64: ", opstr));
    }
}

/// `l.f*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
pub fn xa_be_x64_lower_inst_op_lf(ins: Val, ipos: Val, air_fn: Val, ctx: Val, st: Val, opstr: Val, c0: Val, c2: Val, args: Val, dsts: Val, data_map: Val, loc_map: Val, vmap: Val, fr: Val, valtbl: Val, has_d0: Val, d0: Val, d0_ty: Val, d0_xloc: Val) -> Val {
    if (opstr == "l.fix.word") {
        if (al_truthy(&(xa_be_x64_attr_flag_p(xa_air_inst_attrs(ins), "tag0"))) ||
            al_truthy(&(xa_be_x64_op_shl3_p(head(args), air_fn)))) {
            xa_be_x64_move_op_to_xloc(d0_xloc, head(args), loc_map, vmap, fr, None, data_map, st)
        } else {
            let r_d = (if (xa_be_x64_op_gpr_id(d0_xloc) >= 0) { xa_be_x64_op_gpr_id(d0_xloc) } else { 11 });
            let __th_1 = st;
            let __th_2 = xa_be_x64_load_op_gpr(head(args), r_d, loc_map, vmap, fr, None, data_map, __th_1);
            let __th_3 = xa_be_x64_emit(vec![31, r_d, -8], __th_2);
            xa_be_x64_store_gpr(d0_xloc, r_d, __th_3)
        }
    } else if (opstr == "l.fp.get") {
        xa_be_x64_store_gpr(d0_xloc, 5, st)
    } else if (opstr == "l.fadd") {
        let f32_p = (d0_ty.to_string() == "f32");
        xa_be_x64_emit_xmm_binop_ex(
            (if al_truthy(&(f32_p)) { 118 } else { 86 }),
            d0_xloc,
            nth(0, args),
            nth(1, args),
            loc_map,
            vmap,
            fr,
            data_map,
            st,
            (if al_truthy(&(f32_p)) { "f32" } else { "f64" }),
            None,
            None
        )
    } else if (opstr == "l.fsub") {
        let f32_p = (d0_ty.to_string() == "f32");
        xa_be_x64_emit_xmm_binop_ex(
            87,
            d0_xloc,
            nth(0, args),
            nth(1, args),
            loc_map,
            vmap,
            fr,
            data_map,
            st,
            (if al_truthy(&(f32_p)) { "f32" } else { "f64" }),
            f32_p,
            None
        )
    } else if (opstr == "l.fmul") {
        let f32_p = (d0_ty.to_string() == "f32");
        xa_be_x64_emit_xmm_binop_ex(
            (if al_truthy(&(f32_p)) { 119 } else { 88 }),
            d0_xloc,
            nth(0, args),
            nth(1, args),
            loc_map,
            vmap,
            fr,
            data_map,
            st,
            (if al_truthy(&(f32_p)) { "f32" } else { "f64" }),
            None,
            None
        )
    } else if (opstr == "l.fdiv") {
        let f32_p = (d0_ty.to_string() == "f32");
        xa_be_x64_emit_xmm_binop_ex(
            89,
            d0_xloc,
            nth(0, args),
            nth(1, args),
            loc_map,
            vmap,
            fr,
            data_map,
            st,
            (if al_truthy(&(f32_p)) { "f32" } else { "f64" }),
            f32_p,
            None
        )
    } else if (opstr == "l.fsqrt") {
        let f32_p = (d0_ty.to_string() == "f32");
        let ety = (if al_truthy(&(f32_p)) { "f32" } else { "f64" });
        let dx = xa_be_x64_op_xmm_id(d0_xloc);
        let tx = (if (dx >= 0) { dx } else { xa_be_x64_pick_xmm_temp(fr, None) });
        let tmp0 = xa_be_x64_fr_tmp0(fr);
        let s0 = (if (dx < 0) { xa_be_x64_emit_xmm_tmp_save(fr, 5, tmp0, tx, st) } else { st });
        let s1 = xa_be_x64_load_op_xmm_typed(head(args), ety, tx, loc_map, vmap, fr, data_map, s0);
        let s2 = (if al_truthy(&(f32_p)) { xa_be_x64_emit(vec![116, tx, tx], s1) } else { s1 });
        let s3 = xa_be_x64_emit(vec![90, tx, tx], s2);
        let s4 = (if al_truthy(&(f32_p)) { xa_be_x64_emit(vec![117, tx, tx], s3) } else { s3 });
        let s5 = xa_be_x64_store_xmm(d0_xloc, tx, fr, s4);
        if (dx < 0) {
            xa_be_x64_emit_xmm_tmp_rest(fr, tx, 5, tmp0, s5)
        } else {
            s5
        }
    } else if ((opstr == "l.ffloor") || (opstr == "l.fceil") || (opstr == "l.ftrunc")) {
        let _req = xa_be_x64_fpx_require(ins, "sse41");
        let imm = (if (opstr == "l.ffloor") { 9 } else { (if (opstr == "l.fceil") { 10 } else { 11 }) });
        let dx = xa_be_x64_op_xmm_id(d0_xloc);
        let tx = (if (dx >= 0) { dx } else { xa_be_x64_pick_xmm_temp(fr, None) });
        let tmp0 = xa_be_x64_fr_tmp0(fr);
        let s0 = (if (dx < 0) { xa_be_x64_emit_xmm_tmp_save(fr, 5, tmp0, tx, st) } else { st });
        let s1 = xa_be_x64_load_op_xmm_typed(head(args), "f64", tx, loc_map, vmap, fr, data_map, s0);
        let s2 = xa_be_x64_emit(vec![262, tx, tx, imm], s1);
        let s3 = xa_be_x64_store_xmm(d0_xloc, tx, fr, s2);
        if (dx < 0) {
            xa_be_x64_emit_xmm_tmp_rest(fr, tx, 5, tmp0, s3)
        } else {
            s3
        }
    } else if ((opstr == "l.fma") || (opstr == "l.fmsub")) {
        xa_be_x64_lower_fma_op(ins, opstr, ctx, st)
    } else if ((opstr == "l.f16.widen") || (opstr == "l.f16.narrow")) {
        xa_be_x64_emit_f16(ins, d0_xloc, loc_map, vmap, fr, data_map, st)
    } else if (opstr == "l.fcmp") {
        xa_be_x64_emit_fcmp(d0_xloc, args, valtbl, loc_map, vmap, fr, data_map, st)
    } else if ((opstr == "l.fmin") || (opstr == "l.fmax")) {
        xa_be_x64_emit_fminmax(opstr, d0_xloc, args, loc_map, vmap, fr, data_map, st)
    } else if (opstr == "l.fence") {
        xa_be_x64_emit_fence(ins, args, fr, st)
    } else {
        panic!("{}", concat("Unsupported AIR-L instruction in xa_be_x64: ", opstr));
    }
}

/// `l.m*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
pub fn xa_be_x64_lower_inst_op_lm(ins: Val, ipos: Val, air_fn: Val, ctx: Val, st: Val, opstr: Val, c0: Val, c2: Val, args: Val, dsts: Val, data_map: Val, loc_map: Val, vmap: Val, fr: Val, valtbl: Val, has_d0: Val, d0: Val, d0_ty: Val, d0_xloc: Val) -> Val {
    if (opstr == "l.mul") {
        xa_be_x64_emit_alu_gpr(
            37,
            77,
            d0_xloc,
            nth(0, args),
            nth(1, args),
            d0_ty.to_string(),
            loc_map,
            vmap,
            fr,
            data_map,
            st
        )
    } else if (opstr == "l.mul.ovf") {
        let d1_xloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(nth(1, dsts)), loc_map, vmap, fr);
        xa_be_x64_emit_alu_ovf(
            37,
            "o",
            d0_xloc,
            d1_xloc,
            nth(0, args),
            nth(1, args),
            loc_map,
            vmap,
            fr,
            data_map,
            st
        )
    } else if (opstr == "l.mulh") {
        xa_be_x64_emit_mul_wide(
            64,
            nth(0, args),
            nth(1, args),
            None,
            d0_xloc,
            loc_map,
            vmap,
            fr,
            data_map,
            st
        )
    } else if (opstr == "l.memcpy") {
        let len_op = nth(2, args);
        let imm_len_p = al_eq(xa_air_v_op_tag(len_op), sym("imm-i"));
        let imm_n = (if al_truthy(&(imm_len_p)) { xa_air_v_op_arg1(len_op) } else { 0 });
        if (al_truthy(&(imm_len_p)) && (imm_n <= 0)) {
            st
        } else if (al_truthy(&(imm_len_p)) && (imm_n <= 64)) {
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit_fixed_args_setup(
                vec![nth(0, args), nth(1, args)],
                None,
                valtbl,
                loc_map,
                vmap,
                fr,
                data_map,
                __th_1
            );
            xa_be_x64_emit_memcpy_imm(0, imm_n, __th_2)
        } else {
            let lq_r = xa_be_x64_new_lbl(".Lmcpq_", st);
            let lq = head(lq_r);
            let lb_r = xa_be_x64_new_lbl(".Lmcpb_", tail(lq_r));
            let lb = head(lb_r);
            let lbt_r = xa_be_x64_new_lbl(".Lmcpt_", tail(lb_r));
            let lbt = head(lbt_r);
            let lrep_r = xa_be_x64_new_lbl(".Lmcpr_", tail(lbt_r));
            let lrep = head(lrep_r);
            let ldn_r = xa_be_x64_new_lbl(".Lmcdn_", tail(lrep_r));
            let ldn = head(ldn_r);
            let __th_1 = tail(ldn_r);
            let __th_2 = xa_be_x64_emit_fixed_args_setup(args, None, valtbl, loc_map, vmap, fr, data_map, __th_1);
            let __th_3 = xa_be_x64_emit(vec![28, 2, 2], __th_2);
            let __th_4 = xa_be_x64_emit(vec![5, "le", ldn], __th_3);
            let __th_5 = xa_be_x64_emit(vec![1, 1, 2], __th_4);
            let __th_6 = xa_be_x64_emit(vec![10, 1, 64], __th_5);
            let __th_7 = xa_be_x64_emit(vec![5, "ae", lrep], __th_6);
            let __th_8 = xa_be_x64_emit(vec![35, 1, 3], __th_7);
            let __th_9 = xa_be_x64_emit(vec![5, "e", lbt], __th_8);
            let __th_10 = xa_be_x64_emit(vec![0, lq], __th_9);
            let __th_11 = xa_be_x64_emit(vec![2, 11, 6, 0], __th_10);
            let __th_12 = xa_be_x64_emit(vec![3, 7, 0, 11], __th_11);
            let __th_13 = xa_be_x64_emit(vec![11, 6, 8], __th_12);
            let __th_14 = xa_be_x64_emit(vec![11, 7, 8], __th_13);
            let __th_15 = xa_be_x64_emit(vec![12, 1, 1], __th_14);
            let __th_16 = xa_be_x64_emit(vec![5, "ne", lq], __th_15);
            let __th_17 = xa_be_x64_emit(vec![0, lbt], __th_16);
            let __th_18 = xa_be_x64_emit(vec![31, 2, 7], __th_17);
            let __th_19 = xa_be_x64_emit(vec![5, "e", ldn], __th_18);
            let __th_20 = xa_be_x64_emit(vec![0, lb], __th_19);
            let __th_21 = xa_be_x64_emit(vec![38, 11, 6, 0], __th_20);
            let __th_22 = xa_be_x64_emit(vec![39, 7, 0, 11], __th_21);
            let __th_23 = xa_be_x64_emit(vec![11, 6, 1], __th_22);
            let __th_24 = xa_be_x64_emit(vec![11, 7, 1], __th_23);
            let __th_25 = xa_be_x64_emit(vec![12, 2, 1], __th_24);
            let __th_26 = xa_be_x64_emit(vec![5, "ne", lb], __th_25);
            let __th_27 = xa_be_x64_emit(vec![7, ldn], __th_26);
            let __th_28 = xa_be_x64_emit(vec![0, lrep], __th_27);
            let __th_29 = xa_be_x64_emit(vec![35, 1, 3], __th_28);
            let __th_30 = xa_be_x64_emit(vec![55], __th_29);
            let __th_31 = xa_be_x64_emit(vec![31, 2, 7], __th_30);
            let __th_32 = xa_be_x64_emit(vec![5, "e", ldn], __th_31);
            let __th_33 = xa_be_x64_emit(vec![1, 1, 2], __th_32);
            let __th_34 = xa_be_x64_emit(vec![54], __th_33);
            xa_be_x64_emit(vec![0, ldn], __th_34)
        }
    } else if (opstr == "l.memset") {
        let lqw_r = xa_be_x64_new_lbl(".Lmsqw_", st);
        let lqw = head(lqw_r);
        let ltl_r = xa_be_x64_new_lbl(".Lmstl_", tail(lqw_r));
        let ltl = head(ltl_r);
        let lb_r = xa_be_x64_new_lbl(".Lmset_", tail(ltl_r));
        let lb = head(lb_r);
        let lrep_r = xa_be_x64_new_lbl(".Lmsr_", tail(lb_r));
        let lrep = head(lrep_r);
        let ldn_r = xa_be_x64_new_lbl(".Lmsdn_", tail(lrep_r));
        let ldn = head(ldn_r);
        let __th_1 = tail(ldn_r);
        let __th_2 = xa_be_x64_emit_fixed_args_setup(args, None, valtbl, loc_map, vmap, fr, data_map, __th_1);
        let __th_3 = xa_be_x64_emit(vec![28, 2, 2], __th_2);
        let __th_4 = xa_be_x64_emit(vec![5, "le", ldn], __th_3);
        let __th_5 = xa_be_x64_emit(vec![10, 2, 8], __th_4);
        let __th_6 = xa_be_x64_emit(vec![5, "l", ltl], __th_5);
        let __th_7 = xa_be_x64_emit(vec![31, 6, 255], __th_6);
        let __th_8 = xa_be_x64_emit(vec![4, 0, 72340172838076673], __th_7);
        let __th_9 = xa_be_x64_emit(vec![37, 0, 6], __th_8);
        let __th_10 = xa_be_x64_emit(vec![10, 2, 64], __th_9);
        let __th_11 = xa_be_x64_emit(vec![5, "ae", lrep], __th_10);
        let __th_12 = xa_be_x64_emit(vec![0, lqw], __th_11);
        let __th_13 = xa_be_x64_emit(vec![3, 7, 0, 0], __th_12);
        let __th_14 = xa_be_x64_emit(vec![11, 7, 8], __th_13);
        let __th_15 = xa_be_x64_emit(vec![12, 2, 8], __th_14);
        let __th_16 = xa_be_x64_emit(vec![10, 2, 8], __th_15);
        let __th_17 = xa_be_x64_emit(vec![5, "ge", lqw], __th_16);
        let __th_18 = xa_be_x64_emit(vec![0, ltl], __th_17);
        let __th_19 = xa_be_x64_emit(vec![28, 2, 2], __th_18);
        let __th_20 = xa_be_x64_emit(vec![5, "e", ldn], __th_19);
        let __th_21 = xa_be_x64_emit(vec![0, lb], __th_20);
        let __th_22 = xa_be_x64_emit(vec![39, 7, 0, 6], __th_21);
        let __th_23 = xa_be_x64_emit(vec![11, 7, 1], __th_22);
        let __th_24 = xa_be_x64_emit(vec![12, 2, 1], __th_23);
        let __th_25 = xa_be_x64_emit(vec![5, "ne", lb], __th_24);
        let __th_26 = xa_be_x64_emit(vec![7, ldn], __th_25);
        let __th_27 = xa_be_x64_emit(vec![0, lrep], __th_26);
        let __th_28 = xa_be_x64_emit(vec![1, 1, 2], __th_27);
        let __th_29 = xa_be_x64_emit(vec![35, 1, 3], __th_28);
        let __th_30 = xa_be_x64_emit(vec![244], __th_29);
        let __th_31 = xa_be_x64_emit(vec![31, 2, 7], __th_30);
        let __th_32 = xa_be_x64_emit(vec![5, "e", ldn], __th_31);
        let __th_33 = xa_be_x64_emit(vec![1, 1, 2], __th_32);
        let __th_34 = xa_be_x64_emit(vec![243], __th_33);
        xa_be_x64_emit(vec![0, ldn], __th_34)
    } else {
        panic!("{}", concat("Unsupported AIR-L instruction in xa_be_x64: ", opstr));
    }
}

/// `l.x*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
pub fn xa_be_x64_lower_inst_op_lx(ins: Val, ipos: Val, air_fn: Val, ctx: Val, st: Val, opstr: Val, c0: Val, c2: Val, args: Val, dsts: Val, data_map: Val, loc_map: Val, vmap: Val, fr: Val, valtbl: Val, has_d0: Val, d0: Val, d0_ty: Val, d0_xloc: Val) -> Val {
    if (opstr == "l.xor") {
        xa_be_x64_emit_alu_gpr(
            27,
            33,
            d0_xloc,
            nth(0, args),
            nth(1, args),
            d0_ty.to_string(),
            loc_map,
            vmap,
            fr,
            data_map,
            st
        )
    } else if ((opstr == "l.xchg") || (opstr == "l.xadd")) {
        let has_ty = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
        let mty = if al_truthy(&(has_ty)) {
            xa_air_v_op_arg1(head(args)).to_string()
        } else {
            d0_ty.to_string()
        };
        let rem = (if al_truthy(&(has_ty)) { tail(args) } else { args });
        if ((mty == "b1") || (mty == "i8") || (mty == "i16") || (mty == "i32") || (mty == "f32")) {
            xa_be_x64_emit_sub64_atomic(
                (if (opstr == "l.xchg") { "xchg" } else { "xadd" }),
                mty,
                dsts,
                rem,
                loc_map,
                vmap,
                fr,
                data_map,
                st
            )
        } else {
            let op_base = nth(0, rem);
            let op_off = nth(1, rem);
            let op_val = nth(2, rem);
            let dg = xa_be_x64_op_gpr_id(d0_xloc);
            let t0 = (if (dg >= 0) { dg } else { xa_be_x64_pick_gpr_temp(None) });
            let tmp0 = xa_be_x64_fr_tmp0(fr);
            let lck_op = (if (opstr == "l.xchg") { 73 } else { 72 });
            let s0 = (if (dg < 0) { xa_be_x64_emit(vec![3, 5, tmp0, t0], st) } else { st });
            let s1 = {
                let __th_1 = s0;
                let __th_2 = xa_be_x64_emit_addr_add(11, op_base, op_off, loc_map, vmap, fr, data_map, __th_1);
                let __th_3 = xa_be_x64_load_op_gpr(op_val, t0, loc_map, vmap, fr, None, data_map, __th_2);
                let __th_4 = xa_be_x64_emit(vec![lck_op, 11, 0, t0], __th_3);
                xa_be_x64_store_gpr(d0_xloc, t0, __th_4)
            };
            if (dg < 0) {
                xa_be_x64_emit(vec![2, t0, 5, tmp0], s1)
            } else {
                s1
            }
        }
    } else {
        panic!("{}", concat("Unsupported AIR-L instruction in xa_be_x64: ", opstr));
    }
}

/// `l.z*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
pub fn xa_be_x64_lower_inst_op_lz(ins: Val, ipos: Val, air_fn: Val, ctx: Val, st: Val, opstr: Val, c0: Val, c2: Val, args: Val, dsts: Val, data_map: Val, loc_map: Val, vmap: Val, fr: Val, valtbl: Val, has_d0: Val, d0: Val, d0_ty: Val, d0_xloc: Val) -> Val {
    if (opstr == "l.zext") {
        let has_ty = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
        let src_op = (if al_truthy(&(has_ty)) { nth(1, args) } else { head(args) });
        let sty = (xa_air_v_op_type(src_op, valtbl)).to_string();
        let r_d = (if (xa_be_x64_op_gpr_id(d0_xloc) >= 0) { xa_be_x64_op_gpr_id(d0_xloc) } else { 11 });
        let st1 = xa_be_x64_load_op_gpr(src_op, r_d, loc_map, vmap, fr, None, data_map, st);
        let __th_1 = (if (!(sty == "b1")) { xa_be_x64_wrap_reg_width(r_d, sty, None, st1) } else { (if al_truthy(&(xa_air_opt_l_cmp_result_p(src_op, valtbl))) { st1 } else { xa_be_x64_emit(vec![31, r_d, 1], st1) }) });
        let __th_2 = xa_be_x64_wrap_reg_width(r_d, d0_ty.to_string(), true, __th_1);
        xa_be_x64_store_gpr(d0_xloc, r_d, __th_2)
    } else {
        panic!("{}", concat("Unsupported AIR-L instruction in xa_be_x64: ", opstr));
    }
}

/// `l.u*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
pub fn xa_be_x64_lower_inst_op_lu(ins: Val, ipos: Val, air_fn: Val, ctx: Val, st: Val, opstr: Val, c0: Val, c2: Val, args: Val, dsts: Val, data_map: Val, loc_map: Val, vmap: Val, fr: Val, valtbl: Val, has_d0: Val, d0: Val, d0_ty: Val, d0_xloc: Val) -> Val {
    if (opstr == "l.ult") {
        xa_be_x64_emit_cmp_b1("b", d0_xloc, nth(0, args), nth(1, args), loc_map, vmap, fr, data_map, st)
    } else if (opstr == "l.ule") {
        xa_be_x64_emit_cmp_b1("be", d0_xloc, nth(0, args), nth(1, args), loc_map, vmap, fr, data_map, st)
    } else if (opstr == "l.ugt") {
        xa_be_x64_emit_cmp_b1("a", d0_xloc, nth(0, args), nth(1, args), loc_map, vmap, fr, data_map, st)
    } else if (opstr == "l.uge") {
        xa_be_x64_emit_cmp_b1("ae", d0_xloc, nth(0, args), nth(1, args), loc_map, vmap, fr, data_map, st)
    } else if ((opstr == "l.udiv") || (opstr == "l.urem")) {
        xa_be_x64_leaf_tag_div(
            data_map,
            d0,
            nth(0, args),
            nth(1, args),
            loc_map,
            vmap,
            fr,
            st,
            xa_be_x64_emit_divrem(
                opstr,
                d0_ty,
                d0_xloc,
                nth(0, args),
                nth(1, args),
                xa_air_inst_attrs(ins),
                loc_map,
                vmap,
                fr,
                data_map,
                st
            )
        )
    } else if (opstr == "l.umulh") {
        xa_be_x64_emit_mul_wide(
            63,
            nth(0, args),
            nth(1, args),
            None,
            d0_xloc,
            loc_map,
            vmap,
            fr,
            data_map,
            st
        )
    } else {
        panic!("{}", concat("Unsupported AIR-L instruction in xa_be_x64: ", opstr));
    }
}

/// Signed x86-64 idiv body with INT64_MIN/-1 guard (skipped only for i64 with a non-INT64_MIN normalized immediate).
pub fn xa_be_x64_emit_divrem_signed(rem_p: Val, wty: Val, dst_xloc: Val, op_a: Val, st1: Val) -> Val {
    let res_r = (if al_truthy(&(rem_p)) { 2 } else { 0 });
    let no_min_ovf = (
        (wty == "i64") &&
        (
            al_eq(xa_air_v_op_tag(op_a), sym("imm-i")) &&
            (
                numberp(xa_air_v_op_arg1(op_a)) &&
                (
                    (!f64p(xa_air_v_op_arg1(op_a))) &&
                    (!(xa_air_opt_kb_wrap(xa_air_v_op_arg1(op_a)) == -9223372036854775808))
                )
            )
        )
    );
    let st2 = if al_truthy(&(no_min_ovf)) {
        {
            let __th_1 = st1;
            let __th_2 = xa_be_x64_emit(vec![52], __th_1);
            let __th_3 = xa_be_x64_emit(vec![66, 11], __th_2);
            xa_be_x64_wrap_reg_width(res_r, wty, true, __th_3)
        }
    } else {
        {
            let l1 = xa_be_x64_new_lbl(".Ldivok_", st1);
            let lok = head(l1);
            let l2 = xa_be_x64_new_lbl(".Ldivdn_", tail(l1));
            let ldn = head(l2);
            let __th_1 = tail(l2);
            let __th_2 = xa_be_x64_emit(vec![10, 11, -1], __th_1);
            let __th_3 = xa_be_x64_emit(vec![5, "ne", lok], __th_2);
            let __th_4 = xa_be_x64_emit(vec![4, 2, -9223372036854775808], __th_3);
            let __th_5 = xa_be_x64_emit(vec![22, 0, 2], __th_4);
            let __th_6 = xa_be_x64_emit(vec![5, "ne", lok], __th_5);
            let __th_7 = xa_be_x64_emit(vec![4, res_r, (if al_truthy(&(rem_p)) { 0 } else { -9223372036854775808 })], __th_6);
            let __th_8 = xa_be_x64_emit(vec![7, ldn], __th_7);
            let __th_9 = xa_be_x64_emit(vec![0, lok], __th_8);
            let __th_10 = xa_be_x64_emit(vec![52], __th_9);
            let __th_11 = xa_be_x64_emit(vec![66, 11], __th_10);
            let __th_12 = xa_be_x64_emit(vec![0, ldn], __th_11);
            xa_be_x64_wrap_reg_width(res_r, wty, true, __th_12)
        }
    };
    xa_be_x64_store_gpr(dst_xloc, res_r, st2)
}

/// `l.p*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
pub fn xa_be_x64_lower_inst_op_lp(ins: Val, ipos: Val, air_fn: Val, ctx: Val, st: Val, opstr: Val, c0: Val, c2: Val, args: Val, dsts: Val, data_map: Val, loc_map: Val, vmap: Val, fr: Val, valtbl: Val, has_d0: Val, d0: Val, d0_ty: Val, d0_xloc: Val) -> Val {
    if (opstr == "l.ptr.add") {
        xa_be_x64_emit_alu_gpr(
            23,
            11,
            d0_xloc,
            nth(0, args),
            nth(1, args),
            "i64",
            loc_map,
            vmap,
            fr,
            data_map,
            st
        )
    } else if (opstr == "l.ptr.to.i64") {
        xa_be_x64_move_op_to_xloc(d0_xloc, head(args), loc_map, vmap, fr, None, data_map, st)
    } else if (opstr == "l.popcnt") {
        let r_d = (if (xa_be_x64_op_gpr_id(d0_xloc) >= 0) { xa_be_x64_op_gpr_id(d0_xloc) } else { 11 });
        let dty = d0_ty.to_string();
        let op_a = head(args);
        let ag = if (al_truthy(&(xa_be_x64_w64_p(dty))) && al_eq(xa_air_v_op_tag(op_a), sym("var"))) {
            xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_a), loc_map, vmap, fr))
        } else {
            -1
        };
        if (ag >= 0) {
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit(vec![69, r_d, ag], __th_1);
            xa_be_x64_store_gpr(d0_xloc, r_d, __th_2)
        } else {
            let s0 = xa_be_x64_load_op_gpr(op_a, 11, loc_map, vmap, fr, None, data_map, st);
            let s1 = (if (dty == "i8") { xa_be_x64_emit(vec![31, 11, 255], s0) } else { (if (dty == "i16") { xa_be_x64_emit(vec![31, 11, 65535], s0) } else { (if (dty == "i32") { xa_be_x64_emit(vec![56, 11, 11], s0) } else { s0 }) }) });
            let __th_1 = s1;
            let __th_2 = xa_be_x64_emit(vec![69, r_d, 11], __th_1);
            xa_be_x64_store_gpr(d0_xloc, r_d, __th_2)
        }
    } else {
        panic!("{}", concat("Unsupported AIR-L instruction in xa_be_x64: ", opstr));
    }
}

/// `l.n*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
pub fn xa_be_x64_lower_inst_op_ln(ins: Val, ipos: Val, air_fn: Val, ctx: Val, st: Val, opstr: Val, c0: Val, c2: Val, args: Val, dsts: Val, data_map: Val, loc_map: Val, vmap: Val, fr: Val, valtbl: Val, has_d0: Val, d0: Val, d0_ty: Val, d0_xloc: Val) -> Val {
    if (opstr == "l.ne") {
        xa_be_x64_emit_cmp_b1("ne", d0_xloc, nth(0, args), nth(1, args), loc_map, vmap, fr, data_map, st)
    } else if (opstr == "l.not") {
        let r_d = (if (xa_be_x64_op_gpr_id(d0_xloc) >= 0) { xa_be_x64_op_gpr_id(d0_xloc) } else { 11 });
        let __th_1 = st;
        let __th_2 = xa_be_x64_load_op_gpr(head(args), r_d, loc_map, vmap, fr, None, data_map, __th_1);
        let __th_3 = xa_be_x64_emit(vec![62, r_d], __th_2);
        let __th_4 = xa_be_x64_wrap_reg_width(r_d, d0_ty.to_string(), true, __th_3);
        xa_be_x64_store_gpr(d0_xloc, r_d, __th_4)
    } else if (opstr == "l.neg") {
        let r_d = (if (xa_be_x64_op_gpr_id(d0_xloc) >= 0) { xa_be_x64_op_gpr_id(d0_xloc) } else { 11 });
        let __th_1 = st;
        let __th_2 = xa_be_x64_load_op_gpr(head(args), r_d, loc_map, vmap, fr, None, data_map, __th_1);
        let __th_3 = xa_be_x64_emit(vec![61, r_d], __th_2);
        let __th_4 = xa_be_x64_wrap_reg_width(r_d, d0_ty.to_string(), true, __th_3);
        xa_be_x64_store_gpr(d0_xloc, r_d, __th_4)
    } else {
        panic!("{}", concat("Unsupported AIR-L instruction in xa_be_x64: ", opstr));
    }
}

/// `l.t*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
pub fn xa_be_x64_lower_inst_op_lt(ins: Val, ipos: Val, air_fn: Val, ctx: Val, st: Val, opstr: Val, c0: Val, c2: Val, args: Val, dsts: Val, data_map: Val, loc_map: Val, vmap: Val, fr: Val, valtbl: Val, has_d0: Val, d0: Val, d0_ty: Val, d0_xloc: Val) -> Val {
    if (opstr == "l.tag") {
        let op_a = nth(0, args);
        let tg = xa_air_v_op_arg1(nth(1, args));
        let dg = xa_be_x64_op_gpr_id(d0_xloc);
        let r_d = (if (dg >= 0) { dg } else { 11 });
        let ag = if al_eq(xa_air_v_op_tag(op_a), sym("var")) {
            xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(op_a), loc_map, vmap, fr))
        } else {
            -1
        };
        if (tg == 0) {
            xa_be_x64_move_op_to_xloc(d0_xloc, op_a, loc_map, vmap, fr, None, data_map, st)
        } else if ((ag >= 0) && (!(r_d == ag)) && al_truthy(&(xa_be_x64_i32_fits(tg)))) {
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit(vec![14, r_d, ag, tg], __th_1);
            xa_be_x64_store_gpr(d0_xloc, r_d, __th_2)
        } else {
            let __th_1 = st;
            let __th_2 = xa_be_x64_load_op_gpr(op_a, r_d, loc_map, vmap, fr, None, data_map, __th_1);
            let __th_3 = xa_be_x64_emit(vec![11, r_d, tg], __th_2);
            xa_be_x64_store_gpr(d0_xloc, r_d, __th_3)
        }
    } else if (opstr == "l.tc.load") {
        xa_be_x64_emit_tc_load(d0_xloc, args, d0_ty, loc_map, vmap, fr, data_map, st)
    } else if (opstr == "l.tc.store") {
        xa_be_x64_emit_tc_store(args, loc_map, vmap, fr, data_map, st)
    } else if (opstr == "l.trunc") {
        let has_ty = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
        let src_op = (if al_truthy(&(has_ty)) { nth(1, args) } else { head(args) });
        let r_d = (if (xa_be_x64_op_gpr_id(d0_xloc) >= 0) { xa_be_x64_op_gpr_id(d0_xloc) } else { 11 });
        if al_eq(xa_air_v_op_tag(src_op), sym("imm-i")) {
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit(
                vec![4, r_d, xa_be_x64_fold_trunc_imm(xa_air_v_op_arg1(src_op), d0_ty.to_string())],
                __th_1
            );
            xa_be_x64_store_gpr(d0_xloc, r_d, __th_2)
        } else {
            let __th_1 = st;
            let __th_2 = xa_be_x64_load_op_gpr(src_op, r_d, loc_map, vmap, fr, None, data_map, __th_1);
            let __th_3 = xa_be_x64_wrap_reg_width(r_d, d0_ty.to_string(), true, __th_2);
            xa_be_x64_store_gpr(d0_xloc, r_d, __th_3)
        }
    } else {
        panic!("{}", concat("Unsupported AIR-L instruction in xa_be_x64: ", opstr));
    }
}

/// `l.s*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
pub fn xa_be_x64_lower_inst_op_ls(ins: Val, ipos: Val, air_fn: Val, ctx: Val, st: Val, opstr: Val, c0: Val, c2: Val, args: Val, dsts: Val, data_map: Val, loc_map: Val, vmap: Val, fr: Val, valtbl: Val, has_d0: Val, d0: Val, d0_ty: Val, d0_xloc: Val) -> Val {
    if ((opstr == "l.store") || (opstr == "l.store.vol")) {
        xa_be_x64_emit_store(args, None, loc_map, vmap, fr, data_map, st)
    } else if (opstr == "l.sub") {
        xa_be_x64_emit_alu_gpr(
            24,
            12,
            d0_xloc,
            nth(0, args),
            nth(1, args),
            d0_ty.to_string(),
            loc_map,
            vmap,
            fr,
            data_map,
            st
        )
    } else if (opstr == "l.shl") {
        xa_be_x64_emit_shift(
            34,
            57,
            "shl",
            d0_ty.to_string(),
            d0_xloc,
            nth(0, args),
            nth(1, args),
            loc_map,
            vmap,
            fr,
            data_map,
            st
        )
    } else if (opstr == "l.shr") {
        xa_be_x64_emit_shift(
            35,
            58,
            "shr",
            d0_ty.to_string(),
            d0_xloc,
            nth(0, args),
            nth(1, args),
            loc_map,
            vmap,
            fr,
            data_map,
            st
        )
    } else if (opstr == "l.sar") {
        xa_be_x64_emit_shift(
            36,
            67,
            "sar",
            d0_ty.to_string(),
            d0_xloc,
            nth(0, args),
            nth(1, args),
            loc_map,
            vmap,
            fr,
            data_map,
            st
        )
    } else if (opstr == "l.storex") {
        xa_be_x64_emit_storex(args, valtbl, loc_map, vmap, fr, data_map, st)
    } else if (opstr == "l.store.wb") {
        xa_be_x64_emit_store_wb(args, loc_map, vmap, fr, data_map, st)
    } else if (opstr == "l.select") {
        xa_be_x64_emit_select(
            d0_xloc,
            nth(0, args),
            nth(1, args),
            nth(2, args),
            loc_map,
            vmap,
            fr,
            data_map,
            st
        )
    } else if (opstr == "l.sym.addr") {
        let lbl = (xa_air_v_op_arg1(nth(0, args))).to_string();
        let dg = xa_be_x64_op_gpr_id(d0_xloc);
        let r_d = (if (dg >= 0) { dg } else { 11 });
        let __th_1 = st;
        let __th_2 = xa_be_x64_emit(vec![15, r_d, lbl], __th_1);
        xa_be_x64_store_gpr(d0_xloc, r_d, __th_2)
    } else if (opstr == "l.sext") {
        let has_ty = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
        let src_op = (if al_truthy(&(has_ty)) { nth(1, args) } else { head(args) });
        let sty = (xa_air_v_op_type(src_op, valtbl)).to_string();
        let w = (if (sty == "i8") { 8 } else { (if (sty == "i16") { 16 } else { (if (sty == "i32") { 32 } else { 0 }) }) });
        let dg = xa_be_x64_op_gpr_id(d0_xloc);
        let r_d = (if (dg >= 0) { dg } else { 11 });
        let sg = if al_eq(xa_air_v_op_tag(src_op), sym("var")) {
            xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(src_op), loc_map, vmap, fr))
        } else {
            -1
        };
        if (w > 0) {
            if (sg >= 0) {
                let __th_1 = st;
                let __th_2 = xa_be_x64_emit(vec![145, w, r_d, sg], __th_1);
                xa_be_x64_store_gpr(d0_xloc, r_d, __th_2)
            } else {
                let __th_1 = st;
                let __th_2 = xa_be_x64_load_op_gpr(src_op, r_d, loc_map, vmap, fr, None, data_map, __th_1);
                let __th_3 = xa_be_x64_emit(vec![145, w, r_d, r_d], __th_2);
                xa_be_x64_store_gpr(d0_xloc, r_d, __th_3)
            }
        } else {
            xa_be_x64_move_op_to_xloc(d0_xloc, src_op, loc_map, vmap, fr, None, data_map, st)
        }
    } else if ((opstr == "l.sub.ovf") || (opstr == "l.sub.c")) {
        let d1_xloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(nth(1, dsts)), loc_map, vmap, fr);
        xa_be_x64_emit_alu_ovf(
            24,
            (if (opstr == "l.sub.c") { "b" } else { "o" }),
            d0_xloc,
            d1_xloc,
            nth(0, args),
            nth(1, args),
            loc_map,
            vmap,
            fr,
            data_map,
            st
        )
    } else if ((opstr == "l.sdiv") || (opstr == "l.srem")) {
        xa_be_x64_leaf_tag_div(
            data_map,
            d0,
            nth(0, args),
            nth(1, args),
            loc_map,
            vmap,
            fr,
            st,
            xa_be_x64_emit_divrem(
                opstr,
                d0_ty,
                d0_xloc,
                nth(0, args),
                nth(1, args),
                xa_air_inst_attrs(ins),
                loc_map,
                vmap,
                fr,
                data_map,
                st
            )
        )
    } else if ((opstr == "l.store.rel") || (opstr == "l.store.sc")) {
        let has_ty = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
        let mty = (if al_truthy(&(has_ty)) { xa_air_v_op_arg1(head(args)).to_string() } else { "i64" });
        let rem = (if al_truthy(&(has_ty)) { tail(args) } else { args });
        if (mty == "i16") {
            xa_be_x64_emit_sub64_atomic("store", "i16", None, rem, loc_map, vmap, fr, data_map, st)
        } else {
            xa_be_x64_emit_store(args, (opstr == "l.store.sc"), loc_map, vmap, fr, data_map, st)
        }
    } else if (opstr == "l.sys") {
        let sys_regs = vec!["rax", "rdi", "rsi", "rdx", "r10", "r8", "r9"];
        let a0 = head(args);
        let sys_args = if al_eq(xa_air_v_op_tag(a0), sym("imm-sym")) {
            {
                let sname = string_downcase(xa_air_v_op_arg1(a0));
                let snum = xa_be_x64_sys_num(sname);
                if snum.is_none() {
                    panic!("{}", concat("Unknown Linux x86-64 syscall name in l.sys: ", sname));
                } else {
                    cons(vec![sym("imm-i"), snum], tail(args))
                }
            }
        } else {
            args
        };
        let sp = xa_be_x64_mv_reg_pairs_typed(sys_args, sys_regs, None, loc_map, vmap, None, None);
        let movs = (if head(sp).is_none() { None } else { xa_air_ra_resolve_parcopy(head(sp), "r11") });
        let __th_1 = if (pairp(movs) && al_eq(head(movs), sym("err"))) {
            panic!("{}", concat("Syscall parcopy error: ", nth(1, movs)))
        } else {
            xa_be_x64_emit_parcopy_movs(movs, fr, st)
        };
        let __th_2 = xa_be_x64_load_imm_typed_args(tail(sp), loc_map, vmap, fr, data_map, __th_1);
        let __th_3 = xa_be_x64_emit(vec![53], __th_2);
        xa_be_x64_store_gpr(d0_xloc, 0, __th_3)
    } else if (opstr == "l.spin-hint") {
        xa_be_x64_emit(vec![75], st)
    } else {
        panic!("{}", concat("Unsupported AIR-L instruction in xa_be_x64: ", opstr));
    }
}

/// `l.a*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
pub fn xa_be_x64_lower_inst_op_la(ins: Val, ipos: Val, air_fn: Val, ctx: Val, st: Val, opstr: Val, c0: Val, c2: Val, args: Val, dsts: Val, data_map: Val, loc_map: Val, vmap: Val, fr: Val, valtbl: Val, has_d0: Val, d0: Val, d0_ty: Val, d0_xloc: Val) -> Val {
    if (opstr == "l.add") {
        xa_be_x64_emit_alu_gpr(
            23,
            11,
            d0_xloc,
            nth(0, args),
            nth(1, args),
            d0_ty.to_string(),
            loc_map,
            vmap,
            fr,
            data_map,
            st
        )
    } else if (opstr == "l.and") {
        xa_be_x64_emit_alu_gpr(
            26,
            31,
            d0_xloc,
            nth(0, args),
            nth(1, args),
            d0_ty.to_string(),
            loc_map,
            vmap,
            fr,
            data_map,
            st
        )
    } else if (opstr == "l.alloc") {
        xa_be_x64_emit_alloc(
            d0_xloc,
            args,
            xa_air_inst_attrs(ins),
            None,
            valtbl,
            loc_map,
            vmap,
            fr,
            data_map,
            xa_be_x64_csp_saves(ctx, ipos),
            st
        )
    } else if (opstr == "l.addr") {
        let r_d = (if (xa_be_x64_op_gpr_id(d0_xloc) >= 0) { xa_be_x64_op_gpr_id(d0_xloc) } else { 11 });
        let __th_1 = st;
        let __th_2 = xa_be_x64_load_op_gpr(nth(0, args), r_d, loc_map, vmap, fr, None, data_map, __th_1);
        let __th_3 = xa_be_x64_emit(vec![31, r_d, -8], __th_2);
        xa_be_x64_store_gpr(d0_xloc, r_d, __th_3)
    } else if ((opstr == "l.add.ovf") || (opstr == "l.add.c")) {
        let d1_xloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(nth(1, dsts)), loc_map, vmap, fr);
        xa_be_x64_emit_alu_ovf(
            23,
            (if (opstr == "l.add.c") { "b" } else { "o" }),
            d0_xloc,
            d1_xloc,
            nth(0, args),
            nth(1, args),
            loc_map,
            vmap,
            fr,
            data_map,
            st
        )
    } else if (opstr == "l.alloc.fill") {
        xa_be_x64_emit_alloc(
            d0_xloc,
            args,
            xa_air_inst_attrs(ins),
            true,
            valtbl,
            loc_map,
            vmap,
            fr,
            data_map,
            None,
            st
        )
    } else if (opstr == "l.alloca") {
        let dname = xa_air_v_dst_name(d0).to_string();
        let aoff = xa_be_x64_fr_alloca_map(fr).get(dname);
        if aoff.is_none() {
            panic!("{}", concat("Missing alloca frame slot for: ", dname));
        } else {
            let eff_off = (xa_be_x64_fr_alloca_base(fr) + aoff);
            let dg = xa_be_x64_op_gpr_id(d0_xloc);
            let r_d = (if (dg >= 0) { dg } else { 11 });
            let st1 = if al_truthy(&(xa_be_x64_i32_fits(eff_off))) {
                xa_be_x64_emit(vec![14, r_d, 5, eff_off], st)
            } else {
                {
                    let __th_1 = st;
                    let __th_2 = xa_be_x64_emit(vec![4, r_d, eff_off], __th_1);
                    xa_be_x64_emit(vec![23, r_d, 5], __th_2)
                }
            };
            xa_be_x64_store_gpr(d0_xloc, r_d, st1)
        }
    } else {
        panic!("{}", concat("Unsupported AIR-L instruction in xa_be_x64: ", opstr));
    }
}

/// `l.l*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
pub fn xa_be_x64_lower_inst_op_ll(ins: Val, ipos: Val, air_fn: Val, ctx: Val, st: Val, opstr: Val, c0: Val, c2: Val, args: Val, dsts: Val, data_map: Val, loc_map: Val, vmap: Val, fr: Val, valtbl: Val, has_d0: Val, d0: Val, d0_ty: Val, d0_xloc: Val) -> Val {
    if ((opstr == "l.load") || (opstr == "l.load.imm")) {
        xa_be_x64_emit_load(d0_xloc, args, d0_ty, None, loc_map, vmap, fr, data_map, st)
    } else if (opstr == "l.loadx") {
        xa_be_x64_emit_loadx(d0_xloc, args, d0_ty, loc_map, vmap, fr, data_map, st)
    } else if (opstr == "l.lt") {
        xa_be_x64_emit_cmp_b1("l", d0_xloc, nth(0, args), nth(1, args), loc_map, vmap, fr, data_map, st)
    } else if (opstr == "l.le") {
        xa_be_x64_emit_cmp_b1("le", d0_xloc, nth(0, args), nth(1, args), loc_map, vmap, fr, data_map, st)
    } else if ((opstr == "l.load.vol") || (opstr == "l.load.acq") || (opstr == "l.load.sc")) {
        xa_be_x64_emit_load(
            d0_xloc,
            args,
            d0_ty,
            ((opstr == "l.load.acq") || (opstr == "l.load.sc")),
            loc_map,
            vmap,
            fr,
            data_map,
            st
        )
    } else {
        panic!("{}", concat("Unsupported AIR-L instruction in xa_be_x64: ", opstr));
    }
}

/// `v` dispatch arm extracted from `xa-be-x64-lower-inst-op` to keep the main dispatcher under the 150-LOC fn cap.
pub fn xa_be_x64_lower_inst_op_v(ins: Val, ipos: Val, air_fn: Val, ctx: Val, st: Val, opstr: Val, c0: Val, c2: Val, args: Val, dsts: Val, data_map: Val, loc_map: Val, vmap: Val, fr: Val, valtbl: Val, has_d0: Val, d0: Val, d0_ty: Val, d0_xloc: Val) -> Val {
    let fast = xa_be_x64_emit_v_fast(opstr, args, d0_xloc, d0_ty, valtbl, loc_map, vmap, fr, st);
    if (!fast.is_none()) {
        fast
    } else if ((opstr == "v.pack") && al_truthy(&(xa_be_x64_wide_ty_p(d0_ty)))) {
        let rem = if (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type"))) {
            tail(args)
        } else {
            args
        };
        let dx = xa_be_x64_op_xmm_id(d0_xloc);
        let ax = (if pairp(rem) { xa_be_x64_v_op_xid(nth(0, rem), loc_map, vmap, fr) } else { -1 });
        let bx = if (pairp(rem) && pairp(tail(rem))) {
            xa_be_x64_v_op_xid(nth(1, rem), loc_map, vmap, fr)
        } else {
            -1
        };
        if ((dx >= 0) && (ax >= 0) && (bx >= 0)) {
            xa_be_x64_emit(vec![257, dx, ax, bx, 1], st)
        } else {
            panic!("{}", concat("x64 SIMD: 256-bit v.pack requires register-resident vectors: dst ", format_sexp(d0_xloc)));
        }
    } else if ((opstr == "v.extract") &&
        al_truthy(&(xa_be_x64_v_wide_inst_p(opstr, args, d0_ty, valtbl))) &&
        pairp(d0_ty) &&
        al_eq(head(d0_ty), sym("vec")) &&
        (xa_be_x64_v_bytes(d0_ty) == 16) &&
        al_truthy(&({
            let rem = if (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type"))) {
                tail(args)
            } else {
                args
            };
            let sx = (if pairp(rem) { xa_be_x64_v_op_xid(nth(0, rem), loc_map, vmap, fr) } else { -1 });
            let k = (if (pairp(rem) && pairp(tail(rem))) { xa_air_v_op_arg1(nth(1, rem)) } else { -1 });
            ((sx >= 0) && ((k == 0) || (k == 1)))
        }))) {
        let rem = if (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type"))) {
            tail(args)
        } else {
            args
        };
        let sx = xa_be_x64_v_op_xid(nth(0, rem), loc_map, vmap, fr);
        let k = xa_air_v_op_arg1(nth(1, rem));
        if (k == 0) {
            xa_be_x64_store_xmm(d0_xloc, sx, fr, st)
        } else {
            let tx = xa_be_x64_pick_xmm_temp(fr, vec![sx]);
            let tmp0 = xa_be_x64_fr_tmp0(fr);
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit_xmm_tmp_save(fr, 5, tmp0, tx, __th_1);
            let __th_3 = xa_be_x64_emit(vec![112, tx, sx, 1], __th_2);
            let __th_4 = xa_be_x64_store_xmm(d0_xloc, tx, fr, __th_3);
            xa_be_x64_emit_xmm_tmp_rest(fr, tx, 5, tmp0, __th_4)
        }
    } else if al_truthy(&(xa_be_x64_v_wide_inst_p(opstr, args, d0_ty, valtbl))) {
        panic!("{}", concat("x64 SIMD: 256-bit ", concat(opstr, concat(" has no lowering for these operands (it needs register-resident vectors and a supported op and lane type): dst ", concat(format_sexp(d0_xloc), concat(" args ", format_sexp(args)))))));
    } else if (opstr == "v.load") {
        let has_ty = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
        let rem = (if al_truthy(&(has_ty)) { tail(args) } else { args });
        xa_be_x64_emit_v_load(d0_xloc, d0_ty, rem, loc_map, vmap, fr, data_map, st)
    } else if (opstr == "v.store") {
        let has_ty = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
        let rem = (if al_truthy(&(has_ty)) { tail(args) } else { args });
        let vty = if al_truthy(&(has_ty)) {
            xa_air_v_op_arg1(head(args))
        } else {
            xa_air_v_op_type(nth(2, rem), valtbl)
        };
        xa_be_x64_emit_v_store(vty, rem, loc_map, vmap, fr, data_map, st)
    } else if ((opstr == "v.add") ||
        (opstr == "v.sub") ||
        (opstr == "v.mul") ||
        (opstr == "v.min") ||
        (opstr == "v.max") ||
        (opstr == "v.cmpeq") ||
        (opstr == "v.cmpgt") ||
        (opstr == "v.div")) {
        xa_be_x64_emit_v_binop(opstr, d0_xloc, args, valtbl, loc_map, vmap, fr, data_map, st)
    } else if (opstr == "v.sqrt") {
        xa_be_x64_emit_v_sqrt_mem(d0_xloc, head(args), loc_map, vmap, fr, data_map, st)
    } else if (opstr == "v.sdot") {
        xa_be_x64_emit_vsdot(d0_xloc, args, valtbl, loc_map, vmap, fr, data_map, st)
    } else if ((opstr == "v.f16.widen") || (opstr == "v.f16.narrow")) {
        xa_be_x64_emit_f16(ins, d0_xloc, loc_map, vmap, fr, data_map, st)
    } else if (opstr == "v.fma") {
        xa_be_x64_emit_v_fma(ins, d0_xloc, args, valtbl, loc_map, vmap, fr, data_map, st)
    } else if (opstr == "v.movemask") {
        let has_ty = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
        let src_op = (if al_truthy(&(has_ty)) { nth(1, args) } else { head(args) });
        xa_be_x64_emit_v_movemask(d0_xloc, src_op, valtbl, loc_map, vmap, fr, data_map, st)
    } else if ((opstr == "v.pack") || (opstr == "v.packh")) {
        let rem = if (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type"))) {
            tail(args)
        } else {
            args
        };
        xa_be_x64_emit_xmm_binop_ex(
            (if (opstr == "v.packh") { 102 } else { 101 }),
            d0_xloc,
            nth(0, rem),
            nth(1, rem),
            loc_map,
            vmap,
            fr,
            data_map,
            st,
            "f64",
            None,
            true
        )
    } else if (opstr == "v.broadcast") {
        let has_ty = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
        let src_op = (if al_truthy(&(has_ty)) { nth(1, args) } else { head(args) });
        xa_be_x64_emit_v_broadcast(d0_xloc, d0_ty, src_op, loc_map, vmap, fr, data_map, st)
    } else if (opstr == "v.reduce") {
        xa_be_x64_emit_v_reduce(d0_xloc, args, valtbl, loc_map, vmap, fr, data_map, st)
    } else if ((opstr == "v.or") || (opstr == "v.and") || (opstr == "v.xor")) {
        xa_be_x64_emit_xmm_binop_ex(
            (if (opstr == "v.or") { 83 } else { (if (opstr == "v.and") { 195 } else { 168 }) }),
            d0_xloc,
            nth(0, args),
            nth(1, args),
            loc_map,
            vmap,
            fr,
            data_map,
            st,
            "i64",
            None,
            true
        )
    } else if (opstr == "v.widen") {
        let has_ty = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
        let src_op = (if al_truthy(&(has_ty)) { nth(1, args) } else { head(args) });
        xa_be_x64_emit_v_widen_mem(src_op, d0_xloc, d0_ty, loc_map, vmap, fr, data_map, st)
    } else if (opstr == "v.extract") {
        let has_ty = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
        let rem = (if al_truthy(&(has_ty)) { tail(args) } else { args });
        let src_op = nth(0, rem);
        let k = xa_air_v_op_arg1(nth(1, rem));
        let s_xloc = if al_eq(xa_air_v_op_tag(src_op), sym("var")) {
            xa_be_x64_vreg_loc(xa_air_v_op_arg1(src_op), loc_map, vmap, fr)
        } else {
            None
        };
        let sx = (if s_xloc.is_none() { -1 } else { xa_be_x64_op_xmm_id(s_xloc) });
        let dx = xa_be_x64_op_xmm_id(d0_xloc);
        let f64_p = ((d0_ty.to_string() == "f64") && ((k == 0) || (k == 1)));
        if (al_truthy(&(f64_p)) && (k == 0) && (sx >= 0)) {
            xa_be_x64_store_xmm(d0_xloc, sx, fr, st)
        } else if (al_truthy(&(f64_p)) &&
            pairp(s_xloc) &&
            (al_eq(head(s_xloc), sym("mem")) || al_eq(head(s_xloc), sym("mem-simd"))) &&
            numberp(tail(s_xloc)) &&
            (dx >= 0)) {
            xa_be_x64_emit(vec![95, dx, 5, al_wrap((tail(s_xloc) + al_wrap((k * 8))))], st)
        } else if (al_truthy(&(f64_p)) &&
            pairp(s_xloc) &&
            (al_eq(head(s_xloc), sym("mem")) || al_eq(head(s_xloc), sym("mem-simd"))) &&
            numberp(tail(s_xloc)) &&
            al_truthy(&(xa_be_x64_xmm_free_p(fr, 15)))) {
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit(vec![95, 15, 5, al_wrap((tail(s_xloc) + al_wrap((k * 8))))], __th_1);
            xa_be_x64_store_xmm(d0_xloc, 15, fr, __th_2)
        } else if (al_truthy(&(f64_p)) &&
            (k == 1) &&
            (sx >= 0) &&
            (dx < 0) &&
            al_truthy(&(xa_be_x64_xmm_free_p(fr, 15)))) {
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit(vec![152, 15, sx], __th_1);
            let __th_3 = xa_be_x64_emit(vec![102, 15, 15], __th_2);
            xa_be_x64_store_xmm(d0_xloc, 15, fr, __th_3)
        } else {
            xa_be_x64_emit_v_extract_mem(src_op, k, d0_xloc, d0_ty, valtbl, loc_map, vmap, fr, data_map, st)
        }
    } else {
        panic!("{}", concat("Unsupported AIR-L instruction in xa_be_x64: ", opstr));
    }
}

/// `h` dispatch arm extracted from `xa-be-x64-lower-inst-op` to keep the main dispatcher under the 150-LOC fn cap.
pub fn xa_be_x64_lower_inst_op_h(ins: Val, ipos: Val, air_fn: Val, ctx: Val, st: Val, opstr: Val, c0: Val, c2: Val, args: Val, dsts: Val, data_map: Val, loc_map: Val, vmap: Val, fr: Val, valtbl: Val, has_d0: Val, d0: Val, d0_ty: Val, d0_xloc: Val) -> Val {
    if (opstr == "h.const") {
        xa_be_x64_store_const_xloc(d0_xloc, head(args), true, data_map, st)
    } else if (opstr == "h.refine") {
        xa_be_x64_move_op_to_xloc(d0_xloc, head(args), loc_map, vmap, fr, None, data_map, st)
    } else if (opstr == "h.clo.new") {
        xa_be_x64_emit_clo_new(d0_xloc, args, ctx[0], loc_map, vmap, fr, data_map, st)
    } else if (opstr == "h.mv.call") {
        xa_be_x64_emit_call_clo(dsts, args, loc_map, vmap, fr, valtbl, data_map, st)
    } else if (opstr == "h.arena.enter") {
        xa_be_x64_emit(vec![9, "rt_arena_enter"], st)
    } else if (opstr == "h.arena.exit") {
        xa_be_x64_emit_arena_exit(dsts, args, ipos, ctx[5], loc_map, vmap, fr, data_map, st)
    } else if (opstr == "h.catch.enter") {
        xa_be_x64_emit_catch_enter(args, ctx[6], ctx[7], st)
    } else if (opstr == "h.catch.exit") {
        let __th_1 = st;
        let __th_2 = xa_be_x64_emit(vec![70, 11, 208], __th_1);
        let __th_3 = xa_be_x64_emit(vec![2, 11, 11, 0], __th_2);
        let __th_4 = xa_be_x64_emit(vec![71, 208, 11], __th_3);
        xa_be_x64_emit(vec![163, 11, 11], __th_4)
    } else {
        panic!("{}", concat("Unsupported AIR-L instruction in xa_be_x64: ", opstr));
    }
}

/// Emit zero-scrubs for caller-saved MV regs rcx(1)/rdx(2)/r8(8) not holding any live handler param in `xlocs`.
pub fn xa_be_x64_scrub_unused_mv_regs(xlocs: Val, lives: Val, mask: Val, st: Val) -> Val {
    if xlocs.is_none() {
        let st1 = (if ((mask & 2) == 0) { xa_be_x64_emit(vec![163, 1, 1], st) } else { st });
        let st2 = (if ((mask & 4) == 0) { xa_be_x64_emit(vec![163, 2, 2], st1) } else { st1 });
        if ((mask & 256) == 0) {
            xa_be_x64_emit(vec![163, 8, 8], st2)
        } else {
            st2
        }
    } else {
        let g = (if al_truthy(&(head(lives))) { xa_be_x64_op_gpr_id(head(xlocs)) } else { -1 });
        xa_be_x64_scrub_unused_mv_regs(tail(xlocs), tail(lives), (if (g >= 0) { (mask | al_wrap((1 << (g & 63)))) } else { mask }), st)
    }
}

/// `c` dispatch arm extracted from `xa-be-x64-lower-inst-op` (argument setup, call, results; see
/// `xa-be-x64-lower-inst-op-c` for the cold-block save plan around it).
pub fn xa_be_x64_lower_call_op(ins: Val, ctx: Val, st: Val, opstr: Val, args: Val, dsts: Val, data_map: Val, loc_map: Val, vmap: Val, fr: Val, valtbl: Val) -> Val {
    let rdsts = xa_be_x64_mv_live_dsts(dsts, ctx[8]);
    if ((opstr == "call") || (opstr == "call.u")) {
        let cname = xa_air_v_callee_name(args);
        let flbl = xa_be_x64_fn_lbl(cname, ctx[0]);
        let exact_p = (
            (xa_list_len(rdsts) > 1) &&
            (!((xa_air_v_get_attr(xa_air_inst_attrs(ins), "mv-exact")).is_none()))
        );
        let st0 = if ((xa_list_len(rdsts) > 1) && (!al_truthy(&(exact_p)))) {
            xa_be_x64_emit(vec![150, 224, 0], st)
        } else {
            st
        };
        let st1 = {
            let __th_1 = st0;
            let __th_2 = xa_be_x64_emit_fixed_args_setup(tail(args), None, valtbl, loc_map, vmap, fr, data_map, __th_1);
            xa_be_x64_emit(vec![9, flbl], __th_2)
        };
        if al_truthy(&(exact_p)) {
            xa_be_x64_emit_recv_exact(rdsts, loc_map, vmap, fr, st1)
        } else {
            xa_be_x64_mv_post_clear(dsts, rdsts, xa_be_x64_emit_recv_results(rdsts, loc_map, vmap, fr, st1))
        }
    } else if (opstr == "call.rt") {
        xa_be_x64_mv_post_clear(
            dsts,
            rdsts,
            xa_be_x64_emit_call_rt(rdsts, args, loc_map, vmap, fr, valtbl, data_map, st)
        )
    } else if (opstr == "call.ext") {
        let td = (if (ctx.len() > 13) { ctx[13] } else { None });
        xa_be_x64_emit_call_ext_td(dsts, args, loc_map, vmap, fr, valtbl, data_map, td, st)
    } else if (opstr == "call.ext.raw") {
        let td = (if (ctx.len() > 13) { ctx[13] } else { None });
        xa_be_x64_emit_call_ext_raw_td(dsts, args, loc_map, vmap, fr, valtbl, data_map, td, st)
    } else if (opstr == "call.clo") {
        xa_be_x64_mv_post_clear(
            dsts,
            rdsts,
            xa_be_x64_emit_call_clo(rdsts, args, loc_map, vmap, fr, valtbl, data_map, st)
        )
    } else {
        panic!("{}", concat("Unsupported AIR-L instruction in xa_be_x64: ", opstr));
    }
}

/// Count 64-bit integer multiply nodes in Mode-4 prep DAG `tdag` (`0..n-1`).
pub fn xa_be_x64_lf_prep_mul_cnt(tdag: Val, i: i64, n: i64, acc: i64) -> i64 {
    if (i >= n) {
        acc
    } else {
        let nd = al_vec_ref(tdag, i);
        xa_be_x64_lf_prep_mul_cnt(tdag, al_wrap((i + 1)), n, if (al_eq(head(nd), sym("bin")) && al_eq(nth(1, nd), sym("mul"))) {
            al_wrap((acc + 1))
        } else {
            acc
        })
    }
}

/// Prepend 4 forward scalar lanes loading `[base + u-idx + disp + 8*j]` followed by `lane0` onto reversed `acc`.
// local
fn xa_be_x64_lf_sc32_lanes(dst: Val, base: Val, u_idx: Val, disp: Val, lane0: Val, j: i64, acc: Val) -> Val {
    if (j >= 4) {
        acc
    } else {
        xa_be_x64_lf_sc32_lanes(dst, base, u_idx, disp, lane0, al_wrap((j + 1)), xa_rev_prepend(lane0, cons(vec![187, dst, base, u_idx, (disp + al_wrap((8 * j)))], acc)))
    }
}

/// Build a 4x-unrolled scalar untagged byte-index IV loop for Mode-4 serial-mul folds whose prep DAG has <= 2 muls.
/// Runs at the exact serial fold latency floor without 256-bit cross-domain extract or per-lane `sar` overhead.
pub fn xa_be_x64_lf_build_sc32(lh: Val, lf: Val, u_idx: Val, exit_live: Val, orig_rev: Val, cmod: Val) -> Val {
    let kind = nth(0, lf);
    let cnt = nth(1, lf);
    let lim = nth(2, lf);
    let idx_r = nth(3, lf);
    let step = nth(4, lf);
    let base = nth(5, lf);
    let disp = nth(6, lf);
    let dst = nth(15, lf);
    let lane0 = nth(16, lf);
    let jlr_p = al_eq(kind, sym("jl-r"));
    let al = xa_be_x64_avx_alloc_lbls((if al_truthy(&(jlr_p)) { 3 } else { 1 }), cmod, None);
    let ls = head(al);
    let cm1 = tail(al);
    let l_lp = nth(0, ls);
    let l_orig = (if al_truthy(&(jlr_p)) { nth(1, ls) } else { None });
    let l_done = (if al_truthy(&(jlr_p)) { nth(2, ls) } else { None });
    let p0 = vec![vec![0, lh]];
    let p1 = if al_truthy(&(jlr_p)) {
        cons(vec![5, "o", l_orig], cons(vec![11, u_idx, step], cons(vec![1, u_idx, lim], p0)))
    } else {
        p0
    };
    let p2 = if (step == 256) {
        cons(vec![36, u_idx, 3], cons(vec![1, u_idx, cnt], p1))
    } else {
        cons(vec![1, u_idx, cnt], p1)
    };
    let b0 = cons(vec![0, l_lp], cons(vec![191], p2));
    let b1 = xa_be_x64_lf_sc32_lanes(dst, base, u_idx, disp, lane0, 0, b0);
    let b2 = cons(
        vec![5, "l", l_lp],
        cons(
            (if al_truthy(&(jlr_p)) { vec![22, cnt, lim] } else { vec![10, cnt, lim] }),
            cons(vec![11, cnt, step], cons(vec![11, u_idx, 32], b1))
        )
    );
    let e1 = if ((idx_r >= 0) && (step == 256) && (!((exit_live & al_wrap((1 << (idx_r & 63)))) == 0))) {
        cons(vec![36, idx_r, 3], cons(vec![1, idx_r, cnt], b2))
    } else {
        b2
    };
    if (!al_truthy(&(jlr_p))) {
        cons(reverse(e1), cm1)
    } else {
        let sc = cons(
            vec![0, l_orig],
            xa_append_fast(xa_be_x64_avx_retarget_sc(orig_rev, l_orig), vec![vec![0, l_done]])
        );
        cons(xa_rev_prepend(cons(vec![7, l_done], e1), sc), cm1)
    }
}

/// Collect extra invariant operands and mask flags (`oy` for `not`, `zy` for `neg`) needed by Mode-5 `fops`.
/// Returns `(list extra-invs need-oy need-zy)` or nil if any op in `fops` is unsupported by 256-bit AVX-512VL+DQ.
// local
fn xa_be_x64_st_512_scan_fops(fops: Val, ex: Val, oy: Val, zy: Val) -> Val {
    if fops.is_none() {
        vec![reverse(ex), oy, zy]
    } else {
        let f = head(fops);
        let op = nth(0, f);
        let arg = nth(1, f);
        if al_eq(op, sym("not")) {
            xa_be_x64_st_512_scan_fops(tail(fops), ex, true, zy)
        } else if al_eq(op, sym("neg")) {
            xa_be_x64_st_512_scan_fops(tail(fops), ex, oy, true)
        } else if (al_eq(op, sym("shl")) || al_eq(op, sym("shr")) || al_eq(op, sym("ror"))) {
            if (numberp(arg) && (!f64p(arg)) && (arg >= 0) && (arg <= 63)) {
                xa_be_x64_st_512_scan_fops(tail(fops), ex, oy, zy)
            } else {
                None
            }
        } else if (al_eq(op, sym("add")) ||
            al_eq(op, sym("sub")) ||
            al_eq(op, sym("xor")) ||
            al_eq(op, sym("and")) ||
            al_eq(op, sym("or")) ||
            al_eq(op, sym("mul"))) {
            if al_eq(arg, sym("k")) {
                xa_be_x64_st_512_scan_fops(tail(fops), ex, oy, zy)
            } else if (pairp(arg) && (al_eq(head(arg), sym("reg")) || al_eq(head(arg), sym("imm")))) {
                xa_be_x64_st_512_scan_fops(tail(fops), (if al_truthy(&(member(arg, ex))) { ex } else { cons(arg, ex) }), oy, zy)
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Emit a single 256-bit AVX-512VL+DQ binary op (`add/sub/xor/and/or` or `mul` via `op 264 vpmullq`).
// local
fn xa_be_x64_st_512_bin(op: Val, d: Val, s1: Val, s2: Val) -> Val {
    if al_eq(op, sym("mul")) {
        vec![264, d, s1, s2]
    } else {
        xa_be_x64_avx_v256_bin(op, d, s1, s2)
    }
}

/// Decrement remaining use count of `cid` in Mode-5 AVX-512VL+DQ DAG emission, returning `(cons rem1 free1)`.
// local
fn xa_be_x64_st_512_dec(cid: Val, keep_y: Val, tdag: Val, rem: Val, loc: Val, free: Val) -> Val {
    let r1 = al_wrap((al_vec_ref(rem, cid) - 1));
    let rem1 = i64_vec_set(rem, cid, r1);
    let tag = head(al_vec_ref(tdag, cid));
    if ((!(al_eq(tag, sym("inv")))) &&
        (!(al_eq(tag, sym("iv")))) &&
        (!(al_eq(tag, sym("acc")))) &&
        (r1 == 0) &&
        (!(al_vec_ref(loc, cid) == keep_y))) {
        cons(rem1, cons(al_vec_ref(loc, cid), free))
    } else {
        cons(rem1, free)
    }
}

/// True when DAG node `cid` is a non-pinned temp whose last remaining use is the current op.
// local
fn xa_be_x64_st_512_dies_p(cid: Val, tdag: Val, rem: Val) -> Val {
    let tag = head(al_vec_ref(tdag, cid));
    (
        (!(al_eq(tag, sym("inv")))) &&
        ((!(al_eq(tag, sym("iv")))) && ((!(al_eq(tag, sym("acc")))) && (al_vec_ref(rem, cid) == 1)))
    )
}

/// Emit 256-bit AVX-512VL+DQ prep DAG nodes `i..n-1` (`vpmullq` for `mul`, `vprolq` for `ror`), or nil on exhaustion.
// local
fn xa_be_x64_st_512_dag(i: i64, n: i64, tdag: Val, rem: Val, loc: Val, inv_ys: Val, oy: i64, zy: i64, free: Val, acc: Val) -> Val {
    if (i >= n) {
        vec![loc, free, acc]
    } else {
        let nd = al_vec_ref(tdag, i);
        let tag = head(nd);
        if al_eq(tag, sym("inv")) {
            xa_be_x64_st_512_dag(al_wrap((i + 1)), n, tdag, rem, i64_vec_set(loc, i, al_vec_ref(inv_ys, nth(1, nd))), inv_ys, oy, zy, free, acc)
        } else if al_eq(tag, sym("un")) {
            let op = nth(1, nd);
            let a = nth(2, nd);
            let ra = al_vec_ref(loc, a);
            let ru = xa_be_x64_st_512_dies_p(a, tdag, rem);
            if ((!al_truthy(&(ru))) && free.is_none()) {
                None
            } else {
                let d = (if al_truthy(&(ru)) { ra } else { head(free) });
                let f1 = (if al_truthy(&(ru)) { free } else { tail(free) });
                let ins = (if al_eq(op, sym("not")) { vec![113, d, ra, oy] } else { vec![249, d, zy, ra] });
                let dr = xa_be_x64_st_512_dec(a, d, tdag, rem, loc, f1);
                xa_be_x64_st_512_dag(al_wrap((i + 1)), n, tdag, head(dr), i64_vec_set(loc, i, d), inv_ys, oy, zy, tail(dr), cons(ins, acc))
            }
        } else if al_eq(tag, sym("sh")) {
            let op = nth(1, nd);
            let a = nth(2, nd);
            let k = nth(3, nd);
            let ra = al_vec_ref(loc, a);
            let ru = xa_be_x64_st_512_dies_p(a, tdag, rem);
            if ((k < 0) || (k > 63) || ((!al_truthy(&(ru))) && free.is_none())) {
                None
            } else {
                let d = (if al_truthy(&(ru)) { ra } else { head(free) });
                let f1 = (if al_truthy(&(ru)) { free } else { tail(free) });
                let a1 = (if (al_eq(op, sym("ror")) && (k == 0)) { (if (d == ra) { acc } else { cons(vec![174, d, ra, ra], acc) }) } else { (if al_eq(op, sym("ror")) { cons(vec![265, d, ra, al_wrap((64 - k))], acc) } else { (if al_eq(op, sym("shr")) { cons(vec![253, d, ra, k], acc) } else { cons(vec![254, d, ra, k], acc) }) }) });
                let dr = xa_be_x64_st_512_dec(a, d, tdag, rem, loc, f1);
                xa_be_x64_st_512_dag(al_wrap((i + 1)), n, tdag, head(dr), i64_vec_set(loc, i, d), inv_ys, oy, zy, tail(dr), a1)
            }
        } else if al_eq(tag, sym("bin")) {
            let op = nth(1, nd);
            let a = nth(2, nd);
            let b = nth(3, nd);
            let ra = al_vec_ref(loc, a);
            let rb = al_vec_ref(loc, b);
            let ra_ok = xa_be_x64_st_512_dies_p(a, tdag, rem);
            let rb_ok = (if (!al_truthy(&(ra_ok))) { xa_be_x64_st_512_dies_p(b, tdag, rem) } else { None });
            let ru = (if al_truthy(&(ra_ok)) { ra_ok } else { rb_ok });
            if ((!al_truthy(&(ru))) && free.is_none()) {
                None
            } else {
                let d = (if al_truthy(&(ra_ok)) { ra } else { (if al_truthy(&(rb_ok)) { rb } else { head(free) }) });
                let f1 = (if al_truthy(&(ru)) { free } else { tail(free) });
                let a1 = cons(xa_be_x64_st_512_bin(op, d, ra, rb), acc);
                let d1 = xa_be_x64_st_512_dec(a, d, tdag, rem, loc, f1);
                let d2 = xa_be_x64_st_512_dec(b, d, tdag, head(d1), loc, tail(d1));
                xa_be_x64_st_512_dag(al_wrap((i + 1)), n, tdag, head(d2), i64_vec_set(loc, i, d), inv_ys, oy, zy, tail(d2), a1)
            }
        } else {
            None
        }
    }
}

/// Emit 256-bit AVX-512VL+DQ fold ops `fops` updating 4-lane accumulator `ymm-v` from `res-y`, onto reversed `acc`.
// local
fn xa_be_x64_st_512_fops(fops: Val, ymm_v: i64, res_y: i64, oy: i64, zy: i64, fm: Val, acc: Val) -> Val {
    if fops.is_none() {
        acc
    } else {
        let f = head(fops);
        let op = nth(0, f);
        let arg = nth(1, f);
        let a1 = (if al_eq(op, sym("not")) { cons(vec![113, ymm_v, ymm_v, oy], acc) } else { (if al_eq(op, sym("neg")) { cons(vec![249, ymm_v, zy, ymm_v], acc) } else { (if al_eq(op, sym("shl")) { cons(vec![254, ymm_v, ymm_v, arg], acc) } else { (if al_eq(op, sym("shr")) { cons(vec![253, ymm_v, ymm_v, arg], acc) } else { (if al_eq(op, sym("ror")) { (if (arg == 0) { acc } else { cons(vec![265, ymm_v, ymm_v, al_wrap((64 - arg))], acc) }) } else { (if al_eq(arg, sym("k")) { cons(xa_be_x64_st_512_bin(op, ymm_v, ymm_v, res_y), acc) } else { cons(xa_be_x64_st_512_bin(op, ymm_v, ymm_v, fm.get(arg)), acc) }) }) }) }) }) });
        xa_be_x64_st_512_fops(tail(fops), ymm_v, res_y, oy, zy, fm, a1)
    }
}

/// Assign sequential YMM registers starting at `y` to `ex` invariants, returning `(list fm-map emit-acc next-y)`.
// local
fn xa_be_x64_st_512_bcast_ex(ex: Val, y: i64, tmp: Val, fm: Val, acc: Val) -> Val {
    if ex.is_none() {
        vec![fm, acc, y]
    } else {
        let ic = head(ex);
        let a1 = if al_eq(head(ic), sym("reg")) {
            cons(vec![256, y, y], cons(vec![259, y, tail(ic)], acc))
        } else {
            cons(vec![256, y, y], cons(vec![259, y, tmp], cons(vec![4, tmp, tail(ic)], acc)))
        };
        xa_be_x64_st_512_bcast_ex(tail(ex), al_wrap((y + 1)), tmp, map_put(fm, ic, y), a1)
    }
}

/// Emit `ns` 32-byte stripes of pure 256-bit AVX-512VL+DQ prep + fold onto reversed `acc`.
// local
fn xa_be_x64_st_512_stripes(base: Val, u_idx: Val, disp: Val, ns: i64, dag_rev: Val, ymm_v: i64, res_y: i64, oy: i64, zy: i64, fm: Val, fops: Val, acc: Val) -> Val {
    let a0 = xa_append_fast(dag_rev, cons(vec![210, 0, base, u_idx, disp, 0, 3], acc));
    let a1 = xa_be_x64_st_512_fops(fops, ymm_v, res_y, oy, zy, fm, a0);
    if (ns <= 1) {
        a1
    } else {
        xa_be_x64_st_512_stripes(base, u_idx, (disp + 32), al_wrap((ns - 1)), dag_rev, ymm_v, res_y, oy, zy, fm, fops, a1)
    }
}

/// Wrap an AVX2 Mode-5H result `pp` with an outer `rt_has_avx512vl_dq`-guarded pure 256-bit EVEX 4-lane stripe arm
/// using `op 264` (`vpmullq`) and `op 265` (`vprolq`), keeping `pp` intact as the AVX2/scalar fallback.
pub fn xa_be_x64_st_try_avx512(lh: Val, st: Val, exit_live: Val, pp: Val, g_tmp: Val, u_idx: Val, tdag: Val, invs: Val, rtid: Val, u1: Val, need_oy0: Val, need_zy0: Val, fops: Val) -> Val {
    let sf = xa_be_x64_st_512_scan_fops(fops, None, need_oy0, need_zy0);
    if (sf.is_none() || pp.is_none()) {
        pp
    } else {
        let ex = nth(0, sf);
        let need_oy = nth(1, sf);
        let need_zy = nth(2, sf);
        let kind = nth(0, st);
        let cnt = nth(1, st);
        let lim = nth(2, st);
        let idx_r = nth(3, st);
        let copy_r = nth(4, st);
        let step = nth(5, st);
        let tgd = nth(6, st);
        let ns = nth(7, st);
        let base = nth(8, st);
        let disp = nth(9, st);
        let vs = nth(10, st);
        let lim_r = (if al_eq(kind, sym("jl-r")) { lim } else { (if al_eq(kind, sym("jl-m")) { tail(lim) } else { -1 }) });
        let ninv = xa_list_len(invs);
        let nex = xa_list_len(ex);
        let y_ex = al_wrap((2 + ninv));
        let y_oy = al_wrap((y_ex + nex));
        let oy = (if al_truthy(&(need_oy)) { y_oy } else { -1 });
        let y_zy = (if al_truthy(&(need_oy)) { al_wrap((y_oy + 1)) } else { y_oy });
        let zy = (if al_truthy(&(need_zy)) { y_zy } else { -1 });
        let ymm_v = (if al_truthy(&(need_zy)) { al_wrap((y_zy + 1)) } else { y_zy });
        if ((ymm_v > 13) ||
            (!(al_truthy(&(xa_be_x64_i32_fits((disp + al_wrap((32 * al_wrap((ns - 1))))))))))) {
            pp
        } else {
            let inv_ys = xa_air_list_to_vec(xa_be_x64_st_512_seq(2, ninv, None));
            let fys = tail(xa_be_x64_avx_free_list(al_wrap((ymm_v + 1)), None));
            let loc0 = i64_vec_set(vec![-1; (tdag.len()) as usize], 0, 0);
            let dr = xa_be_x64_st_512_dag(1, tdag.len(), tdag, u1, loc0, inv_ys, oy, zy, fys, None);
            if dr.is_none() {
                pp
            } else {
                let res_y = al_vec_ref(nth(0, dr), rtid);
                let dag_rev = nth(2, dr);
                let al = xa_be_x64_avx_alloc_lbls(3, tail(pp), None);
                let ls = head(al);
                let cm1 = tail(al);
                let l_512 = nth(0, ls);
                let l_avx2 = nth(1, ls);
                let l_done = nth(2, ls);
                let a0 = vec![vec![0, lh]];
                let a1 = (if al_eq(kind, sym("jl-m")) { cons(
                    vec![5, "o", l_avx2],
                    cons(
                        vec![11, g_tmp, step],
                        cons(vec![5, "ge", l_avx2], cons(vec![22, cnt, g_tmp], cons(vec![2, g_tmp, 5, head(lim)], a0)))
                    )
                ) } else { (if al_eq(kind, sym("jl-r")) { cons(
                    vec![5, "o", l_avx2],
                    cons(
                        vec![11, g_tmp, step],
                        cons(vec![1, g_tmp, lim], cons(vec![5, "ge", l_avx2], cons(vec![22, cnt, lim], a0)))
                    )
                ) } else { cons(vec![5, "ge", l_avx2], cons(vec![10, cnt, lim], a0)) }) });
                let a2 = cons(
                    vec![5, "l", l_avx2],
                    cons(
                        vec![10, g_tmp, al_wrap((4 * step))],
                        cons(
                            vec![5, "o", l_avx2],
                            cons(
                                vec![24, g_tmp, cnt],
                                cons(
                                    (if al_eq(kind, sym("jl-m")) { vec![2, g_tmp, 5, head(lim)] } else { (if al_eq(kind, sym("jl-r")) { vec![1, g_tmp, lim] } else { vec![4, g_tmp, lim] }) }),
                                    a1
                                )
                            )
                        )
                    )
                );
                let p0 = cons(
                    vec![5, "e", l_avx2],
                    cons(vec![28, g_tmp, g_tmp], cons(vec![16, g_tmp, "rt_has_avx512vl_dq"], a2))
                );
                let p1 = xa_be_x64_avx_emit_consts(invs, 0, inv_ys, HashMap::new(), u_idx, p0);
                let exr = xa_be_x64_st_512_bcast_ex(ex, y_ex, u_idx, HashMap::new(), p1);
                let fm = nth(0, exr);
                let p2 = xa_be_x64_avx_emit_v256_masks(
                    vec![None, None, oy, zy, None, None, None, None, None, None],
                    nth(1, exr)
                );
                let p3 = cons(
                    vec![257, ymm_v, ymm_v, 0, 1],
                    cons(
                        vec![252, 0, 0, 1],
                        cons(
                            vec![259, 1, nth(3, vs)],
                            cons(
                                vec![259, 0, nth(2, vs)],
                                cons(
                                    vec![252, ymm_v, ymm_v, 0],
                                    cons(vec![259, 0, nth(1, vs)], cons(vec![259, ymm_v, nth(0, vs)], p2))
                                )
                            )
                        )
                    )
                );
                let p4 = (if al_eq(kind, sym("jl-m")) { cons(vec![2, lim_r, 5, head(lim)], p3) } else { p3 });
                let p5 = if al_truthy(&(tgd)) {
                    cons(vec![36, u_idx, 3], cons(vec![1, u_idx, cnt], p4))
                } else {
                    cons(vec![1, u_idx, cnt], p4)
                };
                let b0 = cons(vec![0, l_512], cons(vec![191], p5));
                let b1 = xa_be_x64_st_512_stripes(base, u_idx, disp, ns, dag_rev, ymm_v, res_y, oy, zy, fm, fops, b0);
                let b2 = cons(
                    vec![5, "l", l_512],
                    cons(
                        (if al_eq(kind, sym("jl-i")) { vec![10, cnt, lim] } else { vec![22, cnt, lim_r] }),
                        cons(vec![11, cnt, step], cons(vec![11, u_idx, al_wrap((32 * ns))], b1))
                    )
                );
                let e0 = cons(
                    vec![260, nth(3, vs), 1],
                    cons(
                        vec![255, 1, 0, 238],
                        cons(
                            vec![260, nth(2, vs), 0],
                            cons(
                                vec![260, nth(1, vs), 1],
                                cons(vec![255, 1, ymm_v, 238], cons(vec![260, nth(0, vs), ymm_v], cons(vec![258, 0, ymm_v, 1], b2)))
                            )
                        )
                    )
                );
                let e1 = cons(vec![105], e0);
                let e2 = if ((copy_r >= 0) && (!((exit_live & al_wrap((1 << (copy_r & 63)))) == 0))) {
                    cons(vec![1, copy_r, cnt], e1)
                } else {
                    e1
                };
                let e3 = if ((idx_r >= 0) && (!((exit_live & al_wrap((1 << (idx_r & 63)))) == 0))) {
                    cons(vec![36, idx_r, 3], cons(vec![1, idx_r, cnt], e2))
                } else {
                    e2
                };
                let fb = cons(vec![0, l_avx2], xa_append_fast(tail(head(pp)), vec![vec![0, l_done]]));
                cons(xa_rev_prepend(cons(vec![7, l_done], e3), fb), cm1)
            }
        }
    }
}

/// Build sequential integer list `[start, start + cnt)` in forward order.
// local
fn xa_be_x64_st_512_seq(start: i64, cnt: i64, acc: Val) -> Val {
    if (cnt <= 0) {
        reverse(acc)
    } else {
        xa_be_x64_st_512_seq(al_wrap((start + 1)), al_wrap((cnt - 1)), cons(start, acc))
    }
}

