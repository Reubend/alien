// [Alien pure view (rust) | 208 fns, 0 structs | 0 effectful]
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

/// Fast-path predicate for common pure/read-only AIR-H and AIR-L ops that never act as GVN memory/GC barriers
/// when carrying no attribute overrides, dispatching by 1st and 3rd character to avoid xa-air-op-info scans.
pub fn xa_air_opt_gvn_nonbarrier_fast_p(op: Val) -> Val {
    if (op.len() < 3) {
        None
    } else {
        let c0 = al_at(op, 0);
        let c2 = al_at(op, 2);
        if (c0 == 104) {
            if (c2 == 99) {
                ((op == "h.const") || ((op == "h.car") || (op == "h.cdr")))
            } else if (c2 == 101) {
                (op == "h.eq")
            } else if (c2 == 102) {
                (
                    (op == "h.fx.add") ||
                    (
                        (op == "h.fx.sub") ||
                        (
                            (op == "h.fx.mul") ||
                            (
                                (op == "h.fx.and") ||
                                (
                                    (op == "h.fx.or") ||
                                    (
                                        (op == "h.fx.xor") ||
                                        (
                                            (op == "h.fx.shl") ||
                                            (
                                                (op == "h.fx.shr") ||
                                                (
                                                    (op == "h.fx.eq") ||
                                                    ((op == "h.fx.lt") || ((op == "h.fx.gt") || ((op == "h.fx.le") || (op == "h.fx.ge"))))
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            } else if (c2 == 105) {
                (op == "h.is")
            } else if (c2 == 110) {
                (op == "h.null?")
            } else if (c2 == 114) {
                (op == "h.refine")
            } else if (c2 == 115) {
                ((op == "h.str.len") || (op == "h.str.byte"))
            } else if (c2 == 118) {
                ((op == "h.vec.len") || (op == "h.vec.ref"))
            } else {
                None
            }
        } else if (!(c0 == 108)) {
            None
        } else if (c2 == 97) {
            ((op == "l.add") || ((op == "l.and") || (op == "l.add.ovf")))
        } else if (c2 == 101) {
            (op == "l.eq")
        } else if (c2 == 102) {
            (
                (op == "l.fix.word") ||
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
                                                    ((op == "l.fmsub") || ((op == "l.fcmp") || ((op == "l.fmin") || (op == "l.fmax"))))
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
        } else if (c2 == 103) {
            ((op == "l.gt") || (op == "l.ge"))
        } else if (c2 == 108) {
            (
                (op == "l.load") ||
                ((op == "l.loadx") || ((op == "l.load.imm") || ((op == "l.lt") || (op == "l.le"))))
            )
        } else if (c2 == 109) {
            ((op == "l.mul") || (op == "l.mul.ovf"))
        } else if (c2 == 110) {
            ((op == "l.ne") || ((op == "l.neg") || (op == "l.not")))
        } else if (c2 == 111) {
            (op == "l.or")
        } else if (c2 == 115) {
            (
                (op == "l.sub") ||
                (
                    (op == "l.sub.ovf") ||
                    (
                        (op == "l.shl") ||
                        ((op == "l.shr") || ((op == "l.sar") || ((op == "l.select") || (op == "l.sext"))))
                    )
                )
            )
        } else if (c2 == 116) {
            ((op == "l.tag") || (op == "l.tc.load"))
        } else if (c2 == 117) {
            ((op == "l.ult") || ((op == "l.ule") || ((op == "l.ugt") || (op == "l.uge"))))
        } else if (c2 == 118) {
            (op == "l.val.bits")
        } else if (c2 == 120) {
            (op == "l.xor")
        } else if (c2 == 122) {
            (op == "l.zext")
        } else {
            None
        }
    }
}

/// Reuse is bounded by calls, allocation, mutation, synchronization and GC. In particular,
/// raw l.val.bits (and raw loads from heap memory) must not be kept live across a safepoint.
pub fn xa_air_opt_gvn_barrier_p(op: Val, attrs: Val) -> Val {
    if (attrs.is_none() && al_truthy(&(xa_air_opt_gvn_nonbarrier_fast_p(op)))) {
        None
    } else {
        let info = xa_air_op_info(op);
        if info.is_none() {
            true
        } else {
            if (!((nth(4, info) & 158) == 0)) {
                true
            } else {
                if (!((nth(5, info) & 193) == 0)) {
                    true
                } else {
                    if (op == "l.gc.check") {
                        true
                    } else {
                        (if (op == "h.case") { true } else { xa_air_opt_gvn_special_attrs_p(attrs) })
                    }
                }
            }
        }
    }
}

/// Explicit effects, reuse, or safepoints must not be discarded or crossed by GVN.
pub fn xa_air_opt_gvn_special_attrs_p(attrs: Val) -> Val {
    if (!pairp(attrs)) {
        None
    } else if al_truthy(&(xa_air_opt_gvn_special_key_p(head(attrs)))) {
        true
    } else {
        xa_air_opt_gvn_special_attrs_p(tail(attrs))
    }
}

/// Tests one attribute entry (an atom, or a list headed by its key) against eff/effects/safepoint/reuse.
pub fn xa_air_opt_gvn_special_key_p(it: Val) -> Val {
    let k = (if pairp(it) { head(it) } else { it }).to_string();
    ((k == "eff") || ((k == "effects") || ((k == "safepoint") || (k == "reuse"))))
}

/// Tests whether an attribute or fact list has an entry keyed `key` (an atom, or a list headed by it), matching
/// xa-air-v-has-tag-p without printing list entries.
pub fn xa_air_opt_tags_has_p(items: Val, key: Val) -> Val {
    if (!pairp(items)) {
        None
    } else if ((if pairp(head(items)) { head(head(items)) } else { head(items) }).to_string() == key) {
        true
    } else {
        xa_air_opt_tags_has_p(tail(items), key)
    }
}

/// True for AIR-H numeric comparison opcodes that are total, NaN-free, and trap-free when both operands carry fix facts.
pub fn xa_air_opt_h_fix2_cmp_p(op: Val) -> Val {
    if ((op.len() < 4) || (!(al_at(op, 0) == 104))) {
        None
    } else {
        let c2 = al_at(op, 2);
        if (c2 == 108) {
            ((op == "h.lt") || (op == "h.le"))
        } else if (c2 == 103) {
            ((op == "h.gt") || (op == "h.ge"))
        } else if (c2 == 110) {
            (op == "h.num.eq")
        } else if (c2 == 102) {
            (
                (op == "h.fx.lt") ||
                ((op == "h.fx.le") || ((op == "h.fx.gt") || ((op == "h.fx.ge") || (op == "h.fx.eq"))))
            )
        } else {
            None
        }
    }
}

/// Scans `attrs` once to confirm both `(k0 "fix")` and `(k1 "fix")` are present (`bits`: 1=k0, 2=k1).
pub fn xa_air_opt_h_both_fix_attrs_loop(attrs: Val, bits: Val) -> Val {
    if (bits == 3) {
        true
    } else if (!pairp(attrs)) {
        None
    } else {
        let it = head(attrs);
        if (pairp(it) && pairp(tail(it)) && (nth(1, it) == "fix")) {
            let k = (if stringp(head(it)) { head(it) } else { head(it).to_string() });
            if (k == "k0") {
                xa_air_opt_h_both_fix_attrs_loop(tail(attrs), (bits | 1))
            } else if (k == "k1") {
                xa_air_opt_h_both_fix_attrs_loop(tail(attrs), (bits | 2))
            } else {
                xa_air_opt_h_both_fix_attrs_loop(tail(attrs), bits)
            }
        } else {
            xa_air_opt_h_both_fix_attrs_loop(tail(attrs), bits)
        }
    }
}

/// True when `attrs` carries both `(k0 "fix")` and `(k1 "fix")` from AIR-H fact narrowing.
pub fn xa_air_opt_h_both_fix_attrs_p(attrs: Val) -> Val {
    (if pairp(attrs) { xa_air_opt_h_both_fix_attrs_loop(attrs, 0) } else { None })
}

/// Returns the logical complement predicate key for AIR-H fixnum and AIR-L integer comparisons, else nil.
pub fn xa_air_opt_gvn_neg_key(key: Val) -> Val {
    if ((!stringp(key)) || (key.len() < 5)) {
        None
    } else if ((al_at(key, 0) == 104) && (key.len() >= 11) && (al_at(key, 2) == 102)) {
        let p = (&key[0..11] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        if (p == "h.fxcmp.lt:") {
            concat("h.fxcmp.ge:", (&key[11..key.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
        } else if (p == "h.fxcmp.ge:") {
            concat("h.fxcmp.lt:", (&key[11..key.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
        } else if (p == "h.fxcmp.le:") {
            concat("h.fxcmp.gt:", (&key[11..key.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
        } else if (p == "h.fxcmp.gt:") {
            concat("h.fxcmp.le:", (&key[11..key.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
        } else {
            None
        }
    } else if ((al_at(key, 0) == 108) && (al_at(key, 1) == 46)) {
        xa_air_opt_gvn_neg_l_key(key)
    } else {
        None
    }
}

/// Selects only single-result expressions whose reuse never creates an effect or hoists a trap,
/// dispatching by prefix character to avoid scanning all op names on every instruction.
pub fn xa_air_opt_gvn_op_p(op: Val, hi: Val) -> Val {
    if (op.len() < 3) {
        None
    } else {
        let c0 = al_at(op, 0);
        let c2 = al_at(op, 2);
        if al_truthy(&(hi)) {
            if (c0 == 104) {
                (if (c2 == 99) { ((op == "h.car") || (op == "h.cdr")) } else { (if (c2 == 102) { (
                    (op == "h.fx.lt") ||
                    ((op == "h.fx.le") || ((op == "h.fx.gt") || ((op == "h.fx.ge") || (op == "h.fx.eq"))))
                ) } else { (if (c2 == 103) { ((op == "h.gt") || (op == "h.ge")) } else { (if (c2 == 105) { (op == "h.is") } else { (if (c2 == 108) { ((op == "h.lt") || (op == "h.le")) } else { (if (c2 == 110) { ((op == "h.null?") || (op == "h.num.eq")) } else { (if (c2 == 115) { ((op == "h.str.len") || (op == "h.str.byte")) } else { (if (c2 == 118) { (op == "h.vec.len") } else { None }) }) }) }) }) }) }) })
            } else {
                None
            }
        } else {
            if (c0 == 108) {
                al_or(
                    (if (c2 == 97) { (op == "l.and") } else { (if (c2 == 101) { (op == "l.eq") } else { (if (c2 == 102) { (op == "l.fix.word") } else { (if (c2 == 103) { ((op == "l.gt") || (op == "l.ge")) } else { (if (c2 == 105) { (op == "l.i64.to.ptr") } else { (if (c2 == 108) { ((op == "l.load.imm") || ((op == "l.load") || ((op == "l.lt") || (op == "l.le")))) } else { (if (c2 == 110) { (op == "l.ne") } else { (if (c2 == 117) { ((op == "l.ult") || ((op == "l.ule") || ((op == "l.ugt") || (op == "l.uge")))) } else { (if (c2 == 118) { (op == "l.val.bits") } else { None }) }) }) }) }) }) }) }) }),
                    || xa_air_opt_gvn_arith_op_p(op)
                )
            } else {
                None
            }
        }
    }
}

/// Total, effect-free and trap-free AIR-L arithmetic, bitwise, shift, width-change, bitcast and float opcodes that
/// GVN keys by opcode and operands (xa-air-opt-gvn-arith-key): equal operands give equal results, so a dominating
/// computation can replace a recomputation (float ops included: IEEE results are deterministic for fixed operands).
pub fn xa_air_opt_gvn_arith_op_p(op: Val) -> Val {
    let c2 = (if (op.len() < 4) { 0 } else { al_at(op, 2) });
    if (c2 == 97) {
        ((op == "l.add") || (op == "l.and"))
    } else if (c2 == 98) {
        (op == "l.bitcast")
    } else if (c2 == 99) {
        ((op == "l.cvt.f64.i64") || (op == "l.cvt.i64.f64"))
    } else if (c2 == 102) {
        (
            (op == "l.fadd") ||
            (
                (op == "l.fmul") ||
                (
                    (op == "l.fsub") ||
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
                                        ((op == "l.fma") || ((op == "l.fmsub") || ((op == "l.fmin") || (op == "l.fmax"))))
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    } else if (c2 == 109) {
        ((op == "l.mul") || (op == "l.mulh"))
    } else if (c2 == 110) {
        ((op == "l.neg") || (op == "l.not"))
    } else if (c2 == 111) {
        (op == "l.or")
    } else if (c2 == 115) {
        (
            (op == "l.sar") ||
            ((op == "l.shl") || ((op == "l.shr") || ((op == "l.sub") || (op == "l.sext"))))
        )
    } else if (c2 == 116) {
        (op == "l.trunc")
    } else if (c2 == 117) {
        (op == "l.umulh")
    } else if (c2 == 120) {
        (op == "l.xor")
    } else if (c2 == 122) {
        (op == "l.zext")
    } else {
        None
    }
}

/// Key fragment of one operand of a GVN arithmetic op: `v<len>:<name>` for a variable, `i<n>;` for an integer,
/// `f<text>;` for a float immediate and `t<type>;` for a scalar type operand; nil for any other operand (no key).
pub fn xa_air_opt_gvn_arith_opnd_key(a: Val) -> Val {
    let tag = xa_air_v_op_tag(a);
    let x = xa_air_v_op_arg1(a);
    if (al_eq(tag, sym("var")) && stringp(x)) {
        concat("v", x.len().to_string(), ":", x)
    } else if (al_eq(tag, sym("imm-i")) && numberp(x)) {
        concat("i", x.to_string(), ";")
    } else if (al_eq(tag, sym("imm-f")) && stringp(x)) {
        concat("f", x, ";")
    } else if (al_eq(tag, sym("imm-type")) && stringp(x)) {
        concat("t", x, ";")
    } else {
        None
    }
}

/// GVN key of an arithmetic op (xa-air-opt-gvn-arith-op-p): `acc` (`#`, the opcode and `|`) followed by every
/// operand's self-delimiting fragment, so distinct operand lists never share a key; nil when an operand has no
/// fragment. The `#` prefix marks the entry barrier-sensitive (xa-air-opt-gvn-barrier-safe-key-p) whatever its type.
pub fn xa_air_opt_gvn_arith_key(args: Val, acc: Val) -> Val {
    if args.is_none() {
        acc
    } else {
        let k = xa_air_opt_gvn_arith_opnd_key(head(args));
        if k.is_none() {
            None
        } else {
            xa_air_opt_gvn_arith_key(tail(args), concat(acc, k))
        }
    }
}

/// Keys a proven-fixnum AIR-H comparison under canonical `h.fxcmp.<op>:` prefixes.
pub fn xa_air_opt_gvn_fxcmp_key(op: Val, a: Val, b: Val) -> Val {
    let atag = xa_air_v_op_tag(a);
    let btag = xa_air_v_op_tag(b);
    let ck = (if ((op == "h.lt") || (op == "h.fx.lt")) { "h.fxcmp.lt" } else { (if ((op == "h.ge") || (op == "h.fx.ge")) { "h.fxcmp.ge" } else { (if ((op == "h.le") || (op == "h.fx.le")) { "h.fxcmp.le" } else { (if ((op == "h.gt") || (op == "h.fx.gt")) { "h.fxcmp.gt" } else { (if ((op == "h.num.eq") || (op == "h.fx.eq")) { "h.fxcmp.eq" } else { None }) }) }) }) });
    if ck.is_none() {
        None
    } else if (al_eq(atag, sym("var")) && al_eq(btag, sym("var"))) {
        let an = xa_air_v_op_arg1(a);
        concat(ck, ":v", an.len().to_string(), ":", an, xa_air_v_op_arg1(b))
    } else if (al_eq(atag, sym("var")) && al_eq(btag, sym("imm-i"))) {
        concat(ck, ":vi:", xa_air_v_op_arg1(a), ":", xa_air_v_op_arg1(b).to_string())
    } else if (al_eq(atag, sym("imm-i")) && al_eq(btag, sym("var"))) {
        concat(ck, ":iv:", xa_air_v_op_arg1(a).to_string(), ":", xa_air_v_op_arg1(b))
    } else {
        None
    }
}

/// Keys AIR-L integer comparison tests, canonicalizing only symmetric equality/inequality (`l.eq`/`l.ne`).
pub fn xa_air_opt_gvn_test_key(op: Val, a: Val, b: Val) -> Val {
    if (al_eq(xa_air_v_op_tag(a), sym("var")) && al_eq(xa_air_v_op_tag(b), sym("imm-i"))) {
        concat(op, ":i", xa_air_v_op_arg1(b).to_string(), ":", xa_air_v_op_arg1(a))
    } else if (al_eq(xa_air_v_op_tag(b), sym("var")) && al_eq(xa_air_v_op_tag(a), sym("imm-i"))) {
        concat(op, (if ((op == "l.eq") || (op == "l.ne")) { ":i" } else { ":ri" }), xa_air_v_op_arg1(a).to_string(), ":", xa_air_v_op_arg1(b))
    } else if (al_eq(xa_air_v_op_tag(a), sym("var")) && al_eq(xa_air_v_op_tag(b), sym("var"))) {
        let an = xa_air_v_op_arg1(a);
        concat(op, ":v", an.len().to_string(), ":", an, xa_air_v_op_arg1(b))
    } else {
        None
    }
}

/// Keys an eligible expression; length-prefix the arbitrary part of a two-name key. AIR-L arithmetic ops
/// (xa-air-opt-gvn-arith-op-p), single-operand ones included, always take their `#` key (xa-air-opt-gvn-arith-key).
pub fn xa_air_opt_gvn_key(op: Val, args: Val, attrs: Val, hi: Val, valtbl: Val) -> Val {
    let a = head(args);
    let b = head(tail(args));
    let atag = xa_air_v_op_tag(a);
    let btag = xa_air_v_op_tag(b);
    if ((!al_truthy(&(hi))) && (op == "l.i64.to.ptr")) {
        if (pairp(args) && tail(args).is_none() && al_eq(atag, sym("var"))) {
            if attrs.is_none() {
                concat("#l.i64.to.ptr|0|", xa_air_v_op_arg1(a))
            } else if (attrs == vec![vec!["cap", "ffi"]]) {
                concat("#l.i64.to.ptr|ffi|", xa_air_v_op_arg1(a))
            } else {
                None
            }
        } else {
            None
        }
    } else if (pairp(args) &&
        tail(args).is_none() &&
        al_eq(atag, sym("var")) &&
        (al_truthy(&(hi)) || (!al_truthy(&(xa_air_opt_gvn_arith_op_p(op)))))) {
        concat(op, ":", xa_air_v_op_arg1(a))
    } else if (al_truthy(&(hi)) && (op == "h.is") && al_eq(atag, sym("imm-kind")) && al_eq(btag, sym("var"))) {
        concat(op, ":", xa_air_v_op_arg1(a), ":", xa_air_v_op_arg1(b))
    } else if (al_truthy(&(hi)) &&
        (op == "h.str.byte") &&
        al_eq(atag, sym("var")) &&
        (al_eq(btag, sym("var")) || al_eq(btag, sym("imm-i")))) {
        let an = xa_air_v_op_arg1(a);
        if al_eq(btag, sym("var")) {
            concat("h.str.byte:v", an.len().to_string(), ":", an, xa_air_v_op_arg1(b))
        } else {
            concat("h.str.byte:i", xa_air_v_op_arg1(b).to_string(), ":", an)
        }
    } else if (al_truthy(&(hi)) &&
        al_truthy(&(xa_air_opt_h_fix2_cmp_p(op))) &&
        al_truthy(&(xa_air_opt_h_both_fix_attrs_p(attrs)))) {
        xa_air_opt_gvn_fxcmp_key(op, a, b)
    } else if ((!al_truthy(&(hi))) && (op == "l.and") && al_eq(atag, sym("var")) && al_eq(btag, sym("imm-i"))) {
        let k = xa_air_v_op_arg1(b);
        if (k == 7) {
            concat("l.and:7:", xa_air_v_op_arg1(a))
        } else if (k == 248) {
            concat("l.and:248:", xa_air_v_op_arg1(a))
        } else {
            xa_air_opt_gvn_arith_key(args, "#l.and|")
        }
    } else if ((!al_truthy(&(hi))) && attrs.is_none() && al_truthy(&(xa_air_opt_l_cmp_op_p(op)))) {
        xa_air_opt_gvn_test_key(op, a, b)
    } else if ((!al_truthy(&(hi))) &&
        ((op == "l.load.imm") || (op == "l.load")) &&
        al_eq(atag, sym("imm-type")) &&
        (al_eq(btag, sym("var")) || al_eq(btag, sym("imm-data"))) &&
        al_eq(xa_air_v_op_tag(nth(2, args)), sym("imm-i")) &&
        ((op == "l.load.imm") ||
            al_eq(btag, sym("imm-data")) ||
            al_truthy(&(xa_air_v_type_is_p(xa_air_v_val_type(xa_air_v_op_arg1(b), valtbl), "val"))) ||
            al_truthy(&(xa_air_v_has_fact_p(xa_air_v_val_facts(xa_air_v_op_arg1(b), valtbl), "immutable"))))) {
        let ty = xa_air_v_op_arg1(a);
        concat(op, (if al_eq(btag, sym("var")) { ":var:" } else { ":data:" }), (xa_air_v_op_arg1(nth(2, args))).to_string(), ":", (if stringp(ty) { ty } else { format_sexp(ty) }), ":", xa_air_v_op_arg1(b))
    } else if ((!al_truthy(&(hi))) && al_truthy(&(xa_air_opt_gvn_arith_op_p(op)))) {
        xa_air_opt_gvn_arith_key(args, concat("#", op, "|"))
    } else {
        None
    }
}

/// Scans for at least two potentially reusable expressions before building predecessor maps.
pub fn xa_air_opt_gvn_cands_insts(insts: Val, i: Val, n: Val, seen: Val, hi: Val) -> Val {
    if ((i >= n) || (seen >= 2)) {
        seen
    } else {
        let op0 = xa_air_inst_op(al_vec_ref(insts, i));
        let op = (if stringp(op0) { op0 } else { op0.to_string() });
        xa_air_opt_gvn_cands_insts(insts, al_wrap((i + 1)), n, (if al_truthy(&(xa_air_opt_gvn_op_p(op, hi))) { al_wrap((seen + 1)) } else { seen }), hi)
    }
}

/// Avoids a dataflow pass on functions too small to have a redundant expression.
pub fn xa_air_opt_gvn_cands_blks_p(blocks: Val, b: Val, nb: Val, seen: Val, hi: Val) -> Val {
    if (seen >= 2) {
        true
    } else if (b >= nb) {
        None
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
        let nseen = xa_air_opt_gvn_cands_insts(insts, 0, insts.len(), seen, hi);
        xa_air_opt_gvn_cands_blks_p(blocks, al_wrap((b + 1)), nb, nseen, hi)
    }
}

/// Source blocks are visited once, with all of a source's edges processed together. A duplicate can only be
/// the head of the predecessor list. Do not scan the accumulated fan-in of shared traps and switch targets.
// local
fn xa_air_opt_gvn_pred_add(s: Val, b: i64, m: Val) -> Val {
    let prev = m.get(s);
    if al_eq(prev, sym("handler")) {
        m
    } else if (pairp(prev) && (head(prev) == b)) {
        m
    } else {
        map_put(m, s, cons(b, prev))
    }
}

/// Records a source block's blk-ref and sw-arm targets during the single RPO visit to that source.
// local
fn xa_air_opt_l_spred_args(args: Val, b: i64, blkidx: Val, spred_m: Val) -> Val {
    if args.is_none() {
        spred_m
    } else {
        let a = head(args);
        let tag = (if pairp(a) { head(a) } else { None });
        let s = (if al_eq(tag, sym("blk-ref")) { blkidx.get(nth(1, a)) } else { (if al_eq(tag, sym("sw-arm")) { {
            let bref = nth(2, a);
            if (pairp(bref) && al_eq(head(bref), sym("blk-ref"))) {
                blkidx.get(nth(1, bref))
            } else {
                None
            }
        } } else { None }) });
        xa_air_opt_l_spred_args(tail(args), b, blkidx, (if s.is_none() { spred_m } else { xa_air_opt_gvn_pred_add(s, b, spred_m) }))
    }
}

/// Marks body-level transfers because they do not execute the source block's normal exit.
pub fn xa_air_opt_gvn_abnormal_args(args: Val, blkidx: Val, preds: Val) -> Val {
    if args.is_none() {
        preds
    } else {
        let a = head(args);
        let ref_ = (if al_eq(xa_air_v_op_tag(a), sym("sw-arm")) { nth(2, a) } else { a });
        let s = (if al_eq(xa_air_v_op_tag(ref_), sym("blk-ref")) { blkidx.get(nth(1, ref_)) } else { None });
        xa_air_opt_gvn_abnormal_args(tail(args), blkidx, (if s.is_none() { preds } else { map_put(preds, s, sym("handler")) }))
    }
}

/// Marks handler targets so they cannot inherit a source block's normal-exit state.
/// h.case is a body-level dispatch outside the optimizer's normal RPO model; skip GVN for that function.
pub fn xa_air_opt_gvn_body_preds(insts: Val, i: Val, n: Val, blkidx: Val, preds: Val) -> Val {
    if (i >= n) {
        preds
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins);
        if ((op == "h.case") || al_eq(op, sym("h.case"))) {
            None
        } else if ((op == "h.catch.enter") || al_eq(op, sym("h.catch.enter"))) {
            xa_air_opt_gvn_body_preds(insts, al_wrap((i + 1)), n, blkidx, xa_air_opt_gvn_abnormal_args(xa_air_inst_args(ins), blkidx, preds))
        } else {
            xa_air_opt_gvn_body_preds(insts, al_wrap((i + 1)), n, blkidx, preds)
        }
    }
}

/// Builds predecessor lists from reachable blocks, rejecting unmodelled transfers in the same scan.
pub fn xa_air_opt_gvn_preds(rpo: Val, blocks: Val, blkidx: Val, preds: Val) -> Val {
    if (preds.is_none() || rpo.is_none()) {
        preds
    } else {
        let b = head(rpo);
        let blk = al_vec_ref(blocks, b);
        let term = xa_air_blk_term(blk);
        let p1 = if term.is_none() {
            preds
        } else {
            xa_air_opt_l_spred_args(xa_air_term_args(term), b, blkidx, preds)
        };
        let insts = xa_air_blk_insts(blk);
        xa_air_opt_gvn_preds(tail(rpo), blocks, blkidx, xa_air_opt_gvn_body_preds(insts, 0, insts.len(), blkidx, p1))
    }
}

/// Records a value and its guaranteed facts so reuse cannot discard a stronger SSA fact.
pub fn xa_air_opt_gvn_def(dst: Val, facts: Val) -> Val {
    vec![xa_air_v_dst_name(dst), xa_air_v_dst_type(dst), facts]
}

/// Copies an unchanged prefix into a reverse accumulator once GVN first edits a block.
pub fn xa_air_opt_gvn_prefix(insts: Val, i: Val, end: Val, acc: Val) -> Val {
    if (i >= end) {
        acc
    } else {
        xa_air_opt_gvn_prefix(insts, al_wrap((i + 1)), end, cons(al_vec_ref(insts, i), acc))
    }
}

/// True for GVN keys that depend on a load from heap, raw memory, or TLS (`l.load`, `l.loadx`, `l.tc.load`).
/// `l.load.imm` reads an immutable static and is left pure. Predicate aliases (keys prefixed with `?`) are
/// classified by their underlying expression key so complementary branch facts stay consistent.
pub fn xa_air_opt_gvn_key_mem_p(key: String) -> Val {
    if (!stringp(key)) {
        None
    } else {
        let n = key.len();
        let off = (if ((n > 0) && (al_at(key, 0) == 63)) { 1 } else { 0 });
        if (n >= al_wrap((off + 7))) {
            if (al_at(key, off) == 108) {
                if (al_at(key, al_wrap((off + 1))) == 46) {
                    al_or(
                        if (al_at(key, al_wrap((off + 2))) == 108) {
                            if (al_at(key, al_wrap((off + 3))) == 111) {
                                if (al_at(key, al_wrap((off + 4))) == 97) {
                                    if (al_at(key, al_wrap((off + 5))) == 100) {
                                        {
                                            let c6 = al_at(key, al_wrap((off + 6)));
                                            (
                                                (c6 == 58) ||
                                                ((c6 == 120) && ((n >= al_wrap((off + 8))) && (al_at(key, al_wrap((off + 7))) == 58)))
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
                        },
                        || (
                            (n >= al_wrap((off + 10))) &&
                            (
                                (al_at(key, al_wrap((off + 2))) == 116) &&
                                (
                                    (al_at(key, al_wrap((off + 3))) == 99) &&
                                    (
                                        (al_at(key, al_wrap((off + 4))) == 46) &&
                                        (
                                            (al_at(key, al_wrap((off + 5))) == 108) &&
                                            (
                                                (al_at(key, al_wrap((off + 6))) == 111) &&
                                                (
                                                    (al_at(key, al_wrap((off + 7))) == 97) &&
                                                    ((al_at(key, al_wrap((off + 8))) == 100) && (al_at(key, al_wrap((off + 9))) == 58))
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
        }
    }
}

/// True when a stored pmap entry's dst type is safe to live across a call-level barrier without triggering
/// AIR MIR rule R1 (raw unboxed values in callee-saved GC-root registers at a call). `val`-typed entries
/// are GC-rooted; `b1`-typed predicate results are never placed in GC-root registers. Raw `i64`/`f64`/`ptr`
/// dst types are rejected: extending their SSA live range across a call would be the R1 violation itself.
pub fn xa_air_opt_gvn_entry_safe_across_call_p(ent: Val) -> Val {
    if pairp(ent) {
        if pairp(tail(ent)) {
            {
                let ty = nth(1, ent);
                ((ty == "val") || (ty == "b1"))
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Iterator rebuilding a pmap on a GVN barrier, keeping only entries whose key is not memory-dependent and
/// whose stored dst type is safe to keep live across a call (`val`/`b1`). Raw `i64`/`f64`/`ptr` dst types
/// are dropped: extending their SSA live range across a safepoint would trigger AIR MIR rule R1.
pub fn xa_air_opt_gvn_filter_keys(keys: Val, src: Val, acc: Val) -> Val {
    if keys.is_none() {
        acc
    } else {
        let k = head(keys);
        let h = xa_sb_get(k, src);
        let ent = (if h.is_none() { None } else { tail(h) });
        let keep = if (!ent.is_none()) {
            if al_truthy(&(xa_air_opt_gvn_barrier_safe_key_p(k))) {
                xa_air_opt_gvn_entry_safe_across_call_p(ent)
            } else {
                None
            }
        } else {
            None
        };
        xa_air_opt_gvn_filter_keys(tail(keys), src, (if al_truthy(&(keep)) { xa_air_opt_pmap_put(acc, k, ent) } else { acc }))
    }
}

/// Replaces the full wipe on a call/safepoint GVN barrier: keeps call-safe pure `val`/`b1` keys (R1-safe).
pub fn xa_air_opt_gvn_filter_pure(pm: Val) -> Val {
    if (pm[0].len() == 0) {
        pm
    } else {
        xa_air_opt_gvn_av_of(xa_air_opt_gvn_av_safe(pm))
    }
}

/// GVN availability state: a persistent-LCA scalar map whose slot 3 carries the pmap of its barrier-safe entries
/// (xa-air-opt-gvn-safe-p), kept in step on every insert and join so a barrier swaps to it in O(1).
pub fn xa_air_opt_gvn_av_of(spm: Val) -> Val {
    vec![spm[0], spm[1], spm[2], spm]
}

/// The empty GVN availability state.
pub fn xa_air_opt_gvn_av_empty() -> Val {
    xa_air_opt_gvn_av_of(xa_air_opt_pmap_empty())
}

/// True when entry `ent` under `key` survives a GVN barrier (the same test as xa-air-opt-gvn-filter-keys).
pub fn xa_air_opt_gvn_safe_p(key: Val, ent: Val) -> Val {
    if (!ent.is_none()) {
        if al_truthy(&(xa_air_opt_gvn_barrier_safe_key_p(key))) {
            xa_air_opt_gvn_entry_safe_across_call_p(ent)
        } else {
            None
        }
    } else {
        None
    }
}

/// True when a GVN key may survive a barrier: not memory-dependent (xa-air-opt-gvn-key-mem-p) and not an arithmetic
/// key (`#` prefix), whose operands may be raw pointer bits that a moving GC invalidates.
pub fn xa_air_opt_gvn_barrier_safe_key_p(key: Val) -> Val {
    (
        (!al_truthy(&(xa_air_opt_gvn_key_mem_p(key)))) &&
        (!al_truthy(&(xa_air_opt_gvn_arith_key_p(key))))
    )
}

/// True for an arithmetic GVN key (xa-air-opt-gvn-arith-key), which its `#` prefix marks.
pub fn xa_air_opt_gvn_arith_key_p(key: Val) -> Val {
    (stringp(key) && ((key.len() > 0) && (al_at(key, 0) == 35)))
}

/// Barrier-safe pmap of a GVN state (rebuilt by filtering when the state lacks slot 3).
pub fn xa_air_opt_gvn_av_safe(av: Val) -> Val {
    let m = av[0];
    if (av.len() > 3) {
        av[3]
    } else if (m.len() == 0) {
        av
    } else {
        xa_air_opt_gvn_filter_keys(map_keys(m), m, xa_air_opt_pmap_empty())
    }
}

/// Adds an entry the caller proved absent to a GVN state, mirroring it into the safe pmap when it survives barriers.
pub fn xa_air_opt_gvn_av_add(av: Val, key: Val, ent: Val) -> Val {
    let f = xa_air_opt_pmap_add(av, key, ent);
    let s = xa_air_opt_gvn_av_safe(av);
    vec![
        f[0],
        f[1],
        f[2],
        (if (!(al_truthy(&(xa_air_opt_gvn_safe_p(key, ent))))) { s } else { (if al_eq(s[0], av[0]) { f } else { xa_air_opt_pmap_add(s, key, ent) }) })
    ]
}

/// Inserts an entry into a GVN state only when its key is absent.
pub fn xa_air_opt_gvn_av_put(av: Val, key: Val, ent: Val) -> Val {
    if av[0].contains_key(key) {
        av
    } else {
        xa_air_opt_gvn_av_add(av, key, ent)
    }
}

/// Joins two GVN states: the full maps intersect as before and the safe pmaps intersect alongside (reusing `f` directly
/// whenever both inputs are already barrier-safe, cutting AIR-H and pure AIR-L join work in half).
pub fn xa_air_opt_gvn_av_inter(a1: Val, a2: Val) -> Val {
    let f = xa_air_opt_pmap_inter(a1, a2);
    if al_eq(f, a1) {
        a1
    } else if al_eq(f, a2) {
        a2
    } else if (f[2] == 0) {
        xa_air_opt_gvn_av_empty()
    } else {
        let s1 = xa_air_opt_gvn_av_safe(a1);
        let s2 = xa_air_opt_gvn_av_safe(a2);
        vec![
            f[0],
            f[1],
            f[2],
            (if (al_eq(s1[0], a1[0]) && al_eq(s2[0], a2[0])) { f } else { xa_air_opt_pmap_inter(s1, s2) })
        ]
    }
}

/// Give only the unindexed, plain i64 sandbox load a canonical key. Ordinary GVN barriers
/// invalidate it (including raw stores that may alias TC), and joins require a common definition.
pub fn xa_air_opt_gvn_sandbox_key(args: Val, attrs: Val) -> Val {
    let a = head(args);
    let b = head(tail(args));
    if (attrs.is_none() &&
        tail(tail(args)).is_none() &&
        al_eq(xa_air_v_op_tag(a), sym("imm-type")) &&
        (xa_air_v_op_arg1(a) == "i64") &&
        al_eq(xa_air_v_op_tag(b), sym("imm-sym")) &&
        (xa_air_v_op_arg1(b) == "sandbox")) {
        "l.tc.load:sandbox"
    } else {
        None
    }
}

/// Reuses an available definition or materializes a predicate whose outcome is known on this path. In a `cold`
/// block (`cold`) arithmetic entries (`#` keys) are neither reused nor recorded: reusing a hot-path value there would
/// stretch its live range over the hot path (often into a spill slot stored on every iteration) to save work that
/// rarely runs.
// local
fn xa_air_opt_gvn_insts(insts: Vec<Val>, i: i64, n: i64, av: Val, cold: Val, subst: Val, tests: Val, acc: Val, chg: Val, hi: Val, valtbl: Val, vctx: Val, lb1: Val) -> Val {
    if (i >= n) {
        vec![
            (if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { insts }),
            av,
            subst,
            tests,
            chg,
            vctx,
            lb1
        ]
    } else {
        let orig = al_vec_ref(insts, i);
        let ins = (if (subst.len() == 0) { orig } else { xa_air_opt_subst_inst(orig, subst) });
        let op0 = xa_air_inst_op(ins);
        let op = (if stringp(op0) { op0 } else { op0.to_string() });
        let sb_load = ((!al_truthy(&(hi))) && (op == "l.tc.load"));
        let eligible = (if al_truthy(&(sb_load)) { sb_load } else { xa_air_opt_gvn_op_p(op, hi) });
        let dsts = (if al_truthy(&(eligible)) { xa_air_inst_dsts(ins) } else { None });
        let one = (pairp(dsts) && tail(dsts).is_none());
        let vctx1 = if ((!vctx.is_none()) &&
                al_truthy(&({
                    let n_2 = op.len();
                    (
                        ((n_2 == 10) && (al_at(op, 2) == 118)) ||
                        (
                            ((n_2 == 8) && (al_at(op, 2) == 114)) ||
                            ((n_2 == 5) && ((al_at(op, 2) == 97) && ((al_at(op, 3) == 110) && ((nth(1, vctx)).len() > 0))))
                        )
                    )
                }))) {
            {
                let ds = (if al_truthy(&(eligible)) { dsts } else { xa_air_inst_dsts(ins) });
                if (pairp(ds) && tail(ds).is_none()) {
                    xa_air_opt_gvn_track_vdef(
                        op,
                        xa_air_inst_args(ins),
                        xa_air_v_dst_name(head(ds)),
                        xa_air_inst_facts(ins),
                        valtbl,
                        vctx
                    )
                } else {
                    vctx
                }
            }
        } else {
            vctx
        };
        let av_m = av[0];
        let av_nonempty = (av_m.len() > 0);
        let facts = (if al_truthy(&(one)) { xa_air_inst_facts(ins) } else { None });
        let attrs = (if (al_truthy(&(one)) || al_truthy(&(av_nonempty))) { xa_air_inst_attrs(ins) } else { None });
        let iargs = (if al_truthy(&(one)) { xa_air_inst_args(ins) } else { None });
        let key0 = if (al_truthy(&(one)) &&
                (facts.is_none() ||
                    (!(al_truthy(&(xa_air_opt_tags_has_p(facts, "unique"))) ||
                        al_truthy(&(xa_air_opt_tags_has_p(facts, "young")))))) &&
                (!al_truthy(&(xa_air_opt_gvn_special_attrs_p(attrs))))) {
            (if al_truthy(&(sb_load)) { xa_air_opt_gvn_sandbox_key(iargs, attrs) } else { (if (vctx1.is_none() || ((nth(0, vctx1)).len() == 0)) { xa_air_opt_gvn_key(op, iargs, attrs, hi, valtbl) } else { xa_air_opt_gvn_key_ref(op, iargs, attrs, hi, valtbl, nth(0, vctx1)) }) })
        } else {
            None
        };
        let key = if (al_truthy(&(cold)) && al_truthy(&(xa_air_opt_gvn_arith_key_p(key0)))) {
            None
        } else {
            key0
        };
        let sub_chg = (if al_truthy(&(chg)) { chg } else { (!(al_eq(orig, ins))) });
        if key.is_none() {
            let next = (if (!al_truthy(&(av_nonempty))) { av } else { (if (op == "h.arena.exit") { xa_air_opt_gvn_av_empty() } else { (if ((!al_truthy(&(hi))) && attrs.is_none() && ((op == "l.store") || (op == "l.storex"))) { xa_air_opt_gvn_filter_store(av, op, xa_air_inst_args(ins), valtbl) } else { (if al_truthy(&(xa_air_opt_gvn_barrier_p(op, attrs))) { xa_air_opt_gvn_on_barrier(op, attrs, av, vctx1, valtbl) } else { av }) }) }) });
            let nacc = (if al_truthy(&(chg)) { cons(ins, acc) } else { (if al_truthy(&(sub_chg)) { cons(ins, xa_air_opt_gvn_prefix(insts, 0, i, None)) } else { None }) });
            xa_air_opt_gvn_insts(insts, al_wrap((i + 1)), n, next, cold, subst, tests, nacc, sub_chg, hi, valtbl, vctx1, xa_air_opt_gvn_lb1_next(op, attrs, lb1))
        } else {
            let dst = head(dsts);
            let name = xa_air_v_dst_name(dst);
            let hit = (if al_truthy(&(av_nonempty)) { av_m.get(key) } else { None });
            let pred = if al_truthy(&(hi)) {
                if (op == "h.is") {
                    true
                } else {
                    (if (op == "h.null?") { true } else { xa_air_opt_h_fix2_cmp_p(op) })
                }
            } else {
                xa_air_opt_l_cmp_op_p(op)
            };
            let vinfo = if ((!vctx1.is_none()) &&
                    al_truthy(&(pred)) &&
                    attrs.is_none() &&
                    (op.len() == 4) &&
                    al_truthy(&({
                        let c2 = al_at(op, 2);
                        ((c2 == 101) || (c2 == 110))
                    })) &&
                    (((nth(1, vctx1)).len() > 0) || ((nth(2, vctx1)).len() > 0))) {
                xa_air_opt_gvn_vpred_info(op, iargs, attrs, vctx1)
            } else {
                None
            };
            let known0 = if (al_truthy(&(pred)) && al_truthy(&(av_nonempty))) {
                nth(3, av_m.get(concat("?", key)))
            } else {
                None
            };
            let known = if (known0.is_none() && (!vinfo.is_none()) && al_truthy(&(av_nonempty))) {
                xa_air_opt_gvn_vpred_lookup(vinfo, av_m)
            } else {
                known0
            };
            if ((!known.is_none()) &&
                (al_truthy(&(hi)) || al_truthy(&(xa_air_v_type_is_p(xa_air_v_dst_type(dst), "b1"))))) {
                let src = xa_air_inst_src(ins);
                let truth = al_eq(known, sym("true"));
                let prefix = (if al_truthy(&(chg)) { acc } else { xa_air_opt_gvn_prefix(insts, 0, i, None) });
                xa_air_opt_gvn_insts(insts, al_wrap((i + 1)), n, av, cold, subst, map_put(tests, name, known), cons(
                    if al_truthy(&(hi)) {
                        xa_air_opt_h_b1_fold_inst(dsts, src, attrs, truth)
                    } else {
                        xa_air_opt_l_b1_fold_inst(dsts, src, attrs, truth)
                    },
                    prefix
                ), true, hi, valtbl, vctx1, lb1)
            } else if (pairp(hit) &&
                al_truthy(&(xa_air_type_eq_p(xa_air_v_dst_type(dst), nth(1, hit)))) &&
                (al_truthy(&(hi)) || (!al_truthy(&(pred))) || lb1.contains_key(head(hit))) &&
                (facts.is_none() || (facts == nth(2, hit)))) {
                xa_air_opt_gvn_insts(insts, al_wrap((i + 1)), n, av, cold, map_put(subst, name, vec![sym("var"), head(hit)]), tests, (if al_truthy(&(chg)) { acc } else { xa_air_opt_gvn_prefix(insts, 0, i, None) }), true, hi, valtbl, vctx1, lb1)
            } else {
                let nacc = (if al_truthy(&(chg)) { cons(ins, acc) } else { (if al_truthy(&(sub_chg)) { cons(ins, xa_air_opt_gvn_prefix(insts, 0, i, None)) } else { None }) });
                let vctx2 = if vinfo.is_none() {
                    vctx1
                } else {
                    vec![nth(0, vctx1), nth(1, vctx1), nth(2, vctx1), map_put(nth(3, vctx1), name, vinfo)]
                };
                xa_air_opt_gvn_insts(insts, al_wrap((i + 1)), n, if hit.is_none() {
                    xa_air_opt_gvn_av_add(av, key, xa_air_opt_gvn_def(dst, facts))
                } else {
                    av
                }, cold, subst, (if al_truthy(&(pred)) { map_put(tests, name, key) } else { tests }), nacc, sub_chg, hi, valtbl, vctx2, (if ((!al_truthy(&(hi))) && al_truthy(&(pred))) { map_put(lb1, name, true) } else { lb1 }))
            }
        }
    }
}

/// Applies branch outcome (and logical complement for proven-fixnum AIR-H comparisons) on just the corresponding edge.
pub fn xa_air_opt_gvn_in_edge(state: Val, bname: Val) -> Val {
    let av = head(state);
    let br = tail(state);
    if ((!pairp(br)) || al_eq(head(br), sym("only"))) {
        av
    } else {
        let key = nth(0, br);
        let truth = (if (bname == nth(1, br)) { sym("true") } else { (if (bname == nth(2, br)) { sym("false") } else { None }) });
        if truth.is_none() {
            av
        } else {
            let def = av[0].get(key);
            let av1 = xa_air_opt_gvn_av_put(av, concat("?", key), vec![head(def), nth(1, def), nth(2, def), truth]);
            let nkey = xa_air_opt_gvn_neg_key(key);
            let av2 = if nkey.is_none() {
                av1
            } else {
                {
                    let ndef = av[0].get(nkey);
                    let origin = (if ndef.is_none() { def } else { ndef });
                    xa_air_opt_gvn_av_put(av1, concat("?", nkey), vec![
                        head(origin),
                        nth(1, origin),
                        nth(2, origin),
                        (if al_eq(truth, sym("true")) { sym("false") } else { sym("true") })
                    ])
                }
            };
            if pairp(tail(tail(tail(br)))) {
                xa_air_opt_gvn_vpred_edge(av2, nth(3, br), al_eq(truth, sym("true")))
            } else {
                av2
            }
        }
    }
}

/// Fast GVN join with dead-edge skipping enabled only after a branch fold (`has-dead-p`).
// local
fn xa_air_opt_gvn_in_opt(preds: Val, exit_m: Val, bname: Val, has_dead_p: Val) -> Val {
    if (!pairp(preds)) {
        xa_air_opt_gvn_av_empty()
    } else {
        let state = exit_m.get(head(preds));
        if state.is_none() {
            xa_air_opt_gvn_av_empty()
        } else if tail(preds).is_none() {
            if tail(state).is_none() {
                head(state)
            } else if (al_truthy(&(has_dead_p)) && al_truthy(&(xa_air_opt_gvn_edge_dead_p(state, bname)))) {
                sym("dead")
            } else {
                xa_air_opt_gvn_in_edge(state, bname)
            }
        } else if al_truthy(&(has_dead_p)) {
            xa_air_opt_gvn_in_multi(preds, exit_m, bname)
        } else if ((!pairp(tail(state))) && (head(state)[2] == 0)) {
            xa_air_opt_gvn_av_empty()
        } else if (!(al_truthy(&(xa_air_opt_gvn_preds_ok_p(tail(preds), exit_m))))) {
            xa_air_opt_gvn_av_empty()
        } else {
            xa_air_opt_gvn_in_rest(tail(preds), exit_m, bname, xa_air_opt_gvn_in_edge(state, bname))
        }
    }
}

/// Starts handler or loop-entry paths without facts not proven on each incoming edge; skips dead edges folded away in RPO.
pub fn xa_air_opt_gvn_in(preds: Val, exit_m: Val, bname: Val) -> Val {
    xa_air_opt_gvn_in_opt(preds, exit_m, bname, true)
}

/// Describes a branch only if its defining test is still available after walking the block.
pub fn xa_air_opt_gvn_branch(term: Val, av: Val, tests: Val) -> Val {
    if ((!term.is_none()) && (xa_air_term_op(term).to_string() == "br") && (av[0].len() > 0)) {
        let args = xa_air_term_args(term);
        let c = head(args);
        let name = (if al_eq(xa_air_v_op_tag(c), sym("var")) { xa_air_v_op_arg1(c) } else { None });
        let key = (if name.is_none() { None } else { tests.get(name) });
        let tn = xa_air_v_op_arg1(nth(1, args));
        let fn_ = xa_air_v_op_arg1(nth(2, args));
        if (stringp(key) && (!(tn == fn_)) && (head(av[0].get(key)) == name)) {
            vec![key, tn, fn_]
        } else {
            None
        }
    } else {
        None
    }
}

/// Folds a branch using its known predicate or collapses two identical edges.
pub fn xa_air_opt_gvn_term(term: Val, av: Val, tests: Val) -> Val {
    if ((!term.is_none()) && (xa_air_term_op(term).to_string() == "br")) {
        let args = xa_air_term_args(term);
        let c = head(args);
        let name = (if al_eq(xa_air_v_op_tag(c), sym("var")) { xa_air_v_op_arg1(c) } else { None });
        let key = (if name.is_none() { None } else { tests.get(name) });
        let av_m = av[0];
        let edge = (if (stringp(key) && (av_m.len() > 0)) { av_m.get(concat("?", key)) } else { None });
        let truth = (if stringp(key) { (if (name == head(edge)) { nth(3, edge) } else { None }) } else { key });
        let a = nth(1, args);
        let b = nth(2, args);
        if (al_eq(truth, sym("true")) || (a == b)) {
            xa_air_mk_term("jump", vec![a], xa_air_term_src(term), xa_air_term_attrs(term))
        } else if al_eq(truth, sym("false")) {
            xa_air_mk_term("jump", vec![b], xa_air_term_src(term), xa_air_term_attrs(term))
        } else {
            term
        }
    } else {
        term
    }
}

/// True when a terminator names no successor block (`ret`, `trap`, tail calls): its block's exit state is never read.
pub fn xa_air_opt_gvn_no_succ_p(term: Val) -> Val {
    (if term.is_none() { true } else { xa_air_opt_gvn_no_blkref_p(xa_air_term_args(term)) })
}

/// True when no operand is a `blk-ref` or `sw-arm` CFG edge.
pub fn xa_air_opt_gvn_no_blkref_p(args: Val) -> Val {
    if args.is_none() {
        true
    } else if (pairp(head(args)) &&
        (al_eq(head(head(args)), sym("blk-ref")) || al_eq(head(head(args)), sym("sw-arm")))) {
        None
    } else {
        xa_air_opt_gvn_no_blkref_p(tail(args))
    }
}

/// Visits reachable blocks in RPO, keeping separate availability, copy, and predicate tables. An instruction-free
/// terminal (a shared trap or bare `ret`) cannot introduce a normal or exceptional successor. Rewrite any operands but
/// skip its potentially quadratic predecessor intersection, instruction walk, and unused exit-state insertion.
// local
// !unique: edits: !map
fn xa_air_opt_gvn_rpo_opt(rpo: Val, blocks: Vec<Val>, pred_m: Val, exit_m: Val, subst: Val, tests: Val, edits: HashMap<Val, Val>, cfg_chg: Val, hi: Val, valtbl: Val, has_hnd: Val, vctx: Val) -> Val {
    if rpo.is_none() {
        vec![subst, edits, cfg_chg, exit_m, tests]
    } else {
        let b = head(rpo);
        let blk = al_vec_ref(blocks, b);
        let bname = xa_air_blk_name(blk);
        let bparams = xa_air_blk_params(blk);
        let insts = xa_air_blk_insts(blk);
        let ni = insts.len();
        let term0 = xa_air_blk_term(blk);
        let battrs = xa_air_blk_attrs(blk);
        if ((ni == 0) && al_truthy(&(xa_air_opt_gvn_no_succ_p(term0)))) {
            let nt = (if (subst.len() == 0) { term0 } else { xa_air_opt_subst_term(term0, subst) });
            xa_air_opt_gvn_rpo_opt(tail(rpo), blocks, pred_m, exit_m, subst, tests, if al_eq(nt, term0) {
                edits
            } else {
                map_put(edits, b, xa_air_mk_blk(b, bname, bparams, insts, nt, battrs))
            }, cfg_chg, hi, valtbl, has_hnd, vctx)
        } else {
            let preds = if ((b == 0) || (al_truthy(&(has_hnd)) && al_truthy(&(xa_air_opt_tags_has_p(battrs, "handler"))))) {
                None
            } else {
                pred_m.get(b)
            };
            let in_ = xa_air_opt_gvn_in_opt(preds, exit_m, bname, cfg_chg);
            if al_eq(in_, sym("dead")) {
                let ni2 = if (subst.len() == 0) {
                    insts
                } else {
                    xa_air_opt_subst_insts_if_changed(insts, 0, ni, subst)
                };
                let nt2 = (if (subst.len() == 0) { term0 } else { xa_air_opt_subst_term(term0, subst) });
                xa_air_opt_gvn_rpo_opt(tail(rpo), blocks, pred_m, map_put(exit_m, b, cons(xa_air_opt_gvn_av_empty(), sym("dead"))), subst, tests, if (al_eq(ni2, insts) && al_eq(nt2, term0)) {
                    edits
                } else {
                    map_put(edits, b, xa_air_mk_blk(b, bname, bparams, ni2, nt2, battrs))
                }, cfg_chg, hi, valtbl, has_hnd, vctx)
            } else {
                let ir = xa_air_opt_gvn_insts(insts, 0, ni, in_, (if (!al_truthy(&(hi))) { xa_air_opt_tags_has_p(battrs, "cold") } else { None }), subst, tests, None, None, hi, valtbl, vctx, HashMap::new());
                let av = nth(1, ir);
                let nsubst = nth(2, ir);
                let ntests = nth(3, ir);
                let nvctx = nth(5, ir);
                let term = (if (nsubst.len() == 0) { term0 } else { xa_air_opt_subst_term(term0, nsubst) });
                let nterm = xa_air_opt_gvn_term(term, av, ntests);
                let ed_p = al_or(nth(4, ir), || (!(al_eq(nterm, term0))));
                let no_s = xa_air_opt_gvn_no_succ_p(nterm);
                let folded_j = (
                    (!al_truthy(&(no_s))) &&
                    ((!(al_eq(nterm, term))) && (xa_air_term_op(nterm).to_string() == "jump"))
                );
                let br0 = if (al_truthy(&(no_s)) || al_truthy(&(folded_j))) {
                    None
                } else {
                    xa_air_opt_gvn_branch_ex(nterm, av, ntests, nth(6, ir))
                };
                let br1 = (if al_truthy(&(folded_j)) { cons(sym("only"), xa_air_v_op_arg1(head(xa_air_term_args(nterm)))) } else { (if (br0.is_none() || nvctx.is_none() || ((nth(3, nvctx)).len() == 0)) { br0 } else { {
                    let vi = (nth(3, nvctx)).get(xa_air_v_op_arg1(head(xa_air_term_args(nterm))));
                    if vi.is_none() {
                        br0
                    } else {
                        vec![nth(0, br0), nth(1, br0), nth(2, br0), vi]
                    }
                } }) });
                xa_air_opt_gvn_rpo_opt(tail(rpo), blocks, pred_m, (if al_truthy(&(no_s)) { exit_m } else { map_put(exit_m, b, cons(av, br1)) }), nsubst, ntests, if al_truthy(&(ed_p)) {
                    map_put(edits, b, xa_air_mk_blk(b, bname, bparams, nth(0, ir), nterm, battrs))
                } else {
                    edits
                }, (if al_truthy(&(cfg_chg)) { cfg_chg } else { (!(al_eq(nterm, term))) }), hi, valtbl, has_hnd, nvctx)
            }
        }
    }
}

/// Compatibility wrapper running GVN RPO walk with handler checks enabled.
pub fn xa_air_opt_gvn_rpo(rpo: Val, blocks: Val, pred_m: Val, exit_m: Val, subst: Val, tests: Val, edits: Val, cfg_chg: Val, hi: Val, valtbl: Val) -> Val {
    xa_air_opt_gvn_rpo_opt(rpo, blocks, pred_m, exit_m, subst, tests, if (edits.len() == 0) {
        HashMap::new()
    } else {
        xa_air_copy_to_umap(map_keys(edits), edits, HashMap::new())
    }, cfg_chg, hi, valtbl, true, if al_truthy(&(hi)) {
        None
    } else {
        vec![HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new()]
    })
}

/// In-place `!map` predecessor-edge builder for `xa-air-opt-gvn-preds-opt`; returns `nil` on `h.case`.
// local
// !unique: preds: !map
fn xa_air_opt_gvn_preds_u(rpo: Val, blocks: Vec<Val>, blkidx: Val, scan_insts_p: Val, b: i64, targs: Val, insts: Val, i: i64, ni: i64, ab_args: Val, preds: HashMap<Val, Val>) -> Val {
    if pairp(targs) {
        let a = head(targs);
        let tag = (if pairp(a) { head(a) } else { None });
        let s = (if al_eq(tag, sym("blk-ref")) { blkidx.get(nth(1, a)) } else { (if al_eq(tag, sym("sw-arm")) { {
            let bref = nth(2, a);
            if (pairp(bref) && al_eq(head(bref), sym("blk-ref"))) {
                blkidx.get(nth(1, bref))
            } else {
                None
            }
        } } else { None }) });
        let prev = (if s.is_none() { None } else { preds.get(s) });
        let skip = (s.is_none() || (al_eq(prev, sym("handler")) || (pairp(prev) && (head(prev) == b))));
        xa_air_opt_gvn_preds_u(rpo, blocks, blkidx, scan_insts_p, b, tail(targs), insts, i, ni, None, (if al_truthy(&(skip)) { preds } else { map_put(preds, s, cons(b, prev)) }))
    } else if pairp(ab_args) {
        let a = head(ab_args);
        let ref_ = (if al_eq(xa_air_v_op_tag(a), sym("sw-arm")) { nth(2, a) } else { a });
        let s = (if al_eq(xa_air_v_op_tag(ref_), sym("blk-ref")) { blkidx.get(nth(1, ref_)) } else { None });
        xa_air_opt_gvn_preds_u(rpo, blocks, blkidx, scan_insts_p, b, None, insts, i, ni, tail(ab_args), (if s.is_none() { preds } else { map_put(preds, s, sym("handler")) }))
    } else if (i < ni) {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins);
        if ((op == "h.case") || al_eq(op, sym("h.case"))) {
            None
        } else if ((op == "h.catch.enter") || al_eq(op, sym("h.catch.enter"))) {
            xa_air_opt_gvn_preds_u(rpo, blocks, blkidx, scan_insts_p, b, None, insts, al_wrap((i + 1)), ni, xa_air_inst_args(ins), preds)
        } else {
            xa_air_opt_gvn_preds_u(rpo, blocks, blkidx, scan_insts_p, b, None, insts, al_wrap((i + 1)), ni, None, preds)
        }
    } else if rpo.is_none() {
        preds
    } else {
        let nb = head(rpo);
        let blk = al_vec_ref(blocks, nb);
        let term = xa_air_blk_term(blk);
        let is = (if al_truthy(&(scan_insts_p)) { xa_air_blk_insts(blk) } else { None });
        xa_air_opt_gvn_preds_u(tail(rpo), blocks, blkidx, scan_insts_p, nb, (if term.is_none() { None } else { xa_air_term_args(term) }), is, 0, (if is.is_none() { 0 } else { is.len() }), None, preds)
    }
}

/// Builds predecessor lists from reachable blocks, skipping instruction scans when no handler/h.case is possible.
pub fn xa_air_opt_gvn_preds_opt(rpo: Val, blocks: Val, blkidx: Val, preds: Val, scan_insts_p: Val) -> Val {
    if preds.is_none() {
        None
    } else {
        xa_air_opt_gvn_preds_u(rpo, blocks, blkidx, scan_insts_p, 0, None, None, 0, 0, None, if (preds.len() == 0) {
            HashMap::new()
        } else {
            xa_air_copy_to_umap(map_keys(preds), preds, HashMap::new())
        })
    }
}

/// Runs availability-driven GVN and branch folding; tracks `h.refine` / `vtag` predicates only when `vtrack-p` is true.
// local
fn xa_air_opt_gvn_opt_aux_v(blocks: Val, blkidx: Val, rr_opt: Val, hi: Val, valtbl: Val, has_hnd: Val, scan_body_p: Val, vtrack_p: Val) -> Val {
    let nb = blocks.len();
    if (!(al_truthy(&(xa_air_opt_gvn_cands_blks_p(blocks, 0, nb, 0, hi))))) {
        vec![blocks, None, None, rr_opt, None]
    } else if ((nb == 1) &&
        (!al_truthy(&(hi))) &&
        (!al_truthy(&(has_hnd))) &&
        (!al_truthy(&(scan_body_p))) &&
        al_truthy(&(xa_air_opt_gvn_no_succ_p(xa_air_blk_term(blocks[0]))))) {
        let blk = blocks[0];
        let insts = xa_air_blk_insts(blk);
        let term0 = xa_air_blk_term(blk);
        let battrs = xa_air_blk_attrs(blk);
        let ir = xa_air_opt_gvn_insts(insts, 0, insts.len(), xa_air_opt_gvn_av_empty(), xa_air_opt_tags_has_p(battrs, "cold"), HashMap::new(), HashMap::new(), None, None, None, valtbl, if al_truthy(&(vtrack_p)) {
            vec![HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new()]
        } else {
            None
        }, HashMap::new());
        let nsubst = nth(2, ir);
        let term = (if (nsubst.len() == 0) { term0 } else { xa_air_opt_subst_term(term0, nsubst) });
        if (al_truthy(&(nth(4, ir))) || (!(al_eq(term, term0)))) {
            vec![
                vec![xa_air_mk_blk(0, xa_air_blk_name(blk), xa_air_blk_params(blk), nth(0, ir), term, battrs)],
                true,
                None,
                rr_opt,
                None
            ]
        } else {
            vec![blocks, None, None, rr_opt, None]
        }
    } else {
        let rr_in = (if rr_opt.is_none() { xa_air_opt_blks_rpo_opt(blocks, blkidx, has_hnd) } else { rr_opt });
        let rpo = head(rr_in);
        let pred_m = xa_air_opt_gvn_preds_opt(rpo, blocks, blkidx, HashMap::new(), if al_truthy(&(hi)) {
            hi
        } else {
            (if al_truthy(&(has_hnd)) { has_hnd } else { scan_body_p })
        });
        if pred_m.is_none() {
            vec![blocks, None, None, rr_in, None]
        } else {
            let rr = xa_air_opt_gvn_rpo_opt(rpo, blocks, pred_m, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), None, hi, valtbl, has_hnd, if al_truthy(&(vtrack_p)) {
                vec![HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new()]
            } else {
                None
            });
            let subst = nth(0, rr);
            let edits = nth(1, rr);
            let aux = vec![nth(3, rr), nth(4, rr), pred_m, rr_in, nth(2, rr)];
            if (edits.len() == 0) {
                vec![blocks, None, None, rr_in, aux]
            } else {
                let merged = xa_air_opt_h_merge_blks(blocks, 0, nb, edits, None);
                let all_vis = (xa_list_len(rpo) == nb);
                let cfg_chg = nth(2, rr);
                vec![
                    if ((subst.len() == 0) || al_truthy(&(all_vis))) {
                        merged
                    } else {
                        xa_air_opt_apply_subst_blks(merged, 0, nb, subst, None)
                    },
                    true,
                    cfg_chg,
                    (if al_truthy(&(cfg_chg)) { None } else { rr_in }),
                    aux
                ]
            }
        }
    }
}

/// Runs availability-driven GVN and branch folding with precomputed has-hnd and scan-body-p; returns (blocks changed
/// cfg-changed rpo-pair aux), preserving any RPO rebuilt here when edges did not change.
pub fn xa_air_opt_gvn_opt_aux(blocks: Val, blkidx: Val, rr_opt: Val, hi: Val, valtbl: Val, has_hnd: Val, scan_body_p: Val) -> Val {
    xa_air_opt_gvn_opt_aux_v(blocks, blkidx, rr_opt, hi, valtbl, has_hnd, scan_body_p, (!al_truthy(&(hi))))
}

/// Runs availability-driven GVN and branch folding with precomputed has-hnd and scan-body-p;
/// returns (blocks changed cfg-changed rpo-pair) preserving any RPO rebuilt here when edges did not change.
pub fn xa_air_opt_gvn_opt(blocks: Val, blkidx: Val, rr_opt: Val, hi: Val, valtbl: Val, has_hnd: Val, scan_body_p: Val) -> Val {
    let r = xa_air_opt_gvn_opt_aux(blocks, blkidx, rr_opt, hi, valtbl, has_hnd, scan_body_p);
    vec![nth(0, r), nth(1, r), nth(2, r), nth(3, r)]
}

/// Jump threading over GVN facts (AIR-H and AIR-L)
/// A join instruction can be bypassed only when it is pure and non-trapping: zero effects, zero op flags (rejecting
/// loads, stores, volatiles, fences, calls, traps, and divs), not `l.load.imm`, not protected, no explicit effects.
pub fn xa_air_opt_jt_pure_insts_p(insts: Val, i: Val, n: Val, hi: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let ins = al_vec_ref(insts, i);
        let op0 = xa_air_inst_op(ins);
        let op = (if stringp(op0) { op0 } else { op0.to_string() });
        let attrs = xa_air_inst_attrs(ins);
        let info = xa_air_op_info(op);
        if ((!info.is_none()) &&
            (!(op == "l.load.imm")) &&
            (al_truthy(&(hi)) || ((nth(0, info) == "l") && xa_air_inst_facts(ins).is_none())) &&
            (((nth(4, info) == 0) && (nth(5, info) == 0)) ||
                (al_truthy(&(hi)) &&
                    al_truthy(&(xa_air_opt_h_fix2_cmp_p(op))) &&
                    al_truthy(&(xa_air_opt_h_both_fix_attrs_p(attrs))))) &&
            (!al_truthy(&(xa_air_opt_protected_op_p(op)))) &&
            (!al_truthy(&(xa_air_opt_gvn_special_attrs_p(attrs))))) {
            xa_air_opt_jt_pure_insts_p(insts, al_wrap((i + 1)), n, hi)
        } else {
            None
        }
    }
}

/// Returns (cond-name t-ref f-ref) when a block is a bypassable two-way join: not a handler or a loop header, at most
/// `lim` pure non-trapping instructions, and a `br` on a var between two distinct blk-refs not naming the block itself.
pub fn xa_air_opt_jt_cand(blk: Val, lim: i64, hi: Val) -> Val {
    let term = xa_air_blk_term(blk);
    let insts = xa_air_blk_insts(blk);
    let battrs = xa_air_blk_attrs(blk);
    let bname = xa_air_blk_name(blk);
    if ((!term.is_none()) &&
        (xa_air_term_op(term).to_string() == "br") &&
        (insts.len() <= lim) &&
        (!(al_truthy(&(xa_air_opt_tags_has_p(battrs, "handler"))))) &&
        (!(al_truthy(&(xa_air_opt_tags_has_p(battrs, "loop-header")))))) {
        let targs = xa_air_term_args(term);
        let c = nth(0, targs);
        let tr = nth(1, targs);
        let fr = nth(2, targs);
        if (al_eq(xa_air_v_op_tag(c), sym("var")) &&
            al_eq(xa_air_v_op_tag(tr), sym("blk-ref")) &&
            al_eq(xa_air_v_op_tag(fr), sym("blk-ref")) &&
            (!(xa_air_v_op_arg1(tr) == xa_air_v_op_arg1(fr))) &&
            (!(xa_air_v_op_arg1(tr) == bname)) &&
            (!(xa_air_v_op_arg1(fr) == bname)) &&
            al_truthy(&(xa_air_opt_jt_pure_insts_p(insts, 0, insts.len(), hi)))) {
            vec![xa_air_v_op_arg1(c), tr, fr]
        } else {
            None
        }
    } else {
        None
    }
}

/// Lists non-entry candidate joins: up to eight pure instructions at AIR-H, or up to four pure instructions at AIR-L.
/// Reject CFG backedges even without a loop-header attr: incoming args and GVN facts can refer to a prior
/// execution of the join, but the edge evaluator keys both executions by the same SSA names.
pub fn xa_air_opt_jt_find_cands(blocks: Val, b: Val, nb: Val, pred_m: Val, rpo_num: Val, hi: Val, acc: Val) -> Val {
    if (b >= nb) {
        acc
    } else {
        let blk = al_vec_ref(blocks, b);
        let lim = (if al_truthy(&(hi)) { 8 } else { 4 });
        let ps = (if ((b > 0) && (xa_air_blk_insts(blk).len() <= lim)) { pred_m.get(b) } else { None });
        let cand = if (pairp(ps) &&
                pairp(tail(ps)) &&
                (!(al_truthy(&(xa_air_opt_h_has_backedge_p(ps, xa_air_opt_rn_get(rpo_num, b), rpo_num)))))) {
            xa_air_opt_jt_cand(blk, lim, hi)
        } else {
            None
        };
        xa_air_opt_jt_find_cands(blocks, al_wrap((b + 1)), nb, pred_m, rpo_num, hi, (if cand.is_none() { acc } else { cons(cons(b, cand), acc) }))
    }
}

/// Low three bits (the tag) of an integer word, BigInt-safe so an out-of-range constant can never reach `fxand`.
pub fn xa_air_opt_jt_low3(n: Val) -> Val {
    if al_truthy(&(xa_air_l_fixnum_fits(n))) {
        (n & 7)
    } else {
        let r = al_mod(n, 8);
        if (r < 0) {
            (r + 8)
        } else {
            r
        }
    }
}

/// Value info used by threading evaluation: ('b . n) exact word bits (always fixnum-sized), ('t . k) known low-3-bit
/// tag, or nil. Reads an immediate as a raw i64 (`raw`, AIR-L ops) or as a tagged fixnum (AIR-H ops and h.const);
/// a fixnum outside +-2^57 has a tagged word beyond the fixnum range, so it yields only its tag 0.
pub fn xa_air_opt_jt_imm_info(o: Val, raw: Val) -> Val {
    let tg = xa_air_v_op_tag(o);
    if al_eq(tg, sym("imm-i")) {
        let n = xa_air_v_op_arg1(o);
        if (!(numberp(n) && (!f64p(n)) && al_truthy(&(xa_air_l_fixnum_fits(n))))) {
            None
        } else if al_truthy(&(raw)) {
            cons(sym("b"), n)
        } else if ((n >= -144115188075855872) && (n <= 144115188075855871)) {
            cons(sym("b"), (n * 8))
        } else {
            cons(true, 0)
        }
    } else if al_eq(tg, sym("imm-nil")) {
        cons(sym("b"), 7)
    } else if (al_eq(tg, sym("imm-t")) || al_eq(tg, sym("imm-sym"))) {
        xa_air_opt_jt_facts_info(vec![vec!["kind", "symbol"]])
    } else {
        None
    }
}

/// Derives value info from a fact list (fix, tag or kind facts); a tag-7 value is exactly nil.
pub fn xa_air_opt_jt_facts_info(flist: Val) -> Val {
    let tg = xa_air_opt_h_facts_known_tag(flist);
    if (tg == 7) {
        cons(sym("b"), 7)
    } else if (tg >= 0) {
        cons(true, tg)
    } else {
        None
    }
}

/// Value info proven by a val-producing definition: constants, pointer tagging, fixnum words, or its facts.
pub fn xa_air_opt_jt_def_info(ins: Val) -> Val {
    let op0 = xa_air_inst_op(ins);
    let op = (if stringp(op0) { op0 } else { op0.to_string() });
    let args = xa_air_inst_args(ins);
    if ((op == "h.const") && pairp(args)) {
        let ci = xa_air_opt_jt_imm_info(head(args), None);
        if ci.is_none() {
            xa_air_opt_jt_facts_info(xa_air_inst_facts(ins))
        } else {
            ci
        }
    } else if ((op == "l.tag") &&
        pairp(args) &&
        pairp(tail(args)) &&
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i"))) {
        let tg = xa_air_v_op_arg1(nth(1, args));
        if (!(numberp(tg) && (tg >= 0) && (tg <= 6))) {
            None
        } else {
            cons(true, tg)
        }
    } else if (op == "l.fix.word") {
        cons(true, 0)
    } else {
        xa_air_opt_jt_facts_info(xa_air_inst_facts(ins))
    }
}

/// Records value info for val block parameters carrying fix/tag/kind facts.
pub fn xa_air_opt_jt_param_info(params: Val, cst: Val) -> Val {
    if params.is_none() {
        cst
    } else {
        let p = head(params);
        let inf = if (xa_air_v_param_type(p).to_string() == "val") {
            xa_air_opt_jt_facts_info(xa_air_v_param_facts(p))
        } else {
            None
        };
        xa_air_opt_jt_param_info(tail(params), (if inf.is_none() { cst } else { map_put(cst, xa_air_v_param_name(p), inf) }))
    }
}

/// Records value info for every single-destination val or constant i64 definition in a block's instructions.
pub fn xa_air_opt_jt_inst_info(insts: Val, i: Val, n: Val, cst: Val) -> Val {
    if (i >= n) {
        cst
    } else {
        let ins = al_vec_ref(insts, i);
        let dsts = xa_air_inst_dsts(ins);
        let dty = if (pairp(dsts) && tail(dsts).is_none()) {
            xa_air_v_dst_type(head(dsts)).to_string()
        } else {
            ""
        };
        let inf = (if (dty == "val") { xa_air_opt_jt_def_info(ins) } else { (if ((dty == "i64") &&
            (xa_air_inst_op(ins).to_string() == "l.add") &&
            pairp(xa_air_inst_args(ins)) &&
            pairp(tail(xa_air_inst_args(ins))) &&
            (nth(1, xa_air_inst_args(ins)) == vec![sym("imm-i"), 0])) { xa_air_opt_jt_imm_info(head(xa_air_inst_args(ins)), true) } else { None }) });
        xa_air_opt_jt_inst_info(insts, al_wrap((i + 1)), n, (if inf.is_none() { cst } else { map_put(cst, xa_air_v_dst_name(head(dsts)), inf) }))
    }
}

/// Records value info for one block's parameters and instructions unless the block was already scanned.
pub fn xa_air_opt_jt_scan_blk(blocks: Val, b: Val, cst: Val) -> Val {
    if (!cst.get(b).is_none()) {
        cst
    } else {
        let blk = al_vec_ref(blocks, b);
        let c1 = xa_air_opt_jt_param_info(xa_air_blk_params(blk), map_put(cst, b, true));
        let insts = xa_air_blk_insts(blk);
        xa_air_opt_jt_inst_info(insts, 0, insts.len(), c1)
    }
}

/// Records value info for a list of block ids.
pub fn xa_air_opt_jt_scan_blks(blocks: Val, bs: Val, cst: Val) -> Val {
    if (!pairp(bs)) {
        cst
    } else {
        xa_air_opt_jt_scan_blks(blocks, tail(bs), xa_air_opt_jt_scan_blk(blocks, head(bs), cst))
    }
}

/// Builds the name -> value-info map from candidate joins and their predecessors only (where edge constants are
/// defined), keeping the threader linear in the size of the candidate neighbourhoods for both AIR-H and AIR-L.
pub fn xa_air_opt_jt_const_scan(cands: Val, blocks: Val, pred_m: Val, cst: Val) -> Val {
    if cands.is_none() {
        cst
    } else {
        let b = head(head(cands));
        xa_air_opt_jt_const_scan(tail(cands), blocks, pred_m, xa_air_opt_jt_scan_blks(blocks, pred_m.get(b), xa_air_opt_jt_scan_blk(blocks, b, cst)))
    }
}

/// Resolves an operand to value info: evaluated join results first, then scanned definitions, declared facts, and
/// immediates. `cst` is (info-map . valtbl).
pub fn xa_air_opt_jt_info(o: Val, raw: Val, kap: Val, cst: Val) -> Val {
    if al_eq(xa_air_v_op_tag(o), sym("var")) {
        let nm = xa_air_v_op_arg1(o);
        let k = xa_air_opt_jt_aget(kap, nm);
        if (!k.is_none()) {
            k
        } else {
            let c = head(cst).get(nm);
            if c.is_none() {
                xa_air_opt_jt_val_facts_info(nm, tail(cst))
            } else {
                c
            }
        }
    } else {
        xa_air_opt_jt_imm_info(o, raw)
    }
}

/// Value info from the declared facts of a val-typed SSA name, or nil for any other type.
pub fn xa_air_opt_jt_val_facts_info(nm: Val, valtbl: Val) -> Val {
    let e = xa_air_v_val_entry(nm, valtbl);
    if (pairp(e) && al_truthy(&(xa_air_v_type_is_p(nth(1, e), "val")))) {
        xa_air_opt_jt_facts_info(nth(2, e))
    } else {
        None
    }
}

/// Wraps a boolean as exact b1 value info.
pub fn xa_air_opt_jt_b1(v: Val) -> Val {
    cons(sym("b"), (if al_truthy(&(v)) { 1 } else { 0 }))
}

/// Equality (`eqp`) or inequality of two operands: same var, two exact words, or a word whose tag rules out the other.
pub fn xa_air_opt_jt_eq_info(eqp: Val, a0: Val, a1: Val, a: Val, b: Val) -> Val {
    let same = (if (al_eq(xa_air_v_op_tag(a0), sym("var")) &&
        al_eq(xa_air_v_op_tag(a1), sym("var")) &&
        (xa_air_v_op_arg1(a0) == xa_air_v_op_arg1(a1))) { sym("yes") } else { (if (a.is_none() || b.is_none()) { None } else { (if (al_eq(head(a), sym("b")) && al_eq(head(b), sym("b"))) { (if (tail(a) == tail(b)) { sym("yes") } else { sym("no") }) } else { (if (al_eq(head(a), sym("b")) && al_eq(head(b), true)) { (if (xa_air_opt_jt_low3(tail(a)) == tail(b)) { None } else { sym("no") }) } else { (if (al_eq(head(a), true) && al_eq(head(b), sym("b"))) { (if (xa_air_opt_jt_low3(tail(b)) == tail(a)) { None } else { sym("no") }) } else { (if (!(tail(a) == tail(b))) { sym("no") } else { None }) }) }) }) }) });
    if same.is_none() {
        None
    } else {
        xa_air_opt_jt_b1((if al_truthy(&(eqp)) { al_eq(same, sym("yes")) } else { al_eq(same, sym("no")) }))
    }
}

/// Bitwise and of two infos: fixnum-sized exact words fold, and masking a word with 7 yields its tag.
pub fn xa_air_opt_jt_and_info(a: Val, b: Val) -> Val {
    if (al_eq(head(a), sym("b")) && al_eq(head(b), sym("b"))) {
        if (al_truthy(&(xa_air_l_fixnum_fits(tail(a)))) && al_truthy(&(xa_air_l_fixnum_fits(tail(b))))) {
            cons(sym("b"), (tail(a) & tail(b)))
        } else if (tail(b) == 7) {
            cons(sym("b"), xa_air_opt_jt_low3(tail(a)))
        } else if (tail(a) == 7) {
            cons(sym("b"), xa_air_opt_jt_low3(tail(b)))
        } else {
            None
        }
    } else if (al_eq(head(a), true) && al_eq(head(b), sym("b")) && (tail(b) == 7)) {
        cons(sym("b"), tail(a))
    } else if (al_eq(head(a), sym("b")) && al_eq(head(b), true) && (tail(a) == 7)) {
        cons(sym("b"), tail(b))
    } else {
        None
    }
}

/// Folds `h.is kind x` from x's value info through the AIR-H fact satisfaction and disjointness rules.
pub fn xa_air_opt_jt_is_info(kind: Val, x: Val) -> Val {
    if x.is_none() {
        None
    } else {
        let tg = (if al_eq(head(x), sym("b")) { xa_air_opt_jt_low3(tail(x)) } else { tail(x) });
        let f = (if (tg == 0) { "fix" } else { vec!["tag", tg] });
        if al_truthy(&(xa_air_opt_h_fact_satisfy_p(f, kind))) {
            xa_air_opt_jt_b1(true)
        } else if al_truthy(&(xa_air_opt_h_fact_disjoint_p(f, kind))) {
            xa_air_opt_jt_b1(None)
        } else {
            None
        }
    }
}

/// Evaluates one pure join instruction (operands already parameter-substituted) to value info, or nil when unknown.
/// `dty` is the result type and `oty` the operand type of a raw AIR-L op: arithmetic, masking and ordered comparisons
/// are evaluated only at i64, since narrower integer types wrap, and exact-word equality only on i64, val or ptr words.
/// `l.fix.word` clears the low three bits (as both backends do).
pub fn xa_air_opt_jt_eval_op(op: Val, args: Val, kap: Val, cst: Val, dty: Val, oty: Val) -> Val {
    let raw = ((op.len() > 1) && (al_at(op, 0) == 108));
    let a0 = (if pairp(args) { head(args) } else { None });
    let a1 = (if (pairp(args) && pairp(tail(args))) { nth(1, args) } else { None });
    let a = (if a0.is_none() { None } else { xa_air_opt_jt_info(a0, raw, kap, cst) });
    let b = (if a1.is_none() { None } else { xa_air_opt_jt_info(a1, raw, kap, cst) });
    if (op == "h.const") {
        a
    } else if (op == "l.val.bits") {
        if al_eq(xa_air_v_op_tag(a0), sym("var")) {
            a
        } else {
            None
        }
    } else if (op == "l.fix.word") {
        if (pairp(a) && al_eq(head(a), sym("b"))) {
            cons(sym("b"), (tail(a) - xa_air_opt_jt_low3(tail(a))))
        } else {
            cons(true, 0)
        }
    } else if (op == "h.null?") {
        if a.is_none() {
            None
        } else if al_eq(head(a), sym("b")) {
            xa_air_opt_jt_b1((tail(a) == 7))
        } else {
            xa_air_opt_jt_b1((tail(a) == 7))
        }
    } else if (op == "h.is") {
        if al_eq(xa_air_v_op_tag(a0), sym("imm-kind")) {
            xa_air_opt_jt_is_info(xa_air_v_op_arg1(a0), b)
        } else {
            None
        }
    } else if ((op == "h.eq") || (op == "h.ne")) {
        xa_air_opt_jt_eq_info((op == "h.eq"), a0, a1, a, b)
    } else if ((op == "l.eq") || (op == "l.ne")) {
        let ok = al_or(
            xa_air_v_type_is_p(oty, "i64"),
            || al_or(xa_air_v_type_is_p(oty, "val"), || xa_air_v_type_is_p(oty, "ptr"))
        );
        xa_air_opt_jt_eq_info((op == "l.eq"), a0, a1, (if al_truthy(&(ok)) { a } else { None }), (if al_truthy(&(ok)) { b } else { None }))
    } else if (a.is_none() || b.is_none()) {
        None
    } else if (op == "l.and") {
        if al_truthy(&(xa_air_v_type_is_p(dty, "i64"))) {
            xa_air_opt_jt_and_info(a, b)
        } else {
            None
        }
    } else if (!(al_eq(head(a), sym("b")) && al_eq(head(b), sym("b")))) {
        None
    } else if al_truthy(&(xa_air_opt_l_cmp_op_p(op))) {
        if al_truthy(&(xa_air_v_type_is_p(oty, "i64"))) {
            xa_air_opt_jt_b1(tail(xa_air_opt_l_eval_cmp(op, tail(a), tail(b))))
        } else {
            None
        }
    } else if al_truthy(&(xa_air_opt_l_bin_op_p(op))) {
        if al_truthy(&(xa_air_v_type_is_p(dty, "i64"))) {
            let r = xa_air_opt_l_eval_bin(op, tail(a), tail(b));
            if ((!r.is_none()) && al_truthy(&(xa_air_l_fixnum_fits(tail(r))))) {
                cons(sym("b"), tail(r))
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

/// Type of the first SSA var among an instruction's operands, or nil when it has none.
pub fn xa_air_opt_jt_opnd_ty(args: Val, valtbl: Val) -> Val {
    if args.is_none() {
        None
    } else if al_eq(xa_air_v_op_tag(head(args)), sym("var")) {
        xa_air_v_val_type(xa_air_v_op_arg1(head(args)), valtbl)
    } else {
        xa_air_opt_jt_opnd_ty(tail(args), valtbl)
    }
}

/// Looks up a name in a small association list of (name . value) bindings, or nil.
pub fn xa_air_opt_jt_aget(al: Val, nm: Val) -> Val {
    if al.is_none() {
        None
    } else if (head(head(al)) == nm) {
        tail(head(al))
    } else {
        xa_air_opt_jt_aget(tail(al), nm)
    }
}

/// Tests whether an operand list mentions a var bound in `sig`.
pub fn xa_air_opt_jt_args_bound_p(args: Val, sig: Val) -> Val {
    if args.is_none() {
        None
    } else if (al_eq(xa_air_v_op_tag(head(args)), sym("var")) &&
        (!((xa_air_opt_jt_aget(sig, xa_air_v_op_arg1(head(args)))).is_none()))) {
        true
    } else {
        xa_air_opt_jt_args_bound_p(tail(args), sig)
    }
}

/// Substitutes join parameters (and earlier reused join results) in an operand list, keeping it when none applies.
pub fn xa_air_opt_jt_subst_args(args: Val, sig: Val) -> Val {
    if (sig.is_none() || (!(al_truthy(&(xa_air_opt_jt_args_bound_p(args, sig)))))) {
        args
    } else {
        xa_air_opt_jt_subst_args_loop(args, sig, None)
    }
}

/// Rebuilds an operand list with `sig` bindings applied.
pub fn xa_air_opt_jt_subst_args_loop(args: Val, sig: Val, acc: Val) -> Val {
    if args.is_none() {
        reverse(acc)
    } else {
        let a = head(args);
        let r = if al_eq(xa_air_v_op_tag(a), sym("var")) {
            xa_air_opt_jt_aget(sig, xa_air_v_op_arg1(a))
        } else {
            None
        };
        xa_air_opt_jt_subst_args_loop(tail(args), sig, cons((if r.is_none() { a } else { r }), acc))
    }
}

/// Truth of GVN predicate `key` (or its logical complement) on the edge from a predecessor with exit state `st` into `bname`.
pub fn xa_air_opt_jt_key_truth(st: Val, bname: Val, key: Val) -> Val {
    let e = head(st)[0].get(concat("?", key));
    let tr = (if pairp(e) { nth(3, e) } else { None });
    let br = tail(st);
    if (!tr.is_none()) {
        tr
    } else if ((!pairp(br)) || al_eq(head(br), sym("only")) || (nth(1, br) == nth(2, br))) {
        None
    } else if (nth(0, br) == key) {
        if (bname == nth(1, br)) {
            sym("true")
        } else if (bname == nth(2, br)) {
            sym("false")
        } else {
            None
        }
    } else {
        let nk = xa_air_opt_gvn_neg_key(key);
        if ((!nk.is_none()) && (nth(0, br) == nk)) {
            if (bname == nth(1, br)) {
                sym("false")
            } else if (bname == nth(2, br)) {
                sym("true")
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Evaluates a join block's instructions along one edge: exact infos where computable, else GVN predicate truths and
/// available equivalent values from the predecessor's exit state `st`. `sig` and `kap` are association lists.
/// Returns (sig . kap).
pub fn xa_air_opt_jt_eval_insts(insts: Val, i: Val, n: Val, sig: Val, kap: Val, st: Val, bname: Val, hi: Val, valtbl: Val, cst: Val) -> Val {
    if (i >= n) {
        cons(sig, kap)
    } else {
        let ins = al_vec_ref(insts, i);
        let op0 = xa_air_inst_op(ins);
        let op = (if stringp(op0) { op0 } else { op0.to_string() });
        let dsts = xa_air_inst_dsts(ins);
        let d0 = (if (pairp(dsts) && tail(dsts).is_none()) { xa_air_v_dst_name(head(dsts)) } else { None });
        let args0 = xa_air_inst_args(ins);
        let args = xa_air_opt_jt_subst_args(args0, sig);
        let raw_p = ((op.len() > 1) && (al_at(op, 0) == 108));
        let info = if d0.is_none() {
            None
        } else {
            xa_air_opt_jt_eval_op(op, args, kap, cst, (if al_truthy(&(raw_p)) { xa_air_v_dst_type(head(dsts)) } else { None }), (if al_truthy(&(raw_p)) { xa_air_opt_jt_opnd_ty(args0, valtbl) } else { None }))
        };
        let key = if (stringp(d0) && al_truthy(&(xa_air_opt_gvn_op_p(op, hi)))) {
            xa_air_opt_gvn_key(op, args, xa_air_inst_attrs(ins), hi, valtbl)
        } else {
            None
        };
        let tr = (if key.is_none() { None } else { xa_air_opt_jt_key_truth(st, bname, key) });
        let hit = (if key.is_none() { None } else { head(st)[0].get(key) });
        xa_air_opt_jt_eval_insts(insts, al_wrap((i + 1)), n, (if pairp(hit) { cons(cons(d0, vec![sym("var"), head(hit)]), sig) } else { sig }), (if ((!info.is_none()) && pairp(hit)) { cons(cons(d0, info), cons(cons(head(hit), info), kap)) } else { (if (!info.is_none()) { cons(cons(d0, info), kap) } else { (if al_eq(tr, sym("true")) { cons(cons(d0, xa_air_opt_jt_b1(true)), kap) } else { (if al_eq(tr, sym("false")) { cons(cons(d0, xa_air_opt_jt_b1(None)), kap) } else { kap }) }) }) }), st, bname, hi, valtbl, cst)
    }
}

/// Decides a join's branch condition on one edge: exact evaluated info, else the GVN predicate truth of the
/// (substituted) condition on the edge. Returns 'true, 'false or nil.
pub fn xa_air_opt_jt_cond_truth(c: Val, sig: Val, kap: Val, tests: Val, st: Val, bname: Val, cst: Val) -> Val {
    let r = xa_air_opt_jt_aget(sig, c);
    let cop = (if r.is_none() { vec![sym("var"), c] } else { r });
    let inf = xa_air_opt_jt_info(cop, true, kap, cst);
    if (pairp(inf) && al_eq(head(inf), sym("b")) && (tail(inf) == 0)) {
        sym("false")
    } else if (pairp(inf) && al_eq(head(inf), sym("b")) && (tail(inf) == 1)) {
        sym("true")
    } else if (!(al_eq(xa_air_v_op_tag(cop), sym("var")))) {
        None
    } else {
        let tk = tests.get(xa_air_v_op_arg1(cop));
        if stringp(tk) {
            xa_air_opt_jt_key_truth(st, bname, tk)
        } else if (al_eq(tk, sym("true")) || al_eq(tk, sym("false"))) {
            tk
        } else {
            None
        }
    }
}

/// Returns a predecessor terminator's single blk-ref to block `bname` (jump or br only), or nil.
pub fn xa_air_opt_jt_edge_ref(pblk: Val, bname: Val) -> Val {
    let term = xa_air_blk_term(pblk);
    if term.is_none() {
        None
    } else {
        let top = xa_air_term_op(term).to_string();
        if (!((top == "jump") || (top == "br"))) {
            None
        } else {
            xa_air_opt_jt_edge_ref_loop(xa_air_term_args(term), bname, None, 0)
        }
    }
}

/// Scans terminator operands for blk-refs to `bname`, returning the ref only when there is exactly one.
pub fn xa_air_opt_jt_edge_ref_loop(args: Val, bname: Val, found: Val, cnt: i64) -> Val {
    if args.is_none() {
        if (cnt == 1) {
            found
        } else {
            None
        }
    } else if (al_eq(xa_air_v_op_tag(head(args)), sym("blk-ref")) && (xa_air_v_op_arg1(head(args)) == bname)) {
        xa_air_opt_jt_edge_ref_loop(tail(args), bname, head(args), al_wrap((cnt + 1)))
    } else {
        xa_air_opt_jt_edge_ref_loop(tail(args), bname, found, cnt)
    }
}

/// Binds join parameter names to a predecessor's edge arguments as an association list.
pub fn xa_air_opt_jt_bind_params(params: Val, args: Val, sig: Val) -> Val {
    if (params.is_none() || args.is_none()) {
        sig
    } else {
        xa_air_opt_jt_bind_params(tail(params), tail(args), cons(cons(xa_air_v_param_name(head(params)), head(args)), sig))
    }
}

/// Decides one predecessor edge into candidate `cand` = (b c t-ref f-ref): returns (p b s-ref o-name sig0) when the
/// branch outcome is known on that edge, else nil.
pub fn xa_air_opt_jt_decide_edge(p: Val, pref: Val, cand: Val, blk: Val, st: Val, tests: Val, cst: Val, hi: Val, valtbl: Val) -> Val {
    let bparams = xa_air_blk_params(blk);
    let pargs = xa_air_v_op_arg2(pref);
    if (!(xa_list_len(bparams) == xa_list_len(pargs))) {
        None
    } else {
        let sig0 = xa_air_opt_jt_bind_params(bparams, pargs, None);
        let bname = xa_air_blk_name(blk);
        let insts = xa_air_blk_insts(blk);
        let ev = xa_air_opt_jt_eval_insts(insts, 0, insts.len(), sig0, None, st, bname, hi, valtbl, cst);
        let truth = xa_air_opt_jt_cond_truth(nth(1, cand), head(ev), tail(ev), tests, st, bname, cst);
        let tref = nth(2, cand);
        let fref = nth(3, cand);
        if al_eq(truth, sym("true")) {
            vec![p, head(cand), tref, xa_air_v_op_arg1(fref), sig0]
        } else if al_eq(truth, sym("false")) {
            vec![p, head(cand), fref, xa_air_v_op_arg1(tref), sig0]
        } else {
            None
        }
    }
}

/// Collects the decided predecessor edges of one candidate join.
pub fn xa_air_opt_jt_decide_preds(preds: Val, cand: Val, blk: Val, blocks: Val, exit_m: Val, tests: Val, cst: Val, hi: Val, valtbl: Val, acc: Val) -> Val {
    if preds.is_none() {
        acc
    } else {
        let p = head(preds);
        let st = exit_m.get(p);
        let pref = if (st.is_none() ||
                al_truthy(&(xa_air_opt_gvn_edge_dead_p(st, xa_air_blk_name(blk)))) ||
                (xa_air_blk_params(blk).is_none() &&
                    ((!pairp(tail(st))) || al_eq(head(tail(st)), sym("only"))) &&
                    (head(st)[0].len() == 0))) {
            None
        } else {
            xa_air_opt_jt_edge_ref(al_vec_ref(blocks, p), xa_air_blk_name(blk))
        };
        let dec = if pref.is_none() {
            None
        } else {
            xa_air_opt_jt_decide_edge(p, pref, cand, blk, st, tests, cst, hi, valtbl)
        };
        xa_air_opt_jt_decide_preds(tail(preds), cand, blk, blocks, exit_m, tests, cst, hi, valtbl, (if dec.is_none() { acc } else { cons(dec, acc) }))
    }
}

/// Collects decided edges across all candidate joins.
pub fn xa_air_opt_jt_decide_cands(cands: Val, blocks: Val, exit_m: Val, tests: Val, pred_m: Val, cst: Val, hi: Val, valtbl: Val, acc: Val) -> Val {
    if cands.is_none() {
        acc
    } else {
        let cand = head(cands);
        xa_air_opt_jt_decide_cands(tail(cands), blocks, exit_m, tests, pred_m, cst, hi, valtbl, xa_air_opt_jt_decide_preds(pred_m.get(head(cand)), cand, al_vec_ref(blocks, head(cand)), blocks, exit_m, tests, cst, hi, valtbl, acc))
    }
}

/// Maps a block's parameter and destination names to its id.
pub fn xa_air_opt_jt_blk_defs(insts: Val, i: Val, n: Val, b: Val, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        xa_air_opt_jt_blk_defs(insts, al_wrap((i + 1)), n, b, xa_air_opt_jt_dsts_put(xa_air_inst_dsts(al_vec_ref(insts, i)), b, m))
    }
}

/// Maps each destination name to block id `b`.
pub fn xa_air_opt_jt_dsts_put(dsts: Val, b: Val, m: Val) -> Val {
    if dsts.is_none() {
        m
    } else {
        xa_air_opt_jt_dsts_put(tail(dsts), b, map_put(m, xa_air_v_dst_name(head(dsts)), b))
    }
}

/// Maps each block parameter name to block id `b`.
pub fn xa_air_opt_jt_params_put(params: Val, b: Val, m: Val) -> Val {
    if params.is_none() {
        m
    } else {
        xa_air_opt_jt_params_put(tail(params), b, map_put(m, xa_air_v_param_name(head(params)), b))
    }
}

/// Maps every name defined by a decided join (parameters and instruction results) to the join's id.
pub fn xa_air_opt_jt_defs_map(decs: Val, blocks: Val, m: Val) -> Val {
    if decs.is_none() {
        m
    } else {
        let b = nth(1, head(decs));
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        xa_air_opt_jt_defs_map(tail(decs), blocks, xa_air_opt_jt_blk_defs(insts, 0, insts.len(), b, xa_air_opt_jt_params_put(xa_air_blk_params(blk), b, m)))
    }
}

/// Records block `b` as a use site of the decided join defining SSA name `nm` (other than the join itself).
pub fn xa_air_opt_jt_use_name(nm: Val, b: Val, defs_m: Val, acc: Val) -> Val {
    let d = defs_m.get(nm);
    if (d.is_none() || (d == b)) {
        acc
    } else {
        let prev = acc.get(d);
        if (pairp(prev) && (head(prev) == b)) {
            acc
        } else {
            map_put(acc, d, cons(b, prev))
        }
    }
}

/// Records use sites for the SSA names among a blk-ref's edge arguments.
pub fn xa_air_opt_jt_use_args(args: Val, b: Val, defs_m: Val, acc: Val) -> Val {
    if args.is_none() {
        acc
    } else if al_eq(xa_air_v_op_tag(head(args)), sym("var")) {
        xa_air_opt_jt_use_args(tail(args), b, defs_m, xa_air_opt_jt_use_name(xa_air_v_op_arg1(head(args)), b, defs_m, acc))
    } else {
        xa_air_opt_jt_use_args(tail(args), b, defs_m, acc)
    }
}

/// Records use sites for every SSA name in an operand list, including blk-ref and sw-arm edge arguments.
pub fn xa_air_opt_jt_use_ops(ops: Val, b: Val, defs_m: Val, acc: Val) -> Val {
    if ops.is_none() {
        acc
    } else {
        let op = head(ops);
        let tag = (if pairp(op) { head(op) } else { None });
        xa_air_opt_jt_use_ops(tail(ops), b, defs_m, (if al_eq(tag, sym("var")) { xa_air_opt_jt_use_name(nth(1, op), b, defs_m, acc) } else { (if al_eq(tag, sym("blk-ref")) { xa_air_opt_jt_use_args(nth(2, op), b, defs_m, acc) } else { (if (al_eq(tag, sym("sw-arm")) && pairp(nth(2, op)) && al_eq(head(nth(2, op)), sym("blk-ref"))) { xa_air_opt_jt_use_args(nth(2, nth(2, op)), b, defs_m, acc) } else { acc }) }) }))
    }
}

/// Records the use sites in one block's instructions.
pub fn xa_air_opt_jt_use_insts(insts: Val, i: Val, n: Val, b: Val, defs_m: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        xa_air_opt_jt_use_insts(insts, al_wrap((i + 1)), n, b, defs_m, xa_air_opt_jt_use_ops(xa_air_inst_args(al_vec_ref(insts, i)), b, defs_m, acc))
    }
}

/// Records the use sites in one block's instructions and terminator.
pub fn xa_air_opt_jt_use_blk(blocks: Val, b: Val, defs_m: Val, acc: Val) -> Val {
    let blk = al_vec_ref(blocks, b);
    let insts = xa_air_blk_insts(blk);
    let a1 = xa_air_opt_jt_use_insts(insts, 0, insts.len(), b, defs_m, acc);
    let term = xa_air_blk_term(blk);
    if term.is_none() {
        a1
    } else {
        xa_air_opt_jt_use_ops(xa_air_term_args(term), b, defs_m, a1)
    }
}

/// Maps each decided join id to the other blocks that use one of its names, scanning every block.
pub fn xa_air_opt_jt_use_blocks(blocks: Val, b: Val, nb: Val, defs_m: Val, acc: Val) -> Val {
    if (b >= nb) {
        acc
    } else {
        xa_air_opt_jt_use_blocks(blocks, al_wrap((b + 1)), nb, defs_m, xa_air_opt_jt_use_blk(blocks, b, defs_m, acc))
    }
}

/// Same map, scanning only the RPO suffix after the earliest decided join: every reachable use of a join's names
/// is dominated by that join and so follows it in RPO, and unreachable blocks stay unreachable after threading.
pub fn xa_air_opt_jt_use_rpo(rpo: Val, skip: i64, blocks: Val, defs_m: Val, acc: Val) -> Val {
    if rpo.is_none() {
        acc
    } else if (skip > 0) {
        xa_air_opt_jt_use_rpo(tail(rpo), al_wrap((skip - 1)), blocks, defs_m, acc)
    } else {
        xa_air_opt_jt_use_rpo(tail(rpo), 0, blocks, defs_m, xa_air_opt_jt_use_blk(blocks, head(rpo), defs_m, acc))
    }
}

/// Smallest RPO position among the decided joins.
pub fn xa_air_opt_jt_min_rpo(decs: Val, rpo_num: Val, m: i64) -> Val {
    if decs.is_none() {
        m
    } else {
        let r = xa_air_opt_rn_get(rpo_num, nth(1, head(decs)));
        xa_air_opt_jt_min_rpo(tail(decs), rpo_num, (if ((!r.is_none()) && (r < m)) { r } else { m }))
    }
}

/// Tests whether some decided edge bypasses a join whose names are used outside it (a dominance check is then needed).
pub fn xa_air_opt_jt_need_dom_p(decs: Val, uses_m: Val) -> Val {
    if decs.is_none() {
        None
    } else if pairp(uses_m.get(nth(1, head(decs)))) {
        true
    } else {
        xa_air_opt_jt_need_dom_p(tail(decs), uses_m)
    }
}

/// Substitutes the bypassed join's parameters in the chosen successor's edge arguments; 'bad if an argument names
/// one of the join's instruction results, which the predecessor cannot supply.
pub fn xa_air_opt_jt_subst_sargs(args: Val, sig0: Val, b: Val, defs_m: Val, acc: Val) -> Val {
    if args.is_none() {
        reverse(acc)
    } else {
        let a = head(args);
        let nm = (if al_eq(xa_air_v_op_tag(a), sym("var")) { xa_air_v_op_arg1(a) } else { None });
        let r = (if nm.is_none() { None } else { xa_air_opt_jt_aget(sig0, nm) });
        if (!r.is_none()) {
            xa_air_opt_jt_subst_sargs(tail(args), sig0, b, defs_m, cons(r, acc))
        } else if (stringp(nm) && (defs_m.get(nm) == b)) {
            sym("bad")
        } else {
            xa_air_opt_jt_subst_sargs(tail(args), sig0, b, defs_m, cons(a, acc))
        }
    }
}

/// Intersects two dominator-tree paths (Cooper-Harvey-Kennedy) by RPO number; -1 stands for the virtual root that
/// joins the entry and handler roots.
pub fn xa_air_opt_jt_isect(a: i64, b: i64, idom: Val, rpo_num: Val, fuel: i64) -> i64 {
    if ((a < 0) || (b < 0) || (fuel <= 0)) {
        -1
    } else if (a == b) {
        a
    } else if (xa_air_opt_rn_get(rpo_num, a) > xa_air_opt_rn_get(rpo_num, b)) {
        let pa = idom.get(a);
        if (pa.is_none() || (pa == a)) {
            -1
        } else {
            xa_air_opt_jt_isect(pa, b, idom, rpo_num, al_wrap((fuel - 1)))
        }
    } else {
        let pb = idom.get(b);
        if (pb.is_none() || (pb == b)) {
            -1
        } else {
            xa_air_opt_jt_isect(a, pb, idom, rpo_num, al_wrap((fuel - 1)))
        }
    }
}

/// Folds the processed predecessors of a block into its immediate-dominator candidate.
pub fn xa_air_opt_jt_idom_preds(ps: Val, cur: Val, idom: Val, rpo_num: Val, fuel: i64) -> Val {
    if (!pairp(ps)) {
        cur
    } else if idom.get(head(ps)).is_none() {
        xa_air_opt_jt_idom_preds(tail(ps), cur, idom, rpo_num, fuel)
    } else if cur.is_none() {
        xa_air_opt_jt_idom_preds(tail(ps), head(ps), idom, rpo_num, fuel)
    } else {
        xa_air_opt_jt_idom_preds(tail(ps), xa_air_opt_jt_isect(head(ps), cur, idom, rpo_num, fuel), idom, rpo_num, fuel)
    }
}

/// One RPO pass of the iterative dominator computation; returns (idom . changed). Roots (entry, handler targets)
/// are their own immediate dominators.
pub fn xa_air_opt_jt_idom_pass(rpo: Val, pred_m: Val, idom: Val, rpo_num: Val, fuel: i64, chg: Val) -> Val {
    if rpo.is_none() {
        cons(idom, chg)
    } else {
        let b = head(rpo);
        let ps = pred_m.get(b);
        if ((b == 0) || (!pairp(ps))) {
            xa_air_opt_jt_idom_pass(tail(rpo), pred_m, (if idom.get(b).is_none() { map_put(idom, b, b) } else { idom }), rpo_num, fuel, chg)
        } else {
            let nd = xa_air_opt_jt_idom_preds(ps, None, idom, rpo_num, fuel);
            if (nd.is_none() || (nd == idom.get(b))) {
                xa_air_opt_jt_idom_pass(tail(rpo), pred_m, idom, rpo_num, fuel, chg)
            } else {
                xa_air_opt_jt_idom_pass(tail(rpo), pred_m, map_put(idom, b, nd), rpo_num, fuel, true)
            }
        }
    }
}

/// Computes immediate dominators over GVN's RPO and predecessor map, or nil if not stable within a few passes.
pub fn xa_air_opt_jt_idom(rpo: Val, pred_m: Val, rpo_num: Val, idom: Val, rem: i64) -> Val {
    let r = xa_air_opt_jt_idom_pass(rpo, pred_m, idom, rpo_num, al_wrap((xa_air_opt_rn_count(rpo_num) + 2)), None);
    if tail(r).is_none() {
        head(r)
    } else if (rem <= 1) {
        None
    } else {
        xa_air_opt_jt_idom(rpo, pred_m, rpo_num, head(r), al_wrap((rem - 1)))
    }
}

/// Tests whether `o` dominates block `x` by walking x's immediate-dominator chain.
pub fn xa_air_opt_jt_dom_p(o: i64, x: i64, idom: Val, fuel: i64) -> Val {
    if (o == x) {
        true
    } else if (fuel <= 0) {
        None
    } else {
        let p = idom.get(x);
        if (p.is_none() || (p < 0) || (p == x)) {
            None
        } else {
            xa_air_opt_jt_dom_p(o, p, idom, al_wrap((fuel - 1)))
        }
    }
}

/// Tests whether every block in `us` is dominated by `o`.
pub fn xa_air_opt_jt_all_dom_p(us: Val, o: Val, idom: Val, fuel: i64) -> Val {
    if us.is_none() {
        true
    } else if al_truthy(&(xa_air_opt_jt_dom_p(o, head(us), idom, fuel))) {
        xa_air_opt_jt_all_dom_p(tail(us), o, idom, fuel)
    } else {
        None
    }
}

/// A bypass of join `b` toward `s` keeps every outside use of b's names fresh when those uses lie in the dominator
/// subtree of the other successor `o`, `o` is entered only from `b`, and `s` is outside that subtree: any path from
/// `s` to such a use must then pass through `b`. `dm` is (idom . pred-m) over the unthreaded CFG.
pub fn xa_air_opt_jt_dom_ok_p(b: Val, o: Val, s: Val, us: Val, dm: Val) -> Val {
    let idom = head(dm);
    let ops = (if o.is_none() { None } else { tail(dm).get(o) });
    let fuel = al_wrap((idom.len() + 2));
    if (!o.is_none()) {
        if (!(o == 0)) {
            if (!s.is_none()) {
                if pairp(ops) {
                    if tail(ops).is_none() {
                        if (head(ops) == b) {
                            if (!(al_truthy(&(xa_air_opt_jt_dom_p(o, s, idom, fuel))))) {
                                xa_air_opt_jt_all_dom_p(us, o, idom, fuel)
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

/// Maps only instruction-defined names (excluding block parameters) of decided joins to their join id.
pub fn xa_air_opt_jt_inst_defs_map(decs: Val, blocks: Val, m: Val) -> Val {
    if decs.is_none() {
        m
    } else {
        let b = nth(1, head(decs));
        let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
        xa_air_opt_jt_inst_defs_map(tail(decs), blocks, xa_air_opt_jt_blk_defs(insts, 0, insts.len(), b, m))
    }
}

/// Renames a join's block parameters with a fresh `__jt<bid>` suffix; returns `(renamed-params subst-map var-args)`
/// or nil if any renamed name collides with `valtbl`.
pub fn xa_air_opt_jt_rename_params(params: Val, sfx: Val, valtbl: Val, pacc: Val, sm: Val, vacc: Val) -> Val {
    if params.is_none() {
        vec![reverse(pacc), sm, reverse(vacc)]
    } else {
        let p = head(params);
        let nm = xa_air_v_param_name(p);
        let nnm = concat(nm, sfx);
        if (!((xa_air_v_val_entry(nnm, valtbl)).is_none())) {
            None
        } else {
            let np = if xa_air_v_param_facts(p).is_none() {
                vec![nnm, xa_air_v_param_type(p)]
            } else {
                vec![nnm, xa_air_v_param_type(p), xa_air_v_param_facts(p)]
            };
            xa_air_opt_jt_rename_params(tail(params), sfx, valtbl, cons(np, pacc), map_put(sm, nm, vec![sym("var"), nnm]), cons(vec![sym("var"), nnm], vacc))
        }
    }
}

/// Reconstructs the predecessor's edge argument list in the exact order of `bparams` from `sig0`.
pub fn xa_air_opt_jt_sig_args(bparams: Val, sig0: Val, acc: Val) -> Val {
    if bparams.is_none() {
        reverse(acc)
    } else {
        let v = xa_air_opt_jt_aget(sig0, xa_air_v_param_name(head(bparams)));
        if v.is_none() {
            None
        } else {
            xa_air_opt_jt_sig_args(tail(bparams), sig0, cons(v, acc))
        }
    }
}

/// Tests whether decided edge `p -> b -> s` qualifies for AIR-H single-pred parameter lifting:
/// `b` has parameters, zero instruction defs of `b` escape `b`, `s` is a non-handler/non-loop parameter-less
/// block whose sole predecessor is `b`, `s` dominates all outside uses of `b` and does not dominate `p`.
pub fn xa_air_opt_jt_lift_ok_p(p: Val, b: Val, s: Val, sref: Val, blocks: Val, us: Val, inst_uses_m: Val, cr: Val, lifts_m: Val, lift_tgts_m: Val, valtbl: Val) -> Val {
    let blk = al_vec_ref(blocks, b);
    let bparams = xa_air_blk_params(blk);
    let idom = head(cr);
    let fuel = al_wrap((idom.len() + 2));
    let prev = lifts_m.get(b);
    if (s.is_none() || (s == 0) || (s == b) || (p == b) || (p == s)) {
        None
    } else if (bparams.is_none() || pairp(xa_air_v_op_arg2(sref))) {
        None
    } else if (!inst_uses_m.get(b).is_none()) {
        None
    } else if (!prev.is_none()) {
        ((nth(0, prev) == s) && (!(al_truthy(&(xa_air_opt_jt_dom_p(s, p, idom, fuel))))))
    } else if (lift_tgts_m.contains_key(b) || lift_tgts_m.contains_key(s) || lifts_m.contains_key(s)) {
        None
    } else {
        let sblk = al_vec_ref(blocks, s);
        let sattrs = xa_air_blk_attrs(sblk);
        let sps = tail(cr).get(s);
        if xa_air_blk_params(sblk).is_none() {
            if (!(al_truthy(&(xa_air_opt_tags_has_p(sattrs, "handler"))))) {
                if (!(al_truthy(&(xa_air_opt_tags_has_p(sattrs, "loop-header"))))) {
                    if pairp(sps) {
                        if tail(sps).is_none() {
                            if (head(sps) == b) {
                                if (!(al_truthy(&(xa_air_opt_jt_dom_p(s, p, idom, fuel))))) {
                                    if al_truthy(&(xa_air_opt_jt_all_dom_p(us, s, idom, fuel))) {
                                        (!((xa_air_opt_jt_rename_params(bparams, concat("__jt", b.to_string()), valtbl, None, HashMap::new(), None)).is_none()))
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
}

/// Validates decided edges, returning `(oks . lifts-m)` where `oks` are `(p join-name new-ref)` rewrites and
/// `lifts-m` maps lifted join ids `b -> (list s renamed-params subst-m var-args sname orig-params)`.
pub fn xa_air_opt_jt_valid_loop(decs: Val, blocks: Val, blkidx: Val, defs_m: Val, uses_m: Val, inst_uses_m: Val, cr: Val, hi: Val, valtbl: Val, oks: Val, lifts_m: Val, lift_tgts_m: Val) -> Val {
    if decs.is_none() {
        cons(oks, lifts_m)
    } else {
        let dec = head(decs);
        let p = nth(0, dec);
        let b = nth(1, dec);
        let s_ref = nth(2, dec);
        let s_name = xa_air_v_op_arg1(s_ref);
        let nargs = xa_air_opt_jt_subst_sargs(xa_air_v_op_arg2(s_ref), nth(4, dec), b, defs_m, None);
        let us = uses_m.get(b);
        let ok = (if al_eq(nargs, sym("bad")) { None } else { (if us.is_none() { true } else { (if cr.is_none() { None } else { xa_air_opt_jt_dom_ok_p(b, blkidx.get(nth(3, dec)), blkidx.get(s_name), us, cr) }) }) });
        if al_truthy(&(ok)) {
            xa_air_opt_jt_valid_loop(tail(decs), blocks, blkidx, defs_m, uses_m, inst_uses_m, cr, hi, valtbl, cons(vec![p, xa_air_blk_name(al_vec_ref(blocks, b)), vec![sym("blk-ref"), s_name, nargs]], oks), lifts_m, lift_tgts_m)
        } else {
            let s = if (al_truthy(&(hi)) && (!cr.is_none()) && nargs.is_none()) {
                blkidx.get(s_name)
            } else {
                None
            };
            if ((!s.is_none()) &&
                al_truthy(&(xa_air_opt_jt_lift_ok_p(p, b, s, s_ref, blocks, us, inst_uses_m, cr, lifts_m, lift_tgts_m, valtbl)))) {
                let blk = al_vec_ref(blocks, b);
                let bparams = xa_air_blk_params(blk);
                let pargs = xa_air_opt_jt_sig_args(bparams, nth(4, dec), None);
                if pargs.is_none() {
                    xa_air_opt_jt_valid_loop(tail(decs), blocks, blkidx, defs_m, uses_m, inst_uses_m, cr, hi, valtbl, oks, lifts_m, lift_tgts_m)
                } else {
                    let prev = lifts_m.get(b);
                    let nlifts = if (!prev.is_none()) {
                        lifts_m
                    } else {
                        {
                            let rn = xa_air_opt_jt_rename_params(bparams, concat("__jt", b.to_string()), valtbl, None, HashMap::new(), None);
                            map_put(lifts_m, b, vec![s, nth(0, rn), nth(1, rn), nth(2, rn), s_name, bparams])
                        }
                    };
                    let ntgts = (if (!prev.is_none()) { lift_tgts_m } else { map_put(lift_tgts_m, s, b) });
                    xa_air_opt_jt_valid_loop(tail(decs), blocks, blkidx, defs_m, uses_m, inst_uses_m, cr, hi, valtbl, cons(vec![p, xa_air_blk_name(blk), vec![sym("blk-ref"), s_name, pargs]], oks), nlifts, ntgts)
                }
            } else {
                xa_air_opt_jt_valid_loop(tail(decs), blocks, blkidx, defs_m, uses_m, inst_uses_m, cr, hi, valtbl, oks, lifts_m, lift_tgts_m)
            }
        }
    }
}

/// Substitutes renamed parameters across all instructions of a lifted join block.
pub fn xa_air_opt_jt_subst_insts_vec(insts: Val, i: Val, n: Val, sm: Val, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        xa_air_opt_jt_subst_insts_vec(insts, al_wrap((i + 1)), n, sm, cons(xa_air_opt_subst_inst(al_vec_ref(insts, i), sm), acc))
    }
}

/// Builds `target-id -> orig-params` from `lifts-m` so `xa-air-opt-jt-apply` installs lifted parameters in O(1).
pub fn xa_air_opt_jt_lift_tgts_map(ks: Val, lifts_m: Val, m: Val) -> Val {
    if ks.is_none() {
        m
    } else {
        let ent = lifts_m.get(head(ks));
        xa_air_opt_jt_lift_tgts_map(tail(ks), lifts_m, map_put(m, nth(0, ent), nth(5, ent)))
    }
}

/// Replaces terminator blk-refs to bypassed joins (assoc list name -> new ref) in one operand list.
pub fn xa_air_opt_jt_rewrite_args(args: Val, reps: Val, acc: Val) -> Val {
    if args.is_none() {
        reverse(acc)
    } else {
        let a = head(args);
        let hit = if al_eq(xa_air_v_op_tag(a), sym("blk-ref")) {
            xa_air_opt_jt_rep_get(reps, xa_air_v_op_arg1(a))
        } else {
            None
        };
        xa_air_opt_jt_rewrite_args(tail(args), reps, cons((if hit.is_none() { a } else { hit }), acc))
    }
}

/// Looks up the replacement blk-ref recorded for a bypassed join name in a (name . ref) list.
pub fn xa_air_opt_jt_rep_get(reps: Val, nm: Val) -> Val {
    if reps.is_none() {
        None
    } else if (head(head(reps)) == nm) {
        tail(head(reps))
    } else {
        xa_air_opt_jt_rep_get(tail(reps), nm)
    }
}

/// Groups threading rewrites by predecessor id: p -> assoc list (join-name . new-ref).
pub fn xa_air_opt_jt_group(oks: Val, m: Val) -> Val {
    if oks.is_none() {
        m
    } else {
        let ok = head(oks);
        let p = nth(0, ok);
        xa_air_opt_jt_group(tail(oks), map_put(m, p, cons(cons(nth(1, ok), nth(2, ok)), m.get(p))))
    }
}

/// Applies grouped terminator rewrites and any single-pred lifted parameters to the block vector,
/// rewriting terminator blk-refs before applying `sm` so threaded edges out of a lifted join rename cleanly.
pub fn xa_air_opt_jt_apply(blocks: Val, b: Val, nb: Val, grp: Val, lifts_m: Val, ltgt_m: Val, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let blk = al_vec_ref(blocks, b);
        let reps = grp.get(b);
        let lift = (if lifts_m.is_none() { None } else { lifts_m.get(b) });
        let lpar = (if ltgt_m.is_none() { None } else { ltgt_m.get(b) });
        let nblk = (if (reps.is_none() && lift.is_none() && lpar.is_none()) { blk } else { (if (!lift.is_none()) { {
            let nparams = nth(1, lift);
            let sm = nth(2, lift);
            let vargs = nth(3, lift);
            let sname = nth(4, lift);
            let insts = xa_air_blk_insts(blk);
            let ninsts = xa_air_opt_jt_subst_insts_vec(insts, 0, insts.len(), sm, None);
            let term0 = xa_air_blk_term(blk);
            let reps1 = cons(cons(sname, vec![sym("blk-ref"), sname, vargs]), reps);
            let term1 = xa_air_opt_collapse_same_br(
                xa_air_mk_term(
                    xa_air_term_op(term0),
                    xa_air_opt_jt_rewrite_args(xa_air_term_args(term0), reps1, None),
                    xa_air_term_src(term0),
                    xa_air_term_attrs(term0)
                )
            );
            let nterm = xa_air_opt_subst_term(term1, sm);
            xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                nparams,
                ninsts,
                nterm,
                xa_air_blk_attrs(blk)
            )
        } } else { {
            let term = xa_air_blk_term(blk);
            let nterm = if reps.is_none() {
                term
            } else {
                xa_air_opt_collapse_same_br(
                    xa_air_mk_term(
                        xa_air_term_op(term),
                        xa_air_opt_jt_rewrite_args(xa_air_term_args(term), reps, None),
                        xa_air_term_src(term),
                        xa_air_term_attrs(term)
                    )
                )
            };
            let nparams = (if lpar.is_none() { xa_air_blk_params(blk) } else { lpar });
            xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                nparams,
                xa_air_blk_insts(blk),
                nterm,
                xa_air_blk_attrs(blk)
            )
        } }) });
        xa_air_opt_jt_apply(blocks, al_wrap((b + 1)), nb, grp, lifts_m, ltgt_m, cons(nblk, acc))
    }
}

/// Threads every predecessor edge whose target join's branch the GVN dataflow state decides, sending it straight to
/// the known successor; returns the rewritten blocks, or nil when nothing was threaded. Joins whose names are used
/// later are dominance-checked on GVN's unchanged CFG (and AIR-H also lifts parameters onto a single-pred target
/// when all outside uses lie under that target).
pub fn xa_air_opt_jt(blocks: Val, blkidx: Val, aux: Val, hi: Val, valtbl: Val) -> Val {
    let exit_m = nth(0, aux);
    let tests = nth(1, aux);
    let pred_m = nth(2, aux);
    let rr = nth(3, aux);
    let nb = blocks.len();
    let cands = xa_air_opt_jt_find_cands(blocks, 0, nb, pred_m, tail(rr), hi, None);
    if cands.is_none() {
        None
    } else {
        let cst = cons(xa_air_opt_jt_const_scan(cands, blocks, pred_m, HashMap::new()), valtbl);
        let decs = xa_air_opt_jt_decide_cands(cands, blocks, exit_m, tests, pred_m, cst, hi, valtbl, None);
        if decs.is_none() {
            None
        } else {
            let defs_m = xa_air_opt_jt_defs_map(decs, blocks, HashMap::new());
            let rpo_ok = ((!(al_truthy(&(nth(4, aux))))) && pairp(rr));
            let min_rpo = if (al_truthy(&(rpo_ok)) && (defs_m.len() > 0)) {
                al_wrap((xa_air_opt_jt_min_rpo(decs, tail(rr), nb) + 1))
            } else {
                0
            };
            let uses_m = (if (defs_m.len() == 0) { defs_m } else { (if al_truthy(&(rpo_ok)) { xa_air_opt_jt_use_rpo(head(rr), min_rpo, blocks, defs_m, HashMap::new()) } else { xa_air_opt_jt_use_blocks(blocks, 0, nb, defs_m, HashMap::new()) }) });
            let need_dom = (if al_truthy(&(rpo_ok)) { xa_air_opt_jt_need_dom_p(decs, uses_m) } else { None });
            let idom = if al_truthy(&(need_dom)) {
                xa_air_opt_jt_idom(head(rr), pred_m, tail(rr), HashMap::new(), 6)
            } else {
                None
            };
            let cr = (if idom.is_none() { None } else { cons(idom, pred_m) });
            let idefs_m = if cr.is_none() {
                HashMap::new()
            } else {
                xa_air_opt_jt_inst_defs_map(decs, blocks, HashMap::new())
            };
            let iuses_m = (if (idefs_m.len() == 0) { idefs_m } else { (if al_truthy(&(rpo_ok)) { xa_air_opt_jt_use_rpo(head(rr), min_rpo, blocks, idefs_m, HashMap::new()) } else { xa_air_opt_jt_use_blocks(blocks, 0, nb, idefs_m, HashMap::new()) }) });
            let vr = xa_air_opt_jt_valid_loop(decs, blocks, blkidx, defs_m, uses_m, iuses_m, cr, hi, valtbl, None, HashMap::new(), HashMap::new());
            let oks = head(vr);
            let lifts_m = tail(vr);
            if oks.is_none() {
                None
            } else {
                let has_lifts = (lifts_m.len() > 0);
                let ltgt_m = if al_truthy(&(has_lifts)) {
                    xa_air_opt_jt_lift_tgts_map(map_keys(lifts_m), lifts_m, HashMap::new())
                } else {
                    None
                };
                xa_air_opt_jt_apply(blocks, 0, nb, xa_air_opt_jt_group(oks, HashMap::new()), (if al_truthy(&(has_lifts)) { lifts_m } else { None }), ltgt_m, None)
            }
        }
    }
}

/// Pure read-only AIR-H opcodes eligible for first-instruction Partial Redundancy Elimination across a join.
pub fn xa_air_opt_h_pre_op_p(op: Val) -> Val {
    (
        (op == "h.str.byte") ||
        ((op == "h.str.len") || ((op == "h.vec.len") || ((op == "h.car") || (op == "h.cdr"))))
    )
}

/// Classifies every predecessor of candidate join `s` into HIT `(p . (pref . vhit))` or MISS `(p . (pref . iargs))`.
/// Returns `(hits . misses)` or nil if any predecessor cannot be safely rewritten.
pub fn xa_air_opt_h_pre_classify(preds: Val, sname: Val, sparams: Val, npar: Val, op: Val, iargs0: Val, dty: Val, f0: Val, attrs: Val, blocks: Val, exit_m: Val, valtbl: Val, hits: Val, misses: Val) -> Val {
    if preds.is_none() {
        cons(hits, misses)
    } else {
        let p = head(preds);
        let st = exit_m.get(p);
        let pref = if (st.is_none() || al_truthy(&(xa_air_opt_gvn_edge_dead_p(st, sname)))) {
            None
        } else {
            xa_air_opt_jt_edge_ref(al_vec_ref(blocks, p), sname)
        };
        if pref.is_none() {
            None
        } else {
            let pargs = xa_air_v_op_arg2(pref);
            if (!(xa_list_len(pargs) == npar)) {
                None
            } else {
                let sig = xa_air_opt_jt_bind_params(sparams, pargs, None);
                let iargs = xa_air_opt_jt_subst_args(iargs0, sig);
                let key = xa_air_opt_gvn_key(op, iargs, attrs, true, valtbl);
                let hit = (if key.is_none() { None } else { head(st)[0].get(key) });
                if (pairp(hit) &&
                    al_truthy(&(xa_air_type_eq_p(dty, nth(1, hit)))) &&
                    (f0.is_none() || (f0 == nth(2, hit)))) {
                    xa_air_opt_h_pre_classify(tail(preds), sname, sparams, npar, op, iargs0, dty, f0, attrs, blocks, exit_m, valtbl, cons(vec![p, pref, head(hit)], hits), misses)
                } else {
                    xa_air_opt_h_pre_classify(tail(preds), sname, sparams, npar, op, iargs0, dty, f0, attrs, blocks, exit_m, valtbl, hits, cons(vec![p, pref, iargs], misses))
                }
            }
        }
    }
}

/// Checks that no predecessor in `preds` is the PRE split block `s` itself or was already touched by an
/// earlier insertion, which is what makes inserting into every missing predecessor safe.
pub fn xa_air_opt_h_pre_preds_ok_p(preds: Val, s: Val, touched: Val) -> Val {
    if preds.is_none() {
        true
    } else if ((head(preds) == s) || touched.contains_key(head(preds))) {
        None
    } else {
        xa_air_opt_h_pre_preds_ok_p(tail(preds), s, touched)
    }
}

/// Marks every predecessor id in `preds` in `touched`.
pub fn xa_air_opt_h_pre_mark(preds: Val, touched: Val) -> Val {
    if preds.is_none() {
        touched
    } else {
        xa_air_opt_h_pre_mark(tail(preds), map_put(touched, head(preds), true))
    }
}

/// Slices instructions `i..n` of `insts` into a fresh vector (dropping instruction 0 after PRE).
pub fn xa_air_opt_h_pre_drop0(insts: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        xa_air_opt_h_pre_drop0(insts, al_wrap((i + 1)), n, cons(al_vec_ref(insts, i), acc))
    }
}

/// Records terminator rewrites for every HIT predecessor of a PRE join (appending `(var vhit)` to the edge args).
pub fn xa_air_opt_h_pre_hit_reps(hits: Val, sname: Val, grp: Val) -> Val {
    if hits.is_none() {
        grp
    } else {
        let h = head(hits);
        let ph = nth(0, h);
        let nargs = xa_append_fast(xa_air_v_op_arg2(nth(1, h)), vec![vec![sym("var"), nth(2, h)]]);
        let nref = vec![sym("blk-ref"), sname, nargs];
        xa_air_opt_h_pre_hit_reps(tail(hits), sname, map_put(grp, ph, cons(cons(sname, nref), grp.get(ph))))
    }
}

/// Scans joins `b..nb` for first-instruction read-only PRE candidates with >= 1 HIT pred and exactly 1 MISS pred.
pub fn xa_air_opt_h_pre_scan(blocks: Val, b: Val, nb: Val, blkidx: Val, valtbl: Val, pred_m: Val, exit_m: Val, touched: Val, grp: Val, mod_s: Val, new_blks: Val, next_id: Val) -> Val {
    if (b >= nb) {
        vec![grp, mod_s, reverse(new_blks)]
    } else {
        let blk = al_vec_ref(blocks, b);
        let sparams = xa_air_blk_params(blk);
        let insts = xa_air_blk_insts(blk);
        let sattrs = xa_air_blk_attrs(blk);
        let preds = if ((b > 0) &&
                pairp(sparams) &&
                (insts.len() > 0) &&
                (!touched.contains_key(b)) &&
                (!(al_truthy(&(xa_air_opt_tags_has_p(sattrs, "handler"))))) &&
                (!(al_truthy(&(xa_air_opt_tags_has_p(sattrs, "loop-header")))))) {
            pred_m.get(b)
        } else {
            None
        };
        if (!(pairp(preds) &&
            pairp(tail(preds)) &&
            al_truthy(&(xa_air_opt_h_pre_preds_ok_p(preds, b, touched))))) {
            xa_air_opt_h_pre_scan(blocks, al_wrap((b + 1)), nb, blkidx, valtbl, pred_m, exit_m, touched, grp, mod_s, new_blks, next_id)
        } else {
            let ins0 = insts[0];
            let op0 = xa_air_inst_op(ins0);
            let op = (if stringp(op0) { op0 } else { op0.to_string() });
            let dsts = xa_air_inst_dsts(ins0);
            let f0 = xa_air_inst_facts(ins0);
            let attrs = xa_air_inst_attrs(ins0);
            let iargs0 = xa_air_inst_args(ins0);
            let sig_chk = xa_air_opt_jt_bind_params(sparams, sparams, None);
            if (!(pairp(dsts) &&
                tail(dsts).is_none() &&
                al_truthy(&(xa_air_opt_h_pre_op_p(op))) &&
                al_truthy(&(xa_air_opt_jt_args_bound_p(iargs0, sig_chk))) &&
                (f0.is_none() ||
                    (!(al_truthy(&(xa_air_opt_tags_has_p(f0, "unique"))) ||
                        al_truthy(&(xa_air_opt_tags_has_p(f0, "young")))))) &&
                (!al_truthy(&(xa_air_opt_gvn_special_attrs_p(attrs)))))) {
                xa_air_opt_h_pre_scan(blocks, al_wrap((b + 1)), nb, blkidx, valtbl, pred_m, exit_m, touched, grp, mod_s, new_blks, next_id)
            } else {
                let dst0 = head(dsts);
                let d0 = xa_air_v_dst_name(dst0);
                let dty = xa_air_v_dst_type(dst0);
                let sname = xa_air_blk_name(blk);
                let cls = xa_air_opt_h_pre_classify(preds, sname, sparams, xa_list_len(sparams), op, iargs0, dty, f0, attrs, blocks, exit_m, valtbl, None, None);
                if (cls.is_none() || head(cls).is_none() || tail(cls).is_none() || (!tail(tail(cls)).is_none())) {
                    xa_air_opt_h_pre_scan(blocks, al_wrap((b + 1)), nb, blkidx, valtbl, pred_m, exit_m, touched, grp, mod_s, new_blks, next_id)
                } else {
                    let hits = head(cls);
                    let miss = head(tail(cls));
                    let pm = nth(0, miss);
                    let pm_ref = nth(1, miss);
                    let pm_iargs = nth(2, miss);
                    let pre_name = concat("__pre_", b.to_string(), "_", pm.to_string());
                    let nd0 = concat(d0, "__pre_", pm.to_string());
                    if (blkidx.contains_key(pre_name) || (!((xa_air_v_val_entry(nd0, valtbl)).is_none()))) {
                        xa_air_opt_h_pre_scan(blocks, al_wrap((b + 1)), nb, blkidx, valtbl, pred_m, exit_m, touched, grp, mod_s, new_blks, next_id)
                    } else {
                        let pre_ins = xa_air_mk_inst(vec![vec![nd0, dty]], op, pm_iargs, f0, xa_air_inst_src(ins0), attrs);
                        let pre_args = xa_append_fast(xa_air_v_op_arg2(pm_ref), vec![vec![sym("var"), nd0]]);
                        let pre_term = xa_air_mk_term("jump", vec![vec![sym("blk-ref"), sname, pre_args]], xa_air_inst_src(ins0), None);
                        let pre_blk = xa_air_mk_blk(next_id, pre_name, None, vec![pre_ins], pre_term, None);
                        let new_par = (if f0.is_none() { vec![d0, dty] } else { vec![d0, dty, f0] });
                        let s_nblk = xa_air_mk_blk(
                            xa_air_blk_id(blk),
                            sname,
                            xa_append_fast(sparams, vec![new_par]),
                            xa_air_opt_h_pre_drop0(insts, 1, insts.len(), None),
                            xa_air_blk_term(blk),
                            sattrs
                        );
                        let grp1 = xa_air_opt_h_pre_hit_reps(hits, sname, grp);
                        let grp2 = map_put(grp1, pm, cons(cons(sname, vec![sym("blk-ref"), pre_name, None]), grp1.get(pm)));
                        let touched1 = xa_air_opt_h_pre_mark(preds, map_put(touched, b, true));
                        xa_air_opt_h_pre_scan(blocks, al_wrap((b + 1)), nb, blkidx, valtbl, pred_m, exit_m, touched1, grp2, map_put(mod_s, b, s_nblk), cons(pre_blk, new_blks), al_wrap((next_id + 1)))
                    }
                }
            }
        }
    }
}

/// Rebuilds the block vector with PRE terminator rewrites, updated joins, and appended edge-split blocks.
pub fn xa_air_opt_h_pre_apply(blocks: Val, b: Val, nb: Val, grp: Val, mod_s: Val, new_blks: Val, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(xa_append_fast(reverse(acc), new_blks))
    } else {
        let mblk = mod_s.get(b);
        let blk = (if mblk.is_none() { al_vec_ref(blocks, b) } else { mblk });
        let reps = grp.get(b);
        let nblk = if reps.is_none() {
            blk
        } else {
            {
                let term = xa_air_blk_term(blk);
                xa_air_mk_blk(
                    xa_air_blk_id(blk),
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    xa_air_blk_insts(blk),
                    xa_air_mk_term(
                        xa_air_term_op(term),
                        xa_air_opt_jt_rewrite_args(xa_air_term_args(term), reps, None),
                        xa_air_term_src(term),
                        xa_air_term_attrs(term)
                    ),
                    xa_air_blk_attrs(blk)
                )
            }
        };
        xa_air_opt_h_pre_apply(blocks, al_wrap((b + 1)), nb, grp, mod_s, new_blks, cons(nblk, acc))
    }
}

/// Runs a fresh GVN pass after AIR-H jump threading and hoists partially redundant first-instruction
/// immutable reads (`h.str.byte`/`h.str.len`/`h.vec.len`/`h.car`/`h.cdr`) off hot paths via single-edge splits.
pub fn xa_air_opt_h_pre_after_jt(blocks: Val, blkidx: Val, valtbl: Val, has_hnd: Val) -> Val {
    let g = xa_air_opt_gvn_opt_aux(blocks, blkidx, None, true, valtbl, has_hnd, true);
    let gb = nth(0, g);
    let aux = nth(4, g);
    if aux.is_none() {
        cons(gb, nth(1, g))
    } else {
        let nb = gb.len();
        let pr = xa_air_opt_h_pre_scan(gb, 0, nb, blkidx, valtbl, nth(2, aux), nth(0, aux), HashMap::new(), HashMap::new(), HashMap::new(), None, nb);
        if (nth(2, pr)).is_none() {
            cons(gb, nth(1, g))
        } else {
            cons(xa_air_opt_h_pre_apply(gb, 0, nb, nth(0, pr), nth(1, pr), nth(2, pr), None), true)
        }
    }
}

/// GVN + jump-threading with explicit `vtrack-p` control (disabled on `-O1` to keep fast-compile overhead zero).
// local
fn xa_air_opt_gvn_jt_v(blocks: Val, blkidx: Val, rr_opt: Val, hi: Val, valtbl: Val, has_hnd: Val, scan_body_p: Val, vtrack_p: Val) -> Val {
    let g = xa_air_opt_gvn_opt_aux_v(blocks, blkidx, rr_opt, hi, valtbl, has_hnd, scan_body_p, vtrack_p);
    let gb = nth(0, g);
    let aux = nth(4, g);
    let jb = (if aux.is_none() { None } else { xa_air_opt_jt(gb, blkidx, aux, hi, valtbl) });
    if jb.is_none() {
        vec![gb, nth(1, g), nth(2, g), nth(3, g)]
    } else {
        vec![jb, true, true, None]
    }
}

/// GVN followed by one jump-threading pass over its dataflow facts; returns (blocks changed cfg-changed rpo-pair).
pub fn xa_air_opt_gvn_jt(blocks: Val, blkidx: Val, rr_opt: Val, hi: Val, valtbl: Val, has_hnd: Val, scan_body_p: Val) -> Val {
    xa_air_opt_gvn_jt_v(blocks, blkidx, rr_opt, hi, valtbl, has_hnd, scan_body_p, (!al_truthy(&(hi))))
}

/// Runs availability-driven GVN and branch folding; returns (blocks changed cfg-changed rpo-pair).
pub fn xa_air_opt_gvn(blocks: Val, blkidx: Val, rr_opt: Val, hi: Val, valtbl: Val) -> Val {
    let nb = blocks.len();
    xa_air_opt_gvn_opt(blocks, blkidx, rr_opt, hi, valtbl, (if (nb <= 1) { None } else { xa_air_opt_has_handler_p(blocks, 0, nb) }), true)
}

/// Records every incoming blk-ref edge count, and edge arguments only for blocks that declare block parameters.
/// Unified in-place `!map` scan of reachable blocks in RPO collecting incoming edge lists/counts and abnormal/catch info.
// local
// !unique: in_edges_m: !map, in_cnt_m: !map, abnormal_m: !map, has_ce_m: !map
fn xa_air_opt_l_sc_scan_u(rpo: Val, blocks: Vec<Val>, blkidx: Val, scan_body_p: Val, b: i64, targs: Val, insts: Val, i: i64, ni: i64, ab_args: Val, in_edges_m: HashMap<Val, Val>, in_cnt_m: HashMap<Val, Val>, abnormal_m: HashMap<Val, Val>, has_ce_m: HashMap<Val, Val>) -> Val {
    if pairp(targs) {
        let a = head(targs);
        let tag = (if pairp(a) { head(a) } else { None });
        let bref = (if al_eq(tag, sym("blk-ref")) { a } else { (if (al_eq(tag, sym("sw-arm")) && pairp(nth(2, a)) && al_eq(head(nth(2, a)), sym("blk-ref"))) { nth(2, a) } else { None }) });
        let tid = (if bref.is_none() { None } else { blkidx.get(nth(1, bref)) });
        if tid.is_none() {
            xa_air_opt_l_sc_scan_u(rpo, blocks, blkidx, scan_body_p, b, tail(targs), insts, i, ni, None, in_edges_m, in_cnt_m, abnormal_m, has_ce_m)
        } else {
            let prev_c = in_cnt_m.get(tid);
            let nc = (if prev_c.is_none() { 1 } else { al_wrap((prev_c + 1)) });
            let has_p = pairp(xa_air_blk_params(al_vec_ref(blocks, tid)));
            xa_air_opt_l_sc_scan_u(rpo, blocks, blkidx, scan_body_p, b, tail(targs), insts, i, ni, None, if al_truthy(&(has_p)) {
                map_put(in_edges_m, tid, cons(nth(2, bref), in_edges_m.get(tid)))
            } else {
                in_edges_m
            }, map_put(in_cnt_m, tid, nc), abnormal_m, has_ce_m)
        }
    } else if pairp(ab_args) {
        let a = head(ab_args);
        let ref_ = (if al_eq(xa_air_v_op_tag(a), sym("sw-arm")) { nth(2, a) } else { a });
        let s = (if al_eq(xa_air_v_op_tag(ref_), sym("blk-ref")) { blkidx.get(nth(1, ref_)) } else { None });
        xa_air_opt_l_sc_scan_u(rpo, blocks, blkidx, scan_body_p, b, None, insts, i, ni, tail(ab_args), in_edges_m, in_cnt_m, (if s.is_none() { abnormal_m } else { map_put(abnormal_m, s, true) }), has_ce_m)
    } else if (i < ni) {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins);
        if ((op == "h.catch.enter") || al_eq(op, sym("h.catch.enter"))) {
            xa_air_opt_l_sc_scan_u(rpo, blocks, blkidx, scan_body_p, b, None, insts, al_wrap((i + 1)), ni, xa_air_inst_args(ins), in_edges_m, in_cnt_m, abnormal_m, map_put(has_ce_m, b, true))
        } else if ((op == "h.case") || al_eq(op, sym("h.case"))) {
            xa_air_opt_l_sc_scan_u(rpo, blocks, blkidx, scan_body_p, b, None, insts, al_wrap((i + 1)), ni, xa_air_inst_args(ins), in_edges_m, in_cnt_m, abnormal_m, has_ce_m)
        } else {
            xa_air_opt_l_sc_scan_u(rpo, blocks, blkidx, scan_body_p, b, None, insts, al_wrap((i + 1)), ni, None, in_edges_m, in_cnt_m, abnormal_m, has_ce_m)
        }
    } else if rpo.is_none() {
        vec![in_edges_m, in_cnt_m, abnormal_m, has_ce_m]
    } else {
        let nb = head(rpo);
        let blk = al_vec_ref(blocks, nb);
        let term = xa_air_blk_term(blk);
        let is = (if al_truthy(&(scan_body_p)) { xa_air_blk_insts(blk) } else { None });
        xa_air_opt_l_sc_scan_u(tail(rpo), blocks, blkidx, scan_body_p, nb, (if term.is_none() { None } else { xa_air_term_args(term) }), is, 0, (if is.is_none() { 0 } else { is.len() }), None, in_edges_m, in_cnt_m, abnormal_m, has_ce_m)
    }
}

/// Scans reachable blocks in RPO to collect exact incoming edge lists/counts and abnormal/catch metadata via `!map`.
pub fn xa_air_opt_l_sc_scan_rpo(rpo: Val, blocks: Val, blkidx: Val, scan_body_p: Val, in_edges_m: Val, in_cnt_m: Val, abnormal_m: Val, has_ce_m: Val) -> Val {
    xa_air_opt_l_sc_scan_u(rpo, blocks, blkidx, scan_body_p, 0, None, None, 0, 0, None, if (in_edges_m.len() == 0) {
        HashMap::new()
    } else {
        xa_air_copy_to_umap(map_keys(in_edges_m), in_edges_m, HashMap::new())
    }, if (in_cnt_m.len() == 0) {
        HashMap::new()
    } else {
        xa_air_copy_to_umap(map_keys(in_cnt_m), in_cnt_m, HashMap::new())
    }, if (abnormal_m.len() == 0) {
        HashMap::new()
    } else {
        xa_air_copy_to_umap(map_keys(abnormal_m), abnormal_m, HashMap::new())
    }, if (has_ce_m.len() == 0) {
        HashMap::new()
    } else {
        xa_air_copy_to_umap(map_keys(has_ce_m), has_ce_m, HashMap::new())
    })
}

/// Checks whether a single fact on a block parameter is safely preserved when substituted with `rep-facts` at AIR-L:
/// `"fix"` is always safe to drop; `("kind" K)` and `("tag" T)` require the exact fact on `rep-facts` (needed by atomic
/// and offset-checked ops); all other facts (ownership, immutability, range, len-of, noescape, unknown) stay protected.
pub fn xa_air_opt_l_sc_fact_compat_p(f: Val, rep_facts: Val) -> Val {
    if (f == "fix") {
        true
    } else if (pairp(f) && ((head(f) == "kind") || (head(f) == "tag"))) {
        xa_air_opt_list_has_eq_p(rep_facts, f)
    } else {
        None
    }
}

/// Checks whether every fact in `facts` is preserved by `rep-facts` during AIR-L block-parameter elimination.
pub fn xa_air_opt_l_sc_facts_compat_p(facts: Val, rep_facts: Val) -> Val {
    if facts.is_none() {
        true
    } else if (!(al_truthy(&(xa_air_opt_l_sc_fact_compat_p(head(facts), rep_facts))))) {
        None
    } else {
        xa_air_opt_l_sc_facts_compat_p(tail(facts), rep_facts)
    }
}

/// Checks whether a single fact is an AIR-L candidate (safe to inspect against `rep-facts`).
pub fn xa_air_opt_l_sc_droppable_fact_p(f: Val) -> Val {
    ((f == "fix") || (pairp(f) && ((head(f) == "kind") || (head(f) == "tag"))))
}

/// Checks whether a fact list carries any ownership, immutability, range, len-of, noescape, or unknown fact
/// that is not guaranteed to be preserved when replacing a block parameter at AIR-L.
pub fn xa_air_opt_l_sc_protected_fact_p(facts: Val) -> Val {
    if facts.is_none() {
        None
    } else if (!al_truthy(&(xa_air_opt_l_sc_droppable_fact_p(head(facts))))) {
        true
    } else {
        xa_air_opt_l_sc_protected_fact_p(tail(facts))
    }
}

/// Builds a membership set of a block's formal parameter names to prevent simultaneous-param substitution cycles.
pub fn xa_air_opt_l_sc_bparam_set(bparams: Val, acc: Val) -> Val {
    if bparams.is_none() {
        acc
    } else {
        xa_air_opt_l_sc_bparam_set(tail(bparams), map_put(acc, xa_air_v_param_name(head(bparams)), true))
    }
}

/// Checks whether every incoming edge slot j passes either self (pname) or a single agreeing 'var name; returns rep or nil.
pub fn xa_air_opt_l_sc_check_param(edges: Val, j: Val, pname: Val, rep: Val) -> Val {
    if edges.is_none() {
        rep
    } else {
        let arg = nth(j, head(edges));
        if (!(al_eq(xa_air_v_op_tag(arg), sym("var")))) {
            None
        } else {
            let aname = xa_air_v_op_arg1(arg);
            if (aname == pname) {
                xa_air_opt_l_sc_check_param(tail(edges), j, pname, rep)
            } else if rep.is_none() {
                xa_air_opt_l_sc_check_param(tail(edges), j, pname, aname)
            } else if (rep == aname) {
                xa_air_opt_l_sc_check_param(tail(edges), j, pname, rep)
            } else {
                None
            }
        }
    }
}

/// Inspects one block's parameters for trivial single-pred or loop-invariant SSA definitions; returns (kept mask subst any-drop).
/// Path-compresses rep through subst so long trivial chains always resolve in 1 hop, and guards immutable/unique/young reps.
pub fn xa_air_opt_l_sc_params_loop(bparams: Val, j: Val, edges: Val, bp_set: Val, b_rpo: Val, rpo_num: Val, valtbl: Val, orig_blocks: Val, mut_m: Val, kept_acc: Val, mask_acc: Val, subst: Val, any_drop: Val) -> Val {
    if bparams.is_none() {
        vec![reverse(kept_acc), reverse(mask_acc), subst, any_drop]
    } else {
        let p = head(bparams);
        let pname = xa_air_v_param_name(p);
        let pty = xa_air_v_param_type(p);
        let pfacts = xa_air_v_param_facts(p);
        let vfacts = xa_air_v_val_facts(pname, valtbl);
        let root_op = xa_word_l_sc_resolve_param(
            pname,
            pty,
            pfacts,
            vfacts,
            edges,
            j,
            bp_set,
            b_rpo,
            rpo_num,
            valtbl,
            orig_blocks,
            mut_m,
            subst
        );
        if (!root_op.is_none()) {
            xa_air_opt_l_sc_params_loop(tail(bparams), al_wrap((j + 1)), edges, bp_set, b_rpo, rpo_num, valtbl, orig_blocks, mut_m, kept_acc, cons(None, mask_acc), map_put(subst, pname, root_op), true)
        } else {
            xa_air_opt_l_sc_params_loop(tail(bparams), al_wrap((j + 1)), edges, bp_set, b_rpo, rpo_num, valtbl, orig_blocks, mut_m, cons(p, kept_acc), cons(true, mask_acc), subst, any_drop)
        }
    }
}

/// Collects all trivial and loop-invariant block parameters across reachable non-entry, non-handler blocks.
pub fn xa_air_opt_l_sc_find_elim(rpo: Val, blocks: Val, orig_blocks: Val, in_edges_m: Val, abnormal_m: Val, rpo_num: Val, valtbl: Val, mut_m: Val, drop_m: Val, new_bp_m: Val, subst: Val) -> Val {
    if rpo.is_none() {
        vec![drop_m, new_bp_m, subst]
    } else {
        let b = head(rpo);
        let blk = al_vec_ref(blocks, b);
        let bparams = xa_air_blk_params(blk);
        if ((b == 0) ||
            bparams.is_none() ||
            abnormal_m.contains_key(b) ||
            al_truthy(&(xa_air_opt_tags_has_p(xa_air_blk_attrs(blk), "handler")))) {
            xa_air_opt_l_sc_find_elim(tail(rpo), blocks, orig_blocks, in_edges_m, abnormal_m, rpo_num, valtbl, mut_m, drop_m, new_bp_m, subst)
        } else {
            let edges = in_edges_m.get(b);
            if edges.is_none() {
                xa_air_opt_l_sc_find_elim(tail(rpo), blocks, orig_blocks, in_edges_m, abnormal_m, rpo_num, valtbl, mut_m, drop_m, new_bp_m, subst)
            } else {
                let bp_set = xa_air_opt_l_sc_bparam_set(bparams, HashMap::new());
                let pr = xa_air_opt_l_sc_params_loop(bparams, 0, edges, bp_set, xa_air_opt_rn_get(rpo_num, b), rpo_num, valtbl, orig_blocks, mut_m, None, None, subst, None);
                if (nth(3, pr)).is_none() {
                    xa_air_opt_l_sc_find_elim(tail(rpo), blocks, orig_blocks, in_edges_m, abnormal_m, rpo_num, valtbl, mut_m, drop_m, new_bp_m, subst)
                } else {
                    xa_air_opt_l_sc_find_elim(tail(rpo), blocks, orig_blocks, in_edges_m, abnormal_m, rpo_num, valtbl, mut_m, map_put(drop_m, xa_air_blk_name(blk), nth(1, pr)), map_put(new_bp_m, b, nth(0, pr)), nth(2, pr))
                }
            }
        }
    }
}

/// Filters a block-reference argument list according to a boolean keep-mask.
pub fn xa_air_opt_l_sc_filter_mask(args: Val, mask: Val, acc: Val) -> Val {
    if (args.is_none() || mask.is_none()) {
        reverse(acc)
    } else {
        xa_air_opt_l_sc_filter_mask(tail(args), tail(mask), (if al_truthy(&(head(mask))) { cons(head(args), acc) } else { acc }))
    }
}

/// Strips eliminated parameter slots from a single 'blk-ref operand without self-recursion.
pub fn xa_air_opt_l_sc_strip_blkref(opnd: Val, drop_m: Val) -> Val {
    if (pairp(opnd) && al_eq(head(opnd), sym("blk-ref"))) {
        let mask = drop_m.get(nth(1, opnd));
        if mask.is_none() {
            opnd
        } else {
            vec![sym("blk-ref"), nth(1, opnd), xa_air_opt_l_sc_filter_mask(nth(2, opnd), mask, None)]
        }
    } else {
        opnd
    }
}

/// Strips eliminated parameter slots from a single 'blk-ref or 'sw-arm operand.
pub fn xa_air_opt_l_sc_strip_op(opnd: Val, drop_m: Val) -> Val {
    if (!pairp(opnd)) {
        opnd
    } else {
        let tag = head(opnd);
        if al_eq(tag, sym("blk-ref")) {
            xa_air_opt_l_sc_strip_blkref(opnd, drop_m)
        } else if al_eq(tag, sym("sw-arm")) {
            let bref = nth(2, opnd);
            let nbref = xa_air_opt_l_sc_strip_blkref(bref, drop_m);
            if al_eq(nbref, bref) {
                opnd
            } else {
                vec![sym("sw-arm"), nth(1, opnd), nbref]
            }
        } else {
            opnd
        }
    }
}

/// Strips eliminated parameter slots across a terminator's operand list, preserving identity when unchanged.
pub fn xa_air_opt_l_sc_strip_ops(ops: Val, drop_m: Val, acc: Val, chg: Val) -> Val {
    if ops.is_none() {
        if al_truthy(&(chg)) {
            reverse(acc)
        } else {
            None
        }
    } else {
        let o0 = head(ops);
        let o1 = xa_air_opt_l_sc_strip_op(o0, drop_m);
        xa_air_opt_l_sc_strip_ops(tail(ops), drop_m, cons(o1, acc), (if al_truthy(&(chg)) { chg } else { (!(al_eq(o0, o1))) }))
    }
}

/// Rewrites a terminator's blk-ref argument lists to match stripped target block parameters.
pub fn xa_air_opt_l_sc_strip_term(term: Val, drop_m: Val) -> Val {
    if (term.is_none() || (drop_m.len() == 0)) {
        term
    } else {
        let args = xa_air_term_args(term);
        let nargs = xa_air_opt_l_sc_strip_ops(args, drop_m, None, None);
        if nargs.is_none() {
            term
        } else {
            xa_air_mk_term(xa_air_term_op(term), nargs, xa_air_term_src(term), xa_air_term_attrs(term))
        }
    }
}

/// Applies eliminated block params, stripped edge args, and transitive substitutions (parameter `len-of` facts too)
/// across reachable blocks.
pub fn xa_air_opt_l_sc_apply_rpo(rpo: Val, blocks: Val, drop_m: Val, new_bp_m: Val, subst: Val, blks_m: Val) -> Val {
    if rpo.is_none() {
        blks_m
    } else {
        let b = head(rpo);
        let blk = al_vec_ref(blocks, b);
        let bp0 = (if new_bp_m.contains_key(b) { new_bp_m.get(b) } else { xa_air_blk_params(blk) });
        let bp1 = xa_air_opt_subst_params(bp0, subst);
        let has_nbp = (new_bp_m.contains_key(b) || (!(al_eq(bp1, bp0))));
        let insts0 = xa_air_blk_insts(blk);
        let insts1 = xa_air_opt_subst_insts_if_changed(insts0, 0, insts0.len(), subst);
        let term0 = xa_air_blk_term(blk);
        let term1 = xa_air_opt_l_sc_strip_term(term0, drop_m);
        let term2 = xa_air_opt_subst_term(term1, subst);
        let nblks_m = if (al_truthy(&(has_nbp)) || (!(al_eq(insts1, insts0))) || (!(al_eq(term2, term0)))) {
            map_put(blks_m, b, xa_air_mk_blk(b, xa_air_blk_name(blk), bp1, insts1, term2, xa_air_blk_attrs(blk)))
        } else {
            blks_m
        };
        xa_air_opt_l_sc_apply_rpo(tail(rpo), blocks, drop_m, new_bp_m, subst, nblks_m)
    }
}

/// Looks up a block's latest version from an edit overlay map or falls back to the original block vector.
pub fn xa_air_opt_l_sc_blk_at(b: Val, blocks: Val, blks_m: Val) -> Val {
    let eb = blks_m.get(b);
    if eb.is_none() {
        al_vec_ref(blocks, b)
    } else {
        eb
    }
}

/// Checks whether target block tblk has compatible attributes for merging into a predecessor with cold flag cur-cold.
pub fn xa_air_opt_l_sc_merge_attrs_ok_p(tattrs: Val, cur_cold: Val) -> Val {
    if tattrs.is_none() {
        true
    } else {
        if al_truthy(&(cur_cold)) {
            if pairp(tattrs) {
                (if tail(tattrs).is_none() { xa_air_opt_tags_has_p(tattrs, "cold") } else { None })
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Checks whether a block's first instruction is a pinned op (such as h.refine) that must stay in the leading prefix.
pub fn xa_air_opt_l_sc_starts_pinned_p(insts: Val) -> Val {
    if (insts.len() <= 0) {
        None
    } else {
        let op = xa_air_inst_op(insts[0]);
        let opstr = (if stringp(op) { op } else { op.to_string() });
        let info = xa_air_op_info(opstr);
        ((!info.is_none()) && (!((nth(5, info) & 4) == 0)))
    }
}

/// Checks if a terminator is a parameterless unconditional jump and returns its target block ID, or nil.
pub fn xa_air_opt_l_sc_jump_target_id(term: Val, blkidx: Val) -> Val {
    if ((!term.is_none()) && (xa_air_term_op(term).to_string() == "jump")) {
        let targs = xa_air_term_args(term);
        if (pairp(targs) &&
            tail(targs).is_none() &&
            al_eq(xa_air_v_op_tag(head(targs)), sym("blk-ref")) &&
            xa_air_v_op_arg2(head(targs)).is_none()) {
            blkidx.get(xa_air_v_op_arg1(head(targs)))
        } else {
            None
        }
    } else {
        None
    }
}

/// Follows a chain of single-predecessor parameterless unconditional jumps from head block b, absorbing each target.
pub fn xa_air_opt_l_sc_merge_chain(b: Val, cur_term: Val, cur_cold: Val, cur_has_ce: Val, rev_acc: Val, blocks: Val, blks_m: Val, blkidx: Val, in_cnt_m: Val, abnormal_m: Val, has_ce_m: Val, absorbed: Val, merged_any: Val) -> Val {
    let tid = (if al_truthy(&(cur_has_ce)) { None } else { xa_air_opt_l_sc_jump_target_id(cur_term, blkidx) });
    if (tid.is_none() ||
        (tid == 0) ||
        (tid == b) ||
        absorbed.contains_key(tid) ||
        abnormal_m.contains_key(tid) ||
        (!(in_cnt_m.get(tid) == 1))) {
        vec![rev_acc, cur_term, absorbed, merged_any]
    } else {
        let tblk = xa_air_opt_l_sc_blk_at(tid, blocks, blks_m);
        let tparams = xa_air_blk_params(tblk);
        let tattrs = xa_air_blk_attrs(tblk);
        let ti = xa_air_blk_insts(tblk);
        let pred_nonempty = if al_truthy(&(merged_any)) {
            pairp(rev_acc)
        } else {
            ((xa_air_blk_insts(xa_air_opt_l_sc_blk_at(b, blocks, blks_m))).len() > 0)
        };
        if ((!tparams.is_none()) ||
            (!(al_truthy(&(xa_air_opt_l_sc_merge_attrs_ok_p(tattrs, cur_cold))))) ||
            (al_truthy(&(pred_nonempty)) && al_truthy(&(xa_air_opt_l_sc_starts_pinned_p(ti))))) {
            vec![rev_acc, cur_term, absorbed, merged_any]
        } else {
            let base_rev = if al_truthy(&(merged_any)) {
                rev_acc
            } else {
                {
                    let bi = xa_air_blk_insts(xa_air_opt_l_sc_blk_at(b, blocks, blks_m));
                    xa_air_opt_vec_to_rev_list(bi, 0, bi.len(), None)
                }
            };
            let nrev = xa_air_opt_vec_to_rev_list(ti, 0, ti.len(), base_rev);
            xa_air_opt_l_sc_merge_chain(b, xa_air_blk_term(tblk), cur_cold, has_ce_m.contains_key(tid), nrev, blocks, blks_m, blkidx, in_cnt_m, abnormal_m, has_ce_m, map_put(absorbed, tid, true), true)
        }
    }
}

/// Merges single-predecessor unconditional-jump blocks in forward RPO order (always starting at chain heads).
pub fn xa_air_opt_l_sc_merge_rpo(rpo: Val, blocks: Val, blks_m: Val, blkidx: Val, in_cnt_m: Val, abnormal_m: Val, has_ce_m: Val, merged_m: Val, absorbed: Val) -> Val {
    if rpo.is_none() {
        cons(merged_m, absorbed)
    } else {
        let b = head(rpo);
        if absorbed.contains_key(b) {
            xa_air_opt_l_sc_merge_rpo(tail(rpo), blocks, blks_m, blkidx, in_cnt_m, abnormal_m, has_ce_m, merged_m, absorbed)
        } else {
            let blk = xa_air_opt_l_sc_blk_at(b, blocks, blks_m);
            let cold_p = xa_air_opt_tags_has_p(xa_air_blk_attrs(blk), "cold");
            let mc = xa_air_opt_l_sc_merge_chain(b, xa_air_blk_term(blk), cold_p, has_ce_m.contains_key(b), None, blocks, blks_m, blkidx, in_cnt_m, abnormal_m, has_ce_m, absorbed, None);
            if (nth(3, mc)).is_none() {
                xa_air_opt_l_sc_merge_rpo(tail(rpo), blocks, blks_m, blkidx, in_cnt_m, abnormal_m, has_ce_m, merged_m, absorbed)
            } else {
                let nblk = xa_air_mk_blk(
                    b,
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    xa_air_list_to_vec(reverse(nth(0, mc))),
                    nth(1, mc),
                    xa_air_blk_attrs(blk)
                );
                xa_air_opt_l_sc_merge_rpo(tail(rpo), blocks, blks_m, blkidx, in_cnt_m, abnormal_m, has_ce_m, map_put(merged_m, b, nblk), nth(2, mc))
            }
        }
    }
}

/// Compacts surviving reachable, non-absorbed blocks contiguously from 0 while recording old-to-new IDs and blkidx.
pub fn xa_air_opt_l_sc_compact_loop(blocks: Val, b: Val, nb: Val, rpo_num: Val, blks_m: Val, merged_m: Val, absorbed: Val, next_id: Val, acc: Val, blkidx: Val, id_map: Val) -> Val {
    if (b >= nb) {
        vec![xa_air_list_to_vec(reverse(acc)), blkidx, id_map]
    } else if (((b == 0) || al_truthy(&(xa_air_opt_rn_has(rpo_num, b)))) && (!absorbed.contains_key(b))) {
        let mb = merged_m.get(b);
        let blk0 = (if (!mb.is_none()) { mb } else { xa_air_opt_l_sc_blk_at(b, blocks, blks_m) });
        let bname = xa_air_blk_name(blk0);
        let nblk = if (xa_air_blk_id(blk0) == next_id) {
            blk0
        } else {
            xa_air_mk_blk(
                next_id,
                bname,
                xa_air_blk_params(blk0),
                xa_air_blk_insts(blk0),
                xa_air_blk_term(blk0),
                xa_air_blk_attrs(blk0)
            )
        };
        xa_air_opt_l_sc_compact_loop(blocks, al_wrap((b + 1)), nb, rpo_num, blks_m, merged_m, absorbed, al_wrap((next_id + 1)), cons(nblk, acc), map_put(blkidx, bname, next_id), (if id_map.is_none() { None } else { map_put(id_map, b, next_id) }))
    } else {
        xa_air_opt_l_sc_compact_loop(blocks, al_wrap((b + 1)), nb, rpo_num, blks_m, merged_m, absorbed, next_id, acc, blkidx, id_map)
    }
}

/// Runs AIR-L trivial/loop-invariant block-parameter elimination, single-predecessor jump block merging,
/// and unreachable-block compaction; returns (blocks blkidx changed rpo-pair).
pub fn xa_air_opt_l_simp_cfg_core(blocks: Val, orig_blocks: Val, blkidx: Val, valtbl: Val, rr_opt: Val, has_hnd: Val, has_hcase: Val) -> Val {
    let nb = blocks.len();
    if (nb <= 1) {
        vec![
            blocks,
            blkidx,
            None,
            (if (nb == 1) { cons(vec![0], map_put(HashMap::new(), 0, 0)) } else { None })
        ]
    } else {
        let rr = (if rr_opt.is_none() { xa_air_opt_blks_rpo_opt(blocks, blkidx, has_hnd) } else { rr_opt });
        let rpo = head(rr);
        let rpo_num = tail(rr);
        let sc = xa_air_opt_l_sc_scan_rpo(rpo, blocks, blkidx, (if al_truthy(&(has_hnd)) { has_hnd } else { has_hcase }), HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new());
        let in_edges_m = nth(0, sc);
        let in_cnt_m = nth(1, sc);
        let abnormal_m = nth(2, sc);
        let has_ce_m = nth(3, sc);
        let rw = if (al_truthy(&(has_hnd)) || al_truthy(&(has_hcase))) {
            None
        } else {
            xa_air_opt_l_pair_first(blocks, blkidx, in_cnt_m, valtbl)
        };
        let bs = (if rw.is_none() { blocks } else { xa_air_opt_h_merge_blks(blocks, 0, nb, rw, None) });
        let rr1 = (if rw.is_none() { rr } else { xa_air_opt_blks_rpo_opt(bs, blkidx, None) });
        let rpo1 = head(rr1);
        let rn1 = tail(rr1);
        let mut_m = xa_air_opt_l_sc_build_mut_set(orig_blocks, in_edges_m, valtbl);
        let el = xa_air_opt_l_sc_find_elim(rpo1, bs, orig_blocks, in_edges_m, abnormal_m, rn1, valtbl, mut_m, HashMap::new(), HashMap::new(), HashMap::new());
        let drop_m = nth(0, el);
        let new_bp_m = nth(1, el);
        let subst = nth(2, el);
        let blks_m = if (drop_m.len() == 0) {
            HashMap::new()
        } else {
            xa_air_opt_l_sc_apply_rpo(rpo1, bs, drop_m, new_bp_m, subst, HashMap::new())
        };
        let mr = xa_air_opt_l_sc_merge_rpo(rpo1, bs, blks_m, blkidx, in_cnt_m, abnormal_m, has_ce_m, HashMap::new(), HashMap::new());
        let merged_m = head(mr);
        let absorbed = tail(mr);
        let has_unreach = (xa_air_opt_rn_count(rn1) < nb);
        if ((drop_m.len() == 0) && (merged_m.len() == 0) && (!al_truthy(&(has_unreach)))) {
            vec![bs, blkidx, (!rw.is_none()), rr1]
        } else {
            let cp = xa_air_opt_l_sc_compact_loop(bs, 0, nb, rn1, blks_m, merged_m, absorbed, 0, None, HashMap::new(), xa_air_opt_idm_init(nb));
            let nblks = nth(0, cp);
            let nblkidx = nth(1, cp);
            let id_map = xa_air_opt_idm_table(nb, rn1, absorbed, nth(2, cp));
            let nrpo = xa_air_opt_remap_rpo(rpo1, id_map, None);
            let nrpo_num = xa_air_opt_rpo_rank(nrpo, nblks.len());
            vec![nblks, nblkidx, true, cons(nrpo, nrpo_num)]
        }
    }
}

/// Extracts `(cond-var h-id c-id)` from a 0-arg `br` terminator between two distinct non-self blocks, else nil.
pub fn xa_air_opt_l_fd_br(blk: Val, b: Val, blkidx: Val) -> Val {
    let term = xa_air_blk_term(blk);
    if (term.is_none() ||
        (!({
            let o = xa_air_term_op(term);
            if stringp(o) {
                o
            } else {
                o.to_string()
            }
        } == "br"))) {
        None
    } else {
        let targs = xa_air_term_args(term);
        let c = nth(0, targs);
        let tr = nth(1, targs);
        let fr = nth(2, targs);
        if (al_eq(xa_air_v_op_tag(c), sym("var")) &&
            al_eq(xa_air_v_op_tag(tr), sym("blk-ref")) &&
            xa_air_v_op_arg2(tr).is_none() &&
            al_eq(xa_air_v_op_tag(fr), sym("blk-ref")) &&
            xa_air_v_op_arg2(fr).is_none()) {
            let hi = blkidx.get(xa_air_v_op_arg1(tr));
            let ci = blkidx.get(xa_air_v_op_arg1(fr));
            if ((!hi.is_none()) &&
                (!ci.is_none()) &&
                (!(hi == ci)) &&
                (!(hi == b)) &&
                (!(ci == b)) &&
                (hi > 0) &&
                (ci > 0)) {
                vec![xa_air_v_op_arg1(c), hi, ci]
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Extracts `(tgt-id . edge-args)` from an unconditional `jump` terminator, else nil.
pub fn xa_air_opt_l_fd_jump(blk: Val, blkidx: Val) -> Val {
    let term = xa_air_blk_term(blk);
    if (term.is_none() ||
        (!({
            let o = xa_air_term_op(term);
            if stringp(o) {
                o
            } else {
                o.to_string()
            }
        } == "jump"))) {
        None
    } else {
        let r = head(xa_air_term_args(term));
        if al_eq(xa_air_v_op_tag(r), sym("blk-ref")) {
            let tid = blkidx.get(xa_air_v_op_arg1(r));
            if ((!tid.is_none()) && (tid > 0)) {
                cons(tid, xa_air_v_op_arg2(r))
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Fast zero-map probe checking whether any block in `blocks` starts two consecutive diamond shapes
/// `P->(h1,c1)->j1->(h2,c2)->j2` whose join `j1` has at most 3 instructions.
pub fn xa_air_opt_l_fd_has_cand_p(blocks: Val, b: Val, nb: Val, blkidx: Val) -> Val {
    if (b >= nb) {
        None
    } else {
        let br1 = xa_air_opt_l_fd_br(al_vec_ref(blocks, b), b, blkidx);
        if br1.is_none() {
            xa_air_opt_l_fd_has_cand_p(blocks, al_wrap((b + 1)), nb, blkidx)
        } else {
            let j1a = xa_air_opt_l_fd_jump(al_vec_ref(blocks, nth(1, br1)), blkidx);
            let j1b = if j1a.is_none() {
                None
            } else {
                xa_air_opt_l_fd_jump(al_vec_ref(blocks, nth(2, br1)), blkidx)
            };
            if ((!j1b.is_none()) && (head(j1a) == head(j1b))) {
                let bj1 = al_vec_ref(blocks, head(j1a));
                let br2 = if (xa_air_blk_insts(bj1).len() <= 3) {
                    xa_air_opt_l_fd_br(bj1, head(j1a), blkidx)
                } else {
                    None
                };
                if br2.is_none() {
                    xa_air_opt_l_fd_has_cand_p(blocks, al_wrap((b + 1)), nb, blkidx)
                } else {
                    let j2a = xa_air_opt_l_fd_jump(al_vec_ref(blocks, nth(1, br2)), blkidx);
                    let j2b = if j2a.is_none() {
                        None
                    } else {
                        xa_air_opt_l_fd_jump(al_vec_ref(blocks, nth(2, br2)), blkidx)
                    };
                    if ((!j2b.is_none()) && (head(j2a) == head(j2b))) {
                        true
                    } else {
                        xa_air_opt_l_fd_has_cand_p(blocks, al_wrap((b + 1)), nb, blkidx)
                    }
                }
            } else {
                xa_air_opt_l_fd_has_cand_p(blocks, al_wrap((b + 1)), nb, blkidx)
            }
        }
    }
}

/// Tail-recursive counting worklist: `ops` is the operand list being scanned and `rest` the stack of operand lists
/// suspended at a nested blk-ref or sw-arm, keeping the nested walk free of non-tail direct self-recursion.
pub fn xa_air_opt_l_fd_use_ops_wl(ops: Val, rest: Val, want: Val, um: Val) -> Val {
    if ops.is_none() {
        if rest.is_none() {
            um
        } else {
            xa_air_opt_l_fd_use_ops_wl(head(rest), tail(rest), want, um)
        }
    } else {
        let o = head(ops);
        let tg = (if pairp(o) { head(o) } else { None });
        if al_eq(tg, sym("var")) {
            let nm = nth(1, o);
            if ((!want.is_none()) && (!want.contains_key(nm))) {
                xa_air_opt_l_fd_use_ops_wl(tail(ops), rest, want, um)
            } else {
                let c = um.get(nm);
                xa_air_opt_l_fd_use_ops_wl(tail(ops), rest, want, map_put(um, nm, (if c.is_none() { 1 } else { al_wrap((c + 1)) })))
            }
        } else if al_eq(tg, sym("blk-ref")) {
            xa_air_opt_l_fd_use_ops_wl(nth(2, o), cons(tail(ops), rest), want, um)
        } else if (al_eq(tg, sym("sw-arm")) && pairp(nth(2, o)) && al_eq(head(nth(2, o)), sym("blk-ref"))) {
            xa_air_opt_l_fd_use_ops_wl(nth(2, nth(2, o)), cons(tail(ops), rest), want, um)
        } else {
            xa_air_opt_l_fd_use_ops_wl(tail(ops), rest, want, um)
        }
    }
}

/// Increments SSA var use counts in `um` for an operand list (only for vars in `want` when `want` is non-nil).
pub fn xa_air_opt_l_fd_use_ops(ops: Val, want: Val, um: Val) -> Val {
    xa_air_opt_l_fd_use_ops_wl(ops, None, want, um)
}

/// Records canonical unattributed `l.eq`/`l.ne` definitions in `eq-m` across one block's instructions.
pub fn xa_air_opt_l_fd_scan_eq(insts: Val, i: Val, n: Val, eq_m: Val) -> Val {
    if (i >= n) {
        eq_m
    } else {
        let ins = al_vec_ref(insts, i);
        let op0 = xa_air_inst_op(ins);
        let op = (if stringp(op0) { op0 } else { op0.to_string() });
        let dsts = xa_air_inst_dsts(ins);
        let args = xa_air_inst_args(ins);
        let eq1 = if (pairp(dsts) &&
                tail(dsts).is_none() &&
                xa_air_inst_attrs(ins).is_none() &&
                ((op == "l.eq") || (op == "l.ne")) &&
                pairp(args) &&
                pairp(tail(args))) {
            {
                let k = xa_air_opt_gvn_test_key(op, nth(0, args), nth(1, args));
                if k.is_none() {
                    eq_m
                } else {
                    map_put(eq_m, xa_air_v_dst_name(head(dsts)), k)
                }
            }
        } else {
            eq_m
        };
        xa_air_opt_l_fd_scan_eq(insts, al_wrap((i + 1)), n, eq1)
    }
}

/// Adds single-dst names of `insts` to `want` so global use counting ignores unrelated SSA variables.
pub fn xa_air_opt_l_fd_add_want(insts: Val, i: Val, n: Val, want: Val) -> Val {
    if (i >= n) {
        want
    } else {
        let dsts = xa_air_inst_dsts(al_vec_ref(insts, i));
        xa_air_opt_l_fd_add_want(insts, al_wrap((i + 1)), n, if (pairp(dsts) && tail(dsts).is_none()) {
            map_put(want, xa_air_v_dst_name(head(dsts)), true)
        } else {
            want
        })
    }
}

/// Counts incoming terminator edges into each block id.
pub fn xa_air_opt_l_fd_incnt_ops(ops: Val, blkidx: Val, ic: Val) -> Val {
    if ops.is_none() {
        ic
    } else {
        let o = head(ops);
        let tg = (if pairp(o) { head(o) } else { None });
        let bref = (if al_eq(tg, sym("blk-ref")) { o } else { (if (al_eq(tg, sym("sw-arm")) && pairp(nth(2, o)) && al_eq(head(nth(2, o)), sym("blk-ref"))) { nth(2, o) } else { None }) });
        let tid = (if bref.is_none() { None } else { blkidx.get(nth(1, bref)) });
        xa_air_opt_l_fd_incnt_ops(tail(ops), blkidx, if tid.is_none() {
            ic
        } else {
            {
                let c = ic.get(tid);
                map_put(ic, tid, (if c.is_none() { 1 } else { al_wrap((c + 1)) }))
            }
        })
    }
}

/// Pass 1: builds `in-cnt-m` and `eq-def-m` across all blocks without counting unrelated SSA variable uses.
pub fn xa_air_opt_l_fd_analyze1(blocks: Val, b: Val, nb: Val, blkidx: Val, ic: Val, eq_m: Val) -> Val {
    if (b >= nb) {
        cons(ic, eq_m)
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let term = xa_air_blk_term(blk);
        let targs = (if term.is_none() { None } else { xa_air_term_args(term) });
        xa_air_opt_l_fd_analyze1(blocks, al_wrap((b + 1)), nb, blkidx, xa_air_opt_l_fd_incnt_ops(targs, blkidx, ic), xa_air_opt_l_fd_scan_eq(insts, 0, insts.len(), eq_m))
    }
}

/// Collects dst names of candidate diamond joins `j1` whose branch condition matches their predecessor diamond's,
/// returning `(want . any-candidate)` so a 0-instruction `j1` still reports a candidate and fusion stays local.
pub fn xa_air_opt_l_fd_collect_want(blocks: Val, b: Val, nb: Val, blkidx: Val, ic: Val, eq_m: Val, want: Val, cand: Val) -> Val {
    if (b >= nb) {
        cons(want, cand)
    } else {
        let br1 = xa_air_opt_l_fd_br(al_vec_ref(blocks, b), b, blkidx);
        if br1.is_none() {
            xa_air_opt_l_fd_collect_want(blocks, al_wrap((b + 1)), nb, blkidx, ic, eq_m, want, cand)
        } else {
            let h1 = nth(1, br1);
            let c1b = nth(2, br1);
            let j1a = if ((ic.get(h1) == 1) && (ic.get(c1b) == 1)) {
                xa_air_opt_l_fd_jump(al_vec_ref(blocks, h1), blkidx)
            } else {
                None
            };
            let j1b = (if j1a.is_none() { None } else { xa_air_opt_l_fd_jump(al_vec_ref(blocks, c1b), blkidx) });
            if ((!j1b.is_none()) && (head(j1a) == head(j1b)) && (ic.get(head(j1a)) == 2)) {
                let j1 = head(j1a);
                let bj1 = al_vec_ref(blocks, j1);
                let j1i = xa_air_blk_insts(bj1);
                let br2 = (if (j1i.len() <= 3) { xa_air_opt_l_fd_br(bj1, j1, blkidx) } else { None });
                if ((!br2.is_none()) && al_truthy(&(xa_air_opt_l_fd_same_cond_p(nth(0, br1), nth(0, br2), eq_m)))) {
                    xa_air_opt_l_fd_collect_want(blocks, al_wrap((b + 1)), nb, blkidx, ic, eq_m, xa_air_opt_l_fd_add_want(j1i, 0, j1i.len(), want), true)
                } else {
                    xa_air_opt_l_fd_collect_want(blocks, al_wrap((b + 1)), nb, blkidx, ic, eq_m, want, cand)
                }
            } else {
                xa_air_opt_l_fd_collect_want(blocks, al_wrap((b + 1)), nb, blkidx, ic, eq_m, want, cand)
            }
        }
    }
}

/// Counts uses inside one block's instruction range `i..n`, restricted to the tiny `want` set of
/// candidate join-block SSA values so unrelated variables never enter the count map.
pub fn xa_air_opt_l_fd_count_want_insts(insts: Val, i: Val, n: Val, want: Val, um: Val) -> Val {
    if (i >= n) {
        um
    } else {
        xa_air_opt_l_fd_count_want_insts(insts, al_wrap((i + 1)), n, want, xa_air_opt_l_fd_use_ops(xa_air_inst_args(al_vec_ref(insts, i)), want, um))
    }
}

/// Counts uses across all blocks restricted to `want`.
pub fn xa_air_opt_l_fd_count_want(blocks: Val, b: Val, nb: Val, want: Val, um: Val) -> Val {
    if (b >= nb) {
        um
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let u1 = xa_air_opt_l_fd_count_want_insts(insts, 0, insts.len(), want, um);
        let term = xa_air_blk_term(blk);
        xa_air_opt_l_fd_count_want(blocks, al_wrap((b + 1)), nb, want, (if term.is_none() { u1 } else { xa_air_opt_l_fd_use_ops(xa_air_term_args(term), want, u1) }))
    }
}

/// Counts only candidate join definitions used by an arm; unrelated SSA values need no counts.
pub fn xa_air_opt_l_fd_blk_uses(blk: Val, want: Val) -> Val {
    let insts = xa_air_blk_insts(blk);
    let u1 = xa_air_opt_l_fd_count_want_insts(insts, 0, insts.len(), want, HashMap::new());
    let term = xa_air_blk_term(blk);
    if term.is_none() {
        u1
    } else {
        xa_air_opt_l_fd_use_ops(xa_air_term_args(term), want, u1)
    }
}

/// Partitions `j1`'s instructions into `(h-insts . c-insts)` (dropping the redundant `br` condition `c2`),
/// returning nil if any instruction has effects or escapes beyond a single successor arm (`h2` or `c2b`).
pub fn xa_air_opt_l_fd_split_j1(insts: Val, i: Val, n: Val, c2: Val, um: Val, uh2: Val, uc2: Val, h_acc: Val, c_acc: Val) -> Val {
    if (i >= n) {
        cons(reverse(h_acc), reverse(c_acc))
    } else {
        let ins = al_vec_ref(insts, i);
        let dsts = xa_air_inst_dsts(ins);
        let op0 = xa_air_inst_op(ins);
        let op = (if stringp(op0) { op0 } else { op0.to_string() });
        let d0 = (if (pairp(dsts) && tail(dsts).is_none()) { xa_air_v_dst_name(head(dsts)) } else { None });
        if d0.is_none() {
            None
        } else if ((d0 == c2) && (um.get(d0) == 1)) {
            xa_air_opt_l_fd_split_j1(insts, al_wrap((i + 1)), n, c2, um, uh2, uc2, h_acc, c_acc)
        } else if (!(xa_air_inst_attrs(ins).is_none() && al_truthy(&(xa_air_opt_dce_pure_fast_p(op))))) {
            None
        } else {
            let tot = um.get(d0);
            let nh = uh2.get(d0);
            let nc = uc2.get(d0);
            if ((!nc.is_none()) && nh.is_none() && (tot == nc)) {
                xa_air_opt_l_fd_split_j1(insts, al_wrap((i + 1)), n, c2, um, uh2, uc2, h_acc, cons(ins, c_acc))
            } else if ((!nh.is_none()) && nc.is_none() && (tot == nh)) {
                xa_air_opt_l_fd_split_j1(insts, al_wrap((i + 1)), n, c2, um, uh2, uc2, cons(ins, h_acc), c_acc)
            } else {
                None
            }
        }
    }
}

/// Builds substitution map `param-name -> arg-op` from block parameters and edge arguments.
pub fn xa_air_opt_l_fd_subst_map(params: Val, args: Val, sm: Val) -> Val {
    if (params.is_none() || args.is_none()) {
        sm
    } else {
        xa_air_opt_l_fd_subst_map(tail(params), tail(args), map_put(sm, xa_air_v_param_name(head(params)), head(args)))
    }
}

/// Appends vector `v` of instructions onto reverse accumulator `acc` (optionally substituting with `sm`).
pub fn xa_air_opt_l_fd_append_vec(v: Val, i: Val, n: Val, sm: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let ins = al_vec_ref(v, i);
        xa_air_opt_l_fd_append_vec(v, al_wrap((i + 1)), n, sm, cons((if sm.is_none() { ins } else { xa_air_opt_subst_inst(ins, sm) }), acc))
    }
}

/// Appends list `ls` of instructions onto reverse accumulator `acc` (optionally substituting with `sm`).
pub fn xa_air_opt_l_fd_append_list(ls: Val, sm: Val, acc: Val) -> Val {
    if ls.is_none() {
        acc
    } else {
        let ins = head(ls);
        xa_air_opt_l_fd_append_list(tail(ls), sm, cons((if sm.is_none() { ins } else { xa_air_opt_subst_inst(ins, sm) }), acc))
    }
}

/// Substitutes an operand list with `sm` (or returns `args` unchanged when `sm` is nil).
pub fn xa_air_opt_l_fd_subst_ops(args: Val, sm: Val, acc: Val) -> Val {
    if sm.is_none() {
        args
    } else if args.is_none() {
        reverse(acc)
    } else {
        xa_air_opt_l_fd_subst_ops(tail(args), sm, cons(xa_air_opt_subst_op(head(args), sm), acc))
    }
}

/// True when two branch condition vars `c1` and `c2` are provably identical (`eq` or same pure `l.eq`/`l.ne` key).
pub fn xa_air_opt_l_fd_same_cond_p(c1: Val, c2: Val, eq_m: Val) -> Val {
    if (c1 == c2) {
        true
    } else {
        {
            let k1 = eq_m.get(c1);
            ((!k1.is_none()) && (k1 == eq_m.get(c2)))
        }
    }
}

/// True when a block has no handler or loop-header attribute.
pub fn xa_air_opt_l_fd_plain_blk_p(blk: Val) -> Val {
    let a = xa_air_blk_attrs(blk);
    (
        (!(al_truthy(&(xa_air_opt_tags_has_p(a, "handler"))))) &&
        (!(al_truthy(&(xa_air_opt_tags_has_p(a, "loop-header")))))
    )
}

/// Looks up current version of block `id` in `blks-m` fallback `blocks`.
pub fn xa_air_opt_l_fd_get_blk(id: Val, blocks: Val, blks_m: Val) -> Val {
    let b = blks_m.get(id);
    if b.is_none() {
        al_vec_ref(blocks, id)
    } else {
        b
    }
}

/// True when every edge argument in `args` is a `'var` operand (preserving var-only ops and `h.refine` dominance).
pub fn xa_air_opt_l_fd_all_vars_p(args: Val) -> Val {
    if args.is_none() {
        true
    } else if al_eq(xa_air_v_op_tag(head(args)), sym("var")) {
        xa_air_opt_l_fd_all_vars_p(tail(args))
    } else {
        None
    }
}

/// Rejects a join parameter whose value cannot be carried across the second diamond's arms once fused:
/// a `ptr` param would be re-read after an intervening safepoint (Rule P1) and any non-droppable fact
/// (`unique`, `young`, arena/immutable ownership) stops holding once the incoming value outlives the join.
pub fn xa_air_opt_l_fd_param_fusable_p(p: Val) -> Val {
    (
        (!(al_truthy(&(xa_air_v_type_is_p(xa_air_v_param_type(p), "ptr"))))) &&
        (!al_truthy(&(xa_air_opt_l_sc_protected_fact_p(xa_air_v_param_facts(p)))))
    )
}

/// Gates a join's whole parameter list for fusion, symmetric with `xa-air-opt-l-sc-params-loop`'s rejections.
pub fn xa_air_opt_l_fd_params_fusable_p(ps: Val) -> Val {
    if ps.is_none() {
        true
    } else if al_truthy(&(xa_air_opt_l_fd_param_fusable_p(head(ps)))) {
        xa_air_opt_l_fd_params_fusable_p(tail(ps))
    } else {
        None
    }
}

/// True when an instruction ends the lifetime of a value a fused arm would carry past it: `h.arena.exit`
/// kills every val of the closing arena region and a consuming reuse op invalidates its unique operand.
pub fn xa_air_opt_l_fd_kills_carried_p(ins: Val) -> Val {
    let op0 = xa_air_inst_op(ins);
    let opstr = (if stringp(op0) { op0 } else { op0.to_string() });
    if (opstr == "h.arena.exit") {
        true
    } else {
        if (!((xa_air_v_op_flags(xa_air_op_info(opstr)) & 64) == 0)) {
            true
        } else {
            xa_air_v_is_consuming_p(ins)
        }
    }
}

/// Scans `insts[i..n)` for any instruction that would kill a join-parameter value carried into the fused terminator.
pub fn xa_air_opt_l_fd_kills_carried_insts_p(insts: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        None
    } else if al_truthy(&(xa_air_opt_l_fd_kills_carried_p(al_vec_ref(insts, i)))) {
        true
    } else {
        xa_air_opt_l_fd_kills_carried_insts_p(insts, al_wrap((i + 1)), n)
    }
}

/// True when either second-diamond arm kills a value that the join parameters would carry to the new terminator.
pub fn xa_air_opt_l_fd_arms_kill_p(h2i: Val, c2i: Val) -> Val {
    al_or(
        xa_air_opt_l_fd_kills_carried_insts_p(h2i, 0, h2i.len()),
        || xa_air_opt_l_fd_kills_carried_insts_p(c2i, 0, c2i.len())
    )
}

/// Attempts to fuse consecutive same-condition diamonds starting at header `p` (`c1`, `h1`, `c1b` -> `j1` -> ...).
/// Returns `(list blks-m dead-m fused-p)`.
pub fn xa_air_opt_l_fd_fuse_from(p: Val, c1: Val, h1: Val, c1b: Val, blocks: Val, blkidx: Val, ic: Val, um: Val, eq_m: Val, blks_m: Val, dead_m: Val, fused: Val) -> Val {
    let bh1 = xa_air_opt_l_fd_get_blk(h1, blocks, blks_m);
    let bc1 = xa_air_opt_l_fd_get_blk(c1b, blocks, blks_m);
    let j1a = xa_air_opt_l_fd_jump(bh1, blkidx);
    let j1b = (if j1a.is_none() { None } else { xa_air_opt_l_fd_jump(bc1, blkidx) });
    if (j1b.is_none() || (!(head(j1a) == head(j1b)))) {
        vec![blks_m, dead_m, fused]
    } else {
        let j1 = head(j1a);
        let bj1 = xa_air_opt_l_fd_get_blk(j1, blocks, blks_m);
        let j1i = xa_air_blk_insts(bj1);
        let br2 = if ((j1 == p) ||
                (j1 == h1) ||
                (j1 == c1b) ||
                dead_m.contains_key(j1) ||
                (j1i.len() > 3) ||
                (!(ic.get(j1) == 2)) ||
                (!al_truthy(&(xa_air_opt_l_fd_plain_blk_p(bj1))))) {
            None
        } else {
            xa_air_opt_l_fd_br(bj1, j1, blkidx)
        };
        if (br2.is_none() || (!(al_truthy(&(xa_air_opt_l_fd_same_cond_p(c1, nth(0, br2), eq_m)))))) {
            vec![blks_m, dead_m, fused]
        } else {
            let c2 = nth(0, br2);
            let h2 = nth(1, br2);
            let c2b = nth(2, br2);
            let bh2 = xa_air_opt_l_fd_get_blk(h2, blocks, blks_m);
            let bc2 = xa_air_opt_l_fd_get_blk(c2b, blocks, blks_m);
            let j2a = if (dead_m.contains_key(h2) ||
                    dead_m.contains_key(c2b) ||
                    blks_m.contains_key(h2) ||
                    blks_m.contains_key(c2b) ||
                    (h2 == p) ||
                    (h2 == h1) ||
                    (h2 == c1b) ||
                    (c2b == p) ||
                    (c2b == h1) ||
                    (c2b == c1b) ||
                    (!(ic.get(h2) == 1)) ||
                    (!(ic.get(c2b) == 1)) ||
                    pairp(xa_air_blk_params(bh2)) ||
                    pairp(xa_air_blk_params(bc2)) ||
                    (!al_truthy(&(xa_air_opt_l_fd_plain_blk_p(bh2)))) ||
                    (!al_truthy(&(xa_air_opt_l_fd_plain_blk_p(bc2))))) {
                None
            } else {
                xa_air_opt_l_fd_jump(bh2, blkidx)
            };
            let j2b = (if j2a.is_none() { None } else { xa_air_opt_l_fd_jump(bc2, blkidx) });
            if (j2b.is_none() || (!(head(j2a) == head(j2b)))) {
                vec![blks_m, dead_m, fused]
            } else {
                let j2 = head(j2a);
                let bj2 = xa_air_opt_l_fd_get_blk(j2, blocks, blks_m);
                let j1p = xa_air_blk_params(bj1);
                let j2p = xa_air_blk_params(bj2);
                if (dead_m.contains_key(j2) ||
                    blks_m.contains_key(j2) ||
                    (j2 == p) ||
                    (j2 == h1) ||
                    (j2 == c1b) ||
                    (j2 == j1) ||
                    (j2 == h2) ||
                    (j2 == c2b) ||
                    (!(ic.get(j2) == 2)) ||
                    (!al_truthy(&(xa_air_opt_l_fd_plain_blk_p(bj2)))) ||
                    (!(xa_list_len(j1p) == xa_list_len(tail(j1a)))) ||
                    (!(xa_list_len(j1p) == xa_list_len(tail(j1b)))) ||
                    (!(xa_list_len(j2p) == xa_list_len(tail(j2a)))) ||
                    (!(xa_list_len(j2p) == xa_list_len(tail(j2b)))) ||
                    al_truthy(&(xa_air_opt_l_sc_starts_pinned_p(xa_air_blk_insts(bh2)))) ||
                    al_truthy(&(xa_air_opt_l_sc_starts_pinned_p(xa_air_blk_insts(bc2)))) ||
                    (pairp(j1p) &&
                        ((!al_truthy(&(xa_air_opt_l_fd_params_fusable_p(j1p)))) ||
                            al_truthy(&(xa_air_opt_l_fd_arms_kill_p(xa_air_blk_insts(bh2), xa_air_blk_insts(bc2)))) ||
                            (!(al_truthy(&(xa_air_opt_l_fd_all_vars_p(tail(j1a)))) &&
                                al_truthy(&(xa_air_opt_l_fd_all_vars_p(tail(j1b))))))))) {
                    vec![blks_m, dead_m, fused]
                } else {
                    let ni = j1i.len();
                    let sp = if (ni == 0) {
                        cons(None, None)
                    } else {
                        xa_air_opt_l_fd_split_j1(j1i, 0, ni, c2, um, xa_air_opt_l_fd_blk_uses(bh2, um), xa_air_opt_l_fd_blk_uses(bc2, um), None, None)
                    };
                    if sp.is_none() {
                        vec![blks_m, dead_m, fused]
                    } else {
                        let sm_h = (if j1p.is_none() { None } else { xa_air_opt_l_fd_subst_map(j1p, tail(j1a), HashMap::new()) });
                        let sm_c = (if j1p.is_none() { None } else { xa_air_opt_l_fd_subst_map(j1p, tail(j1b), HashMap::new()) });
                        let h1i = xa_air_blk_insts(bh1);
                        let h2i = xa_air_blk_insts(bh2);
                        let c1i = xa_air_blk_insts(bc1);
                        let c2i = xa_air_blk_insts(bc2);
                        let nh1i = xa_air_list_to_vec(reverse(xa_air_opt_l_fd_append_vec(h2i, 0, h2i.len(), sm_h, xa_air_opt_l_fd_append_list(head(sp), sm_h, xa_air_opt_l_fd_append_vec(h1i, 0, h1i.len(), None, None)))));
                        let nc1i = xa_air_list_to_vec(reverse(xa_air_opt_l_fd_append_vec(c2i, 0, c2i.len(), sm_c, xa_air_opt_l_fd_append_list(tail(sp), sm_c, xa_air_opt_l_fd_append_vec(c1i, 0, c1i.len(), None, None)))));
                        let j2name = xa_air_blk_name(bj2);
                        let nh1args = xa_append_fast(tail(j1a), xa_air_opt_l_fd_subst_ops(tail(j2a), sm_h, None));
                        let nc1args = xa_append_fast(tail(j1b), xa_air_opt_l_fd_subst_ops(tail(j2b), sm_c, None));
                        let nh1 = xa_air_mk_blk(
                            xa_air_blk_id(bh1),
                            xa_air_blk_name(bh1),
                            None,
                            nh1i,
                            xa_air_mk_term(
                                "jump",
                                vec![vec![sym("blk-ref"), j2name, nh1args]],
                                xa_air_term_src(xa_air_blk_term(bh1)),
                                None
                            ),
                            xa_air_blk_attrs(bh1)
                        );
                        let nc1 = xa_air_mk_blk(
                            xa_air_blk_id(bc1),
                            xa_air_blk_name(bc1),
                            None,
                            nc1i,
                            xa_air_mk_term(
                                "jump",
                                vec![vec![sym("blk-ref"), j2name, nc1args]],
                                xa_air_term_src(xa_air_blk_term(bc1)),
                                None
                            ),
                            xa_air_blk_attrs(bc1)
                        );
                        let nj2 = xa_air_mk_blk(
                            xa_air_blk_id(bj2),
                            j2name,
                            xa_append_fast(j1p, j2p),
                            xa_air_blk_insts(bj2),
                            xa_air_blk_term(bj2),
                            xa_air_blk_attrs(bj2)
                        );
                        let bm1 = map_put(map_put(map_put(blks_m, h1, nh1), c1b, nc1), j2, nj2);
                        let dm1 = map_put(map_put(map_put(dead_m, j1, true), h2, true), c2b, true);
                        xa_air_opt_l_fd_fuse_from(p, c1, h1, c1b, blocks, blkidx, ic, um, eq_m, bm1, dm1, true)
                    }
                }
            }
        }
    }
}

/// Drives consecutive same-condition diamond fusion across all blocks `b..nb`.
pub fn xa_air_opt_l_fd_loop(blocks: Val, b: Val, nb: Val, blkidx: Val, ic: Val, um: Val, eq_m: Val, blks_m: Val, dead_m: Val, chg: Val) -> Val {
    if (b >= nb) {
        cons(blks_m, chg)
    } else if dead_m.contains_key(b) {
        xa_air_opt_l_fd_loop(blocks, al_wrap((b + 1)), nb, blkidx, ic, um, eq_m, blks_m, dead_m, chg)
    } else {
        let blk = xa_air_opt_l_fd_get_blk(b, blocks, blks_m);
        let br = xa_air_opt_l_fd_br(blk, b, blkidx);
        if br.is_none() {
            xa_air_opt_l_fd_loop(blocks, al_wrap((b + 1)), nb, blkidx, ic, um, eq_m, blks_m, dead_m, chg)
        } else {
            let h1 = nth(1, br);
            let c1b = nth(2, br);
            let bh1 = xa_air_opt_l_fd_get_blk(h1, blocks, blks_m);
            let bc1 = xa_air_opt_l_fd_get_blk(c1b, blocks, blks_m);
            if (dead_m.contains_key(h1) ||
                dead_m.contains_key(c1b) ||
                (!(ic.get(h1) == 1)) ||
                (!(ic.get(c1b) == 1)) ||
                pairp(xa_air_blk_params(bh1)) ||
                pairp(xa_air_blk_params(bc1)) ||
                (!al_truthy(&(xa_air_opt_l_fd_plain_blk_p(bh1)))) ||
                (!al_truthy(&(xa_air_opt_l_fd_plain_blk_p(bc1))))) {
                xa_air_opt_l_fd_loop(blocks, al_wrap((b + 1)), nb, blkidx, ic, um, eq_m, blks_m, dead_m, chg)
            } else {
                let fr = xa_air_opt_l_fd_fuse_from(b, nth(0, br), h1, c1b, blocks, blkidx, ic, um, eq_m, blks_m, dead_m, None);
                xa_air_opt_l_fd_loop(blocks, al_wrap((b + 1)), nb, blkidx, ic, um, eq_m, nth(0, fr), nth(1, fr), (if al_truthy(&(chg)) { chg } else { nth(2, fr) }))
            }
        }
    }
}

/// Rebuilds the block vector applying fused diamond updates from `blks-m`.
pub fn xa_air_opt_l_fd_rebuild(blocks: Val, b: Val, nb: Val, blks_m: Val, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let u = blks_m.get(b);
        xa_air_opt_l_fd_rebuild(blocks, al_wrap((b + 1)), nb, blks_m, cons((if u.is_none() { al_vec_ref(blocks, b) } else { u }), acc))
    }
}

/// Fuses consecutive same-condition AIR-L diamonds (such as repeated `vec-ref` mutable-vs-immutable kind checks)
/// into a single branch with straight-line hot loads and a unified cold fallback; zero-map fast exit when absent.
pub fn xa_air_opt_l_fuse_diamonds_core(blocks: Val, blkidx: Val, has_hnd: Val, has_hcase: Val) -> Val {
    let nb = blocks.len();
    if (al_truthy(&(has_hnd)) ||
        al_truthy(&(has_hcase)) ||
        (nb < 7) ||
        (!(al_truthy(&(xa_air_opt_l_fd_has_cand_p(blocks, 0, nb, blkidx)))))) {
        cons(blocks, None)
    } else {
        let an = xa_air_opt_l_fd_analyze1(blocks, 0, nb, blkidx, HashMap::new(), HashMap::new());
        let ic = head(an);
        let eq_m = tail(an);
        let wr = xa_air_opt_l_fd_collect_want(blocks, 0, nb, blkidx, ic, eq_m, HashMap::new(), None);
        let want = head(wr);
        if tail(wr).is_none() {
            cons(blocks, None)
        } else {
            let um = if (want.len() == 0) {
                HashMap::new()
            } else {
                xa_air_opt_l_fd_count_want(blocks, 0, nb, want, HashMap::new())
            };
            let lr = xa_air_opt_l_fd_loop(blocks, 0, nb, blkidx, ic, um, eq_m, HashMap::new(), HashMap::new(), None);
            if tail(lr).is_none() {
                cons(blocks, None)
            } else {
                cons(xa_air_opt_l_fd_rebuild(blocks, 0, nb, head(lr), None), true)
            }
        }
    }
}

/// Kind-Contradicted Guard Folding
/// Defining instruction of SSA value `vname` from its valtbl block/index, or nil for params and unknown names.
pub fn xa_air_opt_l_kgf_def(vname: Val, valtbl: Val, blocks: Val) -> Val {
    let ve = xa_air_v_val_entry(vname, valtbl);
    if ve.is_none() {
        None
    } else {
        let db = nth(3, ve);
        let di = nth(4, ve);
        if (numberp(db) && numberp(di) && (db >= 0) && (di >= 0) && (db < blocks.len())) {
            let insts = xa_air_blk_insts(al_vec_ref(blocks, db));
            if (di < xa_air_v_ninsts(insts)) {
                xa_air_v_inst_at(insts, di)
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Mnemonic string of an instruction whose op may be a string or a symbol ("" for nil).
pub fn xa_air_opt_l_kgf_op(ins: Val) -> Val {
    if ins.is_none() {
        ""
    } else {
        let op = xa_air_inst_op(ins);
        if stringp(op) {
            op
        } else {
            op.to_string()
        }
    }
}

/// `(var-name . imm)` for a two-operand list holding one SSA var and one `imm-i` in either order, else nil.
pub fn xa_air_opt_l_kgf_var_imm(args: Val) -> Val {
    if (pairp(args) && pairp(tail(args)) && tail(tail(args)).is_none()) {
        let a = head(args);
        let b = nth(1, args);
        if (al_eq(xa_air_v_op_tag(a), sym("var")) && al_eq(xa_air_v_op_tag(b), sym("imm-i"))) {
            cons(xa_air_v_op_arg1(a), xa_air_v_op_arg1(b))
        } else if (al_eq(xa_air_v_op_tag(b), sym("var")) && al_eq(xa_air_v_op_tag(a), sym("imm-i"))) {
            cons(xa_air_v_op_arg1(b), xa_air_v_op_arg1(a))
        } else {
            None
        }
    } else {
        None
    }
}

/// Base SSA name of a raw tag-5 header read `(l.load (type i64) x (i -5))`, or nil for any other load.
pub fn xa_air_opt_l_kgf_hdr_base(args: Val) -> Val {
    if (pairp(args) &&
        pairp(tail(args)) &&
        pairp(tail(tail(args))) &&
        tail(tail(tail(args))).is_none() &&
        al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")) &&
        (xa_air_v_op_arg1(head(args)).to_string() == "i64") &&
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) &&
        al_eq(xa_air_v_op_tag(nth(2, args)), sym("imm-i")) &&
        (xa_air_v_op_arg1(nth(2, args)) == -5)) {
        xa_air_v_op_arg1(nth(1, args))
    } else {
        None
    }
}

/// True when integer `x` is one of the subtag codes in `xs`.
pub fn xa_air_opt_l_kgf_memq(x: Val, xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if (x == head(xs)) {
        true
    } else {
        xa_air_opt_l_kgf_memq(x, tail(xs))
    }
}

/// True when every value admitted by kind spec `spec` (xa-air-h2l-kind-spec, the representation test `h.is`/`h.check`
/// lower to) fails a guard comparing the masked low tag (`mask` 7) or header subtag (`mask` 248) with `want`. A family
/// kind admits each of its members: "vec" and "struct" cover subtags 104, 120 and 152 (raw structs pass `vec` checks
/// and keep their raw subtag through `vec-set`), so a raw-struct predicate on a `vec` value never folds.
pub fn xa_air_opt_l_kgf_contra_p(spec: Val, mask: Val, want: Val) -> Val {
    if (!pairp(spec)) {
        None
    } else if (mask == 7) {
        if al_eq(head(spec), sym("tag")) {
            (!(tail(spec) == want))
        } else if al_eq(head(spec), sym("subtags")) {
            (!(want == 5))
        } else if al_eq(head(spec), sym("word")) {
            (!((tail(spec) & 7) == want))
        } else {
            None
        }
    } else {
        (
            al_eq(head(spec), sym("subtags")) &&
            (!(al_truthy(&(xa_air_opt_l_kgf_memq(want, tail(spec))))))
        )
    }
}

/// Static value of branch condition `cname` when it is an H-to-L fast-path guard that the tested value's `kind`
/// fact (the verifier's h.refine chain lookup) contradicts: `(l.eq (l.and (l.val.bits x) 7) tag)` or
/// `(l.eq (l.and (l.load i64 x -5) 248) subtag)` gives 'false (`l.ne` gives 'true); nil otherwise.
pub fn xa_air_opt_l_kgf_cond(cname: Val, valtbl: Val, blocks: Val) -> Val {
    let ci = xa_air_opt_l_kgf_def(cname, valtbl, blocks);
    let cop = xa_air_opt_l_kgf_op(ci);
    let is_eq = (cop == "l.eq");
    if (!(al_truthy(&(is_eq)) || (cop == "l.ne"))) {
        None
    } else {
        let vk = xa_air_opt_l_kgf_var_imm(xa_air_inst_args(ci));
        if vk.is_none() {
            None
        } else {
            let mi = xa_air_opt_l_kgf_def(head(vk), valtbl, blocks);
            let mk = if (xa_air_opt_l_kgf_op(mi) == "l.and") {
                xa_air_opt_l_kgf_var_imm(xa_air_inst_args(mi))
            } else {
                None
            };
            let mask = (if mk.is_none() { None } else { tail(mk) });
            let si = if ((mask == 7) || (mask == 248)) {
                xa_air_opt_l_kgf_def(head(mk), valtbl, blocks)
            } else {
                None
            };
            let sop = xa_air_opt_l_kgf_op(si);
            let sargs = (if si.is_none() { None } else { xa_air_inst_args(si) });
            let x = (if ((mask == 7) &&
                (sop == "l.val.bits") &&
                pairp(sargs) &&
                tail(sargs).is_none() &&
                al_eq(xa_air_v_op_tag(head(sargs)), sym("var"))) { xa_air_v_op_arg1(head(sargs)) } else { (if ((mask == 248) && (sop == "l.load")) { xa_air_opt_l_kgf_hdr_base(sargs) } else { None }) });
            let kf = if x.is_none() {
                None
            } else {
                xa_air_v_chain_get_fact_loop(x, "kind", valtbl, blocks, HashMap::new(), 0)
            };
            let spec = (if (kf.is_none() || (!stringp(tail(kf)))) { None } else { xa_air_h2l_kind_spec(tail(kf)) });
            let contra = xa_air_opt_l_kgf_contra_p(spec, mask, tail(vk));
            if (!al_truthy(&(contra))) {
                None
            } else if al_truthy(&(is_eq)) {
                sym("false")
            } else {
                sym("true")
            }
        }
    }
}

/// Collects `(block-index . folded-term)` for every `br` on a kind-contradicted guard (nil when none folds).
pub fn xa_air_opt_l_kgf_scan(blocks: Val, b: Val, nb: Val, valtbl: Val, acc: Val) -> Val {
    if (b >= nb) {
        acc
    } else {
        let term = xa_air_blk_term(al_vec_ref(blocks, b));
        let args = if ((!term.is_none()) && (xa_air_term_op(term).to_string() == "br")) {
            xa_air_term_args(term)
        } else {
            None
        };
        let c_op = (if pairp(args) { head(args) } else { None });
        let cv = if al_eq(xa_air_v_op_tag(c_op), sym("var")) {
            xa_air_opt_l_kgf_cond(xa_air_v_op_arg1(c_op), valtbl, blocks)
        } else {
            None
        };
        xa_air_opt_l_kgf_scan(blocks, al_wrap((b + 1)), nb, valtbl, if cv.is_none() {
            acc
        } else {
            cons(cons(b, xa_air_opt_cfold_term(term, map_put(HashMap::new(), xa_air_v_op_arg1(c_op), cv))), acc)
        })
    }
}

/// Copies the block vector, replacing the terminator of each block listed in `fm` (a block-index -> term map).
pub fn xa_air_opt_l_kgf_rebuild(blocks: Val, b: Val, nb: Val, fm: Val, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let blk = al_vec_ref(blocks, b);
        let nt = fm.get(b);
        xa_air_opt_l_kgf_rebuild(blocks, al_wrap((b + 1)), nb, fm, cons(
            if nt.is_none() {
                blk
            } else {
                xa_air_mk_blk(
                    xa_air_blk_id(blk),
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    xa_air_blk_insts(blk),
                    nt,
                    xa_air_blk_attrs(blk)
                )
            },
            acc
        ))
    }
}

/// Converts a `(block-index . term)` list into a block-index -> term map.
pub fn xa_air_opt_l_kgf_pairs_map(fl: Val, m: Val) -> Val {
    if fl.is_none() {
        m
    } else {
        xa_air_opt_l_kgf_pairs_map(tail(fl), map_put(m, head(head(fl)), tail(head(fl))))
    }
}

/// Folds fast-path guards whose tested tag or header subtag contradicts the operand's kind fact into jumps to the
/// generic path, so statically dead inline fast paths (fixed-offset loads past the known kind's bounds, e.g. `at`
/// on a map or a symbol-key `get` with an f64 key) are pruned before the AIR verifier sees them. Only contradicted
/// guards fold, never a passing one, so every surviving path keeps its dynamic checks. A folding function is cleaned
/// (xa-air-opt-l-cfg-dce) at once, so a guard block left with only its dead test empties into a pass-through the main
/// pipeline threads away; a surviving empty block would reach the backend as an orphan label after its branch
/// threading, which the ACR post-RA CFG check must treat as a possible landing-pad root.
pub fn xa_air_opt_l_kind_guard_fold(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    if (nb <= 1) {
        fn_
    } else {
        let fl = xa_air_opt_l_kgf_scan(blocks, 0, nb, xa_air_fn_valtbl(fn_), None);
        if fl.is_none() {
            fn_
        } else {
            xa_air_opt_l_cfg_dce(
                xa_air_opt_rebuild_fn(
                    fn_,
                    xa_air_opt_l_kgf_rebuild(blocks, 0, nb, xa_air_opt_l_kgf_pairs_map(fl, HashMap::new()), None)
                )
            )
        }
    }
}

/// Public AIR-L Entry Points
/// Main AIR-L pipeline: kind-contradicted guard folding, strength reduction, jump threading, sandbox/pos constant
/// folding, CFG/param simplification, availability GVN, consecutive same-condition diamond fusion, post-GVN CFG
/// merge when edges changed, pruning, DCE, and alloc coalescing, then on `-O2` (`loop-opt`) functions cold-path f64
/// box sinking (xa-air-opt-licm-sink-fn), branchless f64 min/max fusion (xa-air-opt-l-fminmax-fn), natural-loop
/// invariant code motion (xa-air-opt-licm-fn), on `loop-opt` functions the counted-loop pass (xa-air-opt-loop-fn) and
/// straight-line bounds-check window coalescing (xa-air-opt-bw-fn), writable-flag threading between chained in-place
/// FBIP updates (xa-air-opt-pwf-fn) and back-edge identity trampoline collapse (xa-air-opt-lv-id-tramp-fn, final CFG);
/// W13-C first drops stale peer facts (xa-air-wproof-peer-drop) and last revalidates (or demotes) `wproof` sites.
pub fn xa_air_opt_l_fn_pre(fn0: Val) -> Val {
    let wasm_p = xa_air_v_has_attr_p(xa_air_fn_attrs(fn0), "tgt-wasm");
    let f0 = xa_air_opt_l_alg_fold_fn(xa_air_opt_l_ifconv_fn(xa_air_opt_l_fminmax_fn(xa_air_opt_l_str_bypass_fn(xa_air_opt_l_unswitch_fn(xa_air_opt_licm_sink_fn(xa_air_opt_l_bswap_fn(xa_air_opt_l_fn_core(xa_air_wproof_peer_drop(fn0)))))))));
    let f1 = xa_air_opt_licm_fn(xa_air_opt_licm_vsum_fn(f0));
    let caps1 = xa_air_fn_caps(f1);
    let f2 = if ((!(al_eq(f1, f0))) &&
            numberp(caps1) &&
            (!((caps1 & 512) == 0)) &&
            (!(xa_air_fn_blocks(f1).len() == xa_air_fn_blocks(f0).len()))) {
        xa_air_opt_l_fn_core(f1)
    } else {
        f1
    };
    let f3 = if al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(f2), "opt-size"))) {
        xa_air_opt_l_o2_pre(f2)
    } else {
        xa_air_opt_bw_fn(xa_air_opt_loop_fn(xa_air_opt_l_o2_pre(xa_air_opt_l_unroll_scan_fn(f2))))
    };
    xa_air_opt_l_o2_post_pre(
        if al_truthy(&(wasm_p)) {
            f3
        } else {
            xa_air_opt_l_cse_imm64_fn(xa_air_opt_l_hoist_imm64_fn(f3))
        }
    )
}

pub fn xa_air_opt_l_fn(fn0: Val) -> Val {
    xa_air_opt_l_fn_post(xa_air_opt_l_fn_pre(fn0))
}

/// The AIR-L cleanup pipeline of xa-air-opt-l-fn without loop-invariant code motion; exact f64 constant folding and
/// strength reduction (xa-air-opt-kb-f64-fn) and the known-bits pass (xa-air-opt-kb-fn) run first, so strength
/// reduction folds the branches they decide.
pub fn xa_air_opt_l_fn_core(fn0: Val) -> Val {
    let fn_ = xa_word_l_cse_addc_fn(xa_air_opt_l_dom_prop_fn(xa_air_opt_kd_fn(xa_air_opt_kb_fn(xa_air_opt_kb_f64_fn(xa_air_opt_l_kind_guard_fold(xa_dws_airl_unbox_locals(fn0)))))));
    let blocks0 = xa_air_fn_blocks(fn_);
    let valtbl0 = xa_air_fn_valtbl(fn_);
    let blkidx0 = xa_air_fn_blkidx(fn_);
    let nb = blocks0.len();
    let has_hnd = (if (nb <= 1) { None } else { xa_air_opt_has_handler_p(blocks0, 0, nb) });
    let sr = xa_air_opt_l_sr_with_rpo_opt(blocks0, valtbl0, blkidx0, has_hnd);
    let sr_blks = nth(0, sr);
    let sr_chg = nth(1, sr);
    let sr_rr = nth(2, sr);
    let has_hcase = nth(3, sr);
    let tr = if (nb <= 1) {
        cons(sr_blks, None)
    } else {
        xa_air_opt_l_jump_thread_core_opt(sr_blks, has_hcase)
    };
    let rr0 = (if (al_truthy(&(tail(tr))) || al_truthy(&(has_hcase))) { None } else { sr_rr });
    let sp = if (nb <= 1) {
        cons(head(tr), None)
    } else {
        xa_air_opt_l_sb_pos_core(head(tr), blkidx0, rr0, has_hnd, has_hcase)
    };
    let sp_blks = head(sp);
    let sp_nb = sp_blks.len();
    let sp_grown = (!(sp_nb == nb));
    let blkidx1 = if al_truthy(&(sp_grown)) {
        xa_air_opt_l_build_blkidx(sp_blks, 0, sp_nb, HashMap::new())
    } else {
        blkidx0
    };
    let valtbl1 = if al_truthy(&(sp_grown)) {
        {
            let vr1 = xa_air_opt_rebuild_vt_loop(sp_blks, 0, sp_nb, HashMap::new(), None, 0);
            if vr1.is_none() {
                valtbl0
            } else {
                nth(0, vr1)
            }
        }
    } else {
        valtbl0
    };
    let sp2 = if al_truthy(&(tail(sp))) {
        xa_air_opt_l_sb_pos_core(sp_blks, blkidx1, None, has_hnd, has_hcase)
    } else {
        cons(sp_blks, None)
    };
    let sp_blks2a = head(sp2);
    let sp2a_nb = sp_blks2a.len();
    let sp2_grown = (!(sp2a_nb == sp_nb));
    let blkidx2a = if al_truthy(&(sp2_grown)) {
        xa_air_opt_l_build_blkidx(sp_blks2a, 0, sp2a_nb, HashMap::new())
    } else {
        blkidx1
    };
    let sp3 = if al_truthy(&(sp2_grown)) {
        xa_air_opt_l_sb_pos_core(sp_blks2a, blkidx2a, None, has_hnd, has_hcase)
    } else {
        cons(sp_blks2a, None)
    };
    let sp_blks2 = head(sp3);
    let sp2_nb = sp_blks2.len();
    let sp3_grown = (!(sp2_nb == sp2a_nb));
    let blkidx2 = if al_truthy(&(sp3_grown)) {
        xa_air_opt_l_build_blkidx(sp_blks2, 0, sp2_nb, HashMap::new())
    } else {
        blkidx2a
    };
    let valtbl2 = if (al_truthy(&(sp2_grown)) || al_truthy(&(sp3_grown))) {
        {
            let vr2 = xa_air_opt_rebuild_vt_loop(sp_blks2, 0, sp2_nb, HashMap::new(), None, 0);
            if vr2.is_none() {
                valtbl1
            } else {
                nth(0, vr2)
            }
        }
    } else {
        valtbl1
    };
    let tr0 = if (al_truthy(&(tail(sp))) || al_truthy(&(tail(sp2))) || al_truthy(&(tail(sp3)))) {
        xa_air_opt_l_jump_thread_core_opt(sp_blks2, has_hcase)
    } else {
        cons(sp_blks2, None)
    };
    let rr1 = if (al_truthy(&(tail(sp))) || al_truthy(&(tail(sp2))) || al_truthy(&(tail(sp3)))) {
        None
    } else {
        rr0
    };
    let sc0 = if (sp2_nb <= 1) {
        vec![
            head(tr0),
            blkidx2,
            None,
            (if (sp2_nb == 1) { cons(vec![0], map_put(HashMap::new(), 0, 0)) } else { None })
        ]
    } else {
        xa_air_opt_l_simp_cfg_core(head(tr0), blocks0, blkidx2, valtbl2, rr1, (if al_truthy(&(has_hnd)) { has_hnd } else { has_hcase }), has_hcase)
    };
    let o2_p = xa_air_v_has_attr_p(xa_air_fn_attrs(fn_), "loop-opt");
    let sc = if (al_truthy(&(o2_p)) && al_truthy(&(nth(2, sc0))) && ((nth(0, sc0)).len() > 1)) {
        xa_air_opt_l_sc_sr_cascade(
            nth(0, sc0),
            nth(1, sc0),
            valtbl2,
            nth(3, sc0),
            has_hnd,
            has_hcase,
            true,
            6
        )
    } else {
        sc0
    };
    let sc_blks = nth(0, sc);
    let sc_blkidx = nth(1, sc);
    let sc_chg = nth(2, sc);
    let sc_rr = nth(3, sc);
    let valtbl3 = if al_eq(sc, sc0) {
        valtbl2
    } else {
        {
            let vr3 = xa_air_opt_rebuild_vt_loop(sc_blks, 0, sc_blks.len(), HashMap::new(), None, 0);
            if vr3.is_none() {
                valtbl2
            } else {
                nth(0, vr3)
            }
        }
    };
    let gv = xa_air_opt_gvn_jt_v(sc_blks, sc_blkidx, sc_rr, None, valtbl3, has_hnd, has_hcase, o2_p);
    let tr1 = if al_truthy(&(nth(2, gv))) {
        xa_air_opt_l_jump_thread_core_opt(head(gv), has_hcase)
    } else {
        cons(head(gv), None)
    };
    let fd = xa_air_opt_l_fuse_diamonds_core(head(tr1), sc_blkidx, has_hnd, has_hcase);
    let pr = xa_air_opt_prune_unreachable_with_rpo(
        head(fd),
        sc_blkidx,
        (if (al_truthy(&(tail(tr1))) || al_truthy(&(tail(fd)))) { None } else { nth(3, gv) })
    );
    let dr0 = xa_air_opt_dce_after_prune(pr, (if al_truthy(&(has_hnd)) { has_hnd } else { has_hcase }));
    let tr2 = if (al_truthy(&(tail(dr0))) &&
            (al_truthy(&(tail(tr))) || al_truthy(&(tail(tr0))) || al_truthy(&(tail(tr1))))) {
        xa_air_opt_l_jump_thread_core_opt(head(dr0), has_hcase)
    } else {
        cons(head(dr0), None)
    };
    let pr2 = if al_truthy(&(tail(tr2))) {
        xa_air_opt_prune_unreachable_with_rpo(head(tr2), nth(1, pr), None)
    } else {
        vec![head(dr0), nth(1, pr), None]
    };
    let dr = cons(nth(0, pr2), al_or(tail(dr0), || al_or(tail(tr2), || nth(2, pr2))));
    let pc = if (al_truthy(&(o2_p)) &&
            al_truthy(&(nth(2, gv))) &&
            al_truthy(&(tail(dr))) &&
            al_truthy(&(xa_air_opt_l_can_cascade_p(head(dr), 1, head(dr).len())))) {
        xa_air_opt_l_post_dce_cascade(head(dr), nth(1, pr2), None, has_hnd, has_hcase, 2)
    } else {
        vec![head(dr), nth(1, pr2), None]
    };
    let cr = xa_air_opt_l_coalesce_blks(nth(0, pc), 0, (nth(0, pc)).len(), None, None);
    if (al_truthy(&(sr_chg)) ||
        al_truthy(&(tail(tr))) ||
        al_truthy(&(tail(sp))) ||
        al_truthy(&(tail(tr0))) ||
        al_truthy(&(sc_chg)) ||
        al_truthy(&(nth(1, gv))) ||
        al_truthy(&(tail(tr1))) ||
        al_truthy(&(tail(fd))) ||
        al_truthy(&(nth(2, pr))) ||
        al_truthy(&(tail(dr))) ||
        al_truthy(&(nth(2, pc)))) {
        let nfn = xa_air_opt_rebuild_fn_bi(fn_, head(cr), nth(1, pc));
        if (al_truthy(&(o2_p)) &&
            (al_truthy(&(sr_chg)) || al_truthy(&(nth(2, gv))) || al_truthy(&(nth(2, pc))))) {
            let dfn = xa_air_opt_l_dom_prop_fn(nfn);
            if al_eq(dfn, nfn) {
                nfn
            } else {
                xa_air_opt_l_cfg_dce(dfn)
            }
        } else {
            nfn
        }
    } else if al_truthy(&(tail(cr))) {
        xa_air_mk_fn(
            xa_air_fn_name(fn_),
            xa_air_fn_params(fn_),
            xa_air_fn_rets(fn_),
            xa_air_fn_effects(fn_),
            xa_air_fn_caps(fn_),
            head(cr),
            valtbl0,
            xa_air_fn_valord(fn_),
            blkidx0,
            xa_air_fn_attrs(fn_)
        )
    } else {
        fn_
    }
}

/// Applies the per-function AIR-L optimization pipeline across a module's function list.
pub fn xa_air_opt_l_fns_loop(fns: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        xa_air_opt_l_fns_loop(tail(fns), cons(xa_air_opt_l_fn(head(fns)), acc))
    }
}

/// Public AIR-L module optimizer entry point: optimizes all functions and recomputes effect fixpoints.
pub fn xa_air_opt_l_mod(lmod: Val) -> Val {
    if (!(pairp(lmod) && al_eq(head(lmod), sym("air-mod")))) {
        xa_air_err("xa-air-opt-l-mod: expected air-mod record")
    } else {
        let fns0 = xa_air_opt_kd_mod_pass(xa_air_mod_funcs(lmod), xa_air_mod_data(lmod));
        let fns0b = xa_air_ptw_mod_pass_safe(xa_air_opt_l_fns_pre_loop(fns0, None), xa_air_mod_data(lmod));
        let fns1 = xa_air_ptw_post_fns_data(fns0b, xa_air_mod_data(lmod));
        let priv_p = xa_air_v_has_attr_p(xa_air_mod_attrs(lmod), "privileged");
        let fns = xa_air_l_fix_effects_opts(fns1, priv_p);
        xa_air_ok(xa_air_mk_mod(xa_air_mod_name(lmod), xa_air_mod_data(lmod), fns, xa_air_mod_attrs(lmod)))
    }
}

/// Computes constant byte offset `k * sc + disp` when `idx` is a constant i64 and result fits signed 32-bit.
// local
fn xa_air_opt_l_idx_const_disp(idx_op: Val, sc_op: Val, disp_op: Val, ci64_m: Val) -> Val {
    let kc = xa_air_opt_l_op_const_i64(idx_op, ci64_m);
    if (kc.is_none() || (!(al_eq(xa_air_v_op_tag(sc_op), sym("imm-i"))))) {
        None
    } else {
        let k = tail(kc);
        let sc = xa_air_v_op_arg1(sc_op);
        let d = (if disp_op.is_none() { 0 } else { (if al_eq(xa_air_v_op_tag(disp_op), sym("imm-i")) { xa_air_v_op_arg1(disp_op) } else { None }) });
        if (d.is_none() ||
            (!numberp(k)) ||
            (!numberp(sc)) ||
            (!numberp(d)) ||
            ((d > 0) && (k < 0)) ||
            (k < -2147483648) ||
            (k > 2147483647) ||
            (sc < 1) ||
            (sc > 8)) {
            None
        } else {
            let comb = ((k * sc) + d);
            if ((comb >= -2147483648) && (comb <= 2147483647)) {
                cons(true, comb)
            } else {
                None
            }
        }
    }
}

/// Folds `(l.loadx (type T) base (i k) (i sc) [(i d)])` to `(l.load (type T) base (i k*sc+d))`.
pub fn xa_air_opt_l_fold_loadx_inst(dsts: Val, args: Val, facts: Val, isrc: Val, attrs: Val, ci64_m: Val) -> Val {
    let n = xa_list_len(args);
    if ((n < 4) || (n > 5) || (!(al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-type"))))) {
        None
    } else {
        let c = xa_air_opt_l_idx_const_disp(nth(2, args), nth(3, args), (if (n == 5) { nth(4, args) } else { None }), ci64_m);
        if c.is_none() {
            None
        } else {
            xa_air_mk_inst(
                dsts,
                "l.load",
                vec![nth(0, args), nth(1, args), vec![sym("imm-i"), tail(c)]],
                facts,
                isrc,
                attrs
            )
        }
    }
}

/// Folds `(l.storex (type T) base (i k) (i sc) [(i d)] val)` to `(l.store (type T) base (i k*sc+d) val)`.
pub fn xa_air_opt_l_fold_storex_inst(args: Val, facts: Val, isrc: Val, attrs: Val, ci64_m: Val) -> Val {
    let n = xa_list_len(args);
    if ((n < 5) || (n > 6) || (!(al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-type"))))) {
        None
    } else {
        let c = xa_air_opt_l_idx_const_disp(nth(2, args), nth(3, args), (if (n == 6) { nth(4, args) } else { None }), ci64_m);
        let val_op = (if (n == 6) { nth(5, args) } else { nth(4, args) });
        if c.is_none() {
            None
        } else {
            xa_air_mk_inst(
                None,
                "l.store",
                vec![nth(0, args), nth(1, args), vec![sym("imm-i"), tail(c)], val_op],
                facts,
                isrc,
                attrs
            )
        }
    }
}

/// Handles void instructions in `xa-air-opt-l-sr-insts`: tracks f64 box stores, folds const-idx `l.storex` -> `l.store`.
pub fn xa_air_opt_l_sr_void_inst(insts: Val, i: Val, n: Val, valtbl: Val, blocks: Val, tag0_m: Val, ci64_m: Val, cb1_m: Val, not_b1_m: Val, def_m: Val, subst: Val, ext: Val, tmp_id: Val, acc: Val, chg: Val, iop: Val, iargs: Val, ifacts: Val, isrc: Val, iattrs: Val, ins: Val, sub_chg: Val, fit61_m: Val, alloc_m: Val, fstore_m: Val) -> Val {
    let opstr = (if stringp(iop) { iop } else { iop.to_string() });
    let nalloc = if (opstr == "h.case") {
        map_put((if alloc_m.is_none() { HashMap::new() } else { alloc_m }), "__hcase__", true)
    } else {
        alloc_m
    };
    let nfstore = (if (opstr == "l.store") { xa_air_opt_l_update_fstore(iargs, valtbl, nalloc) } else { (if ((!fstore_m.is_none()) && al_truthy(&(xa_air_opt_l_sr_kills_mem_p(ins)))) { None } else { fstore_m }) });
    let next = if (al_eq(nfstore, fstore_m) && al_eq(nalloc, alloc_m)) {
        ext
    } else {
        vec![fit61_m, nalloc, nfstore]
    };
    let sxf0 = if (opstr == "l.storex") {
        xa_air_opt_l_fold_storex_inst(iargs, ifacts, isrc, iattrs, ci64_m)
    } else {
        None
    };
    let sxf = if (sxf0.is_none() && (opstr == "l.storex")) {
        xa_word_l_fold_storex_add(iargs, ifacts, isrc, iattrs, def_m)
    } else {
        sxf0
    };
    let ins1 = (if sxf.is_none() { ins } else { sxf });
    let schg1 = (if al_truthy(&(sub_chg)) { sub_chg } else { (!sxf.is_none()) });
    xa_air_opt_l_sr_insts(
        insts,
        al_wrap((i + 1)),
        n,
        valtbl,
        blocks,
        tag0_m,
        ci64_m,
        cb1_m,
        not_b1_m,
        def_m,
        subst,
        next,
        tmp_id,
        xa_air_opt_l_sr_acc(insts, i, ins1, acc, chg, schg1),
        (if al_truthy(&(chg)) { chg } else { schg1 })
    )
}

/// Returns the logical complement key for an AIR-L integer comparison predicate key (`l.eq:`..`l.ugt:`), else nil.
// local
fn xa_air_opt_gvn_neg_l_key(key: Val) -> Val {
    let n = key.len();
    let p5 = (&key[0..5] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
    let p6 = if (n >= 6) {
        (&key[0..6] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else {
        ""
    };
    if (p5 == "l.eq:") {
        concat("l.ne:", (&key[5..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else if (p5 == "l.ne:") {
        concat("l.eq:", (&key[5..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else if (p5 == "l.lt:") {
        concat("l.ge:", (&key[5..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else if (p5 == "l.ge:") {
        concat("l.lt:", (&key[5..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else if (p5 == "l.le:") {
        concat("l.gt:", (&key[5..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else if (p5 == "l.gt:") {
        concat("l.le:", (&key[5..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else if (p6 == "l.ult:") {
        concat("l.uge:", (&key[6..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else if (p6 == "l.uge:") {
        concat("l.ult:", (&key[6..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else if (p6 == "l.ule:") {
        concat("l.ugt:", (&key[6..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else if (p6 == "l.ugt:") {
        concat("l.ule:", (&key[6..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else {
        None
    }
}

