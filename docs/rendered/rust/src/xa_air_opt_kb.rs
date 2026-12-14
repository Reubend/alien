// [Alien pure view (rust) | 265 fns, 0 structs | 0 effectful]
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

/// Modulus 2^64 of AIR-L integer arithmetic.
pub fn xa_air_opt_kb_two64() -> Val {
    18446744073709551616i128
}

/// Bound 2^63 of the signed word range [-2^63, 2^63).
pub fn xa_air_opt_kb_two63() -> Val {
    9223372036854775808i128
}

/// Exact 2^k for 0 <= k <= 64: a fixnum shift up to 2^59, doubling beyond it.
pub fn xa_air_opt_kb_pow2(k: i64) -> Val {
    if (k <= 59) {
        al_wrap((1 << (k & 63)))
    } else {
        (576460752303423488 * xa_air_opt_pow2_val(al_wrap((k - 59)), 1))
    }
}

/// Signed two's complement view of an exact integer reduced modulo 2^64.
pub fn xa_air_opt_kb_wrap(n: Val) -> Val {
    if al_truthy(&(xa_air_l_fixnum_fits(n))) {
        n
    } else {
        let r = al_mod(n, xa_air_opt_kb_two64());
        if (r >= xa_air_opt_kb_two63()) {
            (r - xa_air_opt_kb_two64())
        } else {
            r
        }
    }
}

/// Unsigned view [0, 2^64) of a signed word.
pub fn xa_air_opt_kb_u64(w: Val) -> Val {
    if (w < 0) {
        (w + xa_air_opt_kb_two64())
    } else {
        w
    }
}

/// True for an exact integer inside the signed word range.
pub fn xa_air_opt_kb_word_p(n: Val) -> Val {
    ((n >= -9223372036854775808) && (n < xa_air_opt_kb_two63()))
}

/// Bitwise AND (and-p) or OR of two signed words, combining the 32-bit halves of their unsigned views.
pub fn xa_air_opt_kb_bits_slow(a: Val, b: Val, and_p: Val) -> Val {
    let h = 4294967296;
    let ua = xa_air_opt_kb_u64(a);
    let ub = xa_air_opt_kb_u64(b);
    let ah = al_div(ua, h);
    let al = al_mod(ua, h);
    let bh = al_div(ub, h);
    let bl = al_mod(ub, h);
    xa_air_opt_kb_wrap((((if al_truthy(&(and_p)) { (ah & bh) } else { (ah | bh) }) * h) + (if al_truthy(&(and_p)) { (al & bl) } else { (al | bl) })))
}

/// Bitwise AND of two signed words; two fixnums AND directly, their 64-bit forms being sign extensions.
pub fn xa_air_opt_kb_and(a: Val, b: Val) -> Val {
    if (al_truthy(&(xa_air_l_fixnum_fits(a))) && al_truthy(&(xa_air_l_fixnum_fits(b)))) {
        (a & b)
    } else {
        xa_air_opt_kb_bits_slow(a, b, true)
    }
}

/// Bitwise OR of two signed words.
pub fn xa_air_opt_kb_or(a: Val, b: Val) -> Val {
    if (al_truthy(&(xa_air_l_fixnum_fits(a))) && al_truthy(&(xa_air_l_fixnum_fits(b)))) {
        (a | b)
    } else {
        xa_air_opt_kb_bits_slow(a, b, None)
    }
}

/// Bitwise NOT of a signed word.
pub fn xa_air_opt_kb_not(w: Val) -> Val {
    (-1 - w)
}

/// True when no bit set in word a is outside mask m.
pub fn xa_air_opt_kb_sub_p(a: Val, m: Val) -> Val {
    (xa_air_opt_kb_and(a, xa_air_opt_kb_not(m)) == 0)
}

/// Word shifted left by k in 0..63, modulo 2^64.
pub fn xa_air_opt_kb_shl(w: Val, k: i64) -> Val {
    if (k == 0) {
        w
    } else {
        xa_air_opt_kb_wrap((w * xa_air_opt_kb_pow2(k)))
    }
}

/// Arithmetic right shift by k in 0..63: fixnum shift fast path avoids BigInt division on 61-bit words.
pub fn xa_air_opt_kb_sar(w: Val, k: i64) -> Val {
    if (k == 0) {
        w
    } else if al_truthy(&(xa_air_l_fixnum_fits(w))) {
        (w >> ((if (k > 60) { 60 } else { k }) & 63))
    } else {
        al_div(w, xa_air_opt_kb_pow2(k))
    }
}

/// Logical right shift by k in 0..63 of the unsigned view, avoiding BigInt divmod whenever the result fits a fixnum.
pub fn xa_air_opt_kb_shr(w: Val, k: i64) -> Val {
    if (k == 0) {
        w
    } else if (al_truthy(&(xa_air_l_fixnum_fits(w))) && (w >= 0)) {
        if (k >= 60) {
            0
        } else {
            (w >> (k & 63))
        }
    } else if (al_truthy(&(xa_air_l_fixnum_fits(w))) && (k >= 5)) {
        al_wrap((al_wrap((1 << (al_wrap((64 - k)) & 63))) + (w >> (k & 63))))
    } else {
        al_div(xa_air_opt_kb_u64(w), xa_air_opt_kb_pow2(k))
    }
}

/// Smallest all-ones mask 2^j - 1 that is at least the non-negative integer n.
pub fn xa_air_opt_kb_cover(n: Val) -> Val {
    xa_air_opt_kb_cover_loop(n, 0)
}

/// Doubling loop of xa-air-opt-kb-cover.
pub fn xa_air_opt_kb_cover_loop(n: Val, acc: Val) -> Val {
    if (n <= acc) {
        acc
    } else {
        xa_air_opt_kb_cover_loop(n, ((acc * 2) + 1))
    }
}

/// Fixnum trailing-zero counter avoiding BigInt mod/div on 61-bit words.
// local
fn xa_air_opt_kb_tz_fx(w: i64, k: i64) -> i64 {
    if (!((w & 1) == 0)) {
        k
    } else {
        xa_air_opt_kb_tz_fx((w >> 1), al_wrap((k + 1)))
    }
}

/// Number of trailing zero bits of a signed word (64 for zero).
pub fn xa_air_opt_kb_tz(w: Val) -> Val {
    if (w == 0) {
        64
    } else if al_truthy(&(xa_air_l_fixnum_fits(w))) {
        xa_air_opt_kb_tz_fx(w, 0)
    } else {
        xa_air_opt_kb_tz_loop(w, 0)
    }
}

/// Halving loop of xa-air-opt-kb-tz (floor division keeps negative words exact).
pub fn xa_air_opt_kb_tz_loop(w: Val, k: i64) -> Val {
    if (al_mod(w, 2) == 1) {
        k
    } else {
        xa_air_opt_kb_tz_loop(al_div(w, 2), al_wrap((k + 1)))
    }
}

/// Mask of the bit positions at and above k: the possible ones of a word with k known trailing zeros.
pub fn xa_air_opt_kb_high_mask(k: i64) -> Val {
    if (k >= 64) {
        0
    } else {
        (0 - xa_air_opt_kb_pow2(k))
    }
}

/// Shift count k mod 64 of a word immediate, as AIR defines every shift count.
pub fn xa_air_opt_kb_shcount(c: Val) -> i64 {
    al_mod(c, 64)
}

/// True when a word fits a sign-extended 32-bit immediate (one x86-64 `and r, imm32`).
pub fn xa_air_opt_kb_imm32_p(w: Val) -> Val {
    ((w >= -2147483648) && (w <= 2147483647))
}

/// Source of an abstract value: an `i64` SSA name, the symbol `k`, or nil (also for the unknown value nil).
pub fn xa_air_opt_kb_src(av: Val) -> Val {
    if pairp(av) {
        head(av)
    } else {
        None
    }
}

/// Source shift of an abstract value.
pub fn xa_air_opt_kb_s(av: Val) -> Val {
    if pairp(av) {
        nth(1, av)
    } else {
        0
    }
}

/// Possible-ones mask of an abstract value (every bit for the unknown value).
pub fn xa_air_opt_kb_m(av: Val) -> Val {
    if pairp(av) {
        nth(2, av)
    } else {
        -1
    }
}

/// Signed lower bound of an abstract value, or nil when unbounded.
pub fn xa_air_opt_kb_lo(av: Val) -> Val {
    if pairp(av) {
        nth(3, av)
    } else {
        None
    }
}

/// Signed upper bound of an abstract value, or nil when unbounded.
pub fn xa_air_opt_kb_hi(av: Val) -> Val {
    if pairp(av) {
        head(tail(tail(tail(tail(av)))))
    } else {
        None
    }
}

/// The word of a constant abstract value, else nil.
pub fn xa_air_opt_kb_const(av: Val) -> Val {
    if (pairp(av) && al_eq(head(av), sym("k"))) {
        nth(2, av)
    } else {
        None
    }
}

/// Constant abstract value of word c.
pub fn xa_air_opt_kb_k(c: Val) -> Val {
    vec![sym("k"), 0, c, c, c]
}

/// Normalized abstract value: a non-negative mask bounds the range to [0, m], a bounded non-negative range narrows
/// the mask, low-zero mask bits align non-negative bounds to multiples of `2^k`, a one-point range or zero mask becomes
/// a constant, a trivial value becomes nil (unknown), and an empty range gives up to nil.
pub fn xa_air_opt_kb_mk(src: Val, s: i64, m: Val, lo: Val, hi: Val) -> Val {
    if al_eq(src, sym("k")) {
        xa_air_opt_kb_k(m)
    } else if (m == 0) {
        xa_air_opt_kb_k(0)
    } else {
        let pos = (m >= 0);
        let step = (if (al_mod(m, 2) == 0) { xa_air_opt_kb_low_step(m, 1) } else { 1 });
        let lo0 = (if (al_truthy(&(pos)) && (lo.is_none() || (lo < 0))) { 0 } else { lo });
        let hi0 = (if (al_truthy(&(pos)) && (hi.is_none() || (hi > m))) { m } else { hi });
        let lo1 = (if (step > 1) { xa_air_opt_kb_align_lo(lo0, step) } else { lo0 });
        let hi1 = (if (step > 1) { xa_air_opt_kb_align_hi(hi0, step) } else { hi0 });
        let both = ((!lo1.is_none()) && (!hi1.is_none()));
        if ((!lo1.is_none()) && (lo1 > 9223372036854775807)) {
            None
        } else if (al_truthy(&(both)) && (lo1 > hi1)) {
            None
        } else if (al_truthy(&(both)) && (lo1 == hi1)) {
            xa_air_opt_kb_k(lo1)
        } else if (al_truthy(&(both)) && (lo1 >= 0)) {
            vec![src, s, xa_air_opt_kb_and(m, xa_air_opt_kb_cover(hi1)), lo1, hi1]
        } else if (src.is_none() && (m == -1) && lo1.is_none() && hi1.is_none()) {
            None
        } else {
            vec![src, s, m, lo1, hi1]
        }
    }
}

/// Bitfield view of the `i64` SSA value x whose abstract value is av: x itself stands in for a missing source.
pub fn xa_air_opt_kb_bf(x: Val, av: Val) -> Val {
    if xa_air_opt_kb_src(av).is_none() {
        vec![x, 0, xa_air_opt_kb_m(av), xa_air_opt_kb_lo(av), xa_air_opt_kb_hi(av)]
    } else {
        av
    }
}

/// Smaller of two optional lower bounds (an unbounded one absorbs).
pub fn xa_air_opt_kb_lo2(a: Val, b: Val) -> Val {
    if (a.is_none() || b.is_none()) {
        None
    } else if (a < b) {
        a
    } else {
        b
    }
}

/// Larger of two optional upper bounds (an unbounded one absorbs).
pub fn xa_air_opt_kb_hi2(a: Val, b: Val) -> Val {
    if (a.is_none() || b.is_none()) {
        None
    } else if (a > b) {
        a
    } else {
        b
    }
}

/// Least upper bound of two abstract values at a join. A bitfield is an exact equation, so its SSA source, shift and
/// mask survive only when both sides agree on all three; otherwise the value becomes its own source and the possible
/// ones unite.
pub fn xa_air_opt_kb_join(a: Val, b: Val) -> Val {
    if (a.is_none() || b.is_none()) {
        None
    } else {
        let sa = head(a);
        let same = (stringp(sa) && ((sa == head(b)) && ((nth(1, a) == nth(1, b)) && (nth(2, a) == nth(2, b)))));
        xa_air_opt_kb_mk((if al_truthy(&(same)) { sa } else { None }), (if al_truthy(&(same)) { nth(1, a) } else { 0 }), xa_air_opt_kb_or(nth(2, a), nth(2, b)), xa_air_opt_kb_lo2(nth(3, a), nth(3, b)), xa_air_opt_kb_hi2(xa_air_opt_kb_hi(a), xa_air_opt_kb_hi(b)))
    }
}

/// Abstract value of an operand: `imm-i` and `imm-nil` immediates are constant words, SSA vars read av-m.
pub fn xa_air_opt_kb_opnd(op: Val, av_m: Val) -> Val {
    let tag = xa_air_v_op_tag(op);
    if al_eq(tag, sym("var")) {
        av_m.get(xa_air_v_op_arg1(op))
    } else if al_eq(tag, sym("imm-i")) {
        let c = xa_air_v_op_arg1(op);
        if (numberp(c) && (!f64p(c))) {
            xa_air_opt_kb_k(xa_air_opt_kb_wrap(c))
        } else {
            None
        }
    } else if al_eq(tag, sym("imm-nil")) {
        xa_air_opt_kb_k(7)
    } else {
        None
    }
}

/// Bitfield view of an `i64` operand (an SSA var with no source is its own source), or nil for other operands.
pub fn xa_air_opt_kb_opnd_bf(op: Val, av_m: Val) -> Val {
    if al_eq(xa_air_v_op_tag(op), sym("var")) {
        xa_air_opt_kb_bf(xa_air_v_op_arg1(op), av_m.get(xa_air_v_op_arg1(op)))
    } else {
        xa_air_opt_kb_opnd(op, av_m)
    }
}

/// Abstract value of the raw bits of an operand: its tracked value, else tag bits zero for a `fix` fact.
pub fn xa_air_opt_kb_word(op: Val, av_m: Val, valtbl: Val) -> Val {
    if (!(al_eq(xa_air_v_op_tag(op), sym("var")))) {
        xa_air_opt_kb_opnd(op, av_m)
    } else {
        let av = av_m.get(xa_air_v_op_arg1(op));
        if (!av.is_none()) {
            av
        } else if al_truthy(&(xa_air_v_has_fact_p(xa_air_v_val_facts(xa_air_v_op_arg1(op), valtbl), "fix"))) {
            vec![None, 0, -8, None, None]
        } else {
            None
        }
    }
}

/// `f & c` for a bitfield f and word c: exact on the mask. A non-negative c bounds the result to [0, c] (and to f's
/// bound when f is non-negative); a negative c only clears non-sign bits, so the result is in [f - ~c, f].
pub fn xa_air_opt_kb_and_c(f: Val, c: Val) -> Val {
    if al_eq(head(f), sym("k")) {
        xa_air_opt_kb_k(xa_air_opt_kb_and(nth(2, f), c))
    } else if (xa_air_opt_kb_and(nth(2, f), c) == nth(2, f)) {
        f
    } else {
        let lo = nth(3, f);
        let hi = xa_air_opt_kb_hi(f);
        xa_air_opt_kb_mk(head(f), nth(1, f), xa_air_opt_kb_and(nth(2, f), c), (if (c >= 0) { 0 } else { (if lo.is_none() { None } else { (lo - xa_air_opt_kb_and(nth(2, f), xa_air_opt_kb_not(c))) }) }), (if (c < 0) { hi } else { (if ((!lo.is_none()) && (lo >= 0) && (!hi.is_none()) && (hi < c)) { hi } else { c }) }))
    }
}

/// `a & b` of two non-constant words: masks intersect and a non-negative operand bounds the result by its bound.
pub fn xa_air_opt_kb_and_vv(a: Val, b: Val) -> Val {
    let la = nth(3, a);
    let lb = nth(3, b);
    let ha = (if ((!la.is_none()) && (la >= 0)) { xa_air_opt_kb_hi(a) } else { None });
    let hb = (if ((!lb.is_none()) && (lb >= 0)) { xa_air_opt_kb_hi(b) } else { None });
    xa_air_opt_kb_mk(None, 0, xa_air_opt_kb_and(nth(2, a), nth(2, b)), None, (if ha.is_none() { hb } else { (if hb.is_none() { ha } else { (if (ha < hb) { ha } else { hb }) }) }))
}

/// `f << k` for k in 0..63, modulo 2^64: the source shift drops by k and the mask moves up; the range scales only
/// when neither scaled bound leaves the word range.
pub fn xa_air_opt_kb_shl_c(f: Val, k: i64) -> Val {
    if (k == 0) {
        f
    } else if al_eq(head(f), sym("k")) {
        xa_air_opt_kb_k(xa_air_opt_kb_shl(nth(2, f), k))
    } else if (al_wrap((nth(1, f) - k)) < -63) {
        xa_air_opt_kb_k(0)
    } else {
        let p = xa_air_opt_kb_pow2(k);
        let lo = nth(3, f);
        let hi = xa_air_opt_kb_hi(f);
        let ok = if (!lo.is_none()) {
            if (!hi.is_none()) {
                if al_truthy(&(xa_air_opt_kb_word_p((lo * p)))) {
                    xa_air_opt_kb_word_p((hi * p))
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        };
        xa_air_opt_kb_mk(head(f), al_wrap((nth(1, f) - k)), xa_air_opt_kb_shl(nth(2, f), k), (if al_truthy(&(ok)) { (lo * p) } else { None }), (if al_truthy(&(ok)) { (hi * p) } else { None }))
    }
}

/// `f >>a k` for k in 0..63: exact while bit 63 of f is known, that is when the mask leaves it clear or the source is
/// read at a non-negative shift (bit 63 is then the source's own sign); otherwise V becomes its own source with the
/// arithmetically shifted mask. Bounds shift as floor divisions.
pub fn xa_air_opt_kb_sar_c(f: Val, k: i64) -> Val {
    if (k == 0) {
        f
    } else if al_eq(head(f), sym("k")) {
        xa_air_opt_kb_k(xa_air_opt_kb_sar(nth(2, f), k))
    } else {
        let m = nth(2, f);
        let lo = nth(3, f);
        let hi = xa_air_opt_kb_hi(f);
        let exact = ((m >= 0) || (nth(1, f) >= 0));
        let s = al_wrap((nth(1, f) + k));
        xa_air_opt_kb_mk((if al_truthy(&(exact)) { head(f) } else { None }), (if al_truthy(&(exact)) { (if (s > 63) { 63 } else { s }) } else { 0 }), xa_air_opt_kb_sar(m, k), xa_air_opt_kb_sar((if lo.is_none() { -9223372036854775808 } else { lo }), k), xa_air_opt_kb_sar((if hi.is_none() { 9223372036854775807 } else { hi }), k))
    }
}

/// `f >>l k` for k in 0..63: always exact, the shifted mask having its top k bits clear; a non-negative f keeps its
/// shifted bounds.
pub fn xa_air_opt_kb_shr_c(f: Val, k: i64) -> Val {
    if (k == 0) {
        f
    } else if al_eq(head(f), sym("k")) {
        xa_air_opt_kb_k(xa_air_opt_kb_shr(nth(2, f), k))
    } else {
        let lo = nth(3, f);
        let hi = xa_air_opt_kb_hi(f);
        let nonneg = ((!lo.is_none()) && (lo >= 0));
        let s = al_wrap((nth(1, f) + k));
        xa_air_opt_kb_mk(head(f), (if (s > 63) { 63 } else { s }), xa_air_opt_kb_shr(nth(2, f), k), (if al_truthy(&(nonneg)) { xa_air_opt_kb_shr(lo, k) } else { 0 }), (if (al_truthy(&(nonneg)) && (!hi.is_none())) { xa_air_opt_kb_shr(hi, k) } else { None }))
    }
}

/// Shift of f by an unknown count: a right shift keeps a non-negative word within [0, f's bound]; else unknown.
pub fn xa_air_opt_kb_shift_var(opstr: Val, f: Val) -> Val {
    if ((!(opstr == "l.shl")) && (!((nth(3, f)).is_none())) && (nth(3, f) >= 0)) {
        xa_air_opt_kb_mk(None, 0, -1, 0, xa_air_opt_kb_hi(f))
    } else {
        None
    }
}

/// Interval of a + b (sub-p: a - b) when every bound is finite and neither end leaves the word range, as
/// `(lo . hi)`; nil when the operation may wrap.
pub fn xa_air_opt_kb_rng_addsub(a: Val, b: Val, sub_p: Val) -> Val {
    let la = nth(3, a);
    let ha = xa_air_opt_kb_hi(a);
    let lb = nth(3, b);
    let hb = xa_air_opt_kb_hi(b);
    if (la.is_none() || ha.is_none() || lb.is_none() || hb.is_none()) {
        None
    } else {
        let lo = (if al_truthy(&(sub_p)) { (la - hb) } else { (la + lb) });
        let hi = (if al_truthy(&(sub_p)) { (ha - lb) } else { (ha + hb) });
        if (al_truthy(&(xa_air_opt_kb_word_p(lo))) && al_truthy(&(xa_air_opt_kb_word_p(hi)))) {
            cons(lo, hi)
        } else {
            None
        }
    }
}

/// Interval of a * b from its four corner products when all are words (so no product in the box wraps), else nil.
pub fn xa_air_opt_kb_rng_mul(a: Val, b: Val) -> Val {
    let la = nth(3, a);
    let ha = xa_air_opt_kb_hi(a);
    let lb = nth(3, b);
    let hb = xa_air_opt_kb_hi(b);
    if (la.is_none() || ha.is_none() || lb.is_none() || hb.is_none()) {
        None
    } else {
        let p1 = (la * lb);
        let p2 = (la * hb);
        let p3 = (ha * lb);
        let p4 = (ha * hb);
        let lo = xa_air_opt_kb_lo2(xa_air_opt_kb_lo2(p1, p2), xa_air_opt_kb_lo2(p3, p4));
        let hi = xa_air_opt_kb_hi2(xa_air_opt_kb_hi2(p1, p2), xa_air_opt_kb_hi2(p3, p4));
        if (al_truthy(&(xa_air_opt_kb_word_p(lo))) && al_truthy(&(xa_air_opt_kb_word_p(hi)))) {
            cons(lo, hi)
        } else {
            None
        }
    }
}

/// `a op b` for l.add / l.sub / l.mul: constants fold modulo 2^64; otherwise V is its own source with the known
/// trailing zero bits (the fewer of the two for add/sub, their sum for mul) and the exact interval when no wrap
/// is possible.
pub fn xa_air_opt_kb_arith(opstr: Val, a: Val, b: Val) -> Val {
    let ca = xa_air_opt_kb_const(a);
    let cb = xa_air_opt_kb_const(b);
    let mul_p = (opstr == "l.mul");
    let sub_p = (opstr == "l.sub");
    if ((!ca.is_none()) && (!cb.is_none())) {
        xa_air_opt_kb_k(xa_air_opt_kb_wrap((if al_truthy(&(mul_p)) { (ca * cb) } else { (if al_truthy(&(sub_p)) { (ca - cb) } else { (ca + cb) }) })))
    } else {
        let ta = xa_air_opt_kb_tz(nth(2, a));
        let tb = xa_air_opt_kb_tz(nth(2, b));
        let tz = (if al_truthy(&(mul_p)) { al_wrap((ta + tb)) } else { (if (ta < tb) { ta } else { tb }) });
        let r = if al_truthy(&(mul_p)) {
            xa_air_opt_kb_rng_mul(a, b)
        } else {
            xa_air_opt_kb_rng_addsub(a, b, sub_p)
        };
        xa_air_opt_kb_mk(None, 0, xa_air_opt_kb_high_mask(tz), (if r.is_none() { None } else { head(r) }), (if r.is_none() { None } else { tail(r) }))
    }
}

/// `a | b` (or-p) or `a ^ b`: constants fold; otherwise the masks unite, and an OR of two non-negative words is at
/// least the larger lower bound.
pub fn xa_air_opt_kb_orxor(or_p: Val, a: Val, b: Val) -> Val {
    let ca = xa_air_opt_kb_const(a);
    let cb = xa_air_opt_kb_const(b);
    let la = nth(3, a);
    let lb = nth(3, b);
    if ((!ca.is_none()) && (!cb.is_none())) {
        xa_air_opt_kb_k(if al_truthy(&(or_p)) {
            xa_air_opt_kb_or(ca, cb)
        } else {
            xa_air_opt_kb_wrap((xa_air_opt_kb_or(ca, cb) - xa_air_opt_kb_and(ca, cb)))
        })
    } else {
        xa_air_opt_kb_mk(None, 0, xa_air_opt_kb_or(nth(2, a), nth(2, b)), if (al_truthy(&(or_p)) && (!la.is_none()) && (!lb.is_none()) && (la >= 0) && (lb >= 0)) {
            (if (la > lb) { la } else { lb })
        } else {
            None
        }, None)
    }
}

/// Abstract result of a two-operand integer op over operands o0 and o1 (nil when not modelled).
pub fn xa_air_opt_kb_binop(opstr: Val, o0: Val, o1: Val, av_m: Val) -> Val {
    let a = xa_air_opt_kb_opnd_bf(o0, av_m);
    let b = xa_air_opt_kb_opnd_bf(o1, av_m);
    let ca = xa_air_opt_kb_const(a);
    let cb = xa_air_opt_kb_const(b);
    if (a.is_none() || b.is_none()) {
        None
    } else if (opstr == "l.and") {
        if (!cb.is_none()) {
            xa_air_opt_kb_and_c(a, cb)
        } else if (!ca.is_none()) {
            xa_air_opt_kb_and_c(b, ca)
        } else {
            xa_air_opt_kb_and_vv(a, b)
        }
    } else if (opstr == "l.shl") {
        if cb.is_none() {
            None
        } else {
            xa_air_opt_kb_shl_c(a, xa_air_opt_kb_shcount(cb))
        }
    } else if (opstr == "l.sar") {
        if cb.is_none() {
            xa_air_opt_kb_shift_var(opstr, a)
        } else {
            xa_air_opt_kb_sar_c(a, xa_air_opt_kb_shcount(cb))
        }
    } else if (opstr == "l.shr") {
        if cb.is_none() {
            xa_air_opt_kb_shift_var(opstr, a)
        } else {
            xa_air_opt_kb_shr_c(a, xa_air_opt_kb_shcount(cb))
        }
    } else if (opstr == "l.or") {
        xa_air_opt_kb_orxor(true, a, b)
    } else if (opstr == "l.xor") {
        xa_air_opt_kb_orxor(None, a, b)
    } else if ((opstr == "l.add") || (opstr == "l.sub") || (opstr == "l.mul")) {
        xa_air_opt_kb_arith(opstr, a, b)
    } else {
        None
    }
}

/// Width in bits of a narrow integer type (b1 i8 i16 i32), else 0.
pub fn xa_air_opt_kb_width(ty: Val) -> i64 {
    let s = (if ty.is_none() { "" } else { ty.to_string() });
    if (s == "b1") {
        1
    } else if (s == "i8") {
        8
    } else if (s == "i16") {
        16
    } else if (s == "i32") {
        32
    } else {
        0
    }
}

/// `(l.zext (type i64) x)` is in [0, 2^w - 1] and `(l.sext (type i64) x)` in [-2^(w-1), 2^(w-1) - 1] for the
/// width w of x's type.
pub fn xa_air_opt_kb_ext(zext_p: Val, args: Val, valtbl: Val) -> Val {
    let w = xa_air_opt_kb_width(xa_air_v_op_type(nth(1, args), valtbl));
    if (w == 0) {
        None
    } else if al_truthy(&(zext_p)) {
        xa_air_opt_kb_mk(None, 0, (xa_air_opt_kb_pow2(w) - 1), 0, (xa_air_opt_kb_pow2(w) - 1))
    } else {
        xa_air_opt_kb_mk(None, 0, -1, (0 - xa_air_opt_kb_pow2(al_wrap((w - 1)))), (xa_air_opt_kb_pow2(al_wrap((w - 1))) - 1))
    }
}

/// `(l.load (type i64) s (i 6))` reads the length word of string s: a constant for an `h.const` string whose byte
/// length slen-m records. `(l.load (type i64) v (i 3))` on a proven packed vector is non-negative (`[0, 2^50]`).
pub fn xa_air_opt_kb_load(args: Val, slen_m: Val, valtbl: Val) -> Val {
    let ty = head(args);
    let base = nth(1, args);
    let off = nth(2, args);
    if (al_eq(xa_air_v_op_tag(ty), sym("imm-type")) &&
        (xa_air_v_op_arg1(ty).to_string() == "i64") &&
        al_eq(xa_air_v_op_tag(base), sym("var")) &&
        (off == vec![sym("imm-i"), 6])) {
        let n = slen_m.get(xa_air_v_op_arg1(base));
        if n.is_none() {
            None
        } else {
            xa_air_opt_kb_k(n)
        }
    } else if (al_eq(xa_air_v_op_tag(ty), sym("imm-type")) &&
        (xa_air_v_op_arg1(ty).to_string() == "i64") &&
        al_eq(xa_air_v_op_tag(base), sym("var")) &&
        (off == vec![sym("imm-i"), 3]) &&
        al_truthy(&(xa_air_opt_licm_pvec_kind_p(xa_air_v_val_facts(xa_air_v_op_arg1(base), valtbl))))) {
        xa_air_opt_kb_mk(None, 0, 2251799813685247, 0, 1125899906842624)
    } else {
        None
    }
}

/// Abstract value of a `val` constant's word: a fixnum n is n << 3 and nil is 7.
pub fn xa_air_opt_kb_hconst(args: Val) -> Val {
    let a0 = head(args);
    if (al_eq(xa_air_v_op_tag(a0), sym("imm-i")) &&
        numberp(xa_air_v_op_arg1(a0)) &&
        (!f64p(xa_air_v_op_arg1(a0))) &&
        al_truthy(&(xa_air_l_fixnum_fits(xa_air_v_op_arg1(a0))))) {
        xa_air_opt_kb_k(xa_air_opt_kb_wrap((8 * xa_air_v_op_arg1(a0))))
    } else if al_eq(xa_air_v_op_tag(a0), sym("imm-nil")) {
        xa_air_opt_kb_k(7)
    } else {
        None
    }
}

/// Abstract value of the single destination of instruction op/args (nil when unknown): integer ops, the free
/// re-tags `l.val.bits` (same bits) and `l.fix.word` (bits AND -8), `h.refine`, `l.select` and constants.
pub fn xa_air_opt_kb_xfer(opstr: Val, args: Val, av_m: Val, fold_m: Val, slen_m: Val, valtbl: Val) -> Val {
    if (pairp(args) && pairp(tail(args)) && al_truthy(&(xa_air_opt_l_bin_op_p(opstr)))) {
        xa_air_opt_kb_binop(opstr, head(args), nth(1, args), av_m)
    } else if (opstr == "l.val.bits") {
        xa_air_opt_kb_word(head(args), av_m, valtbl)
    } else if (opstr == "l.fix.word") {
        let f = xa_air_opt_kb_opnd_bf(head(args), av_m);
        if f.is_none() {
            None
        } else {
            xa_air_opt_kb_and_c(f, -8)
        }
    } else if (opstr == "h.refine") {
        xa_air_opt_kb_word(head(args), av_m, valtbl)
    } else if (opstr == "h.const") {
        xa_air_opt_kb_hconst(args)
    } else if (opstr == "l.zext") {
        xa_air_opt_kb_ext(true, args, valtbl)
    } else if (opstr == "l.sext") {
        xa_air_opt_kb_ext(None, args, valtbl)
    } else if (opstr == "l.load") {
        xa_air_opt_kb_load(args, slen_m, valtbl)
    } else if ((opstr == "call.rt") && pairp(args)) {
        let rtn = xa_air_v_callee_name(args);
        if (rtn == "rt_b_i32_vec_ref") {
            xa_air_opt_kb_mk(None, 0, -8, -17179869184, 17179869176)
        } else if (rtn == "rt_b_u8_vec_ref") {
            xa_air_opt_kb_mk(None, 0, 2040, 0, 2040)
        } else {
            None
        }
    } else if ((opstr == "l.select") && pairp(args) && pairp(tail(args)) && pairp(tail(tail(args)))) {
        let cv = if al_eq(xa_air_v_op_tag(head(args)), sym("var")) {
            fold_m.get(xa_air_v_op_arg1(head(args)))
        } else {
            None
        };
        if al_eq(cv, sym("true")) {
            xa_air_opt_kb_word(nth(1, args), av_m, valtbl)
        } else if al_eq(cv, sym("false")) {
            xa_air_opt_kb_word(nth(2, args), av_m, valtbl)
        } else {
            xa_air_opt_kb_join(xa_air_opt_kb_word(nth(1, args), av_m, valtbl), xa_air_opt_kb_word(nth(2, args), av_m, valtbl))
        }
    } else {
        None
    }
}

/// Signed `a < b` (or-eq: `a <= b`) decided by the bounds: 'true, 'false or nil.
pub fn xa_air_opt_kb_cmp_lt(a: Val, b: Val, or_eq: Val) -> Val {
    let la = xa_air_opt_kb_lo(a);
    let ha = xa_air_opt_kb_hi(a);
    let lb = xa_air_opt_kb_lo(b);
    let hb = xa_air_opt_kb_hi(b);
    if ((!ha.is_none()) &&
        (!lb.is_none()) &&
        al_truthy(&((if al_truthy(&(or_eq)) { (ha <= lb) } else { (ha < lb) })))) {
        sym("true")
    } else if ((!la.is_none()) &&
        (!hb.is_none()) &&
        al_truthy(&((if al_truthy(&(or_eq)) { (la > hb) } else { (la >= hb) })))) {
        sym("false")
    } else {
        None
    }
}

/// Unsigned `a <u b` (or-eq: `<=u`): the signed test when both words are non-negative, and by sign when exactly one
/// is known negative, a negative word being at least 2^63 unsigned.
pub fn xa_air_opt_kb_cmp_ult(a: Val, b: Val, or_eq: Val) -> Val {
    let la = xa_air_opt_kb_lo(a);
    let ha = xa_air_opt_kb_hi(a);
    let lb = xa_air_opt_kb_lo(b);
    let hb = xa_air_opt_kb_hi(b);
    if ((!la.is_none()) && (la >= 0) && (!lb.is_none()) && (lb >= 0)) {
        xa_air_opt_kb_cmp_lt(a, b, or_eq)
    } else if ((!ha.is_none()) && (ha < 0) && (!lb.is_none()) && (lb >= 0)) {
        sym("false")
    } else if ((!la.is_none()) && (la >= 0) && (!hb.is_none()) && (hb < 0)) {
        sym("true")
    } else {
        None
    }
}

/// `a == b`: false for disjoint ranges or a constant with a bit the other side never sets, true for equal constants.
pub fn xa_air_opt_kb_cmp_eq(a: Val, b: Val) -> Val {
    let ca = xa_air_opt_kb_const(a);
    let cb = xa_air_opt_kb_const(b);
    let la = xa_air_opt_kb_lo(a);
    let ha = xa_air_opt_kb_hi(a);
    let lb = xa_air_opt_kb_lo(b);
    let hb = xa_air_opt_kb_hi(b);
    if ((!ca.is_none()) && (!cb.is_none())) {
        if (ca == cb) {
            sym("true")
        } else {
            sym("false")
        }
    } else if ((!ha.is_none()) && (!lb.is_none()) && (ha < lb)) {
        sym("false")
    } else if ((!hb.is_none()) && (!la.is_none()) && (hb < la)) {
        sym("false")
    } else if ((!ca.is_none()) && (!(al_truthy(&(xa_air_opt_kb_sub_p(ca, xa_air_opt_kb_m(b))))))) {
        sym("false")
    } else if ((!cb.is_none()) && (!(al_truthy(&(xa_air_opt_kb_sub_p(cb, xa_air_opt_kb_m(a))))))) {
        sym("false")
    } else {
        None
    }
}

/// Static truth ('true or 'false) of the integer comparison `a opstr b` from its operands' values, else nil.
pub fn xa_air_opt_kb_cmp(opstr: Val, a: Val, b: Val) -> Val {
    if (a.is_none() || b.is_none()) {
        None
    } else if (opstr == "l.lt") {
        xa_air_opt_kb_cmp_lt(a, b, None)
    } else if (opstr == "l.le") {
        xa_air_opt_kb_cmp_lt(a, b, true)
    } else if (opstr == "l.gt") {
        xa_air_opt_kb_cmp_lt(b, a, None)
    } else if (opstr == "l.ge") {
        xa_air_opt_kb_cmp_lt(b, a, true)
    } else if (opstr == "l.ult") {
        xa_air_opt_kb_cmp_ult(a, b, None)
    } else if (opstr == "l.ule") {
        xa_air_opt_kb_cmp_ult(a, b, true)
    } else if (opstr == "l.ugt") {
        xa_air_opt_kb_cmp_ult(b, a, None)
    } else if (opstr == "l.uge") {
        xa_air_opt_kb_cmp_ult(b, a, true)
    } else if (opstr == "l.eq") {
        xa_air_opt_kb_cmp_eq(a, b)
    } else if (opstr == "l.ne") {
        let r = xa_air_opt_kb_cmp_eq(a, b);
        if al_eq(r, sym("true")) {
            sym("false")
        } else if al_eq(r, sym("false")) {
            sym("true")
        } else {
            None
        }
    } else {
        None
    }
}

/// Integer attribute `key` of an instruction attribute list, else nil.
pub fn xa_air_opt_kb_attr_int(attrs: Val, key: Val) -> Val {
    if (!pairp(attrs)) {
        None
    } else if (pairp(head(attrs)) &&
        (head(head(attrs)).to_string() == key) &&
        pairp(tail(head(attrs))) &&
        numberp(nth(1, head(attrs))) &&
        (!(f64p(nth(1, head(attrs)))))) {
        nth(1, head(attrs))
    } else {
        xa_air_opt_kb_attr_int(tail(attrs), key)
    }
}

/// Marks the targets of the `blk-ref` / `sw-arm` operands of an `h.case` or `h.catch.enter` in spec-m: they are
/// entered without visible edge arguments, so their parameters stay unknown.
pub fn xa_air_opt_kb_mark_refs(args: Val, blkidx: Val, spec_m: Val) -> Val {
    if args.is_none() {
        spec_m
    } else {
        let a = head(args);
        let tag = xa_air_v_op_tag(a);
        let bref = (if al_eq(tag, sym("blk-ref")) { a } else { (if al_eq(tag, sym("sw-arm")) { nth(2, a) } else { None }) });
        let bid = if (pairp(bref) && al_eq(head(bref), sym("blk-ref"))) {
            blkidx.get(xa_air_v_op_arg1(bref))
        } else {
            None
        };
        xa_air_opt_kb_mark_refs(tail(args), blkidx, (if bid.is_none() { spec_m } else { map_put(spec_m, bid, true) }))
    }
}

/// True for the integer ops whose result the rewriter may replace: and/or/xor/add/sub/mul, shifts, extensions and
/// loads.
pub fn xa_air_opt_kb_int_op_p(opstr: Val) -> Val {
    al_or(
        xa_air_opt_l_bin_op_p(opstr),
        || ((opstr == "l.load") || ((opstr == "l.zext") || (opstr == "l.sext")))
    )
}

/// True for an AIR operand that is the immediate `(imm-i c)`.
pub fn xa_air_opt_kb_imm_p(op: Val, c: Val) -> Val {
    (al_eq(xa_air_v_op_tag(op), sym("imm-i")) && (xa_air_v_op_arg1(op) == c))
}

/// True when ins already is the strength-reduction constant form `(l.add (imm-i c) (imm-i 0))`.
pub fn xa_air_opt_kb_const_form_p(ins: Val, c: Val) -> Val {
    let args = xa_air_inst_args(ins);
    if (xa_air_inst_op(ins).to_string() == "l.add") {
        if pairp(args) {
            if pairp(tail(args)) {
                if al_truthy(&(xa_air_opt_kb_imm_p(head(args), c))) {
                    xa_air_opt_kb_imm_p(nth(1, args), 0)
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

/// Operand that a chain link reads, as an SSA name: the non-constant operand of an `l.and` with a constant, the
/// shifted operand of a shift by a constant count, or the operand of a free re-tag; nil for any other instruction.
pub fn xa_air_opt_kb_link_src(ins: Val, av_m: Val) -> Val {
    let op = xa_air_inst_op(ins);
    let opstr = (if stringp(op) { op } else { op.to_string() });
    let args = xa_air_inst_args(ins);
    let a = head(args);
    let b = (if pairp(args) { head(tail(args)) } else { None });
    let va = (if al_eq(xa_air_v_op_tag(a), sym("var")) { xa_air_v_op_arg1(a) } else { None });
    let vb = (if al_eq(xa_air_v_op_tag(b), sym("var")) { xa_air_v_op_arg1(b) } else { None });
    if ((opstr == "l.val.bits") || (opstr == "l.fix.word")) {
        va
    } else if b.is_none() {
        None
    } else if (opstr == "l.and") {
        if ((!va.is_none()) && (!((xa_air_opt_kb_const(xa_air_opt_kb_opnd(b, av_m))).is_none()))) {
            va
        } else if ((!vb.is_none()) && (!((xa_air_opt_kb_const(xa_air_opt_kb_opnd(a, av_m))).is_none()))) {
            vb
        } else {
            None
        }
    } else if ((opstr == "l.shl") || (opstr == "l.sar") || (opstr == "l.shr")) {
        if ((!va.is_none()) && (!((xa_air_opt_kb_const(xa_air_opt_kb_opnd(b, av_m))).is_none()))) {
            va
        } else {
            None
        }
    } else {
        None
    }
}

/// True when instruction ins, whose result has abstract value av, may be rewritten: a constant integer result not
/// yet in constant form, or a link reading a source at least two links back or masking nothing.
pub fn xa_air_opt_kb_cand_p(ins: Val, opstr: Val, av: Val, av_m: Val) -> Val {
    let c = xa_air_opt_kb_const(av);
    if (!al_truthy(&(xa_air_opt_kb_int_op_p(opstr)))) {
        None
    } else if (!c.is_none()) {
        if al_truthy(&(xa_air_l_fixnum_fits(c))) {
            (!(al_truthy(&(xa_air_opt_kb_const_form_p(ins, c)))))
        } else {
            None
        }
    } else {
        let x = xa_air_opt_kb_link_src(ins, av_m);
        let src = xa_air_opt_kb_src(av);
        if (!x.is_none()) {
            if stringp(src) {
                if (!(src == x)) {
                    true
                } else {
                    if (opstr == "l.and") {
                        xa_air_opt_kb_sub_p(xa_air_opt_kb_m(av_m.get(x)), nth(2, av))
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
}

/// Walk step for an `l.*` instruction with one destination: a decided comparison enters fold-m, and an `i64` or
/// `val` result with a known abstract value enters av-m. Returns the new (av-m fold-m slen-m spec-m cand), or nil.
pub fn xa_air_opt_kb_step_l(ins: Val, opstr: Val, valtbl: Val, av_m: Val, fold_m: Val, slen_m: Val, spec_m: Val, cand: Val) -> Val {
    let dsts = xa_air_inst_dsts(ins);
    let args = xa_air_inst_args(ins);
    if (dsts.is_none() || (!tail(dsts).is_none())) {
        None
    } else {
        let dn = xa_air_v_dst_name(head(dsts));
        let dty = xa_air_v_dst_type(head(dsts)).to_string();
        if (dty == "b1") {
            if (pairp(args) && pairp(tail(args)) && al_truthy(&(xa_air_opt_l_cmp_op_p(opstr)))) {
                let tv = xa_air_opt_kb_cmp(opstr, xa_air_opt_kb_word(head(args), av_m, valtbl), xa_air_opt_kb_word(nth(1, args), av_m, valtbl));
                if tv.is_none() {
                    None
                } else {
                    vec![av_m, map_put(fold_m, dn, tv), slen_m, spec_m, true]
                }
            } else {
                None
            }
        } else if ((dty == "i64") || (dty == "val")) {
            if al_truthy(&(xa_air_opt_r2_hoisted_var_p(dn))) {
                None
            } else {
                let av = xa_air_opt_kb_xfer(opstr, args, av_m, fold_m, slen_m, valtbl);
                if av.is_none() {
                    None
                } else {
                    vec![
                        map_put(av_m, dn, av),
                        fold_m,
                        slen_m,
                        spec_m,
                        (if al_truthy(&(cand)) { cand } else { xa_air_opt_kb_cand_p(ins, opstr, av, av_m) })
                    ]
                }
            }
        } else {
            None
        }
    }
}

/// Walk step for an `h.*` instruction: `h.case` / `h.catch.enter` targets enter spec-m, an `h.const` string its
/// length into slen-m, and `h.const` / `h.refine` words into av-m. Returns the new state list, or nil.
pub fn xa_air_opt_kb_step_h(ins: Val, opstr: Val, blkidx: Val, valtbl: Val, av_m: Val, fold_m: Val, slen_m: Val, spec_m: Val, cand: Val) -> Val {
    if ((opstr == "h.case") || (opstr == "h.catch.enter")) {
        vec![av_m, fold_m, slen_m, xa_air_opt_kb_mark_refs(xa_air_inst_args(ins), blkidx, spec_m), cand]
    } else if (!((opstr == "h.const") || (opstr == "h.refine"))) {
        None
    } else {
        let dsts = xa_air_inst_dsts(ins);
        let dn = (if (pairp(dsts) && tail(dsts).is_none()) { xa_air_v_dst_name(head(dsts)) } else { None });
        let sl = if ((!dn.is_none()) && (opstr == "h.const")) {
            xa_air_opt_kb_attr_int(xa_air_inst_attrs(ins), "slen")
        } else {
            None
        };
        let av = if dn.is_none() {
            None
        } else {
            xa_air_opt_kb_xfer(opstr, xa_air_inst_args(ins), av_m, fold_m, slen_m, valtbl)
        };
        if (sl.is_none() && av.is_none()) {
            None
        } else {
            vec![
                (if av.is_none() { av_m } else { map_put(av_m, dn, av) }),
                fold_m,
                (if sl.is_none() { slen_m } else { map_put(slen_m, dn, sl) }),
                spec_m,
                cand
            ]
        }
    }
}

/// Abstract interpretation of insts[i..n), threading (av-m fold-m slen-m spec-m cand); cand records that some
/// rewrite may apply. Returns that list.
pub fn xa_air_opt_kb_insts(insts: Vec<Val>, i: i64, n: i64, blkidx: Val, valtbl: Val, av_m: Val, fold_m: Val, slen_m: Val, spec_m: Val, cand: Val) -> Val {
    if (i >= n) {
        vec![av_m, fold_m, slen_m, spec_m, cand]
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins);
        let opstr = (if stringp(op) { op } else { op.to_string() });
        let c0 = (if (opstr.len() >= 4) { al_at(opstr, 0) } else { 0 });
        let r = (if (c0 == 108) { xa_air_opt_kb_step_l(ins, opstr, valtbl, av_m, fold_m, slen_m, spec_m, cand) } else { (if (c0 == 104) { xa_air_opt_kb_step_h(ins, opstr, blkidx, valtbl, av_m, fold_m, slen_m, spec_m, cand) } else { (if ((c0 == 99) && (opstr == "call.rt")) { xa_air_opt_kb_step_l(ins, opstr, valtbl, av_m, fold_m, slen_m, spec_m, cand) } else { None }) }) });
        if r.is_none() {
            xa_air_opt_kb_insts(insts, al_wrap((i + 1)), n, blkidx, valtbl, av_m, fold_m, slen_m, spec_m, cand)
        } else {
            xa_air_opt_kb_insts(insts, al_wrap((i + 1)), n, blkidx, valtbl, head(r), nth(1, r), nth(2, r), nth(3, r), head(tail(tail(tail(tail(r))))))
        }
    }
}

/// Abstract values of a list of edge arguments, or the symbol `top` when none is known.
pub fn xa_air_opt_kb_arg_avs(args: Val, av_m: Val, valtbl: Val, acc: Val, any: Val) -> Val {
    if args.is_none() {
        if al_truthy(&(any)) {
            reverse(acc)
        } else {
            sym("top")
        }
    } else {
        let av = xa_air_opt_kb_word(head(args), av_m, valtbl);
        xa_air_opt_kb_arg_avs(tail(args), av_m, valtbl, cons(av, acc), (if al_truthy(&(any)) { any } else { (!av.is_none()) }))
    }
}

/// Records one forward edge `bref` (a `blk-ref`) leaving the block of RPO rank r: the target's pend-m entry gains the
/// edge's argument values. Back edges (to a rank at or before r) add nothing; their targets' parameters are unknown.
pub fn xa_air_opt_kb_edge(bref: Val, r: Val, rn: Val, blkidx: Val, av_m: Val, valtbl: Val, pend_m: Val) -> Val {
    let s = if (pairp(bref) && al_eq(head(bref), sym("blk-ref"))) {
        blkidx.get(xa_air_v_op_arg1(bref))
    } else {
        None
    };
    if s.is_none() {
        pend_m
    } else {
        let rs = xa_air_opt_rn_get(rn, s);
        if (rs.is_none() || (rs <= r)) {
            pend_m
        } else {
            let args = xa_air_v_op_arg2(bref);
            map_put(pend_m, s, cons(
                (if args.is_none() { None } else { xa_air_opt_kb_arg_avs(args, av_m, valtbl, None, None) }),
                pend_m.get(s)
            ))
        }
    }
}

/// Records every `blk-ref` and `sw-arm` target among terminator operands as a live edge.
pub fn xa_air_opt_kb_edges_all(args: Val, r: Val, rn: Val, blkidx: Val, av_m: Val, valtbl: Val, pend_m: Val) -> Val {
    if args.is_none() {
        pend_m
    } else {
        let a = head(args);
        let tag = xa_air_v_op_tag(a);
        let bref = (if al_eq(tag, sym("blk-ref")) { a } else { (if al_eq(tag, sym("sw-arm")) { nth(2, a) } else { None }) });
        xa_air_opt_kb_edges_all(tail(args), r, rn, blkidx, av_m, valtbl, if bref.is_none() {
            pend_m
        } else {
            xa_air_opt_kb_edge(bref, r, rn, blkidx, av_m, valtbl, pend_m)
        })
    }
}

/// Records the live out-edges of a terminator: a `br` on a decided condition keeps only its taken edge.
pub fn xa_air_opt_kb_edges(term: Val, r: Val, rn: Val, blkidx: Val, av_m: Val, fold_m: Val, valtbl: Val, pend_m: Val) -> Val {
    let args = (if term.is_none() { None } else { xa_air_term_args(term) });
    let cv = if ((!term.is_none()) &&
            (xa_air_term_op(term).to_string() == "br") &&
            al_eq(xa_air_v_op_tag(head(args)), sym("var"))) {
        fold_m.get(xa_air_v_op_arg1(head(args)))
    } else {
        None
    };
    if al_eq(cv, sym("true")) {
        xa_air_opt_kb_edge(nth(1, args), r, rn, blkidx, av_m, valtbl, pend_m)
    } else if al_eq(cv, sym("false")) {
        xa_air_opt_kb_edge(nth(2, args), r, rn, blkidx, av_m, valtbl, pend_m)
    } else {
        xa_air_opt_kb_edges_all(args, r, rn, blkidx, av_m, valtbl, pend_m)
    }
}

/// True when some edge record is `top` (every argument unknown).
pub fn xa_air_opt_kb_any_top_p(edges: Val) -> Val {
    if edges.is_none() {
        None
    } else if al_eq(head(edges), sym("top")) {
        true
    } else {
        xa_air_opt_kb_any_top_p(tail(edges))
    }
}

/// Join of the head elements of the edge argument lists (nil when there is no edge).
pub fn xa_air_opt_kb_join_heads(edges: Val, acc: Val) -> Val {
    if edges.is_none() {
        acc
    } else if acc.is_none() {
        None
    } else {
        xa_air_opt_kb_join_heads(tail(edges), xa_air_opt_kb_join(acc, head(head(edges))))
    }
}

/// Each edge argument list without its head element.
pub fn xa_air_opt_kb_tails(edges: Val, acc: Val) -> Val {
    if edges.is_none() {
        reverse(acc)
    } else {
        xa_air_opt_kb_tails(tail(edges), cons(tail(head(edges)), acc))
    }
}

/// Extract `(lo . hi)` from a `(range lo hi)` fact on a parameter, or nil.
pub fn xa_air_opt_kb_param_rng(fs: Val) -> Val {
    if fs.is_none() {
        None
    } else if (pairp(head(fs)) &&
        (head(head(fs)).to_string() == "range") &&
        pairp(tail(head(fs))) &&
        pairp(tail(tail(head(fs)))) &&
        numberp(nth(1, head(fs))) &&
        (!(f64p(nth(1, head(fs))))) &&
        numberp(nth(2, head(fs))) &&
        (!(f64p(nth(2, head(fs))))) &&
        (nth(1, head(fs)) <= nth(2, head(fs)))) {
        cons(nth(1, head(fs)), nth(2, head(fs)))
    } else {
        xa_air_opt_kb_param_rng(tail(fs))
    }
}

/// Abstract values of a block's parameters: the join of the live incoming edges' arguments, or for blocks with
/// unknown inputs (edges nil) the declared facts (`fix` on a `val` clears the tag bits; `range` narrows [lo, hi]).
pub fn xa_air_opt_kb_params(params: Val, edges: Val, av_m: Val) -> Val {
    if params.is_none() {
        av_m
    } else {
        let p = head(params);
        let j = (if edges.is_none() { None } else { xa_air_opt_kb_join_heads(tail(edges), head(head(edges))) });
        let fs = xa_air_v_param_facts(p);
        let av = (if (!j.is_none()) { j } else { (if ((xa_air_v_param_type(p).to_string() == "val") && al_truthy(&(xa_air_v_has_fact_p(fs, "fix")))) { {
            let rg = xa_air_opt_kb_param_rng(fs);
            if ((!rg.is_none()) &&
                ((head(rg) * 8) >= -9223372036854775808) &&
                ((tail(rg) * 8) <= 9223372036854775807)) {
                let lo8 = (head(rg) * 8);
                let hi8 = (tail(rg) * 8);
                xa_air_opt_kb_mk(None, 0, (if (lo8 >= 0) { 9223372036854775800 } else { -8 }), lo8, hi8)
            } else {
                vec![None, 0, -8, None, None]
            }
        } } else { None }) });
        xa_air_opt_kb_params(tail(params), (if edges.is_none() { None } else { xa_air_opt_kb_tails(edges, None) }), (if av.is_none() { av_m } else { map_put(av_m, xa_air_v_param_name(p), av) }))
    }
}

/// Marks every target of a terminator operand (`blk-ref` or `sw-arm`) at or before RPO rank r as a back-edge
/// target in back-m.
pub fn xa_air_opt_kb_back_args(args: Val, r: Val, rn: Val, blkidx: Val, back_m: Val) -> Val {
    if args.is_none() {
        back_m
    } else {
        let a = head(args);
        let tag = xa_air_v_op_tag(a);
        let bref = (if al_eq(tag, sym("blk-ref")) { a } else { (if al_eq(tag, sym("sw-arm")) { nth(2, a) } else { None }) });
        let s = if (pairp(bref) && al_eq(head(bref), sym("blk-ref"))) {
            blkidx.get(xa_air_v_op_arg1(bref))
        } else {
            None
        };
        let rs = (if s.is_none() { None } else { xa_air_opt_rn_get(rn, s) });
        xa_air_opt_kb_back_args(tail(args), r, rn, blkidx, (if ((!rs.is_none()) && (rs <= r)) { map_put(back_m, s, true) } else { back_m }))
    }
}

/// spec-m extended by every block a non-terminator instruction of insts[i..n) targets (`h.case` arms, catch handlers).
pub fn xa_air_opt_kb_spec_insts(insts: Vec<Val>, i: i64, n: i64, blkidx: Val, spec_m: Val) -> Val {
    if (i >= n) {
        spec_m
    } else {
        xa_air_opt_kb_spec_insts(insts, al_wrap((i + 1)), n, blkidx, xa_air_opt_kb_mark_refs(xa_air_inst_args(al_vec_ref(insts, i)), blkidx, spec_m))
    }
}

/// Pre-scan of the reachable blocks rpo for instruction-level block targets: such a block is entered with unknown
/// values from wherever its `h.case` or `h.catch.enter` sits, before or after it in RPO.
pub fn xa_air_opt_kb_spec_scan(rpo: Val, blocks: Val, blkidx: Val, spec_m: Val) -> Val {
    if rpo.is_none() {
        spec_m
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blocks, head(rpo)));
        xa_air_opt_kb_spec_scan(tail(rpo), blocks, blkidx, xa_air_opt_kb_spec_insts(insts, 0, insts.len(), blkidx, spec_m))
    }
}

/// Back-edge targets (loop headers) of the reachable blocks rpo.
pub fn xa_air_opt_kb_back(rpo: Val, blocks: Val, rn: Val, blkidx: Val, back_m: Val) -> Val {
    if rpo.is_none() {
        back_m
    } else {
        let b = head(rpo);
        let term = xa_air_blk_term(al_vec_ref(blocks, b));
        xa_air_opt_kb_back(tail(rpo), blocks, rn, blkidx, if term.is_none() {
            back_m
        } else {
            xa_air_opt_kb_back_args(xa_air_term_args(term), xa_air_opt_rn_get(rn, b), rn, blkidx, back_m)
        })
    }
}

/// Forward walk over the blocks rpo. A block is live when it is the entry, a handler, a special target (pre-scanned
/// into spec-m), a back-edge target (its back edge may come from a live block visited later) or has a live forward
/// incoming edge; other blocks are dead and skipped. Returns (av-m fold-m live-m cand).
pub fn xa_air_opt_kb_walk(rpo: Val, blocks: Val, blkidx: Val, rn: Val, valtbl: Val, av_m: Val, fold_m: Val, slen_m: Val, spec_m: Val, pend_m: Val, back_m: Val, live_m: Val, cand: Val) -> Val {
    if rpo.is_none() {
        vec![av_m, fold_m, live_m, cand]
    } else {
        let b = head(rpo);
        let blk = al_vec_ref(blocks, b);
        let edges = pend_m.get(b);
        let special = if (b == 0) {
            true
        } else {
            if spec_m.contains_key(b) {
                true
            } else {
                xa_air_opt_tags_has_p(xa_air_blk_attrs(blk), "handler")
            }
        };
        if ((!al_truthy(&(special))) && edges.is_none() && (!back_m.contains_key(b))) {
            xa_air_opt_kb_walk(tail(rpo), blocks, blkidx, rn, valtbl, av_m, fold_m, slen_m, spec_m, pend_m, back_m, live_m, cand)
        } else {
            let params = xa_air_blk_params(blk);
            let unknown = if al_truthy(&(special)) {
                special
            } else {
                (if back_m.contains_key(b) { true } else { xa_air_opt_kb_any_top_p(edges) })
            };
            let av1 = if params.is_none() {
                av_m
            } else {
                xa_air_opt_kb_params(params, (if al_truthy(&(unknown)) { None } else { edges }), av_m)
            };
            let insts = xa_air_blk_insts(blk);
            let ir = xa_air_opt_kb_insts(insts, 0, insts.len(), blkidx, valtbl, av1, fold_m, slen_m, spec_m, cand);
            let av2 = head(ir);
            let fold2 = nth(1, ir);
            let pend2 = xa_air_opt_kb_edges(xa_air_blk_term(blk), xa_air_opt_rn_get(rn, b), rn, blkidx, av2, fold2, valtbl, pend_m);
            xa_air_opt_kb_walk(tail(rpo), blocks, blkidx, rn, valtbl, av2, fold2, nth(2, ir), nth(3, ir), pend2, back_m, map_put(live_m, b, true), head(tail(tail(tail(tail(ir))))))
        }
    }
}

/// Adds the operand uses of insts[i..n) to uses; a decided comparison's operands are not counted.
pub fn xa_air_opt_kb_count_insts(insts: Vec<Val>, i: i64, n: i64, fold_m: Val, uses: Val) -> Val {
    if (i >= n) {
        uses
    } else {
        let ins = al_vec_ref(insts, i);
        let dsts = xa_air_inst_dsts(ins);
        let folded = (pairp(dsts) && (tail(dsts).is_none() && fold_m.contains_key(xa_air_v_dst_name(head(dsts)))));
        xa_air_opt_kb_count_insts(insts, al_wrap((i + 1)), n, fold_m, if al_truthy(&(folded)) {
            uses
        } else {
            xa_air_opt_count_uses_ops(xa_air_inst_args(ins), uses)
        })
    }
}

/// Use counts over the live blocks of rpo, terminators included.
pub fn xa_air_opt_kb_count(rpo: Val, blocks: Val, live_m: Val, fold_m: Val, uses: Val) -> Val {
    if rpo.is_none() {
        uses
    } else {
        let b = head(rpo);
        if (!live_m.contains_key(b)) {
            xa_air_opt_kb_count(tail(rpo), blocks, live_m, fold_m, uses)
        } else {
            let blk = al_vec_ref(blocks, b);
            let insts = xa_air_blk_insts(blk);
            let term = xa_air_blk_term(blk);
            let u1 = xa_air_opt_kb_count_insts(insts, 0, insts.len(), fold_m, uses);
            xa_air_opt_kb_count(tail(rpo), blocks, live_m, fold_m, (if term.is_none() { u1 } else { xa_air_opt_count_uses_ops(xa_air_term_args(term), u1) }))
        }
    }
}

/// Backward sweep over insts[i] down to index 0: an effect-free instruction whose results are all unused releases
/// its operand uses (decided comparisons never counted theirs).
pub fn xa_air_opt_kb_sweep_insts(insts: Vec<Val>, i: i64, fold_m: Val, uses: Val) -> Val {
    if (i < 0) {
        uses
    } else {
        let ins = al_vec_ref(insts, i);
        let dsts = xa_air_inst_dsts(ins);
        let folded = (pairp(dsts) && (tail(dsts).is_none() && fold_m.contains_key(xa_air_v_dst_name(head(dsts)))));
        xa_air_opt_kb_sweep_insts(insts, al_wrap((i - 1)), fold_m, if ((!al_truthy(&(folded))) && al_truthy(&(xa_air_opt_dce_droppable_p(ins, uses)))) {
            xa_air_opt_dec_uses_ops(xa_air_inst_args(ins), uses)
        } else {
            uses
        })
    }
}

/// Releases the operand uses of dead instructions over the live blocks in reverse RPO (rev-rpo), so that a use count
/// reflects only code that survives dead-code elimination.
pub fn xa_air_opt_kb_sweep(rev_rpo: Val, blocks: Val, live_m: Val, fold_m: Val, uses: Val) -> Val {
    if rev_rpo.is_none() {
        uses
    } else {
        let b = head(rev_rpo);
        xa_air_opt_kb_sweep(tail(rev_rpo), blocks, live_m, fold_m, if live_m.contains_key(b) {
            {
                let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
                xa_air_opt_kb_sweep_insts(insts, al_wrap((insts.len() - 1)), fold_m, uses)
            }
        } else {
            uses
        })
    }
}

/// Machine instructions a chain link costs: re-tags are free, except an `l.fix.word` the backend must mask.
pub fn xa_air_opt_kb_link_cost(ins: Val, av_m: Val) -> i64 {
    let op = xa_air_inst_op(ins);
    let opstr = (if stringp(op) { op } else { op.to_string() });
    if (opstr == "l.val.bits") {
        0
    } else if (opstr == "l.fix.word") {
        if (al_truthy(&(xa_air_opt_tags_has_p(xa_air_inst_attrs(ins), "tag0"))) ||
            al_truthy(&(xa_air_opt_kb_sub_p(xa_air_opt_kb_m(xa_air_opt_kb_opnd(head(xa_air_inst_args(ins)), av_m)), -8)))) {
            0
        } else {
            1
        }
    } else {
        1
    }
}

/// Instructions that die when chain value vn is recomputed from src, added to acc: the links toward src (starting at
/// vn's own operand) that share the source and whose only use is the next link. ctx = (av-m fold-m uses blocks
/// valtbl).
pub fn xa_air_opt_kb_old_cost(vn: Val, src: Val, ctx: Val, acc: i64) -> i64 {
    let av_m = head(ctx);
    let blocks = nth(3, ctx);
    let valtbl = head(tail(tail(tail(tail(ctx)))));
    let ins = xa_air_opt_l_kgf_def(vn, valtbl, blocks);
    let x = (if ins.is_none() { None } else { xa_air_opt_kb_link_src(ins, av_m) });
    let xi = if (x.is_none() || (x == src) || (!((nth(2, ctx)).get(x) == 1))) {
        None
    } else {
        xa_air_opt_l_kgf_def(x, valtbl, blocks)
    };
    if (xi.is_none() ||
        (xa_air_opt_kb_link_src(xi, av_m)).is_none() ||
        (!(xa_air_opt_kb_src(av_m.get(x)) == src))) {
        acc
    } else {
        xa_air_opt_kb_old_cost(x, src, ctx, al_wrap((acc + xa_air_opt_kb_link_cost(xi, av_m))))
    }
}

/// Cheapest canonical form of chain value av = (src s m ...) as (cost op shift mask), or nil when none applies: op
/// 'copy (src itself), 'and (`src & m`), 'sar / 'shr / 'shl (the shift alone already equals the value), 'sar-and /
/// 'shl-and (shift, then mask). A mask outside the sign-extended imm32 range costs one more instruction, and one
/// outside the fixnum range is never emitted. A tagged value (tag bits known zero) must end in an instruction the
/// MIR verifier's R1 rule accepts as a fixnum witness: a mask with clear tag bits, a left shift by 3 or more, or a
/// copy of the source when src-bits says it is the word of a `val` (never a bare right shift or short left shift).
pub fn xa_air_opt_kb_plan(av: Val, av_m: Val, src_bits: Val) -> Val {
    let src = head(av);
    let s = nth(1, av);
    let m = nth(2, av);
    let poss = xa_air_opt_kb_m(av_m.get(src));
    let tagged = xa_air_opt_kb_sub_p(m, -8);
    let mc = (if al_truthy(&(xa_air_opt_kb_imm32_p(m))) { 1 } else { (if al_truthy(&(xa_air_l_fixnum_fits(m))) { 2 } else { 0 }) });
    if (s == 0) {
        if (al_truthy(&(xa_air_opt_kb_sub_p(poss, m))) &&
            ((!al_truthy(&(tagged))) || al_truthy(&(src_bits)))) {
            vec![0, sym("copy"), 0, m]
        } else if (mc == 0) {
            None
        } else {
            vec![mc, sym("and"), 0, m]
        }
    } else if (s > 0) {
        if ((!al_truthy(&(tagged))) && al_truthy(&(xa_air_opt_kb_sub_p(xa_air_opt_kb_sar(poss, s), m)))) {
            vec![1, sym("sar"), s, m]
        } else if ((!al_truthy(&(tagged))) &&
            al_truthy(&(xa_air_opt_kb_sub_p(xa_air_opt_kb_shr(poss, s), m))) &&
            (xa_air_opt_kb_shr(m, al_wrap((64 - s))) == 0)) {
            vec![1, sym("shr"), s, m]
        } else if (mc == 0) {
            None
        } else {
            vec![al_wrap((1 + mc)), sym("sar-and"), s, m]
        }
    } else if (al_truthy(&(xa_air_opt_kb_sub_p(xa_air_opt_kb_shl(poss, al_wrap((0 - s))), m))) &&
        ((!al_truthy(&(tagged))) || (s <= -3))) {
        vec![1, sym("shl"), al_wrap((0 - s)), m]
    } else if (mc == 0) {
        None
    } else {
        vec![al_wrap((1 + mc)), sym("shl-and"), al_wrap((0 - s)), m]
    }
}

/// Prepends the instructions of plan pl (from source src into ins's destination) to the reversed list acc, with a
/// fresh temporary for the shift of a two-step plan; returns (acc . tmp).
pub fn xa_air_opt_kb_emit(pl: Val, src: Val, ins: Val, valtbl: Val, tmp: Val, acc: Val) -> Val {
    let dsts = xa_air_inst_dsts(ins);
    let facts = xa_air_inst_facts(ins);
    let isrc = xa_air_inst_src(ins);
    let kind = nth(1, pl);
    let sv = vec![sym("var"), src];
    let sh = vec![sym("imm-i"), nth(2, pl)];
    let mk = vec![sym("imm-i"), nth(3, pl)];
    if al_eq(kind, sym("copy")) {
        cons(
            cons(xa_air_mk_inst(dsts, "l.add", vec![sv, vec![sym("imm-i"), 0]], facts, isrc, None), acc),
            tmp
        )
    } else if al_eq(kind, sym("and")) {
        cons(cons(xa_air_mk_inst(dsts, "l.and", vec![sv, mk], facts, isrc, None), acc), tmp)
    } else if al_eq(kind, sym("sar")) {
        cons(cons(xa_air_mk_inst(dsts, "l.sar", vec![sv, sh], facts, isrc, None), acc), tmp)
    } else if al_eq(kind, sym("shr")) {
        cons(cons(xa_air_mk_inst(dsts, "l.shr", vec![sv, sh], facts, isrc, None), acc), tmp)
    } else if al_eq(kind, sym("shl")) {
        cons(cons(xa_air_mk_inst(dsts, "l.shl", vec![sv, sh], facts, isrc, None), acc), tmp)
    } else {
        let fr = xa_air_opt_fresh_var("kb_", tmp, valtbl);
        let t1 = xa_air_mk_inst(
            vec![vec![head(fr), "i64"]],
            (if al_eq(kind, sym("sar-and")) { "l.sar" } else { "l.shl" }),
            vec![sv, sh],
            None,
            isrc,
            None
        );
        let t2 = xa_air_mk_inst(dsts, "l.and", vec![vec![sym("var"), head(fr)], mk], facts, isrc, None);
        cons(cons(t2, cons(t1, acc)), tail(fr))
    }
}

/// Rewrites one `i64` result dn of ins with abstract value av: a constant becomes the constant form, and a chain
/// value whose plan is cheaper than the links that die is recomputed from its source. Returns (acc . tmp), or nil
/// when ins stays.
pub fn xa_air_opt_kb_rw_int(ins: Val, dn: Val, av: Val, ctx: Val, tmp: Val, acc: Val) -> Val {
    let av_m = head(ctx);
    let c = xa_air_opt_kb_const(av);
    let src = xa_air_opt_kb_src(av);
    if (!((nth(2, ctx)).contains_key(dn))) {
        None
    } else if (!c.is_none()) {
        if ((!al_truthy(&(xa_air_l_fixnum_fits(c)))) || al_truthy(&(xa_air_opt_kb_const_form_p(ins, c)))) {
            None
        } else {
            cons(
                cons(
                    xa_air_mk_inst(
                        xa_air_inst_dsts(ins),
                        "l.add",
                        vec![vec![sym("imm-i"), c], vec![sym("imm-i"), 0]],
                        xa_air_inst_facts(ins),
                        xa_air_inst_src(ins),
                        None
                    ),
                    acc
                ),
                tmp
            )
        }
    } else if ((!stringp(src)) || (src == dn) || (xa_air_opt_kb_link_src(ins, av_m)).is_none()) {
        None
    } else {
        let valtbl = head(tail(tail(tail(tail(ctx)))));
        let d = xa_air_opt_kb_def_of(vec![sym("var"), src], valtbl, nth(3, ctx));
        let pl = xa_air_opt_kb_plan(av, av_m, (pairp(d) && (head(d) == "l.val.bits")));
        if ((!pl.is_none()) && (head(pl) < xa_air_opt_kb_old_cost(dn, src, ctx, 1))) {
            xa_air_opt_kb_emit(pl, src, ins, valtbl, tmp, acc)
        } else {
            None
        }
    }
}

/// Rewrites insts[i..n) under ctx = (av-m fold-m uses blocks valtbl): decided comparisons become b1 constants, then
/// constant and chain results as above. Returns (insts-or-nil . tmp), nil when unchanged.
pub fn xa_air_opt_kb_rw_insts(insts: Vec<Val>, i: i64, n: i64, ctx: Val, tmp: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        cons((if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { None }), tmp)
    } else {
        let ins = al_vec_ref(insts, i);
        let dsts = xa_air_inst_dsts(ins);
        let dn = (if (pairp(dsts) && tail(dsts).is_none()) { xa_air_v_dst_name(head(dsts)) } else { None });
        let op = xa_air_inst_op(ins);
        let opstr = (if stringp(op) { op } else { op.to_string() });
        let tv = (if dn.is_none() { None } else { (nth(1, ctx)).get(dn) });
        let r = (if dn.is_none() { None } else { (if (!tv.is_none()) { cons(
            cons(
                xa_air_opt_l_b1_fold_inst(
                    dsts,
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins),
                    al_eq(tv, sym("true"))
                ),
                acc
            ),
            tmp
        ) } else { (if ((xa_air_v_dst_type(head(dsts)).to_string() == "i64") &&
            al_truthy(&(xa_air_opt_kb_int_op_p(opstr)))) { {
            let av = head(ctx).get(dn);
            if av.is_none() {
                None
            } else {
                xa_air_opt_kb_rw_int(ins, dn, av, ctx, tmp, acc)
            }
        } } else { None }) }) });
        if r.is_none() {
            xa_air_opt_kb_rw_insts(insts, al_wrap((i + 1)), n, ctx, tmp, cons(ins, acc), chg)
        } else {
            xa_air_opt_kb_rw_insts(insts, al_wrap((i + 1)), n, ctx, tail(r), head(r), true)
        }
    }
}

/// Rewrites the live blocks of rpo, turning each `br` on a decided condition into a jump to its taken target, so the
/// CFG keeps exactly the edges the walk found live and every value a rewrite reads still dominates its use. Returns
/// (changed-block-map tmp folded), the map from block index to new block and whether a terminator folded.
pub fn xa_air_opt_kb_rw_blks(rpo: Val, blocks: Val, live_m: Val, ctx: Val, tmp: Val, blks_m: Val, folded: Val) -> Val {
    if rpo.is_none() {
        vec![blks_m, tmp, folded]
    } else {
        let b = head(rpo);
        if (!live_m.contains_key(b)) {
            xa_air_opt_kb_rw_blks(tail(rpo), blocks, live_m, ctx, tmp, blks_m, folded)
        } else {
            let blk = al_vec_ref(blocks, b);
            let insts = xa_air_blk_insts(blk);
            let r = xa_air_opt_kb_rw_insts(insts, 0, insts.len(), ctx, tmp, None, None);
            let term = xa_air_blk_term(blk);
            let nterm = xa_air_opt_cfold_term(term, nth(1, ctx));
            let tchg = (!(al_eq(nterm, term)));
            xa_air_opt_kb_rw_blks(tail(rpo), blocks, live_m, ctx, tail(r), if (head(r).is_none() && (!al_truthy(&(tchg)))) {
                blks_m
            } else {
                map_put(blks_m, b, xa_air_mk_blk(
                    xa_air_blk_id(blk),
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    (if head(r).is_none() { insts } else { head(r) }),
                    nterm,
                    xa_air_blk_attrs(blk)
                ))
            }, (if al_truthy(&(folded)) { folded } else { tchg }))
        }
    }
}

/// True for an and or shift whose second operand (for an `l.and`, either operand) is an `imm-i`: a chain link shape.
pub fn xa_air_opt_kb_link_shape_p(opstr: Val, args: Val) -> Val {
    (
        pairp(args) &&
        (
            pairp(tail(args)) &&
            (
                (
                    (opstr == "l.and") &&
                    (
                        al_eq(xa_air_v_op_tag(head(args)), sym("imm-i")) ||
                        al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i"))
                    )
                ) ||
                (
                    ((opstr == "l.sar") || ((opstr == "l.shr") || (opstr == "l.shl"))) &&
                    al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i"))
                )
            )
        )
    )
}

/// Defining op and instruction of SSA operand op, as (opstr . ins), or nil for params, immediates and unknown names.
pub fn xa_air_opt_kb_def_of(op: Val, valtbl: Val, blocks: Val) -> Val {
    if (!(al_eq(xa_air_v_op_tag(op), sym("var")))) {
        None
    } else {
        let ins = xa_air_opt_l_kgf_def(xa_air_v_op_arg1(op), valtbl, blocks);
        if ins.is_none() {
            None
        } else {
            cons(xa_air_opt_l_kgf_op(ins), ins)
        }
    }
}

/// Instruction among the three before insts[i] that defines SSA operand op, as (index . ins), or nil.
pub fn xa_air_opt_kb_near_ins(insts: Vec<Val>, i: i64, op: Val) -> Val {
    let j = if al_eq(xa_air_v_op_tag(op), sym("var")) {
        xa_air_opt_kb_near_def(insts, i, xa_air_v_op_arg1(op), 3)
    } else {
        -1
    };
    if (j < 0) {
        None
    } else {
        cons(j, al_vec_ref(insts, j))
    }
}

/// Opcode string of instruction ins.
pub fn xa_air_opt_kb_op_of(ins: Val) -> Val {
    let op = xa_air_inst_op(ins);
    if stringp(op) {
        op
    } else {
        op.to_string()
    }
}

/// True when the link insts[i] reads a value computed just before it by another link, directly or through an
/// `l.val.bits` of an `l.fix.word` (each definition within three instructions of its use, as the lowering emits
/// chains). Chains spread further apart are still folded when another reason brings the function to the walk.
pub fn xa_air_opt_kb_chain_p(insts: Vec<Val>, i: i64, args: Val) -> Val {
    let x = (if al_eq(xa_air_v_op_tag(head(args)), sym("var")) { head(args) } else { nth(1, args) });
    let d = xa_air_opt_kb_near_ins(insts, i, x);
    let op = (if d.is_none() { "" } else { xa_air_opt_kb_op_of(tail(d)) });
    let d2 = if (op == "l.val.bits") {
        xa_air_opt_kb_near_ins(insts, head(d), head(xa_air_inst_args(tail(d))))
    } else {
        None
    };
    let d3 = if (pairp(d2) && (xa_air_opt_kb_op_of(tail(d2)) == "l.fix.word")) {
        xa_air_opt_kb_near_ins(insts, head(d2), head(xa_air_inst_args(tail(d2))))
    } else {
        d
    };
    if pairp(d3) {
        al_or(
            xa_air_opt_kb_link_shape_p(xa_air_opt_kb_op_of(tail(d3)), xa_air_inst_args(tail(d3))),
            || (xa_air_opt_kb_op_of(tail(d3)) == "l.mul")
        )
    } else {
        None
    }
}

/// True for `(l.load (type i64) v (i 6))` reading the length word of an `h.const` string with a recorded length.
pub fn xa_air_opt_kb_const_len_load_p(args: Val, valtbl: Val, blocks: Val) -> Val {
    if pairp(args) {
        if pairp(tail(args)) {
            if pairp(tail(tail(args))) {
                if (nth(2, args) == vec![sym("imm-i"), 6]) {
                    {
                        let d = xa_air_opt_kb_def_of(nth(1, args), valtbl, blocks);
                        (
                            pairp(d) &&
                            (
                                (head(d) == "h.const") &&
                                (!((xa_air_opt_kb_attr_int(xa_air_inst_attrs(tail(d)), "slen")).is_none()))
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

/// Opcodes whose result range can decide a comparison by themselves (masks, shifts, extensions, arithmetic).
pub fn xa_air_opt_kb_range_op_p(opstr: Val) -> Val {
    (
        (opstr == "l.and") ||
        (
            (opstr == "l.shr") ||
            (
                (opstr == "l.sar") ||
                (
                    (opstr == "l.shl") ||
                    (
                        (opstr == "l.zext") ||
                        (
                            (opstr == "l.add") ||
                            ((opstr == "l.sub") || ((opstr == "l.mul") || ((opstr == "l.or") || (opstr == "l.xor"))))
                        )
                    )
                )
            )
        )
    )
}

/// Index of the instruction among the k before insts[i] whose single destination is name, or -1.
pub fn xa_air_opt_kb_near_def(insts: Vec<Val>, i: i64, name: Val, k: i64) -> i64 {
    if ((k <= 0) || (i <= 0)) {
        -1
    } else if al_truthy(&({
        let ds = xa_air_inst_dsts(al_vec_ref(insts, al_wrap((i - 1))));
        (pairp(ds) && (tail(ds).is_none() && (xa_air_v_dst_name(head(ds)) == name)))
    })) {
        al_wrap((i - 1))
    } else {
        xa_air_opt_kb_near_def(insts, al_wrap((i - 1)), name, al_wrap((k - 1)))
    }
}

/// Abstract value of operand v at insts[i] from the definitions just before it (each within three instructions of its
/// use, at most depth deep): range ops and the `l.fix.word` / `l.val.bits` re-tags of the lowering, every other input
/// unknown. The scan's cheap view of a value the walk computes at least as precisely.
pub fn xa_air_opt_kb_near_av(insts: Vec<Val>, i: i64, v: Val, valtbl: Val, depth: i64) -> Val {
    let j = if ((depth > 0) && al_eq(xa_air_v_op_tag(v), sym("var"))) {
        xa_air_opt_kb_near_def(insts, i, xa_air_v_op_arg1(v), 3)
    } else {
        -1
    };
    let d = (if (j < 0) { None } else { al_vec_ref(insts, j) });
    let op0 = (if d.is_none() { "" } else { xa_air_inst_op(d) });
    let op = (if stringp(op0) { op0 } else { op0.to_string() });
    if (!(al_eq(xa_air_v_op_tag(v), sym("var")))) {
        xa_air_opt_kb_opnd(v, HashMap::new())
    } else if (op == "call.rt") {
        xa_air_opt_kb_xfer(op, xa_air_inst_args(d), HashMap::new(), HashMap::new(), HashMap::new(), valtbl)
    } else if (d.is_none() ||
        (!(al_truthy(&(xa_air_opt_kb_range_op_p(op))) || (op == "l.fix.word") || (op == "l.val.bits")))) {
        None
    } else {
        let args = xa_air_inst_args(d);
        xa_air_opt_kb_xfer(op, args, xa_air_opt_kb_near_args(insts, j, args, valtbl, al_wrap((depth - 1)), HashMap::new()), HashMap::new(), HashMap::new(), valtbl)
    }
}

/// av-m holding the near abstract value (xa-air-opt-kb-near-av) at insts[j] of every SSA operand among args.
pub fn xa_air_opt_kb_near_args(insts: Vec<Val>, j: i64, args: Val, valtbl: Val, depth: i64, av_m: Val) -> Val {
    if args.is_none() {
        av_m
    } else if al_eq(xa_air_v_op_tag(head(args)), sym("var")) {
        let av = xa_air_opt_kb_near_av(insts, j, head(args), valtbl, depth);
        xa_air_opt_kb_near_args(insts, j, tail(args), valtbl, depth, (if av.is_none() { av_m } else { map_put(av_m, xa_air_v_op_arg1(head(args)), av) }))
    } else {
        xa_air_opt_kb_near_args(insts, j, tail(args), valtbl, depth, av_m)
    }
}

/// True when operand v of insts[i] is a tag extraction `(l.and w (i m))` with 0 <= m <= 7 computed just before it:
/// its test depends on w's tag bits, which the cheap scan never knows, so no abstract value is built for it.
pub fn xa_air_opt_kb_tag_test_p(insts: Vec<Val>, i: i64, v: Val) -> Val {
    let d = xa_air_opt_kb_near_ins(insts, i, v);
    let args = (if d.is_none() { None } else { xa_air_inst_args(tail(d)) });
    let b = (if (pairp(args) && pairp(tail(args))) { nth(1, args) } else { None });
    (
        pairp(d) &&
        (
            (xa_air_opt_kb_op_of(tail(d)) == "l.and") &&
            (
                al_eq(xa_air_v_op_tag(b), sym("imm-i")) &&
                (
                    numberp(xa_air_v_op_arg1(b)) &&
                    ((!f64p(xa_air_v_op_arg1(b))) && ((xa_air_v_op_arg1(b) >= 0) && (xa_air_v_op_arg1(b) <= 7)))
                )
            )
        )
    )
}

/// Single-step abstract value of SSA operand v from its global defining instruction in valtbl/blocks (used when the
/// local near-def window misses a cross-block definition such as a masked slice index checked in a later block).
pub fn xa_air_opt_kb_def_av(v: Val, valtbl: Val, blocks: Val) -> Val {
    let d = xa_air_opt_kb_def_of(v, valtbl, blocks);
    if d.is_none() {
        None
    } else {
        let op = head(d);
        let args = xa_air_inst_args(tail(d));
        if ((op == "l.and") ||
            (op == "l.shr") ||
            (op == "l.sar") ||
            (op == "l.shl") ||
            (op == "l.mul") ||
            (op == "l.zext") ||
            (op == "l.sext") ||
            (op == "call.rt")) {
            xa_air_opt_kb_xfer(op, args, HashMap::new(), HashMap::new(), HashMap::new(), valtbl)
        } else {
            None
        }
    }
}

/// True for an integer comparison insts[i] against an immediate that the near abstract value of its other operand
/// (a mask, shift, extension or arithmetic result computed just before it, or its cross-block defining instruction)
/// already decides, so the walk will fold it.
pub fn xa_air_opt_kb_cmp_decided_p(opstr: Val, insts: Vec<Val>, i: i64, valtbl: Val, blocks: Val) -> Val {
    let args = xa_air_inst_args(al_vec_ref(insts, i));
    if pairp(args) {
        if pairp(tail(args)) {
            {
                let a = head(args);
                let b = nth(1, args);
                let imm_b = al_eq(xa_air_v_op_tag(b), sym("imm-i"));
                let v = (if al_truthy(&(imm_b)) { a } else { (if al_eq(xa_air_v_op_tag(a), sym("imm-i")) { b } else { None }) });
                let av0 = if (v.is_none() || al_truthy(&(xa_air_opt_kb_tag_test_p(insts, i, v)))) {
                    None
                } else {
                    xa_air_opt_kb_near_av(insts, i, v, valtbl, 6)
                };
                let av = (if ((!av0.is_none()) || v.is_none()) { av0 } else { xa_air_opt_kb_def_av(v, valtbl, blocks) });
                let k = if av.is_none() {
                    None
                } else {
                    xa_air_opt_kb_opnd((if al_truthy(&(imm_b)) { b } else { a }), HashMap::new())
                };
                (
                    (!av.is_none()) &&
                    (!((if al_truthy(&(imm_b)) {
                        xa_air_opt_kb_cmp(opstr, av, k)
                    } else {
                        xa_air_opt_kb_cmp(opstr, k, av)
                    }).is_none()))
                )
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// True for the integer comparison opcodes xa-air-opt-kb-cmp decides (c2 is the opcode's third character).
pub fn xa_air_opt_kb_cmp_op_p(opstr: Val, c2: i64) -> Val {
    (
        (opstr.len() <= 5) &&
        (
            (al_at(opstr, 0) == 108) &&
            (
                ((c2 == 108) || ((c2 == 103) || ((c2 == 101) || ((c2 == 110) || (c2 == 117))))) &&
                (
                    (opstr == "l.lt") ||
                    (
                        (opstr == "l.le") ||
                        (
                            (opstr == "l.gt") ||
                            (
                                (opstr == "l.ge") ||
                                (
                                    (opstr == "l.eq") ||
                                    (
                                        (opstr == "l.ne") ||
                                        ((opstr == "l.ult") || ((opstr == "l.ule") || ((opstr == "l.ugt") || (opstr == "l.uge"))))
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

/// Scan of insts[i..n) accumulating flag bits: 1 for a reason to analyze (the length load of a constant string, so a
/// bounds check may fold; a link fed by another link, so a chain may fold; or a comparison its operands' local values
/// decide), 2 for an `h.case` or `h.catch.enter`, whose targets the RPO must follow.
pub fn xa_air_opt_kb_scan_insts(insts: Vec<Val>, i: i64, n: i64, valtbl: Val, blocks: Val, flags: i64) -> i64 {
    if (i >= n) {
        flags
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins);
        let opstr = (if stringp(op) { op } else { op.to_string() });
        let c2 = (if (opstr.len() >= 4) { al_at(opstr, 2) } else { 0 });
        if ((c2 == 99) && (((opstr.len() == 6) && (opstr == "h.case")) || (opstr == "h.catch.enter"))) {
            xa_air_opt_kb_scan_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, (flags | 2))
        } else if (((flags & 1) == 0) &&
            (((c2 == 108) &&
                    (opstr == "l.load") &&
                    al_truthy(&(xa_air_opt_kb_const_len_load_p(xa_air_inst_args(ins), valtbl, blocks)))) ||
                (((c2 == 97) || (c2 == 115)) &&
                    al_truthy(&(xa_air_opt_kb_link_shape_p(opstr, xa_air_inst_args(ins)))) &&
                    al_truthy(&(xa_air_opt_kb_chain_p(insts, i, xa_air_inst_args(ins))))) ||
                al_truthy(&(xa_air_opt_r2_kb_mul_trig_p(opstr, c2, ins, valtbl, blocks))) ||
                (al_truthy(&(xa_air_opt_kb_cmp_op_p(opstr, c2))) &&
                    al_truthy(&(xa_air_opt_kb_cmp_decided_p(opstr, insts, i, valtbl, blocks)))))) {
            xa_air_opt_kb_scan_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, (flags | 1))
        } else {
            xa_air_opt_kb_scan_insts(insts, al_wrap((i + 1)), n, valtbl, blocks, flags)
        }
    }
}

/// xa-air-opt-kb-scan-insts over blocks[b..nb).
pub fn xa_air_opt_kb_scan(blocks: Vec<Val>, b: i64, nb: i64, valtbl: Val, flags: i64) -> i64 {
    if (b >= nb) {
        flags
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
        xa_air_opt_kb_scan(blocks, al_wrap((b + 1)), nb, valtbl, xa_air_opt_kb_scan_insts(insts, 0, insts.len(), valtbl, blocks, flags))
    }
}

/// Counts uses and rewrites the live blocks of a walked function (wr = (av-m fold-m live-m cand)); returns the rebuilt
/// function, or fn itself when nothing changes. When a branch folded, the blocks it orphaned are pruned at once
/// (xa-air-opt-l-cfg-dce), so the result passes the AIR verifier with no catch handler left untargeted.
pub fn xa_air_opt_kb_apply(fn_: Val, blocks: Val, blkidx: Val, valtbl: Val, rpo: Val, wr: Val) -> Val {
    let live_m = nth(2, wr);
    let fold_m = nth(1, wr);
    let u0 = xa_air_opt_kb_count(rpo, blocks, live_m, fold_m, HashMap::new());
    let uses = xa_air_opt_kb_sweep(reverse(rpo), blocks, live_m, fold_m, u0);
    let rw = xa_air_opt_kb_rw_blks(rpo, blocks, live_m, vec![head(wr), fold_m, uses, blocks, valtbl], 0, HashMap::new(), None);
    if (head(rw).len() == 0) {
        fn_
    } else if al_truthy(&(nth(2, rw))) {
        xa_air_opt_l_cfg_dce(
            xa_air_opt_rebuild_fn_bi(
                fn_,
                xa_air_opt_h_merge_blks(blocks, 0, blocks.len(), head(rw), None),
                blkidx
            )
        )
    } else {
        xa_air_opt_rebuild_fn_bi(
            fn_,
            xa_air_opt_h_merge_blks(blocks, 0, blocks.len(), head(rw), None),
            blkidx
        )
    }
}

/// AIR-L known-bits pass over one function (see the module header): folds the comparisons, constants and and/shift
/// chains its analysis decides and returns the rebuilt function, or fn itself when nothing changes. Functions with
/// neither a constant string nor a link chain are skipped, and the rewrite phase runs only when the walk saw a
/// candidate.
pub fn xa_air_opt_kb_fn(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    let valtbl = xa_air_fn_valtbl(fn_);
    let flags = (if (nb == 0) { 0 } else { xa_air_opt_kb_scan(blocks, 0, nb, valtbl, 0) });
    if ((flags & 1) == 0) {
        fn_
    } else {
        let blkidx = xa_air_fn_blkidx(fn_);
        let rr = xa_air_opt_blks_rpo_opt(
            blocks,
            blkidx,
            (if ((flags & 2) == 2) { true } else { xa_air_opt_has_handler_p(blocks, 0, nb) })
        );
        let rpo = head(rr);
        let rn = tail(rr);
        let back_m = xa_air_opt_kb_back(rpo, blocks, rn, blkidx, HashMap::new());
        let spec_m = if ((flags & 2) == 2) {
            xa_air_opt_kb_spec_scan(rpo, blocks, blkidx, HashMap::new())
        } else {
            HashMap::new()
        };
        let wr = xa_air_opt_kb_walk(rpo, blocks, blkidx, rn, valtbl, HashMap::new(), HashMap::new(), HashMap::new(), spec_m, HashMap::new(), back_m, HashMap::new(), None);
        if (nth(3, wr)).is_none() {
            fn_
        } else {
            xa_air_opt_kb_apply(fn_, blocks, blkidx, valtbl, rpo, wr)
        }
    }
}

/// Self-test assertion: nil on pass, the check name on failure.
pub fn xa_air_opt_kb_st_check(ok: Val, name: Val) -> Val {
    if al_truthy(&(ok)) {
        None
    } else {
        name
    }
}

/// Concrete AIR-L result of `op` ('and 'shl 'sar 'shr) with immediate k on word x, computed directly from the
/// definitions (mod 2^64 product, floor quotients, bitwise AND) as the reference for the abstract transfers.
pub fn xa_air_opt_kb_st_conc(op: Val, k: Val, x: Val) -> Val {
    if al_eq(op, sym("and")) {
        xa_air_opt_kb_and(x, xa_air_opt_kb_wrap(k))
    } else if al_eq(op, sym("shl")) {
        xa_air_opt_kb_wrap((x * xa_air_opt_kb_pow2(al_mod(k, 64))))
    } else if al_eq(op, sym("sar")) {
        al_div(x, xa_air_opt_kb_pow2(al_mod(k, 64)))
    } else {
        al_div(xa_air_opt_kb_u64(x), xa_air_opt_kb_pow2(al_mod(k, 64)))
    }
}

/// Abstract transfer of `op` with immediate k over abstract value f (a bitfield).
pub fn xa_air_opt_kb_st_abs(op: Val, k: Val, f: Val) -> Val {
    if al_eq(op, sym("and")) {
        xa_air_opt_kb_and_c(f, xa_air_opt_kb_wrap(k))
    } else if al_eq(op, sym("shl")) {
        xa_air_opt_kb_shl_c(f, xa_air_opt_kb_shcount(k))
    } else if al_eq(op, sym("sar")) {
        xa_air_opt_kb_sar_c(f, xa_air_opt_kb_shcount(k))
    } else {
        xa_air_opt_kb_shr_c(f, xa_air_opt_kb_shcount(k))
    }
}

/// Folds a chain of (op . k) steps over the concrete word x and over its abstract value av; returns
/// (concrete . abstract), the abstract side nil once it is unknown (nil, or self-sourced: the result is checked by
/// mask and bounds only).
pub fn xa_air_opt_kb_st_run(steps: Val, x: Val, av: Val) -> Val {
    if steps.is_none() {
        cons(x, av)
    } else {
        let st = head(steps);
        let cx = xa_air_opt_kb_st_conc(head(st), tail(st), x);
        let f = (if av.is_none() { None } else { (if head(av).is_none() { xa_air_opt_kb_bf("self", av) } else { av }) });
        let ax = (if f.is_none() { None } else { xa_air_opt_kb_st_abs(head(st), tail(st), f) });
        xa_air_opt_kb_st_run(tail(steps), cx, (if (pairp(ax) && (head(ax) == "self")) { cons(None, tail(ax)) } else { ax }))
    }
}

/// True when concrete word v is a member of abstract value av for source word x (named "x"): inside the bounds, no
/// bit outside the mask, and equal to the canonical shift-and-mask of x for a source "x" (or to the constant).
pub fn xa_air_opt_kb_st_member_p(v: Val, av: Val, x: Val) -> Val {
    let lo = xa_air_opt_kb_lo(av);
    let hi = xa_air_opt_kb_hi(av);
    let src = xa_air_opt_kb_src(av);
    let s = xa_air_opt_kb_s(av);
    let m = xa_air_opt_kb_m(av);
    if (lo.is_none() || (v >= lo)) {
        if (hi.is_none() || (v <= hi)) {
            if al_truthy(&(xa_air_opt_kb_sub_p(v, m))) {
                (if al_eq(src, sym("k")) { (v == m) } else { (if (src == "x") { (v == xa_air_opt_kb_and((if (s >= 0) { xa_air_opt_kb_sar(x, s) } else { xa_air_opt_kb_shl(x, al_wrap((0 - s))) }), m)) } else { true }) })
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

/// Checks every chain over every word of xs against its abstract fold (see xa-air-opt-kb-st-xs); returns the
/// accumulated failing check names.
pub fn xa_air_opt_kb_st_chains(chains: Val, xs: Val, ranged: Val, acc: Val) -> Val {
    if chains.is_none() {
        acc
    } else {
        xa_air_opt_kb_st_chains(tail(chains), xs, ranged, xa_air_opt_kb_st_xs(head(chains), xs, ranged, acc))
    }
}

/// Checks one chain over the words xs (when ranged, the start value also bounds x to [0, 4095]).
pub fn xa_air_opt_kb_st_xs(chain: Val, xs: Val, ranged: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        let x = head(xs);
        let use_ = ((!al_truthy(&(ranged))) || ((x >= 0) && (x <= 4095)));
        let av0 = (if al_truthy(&(ranged)) { vec!["x", 0, 4095, 0, 4095] } else { vec!["x", 0, -1, None, None] });
        let r = (if al_truthy(&(use_)) { xa_air_opt_kb_st_run(chain, x, av0) } else { None });
        let ok = if (!al_truthy(&(use_))) {
            true
        } else {
            (if tail(r).is_none() { true } else { xa_air_opt_kb_st_member_p(head(r), tail(r), x) })
        };
        xa_air_opt_kb_st_xs(chain, tail(xs), ranged, if al_truthy(&(ok)) {
            acc
        } else {
            cons(concat("kb-transfer ", format_sexp(chain), " x=", x.to_string()), acc)
        })
    }
}

/// Chains of and/shift steps (constant masks and counts, counts reduced mod 64) used by the transfer self-test.
pub fn xa_air_opt_kb_st_chain_list() -> Val {
    vec![
        vec![
            cons(sym("and"), 32760),
            cons(sym("sar"), 3),
            cons(sym("sar"), 6),
            cons(sym("shl"), 3),
            cons(sym("and"), 120),
            cons(sym("sar"), 3)
        ],
        vec![cons(sym("sar"), 3), cons(sym("sar"), 12), cons(sym("shl"), 3), cons(sym("and"), 504)],
        vec![cons(sym("and"), 2040), cons(sym("shl"), 4), cons(sym("shl"), 1), cons(sym("sar"), 3)],
        vec![cons(sym("shl"), 61), cons(sym("sar"), 61)],
        vec![cons(sym("shl"), 60), cons(sym("sar"), 63)],
        vec![cons(sym("shl"), 3), cons(sym("sar"), 3)],
        vec![cons(sym("sar"), 3), cons(sym("shl"), 3)],
        vec![cons(sym("and"), -8), cons(sym("sar"), 3), cons(sym("shl"), 64)],
        vec![cons(sym("shr"), 1), cons(sym("sar"), 62)],
        vec![cons(sym("sar"), 63), cons(sym("shr"), 60), cons(sym("and"), 15)],
        vec![cons(sym("and"), -9223372036854775808), cons(sym("sar"), 59), cons(sym("shl"), 2)],
        vec![cons(sym("shl"), 32), cons(sym("sar"), 32), cons(sym("and"), 4294967295)],
        vec![cons(sym("shr"), 4), cons(sym("shl"), 8), cons(sym("sar"), 2), cons(sym("shr"), 1)],
        vec![cons(sym("and"), 1152921504606846975), cons(sym("shl"), 3), cons(sym("sar"), 1)],
        vec![cons(sym("sar"), 127), cons(sym("shl"), -1), cons(sym("shr"), 65)],
        vec![cons(sym("and"), 255), cons(sym("shl"), 56), cons(sym("sar"), 56)],
        vec![cons(sym("and"), 4095), cons(sym("shr"), 5), cons(sym("shl"), 58), cons(sym("sar"), 60)]
    ]
}

/// Words, including sign and fixnum boundaries, fed to every self-test chain.
pub fn xa_air_opt_kb_st_words() -> Val {
    vec![
        0,
        1,
        -1,
        7,
        8,
        -8,
        9,
        255,
        256,
        4095,
        4096,
        -4096,
        2147483647,
        -2147483648,
        576460752303423488,
        1152921504606846975,
        -1152921504606846976,
        4611686018427387904,
        -9223372036854775808,
        9223372036854775807,
        81985529216486895,
        -81985529216486895,
        3000,
        1234
    ]
}

/// AIR-L fixtures: a masked read of a 16-byte constant table (folds), the same read able to reach the length
/// (stays), a tagged `(fxshr (fxand x 4095) 6)` chain (two instructions), and a raw `(x << 61) >>a 61` sign
/// extension (no exact form, left unchanged).
pub fn xa_air_opt_kb_st_src() -> Val {
    concat("(air-module kb_st (data kbs string \"0123456789abcdef\")\n", "  (func kb_bce ((x val (fix))) -> (val)\n", "    (attrs (effects read write alloc move hp trap div))\n", "    (block entry ((x val (fix)))\n", "      (= (s val) (h.const (data kbs)) (facts (kind string)) (attr slen 16))\n", "      (= (w i64) (l.val.bits x))\n", "      (= (m i64) (l.and w (i 120)))\n", "      (= (mv val) (l.fix.word m) (attr tag0 t))\n", "      (= (i i64) (l.sar m (i 3)))\n", "      (= (n i64) (l.load (type i64) s (i 6)))\n", "      (= (c b1) (l.ult i n))\n", "      (br c ok slow))\n", "    (block ok ()\n", "      (= (b i8) (l.loadx (type i8) s i (i 1) (i 14)))\n", "      (= (z i64) (l.zext (type i64) b))\n", "      (= (t3 i64) (l.shl z (i 3)))\n", "      (= (r val) (l.fix.word t3) (attr tag0 t))\n", "      (jump done r))\n", "    (block slow ()\n", "      (attrs cold)\n", "      (= (q val) (call.rt (sym rt_b_char_code_at) s mv))\n", "      (jump done q))\n", "    (block done ((v val))\n", "      (ret v)))\n", xa_air_opt_kb_st_src2())
}

/// Second half of the fixture module: the reachable-length read, the tagged chain and the raw sign extension.
pub fn xa_air_opt_kb_st_src2() -> Val {
    concat("  (func kb_edge ((x val (fix))) -> (val)\n", "    (attrs (effects read write alloc move hp trap div))\n", "    (block entry ((x val (fix)))\n", "      (= (s val) (h.const (data kbs)) (facts (kind string)) (attr slen 16))\n", "      (= (w i64) (l.val.bits x))\n", "      (= (m i64) (l.and w (i 128)))\n", "      (= (mv val) (l.fix.word m) (attr tag0 t))\n", "      (= (i i64) (l.sar m (i 3)))\n", "      (= (n i64) (l.load (type i64) s (i 6)))\n", "      (= (c b1) (l.ult i n))\n", "      (br c ok slow))\n", "    (block ok ()\n", "      (= (b i8) (l.loadx (type i8) s i (i 1) (i 14)))\n", "      (= (z i64) (l.zext (type i64) b))\n", "      (= (t3 i64) (l.shl z (i 3)))\n", "      (= (r val) (l.fix.word t3) (attr tag0 t))\n", "      (jump done r))\n", "    (block slow ()\n", "      (attrs cold)\n", "      (= (q val) (call.rt (sym rt_b_char_code_at) s mv))\n", "      (jump done q))\n", "    (block done ((v val))\n", "      (ret v)))\n", "  (func kb_chain ((x val (fix))) -> (val)\n", "    (block entry ((x val (fix)))\n", "      (= (w i64) (l.val.bits x))\n", "      (= (a i64) (l.and w (i 32760)))\n", "      (= (u i64) (l.sar a (i 3)))\n", "      (= (s6 i64) (l.sar u (i 6)))\n", "      (= (t3 i64) (l.shl s6 (i 3)))\n", "      (= (r val) (l.fix.word t3) (attr tag0 t))\n", "      (ret r)))\n", "  (func kb_sext ((x i64)) -> (i64)\n", "    (block entry ((x i64))\n", "      (= (h i64) (l.shl x (i 61)))\n", "      (= (g i64) (l.sar h (i 61)))\n", "      (= (k i64) (l.and g (i 255)))\n", "      (ret k)))\n", xa_air_opt_kb_st_src3())
}

/// Review fixtures: joins of different masks of one source (a select and a block parameter), a block whose only live
/// entry is a back edge, an `h.case` target ahead of its `h.case`, a folded branch whose dead arm still reaches a
/// join, and a right shift feeding an untagged `l.fix.word`.
pub fn xa_air_opt_kb_st_src3() -> Val {
    concat("  (func kb_sel ((x i64) (cond b1)) -> (i64)\n", "    (block entry ((x i64) (cond b1))\n", "      (= (a i64) (l.and x (i 15)))\n", "      (= (b i64) (l.and x (i 240)))\n", "      (= (p i64) (l.select cond a b))\n", "      (= (s1 i64) (l.sar p (i 2)))\n", "      (= (s2 i64) (l.sar s1 (i 2)))\n", "      (= (r i64) (l.and s2 (i 15)))\n", "      (ret r)))\n", "  (func kb_join ((x i64) (cond b1)) -> (i64)\n", "    (block entry ((x i64) (cond b1))\n", "      (br cond lt rt))\n", "    (block lt ()\n", "      (= (a i64) (l.and x (i 15)))\n", "      (jump jn a))\n", "    (block rt ()\n", "      (= (b i64) (l.and x (i 240)))\n", "      (jump jn b))\n", "    (block jn ((p i64))\n", "      (= (s1 i64) (l.sar p (i 2)))\n", "      (= (s2 i64) (l.sar s1 (i 2)))\n", "      (= (r i64) (l.and s2 (i 15)))\n", "      (ret r)))\n", "  (func kb_irr ((x i64) (flag b1) (flag2 b1)) -> (i64)\n", "    (attrs (effects div))\n", "    (block entry ((x i64) (flag b1) (flag2 b1))\n", "      (= (m i64) (l.and x (i 15)))\n", "      (= (c b1) (l.gt m (i 15)))\n", "      (br c (bb1 (i 0)) bb2))\n", "    (block bb1 ((v i64))\n", "      (br flag2 bb2 (join v)))\n", "    (block bb2 ()\n", "      (br flag (join (i 0)) (bb1 (i 999))))\n", "    (block join ((p i64))\n", "      (= (is0 b1) (l.eq p (i 0)))\n", "      (= (res i64) (l.select is0 (i 111) (i 222)))\n", "      (ret res)))\n", xa_air_opt_kb_st_src4())
}

/// Remaining review fixtures, then the 105-link chain whose mask leaves the fixnum range and the module end.
pub fn xa_air_opt_kb_st_src4() -> Val {
    concat("  (func kb_hcase ((x i64) (y val) (flag b1)) -> (i64)\n", "    (attrs (effects trap div))\n", "    (block entry ((x i64) (y val) (flag b1))\n", "      (= (m i64) (l.and x (i 15)))\n", "      (= (c b1) (l.gt m (i 15)))\n", "      (br c dead_b (arm_blk (i 0))))\n", "    (block dead_b ()\n", "      (ret (i 0)))\n", "    (block arm_blk ((v i64))\n", "      (= (is0 b1) (l.eq v (i 0)))\n", "      (= (res i64) (l.select is0 (i 111) (i 222)))\n", "      (br flag case_blk (done res)))\n", "    (block case_blk ()\n", "      (= (rc val) (h.case y ((1 (arm_blk (i 999)))) (default (arm_blk (i 888)))))\n", "      (ret (i 777)))\n", "    (block done ((rv i64))\n", "      (ret rv)))\n", "  (func kb_dom ((x i64) (flag b1)) -> (i64)\n", "    (block entry ((x i64) (flag b1))\n", "      (= (m i64) (l.and x (i 15)))\n", "      (= (c b1) (l.gt m (i 15)))\n", "      (br flag s1 s2))\n", "    (block s1 ()\n", "      (= (u1 i64) (l.add x (i 3)))\n", "      (jump mid u1))\n", "    (block s2 ()\n", "      (= (u2 i64) (l.add x (i 5)))\n", "      (jump mid u2))\n", "    (block mid ((u i64))\n", "      (br c dead_arm live_arm))\n", "    (block dead_arm ()\n", "      (jump join u))\n", "    (block live_arm ()\n", "      (= (loc i64) (l.add u (i 1)))\n", "      (= (a i64) (l.and loc (i 255)))\n", "      (jump join a))\n", "    (block join ((p i64))\n", "      (= (q1 i64) (l.sar p (i 1)))\n", "      (= (q2 i64) (l.sar q1 (i 1)))\n", "      (= (r i64) (l.shl q2 (i 1)))\n", "      (ret r)))\n", "  (func kb_fixw ((x i64)) -> (val)\n", "    (block entry ((x i64))\n", "      (= (s1 i64) (l.shl x (i 6)))\n", "      (= (s2 i64) (l.sar s1 (i 3)))\n", "      (= (v val) (l.fix.word s2))\n", "      (ret v)))\n", "  (func kb_long ((x i64)) -> (i64)\n", "    (block entry ((x i64))\n", "      (= (a0 i64) (l.and x (i -9223372036854775808)))\n", xa_air_opt_kb_st_long_links(1, 105, ""), "      (ret a104)))\n", ")\n")
}

/// Text of the chain links a<i>..a<n-1>, each masking its predecessor by -2^63, appended to acc.
pub fn xa_air_opt_kb_st_long_links(i: i64, n: i64, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        xa_air_opt_kb_st_long_links(al_wrap((i + 1)), n, concat(acc, "      (= (a", i.to_string(), " i64) (l.and a", (al_wrap((i - 1))).to_string(), " (i -9223372036854775808)))\n"))
    }
}

/// Number of instructions with opcode op in a function's blocks b..nb-1.
pub fn xa_air_opt_kb_st_count_op(blocks: Val, b: i64, nb: i64, op: Val, acc: i64) -> i64 {
    if (b >= nb) {
        acc
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
        xa_air_opt_kb_st_count_op(blocks, al_wrap((b + 1)), nb, op, al_wrap((acc + xa_air_opt_kb_st_count_insts(insts, 0, insts.len(), op, 0))))
    }
}

/// Number of instructions with opcode op in insts[i..n).
pub fn xa_air_opt_kb_st_count_insts(insts: Vec<Val>, i: i64, n: i64, op: Val, acc: i64) -> i64 {
    if (i >= n) {
        acc
    } else {
        xa_air_opt_kb_st_count_insts(insts, al_wrap((i + 1)), n, op, if ((xa_air_inst_op(al_vec_ref(insts, i))).to_string() == op) {
            al_wrap((acc + 1))
        } else {
            acc
        })
    }
}

/// Number of `op` instructions in function fname of module m (-1 when it is missing).
pub fn xa_air_opt_kb_st_ops(m: Val, fname: Val, op: Val) -> i64 {
    let fn_ = xa_air_opt_licm_st_find_fn(m, fname);
    if fn_.is_none() {
        -1
    } else {
        let bs = xa_air_fn_blocks(fn_);
        xa_air_opt_kb_st_count_op(bs, 0, bs.len(), op, 0)
    }
}

/// Module m with xa-air-opt-kb-fn applied to every function, as the first AIR-L pass leaves it.
pub fn xa_air_opt_kb_st_kb_mod(m: Val) -> Val {
    xa_air_mk_mod(
        xa_air_mod_name(m),
        xa_air_mod_data(m),
        xa_air_opt_kb_st_kb_fns(xa_air_mod_funcs(m), None),
        xa_air_mod_attrs(m)
    )
}

/// xa-air-opt-kb-fn over a function list.
pub fn xa_air_opt_kb_st_kb_fns(fns: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        xa_air_opt_kb_st_kb_fns(tail(fns), cons(xa_air_opt_kb_fn(head(fns)), acc))
    }
}

/// Defining instruction of SSA value dn in function fname of module m, or nil.
pub fn xa_air_opt_kb_st_def(m: Val, fname: Val, dn: Val) -> Val {
    let fn_ = xa_air_opt_licm_st_find_fn(m, fname);
    if fn_.is_none() {
        None
    } else {
        xa_air_opt_l_kgf_def(dn, xa_air_fn_valtbl(fn_), xa_air_fn_blocks(fn_))
    }
}

/// True when the instruction defining dn in function fname reads only immediates (a comparison folded to a constant).
pub fn xa_air_opt_kb_st_folded_p(m: Val, fname: Val, dn: Val) -> Val {
    let ins = xa_air_opt_kb_st_def(m, fname, dn);
    let args = (if ins.is_none() { None } else { xa_air_inst_args(ins) });
    (
        pairp(args) &&
        (
            pairp(tail(args)) &&
            (
                (!(al_eq(xa_air_v_op_tag(head(args)), sym("var")))) &&
                (!(al_eq(xa_air_v_op_tag(nth(1, args)), sym("var"))))
            )
        )
    )
}

/// True when an instruction of the block named bname in function fname reads SSA value vname.
pub fn xa_air_opt_kb_st_blk_reads_p(m: Val, fname: Val, bname: Val, vname: Val) -> Val {
    let fn_ = xa_air_opt_licm_st_find_fn(m, fname);
    if (!fn_.is_none()) {
        xa_air_opt_kb_st_blks_read_p(xa_air_fn_blocks(fn_), 0, bname, vname)
    } else {
        None
    }
}

/// xa-air-opt-kb-st-blk-reads-p over blocks[b..].
pub fn xa_air_opt_kb_st_blks_read_p(blocks: Vec<Val>, b: i64, bname: Val, vname: Val) -> Val {
    if (b >= blocks.len()) {
        None
    } else if (xa_air_blk_name(al_vec_ref(blocks, b)) == bname) {
        xa_air_opt_kb_st_insts_read_p(xa_air_blk_insts(al_vec_ref(blocks, b)), 0, vname)
    } else {
        xa_air_opt_kb_st_blks_read_p(blocks, al_wrap((b + 1)), bname, vname)
    }
}

/// True when some instruction of insts[i..] has the operand `(var vname)`.
pub fn xa_air_opt_kb_st_insts_read_p(insts: Vec<Val>, i: i64, vname: Val) -> Val {
    if (i >= insts.len()) {
        None
    } else if al_truthy(&(xa_air_opt_kb_st_has_var_p(xa_air_inst_args(al_vec_ref(insts, i)), vname))) {
        true
    } else {
        xa_air_opt_kb_st_insts_read_p(insts, al_wrap((i + 1)), vname)
    }
}

/// True when the operand list args holds `(var vname)`.
pub fn xa_air_opt_kb_st_has_var_p(args: Val, vname: Val) -> Val {
    if args.is_none() {
        None
    } else if (al_eq(xa_air_v_op_tag(head(args)), sym("var")) && (xa_air_v_op_arg1(head(args)) == vname)) {
        true
    } else {
        xa_air_opt_kb_st_has_var_p(tail(args), vname)
    }
}

/// Checks from the soundness review on the fixture module m0, its kb-only rewrite mk and its full AIR-L
/// optimization m: joins of different masks keep their select or branch, back-edge and `h.case` targets are not
/// folded, the kb-only module verifies (SSA dominance, no orphaned handler), no `tag0` is invented, an out-of-range
/// mask is never emitted, and tagged plans keep an R1 fixnum witness.
pub fn xa_air_opt_kb_st_review_checks(m0: Val, mk: Val, m: Val) -> Val {
    let long0 = xa_air_opt_licm_st_find_fn(m0, "kb_long");
    let fw = xa_air_opt_kb_st_def(mk, "kb_fixw", "v");
    let am = map_put(HashMap::new(), "w", vec![None, 0, -8, None, None]);
    let am6 = map_put(HashMap::new(), "w", vec![None, 0, -512, None, None]);
    vec![
        xa_air_opt_kb_st_check((!head(xa_air_verify_mod(mk)).is_none()), "kb-verify-after-kb"),
        xa_air_opt_kb_st_check((xa_air_opt_kb_st_ops(m, "kb_sel", "l.select") >= 1), "kb-select-join-kept"),
        xa_air_opt_kb_st_check((!(al_truthy(&(xa_air_opt_kb_st_blk_reads_p(mk, "kb_join", "jn", "x"))))), "kb-param-join-kept"),
        xa_air_opt_kb_st_check((!(al_truthy(&(xa_air_opt_kb_st_folded_p(mk, "kb_irr", "is0"))))), "kb-back-edge-target-live"),
        xa_air_opt_kb_st_check((!(al_truthy(&(xa_air_opt_kb_st_folded_p(mk, "kb_hcase", "is0"))))), "kb-hcase-target-prescan"),
        xa_air_opt_kb_st_check(((!fw.is_none()) && (!(al_truthy(&(xa_air_opt_tags_has_p(xa_air_inst_attrs(fw), "tag0")))))), "kb-no-invented-tag0"),
        xa_air_opt_kb_st_check(((!long0.is_none()) && al_eq(xa_air_opt_kb_fn(long0), long0)), "kb-no-nonfixnum-mask"),
        xa_air_opt_kb_st_check(al_eq(nth(1, xa_air_opt_kb_plan(vec!["w", 3, -64, None, None], am6, None)), sym("sar-and")), "kb-tagged-sar-keeps-mask"),
        xa_air_opt_kb_st_check(al_eq(nth(1, xa_air_opt_kb_plan(vec!["w", -2, -32, None, None], am, None)), sym("shl-and")), "kb-tagged-short-shl-keeps-mask"),
        xa_air_opt_kb_st_check(al_eq(nth(1, xa_air_opt_kb_plan(vec!["w", 0, -8, None, None], am, None)), sym("and")), "kb-tagged-copy-needs-val-bits"),
        xa_air_opt_kb_st_check(al_eq(nth(1, xa_air_opt_kb_plan(vec!["w", 0, -8, None, None], am, true)), sym("copy")), "kb-tagged-copy-of-val-bits"),
        xa_air_opt_kb_st_check(al_eq(nth(1, xa_air_opt_kb_plan(vec!["w", -3, -64, None, None], am, None)), sym("shl")), "kb-tagged-shl3-witness"),
        xa_air_opt_kb_st_check((xa_air_opt_kb_plan(vec!["w", 1, -9223372036854775808, None, None], am, None)).is_none(), "kb-plan-rejects-nonfixnum")
    ]
}

/// Known-bits self-test: abstract transfers agree with concrete words on every chain, the fixture module optimizes
/// to the expected shapes, and both the fixture and the optimized module pass the AIR verifier; also runs the f64 and
/// non-imm32 constant CSE self-tests. Returns the failing check names.
pub fn xa_air_opt_kb_selftest() -> Val {
    append(
        xa_air_opt_kb_selftest_core(),
        append(xa_air_opt_kb_f64_selftest(), xa_air_opt_ci64_selftest())
    )
}

/// Known-bits fixture checks of xa-air-opt-kb-selftest (transfer agreement, fixture rewrites, review checks).
pub fn xa_air_opt_kb_selftest_core() -> Val {
    let tr = xa_air_opt_kb_st_chains(xa_air_opt_kb_st_chain_list(), xa_air_opt_kb_st_words(), None, xa_air_opt_kb_st_chains(xa_air_opt_kb_st_chain_list(), xa_air_opt_kb_st_words(), true, None));
    let pr = xa_air_parse_str(xa_air_opt_kb_st_src());
    if al_truthy(&(xa_air_err_p(pr))) {
        cons("kb-parse", tr)
    } else {
        let m0 = tail(pr);
        let or1 = xa_air_opt_l_mod(m0);
        let m = (if al_truthy(&(xa_air_err_p(or1))) { None } else { tail(or1) });
        let mk = xa_air_opt_kb_st_kb_mod(m0);
        let sext0 = xa_air_opt_licm_st_find_fn(m0, "kb_sext");
        if m.is_none() {
            cons("kb-opt", tr)
        } else {
            xa_air_opt_licm_st_fails(
                append(
                    tr,
                    vec![
                        xa_air_opt_kb_st_check((!head(xa_air_verify_mod(m0)).is_none()), "kb-fixture-verify"),
                        xa_air_opt_kb_st_check((!head(xa_air_verify_mod(m)).is_none()), "kb-out-verify"),
                        xa_air_opt_kb_st_check((xa_air_opt_kb_st_ops(m, "kb_bce", "l.ult") == 0), "kb-bce-folds"),
                        xa_air_opt_kb_st_check((xa_air_opt_kb_st_ops(m, "kb_bce", "call.rt") == 0), "kb-bce-cold-gone"),
                        xa_air_opt_kb_st_check((xa_air_opt_kb_st_ops(m, "kb_edge", "l.ult") == 1), "kb-edge-check-stays"),
                        xa_air_opt_kb_st_check((xa_air_opt_kb_st_ops(m, "kb_edge", "call.rt") == 1), "kb-edge-cold-stays"),
                        xa_air_opt_kb_st_check((
                            (xa_air_opt_kb_st_ops(m, "kb_chain", "l.sar") == 1) &&
                            (
                                (xa_air_opt_kb_st_ops(m, "kb_chain", "l.and") == 1) &&
                                (xa_air_opt_kb_st_ops(m, "kb_chain", "l.shl") == 0)
                            )
                        ), "kb-chain-two-ops"),
                        xa_air_opt_kb_st_check(((!sext0.is_none()) && al_eq(xa_air_opt_kb_fn(sext0), sext0)), "kb-sext-unchanged")
                    ],
                    xa_air_opt_kb_st_review_checks(m0, mk, m)
                ),
                None
            )
        }
    }
}

/// Bitwise XOR of two signed 64-bit integers using BigInt-safe 64-bit two's-complement wrap.
pub fn xa_air_opt_l_xor64(a: Val, b: Val) -> Val {
    if (al_truthy(&(xa_air_l_fixnum_fits(a))) && al_truthy(&(xa_air_l_fixnum_fits(b)))) {
        (a ^ b)
    } else {
        xa_air_opt_kb_wrap((xa_air_opt_kb_or(a, b) - xa_air_opt_kb_and(a, b)))
    }
}

/// Evaluates 64-bit bitwise/shift constant folds for operands outside 61-bit fixnums (or shifts > 60).
pub fn xa_air_opt_l_eval_bin64(opstr: Val, a: Val, b: Val) -> Val {
    if (!(al_truthy(&(xa_air_opt_kb_word_p(a))) && al_truthy(&(xa_air_opt_kb_word_p(b))))) {
        None
    } else if (opstr == "l.and") {
        cons(true, xa_air_opt_kb_and(a, b))
    } else if (opstr == "l.or") {
        cons(true, xa_air_opt_kb_or(a, b))
    } else if (opstr == "l.xor") {
        cons(true, xa_air_opt_l_xor64(a, b))
    } else if (opstr == "l.shl") {
        cons(true, xa_air_opt_kb_shl(a, xa_air_opt_kb_shcount(b)))
    } else if (opstr == "l.shr") {
        cons(true, xa_air_opt_kb_shr(a, xa_air_opt_kb_shcount(b)))
    } else if (opstr == "l.sar") {
        cons(true, xa_air_opt_kb_sar(a, xa_air_opt_kb_shcount(b)))
    } else {
        xa_air_opt_r2_eval_bin64_arith(opstr, a, b)
    }
}

/// Records extra defining shapes (`not`, `shl1`, `shr`, `sar`, `or`, `or-imm`, `and-imm`, `xor-imm`) into `def-m`.
pub fn xa_air_opt_l_sr_record_bit_def(def_m: Val, d0: Val, opstr: Val, a0: Val, a1: Val, ca: Val, cb: Val, valtbl: Val) -> Val {
    if ((opstr == "l.shl") &&
        (!ca.is_none()) &&
        (tail(ca) == 1) &&
        al_eq(xa_air_v_op_tag(a1), sym("var"))) {
        map_put(def_m, d0, vec![sym("shl1"), a1])
    } else if (((opstr == "l.shl") || (opstr == "l.shr") || (opstr == "l.sar")) &&
        (!cb.is_none()) &&
        al_truthy(&(xa_air_opt_kb_word_p(tail(cb)))) &&
        al_eq(xa_air_v_op_tag(a0), sym("var")) &&
        ((xa_air_v_op_type(a0, valtbl)).to_string() == "i64")) {
        map_put(def_m, d0, vec![
            (if (opstr == "l.shl") { sym("shl") } else { (if (opstr == "l.shr") { sym("shr") } else { sym("sar") }) }),
            a0,
            xa_air_opt_kb_shcount(tail(cb))
        ])
    } else if ((opstr == "l.xor") &&
        al_eq(xa_air_v_op_tag(a0), sym("var")) &&
        (!cb.is_none()) &&
        (tail(cb) == -1)) {
        map_put(def_m, d0, vec![sym("not"), a0])
    } else if ((opstr == "l.xor") &&
        al_eq(xa_air_v_op_tag(a1), sym("var")) &&
        (!ca.is_none()) &&
        (tail(ca) == -1)) {
        map_put(def_m, d0, vec![sym("not"), a1])
    } else if (((opstr == "l.or") || (opstr == "l.and") || (opstr == "l.xor")) &&
        al_eq(xa_air_v_op_tag(a0), sym("var")) &&
        (!cb.is_none()) &&
        al_truthy(&(xa_air_opt_kb_word_p(tail(cb)))) &&
        ((xa_air_v_op_type(a0, valtbl)).to_string() == "i64")) {
        map_put(def_m, d0, vec![
            (if (opstr == "l.or") { sym("or-imm") } else { (if (opstr == "l.and") { sym("and-imm") } else { sym("xor-imm") }) }),
            a0,
            tail(cb)
        ])
    } else if (((opstr == "l.or") || (opstr == "l.and") || (opstr == "l.xor")) &&
        al_eq(xa_air_v_op_tag(a1), sym("var")) &&
        (!ca.is_none()) &&
        al_truthy(&(xa_air_opt_kb_word_p(tail(ca)))) &&
        ((xa_air_v_op_type(a1, valtbl)).to_string() == "i64")) {
        map_put(def_m, d0, vec![
            (if (opstr == "l.or") { sym("or-imm") } else { (if (opstr == "l.and") { sym("and-imm") } else { sym("xor-imm") }) }),
            a1,
            tail(ca)
        ])
    } else if ((opstr == "l.or") &&
        al_eq(xa_air_v_op_tag(a0), sym("var")) &&
        al_eq(xa_air_v_op_tag(a1), sym("var")) &&
        ((xa_air_v_op_type(a0, valtbl)).to_string() == "i64") &&
        ((xa_air_v_op_type(a1, valtbl)).to_string() == "i64")) {
        map_put(def_m, d0, vec![sym("or"), a0, a1])
    } else {
        xa_air_opt_r2_rec_mul_def(def_m, d0, opstr, a0, a1, ca, cb, valtbl)
    }
}

/// Matches associative constant folds for `l.or`/`l.and`/`l.xor`, chained constant shifts, and `(a | b) & mask`
/// where `b` has no bits in `mask`. Returns `(kind opnd val)` with kind in `'const`, `'copy`, or `'bin`, else nil.
pub fn xa_air_opt_l_match_bit_reassoc(opstr: Val, a0: Val, a1: Val, ca: Val, cb: Val, def_m: Val, tag0_m: Val) -> Val {
    let var_first = if al_eq(xa_air_v_op_tag(a0), sym("var")) {
        (if (!cb.is_none()) { xa_air_opt_kb_word_p(tail(cb)) } else { None })
    } else {
        None
    };
    let var_second = if (!al_truthy(&(var_first))) {
        if al_eq(xa_air_v_op_tag(a1), sym("var")) {
            (if (!ca.is_none()) { xa_air_opt_kb_word_p(tail(ca)) } else { None })
        } else {
            None
        }
    } else {
        None
    };
    let vop = (if al_truthy(&(var_first)) { a0 } else { (if al_truthy(&(var_second)) { a1 } else { None }) });
    let k2 = (if al_truthy(&(var_first)) { tail(cb) } else { (if al_truthy(&(var_second)) { tail(ca) } else { None }) });
    let dv = (if vop.is_none() { None } else { def_m.get(xa_air_v_op_arg1(vop)) });
    if dv.is_none() {
        None
    } else if ((opstr == "l.or") && al_eq(head(dv), sym("or-imm"))) {
        let c = xa_air_opt_kb_or(nth(2, dv), k2);
        if (c == -1) {
            vec![sym("const"), None, -1]
        } else if (c == 0) {
            vec![sym("copy"), nth(1, dv), 0]
        } else {
            vec![sym("bin"), nth(1, dv), c]
        }
    } else if ((opstr == "l.and") && al_eq(head(dv), sym("and-imm"))) {
        let c = xa_air_opt_kb_and(nth(2, dv), k2);
        if (c == 0) {
            vec![sym("const"), None, 0]
        } else if (c == -1) {
            vec![sym("copy"), nth(1, dv), 0]
        } else {
            vec![sym("bin"), nth(1, dv), c]
        }
    } else if ((opstr == "l.xor") && al_eq(head(dv), sym("xor-imm"))) {
        let c = xa_air_opt_l_xor64(nth(2, dv), k2);
        if (c == 0) {
            vec![sym("copy"), nth(1, dv), 0]
        } else {
            vec![sym("bin"), nth(1, dv), c]
        }
    } else if ((opstr == "l.and") &&
        al_eq(head(dv), sym("or-imm")) &&
        (xa_air_opt_kb_and(nth(2, dv), k2) == 0)) {
        vec![sym("bin"), nth(1, dv), k2]
    } else if ((opstr == "l.and") && al_eq(head(dv), sym("or")) && (k2 >= 0) && (k2 <= 7)) {
        if al_truthy(&(xa_air_opt_l_op_tag0_p(nth(2, dv), tag0_m))) {
            vec![sym("bin"), nth(1, dv), k2]
        } else if al_truthy(&(xa_air_opt_l_op_tag0_p(nth(1, dv), tag0_m))) {
            vec![sym("bin"), nth(2, dv), k2]
        } else {
            None
        }
    } else if (al_truthy(&(var_first)) && (opstr == "l.shr") && al_eq(head(dv), sym("shr"))) {
        let s = al_wrap((nth(2, dv) + xa_air_opt_kb_shcount(k2)));
        if (s >= 64) {
            vec![sym("const"), None, 0]
        } else {
            vec![sym("bin"), nth(1, dv), s]
        }
    } else if (al_truthy(&(var_first)) && (opstr == "l.shl") && al_eq(head(dv), sym("shl"))) {
        let s = al_wrap((nth(2, dv) + xa_air_opt_kb_shcount(k2)));
        if (s >= 64) {
            vec![sym("const"), None, 0]
        } else {
            vec![sym("bin"), nth(1, dv), s]
        }
    } else if (al_truthy(&(var_first)) && (opstr == "l.sar") && al_eq(head(dv), sym("sar"))) {
        let s = al_wrap((nth(2, dv) + xa_air_opt_kb_shcount(k2)));
        vec![sym("bin"), nth(1, dv), (if (s >= 64) { 63 } else { s })]
    } else {
        None
    }
}

/// Checks whether `s-op` computes `(l.shl 1 (l.ctz (l.not w-name)))` in `def-m`.
// local
fn xa_air_opt_l_ctz_set0_p(s_op: Val, w_name: Val, def_m: Val) -> Val {
    if (!(al_eq(xa_air_v_op_tag(s_op), sym("var")))) {
        None
    } else {
        let ds = def_m.get(xa_air_v_op_arg1(s_op));
        if (pairp(ds) && al_eq(head(ds), sym("shl1")) && al_eq(xa_air_v_op_tag(nth(1, ds)), sym("var"))) {
            let dc = def_m.get(xa_air_v_op_arg1(nth(1, ds)));
            if (pairp(dc) && al_eq(head(dc), sym("ctz")) && al_eq(xa_air_v_op_tag(nth(1, dc)), sym("var"))) {
                let dn = def_m.get(xa_air_v_op_arg1(nth(1, dc)));
                (
                    pairp(dn) &&
                    (
                        al_eq(head(dn), sym("not")) &&
                        (al_eq(xa_air_v_op_tag(nth(1, dn)), sym("var")) && (xa_air_v_op_arg1(nth(1, dn)) == w_name))
                    )
                )
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Checks whether `m-op` computes `(l.not (l.shl 1 (l.ctz w-name)))` in `def-m`.
// local
fn xa_air_opt_l_ctz_clr1_p(m_op: Val, w_name: Val, def_m: Val) -> Val {
    if (!(al_eq(xa_air_v_op_tag(m_op), sym("var")))) {
        None
    } else {
        let dm = def_m.get(xa_air_v_op_arg1(m_op));
        if (pairp(dm) && al_eq(head(dm), sym("not")) && al_eq(xa_air_v_op_tag(nth(1, dm)), sym("var"))) {
            let ds = def_m.get(xa_air_v_op_arg1(nth(1, dm)));
            if (pairp(ds) && al_eq(head(ds), sym("shl1")) && al_eq(xa_air_v_op_tag(nth(1, ds)), sym("var"))) {
                let dc = def_m.get(xa_air_v_op_arg1(nth(1, ds)));
                (
                    pairp(dc) &&
                    (
                        al_eq(head(dc), sym("ctz")) &&
                        (al_eq(xa_air_v_op_tag(nth(1, dc)), sym("var")) && (xa_air_v_op_arg1(nth(1, dc)) == w_name))
                    )
                )
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Matches exact 64-bit bit-twiddling identities:
///   `w | (1 << ctz(~w))` -> `('set-low0 . w)` (`w | (w + 1)`),
///   `w & ~(1 << ctz(w))` -> `('clr-low1 . w)` (`w & (w - 1)`).
pub fn xa_air_opt_l_match_ctz_bit(opstr: Val, a0: Val, a1: Val, def_m: Val, valtbl: Val) -> Val {
    if (!(al_eq(xa_air_v_op_tag(a0), sym("var")) && al_eq(xa_air_v_op_tag(a1), sym("var")))) {
        None
    } else {
        let v0 = xa_air_v_op_arg1(a0);
        let v1 = xa_air_v_op_arg1(a1);
        if (opstr == "l.or") {
            if (((xa_air_v_op_type(a0, valtbl)).to_string() == "i64") &&
                al_truthy(&(xa_air_opt_l_ctz_set0_p(a1, v0, def_m)))) {
                cons(sym("set-low0"), a0)
            } else if (((xa_air_v_op_type(a1, valtbl)).to_string() == "i64") &&
                al_truthy(&(xa_air_opt_l_ctz_set0_p(a0, v1, def_m)))) {
                cons(sym("set-low0"), a1)
            } else {
                None
            }
        } else if (opstr == "l.and") {
            if (((xa_air_v_op_type(a0, valtbl)).to_string() == "i64") &&
                al_truthy(&(xa_air_opt_l_ctz_clr1_p(a1, v0, def_m)))) {
                cons(sym("clr-low1"), a0)
            } else if (((xa_air_v_op_type(a1, valtbl)).to_string() == "i64") &&
                al_truthy(&(xa_air_opt_l_ctz_clr1_p(a0, v1, def_m)))) {
                cons(sym("clr-low1"), a1)
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// True when `op` is a pure `i64` arithmetic/bitwise/compare op whose non-imm32 `imm-i` operands can be CSE'd.
// local
fn xa_air_opt_ci64_op_p(op: Val) -> Val {
    if (op == "l.and") {
        true
    } else {
        if (op == "l.or") {
            true
        } else {
            if (op == "l.xor") {
                true
            } else {
                if (op == "l.add") {
                    true
                } else {
                    if (op == "l.sub") {
                        true
                    } else {
                        (if (op == "l.mul") { true } else { xa_air_opt_l_cmp_op_p(op) })
                    }
                }
            }
        }
    }
}

/// True when `opnd` is a signed 64-bit `imm-i` outside signed 32-bit range (requiring `movabs`/`mov r32` load).
// local
fn xa_air_opt_ci64_big_imm_p(opnd: Val) -> Val {
    if al_eq(xa_air_v_op_tag(opnd), sym("imm-i")) {
        {
            let k = xa_air_v_op_arg1(opnd);
            if al_truthy(&(xa_air_opt_kb_word_p(k))) {
                ((k < -2147483648) || (k > 2147483647))
            } else {
                None
            }
        }
    } else {
        None
    }
}

/// xa-air-opt-ci64-big-imm-p except the free `l.and` mask 0xffffffff (x86-64 `mov r32, r32`): sharing adds spills.
// local
fn xa_air_opt_ci64_imm_p(opnd: Val, op: Val) -> Val {
    if al_truthy(&(xa_air_opt_ci64_big_imm_p(opnd))) {
        (!((op == "l.and") && (xa_air_v_op_arg1(opnd) == 4294967295)))
    } else {
        None
    }
}

/// True when instruction `ins` is an eligible `i64` binop/cmp (excluding constant-form `l.add imm 0`).
// local
fn xa_air_opt_ci64_inst_ok_p(ins: Val, valtbl: Val) -> Val {
    let op = xa_air_inst_op(ins).to_string();
    let dsts = xa_air_inst_dsts(ins);
    let args = xa_air_inst_args(ins);
    if pairp(dsts) {
        if tail(dsts).is_none() {
            if pairp(args) {
                if pairp(tail(args)) {
                    if tail(tail(args)).is_none() {
                        if al_truthy(&(xa_air_opt_ci64_op_p(op))) {
                            if (!((op == "l.add") && (nth(1, args) == vec![sym("imm-i"), 0]))) {
                                if (xa_air_v_dst_type(head(dsts)).to_string() == "i64") {
                                    true
                                } else {
                                    if (xa_air_v_dst_type(head(dsts)).to_string() == "b1") {
                                        if al_truthy(&(xa_air_opt_l_dp_i64_op_p(head(args), valtbl))) {
                                            xa_air_opt_l_dp_i64_op_p(nth(1, args), valtbl)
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

/// Counts non-imm32 `imm-i` occurrences across eligible instructions of a block into `(cnt-m . ord-rev)`.
// local
fn xa_air_opt_ci64_count(insts: Vec<Val>, i: i64, n: i64, valtbl: Val, cnt_m: Val, ord_rev: Val) -> Val {
    if (i >= n) {
        cons(cnt_m, reverse(ord_rev))
    } else {
        let ins = al_vec_ref(insts, i);
        if (!(al_truthy(&(xa_air_opt_ci64_inst_ok_p(ins, valtbl))))) {
            xa_air_opt_ci64_count(insts, al_wrap((i + 1)), n, valtbl, cnt_m, ord_rev)
        } else {
            let args = xa_air_inst_args(ins);
            let a0 = head(args);
            let a1 = nth(1, args);
            let r1 = if al_truthy(&(xa_air_opt_ci64_imm_p(a0, xa_air_inst_op(ins).to_string()))) {
                {
                    let k = xa_air_v_op_arg1(a0);
                    let c = cnt_m.get(k);
                    cons(
                        map_put(cnt_m, k, al_wrap(((if c.is_none() { 0 } else { c }) + 1))),
                        (if c.is_none() { cons(k, ord_rev) } else { ord_rev })
                    )
                }
            } else {
                cons(cnt_m, ord_rev)
            };
            let r2 = if al_truthy(&(xa_air_opt_ci64_imm_p(a1, xa_air_inst_op(ins).to_string()))) {
                {
                    let k = xa_air_v_op_arg1(a1);
                    let c = head(r1).get(k);
                    cons(
                        map_put(head(r1), k, al_wrap(((if c.is_none() { 0 } else { c }) + 1))),
                        (if c.is_none() { cons(k, tail(r1)) } else { tail(r1) })
                    )
                }
            } else {
                r1
            };
            xa_air_opt_ci64_count(insts, al_wrap((i + 1)), n, valtbl, head(r2), tail(r2))
        }
    }
}

/// Selects up to `lim` non-imm32 constants occurring >= 2 times in a block, mapping `k -> fresh-var`.
// local
fn xa_air_opt_ci64_pick(ks: Val, cnt_m: Val, valtbl: Val, id: Val, lim: i64, km: Val) -> Val {
    if (ks.is_none() || (lim <= 0)) {
        cons(km, id)
    } else {
        let k = head(ks);
        let c = cnt_m.get(k);
        if ((!c.is_none()) && (c >= 2)) {
            let fr = xa_air_opt_fresh_var("_c64_", id, valtbl);
            xa_air_opt_ci64_pick(tail(ks), cnt_m, valtbl, tail(fr), al_wrap((lim - 1)), map_put(km, k, head(fr)))
        } else {
            xa_air_opt_ci64_pick(tail(ks), cnt_m, valtbl, id, lim, km)
        }
    }
}

/// Rewrites the instructions `insts[i..n)` onto `acc` (reversed), materializing each chosen constant right before its
/// first use.
// local
fn xa_air_opt_ci64_rw_insts(insts: Vec<Val>, i: i64, n: i64, valtbl: Val, km: Val, emitted: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let ins = al_vec_ref(insts, i);
        if (!(al_truthy(&(xa_air_opt_ci64_inst_ok_p(ins, valtbl))))) {
            xa_air_opt_ci64_rw_insts(insts, al_wrap((i + 1)), n, valtbl, km, emitted, cons(ins, acc))
        } else {
            let args = xa_air_inst_args(ins);
            let a0 = head(args);
            let a1 = nth(1, args);
            let v0 = if al_truthy(&(xa_air_opt_ci64_imm_p(a0, xa_air_inst_op(ins).to_string()))) {
                km.get(xa_air_v_op_arg1(a0))
            } else {
                None
            };
            let v1 = if al_truthy(&(xa_air_opt_ci64_imm_p(a1, xa_air_inst_op(ins).to_string()))) {
                km.get(xa_air_v_op_arg1(a1))
            } else {
                None
            };
            let acc0 = if ((!v0.is_none()) && (!emitted.contains_key(v0))) {
                cons(
                    xa_air_mk_inst(
                        vec![vec![v0, "i64"]],
                        "l.add",
                        vec![a0, vec![sym("imm-i"), 0]],
                        None,
                        xa_air_inst_src(ins),
                        None
                    ),
                    acc
                )
            } else {
                acc
            };
            let em0 = (if (!v0.is_none()) { map_put(emitted, v0, true) } else { emitted });
            let acc1 = if ((!v1.is_none()) && (!em0.contains_key(v1))) {
                cons(
                    xa_air_mk_inst(
                        vec![vec![v1, "i64"]],
                        "l.add",
                        vec![a1, vec![sym("imm-i"), 0]],
                        None,
                        xa_air_inst_src(ins),
                        None
                    ),
                    acc0
                )
            } else {
                acc0
            };
            let em1 = (if (!v1.is_none()) { map_put(em0, v1, true) } else { em0 });
            let nins = if (v0.is_none() && v1.is_none()) {
                ins
            } else {
                xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    xa_air_inst_op(ins),
                    vec![
                        (if v0.is_none() { a0 } else { vec![sym("var"), v0] }),
                        (if v1.is_none() { a1 } else { vec![sym("var"), v1] })
                    ],
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                )
            };
            xa_air_opt_ci64_rw_insts(insts, al_wrap((i + 1)), n, valtbl, km, em1, cons(nins, acc1))
        }
    }
}

/// True when `ins` ends a constant-sharing run: a call, an allocation, a barrier store or a region/safepoint AIR-H op
/// (xa-air-l-r1w-call-ins-p, except the code-free `h.const` and `h.refine`). A shared constant live across one would
/// take a callee-saved register or a spill and reload, which cost more than a second `movabs`, and alien-ir-verify
/// treats a raw spill slot left unscanned across a GC call as stale, so an `l.and` by a constant reloaded there no
/// longer proves the `tag0` of the fixnum it builds (R1 at a later GC root count).
// local
fn xa_air_opt_ci64_barrier_p(ins: Val) -> Val {
    let o = xa_air_inst_op(ins).to_string();
    if (!(o == "h.const")) {
        (if (!(o == "h.refine")) { xa_air_l_r1w_call_ins_p(ins) } else { None })
    } else {
        None
    }
}

/// Index of the first instruction of `insts[i..n)` that ends a constant-sharing run (xa-air-opt-ci64-barrier-p), or `n`.
// local
fn xa_air_opt_ci64_run_end(insts: Vec<Val>, i: i64, n: i64) -> i64 {
    if (i >= n) {
        n
    } else if al_truthy(&(xa_air_opt_ci64_barrier_p(al_vec_ref(insts, i)))) {
        i
    } else {
        xa_air_opt_ci64_run_end(insts, al_wrap((i + 1)), n)
    }
}

/// Rewrites `insts[i..n)` onto `acc` (reversed) one barrier-free run at a time, each run sharing only its own repeated
/// constants (at most 2, xa-air-opt-ci64-pick) and each barrier copied unchanged: `(acc id changed)`.
// local
fn xa_air_opt_ci64_runs(insts: Vec<Val>, i: i64, n: i64, valtbl: Val, id: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        vec![acc, id, chg]
    } else {
        let e = xa_air_opt_ci64_run_end(insts, i, n);
        let cr = xa_air_opt_ci64_count(insts, i, e, valtbl, HashMap::new(), None);
        let pr = xa_air_opt_ci64_pick(tail(cr), head(cr), valtbl, id, 2, HashMap::new());
        let km = head(pr);
        let acc1 = xa_air_opt_ci64_rw_insts(insts, i, e, valtbl, km, HashMap::new(), acc);
        xa_air_opt_ci64_runs(insts, al_wrap((e + 1)), n, valtbl, tail(pr), (if (e < n) { cons(al_vec_ref(insts, e), acc1) } else { acc1 }), (if al_truthy(&(chg)) { chg } else { (km.len() > 0) }))
    }
}

/// True when some constant of `ks` occurs at least twice in `cnt-m` (xa-air-opt-ci64-count), so a run may share it.
// local
fn xa_air_opt_ci64_rep_p(ks: Val, cnt_m: Val) -> Val {
    if ks.is_none() {
        None
    } else if (cnt_m.get(head(ks)) >= 2) {
        true
    } else {
        xa_air_opt_ci64_rep_p(tail(ks), cnt_m)
    }
}

/// Zero-alloc pre-check: true when `insts` contains at least 2 non-imm32 `imm-i` operands (needed for intra-block CSE).
// local
fn xa_air_opt_ci64_has2_p(insts: Vec<Val>, i: i64, n: i64, seen: i64) -> bool {
    if (seen >= 2) {
        true
    } else if (i >= n) {
        None
    } else {
        let args = xa_air_inst_args(al_vec_ref(insts, i));
        let s1 = if (pairp(args) && pairp(tail(args)) && tail(tail(args)).is_none()) {
            al_wrap((seen + al_wrap(((if al_truthy(&(xa_air_opt_ci64_big_imm_p(head(args)))) { 1 } else { 0 }) + (if al_truthy(&(xa_air_opt_ci64_big_imm_p(head(tail(args))))) { 1 } else { 0 })))))
        } else {
            seen
        };
        xa_air_opt_ci64_has2_p(insts, al_wrap((i + 1)), n, s1)
    }
}

/// Copies unchanged blocks `0..end-1` in reverse onto `acc` on the first edited block in `xa-air-opt-ci64-blks`.
// local
fn xa_air_opt_ci64_blk_pfx(blocks: Vec<Val>, i: i64, end: i64, acc: Val) -> Val {
    if (i >= end) {
        acc
    } else {
        xa_air_opt_ci64_blk_pfx(blocks, al_wrap((i + 1)), end, cons(al_vec_ref(blocks, i), acc))
    }
}

/// Walks blocks `b..nb-1` materializing the non-imm32 `imm-i` constants repeated within one barrier-free run of a
/// block (xa-air-opt-ci64-runs), skipping map/list allocations on blocks without at least two big immediates.
// local
fn xa_air_opt_ci64_blks(blocks: Vec<Val>, b: i64, nb: i64, valtbl: Val, id: Val, acc: Val, chg: Val) -> Val {
    if (b >= nb) {
        cons((if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { blocks }), chg)
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let ni = insts.len();
        let r = if ((ni < 2) || (!(al_truthy(&(xa_air_opt_ci64_has2_p(insts, 0, ni, 0)))))) {
            None
        } else {
            {
                let cr = xa_air_opt_ci64_count(insts, 0, ni, valtbl, HashMap::new(), None);
                if al_truthy(&(xa_air_opt_ci64_rep_p(tail(cr), head(cr)))) {
                    xa_air_opt_ci64_runs(insts, 0, ni, valtbl, id, None, None)
                } else {
                    None
                }
            }
        };
        if (r.is_none() || (!(al_truthy(&(nth(2, r)))))) {
            xa_air_opt_ci64_blks(blocks, al_wrap((b + 1)), nb, valtbl, (if r.is_none() { id } else { nth(1, r) }), (if al_truthy(&(chg)) { cons(blk, acc) } else { acc }), chg)
        } else {
            let pfx = (if al_truthy(&(chg)) { acc } else { xa_air_opt_ci64_blk_pfx(blocks, 0, b, None) });
            xa_air_opt_ci64_blks(blocks, al_wrap((b + 1)), nb, valtbl, nth(1, r), cons(
                xa_air_mk_blk(
                    b,
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    xa_air_list_to_vec(reverse(nth(0, r))),
                    xa_air_blk_term(blk),
                    xa_air_blk_attrs(blk)
                ),
                pfx
            ), true)
        }
    }
}

/// Intra-block CSE for non-imm32 64-bit `imm-i` constants repeated between two calls or safepoints (max 2 per run,
/// xa-air-opt-ci64-barrier-p), avoiding repeated `movabs` without keeping a constant live across a call.
pub fn xa_air_opt_l_cse_imm64_fn(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    if (nb == 0) {
        fn_
    } else {
        let r = xa_air_opt_ci64_blks(blocks, 0, nb, xa_air_fn_valtbl(fn_), 0, None, None);
        if tail(r).is_none() {
            fn_
        } else {
            xa_air_opt_rebuild_fn_bi(fn_, head(r), xa_air_fn_blkidx(fn_))
        }
    }
}

/// AIR-L fixture of xa-air-opt-l-cse-imm64-fn: `ci_run` masks two words by 0x7FFFFFFF8 with no call between (one shared
/// constant), `ci_call` masks before and after a call, `ci_zx` masks by 0xffffffff (each use keeps its immediate).
pub fn xa_air_opt_ci64_st_src() -> Val {
    concat("(air-module ci64_st\n", "  (func ci_run ((x val (fix)) (y val (fix))) -> (val)\n", "    (attrs (effects read write alloc move hp trap div))\n", "    (block entry ((x val (fix)) (y val (fix)))\n", "      (= (w i64) (l.val.bits x))\n", "      (= (u i64) (l.val.bits y))\n", "      (= (a i64) (l.and w (i 34359738360)))\n", "      (= (b i64) (l.and u (i 34359738360)))\n", "      (= (c i64) (l.or a b))\n", "      (= (r val) (l.fix.word c) (attr tag0 t))\n", "      (ret r)))\n", "  (func ci_call ((x val (fix))) -> (val)\n", "    (attrs (effects read write alloc move hp trap div))\n", "    (block entry ((x val (fix)))\n", "      (= (w i64) (l.val.bits x))\n", "      (= (a i64) (l.and w (i 34359738360)))\n", "      (= (q val) (call (sym ci_run) x x))\n", "      (= (k i64) (l.val.bits q))\n", "      (= (b i64) (l.and k (i 34359738360)))\n", "      (= (c i64) (l.or a b))\n", "      (= (r val) (l.fix.word c) (attr tag0 t))\n", "      (ret r)))\n", "  (func ci_zx ((x i64) (y i64)) -> (i64) (attrs (effects read write alloc move hp trap div))\n", "    (block entry ((x i64) (y i64)) (= (a i64) (l.and x (i 4294967295))) (= (b i64) (l.and y (i 4294967295)))\n", "      (= (c i64) (l.or a b)) (ret c))))\n")
}

/// xa-air-opt-l-cse-imm64-fn over a function list.
pub fn xa_air_opt_ci64_st_fns(fns: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        xa_air_opt_ci64_st_fns(tail(fns), cons(xa_air_opt_l_cse_imm64_fn(head(fns)), acc))
    }
}

/// Non-imm32 constant CSE self-test: the call-free pair shares one materialized constant, the pair split by a call
/// and the 0xffffffff masks share none, and the rewritten module verifies. Returns the failing check names.
pub fn xa_air_opt_ci64_selftest() -> Val {
    let pr = xa_air_parse_str(xa_air_opt_ci64_st_src());
    if al_truthy(&(xa_air_err_p(pr))) {
        vec!["ci64-parse"]
    } else {
        let m0 = tail(pr);
        let m = xa_air_mk_mod(
            xa_air_mod_name(m0),
            xa_air_mod_data(m0),
            xa_air_opt_ci64_st_fns(xa_air_mod_funcs(m0), None),
            xa_air_mod_attrs(m0)
        );
        xa_air_opt_licm_st_fails(
            vec![
                xa_air_opt_kb_st_check((!head(xa_air_verify_mod(m)).is_none()), "ci64-out-verify"),
                xa_air_opt_kb_st_check((xa_air_opt_kb_st_ops(m, "ci_run", "l.add") == 1), "ci64-call-free-pair-shared"),
                xa_air_opt_kb_st_check((xa_air_opt_kb_st_ops(m, "ci_call", "l.add") == 0), "ci64-no-constant-across-call"),
                xa_air_opt_kb_st_check((xa_air_opt_kb_st_ops(m, "ci_zx", "l.add") == 0), "ci64-zext32-mask-not-shared")
            ],
            None
        )
    }
}

/// Collects entry-block `i64` parameter names into a map.
// local
fn xa_air_opt_us_entry_i64(params: Val, m: Val) -> Val {
    if params.is_none() {
        m
    } else {
        let p = head(params);
        xa_air_opt_us_entry_i64(tail(params), if al_truthy(&(xa_air_v_type_is_p(xa_air_v_param_type(p), "i64"))) {
            map_put(m, xa_air_v_param_name(p), true)
        } else {
            m
        })
    }
}

/// Returns `(v . k)` when block `blk` tests `(l.lt (var v) (imm-i k))` (`v` in `e64`, `1 <= k <= 4096`) in its `br`, else nil.
// local
fn xa_air_opt_us_blk_guard(blk: Val, e64: Val) -> Val {
    let tm = xa_air_blk_term(blk);
    if (!((!tm.is_none()) &&
        (xa_air_term_op(tm).to_string() == "br") &&
        pairp(xa_air_term_args(tm)) &&
        al_eq(xa_air_v_op_tag(head(xa_air_term_args(tm))), sym("var")))) {
        None
    } else {
        let cn = xa_air_v_op_arg1(head(xa_air_term_args(tm)));
        let insts = xa_air_blk_insts(blk);
        xa_air_opt_us_find_lt(insts, al_wrap((insts.len() - 1)), cn, e64)
    }
}

/// Scans block `insts` backwards for `(= (cn b1) (l.lt (var v) (imm-i k)))` with `v` in `e64` and `1 <= k <= 4096`.
// local
fn xa_air_opt_us_find_lt(insts: Vec<Val>, i: i64, cn: Val, e64: Val) -> Val {
    if (i < 0) {
        None
    } else {
        let ins = al_vec_ref(insts, i);
        let ds = xa_air_inst_dsts(ins);
        if (pairp(ds) && tail(ds).is_none() && (xa_air_v_dst_name(head(ds)) == cn)) {
            let args = xa_air_inst_args(ins);
            if ((xa_air_inst_op(ins).to_string() == "l.lt") &&
                pairp(args) &&
                pairp(tail(args)) &&
                al_eq(xa_air_v_op_tag(head(args)), sym("var")) &&
                e64.contains_key(xa_air_v_op_arg1(head(args))) &&
                al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i"))) {
                let k = xa_air_v_op_arg1(nth(1, args));
                if (numberp(k) && (!f64p(k)) && (k >= 1) && (k <= 4096)) {
                    cons(xa_air_v_op_arg1(head(args)), k)
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            xa_air_opt_us_find_lt(insts, al_wrap((i - 1)), cn, e64)
        }
    }
}

/// Scans blocks `b..nb-1` validating no `handler`/`switch`/`h.case`/`h.catch.enter` and grouping `(v . k)` guard sites.
// local
fn xa_air_opt_us_scan(blocks: Vec<Val>, b: i64, nb: i64, e64: Val, grp: Val, ord: Val) -> Val {
    if (b >= nb) {
        cons(grp, reverse(ord))
    } else {
        let blk = al_vec_ref(blocks, b);
        let attrs = xa_air_blk_attrs(blk);
        let tm = xa_air_blk_term(blk);
        let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
        if (al_truthy(&(xa_air_opt_tags_has_p(attrs, "handler"))) ||
            (top == "switch") ||
            al_truthy(&(xa_air_opt_us_has_abn_p(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len())))) {
            None
        } else {
            let g = if ((b == 0) || al_truthy(&(xa_air_opt_tags_has_p(attrs, "cold")))) {
                None
            } else {
                xa_air_opt_us_blk_guard(blk, e64)
            };
            if g.is_none() {
                xa_air_opt_us_scan(blocks, al_wrap((b + 1)), nb, e64, grp, ord)
            } else {
                let key = concat(head(g), ":", tail(g).to_string());
                let prev = grp.get(key);
                xa_air_opt_us_scan(blocks, al_wrap((b + 1)), nb, e64, map_put(grp, key, if prev.is_none() {
                    vec![head(g), tail(g), vec![b]]
                } else {
                    vec![head(g), tail(g), cons(b, nth(2, prev))]
                }), (if prev.is_none() { cons(key, ord) } else { ord }))
            }
        }
    }
}

/// True when any instruction in `insts[i..n)` is `h.case`/`h.catch.enter`, volatile/fence I/O, or carries facts.
// local
fn xa_air_opt_us_has_abn_p(insts: Vec<Val>, i: i64, n: i64) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        if ((op == "h.case") ||
            (op == "h.catch.enter") ||
            (op == "l.load.vol") ||
            (op == "l.store.vol") ||
            (op == "l.fence") ||
            (!xa_air_inst_facts(ins).is_none())) {
            true
        } else {
            xa_air_opt_us_has_abn_p(insts, al_wrap((i + 1)), n)
        }
    }
}

/// First candidate `(v k bids)` from `ks` appearing in >= 2 non-cold blocks, else nil.
// local
fn xa_air_opt_us_pick(ks: Val, grp: Val) -> Val {
    if ks.is_none() {
        None
    } else {
        let ent = grp.get(head(ks));
        if ((!ent.is_none()) && pairp(tail(nth(2, ent)))) {
            ent
        } else {
            xa_air_opt_us_pick(tail(ks), grp)
        }
    }
}

/// Lowest common dominator of two blocks `a` and `b` using `idom` and `rpo-pos`.
// local
fn xa_air_opt_us_lca2(a: i64, b: i64, idom: Val, rpo_pos: Val, fuel: i64) -> i64 {
    if (a == b) {
        a
    } else if (fuel <= 0) {
        0
    } else {
        let ra = xa_air_opt_rn_get(rpo_pos, a);
        let rb = xa_air_opt_rn_get(rpo_pos, b);
        if (ra.is_none() || rb.is_none()) {
            0
        } else if (ra > rb) {
            let pa = idom.get(a);
            if (pa.is_none() || (pa == a)) {
                0
            } else {
                xa_air_opt_us_lca2(pa, b, idom, rpo_pos, al_wrap((fuel - 1)))
            }
        } else {
            let pb = idom.get(b);
            if (pb.is_none() || (pb == b)) {
                0
            } else {
                xa_air_opt_us_lca2(a, pb, idom, rpo_pos, al_wrap((fuel - 1)))
            }
        }
    }
}

/// Lowest common dominator of block list `bs`.
// local
fn xa_air_opt_us_lca(bs: Val, cur: Val, idom: Val, rpo_pos: Val, fuel: i64) -> i64 {
    if bs.is_none() {
        cur
    } else {
        xa_air_opt_us_lca(tail(bs), xa_air_opt_us_lca2(cur, head(bs), idom, rpo_pos, fuel), idom, rpo_pos, fuel)
    }
}

/// Collects all blocks `b..nb-1` dominated by `s` into map `reg-m`, verifying block params carry no facts.
// local
fn xa_air_opt_us_dom_set(blocks: Vec<Val>, b: i64, nb: i64, s: i64, idom: Val, reg_m: Val) -> Val {
    if (b >= nb) {
        reg_m
    } else if al_truthy(&(xa_air_v_dom_p(s, b, idom))) {
        if al_truthy(&(xa_air_opt_us_params_facts_p(xa_air_blk_params(al_vec_ref(blocks, b))))) {
            None
        } else {
            xa_air_opt_us_dom_set(blocks, al_wrap((b + 1)), nb, s, idom, map_put(reg_m, b, true))
        }
    } else {
        xa_air_opt_us_dom_set(blocks, al_wrap((b + 1)), nb, s, idom, reg_m)
    }
}

/// True when any block parameter carries refinement facts.
// local
fn xa_air_opt_us_params_facts_p(ps: Val) -> Val {
    if ps.is_none() {
        None
    } else if (!xa_air_v_param_facts(head(ps)).is_none()) {
        true
    } else {
        xa_air_opt_us_params_facts_p(tail(ps))
    }
}

/// True when no string in `ks` begins with `pfx`.
// local
fn xa_air_opt_us_pfx_free_p(ks: Val, pfx: Val) -> Val {
    if ks.is_none() {
        true
    } else if ((head(ks).len() >= pfx.len()) &&
        ((&head(ks)[0..pfx.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == pfx)) {
        None
    } else {
        xa_air_opt_us_pfx_free_p(tail(ks), pfx)
    }
}

/// Picks prefix `"us<k>#"` unused as a prefix by any block name in `blkidx` or SSA var in `valtbl`.
// local
fn xa_air_opt_us_pick_pfx(k: i64, blkidx: Val, valtbl: Val) -> Val {
    let pfx = concat("us", k.to_string(), "#");
    if (al_truthy(&(xa_air_opt_us_pfx_free_p(map_keys(blkidx), pfx))) &&
        al_truthy(&(xa_air_opt_us_pfx_free_p(map_keys(valtbl), pfx)))) {
        pfx
    } else {
        xa_air_opt_us_pick_pfx(al_wrap((k + 1)), blkidx, valtbl)
    }
}

/// Builds `(bren-m . vren-m)` renaming maps for every block and SSA definition inside `reg-m`.
// local
fn xa_air_opt_us_ren_maps(blocks: Vec<Val>, b: i64, nb: i64, reg_m: Val, pfx: Val, bren: Val, vren: Val) -> Val {
    if (b >= nb) {
        cons(bren, vren)
    } else if (!reg_m.contains_key(b)) {
        xa_air_opt_us_ren_maps(blocks, al_wrap((b + 1)), nb, reg_m, pfx, bren, vren)
    } else {
        let blk = al_vec_ref(blocks, b);
        let bren1 = map_put(bren, xa_air_blk_name(blk), concat(pfx, xa_air_blk_name(blk)));
        let vren1 = xa_air_opt_us_ren_params(xa_air_blk_params(blk), pfx, vren);
        let insts = xa_air_blk_insts(blk);
        let vren2 = xa_air_opt_us_ren_insts(insts, 0, insts.len(), pfx, vren1);
        xa_air_opt_us_ren_maps(blocks, al_wrap((b + 1)), nb, reg_m, pfx, bren1, vren2)
    }
}

/// Adds param-name renamings `pn -> (var (cat pfx pn))` to `vren`.
// local
fn xa_air_opt_us_ren_params(ps: Val, pfx: Val, vren: Val) -> Val {
    if ps.is_none() {
        vren
    } else {
        let pn = xa_air_v_param_name(head(ps));
        xa_air_opt_us_ren_params(tail(ps), pfx, map_put(vren, pn, vec![sym("var"), concat(pfx, pn)]))
    }
}

/// Adds instruction-dst renamings `dn -> (var (cat pfx dn))` to `vren`.
// local
fn xa_air_opt_us_ren_insts(insts: Vec<Val>, i: i64, n: i64, pfx: Val, vren: Val) -> Val {
    if (i >= n) {
        vren
    } else {
        xa_air_opt_us_ren_insts(insts, al_wrap((i + 1)), n, pfx, xa_air_opt_us_ren_dsts(xa_air_inst_dsts(al_vec_ref(insts, i)), pfx, vren))
    }
}

/// Adds one instruction's destination names to `vren`.
// local
fn xa_air_opt_us_ren_dsts(ds: Val, pfx: Val, vren: Val) -> Val {
    if ds.is_none() {
        vren
    } else {
        let dn = xa_air_v_dst_name(head(ds));
        xa_air_opt_us_ren_dsts(tail(ds), pfx, map_put(vren, dn, vec![sym("var"), concat(pfx, dn)]))
    }
}

/// Renames `(name type ...)` param or dst tuples with `pfx`.
// local
fn xa_air_opt_us_pfx_defs(ds: Val, pfx: Val, acc: Val) -> Val {
    if ds.is_none() {
        reverse(acc)
    } else {
        xa_air_opt_us_pfx_defs(tail(ds), pfx, cons(cons(concat(pfx, head(head(ds))), tail(head(ds))), acc))
    }
}

/// Clones an operand tree renaming vars via `vren` and `blk-ref` targets via `bren`.
// local
fn xa_air_opt_us_clone_op(o: Val, vren: Val, bren: Val) -> Val {
    if (!pairp(o)) {
        o
    } else {
        let tg = head(o);
        if al_eq(tg, sym("var")) {
            let h = vren.get(nth(1, o));
            if h.is_none() {
                o
            } else {
                h
            }
        } else if al_eq(tg, sym("blk-ref")) {
            let nh = bren.get(nth(1, o));
            vec![
                sym("blk-ref"),
                (if nh.is_none() { nth(1, o) } else { nh }),
                xa_air_opt_us_clone_ops(nth(2, o), vren, bren, None)
            ]
        } else {
            o
        }
    }
}

/// Clones an operand list via `xa-air-opt-us-clone-op`.
// local
fn xa_air_opt_us_clone_ops(ops: Val, vren: Val, bren: Val, acc: Val) -> Val {
    if ops.is_none() {
        reverse(acc)
    } else {
        xa_air_opt_us_clone_ops(tail(ops), vren, bren, cons(xa_air_opt_us_clone_op(head(ops), vren, bren), acc))
    }
}

/// Clones one block's instruction vector with renamed dsts and operands.
// local
fn xa_air_opt_us_clone_insts(insts: Vec<Val>, i: i64, n: i64, pfx: Val, vren: Val, bren: Val, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let ins = al_vec_ref(insts, i);
        xa_air_opt_us_clone_insts(insts, al_wrap((i + 1)), n, pfx, vren, bren, cons(
            xa_air_mk_inst(
                xa_air_opt_us_pfx_defs(xa_air_inst_dsts(ins), pfx, None),
                xa_air_inst_op(ins),
                xa_air_opt_us_clone_ops(xa_air_inst_args(ins), vren, bren, None),
                None,
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            ),
            acc
        ))
    }
}

/// Rewrites outside-region blocks to redirect `sname -> gname`, and builds cold clones of `reg-m`.
// local
fn xa_air_opt_us_assemble(blocks: Vec<Val>, b: i64, nb: i64, reg_m: Val, sname: Val, gname: Val, pfx: Val, bren: Val, vren: Val, hot_acc: Val, cold_acc: Val) -> Val {
    if (b >= nb) {
        cons(reverse(hot_acc), reverse(cold_acc))
    } else {
        let blk = al_vec_ref(blocks, b);
        if (!reg_m.contains_key(b)) {
            let tm = xa_air_blk_term(blk);
            let ntm = if tm.is_none() {
                None
            } else {
                xa_air_mk_term(
                    xa_air_term_op(tm),
                    xa_air_opt_us_clone_ops(xa_air_term_args(tm), HashMap::new(), map_put(HashMap::new(), sname, gname), None),
                    xa_air_term_src(tm),
                    xa_air_term_attrs(tm)
                )
            };
            let nblk = xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                xa_air_blk_insts(blk),
                ntm,
                xa_air_blk_attrs(blk)
            );
            xa_air_opt_us_assemble(blocks, al_wrap((b + 1)), nb, reg_m, sname, gname, pfx, bren, vren, cons(nblk, hot_acc), cold_acc)
        } else {
            let tm = xa_air_blk_term(blk);
            let ctm = if tm.is_none() {
                None
            } else {
                xa_air_mk_term(
                    xa_air_term_op(tm),
                    xa_air_opt_us_clone_ops(xa_air_term_args(tm), vren, bren, None),
                    xa_air_term_src(tm),
                    xa_air_term_attrs(tm)
                )
            };
            let attrs = xa_air_blk_attrs(blk);
            let cattrs = (if al_truthy(&(xa_air_opt_tags_has_p(attrs, "cold"))) { attrs } else { cons("cold", attrs) });
            let cblk = xa_air_mk_blk(
                -1,
                bren.get(xa_air_blk_name(blk)),
                xa_air_opt_us_pfx_defs(xa_air_blk_params(blk), pfx, None),
                xa_air_opt_us_clone_insts(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len(), pfx, vren, bren, None),
                ctm,
                cattrs
            );
            xa_air_opt_us_assemble(blocks, al_wrap((b + 1)), nb, reg_m, sname, gname, pfx, bren, vren, cons(blk, hot_acc), cons(cblk, cold_acc))
        }
    }
}

/// Unswitches repeated entry-parameter length guards `(l.lt v K)` in `no-tc` raw functions by placing a single
/// dominating guard at the lowest common dominator `S` and cloning `S`'s dominated subtree as cold (`v < K`).
pub fn xa_air_opt_l_unswitch_fn(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    if ((nb < 4) ||
        (nb > 128) ||
        (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(fn_), "no-tc")))))) {
        fn_
    } else {
        let e64 = xa_air_opt_us_entry_i64(xa_air_blk_params(blocks[0]), HashMap::new());
        let sc = if (e64.len() == 0) {
            None
        } else {
            xa_air_opt_us_scan(blocks, 0, nb, e64, HashMap::new(), None)
        };
        let cand = (if sc.is_none() { None } else { xa_air_opt_us_pick(tail(sc), head(sc)) });
        if cand.is_none() {
            fn_
        } else {
            let v = nth(0, cand);
            let k = nth(1, cand);
            let bids = nth(2, cand);
            let blkidx = xa_air_fn_blkidx(fn_);
            let pri = xa_air_opt_blks_pri(blocks, blkidx);
            let rpo = nth(1, pri);
            let idom = nth(2, pri);
            let rpo_pos = xa_air_opt_build_rpo_num(rpo, 0, HashMap::new());
            let s = xa_air_opt_us_lca(tail(bids), head(bids), idom, rpo_pos, al_wrap((nb + 2)));
            let reg_m = (if (s <= 0) { None } else { xa_air_opt_us_dom_set(blocks, 0, nb, s, idom, HashMap::new()) });
            if (reg_m.is_none() || (reg_m.len() > 80)) {
                fn_
            } else {
                let pfx = xa_air_opt_us_pick_pfx(0, blkidx, xa_air_fn_valtbl(fn_));
                let sblk = al_vec_ref(blocks, s);
                let sname = xa_air_blk_name(sblk);
                let gname = concat(pfx, "guard");
                let cnm = concat(pfx, "c");
                let gparams = xa_air_opt_us_pfx_defs(xa_air_blk_params(sblk), concat(pfx, "p_"), None);
                let gargs = xa_air_opt_licm_param_vars(gparams, None);
                let rm = xa_air_opt_us_ren_maps(blocks, 0, nb, reg_m, pfx, HashMap::new(), HashMap::new());
                let bren = head(rm);
                let vren = tail(rm);
                let gblk = xa_air_mk_blk(
                    -1,
                    gname,
                    gparams,
                    vec![
                        xa_air_mk_inst(
                            vec![vec![cnm, "b1"]],
                            "l.lt",
                            vec![vec![sym("var"), v], vec![sym("imm-i"), k]],
                            None,
                            None,
                            None
                        )
                    ],
                    xa_air_mk_term(
                        "br",
                        vec![
                            vec![sym("var"), cnm],
                            vec![sym("blk-ref"), bren.get(sname), gargs],
                            vec![sym("blk-ref"), sname, gargs]
                        ],
                        None,
                        None
                    ),
                    None
                );
                let ab = xa_air_opt_us_assemble(blocks, 0, nb, reg_m, sname, gname, pfx, bren, vren, None, None);
                let all_blks = xa_air_list_to_vec(xa_append_fast(head(ab), cons(gblk, tail(ab))));
                xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn_, all_blks))
            }
        }
    }
}

/// Bit pattern of the binary64 constant 2.0, the multiplier that `l.fmul x 2.0` -> `l.fadd x x` removes.
pub fn xa_air_opt_kb_f64_two_bits() -> Val {
    4611686018427387904
}

/// 2^52, the weight of the lowest biased-exponent bit of a binary64 pattern.
pub fn xa_air_opt_kb_f64_p52() -> Val {
    4503599627370496
}

/// Fields `(neg e m)` of a signed 64-bit binary64 pattern: the sign flag, the biased exponent 0..2047 and the 52
/// significand bits.
pub fn xa_air_opt_kb_f64_fields(b: Val) -> Val {
    let neg = (b < 0);
    let mag = (if al_truthy(&(neg)) { (b + xa_air_opt_kb_two63()) } else { b });
    let e = al_div(mag, xa_air_opt_kb_f64_p52());
    vec![neg, e, (mag - (e * xa_air_opt_kb_f64_p52()))]
}

/// Exact binary64 value of a signed 64-bit pattern, or nil for a NaN pattern. Only power-of-two scaling of an integer
/// below 2^53 is used (xa-be-a64-f64-ldexp), and every intermediate value is representable, so no step rounds.
pub fn xa_air_opt_kb_f64_of_bits(b: Val) -> Val {
    let fl = xa_air_opt_kb_f64_fields(b);
    let e = nth(1, fl);
    let m = nth(2, fl);
    if ((e == 2047) && (!(m == 0))) {
        None
    } else {
        let v = (if (e == 2047) { f64("inf") } else { (if (e == 0) { xa_be_a64_f64_ldexp(f64(m), -1074) } else { xa_be_a64_f64_ldexp(f64((m + xa_air_opt_kb_f64_p52())), (e - 1075)) }) });
        if al_truthy(&(nth(0, fl))) {
            (v * f64(-1))
        } else {
            v
        }
    }
}

/// Pattern of 1/c for a constant pattern c = +-2^k with -1022 <= k <= 1022 (zero significand, biased exponent e in
/// 1..2045, so 1/c = +-2^-k has biased exponent 2046 - e and is normal too), or nil for any other pattern.
pub fn xa_air_opt_kb_f64_recip_pow2(b: Val) -> Val {
    let fl = xa_air_opt_kb_f64_fields(b);
    let e = nth(1, fl);
    if ((!(nth(2, fl) == 0)) || (e < 1) || (e > 2045)) {
        None
    } else {
        let r = ((2046 - e) * xa_air_opt_kb_f64_p52());
        if al_truthy(&(nth(0, fl))) {
            (r - xa_air_opt_kb_two63())
        } else {
            r
        }
    }
}

/// Pattern of a folded result, or nil when it is a NaN (whose sign is target-specific).
pub fn xa_air_opt_kb_f64_result(r: Val) -> Val {
    if (r == r) {
        xa_be_a64_f64_to_bits(r)
    } else {
        None
    }
}

/// Folds `l.fadd`/`l.fsub`/`l.fmul`/`l.fdiv` over two constant patterns with the compiler's IEEE-754 arithmetic, or
/// nil when an operand or the result is a NaN.
pub fn xa_air_opt_kb_f64_bin(opstr: Val, ba: Val, bb: Val) -> Val {
    let x = xa_air_opt_kb_f64_of_bits(ba);
    let y = xa_air_opt_kb_f64_of_bits(bb);
    if (x.is_none() || y.is_none()) {
        None
    } else if (opstr == "l.fadd") {
        xa_air_opt_kb_f64_result((x + y))
    } else if (opstr == "l.fsub") {
        xa_air_opt_kb_f64_result((x - y))
    } else if (opstr == "l.fmul") {
        xa_air_opt_kb_f64_result((x * y))
    } else {
        xa_air_opt_kb_f64_result((x / y))
    }
}

/// Folds `l.fsqrt` of a constant pattern (correctly rounded on every host; sqrt(-0) = -0), or nil for a NaN operand or
/// a negative one (NaN result).
pub fn xa_air_opt_kb_f64_sqrt(ba: Val) -> Val {
    let x = xa_air_opt_kb_f64_of_bits(ba);
    if x.is_none() {
        None
    } else {
        xa_air_opt_kb_f64_result(f64sqrt(x))
    }
}

/// Truth ('true or 'false) of `l.fcmp pred` over two non-NaN constant patterns, or nil for a NaN operand or an unknown
/// predicate. With no NaN, every ordered and unordered predicate reduces to the plain comparison (x <= y is not y < x).
pub fn xa_air_opt_kb_f64_cmp(pred: Val, ba: Val, bb: Val) -> Val {
    let x = xa_air_opt_kb_f64_of_bits(ba);
    let y = xa_air_opt_kb_f64_of_bits(bb);
    if (x.is_none() || y.is_none()) {
        None
    } else if ((pred == "olt") || (pred == "lt")) {
        if (x < y) {
            sym("true")
        } else {
            sym("false")
        }
    } else if ((pred == "ogt") || (pred == "gt")) {
        if (y < x) {
            sym("true")
        } else {
            sym("false")
        }
    } else if ((pred == "ole") || (pred == "le")) {
        if (y < x) {
            sym("false")
        } else {
            sym("true")
        }
    } else if ((pred == "oge") || (pred == "ge")) {
        if (x < y) {
            sym("false")
        } else {
            sym("true")
        }
    } else if ((pred == "oeq") || (pred == "eq") || (pred == "ueq")) {
        if (x == y) {
            sym("true")
        } else {
            sym("false")
        }
    } else if ((pred == "one") || (pred == "une") || (pred == "ne")) {
        if (x == y) {
            sym("false")
        } else {
            sym("true")
        }
    } else {
        None
    }
}

/// Constant pattern of an operand under the constant map cm (an `f64` SSA name -> its pattern), or nil.
pub fn xa_air_opt_kb_f64_opnd(op: Val, cm: Val) -> Val {
    if al_eq(xa_air_v_op_tag(op), sym("var")) {
        cm.get(xa_air_v_op_arg1(op))
    } else {
        None
    }
}

/// Pattern an instruction defines when it is an `f64` constant `(l.bitcast (type f64) (i BITS))`, or nil.
pub fn xa_air_opt_kb_f64_const_of(ins: Val, opstr: Val) -> Val {
    let args = xa_air_inst_args(ins);
    let ds = xa_air_inst_dsts(ins);
    if ((opstr == "l.bitcast") &&
        pairp(ds) &&
        tail(ds).is_none() &&
        (xa_air_v_dst_type(head(ds)).to_string() == "f64") &&
        pairp(args) &&
        pairp(tail(args)) &&
        tail(tail(args)).is_none() &&
        al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")) &&
        (xa_air_v_op_arg1(head(args)).to_string() == "f64") &&
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) &&
        numberp(xa_air_v_op_arg1(nth(1, args))) &&
        (!(f64p(xa_air_v_op_arg1(nth(1, args))))) &&
        al_truthy(&(xa_air_opt_kb_word_p(xa_air_v_op_arg1(nth(1, args)))))) {
        xa_air_v_op_arg1(nth(1, args))
    } else {
        None
    }
}

/// True for the float ops this section rewrites.
pub fn xa_air_opt_kb_f64_op_p(opstr: Val) -> Val {
    (
        (opstr == "l.fdiv") ||
        (
            (opstr == "l.fmul") ||
            ((opstr == "l.fadd") || ((opstr == "l.fsub") || ((opstr == "l.fsqrt") || (opstr == "l.fcmp"))))
        )
    )
}

/// Scan of insts[i..n) adding every `f64` constant to cm and setting the flag once a rewritable float op appears;
/// returns `(cm . flag)`.
pub fn xa_air_opt_kb_f64_scan_insts(insts: Vec<Val>, i: i64, n: i64, cm: Val, flag: Val) -> Val {
    if (i >= n) {
        cons(cm, flag)
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins);
        let opstr = (if stringp(op) { op } else { op.to_string() });
        let c = if ((opstr.len() < 4) || (!(al_at(opstr, 2) == 98))) {
            None
        } else {
            xa_air_opt_kb_f64_const_of(ins, opstr)
        };
        xa_air_opt_kb_f64_scan_insts(insts, al_wrap((i + 1)), n, (if c.is_none() { cm } else { map_put(cm, xa_air_v_dst_name(head(xa_air_inst_dsts(ins))), c) }), if al_truthy(&(flag)) {
            flag
        } else {
            if (opstr.len() >= 5) {
                (if (al_at(opstr, 2) == 102) { xa_air_opt_kb_f64_op_p(opstr) } else { None })
            } else {
                None
            }
        })
    }
}

/// xa-air-opt-kb-f64-scan-insts over blocks[b..nb).
pub fn xa_air_opt_kb_f64_scan(blocks: Vec<Val>, b: i64, nb: i64, cm: Val, flag: Val) -> Val {
    if (b >= nb) {
        cons(cm, flag)
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
        let r = xa_air_opt_kb_f64_scan_insts(insts, 0, insts.len(), cm, flag);
        xa_air_opt_kb_f64_scan(blocks, al_wrap((b + 1)), nb, head(r), tail(r))
    }
}

/// `f64` constant instruction defining dsts as the pattern bits, keeping the replaced instruction's source.
pub fn xa_air_opt_kb_f64_const_inst(dsts: Val, bits: Val, isrc: Val) -> Val {
    xa_air_mk_inst(
        dsts,
        "l.bitcast",
        vec![vec![sym("imm-type"), "f64"], vec![sym("imm-i"), bits]],
        None,
        isrc,
        None
    )
}

/// Rewrite of one binary `f64` op (dst d, operands a and b): a folded constant (outside loops, lp nil), `x / 2^k` as
/// `x * 2^-k` (with a fresh constant from tmp) or `x * 2.0` as `x + x`. Returns `(acc cm tmp)` with the replacement
/// prepended to the reversed list acc, or nil when the instruction stays.
pub fn xa_air_opt_kb_f64_rw_bin(ins: Val, opstr: Val, d: Val, a: Val, b: Val, cm: Val, valtbl: Val, tmp: Val, acc: Val, lp: Val) -> Val {
    let ca = xa_air_opt_kb_f64_opnd(a, cm);
    let cb = xa_air_opt_kb_f64_opnd(b, cm);
    let dsts = xa_air_inst_dsts(ins);
    let isrc = xa_air_inst_src(ins);
    let fv = if (al_truthy(&(lp)) || ca.is_none() || cb.is_none()) {
        None
    } else {
        xa_air_opt_kb_f64_bin(opstr, ca, cb)
    };
    let rb = if ((!fv.is_none()) || cb.is_none() || (!(opstr == "l.fdiv"))) {
        None
    } else {
        xa_air_opt_kb_f64_recip_pow2(cb)
    };
    if (!fv.is_none()) {
        vec![cons(xa_air_opt_kb_f64_const_inst(dsts, fv, isrc), acc), map_put(cm, d, fv), tmp]
    } else if (!rb.is_none()) {
        let fr = xa_air_opt_fresh_var("kf_", tmp, valtbl);
        vec![
            cons(
                xa_air_mk_inst(
                    dsts,
                    "l.fmul",
                    vec![a, vec![sym("var"), head(fr)]],
                    xa_air_inst_facts(ins),
                    isrc,
                    xa_air_inst_attrs(ins)
                ),
                cons(xa_air_opt_kb_f64_const_inst(vec![vec![head(fr), "f64"]], rb, isrc), acc)
            ),
            cm,
            tail(fr)
        ]
    } else if (!(opstr == "l.fmul")) {
        None
    } else if ((!cb.is_none()) && (cb == xa_air_opt_kb_f64_two_bits())) {
        vec![
            cons(
                xa_air_mk_inst(dsts, "l.fadd", vec![a, a], xa_air_inst_facts(ins), isrc, xa_air_inst_attrs(ins)),
                acc
            ),
            cm,
            tmp
        ]
    } else if ((!ca.is_none()) && (ca == xa_air_opt_kb_f64_two_bits())) {
        vec![
            cons(
                xa_air_mk_inst(dsts, "l.fadd", vec![b, b], xa_air_inst_facts(ins), isrc, xa_air_inst_attrs(ins)),
                acc
            ),
            cm,
            tmp
        ]
    } else {
        None
    }
}

/// Rewrite of one instruction (see xa-air-opt-kb-f64-rw-bin; `l.fsqrt` folds outside loops, `l.fcmp` anywhere).
/// Returns `(acc cm tmp)` or nil when the instruction stays.
pub fn xa_air_opt_kb_f64_rw(ins: Val, cm: Val, valtbl: Val, tmp: Val, acc: Val, lp: Val) -> Val {
    let ds = xa_air_inst_dsts(ins);
    let dn = (if (pairp(ds) && tail(ds).is_none()) { xa_air_v_dst_name(head(ds)) } else { None });
    let dty = (if dn.is_none() { "" } else { xa_air_v_dst_type(head(ds)).to_string() });
    let op = xa_air_inst_op(ins);
    let opstr = (if stringp(op) { op } else { op.to_string() });
    let args = xa_air_inst_args(ins);
    let na = xa_list_len(args);
    if (dn.is_none() ||
        (opstr.len() < 6) ||
        (!(al_at(opstr, 2) == 102)) ||
        (!al_truthy(&(xa_air_opt_kb_f64_op_p(opstr))))) {
        None
    } else if (opstr == "l.fcmp") {
        let tv = if ((dty == "b1") &&
                (na == 3) &&
                al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) &&
                (!((xa_air_opt_kb_f64_opnd(nth(1, args), cm)).is_none())) &&
                (!((xa_air_opt_kb_f64_opnd(nth(2, args), cm)).is_none()))) {
            xa_air_opt_kb_f64_cmp(xa_air_v_op_arg1(head(args)).to_string(), xa_air_opt_kb_f64_opnd(nth(1, args), cm), xa_air_opt_kb_f64_opnd(nth(2, args), cm))
        } else {
            None
        };
        if tv.is_none() {
            None
        } else {
            vec![
                cons(
                    xa_air_opt_l_b1_fold_inst(ds, xa_air_inst_src(ins), xa_air_inst_attrs(ins), al_eq(tv, sym("true"))),
                    acc
                ),
                cm,
                tmp
            ]
        }
    } else if (!(dty == "f64")) {
        None
    } else if (opstr == "l.fsqrt") {
        let ca = (if ((na == 1) && (!al_truthy(&(lp)))) { xa_air_opt_kb_f64_opnd(head(args), cm) } else { None });
        let fv = (if ca.is_none() { None } else { xa_air_opt_kb_f64_sqrt(ca) });
        if fv.is_none() {
            None
        } else {
            vec![
                cons(xa_air_opt_kb_f64_const_inst(ds, fv, xa_air_inst_src(ins)), acc),
                map_put(cm, dn, fv),
                tmp
            ]
        }
    } else if (na == 2) {
        xa_air_opt_kb_f64_rw_bin(ins, opstr, dn, head(args), nth(1, args), cm, valtbl, tmp, acc, lp)
    } else {
        None
    }
}

/// Rewrites insts[i..n) under cm (lp: the block lies on a cycle); returns `(insts-or-nil cm tmp)`, the new vector
/// being nil when nothing changed.
pub fn xa_air_opt_kb_f64_rw_insts(insts: Vec<Val>, i: i64, n: i64, cm: Val, valtbl: Val, tmp: Val, acc: Val, chg: Val, lp: Val) -> Val {
    if (i >= n) {
        vec![(if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { None }), cm, tmp]
    } else {
        let ins = al_vec_ref(insts, i);
        let r = xa_air_opt_kb_f64_rw(ins, cm, valtbl, tmp, acc, lp);
        if r.is_none() {
            xa_air_opt_kb_f64_rw_insts(insts, al_wrap((i + 1)), n, cm, valtbl, tmp, cons(ins, acc), chg, lp)
        } else {
            xa_air_opt_kb_f64_rw_insts(insts, al_wrap((i + 1)), n, nth(1, r), valtbl, nth(2, r), head(r), true, lp)
        }
    }
}

/// True when insts[i..n) hold an `f64` arithmetic op or square root whose operands are all constants under cm (a
/// fold candidate).
pub fn xa_air_opt_kb_f64_cc_p(insts: Vec<Val>, i: i64, n: i64, cm: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(insts, i);
        let opstr = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        if (al_truthy(&(xa_air_opt_kb_f64_op_p(opstr))) &&
            (!(opstr == "l.fcmp")) &&
            pairp(args) &&
            (!((xa_air_opt_kb_f64_opnd(head(args), cm)).is_none())) &&
            (tail(args).is_none() || (!((xa_air_opt_kb_f64_opnd(nth(1, args), cm)).is_none())))) {
            true
        } else {
            xa_air_opt_kb_f64_cc_p(insts, al_wrap((i + 1)), n, cm)
        }
    }
}

/// Rewrites the reachable blocks in reverse post-order, so a constant folded in a dominator feeds its users; returns
/// the block index -> rewritten block map. Arithmetic folds only in blocks off every cycle: inside a loop, LICM already
/// computes an invariant constant expression once in the preheader, while a folded constant becomes an optional move
/// that LICM's register-pressure budget may keep in the loop, rematerialized on every iteration.
pub fn xa_air_opt_kb_f64_rw_blks(rpo: Val, blocks: Vec<Val>, blkidx: Val, cm: Val, valtbl: Val, tmp: Val, blks_m: Val) -> Val {
    if rpo.is_none() {
        blks_m
    } else {
        let b = head(rpo);
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let lp = if al_truthy(&(xa_air_opt_kb_f64_cc_p(insts, 0, insts.len(), cm))) {
            xa_air_opt_licm_sink_cyc_p(
                xa_air_opt_blk_succs_opt(blk, blkidx, None),
                b,
                -1,
                HashMap::new(),
                blocks,
                blkidx
            )
        } else {
            None
        };
        let r = xa_air_opt_kb_f64_rw_insts(insts, 0, insts.len(), cm, valtbl, tmp, None, None, lp);
        xa_air_opt_kb_f64_rw_blks(tail(rpo), blocks, blkidx, nth(1, r), valtbl, nth(2, r), if head(r).is_none() {
            blks_m
        } else {
            map_put(blks_m, head(rpo), xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                head(r),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            ))
        })
    }
}

/// Exact f64 constant folding and strength reduction over one `loop-opt` function (see the section header): returns
/// the rebuilt function, or fn itself when it has no `f64` constant feeding a rewritable float op.
pub fn xa_air_opt_kb_f64_fn(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = (if vecp(blocks) { blocks.len() } else { 0 });
    let sc = if ((nb == 0) || (!(al_truthy(&(xa_air_opt_licm_tag_p(xa_air_fn_attrs(fn_), "loop-opt")))))) {
        None
    } else {
        xa_air_opt_kb_f64_scan(blocks, 0, nb, HashMap::new(), None)
    };
    if (sc.is_none() || tail(sc).is_none() || (head(sc).len() == 0)) {
        fn_
    } else {
        let blkidx = xa_air_fn_blkidx(fn_);
        let rpo = head(xa_air_opt_blks_rpo_opt(blocks, blkidx, xa_air_opt_has_handler_p(blocks, 0, nb)));
        let bm = xa_air_opt_kb_f64_rw_blks(rpo, blocks, blkidx, head(sc), xa_air_fn_valtbl(fn_), 0, HashMap::new());
        if (bm.len() == 0) {
            fn_
        } else {
            xa_air_opt_rebuild_fn_bi(fn_, xa_air_opt_h_merge_blks(blocks, 0, nb, bm, None), blkidx)
        }
    }
}

/// Non-NaN bit patterns the f64 self-test round-trips: both zeros, the smallest and largest positive subnormals,
/// the smallest normal, +-1.0, 0.1, 1e-300, 2^1023, +-DBL_MAX, both infinities and the smallest negative subnormal.
pub fn xa_air_opt_kb_f64_st_pats() -> Val {
    vec![
        0,
        -9223372036854775808,
        1,
        4503599627370495,
        4503599627370496,
        4607182418800017408,
        -4616189618054758400,
        4591870180066957722,
        118622047889322841,
        9214364837600034816,
        9218868437227405311,
        -4503599627370497,
        9218868437227405312,
        -4503599627370496,
        -9223372036854775807
    ]
}

/// NaN bit patterns (quiet, signaling, negative quiet, all ones): none may decode or fold.
pub fn xa_air_opt_kb_f64_st_nans() -> Val {
    vec![9221120237041090560, 9218868437227405313, -2251799813685248, -1]
}

/// Failing pattern of a list whose decode and re-encode is not the identity, or nil.
pub fn xa_air_opt_kb_f64_st_rt(ps: Val) -> Val {
    if ps.is_none() {
        None
    } else if al_truthy(&({
        let v = xa_air_opt_kb_f64_of_bits(head(ps));
        ((!v.is_none()) && (xa_be_a64_f64_to_bits(v) == head(ps)))
    })) {
        xa_air_opt_kb_f64_st_rt(tail(ps))
    } else {
        head(ps)
    }
}

/// True when no pattern of the list decodes (all are NaNs).
pub fn xa_air_opt_kb_f64_st_nan_p(ps: Val) -> Val {
    if ps.is_none() {
        true
    } else if xa_air_opt_kb_f64_of_bits(head(ps)).is_none() {
        xa_air_opt_kb_f64_st_nan_p(tail(ps))
    } else {
        None
    }
}

/// Pattern of +-2^k for -1074 <= k <= 1023 (negative when neg).
pub fn xa_air_opt_kb_f64_st_pow2(k: i64, neg: Val) -> Val {
    let m = if (k >= -1022) {
        (al_wrap((k + 1023)) * xa_air_opt_kb_f64_p52())
    } else {
        xa_air_opt_kb_pow2(al_wrap((k + 1074)))
    };
    if al_truthy(&(neg)) {
        (m - xa_air_opt_kb_two63())
    } else {
        m
    }
}

/// True when, for every x pattern, x / c and x * c' have equal bits, x * 2 equals x + x, and c' is 1/c for c = +-2^k.
pub fn xa_air_opt_kb_f64_st_ident_p(xs: Val, c: Val, rc: Val) -> Val {
    if xs.is_none() {
        true
    } else {
        let x = xa_air_opt_kb_f64_of_bits(head(xs));
        let cv = xa_air_opt_kb_f64_of_bits(c);
        let rv = xa_air_opt_kb_f64_of_bits(rc);
        if (xa_be_a64_f64_to_bits((x / cv)) == xa_be_a64_f64_to_bits((x * rv))) {
            if (xa_be_a64_f64_to_bits((x * f64(2))) == xa_be_a64_f64_to_bits((x + x))) {
                xa_air_opt_kb_f64_st_ident_p(tail(xs), c, rc)
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// True when every exponent k of ks (and -k) has a reciprocal pattern 2^-k that also satisfies the identities.
pub fn xa_air_opt_kb_f64_st_recip_p(ks: Val, neg: Val) -> Val {
    if ks.is_none() {
        true
    } else {
        let c = xa_air_opt_kb_f64_st_pow2(head(ks), neg);
        let rc = xa_air_opt_kb_f64_recip_pow2(c);
        if (!rc.is_none()) {
            if (rc == xa_air_opt_kb_f64_st_pow2(al_wrap((0 - head(ks))), neg)) {
                if al_truthy(&(xa_air_opt_kb_f64_st_ident_p(xa_air_opt_kb_f64_st_pats(), c, rc))) {
                    xa_air_opt_kb_f64_st_recip_p(tail(ks), neg)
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

/// Fixture functions of the f64 folding self-test: reducible and irreducible divisions, doubling, constant folds
/// (finite, subnormal, overflowing, signed-zero) and NaN-producing operations that must stay, and a folded compare.
pub fn xa_air_opt_kb_f64_st_src() -> Val {
    concat("(air-module kbf_st\n", "  (func kbf_div ((x f64)) -> (f64)\n", "    (attrs loop-opt)\n", "    (block entry ((x f64))\n", "      (= (c2 f64) (l.bitcast (type f64) (i 4611686018427387904)))\n", "      (= (q1 f64) (l.fdiv x c2))\n", "      (= (cq f64) (l.bitcast (type f64) (i -4625196817309499392)))\n", "      (= (q2 f64) (l.fdiv q1 cq))\n", "      (= (c3 f64) (l.bitcast (type f64) (i 4613937818241073152)))\n", "      (= (q3 f64) (l.fdiv q2 c3))\n", "      (= (cb f64) (l.bitcast (type f64) (i 9214364837600034816)))\n", "      (= (q4 f64) (l.fdiv q3 cb))\n", "      (= (cs f64) (l.bitcast (type f64) (i 2251799813685248)))\n", "      (= (q5 f64) (l.fdiv q4 cs))\n", "      (= (cz f64) (l.bitcast (type f64) (i -9223372036854775808)))\n", "      (= (q6 f64) (l.fdiv q5 cz))\n", "      (= (q7 f64) (l.fdiv c2 q6))\n", "      (ret q7)))\n", "  (func kbf_mul ((x f64)) -> (f64)\n", "    (attrs loop-opt)\n", "    (block entry ((x f64))\n", "      (= (c2 f64) (l.bitcast (type f64) (i 4611686018427387904)))\n", "      (= (m1 f64) (l.fmul x c2))\n", "      (= (m2 f64) (l.fmul c2 m1))\n", "      (= (c3 f64) (l.bitcast (type f64) (i 4613937818241073152)))\n", "      (= (m3 f64) (l.fmul m2 c3))\n", "      (ret m3)))\n", "  (func kbf_fold () -> (f64)\n", "    (attrs loop-opt)\n", "    (block entry ()\n", "      (= (a f64) (l.bitcast (type f64) (i 4609434218613702656)))\n", "      (= (b f64) (l.bitcast (type f64) (i 4611686018427387904)))\n", "      (= (c f64) (l.bitcast (type f64) (i 4613937818241073152)))\n", "      (= (p f64) (l.fmul b c))\n", "      (= (s f64) (l.fadd a p))\n", "      (= (o1 f64) (l.bitcast (type f64) (i 4591870180066957722)))\n", "      (= (o2 f64) (l.bitcast (type f64) (i 4596373779694328218)))\n", "      (= (o3 f64) (l.fadd o1 o2))\n", "      (= (g f64) (l.bitcast (type f64) (i 4612248968380809216)))\n", "      (= (sq f64) (l.fsqrt g))\n", "      (= (d f64) (l.fdiv s sq))\n", "      (= (e f64) (l.fsub d o3))\n", "      (ret e)))\n", "  (func kbf_edge () -> (f64)\n", "    (attrs loop-opt)\n", "    (block entry ()\n", "      (= (mn f64) (l.bitcast (type f64) (i 4503599627370496)))\n", "      (= (c4 f64) (l.bitcast (type f64) (i 4616189618054758400)))\n", "      (= (sn f64) (l.fdiv mn c4))\n", "      (= (h f64) (l.bitcast (type f64) (i 9094988921128908188)))\n", "      (= (ov f64) (l.fmul h h))\n", "      (= (nz f64) (l.bitcast (type f64) (i -9223372036854775808)))\n", "      (= (zz f64) (l.fadd nz nz))\n", "      (= (z f64) (l.bitcast (type f64) (i 0)))\n", "      (= (nn f64) (l.fdiv z z))\n", "      (= (iv f64) (l.bitcast (type f64) (i 9218868437227405312)))\n", "      (= (ni f64) (l.fsub iv iv))\n", "      (= (m1 f64) (l.bitcast (type f64) (i -4616189618054758400)))\n", "      (= (sr f64) (l.fsqrt m1))\n", "      (= (qn f64) (l.bitcast (type f64) (i 9221120237041090561)))\n", "      (= (pn f64) (l.fadd qn z))\n", "      (= (t1 f64) (l.fadd sn ov))\n", "      (= (t2 f64) (l.fadd t1 zz))\n", "      (= (t3 f64) (l.fadd t2 nn))\n", "      (= (t4 f64) (l.fadd t3 ni))\n", "      (= (t5 f64) (l.fadd t4 sr))\n", "      (= (t6 f64) (l.fadd t5 pn))\n", "      (ret t6)))\n", "  (func kbf_cmp () -> (i64)\n", "    (attrs loop-opt)\n", "    (block entry ()\n", "      (= (a f64) (l.bitcast (type f64) (i 4609434218613702656)))\n", "      (= (b f64) (l.bitcast (type f64) (i 4611686018427387904)))\n", "      (= (k1 b1) (l.fcmp (sym olt) a b))\n", "      (= (k2 b1) (l.fcmp (sym oge) a b))\n", "      (= (one i64) (l.add (i 1) (i 0)))\n", "      (= (two i64) (l.add (i 2) (i 0)))\n", "      (br k1 yes no))\n", "    (block yes () (ret one))\n", "    (block no () (ret two))))\n")
}

/// Number of instructions of function fname in module m whose op is op, after xa-air-opt-kb-f64-fn.
pub fn xa_air_opt_kb_f64_st_ops(m: Val, fname: Val, op: Val) -> i64 {
    let fn_ = xa_air_opt_licm_st_find_fn(m, fname);
    if fn_.is_none() {
        -1
    } else {
        let bs = xa_air_fn_blocks(fn_);
        xa_air_opt_kb_st_count_op(bs, 0, bs.len(), op, 0)
    }
}

/// Constant pattern now defining dn in function fname of module m, or nil when dn is not an `f64` constant.
pub fn xa_air_opt_kb_f64_st_bits(m: Val, fname: Val, dn: Val) -> Val {
    let ins = xa_air_opt_kb_st_def(m, fname, dn);
    if ins.is_none() {
        None
    } else {
        xa_air_opt_kb_f64_const_of(ins, xa_air_inst_op(ins).to_string())
    }
}

/// True when an instruction of function fname multiplies by an `f64` constant of pattern bits.
pub fn xa_air_opt_kb_f64_st_mul_by_p(m: Val, fname: Val, bits: Val) -> Val {
    let fn_ = xa_air_opt_licm_st_find_fn(m, fname);
    if (!fn_.is_none()) {
        xa_air_opt_kb_f64_st_mul_insts_p(xa_air_blk_insts(xa_air_fn_blocks(fn_)[0]), 0, m, fname, bits)
    } else {
        None
    }
}

/// xa-air-opt-kb-f64-st-mul-by-p over insts[i..].
pub fn xa_air_opt_kb_f64_st_mul_insts_p(insts: Vec<Val>, i: i64, m: Val, fname: Val, bits: Val) -> Val {
    if (i >= insts.len()) {
        None
    } else if (((xa_air_inst_op(al_vec_ref(insts, i))).to_string() == "l.fmul") &&
        al_truthy(&({
            let a1 = nth(1, xa_air_inst_args(al_vec_ref(insts, i)));
            (
                al_eq(xa_air_v_op_tag(a1), sym("var")) &&
                (xa_air_opt_kb_f64_st_bits(m, fname, xa_air_v_op_arg1(a1)) == bits)
            )
        }))) {
        true
    } else {
        xa_air_opt_kb_f64_st_mul_insts_p(insts, al_wrap((i + 1)), m, fname, bits)
    }
}

/// f64 folding self-test: exact pattern decoding, the reciprocal rule and its identities on the host's own IEEE-754
/// arithmetic (signed zeros, subnormals, DBL_MAX and infinities included), and the fixture's rewrites. Returns the
/// failing check names.
pub fn xa_air_opt_kb_f64_selftest() -> Val {
    let pr = xa_air_parse_str(xa_air_opt_kb_f64_st_src());
    let m0 = (if al_truthy(&(xa_air_err_p(pr))) { None } else { tail(pr) });
    let m = if m0.is_none() {
        None
    } else {
        xa_air_mk_mod(
            xa_air_mod_name(m0),
            xa_air_mod_data(m0),
            xa_air_opt_kb_f64_st_fns(xa_air_mod_funcs(m0), None),
            xa_air_mod_attrs(m0)
        )
    };
    let ks = vec![1, 2, 3, 100, 1022, 0];
    if m.is_none() {
        vec!["kbf-parse"]
    } else {
        xa_air_opt_licm_st_fails(
            vec![
                xa_air_opt_kb_st_check(xa_air_opt_kb_f64_st_rt(xa_air_opt_kb_f64_st_pats()).is_none(), "kbf-roundtrip"),
                xa_air_opt_kb_st_check(xa_air_opt_kb_f64_st_nan_p(xa_air_opt_kb_f64_st_nans()), "kbf-nan-no-decode"),
                xa_air_opt_kb_st_check(if al_truthy(&(xa_air_opt_kb_f64_st_recip_p(ks, None))) {
                    if al_truthy(&(xa_air_opt_kb_f64_st_recip_p(ks, true))) {
                        if al_truthy(&(xa_air_opt_kb_f64_st_recip_p(vec![-1, -3, -100, -1022], None))) {
                            xa_air_opt_kb_f64_st_recip_p(vec![-1, -3, -100, -1022], true)
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }, "kbf-recip-identities"),
                xa_air_opt_kb_st_check((
                    xa_air_opt_kb_f64_recip_pow2(9214364837600034816).is_none() &&
                    (
                        xa_air_opt_kb_f64_recip_pow2(2251799813685248).is_none() &&
                        (
                            xa_air_opt_kb_f64_recip_pow2(4613937818241073152).is_none() &&
                            (
                                xa_air_opt_kb_f64_recip_pow2(-9223372036854775808).is_none() &&
                                xa_air_opt_kb_f64_recip_pow2(9218868437227405312).is_none()
                            )
                        )
                    )
                ), "kbf-recip-rejects"),
                xa_air_opt_kb_st_check((!head(xa_air_verify_mod(m0)).is_none()), "kbf-fixture-verify"),
                xa_air_opt_kb_st_check((!head(xa_air_verify_mod(m)).is_none()), "kbf-out-verify"),
                xa_air_opt_kb_st_check(if (xa_air_opt_kb_f64_st_ops(m, "kbf_div", "l.fdiv") == 5) {
                    if (xa_air_opt_kb_f64_st_ops(m, "kbf_div", "l.fmul") == 2) {
                        if al_truthy(&(xa_air_opt_kb_f64_st_mul_by_p(m, "kbf_div", 4602678819172646912))) {
                            xa_air_opt_kb_f64_st_mul_by_p(m, "kbf_div", -4607182418800017408)
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }, "kbf-div-pow2"),
                xa_air_opt_kb_st_check((
                    (xa_air_opt_kb_f64_st_ops(m, "kbf_mul", "l.fadd") == 2) &&
                    (xa_air_opt_kb_f64_st_ops(m, "kbf_mul", "l.fmul") == 1)
                ), "kbf-mul2-add"),
                xa_air_opt_kb_st_check((
                    (xa_air_opt_kb_f64_st_bits(m, "kbf_fold", "s") == 4620130267728707584) &&
                    (
                        (xa_air_opt_kb_f64_st_bits(m, "kbf_fold", "o3") == 4599075939470750516) &&
                        (
                            (xa_air_opt_kb_f64_st_bits(m, "kbf_fold", "sq") == 4609434218613702656) &&
                            (xa_air_opt_kb_f64_st_bits(m, "kbf_fold", "e") == 4616977747989548237)
                        )
                    )
                ), "kbf-fold-chain"),
                xa_air_opt_kb_st_check((
                    (xa_air_opt_kb_f64_st_bits(m, "kbf_edge", "sn") == 1125899906842624) &&
                    (
                        (xa_air_opt_kb_f64_st_bits(m, "kbf_edge", "ov") == 9218868437227405312) &&
                        (
                            (xa_air_opt_kb_f64_st_bits(m, "kbf_edge", "zz") == -9223372036854775808) &&
                            (
                                (xa_air_opt_kb_f64_st_bits(m, "kbf_edge", "nn")).is_none() &&
                                (
                                    (xa_air_opt_kb_f64_st_bits(m, "kbf_edge", "ni")).is_none() &&
                                    (
                                        (xa_air_opt_kb_f64_st_bits(m, "kbf_edge", "sr")).is_none() &&
                                        (xa_air_opt_kb_f64_st_bits(m, "kbf_edge", "pn")).is_none()
                                    )
                                )
                            )
                        )
                    )
                ), "kbf-fold-edges"),
                xa_air_opt_kb_st_check(if al_truthy(&(xa_air_opt_kb_st_folded_p(m, "kbf_cmp", "k1"))) {
                    xa_air_opt_kb_st_folded_p(m, "kbf_cmp", "k2")
                } else {
                    None
                }, "kbf-fcmp-fold")
            ],
            None
        )
    }
}

/// xa-air-opt-kb-f64-fn over a function list.
pub fn xa_air_opt_kb_f64_st_fns(fns: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        xa_air_opt_kb_f64_st_fns(tail(fns), cons(xa_air_opt_kb_f64_fn(head(fns)), acc))
    }
}

/// Key of the struct shape proof list of SSA value `v` in the known-struct map.
pub fn xa_air_opt_kb_sp_key(v: Val) -> Val {
    concat(v, " sp")
}

/// Known-struct map (FBIP slot 2) of lowering state `st`, or nil.
pub fn xa_air_opt_kb_sp_km(st: Val) -> Val {
    xa_air_l_nth_or_nil(xa_air_l_st_fbip(st), 2)
}

/// Store `val` under key `k` of the known-struct map of `st`.
pub fn xa_air_opt_kb_sp_put(k: Val, val: Val, st: Val) -> Val {
    xa_air_l_st_set_fbip_at(st, 2, xa_sb_put(k, val, xa_air_opt_kb_sp_km(st)))
}

/// First `n` elements of list `xs` (prepended to `acc` in reverse, then restored).
pub fn xa_air_opt_kb_sp_take(xs: Val, n: i64, acc: Val) -> Val {
    if ((!pairp(xs)) || (n <= 0)) {
        reverse(acc)
    } else {
        xa_air_opt_kb_sp_take(tail(xs), al_wrap((n - 1)), cons(head(xs), acc))
    }
}

/// Record proof `(kind nf tag c f)` for SSA value `v`, keeping its 8 newest proofs.
pub fn xa_air_opt_kb_sp_add(v: Val, kind: Val, nf: Val, tag: Val, c: Val, f: Val, st: Val) -> Val {
    if ((!stringp(v)) || (!numberp(nf)) || (!stringp(tag))) {
        st
    } else {
        let old = xa_sb_get_val(xa_air_opt_kb_sp_key(v), xa_air_opt_kb_sp_km(st));
        xa_air_opt_kb_sp_put(xa_air_opt_kb_sp_key(v), cons(vec![kind, nf, tag, c, f], xa_air_opt_kb_sp_take(old, 7, None)), st)
    }
}

/// True when the string `s` is a member of list `xs`.
pub fn xa_air_opt_kb_sp_mem_p(s: Val, xs: Val) -> Val {
    if (!pairp(xs)) {
        None
    } else if (head(xs) == s) {
        true
    } else {
        xa_air_opt_kb_sp_mem_p(s, tail(xs))
    }
}

/// Block names the `blk-ref` operands of `args` name, directly or one level down (`sw-arm`), prepended to `acc`.
pub fn xa_air_opt_kb_sp_refs(args: Val, acc: Val) -> Val {
    if (!pairp(args)) {
        acc
    } else {
        let a = head(args);
        xa_air_opt_kb_sp_refs(tail(args), (if (!pairp(a)) { acc } else { (if al_eq(head(a), sym("blk-ref")) { (if stringp(nth(1, a)) { cons(nth(1, a), acc) } else { acc }) } else { xa_air_opt_kb_sp_refs1(a, acc) }) }))
    }
}

/// Block names of the `blk-ref` elements of the operand list `xs`, prepended to `acc`.
pub fn xa_air_opt_kb_sp_refs1(xs: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        acc
    } else if (pairp(head(xs)) && al_eq(head(head(xs)), sym("blk-ref")) && stringp(nth(1, head(xs)))) {
        xa_air_opt_kb_sp_refs1(tail(xs), cons(nth(1, head(xs)), acc))
    } else {
        xa_air_opt_kb_sp_refs1(tail(xs), acc)
    }
}

/// Successor names of a finished block `(name params insts term attrs)`: its terminator's and instructions' block refs.
pub fn xa_air_opt_kb_sp_succs(fblk: Val) -> Val {
    let term = nth(3, fblk);
    xa_air_opt_kb_sp_inst_refs(nth(2, fblk), (if (!term.is_none()) { xa_air_opt_kb_sp_refs(xa_air_term_args(term), None) } else { None }))
}

/// Block refs of every instruction operand list in `insts`, prepended to `acc`.
pub fn xa_air_opt_kb_sp_inst_refs(insts: Val, acc: Val) -> Val {
    if (!pairp(insts)) {
        acc
    } else {
        xa_air_opt_kb_sp_inst_refs(tail(insts), xa_air_opt_kb_sp_refs(xa_air_inst_args(head(insts)), acc))
    }
}

/// Add block `name` as a predecessor of every name in `ss` in map `pm`.
pub fn xa_air_opt_kb_sp_add_preds(ss: Val, name: Val, pm: Val) -> Val {
    if (!pairp(ss)) {
        pm
    } else {
        xa_air_opt_kb_sp_add_preds(tail(ss), name, map_put(pm, head(ss), cons(name, pm.get(head(ss)))))
    }
}

/// Fold finished blocks `fbs` into `(pm . hm)`: predecessor map and handler-block set.
pub fn xa_air_opt_kb_sp_cfg_add(fbs: Val, pm: Val, hm: Val) -> Val {
    if (!pairp(fbs)) {
        cons(pm, hm)
    } else {
        let fb = head(fbs);
        xa_air_opt_kb_sp_cfg_add(tail(fbs), xa_air_opt_kb_sp_add_preds(xa_air_opt_kb_sp_succs(fb), head(fb), pm), if al_truthy(&(xa_air_opt_kb_sp_mem_p("handler", nth(4, fb)))) {
            map_put(hm, head(fb), true)
        } else {
            hm
        })
    }
}

/// Blocks of the finished-block list `fbs` in front of the cell `head`, and whether `head` was reached: `(hit . new)`.
pub fn xa_air_opt_kb_sp_new_blks(fbs: Val, head_2: Val, acc: Val) -> Val {
    if al_eq(fbs, head_2) {
        cons(true, acc)
    } else if (!pairp(fbs)) {
        cons(None, acc)
    } else {
        xa_air_opt_kb_sp_new_blks(tail(fbs), head_2, cons(head(fbs), acc))
    }
}

/// CFG summary `(head pm hm)` of the finished blocks of `st`, extended from the cached one: `(cfg . st)`.
pub fn xa_air_opt_kb_sp_cfg(st: Val) -> Val {
    let fbs = xa_air_l_st_fblks(st);
    let c = xa_sb_get_val(" sp-cfg", xa_air_opt_kb_sp_km(st));
    if (pairp(c) && al_eq(head(c), fbs)) {
        cons(c, st)
    } else {
        let nw = xa_air_opt_kb_sp_new_blks(fbs, (if pairp(c) { head(c) } else { None }), None);
        let keep = (if pairp(c) { head(nw) } else { None });
        let r = xa_air_opt_kb_sp_cfg_add(tail(nw), (if al_truthy(&(keep)) { nth(1, c) } else { HashMap::new() }), (if al_truthy(&(keep)) { nth(2, c) } else { HashMap::new() }));
        let nc = vec![fbs, head(r), tail(r)];
        cons(nc, xa_air_opt_kb_sp_put(" sp-cfg", nc, st))
    }
}

/// Push the names `ps` onto worklist `wl`, skipping `skip`.
pub fn xa_air_opt_kb_sp_push(ps: Val, skip: Val, wl: Val) -> Val {
    if (!pairp(ps)) {
        wl
    } else if (head(ps) == skip) {
        xa_air_opt_kb_sp_push(tail(ps), skip, wl)
    } else {
        xa_air_opt_kb_sp_push(tail(ps), skip, cons(head(ps), wl))
    }
}

/// Backward walk from worklist `wl`: true when every path from `entry` into it crosses the edge `c -> f` (any edge
/// into `f` when `c` is nil); fails on `entry`, a handler, a block without predecessors or exhausted fuel.
pub fn xa_air_opt_kb_sp_walk(wl: Val, vis: Val, c: Val, f: Val, pm: Val, hm: Val, fuel: i64) -> Val {
    if (!pairp(wl)) {
        true
    } else if (fuel <= 0) {
        None
    } else {
        let x = head(wl);
        if vis.contains_key(x) {
            xa_air_opt_kb_sp_walk(tail(wl), vis, c, f, pm, hm, fuel)
        } else if hm.contains_key(x) {
            None
        } else if (x == f) {
            xa_air_opt_kb_sp_walk((if c.is_none() { tail(wl) } else { xa_air_opt_kb_sp_push(pm.get(x), c, tail(wl)) }), map_put(vis, x, true), c, f, pm, hm, al_wrap((fuel - 1)))
        } else if (x == "entry") {
            None
        } else if (!pairp(pm.get(x))) {
            None
        } else {
            xa_air_opt_kb_sp_walk(xa_air_opt_kb_sp_push(pm.get(x), None, tail(wl)), map_put(vis, x, true), c, f, pm, hm, al_wrap((fuel - 1)))
        }
    }
}

/// Whether proof scope `c`/`f` covers the open block of `st`: `(bool . st)`.
pub fn xa_air_opt_kb_sp_dom_p(c: Val, f: Val, st: Val) -> Val {
    let b = xa_air_l_st_bname(st);
    if al_eq(c, sym("all")) {
        cons(true, st)
    } else if ((!stringp(b)) ||
        (!stringp(f)) ||
        al_truthy(&(xa_air_opt_kb_sp_mem_p("handler", xa_air_l_st_battrs(st))))) {
        cons(None, st)
    } else if (c.is_none() && (b == f)) {
        cons(true, st)
    } else {
        let cr = xa_air_opt_kb_sp_cfg(st);
        cons(
            xa_air_opt_kb_sp_walk(vec![b], HashMap::new(), c, f, nth(1, head(cr)), nth(2, head(cr)), 256),
            tail(cr)
        )
    }
}

/// First proof in `ps` of kind `kind` (and shape `nf`/`tag` unless `nf` is nil) covering the open block: `(p . st)`.
pub fn xa_air_opt_kb_sp_find_loop(ps: Val, kind: Val, nf: Val, tag: Val, st: Val) -> Val {
    if (!pairp(ps)) {
        cons(None, st)
    } else {
        let p = head(ps);
        if (al_eq(head(p), kind) && (nf.is_none() || ((nth(1, p) == nf) && (nth(2, p) == tag)))) {
            let dr = xa_air_opt_kb_sp_dom_p(nth(3, p), nth(4, p), st);
            if al_truthy(&(head(dr))) {
                cons(p, tail(dr))
            } else {
                xa_air_opt_kb_sp_find_loop(tail(ps), kind, nf, tag, tail(dr))
            }
        } else {
            xa_air_opt_kb_sp_find_loop(tail(ps), kind, nf, tag, st)
        }
    }
}

/// First proof of SSA value `v` of kind `kind` covering the open block, as `(proof-or-nil . st)`.
pub fn xa_air_opt_kb_sp_find(v: Val, kind: Val, nf: Val, tag: Val, st: Val) -> Val {
    if stringp(v) {
        xa_air_opt_kb_sp_find_loop(xa_sb_get_val(xa_air_opt_kb_sp_key(v), xa_air_opt_kb_sp_km(st)), kind, nf, tag, st)
    } else {
        cons(None, st)
    }
}

/// `(nf . tag)` of a nullable exact boxed struct guard descriptor `(opt (struct nf tag))`, else nil.
pub fn xa_air_opt_kb_sp_opt_struct(gk: Val) -> Val {
    if (pairp(gk) && al_eq(head(gk), sym("opt"))) {
        let d = xa_air_l_gk_opt_inner(gk);
        if (pairp(d) && al_eq(head(d), sym("struct")) && numberp(nth(1, d)) && stringp(nth(2, d))) {
            cons(nth(1, d), nth(2, d))
        } else {
            None
        }
    } else {
        None
    }
}

/// `xa-air-l-finish-args` for a planned call: a covering `st` proof proves an -O2 accessor's argument (a temporary
/// `xa-air-l-sacc-key` entry), and an `sp-call` frame records the proofs the returning call yields.
pub fn xa_air_opt_kb_sp_call(ctag: Val, cdata: Val, vnames: Val, env: Val, kstk: Val, st: Val) -> Val {
    let cf = al_eq(ctag, sym("call-fn"));
    let sacc = (if al_truthy(&(cf)) { xa_air_l_nth_or_nil(cdata, 8) } else { None });
    let obj = if (pairp(sacc) && pairp(vnames) && tail(vnames).is_none() && stringp(head(vnames))) {
        head(vnames)
    } else {
        None
    };
    let rgs = (if al_truthy(&(cf)) { xa_air_l_nth_or_nil(cdata, 5) } else { None });
    let og = if (pairp(rgs) && tail(rgs).is_none()) {
        xa_air_opt_kb_sp_opt_struct(head(rgs))
    } else {
        None
    };
    if (obj.is_none() && og.is_none()) {
        xa_air_l_finish_args(ctag, cdata, vnames, env, kstk, st)
    } else {
        let nf = (if obj.is_none() { None } else { nth(1, sacc) });
        let tag = (if obj.is_none() { None } else { nth(2, sacc) });
        let pr = if (obj.is_none() || al_truthy(&(xa_air_l_sacc_proven_p(obj, nf, tag, st)))) {
            cons(None, st)
        } else {
            xa_air_opt_kb_sp_find(obj, sym("st"), nf, tag, st)
        };
        let tmp = (!head(pr).is_none());
        let k = (if obj.is_none() { None } else { xa_air_l_sacc_key(obj) });
        let prev = (if al_truthy(&(tmp)) { xa_sb_get_val(k, xa_air_opt_kb_sp_km(st)) } else { None });
        let st1 = (if al_truthy(&(tmp)) { xa_air_opt_kb_sp_put(k, cons(nf, tag), tail(pr)) } else { tail(pr) });
        xa_air_l_finish_args(
            ctag,
            cdata,
            vnames,
            env,
            cons(vec![sym("sp-call"), obj, nf, tag, tmp, og, prev], kstk),
            st1
        )
    }
}

/// Resume after a call planned by xa-air-opt-kb-sp-call: drop its temporary accessor proof, then record that the
/// accessor's argument is its struct where the call returned and that a `(? S)` guarded result is nil or an `S`.
pub fn xa_air_opt_kb_sp_call_done(vres: Val, fr: Val, rem: Val, st: Val) -> Val {
    let obj = nth(1, fr);
    let og = nth(5, fr);
    let st1 = if al_truthy(&(nth(4, fr))) {
        xa_air_opt_kb_sp_put(xa_air_l_sacc_key(obj), nth(6, fr), st)
    } else {
        st
    };
    let b = xa_air_l_st_bname(st1);
    let ok = (al_eq(head(vres), sym("ok")) && stringp(b));
    let st2 = if (al_truthy(&(ok)) && stringp(obj)) {
        xa_air_opt_kb_sp_add(obj, sym("st"), nth(2, fr), nth(3, fr), None, b, st1)
    } else {
        st1
    };
    let st3 = if (al_truthy(&(ok)) && pairp(og)) {
        xa_air_opt_kb_sp_add(nth(1, vres), sym("ost"), head(og), tail(og), sym("all"), None, st2)
    } else {
        st2
    };
    xa_air_l_cont(vres, rem, st3)
}

/// Before the branch on `(h.null? v)` closes the open block: a covering `ost` proof of `v` becomes an `st` proof on
/// the edge to the non-nil target `nn-b` (none when both targets coincide).
pub fn xa_air_opt_kb_sp_narrow(v: Val, nn_b: Val, nil_b: Val, st: Val) -> Val {
    if ((!stringp(v)) ||
        (nn_b == nil_b) ||
        (!stringp(xa_air_l_st_bname(st))) ||
        (xa_sb_get_val(xa_air_opt_kb_sp_key(v), xa_air_opt_kb_sp_km(st))).is_none()) {
        st
    } else {
        let pr = xa_air_opt_kb_sp_find(v, sym("ost"), None, None, st);
        if head(pr).is_none() {
            tail(pr)
        } else {
            xa_air_opt_kb_sp_add(v, sym("st"), nth(1, head(pr)), nth(2, head(pr)), xa_air_l_st_bname(st), nn_b, tail(pr))
        }
    }
}

/// `(nf . tag)` when `e` is the synthesized boxed struct shape test `(and (__xa_plain_vec_p p) (__xa_b_fx=
/// (__xa_b_vec-len p) K) (__xa_b_eq (__xa_b_vec-ref p 0) (quote TAG)))` of symbol `p` (nf = K - 1), else nil.
pub fn xa_air_opt_kb_sp_shape(e: Val, p: Val) -> Val {
    if (al_truthy(&(xa_air_proper_list_p(e))) && (xa_list_len(e) == 4) && al_eq(head(e), sym("and"))) {
        let a = nth(1, e);
        let b = nth(2, e);
        let c = nth(3, e);
        if ((a == vec![sym("__xa_plain_vec_p"), p]) &&
            al_truthy(&(xa_air_proper_list_p(b))) &&
            (xa_list_len(b) == 3) &&
            al_eq(head(b), sym("__xa_b_fx=")) &&
            (nth(1, b) == vec![sym("__xa_b_vec-len"), p]) &&
            numberp(nth(2, b)) &&
            (!(f64p(nth(2, b)))) &&
            (nth(2, b) >= 1) &&
            al_truthy(&(xa_air_proper_list_p(c))) &&
            (xa_list_len(c) == 3) &&
            al_eq(head(c), sym("__xa_b_eq")) &&
            (nth(1, c) == vec![sym("__xa_b_vec-ref"), p, 0]) &&
            al_truthy(&(xa_air_proper_list_p(nth(2, c)))) &&
            (xa_list_len(nth(2, c)) == 2) &&
            al_eq(head(nth(2, c)), sym("quote")) &&
            symbolp(nth(1, nth(2, c))) &&
            (!((nth(1, nth(2, c))).is_none()))) {
            cons(al_wrap((nth(2, b) - 1)), symbol_to_string(nth(1, nth(2, c))))
        } else {
            None
        }
    } else {
        None
    }
}

/// Record the shape proof an `if` test `tst` gives its then block `thn-b`: `(or (__xa_b_null p) SHAPE)` proves the
/// value of symbol `p` nil or the struct (`ost`), `SHAPE` alone proves the struct (`st`).
pub fn xa_air_opt_kb_sp_guard(tst: Val, env: Val, thn_b: Val, st: Val) -> Val {
    let orp = if al_truthy(&(xa_air_proper_list_p(tst))) {
        if (xa_list_len(tst) == 3) {
            if al_eq(head(tst), sym("or")) {
                if al_truthy(&(xa_air_proper_list_p(nth(1, tst)))) {
                    ((xa_list_len(nth(1, tst)) == 2) && al_eq(head(nth(1, tst)), sym("__xa_b_null")))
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
    let p = (if al_truthy(&(orp)) { nth(1, nth(1, tst)) } else { (if (al_truthy(&(xa_air_proper_list_p(tst))) && (xa_list_len(tst) == 4) && pairp(nth(1, tst))) { nth(1, nth(1, tst)) } else { None }) });
    let s = if (symbolp(p) && (!p.is_none()) && (!(al_eq(p, true)))) {
        xa_air_opt_kb_sp_shape((if al_truthy(&(orp)) { nth(2, tst) } else { tst }), p)
    } else {
        None
    };
    let v = (if s.is_none() { None } else { xa_sb_get_val(symbol_to_string(p), env) });
    if stringp(v) {
        xa_air_opt_kb_sp_add(v, (if al_truthy(&(orp)) { sym("ost") } else { sym("st") }), head(s), tail(s), None, thn_b, st)
    } else {
        st
    }
}

/// True when `op` is a 100% pure, non-memory, non-trapping AIR-L op safe to sink down the dominator tree.
// local
fn xa_air_cs_pure_op_p(op: Val) -> Val {
    let n = op.len();
    if (n < 4) {
        None
    } else {
        let c0 = al_at(op, 0);
        let c2 = al_at(op, 2);
        if (c0 == 104) {
            (op == "h.const")
        } else if (!((c0 == 108) && (al_at(op, 1) == 46))) {
            None
        } else if (c2 == 97) {
            ((op == "l.add") || (op == "l.and"))
        } else if (c2 == 101) {
            (op == "l.eq")
        } else if (c2 == 102) {
            (op == "l.fix.word")
        } else if (c2 == 103) {
            ((op == "l.gt") || (op == "l.ge"))
        } else if (c2 == 108) {
            ((op == "l.lt") || (op == "l.le"))
        } else if (c2 == 110) {
            ((op == "l.ne") || ((op == "l.neg") || (op == "l.not")))
        } else if (c2 == 111) {
            (op == "l.or")
        } else if (c2 == 115) {
            (
                (op == "l.shl") ||
                ((op == "l.sar") || ((op == "l.shr") || ((op == "l.sub") || (op == "l.sext"))))
            )
        } else if (c2 == 116) {
            (op == "l.trunc")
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

/// Count `'var` operands in `ops`.
// local
fn xa_air_cs_var_cnt(ops: Val, acc: i64) -> Val {
    if ops.is_none() {
        acc
    } else if al_eq(xa_air_v_op_tag(head(ops)), sym("var")) {
        xa_air_cs_var_cnt(tail(ops), al_wrap((acc + 1)))
    } else {
        xa_air_cs_var_cnt(tail(ops), acc)
    }
}

/// Update `ub-m` (`var -> (map blk-id -> count)`) adding `delta` (`+1` or `-1`) at block `b` for each `'var` in `ops`.
// local
fn xa_air_cs_add_ops(ops: Val, b: i64, delta: i64, ub_m: Val) -> Val {
    if ops.is_none() {
        ub_m
    } else {
        let op = head(ops);
        let tg = xa_air_v_op_tag(op);
        if al_eq(tg, sym("var")) {
            let vn = xa_air_v_op_arg1(op);
            let bm0 = ub_m.get(vn);
            let bm = (if bm0.is_none() { HashMap::new() } else { bm0 });
            let c0 = {
                let v = bm.get(b);
                if v.is_none() {
                    0
                } else {
                    v
                }
            };
            let c1 = al_wrap((c0 + delta));
            let bm1 = (if (c1 <= 0) { map_del(bm, b) } else { map_put(bm, b, c1) });
            xa_air_cs_add_ops(tail(ops), b, delta, map_put(ub_m, vn, bm1))
        } else if al_eq(tg, sym("blk-ref")) {
            xa_air_cs_add_ops(xa_append_fast(nth(2, op), tail(ops)), b, delta, ub_m)
        } else if al_eq(tg, sym("sw-arm")) {
            xa_air_cs_add_ops(cons(nth(2, op), tail(ops)), b, delta, ub_m)
        } else {
            xa_air_cs_add_ops(tail(ops), b, delta, ub_m)
        }
    }
}

/// Build initial `ub-m` across all blocks in `rpo`.
// local
fn xa_air_cs_build_ub(rpo: Val, blocks: Vec<Val>, ub_m: Val) -> Val {
    if rpo.is_none() {
        ub_m
    } else {
        let b = head(rpo);
        let blk = al_vec_ref(blocks, b);
        let iv = xa_air_blk_insts(blk);
        let m1 = xa_air_cs_build_ub_is(iv, 0, iv.len(), b, ub_m);
        let tm = xa_air_blk_term(blk);
        let m2 = (if tm.is_none() { m1 } else { xa_air_cs_add_ops(xa_air_term_args(tm), b, 1, m1) });
        xa_air_cs_build_ub(tail(rpo), blocks, m2)
    }
}

/// Records per-block operand use counts from instruction vector `iv` into `ub-m`.
// local
fn xa_air_cs_build_ub_is(iv: Vec<Val>, i: i64, n: i64, b: i64, ub_m: Val) -> Val {
    if (i >= n) {
        ub_m
    } else {
        xa_air_cs_build_ub_is(iv, al_wrap((i + 1)), n, b, xa_air_cs_add_ops(xa_air_inst_args(al_vec_ref(iv, i)), b, 1, ub_m))
    }
}

/// Collect natural-loop back-edge sources grouped by header block ID `h -> (list u ...)`.
// local
fn xa_air_cs_back_edges(rpo: Val, blocks: Vec<Val>, blkidx: Val, idom: Val, acc: Val) -> Val {
    if rpo.is_none() {
        acc
    } else {
        let u = head(rpo);
        let tm = xa_air_blk_term(al_vec_ref(blocks, u));
        let acc1 = (if tm.is_none() { acc } else { xa_air_cs_be_ops(xa_air_term_args(tm), u, blkidx, idom, acc) });
        xa_air_cs_back_edges(tail(rpo), blocks, blkidx, idom, acc1)
    }
}

/// Collects retreating back-edges `b -> h` from terminator operands `ops` using dominator relation `idom`.
// local
fn xa_air_cs_be_ops(ops: Val, u: i64, blkidx: Val, idom: Val, acc: Val) -> Val {
    if ops.is_none() {
        acc
    } else {
        let op = head(ops);
        let tg = xa_air_v_op_tag(op);
        if al_eq(tg, sym("blk-ref")) {
            let h = blkidx.get(xa_air_v_op_arg1(op).to_string());
            xa_air_cs_be_ops(tail(ops), u, blkidx, idom, if ((!h.is_none()) && al_truthy(&(xa_air_v_dom_p(h, u, idom)))) {
                map_put(acc, h, cons(u, acc.get(h)))
            } else {
                acc
            })
        } else if al_eq(tg, sym("sw-arm")) {
            xa_air_cs_be_ops(cons(nth(2, op), tail(ops)), u, blkidx, idom, acc)
        } else {
            xa_air_cs_be_ops(tail(ops), u, blkidx, idom, acc)
        }
    }
}

/// Compute exact natural-loop nesting depth per block ID from header -> back-edge-srcs map `be-m`.
// local
fn xa_air_cs_loop_depths(hdrs: Val, be_m: Val, preds_m: Val, dm: Val) -> Val {
    if hdrs.is_none() {
        dm
    } else {
        let h = head(hdrs);
        let body = xa_air_cs_loop_bfs(be_m.get(h), h, preds_m, map_put(HashMap::new(), h, true));
        xa_air_cs_loop_depths(tail(hdrs), be_m, preds_m, xa_air_cs_inc_depth(map_keys(body), dm))
    }
}

/// Computes the natural-loop block set of header `h` by reverse BFS from its back-edge sources.
// local
fn xa_air_cs_loop_bfs(wl: Val, h: i64, preds_m: Val, seen: Val) -> Val {
    if wl.is_none() {
        seen
    } else {
        let x = head(wl);
        if seen.contains_key(x) {
            xa_air_cs_loop_bfs(tail(wl), h, preds_m, seen)
        } else {
            xa_air_cs_loop_bfs(xa_append_fast(preds_m.get(x), tail(wl)), h, preds_m, map_put(seen, x, true))
        }
    }
}

/// Increments loop nesting depth in `dm` for every block in one natural loop body.
// local
fn xa_air_cs_inc_depth(ks: Val, dm: Val) -> Val {
    if ks.is_none() {
        dm
    } else {
        let k = head(ks);
        xa_air_cs_inc_depth(tail(ks), map_put(dm, k, al_wrap(({
            let v = dm.get(k);
            if v.is_none() {
                0
            } else {
                v
            }
        } + 1))))
    }
}

/// Dominator-tree LCA of block IDs `a` and `b` using `idom` and `rpo-pos`.
// local
fn xa_air_cs_lca2(a: i64, b: i64, idom: Val, rpo_pos: Val) -> Val {
    if (a == b) {
        a
    } else if (rpo_pos.get(a) > rpo_pos.get(b)) {
        xa_air_cs_lca2(idom.get(a), b, idom, rpo_pos)
    } else {
        xa_air_cs_lca2(a, idom.get(b), idom, rpo_pos)
    }
}

/// Computes the dominator-tree LCA of a non-empty list of user block ids.
// local
fn xa_air_cs_lca_list(bs: Val, cur: Val, idom: Val, rpo_pos: Val) -> Val {
    if bs.is_none() {
        cur
    } else {
        xa_air_cs_lca_list(tail(bs), xa_air_cs_lca2(cur, head(bs), idom, rpo_pos), idom, rpo_pos)
    }
}

/// Sink pure instructions in reverse-RPO + reverse-inst order down to their dominator-tree LCA target `T`.
/// True when `iv` contains a `call.rt` to `rt_fbip_*_vec_set` (never sink into PTW vector-set fallback blocks before PTW runs!).
// local
fn xa_air_cs_has_fbip_p(iv: Vec<Val>, i: i64, n: i64) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(iv, i);
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
        let as_ = xa_air_inst_args(ins);
        if ((op == "call.rt") &&
            pairp(as_) &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) &&
            al_truthy(&({
                let rn = xa_air_v_op_arg1(head(as_)).to_string();
                (
                    (rn == "rt_fbip_i32_vec_set") ||
                    (
                        (rn == "rt_fbip_i64_vec_set") ||
                        (
                            (rn == "rt_fbip_u8_vec_set") ||
                            ((rn == "rt_fbip_f64_vec_set") || ((rn == "rt_fbip_f32_vec_set") || (rn == "rt_fbip_vec_set")))
                        )
                    )
                )
            }))) {
            true
        } else {
            xa_air_cs_has_fbip_p(iv, al_wrap((i + 1)), n)
        }
    }
}

/// True when `attrs` contains only ordinary fixnum/tag0 annotations (excludes CT/secret or special attributes).
// local
fn xa_air_cs_attrs_ok_p(attrs: Val) -> Val {
    if attrs.is_none() {
        true
    } else if (pairp(head(attrs)) &&
        al_truthy(&({
            let k = head(head(attrs)).to_string();
            ((k == "k0") || ((k == "k1") || (k == "tag0")))
        }))) {
        xa_air_cs_attrs_ok_p(tail(attrs))
    } else {
        None
    }
}

/// True when any block in `blocks[b..nb)` contains `h.arena.exit` (prevents sinking any load across an arena exit).
// local
fn xa_air_cs_has_aexit_p(blocks: Vec<Val>, b: i64, nb: i64) -> Val {
    if (b >= nb) {
        None
    } else {
        let iv = xa_air_blk_insts(al_vec_ref(blocks, b));
        if al_truthy(&(xa_air_cs_blk_aexit_p(iv, 0, iv.len()))) {
            true
        } else {
            xa_air_cs_has_aexit_p(blocks, al_wrap((b + 1)), nb)
        }
    }
}

/// Scans one block's instructions for `h.arena.exit`.
// local
fn xa_air_cs_blk_aexit_p(iv: Vec<Val>, i: i64, n: i64) -> Val {
    if (i >= n) {
        None
    } else if (xa_air_opt_licm_opstr(xa_air_inst_op(al_vec_ref(iv, i))) == "h.arena.exit") {
        true
    } else {
        xa_air_cs_blk_aexit_p(iv, al_wrap((i + 1)), n)
    }
}

/// Walks blocks in reverse RPO, sinking eligible pure instructions toward their user-block LCA.
// local
fn xa_air_cs_rrpo(rrpo: Val, blocks: Vec<Val>, valtbl: Val, nomv: Val, has_aexit: Val, idom: Val, rpo_pos: Val, dm: Val, frefs: Val, ub_m: Val, sunk_m: Val, keep_m: Val, chg: Val) -> Val {
    if rrpo.is_none() {
        vec![sunk_m, keep_m, chg]
    } else {
        let b = head(rrpo);
        let blk = al_vec_ref(blocks, b);
        let iv = xa_air_blk_insts(blk);
        let db = {
            let v = dm.get(b);
            if v.is_none() {
                0
            } else {
                v
            }
        };
        let r = xa_air_cs_scan_blk(iv, al_wrap((iv.len() - 1)), b, db, blocks, valtbl, nomv, has_aexit, idom, rpo_pos, dm, frefs, ub_m, sunk_m, None, None);
        xa_air_cs_rrpo(tail(rrpo), blocks, valtbl, nomv, has_aexit, idom, rpo_pos, dm, frefs, nth(0, r), nth(1, r), (if al_truthy(&(nth(3, r))) { map_put(keep_m, b, nth(2, r)) } else { keep_m }), (if al_truthy(&(chg)) { chg } else { nth(3, r) }))
    }
}

/// Scans block `b` backward and sinks pure single-result instructions into dominated colder/lower-depth blocks.
// local
fn xa_air_cs_scan_blk(iv: Vec<Val>, i: i64, b: i64, db: i64, blocks: Vec<Val>, valtbl: Val, nomv: Val, has_aexit: Val, idom: Val, rpo_pos: Val, dm: Val, frefs: Val, ub_m: Val, sunk_m: Val, kept: Val, bchg: Val) -> Val {
    if (i < 0) {
        vec![ub_m, sunk_m, kept, bchg]
    } else {
        let ins = al_vec_ref(iv, i);
        let dsts = xa_air_inst_dsts(ins);
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
        let as_ = xa_air_inst_args(ins);
        let imm_str_len = if (!al_truthy(&(has_aexit))) {
            if (op == "l.load") {
                if (xa_list_len(as_) == 3) {
                    if (nth(2, as_) == vec![sym("imm-i"), 6]) {
                        xa_air_opt_licm_vec_len_args_p(as_, valtbl)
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
        let one = if pairp(dsts) {
            if tail(dsts).is_none() {
                if xa_air_inst_facts(ins).is_none() {
                    if al_truthy(&(xa_air_cs_attrs_ok_p(xa_air_inst_attrs(ins)))) {
                        al_or(xa_air_cs_pure_op_p(op), || imm_str_len)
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
        let d0 = (if al_truthy(&(one)) { xa_air_v_dst_name(head(dsts)) } else { None });
        let dty = (if al_truthy(&(one)) { xa_air_v_dst_type(head(dsts)).to_string() } else { "" });
        let bm = (if (al_truthy(&(one)) && (!frefs.contains_key(d0))) { ub_m.get(d0) } else { None });
        let uks = (if ((!bm.is_none()) && (bm.len() > 0)) { map_keys(bm) } else { None });
        let tgt = (if pairp(uks) { xa_air_cs_lca_list(tail(uks), head(uks), idom, rpo_pos) } else { None });
        let dt = if tgt.is_none() {
            9999
        } else {
            {
                let v = dm.get(tgt);
                if v.is_none() {
                    0
                } else {
                    v
                }
            }
        };
        let tblk = (if tgt.is_none() { None } else { al_vec_ref(blocks, tgt) });
        let tattrs = (if tblk.is_none() { None } else { xa_air_blk_attrs(tblk) });
        let ok = if (!tgt.is_none()) {
            if (!(tgt == b)) {
                if (dt <= db) {
                    if al_truthy(&(xa_air_v_dom_p(b, tgt, idom))) {
                        if al_truthy(&((if al_truthy(&(nomv)) { nomv } else { ((dt < db) || (!(dty == "val"))) }))) {
                            if (!(al_truthy(&(xa_air_v_has_attr_p(tattrs, "handler"))))) {
                                if (!(al_truthy(&(xa_air_r1_blk_pinned_uses_p(blocks, tgt, d0))))) {
                                    if (!(al_truthy(&(xa_air_cs_has_fbip_p(xa_air_blk_insts(tblk), 0, xa_air_blk_insts(tblk).len()))))) {
                                        if (dt < db) {
                                            true
                                        } else {
                                            al_or(xa_air_v_has_attr_p(tattrs, "cold"), || xa_air_v_has_attr_p(tattrs, "pwf-cold"))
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
            let ub1 = xa_air_cs_add_ops(as_, tgt, 1, xa_air_cs_add_ops(as_, b, -1, ub_m));
            let sm1 = map_put(sunk_m, tgt, cons(ins, sunk_m.get(tgt)));
            xa_air_cs_scan_blk(iv, al_wrap((i - 1)), b, db, blocks, valtbl, nomv, has_aexit, idom, rpo_pos, dm, frefs, ub1, sm1, kept, true)
        } else {
            xa_air_cs_scan_blk(iv, al_wrap((i - 1)), b, db, blocks, valtbl, nomv, has_aexit, idom, rpo_pos, dm, frefs, ub_m, sunk_m, cons(ins, kept), bchg)
        }
    }
}

/// Rebuilds the block vector by removing sunk instructions from source blocks and inserting them after target pinned prefixes.
// local
fn xa_air_cs_rebuild_blks(blocks: Vec<Val>, b: i64, nb: i64, sunk_m: Val, keep_m: Val, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let blk = al_vec_ref(blocks, b);
        let sk = sunk_m.get(b);
        let has_k = keep_m.contains_key(b);
        xa_air_cs_rebuild_blks(blocks, al_wrap((b + 1)), nb, sunk_m, keep_m, cons(
            if (sk.is_none() && (!al_truthy(&(has_k)))) {
                blk
            } else {
                {
                    let body = if al_truthy(&(has_k)) {
                        keep_m.get(b)
                    } else {
                        reverse(xa_air_opt_gvn_prefix(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len(), None))
                    };
                    let nins = xa_air_list_to_vec((if sk.is_none() { body } else { xa_air_r1_prepend_list(sk, body) }));
                    xa_air_mk_blk(
                        b,
                        xa_air_blk_name(blk),
                        xa_air_blk_params(blk),
                        nins,
                        xa_air_blk_term(blk),
                        xa_air_blk_attrs(blk)
                    )
                }
            },
            acc
        ))
    }
}

/// `-O2` general pure cold/exit code sinking pass: sinks pure non-memory ops to dominator-tree LCA (`depth[T] <= depth[B]`).
pub fn xa_air_opt_l_cold_sink_fn(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = (if vecp(blocks) { blocks.len() } else { 0 });
    if ((nb <= 2) ||
        (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) ||
        al_truthy(&(xa_air_opt_has_handler_p(blocks, 0, nb))) ||
        al_truthy(&(xa_air_cs_has_aexit_p(blocks, 0, nb)))) {
        fn_
    } else {
        let blkidx = xa_air_fn_blkidx(fn_);
        let pri = xa_air_opt_blks_pri(blocks, blkidx);
        let preds_m = nth(0, pri);
        let rpo = nth(1, pri);
        let idom = nth(2, pri);
        if ((!(xa_list_len(rpo) == nb)) || al_truthy(&(xa_air_opt_rpo_has_hcase_p(rpo, blocks)))) {
            fn_
        } else {
            let rpo_pos = xa_air_opt_build_rpo_num(rpo, 0, HashMap::new());
            let be_m = xa_air_cs_back_edges(rpo, blocks, blkidx, idom, HashMap::new());
            let dm = xa_air_cs_loop_depths(map_keys(be_m), be_m, preds_m, HashMap::new());
            let frefs = xa_air_uiv_fact_refs(
                fn_,
                blocks,
                0,
                nb,
                xa_air_dbp_mark_pfacts(xa_air_fn_params(fn_), HashMap::new())
            );
            let ub_m = xa_air_cs_build_ub(rpo, blocks, HashMap::new());
            let nomv = xa_air_v_has_attr_p(xa_air_fn_attrs(fn_), "sv-nomv");
            let has_aexit = xa_air_cs_has_aexit_p(blocks, 0, nb);
            let r = xa_air_cs_rrpo(reverse(rpo), blocks, xa_air_fn_valtbl(fn_), nomv, has_aexit, idom, rpo_pos, dm, frefs, ub_m, HashMap::new(), HashMap::new(), None);
            if (!(al_truthy(&(nth(2, r))))) {
                fn_
            } else {
                xa_air_opt_rebuild_fn_bi(
                    fn_,
                    xa_air_cs_rebuild_blks(blocks, 0, nb, nth(0, r), nth(1, r), None),
                    blkidx
                )
            }
        }
    }
}

