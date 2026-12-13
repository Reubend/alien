// [Alien pure view (rust) | 172 fns, 0 structs | 0 effectful]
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
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Local index of an SSA value in the current function (error when unknown).
pub fn xa_be_wasm_loc(name: Val, fx: Val) -> Val {
    let i = fx.get("loc").get(name);
    if i.is_none() {
        panic!("{}", concat("xa-be-wasm: unknown SSA value ", name.to_string(), " in ", fx.get("name").to_string()));
    } else {
        i
    }
}

/// Tagged word of SSA value name when it is a rematerialized constant (xa-be-wasm-kconst-map), else nil.
pub fn xa_be_wasm_kconst_of(name: Val, fx: Val) -> Val {
    let km = fx.get("kconst");
    if km.is_none() {
        None
    } else {
        km.get(name)
    }
}

/// Wasm valtype of an SSA value's local.
pub fn xa_be_wasm_lvt(name: Val, fx: Val) -> Val {
    let v = fx.get("lvt").get(name);
    if v.is_none() {
        126
    } else {
        v
    }
}

/// Convert the value on the wasm stack from valtype `from` to valtype `to` (bit-preserving moves).
pub fn xa_be_wasm_conv(from: Val, to: Val, acc: Val) -> Val {
    if (from == to) {
        acc
    } else if ((from == 127) && (to == 126)) {
        cons(173, acc)
    } else if ((from == 126) && (to == 127)) {
        cons(167, acc)
    } else if ((from == 126) && (to == 124)) {
        cons(191, acc)
    } else if ((from == 124) && (to == 126)) {
        cons(189, acc)
    } else if ((from == 126) && (to == 125)) {
        cons(190, cons(167, acc))
    } else if ((from == 125) && (to == 126)) {
        cons(172, cons(188, acc))
    } else if ((from == 127) && (to == 125)) {
        cons(190, acc)
    } else if ((from == 125) && (to == 127)) {
        cons(188, acc)
    } else if ((from == 124) && (to == 125)) {
        cons(182, acc)
    } else if ((from == 125) && (to == 124)) {
        cons(187, acc)
    } else if ((from == 127) && (to == 124)) {
        cons(191, cons(173, acc))
    } else if ((from == 124) && (to == 127)) {
        cons(167, cons(189, acc))
    } else {
        panic!("{}", concat("xa-be-wasm: unsupported value conversion ", from.to_string(), " -> ", to.to_string()));
    }
}

/// Load an 8-byte cell at a data label (`i32.const addr; i64.load`).
pub fn xa_be_wasm_load_cell(lbl: Val, acc: Val) -> Val {
    xa_obj_wasm_mem(41, 3, 0, xa_be_wasm_addr32(lbl, 0, acc))
}

/// Decode an imm-f payload string into its IEEE-754 64-bit pattern.
pub fn xa_be_wasm_fbits(a1: Val) -> Val {
    let sp = xa_be_a64_float_special_bits(a1);
    if (!sp.is_none()) {
        sp
    } else if al_truthy(&(xa_air_hex_imm_p(a1))) {
        xa_be_a64_parse_hex_i64(a1)
    } else {
        xa_be_a64_f64_to_bits(f64(a1))
    }
}

/// Allocate a fresh data label with prefix through the cmod id counter, returning (lbl . mc).
pub fn xa_be_wasm_new_lbl(pfx: Val, mc: Val) -> Val {
    let lp = xa_cmod_next_id(mc.get("cmod"));
    let cm = tail(lp);
    cons(xa_obj_sym(pfx, head(lp), cm), map_put(mc, "cmod", cm))
}

/// Append one data IR record to the cmod data section held in mc.
pub fn xa_be_wasm_emit_data(rec: Val, mc: Val) -> Val {
    map_put(mc, "cmod", xa_cmod_emit_data(rec, mc.get("cmod")))
}

/// Push a boxed f64 constant (static 16-byte box object, tag 5) as an i64 val, deduplicated by raw bits.
pub fn xa_be_wasm_static_f64_box(bits: Val, mc: Val, acc: Val) -> Val {
    let fmap = mc.get("f64-lbls");
    let hit = (if fmap.is_none() { None } else { fmap.get(bits) });
    if (!hit.is_none()) {
        cons(xa_be_wasm_addr64(hit, 5, acc), mc)
    } else {
        let lp = xa_be_wasm_new_lbl("xbw_df64_", mc);
        let lbl = head(lp);
        let mc1 = {
            let __th_1 = tail(lp);
            let __th_2 = xa_be_wasm_emit_data(vec![50], __th_1);
            let __th_3 = xa_be_wasm_emit_data(vec![0, lbl], __th_2);
            let __th_4 = xa_be_wasm_emit_data(vec![46, 4312], __th_3);
            xa_be_wasm_emit_data(vec![46, bits], __th_4)
        };
        let mc2 = (if fmap.is_none() { mc1 } else { map_put(mc1, "f64-lbls", map_put(fmap, bits, lbl)) });
        cons(xa_be_wasm_addr64(lbl, 5, acc), mc2)
    }
}

/// Push a static string object pointer (tag 2), using the empty-string singleton for "".
pub fn xa_be_wasm_str_const(s: Val, mc: Val, acc: Val) -> Val {
    if (s.len() == 0) {
        cons(xa_be_wasm_load_cell("rt_val_empty_str", acc), mc)
    } else {
        let pr = xa_cmod_intern_str(s, mc.get("cmod"));
        let cm = tail(pr);
        let lbl = xa_obj_sym("xstr_", head(pr), cm);
        cons(xa_be_wasm_addr64(lbl, 2, acc), map_put(mc, "cmod", cm))
    }
}

/// Push an interned symbol value (loaded from its startup-initialized xsym_ slot, or rt_val_t for t).
pub fn xa_be_wasm_sym_const(s: Val, mc: Val, acc: Val) -> Val {
    let low = string_downcase(s);
    if (low == "t") {
        cons(xa_be_wasm_load_cell("rt_val_t", acc), mc)
    } else {
        let pr = xa_cmod_intern_sym(low, mc.get("cmod"));
        let cm = tail(pr);
        let lbl = xa_obj_sym("xsym_", head(pr), cm);
        cons(xa_be_wasm_load_cell(lbl, acc), map_put(mc, "cmod", cm))
    }
}

/// Push an integer as a tagged val: inline fixnum or a startup-parsed BigInt slot.
pub fn xa_be_wasm_int_val(n: Val, mc: Val, acc: Val) -> Val {
    if al_truthy(&(xa_be_a64_fixnum_fits(n))) {
        cons(xa_obj_wasm_i64_const((n * 8), acc), mc)
    } else {
        let pr = xa_cmod_intern_big(number_to_string(n), mc.get("cmod"));
        let cm = tail(pr);
        let lbl = xa_obj_sym("xbig_", head(pr), cm);
        cons(xa_be_wasm_load_cell(lbl, acc), map_put(mc, "cmod", cm))
    }
}

/// Push a static typed-vector object (u8/i32/i64) built from payload as a tagged val.
pub fn xa_be_wasm_tvec_const(kind: Val, payload: Val, mc: Val, acc: Val) -> Val {
    let lp = xa_be_wasm_new_lbl("xbw_dtv_", mc);
    let lbl = head(lp);
    let xs = (if payload.is_none() { None } else { xa_be_a64_vec_to_list(payload) });
    let n = xa_list_len(xs);
    let knum = (if (kind == "u8-vec") { 248 } else { (if (kind == "i32-vec") { 184 } else { 136 }) });
    let eb = (if (kind == "u8-vec") { 1 } else { (if (kind == "i32-vec") { 4 } else { 8 }) });
    let aligned = xa_be_a64_align_up((16 + (n * eb)), 8);
    let hdr = (knum + (aligned * 256));
    let mc1 = {
        let __th_1 = tail(lp);
        let __th_2 = xa_be_wasm_emit_data(vec![50], __th_1);
        let __th_3 = xa_be_wasm_emit_data(vec![0, lbl], __th_2);
        let __th_4 = xa_be_wasm_emit_data(vec![46, hdr], __th_3);
        xa_be_wasm_emit_data(vec![46, n], __th_4)
    };
    let cm = mc1.get("cmod");
    let cm2 = (if (kind == "u8-vec") { xa_be_a64_emit_byte_list_data(xs, cm) } else { (if (kind == "i32-vec") { xa_be_a64_emit_i32_list_data(xs, cm) } else { xa_be_a64_emit_i64_list_data(xs, cm) }) });
    cons(xa_be_wasm_addr64(lbl, 5, acc), map_put(mc1, "cmod", cm2))
}

/// Push the value of a (data LABEL) operand according to its data-map kind (port of the AArch64 kit's rules).
pub fn xa_be_wasm_data_const(lbl: Val, boxed: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let dm = fx.get("dm");
    let entry = (if dm.is_none() { None } else { dm.get(lbl) });
    if entry.is_none() {
        panic!("{}", concat("unsupported on wasm32: unresolved AIR data label ", lbl.to_string()));
    } else {
        let kind = nth(0, entry);
        let payload = nth(1, entry);
        if (kind == "string") {
            xa_be_wasm_str_const(payload, mc, acc)
        } else if (kind == "bytes") {
            if stringp(payload) {
                xa_be_wasm_str_const(payload, mc, acc)
            } else {
                xa_be_wasm_str_const(xa_be_wasm_bytes_to_str(xa_be_a64_vec_to_list(payload), None), mc, acc)
            }
        } else if (kind == "raw") {
            if numberp(payload) {
                cons(xa_obj_wasm_i64_const(payload, acc), mc)
            } else if (stringp(payload) || pairp(payload) || vecp(payload)) {
                let rmap = mc.get("raw-lbls");
                let rkey = if rmap.is_none() {
                    None
                } else {
                    concat((if al_truthy(&(fx.get("rt-p"))) { "r:" } else { "u:" }), lbl.to_string())
                };
                let hit = (if rkey.is_none() { None } else { rmap.get(rkey) });
                if (!hit.is_none()) {
                    if (head(hit) == payload) {
                        cons(xa_be_wasm_addr64(tail(hit), 0, acc), mc)
                    } else {
                        panic!("{}", concat("xa-be-wasm: conflicting raw data payload for label ", rkey));
                    }
                } else {
                    let lp = xa_be_wasm_new_lbl("xbw_dr_", mc);
                    let l2 = head(lp);
                    let mc1 = tail(lp);
                    let mc2 = if stringp(payload) {
                        map_put(mc1, "cmod", xa_be_a64_emit_raw_str_data(l2, payload, mc1.get("cmod")))
                    } else {
                        {
                            let m1 = {
                                let __th_1 = mc1;
                                let __th_2 = xa_be_wasm_emit_data(vec![50], __th_1);
                                xa_be_wasm_emit_data(vec![0, l2], __th_2)
                            };
                            let cm = xa_be_a64_emit_byte_list_data(xa_be_a64_vec_to_list(payload), m1.get("cmod"));
                            map_put(m1, "cmod", cm)
                        }
                    };
                    let mc3 = if rkey.is_none() {
                        mc2
                    } else {
                        map_put(mc2, "raw-lbls", map_put(rmap, rkey, cons(payload, l2)))
                    };
                    cons(xa_be_wasm_addr64(l2, 0, acc), mc3)
                }
            } else {
                cons(xa_obj_wasm_i64_const(0, acc), mc)
            }
        } else if (kind == "symbol") {
            xa_be_wasm_sym_const(payload.to_string(), mc, acc)
        } else if (kind == "bigint") {
            let dec = (if stringp(payload) { payload } else { number_to_string(payload) });
            let pr = xa_cmod_intern_big(dec, mc.get("cmod"));
            let cm = tail(pr);
            cons(xa_be_wasm_load_cell(xa_obj_sym("xbig_", head(pr), cm), acc), map_put(mc, "cmod", cm))
        } else if (kind == "f64") {
            let bits = xa_be_wasm_fbits((if f64p(payload) { f64_to_str(payload) } else { payload.to_string() }));
            if al_truthy(&(boxed)) {
                xa_be_wasm_static_f64_box(bits, mc, acc)
            } else {
                cons(xa_obj_wasm_i64_const(bits, acc), mc)
            }
        } else if ((kind == "u8-vec") || (kind == "i32-vec") || (kind == "i64-vec")) {
            xa_be_wasm_tvec_const(kind, payload, mc, acc)
        } else if ((kind == "pair") || (kind == "vec") || (kind == "map")) {
            let pr = xa_be_a64_data_quote(kind, lbl, payload, mc.get("cmod"));
            let cm = tail(pr);
            cons(xa_be_wasm_load_cell(xa_obj_sym("xq_", head(pr), cm), acc), map_put(mc, "cmod", cm))
        } else {
            cons(xa_obj_wasm_i64_const(7, acc), mc)
        }
    }
}

/// Convert a list of byte integers into a byte string.
pub fn xa_be_wasm_bytes_to_str(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        bytes_concat(reverse(acc))
    } else {
        xa_be_wasm_bytes_to_str(tail(xs), cons(bytes_byte(head(xs)), acc))
    }
}

/// Push operand `op` converted to valtype `want` (126/127/124/125/123); `boxed` selects val immediates
/// (fixnum ints, boxed floats) as for h.const. Returns (acc . mc).
pub fn xa_be_wasm_op(op: Val, want: Val, boxed: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let tag = xa_air_v_op_tag(op);
    let a1 = xa_air_v_op_arg1(op);
    if al_eq(tag, sym("var")) {
        let tr = xa_be_wasm_tree_of(a1, fx);
        if (!tr.is_none()) {
            xa_be_wasm_emit_tree(tr, want, fx, mc, acc)
        } else {
            let kw = xa_be_wasm_kconst_of(a1, fx);
            if (!kw.is_none()) {
                cons(xa_be_wasm_conv(126, want, xa_obj_wasm_i64_const(kw, acc)), mc)
            } else {
                let srm = fx.get("slot-res");
                let sk = (if srm.is_none() { None } else { srm.get(a1) });
                if (!sk.is_none()) {
                    let rm = fx.get("rslot-m");
                    let rf = (if rm.is_none() { None } else { rm.get(sk) });
                    cons(
                        xa_be_wasm_conv(126, want, if (!rf.is_none()) {
                            xa_obj_wasm_call(rf, acc)
                        } else {
                            xa_obj_wasm_mem(41, 3, al_wrap((8 * sk)), xa_obj_wasm_local_get(fx.get("tsb"), acc))
                        }),
                        mc
                    )
                } else {
                    cons(
                        xa_be_wasm_conv(xa_be_wasm_lvt(a1, fx), want, xa_obj_wasm_local_get(xa_be_wasm_loc(a1, fx), acc)),
                        mc
                    )
                }
            }
        }
    } else if al_eq(tag, sym("imm-i")) {
        if al_truthy(&(boxed)) {
            let r = xa_be_wasm_int_val(a1, mc, acc);
            cons(xa_be_wasm_conv(126, want, head(r)), tail(r))
        } else if (want == 127) {
            cons(xa_obj_wasm_i32_const(a1, acc), mc)
        } else if (want == 124) {
            cons(xa_obj_wasm_f64_const_bits(xa_be_a64_f64_to_bits(f64(a1)), acc), mc)
        } else if (want == 125) {
            cons(cons(182, xa_obj_wasm_f64_const_bits(xa_be_a64_f64_to_bits(f64(a1)), acc)), mc)
        } else {
            cons(xa_obj_wasm_i64_const(a1, acc), mc)
        }
    } else if al_eq(tag, sym("imm-f")) {
        let bits = xa_be_wasm_fbits(a1);
        if al_truthy(&(boxed)) {
            let r = xa_be_wasm_static_f64_box(bits, mc, acc);
            cons(xa_be_wasm_conv(126, want, head(r)), tail(r))
        } else if (want == 124) {
            cons(xa_obj_wasm_f64_const_bits(bits, acc), mc)
        } else if (want == 125) {
            let fb = xa_be_wasm_f32_exact_bits(bits);
            cons(
                if fb.is_none() {
                    cons(182, xa_obj_wasm_f64_const_bits(bits, acc))
                } else {
                    xa_obj_wasm_f32_const_bits(fb, acc)
                },
                mc
            )
        } else if (want == 127) {
            cons(xa_obj_wasm_i32_const(al_mod(bits, 4294967296), acc), mc)
        } else {
            cons(xa_obj_wasm_i64_const(bits, acc), mc)
        }
    } else if al_eq(tag, sym("imm-nil")) {
        cons(xa_be_wasm_conv(126, want, xa_obj_wasm_i64_const(7, acc)), mc)
    } else if al_eq(tag, sym("imm-t")) {
        cons(xa_be_wasm_conv(126, want, xa_be_wasm_load_cell("rt_val_t", acc)), mc)
    } else if al_eq(tag, sym("imm-sym")) {
        let r = xa_be_wasm_sym_const(a1.to_string(), mc, acc);
        cons(xa_be_wasm_conv(126, want, head(r)), tail(r))
    } else if al_eq(tag, sym("imm-str")) {
        let r = xa_be_wasm_str_const(a1, mc, acc);
        cons(xa_be_wasm_conv(126, want, head(r)), tail(r))
    } else if al_eq(tag, sym("imm-data")) {
        let r = xa_be_wasm_data_const(a1, boxed, fx, mc, acc);
        cons(xa_be_wasm_conv(126, want, head(r)), tail(r))
    } else {
        panic!("{}", concat("xa-be-wasm: unsupported operand ", op.to_string()));
    }
}

/// Push a list of operands converted to the given valtype list (raw immediates).
pub fn xa_be_wasm_ops(ops: Val, wants: Val, fx: Val, mc: Val, acc: Val) -> Val {
    if ops.is_none() {
        cons(acc, mc)
    } else if wants.is_none() {
        panic!("{}", concat("xa-be-wasm: too many call arguments in ", fx.get("name").to_string()));
    } else {
        let r = xa_be_wasm_op(head(ops), head(wants), None, fx, mc, acc);
        xa_be_wasm_ops(tail(ops), tail(wants), fx, tail(r), head(r))
    }
}

/// Store the i64/f64/... value on the stack (valtype `from`) into SSA destination `name` (or its shadow slot when slot-resident).
pub fn xa_be_wasm_set(name: Val, from: Val, fx: Val, acc: Val) -> Val {
    let srm = fx.get("slot-res");
    let sk = (if srm.is_none() { None } else { srm.get(name) });
    if (!sk.is_none()) {
        let wm = fx.get("wslot-m");
        let wf = (if wm.is_none() { None } else { wm.get(sk) });
        let a0 = xa_be_wasm_conv(from, 126, acc);
        if (!wf.is_none()) {
            xa_obj_wasm_call(wf, a0)
        } else {
            let ta = fx.get("ta");
            let __th_1 = a0;
            let __th_2 = xa_obj_wasm_local_set(ta, __th_1);
            let __th_3 = xa_obj_wasm_local_get(fx.get("tsb"), __th_2);
            let __th_4 = xa_obj_wasm_local_get(ta, __th_3);
            xa_obj_wasm_mem(55, 3, al_wrap((8 * sk)), __th_4)
        }
    } else {
        xa_obj_wasm_local_set(
            xa_be_wasm_loc(name, fx),
            xa_be_wasm_conv(from, xa_be_wasm_lvt(name, fx), acc)
        )
    }
}

/// Sign-extend the i64 on the stack to the canonical form of a narrow integer type (no-op for 64-bit types).
pub fn xa_be_wasm_wrap(ty: Val, acc: Val) -> Val {
    if (ty == "i8") {
        cons(194, acc)
    } else if (ty == "i16") {
        cons(195, acc)
    } else if (ty == "i32") {
        cons(196, acc)
    } else {
        acc
    }
}

/// Byte mask for zero-extending a narrow source type (nil for 64-bit types).
pub fn xa_be_wasm_zmask(ty: Val) -> Val {
    if (ty == "i8") {
        255
    } else if (ty == "i16") {
        65535
    } else if (ty == "i32") {
        4294967295
    } else {
        None
    }
}

/// Byte span of one load or store of AIR memory type ty (i8/b1 1, i16 2, i32/f32 4, vec 16, else 8).
pub fn xa_be_wasm_mem_width(ty: Val) -> Val {
    if ((ty == "i8") || (ty == "b1")) {
        1
    } else if (ty == "i16") {
        2
    } else if ((ty == "i32") || (ty == "f32")) {
        4
    } else if (ty == "vec") {
        16
    } else {
        8
    }
}

/// Name of the outlined bounds-check helper for access width nb, or nil.
pub fn xa_be_wasm_chk_stub(nb: Val) -> Val {
    if (nb == 1) {
        "__wasm_chk1"
    } else if (nb == 2) {
        "__wasm_chk2"
    } else if (nb == 4) {
        "__wasm_chk4"
    } else if (nb == 8) {
        "__wasm_chk8"
    } else if (nb == 16) {
        "__wasm_chk16"
    } else {
        None
    }
}

/// Turn the i64 address on the stack into a bounds-checked i32 address for an access of nb bytes. Calls the low-index
/// outlined `__wasm_chkN` helper when present, falling back to inline checking for custom widths or unit fixtures.
pub fn xa_be_wasm_chk_addr(nb: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let snm = xa_be_wasm_chk_stub(nb);
    let info = (if snm.is_none() { None } else { xa_be_wasm_fn_info(snm, mc) });
    if (!info.is_none()) {
        xa_obj_wasm_call(nth(0, info), acc)
    } else {
        let ta = fx.get("ta");
        let lim = xa_be_wasm_g_lim(nb);
        let __th_1 = acc;
        let __th_2 = xa_obj_wasm_local_tee(ta, __th_1);
        let __th_3 = xa_obj_wasm_i64_const(4096, __th_2);
        let __th_4 = xa_obj_wasm_op(125, __th_3);
        let __th_5 = xa_be_wasm_chk_limit(nb, lim, __th_4);
        let __th_6 = xa_be_wasm_oob_br(__th_5);
        let __th_7 = xa_obj_wasm_local_get(ta, __th_6);
        xa_obj_wasm_op(167, __th_7)
    }
}

/// Biased form of xa-be-wasm-chk-addr: the i64 on the stack is already addr - 4096, and the checked i32 it leaves
/// is that biased value, so the access adds 4096 back through its memarg offset (xa-be-wasm-moff).
pub fn xa_be_wasm_chk_addr_b(nb: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let ta = fx.get("ta");
    let __th_1 = acc;
    let __th_2 = xa_obj_wasm_local_tee(ta, __th_1);
    let __th_3 = xa_be_wasm_chk_limit(nb, xa_be_wasm_g_lim(nb), __th_2);
    let __th_4 = xa_be_wasm_oob_br(__th_3);
    let __th_5 = xa_obj_wasm_local_get(ta, __th_4);
    xa_obj_wasm_op(167, __th_5)
}

/// Does a load or store with offset operand off use the biased address form? Only a nonzero immediate offset folds
/// the -4096 bias into its own constant for free; the access then carries memarg offset 4096.
pub fn xa_be_wasm_bias_p(off: Val) -> Val {
    (al_eq(xa_air_v_op_tag(off), sym("imm-i")) && (!(xa_air_v_op_arg1(off) == 0)))
}

/// Memarg offset of a load or store addressed by xa-be-wasm-addr-b / xa-be-wasm-addrx-b with offset operand off.
pub fn xa_be_wasm_moff(off: Val) -> Val {
    if al_truthy(&(xa_be_wasm_bias_p(off))) {
        4096
    } else {
        0
    }
}

/// Compare addr - 4096 (on the stack) against the nb-byte access limit, from global lim when present.
pub fn xa_be_wasm_chk_limit(nb: Val, lim: Val, acc: Val) -> Val {
    if lim.is_none() {
        xa_be_wasm_chk_span(nb, xa_obj_wasm_global_get(xa_be_wasm_g_memlim(), acc))
    } else {
        xa_obj_wasm_op(86, xa_obj_wasm_global_get(lim, acc))
    }
}

/// Branch to the function's shared memory-fault trap block (rt_wasm_oob_trap) when the i32 on the stack is nonzero:
/// a `(tbr)` placeholder that xa-obj-wasm-pp-body turns into `br_if` once the body's nesting depth is known.
pub fn xa_be_wasm_oob_br(acc: Val) -> Val {
    cons(vec![sym("tbr")], acc)
}

/// Finish the bounds compare of xa-be-wasm-chk-addr ($memlim4k is on the stack above addr - 4096): a one-byte access
/// traps on (addr - 4096) >=u $memlim4k, a wider one on (addr - 4096) >u ($memlim4k - nb).
pub fn xa_be_wasm_chk_span(nb: Val, acc: Val) -> Val {
    if (nb <= 1) {
        xa_obj_wasm_op(90, acc)
    } else {
        let __th_1 = acc;
        let __th_2 = xa_obj_wasm_i64_const(nb, __th_1);
        let __th_3 = xa_obj_wasm_op(125, __th_2);
        xa_obj_wasm_op(86, __th_3)
    }
}

/// Raise the memory-fault error unless [ta, ta + n) stays inside linear memory, given that xa-be-wasm-chk-addr has just
/// accepted ta and the i64 local n holds a count already known to be <= $memlim4k (so the sum cannot wrap).
pub fn xa_be_wasm_chk_range(n: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let __th_1 = acc;
    let __th_2 = xa_obj_wasm_local_get(fx.get("ta"), __th_1);
    let __th_3 = xa_obj_wasm_i64_const(4096, __th_2);
    let __th_4 = xa_obj_wasm_op(125, __th_3);
    let __th_5 = xa_obj_wasm_local_get(n, __th_4);
    let __th_6 = xa_obj_wasm_op(124, __th_5);
    let __th_7 = xa_obj_wasm_global_get(xa_be_wasm_g_memlim(), __th_6);
    let __th_8 = xa_obj_wasm_op(86, __th_7);
    xa_be_wasm_oob_br(__th_8)
}

/// Push the i32 address base + off (both operands, off typically immediate), checked for an nb-byte access.
pub fn xa_be_wasm_addr(base: Val, off: Val, nb: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let r0 = xa_be_wasm_op(base, 126, None, fx, mc, acc);
    let r1 = if (al_eq(xa_air_v_op_tag(off), sym("imm-i")) && (xa_air_v_op_arg1(off) == 0)) {
        r0
    } else {
        {
            let r = xa_be_wasm_op(off, 126, None, fx, tail(r0), head(r0));
            cons(cons(124, head(r)), tail(r))
        }
    };
    cons(xa_be_wasm_chk_addr(nb, fx, tail(r1), head(r1)), tail(r1))
}

/// Fold 1..4096 into a SIMD memarg: a passing biased check proves base did not wrap and fits wasm32.
pub fn xa_be_wasm_vmem_addr(base: Val, off: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let k = (if al_eq(xa_air_v_op_tag(off), sym("imm-i")) { xa_air_v_op_arg1(off) } else { 0 });
    let info = xa_be_wasm_fn_info("__wasm_chk16_off", mc);
    if ((!info.is_none()) && (1 <= k) && (k <= 4096)) {
        let r = xa_be_wasm_op(base, 126, None, fx, mc, acc);
        vec![xa_obj_wasm_call(nth(0, info), xa_obj_wasm_i64_const((4096 - k), head(r))), tail(r), k]
    } else {
        let r = xa_be_wasm_addr(base, off, 16, fx, mc, acc);
        vec![head(r), tail(r), 0]
    }
}

/// Load/store addressing: like xa-be-wasm-addr, but a nonzero immediate offset k is pushed as k - 4096 and checked
/// biased (xa-be-wasm-chk-addr-b), saving the separate bias subtraction; pair with memarg offset xa-be-wasm-moff.
pub fn xa_be_wasm_addr_b(base: Val, off: Val, nb: Val, fx: Val, mc: Val, acc: Val) -> Val {
    if al_truthy(&(xa_be_wasm_bias_p(off))) {
        let r0 = xa_be_wasm_op(base, 126, None, fx, mc, acc);
        cons(
            xa_be_wasm_chk_addr_b(nb, fx, tail(r0), cons(124, xa_obj_wasm_i64_const((xa_air_v_op_arg1(off) - 4096), head(r0)))),
            tail(r0)
        )
    } else {
        xa_be_wasm_addr(base, off, nb, fx, mc, acc)
    }
}

/// Indexed form of xa-be-wasm-addr-b: base + idx*scale + off (a zero immediate offset adds nothing).
pub fn xa_be_wasm_addrx_b(base: Val, idx: Val, scale: Val, off: Val, nb: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let r0 = xa_be_wasm_op(base, 126, None, fx, mc, acc);
    let r1 = xa_be_wasm_op(idx, 126, None, fx, tail(r0), head(r0));
    let r2 = xa_be_wasm_op(scale, 126, None, fx, tail(r1), head(r1));
    let a2 = cons(124, cons(126, head(r2)));
    if al_truthy(&(xa_be_wasm_bias_p(off))) {
        cons(
            xa_be_wasm_chk_addr_b(nb, fx, tail(r2), cons(124, xa_obj_wasm_i64_const((xa_air_v_op_arg1(off) - 4096), a2))),
            tail(r2)
        )
    } else if al_eq(xa_air_v_op_tag(off), sym("imm-i")) {
        cons(xa_be_wasm_chk_addr(nb, fx, tail(r2), a2), tail(r2))
    } else {
        let r3 = xa_be_wasm_op(off, 126, None, fx, tail(r2), a2);
        cons(xa_be_wasm_chk_addr(nb, fx, tail(r3), cons(124, head(r3))), tail(r3))
    }
}

/// Push the i32 address base + idx*scale + off, checked for an nb-byte access (skips `* 1` and `+ 0`).
pub fn xa_be_wasm_addrx(base: Val, idx: Val, scale: Val, off: Val, nb: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let r0 = xa_be_wasm_op(base, 126, None, fx, mc, acc);
    let r1 = xa_be_wasm_op(idx, 126, None, fx, tail(r0), head(r0));
    let sk = (if al_eq(xa_air_v_op_tag(scale), sym("imm-i")) { xa_air_v_op_arg1(scale) } else { 0 });
    let r2 = (if (sk == 1) { r1 } else { (if (sk == 2) { cons(cons(134, xa_obj_wasm_i64_const(1, head(r1))), tail(r1)) } else { (if (sk == 4) { cons(cons(134, xa_obj_wasm_i64_const(2, head(r1))), tail(r1)) } else { (if (sk == 8) { cons(cons(134, xa_obj_wasm_i64_const(3, head(r1))), tail(r1)) } else { {
        let rs = xa_be_wasm_op(scale, 126, None, fx, tail(r1), head(r1));
        cons(cons(126, head(rs)), tail(rs))
    } }) }) }) });
    let a2 = cons(124, head(r2));
    let r3 = if (al_eq(xa_air_v_op_tag(off), sym("imm-i")) && (xa_air_v_op_arg1(off) == 0)) {
        cons(a2, tail(r2))
    } else {
        {
            let ro = xa_be_wasm_op(off, 126, None, fx, tail(r2), a2);
            cons(cons(124, head(ro)), tail(ro))
        }
    };
    cons(xa_be_wasm_chk_addr(nb, fx, tail(r3), head(r3)), tail(r3))
}

/// Emit a typed load from the i32 address on the stack, leaving the value in its natural valtype.
pub fn xa_be_wasm_load_ty(ty: Val, acc: Val) -> Val {
    xa_be_wasm_load_ty_o(ty, 0, acc)
}

/// xa-be-wasm-load-ty with static memarg offset mo.
pub fn xa_be_wasm_load_ty_o(ty: Val, mo: Val, acc: Val) -> Val {
    if (ty == "f64") {
        xa_obj_wasm_mem(43, 3, mo, acc)
    } else if (ty == "f32") {
        xa_obj_wasm_mem(42, 2, mo, acc)
    } else if (ty == "i32") {
        xa_obj_wasm_mem(52, 2, mo, acc)
    } else if (ty == "i16") {
        xa_obj_wasm_mem(50, 1, mo, acc)
    } else if (ty == "i8") {
        xa_obj_wasm_mem(48, 0, mo, acc)
    } else if (ty == "b1") {
        let __th_1 = acc;
        let __th_2 = xa_obj_wasm_mem(45, 0, mo, __th_1);
        let __th_3 = xa_obj_wasm_i32_const(0, __th_2);
        xa_obj_wasm_op(71, __th_3)
    } else if (ty == "vec") {
        xa_obj_wasm_uleb(mo, xa_obj_wasm_uleb(4, xa_obj_wasm_uleb(0, cons(253, acc))))
    } else {
        xa_obj_wasm_mem(41, 3, mo, acc)
    }
}

/// Emit a typed store of (i32 address, value) on the stack.
pub fn xa_be_wasm_store_ty(ty: Val, acc: Val) -> Val {
    xa_be_wasm_store_ty_o(ty, 0, acc)
}

/// xa-be-wasm-store-ty with static memarg offset mo.
pub fn xa_be_wasm_store_ty_o(ty: Val, mo: Val, acc: Val) -> Val {
    if (ty == "f64") {
        xa_obj_wasm_mem(57, 3, mo, acc)
    } else if (ty == "f32") {
        xa_obj_wasm_mem(56, 2, mo, acc)
    } else if (ty == "i32") {
        xa_obj_wasm_mem(62, 2, mo, acc)
    } else if (ty == "i16") {
        xa_obj_wasm_mem(61, 1, mo, acc)
    } else if (ty == "i8") {
        xa_obj_wasm_mem(60, 0, mo, acc)
    } else if (ty == "b1") {
        xa_obj_wasm_mem(58, 0, mo, acc)
    } else if (ty == "vec") {
        xa_obj_wasm_uleb(mo, xa_obj_wasm_uleb(4, xa_obj_wasm_uleb(11, cons(253, acc))))
    } else {
        xa_obj_wasm_mem(55, 3, mo, acc)
    }
}

/// Valtype produced by xa-be-wasm-load-ty for an AIR memory type.
pub fn xa_be_wasm_mem_vt(ty: Val) -> Val {
    if (ty == "f64") {
        124
    } else if (ty == "f32") {
        125
    } else if (ty == "b1") {
        127
    } else if (ty == "vec") {
        123
    } else {
        126
    }
}

/// Extract the AIR type name of an (imm-type T) first operand, or nil.
pub fn xa_be_wasm_imm_type(args: Val) -> Val {
    if (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type"))) {
        xa_be_wasm_tyname(xa_air_v_op_arg1(head(args)))
    } else {
        None
    }
}

/// Look up a callable function's record (idx param-air-types ret-air-types var-results-p) by AIR name.
pub fn xa_be_wasm_fn_info(name: Val, mc: Val) -> Val {
    mc.get("fns").get(name)
}

/// Allocate (or reuse) the table slot of the closure thunk for function `name`, returning (slot . mc).
pub fn xa_be_wasm_thunk_slot(name: Val, mc: Val) -> Val {
    let hit = mc.get("thunks").get(name);
    if (!hit.is_none()) {
        cons(hit, mc)
    } else if (xa_be_wasm_fn_info(name, mc)).is_none() {
        panic!("{}", concat("xa-be-wasm: address of unknown function ", name.to_string()));
    } else {
        let k = al_wrap((mc.get("nthunk") + 1));
        cons(
            k,
            {
                let __th_1 = mc;
                let __th_2 = xa_be_wasm_mput("nthunk", k, __th_1);
                let __th_3 = xa_be_wasm_mput("thunks", map_put(mc.get("thunks"), name, k), __th_2);
                xa_be_wasm_mput("thunk-ord", cons(name, mc.get("thunk-ord")), __th_3)
            }
        )
    }
}

/// Resolve a code label (xfn_N / runtime routine label) to its AIR function name, or nil for data labels.
pub fn xa_be_wasm_code_lbl_name(lbl: Val, mc: Val) -> Val {
    let nm = mc.get("lbl2name").get(lbl);
    if (!nm.is_none()) {
        nm
    } else if (!((xa_be_wasm_fn_info(lbl, mc)).is_none())) {
        lbl
    } else {
        None
    }
}

/// Spill the given val names to their shadow slots (skipping slot-resident vals, already written on definition).
pub fn xa_be_wasm_spill(names: Val, fx: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else {
        let nm = head(names);
        let srm = fx.get("slot-res");
        if ((!srm.is_none()) && (!srm.get(nm).is_none())) {
            xa_be_wasm_spill(tail(names), fx, acc)
        } else {
            let k = fx.get("slots").get(nm);
            let wm = fx.get("wslot-m");
            let wf = (if wm.is_none() { None } else { wm.get(k) });
            xa_be_wasm_spill(tail(names), fx, if (!wf.is_none()) {
                xa_obj_wasm_call(wf, xa_obj_wasm_local_get(xa_be_wasm_loc(nm, fx), acc))
            } else {
                {
                    let __th_1 = acc;
                    let __th_2 = xa_obj_wasm_local_get(fx.get("tsb"), __th_1);
                    let __th_3 = xa_obj_wasm_local_get(xa_be_wasm_loc(nm, fx), __th_2);
                    xa_obj_wasm_mem(55, 3, al_wrap((8 * k)), __th_3)
                }
            })
        }
    }
}

/// Reload the given val names from their shadow slots (skipping slot-resident vals, always read directly from their slot).
pub fn xa_be_wasm_reload(names: Val, fx: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else {
        let nm = head(names);
        let srm = fx.get("slot-res");
        if ((!srm.is_none()) && (!srm.get(nm).is_none())) {
            xa_be_wasm_reload(tail(names), fx, acc)
        } else {
            let k = fx.get("slots").get(nm);
            let rm = fx.get("rslot-m");
            let rf = (if rm.is_none() { None } else { rm.get(k) });
            xa_be_wasm_reload(tail(names), fx, if (!rf.is_none()) {
                xa_obj_wasm_local_set(xa_be_wasm_loc(nm, fx), xa_obj_wasm_call(rf, acc))
            } else {
                {
                    let __th_1 = acc;
                    let __th_2 = xa_obj_wasm_local_get(fx.get("tsb"), __th_1);
                    let __th_3 = xa_obj_wasm_mem(41, 3, al_wrap((8 * k)), __th_2);
                    xa_obj_wasm_local_set(xa_be_wasm_loc(nm, fx), __th_3)
                }
            })
        }
    }
}

/// Reload non-skipped, non-slot-resident val names live across safepoint `(bi, ii)` from their shadow slots.
pub fn xa_be_wasm_reload_at(bi: Val, ii: Val, names: Val, fx: Val, acc: Val) -> Val {
    let rs = fx.get("rskip");
    let sk = (if rs.is_none() { None } else { rs.get(al_wrap((al_wrap((bi * 100000)) + ii))) });
    xa_be_wasm_reload((if sk.is_none() { names } else { xa_be_wasm_ssync_drop(names, sk, None) }), fx, acc)
}

/// True when at least one name in `names` is NOT slot-resident (needs local spill/reload around a safepoint).
pub fn xa_be_wasm_any_local_val_p(names: Val, fx: Val) -> Val {
    let srm = fx.get("slot-res");
    xa_be_wasm_any_local_val_loop(names, srm)
}

/// Tail-recursive check of xa-be-wasm-any-local-val-p.
pub fn xa_be_wasm_any_local_val_loop(names: Val, srm: Val) -> Val {
    if names.is_none() {
        None
    } else if (srm.is_none() || srm.get(head(names)).is_none()) {
        true
    } else {
        xa_be_wasm_any_local_val_loop(tail(names), srm)
    }
}

/// Val names live across the safepoint at (bi, ii).
pub fn xa_be_wasm_across(bi: Val, ii: Val, fx: Val) -> Val {
    fx.get("across").get(al_wrap((al_wrap((bi * 100000)) + ii)))
}

/// The names of xs to spill at safepoint (bi, ii): those whose slot does not already hold their current local value
/// on every path there (xa-be-wasm-ssync-skip), in order.
pub fn xa_be_wasm_unsynced(bi: Val, ii: Val, xs: Val, fx: Val) -> Val {
    let sk = fx.get("ssync").get(al_wrap((al_wrap((bi * 100000)) + ii)));
    if sk.is_none() {
        xs
    } else {
        xa_be_wasm_ssync_drop(xs, sk, None)
    }
}

/// Names of xs that set map sk does not hold, in order.
pub fn xa_be_wasm_ssync_drop(xs: Val, sk: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if sk.get(head(xs)).is_none() {
        xa_be_wasm_ssync_drop(tail(xs), sk, cons(head(xs), acc))
    } else {
        xa_be_wasm_ssync_drop(tail(xs), sk, acc)
    }
}

/// Store each operand (as an i64 word) into consecutive stage slots starting at frame slot K.
pub fn xa_be_wasm_stage(args: Val, j: Val, fx: Val, mc: Val, acc: Val) -> Val {
    if args.is_none() {
        cons(acc, mc)
    } else {
        let a0 = xa_obj_wasm_local_get(fx.get("tsb"), acc);
        let r = xa_be_wasm_op(head(args), 126, None, fx, mc, a0);
        let a1 = xa_obj_wasm_mem(55, 3, al_wrap((8 * al_wrap((fx.get("K") + j)))), head(r));
        xa_be_wasm_stage(tail(args), al_wrap((j + 1)), fx, tail(r), a1)
    }
}

/// Push the i32 argv pointer of the stage area.
pub fn xa_be_wasm_argv32(fx: Val, acc: Val) -> Val {
    let __th_1 = acc;
    let __th_2 = xa_obj_wasm_local_get(fx.get("tsb"), __th_1);
    let __th_3 = xa_obj_wasm_i32_const(al_wrap((8 * fx.get("K"))), __th_2);
    xa_obj_wasm_op(106, __th_3)
}

/// Clear expired stage roots after their consumer returns, without disturbing the primary result.
pub fn xa_be_wasm_clear_stage(n: Val, fx: Val, acc: Val) -> Val {
    if (n <= 0) {
        acc
    } else {
        let __th_1 = acc;
        let __th_2 = xa_be_wasm_argv32(fx, __th_1);
        let __th_3 = xa_obj_wasm_i32_const(0, __th_2);
        let __th_4 = xa_obj_wasm_i32_const(al_wrap((n * 8)), __th_3);
        xa_obj_wasm_memory_fill(__th_4)
    }
}

/// Store received results: primary (valtype pvt, or none) into dst 0, extras from $mv globals.
pub fn xa_be_wasm_recv(dsts: Val, pvt: Val, fixed_n: Val, fx: Val, acc: Val) -> Val {
    if dsts.is_none() {
        if pvt.is_none() {
            acc
        } else {
            xa_obj_wasm_drop(acc)
        }
    } else {
        let a0 = if pvt.is_none() {
            xa_be_wasm_set(xa_air_v_dst_name(head(dsts)), 126, fx, xa_obj_wasm_i64_const(7, acc))
        } else {
            xa_be_wasm_set(xa_air_v_dst_name(head(dsts)), pvt, fx, acc)
        };
        xa_be_wasm_recv_extra(tail(dsts), 1, fixed_n, fx, a0)
    }
}

/// Receive extra results k.. from $mv_k (guarded by $mvn unless the callee has a fixed result count > k).
pub fn xa_be_wasm_recv_extra(dsts: Val, k: Val, fixed_n: Val, fx: Val, acc: Val) -> Val {
    if (dsts.is_none() || (k > 7)) {
        acc
    } else {
        let nm = xa_air_v_dst_name(head(dsts));
        let a1 = if ((!fixed_n.is_none()) && (fixed_n > k)) {
            xa_obj_wasm_global_get(xa_be_wasm_g_mv(k), acc)
        } else {
            {
                let __th_1 = acc;
                let __th_2 = xa_obj_wasm_global_get(xa_be_wasm_g_mvn(), __th_1);
                let __th_3 = xa_obj_wasm_i32_const(k, __th_2);
                let __th_4 = xa_obj_wasm_op(74, __th_3);
                let __th_5 = xa_obj_wasm_if(126, __th_4);
                let __th_6 = xa_obj_wasm_global_get(xa_be_wasm_g_mv(k), __th_5);
                let __th_7 = xa_obj_wasm_else(__th_6);
                let __th_8 = xa_obj_wasm_i64_const(7, __th_7);
                xa_obj_wasm_end(__th_8)
            }
        };
        xa_be_wasm_recv_extra(tail(dsts), al_wrap((k + 1)), fixed_n, fx, xa_be_wasm_set(nm, 126, fx, a1))
    }
}

/// Require explicit, fixed-arity returns; tail forwarding still uses the legacy result ABI.
pub fn xa_be_wasm_native_rets_p(blks: Val, i: Val, n: Val) -> Val {
    if (i >= xa_air_v_nblks(blks)) {
        true
    } else {
        let tm = xa_air_blk_term(xa_air_v_blk_at(blks, i));
        let op = xa_air_term_op(tm).to_string();
        if al_truthy(&((if (op == "ret") { (n == xa_list_len(xa_air_term_args(tm))) } else { (
                (op == "br") ||
                ((op == "jump") || ((op == "switch") || ((op == "trap") || (op == "unreachable"))))
            ) }))) {
            xa_be_wasm_native_rets_p(blks, al_wrap((i + 1)), n)
        } else {
            None
        }
    }
}

/// Plan stack pops in reverse order; also collect destinations that need nil padding.
pub fn xa_be_wasm_native_pops(vts: Val, ds: Val, acc: Val) -> Val {
    if vts.is_none() {
        cons(acc, ds)
    } else {
        xa_be_wasm_native_pops(tail(vts), (if ds.is_none() { None } else { tail(ds) }), cons(vec![head(vts), (if ds.is_none() { None } else { xa_air_v_dst_name(head(ds)) })], acc))
    }
}

/// Consume native results before any safepoint, rooting tagged results exactly as for single-result calls.
pub fn xa_be_wasm_native_recv(pops: Val, fx: Val, acc: Val) -> Val {
    if pops.is_none() {
        acc
    } else {
        let p = head(pops);
        xa_be_wasm_native_recv(tail(pops), fx, if (nth(1, p)).is_none() {
            xa_obj_wasm_drop(acc)
        } else {
            xa_be_wasm_set(nth(1, p), head(p), fx, acc)
        })
    }
}

/// Pad missing fixed results without reading or mutating the legacy multiple-value state.
pub fn xa_be_wasm_native_pad(ds: Val, k: Val, fx: Val, acc: Val) -> Val {
    if (ds.is_none() || (k > 7)) {
        acc
    } else {
        xa_be_wasm_native_pad(tail(ds), al_wrap((k + 1)), fx, xa_be_wasm_set(xa_air_v_dst_name(head(ds)), 126, fx, xa_obj_wasm_i64_const(7, acc)))
    }
}

/// Stash typed extra results into the legacy globals, leaving the primary result on the stack.
pub fn xa_be_wasm_native_to_mv(vts: Val, k: Val, acc: Val) -> Val {
    if (k <= 0) {
        acc
    } else {
        xa_be_wasm_native_to_mv(tail(vts), al_wrap((k - 1)), xa_obj_wasm_global_set(xa_be_wasm_g_mv(k), xa_be_wasm_conv(head(vts), 126, acc)))
    }
}

/// Bridge native results at legacy tail calls, closure thunks, and generated entry points.
pub fn xa_be_wasm_call_legacy(info: Val, acc: Val) -> Val {
    if (!(al_truthy(&(nth(4, info))))) {
        acc
    } else {
        let vts = xa_be_wasm_info_rvts(info);
        let n = xa_list_len(vts);
        let __th_1 = acc;
        let __th_2 = xa_be_wasm_native_to_mv(reverse(vts), al_wrap((n - 1)), __th_1);
        let __th_3 = xa_obj_wasm_i32_const(n, __th_2);
        xa_obj_wasm_global_set(xa_be_wasm_g_mvn(), __th_3)
    }
}

/// Actual Wasm result vector of a callable, including all fixed native results when enabled.
pub fn xa_be_wasm_info_rvts(info: Val) -> Val {
    if al_truthy(&(nth(4, info))) {
        xa_be_wasm_tys_to_vts(nth(2, info), None)
    } else {
        xa_be_wasm_res_vts(nth(2, info))
    }
}

/// Wasm param valtypes of a callable record.
pub fn xa_be_wasm_info_pvts(info: Val) -> Val {
    xa_be_wasm_tys_to_vts(nth(1, info), None)
}

/// Map a list of AIR types to valtypes.
pub fn xa_be_wasm_tys_to_vts(tys: Val, acc: Val) -> Val {
    if tys.is_none() {
        reverse(acc)
    } else {
        xa_be_wasm_tys_to_vts(tail(tys), cons(xa_be_wasm_vt(head(tys)), acc))
    }
}

/// Wasm primary result valtype of a callable record (nil when void).
pub fn xa_be_wasm_info_rvt(info: Val) -> Val {
    let rs = nth(2, info);
    if rs.is_none() {
        None
    } else {
        xa_be_wasm_vt(head(rs))
    }
}

/// Fixed result count of a callable record (nil when var-results).
pub fn xa_be_wasm_info_nres(info: Val) -> Val {
    if al_truthy(&(nth(3, info))) {
        None
    } else {
        xa_list_len(nth(2, info))
    }
}

/// Is runtime routine `nm` called with the variadic (argc, argv) ABI?
pub fn xa_be_wasm_variadic_p(nm: Val, mc: Val) -> Val {
    let info = xa_be_wasm_fn_info(nm, mc);
    if (!info.is_none()) {
        if al_truthy(&(xa_be_a64_rt_variadic_p(nm))) {
            (xa_list_len(nth(1, info)) == 2)
        } else {
            None
        }
    } else {
        None
    }
}

/// Emit a non-tail call to callable `nm` with operands `cargs` (variadic runtime ABI staged in frame slots).
/// Leaves the primary result on the stack; returns (acc mc pvt info).
pub fn xa_be_wasm_emit_call_core(nm: Val, cargs: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let info = xa_be_wasm_fn_info(nm, mc);
    if info.is_none() {
        panic!("{}", concat("unsupported on wasm32: call to unknown function ", nm.to_string()));
    } else if al_truthy(&(xa_be_wasm_variadic_p(nm, mc))) {
        let r = xa_be_wasm_stage(cargs, 0, fx, mc, acc);
        let a1 = {
            let __th_1 = head(r);
            let __th_2 = xa_obj_wasm_i64_const(xa_list_len(cargs), __th_1);
            let __th_3 = xa_be_wasm_argv32(fx, __th_2);
            let __th_4 = xa_obj_wasm_op(173, __th_3);
            xa_obj_wasm_call(nth(0, info), __th_4)
        };
        vec![xa_be_wasm_clear_stage(xa_list_len(cargs), fx, a1), tail(r), xa_be_wasm_info_rvt(info), info]
    } else {
        let pv = xa_be_wasm_info_pvts(info);
        let _ = if (!(xa_list_len(pv) == xa_list_len(cargs))) {
            panic!("{}", concat("xa-be-wasm: arity mismatch calling ", concat(nm.to_string(), concat(" from ", fx.get("name").to_string()))))
        } else {
            true
        };
        let r = xa_be_wasm_ops(cargs, pv, fx, mc, acc);
        vec![xa_obj_wasm_call(nth(0, info), head(r)), tail(r), xa_be_wasm_info_rvt(info), info]
    }
}

/// Lower call / call.u / call.rt: inline hot writable/nursery probes when eligible, else spill, call, receive, reload.
pub fn xa_be_wasm_emit_call(ins: Val, bi: Val, ii: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let inl = xa_be_wasm_emit_call_inline(ins, bi, fx, mc, acc);
    if (!inl.is_none()) {
        inl
    } else {
        let args = xa_air_inst_args(ins);
        let nm = xa_air_v_callee_name(args);
        let sp = xa_be_wasm_safepoint_p(ins, mc.get("nogc"));
        let xs = (if al_truthy(&(sp)) { xa_be_wasm_across(bi, ii, fx) } else { None });
        let a0 = xa_be_wasm_spill(xa_be_wasm_unsynced(bi, ii, xs, fx), fx, acc);
        let ds = xa_air_inst_dsts(ins);
        let info0 = xa_be_wasm_fn_info(nm, mc);
        let dsk = if ((!info0.is_none()) &&
                (!(al_truthy(&(nth(4, info0))))) &&
                (!xa_be_wasm_info_rvt(info0).is_none()) &&
                pairp(ds) &&
                tail(ds).is_none()) {
            xa_be_wasm_slot_of(xa_air_v_dst_name(head(ds)), fx)
        } else {
            None
        };
        let cr = xa_be_wasm_emit_call_core(nm, tail(args), fx, mc, xa_be_wasm_slot_pre(dsk, fx, a0));
        let info = nth(3, cr);
        let a1 = (if (!dsk.is_none()) { xa_be_wasm_set_pre(xa_air_v_dst_name(head(ds)), dsk, nth(2, cr), fx, nth(0, cr)) } else { (if al_truthy(&(nth(4, info))) { {
            let p = xa_be_wasm_native_pops(xa_be_wasm_info_rvts(info), ds, None);
            xa_be_wasm_native_pad(tail(p), xa_be_wasm_info_nres(info), fx, xa_be_wasm_native_recv(head(p), fx, nth(0, cr)))
        } } else { xa_be_wasm_recv(ds, nth(2, cr), None, fx, nth(0, cr)) }) });
        cons(xa_be_wasm_reload_at(bi, ii, xs, fx, a1), nth(1, cr))
    }
}

/// Push the closure-call operands (env, argv, argc, table index) for closure operand `clo` with staged args.
pub fn xa_be_wasm_clo_callee(clo: Val, argc: Val, tail_p: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let r = xa_be_wasm_op(clo, 126, None, fx, mc, acc);
    let ta = fx.get("ta");
    let a1 = xa_be_wasm_asm(
        head(r),
        ltee(ta),
        i64(7),
        op(131),
        i64(4),
        op(82),
        if_(64),
        call(nth(0, xa_be_wasm_fn_info("rt_err_notfn", mc))),
        unreach(),
        end(),
        lget(ta),
        xa_be_wasm_clo_argv(tail_p, fx),
        i32(argc),
        xa_be_wasm_load_clo_index(ta, fx, mc)
    );
    cons(a1, tail(r))
}

/// Tail calls use a dedicated handoff buffer; ordinary calls retain their counted shadow frame.
pub fn xa_be_wasm_clo_argv(tail_p: Val, fx: Val, acc: Val) -> Val {
    if al_truthy(&(tail_p)) {
        xa_be_wasm_addr32("rt_wasm_tail_argv", 0, acc)
    } else {
        xa_be_wasm_argv32(fx, acc)
    }
}

/// Lower call.clo / h.mv.call through the uniform closure signature.
pub fn xa_be_wasm_emit_call_clo(ins: Val, bi: Val, ii: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let args = xa_air_inst_args(ins);
    let cargs = tail(args);
    let ds = xa_air_inst_dsts(ins);
    let dsk = if (pairp(ds) && tail(ds).is_none()) {
        xa_be_wasm_slot_of(xa_air_v_dst_name(head(ds)), fx)
    } else {
        None
    };
    let xs = xa_be_wasm_across(bi, ii, fx);
    let a0 = xa_be_wasm_spill(xa_be_wasm_unsynced(bi, ii, xs, fx), fx, acc);
    let r1 = xa_be_wasm_stage(cargs, 0, fx, mc, a0);
    let r2 = xa_be_wasm_clo_callee(head(args), xa_list_len(cargs), None, fx, tail(r1), xa_be_wasm_slot_pre(dsk, fx, head(r1)));
    let a3 = xa_be_wasm_clear_stage(xa_list_len(cargs), fx, xa_obj_wasm_call_indirect(xa_be_wasm_clo_type(), head(r2)));
    let a4 = if (!dsk.is_none()) {
        xa_be_wasm_set_pre(xa_air_v_dst_name(head(ds)), dsk, 126, fx, a3)
    } else {
        xa_be_wasm_recv(ds, 126, None, fx, a3)
    };
    cons(xa_be_wasm_reload_at(bi, ii, xs, fx, a4), tail(r2))
}

/// Lower l.alloc: outlined bump fast path via `__wasm_alloc_hdr` (empty live-set) or `__wasm_try_alloc`, storing hdr.
/// Writes directly to `dn`'s i64 local when non-slot-resident to avoid redundant `tb -> dn` copies.
pub fn xa_be_wasm_emit_alloc(ins: Val, bi: Val, ii: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let args = xa_air_inst_args(ins);
    let op_n = nth(0, args);
    let op_h = nth(1, args);
    let dn = xa_air_v_dst_name(head(xa_air_inst_dsts(ins)));
    let xs = xa_be_wasm_across(bi, ii, fx);
    let ta = fx.get("ta");
    let tb = fx.get("tb");
    let sk = xa_be_wasm_slot_of(dn, fx);
    let direct_p = (sk.is_none() && (xa_be_wasm_lvt(dn, fx) == 126));
    let dl = (if al_truthy(&(direct_p)) { fx.get("loc").get(dn) } else { tb });
    let imm_p = xa_be_wasm_alloc_imm_p(op_n);
    let try_info = xa_be_wasm_fn_info("__wasm_try_alloc", mc);
    let hdr_info = xa_be_wasm_fn_info("__wasm_alloc_hdr", mc);
    let slow_idx = nth(0, xa_be_wasm_fn_info("rt_alloc_slow", mc));
    if (al_truthy(&(imm_p)) &&
        al_eq(xa_air_v_op_tag(op_h), sym("imm-i")) &&
        (!(al_truthy(&(xa_be_wasm_any_local_val_p(xs, fx))))) &&
        (!hdr_info.is_none())) {
        let sz = xa_be_wasm_align(xa_air_v_op_arg1(op_n), 8);
        let r1 = xa_be_wasm_op(op_h, 126, None, fx, mc, xa_obj_wasm_i64_const(sz, xa_be_wasm_slot_pre(sk, fx, acc)));
        cons(xa_be_wasm_set_pre(dn, sk, 126, fx, xa_obj_wasm_call(nth(0, hdr_info), head(r1))), tail(r1))
    } else {
        let r0 = if al_truthy(&(imm_p)) {
            {
                let sz = xa_be_wasm_align(xa_air_v_op_arg1(op_n), 8);
                if (!try_info.is_none()) {
                    cons(
                        xa_be_wasm_asm(
                            acc,
                            i64(sz),
                            call(nth(0, try_info)),
                            ltee(dl),
                            op(80),
                            if_(64),
                            xa_be_wasm_spill(xa_be_wasm_unsynced(bi, ii, xs, fx), fx),
                            i64(sz),
                            call(slow_idx),
                            lset(dl),
                            xa_be_wasm_reload_at(bi, ii, xs, fx),
                            end(),
                            lget(dl),
                            op(167)
                        ),
                        mc
                    )
                } else {
                    cons(
                        xa_be_wasm_asm(
                            acc,
                            gget(xa_be_wasm_g_hp()),
                            i64(sz),
                            op(124),
                            ltee(ta),
                            gget(xa_be_wasm_g_hl()),
                            op(88),
                            gget(xa_be_wasm_g_gc_stress()),
                            op(69),
                            op(113),
                            if_(126),
                            gget(xa_be_wasm_g_hp()),
                            lget(ta),
                            gset(xa_be_wasm_g_hp()),
                            else_(),
                            xa_be_wasm_spill(xa_be_wasm_unsynced(bi, ii, xs, fx), fx),
                            i64(sz),
                            call(slow_idx),
                            xa_be_wasm_reload_at(bi, ii, xs, fx),
                            end(),
                            ltee(dl),
                            op(167)
                        ),
                        mc
                    )
                }
            }
        } else {
            {
                let a1 = xa_be_wasm_spill(xa_be_wasm_unsynced(bi, ii, xs, fx), fx, acc);
                let r = xa_be_wasm_op(op_n, 126, None, fx, mc, a1);
                cons(
                    xa_be_wasm_asm(
                        xa_be_wasm_reload_at(bi, ii, xs, fx, xa_obj_wasm_call(nth(0, xa_be_wasm_fn_info("rt_alloc", mc)), head(r))),
                        ltee(dl),
                        op(167)
                    ),
                    tail(r)
                )
            }
        };
        let r3 = xa_be_wasm_op(op_h, 126, None, fx, tail(r0), head(r0));
        let a4 = xa_obj_wasm_mem(55, 3, 0, head(r3));
        cons(
            (if al_truthy(&(direct_p)) { a4 } else { xa_be_wasm_set_from_local(dn, dl, fx, a4) }),
            tail(r3)
        )
    }
}

/// Lower l.alloc.fill N HDR v: allocate through rt_alloc, store the header, then fill and barrier via rt_wasm_alloc_fill.
pub fn xa_be_wasm_emit_alloc_fill(ins: Val, bi: Val, ii: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let args = xa_air_inst_args(ins);
    let op_n = nth(0, args);
    let op_h = nth(1, args);
    let op_v = nth(2, args);
    let xs = xa_be_wasm_across(bi, ii, fx);
    let tb = fx.get("tb");
    let vfill = if al_eq(xa_air_v_op_tag(op_v), sym("var")) {
        xa_be_wasm_val_p(xa_air_v_op_arg1(op_v), fx.get("lvtbl"))
    } else {
        None
    };
    let wbs = if (al_eq(xa_air_v_op_tag(op_h), sym("imm-i")) && (al_mod(xa_air_v_op_arg1(op_h), 256) == 104)) {
        16
    } else {
        8
    };
    let a1 = xa_be_wasm_spill(xa_be_wasm_unsynced(bi, ii, xs, fx), fx, acc);
    let r1 = xa_be_wasm_op(op_n, 126, None, fx, mc, a1);
    let a2 = {
        let __th_1 = head(r1);
        let __th_2 = xa_obj_wasm_call(nth(0, xa_be_wasm_fn_info("rt_alloc", mc)), __th_1);
        let __th_3 = xa_be_wasm_reload_at(bi, ii, xs, fx, __th_2);
        let __th_4 = xa_obj_wasm_local_tee(tb, __th_3);
        xa_obj_wasm_op(167, __th_4)
    };
    let r2 = xa_be_wasm_op(op_h, 126, None, fx, tail(r1), a2);
    let a3 = xa_obj_wasm_local_get(tb, xa_obj_wasm_mem(55, 3, 0, head(r2)));
    let r3 = xa_be_wasm_op(op_n, 126, None, fx, tail(r2), a3);
    let r4 = xa_be_wasm_op(op_v, 126, vfill, fx, tail(r3), head(r3));
    let a5 = {
        let __th_1 = head(r4);
        let __th_2 = xa_obj_wasm_i64_const(wbs, __th_1);
        let __th_3 = xa_obj_wasm_i64_const((if al_truthy(&(vfill)) { 1 } else { 0 }), __th_2);
        xa_obj_wasm_call(nth(0, xa_be_wasm_fn_info("rt_wasm_alloc_fill", tail(r4))), __th_3)
    };
    cons(
        xa_be_wasm_set_from_local(xa_air_v_dst_name(head(xa_air_inst_dsts(ins))), tb, fx, a5),
        tail(r4)
    )
}

/// Lower h.clo.new: static closure for capture-free functions, else rt_alloc_clo + capture stores with barriers.
pub fn xa_be_wasm_emit_clo_new(ins: Val, bi: Val, ii: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let args = xa_air_inst_args(ins);
    let fname = xa_air_v_callee_name(args);
    let envs = tail(args);
    let dname = xa_air_v_dst_name(head(xa_air_inst_dsts(ins)));
    if envs.is_none() {
        let clbl = xa_be_a64_clo_lbl(fname, fx.get("flm"));
        if clbl.is_none() {
            panic!("{}", concat("unsupported on wasm32: unknown builtin closure ", fname.to_string()));
        } else {
            let sk = xa_be_wasm_slot_of(dname, fx);
            cons(
                xa_be_wasm_set_pre(dname, sk, 126, fx, xa_be_wasm_addr64(clbl, 4, xa_be_wasm_slot_pre(sk, fx, acc))),
                mc
            )
        }
    } else {
        let nenv = xa_list_len(envs);
        let h = fx.get("flm").get(fname);
        let arity = (if h.is_none() { 0 } else { nth(2, h) });
        let tnm = if ((!((xa_be_wasm_fn_info(fname, mc)).is_none())) || h.is_none()) {
            fname
        } else {
            xa_be_wasm_code_lbl_name(nth(0, h), mc)
        };
        let tfnm = (if tnm.is_none() { fname } else { tnm });
        let xs = xa_be_wasm_across(bi, ii, fx);
        let tb = fx.get("tb");
        let a1 = {
            let __th_1 = acc;
            let __th_2 = xa_be_wasm_spill(xa_be_wasm_unsynced(bi, ii, xs, fx), fx, __th_1);
            let __th_3 = cons(vec![sym("tslot"), tfnm], __th_2);
            let __th_4 = xa_obj_wasm_i64_const(arity, __th_3);
            let __th_5 = xa_obj_wasm_i64_const(nenv, __th_4);
            let __th_6 = xa_obj_wasm_i64_const(7, __th_5);
            let __th_7 = xa_obj_wasm_call(nth(0, xa_be_wasm_fn_info("rt_alloc_clo", mc)), __th_6);
            let __th_8 = xa_be_wasm_reload_at(bi, ii, xs, fx, __th_7);
            xa_obj_wasm_local_set(tb, __th_8)
        };
        let r = xa_be_wasm_clo_fill(envs, 0, fx, mc, a1);
        cons(xa_be_wasm_set_from_local(dname, tb, fx, head(r)), tail(r))
    }
}

/// Store closure captures at tagged offset 36+8i through `rt_rem_slot` (which stores and records 2-gen/arena barriers).
pub fn xa_be_wasm_clo_fill(envs: Val, i: Val, fx: Val, mc: Val, acc: Val) -> Val {
    if envs.is_none() {
        cons(acc, mc)
    } else {
        let tb = fx.get("tb");
        let off = al_wrap((36 + al_wrap((8 * i))));
        let a0 = {
            let __th_1 = acc;
            let __th_2 = xa_obj_wasm_local_get(tb, __th_1);
            let __th_3 = xa_obj_wasm_i64_const(off, __th_2);
            xa_obj_wasm_op(124, __th_3)
        };
        let r = xa_be_wasm_op(head(envs), 126, None, fx, mc, a0);
        let a2 = xa_obj_wasm_call(nth(0, xa_be_wasm_fn_info("rt_rem_slot", mc)), head(r));
        xa_be_wasm_clo_fill(tail(envs), al_wrap((i + 1)), fx, tail(r), a2)
    }
}

/// Push both operands of a binary op converted to valtype vt.
pub fn xa_be_wasm_op2(args: Val, vt: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let r0 = xa_be_wasm_op(nth(0, args), vt, None, fx, mc, acc);
    xa_be_wasm_op(nth(1, args), vt, None, fx, tail(r0), head(r0))
}

/// Lower a two-operand integer ALU op (delegates to `xa-be-wasm-push-alu` for `& 0xffffffff` and `+/- 0` peepholes).
pub fn xa_be_wasm_alu(ins: Val, op64: Val, op32: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let dn = xa_air_v_dst_name(head(xa_air_inst_dsts(ins)));
    let sk = xa_be_wasm_slot_of(dn, fx);
    let r = xa_be_wasm_push_alu(ins, op64, op32, fx, mc, xa_be_wasm_slot_pre(sk, fx, acc));
    cons(xa_be_wasm_set_pre(dn, sk, nth(2, r), fx, nth(0, r)), nth(1, r))
}

/// Operand valtype used for an integer compare (i32 when an operand is a b1 value).
pub fn xa_be_wasm_cmp_vt(args: Val, fx: Val) -> Val {
    let a = nth(0, args);
    let b = nth(1, args);
    if ((al_eq(xa_air_v_op_tag(a), sym("var")) && (xa_be_wasm_lvt(xa_air_v_op_arg1(a), fx) == 127)) ||
        (al_eq(xa_air_v_op_tag(b), sym("var")) && (xa_be_wasm_lvt(xa_air_v_op_arg1(b), fx) == 127))) {
        127
    } else {
        126
    }
}

/// Lower an integer compare producing b1 (uses `xa-be-wasm-push-cmp` for 1-byte `i64.eqz`/`i32.eqz`).
pub fn xa_be_wasm_cmp(ins: Val, op64: Val, op32: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let r = xa_be_wasm_push_cmp(xa_air_inst_op(ins).to_string(), xa_air_inst_args(ins), None, fx, mc, acc);
    let dn = xa_air_v_dst_name(head(xa_air_inst_dsts(ins)));
    cons(xa_be_wasm_set(dn, 127, fx, head(r)), tail(r))
}

/// Lower l.shl/l.shr/l.sar with the AArch64 kit's narrow-type semantics (pre-extend for right shifts, re-wrap).
pub fn xa_be_wasm_shift(ins: Val, kind: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let args = xa_air_inst_args(ins);
    let d = head(xa_air_inst_dsts(ins));
    let dn = xa_air_v_dst_name(d);
    let sk = xa_be_wasm_slot_of(dn, fx);
    let dt = xa_be_wasm_tyname(xa_air_v_dst_type(d));
    let r0 = xa_be_wasm_op(nth(0, args), 126, None, fx, mc, xa_be_wasm_slot_pre(sk, fx, acc));
    let zm = xa_be_wasm_zmask(dt);
    let a1 = (if ((kind == "shr") && (!zm.is_none())) { cons(131, xa_obj_wasm_i64_const(zm, head(r0))) } else { (if ((kind == "sar") && (!zm.is_none())) { xa_be_wasm_wrap(dt, head(r0)) } else { head(r0) }) });
    let r1 = xa_be_wasm_op(nth(1, args), 126, None, fx, tail(r0), a1);
    let opc = (if (kind == "shl") { 134 } else { (if (kind == "shr") { 136 } else { 135 }) });
    cons(xa_be_wasm_set_pre(dn, sk, 126, fx, xa_be_wasm_wrap(dt, cons(opc, head(r1)))), tail(r1))
}

/// Lower l.mul.ovf through fast constant-range, power-of-two, and squaring overflow paths.
pub fn xa_be_wasm_mul_ovf(ins: Val, fx: Val, mc: Val, acc: Val) -> Val {
    xa_be_wasm_mul_ovf_fast(ins, fx, mc, acc)
}

/// Lower overflow-checked and carry ops producing (result, flag) via constant-RHS and zero-temp fast paths.
pub fn xa_be_wasm_ovf(ins: Val, kind: Val, fx: Val, mc: Val, acc: Val) -> Val {
    xa_be_wasm_ovf_fast(ins, kind, fx, mc, acc)
}

/// Lower l.sdiv/l.udiv/l.srem/l.urem via compact constant-divisor fast path or outlined stubs.
pub fn xa_be_wasm_divrem(ins: Val, kind: Val, fx: Val, mc: Val, acc: Val) -> Val {
    xa_be_wasm_divrem_diet(ins, kind, fx, mc, acc)
}

/// Inline fallback for l.sdiv/l.udiv/l.srem/l.urem when outlined stubs are absent (unit fixtures).
pub fn xa_be_wasm_divrem_fallback(ins: Val, kind: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let args = xa_air_inst_args(ins);
    let d = head(xa_air_inst_dsts(ins));
    let dt = xa_be_wasm_tyname(xa_air_v_dst_type(d));
    let zm = xa_be_wasm_zmask(dt);
    let unsigned = ((kind == "udiv") || (kind == "urem"));
    let ta = fx.get("ta");
    let tb = fx.get("tb");
    let r0 = xa_be_wasm_op(nth(0, args), 126, None, fx, mc, acc);
    let a0 = xa_obj_wasm_local_set(ta, xa_be_wasm_divrem_norm(unsigned, dt, zm, head(r0)));
    let r1 = xa_be_wasm_op(nth(1, args), 126, None, fx, tail(r0), a0);
    let a1 = xa_obj_wasm_local_set(tb, xa_be_wasm_divrem_norm(unsigned, dt, zm, head(r1)));
    let a2 = xa_be_wasm_asm(
        a1,
        lget(tb),
        op(80),
        if_(64),
        call(nth(0, xa_be_wasm_fn_info("rt_div_zero", mc))),
        unreach(),
        end()
    );
    let a3 = xa_be_wasm_str_case(
        kind,
        "udiv"(xa_be_wasm_asm(a2, lget(ta), lget(tb), op(128))),
        "urem"(xa_be_wasm_asm(a2, lget(ta), lget(tb), op(130))),
        else_(
            xa_be_wasm_asm(
                a2,
                lget(tb),
                i64(-1),
                op(81),
                if_(126),
                i64(0),
                lget(ta),
                op(125),
                xa_be_wasm_sdiv_m1_fix(kind),
                else_(),
                lget(ta),
                lget(tb),
                op((if (kind == "sdiv") { 127 } else { 129 })),
                end()
            )
        )
    );
    cons(xa_be_wasm_set(xa_air_v_dst_name(d), 126, fx, xa_be_wasm_wrap(dt, a3)), tail(r1))
}

/// For srem by -1 the result is 0: replace the negation result with 0 (sdiv keeps 0 - a, wrapping MIN).
pub fn xa_be_wasm_sdiv_m1_fix(kind: Val, acc: Val) -> Val {
    if (kind == "srem") {
        xa_obj_wasm_i64_const(0, xa_obj_wasm_drop(acc))
    } else {
        acc
    }
}

/// Lower a float binary op on f64 or f32 by destination type.
pub fn xa_be_wasm_fbin(ins: Val, o64: Val, o32: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let d = head(xa_air_inst_dsts(ins));
    let f32p = (xa_be_wasm_tyname(xa_air_v_dst_type(d)) == "f32");
    let vt = (if al_truthy(&(f32p)) { 125 } else { 124 });
    let r = xa_be_wasm_op2(xa_air_inst_args(ins), vt, fx, mc, acc);
    cons(
        xa_be_wasm_set(xa_air_v_dst_name(d), vt, fx, cons((if al_truthy(&(f32p)) { o32 } else { o64 }), head(r))),
        tail(r)
    )
}

/// Lower l.fmin / l.fmax (exact `(a < b) ? a : b` / `(a > b) ? a : b`) as `select a b (f64.lt|f64.gt a b)`: the
/// ordered compare is false on NaN, so NaN and equal (signed-zero) operands pick `b` as on x86-64 and AArch64 (never
/// the NaN-propagating, zero-ordering `f64.min` / `f64.max`).
pub fn xa_be_wasm_fminmax(ins: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let args = xa_air_inst_args(ins);
    let d = head(xa_air_inst_dsts(ins));
    let tf = fx.get("tf");
    let tf2 = fx.get("tf2");
    let r0 = xa_be_wasm_op(nth(0, args), 124, None, fx, mc, acc);
    let a0 = xa_obj_wasm_local_set(tf, head(r0));
    let r1 = xa_be_wasm_op(nth(1, args), 124, None, fx, tail(r0), a0);
    let a1 = xa_obj_wasm_local_set(tf2, head(r1));
    let ab = xa_obj_wasm_local_get(tf2, xa_obj_wasm_local_get(tf, a1));
    let cmp = cons(
        (if (xa_air_inst_op(ins).to_string() == "l.fmin") { 99 } else { 100 }),
        xa_obj_wasm_local_get(tf2, xa_obj_wasm_local_get(tf, ab))
    );
    cons(xa_be_wasm_set(xa_air_v_dst_name(d), 124, fx, xa_obj_wasm_select(cmp)), tail(r1))
}

/// Lower l.fcmp (pred a b) producing b1 (delegates to stack-direct `xa-be-wasm-fcmp-diet`).
pub fn xa_be_wasm_fcmp(ins: Val, fx: Val, mc: Val, acc: Val) -> Val {
    xa_be_wasm_fcmp_diet(ins, fx, mc, acc)
}

/// AIR type name of an operand (vars from the value table, immediates by tag).
pub fn xa_be_wasm_opty(op: Val, fx: Val) -> Val {
    if al_eq(xa_air_v_op_tag(op), sym("var")) {
        xa_be_wasm_vty(xa_air_v_op_arg1(op), fx.get("valtbl"))
    } else {
        xa_be_wasm_tyname(xa_air_v_op_type(op, None))
    }
}

/// Lower a plain move-like op (val.bits, ptr<->i64, refine, fix.word with tag0) into the destination.
pub fn xa_be_wasm_move(ins: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let d = head(xa_air_inst_dsts(ins));
    let dn = xa_air_v_dst_name(d);
    let sk = xa_be_wasm_slot_of(dn, fx);
    let vt = xa_be_wasm_lvt(dn, fx);
    let r = xa_be_wasm_op(head(xa_air_inst_args(ins)), vt, None, fx, mc, xa_be_wasm_slot_pre(sk, fx, acc));
    cons(xa_be_wasm_set_pre(dn, sk, vt, fx, head(r)), tail(r))
}

/// Name of the specialized 1-arg 64-bit load helper for constant offset `k`, or nil.
pub fn xa_be_wasm_ld64_off_stub(k: Val) -> Val {
    if (k == 0) {
        "__wasm_ld64"
    } else if (k == -5) {
        "__wasm_ld64_m5"
    } else if (k == 3) {
        "__wasm_ld64_3"
    } else if (k == 6) {
        "__wasm_ld64_6"
    } else if (k == 7) {
        "__wasm_ld64_7"
    } else if (k == 8) {
        "__wasm_ld64_8"
    } else if (k == 11) {
        "__wasm_ld64_11"
    } else if (k == 14) {
        "__wasm_ld64_14"
    } else if (k == 15) {
        "__wasm_ld64_15"
    } else if (k == 16) {
        "__wasm_ld64_16"
    } else if (k == 19) {
        "__wasm_ld64_19"
    } else if (k == 24) {
        "__wasm_ld64_24"
    } else if (k == 27) {
        "__wasm_ld64_27"
    } else {
        None
    }
}

/// Name of the specialized 2-arg 64-bit store helper for constant offset `k`, or nil.
pub fn xa_be_wasm_st64_off_stub(k: Val) -> Val {
    if (k == 0) {
        "__wasm_st64"
    } else if (k == 8) {
        "__wasm_st64_8"
    } else if (k == 16) {
        "__wasm_st64_16"
    } else if (k == 24) {
        "__wasm_st64_24"
    } else if (k == 32) {
        "__wasm_st64_32"
    } else {
        None
    }
}

/// Lower l.load family: (type T) base off. Outlines 64-bit and i8 loads to low-index helpers.
pub fn xa_be_wasm_emit_load(ins: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let args = xa_air_inst_args(ins);
    let ty = xa_be_wasm_imm_type(args);
    let rest = (if ty.is_none() { args } else { tail(args) });
    let d = head(xa_air_inst_dsts(ins));
    let dn = xa_air_v_dst_name(d);
    let sk = xa_be_wasm_slot_of(dn, fx);
    let a0 = xa_be_wasm_slot_pre(sk, fx, acc);
    let mty = (if ty.is_none() { xa_be_wasm_tyname(xa_air_v_dst_type(d)) } else { ty });
    let off = (if pairp(tail(rest)) { nth(1, rest) } else { vec![sym("imm-i"), 0] });
    let ld_info = xa_be_wasm_fn_info("__wasm_ld64_o", mc);
    let ld8_info = xa_be_wasm_fn_info("__wasm_ld8_o", mc);
    let chk_p = (!((xa_be_wasm_fn_info("__wasm_chk8", mc)).is_none()));
    if ((!ld_info.is_none()) && (xa_be_wasm_mem_vt(mty) == 126) && (xa_be_wasm_mem_width(mty) == 8)) {
        let spec = if al_eq(xa_air_v_op_tag(off), sym("imm-i")) {
            xa_be_wasm_ld64_off_stub(xa_air_v_op_arg1(off))
        } else {
            None
        };
        let r0 = xa_be_wasm_op(nth(0, rest), 126, None, fx, mc, a0);
        if (!spec.is_none()) {
            cons(
                xa_be_wasm_set_pre(dn, sk, 126, fx, xa_obj_wasm_call(xa_be_wasm_fidx(spec, tail(r0)), head(r0))),
                tail(r0)
            )
        } else {
            let r1 = xa_be_wasm_op(off, 126, None, fx, tail(r0), head(r0));
            cons(xa_be_wasm_set_pre(dn, sk, 126, fx, xa_obj_wasm_call(nth(0, ld_info), head(r1))), tail(r1))
        }
    } else if ((!ld8_info.is_none()) && (mty == "i8")) {
        let r0 = xa_be_wasm_op(nth(0, rest), 126, None, fx, mc, a0);
        if (al_eq(xa_air_v_op_tag(off), sym("imm-i")) && (xa_air_v_op_arg1(off) == 0)) {
            cons(
                xa_be_wasm_set_pre(
                    dn,
                    sk,
                    126,
                    fx,
                    xa_obj_wasm_call(xa_be_wasm_fidx("__wasm_ld8", tail(r0)), head(r0))
                ),
                tail(r0)
            )
        } else {
            let r1 = xa_be_wasm_op(off, 126, None, fx, tail(r0), head(r0));
            cons(xa_be_wasm_set_pre(dn, sk, 126, fx, xa_obj_wasm_call(nth(0, ld8_info), head(r1))), tail(r1))
        }
    } else if ((!((xa_be_wasm_fn_info("__wasm_ld32_o", mc)).is_none())) && (mty == "i32")) {
        let r0 = xa_be_wasm_op(nth(0, rest), 126, None, fx, mc, a0);
        if (al_eq(xa_air_v_op_tag(off), sym("imm-i")) && (xa_air_v_op_arg1(off) == 0)) {
            cons(
                xa_be_wasm_set_pre(
                    dn,
                    sk,
                    126,
                    fx,
                    xa_obj_wasm_call(xa_be_wasm_fidx("__wasm_ld32", tail(r0)), head(r0))
                ),
                tail(r0)
            )
        } else {
            let r1 = xa_be_wasm_op(off, 126, None, fx, tail(r0), head(r0));
            cons(
                xa_be_wasm_set_pre(
                    dn,
                    sk,
                    126,
                    fx,
                    xa_obj_wasm_call(xa_be_wasm_fidx("__wasm_ld32_o", tail(r1)), head(r1))
                ),
                tail(r1)
            )
        }
    } else if al_truthy(&(chk_p)) {
        let r = xa_be_wasm_addr(nth(0, rest), off, xa_be_wasm_mem_width(mty), fx, mc, a0);
        cons(
            xa_be_wasm_set_pre(dn, sk, xa_be_wasm_mem_vt(mty), fx, xa_be_wasm_load_ty(mty, head(r))),
            tail(r)
        )
    } else {
        let r = xa_be_wasm_addr_b(nth(0, rest), off, xa_be_wasm_mem_width(mty), fx, mc, a0);
        cons(
            xa_be_wasm_set_pre(
                dn,
                sk,
                xa_be_wasm_mem_vt(mty),
                fx,
                xa_be_wasm_load_ty_o(mty, xa_be_wasm_moff(off), head(r))
            ),
            tail(r)
        )
    }
}

/// Lower l.store family: (type T) base off val. Outlines 64-bit and i8 stores to low-index helpers.
pub fn xa_be_wasm_emit_store(ins: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let args = xa_air_inst_args(ins);
    let ty = xa_be_wasm_imm_type(args);
    let rest = (if ty.is_none() { args } else { tail(args) });
    let off = nth(1, rest);
    let vop = nth(2, rest);
    let mty = (if ty.is_none() { xa_be_wasm_opty(vop, fx) } else { ty });
    let st_info = xa_be_wasm_fn_info("__wasm_st64_o", mc);
    let st8_info = xa_be_wasm_fn_info("__wasm_st8_o", mc);
    let chk_p = (!((xa_be_wasm_fn_info("__wasm_chk8", mc)).is_none()));
    if ((!st_info.is_none()) && (xa_be_wasm_mem_vt(mty) == 126) && (xa_be_wasm_mem_width(mty) == 8)) {
        let spec = if al_eq(xa_air_v_op_tag(off), sym("imm-i")) {
            xa_be_wasm_st64_off_stub(xa_air_v_op_arg1(off))
        } else {
            None
        };
        let r0 = xa_be_wasm_op(nth(0, rest), 126, None, fx, mc, acc);
        if (!spec.is_none()) {
            let r1 = xa_be_wasm_op(vop, 126, None, fx, tail(r0), head(r0));
            cons(xa_obj_wasm_call(xa_be_wasm_fidx(spec, tail(r1)), head(r1)), tail(r1))
        } else {
            let r1 = xa_be_wasm_op(off, 126, None, fx, tail(r0), head(r0));
            let r2 = xa_be_wasm_op(vop, 126, None, fx, tail(r1), head(r1));
            cons(xa_obj_wasm_call(nth(0, st_info), head(r2)), tail(r2))
        }
    } else if ((!st8_info.is_none()) && (mty == "i8")) {
        let r0 = xa_be_wasm_op(nth(0, rest), 126, None, fx, mc, acc);
        if (al_eq(xa_air_v_op_tag(off), sym("imm-i")) && (xa_air_v_op_arg1(off) == 0)) {
            let r1 = xa_be_wasm_op(vop, 126, None, fx, tail(r0), head(r0));
            cons(xa_obj_wasm_call(xa_be_wasm_fidx("__wasm_st8", tail(r1)), head(r1)), tail(r1))
        } else {
            let r1 = xa_be_wasm_op(off, 126, None, fx, tail(r0), head(r0));
            let r2 = xa_be_wasm_op(vop, 126, None, fx, tail(r1), head(r1));
            cons(xa_obj_wasm_call(nth(0, st8_info), head(r2)), tail(r2))
        }
    } else if ((!((xa_be_wasm_fn_info("__wasm_st32_o", mc)).is_none())) && (mty == "i32")) {
        let r0 = xa_be_wasm_op(nth(0, rest), 126, None, fx, mc, acc);
        if (al_eq(xa_air_v_op_tag(off), sym("imm-i")) && (xa_air_v_op_arg1(off) == 0)) {
            let r1 = xa_be_wasm_op(vop, 126, None, fx, tail(r0), head(r0));
            cons(xa_obj_wasm_call(xa_be_wasm_fidx("__wasm_st32", tail(r1)), head(r1)), tail(r1))
        } else {
            let r1 = xa_be_wasm_op(off, 126, None, fx, tail(r0), head(r0));
            let r2 = xa_be_wasm_op(vop, 126, None, fx, tail(r1), head(r1));
            cons(xa_obj_wasm_call(xa_be_wasm_fidx("__wasm_st32_o", tail(r2)), head(r2)), tail(r2))
        }
    } else if al_truthy(&(chk_p)) {
        let r0 = xa_be_wasm_addr(nth(0, rest), off, xa_be_wasm_mem_width(mty), fx, mc, acc);
        let r1 = xa_be_wasm_op(vop, xa_be_wasm_mem_vt(mty), None, fx, tail(r0), head(r0));
        cons(xa_be_wasm_store_ty(mty, head(r1)), tail(r1))
    } else {
        let r0 = xa_be_wasm_addr_b(nth(0, rest), off, xa_be_wasm_mem_width(mty), fx, mc, acc);
        let r1 = xa_be_wasm_op(vop, xa_be_wasm_mem_vt(mty), None, fx, tail(r0), head(r0));
        cons(xa_be_wasm_store_ty_o(mty, xa_be_wasm_moff(off), head(r1)), tail(r1))
    }
}

/// Lower l.loadx: (type T) base idx scale off (delegates to outlined `x8`/`x4` stubs when available).
pub fn xa_be_wasm_emit_loadx(ins: Val, fx: Val, mc: Val, acc: Val) -> Val {
    xa_be_wasm_emit_loadx_diet(ins, fx, mc, acc)
}

/// Lower l.storex: (type T) base idx scale off val (delegates to outlined `x8`/`x4` stubs when available).
pub fn xa_be_wasm_emit_storex(ins: Val, fx: Val, mc: Val, acc: Val) -> Val {
    xa_be_wasm_emit_storex_diet(ins, fx, mc, acc)
}

/// Lower l.store.wb obj off v: single `rt_rem_slot` call (performs the store and records 2-gen/arena barriers).
pub fn xa_be_wasm_emit_store_wb(ins: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let args = xa_air_inst_args(ins);
    let obj = nth(0, args);
    let off = nth(1, args);
    let v = nth(2, args);
    let r0 = xa_be_wasm_op(obj, 126, None, fx, mc, acc);
    let r1 = if (al_eq(xa_air_v_op_tag(off), sym("imm-i")) && (xa_air_v_op_arg1(off) == 0)) {
        r0
    } else {
        {
            let ro = xa_be_wasm_op(off, 126, None, fx, tail(r0), head(r0));
            cons(cons(124, head(ro)), tail(ro))
        }
    };
    let r2 = xa_be_wasm_op(v, 126, None, fx, tail(r1), head(r1));
    cons(xa_obj_wasm_call(nth(0, xa_be_wasm_fn_info("rt_rem_slot", tail(r2))), head(r2)), tail(r2))
}

/// Push the i32 address of a TC slot (+ optional index*8, bounds-checked when dynamic).
pub fn xa_be_wasm_tc_addr(sname: Val, idx: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let sinfo = xa_air_tc_slot_info(sname);
    let _ = if sinfo.is_none() {
        panic!("{}", concat("unsupported on wasm32: unknown TC slot ", sname.to_string()))
    } else {
        true
    };
    let off = (xa_be_wasm_tc_base() + nth(0, sinfo));
    if idx.is_none() {
        cons(xa_obj_wasm_i32_const(off, acc), mc)
    } else if al_eq(xa_air_v_op_tag(idx), sym("imm-i")) {
        cons(xa_obj_wasm_i32_const((off + (8 * xa_air_v_op_arg1(idx))), acc), mc)
    } else {
        let r = xa_be_wasm_op(idx, 126, None, fx, mc, xa_obj_wasm_i64_const(off, acc));
        cons(
            xa_be_wasm_chk_addr(8, fx, tail(r), cons(124, cons(134, xa_obj_wasm_i64_const(3, head(r))))),
            tail(r)
        )
    }
}

/// Lower l.tc.load: [(type T)] slot [idx] (folds fixed `base` = 4096 and Wasm32 `sandbox` = 0).
pub fn xa_be_wasm_emit_tc_load(ins: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let args = xa_air_inst_args(ins);
    let ty = xa_be_wasm_imm_type(args);
    let rem = (if ty.is_none() { args } else { tail(args) });
    let d = head(xa_air_inst_dsts(ins));
    let sn = xa_air_v_tc_slot_name(head(rem));
    let has_idx = pairp(tail(rem));
    let mty = (if al_truthy(&(xa_air_v_float_type_p(xa_air_v_dst_type(d)))) { "f64" } else { "i64" });
    if ((!al_truthy(&(has_idx))) && (sn == "base")) {
        cons(
            xa_be_wasm_set(xa_air_v_dst_name(d), 126, fx, xa_obj_wasm_i64_const(xa_be_wasm_tc_base(), acc)),
            mc
        )
    } else if ((!al_truthy(&(has_idx))) && (sn == "sandbox")) {
        cons(xa_be_wasm_set(xa_air_v_dst_name(d), 126, fx, xa_obj_wasm_i64_const(0, acc)), mc)
    } else {
        let r = xa_be_wasm_tc_addr(sn, (if al_truthy(&(has_idx)) { nth(1, rem) } else { None }), fx, mc, acc);
        cons(
            xa_be_wasm_set(xa_air_v_dst_name(d), xa_be_wasm_mem_vt(mty), fx, xa_be_wasm_load_ty(mty, head(r))),
            tail(r)
        )
    }
}

/// Lower l.tc.store: [(type T)] slot [idx] value.
pub fn xa_be_wasm_emit_tc_store(ins: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let args = xa_air_inst_args(ins);
    let ty = xa_be_wasm_imm_type(args);
    let rem = (if ty.is_none() { args } else { tail(args) });
    let n = xa_list_len(rem);
    let mty0 = (if ty.is_none() { "i64" } else { ty });
    let mty = (if (mty0 == "f64") { "f64" } else { "i64" });
    let r0 = xa_be_wasm_tc_addr(xa_air_v_tc_slot_name(head(rem)), (if (n == 3) { nth(1, rem) } else { None }), fx, mc, acc);
    let r1 = xa_be_wasm_op(nth(al_wrap((n - 1)), rem), xa_be_wasm_mem_vt(mty), None, fx, tail(r0), head(r0));
    cons(xa_be_wasm_store_ty(mty, head(r1)), tail(r1))
}

/// Lower l.memcpy dst src n / l.memset dst byte n: calls outlined `__wasm_memcpy`/`__wasm_memset` when present.
pub fn xa_be_wasm_emit_mem_bulk(ins: Val, copy_p: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let args = xa_air_inst_args(ins);
    let sinfo = xa_be_wasm_fn_info((if al_truthy(&(copy_p)) { "__wasm_memcpy" } else { "__wasm_memset" }), mc);
    if (!sinfo.is_none()) {
        let r0 = xa_be_wasm_op(nth(0, args), 126, None, fx, mc, acc);
        let r1 = xa_be_wasm_op(nth(1, args), (if al_truthy(&(copy_p)) { 126 } else { 127 }), None, fx, tail(r0), head(r0));
        let r2 = xa_be_wasm_op(nth(2, args), 126, None, fx, tail(r1), head(r1));
        cons(xa_obj_wasm_call(nth(0, sinfo), head(r2)), tail(r2))
    } else {
        let tc = fx.get("tc");
        let r0 = xa_be_wasm_op(nth(2, args), 126, None, fx, mc, acc);
        let a0 = xa_be_wasm_asm(
            head(r0),
            ltee(tc),
            i64(0),
            op(85),
            if_(64),
            lget(tc),
            gget(xa_be_wasm_g_memlim()),
            op(86),
            xa_be_wasm_oob_br()
        );
        let r1 = xa_be_wasm_op(nth(0, args), 126, None, fx, tail(r0), a0);
        let a1 = xa_be_wasm_chk_range(tc, fx, tail(r1), xa_be_wasm_chk_addr(1, fx, tail(r1), xa_obj_wasm_local_tee(fx.get("ta"), head(r1))));
        let r2 = if al_truthy(&(copy_p)) {
            {
                let r = xa_be_wasm_op(nth(1, args), 126, None, fx, tail(r1), a1);
                cons(
                    xa_be_wasm_chk_range(tc, fx, tail(r), xa_be_wasm_chk_addr(1, fx, tail(r), xa_obj_wasm_local_tee(fx.get("ta"), head(r)))),
                    tail(r)
                )
            }
        } else {
            xa_be_wasm_op(nth(1, args), 127, None, fx, tail(r1), a1)
        };
        let a3 = xa_be_wasm_asm(head(r2), lget(tc), op(167));
        let a4 = (if al_truthy(&(copy_p)) { xa_obj_wasm_memory_copy(a3) } else { xa_obj_wasm_memory_fill(a3) });
        cons(xa_obj_wasm_end(a4), tail(r2))
    }
}

/// Lower l.cas / l.xadd / l.xchg as plain read-modify-write (wasm32 modules are single-threaded).
pub fn xa_be_wasm_emit_atomic(ins: Val, kind: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let args = xa_air_inst_args(ins);
    let ty = xa_be_wasm_imm_type(args);
    let rem = (if ty.is_none() { args } else { tail(args) });
    let dsts = xa_air_inst_dsts(ins);
    let mty = (if ty.is_none() { xa_be_wasm_tyname(xa_air_v_dst_type(head(dsts))) } else { ty });
    let mvt = xa_be_wasm_mem_vt(mty);
    let ta = fx.get("ta");
    let ti = fx.get("ti");
    let tb = fx.get("tb");
    let r0 = xa_be_wasm_addr(nth(0, rem), nth(1, rem), xa_be_wasm_mem_width(mty), fx, mc, acc);
    let a0 = xa_obj_wasm_local_set(ti, head(r0));
    let old_a = xa_be_wasm_load_ty(mty, xa_obj_wasm_local_get(ti, a0));
    let a1 = xa_obj_wasm_local_set(tb, xa_be_wasm_conv(mvt, 126, old_a));
    if (kind == "cas") {
        let r1 = xa_be_wasm_op(nth(2, rem), 126, None, fx, tail(r0), xa_obj_wasm_local_get(tb, a1));
        let a2 = {
            let __th_1 = xa_be_wasm_wrap(mty, head(r1));
            let __th_2 = xa_obj_wasm_op(81, __th_1);
            let __th_3 = xa_obj_wasm_local_tee(fx.get("ti2"), __th_2);
            let __th_4 = xa_obj_wasm_if(64, __th_3);
            xa_obj_wasm_local_get(ti, __th_4)
        };
        let r2 = xa_be_wasm_op(nth(3, rem), mvt, None, fx, tail(r1), a2);
        let a3 = {
            let __th_1 = head(r2);
            let __th_2 = xa_be_wasm_store_ty(mty, __th_1);
            xa_obj_wasm_end(__th_2)
        };
        let a4 = if pairp(dsts) {
            xa_be_wasm_set(xa_air_v_dst_name(head(dsts)), 126, fx, xa_obj_wasm_local_get(tb, a3))
        } else {
            a3
        };
        let a5 = if (xa_list_len(dsts) >= 2) {
            xa_be_wasm_set(xa_air_v_dst_name(nth(1, dsts)), 127, fx, xa_obj_wasm_local_get(fx.get("ti2"), a4))
        } else {
            a4
        };
        cons(a5, tail(r2))
    } else {
        let a2 = xa_obj_wasm_local_get(ti, a1);
        let r1 = xa_be_wasm_op(nth(2, rem), 126, None, fx, tail(r0), (if (kind == "xadd") { xa_obj_wasm_local_get(tb, a2) } else { a2 }));
        let a3 = (if (kind == "xadd") { cons(124, head(r1)) } else { head(r1) });
        let a4 = xa_be_wasm_store_ty(mty, xa_be_wasm_conv(126, mvt, a3));
        let a5 = if pairp(dsts) {
            xa_be_wasm_set(xa_air_v_dst_name(head(dsts)), 126, fx, xa_obj_wasm_local_get(tb, a4))
        } else {
            a4
        };
        cons(a5, tail(r1))
    }
}

/// Syscall names emulated by `rt_wasm_sys_<name>` routines.
pub fn xa_be_wasm_sys_routine_p(nm: Val) -> Val {
    (
        (nm == "mmap") ||
        (
            (nm == "munmap") ||
            (
                (nm == "write") ||
                ((nm == "read") || ((nm == "exit_group") || ((nm == "exit") || (nm == "clock_gettime"))))
            )
        )
    )
}

/// Model the few portable runtime probes with defined single-instance behavior.
pub fn xa_be_wasm_sys_const(nm: Val) -> Val {
    xa_be_wasm_str_case(
        nm,
        ("futex"(
            "sched_yield",
            "nanosleep",
            "madvise",
            "mprotect",
            "rt_sigaction",
            "rt_sigprocmask",
            "sigaltstack",
            "close",
            "fsync",
            "membarrier",
            "set_robust_list",
            "munlock",
            "mlock",
            "getuid",
            "geteuid",
            "getgid",
            "getegid"
        ))(0),
        ("getpid"("gettid", "getppid"))(1),
        else_(None)
    )
}

/// Format a user-facing diagnostic for an unsupported syscall on wasm32.
pub fn xa_be_wasm_unsup_sys_msg(nm: Val, wasi: Val) -> Val {
    if ((nm == "openat") ||
        (nm == "open") ||
        (nm == "statx") ||
        (nm == "newfstatat") ||
        (nm == "fstat") ||
        (nm == "stat") ||
        (nm == "lstat") ||
        (nm == "unlinkat") ||
        (nm == "unlink") ||
        (nm == "mkdirat") ||
        (nm == "mkdir") ||
        (nm == "renameat") ||
        (nm == "rename") ||
        (nm == "getdents64") ||
        (nm == "readlinkat") ||
        (nm == "getcwd") ||
        (nm == "ftruncate") ||
        (nm == "fallocate") ||
        (nm == "lseek")) {
        concat("unsupported on ", (if al_truthy(&(wasi)) { "wasm32-wasi" } else { "wasm32" }), ": filesystem access (", (if (nm == "openat") { "open" } else { (if (nm == "statx") { "stat" } else { nm }) }), ")")
    } else {
        concat("unsupported on wasm32: syscall ", nm)
    }
}

/// Lower a supported syscall to emulation or a documented probe result.
pub fn xa_be_wasm_emit_sys(ins: Val, bi: Val, ii: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let args = xa_air_inst_args(ins);
    let nm = string_downcase(xa_air_v_op_arg1(head(args)).to_string());
    let dsts = xa_air_inst_dsts(ins);
    let rnm = concat("rt_wasm_sys_", nm);
    if (al_truthy(&(xa_be_wasm_sys_routine_p(nm))) && (!((xa_be_wasm_fn_info(rnm, mc)).is_none()))) {
        let info = xa_be_wasm_fn_info(rnm, mc);
        let np = xa_list_len(nth(1, info));
        let cargs = xa_be_wasm_take_pad(tail(args), np, None);
        let r = xa_be_wasm_ops(cargs, xa_be_wasm_info_pvts(info), fx, mc, acc);
        let a1 = xa_obj_wasm_call(nth(0, info), head(r));
        cons(
            if pairp(dsts) {
                xa_be_wasm_set(xa_air_v_dst_name(head(dsts)), 126, fx, a1)
            } else {
                xa_obj_wasm_drop(a1)
            },
            tail(r)
        )
    } else {
        let v = xa_be_wasm_sys_const(nm);
        if v.is_none() {
            panic!("{}", xa_be_wasm_unsup_sys_msg(nm, mc.get("wasi")));
        } else {
            cons(
                if pairp(dsts) {
                    xa_be_wasm_set(xa_air_v_dst_name(head(dsts)), 126, fx, xa_obj_wasm_i64_const(v, acc))
                } else {
                    acc
                },
                mc
            )
        }
    }
}

/// Take exactly n operands, padding with (imm-i 0).
pub fn xa_be_wasm_take_pad(xs: Val, n: Val, acc: Val) -> Val {
    if (n <= 0) {
        reverse(acc)
    } else if xs.is_none() {
        xa_be_wasm_take_pad(None, al_wrap((n - 1)), cons(vec![sym("imm-i"), 0], acc))
    } else {
        xa_be_wasm_take_pad(tail(xs), al_wrap((n - 1)), cons(head(xs), acc))
    }
}

/// Store nil into every shadow slot not holding a value live across safepoint (bi, ii) (arena-exit scrub).
pub fn xa_be_wasm_scrub(live: Val, fx: Val, acc: Val) -> Val {
    xa_be_wasm_scrub_loop(0, fx.get("N"), xa_be_wasm_set_add_list(xa_be_wasm_slot_ids(live, fx, None), HashMap::new()), fx, acc)
}

/// Map live names to their slot indices.
pub fn xa_be_wasm_slot_ids(names: Val, fx: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else {
        xa_be_wasm_slot_ids(tail(names), fx, cons(fx.get("slots").get(head(names)), acc))
    }
}

/// Scrub loop over slot indices.
pub fn xa_be_wasm_scrub_loop(k: Val, n: Val, keep: Val, fx: Val, acc: Val) -> Val {
    if (k >= n) {
        acc
    } else {
        xa_be_wasm_scrub_loop(al_wrap((k + 1)), n, keep, fx, if (!keep.get(k).is_none()) {
            acc
        } else {
            {
                let __th_1 = acc;
                let __th_2 = xa_obj_wasm_local_get(fx.get("tsb"), __th_1);
                let __th_3 = xa_obj_wasm_i64_const(7, __th_2);
                xa_obj_wasm_mem(55, 3, al_wrap((8 * k)), __th_3)
            }
        })
    }
}

/// Lower h.arena.exit: scrub dead slots, then rt_arena_exit (one value) or rt_arena_exit_mv (staged values).
pub fn xa_be_wasm_emit_arena_exit(ins: Val, bi: Val, ii: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let args = xa_air_inst_args(ins);
    let dsts = xa_air_inst_dsts(ins);
    let xs = xa_be_wasm_across(bi, ii, fx);
    let a0 = xa_be_wasm_spill(xa_be_wasm_unsynced(bi, ii, xs, fx), fx, acc);
    if (xa_list_len(dsts) <= 1) {
        let r = if pairp(args) {
            xa_be_wasm_op(head(args), 126, None, fx, mc, a0)
        } else {
            cons(xa_obj_wasm_i64_const(7, a0), mc)
        };
        let a1 = {
            let __th_1 = head(r);
            let __th_2 = xa_obj_wasm_local_set(fx.get("ta"), __th_1);
            let __th_3 = xa_be_wasm_scrub(xs, fx, __th_2);
            let __th_4 = xa_obj_wasm_local_get(fx.get("ta"), __th_3);
            xa_obj_wasm_call(nth(0, xa_be_wasm_fn_info("rt_arena_exit", mc)), __th_4)
        };
        let a2 = if pairp(dsts) {
            xa_be_wasm_set(xa_air_v_dst_name(head(dsts)), 126, fx, a1)
        } else {
            xa_obj_wasm_drop(a1)
        };
        cons(xa_be_wasm_reload_at(bi, ii, xs, fx, a2), tail(r))
    } else {
        let r = xa_be_wasm_stage(args, 0, fx, mc, a0);
        let keep = xa_be_wasm_scrub_keep_stage(xs, xa_list_len(args), fx);
        let a1 = {
            let __th_1 = head(r);
            let __th_2 = xa_be_wasm_scrub_loop(0, fx.get("N"), keep, fx, __th_1);
            xa_obj_wasm_call(nth(0, xa_be_wasm_fn_info("rt_arena_exit_mv", mc)), __th_2)
        };
        let a2 = xa_be_wasm_clear_stage(xa_list_len(args), fx, xa_be_wasm_unstage(dsts, 0, fx, a1));
        cons(xa_be_wasm_reload_at(bi, ii, xs, fx, a2), tail(r))
    }
}

/// Keep-set for multi-value arena exit: live slots plus the staged result slots.
pub fn xa_be_wasm_scrub_keep_stage(live: Val, n: Val, fx: Val) -> Val {
    xa_be_wasm_keep_range(fx.get("K"), n, xa_be_wasm_set_add_list(xa_be_wasm_slot_ids(live, fx, None), HashMap::new()))
}

/// Add slot indices base..base+n-1 to a keep set.
pub fn xa_be_wasm_keep_range(base: Val, n: Val, m: Val) -> Val {
    if (n <= 0) {
        m
    } else {
        xa_be_wasm_keep_range(al_wrap((base + 1)), al_wrap((n - 1)), map_put(m, base, true))
    }
}

/// Move staged stage-slot values back into destinations.
pub fn xa_be_wasm_unstage(dsts: Val, j: Val, fx: Val, acc: Val) -> Val {
    if dsts.is_none() {
        acc
    } else {
        xa_be_wasm_unstage(tail(dsts), al_wrap((j + 1)), fx, xa_be_wasm_set(xa_air_v_dst_name(head(dsts)), 126, fx, {
            let __th_1 = acc;
            let __th_2 = xa_obj_wasm_local_get(fx.get("tsb"), __th_1);
            xa_obj_wasm_mem(41, 3, al_wrap((8 * al_wrap((fx.get("K") + j)))), __th_2)
        }))
    }
}

/// Lower conversion/bit ops with a single operand.
pub fn xa_be_wasm_emit_unary(ins: Val, op: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let args = xa_air_inst_args(ins);
    let ty = xa_be_wasm_imm_type(args);
    let src = (if ty.is_none() { head(args) } else { nth(1, args) });
    let d = head(xa_air_inst_dsts(ins));
    let dn = xa_air_v_dst_name(d);
    let dt = xa_be_wasm_tyname(xa_air_v_dst_type(d));
    let sty = xa_be_wasm_opty(src, fx);
    xa_be_wasm_str_case(
        op,
        "l.zext"(
            if (sty == "b1") {
                {
                    let r = xa_be_wasm_op(src, 127, None, fx, mc, acc);
                    cons(xa_be_wasm_set(dn, 126, fx, cons(173, head(r))), tail(r))
                }
            } else {
                {
                    let r = xa_be_wasm_op(src, 126, None, fx, mc, acc);
                    let zm = xa_be_wasm_zmask(sty);
                    cons(
                        xa_be_wasm_set(dn, 126, fx, (if zm.is_none() { head(r) } else { (if (zm == 4294967295) { cons(173, cons(167, head(r))) } else { cons(131, xa_obj_wasm_i64_const(zm, head(r))) }) })),
                        tail(r)
                    )
                }
            }
        ),
        "l.sext"(
            if (sty == "b1") {
                {
                    let r = xa_be_wasm_op(src, 127, None, fx, mc, xa_obj_wasm_i64_const(0, acc));
                    cons(xa_be_wasm_set(dn, 126, fx, cons(125, cons(173, head(r)))), tail(r))
                }
            } else {
                {
                    let r = xa_be_wasm_op(src, 126, None, fx, mc, acc);
                    cons(xa_be_wasm_set(dn, 126, fx, xa_be_wasm_wrap(dt, xa_be_wasm_wrap(sty, head(r)))), tail(r))
                }
            }
        ),
        "l.trunc"(
            if (dt == "b1") {
                {
                    let r = xa_be_wasm_op(src, 126, None, fx, mc, acc);
                    cons(xa_be_wasm_set(dn, 127, fx, cons(113, xa_obj_wasm_i32_const(1, cons(167, head(r))))), tail(r))
                }
            } else {
                {
                    let r = xa_be_wasm_op(src, 126, None, fx, mc, acc);
                    cons(xa_be_wasm_set(dn, 126, fx, xa_be_wasm_wrap(dt, head(r))), tail(r))
                }
            }
        ),
        "l.bitcast"(
            {
                let svt = xa_be_wasm_vt(sty);
                let dvt = xa_be_wasm_vt(dt);
                if (al_eq(xa_air_v_op_tag(src), sym("imm-i")) && (dvt == 124)) {
                    cons(xa_be_wasm_set(dn, 124, fx, xa_obj_wasm_f64_const_bits(xa_air_v_op_arg1(src), acc)), mc)
                } else if (al_eq(xa_air_v_op_tag(src), sym("imm-i")) && (dvt == 125)) {
                    cons(xa_be_wasm_set(dn, 125, fx, xa_obj_wasm_f32_const_bits(xa_air_v_op_arg1(src), acc)), mc)
                } else {
                    let r = xa_be_wasm_op(src, svt, None, fx, mc, acc);
                    let a1 = (if ((svt == 125) && (dvt == 126)) { cons(172, cons(188, head(r))) } else { (if ((svt == 126) && (dvt == 125)) { cons(190, cons(167, head(r))) } else { xa_be_wasm_conv(svt, dvt, head(r)) }) });
                    let a2 = (if ((dvt == 126) && (dt == "i32") && (!(svt == 125))) { cons(196, a1) } else { a1 });
                    cons(xa_be_wasm_set(dn, dvt, fx, a2), tail(r))
                }
            }
        ),
        "l.not"(
            if (dt == "b1") {
                {
                    let r = xa_be_wasm_op(src, 127, None, fx, mc, acc);
                    cons(xa_be_wasm_set(dn, 127, fx, cons(69, head(r))), tail(r))
                }
            } else {
                {
                    let r = xa_be_wasm_op(src, 126, None, fx, mc, acc);
                    cons(
                        xa_be_wasm_set(dn, 126, fx, xa_be_wasm_wrap(dt, cons(133, xa_obj_wasm_i64_const(-1, head(r))))),
                        tail(r)
                    )
                }
            }
        ),
        "l.neg"(
            {
                let r = xa_be_wasm_op(src, 126, None, fx, mc, xa_obj_wasm_i64_const(0, acc));
                cons(xa_be_wasm_set(dn, 126, fx, xa_be_wasm_wrap(dt, cons(125, head(r)))), tail(r))
            }
        ),
        "l.clz"(
            {
                let r = xa_be_wasm_op(src, 126, None, fx, mc, acc);
                cons(xa_be_wasm_set(dn, 126, fx, cons(121, head(r))), tail(r))
            }
        ),
        "l.ctz"(
            {
                let r = xa_be_wasm_op(src, 126, None, fx, mc, acc);
                cons(xa_be_wasm_set(dn, 126, fx, cons(122, head(r))), tail(r))
            }
        ),
        "l.popcnt"(
            {
                let r = xa_be_wasm_op(src, 126, None, fx, mc, acc);
                let zm = xa_be_wasm_zmask(dt);
                let a1 = (if zm.is_none() { head(r) } else { cons(131, xa_obj_wasm_i64_const(zm, head(r))) });
                cons(xa_be_wasm_set(dn, 126, fx, cons(123, a1)), tail(r))
            }
        ),
        "l.bswap"(
            {
                let r = xa_be_wasm_op(src, 126, None, fx, mc, acc);
                let a1 = xa_obj_wasm_call(nth(0, xa_be_wasm_fn_info("rt_wasm_bswap64", mc)), head(r));
                let a2 = xa_be_wasm_str_case(
                    dt,
                    "i8"(cons(194, head(r))),
                    "i16"(cons(195, cons(135, xa_obj_wasm_i64_const(48, a1)))),
                    "i32"(cons(196, cons(135, xa_obj_wasm_i64_const(32, a1)))),
                    else_(a1)
                );
                cons(xa_be_wasm_set(dn, 126, fx, a2), tail(r))
            }
        ),
        "l.fsqrt"(
            {
                let f32p = (dt == "f32");
                let r = xa_be_wasm_op(src, (if al_truthy(&(f32p)) { 125 } else { 124 }), None, fx, mc, acc);
                cons(
                    xa_be_wasm_set(dn, (if al_truthy(&(f32p)) { 125 } else { 124 }), fx, cons((if al_truthy(&(f32p)) { 145 } else { 159 }), head(r))),
                    tail(r)
                )
            }
        ),
        ("l.ffloor"("l.fceil", "l.ftrunc"))(
            {
                let r = xa_be_wasm_op(src, 124, None, fx, mc, acc);
                let wop = (if (op == "l.fceil") { 155 } else { (if (op == "l.ffloor") { 156 } else { 157 }) });
                cons(xa_be_wasm_set(dn, 124, fx, cons(wop, head(r))), tail(r))
            }
        ),
        "l.cvt.i64.f64"(
            {
                let sinfo = xa_be_wasm_fn_info("__wasm_f64_to_i64", mc);
                let r = xa_be_wasm_op(src, 124, None, fx, mc, acc);
                if (!sinfo.is_none()) {
                    cons(xa_be_wasm_set(dn, 126, fx, xa_obj_wasm_call(nth(0, sinfo), head(r))), tail(r))
                } else {
                    let tf = fx.get("tf");
                    let a1 = xa_be_wasm_asm(
                        head(r),
                        ltee(tf),
                        lget(tf),
                        op(97),
                        lget(tf),
                        f64b(-4332462841530417152),
                        op(102),
                        op(113),
                        lget(tf),
                        f64b(4890909195324358656),
                        op(99),
                        op(113),
                        if_(126),
                        lget(tf),
                        op(176),
                        else_(),
                        i64(-9223372036854775808),
                        end()
                    );
                    cons(xa_be_wasm_set(dn, 126, fx, a1), tail(r))
                }
            }
        ),
        "l.cvt.f64.i64"(
            {
                let f32p = (dt == "f32");
                let r = xa_be_wasm_op(src, 126, None, fx, mc, acc);
                cons(
                    xa_be_wasm_set(dn, (if al_truthy(&(f32p)) { 125 } else { 124 }), fx, cons((if al_truthy(&(f32p)) { 180 } else { 185 }), head(r))),
                    tail(r)
                )
            }
        ),
        "l.cvt.f32.f64"(
            {
                let r = xa_be_wasm_op(src, 124, None, fx, mc, acc);
                cons(xa_be_wasm_set(dn, 125, fx, cons(182, head(r))), tail(r))
            }
        ),
        "l.cvt.f64.f32"(
            {
                let r = xa_be_wasm_op(src, 125, None, fx, mc, acc);
                cons(xa_be_wasm_set(dn, 124, fx, cons(187, head(r))), tail(r))
            }
        ),
        else_(panic!("{}", concat("unsupported on wasm32: ", op)))
    )
}

/// Lower l.rotr32 x k (32-bit rotate; sign-extended for i32 destinations, zero-extended otherwise).
pub fn xa_be_wasm_emit_rotr32(ins: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let args = xa_air_inst_args(ins);
    let d = head(xa_air_inst_dsts(ins));
    let r0 = xa_be_wasm_op(nth(0, args), 127, None, fx, mc, acc);
    let r1 = xa_be_wasm_op(nth(1, args), 127, None, fx, tail(r0), head(r0));
    let a2 = cons(
        (if (xa_be_wasm_tyname(xa_air_v_dst_type(d)) == "i32") { 172 } else { 173 }),
        cons(120, head(r1))
    );
    cons(xa_be_wasm_set(xa_air_v_dst_name(d), 126, fx, a2), tail(r1))
}

/// Lower l.select c a b with numeric wasm `select`.
pub fn xa_be_wasm_emit_select(ins: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let args = xa_air_inst_args(ins);
    let d = head(xa_air_inst_dsts(ins));
    let dn = xa_air_v_dst_name(d);
    let sk = xa_be_wasm_slot_of(dn, fx);
    let vt = xa_be_wasm_lvt(dn, fx);
    let r0 = xa_be_wasm_op(nth(1, args), vt, None, fx, mc, xa_be_wasm_slot_pre(sk, fx, acc));
    let r1 = xa_be_wasm_op(nth(2, args), vt, None, fx, tail(r0), head(r0));
    let r2 = xa_be_wasm_op(nth(0, args), 127, None, fx, tail(r1), head(r1));
    cons(xa_be_wasm_set_pre(dn, sk, vt, fx, xa_obj_wasm_select(head(r2))), tail(r2))
}

/// Lower l.sym.addr: function symbols become closure-thunk table slots, data symbols their linear address.
pub fn xa_be_wasm_emit_sym_addr(ins: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let lbl = xa_air_v_op_arg1(head(xa_air_inst_args(ins))).to_string();
    let dn = xa_air_v_dst_name(head(xa_air_inst_dsts(ins)));
    let fnm = xa_be_wasm_code_lbl_name(lbl, mc);
    if fnm.is_none() {
        cons(xa_be_wasm_set(dn, 126, fx, xa_be_wasm_addr64(lbl, 0, acc)), mc)
    } else {
        cons(xa_be_wasm_set(dn, 126, fx, cons(vec![sym("tslot"), fnm], acc)), mc)
    }
}

/// Lower a call to the named intrinsic with no operands, storing an i64 result into the first destination.
pub fn xa_be_wasm_emit_nullary_call(ins: Val, nm: Val, pre: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let a1 = xa_obj_wasm_call(nth(0, xa_be_wasm_fn_info(nm, mc)), xa_be_wasm_acc_append(pre, acc));
    let dsts = xa_air_inst_dsts(ins);
    cons(
        if pairp(dsts) {
            xa_be_wasm_set(xa_air_v_dst_name(head(dsts)), 126, fx, a1)
        } else {
            xa_obj_wasm_drop(a1)
        },
        mc
    )
}

/// Main per-instruction AIR-L -> wasm lowering dispatcher (every opcode lowered or rejected explicitly).
pub fn xa_be_wasm_lower_inst(ins: Val, bi: Val, ii: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let op = xa_air_inst_op(ins).to_string();
    let args = xa_air_inst_args(ins);
    let dsts = xa_air_inst_dsts(ins);
    let d0 = (if pairp(dsts) { xa_air_v_dst_name(head(dsts)) } else { None });
    xa_be_wasm_str_case(
        op,
        ("h.const"("l.fix.word", "l.tag", "l.addr"))(xa_be_wasm_emit_slot_op(ins, op, d0, fx, mc, acc)),
        "l.add"("l.ptr.add")(xa_be_wasm_alu(ins, 124, 106, fx, mc, acc)),
        "l.sub"(xa_be_wasm_alu(ins, 125, 107, fx, mc, acc)),
        "l.mul"(xa_be_wasm_alu(ins, 126, 108, fx, mc, acc)),
        "l.and"(xa_be_wasm_alu(ins, 131, 113, fx, mc, acc)),
        "l.or"(xa_be_wasm_alu(ins, 132, 114, fx, mc, acc)),
        "l.xor"(xa_be_wasm_alu(ins, 133, 115, fx, mc, acc)),
        "l.eq"(xa_be_wasm_cmp(ins, 81, 70, fx, mc, acc)),
        "l.ne"(xa_be_wasm_cmp(ins, 82, 71, fx, mc, acc)),
        "l.lt"(xa_be_wasm_cmp(ins, 83, 72, fx, mc, acc)),
        "l.le"(xa_be_wasm_cmp(ins, 87, 76, fx, mc, acc)),
        "l.gt"(xa_be_wasm_cmp(ins, 85, 74, fx, mc, acc)),
        "l.ge"(xa_be_wasm_cmp(ins, 89, 78, fx, mc, acc)),
        "l.ult"(xa_be_wasm_cmp(ins, 84, 73, fx, mc, acc)),
        "l.ule"(xa_be_wasm_cmp(ins, 88, 77, fx, mc, acc)),
        "l.ugt"(xa_be_wasm_cmp(ins, 86, 75, fx, mc, acc)),
        "l.uge"(xa_be_wasm_cmp(ins, 90, 79, fx, mc, acc)),
        "l.shl"(xa_be_wasm_shift(ins, "shl", fx, mc, acc)),
        "l.shr"(xa_be_wasm_shift(ins, "shr", fx, mc, acc)),
        "l.sar"(xa_be_wasm_shift(ins, "sar", fx, mc, acc)),
        "l.add.ovf"(xa_be_wasm_ovf(ins, "add", fx, mc, acc)),
        "l.sub.ovf"(xa_be_wasm_ovf(ins, "sub", fx, mc, acc)),
        "l.mul.ovf"(xa_be_wasm_mul_ovf(ins, fx, mc, acc)),
        "l.add.c"(xa_be_wasm_ovf(ins, "addc", fx, mc, acc)),
        "l.sub.c"(xa_be_wasm_ovf(ins, "subc", fx, mc, acc)),
        "l.sdiv"(xa_be_wasm_divrem(ins, "sdiv", fx, mc, acc)),
        "l.udiv"(xa_be_wasm_divrem(ins, "udiv", fx, mc, acc)),
        "l.srem"(xa_be_wasm_divrem(ins, "srem", fx, mc, acc)),
        "l.urem"(xa_be_wasm_divrem(ins, "urem", fx, mc, acc)),
        "l.mulh"("l.umulh")(
            {
                let r = xa_be_wasm_op2(args, 126, fx, mc, acc);
                cons(
                    xa_be_wasm_set(d0, 126, fx, xa_obj_wasm_call(
                        nth(0, xa_be_wasm_fn_info((if (op == "l.mulh") { "rt_wasm_mulh" } else { "rt_wasm_umulh" }), mc)),
                        head(r)
                    )),
                    tail(r)
                )
            }
        ),
        "l.select"(xa_be_wasm_emit_select(ins, fx, mc, acc)),
        ("l.val.bits"("l.ptr.to.i64", "l.i64.to.ptr", "l.val.from.i64", "h.refine"))(xa_be_wasm_move(ins, fx, mc, acc)),
        ("l.load"("l.load.imm", "l.load.acq", "l.load.sc"))(xa_be_wasm_emit_load_opt(ins, bi, ii, fx, mc, acc)),
        ("l.store"("l.store.rel", "l.store.sc"))(xa_be_wasm_emit_store_opt(ins, bi, ii, fx, mc, acc)),
        "l.loadx"(xa_be_wasm_emit_loadx_opt(ins, bi, ii, fx, mc, acc)),
        "l.storex"(xa_be_wasm_emit_storex_opt(ins, bi, ii, fx, mc, acc)),
        "l.store.wb"(xa_be_wasm_emit_store_wb(ins, fx, mc, acc)),
        "l.alloc"(xa_be_wasm_emit_alloc(ins, bi, ii, fx, mc, acc)),
        "l.alloc.fill"(xa_be_wasm_emit_alloc_fill(ins, bi, ii, fx, mc, acc)),
        "l.alloca"(
            {
                let off = fx.get("alloca").get(d0);
                cons(
                    xa_be_wasm_set(d0, 126, fx, if (off == 0) {
                        xa_be_wasm_asm(acc, lget(fx.get("tlow")), op(173))
                    } else {
                        xa_be_wasm_asm(acc, lget(fx.get("tlow")), op(173), i64(off), op(124))
                    }),
                    mc
                )
            }
        ),
        "l.hp.get"(cons(xa_be_wasm_set(d0, 126, fx, xa_obj_wasm_global_get(xa_be_wasm_g_hp(), acc)), mc)),
        "l.hl.get"(cons(xa_be_wasm_set(d0, 126, fx, xa_obj_wasm_global_get(xa_be_wasm_g_hl(), acc)), mc)),
        "l.fp.get"(cons(xa_be_wasm_set(d0, 126, fx, xa_obj_wasm_global_get(xa_be_wasm_g_fp(), acc)), mc)),
        "l.clo.self"(cons(xa_be_wasm_set(d0, 126, fx, xa_obj_wasm_global_get(xa_be_wasm_g_clo(), acc)), mc)),
        "l.hp.set"(
            {
                let r = xa_be_wasm_op(head(args), 126, None, fx, mc, acc);
                cons(xa_obj_wasm_global_set(xa_be_wasm_g_hp(), head(r)), tail(r))
            }
        ),
        "l.hl.set"(
            {
                let r = xa_be_wasm_op(head(args), 126, None, fx, mc, acc);
                cons(xa_obj_wasm_global_set(xa_be_wasm_g_hl(), head(r)), tail(r))
            }
        ),
        "l.sym.addr"(xa_be_wasm_emit_sym_addr(ins, fx, mc, acc)),
        "l.tc.load"(xa_be_wasm_emit_tc_load(ins, fx, mc, acc)),
        "l.tc.store"(xa_be_wasm_emit_tc_store(ins, fx, mc, acc)),
        "l.memcpy"(xa_be_wasm_emit_mem_bulk(ins, true, fx, mc, acc)),
        "l.memset"(xa_be_wasm_emit_mem_bulk(ins, None, fx, mc, acc)),
        "l.cas"(xa_be_wasm_emit_atomic(ins, "cas", fx, mc, acc)),
        "l.xadd"(xa_be_wasm_emit_atomic(ins, "xadd", fx, mc, acc)),
        "l.xchg"(xa_be_wasm_emit_atomic(ins, "xchg", fx, mc, acc)),
        "l.fadd"(xa_be_wasm_fbin(ins, 160, 146, fx, mc, acc)),
        "l.fsub"(xa_be_wasm_fbin(ins, 161, 147, fx, mc, acc)),
        "l.fmul"(xa_be_wasm_fbin(ins, 162, 148, fx, mc, acc)),
        "l.fdiv"(xa_be_wasm_fbin(ins, 163, 149, fx, mc, acc)),
        "l.fma"(xa_be_wasm_emit_fma(ins, None, fx, mc, acc)),
        "l.fmsub"(xa_be_wasm_emit_fma(ins, true, fx, mc, acc)),
        "l.f16.widen"(xa_be_wasm_emit_f16(ins, true, fx, mc, acc)),
        "l.f16.narrow"(xa_be_wasm_emit_f16(ins, None, fx, mc, acc)),
        "l.fcmp"(xa_be_wasm_fcmp(ins, fx, mc, acc)),
        "l.fmin"("l.fmax")(xa_be_wasm_fminmax(ins, fx, mc, acc)),
        ("l.zext"(
            "l.sext",
            "l.trunc",
            "l.bitcast",
            "l.not",
            "l.neg",
            "l.clz",
            "l.ctz",
            "l.popcnt",
            "l.bswap",
            "l.fsqrt",
            "l.ffloor",
            "l.fceil",
            "l.ftrunc",
            "l.cvt.i64.f64",
            "l.cvt.f64.i64",
            "l.cvt.f32.f64",
            "l.cvt.f64.f32"
        ))(xa_be_wasm_emit_unary(ins, op, fx, mc, acc)),
        "l.rotr32"(xa_be_wasm_emit_rotr32(ins, fx, mc, acc)),
        "l.cycles"(xa_be_wasm_emit_nullary_call(ins, "rt_wasm_clock_ns", xa_obj_wasm_i64_const(1, None), fx, mc, acc)),
        "l.cpu.has"(cons(xa_be_wasm_set(d0, 126, fx, xa_obj_wasm_i64_const(0, acc)), mc)),
        "l.fence"(
            if al_truthy(&(xa_air_v_io_fence_ord(args, xa_air_inst_attrs(ins)))) {
                panic!("{}", "unsupported on wasm32: native hardware I/O fence")
            } else {
                cons(acc, mc)
            }
        ),
        ("l.spin-hint"("l.icache.flush", "v.zeroupper"))(cons(acc, mc)),
        "l.sys"(xa_be_wasm_emit_sys(ins, bi, ii, fx, mc, acc)),
        ("call"("call.u", "call.rt"))(xa_be_wasm_emit_call(ins, bi, ii, fx, mc, acc)),
        "call.clo"("h.mv.call")(xa_be_wasm_emit_call_clo(ins, bi, ii, fx, mc, acc)),
        "call.ext"("call.ext.raw")(xa_be_wasm_emit_call_ext(ins, bi, ii, fx, mc, acc)),
        "h.clo.new"(xa_be_wasm_emit_clo_new(ins, bi, ii, fx, mc, acc)),
        "h.arena.enter"(
            {
                let xs = xa_be_wasm_across(bi, ii, fx);
                cons(
                    xa_be_wasm_asm(
                        acc,
                        xa_be_wasm_spill(xa_be_wasm_unsynced(bi, ii, xs, fx), fx),
                        call(nth(0, xa_be_wasm_fn_info("rt_arena_enter", mc))),
                        xa_be_wasm_reload_at(bi, ii, xs, fx)
                    ),
                    mc
                )
            }
        ),
        "h.arena.exit"(xa_be_wasm_emit_arena_exit(ins, bi, ii, fx, mc, acc)),
        ("v.add"("v.sub", "v.mul", "v.div", "v.min", "v.max", "v.and", "v.or", "v.xor", "v.cmpeq", "v.cmpgt"))(xa_be_wasm_emit_vbin(ins, op, fx, mc, acc)),
        "v.sqrt"(xa_be_wasm_emit_vsqrt(ins, fx, mc, acc)),
        "v.fma"(xa_be_wasm_emit_vfma(ins, fx, mc, acc)),
        "v.f16.widen"(xa_be_wasm_emit_vf16(ins, true, fx, mc, acc)),
        "v.f16.narrow"(xa_be_wasm_emit_vf16(ins, None, fx, mc, acc)),
        "v.sdot"(xa_be_wasm_emit_vsdot(ins, fx, mc, acc)),
        "v.pack"("v.packh")(xa_be_wasm_emit_vpack(ins, fx, mc, acc)),
        "v.broadcast"(xa_be_wasm_emit_vbcast(ins, fx, mc, acc)),
        "v.extract"(xa_be_wasm_emit_vextract(ins, fx, mc, acc)),
        "v.movemask"(xa_be_wasm_emit_vmovemask(ins, fx, mc, acc)),
        "v.widen"(xa_be_wasm_emit_vwiden(ins, fx, mc, acc)),
        "v.reduce"(xa_be_wasm_emit_vreduce(ins, fx, mc, acc)),
        "v.load"(xa_be_wasm_emit_vmem(ins, bi, ii, None, fx, mc, acc)),
        "v.store"(xa_be_wasm_emit_vmem(ins, bi, ii, true, fx, mc, acc)),
        else_(panic!("{}", concat("unsupported on wasm32: AIR-L op ", op)))
    )
}

/// Wasm valtype of an FFI scalar type at the host boundary (i64/u64/int -> i64, f64, f32, else i32).
pub fn xa_be_wasm_ffi_vt(ty: Val) -> Val {
    let s = ty.to_string();
    if ((s == "i64") || (s == "u64") || (s == "int")) {
        126
    } else if (s == "f64") {
        124
    } else if (s == "f32") {
        125
    } else {
        127
    }
}

/// Lower call.ext / call.ext.raw to a declared extern-c host import (fail closed for any other symbol). The import runs
/// inside a host import record, so an export the host re-enters can roll back to this call site and the caller resumes
/// on its own shadow frame and arena state even if the host caught a trap of a nested export.
pub fn xa_be_wasm_emit_call_ext(ins: Val, bi: Val, ii: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let args = xa_air_inst_args(ins);
    let sym_2 = xa_air_v_op_arg1(head(args)).to_string();
    let imp = mc.get("imports").get(sym_2);
    if imp.is_none() {
        panic!("{}", concat("unsupported on wasm32: call.ext ", sym_2, " (only declared extern-c host imports are callable)"));
    } else {
        let cargs = tail(tail(args));
        let pvts = nth(1, imp);
        let xs = xa_be_wasm_across(bi, ii, fx);
        let a0 = xa_be_wasm_spill(xa_be_wasm_unsynced(bi, ii, xs, fx), fx, acc);
        let r = xa_be_wasm_ext_args(cargs, pvts, fx, mc, a0);
        let a1 = {
            let __th_1 = head(r);
            let __th_2 = xa_be_wasm_host_enter(fx, mc, __th_1);
            let __th_3 = xa_obj_wasm_call(nth(0, imp), __th_2);
            xa_obj_wasm_call(xa_be_wasm_fidx("rt_wasm_host_return", mc), __th_3)
        };
        let rvt = nth(2, imp);
        let dsts = xa_air_inst_dsts(ins);
        let a2 = (if dsts.is_none() { (if rvt.is_none() { a1 } else { xa_obj_wasm_drop(a1) }) } else { (if rvt.is_none() { xa_be_wasm_set(xa_air_v_dst_name(head(dsts)), 126, fx, xa_obj_wasm_i64_const(0, a1)) } else { (if (rvt == 127) { xa_be_wasm_set(xa_air_v_dst_name(head(dsts)), 126, fx, cons((if al_truthy(&(nth(3, imp))) { 172 } else { 173 }), a1)) } else { xa_be_wasm_set(xa_air_v_dst_name(head(dsts)), rvt, fx, a1) }) }) });
        cons(xa_be_wasm_reload_at(bi, ii, xs, fx, a2), tail(r))
    }
}

/// Push extern-call arguments converted to their host valtypes (i64 raw words wrap to i32 where needed).
pub fn xa_be_wasm_ext_args(ops: Val, vts: Val, fx: Val, mc: Val, acc: Val) -> Val {
    if (ops.is_none() || vts.is_none()) {
        cons(acc, mc)
    } else {
        let r = xa_be_wasm_op(head(ops), (if (head(vts) == 127) { 126 } else { head(vts) }), None, fx, mc, acc);
        xa_be_wasm_ext_args(tail(ops), tail(vts), fx, tail(r), (if (head(vts) == 127) { cons(167, head(r)) } else { head(r) }))
    }
}

/// Push a host import record ({previous record, $fp, arena depth, FFI cleanup head, c-str scratch top, $act}) below
/// $ssp, publish it as $imp_rec and clear the in-wasm flag for the host call; the call arguments stay on the operand
/// stack. A record that would reach the 64 KiB red zone raises the recoverable Stack overflow error instead.
/// rt_wasm_host_return pops the record once the import returns.
pub fn xa_be_wasm_host_enter(fx: Val, mc: Val, acc: Val) -> Val {
    let ta = fx.get("ta");
    xa_be_wasm_asm(
        acc,
        gget(xa_be_wasm_g_ssp()),
        i64(xa_be_wasm_host_rec_size()),
        op(125),
        ltee(ta),
        i64(xa_be_wasm_shadow_soft_mc(mc)),
        op(83),
        trap_if("rt_sb_stack_err", mc),
        lget(ta),
        gset(xa_be_wasm_g_ssp()),
        lget(ta),
        op(167),
        gget(xa_be_wasm_g_imp_rec()),
        mem(55, 3, 0),
        lget(ta),
        op(167),
        gget(xa_be_wasm_g_fp()),
        mem(55, 3, 8),
        lget(ta),
        op(167),
        i32(xa_be_wasm_tc_arena_depth()),
        mem(41, 3, 0),
        mem(55, 3, 16),
        lget(ta),
        op(167),
        i32(xa_be_wasm_tc_ffi_top()),
        mem(41, 3, 0),
        mem(55, 3, 24),
        lget(ta),
        op(167),
        i32(xa_be_wasm_tc_cstr_top()),
        mem(41, 3, 0),
        mem(55, 3, 32),
        lget(ta),
        op(167),
        gget(xa_be_wasm_g_act()),
        op(173),
        mem(55, 3, 40),
        lget(ta),
        gset(xa_be_wasm_g_imp_rec()),
        i32(0),
        gset(xa_be_wasm_g_act())
    )
}

/// Return the `__wasm_w<sk>` stub index when slot `sk` has an outlined compact store stub outside hot loop blocks.
pub fn xa_be_wasm_wslot_id(sk: Val, fx: Val) -> Val {
    if sk.is_none() {
        None
    } else {
        let wm = fx.get("wslot-m");
        let ilb = fx.get("in-loop-blks");
        let bi = fx.get("cur-bi");
        if (wm.is_none() || ((!ilb.is_none()) && (!bi.is_none()) && (!ilb.get(bi).is_none()))) {
            None
        } else {
            wm.get(sk)
        }
    }
}

/// Single-level biased-memarg load stub `(base: i64) -> i64` at constant offset `off` for width `nb`.
pub fn xa_be_wasm_ld_k_body(off: Val, nb: Val, memop: Val, al: Val, mc: Val) -> Val {
    vec![
        vec![126],
        xa_be_wasm_asm(
            None,
            lget(0),
            i64((off - 4096)),
            op(124),
            ltee(1),
            gget(xa_be_wasm_g_lim(nb)),
            op(86),
            trap_if("rt_wasm_oob_trap", mc),
            lget(1),
            op(167),
            mem(memop, al, 4096)
        )
    ]
}

/// Single-level biased-memarg load stub `(base: i64, off: i64) -> i64` for width `nb`.
pub fn xa_be_wasm_ld_o_body(nb: Val, memop: Val, al: Val, mc: Val) -> Val {
    vec![
        vec![126],
        xa_be_wasm_asm(
            None,
            lget(0),
            lget(1),
            op(124),
            i64(4096),
            op(125),
            ltee(2),
            gget(xa_be_wasm_g_lim(nb)),
            op(86),
            trap_if("rt_wasm_oob_trap", mc),
            lget(2),
            op(167),
            mem(memop, al, 4096)
        )
    ]
}

/// Single-level biased-memarg store stub `(base: i64, val: i64) -> ()` at constant offset `off` for width `nb`.
pub fn xa_be_wasm_st_k_body(off: Val, nb: Val, memop: Val, al: Val, mc: Val) -> Val {
    vec![
        vec![126],
        xa_be_wasm_asm(
            None,
            lget(0),
            i64((off - 4096)),
            op(124),
            ltee(2),
            gget(xa_be_wasm_g_lim(nb)),
            op(86),
            trap_if("rt_wasm_oob_trap", mc),
            lget(2),
            op(167),
            lget(1),
            mem(memop, al, 4096)
        )
    ]
}

/// Single-level biased-memarg store stub `(base: i64, off: i64, val: i64) -> ()` for width `nb`.
pub fn xa_be_wasm_st_o_body(nb: Val, memop: Val, al: Val, mc: Val) -> Val {
    vec![
        vec![126],
        xa_be_wasm_asm(
            None,
            lget(0),
            lget(1),
            op(124),
            i64(4096),
            op(125),
            ltee(3),
            gget(xa_be_wasm_g_lim(nb)),
            op(86),
            trap_if("rt_wasm_oob_trap", mc),
            lget(3),
            op(167),
            lget(2),
            mem(memop, al, 4096)
        )
    ]
}

/// Single-level biased-memarg indexed load stub `(base: i64, idx: i64) -> i64` with shift `sh` and offset `off`.
pub fn xa_be_wasm_ldx_k_body(sh: Val, off: Val, nb: Val, memop: Val, al: Val, mc: Val) -> Val {
    let idx_a = if (sh == 0) {
        xa_be_wasm_asm(None, lget(0), lget(1), op(124))
    } else {
        xa_be_wasm_asm(None, lget(0), lget(1), i64(sh), op(134), op(124))
    };
    vec![
        vec![126],
        xa_be_wasm_asm(
            idx_a,
            i64((off - 4096)),
            op(124),
            ltee(2),
            gget(xa_be_wasm_g_lim(nb)),
            op(86),
            trap_if("rt_wasm_oob_trap", mc),
            lget(2),
            op(167),
            mem(memop, al, 4096)
        )
    ]
}

/// Single-level biased-memarg indexed store stub `(base: i64, idx: i64, val: i64) -> ()` with shift `sh` and offset `off`.
pub fn xa_be_wasm_stx_k_body(sh: Val, off: Val, nb: Val, memop: Val, al: Val, mc: Val) -> Val {
    let idx_a = if (sh == 0) {
        xa_be_wasm_asm(None, lget(0), lget(1), op(124))
    } else {
        xa_be_wasm_asm(None, lget(0), lget(1), i64(sh), op(134), op(124))
    };
    vec![
        vec![126],
        xa_be_wasm_asm(
            idx_a,
            i64((off - 4096)),
            op(124),
            ltee(3),
            gget(xa_be_wasm_g_lim(nb)),
            op(86),
            trap_if("rt_wasm_oob_trap", mc),
            lget(3),
            op(167),
            lget(2),
            mem(memop, al, 4096)
        )
    ]
}

/// Single-level biased-memarg indexed load stub `(base: i64, idx: i64, off: i64) -> i64` with shift `sh`.
pub fn xa_be_wasm_ldx_o_body(sh: Val, nb: Val, memop: Val, al: Val, mc: Val) -> Val {
    vec![
        vec![126],
        xa_be_wasm_asm(
            None,
            lget(0),
            lget(1),
            i64(sh),
            op(134),
            op(124),
            lget(2),
            op(124),
            i64(4096),
            op(125),
            ltee(3),
            gget(xa_be_wasm_g_lim(nb)),
            op(86),
            trap_if("rt_wasm_oob_trap", mc),
            lget(3),
            op(167),
            mem(memop, al, 4096)
        )
    ]
}

/// Single-level biased-memarg indexed store stub `(base: i64, idx: i64, off: i64, val: i64) -> ()` with shift `sh`.
pub fn xa_be_wasm_stx_o_body(sh: Val, nb: Val, memop: Val, al: Val, mc: Val) -> Val {
    vec![
        vec![126],
        xa_be_wasm_asm(
            None,
            lget(0),
            lget(1),
            i64(sh),
            op(134),
            op(124),
            lget(2),
            op(124),
            i64(4096),
            op(125),
            ltee(4),
            gget(xa_be_wasm_g_lim(nb)),
            op(86),
            trap_if("rt_wasm_oob_trap", mc),
            lget(4),
            op(167),
            lget(3),
            mem(memop, al, 4096)
        )
    ]
}

/// Resolve a specialized fixed-offset indexed load stub info for `(mty, scale, const-off)`, or nil.
pub fn xa_be_wasm_ldx_spec_stub(mty: Val, sk: Val, ok: Val, mc: Val) -> Val {
    if ok.is_none() {
        None
    } else if ((sk == 4) && (mty == "i32") && (ok == 11)) {
        xa_be_wasm_fn_info("__wasm_ld32_x4_11", mc)
    } else if ((sk == 8) && (xa_be_wasm_mem_vt(mty) == 126) && (xa_be_wasm_mem_width(mty) == 8) && (ok == 11)) {
        xa_be_wasm_fn_info("__wasm_ld64_x8_11", mc)
    } else if ((sk == 1) && (mty == "i8") && (ok == 14)) {
        xa_be_wasm_fn_info("__wasm_ld8_x1_14", mc)
    } else if ((sk == 1) && (mty == "i8") && (ok == 11)) {
        xa_be_wasm_fn_info("__wasm_ld8_x1_11", mc)
    } else {
        None
    }
}

/// Resolve a general indexed load stub info for `(mty, scale)`, or nil.
pub fn xa_be_wasm_ldx_gen_stub(mty: Val, sk: Val, mc: Val) -> Val {
    if ((sk == 8) && (xa_be_wasm_mem_vt(mty) == 126) && (xa_be_wasm_mem_width(mty) == 8)) {
        xa_be_wasm_fn_info("__wasm_ld64_x8", mc)
    } else if ((sk == 4) && (mty == "i32")) {
        xa_be_wasm_fn_info("__wasm_ld32_x4", mc)
    } else {
        None
    }
}

/// Resolve a specialized fixed-offset indexed store stub info for `(mty, scale, const-off)`, or nil.
pub fn xa_be_wasm_stx_spec_stub(mty: Val, sk: Val, ok: Val, mc: Val) -> Val {
    if ok.is_none() {
        None
    } else if ((sk == 4) && (mty == "i32") && (ok == 11)) {
        xa_be_wasm_fn_info("__wasm_st32_x4_11", mc)
    } else if ((sk == 8) && (xa_be_wasm_mem_vt(mty) == 126) && (xa_be_wasm_mem_width(mty) == 8) && (ok == 11)) {
        xa_be_wasm_fn_info("__wasm_st64_x8_11", mc)
    } else if ((sk == 1) && (mty == "i8") && (ok == 11)) {
        xa_be_wasm_fn_info("__wasm_st8_x1_11", mc)
    } else if ((sk == 1) && (mty == "i8") && (ok == 19)) {
        xa_be_wasm_fn_info("__wasm_st8_x1_19", mc)
    } else {
        None
    }
}

/// Resolve a general indexed store stub info for `(mty, scale)`, or nil.
pub fn xa_be_wasm_stx_gen_stub(mty: Val, sk: Val, mc: Val) -> Val {
    if ((sk == 8) && (xa_be_wasm_mem_vt(mty) == 126) && (xa_be_wasm_mem_width(mty) == 8)) {
        xa_be_wasm_fn_info("__wasm_st64_x8", mc)
    } else if ((sk == 4) && (mty == "i32")) {
        xa_be_wasm_fn_info("__wasm_st32_x4", mc)
    } else {
        None
    }
}

/// Record a named stub entry `(tag . aux)` into `m` when `nm` is registered in `mc`.
// local
fn xa_be_wasm_sp_put(nm: Val, tag: Val, aux_nm: Val, mc: Val, m: Val) -> Val {
    let i0 = xa_be_wasm_fn_info(nm, mc);
    if i0.is_none() {
        m
    } else {
        let aux = if aux_nm.is_none() {
            None
        } else {
            {
                let ia = xa_be_wasm_fn_info(aux_nm, mc);
                if ia.is_none() {
                    None
                } else {
                    nth(0, ia)
                }
            }
        };
        map_put(m, nth(0, i0), cons(tag, aux))
    }
}

/// Populate `__wasm_r0..15` rslot entries into stub-peephole map `m`.
// local
fn xa_be_wasm_sp_rslots(k: Val, mc: Val, m: Val) -> Val {
    if (k >= 16) {
        m
    } else {
        xa_be_wasm_sp_rslots(al_wrap((k + 1)), mc, xa_be_wasm_sp_put(concat("__wasm_r", k.to_string()), sym("rslot"), None, mc, m))
    }
}

/// Pure leaf body for multi-value fixnum-tag + overflow check `(x: i64) -> (cmp_i32, x << 3)` (`cmp` = 82 ne or 81 eq).
pub fn xa_be_wasm_shl3_chk_body(cmp: Val) -> Val {
    vec![
        vec![126],
        xa_be_wasm_asm(None, lget(0), i64(3), op(134), ltee(1), i64(3), op(135), lget(0), op(cmp), lget(1))
    ]
}

/// Pure leaf body for outlined tag check `(x & 7) <cmp> k` (`cmp` = 81 eq or 82 ne).
pub fn xa_be_wasm_tag_chk_body(k: Val, cmp: Val) -> Val {
    vec![None, xa_be_wasm_asm(None, lget(0), i64(7), op(131), i64(k), op(cmp))]
}

/// Outlined tagged-vector writability wrapper `(v: i64) -> i64`: calls `rt_w1d_vec_writable(v - 5)`.
pub fn xa_be_wasm_vec_wr_body(mc: Val) -> Val {
    let wi = xa_be_wasm_fn_info("rt_w1d_vec_writable", mc);
    if wi.is_none() {
        vec![None, xa_obj_wasm_unreachable(None)]
    } else {
        vec![None, xa_be_wasm_asm(None, lget(0), i64(5), op(125), rcall(nth(0, wi), mc))]
    }
}

/// Mark every peephole-synthesizable target stub in `stub-m` live in `live-seen` so `finish-prep` builds its body
/// (any stub remaining uncalled after rewriting is still dropped by `xa-obj-wasm-pp-shake` / `xa-be-wasm-shake-compact`).
// local
fn xa_be_wasm_sp_live_loop(ks: Val, stub_m: Val, seen: Val) -> Val {
    if ks.is_none() {
        seen
    } else {
        let k = head(ks);
        let v = stub_m.get(k);
        let seen1 = (if numberp(v) { map_put(seen, v, true) } else { (if (pairp(v) && numberp(tail(v))) { map_put(seen, tail(v), true) } else { seen }) });
        xa_be_wasm_sp_live_loop(tail(ks), stub_m, seen1)
    }
}

/// Return `live-seen` augmented with peephole target stubs present in `stub-m`.
pub fn xa_be_wasm_stub_peep_live(stub_m: Val, live_seen: Val) -> Val {
    if (stub_m.is_none() || (stub_m.len() == 0)) {
        live_seen
    } else {
        xa_be_wasm_sp_live_loop(map_keys(stub_m), stub_m, live_seen)
    }
}

/// Build module-level stub index map for pre-pp narrow-load, void-pro, compact tag-check, and post-coloring rslot passes.
pub fn xa_be_wasm_stub_peep_map(mc: Val) -> Val {
    let m0 = {
        let __th_1 = HashMap::new();
        let __th_2 = xa_be_wasm_sp_put("__wasm_ld8", sym("ld8"), "__wasm_ld8u", mc, __th_1);
        let __th_3 = xa_be_wasm_sp_put("__wasm_ld8_o", sym("ld8"), "__wasm_ld8u_o", mc, __th_2);
        let __th_4 = xa_be_wasm_sp_put("__wasm_ld8_x1_14", sym("ld8"), "__wasm_ld8u_x1_14", mc, __th_3);
        let __th_5 = xa_be_wasm_sp_put("__wasm_ld8_x1_11", sym("ld8"), "__wasm_ld8u_x1_11", mc, __th_4);
        let __th_6 = xa_be_wasm_sp_put("__wasm_ld32", sym("ld32"), None, mc, __th_5);
        let __th_7 = xa_be_wasm_sp_put("__wasm_ld32_o", sym("ld32"), None, mc, __th_6);
        let __th_8 = xa_be_wasm_sp_put("__wasm_ld32_x4", sym("ld32"), None, mc, __th_7);
        let __th_9 = xa_be_wasm_sp_put("__wasm_ld32_x4_11", sym("ld32"), None, mc, __th_8);
        let __th_10 = xa_be_wasm_sp_put("__wasm_pro", sym("pro"), "__wasm_pro_v", mc, __th_9);
        let __th_11 = xa_be_wasm_sp_put("__wasm_pro_ng", sym("pro"), "__wasm_pro_v_ng", mc, __th_10);
        xa_be_wasm_sp_rslots(0, mc, __th_11)
    };
    if (!(al_truthy(&(xa_be_wasm_o(mc, "compact"))))) {
        m0
    } else {
        let wi = xa_be_wasm_fn_info("rt_w1d_vec_writable", mc);
        let vw = xa_be_wasm_fn_info("__wasm_vec_wr", mc);
        let m1 = if ((!wi.is_none()) && (!vw.is_none())) {
            map_put(m0, sym("vec-wr"), cons(nth(0, wi), nth(0, vw)))
        } else {
            m0
        };
        let t1n = xa_be_wasm_fn_info("__wasm_tag1_ne", mc);
        let t1e = xa_be_wasm_fn_info("__wasm_tag1_eq", mc);
        let t5n = xa_be_wasm_fn_info("__wasm_tag5_ne", mc);
        let t5e = xa_be_wasm_fn_info("__wasm_tag5_eq", mc);
        let t2n = xa_be_wasm_fn_info("__wasm_tag2_ne", mc);
        let t2e = xa_be_wasm_fn_info("__wasm_tag2_eq", mc);
        let sn = xa_be_wasm_fn_info("__wasm_shl3_ovf", mc);
        let se = xa_be_wasm_fn_info("__wasm_shl3_ok", mc);
        let m2 = if (sn.is_none() || se.is_none()) {
            m1
        } else {
            map_put(map_put(m1, sym("sh3n"), nth(0, sn)), sym("sh3e"), nth(0, se))
        };
        xa_be_wasm_stub_peep_map_ext(
            mc,
            (if (t1n.is_none() ||
                t1e.is_none() ||
                t5n.is_none() ||
                t5e.is_none() ||
                t2n.is_none() ||
                t2e.is_none()) { m2 } else { map_put(map_put(map_put(map_put(map_put(map_put(m2, sym("t1n"), nth(0, t1n)), sym("t1e"), nth(0, t1e)), sym("t5n"), nth(0, t5n)), sym("t5e"), nth(0, t5e)), sym("t2n"), nth(0, t2n)), sym("t2e"), nth(0, t2e)) })
        )
    }
}

/// Fold `call __wasm_ld8*` + `i64.const 255; i64.and` -> `call __wasm_ld8u*`, drop redundant `extend{8,32}_s`, and unscale.
// local
fn xa_be_wasm_peep_stub_call(fi: Val, ent: Val, rest: Val, acc: Val) -> Val {
    let tag = head(ent);
    let sk1 = xa_obj_wasm_pp_skip_dbg(rest, None);
    let r1 = head(sk1);
    let d1 = tail(sk1);
    let hit = (if (al_eq(tag, sym("ld8")) &&
        (!tail(ent).is_none()) &&
        pairp(r1) &&
        (!pairp(head(r1))) &&
        (head(r1) == 66)) { {
        let sl = xa_be_wasm_peep_sleb(tail(r1), 0, 1);
        let sk2 = (if (head(sl) == 255) { xa_obj_wasm_pp_skip_dbg(tail(sl), d1) } else { None });
        let r2 = (if sk2.is_none() { None } else { head(sk2) });
        if (pairp(r2) && (!pairp(head(r2))) && (head(r2) == 131)) {
            vec![tail(ent), tail(r2), tail(sk2)]
        } else {
            None
        }
    } } else { (if (al_eq(tag, sym("ld8")) && pairp(r1) && (!pairp(head(r1))) && (head(r1) == 194)) { vec![fi, tail(r1), d1] } else { (if (al_eq(tag, sym("ld32")) && pairp(r1) && (!pairp(head(r1))) && (head(r1) == 196)) { vec![fi, tail(r1), d1] } else { None }) }) });
    let nfi = (if hit.is_none() { fi } else { nth(0, hit) });
    let after = (if hit.is_none() { rest } else { nth(1, hit) });
    let a1 = if hit.is_none() {
        xa_obj_wasm_call(nfi, acc)
    } else {
        xa_obj_wasm_pp_revcat(reverse(nth(2, hit)), xa_obj_wasm_call(nfi, acc))
    };
    let un = xa_be_wasm_peep_narrow_unscale(after, a1);
    if (!un.is_none()) {
        cons(nth(0, un), nth(2, un))
    } else {
        cons(after, a1)
    }
}

/// Match compact `i64.const 7; i64.and; i64.const K; i64.{eq,ne}` (+ optional `i32.eqz`) -> `call __wasm_tagK_{eq,ne}`.
// local
fn xa_be_wasm_peep_tag_chk(rest: Val, stub_m: Val, acc: Val) -> Val {
    if (stub_m.get(sym("t1n")).is_none() ||
        (!(pairp(rest) && (!pairp(head(rest))) && (head(rest) == 7)))) {
        None
    } else {
        let sk1 = xa_obj_wasm_pp_skip_dbg(tail(rest), None);
        let r1 = head(sk1);
        if (!(pairp(r1) && (!pairp(head(r1))) && (head(r1) == 131))) {
            None
        } else {
            let sk2 = xa_obj_wasm_pp_skip_dbg(tail(r1), tail(sk1));
            let r2 = head(sk2);
            if (!(pairp(r2) &&
                (!pairp(head(r2))) &&
                (head(r2) == 66) &&
                pairp(tail(r2)) &&
                (!pairp(head(tail(r2)))))) {
                None
            } else {
                let k = head(tail(r2));
                let sk3 = xa_obj_wasm_pp_skip_dbg(tail(tail(r2)), tail(sk2));
                let r3 = head(sk3);
                if (!(((k == 1) || (k == 2) || (k == 5)) &&
                    pairp(r3) &&
                    (!pairp(head(r3))) &&
                    ((head(r3) == 81) || (head(r3) == 82)))) {
                    None
                } else {
                    let op3 = head(r3);
                    let sk4 = xa_obj_wasm_pp_skip_dbg(tail(r3), tail(sk3));
                    let r4 = head(sk4);
                    let inv = (pairp(r4) && ((!pairp(head(r4))) && (head(r4) == 69)));
                    let eqp = (if al_truthy(&(inv)) { (op3 == 82) } else { (op3 == 81) });
                    let key = (if (k == 1) { (if al_truthy(&(eqp)) { sym("t1e") } else { sym("t1n") }) } else { (if (k == 5) { (if al_truthy(&(eqp)) { sym("t5e") } else { sym("t5n") }) } else { (if al_truthy(&(eqp)) { sym("t2e") } else { sym("t2n") }) }) });
                    let fi = stub_m.get(key);
                    let after = (if al_truthy(&(inv)) { tail(r4) } else { tail(r3) });
                    let dbgs = (if al_truthy(&(inv)) { tail(sk4) } else { tail(sk3) });
                    cons(after, xa_obj_wasm_call(fi, xa_obj_wasm_pp_revcat(reverse(dbgs), acc)))
                }
            }
        }
    }
}

/// Match compact `i64.const 5; i64.sub; call rt_w1d_vec_writable` -> `call __wasm_vec_wr`.
// local
fn xa_be_wasm_peep_vec_wr(rest: Val, stub_m: Val, acc: Val) -> Val {
    let vw = stub_m.get(sym("vec-wr"));
    if (vw.is_none() || (!(pairp(rest) && (!pairp(head(rest))) && (head(rest) == 5)))) {
        None
    } else {
        let sk1 = xa_obj_wasm_pp_skip_dbg(tail(rest), None);
        let r1 = head(sk1);
        if (!(pairp(r1) && (!pairp(head(r1))) && (head(r1) == 125))) {
            None
        } else {
            let sk2 = xa_obj_wasm_pp_skip_dbg(tail(r1), tail(sk1));
            let r2 = head(sk2);
            if (pairp(r2) && (!pairp(head(r2))) && (head(r2) == 16)) {
                let ul = xa_obj_wasm_pp_uleb(tail(r2), 0, 1);
                if (head(ul) == head(vw)) {
                    cons(tail(ul), xa_obj_wasm_call(tail(vw), xa_obj_wasm_pp_revcat(reverse(tail(sk2)), acc)))
                } else {
                    None
                }
            } else {
                None
            }
        }
    }
}

/// Match either `local.tee v` (`34 v`) or `local.set v; local.get v` (`33 v; 32 v`) at head of `xs`: `(list v rest dbgs)` or nil.
// local
fn xa_be_wasm_match_tee(xs: Val) -> Val {
    if (xs.is_none() || pairp(head(xs))) {
        None
    } else if (head(xs) == 34) {
        let u = xa_obj_wasm_pp_uleb(tail(xs), 0, 1);
        vec![head(u), tail(u), None]
    } else if (head(xs) == 33) {
        let u1 = xa_obj_wasm_pp_uleb(tail(xs), 0, 1);
        let sk = xa_obj_wasm_pp_skip_dbg(tail(u1), None);
        let r1 = head(sk);
        if (pairp(r1) && (!pairp(head(r1))) && (head(r1) == 32)) {
            let u2 = xa_obj_wasm_pp_uleb(tail(r1), 0, 1);
            if (head(u2) == head(u1)) {
                vec![head(u1), tail(u2), tail(sk)]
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

/// Match compact `tee A; i64.const 3; i64.shl; tee B; i64.const 3; i64.shr_s; lget A; i64.{eq,ne}` (+ optional `i32.eqz`)
/// -> `ltee A; call __wasm_shl3_{ok,ovf}; lset B` (`A` becomes dead and dropped by `pp-body-rw` when 1-use).
// local
fn xa_be_wasm_peep_shl3_chk(a: Val, rest: Val, d0: Val, stub_m: Val, acc: Val) -> Val {
    if stub_m.get(sym("sh3n")).is_none() {
        None
    } else {
        let sk1 = xa_obj_wasm_pp_skip_dbg(rest, d0);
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
                let tb = xa_be_wasm_match_tee(head(sk3));
                if (tb.is_none() || (nth(0, tb) == a)) {
                    None
                } else {
                    let b = nth(0, tb);
                    let sk4 = xa_obj_wasm_pp_skip_dbg(nth(1, tb), xa_append_fast(nth(2, tb), tail(sk3)));
                    let r4 = head(sk4);
                    if (!(pairp(r4) &&
                        (!pairp(head(r4))) &&
                        (head(r4) == 66) &&
                        pairp(tail(r4)) &&
                        (!pairp(head(tail(r4)))) &&
                        (head(tail(r4)) == 3))) {
                        None
                    } else {
                        let sk5 = xa_obj_wasm_pp_skip_dbg(tail(tail(r4)), tail(sk4));
                        let r5 = head(sk5);
                        if (!(pairp(r5) && (!pairp(head(r5))) && (head(r5) == 135))) {
                            None
                        } else {
                            let sk6 = xa_obj_wasm_pp_skip_dbg(tail(r5), tail(sk5));
                            let r6 = head(sk6);
                            if (!(pairp(r6) && (!pairp(head(r6))) && (head(r6) == 32))) {
                                None
                            } else {
                                let ua = xa_obj_wasm_pp_uleb(tail(r6), 0, 1);
                                let sk7 = (if (head(ua) == a) { xa_obj_wasm_pp_skip_dbg(tail(ua), tail(sk6)) } else { None });
                                let r7 = (if sk7.is_none() { None } else { head(sk7) });
                                if (pairp(r7) && (!pairp(head(r7))) && ((head(r7) == 81) || (head(r7) == 82))) {
                                    let op7 = head(r7);
                                    let sk8 = xa_obj_wasm_pp_skip_dbg(tail(r7), tail(sk7));
                                    let r8 = head(sk8);
                                    let inv = (pairp(r8) && ((!pairp(head(r8))) && (head(r8) == 69)));
                                    let eqp = (if al_truthy(&(inv)) { (op7 == 82) } else { (op7 == 81) });
                                    let fi = stub_m.get((if al_truthy(&(eqp)) { sym("sh3e") } else { sym("sh3n") }));
                                    let dbgs = (if al_truthy(&(inv)) { tail(sk8) } else { tail(sk7) });
                                    let __th_1 = acc;
                                    let __th_2 = xa_obj_wasm_local_tee(a, __th_1);
                                    let __th_3 = xa_obj_wasm_pp_revcat(reverse(dbgs), __th_2);
                                    let __th_4 = xa_obj_wasm_call(fi, __th_3);
                                    let __th_5 = xa_obj_wasm_local_set(b, __th_4);
                                    cons((if al_truthy(&(inv)) { tail(r8) } else { tail(r7) }), __th_5)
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
}

/// Pre-pp pass rewriting compact signed-load, void-prologue, tag-check (outside loops/rt), shl3-ovf, and vec-writable stubs.
// local
fn xa_be_wasm_peep_stub_loop(xs: Val, stub_m: Val, outl_p: Val, cstk: Val, ldepth: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if pairp(head(xs)) {
        xa_be_wasm_peep_stub_loop(tail(xs), stub_m, outl_p, cstk, ldepth, cons(head(xs), acc))
    } else if (head(xs) == 16) {
        let ul = xa_obj_wasm_pp_uleb(tail(xs), 0, 1);
        let ent = stub_m.get(head(ul));
        if ((!ent.is_none()) && (al_eq(head(ent), sym("ld8")) || al_eq(head(ent), sym("ld32")))) {
            let m = xa_be_wasm_peep_stub_call(head(ul), ent, tail(ul), acc);
            xa_be_wasm_peep_stub_loop(head(m), stub_m, outl_p, cstk, ldepth, tail(m))
        } else if ((!ent.is_none()) && al_eq(head(ent), sym("rpair"))) {
            let m = xa_be_wasm_peep_rslot_pair(ent, tail(ul), acc);
            if (!m.is_none()) {
                xa_be_wasm_peep_stub_loop(head(m), stub_m, outl_p, cstk, ldepth, tail(m))
            } else {
                xa_be_wasm_peep_stub_loop(tail(ul), stub_m, outl_p, cstk, ldepth, xa_obj_wasm_call(head(ul), acc))
            }
        } else if ((!ent.is_none()) && al_eq(head(ent), sym("wpair"))) {
            let m = xa_be_wasm_peep_wslot_pair(ent, tail(ul), acc);
            if (!m.is_none()) {
                xa_be_wasm_peep_stub_loop(head(m), stub_m, outl_p, cstk, ldepth, tail(m))
            } else {
                xa_be_wasm_peep_stub_loop(tail(ul), stub_m, outl_p, cstk, ldepth, xa_obj_wasm_call(head(ul), acc))
            }
        } else if ((!ent.is_none()) && al_eq(head(ent), sym("pro")) && (!tail(ent).is_none())) {
            let sk = xa_obj_wasm_pp_skip_dbg(tail(ul), None);
            let r1 = head(sk);
            if (pairp(r1) && (!pairp(head(r1))) && (head(r1) == 26)) {
                xa_be_wasm_peep_stub_loop(tail(r1), stub_m, outl_p, cstk, ldepth, xa_obj_wasm_pp_revcat(reverse(tail(sk)), xa_obj_wasm_call(tail(ent), acc)))
            } else {
                xa_be_wasm_peep_stub_loop(tail(ul), stub_m, outl_p, cstk, ldepth, xa_obj_wasm_call(head(ul), acc))
            }
        } else {
            let cp = xa_obj_wasm_pp_copy_imm(16, tail(xs), cons(16, acc));
            xa_be_wasm_peep_stub_loop(head(cp), stub_m, outl_p, cstk, ldepth, tail(cp))
        }
    } else if ((head(xs) == 33) || (head(xs) == 34)) {
        let ta = (if (al_truthy(&(outl_p)) && (ldepth == 0)) { xa_be_wasm_match_tee(xs) } else { None });
        let m = if ta.is_none() {
            None
        } else {
            xa_be_wasm_peep_shl3_chk(nth(0, ta), nth(1, ta), nth(2, ta), stub_m, acc)
        };
        if (!m.is_none()) {
            xa_be_wasm_peep_stub_loop(head(m), stub_m, outl_p, cstk, ldepth, tail(m))
        } else {
            let cp = xa_obj_wasm_pp_copy_imm(head(xs), tail(xs), cons(head(xs), acc));
            xa_be_wasm_peep_stub_loop(head(cp), stub_m, outl_p, cstk, ldepth, tail(cp))
        }
    } else if (head(xs) == 66) {
        let m = al_or(
            if (al_truthy(&(outl_p)) && (ldepth == 0)) {
                xa_be_wasm_peep_tag_chk(tail(xs), stub_m, acc)
            } else {
                None
            },
            || xa_be_wasm_peep_vec_wr(tail(xs), stub_m, acc)
        );
        if (!m.is_none()) {
            xa_be_wasm_peep_stub_loop(head(m), stub_m, outl_p, cstk, ldepth, tail(m))
        } else {
            let cp = xa_obj_wasm_pp_copy_imm(66, tail(xs), cons(66, acc));
            xa_be_wasm_peep_stub_loop(head(cp), stub_m, outl_p, cstk, ldepth, tail(cp))
        }
    } else {
        let op = head(xs);
        let cp = xa_obj_wasm_pp_copy_imm(op, tail(xs), cons(op, acc));
        let cstk2 = (if (op == 3) { cons(true, cstk) } else { (if ((op == 2) || (op == 4) || (op == 6)) { cons(None, cstk) } else { (if ((op == 11) || (op == 24)) { (if pairp(cstk) { tail(cstk) } else { None }) } else { cstk }) }) });
        let ld2 = (if (op == 3) { al_wrap((ldepth + 1)) } else { (if (((op == 11) || (op == 24)) && pairp(cstk) && al_truthy(&(head(cstk)))) { al_wrap((ldepth - 1)) } else { ldepth }) });
        xa_be_wasm_peep_stub_loop(head(cp), stub_m, outl_p, cstk2, ld2, tail(cp))
    }
}

/// Run compact narrow-load / void-pro / tag-check / shl3 stub peephole on resolved forward body `xs`.
pub fn xa_be_wasm_peep_stub_loads(xs: Val, stub_m: Val, outl_p: Val) -> Val {
    if (stub_m.is_none() || (stub_m.len() == 0)) {
        xs
    } else {
        xa_be_wasm_peep_stub_loop(xs, stub_m, outl_p, None, 0, None)
    }
}

/// Drop pure-push + non-trapping unary op + `drop` (preserving `(dbg src)` markers), or return nil.
pub fn xa_be_wasm_peep_push_drop(after: Val, acc: Val) -> Val {
    let sk1 = xa_obj_wasm_pp_skip_dbg(after, acc);
    let r1 = head(sk1);
    if (!(pairp(r1) &&
        (!pairp(head(r1))) &&
        al_truthy(&({
            let u = head(r1);
            (
                (u == 69) ||
                (
                    (u == 80) ||
                    ((u == 167) || ((u == 172) || ((u == 173) || ((u == 194) || ((u == 195) || (u == 196))))))
                )
            )
        })))) {
        None
    } else {
        let sk2 = xa_obj_wasm_pp_skip_dbg(tail(r1), tail(sk1));
        let r2 = head(sk2);
        if (pairp(r2) && (!pairp(head(r2))) && (head(r2) == 26)) {
            cons(tail(r2), tail(sk2))
        } else {
            None
        }
    }
}

/// Scan entry prefix (walking through leading unconditional `block <bt>` openers) for immutable-param copies.
// local
fn xa_be_wasm_cf_entry_imm(xs: Val, np: Val, sc: Val, tc: Val, seen: Val, imm: Val) -> Val {
    if xs.is_none() {
        imm
    } else if pairp(head(xs)) {
        if al_eq(head(head(xs)), sym("dbg")) {
            xa_be_wasm_cf_entry_imm(tail(xs), np, sc, tc, seen, imm)
        } else {
            imm
        }
    } else if (head(xs) == 2) {
        let cp = xa_obj_wasm_pp_copy_imm(2, tail(xs), None);
        xa_be_wasm_cf_entry_imm(head(cp), np, sc, tc, seen, imm)
    } else if al_truthy(&(xa_obj_wasm_pp_copy_barrier_p(head(xs)))) {
        imm
    } else if (head(xs) == 32) {
        let r1 = xa_obj_wasm_pp_uleb(tail(xs), 0, 1);
        let v = head(r1);
        let sk = xa_obj_wasm_pp_skip_dbg(tail(r1), None);
        let r2 = head(sk);
        if (pairp(r2) && (!pairp(head(r2))) && (head(r2) == 33)) {
            let d1 = xa_obj_wasm_pp_uleb(tail(r2), 0, 1);
            let d = head(d1);
            let u0 = imm.get(v);
            let u = (if u0.is_none() { v } else { u0 });
            if ((d >= np) &&
                (!(d == u)) &&
                (sc.get(d) == 1) &&
                tc.get(d).is_none() &&
                seen.get(d).is_none() &&
                sc.get(u).is_none() &&
                tc.get(u).is_none()) {
                xa_be_wasm_cf_entry_imm(tail(d1), np, sc, tc, map_put(seen, v, true), map_put(imm, d, u))
            } else {
                xa_be_wasm_cf_entry_imm(tail(d1), np, sc, tc, map_put(seen, v, true), imm)
            }
        } else {
            xa_be_wasm_cf_entry_imm(tail(r1), np, sc, tc, map_put(seen, v, true), imm)
        }
    } else {
        let cp = xa_obj_wasm_pp_copy_imm(head(xs), tail(xs), None);
        xa_be_wasm_cf_entry_imm(head(cp), np, sc, tc, seen, imm)
    }
}

/// Invalidate all straight-line copy entries whose key or source equals written local `w`.
// local
fn xa_be_wasm_cf_kill(ks: Val, w: Val, av: Val) -> Val {
    if ks.is_none() {
        av
    } else if ((head(ks) == w) || (av.get(head(ks)) == w)) {
        xa_be_wasm_cf_kill(tail(ks), w, map_del(av, head(ks)))
    } else {
        xa_be_wasm_cf_kill(tail(ks), w, av)
    }
}

/// Forward straight-line local copies (including across `call`) and entry-prefix immutable-parameter aliases.
// local
fn xa_be_wasm_cf_rw(xs: Val, imm: Val, av: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if pairp(head(xs)) {
        xa_be_wasm_cf_rw(tail(xs), imm, av, cons(head(xs), acc))
    } else if (head(xs) == 32) {
        let r1 = xa_obj_wasm_pp_uleb(tail(xs), 0, 1);
        let v = head(r1);
        let u0 = {
            let h = imm.get(v);
            if h.is_none() {
                v
            } else {
                h
            }
        };
        let u = {
            let h = av.get(u0);
            if h.is_none() {
                u0
            } else {
                h
            }
        };
        let sk = xa_obj_wasm_pp_skip_dbg(tail(r1), None);
        let r2 = head(sk);
        if (pairp(r2) && (!pairp(head(r2))) && ((head(r2) == 33) || (head(r2) == 34))) {
            let op2 = head(r2);
            let d1 = xa_obj_wasm_pp_uleb(tail(r2), 0, 1);
            let d = head(d1);
            let da = xa_be_wasm_pcp_emit_dbg(reverse(tail(sk)), acc);
            if (d == u) {
                xa_be_wasm_cf_rw(tail(d1), imm, av, (if (op2 == 33) { da } else { xa_obj_wasm_local_get(u, da) }))
            } else {
                let av1 = map_put(xa_be_wasm_cf_kill(map_keys(av), d, av), d, u);
                let a1 = xa_obj_wasm_op_u(op2, d, xa_be_wasm_pcp_emit_dbg(reverse(tail(sk)), xa_obj_wasm_local_get(u, acc)));
                xa_be_wasm_cf_rw(tail(d1), imm, av1, a1)
            }
        } else {
            xa_be_wasm_cf_rw(tail(r1), imm, av, xa_obj_wasm_local_get(u, acc))
        }
    } else if ((head(xs) == 33) || (head(xs) == 34)) {
        let r1 = xa_obj_wasm_pp_uleb(tail(xs), 0, 1);
        let av1 = xa_be_wasm_cf_kill(map_keys(av), head(r1), av);
        xa_be_wasm_cf_rw(tail(r1), imm, av1, xa_obj_wasm_op_u(head(xs), head(r1), acc))
    } else {
        let op = head(xs);
        let cp = xa_obj_wasm_pp_copy_imm(op, tail(xs), cons(op, acc));
        let av1 = (if al_truthy(&(xa_obj_wasm_pp_copy_barrier_p(op))) { HashMap::new() } else { av });
        xa_be_wasm_cf_rw(head(cp), imm, av1, tail(cp))
    }
}

/// Entry-prefix immutable-param copy propagation and straight-line basic-block copy forwarding (pre-pp).
pub fn xa_be_wasm_peep_copy_fwd(xs: Val, np: Val) -> Val {
    let cnt = xa_be_wasm_peep_count(xs, HashMap::new(), HashMap::new(), HashMap::new());
    let imm = xa_be_wasm_cf_entry_imm(xs, np, nth(1, cnt), nth(2, cnt), HashMap::new(), HashMap::new());
    xa_be_wasm_cf_rw(xs, imm, HashMap::new(), None)
}

/// Swapped-operand equivalent for integer commutative/flippable binops and NaN-exact float comparisons, or -1.
// local
fn xa_be_wasm_pcp_swap_op(op: Val) -> Val {
    let i = xa_obj_wasm_pp_swap_binop(op);
    if (i >= 0) {
        i
    } else if ((op == 91) || (op == 92) || (op == 97) || (op == 98)) {
        op
    } else if ((op == 93) || (op == 95) || (op == 99) || (op == 101)) {
        al_wrap((op + 1))
    } else if ((op == 94) || (op == 96) || (op == 100) || (op == 102)) {
        al_wrap((op - 1))
    } else {
        -1
    }
}

/// Count `(loc 32 v)` reads across post-coloring forward stream `xs`.
// local
fn xa_be_wasm_pcp_gcnt(xs: Val, m: Val) -> Val {
    if xs.is_none() {
        m
    } else if pairp(head(xs)) {
        let x = head(xs);
        xa_be_wasm_pcp_gcnt(tail(xs), if (al_eq(head(x), sym("loc")) && (nth(1, x) == 32)) {
            xa_obj_wasm_pp_inc(m, nth(2, x))
        } else {
            m
        })
    } else {
        xa_be_wasm_pcp_gcnt(head(xa_obj_wasm_pp_copy_imm(head(xs), tail(xs), None)), m)
    }
}

/// Match one non-writing, non-branching +1 stack push in post-coloring stream `xs` (not reading `x`): `(rest . rev)`.
// local
fn xa_be_wasm_pcp_push(xs: Val, x: Val, stub_m: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        let it = head(xs);
        if pairp(it) {
            if (al_eq(head(it), sym("loc")) && (nth(1, it) == 32) && (!(nth(2, it) == x))) {
                cons(tail(xs), vec![it])
            } else if (al_eq(head(it), sym("call")) &&
                (nth(1, it) == 16) &&
                (!stub_m.is_none()) &&
                al_truthy(&({
                    let e = stub_m.get(nth(2, it));
                    (pairp(e) && (al_eq(head(e), sym("rslot")) || al_eq(head(e), sym("rpair"))))
                }))) {
                cons(tail(xs), vec![it])
            } else {
                None
            }
        } else if (it == 65) {
            let cp = xa_obj_wasm_pp_copy_imm(65, tail(xs), vec![65]);
            let nx = xa_be_wasm_pcp_next(head(cp), None);
            if ((!nx.is_none()) &&
                (!pairp(head(head(nx)))) &&
                (head(head(nx)) >= 40) &&
                (head(head(nx)) <= 53)) {
                let lop = head(head(nx));
                let a1 = xa_be_wasm_pcp_emit_dbg(reverse(tail(nx)), tail(cp));
                let cp2 = xa_obj_wasm_pp_copy_imm(lop, tail(head(nx)), cons(lop, a1));
                cons(head(cp2), tail(cp2))
            } else {
                cons(head(cp), tail(cp))
            }
        } else if ((it == 66) || (it == 67) || (it == 68) || (it == 35)) {
            let cp = xa_obj_wasm_pp_copy_imm(it, tail(xs), vec![it]);
            cons(head(cp), tail(cp))
        } else {
            None
        }
    }
}

/// Match `(loc 33 x); <push>; (loc 32 x); <swap-op>` in post-coloring stream: drop `set` when 1-use, else `tee`.
// local
fn xa_be_wasm_pcp_spg(rest: Val, x: Val, np: Val, gcnt: Val, stub_m: Val, acc: Val) -> Val {
    let nx1 = xa_be_wasm_pcp_next(rest, None);
    if nx1.is_none() {
        None
    } else {
        let p = xa_be_wasm_pcp_push(head(nx1), x, stub_m);
        if p.is_none() {
            None
        } else {
            let nx2 = xa_be_wasm_pcp_next(head(p), None);
            if (!((!nx2.is_none()) &&
                pairp(head(head(nx2))) &&
                al_eq(head(head(head(nx2))), sym("loc")) &&
                (nth(1, head(head(nx2))) == 32) &&
                (nth(2, head(head(nx2))) == x))) {
                None
            } else {
                let nx3 = xa_be_wasm_pcp_next(tail(head(nx2)), None);
                if (!((!nx3.is_none()) && (!pairp(head(head(nx3)))))) {
                    None
                } else {
                    let sw = xa_be_wasm_pcp_swap_op(head(head(nx3)));
                    if (sw < 0) {
                        None
                    } else {
                        let a0 = (if ((x >= np) && (gcnt.get(x) == 1)) { acc } else { cons(vec![sym("loc"), 34, x], acc) });
                        let a1 = xa_be_wasm_pcp_emit_dbg(reverse(tail(nx1)), a0);
                        let a2 = xa_be_wasm_pcp_emit_dbg(reverse(tail(p)), a1);
                        let a3 = xa_be_wasm_pcp_emit_dbg(reverse(tail(nx2)), a2);
                        let a4 = xa_be_wasm_pcp_emit_dbg(reverse(tail(nx3)), a3);
                        cons(tail(head(nx3)), cons(sw, a4))
                    }
                }
            }
        }
    }
}

/// Match `(const K); (loc 33 A); (const K); (loc 33 B)` -> `(const K); (loc 34 A); (loc 33 B)`.
// local
fn xa_be_wasm_pcp_dup_const(op: Val, rest: Val, acc: Val) -> Val {
    let cp1 = xa_obj_wasm_pp_copy_imm(op, rest, vec![op]);
    let nx1 = xa_be_wasm_pcp_next(head(cp1), None);
    if (!((!nx1.is_none()) &&
        pairp(head(head(nx1))) &&
        al_eq(head(head(head(nx1))), sym("loc")) &&
        (nth(1, head(head(nx1))) == 33))) {
        None
    } else {
        let a = nth(2, head(head(nx1)));
        let nx2 = xa_be_wasm_pcp_next(tail(head(nx1)), None);
        if (!((!nx2.is_none()) && (!pairp(head(head(nx2)))) && (head(head(nx2)) == op))) {
            None
        } else {
            let cp2 = xa_obj_wasm_pp_copy_imm(op, tail(head(nx2)), vec![op]);
            let nx3 = (if (tail(cp1) == tail(cp2)) { xa_be_wasm_pcp_next(head(cp2), None) } else { None });
            if ((!nx3.is_none()) &&
                pairp(head(head(nx3))) &&
                al_eq(head(head(head(nx3))), sym("loc")) &&
                (nth(1, head(head(nx3))) == 33)) {
                let b = nth(2, head(head(nx3)));
                let a1 = xa_be_wasm_pcp_emit_dbg(reverse(tail(cp1)), acc);
                let a2 = xa_be_wasm_pcp_emit_dbg(reverse(tail(nx1)), a1);
                let a3 = xa_be_wasm_pcp_emit_dbg(reverse(tail(nx2)), cons(vec![sym("loc"), 34, a], a2));
                let a4 = xa_be_wasm_pcp_emit_dbg(reverse(tail(nx3)), a3);
                cons(tail(head(nx3)), cons(vec![sym("loc"), 33, b], a4))
            } else {
                None
            }
        }
    }
}

/// Match `(loc 34 A); (loc 33 B); (loc 32 A|B)` -> `(loc 34 B); (loc 34 A)` or `(loc 34 A); (loc 34 B)`.
// local
fn xa_be_wasm_pcp_tee_set_get(a: Val, rest: Val, acc: Val) -> Val {
    let nx1 = xa_be_wasm_pcp_next(rest, None);
    if (!((!nx1.is_none()) &&
        pairp(head(head(nx1))) &&
        al_eq(head(head(head(nx1))), sym("loc")) &&
        (nth(1, head(head(nx1))) == 33))) {
        None
    } else {
        let b = nth(2, head(head(nx1)));
        let nx2 = xa_be_wasm_pcp_next(tail(head(nx1)), None);
        if (!((!nx2.is_none()) &&
            pairp(head(head(nx2))) &&
            al_eq(head(head(head(nx2))), sym("loc")) &&
            (nth(1, head(head(nx2))) == 32))) {
            None
        } else {
            let c = nth(2, head(head(nx2)));
            if ((c == a) && (!(a == b))) {
                let a1 = xa_be_wasm_pcp_emit_dbg(reverse(tail(nx1)), cons(vec![sym("loc"), 34, b], acc));
                let a2 = xa_be_wasm_pcp_emit_dbg(reverse(tail(nx2)), cons(vec![sym("loc"), 34, a], a1));
                cons(tail(head(nx2)), a2)
            } else if (c == b) {
                let a1 = xa_be_wasm_pcp_emit_dbg(reverse(tail(nx1)), cons(vec![sym("loc"), 34, a], acc));
                let a2 = xa_be_wasm_pcp_emit_dbg(reverse(tail(nx2)), cons(vec![sym("loc"), 34, b], a1));
                cons(tail(head(nx2)), a2)
            } else {
                None
            }
        }
    }
}

/// Match `(loc 32 S); (loc 33 A); (loc 32 S); (loc 33 B)` (`A != S`) -> `(loc 32 S); (loc 34 A); (loc 33 B)`.
// local
fn xa_be_wasm_pcp_dup_get(s: Val, rest: Val, acc: Val) -> Val {
    let nx1 = xa_be_wasm_pcp_next(rest, None);
    if (!((!nx1.is_none()) &&
        pairp(head(head(nx1))) &&
        al_eq(head(head(head(nx1))), sym("loc")) &&
        (nth(1, head(head(nx1))) == 33) &&
        (!(nth(2, head(head(nx1))) == s)))) {
        None
    } else {
        let a = nth(2, head(head(nx1)));
        let nx2 = xa_be_wasm_pcp_next(tail(head(nx1)), None);
        if (!((!nx2.is_none()) &&
            pairp(head(head(nx2))) &&
            al_eq(head(head(head(nx2))), sym("loc")) &&
            (nth(1, head(head(nx2))) == 32) &&
            (nth(2, head(head(nx2))) == s))) {
            None
        } else {
            let nx3 = xa_be_wasm_pcp_next(tail(head(nx2)), None);
            if ((!nx3.is_none()) &&
                pairp(head(head(nx3))) &&
                al_eq(head(head(head(nx3))), sym("loc")) &&
                (nth(1, head(head(nx3))) == 33)) {
                let b = nth(2, head(head(nx3)));
                let a1 = xa_be_wasm_pcp_emit_dbg(reverse(tail(nx1)), cons(vec![sym("loc"), 32, s], acc));
                let a2 = xa_be_wasm_pcp_emit_dbg(reverse(tail(nx2)), cons(vec![sym("loc"), 34, a], a1));
                let a3 = xa_be_wasm_pcp_emit_dbg(reverse(tail(nx3)), a2);
                cons(tail(head(nx3)), cons(vec![sym("loc"), 33, b], a3))
            } else {
                None
            }
        }
    }
}

/// Match surviving `i64.const 0; i64.ne` (`66 0 82`) -> `i64.eqz; i32.eqz` (or `i64.eqz` when followed by `i32.eqz`).
// local
fn xa_be_wasm_pcp_i64ne0(rest: Val, acc: Val) -> Val {
    if (!(pairp(rest) && (!pairp(head(rest))) && (head(rest) == 0))) {
        None
    } else {
        let nx1 = xa_be_wasm_pcp_next(tail(rest), None);
        if (!((!nx1.is_none()) && (!pairp(head(head(nx1)))) && (head(head(nx1)) == 82))) {
            None
        } else {
            let a1 = xa_be_wasm_pcp_emit_dbg(reverse(tail(nx1)), cons(80, acc));
            let nx2 = xa_be_wasm_pcp_next(tail(head(nx1)), None);
            if ((!nx2.is_none()) && (!pairp(head(head(nx2)))) && (head(head(nx2)) == 69)) {
                cons(tail(head(nx2)), xa_be_wasm_pcp_emit_dbg(reverse(tail(nx2)), a1))
            } else {
                cons(tail(head(nx1)), cons(69, a1))
            }
        }
    }
}

/// Match 0-arity pure producer `p-rev` followed by `(loc 33 X); <push Y>; (loc 32 X)` (`X >= np`, 1-use) -> `<push Y>; p-rev`.
// local
fn xa_be_wasm_pcp_sink_set(p_rev: Val, after: Val, np: Val, gcnt: Val, stub_m: Val, acc: Val) -> Val {
    let nx1 = xa_be_wasm_pcp_next(after, None);
    if (!((!nx1.is_none()) &&
        pairp(head(head(nx1))) &&
        al_eq(head(head(head(nx1))), sym("loc")) &&
        (nth(1, head(head(nx1))) == 33))) {
        None
    } else {
        let x = nth(2, head(head(nx1)));
        if (!((x >= np) && (gcnt.get(x) == 1))) {
            None
        } else {
            let nx2 = xa_be_wasm_pcp_next(tail(head(nx1)), None);
            if nx2.is_none() {
                None
            } else {
                let py = xa_be_wasm_pcp_push(head(nx2), x, stub_m);
                if py.is_none() {
                    None
                } else {
                    let nx3 = xa_be_wasm_pcp_next(head(py), None);
                    if ((!nx3.is_none()) &&
                        pairp(head(head(nx3))) &&
                        al_eq(head(head(head(nx3))), sym("loc")) &&
                        (nth(1, head(head(nx3))) == 32) &&
                        (nth(2, head(head(nx3))) == x)) {
                        let a1 = xa_be_wasm_pcp_emit_dbg(reverse(tail(nx1)), acc);
                        let a2 = xa_be_wasm_pcp_emit_dbg(reverse(tail(nx2)), a1);
                        let a3 = xa_be_wasm_pcp_emit_dbg(reverse(tail(py)), a2);
                        let a4 = xa_be_wasm_pcp_emit_dbg(reverse(tail(nx3)), a3);
                        cons(tail(head(nx3)), xa_be_wasm_pcp_emit_dbg(reverse(p_rev), a4))
                    } else {
                        None
                    }
                }
            }
        }
    }
}

/// Single pass of extended post-coloring peepholes over forward `(loc/call/dbg/byte)` stream `xs`.
// local
fn xa_be_wasm_pcp_ext_pass(xs: Val, np: Val, gcnt: Val, stub_m: Val, cstk: Val, acc: Val, chg: Val) -> Val {
    if xs.is_none() {
        cons(acc, chg)
    } else {
        let x = head(xs);
        if pairp(x) {
            if al_eq(head(x), sym("loc")) {
                let op = nth(1, x);
                let v = nth(2, x);
                let m = (if (op == 34) { xa_be_wasm_pcp_tee_set_get(v, tail(xs), acc) } else { (if (op == 33) { xa_be_wasm_pcp_spg(tail(xs), v, np, gcnt, stub_m, acc) } else { (if (op == 32) { al_or(
                    xa_be_wasm_pcp_dup_get(v, tail(xs), acc),
                    || al_or(
                        xa_be_wasm_pcp_sink_set(vec![x], tail(xs), np, gcnt, stub_m, acc),
                        || xa_be_wasm_pcp_sink2(vec![x], tail(xs), np, gcnt, stub_m, acc)
                    )
                ) } else { None }) }) });
                if (!m.is_none()) {
                    xa_be_wasm_pcp_ext_pass(head(m), np, gcnt, stub_m, cstk, tail(m), true)
                } else {
                    xa_be_wasm_pcp_ext_pass(tail(xs), np, gcnt, stub_m, cstk, cons(x, acc), chg)
                }
            } else {
                xa_be_wasm_pcp_ext_pass(tail(xs), np, gcnt, stub_m, cstk, cons(x, acc), chg)
            }
        } else if ((x == 65) || (x == 66)) {
            let cp0 = xa_obj_wasm_pp_copy_imm(x, tail(xs), vec![x]);
            let m = al_or(
                (if (x == 66) { xa_be_wasm_pcp_i64ne0(tail(xs), acc) } else { None }),
                || al_or(
                    xa_be_wasm_pcp_dup_const(x, tail(xs), acc),
                    || al_or(
                        xa_be_wasm_pcp_sink_set(tail(cp0), head(cp0), np, gcnt, stub_m, acc),
                        || xa_be_wasm_pcp_sink2(tail(cp0), head(cp0), np, gcnt, stub_m, acc)
                    )
                )
            );
            if (!m.is_none()) {
                xa_be_wasm_pcp_ext_pass(head(m), np, gcnt, stub_m, cstk, tail(m), true)
            } else {
                xa_be_wasm_pcp_ext_pass(head(cp0), np, gcnt, stub_m, cstk, xa_be_wasm_pcp_emit_dbg(reverse(tail(cp0)), acc), chg)
            }
        } else if (x == 69) {
            let m = xa_be_wasm_pcp_eqz(tail(xs), cstk, acc);
            if (!m.is_none()) {
                xa_be_wasm_pcp_ext_pass(head(m), np, gcnt, stub_m, cstk, tail(m), true)
            } else {
                xa_be_wasm_pcp_ext_pass(tail(xs), np, gcnt, stub_m, cstk, cons(69, acc), chg)
            }
        } else if (x == 167) {
            let m = xa_be_wasm_peep_wrap_ext(tail(xs), acc);
            if (!m.is_none()) {
                xa_be_wasm_pcp_ext_pass(nth(0, m), np, gcnt, stub_m, cstk, nth(2, m), true)
            } else {
                xa_be_wasm_pcp_ext_pass(tail(xs), np, gcnt, stub_m, cstk, cons(167, acc), chg)
            }
        } else {
            let cp = xa_obj_wasm_pp_copy_imm(x, tail(xs), cons(x, acc));
            let cstk2 = (if (x == 2) { cons(
                (if (pairp(tail(xs)) && (!pairp(head(tail(xs)))) && (head(tail(xs)) == 64)) { 0 } else { 2 }),
                cstk
            ) } else { (if (x == 3) { cons(
                (if (pairp(tail(xs)) && (!pairp(head(tail(xs)))) && (head(tail(xs)) == 64)) { 1 } else { 2 }),
                cstk
            ) } else { (if ((x == 4) || (x == 6)) { cons(2, cstk) } else { (if ((x == 11) || (x == 24)) { (if pairp(cstk) { tail(cstk) } else { None }) } else { cstk }) }) }) });
            xa_be_wasm_pcp_ext_pass(head(cp), np, gcnt, stub_m, cstk2, tail(cp), chg)
        }
    }
}

/// Fixpoint driver for extended post-coloring peepholes on reversed `crev`.
// local
fn xa_be_wasm_pcp_ext_fix(crev: Val, np: Val, stub_m: Val, fuel: Val) -> Val {
    if (fuel <= 0) {
        crev
    } else {
        let fwd = reverse(crev);
        let gcnt = xa_be_wasm_pcp_gcnt(fwd, HashMap::new());
        let r = xa_be_wasm_pcp_ext_pass(fwd, np, gcnt, stub_m, None, None, None);
        if (!al_truthy(&(tail(r)))) {
            head(r)
        } else {
            xa_be_wasm_pcp_ext_fix(xa_be_wasm_post_color_peep(head(r)), np, stub_m, al_wrap((fuel - 1)))
        }
    }
}

/// Run extended post-coloring peepholes (tee-set-get, duplicate const/get stores, generalized spg, i64ne0) on `crev`.
pub fn xa_be_wasm_pcp_ext(crev: Val, np: Val, stub_m: Val) -> Val {
    xa_be_wasm_pcp_ext_fix(crev, np, stub_m, 4)
}

