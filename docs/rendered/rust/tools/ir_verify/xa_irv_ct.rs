// [Alien pure view (rust) | 230 fns, 0 structs | 4 effectful]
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
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Register accessor (an absent register is fail-closed top).
pub fn xcb_reg(st: Val, r: i64) -> Val {
    let v = (al_at(st, 0)).get(r);
    if v.is_none() {
        xct_top()
    } else {
        v
    }
}

/// Pseudo-register key for the upper 128 bits ymm[255:128] of x86-64 vector register x (0..15).
pub fn xcb_yh_key(x: i64) -> String {
    concat("yh", x.to_string())
}

/// Upper 128-bit lane abstract value of x86-64 ymm register x (0..15), fail-closed top when absent.
pub fn xcb_yh(st: Val, x: i64) -> Val {
    let v = (al_at(st, 0)).get(xcb_yh_key(x));
    if v.is_none() {
        xct_top()
    } else {
        v
    }
}

/// Full 256-bit x86-64 ymm register x (0..15): join of low 128 bits regs[16+x] and upper 128 bits yh[x].
pub fn xcb_ymm(st: Val, x: i64) -> Val {
    xct_join(xcb_reg(st, al_wrap((16 + x))), xcb_yh(st, x))
}

/// Write the upper 128-bit lane of x86-64 ymm register x (0..15).
pub fn xcb_set_yh(st: Val, x: i64, av: Val) -> Val {
    vec![map_put(al_at(st, 0), xcb_yh_key(x), av), al_at(st, 1), al_at(st, 2), al_at(st, 3)]
}

/// Write both the low 128-bit lane regs[16+x] and the upper 128-bit lane yh[x] of ymm register x (0..15).
pub fn xcb_set_ymm(st: Val, x: i64, lo: Val, hi: Val) -> Val {
    xcb_set_yh(xcb_set(st, al_wrap((16 + x)), lo), x, hi)
}

/// Clear the upper 128-bit lanes of ymm0..ymm15 (x86-64 vzeroupper).
pub fn xcb_vzeroupper(st: Val, r: i64) -> Val {
    if (r >= 16) {
        st
    } else {
        xcb_vzeroupper(xcb_set_yh(st, r, xct_const(0)), al_wrap((r + 1)))
    }
}

/// True when lbl is the table label of an audited jump-table entry belonging to the current function.
pub fn xcb_fn_has_jtbl_p(c: XaiCfgMap, lbl: Val) -> bool {
    if stringp(lbl) {
        xav_list_any_p(
            (|jt| -> bool {
                (pairp(jt) && (head(jt) == lbl))
            }),
            c.get("jtbls")
        )
    } else {
        None
    }
}

/// Number of target slots in the function's jump table tlbl (0 when absent or empty).
pub fn xcb_jtbl_span(c: XaiCfgMap, tlbl: String) -> i64 {
    xav_list_fold(
        (|acc: i64, jt| -> i64 {
            if (pairp(jt) && (head(jt) == tlbl)) {
                al_wrap((acc + xav_list_len(tail(jt))))
            } else {
                acc
            }
        }),
        0,
        c.get("jtbls")
    )
}

/// Jump-table label when [b + ix*8] loads an audited in-range (0 <=u ix < span) entry from a public jtb base, else nil.
pub fn xcb_jtbl_load_lbl(c: XaiCfgMap, st: Val, b: i64, ix: i64) -> Val {
    let tl = xcb_jtb_of(st, b);
    let span = (if tl.is_none() { 0 } else { xcb_jtbl_span(c, tl) });
    let bv = xcb_reg(st, b);
    let ixv = xcb_reg(st, ix);
    let uub = xct_uub_of(ixv);
    if ((!tl.is_none()) &&
        (span > 0) &&
        (!al_truthy(&(xct_s(bv)))) &&
        (!al_truthy(&(xct_s(ixv)))) &&
        al_truthy(&(xct_scalar_p(ixv))) &&
        (!uub.is_none()) &&
        (uub <= span)) {
        tl
    } else {
        None
    }
}

/// Record in block-local loc that register r's current VN holds the base address of jump table lbl.
pub fn xcb_mark_jtb(st: Val, r: i64, lbl: String) -> Val {
    let vn = xcb_vn(st, r);
    if vn.is_none() {
        st
    } else {
        vec![al_at(st, 0), al_at(st, 1), al_at(st, 2), map_put(al_at(st, 3), concat("jtb:", vn), lbl)]
    }
}

/// Record in block-local loc that register r's current VN holds a target loaded from jump table lbl.
pub fn xcb_mark_jtt(st: Val, r: i64, lbl: String) -> Val {
    let vn = xcb_vn(st, r);
    if vn.is_none() {
        st
    } else {
        vec![al_at(st, 0), al_at(st, 1), al_at(st, 2), map_put(al_at(st, 3), concat("jtt:", vn), lbl)]
    }
}

/// Jump-table label whose base address register r's current VN holds, or nil.
pub fn xcb_jtb_of(st: Val, r: i64) -> Val {
    let vn = xcb_vn(st, r);
    if vn.is_none() {
        None
    } else {
        (al_at(st, 3)).get(concat("jtb:", vn))
    }
}

/// Jump-table label whose loaded target register r's current VN holds, or nil.
pub fn xcb_jtt_of(st: Val, r: i64) -> Val {
    let vn = xcb_vn(st, r);
    if vn.is_none() {
        None
    } else {
        (al_at(st, 3)).get(concat("jtt:", vn))
    }
}

/// Write register r, dropping its block-local identity.
pub fn xcb_set(st: Val, r: i64, av: Val) -> Val {
    vec![map_put(al_at(st, 0), r, av), al_at(st, 1), al_at(st, 2), map_del(al_at(st, 3), r)]
}

/// Write register r with a known dynamic value number vn (nil = unknown).
pub fn xcb_set_vn(st: Val, r: i64, av: Val, vn: Val) -> Val {
    let st2 = xcb_set(st, r, av);
    if vn.is_none() {
        st2
    } else {
        vec![al_at(st2, 0), al_at(st2, 1), al_at(st2, 2), map_put(al_at(st2, 3), r, vn)]
    }
}

/// Dynamic value number of register r in the current block, or nil.
pub fn xcb_vn(st: Val, r: i64) -> Val {
    (al_at(st, 3)).get(r)
}

/// Record that value number vn is (shl orig 3) in the current block.
pub fn xcb_set_sh3(st: Val, vn: Val, orig: Val) -> Val {
    if (vn.is_none() || orig.is_none()) {
        st
    } else {
        vec![
            al_at(st, 0),
            al_at(st, 1),
            al_at(st, 2),
            map_put(al_at(st, 3), concat("h", vn.to_string()), orig)
        ]
    }
}

/// Flags accessor: (vec s src).
pub fn xcb_flags(st: Val) -> Val {
    al_at(st, 1)
}

/// Replace the flags (the optional third flags element records (vn-of-left . right-non-negative) for compares).
pub fn xcb_set_flags(st: Val, s: Val, src: Val) -> Val {
    vec![al_at(st, 0), vec![s, src, None], al_at(st, 2), al_at(st, 3)]
}

/// Replace the flags, recording compare operand facts x.
pub fn xcb_set_flags_x(st: Val, s: Val, src: Val, x: Val) -> Val {
    vec![al_at(st, 0), vec![s, src, x], al_at(st, 2), al_at(st, 3)]
}

/// Replace the flags, recording compare operand facts x and the right operand's known value k (see `xcb-small-k`).
pub fn xcb_set_flags_xk(st: Val, s: Val, src: Val, x: Val, k: Val) -> Val {
    vec![al_at(st, 0), vec![s, src, x, k], al_at(st, 2), al_at(st, 3)]
}

/// Known right operand value recorded by the last compare, or nil.
pub fn xcb_flags_k(fl: Val) -> Val {
    if (fl.len() > 3) {
        al_at(fl, 3)
    } else {
        None
    }
}

/// Upper bound of b when it is a public scalar known to lie in [0, 2^16), else nil.
pub fn xcb_small_k(b: Val) -> Val {
    if ((!al_truthy(&(xct_s(b)))) && xct_rs(b).is_none() && xct_so(b).is_none()) {
        if al_truthy(&(xct_known_p(b))) {
            xct_ko(b)
        } else if (al_truthy(&(xct_nn(b))) && numberp(xct_max_of(b)) && (xct_max_of(b) <= 65535)) {
            xct_max_of(b)
        } else if al_truthy(&(xct_hz(b))) {
            65535
        } else {
            None
        }
    } else {
        None
    }
}

/// Signed upper-bound refinement for an edge on which the last public compare x < K or x <= K holds (K below 2^16):
/// every non-negative public pure scalar register or active aligned stack slot holding x's VN lies in [0, 2^16), and
/// when x = orig << 3 for a non-negative fixnum pure scalar orig (0 <= orig < 2^60, so orig << 3 cannot wrap), every
/// public pure scalar register or active slot holding orig lies in [0, 2^16) too.
pub fn xcb_ub_refine(st: Val, sp: Val, fl: Val, holds: bool) -> Val {
    let x = al_at(fl, 2);
    if ((!al_truthy(&(holds))) ||
        al_truthy(&(al_at(fl, 0))) ||
        (!pairp(x)) ||
        xcb_flags_k(fl).is_none()) {
        st
    } else {
        let st1 = xcb_vn_map(st, sp, head(x), (|v| {
            if (al_truthy(&(xct_nn(v))) && (!al_truthy(&(xct_s(v))))) {
                map_put(map_put(xct_with_nn(v), 3, true), 4, true)
            } else {
                v
            }
        }));
        let orig = (al_at(st1, 3)).get(concat("h", head(x).to_string()));
        if orig.is_none() {
            st1
        } else {
            xcb_vn_map(st1, sp, orig, (|v| {
                if (al_truthy(&(xct_nn(v))) && al_truthy(&(xct_fx(v))) && (!al_truthy(&(xct_s(v))))) {
                    map_put(map_put(xct_with_nn(v), 3, true), 4, true)
                } else {
                    v
                }
            }))
        }
    }
}

/// Current rsp offset relative to the entry rsp, or nil when untracked.
pub fn xcb_sp(st: Val) -> Val {
    xct_so(xcb_reg(st, 4))
}

/// Current stack pointer offset relative to function entry (rsp = 4 on x86-64, sp = 31 on AArch64), or nil.
pub fn xcb_cur_sp(c: XaiCfgMap, st: Val) -> Val {
    xct_so(xcb_reg(st, al_map_get_or(c, "spreg", 4)))
}

/// True when aligned 8-byte slot off lies fully within the currently allocated private frame [sp, 0).
pub fn xcb_active_slot_p(sp: Val, off: Val) -> bool {
    if al_truthy(&(fixnump(sp))) {
        if al_truthy(&(fixnump(off))) {
            ((off >= sp) && ((off < 0) && ((off & 7) == 0)))
        } else {
            None
        }
    } else {
        None
    }
}

/// Stack slot read (missing, caller-frame, untracked-sp, or below-sp slots are fail-closed top).
pub fn xcb_slot(st: Val, sp: Val, off: i64) -> Val {
    let v = (al_at(st, 2)).get(off);
    if (v.is_none() || (!(al_truthy(&(xcb_active_slot_p(sp, off)))))) {
        xct_top()
    } else {
        v
    }
}

/// Stack slot write, always invalidating any block-local value number attached to slot off; writes outside the
/// active private frame [sp, 0) drop the slot instead of recording stale memory.
pub fn xcb_set_slot(st: Val, sp: Val, off: i64, av: Val) -> Val {
    let s = if al_truthy(&(xcb_active_slot_p(sp, off))) {
        map_put(al_at(st, 2), off, av)
    } else {
        map_del(al_at(st, 2), off)
    };
    vec![al_at(st, 0), al_at(st, 1), s, map_del(al_at(st, 3), concat("sv", off.to_string()))]
}

/// Stack slot write recording a block-local value number only for an active aligned private slot holding a pure public scalar.
pub fn xcb_set_slot_vn(st: Val, sp: Val, off: i64, av: Val, vn: Val) -> Val {
    let st2 = xcb_set_slot(st, sp, off, av);
    if (al_truthy(&(xcb_active_slot_p(sp, off))) &&
        (!vn.is_none()) &&
        (!al_truthy(&(xct_s(av)))) &&
        xct_rs(av).is_none() &&
        xct_so(av).is_none()) {
        vec![
            al_at(st2, 0),
            al_at(st2, 1),
            al_at(st2, 2),
            map_put(al_at(st2, 3), concat("sv", off.to_string()), cons(off, vn))
        ]
    } else {
        st2
    }
}

/// Drop every stack slot and block-local slot VN outside the active private frame [sp, 0) (all of them when sp is nil).
pub fn xcb_kill_below_sp(st: Val, sp: Val) -> Val {
    let slots = if sp.is_none() {
        HashMap::new()
    } else {
        xav_list_fold(
            (|acc: XctAmap, k| -> XctAmap {
                if (numberp(k) && al_truthy(&(xcb_active_slot_p(sp, k)))) {
                    acc
                } else {
                    map_del(acc, k)
                }
            }),
            al_at(st, 2),
            map_keys(al_at(st, 2))
        )
    };
    let loc = xav_list_fold(
        (|acc: XctAmap, k| -> XctAmap {
            if (stringp(k) && al_truthy(&(xav_str_starts_with_p(k, "sv")))) {
                let e = acc.get(k);
                if (pairp(e) && numberp(head(e)) && al_truthy(&(xcb_active_slot_p(sp, head(e))))) {
                    acc
                } else {
                    map_del(acc, k)
                }
            } else {
                acc
            }
        }),
        al_at(st, 3),
        map_keys(al_at(st, 3))
    );
    vec![al_at(st, 0), al_at(st, 1), slots, loc]
}

/// Reconcile stack-slot lifetimes after one instruction stepped st0 -> st1: an untracked or discontinuous stack
/// pointer drops all tracked slots and slot VNs, and any stack shrink drops released slots below the new sp.
pub fn xcb_sp_norm(c: XaiCfgMap, st0: Val, st1: Val) -> Val {
    if st1.is_none() {
        None
    } else {
        let sp0 = xcb_cur_sp(c, st0);
        let sp1 = xcb_cur_sp(c, st1);
        if (sp0.is_none() || sp1.is_none()) {
            xcb_kill_below_sp(st1, None)
        } else if (sp1 > sp0) {
            xcb_kill_below_sp(st1, sp1)
        } else {
            st1
        }
    }
}

/// Drop every block-local stack-slot value number (used across runtime calls, unattributed writes, and fail-closed stores).
pub fn xcb_drop_sv(st: Val) -> Val {
    vec![
        al_at(st, 0),
        al_at(st, 1),
        al_at(st, 2),
        xav_list_fold(
            (|acc: XctAmap, k| -> XctAmap {
                if (stringp(k) && al_truthy(&(xav_str_starts_with_p(k, "sv")))) {
                    map_del(acc, k)
                } else {
                    acc
                }
            }),
            al_at(st, 3),
            map_keys(al_at(st, 3))
        )
    ]
}

/// Set rsp to offset off.
pub fn xcb_set_sp(st: Val, off: Val) -> Val {
    xcb_set(st, 4, xct_mk(None, 0, 0, None, None, None, off))
}

/// Join two register/slot maps pointwise; keys missing on one side become top (uninitialized on that path).
pub fn xcb_join_map(a: XctAmap, b: XctAmap) -> XctAmap {
    let ks = map_keys(xav_map_union(xcb_keyset(a), xcb_keyset(b)));
    xav_list_fold(
        (|acc: XctAmap, k| -> XctAmap {
            let x = a.get(k);
            let y = b.get(k);
            map_put(acc, k, (if (x.is_none() || y.is_none()) { xct_top() } else { xct_join(x, y) }))
        }),
        HashMap::new(),
        ks
    )
}

/// The key set of a map as a set map.
pub fn xcb_keyset(m: XctAmap) -> XctAmap {
    xav_build_set_loop(map_keys(m), HashMap::new())
}

/// Join two machine states (nil = unreached), dropping tracked stack slots whenever the joined stack pointer is untracked.
pub fn xcb_join(a: Val, b: Val, spk: i64) -> Val {
    if a.is_none() {
        if b.is_none() {
            None
        } else {
            xcb_kill_below_sp(b, xct_so(xcb_reg(b, spk)))
        }
    } else if b.is_none() {
        xcb_kill_below_sp(a, xct_so(xcb_reg(a, spk)))
    } else {
        let fa = al_at(a, 1);
        let fb = al_at(b, 1);
        let regs = xcb_join_map(al_at(a, 0), al_at(b, 0));
        let sp = {
            let v = regs.get(spk);
            if v.is_none() {
                None
            } else {
                xct_so(v)
            }
        };
        vec![
            regs,
            vec![
                al_or(al_at(fa, 0), || al_at(fb, 0)),
                (if (al_at(fa, 1) == al_at(fb, 1)) { al_at(fa, 1) } else { None }),
                None
            ],
            (if sp.is_none() { HashMap::new() } else { xcb_join_map(al_at(a, 2), al_at(b, 2)) }),
            HashMap::new()
        ]
    }
}

/// Canonical string of a register map (for change detection and call keys).
pub fn xcb_ser_map(m: XctAmap) -> String {
    xav_list_fold(
        (|acc: String, k| -> String {
            concat(acc, " ", k.to_string(), "=", xct_ser(m.get(k)))
        }),
        "",
        map_keys(m)
    )
}

/// Canonical string of a state.
pub fn xcb_ser(st: Val) -> String {
    if st.is_none() {
        "_"
    } else {
        concat(xcb_ser_map(al_at(st, 0)), "|", (al_at(al_at(st, 1), 0)).to_string(), (al_at(al_at(st, 1), 1)).to_string(), "|", xcb_ser_map(al_at(st, 2)))
    }
}

/// Location string for violation messages.
pub fn xcb_where(c: XaiCfgMap, idx: i64) -> String {
    let iv = c.get("iv");
    concat("[B] ", c.get("fnname"), " (", c.get("fn"), "): inst ", idx.to_string(), if (vecp(iv) && (idx >= 0) && (idx < iv.len())) {
        concat(" ", (al_at(iv, idx)).to_string())
    } else {
        ""
    })
}

/// True when cc is one of the 14 canonical x86-64 condition-code mnemonics accepted by xa-cc-code.
pub fn xcb_cc_ok_p(cc: Val) -> bool {
    (
        stringp(cc) &&
        (
            (cc == "o") ||
            (
                (cc == "no") ||
                (
                    (cc == "b") ||
                    (
                        (cc == "ae") ||
                        (
                            (cc == "e") ||
                            (
                                (cc == "ne") ||
                                (
                                    (cc == "be") ||
                                    (
                                        (cc == "a") ||
                                        (
                                            (cc == "s") ||
                                            ((cc == "ns") || ((cc == "l") || ((cc == "ge") || ((cc == "le") || (cc == "g")))))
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

/// Canonical x86-64 condition-code name (only the 14 names encoded by xa-cc-code are accepted; aliases fail closed).
pub fn xcb_cc(cc: String) -> String {
    if al_truthy(&(xcb_cc_ok_p(cc))) {
        cc
    } else {
        ""
    }
}

/// Decide condition cc from a flags source: 1 always, 0 never, -1 data dependent. Sources: ("eq") ZF=1 CF=SF=OF=0,
/// ("zf" z) only ZF known, ("vals" x y) a compare of two known small non-negative integers.
pub fn xcb_decide(cc0: String, src: Val) -> i64 {
    let cc = xcb_cc(cc0);
    let k = (if pairp(src) { head(src) } else { None });
    if k.is_none() {
        -1
    } else if (k == "eq") {
        if ((cc == "e") ||
            (cc == "ae") ||
            (cc == "be") ||
            (cc == "ns") ||
            (cc == "no") ||
            (cc == "ge") ||
            (cc == "le")) {
            1
        } else if ((cc == "ne") ||
            (cc == "b") ||
            (cc == "a") ||
            (cc == "s") ||
            (cc == "o") ||
            (cc == "l") ||
            (cc == "g")) {
            0
        } else {
            -1
        }
    } else if (k == "zf") {
        if (cc == "e") {
            nth(1, src)
        } else if (cc == "ne") {
            al_wrap((1 - nth(1, src)))
        } else {
            -1
        }
    } else if (k == "no-ovf") {
        if (cc == "o") {
            0
        } else if (cc == "no") {
            1
        } else {
            -1
        }
    } else if (k == "vals") {
        xcb_decide_vals(cc, nth(1, src), nth(2, src))
    } else {
        -1
    }
}

/// Decide cc for cmp x, y over small non-negative integers (signed and unsigned orders agree, no overflow).
pub fn xcb_decide_vals(cc: String, x: i64, y: i64) -> i64 {
    let r = (if (cc == "e") { (x == y) } else { (if (cc == "ne") { (!(x == y)) } else { (if ((cc == "b") || (cc == "l") || (cc == "s")) { (x < y) } else { (if ((cc == "ae") || (cc == "ge") || (cc == "ns")) { (x >= y) } else { (if ((cc == "be") || (cc == "le")) { (x <= y) } else { (if ((cc == "a") || (cc == "g")) { (x > y) } else { (if (cc == "o") { None } else { (if (cc == "no") { true } else { sym("unk") }) }) }) }) }) }) }) });
    if al_eq(r, sym("unk")) {
        -1
    } else if al_truthy(&(r)) {
        1
    } else {
        0
    }
}

/// Flags source for a compare of a and b (same-p = same dynamic value).
pub fn xcb_cmp_src(a: Val, b: Val, same_p: bool) -> Val {
    if al_truthy(&(same_p)) {
        vec!["eq"]
    } else if ((!xct_so(a).is_none()) && (!xct_so(b).is_none()) && (xct_so(a) == xct_so(b))) {
        vec!["eq"]
    } else if (al_truthy(&(xct_known_p(a))) && al_truthy(&(xct_known_p(b)))) {
        vec!["vals", xct_ko(a), xct_ko(b)]
    } else if (!(((xct_kz(a) & xct_ko(b)) | (xct_ko(a) & xct_kz(b))) == 0)) {
        vec!["zf", 0]
    } else {
        None
    }
}

/// Flags source for a logic result r (and/or/xor/test: CF=OF=0).
pub fn xcb_logic_src(r: Val) -> Val {
    if (al_truthy(&(xct_known_p(r))) && (xct_ko(r) == 0)) {
        vec!["eq"]
    } else if (!(xct_ko(r) == 0)) {
        vec!["zf", 0]
    } else {
        None
    }
}

/// Flags source for an arithmetic result r (only ZF can be known).
pub fn xcb_arith_src(r: Val) -> Val {
    if (al_truthy(&(xct_known_p(r))) && (xct_ko(r) == 0)) {
        vec!["zf", 1]
    } else if (!(xct_ko(r) == 0)) {
        vec!["zf", 0]
    } else {
        None
    }
}

/// Sink checks for a memory operand [base + idx*scale + disp]: secret base or index registers leak the address.
pub fn xcb_addr_check(c: XaiCfgMap, st: Val, b: i64, ix: i64, idx: i64) -> XaiCfgMap {
    let c1 = if al_truthy(&(xct_s(xcb_reg(st, b)))) {
        xct_viol(c, concat(xcb_where(c, idx), ": secret base address register in memory operand"))
    } else {
        c
    };
    if ((ix >= 0) && al_truthy(&(xct_s(xcb_reg(st, ix))))) {
        xct_viol(
            c1,
            concat(xcb_where(c, idx), ": secret index register in memory operand (secret table lookup)")
        )
    } else {
        c1
    }
}

/// Abstract value loaded with width w bytes from taint s and range flag fx (signed-p: sign-extending load); raw-p
/// means the bytes come from raw data or header words, never from a stored pointer. Any other load may carry a
/// pointer's bytes back (a 16- or 32-byte load in a vector lane, or a sub-word load whose halves reassemble a pointer
/// to public data that xor with another pointer would re-attribute), so it is unattributed.
pub fn xcb_loaded_av(s: Val, fx: Val, w: i64, signed_p: bool, raw_p: bool) -> Val {
    let rs = (if al_truthy(&(raw_p)) { None } else { xct_unk_rs() });
    if (w == 8) {
        xct_mk(s, 0, 0, None, fx, rs, None)
    } else if (w > 8) {
        xct_mk(s, 0, 0, None, None, rs, None)
    } else if al_truthy(&(signed_p)) {
        xct_mk(s, 0, 0, None, true, rs, None)
    } else {
        xct_zext(xct_mk(s, 0, 0, None, None, rs, None), al_wrap((w * 8)))
    }
}

/// Narrow a stack or thread-context slot value to a w-byte load (signed-p: sign-extending). The low bytes of a
/// pointer keep its region set (xct-mem-rs), so a pointer reassembled from partial loads still reaches its regions.
pub fn xcb_narrow(v: Val, w: i64, signed_p: bool) -> Val {
    if (w >= 8) {
        v
    } else if al_truthy(&(signed_p)) {
        xct_mk(xct_s(v), 0, 0, None, true, xct_mem_rs(v), None)
    } else {
        xct_zext(xct_with_rs(v, xct_mem_rs(v), None), al_wrap((w * 8)))
    }
}

/// Width- and alignment-aware TCB load: (values c av). A load outside the 128 KiB block fails closed, and so does any
/// load that overlaps the self-pointer word [0, 8) but the exact word, which reads the TCB address (xcb-tc-self-av).
/// Otherwise an aligned access within one word narrows the path-tracked slot (or its "gs" fallback, xcb-tc-path-load)
/// and any other access joins every overlapped aligned slot (xct-tc-load-span) and narrows a sub-word result; both
/// join the "tcb" region taint.
pub fn xcb_tc_load_w(c: XaiCfgMap, st: Val, off: i64, w: i64, signed_p: bool, where_: String) -> Val {
    if (!(al_truthy(&(xct_tc_in_block_p(off, w))))) {
        (xct_viol(c, concat(where_, ": thread-context load outside the 128 KiB block (fail closed)")), xcb_narrow(xct_top(), w, signed_p))
    } else if ((off == 0) && (w == 8)) {
        xcb_tc_self_av(c, st, where_)
    } else if al_truthy(&(xct_tc_self_overlap_p(off, w))) {
        (xct_viol(
            c,
            concat(where_, ": partial or unaligned load of the TCB self-pointer word [0, 8) (fail closed)")
        ), xcb_narrow(xct_top(), w, signed_p))
    } else if (((off & 7) == 0) && (w <= 8)) {
        let (c1, v0) = xcb_tc_path_load(c, st, off, where_);
        (c1, xcb_narrow(xca_tc_region_join(c1, v0), w, signed_p))
    } else {
        let (c1, v0) = xct_tc_load_span(c, off, w, where_);
        let v1 = xca_tc_region_join(c1, v0);
        (c1, (if (w < 8) { xcb_narrow(v1, w, signed_p) } else { v1 }))
    }
}

/// The TCB address read from the self-pointer word [0, 8) (`mov r, gs:[0]`, or any exact load of the word through a
/// TCB pointer on either ISA): (values c av), the TCB pointer while this path still holds "tcself" (the entry state
/// seeds it; a store that may overwrite the word drops it, also in a callee whose exit state comes back), else a
/// violation and top. A sticky secret unattributed store ("unkst") joins the "tcb" region taint, as for every TCB read.
pub fn xcb_tc_self_av(c: XaiCfgMap, st: Val, where_: String) -> Val {
    let sv = (al_at(st, 0)).get("tcself");
    if (sv.is_none() || al_truthy(&(xct_top_like_p(sv)))) {
        (xct_viol(
            c,
            concat(where_, ": TCB self-pointer word [0, 8) read after a store that may have overwritten it (fail closed)")
        ), xct_top())
    } else {
        (c, (if al_truthy(&(c.get("unkst"))) { xca_tc_region_join(c, xca_tc_av()) } else { xca_tc_av() }))
    }
}

/// Validate memory operand registers and displacement for the target architecture (x86-64 requires GPRs 0..15,
/// SIB index != rsp, and signed i32 displacement; AArch64 requires base 0..31, index -1 or 0..30, and offset in
/// [-1024, 65520]); returns nil when valid or a fail-closed diagnostic suffix.
pub fn xcb_mem_op_err(c: XaiCfgMap, b: Val, ix: Val, disp: Val) -> Option<String> {
    if (c.get("arch") == "a64") {
        if (!(al_truthy(&(fixnump(b))) && (b >= 0) && (b <= 31))) {
            "invalid AArch64 base register in memory operand (fail closed)"
        } else if (!((ix == -1) || (al_truthy(&(fixnump(ix))) && (ix >= 0) && (ix <= 30)))) {
            "invalid AArch64 index register in memory operand (fail closed)"
        } else if (!(al_truthy(&(fixnump(disp))) && (disp >= -1024) && (disp <= 65520))) {
            "memory displacement out of AArch64 range (fail closed)"
        } else {
            None
        }
    } else if (!al_truthy(&(xav_reg_ok_p(b)))) {
        "invalid base register in memory operand (fail closed)"
    } else if (!((ix == -1) || (al_truthy(&(xav_reg_ok_p(ix))) && (!(ix == 4))))) {
        "invalid or rsp SIB index register in memory operand (fail closed)"
    } else if (!al_truthy(&(xav_i32_ok_p(disp)))) {
        "memory displacement out of x86-64 i32 range (fail closed)"
    } else {
        None
    }
}

/// Load w bytes from [b + ix + disp] with unscaled index (scale 1, ix = -1 for none): (values c av).
pub fn xcb_load(c: XaiCfgMap, st: Val, b: Val, ix: Val, disp: Val, w: i64, signed_p: bool, idx: i64) -> Val {
    xcb_load_sc(c, st, b, ix, 1, disp, w, signed_p, idx)
}

/// Load w bytes from [b + ix*sc + disp] (ix = -1 for none): (values c av). A frame address in either register is a
/// stack access (an indexed one is top), and the regions an index register may point into join the base's
/// (xcb-access-base), so a pointer difference in ix cannot read another region's data as the base's. A load through a
/// TCB pointer at an unknown offset (indexed, or a computed base) may read any word, inside the block or not (a
/// secret stack slot, the self-pointer word, a partial word), so it is fail-closed top and never reads "tcb".
pub fn xcb_load_sc(c: XaiCfgMap, st: Val, b: Val, ix: Val, sc: i64, disp: Val, w: i64, signed_p: bool, idx: i64) -> Val {
    let merr = xcb_mem_op_err(c, b, ix, disp);
    if (!merr.is_none()) {
        (xct_viol(c, concat(xcb_where(c, idx), ": ", merr)), xcb_narrow(xct_top(), w, signed_p))
    } else {
        let c1 = xcb_addr_check(c, st, b, ix, idx);
        let base = xcb_reg(st, b);
        let ixv = (if (ix >= 0) { xcb_reg(st, ix) } else { None });
        let so = xct_so(base);
        let tc_p = al_or(xca_tc_p(base), || (if (ix >= 0) { xca_tc_p(ixv) } else { None }));
        let tco = (if (al_truthy(&(tc_p)) && (ix < 0)) { xca_tc_off(base, disp) } else { None });
        if ((!so.is_none()) && (ix < 0)) {
            let off = xcb_fx_add(so, disp);
            let end = (if off.is_none() { None } else { xcb_fx_add(off, w) });
            let serr = (if (off.is_none() || end.is_none()) { None } else { xcb_alloca_spill_err(c1, off, w) });
            if (off.is_none() || end.is_none()) {
                (xct_viol(c1, concat(xcb_where(c, idx), ": stack load offset overflow (fail closed)")), xcb_narrow(xct_top(), w, signed_p))
            } else if (!serr.is_none()) {
                (xct_viol(c1, concat(xcb_where(c, idx), ": ", serr)), xcb_narrow(xct_top(), w, signed_p))
            } else {
                (c1, xcb_stack_load(st, xcb_cur_sp(c, st), off, w, signed_p))
            }
        } else if ((!so.is_none()) || ((ix >= 0) && (!xct_so(ixv).is_none()))) {
            (c1, xct_top())
        } else if (!tco.is_none()) {
            xcb_tc_load_w(c1, st, tco, w, signed_p, xcb_where(c, idx))
        } else if al_truthy(&(tc_p)) {
            (c1, (if (w < 8) { xcb_narrow(xct_top(), w, signed_p) } else { xct_top() }))
        } else {
            let ab = xcb_access_base(base, ixv);
            let ids0 = xct_base_ids(ab);
            let raw_orel = xct_objrel(ab, disp, (ix >= 0), xcb_scaled_idx_nn_p(st, ix, sc));
            let orel = xct_orel_w(raw_orel, w);
            let (oerr, alw) = xcb_alloca_access_check(c1, ids0, ab, ix, ixv, sc, disp, raw_orel, w);
            let c1b = (if oerr.is_none() { c1 } else { xct_viol(c1, concat(xcb_where(c, idx), ": ", oerr)) });
            let rids = (if al_truthy(&(alw)) { xcb_alloca_all_ids(c1, ids0) } else { ids0 });
            let rorel = (if al_truthy(&(alw)) { None } else { orel });
            let (s0, fx) = xct_rg_read_word(c1b, rids, rorel, (if ((ix < 0) && (!al_truthy(&(alw)))) { w } else { 0 }));
            let s = if al_truthy(&(s0)) {
                s0
            } else {
                (if al_truthy(&(alw)) { xcb_any_stack_sec_p(st) } else { None })
            };
            let v = xcb_loaded_av(s, fx, w, signed_p, xcb_raw_regions_p(c1b, ab));
            let fv = (if ((ix < 0) && (!al_truthy(&(alw)))) { xct_fld_load(c1b, ids0, orel, w) } else { None });
            (c1b, (if (!fv.is_none()) { fv } else { (if ((ix < 0) &&
                (!al_truthy(&(alw))) &&
                (!al_truthy(&(signed_p))) &&
                al_truthy(&(xct_meta_load_p(c1b, ab, orel, w)))) { xct_meta_av(v, orel) } else { v }) }))
        }
    }
}

/// Region-lookup base of an access [b + ix*scale + disp]: the base value itself, or, when the index register may hold a
/// pointer (a pointer difference in ix moves the address into its regions; a rewritten frame address adds "unk"), a
/// copy whose region set also holds the index's and whose object position is unknown.
pub fn xcb_access_base(base: Val, ixv: Val) -> Val {
    if (ixv.is_none() || xct_mem_rs(ixv).is_none()) {
        base
    } else {
        xct_with_po(
            xct_with_rs(
                base,
                xct_rs_union((if xct_rs(base).is_none() { xct_unk_rs() } else { xct_rs(base) }), xct_mem_rs(ixv)),
                None
            ),
            None
        )
    }
}

/// The 8-byte aligned stack slot offsets overlapping [off, off + w), in increasing order, or nil on invalid/overflow.
pub fn xcb_span(off: Val, w: Val) -> Vec<Val> {
    let end = xcb_fx_add(off, w);
    if (end.is_none() || (!al_truthy(&(fixnump(w)))) || (w <= 0)) {
        None
    } else {
        xcb_span_loop(al_wrap((off - (off & 7))), end, None)
    }
}

/// Aligned slot offsets from a below end (accumulated in reverse, returned in order), stopping before 61-bit wrap.
pub fn xcb_span_loop(a: i64, end: i64, acc: Vec<Val>) -> Vec<Val> {
    if (a >= end) {
        reverse(acc)
    } else {
        let na = xcb_fx_add(a, 8);
        if na.is_none() {
            reverse(cons(a, acc))
        } else {
            xcb_span_loop(na, end, cons(a, acc))
        }
    }
}

/// Value of a w-byte stack load at frame offset off: an aligned load within one active slot narrows that slot; any
/// other access joins the taint of every overlapped slot (inactive or caller-frame slots read as top). An unaligned
/// 8-byte load is unattributed; any other keeps the overlapped slots' region sets (xct-span-rs), so a 16- or 32-byte
/// reload of a spilled pointer to secret data still reaches it once a lane moves back to a general register.
pub fn xcb_stack_load(st: Val, sp: Val, off: Val, w: i64, signed_p: bool) -> Val {
    let span = xcb_span(off, w);
    if span.is_none() {
        xcb_narrow(xct_top(), w, signed_p)
    } else if (((off & 7) == 0) && (w <= 8)) {
        xcb_narrow(xcb_slot(st, sp, off), w, signed_p)
    } else {
        let s = xav_list_any_p(
            (|a: i64| -> bool {
                (!((xct_s(xcb_slot(st, sp, a))).is_none()))
            }),
            span
        );
        let rs = xav_list_fold(
            (|acc, a: i64| {
                xct_rs_union(acc, xct_mem_rs(xcb_slot(st, sp, a)))
            }),
            None,
            span
        );
        if (w == 8) {
            xct_mk(s, 0, 0, None, None, xct_unk_rs(), None)
        } else {
            xcb_narrow(xct_mk(s, 0, 0, None, None, xct_span_rs(rs, off), None), w, signed_p)
        }
    }
}

/// True when every region base may point into holds raw bytes/integers (strings, i64 vectors, string buffers).
pub fn xcb_raw_regions_p(c: XaiCfgMap, base: Val) -> bool {
    if (!xct_rs(base).is_none()) {
        xav_list_all_p(
            (|id: String| -> bool {
                xct_meta_kind_p(al_at(xct_rg_get(c, id), 3))
            }),
            map_keys(xct_rs(base))
        )
    } else {
        None
    }
}

/// True when index register ix holds a value proven non-negative (by value or a dominating unsigned bounds check).
pub fn xcb_idx_nn_p(st: Val, ix: i64) -> bool {
    if (ix >= 0) {
        al_or(
            xct_nn(xcb_reg(st, ix)),
            || {
                let vn = xcb_vn(st, ix);
                ((!vn.is_none()) && (al_at(st, 3)).contains_key(concat("nn", vn)))
            }
        )
    } else {
        None
    }
}

/// True when index register ix multiplied by byte scale sc provably stays non-negative without 64-bit signed wrap.
pub fn xcb_scaled_idx_nn_p(st: Val, ix: i64, sc: i64) -> bool {
    (if (ix >= 0) { xct_scaled_idx_nn_p(xcb_reg(st, ix), xcb_idx_nn_p(st, ix), sc) } else { None })
}

/// Store value v with width w bytes to [b + ix + disp] with unscaled index (scale 1): (values c st).
pub fn xcb_store(c: XaiCfgMap, st: Val, b: Val, ix: Val, disp: Val, w: i64, v: Val, idx: i64) -> Val {
    xcb_store_vn_sc(c, st, b, ix, 1, disp, w, v, None, idx)
}

/// Store value v with width w bytes to [b + ix*sc + disp] without a block-local VN: (values c st).
pub fn xcb_store_sc(c: XaiCfgMap, st: Val, b: Val, ix: Val, sc: i64, disp: Val, w: i64, v: Val, idx: i64) -> Val {
    xcb_store_vn_sc(c, st, b, ix, sc, disp, w, v, None, idx)
}

/// Store value v with width w bytes to [b + ix + disp] with unscaled index (scale 1) and optional VN: (values c st).
pub fn xcb_store_vn(c: XaiCfgMap, st: Val, b: Val, ix: Val, disp: Val, w: i64, v: Val, vn: Val, idx: i64) -> Val {
    xcb_store_vn_sc(c, st, b, ix, 1, disp, w, v, vn, idx)
}

/// Store value v with width w bytes to [b + ix*sc + disp], optionally recording block-local value number vn on an
/// aligned 8-byte private stack store of a pure public scalar: (values c st). Stack slots are tracked exactly; heap
/// stores join into every possibly aliased region, and unknown-offset TCB or unattributed stores widen every slot.
pub fn xcb_store_vn_sc(c: XaiCfgMap, st: Val, b: Val, ix: Val, sc: i64, disp: Val, w: i64, v: Val, vn: Val, idx: i64) -> Val {
    let merr = xcb_mem_op_err(c, b, ix, disp);
    if (!merr.is_none()) {
        (xct_viol(c, concat(xcb_where(c, idx), ": ", merr)), xcb_drop_sv(st))
    } else {
        let c1 = xcb_addr_check(c, st, b, ix, idx);
        let base = xcb_reg(st, b);
        let ixv = (if (ix >= 0) { xcb_reg(st, ix) } else { None });
        let so = xct_so(base);
        if ((!so.is_none()) && (ix < 0)) {
            let off = xcb_fx_add(so, disp);
            let end = (if off.is_none() { None } else { xcb_fx_add(off, w) });
            let serr = (if (off.is_none() || end.is_none()) { None } else { xcb_alloca_spill_err(c1, off, w) });
            if (off.is_none() || end.is_none()) {
                (xct_viol(c1, concat(xcb_where(c, idx), ": stack store offset overflow (fail closed)")), xcb_drop_sv(st))
            } else if (end > 0) {
                (xct_viol(c1, concat(xcb_where(c, idx), ": store into the caller frame (unmodeled, fail closed)")), xcb_drop_sv(st))
            } else if (!serr.is_none()) {
                (xct_viol(c1, concat(xcb_where(c, idx), ": ", serr)), xcb_drop_sv(st))
            } else {
                (c1, xcb_stack_store_vn(st, xcb_cur_sp(c, st), off, w, v, vn))
            }
        } else if ((!so.is_none()) || ((ix >= 0) && (!xct_so(ixv).is_none()))) {
            (xct_viol(c1, concat(xcb_where(c, idx), ": indexed stack store (unmodeled, fail closed)")), xcb_drop_sv(st))
        } else {
            let tc_p = al_or(xca_tc_p(base), || (if (ix >= 0) { xca_tc_p(ixv) } else { None }));
            let tco = (if (al_truthy(&(tc_p)) && (ix < 0)) { xca_tc_off(base, disp) } else { None });
            let c1b = (if al_truthy(&(tc_p)) { xcb_tc_store_check(c1, tco, w, v, xcb_where(c, idx)) } else { c1 });
            let ab = xcb_access_base(base, ixv);
            let ids0 = xct_base_ids(ab);
            let raw_orel = xct_objrel(ab, disp, (ix >= 0), xcb_scaled_idx_nn_p(st, ix, sc));
            let orel = xct_orel_w(raw_orel, w);
            let (oerr, alw) = xcb_alloca_access_check(c1b, ids0, ab, ix, ixv, sc, disp, raw_orel, w);
            let c1c = (if oerr.is_none() { c1b } else { xct_viol(c1b, concat(xcb_where(c, idx), ": ", oerr)) });
            let unk0 = if al_truthy(&(alw)) {
                alw
            } else {
                xav_list_any_p(
                    (|id: String| -> bool {
                        (id == "unk")
                    }),
                    ids0
                )
            };
            let tcu = (if al_truthy(&(tc_p)) { (tco.is_none() && (!al_truthy(&(unk0)))) } else { None });
            let ids1 = (if al_truthy(&(alw)) { xcb_alloca_all_ids(c1c, ids0) } else { ids0 });
            let ids = (if (al_truthy(&(tcu)) || al_truthy(&(alw))) { cons("unk", ids1) } else { ids1 });
            let sorel = (if al_truthy(&(alw)) { None } else { orel });
            let c2 = xct_heap_store(
                c1c,
                ids,
                sorel,
                (if ((ix < 0) && (!al_truthy(&(alw)))) { w } else { 0 }),
                v,
                xct_store_taint(c1c, v),
                (if (w == 8) { xct_fx(v) } else { None })
            );
            let c3 = (if (!tco.is_none()) { xcb_tc_gs_store(c2, tco, w, v) } else { c2 });
            let st1 = (if al_truthy(&(tc_p)) { xcb_tc_store_path(st, tco, w, v) } else { st });
            if (al_truthy(&(unk0)) || al_truthy(&(tcu))) {
                xcb_unk_store(c3, st1, v)
            } else {
                (c3, st1)
            }
        }
    }
}

/// A store through an unattributed pointer (which may be a stack pointer whose exact offset was lost) may alias
/// any stack slot or thread-context word: join its taint into every tracked slot of this frame, forget the
/// path-tracked thread-context words (xcb-drop-tc, "tcself" included), drop all block-local slot VNs, and record
/// sticky flags that every caller mirrors after each module call (xcb-after-call): "unkwr", "unkptr", and "unkst".
pub fn xcb_unk_store(c: XaiCfgMap, st: Val, v: Val) -> Val {
    let s = xct_store_taint(c, v);
    let ptr = ((!xct_rs(v).is_none()) || (!xct_so(v).is_none()));
    let d = xct_mk(s, 0, 0, None, None, (if al_truthy(&(ptr)) { xct_unk_rs() } else { None }), None);
    let st2 = xcb_drop_sv(xcb_drop_tc(xcb_taint_slots(st, xcb_cur_sp(c, st), d)));
    (xcb_sticky(xcb_sticky(xcb_sticky(c, "unkwr", true), "unkptr", ptr), "unkst", s), st2)
}

/// Set sticky context flag k when p holds, bumping "sver" the first time so the rounds rerun with it set.
pub fn xcb_sticky(c: XaiCfgMap, k: String, p: Val) -> XaiCfgMap {
    if (al_truthy(&(p)) && (!al_truthy(&(c.get(k))))) {
        map_put(map_put(c, k, true), "sver", al_wrap((al_map_get_or(c, "sver", 0) + 1)))
    } else {
        c
    }
}

/// Join d into every tracked active stack slot of st.
pub fn xcb_taint_slots(st: Val, sp: Val, d: Val) -> Val {
    xav_list_fold(
        (|acc, a: i64| {
            xcb_set_slot(acc, sp, a, xct_join(xcb_slot(acc, sp, a), d))
        }),
        st,
        map_keys(al_at(st, 2))
    )
}

/// Store w bytes of v at frame offset off into every overlapped active slot without a block-local value number.
pub fn xcb_stack_store(st: Val, sp: Val, off: Val, w: i64, v: Val) -> Val {
    xcb_stack_store_vn(st, sp, off, w, v, None)
}

/// Store w bytes of v at frame offset off into every overlapped active slot: an aligned 8-byte store replaces its slot
/// and records vn when pure/public, a wider full-slot store replaces with taint/regions, and a partial overwrite joins.
pub fn xcb_stack_store_vn(st: Val, sp: Val, off: Val, w: i64, v: Val, vn: Val) -> Val {
    let end = xcb_fx_add(off, w);
    let span = (if end.is_none() { None } else { xcb_span(off, w) });
    if (end.is_none() || span.is_none()) {
        xcb_drop_sv(xcb_kill_below_sp(st, None))
    } else if ((w == 8) && ((off & 7) == 0)) {
        xcb_set_slot_vn(st, sp, off, v, vn)
    } else {
        let d = xct_mk(xct_s(v), 0, 0, None, None, xct_span_rs(xct_mem_rs(v), off), None);
        xav_list_fold(
            (|acc, a: i64| {
                let a8 = xcb_fx_add(a, 8);
                if ((!a8.is_none()) && (a >= off) && (a8 <= end)) {
                    xcb_set_slot(acc, sp, a, d)
                } else {
                    xcb_set_slot(acc, sp, a, xct_join(xcb_slot(acc, sp, a), d))
                }
            }),
            st,
            span
        )
    }
}

/// Displacement operand of an indexed MIR form (optional trailing element).
pub fn xcb_idx_disp(ins: Vec<Val>) -> Val {
    if (xav_list_len(ins) > 4) {
        nth(4, ins)
    } else {
        0
    }
}

/// Fresh dynamic value number for the value defined at instruction idx.
pub fn xcb_fresh(idx: i64) -> String {
    concat("v", idx.to_string())
}

/// Exact stack offset of a stack pointer a plus immediate k (any sign or magnitude), which the 16-bit known-bits
/// domain alone cannot track; drops to unattributed on non-fixnum or 61-bit overflow, leaving non-stack values unchanged.
pub fn xcb_so_imm(r: Val, a: Val, k: Val) -> Val {
    let so = xct_so(a);
    if so.is_none() {
        r
    } else {
        let nso = xcb_fx_add(so, k);
        if nso.is_none() {
            xct_with_rs(r, xct_rs_add_unk(xct_rs(a)), None)
        } else {
            xct_with_rs(r, xct_rs(a), nso)
        }
    }
}

/// Register-register / register-immediate ALU op result and flags source: (values av src).
pub fn xcb_alu(op: i64, a: Val, b: Val) -> Val {
    if (op == 266) {
        (xct_and(xct_addsub(a, b, None), xct_const(4294967295)), None)
    } else if ((op == 23) || (op == 11)) {
        let r = xct_addsub(a, b, None);
        (r, xcb_arith_src(r))
    } else if ((op == 24) || (op == 12)) {
        let r = xct_addsub(a, b, true);
        (r, xcb_arith_src(r))
    } else if ((op == 26) || (op == 31)) {
        let r = xct_and(a, b);
        (r, xcb_logic_src(r))
    } else if ((op == 25) || (op == 32)) {
        let r = xct_or(a, b);
        (r, xcb_logic_src(r))
    } else if ((op == 27) || (op == 33)) {
        let r = xct_xor(a, b);
        (r, xcb_logic_src(r))
    } else {
        (xct_mul(a, b), None)
    }
}

/// ALU rr/ri forms (add/sub/and/or/xor/imul): dst op= src; zeroing idioms are public constants.
/// Enforces exact arity and x86-64 register/imm32 encodability and fails closed if add/sub rsp, reg overflows 61-bit stack coordinates.
pub fn xcb_step_alu(c: XaiCfgMap, st: Val, ins: Val, idx: i64) -> Val {
    let op = nth(0, ins);
    let al = xav_list_len(ins);
    let d = nth(1, ins);
    let ri = ((op == 11) || ((op == 12) || ((op == 31) || ((op == 32) || ((op == 33) || (op == 266))))));
    let s2 = nth(2, ins);
    if (!(al == 3)) {
        (xct_viol(c, concat(xcb_where(c, idx), ": malformed ALU operand arity (fail closed)")), st, 3, None)
    } else if (!al_truthy(&(xav_reg_ok_p(d)))) {
        (xct_viol(c, concat(xcb_where(c, idx), ": invalid destination register in ALU (fail closed)")), st, 3, None)
    } else if (al_truthy(&(ri)) && (!al_truthy(&(xav_i32_ok_p(s2))))) {
        (xct_viol(c, concat(xcb_where(c, idx), ": ALU immediate out of x86-64 i32 range (fail closed)")), st, 3, None)
    } else if ((!al_truthy(&(ri))) && (!al_truthy(&(xav_reg_ok_p(s2))))) {
        (xct_viol(c, concat(xcb_where(c, idx), ": invalid source register in ALU (fail closed)")), st, 3, None)
    } else {
        let same = ((!al_truthy(&(ri))) && (d == s2));
        let a = xcb_reg(st, d);
        let b = (if al_truthy(&(ri)) { xct_const(s2) } else { xcb_reg(st, s2) });
        if (al_truthy(&(same)) && ((op == 27) || (op == 24))) {
            (c, xcb_set_flags(xcb_set_vn(st, d, xct_const(0), xcb_fresh(idx)), None, vec!["eq"]), 0, None)
        } else {
            let (r0, src) = xcb_alu(op, a, b);
            let k = (if (op == 11) { s2 } else { (if (op == 12) { xcb_fx_sub(0, s2) } else { None }) });
            let r = (if k.is_none() { r0 } else { xcb_so_imm(xcb_imm_add(a, k), a, k) });
            let rsp_ovf = if (d == 4) {
                if xct_so(r).is_none() {
                    al_or(
                        if ((op == 23) || (op == 24)) {
                            (if (!xct_so(a).is_none()) { xct_known_p(b) } else { None })
                        } else {
                            None
                        },
                        || (if (op == 23) { (if (!xct_so(b).is_none()) { xct_known_p(a) } else { None }) } else { None })
                    )
                } else {
                    None
                }
            } else {
                None
            };
            let fs = if (op == 37) {
                al_or(al_at(xcb_flags(st), 0), || al_or(xct_s(a), || xct_s(b)))
            } else {
                al_or(xct_s(a), || xct_s(b))
            };
            let st2 = xcb_set_flags(xcb_off_vn(xcb_set_vn(st, d, r, xcb_fresh(idx)), xcb_vn(st, d), k, idx), fs, src);
            if al_truthy(&(rsp_ovf)) {
                (xct_viol(c, concat(xcb_where(c, idx), ": rsp arithmetic offset overflow (fail closed)")), st, 3, None)
            } else {
                (c, st2, 0, None)
            }
        }
    }
}

/// a + k for a constant k (subtracting -k when k is negative, so `xct-lb-sub` applies); guards non-fixnum and FX_MIN.
pub fn xcb_imm_add(a: Val, k: Val) -> Val {
    if (!al_truthy(&(fixnump(k)))) {
        xct_addsub(a, xct_const(k), None)
    } else if (k < 0) {
        let nk = xcb_fx_sub(0, k);
        if nk.is_none() {
            xct_addsub(a, xct_const(k), None)
        } else {
            xct_addsub(a, xct_const(nk), true)
        }
    } else {
        xct_addsub(a, xct_const(k), None)
    }
}

/// Record that the value number defined at instruction idx is src + k (block-local, for `xcb-sgn-refine`).
pub fn xcb_off_vn(st: Val, src: Val, k: Val, idx: i64) -> Val {
    if (src.is_none() || k.is_none()) {
        st
    } else {
        vec![
            al_at(st, 0),
            al_at(st, 1),
            al_at(st, 2),
            map_put(al_at(st, 3), concat("o", xcb_fresh(idx)), cons(src, k))
        ]
    }
}

/// Refinement of an edge on which the value with number vn is non-negative (sign bit clear): every scalar register
/// or active pure-public slot holding it becomes non-negative, and when vn = x - k (k > 0) every non-negative fixnum
/// holding x gets lower bound k (x < 2^60, so x - k cannot wrap and x - k >= 0 means x >= k).
pub fn xcb_sgn_refine(st: Val, sp: Val, vn: Val) -> Val {
    let o = (al_at(st, 3)).get(concat("o", vn.to_string()));
    let st1 = xcb_vn_map(st, sp, vn, (|v| {
        xct_with_nn(v)
    }));
    if (pairp(o) && (tail(o) < 0)) {
        xcb_vn_map(st1, sp, head(o), (|v| {
            if (al_truthy(&(xct_nn(v))) &&
                al_truthy(&(xct_fx(v))) &&
                (xct_lb(v).is_none() || (xct_lb(v) < al_wrap((0 - tail(o)))))) {
                map_put(v, 11, al_wrap((0 - tail(o))))
            } else {
                v
            }
        }))
    } else {
        st1
    }
}

/// Apply f to every scalar register and active block-local aligned pure-public-scalar stack slot holding value number vn.
pub fn xcb_vn_map(st: Val, sp: Val, vn: Val, f: Val) -> Val {
    if vn.is_none() {
        st
    } else {
        xav_list_fold(
            (|acc, k| -> Val {
                if (numberp(k) && ((al_at(acc, 3)).get(k) == vn)) {
                    let v = xcb_reg(acc, k);
                    if ((!xct_rs(v).is_none()) || (!xct_so(v).is_none())) {
                        acc
                    } else {
                        xcb_set_vn(acc, k, f(v), vn)
                    }
                } else if (stringp(k) && al_truthy(&(xav_str_starts_with_p(k, "sv")))) {
                    let e = (al_at(acc, 3)).get(k);
                    if (pairp(e) &&
                        (tail(e) == vn) &&
                        numberp(head(e)) &&
                        al_truthy(&(xcb_active_slot_p(sp, head(e))))) {
                        let v = xcb_slot(acc, sp, head(e));
                        if (al_truthy(&(xct_s(v))) || (!xct_rs(v).is_none()) || (!xct_so(v).is_none())) {
                            acc
                        } else {
                            xcb_set_slot_vn(acc, sp, head(e), f(v), vn)
                        }
                    } else {
                        acc
                    }
                } else {
                    acc
                }
            }),
            st,
            map_keys(al_at(st, 3))
        )
    }
}

/// Constant shifts (shl/shr/sar ri) with the block-local (sar (shl x 3) 3) == x identity.
pub fn xcb_step_shift_k(c: XaiCfgMap, st: Val, ins: Val, idx: i64) -> Val {
    let op = nth(0, ins);
    let d = nth(1, ins);
    let k0 = nth(2, ins);
    if ((!(xav_list_len(ins) == 3)) ||
        (!al_truthy(&(xav_reg_ok_p(d)))) ||
        (!al_truthy(&(fixnump(k0)))) ||
        (k0 < 0) ||
        (k0 > 63)) {
        (xct_viol(
            c,
            concat(xcb_where(c, idx), ": invalid register or shift immediate out of 0..63 (fail closed)")
        ), st, 3, None)
    } else {
        let k = (k0 & 63);
        let a = xcb_reg(st, d);
        let vn = xcb_vn(st, d);
        let r = (if (op == 34) { xct_shl_k(a, k) } else { (if (op == 35) { xct_shr_k(a, k, None) } else { xct_shr_k(a, k, true) }) });
        let orig = if ((op == 36) && (k == 3) && (!vn.is_none())) {
            (al_at(st, 3)).get(concat("h", vn.to_string()))
        } else {
            None
        };
        let nvn = (if orig.is_none() { xcb_fresh(idx) } else { orig });
        let st1 = xcb_set_vn(st, d, r, nvn);
        let st2 = if ((op == 34) && (k == 3) && al_truthy(&(xct_fx(a))) && (!vn.is_none())) {
            xcb_set_sh3(st1, nvn, vn)
        } else {
            st1
        };
        (c, (if (k == 0) { st2 } else { (if (k > 1) { xcb_set_flags(st2, al_or(al_at(xcb_flags(st), 0), || xct_s(a)), None) } else { xcb_set_flags(st2, xct_s(a), xcb_arith_src(r)) }) }), 0, None)
    }
}

/// Variable shifts by cl: a secret count is a sink; enforces exact arity and GPR 0..15.
pub fn xcb_step_shift_cl(c: XaiCfgMap, st: Val, ins: Val, idx: i64) -> Val {
    if (!((xav_list_len(ins) == 2) && al_truthy(&(xav_reg_ok_p(nth(1, ins)))))) {
        (xct_viol(c, concat(xcb_where(c, idx), ": invalid register in variable shift (fail closed)")), st, 3, None)
    } else {
        let d = nth(1, ins);
        let a = xcb_reg(st, d);
        let cnt = xcb_reg(st, 1);
        let c1 = if al_truthy(&(xct_s(cnt))) {
            xct_viol(c, concat(xcb_where(c, idx), ": secret variable shift count in cl"))
        } else {
            c
        };
        let r0 = xct_data(vec![a, cnt]);
        let r = (if ((nth(0, ins) == 67) && al_truthy(&(xct_fx(a)))) { map_put(r0, 4, true) } else { r0 });
        (c1, xcb_set_flags(xcb_set(st, d, r), al_or(al_at(xcb_flags(st), 0), || xct_s(r)), None), 0, None)
    }
}

/// cmp/test (rr and ri): flags only; enforces exact arity and x86-64 register/imm32 encodability.
pub fn xcb_step_cmp(c: XaiCfgMap, st: Val, ins: Val, idx: i64) -> Val {
    let op = nth(0, ins);
    let ri = ((op == 10) || (op == 13));
    let cmp_p = ((op == 10) || (op == 22));
    let r1 = nth(1, ins);
    let s2 = nth(2, ins);
    if (!(xav_list_len(ins) == 3)) {
        (xct_viol(c, concat(xcb_where(c, idx), ": malformed cmp/test operand arity (fail closed)")), st, 3, None)
    } else if (!al_truthy(&(xav_reg_ok_p(r1)))) {
        (xct_viol(c, concat(xcb_where(c, idx), ": invalid register in cmp/test (fail closed)")), st, 3, None)
    } else if (al_truthy(&(ri)) && (!al_truthy(&(xav_i32_ok_p(s2))))) {
        (xct_viol(c, concat(xcb_where(c, idx), ": cmp/test immediate out of x86-64 i32 range (fail closed)")), st, 3, None)
    } else if ((!al_truthy(&(ri))) && (!al_truthy(&(xav_reg_ok_p(s2))))) {
        (xct_viol(c, concat(xcb_where(c, idx), ": invalid second register in cmp/test (fail closed)")), st, 3, None)
    } else {
        let a = xcb_reg(st, r1);
        let b = (if al_truthy(&(ri)) { xct_const(s2) } else { xcb_reg(st, s2) });
        let va0 = xcb_vn(st, r1);
        let vb = (if al_truthy(&(ri)) { None } else { xcb_vn(st, s2) });
        let same = (((!al_truthy(&(ri))) && (r1 == s2)) || ((!va0.is_none()) && (va0 == vb)));
        let s = al_or(xct_s(a), || xct_s(b));
        let va = (if (al_truthy(&(cmp_p)) && va0.is_none()) { xcb_fresh(idx) } else { va0 });
        let st1 = (if (al_truthy(&(cmp_p)) && va0.is_none()) { xcb_set_vn(st, r1, a, va) } else { st });
        if al_truthy(&(cmp_p)) {
            (c, xcb_set_flags_xk(st1, s, xcb_cmp_src(a, b, same), cons(va, xcb_bnd(b)), xcb_small_k(b)), 0, None)
        } else if ((op == 28) && (r1 == s2) && (!va0.is_none())) {
            (c, xcb_set_flags_x(st, s, xcb_logic_src(a), cons(va0, "sgn")), 0, None)
        } else {
            (c, xcb_set_flags(st, s, xcb_logic_src((if al_truthy(&(same)) { a } else { xct_and(a, b) }))), 0, None)
        }
    }
}

/// Flag consumers that are constant time: adc/sbb (carry into dst), cmovcc (select), setcc (byte from flags). adc/sbb
/// and setcc keep their operands' region sets (xct-mem-rs); enforces exact arity, GPR 0..15 and canonical cc strings.
pub fn xcb_step_flag_use(c: XaiCfgMap, st: Val, ins: Val, idx: i64) -> Val {
    let op = nth(0, ins);
    let al = xav_list_len(ins);
    let fl = xcb_flags(st);
    let fs = al_at(fl, 0);
    if ((op == 29) || (op == 30)) {
        if (!((al == 3) &&
            al_truthy(&(xav_reg_ok_p(nth(1, ins)))) &&
            al_truthy(&(xav_reg_ok_p(nth(2, ins)))))) {
            (xct_viol(c, concat(xcb_where(c, idx), ": invalid register in adc/sbb (fail closed)")), st, 3, None)
        } else {
            let d = nth(1, ins);
            let same = (d == nth(2, ins));
            let s = if al_truthy(&(fs)) {
                fs
            } else {
                if (!(al_truthy(&(same)) && (op == 30))) {
                    al_or(xct_s(xcb_reg(st, d)), || xct_s(xcb_reg(st, nth(2, ins))))
                } else {
                    None
                }
            };
            let rs = if (al_truthy(&(same)) && (op == 30)) {
                None
            } else {
                xct_rs_union(xct_mem_rs(xcb_reg(st, d)), xct_mem_rs(xcb_reg(st, nth(2, ins))))
            };
            (c, xcb_set_flags(xcb_set(st, d, xct_mk(s, 0, 0, None, None, rs, None)), s, None), 0, None)
        }
    } else if (op == 76) {
        if (!((al == 4) &&
            al_truthy(&(xcb_cc_ok_p(nth(1, ins)))) &&
            al_truthy(&(xav_reg_ok_p(nth(2, ins)))) &&
            al_truthy(&(xav_reg_ok_p(nth(3, ins)))))) {
            (xct_viol(
                c,
                concat(xcb_where(c, idx), ": invalid condition code or register in cmovcc (fail closed)")
            ), st, 3, None)
        } else {
            let d = nth(2, ins);
            let dec = xcb_decide(nth(1, ins), al_at(fl, 1));
            let a = xcb_reg(st, d);
            let b = xcb_reg(st, nth(3, ins));
            (c, (if (dec == 1) { xcb_set(st, d, b) } else { (if (dec == 0) { st } else { {
                let j = xct_join(a, b);
                xcb_set(st, d, xct_with_s(j, al_or(xct_s(j), || fs)))
            } }) }), 0, None)
        }
    } else if (!((al == 3) && al_truthy(&(xcb_cc_ok_p(nth(1, ins)))) && al_truthy(&(xav_reg_ok_p(nth(2, ins)))))) {
        (xct_viol(
            c,
            concat(xcb_where(c, idx), ": invalid condition code or register in setcc (fail closed)")
        ), st, 3, None)
    } else {
        let d = nth(2, ins);
        let dec = xcb_decide(nth(1, ins), al_at(fl, 1));
        let old = xcb_reg(st, d);
        let bit = (if (dec < 0) { xct_mk(fs, 0, 0, None, None, None, None) } else { xct_const(dec) });
        let vn = xcb_fresh(idx);
        let st1 = xcb_set_vn(st, d, xct_mk(
            al_or(xct_s(old), || xct_s(bit)),
            (xct_kz(old) & 65280),
            (xct_ko(old) & 65280),
            None,
            None,
            xct_mem_rs(old),
            None
        ), vn);
        (c, vec![
            al_at(st1, 0),
            al_at(st1, 1),
            al_at(st1, 2),
            map_put(al_at(st1, 3), concat("lb", d.to_string()), cons(vn, bit))
        ], 0, None)
    }
}

/// mov/lea/movzx/movsx register forms. Enforces exact arity, GPR 0..15, immediate bounds and op 145 width 8/16/32.
/// A sign extension keeps its source's region set (xct-mem-rs), so a pointer reassembled from halves reaches its regions.
pub fn xcb_step_mov(c: XaiCfgMap, st: Val, ins: Val, idx: i64) -> Val {
    let op = nth(0, ins);
    let al = xav_list_len(ins);
    if (op == 1) {
        if (!((al == 3) &&
            al_truthy(&(xav_reg_ok_p(nth(1, ins)))) &&
            al_truthy(&(xav_reg_ok_p(nth(2, ins)))))) {
            (xct_viol(c, concat(xcb_where(c, idx), ": invalid register in mov (fail closed)")), st, 3, None)
        } else if ((nth(2, ins) == 12) && al_truthy(&(xct_hp_reg_p(xcb_reg(st, 12))))) {
            let (c2, st2) = xcb_hp_copy(c, st, nth(1, ins), 12, idx);
            (c2, st2, 0, None)
        } else {
            let d = nth(1, ins);
            let s = nth(2, ins);
            let v = xcb_reg(st, s);
            let vn0 = xcb_vn(st, s);
            let mint = if vn0.is_none() {
                if (!(d == s)) {
                    if (!(d == 4)) {
                        if (!(s == 4)) {
                            if (!al_truthy(&(xct_hp_reg_p(v)))) {
                                (if (!al_truthy(&(xct_s(v)))) { xct_scalar_p(v) } else { None })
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
            let vn = (if al_truthy(&(mint)) { xcb_fresh(idx) } else { vn0 });
            let st0 = (if al_truthy(&(mint)) { xcb_set_vn(st, s, v, vn) } else { st });
            (c, xcb_set_vn(st0, d, v, vn), 0, None)
        }
    } else if (op == 4) {
        if (!((al == 3) &&
            al_truthy(&(xav_reg_ok_p(nth(1, ins)))) &&
            numberp(nth(2, ins)) &&
            (!(f64p(nth(2, ins)))))) {
            (xct_viol(c, concat(xcb_where(c, idx), ": invalid register or immediate in mov-imm (fail closed)")), st, 3, None)
        } else {
            (c, xcb_set_vn(st, nth(1, ins), xct_const(nth(2, ins)), xcb_fresh(idx)), 0, None)
        }
    } else if (op == 56) {
        if (!((al == 3) &&
            al_truthy(&(xav_reg_ok_p(nth(1, ins)))) &&
            al_truthy(&(xav_reg_ok_p(nth(2, ins)))))) {
            (xct_viol(c, concat(xcb_where(c, idx), ": invalid register in mov32 (fail closed)")), st, 3, None)
        } else {
            (c, xcb_set(st, nth(1, ins), xct_zext(xcb_reg(st, nth(2, ins)), 32)), 0, None)
        }
    } else if (op == 163) {
        if (!((al == 3) &&
            al_truthy(&(xav_reg_ok_p(nth(1, ins)))) &&
            al_truthy(&(xav_reg_ok_p(nth(2, ins)))))) {
            (xct_viol(c, concat(xcb_where(c, idx), ": invalid register in xor32 (fail closed)")), st, 3, None)
        } else {
            (c, xcb_set_flags(xcb_set(st, nth(1, ins), if (nth(1, ins) == nth(2, ins)) {
                xct_const(0)
            } else {
                xct_zext(xct_xor(xcb_reg(st, nth(1, ins)), xcb_reg(st, nth(2, ins))), 32)
            }), if (!(nth(1, ins) == nth(2, ins))) {
                al_or(xct_s(xcb_reg(st, nth(1, ins))), || xct_s(xcb_reg(st, nth(2, ins))))
            } else {
                None
            }, None), 0, None)
        }
    } else if (op == 14) {
        let d = nth(1, ins);
        let b = nth(2, ins);
        let disp = nth(3, ins);
        if ((!(al == 4)) || (!al_truthy(&(xav_reg_ok_p(d)))) || (!al_truthy(&(xav_reg_ok_p(b))))) {
            (xct_viol(c, concat(xcb_where(c, idx), ": invalid register in lea (fail closed)")), st, 3, None)
        } else if (!al_truthy(&(xav_i32_ok_p(disp)))) {
            (xct_viol(c, concat(xcb_where(c, idx), ": lea displacement out of x86-64 i32 range (fail closed)")), st, 3, None)
        } else {
            let a = xcb_reg(st, b);
            let (c2, alv) = (if (d == 4) { (c, None) } else { xcb_try_alloca_mat(c, a, disp) });
            if (!alv.is_none()) {
                (c2, xcb_set_vn(st, d, alv, xcb_fresh(idx)), 0, None)
            } else {
                let r = xcb_so_imm(xcb_imm_add(a, disp), a, disp);
                if ((d == 4) && (!xct_so(a).is_none()) && xct_so(r).is_none()) {
                    (xct_viol(c, concat(xcb_where(c, idx), ": rsp lea offset overflow (fail closed)")), st, 3, None)
                } else {
                    (c, xcb_off_vn(xcb_set_vn(st, d, r, xcb_fresh(idx)), xcb_vn(st, b), disp, idx), 0, None)
                }
            }
        }
    } else if (op == 148) {
        let d = nth(1, ins);
        let b = nth(2, ins);
        let ix = nth(3, ins);
        let sc = nth(4, ins);
        let disp = nth(5, ins);
        if ((!(al == 6)) ||
            (!al_truthy(&(xav_reg_ok_p(d)))) ||
            (!al_truthy(&(xav_reg_ok_p(b)))) ||
            (!al_truthy(&(xav_reg_ok_p(ix))))) {
            (xct_viol(c, concat(xcb_where(c, idx), ": invalid register in indexed lea (fail closed)")), st, 3, None)
        } else if (ix == 4) {
            (xct_viol(c, concat(xcb_where(c, idx), ": rsp cannot be an x86-64 SIB index in lea (fail closed)")), st, 3, None)
        } else if (!(al_truthy(&(fixnump(sc))) && (sc >= 0) && (sc <= 3))) {
            (xct_viol(c, concat(xcb_where(c, idx), ": invalid SIB scale in indexed lea (fail closed)")), st, 3, None)
        } else if (!al_truthy(&(xav_i32_ok_p(disp)))) {
            (xct_viol(
                c,
                concat(xcb_where(c, idx), ": indexed lea displacement out of x86-64 i32 range (fail closed)")
            ), st, 3, None)
        } else {
            let bv = xcb_reg(st, b);
            let ixr0 = xcb_reg(st, ix);
            let ixr = if (al_truthy(&(xcb_idx_nn_p(st, ix))) && al_truthy(&(xct_scalar_p(ixr0)))) {
                xct_with_nn(ixr0)
            } else {
                ixr0
            };
            let ixv = xct_shl_k(ixr, sc);
            let dv = xct_const(disp);
            let s1 = xct_addsub(bv, ixv, None);
            let sum_2 = xct_addsub(s1, dv, None);
            let rsp_ovf = if (d == 4) {
                if xct_so(sum_2).is_none() {
                    if al_truthy(&(xct_known_p(dv))) {
                        al_or(
                            (if (!xct_so(bv).is_none()) { xct_known_p(ixv) } else { None }),
                            || (if (!xct_so(ixv).is_none()) { xct_known_p(bv) } else { None })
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
            if al_truthy(&(rsp_ovf)) {
                (xct_viol(c, concat(xcb_where(c, idx), ": rsp lea offset overflow (fail closed)")), st, 3, None)
            } else {
                (c, xcb_set(st, d, xct_with_rs(sum_2, xct_rs_union(xct_rs(bv), xct_rs(sum_2)), xct_so(sum_2))), 0, None)
            }
        }
    } else if (op == 141) {
        if (!((al == 2) && al_truthy(&(xav_reg_ok_p(nth(1, ins)))))) {
            (xct_viol(c, concat(xcb_where(c, idx), ": invalid register in movzx8 (fail closed)")), st, 3, None)
        } else {
            (c, xcb_set(st, nth(1, ins), xcb_movzx8(st, nth(1, ins))), 0, None)
        }
    } else if (op == 145) {
        let w = nth(1, ins);
        if (!((al == 4) &&
            al_truthy(&(fixnump(w))) &&
            ((w == 8) || (w == 16) || (w == 32)) &&
            al_truthy(&(xav_reg_ok_p(nth(2, ins)))) &&
            al_truthy(&(xav_reg_ok_p(nth(3, ins)))))) {
            (xct_viol(c, concat(xcb_where(c, idx), ": invalid width or register in movsx (fail closed)")), st, 3, None)
        } else {
            let a = xcb_reg(st, nth(3, ins));
            (c, xcb_set(st, nth(2, ins), xct_mk(xct_s(a), 0, 0, None, (w <= 32), xct_mem_rs(a), None)), 0, None)
        }
    } else {
        (xct_viol(
            c,
            concat(xcb_where(c, idx), ": unmodeled mov MIR opcode ", op.to_string(), " (fail closed)")
        ), st, 3, None)
    }
}

/// Copy of the pinned heap pointer hp into register d (x86-64 r12, AArch64 x27): (values c st). A copy of a fresh hp
/// starts a field-tracked bump object (xct-hp-copy) and leaves hp stale, recording hp's value number under "hpc" for
/// the bump that moves hp past the object (xcb-hp-fresh-norm); a copy of a stale hp is a plain untracked pointer into
/// "hp", since a second copy of one value would otherwise become a second object over the same words. The copy's own
/// value number is never recorded: anything derived from it lies in its own region, so it is never an hp value.
pub fn xcb_hp_copy(c: XaiCfgMap, st: Val, d: i64, hp: i64, idx: i64) -> Val {
    let v = xcb_reg(st, hp);
    let vn = xcb_vn(st, hp);
    if (!al_truthy(&(xct_hp_fresh_p(v)))) {
        (c, xcb_set_vn(st, d, xct_with_po(v, None), vn))
    } else {
        let (c2, av) = xct_hp_copy(c, idx);
        let st1 = xcb_set_vn(xcb_set_vn(st, d, av, xcb_fresh(idx)), hp, xct_with_po(v, None), vn);
        (c2, vec![al_at(st1, 0), al_at(st1, 1), al_at(st1, 2), map_put(al_at(st1, 3), "hpc", vn)])
    }
}

/// Freshness of the pinned heap pointer after step `ins` at idx from st0 to st (nil when control left): a new hp value
/// h + k (k > 0, an "o" value-number record) of the copied value "hpc" or of the previous fresh value is fresh again
/// and retires "hpc", as every earlier object lies below it; any other new hp value is stale, so no later copy of it is
/// field-tracked. A direct call keeps the callee's exit value, whose own steps were judged the same way; an hp value
/// left without a value number (a call clears the block-local map) gets "c<idx>", so a later bump is still recognized.
pub fn xcb_hp_fresh_norm(c: XaiCfgMap, st0: Val, st: Val, ins: Val, idx: i64) -> Val {
    let a64_p = (c.get("arch") == "a64");
    let hp = (if al_truthy(&(a64_p)) { 27 } else { 12 });
    let v0 = (al_at(st0, 0)).get(hp);
    let v = (if st.is_none() { None } else { (al_at(st, 0)).get(hp) });
    if (v.is_none() || (!al_truthy(&(xct_hp_reg_p(v))))) {
        st
    } else if al_truthy(&((if al_truthy(&(a64_p)) { al_eq(head(ins), sym("bl")) } else { (head(ins) == 9) }))) {
        let st2 = xcb_set_vn(st, hp, v, concat("c", idx.to_string()));
        vec![al_at(st2, 0), al_at(st2, 1), al_at(st2, 2), map_del(al_at(st2, 3), "hpc")]
    } else if al_eq(v, v0) {
        if (xcb_vn(st, hp)).is_none() {
            xcb_set_vn(st, hp, v, concat("c", idx.to_string()))
        } else {
            st
        }
    } else {
        let vn = xcb_vn(st, hp);
        let o = (if vn.is_none() { None } else { (al_at(st, 3)).get(concat("o", vn.to_string())) });
        let src = (if (pairp(o) && (tail(o) > 0)) { head(o) } else { None });
        let fresh = if (!src.is_none()) {
            if (src == (al_at(st, 3)).get("hpc")) {
                true
            } else {
                if (!v0.is_none()) {
                    (if al_truthy(&(xct_hp_fresh_p(v0))) { (src == xcb_vn(st0, hp)) } else { None })
                } else {
                    None
                }
            }
        } else {
            None
        };
        let st2 = xcb_set_vn(st, hp, xct_with_po(v, (if al_truthy(&(fresh)) { 0 } else { None })), (if vn.is_none() { concat("c", idx.to_string()) } else { vn }));
        if al_truthy(&(fresh)) {
            vec![al_at(st2, 0), al_at(st2, 1), al_at(st2, 2), map_del(al_at(st2, 3), "hpc")]
        } else {
            st2
        }
    }
}

/// movzx r32, r8 of register d: when the low byte is still the setcc result recorded for d's current value number,
/// the result is exactly that 0/1 bit (the stale upper bits and their taint are discarded), else a zero extension.
pub fn xcb_movzx8(st: Val, d: i64) -> Val {
    let e = (al_at(st, 3)).get(concat("lb", d.to_string()));
    if (pairp(e) && (!((xcb_vn(st, d)).is_none())) && (head(e) == xcb_vn(st, d))) {
        xct_zext(tail(e), 1)
    } else {
        xct_zext(xcb_reg(st, d), 8)
    }
}

/// Unary and multiply/divide forms: neg, not, mul, imul, div, idiv, div-r32, cqo, popcnt/bsf/bsr, ror32, bswap32, imul-rri.
/// neg and not keep their operand's region set; enforces exact arity and GPR 0..15 fail closed.
pub fn xcb_step_unary(c: XaiCfgMap, st: Val, ins: Val, idx: i64) -> Val {
    let op = nth(0, ins);
    let al = xav_list_len(ins);
    if (op == 52) {
        if (!(al == 1)) {
            (xct_viol(c, concat(xcb_where(c, idx), ": malformed cqo arity (fail closed)")), st, 3, None)
        } else {
            (c, xcb_set(st, 2, xct_mk(xct_s(xcb_reg(st, 0)), 0, 0, None, true, None, None)), 0, None)
        }
    } else if ((op == 61) ||
        (op == 62) ||
        (op == 63) ||
        (op == 64) ||
        (op == 65) ||
        (op == 66) ||
        (op == 238)) {
        if (!((al == 2) && al_truthy(&(xav_reg_ok_p(nth(1, ins)))))) {
            (xct_viol(
                c,
                concat(xcb_where(c, idx), ": invalid register in unary/mul/div op ", op.to_string(), " (fail closed)")
            ), st, 3, None)
        } else if (op == 62) {
            (c, xcb_set(st, nth(1, ins), xct_not(xcb_reg(st, nth(1, ins)))), 0, None)
        } else if (op == 61) {
            let a = xcb_reg(st, nth(1, ins));
            (c, xcb_set_flags(xcb_set(st, nth(1, ins), xct_mk(xct_s(a), xct_lomask(xct_tz(a, 0)), 0, None, None, xct_mem_rs(a), None)), xct_s(a), None), 0, None)
        } else if ((op == 63) || (op == 64)) {
            let a = xcb_reg(st, 0);
            let b = xcb_reg(st, nth(1, ins));
            let lo = xct_mul(a, b);
            let hi = xct_data(vec![a, b]);
            (c, xcb_set_flags(xcb_set(xcb_set(st, 0, lo), 2, hi), al_or(al_at(xcb_flags(st), 0), || xct_s(hi)), None), 0, None)
        } else {
            let avs = vec![xcb_reg(st, 0), xcb_reg(st, 2), xcb_reg(st, nth(1, ins))];
            let r0 = xct_data(avs);
            let r = (if (op == 238) { xct_zext(r0, 32) } else { r0 });
            let nm = (if (op == 65) { "div" } else { (if (op == 66) { "idiv" } else { "div-r32" }) });
            let c1 = if al_truthy(&(xct_s(r))) {
                xct_viol(c, concat(xcb_where(c, idx), ": secret operand to variable-latency ", nm))
            } else {
                c
            };
            (c1, xcb_set_flags(xcb_set(xcb_set(st, 0, r), 2, r), al_or(al_at(xcb_flags(st), 0), || xct_s(r)), None), 0, None)
        }
    } else if (op == 77) {
        let d = nth(1, ins);
        let s = nth(2, ins);
        let imm = nth(3, ins);
        if ((!(al == 4)) ||
            (!al_truthy(&(xav_reg_ok_p(d)))) ||
            (!al_truthy(&(xav_reg_ok_p(s)))) ||
            (!al_truthy(&(xav_i32_ok_p(imm))))) {
            (xct_viol(c, concat(xcb_where(c, idx), ": imul-rri operand out of x86-64 i32 range (fail closed)")), st, 3, None)
        } else {
            let a = xcb_reg(st, s);
            let no_ovf = (if al_truthy(&(xct_fx(a))) { ((imm >= 0) && (imm <= 8)) } else { None });
            let res = (if (imm == 8) { xct_shl_k(a, 3) } else { xct_mul(a, xct_const(imm)) });
            (c, xcb_set_flags(xcb_set(st, d, res), al_or(al_at(xcb_flags(st), 0), || xct_s(a)), (if al_truthy(&(no_ovf)) { vec!["no-ovf"] } else { (if (!al_truthy(&(xct_s(a)))) { vec!["pub-o"] } else { None }) })), 0, None)
        }
    } else if ((op == 69) || (op == 78) || (op == 189) || (op == 139)) {
        if (!((al == 3) &&
            al_truthy(&(xav_reg_ok_p(nth(1, ins)))) &&
            al_truthy(&(xav_reg_ok_p(nth(2, ins)))))) {
            (xct_viol(
                c,
                concat(xcb_where(c, idx), ": invalid register in bit-scan/popcnt op ", op.to_string(), " (fail closed)")
            ), st, 3, None)
        } else {
            let a = xcb_reg(st, nth(2, ins));
            if (op == 69) {
                (c, xcb_set_flags(xcb_set(st, nth(1, ins), xct_mk(xct_s(a), 65408, 0, true, true, None, None)), xct_s(a), None), 0, None)
            } else {
                let old = xcb_reg(st, nth(1, ins));
                let r = if (xct_ko(a) == 0) {
                    xct_join(old, xct_mk(xct_s(a), 65408, 0, true, true, None, None))
                } else {
                    xct_mk(xct_s(a), 65408, 0, true, true, None, None)
                };
                (c, xcb_set_flags(xcb_set(st, nth(1, ins), xct_with_s(r, al_or(xct_s(r), || xct_s(a)))), al_or(al_at(xcb_flags(st), 0), || xct_s(a)), None), 0, None)
            }
        }
    } else {
        xcb_step_rot(c, st, ins, idx)
    }
}

/// ror r32, imm (137) changes only CF/OF (nothing when the count is 0), bswap32 (138) and bswap64 (207) change no flags;
/// only 32-bit zero-extending forms (137/138) are guaranteed to stay in signed 61-bit fixnum range (fx = t). The result
/// keeps the operand's region set (xct-mem-rs): two bswap64 are the pointer again.
pub fn xcb_step_rot(c: XaiCfgMap, st: Val, ins: Val, idx: i64) -> Val {
    let op = nth(0, ins);
    let al = xav_list_len(ins);
    let d = nth(1, ins);
    let bsw = ((op == 138) || (op == 207));
    let cnt = (if al_truthy(&(bsw)) { 0 } else { nth(2, ins) });
    if ((!(al == (if al_truthy(&(bsw)) { 2 } else { 3 }))) ||
        (!al_truthy(&(xav_reg_ok_p(d)))) ||
        (!al_truthy(&(fixnump(cnt)))) ||
        (cnt < 0) ||
        (cnt > 31)) {
        (xct_viol(
            c,
            concat(xcb_where(c, idx), ": invalid register or rotate immediate out of 0..31 (fail closed)")
        ), st, 3, None)
    } else {
        let a = xcb_reg(st, d);
        let st1 = xcb_set(st, d, xct_mk(xct_s(a), 0, 0, None, (!(op == 207)), xct_mem_rs(a), None));
        if (al_truthy(&(bsw)) || ((cnt & 31) == 0)) {
            (c, st1, 0, None)
        } else {
            (c, xcb_set_flags(st1, al_or(al_at(xcb_flags(st), 0), || xct_s(a)), None), 0, None)
        }
    }
}

/// Memory load/store forms (64/32/16/8-bit, indexed, XMM/YMM) and push/pop; enforces exact arity and GPR/XMM separation.
pub fn xcb_step_mem(c: XaiCfgMap, st: Val, ins: Val, idx: i64) -> Val {
    let op = nth(0, ins);
    let al = xav_list_len(ins);
    if ((op == 2) || (op == 38) || (op == 135) || (op == 143) || (op == 245) || (op == 261)) {
        if (!(al == 4)) {
            (xct_viol(c, concat(xcb_where(c, idx), ": malformed GPR load arity (fail closed)")), st, 3, None)
        } else {
            let w = (if (op == 2) { 8 } else { (if (op == 38) { 1 } else { (if ((op == 135) || (op == 261)) { 4 } else { 2 }) }) });
            xcb_ld_gpr(c, st, idx, nth(1, ins), nth(2, ins), -1, nth(3, ins), w, ((op == 143) || (op == 261)))
        }
    } else if ((op == 40) ||
        (op == 246) ||
        (op == 42) ||
        (op == 247) ||
        (op == 44) ||
        (op == 187) ||
        (op == 120)) {
        if (!((al == 4) || (al == 5))) {
            (xct_viol(c, concat(xcb_where(c, idx), ": malformed indexed GPR load arity (fail closed)")), st, 3, None)
        } else {
            let sc = (if ((op == 42) || (op == 120)) { 4 } else { (if (op == 44) { 8 } else { 1 }) });
            let w = (if (op == 40) { 1 } else { (if (op == 246) { 2 } else { (if ((op == 44) || (op == 187)) { 8 } else { 4 }) }) });
            xcb_ld_gpr_sc(c, st, idx, nth(1, ins), nth(2, ins), nth(3, ins), sc, xcb_idx_disp(ins), w, (op == 120))
        }
    } else if ((op == 196) || (op == 197)) {
        let sc = nth(5, ins);
        if (!(al == 6)) {
            (xct_viol(c, concat(xcb_where(c, idx), ": malformed SSE SIB load arity (fail closed)")), st, 3, None)
        } else if (!(al_truthy(&(fixnump(sc))) && (sc >= 0) && (sc <= 3))) {
            (xct_viol(c, concat(xcb_where(c, idx), ": invalid SIB scale in SSE load (fail closed)")), st, 3, None)
        } else {
            xcb_ld_xmm_sc(c, st, idx, nth(1, ins), nth(2, ins), nth(3, ins), al_wrap((1 << (sc & 63))), nth(4, ins), (if (op == 196) { 8 } else { 4 }), None, None)
        }
    } else if (op == 210) {
        let sc = nth(5, ins);
        let kd = nth(6, ins);
        if (!(al == 7)) {
            (xct_viol(c, concat(xcb_where(c, idx), ": malformed vector SIB load arity (fail closed)")), st, 3, None)
        } else if (!(al_truthy(&(fixnump(sc))) &&
            (sc >= 0) &&
            (sc <= 3) &&
            al_truthy(&(fixnump(kd))) &&
            (kd >= 0) &&
            (kd <= 3))) {
            (xct_viol(c, concat(xcb_where(c, idx), ": invalid SIB scale or kind in vector load (fail closed)")), st, 3, None)
        } else {
            xcb_ld_xmm_sc(c, st, idx, nth(1, ins), nth(2, ins), nth(3, ins), al_wrap((1 << (sc & 63))), nth(4, ins), xav_vsib_width(ins), None, (kd >= 2))
        }
    } else if (op == 211) {
        let sc = nth(5, ins);
        let kd = nth(6, ins);
        if (!((al == 7) &&
            al_truthy(&(fixnump(sc))) &&
            (sc >= 0) &&
            (sc <= 3) &&
            al_truthy(&(fixnump(kd))) &&
            (kd >= 0) &&
            (kd <= 3))) {
            (xct_viol(c, concat(xcb_where(c, idx), ": invalid SIB scale or kind in vector store (fail closed)")), xcb_drop_sv(st), 3, None)
        } else {
            xcb_st_xmm_sc(c, st, idx, nth(1, ins), nth(2, ins), al_wrap((1 << (sc & 63))), nth(4, ins), xav_vsib_width(ins), nth(3, ins))
        }
    } else if al_truthy(&(xcb_xmm_load_w(op))) {
        xcb_ld_x(c, st, ins, idx)
    } else if (op == 3) {
        if (!(al == 4)) {
            (xct_viol(c, concat(xcb_where(c, idx), ": malformed GPR store arity (fail closed)")), xcb_drop_sv(st), 3, None)
        } else {
            xcb_st_reg(c, st, idx, nth(1, ins), nth(2, ins), nth(3, ins))
        }
    } else if ((op == 39) || (op == 136) || (op == 144)) {
        if (!(al == 4)) {
            (xct_viol(c, concat(xcb_where(c, idx), ": malformed GPR store arity (fail closed)")), xcb_drop_sv(st), 3, None)
        } else {
            xcb_st_gpr(c, st, idx, nth(1, ins), -1, nth(2, ins), (if (op == 39) { 1 } else { (if (op == 136) { 4 } else { 2 }) }), nth(3, ins))
        }
    } else if (op == 142) {
        if ((!(al == 4)) || (!(al_truthy(&(xav_i32_ok_p(nth(3, ins))))))) {
            (xct_viol(c, concat(xcb_where(c, idx), ": mov-mi64 immediate out of x86-64 i32 range (fail closed)")), st, 3, None)
        } else {
            xcb_st(c, st, idx, nth(1, ins), -1, nth(2, ins), 8, xct_const(nth(3, ins)))
        }
    } else if ((op == 41) || (op == 43) || (op == 248) || (op == 45) || (op == 188)) {
        if (!((al == 4) || (al == 5))) {
            (xct_viol(c, concat(xcb_where(c, idx), ": malformed indexed GPR store arity (fail closed)")), xcb_drop_sv(st), 3, None)
        } else {
            let sc = (if (op == 43) { 4 } else { (if (op == 45) { 8 } else { 1 }) });
            let w = (if (op == 41) { 1 } else { (if ((op == 43) || (op == 248)) { 4 } else { 8 }) });
            xcb_st_gpr_sc(c, st, idx, nth(1, ins), nth(2, ins), sc, xcb_idx_disp(ins), w, nth(3, ins))
        }
    } else if al_truthy(&(xcb_xmm_store_w(op))) {
        if (!(al == 4)) {
            (xct_viol(c, concat(xcb_where(c, idx), ": malformed XMM/YMM store arity (fail closed)")), xcb_drop_sv(st), 3, None)
        } else {
            xcb_st_xmm(c, st, idx, nth(1, ins), -1, nth(2, ins), xcb_xmm_store_w(op), nth(3, ins))
        }
    } else if (op == 190) {
        xcb_step_rmw(c, st, ins, idx)
    } else {
        xcb_step_stack(c, st, ins, idx)
    }
}

/// `alu qword [base+idx+disp], src` (190): the loaded word combined with src by the ALU op (nth 5, only the
/// add/sub/or/and/xor arms 23..27 of xcb-alu, else fail closed) is stored back; the flags take both operands' taint.
pub fn xcb_step_rmw(c: XaiCfgMap, st: Val, ins: Val, idx: i64) -> Val {
    if (!(xav_list_len(ins) == 6)) {
        (xct_viol(c, concat(xcb_where(c, idx), ": malformed read-modify-write arity (fail closed)")), st, 3, None)
    } else if (!(al_truthy(&(fixnump(nth(5, ins)))) && (nth(5, ins) >= 23) && (nth(5, ins) <= 27))) {
        (xct_viol(
            c,
            concat(xcb_where(c, idx), ": read-modify-write ALU field outside add/sub/or/and/xor (fail closed)")
        ), st, 3, None)
    } else if (!(al_truthy(&(xav_reg_ok_p(nth(3, ins)))))) {
        (xct_viol(
            c,
            concat(xcb_where(c, idx), ": invalid source register in read-modify-write (fail closed)")
        ), st, 3, None)
    } else {
        let (c2, av) = xcb_load(c, st, nth(1, ins), nth(2, ins), nth(4, ins), 8, None, idx);
        let b = xcb_reg(st, nth(3, ins));
        let (r, src) = xcb_alu(nth(5, ins), av, b);
        let (c3, st3) = xcb_store(c2, st, nth(1, ins), nth(2, ins), nth(4, ins), 8, r, idx);
        (c3, xcb_set_flags(st3, al_or(xct_s(av), || xct_s(b)), src), 0, None)
    }
}

/// Byte width of an XMM/YMM load opcode, or nil when op is not one.
pub fn xcb_xmm_load_w(op: i64) -> Val {
    if ((op == 81) || (op == 97) || (op == 134) || (op == 171)) {
        16
    } else if ((op == 106) || (op == 121) || (op == 127)) {
        32
    } else if ((op == 114) || (op == 126)) {
        4
    } else if ((op == 95) || (op == 111)) {
        8
    } else {
        None
    }
}

/// True when XMM/YMM load opcode op is a VEX 256-bit load (writes full ymm; legacy non-VEX SSE loads preserve ymm[255:128]).
pub fn xcb_xmm_load_vex256_p(op: i64) -> bool {
    (
        (op == 106) ||
        ((op == 111) || ((op == 121) || ((op == 126) || ((op == 127) || ((op == 134) || (op == 171))))))
    )
}

/// Byte width of an XMM/YMM store opcode, or nil when op is not one.
pub fn xcb_xmm_store_w(op: i64) -> Val {
    if (op == 96) {
        8
    } else if (op == 115) {
        4
    } else if ((op == 98) || (op == 151)) {
        16
    } else if ((op == 107) || (op == 122) || (op == 128)) {
        32
    } else {
        None
    }
}

/// XMM/YMM load (dst xmm, base, disp) with its true width; vcvtps2pd from memory is a floating-point sink.
/// Legacy non-VEX SSE loads (81, 95, 97, 114) preserve ymm[255:128]; VEX 256-bit loads overwrite both lanes.
pub fn xcb_ld_x(c: XaiCfgMap, st: Val, ins: Val, idx: i64) -> Val {
    let op = nth(0, ins);
    if (!(xav_list_len(ins) == 4)) {
        (xct_viol(c, concat(xcb_where(c, idx), ": malformed XMM/YMM load arity (fail closed)")), st, 3, None)
    } else {
        let (c2, st2, ctl, tgt) = xcb_ld_xmm_sc(c, st, idx, nth(1, ins), nth(2, ins), -1, 1, nth(3, ins), xcb_xmm_load_w(op), None, xcb_xmm_load_vex256_p(op));
        if ((op == 134) && (!(ctl == 3)) && al_truthy(&(xct_s(xcb_reg(st2, al_wrap((16 + nth(1, ins)))))))) {
            (xct_viol(c2, concat(xcb_where(c, idx), ": secret operand to floating-point MIR opcode 134")), st2, ctl, tgt)
        } else {
            (c2, st2, ctl, tgt)
        }
    }
}

/// GPR load helper (scale 1): writes the loaded value into GPR dst (0..15).
pub fn xcb_ld_gpr(c: XaiCfgMap, st: Val, idx: i64, dst: Val, b: Val, ix: Val, disp: Val, w: i64, signed_p: bool) -> Val {
    xcb_ld_gpr_sc(c, st, idx, dst, b, ix, 1, disp, w, signed_p)
}

/// Bind `vn` (or an existing block-local VN) for an aligned 8-byte active stack-slot load into GPR `dst`, so
/// subsequent `cmp dst, bound; jcc` refines BOTH `dst` and the spilled slot while keeping pair-load VNs distinct.
pub fn xcb_bind_stack_ld_vn(c: XaiCfgMap, st: Val, dst: Val, b: Val, ix: Val, disp: Val, w: i64, av: Val, vn: String) -> Val {
    let so = (if ((w == 8) && (ix < 0)) { xct_so(xcb_reg(st, b)) } else { None });
    let off = (if so.is_none() { None } else { xcb_fx_add(so, disp) });
    let sp = (if off.is_none() { None } else { xcb_cur_sp(c, st) });
    if ((!off.is_none()) &&
        ((off & 7) == 0) &&
        al_truthy(&(xcb_active_slot_p(sp, off))) &&
        (!al_truthy(&(xct_s(av)))) &&
        xct_rs(av).is_none() &&
        xct_so(av).is_none()) {
        let ex = (al_at(st, 3)).get(concat("sv", off.to_string()));
        if (pairp(ex) && (!tail(ex).is_none())) {
            xcb_set_vn(st, dst, av, tail(ex))
        } else {
            xcb_set_vn(xcb_set_slot_vn(st, sp, off, av, vn), dst, av, vn)
        }
    } else {
        xcb_set_vn(st, dst, av, vn)
    }
}

/// Scaled GPR load helper: writes the loaded value from [b + ix*sc + disp] into GPR dst (0..15).
/// Marks jump-table target provenance when loading an 8-byte in-range entry with disp 0 from an audited xjtbl base.
pub fn xcb_ld_gpr_sc(c: XaiCfgMap, st: Val, idx: i64, dst: Val, b: Val, ix: Val, sc: i64, disp: Val, w: i64, signed_p: bool) -> Val {
    if (!al_truthy(&(xav_reg_ok_p(dst)))) {
        (xct_viol(c, concat(xcb_where(c, idx), ": invalid destination GPR register in load (fail closed)")), st, 3, None)
    } else {
        let jtlbl = if ((sc == 8) &&
                (w == 8) &&
                (!al_truthy(&(signed_p))) &&
                (ix >= 0) &&
                (disp == 0) &&
                al_truthy(&(xav_reg_ok_p(b))) &&
                al_truthy(&(xav_reg_ok_p(ix)))) {
            xcb_jtbl_load_lbl(c, st, b, ix)
        } else {
            None
        };
        let (c2, av) = xcb_load_sc(c, st, b, ix, sc, disp, w, signed_p, idx);
        let st1 = xcb_bind_stack_ld_vn(c2, st, dst, b, ix, disp, w, av, xcb_fresh(idx));
        (c2, (if jtlbl.is_none() { st1 } else { xcb_mark_jtt(st1, dst, jtlbl) }), 0, None)
    }
}

/// Scaled XMM/YMM load helper: writes into regs[16+xdst] (xdst in 0..15); updates yh[xdst] on VEX.256 or preserves it on legacy SSE.
pub fn xcb_ld_xmm_sc(c: XaiCfgMap, st: Val, idx: i64, xdst: Val, b: Val, ix: Val, sc: i64, disp: Val, w: i64, signed_p: bool, vex256_p: bool) -> Val {
    if (!al_truthy(&(xav_reg_ok_p(xdst)))) {
        (xct_viol(c, concat(xcb_where(c, idx), ": invalid destination XMM register in load (fail closed)")), st, 3, None)
    } else {
        let (c2, av) = xcb_load_sc(c, st, b, ix, sc, disp, w, signed_p, idx);
        let st1 = xcb_set_vn(st, al_wrap((16 + xdst)), av, xcb_fresh(idx));
        (c2, (if al_truthy(&(vex256_p)) { xcb_set_yh(st1, xdst, av) } else { st1 }), 0, None)
    }
}

/// Store helper (scale 1).
pub fn xcb_st(c: XaiCfgMap, st: Val, idx: i64, b: Val, ix: Val, disp: Val, w: i64, v: Val) -> Val {
    xcb_st_sc(c, st, idx, b, ix, 1, disp, w, v)
}

/// Scaled store helper writing v to [b + ix*sc + disp].
pub fn xcb_st_sc(c: XaiCfgMap, st: Val, idx: i64, b: Val, ix: Val, sc: i64, disp: Val, w: i64, v: Val) -> Val {
    let (c2, st2) = xcb_store_sc(c, st, b, ix, sc, disp, w, v, idx);
    (c2, st2, 0, None)
}

/// GPR store helper (scale 1) validating the source register index before reading it.
pub fn xcb_st_gpr(c: XaiCfgMap, st: Val, idx: i64, b: Val, ix: Val, disp: Val, w: i64, src: Val) -> Val {
    xcb_st_gpr_sc(c, st, idx, b, ix, 1, disp, w, src)
}

/// Scaled GPR store helper validating the source register index before reading it.
pub fn xcb_st_gpr_sc(c: XaiCfgMap, st: Val, idx: i64, b: Val, ix: Val, sc: i64, disp: Val, w: i64, src: Val) -> Val {
    if (!al_truthy(&(xav_reg_ok_p(src)))) {
        (xct_viol(c, concat(xcb_where(c, idx), ": invalid source register in store (fail closed)")), xcb_drop_sv(st), 3, None)
    } else {
        xcb_st_sc(c, st, idx, b, ix, sc, disp, w, xcb_reg(st, src))
    }
}

/// XMM/YMM store helper (scale 1) validating the source vector register index before reading it.
pub fn xcb_st_xmm(c: XaiCfgMap, st: Val, idx: i64, b: Val, ix: Val, disp: Val, w: i64, xsrc: Val) -> Val {
    xcb_st_xmm_sc(c, st, idx, b, ix, 1, disp, w, xsrc)
}

/// Scaled XMM/YMM store helper validating the source vector register index; 32-byte stores read full ymm (low + upper 128).
pub fn xcb_st_xmm_sc(c: XaiCfgMap, st: Val, idx: i64, b: Val, ix: Val, sc: i64, disp: Val, w: i64, xsrc: Val) -> Val {
    if (!al_truthy(&(xav_reg_ok_p(xsrc)))) {
        (xct_viol(c, concat(xcb_where(c, idx), ": invalid source XMM register in store (fail closed)")), xcb_drop_sv(st), 3, None)
    } else {
        xcb_st_sc(c, st, idx, b, ix, sc, disp, w, (if (w > 16) { xcb_ymm(st, xsrc) } else { xcb_reg(st, al_wrap((16 + xsrc))) }))
    }
}

/// Aligned 64-bit GPR store helper (`op 3`): forwards src's block-local value number (minting one if absent) only
/// when storing a pure public scalar to an active aligned private stack slot via a public base register.
pub fn xcb_st_reg(c: XaiCfgMap, st: Val, idx: i64, b: Val, disp: Val, src: Val) -> Val {
    if ((!al_truthy(&(xav_reg_ok_p(src)))) ||
        (!al_truthy(&(xav_reg_ok_p(b)))) ||
        (!al_truthy(&(xav_i32_ok_p(disp))))) {
        (xct_viol(
            c,
            concat(xcb_where(c, idx), ": invalid register or memory displacement out of x86-64 i32 range (fail closed)")
        ), xcb_drop_sv(st), 3, None)
    } else {
        let v = xcb_reg(st, src);
        let bv = xcb_reg(st, b);
        let so = xct_so(bv);
        let sp = xcb_sp(st);
        let off = (if so.is_none() { None } else { xcb_fx_add(so, disp) });
        let can_vn = if (!off.is_none()) {
            if (!al_truthy(&(xct_s(bv)))) {
                if al_truthy(&(xcb_active_slot_p(sp, off))) {
                    (
                        (!al_truthy(&(xct_s(v)))) &&
                        (xct_rs(v).is_none() && (xct_so(v).is_none() && ((src >= 0) && (src < 16))))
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
        let vn0 = (if al_truthy(&(can_vn)) { xcb_vn(st, src) } else { None });
        let vn = (if (al_truthy(&(can_vn)) && vn0.is_none()) { xcb_fresh(idx) } else { vn0 });
        let st0 = (if (al_truthy(&(can_vn)) && vn0.is_none()) { xcb_set_vn(st, src, v, vn) } else { st });
        let (c2, st2) = xcb_store_vn(c, st0, b, -1, disp, 8, v, vn, idx);
        (c2, st2, 0, None)
    }
}

/// push/pop/push-imm (pushes validate caller-frame and 61-bit offset bounds; pops validate offset bounds and drop released slots).
pub fn xcb_step_stack(c: XaiCfgMap, st: Val, ins: Val, idx: i64) -> Val {
    let op = nth(0, ins);
    let al = xav_list_len(ins);
    let sp = xcb_sp(st);
    if sp.is_none() {
        (xct_viol(c, concat(xcb_where(c, idx), ": untracked stack pointer (fail closed)")), st, 3, None)
    } else if ((op == 18) || (op == 20)) {
        if (!(al == 2)) {
            (xct_viol(c, concat(xcb_where(c, idx), ": malformed push arity (fail closed)")), st, 3, None)
        } else if ((op == 18) && (!(al_truthy(&(xav_reg_ok_p(nth(1, ins))))))) {
            (xct_viol(c, concat(xcb_where(c, idx), ": invalid register in push (fail closed)")), st, 3, None)
        } else if ((op == 20) && (!(al_truthy(&(xav_i32_ok_p(nth(1, ins))))))) {
            (xct_viol(c, concat(xcb_where(c, idx), ": push immediate out of x86-64 i32 range (fail closed)")), st, 3, None)
        } else {
            let nsp = xcb_fx_sub(sp, 8);
            if nsp.is_none() {
                (xct_viol(c, concat(xcb_where(c, idx), ": push stack offset underflow (fail closed)")), st, 3, None)
            } else {
                let v = (if (op == 18) { xcb_reg(st, nth(1, ins)) } else { xct_const(nth(1, ins)) });
                let st1 = xcb_set_sp(st, nsp);
                let serr = xcb_alloca_spill_err(c, nsp, 8);
                if (sp > 0) {
                    (xct_viol(c, concat(xcb_where(c, idx), ": store into the caller frame (unmodeled, fail closed)")), xcb_drop_sv(st1), 0, None)
                } else if (!serr.is_none()) {
                    (xct_viol(c, concat(xcb_where(c, idx), ": ", serr)), xcb_drop_sv(st1), 0, None)
                } else {
                    (c, xcb_stack_store(st1, nsp, nsp, 8, v), 0, None)
                }
            }
        }
    } else if (op == 19) {
        let r = nth(1, ins);
        if ((!(al == 2)) || (!al_truthy(&(xav_reg_ok_p(r))))) {
            (xct_viol(c, concat(xcb_where(c, idx), ": invalid register in pop (fail closed)")), st, 3, None)
        } else if (r == 4) {
            (xct_viol(c, concat(xcb_where(c, idx), ": pop rsp (unmodeled, fail closed)")), st, 3, None)
        } else {
            let nsp = xcb_fx_add(sp, 8);
            if nsp.is_none() {
                (xct_viol(c, concat(xcb_where(c, idx), ": pop stack offset overflow (fail closed)")), st, 3, None)
            } else {
                let v = xcb_slot(st, sp, sp);
                let serr = xcb_alloca_spill_err(c, sp, 8);
                if (!serr.is_none()) {
                    (xct_viol(c, concat(xcb_where(c, idx), ": ", serr)), xcb_kill_below_sp(xcb_set(xcb_set_sp(st, nsp), r, xct_top()), nsp), 0, None)
                } else {
                    (c, xcb_kill_below_sp(xcb_set(xcb_set_sp(st, nsp), r, v), nsp), 0, None)
                }
            }
        }
    } else {
        (xct_viol(c, concat(xcb_where(c, idx), ": unmodeled MIR opcode ", op.to_string(), " (fail closed)")), st, 3, None)
    }
}

/// Pseudo-register key under which a path tracks the last value it stored into thread-context word off: the
/// multi-value count and marker (216, 224) and the GC-scanned value slots (multi-value roots, extra arguments), or nil.
/// The key travels with the register map into callees (which read their extra arguments through it) and back with
/// their exit state (multi-value results), is rebased like any frame address, joins to top when paths disagree on
/// whether they wrote it, and is dropped at every runtime helper call.
pub fn xcb_tc_key(off: i64) -> Val {
    if ((off == 216) || (off == 224) || al_truthy(&(xct_tc_val_slot_p(off)))) {
        concat("tc", off.to_string())
    } else {
        None
    }
}

/// Record a w=8 store of v to thread-context word off in the path-tracked pseudo registers.
pub fn xcb_tc_path_store(st: Val, off: i64, v: Val) -> Val {
    let k = xcb_tc_key(off);
    if k.is_none() {
        st
    } else {
        vec![map_put(al_at(st, 0), k, v), al_at(st, 1), al_at(st, 2), al_at(st, 3)]
    }
}

/// Join a w-byte store of v at exact thread-context byte offset off into the flow-insensitive "gs" map. An aligned
/// 8-byte store joins v into its slot; any other store rewrites a slot only in part or with another lane's bytes, so
/// it joins just v's taint and region set (xct-span-rs) into every overlapped slot, never bits a reload would misread.
pub fn xcb_tc_gs_store(c: XaiCfgMap, off: i64, w: i64, v: Val) -> XaiCfgMap {
    let d = if (((off & 7) == 0) && (w == 8)) {
        v
    } else {
        xct_mk(xct_s(v), 0, 0, None, None, xct_span_rs(xct_mem_rs(v), off), None)
    };
    xav_list_fold(
        (|acc: XaiCfgMap, s: i64| -> XaiCfgMap {
            map_put(acc, "gs", map_put(acc.get("gs"), s, xct_join(acc.get("gs").get(s), d)))
        }),
        c,
        xcb_span(off, w)
    )
}

/// True when a w-byte thread-context store at byte offset off overlaps the self-pointer word [0, 8), from which x86-64
/// code (`mov r, gs:[0]`) and the runtime read the TCB address back; no compiled code writes it.
pub fn xct_tc_self_overlap_p(off: i64, w: i64) -> bool {
    ((off < 8) && (al_wrap((off + w)) > 0))
}

/// TCB sink check of a w-byte store of v at exact thread-context offset tco (nil when unknown, which xcb-store also
/// treats as an unattributed store): no store may leave the 128 KiB block or overlap the self-pointer word; a stack
/// address may only be the 8-byte multi-value marker at word 224 (the one frame address compiled code stores in the
/// TCB: anywhere else a reload, or the runtime, would dereference it unseen); and a value that is secret or reaches
/// secret data (xct-reach-taint) is a sink unless it is an exact 8-byte value-slot write of a tagged fixnum or of a
/// public value, whose taint the slot keeps for every reader.
pub fn xcb_tc_store_check(c: XaiCfgMap, tco: Val, w: i64, v: Val, where_: String) -> XaiCfgMap {
    let c0 = if ((!tco.is_none()) && (!(al_truthy(&(xct_tc_in_block_p(tco, w)))))) {
        xct_viol(c, concat(where_, ": store outside the 128 KiB thread-context block (fail closed)"))
    } else {
        c
    };
    let c1 = if ((!tco.is_none()) && al_truthy(&(xct_tc_self_overlap_p(tco, w)))) {
        xct_viol(c0, concat(where_, ": store overlapping the TCB self-pointer word [0, 8) (fail closed)"))
    } else {
        c0
    };
    let c2 = if ((!xct_so(v).is_none()) && (!((tco == 224) && (w == 8)))) {
        xct_viol(
            c1,
            concat(where_, ": stack address stored into the thread control block outside the multi-value marker word 224")
        )
    } else {
        c1
    };
    let fix_ok = if (!tco.is_none()) {
        if (w == 8) {
            al_or(
                xct_tc_fix_slot_p(tco, v),
                || (if al_truthy(&(xct_tc_val_slot_p(tco))) { (!al_truthy(&(xct_s(v)))) } else { None })
            )
        } else {
            None
        }
    } else {
        None
    };
    if (al_truthy(&(xct_reach_taint(c2, v))) && (!al_truthy(&(fix_ok)))) {
        xct_viol(c2, concat(where_, ": secret store into the thread control block"))
    } else {
        c2
    }
}

/// Path-tracked thread-context words after a w-byte store of v through a TCB pointer at exact offset tco (nil when
/// unknown): an aligned 8-byte store records v, any other store forgets every tracked word (a partial store joins only
/// into the flow-insensitive map), and a store that may overlap the self-pointer word (an unknown offset may) also
/// forgets "tcself", so a later `mov r, gs:[0]` fails closed.
pub fn xcb_tc_store_path(st: Val, tco: Val, w: i64, v: Val) -> Val {
    if (tco.is_none() || al_truthy(&(xct_tc_self_overlap_p(tco, w)))) {
        xcb_drop_tc(st)
    } else if (((tco & 7) == 0) && (w == 8)) {
        xcb_tc_path_store(st, tco, v)
    } else {
        xcb_drop_tc_words(st)
    }
}

/// Load thread-context word off: the path-tracked value when this path (or a caller or callee on it) stored it and
/// the paths agree that it did, else the flow-insensitive "gs" map (xct-tc-load), which joins every store anywhere
/// (including stores later in execution order, on sibling paths, before a runtime helper call or in another frame),
/// so every word read from it, tracked or not, is widened (xct-tc-widen).
pub fn xcb_tc_path_load(c: XaiCfgMap, st: Val, off: i64, where_: String) -> Val {
    let k = xcb_tc_key(off);
    let v = (if k.is_none() { None } else { (al_at(st, 0)).get(k) });
    if ((!v.is_none()) && (!al_truthy(&(xct_top_like_p(v))))) {
        (c, v)
    } else {
        let (c1, gv) = xct_tc_load(c, off, where_);
        (c1, xct_tc_widen(gv))
    }
}

/// Flow-insensitive fallback value of a thread-context word: only v's taint and its region set as its bytes carry it
/// (xct-mem-rs: a frame address stored in another frame is never rebased, so it becomes unattributed). The word may
/// still hold whatever it held before any store the map joins, so every known bit (a value slot's fixnum tag too), the
/// range flag, non-negativity and object position is dropped, and no reload of it can prune a reachable branch.
pub fn xct_tc_widen(v: Val) -> Val {
    xct_mk(xct_s(v), 0, 0, None, None, xct_mem_rs(v), None)
}

/// Seed the entry function's extra-argument words into the entry state's path-tracked pseudo registers as well, so
/// its prologue reloads them exactly (the "gs" fallback is widened).
pub fn xcb_seed_tc_args(st: Val, avs: Vec<Val>, i: i64, nreg: i64) -> Val {
    if avs.is_none() {
        st
    } else if (i < nreg) {
        xcb_seed_tc_args(st, tail(avs), al_wrap((i + 1)), nreg)
    } else {
        xcb_seed_tc_args(xcb_tc_path_store(st, al_wrap((512 + al_wrap((8 * al_wrap((i - nreg)))))), head(avs)), tail(avs), al_wrap((i + 1)), nreg)
    }
}

/// True when v carries no more information than fail-closed top (what a join with a path lacking the key yields).
pub fn xct_top_like_p(v: Val) -> bool {
    if al_truthy(&(xct_s(v))) {
        (
            (xct_kz(v) == 0) &&
            ((xct_ko(v) == 0) && ((!xct_rs(v).is_none()) && xct_rs(v).contains_key("unk")))
        )
    } else {
        None
    }
}

/// Forget every path-tracked thread-context word, and the self-pointer flag "tcself" with them: the store that calls it
/// (through an unattributed pointer or a TCB pointer of unknown offset) may rewrite any of them, gs:[0] included.
pub fn xcb_drop_tc(st: Val) -> Val {
    vec![
        xav_list_fold(
            (|acc: XctAmap, k| -> XctAmap {
                if (stringp(k) && al_truthy(&(xav_str_starts_with_p(k, "tc")))) {
                    map_del(acc, k)
                } else {
                    acc
                }
            }),
            al_at(st, 0),
            map_keys(al_at(st, 0))
        ),
        al_at(st, 1),
        al_at(st, 2),
        al_at(st, 3)
    ]
}

/// Forget every path-tracked thread-context word but "tcself": a runtime helper (or a TCB store at a known offset
/// outside [0, 8)) may rewrite any word except the self-pointer word gs:[0].
pub fn xcb_drop_tc_words(st: Val) -> Val {
    let sv = (al_at(st, 0)).get("tcself");
    let st2 = xcb_drop_tc(st);
    if sv.is_none() {
        st2
    } else {
        vec![map_put(al_at(st2, 0), "tcself", sv), al_at(st2, 1), al_at(st2, 2), al_at(st2, 3)]
    }
}

/// GS (thread control block) and RIP-relative global accesses. Every `mov r, gs:[off]` (the self-pointer word
/// gs:[0] included) is a TCB load at exact offset off (xcb-tc-load-w); enforces x86-64 reg/i32/label encodability.
pub fn xcb_step_global(c: XaiCfgMap, st: Val, ins: Val, idx: i64) -> Val {
    let op = nth(0, ins);
    let al = xav_list_len(ins);
    if (op == 70) {
        if ((!(al == 3)) ||
            (!(al_truthy(&(xav_reg_ok_p(nth(1, ins)))))) ||
            (!(al_truthy(&(xav_i32_ok_p(nth(2, ins))))))) {
            (xct_viol(c, concat(xcb_where(c, idx), ": gs load operand out of x86-64 i32 range (fail closed)")), st, 3, None)
        } else {
            let (c1, v) = xcb_tc_load_w(c, st, nth(2, ins), 8, None, xcb_where(c, idx));
            (c1, xcb_set_vn(st, nth(1, ins), v, xcb_fresh(idx)), 0, None)
        }
    } else if ((op == 71) || (op == 150)) {
        let off = nth(1, ins);
        let s2 = nth(2, ins);
        if ((!(al == 3)) ||
            (!al_truthy(&(xav_i32_ok_p(off)))) ||
            al_truthy(&((if (op == 71) { (!al_truthy(&(xav_reg_ok_p(s2)))) } else { (!al_truthy(&(xav_i32_ok_p(s2)))) })))) {
            (xct_viol(c, concat(xcb_where(c, idx), ": gs store operand out of x86-64 i32 range (fail closed)")), st, 3, None)
        } else {
            let v = (if (op == 71) { xcb_reg(st, s2) } else { xct_const(s2) });
            (xcb_tc_gs_store(xcb_tc_store_check(c, off, 8, v, xcb_where(c, idx)), off, 8, v), xcb_tc_store_path(st, off, 8, v), 0, None)
        }
    } else if ((op == 15) || (op == 16) || (op == 180)) {
        if (!((al == 3) &&
            al_truthy(&(xav_reg_ok_p(nth(1, ins)))) &&
            al_truthy(&(xav_lbl_operand_ok_p(nth(2, ins)))))) {
            (xct_viol(
                c,
                concat(xcb_where(c, idx), ": invalid x86-64 global operand in op ", op.to_string(), " (fail closed)")
            ), st, 3, None)
        } else if (op == 15) {
            let r = nth(1, ins);
            let lbl = nth(2, ins);
            let st1 = xcb_set_vn(st, r, xct_ptr_av(concat("g:", lbl.to_string()), "obj"), xcb_fresh(idx));
            (c, (if al_truthy(&(xcb_fn_has_jtbl_p(c, lbl))) { xcb_mark_jtb(st1, r, lbl) } else { st1 }), 0, None)
        } else if (op == 16) {
            (c, xcb_set_vn(st, nth(1, ins), xct_cell_load_av(c, nth(2, ins)), xcb_fresh(idx)), 0, None)
        } else {
            let (s, fx) = xct_rg_read_loop(c, vec![concat("g:", (nth(2, ins)).to_string())], None, None, true);
            (c, xcb_set_vn(st, al_wrap((nth(1, ins) + 16)), xct_mk(s, 0, 0, None, fx, xct_unk_rs(), None), xcb_fresh(idx)), 0, None)
        }
    } else if (!((al == 3) &&
        al_truthy(&(xav_lbl_operand_ok_p(nth(1, ins)))) &&
        al_truthy(&(xav_reg_ok_p(nth(2, ins)))))) {
        (xct_viol(
            c,
            concat(xcb_where(c, idx), ": invalid x86-64 global operand in op ", op.to_string(), " (fail closed)")
        ), st, 3, None)
    } else {
        (xct_rg_write_loop(
            c,
            vec![concat("g:", (nth(1, ins)).to_string())],
            None,
            xct_store_taint(c, xcb_reg(st, nth(2, ins))),
            None
        ), st, 0, None)
    }
}

/// Validate exact arity, 0..15 register bounds, and immediate ranges for every x86-64 SIMD register opcode.
pub fn xcb_simd_op_err(op: i64, ins: Vec<Val>) -> Option<String> {
    let al = xav_list_len(ins);
    let r1 = nth(1, ins);
    let r2 = nth(2, ins);
    let r3 = nth(3, ins);
    let ok = if al_truthy(&(xav_reg_ok_p(r1))) {
        (if (op == 220) { if (al == 3) {
            (if al_truthy(&(fixnump(r2))) { ((r2 >= 0) && (r2 <= 255)) } else { None })
        } else {
            None
        } } else { (if (op == 226) { if (al == 4) {
            if al_truthy(&(xav_reg_ok_p(r2))) {
                (if al_truthy(&(fixnump(r3))) { (r3 == 0) } else { None })
            } else {
                None
            }
        } else {
            None
        } } else { (if (op == 258) { if (al == 4) {
            if al_truthy(&(xav_reg_ok_p(r2))) {
                (if al_truthy(&(fixnump(r3))) { ((r3 == 0) || (r3 == 1)) } else { None })
            } else {
                None
            }
        } else {
            None
        } } else { (if (op == 257) { if (al == 5) {
            if al_truthy(&(xav_reg_ok_p(r2))) {
                if al_truthy(&(xav_reg_ok_p(r3))) {
                    if al_truthy(&(fixnump(nth(4, ins)))) {
                        ((nth(4, ins) == 0) || (nth(4, ins) == 1))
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
        } } else { (if ((op == 112) ||
            (op == 155) ||
            (op == 157) ||
            (op == 221) ||
            (op == 223) ||
            (op == 239) ||
            (op == 253) ||
            (op == 254) ||
            (op == 255) ||
            (op == 262) ||
            (op == 265)) { if (al == 4) {
            if al_truthy(&(xav_reg_ok_p(r2))) {
                (if al_truthy(&(fixnump(r3))) { ((r3 >= 0) && (r3 <= 255)) } else { None })
            } else {
                None
            }
        } else {
            None
        } } else { (if ((op == 110) || (op == 125)) { if ((al == 4) || ((al == 5) && (nth(4, ins) == 0))) {
            (if al_truthy(&(xav_reg_ok_p(r2))) { xav_reg_ok_p(r3) } else { None })
        } else {
            None
        } } else { (if (al_truthy(&(xcb_fma_p(op))) || al_truthy(&(xcb_simd_three_p(op)))) { if (al == 4) {
            (if al_truthy(&(xav_reg_ok_p(r2))) { xav_reg_ok_p(r3) } else { None })
        } else {
            None
        } } else { (if (al == 3) { xav_reg_ok_p(r2) } else { None }) }) }) }) }) }) }) })
    } else {
        None
    };
    if al_truthy(&(ok)) {
        None
    } else {
        concat("invalid x86-64 SIMD operand in op ", op.to_string(), " (fail closed)")
    }
}

/// True when SIMD register opcode ins is a 128-bit VEX write (clears ymm[255:128] to zero).
pub fn xcb_simd_vex128_p(op: i64, ins: Vec<Val>) -> bool {
    (
        (op == 112) ||
        (
            (op == 161) ||
            (
                (op == 162) ||
                (
                    (op == 215) ||
                    (
                        (op == 216) ||
                        (
                            (op == 225) ||
                            (
                                (op == 226) ||
                                (
                                    (op == 258) ||
                                    (
                                        (op == 259) ||
                                        (((op == 110) || (op == 125)) && ((xav_list_len(ins) == 5) && (nth(4, ins) == 0)))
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

/// True when SIMD register opcode ins is a 256-bit VEX write (reads/writes full ymm).
pub fn xcb_simd_vex256_p(op: i64, ins: Vec<Val>) -> bool {
    if (!(al_truthy(&(xcb_simd_vex128_p(op, ins))))) {
        al_or(
            xcb_simd_three_p(op),
            || xav_list_any_p(
                (|x: i64| -> bool {
                    (x == op)
                }),
                vec![133, 164, 165, 166, 167, 173, 214, 253, 254, 255, 256, 265]
            )
        )
    } else {
        None
    }
}

/// Read source abstract values of one validated x86-64 SIMD register op (reading full ymm for 256-bit VEX sources).
pub fn xcb_simd_read(st: Val, op: i64, ins: Vec<Val>) -> Vec<Val> {
    let x1 = nth(1, ins);
    let d = al_wrap((16 + nth(1, ins)));
    let x2 = nth(2, ins);
    let v256 = xcb_simd_vex256_p(op, ins);
    if ((op == 79) || (op == 259)) {
        vec![xcb_reg(st, x2)]
    } else if (op == 132) {
        vec![xcb_ymm(st, x2)]
    } else if ((op == 80) || (op == 84) || (op == 93) || (op == 260)) {
        vec![xcb_reg(st, al_wrap((16 + x2)))]
    } else if ((op == 112) || (op == 258)) {
        vec![(if ((nth(3, ins) & 1) == 0) { xcb_reg(st, al_wrap((16 + x2))) } else { xcb_yh(st, x2) })]
    } else if (op == 92) {
        vec![xcb_reg(st, d), xcb_reg(st, x2)]
    } else if (op == 94) {
        vec![xcb_reg(st, al_wrap((16 + x2))), xcb_reg(st, d)]
    } else if ((op == 152) ||
        (op == 133) ||
        (op == 165) ||
        (op == 166) ||
        (op == 167) ||
        (op == 173) ||
        (op == 225) ||
        (op == 226) ||
        (op == 256)) {
        vec![xcb_reg(st, al_wrap((16 + x2)))]
    } else if ((op == 164) || (op == 214) || (op == 253) || (op == 254) || (op == 255) || (op == 265)) {
        vec![xcb_ymm(st, x2)]
    } else if (op == 220) {
        vec![xcb_reg(st, d)]
    } else if (op == 257) {
        vec![xcb_ymm(st, x2), xcb_reg(st, al_wrap((16 + nth(3, ins))))]
    } else if al_truthy(&(xcb_fma_p(op))) {
        if al_truthy(&(v256)) {
            vec![xcb_ymm(st, x1), xcb_ymm(st, x2), xcb_ymm(st, nth(3, ins))]
        } else {
            vec![xcb_reg(st, d), xcb_reg(st, al_wrap((16 + x2))), xcb_reg(st, al_wrap((16 + nth(3, ins))))]
        }
    } else if al_truthy(&(xcb_simd_three_p(op))) {
        if al_truthy(&(v256)) {
            vec![xcb_ymm(st, x2), xcb_ymm(st, nth(3, ins))]
        } else {
            vec![xcb_reg(st, al_wrap((16 + x2))), xcb_reg(st, al_wrap((16 + nth(3, ins))))]
        }
    } else if (op == 158) {
        vec![xcb_reg(st, d), xcb_reg(st, al_wrap((16 + x2))), xcb_reg(st, 16)]
    } else {
        vec![xcb_reg(st, d), xcb_reg(st, al_wrap((16 + x2)))]
    }
}

/// Write destination state for one validated x86-64 SIMD register op, tracking ymm[255:128] upper-lane preservation:
/// legacy non-VEX SSE writes preserve yh[d], VEX.128 writes clear yh[d] to 0, and VEX.256 writes update both lanes.
pub fn xcb_simd_write(st: Val, op: i64, ins: Vec<Val>, avs: Vec<Val>, r: Val) -> Val {
    let x1 = nth(1, ins);
    let d = al_wrap((16 + nth(1, ins)));
    if (op == 91) {
        xcb_set_flags(st, xct_s(r), None)
    } else if ((op == 80) || (op == 260)) {
        xcb_set(st, x1, head(avs))
    } else if ((op == 84) || (op == 93) || (op == 132)) {
        xcb_set(st, x1, r)
    } else if (op == 94) {
        xcb_set(st, d, xct_join(head(avs), nth(1, avs)))
    } else if ((op == 79) || (op == 152)) {
        xcb_set(st, d, head(avs))
    } else if (op == 259) {
        xcb_set_ymm(st, x1, head(avs), xct_const(0))
    } else if (op == 164) {
        xcb_set_ymm(st, x1, xcb_reg(st, al_wrap((16 + nth(2, ins)))), xcb_yh(st, nth(2, ins)))
    } else if (op == 257) {
        if (nth(4, ins) == 0) {
            xcb_set_ymm(st, x1, xcb_reg(st, al_wrap((16 + nth(3, ins)))), xcb_yh(st, nth(2, ins)))
        } else {
            xcb_set_ymm(st, x1, xcb_reg(st, al_wrap((16 + nth(2, ins)))), xcb_reg(st, al_wrap((16 + nth(3, ins)))))
        }
    } else if ((op == 113) && (nth(2, ins) == nth(3, ins))) {
        xcb_set_ymm(st, x1, xct_const(0), xct_const(0))
    } else if al_truthy(&(xcb_simd_vex128_p(op, ins))) {
        xcb_set_ymm(st, x1, r, xct_const(0))
    } else if al_truthy(&(xcb_simd_vex256_p(op, ins))) {
        xcb_set_ymm(st, x1, r, r)
    } else {
        xcb_set(st, d, r)
    }
}

/// SSE/AVX register forms: integer SIMD is data flow; floating-point arithmetic on secrets is a sink.
pub fn xcb_step_simd(c: XaiCfgMap, st: Val, ins: Val, idx: i64) -> Val {
    let op = nth(0, ins);
    let serr = xcb_simd_op_err(op, ins);
    if (!serr.is_none()) {
        (xct_viol(c, concat(xcb_where(c, idx), ": ", serr)), st, 3, None)
    } else {
        let fl = xcb_simd_float_p(op);
        let avs = xcb_simd_read(st, op, ins);
        let r = xct_data(avs);
        let c1 = if (al_truthy(&(fl)) && al_truthy(&(xct_s(r)))) {
            xct_viol(
                c,
                concat(xcb_where(c, idx), ": secret operand to floating-point MIR opcode ", op.to_string())
            )
        } else {
            c
        };
        (c1, xcb_simd_write(st, op, ins, avs, r), 0, None)
    }
}

/// Floating-point SIMD opcodes (variable latency on subnormals/division).
pub fn xcb_simd_float_p(op: i64) -> bool {
    xav_list_any_p(
        (|x: i64| -> bool {
            (x == op)
        }),
        vec![
            86,
            87,
            88,
            89,
            90,
            91,
            92,
            93,
            99,
            100,
            108,
            109,
            110,
            116,
            117,
            118,
            119,
            123,
            124,
            125,
            161,
            162,
            167,
            169,
            170,
            175,
            176,
            194,
            198,
            200,
            201,
            202,
            203,
            208,
            209,
            212,
            213,
            214,
            215,
            216,
            223,
            225,
            226,
            184,
            185,
            262
        ]
    )
}

/// Fused multiply-add forms, which also read their destination.
pub fn xcb_fma_p(op: i64) -> bool {
    xav_list_any_p(
        (|x: i64| -> bool {
            (x == op)
        }),
        vec![110, 125, 161, 162, 175, 176, 215, 216]
    )
}

/// Three-operand AVX forms (dst, src1, src2).
pub fn xcb_simd_three_p(op: i64) -> bool {
    xav_list_any_p(
        (|x: i64| -> bool {
            (x == op)
        }),
        vec![
            108,
            109,
            110,
            113,
            123,
            124,
            125,
            129,
            130,
            131,
            161,
            162,
            172,
            174,
            175,
            176,
            212,
            213,
            249,
            250,
            251,
            252,
            257,
            264
        ]
    )
}

/// Modeled SIMD register opcodes.
pub fn xcb_simd_op_p(op: i64) -> bool {
    al_or(
        xcb_simd_float_p(op),
        || al_or(
            xcb_simd_three_p(op),
            || xav_list_any_p(
                (|x: i64| -> bool {
                    (x == op)
                }),
                vec![
                    79,
                    80,
                    82,
                    83,
                    84,
                    85,
                    94,
                    101,
                    102,
                    112,
                    132,
                    133,
                    152,
                    153,
                    154,
                    155,
                    156,
                    157,
                    158,
                    159,
                    160,
                    164,
                    165,
                    166,
                    168,
                    173,
                    179,
                    181,
                    192,
                    193,
                    195,
                    199,
                    204,
                    205,
                    206,
                    217,
                    218,
                    219,
                    220,
                    221,
                    222,
                    224,
                    239,
                    240,
                    241,
                    242,
                    253,
                    254,
                    255,
                    256,
                    258,
                    259,
                    260,
                    265
                ]
            )
        )
    )
}

/// Argument registers of the runtime helper ABI (rdi, rsi, rdx, rcx, r8, r9).
pub fn xcb_arg_avs(st: Val) -> Vec<Val> {
    vec![xcb_reg(st, 7), xcb_reg(st, 6), xcb_reg(st, 2), xcb_reg(st, 1), xcb_reg(st, 8), xcb_reg(st, 9)]
}

/// Set every register whose bit is in mask (offset by base: 0 GPR, 16 XMM/YMM) to fail-closed top.
pub fn xcb_clobber(st: Val, mask: i64, base: i64, r: i64) -> Val {
    if (r >= 16) {
        st
    } else if (((mask >> (r & 63)) & 1) == 1) {
        let st1 = xcb_set(st, al_wrap((base + r)), xct_top());
        xcb_clobber((if (base == 16) { xcb_set_yh(st1, r, xct_top()) } else { st1 }), mask, base, al_wrap((r + 1)))
    } else {
        xcb_clobber(st, mask, base, al_wrap((r + 1)))
    }
}

/// Check that every `gs:` TLS word read by `rt_x64_wr_slow` (gs:[65488/65496/320/40/56]) is public.
// local
fn xcb_wr_slow_tc_check(c: XaiCfgMap, st: Val, offs: Vec<Val>, where_: String, sec: bool) -> Val {
    if offs.is_none() {
        (c, sec)
    } else {
        let (c1, v) = xcb_tc_load_w(c, st, head(offs), 8, None, where_);
        let s = (!xct_s(v).is_none());
        let c2 = if al_truthy(&(s)) {
            xct_viol(
                c1,
                concat(where_, ": secret thread-context word gs:[", head(offs).to_string(), "] read by rt_x64_wr_slow")
            )
        } else {
            c1
        };
        xcb_wr_slow_tc_check(c2, st, tail(offs), where_, (if al_truthy(&(sec)) { sec } else { s }))
    }
}

/// True when dereferencing `[r10+0]` (and when bit 2 of the header is set, `[r10-8]` refcount and `[r10+([r10]>>8)]`
/// freeze-memo word) on region `id` at object offset 0 may observe secret data or a forged header. Only three cases
/// pass: (1) a field-tracked region whose `fld[0]` is public with bit 2 provably 0 (so `-8` and `+(hdr>>8)` are
/// never reached), (2) an unmodified runtime metadata container (`str`/`i64vec`/`sbuf` with clean `dhdr` and public
/// metadata: nursery objects keep header bit 2 clear and exit before `[r10-8]`, while LOS/xf-leaf slabs store public
/// runtime-owned metadata at `-8` and `+(hdr>>8)`), or (3) immutable `.rodata` `"const"`. All other regions (including
/// `"unk"`, `"tcb"`, dirty-header containers, and unverified `"obj"`/`"hp@..."`) fail closed.
// local
fn xcb_wr_slow_id_sec(c: XaiCfgMap, id: String) -> bool {
    let fv = xct_fld_load(c, vec![id], 0, 8);
    if (!fv.is_none()) {
        (!((!al_truthy(&(xct_s(fv)))) && (!((xct_kz(fv) & 4) == 0))))
    } else if (id == "const") {
        None
    } else {
        let r = xct_rg_get(c, id);
        let dm = c.get("dhdr");
        if (al_truthy(&(xct_meta_kind_p(al_at(r, 3)))) &&
            (!al_truthy(&(c.get("unkwr")))) &&
            (!al_truthy(&(c.get("unkdhdr")))) &&
            (!((!dm.is_none()) && dm.contains_key(id)))) {
            (!((al_at(r, 0)).is_none()))
        } else {
            true
        }
    }
}

/// Model the shared x86-64 out-of-line slow half `rt_x64_wr_slow(r10=obj) -> r10=0|1` of `rt_w1d_vec_writable`:
/// requires public attributed `r10` at object offset 0, public TLS words gs:[65488/65496/320/40/56], and a verified
/// public header (failing closed on unattributed `r10`, payload offsets, dirty headers, or unproven bit-2 slab reads at
/// `[r10-8]` and `[r10+([r10]>>8)]`), writing `r10` to public `{0, 1}` and clobbering only `r11` and `RFLAGS`.
/// Relies on the runtime header bit-2 gate (unmodified nursery headers keep bit 2 clear and never reach `[r10-8]`) and
/// on the Level B heap-metadata-integrity boundary: object headers, slab refcounts, and freeze-memo words are written
/// only by the runtime, and bounds-checked stores cannot reach them (the same assumption as Level A / AArch64 `meta0`).
// local
fn xcb_rt_wr_slow(c: XaiCfgMap, st: Val, idx: i64) -> Val {
    let where_ = xcb_where(c, idx);
    let obj = xcb_reg(st, 10);
    let c1 = xct_need_pub(c, obj, "object pointer in r10 passed to rt_x64_wr_slow", where_);
    let c2 = if xct_so(obj).is_none() {
        c1
    } else {
        xct_viol(c1, concat(where_, ": stack address in r10 passed to rt_x64_wr_slow (fail closed)"))
    };
    let (c3, tc_sec) = xcb_wr_slow_tc_check(c2, st, vec![65488, 65496, 320, 40, 56], where_, None);
    let hdr_sec = if (!(xct_po(obj) == 0)) {
        true
    } else {
        xav_list_any_p(
            (|id: String| -> bool {
                xcb_wr_slow_id_sec(c3, id)
            }),
            xct_base_ids(obj)
        )
    };
    let c4 = if al_truthy(&(hdr_sec)) {
        xct_viol(
            c3,
            concat(where_, ": secret or unverified object header/slab read in r10 passed to rt_x64_wr_slow")
        )
    } else {
        c3
    };
    let sec = if (!xct_s(obj).is_none()) {
        true
    } else {
        (if al_truthy(&(tc_sec)) { tc_sec } else { hdr_sec })
    };
    let r10_out = xct_mk(sec, 65534, 0, true, true, None, None);
    let r11_out = xct_mk(sec, 0, 0, None, None, xct_mem_rs(obj), None);
    let st1 = xcb_set(xcb_set(st, 10, r10_out), 11, r11_out);
    (c4, xcb_set_flags(st1, sec, None))
}

/// Apply an audited runtime helper call: (values c st-after-or-nil). Unaudited helpers always fail closed at
/// Level B (no blind whitelist), whatever the apparent register taint.
pub fn xcb_rt_call(c: XaiCfgMap, st: Val, name: String, idx: i64) -> Val {
    if (name == "rt_x64_wr_slow") {
        xcb_rt_wr_slow(c, st, idx)
    } else {
        let where_ = xcb_where(c, idx);
        let c0 = xcb_rt_self_check(c, st, name, idx);
        let base_args = xcb_arg_avs(st);
        let site = concat(c.get("fn"), "@", idx.to_string());
        let (c1, args) = {
    let nex = xcb_rt_extra_arg_n(name, "x64");
    if (nex > 0) {
        xcb_rt_load_extra(c0, st, 0, nex, where_, base_args)
    } else {
        (c0, base_args)
    }
};
        let (c2, r, handled) = xct_rt_apply(c1, name, args, site, where_);
        if (!al_truthy(&(handled))) {
            (xct_viol(c2, concat(where_, ": call to unaudited runtime helper ", name, " (fail closed)")), None)
        } else if r.is_none() {
            (c2, None)
        } else {
            let (gset0, gclr, xset, xclr) = xav_call_clobber_masks(name, c.get("rt"), HashMap::new());
            let kind = xct_rt_kind(name);
            let gset = (if ((kind == "unbox") || (kind == "box")) { (gset0 | 4038) } else { gset0 });
            let st2 = xcb_clobber(xcb_clobber(xcb_drop_tc_words(st), gset, 0, 0), xset, 16, 0);
            let (c3, st3) = xcb_rt_unk_write(c2, st2, name, args, where_);
            let (c4, st4, r4) = xcb_rt_consume(c3, st3, name, args, r, site, where_);
            (c4, xcb_drop_sv(xcb_kill_below_sp(xcb_set_flags(xcb_set(st4, 0, r4), true, None), xcb_sp(st4))))
        }
    }
}

/// x86-64 runtime helpers read the TCB address back from the self-pointer word gs:[0] for every indexed thread-context
/// access (GC root scans included), so a helper called after a store that may have overwritten that word ("tcself"
/// gone, xcb-tc-self-av) fails closed: it would read and write thread state at an address the model never sees.
pub fn xcb_rt_self_check(c: XaiCfgMap, st: Val, name: String, idx: i64) -> XaiCfgMap {
    let sv = (al_at(st, 0)).get("tcself");
    if ((!sv.is_none()) && (!al_truthy(&(xct_top_like_p(sv))))) {
        c
    } else {
        xct_viol(
            c,
            concat(xcb_where(c, idx), ": runtime helper ", name, " called after a store that may have overwritten the TCB self-pointer gs:[0] (fail closed)")
        )
    }
}

/// Value a runtime helper writes through its first argument (an element set, a strbuf push, an in-place vector
/// transform or the in-place `strbuf-to-str` retag), or nil when it writes nothing through it.
pub fn xcb_rt_write_av(name: String, args: Vec<Val>) -> Val {
    let kind = xct_rt_kind(name);
    if (kind == "vset") {
        xct_arg(args, 2)
    } else if (kind == "sbpush") {
        xct_arg(args, 1)
    } else if (al_truthy(&(xav_str_starts_with_p(name, "rt_fbip_"))) &&
        ((kind == "vntt") ||
            (kind == "vpqmul") ||
            (kind == "vecc") ||
            (kind == "sbstr") ||
            (kind == "sbpush-str") ||
            (kind == "sbpush-slice") ||
            (kind == "argon2-fill") ||
            (kind == "sslot-seal-into") ||
            (kind == "sslot-open-into") ||
            (kind == "sslot-quic-seal") ||
            (kind == "sslot-quic-open"))) {
        xct_sec()
    } else {
        None
    }
}

/// A runtime helper that writes through its first argument (xcb-rt-write-av) writes through a TCB pointer or an
/// unattributed pointer when that argument may be one: (values c st). A TCB pointer makes it a TCB store at an unknown
/// offset (the sink check), and since the helper picks that offset (an index past the block reaches a stack slot or
/// any object) also an unattributed store: every region's field slots are dropped and its bits joined (the "unk"
/// region write) and every stack slot and TCB word ("tcself" included) widened (xcb-unk-store). An unattributed
/// pointer may alias any stack slot or TCB word as a store through it would (xcb-unk-store).
pub fn xcb_rt_unk_write(c: XaiCfgMap, st: Val, name: String, args: Vec<Val>, where_: String) -> Val {
    let v = xcb_rt_write_av(name, args);
    let a0 = xct_arg(args, 0);
    if v.is_none() {
        (c, st)
    } else if al_truthy(&(xca_tc_p(a0))) {
        let c1 = xcb_tc_store_check(c, None, 8, v, where_);
        xcb_unk_store(xct_rg_write_loop(c1, vec!["unk"], None, xct_store_taint(c1, v), None), st, v)
    } else if al_truthy(&(xav_list_any_p(
        (|id: String| -> bool {
            (id == "unk")
        }),
        xct_base_ids(a0)
    ))) {
        xcb_unk_store(c, st, v)
    } else {
        (c, st)
    }
}

/// After `rt_fbip_strbuf_to_str` consumed its builder's block in place (xct-rt-sbstr): (values c st r). The block is
/// now the result string plus a tail the allocator may hand out again (and a collection may move or reuse it), so every
/// pointer into the builder's regions this frame still holds is retired (xcb-dangle), and so is every one a field slot
/// holds (xcb-dangle-fld: an object any frame reaches), the regions join "sbfree" so each caller retires its own frame's
/// pointers too (xcb-user-call), and the result is the fresh string region alone. A builder that may be unattributed
/// fails closed. Every other helper returns st and r unchanged.
pub fn xcb_rt_consume(c: XaiCfgMap, st: Val, name: String, args: Vec<Val>, r: Val, site: String, where_: String) -> Val {
    if (!(name == "rt_fbip_strbuf_to_str")) {
        (c, st, r)
    } else {
        let all = xct_base_ids(xct_arg(args, 0));
        let ids = xav_list_fold(
            (|acc: Vec<Val>, id: String| -> Vec<Val> {
                if ((id == "unk") || (id == "tcb")) {
                    acc
                } else {
                    cons(id, acc)
                }
            }),
            None,
            all
        );
        let rs = xav_list_fold(
            (|acc, id: String| {
                if al_truthy(&(xav_list_any_p(
                    (|d: String| -> bool {
                        (d == id)
                    }),
                    ids
                ))) {
                    acc
                } else {
                    map_put(acc, id, true)
                }
            }),
            map_put(HashMap::new(), site, true),
            map_keys(xct_rs(r))
        );
        (xcb_dangle_fld(if al_truthy(&(xav_list_any_p(
                (|id: String| -> bool {
                    (id == "unk")
                }),
                all
            ))) {
            xct_viol(c, concat(where_, ": ", name, " consumes a builder of unattributed region (fail closed)"))
        } else {
            c
        }, ids), xcb_sbfree_add(xcb_dangle(st, ids), ids), xct_with_rs(r, rs, None))
    }
}

/// Retire every pointer into regions ids that st holds (registers, path-tracked TCB words and frame slots): it gains
/// the unattributed region, so a load through it reads secret and a store through it may reach anything.
pub fn xcb_dangle(st: Val, ids: XaiStrList) -> Val {
    if ids.is_none() {
        st
    } else {
        vec![
            xcb_dangle_map(al_at(st, 0), ids),
            al_at(st, 1),
            xcb_dangle_map(al_at(st, 2), ids),
            al_at(st, 3)
        ]
    }
}

/// Retire every pointer into regions ids that a live field slot holds (xcb-dangle-map over each tracked object of
/// c["fld"]: rt_alloc, inline bump and entry struct objects), bumping "sver" when a slot changes so the rounds rerun
/// every load that read it. The slots are flow-insensitive, so loads before the consumption see the retired value too.
pub fn xcb_dangle_fld(c: XaiCfgMap, ids: XaiStrList) -> XaiCfgMap {
    if ids.is_none() {
        c
    } else {
        xav_list_fold(
            (|acc: XaiCfgMap, id: String| -> XaiCfgMap {
                if (!(al_truthy(&(xct_fld_live_p(acc, id))))) {
                    acc
                } else {
                    let m = acc.get("fld").get(id);
                    let m2 = xcb_dangle_map(m, ids);
                    if (xcb_ser_map(m) == xcb_ser_map(m2)) {
                        acc
                    } else {
                        map_put(map_put(acc, "fld", map_put(acc.get("fld"), id, m2)), "sver", al_wrap((al_map_get_or(acc, "sver", 0) + 1)))
                    }
                }
            }),
            c,
            map_keys(c.get("fld"))
        )
    }
}

/// xcb-dangle over one register or slot map ("sbfree" itself is kept); "unk" among ids matches every pointer.
pub fn xcb_dangle_map(m: XctAmap, ids: XaiStrList) -> XctAmap {
    xav_list_fold(
        (|acc: XctAmap, k| -> XctAmap {
            let v = m.get(k);
            if ((!(k == "sbfree")) &&
                (!xct_rs(v).is_none()) &&
                al_truthy(&(xav_list_any_p(
                    (|id: String| -> bool {
                        ((id == "unk") || xct_rs(v).contains_key(id))
                    }),
                    ids
                )))) {
                map_put(acc, k, xct_with_rs(v, xct_rs_add_unk(xct_rs(v)), xct_so(v)))
            } else {
                acc
            }
        }),
        m,
        map_keys(m)
    )
}

/// Empty "sbfree" set (regions whose blocks this activation consumed): the dummy region "-" keeps it a pointer-like
/// region set, so a join is the union.
pub fn xcb_sbfree0() -> Val {
    xct_mk(None, 0, 0, None, None, map_put(HashMap::new(), "-", true), None)
}

/// The regions of st's "sbfree" set, "-" excluded.
pub fn xcb_sbfree_ids(st: Val) -> XaiStrList {
    let v = (al_at(st, 0)).get("sbfree");
    if v.is_none() {
        None
    } else {
        xav_list_fold(
            (|acc: Vec<Val>, id: String| -> Vec<Val> {
                if (id == "-") {
                    acc
                } else {
                    cons(id, acc)
                }
            }),
            None,
            map_keys(xct_rs(v))
        )
    }
}

/// Add regions ids to st's "sbfree" set.
pub fn xcb_sbfree_add(st: Val, ids: XaiStrList) -> Val {
    if ids.is_none() {
        st
    } else {
        let v = al_map_get_or(al_at(st, 0), "sbfree", xcb_sbfree0());
        vec![
            map_put(al_at(st, 0), "sbfree", xct_with_rs(
                v,
                xav_list_fold(
                    (|acc, id: String| {
                        map_put(acc, id, true)
                    }),
                    xct_rs(v),
                    ids
                ),
                None
            )),
            al_at(st, 1),
            al_at(st, 2),
            al_at(st, 3)
        ]
    }
}

/// Safe 61-bit fixnum sum a + b, returning nil if either operand is not a fixnum or the sum overflows/underflows.
pub fn xcb_fx_add(a: Val, b: Val) -> Option<i64> {
    if ((!al_truthy(&(fixnump(a)))) || (!al_truthy(&(fixnump(b))))) {
        None
    } else if (b >= 0) {
        if (a <= al_wrap((1152921504606846975 - b))) {
            al_wrap((a + b))
        } else {
            None
        }
    } else {
        if (a >= al_wrap((-1152921504606846976 - b))) {
            al_wrap((a + b))
        } else {
            None
        }
    }
}

/// Safe 61-bit fixnum difference a - b, returning nil if either operand is not a fixnum or the result overflows/underflows.
pub fn xcb_fx_sub(a: Val, b: Val) -> Option<i64> {
    if ((!al_truthy(&(fixnump(a)))) || (!al_truthy(&(fixnump(b))))) {
        None
    } else if (b >= 0) {
        if (a >= al_wrap((-1152921504606846976 + b))) {
            al_wrap((a - b))
        } else {
            None
        }
    } else {
        if (a <= al_wrap((1152921504606846975 + b))) {
            al_wrap((a - b))
        } else {
            None
        }
    }
}

/// Rebase stack-offset pointers in a register map by delta (-entry-off into a callee frame, or +entry-off back to the
/// caller); pointers whose rebased offset overflows 61-bit fixnums or falls below floor become unattributed.
pub fn xcb_rebase(m: XctAmap, delta: Val, floor: Val) -> XctAmap {
    xav_list_fold(
        (|acc: XctAmap, k| -> XctAmap {
            let v = m.get(k);
            let so = xct_so(v);
            if so.is_none() {
                map_put(acc, k, v)
            } else {
                let nso = xcb_fx_add(so, delta);
                if (nso.is_none() || ((!floor.is_none()) && (nso < floor))) {
                    map_put(acc, k, xct_with_rs(v, xct_rs_add_unk(xct_rs(v)), None))
                } else {
                    map_put(acc, k, xct_with_rs(v, xct_rs(v), nso))
                }
            }
        }),
        HashMap::new(),
        map_keys(m)
    )
}

/// Call a module MIR function (direct call or tail jump) from state st with the callee entry stack pointer at caller
/// offset entry-off: (values c caller-state-after-or-nil). The stack pointer register key is the context's "spreg"
/// (rsp = 4 on x86-64, sp = 31 on AArch64); x86-64 also propagates relative entry rsp mod 16 into the callee key.
/// The callee starts with an empty "sbfree" set; the builders it consumed (xcb-rt-consume) retire the pointers to
/// them in this frame's slots (its registers come back retired) and join this activation's set.
pub fn xcb_user_call(c: XaiCfgMap, st: Val, lbl: String, entry_off: i64, tail_p: bool, idx: i64) -> Val {
    let neg_off = xcb_fx_sub(0, entry_off);
    if neg_off.is_none() {
        (xct_viol(c, concat(xcb_where(c, idx), ": call stack offset overflow (fail closed)")), None)
    } else {
        let spk = al_map_get_or(c, "spreg", 4);
        let sp = xct_so(xcb_reg(st, spk));
        let st_live = xcb_kill_below_sp(st, sp);
        let cregs = xcb_rebase(al_at(st, 0), neg_off, None);
        let cst = vec![
            map_put(map_put(cregs, spk, xct_mk(None, 0, 0, None, None, None, 0)), "sbfree", xcb_sbfree0()),
            vec![true, None, None],
            HashMap::new(),
            HashMap::new()
        ];
        let cmod = if (c.get("arch") == "a64") {
            None
        } else {
            {
                let m = c.get("spmod");
                if m.is_none() {
                    None
                } else {
                    (al_wrap((m + (entry_off & 15))) & 15)
                }
            }
        };
        let (c2, ex) = xcb_call_fn(c, lbl, cst, cmod);
        if ex.is_none() {
            (c2, None)
        } else {
            let back = xcb_rebase(al_at(ex, 0), entry_off, (if al_truthy(&(tail_p)) { None } else { sp }));
            let regs = map_put((if al_truthy(&(tail_p)) { back } else { map_put(back, spk, xcb_reg(st, spk)) }), "sbfree", al_map_get_or(al_at(st, 0), "sbfree", xcb_sbfree0()));
            let fr = xcb_sbfree_ids(ex);
            (c2, xcb_after_call(c2, xcb_sbfree_add(vec![regs, vec![true, None, None], xcb_dangle_map(al_at(st_live, 2), fr), HashMap::new()], fr)))
        }
    }
}

/// Caller slots after a module call: once any store went through an unattributed pointer ("unkwr"), a callee may have
/// overwritten any caller slot, so each is joined with what xcb-unk-store joins into the storing frame: no known bits,
/// secret taint once such a store was secret ("unkst"), the unattributed region once one stored a pointer ("unkptr").
pub fn xcb_after_call(c: XaiCfgMap, st: Val) -> Val {
    if (al_truthy(&(c.get("unkwr"))) || al_truthy(&(c.get("unkst")))) {
        xcb_taint_slots(st, xcb_cur_sp(c, st), xct_mk(
            c.get("unkst"),
            0,
            0,
            None,
            None,
            (if al_truthy(&(c.get("unkptr"))) { xct_unk_rs() } else { None }),
            None
        ))
    } else {
        st
    }
}

/// Record a function exit state (ret or tail transfer).
pub fn xcb_add_exit(c: XaiCfgMap, st: Val) -> XaiCfgMap {
    if st.is_none() {
        c
    } else {
        let old = c.get("exit");
        let nv = xcb_join(old, st, al_map_get_or(c, "spreg", 4));
        if ((!old.is_none()) && (xcb_ser(old) == xcb_ser(nv))) {
            c
        } else {
            map_put(map_put(c, "exit", nv), "chg", true)
        }
    }
}

/// True when a branch stays inside the current function, not when it targets a module function entry.
pub fn xcb_local_tgt_p(c: XaiCfgMap, tgt: Val) -> bool {
    (c.get("lmap").contains_key(tgt) && (!(stringp(tgt) && c.get("mfns").contains_key(tgt))))
}

/// A runtime target must be external, not shadowed by a function entry or textual label in the dump.
pub fn xcb_rt_target_p(c: XaiCfgMap, tgt: String) -> bool {
    if al_truthy(&(xav_str_starts_with_p(tgt, "rt_"))) {
        (
            (!c.get("mfns").contains_key(tgt)) &&
            ((!c.get("lmap").contains_key(tgt)) && (!c.get("mlbls").contains_key(tgt)))
        )
    } else {
        None
    }
}

/// The relaxed frame rule is exclusive to external traps audited as non-returning.
pub fn xcb_rt_abort_tgt_p(c: XaiCfgMap, tgt: String) -> bool {
    (if al_truthy(&(xcb_rt_target_p(c, tgt))) { (xct_rt_kind(tgt) == "abort") } else { None })
}

/// Direct call (9): module function, audited runtime helper, or fail closed.
pub fn xcb_step_call(c: XaiCfgMap, st: Val, ins: Val, idx: i64) -> Val {
    let al = xav_list_len(ins);
    let tgt = nth(1, ins);
    let sp = xcb_sp(st);
    let eoff = (if sp.is_none() { None } else { xcb_fx_sub(sp, 8) });
    if (!((al == 2) && stringp(tgt))) {
        (xct_viol(c, concat(xcb_where(c, idx), ": invalid call target operand (fail closed)")), st, 3, None)
    } else if sp.is_none() {
        (xct_viol(c, concat(xcb_where(c, idx), ": call with untracked stack pointer")), st, 3, None)
    } else if (sp > 0) {
        (xct_viol(c, concat(xcb_where(c, idx), ": call with stack pointer above entry frame (fail closed)")), st, 3, None)
    } else if eoff.is_none() {
        (xct_viol(c, concat(xcb_where(c, idx), ": call stack offset underflow (fail closed)")), st, 3, None)
    } else if (stringp(tgt) && c.get("mfns").contains_key(tgt)) {
        let (c2, st2) = xcb_user_call(c, st, tgt, eoff, None, idx);
        if st2.is_none() {
            (c2, st, 3, None)
        } else {
            (c2, st2, 0, None)
        }
    } else if (stringp(tgt) && al_truthy(&(xcb_rt_target_p(c, tgt)))) {
        let (c2, st2) = xcb_rt_call(c, st, tgt, idx);
        if st2.is_none() {
            (c2, st, 3, None)
        } else {
            (c2, st2, 0, None)
        }
    } else if (stringp(tgt) && al_truthy(&(c.get("rt-mode"))) && ((tgt == "getenv") || (tgt == "getauxval"))) {
        let (c2, st2) = xcb_rt_ext_call(c, st, tgt, idx, None);
        if st2.is_none() {
            (c2, st, 3, None)
        } else {
            (c2, st2, 0, None)
        }
    } else {
        (xct_viol(
            c,
            concat(xcb_where(c, idx), ": call to unknown target ", tgt.to_string(), " (fail closed)")
        ), st, 3, None)
    }
}

/// Tail transfer to an external label (jmp/jcc to "xfn_N" or "rt_x"): the callee's exit is this function's exit.
/// Returning transfers require a public balanced stack pointer (sp == 0, matching ret); noreturn abort traps permit
/// an active private frame (sp <= 0) while still rejecting an untracked, secret, or above-entry stack pointer.
pub fn xcb_tail(c: XaiCfgMap, st: Val, tgt: String, idx: i64) -> Val {
    let spv = xcb_reg(st, 4);
    let sp = xct_so(spv);
    let mfn_p = c.get("mfns").contains_key(tgt);
    let abort_p = xcb_rt_abort_tgt_p(c, tgt);
    if (tgt == "rt_x64_wr_slow") {
        xct_viol(
            c,
            concat(xcb_where(c, idx), ": forbidden tail jump to call-only runtime leaf rt_x64_wr_slow (fail closed)")
        )
    } else if (sp.is_none() || al_truthy(&(xct_s(spv)))) {
        xct_viol(
            c,
            concat(xcb_where(c, idx), ": tail transfer with untracked or secret stack pointer (fail closed)")
        )
    } else if (sp > 0) {
        xct_viol(
            c,
            concat(xcb_where(c, idx), ": tail transfer with stack pointer above entry frame (fail closed)")
        )
    } else if ((!al_truthy(&(abort_p))) && (!(sp == 0))) {
        xct_viol(
            c,
            concat(xcb_where(c, idx), ": tail transfer with unbalanced stack pointer (fail closed)")
        )
    } else if al_truthy(&(mfn_p)) {
        let (c2, ex) = xcb_user_call(c, st, tgt, sp, true, idx);
        xcb_add_exit(c2, ex)
    } else if al_truthy(&(xcb_rt_target_p(c, tgt))) {
        let (c2, st2) = xcb_rt_call(c, st, tgt, idx);
        xcb_add_exit(c2, st2)
    } else {
        xct_viol(
            c,
            concat(xcb_where(c, idx), ": jump to unknown target ", tgt.to_string(), " (fail closed)")
        )
    }
}

/// True when the instructions from i form a declassified result-selection tail: constant/stack moves, frame
/// teardown and a ret (following local jumps), with no data-dependent memory access or call (depth-bounded).
pub fn xcb_pure_tail_p(c: XaiCfgMap, i: i64, n: i64) -> bool {
    let iv = c.get("iv");
    let ins = (if (i < iv.len()) { al_at(iv, i) } else { None });
    let op = (if ins.is_none() { -1 } else { nth(0, ins) });
    if (ins.is_none() || (n > 32) || (xav_list_len(ins) < 1)) {
        None
    } else if (op == 21) {
        true
    } else if ((op == 0) || (op == 4) || (op == 1) || (op == 16) || (op == 150) || (op == 19)) {
        xcb_pure_tail_p(c, al_wrap((i + 1)), al_wrap((n + 1)))
    } else if ((op == 2) && (xav_list_len(ins) == 4) && ((nth(2, ins) == 5) || (nth(2, ins) == 4))) {
        xcb_pure_tail_p(c, al_wrap((i + 1)), al_wrap((n + 1)))
    } else if (((op == 7) || (op == 8)) &&
        (xav_list_len(ins) == 2) &&
        al_truthy(&(xcb_local_tgt_p(c, nth(1, ins))))) {
        xcb_pure_tail_p(c, c.get("lmap").get(nth(1, ins)), al_wrap((n + 1)))
    } else {
        None
    }
}

/// Conditional jump: decided conditions prune an edge; an undecided secret condition is a sink unless the function
/// result is declassified and both successors are pure result-selection tails. Enforces canonical condition codes.
pub fn xcb_step_jcc(c: XaiCfgMap, st: Val, ins: Val, idx: i64) -> Val {
    if (!((xav_list_len(ins) == 3) &&
        al_truthy(&(xcb_cc_ok_p(nth(1, ins)))) &&
        al_truthy(&(xav_lbl_operand_ok_p(nth(2, ins)))))) {
        (xct_viol(
            c,
            concat(xcb_where(c, idx), ": invalid x86-64 jcc condition code or operand (fail closed)")
        ), st, 3, None)
    } else {
        let fl = xcb_flags(st);
        let dec = xcb_decide(nth(1, ins), al_at(fl, 1));
        let tgt = nth(2, ins);
        let local = xcb_local_tgt_p(c, tgt);
        let sel = if al_truthy(&(local)) {
            if al_truthy(&(xct_declass_p(c, c.get("fnname")))) {
                if al_truthy(&(xcb_pure_tail_p(c, c.get("lmap").get(tgt), 0))) {
                    xcb_pure_tail_p(c, al_wrap((idx + 1)), 0)
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        };
        let cc = xcb_cc(nth(1, ins));
        let pub_o = (pairp(al_at(fl, 1)) && ((head(al_at(fl, 1)) == "pub-o") && ((cc == "o") || (cc == "no"))));
        let c1 = if ((dec < 0) && al_truthy(&(al_at(fl, 0))) && (!al_truthy(&(pub_o))) && (!al_truthy(&(sel)))) {
            xct_viol(
                c,
                concat(xcb_where(c, idx), ": jcc ", (nth(1, ins)).to_string(), " on secret RFLAGS (secret branch)")
            )
        } else {
            c
        };
        xcb_jcc_out(c, c1, xcb_edge_states(st, xcb_sp(st), cc, fl), ins, idx, dec, tgt, local)
    }
}

/// Tighten exclusive unsigned upper bound (slot 12) on registers/slots holding the compared VN when an unsigned
/// compare edge proves `0 <=u x < u`, or a signed compare edge proves `x <s u` on an already non-negative `x`.
pub fn xcb_uub_refine(st: Val, sp: Val, fl: Val, cc: String, taken_p: bool) -> Val {
    let x = al_at(fl, 2);
    let k = xcb_flags_k(fl);
    let uns_u = (if (al_truthy(&(al_at(fl, 0))) || (!pairp(x)) || k.is_none()) { None } else { (if ((!al_truthy(&(taken_p))) && (cc == "ae")) { k } else { (if ((!al_truthy(&(taken_p))) && (cc == "a")) { al_wrap((k + 1)) } else { (if (al_truthy(&(taken_p)) && (cc == "b")) { k } else { (if (al_truthy(&(taken_p)) && (cc == "be")) { al_wrap((k + 1)) } else { None }) }) }) }) });
    let sgn_u = (if ((!uns_u.is_none()) || al_truthy(&(al_at(fl, 0))) || (!pairp(x)) || k.is_none()) { None } else { (if ((!al_truthy(&(taken_p))) && (cc == "ge")) { k } else { (if ((!al_truthy(&(taken_p))) && (cc == "g")) { al_wrap((k + 1)) } else { (if (al_truthy(&(taken_p)) && (cc == "l")) { k } else { (if (al_truthy(&(taken_p)) && (cc == "le")) { al_wrap((k + 1)) } else { None }) }) }) }) });
    let u = (if (!uns_u.is_none()) { uns_u } else { sgn_u });
    let need_nn = uns_u.is_none();
    if (u.is_none() || (u <= 0)) {
        st
    } else {
        xcb_vn_map(st, sp, head(x), (|v| {
            if ((!al_truthy(&(xct_s(v)))) &&
                al_truthy(&(xct_scalar_p(v))) &&
                ((!al_truthy(&(need_nn))) || al_truthy(&(xct_nn(v))))) {
                let old = xct_uub(v);
                map_put(xct_with_nn(v), 12, (if (numberp(old) && (old < u)) { old } else { u }))
            } else {
                v
            }
        }))
    }
}

/// (fallthrough-state . taken-state) of a conditional branch on canonical cc: unsigned non-negativity and upper-bound
/// facts on the edge where x <u n or x <=u n holds plus signed upper bounds (`xcb-ub-refine`) where x < K or x <= K holds.
pub fn xcb_edge_states(st: Val, sp: Val, cc: String, fl: Val) -> Val {
    let sg = ((!(al_truthy(&(al_at(fl, 0))))) && (pairp(al_at(fl, 2)) && (tail(al_at(fl, 2)) == "sgn")));
    cons(
        xcb_uub_refine(xcb_ub_refine(xcb_fall_facts(if (al_truthy(&(sg)) && (cc == "s")) {
            xcb_sgn_refine(st, sp, head(al_at(fl, 2)))
        } else {
            st
        }, sp, ((cc == "ae") || (cc == "a")), fl), sp, fl, ((cc == "ge") || (cc == "g"))), sp, fl, cc, None),
        xcb_uub_refine(xcb_ub_refine(xcb_fall_facts(if (al_truthy(&(sg)) && (cc == "ns")) {
            xcb_sgn_refine(st, sp, head(al_at(fl, 2)))
        } else {
            st
        }, sp, ((cc == "b") || (cc == "be")), fl), sp, fl, ((cc == "l") || (cc == "le"))), sp, fl, cc, true)
    )
}

/// Compare right-operand bound recorded in the flags: 2 for a public non-negative fixnum scalar, t for a public
/// non-negative scalar, else nil.
pub fn xcb_bnd(b: Val) -> Val {
    if (al_truthy(&(xct_s(b))) || (!xct_rs(b).is_none()) || (!xct_so(b).is_none())) {
        None
    } else if (al_truthy(&(xct_nn(b))) && al_truthy(&(xct_fx(b)))) {
        2
    } else if al_truthy(&(xct_nn(b))) {
        true
    } else {
        None
    }
}

/// Refinement of an edge on which the last public compare x <u n or x <=u n holds (holds-p): x is non-negative when
/// n is, and when n is a non-negative fixnum every scalar register or active pure-public slot holding x's VN is too.
pub fn xcb_fall_facts(st: Val, sp: Val, holds_p: bool, fl: Val) -> Val {
    let x = al_at(fl, 2);
    if ((!(al_truthy(&(al_at(fl, 0))))) &&
        pairp(x) &&
        (al_eq(tail(x), true) || (tail(x) == 2)) &&
        al_truthy(&(holds_p))) {
        let st1 = vec![al_at(st, 0), al_at(st, 1), al_at(st, 2), map_put(al_at(st, 3), concat("nn", head(x)), true)];
        if (tail(x) == 2) {
            xcb_vn_map(st1, sp, head(x), (|v| {
                xct_with_nn(map_put(v, 4, true))
            }))
        } else {
            st1
        }
    } else {
        st
    }
}

/// Control result of a conditional jump given its decision and its (fallthrough . taken) edge states.
pub fn xcb_jcc_out(c0: XaiCfgMap, c1: XaiCfgMap, sts: Val, ins: Val, idx: i64, dec: i64, tgt: Val, local: Val) -> Val {
    let c = c0;
    let st = head(sts);
    if (dec == 0) {
        (c1, st, 0, None)
    } else if (al_truthy(&(local)) && (dec == 1)) {
        (c1, tail(sts), 2, c.get("lmap").get(tgt))
    } else if al_truthy(&(local)) {
        (xcb_propagate(c1, c.get("lmap").get(tgt), tail(sts)), st, 0, None)
    } else if stringp(tgt) {
        let c2 = xcb_tail(c1, tail(sts), tgt, idx);
        (c2, st, (if (dec == 1) { 3 } else { 0 }), None)
    } else {
        (xct_viol(c1, concat(xcb_where(c, idx), ": jcc to unknown label ", tgt.to_string())), st, 3, None)
    }
}

/// Resolve a list of jump-table target labels to local instruction indices ('bad when any target is unresolved).
pub fn xcb_jtbl_resolve(c: XaiCfgMap, tgts: Vec<Val>) -> Val {
    xav_list_fold(
        (|acc, tg| -> Val {
            let k = (if numberp(tg) { tg } else { (if (stringp(tg) && c.get("lmap").contains_key(tg)) { tg } else { (if (stringp(tg) && (tg.len() > 0) && al_truthy(&(xav_all_digits_p(tg, 0, tg.len())))) { xcb_digits(tg, 0, 0) } else { None }) }) });
            if (al_eq(acc, sym("bad")) || k.is_none() || (!c.get("lmap").contains_key(k))) {
                sym("bad")
            } else {
                cons(c.get("lmap").get(k), acc)
            }
        }),
        None,
        tgts
    )
}

/// Jump-table targets (local label names, numeric labels or digit strings) of the current function as instruction
/// indices ('bad when any is unresolved).
pub fn xcb_jtbl_idxs(c: XaiCfgMap) -> Val {
    let tgts = xav_list_fold(
        (|acc: Vec<Val>, jt| -> Vec<Val> {
            xav_append_fast((if pairp(jt) { tail(jt) } else { None }), acc)
        }),
        None,
        c.get("jtbls")
    );
    xcb_jtbl_resolve(c, tgts)
}

/// Instruction indices of the specific jump table tlbl of the current function, or nil/'bad when absent or unresolved.
pub fn xcb_jtbl_idxs_for(c: XaiCfgMap, tlbl: String) -> Val {
    let tgts = xav_list_fold(
        (|acc: Vec<Val>, jt| -> Vec<Val> {
            if (pairp(jt) && (head(jt) == tlbl)) {
                xav_append_fast(tail(jt), acc)
            } else {
                acc
            }
        }),
        None,
        c.get("jtbls")
    );
    if tgts.is_none() {
        None
    } else {
        xcb_jtbl_resolve(c, tgts)
    }
}

/// Unconditional and indirect control transfers (jmp, jmp-r, call-r, ret). Indirect jmp (op 60) requires the target
/// GPR (0..15) to hold a value loaded from an audited jump table of this function.
pub fn xcb_step_jmp(c: XaiCfgMap, st: Val, ins: Val, idx: i64) -> Val {
    let op = nth(0, ins);
    let al = xav_list_len(ins);
    if (op == 21) {
        if (!(al == 1)) {
            (xct_viol(c, concat(xcb_where(c, idx), ": malformed ret arity (fail closed)")), st, 3, None)
        } else if ((!xcb_sp(st).is_none()) && (xcb_sp(st) == 0)) {
            (xcb_add_exit(c, st), st, 3, None)
        } else {
            (xct_viol(c, concat(xcb_where(c, idx), ": ret with unbalanced or untracked stack (fail closed)")), st, 3, None)
        }
    } else if ((op == 7) || (op == 8)) {
        if (!((al == 2) && al_truthy(&(xav_lbl_operand_ok_p(nth(1, ins)))))) {
            (xct_viol(c, concat(xcb_where(c, idx), ": invalid jump target operand (fail closed)")), st, 3, None)
        } else if al_truthy(&(xcb_local_tgt_p(c, nth(1, ins)))) {
            (c, st, 2, c.get("lmap").get(nth(1, ins)))
        } else if ((op == 7) && stringp(nth(1, ins))) {
            (xcb_tail(c, st, nth(1, ins), idx), st, 3, None)
        } else {
            (xct_viol(
                c,
                concat(xcb_where(c, idx), ": jump to unknown target ", (nth(1, ins)).to_string(), " (fail closed)")
            ), st, 3, None)
        }
    } else if (op == 59) {
        if (!((al == 2) && al_truthy(&(xav_reg_ok_p(nth(1, ins)))))) {
            (xct_viol(c, concat(xcb_where(c, idx), ": invalid target register in indirect call (fail closed)")), st, 3, None)
        } else {
            (xct_viol(
                c,
                concat(xcb_where(c, idx), if al_truthy(&(xct_s(xcb_reg(st, nth(1, ins))))) {
                    ": indirect call on secret target register"
                } else {
                    ": indirect call (unaudited control transfer, fail closed)"
                })
            ), st, 3, None)
        }
    } else if (op == 60) {
        if (!((al == 2) && al_truthy(&(xav_reg_ok_p(nth(1, ins)))))) {
            (xct_viol(c, concat(xcb_where(c, idx), ": invalid target register in indirect jmp (fail closed)")), st, 3, None)
        } else if al_truthy(&(xct_s(xcb_reg(st, nth(1, ins))))) {
            (xct_viol(c, concat(xcb_where(c, idx), ": indirect jmp on secret target register")), st, 3, None)
        } else {
            let tlbl = xcb_jtt_of(st, nth(1, ins));
            let js = if (tlbl.is_none() ||
                    al_truthy(&(c.get("unkwr"))) ||
                    c.get("store").contains_key(concat("g:", tlbl))) {
                None
            } else {
                xcb_jtbl_idxs_for(c, tlbl)
            };
            if (al_eq(js, sym("bad")) || js.is_none()) {
                (xct_viol(c, concat(xcb_where(c, idx), ": indirect jmp without audited jump table (fail closed)")), st, 3, None)
            } else {
                (xav_list_fold(
                    (|acc: XaiCfgMap, j: i64| -> XaiCfgMap {
                        xcb_propagate(acc, j, st)
                    }),
                    c,
                    js
                ), st, 3, None)
            }
        }
    } else {
        (xct_viol(c, concat(xcb_where(c, idx), ": malformed jump")), st, 3, None)
    }
}

/// rsp-relative ALU forms (sub/add rsp, imm32; and rsp, -8/-16 using tracked entry rsp mod 16, fail closed on unknown/overflow).
pub fn xcb_step_rsp(c: XaiCfgMap, st: Val, ins: Val, idx: i64) -> Val {
    let op = nth(0, ins);
    let sp = xcb_sp(st);
    let k = nth(2, ins);
    if (!(xav_list_len(ins) == 3)) {
        (xct_viol(c, concat(xcb_where(c, idx), ": malformed rsp arithmetic arity (fail closed)")), st, 3, None)
    } else if sp.is_none() {
        (xct_viol(c, concat(xcb_where(c, idx), ": untracked stack pointer (fail closed)")), st, 3, None)
    } else if (!al_truthy(&(xav_i32_ok_p(k)))) {
        (xct_viol(
            c,
            concat(xcb_where(c, idx), ": unmodeled rsp arithmetic: immediate out of x86-64 i32 range (fail closed)")
        ), st, 3, None)
    } else if ((op == 12) || (op == 11)) {
        let nsp = (if (op == 12) { xcb_fx_sub(sp, k) } else { xcb_fx_add(sp, k) });
        if nsp.is_none() {
            (xct_viol(c, concat(xcb_where(c, idx), ": rsp arithmetic offset overflow (fail closed)")), st, 3, None)
        } else {
            (c, xcb_set_flags(xcb_set_sp(st, nsp), None, None), 0, None)
        }
    } else if ((op == 31) && ((k == -16) || (k == -8))) {
        let m = c.get("spmod");
        if m.is_none() {
            (xct_viol(
                c,
                concat(xcb_where(c, idx), ": rsp alignment mask with unknown entry rsp mod 16 (fail closed)")
            ), st, 3, None)
        } else {
            let adj = (al_wrap((m + (sp & 15))) & al_wrap((0 - al_wrap((k + 1)))));
            let nsp = xcb_fx_sub(sp, adj);
            if nsp.is_none() {
                (xct_viol(c, concat(xcb_where(c, idx), ": rsp alignment offset underflow (fail closed)")), st, 3, None)
            } else {
                (c, xcb_set_flags(xcb_set_sp(st, nsp), None, None), 0, None)
            }
        }
    } else {
        (xct_viol(c, concat(xcb_where(c, idx), ": unmodeled rsp arithmetic (fail closed)")), st, 3, None)
    }
}

/// Dispatch one MIR instruction: (values c st ctl tgt) with ctl 0 fallthrough, 1 conditional edge to tgt plus
/// fallthrough, 2 jump to tgt, 3 stop. Unmodeled opcodes fail closed.
pub fn xcb_step(c: XaiCfgMap, st: Val, ins: Val, idx: i64) -> Val {
    let op = (if (xav_list_len(ins) >= 1) { head(ins) } else { None });
    if (!al_truthy(&(fixnump(op)))) {
        (xct_viol(c, concat(xcb_where(c, idx), ": malformed or non-numeric MIR opcode")), st, 3, None)
    } else if (op == 0) {
        (c, st, 0, None)
    } else if (((op == 11) || (op == 12) || (op == 31)) && (nth(1, ins) == 4)) {
        xcb_step_rsp(c, st, ins, idx)
    } else if al_truthy(&(xav_list_any_p(
        (|x: i64| -> bool {
            (x == op)
        }),
        vec![11, 12, 23, 24, 25, 26, 27, 31, 32, 33, 37, 266]
    ))) {
        xcb_step_alu(c, st, ins, idx)
    } else if ((op == 34) || (op == 35) || (op == 36)) {
        xcb_step_shift_k(c, st, ins, idx)
    } else if ((op == 57) || (op == 58) || (op == 67)) {
        xcb_step_shift_cl(c, st, ins, idx)
    } else if ((op == 10) || (op == 22) || (op == 13) || (op == 28) || (op == 263)) {
        xcb_step_cmp(c, st, ins, idx)
    } else if ((op == 29) || (op == 30) || (op == 76) || (op == 140)) {
        xcb_step_flag_use(c, st, ins, idx)
    } else if al_truthy(&(xav_list_any_p(
        (|x: i64| -> bool {
            (x == op)
        }),
        vec![1, 4, 14, 56, 141, 145, 148, 163]
    ))) {
        xcb_step_mov(c, st, ins, idx)
    } else if al_truthy(&(xav_list_any_p(
        (|x: i64| -> bool {
            (x == op)
        }),
        vec![52, 61, 62, 63, 64, 65, 66, 238, 69, 77, 78, 189, 137, 138, 207, 139]
    ))) {
        xcb_step_unary(c, st, ins, idx)
    } else if al_truthy(&(xav_list_any_p(
        (|x: i64| -> bool {
            (x == op)
        }),
        vec![
            2,
            3,
            18,
            19,
            20,
            38,
            39,
            40,
            41,
            42,
            43,
            44,
            187,
            45,
            188,
            190,
            196,
            197,
            210,
            211,
            245,
            246,
            247,
            248,
            81,
            95,
            96,
            97,
            98,
            106,
            107,
            111,
            114,
            115,
            120,
            121,
            122,
            126,
            127,
            128,
            134,
            135,
            136,
            142,
            143,
            144,
            151,
            171,
            261
        ]
    ))) {
        xcb_step_mem(c, st, ins, idx)
    } else if al_truthy(&(xav_list_any_p(
        (|x: i64| -> bool {
            (x == op)
        }),
        vec![15, 16, 17, 70, 71, 150, 180]
    ))) {
        xcb_step_global(c, st, ins, idx)
    } else if ((op == 5) || (op == 6)) {
        xcb_step_jcc(c, st, ins, idx)
    } else if (op == 9) {
        xcb_step_call(c, st, ins, idx)
    } else if al_truthy(&(xav_list_any_p(
        (|x: i64| -> bool {
            (x == op)
        }),
        vec![7, 8, 21, 59, 60]
    ))) {
        xcb_step_jmp(c, st, ins, idx)
    } else if (op == 105) {
        if (xav_list_len(ins) == 1) {
            (c, xcb_vzeroupper(st, 0), 0, None)
        } else {
            (xct_viol(c, concat(xcb_where(c, idx), ": malformed vzeroupper arity (fail closed)")), st, 3, None)
        }
    } else if ((op == 75) || (op == 51)) {
        if (xav_list_len(ins) == 1) {
            (c, st, 0, None)
        } else {
            (xct_viol(c, concat(xcb_where(c, idx), ": malformed nop/align arity (fail closed)")), st, 3, None)
        }
    } else if ((op == 191) || (op == 267)) {
        let al = xav_list_len(ins);
        if ((al == 1) || ((al == 2) && al_truthy(&(fixnump(nth(1, ins)))))) {
            (c, st, 0, None)
        } else {
            (xct_viol(c, concat(xcb_where(c, idx), ": malformed align operand (fail closed)")), st, 3, None)
        }
    } else if ((op == 54) || (op == 55) || (op == 73)) {
        xcb_step_zc_ops(c, st, ins, idx)
    } else if al_truthy(&(xcb_simd_op_p(op))) {
        xcb_step_simd(c, st, ins, idx)
    } else {
        (xct_viol(c, concat(xcb_where(c, idx), ": unmodeled MIR opcode ", op.to_string(), " (fail closed)")), st, 3, None)
    }
}

/// Extract canonical cross-label GPR equality map from loc (mapping r -> smallest equal GPR rep < r), skipping sp and hp.
pub fn xcb_loc_eq(loc: XctAmap, n: i64, sp: i64, hp: i64) -> XctAmap {
    xcb_loc_eq_loop(loc, 0, n, sp, hp, HashMap::new(), HashMap::new())
}

/// Tail loop for xcb-loc-eq: seen maps vn -> smallest GPR holding vn; out maps r -> rep for rep < r.
pub fn xcb_loc_eq_loop(loc: XctAmap, r: i64, n: i64, sp: i64, hp: i64, seen: XctAmap, out: XctAmap) -> XctAmap {
    if (r >= n) {
        out
    } else if ((r == sp) || (r == hp)) {
        xcb_loc_eq_loop(loc, al_wrap((r + 1)), n, sp, hp, seen, out)
    } else {
        let vn = loc.get(r);
        if vn.is_none() {
            xcb_loc_eq_loop(loc, al_wrap((r + 1)), n, sp, hp, seen, out)
        } else if seen.contains_key(vn) {
            xcb_loc_eq_loop(loc, al_wrap((r + 1)), n, sp, hp, seen, map_put(out, r, seen.get(vn)))
        } else {
            xcb_loc_eq_loop(loc, al_wrap((r + 1)), n, sp, hp, map_put(seen, vn, r), out)
        }
    }
}

/// Canonical representative of GPR r in equality map eq (r itself when absent).
pub fn xcb_eq_rep(eq: XctAmap, r: i64) -> i64 {
    al_map_get_or(eq, r, r)
}

/// Intersection of two canonical GPR equality maps: r1 == r2 holds iff it holds in both a and b.
pub fn xcb_eq_inter(a: XctAmap, b: XctAmap, n: i64) -> XctAmap {
    xcb_eq_inter_loop(a, b, 0, n, HashMap::new(), HashMap::new())
}

/// Tail loop for xcb-eq-inter: groups registers by (rep-in-a, rep-in-b) pair.
pub fn xcb_eq_inter_loop(a: XctAmap, b: XctAmap, r: i64, n: i64, seen: XctAmap, out: XctAmap) -> XctAmap {
    if (r >= n) {
        out
    } else {
        let k = concat((xcb_eq_rep(a, r)).to_string(), ":", (xcb_eq_rep(b, r)).to_string());
        if seen.contains_key(k) {
            xcb_eq_inter_loop(a, b, al_wrap((r + 1)), n, seen, map_put(out, r, seen.get(k)))
        } else {
            xcb_eq_inter_loop(a, b, al_wrap((r + 1)), n, map_put(seen, k, r), out)
        }
    }
}

/// Canonical string of a GPR equality map (for fixpoint change detection).
pub fn xcb_ser_eq(eq: XctAmap) -> String {
    xav_list_fold(
        (|acc: String, k| -> String {
            concat(acc, " ", k.to_string(), "=", eq.get(k).to_string())
        }),
        "",
        map_keys(eq)
    )
}

/// Join state st into the entry state of the label at instruction index j, queueing it when it changed.
pub fn xcb_propagate(c: XaiCfgMap, j: i64, st: Val) -> XaiCfgMap {
    let old = c.get("states").get(j);
    let a64_p = (c.get("arch") == "a64");
    let ngpr = (if al_truthy(&(a64_p)) { 31 } else { 16 });
    let eq_in = xcb_loc_eq(al_at(st, 3), ngpr, (if al_truthy(&(a64_p)) { 31 } else { 4 }), (if al_truthy(&(a64_p)) { 27 } else { 12 }));
    let old_eq = al_map_get_or(c.get("leq"), j, HashMap::new());
    let neq = (if old.is_none() { eq_in } else { xcb_eq_inter(old_eq, eq_in, ngpr) });
    let nst = xcb_join(old, vec![al_at(st, 0), al_at(st, 1), al_at(st, 2), HashMap::new()], al_map_get_or(c, "spreg", 4));
    if ((!old.is_none()) && (xcb_ser(old) == xcb_ser(nst)) && (xcb_ser_eq(old_eq) == xcb_ser_eq(neq))) {
        c
    } else {
        map_put(map_put(map_put(map_put(c, "states", map_put(c.get("states"), j, nst)), "leq", map_put(c.get("leq"), j, neq)), "work", cons(j, c.get("work"))), "chg", true)
    }
}

/// Walk straight-line code from index i with state st until a stop, a jump, or fallthrough into a label.
pub fn xcb_walk(c: XaiCfgMap, st: Val, i: i64, start: i64) -> XaiCfgMap {
    let iv = c.get("iv");
    if (i >= iv.len()) {
        xct_viol(c, concat("[B] ", c.get("fnname"), ": control falls off the end of the function"))
    } else if ((i > start) && al_truthy(&(xcb_lbl_p(al_at(iv, i))))) {
        xcb_propagate(c, i, st)
    } else if ((i == start) && (xav_list_len(map_keys(al_at(st, 3))) == 0)) {
        xcb_walk(c, vec![
            al_at(st, 0),
            al_at(st, 1),
            al_at(st, 2),
            xcb_entry_vns(start, 0, al_map_get_or(c, "nregs", 32), al_map_get_or(c.get("leq"), start, HashMap::new()), HashMap::new())
        ], i, start)
    } else {
        let (c2, st1, ctl, tgt) = if (c.get("arch") == "a64") {
    xca_step(c, st, al_at(iv, i), i)
} else {
    xcb_step(c, st, al_at(iv, i), i)
};
        let st2 = xcb_hp_fresh_norm(c, st, xcb_sp_norm(c, st, st1), al_at(iv, i), i);
        if (ctl == 0) {
            xcb_walk(c2, st2, al_wrap((i + 1)), start)
        } else if (ctl == 1) {
            xcb_walk(xcb_propagate(c2, tgt, st2), st2, al_wrap((i + 1)), start)
        } else if (ctl == 2) {
            xcb_propagate(c2, tgt, st2)
        } else {
            c2
        }
    }
}

/// Block-entry value numbers: every register key below n gets a value number unique to this block execution,
/// sharing the canonical representative's number for registers proven equal on all paths into start.
pub fn xcb_entry_vns(start: i64, r: i64, n: i64, eq: XctAmap, m: XctAmap) -> XctAmap {
    if (r >= n) {
        m
    } else {
        xcb_entry_vns(start, al_wrap((r + 1)), n, eq, map_put(m, r, concat("e", start.to_string(), "r", (xcb_eq_rep(eq, r)).to_string())))
    }
}

/// True for a local label instruction: (0 lbl) in x86-64 MIR, (lbl x) in AArch64 MIR.
pub fn xcb_lbl_p(ins: Val) -> bool {
    (pairp(ins) && ((numberp(head(ins)) && (head(ins) == 0)) || al_eq(head(ins), sym("lbl"))))
}

/// Drain the worklist (bounded; failing to converge is a violation).
pub fn xcb_work_loop(c: XaiCfgMap, n: i64) -> XaiCfgMap {
    let w = c.get("work");
    if w.is_none() {
        c
    } else if (n > 20000) {
        xct_viol(
            map_put(c, "check", true),
            concat("[B] ", c.get("fnname"), ": taint fixpoint did not converge (fail closed)")
        )
    } else {
        let j = head(w);
        let c1 = map_put(c, "work", tail(w));
        xcb_work_loop(xcb_walk(c1, c1.get("states").get(j), j, j), al_wrap((n + 1)))
    }
}

/// Final checking pass: walk every reached label once with violations enabled.
pub fn xcb_check_pass(c: XaiCfgMap) -> XaiCfgMap {
    let c1 = map_put(c, "check", true);
    xav_list_fold(
        (|acc: XaiCfgMap, j| -> XaiCfgMap {
            xcb_walk(acc, acc.get("states").get(j), j, j)
        }),
        c1,
        map_keys(c1.get("states"))
    )
}

/// Index local labels of an instruction vector: label -> instruction index.
pub fn xcb_index_labels(iv: Val, i: i64, m: XctAmap) -> XctAmap {
    if (i >= iv.len()) {
        m
    } else if al_truthy(&(xcb_lbl_p(al_at(iv, i)))) {
        xcb_index_labels(iv, al_wrap((i + 1)), map_put(m, nth(1, al_at(iv, i)), i))
    } else {
        xcb_index_labels(iv, al_wrap((i + 1)), m)
    }
}

/// Keys of the per-function Level B frame saved around nested calls.
pub fn xcb_frame_keys() -> XaiStrList {
    vec![
        "fn",
        "fnname",
        "iv",
        "lmap",
        "jtbls",
        "states",
        "leq",
        "work",
        "exit",
        "chg",
        "check",
        "spmod",
        "almap",
        "altop"
    ]
}

/// Analyze MIR function lbl from entry state st and entry rsp mod 16 spmod (nil on AArch64 or unknown): (values c exit-state).
pub fn xcb_run_fn(c: XaiCfgMap, lbl: String, st: Val, spmod: Val) -> Val {
    let ent = c.get("mfns").get(lbl);
    let iv = apply(vec, nth(4, ent));
    let c0 = xct_copy_keys(HashMap::new(), c, xcb_frame_keys());
    let (almap, altop) = xcb_build_alloca_map(c, lbl, (if numberp(nth(2, ent)) { nth(2, ent) } else { 0 }), iv);
    let c1 = map_put(map_put(map_put(map_put(map_put(map_put(map_put(c, "fn", lbl), "fnname", al_map_get_or(c.get("mnames"), lbl, lbl)), "iv", iv), "lmap", xcb_index_labels(iv, 0, HashMap::new())), "spmod", spmod), "almap", almap), "altop", altop);
    let c2 = map_put(map_put(map_put(map_put(map_put(map_put(c1, "jtbls", (if (xav_list_len(ent) > 5) { nth(5, ent) } else { None })), "states", map_put(HashMap::new(), 0, st)), "leq", HashMap::new()), "work", vec![0]), "exit", None), "check", None);
    let c3 = xcb_work_loop(c2, 0);
    let c4 = xcb_check_pass(c3);
    let ex = c4.get("exit");
    (xct_copy_keys(c4, c0, xcb_frame_keys()), ex)
}

/// Widen a register map for call contexts once a function has many contexts.
pub fn xcb_widen_map(m: XctAmap) -> XctAmap {
    xav_list_fold(
        (|acc: XctAmap, k| -> XctAmap {
            map_put(acc, k, xct_widen(m.get(k)))
        }),
        HashMap::new(),
        map_keys(m)
    )
}

/// Per-round memo/replay key for MIR function lbl, entry alignment spmod, and entry register map regs.
pub fn xcb_call_key(lbl: String, spmod: Val, regs: XctAmap) -> String {
    concat(lbl, "|", (if spmod.is_none() { "u" } else { spmod.to_string() }), "|", xcb_ser_map(regs))
}

/// Interprocedural call of MIR function lbl, memoized per round by entry rsp mod 16 and register context (see xct-call-fn).
/// Checks exact replay keys in rdone/inprog before widening; once a function reaches 16 contexts, unseen non-ABI
/// entry alignments widen to nil while ABI alignment 8 is preserved.
pub fn xcb_call_fn(c: XaiCfgMap, lbl: String, st0: Val, spmod0: Val) -> Val {
    let key0 = xcb_call_key(lbl, spmod0, al_at(st0, 0));
    if (c.get("rdone").contains_key(key0) || c.get("inprog").contains_key(key0)) {
        (c, c.get("memo").get(key0))
    } else {
        let n = al_map_get_or(c.get("nctx"), lbl, 0);
        let widen_p = (n >= (if al_truthy(&(c.get("rt-mode"))) { 128 } else { 16 }));
        let st = if al_truthy(&(widen_p)) {
            vec![xcb_widen_map(al_at(st0, 0)), al_at(st0, 1), al_at(st0, 2), HashMap::new()]
        } else {
            st0
        };
        let spmod = (if (al_truthy(&(widen_p)) && (!(spmod0 == 8))) { None } else { spmod0 });
        let key = (if al_truthy(&(widen_p)) { xcb_call_key(lbl, spmod, al_at(st, 0)) } else { key0 });
        if (al_truthy(&(widen_p)) &&
            (c.get("rdone").contains_key(key) || c.get("inprog").contains_key(key))) {
            (c, c.get("memo").get(key))
        } else {
            let (c2, ex) = xcb_run_fn(map_put(map_put(c, "nctx", map_put(c.get("nctx"), lbl, al_wrap((n + 1)))), "inprog", map_put(c.get("inprog"), key, true)), lbl, st, spmod);
            let old = c2.get("memo").get(key);
            let c3 = if (c2.get("memo").contains_key(key) && (xcb_ser(old) == xcb_ser(ex))) {
                c2
            } else {
                map_put(c2, "mchg", true)
            };
            (map_put(map_put(map_put(c3, "memo", map_put(c3.get("memo"), key, ex)), "rdone", map_put(c3.get("rdone"), key, true)), "inprog", map_del(c3.get("inprog"), key)), ex)
        }
    }
}

/// Direct 61-bit stack-coordinate boundary self-test (overflow/underflow/span/rebase/BigInt) wired into --self-test.
pub fn xcb_coord_selftest_ok_p() -> bool {
    let fmin = -1152921504606846976;
    let fmax = 1152921504606846975;
    let fmax7 = 1152921504606846968;
    let big = 18446744073709551600i128;
    let c0 = map_put(map_put(map_put(map_put(xcb_arch_ctx(xct_new_ctx(None), "x64"), "check", true), "fn", "xfn_u"), "fnname", "xfn_u"), "iv", vec![]);
    let st_min = xcb_set_sp(xcb_entry_state(None, None), fmin);
    let st_max7 = xcb_set_sp(xcb_entry_state(None, None), fmax7);
    let sp_min = xct_mk(None, 0, 0, None, None, None, fmin);
    let sp_max = xct_mk(None, 0, 0, None, None, None, fmax);
    let sp_0 = xct_mk(None, 0, 0, None, None, None, 0);
    let v_imm_min = xcb_so_imm(xcb_imm_add(sp_min, -16), sp_min, -16);
    let v_imm_big = xcb_so_imm(xcb_imm_add(sp_0, big), sp_0, big);
    let v_as_min = xct_addsub(sp_min, xct_const(16), true);
    let v_as_max = xct_addsub(sp_max, xct_const(1), None);
    let v_as_rev = xct_addsub(xct_const(1), sp_max, None);
    let rb_ovf = (xcb_rebase(map_put(HashMap::new(), 3, xct_mk(None, 0, 0, None, None, None, fmax7)), 16, None)).get(3);
    let rb_unf = (xcb_rebase(map_put(HashMap::new(), 3, sp_min), -16, None)).get(3);
    let rb_flr = (xcb_rebase(map_put(HashMap::new(), 3, xct_mk(None, 0, 0, None, None, None, -8)), -32, -32)).get(3);
    let rb_ok = (xcb_rebase(map_put(HashMap::new(), 3, sp_0), -32, -32)).get(3);
    let ld_top = xcb_stack_load(st_max7, fmax7, fmax7, 8, None);
    if (xcb_fx_add(fmin, 1) == -1152921504606846975) {
        if (xcb_fx_add(fmax, 1)).is_none() {
            if (xcb_fx_sub(fmin, 1)).is_none() {
                if (xcb_fx_add(big, 1)).is_none() {
                    if (xcb_span(fmax7, 8)).is_none() {
                        if (xcb_span(fmax7, 4) == vec![fmax7]) {
                            if (xcb_span(fmin, 8) == vec![fmin]) {
                                if (xcb_span(big, 8)).is_none() {
                                    if al_truthy(&(xct_s(ld_top))) {
                                        if xct_rs(ld_top).contains_key("unk") {
                                            if xct_so(v_imm_min).is_none() {
                                                if xct_rs(v_imm_min).contains_key("unk") {
                                                    if xct_so(v_imm_big).is_none() {
                                                        if xct_rs(v_imm_big).contains_key("unk") {
                                                            if xct_so(v_as_min).is_none() {
                                                                if xct_rs(v_as_min).contains_key("unk") {
                                                                    if xct_so(v_as_max).is_none() {
                                                                        if xct_rs(v_as_max).contains_key("unk") {
                                                                            if xct_so(v_as_rev).is_none() {
                                                                                if xct_rs(v_as_rev).contains_key("unk") {
                                                                                    if xct_so(rb_ovf).is_none() {
                                                                                        if xct_rs(rb_ovf).contains_key("unk") {
                                                                                            if xct_so(rb_unf).is_none() {
                                                                                                if xct_rs(rb_unf).contains_key("unk") {
                                                                                                    if xct_so(rb_flr).is_none() {
                                                                                                        if xct_rs(rb_flr).contains_key("unk") {
                                                                                                            if (xct_so(rb_ok) == -32) {
                                                                                                                if al_truthy(&(xcb_coord_step_selftest_ok_p(c0, st_min, st_max7, fmin))) {
                                                                                                                    xcb_unop_selftest_ok_p()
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
}

/// Direct unit checks for l.tag (unaligned secret pointer + invalid immediate 0/7/arity) and l.fix.word without tag0.
// local
fn xcb_unop_selftest_ok_p() -> bool {
    let rs = map_put(HashMap::new(), "r0", true);
    let c0 = map_put(map_put(map_put(map_put(map_put(map_put(map_put(map_put(xct_new_ctx(None), "check", true), "fn", "u"), "blk", "e"), "vals", map_put(map_put(map_put(HashMap::new(), "pu", xct_mk(true, 0, 0, None, None, rs, None)), "pa", xct_with_po(xct_mk(None, 7, 0, None, None, rs, None), 0)), "ks", xct_sec())), "loc", HashMap::new()), "cdefs", HashMap::new()), "facts", HashMap::new()), "tys", HashMap::new());
    let c1 = xct_eval_unop(c0, "l.tag", "vu", vec![sym("pu"), vec![sym("i"), 1]], None);
    let vu = c1.get("vals").get("vu");
    let c2 = xct_eval_unop(c0, "l.tag", "va", vec![sym("pa"), vec![sym("i"), 5]], None);
    let va = c2.get("vals").get("va");
    let c3 = xct_eval_unop(c0, "l.tag", "vb0", vec![sym("pa"), vec![sym("i"), 0]], None);
    let c4 = xct_eval_unop(c0, "l.tag", "vb7", vec![sym("pa"), vec![sym("i"), 7]], None);
    let c5 = xct_eval_unop(c0, "l.tag", "vba", vec![sym("pa")], None);
    let c6 = xct_eval_unop(c0, "l.fix.word", "fw0", vec![sym("ks")], None);
    let fw0 = c6.get("vals").get("fw0");
    let c7 = xct_eval_unop(c0, "l.fix.word", "fw1", vec![sym("ks")], vec![vec![sym("attr"), sym("tag0"), true]]);
    if (!vu.is_none()) {
        if al_truthy(&(xct_s(vu))) {
            if (xct_low3(vu) == -1) {
                if xct_rs(vu).contains_key("r0") {
                    if (!va.is_none()) {
                        if (!al_truthy(&(xct_s(va)))) {
                            if (xct_low3(va) == 5) {
                                if (xct_po(va) == 5) {
                                    if pairp(c3.get("viol")) {
                                        if pairp(c4.get("viol")) {
                                            if pairp(c5.get("viol")) {
                                                if (!fw0.is_none()) {
                                                    if al_truthy(&(xct_s(fw0))) {
                                                        (
                                                            (xct_low3(fw0) == 0) &&
                                                            (c6.get("loc").get("fw0").is_none() && (c7.get("loc").get("fw1") == "ks"))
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
}

/// Step-level 61-bit coordinate fail-closed unit checks for store, load, push/pop, rsp ALU/lea/align, and call/user-call.
// local
fn xcb_coord_step_selftest_ok_p(c0: XaiCfgMap, st_min: Val, st_max7: Val, fmin: i64) -> bool {
    let st_min_r6 = xcb_set(st_min, 6, xct_const(16));
    let st_max7_r6 = xcb_set(st_max7, 6, xct_const(0));
    let (cs, _s) = xcb_store_vn(c0, st_max7, 4, -1, 0, 8, xct_sec(), None, 0);
    let (cl, vl) = xcb_load(c0, st_max7, 4, -1, 8, 8, None, 0);
    let (cp, _s1, _c1, _t1) = xcb_step_stack(c0, st_min, vec![18, 0], 0);
    let (co, _s2, _c2, _t2) = xcb_step_stack(c0, st_max7, vec![19, 0], 0);
    let (cr, _s3, _c3, _t3) = xcb_step_rsp(c0, st_min, vec![12, 4, 16], 0);
    let (ca, _s4, _c4, _t4) = xcb_step_rsp(c0, st_min, vec![31, 4, -16], 0);
    let (cm, _s5, _c5, _t5) = xcb_step_mov(c0, st_min, vec![14, 4, 4, -16], 0);
    let (cx, _s6, _c6, _t6) = xcb_step_mov(c0, st_max7_r6, vec![148, 4, 4, 6, 0, 16], 0);
    let (cd, _s7, _c7, _t7) = xcb_step_alu(c0, st_min_r6, vec![24, 4, 6], 0);
    let (cc, _s8, _c8, _t8) = xcb_step_call(c0, st_min, vec![9, "xfn_u"], 0);
    let (cu, _s9) = xcb_user_call(c0, st_min, "xfn_u", fmin, None, 0);
    if pairp(cs.get("viol")) {
        if pairp(cl.get("viol")) {
            if al_truthy(&(xct_s(vl))) {
                (
                    pairp(cp.get("viol")) &&
                    (
                        pairp(co.get("viol")) &&
                        (
                            pairp(cr.get("viol")) &&
                            (
                                pairp(ca.get("viol")) &&
                                (
                                    pairp(cm.get("viol")) &&
                                    (
                                        pairp(cx.get("viol")) &&
                                        (pairp(cd.get("viol")) && (pairp(cc.get("viol")) && pairp(cu.get("viol"))))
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

/// Run Level B rounds until the region store, TCB map and call summaries are stable (bounded).
pub fn xcb_rounds(c: XaiCfgMap, lbl: String, st: Val, n: i64) -> XaiCfgMap {
    let sv = al_map_get_or(c, "sver", 0);
    let gs0 = xcb_ser_map(c.get("gs"));
    let c1 = map_put(map_put(map_put(map_put(map_put(map_put(c, "viol", None), "vseen", HashMap::new()), "rdone", HashMap::new()), "mchg", None), "inprog", HashMap::new()), "nctx", HashMap::new());
    let (c2, ex) = xcb_call_fn(c1, lbl, st, c1.get("spmod"));
    if ((!al_truthy(&(c2.get("mchg")))) &&
        (sv == al_map_get_or(c2, "sver", 0)) &&
        (gs0 == xcb_ser_map(c2.get("gs")))) {
        xct_noret_check(c2, concat("[B] ", lbl), ex)
    } else if (n > 40) {
        map_put(c2, "viol", cons(
            concat("[B] ", lbl, ": interprocedural taint rounds did not converge (fail closed)"),
            c2.get("viol")
        ))
    } else {
        xcb_rounds(c2, lbl, st, al_wrap((n + 1)))
    }
}

/// True when AIR-L parameter descriptor p has floating-point type f64 or f32 (passed in xmm/v registers).
pub fn xcb_fp_param_p(p: Val) -> bool {
    let ty = (if (pairp(p) && pairp(tail(p))) { xav_air_type_str(nth(1, p)) } else { "unknown" });
    ((ty == "f64") || (ty == "f32"))
}

/// Bind argument values into GPRs (grs) and FP registers (frs) according to AIR-L parameter types ps
/// (or positionally into grs when ps is nil, for raw MIR tests without AIR-L).
pub fn xcb_bind_typed_args(regs: XctAmap, grs: Vec<Val>, frs: Vec<Val>, ps: Val, avs: Vec<Val>) -> XctAmap {
    if avs.is_none() {
        regs
    } else if (pairp(ps) && al_truthy(&(xcb_fp_param_p(head(ps))))) {
        if frs.is_none() {
            regs
        } else {
            xcb_bind_typed_args(map_put(regs, head(frs), head(avs)), grs, tail(frs), tail(ps), tail(avs))
        }
    } else if grs.is_none() {
        regs
    } else {
        xcb_bind_typed_args(map_put(regs, head(grs), head(avs)), tail(grs), frs, (if pairp(ps) { tail(ps) } else { None }), tail(avs))
    }
}

/// True when any parameter in ps has type f64/f32 and exceeds the register-passed FP or GPR argument count.
pub fn xcb_mixed_overflow_p(ps: Val, nreg: i64, ng: i64, nf: i64) -> bool {
    if ps.is_none() {
        ((nf > 8) || ((nf > 0) && (ng > nreg)))
    } else if al_truthy(&(xcb_fp_param_p(head(ps)))) {
        xcb_mixed_overflow_p(tail(ps), nreg, ng, al_wrap((nf + 1)))
    } else {
        xcb_mixed_overflow_p(tail(ps), nreg, al_wrap((ng + 1)), nf)
    }
}

/// Entry register file: integer arguments in rdi..r9 and FP arguments in xmm0..xmm7 (keys 16..23) according to AIR-L
/// parameter types (positional GPRs when ps is nil), r12 pinned heap, every other register and ymm upper lane public,
/// rsp at offset 0, caller-owned RFLAGS start secret/undefined, "tcself" (gs:[0] holds the TCB address) and empty "sbfree".
pub fn xcb_entry_state(avs: Vec<Val>, ps: Val) -> Val {
    let regs0 = xav_list_fold(
        (|acc: XctAmap, r: i64| -> XctAmap {
            map_put(acc, r, xct_pub())
        }),
        HashMap::new(),
        vec![
            0,
            1,
            2,
            3,
            5,
            6,
            7,
            8,
            9,
            10,
            11,
            12,
            13,
            14,
            15,
            16,
            17,
            18,
            19,
            20,
            21,
            22,
            23,
            24,
            25,
            26,
            27,
            28,
            29,
            30,
            31
        ]
    );
    let regs = xcb_entry_yh_loop(0, regs0);
    let argr = vec![7, 6, 2, 1, 8, 9];
    let fpr = vec![16, 17, 18, 19, 20, 21, 22, 23];
    let regs2 = xcb_bind_typed_args(regs, argr, fpr, ps, avs);
    vec![
        map_put(map_put(map_put(map_put(regs2, 12, xct_hp_entry_av()), 4, xct_mk(None, 0, 0, None, None, None, 0)), "tcself", xca_tc_av()), "sbfree", xcb_sbfree0()),
        vec![true, None, None],
        HashMap::new(),
        HashMap::new()
    ]
}

/// Seed public upper 128-bit lanes "yh0".."yh15" for ymm0..ymm15 in the x86-64 entry register map.
pub fn xcb_entry_yh_loop(k: i64, m: XctAmap) -> XctAmap {
    if (k >= 16) {
        m
    } else {
        xcb_entry_yh_loop(al_wrap((k + 1)), map_put(m, xcb_yh_key(k), xct_pub()))
    }
}

/// Place argument values into argument registers.
pub fn xcb_bind_arg_regs(regs: XctAmap, rs: Vec<Val>, avs: Vec<Val>) -> XctAmap {
    if (rs.is_none() || avs.is_none()) {
        regs
    } else {
        xcb_bind_arg_regs(map_put(regs, head(rs), head(avs)), tail(rs), tail(avs))
    }
}

/// Index MIR entries by label and map labels to AIR-L function names by position: (values mfns mnames labels).
pub fn xcb_index_mir(mir: Vec<Val>, lnames: Vec<Val>, m: XaiCfgMap, nm: XaiCfgMap, labels: Vec<Val>) -> Val {
    if mir.is_none() {
        (m, nm, reverse(labels))
    } else {
        let e = head(mir);
        let lbl = (if pairp(e) { nth(0, e) } else { None });
        if (!stringp(lbl)) {
            xcb_index_mir(tail(mir), (if pairp(lnames) { tail(lnames) } else { None }), m, nm, labels)
        } else {
            xcb_index_mir(tail(mir), (if pairp(lnames) { tail(lnames) } else { None }), map_put(m, lbl, e), (if pairp(lnames) { map_put(nm, lbl, head(lnames)) } else { nm }), cons(lbl, labels))
        }
    }
}

/// Validate one secondary (non-entry) instruction label against the structural verifier's local-label admission rules.
// local
fn xcb_admit_sec_lbl_err(fn_: String, idx: i64, l: Val, arch: String) -> Option<String> {
    if al_truthy(&(fixnump(l))) {
        None
    } else if (!(stringp(l) && (l.len() > 0))) {
        concat(fn_, "@", idx.to_string(), ": malformed MIR label definition")
    } else if al_truthy(&(xav_str_starts_with_p(l, "rt_"))) {
        concat(fn_, "@", idx.to_string(), ": forbidden rt_* label definition in MIR: ", l)
    } else if al_truthy(&(xav_amir_rt_reserved_lbl_p(l))) {
        concat(fn_, "@", idx.to_string(), ": forbidden label definition in a runtime-reserved namespace: ", l)
    } else if al_truthy(&(xav_str_contains_p(l, "#"))) {
        concat(fn_, "@", idx.to_string(), ": forbidden label definition outside local code namespaces: ", l)
    } else if (arch == "a64") {
        if al_truthy(&(xav_a64_local_lbl_p(l))) {
            None
        } else {
            concat(fn_, "@", idx.to_string(), ": forbidden label definition outside local code namespaces: ", l)
        }
    } else {
        if al_truthy(&(xav_amir_text_lbl_ok_p(l, None))) {
            None
        } else {
            concat(fn_, "@", idx.to_string(), ": forbidden label definition outside local code namespaces: ", l)
        }
    }
}

/// Validate all label definitions in one MIR function's instruction stream and record string labels into mlbls.
/// Returns (values ok-p err owners mlbls).
// local
fn xcb_admit_inst_lbls(insts: Val, idx: i64, entry_idx: i64, fn_: String, arch: String, fn_seen: XaiStrSet, owners: XaiStrStrMap, mlbls: XaiStrSet) -> Val {
    if insts.is_none() {
        (true, None, owners, mlbls)
    } else {
        let ins = head(insts);
        let x64_lbl = (pairp(ins) && (numberp(head(ins)) && (head(ins) == 0)));
        let a64_lbl = (pairp(ins) && al_eq(head(ins), sym("lbl")));
        if (!(al_truthy(&(x64_lbl)) || al_truthy(&(a64_lbl)))) {
            xcb_admit_inst_lbls(tail(insts), al_wrap((idx + 1)), entry_idx, fn_, arch, fn_seen, owners, mlbls)
        } else if al_truthy(&((if (arch == "a64") { x64_lbl } else { a64_lbl }))) {
            (None, concat(fn_, "@", idx.to_string(), ": mismatched MIR label opcode for ", arch), owners, mlbls)
        } else if (!((xav_list_len(ins) == 2) && al_truthy(&(xav_lbl_operand_ok_p(nth(1, ins)))))) {
            (None, concat(fn_, "@", idx.to_string(), ": malformed MIR label definition"), owners, mlbls)
        } else {
            let l = nth(1, ins);
            let k = xav_lbl_key(l);
            if (idx == entry_idx) {
                xcb_admit_inst_lbls(tail(insts), al_wrap((idx + 1)), entry_idx, fn_, arch, map_put(fn_seen, k, true), owners, mlbls)
            } else {
                let se = xcb_admit_sec_lbl_err(fn_, idx, l, arch);
                if (!se.is_none()) {
                    (None, se, owners, mlbls)
                } else if fn_seen.contains_key(k) {
                    (None, concat(fn_, "@", idx.to_string(), ": duplicate label definition ", l.to_string()), owners, mlbls)
                } else if owners.contains_key(k) {
                    (None, concat(fn_, "@", idx.to_string(), ": duplicate MIR label definition ", l.to_string(), " (already defined by ", owners.get(k), ")"), owners, mlbls)
                } else {
                    xcb_admit_inst_lbls(tail(insts), al_wrap((idx + 1)), entry_idx, fn_, arch, map_put(fn_seen, k, true), map_put(owners, k, fn_), (if stringp(l) { map_put(mlbls, l, true) } else { mlbls }))
                }
            }
        }
    }
}

/// Validate optional jump-table metadata labels in a MIR function entry (must be unique xjtbl_* names, never rt_*).
// local
fn xcb_admit_jtbls(jtbls: Val, fn_: String, owners: XaiStrStrMap, mlbls: XaiStrSet) -> Val {
    if jtbls.is_none() {
        (true, None, owners, mlbls)
    } else if (!pairp(jtbls)) {
        (None, concat(fn_, ": malformed MIR jump-table metadata"), owners, mlbls)
    } else {
        let jt = head(jtbls);
        if (!(pairp(jt) && (xav_list_len(jt) >= 2) && stringp(head(jt)) && (head(jt).len() > 0))) {
            (None, concat(fn_, ": malformed MIR jump-table entry"), owners, mlbls)
        } else if al_truthy(&(xav_str_starts_with_p(head(jt), "rt_"))) {
            (None, concat(fn_, ": forbidden rt_* jump-table label in MIR: ", head(jt)), owners, mlbls)
        } else if (!(al_truthy(&(xav_str_starts_with_p(head(jt), "xjtbl_"))))) {
            (None, concat(fn_, ": forbidden MIR jump-table label outside xjtbl_ namespace: ", head(jt)), owners, mlbls)
        } else if owners.contains_key(head(jt)) {
            (None, concat(fn_, ": duplicate MIR label definition ", head(jt), " (already defined by ", owners.get(head(jt)), ")"), owners, mlbls)
        } else {
            xcb_admit_jtbls(tail(jtbls), fn_, map_put(owners, head(jt), fn_), map_put(mlbls, head(jt), true))
        }
    }
}

/// Validate entry and secondary label definitions across every MIR function in mir: (values ok-p err mlbls).
// local
fn xcb_admit_mir_loop(mir: Val, arch: String, rt_mode: bool, owners: XaiStrStrMap, mlbls: XaiStrSet) -> Val {
    if mir.is_none() {
        (true, None, mlbls)
    } else {
        let e = head(mir);
        if (!(pairp(e) &&
            (xav_list_len(e) >= 5) &&
            stringp(nth(0, e)) &&
            ((nth(0, e)).len() > 0) &&
            pairp(nth(4, e)) &&
            (xav_list_len(nth(4, e)) > 0))) {
            (None, "malformed MIR function entry", mlbls)
        } else {
            let fn_ = nth(0, e);
            let insts = nth(4, e);
            let jtbls = (if (xav_list_len(e) > 5) { nth(5, e) } else { None });
            let i0 = head(insts);
            let has_align = if pairp(i0) {
                if pairp(tail(insts)) {
                    if (arch == "a64") {
                        al_eq(head(i0), sym("align32"))
                    } else {
                        (numberp(head(i0)) && ((head(i0) == 191) || (head(i0) == 267)))
                    }
                } else {
                    None
                }
            } else {
                None
            };
            let entry_idx = (if al_truthy(&(has_align)) { 1 } else { 0 });
            let entry_ins = (if al_truthy(&(has_align)) { head(tail(insts)) } else { i0 });
            let entry_ok = if pairp(entry_ins) {
                if (xav_list_len(entry_ins) == 2) {
                    if al_truthy(&(if (arch == "a64") {
                            al_eq(head(entry_ins), sym("lbl"))
                        } else {
                            (numberp(head(entry_ins)) && (head(entry_ins) == 0))
                        })) {
                        (nth(1, entry_ins) == fn_)
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            };
            if ((!al_truthy(&(rt_mode))) && al_truthy(&(xav_str_starts_with_p(fn_, "rt_")))) {
                (None, concat("forbidden rt_* function label in MIR: ", fn_), mlbls)
            } else if (al_truthy(&(xav_amir_rt_reserved_lbl_p(fn_))) ||
                al_truthy(&(xav_amir_rt_tramp_code_lbl_p(fn_)))) {
                (None, concat("forbidden reserved function label in MIR: ", fn_), mlbls)
            } else if ((!al_truthy(&(rt_mode))) && (!(al_truthy(&(xav_a64_fn_lbl_ok_p(fn_, None)))))) {
                (None, concat("forbidden MIR function label outside user code namespaces: ", fn_), mlbls)
            } else if (al_truthy(&(rt_mode)) &&
                (!(al_truthy(&(xav_str_starts_with_p(fn_, "rt_"))))) &&
                (!(al_truthy(&(xav_a64_fn_lbl_ok_p(fn_, None)))))) {
                (None, concat("forbidden MIR function label outside user/rt_ namespaces: ", fn_), mlbls)
            } else if owners.contains_key(fn_) {
                (None, concat("duplicate MIR function label: ", fn_), mlbls)
            } else if (!al_truthy(&(entry_ok))) {
                (None, concat(fn_, ": MIR function must start with its entry label"), mlbls)
            } else {
                let (ok1, err1, owners1, mlbls1) = xcb_admit_inst_lbls(insts, 0, entry_idx, fn_, arch, HashMap::new(), map_put(owners, fn_, fn_), map_put(mlbls, fn_, true));
                if ok1.is_none() {
                    (None, err1, mlbls1)
                } else {
                    let (ok2, err2, owners2, mlbls2) = xcb_admit_jtbls(jtbls, fn_, owners1, mlbls1);
                    if ok2.is_none() {
                        (None, err2, mlbls2)
                    } else {
                        xcb_admit_mir_loop(tail(mir), arch, rt_mode, owners2, mlbls2)
                    }
                }
            }
        }
    }
}

/// Structural-verifier-aligned MIR label admission pre-pass over all functions in mir (`rt-mode` allows `rt_*` entries).
pub fn xcb_admit_mir_labels_opts(mir: Val, arch: String, rt_mode: bool) -> Val {
    if ((!mir.is_none()) && (xav_list_len(mir) < 0)) {
        (None, "malformed MIR function list", HashMap::new())
    } else {
        xcb_admit_mir_loop(mir, arch, rt_mode, HashMap::new(), HashMap::new())
    }
}

/// Structural-verifier-aligned MIR label admission pre-pass over all functions in mir: rejects rt_*, reserved,
/// non-local secondary, and duplicate label definitions anywhere in the module, returning (values ok-p err mlbls).
pub fn xcb_admit_mir_labels(mir: Val, arch: String) -> Val {
    xcb_admit_mir_labels_opts(mir, arch, None)
}

/// Level B entry point over a dump's MIR list with explicit `rt-mode`: (values ok-p message violations).
pub fn xcb_check_mir_opts(lmod: Val, mir: Vec<Val>, want: String, idxs: Vec<Val>, ovr: XctAmap, declass: Vec<Val>, rt_tbls: Vec<Val>, arch: String, rt_mode: bool) -> Val {
    let (okl, lerr, mlbls) = xcb_admit_mir_labels_opts(mir, arch, rt_mode);
    if okl.is_none() {
        (None, lerr, None)
    } else {
        let (okf, fns, lnames, errf) = xct_index_funcs((if pairp(lmod) { tail(lmod) } else { None }), HashMap::new(), None);
        let (mfns, mnames, labels) = xcb_index_mir(mir, (if al_truthy(&(okf)) { lnames } else { None }), HashMap::new(), HashMap::new(), None);
        let (by_air, rerr) = if (al_truthy(&(okf)) && (!lnames.is_none())) {
    xct_resolve_name(lnames, want)
} else {
    (None, None)
};
        let lbl = (if mfns.contains_key(want) { want } else { (if by_air.is_none() { None } else { xav_list_fold(
            (|acc, l| -> Val {
                if (mnames.get(l) == by_air) {
                    l
                } else {
                    acc
                }
            }),
            None,
            labels
        ) }) });
        let f = (if by_air.is_none() { None } else { fns.get(by_air) });
        let kinds = if f.is_none() {
            xcb_raw_kinds(idxs)
        } else {
            reverse(
                xav_list_fold(
                    (|acc: Vec<Val>, p| -> Vec<Val> {
                        cons(xct_param_kind(p), acc)
                    }),
                    None,
                    nth(2, f)
                )
            )
        };
        if lbl.is_none() {
            (None, (if rerr.is_none() { concat("MIR function not found: ", want) } else { rerr }), None)
        } else if ((!by_air.is_none()) && (!(xav_list_len(labels) == xav_list_len(lnames)))) {
            (None, concat("AIR-L/MIR function count mismatch (", xav_list_len(lnames).to_string(), " vs ", xav_list_len(labels).to_string(), "): cannot map ", want, " to its MIR label"), None)
        } else if ((!f.is_none()) && al_truthy(&(xcb_mixed_overflow_p(nth(2, f), xcb_nreg(arch), 0, 0)))) {
            (None, concat(want, ": mixed FP/GPR signature overflows register arguments (not modeled at Level B)"), None)
        } else if (al_truthy(&(xav_list_any_p(
                (|i| -> bool {
                    (i >= xcb_nreg(arch))
                }),
                idxs
            ))) &&
            (f.is_none() || (!(al_truthy(&(xcb_gpr_params_p(nth(2, f)))))))) {
            (None, concat(want, ": secret parameter index >= ", xcb_nreg(arch).to_string(), " without integer-only AIR-L parameters (stack-passed arguments are not modeled at Level B)"), None)
        } else if al_truthy(&(xav_list_any_p(
            (|i| -> bool {
                (i >= xav_list_len(kinds))
            }),
            idxs
        ))) {
            (None, concat(want, ": secret parameter index out of range"), None)
        } else {
            let c0 = xct_hp_init(xcb_arch_ctx(map_put(map_put(map_put(map_put(map_put(map_put(map_put(xct_new_ctx(declass), "rt-mode", rt_mode), "afns", (if al_truthy(&(okf)) { fns } else { HashMap::new() })), "mfns", mfns), "mnames", mnames), "mlbls", mlbls), "rt", rt_tbls), "gs", HashMap::new()), arch));
            let ps = (if f.is_none() { None } else { nth(2, f) });
            let (c1a, avs) = xct_entry_args_loop(c0, kinds, 0, idxs, ovr, None);
            let c1 = xcb_seed_extra_args(c1a, avs, 0, xcb_nreg(arch));
            let est = (if (arch == "a64") { xca_entry_state(avs, ps) } else { xcb_entry_state(avs, ps) });
            let viols = reverse((xcb_rounds(c1, lbl, xcb_seed_tc_args(est, avs, 0, xcb_nreg(arch)), 0)).get("viol"));
            (viols.is_none(), (if viols.is_none() { "OK" } else { head(viols) }), viols)
        }
    }
}

/// Level B entry point over a dump's MIR list: (values ok-p message violations).
pub fn xcb_check_mir(lmod: Val, mir: Vec<Val>, want: String, idxs: Vec<Val>, ovr: XctAmap, declass: Vec<Val>, rt_tbls: Vec<Val>, arch: String) -> Val {
    xcb_check_mir_opts(lmod, mir, want, idxs, ovr, declass, rt_tbls, arch, None)
}

/// Number of register-passed integer arguments: six on x86-64 (rdi..r9), eight on AArch64 (x0..x7).
pub fn xcb_nreg(arch: String) -> i64 {
    if (arch == "a64") {
        8
    } else {
        6
    }
}

/// True when every AIR-L parameter travels in a general-purpose register or extra-argument word (val, i64 or ptr),
/// so argument i >= nreg sits at extra-argument index i - nreg (FP/SIMD parameters use their own registers).
pub fn xcb_gpr_params_p(ps: Val) -> bool {
    xav_list_all_p(
        (|p| -> bool {
            let ty = (if (pairp(p) && pairp(tail(p))) { xav_air_type_str(nth(1, p)) } else { "unknown" });
            ((ty == "val") || ((ty == "i64") || (ty == "ptr")))
        }),
        ps
    )
}

/// Seed the entry function's arguments past the register limit into the thread-context extra-argument words
/// gs:[512 + 8 (i - nreg)], where the caller stores them (boxed) and the callee prologue reloads them.
pub fn xcb_seed_extra_args(c: XaiCfgMap, avs: Vec<Val>, i: i64, nreg: i64) -> XaiCfgMap {
    if avs.is_none() {
        c
    } else if (i < nreg) {
        xcb_seed_extra_args(c, tail(avs), al_wrap((i + 1)), nreg)
    } else {
        xcb_seed_extra_args(map_put(c, "gs", map_put(c.get("gs"), al_wrap((512 + al_wrap((8 * al_wrap((i - nreg)))))), head(avs))), tail(avs), al_wrap((i + 1)), nreg)
    }
}

/// Record the target architecture in a Level B context: AArch64 keys sp as register 31 and V0..V31 as 32..63;
/// x86-64 seeds top-level SysV entry alignment rsp == 8 mod 16 in "spmod".
pub fn xcb_arch_ctx(c: XaiCfgMap, arch: String) -> XaiCfgMap {
    if (arch == "a64") {
        map_put(map_put(map_put(c, "arch", "a64"), "spreg", 31), "nregs", 64)
    } else {
        map_put(map_put(c, "arch", "x64"), "spmod", 8)
    }
}

/// Decimal value of the digit string s from i, returning nil on 61-bit fixnum overflow so callers fail closed.
pub fn xcb_digits(s: String, i: i64, acc: i64) -> Option<i64> {
    if (i >= s.len()) {
        acc
    } else {
        let d = al_wrap((al_at(s, i) - 48));
        if ((acc > 115292150460684697) || ((acc == 115292150460684697) && (d > 5))) {
            None
        } else {
            xcb_digits(s, al_wrap((i + 1)), al_wrap((al_wrap((acc * 10)) + d)))
        }
    }
}

/// Parameter kinds for a MIR-only check: raw scalars up to the largest secret index.
pub fn xcb_raw_kinds(idxs: Vec<Val>) -> XaiStrList {
    let mx = xav_list_fold(
        (|acc: i64, i: i64| -> i64 {
            if (i > acc) {
                i
            } else {
                acc
            }
        }),
        -1,
        idxs
    );
    xcb_raw_kinds_loop(al_wrap((mx + 1)), None)
}

/// n copies of "raw".
pub fn xcb_raw_kinds_loop(n: i64, acc: XaiStrList) -> XaiStrList {
    if (n <= 0) {
        acc
    } else {
        xcb_raw_kinds_loop(al_wrap((n - 1)), cons("raw", acc))
    }
}

/// Read and parse a dump file into its single top-level form: (values ok form err).
// !caps: (!fs-ro !try)
pub fn xcb_read_dump(path: String) -> Val {
    if (!al_truthy(&(xav_file_exists_p(path)))) {
        (None, None, concat("dump file not found: ", path))
    } else {
        let rf = xa_try(
            (|| -> String {
                read_file(path)
            })
        );
        if (!(vecp(rf) && al_eq(al_at(rf, 0), sym("ok")))) {
            (None, None, concat("cannot read ", path))
        } else {
            let pr = xa_try(
                (|| {
                    parse_lisp(al_at(rf, 1))
                })
            );
            if (!(vecp(pr) && al_eq(al_at(pr, 0), sym("ok")))) {
                (None, None, concat("parse error in ", path, ": ", (al_at(pr, 1)).to_string()))
            } else if ((al_at(pr, 1)).is_none() || (!((tail(al_at(pr, 1))).is_none()))) {
                (None, None, concat("expected exactly one form in ", path))
            } else {
                (true, head(al_at(pr, 1)), None)
            }
        }
    }
}

/// Split a dump form into (values ok lmod mir err arch): an x86-64 (xa-air-mir-dump ...), an AArch64
/// (xa-air-a64-mir-dump ...) or a bare (air-module ...); arch is "x64" or "a64" and selects the Level B MIR model. A
/// `-v2` root (xav-mir-dump-root-info) must carry the evidence element on every entry, which is then stripped.
pub fn xcb_split_dump(form: Val) -> Val {
    let ri = (if pairp(form) { xav_mir_dump_root_info(head(form)) } else { None });
    if (!pairp(form)) {
        (None, None, None, "dump root must be a list", "x64")
    } else if (xav_air_id(head(form)) == "air-module") {
        (true, form, None, None, "x64")
    } else if (pairp(ri) && (head(ri) == "x64") && (xav_list_len(form) == 6)) {
        (None, None, None, "rt-air-v1 requires linked-image verification with --image", "x64")
    } else if (pairp(ri) && al_truthy(&(xav_mir_dump_len_ok_p(ri, form)))) {
        let ee = xav_mir_dump_ev_err(nth(1, ri), nth(4, form));
        if ee.is_none() {
            (true, nth(3, form), xav_mir_dump_strip_ev_fns(nth(4, form)), None, nth(0, ri))
        } else {
            (None, None, None, ee, nth(0, ri))
        }
    } else {
        (None, None, None, "unknown dump head (expected xa-air-mir-dump, xa-air-a64-mir-dump or air-module)", "x64")
    }
}

/// Check one spec against one parsed dump at the requested levels: (values ok-p report-lines). Runs structural AIR
/// type/dominance verification first whenever an AIR-L module is present (unless already verified by xcb-run-dump).
pub fn xcb_check_form(form: Val, spec: String, tag: String, level: String, declass: Vec<Val>, rt_tbls: Vec<Val>) -> Val {
    xcb_check_form_pre(form, spec, tag, level, declass, rt_tbls, None, None, None)
}

/// Core implementation of xcb-check-form; air-verified-p/air-err reuse one xav-air-verify-mod-ex run across specs of one dump.
pub fn xcb_check_form_pre(form: Val, spec: String, tag: String, level: String, declass: Vec<Val>, rt_tbls: Vec<Val>, air_verified_p: bool, air_err: Val, rt_mode: bool) -> Val {
    let (oks, fname, idxs, ovr, serr) = xct_parse_spec(spec);
    let (okd, lmod, mir, derr, arch) = xcb_split_dump(form);
    let (okv, verr, _nfv) = (if al_truthy(&(air_verified_p)) { (air_err.is_none(), (if air_err.is_none() { "OK" } else { air_err }), 0) } else { (if (al_truthy(&(okd)) && (!lmod.is_none())) { xav_air_verify_mod_ex(lmod, None, rt_mode) } else { (true, "OK", 0) }) });
    if oks.is_none() {
        (None, vec![concat("CT-CHECK FAIL [", tag, "] ", spec, " error: ", serr)])
    } else if okd.is_none() {
        (None, vec![concat("CT-CHECK FAIL [", tag, "] ", spec, " error: ", derr)])
    } else if okv.is_none() {
        (None, vec![concat("CT-CHECK FAIL [", tag, "] ", spec, " error: IR-VERIFY failed: ", verr)])
    } else if al_truthy(&(xcb_level_missing(level, lmod, mir))) {
        (None, vec![concat("CT-CHECK FAIL [", tag, "] ", spec, " ", xcb_level_missing(level, lmod, mir))])
    } else {
        let (oka, msga, va, namea) = if ((!(level == "b")) && (!lmod.is_none())) {
    xct_check_air_opts(lmod, fname, idxs, ovr, declass, rt_mode)
} else {
    (true, "skipped", None, fname)
};
        let (okb, msgb, vb) = if ((!(level == "a")) && (!mir.is_none())) {
    xcb_check_mir_opts(lmod, mir, fname, idxs, ovr, declass, rt_tbls, arch, rt_mode)
} else {
    (true, "skipped", None)
};
        let ok = (if al_truthy(&(oka)) { okb } else { None });
        let head_2 = concat("CT-CHECK ", (if al_truthy(&(ok)) { "PASS" } else { "FAIL" }), " [", tag, "] ", spec, " levelA=", (if (!(msga == "skipped")) { (if al_truthy(&(oka)) { "pass" } else { "fail" }) } else { "skipped" }), " levelB=", (if (!(msgb == "skipped")) { (if al_truthy(&(okb)) { "pass" } else { "fail" }) } else { "skipped" }), " isa=", (if mir.is_none() { "none" } else { (if (arch == "a64") { "aarch64" } else { "x86-64" }) }), " opt=", xcb_opt_of(tag), " fn=", (if stringp(namea) { namea } else { fname }), " secret=", xcb_secret_desc(idxs, ovr));
        (ok, cons(
            head_2,
            xav_append_fast(
                xav_append_fast(
                    if (oka.is_none() && va.is_none()) {
                        vec![concat("  error: ", msga)]
                    } else {
                        xcb_viol_lines(va)
                    },
                    if (okb.is_none() && vb.is_none()) {
                        vec![concat("  error: ", msgb)]
                    } else {
                        xcb_viol_lines(vb)
                    }
                ),
                (if al_truthy(&(ok)) { None } else { xcb_kind_note(idxs, ovr) })
            )
        ))
    }
}

/// Optimization level named by a report tag: "O1" / "a64-O2" -> "-O1" / "-O2", anything else verbatim.
pub fn xcb_opt_of(tag: String) -> String {
    if al_truthy(&(xav_str_contains_p(tag, "O1"))) {
        "-O1"
    } else if al_truthy(&(xav_str_contains_p(tag, "O2"))) {
        "-O2"
    } else {
        tag
    }
}

/// Secret parameter positions with their declared kinds, e.g. "#0:str,#2:fix" ("auto" = inferred, "struct" = field list).
pub fn xcb_secret_desc(idxs: Vec<Val>, ovr: XctAmap) -> String {
    if idxs.is_none() {
        "none"
    } else {
        string_join(
            reverse(
                xav_list_fold(
                    (|acc: XaiStrList, i: i64| -> XaiStrList {
                        let k = ovr.get(i);
                        cons(
                            concat("#", i.to_string(), ":", (if k.is_none() { "auto" } else { (if stringp(k) { k } else { "struct" }) })),
                            acc
                        )
                    }),
                    None,
                    idxs
                )
            ),
            ","
        )
    }
}

/// Note for a failing report whose secret parameters carry no kind suffix: a dynamic type guard on such a parameter is
/// itself checked as a secret branch.
pub fn xcb_kind_note(idxs: Vec<Val>, ovr: XctAmap) -> XaiStrList {
    if al_truthy(&(xav_list_any_p(
        (|i: i64| -> bool {
            ovr.get(i).is_none()
        }),
        idxs
    ))) {
        vec!["  note: a secret index without a kind suffix keeps its dynamic type guard; declare x (fixnum), s (string), v/n (i64-vec) or [..] (struct) when the type is fixed"]
    } else {
        None
    }
}

/// Fail-closed level guard: the error text when a requested level has no input in the dump (zero levels would run), else nil.
pub fn xcb_level_missing(level: String, lmod: Val, mir: Val) -> Val {
    if ((level == "a") && lmod.is_none()) {
        "error: --ct-level a requested but the dump has no AIR-L module"
    } else if ((level == "b") && mir.is_none()) {
        "error: --ct-level b requested but the dump has no MIR"
    } else if (lmod.is_none() && mir.is_none()) {
        "error: the dump has neither AIR-L nor MIR, so no CT level can run"
    } else {
        None
    }
}

/// Report lines of violations: each "  violation: <msg>" line is followed by its class and remediation hint.
pub fn xcb_viol_lines(vs: Vec<Val>) -> XaiStrList {
    reverse(
        xav_list_fold(
            (|acc: Vec<Val>, v| -> Vec<Val> {
                let (cls, hint) = xcb_viol_class(v);
                cons(concat("    class: ", cls, "; hint: ", hint), cons(concat("  violation: ", v), acc))
            }),
            None,
            vs
        )
    )
}

/// True when msg contains any of the needles.
pub fn xcb_has_any(msg: String, needles: XaiStrList) -> bool {
    xav_list_any_p(
        (|n: String| -> bool {
            xav_str_contains_p(msg, n)
        }),
        needles
    )
}

/// Violation class and one-line remediation hint of a violation message: (values class hint). Order matters: the
/// more specific sinks are tested before the generic branch and memory patterns.
pub fn xcb_viol_class(m: String) -> Val {
    if al_truthy(&(xcb_has_any(m, vec!["floating-point"]))) {
        ("secret floating-point operand", "keep secrets in integer limbs; floating-point latency can depend on the data")
    } else if al_truthy(&(xcb_has_any(m, vec!["variable shift"]))) {
        ("secret variable shift", "shift by public amounts only, or compute every candidate shift and mask-select the result")
    } else if al_truthy(&(xcb_has_any(m, vec!["variable-latency"]))) {
        ("secret division", "avoid div/rem on secrets: use Barrett/Montgomery reduction or multiply by a public precomputed inverse")
    } else if al_truthy(&(xcb_has_any(m, vec!["allocation size", "capacity", "length passed to", "allocation length"]))) {
        ("secret alloc length", "allocate a public (maximum) length and mask the payload; lengths must not depend on secrets")
    } else if al_truthy(&(xcb_has_any(m, vec!["secret branch", "secret switch", "secret target register"]))) {
        ("secret branch", concat("replace the secret branch with a masked select (fxand/fxxor with a 0/-1 mask) or compare with bytes-ct-eq / ct-eq;", " if it only builds the returned verdict, pass --ct-declassify <fn>"))
    } else if al_truthy(&(xcb_has_any(m, vec![
        "secret index",
        "secret base address",
        "secret address offset",
        "table lookup",
        "secret pointer",
        "pointer passed to"
    ]))) {
        ("secret memory index", "scan the whole table and mask-select the entry instead of indexing memory with a secret")
    } else if al_truthy(&(xcb_has_any(m, vec!["passed to trap"]))) {
        ("secret type-guard trap", "declare the secret parameter's kind in the spec (x, s, v, n or [..]) so its type guard is proven")
    } else if al_truthy(&(xcb_has_any(m, vec!["unaudited runtime helper", "non-CT-summarized"]))) {
        ("unaudited call", "pass only public values to this builtin or helper, or use a constant-time alternative")
    } else if al_truthy(&(xcb_has_any(m, vec!["thread control block"]))) {
        ("secret runtime-state store", "keep secrets out of runtime thread state; return them as ordinary values")
    } else if al_truthy(&(xcb_has_any(m, vec!["fail closed", "unmodeled", "malformed", "unknown", "mismatch", "not found", "converge"]))) {
        ("unmodeled (fail closed)", "the verifier cannot model this code; simplify it or check a smaller function")
    } else {
        ("constant-time violation", "remove the dependency of timing on secret data")
    }
}

/// Run every spec against one dump file (`rt-mode` permits privileged runtime AIR/MIR); returns `(pair passed failed)`.
// !caps: (!io !fs-ro !try)
pub fn xcb_run_dump_opts(path: String, specs: Vec<Val>, tag: String, level: String, declass: Vec<Val>, rt_tbls: Vec<Val>, rt_mode: bool) -> Val {
    let (ok, form, err) = xcb_read_dump(path);
    if ok.is_none() {
        print(concat("CT-CHECK FAIL [", tag, "] ", err));
        cons(0, 1)
    } else {
        let (okd, lmod, _mir, _derr, _arch) = xcb_split_dump(form);
        let (okv, verr, _nfv) = if (al_truthy(&(okd)) && (!lmod.is_none())) {
    xav_air_verify_mod_ex(lmod, None, rt_mode)
} else {
    (true, "OK", 0)
};
        let aerr = (if al_truthy(&(okv)) { None } else { verr });
        xav_list_fold(
            (|acc, spec| {
                let (okc, lines) = xcb_check_form_pre(form, spec, tag, level, declass, rt_tbls, true, aerr, rt_mode);
                xav_list_fold(
                    (|a, l| {
                        print(l);
                        a
                    }),
                    None,
                    lines
                );
                if al_truthy(&(okc)) {
                    cons(al_wrap((head(acc) + 1)), tail(acc))
                } else {
                    cons(head(acc), al_wrap((tail(acc) + 1)))
                }
            }),
            cons(0, 0),
            specs
        )
    }
}

/// Run every spec against one unprivileged dump file; returns (pair passed failed) report counts.
// !caps: (!io !fs-ro !try)
pub fn xcb_run_dump(path: String, specs: Vec<Val>, tag: String, level: String, declass: Vec<Val>, rt_tbls: Vec<Val>) -> Val {
    xcb_run_dump_opts(path, specs, tag, level, declass, rt_tbls, None)
}

/// CT mode over a source file: dump -O1 and -O2 AIR-L/MIR with the compiler, then check both: (pair passed failed).
/// With a64-p the dumps carry post-RA AArch64 MIR and the report tags are a64-O1 / a64-O2.
// !caps: (!io !fs-ro !exec !try)
pub fn xcb_run_file(comp: String, src: String, td: String, specs: Vec<Val>, level: String, declass: Vec<Val>, a64_p: bool) -> Val {
    let rt_tbls = xav_make_rt_tables();
    let pre = (if al_truthy(&(a64_p)) { "a64-" } else { "" });
    let t1 = concat(pre, "O1");
    let t2 = concat(pre, "O2");
    let p1 = xav_path_join(td, concat(pre, "ct_o1.airdump"));
    let p2 = xav_path_join(td, concat(pre, "ct_o2.airdump"));
    let (ok1, m1) = xav_run_cmd(
    vec![
        comp,
        "--call",
        (if al_truthy(&(a64_p)) { "xa-dump-air-a64-mir-to" } else { "xa-dump-air-mir-to" }),
        "--aln-file-arg",
        src,
        "--arg",
        p1
    ],
    concat("dump-air ", t1)
);
    if ok1.is_none() {
        print(concat("CT-CHECK FAIL [", t1, "] ", m1));
        cons(0, 1)
    } else {
        let (ok2, m2) = xav_run_cmd(
    vec![
        comp,
        "--call",
        (if al_truthy(&(a64_p)) { "xa-dump-air-a64-mir-o2-to" } else { "xa-dump-air-mir-o2-to" }),
        "--aln-file-arg",
        src,
        "--arg",
        p2
    ],
    concat("dump-air ", t2)
);
        if ok2.is_none() {
            print(concat("CT-CHECK FAIL [", t2, "] ", m2));
            cons(0, 1)
        } else {
            let r1 = xcb_run_dump(p1, specs, t1, level, declass, rt_tbls);
            let r2 = xcb_run_dump(p2, specs, t2, level, declass, rt_tbls);
            cons(al_wrap((head(r1) + head(r2))), al_wrap((tail(r1) + tail(r2))))
        }
    }
}

