// [Alien pure view (rust) | 261 fns, 0 structs | 0 effectful]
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

/// True for an integer that fits the 61-bit fixnum range (BigInt literals and floats are never fixnums).
pub fn xct_fix_p(x: Val) -> bool {
    (numberp(x) && ((x >= -1152921504606846976) && (x < 1152921504606846976)))
}

/// Build a normalized abstract value: a fully known value is always public.
pub fn xct_mk(s: Val, kz: i64, ko: i64, hz: Val, fx: Val, rs: Val, so: Val) -> Val {
    let full = (if al_truthy(&(hz)) { ((kz | ko) == 65535) } else { None });
    vec![
        (if al_truthy(&(full)) { None } else { s }),
        kz,
        ko,
        hz,
        (if al_truthy(&(full)) { true } else { fx }),
        rs,
        so,
        hz,
        None,
        None,
        None,
        None,
        None
    ]
}

/// Secret flag of an abstract value.
pub fn xct_s(v: Val) -> Val {
    al_at(v, 0)
}

/// Known-zero mask of bits 0..15.
pub fn xct_kz(v: Val) -> i64 {
    al_at(v, 1)
}

/// Known-one mask of bits 0..15.
pub fn xct_ko(v: Val) -> i64 {
    al_at(v, 2)
}

/// True when bits 16..63 are known zero.
pub fn xct_hz(v: Val) -> Val {
    al_at(v, 3)
}

/// True when the value lies in the signed 61-bit fixnum range.
pub fn xct_fx(v: Val) -> Val {
    al_at(v, 4)
}

/// Region set the value may point into (nil = not a pointer).
pub fn xct_rs(v: Val) -> Val {
    al_at(v, 5)
}

/// Stack offset of a stack pointer (Level B), or nil.
pub fn xct_so(v: Val) -> Val {
    al_at(v, 6)
}

/// True when the value is known non-negative.
pub fn xct_nn(v: Val) -> Val {
    al_at(v, 7)
}

/// Object position of a pointer (exact, (lb) or nil).
pub fn xct_po(v: Val) -> Val {
    al_at(v, 8)
}

/// Possible exact byte lengths of the string v points to, when v is a tagged string pointer (object position 2).
pub fn xct_ln(v: Val) -> Val {
    if (xct_po(v) == 2) {
        al_at(v, 9)
    } else {
        None
    }
}

/// True for an object length/capacity word: it counts elements of an allocated object, so it is below 2^57 (no
/// virtual address space holds 2^57 bytes) and shifting it left by at most 3 stays a non-negative fixnum.
pub fn xct_sm(v: Val) -> Val {
    al_at(v, 10)
}

/// Known signed lower bound of a non-negative fixnum scalar (Level B `xcb-sgn-refine`), or nil.
pub fn xct_lb(v: Val) -> Val {
    al_at(v, 11)
}

/// Proven exclusive unsigned upper bound u > 0 (0 <=u v < u, Level B `xcb-uub-refine`), or nil.
pub fn xct_uub(v: Val) -> Val {
    al_at(v, 12)
}

/// Effective exclusive unsigned upper bound u > 0 (0 <=u v < u) from slot 12 and known bits (hz + kz), or nil.
pub fn xct_uub_of(v: Val) -> Val {
    let u0 = xct_uub(v);
    let kb = (if al_truthy(&(xct_hz(v))) { al_wrap(((xct_kz(v) ^ 65535) + 1)) } else { None });
    if (numberp(u0) && numberp(kb)) {
        if (u0 < kb) {
            u0
        } else {
            kb
        }
    } else if numberp(u0) {
        u0
    } else if numberp(kb) {
        kb
    } else {
        None
    }
}

/// Effective lower bound of a non-negative scalar `v` (from slot 11 or exact known constant), or nil.
pub fn xct_lb_of(v: Val) -> Val {
    if numberp(xct_lb(v)) {
        xct_lb(v)
    } else if al_truthy(&(xct_known_p(v))) {
        xct_ko(v)
    } else {
        None
    }
}

/// Align an inclusive non-negative bound `m` down using trailing known-zero bits `kz` (up to 64-byte stride).
// local
fn xct_align_max(m: i64, kz: i64) -> i64 {
    if ((kz & 63) == 63) {
        (m & -64)
    } else if ((kz & 31) == 31) {
        (m & -32)
    } else if ((kz & 15) == 15) {
        (m & -16)
    } else if ((kz & 7) == 7) {
        (m & -8)
    } else if ((kz & 3) == 3) {
        (m & -4)
    } else if ((kz & 1) == 1) {
        (m & -2)
    } else {
        m
    }
}

/// Inclusive upper bound of a proven non-negative scalar `v` (from exclusive `xct-uub-of` and trailing known-zero
/// alignment bits in `kz`), or nil when unbounded.
pub fn xct_max_of(v: Val) -> Val {
    let u = xct_uub_of(v);
    if ((!numberp(u)) || (u <= 0)) {
        None
    } else {
        xct_align_max(al_wrap((u - 1)), xct_kz(v))
    }
}

/// Copy v with length set ln.
pub fn xct_with_ln(v: Val, ln: Val) -> Val {
    map_put(v, 9, ln)
}

/// Join of two length sets: their union, or unknown (nil) when either is unknown or the union exceeds 8 lengths.
pub fn xct_ln_join(a: Val, b: Val) -> Val {
    if (a.is_none() || b.is_none()) {
        None
    } else {
        let u = xav_list_fold(
            (|acc, k| {
                map_put(acc, k, true)
            }),
            a,
            map_keys(b)
        );
        if (u.len() > 8) {
            None
        } else {
            u
        }
    }
}

/// Copy v marked non-negative.
pub fn xct_with_nn(v: Val) -> Val {
    map_put(v, 7, true)
}

/// Copy v with object position po.
pub fn xct_with_po(v: Val, po: Val) -> Val {
    map_put(v, 8, po)
}

/// The region set of an unattributed pointer.
pub fn xct_unk_rs() -> Val {
    map_put(HashMap::new(), "unk", true)
}

/// A public value with no known bits that is not a pointer.
pub fn xct_pub() -> Val {
    xct_mk(None, 0, 0, None, None, None, None)
}

/// Fail-closed top: a secret value that may point anywhere.
pub fn xct_top() -> Val {
    xct_mk(true, 0, 0, None, None, xct_unk_rs(), None)
}

/// A secret scalar with no known bits.
pub fn xct_sec() -> Val {
    xct_mk(true, 0, 0, None, None, None, None)
}

/// Abstract value of an integer constant (BigInt constants are public with no known bits).
pub fn xct_const(c: Val) -> Val {
    if al_truthy(&(xct_fix_p(c))) {
        let lo = (c & 65535);
        let v = xct_mk(None, (lo ^ 65535), lo, ((c >= 0) && (c < 65536)), true, None, None);
        if (c >= 0) {
            xct_with_nn(v)
        } else {
            v
        }
    } else {
        xct_pub()
    }
}

/// Copy v with a new secret flag.
pub fn xct_with_s(v: Val, s: Val) -> Val {
    map_put(v, 0, (if al_truthy(&(xct_known_p(v))) { None } else { s }))
}

/// Copy v with a new region set and stack offset.
pub fn xct_with_rs(v: Val, rs: Val, so: Val) -> Val {
    map_put(map_put(v, 5, rs), 6, so)
}

/// True when every bit of v is known (v is a public constant).
pub fn xct_known_p(v: Val) -> bool {
    (if al_truthy(&(xct_hz(v))) { ((xct_kz(v) | xct_ko(v)) == 65535) } else { None })
}

/// The low 3 bits (object tag) of v when all three are known, else -1.
pub fn xct_low3(v: Val) -> i64 {
    if (((xct_kz(v) | xct_ko(v)) & 7) == 7) {
        (xct_ko(v) & 7)
    } else {
        -1
    }
}

/// True when v is statically a tagged fixnum (low 3 bits known zero), so type dispatch on it is public.
pub fn xct_fixnum_p(v: Val) -> bool {
    (xct_low3(v) == 0)
}

/// Number of consecutive known low bits of v (0..16).
pub fn xct_tknown(v: Val, i: i64) -> i64 {
    if (i >= 16) {
        16
    } else if ((((xct_kz(v) | xct_ko(v)) >> (i & 63)) & 1) == 0) {
        i
    } else {
        xct_tknown(v, al_wrap((i + 1)))
    }
}

/// Mask with the low n bits set (0 <= n <= 16).
pub fn xct_lomask(n: i64) -> i64 {
    al_wrap((al_wrap((1 << (n & 63))) - 1))
}

/// Union of two region sets where nil means not a pointer.
pub fn xct_rs_union(a: Val, b: Val) -> Val {
    if a.is_none() {
        b
    } else if b.is_none() {
        a
    } else {
        xav_map_union(a, b)
    }
}

/// Add the unattributed region to a region set.
pub fn xct_rs_add_unk(rs: Val) -> Val {
    map_put((if rs.is_none() { HashMap::new() } else { rs }), "unk", true)
}

/// Region set of v once its bytes round-trip through memory or a partial rewrite: its own regions, plus the
/// unattributed region for a stack address (the frame offset is lost).
pub fn xct_mem_rs(v: Val) -> Val {
    if xct_so(v).is_none() {
        xct_rs(v)
    } else {
        xct_rs_add_unk(xct_rs(v))
    }
}

/// Region set rs of the words a memory access at byte offset off overlaps, as the accessed bytes carry it: an
/// unaligned access mixes the bytes of a pointer with its neighbour's, so any pointer there becomes unattributed.
pub fn xct_span_rs(rs: Val, off: i64) -> Val {
    if (rs.is_none() || ((off & 7) == 0)) {
        rs
    } else {
        xct_rs_add_unk(rs)
    }
}

/// Join of two region sets at a control-flow merge: a pointer joined with a non-pointer becomes unattributed.
pub fn xct_rs_join(a: Val, b: Val) -> Val {
    if (a.is_none() && b.is_none()) {
        None
    } else if (a.is_none() || b.is_none()) {
        map_put(xct_rs_union(a, b), "unk", true)
    } else {
        xav_map_union(a, b)
    }
}

/// Monotonic finite-height upper-bound join for `slot 12` (`uub`): preserves exact `u` when both sides agree or one
/// side is a known constant `< u`, otherwise jumps up through a 9-level power-of-two ladder to guarantee O(1) fixpoint.
// local
fn xct_uub_ladder(u: i64) -> Val {
    if (u <= 16) {
        16
    } else if (u <= 32) {
        32
    } else if (u <= 64) {
        64
    } else if (u <= 128) {
        128
    } else if (u <= 256) {
        256
    } else if (u <= 512) {
        512
    } else if (u <= 1024) {
        1024
    } else if (u <= 4096) {
        4096
    } else {
        None
    }
}

/// Join two optional exclusive unsigned upper bounds (`a`/`b` abstract values, `ua`/`ub` effective `xct-uub-of`).
/// Keeps slot 12 nil when neither side carries an explicit bound (known bits already capture `0|k`), adopts an explicit
/// bound `sb`/`sa` verbatim when it covers the other side's known-bit bound, and ladders distinct explicit bounds.
// local
fn xct_uub_join(a: Val, b: Val, ua: Val, ub: Val) -> Val {
    let sa = xct_uub(a);
    let sb = xct_uub(b);
    if ((!numberp(ua)) || (!numberp(ub))) {
        None
    } else if (sa.is_none() && sb.is_none()) {
        None
    } else if (numberp(sa) && (sb.is_none() || (sb <= sa)) && (ub <= sa)) {
        sa
    } else if (sa.is_none() && numberp(sb) && (ua <= sb)) {
        sb
    } else if (numberp(sa) && numberp(sb) && (sa == sb)) {
        sa
    } else if (ua == ub) {
        ua
    } else if (al_truthy(&(xct_known_p(a))) && (xct_ko(a) < ub)) {
        ub
    } else if (al_truthy(&(xct_known_p(b))) && (xct_ko(b) < ua)) {
        ua
    } else {
        xct_uub_ladder((if (ua > ub) { ua } else { ub }))
    }
}

/// Least upper bound of two abstract values (nil is bottom = not yet reached).
/// Joining a heap pointer with the exact tagged nil sentinel (word 7, modeled as "const" at Level A) keeps
/// its region set plus "const" rather than widening to "unk".
pub fn xct_join(a: Val, b: Val) -> Val {
    if a.is_none() {
        b
    } else if b.is_none() {
        a
    } else if al_truthy(&(xct_same_p(a, b))) {
        a
    } else {
        let so_a = xct_so(a);
        let so_b = xct_so(b);
        let so_eq = ((!so_a.is_none()) && ((!so_b.is_none()) && (so_a == so_b)));
        let ra = if (al_truthy(&(xct_exact_nil_p(a))) && (!xct_rs(b).is_none())) {
            map_put(HashMap::new(), "const", true)
        } else {
            xct_rs(a)
        };
        let rb = if (al_truthy(&(xct_exact_nil_p(b))) && (!xct_rs(a).is_none())) {
            map_put(HashMap::new(), "const", true)
        } else {
            xct_rs(b)
        };
        let rs = xct_rs_join(ra, rb);
        let rs2 = if ((!al_truthy(&(so_eq))) && ((!so_a.is_none()) || (!so_b.is_none()))) {
            xct_rs_add_unk(rs)
        } else {
            rs
        };
        let r = xct_mk(al_or(xct_s(a), || xct_s(b)), (xct_kz(a) & xct_kz(b)), (xct_ko(a) & xct_ko(b)), (if al_truthy(&(xct_hz(a))) { xct_hz(b) } else { None }), (if al_truthy(&(xct_fx(a))) { xct_fx(b) } else { None }), rs2, (if al_truthy(&(so_eq)) { so_a } else { None }));
        let la = xct_lb_of(a);
        let lb = xct_lb_of(b);
        let ua = xct_uub_of(a);
        let ub = xct_uub_of(b);
        map_put(map_put(map_put(xct_with_ln(xct_with_po((if (al_truthy(&(xct_nn(a))) && al_truthy(&(xct_nn(b)))) { xct_with_nn(r) } else { r }), xct_po_join(xct_po(a), xct_po(b))), xct_ln_join(xct_ln(a), xct_ln(b))), 10, (if al_truthy(&(xct_sm(a))) { xct_sm(b) } else { None })), 11, if (numberp(la) && numberp(lb) && (numberp(xct_lb(a)) || numberp(xct_lb(b)) || (!(la == lb)))) {
            (if (la < lb) { la } else { lb })
        } else {
            None
        }), 12, xct_uub_join(a, b, ua, ub))
    }
}

/// Lower bound of an object position (nil when unknown).
pub fn xct_po_lb(p: Val) -> Val {
    if p.is_none() {
        None
    } else if pairp(p) {
        head(p)
    } else {
        p
    }
}

/// Upper bound of an object position (exact integer or `(lo . hi)` finite interval; nil when unbounded/unknown).
pub fn xct_po_ub(p: Val) -> Val {
    if numberp(p) {
        p
    } else if (pairp(p) && numberp(tail(p))) {
        tail(p)
    } else {
        None
    }
}

/// Join of two object positions: equal exact or interval positions stay unchanged, otherwise the smaller lower bound.
pub fn xct_po_join(a: Val, b: Val) -> Val {
    if (a.is_none() || b.is_none()) {
        None
    } else if (a == b) {
        a
    } else {
        vec![(if (xct_po_lb(a) < xct_po_lb(b)) { xct_po_lb(a) } else { xct_po_lb(b) })]
    }
}

/// Add two fixnums, returning nil if either operand or the sum leaves [-2^58, 2^58] so object positions stay below 2^63.
pub fn xct_po_sum(a: i64, b: i64) -> Val {
    let lim = 288230376151711744;
    if ((a < al_wrap((0 - lim))) || (a > lim) || (b < al_wrap((0 - lim))) || (b > lim)) {
        None
    } else {
        let s = al_wrap((a + b));
        if ((s < al_wrap((0 - lim))) || (s > lim)) {
            None
        } else {
            s
        }
    }
}

/// Shift an object position by a constant (preserving exact integers and `(lo . hi)` intervals).
pub fn xct_po_add(p: Val, k: i64) -> Val {
    if p.is_none() {
        None
    } else {
        let s = xct_po_sum(xct_po_lb(p), k);
        let u = xct_po_ub(p);
        if s.is_none() {
            None
        } else if (!pairp(p)) {
            s
        } else if numberp(u) {
            let su = xct_po_sum(u, k);
            if su.is_none() {
                vec![s]
            } else {
                cons(s, su)
            }
        } else {
            vec![s]
        }
    }
}

/// Position of a + b (or a - b): pointer plus a known constant shifts it; a pointer with a known upper bound plus a
/// bounded non-negative scalar keeps an exact `(lo . hi)` interval; an exact pointer plus an unbounded nn scalar
/// keeps a lower bound `(lo)` (chaining a second unbounded nn offset fails closed against 2^64 wrap).
pub fn xct_po_addsub(a: Val, b: Val, sub_p: bool) -> Val {
    let pa = xct_po(a);
    let pb = xct_po(b);
    if ((!pa.is_none()) && pb.is_none() && al_truthy(&(xct_known_p(b)))) {
        xct_po_add(pa, (if al_truthy(&(sub_p)) { al_wrap((0 - xct_ko(b))) } else { xct_ko(b) }))
    } else if ((!pa.is_none()) &&
        pb.is_none() &&
        (!al_truthy(&(sub_p))) &&
        al_truthy(&(xct_nn(b))) &&
        xct_rs(b).is_none()) {
        let ua = xct_po_ub(pa);
        let mb = xct_max_of(b);
        let lbb = xct_lb_of(b);
        if (numberp(ua) && numberp(mb) && (mb <= 67108864)) {
            let lo0 = (if (numberp(lbb) && (lbb >= 0)) { xct_po_sum(xct_po_lb(pa), lbb) } else { xct_po_lb(pa) });
            let lo = (if lo0.is_none() { xct_po_lb(pa) } else { lo0 });
            let hi = xct_po_sum(ua, mb);
            if hi.is_none() {
                vec![lo]
            } else {
                cons(lo, hi)
            }
        } else if numberp(pa) {
            vec![pa]
        } else {
            None
        }
    } else if ((!al_truthy(&(sub_p))) && (!pb.is_none()) && pa.is_none() && al_truthy(&(xct_known_p(a)))) {
        xct_po_add(pb, xct_ko(a))
    } else if ((!al_truthy(&(sub_p))) &&
        (!pb.is_none()) &&
        pa.is_none() &&
        al_truthy(&(xct_nn(a))) &&
        xct_rs(a).is_none()) {
        let ub = xct_po_ub(pb);
        let ma = xct_max_of(a);
        let lba = xct_lb_of(a);
        if (numberp(ub) && numberp(ma) && (ma <= 67108864)) {
            let lo0 = (if (numberp(lba) && (lba >= 0)) { xct_po_sum(xct_po_lb(pb), lba) } else { xct_po_lb(pb) });
            let lo = (if lo0.is_none() { xct_po_lb(pb) } else { lo0 });
            let hi = xct_po_sum(ub, ma);
            if hi.is_none() {
                vec![lo]
            } else {
                cons(lo, hi)
            }
        } else if numberp(pb) {
            vec![pb]
        } else {
            None
        }
    } else {
        None
    }
}

/// Canonical string of a region set.
pub fn xct_rs_ser(rs: Val) -> String {
    if rs.is_none() {
        "-"
    } else {
        map_keys(rs).to_string()
    }
}

/// Canonical string of an abstract value, used for change detection and call-context keys.
pub fn xct_ser(v: Val) -> String {
    if v.is_none() {
        "_"
    } else {
        concat((if al_truthy(&(xct_s(v))) { "S" } else { "P" }), xct_kz(v).to_string(), "/", xct_ko(v).to_string(), (if al_truthy(&(xct_hz(v))) { "h" } else { "" }), (if al_truthy(&(xct_fx(v))) { "f" } else { "" }), xct_rs_ser(xct_rs(v)), (if xct_so(v).is_none() { "" } else { concat("@", xct_so(v).to_string()) }), (if al_truthy(&(xct_nn(v))) { "n" } else { "" }), (if xct_po(v).is_none() { "" } else { concat("p", xct_po(v).to_string()) }), (if xct_ln(v).is_none() { "" } else { concat("l", map_keys(xct_ln(v)).to_string()) }), (if al_truthy(&(xct_sm(v))) { "q" } else { "" }), (if xct_lb(v).is_none() { "" } else { concat("b", xct_lb(v).to_string()) }), (if xct_uub(v).is_none() { "" } else { concat("u", xct_uub(v).to_string()) }))
    }
}

/// True when two abstract values are identical.
pub fn xct_same_p(a: Val, b: Val) -> bool {
    (xct_ser(a) == xct_ser(b))
}

/// Bitwise and: a bit is known zero when either side is, known one when both are. Masking with a value known to be
/// a non-negative fixnum m gives a result in [0, m], and for any non-negative scalar `a` with `0 <= a < u`,
/// `(a & b) <= a < u` preserves the exclusive upper bound `u` (and symmetrically for `b`).
pub fn xct_and(a: Val, b: Val) -> Val {
    let hz = al_or(xct_hz(a), || xct_hz(b));
    let nfx = al_or(
        (if al_truthy(&(xct_nn(a))) { xct_fx(a) } else { None }),
        || (if al_truthy(&(xct_nn(b))) { xct_fx(b) } else { None })
    );
    let r = xct_mk(al_or(xct_s(a), || xct_s(b)), (xct_kz(a) | xct_kz(b)), (xct_ko(a) & xct_ko(b)), hz, if al_truthy(&(hz)) {
        hz
    } else {
        (if al_truthy(&(nfx)) { nfx } else { (if al_truthy(&(xct_fx(a))) { xct_fx(b) } else { None }) })
    }, xct_rs_union(xct_mem_rs(a), xct_mem_rs(b)), None);
    let r1 = (if (al_truthy(&(xct_nn(a))) || al_truthy(&(xct_nn(b)))) { xct_with_nn(r) } else { r });
    let ua = if (al_truthy(&(xct_nn(a))) && al_truthy(&(xct_scalar_p(a))) && al_truthy(&(xct_scalar_p(b)))) {
        xct_uub(a)
    } else {
        None
    };
    let ub = if (al_truthy(&(xct_nn(b))) && al_truthy(&(xct_scalar_p(a))) && al_truthy(&(xct_scalar_p(b)))) {
        xct_uub(b)
    } else {
        None
    };
    let u = (if (numberp(ua) && numberp(ub)) { (if (ua < ub) { ua } else { ub }) } else { (if numberp(ua) { ua } else { (if numberp(ub) { ub } else { None }) }) });
    if (numberp(u) && (!al_truthy(&(xct_known_p(r1))))) {
        map_put(r1, 12, u)
    } else {
        r1
    }
}

/// Bitwise or.
pub fn xct_or(a: Val, b: Val) -> Val {
    xct_mk(al_or(xct_s(a), || xct_s(b)), (xct_kz(a) & xct_kz(b)), (xct_ko(a) | xct_ko(b)), (if al_truthy(&(xct_hz(a))) { xct_hz(b) } else { None }), (if al_truthy(&(xct_fx(a))) { xct_fx(b) } else { None }), xct_rs_union(xct_mem_rs(a), xct_mem_rs(b)), None)
}

/// Bitwise xor.
pub fn xct_xor(a: Val, b: Val) -> Val {
    let kz = ((xct_kz(a) & xct_kz(b)) | (xct_ko(a) & xct_ko(b)));
    let ko = ((xct_kz(a) & xct_ko(b)) | (xct_ko(a) & xct_kz(b)));
    xct_mk(al_or(xct_s(a), || xct_s(b)), kz, ko, (if al_truthy(&(xct_hz(a))) { xct_hz(b) } else { None }), (if al_truthy(&(xct_fx(a))) { xct_fx(b) } else { None }), xct_rs_union(xct_mem_rs(a), xct_mem_rs(b)), None)
}

/// True when v carries no pointer provenance (neither heap/global/TCB region set nor stack offset).
pub fn xct_scalar_p(v: Val) -> bool {
    (xct_rs(v).is_none() && xct_so(v).is_none())
}

/// Addition or subtraction: low bits stay known up to the first unknown bit of either operand. For pure non-pointer
/// 64-bit scalars, adding two [0, 2^16) values stays in [0, 2^17 - 2] (nn and fx, not hz), and adding two non-negative
/// fixnums [0, 2^60) stays in [0, 2^61 - 2] < 2^63 (nn only, fx cleared so sums cannot chain toward 2^63).
pub fn xct_addsub(a: Val, b: Val, sub_p: bool) -> Val {
    let n = (if (xct_tknown(a, 0) < xct_tknown(b, 0)) { xct_tknown(a, 0) } else { xct_tknown(b, 0) });
    let m = xct_lomask(n);
    let r = (if al_truthy(&(sub_p)) {
        al_wrap((xct_ko(a) - xct_ko(b)))
    } else {
        al_wrap((xct_ko(a) + xct_ko(b)))
    } & m);
    let so = (if ((!xct_so(a).is_none()) && al_truthy(&(xct_known_p(b)))) { if al_truthy(&(sub_p)) {
        xcb_fx_sub(xct_so(a), xct_ko(b))
    } else {
        xcb_fx_add(xct_so(a), xct_ko(b))
    } } else { (if ((!al_truthy(&(sub_p))) && (!xct_so(b).is_none()) && al_truthy(&(xct_known_p(a)))) { xcb_fx_add(xct_so(b), xct_ko(a)) } else { None }) });
    let rs = xct_rs_union(xct_rs(a), xct_rs(b));
    let rs2 = if (so.is_none() && ((!xct_so(a).is_none()) || (!xct_so(b).is_none()))) {
        xct_rs_add_unk(rs)
    } else {
        rs
    };
    let pure = if rs2.is_none() {
        if so.is_none() {
            (if al_truthy(&(xct_scalar_p(a))) { xct_scalar_p(b) } else { None })
        } else {
            None
        }
    } else {
        None
    };
    let s = al_or(xct_s(a), || xct_s(b));
    let kz = ((r ^ m) & m);
    xct_lb_sub(a, b, sub_p, xct_with_po((if (al_truthy(&(xct_known_p(a))) && al_truthy(&(xct_known_p(b)))) { xct_with_rs(xct_const((if al_truthy(&(sub_p)) { (xct_ko(a) - xct_ko(b)) } else { (xct_ko(a) + xct_ko(b)) })), rs2, so) } else { (if (al_truthy(&(xct_known_p(b))) &&
        (xct_ko(b) == 0) &&
        (!al_truthy(&(xct_s(b)))) &&
        al_truthy(&(xct_scalar_p(b)))) { a } else { (if ((!al_truthy(&(sub_p))) &&
        al_truthy(&(xct_known_p(a))) &&
        (xct_ko(a) == 0) &&
        (!al_truthy(&(xct_s(a)))) &&
        al_truthy(&(xct_scalar_p(a)))) { b } else { (if ((!al_truthy(&(sub_p))) &&
        al_truthy(&(pure)) &&
        al_truthy(&(xct_hz(a))) &&
        al_truthy(&(xct_hz(b)))) { xct_with_nn(xct_mk(s, kz, r, None, true, None, None)) } else { (if ((!al_truthy(&(sub_p))) &&
        al_truthy(&(pure)) &&
        al_truthy(&(xct_nn(a))) &&
        al_truthy(&(xct_fx(a))) &&
        al_truthy(&(xct_nn(b))) &&
        al_truthy(&(xct_fx(b)))) { xct_with_nn(xct_mk(s, kz, r, None, None, None, None)) } else { xct_mk(s, kz, r, None, None, rs2, so) }) }) }) }) }), xct_po_addsub(a, b, sub_p)))
}

/// Propagate lower bound (`lb`, slot 11) and exclusive unsigned upper bound (`uub`, slot 12) for pure scalar
/// `a - k` (when `lb(a) >= k >= 0`) and `a + b` (when both `a` and `b` are non-negative with bounded `xct-max-of`).
pub fn xct_lb_sub(a: Val, b: Val, sub_p: bool, r: Val) -> Val {
    let pure = (if al_truthy(&(xct_scalar_p(a))) { xct_scalar_p(b) } else { None });
    let la = xct_lb_of(a);
    let r1 = (if (al_truthy(&(sub_p)) && al_truthy(&(xct_nfx_k_p(a, b))) && numberp(la) && (la >= xct_ko(b))) { {
        let k = xct_ko(b);
        let r0 = map_put(xct_with_nn(map_put(r, 4, true)), 11, al_wrap((la - k)));
        let ma = xct_max_of(a);
        if (numberp(ma) && (ma <= 67108864) && (ma >= k)) {
            map_put(r0, 12, al_wrap((al_wrap((ma - k)) + 1)))
        } else {
            r0
        }
    } } else { (if ((!al_truthy(&(sub_p))) &&
        al_truthy(&(xct_nfx_k_p(a, b))) &&
        numberp(la) &&
        (la >= 0) &&
        (xct_ko(b) >= 0) &&
        (!al_truthy(&(xct_known_p(r))))) { map_put(r, 11, la) } else { r }) });
    if ((!al_truthy(&(sub_p))) &&
        al_truthy(&(pure)) &&
        al_truthy(&(xct_nn(a))) &&
        al_truthy(&(xct_nn(b))) &&
        (!al_truthy(&(xct_known_p(r1))))) {
        let ma = xct_max_of(a);
        let mb = xct_max_of(b);
        if (numberp(ma) && numberp(mb) && (ma <= 67108864) && (mb <= 67108864)) {
            let sm = al_wrap((ma + mb));
            let r2 = map_put(xct_with_nn(r1), 4, true);
            let r3 = (if (sm < 65536) { map_put(r2, 3, true) } else { r2 });
            if ((numberp(xct_uub(a)) || numberp(xct_uub(b))) && (sm <= 4096)) {
                let ea = (if numberp(xct_uub(a)) { xct_align_max(al_wrap((xct_uub(a) - 1)), xct_kz(a)) } else { ma });
                let eb = (if numberp(xct_uub(b)) { xct_align_max(al_wrap((xct_uub(b) - 1)), xct_kz(b)) } else { mb });
                let es = al_wrap((ea + eb));
                if (es <= 4096) {
                    map_put(r3, 12, al_wrap((es + 1)))
                } else {
                    r3
                }
            } else {
                r3
            }
        } else {
            r1
        }
    } else {
        r1
    }
}

/// True when a is a non-negative fixnum scalar and b a known constant in [0, 2^16): a + b < 2^61 stays non-negative.
pub fn xct_nfx_k_p(a: Val, b: Val) -> bool {
    if al_truthy(&(xct_nn(a))) {
        if al_truthy(&(xct_fx(a))) {
            if xct_rs(a).is_none() {
                if xct_so(a).is_none() {
                    (if al_truthy(&(xct_known_p(b))) { (xct_rs(b).is_none() && xct_so(b).is_none()) } else { None })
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

/// Multiplication: trailing known-zero bits add up.
pub fn xct_mul(a: Val, b: Val) -> Val {
    let za = xct_tz(a, 0);
    let zb = xct_tz(b, 0);
    let z = (if (al_wrap((za + zb)) > 16) { 16 } else { al_wrap((za + zb)) });
    let rs = xct_rs_union(xct_mem_rs(a), xct_mem_rs(b));
    if (al_truthy(&(xct_known_p(a))) && al_truthy(&(xct_known_p(b)))) {
        xct_with_rs(xct_const((xct_ko(a) * xct_ko(b))), rs, None)
    } else {
        xct_mk(al_or(xct_s(a), || xct_s(b)), xct_lomask(z), 0, None, None, rs, None)
    }
}

/// Number of consecutive known-zero low bits of v (0..16).
pub fn xct_tz(v: Val, i: i64) -> i64 {
    if (i >= 16) {
        16
    } else if (((xct_kz(v) >> (i & 63)) & 1) == 0) {
        i
    } else {
        xct_tz(v, al_wrap((i + 1)))
    }
}

/// Shift a scalar by constant k, preserving non-negativity when the sign bit is proved zero.
/// Keep the 16-bit bound only when the source bits that would leave the low 16 are also known zero.
pub fn xct_shl_k(a: Val, k: i64) -> Val {
    if (k <= 0) {
        a
    } else if (al_truthy(&(xct_known_p(a))) && (k < 32) && xct_rs(a).is_none() && xct_so(a).is_none()) {
        xct_const(al_wrap((xct_ko(a) << (k & 63))))
    } else if (k >= 16) {
        xct_mk(xct_s(a), 65535, 0, None, None, xct_mem_rs(a), None)
    } else {
        let hz_nn = (if al_truthy(&(xct_hz(a))) { (xct_rs(a).is_none() && xct_so(a).is_none()) } else { None });
        let hz = if al_truthy(&(hz_nn)) {
            ((xct_kz(a) >> (al_wrap((16 - k)) & 63)) == xct_lomask(k))
        } else {
            None
        };
        let fx_nn = if (k <= 3) {
            if al_truthy(&(xct_nn(a))) {
                (if al_truthy(&(xct_fx(a))) { (xct_rs(a).is_none() && xct_so(a).is_none()) } else { None })
            } else {
                None
            }
        } else {
            None
        };
        let r = xct_mk(xct_s(a), ((al_wrap((xct_kz(a) << (k & 63))) | xct_lomask(k)) & 65535), (al_wrap((xct_ko(a) << (k & 63))) & 65535), hz, (if al_truthy(&(hz_nn)) { hz_nn } else { (if al_truthy(&(fx_nn)) { xct_sm(a) } else { None }) }), xct_mem_rs(a), None);
        let ua = if (al_truthy(&(xct_nn(a))) && xct_rs(a).is_none() && xct_so(a).is_none()) {
            (if numberp(xct_uub(a)) { xct_uub(a) } else { xct_uub_of(a) })
        } else {
            None
        };
        let nu = if (numberp(ua) && (ua > 0) && (ua <= 67108864) && (al_wrap((ua << (k & 63))) <= 67108864)) {
            al_wrap((ua << (k & 63)))
        } else {
            None
        };
        let r1 = (if (al_truthy(&(hz_nn)) || al_truthy(&(fx_nn)) || numberp(nu)) { xct_with_nn(r) } else { r });
        if numberp(nu) {
            map_put(r1, 12, nu)
        } else {
            r1
        }
    }
}

/// Arithmetic (arith-p) or logical right shift by the constant k; either shift keeps a non-negative value
/// non-negative (the sign bit shifted in by sar is 0) and tightens any proven `uub`.
pub fn xct_shr_k(a: Val, k: i64, arith_p: bool) -> Val {
    let fx = al_or(
        (if al_truthy(&(arith_p)) { (k >= 3) } else { None }),
        || if (k >= 4) {
            true
        } else {
            al_or(xct_hz(a), || (if al_truthy(&(arith_p)) { xct_fx(a) } else { None }))
        }
    );
    let rs = xct_mem_rs(a);
    let ua = if (al_truthy(&(xct_nn(a))) && xct_rs(a).is_none() && xct_so(a).is_none()) {
        xct_uub_of(a)
    } else {
        None
    };
    let nu = if (numberp(ua) && (ua > 0) && (k < 16)) {
        al_wrap(((al_wrap((ua - 1)) >> (k & 63)) + 1))
    } else {
        None
    };
    let r = (if (k <= 0) { a } else { (if ((k >= 16) && al_truthy(&(xct_hz(a)))) { xct_with_rs(xct_const(0), rs, None) } else { (if (k >= 16) { xct_mk(xct_s(a), 0, 0, None, fx, rs, None) } else { (if al_truthy(&(xct_hz(a))) { xct_mk(xct_s(a), ((xct_kz(a) >> (k & 63)) | (65535 ^ (65535 >> (k & 63)))), (xct_ko(a) >> (k & 63)), true, true, rs, None) } else { (if (!al_truthy(&(xct_nn(a)))) { xct_mk(xct_s(a), (xct_kz(a) >> (k & 63)), (xct_ko(a) >> (k & 63)), None, fx, rs, None) } else { xct_with_nn(xct_mk(xct_s(a), (xct_kz(a) >> (k & 63)), (xct_ko(a) >> (k & 63)), None, fx, rs, None)) }) }) }) }) });
    if ((k > 0) && numberp(nu)) {
        map_put(r, 12, nu)
    } else {
        r
    }
}

/// Bitwise not.
pub fn xct_not(a: Val) -> Val {
    xct_mk(xct_s(a), xct_ko(a), xct_kz(a), None, xct_fx(a), xct_mem_rs(a), None)
}

/// A data-dependent scalar result of the given operands with no known bits.
pub fn xct_data(avs: Vec<Val>) -> Val {
    let rs = xav_list_fold(
        (|acc, v| {
            xct_rs_union(acc, xct_mem_rs(v))
        }),
        None,
        avs
    );
    xct_mk(xav_list_any_p(
        (|v| -> bool {
            (!xct_s(v).is_none())
        }),
        avs
    ), 0, 0, None, None, rs, None)
}

/// Zero-extension from a width in bits (8, 16 or 32; 1 for booleans).
pub fn xct_zext(a: Val, w: i64) -> Val {
    let rs = xct_mem_rs(a);
    if (w <= 1) {
        xct_mk(xct_s(a), (xct_kz(a) | 65534), (xct_ko(a) & 1), true, true, rs, None)
    } else if (w <= 8) {
        xct_mk(xct_s(a), (xct_kz(a) | 65280), (xct_ko(a) & 255), true, true, rs, None)
    } else if (w <= 16) {
        xct_mk(xct_s(a), xct_kz(a), xct_ko(a), true, true, rs, None)
    } else if (w <= 32) {
        xct_with_nn(xct_mk(xct_s(a), xct_kz(a), xct_ko(a), None, true, rs, None))
    } else {
        a
    }
}

/// Width in bits of an AIR scalar type name (64 when unknown).
pub fn xct_ty_width(ty: Val) -> i64 {
    if (ty == "b1") {
        1
    } else if ((ty == "i8") || (ty == "u8")) {
        8
    } else if ((ty == "i16") || (ty == "u16")) {
        16
    } else if ((ty == "i32") || (ty == "u32") || (ty == "f32")) {
        32
    } else {
        64
    }
}

/// Decide a comparison: 1 = always true, 0 = always false, -1 = data dependent. same-p means both operands are the
/// same dynamic value. Fully known operands are small non-negative integers, so signed and unsigned orders agree.
pub fn xct_cmp_decide(op: String, a: Val, b: Val, same_p: bool) -> i64 {
    let eqk = (if al_truthy(&(same_p)) { 1 } else { (if (al_truthy(&(xct_known_p(a))) && al_truthy(&(xct_known_p(b)))) { (if (xct_ko(a) == xct_ko(b)) { 1 } else { 0 }) } else { (if (!(((xct_kz(a) & xct_ko(b)) | (xct_ko(a) & xct_kz(b))) == 0)) { 0 } else { -1 }) }) });
    let lt = (if al_truthy(&(same_p)) { 0 } else { (if (al_truthy(&(xct_known_p(a))) && al_truthy(&(xct_known_p(b)))) { (if (xct_ko(a) < xct_ko(b)) { 1 } else { 0 }) } else { -1 }) });
    if (op == "eq") {
        eqk
    } else if (op == "ne") {
        if (eqk < 0) {
            -1
        } else {
            al_wrap((1 - eqk))
        }
    } else if (lt < 0) {
        -1
    } else if ((op == "lt") || (op == "ult")) {
        lt
    } else if ((op == "ge") || (op == "uge")) {
        al_wrap((1 - lt))
    } else if ((op == "le") || (op == "ule")) {
        if ((lt == 1) || (eqk == 1)) {
            1
        } else {
            0
        }
    } else if ((op == "gt") || (op == "ugt")) {
        if ((lt == 1) || (eqk == 1)) {
            0
        } else {
            1
        }
    } else {
        -1
    }
}

/// Boolean (b1) result of a comparison with decision d over operands a and b.
pub fn xct_bool_av(d: i64, a: Val, b: Val) -> Val {
    if (d == 1) {
        xct_const(1)
    } else if (d == 0) {
        xct_const(0)
    } else {
        xct_mk(al_or(xct_s(a), || xct_s(b)), 65534, 0, true, true, None, None)
    }
}

/// Decide a b1 branch condition: 1 / 0 when the low bit is known, -1 otherwise.
pub fn xct_b1_decide(c: Val) -> i64 {
    if ((xct_ko(c) & 1) == 1) {
        1
    } else if ((xct_kz(c) & 1) == 1) {
        0
    } else {
        -1
    }
}

/// Record a violation when the context is in its checking pass (deduplicated, insertion ordered).
pub fn xct_viol(c: XaiCfgMap, msg: String) -> XaiCfgMap {
    if (!al_truthy(&(c.get("check")))) {
        c
    } else if c.get("vseen").contains_key(msg) {
        c
    } else {
        map_put(map_put(c, "vseen", map_put(c.get("vseen"), msg, true)), "viol", cons(msg, c.get("viol")))
    }
}

/// Region record for id: unattributed and unknown regions are fully secret; immutable constants default public,
/// and absent mutable globals ("g:*") default public only while no unattributed secret store ("unkst") occurred.
/// The thread control block ("tcb") always reads as fully secret: its record joins only stores through TCB pointers,
/// while secrets stored at exact offsets live in the "gs" map, and a read through a TCB pointer at an offset a runtime
/// helper picks may leave the 128 KiB block (exact TCB loads read "gs" instead, xcb-tc-load-w).
pub fn xct_rg_get(c: XaiCfgMap, id: String) -> Val {
    let r = c.get("store").get(id);
    if (id == "tcb") {
        vec![true, true, None, "obj"]
    } else if (!r.is_none()) {
        r
    } else if (id == "const") {
        vec![None, None, true, "obj"]
    } else if (id == "cstr") {
        vec![None, None, true, "str"]
    } else if (al_truthy(&(xav_str_starts_with_p(id, "g:"))) &&
        (al_truthy(&(xct_const_cell_p((&id[2..id.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)))) ||
            (!al_truthy(&(c.get("unkst")))))) {
        vec![None, None, true, "obj"]
    } else {
        vec![true, true, None, "obj"]
    }
}

/// Weakly join a region record into the store, flagging a store change.
pub fn xct_rg_put(c: XaiCfgMap, id: String, ms: Val, cs: Val, cfx: Val, kind: String) -> XaiCfgMap {
    if (id == "unk") {
        c
    } else {
        let old = c.get("store").get(id);
        let nr = if old.is_none() {
            vec![ms, cs, cfx, kind]
        } else {
            vec![
                (if al_truthy(&(ms)) { ms } else { al_at(old, 0) }),
                (if al_truthy(&(cs)) { cs } else { al_at(old, 1) }),
                (if al_truthy(&(cfx)) { al_at(old, 2) } else { None }),
                (if (kind == al_at(old, 3)) { kind } else { "obj" })
            ]
        };
        if ((!old.is_none()) && (old == nr)) {
            c
        } else {
            map_put(map_put(c, "store", map_put(c.get("store"), id, nr)), "sver", al_wrap((al_map_get_or(c, "sver", 0) + 1)))
        }
    }
}

/// True for region kinds whose header and length words are laid out separately from the content.
pub fn xct_meta_kind_p(kind: Val) -> bool {
    ((kind == "str") || ((kind == "i64vec") || (kind == "sbuf")))
}

/// End of the header/length words of a region kind (strbufs also keep their capacity in the header).
pub fn xct_meta_end(kind: String) -> i64 {
    if (kind == "sbuf") {
        24
    } else {
        16
    }
}

/// Classify an access at object-relative offset objrel (an exact offset, (lb) for an indexed access known to lie at
/// or above lb, or nil when unknown) into 0 meta, 1 content or 2 both.
pub fn xct_cls(kind: String, objrel: Val) -> i64 {
    if (!al_truthy(&(xct_meta_kind_p(kind)))) {
        2
    } else if objrel.is_none() {
        2
    } else if pairp(objrel) {
        if (head(objrel) >= xct_meta_end(kind)) {
            1
        } else {
            2
        }
    } else if (objrel < 0) {
        2
    } else if (objrel < xct_meta_end(kind)) {
        0
    } else {
        1
    }
}

/// Object-relative offset of [base + disp (+ idx*scale)] from the base's object position: exact, (lb) when adding
/// one proven non-negative index to an exact base position (never chaining onto a lower-bounded base), or nil.
pub fn xct_objrel(base: Val, disp: Val, idx_p: bool, idx_nn: bool) -> Val {
    let p = xct_po(base);
    if (p.is_none() || (!al_truthy(&(xct_fix_p(disp))))) {
        None
    } else if (al_truthy(&(idx_p)) && (!al_truthy(&(idx_nn)))) {
        None
    } else if al_truthy(&(idx_p)) {
        if numberp(p) {
            let s = xct_po_sum(p, disp);
            if s.is_none() {
                None
            } else {
                vec![s]
            }
        } else {
            None
        }
    } else {
        xct_po_add(p, disp)
    }
}

/// Widen an exact object-relative offset of a w-byte access that straddles a header/content boundary (16 for
/// strings and i64 vectors, 24 for strbufs) to the lower bound (lb), so it touches both header and content.
pub fn xct_orel_w(objrel: Val, w: i64) -> Val {
    if (!numberp(objrel)) {
        objrel
    } else if (objrel < 0) {
        None
    } else if (((objrel < 16) && (al_wrap((objrel + w)) > 16)) ||
        ((objrel < 24) && (al_wrap((objrel + w)) > 24))) {
        vec![objrel]
    } else {
        objrel
    }
}

/// True when an aligned 8-byte load at [base + objrel] reads a real header/length word of every region in base.
pub fn xct_meta_load_p(c: XaiCfgMap, base: Val, objrel: Val, w: i64) -> bool {
    if (w == 8) {
        if numberp(objrel) {
            if (objrel >= 0) {
                if ((objrel & 7) == 0) {
                    if (!xct_rs(base).is_none()) {
                        xav_list_all_p(
                            (|id: String| -> bool {
                                let k = al_at(xct_rg_get(c, id), 3);
                                (if al_truthy(&(xct_meta_kind_p(k))) { (objrel < xct_meta_end(k)) } else { None })
                            }),
                            map_keys(xct_rs(base))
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
}

/// Tag an untainted aligned metadata word load as non-negative, and as a fixnum length/capacity word when objrel >= 8.
pub fn xct_meta_av(v: Val, objrel: Val) -> Val {
    if al_truthy(&(xct_s(v))) {
        v
    } else {
        xct_with_nn((if (numberp(objrel) && (objrel >= 8)) { map_put(map_put(v, 4, true), 10, true) } else { v }))
    }
}

/// Region ids of a base value; a non-pointer base is unattributed.
pub fn xct_base_ids(base: Val) -> XaiStrList {
    if xct_rs(base).is_none() {
        vec!["unk"]
    } else {
        map_keys(xct_rs(base))
    }
}

/// Read through base: returns (values s fx). Unattributed regions read as secret. A region-wide read of an inline
/// bump object ("hp@...") also reads the shared "hp" region, which absorbs stores made through the heap pointer.
pub fn xct_rg_read_loop(c: XaiCfgMap, ids: XaiStrList, objrel: Val, s: Val, fx: Val) -> Val {
    if ids.is_none() {
        (s, fx)
    } else {
        let r = xct_rg_get(c, head(ids));
        let k = xct_cls(al_at(r, 3), objrel);
        let ids_2 = if al_truthy(&(xav_str_starts_with_p(head(ids), "hp@"))) {
            cons(head(ids), cons("hp", tail(ids)))
        } else {
            ids
        };
        if (k == 0) {
            xct_rg_read_loop(c, tail(ids_2), objrel, (if al_truthy(&(s)) { s } else { al_at(r, 0) }), fx)
        } else if (k == 1) {
            xct_rg_read_loop(c, tail(ids_2), objrel, (if al_truthy(&(s)) { s } else { al_at(r, 1) }), (if al_truthy(&(fx)) { al_at(r, 2) } else { None }))
        } else {
            xct_rg_read_loop(c, tail(ids_2), objrel, (if al_truthy(&(s)) { s } else { al_or(al_at(r, 0), || al_at(r, 1)) }), (if al_truthy(&(fx)) { al_at(r, 2) } else { None }))
        }
    }
}

/// Read the length word (object offset 8) through regions ids: (values s fx), exact from the field slots when every
/// region tracks it (an inline-allocated string or vector keeps its public length there), else the region-wide bits.
pub fn xct_rg_read_meta(c: XaiCfgMap, ids: XaiStrList) -> Val {
    xct_rg_read_word(c, ids, 8, 8)
}

/// Read the header word (object offset 0) through regions ids: (values s fx).
pub fn xct_rg_read_hdr(c: XaiCfgMap, ids: XaiStrList) -> Val {
    xct_rg_read_word(c, ids, 0, 8)
}

/// True when any metadata word (header at 0, length at 8, and for sbufs capacity at 16) of regions ids is secret.
pub fn xct_rg_meta_sec_p(c: XaiCfgMap, ids: XaiStrList, sbuf_p: bool) -> bool {
    let (hs, _hf) = xct_rg_read_hdr(c, ids);
    let (ms, _mf) = xct_rg_read_meta(c, ids);
    if (al_truthy(&(hs)) || al_truthy(&(ms))) {
        true
    } else if al_truthy(&(sbuf_p)) {
        let (cs, _cf) = xct_rg_read_word(c, ids, 16, 8);
        cs
    } else {
        None
    }
}

/// Taint and range flag of a w-byte read at objrel through regions ids: (values s fx), per region from its exact field
/// slot when it tracks one there, else from its region-wide bits.
pub fn xct_rg_read_word(c: XaiCfgMap, ids: XaiStrList, objrel: Val, w: i64) -> Val {
    let r = xav_list_fold(
        (|acc, id: String| {
            let fv = xct_fld_load(c, vec![id], objrel, w);
            let (s, fx) = if fv.is_none() {
            xct_rg_read_loop(c, vec![id], objrel, None, true)
        } else {
            (xct_s(fv), xct_fx(fv))
        };
            cons(al_or(head(acc), || s), (if al_truthy(&(tail(acc))) { fx } else { None }))
        }),
        cons(None, true),
        ids
    );
    (head(r), tail(r))
}

/// Join a stored value's taint into every region of ids (weak update), splitting metadata from content, and drop the
/// field-sensitive slots of each written region (the store is not an exact aligned word write).
pub fn xct_rg_write_loop(c: XaiCfgMap, ids: XaiStrList, objrel: Val, s: Val, fx: Val) -> XaiCfgMap {
    xct_rg_join_loop(xav_list_fold(
        (|acc: XaiCfgMap, id: String| -> XaiCfgMap {
            xct_fld_kill(acc, id)
        }),
        c,
        ids
    ), ids, objrel, s, fx)
}

/// True when a heap store at object-relative offset objrel is not provably at offset >= 8 (so it may overwrite [obj-8] or [obj+0]).
pub fn xct_hdr_touch_p(objrel: Val) -> bool {
    (!((numberp(objrel) && (objrel >= 8)) || (pairp(objrel) && (head(objrel) >= 8))))
}

/// Mark region id as having had a store that may touch bytes < 8 (refcount or header word), flagging a store change.
pub fn xct_mark_dhdr(c: XaiCfgMap, id: String) -> XaiCfgMap {
    let dm = c.get("dhdr");
    if ((!dm.is_none()) && dm.contains_key(id)) {
        c
    } else {
        map_put(map_put(c, "dhdr", map_put((if dm.is_none() { HashMap::new() } else { dm }), id, true)), "sver", al_wrap((al_map_get_or(c, "sver", 0) + 1)))
    }
}

/// Region-wide weak join of a store into every region of ids (field slots untouched). A store into an inline-bump
/// object ("hp@...") also joins into the shared "hp" region, so reads through the heap pointer itself stay sound;
/// a store through the heap pointer itself ("hp") may reach any bump object, so it kills and joins into every one.
pub fn xct_rg_join_loop(c: XaiCfgMap, ids: XaiStrList, objrel: Val, s: Val, fx: Val) -> XaiCfgMap {
    if ids.is_none() {
        c
    } else {
        let id = head(ids);
        let r = xct_rg_get(c, id);
        let k = xct_cls(al_at(r, 3), objrel);
        let c1 = (if al_truthy(&(xav_str_starts_with_p(id, "hp@"))) { xct_rg_put(c, "hp", s, s, fx, "obj") } else { (if (id == "hp") { xct_hp_join_all(c, s, fx) } else { c }) });
        let c2 = (if (id == "unk") { {
            let cu0 = xct_rg_write_all(c1, map_keys(c1.get("store")), s, fx);
            let cu = if al_truthy(&(cu0.get("unkdhdr"))) {
                cu0
            } else {
                map_put(map_put(cu0, "unkdhdr", true), "sver", al_wrap((al_map_get_or(cu0, "sver", 0) + 1)))
            };
            if (al_truthy(&(s)) && (!al_truthy(&(cu.get("unkst"))))) {
                map_put(map_put(cu, "unkst", true), "sver", al_wrap((al_map_get_or(cu, "sver", 0) + 1)))
            } else {
                cu
            }
        } } else { (if (k == 0) { xct_rg_put(c1, id, s, None, true, al_at(r, 3)) } else { (if (k == 1) { xct_rg_put(c1, id, None, s, fx, al_at(r, 3)) } else { xct_rg_put(c1, id, s, s, fx, al_at(r, 3)) }) }) });
        let c3 = if ((!(id == "unk")) && al_truthy(&(xct_hdr_touch_p(objrel)))) {
            xct_mark_dhdr(c2, id)
        } else {
            c2
        };
        xct_rg_join_loop(c3, tail(ids), objrel, s, fx)
    }
}

/// Join a store through the heap pointer into every inline bump object region, dropping their field slots.
pub fn xct_hp_join_all(c: XaiCfgMap, s: Val, fx: Val) -> XaiCfgMap {
    xav_list_fold(
        (|acc: XaiCfgMap, id: String| -> XaiCfgMap {
            if al_truthy(&(xav_str_starts_with_p(id, "hp@"))) {
                xct_rg_put(xct_fld_kill(acc, id), id, s, s, fx, "obj")
            } else {
                acc
            }
        }),
        c,
        map_keys(c.get("store"))
    )
}

/// A store through an unattributed pointer may alias every region: join into all of them and drop all field slots.
pub fn xct_rg_write_all(c: XaiCfgMap, ids: XaiStrList, s: Val, fx: Val) -> XaiCfgMap {
    if ids.is_none() {
        c
    } else {
        let r = xct_rg_get(c, head(ids));
        xct_rg_write_all(xct_rg_put(xct_fld_kill(c, head(ids)), head(ids), s, s, fx, al_at(r, 3)), tail(ids), s, fx)
    }
}

/// True for an exact, non-negative, 8-byte aligned word access (the only shape a field slot tracks).
pub fn xct_fld_word_p(objrel: Val, w: i64) -> bool {
    (numberp(objrel) && ((w == 8) && ((objrel >= 0) && ((objrel & 7) == 0))))
}

/// Start tracking the field slots of region id with initial slots m (no-op when already tracked or killed).
pub fn xct_fld_init(c: XaiCfgMap, id: String, m: XctAmap) -> XaiCfgMap {
    if c.get("fld").contains_key(id) {
        c
    } else {
        map_put(c, "fld", map_put(c.get("fld"), id, m))
    }
}

/// True when region id has live field slots.
pub fn xct_fld_live_p(c: XaiCfgMap, id: String) -> bool {
    let m = c.get("fld").get(id);
    ((!m.is_none()) && (!stringp(m)))
}

/// Stop tracking region id's slots (its loads fall back to the region-wide bits), flagging a store change.
pub fn xct_fld_kill(c: XaiCfgMap, id: String) -> XaiCfgMap {
    if al_truthy(&(xct_fld_live_p(c, id))) {
        map_put(map_put(c, "fld", map_put(c.get("fld"), id, "x")), "sver", al_wrap((al_map_get_or(c, "sver", 0) + 1)))
    } else {
        c
    }
}

/// Weakly join v into slot off of region id, flagging a store change. A stack pointer (whose frame offset is only
/// meaningful in the storing function) is not tracked: the region falls back to its region-wide bits.
pub fn xct_fld_put(c: XaiCfgMap, id: String, off: i64, v: Val) -> XaiCfgMap {
    if (!(al_truthy(&(xct_fld_live_p(c, id))))) {
        c
    } else if (!xct_so(v).is_none()) {
        xct_fld_kill(c, id)
    } else {
        let m = c.get("fld").get(id);
        let old = m.get(off);
        let nv = xct_join(old, v);
        if ((!old.is_none()) && al_truthy(&(xct_same_p(old, nv)))) {
            c
        } else {
            map_put(map_put(c, "fld", map_put(c.get("fld"), id, map_put(m, off, nv))), "sver", al_wrap((al_map_get_or(c, "sver", 0) + 1)))
        }
    }
}

/// Heap store of v (taint s, range flag fx) through regions ids: an exact aligned word store updates the field slots
/// of every tracked region and joins the region-wide bits; any other store (or one through an unattributed pointer)
/// drops the slots of every region it may reach.
pub fn xct_heap_store(c: XaiCfgMap, ids: XaiStrList, objrel: Val, w: i64, v: Val, s: Val, fx: Val) -> XaiCfgMap {
    if (al_truthy(&(xct_fld_word_p(objrel, w))) &&
        (!(al_truthy(&(xav_list_any_p(
            (|id: String| -> bool {
                (id == "unk")
            }),
            ids
        )))))) {
        xav_list_fold(
            (|acc: XaiCfgMap, id: String| -> XaiCfgMap {
                xct_fld_put(acc, id, objrel, v)
            }),
            xct_rg_join_loop(c, ids, objrel, s, fx),
            ids
        )
    } else {
        xct_rg_write_loop(c, ids, objrel, s, fx)
    }
}

/// Exact value of an aligned word load at objrel through regions ids: the join of their slots when every region is
/// tracked and holds that slot, else nil (the caller uses the region-wide bits).
pub fn xct_fld_load(c: XaiCfgMap, ids: XaiStrList, objrel: Val, w: i64) -> Val {
    if (al_truthy(&(xct_fld_word_p(objrel, w))) &&
        al_truthy(&(xav_list_all_p(
            (|id: String| -> bool {
                if al_truthy(&(xct_fld_live_p(c, id))) {
                    c.get("fld").get(id).contains_key(objrel)
                } else {
                    None
                }
            }),
            ids
        )))) {
        xav_list_fold(
            (|acc, id: String| {
                xct_join(acc, c.get("fld").get(id).get(objrel))
            }),
            None,
            ids
        )
    } else {
        None
    }
}

/// True when a store of v to the exact thread-context byte offset off is a GC-scanned value slot write that carries
/// no secret type information: off is one of the four x86-64 multi-value roots gs:[232..264) or an aligned word of the
/// extra-argument area [512..8704), and v is statically a tagged fixnum word (low 3 bits known zero; the region set of
/// a raw address it may carry travels with it through the "gs" map).
/// The root scanner's type dispatch on such a word is public, as for a secret fixnum in a GC frame slot or an
/// xct-need-fixnum heap store; every other secret TC store stays a sink, and the slot keeps v's taint for reloads.
pub fn xct_tc_fix_slot_p(off: i64, v: Val) -> bool {
    (if al_truthy(&(xct_tc_val_slot_p(off))) { xct_fixnum_p(v) } else { None })
}

/// True for the exact GC-scanned value-slot words of xct-tc-fix-slot-p (multi-value roots and extra arguments).
pub fn xct_tc_val_slot_p(off: i64) -> bool {
    (((off & 7) == 0) && (((off >= 232) && (off < 264)) || ((off >= 512) && (off < 8704))))
}

/// True when the w bytes at thread-context offset off lie inside the 128 KiB block (docs/ACR.md): the memory around it
/// belongs to other mappings (another thread's block in the ACR pool), which no compiled code reaches through it.
pub fn xct_tc_in_block_p(off: i64, w: i64) -> bool {
    ((off >= 0) && (al_wrap((off + w)) <= 131072))
}

/// Initial content of thread-context word off, which the runtime owns: public (it predates the analyzed code, whose
/// secret TCB stores are sinks or set "unkst", which xca-tc-region-join adds), but possibly a pointer: a GC heap
/// address or a stale value in the plain-data words (xav-tc-clean-p, mv-roots and the extra-argument area included),
/// and in every other word also a frame or TCB address (the catch chain, the stack limits, the arena and FFI frames).
/// A pointer derived from it is unattributed, so it reads and writes nothing as another region's data, and outside
/// the plain-data words it may also reach the TCB (xca-tc-p).
pub fn xct_tc_init_av(off: i64) -> Val {
    xct_mk(None, 0, 0, None, None, if al_truthy(&(xav_tc_clean_p(off, 8))) {
        xct_unk_rs()
    } else {
        map_put(xct_unk_rs(), "tcb", true)
    }, None)
}

/// Abstract load of thread-context word off from the "gs" map: (values c av). The map joins every analyzed store,
/// wherever it ran, and the word may still hold its initial content (xct-tc-init-av) where none reached it first, so
/// the result joins that content too. A value slot no analyzed code has written (and the entry function did not
/// receive) reads as a public tagged fixnum so a caller's later store does not join stale unknown bits into it while
/// the rounds converge, and records a violation: in the final round the map holds every store of the converged
/// analysis, so such a read is a genuinely unwritten slot (fail closed).
pub fn xct_tc_load(c: XaiCfgMap, off: i64, where_: String) -> Val {
    let v = c.get("gs").get(off);
    if (!v.is_none()) {
        (c, xct_join(v, xct_tc_init_av(off)))
    } else if al_truthy(&(xct_tc_val_slot_p(off))) {
        (xct_viol(c, concat(where_, ": read of thread-context value slot ", off.to_string(), " that no analyzed code writes (fail closed)")), xct_mk(None, 7, 0, None, true, None, None))
    } else {
        (c, xct_tc_init_av(off))
    }
}

/// Taint and region-set union of the "gs" slots in slots: (values c s rs). Each slot reads through xct-tc-load (an
/// unwritten value slot fails closed) and contributes its region set as its bytes carry it (xct-mem-rs).
pub fn xct_tc_load_span_loop(c: XaiCfgMap, slots: Vec<Val>, where_: String, s: Val, rs: Val) -> Val {
    if slots.is_none() {
        (c, s, rs)
    } else {
        let (c1, v) = xct_tc_load(c, head(slots), where_);
        xct_tc_load_span_loop(c1, tail(slots), where_, (if al_truthy(&(s)) { s } else { (!xct_s(v).is_none()) }), xct_rs_union(rs, xct_mem_rs(v)))
    }
}

/// Width- and alignment-aware TCB load over every 8-byte aligned slot overlapping [off, off + w): (values c av). It
/// joins the taint of every overlapped slot and strips exact bit-level facts (overlapping writes to adjacent aligned
/// slots cannot be laundered, and no flow-insensitive "gs" word is ever read verbatim), but keeps their region sets
/// (xct-span-rs): a 16-byte or unaligned reload of a public pointer to secret data still reaches it.
pub fn xct_tc_load_span(c: XaiCfgMap, off: i64, w: i64, where_: String) -> Val {
    let (c1, s, rs) = xct_tc_load_span_loop(c, xcb_span(off, w), where_, None, None);
    (c1, xct_mk(s, 0, 0, None, (w <= 4), xct_span_rs(rs, off), None))
}

/// True for a rip-relative / literal-pool value cell of an immutable constant: a quoted literal (xq_*), an
/// interned symbol (xsym_*), a BigInt literal (xbig_*) or the runtime's frozen empty-string root (rt_val_empty_str).
/// The value it holds points into constant data, which no code writes (the Level B counterpart of a Level A h.const).
pub fn xct_const_cell_p(lbl: Val) -> bool {
    if stringp(lbl) {
        al_or(
            xav_str_starts_with_p(lbl, "xq_"),
            || al_or(
                xav_str_starts_with_p(lbl, "xsym_"),
                || al_or(xav_str_starts_with_p(lbl, "xbig_"), || (lbl == "rt_val_empty_str"))
            )
        )
    } else {
        None
    }
}

/// Abstract value loaded from the value cell lbl: the cell's own taint, and for an immutable constant cell a
/// pointer into the public "const" region, a tagged string of length 0 for the empty-string root (any other cell
/// may hold a pointer anywhere: unattributed).
pub fn xct_cell_load_av(c: XaiCfgMap, lbl: Val) -> Val {
    let (s, fx) = xct_rg_read_loop(c, vec![concat("g:", lbl.to_string())], None, None, true);
    if (s.is_none() && al_truthy(&(xct_const_cell_p(lbl)))) {
        if (lbl == "rt_val_empty_str") {
            xct_with_ln(xct_ptr_av("cstr", "str"), map_put(HashMap::new(), 0, true))
        } else {
            xct_ptr_av("const", "obj")
        }
    } else {
        xct_mk(s, 0, 0, None, fx, xct_unk_rs(), None)
    }
}

/// True when the value or anything it may point to is secret (fail closed for unattributed pointers).
pub fn xct_reach_secret_p(c: XaiCfgMap, v: Val) -> bool {
    if v.is_none() {
        None
    } else if al_truthy(&(xct_s(v))) {
        true
    } else if xct_rs(v).is_none() {
        None
    } else {
        xav_list_any_p(
            (|id: String| -> bool {
                let r = xct_rg_get(c, id);
                ((!((al_at(r, 0)).is_none())) || (!((al_at(r, 1)).is_none())))
            }),
            map_keys(xct_rs(v))
        )
    }
}

/// Abstract tag value for a pointer to a region kind (string tag 2, i64-vec tag 5), unknown otherwise.
pub fn xct_kind_tag(kind: String) -> i64 {
    if (kind == "str") {
        2
    } else if ((kind == "i64vec") || (kind == "sbuf")) {
        5
    } else {
        -1
    }
}

/// Public pointer to region id with the tag implied by kind.
pub fn xct_ptr_av(id: String, kind: String) -> Val {
    let tg = xct_kind_tag(kind);
    if (tg < 0) {
        xct_with_po(xct_mk(None, 0, 0, None, None, map_put(HashMap::new(), id, true), None), (if (kind == "obj") { None } else { 0 }))
    } else {
        xct_with_po(xct_mk(None, (tg ^ 7), tg, None, None, map_put(HashMap::new(), id, true), None), tg)
    }
}

/// The pinned heap pointer (x86-64 r12, AArch64 x27): a public pointer into the "hp" region, which holds every object
/// allocated inline by bumping it (its content taint is the join of all their stores; object positions are unknown).
/// Object position 0 marks it fresh: no live copy of its current value exists (see xct-hp-fresh-p).
pub fn xct_hp_av() -> Val {
    xct_ptr_av("hp", "obj")
}

/// The pinned heap pointer at a function entry: fresh (no copy of its value is live yet).
pub fn xct_hp_entry_av() -> Val {
    xct_with_po(xct_hp_av(), 0)
}

/// Register the "hp" region as initially public (an unknown region would read as fully secret).
pub fn xct_hp_init(c: XaiCfgMap) -> XaiCfgMap {
    xct_rg_put(c, "hp", None, None, true, "obj")
}

/// True when v is exactly the public pinned heap pointer (region set {"hp"}).
pub fn xct_hp_reg_p(v: Val) -> bool {
    (
        (!al_truthy(&(xct_s(v)))) &&
        ((!xct_rs(v).is_none()) && (xct_rs(v).contains_key("hp") && (map_keys(xct_rs(v)).len() == 1)))
    )
}

/// True when v is the fresh pinned heap pointer: a copy of it starts a new object that no other pointer reaches.
pub fn xct_hp_fresh_p(v: Val) -> bool {
    (if al_truthy(&(xct_hp_reg_p(v))) { (xct_po(v) == 0) } else { None })
}

/// Copy of the pinned heap pointer at instruction idx (the start of an inline bump allocation): (values c av), a public
/// pointer at object position 0 into the fresh field-tracked region "hp@<fn>@<idx>", whose stores also join into
/// "hp". The object is reached only through this copy until it is tagged, as compiled bump sequences guarantee; callers
/// take it only from a fresh heap pointer (xcb-hp-copy), so two copies of one value never become two objects.
pub fn xct_hp_copy(c: XaiCfgMap, idx: i64) -> Val {
    let site = concat("hp@", c.get("fn"), "@", idx.to_string());
    (xct_fld_init(xct_rg_put(c, site, None, None, true, "obj"), site, HashMap::new()), xct_with_po(xct_mk(None, 0, 0, None, None, map_put(HashMap::new(), site, true), None), 0))
}

/// Public tagged fixnum result with taint s (low 3 bits known zero).
pub fn xct_fixnum_av(s: Val) -> Val {
    xct_mk(s, 7, 0, None, None, None, None)
}

/// Explicit M4b x86-64 JIT compatibility trap aliases (`rt_err_i64_r0..15` -> `rt_err_not_num`,
/// `src/xa_comp_mod_m4b.aln:671-678`), audited by exact name with zero prefix wildcards.
// local
fn xct_rt_err_r_alias_p(name: String) -> bool {
    if (name.len() >= 13) {
        if (name.len() <= 14) {
            if al_truthy(&(string_eq_at(name, 0, "rt_err_i64_r"))) {
                (
                    (name == "rt_err_i64_r0") ||
                    (
                        (name == "rt_err_i64_r1") ||
                        (
                            (name == "rt_err_i64_r2") ||
                            (
                                (name == "rt_err_i64_r3") ||
                                (
                                    (name == "rt_err_i64_r4") ||
                                    (
                                        (name == "rt_err_i64_r5") ||
                                        (
                                            (name == "rt_err_i64_r6") ||
                                            (
                                                (name == "rt_err_i64_r7") ||
                                                (
                                                    (name == "rt_err_i64_r8") ||
                                                    (
                                                        (name == "rt_err_i64_r9") ||
                                                        (
                                                            (name == "rt_err_i64_r10") ||
                                                            (
                                                                (name == "rt_err_i64_r11") ||
                                                                (
                                                                    (name == "rt_err_i64_r12") ||
                                                                    ((name == "rt_err_i64_r13") || ((name == "rt_err_i64_r14") || (name == "rt_err_i64_r15")))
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
        }
    } else {
        None
    }
}

/// Explicit audited `rt_err_*` noreturn trap definitions across core/Wave-1 runtimes (`src/xa_air_rt_{core,w1_data,w1_num_big,w1_sys_gc}.aln`)
/// and M4b `rt_err_i64_r0..15` aliases; explicitly excludes returning helper `rt_err_i64_msg` and rejects unknown names.
// local
fn xct_rt_err_abort_p(name: String) -> bool {
    if (name.len() >= 9) {
        if al_truthy(&(string_eq_at(name, 0, "rt_err_"))) {
            if (name == "rt_err_pair") {
                true
            } else {
                if (name == "rt_err_pair_val") {
                    true
                } else {
                    if (name == "rt_err_not_num") {
                        true
                    } else {
                        if (name == "rt_err_not_num_val") {
                            true
                        } else {
                            if (name == "rt_err_not_str") {
                                true
                            } else {
                                if (name == "rt_err_not_str_val") {
                                    true
                                } else {
                                    if (name == "rt_err_not_vec") {
                                        true
                                    } else {
                                        if (name == "rt_err_str_big") {
                                            true
                                        } else {
                                            if (name == "rt_err_str_big_val") {
                                                true
                                            } else {
                                                if (name == "rt_err_arity") {
                                                    true
                                                } else {
                                                    if (name == "rt_err_arity_clo") {
                                                        true
                                                    } else {
                                                        if (name == "rt_err_notfn") {
                                                            true
                                                        } else {
                                                            if (name == "rt_err_user") {
                                                                true
                                                            } else {
                                                                if (name == "rt_err_type") {
                                                                    true
                                                                } else {
                                                                    if (name == "rt_err_type_val") {
                                                                        true
                                                                    } else {
                                                                        if (name == "rt_err_i64raw_ovf") {
                                                                            true
                                                                        } else {
                                                                            if (name == "rt_err_i64_val") {
                                                                                true
                                                                            } else {
                                                                                if (name == "rt_err_catch_depth") {
                                                                                    true
                                                                                } else {
                                                                                    if (name == "rt_err_expects") {
                                                                                        true
                                                                                    } else {
                                                                                        if (name == "rt_err_len_type") {
                                                                                            true
                                                                                        } else {
                                                                                            if (name == "rt_err_not_map") {
                                                                                                true
                                                                                            } else {
                                                                                                if (name == "rt_err_not_slice") {
                                                                                                    true
                                                                                                } else {
                                                                                                    if (name == "rt_err_depth") {
                                                                                                        true
                                                                                                    } else {
                                                                                                        if (name == "rt_err_i32_rng") {
                                                                                                            true
                                                                                                        } else {
                                                                                                            if (name == "rt_err_u8_rng") {
                                                                                                                true
                                                                                                            } else {
                                                                                                                if (name == "rt_err_vsz") {
                                                                                                                    true
                                                                                                                } else {
                                                                                                                    if (name == "rt_err_not_f64") {
                                                                                                                        true
                                                                                                                    } else {
                                                                                                                        if (name == "rt_err_not_i64v") {
                                                                                                                            true
                                                                                                                        } else {
                                                                                                                            if (name == "rt_err_not_f64v") {
                                                                                                                                true
                                                                                                                            } else {
                                                                                                                                if (name == "rt_err_not_f32v") {
                                                                                                                                    true
                                                                                                                                } else {
                                                                                                                                    if (name == "rt_err_not_i32v") {
                                                                                                                                        true
                                                                                                                                    } else {
                                                                                                                                        if (name == "rt_err_not_u8v") {
                                                                                                                                            true
                                                                                                                                        } else {
                                                                                                                                            if (name == "rt_err_f32add_len") {
                                                                                                                                                true
                                                                                                                                            } else {
                                                                                                                                                if (name == "rt_err_i32add_len") {
                                                                                                                                                    true
                                                                                                                                                } else {
                                                                                                                                                    if (name == "rt_err_nul") {
                                                                                                                                                        true
                                                                                                                                                    } else {
                                                                                                                                                        if (name == "rt_err_io") {
                                                                                                                                                            true
                                                                                                                                                        } else {
                                                                                                                                                            if (name == "rt_err_f64_int") {
                                                                                                                                                                true
                                                                                                                                                            } else {
                                                                                                                                                                (if (name == "rt_err_arena_depth") { true } else { xct_rt_err_r_alias_p(name) })
                                                                                                                                                            }
                                                                                                                                                        }
                                                                                                                                                    }
                                                                                                                                                }
                                                                                                                                            }
                                                                                                                                        }
                                                                                                                                    }
                                                                                                                                }
                                                                                                                            }
                                                                                                                        }
                                                                                                                    }
                                                                                                                }
                                                                                                            }
                                                                                                        }
                                                                                                    }
                                                                                                }
                                                                                            }
                                                                                        }
                                                                                    }
                                                                                }
                                                                            }
                                                                        }
                                                                    }
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Explicit audited noreturn runtime abort traps and aliases across supported runtimes (zero prefix wildcards;
/// excludes returning helpers such as `rt_err_i64_msg` and fails closed on unknown or non-trap names).
pub fn xct_rt_abort_p(name: String) -> bool {
    if (name.len() >= 9) {
        if al_truthy(&(string_eq_at(name, 0, "rt_"))) {
            if (name == "rt_prim_oob") {
                true
            } else {
                if (name == "rt_prim_oob_val") {
                    true
                } else {
                    if (name == "rt_div_zero") {
                        true
                    } else {
                        if (name == "rt_b_error") {
                            true
                        } else {
                            if (name == "rt_sb_stack_err") {
                                true
                            } else {
                                if (name == "rt_sb_cap_err") {
                                    true
                                } else {
                                    if (name == "rt_sandbox_fuel_err") {
                                        true
                                    } else {
                                        if (name == "rt_sandbox_stack_err") {
                                            true
                                        } else {
                                            if (name == "rt_sandbox_mem_err") {
                                                true
                                            } else {
                                                if (name == "rt_gc_oom") {
                                                    true
                                                } else {
                                                    if (name == "rt_fatal_str") {
                                                        true
                                                    } else {
                                                        if (name == "rt_fatal_str_plain") {
                                                            true
                                                        } else {
                                                            if (name == "rt_bad_ret") {
                                                                true
                                                            } else {
                                                                (if (name == "rt_bytes_notstr") { true } else { xct_rt_err_abort_p(name) })
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Summary class of a runtime helper, or nil when it has no audited constant-time summary.
pub fn xct_rt_kind(name: String) -> Val {
    if ((name == "rt_b_len") ||
        (name == "rt_b_length") ||
        (name == "rt_b_string_length") ||
        (name == "rt_b_vec_len") ||
        (name == "rt_b_i64_vec_len")) {
        "len"
    } else if ((name == "rt_b_at") || (name == "rt_b_i64_vec_ref")) {
        "at"
    } else if ((name == "rt_b_bytes_u32_at") ||
        (name == "rt_b_bytes_u16_at") ||
        (name == "rt_b_bytes_u56_at") ||
        (name == "rt_b_bytes_u16be_at") ||
        (name == "rt_b_bytes_u32be_at") ||
        (name == "rt_b_char_code_at")) {
        "bytes"
    } else if ((name == "rt_b_put") || (name == "rt_fbip_i64_vec_set") || (name == "rt_b_i64_vec_set")) {
        "vset"
    } else if (name == "rt_b_i64_vec_make") {
        "vmake"
    } else if (name == "rt_b_i64_vec_from_list") {
        "vlist"
    } else if ((name == "rt_b_i64_vec_ntt") || (name == "rt_fbip_i64_vec_ntt")) {
        "vntt"
    } else if ((name == "rt_b_i64_vec_pqmul") || (name == "rt_fbip_i64_vec_pqmul")) {
        "vpqmul"
    } else if ((name == "rt_b_i64_vec_ecc") || (name == "rt_fbip_i64_vec_ecc")) {
        "vecc"
    } else if ((name == "rt_b_bytes_keccak_f1600") ||
        (name == "rt_b_bytes_keccak_absorb") ||
        (name == "rt_b_bytes_keccak_sponge") ||
        (name == "rt_b_bytes_sha512") ||
        (name == "rt_b_bytes_sha384") ||
        (name == "rt_b_bytes_sha1") ||
        (name == "rt_b_bytes_hmac_sha256_init") ||
        (name == "rt_b_sha256") ||
        (name == "rt_b_bytes_sha256_midstate") ||
        (name == "rt_b_bytes_keccak_f1600_4x") ||
        (name == "rt_b_bytes_keccak_xof4x")) {
        "keccak"
    } else if ((name == "rt_b_hmac_sha256") ||
        (name == "rt_b_bytes_hmac_sha1") ||
        (name == "rt_b_bytes_hmac_sha256_mac")) {
        "hmac"
    } else if (name == "rt_b_bytes_sha256_from_midstate") {
        "sha256-mid"
    } else if ((name == "rt_b_bytes_blake2b") || (name == "rt_b_bytes_blake2b_param")) {
        "blake2b"
    } else if ((name == "rt_b_bytes_aes128_ecb_block") ||
        (name == "rt_b_bytes_aes256_ecb_block") ||
        (name == "rt_b_bytes_aes128_ecb_decrypt_block") ||
        (name == "rt_b_bytes_aes256_ecb_decrypt_block")) {
        "aead-ecb"
    } else if (name == "rt_b_bytes_aes128_cbc_mac") {
        "aead-cbcmac"
    } else if (name == "rt_b_bytes_aes128_ctr32be") {
        "aead-ctr"
    } else if ((name == "rt_b_bytes_aes128_gcm_seal") ||
        (name == "rt_b_bytes_aes256_gcm_seal") ||
        (name == "rt_b_bytes_aes128_gcm_seal_iv") ||
        (name == "rt_b_bytes_aes256_gcm_seal_iv") ||
        (name == "rt_b_bytes_chacha20_poly1305_seal") ||
        (name == "rt_b_bytes_aes256_gcm_siv_seal")) {
        "aead-seal"
    } else if ((name == "rt_b_bytes_aes128_gcm_open") ||
        (name == "rt_b_bytes_aes256_gcm_open") ||
        (name == "rt_b_bytes_aes128_gcm_open_iv") ||
        (name == "rt_b_bytes_aes256_gcm_open_iv") ||
        (name == "rt_b_bytes_chacha20_poly1305_open") ||
        (name == "rt_b_bytes_aes256_gcm_siv_open")) {
        "aead-open"
    } else if ((name == "rt_b_secret_slot_aead_seal_into") || (name == "rt_fbip_secret_slot_aead_seal_into")) {
        "sslot-seal-into"
    } else if ((name == "rt_b_secret_slot_aead_open_into") || (name == "rt_fbip_secret_slot_aead_open_into")) {
        "sslot-open-into"
    } else if ((name == "rt_b_secret_slot_quic_1rtt_seal_into") ||
        (name == "rt_fbip_secret_slot_quic_1rtt_seal_into")) {
        "sslot-quic-seal"
    } else if ((name == "rt_b_secret_slot_quic_1rtt_open_into") ||
        (name == "rt_fbip_secret_slot_quic_1rtt_open_into")) {
        "sslot-quic-open"
    } else if (name == "rt_b_secret_slot_tls13_seal") {
        "sslot-tls13-seal"
    } else if (name == "rt_b_secret_slot_tls13_open") {
        "sslot-tls13-open"
    } else if ((name == "rt_b_i32_vec_argon2_fill_block") || (name == "rt_fbip_i32_vec_argon2_fill_block")) {
        "argon2-fill"
    } else if (name == "rt_b_bytes_modexp_ct") {
        "modexp"
    } else if (name == "rt_b_strbuf_new") {
        "sbnew"
    } else if (name == "rt_alloc") {
        "alloc"
    } else if ((name == "rt_fbip_strbuf_push_u56") ||
        (name == "rt_fbip_strbuf_push_u32") ||
        (name == "rt_fbip_strbuf_push_u16") ||
        (name == "rt_fbip_strbuf_push_byte")) {
        "sbpush"
    } else if ((name == "rt_b_strbuf_push_str") || (name == "rt_fbip_strbuf_push_str")) {
        "sbpush-str"
    } else if ((name == "rt_b_strbuf_push_slice") || (name == "rt_fbip_strbuf_push_slice")) {
        "sbpush-slice"
    } else if ((name == "rt_b_strbuf_to_str") || (name == "rt_fbip_strbuf_to_str")) {
        "sbstr"
    } else if ((name == "rt_str_append2") || (name == "rt_b_substring")) {
        "strcopy"
    } else if (name == "rt_b_bytes_patch_u32") {
        "patch32"
    } else if ((name == "rt_w1d_vec_writable") ||
        (name == "rt_w1d_strbuf_writable") ||
        (name == "rt_w1d_in_nursery") ||
        (name == "rt_w1d_hash_seed")) {
        "meta0"
    } else if (name == "rt_b_fxmulhi") {
        "mulhi"
    } else if (name == "rt_val_to_raw_i64") {
        "unbox"
    } else if (name == "rt_i64_to_val") {
        "box"
    } else if (name == "rt_aead_hw_probe") {
        "hw-probe"
    } else if ((name == "rt_aead_aes128_gcm_hw") || (name == "rt_aead_aes256_gcm_hw")) {
        "zc-gcm-hw"
    } else if ((name == "rt_aead_chacha20_avx2") || (name == "rt_aead_chacha20_avx512")) {
        "zc-cc-hw"
    } else if (name == "rt_sha256_blocks_shani") {
        "zc-shani"
    } else if ((name == "rt_ffi_zc_sha256") || (name == "rt_ffi_zc_hmac_sha256")) {
        "zc-ffi-hash"
    } else if ((name == "rt_ffi_zc_aes128_gcm_seal") ||
        (name == "rt_ffi_zc_aes128_gcm_open") ||
        (name == "rt_ffi_zc_aes256_gcm_seal") ||
        (name == "rt_ffi_zc_aes256_gcm_open") ||
        (name == "rt_ffi_zc_chacha20_poly1305_seal") ||
        (name == "rt_ffi_zc_chacha20_poly1305_open")) {
        "zc-ffi-aead"
    } else if al_truthy(&(xct_rt_abort_p(name))) {
        "abort"
    } else {
        None
    }
}

/// Argument n of a helper call (public when absent).
pub fn xct_arg(args: Vec<Val>, n: i64) -> Val {
    let v = nth(n, args);
    if v.is_none() {
        xct_pub()
    } else {
        v
    }
}

/// Require a public argument for a helper, recording a violation otherwise.
pub fn xct_need_pub(c: XaiCfgMap, v: Val, what: String, where_: String) -> XaiCfgMap {
    if al_truthy(&(xct_s(v))) {
        xct_viol(c, concat(where_, ": secret ", what))
    } else {
        c
    }
}

/// Require that a value stored by a helper has a public type tag (a secret non-fixnum would be boxed or dispatched).
pub fn xct_need_fixnum(c: XaiCfgMap, v: Val, name: String, where_: String) -> XaiCfgMap {
    if (al_truthy(&(xct_s(v))) && (!al_truthy(&(xct_fixnum_p(v))))) {
        xct_viol(c, concat(where_, ": secret value of unproven type passed to ", name, " (secret-dependent dispatch or boxing)"))
    } else {
        c
    }
}

/// True when every region v may point into has a proven O(1) raw-buffer layout (str, i64vec or sbuf).
pub fn xct_base_meta_p(c: XaiCfgMap, v: Val) -> bool {
    if (!xct_rs(v).is_none()) {
        xav_list_all_p(
            (|id: String| -> bool {
                xct_meta_kind_p(al_at(xct_rg_get(c, id), 3))
            }),
            map_keys(xct_rs(v))
        )
    } else {
        None
    }
}

/// True when every region v may point into is proven to be an i64-vec.
pub fn xct_base_i64vec_p(c: XaiCfgMap, v: Val) -> bool {
    if (!xct_rs(v).is_none()) {
        xav_list_all_p(
            (|id: String| -> bool {
                (al_at(xct_rg_get(c, id), 3) == "i64vec")
            }),
            map_keys(xct_rs(v))
        )
    } else {
        None
    }
}

/// Apply the CT summary of a reading helper class (len, at, bytes) to args. The O(1) len/at summaries apply only
/// when every base region is proven str, i64vec or sbuf; otherwise polymorphic helpers may walk a list or dispatch
/// on object headers, so any reachable secret fails closed. Runtime readers branch on header/length words (and
/// compute negative-index addresses from length), so bytes/at require public header and length metadata, and len
/// helpers that dispatch on the header word require a public header word.
pub fn xct_rt_read(c: XaiCfgMap, kind: String, name: String, args: Vec<Val>, where_: String) -> Val {
    let v = xct_arg(args, 0);
    let i = xct_arg(args, 1);
    let c1 = xct_need_pub(c, v, concat("object pointer passed to ", name), where_);
    let c2 = if (kind == "len") {
        c1
    } else {
        xct_need_pub(c1, i, concat("index passed to ", name), where_)
    };
    let ids = xct_base_ids(v);
    if (((kind == "len") || (kind == "at")) && (!(al_truthy(&(xct_base_meta_p(c2, v)))))) {
        if al_truthy(&(xct_reach_secret_p(c2, v))) {
            (xct_viol(c2, concat(where_, ": ", name, " on unproven container kind reaching secret data (may walk a list or dispatch on secret header, fail closed)")), xct_top())
        } else {
            (c2, if (kind == "len") {
                xct_with_nn(xct_mk(None, 7, 0, None, None, None, None))
            } else {
                xct_mk(None, 0, 0, None, None, xct_unk_rs(), None)
            })
        }
    } else {
        let (s, fx) = if (kind == "len") {
    xct_rg_read_meta(c2, ids)
} else {
    xct_rg_read_loop(c2, ids, None, None, true)
};
        if (kind == "len") {
            let hdr_disp = (
                (!(name == "rt_b_string_length")) &&
                (!(((name == "rt_b_len") || (name == "rt_b_length")) && (xct_low3(v) == 2)))
            );
            let (hs, _hf) = (if al_truthy(&(hdr_disp)) { xct_rg_read_hdr(c2, ids) } else { (None, true) });
            let c3 = if al_truthy(&(hs)) {
                xct_viol(c2, concat(where_, ": secret container header passed to ", name, " (header-dependent dispatch)"))
            } else {
                c2
            };
            (c3, xct_with_nn(xct_mk(s, 7, 0, None, None, None, None)))
        } else if (kind == "bytes") {
            let c3 = if al_truthy(&(xct_rg_meta_sec_p(c2, ids, None))) {
                xct_viol(c2, concat(where_, ": secret container length or metadata passed to ", name, " (length-dependent bounds check or negative-index address)"))
            } else {
                c2
            };
            (c3, xct_fixnum_av(s))
        } else {
            let c3 = if al_truthy(&(xct_rg_meta_sec_p(c2, ids, None))) {
                xct_viol(c2, concat(where_, ": secret container length or metadata passed to ", name, " (header dispatch, length-dependent bounds check or negative-index address)"))
            } else {
                c2
            };
            if (al_truthy(&(s)) && (!al_truthy(&(fx)))) {
                (xct_viol(c3, concat(where_, ": ", name, " on secret content of unproven fixnum range (secret-dependent boxing)")), xct_top())
            } else {
                (c3, if al_truthy(&(fx)) {
                    xct_fixnum_av(s)
                } else {
                    xct_mk(s, 0, 0, None, None, xct_unk_rs(), None)
                })
            }
        }
    }
}

/// Only the fixnum fast path of `rt_val_to_raw_i64` is modeled (an arithmetic shift by 3 keeping taint and provenance);
/// an unproven tag may take the BigInt path, which reads through the pointer and is not modeled: fail closed.
pub fn xct_rt_unbox(c: XaiCfgMap, v: Val, name: String, where_: String) -> Val {
    (if al_truthy(&(xct_fixnum_p(v))) {
        c
    } else {
        xct_viol(c, concat(where_, ": value of unproven type passed to ", name, " (BigInt path not modeled, fail closed)"))
    }, xct_shr_k(v, 3, true), true)
}

/// Only the non-allocating path of `rt_i64_to_val` is modeled (a shift by 3 keeping taint and provenance); a raw value
/// outside proven signed 61-bit range may allocate a BigInt and run the GC, which is not modeled: fail closed.
pub fn xct_rt_box(c: XaiCfgMap, r: Val, name: String, where_: String) -> Val {
    (if al_truthy(&(xct_fx(r))) {
        c
    } else {
        xct_viol(c, concat(where_, ": raw value of unproven fixnum range passed to ", name, " (allocating path not modeled, fail closed)"))
    }, xct_shl_k(r, 3), true)
}

/// Apply the CT summary of a writing or allocating helper class to args; site names a fresh region.
pub fn xct_rt_write(c: XaiCfgMap, kind: String, name: String, args: Vec<Val>, site: String, where_: String) -> Val {
    let a0 = xct_arg(args, 0);
    let a1 = xct_arg(args, 1);
    let a2 = xct_arg(args, 2);
    if (kind == "vset") {
        let c1 = xct_need_pub(xct_need_pub(c, a0, concat("object pointer passed to ", name), where_), a1, concat("index passed to ", name), where_);
        let ids = xct_base_ids(a0);
        if ((name == "rt_b_put") && (!(al_truthy(&(xct_base_i64vec_p(c1, a0)))))) {
            let c2 = (if al_truthy(&(xct_store_taint(c1, a2))) { xct_viol(c1, concat(where_, ": secret value passed to polymorphic rt_b_put on unproven container kind (may range-trap or dispatch on secret, fail closed)")) } else { (if al_truthy(&(xct_reach_secret_p(c1, a0))) { xct_viol(c1, concat(where_, ": polymorphic rt_b_put on unproven container reaching secret data (fail closed)")) } else { c1 }) });
            (xct_rg_write_loop(c2, ids, None, xct_store_taint(c2, a2), None), a0)
        } else {
            let c2 = xct_need_fixnum(c1, a2, name, where_);
            let c3 = if al_truthy(&(xct_rg_meta_sec_p(c2, ids, None))) {
                xct_viol(c2, concat(where_, ": secret vector length or metadata passed to ", name))
            } else {
                c2
            };
            (xct_rg_write_loop(c3, ids, 16, xct_store_taint(c3, a2), xct_fixnum_p(a2)), a0)
        }
    } else if (kind == "vntt") {
        xct_rt_ntt(c, name, args, site, where_)
    } else if (kind == "vpqmul") {
        xct_rt_pqmul(c, name, args, site, where_)
    } else if (kind == "vecc") {
        xct_rt_ecc(c, name, args, site, where_)
    } else if (kind == "keccak") {
        xct_rt_keccak(c, name, args, site, where_)
    } else if (kind == "hmac") {
        xct_rt_hmac(c, name, args, site, where_)
    } else if (kind == "sha256-mid") {
        xct_rt_sha256_mid(c, name, args, site, where_)
    } else if (kind == "blake2b") {
        xct_rt_blake2b(c, name, args, site, where_)
    } else if ((kind == "aead-ecb") ||
        (kind == "aead-cbcmac") ||
        (kind == "aead-ctr") ||
        (kind == "aead-seal") ||
        (kind == "aead-open")) {
        xct_rt_aead(c, kind, name, args, site, where_)
    } else if ((kind == "sslot-seal-into") || (kind == "sslot-open-into")) {
        xct_rt_sslot_aead_into(c, (kind == "sslot-open-into"), name, args, site, where_)
    } else if ((kind == "sslot-quic-seal") || (kind == "sslot-quic-open")) {
        xct_rt_sslot_quic(c, (kind == "sslot-quic-open"), name, args, site, where_)
    } else if ((kind == "sslot-tls13-seal") || (kind == "sslot-tls13-open")) {
        xct_rt_sslot_tls13(c, (kind == "sslot-tls13-open"), name, args, site, where_)
    } else if (kind == "argon2-fill") {
        xct_rt_argon2_fill(c, name, args, site, where_)
    } else if (kind == "modexp") {
        xct_rt_modexp(c, name, args, site, where_)
    } else if (kind == "strcopy") {
        xct_rt_strcopy(c, name, args, site, where_)
    } else if (kind == "patch32") {
        let c1 = xct_need_pub(xct_need_pub(c, a0, concat("string pointer passed to ", name), where_), a1, concat("offset passed to ", name), where_);
        let c2 = xct_need_fixnum(c1, a2, name, where_);
        let ids = xct_base_ids(a0);
        let (ms, mfx) = xct_rg_read_meta(c2, ids);
        let (cs, cfx) = xct_rg_read_loop(c2, ids, 16, None, true);
        (xct_rg_put(if al_truthy(&(ms)) {
            xct_viol(c2, concat(where_, ": secret string length passed to ", name))
        } else {
            c2
        }, site, None, (if al_truthy(&(cs)) { cs } else { xct_s(a2) }), None, "str"), xct_with_ln(xct_ptr_av(site, "str"), xct_ln(a0)))
    } else if (kind == "vmake") {
        let c1 = xct_need_fixnum(xct_need_pub(c, a0, concat("allocation length passed to ", name), where_), a1, name, where_);
        (xct_rg_put(c1, site, None, xct_s(a1), xct_fixnum_p(a1), "i64vec"), xct_ptr_av(site, "i64vec"))
    } else if (kind == "sbnew") {
        (xct_rg_put(xct_need_pub(c, a0, concat("capacity passed to ", name), where_), site, None, None, None, "sbuf"), xct_ptr_av(site, "sbuf"))
    } else if (kind == "vlist") {
        let c0 = xct_need_pub(c, a0, concat("list pointer passed to ", name), where_);
        let c1 = if al_truthy(&(xct_reach_secret_p(c0, a0))) {
            xct_viol(c0, concat(where_, ": secret list content passed to ", name, " (secret-dependent spine walk, allocation length and element tag dispatch)"))
        } else {
            c0
        };
        (xct_rg_put(c1, site, None, None, None, "i64vec"), xct_ptr_av(site, "i64vec"))
    } else if (kind == "alloc") {
        (xct_fld_init(xct_rg_put(xct_need_pub(c, a0, concat("allocation length passed to ", name), where_), site, None, None, None, "obj"), site, HashMap::new()), xct_with_po(xct_ptr_av(site, "obj"), 0))
    } else if (kind == "sbpush") {
        let c1 = xct_need_fixnum(xct_need_pub(c, a0, concat("buffer pointer passed to ", name), where_), a1, name, where_);
        let ids = xct_base_ids(a0);
        let c2 = if al_truthy(&(xct_rg_meta_sec_p(c1, ids, true))) {
            xct_viol(c1, concat(where_, ": secret buffer metadata or length passed to ", name))
        } else {
            c1
        };
        (xct_rg_write_loop(c2, ids, 24, xct_s(a1), None), a0)
    } else if ((kind == "sbpush-str") || (kind == "sbpush-slice")) {
        xct_rt_sbpush_span(c, (kind == "sbpush-slice"), name, args, site, where_)
    } else {
        xct_rt_sbstr(c, name, a0, site, where_)
    }
}

/// CT summary of `strbuf-push-str!` / `strbuf-push-slice!` (`rt_b_` copy, `rt_fbip_` in place): builder pointer,
/// source string pointer, builder metadata (header/len/cap), source string metadata (header/len), and slice bounds
/// must all be public (they govern capacity checks, range checks and copy widths); byte content copies are
/// data-independent (zero rt_d_byte_strs lookup), so source content taint joins into the builder / fresh result.
pub fn xct_rt_sbpush_span(c: XaiCfgMap, slice_p: bool, name: String, args: Vec<Val>, site: String, where_: String) -> Val {
    let a0 = xct_arg(args, 0);
    let a1 = xct_arg(args, 1);
    let c1 = xct_need_pub(xct_need_pub(c, a0, concat("buffer pointer passed to ", name), where_), a1, concat("string pointer passed to ", name), where_);
    let c2 = if al_truthy(&(slice_p)) {
        xct_need_pub(xct_need_pub(c1, xct_arg(args, 2), concat("start passed to ", name), where_), xct_arg(args, 3), concat("end passed to ", name), where_)
    } else {
        c1
    };
    let ids = xct_base_ids(a0);
    let sids = xct_base_ids(a1);
    let fb = xav_str_starts_with_p(name, "rt_fbip_");
    let (bc, _bfx) = xct_rg_read_loop(c2, ids, 24, None, true);
    let (sc, _sfx) = xct_rg_read_loop(c2, sids, 16, None, true);
    let c3 = if al_truthy(&(xct_rg_meta_sec_p(c2, ids, true))) {
        xct_viol(c2, concat(where_, ": secret buffer metadata or length passed to ", name))
    } else {
        c2
    };
    let c4 = if al_truthy(&(xct_rg_meta_sec_p(c3, sids, None))) {
        xct_viol(c3, concat(where_, ": secret string length or metadata passed to ", name))
    } else {
        c3
    };
    let taint = (if al_truthy(&(bc)) { bc } else { sc });
    let c5 = (if al_truthy(&(fb)) { xct_rg_write_loop(c4, ids, 24, sc, None) } else { c4 });
    let c6 = xct_rg_put(c5, site, None, taint, None, "sbuf");
    let sv = xct_ptr_av(site, "sbuf");
    (c6, if al_truthy(&(fb)) {
        xct_with_rs(sv, xct_rs_union(xct_rs(sv), xct_mem_rs(a0)), None)
    } else {
        sv
    })
}

/// CT summary of `strbuf-to-str`: the builder pointer and its length must be public (the length fixes the copy), and
/// the result string takes the builder's taints. The copying `rt_b_strbuf_to_str` returns a fresh string; the
/// consuming `rt_fbip_strbuf_to_str` retags the builder's block in place (its header, length and capacity words and the
/// last content word, src/xa_air_rt_w1_data_str.aln) and returns a pointer into it, so it writes the builder's regions
/// (dropping their field slots) and its result also points into them. Level B then retires every pointer to the
/// consumed block (xcb-rt-consume), whose tail the allocator may hand out again.
pub fn xct_rt_sbstr(c: XaiCfgMap, name: String, a0: Val, site: String, where_: String) -> Val {
    let c1 = xct_need_pub(c, a0, concat("buffer pointer passed to ", name), where_);
    let ids = xct_base_ids(a0);
    let fb = (name == "rt_fbip_strbuf_to_str");
    let (cs, cfx) = xct_rg_read_loop(c1, ids, 24, None, true);
    let ms = xct_rg_meta_sec_p(c1, ids, true);
    let c2 = if al_truthy(&(ms)) {
        xct_viol(c1, concat(where_, ": secret buffer length passed to ", name, " (length-dependent copy)"))
    } else {
        c1
    };
    let c3 = if al_truthy(&(fb)) {
        xct_rg_write_loop(xct_rg_write_loop(c2, ids, 8, ms, true), ids, 24, cs, None)
    } else {
        c2
    };
    let sv = xct_ptr_av(site, "str");
    (xct_rg_put(c3, site, ms, cs, None, "str"), if al_truthy(&(fb)) {
        xct_with_rs(sv, xct_rs_union(xct_rs(sv), xct_mem_rs(a0)), None)
    } else {
        sv
    })
}

/// CT summary of two-string `cat` (rt_str_append2) and `sub` (rt_b_substring): the string pointers, their lengths and
/// the substring bounds must be public (they fix every branch, copy length and allocation); the bytes are copied with
/// data-independent control flow into a fresh string, or the result shares an operand (an empty side, a full range)
/// or the constant empty string, so it may point into any of those regions. A 1-byte substring is interned through a
/// lookup in rt_d_byte_strs indexed by its byte, so a secret source fails unless every possible length rules it out.
pub fn xct_rt_strcopy(c: XaiCfgMap, name: String, args: Vec<Val>, site: String, where_: String) -> Val {
    let cat_p = (name == "rt_str_append2");
    let srcs = if al_truthy(&(cat_p)) {
        vec![xct_arg(args, 0), xct_arg(args, 1)]
    } else {
        vec![xct_arg(args, 0)]
    };
    let c1 = xav_list_fold(
        (|acc: XaiCfgMap, v| -> XaiCfgMap {
            xct_need_pub(acc, v, concat("string pointer passed to ", name), where_)
        }),
        c,
        srcs
    );
    let c2 = if al_truthy(&(cat_p)) {
        c1
    } else {
        xct_need_pub(xct_need_pub(c1, xct_arg(args, 1), concat("start passed to ", name), where_), xct_arg(args, 2), concat("end passed to ", name), where_)
    };
    let ids = xav_list_fold(
        (|acc: Vec<Val>, v| -> Vec<Val> {
            append(xct_base_ids(v), acc)
        }),
        None,
        srcs
    );
    let ln = if al_truthy(&(cat_p)) {
        xct_ln_sums(xct_ln(xct_arg(args, 0)), xct_ln(xct_arg(args, 1)))
    } else {
        xct_sub_lens(xct_ln(xct_arg(args, 0)), xct_arg(args, 1), xct_arg(args, 2))
    };
    let (cs, cfx) = xct_rg_read_loop(c2, ids, 16, None, true);
    let ms = xct_rg_meta_sec_p(c2, ids, None);
    let rs = xav_list_fold(
        (|acc, v| {
            xct_rs_union(acc, xct_mem_rs(v))
        }),
        map_put(map_put(HashMap::new(), site, true), "cstr", true),
        srcs
    );
    let c3 = if al_truthy(&(ms)) {
        xct_viol(c2, concat(where_, ": secret string length passed to ", name))
    } else {
        c2
    };
    let c4 = if (al_truthy(&(cs)) &&
            (!al_truthy(&(cat_p))) &&
            (ln.is_none() || (ln.len() == 0) || ln.contains_key(1))) {
        xct_viol(c3, concat(where_, ": secret string passed to ", name, " with a possible 1-byte result", " (interned by a secret-indexed rt_d_byte_strs lookup)"))
    } else {
        c3
    };
    (xct_rg_put(c4, site, None, cs, None, "str"), xct_with_ln(xct_with_rs(xct_ptr_av(site, "str"), rs, None), ln))
}

/// Length set of a two-string concatenation: every pairwise sum, or nil when either side is unknown.
pub fn xct_ln_sums(a: Val, b: Val) -> Val {
    if (a.is_none() || b.is_none()) {
        None
    } else {
        xav_list_fold(
            (|acc, x| {
                xct_ln_join(acc, xav_list_fold(
                    (|m, y| {
                        map_put(m, al_wrap((x + y)), true)
                    }),
                    HashMap::new(),
                    map_keys(b)
                ))
            }),
            HashMap::new(),
            map_keys(a)
        )
    }
}

/// Length set of (sub s start end) for the length set ln of s and known non-negative fixnum bounds: the runtime clamps
/// both bounds to the length, so each result is max(0, min(end, n) - min(start, n)); nil when anything is unknown.
pub fn xct_sub_lens(ln: Val, a1: Val, a2: Val) -> Val {
    if (ln.is_none() ||
        (!al_truthy(&(xct_known_p(a1)))) ||
        (!al_truthy(&(xct_known_p(a2)))) ||
        (!((xct_ko(a1) & 7) == 0)) ||
        (!((xct_ko(a2) & 7) == 0))) {
        None
    } else {
        let s = (xct_ko(a1) >> 3);
        let e = (xct_ko(a2) >> 3);
        xav_list_fold(
            (|m, n: i64| {
                let d = al_wrap(((if (e < n) { e } else { n }) - (if (s < n) { s } else { n })));
                map_put(m, (if (d > 0) { d } else { 0 }), true)
            }),
            HashMap::new(),
            map_keys(ln)
        )
    }
}

/// CT summary of `i64-vec-ntt` (`rt_b_` copy, `rt_fbip_` in place): the vector pointer, mode, offset and count must be
/// public (the runtime's loop bounds, indices and twiddles depend on nothing else); every output lane depends on every
/// input lane, so the content taint joins into the whole result. Lanes outside the transformed window keep their
/// raw input bits, so the result is in fixnum range only when the input was; a secret vector length also fails.
pub fn xct_rt_ntt(c: XaiCfgMap, name: String, args: Vec<Val>, site: String, where_: String) -> Val {
    let a0 = xct_arg(args, 0);
    let c1 = xct_need_pub(xct_need_pub(c, a0, concat("object pointer passed to ", name), where_), xct_arg(args, 1), concat("mode passed to ", name), where_);
    let c2 = xct_need_pub(xct_need_pub(c1, xct_arg(args, 2), concat("offset passed to ", name), where_), xct_arg(args, 3), concat("polynomial count passed to ", name), where_);
    let (s, fx) = xct_rg_read_loop(c2, xct_base_ids(a0), 16, None, true);
    let ms = xct_rg_meta_sec_p(c2, xct_base_ids(a0), None);
    let c3 = if al_truthy(&(ms)) {
        xct_viol(c2, concat(where_, ": secret vector length or metadata passed to ", name))
    } else {
        c2
    };
    if (name == "rt_fbip_i64_vec_ntt") {
        (xct_rg_write_loop(c3, xct_base_ids(a0), 16, s, fx), a0)
    } else {
        (xct_rg_put(c3, site, None, s, fx, "i64vec"), xct_ptr_av(site, "i64vec"))
    }
}

/// CT summary of `i64-vec-pqmul` (`rt_b_` copy, `rt_fbip_` in place): the three vector pointers and the spec (mode,
/// term count and polynomial indices) must be public, as must the three vector lengths; the product reads every lane of
/// the addressed operand polynomials with data-independent control flow, so the content taint of the destination and
/// both operands joins into the result, whose untouched lanes keep the destination's fixnum-range status.
pub fn xct_rt_pqmul(c: XaiCfgMap, name: String, args: Vec<Val>, site: String, where_: String) -> Val {
    let a0 = xct_arg(args, 0);
    let a1 = xct_arg(args, 1);
    let a2 = xct_arg(args, 2);
    let c1 = xct_need_pub(xct_need_pub(c, a0, concat("object pointer passed to ", name), where_), a1, concat("operand pointer passed to ", name), where_);
    let c2 = xct_need_pub(xct_need_pub(c1, a2, concat("operand pointer passed to ", name), where_), xct_arg(args, 3), concat("spec passed to ", name), where_);
    let (s, fx) = xct_rg_read_loop(c2, xct_base_ids(a0), 16, None, true);
    let (so, ofx) = xct_rg_read_loop(c2, append(xct_base_ids(a1), xct_base_ids(a2)), 16, None, true);
    let ms = xct_rg_meta_sec_p(c2, append(xct_base_ids(a0), append(xct_base_ids(a1), xct_base_ids(a2))), None);
    let c3 = if al_truthy(&(ms)) {
        xct_viol(c2, concat(where_, ": secret vector length or metadata passed to ", name))
    } else {
        c2
    };
    let taint = (if al_truthy(&(s)) { s } else { so });
    if (name == "rt_fbip_i64_vec_pqmul") {
        (xct_rg_write_loop(c3, xct_base_ids(a0), 16, taint, fx), a0)
    } else {
        (xct_rg_put(c3, site, None, taint, fx, "i64vec"), xct_ptr_av(site, "i64vec"))
    }
}

/// CT summary of `i64-vec-ecc` (`rt_b_` copy, `rt_fbip_` in place): the state pointer and length, the program
/// string (pointer, length and content: it fixes every lane and code address) and lo / hi must be public; the field
/// VM touches lanes at program-fixed addresses only, so the state content taint carries over. Lanes are provably in
/// fixnum range afterwards only when hi carries the statically known sanitize bit (4096 -> tagged bit 32768), which
/// makes the runtime mask every lane to 52 bits ([0, 2^52)) before returning.
pub fn xct_rt_ecc(c: XaiCfgMap, name: String, args: Vec<Val>, site: String, where_: String) -> Val {
    let a0 = xct_arg(args, 0);
    let a1 = xct_arg(args, 1);
    let a3 = xct_arg(args, 3);
    let san = (if al_truthy(&(xct_known_p(a3))) { (!((xct_ko(a3) & 32768) == 0)) } else { None });
    let c1 = xct_need_pub(xct_need_pub(c, a0, concat("object pointer passed to ", name), where_), a1, concat("program pointer passed to ", name), where_);
    let c2 = xct_need_pub(xct_need_pub(c1, xct_arg(args, 2), concat("range passed to ", name), where_), a3, concat("range passed to ", name), where_);
    let (ms, mfx) = xct_rg_read_loop(c2, append(xct_base_ids(a0), xct_base_ids(a1)), 8, None, true);
    let (ps, pfx) = xct_rg_read_loop(c2, xct_base_ids(a1), 16, None, true);
    let (s, fx) = xct_rg_read_loop(c2, xct_base_ids(a0), 16, None, true);
    let c3 = if al_truthy(&(ms)) {
        xct_viol(c2, concat(where_, ": secret vector or program length passed to ", name))
    } else {
        c2
    };
    let c4 = if al_truthy(&(ps)) {
        xct_viol(c3, concat(where_, ": secret program passed to ", name))
    } else {
        c3
    };
    if (san.is_none() && (name == "rt_fbip_i64_vec_ecc")) {
        (xct_rg_write_loop(c4, xct_base_ids(a0), 16, s, None), a0)
    } else {
        (xct_rg_put(c4, site, None, s, san, "i64vec"), xct_ptr_av(site, "i64vec"))
    }
}

/// CT summary of the Keccak builtins (`bytes-keccak-f1600`, `-absorb`, `-sponge`, the 4-way `bytes-keccak-f1600-4x`
/// and `bytes-keccak-xof4x`) and the SHA-2 builtins
/// (`bytes-sha512`, `bytes-sha384`, `sha256`): the string pointer, its length, rate, domain byte and output length must be public
/// (they fix every loop bound, block count and allocation); the compression reads every message byte with data-
/// independent control flow, so the message content taint joins into the content of the fresh result.
pub fn xct_rt_keccak(c: XaiCfgMap, name: String, args: Vec<Val>, site: String, where_: String) -> Val {
    let a0 = xct_arg(args, 0);
    let na = (if ((name == "rt_b_bytes_keccak_f1600") ||
        (name == "rt_b_bytes_sha512") ||
        (name == "rt_b_sha256") ||
        (name == "rt_b_bytes_sha384") ||
        (name == "rt_b_bytes_sha1") ||
        (name == "rt_b_bytes_hmac_sha256_init") ||
        (name == "rt_b_bytes_sha256_midstate") ||
        (name == "rt_b_bytes_keccak_f1600_4x")) { 1 } else { (if (name == "rt_b_bytes_keccak_absorb") { 3 } else { 4 }) });
    let c1 = xct_need_pub(c, a0, concat("string pointer passed to ", name), where_);
    let c2 = if (na < 3) {
        c1
    } else {
        xct_need_pub(xct_need_pub(c1, xct_arg(args, 1), concat("rate passed to ", name), where_), xct_arg(args, 2), concat("domain byte passed to ", name), where_)
    };
    let c3 = if (na < 4) {
        c2
    } else {
        xct_need_pub(c2, xct_arg(args, 3), concat("output length passed to ", name), where_)
    };
    let (ms, mfx) = xct_rg_read_meta(c3, xct_base_ids(a0));
    let (cs, cfx) = xct_rg_read_loop(c3, xct_base_ids(a0), 16, None, true);
    (xct_rg_put(if al_truthy(&(ms)) {
        xct_viol(c3, concat(where_, ": secret message length passed to ", name))
    } else {
        c3
    }, site, None, cs, None, "str"), xct_with_ln(xct_ptr_av(site, "str"), xct_hash_ln(name, xct_arg(args, 3))))
}

/// CT summary of `hmac-sha256`, `bytes-hmac-sha1` and `bytes-hmac-sha256-mac`: both string pointers and lengths must
/// be public (they select the key/state path and fix the block count and padding); the hash compression is
/// data-independent, so key/midstate and message content join into the fixed-size digest (32 or 20 bytes).
pub fn xct_rt_hmac(c: XaiCfgMap, name: String, args: Vec<Val>, site: String, where_: String) -> Val {
    let k = xct_base_ids(xct_arg(args, 0));
    let m = xct_base_ids(xct_arg(args, 1));
    let c1 = xct_need_pub(xct_need_pub(c, xct_arg(args, 0), concat("key pointer passed to ", name), where_), xct_arg(args, 1), concat("message pointer passed to ", name), where_);
    let (ks, kfx) = xct_rg_read_meta(c1, k);
    let (ms, mfx) = xct_rg_read_meta(c1, m);
    let (kc, kcfx) = xct_rg_read_loop(c1, k, 16, None, true);
    let (mc, mcfx) = xct_rg_read_loop(c1, m, 16, None, true);
    let c2 = if al_truthy(&(ks)) {
        xct_viol(c1, concat(where_, ": secret key length passed to ", name))
    } else {
        c1
    };
    let c3 = if al_truthy(&(ms)) {
        xct_viol(c2, concat(where_, ": secret message length passed to ", name))
    } else {
        c2
    };
    let dlen = (if (name == "rt_b_bytes_hmac_sha1") { 20 } else { 32 });
    (xct_rg_put(c3, site, None, (if al_truthy(&(kc)) { kc } else { mc }), None, "str"), xct_with_ln(xct_ptr_av(site, "str"), map_put(HashMap::new(), dlen, true)))
}

/// CT summary of `bytes-sha256-from-midstate`: all three string pointers/lengths, prefix-bytes, and out-len must be
/// public (they fix block counts, padding, and allocation); compression is data-independent, so content taints of
/// st32, hdr, and msg join into the fresh out-len-byte digest string. Each string's region list is read independently
/// so an unknown (nil) region on one operand never collapses into another operand's known public region.
pub fn xct_rt_sha256_mid(c: XaiCfgMap, name: String, args: Vec<Val>, site: String, where_: String) -> Val {
    let a0 = xct_arg(args, 0);
    let a1 = xct_arg(args, 1);
    let a2 = xct_arg(args, 2);
    let a3 = xct_arg(args, 3);
    let a4 = xct_arg(args, 4);
    let c1 = xct_need_pub(xct_need_pub(xct_need_pub(c, a0, concat("midstate pointer passed to ", name), where_), a1, concat("header pointer passed to ", name), where_), a2, concat("message pointer passed to ", name), where_);
    let c2 = xct_need_pub(xct_need_pub(c1, a3, concat("prefix length passed to ", name), where_), a4, concat("output length passed to ", name), where_);
    let i0 = xct_base_ids(a0);
    let i1 = xct_base_ids(a1);
    let i2 = xct_base_ids(a2);
    let ln = if (al_truthy(&(xct_known_p(a4))) &&
            ((xct_ko(a4) & 7) == 0) &&
            ((xct_ko(a4) >> 3) >= 1) &&
            ((xct_ko(a4) >> 3) <= 32)) {
        map_put(HashMap::new(), (xct_ko(a4) >> 3), true)
    } else {
        None
    };
    let (ms0, mfx0) = xct_rg_read_meta(c2, i0);
    let (ms1, mfx1) = xct_rg_read_meta(c2, i1);
    let (ms2, mfx2) = xct_rg_read_meta(c2, i2);
    let (cs0, cfx0) = xct_rg_read_loop(c2, i0, 16, None, true);
    let (cs1, cfx1) = xct_rg_read_loop(c2, i1, 16, None, true);
    let (cs2, cfx2) = xct_rg_read_loop(c2, i2, 16, None, true);
    let ms = (if al_truthy(&(ms0)) { ms0 } else { (if al_truthy(&(ms1)) { ms1 } else { ms2 }) });
    let cs = (if al_truthy(&(cs0)) { cs0 } else { (if al_truthy(&(cs1)) { cs1 } else { cs2 }) });
    (xct_rg_put(if al_truthy(&(ms)) {
        xct_viol(c2, concat(where_, ": secret string length passed to ", name))
    } else {
        c2
    }, site, None, cs, None, "str"), xct_with_ln(xct_ptr_av(site, "str"), ln))
}

/// CT summary of `bytes-blake2b` and `bytes-blake2b-param`: all string pointers/lengths and `out-len` must be public
/// (they fix the block count, padding and allocation); the 12-round compression is data-independent, so content taints
/// of data, key (and salt/personal for `-param`) join into the fresh digest string.
pub fn xct_rt_blake2b(c: XaiCfgMap, name: String, args: Vec<Val>, site: String, where_: String) -> Val {
    let a0 = xct_arg(args, 0);
    let a1 = xct_arg(args, 1);
    let a2 = xct_arg(args, 2);
    let p5 = (name == "rt_b_bytes_blake2b_param");
    let a3 = (if al_truthy(&(p5)) { xct_arg(args, 3) } else { None });
    let a4 = (if al_truthy(&(p5)) { xct_arg(args, 4) } else { None });
    let c1 = xct_need_pub(xct_need_pub(xct_need_pub(c, a0, concat("data pointer passed to ", name), where_), a1, concat("output length passed to ", name), where_), a2, concat("key pointer passed to ", name), where_);
    let c2 = if (!al_truthy(&(p5))) {
        c1
    } else {
        xct_need_pub(xct_need_pub(c1, a3, concat("salt pointer passed to ", name), where_), a4, concat("personal pointer passed to ", name), where_)
    };
    let ids0 = xct_base_ids(a0);
    let ids2 = xct_base_ids(a2);
    let ids = if al_truthy(&(p5)) {
        append(ids0, append(ids2, append(xct_base_ids(a3), xct_base_ids(a4))))
    } else {
        append(ids0, ids2)
    };
    let ln = if (al_truthy(&(xct_known_p(a1))) &&
            ((xct_ko(a1) & 7) == 0) &&
            ((xct_ko(a1) >> 3) >= 1) &&
            ((xct_ko(a1) >> 3) <= 64)) {
        map_put(HashMap::new(), (xct_ko(a1) >> 3), true)
    } else {
        None
    };
    let (ms, mfx) = xct_rg_read_meta(c2, ids);
    let (cs, cfx) = xct_rg_read_loop(c2, ids, 16, None, true);
    (xct_rg_put(if al_truthy(&(ms)) {
        xct_viol(c2, concat(where_, ": secret string length passed to ", name))
    } else {
        c2
    }, site, None, cs, None, "str"), xct_with_ln(xct_ptr_av(site, "str"), ln))
}

/// CT summary of the AEAD and AES-ECB builtins (`bytes-aes128-ecb-block`, `bytes-aes{128,256}-gcm-{seal,open}{,-iv}`,
/// `bytes-chacha20-poly1305-{seal,open}`): all input string pointers and lengths must be public (they determine key/IV
/// length checks, GHASH/CTR/Poly1305 block counts and allocation sizes); all byte processing is constant-time, so input
/// content taints join into the fresh result string. `open` returns `str | nil` (declassified auth verdict, unknown tag
/// bits so callers may branch on `(null pt)` while the plaintext bytes remain secret-tainted).
pub fn xct_rt_aead(c: XaiCfgMap, kind: String, name: String, args: Vec<Val>, site: String, where_: String) -> Val {
    let ecb = (kind == "aead-ecb");
    let cbc = (kind == "aead-cbcmac");
    let ctr = (kind == "aead-ctr");
    let opn = (kind == "aead-open");
    let a0 = xct_arg(args, 0);
    let a1 = xct_arg(args, 1);
    let a2 = (if al_truthy(&(ecb)) { None } else { xct_arg(args, 2) });
    let a3 = if (al_truthy(&(ecb)) || al_truthy(&(cbc)) || al_truthy(&(ctr))) {
        None
    } else {
        xct_arg(args, 3)
    };
    let c1 = xct_need_pub(xct_need_pub(c, a0, concat("key pointer passed to ", name), where_), a1, concat((if al_truthy(&(ecb)) { "block" } else { "nonce/iv" }), " pointer passed to ", name), where_);
    let c2 = (if al_truthy(&(ecb)) { c1 } else { (if (al_truthy(&(cbc)) || al_truthy(&(ctr))) { xct_need_pub(c1, a2, concat("data pointer passed to ", name), where_) } else { xct_need_pub(xct_need_pub(c1, a2, concat("aad pointer passed to ", name), where_), a3, concat((if al_truthy(&(opn)) { "ciphertext" } else { "plaintext" }), " pointer passed to ", name), where_) }) });
    let ids0 = append(xct_base_ids(a0), xct_base_ids(a1));
    let ids = (if al_truthy(&(ecb)) { ids0 } else { (if (al_truthy(&(cbc)) || al_truthy(&(ctr))) { append(ids0, xct_base_ids(a2)) } else { append(ids0, append(xct_base_ids(a2), xct_base_ids(a3))) }) });
    let ln = (if (al_truthy(&(ecb)) || al_truthy(&(cbc))) { map_put(HashMap::new(), 16, true) } else { (if al_truthy(&(ctr)) { xct_ln(a2) } else { (if ((!al_truthy(&(opn))) && (!xct_ln(a3).is_none())) { xav_list_fold(
        (|m, n: i64| {
            map_put(m, al_wrap((n + 16)), true)
        }),
        HashMap::new(),
        map_keys(xct_ln(a3))
    ) } else { None }) }) });
    let (ms, mfx) = xct_rg_read_meta(c2, ids);
    let (cs, cfx) = xct_rg_read_loop(c2, ids, 16, None, true);
    let c3 = xct_rg_put(if al_truthy(&(ms)) {
        xct_viol(c2, concat(where_, ": secret string length passed to ", name))
    } else {
        c2
    }, site, None, cs, None, "str");
    let ret = if al_truthy(&(opn)) {
        xct_with_po(xct_mk(None, 0, 0, None, None, map_put(HashMap::new(), site, true), None), 2)
    } else {
        xct_with_ln(xct_ptr_av(site, "str"), ln)
    };
    (c3, ret)
}

/// True when v is statically known to be the exact tagged `nil` sentinel (word 7, non-pointer).
pub fn xct_exact_nil_p(v: Val) -> bool {
    (if al_truthy(&(xct_known_p(v))) { ((xct_ko(v) == 7) && xct_rs(v).is_none()) } else { None })
}

/// CT summary of `i32-vec-argon2-fill-block`: vector pointers, offsets, and xor flag must be public; joins input
/// content taints (skipping exact `nil` zero-block sentinels) and returns an `i64vec`-kinded result with public length.
pub fn xct_rt_argon2_fill(c: XaiCfgMap, name: String, args: Vec<Val>, site: String, where_: String) -> Val {
    let a0 = xct_arg(args, 0);
    let a1 = xct_arg(args, 1);
    let a2 = xct_arg(args, 2);
    let a3 = xct_arg(args, 3);
    let a4 = xct_arg(args, 4);
    let a5 = xct_arg(args, 5);
    let a6 = (if (args.len() < 7) { xct_top() } else { xct_arg(args, 6) });
    let c1 = xct_need_pub(xct_need_pub(xct_need_pub(c, a0, concat("dst pointer passed to ", name), where_), a1, concat("dst offset passed to ", name), where_), a2, concat("prev pointer passed to ", name), where_);
    let c2 = xct_need_pub(xct_need_pub(xct_need_pub(xct_need_pub(c1, a3, concat("prev offset passed to ", name), where_), a4, concat("ref pointer passed to ", name), where_), a5, concat("ref offset passed to ", name), where_), a6, concat("xor flag passed to ", name), where_);
    let dids = xct_base_ids(a0);
    let pids = (if al_truthy(&(xct_exact_nil_p(a2))) { None } else { xct_base_ids(a2) });
    let rids = (if al_truthy(&(xct_exact_nil_p(a4))) { None } else { xct_base_ids(a4) });
    let ids = append(dids, append(pids, rids));
    let fb = xav_str_starts_with_p(name, "rt_fbip_");
    let (s, fx) = xct_rg_read_loop(c2, ids, 16, None, true);
    let ms = xct_rg_meta_sec_p(c2, ids, None);
    let c3 = if al_truthy(&(ms)) {
        xct_viol(c2, concat(where_, ": secret length or metadata passed to ", name))
    } else {
        c2
    };
    let c4 = (if al_truthy(&(fb)) { xct_rg_write_loop(c3, dids, 16, s, None) } else { c3 });
    let c5 = xct_rg_put(c4, site, None, s, None, "i64vec");
    let rs = if al_truthy(&(fb)) {
        xct_rs_union(map_put(HashMap::new(), site, true), xct_mem_rs(a0))
    } else {
        map_put(HashMap::new(), site, true)
    };
    (c5, xct_with_rs(xct_ptr_av(site, "i64vec"), rs, None))
}

/// CT summary of `secret-slot-aead-{seal,open}-into` (`rt_b_` copy, `rt_fbip_` in place): dst/src/nonce/aad pointers,
/// alg, handle, lengths and src-len must all be public; secret SecretSlot key + src/aad/nonce content taint dst bytes
/// (with `open-into` returning a declassified `u8-vec | nil` verdict while keeping plaintext bytes secret-tainted).
pub fn xct_rt_sslot_aead_into(c: XaiCfgMap, opn: bool, name: String, args: Vec<Val>, site: String, where_: String) -> Val {
    let a0 = xct_arg(args, 0);
    let a1 = xct_arg(args, 1);
    let a2 = xct_arg(args, 2);
    let a3 = xct_arg(args, 3);
    let a4 = xct_arg(args, 4);
    let a5 = xct_arg(args, 5);
    let a6 = (if (args.len() < 7) { xct_top() } else { xct_arg(args, 6) });
    let c1 = xct_need_pub(xct_need_pub(xct_need_pub(c, a0, concat("dst pointer passed to ", name), where_), a1, concat("alg passed to ", name), where_), a2, concat("secret-slot handle passed to ", name), where_);
    let c2 = xct_need_pub(xct_need_pub(xct_need_pub(xct_need_pub(c1, a3, concat("nonce pointer passed to ", name), where_), a4, concat("aad pointer passed to ", name), where_), a5, concat("src pointer passed to ", name), where_), a6, concat("src-len passed to ", name), where_);
    let dids = xct_base_ids(a0);
    let ids = append(dids, append(xct_base_ids(a3), append(xct_base_ids(a4), xct_base_ids(a5))));
    let fb = xav_str_starts_with_p(name, "rt_fbip_");
    let ms = xct_rg_meta_sec_p(c2, ids, None);
    let c3 = if al_truthy(&(ms)) {
        xct_viol(c2, concat(where_, ": secret length or metadata passed to ", name))
    } else {
        c2
    };
    let c4 = (if al_truthy(&(fb)) { xct_rg_write_loop(c3, dids, 16, true, None) } else { c3 });
    let c5 = xct_rg_put(c4, site, None, true, None, "obj");
    let rs = if al_truthy(&(fb)) {
        xct_rs_union(map_put(HashMap::new(), site, true), xct_mem_rs(a0))
    } else {
        map_put(HashMap::new(), site, true)
    };
    let ret = if al_truthy(&(opn)) {
        xct_with_po(xct_mk(None, 0, 0, None, None, rs, None), 5)
    } else {
        xct_with_rs(xct_ptr_av(site, "obj"), rs, None)
    };
    (c5, ret)
}

/// CT summary of `secret-slot-quic-1rtt-{seal,open}-into` (`rt_b_` copy, `rt_fbip_` in place): all buffer pointers,
/// suite, handle, packet numbers, offsets, lengths, and container metadata must be public; SecretSlot key + input bytes
/// taint output bytes (`open-into` returns a declassified `u8-vec | nil` verdict while keeping plaintext secret-tainted).
pub fn xct_rt_sslot_quic(c: XaiCfgMap, opn: bool, name: String, args: Vec<Val>, site: String, where_: String) -> Val {
    let a0 = xct_arg(args, 0);
    let a1 = xct_arg(args, 1);
    let a2 = xct_arg(args, 2);
    let a3 = xct_arg(args, 3);
    let a4 = xct_arg(args, 4);
    let a5 = xct_arg(args, 5);
    let a6 = (if (args.len() < 7) { xct_top() } else { xct_arg(args, 6) });
    let a7 = (if al_truthy(&(opn)) { xct_pub() } else { (if (args.len() < 8) { xct_top() } else { xct_arg(args, 7) }) });
    let c1 = xct_need_pub(xct_need_pub(xct_need_pub(c, a0, concat("dst pointer passed to ", name), where_), a1, concat("suite passed to ", name), where_), a2, concat("secret-slot handle passed to ", name), where_);
    let c2 = if al_truthy(&(opn)) {
        xct_need_pub(xct_need_pub(xct_need_pub(xct_need_pub(c1, a3, concat("largest-pn passed to ", name), where_), a4, concat("pn-off passed to ", name), where_), a5, concat("pkt pointer passed to ", name), where_), a6, concat("pkt-len passed to ", name), where_)
    } else {
        xct_need_pub(xct_need_pub(xct_need_pub(xct_need_pub(xct_need_pub(c1, a3, concat("pn passed to ", name), where_), a4, concat("pn-off passed to ", name), where_), a5, concat("pn-len passed to ", name), where_), a6, concat("pt pointer passed to ", name), where_), a7, concat("pt-len passed to ", name), where_)
    };
    let dids = xct_base_ids(a0);
    let sids = xct_base_ids((if al_truthy(&(opn)) { a5 } else { a6 }));
    let ids = append(dids, sids);
    let fb = xav_str_starts_with_p(name, "rt_fbip_");
    let ms = xct_rg_meta_sec_p(c2, ids, None);
    let c3 = if al_truthy(&(ms)) {
        xct_viol(c2, concat(where_, ": secret length or metadata passed to ", name))
    } else {
        c2
    };
    let c4 = (if al_truthy(&(fb)) { xct_rg_write_loop(c3, dids, 16, true, None) } else { c3 });
    let c5 = xct_rg_put(c4, site, None, true, None, "i64vec");
    let rs = if al_truthy(&(fb)) {
        xct_rs_union(map_put(HashMap::new(), site, true), xct_mem_rs(a0))
    } else {
        map_put(HashMap::new(), site, true)
    };
    let ret = if al_truthy(&(opn)) {
        xct_with_po(xct_mk(None, 0, 0, None, None, rs, None), 5)
    } else {
        xct_with_rs(xct_ptr_av(site, "i64vec"), rs, None)
    };
    (c5, ret)
}

/// CT summary of `secret-slot-tls13-{seal,open}`: suite, handle, seq, ict (for seal), and body/rec pointer & length
/// must be public; SecretSlot traffic key taints output bytes (`open` returns a declassified `str | nil` verdict).
pub fn xct_rt_sslot_tls13(c: XaiCfgMap, opn: bool, name: String, args: Vec<Val>, site: String, where_: String) -> Val {
    let a0 = xct_arg(args, 0);
    let a1 = xct_arg(args, 1);
    let a2 = xct_arg(args, 2);
    let a3 = xct_arg(args, 3);
    let str_a = (if al_truthy(&(opn)) { a3 } else { xct_arg(args, 4) });
    let c1 = xct_need_pub(xct_need_pub(xct_need_pub(c, a0, concat("suite passed to ", name), where_), a1, concat("secret-slot handle passed to ", name), where_), a2, concat("seq passed to ", name), where_);
    let c2 = if al_truthy(&(opn)) {
        xct_need_pub(c1, a3, concat("record pointer passed to ", name), where_)
    } else {
        xct_need_pub(xct_need_pub(c1, a3, concat("content-type passed to ", name), where_), str_a, concat("body pointer passed to ", name), where_)
    };
    let sids = xct_base_ids(str_a);
    let (ms, _mfx) = xct_rg_read_meta(c2, sids);
    let c3 = if al_truthy(&(ms)) {
        xct_viol(c2, concat(where_, ": secret length passed to ", name))
    } else {
        c2
    };
    let bsite = concat(site, "_b");
    let c4 = if al_truthy(&(opn)) {
        {
            let cb = xct_rg_put(c3, bsite, true, true, None, "str");
            let cp = xct_rg_put(cb, site, None, true, None, "obj");
            let fm = map_put(map_put(HashMap::new(), 8, xct_mk(true, 0, 0, None, true, None, None)), 16, xct_with_rs(xct_ptr_av(bsite, "str"), map_put(HashMap::new(), bsite, true), None));
            xct_fld_init(cp, site, fm)
        }
    } else {
        xct_rg_put(c3, site, None, true, None, "str")
    };
    let rs = map_put(HashMap::new(), site, true);
    let ret = if al_truthy(&(opn)) {
        xct_with_po(xct_mk(None, 0, 0, None, None, rs, None), 1)
    } else {
        xct_with_rs(xct_ptr_av(site, "str"), rs, None)
    };
    (c4, ret)
}

/// CT summary of `bytes-modexp-ct`: all three string pointers (`base`, `exp`, `mod`) and their lengths must be public
/// (lengths fix the limb count, fixed-window iterations, and allocation); Montgomery exponentiation with constant-time
/// linear table gather is data-independent, so content taints of base, exp, and mod join into the fresh len(mod)-byte result.
pub fn xct_rt_modexp(c: XaiCfgMap, name: String, args: Vec<Val>, site: String, where_: String) -> Val {
    let a0 = xct_arg(args, 0);
    let a1 = xct_arg(args, 1);
    let a2 = xct_arg(args, 2);
    let c1 = xct_need_pub(xct_need_pub(xct_need_pub(c, a0, concat("base pointer passed to ", name), where_), a1, concat("exponent pointer passed to ", name), where_), a2, concat("modulus pointer passed to ", name), where_);
    let ids = append(xct_base_ids(a0), append(xct_base_ids(a1), xct_base_ids(a2)));
    let (ms, mfx) = xct_rg_read_meta(c1, ids);
    let (cs, cfx) = xct_rg_read_loop(c1, ids, 16, None, true);
    (xct_rg_put(if al_truthy(&(ms)) {
        xct_viol(c1, concat(where_, ": secret string length passed to ", name))
    } else {
        c1
    }, site, None, cs, None, "str"), xct_with_ln(xct_ptr_av(site, "str"), xct_ln(a2)))
}

/// Length set of a SHA-1, SHA-2 or sponge digest: 64, 48, 32 or 20 bytes, or the sponge's known positive output length (else nil).
pub fn xct_hash_ln(name: String, a3: Val) -> Val {
    if (name == "rt_b_bytes_sha1") {
        map_put(HashMap::new(), 20, true)
    } else if (name == "rt_b_bytes_hmac_sha256_init") {
        map_put(HashMap::new(), 64, true)
    } else if ((name == "rt_b_sha256") || (name == "rt_b_bytes_sha256_midstate")) {
        map_put(HashMap::new(), 32, true)
    } else if (name == "rt_b_bytes_sha512") {
        map_put(HashMap::new(), 64, true)
    } else if (name == "rt_b_bytes_sha384") {
        map_put(HashMap::new(), 48, true)
    } else if ((name == "rt_b_bytes_keccak_sponge") &&
        al_truthy(&(xct_known_p(a3))) &&
        ((xct_ko(a3) & 7) == 0) &&
        (xct_ko(a3) > 0)) {
        map_put(HashMap::new(), (xct_ko(a3) >> 3), true)
    } else {
        None
    }
}

/// Apply a runtime helper call: (values c result handled-p); result nil means the helper never returns.
/// Helpers without a summary fail closed when any input (or anything it points to) is secret.
pub fn xct_rt_apply(c: XaiCfgMap, name: String, args: Vec<Val>, site: String, where_: String) -> Val {
    let kind = xct_rt_kind(name);
    if kind.is_none() {
        (c, xct_top(), None)
    } else if (kind == "abort") {
        (c, None, true)
    } else if ((kind == "len") || (kind == "at") || (kind == "bytes")) {
        let (c2, r) = xct_rt_read(c, kind, name, args, where_);
        (c2, r, true)
    } else if (kind == "meta0") {
        (xct_need_pub(c, xct_arg(args, 0), concat("pointer passed to ", name), where_), xct_mk(None, 65534, 0, true, true, None, None), true)
    } else if (kind == "mulhi") {
        (xct_need_fixnum(xct_need_fixnum(c, xct_arg(args, 0), name, where_), xct_arg(args, 1), name, where_), xct_fixnum_av(al_or(xct_s(xct_arg(args, 0)), || xct_s(xct_arg(args, 1)))), true)
    } else if (kind == "unbox") {
        xct_rt_unbox(c, xct_arg(args, 0), name, where_)
    } else if (kind == "box") {
        xct_rt_box(c, xct_arg(args, 0), name, where_)
    } else if (kind == "hw-probe") {
        if (!al_truthy(&(c.get("rt-mode")))) {
            (xct_viol(c, concat(where_, ": privileged HW probe ", name, " forbidden outside --ct-rt (fail closed)")), xct_top(), None)
        } else {
            (xct_need_pub(c, xct_arg(args, 0), concat("argument passed to ", name), where_), xct_pub(), true)
        }
    } else if ((kind == "zc-gcm-hw") || (kind == "zc-cc-hw")) {
        if (!al_truthy(&(c.get("rt-mode")))) {
            (xct_viol(c, concat(where_, ": privileged HW crypto leaf ", name, " forbidden outside --ct-rt (fail closed)")), xct_sec(), None)
        } else {
            let (c2, r) = xct_rt_zc_aead_hw(c, (kind == "zc-gcm-hw"), name, args, where_);
            (c2, r, true)
        }
    } else if (kind == "zc-shani") {
        if (!al_truthy(&(c.get("rt-mode")))) {
            (xct_viol(c, concat(where_, ": privileged HW crypto leaf ", name, " forbidden outside --ct-rt (fail closed)")), xct_sec(), None)
        } else {
            let (c2, r) = xct_rt_zc_shani(c, name, args, where_);
            (c2, r, true)
        }
    } else if ((kind == "zc-ffi-hash") || (kind == "zc-ffi-aead")) {
        let (c2, r) = xct_rt_zc_ffi(c, name, args, where_);
        (c2, r, true)
    } else {
        let (c2, r) = xct_rt_write(c, kind, name, args, site, where_);
        (c2, r, true)
    }
}

/// Parse "fn:i,j,..." into (values ok-p fn-name index-list kind-overrides err). Each index may carry a kind
/// suffix declaring the parameter's type precondition: s = string with secret bytes, v = i64-vec with secret
/// elements, n = i64-vec with secret fixnum-range elements, x = secret fixnum, or a struct field list ("[...]" boxed,
/// "r[...]" raw i64, see xct-parse-struct); without a suffix the kind comes from the AIR-L parameter facts (unknown =
/// secret value and content, fail closed).
pub fn xct_parse_spec(spec: String) -> Val {
    let k = xct_last_colon(spec, al_wrap((spec.len() - 1)));
    if (k < 1) {
        (None, None, None, None, concat("invalid --ct-check spec (expected <fn>:<i,j,...>): ", spec))
    } else {
        let r = xct_parse_idx_list((&spec[al_wrap((k + 1))..spec.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), 0, 0, None, None, HashMap::new());
        if al_eq(r, sym("bad")) {
            (None, None, None, None, concat("invalid secret parameter index list in --ct-check spec: ", spec))
        } else {
            (true, (&spec[0..k] /* approximate: byte-string sub, panics off a UTF-8 boundary */), head(r), tail(r), None)
        }
    }
}

/// Index of the last ':' in s at or before i, or -1.
pub fn xct_last_colon(s: String, i: i64) -> i64 {
    if (i < 0) {
        -1
    } else if (al_at(s, i) == 58) {
        i
    } else {
        xct_last_colon(s, al_wrap((i - 1)))
    }
}

/// Kind named by a spec suffix byte, or nil (`p` = borrowed secret raw buffer, `P` = borrowed public raw buffer).
pub fn xct_suffix_kind(b: i64) -> Val {
    if (b == 115) {
        "str"
    } else if (b == 118) {
        "i64vec"
    } else if (b == 110) {
        "i64fix"
    } else if (b == 120) {
        "fix"
    } else if (b == 112) {
        "rawbuf-s"
    } else if (b == 80) {
        "rawbuf-p"
    } else {
        None
    }
}

/// Parse a comma-separated list of decimal indices with optional kind suffixes (empty allowed); returns
/// (indices . overrides) or 'bad.
pub fn xct_parse_idx_list(s: String, i: i64, acc: i64, have: bool, out: Vec<Val>, ovr: XctAmap) -> Val {
    if (i >= s.len()) {
        if al_truthy(&(have)) {
            cons(reverse(cons(acc, out)), ovr)
        } else if out.is_none() {
            cons(None, ovr)
        } else {
            sym("bad")
        }
    } else if (al_at(s, i) == 44) {
        if al_truthy(&(have)) {
            xct_parse_idx_list(s, al_wrap((i + 1)), 0, None, cons(acc, out), ovr)
        } else {
            sym("bad")
        }
    } else if ((al_at(s, i) >= 48) && (al_at(s, i) <= 57) && (acc < 100000)) {
        xct_parse_idx_list(s, al_wrap((i + 1)), al_wrap((al_wrap((acc * 10)) + al_wrap((al_at(s, i) - 48)))), true, out, ovr)
    } else if (al_truthy(&(have)) &&
        (!((xct_suffix_kind(al_at(s, i))).is_none())) &&
        ((al_wrap((i + 1)) == s.len()) || (al_at(s, al_wrap((i + 1))) == 44))) {
        xct_parse_idx_list(s, al_wrap((i + 1)), acc, have, out, map_put(ovr, acc, xct_suffix_kind(al_at(s, i))))
    } else if (al_truthy(&(have)) && al_truthy(&(xct_struct_open_p(s, i)))) {
        let r = xct_parse_struct(s, i);
        if (pairp(r) && ((tail(r) == s.len()) || (al_at(s, tail(r)) == 44))) {
            xct_parse_idx_list(s, tail(r), acc, have, out, map_put(ovr, acc, head(r)))
        } else {
            sym("bad")
        }
    } else {
        sym("bad")
    }
}

/// True when a struct field list opens at i: "[" (boxed struct), "r[" (raw Alien struct), or "c[" (raw C-ABI struct).
pub fn xct_struct_open_p(s: String, i: i64) -> bool {
    (
        (i < s.len()) &&
        (
            (al_at(s, i) == 91) ||
            (
                ((al_at(s, i) == 114) || (al_at(s, i) == 99)) &&
                ((al_wrap((i + 1)) < s.len()) && (al_at(s, al_wrap((i + 1))) == 91))
            )
        )
    )
}

/// Parse a struct parameter spec at i into ((list mode fields) . next-index) or 'bad, with mode nil (boxed Alien),
/// t (raw Alien `r[...]`), or `'c` (raw C-ABI `c[...]`).
pub fn xct_parse_struct(s: String, i: i64) -> Val {
    let mode = (if (al_at(s, i) == 99) { sym("c") } else { (if (al_at(s, i) == 114) { true } else { None }) });
    xct_parse_fields(s, (if mode.is_none() { al_wrap((i + 1)) } else { al_wrap((i + 2)) }), mode, None)
}

/// Index just past the decimal digit run of s starting at i.
pub fn xct_digits_end(s: String, i: i64) -> i64 {
    if ((i < s.len()) && (al_at(s, i) >= 48) && (al_at(s, i) <= 57)) {
        xct_digits_end(s, al_wrap((i + 1)))
    } else {
        i
    }
}

/// Decimal value of the digits s[i..e).
pub fn xct_digits_val(s: String, i: i64, e: i64, acc: i64) -> i64 {
    if (i >= e) {
        acc
    } else {
        xct_digits_val(s, al_wrap((i + 1)), e, al_wrap((al_wrap((acc * 10)) + al_wrap((al_at(s, i) - 48)))))
    }
}

/// Field-list loop of xct-parse-struct (fields accumulated in reverse).
pub fn xct_parse_fields(s: String, i: i64, mode: Val, acc: Vec<Val>) -> Val {
    let c_p = al_eq(mode, sym("c"));
    let raw_p = al_eq(mode, true);
    if (i >= s.len()) {
        sym("bad")
    } else if (al_at(s, i) == 93) {
        cons(vec![mode, reverse(acc)], al_wrap((i + 1)))
    } else if (al_at(s, i) == 46) {
        xct_parse_fields(s, al_wrap((i + 1)), mode, acc)
    } else if ((al_at(s, i) >= 48) && (al_at(s, i) <= 57)) {
        let e = xct_digits_end(s, i);
        if (al_wrap((e - i)) > 6) {
            sym("bad")
        } else {
            xct_parse_fields(s, e, mode, cons(xct_digits_val(s, i, e, 0), acc))
        }
    } else if ((!al_truthy(&(raw_p))) &&
        al_truthy(&(xct_struct_open_p(s, i))) &&
        ((!al_truthy(&(c_p))) || (al_at(s, i) == 99))) {
        let r = xct_parse_struct(s, i);
        if pairp(r) {
            xct_parse_fields(s, tail(r), mode, cons(head(r), acc))
        } else {
            sym("bad")
        }
    } else if al_truthy(&(xav_list_any_p(
        (|b: i64| -> bool {
            (b == al_at(s, i))
        }),
        (if al_truthy(&(c_p)) { vec![112, 120, 98, 66] } else { (if al_truthy(&(raw_p)) { vec![112, 120] } else { vec![112, 120, 80, 115, 83, 118, 86, 110] }) })
    ))) {
        xct_parse_fields(s, al_wrap((i + 1)), mode, cons((&s[i..al_wrap((i + 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc))
    } else {
        sym("bad")
    }
}

/// True when the function name matches the requested name exactly or after a module "/" prefix.
pub fn xct_name_match_p(fname: String, want: String) -> bool {
    (if (fname == want) { true } else { xav_str_ends_with_p(fname, concat("/", want)) })
}

/// Kind of an AIR parameter form: "raw" for unboxed scalars, "fix", "str", "i64vec", or "val" when unknown.
pub fn xct_param_kind(p: Val) -> String {
    let ty = (if (pairp(p) && pairp(tail(p))) { xav_air_type_str(nth(1, p)) } else { "val" });
    let fs = (if (pairp(p) && pairp(tail(p)) && pairp(tail(tail(p)))) { nth(2, p) } else { None });
    if (!(ty == "val")) {
        "raw"
    } else if al_truthy(&(xct_facts_has_p(fs, "fix"))) {
        "fix"
    } else if al_truthy(&(xct_facts_kind_p(fs, "string"))) {
        "str"
    } else if (al_truthy(&(xct_facts_kind_p(fs, "i64-vec"))) ||
        al_truthy(&(xct_facts_kind_p(fs, "i32-vec"))) ||
        al_truthy(&(xct_facts_kind_p(fs, "u8-vec")))) {
        "i64vec"
    } else {
        "val"
    }
}

/// True when an AIR facts list contains the bare fact key.
pub fn xct_facts_has_p(fs: Val, key: String) -> bool {
    if pairp(fs) {
        xav_list_any_p(
            (|f| -> bool {
                (xav_air_id(f) == key)
            }),
            fs
        )
    } else {
        None
    }
}

/// True when an AIR facts list contains (kind k).
pub fn xct_facts_kind_p(fs: Val, k: String) -> bool {
    if pairp(fs) {
        xav_list_any_p(
            (|f| -> bool {
                (
                    pairp(f) &&
                    ((xav_air_id(head(f)) == "kind") && (pairp(tail(f)) && (xav_air_id(nth(1, f)) == k)))
                )
            }),
            fs
        )
    } else {
        None
    }
}

/// Maps keyed by registers, stack offsets, parameter indices or instruction indices.
pub type XctAmap = HashMap<Val, Val>;

/// Initial abstract argument i of the entry function: (values c av). Secret pointers keep a public address and
/// length but secret content; secret scalars and unknown-kind values are fully secret.
pub fn xct_entry_arg(c: XaiCfgMap, kind: Val, i: i64, secret: bool) -> Val {
    xct_entry_av(c, kind, concat("arg", i.to_string()), secret)
}

/// Initial abstract value of an entry value of the given kind rooted at region id: (values c av). A struct spec
/// (list raw-p fields) builds a field-tracked region whose header, length and type-symbol words are public.
pub fn xct_entry_av(c: XaiCfgMap, kind: Val, id: String, secret: bool) -> Val {
    if pairp(kind) {
        xct_entry_struct(c, kind, id)
    } else if (kind == "raw") {
        (c, (if al_truthy(&(secret)) { xct_sec() } else { xct_pub() }))
    } else if (kind == "fix") {
        (c, xct_mk(secret, 7, 0, None, None, None, None))
    } else if (kind == "str") {
        (xct_rg_put(c, id, None, secret, None, "str"), xct_ptr_av(id, "str"))
    } else if (kind == "i64vec") {
        (xct_rg_put(c, id, None, secret, None, "i64vec"), xct_ptr_av(id, "i64vec"))
    } else if (kind == "i64fix") {
        (xct_rg_put(c, id, None, secret, true, "i64vec"), xct_ptr_av(id, "i64vec"))
    } else if (kind == "rawbuf-s") {
        (xct_rg_put(c, id, true, true, None, "obj"), xct_with_po(xct_mk(None, 0, 0, None, None, map_put(HashMap::new(), id, true), None), 0))
    } else if (kind == "rawbuf-p") {
        (xct_rg_put(c, id, None, None, None, "obj"), xct_with_po(xct_mk(None, 0, 0, None, None, map_put(HashMap::new(), id, true), None), 0))
    } else {
        (xct_rg_put(c, id, secret, secret, None, "obj"), xct_mk(secret, 0, 0, None, None, map_put(HashMap::new(), id, true), None))
    }
}

/// Entry struct region id for spec (list mode fields): mode `'c` builds a raw C-ABI struct (`xct-entry-c-struct`),
/// mode `t` builds a raw Alien struct, and mode `nil` builds a boxed Alien struct.
pub fn xct_entry_struct(c: XaiCfgMap, spec: Val, id: String) -> Val {
    if al_eq(nth(0, spec), sym("c")) {
        xct_entry_c_struct(c, nth(1, spec), id)
    } else {
        let raw_p = nth(0, spec);
        let n = xav_list_len(nth(1, spec));
        let hdr = if al_truthy(&(raw_p)) {
            (al_wrap((al_wrap((16 + al_wrap((8 * n)))) << 8)) | 152)
        } else {
            (al_wrap((al_wrap((24 + al_wrap((8 * n)))) << 8)) | 104)
        };
        let m0 = map_put(map_put(HashMap::new(), 0, xct_const(hdr)), 8, (if al_truthy(&(raw_p)) { xct_ptr_av("const", "obj") } else { xct_const(al_wrap((n + 1))) }));
        let m1 = (if al_truthy(&(raw_p)) { m0 } else { map_put(m0, 16, xct_ptr_av("const", "obj")) });
        let (c2, m) = xct_entry_fields(c, nth(1, spec), id, raw_p, (if al_truthy(&(raw_p)) { 16 } else { 24 }), 0, m1);
        (xct_fld_init(map_put(xct_rg_put(c2, id, None, true, None, "obj"), "sspec", true), id, m), xct_with_po(xct_mk(None, 2, 5, None, None, map_put(HashMap::new(), id, true), None), 5))
    }
}

/// Build the slots of the struct fields from byte offset off: (values c slots).
pub fn xct_entry_fields(c: XaiCfgMap, fs: Vec<Val>, id: String, raw_p: bool, off: i64, k: i64, m: XctAmap) -> Val {
    if fs.is_none() {
        (c, m)
    } else {
        let (c2, v) = xct_entry_field(c, head(fs), concat(id, ".", k.to_string()), raw_p);
        xct_entry_fields(c2, tail(fs), id, raw_p, al_wrap((off + 8)), al_wrap((k + 1)), map_put(m, off, v))
    }
}

/// Abstract value of one struct field spec (raw fields are untagged i64 words in fixnum range, boxed scalars tagged
/// fixnums): (values c av).
pub fn xct_entry_field(c: XaiCfgMap, f: Val, id: String, raw_p: bool) -> Val {
    if pairp(f) {
        xct_entry_struct(c, f, id)
    } else if numberp(f) {
        (c, (if al_truthy(&(raw_p)) { xct_const(f) } else { xct_hconst_int(f) }))
    } else if (f == "p") {
        (c, if al_truthy(&(raw_p)) {
            xct_mk(None, 0, 0, None, true, None, None)
        } else {
            xct_fixnum_av(None)
        })
    } else if (f == "x") {
        (c, if al_truthy(&(raw_p)) {
            xct_mk(true, 0, 0, None, true, None, None)
        } else {
            xct_fixnum_av(true)
        })
    } else if (f == "P") {
        xct_entry_av(c, "val", id, None)
    } else if (f == "n") {
        xct_entry_av(c, "i64fix", id, true)
    } else {
        xct_entry_av(c, (if ((f == "s") || (f == "S")) { "str" } else { "i64vec" }), id, ((f == "s") || (f == "v")))
    }
}

/// Build the entry argument list for parameter kinds against the secret index list: (values c avs).
pub fn xct_entry_args_loop(c: XaiCfgMap, kinds: XaiStrList, i: i64, idxs: Vec<Val>, ovr: XctAmap, acc: Vec<Val>) -> Val {
    if kinds.is_none() {
        (c, reverse(acc))
    } else {
        let (c2, av) = xct_entry_arg(c, al_map_get_or(ovr, i, head(kinds)), i, xav_list_any_p(
    (|j| -> bool {
        (j == i)
    }),
    idxs
));
        xct_entry_args_loop(c2, tail(kinds), al_wrap((i + 1)), idxs, ovr, cons(av, acc))
    }
}

/// Fresh analysis context map shared by both levels.
pub fn xct_new_ctx(declass: Vec<Val>) -> XaiCfgMap {
    let c = HashMap::new();
    let c_2 = map_put(c, "store", HashMap::new());
    let c_3 = map_put(c_2, "sver", 0);
    let c_4 = map_put(c_3, "viol", None);
    let c_5 = map_put(c_4, "vseen", HashMap::new());
    let c_6 = map_put(c_5, "check", None);
    let c_7 = map_put(c_6, "memo", HashMap::new());
    let c_8 = map_put(c_7, "rdone", HashMap::new());
    let c_9 = map_put(c_8, "inprog", HashMap::new());
    let c_10 = map_put(c_9, "nctx", HashMap::new());
    let c_11 = map_put(c_10, "mchg", None);
    let c_12 = map_put(c_11, "dhdr", HashMap::new());
    let c_13 = map_put(c_12, "fld", HashMap::new());
    map_put(c_13, "declass", xav_build_set_loop(declass, HashMap::new()))
}

/// True when fname is named by a --ct-declassify entry (exact or module-suffix match).
pub fn xct_declass_p(c: XaiCfgMap, fname: String) -> bool {
    xav_list_any_p(
        (|d: String| -> bool {
            xct_name_match_p(fname, d)
        }),
        map_keys(c.get("declass"))
    )
}

/// Parse the instruction forms of a block body into (values ok insts term err), the last form being the terminator.
pub fn xct_parse_body(forms: Val, acc: Vec<Val>) -> Val {
    if forms.is_none() {
        (None, None, None, "block has no terminator")
    } else if (!pairp(forms)) {
        (None, None, None, "malformed block body")
    } else if (pairp(head(forms)) && (xav_air_id(head(head(forms))) == "attrs")) {
        xct_parse_body(tail(forms), acc)
    } else {
        let (ok, p, err) = xav_air_parse_inst(head(forms));
        if ok.is_none() {
            (None, None, None, err)
        } else if tail(forms).is_none() {
            if al_truthy(&(xav_air_term_op_p(nth(1, p)))) {
                (true, reverse(acc), p, None)
            } else {
                (None, None, None, "block does not end in a terminator")
            }
        } else {
            xct_parse_body(tail(forms), cons(p, acc))
        }
    }
}

/// Parse one (block name (params) body...) form into (vec name param-names insts term) or an error string.
pub fn xct_parse_block(b: Val) -> Val {
    if (!(pairp(b) && (xav_air_id(head(b)) == "block") && (xav_list_len(b) >= 4))) {
        "malformed AIR block"
    } else {
        let (okp, ps, errp) = xav_air_parse_params_loop(nth(2, b), None);
        if okp.is_none() {
            errp
        } else {
            let (ok, insts, term, err) = xct_parse_body(tail(tail(tail(b))), None);
            if ok.is_none() {
                concat("block ", (nth(1, b)).to_string(), ": ", err)
            } else {
                vec![xav_air_id(nth(1, b)), xct_cars(ps, None), insts, term]
            }
        }
    }
}

/// Parse a (func name (params) -> (rets) [attrs] blocks...) form into (vec name params blocks blkmap) or an error.
pub fn xct_parse_func(f: Val) -> Val {
    let bforms = xav_list_fold(
        (|acc: Vec<Val>, x| -> Vec<Val> {
            if (pairp(x) && (xav_air_id(head(x)) == "block")) {
                cons(x, acc)
            } else {
                acc
            }
        }),
        None,
        tail(tail(tail(f)))
    );
    xct_parse_blocks_loop(reverse(bforms), None, HashMap::new(), xav_air_id(nth(1, f)), nth(2, f))
}

/// Parse block forms in order into a function record.
pub fn xct_parse_blocks_loop(bs: Vec<Val>, acc: Vec<Val>, bm: XaiCfgMap, name: String, params: Val) -> Val {
    if bs.is_none() {
        if acc.is_none() {
            concat(name, ": function has no blocks")
        } else if al_truthy(&(xct_ssa_err(reverse(acc)))) {
            concat(name, ": ", xct_ssa_err(reverse(acc)))
        } else {
            vec![name, params, reverse(acc), bm]
        }
    } else {
        let b = xct_parse_block(head(bs));
        if stringp(b) {
            concat(name, ": ", b)
        } else {
            xct_parse_blocks_loop(tail(bs), cons(b, acc), map_put(bm, al_at(b, 0), b), name, params)
        }
    }
}

/// SSA precondition of the persistent identity map: every block parameter and instruction destination is defined
/// once, and no name contains "@" or ":" (reserved for synthesized "root@+k" identities and map key prefixes).
/// Returns the first error string, or nil.
pub fn xct_ssa_err(blocks: Vec<Val>) -> Val {
    xct_ssa_names_err(xav_list_fold(
        (|acc: Vec<Val>, b| -> Vec<Val> {
            xav_list_fold(
                (|l: Vec<Val>, ins| -> Vec<Val> {
                    append(xct_cars(nth(0, ins), None), l)
                }),
                append(al_at(b, 1), acc),
                al_at(b, 2)
            )
        }),
        None,
        blocks
    ), HashMap::new())
}

/// First duplicate or reserved-character name of names (seen holds the names already defined), or nil.
pub fn xct_ssa_names_err(names: Vec<Val>, seen: XctAmap) -> Val {
    if names.is_none() {
        None
    } else {
        let nm = head(names).to_string();
        if seen.contains_key(nm) {
            concat("duplicate SSA definition of '", nm, "' (CT check needs SSA)")
        } else if ((string_find(nm, "@", 0) >= 0) || (string_find(nm, ":", 0) >= 0)) {
            concat("value name '", nm, "' contains a reserved character (@ or :)")
        } else {
            xct_ssa_names_err(tail(names), map_put(seen, nm, true))
        }
    }
}

/// Index the funcs of an (air-module ...) form by name: (values ok fns-map ordered-names err).
pub fn xct_index_funcs(forms: Val, m: XaiCfgMap, names: Vec<Val>) -> Val {
    if forms.is_none() {
        (true, m, reverse(names), None)
    } else if (!pairp(forms)) {
        (None, None, None, "malformed AIR module")
    } else if (pairp(head(forms)) &&
        (xav_air_id(head(head(forms))) == "func") &&
        (xav_list_len(head(forms)) >= 3)) {
        let nm = xav_air_id(nth(1, head(forms)));
        xct_index_funcs(tail(forms), map_put(m, nm, head(forms)), cons(nm, names))
    } else {
        xct_index_funcs(tail(forms), m, names)
    }
}

/// Resolve a requested function name against the ordered names: (values name-or-nil err).
pub fn xct_resolve_name(names: Vec<Val>, want: String) -> Val {
    let hits = xav_list_fold(
        (|acc: Vec<Val>, n| -> Vec<Val> {
            if al_truthy(&(xct_name_match_p(n, want))) {
                cons(n, acc)
            } else {
                acc
            }
        }),
        None,
        names
    );
    if hits.is_none() {
        (None, concat("function not found: ", want))
    } else if al_truthy(&(xav_list_any_p(
        (|n| -> bool {
            (n == want)
        }),
        hits
    ))) {
        (want, None)
    } else if tail(hits).is_none() {
        (head(hits), None)
    } else {
        (None, concat("ambiguous function name ", want, ": ", hits.to_string()))
    }
}

/// Abstract value of an operand in the current block: SSA names read the value map (nil = not yet computed).
pub fn xct_opnd(c: XaiCfgMap, x: Val) -> Val {
    if symbolp(x) {
        if (x.is_none() || al_eq(x, true)) {
            xct_ptr_av("const", "obj")
        } else {
            xct_tag0_refine(c, x.to_string(), c.get("vals").get(x.to_string()))
        }
    } else if (pairp(x) && (xav_air_id(head(x)) == "i") && pairp(tail(x))) {
        xct_const(nth(1, x))
    } else if (pairp(x) && (xav_air_id(head(x)) == "f")) {
        xct_pub()
    } else if numberp(x) {
        xct_const(x)
    } else {
        xct_pub()
    }
}

/// Value of SSA name n refined by dominating "t0:n" (tag-0 fixnum word), "fx:n" (0 <= n < 2^60), and "ub:n"
/// (0 <= n < 2^16) branch facts for public pure scalars. Secret values and pointers are never narrowed by range facts.
pub fn xct_tag0_refine(c: XaiCfgMap, n: String, v: Val) -> Val {
    if v.is_none() {
        v
    } else {
        let f = c.get("facts");
        let vn = al_map_get_or(c.get("loc"), n, n);
        let v1 = if f.contains_key(concat("t0:", n)) {
            {
                let r = xct_mk(xct_s(v), (xct_kz(v) | 7), (xct_ko(v) & 65528), xct_hz(v), xct_fx(v), xct_rs(v), xct_so(v));
                xct_with_po((if al_truthy(&(xct_nn(v))) { xct_with_nn(r) } else { r }), xct_po(v))
            }
        } else {
            v
        };
        let v2 = if ((!al_truthy(&(xct_s(v1)))) &&
                al_truthy(&(xct_scalar_p(v1))) &&
                (f.contains_key(concat("fx:", n)) || f.contains_key(concat("fx:", vn)))) {
            xct_with_nn(map_put(v1, 4, true))
        } else {
            v1
        };
        if ((!al_truthy(&(xct_s(v2)))) &&
            al_truthy(&(xct_nn(v2))) &&
            al_truthy(&(xct_scalar_p(v2))) &&
            (f.contains_key(concat("ub:", n)) || f.contains_key(concat("ub:", vn)))) {
            xct_with_nn(xct_mk(None, xct_kz(v2), xct_ko(v2), true, true, None, None))
        } else {
            v2
        }
    }
}

/// Identity of an operand: its block-local alias (an "al:" cdefs entry valid only under this block's abstract state),
/// else its SSA-wide alias recorded by xct-loc-alias, else its own name.
pub fn xct_vn(c: XaiCfgMap, x: Val) -> Val {
    if (symbolp(x) && (!x.is_none()) && (!(al_eq(x, true)))) {
        al_map_get_or(c.get("cdefs"), concat("al:", x.to_string()), al_map_get_or(c.get("loc"), x.to_string(), x.to_string()))
    } else {
        None
    }
}

/// True when operand x's identity is block-local (derived from the current abstract state, not from SSA structure).
pub fn xct_vn_local_p(c: XaiCfgMap, x: Val) -> bool {
    (symbolp(x) && ((!x.is_none()) && c.get("cdefs").contains_key(concat("al:", x.to_string()))))
}

/// Join av into SSA value name, flagging a change.
pub fn xct_def(c: XaiCfgMap, name: String, av: Val) -> XaiCfgMap {
    let old = c.get("vals").get(name);
    let nv = xct_join(old, av);
    if ((!old.is_none()) && al_truthy(&(xct_same_p(old, nv)))) {
        c
    } else {
        map_put(map_put(c, "vals", map_put(c.get("vals"), name, nv)), "chg", true)
    }
}

/// Define every destination of an instruction with the same abstract value.
pub fn xct_def_dsts(c: XaiCfgMap, dsts: Vec<Val>, av: Val) -> XaiCfgMap {
    if (dsts.is_none() || av.is_none()) {
        c
    } else {
        xct_def_dsts(xct_def(c, head(head(dsts)), av), tail(dsts), av)
    }
}

/// Record an identity fact name == vn: SSA-wide in "loc" (it persists across blocks and fixpoint passes, so it may
/// only follow from SSA structure), or block-local in "cdefs" when local-p (it depends on the current abstract state).
pub fn xct_loc_alias(c: XaiCfgMap, name: String, vn: Val, local_p: bool) -> XaiCfgMap {
    if vn.is_none() {
        c
    } else if al_truthy(&(local_p)) {
        map_put(c, "cdefs", map_put(c.get("cdefs"), concat("al:", name), vn))
    } else {
        map_put(c, "loc", map_put(c.get("loc"), name, vn))
    }
}

/// Location string for violation messages.
pub fn xct_where(c: XaiCfgMap) -> String {
    concat("[A] ", c.get("fn"), ": block ", c.get("blk"))
}

/// True when all operand values are computed.
pub fn xct_all_p(avs: Vec<Val>) -> bool {
    xav_list_all_p(
        (|v| -> bool {
            (!v.is_none())
        }),
        avs
    )
}

/// Operand values of a list of operand forms.
pub fn xct_opnds(c: XaiCfgMap, xs: Vec<Val>) -> Vec<Val> {
    reverse(
        xav_list_fold(
            (|acc: Vec<Val>, x| -> Vec<Val> {
                cons(xct_opnd(c, x), acc)
            }),
            None,
            xs
        )
    )
}

/// The cars of a list of pairs, in order.
pub fn xct_cars(xs: Vec<Val>, acc: Vec<Val>) -> Vec<Val> {
    if xs.is_none() {
        reverse(acc)
    } else {
        xct_cars(tail(xs), cons(head(head(xs)), acc))
    }
}

/// Last element of a list (nil when empty).
pub fn xct_last(xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if tail(xs).is_none() {
        head(xs)
    } else {
        xct_last(tail(xs))
    }
}

/// The integer of an (i N) operand, or nil.
pub fn xct_imm(x: Val) -> Val {
    if (pairp(x) &&
        (xav_air_id(head(x)) == "i") &&
        pairp(tail(x)) &&
        al_truthy(&(xct_fix_p(nth(1, x))))) {
        nth(1, x)
    } else {
        None
    }
}

/// The type name of a (type T) operand, or "i64".
pub fn xct_type_of(x: Val) -> String {
    if (pairp(x) && (xav_air_id(head(x)) == "type") && pairp(tail(x))) {
        xav_air_type_str(nth(1, x))
    } else {
        "i64"
    }
}

/// Loaded value for type ty with region taint s and content range flag fx. Signed sub-64-bit loads (i8/i16/i32)
/// sign-extend into 64-bit registers (fx = t, no hz/nn); f32/f64 loads carry arbitrary float bits (no zext/fx).
pub fn xct_loaded(ty: String, s: Val, fx: Val) -> Val {
    let w = xct_ty_width(ty);
    if ((ty == "val") || (ty == "ptr")) {
        xct_mk(s, 0, 0, None, None, xct_unk_rs(), None)
    } else if ((ty == "f32") || (ty == "f64")) {
        xct_mk(s, 0, 0, None, None, None, None)
    } else if ((ty == "i8") || (ty == "i16") || (ty == "i32")) {
        xct_mk(s, 0, 0, None, true, None, None)
    } else if (w < 64) {
        xct_zext(xct_mk(s, 0, 0, None, None, None, None), w)
    } else if ((ty == "i64") || (ty == "u64")) {
        xct_mk(s, 0, 0, None, fx, None, None)
    } else {
        xct_mk(s, 0, 0, None, None, None, None)
    }
}

/// Operand forms of a memory op as (base idx scale disp val) following xa_irv_air.aln: l.load* / l.store* are
/// ((type T) base off [val]) with off an immediate or a dynamic SSA offset, l.loadx is ((type T) base idx scale
/// [disp]), l.storex is ((type T) base idx scale [disp] val) and l.store.wb is ([(type val)] base off val).
pub fn xct_mem_shape(op: String, args: Vec<Val>) -> Vec<Val> {
    let typed = (pairp(head(args)) && (xav_air_id(head(head(args))) == "type"));
    let rem = (if ((op == "l.store.wb") && (!al_truthy(&(typed)))) { args } else { tail(args) });
    let n = xav_list_len(rem);
    if (op == "l.loadx") {
        vec![nth(0, rem), nth(1, rem), nth(2, rem), nth(3, rem), None]
    } else if (op == "l.storex") {
        vec![
            nth(0, rem),
            nth(1, rem),
            nth(2, rem),
            (if (n > 4) { nth(3, rem) } else { None }),
            nth(al_wrap((n - 1)), rem)
        ]
    } else {
        vec![nth(0, rem), None, None, nth(1, rem), nth(2, rem)]
    }
}

/// Displacement of a memory operand: 0 when absent, the immediate, or nil for a dynamic offset (unknown position).
pub fn xct_disp_of(x: Val) -> Val {
    if x.is_none() {
        0
    } else if al_truthy(&(xct_imm(x))) {
        xct_imm(x)
    } else {
        None
    }
}

/// Abstract value of a memory op's dynamic offset/displacement operand (public constant when absent or immediate).
pub fn xct_disp_av(c: XaiCfgMap, x: Val) -> Val {
    if (x.is_none() || al_truthy(&(xct_imm(x)))) {
        xct_const(0)
    } else {
        xct_opnd(c, x)
    }
}

/// Address sink checks shared by loads and stores: secret base, index or dynamic offset leak the address.
pub fn xct_addr_check(c: XaiCfgMap, op: String, base: Val, idx: Val, dav: Val) -> XaiCfgMap {
    let c1 = if al_truthy(&(xct_s(base))) {
        xct_viol(c, concat(xct_where(c), ": secret base address in ", op))
    } else {
        c
    };
    let c2 = if al_truthy(&(xct_s(idx))) {
        xct_viol(c1, concat(xct_where(c), ": secret index in ", op, " (secret table lookup)"))
    } else {
        c1
    };
    if al_truthy(&(xct_s(dav))) {
        xct_viol(c2, concat(xct_where(c), ": secret address offset in ", op, " (secret table lookup)"))
    } else {
        c2
    }
}

/// Known fixnum byte scale of l.loadx/l.storex (immediate or fully-known constant SSA value), or nil when dynamic.
pub fn xct_idx_scale(sc_op: Val, scav: Val) -> Val {
    let ki = xct_imm(sc_op);
    if (!ki.is_none()) {
        ki
    } else if ((!scav.is_none()) && al_truthy(&(xct_known_p(scav)))) {
        xct_ko(scav)
    } else {
        None
    }
}

/// True when non-negative index idx (proven by nn0) scaled by byte multiplier sc cannot wrap signed 64-bit arithmetic:
/// scale 0 or 1 never wraps; larger positive scales require a pure scalar with a proven upper bound below 2^63 / sc.
pub fn xct_scaled_idx_nn_p(idx: Val, nn0: bool, sc: Val) -> bool {
    if ((!al_truthy(&(nn0))) || (!al_truthy(&(fixnump(sc)))) || (sc < 0)) {
        None
    } else if (sc <= 1) {
        true
    } else if (!al_truthy(&(xct_scalar_p(idx)))) {
        None
    } else if (al_truthy(&(xct_hz(idx))) && (sc <= 65536)) {
        true
    } else if (al_truthy(&(xct_sm(idx))) && (sc <= 32)) {
        true
    } else if (al_truthy(&(xct_fx(idx))) && (sc <= 8)) {
        true
    } else {
        None
    }
}

/// Transfer and sink checks for l.load / l.loadx and their ordered variants.
pub fn xct_eval_load(c: XaiCfgMap, op: String, dsts: Vec<Val>, args: Vec<Val>) -> Val {
    let sh = xct_mem_shape(op, args);
    let indexed = (op == "l.loadx");
    let ty = xct_type_of(nth(0, args));
    let base = xct_opnd(c, nth(0, sh));
    let idx = (if al_truthy(&(indexed)) { xct_opnd(c, nth(1, sh)) } else { xct_const(0) });
    let scav = (if al_truthy(&(indexed)) { xct_opnd(c, nth(2, sh)) } else { xct_const(1) });
    let dav = xct_disp_av(c, nth(3, sh));
    if (!(al_truthy(&(xct_all_p(vec![base, idx, scav, dav]))))) {
        c
    } else {
        let c2a = xct_addr_check(c, op, base, idx, dav);
        let c2 = if (al_truthy(&(indexed)) && al_truthy(&(xct_s(scav)))) {
            xct_viol(c2a, concat(xct_where(c2a), ": secret scale in ", op, " (secret table lookup)"))
        } else {
            c2a
        };
        let idx_nn = if al_truthy(&(indexed)) {
            xct_scaled_idx_nn_p(idx, xct_idx_nn_p(c, nth(1, sh), idx), xct_idx_scale(nth(2, sh), scav))
        } else {
            None
        };
        let orel = xct_orel_w(xct_objrel(base, xct_disp_of(nth(3, sh)), indexed, idx_nn), (al_wrap((xct_ty_width(ty) + 7)) >> 3));
        let (s, fx) = xct_rg_read_word(c2, xct_base_ids(base), orel, (if al_truthy(&(indexed)) { 0 } else { (al_wrap((xct_ty_width(ty) + 7)) >> 3) }));
        let v = xct_loaded(ty, s, fx);
        let fv = if (al_truthy(&(indexed)) || (!al_truthy(&(xct_word_ty_p(ty))))) {
            None
        } else {
            xct_fld_load(c2, xct_base_ids(base), orel, 8)
        };
        xct_def_dsts(c2, dsts, (if (!fv.is_none()) { fv } else { (if ((!al_truthy(&(indexed))) &&
            ((ty == "i64") || (ty == "u64")) &&
            al_truthy(&(xct_meta_load_p(c2, base, orel, 8)))) { xct_meta_av(v, orel) } else { v }) }))
    }
}

/// True for the integer and pointer word types whose loads may read an exact field slot back.
pub fn xct_word_ty_p(ty: String) -> bool {
    ((ty == "i64") || ((ty == "u64") || ((ty == "val") || (ty == "ptr"))))
}

/// True when an index operand (or its block-local alias) is proven non-negative by its value or a dominating bounds check.
pub fn xct_idx_nn_p(c: XaiCfgMap, x: Val, idx: Val) -> bool {
    let vn = xct_vn(c, x);
    al_or(
        xct_nn(idx),
        || if (symbolp(x) && (!x.is_none()) && c.get("facts").contains_key(x.to_string())) {
            true
        } else {
            if (!vn.is_none()) {
                (if c.get("facts").contains_key(vn) { true } else { xct_off_nn_p(c, vn) })
            } else {
                None
            }
        }
    )
}

/// Transfer and sink checks for l.store / l.storex / l.store.wb and ordered variants.
pub fn xct_eval_store(c: XaiCfgMap, op: String, args: Vec<Val>) -> Val {
    let sh = xct_mem_shape(op, args);
    let indexed = (op == "l.storex");
    let ty = (if (op == "l.store.wb") { "val" } else { xct_type_of(nth(0, args)) });
    let base = xct_opnd(c, nth(0, sh));
    let idx = (if al_truthy(&(indexed)) { xct_opnd(c, nth(1, sh)) } else { xct_const(0) });
    let scav = (if al_truthy(&(indexed)) { xct_opnd(c, nth(2, sh)) } else { xct_const(1) });
    let dav = xct_disp_av(c, nth(3, sh));
    let val = (if (nth(4, sh)).is_none() { None } else { xct_opnd(c, nth(4, sh)) });
    if (nth(4, sh)).is_none() {
        xct_viol(c, concat(xct_where(c), ": malformed ", op, " (no stored value)"))
    } else if (!(al_truthy(&(xct_all_p(vec![base, idx, scav, dav, val]))))) {
        c
    } else {
        let c2a = xct_addr_check(c, op, base, idx, dav);
        let c2 = if (al_truthy(&(indexed)) && al_truthy(&(xct_s(scav)))) {
            xct_viol(c2a, concat(xct_where(c2a), ": secret scale in ", op, " (secret table lookup)"))
        } else {
            c2a
        };
        let fx = (if (ty == "i64") { xct_fx(val) } else { None });
        let w = (al_wrap((xct_ty_width(ty) + 7)) >> 3);
        let idx_nn = if al_truthy(&(indexed)) {
            xct_scaled_idx_nn_p(idx, xct_idx_nn_p(c, nth(1, sh), idx), xct_idx_scale(nth(2, sh), scav))
        } else {
            None
        };
        let orel = xct_orel_w(xct_objrel(base, xct_disp_of(nth(3, sh)), indexed, idx_nn), w);
        xct_heap_store(c2, xct_base_ids(base), orel, (if (al_truthy(&(indexed)) || (!al_truthy(&(xct_word_ty_p(ty))))) { 0 } else { w }), val, xct_store_taint(c2, val), fx)
    }
}

/// True when v is secret or a pointer to anything secret: the taint of the data a store exposes, which the thread
/// control block sinks check (a frame address is public there only as the multi-value marker, xcb-tc-store-check).
pub fn xct_reach_taint(c: XaiCfgMap, v: Val) -> bool {
    if (!xct_s(v).is_none()) {
        true
    } else {
        (if (!xct_rs(v).is_none()) { xct_reach_secret_p(c, v) } else { None })
    }
}

/// Taint a store joins into the target regions: xct-reach-taint, or secret for a stack address or a pointer that may
/// reach the thread control block (pointees of stored pointers are not tracked, and a partial, indexed or raw reload
/// drops a frame offset or the "tcb" attribution, after which xor with another pointer re-attributes it, so loads and
/// stores through the reloaded pointer must stay secret; compiled code stores neither into the heap or a global).
pub fn xct_store_taint(c: XaiCfgMap, v: Val) -> bool {
    al_or(
        xct_reach_taint(c, v),
        || ((!xct_so(v).is_none()) || ((!xct_rs(v).is_none()) && xct_rs(v).contains_key("tcb")))
    )
}

/// Shift transfer: 64-bit constants (count reduced mod 64 per AIR/ISA semantics) keep known bits and the
/// block-local shl/sar identity, plus non-wrapping public pure-scalar shl-3 metadata for UB back-propagation.
/// Narrow results can sign-extend, so keep only their taint. Secret variable counts remain sinks.
pub fn xct_eval_shift(c: XaiCfgMap, op: String, dst: String, args: Vec<Val>) -> Val {
    let a = xct_opnd(c, nth(0, args));
    let ki = xct_imm(nth(1, args));
    let k = (if ki.is_none() { None } else { (ki & 63) });
    let cnt = xct_opnd(c, nth(1, args));
    let narrow = (xct_ty_width(al_map_get_or(c.get("tys"), dst, "i64")) < 64);
    if (!(al_truthy(&(xct_all_p(vec![a, cnt]))))) {
        c
    } else if k.is_none() {
        let r0 = xct_data(vec![a, cnt]);
        let r = if ((!al_truthy(&(narrow))) && (op == "l.sar") && al_truthy(&(xct_fx(a)))) {
            map_put(r0, 4, true)
        } else {
            r0
        };
        xct_def(if al_truthy(&(xct_s(cnt))) {
            xct_viol(c, concat(xct_where(c), ": secret variable shift count in ", op))
        } else {
            c
        }, dst, r)
    } else if al_truthy(&(narrow)) {
        xct_def(c, dst, xct_data(vec![a, cnt]))
    } else if (op == "l.shl") {
        let x0 = nth(0, args);
        let c1 = if ((k == 3) && al_truthy(&(xct_fx(a)))) {
            map_put(c, "cdefs", map_put(c.get("cdefs"), concat("sh3:", dst), xct_vn(c, x0)))
        } else {
            c
        };
        let c2 = if ((k == 3) &&
                symbolp(x0) &&
                (!x0.is_none()) &&
                (!(al_eq(x0, true))) &&
                (!al_truthy(&(xct_s(a)))) &&
                al_truthy(&(xct_scalar_p(a))) &&
                al_truthy(&(xct_nn(a))) &&
                al_truthy(&(xct_fx(a)))) {
            map_put(c1, "cdefs", map_put(c1.get("cdefs"), concat("sh3u:", dst), vec![x0.to_string(), xct_vn(c, x0)]))
        } else {
            c1
        };
        xct_def(c2, dst, xct_shl_k(a, k))
    } else {
        let src = xct_vn(c, nth(0, args));
        let orig = if ((op == "l.sar") && (k == 3) && (!src.is_none())) {
            c.get("cdefs").get(concat("sh3:", src))
        } else {
            None
        };
        let c1 = (if orig.is_none() { c } else { xct_loc_alias(c, dst, orig, true) });
        xct_def(c1, dst, xct_shr_k(a, k, (op == "l.sar")))
    }
}

/// Abstract sum a + b for 64-bit pure scalars, non-negative when one operand (or its block-local alias) is non-negative
/// and below a constant (a "ub:" branch fact) and the other is a known constant below 2^16: their sum cannot wrap.
pub fn xct_add_nn(c: XaiCfgMap, xa: Val, a: Val, xb: Val, b: Val) -> Val {
    let r = xct_addsub(a, b, None);
    let ub_p = (|x, v| -> bool {
        let vn = xct_vn(c, x);
        if al_truthy(&(xct_nn(v))) {
            (
                (!al_truthy(&(xct_s(v)))) &&
                (
                    (symbolp(x) && ((!x.is_none()) && c.get("facts").contains_key(concat("ub:", x.to_string())))) ||
                    ((!vn.is_none()) && c.get("facts").contains_key(concat("ub:", vn)))
                )
            )
        } else {
            None
        }
    });
    if (al_truthy(&(xct_scalar_p(a))) &&
        al_truthy(&(xct_scalar_p(b))) &&
        ((al_truthy(&(ub_p(xa, a))) && al_truthy(&(xct_known_p(b))) && al_truthy(&(xct_nn(b)))) ||
            (al_truthy(&(ub_p(xb, b))) && al_truthy(&(xct_known_p(a))) && al_truthy(&(xct_nn(a)))))) {
        xct_with_nn(r)
    } else {
        r
    }
}

/// Record dst = x + k (k negated for sub, offsets of offsets folded) for a constant k as the identity "root@+k", with
/// "o:root@+k" -> (root . k), so recomputed offsets of one SSA value share facts (both sides wrap identically).
pub fn xct_off_alias(c: XaiCfgMap, dst: String, x: Val, y: Val, sub_p: bool) -> XaiCfgMap {
    let k = xct_imm(y);
    let vn = xct_vn(c, x);
    let o = (if vn.is_none() { None } else { c.get("loc").get(concat("o:", vn)) });
    let k2 = if k.is_none() {
        0
    } else {
        al_wrap(((if o.is_none() { 0 } else { tail(o) }) + (if al_truthy(&(sub_p)) { al_wrap((0 - k)) } else { k })))
    };
    if (k.is_none() || vn.is_none() || (k2 > 4294967296) || (k2 < -4294967296)) {
        c
    } else if (k2 == 0) {
        xct_loc_alias(c, dst, (if o.is_none() { vn } else { head(o) }), xct_vn_local_p(c, x))
    } else {
        let root = (if o.is_none() { vn } else { head(o) });
        let nv = concat(root, "@+", k2.to_string());
        let c1 = xct_loc_alias(c, dst, nv, xct_vn_local_p(c, x));
        map_put(c1, "loc", map_put(c1.get("loc"), concat("o:", nv), cons(root, k2)))
    }
}

/// True when identity vn = root + k lies between two offsets of root proven non-negative, root + lo and root + hi with
/// lo <= k <= hi: a = root + lo and a + (hi - lo) are both in [0, 2^63) with hi - lo < 2^33, so a + (k - lo) is too.
pub fn xct_off_nn_p(c: XaiCfgMap, vn: String) -> bool {
    let loc = c.get("loc");
    let o = loc.get(concat("o:", vn));
    let root = (if o.is_none() { vn } else { head(o) });
    let k = (if o.is_none() { 0 } else { tail(o) });
    let lh = xav_list_fold(
        (|acc: Vec<Val>, fk: String| -> Vec<Val> {
            let fv = al_map_get_or(loc, fk, fk);
            let fo = loc.get(concat("o:", fv));
            let kk = (if (!fo.is_none()) { (if (head(fo) == root) { tail(fo) } else { None }) } else { (if (fv == root) { 0 } else { None }) });
            if kk.is_none() {
                acc
            } else {
                vec![al_or(head(acc), || (kk <= k)), al_or(nth(1, acc), || (kk >= k))]
            }
        }),
        vec![None, None],
        map_keys(c.get("facts"))
    );
    (if al_truthy(&(head(lh))) { nth(1, lh) } else { None })
}

/// Binary arithmetic/logic transfer (add, sub, mul, and, or, xor; divisions and dynamic rotr32 counts are sinks on secrets).
/// Sub-64-bit integer results wrap and sign-extend to destination width, so fail closed on narrow widths.
pub fn xct_eval_binop(c: XaiCfgMap, op: String, dst: String, args: Vec<Val>) -> Val {
    let a = xct_opnd(c, nth(0, args));
    let b = xct_opnd(c, nth(1, args));
    let narrow = (xct_ty_width(al_map_get_or(c.get("tys"), dst, "i64")) < 64);
    if (!(al_truthy(&(xct_all_p(vec![a, b]))))) {
        c
    } else if ((op == "l.add") || (op == "l.ptr.add")) {
        if al_truthy(&(narrow)) {
            xct_def(c, dst, xct_data(vec![a, b]))
        } else {
            xct_def(xct_off_alias(c, dst, nth(0, args), nth(1, args), None), dst, xct_add_nn(c, nth(0, args), a, nth(1, args), b))
        }
    } else if (op == "l.sub") {
        if al_truthy(&(narrow)) {
            xct_def(c, dst, xct_data(vec![a, b]))
        } else {
            xct_def(xct_off_alias(c, dst, nth(0, args), nth(1, args), true), dst, xct_addsub(a, b, true))
        }
    } else if (op == "l.mul") {
        xct_def(c, dst, (if al_truthy(&(narrow)) { xct_data(vec![a, b]) } else { xct_mul(a, b) }))
    } else if (op == "l.and") {
        if al_truthy(&(narrow)) {
            xct_def(c, dst, xct_data(vec![a, b]))
        } else {
            xct_def(if (symbolp(nth(0, args)) &&
                    (!((nth(0, args)).is_none())) &&
                    al_truthy(&(xct_known_p(b))) &&
                    (xct_ko(b) == 7)) {
                map_put(c, "cdefs", map_put(c.get("cdefs"), concat("t7:", dst), (nth(0, args)).to_string()))
            } else {
                c
            }, dst, xct_and(a, b))
        }
    } else if (op == "l.or") {
        xct_def(c, dst, (if al_truthy(&(narrow)) { xct_data(vec![a, b]) } else { xct_or(a, b) }))
    } else if (op == "l.xor") {
        xct_def(c, dst, (if al_truthy(&(narrow)) { xct_data(vec![a, b]) } else { xct_xor(a, b) }))
    } else if ((op == "l.rotr32") && (xct_imm(nth(1, args))).is_none() && al_truthy(&(xct_s(b)))) {
        xct_def(xct_viol(c, concat(xct_where(c), ": secret variable shift count in ", op)), dst, xct_data(vec![a, b]))
    } else if ((op == "l.sdiv") || (op == "l.udiv") || (op == "l.srem") || (op == "l.urem")) {
        xct_def(if (al_truthy(&(xct_s(a))) || al_truthy(&(xct_s(b)))) {
            xct_viol(c, concat(xct_where(c), ": secret operand to variable-latency ", op))
        } else {
            c
        }, dst, xct_data(vec![a, b]))
    } else {
        xct_def(c, dst, xct_data(vec![a, b]))
    }
}

/// Comparison transfer with block-local identity (the fixnum range check (sar (shl x 3) 3) == x is decided).
pub fn xct_eval_cmp(c: XaiCfgMap, op: String, dst: String, args: Vec<Val>) -> Val {
    let a = xct_opnd(c, nth(0, args));
    let b = xct_opnd(c, nth(1, args));
    let va = xct_vn(c, nth(0, args));
    let vb = xct_vn(c, nth(1, args));
    if (!(al_truthy(&(xct_all_p(vec![a, b]))))) {
        c
    } else {
        let same = ((!va.is_none()) && (va == vb));
        let c1 = if (symbolp(nth(0, args)) && (!((nth(0, args)).is_none()))) {
            map_put(c, "cdefs", map_put(c.get("cdefs"), dst, vec![
                (&op[2..op.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                (nth(0, args)).to_string(),
                b,
                va,
                a
            ]))
        } else {
            c
        };
        xct_def(c1, dst, xct_bool_av(xct_cmp_decide((&op[2..op.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), a, b, same), a, b))
    }
}

/// Copy-like and conversion transfers (val.bits, fix.word, refine, addr, bitcast, tag, zext/sext/trunc, unary ops).
/// Sub-64-bit l.trunc, narrow l.not, narrow l.bitcast, and non-widening narrow l.zext sign-extend, so fail closed.
/// l.fix.word without tag0 lowers to and -8 (clearing low 3 bits without aliasing), and l.tag lowers as p + tg.
pub fn xct_eval_unop(c: XaiCfgMap, op: String, dst: String, args: Vec<Val>, cls: Val) -> Val {
    if args.is_none() {
        xct_viol(c, concat(xct_where(c), ": malformed ", op, " (no operand)"))
    } else {
        let last_p = ((op == "l.zext") || ((op == "l.sext") || ((op == "l.trunc") || (op == "l.bitcast"))));
        let src_op = (if al_truthy(&(last_p)) { xct_last(args) } else { head(args) });
        let a = xct_opnd(c, src_op);
        let dty = al_map_get_or(c.get("tys"), dst, "i64");
        let dw = xct_ty_width(dty);
        let narrow = (dw < 64);
        if a.is_none() {
            c
        } else if ((op == "l.val.bits") || (op == "h.refine") || (op == "l.i64.to.ptr") || (op == "l.ptr.to.i64")) {
            xct_def(xct_loc_alias(c, dst, xct_vn(c, src_op), xct_vn_local_p(c, src_op)), dst, a)
        } else if (op == "l.fix.word") {
            if (al_truthy(&(xct_fixnum_p(a))) || al_truthy(&(xav_air_clauses_has_attr_p(cls, "tag0")))) {
                xct_def(xct_loc_alias(c, dst, xct_vn(c, src_op), xct_vn_local_p(c, src_op)), dst, a)
            } else {
                let pa = xct_po(a);
                let npo = (if (numberp(pa) && (pa >= 0)) { al_wrap((pa - (pa & 7))) } else { None });
                let r = xct_mk(xct_s(a), (xct_kz(a) | 7), (xct_ko(a) & 65528), xct_hz(a), xct_fx(a), xct_mem_rs(a), None);
                xct_def(c, dst, xct_with_po((if al_truthy(&(xct_nn(a))) { xct_with_nn(r) } else { r }), npo))
            }
        } else if (op == "l.addr") {
            let pa = xct_po(a);
            let npo = (if (numberp(pa) && (pa >= 0)) { al_wrap((pa - (pa & 7))) } else { None });
            let r = xct_mk(xct_s(a), (xct_kz(a) | 7), (xct_ko(a) & 65528), xct_hz(a), xct_fx(a), xct_mem_rs(a), None);
            xct_def(c, dst, xct_with_po((if al_truthy(&(xct_nn(a))) { xct_with_nn(r) } else { r }), npo))
        } else if (op == "l.bitcast") {
            let tw = if (pairp(tail(args)) && pairp(head(args))) {
                xct_ty_width(xct_type_of(head(args)))
            } else {
                64
            };
            if (al_truthy(&(narrow)) || (tw < 64) || (dty == "f64") || (dty == "f32")) {
                xct_def(c, dst, xct_data(vec![a]))
            } else {
                xct_def(xct_loc_alias(c, dst, xct_vn(c, src_op), xct_vn_local_p(c, src_op)), dst, a)
            }
        } else if (op == "l.tag") {
            let tg = (if (xav_list_len(args) == 2) { xct_imm(nth(1, args)) } else { None });
            if (tg.is_none() || (tg < 1) || (tg > 6)) {
                xct_def(xct_viol(c, concat(xct_where(c), ": invalid l.tag immediate (expected tag in 1..6, fail closed)")), dst, xct_top())
            } else if ((xct_kz(a) & 7) == 7) {
                xct_def(c, dst, xct_with_po(xct_mk(xct_s(a), ((xct_kz(a) & 65528) | (tg ^ 7)), ((xct_ko(a) & 65528) | tg), xct_hz(a), None, xct_mem_rs(a), None), xct_po_add(xct_po(a), tg)))
            } else {
                let r = xct_addsub(a, xct_const(tg), None);
                xct_def(c, dst, xct_with_rs(r, xct_mem_rs(r), None))
            }
        } else if (op == "l.zext") {
            let sw = xct_ty_width(al_map_get_or(c.get("tys"), src_op.to_string(), "i64"));
            xct_def(c, dst, (if (al_truthy(&(narrow)) && (sw >= dw)) { xct_data(vec![a]) } else { xct_zext(a, sw) }))
        } else if (op == "l.trunc") {
            xct_def(c, dst, xct_data(vec![a]))
        } else if (op == "l.not") {
            xct_def(c, dst, (if al_truthy(&(narrow)) { xct_data(vec![a]) } else { xct_not(a) }))
        } else {
            xct_def(c, dst, xct_data(vec![a]))
        }
    }
}

/// l.select is the constant-time conditional move: the result joins both arms and the condition taint.
pub fn xct_eval_select(c: XaiCfgMap, dst: String, args: Vec<Val>) -> Val {
    let cc = xct_opnd(c, nth(0, args));
    let a = xct_opnd(c, nth(1, args));
    let b = xct_opnd(c, nth(2, args));
    if (!(al_truthy(&(xct_all_p(vec![cc, a, b]))))) {
        c
    } else if (xct_b1_decide(cc) == 1) {
        xct_def(c, dst, a)
    } else if (xct_b1_decide(cc) == 0) {
        xct_def(c, dst, b)
    } else {
        let j = xct_join(a, b);
        xct_def(c, dst, xct_with_s(j, al_or(xct_s(j), || xct_s(cc))))
    }
}

/// Allocation transfer: a public size gives a fresh region per site (header taint joined region-wide and into slot 0);
/// a secret size is a sink.
pub fn xct_eval_alloc(c: XaiCfgMap, op: String, dst: String, args: Vec<Val>) -> Val {
    let sz = xct_opnd(c, nth(0, args));
    let site = concat(c.get("fn"), "@", dst);
    if sz.is_none() {
        c
    } else {
        let c1 = if al_truthy(&(xct_s(sz))) {
            xct_viol(c, concat(xct_where(c), ": secret allocation size in ", op))
        } else {
            c
        };
        if (op == "l.alloc.fill") {
            xct_eval_alloc_fill(c1, dst, site, args)
        } else {
            let hdr = xct_opnd(c1, nth(1, args));
            if hdr.is_none() {
                c1
            } else {
                xct_def(xct_fld_put(xct_fld_init(xct_rg_put(c1, site, xct_store_taint(c1, hdr), None, None, "obj"), site, HashMap::new()), site, 0, hdr), dst, xct_with_po(xct_mk(None, 7, 0, None, None, map_put(HashMap::new(), site, true), None), 0))
            }
        }
    }
}

/// l.alloc.fill N HDR v: the header word carries HDR's taint and every content word holds v.
pub fn xct_eval_alloc_fill(c: XaiCfgMap, dst: String, site: String, args: Vec<Val>) -> XaiCfgMap {
    let hdr = xct_opnd(c, nth(1, args));
    let v = xct_opnd(c, nth(2, args));
    if (!(al_truthy(&(xct_all_p(vec![hdr, v]))))) {
        c
    } else {
        xct_def(xct_rg_put(c, site, xct_s(hdr), xct_store_taint(c, v), None, "obj"), dst, xct_with_po(xct_mk(None, 7, 0, None, None, map_put(HashMap::new(), site, true), None), 0))
    }
}

/// Floating-point and conversion ops: data flow on public operands, a sink on secret ones (variable latency).
pub fn xct_eval_float(c: XaiCfgMap, op: String, dsts: Vec<Val>, args: Vec<Val>) -> Val {
    let avs = xct_opnds(c, xav_list_fold(
        (|acc: Vec<Val>, x| -> Vec<Val> {
            if (pairp(x) && (xav_air_id(head(x)) == "type")) {
                acc
            } else {
                cons(x, acc)
            }
        }),
        None,
        args
    ));
    if (!al_truthy(&(xct_all_p(avs)))) {
        c
    } else {
        let r = xct_data(avs);
        xct_def_dsts(if al_truthy(&(xct_s(r))) {
            xct_viol(c, concat(xct_where(c), ": secret operand to floating-point ", op))
        } else {
            c
        }, dsts, r)
    }
}

/// Op-name predicates used by the instruction dispatcher.
pub fn xct_load_op_p(op: String) -> bool {
    (
        (op == "l.load") ||
        (
            (op == "l.loadx") ||
            (
                (op == "l.load.imm") ||
                ((op == "l.load.vol") || ((op == "l.load.acq") || (op == "l.load.sc")))
            )
        )
    )
}

/// Store ops handled by xct-eval-store.
pub fn xct_store_op_p(op: String) -> bool {
    (
        (op == "l.store") ||
        (
            (op == "l.storex") ||
            ((op == "l.store.wb") || ((op == "l.store.rel") || (op == "l.store.sc")))
        )
    )
}

/// Comparison ops handled by xct-eval-cmp.
pub fn xct_cmp_op_p(op: String) -> bool {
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

/// Floating-point ops handled by xct-eval-float.
pub fn xct_float_op_p(op: String) -> bool {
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
                                                            (op == "l.cvt.i64.f64") ||
                                                            ((op == "l.cvt.f64.i64") || ((op == "l.cvt.f32.f64") || (op == "l.cvt.f64.f32")))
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

/// Data-flow-only unary ops handled by xct-eval-unop.
pub fn xct_unop_p(op: String) -> bool {
    (
        (op == "l.val.bits") ||
        (
            (op == "l.fix.word") ||
            (
                (op == "h.refine") ||
                (
                    (op == "l.addr") ||
                    (
                        (op == "l.bitcast") ||
                        (
                            (op == "l.i64.to.ptr") ||
                            (
                                (op == "l.ptr.to.i64") ||
                                (
                                    (op == "l.tag") ||
                                    (
                                        (op == "l.zext") ||
                                        (
                                            (op == "l.sext") ||
                                            (
                                                (op == "l.trunc") ||
                                                (
                                                    (op == "l.not") ||
                                                    (
                                                        (op == "l.neg") ||
                                                        ((op == "l.popcnt") || ((op == "l.clz") || ((op == "l.ctz") || (op == "l.bswap"))))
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

/// Binary ops handled by xct-eval-binop.
pub fn xct_binop_p(op: String) -> bool {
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
                                (op == "l.sdiv") ||
                                (
                                    (op == "l.udiv") ||
                                    (
                                        (op == "l.srem") ||
                                        (
                                            (op == "l.urem") ||
                                            (
                                                (op == "l.mulh") ||
                                                (
                                                    (op == "l.umulh") ||
                                                    (
                                                        (op == "l.rotr32") ||
                                                        (
                                                            (op == "l.ptr.add") ||
                                                            (
                                                                (op == "l.add.ovf") ||
                                                                ((op == "l.sub.ovf") || ((op == "l.mul.ovf") || ((op == "l.add.c") || (op == "l.sub.c"))))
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

/// h.const transfer: a fixnum literal n is the public tagged word 8n (a public tagged fixnum with unknown high bits
/// when 8n leaves the 61-bit range), a BigInt literal is a public pointer of unknown tag, and data/symbols/t/nil are
/// public pointers into constant data.
pub fn xct_eval_hconst(c: XaiCfgMap, dst: String, args: Vec<Val>) -> Val {
    let x = head(args);
    xct_def(c, dst, (if (pairp(x) && (xav_air_id(head(x)) == "i")) { xct_hconst_int(nth(1, x)) } else { (if (pairp(x) && (xav_air_id(head(x)) == "str")) { xct_ptr_av("cstr", "str") } else { xct_ptr_av("const", "obj") }) }))
}

/// Abstract value of the h.const integer literal n (the tagged word 8n of a fixnum, else a BigInt pointer).
pub fn xct_hconst_int(n: Val) -> Val {
    if (!al_truthy(&(xct_fix_p(n)))) {
        xct_ptr_av("const", "obj")
    } else if al_truthy(&(xct_fix_p((n * 8)))) {
        xct_const((n * 8))
    } else {
        xct_mk(None, 7, 0, None, None, None, None)
    }
}

/// Evaluate one parsed AIR-L instruction (list dsts op args clauses); unmodeled ops fail closed.
pub fn xct_eval_inst(c: XaiCfgMap, ins: Val) -> XaiCfgMap {
    let dsts = nth(0, ins);
    let op = nth(1, ins);
    let args = nth(2, ins);
    let dst = (if dsts.is_none() { "" } else { head(head(dsts)) });
    let c_2 = if dsts.is_none() {
        c
    } else {
        map_put(c, "tys", map_put(c.get("tys"), dst, tail(head(dsts))))
    };
    if (op == "h.const") {
        xct_eval_hconst(c_2, dst, args)
    } else if al_truthy(&(xct_load_op_p(op))) {
        xct_eval_load(c_2, op, dsts, args)
    } else if al_truthy(&(xct_store_op_p(op))) {
        xct_eval_store(c_2, op, args)
    } else if ((op == "l.shl") || (op == "l.shr") || (op == "l.sar")) {
        xct_eval_shift(c_2, op, dst, args)
    } else if al_truthy(&(xct_binop_p(op))) {
        if (xav_list_len(dsts) > 1) {
            xct_eval_multi(c_2, op, dsts, args)
        } else {
            xct_eval_binop(c_2, op, dst, args)
        }
    } else if al_truthy(&(xct_cmp_op_p(op))) {
        xct_eval_cmp(c_2, op, dst, args)
    } else if al_truthy(&(xct_unop_p(op))) {
        xct_eval_unop(c_2, op, dst, args, nth(3, ins))
    } else if (op == "l.select") {
        xct_eval_select(c_2, dst, args)
    } else if ((op == "l.alloc") || (op == "l.alloc.fill")) {
        xct_eval_alloc(c_2, op, dst, args)
    } else if (op == "l.alloca") {
        xct_eval_alloca(c_2, dst, args)
    } else if (op == "v.load") {
        xct_eval_vload(c_2, dsts, args)
    } else if (op == "v.store") {
        xct_eval_vstore(c_2, args)
    } else if (op == "call.ext.raw") {
        xct_eval_ext_raw(c_2, dsts, args)
    } else if al_truthy(&(xct_float_op_p(op))) {
        xct_eval_float(c_2, op, dsts, args)
    } else if (op == "l.tc.load") {
        xct_def_dsts(c_2, dsts, (if al_truthy(&(c_2.get("unkst"))) { xct_top() } else { xct_pub() }))
    } else if ((op == "l.cycles") || (op == "l.cpu.has")) {
        xct_def_dsts(c_2, dsts, xct_pub())
    } else if ((op == "l.fence") || (op == "l.spin-hint")) {
        c_2
    } else if (op == "l.tc.store") {
        xct_eval_tcstore(c_2, args)
    } else if ((op == "l.memcpy") || (op == "l.memset")) {
        xct_eval_mem(c_2, op, args)
    } else if (op == "l.sym.addr") {
        xct_def(c_2, dst, xct_ptr_av(concat("g:", xct_sym_name(head(args)).to_string()), "obj"))
    } else if ((op == "call") || (op == "call.rt")) {
        xct_eval_call(c_2, op, dsts, args)
    } else {
        xct_viol(c_2, concat(xct_where(c_2), ": unmodeled AIR-L opcode ", op, " (fail closed)"))
    }
}

/// True when multiplying signed 61-bit fixnum a by small non-negative constant b (0..8) cannot overflow signed i64.
pub fn xct_fix_mul_no_ovf_p(a: Val, b: Val) -> bool {
    if al_truthy(&(xct_fx(a))) {
        (if al_truthy(&(xct_known_p(b))) { ((xct_ko(b) >= 0) && (xct_ko(b) <= 8)) } else { None })
    } else {
        None
    }
}

/// Multi-destination arithmetic (overflow/carry pairs): l.mul.ovf of a proven fixnum by 0..8 cannot overflow signed i64
/// (the RT-4 i64-vec lane tag check `l.mul.ovf lane 8`), so its overflow flag is public 0; other pairs join taint.
pub fn xct_eval_multi(c: XaiCfgMap, op: String, dsts: Vec<Val>, args: Vec<Val>) -> Val {
    let avs = xct_opnds(c, args);
    if (!al_truthy(&(xct_all_p(avs)))) {
        c
    } else if ((op == "l.mul.ovf") &&
        (xav_list_len(dsts) == 2) &&
        (xav_list_len(avs) == 2) &&
        (al_truthy(&(xct_fix_mul_no_ovf_p(nth(0, avs), nth(1, avs)))) ||
            al_truthy(&(xct_fix_mul_no_ovf_p(nth(1, avs), nth(0, avs)))))) {
        let a = nth(0, avs);
        let b = nth(1, avs);
        let prod = (if (al_truthy(&(xct_known_p(b))) && (xct_ko(b) == 8)) { xct_shl_k(a, 3) } else { (if (al_truthy(&(xct_known_p(a))) && (xct_ko(a) == 8)) { xct_shl_k(b, 3) } else { xct_mul(a, b) }) });
        let c1 = xct_def(c, head(nth(0, dsts)), prod);
        xct_def(c1, head(nth(1, dsts)), xct_const(0))
    } else {
        xct_def_dsts(c, dsts, xct_data(avs))
    }
}

/// A secret store (or pointer to secret data) into the thread control block would make later runtime decisions secret: fail closed.
pub fn xct_eval_tcstore(c: XaiCfgMap, args: Vec<Val>) -> Val {
    let v = xct_opnd(c, xct_last(args));
    if ((!v.is_none()) && al_truthy(&(xct_store_taint(c, v)))) {
        xct_viol(c, concat(xct_where(c), ": secret store into the thread control block"))
    } else {
        c
    }
}

/// memcpy/memset: a secret length or pointer is a sink; contents flow into the destination regions.
pub fn xct_eval_mem(c: XaiCfgMap, op: String, args: Vec<Val>) -> Val {
    let d = xct_opnd(c, nth(0, args));
    let sv = xct_opnd(c, nth(1, args));
    let n = xct_opnd(c, nth(2, args));
    if (!(al_truthy(&(xct_all_p(vec![d, sv, n]))))) {
        c
    } else {
        let c1 = if (al_truthy(&(xct_s(d))) ||
                al_truthy(&(xct_s(n))) ||
                ((op == "l.memcpy") && al_truthy(&(xct_s(sv))))) {
            xct_viol(c, concat(xct_where(c), ": secret pointer or length in ", op))
        } else {
            c
        };
        let s = if (op == "l.memcpy") {
            {
                let (rs, rfx) = xct_rg_read_loop(c1, xct_base_ids(sv), None, None, true);
                rs
            }
        } else {
            xct_s(sv)
        };
        xct_rg_write_loop(c1, xct_base_ids(d), None, s, None)
    }
}

/// Name string of a (sym NAME) operand, or nil.
pub fn xct_sym_name(x: Val) -> Val {
    if (pairp(x) && (xav_air_id(head(x)) == "sym") && pairp(tail(x))) {
        xav_air_id(nth(1, x))
    } else {
        None
    }
}

/// Call transfer: module functions are analyzed in context, runtime helpers use audited summaries; returns c.
pub fn xct_eval_call(c: XaiCfgMap, op: String, dsts: Vec<Val>, args: Vec<Val>) -> Val {
    let (c2, r) = xct_do_call(c, op, args, (if dsts.is_none() { "" } else { head(head(dsts)) }));
    xct_def_dsts(c2, dsts, r)
}

/// Shared call logic for call/call.rt/tailcall/tailcall.rt: (values c result) with result nil when it never returns.
/// A helper without a CT summary may still write public values through any pointer it reaches (an argument, or one
/// stored in memory, such as `rt_b_vec_set`), so it drops every field slot: no exact slot value outlives the call.
pub fn xct_do_call(c: XaiCfgMap, op: String, args: Vec<Val>, dst: String) -> Val {
    let name = xct_sym_name(head(args));
    let avs = xct_opnds(c, tail(args));
    let where_ = xct_where(c);
    if (!al_truthy(&(xct_all_p(avs)))) {
        (c, None)
    } else if name.is_none() {
        (xct_viol(c, concat(where_, ": indirect call (unaudited control transfer)")), xct_top())
    } else if (((op == "call") ||
            (op == "tailcall") ||
            (al_truthy(&(c.get("rt-mode"))) && ((op == "call.rt") || (op == "tailcall.rt")))) &&
        c.get("fns").contains_key(name)) {
        xct_call_fn(c, name, avs)
    } else if (name == "rt_x64_wr_slow") {
        (xct_viol(c, concat(where_, ": direct AIR call to MIR-only private leaf rt_x64_wr_slow (fail closed)")), xct_top())
    } else {
        let (c2, r, handled) = xct_rt_apply(c, name, avs, concat(c.get("fn"), "@", dst), where_);
        if al_truthy(&(handled)) {
            (c2, r)
        } else if al_truthy(&(xav_list_any_p(
            (|v| -> bool {
                xct_reach_secret_p(c2, v)
            }),
            avs
        ))) {
            (xct_viol(c2, concat(where_, ": call to non-CT-summarized function ", name, " with secret input")), r)
        } else {
            (xav_list_fold(
                (|acc: XaiCfgMap, id: String| -> XaiCfgMap {
                    xct_fld_kill(acc, id)
                }),
                c2,
                map_keys(c2.get("fld"))
            ), r)
        }
    }
}

/// Bind block parameters of bname to the edge arguments and mark the block reached (skipped while an argument is
/// not yet computed). A branch fact about a target parameter (a loop header testing its own parameter) describes the
/// value being replaced, so it is dropped: only xct-param-nn, judged on the outgoing argument, reaches the parameter.
pub fn xct_edge(c: XaiCfgMap, bname: String, argforms: Vec<Val>, extra: Vec<Val>) -> XaiCfgMap {
    let b = (al_at(c.get("pf"), 3)).get(bname);
    let avs = xct_opnds(c, argforms);
    if b.is_none() {
        xct_viol(c, concat(xct_where(c), ": edge to unknown block ", bname))
    } else if (!al_truthy(&(xct_all_p(avs)))) {
        c
    } else if (!(xav_list_len(avs) == xav_list_len(al_at(b, 1)))) {
        xct_viol(c, concat(xct_where(c), ": block argument count mismatch for ", bname))
    } else {
        let ps = xav_list_fold(
            (|acc: XctAmap, p| -> XctAmap {
                map_put(acc, p, true)
            }),
            HashMap::new(),
            al_at(b, 1)
        );
        let cx = map_put(c, "facts", xav_list_fold(
            (|acc: XctAmap, n| -> XctAmap {
                map_put(acc, n, true)
            }),
            c.get("facts"),
            extra
        ));
        let nn = xct_param_nn(cx, al_at(b, 1), argforms, avs, None);
        let ex = xav_list_fold(
            (|acc: Vec<Val>, k: String| -> Vec<Val> {
                if al_truthy(&(xct_fact_redef_p(ps, k))) {
                    acc
                } else {
                    cons(k, acc)
                }
            }),
            None,
            extra
        );
        let c1 = xct_bind_params(xct_edge_facts(c, bname, append(ex, nn), ps), al_at(b, 1), avs);
        let reach = c1.get("reach");
        if reach.contains_key(bname) {
            c1
        } else {
            map_put(map_put(c1, "reach", map_put(reach, bname, true)), "chg", true)
        }
    }
}

/// Target parameters whose edge argument is proven non-negative (by value, fact or bracketing offsets).
pub fn xct_param_nn(c: XaiCfgMap, ps: Vec<Val>, args: Vec<Val>, avs: Vec<Val>, acc: Vec<Val>) -> Vec<Val> {
    if (ps.is_none() || args.is_none()) {
        acc
    } else {
        xct_param_nn(c, tail(ps), tail(args), tail(avs), (if al_truthy(&(xct_idx_nn_p(c, head(args), head(avs)))) { cons(head(ps), acc) } else { acc }))
    }
}

/// Flow the current block's non-negativity facts, minus facts about the target's parameters ps (they are rebound), plus
/// the edge's extra facts into target bname: the target's entry facts are the intersection over all incoming edges
/// (absent = not yet reached).
pub fn xct_edge_facts(c: XaiCfgMap, bname: String, extra: Vec<Val>, ps: XctAmap) -> XaiCfgMap {
    let kept = xav_list_fold(
        (|acc: XctAmap, k: String| -> XctAmap {
            if al_truthy(&(xct_fact_redef_p(ps, k))) {
                acc
            } else {
                map_put(acc, k, true)
            }
        }),
        HashMap::new(),
        map_keys(c.get("facts"))
    );
    let out = xav_list_fold(
        (|acc: XctAmap, n| -> XctAmap {
            map_put(acc, n, true)
        }),
        kept,
        extra
    );
    let old = c.get("bfacts").get(bname);
    let nf = if old.is_none() {
        out
    } else {
        xav_list_fold(
            (|acc: XctAmap, k| -> XctAmap {
                if out.contains_key(k) {
                    map_put(acc, k, true)
                } else {
                    acc
                }
            }),
            HashMap::new(),
            map_keys(old)
        )
    };
    if ((!old.is_none()) && (xav_list_len(map_keys(old)) == xav_list_len(map_keys(nf)))) {
        c
    } else {
        map_put(map_put(c, "bfacts", map_put(c.get("bfacts"), bname, nf)), "chg", true)
    }
}

/// Join each argument into its block parameter.
pub fn xct_bind_params(c: XaiCfgMap, ps: Vec<Val>, avs: Vec<Val>) -> XaiCfgMap {
    if ps.is_none() {
        c
    } else {
        xct_bind_params(xct_def(c, head(ps), head(avs)), tail(ps), tail(avs))
    }
}

/// True when block bname only materializes constants and returns them (directly or via jumps, depth-bounded):
/// a secret branch into such tails only selects the declassified return value.
pub fn xct_result_tail_p(c: XaiCfgMap, bname: String, depth: i64) -> bool {
    let b = (al_at(c.get("pf"), 3)).get(bname);
    if (!b.is_none()) {
        if (depth < 4) {
            if al_truthy(&(xav_list_all_p(
                    (|ins| -> bool {
                        (nth(1, ins) == "h.const")
                    }),
                    al_at(b, 2)
                ))) {
                {
                    let tm = al_at(b, 3);
                    if (nth(1, tm) == "ret") {
                        true
                    } else if (nth(1, tm) == "jump") {
                        xct_result_tail_p(c, xav_air_id(head(nth(2, tm))), al_wrap((depth + 1)))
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

/// br terminator: a known condition prunes the dead edge; an unknown secret condition is a sink unless the function's
/// result is declassified and both targets are pure result-selection tails.
pub fn xct_eval_br(c: XaiCfgMap, args: Vec<Val>) -> XaiCfgMap {
    let cv = xct_opnd(c, nth(0, args));
    let (ok1, r1, e1) = xav_air_parse_blk_ref(nth(1, args));
    let (ok2, r2, e2) = xav_air_parse_blk_ref(nth(2, args));
    if (ok1.is_none() || ok2.is_none()) {
        xct_viol(c, concat(xct_where(c), ": malformed br"))
    } else if cv.is_none() {
        c
    } else {
        let d = xct_b1_decide(cv);
        let sel = if al_truthy(&(xct_declass_p(c, c.get("fn")))) {
            if al_truthy(&(xct_result_tail_p(c, head(r1), 0))) {
                xct_result_tail_p(c, head(r2), 0)
            } else {
                None
            }
        } else {
            None
        };
        let c1 = if ((d < 0) && al_truthy(&(xct_s(cv))) && (!al_truthy(&(sel)))) {
            xct_viol(c, concat(xct_where(c), ": secret branch condition (br ", (nth(0, args)).to_string(), ")"))
        } else {
            c
        };
        let fs = xct_br_facts(c, nth(0, args));
        let c2 = (if (d == 0) { c1 } else { xct_edge(c1, head(r1), tail(r1), head(fs)) });
        if (d == 1) {
            c2
        } else {
            xct_edge(c2, head(r2), tail(r2), tail(fs))
        }
    }
}

/// Extra "ub:" facts back-propagated from a block-local non-wrapping 64-bit shift y = x << 3 when y <= K < 2^16:
/// 0 <= x < 2^60 implies 0 <= 8*x = y < 2^16, so 0 <= x < 2^13 < 2^16.
pub fn xct_sh3_ub_facts(c: XaiCfgMap, nm: String, va: Val) -> Vec<Val> {
    let cdefs = c.get("cdefs");
    let sh = al_or(
        cdefs.get(concat("sh3u:", nm)),
        || (if va.is_none() { None } else { cdefs.get(concat("sh3u:", va)) })
    );
    if sh.is_none() {
        None
    } else {
        let xnm = nth(0, sh);
        let xvn = nth(1, sh);
        let ov = xct_tag0_refine(c, xnm, c.get("vals").get(xnm));
        if ((!ov.is_none()) &&
            (!al_truthy(&(xct_s(ov)))) &&
            al_truthy(&(xct_scalar_p(ov))) &&
            al_truthy(&(xct_nn(ov))) &&
            al_truthy(&(xct_fx(ov)))) {
            if ((!xvn.is_none()) && (!(xvn == xnm))) {
                let vv = xct_tag0_refine(c, xvn, c.get("vals").get(xvn));
                if (vv.is_none() ||
                    ((!al_truthy(&(xct_s(vv)))) &&
                        al_truthy(&(xct_scalar_p(vv))) &&
                        al_truthy(&(xct_nn(vv))) &&
                        al_truthy(&(xct_fx(vv))))) {
                    vec![concat("ub:", xnm), concat("ub:", xvn)]
                } else {
                    vec![concat("ub:", xnm)]
                }
            } else {
                vec![concat("ub:", xnm)]
            }
        } else {
            None
        }
    }
}

/// Facts a br on a compare establishes: (then-names . else-names). x <u n or x <=u n with n non-negative proves x
/// non-negative on the edge where the comparison holds; a signed public pure-scalar compare x < K or x <= K (or the
/// failing edge of x >= K or x > K) against a public scalar K in [0, 2^16) records "ub:x" (plus "ub:orig" when x is a
/// block-local non-wrapping 64-bit orig << 3) and the other edge proves x non-negative; the true edge of a tag test
/// t == 0 with t = (l.and x (i 7)) in the same block records "t0:x" (x is a tagged fixnum word there).
pub fn xct_br_facts(c: XaiCfgMap, cond_x: Val) -> (Vec<Val>, Vec<Val>) {
    let d = if (symbolp(cond_x) && (!cond_x.is_none()) && c.get("bdefs").contains_key(cond_x.to_string())) {
        c.get("cdefs").get(cond_x.to_string())
    } else {
        None
    };
    if d.is_none() {
        cons(None, None)
    } else {
        let nm = nth(1, d);
        let b = nth(2, d);
        let va = nth(3, d);
        let a = nth(4, d);
        let both = (|pfx: String| -> Vec<Val> {
            if ((!va.is_none()) && (!(va == nm))) {
                vec![concat(pfx, nm), concat(pfx, va)]
            } else {
                vec![concat(pfx, nm)]
            }
        });
        let ubs = (|| -> Vec<Val> {
            append(both("ub:"), xct_sh3_ub_facts(c, nm, va))
        });
        let ufx = (|| -> Vec<Val> {
            if ((!al_truthy(&(xct_s(b)))) &&
                al_truthy(&(xct_scalar_p(b))) &&
                al_truthy(&(xct_fx(b))) &&
                (!al_truthy(&(xct_s(a)))) &&
                al_truthy(&(xct_scalar_p(a)))) {
                append(both(""), both("fx:"))
            } else {
                both("")
            }
        });
        if ((head(d) == "eq") &&
            al_truthy(&(xct_known_p(b))) &&
            (xct_ko(b) == 0) &&
            c.get("cdefs").contains_key(concat("t7:", nm))) {
            cons(vec![concat("t0:", c.get("cdefs").get(concat("t7:", nm)))], None)
        } else if (!al_truthy(&(xct_nn(b)))) {
            cons(None, None)
        } else if ((head(d) == "ult") || (head(d) == "ule")) {
            cons(ufx(), None)
        } else if ((head(d) == "uge") || (head(d) == "ugt")) {
            cons(None, ufx())
        } else if (!((al_truthy(&(xct_known_p(b))) || al_truthy(&(xct_hz(b)))) &&
            (!al_truthy(&(xct_s(b)))) &&
            al_truthy(&(xct_scalar_p(b))) &&
            (!al_truthy(&(xct_s(a)))) &&
            al_truthy(&(xct_scalar_p(a))))) {
            cons(None, None)
        } else if ((head(d) == "lt") || (head(d) == "le")) {
            cons(ubs(), both(""))
        } else if ((head(d) == "ge") || (head(d) == "gt")) {
            cons(both(""), ubs())
        } else {
            cons(None, None)
        }
    }
}

/// switch terminator: a secret scrutinee is a sink (jump table index); every arm is reachable.
pub fn xct_eval_switch(c: XaiCfgMap, term: Val) -> XaiCfgMap {
    let v = xct_opnd(c, nth(0, nth(2, term)));
    let (ok, tgts, vs, err) = xav_air_term_info(term);
    if ok.is_none() {
        xct_viol(c, concat(xct_where(c), ": malformed switch: ", err))
    } else if v.is_none() {
        c
    } else {
        xav_list_fold(
            (|acc: XaiCfgMap, tg| -> XaiCfgMap {
                xct_edge(acc, head(tg), tail(tg), None)
            }),
            if al_truthy(&(xct_s(v))) {
                xct_viol(c, concat(xct_where(c), ": secret switch scrutinee (jump table index)"))
            } else {
                c
            },
            tgts
        )
    }
}

/// Join a returned value into the function result.
pub fn xct_add_ret(c: XaiCfgMap, r: Val) -> XaiCfgMap {
    if r.is_none() {
        c
    } else {
        let old = c.get("ret");
        let nv = xct_join(old, r);
        if ((!old.is_none()) && al_truthy(&(xct_same_p(old, nv)))) {
            c
        } else {
            map_put(map_put(c, "ret", nv), "chg", true)
        }
    }
}

/// Evaluate a block terminator.
pub fn xct_eval_term(c: XaiCfgMap, term: Val) -> XaiCfgMap {
    let op = nth(1, term);
    let args = nth(2, term);
    if (op == "jump") {
        xct_edge(c, xav_air_id(head(args)), tail(args), None)
    } else if (op == "br") {
        xct_eval_br(c, args)
    } else if (op == "switch") {
        xct_eval_switch(c, term)
    } else if (op == "ret") {
        let avs = xct_opnds(c, args);
        if al_truthy(&(xct_all_p(avs))) {
            xct_add_ret(c, if avs.is_none() {
                xct_const(0)
            } else {
                xav_list_fold(
                    (|acc, v| {
                        xct_join(acc, v)
                    }),
                    None,
                    avs
                )
            })
        } else {
            c
        }
    } else if ((op == "tailcall") || (op == "tailcall.rt")) {
        let (c2, r) = xct_do_call(c, (if (op == "tailcall") { "call" } else { "call.rt" }), args, "tail");
        xct_add_ret(c2, r)
    } else if (op == "trap") {
        if al_truthy(&(xav_list_any_p(
            (|v| -> bool {
                (if (!v.is_none()) { xct_s(v) } else { None })
            }),
            xct_opnds(c, tail(args))
        ))) {
            xct_viol(c, concat(xct_where(c), ": secret payload passed to trap"))
        } else {
            c
        }
    } else if (op == "unreachable") {
        c
    } else {
        xct_viol(c, concat(xct_where(c), ": unmodeled terminator ", op, " (fail closed)"))
    }
}

/// True when fact key k ("x", "ub:x", "t0:x", "fx:x", optionally with an "@+k" offset) is about a value defs redefines.
pub fn xct_fact_redef_p(defs: XctAmap, k: String) -> bool {
    let k1 = if (al_truthy(&(xav_str_starts_with_p(k, "ub:"))) ||
            al_truthy(&(xav_str_starts_with_p(k, "t0:"))) ||
            al_truthy(&(xav_str_starts_with_p(k, "fx:")))) {
        (&k[3..k.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else {
        k
    };
    let at_i = string_find(k1, "@+", 0);
    (
        defs.contains_key(k) ||
        (
            defs.contains_key(k1) ||
            (
                (at_i >= 0) &&
                defs.contains_key((&k1[0..at_i] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
            )
        )
    )
}

/// Evaluate one block: instructions in order with the entry facts minus facts about values the block redefines
/// (including "x@+k" offsets of them), then the terminator. Identities are SSA facts, so they persist across blocks.
pub fn xct_run_block(c: XaiCfgMap, b: Val) -> XaiCfgMap {
    let defs = xav_list_fold(
        (|acc: XctAmap, ins| -> XctAmap {
            xav_list_fold(
                (|a2: XctAmap, d| -> XctAmap {
                    map_put(a2, head(d), true)
                }),
                acc,
                nth(0, ins)
            )
        }),
        HashMap::new(),
        al_at(b, 2)
    );
    let inf = al_map_get_or(c.get("bfacts"), al_at(b, 0), HashMap::new());
    let facts = xav_list_fold(
        (|acc: XctAmap, k: String| -> XctAmap {
            if al_truthy(&(xct_fact_redef_p(defs, k))) {
                acc
            } else {
                map_put(acc, k, true)
            }
        }),
        HashMap::new(),
        map_keys(inf)
    );
    let c1 = map_put(map_put(map_put(map_put(c, "blk", al_at(b, 0)), "bdefs", defs), "facts", facts), "cdefs", HashMap::new());
    xct_eval_term(xav_list_fold(
        (|acc: XaiCfgMap, ins| -> XaiCfgMap {
            xct_eval_inst(acc, ins)
        }),
        c1,
        al_at(b, 2)
    ), al_at(b, 3))
}

/// One round-robin pass over the reached blocks; a store change also counts as a change.
pub fn xct_pass(c: XaiCfgMap) -> XaiCfgMap {
    let sv = al_map_get_or(c, "sver", 0);
    let c1 = xav_list_fold(
        (|acc: XaiCfgMap, b| -> XaiCfgMap {
            if acc.get("reach").contains_key(al_at(b, 0)) {
                xct_run_block(acc, b)
            } else {
                acc
            }
        }),
        map_put(c, "chg", None),
        al_at(c.get("pf"), 2)
    );
    if (sv == al_map_get_or(c1, "sver", 0)) {
        c1
    } else {
        map_put(c1, "chg", true)
    }
}

/// Iterate passes to the monotone fixpoint (bounded; failing to converge is a violation).
pub fn xct_fix_loop(c: XaiCfgMap, n: i64) -> XaiCfgMap {
    let c1 = xct_pass(c);
    if (!al_truthy(&(c1.get("chg")))) {
        c1
    } else if (n > 400) {
        xct_viol(map_put(c1, "check", true), concat("[A] ", c.get("fn"), ": taint fixpoint did not converge (fail closed)"))
    } else {
        xct_fix_loop(c1, al_wrap((n + 1)))
    }
}

/// Keys of the per-function analysis frame saved around nested calls.
pub fn xct_frame_keys() -> XaiStrList {
    vec![
        "fn",
        "blk",
        "vals",
        "reach",
        "ret",
        "chg",
        "loc",
        "tys",
        "pf",
        "check",
        "bfacts",
        "facts",
        "bdefs",
        "cdefs"
    ]
}

/// Copy the frame keys from src into dst.
pub fn xct_copy_keys(dst: XaiCfgMap, src: XaiCfgMap, ks: XaiStrList) -> XaiCfgMap {
    if ks.is_none() {
        dst
    } else {
        xct_copy_keys(map_put(dst, head(ks), src.get(head(ks))), src, tail(ks))
    }
}

/// Analyze parsed function pf for argument values avs to its fixpoint plus one checking pass: (values c ret).
pub fn xct_run_fn(c: XaiCfgMap, pf: Val, avs: Vec<Val>) -> Val {
    let entry = head(al_at(pf, 2));
    let c0 = xct_copy_keys(HashMap::new(), c, xct_frame_keys());
    let c1 = map_put(map_put(map_put(map_put(map_put(c, "fn", al_at(pf, 0)), "pf", pf), "ret", None), "loc", HashMap::new()), "tys", HashMap::new());
    let c2 = map_put(map_put(map_put(map_put(c1, "vals", HashMap::new()), "reach", map_put(HashMap::new(), al_at(entry, 0), true)), "check", None), "bfacts", map_put(HashMap::new(), al_at(entry, 0), HashMap::new()));
    if (!(xav_list_len(avs) == xav_list_len(al_at(entry, 1)))) {
        (xct_copy_keys(xct_viol(map_put(c2, "check", true), concat("[A] ", al_at(pf, 0), ": argument count mismatch")), c0, xct_frame_keys()), xct_top())
    } else {
        let c3 = xct_fix_loop(xct_bind_params(c2, al_at(entry, 1), avs), 0);
        let c4 = xct_pass(map_put(c3, "check", true));
        let r = c4.get("ret");
        (xct_copy_keys(c4, c0, xct_frame_keys()), r)
    }
}

/// Parsed record of module function name (cached); an unparsable body yields its error string.
pub fn xct_get_parsed(c: XaiCfgMap, name: String) -> Val {
    let hit = c.get("pfs").get(name);
    if (!hit.is_none()) {
        (c, hit)
    } else {
        let pf = xct_parse_func(c.get("fns").get(name));
        (map_put(c, "pfs", map_put(c.get("pfs"), name, pf)), pf)
    }
}

/// Widen call-context arguments (keep only tag bits, and an object position only when it is an exact tag offset 0..7)
/// once a function has many contexts, bounding recursion: the widened values range over a finite set.
pub fn xct_widen(v: Val) -> Val {
    let p = xct_po(v);
    let r = xct_mk(xct_s(v), (xct_kz(v) & 7), (xct_ko(v) & 7), xct_hz(v), xct_fx(v), xct_rs(v), xct_so(v));
    xct_with_po((if al_truthy(&(xct_nn(v))) { xct_with_nn(r) } else { r }), (if (numberp(p) && (p >= 0) && (p < 8)) { p } else { None }))
}

/// Serialize an argument list into a context key suffix.
pub fn xct_ser_list(avs: Vec<Val>) -> String {
    xav_list_fold(
        (|acc: String, v| -> String {
            concat(acc, ",", xct_ser(v))
        }),
        "",
        avs
    )
}

/// Interprocedural call of module function name: per-round memoized by context; a context already on the call
/// stack (recursion) uses the previous round's summary, and the round loop iterates until summaries are stable.
pub fn xct_call_fn(c: XaiCfgMap, name: String, avs0: Vec<Val>) -> Val {
    let n = al_map_get_or(c.get("nctx"), name, 0);
    let avs = if (n >= 16) {
        reverse(
            xav_list_fold(
                (|acc: Vec<Val>, v| -> Vec<Val> {
                    cons(xct_widen(v), acc)
                }),
                None,
                avs0
            )
        )
    } else {
        avs0
    };
    let key = concat(name, "|", xct_ser_list(avs));
    if (c.get("rdone").contains_key(key) || c.get("inprog").contains_key(key)) {
        (c, c.get("memo").get(key))
    } else {
        let (c1, pf) = xct_get_parsed(map_put(map_put(c, "nctx", map_put(c.get("nctx"), name, al_wrap((n + 1)))), "inprog", map_put(c.get("inprog"), key, true)), name);
        if stringp(pf) {
            (map_put(xct_viol(map_put(c1, "check", true), concat("[A] unparsable AIR-L function ", pf)), "check", c1.get("check")), xct_top())
        } else {
            let (c2, r) = xct_run_fn(c1, pf, avs);
            let old = c2.get("memo").get(key);
            let c3 = if (c2.get("memo").contains_key(key) && (xct_ser(old) == xct_ser(r))) {
                c2
            } else {
                map_put(c2, "mchg", true)
            };
            (map_put(map_put(map_put(c3, "memo", map_put(c3.get("memo"), key, r)), "rdone", map_put(c3.get("rdone"), key, true)), "inprog", map_del(c3.get("inprog"), key)), r)
        }
    }
}

/// Run analysis rounds from the entry until the region store and all call summaries are stable (bounded).
pub fn xct_rounds(c: XaiCfgMap, name: String, avs: Vec<Val>, n: i64) -> XaiCfgMap {
    let sv = al_map_get_or(c, "sver", 0);
    let c1 = map_put(map_put(map_put(map_put(map_put(map_put(c, "viol", None), "vseen", HashMap::new()), "rdone", HashMap::new()), "mchg", None), "inprog", HashMap::new()), "nctx", HashMap::new());
    let (c2, r) = xct_call_fn(c1, name, avs);
    if ((!al_truthy(&(c2.get("mchg")))) && (sv == al_map_get_or(c2, "sver", 0))) {
        xct_noret_check(c2, concat("[A] ", name), r)
    } else if (n > 40) {
        map_put(c2, "viol", cons(
            concat("[A] ", name, ": interprocedural taint rounds did not converge (fail closed)"),
            c2.get("viol")
        ))
    } else {
        xct_rounds(c2, name, avs, al_wrap((n + 1)))
    }
}

/// A struct parameter spec whose field list does not match the struct layout makes the struct's own shape checks
/// trap on every path, so an entry that never returns under such a spec fails closed instead of passing vacuously.
pub fn xct_noret_check(c: XaiCfgMap, who: String, r: Val) -> XaiCfgMap {
    if (al_truthy(&(c.get("sspec"))) && r.is_none()) {
        map_put(c, "viol", cons(
            concat(who, ": never returns under the struct parameter spec (field list does not match the struct layout?) (fail closed)"),
            c.get("viol")
        ))
    } else {
        c
    }
}

/// Level A entry point with explicit `rt-mode` (opt-in privileged runtime checking):
/// returns `(values ok-p message violations resolved-name)`.
pub fn xct_check_air_opts(lmod: Val, want: String, idxs: Vec<Val>, ovr: XctAmap, declass: Vec<Val>, rt_mode: bool) -> Val {
    let (ok, fns, names, err) = xct_index_funcs((if pairp(lmod) { tail(lmod) } else { None }), HashMap::new(), None);
    if ok.is_none() {
        (None, err, None, None)
    } else {
        let (name, rerr) = xct_resolve_name(names, want);
        if name.is_none() {
            (None, rerr, None, None)
        } else {
            let f = fns.get(name);
            let kinds = reverse(
                xav_list_fold(
                    (|acc: Vec<Val>, p| -> Vec<Val> {
                        cons(xct_param_kind(p), acc)
                    }),
                    None,
                    nth(2, f)
                )
            );
            let bad = xav_list_any_p(
                (|i| -> bool {
                    (i >= xav_list_len(kinds))
                }),
                idxs
            );
            if al_truthy(&(bad)) {
                (None, concat(name, ": secret parameter index out of range (arity ", xav_list_len(kinds).to_string(), ")"), None, name)
            } else {
                let (c0, avs) = xct_entry_args_loop(map_put(map_put(map_put(xct_new_ctx(declass), "rt-mode", rt_mode), "fns", fns), "pfs", HashMap::new()), kinds, 0, idxs, ovr, None);
                let viols = reverse((xct_rounds(c0, name, avs, 0)).get("viol"));
                (viols.is_none(), (if viols.is_none() { "OK" } else { head(viols) }), viols, name)
            }
        }
    }
}

/// Level A entry point: check function want of AIR-L module lmod with secret parameter indices idxs.
/// Returns (values ok-p message violations resolved-name).
pub fn xct_check_air(lmod: Val, want: String, idxs: Vec<Val>, ovr: XctAmap, declass: Vec<Val>) -> Val {
    xct_check_air_opts(lmod, want, idxs, ovr, declass, None)
}

