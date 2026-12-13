// [Alien pure view (rust) | 105 fns, 0 structs | 2 effectful]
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
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Materialize `sp + off` into GPR rd (using `add rd, sp, #0` for off 0 since `mov` from sp needs the add form).
pub fn xa_be_a64_emit_sp_addr(rd: Val, off: Val, st: Val) -> Val {
    if (off == 0) {
        xa_be_a64_emit(vec![sym("add-i"), rd, 31, 0], st)
    } else {
        xa_be_a64_emit_add_off(rd, 31, off, 17, st)
    }
}

/// Normalize an FFI type token (symbol/string/c-fn AST) to a lowercase string or the c-fn AST itself.
pub fn xa_be_a64_ffi_norm_ty(ty: Val) -> Val {
    if symbolp(ty) {
        string_downcase(ty.to_string())
    } else if stringp(ty) {
        string_downcase(ty)
    } else {
        ty
    }
}

/// Extract the FFI type from a `(name . ty)` (extern/export) or `(name ty)` (callback descriptor) parameter entry.
pub fn xa_be_a64_ffi_param_ty(p: Val) -> Val {
    if (!pairp(p)) {
        xa_be_a64_ffi_norm_ty(p)
    } else if al_truthy(&(xa_ffi_c_fn_ty_p(p))) {
        p
    } else if al_truthy(&(xa_ffi_c_fn_ty_p(tail(p)))) {
        tail(p)
    } else if pairp(tail(p)) {
        xa_be_a64_ffi_norm_ty(head(tail(p)))
    } else {
        xa_be_a64_ffi_norm_ty(tail(p))
    }
}

/// Convert FFI parameter entries of either shape to canonical `(name . ty)` pairs for `xa-ffi-classify-args`.
pub fn xa_be_a64_ffi_canon_params_loop(ps: Val, idx: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        let p = head(ps);
        let nm = (if pairp(p) { head(p).to_string() } else { concat("a", idx.to_string()) });
        xa_be_a64_ffi_canon_params_loop(tail(ps), al_wrap((idx + 1)), cons(cons(nm, xa_be_a64_ffi_param_ty(p)), acc))
    }
}

/// Look up an `extern-c` declaration matching `c-name` inside `exts`, returning its param list or nil.
pub fn xa_be_a64_find_extern_params(c_name: Val, exts: Val) -> Val {
    if exts.is_none() {
        None
    } else if (xa_ffi_ext_c_sym(head(exts)) == c_name) {
        xa_ffi_ext_params(head(exts))
    } else {
        xa_be_a64_find_extern_params(c_name, tail(exts))
    }
}

/// Build a list of FFI type descriptors for `cargs` from `extern-c` metadata or AIR operand types.
pub fn xa_be_a64_ext_arg_tys_loop(cargs: Val, ext_ps: Val, valtbl: Val, acc: Val) -> Val {
    if cargs.is_none() {
        reverse(acc)
    } else {
        let op = head(cargs);
        let ty = if pairp(ext_ps) {
            xa_be_a64_ffi_param_ty(head(ext_ps))
        } else {
            {
                let oty = xa_air_v_op_type(op, valtbl);
                if oty.is_none() {
                    "i64"
                } else {
                    oty
                }
            }
        };
        let next_ps = (if pairp(ext_ps) { tail(ext_ps) } else { None });
        xa_be_a64_ext_arg_tys_loop(tail(cargs), next_ps, valtbl, cons(ty, acc))
    }
}

/// Classify AArch64 FFI arguments via `xa-ffi-classify-args`, failing closed on unexpected shapes.
pub fn xa_be_a64_classify_args(params: Val, tgt_desc: Val, nfixed: Val) -> Val {
    if params.is_none() {
        None
    } else {
        let td = (if tgt_desc.is_none() { xa_tgt_lookup("aarch64-linux") } else { tgt_desc });
        let res = xa_ffi_classify_args(xa_be_a64_ffi_canon_params_loop(params, 0, None), td, nfixed);
        if (pairp(res) && (xa_list_len(res) == xa_list_len(params))) {
            res
        } else {
            panic!("{}", "xa-be-a64-classify-args: xa-ffi-classify-args returned invalid classification");
        }
    }
}

/// Compute the maximum byte offset + slot size across all stack-classified AArch64 C-ABI arguments.
pub fn xa_be_a64_stack_arg_bytes_loop(cls_list: Val, apple_p: Val, mx: Val) -> Val {
    if cls_list.is_none() {
        mx
    } else {
        let e = head(cls_list);
        if (nth(1, e) == "stack") {
            let end = al_wrap((nth(2, e) + (if al_truthy(&(apple_p)) { nth(3, e) } else { 8 })));
            xa_be_a64_stack_arg_bytes_loop(tail(cls_list), apple_p, (if (end > mx) { end } else { mx }))
        } else {
            xa_be_a64_stack_arg_bytes_loop(tail(cls_list), apple_p, mx)
        }
    }
}

/// Store all stack-spilled `call.ext`/`call.ext.raw` arguments at `[sp + slot]` using scratch x16/x17/d30.
pub fn xa_be_a64_emit_ext_stack_args_loop(cls_list: Val, cargs: Val, arg_tys: Val, apple_p: Val, nfixed: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    if cls_list.is_none() {
        st
    } else {
        let e = head(cls_list);
        let idx = nth(0, e);
        let cls = nth(1, e);
        let off = nth(2, e);
        let sz = nth(3, e);
        if (!(cls == "stack")) {
            xa_be_a64_emit_ext_stack_args_loop(tail(cls_list), cargs, arg_tys, apple_p, nfixed, loc_map, vmap, fr, data_map, st)
        } else {
            let op = nth(idx, cargs);
            let fty = nth(idx, arg_tys);
            let var_p = (if al_truthy(&(apple_p)) { ((nfixed > 0) && (idx >= nfixed)) } else { None });
            let st1 = (if (fty == "f64") { {
                let __th_1 = st;
                let __th_2 = xa_be_a64_load_op_fpr(op, 30, loc_map, vmap, fr, data_map, __th_1);
                xa_be_a64_emit_store_off(sym("d"), 30, 31, off, 17, __th_2)
            } } else { (if (fty == "f32") { if al_truthy(&(var_p)) {
                {
                    let __th_1 = st;
                    let __th_2 = xa_be_a64_load_op_fpr_typed(op, "f32", 30, loc_map, vmap, fr, data_map, __th_1);
                    let __th_3 = xa_be_a64_emit(vec![sym("fcvt-ds"), 30, 30], __th_2);
                    xa_be_a64_emit_store_off(sym("d"), 30, 31, off, 17, __th_3)
                }
            } else {
                {
                    let __th_1 = st;
                    let __th_2 = xa_be_a64_load_op_fpr_typed(op, "f32", 30, loc_map, vmap, fr, data_map, __th_1);
                    xa_be_a64_emit_store_off(sym("s"), 30, 31, off, 17, __th_2)
                }
            } } else { {
                let wk = (if (!al_truthy(&(apple_p))) { sym("x") } else { (if (sz == 1) { sym("b") } else { (if (sz == 4) { sym("w") } else { sym("x") }) }) });
                let __th_1 = st;
                let __th_2 = xa_be_a64_load_op_gpr(op, 16, loc_map, vmap, fr, None, data_map, __th_1);
                xa_be_a64_emit_store_off(wk, 16, 31, off, 17, __th_2)
            } }) });
            xa_be_a64_emit_ext_stack_args_loop(tail(cls_list), cargs, arg_tys, apple_p, nfixed, loc_map, vmap, fr, data_map, st1)
        }
    }
}

/// Partition register-classified C-ABI arguments into parcopy register pairs and immediate loads.
pub fn xa_be_a64_ext_reg_pairs_loop(cls_list: Val, cargs: Val, vmap: Val, loc_map: Val, reg_pairs: Val, imm_regs: Val) -> Val {
    if cls_list.is_none() {
        cons(reverse(reg_pairs), reverse(imm_regs))
    } else {
        let e = head(cls_list);
        let idx = nth(0, e);
        let cls = nth(1, e);
        let slot = nth(2, e);
        if ((cls == "gpr") || (cls == "fpr")) {
            let op = nth(idx, cargs);
            let tag = xa_air_v_op_tag(op);
            let dst_reg = if (cls == "fpr") {
                nth(slot, vec!["d0", "d1", "d2", "d3", "d4", "d5", "d6", "d7"])
            } else {
                nth(slot, vec!["x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7"])
            };
            if al_eq(tag, sym("var")) {
                let loc0 = xa_be_a64_ra_loc(loc_map, xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(op)));
                xa_be_a64_ext_reg_pairs_loop(tail(cls_list), cargs, vmap, loc_map, cons(cons(dst_reg, loc0), reg_pairs), imm_regs)
            } else {
                xa_be_a64_ext_reg_pairs_loop(tail(cls_list), cargs, vmap, loc_map, reg_pairs, cons(cons(dst_reg, op), imm_regs))
            }
        } else {
            xa_be_a64_ext_reg_pairs_loop(tail(cls_list), cargs, vmap, loc_map, reg_pairs, imm_regs)
        }
    }
}

/// Load register-classified C-ABI arguments into `x0..x7` / `d0..d7` via parallel copy.
pub fn xa_be_a64_emit_ext_reg_args(cls_list: Val, cargs: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let pr = xa_be_a64_ext_reg_pairs_loop(cls_list, cargs, vmap, loc_map, None, None);
    let reg_pairs = head(pr);
    let imm_regs = tail(pr);
    let movs = xa_be_a64_resolve_parcopy_fast(reg_pairs);
    if (pairp(movs) && al_eq(head(movs), sym("err"))) {
        panic!("{}", concat("A64 call.ext parcopy error: ", nth(1, movs)));
    } else {
        let __th_1 = st;
        let __th_2 = xa_be_a64_emit_parcopy_movs(movs, fr, __th_1);
        xa_be_a64_load_imm_call_args(imm_regs, loc_map, vmap, fr, data_map, __th_2)
    }
}

/// Lower `call.ext` (raw-p=nil) or `call.ext.raw` (raw-p=t) with 0..16 Linux/Apple stack args and one combined 16B-aligned frame.
/// Never touches x18; `call.ext.raw` performs zero x28/x27/x26/TC[70056] access.
pub fn xa_be_a64_emit_call_ext(raw_p: Val, dsts: Val, args: Val, loc_map: Val, vmap: Val, fr: Val, valtbl: Val, data_map: Val, cmod_c: Val, tgt_desc: Val, st: Val) -> Val {
    let c_name = xa_air_v_callee_name(args);
    let nfixed = xa_air_v_op_arg1(nth(1, args));
    let cargs = tail(tail(args));
    let argc = xa_list_len(cargs);
    let apple_p = (if (!tgt_desc.is_none()) { xa_tgt_apple_p(tgt_desc) } else { None });
    let ffi = (if cmod_c.is_none() { None } else { xa_cmod_ffi(cmod_c) });
    let exts = (if pairp(ffi) { head(ffi) } else { None });
    let ext_ps0 = (if al_truthy(&(raw_p)) { None } else { xa_be_a64_find_extern_params(c_name, exts) });
    let ext_ps = (if ((!ext_ps0.is_none()) && (xa_list_len(ext_ps0) == argc)) { ext_ps0 } else { None });
    let arg_tys = xa_be_a64_ext_arg_tys_loop(cargs, ext_ps, valtbl, None);
    let cls_list = xa_be_a64_classify_args(arg_tys, tgt_desc, nfixed);
    let raw_spill = xa_be_a64_stack_arg_bytes_loop(cls_list, apple_p, 0);
    let spill_bytes = (if (raw_spill > 0) { xa_be_a64_align_up(raw_spill, 16) } else { 0 });
    let fp_seg_bytes = (if al_truthy(&(raw_p)) { 0 } else { 16 });
    let total_frame = al_wrap((spill_bytes + fp_seg_bytes));
    let st1 = if (total_frame > 0) {
        xa_be_a64_emit_add_off(31, 31, al_wrap((0 - total_frame)), 17, st)
    } else {
        st
    };
    let st2 = (if al_truthy(&(raw_p)) { st1 } else { (if (spill_bytes <= 504) { {
        let __th_1 = st1;
        let __th_2 = xa_be_a64_emit(vec![sym("add-i12"), 17, 28, 17], __th_1);
        let __th_3 = xa_be_a64_emit(vec![sym("ldr-x"), 16, 17, 424], __th_2);
        let __th_4 = xa_be_a64_emit(vec![sym("stp-off"), 16, 29, 31, al_div(spill_bytes, 8)], __th_3);
        let __th_5 = xa_be_a64_emit_sp_addr(16, spill_bytes, __th_4);
        let __th_6 = xa_be_a64_emit(vec![sym("str-x"), 16, 17, 424], __th_5);
        xa_be_a64_emit(vec![sym("stp-off"), 27, 26, 17, 48], __th_6)
    } } else { {
        let __th_1 = st1;
        let __th_2 = xa_be_a64_emit_load_off(sym("x"), 16, 28, 70056, 17, __th_1);
        let __th_3 = xa_be_a64_emit_store_off(sym("x"), 16, 31, spill_bytes, 17, __th_2);
        let __th_4 = xa_be_a64_emit_store_off(sym("x"), 29, 31, al_wrap((spill_bytes + 8)), 17, __th_3);
        let __th_5 = xa_be_a64_emit_sp_addr(16, spill_bytes, __th_4);
        let __th_6 = xa_be_a64_emit(vec![sym("add-i12"), 17, 28, 17], __th_5);
        let __th_7 = xa_be_a64_emit(vec![sym("str-x"), 16, 17, 424], __th_6);
        xa_be_a64_emit(vec![sym("stp-off"), 27, 26, 17, 48], __th_7)
    } }) });
    let st3 = {
        let __th_1 = st2;
        let __th_2 = xa_be_a64_emit_ext_stack_args_loop(cls_list, cargs, arg_tys, apple_p, nfixed, loc_map, vmap, fr, data_map, __th_1);
        let __th_3 = xa_be_a64_emit_ext_reg_args(cls_list, cargs, loc_map, vmap, fr, data_map, __th_2);
        xa_be_a64_emit(vec![sym("bl"), c_name], __th_3)
    };
    let st4 = (if al_truthy(&(raw_p)) { st3 } else { (if (spill_bytes <= 32760) { {
        let __th_1 = st3;
        let __th_2 = xa_be_a64_emit(vec![sym("add-i12"), 17, 28, 17], __th_1);
        let __th_3 = xa_be_a64_emit(vec![sym("ldp-off"), 27, 26, 17, 48], __th_2);
        let __th_4 = xa_be_a64_emit(vec![sym("ldr-x"), 16, 31, spill_bytes], __th_3);
        xa_be_a64_emit(vec![sym("str-x"), 16, 17, 424], __th_4)
    } } else { {
        let __th_1 = st3;
        let __th_2 = xa_be_a64_emit(vec![sym("add-i12"), 17, 28, 17], __th_1);
        let __th_3 = xa_be_a64_emit(vec![sym("ldp-off"), 27, 26, 17, 48], __th_2);
        let __th_4 = xa_be_a64_emit_load_off(sym("x"), 16, 31, spill_bytes, 17, __th_3);
        xa_be_a64_emit_store_off(sym("x"), 16, 28, 70056, 17, __th_4)
    } }) });
    let st5 = (if (total_frame > 0) { xa_be_a64_emit_add_off(31, 31, total_frame, 17, st4) } else { st4 });
    if dsts.is_none() {
        st5
    } else {
        let d0 = head(dsts);
        let dty = xa_air_v_dst_type(d0);
        let xloc = xa_be_a64_vreg_loc(xa_air_v_dst_name(d0), loc_map, vmap, fr);
        if ((dty == "f64") || (dty == "f32")) {
            xa_be_a64_store_fpr(xloc, 0, fr, st5)
        } else {
            xa_be_a64_store_gpr(xloc, 0, st5)
        }
    }
}

/// Write tagged nil into RA-scheduled dead GC slots before arena exit to avoid evacuating dead arena objects.
pub fn xa_be_a64_emit_scrub_list(locs: Val, fr: Val, st: Val) -> Val {
    if locs.is_none() {
        st
    } else {
        let xloc = xa_be_a64_resolve_loc(head(locs), fr);
        xa_be_a64_emit_scrub_list(tail(locs), fr, xa_be_a64_store_const_xloc(xloc, vec![sym("imm-nil")], None, None, st))
    }
}

/// Look up the GC locations scheduled for scrubbing at an arena-exit instruction position.
pub fn xa_be_a64_find_scrub_locs(ae_pos: Val, plan: Val) -> Val {
    if plan.is_none() {
        None
    } else if (nth(0, head(plan)) == ae_pos) {
        nth(1, head(plan))
    } else {
        xa_be_a64_find_scrub_locs(ae_pos, tail(plan))
    }
}

/// Copy evacuated multi-value results from GC staging slots into `h.arena.exit` destinations.
pub fn xa_be_a64_move_stage_to_dsts(dsts: Val, idx: Val, argc: Val, fr: Val, loc_map: Val, vmap: Val, st: Val) -> Val {
    if dsts.is_none() {
        st
    } else {
        let d = head(dsts);
        let xloc = xa_be_a64_vreg_loc(xa_air_v_dst_name(d), loc_map, vmap, fr);
        let st1 = if (idx < argc) {
            xa_be_a64_mov_xloc(xloc, cons(sym("mem"), xa_be_a64_stage_slot_off(fr, idx)), fr, st)
        } else {
            xa_be_a64_store_const_xloc(xloc, vec![sym("imm-nil")], None, None, st)
        };
        xa_be_a64_move_stage_to_dsts(tail(dsts), al_wrap((idx + 1)), argc, fr, loc_map, vmap, st1)
    }
}

/// Lower `h.arena.exit`: scrub dead arena slots and call `rt_arena_exit` (single) or stage + `rt_arena_exit_mv` (multi).
pub fn xa_be_a64_emit_arena_exit(dsts: Val, args: Val, ipos: Val, ra_res: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let nd = xa_list_len(dsts);
    let slocs = xa_be_a64_find_scrub_locs(ipos, xa_air_ra_res_scrub_plan(ra_res));
    if (nd <= 1) {
        let st1 = if pairp(args) {
            xa_be_a64_load_op_gpr(head(args), 0, loc_map, vmap, fr, None, data_map, st)
        } else {
            xa_be_a64_emit(vec![sym("movz"), 0, 7, 0], st)
        };
        let st2 = xa_be_a64_emit_scrub_list(slocs, fr, st1);
        let st3 = xa_be_a64_emit(vec![sym("bl"), "rt_arena_exit"], st2);
        if (nd == 1) {
            xa_be_a64_store_gpr(xa_be_a64_vreg_loc(xa_air_v_dst_name(head(dsts)), loc_map, vmap, fr), 0, st3)
        } else {
            st3
        }
    } else {
        let argc = xa_list_len(args);
        let __th_1 = st;
        let __th_2 = xa_be_a64_stage_args_loop(
            args,
            0,
            xa_be_a64_fr_stage_start(fr),
            loc_map,
            vmap,
            fr,
            data_map,
            __th_1
        );
        let __th_3 = xa_be_a64_emit_scrub_list(slocs, fr, __th_2);
        let __th_4 = xa_be_a64_emit(vec![sym("bl"), "rt_arena_exit_mv"], __th_3);
        let __th_5 = xa_be_a64_move_stage_to_dsts(dsts, 0, argc, fr, loc_map, vmap, __th_4);
        xa_be_a64_scrub_stage_slots(argc, fr, __th_5)
    }
}

/// Lower `h.catch.enter`: push a 32-byte catch frame (prev, x29, sp, handler-pc) onto the
/// thread-context catch stack (`[x28 + 208]`) with overflow trap to `rt_err_catch_depth`.
pub fn xa_be_a64_emit_catch_enter(args: Val, blk_lbl_map: Val, bmap: Val, st: Val) -> Val {
    let bref = head(args);
    let hbid = bmap.get(xa_air_v_op_arg1(bref));
    let hlbl = xa_be_a64_block_label(blk_lbl_map, hbid);
    let lz_r = xa_be_a64_new_lbl(".Lctz_", st);
    let lzer = head(lz_r);
    let lp_r = xa_be_a64_new_lbl(".Lctp_", tail(lz_r));
    let lpush = head(lp_r);
    let le_r = xa_be_a64_new_lbl(".Lcte_", tail(lp_r));
    let lerr = head(le_r);
    let __th_1 = tail(le_r);
    let __th_2 = xa_be_a64_emit(vec![sym("ldr-x"), 1, 28, 208], __th_1);
    let __th_3 = xa_be_a64_emit(vec![sym("cbz"), 1, lzer], __th_2);
    let __th_4 = xa_be_a64_emit(vec![sym("add-i"), 2, 1, 32], __th_3);
    let __th_5 = xa_be_a64_emit_add_off(0, 28, 63392, 17, __th_4);
    let __th_6 = xa_be_a64_emit(vec![sym("cmp-r"), 2, 0], __th_5);
    let __th_7 = xa_be_a64_emit(vec![sym("bcond"), "cs", lerr], __th_6);
    let __th_8 = xa_be_a64_emit_cold(vec![sym("lbl"), lerr], __th_7);
    let __th_9 = xa_be_a64_emit_cold(vec![sym("bl"), "rt_err_catch_depth"], __th_8);
    let __th_10 = xa_be_a64_emit_cold(vec![sym("brk"), 0], __th_9);
    let __th_11 = xa_be_a64_emit(vec![sym("b"), lpush], __th_10);
    let __th_12 = xa_be_a64_emit(vec![sym("lbl"), lzer], __th_11);
    let __th_13 = xa_be_a64_emit_add_off(2, 28, 8704, 17, __th_12);
    let __th_14 = xa_be_a64_emit(vec![sym("lbl"), lpush], __th_13);
    let __th_15 = xa_be_a64_emit(vec![sym("stp-off"), 1, 29, 2, 0], __th_14);
    let __th_16 = xa_be_a64_emit(vec![sym("mov-rr"), 0, 31], __th_15);
    let __th_17 = xa_be_a64_emit(vec![sym("adr-lbl"), 16, hlbl], __th_16);
    let __th_18 = xa_be_a64_emit(vec![sym("stp-off"), 0, 16, 2, 2], __th_17);
    xa_be_a64_emit(vec![sym("str-x"), 2, 28, 208], __th_18)
}

/// Scalar FP & Conversions
/// Lower 3-address scalar FP binary ops (`l.fadd/fsub/fmul/fdiv`), promoting f32 through f64 to match x64 semantics.
pub fn xa_be_a64_emit_fpr_binop(ff_op: Val, dst_xloc: Val, op_a: Val, op_b: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val, ety: Val, f32_p: Val) -> Val {
    let dx = xa_be_a64_op_fpr_id(dst_xloc);
    let a_xloc = if al_eq(xa_air_v_op_tag(op_a), sym("var")) {
        xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_a), loc_map, vmap, fr)
    } else {
        None
    };
    let b_xloc = if al_eq(xa_air_v_op_tag(op_b), sym("var")) {
        xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_b), loc_map, vmap, fr)
    } else {
        None
    };
    let ax = (if a_xloc.is_none() { -1 } else { xa_be_a64_op_fpr_id(a_xloc) });
    let bx = (if b_xloc.is_none() { -1 } else { xa_be_a64_op_fpr_id(b_xloc) });
    let r_d = (if (dx >= 0) { dx } else { 30 });
    let same_ab = ((ax >= 0) && ((bx >= 0) && ((ax == bx) && al_eq(xa_air_v_op_tag(op_a), sym("var")))));
    let ra = (if ((ax >= 0) && (!al_truthy(&(f32_p)))) { ax } else { (if (r_d == 30) { 31 } else { 30 }) });
    let s0 = if ((ax >= 0) && (!al_truthy(&(f32_p)))) {
        st
    } else {
        xa_be_a64_load_op_fpr_typed(op_a, ety, ra, loc_map, vmap, fr, data_map, st)
    };
    let rb = (if al_truthy(&(same_ab)) { ra } else { (if ((bx >= 0) && (!al_truthy(&(f32_p)))) { bx } else { (if (ra == 31) { 30 } else { 31 }) }) });
    let s1 = if (al_truthy(&(same_ab)) || ((bx >= 0) && (!al_truthy(&(f32_p))))) {
        s0
    } else {
        xa_be_a64_load_op_fpr_typed(op_b, ety, rb, loc_map, vmap, fr, data_map, s0)
    };
    let s2 = if al_truthy(&(f32_p)) {
        {
            let s1a = xa_be_a64_emit(vec![sym("fcvt-ds"), ra, ra], s1);
            let s1b = (if al_truthy(&(same_ab)) { s1a } else { xa_be_a64_emit(vec![sym("fcvt-ds"), rb, rb], s1a) });
            let __th_1 = s1b;
            let __th_2 = xa_be_a64_emit(vec![ff_op, r_d, ra, rb], __th_1);
            xa_be_a64_emit(vec![sym("fcvt-sd"), r_d, r_d], __th_2)
        }
    } else {
        xa_be_a64_emit(vec![ff_op, r_d, ra, rb], s1)
    };
    xa_be_a64_store_fpr(dst_xloc, r_d, fr, s2)
}

/// Find the allocated FPR of an AIR operand, or report that it needs materialization.
pub fn xa_be_a64_op_fpr_reg(op: Val, loc_map: Val, vmap: Val, fr: Val) -> Val {
    if al_eq(xa_air_v_op_tag(op), sym("var")) {
        xa_be_a64_op_fpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op), loc_map, vmap, fr))
    } else {
        -1
    }
}

/// Feed allocated operands directly to FMADD or FMSUB (`sub-p` selects `fmsub-*`). Use d30/d31 for
/// missing inputs and borrow a third register only when all inputs and the result lack registers.
pub fn xa_be_a64_emit_fma_op(sub_p: Val, dst_xloc: Val, d0_ty: Val, op_a: Val, op_b: Val, op_c: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let f32_p = (d0_ty.to_string() == "f32");
    let ety = (if al_truthy(&(f32_p)) { "f32" } else { "f64" });
    let opc = (if (al_truthy(&(sub_p)) && al_truthy(&(f32_p))) { sym("fmsub-s") } else { (if al_truthy(&(sub_p)) { sym("fmsub-d") } else { (if al_truthy(&(f32_p)) { sym("fmadd-s") } else { sym("fmadd-d") }) }) });
    let dx = xa_be_a64_op_fpr_id(dst_xloc);
    let ax = xa_be_a64_op_fpr_reg(op_a, loc_map, vmap, fr);
    let bx = xa_be_a64_op_fpr_reg(op_b, loc_map, vmap, fr);
    let cx = xa_be_a64_op_fpr_reg(op_c, loc_map, vmap, fr);
    let r_d = (if (dx >= 0) { dx } else { 30 });
    let ra = (if (ax >= 0) { ax } else { 30 });
    let rb = (if (bx >= 0) { bx } else { (if (ax < 0) { 31 } else { 30 }) });
    let borrow_p = ((cx < 0) && ((ax < 0) && ((bx < 0) && (dx < 0))));
    let rc = (if (cx >= 0) { cx } else { (if ((ax >= 0) && (bx >= 0)) { 30 } else { (if ((ax >= 0) || (bx >= 0)) { 31 } else { (if al_truthy(&(borrow_p)) { xa_be_a64_pick_fpr_temp(vec![30, 31]) } else { dx }) }) }) });
    let tmp1 = xa_be_a64_fr_tmp1(fr);
    let s0 = (if al_truthy(&(borrow_p)) { xa_be_a64_fpr_save_st(fr, 29, tmp1, rc, st) } else { st });
    let s1 = if (ax < 0) {
        xa_be_a64_load_op_fpr_typed(op_a, ety, ra, loc_map, vmap, fr, data_map, s0)
    } else {
        s0
    };
    let s2 = if (bx < 0) {
        xa_be_a64_load_op_fpr_typed(op_b, ety, rb, loc_map, vmap, fr, data_map, s1)
    } else {
        s1
    };
    let s3 = if (cx < 0) {
        xa_be_a64_load_op_fpr_typed(op_c, ety, rc, loc_map, vmap, fr, data_map, s2)
    } else {
        s2
    };
    let s4 = xa_be_a64_emit(vec![opc, r_d, ra, rb, rc], s3);
    let s5 = (if al_truthy(&(borrow_p)) { xa_be_a64_fpr_rest_st(fr, rc, 29, tmp1, s4) } else { s4 });
    xa_be_a64_store_fpr(dst_xloc, r_d, fr, s5)
}

/// Feed allocated operands directly to FMADD (`a * b + c`).
pub fn xa_be_a64_emit_fma(dst_xloc: Val, d0_ty: Val, op_a: Val, op_b: Val, op_c: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    xa_be_a64_emit_fma_op(None, dst_xloc, d0_ty, op_a, op_b, op_c, loc_map, vmap, fr, data_map, st)
}

/// Convert directly from an allocated FP source, materializing only spilled or immediate operands.
pub fn xa_be_a64_emit_fcvt(opc: Val, ety: Val, dst: Val, op: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let dx = xa_be_a64_op_fpr_id(dst);
    let rd = (if (dx >= 0) { dx } else { 30 });
    let sx = xa_be_a64_op_fpr_reg(op, loc_map, vmap, fr);
    let rs = (if (sx >= 0) { sx } else { rd });
    let s0 = if (sx >= 0) {
        st
    } else {
        xa_be_a64_load_op_fpr_typed(op, ety, rs, loc_map, vmap, fr, data_map, st)
    };
    xa_be_a64_store_fpr(dst, rd, fr, xa_be_a64_emit(vec![opc, rd, rs], s0))
}

/// Widen the low 16 input bits with baseline FCVT, which preserves a NaN's sign and quieted payload.
// local
fn xa_be_a64_emit_f16_widen(dst: Val, op: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let dx = xa_be_a64_op_fpr_id(dst);
    let rd = (if (dx >= 0) { dx } else { 30 });
    let sx = xa_be_a64_op_gpr_reg(op, loc_map, vmap, fr);
    let rs = (if (sx >= 0) { sx } else { 16 });
    let s0 = if (sx >= 0) {
        st
    } else {
        xa_be_a64_load_op_gpr(op, rs, loc_map, vmap, fr, None, data_map, st)
    };
    let __th_1 = s0;
    let __th_2 = xa_be_a64_emit(vec![sym("fmov-sx"), rd, rs], __th_1);
    let __th_3 = xa_be_a64_emit(vec![sym("fcvt-sh"), rd, rd], __th_2);
    xa_be_a64_store_fpr(dst, rd, fr, __th_3)
}

/// Narrow with one IEEE rounding, replacing every unordered input with the positive canonical half NaN.
// local
fn xa_be_a64_emit_f16_narrow(dst: Val, op: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let dx = xa_be_a64_op_gpr_id(dst);
    let rd = (if (dx >= 0) { dx } else { 16 });
    let rc = (if (rd == 17) { 16 } else { 17 });
    let sx = xa_be_a64_op_fpr_reg(op, loc_map, vmap, fr);
    let rs = (if (sx >= 0) { sx } else { 30 });
    let s0 = if (sx >= 0) {
        st
    } else {
        xa_be_a64_load_op_fpr_typed(op, "f32", rs, loc_map, vmap, fr, data_map, st)
    };
    let __th_1 = s0;
    let __th_2 = xa_be_a64_emit(vec![sym("fcmp-s"), rs, rs], __th_1);
    let __th_3 = xa_be_a64_emit(vec![sym("fcvt-hs"), 30, rs], __th_2);
    let __th_4 = xa_be_a64_emit(vec![sym("v-umov-h"), rd, 30, 0], __th_3);
    let __th_5 = xa_be_a64_emit(vec![sym("movz"), rc, 32256, 0], __th_4);
    let __th_6 = xa_be_a64_emit(vec![sym("csel"), rd, rc, rd, "vs"], __th_5);
    xa_be_a64_store_gpr(dst, rd, __th_6)
}

/// Emit `fcmp-d` (promoting f32 operands via `fcvt-ds`) into NZCV flags and return the normalized predicate.
pub fn xa_be_a64_emit_fcmp_flags(args: Val, valtbl: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let has_pred = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")));
    let pred0 = (if al_truthy(&(has_pred)) { string_downcase(xa_air_v_op_arg1(head(args))) } else { "eq" });
    let pred = (if (pred0 == "==") { "eq" } else { (if (pred0 == "!=") { "une" } else { (if (pred0 == "<") { "olt" } else { (if (pred0 == "<=") { "ole" } else { (if (pred0 == ">") { "ogt" } else { (if (pred0 == ">=") { "oge" } else { pred0 }) }) }) }) }) });
    let rem = (if al_truthy(&(has_pred)) { tail(args) } else { args });
    let op_a = nth(0, rem);
    let op_b = nth(1, rem);
    let f32_p = al_or(
        xa_air_v_type_is_p(xa_air_v_op_type(op_a, valtbl), "f32"),
        || xa_air_v_type_is_p(xa_air_v_op_type(op_b, valtbl), "f32")
    );
    let ax = if al_eq(xa_air_v_op_tag(op_a), sym("var")) {
        xa_be_a64_op_fpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_a), loc_map, vmap, fr))
    } else {
        -1
    };
    let bx = if al_eq(xa_air_v_op_tag(op_b), sym("var")) {
        xa_be_a64_op_fpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_b), loc_map, vmap, fr))
    } else {
        -1
    };
    let la = (if ((ax >= 0) && (!al_truthy(&(f32_p)))) { ax } else { 30 });
    let rb = (if ((bx >= 0) && (!al_truthy(&(f32_p)))) { bx } else { 31 });
    let s0 = if (la == 30) {
        xa_be_a64_load_op_fpr_typed(
            op_a,
            (if al_truthy(&(f32_p)) { "f32" } else { "f64" }),
            30,
            loc_map,
            vmap,
            fr,
            data_map,
            st
        )
    } else {
        st
    };
    let s0b = (if al_truthy(&(f32_p)) { xa_be_a64_emit(vec![sym("fcvt-ds"), 30, 30], s0) } else { s0 });
    let s1 = if (rb == 31) {
        xa_be_a64_load_op_fpr_typed(
            op_b,
            (if al_truthy(&(f32_p)) { "f32" } else { "f64" }),
            31,
            loc_map,
            vmap,
            fr,
            data_map,
            s0b
        )
    } else {
        s0b
    };
    let __th_1 = (if al_truthy(&(f32_p)) { xa_be_a64_emit(vec![sym("fcvt-ds"), 31, 31], s1) } else { s1 });
    let __th_2 = xa_be_a64_emit(vec![sym("fcmp-d"), la, rb], __th_1);
    cons(pred, __th_2)
}

/// Map IEEE-754 float predicates representable by a single ARMv8 condition code after `fcmp-d` (all except `ueq`/`one`).
pub fn xa_be_a64_fcmp_single_cc(pred: Val) -> Val {
    if ((pred == "oeq") || (pred == "eq")) {
        "eq"
    } else if ((pred == "une") || (pred == "ne")) {
        "ne"
    } else if ((pred == "olt") || (pred == "lt")) {
        "mi"
    } else if ((pred == "ole") || (pred == "le")) {
        "ls"
    } else if ((pred == "ogt") || (pred == "gt")) {
        "gt"
    } else if ((pred == "oge") || (pred == "ge")) {
        "ge"
    } else if (pred == "ult") {
        "lt"
    } else if (pred == "ule") {
        "le"
    } else if (pred == "ugt") {
        "hi"
    } else if (pred == "uge") {
        "pl"
    } else if (pred == "ord") {
        "vc"
    } else if (pred == "uno") {
        "vs"
    } else {
        None
    }
}

/// Materialize an IEEE-754 floating-point comparison to 0/1 via `cset` (combining two `cset`s for `ueq`/`one`).
pub fn xa_be_a64_emit_fcmp(dst_xloc: Val, args: Val, valtbl: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let res = xa_be_a64_emit_fcmp_flags(args, valtbl, loc_map, vmap, fr, data_map, st);
    let pred = head(res);
    let s0 = tail(res);
    let dg = xa_be_a64_op_gpr_id(dst_xloc);
    let r_d = (if (dg >= 0) { dg } else { 16 });
    let cc1 = xa_be_a64_fcmp_single_cc(pred);
    let s1 = (if (!cc1.is_none()) { xa_be_a64_emit(vec![sym("cset"), r_d, cc1], s0) } else { (if (pred == "ueq") { {
        let __th_1 = s0;
        let __th_2 = xa_be_a64_emit(vec![sym("cset"), 17, "eq"], __th_1);
        let __th_3 = xa_be_a64_emit(vec![sym("cset"), r_d, "vs"], __th_2);
        xa_be_a64_emit(vec![sym("orr-r"), r_d, r_d, 17], __th_3)
    } } else { {
        let __th_1 = s0;
        let __th_2 = xa_be_a64_emit(vec![sym("cset"), 17, "mi"], __th_1);
        let __th_3 = xa_be_a64_emit(vec![sym("cset"), r_d, "gt"], __th_2);
        xa_be_a64_emit(vec![sym("orr-r"), r_d, r_d, 17], __th_3)
    } }) });
    xa_be_a64_store_gpr(dst_xloc, r_d, s1)
}

/// Parse leading decimal digits from `s` starting at `i` until `.` or end of string.
// local
fn xa_be_a64_parse_major_loop(s: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let c = al_at(s, i);
        if ((c >= 48) && (c <= 57)) {
            xa_be_a64_parse_major_loop(s, al_wrap((i + 1)), n, al_wrap((al_wrap((acc * 10)) + al_wrap((c - 48)))))
        } else {
            acc
        }
    }
}

/// Extract the major version integer from a packed `major<<16|...` minos int or `"major.minor..."` string (default 17).
pub fn xa_be_a64_minos_major(v: Val) -> Val {
    if v.is_none() {
        17
    } else if numberp(v) {
        if (v > 0) {
            (v >> 16)
        } else {
            17
        }
    } else if (stringp(v) && (v.len() > 0)) {
        xa_be_a64_parse_major_loop(v, 0, v.len(), 0)
    } else {
        17
    }
}

/// Return `mt-opts` with slot 6 (`a64-lse-mode`: `'on` or `'off`) set when `lse-mode` is non-nil; else `mo` unchanged.
pub fn xa_be_a64_mt_opts_with_lse(mo: Val, lse_mode: Val) -> Val {
    if lse_mode.is_none() {
        mo
    } else {
        let strict_c = (if pairp(mo) { xa_nth_safe(7, mo) } else { None });
        let dp_mode = (if pairp(mo) { xa_nth_safe(8, mo) } else { None });
        let base = vec![
            (if pairp(mo) { xa_nth_safe(0, mo) } else { None }),
            (if pairp(mo) { xa_nth_safe(1, mo) } else { None }),
            (if pairp(mo) { xa_nth_safe(2, mo) } else { None }),
            (if pairp(mo) { xa_nth_safe(3, mo) } else { "" }),
            (if pairp(mo) { xa_nth_safe(4, mo) } else { 0 }),
            (if pairp(mo) { xa_nth_safe(5, mo) } else { 0 }),
            (if al_eq(lse_mode, sym("off")) { sym("off") } else { sym("on") })
        ];
        if (!dp_mode.is_none()) {
            xa_append_fast(base, vec![strict_c, dp_mode])
        } else if strict_c.is_none() {
            base
        } else {
            xa_append_fast(base, vec![strict_c])
        }
    }
}

/// Return `mt-opts` with slot 8 (`a64-dotprod-mode`: `'on` or `'off`) set when `dp-mode` is non-nil; else `mo`.
pub fn xa_be_a64_mt_opts_with_dotprod(mo: Val, dp_mode: Val) -> Val {
    if dp_mode.is_none() {
        mo
    } else {
        vec![
            (if pairp(mo) { xa_nth_safe(0, mo) } else { None }),
            (if pairp(mo) { xa_nth_safe(1, mo) } else { None }),
            (if pairp(mo) { xa_nth_safe(2, mo) } else { None }),
            (if pairp(mo) { xa_nth_safe(3, mo) } else { "" }),
            (if pairp(mo) { xa_nth_safe(4, mo) } else { 0 }),
            (if pairp(mo) { xa_nth_safe(5, mo) } else { 0 }),
            (if pairp(mo) { xa_nth_safe(6, mo) } else { None }),
            (if pairp(mo) { xa_nth_safe(7, mo) } else { None }),
            (if al_eq(dp_mode, sym("off")) { sym("off") } else { sym("on") })
        ]
    }
}

/// Return `cmod` with ARMv8.2-A `+dotprod` override (`'on`/`'off`) stored in `mt-opts` slot 8 when `dp-mode` is non-nil.
pub fn xa_be_a64_cmod_with_dotprod(cmod: Val, dp_mode: Val) -> Val {
    if (dp_mode.is_none() || cmod.is_none()) {
        cmod
    } else {
        let cf = xa_cmod_cflags(cmod);
        let mo1 = xa_be_a64_mt_opts_with_dotprod(xa_cmod_mt_opts(cmod), dp_mode);
        xa_cmod_set_cflags(cmod, xa_cflags_with_mt(cf, mo1))
    }
}

/// Return `cmod` with ARMv8.1-A LSE override (`'on`/`'off`) stored in `mt-opts` slot 6 when `lse-mode` is non-nil.
pub fn xa_be_a64_cmod_with_lse(cmod: Val, lse_mode: Val) -> Val {
    if (lse_mode.is_none() || cmod.is_none()) {
        cmod
    } else {
        let cf = xa_cmod_cflags(cmod);
        let mo1 = xa_be_a64_mt_opts_with_lse(xa_cmod_mt_opts(cmod), lse_mode);
        xa_cmod_set_cflags(cmod, xa_cflags_with_mt(cf, mo1))
    }
}

/// Return true when `cmod` should emit ARMv8.1-A LSE atomics (explicit `--a64-lse`/`--no-a64-lse`, else auto on
/// Darwin, iOS-sim, and iOS with `minos >= 16`; iOS `< 16` and Linux/Android default to ARMv8.0 LL/SC).
pub fn xa_be_a64_use_lse_p(cmod: Val) -> Val {
    if cmod.is_none() {
        None
    } else {
        let mo = xa_cmod_mt_opts(cmod);
        let mode = (if pairp(mo) { xa_nth_safe(6, mo) } else { None });
        if al_eq(mode, sym("off")) {
            None
        } else if (!mode.is_none()) {
            true
        } else {
            let td = xa_cmod_target_desc(cmod);
            if td.is_none() {
                None
            } else {
                let os = xa_tgt_os(td);
                if ((os == "darwin") || (os == "ios-sim")) {
                    true
                } else if (os == "ios") {
                    (xa_be_a64_minos_major((if pairp(mo) { xa_nth_safe(4, mo) } else { None })) >= 16)
                } else {
                    None
                }
            }
        }
    }
}

/// Scan argv tail after `--` for `--a64-lse` (`'on`) / `--no-a64-lse` (`'off`), skipping value-taking object flags;
/// last flag wins, else `nil`.
pub fn xa_be_a64_cli_lse_after_dd_p(argv: Val, seen_dd: Val, mode: Val) -> Val {
    if (!pairp(argv)) {
        mode
    } else {
        let a = head(argv);
        let rest = tail(argv);
        if (!al_truthy(&(seen_dd))) {
            xa_be_a64_cli_lse_after_dd_p(rest, (a == "--"), mode)
        } else if (a == "--a64-lse") {
            xa_be_a64_cli_lse_after_dd_p(rest, true, sym("on"))
        } else if (a == "--no-a64-lse") {
            xa_be_a64_cli_lse_after_dd_p(rest, true, sym("off"))
        } else if al_truthy(&(xa_ffi_cli_obj_val_flag_p(a))) {
            if pairp(rest) {
                xa_be_a64_cli_lse_after_dd_p(tail(rest), true, mode)
            } else {
                mode
            }
        } else {
            xa_be_a64_cli_lse_after_dd_p(rest, true, mode)
        }
    }
}

/// Return `'on`, `'off`, or `nil` based on `--a64-lse` / `--no-a64-lse` after `--` in compiler process argv.
// !caps: (!io !try)
pub fn xa_be_a64_cli_lse_p() -> Val {
    let r = xa_try(
        (|| {
            sys_argv()
        })
    );
    if (al_eq(r[0], sym("ok")) && pairp(r[1])) {
        xa_be_a64_cli_lse_after_dd_p(tail(r[1]), None, None)
    } else {
        None
    }
}

/// Scan argv tail after `--` for `--a64-dotprod` (`'on`) / `--no-a64-dotprod` (`'off`), skipping value flags.
// local
fn xa_be_a64_cli_dp_after_dd_p(argv: Val, seen_dd: Val, mode: Val) -> Val {
    if (!pairp(argv)) {
        mode
    } else {
        let a = head(argv);
        let rest = tail(argv);
        if (!al_truthy(&(seen_dd))) {
            xa_be_a64_cli_dp_after_dd_p(rest, (a == "--"), mode)
        } else if (a == "--a64-dotprod") {
            xa_be_a64_cli_dp_after_dd_p(rest, true, sym("on"))
        } else if (a == "--no-a64-dotprod") {
            xa_be_a64_cli_dp_after_dd_p(rest, true, sym("off"))
        } else if al_truthy(&(xa_ffi_cli_obj_val_flag_p(a))) {
            if pairp(rest) {
                xa_be_a64_cli_dp_after_dd_p(tail(rest), true, mode)
            } else {
                mode
            }
        } else {
            xa_be_a64_cli_dp_after_dd_p(rest, true, mode)
        }
    }
}

/// Return `'on`, `'off`, or `nil` based on `--a64-dotprod` / `--no-a64-dotprod` after `--` in compiler process argv.
// !caps: (!io !try)
pub fn xa_be_a64_cli_dotprod_p() -> Val {
    let r = xa_try(
        (|| {
            sys_argv()
        })
    );
    if (al_eq(r[0], sym("ok")) && pairp(r[1])) {
        xa_be_a64_cli_dp_after_dd_p(tail(r[1]), None, None)
    } else {
        None
    }
}

/// Return true when AArch64 ARMv8.2-A `+dotprod` `sdot` should be emitted (pure: OFF by default on every AArch64
/// target, including Apple iOS/macOS, enabled only when explicit `--a64-dotprod` sets `mt-opts` slot 8).
pub fn xa_be_a64_use_dotprod_p(cmod: Val) -> Val {
    if cmod.is_none() {
        None
    } else {
        let mo = xa_cmod_mt_opts(cmod);
        let mode = (if pairp(mo) { xa_nth_safe(8, mo) } else { None });
        ((!mode.is_none()) && (!(al_eq(mode, sym("off")))))
    }
}

/// Select the width-specific ARMv8.1-A LSE opcode for `kind` (`"cas"`, `"xadd"`, or `"xchg"`) and `mty`.
// local
fn xa_be_a64_lse_op(kind: Val, mty: Val) -> Val {
    if (kind == "cas") {
        if ((mty == "b1") || (mty == "i8")) {
            sym("casal-b")
        } else if (mty == "i16") {
            sym("casal-h")
        } else if ((mty == "i32") || (mty == "f32")) {
            sym("casal-w")
        } else {
            sym("casal-x")
        }
    } else if (kind == "xadd") {
        if ((mty == "b1") || (mty == "i8")) {
            sym("ldaddal-b")
        } else if (mty == "i16") {
            sym("ldaddal-h")
        } else if ((mty == "i32") || (mty == "f32")) {
            sym("ldaddal-w")
        } else {
            sym("ldaddal-x")
        }
    } else {
        if ((mty == "b1") || (mty == "i8")) {
            sym("swpal-b")
        } else if (mty == "i16") {
            sym("swpal-h")
        } else if ((mty == "i32") || (mty == "f32")) {
            sym("swpal-w")
        } else {
            sym("swpal-x")
        }
    }
}

/// Lower atomic `cas`, `xadd`, or `xchg` via single-instruction ARMv8.1-A LSE (`casal`/`ldaddal`/`swpal`).
// local
fn xa_be_a64_emit_atomic_lse(kind: Val, mty: Val, dsts: Val, args: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let op_base = nth(0, args);
    let op_off = nth(1, args);
    let is_cas = (kind == "cas");
    let op_old = (if al_truthy(&(is_cas)) { nth(2, args) } else { None });
    let op_val = (if al_truthy(&(is_cas)) { nth(3, args) } else { nth(2, args) });
    let d0_xloc = if pairp(dsts) {
        xa_be_a64_vreg_loc(xa_air_v_dst_name(nth(0, dsts)), loc_map, vmap, fr)
    } else {
        None
    };
    let d1_xloc = if (al_truthy(&(is_cas)) && (xa_list_len(dsts) >= 2)) {
        xa_be_a64_vreg_loc(xa_air_v_dst_name(nth(1, dsts)), loc_map, vmap, fr)
    } else {
        None
    };
    let bg = if al_eq(xa_air_v_op_tag(op_base), sym("var")) {
        xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_base), loc_map, vmap, fr))
    } else {
        -1
    };
    let og = if al_eq(xa_air_v_op_tag(op_off), sym("var")) {
        xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_off), loc_map, vmap, fr))
    } else {
        -1
    };
    let oldg = if (al_truthy(&(is_cas)) && al_eq(xa_air_v_op_tag(op_old), sym("var"))) {
        xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_old), loc_map, vmap, fr))
    } else {
        -1
    };
    let vg = if al_eq(xa_air_v_op_tag(op_val), sym("var")) {
        xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_val), loc_map, vmap, fr))
    } else {
        -1
    };
    let f0 = (if (bg >= 0) { vec![bg] } else { None });
    let f1 = (if (og >= 0) { cons(og, f0) } else { f0 });
    let f2 = (if (oldg >= 0) { cons(oldg, f1) } else { f1 });
    let forb_in = (if (vg >= 0) { cons(vg, f2) } else { f2 });
    let t0 = xa_be_a64_pick_gpr_temp(forb_in);
    let t1 = xa_be_a64_pick_gpr_temp(cons(t0, forb_in));
    let t2 = xa_be_a64_pick_gpr_temp(cons(t1, cons(t0, forb_in)));
    let tmp0 = xa_be_a64_fr_tmp0(fr);
    let tmp1 = xa_be_a64_fr_tmp1(fr);
    let tmp2 = xa_be_a64_fr_tmp2(fr);
    let tmp3 = xa_be_a64_fr_tmp3(fr);
    let lse_op = xa_be_a64_lse_op(kind, mty);
    let s0 = {
        let __th_1 = st;
        let __th_2 = xa_be_a64_emit_store_off(sym("x"), t0, 29, tmp0, 17, __th_1);
        let __th_3 = xa_be_a64_emit_store_off(sym("x"), t1, 29, tmp1, 17, __th_2);
        xa_be_a64_emit_store_off(sym("x"), t2, 29, tmp2, 17, __th_3)
    };
    let s1 = (if (mty == "f32") { {
        let __th_1 = s0;
        let __th_2 = xa_be_a64_load_op_fpr_typed(op_val, "f32", 30, loc_map, vmap, fr, data_map, __th_1);
        xa_be_a64_emit(vec![sym("fmov-xs"), t0, 30], __th_2)
    } } else { (if (mty == "f64") { {
        let __th_1 = s0;
        let __th_2 = xa_be_a64_load_op_fpr(op_val, 30, loc_map, vmap, fr, data_map, __th_1);
        xa_be_a64_emit(vec![sym("fmov-xd"), t0, 30], __th_2)
    } } else { xa_be_a64_load_op_gpr(op_val, t0, loc_map, vmap, fr, None, data_map, s0) }) });
    let s1b = if (mty == "b1") {
        {
            let __th_1 = s1;
            let __th_2 = xa_be_a64_emit(vec![sym("cmp-i"), t0, 0], __th_1);
            xa_be_a64_emit(vec![sym("cset"), t0, "ne"], __th_2)
        }
    } else {
        s1
    };
    let s2 = if al_truthy(&(is_cas)) {
        {
            let st_o = (if (mty == "f32") { {
                let __th_1 = s1b;
                let __th_2 = xa_be_a64_load_op_fpr_typed(op_old, "f32", 30, loc_map, vmap, fr, data_map, __th_1);
                xa_be_a64_emit(vec![sym("fmov-xs"), t1, 30], __th_2)
            } } else { (if (mty == "f64") { {
                let __th_1 = s1b;
                let __th_2 = xa_be_a64_load_op_fpr(op_old, 30, loc_map, vmap, fr, data_map, __th_1);
                xa_be_a64_emit(vec![sym("fmov-xd"), t1, 30], __th_2)
            } } else { xa_be_a64_load_op_gpr(op_old, t1, loc_map, vmap, fr, None, data_map, s1b) }) });
            if (mty == "b1") {
                let __th_1 = st_o;
                let __th_2 = xa_be_a64_emit(vec![sym("cmp-i"), t1, 0], __th_1);
                xa_be_a64_emit(vec![sym("cset"), t1, "ne"], __th_2)
            } else if (mty == "i8") {
                xa_be_a64_emit(vec![sym("and-bm"), t1, t1, 0, 7], st_o)
            } else if (mty == "i16") {
                xa_be_a64_emit(vec![sym("and-bm"), t1, t1, 0, 15], st_o)
            } else if ((mty == "i32") || (mty == "f32")) {
                xa_be_a64_emit(vec![sym("and-bm"), t1, t1, 0, 31], st_o)
            } else {
                st_o
            }
        }
    } else {
        s1b
    };
    let s3 = xa_be_a64_emit_addr_add(t2, op_base, op_off, loc_map, vmap, fr, data_map, s2);
    let s4 = if al_truthy(&(is_cas)) {
        {
            let __th_1 = s3;
            let __th_2 = xa_be_a64_emit(vec![sym("mov-rr"), 16, t1], __th_1);
            let __th_3 = xa_be_a64_emit(vec![lse_op, 16, t0, t2], __th_2);
            let __th_4 = xa_be_a64_emit(vec![sym("cmp-r"), 16, t1], __th_3);
            xa_be_a64_emit(vec![sym("cset"), 17, "eq"], __th_4)
        }
    } else {
        xa_be_a64_emit(vec![lse_op, t0, 16, t2], s3)
    };
    let s5a = {
        let __th_1 = s4;
        let __th_2 = xa_be_a64_emit(vec![sym("mov-rr"), t2, 16], __th_1);
        xa_be_a64_emit_store_off(sym("x"), t2, 29, tmp3, 16, __th_2)
    };
    let s5b = if al_truthy(&(is_cas)) {
        {
            let __th_1 = s5a;
            let __th_2 = xa_be_a64_emit(vec![sym("mov-rr"), t2, 17], __th_1);
            let __th_3 = xa_be_a64_emit_load_off(sym("x"), t0, 29, tmp0, 17, __th_2);
            xa_be_a64_emit_store_off(sym("x"), t2, 29, tmp0, 17, __th_3)
        }
    } else {
        xa_be_a64_emit_load_off(sym("x"), t0, 29, tmp0, 17, s5a)
    };
    let s5 = {
        let __th_1 = s5b;
        let __th_2 = xa_be_a64_emit_load_off(sym("x"), t1, 29, tmp1, 17, __th_1);
        xa_be_a64_emit_load_off(sym("x"), t2, 29, tmp2, 17, __th_2)
    };
    let s6 = if d0_xloc.is_none() {
        s5
    } else {
        {
            let sr = xa_be_a64_emit_load_off(sym("x"), 16, 29, tmp3, 17, s5);
            if (mty == "f32") {
                let __th_1 = sr;
                let __th_2 = xa_be_a64_emit(vec![sym("fmov-sx"), 30, 16], __th_1);
                xa_be_a64_store_fpr(d0_xloc, 30, fr, __th_2)
            } else if (mty == "f64") {
                let __th_1 = sr;
                let __th_2 = xa_be_a64_emit(vec![sym("fmov-dx"), 30, 16], __th_1);
                xa_be_a64_store_fpr(d0_xloc, 30, fr, __th_2)
            } else {
                let __th_1 = sr;
                let __th_2 = xa_be_a64_wrap_reg_width(16, mty, (!(mty == "b1")), __th_1);
                xa_be_a64_store_gpr(d0_xloc, 16, __th_2)
            }
        }
    };
    if d1_xloc.is_none() {
        s6
    } else {
        let __th_1 = s6;
        let __th_2 = xa_be_a64_emit_load_off(sym("x"), 16, 29, tmp0, 17, __th_1);
        xa_be_a64_store_gpr(d1_xloc, 16, __th_2)
    }
}

/// Atomic ops (<64b or 64b via ARMv8.1-A LSE when active, else baseline ARMv8.0 ldaxr/stlxr).
pub fn xa_be_a64_emit_atomic(kind: Val, mty: Val, dsts: Val, args: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    if al_truthy(&(xa_be_a64_use_lse_p(nth(2, st)))) {
        xa_be_a64_emit_atomic_lse(kind, mty, dsts, args, loc_map, vmap, fr, data_map, st)
    } else {
        let op_base = nth(0, args);
        let op_off = nth(1, args);
        let is_cas = (kind == "cas");
        let is_xadd = (kind == "xadd");
        let op_old = (if al_truthy(&(is_cas)) { nth(2, args) } else { None });
        let op_val = (if al_truthy(&(is_cas)) { nth(3, args) } else { nth(2, args) });
        let d0_xloc = if pairp(dsts) {
            xa_be_a64_vreg_loc(xa_air_v_dst_name(nth(0, dsts)), loc_map, vmap, fr)
        } else {
            None
        };
        let d1_xloc = if (al_truthy(&(is_cas)) && (xa_list_len(dsts) >= 2)) {
            xa_be_a64_vreg_loc(xa_air_v_dst_name(nth(1, dsts)), loc_map, vmap, fr)
        } else {
            None
        };
        let bg = if al_eq(xa_air_v_op_tag(op_base), sym("var")) {
            xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_base), loc_map, vmap, fr))
        } else {
            -1
        };
        let og = if al_eq(xa_air_v_op_tag(op_off), sym("var")) {
            xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_off), loc_map, vmap, fr))
        } else {
            -1
        };
        let oldg = if (al_truthy(&(is_cas)) && al_eq(xa_air_v_op_tag(op_old), sym("var"))) {
            xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_old), loc_map, vmap, fr))
        } else {
            -1
        };
        let vg = if al_eq(xa_air_v_op_tag(op_val), sym("var")) {
            xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_val), loc_map, vmap, fr))
        } else {
            -1
        };
        let f0 = (if (bg >= 0) { vec![bg] } else { None });
        let f1 = (if (og >= 0) { cons(og, f0) } else { f0 });
        let f2 = (if (oldg >= 0) { cons(oldg, f1) } else { f1 });
        let forb_in = (if (vg >= 0) { cons(vg, f2) } else { f2 });
        let t0 = xa_be_a64_pick_gpr_temp(forb_in);
        let t1 = xa_be_a64_pick_gpr_temp(cons(t0, forb_in));
        let t2 = xa_be_a64_pick_gpr_temp(cons(t1, cons(t0, forb_in)));
        let t3 = xa_be_a64_pick_gpr_temp(cons(t2, cons(t1, cons(t0, forb_in))));
        let tmp0 = xa_be_a64_fr_tmp0(fr);
        let tmp1 = xa_be_a64_fr_tmp1(fr);
        let tmp2 = xa_be_a64_fr_tmp2(fr);
        let tmp3 = xa_be_a64_fr_tmp3(fr);
        let ldaxr_op = (if ((mty == "b1") || (mty == "i8")) { sym("ldaxr-b") } else { (if (mty == "i16") { sym("ldaxr-h") } else { (if ((mty == "i32") || (mty == "f32")) { sym("ldaxr-w") } else { sym("ldaxr-x") }) }) });
        let stlxr_op = (if ((mty == "b1") || (mty == "i8")) { sym("stlxr-b") } else { (if (mty == "i16") { sym("stlxr-h") } else { (if ((mty == "i32") || (mty == "f32")) { sym("stlxr-w") } else { sym("stlxr-x") }) }) });
        let lloop_r = xa_be_a64_new_lbl(".Latlp_", st);
        let lloop = head(lloop_r);
        let lfail_r = xa_be_a64_new_lbl(".Latfl_", tail(lloop_r));
        let lfail = head(lfail_r);
        let ldone_r = xa_be_a64_new_lbl(".Latdn_", tail(lfail_r));
        let ldone = head(ldone_r);
        let s0 = {
            let __th_1 = tail(ldone_r);
            let __th_2 = xa_be_a64_emit(vec![sym("stp-pre"), t2, t3, 31, -2], __th_1);
            let __th_3 = xa_be_a64_emit_store_off(sym("x"), t0, 29, tmp0, 17, __th_2);
            xa_be_a64_emit_store_off(sym("x"), t1, 29, tmp1, 17, __th_3)
        };
        let s1 = (if (mty == "f32") { {
            let __th_1 = s0;
            let __th_2 = xa_be_a64_load_op_fpr_typed(op_val, "f32", 30, loc_map, vmap, fr, data_map, __th_1);
            xa_be_a64_emit(vec![sym("fmov-xs"), t0, 30], __th_2)
        } } else { (if (mty == "f64") { {
            let __th_1 = s0;
            let __th_2 = xa_be_a64_load_op_fpr(op_val, 30, loc_map, vmap, fr, data_map, __th_1);
            xa_be_a64_emit(vec![sym("fmov-xd"), t0, 30], __th_2)
        } } else { xa_be_a64_load_op_gpr(op_val, t0, loc_map, vmap, fr, None, data_map, s0) }) });
        let s1b = if (mty == "b1") {
            {
                let __th_1 = s1;
                let __th_2 = xa_be_a64_emit(vec![sym("cmp-i"), t0, 0], __th_1);
                xa_be_a64_emit(vec![sym("cset"), t0, "ne"], __th_2)
            }
        } else {
            s1
        };
        let s2 = if al_truthy(&(is_cas)) {
            {
                let st_o = (if (mty == "f32") { {
                    let __th_1 = s1b;
                    let __th_2 = xa_be_a64_load_op_fpr_typed(op_old, "f32", 30, loc_map, vmap, fr, data_map, __th_1);
                    xa_be_a64_emit(vec![sym("fmov-xs"), t1, 30], __th_2)
                } } else { (if (mty == "f64") { {
                    let __th_1 = s1b;
                    let __th_2 = xa_be_a64_load_op_fpr(op_old, 30, loc_map, vmap, fr, data_map, __th_1);
                    xa_be_a64_emit(vec![sym("fmov-xd"), t1, 30], __th_2)
                } } else { xa_be_a64_load_op_gpr(op_old, t1, loc_map, vmap, fr, None, data_map, s1b) }) });
                if (mty == "b1") {
                    let __th_1 = st_o;
                    let __th_2 = xa_be_a64_emit(vec![sym("cmp-i"), t1, 0], __th_1);
                    xa_be_a64_emit(vec![sym("cset"), t1, "ne"], __th_2)
                } else if (mty == "i8") {
                    xa_be_a64_emit(vec![sym("and-bm"), t1, t1, 0, 7], st_o)
                } else if (mty == "i16") {
                    xa_be_a64_emit(vec![sym("and-bm"), t1, t1, 0, 15], st_o)
                } else if ((mty == "i32") || (mty == "f32")) {
                    xa_be_a64_emit(vec![sym("and-bm"), t1, t1, 0, 31], st_o)
                } else {
                    st_o
                }
            }
        } else {
            s1b
        };
        let s3 = {
            let __th_1 = s2;
            let __th_2 = xa_be_a64_emit_addr_add(t2, op_base, op_off, loc_map, vmap, fr, data_map, __th_1);
            let __th_3 = xa_be_a64_emit(vec![sym("lbl"), lloop], __th_2);
            xa_be_a64_emit(vec![ldaxr_op, 16, t2], __th_3)
        };
        let s4 = (if al_truthy(&(is_cas)) { {
            let __th_1 = s3;
            let __th_2 = xa_be_a64_emit(vec![sym("cmp-r"), 16, t1], __th_1);
            let __th_3 = xa_be_a64_emit(vec![sym("bcond"), "ne", lfail], __th_2);
            xa_be_a64_emit(vec![sym("mov-rr"), 17, t0], __th_3)
        } } else { (if al_truthy(&(is_xadd)) { xa_be_a64_emit(vec![sym("add-r"), 17, 16, t0], s3) } else { xa_be_a64_emit(vec![sym("mov-rr"), 17, t0], s3) }) });
        let s5 = {
            let __th_1 = s4;
            let __th_2 = xa_be_a64_emit(vec![stlxr_op, t3, 17, t2], __th_1);
            let __th_3 = xa_be_a64_emit(vec![sym("cbnz"), t3, lloop], __th_2);
            let __th_4 = xa_be_a64_emit(vec![sym("movz"), 17, 1, 0], __th_3);
            let __th_5 = xa_be_a64_emit(vec![sym("b"), ldone], __th_4);
            let __th_6 = xa_be_a64_emit(vec![sym("lbl"), lfail], __th_5);
            let __th_7 = xa_be_a64_emit(vec![sym("clrex")], __th_6);
            let __th_8 = xa_be_a64_emit(vec![sym("movz"), 17, 0, 0], __th_7);
            let __th_9 = xa_be_a64_emit(vec![sym("lbl"), ldone], __th_8);
            let __th_10 = xa_be_a64_emit(vec![sym("dmb-ish")], __th_9);
            let __th_11 = xa_be_a64_emit(vec![sym("ldp-post"), t2, t3, 31, 2], __th_10);
            let __th_12 = xa_be_a64_emit(vec![sym("mov-rr"), t0, 16], __th_11);
            let __th_13 = xa_be_a64_emit(vec![sym("mov-rr"), t1, 17], __th_12);
            let __th_14 = xa_be_a64_emit_store_off(sym("x"), t0, 29, tmp3, 17, __th_13);
            let __th_15 = xa_be_a64_emit_load_off(sym("x"), t0, 29, tmp0, 17, __th_14);
            let __th_16 = xa_be_a64_emit_store_off(sym("x"), t1, 29, tmp0, 17, __th_15);
            xa_be_a64_emit_load_off(sym("x"), t1, 29, tmp1, 17, __th_16)
        };
        let s6 = if d0_xloc.is_none() {
            s5
        } else {
            {
                let sr = {
                    let __th_1 = s5;
                    xa_be_a64_emit_load_off(sym("x"), 16, 29, tmp3, 17, __th_1)
                };
                if (mty == "f32") {
                    let __th_1 = sr;
                    let __th_2 = xa_be_a64_emit(vec![sym("fmov-sx"), 30, 16], __th_1);
                    xa_be_a64_store_fpr(d0_xloc, 30, fr, __th_2)
                } else if (mty == "f64") {
                    let __th_1 = sr;
                    let __th_2 = xa_be_a64_emit(vec![sym("fmov-dx"), 30, 16], __th_1);
                    xa_be_a64_store_fpr(d0_xloc, 30, fr, __th_2)
                } else {
                    let __th_1 = sr;
                    let __th_2 = xa_be_a64_wrap_reg_width(16, mty, (!(mty == "b1")), __th_1);
                    xa_be_a64_store_gpr(d0_xloc, 16, __th_2)
                }
            }
        };
        if d1_xloc.is_none() {
            s6
        } else {
            let __th_1 = s6;
            let __th_2 = xa_be_a64_emit_load_off(sym("x"), 16, 29, tmp0, 17, __th_1);
            xa_be_a64_store_gpr(d1_xloc, 16, __th_2)
        }
    }
}

/// SIMD: AIR-L `v.*` ops lower to AArch64 AdvSIMD (NEON). Vector operands stay in their allocated V registers;
/// v30/v31 (never allocated) stage spilled operands and results, x16/x17 are the GPR scratch. Every vector is at
/// most 16 bytes (wider ones fail closed in xa-be-a64-v-chk-inst). 4- and 8-byte vectors use the 64-bit
/// arrangement (i64/f64 lanes always 2D) and lanes past a vector's own are don't-care. Forms without a NEON
/// instruction (i64 multiply, most horizontal reductions) keep the lane-by-lane emulation on [x29+tmp0..tmp2].
/// Decode an AIR `(vec elem lanes)` type into `(elem-type lanes elem-bytes total-bytes)`.
pub fn xa_be_a64_vec_info(vty: Val) -> Val {
    if (pairp(vty) && al_eq(head(vty), sym("vec"))) {
        let ety = (nth(1, vty)).to_string();
        let lanes = nth(2, vty);
        let eb = xa_air_scalar_type_bytes(ety);
        vec![ety, lanes, eb, al_wrap((lanes * eb))]
    } else {
        vec!["f64", 2, 8, 16]
    }
}

/// NEON arrangement of an AIR vector type: the Q form for vectors over 8 bytes, the 64-bit form otherwise (i64/f64
/// lanes are always 2D, whose second lane a narrower vector ignores).
pub fn xa_be_a64_v_arr_of(vty: Val) -> Val {
    let vi = xa_be_a64_vec_info(vty);
    let eb = nth(2, vi);
    let q = (nth(3, vi) > 8);
    if (eb == 1) {
        if al_truthy(&(q)) {
            sym("b16")
        } else {
            sym("b8")
        }
    } else if (eb == 2) {
        if al_truthy(&(q)) {
            sym("h8")
        } else {
            sym("h4")
        }
    } else if (eb == 4) {
        if al_truthy(&(q)) {
            sym("s4")
        } else {
            sym("s2")
        }
    } else {
        sym("d2")
    }
}

/// Load/store width kind for a vector's bytes (4 -> S, 8 -> D, else Q: the 4/8/16-byte forms the backends share).
pub fn xa_be_a64_v_mem_wk(vty: Val) -> Val {
    let tb = nth(3, xa_be_a64_vec_info(vty));
    if (tb <= 4) {
        sym("s")
    } else if (tb <= 8) {
        sym("d")
    } else {
        sym("q")
    }
}

/// V register holding a vector operand: its allocated register, else `scratch` after loading it. Returns (reg . st).
pub fn xa_be_a64_v_src(op: Val, scratch: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let r = xa_be_a64_op_fpr_reg(op, loc_map, vmap, fr);
    if (r >= 0) {
        cons(r, st)
    } else {
        cons(scratch, xa_be_a64_load_op_fpr(op, scratch, loc_map, vmap, fr, data_map, st))
    }
}

/// Register a vector result is computed into: its allocated V register, else `scratch` (see xa-be-a64-v-put).
pub fn xa_be_a64_v_dst_reg(d0_xloc: Val, scratch: Val) -> Val {
    let dx = xa_be_a64_op_fpr_id(d0_xloc);
    if (dx >= 0) {
        dx
    } else {
        scratch
    }
}

/// Move a result computed in V register `reg` to its destination unless it already is that register.
pub fn xa_be_a64_v_put(d0_xloc: Val, reg: Val, fr: Val, st: Val) -> Val {
    if (xa_be_a64_op_fpr_id(d0_xloc) == reg) {
        st
    } else {
        xa_be_a64_store_fpr(d0_xloc, reg, fr, st)
    }
}

/// GPR id of an AIR operand when it is a GPR-resident variable, else -1.
pub fn xa_be_a64_op_gpr_reg(op: Val, loc_map: Val, vmap: Val, fr: Val) -> Val {
    if al_eq(xa_air_v_op_tag(op), sym("var")) {
        xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op), loc_map, vmap, fr))
    } else {
        -1
    }
}

/// Resolve a `v.load`/`v.store` address: `(base disp nil)` for a GPR base plus an immediate offset, `(base nil off)`
/// for a GPR base and GPR offset, else the sum computed into x16 as `(16 0 nil)`. Returns (form . st).
pub fn xa_be_a64_v_addr(op_base: Val, op_off: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let bg = xa_be_a64_op_gpr_reg(op_base, loc_map, vmap, fr);
    let og = xa_be_a64_op_gpr_reg(op_off, loc_map, vmap, fr);
    if ((bg >= 0) && al_eq(xa_air_v_op_tag(op_off), sym("imm-i"))) {
        cons(vec![bg, xa_air_v_op_arg1(op_off), None], st)
    } else if ((bg >= 0) && (og >= 0)) {
        cons(vec![bg, None, og], st)
    } else {
        cons(
            vec![16, 0, None],
            xa_be_a64_emit_addr_add(16, op_base, op_off, loc_map, vmap, fr, data_map, st)
        )
    }
}

/// Lower `v.load` of a 4/8/16-byte vector: one LDR S/D/Q from `[base, #disp]` or `[base, off]` into the result
/// register (or v30 for a spilled result).
pub fn xa_be_a64_emit_v_load(d0_xloc: Val, d0_ty: Val, rem: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let wk = xa_be_a64_v_mem_wk(d0_ty);
    let rd = xa_be_a64_v_dst_reg(d0_xloc, 30);
    let pa = xa_be_a64_v_addr(nth(0, rem), nth(1, rem), loc_map, vmap, fr, data_map, st);
    let ad = head(pa);
    xa_be_a64_v_put(d0_xloc, rd, fr, if (nth(2, ad)).is_none() {
        xa_be_a64_emit_load_off(wk, rd, nth(0, ad), nth(1, ad), 17, tail(pa))
    } else {
        xa_be_a64_emit(
            vec![
                {
                    let __xar_case_k = wk;
                    if __xar_case_k == sym("s") {
                        sym("ldr-rs")
                    } else if __xar_case_k == sym("d") {
                        sym("ldr-rd")
                    } else {
                        sym("ldr-rq")
                    }
                },
                rd,
                nth(0, ad),
                nth(2, ad),
                0
            ],
            tail(pa)
        )
    })
}

/// Lower `v.store` of a 4/8/16-byte vector: one STR S/D/Q of the value's V register (or v30 when spilled).
pub fn xa_be_a64_emit_v_store(vty: Val, rem: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let wk = xa_be_a64_v_mem_wk(vty);
    let pv = xa_be_a64_v_src(nth(2, rem), 30, loc_map, vmap, fr, data_map, st);
    let pa = xa_be_a64_v_addr(nth(0, rem), nth(1, rem), loc_map, vmap, fr, data_map, tail(pv));
    let ad = head(pa);
    if (nth(2, ad)).is_none() {
        xa_be_a64_emit_store_off(wk, head(pv), nth(0, ad), nth(1, ad), 17, tail(pa))
    } else {
        xa_be_a64_emit(
            vec![
                {
                    let __xar_case_k = wk;
                    if __xar_case_k == sym("s") {
                        sym("str-rs")
                    } else if __xar_case_k == sym("d") {
                        sym("str-rd")
                    } else {
                        sym("str-rq")
                    }
                },
                head(pv),
                nth(0, ad),
                nth(2, ad),
                0
            ],
            tail(pa)
        )
    }
}

/// Lower `v.broadcast`: MOVI for a zero literal, DUP from the scalar's V register (float lanes) or GPR (integer
/// lanes, truncated to the lane width), staging other sources in v31 (f32 literals narrowed) or x16.
/// Lower `v.pack` / `v.packh`: pack low (`hi-p=nil`) or high (`hi-p=t`) `f64` lanes into `(vec f64 2)` via NEON `zip1.2d`.
/// Stages spilled scalar `f64` operands with 8-byte `ldr d` (never 16-byte over-reading an 8-byte scalar slot!).
pub fn xa_be_a64_emit_v_pack(d0_xloc: Val, a_op: Val, b_op: Val, hi_p: Val, valtbl: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let rd = xa_be_a64_v_dst_reg(d0_xloc, 30);
    let ax = xa_be_a64_op_fpr_reg(a_op, loc_map, vmap, fr);
    let bx = xa_be_a64_op_fpr_reg(b_op, loc_map, vmap, fr);
    let vec_p = (if al_truthy(&(hi_p)) { hi_p } else { xa_air_v_vec_type_p(xa_air_v_op_type(a_op, valtbl)) });
    let ra = (if (ax >= 0) { ax } else { 30 });
    let rb = (if (bx >= 0) { bx } else { 31 });
    let s0 = (if (ax >= 0) { st } else { (if al_truthy(&(vec_p)) { tail(xa_be_a64_v_src(a_op, 30, loc_map, vmap, fr, data_map, st)) } else { xa_be_a64_load_op_fpr_typed(a_op, "f64", 30, loc_map, vmap, fr, data_map, st) }) });
    let s1 = (if (bx >= 0) { s0 } else { (if al_truthy(&(vec_p)) { tail(xa_be_a64_v_src(b_op, 31, loc_map, vmap, fr, data_map, s0)) } else { xa_be_a64_load_op_fpr_typed(b_op, "f64", 31, loc_map, vmap, fr, data_map, s0) }) });
    let s2 = if al_truthy(&(hi_p)) {
        {
            let __th_1 = s1;
            let __th_2 = xa_be_a64_emit(vec![sym("v-dup-d"), 30, ra, 1], __th_1);
            let __th_3 = xa_be_a64_emit(vec![sym("v-dup-d"), 31, rb, 1], __th_2);
            xa_be_a64_emit(vec![sym("v-zip1-d"), rd, 30, 31], __th_3)
        }
    } else {
        xa_be_a64_emit(vec![sym("v-zip1-d"), rd, ra, rb], s1)
    };
    xa_be_a64_v_put(d0_xloc, rd, fr, s2)
}

/// Lower `v.broadcast`: splat a scalar (zero, float, or integer) across every lane of `d0-ty`.
pub fn xa_be_a64_emit_v_broadcast(d0_xloc: Val, d0_ty: Val, src_op: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let ety = nth(0, xa_be_a64_vec_info(d0_ty));
    let arr = xa_be_a64_v_arr_of(d0_ty);
    let tag = xa_air_v_op_tag(src_op);
    let zero_p = (
        (al_eq(tag, sym("imm-i")) && (xa_air_v_op_arg1(src_op) == 0)) ||
        (al_eq(tag, sym("imm-f")) && (xa_air_v_op_arg1(src_op) == "0.0"))
    );
    let rd = xa_be_a64_v_dst_reg(d0_xloc, 30);
    xa_be_a64_v_put(d0_xloc, rd, fr, (if al_truthy(&(zero_p)) { xa_be_a64_emit(vec![sym("v-movi0"), rd], st) } else { (if ((ety == "f64") || (ety == "f32")) { {
        let sx = xa_be_a64_op_fpr_reg(src_op, loc_map, vmap, fr);
        let rs = (if (sx >= 0) { sx } else { 31 });
        let s0 = if (sx >= 0) {
            st
        } else {
            xa_be_a64_load_op_fpr_typed(src_op, ety, 31, loc_map, vmap, fr, data_map, st)
        };
        xa_be_a64_emit(vec![sym("v-dup-elt"), arr, rd, rs, 0], s0)
    } } else { {
        let sg = xa_be_a64_op_gpr_reg(src_op, loc_map, vmap, fr);
        let rs = (if (sg >= 0) { sg } else { 16 });
        let s0 = if (sg >= 0) {
            st
        } else {
            xa_be_a64_load_op_gpr(src_op, 16, loc_map, vmap, fr, None, data_map, st)
        };
        xa_be_a64_emit(vec![sym("v-dup-gpr"), arr, rd, rs], s0)
    } }) }))
}

/// Emit the scalar emulation of one i64 lane of `v.mul` / `v.fma` (a*b, or a*b + c, wrapping) in `tmp0..tmp2`.
pub fn xa_be_a64_simd_lane_step(opstr: Val, off: Val, tmp0: Val, tmp1: Val, tmp2: Val, t0: Val, st: Val) -> Val {
    let d_a = al_wrap((tmp0 + off));
    let s1 = {
        let __th_1 = st;
        let __th_2 = xa_be_a64_emit_load_off(sym("x"), 16, 29, d_a, 17, __th_1);
        let __th_3 = xa_be_a64_emit_load_off(sym("x"), t0, 29, al_wrap((tmp1 + off)), 17, __th_2);
        xa_be_a64_emit(vec![sym("mul"), 16, 16, t0], __th_3)
    };
    let s2 = if (opstr == "v.fma") {
        {
            let __th_1 = s1;
            let __th_2 = xa_be_a64_emit_load_off(sym("x"), t0, 29, al_wrap((tmp2 + off)), 17, __th_1);
            xa_be_a64_emit(vec![sym("add-r"), 16, 16, t0], __th_2)
        }
    } else {
        s1
    };
    xa_be_a64_emit_store_off(sym("x"), 16, 29, d_a, 17, s2)
}

/// Unroll the i64 lane emulation across lanes `0..lanes-1`.
pub fn xa_be_a64_simd_lane_loop(opstr: Val, idx: Val, lanes: Val, tmp0: Val, tmp1: Val, tmp2: Val, t0: Val, st: Val) -> Val {
    if (idx >= lanes) {
        st
    } else {
        xa_be_a64_simd_lane_loop(opstr, al_wrap((idx + 1)), lanes, tmp0, tmp1, tmp2, t0, xa_be_a64_simd_lane_step(opstr, al_wrap((idx * 8)), tmp0, tmp1, tmp2, t0, st))
    }
}

/// Lower `v.mul`/`v.fma` on i64 lanes via staged scalar emulation in `tmp0..tmp2` (NEON lacks 64x64->64 `mul.2d`),
/// keeping every emitted instruction inside the post-emission A64 mnemonic whitelist.
pub fn xa_be_a64_emit_v_lane_op(opstr: Val, d0_xloc: Val, vty: Val, op_a: Val, op_b: Val, op_c: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let vi = xa_be_a64_vec_info(vty);
    let ety = nth(0, vi);
    let chk = if (ety == "i64") {
        true
    } else {
        panic!("{}", concat("xa_be_a64: no lane emulation for ", opstr, " on ", ety))
    };
    let tmp0 = xa_be_a64_fr_tmp0(fr);
    let tmp1 = xa_be_a64_fr_tmp1(fr);
    let tmp2 = xa_be_a64_fr_tmp2(fr);
    let tmp3 = xa_be_a64_fr_tmp3(fr);
    let t0 = xa_be_a64_pick_gpr_temp(None);
    let s0 = {
        let __th_1 = st;
        let __th_2 = xa_be_a64_load_op_fpr(op_a, 30, loc_map, vmap, fr, data_map, __th_1);
        let __th_3 = xa_be_a64_emit_store_off(sym("q"), 30, 29, tmp0, 17, __th_2);
        let __th_4 = xa_be_a64_load_op_fpr(op_b, 30, loc_map, vmap, fr, data_map, __th_3);
        xa_be_a64_emit_store_off(sym("q"), 30, 29, tmp1, 17, __th_4)
    };
    let s1 = if op_c.is_none() {
        s0
    } else {
        {
            let __th_1 = s0;
            let __th_2 = xa_be_a64_load_op_fpr(op_c, 30, loc_map, vmap, fr, data_map, __th_1);
            xa_be_a64_emit_store_off(sym("q"), 30, 29, tmp2, 17, __th_2)
        }
    };
    let s2a = xa_be_a64_emit_store_off(sym("x"), t0, 29, tmp3, 17, s1);
    let s2b = xa_be_a64_simd_lane_loop(opstr, 0, nth(1, vi), tmp0, tmp1, tmp2, t0, s2a);
    let s2 = xa_be_a64_emit_load_off(sym("x"), t0, 29, tmp3, 17, s2b);
    let dx = xa_be_a64_op_fpr_id(d0_xloc);
    if (dx >= 0) {
        xa_be_a64_emit_load_off(sym("q"), dx, 29, tmp0, 17, s2)
    } else {
        xa_be_a64_mov_xloc(d0_xloc, cons(sym("mem-simd"), tmp0), fr, s2)
    }
}

/// Fails closed (raises) when a `v.*` instruction's result or any operand (variable or `imm-type`) is a vector wider
/// than 128 bits: the AArch64 lowering stages vectors through 16-byte temps. Returns t otherwise.
pub fn xa_be_a64_v_chk_inst(opstr: Val, args: Val, d0_ty: Val, valtbl: Val) -> Val {
    if (al_truthy(&(xa_be_a64_v_wide_ty_p(d0_ty))) ||
        al_truthy(&(xa_be_a64_v_wide_ops_p(args, valtbl)))) {
        panic!("{}", concat("xa_be_a64: ", concat(opstr, " of a vector wider than 128 bits is x86-64 AVX only")));
    } else {
        true
    }
}

/// Whether an AIR type is a vector wider than 16 bytes.
pub fn xa_be_a64_v_wide_ty_p(ty: Val) -> Val {
    (pairp(ty) && (al_eq(head(ty), sym("vec")) && (nth(3, xa_be_a64_vec_info(ty)) > 16)))
}

/// Whether any operand is a vector wider than 16 bytes (an `imm-type` payload or a variable's declared type).
pub fn xa_be_a64_v_wide_ops_p(ops: Val, valtbl: Val) -> Val {
    if (!pairp(ops)) {
        None
    } else if al_truthy(&({
        let op = head(ops);
        if pairp(op) {
            al_or(
                if al_eq(xa_air_v_op_tag(op), sym("imm-type")) {
                    xa_be_a64_v_wide_ty_p(xa_air_v_op_arg1(op))
                } else {
                    None
                },
                || if al_eq(xa_air_v_op_tag(op), sym("var")) {
                    xa_be_a64_v_wide_ty_p(xa_air_v_op_type(op, valtbl))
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
        xa_be_a64_v_wide_ops_p(tail(ops), valtbl)
    }
}

/// NEON mnemonic for a lane-wise `v.add`/`v.mul`/`v.div`/`v.cmpeq`/`v.fma`/`v.or` on element type `ety`, or nil
/// where NEON has no instruction (64-bit integer multiply), which keeps the lane emulation.
pub fn xa_be_a64_v_neon_mn(opstr: Val, ety: Val) -> Val {
    let fl = ((ety == "f64") || (ety == "f32"));
    if (opstr == "v.add") {
        if al_truthy(&(fl)) {
            sym("v-fadd")
        } else {
            sym("v-add")
        }
    } else if (opstr == "v.sub") {
        if al_truthy(&(fl)) {
            sym("v-fsub")
        } else {
            sym("v-sub")
        }
    } else if (opstr == "v.mul") {
        if al_truthy(&(fl)) {
            sym("v-fmul")
        } else if (ety == "i64") {
            None
        } else {
            sym("v-mul")
        }
    } else if (opstr == "v.div") {
        if al_truthy(&(fl)) {
            sym("v-fdiv")
        } else {
            None
        }
    } else if (opstr == "v.min") {
        if (al_truthy(&(fl)) || (ety == "i64")) {
            None
        } else {
            sym("v-smin")
        }
    } else if (opstr == "v.max") {
        if (al_truthy(&(fl)) || (ety == "i64")) {
            None
        } else {
            sym("v-smax")
        }
    } else if (opstr == "v.cmpeq") {
        if al_truthy(&(fl)) {
            sym("v-fcmeq")
        } else {
            sym("v-cmeq")
        }
    } else if (opstr == "v.cmpgt") {
        if al_truthy(&(fl)) {
            sym("v-fcmgt")
        } else {
            sym("v-cmgt")
        }
    } else if (opstr == "v.fma") {
        if al_truthy(&(fl)) {
            sym("v-fmla")
        } else if (ety == "i64") {
            None
        } else {
            sym("v-mla")
        }
    } else if (opstr == "v.or") {
        sym("v-orr")
    } else if (opstr == "v.and") {
        sym("v-and")
    } else if (opstr == "v.xor") {
        sym("v-eor")
    } else {
        None
    }
}

/// Arrangement operand of a lane-wise NEON op: bytes (b8/b16) for the bitwise ORR, else the vector's lanes.
pub fn xa_be_a64_v_op_arr(opstr: Val, vty: Val) -> Val {
    if ((opstr == "v.or") || (opstr == "v.and") || (opstr == "v.xor")) {
        if (nth(3, xa_be_a64_vec_info(vty)) > 8) {
            sym("b16")
        } else {
            sym("b8")
        }
    } else {
        xa_be_a64_v_arr_of(vty)
    }
}

/// Lower `v.min`/`v.max` on f32/f64/i64 lanes via NEON `fcmgt`/`cmgt` + `bsl` so float NaN and -0.0/+0.0 match
/// scalar `(if (< a b) a b)` / `(if (> a b) a b)` and x86-64 SSE `minps`/`minpd`/`maxps`/`maxpd` bit-for-bit.
pub fn xa_be_a64_emit_v_neon_minmax(min_p: Val, vty: Val, d0_xloc: Val, op_a: Val, op_b: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let vi = xa_be_a64_vec_info(vty);
    let ety = nth(0, vi);
    let fl = ((ety == "f64") || (ety == "f32"));
    let cmp_mn = (if al_truthy(&(fl)) { sym("v-fcmgt") } else { sym("v-cmgt") });
    let arr = xa_be_a64_v_arr_of(vty);
    let barr = (if (nth(3, vi) > 8) { sym("b16") } else { sym("b8") });
    let pa = xa_be_a64_v_src(op_a, 30, loc_map, vmap, fr, data_map, st);
    let pb = xa_be_a64_v_src(op_b, 31, loc_map, vmap, fr, data_map, tail(pa));
    let ra = head(pa);
    let rb = head(pb);
    let dx = xa_be_a64_op_fpr_id(d0_xloc);
    let borrow = (
        ((dx < 0) || ((dx == ra) || (dx == rb))) &&
        (((ra == 30) || (rb == 30)) && ((ra == 31) || (rb == 31)))
    );
    let rm = (if ((dx >= 0) && (!(dx == ra)) && (!(dx == rb))) { dx } else { (if ((!(ra == 30)) && (!(rb == 30))) { 30 } else { (if ((!(ra == 31)) && (!(rb == 31))) { 31 } else { xa_be_a64_pick_fpr_temp(vec![dx, 30, 31]) }) }) });
    let s0 = if al_truthy(&(borrow)) {
        {
            let __th_1 = tail(pb);
            let __th_2 = xa_be_a64_emit(vec![sym("sub-i"), 31, 31, 16], __th_1);
            xa_be_a64_emit(vec![sym("str-q"), rm, 31, 0], __th_2)
        }
    } else {
        tail(pb)
    };
    let s1 = {
        let __th_1 = s0;
        let __th_2 = xa_be_a64_emit(
            if al_truthy(&(min_p)) {
                vec![cmp_mn, arr, rm, rb, ra]
            } else {
                vec![cmp_mn, arr, rm, ra, rb]
            },
            __th_1
        );
        let __th_3 = xa_be_a64_emit(vec![sym("v-bsl"), barr, rm, ra, rb], __th_2);
        xa_be_a64_v_put(d0_xloc, rm, fr, __th_3)
    };
    if al_truthy(&(borrow)) {
        let __th_1 = s1;
        let __th_2 = xa_be_a64_emit(vec![sym("ldr-q"), rm, 31, 0], __th_1);
        xa_be_a64_emit(vec![sym("add-i"), 31, 31, 16], __th_2)
    } else {
        s1
    }
}

/// Lower `v.add`/`v.mul`/`v.cmpeq`/`v.or` as one NEON instruction vD = vA op vB (float lanes keep the a op b order,
/// so NaN-payload selection matches the scalar FADD/FMUL path); spilled operands stage in v30/v31.
pub fn xa_be_a64_emit_v_neon_bin(mn: Val, arr: Val, d0_xloc: Val, op_a: Val, op_b: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let pa = xa_be_a64_v_src(op_a, 30, loc_map, vmap, fr, data_map, st);
    let pb = xa_be_a64_v_src(op_b, 31, loc_map, vmap, fr, data_map, tail(pa));
    let rd = xa_be_a64_v_dst_reg(d0_xloc, 30);
    xa_be_a64_v_put(d0_xloc, rd, fr, xa_be_a64_emit(vec![mn, arr, rd, head(pa), head(pb)], tail(pb)))
}

/// Lower `v.sqrt` as one NEON FSQRT vD = sqrt(vA) (the result register is write-only, so any aliasing is exact); a
/// spilled operand stages in v30.
pub fn xa_be_a64_emit_v_neon_un(mn: Val, arr: Val, d0_xloc: Val, op_a: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let pa = xa_be_a64_v_src(op_a, 30, loc_map, vmap, fr, data_map, st);
    let rd = xa_be_a64_v_dst_reg(d0_xloc, 30);
    xa_be_a64_v_put(d0_xloc, rd, fr, xa_be_a64_emit(vec![mn, arr, rd, head(pa)], tail(pa)))
}

/// Widen the products and reduce adjacent lanes without overflowing an i16 intermediate.
// local
fn xa_be_a64_vsdot_partials(byte_p: Val, r0: Val, r1: Val, ra: Val, rb: Val, st: Val) -> Val {
    let s0 = xa_be_a64_emit(
        vec![(if al_truthy(&(byte_p)) { sym("v-smull-h8") } else { sym("v-smull-s4") }), r0, ra, rb],
        st
    );
    let s1 = xa_be_a64_emit(
        vec![(if al_truthy(&(byte_p)) { sym("v-smull2-h8") } else { sym("v-smull2-s4") }), r1, ra, rb],
        s0
    );
    let s2 = if al_truthy(&(byte_p)) {
        {
            let __th_1 = s1;
            let __th_2 = xa_be_a64_emit(vec![sym("v-saddlp-s4"), r0, r0], __th_1);
            xa_be_a64_emit(vec![sym("v-saddlp-s4"), r1, r1], __th_2)
        }
    } else {
        s1
    };
    xa_be_a64_emit(vec![sym("v-addp-s4"), r0, r0, r1], s2)
}

/// Lower signed byte dot using ARMv8.2-A `+dotprod` `sdot vD.4s, vA.16b, vB.16b` in place when possible.
// local
fn xa_be_a64_emit_vsdot_dp(dst: Val, acc: Val, a: Val, b: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let pa = xa_be_a64_v_src(a, 30, loc_map, vmap, fr, data_map, st);
    let pb = xa_be_a64_v_src(b, 31, loc_map, vmap, fr, data_map, tail(pa));
    let ra = head(pa);
    let rb = head(pb);
    let dx = xa_be_a64_op_fpr_id(dst);
    let cx = xa_be_a64_op_fpr_reg(acc, loc_map, vmap, fr);
    let in_dst = ((dx >= 0) && ((dx == cx) || ((!(dx == ra)) && (!(dx == rb)))));
    let free_sc = (if ((!(ra == 30)) && (!(rb == 30))) { 30 } else { (if ((!(ra == 31)) && (!(rb == 31))) { 31 } else { -1 }) });
    let borrow = ((!al_truthy(&(in_dst))) && (free_sc < 0));
    let rc = (if al_truthy(&(in_dst)) { dx } else { (if (free_sc >= 0) { free_sc } else { xa_be_a64_pick_fpr_temp(vec![dx, cx, ra, rb, 30, 31]) }) });
    let s0 = if al_truthy(&(borrow)) {
        {
            let __th_1 = tail(pb);
            let __th_2 = xa_be_a64_emit(vec![sym("sub-i"), 31, 31, 16], __th_1);
            xa_be_a64_emit(vec![sym("str-q"), rc, 31, 0], __th_2)
        }
    } else {
        tail(pb)
    };
    let s1 = (if (cx == rc) { s0 } else { (if (cx >= 0) { xa_be_a64_emit(vec![sym("v-mov"), rc, cx], s0) } else { xa_be_a64_load_op_fpr(acc, rc, loc_map, vmap, fr, data_map, s0) }) });
    let s2 = xa_be_a64_emit(vec![sym("v-sdot-s4"), rc, ra, rb], s1);
    let s3 = (if al_truthy(&(in_dst)) { s2 } else { xa_be_a64_v_put(dst, rc, fr, s2) });
    if al_truthy(&(borrow)) {
        let __th_1 = s3;
        let __th_2 = xa_be_a64_emit(vec![sym("ldr-q"), rc, 31, 0], __th_1);
        xa_be_a64_emit(vec![sym("add-i"), 31, 31, 16], __th_2)
    } else {
        s3
    }
}

/// Lower signed byte or halfword dots: uses ARMv8.2-A `sdot` when `+dotprod` is enabled, else baseline NEON.
// local
fn xa_be_a64_emit_vsdot(dst: Val, args: Val, valtbl: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let acc = head(args);
    let a = nth(1, args);
    let b = nth(2, args);
    let byte_p = (nth(0, xa_be_a64_vec_info(xa_air_v_op_type(a, valtbl))) == "i8");
    if (al_truthy(&(byte_p)) && al_truthy(&(xa_be_a64_use_dotprod_p(nth(2, st))))) {
        xa_be_a64_emit_vsdot_dp(dst, acc, a, b, loc_map, vmap, fr, data_map, st)
    } else {
        let pa = xa_be_a64_v_src(a, 30, loc_map, vmap, fr, data_map, st);
        let pb = xa_be_a64_v_src(b, 31, loc_map, vmap, fr, data_map, tail(pa));
        let rd = xa_be_a64_v_dst_reg(dst, 30);
        let avoid = vec![rd, head(pa), head(pb), xa_be_a64_op_fpr_reg(acc, loc_map, vmap, fr)];
        let r0 = xa_be_a64_pick_fpr_temp(avoid);
        let r1 = xa_be_a64_pick_fpr_temp(cons(r0, avoid));
        let s0 = {
            let __th_1 = tail(pb);
            let __th_2 = xa_be_a64_emit(vec![sym("sub-i"), 31, 31, 32], __th_1);
            xa_be_a64_emit(vec![sym("stp-q-off"), r0, r1, 31, 0], __th_2)
        };
        let s1 = xa_be_a64_vsdot_partials(byte_p, r0, r1, head(pa), head(pb), s0);
        let pc = xa_be_a64_v_src(acc, 31, loc_map, vmap, fr, data_map, s1);
        let __th_1 = tail(pc);
        let __th_2 = xa_be_a64_emit(vec![sym("v-add"), sym("s4"), rd, r0, head(pc)], __th_1);
        let __th_3 = xa_be_a64_emit(vec![sym("ldp-q-off"), r0, r1, 31, 0], __th_2);
        let __th_4 = xa_be_a64_emit(vec![sym("add-i"), 31, 31, 32], __th_3);
        xa_be_a64_v_put(dst, rd, fr, __th_4)
    }
}

/// Lower `v.fma` (a*b + c: FMLA single-rounding for float lanes, MLA wrapping for integer lanes) accumulating into
/// c's value: in place when the result shares c's register, else in the result register when it aliases neither
/// multiplicand, else in v31. A spilled multiplicand loads into v30; when both are spilled the second borrows a
/// caller-saved V register saved below sp.
pub fn xa_be_a64_emit_v_neon_fma(mn: Val, arr: Val, d0_xloc: Val, op_a: Val, op_b: Val, op_c: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let dx = xa_be_a64_op_fpr_id(d0_xloc);
    let ax = xa_be_a64_op_fpr_reg(op_a, loc_map, vmap, fr);
    let bx = xa_be_a64_op_fpr_reg(op_b, loc_map, vmap, fr);
    let cx = xa_be_a64_op_fpr_reg(op_c, loc_map, vmap, fr);
    let acc = (if ((dx >= 0) && ((dx == cx) || ((!(dx == ax)) && (!(dx == bx))))) { dx } else { 31 });
    let s0 = (if (cx == acc) { st } else { (if (cx >= 0) { xa_be_a64_emit(vec![sym("v-mov"), acc, cx], st) } else { xa_be_a64_load_op_fpr(op_c, acc, loc_map, vmap, fr, data_map, st) }) });
    let ra = (if (ax >= 0) { ax } else { 30 });
    let s1 = (if (ax >= 0) { s0 } else { xa_be_a64_load_op_fpr(op_a, 30, loc_map, vmap, fr, data_map, s0) });
    let same_ab = ((ax < 0) && ((bx < 0) && (op_a == op_b)));
    let borrow = ((ax < 0) && ((bx < 0) && (!al_truthy(&(same_ab)))));
    let tf = (if al_truthy(&(borrow)) { xa_be_a64_pick_fpr_temp(vec![cx, dx, acc, 30, 31]) } else { -1 });
    let rb = (if (bx >= 0) { bx } else { (if (ax < 0) { (if al_truthy(&(same_ab)) { 30 } else { tf }) } else { 30 }) });
    let s2 = (if ((bx >= 0) || al_truthy(&(same_ab))) { s1 } else { (if al_truthy(&(borrow)) { {
        let __th_1 = s1;
        let __th_2 = xa_be_a64_emit(vec![sym("sub-i"), 31, 31, 16], __th_1);
        let __th_3 = xa_be_a64_emit(vec![sym("str-q"), tf, 31, 0], __th_2);
        xa_be_a64_load_op_fpr(op_b, tf, loc_map, vmap, fr, data_map, __th_3)
    } } else { xa_be_a64_load_op_fpr(op_b, 30, loc_map, vmap, fr, data_map, s1) }) });
    let s3 = xa_be_a64_emit(vec![mn, arr, acc, ra, rb], s2);
    let s4 = if al_truthy(&(borrow)) {
        {
            let __th_1 = s3;
            let __th_2 = xa_be_a64_emit(vec![sym("ldr-q"), tf, 31, 0], __th_1);
            xa_be_a64_emit(vec![sym("add-i"), 31, 31, 16], __th_2)
        }
    } else {
        s3
    };
    xa_be_a64_v_put(d0_xloc, acc, fr, s4)
}

/// Widen the selected half with baseline NEON, including exact subnormals and quieted NaN payloads.
// local
fn xa_be_a64_emit_vf16_widen(dst: Val, args: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let hi_p = (xa_air_v_op_arg1(nth(1, args)) == 1);
    let ps = xa_be_a64_v_src(head(args), 30, loc_map, vmap, fr, data_map, st);
    let rd = xa_be_a64_v_dst_reg(dst, 30);
    xa_be_a64_v_put(dst, rd, fr, xa_be_a64_emit(
        vec![(if al_truthy(&(hi_p)) { sym("v-fcvtl2-h") } else { sym("v-fcvtl-h") }), rd, head(ps)],
        tail(ps)
    ))
}

/// After IEEE half conversion, a lane is NaN iff its sign-cleared bits exceed +infinity.
/// Classifying the packed result handles both halves with one mask and preserves signed zero and infinity.
// local
fn xa_be_a64_vf16_narrow_nan(rc: Val, st: Val) -> Val {
    let __th_1 = st;
    let __th_2 = xa_be_a64_emit(vec![sym("movz"), 16, 32767, 0], __th_1);
    let __th_3 = xa_be_a64_emit(vec![sym("v-dup-gpr"), sym("h8"), 31, 16], __th_2);
    let __th_4 = xa_be_a64_emit(vec![sym("v-and"), sym("b16"), 31, 30, 31], __th_3);
    let __th_5 = xa_be_a64_emit(vec![sym("movz"), 16, 31744, 0], __th_4);
    let __th_6 = xa_be_a64_emit(vec![sym("v-dup-gpr"), sym("h8"), rc, 16], __th_5);
    let __th_7 = xa_be_a64_emit(vec![sym("v-cmgt"), sym("h8"), 31, 31, rc], __th_6);
    let __th_8 = xa_be_a64_emit(vec![sym("movz"), 16, 32256, 0], __th_7);
    let __th_9 = xa_be_a64_emit(vec![sym("v-dup-gpr"), sym("h8"), rc, 16], __th_8);
    xa_be_a64_emit(vec![sym("v-bsl"), sym("b16"), 31, rc, 30], __th_9)
}

/// Pack into v30 before touching the allocated destination (which may alias either input).
/// For a spilled destination borrow and restore one full V register for the NaN mask constants.
// local
fn xa_be_a64_emit_vf16_narrow(dst: Val, args: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let lo = xa_be_a64_v_src(head(args), 30, loc_map, vmap, fr, data_map, st);
    let hi = xa_be_a64_v_src(nth(1, args), 31, loc_map, vmap, fr, data_map, tail(lo));
    let dx = xa_be_a64_op_fpr_id(dst);
    let spill_p = (dx < 0);
    let rc = (if al_truthy(&(spill_p)) { xa_be_a64_pick_fpr_temp(vec![30, 31]) } else { dx });
    let s0 = {
        let __th_1 = tail(hi);
        let __th_2 = xa_be_a64_emit(vec![sym("v-fcvtn-h"), 30, head(lo)], __th_1);
        xa_be_a64_emit(vec![sym("v-fcvtn2-h"), 30, head(hi)], __th_2)
    };
    let s1 = if al_truthy(&(spill_p)) {
        {
            let __th_1 = s0;
            let __th_2 = xa_be_a64_emit(vec![sym("sub-i"), 31, 31, 16], __th_1);
            xa_be_a64_emit(vec![sym("str-q"), rc, 31, 0], __th_2)
        }
    } else {
        s0
    };
    let s2 = xa_be_a64_vf16_narrow_nan(rc, s1);
    let s3 = if al_truthy(&(spill_p)) {
        {
            let __th_1 = s2;
            let __th_2 = xa_be_a64_emit(vec![sym("ldr-q"), rc, 31, 0], __th_1);
            xa_be_a64_emit(vec![sym("add-i"), 31, 31, 16], __th_2)
        }
    } else {
        s2
    };
    xa_be_a64_v_put(dst, 31, fr, s3)
}

/// Lower `v.widen` of the low lanes: f32 -> f64 exactly with FCVTL, i32 -> i64 sign-extended with SXTL.
pub fn xa_be_a64_emit_v_widen(d0_xloc: Val, d0_ty: Val, src_op: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let fl = (nth(0, xa_be_a64_vec_info(d0_ty)) == "f64");
    let ps = xa_be_a64_v_src(src_op, 30, loc_map, vmap, fr, data_map, st);
    let rd = xa_be_a64_v_dst_reg(d0_xloc, 30);
    xa_be_a64_v_put(d0_xloc, rd, fr, xa_be_a64_emit(
        vec![(if al_truthy(&(fl)) { sym("v-fcvtl") } else { sym("v-sxtl") }), rd, head(ps)],
        tail(ps)
    ))
}

/// Lower `v.extract` of lane k (scalar) or of the k-th 4/8/16-byte part (vector): from a V register by SMOV/UMOV
/// (integer lanes sign-extended like the scalar loads) or a scalar DUP / register copy; from a spill slot by one load.
pub fn xa_be_a64_emit_v_extract(d0_xloc: Val, d0_ty: Val, src_op: Val, k: Val, valtbl: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let sty = xa_air_v_op_type(src_op, valtbl);
    let svi = xa_be_a64_vec_info(sty);
    let ety = nth(0, svi);
    let eb = nth(2, svi);
    let vec_p = (pairp(d0_ty) && al_eq(head(d0_ty), sym("vec")));
    let db = (if al_truthy(&(vec_p)) { nth(3, xa_be_a64_vec_info(d0_ty)) } else { eb });
    let fp_p = (if al_truthy(&(vec_p)) { vec_p } else { ((ety == "f64") || (ety == "f32")) });
    let chk = if ((!al_truthy(&(fp_p))) || (db == 4) || (db == 8) || (db == 16)) {
        true
    } else {
        panic!("{}", concat("xa_be_a64: v.extract of a ", concat(db.to_string(), "-byte part is unsupported")))
    };
    let sx = xa_be_a64_op_fpr_reg(src_op, loc_map, vmap, fr);
    let sxl = if al_eq(xa_air_v_op_tag(src_op), sym("var")) {
        xa_be_a64_vreg_loc(xa_air_v_op_arg1(src_op), loc_map, vmap, fr)
    } else {
        None
    };
    let moff = if ((sx < 0) &&
            pairp(sxl) &&
            (al_eq(head(sxl), sym("mem-simd")) || al_eq(head(sxl), sym("mem-16tmp")))) {
        tail(sxl)
    } else {
        None
    };
    if ((!moff.is_none()) && al_truthy(&(fp_p))) {
        let rd = xa_be_a64_v_dst_reg(d0_xloc, 30);
        xa_be_a64_v_put(d0_xloc, rd, fr, xa_be_a64_emit_load_off(
            (if (db == 16) { sym("q") } else { (if (db == 8) { sym("d") } else { sym("s") }) }),
            rd,
            29,
            al_wrap((moff + al_wrap((k * db)))),
            17,
            st
        ))
    } else if (!moff.is_none()) {
        let dg = xa_be_a64_op_gpr_id(d0_xloc);
        let rd = (if (dg >= 0) { dg } else { 16 });
        let __th_1 = st;
        let __th_2 = xa_be_a64_emit_load_off(
            (if (eb == 1) { sym("sb") } else { (if (eb == 2) { sym("sh") } else { (if (eb == 4) { sym("sw") } else { sym("x") }) }) }),
            rd,
            29,
            al_wrap((moff + al_wrap((k * eb)))),
            17,
            __th_1
        );
        xa_be_a64_store_gpr(d0_xloc, rd, __th_2)
    } else if al_truthy(&(fp_p)) {
        let ps = xa_be_a64_v_src(src_op, 30, loc_map, vmap, fr, data_map, st);
        let rs = head(ps);
        let rd = xa_be_a64_v_dst_reg(d0_xloc, 31);
        xa_be_a64_v_put(d0_xloc, rd, fr, (if (db == 16) { (if (rd == rs) { tail(ps) } else { xa_be_a64_emit(vec![sym("v-mov"), rd, rs], tail(ps)) }) } else { (if (db == 8) { xa_be_a64_emit(vec![sym("v-dup-d"), rd, rs, k], tail(ps)) } else { xa_be_a64_emit(vec![sym("v-dup-s"), rd, rs, k], tail(ps)) }) }))
    } else {
        let ps = xa_be_a64_v_src(src_op, 30, loc_map, vmap, fr, data_map, st);
        let dg = xa_be_a64_op_gpr_id(d0_xloc);
        let rd = (if (dg >= 0) { dg } else { 16 });
        let mn = (if (eb == 1) { sym("v-smov-b") } else { (if (eb == 2) { sym("v-smov-h") } else { (if (eb == 4) { sym("v-smov-s") } else { sym("v-umov-d") }) }) });
        let __th_1 = tail(ps);
        let __th_2 = xa_be_a64_emit(vec![mn, rd, head(ps), k], __th_1);
        xa_be_a64_store_gpr(d0_xloc, rd, __th_2)
    }
}

/// Fold movemask bits in v31: each step merges adjacent s-byte lanes (each holding s/eb mask bits in its low bits)
/// into 2s-byte lanes with USRA by 8s - s/eb, until each 64-bit lane holds its lanes' bits in its low byte.
pub fn xa_be_a64_v_mask_fold_loop(s: Val, eb: Val, q: Val, st: Val) -> Val {
    if (s >= 8) {
        st
    } else {
        let s2 = al_wrap((s * 2));
        let arr = (if (s2 == 8) { sym("d2") } else { (if (s2 == 4) { (if al_truthy(&(q)) { sym("s4") } else { sym("s2") }) } else { (if al_truthy(&(q)) { sym("h8") } else { sym("h4") }) }) });
        xa_be_a64_v_mask_fold_loop(s2, eb, q, xa_be_a64_emit(vec![sym("v-usra"), arr, 31, 31, al_wrap((al_wrap((8 * s)) - al_div(s, eb)))], st))
    }
}

/// Lower `v.movemask` (lane sign bits packed into the low bits of a GPR): USHR isolates each sign bit, USRA folds
/// lane pairs, then the low bytes of the two 64-bit halves are joined (masked to the vector's lane count).
pub fn xa_be_a64_emit_v_movemask(d0_xloc: Val, src_op: Val, valtbl: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let vty = xa_air_v_op_type(src_op, valtbl);
    let vi = xa_be_a64_vec_info(vty);
    let lanes = nth(1, vi);
    let eb = nth(2, vi);
    let q = (nth(3, vi) > 8);
    let half = al_div(8, eb);
    let all = (if al_truthy(&(q)) { al_wrap((2 * half)) } else { half });
    let ps = xa_be_a64_v_src(src_op, 30, loc_map, vmap, fr, data_map, st);
    let dg = xa_be_a64_op_gpr_id(d0_xloc);
    let rd = (if (dg >= 0) { dg } else { 16 });
    let s0 = {
        let __th_1 = tail(ps);
        let __th_2 = xa_be_a64_emit(
            vec![sym("v-ushr"), xa_be_a64_v_arr_of(vty), 31, head(ps), al_wrap((al_wrap((8 * eb)) - 1))],
            __th_1
        );
        let __th_3 = xa_be_a64_v_mask_fold_loop(eb, eb, q, __th_2);
        xa_be_a64_emit(vec![sym("v-umov-b"), rd, 31, 0], __th_3)
    };
    let s1 = if al_truthy(&(q)) {
        {
            let __th_1 = s0;
            let __th_2 = xa_be_a64_emit(vec![sym("v-umov-b"), 17, 31, 8], __th_1);
            xa_be_a64_emit(vec![sym("add-r-lsl"), rd, rd, 17, half], __th_2)
        }
    } else {
        s0
    };
    let s2 = if (lanes < all) {
        xa_be_a64_emit_bitm(
            sym("and-bm"),
            sym("and-r"),
            rd,
            rd,
            al_wrap((al_wrap((1 << (lanes & 63))) - 1)),
            17,
            s1
        )
    } else {
        s1
    };
    xa_be_a64_store_gpr(d0_xloc, rd, s2)
}

/// Lower `v.reduce` with an across-lanes NEON form where it computes the lane fold's exact value: integer add
/// (ADDV; ADDP for i64x2) and signed min/max (SMINV/SMAXV), sign-extended by SMOV; f64x2 add (FADDP); f32x4 add in
/// f64 (FCVTL halves, sequential lane order, one final rounding). Returns nil for every other form.
pub fn xa_be_a64_emit_v_neon_reduce(d0_xloc: Val, args: Val, valtbl: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let a0 = head(args);
    let has_rop = (pairp(args) && al_eq(xa_air_v_op_tag(a0), sym("imm-sym")));
    let rop = (if al_truthy(&(has_rop)) { string_downcase(xa_air_v_op_arg1(a0)) } else { "add" });
    let rem = (if al_truthy(&(has_rop)) { tail(args) } else { args });
    let has_ty = (pairp(rem) && al_eq(xa_air_v_op_tag(head(rem)), sym("imm-type")));
    let src_op = (if al_truthy(&(has_ty)) { nth(1, rem) } else { head(rem) });
    let vty = xa_air_v_op_type(src_op, valtbl);
    let vi = xa_be_a64_vec_info(vty);
    let ety = nth(0, vi);
    let eb = nth(2, vi);
    let tb = nth(3, vi);
    let int_p = (!((ety == "f64") || (ety == "f32")));
    let across = (if al_truthy(&(int_p)) { ((eb < 8) && ((tb == 16) || ((tb == 8) && (eb < 4)))) } else { None });
    let kind = (if (al_truthy(&(across)) && (rop == "add")) { sym("v-addv") } else { (if (al_truthy(&(across)) && (rop == "min")) { sym("v-sminv") } else { (if (al_truthy(&(across)) && (rop == "max")) { sym("v-smaxv") } else { (if ((ety == "i64") && (tb == 16) && (rop == "add")) { sym("i64-add") } else { (if ((ety == "i64") &&
        (tb == 16) &&
        ((rop == "mul") ||
            (rop == "and") ||
            (rop == "or") ||
            (rop == "xor") ||
            (rop == "min") ||
            (rop == "max"))) { sym("i64-lane2") } else { (if ((ety == "f64") && (tb == 16) && (rop == "add")) { sym("f64-add") } else { (if ((ety == "f64") && (tb == 16) && (rop == "mul")) { sym("f64-mul") } else { (if ((ety == "f32") && (tb == 16) && (rop == "add")) { sym("f32-add") } else { None }) }) }) }) }) }) }) });
    if kind.is_none() {
        None
    } else {
        let ps = xa_be_a64_v_src(src_op, 30, loc_map, vmap, fr, data_map, st);
        let rs = head(ps);
        let s0 = tail(ps);
        if (al_eq(kind, sym("v-addv")) ||
            al_eq(kind, sym("v-sminv")) ||
            al_eq(kind, sym("v-smaxv")) ||
            al_eq(kind, sym("i64-add"))) {
            let dg = xa_be_a64_op_gpr_id(d0_xloc);
            let rd = (if (dg >= 0) { dg } else { 16 });
            let s1 = if al_eq(kind, sym("i64-add")) {
                {
                    let __th_1 = s0;
                    let __th_2 = xa_be_a64_emit(vec![sym("v-addp-d"), 31, rs], __th_1);
                    xa_be_a64_emit(vec![sym("v-umov-d"), rd, 31, 0], __th_2)
                }
            } else {
                {
                    let __th_1 = s0;
                    let __th_2 = xa_be_a64_emit(vec![kind, xa_be_a64_v_arr_of(vty), 31, rs], __th_1);
                    xa_be_a64_emit(
                        vec![
                            (if (eb == 1) { sym("v-smov-b") } else { (if (eb == 2) { sym("v-smov-h") } else { sym("v-smov-s") }) }),
                            rd,
                            31,
                            0
                        ],
                        __th_2
                    )
                }
            };
            xa_be_a64_store_gpr(d0_xloc, rd, s1)
        } else if al_eq(kind, sym("i64-lane2")) {
            let dg = xa_be_a64_op_gpr_id(d0_xloc);
            let rd = (if (dg >= 0) { dg } else { 16 });
            let r1 = (if (rd == 16) { 17 } else { 16 });
            let s1 = {
                let __th_1 = s0;
                let __th_2 = xa_be_a64_emit(vec![sym("v-umov-d"), rd, rs, 0], __th_1);
                xa_be_a64_emit(vec![sym("v-umov-d"), r1, rs, 1], __th_2)
            };
            let s2 = (if (rop == "mul") { xa_be_a64_emit(vec![sym("mul"), rd, rd, r1], s1) } else { (if (rop == "and") { xa_be_a64_emit(vec![sym("and-r"), rd, rd, r1], s1) } else { (if (rop == "or") { xa_be_a64_emit(vec![sym("orr-r"), rd, rd, r1], s1) } else { (if (rop == "xor") { xa_be_a64_emit(vec![sym("eor-r"), rd, rd, r1], s1) } else { (if (rop == "min") { {
                let __th_1 = s1;
                let __th_2 = xa_be_a64_emit(vec![sym("cmp-r"), r1, rd], __th_1);
                xa_be_a64_emit(vec![sym("csel"), rd, r1, rd, "lt"], __th_2)
            } } else { {
                let __th_1 = s1;
                let __th_2 = xa_be_a64_emit(vec![sym("cmp-r"), r1, rd], __th_1);
                xa_be_a64_emit(vec![sym("csel"), rd, r1, rd, "gt"], __th_2)
            } }) }) }) }) });
            xa_be_a64_store_gpr(d0_xloc, rd, s2)
        } else if al_eq(kind, sym("f64-add")) {
            let rd = xa_be_a64_v_dst_reg(d0_xloc, 31);
            xa_be_a64_v_put(d0_xloc, rd, fr, xa_be_a64_emit(vec![sym("v-faddp-d"), rd, rs], s0))
        } else if al_eq(kind, sym("f64-mul")) {
            let rd = xa_be_a64_v_dst_reg(d0_xloc, 31);
            xa_be_a64_v_put(d0_xloc, rd, fr, {
                let __th_1 = s0;
                let __th_2 = xa_be_a64_emit(vec![sym("v-dup-d"), 31, rs, 1], __th_1);
                xa_be_a64_emit(vec![sym("fmul-d"), rd, rs, 31], __th_2)
            })
        } else {
            let rd = xa_be_a64_v_dst_reg(d0_xloc, 31);
            xa_be_a64_v_put(d0_xloc, rd, fr, {
                let __th_1 = s0;
                let __th_2 = xa_be_a64_emit(vec![sym("v-fcvtl"), 31, rs], __th_1);
                let __th_3 = xa_be_a64_emit(vec![sym("v-faddp-d"), 31, 31], __th_2);
                let __th_4 = xa_be_a64_emit(vec![sym("v-fcvtl2"), 30, rs], __th_3);
                let __th_5 = xa_be_a64_emit(vec![sym("fadd-d"), 31, 31, 30], __th_4);
                let __th_6 = xa_be_a64_emit(vec![sym("v-dup-d"), 30, 30, 1], __th_5);
                let __th_7 = xa_be_a64_emit(vec![sym("fadd-d"), 31, 31, 30], __th_6);
                xa_be_a64_emit(vec![sym("fcvt-sd"), rd, 31], __th_7)
            })
        }
    }
}

/// Emit one horizontal float reduction step (add, mul, or NaN-propagating min/max) on FPR accumulators.
pub fn xa_be_a64_simd_red_float_step(rop: Val, ety: Val, d_x: Val, tf: Val, st: Val) -> Val {
    let f32_p = (ety == "f32");
    let s0 = if al_truthy(&(f32_p)) {
        {
            let __th_1 = st;
            let __th_2 = xa_be_a64_emit_load_off(sym("s"), 31, 29, d_x, 17, __th_1);
            xa_be_a64_emit(vec![sym("fcvt-ds"), 31, 31], __th_2)
        }
    } else {
        xa_be_a64_emit_load_off(sym("d"), 31, 29, d_x, 17, st)
    };
    if (rop == "mul") {
        xa_be_a64_emit(vec![sym("fmul-d"), tf, tf, 31], s0)
    } else if ((rop == "min") || (rop == "max")) {
        let lsk_r = xa_be_a64_new_lbl(".Lvrfs_", s0);
        let lsk = head(lsk_r);
        let lcp_r = xa_be_a64_new_lbl(".Lvrfc_", tail(lsk_r));
        let lcp = head(lcp_r);
        let cc = (if (rop == "min") { "le" } else { "ge" });
        let __th_1 = tail(lcp_r);
        let __th_2 = xa_be_a64_emit(vec![sym("fcmp-d"), tf, tf], __th_1);
        let __th_3 = xa_be_a64_emit(vec![sym("bcond"), "vs", lsk], __th_2);
        let __th_4 = xa_be_a64_emit(vec![sym("fcmp-d"), 31, 31], __th_3);
        let __th_5 = xa_be_a64_emit(vec![sym("bcond"), "vs", lcp], __th_4);
        let __th_6 = xa_be_a64_emit(vec![sym("fcmp-d"), tf, 31], __th_5);
        let __th_7 = xa_be_a64_emit(vec![sym("bcond"), cc, lsk], __th_6);
        let __th_8 = xa_be_a64_emit(vec![sym("lbl"), lcp], __th_7);
        let __th_9 = xa_be_a64_emit(vec![sym("fmov-dd"), tf, 31], __th_8);
        xa_be_a64_emit(vec![sym("lbl"), lsk], __th_9)
    } else {
        xa_be_a64_emit(vec![sym("fadd-d"), tf, tf, 31], s0)
    }
}

/// Unroll horizontal floating-point vector reduction across lanes `1..lanes-1`.
pub fn xa_be_a64_simd_red_float_loop(rop: Val, ety: Val, idx: Val, lanes: Val, eb: Val, tmp0: Val, tf: Val, st: Val) -> Val {
    if (idx >= lanes) {
        st
    } else {
        xa_be_a64_simd_red_float_loop(rop, ety, al_wrap((idx + 1)), lanes, eb, tmp0, tf, xa_be_a64_simd_red_float_step(rop, ety, al_wrap((tmp0 + al_wrap((idx * eb)))), tf, st))
    }
}

/// Unroll horizontal integer vector reduction (add/mul/and/or/xor/signed min/max) across lanes `1..lanes-1`.
pub fn xa_be_a64_simd_red_int_loop(rop: Val, ety: Val, idx: Val, lanes: Val, eb: Val, tmp0: Val, r_acc: Val, st: Val) -> Val {
    if (idx >= lanes) {
        st
    } else {
        let d_x = al_wrap((tmp0 + al_wrap((idx * eb))));
        let signed_p = ((rop == "min") || (rop == "max"));
        let wk = (if (ety == "i8") { (if al_truthy(&(signed_p)) { sym("sb") } else { sym("b") }) } else { (if (ety == "i16") { (if al_truthy(&(signed_p)) { sym("sh") } else { sym("h") }) } else { (if (ety == "i32") { (if al_truthy(&(signed_p)) { sym("sw") } else { sym("w") }) } else { sym("x") }) }) });
        let s1 = xa_be_a64_emit_load_off(wk, 16, 29, d_x, 17, st);
        let s2 = (if (rop == "mul") { xa_be_a64_emit(vec![sym("mul"), r_acc, r_acc, 16], s1) } else { (if (rop == "and") { xa_be_a64_emit(vec![sym("and-r"), r_acc, r_acc, 16], s1) } else { (if (rop == "or") { xa_be_a64_emit(vec![sym("orr-r"), r_acc, r_acc, 16], s1) } else { (if (rop == "xor") { xa_be_a64_emit(vec![sym("eor-r"), r_acc, r_acc, 16], s1) } else { (if (rop == "min") { {
            let __th_1 = s1;
            let __th_2 = xa_be_a64_emit(vec![sym("cmp-r"), 16, r_acc], __th_1);
            xa_be_a64_emit(vec![sym("csel"), r_acc, 16, r_acc, "lt"], __th_2)
        } } else { (if (rop == "max") { {
            let __th_1 = s1;
            let __th_2 = xa_be_a64_emit(vec![sym("cmp-r"), 16, r_acc], __th_1);
            xa_be_a64_emit(vec![sym("csel"), r_acc, 16, r_acc, "gt"], __th_2)
        } } else { xa_be_a64_emit(vec![sym("add-r"), r_acc, r_acc, 16], s1) }) }) }) }) }) });
        xa_be_a64_simd_red_int_loop(rop, ety, al_wrap((idx + 1)), lanes, eb, tmp0, r_acc, s2)
    }
}

/// Lower `v.reduce` by spilling the vector to `tmp0` and folding all lanes into a scalar GPR or FPR.
pub fn xa_be_a64_emit_v_reduce(d0_xloc: Val, args: Val, valtbl: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let a0 = head(args);
    let has_rop = (pairp(args) && al_eq(xa_air_v_op_tag(a0), sym("imm-sym")));
    let rop = (if al_truthy(&(has_rop)) { string_downcase(xa_air_v_op_arg1(a0)) } else { "add" });
    let rem = (if al_truthy(&(has_rop)) { tail(args) } else { args });
    let has_ty = (pairp(rem) && al_eq(xa_air_v_op_tag(head(rem)), sym("imm-type")));
    let src_op = (if al_truthy(&(has_ty)) { nth(1, rem) } else { head(rem) });
    let vty = xa_air_v_op_type(src_op, valtbl);
    let vi = xa_be_a64_vec_info(vty);
    let ety = nth(0, vi);
    let lanes = nth(1, vi);
    let eb = nth(2, vi);
    let is_fl = ((ety == "f64") || (ety == "f32"));
    let tmp0 = xa_be_a64_fr_tmp0(fr);
    let tmp1 = xa_be_a64_fr_tmp1(fr);
    if al_truthy(&(is_fl)) {
        let dx = xa_be_a64_op_fpr_id(d0_xloc);
        let tf = (if (dx >= 0) { dx } else { 30 });
        let s0 = {
            let __th_1 = st;
            let __th_2 = xa_be_a64_load_op_fpr(src_op, 30, loc_map, vmap, fr, data_map, __th_1);
            let __th_3 = xa_be_a64_emit_store_off(sym("q"), 30, 29, tmp0, 17, __th_2);
            xa_be_a64_emit_load_off(
                (if (ety == "f32") { sym("s") } else { sym("d") }),
                tf,
                29,
                tmp0,
                17,
                __th_3
            )
        };
        let s1 = (if (ety == "f32") { xa_be_a64_emit(vec![sym("fcvt-ds"), tf, tf], s0) } else { s0 });
        let s2 = xa_be_a64_simd_red_float_loop(rop, ety, 1, lanes, eb, tmp0, tf, s1);
        let s3 = (if (ety == "f32") { xa_be_a64_emit(vec![sym("fcvt-sd"), tf, tf], s2) } else { s2 });
        xa_be_a64_store_fpr(d0_xloc, tf, fr, s3)
    } else {
        let dg = xa_be_a64_op_gpr_id(d0_xloc);
        let r_d = (if (dg >= 0) { dg } else { xa_be_a64_pick_gpr_temp(None) });
        let signed_p = ((rop == "min") || (rop == "max"));
        let wk = (if (ety == "i8") { (if al_truthy(&(signed_p)) { sym("sb") } else { sym("b") }) } else { (if (ety == "i16") { (if al_truthy(&(signed_p)) { sym("sh") } else { sym("h") }) } else { (if (ety == "i32") { (if al_truthy(&(signed_p)) { sym("sw") } else { sym("w") }) } else { sym("x") }) }) });
        let s0 = (if (dg < 0) { xa_be_a64_emit_store_off(sym("x"), r_d, 29, tmp1, 17, st) } else { st });
        let s1 = {
            let __th_1 = s0;
            let __th_2 = xa_be_a64_load_op_fpr(src_op, 30, loc_map, vmap, fr, data_map, __th_1);
            let __th_3 = xa_be_a64_emit_store_off(sym("q"), 30, 29, tmp0, 17, __th_2);
            xa_be_a64_emit_load_off(wk, r_d, 29, tmp0, 17, __th_3)
        };
        let s2 = xa_be_a64_simd_red_int_loop(rop, ety, 1, lanes, eb, tmp0, r_d, s1);
        let s3 = xa_be_a64_wrap_reg_width(r_d, ety, true, s2);
        let s4 = xa_be_a64_store_gpr(d0_xloc, r_d, s3);
        if (dg < 0) {
            xa_be_a64_emit_load_off(sym("x"), r_d, 29, tmp1, 17, s4)
        } else {
            s4
        }
    }
}

/// Linux AArch64 (asm-generic/unistd.h) syscall table
pub fn xa_be_a64_sys_num(sname: Val) -> Val {
    if (sname == "getcwd") {
        17
    } else if (sname == "dup") {
        23
    } else if (sname == "dup3") {
        24
    } else if (sname == "fcntl") {
        25
    } else if (sname == "ioctl") {
        29
    } else if (sname == "flock") {
        32
    } else if (sname == "mkdirat") {
        34
    } else if (sname == "unlinkat") {
        35
    } else if (sname == "renameat") {
        38
    } else if (sname == "ftruncate") {
        46
    } else if (sname == "fallocate") {
        47
    } else if (sname == "chdir") {
        49
    } else if (sname == "fchmod") {
        52
    } else if (sname == "fchmodat") {
        53
    } else if (sname == "openat") {
        56
    } else if (sname == "close") {
        57
    } else if (sname == "pipe2") {
        59
    } else if (sname == "getdents64") {
        61
    } else if (sname == "lseek") {
        62
    } else if (sname == "read") {
        63
    } else if (sname == "write") {
        64
    } else if (sname == "readv") {
        65
    } else if (sname == "writev") {
        66
    } else if (sname == "pread64") {
        67
    } else if (sname == "pwrite64") {
        68
    } else if (sname == "ppoll") {
        73
    } else if (sname == "readlinkat") {
        78
    } else if (sname == "newfstatat") {
        79
    } else if (sname == "fstat") {
        80
    } else if (sname == "fsync") {
        82
    } else if (sname == "fdatasync") {
        83
    } else if (sname == "io_uring_setup") {
        425
    } else if (sname == "io_uring_enter") {
        426
    } else if (sname == "exit") {
        93
    } else if (sname == "exit_group") {
        94
    } else if (sname == "futex") {
        98
    } else if (sname == "nanosleep") {
        101
    } else if (sname == "clock_gettime") {
        113
    } else if (sname == "sched_yield") {
        124
    } else if (sname == "kill") {
        129
    } else if (sname == "rt_sigaction") {
        134
    } else if (sname == "setpgid") {
        154
    } else if (sname == "waitid") {
        95
    } else if (sname == "getrlimit") {
        163
    } else if (sname == "umask") {
        166
    } else if (sname == "prctl") {
        167
    } else if (sname == "getpid") {
        172
    } else if (sname == "getppid") {
        173
    } else if (sname == "getuid") {
        174
    } else if (sname == "geteuid") {
        175
    } else if (sname == "getgid") {
        176
    } else if (sname == "getegid") {
        177
    } else if (sname == "gettid") {
        178
    } else if (sname == "socket") {
        198
    } else if (sname == "bind") {
        200
    } else if (sname == "listen") {
        201
    } else if (sname == "accept") {
        202
    } else if (sname == "connect") {
        203
    } else if (sname == "sendto") {
        206
    } else if (sname == "recvfrom") {
        207
    } else if (sname == "setsockopt") {
        208
    } else if (sname == "getsockopt") {
        209
    } else if (sname == "shutdown") {
        210
    } else if (sname == "brk") {
        214
    } else if (sname == "munmap") {
        215
    } else if (sname == "madvise") {
        233
    } else if (sname == "mlock") {
        228
    } else if (sname == "clone") {
        220
    } else if (sname == "execve") {
        221
    } else if (sname == "mmap") {
        222
    } else if (sname == "mprotect") {
        226
    } else if (sname == "accept4") {
        242
    } else if (sname == "wait4") {
        260
    } else if (sname == "prlimit64") {
        261
    } else if (sname == "renameat2") {
        276
    } else if (sname == "seccomp") {
        277
    } else if (sname == "getrandom") {
        278
    } else if (sname == "statx") {
        291
    } else if (sname == "close_range") {
        436
    } else {
        None
    }
}

/// Test whether an AIR opcode name is one of the 10 integer comparison ops (`l.eq`..`l.uge`).
pub fn xa_be_a64_cmp_op_p(opstr: Val) -> Val {
    let n = opstr.len();
    if ((n < 4) || (n > 5) || (!(al_at(opstr, 0) == 108))) {
        None
    } else {
        match al_at(opstr, 2) {
            101 => {
                (opstr == "l.eq")
            }
            110 => {
                (opstr == "l.ne")
            }
            108 => {
                ((opstr == "l.lt") || (opstr == "l.le"))
            }
            103 => {
                ((opstr == "l.gt") || (opstr == "l.ge"))
            }
            117 => {
                ((opstr == "l.ult") || ((opstr == "l.ule") || ((opstr == "l.ugt") || (opstr == "l.uge"))))
            }
            _ => {
                None
            }
        }
    }
}

/// Map an AIR integer comparison opcode to its ARMv8 condition code (`eq/ne/lt/le/gt/ge/cc/ls/hi/cs`).
pub fn xa_be_a64_cmp_op_cc(opstr: Val) -> Val {
    if (opstr == "l.eq") {
        "eq"
    } else if (opstr == "l.ne") {
        "ne"
    } else if (opstr == "l.lt") {
        "lt"
    } else if (opstr == "l.le") {
        "le"
    } else if (opstr == "l.gt") {
        "gt"
    } else if (opstr == "l.ge") {
        "ge"
    } else if (opstr == "l.ult") {
        "cc"
    } else if (opstr == "l.ule") {
        "ls"
    } else if (opstr == "l.ugt") {
        "hi"
    } else {
        "cs"
    }
}

/// Emit 2-insn `movz/movn` + `csinc`/`csneg`/`csinv` for related 1-insn constant select arms (`c` vs `c+1`, `-c`, `~c`), or nil.
// local
fn xa_be_a64_try_select_imm_pair(dg: Val, cc: Val, t_imm: Val, f_imm: Val, st: Val) -> Val {
    if (t_imm.is_none() || f_imm.is_none() || (dg >= 29) || (xa_be_a64_cc_code(cc) >= 14)) {
        None
    } else {
        let t_ok = ((t_imm >= -65536) && (t_imm <= 65535));
        let f_ok = ((f_imm >= -65536) && (f_imm <= 65535));
        if (al_truthy(&(t_ok)) && (f_imm == (t_imm + 1))) {
            let __th_1 = st;
            let __th_2 = xa_be_a64_emit_imm64(dg, t_imm, __th_1);
            xa_be_a64_emit(vec![sym("csinc"), dg, dg, dg, cc], __th_2)
        } else if (al_truthy(&(f_ok)) && (t_imm == (f_imm + 1))) {
            let __th_1 = st;
            let __th_2 = xa_be_a64_emit_imm64(dg, f_imm, __th_1);
            xa_be_a64_emit(vec![sym("csinc"), dg, dg, dg, xa_be_a64_invert_cc(cc)], __th_2)
        } else if (al_truthy(&(t_ok)) && (f_imm == (0 - t_imm))) {
            let __th_1 = st;
            let __th_2 = xa_be_a64_emit_imm64(dg, t_imm, __th_1);
            xa_be_a64_emit(vec![sym("csneg"), dg, dg, dg, cc], __th_2)
        } else if (al_truthy(&(t_ok)) && (f_imm == (-1 - t_imm))) {
            let __th_1 = st;
            let __th_2 = xa_be_a64_emit_imm64(dg, t_imm, __th_1);
            xa_be_a64_emit(vec![sym("csinv"), dg, dg, dg, cc], __th_2)
        } else {
            None
        }
    }
}

/// Emit branchless conditional select (`cset`, `csinc`, `csinv`, `csneg`, or `csel`) into GPR `dg` after NZCV flags are set.
pub fn xa_be_a64_emit_select_csel(dg: Val, cc: Val, kt: Val, kf: Val, op_t: Val, op_f: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let t_imm = if (al_eq(xa_air_v_op_tag(op_t), sym("imm-i")) &&
            numberp(xa_air_v_op_arg1(op_t)) &&
            (!f64p(xa_air_v_op_arg1(op_t)))) {
        xa_air_v_op_arg1(op_t)
    } else {
        None
    };
    let f_imm = if (al_eq(xa_air_v_op_tag(op_f), sym("imm-i")) &&
            numberp(xa_air_v_op_arg1(op_f)) &&
            (!f64p(xa_air_v_op_arg1(op_f)))) {
        xa_air_v_op_arg1(op_f)
    } else {
        None
    };
    if (op_t == op_f) {
        xa_be_a64_load_op_gpr(op_t, dg, loc_map, vmap, fr, None, data_map, st)
    } else if ((t_imm == 1) && (f_imm == 0)) {
        xa_be_a64_emit(vec![sym("cset"), dg, cc], st)
    } else if ((t_imm == 0) && (f_imm == 1)) {
        xa_be_a64_emit(vec![sym("cset"), dg, xa_be_a64_invert_cc(cc)], st)
    } else if ((t_imm == -1) && (f_imm == 0)) {
        xa_be_a64_emit(vec![sym("csinv"), dg, 31, 31, xa_be_a64_invert_cc(cc)], st)
    } else if ((t_imm == 0) && (f_imm == -1)) {
        xa_be_a64_emit(vec![sym("csinv"), dg, 31, 31, cc], st)
    } else if ((t_imm == 1) && al_eq(head(kf), sym("gpr"))) {
        xa_be_a64_emit(vec![sym("csinc"), dg, tail(kf), 31, xa_be_a64_invert_cc(cc)], st)
    } else if ((f_imm == 1) && al_eq(head(kt), sym("gpr"))) {
        xa_be_a64_emit(vec![sym("csinc"), dg, tail(kt), 31, cc], st)
    } else if ((t_imm == -1) && al_eq(head(kf), sym("gpr"))) {
        xa_be_a64_emit(vec![sym("csinv"), dg, tail(kf), 31, xa_be_a64_invert_cc(cc)], st)
    } else if ((f_imm == -1) && al_eq(head(kt), sym("gpr"))) {
        xa_be_a64_emit(vec![sym("csinv"), dg, tail(kt), 31, cc], st)
    } else {
        let ip = xa_be_a64_try_select_imm_pair(dg, cc, t_imm, f_imm, st);
        if (!ip.is_none()) {
            ip
        } else {
            let rt = (if al_eq(head(kt), sym("gpr")) { tail(kt) } else { (if al_eq(head(kt), sym("zero")) { 31 } else { 16 }) });
            let rf = (if al_eq(head(kf), sym("gpr")) { tail(kf) } else { (if al_eq(head(kf), sym("zero")) { 31 } else { 17 }) });
            let st2 = if al_eq(head(kf), sym("mem")) {
                {
                    let s_f = xa_be_a64_load_op_gpr(op_f, 17, loc_map, vmap, fr, None, data_map, st);
                    if (rt == 16) {
                        xa_be_a64_load_op_gpr(op_t, 16, loc_map, vmap, fr, None, data_map, s_f)
                    } else {
                        s_f
                    }
                }
            } else {
                {
                    let s_t = if (rt == 16) {
                        xa_be_a64_load_op_gpr(op_t, 16, loc_map, vmap, fr, None, data_map, st)
                    } else {
                        st
                    };
                    if (rf == 17) {
                        xa_be_a64_load_op_gpr(op_f, 17, loc_map, vmap, fr, None, data_map, s_t)
                    } else {
                        s_t
                    }
                }
            };
            if (rt == rf) {
                if (rt == 31) {
                    xa_be_a64_emit(vec![sym("movz"), dg, 0, 0], st2)
                } else if (dg == rt) {
                    st2
                } else {
                    xa_be_a64_emit(vec![sym("mov-rr"), dg, rt], st2)
                }
            } else {
                xa_be_a64_emit(vec![sym("csel"), dg, rt, rf, cc], st2)
            }
        }
    }
}

/// Emit branchless `fcsel-d` selecting between two f64 operands into FPR `dx` after NZCV flags are set (flag-preserving loads).
pub fn xa_be_a64_emit_select_fcsel(dx: Val, cc: Val, op_t: Val, op_f: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    if (op_t == op_f) {
        xa_be_a64_load_op_fpr(op_t, dx, loc_map, vmap, fr, data_map, st)
    } else {
        let tx = if al_eq(xa_air_v_op_tag(op_t), sym("var")) {
            xa_be_a64_op_fpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_t), loc_map, vmap, fr))
        } else {
            -1
        };
        let fx = if al_eq(xa_air_v_op_tag(op_f), sym("var")) {
            xa_be_a64_op_fpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_f), loc_map, vmap, fr))
        } else {
            -1
        };
        let rt = (if (tx >= 0) { tx } else { 30 });
        let rf = (if (fx >= 0) { fx } else { 31 });
        let st1 = (if (tx >= 0) { st } else { xa_be_a64_load_op_fpr(op_t, 30, loc_map, vmap, fr, data_map, st) });
        let st2 = if (fx >= 0) {
            st1
        } else {
            xa_be_a64_load_op_fpr(op_f, 31, loc_map, vmap, fr, data_map, st1)
        };
        if (rt == rf) {
            if (dx == rt) {
                st2
            } else {
                xa_be_a64_emit(vec![sym("fmov-dd"), dx, rt], st2)
            }
        } else {
            xa_be_a64_emit(vec![sym("fcsel-d"), dx, rt, rf, cc], st2)
        }
    }
}

/// Main per-instruction lowering dispatcher
/// Classify a `l.select` arm (`gpr`, `zero` for XZR, `dmem`, `mem`, or `imm`) to choose branchless `csel` vs branch.
pub fn xa_be_a64_sel_arm_kind(op: Val, loc_map: Val, vmap: Val, fr: Val) -> Val {
    if al_eq(xa_air_v_op_tag(op), sym("var")) {
        let xloc = xa_be_a64_vreg_loc(xa_air_v_op_arg1(op), loc_map, vmap, fr);
        if al_eq(head(xloc), sym("gpr")) {
            cons(sym("gpr"), tail(xloc))
        } else if (al_eq(head(xloc), sym("mem")) && al_truthy(&(xa_be_a64_off_direct_p(tail(xloc), 8)))) {
            cons(sym("dmem"), None)
        } else {
            cons(sym("mem"), None)
        }
    } else if (al_eq(xa_air_v_op_tag(op), sym("imm-i")) && (xa_air_v_op_arg1(op) == 0)) {
        cons(sym("zero"), 31)
    } else {
        cons(sym("imm"), None)
    }
}

/// Emit a load-all-before-store copy for constant `l.memcpy` <= 32B (using only x0..x3/x16/x17 already clobbered by
/// `l.memcpy` for cross-target overlap consistency), and unrolled 16B/8B/4B/2B/1B chunks for 33..64B.
pub fn xa_be_a64_emit_memcpy_unroll(off: Val, rem: Val, st: Val) -> Val {
    if (rem <= 0) {
        st
    } else if (rem == 1) {
        let __th_1 = st;
        let __th_2 = xa_be_a64_emit(vec![sym("ldr-b"), 16, 1, off], __th_1);
        xa_be_a64_emit(vec![sym("str-b"), 16, 0, off], __th_2)
    } else if (rem == 2) {
        let __th_1 = st;
        let __th_2 = xa_be_a64_emit(vec![sym("ldur-h"), 16, 1, off], __th_1);
        xa_be_a64_emit(vec![sym("stur-h"), 16, 0, off], __th_2)
    } else if (rem == 3) {
        let __th_1 = st;
        let __th_2 = xa_be_a64_emit(vec![sym("ldur-h"), 16, 1, off], __th_1);
        let __th_3 = xa_be_a64_emit(vec![sym("ldur-b"), 17, 1, al_wrap((off + 2))], __th_2);
        let __th_4 = xa_be_a64_emit(vec![sym("stur-h"), 16, 0, off], __th_3);
        xa_be_a64_emit(vec![sym("stur-b"), 17, 0, al_wrap((off + 2))], __th_4)
    } else if (rem == 4) {
        let __th_1 = st;
        let __th_2 = xa_be_a64_emit(vec![sym("ldur-w"), 16, 1, off], __th_1);
        xa_be_a64_emit(vec![sym("stur-w"), 16, 0, off], __th_2)
    } else if (rem <= 7) {
        let t4 = al_wrap((off + al_wrap((rem - 4))));
        let __th_1 = st;
        let __th_2 = xa_be_a64_emit(vec![sym("ldur-w"), 16, 1, off], __th_1);
        let __th_3 = xa_be_a64_emit(vec![sym("ldur-w"), 17, 1, t4], __th_2);
        let __th_4 = xa_be_a64_emit(vec![sym("stur-w"), 16, 0, off], __th_3);
        xa_be_a64_emit(vec![sym("stur-w"), 17, 0, t4], __th_4)
    } else if (rem == 8) {
        let __th_1 = st;
        let __th_2 = xa_be_a64_emit(vec![sym("ldr-x"), 16, 1, off], __th_1);
        xa_be_a64_emit(vec![sym("str-x"), 16, 0, off], __th_2)
    } else if (rem <= 15) {
        let t8 = al_wrap((off + al_wrap((rem - 8))));
        let __th_1 = st;
        let __th_2 = xa_be_a64_emit(vec![sym("ldur-x"), 16, 1, off], __th_1);
        let __th_3 = xa_be_a64_emit(vec![sym("ldur-x"), 17, 1, t8], __th_2);
        let __th_4 = xa_be_a64_emit(vec![sym("stur-x"), 16, 0, off], __th_3);
        xa_be_a64_emit(vec![sym("stur-x"), 17, 0, t8], __th_4)
    } else if (rem == 16) {
        let q = al_div(off, 8);
        let __th_1 = st;
        let __th_2 = xa_be_a64_emit(vec![sym("ldp-off"), 16, 17, 1, q], __th_1);
        xa_be_a64_emit(vec![sym("stp-off"), 16, 17, 0, q], __th_2)
    } else if (rem <= 24) {
        let q = al_div(off, 8);
        let t8 = al_wrap((off + al_wrap((rem - 8))));
        let __th_1 = st;
        let __th_2 = xa_be_a64_emit(vec![sym("ldp-off"), 16, 17, 1, q], __th_1);
        let __th_3 = xa_be_a64_emit(
            (if (rem == 24) { vec![sym("ldr-x"), 2, 1, t8] } else { vec![sym("ldur-x"), 2, 1, t8] }),
            __th_2
        );
        let __th_4 = xa_be_a64_emit(vec![sym("stp-off"), 16, 17, 0, q], __th_3);
        xa_be_a64_emit(
            (if (rem == 24) { vec![sym("str-x"), 2, 0, t8] } else { vec![sym("stur-x"), 2, 0, t8] }),
            __th_4
        )
    } else if (rem == 32) {
        let q = al_div(off, 8);
        let __th_1 = st;
        let __th_2 = xa_be_a64_emit(vec![sym("ldp-off"), 16, 17, 1, q], __th_1);
        let __th_3 = xa_be_a64_emit(vec![sym("ldp-off"), 2, 3, 1, al_wrap((q + 2))], __th_2);
        let __th_4 = xa_be_a64_emit(vec![sym("stp-off"), 16, 17, 0, q], __th_3);
        xa_be_a64_emit(vec![sym("stp-off"), 2, 3, 0, al_wrap((q + 2))], __th_4)
    } else if (rem <= 31) {
        let q = al_div(off, 8);
        let t8 = al_wrap((off + al_wrap((rem - 8))));
        let __th_1 = st;
        let __th_2 = xa_be_a64_emit(vec![sym("ldp-off"), 16, 17, 1, q], __th_1);
        let __th_3 = xa_be_a64_emit(vec![sym("ldr-x"), 2, 1, al_wrap((off + 16))], __th_2);
        let __th_4 = xa_be_a64_emit(vec![sym("ldur-x"), 3, 1, t8], __th_3);
        let __th_5 = xa_be_a64_emit(vec![sym("stp-off"), 16, 17, 0, q], __th_4);
        let __th_6 = xa_be_a64_emit(vec![sym("str-x"), 2, 0, al_wrap((off + 16))], __th_5);
        xa_be_a64_emit(vec![sym("stur-x"), 3, 0, t8], __th_6)
    } else {
        let q = al_div(off, 8);
        let __th_1 = st;
        let __th_2 = xa_be_a64_emit(vec![sym("ldp-off"), 16, 17, 1, q], __th_1);
        let __th_3 = xa_be_a64_emit(vec![sym("stp-off"), 16, 17, 0, q], __th_2);
        xa_be_a64_emit_memcpy_unroll(al_wrap((off + 16)), al_wrap((rem - 16)), __th_3)
    }
}

/// Fold an immediate integer truncation to Alien's canonical signed sub-64-bit / b1 representation.
pub fn xa_be_a64_fold_trunc_imm(v: Val, wty: Val) -> Val {
    if (wty == "i8") {
        let b = (v & 255);
        if (b >= 128) {
            al_wrap((b - 256))
        } else {
            b
        }
    } else if (wty == "i16") {
        let h = (v & 65535);
        if (h >= 32768) {
            al_wrap((h - 65536))
        } else {
            h
        }
    } else if (wty == "i32") {
        let w = (v & 4294967295);
        if (w >= 2147483648) {
            al_wrap((w - 4294967296))
        } else {
            w
        }
    } else if (wty == "b1") {
        (v & 1)
    } else {
        v
    }
}

/// Main per-instruction AArch64 lowering dispatcher for callers without a pre-decoded opcode.
pub fn xa_be_a64_lower_inst(ins: Val, ipos: Val, air_fn: Val, ctx: Val, st: Val) -> Val {
    let opstr = xa_be_a64_op_str(xa_air_inst_op(ins));
    let c0 = (if (opstr.len() > 0) { al_at(opstr, 0) } else { 0 });
    xa_be_a64_lower_inst_op(ins, ipos, air_fn, ctx, st, opstr, c0)
}

/// Select the private pre-RA packed negative product, preserving the scalar operand and NaN order.
// local
fn xa_be_a64_lower_fmls(ins: Val, ctx: Val, st: Val) -> Val {
    let d = head(xa_air_inst_dsts(ins));
    let args = xa_air_inst_args(ins);
    let lm = al_at(ctx, 2);
    let vm = al_at(ctx, 3);
    let fr = al_at(ctx, 4);
    let dst = xa_be_a64_vreg_loc(xa_air_v_dst_name(d), lm, vm, fr);
    xa_be_a64_emit_v_neon_fma(sym("v-fmls"), xa_be_a64_v_arr_of(xa_air_v_dst_type(d)), dst, head(args), nth(1, args), nth(2, args), lm, vm, fr, al_at(ctx, 1), st)
}

/// Dispatch private packed subtraction separately from portable AIR-L operations.
pub fn xa_be_a64_lower_inst_op(ins: Val, ipos: Val, air_fn: Val, ctx: Val, st: Val, opstr: Val, c0: Val) -> Val {
    if (opstr == "v.a64.fmls") {
        xa_be_a64_lower_fmls(ins, ctx, st)
    } else {
        xa_be_a64_lower_inst_portable(ins, ipos, air_fn, ctx, st, opstr, c0)
    }
}

/// Dispatch one portable AIR-L instruction on its pre-decoded opcode and leading byte.
// local
fn xa_be_a64_lower_inst_portable(ins: Val, ipos: Val, air_fn: Val, ctx: Val, st: Val, opstr: Val, c0: Val) -> Val {
    let args = xa_air_inst_args(ins);
    let dsts = xa_air_inst_dsts(ins);
    let fn_lbl_map = al_at(ctx, 0);
    let data_map = al_at(ctx, 1);
    let loc_map = al_at(ctx, 2);
    let vmap = al_at(ctx, 3);
    let fr = al_at(ctx, 4);
    let ra_res = al_at(ctx, 5);
    let blk_lbl_map = al_at(ctx, 6);
    let bmap = al_at(ctx, 7);
    let valtbl = xa_air_fn_valtbl(air_fn);
    let has_d0 = pairp(dsts);
    let d0 = (if al_truthy(&(has_d0)) { head(dsts) } else { None });
    let d0_ty = (if al_truthy(&(has_d0)) { xa_air_v_dst_type(d0) } else { "val" });
    let d0_xloc = if al_truthy(&(has_d0)) {
        xa_be_a64_vreg_loc(xa_air_v_dst_name(d0), loc_map, vmap, fr)
    } else {
        None
    };
    if (c0 == 108) {
        xa_be_a64_lower_inst_op_low(ins, ipos, ctx, st, opstr, args, dsts, data_map, loc_map, vmap, fr, valtbl, d0, d0_ty, d0_xloc)
    } else if (c0 == 99) {
        xa_be_a64_lower_inst_op_c(ins, ctx, st, opstr, args, dsts, valtbl)
    } else if (c0 == 104) {
        if (opstr == "h.const") {
            xa_be_a64_store_const_xloc(d0_xloc, head(args), true, data_map, st)
        } else if (opstr == "h.refine") {
            xa_be_a64_move_op_to_xloc(d0_xloc, head(args), loc_map, vmap, fr, None, data_map, st)
        } else if (opstr == "h.mv.call") {
            xa_be_a64_emit_call_clo_ex(dsts, args, loc_map, vmap, fr, valtbl, data_map, al_at(ctx, 8), st)
        } else if (opstr == "h.clo.new") {
            xa_be_a64_emit_clo_new(d0_xloc, args, fn_lbl_map, loc_map, vmap, fr, data_map, st)
        } else if (opstr == "h.arena.enter") {
            xa_be_a64_emit(vec![sym("bl"), "rt_arena_enter"], st)
        } else if (opstr == "h.arena.exit") {
            xa_be_a64_emit_arena_exit(dsts, args, ipos, ra_res, loc_map, vmap, fr, data_map, st)
        } else if (opstr == "h.catch.enter") {
            xa_be_a64_emit_catch_enter(args, blk_lbl_map, bmap, st)
        } else if (opstr == "h.catch.exit") {
            let __th_1 = st;
            let __th_2 = xa_be_a64_emit(vec![sym("ldr-x"), 16, 28, 208], __th_1);
            let __th_3 = xa_be_a64_emit(vec![sym("ldr-x"), 16, 16, 0], __th_2);
            xa_be_a64_emit(vec![sym("str-x"), 16, 28, 208], __th_3)
        } else {
            panic!("{}", concat("Unsupported AIR-L instruction in xa_be_a64: ", opstr));
        }
    } else if (c0 == 118) {
        if (!(al_truthy(&(xa_be_a64_v_chk_inst(opstr, args, d0_ty, valtbl))))) {
            st
        } else if (opstr == "v.load") {
            let has_ty = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
            let rem = (if al_truthy(&(has_ty)) { tail(args) } else { args });
            xa_be_a64_emit_v_load(d0_xloc, d0_ty, rem, loc_map, vmap, fr, data_map, st)
        } else if (opstr == "v.store") {
            let has_ty = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
            let rem = (if al_truthy(&(has_ty)) { tail(args) } else { args });
            let vty = if al_truthy(&(has_ty)) {
                xa_air_v_op_arg1(head(args))
            } else {
                xa_air_v_op_type(nth(2, rem), valtbl)
            };
            xa_be_a64_emit_v_store(vty, rem, loc_map, vmap, fr, data_map, st)
        } else if ((opstr == "v.add") ||
            (opstr == "v.sub") ||
            (opstr == "v.mul") ||
            (opstr == "v.min") ||
            (opstr == "v.max") ||
            (opstr == "v.cmpeq") ||
            (opstr == "v.cmpgt") ||
            (opstr == "v.or") ||
            (opstr == "v.and") ||
            (opstr == "v.xor") ||
            (opstr == "v.div")) {
            let op_a = nth(0, args);
            let op_b = nth(1, args);
            let vty = xa_air_v_op_type(op_a, valtbl);
            let mn = xa_be_a64_v_neon_mn(opstr, nth(0, xa_be_a64_vec_info(vty)));
            if (!mn.is_none()) {
                xa_be_a64_emit_v_neon_bin(mn, xa_be_a64_v_op_arr(opstr, vty), d0_xloc, op_a, op_b, loc_map, vmap, fr, data_map, st)
            } else if ((opstr == "v.min") || (opstr == "v.max")) {
                xa_be_a64_emit_v_neon_minmax((opstr == "v.min"), vty, d0_xloc, op_a, op_b, loc_map, vmap, fr, data_map, st)
            } else {
                xa_be_a64_emit_v_lane_op(opstr, d0_xloc, vty, op_a, op_b, None, loc_map, vmap, fr, data_map, st)
            }
        } else if (opstr == "v.sqrt") {
            xa_be_a64_emit_v_neon_un(sym("v-fsqrt"), xa_be_a64_v_arr_of(d0_ty), d0_xloc, head(args), loc_map, vmap, fr, data_map, st)
        } else if (opstr == "v.sdot") {
            xa_be_a64_emit_vsdot(d0_xloc, args, valtbl, loc_map, vmap, fr, data_map, st)
        } else if (opstr == "v.f16.widen") {
            xa_be_a64_emit_vf16_widen(d0_xloc, args, loc_map, vmap, fr, data_map, st)
        } else if (opstr == "v.f16.narrow") {
            xa_be_a64_emit_vf16_narrow(d0_xloc, args, loc_map, vmap, fr, data_map, st)
        } else if (opstr == "v.fma") {
            let op_a = nth(0, args);
            let op_b = nth(1, args);
            let op_c = nth(2, args);
            let vty = xa_air_v_op_type(op_a, valtbl);
            let mn = xa_be_a64_v_neon_mn(opstr, nth(0, xa_be_a64_vec_info(vty)));
            if mn.is_none() {
                xa_be_a64_emit_v_lane_op(opstr, d0_xloc, vty, op_a, op_b, op_c, loc_map, vmap, fr, data_map, st)
            } else {
                xa_be_a64_emit_v_neon_fma(mn, xa_be_a64_v_arr_of(vty), d0_xloc, op_a, op_b, op_c, loc_map, vmap, fr, data_map, st)
            }
        } else if (opstr == "v.movemask") {
            let has_ty = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
            let src_op = (if al_truthy(&(has_ty)) { nth(1, args) } else { head(args) });
            xa_be_a64_emit_v_movemask(d0_xloc, src_op, valtbl, loc_map, vmap, fr, data_map, st)
        } else if ((opstr == "v.pack") || (opstr == "v.packh")) {
            let rem = if (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type"))) {
                tail(args)
            } else {
                args
            };
            xa_be_a64_emit_v_pack(d0_xloc, nth(0, rem), nth(1, rem), (opstr == "v.packh"), valtbl, loc_map, vmap, fr, data_map, st)
        } else if (opstr == "v.broadcast") {
            let has_ty = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
            let src_op = (if al_truthy(&(has_ty)) { nth(1, args) } else { head(args) });
            xa_be_a64_emit_v_broadcast(d0_xloc, d0_ty, src_op, loc_map, vmap, fr, data_map, st)
        } else if (opstr == "v.reduce") {
            let r = xa_be_a64_emit_v_neon_reduce(d0_xloc, args, valtbl, loc_map, vmap, fr, data_map, st);
            if r.is_none() {
                xa_be_a64_emit_v_reduce(d0_xloc, args, valtbl, loc_map, vmap, fr, data_map, st)
            } else {
                r
            }
        } else if (opstr == "v.widen") {
            let has_ty = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
            let src_op = (if al_truthy(&(has_ty)) { nth(1, args) } else { head(args) });
            xa_be_a64_emit_v_widen(d0_xloc, d0_ty, src_op, loc_map, vmap, fr, data_map, st)
        } else if (opstr == "v.extract") {
            let has_ty = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
            let rem = (if al_truthy(&(has_ty)) { tail(args) } else { args });
            xa_be_a64_emit_v_extract(d0_xloc, d0_ty, nth(0, rem), xa_air_v_op_arg1(nth(1, rem)), valtbl, loc_map, vmap, fr, data_map, st)
        } else if (opstr == "v.zeroupper") {
            st
        } else {
            panic!("{}", concat("Unsupported AIR-L instruction in xa_be_a64: ", opstr));
        }
    } else {
        panic!("{}", concat("Unsupported AIR-L instruction in xa_be_a64: ", opstr));
    }
}

/// Lower the `l.*` low-level AIR-L opcodes, dispatching on the opcode's third byte (groups chain through `-g2`..`-g6`).
// local
fn xa_be_a64_lower_inst_op_low(ins: Val, ipos: Val, ctx: Val, st: Val, opstr: Val, args: Val, dsts: Val, data_map: Val, loc_map: Val, vmap: Val, fr: Val, valtbl: Val, d0: Val, d0_ty: Val, d0_xloc: Val) -> Val {
    match (if (opstr.len() > 2) { al_at(opstr, 2) } else { 0 }) {
        108 => {
            if (opstr == "l.load") {
                xa_be_a64_emit_load(d0_xloc, args, d0_ty, None, loc_map, vmap, fr, data_map, st)
            } else if ((opstr == "l.load.imm") ||
                (opstr == "l.load.vol") ||
                (opstr == "l.load.acq") ||
                (opstr == "l.load.sc")) {
                xa_be_a64_emit_load(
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
            } else if (opstr == "l.loadx") {
                xa_be_a64_emit_loadx(d0_xloc, args, d0_ty, loc_map, vmap, fr, data_map, st)
            } else if (opstr == "l.lt") {
                xa_be_a64_emit_cmp_b1("lt", d0_xloc, nth(0, args), nth(1, args), loc_map, vmap, fr, data_map, st)
            } else if (opstr == "l.le") {
                xa_be_a64_emit_cmp_b1("le", d0_xloc, nth(0, args), nth(1, args), loc_map, vmap, fr, data_map, st)
            } else {
                panic!("{}", concat("Unsupported AIR-L instruction in xa_be_a64: ", opstr));
            }
        }
        115 => {
            if ((opstr == "l.store") || (opstr == "l.store.vol")) {
                xa_be_a64_emit_store(args, None, loc_map, vmap, fr, data_map, st)
            } else if (opstr == "l.sub") {
                xa_be_a64_emit_alu_gpr(
                    sym("sub-r"),
                    sym("sub"),
                    d0_xloc,
                    nth(0, args),
                    nth(1, args),
                    d0_ty,
                    loc_map,
                    vmap,
                    fr,
                    data_map,
                    st
                )
            } else if ((opstr == "l.store.rel") || (opstr == "l.store.sc")) {
                xa_be_a64_emit_store(args, true, loc_map, vmap, fr, data_map, st)
            } else if (opstr == "l.storex") {
                xa_be_a64_emit_storex(args, valtbl, loc_map, vmap, fr, data_map, st)
            } else if (opstr == "l.store.wb") {
                xa_be_a64_emit_store_wb(args, loc_map, vmap, fr, data_map, st)
            } else if (opstr == "l.shl") {
                xa_be_a64_emit_shift(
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
                xa_be_a64_emit_shift(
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
                xa_be_a64_emit_shift(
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
            } else if ((opstr == "l.sdiv") || (opstr == "l.srem")) {
                xa_be_a64_leaf_tag_div(
                    data_map,
                    d0,
                    nth(0, args),
                    nth(1, args),
                    loc_map,
                    vmap,
                    fr,
                    st,
                    xa_be_a64_emit_divrem(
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
            } else if (opstr == "l.sext") {
                let has_ty = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
                let src_op = (if al_truthy(&(has_ty)) { nth(1, args) } else { head(args) });
                let sty = (xa_air_v_op_type(src_op, valtbl)).to_string();
                let r_d = (if (xa_be_a64_op_gpr_id(d0_xloc) >= 0) { xa_be_a64_op_gpr_id(d0_xloc) } else { 16 });
                let __th_1 = st;
                let __th_2 = xa_be_a64_load_op_gpr(src_op, r_d, loc_map, vmap, fr, None, data_map, __th_1);
                let __th_3 = xa_be_a64_wrap_reg_width(r_d, sty, true, __th_2);
                xa_be_a64_store_gpr(d0_xloc, r_d, __th_3)
            } else if ((opstr == "l.sub.ovf") || (opstr == "l.sub.c")) {
                let d1_xloc = xa_be_a64_vreg_loc(xa_air_v_dst_name(nth(1, dsts)), loc_map, vmap, fr);
                tail(xa_be_a64_emit_alu_ovf_core(
                    (if (opstr == "l.sub.ovf") { sym("sub-ovf") } else { sym("sub-c") }),
                    d0_xloc,
                    d1_xloc,
                    true,
                    nth(0, args),
                    nth(1, args),
                    loc_map,
                    vmap,
                    fr,
                    data_map,
                    st
                ))
            } else if (opstr == "l.select") {
                let op_c = nth(0, args);
                let op_t = nth(1, args);
                let op_f = nth(2, args);
                let dg = xa_be_a64_op_gpr_id(d0_xloc);
                let dx = xa_be_a64_op_fpr_id(d0_xloc);
                let gpr_ok = (!al_truthy(&(xa_be_a64_rep_fp_simd_p(xa_air_ra_norm_rep(d0_ty)))));
                let kt = (if al_truthy(&(gpr_ok)) { xa_be_a64_sel_arm_kind(op_t, loc_map, vmap, fr) } else { None });
                let kf = (if al_truthy(&(gpr_ok)) { xa_be_a64_sel_arm_kind(op_f, loc_map, vmap, fr) } else { None });
                if (op_t == op_f) {
                    xa_be_a64_move_op_to_xloc(d0_xloc, op_t, loc_map, vmap, fr, None, data_map, st)
                } else if (al_truthy(&(gpr_ok)) && (!(al_eq(head(kt), sym("mem")) && al_eq(head(kf), sym("mem"))))) {
                    let cg = if al_eq(xa_air_v_op_tag(op_c), sym("var")) {
                        xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_c), loc_map, vmap, fr))
                    } else {
                        -1
                    };
                    let st1 = if (cg >= 0) {
                        xa_be_a64_emit(vec![sym("cmp-i"), cg, 0], st)
                    } else {
                        {
                            let __th_1 = st;
                            let __th_2 = xa_be_a64_load_op_gpr(op_c, 16, loc_map, vmap, fr, None, data_map, __th_1);
                            xa_be_a64_emit(vec![sym("cmp-i"), 16, 0], __th_2)
                        }
                    };
                    let r_d = (if (dg >= 0) { dg } else { 16 });
                    let st2 = xa_be_a64_emit_select_csel(r_d, "ne", kt, kf, op_t, op_f, loc_map, vmap, fr, data_map, st1);
                    if (dg >= 0) {
                        st2
                    } else {
                        xa_be_a64_store_gpr(d0_xloc, 16, st2)
                    }
                } else if ((dx >= 0) && (d0_ty.to_string() == "f64")) {
                    let cg = if al_eq(xa_air_v_op_tag(op_c), sym("var")) {
                        xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_c), loc_map, vmap, fr))
                    } else {
                        -1
                    };
                    let st1 = if (cg >= 0) {
                        xa_be_a64_emit(vec![sym("cmp-i"), cg, 0], st)
                    } else {
                        {
                            let __th_1 = st;
                            let __th_2 = xa_be_a64_load_op_gpr(op_c, 16, loc_map, vmap, fr, None, data_map, __th_1);
                            xa_be_a64_emit(vec![sym("cmp-i"), 16, 0], __th_2)
                        }
                    };
                    xa_be_a64_emit_select_fcsel(dx, "ne", op_t, op_f, loc_map, vmap, fr, data_map, st1)
                } else {
                    let lf_r = xa_be_a64_new_lbl(".Lself_", st);
                    let lf = head(lf_r);
                    let ldn_r = xa_be_a64_new_lbl(".Lseldn_", tail(lf_r));
                    let ldn = head(ldn_r);
                    let __th_1 = tail(ldn_r);
                    let __th_2 = xa_be_a64_load_op_gpr(op_c, 16, loc_map, vmap, fr, None, data_map, __th_1);
                    let __th_3 = xa_be_a64_emit(vec![sym("cbz"), 16, lf], __th_2);
                    let __th_4 = xa_be_a64_move_op_to_xloc(d0_xloc, op_t, loc_map, vmap, fr, None, data_map, __th_3);
                    let __th_5 = xa_be_a64_emit(vec![sym("b"), ldn], __th_4);
                    let __th_6 = xa_be_a64_emit(vec![sym("lbl"), lf], __th_5);
                    let __th_7 = xa_be_a64_move_op_to_xloc(d0_xloc, op_f, loc_map, vmap, fr, None, data_map, __th_6);
                    xa_be_a64_emit(vec![sym("lbl"), ldn], __th_7)
                }
            } else if (opstr == "l.sym.addr") {
                let lbl = (xa_air_v_op_arg1(nth(0, args))).to_string();
                let dg = xa_be_a64_op_gpr_id(d0_xloc);
                let r_d = (if (dg >= 0) { dg } else { 16 });
                let __th_1 = st;
                let __th_2 = xa_be_a64_emit(vec![sym("adr-lbl"), r_d, lbl], __th_1);
                xa_be_a64_store_gpr(d0_xloc, r_d, __th_2)
            } else if (opstr == "l.sys") {
                let cmod_c = (if (ctx.len() > 13) { al_at(ctx, 13) } else { None });
                let td = (if cmod_c.is_none() { None } else { xa_cmod_target_desc(cmod_c) });
                if ((!td.is_none()) && al_truthy(&(xa_tgt_apple_p(td)))) {
                    panic!("{}", "Apple targets forbid raw Linux l.sys/svc instruction");
                } else {
                    let sys_regs = vec!["x8", "x0", "x1", "x2", "x3", "x4", "x5"];
                    let a0 = head(args);
                    let sys_args = if al_eq(xa_air_v_op_tag(a0), sym("imm-sym")) {
                        {
                            let sname = string_downcase(xa_air_v_op_arg1(a0));
                            let snum = xa_be_a64_sys_num(sname);
                            if snum.is_none() {
                                panic!("{}", concat("Unknown Linux AArch64 syscall name in l.sys: ", sname));
                            } else {
                                cons(vec![sym("imm-i"), snum], tail(args))
                            }
                        }
                    } else {
                        args
                    };
                    let sp = xa_be_a64_mv_reg_pairs_typed(sys_args, sys_regs, None, loc_map, vmap, None, None);
                    let movs = (if head(sp).is_none() { None } else { xa_air_ra_resolve_parcopy(head(sp), "x16") });
                    let __th_1 = if (pairp(movs) && al_eq(head(movs), sym("err"))) {
                        panic!("{}", concat("A64 syscall parcopy error: ", nth(1, movs)))
                    } else {
                        xa_be_a64_emit_parcopy_movs(movs, fr, st)
                    };
                    let __th_2 = xa_be_a64_load_imm_typed_args(tail(sp), loc_map, vmap, fr, data_map, __th_1);
                    let __th_3 = xa_be_a64_emit(vec![sym("svc"), 0], __th_2);
                    xa_be_a64_store_gpr(d0_xloc, 0, __th_3)
                }
            } else if (opstr == "l.spin-hint") {
                xa_be_a64_emit(vec![sym("yield")], st)
            } else {
                panic!("{}", concat("Unsupported AIR-L instruction in xa_be_a64: ", opstr));
            }
        }
        _ => {
            xa_be_a64_lower_inst_op_g2(ins, ipos, ctx, st, opstr, args, dsts, data_map, loc_map, vmap, fr, valtbl, d0, d0_ty, d0_xloc)
        }
    }
}

/// Dispatch group 2 of `xa-be-a64-lower-inst-op-low` covering the `97` through `112` arms, split out to
/// respect the function size cap; unmatched keys fall through to `xa-be-a64-lower-inst-op-g3`.
// local
fn xa_be_a64_lower_inst_op_g2(ins: Val, ipos: Val, ctx: Val, st: Val, opstr: Val, args: Val, dsts: Val, data_map: Val, loc_map: Val, vmap: Val, fr: Val, valtbl: Val, d0: Val, d0_ty: Val, d0_xloc: Val) -> Val {
    match (if (opstr.len() > 2) { al_at(opstr, 2) } else { 0 }) {
        97 => {
            if (opstr == "l.add") {
                xa_be_a64_emit_alu_gpr(
                    sym("add-r"),
                    sym("add"),
                    d0_xloc,
                    nth(0, args),
                    nth(1, args),
                    d0_ty,
                    loc_map,
                    vmap,
                    fr,
                    data_map,
                    st
                )
            } else if (opstr == "l.and") {
                xa_be_a64_emit_alu_gpr(
                    sym("and-r"),
                    sym("and"),
                    d0_xloc,
                    nth(0, args),
                    nth(1, args),
                    d0_ty,
                    loc_map,
                    vmap,
                    fr,
                    data_map,
                    st
                )
            } else if (opstr == "l.alloc") {
                xa_be_a64_emit_alloc(
                    d0_xloc,
                    args,
                    xa_air_inst_attrs(ins),
                    None,
                    valtbl,
                    loc_map,
                    vmap,
                    fr,
                    data_map,
                    xa_be_a64_csp_saves(ctx, ipos),
                    st
                )
            } else if (opstr == "l.alloc.fill") {
                xa_be_a64_emit_alloc(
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
            } else if (opstr == "l.addr") {
                let r_d = (if (xa_be_a64_op_gpr_id(d0_xloc) >= 0) { xa_be_a64_op_gpr_id(d0_xloc) } else { 16 });
                let __th_1 = st;
                let __th_2 = xa_be_a64_load_op_gpr(nth(0, args), r_d, loc_map, vmap, fr, None, data_map, __th_1);
                let __th_3 = xa_be_a64_emit_bitm(sym("and-bm"), sym("and-r"), r_d, r_d, -8, 17, __th_2);
                xa_be_a64_store_gpr(d0_xloc, r_d, __th_3)
            } else if (opstr == "l.alloca") {
                let dname = xa_air_v_dst_name(d0).to_string();
                let aoff = xa_be_a64_fr_alloca_map(fr).get(dname);
                if aoff.is_none() {
                    panic!("{}", concat("Missing A64 alloca frame slot for: ", dname));
                } else {
                    let eff_off = (xa_be_a64_fr_alloca_base(fr) + aoff);
                    let dg = xa_be_a64_op_gpr_id(d0_xloc);
                    let r_d = (if (dg >= 0) { dg } else { 16 });
                    let st1 = xa_be_a64_emit_add_off(r_d, 29, eff_off, 17, st);
                    xa_be_a64_store_gpr(d0_xloc, r_d, st1)
                }
            } else if ((opstr == "l.add.ovf") || (opstr == "l.add.c")) {
                let d1_xloc = xa_be_a64_vreg_loc(xa_air_v_dst_name(nth(1, dsts)), loc_map, vmap, fr);
                tail(xa_be_a64_emit_alu_ovf_core(
                    (if (opstr == "l.add.ovf") { sym("add-ovf") } else { sym("add-c") }),
                    d0_xloc,
                    d1_xloc,
                    true,
                    nth(0, args),
                    nth(1, args),
                    loc_map,
                    vmap,
                    fr,
                    data_map,
                    st
                ))
            } else {
                panic!("{}", concat("Unsupported AIR-L instruction in xa_be_a64: ", opstr));
            }
        }
        101 => {
            if (opstr == "l.eq") {
                xa_be_a64_emit_cmp_b1("eq", d0_xloc, nth(0, args), nth(1, args), loc_map, vmap, fr, data_map, st)
            } else {
                panic!("{}", concat("Unsupported AIR-L instruction in xa_be_a64: ", opstr));
            }
        }
        110 => {
            if (opstr == "l.ne") {
                xa_be_a64_emit_cmp_b1("ne", d0_xloc, nth(0, args), nth(1, args), loc_map, vmap, fr, data_map, st)
            } else if (opstr == "l.not") {
                let r_d = (if (xa_be_a64_op_gpr_id(d0_xloc) >= 0) { xa_be_a64_op_gpr_id(d0_xloc) } else { 16 });
                let __th_1 = st;
                let __th_2 = xa_be_a64_load_op_gpr(head(args), r_d, loc_map, vmap, fr, None, data_map, __th_1);
                let __th_3 = xa_be_a64_emit(vec![sym("mvn-r"), r_d, r_d], __th_2);
                let __th_4 = xa_be_a64_wrap_reg_width(r_d, d0_ty.to_string(), true, __th_3);
                xa_be_a64_store_gpr(d0_xloc, r_d, __th_4)
            } else if (opstr == "l.neg") {
                let r_d = (if (xa_be_a64_op_gpr_id(d0_xloc) >= 0) { xa_be_a64_op_gpr_id(d0_xloc) } else { 16 });
                let __th_1 = st;
                let __th_2 = xa_be_a64_load_op_gpr(head(args), r_d, loc_map, vmap, fr, None, data_map, __th_1);
                let __th_3 = xa_be_a64_emit(vec![sym("neg-r"), r_d, r_d], __th_2);
                let __th_4 = xa_be_a64_wrap_reg_width(r_d, d0_ty.to_string(), true, __th_3);
                xa_be_a64_store_gpr(d0_xloc, r_d, __th_4)
            } else {
                panic!("{}", concat("Unsupported AIR-L instruction in xa_be_a64: ", opstr));
            }
        }
        103 => {
            if (opstr == "l.gt") {
                xa_be_a64_emit_cmp_b1("gt", d0_xloc, nth(0, args), nth(1, args), loc_map, vmap, fr, data_map, st)
            } else if (opstr == "l.ge") {
                xa_be_a64_emit_cmp_b1("ge", d0_xloc, nth(0, args), nth(1, args), loc_map, vmap, fr, data_map, st)
            } else {
                panic!("{}", concat("Unsupported AIR-L instruction in xa_be_a64: ", opstr));
            }
        }
        117 => {
            if (opstr == "l.ult") {
                xa_be_a64_emit_cmp_b1("cc", d0_xloc, nth(0, args), nth(1, args), loc_map, vmap, fr, data_map, st)
            } else if (opstr == "l.ule") {
                xa_be_a64_emit_cmp_b1("ls", d0_xloc, nth(0, args), nth(1, args), loc_map, vmap, fr, data_map, st)
            } else if (opstr == "l.ugt") {
                xa_be_a64_emit_cmp_b1("hi", d0_xloc, nth(0, args), nth(1, args), loc_map, vmap, fr, data_map, st)
            } else if (opstr == "l.uge") {
                xa_be_a64_emit_cmp_b1("cs", d0_xloc, nth(0, args), nth(1, args), loc_map, vmap, fr, data_map, st)
            } else if ((opstr == "l.udiv") || (opstr == "l.urem")) {
                xa_be_a64_leaf_tag_div(
                    data_map,
                    d0,
                    nth(0, args),
                    nth(1, args),
                    loc_map,
                    vmap,
                    fr,
                    st,
                    xa_be_a64_emit_divrem(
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
                let op_a = nth(0, args);
                let op_b = nth(1, args);
                let dg = xa_be_a64_op_gpr_id(d0_xloc);
                let ag = if al_eq(xa_air_v_op_tag(op_a), sym("var")) {
                    xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_a), loc_map, vmap, fr))
                } else {
                    -1
                };
                let bg = if al_eq(xa_air_v_op_tag(op_b), sym("var")) {
                    xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_b), loc_map, vmap, fr))
                } else {
                    -1
                };
                let r_d = (if (dg >= 0) { dg } else { 16 });
                let ra = (if (ag >= 0) { ag } else { 16 });
                let rb = (if (bg >= 0) { bg } else { 17 });
                let st1 = if (ag >= 0) {
                    st
                } else {
                    xa_be_a64_load_op_gpr(op_a, 16, loc_map, vmap, fr, None, data_map, st)
                };
                let st2 = if (bg >= 0) {
                    st1
                } else {
                    xa_be_a64_load_op_gpr(op_b, 17, loc_map, vmap, fr, None, data_map, st1)
                };
                let __th_1 = st2;
                let __th_2 = xa_be_a64_emit(vec![sym("umulh"), r_d, ra, rb], __th_1);
                xa_be_a64_store_gpr(d0_xloc, r_d, __th_2)
            } else {
                panic!("{}", concat("Unsupported AIR-L instruction in xa_be_a64: ", opstr));
            }
        }
        118 => {
            if ((opstr == "l.val.bits") || (opstr == "l.val.from.i64")) {
                xa_be_a64_move_op_to_xloc(d0_xloc, head(args), loc_map, vmap, fr, None, data_map, st)
            } else {
                panic!("{}", concat("Unsupported AIR-L instruction in xa_be_a64: ", opstr));
            }
        }
        112 => {
            if (opstr == "l.ptr.add") {
                xa_be_a64_emit_alu_gpr(
                    sym("add-r"),
                    sym("add"),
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
                xa_be_a64_move_op_to_xloc(d0_xloc, head(args), loc_map, vmap, fr, None, data_map, st)
            } else if (opstr == "l.popcnt") {
                let r_d = (if (xa_be_a64_op_gpr_id(d0_xloc) >= 0) { xa_be_a64_op_gpr_id(d0_xloc) } else { 16 });
                let dty = d0_ty.to_string();
                let s0 = xa_be_a64_load_op_gpr(head(args), 16, loc_map, vmap, fr, None, data_map, st);
                let s1 = (if (dty == "i8") { xa_be_a64_emit(vec![sym("and-bm"), 16, 16, 0, 7], s0) } else { (if (dty == "i16") { xa_be_a64_emit(vec![sym("and-bm"), 16, 16, 0, 15], s0) } else { (if (dty == "i32") { xa_be_a64_emit(vec![sym("and-bm"), 16, 16, 0, 31], s0) } else { s0 }) }) });
                let __th_1 = s1;
                let __th_2 = xa_be_a64_emit(vec![sym("fmov-dx"), 31, 16], __th_1);
                let __th_3 = xa_be_a64_emit(vec![sym("cnt-8b"), 31, 31], __th_2);
                let __th_4 = xa_be_a64_emit(vec![sym("addv-8b"), 31, 31], __th_3);
                let __th_5 = xa_be_a64_emit(vec![sym("fmov-xd"), r_d, 31], __th_4);
                xa_be_a64_store_gpr(d0_xloc, r_d, __th_5)
            } else {
                panic!("{}", concat("Unsupported AIR-L instruction in xa_be_a64: ", opstr));
            }
        }
        _ => {
            xa_be_a64_lower_inst_op_g3(ins, st, opstr, args, dsts, data_map, loc_map, vmap, fr, valtbl, d0_ty, d0_xloc)
        }
    }
}

/// Dispatch group 3 of `xa-be-a64-lower-inst-op-low` covering the `116` through `104` arms, split out to
/// respect the function size cap; unmatched keys fall through to `xa-be-a64-lower-inst-op-g4`.
// local
fn xa_be_a64_lower_inst_op_g3(ins: Val, st: Val, opstr: Val, args: Val, dsts: Val, data_map: Val, loc_map: Val, vmap: Val, fr: Val, valtbl: Val, d0_ty: Val, d0_xloc: Val) -> Val {
    match (if (opstr.len() > 2) { al_at(opstr, 2) } else { 0 }) {
        116 => {
            if (opstr == "l.tag") {
                let tg = xa_air_v_op_arg1(nth(1, args));
                let r_d = (if (xa_be_a64_op_gpr_id(d0_xloc) >= 0) { xa_be_a64_op_gpr_id(d0_xloc) } else { 16 });
                let __th_1 = st;
                let __th_2 = xa_be_a64_load_op_gpr(nth(0, args), r_d, loc_map, vmap, fr, None, data_map, __th_1);
                let __th_3 = xa_be_a64_emit_add_off(r_d, r_d, tg, 17, __th_2);
                xa_be_a64_store_gpr(d0_xloc, r_d, __th_3)
            } else if (opstr == "l.trunc") {
                let has_ty = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
                let src_op = (if al_truthy(&(has_ty)) { nth(1, args) } else { head(args) });
                let wty = d0_ty.to_string();
                if (al_eq(xa_air_v_op_tag(src_op), sym("imm-i")) &&
                    numberp(xa_air_v_op_arg1(src_op)) &&
                    (!f64p(xa_air_v_op_arg1(src_op))) &&
                    al_truthy(&(xa_be_a64_fixnum_fits(xa_air_v_op_arg1(src_op))))) {
                    xa_be_a64_store_const_xloc(
                        d0_xloc,
                        vec![sym("imm-i"), xa_be_a64_fold_trunc_imm(xa_air_v_op_arg1(src_op), wty)],
                        None,
                        data_map,
                        st
                    )
                } else {
                    let r_d = (if (xa_be_a64_op_gpr_id(d0_xloc) >= 0) { xa_be_a64_op_gpr_id(d0_xloc) } else { 16 });
                    let __th_1 = st;
                    let __th_2 = xa_be_a64_load_op_gpr(src_op, r_d, loc_map, vmap, fr, None, data_map, __th_1);
                    let __th_3 = xa_be_a64_wrap_reg_width(r_d, wty, true, __th_2);
                    xa_be_a64_store_gpr(d0_xloc, r_d, __th_3)
                }
            } else if (opstr == "l.tc.load") {
                let has_ty = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
                let rem = (if al_truthy(&(has_ty)) { tail(args) } else { args });
                let sname = xa_air_v_tc_slot_name(head(rem));
                let sinfo = xa_air_tc_slot_info(sname);
                let off = nth(0, sinfo);
                let has_idx = (xa_list_len(rem) >= 2);
                let op_idx = (if al_truthy(&(has_idx)) { nth(1, rem) } else { None });
                let idx_imm = (if al_truthy(&(has_idx)) { al_eq(xa_air_v_op_tag(op_idx), sym("imm-i")) } else { None });
                let eff_off = (if al_truthy(&(idx_imm)) { (off + (8 * xa_air_v_op_arg1(op_idx))) } else { off });
                let mty = (if al_truthy(&(xa_air_v_float_type_p(d0_ty))) { "f64" } else { "i64" });
                if ((!al_truthy(&(has_idx))) || al_truthy(&(idx_imm))) {
                    xa_be_a64_load_from_mem(d0_xloc, mty, 28, eff_off, fr, st)
                } else {
                    let __th_1 = st;
                    let __th_2 = xa_be_a64_load_op_gpr(op_idx, 16, loc_map, vmap, fr, None, data_map, __th_1);
                    let __th_3 = xa_be_a64_emit(vec![sym("add-r-lsl"), 16, 28, 16, 3], __th_2);
                    xa_be_a64_load_from_mem(d0_xloc, mty, 16, off, fr, __th_3)
                }
            } else if (opstr == "l.tc.store") {
                let has_ty = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
                let rem = (if al_truthy(&(has_ty)) { tail(args) } else { args });
                let sname = xa_air_v_tc_slot_name(head(rem));
                let sinfo = xa_air_tc_slot_info(sname);
                let off = nth(0, sinfo);
                let nrem = xa_list_len(rem);
                let mty = (if al_truthy(&(has_ty)) { xa_air_v_op_arg1(head(args)).to_string() } else { "i64" });
                if (nrem == 2) {
                    xa_be_a64_store_to_mem(mty, 28, off, nth(1, rem), None, loc_map, vmap, fr, data_map, st)
                } else {
                    let op_idx = nth(1, rem);
                    let op_v = nth(2, rem);
                    if al_eq(xa_air_v_op_tag(op_idx), sym("imm-i")) {
                        xa_be_a64_store_to_mem(
                            mty,
                            28,
                            (off + (8 * xa_air_v_op_arg1(op_idx))),
                            op_v,
                            None,
                            loc_map,
                            vmap,
                            fr,
                            data_map,
                            st
                        )
                    } else {
                        let __th_1 = st;
                        let __th_2 = xa_be_a64_load_op_gpr(op_idx, 16, loc_map, vmap, fr, None, data_map, __th_1);
                        let __th_3 = xa_be_a64_emit(vec![sym("add-r-lsl"), 16, 28, 16, 3], __th_2);
                        xa_be_a64_store_to_mem(mty, 16, off, op_v, None, loc_map, vmap, fr, data_map, __th_3)
                    }
                }
            } else {
                panic!("{}", concat("Unsupported AIR-L instruction in xa_be_a64: ", opstr));
            }
        }
        105 => {
            if (opstr == "l.i64.to.ptr") {
                xa_be_a64_move_op_to_xloc(d0_xloc, head(args), loc_map, vmap, fr, None, data_map, st)
            } else if (opstr == "l.isa") {
                xa_be_a64_lower_isa(ins, dsts, args, loc_map, vmap, fr, data_map, st)
            } else if (opstr == "l.icache.flush") {
                let ldc_r = xa_be_a64_new_lbl(".La_icdc_", st);
                let ldc = head(ldc_r);
                let ldcd_r = xa_be_a64_new_lbl(".La_icdcd_", tail(ldc_r));
                let ldcd = head(ldcd_r);
                let lic_r = xa_be_a64_new_lbl(".La_icic_", tail(ldcd_r));
                let lic = head(lic_r);
                let licd_r = xa_be_a64_new_lbl(".La_icicd_", tail(lic_r));
                let licd = head(licd_r);
                let ldn_r = xa_be_a64_new_lbl(".La_icdn_", tail(licd_r));
                let ldn = head(ldn_r);
                let __th_1 = tail(ldn_r);
                let __th_2 = xa_be_a64_emit(vec![sym("stp-pre"), 9, 10, 31, -4], __th_1);
                let __th_3 = xa_be_a64_emit(vec![sym("stp-off"), 11, 12, 31, 2], __th_2);
                let __th_4 = xa_be_a64_load_op_gpr(nth(0, args), 16, loc_map, vmap, fr, None, data_map, __th_3);
                let __th_5 = xa_be_a64_load_op_gpr(nth(1, args), 10, loc_map, vmap, fr, None, data_map, __th_4);
                let __th_6 = xa_be_a64_emit(vec![sym("mov-rr"), 9, 16], __th_5);
                let __th_7 = xa_be_a64_emit(vec![sym("cmp-i"), 10, 0], __th_6);
                let __th_8 = xa_be_a64_emit(vec![sym("bcond"), "le", ldn], __th_7);
                let __th_9 = xa_be_a64_emit(vec![sym("add-r"), 10, 9, 10], __th_8);
                let __th_10 = xa_be_a64_emit(vec![sym("mrs-ctr-el0"), 11], __th_9);
                let __th_11 = xa_be_a64_emit(vec![sym("ubfm"), 12, 11, 16, 19], __th_10);
                let __th_12 = xa_be_a64_emit(vec![sym("movz"), 16, 4, 0], __th_11);
                let __th_13 = xa_be_a64_emit(vec![sym("lslv"), 12, 16, 12], __th_12);
                let __th_14 = xa_be_a64_emit(vec![sym("sub-i"), 16, 12, 1], __th_13);
                let __th_15 = xa_be_a64_emit(vec![sym("mvn-r"), 16, 16], __th_14);
                let __th_16 = xa_be_a64_emit(vec![sym("and-r"), 16, 9, 16], __th_15);
                let __th_17 = xa_be_a64_emit(vec![sym("lbl"), ldc], __th_16);
                let __th_18 = xa_be_a64_emit(vec![sym("cmp-r"), 16, 10], __th_17);
                let __th_19 = xa_be_a64_emit(vec![sym("bcond"), "cs", ldcd], __th_18);
                let __th_20 = xa_be_a64_emit(vec![sym("dc-cvau"), 16], __th_19);
                let __th_21 = xa_be_a64_emit(vec![sym("add-r"), 16, 16, 12], __th_20);
                let __th_22 = xa_be_a64_emit(vec![sym("b"), ldc], __th_21);
                let __th_23 = xa_be_a64_emit(vec![sym("lbl"), ldcd], __th_22);
                let __th_24 = xa_be_a64_emit(vec![sym("dsb-ish")], __th_23);
                let __th_25 = xa_be_a64_emit(vec![sym("and-bm"), 12, 11, 0, 3], __th_24);
                let __th_26 = xa_be_a64_emit(vec![sym("movz"), 16, 4, 0], __th_25);
                let __th_27 = xa_be_a64_emit(vec![sym("lslv"), 12, 16, 12], __th_26);
                let __th_28 = xa_be_a64_emit(vec![sym("sub-i"), 16, 12, 1], __th_27);
                let __th_29 = xa_be_a64_emit(vec![sym("mvn-r"), 16, 16], __th_28);
                let __th_30 = xa_be_a64_emit(vec![sym("and-r"), 16, 9, 16], __th_29);
                let __th_31 = xa_be_a64_emit(vec![sym("lbl"), lic], __th_30);
                let __th_32 = xa_be_a64_emit(vec![sym("cmp-r"), 16, 10], __th_31);
                let __th_33 = xa_be_a64_emit(vec![sym("bcond"), "cs", licd], __th_32);
                let __th_34 = xa_be_a64_emit(vec![sym("ic-ivau"), 16], __th_33);
                let __th_35 = xa_be_a64_emit(vec![sym("add-r"), 16, 16, 12], __th_34);
                let __th_36 = xa_be_a64_emit(vec![sym("b"), lic], __th_35);
                let __th_37 = xa_be_a64_emit(vec![sym("lbl"), licd], __th_36);
                let __th_38 = xa_be_a64_emit(vec![sym("dsb-ish")], __th_37);
                let __th_39 = xa_be_a64_emit(vec![sym("isb")], __th_38);
                let __th_40 = xa_be_a64_emit(vec![sym("lbl"), ldn], __th_39);
                let __th_41 = xa_be_a64_emit(vec![sym("ldp-off"), 11, 12, 31, 2], __th_40);
                xa_be_a64_emit(vec![sym("ldp-post"), 9, 10, 31, 4], __th_41)
            } else {
                panic!("{}", concat("Unsupported AIR-L instruction in xa_be_a64: ", opstr));
            }
        }
        104 => {
            if (opstr == "l.hp.get") {
                xa_be_a64_store_gpr(d0_xloc, 27, st)
            } else if (opstr == "l.hp.set") {
                xa_be_a64_load_op_gpr(head(args), 27, loc_map, vmap, fr, None, data_map, st)
            } else if (opstr == "l.hl.get") {
                xa_be_a64_store_gpr(d0_xloc, 26, st)
            } else if (opstr == "l.hl.set") {
                xa_be_a64_load_op_gpr(head(args), 26, loc_map, vmap, fr, None, data_map, st)
            } else {
                panic!("{}", concat("Unsupported AIR-L instruction in xa_be_a64: ", opstr));
            }
        }
        _ => {
            xa_be_a64_lower_inst_op_g4(ins, st, opstr, args, dsts, data_map, loc_map, vmap, fr, valtbl, d0_ty, d0_xloc)
        }
    }
}

/// Dispatch group 4 of `xa-be-a64-lower-inst-op-low` covering the `102` through `122` arms, split out to
/// respect the function size cap; unmatched keys fall through to `xa-be-a64-lower-inst-op-g5`.
// local
fn xa_be_a64_lower_inst_op_g4(ins: Val, st: Val, opstr: Val, args: Val, dsts: Val, data_map: Val, loc_map: Val, vmap: Val, fr: Val, valtbl: Val, d0_ty: Val, d0_xloc: Val) -> Val {
    match (if (opstr.len() > 2) { al_at(opstr, 2) } else { 0 }) {
        102 => {
            if (opstr == "l.fix.word") {
                if al_truthy(&(xa_be_a64_attr_flag_p(xa_air_inst_attrs(ins), "tag0"))) {
                    xa_be_a64_move_op_to_xloc(d0_xloc, head(args), loc_map, vmap, fr, None, data_map, st)
                } else {
                    let r_d = (if (xa_be_a64_op_gpr_id(d0_xloc) >= 0) { xa_be_a64_op_gpr_id(d0_xloc) } else { 16 });
                    let __th_1 = st;
                    let __th_2 = xa_be_a64_load_op_gpr(head(args), r_d, loc_map, vmap, fr, None, data_map, __th_1);
                    let __th_3 = xa_be_a64_emit_bitm(sym("and-bm"), sym("and-r"), r_d, r_d, -8, 17, __th_2);
                    xa_be_a64_store_gpr(d0_xloc, r_d, __th_3)
                }
            } else if (opstr == "l.fp.get") {
                xa_be_a64_store_gpr(d0_xloc, 29, st)
            } else if ((opstr == "l.fadd") || (opstr == "l.fsub") || (opstr == "l.fmul") || (opstr == "l.fdiv")) {
                let f32_p = (d0_ty.to_string() == "f32");
                let fop = (if (opstr == "l.fadd") { sym("fadd-d") } else { (if (opstr == "l.fsub") { sym("fsub-d") } else { (if (opstr == "l.fmul") { sym("fmul-d") } else { sym("fdiv-d") }) }) });
                xa_be_a64_emit_fpr_binop(fop, d0_xloc, nth(0, args), nth(1, args), loc_map, vmap, fr, data_map, st, (if al_truthy(&(f32_p)) { "f32" } else { "f64" }), f32_p)
            } else if (opstr == "l.fsqrt") {
                let f32_p = (d0_ty.to_string() == "f32");
                let ety = (if al_truthy(&(f32_p)) { "f32" } else { "f64" });
                let dx = xa_be_a64_op_fpr_id(d0_xloc);
                let tx = (if (dx >= 0) { dx } else { 30 });
                let s0 = xa_be_a64_load_op_fpr_typed(head(args), ety, tx, loc_map, vmap, fr, data_map, st);
                let s1 = if al_truthy(&(f32_p)) {
                    {
                        let __th_1 = s0;
                        let __th_2 = xa_be_a64_emit(vec![sym("fcvt-ds"), tx, tx], __th_1);
                        let __th_3 = xa_be_a64_emit(vec![sym("fsqrt-d"), tx, tx], __th_2);
                        xa_be_a64_emit(vec![sym("fcvt-sd"), tx, tx], __th_3)
                    }
                } else {
                    xa_be_a64_emit(vec![sym("fsqrt-d"), tx, tx], s0)
                };
                xa_be_a64_store_fpr(d0_xloc, tx, fr, s1)
            } else if ((opstr == "l.ffloor") || (opstr == "l.fceil") || (opstr == "l.ftrunc")) {
                let aop = (if (opstr == "l.ffloor") { sym("frintm-d") } else { (if (opstr == "l.fceil") { sym("frintp-d") } else { sym("frintz-d") }) });
                let dx = xa_be_a64_op_fpr_id(d0_xloc);
                let tx = (if (dx >= 0) { dx } else { 30 });
                let s0 = xa_be_a64_load_op_fpr_typed(head(args), "f64", tx, loc_map, vmap, fr, data_map, st);
                let s1 = xa_be_a64_emit(vec![aop, tx, tx], s0);
                xa_be_a64_store_fpr(d0_xloc, tx, fr, s1)
            } else if (opstr == "l.fma") {
                xa_be_a64_emit_fma(d0_xloc, d0_ty, nth(0, args), nth(1, args), nth(2, args), loc_map, vmap, fr, data_map, st)
            } else if (opstr == "l.fmsub") {
                xa_be_a64_emit_fma_op(true, d0_xloc, d0_ty, nth(0, args), nth(1, args), nth(2, args), loc_map, vmap, fr, data_map, st)
            } else if (opstr == "l.f16.widen") {
                xa_be_a64_emit_f16_widen(d0_xloc, head(args), loc_map, vmap, fr, data_map, st)
            } else if (opstr == "l.f16.narrow") {
                xa_be_a64_emit_f16_narrow(d0_xloc, head(args), loc_map, vmap, fr, data_map, st)
            } else if (opstr == "l.fcmp") {
                xa_be_a64_emit_fcmp(d0_xloc, args, valtbl, loc_map, vmap, fr, data_map, st)
            } else if ((opstr == "l.fmin") || (opstr == "l.fmax")) {
                xa_be_a64_emit_fminmax(opstr, d0_xloc, nth(0, args), nth(1, args), loc_map, vmap, fr, data_map, st)
            } else if (opstr == "l.fence") {
                let io_ord = xa_air_v_io_fence_ord(args, xa_air_inst_attrs(ins));
                if (io_ord == "io-acq") {
                    xa_be_a64_emit(vec![sym("dmb-oshld")], st)
                } else if (io_ord == "io-rel") {
                    xa_be_a64_emit(vec![sym("dmb-osh")], st)
                } else if (io_ord == "io-seq") {
                    xa_be_a64_emit(vec![sym("dsb-sy")], st)
                } else {
                    let ord = {
                        let h = xa_air_v_get_attr(xa_air_inst_attrs(ins), "ord");
                        if h.is_none() {
                            "sc"
                        } else {
                            tail(h).to_string()
                        }
                    };
                    if ((ord == "sc") || (ord == "acqrel")) {
                        xa_be_a64_emit(vec![sym("dmb-ish")], st)
                    } else {
                        st
                    }
                }
            } else {
                panic!("{}", concat("Unsupported AIR-L instruction in xa_be_a64: ", opstr));
            }
        }
        122 => {
            if (opstr == "l.zext") {
                let has_ty = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
                let src_op = (if al_truthy(&(has_ty)) { nth(1, args) } else { head(args) });
                let sty = (xa_air_v_op_type(src_op, valtbl)).to_string();
                let r_d = (if (xa_be_a64_op_gpr_id(d0_xloc) >= 0) { xa_be_a64_op_gpr_id(d0_xloc) } else { 16 });
                let st1 = xa_be_a64_load_op_gpr(src_op, r_d, loc_map, vmap, fr, None, data_map, st);
                let __th_1 = (if (!(sty == "b1")) { xa_be_a64_wrap_reg_width(r_d, sty, None, st1) } else { (if al_truthy(&(xa_air_opt_l_cmp_result_p(src_op, valtbl))) { st1 } else { xa_be_a64_emit(vec![sym("and-bm"), r_d, r_d, 0, 0], st1) }) });
                let __th_2 = xa_be_a64_wrap_reg_width(r_d, d0_ty.to_string(), true, __th_1);
                xa_be_a64_store_gpr(d0_xloc, r_d, __th_2)
            } else {
                panic!("{}", concat("Unsupported AIR-L instruction in xa_be_a64: ", opstr));
            }
        }
        _ => {
            xa_be_a64_lower_inst_op_g5(st, opstr, args, dsts, data_map, loc_map, vmap, fr, valtbl, d0_ty, d0_xloc)
        }
    }
}

/// Dispatch group 5 of `xa-be-a64-lower-inst-op-low` covering the `109` through `120` arms, split out to
/// respect the function size cap; unmatched keys fall through to `xa-be-a64-lower-inst-op-g6`.
// local
fn xa_be_a64_lower_inst_op_g5(st: Val, opstr: Val, args: Val, dsts: Val, data_map: Val, loc_map: Val, vmap: Val, fr: Val, valtbl: Val, d0_ty: Val, d0_xloc: Val) -> Val {
    match (if (opstr.len() > 2) { al_at(opstr, 2) } else { 0 }) {
        109 => {
            if (opstr == "l.mul") {
                xa_be_a64_emit_alu_gpr(
                    sym("mul"),
                    sym("mul"),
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
                let d1_xloc = xa_be_a64_vreg_loc(xa_air_v_dst_name(nth(1, dsts)), loc_map, vmap, fr);
                tail(xa_be_a64_emit_alu_ovf_core(
                    sym("mul-ovf"),
                    d0_xloc,
                    d1_xloc,
                    true,
                    nth(0, args),
                    nth(1, args),
                    loc_map,
                    vmap,
                    fr,
                    data_map,
                    st
                ))
            } else if (opstr == "l.mulh") {
                let op_a = nth(0, args);
                let op_b = nth(1, args);
                let dg = xa_be_a64_op_gpr_id(d0_xloc);
                let ag = if al_eq(xa_air_v_op_tag(op_a), sym("var")) {
                    xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_a), loc_map, vmap, fr))
                } else {
                    -1
                };
                let bg = if al_eq(xa_air_v_op_tag(op_b), sym("var")) {
                    xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(op_b), loc_map, vmap, fr))
                } else {
                    -1
                };
                let r_d = (if (dg >= 0) { dg } else { 16 });
                let ra = (if (ag >= 0) { ag } else { 16 });
                let rb = (if (bg >= 0) { bg } else { 17 });
                let st1 = if (ag >= 0) {
                    st
                } else {
                    xa_be_a64_load_op_gpr(op_a, 16, loc_map, vmap, fr, None, data_map, st)
                };
                let st2 = if (bg >= 0) {
                    st1
                } else {
                    xa_be_a64_load_op_gpr(op_b, 17, loc_map, vmap, fr, None, data_map, st1)
                };
                let __th_1 = st2;
                let __th_2 = xa_be_a64_emit(vec![sym("smulh"), r_d, ra, rb], __th_1);
                xa_be_a64_store_gpr(d0_xloc, r_d, __th_2)
            } else if (opstr == "l.memcpy") {
                let op_len = nth(2, args);
                let imm_p = (
                    al_eq(xa_air_v_op_tag(op_len), sym("imm-i")) &&
                    (numberp(xa_air_v_op_arg1(op_len)) && (!f64p(xa_air_v_op_arg1(op_len))))
                );
                let imm_n = (if al_truthy(&(imm_p)) { xa_air_v_op_arg1(op_len) } else { -1 });
                if (al_truthy(&(imm_p)) && (imm_n <= 0)) {
                    st
                } else if (al_truthy(&(imm_p)) && (imm_n <= 64)) {
                    let __th_1 = st;
                    let __th_2 = xa_be_a64_emit_fixed_args_setup(
                        vec![nth(0, args), nth(1, args)],
                        None,
                        valtbl,
                        loc_map,
                        vmap,
                        fr,
                        data_map,
                        __th_1
                    );
                    xa_be_a64_emit_memcpy_unroll(0, imm_n, __th_2)
                } else {
                    let l8_r = xa_be_a64_new_lbl(".Lmcp8_", st);
                    let l8 = head(l8_r);
                    let lt_r = xa_be_a64_new_lbl(".Lmcpt_", tail(l8_r));
                    let lt = head(lt_r);
                    let ltl_r = xa_be_a64_new_lbl(".Lmcptl_", tail(lt_r));
                    let ltl = head(ltl_r);
                    let ldn_r = xa_be_a64_new_lbl(".Lmcdn_", tail(ltl_r));
                    let ldn = head(ldn_r);
                    let __th_1 = tail(ldn_r);
                    let __th_2 = xa_be_a64_emit_fixed_args_setup(args, None, valtbl, loc_map, vmap, fr, data_map, __th_1);
                    let __th_3 = xa_be_a64_emit(vec![sym("cmp-i"), 2, 0], __th_2);
                    let __th_4 = xa_be_a64_emit(vec![sym("bcond"), "le", ldn], __th_3);
                    let __th_5 = xa_be_a64_emit(vec![sym("cmp-i"), 2, 8], __th_4);
                    let __th_6 = xa_be_a64_emit(vec![sym("bcond"), "lo", lt], __th_5);
                    let __th_7 = xa_be_a64_emit(vec![sym("lbl"), l8], __th_6);
                    let __th_8 = xa_be_a64_emit(vec![sym("ldr-x"), 16, 1, 0], __th_7);
                    let __th_9 = xa_be_a64_emit(vec![sym("str-x"), 16, 0, 0], __th_8);
                    let __th_10 = xa_be_a64_emit(vec![sym("add-i"), 1, 1, 8], __th_9);
                    let __th_11 = xa_be_a64_emit(vec![sym("add-i"), 0, 0, 8], __th_10);
                    let __th_12 = xa_be_a64_emit(vec![sym("sub-i"), 2, 2, 8], __th_11);
                    let __th_13 = xa_be_a64_emit(vec![sym("cmp-i"), 2, 8], __th_12);
                    let __th_14 = xa_be_a64_emit(vec![sym("bcond"), "cs", l8], __th_13);
                    let __th_15 = xa_be_a64_emit(vec![sym("lbl"), lt], __th_14);
                    let __th_16 = xa_be_a64_emit(vec![sym("cbz"), 2, ldn], __th_15);
                    let __th_17 = xa_be_a64_emit(vec![sym("lbl"), ltl], __th_16);
                    let __th_18 = xa_be_a64_emit(vec![sym("ldr-b"), 16, 1, 0], __th_17);
                    let __th_19 = xa_be_a64_emit(vec![sym("str-b"), 16, 0, 0], __th_18);
                    let __th_20 = xa_be_a64_emit(vec![sym("add-i"), 1, 1, 1], __th_19);
                    let __th_21 = xa_be_a64_emit(vec![sym("add-i"), 0, 0, 1], __th_20);
                    let __th_22 = xa_be_a64_emit(vec![sym("subs-i"), 2, 2, 1], __th_21);
                    let __th_23 = xa_be_a64_emit(vec![sym("bcond"), "ne", ltl], __th_22);
                    xa_be_a64_emit(vec![sym("lbl"), ldn], __th_23)
                }
            } else if (opstr == "l.memset") {
                let l8_r = xa_be_a64_new_lbl(".Lmset8_", st);
                let l8 = head(l8_r);
                let lt_r = xa_be_a64_new_lbl(".Lmsett_", tail(l8_r));
                let lt = head(lt_r);
                let ltl_r = xa_be_a64_new_lbl(".Lmsettl_", tail(lt_r));
                let ltl = head(ltl_r);
                let ldn_r = xa_be_a64_new_lbl(".Lmsdn_", tail(ltl_r));
                let ldn = head(ldn_r);
                let __th_1 = tail(ldn_r);
                let __th_2 = xa_be_a64_emit_fixed_args_setup(args, None, valtbl, loc_map, vmap, fr, data_map, __th_1);
                let __th_3 = xa_be_a64_emit(vec![sym("cmp-i"), 2, 0], __th_2);
                let __th_4 = xa_be_a64_emit(vec![sym("bcond"), "le", ldn], __th_3);
                let __th_5 = xa_be_a64_emit(vec![sym("cmp-i"), 2, 8], __th_4);
                let __th_6 = xa_be_a64_emit(vec![sym("bcond"), "lo", lt], __th_5);
                let __th_7 = xa_be_a64_emit(vec![sym("and-bm"), 1, 1, 0, 7], __th_6);
                let __th_8 = xa_be_a64_emit_imm64(16, 72340172838076673, __th_7);
                let __th_9 = xa_be_a64_emit(vec![sym("mul"), 3, 1, 16], __th_8);
                let __th_10 = xa_be_a64_emit(vec![sym("lbl"), l8], __th_9);
                let __th_11 = xa_be_a64_emit(vec![sym("str-x"), 3, 0, 0], __th_10);
                let __th_12 = xa_be_a64_emit(vec![sym("add-i"), 0, 0, 8], __th_11);
                let __th_13 = xa_be_a64_emit(vec![sym("sub-i"), 2, 2, 8], __th_12);
                let __th_14 = xa_be_a64_emit(vec![sym("cmp-i"), 2, 8], __th_13);
                let __th_15 = xa_be_a64_emit(vec![sym("bcond"), "cs", l8], __th_14);
                let __th_16 = xa_be_a64_emit(vec![sym("lbl"), lt], __th_15);
                let __th_17 = xa_be_a64_emit(vec![sym("cbz"), 2, ldn], __th_16);
                let __th_18 = xa_be_a64_emit(vec![sym("lbl"), ltl], __th_17);
                let __th_19 = xa_be_a64_emit(vec![sym("str-b"), 1, 0, 0], __th_18);
                let __th_20 = xa_be_a64_emit(vec![sym("add-i"), 0, 0, 1], __th_19);
                let __th_21 = xa_be_a64_emit(vec![sym("subs-i"), 2, 2, 1], __th_20);
                let __th_22 = xa_be_a64_emit(vec![sym("bcond"), "ne", ltl], __th_21);
                xa_be_a64_emit(vec![sym("lbl"), ldn], __th_22)
            } else {
                panic!("{}", concat("Unsupported AIR-L instruction in xa_be_a64: ", opstr));
            }
        }
        111 => {
            if (opstr == "l.or") {
                xa_be_a64_emit_alu_gpr(
                    sym("orr-r"),
                    sym("or"),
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
                panic!("{}", concat("Unsupported AIR-L instruction in xa_be_a64: ", opstr));
            }
        }
        120 => {
            if (opstr == "l.xor") {
                xa_be_a64_emit_alu_gpr(
                    sym("eor-r"),
                    sym("xor"),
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
                xa_be_a64_emit_atomic((if (opstr == "l.xadd") { "xadd" } else { "xchg" }), mty, dsts, rem, loc_map, vmap, fr, data_map, st)
            } else {
                panic!("{}", concat("Unsupported AIR-L instruction in xa_be_a64: ", opstr));
            }
        }
        _ => {
            xa_be_a64_lower_inst_op_g6(st, opstr, args, dsts, data_map, loc_map, vmap, fr, d0_ty, d0_xloc)
        }
    }
}

/// Dispatch group 6 of `xa-be-a64-lower-inst-op-low` covering the `99` through `114` arms, split out to
/// respect the function size cap; it also holds the original fallback.
// local
fn xa_be_a64_lower_inst_op_g6(st: Val, opstr: Val, args: Val, dsts: Val, data_map: Val, loc_map: Val, vmap: Val, fr: Val, d0_ty: Val, d0_xloc: Val) -> Val {
    match (if (opstr.len() > 2) { al_at(opstr, 2) } else { 0 }) {
        99 => {
            if (opstr == "l.clo.self") {
                st
            } else if (opstr == "l.cvt.i64.f64") {
                let dg = xa_be_a64_op_gpr_id(d0_xloc);
                let r_d = (if (dg >= 0) { dg } else { 17 });
                let sx = xa_be_a64_op_fpr_reg(head(args), loc_map, vmap, fr);
                let rs = (if (sx >= 0) { sx } else { 30 });
                let __th_1 = if (sx >= 0) {
                    st
                } else {
                    xa_be_a64_load_op_fpr(head(args), 30, loc_map, vmap, fr, data_map, st)
                };
                let __th_2 = xa_be_a64_emit(vec![sym("fcvtzs-xd"), r_d, rs], __th_1);
                let __th_3 = xa_be_a64_emit(vec![sym("movz"), 16, 32768, 3], __th_2);
                let __th_4 = xa_be_a64_emit(vec![sym("adds-i"), 31, r_d, 1], __th_3);
                let __th_5 = xa_be_a64_emit(vec![sym("csel"), r_d, 16, r_d, "vs"], __th_4);
                let __th_6 = xa_be_a64_emit(vec![sym("fcmp-d"), rs, rs], __th_5);
                let __th_7 = xa_be_a64_emit(vec![sym("csel"), r_d, 16, r_d, "vs"], __th_6);
                xa_be_a64_store_gpr(d0_xloc, r_d, __th_7)
            } else if (opstr == "l.cvt.f64.i64") {
                let dx = xa_be_a64_op_fpr_id(d0_xloc);
                let tx = (if (dx >= 0) { dx } else { 30 });
                let ag = xa_be_a64_op_gpr_reg(head(args), loc_map, vmap, fr);
                let ra = (if (ag >= 0) { ag } else { 16 });
                let __th_1 = if (ag >= 0) {
                    st
                } else {
                    xa_be_a64_load_op_gpr(head(args), 16, loc_map, vmap, fr, None, data_map, st)
                };
                let __th_2 = xa_be_a64_emit(vec![sym("scvtf-dx"), tx, ra], __th_1);
                xa_be_a64_store_fpr(d0_xloc, tx, fr, __th_2)
            } else if (opstr == "l.cvt.f32.f64") {
                xa_be_a64_emit_fcvt(sym("fcvt-sd"), "f64", d0_xloc, head(args), loc_map, vmap, fr, data_map, st)
            } else if (opstr == "l.cvt.f64.f32") {
                xa_be_a64_emit_fcvt(sym("fcvt-ds"), "f32", d0_xloc, head(args), loc_map, vmap, fr, data_map, st)
            } else if (opstr == "l.ctz") {
                let a0 = head(args);
                let r_d = (if (xa_be_a64_op_gpr_id(d0_xloc) >= 0) { xa_be_a64_op_gpr_id(d0_xloc) } else { 16 });
                let ag = if al_eq(xa_air_v_op_tag(a0), sym("var")) {
                    xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(a0), loc_map, vmap, fr))
                } else {
                    -1
                };
                if (ag >= 0) {
                    let __th_1 = st;
                    let __th_2 = xa_be_a64_emit(vec![sym("rbit"), r_d, ag], __th_1);
                    let __th_3 = xa_be_a64_emit(vec![sym("clz"), r_d, r_d], __th_2);
                    xa_be_a64_store_gpr(d0_xloc, r_d, __th_3)
                } else {
                    let __th_1 = st;
                    let __th_2 = xa_be_a64_load_op_gpr(a0, r_d, loc_map, vmap, fr, None, data_map, __th_1);
                    let __th_3 = xa_be_a64_emit(vec![sym("rbit"), r_d, r_d], __th_2);
                    let __th_4 = xa_be_a64_emit(vec![sym("clz"), r_d, r_d], __th_3);
                    xa_be_a64_store_gpr(d0_xloc, r_d, __th_4)
                }
            } else if (opstr == "l.clz") {
                let a0 = head(args);
                let r_d = (if (xa_be_a64_op_gpr_id(d0_xloc) >= 0) { xa_be_a64_op_gpr_id(d0_xloc) } else { 16 });
                let ag = if al_eq(xa_air_v_op_tag(a0), sym("var")) {
                    xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(a0), loc_map, vmap, fr))
                } else {
                    -1
                };
                if (ag >= 0) {
                    let __th_1 = st;
                    let __th_2 = xa_be_a64_emit(vec![sym("clz"), r_d, ag], __th_1);
                    xa_be_a64_store_gpr(d0_xloc, r_d, __th_2)
                } else {
                    let __th_1 = st;
                    let __th_2 = xa_be_a64_load_op_gpr(a0, r_d, loc_map, vmap, fr, None, data_map, __th_1);
                    let __th_3 = xa_be_a64_emit(vec![sym("clz"), r_d, r_d], __th_2);
                    xa_be_a64_store_gpr(d0_xloc, r_d, __th_3)
                }
            } else if (opstr == "l.cycles") {
                let r_d = (if (xa_be_a64_op_gpr_id(d0_xloc) >= 0) { xa_be_a64_op_gpr_id(d0_xloc) } else { 16 });
                let __th_1 = st;
                let __th_2 = xa_be_a64_emit(vec![sym("mrs-cntvct"), r_d], __th_1);
                xa_be_a64_store_gpr(d0_xloc, r_d, __th_2)
            } else if (opstr == "l.cpu.has") {
                let a0 = (if pairp(args) { head(args) } else { None });
                let raw = if ((!a0.is_none()) && stringp(xa_air_v_op_arg1(a0))) {
                    string_downcase(xa_air_v_op_arg1(a0))
                } else {
                    ""
                };
                let v = (if ((raw == "asimd") || (raw == "neon") || (raw == "fp")) { 1 } else { 0 });
                xa_be_a64_store_const_xloc(d0_xloc, vec![sym("imm-i"), v], None, None, st)
            } else if (opstr == "l.cas") {
                let has_ty = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
                let mty = if al_truthy(&(has_ty)) {
                    xa_air_v_op_arg1(head(args)).to_string()
                } else {
                    d0_ty.to_string()
                };
                let rem = (if al_truthy(&(has_ty)) { tail(args) } else { args });
                xa_be_a64_emit_atomic("cas", mty, dsts, rem, loc_map, vmap, fr, data_map, st)
            } else {
                panic!("{}", concat("Unsupported AIR-L instruction in xa_be_a64: ", opstr));
            }
        }
        98 => {
            if (opstr == "l.bitcast") {
                let has_ty = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
                let src_op = (if al_truthy(&(has_ty)) { nth(1, args) } else { head(args) });
                let dty = d0_ty.to_string();
                if ((dty == "f32") && al_eq(xa_air_v_op_tag(src_op), sym("imm-f"))) {
                    let dx = xa_be_a64_op_fpr_id(d0_xloc);
                    let tx = (if (dx >= 0) { dx } else { 30 });
                    let __th_1 = st;
                    let __th_2 = xa_be_a64_load_op_fpr_typed(src_op, "f32", tx, loc_map, vmap, fr, data_map, __th_1);
                    xa_be_a64_store_fpr(d0_xloc, tx, fr, __th_2)
                } else if ((dty == "f64") && al_truthy(&(xa_be_a64_f64_imm_to_fpr_p(d0_xloc, src_op)))) {
                    xa_be_a64_emit_f64_imm_to_fpr(d0_xloc, src_op, st)
                } else if (dty == "i32") {
                    let s1 = xa_be_a64_move_op_to_xloc(d0_xloc, src_op, loc_map, vmap, fr, None, data_map, st);
                    let dg = xa_be_a64_op_gpr_id(d0_xloc);
                    if (dg >= 0) {
                        xa_be_a64_wrap_reg_width(dg, "i32", true, s1)
                    } else {
                        let __th_1 = s1;
                        let __th_2 = xa_be_a64_load_gpr(d0_xloc, 16, __th_1);
                        let __th_3 = xa_be_a64_wrap_reg_width(16, "i32", true, __th_2);
                        xa_be_a64_store_gpr(d0_xloc, 16, __th_3)
                    }
                } else {
                    xa_be_a64_move_op_to_xloc(d0_xloc, src_op, loc_map, vmap, fr, None, data_map, st)
                }
            } else if (opstr == "l.bswap") {
                let r_d = (if (xa_be_a64_op_gpr_id(d0_xloc) >= 0) { xa_be_a64_op_gpr_id(d0_xloc) } else { 16 });
                let dty = d0_ty.to_string();
                let s0 = xa_be_a64_load_op_gpr(head(args), r_d, loc_map, vmap, fr, None, data_map, st);
                let s1 = (if (dty == "i8") { xa_be_a64_wrap_reg_width(r_d, "i8", true, s0) } else { (if (dty == "i16") { {
                    let __th_1 = s0;
                    let __th_2 = xa_be_a64_emit(vec![sym("rev"), r_d, r_d], __th_1);
                    let __th_3 = xa_be_a64_emit(vec![sym("ubfm"), r_d, r_d, 48, 63], __th_2);
                    xa_be_a64_wrap_reg_width(r_d, "i16", true, __th_3)
                } } else { (if (dty == "i32") { {
                    let __th_1 = s0;
                    let __th_2 = xa_be_a64_emit(vec![sym("rev32"), r_d, r_d], __th_1);
                    xa_be_a64_wrap_reg_width(r_d, "i32", true, __th_2)
                } } else { xa_be_a64_emit(vec![sym("rev"), r_d, r_d], s0) }) }) });
                xa_be_a64_store_gpr(d0_xloc, r_d, s1)
            } else {
                panic!("{}", concat("Unsupported AIR-L instruction in xa_be_a64: ", opstr));
            }
        }
        114 => {
            if (opstr == "l.rotr32") {
                let dg = xa_be_a64_op_gpr_id(d0_xloc);
                let r_d = (if (dg >= 0) { dg } else { 16 });
                let wrap_ty = (if (d0_ty.to_string() == "i32") { "i32" } else { "i64" });
                if al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) {
                    let __th_1 = st;
                    let __th_2 = xa_be_a64_load_op_gpr(nth(0, args), r_d, loc_map, vmap, fr, None, data_map, __th_1);
                    let __th_3 = xa_be_a64_emit(vec![sym("ror-i32"), r_d, r_d, al_mod(xa_air_v_op_arg1(nth(1, args)), 32)], __th_2);
                    let __th_4 = xa_be_a64_wrap_reg_width(r_d, wrap_ty, true, __th_3);
                    xa_be_a64_store_gpr(d0_xloc, r_d, __th_4)
                } else {
                    let ag = if al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) {
                        xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(nth(0, args)), loc_map, vmap, fr))
                    } else {
                        -1
                    };
                    let bg = if al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) {
                        xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(nth(1, args)), loc_map, vmap, fr))
                    } else {
                        -1
                    };
                    let ra = (if (ag >= 0) { ag } else { 16 });
                    let rb = (if (bg >= 0) { bg } else { 17 });
                    let s0 = if (ag < 0) {
                        xa_be_a64_load_op_gpr(nth(0, args), ra, loc_map, vmap, fr, None, data_map, st)
                    } else {
                        st
                    };
                    let s1 = if (bg < 0) {
                        xa_be_a64_load_op_gpr(nth(1, args), rb, loc_map, vmap, fr, None, data_map, s0)
                    } else {
                        s0
                    };
                    let __th_1 = s1;
                    let __th_2 = xa_be_a64_emit(vec![sym("rorv32"), r_d, ra, rb], __th_1);
                    let __th_3 = xa_be_a64_wrap_reg_width(r_d, wrap_ty, true, __th_2);
                    xa_be_a64_store_gpr(d0_xloc, r_d, __th_3)
                }
            } else {
                panic!("{}", concat("Unsupported AIR-L instruction in xa_be_a64: ", opstr));
            }
        }
        _ => {
            panic!("{}", concat("Unsupported AIR-L instruction in xa_be_a64: ", opstr));
        }
    }
}

/// Return exact shift count `k` in `1..62` when integer `c` equals `2^k`, else `-1`.
pub fn xa_be_a64_imm_pow2_k62(c: Val) -> i64 {
    if ((!numberp(c)) || f64p(c) || (c < 2)) {
        -1
    } else if (c <= 576460752303423488) {
        xa_be_a64_imm_pow2_k(c)
    } else if (c == 1152921504606846976) {
        60
    } else if (c == 2305843009213693952) {
        61
    } else if (c == 4611686018427387904) {
        62
    } else {
        -1
    }
}

/// Materialize optional overflow flag `d-flag` from NZCV condition `cc` and return `(cc . st)`.
// local
fn xa_be_a64_mul_ovf_finish(cc: Val, d_flag: Val, mat_flag_p: Val, fg: Val, st: Val) -> Val {
    if (!al_truthy(&(mat_flag_p))) {
        cons(cc, st)
    } else {
        let r_flg = (if (fg >= 0) { fg } else { 16 });
        cons(
            cc,
            {
                let __th_1 = st;
                let __th_2 = xa_be_a64_emit(vec![sym("cset"), r_flg, cc], __th_1);
                xa_be_a64_store_gpr(d_flag, r_flg, __th_2)
            }
        )
    }
}

/// Emit zero-flag / constant-zero overflow result for `l.mul.ovf` by `0` or `1` without touching `smulh`/`x11`.
/// Returns `("never" . st)` when `mat-flag-p` is nil so fused `br` jumps/falls through directly to the non-overflow block.
// local
fn xa_be_a64_mul_ovf_noovf(d_flag: Val, mat_flag_p: Val, fg: Val, st: Val) -> Val {
    if (!al_truthy(&(mat_flag_p))) {
        cons("never", st)
    } else {
        let r_flg = (if (fg >= 0) { fg } else { 16 });
        cons(
            "ne",
            {
                let __th_1 = st;
                let __th_2 = xa_be_a64_emit(vec![sym("movz"), r_flg, 0, 0], __th_1);
                xa_be_a64_store_gpr(d_flag, r_flg, __th_2)
            }
        )
    }
}

/// Strength-reduce `l.mul.ovf` by `0`, `1`, `-1` (`negs` + `vs`), or `2^k` (`ubfm` + `cmp-r-asr`), or return nil.
// local
fn xa_be_a64_emit_mul_ovf_imm(d_res: Val, d_flag: Val, mat_flag_p: Val, dg: Val, fg: Val, lhs: Val, ag: Val, c: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    if (c == 0) {
        let r_res = (if (dg >= 0) { dg } else { 16 });
        let s1 = xa_be_a64_emit(vec![sym("movz"), r_res, 0, 0], st);
        let s2 = (if (dg < 0) { xa_be_a64_store_gpr(d_res, r_res, s1) } else { s1 });
        xa_be_a64_mul_ovf_noovf(d_flag, mat_flag_p, fg, s2)
    } else if (c == 1) {
        let s1 = if head(d_res).is_none() {
            st
        } else {
            xa_be_a64_move_op_to_xloc(d_res, lhs, loc_map, vmap, fr, None, data_map, st)
        };
        xa_be_a64_mul_ovf_noovf(d_flag, mat_flag_p, fg, s1)
    } else if (c == -1) {
        let ra = (if (ag >= 0) { ag } else { 16 });
        let r_res = (if (dg >= 0) { dg } else { 16 });
        let s0 = if (ag >= 0) {
            st
        } else {
            xa_be_a64_load_op_gpr(lhs, 16, loc_map, vmap, fr, None, data_map, st)
        };
        let s1 = xa_be_a64_emit(vec![sym("subs-r"), r_res, 31, ra], s0);
        let s2 = (if (dg < 0) { xa_be_a64_store_gpr(d_res, r_res, s1) } else { s1 });
        xa_be_a64_mul_ovf_finish("vs", d_flag, mat_flag_p, fg, s2)
    } else {
        let k = xa_be_a64_imm_pow2_k62(c);
        if (k <= 0) {
            None
        } else if ((ag >= 0) && (dg >= 0) && (!(dg == ag))) {
            xa_be_a64_mul_ovf_finish("ne", d_flag, mat_flag_p, fg, {
                let __th_1 = st;
                let __th_2 = xa_be_a64_emit(vec![sym("ubfm"), dg, ag, al_wrap((64 - k)), al_wrap((63 - k))], __th_1);
                xa_be_a64_emit(vec![sym("cmp-r-asr"), ag, dg, k], __th_2)
            })
        } else {
            let ra = (if (ag >= 0) { ag } else { 17 });
            let s0 = if (ag >= 0) {
                st
            } else {
                xa_be_a64_load_op_gpr(lhs, 17, loc_map, vmap, fr, None, data_map, st)
            };
            let s1 = {
                let __th_1 = s0;
                let __th_2 = xa_be_a64_emit(vec![sym("ubfm"), 16, ra, al_wrap((64 - k)), al_wrap((63 - k))], __th_1);
                let __th_3 = xa_be_a64_emit(vec![sym("cmp-r-asr"), ra, 16, k], __th_2);
                xa_be_a64_store_gpr(d_res, 16, __th_3)
            };
            xa_be_a64_mul_ovf_finish("ne", d_flag, mat_flag_p, fg, s1)
        }
    }
}

/// Lower `l.mul.ovf` using power-of-2/`±1`/`0` strength reduction and zero-spill `x17`/`x16` scratch when any operand is in a GPR.
pub fn xa_be_a64_emit_mul_ovf_core(d_res: Val, d_flag: Val, mat_flag_p: Val, dg: Val, fg: Val, lhs: Val, rhs: Val, ag: Val, bg: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let r_imm_p = al_eq(xa_air_v_op_tag(rhs), sym("imm-i"));
    let imm_res = if al_truthy(&(r_imm_p)) {
        xa_be_a64_emit_mul_ovf_imm(d_res, d_flag, mat_flag_p, dg, fg, lhs, ag, xa_air_v_op_arg1(rhs), loc_map, vmap, fr, data_map, st)
    } else {
        None
    };
    if (!imm_res.is_none()) {
        imm_res
    } else {
        let r_res = (if (dg >= 0) { dg } else { 17 });
        let s_core = (if ((ag >= 0) && (bg >= 0)) { {
            let __th_1 = st;
            let __th_2 = xa_be_a64_emit(vec![sym("smulh"), 16, ag, bg], __th_1);
            let __th_3 = xa_be_a64_emit(vec![sym("mul"), r_res, ag, bg], __th_2);
            xa_be_a64_emit(vec![sym("cmp-r-asr63"), 16, r_res], __th_3)
        } } else { (if (ag >= 0) { {
            let __th_1 = st;
            let __th_2 = xa_be_a64_load_op_gpr(rhs, 17, loc_map, vmap, fr, None, data_map, __th_1);
            let __th_3 = xa_be_a64_emit(vec![sym("smulh"), 16, ag, 17], __th_2);
            let __th_4 = xa_be_a64_emit(vec![sym("mul"), r_res, ag, 17], __th_3);
            xa_be_a64_emit(vec![sym("cmp-r-asr63"), 16, r_res], __th_4)
        } } else { (if (bg >= 0) { {
            let __th_1 = st;
            let __th_2 = xa_be_a64_load_op_gpr(lhs, 17, loc_map, vmap, fr, None, data_map, __th_1);
            let __th_3 = xa_be_a64_emit(vec![sym("smulh"), 16, 17, bg], __th_2);
            let __th_4 = xa_be_a64_emit(vec![sym("mul"), r_res, 17, bg], __th_3);
            xa_be_a64_emit(vec![sym("cmp-r-asr63"), 16, r_res], __th_4)
        } } else { (if (dg >= 0) { {
            let __th_1 = st;
            let __th_2 = xa_be_a64_load_op_gpr(lhs, 17, loc_map, vmap, fr, None, data_map, __th_1);
            let __th_3 = xa_be_a64_load_op_gpr(rhs, 16, loc_map, vmap, fr, None, data_map, __th_2);
            let __th_4 = xa_be_a64_emit(vec![sym("mul"), dg, 17, 16], __th_3);
            let __th_5 = xa_be_a64_emit(vec![sym("smulh"), 16, 17, 16], __th_4);
            xa_be_a64_emit(vec![sym("cmp-r-asr63"), 16, dg], __th_5)
        } } else { {
            let t0 = xa_be_a64_pick_gpr_temp(None);
            let tmp0 = xa_be_a64_fr_tmp0(fr);
            let __th_1 = st;
            let __th_2 = xa_be_a64_emit_store_off(sym("x"), t0, 29, tmp0, 17, __th_1);
            let __th_3 = xa_be_a64_load_op_gpr(lhs, t0, loc_map, vmap, fr, None, data_map, __th_2);
            let __th_4 = xa_be_a64_load_op_gpr(rhs, 17, loc_map, vmap, fr, None, data_map, __th_3);
            let __th_5 = xa_be_a64_emit(vec![sym("smulh"), 16, t0, 17], __th_4);
            let __th_6 = xa_be_a64_emit(vec![sym("mul"), 17, t0, 17], __th_5);
            let __th_7 = xa_be_a64_emit(vec![sym("cmp-r-asr63"), 16, 17], __th_6);
            xa_be_a64_emit_load_off(sym("x"), t0, 29, tmp0, 17, __th_7)
        } }) }) }) });
        let s_st = if (dg < 0) {
            {
                let __th_1 = s_core;
                let __th_2 = xa_be_a64_emit(vec![sym("mov-rr"), 16, 17], __th_1);
                xa_be_a64_store_gpr(d_res, 16, __th_2)
            }
        } else {
            s_core
        };
        xa_be_a64_mul_ovf_finish("ne", d_flag, mat_flag_p, fg, s_st)
    }
}

