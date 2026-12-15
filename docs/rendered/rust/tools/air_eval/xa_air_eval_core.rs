// [Alien pure view (rust) | 188 fns, 0 structs | 2 effectful]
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

/// Homogeneous list of strings (formatted tokens, function order, CLI args).
pub type XaaeStrList = Vec<String>;

/// Homogeneous list of fixnum integers (0..255 byte lists, kind metadata, unpacked float parts).
pub type XaaeIntList = Vec<i64>;

/// Set of exited/dead arena generation ids (`gen -> bool`).
pub type XaaeGenSet = HashMap<i64, bool>;

/// Map from virtual addresses to fixnum metadata (arena generation ids or allocation byte sizes).
pub type XaaeIntMap = HashMap<i64, i64>;

/// Sparse word-addressed virtual memory and Thread Context slot map (`addr/offset -> word/val`).
pub type XaaeMemMap = HashMap<i64, Val>;

/// String-keyed metadata table (blocks, functions, data labels, SSA valtypes, CLI config).
pub type XaaeStrMap = HashMap<String, Val>;

/// Heterogeneous host map used for user-level AIR map values.
pub type XaaeAnyMap = HashMap<Val, Val>;

/// Runtime SSA environment: dense `vec` when `nregs <= 48` (slot 0 = MV map, slot 1 = slot-map, slots `2..n-1` = values),
/// or string-keyed `(map any any)` when `nregs > 48` (O(1) init and updates with zero dead-block precompilation).
pub type XaaeEnvMap = Val;

/// Stack of active arena frames pairing `(gen-id . owner-frame-id)`.
pub type XaaeArenaStack = Vec<(i64, i64)>;

/// Explicit tail-recursive formatter stack of `(0 . literal-str)` and `(1 . runtime-val)` entries.
pub type XaaeFmtStk = Vec<(i64, Val)>;

/// Parser result pair `(t . value)` on success or `(nil . error-msg)` on failure.
pub type XaaeParseRes = (bool, Val);

/// Homogeneous list of key-value or element pairs.
pub type XaaePairList<A, B> = Vec<(A, B)>;

/// Unary predicate function type.
pub type XaaePred<A> = Box<dyn Fn(A) -> bool>;

/// Homogeneous list of arbitrary runtime or AST values.
pub type XaaeAnyList = Vec<Val>;

/// Homogeneous flat vector of arbitrary runtime or AST values.
pub type XaaeAnyVec = Vec<Val>;

/// Self-test case outcome #(name passed-p got-str expected-str).
pub type XaaeStResult = (String, bool, String, String);

/// List of recorded self-test case outcomes.
pub type XaaeStList = Vec<XaaeStResult>;

/// Recursively expands `xaire-ok*` bindings into nested `(bind (ok v ...) ...)` short-circuit guards.
// local
fn xaire_expand_ok_star_(bnds: Val, body: Val, ogs: Val, idx: Val) -> Val {
    if bnds.is_none() {
        if tail(body).is_none() {
            head(body)
        } else {
            cons(sym("progn"), body)
        }
    } else {
        let b = head(bnds);
        let lhs = head(b);
        let expr = head(tail(b));
        let ok_sym = string_to_symbol(concat(ogs.to_string(), "_", idx.to_string()));
        let rest = xaire_expand_ok_star_(tail(bnds), body, ogs, (idx + 1));
        if pairp(lhs) {
            vec![sym("bind"), cons(ok_sym, lhs), expr, vec![sym("if"), vec![sym("null"), ok_sym], vec![sym("values"), None, head(lhs)], rest]]
        } else {
            vec![sym("bind"), vec![ok_sym, lhs], expr, vec![sym("if"), vec![sym("null"), ok_sym], vec![sym("values"), None, lhs], rest]]
        }
    }
}

/// Threads `(values ok val)` computations sequentially, short-circuiting on `(null ok)` with `(values nil val)`.
// macro
pub fn xaire_ok_star_(bindings: Val, body: Val) -> Val {
    xaire_expand_ok_star_(bindings, body, sym("ok#"), 0)
}

/// Expands to the standard interpreter trap multi-value `(values nil (list 'trap kind msg))`.
// macro
pub fn xaire_trap(kind: Val, msg: Val) -> Val {
    vec![sym("values"), None, vec![sym("list"), vec![sym("quote"), sym("trap")], kind, msg]]
}

/// Guards an exact argument count for runtime routine `rname`, trapping with canonical arity wording on mismatch.
// macro
pub fn xaire_req_arity(n: Val, rname: Val, vals: Val, body: Val) -> Val {
    let suffix = (if (n == 1) { " expects 1 arg" } else { concat(" expects ", concat(n.to_string(), " args")) });
    let msg = (if stringp(rname) { concat(rname, suffix) } else { vec![sym("cat"), rname, suffix] });
    let then_expr = (if tail(body).is_none() { head(body) } else { cons(sym("progn"), body) });
    vec![sym("if"), vec![sym("="), vec![sym("xaire-list-len"), vals], n], then_expr, vec![sym("values"), None, vec![sym("list"), vec![sym("quote"), sym("trap")], "arity", msg]]]
}

/// Guards a minimum argument count for instruction `op`, trapping with canonical arity wording on shortage.
// macro
pub fn xaire_req_min_arity(n: Val, op: Val, args: Val, body: Val) -> Val {
    let suffix = (if (n == 1) { " expects 1 arg" } else { concat(" expects ", concat(n.to_string(), " args")) });
    let msg = (if stringp(op) { concat(op, suffix) } else { vec![sym("cat"), op, suffix] });
    let then_expr = (if tail(body).is_none() { head(body) } else { cons(sym("progn"), body) });
    vec![sym("if"), vec![sym("<"), vec![sym("xaire-list-len"), args], n], vec![sym("values"), None, vec![sym("list"), vec![sym("quote"), sym("trap")], "arity", msg]], then_expr]
}

/// Half-modulus (2^60) used for two's-complement sign folding of 61-bit fixnums.
pub fn xaire_fx_half() -> Val {
    1152921504606846976
}

/// Full 61-bit wraparound modulus (2^61) for h.fx.* wrapping arithmetic.
pub fn xaire_fx_mod() -> Val {
    2305843009213693952
}

/// Signed 64-bit minimum (-2^63), also used as the IEEE-754 f64->i64 overflow/NaN sentinel.
pub fn xaire_i64_min() -> Val {
    -9223372036854775808
}

/// Signed 64-bit maximum (2^63 - 1) for AIR-L i64 bounds and overflow checks.
pub fn xaire_i64_max() -> Val {
    9223372036854775807
}

/// Unsigned 64-bit sign-bit threshold (2^63) for two's-complement wrapping and f64 sign bits.
pub fn xaire_i64_half() -> Val {
    9223372036854775808i128
}

/// Full 64-bit modulus (2^64) for AIR-L unsigned wrapping and high-half multiply scaling.
pub fn xaire_u64_mod() -> Val {
    18446744073709551616i128
}

/// Full 32-bit modulus (2^32) for splitting 64-bit bitwise ops into fixnum-safe halves.
pub fn xaire_u32_mod() -> Val {
    4294967296
}

/// Checks whether a runtime value is a non-float integer within the signed 61-bit fixnum range.
pub fn xaire_fixnum_p(v: Val) -> bool {
    (numberp(v) && ((v >= -1152921504606846976) && (v <= 1152921504606846975)))
}

/// Wraps an arbitrary integer into signed 61-bit two's-complement range for h.fx.* ops.
pub fn xaire_fx_wrap(n: Val) -> Val {
    let r = al_mod(n, xaire_fx_mod());
    if (r >= xaire_fx_half()) {
        (r - xaire_fx_mod())
    } else {
        r
    }
}

/// Host fixnums fit in signed i64. Keep the original modulo path for boxed integers.
pub fn xaire_i64_wrap(n: Val) -> Val {
    if al_truthy(&(xaire_fixnum_p(n))) {
        n
    } else {
        let r = al_mod(n, xaire_u64_mod());
        if (r >= xaire_i64_half()) {
            (r - xaire_u64_mod())
        } else {
            r
        }
    }
}

/// Tail-recursive accumulator for computing 2^k in chunked 16/4/1-bit steps.
pub fn xaire_pow2_loop(k: Val, acc: Val) -> Val {
    if (k <= 0) {
        acc
    } else if (k >= 16) {
        xaire_pow2_loop((k - 16), (acc * 65536))
    } else if (k >= 4) {
        xaire_pow2_loop((k - 4), (acc * 16))
    } else {
        xaire_pow2_loop((k - 1), (acc * 2))
    }
}

/// Computes exact integer 2^k (clamping non-positive exponents to 1) for bit-width masks and shifts.
pub fn xaire_pow2(k: Val) -> Val {
    if (k <= 0) {
        1
    } else {
        xaire_pow2_loop(k, 1)
    }
}

/// Maps an AIR scalar type name to its bit width (1..64) for integer wrapping and sign/zero extension.
pub fn xaire_type_bits(ty: Val) -> i64 {
    if (ty == "i8") {
        8
    } else if (ty == "i16") {
        16
    } else if (ty == "i32") {
        32
    } else if (ty == "i64") {
        64
    } else if (ty == "f32") {
        32
    } else if (ty == "f64") {
        64
    } else if (ty == "ptr") {
        64
    } else if (ty == "val") {
        64
    } else if (ty == "b1") {
        1
    } else {
        64
    }
}

/// Computes byte size of an AIR scalar or SIMD vector type for memory alignment and stride calculations.
pub fn xaire_type_bytes(ty: Val) -> i64 {
    if stringp(ty) {
        if (ty == "i8") {
            1
        } else if (ty == "i16") {
            2
        } else if (ty == "i32") {
            4
        } else if (ty == "f32") {
            4
        } else if (ty == "b1") {
            1
        } else if ((ty == "i64") || (ty == "f64") || (ty == "ptr") || (ty == "val")) {
            8
        } else {
            8
        }
    } else if (pairp(ty) && (head(ty) == sym("vec"))) {
        (xaire_type_bytes(nth(1, ty)) * nth(2, ty))
    } else {
        8
    }
}

/// Wraps an integer into signed two's-complement range for an arbitrary AIR integer bit width.
pub fn xaire_int_wrap(n: Val, w: Val) -> Val {
    if (w == 64) {
        xaire_i64_wrap(n)
    } else {
        let m = xaire_pow2(w);
        let h = xaire_pow2((w - 1));
        let r = al_mod(n, m);
        if (r >= h) {
            (r - m)
        } else {
            r
        }
    }
}

/// Masks an integer into unsigned [0, 2^w) range for bitwise, shift, and unsigned AIR-L operations.
pub fn xaire_uwrap(n: Val, w: Val) -> Val {
    if (w == 64) {
        al_mod(n, xaire_u64_mod())
    } else {
        al_mod(n, xaire_pow2(w))
    }
}

/// Splits 64-bit values into 32-bit halves so bitwise AND/OR/XOR stay within 61-bit host fixnums.
pub fn xaire_u64_binop(a: Val, b: Val, kind: Val) -> Val {
    let ua = xaire_uwrap(a, 64);
    let ub = xaire_uwrap(b, 64);
    let m = xaire_u32_mod();
    let alo = al_mod(ua, m);
    let ahi = al_div(ua, m);
    let blo = al_mod(ub, m);
    let bhi = al_div(ub, m);
    let rlo = {
        match kind {
            0 => {
                (alo & blo)
            }
            1 => {
                (alo | blo)
            }
            _ => {
                (alo ^ blo)
            }
        }
    };
    let rhi = {
        match kind {
            0 => {
                (ahi & bhi)
            }
            1 => {
                (ahi | bhi)
            }
            _ => {
                (ahi ^ bhi)
            }
        }
    };
    ((rhi * m) + rlo)
}

/// Exact 64-bit unsigned bitwise AND implemented via 32-bit fixnum half-words.
pub fn xaire_u64_and(a: Val, b: Val) -> Val {
    xaire_u64_binop(a, b, 0)
}

/// Exact 64-bit unsigned bitwise OR implemented via 32-bit fixnum half-words.
pub fn xaire_u64_or(a: Val, b: Val) -> Val {
    xaire_u64_binop(a, b, 1)
}

/// Exact 64-bit unsigned bitwise XOR implemented via 32-bit fixnum half-words.
pub fn xaire_u64_xor(a: Val, b: Val) -> Val {
    xaire_u64_binop(a, b, 2)
}

/// Computes width-masked bitwise complement by subtracting from 2^w - 1.
pub fn xaire_u64_not(a: Val, w: Val) -> Val {
    let u = xaire_uwrap(a, w);
    let m = (if (w == 64) { xaire_u64_mod() } else { xaire_pow2(w) });
    ((m - 1) - u)
}

/// Tail-recursive bit-counting loop over an unsigned integer for l.popcnt.
pub fn xaire_popcnt_loop(u: Val, acc: Val) -> Val {
    if (u <= 0) {
        acc
    } else {
        xaire_popcnt_loop(al_div(u, 2), (acc + al_mod(u, 2)))
    }
}

/// Counts set bits in a width-masked integer for the AIR-L l.popcnt instruction.
pub fn xaire_popcnt(a: Val, w: Val) -> Val {
    xaire_popcnt_loop(xaire_uwrap(a, w), 0)
}

/// Tail-recursive bit-length counter used by l.clz and dyadic float normalization.
pub fn xaire_bitlen_loop(u: Val, acc: Val) -> Val {
    if (u <= 0) {
        acc
    } else {
        xaire_bitlen_loop(al_div(u, 2), (acc + 1))
    }
}

/// Counts leading zeros in a 64-bit unsigned value, returning 64 for zero per AIR-L l.clz.
pub fn xaire_clz64(a: Val) -> Val {
    let u = xaire_uwrap(a, 64);
    if (u == 0) {
        64
    } else {
        (64 - xaire_bitlen_loop(u, 0))
    }
}

/// Tail-recursive trailing-zero counter that halts at the lowest set bit.
pub fn xaire_ctz_loop(u: Val, acc: Val) -> Val {
    if ((u <= 0) || (al_mod(u, 2) == 1)) {
        acc
    } else {
        xaire_ctz_loop(al_div(u, 2), (acc + 1))
    }
}

/// Counts trailing zeros in a 64-bit unsigned value, returning 64 for zero per AIR-L l.ctz.
pub fn xaire_ctz64(a: Val) -> Val {
    let u = xaire_uwrap(a, 64);
    if (u == 0) {
        64
    } else {
        xaire_ctz_loop(u, 0)
    }
}

/// Tail-recursive byte-reversal loop shifting one octet per step for l.bswap.
pub fn xaire_bswap_loop(u: Val, nbytes: Val, acc: Val) -> Val {
    if (nbytes <= 0) {
        acc
    } else {
        xaire_bswap_loop(al_div(u, 256), (nbytes - 1), ((acc * 256) + al_mod(u, 256)))
    }
}

/// Reverses byte order of a w-bit integer and re-wraps as signed for AIR-L l.bswap.
pub fn xaire_bswap(a: Val, w: Val) -> Val {
    let nb = al_div(w, 8);
    xaire_int_wrap(xaire_bswap_loop(xaire_uwrap(a, w), nb, 0), w)
}

/// Performs 32-bit right rotation modulo 32, wrapping signed only when the destination width is i32.
pub fn xaire_rotr32(a: Val, k: Val, w: Val) -> Val {
    let u = xaire_uwrap(a, 32);
    let r = al_mod(k, 32);
    let res = if (r == 0) {
        u
    } else {
        {
            let p = xaire_pow2(r);
            let p2 = xaire_pow2((32 - r));
            let lo = al_mod(u, p);
            let hi = al_div(u, p);
            ((lo * p2) + hi)
        }
    };
    if (w == 32) {
        xaire_int_wrap(res, 32)
    } else {
        res
    }
}

/// Truncated-toward-zero integer division matching x86-64 IDIV/AIR-L l.sdiv semantics.
pub fn xaire_trunc_div(a: Val, b: Val) -> Val {
    let neg = (!((a < 0) == (b < 0)));
    let aa = (if (a < 0) { (0 - a) } else { a });
    let bb = (if (b < 0) { (0 - b) } else { b });
    let q = al_div(aa, bb);
    if al_truthy(&(neg)) {
        (0 - q)
    } else {
        q
    }
}

/// Truncated-toward-zero integer remainder whose sign matches the dividend for AIR-L l.srem.
pub fn xaire_trunc_rem(a: Val, b: Val) -> Val {
    (a - (xaire_trunc_div(a, b) * b))
}

/// Tail-recursive counter for computing proper-list length without host stack growth.
pub fn xaire_list_len_loop<A>(xs: Vec<A>, n: i64) -> i64 {
    if xs.is_none() {
        n
    } else {
        xaire_list_len_loop(tail(xs), al_wrap((n + 1)))
    }
}

/// Computes the length of a proper list in O(n) tail-recursively.
pub fn xaire_list_len<A>(xs: Vec<A>) -> i64 {
    xaire_list_len_loop(xs, 0)
}

/// Verifies that a host value is a nil-terminated proper list (rejecting dotted pairs).
pub fn xaire_proper_list_p(xs: Val) -> bool {
    if xs.is_none() {
        true
    } else if pairp(xs) {
        xaire_proper_list_p(tail(xs))
    } else {
        None
    }
}

/// Tail-recursively reverses a prefix list onto a tail list.
pub fn xaire_rev_append<A>(rxs: Vec<A>, tail_2: Vec<A>) -> Vec<A> {
    if rxs.is_none() {
        tail_2
    } else {
        xaire_rev_append(tail(rxs), cons(head(rxs), tail_2))
    }
}

/// Tail-recursive list concatenation built on reverse and xaire-rev-append.
pub fn xaire_append<A>(xs: Vec<A>, ys: Vec<A>) -> Vec<A> {
    xaire_rev_append(reverse(xs), ys)
}

/// Tail-recursive loop rebuilding a list with one indexed element replaced.
pub fn xaire_list_set_loop<A>(xs: Vec<A>, idx: i64, v: A, i: i64, acc: Vec<A>) -> Vec<A> {
    if xs.is_none() {
        reverse(acc)
    } else {
        xaire_list_set_loop(tail(xs), idx, v, (i + 1), cons((if (i == idx) { v } else { head(xs) }), acc))
    }
}

/// Functional indexed update for struct field lists without mutating host state.
pub fn xaire_list_set<A>(xs: Vec<A>, idx: i64, v: A) -> Vec<A> {
    xaire_list_set_loop(xs, idx, v, 0, None)
}

/// Tail-recursively checks whether every element of a list satisfies an effect-polymorphic unary predicate.
// !caps: !e
pub fn xaire_list_every<A>(pred: impl Fn(A) -> bool, xs: Vec<A>) -> bool {
    if xs.is_none() {
        true
    } else if al_truthy(&(pred(head(xs)))) {
        xaire_list_every(pred, tail(xs))
    } else {
        None
    }
}

/// Tail-recursively maps an effect-polymorphic unary function over a list, preserving element order.
// !caps: !e
pub fn xaire_list_map_loop<A, B>(f: impl Fn(A) -> B, xs: Vec<A>, acc: Vec<B>) -> Vec<B> {
    if xs.is_none() {
        reverse(acc)
    } else {
        xaire_list_map_loop(f, tail(xs), cons(f(head(xs)), acc))
    }
}

/// Tail-recursive loop interspersing single spaces between string fragments.
pub fn xaire_join_sp_loop(xs: XaaeStrList, acc: XaaeStrList) -> String {
    if xs.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let nxt = tail(xs);
        if nxt.is_none() {
            bytes_concat(reverse(cons(head(xs), acc)))
        } else {
            xaire_join_sp_loop(nxt, cons(" ", cons(head(xs), acc)))
        }
    }
}

/// Joins a list of formatted strings with spaces for multi-value and trap output.
pub fn xaire_join_sp(xs: XaaeStrList) -> String {
    if xs.is_none() {
        ""
    } else {
        xaire_join_sp_loop(xs, None)
    }
}

/// Decodes an ASCII hex digit code point to 0..15, returning -1 on invalid characters.
pub fn xaire_hex_val(cc: i64) -> i64 {
    if ((cc >= 48) && (cc <= 57)) {
        al_wrap((cc - 48))
    } else if ((cc >= 97) && (cc <= 102)) {
        al_wrap((cc - 87))
    } else if ((cc >= 65) && (cc <= 70)) {
        al_wrap((cc - 55))
    } else {
        -1
    }
}

/// Tail-recursive hex accumulator returning nil if any character is non-hexadecimal.
pub fn xaire_parse_hex_loop(s: String, i: i64, n: i64, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let d = xaire_hex_val(al_at(s, i));
        if (d < 0) {
            None
        } else {
            xaire_parse_hex_loop(s, al_wrap((i + 1)), n, ((acc * 16) + d))
        }
    }
}

/// Parses an unsigned hexadecimal string for #x... IEEE-754 bit-pattern float literals.
pub fn xaire_parse_hex(s: String) -> Val {
    let n = s.len();
    if (n == 0) {
        None
    } else {
        xaire_parse_hex_loop(s, 0, n, 0)
    }
}

/// Checks that every character in a string slice is an ASCII decimal digit.
pub fn xaire_all_digits_p(s: String, i: i64, n: i64) -> bool {
    if (i >= n) {
        true
    } else {
        let cc = al_at(s, i);
        if ((cc >= 48) && (cc <= 57)) {
            xaire_all_digits_p(s, al_wrap((i + 1)), n)
        } else {
            None
        }
    }
}

/// Safely parses an optional-sign decimal integer string (e.g., --fuel), returning nil on invalid text.
pub fn xaire_parse_int_str(s: String) -> Val {
    let n = s.len();
    if (n == 0) {
        None
    } else if ((n > 1) && (al_at(s, 0) == 45) && al_truthy(&(xaire_all_digits_p(s, 1, n)))) {
        (s as i64)
    } else if al_truthy(&(xaire_all_digits_p(s, 0, n))) {
        (s as i64)
    } else {
        None
    }
}

/// Converts a nibble 0..15 to its lowercase ASCII hexadecimal single-byte string.
pub fn xaire_hex_digit_ch(d: i64) -> String {
    if (d < 10) {
        bytes_byte(al_wrap((48 + d)))
    } else {
        bytes_byte(al_wrap((87 + d)))
    }
}

/// Tail-recursive unsigned integer to lowercase hex digit accumulator.
pub fn xaire_to_hex_loop(u: Val, acc: XaaeStrList) -> String {
    if (u == 0) {
        if acc.is_none() {
            "0"
        } else {
            bytes_concat(acc)
        }
    } else {
        xaire_to_hex_loop(al_div(u, 16), cons(xaire_hex_digit_ch(al_mod(u, 16)), acc))
    }
}

/// Formats a 64-bit unsigned address or value in lowercase hexadecimal for diagnostics and ptr printing.
pub fn xaire_to_hex(u: Val) -> String {
    xaire_to_hex_loop(xaire_uwrap(u, 64), None)
}

/// Normalizes an AIR symbol or string token to a non-empty identifier string (lowercasing strings).
pub fn xaire_ident_str(x: Val) -> Option<String> {
    if symbolp(x) {
        let s = symbol_to_string(x);
        if (s.len() > 0) {
            s
        } else {
            None
        }
    } else if stringp(x) {
        if (x.len() > 0) {
            string_downcase(x)
        } else {
            None
        }
    } else {
        None
    }
}

/// Extracts a valid AIR SSA variable or parameter identifier, rejecting the reserved boolean symbol t.
pub fn xaire_val_ident_str(x: Val) -> Option<String> {
    let s = xaire_ident_str(x);
    if (s.is_none() || (s == "t")) {
        None
    } else {
        s
    }
}

/// Converts a host list to a host vector, handling the empty-list case cleanly.
pub fn xaire_list_to_vec<A>(xs: Vec<A>) -> Vec<A> {
    if xs.is_none() {
        vec![]
    } else {
        apply(vec, xs)
    }
}

/// Tail-recursive reverse-index traversal converting a host vector into a list.
pub fn xaire_vec_to_list_loop<A>(v: Vec<A>, i: i64, acc: Vec<A>) -> Vec<A> {
    if (i < 0) {
        acc
    } else {
        xaire_vec_to_list_loop(v, al_wrap((i - 1)), cons(al_vec_ref(v, i), acc))
    }
}

/// Materializes a host vector's elements as a list for uniform traversal and formatting.
pub fn xaire_vec_to_list<A>(v: Vec<A>) -> Vec<A> {
    xaire_vec_to_list_loop(v, al_wrap((v.len() - 1)), None)
}

/// Constant f64 value 2^64 used to accelerate large-exponent ldexp scaling.
pub fn xaire_f64_two64() -> f64 {
    (f64(4294967296) * f64(4294967296))
}

/// Constructs IEEE-754 negative zero (-0.0) to preserve signed-zero rounding rules.
pub fn xaire_f64_neg_zero() -> f64 {
    (f64(0) * f64(-1))
}

/// Constructs a canonical IEEE-754 quiet NaN via 0.0 / 0.0.
pub fn xaire_f64_nan() -> f64 {
    (f64(0) / f64(0))
}

/// Constructs IEEE-754 positive infinity (+inf).
pub fn xaire_f64_inf() -> f64 {
    f64("inf")
}

/// Constructs IEEE-754 negative infinity (-inf).
pub fn xaire_f64_ninf() -> f64 {
    f64("-inf")
}

/// Tests IEEE-754 NaN via reflexivity failure (x != x).
pub fn xaire_f64_nan_p(x: f64) -> bool {
    (!(x == x))
}

/// Distinguishes -0.0 from +0.0 using the sign of 1.0 / x.
pub fn xaire_f64_neg_zero_p(x: f64) -> bool {
    ((x == f64(0)) && ((f64(1) / x) < f64(0)))
}

/// Tail-recursive power-of-two scaling (x * 2^k) in 64-bit and 1-bit steps without libm.
pub fn xaire_f64_ldexp(x: f64, k: i64) -> f64 {
    if (k == 0) {
        x
    } else if (k >= 64) {
        xaire_f64_ldexp((x * xaire_f64_two64()), (k - 64))
    } else if (k >= 1) {
        xaire_f64_ldexp((x * f64(2)), (k - 1))
    } else if (k <= -64) {
        xaire_f64_ldexp((x / xaire_f64_two64()), (k + 64))
    } else {
        xaire_f64_ldexp((x / f64(2)), (k + 1))
    }
}

/// Decodes a raw 64-bit IEEE-754 bit pattern (wrapped to [0, 2^64 - 1]) into the f64 with exactly those bits, NaN
/// payloads included, as AIR-L `l.bitcast` does on hardware.
pub fn xaire_bits_to_f64(u64: Val) -> f64 {
    bits_to_f64(xaire_uwrap(u64, 64))
}

/// Returns its argument with no static type, so the bit pattern below stays untyped like the field arithmetic its
/// callers do on it (each extracts fixnum-sized fields from the 64-bit word).
// local
fn xaire_untyped(v: Val) -> Val {
    v
}

/// Encodes an f64 into its exact unsigned 64-bit IEEE-754 bit pattern (signed zeros and NaN payloads included).
pub fn xaire_f64_to_bits(x: f64) -> Val {
    xaire_untyped(f64_to_bits(x))
}

/// Decodes a 32-bit IEEE-754 binary32 bit pattern into an exact f64 representation.
pub fn xaire_bits32_to_f64(u32: Val) -> f64 {
    let u = xaire_uwrap(u32, 32);
    let p31 = 2147483648;
    let p23 = 8388608;
    let sign = al_div(u, p31);
    let rem1 = al_mod(u, p31);
    let exp = al_div(rem1, p23);
    let frac = al_mod(rem1, p23);
    let mag = (if (exp == 255) { xaire_f64_inf() } else { (if (exp == 0) { (if (frac == 0) { f64(0) } else { xaire_f64_ldexp(f64(frac), -149) }) } else { xaire_f64_ldexp(f64((p23 + frac)), (exp - 150)) }) });
    if (exp == 255) {
        xaire_bits_to_f64(((sign * 9223372036854775808i128) + 9218868437227405312 + (frac * 536870912)))
    } else if (sign == 1) {
        (mag * f64(-1))
    } else {
        mag
    }
}

/// Rounds an f64 to IEEE-754 binary32 bits using exact round-to-nearest-even across normal and subnormal ranges.
pub fn xaire_f64_to_bits32(x: f64) -> i64 {
    if al_truthy(&(xaire_f64_nan_p(x))) {
        let u = xaire_f64_to_bits(x);
        let sign = al_div(u, 9223372036854775808i128);
        let payload = al_div(al_mod(u, 4503599627370496), 536870912);
        ((sign * 2147483648) + 2139095040 + (if (payload == 0) { 4194304 } else { payload }))
    } else if (x == xaire_f64_inf()) {
        2139095040
    } else if (x == xaire_f64_ninf()) {
        4286578688
    } else if (x == f64(0)) {
        if al_truthy(&(xaire_f64_neg_zero_p(x))) {
            2147483648
        } else {
            0
        }
    } else {
        let u64 = xaire_f64_to_bits(x);
        let p52 = 4503599627370496;
        let sign = al_div(u64, xaire_i64_half());
        let rem1 = al_mod(u64, xaire_i64_half());
        let exp64 = al_div(rem1, p52);
        let frac64 = al_mod(rem1, p52);
        let mant53 = (p52 + frac64);
        let e64 = (exp64 - 1075);
        let sb32 = (sign * 2147483648);
        if (e64 <= -203) {
            sb32
        } else {
            let shift = (-126 - (e64 + 52));
            let total_r = (if (shift > 0) { (29 + shift) } else { 29 });
            let den = xaire_pow2(total_r);
            let q = al_div(mant53, den);
            let rem = al_mod(mant53, den);
            let half = al_div(den, 2);
            let up = ((rem > half) || ((rem == half) && (al_mod(q, 2) == 1)));
            let q1 = (if al_truthy(&(up)) { (q + 1) } else { q });
            if (shift > 0) {
                if (q1 >= 8388608) {
                    (sb32 + 8388608)
                } else {
                    (sb32 + q1)
                }
            } else {
                let exp32 = ((exp64 - 896) + (if (q1 >= 16777216) { 1 } else { 0 }));
                let q2 = (if (q1 >= 16777216) { al_div(q1, 2) } else { q1 });
                if (exp32 >= 255) {
                    (sb32 + 2139095040)
                } else {
                    (sb32 + ((exp32 * 8388608) + (q2 - 8388608)))
                }
            }
        }
    }
}

/// Normalize the nonzero binary16 subnormal significand before rebiasing it to binary32.
// local
fn xaire_f16_subnormal(frac: i64, exp: i64) -> i64 {
    if (frac < 1024) {
        xaire_f16_subnormal(al_wrap((frac << 1)), al_wrap((exp - 1)))
    } else {
        (al_wrap((exp << 23)) | al_wrap(((frac & 1023) << 13)))
    }
}

/// Widen raw binary16 bits to binary32, preserving NaN sign/payload and setting the quiet bit.
pub fn xaire_f16_widen_bits(bits: i64) -> i64 {
    let sign = al_wrap(((bits & 32768) << 16));
    let exp = ((bits >> 10) & 31);
    let frac = (bits & 1023);
    let mant = al_wrap((frac << 13));
    (sign | (if (exp == 0) { (if (frac == 0) { 0 } else { xaire_f16_subnormal(frac, 113) }) } else { (if (exp == 31) { (2139095040 | (if (frac == 0) { 0 } else { (mant | 4194304) })) } else { (al_wrap((al_wrap((exp + 112)) << 23)) | mant) }) }))
}

/// Drop low significand bits without using the host floating-point rounding mode.
// local
fn xaire_f16_rne(mant: i64, shift: i64) -> i64 {
    let q = (mant >> (shift & 63));
    let den = al_wrap((1 << (shift & 63)));
    let r = (mant & al_wrap((den - 1)));
    let half = (den >> 1);
    if ((r > half) || ((r == half) && ((q & 1) == 1))) {
        al_wrap((q + 1))
    } else {
        q
    }
}

/// Narrow raw binary32 to binary16 with one RNE step and a positive canonical NaN.
pub fn xaire_f16_narrow_bits(bits: i64) -> i64 {
    let sign = ((bits >> 16) & 32768);
    let exp = ((bits >> 23) & 255);
    let frac = (bits & 8388607);
    if ((exp == 255) && (!(frac == 0))) {
        32256
    } else {
        (sign | (if (exp >= 143) { 31744 } else { (if (exp >= 113) { al_wrap((al_wrap((al_wrap((exp - 112)) << 10)) + xaire_f16_rne(frac, 13))) } else { (if (exp >= 102) { xaire_f16_rne((frac | 8388608), al_wrap((126 - exp))) } else { 0 }) }) }))
    }
}

/// Rounds an f64 value to single-precision binary32 semantics via binary32 bit round-trip.
pub fn xaire_round_f32(x: f64) -> f64 {
    xaire_bits32_to_f64(xaire_f64_to_bits32(x))
}

/// Implements AIR-L l.cvt.i64.f64 truncating toward zero and returning INT64_MIN on NaN, inf, or |x| >= 2^63.
pub fn xaire_cvt_f64_to_i64(x: f64) -> Val {
    let u = xaire_f64_to_bits(x);
    let p52 = 4503599627370496;
    let sign = al_div(u, xaire_i64_half());
    let rem1 = al_mod(u, xaire_i64_half());
    let exp = al_div(rem1, p52);
    let frac = al_mod(rem1, p52);
    if (exp == 2047) {
        xaire_i64_min()
    } else if (exp < 1023) {
        0
    } else {
        let ub = (exp - 1023);
        if (ub >= 63) {
            xaire_i64_min()
        } else {
            let m = (p52 + frac);
            let mag = (if (ub >= 52) { (m * xaire_pow2((ub - 52))) } else { al_div(m, xaire_pow2((52 - ub))) });
            if (sign == 1) {
                (0 - mag)
            } else {
                mag
            }
        }
    }
}

/// Rounds an exact arbitrary-precision dyadic integer (sign, mag * 2^exp) to binary64 round-to-nearest-even.
pub fn xaire_round_dyadic_f64(mag: Val, exp: i64, sign: i64) -> f64 {
    if (mag == 0) {
        if (sign == 1) {
            xaire_f64_neg_zero()
        } else {
            f64(0)
        }
    } else {
        let bl = xaire_bitlen_loop(mag, 0);
        let sh = (bl - 53);
        let e_top = (exp + (bl - 1));
        if (e_top > 1023) {
            if (sign == 1) {
                xaire_f64_ninf()
            } else {
                xaire_f64_inf()
            }
        } else if (e_top < -1075) {
            if (sign == 1) {
                xaire_f64_neg_zero()
            } else {
                f64(0)
            }
        } else {
            let sh1 = (if (e_top < -1022) { (-1074 - exp) } else { sh });
            let mant = if (sh1 <= 0) {
                (mag * xaire_pow2((0 - sh1)))
            } else {
                {
                    let d = xaire_pow2(sh1);
                    let q = al_div(mag, d);
                    let rem = al_mod(mag, d);
                    let half = al_div(d, 2);
                    let up = ((rem > half) || ((rem == half) && (al_mod(q, 2) == 1)));
                    if al_truthy(&(up)) {
                        (q + 1)
                    } else {
                        q
                    }
                }
            };
            let exp1 = (exp + sh1);
            let p52 = 4503599627370496;
            let p53 = 9007199254740992;
            let norm_mant = (if (mant >= p53) { al_div(mant, 2) } else { mant });
            let norm_exp = (if (mant >= p53) { (exp1 + 1) } else { exp1 });
            let top_e = (norm_exp + 52);
            if (top_e > 1023) {
                if (sign == 1) {
                    xaire_f64_ninf()
                } else {
                    xaire_f64_inf()
                }
            } else if (norm_mant < p52) {
                xaire_bits_to_f64(((sign * xaire_i64_half()) + norm_mant))
            } else {
                let biased = (top_e + 1023);
                xaire_bits_to_f64(((sign * xaire_i64_half()) + ((biased * p52) + (norm_mant - p52))))
            }
        }
    }
}

/// Rounds an exact arbitrary-precision dyadic integer (sign, mag * 2^exp) directly to binary32 without double rounding.
pub fn xaire_round_dyadic_f32(mag: Val, exp: i64, sign: i64) -> f64 {
    if (mag == 0) {
        if (sign == 1) {
            xaire_f64_neg_zero()
        } else {
            f64(0)
        }
    } else {
        let bl = xaire_bitlen_loop(mag, 0);
        let sh = (bl - 24);
        let e_top = (exp + (bl - 1));
        if (e_top > 127) {
            if (sign == 1) {
                xaire_f64_ninf()
            } else {
                xaire_f64_inf()
            }
        } else if (e_top < -150) {
            if (sign == 1) {
                xaire_f64_neg_zero()
            } else {
                f64(0)
            }
        } else {
            let sh1 = (if (e_top < -126) { (-149 - exp) } else { sh });
            let mant = if (sh1 <= 0) {
                (mag * xaire_pow2((0 - sh1)))
            } else {
                {
                    let d = xaire_pow2(sh1);
                    let q = al_div(mag, d);
                    let rem = al_mod(mag, d);
                    let half = al_div(d, 2);
                    let up = ((rem > half) || ((rem == half) && (al_mod(q, 2) == 1)));
                    if al_truthy(&(up)) {
                        (q + 1)
                    } else {
                        q
                    }
                }
            };
            let exp1 = (exp + sh1);
            let p23 = 8388608;
            let p24 = 16777216;
            let norm_mant = (if (mant >= p24) { al_div(mant, 2) } else { mant });
            let norm_exp = (if (mant >= p24) { (exp1 + 1) } else { exp1 });
            let top_e = (norm_exp + 23);
            if (top_e > 127) {
                if (sign == 1) {
                    xaire_f64_ninf()
                } else {
                    xaire_f64_inf()
                }
            } else if (norm_mant < p23) {
                xaire_bits32_to_f64(((sign * 2147483648) + norm_mant))
            } else {
                let biased = (top_e + 127);
                xaire_bits32_to_f64(((sign * 2147483648) + ((biased * p23) + (norm_mant - p23))))
            }
        }
    }
}

/// Unpacks a finite f64 into exact integer components (list sign significand exponent) for software FMA.
pub fn xaire_f64_unpack_fin(x: f64) -> XaaeIntList {
    let u = xaire_f64_to_bits(x);
    let p52 = 4503599627370496;
    let sign = al_div(u, xaire_i64_half());
    let rem1 = al_mod(u, xaire_i64_half());
    let exp = al_div(rem1, p52);
    let frac = al_mod(rem1, p52);
    if ((exp == 0) && (frac == 0)) {
        vec![sign, 0, 0]
    } else if (exp == 0) {
        vec![sign, frac, -1074]
    } else {
        vec![sign, (p52 + frac), (exp - 1075)]
    }
}

/// Use the portable FMA NaN rather than relying on the host's invalid-operation sign and payload.
// local
fn xaire_fma_nan() -> f64 {
    xaire_bits_to_f64(9221120237041090560)
}

/// Computes single-rounding IEEE-754 fused multiply-add (a*b + c) for f64/f32 using exact BigInt arithmetic and sticky bits.
pub fn xaire_fma_core(a: f64, b: f64, c: f64, is_f32: bool) -> f64 {
    if (al_truthy(&(xaire_f64_nan_p(a))) ||
        al_truthy(&(xaire_f64_nan_p(b))) ||
        al_truthy(&(xaire_f64_nan_p(c)))) {
        xaire_fma_nan()
    } else if ((a == xaire_f64_inf()) ||
        (a == xaire_f64_ninf()) ||
        (b == xaire_f64_inf()) ||
        (b == xaire_f64_ninf())) {
        if ((a == f64(0)) || (b == f64(0))) {
            xaire_fma_nan()
        } else {
            let p = (a * b);
            let pneg = (p < f64(0));
            if ((c == xaire_f64_inf()) && al_truthy(&(pneg))) {
                xaire_fma_nan()
            } else if ((c == xaire_f64_ninf()) && (!al_truthy(&(pneg)))) {
                xaire_fma_nan()
            } else {
                p
            }
        }
    } else if ((c == xaire_f64_inf()) || (c == xaire_f64_ninf())) {
        c
    } else {
        let ua = xaire_f64_unpack_fin(a);
        let ub = xaire_f64_unpack_fin(b);
        let uc = xaire_f64_unpack_fin(c);
        let sa = nth(0, ua);
        let ma = nth(1, ua);
        let ea = nth(2, ua);
        let sb = nth(0, ub);
        let mb = nth(1, ub);
        let eb = nth(2, ub);
        let sc = nth(0, uc);
        let mc = nth(1, uc);
        let ec = nth(2, uc);
        let psign = (if (sa == sb) { 0 } else { 1 });
        let pmag = (ma * mb);
        let pexp = (ea + eb);
        if ((pmag == 0) && (mc == 0)) {
            if ((psign == 1) && (sc == 1)) {
                xaire_f64_neg_zero()
            } else {
                f64(0)
            }
        } else if (pmag == 0) {
            if al_truthy(&(is_f32)) {
                xaire_round_f32(c)
            } else {
                c
            }
        } else if (mc == 0) {
            if al_truthy(&(is_f32)) {
                xaire_round_dyadic_f32(pmag, pexp, psign)
            } else {
                xaire_round_dyadic_f64(pmag, pexp, psign)
            }
        } else {
            let p_signed = (if (psign == 1) { (0 - pmag) } else { pmag });
            let c_signed = (if (sc == 1) { (0 - mc) } else { mc });
            let diff = (pexp - ec);
            if (diff > 120) {
                let sh = (diff - 120);
                let d = xaire_pow2(sh);
                let c_hi = xaire_trunc_div(c_signed, d);
                let c_stk = (if (al_mod(c_signed, d) == 0) { 0 } else { (if (c_signed < 0) { -1 } else { 1 }) });
                let p_sc = (p_signed * xaire_pow2(120));
                let tot = (p_sc + (c_hi + c_stk));
                let tsign = (if (tot < 0) { 1 } else { 0 });
                let tmag = (if (tot < 0) { (0 - tot) } else { tot });
                if (tot == 0) {
                    f64(0)
                } else if al_truthy(&(is_f32)) {
                    xaire_round_dyadic_f32(tmag, (pexp - 120), tsign)
                } else {
                    xaire_round_dyadic_f64(tmag, (pexp - 120), tsign)
                }
            } else if (diff < -120) {
                let sh = (-120 - diff);
                let d = xaire_pow2(sh);
                let p_hi = xaire_trunc_div(p_signed, d);
                let p_stk = (if (al_mod(p_signed, d) == 0) { 0 } else { (if (p_signed < 0) { -1 } else { 1 }) });
                let c_sc = (c_signed * xaire_pow2(120));
                let tot = (c_sc + (p_hi + p_stk));
                let tsign = (if (tot < 0) { 1 } else { 0 });
                let tmag = (if (tot < 0) { (0 - tot) } else { tot });
                if (tot == 0) {
                    f64(0)
                } else if al_truthy(&(is_f32)) {
                    xaire_round_dyadic_f32(tmag, (ec - 120), tsign)
                } else {
                    xaire_round_dyadic_f64(tmag, (ec - 120), tsign)
                }
            } else {
                let base_e = (if (pexp < ec) { pexp } else { ec });
                let p_sc = (p_signed * xaire_pow2((pexp - base_e)));
                let c_sc = (c_signed * xaire_pow2((ec - base_e)));
                let tot = (p_sc + c_sc);
                if (tot == 0) {
                    f64(0)
                } else {
                    let tsign = (if (tot < 0) { 1 } else { 0 });
                    let tmag = (if (tot < 0) { (0 - tot) } else { tot });
                    if al_truthy(&(is_f32)) {
                        xaire_round_dyadic_f32(tmag, base_e, tsign)
                    } else {
                        xaire_round_dyadic_f64(tmag, base_e, tsign)
                    }
                }
            }
        }
    }
}

/// Double-precision single-rounding FMA wrapper for AIR-L l.fma and SIMD f64 v.fma.
pub fn xaire_f64_fma(a: f64, b: f64, c: f64) -> f64 {
    xaire_fma_core(a, b, c, None)
}

/// Single-precision single-rounding FMA wrapper avoiding double rounding via direct binary32 rounding.
pub fn xaire_f32_fma(a: f64, b: f64, c: f64) -> f64 {
    xaire_fma_core(a, b, c, true)
}

/// Flip the IEEE-754 sign bit of `x` without rounding (exact for signed zeros, subnormals, Infs, and NaNs).
pub fn xaire_f64_neg_bits(x: f64) -> f64 {
    let u = xaire_f64_to_bits(x);
    let h = xaire_i64_half();
    xaire_bits_to_f64((if (u >= h) { (u - h) } else { (u + h) }))
}

/// Evaluates ordered and unordered IEEE-754 floating-point comparison predicates for AIR-L l.fcmp.
pub fn xaire_fcmp(pred: String, a: f64, b: f64) -> bool {
    let ord = ((a == a) && (b == b));
    if ((pred == "eq") || (pred == "oeq") || (pred == "==")) {
        (if al_truthy(&(ord)) { (a == b) } else { None })
    } else if ((pred == "ne") || (pred == "une") || (pred == "!=")) {
        ((!al_truthy(&(ord))) || (!(a == b)))
    } else if (pred == "one") {
        (if al_truthy(&(ord)) { (!(a == b)) } else { None })
    } else if (pred == "ueq") {
        ((!al_truthy(&(ord))) || (a == b))
    } else if ((pred == "lt") || (pred == "olt") || (pred == "<")) {
        (if al_truthy(&(ord)) { (a < b) } else { None })
    } else if ((pred == "le") || (pred == "ole") || (pred == "<=")) {
        (if al_truthy(&(ord)) { ((a < b) || (a == b)) } else { None })
    } else if ((pred == "gt") || (pred == "ogt") || (pred == ">")) {
        (if al_truthy(&(ord)) { (a > b) } else { None })
    } else if ((pred == "ge") || (pred == "oge") || (pred == ">=")) {
        (if al_truthy(&(ord)) { ((a > b) || (a == b)) } else { None })
    } else if (pred == "ult") {
        ((!al_truthy(&(ord))) || (a < b))
    } else if (pred == "ule") {
        ((!al_truthy(&(ord))) || ((a < b) || (a == b)))
    } else if (pred == "ugt") {
        ((!al_truthy(&(ord))) || (a > b))
    } else if (pred == "uge") {
        ((!al_truthy(&(ord))) || ((a > b) || (a == b)))
    } else if (pred == "ord") {
        ord
    } else if (pred == "uno") {
        (!al_truthy(&(ord)))
    } else {
        (if al_truthy(&(ord)) { (a == b) } else { None })
    }
}

/// Wraps a signed 64-bit wrapped integer as a tagged AIR-L raw i64 runtime value.
pub fn xaire_mk_i64(n: Val) -> Val {
    vec![sym("xaire-i64"), xaire_i64_wrap(n)]
}

/// Wraps an integer masked to the signed bit width of an AIR integer type as a raw i64 value.
pub fn xaire_mk_int_typed(n: Val, ty: Val) -> Val {
    vec![sym("xaire-i64"), xaire_int_wrap(n, xaire_type_bits(ty))]
}

/// Wraps an unboxed host f64 as a tagged AIR-L raw float value.
pub fn xaire_mk_f64(x: Val) -> Val {
    vec![sym("xaire-f64"), x]
}

/// Wraps an unsigned 64-bit address as a tagged AIR-L raw pointer value.
pub fn xaire_mk_ptr(addr: Val) -> Val {
    vec![sym("xaire-ptr"), xaire_uwrap(addr, 64)]
}

/// Wraps a boolean condition as a tagged AIR b1 value using pre-allocated singleton pairs.
pub fn xaire_mk_b1(b: Val) -> Val {
    if b.is_none() {
        vec![sym("xaire-b1"), None]
    } else {
        vec![sym("xaire-b1"), true]
    }
}

/// Constructs a tagged SIMD vector value pairing its element type name with a list of raw lane values.
pub fn xaire_mk_vec(ety: Val, elems: Val) -> Val {
    vec![sym("xaire-vec"), ety, elems]
}

/// Constructs a tagged AIR-L heap reference pairing a 64-bit aligned base address with a 3-bit Alien value tag.
pub fn xaire_mk_href(addr: Val, tag: Val) -> Val {
    vec![sym("xaire-href"), xaire_uwrap(addr, 64), tag]
}

/// Constructs a tagged AIR-H closure value holding the target function name and captured environment list.
pub fn xaire_mk_clo(fn_name: Val, caps: Val) -> Val {
    vec![sym("xaire-clo"), fn_name, caps]
}

/// Constructs a tagged AIR-H struct value pairing its kind name with an ordered field list.
pub fn xaire_mk_struct(kind: Val, fields: Val) -> Val {
    vec![sym("xaire-struct"), kind, fields]
}

/// Wraps an arena-allocated value with its generation id so use-after-free can be detected after arena exit.
pub fn xaire_mk_aobj(gen: Val, payload: Val) -> Val {
    vec![sym("xaire-aobj"), gen, payload]
}

/// Checks whether a runtime value is an internal tagged record with a specific symbol head.
pub fn xaire_tag_head_p(v: Val, tag: Symbol) -> bool {
    (pairp(v) && al_eq(head(v), tag))
}

/// Recognizes unboxed AIR-L raw values (i64, f64, ptr, b1, SIMD vec) distinct from boxed val objects.
pub fn xaire_raw_p(v: Val) -> bool {
    (
        pairp(v) &&
        (
            al_eq(head(v), sym("xaire-i64")) ||
            (
                al_eq(head(v), sym("xaire-f64")) ||
                (
                    al_eq(head(v), sym("xaire-ptr")) ||
                    (al_eq(head(v), sym("xaire-b1")) || al_eq(head(v), sym("xaire-vec")))
                )
            )
        )
    )
}

/// Wraps a closure thunk as an interpreter future value for `rt_b_future`/`rt_b_force`.
pub fn xaire_mk_fut(clo: Val) -> Val {
    vec![sym("xaire-fut"), clo]
}

/// Recognizes interpreter-internal boxed wrapper records that must not be treated as user cons pairs.
pub fn xaire_special_val_p(v: Val) -> bool {
    (
        pairp(v) &&
        (
            al_eq(head(v), sym("xaire-href")) ||
            (
                al_eq(head(v), sym("xaire-clo")) ||
                (
                    al_eq(head(v), sym("xaire-fut")) ||
                    (
                        al_eq(head(v), sym("xaire-struct")) ||
                        (al_eq(head(v), sym("xaire-aobj")) || al_eq(head(v), sym("xaire-hamt-fallback")))
                    )
                )
            )
        )
    )
}

/// Extracts an integer from raw i64/ptr/b1 or boxed integer values for permissive AIR-L integer consumers.
pub fn xaire_unwrap_int(v: Val) -> Val {
    if al_truthy(&(xaire_tag_head_p(v, sym("xaire-i64")))) {
        nth(1, v)
    } else if al_truthy(&(xaire_tag_head_p(v, sym("xaire-ptr")))) {
        nth(1, v)
    } else if al_truthy(&(xaire_tag_head_p(v, sym("xaire-b1")))) {
        if al_truthy(&(nth(1, v))) {
            1
        } else {
            0
        }
    } else if numberp(v) {
        v
    } else {
        None
    }
}

/// Extracts an integer only from raw i64 or boxed integer values, rejecting pointers and b1 booleans.
pub fn xaire_unwrap_strict_int(v: Val) -> Val {
    if al_truthy(&(xaire_tag_head_p(v, sym("xaire-i64")))) {
        nth(1, v)
    } else if numberp(v) {
        v
    } else {
        None
    }
}

/// Extracts a host f64 from either a raw xaire-f64 wrapper or a boxed host f64.
pub fn xaire_unwrap_f64(v: Val) -> Val {
    if al_truthy(&(xaire_tag_head_p(v, sym("xaire-f64")))) {
        nth(1, v)
    } else if f64p(v) {
        v
    } else {
        None
    }
}

/// Interprets a b1, raw i64 (nonzero), or boxed val (non-nil) as a branch/select truth value.
pub fn xaire_b1_true_p(v: Val) -> bool {
    if pairp(v) {
        let h = head(v);
        if al_eq(h, sym("xaire-b1")) {
            (!head(tail(v)).is_none())
        } else if al_eq(h, sym("xaire-i64")) {
            (!(head(tail(v)) == 0))
        } else {
            true
        }
    } else {
        (!v.is_none())
    }
}

/// Dereference arena wrapper (checking dead_gens). Returns (values ok v-or-trap).
pub fn xaire_deref(v: Val, dead_gens: XaaeGenSet) -> (bool, Val) {
    if (pairp(v) && al_eq(head(v), sym("xaire-aobj"))) {
        let gen = head(tail(v));
        let payload = head(tail(tail(v)));
        if dead_gens.contains_key(gen) {
            (None, vec![
                sym("trap"),
                "arena-use-after-free",
                concat("deref of dead arena generation ", gen.to_string())
            ])
        } else {
            xaire_deref(payload, dead_gens)
        }
    } else {
        (true, v)
    }
}

/// Tags a newly allocated value with the innermost active arena generation, or leaves it bare outside arenas.
pub fn xaire_wrap_arena(v: Val, arena_stack: XaaeArenaStack) -> Val {
    if arena_stack.is_none() {
        v
    } else {
        xaire_mk_aobj(head(head(arena_stack)), v)
    }
}

/// Tail-recursive deep check ensuring no nested dead arena objects exist
/// Prepends a list of values onto the dead-arena traversal worklist.
pub fn xaire_push_all_wl<A>(xs: Vec<A>, wl: Vec<A>) -> Vec<A> {
    if xs.is_none() {
        wl
    } else {
        xaire_push_all_wl(tail(xs), cons(head(xs), wl))
    }
}

/// Pushes all keys and values of a map onto the dead-arena traversal worklist.
pub fn xaire_push_map_wl<Kt, Vt>(ks: Vec<Kt>, m: HashMap<Kt, Vt>, wl: XaaeAnyList) -> XaaeAnyList {
    if ks.is_none() {
        wl
    } else {
        let k = head(ks);
        xaire_push_map_wl(tail(ks), m, cons(k, cons(m.get(k), wl)))
    }
}

/// Iteratively walks nested values and hrefs via an explicit worklist, trapping on any dead arena generation.
pub fn xaire_check_no_dead_wl(wl: XaaeAnyList, dead_gens: XaaeGenSet, agen: XaaeIntMap) -> (bool, Val) {
    if wl.is_none() {
        (true, None)
    } else {
        let cur = head(wl);
        let rem = tail(wl);
        let (ok, dv): (bool, _) = xaire_deref(cur, dead_gens);
        if ok.is_none() {
            (None, dv)
        } else if al_truthy(&(xaire_tag_head_p(dv, sym("xaire-href")))) {
            let addr = nth(1, dv);
            let g = agen.get(addr);
            if (numberp(g) && dead_gens.contains_key(g)) {
                (None, vec![sym("trap"), "arena-use-after-free", concat("dead arena href 0x", xaire_to_hex(addr))])
            } else {
                xaire_check_no_dead_wl(rem, dead_gens, agen)
            }
        } else if al_truthy(&(xaire_raw_p(dv))) {
            xaire_check_no_dead_wl(rem, dead_gens, agen)
        } else if al_truthy(&(xaire_tag_head_p(dv, sym("xaire-clo")))) {
            xaire_check_no_dead_wl(xaire_push_all_wl(nth(2, dv), rem), dead_gens, agen)
        } else if al_truthy(&(xaire_tag_head_p(dv, sym("xaire-fut")))) {
            xaire_check_no_dead_wl(cons(nth(1, dv), rem), dead_gens, agen)
        } else if al_truthy(&(xaire_tag_head_p(dv, sym("xaire-struct")))) {
            xaire_check_no_dead_wl(xaire_push_all_wl(nth(2, dv), rem), dead_gens, agen)
        } else if pairp(dv) {
            xaire_check_no_dead_wl(cons(head(dv), cons(tail(dv), rem)), dead_gens, agen)
        } else if vecp(dv) {
            xaire_check_no_dead_wl(xaire_push_all_wl(xaire_vec_to_list(dv), rem), dead_gens, agen)
        } else if mapp(dv) {
            xaire_check_no_dead_wl(xaire_push_map_wl(map_keys(dv), dv, rem), dead_gens, agen)
        } else {
            xaire_check_no_dead_wl(rem, dead_gens, agen)
        }
    }
}

/// Tail-recursive deep structural equality (checking dead-gens at every level; closures compared by eq)
/// Pushes element-wise pairs from two lists onto the deep structural-equality worklist.
pub fn xaire_push_zip_wl<A, B>(xs: Vec<A>, ys: Vec<B>, wl: XaaePairList<A, B>) -> XaaePairList<A, B> {
    if (xs.is_none() || ys.is_none()) {
        wl
    } else {
        xaire_push_zip_wl(tail(xs), tail(ys), cons(cons(head(xs), head(ys)), wl))
    }
}

/// Verifies matching map keys and pushes corresponding value pairs onto the deep equality worklist.
pub fn xaire_push_map_cmp_wl<Kt, Vt>(ks: Vec<Kt>, m1: HashMap<Kt, Vt>, m2: HashMap<Kt, Vt>, wl: XaaePairList<Vt, Vt>) -> (bool, XaaePairList<Vt, Vt>) {
    if ks.is_none() {
        (true, wl)
    } else {
        let k = head(ks);
        if (!m2.contains_key(k)) {
            (None, None)
        } else {
            xaire_push_map_cmp_wl(tail(ks), m1, m2, cons(cons(m1.get(k), m2.get(k)), wl))
        }
    }
}

/// Accumulates 32-bit little-endian unsigned limbs of a tag-6 heap BigInt href from highest to lowest limb.
pub fn xaire_href_bigint_mag(mem: XaaeMemMap, addr: Val, i: i64, acc: Val) -> Val {
    if (i < 0) {
        acc
    } else {
        let limb = xaire_read_bytes_le_loop(mem, (addr + 24 + (i * 4)), 0, 4, 0);
        xaire_href_bigint_mag(mem, addr, (i - 1), ((acc * 4294967296) + limb))
    }
}

/// Reconstructs the signed host integer value of a tag-6 heap BigInt href (header kind 48, sign at +8, nlimbs at +16, u32 limbs at +24).
pub fn xaire_href_bigint_val(addr: Val, mem: XaaeMemMap) -> Val {
    let hk = xaire_href_hdr_kind(addr, mem);
    let sign = xaire_unwrap_int(xaire_mem_load(mem, (addr + 8), "i64"));
    let nl = xaire_unwrap_int(xaire_mem_load(mem, (addr + 16), "i64"));
    if (numberp(hk) && (hk == 48) && numberp(sign) && numberp(nl) && (nl >= 0) && (nl <= 16384)) {
        let mag = xaire_href_bigint_mag(mem, addr, (nl - 1), 0);
        if (sign < 0) {
            (0 - mag)
        } else {
            mag
        }
    } else {
        None
    }
}

/// Reads raw f64 or i64 fields from a kind-120/152 heap struct href (starting at offset 16 up to totb) as host values.
pub fn xaire_href_raw_struct_fields(mem: XaaeMemMap, addr: Val, off: i64, totb: i64, is_f64: bool, acc: XaaeAnyList) -> XaaeAnyList {
    if (off >= totb) {
        reverse(acc)
    } else {
        let el = if al_truthy(&(is_f64)) {
            xaire_unwrap_f64(xaire_mem_load(mem, (addr + off), "f64"))
        } else {
            xaire_unwrap_int(xaire_mem_load(mem, (addr + off), "i64"))
        };
        xaire_href_raw_struct_fields(mem, addr, (off + 8), totb, is_f64, cons(el, acc))
    }
}

/// Validates a kind-104 heap vector length against a safe cap (65536) and header totb when present.
// local
fn xaire_href_vec_len_ok_p(addr: Val, vlen: Val, mem: XaaeMemMap) -> bool {
    if numberp(vlen) {
        if (!f64p(vlen)) {
            if (vlen >= 0) {
                if (vlen <= 65536) {
                    {
                        let tb = xaire_href_totb(addr, mem);
                        ((tb == 0) || ((16 + (vlen * 8)) <= tb))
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

/// Validates a kind-120/152 raw-struct header byte count (8-byte aligned within [16, 524288]).
// local
fn xaire_href_raw_totb_ok_p(totb: Val) -> bool {
    (
        numberp(totb) &&
        ((!f64p(totb)) && ((totb >= 16) && ((totb <= 524288) && (al_mod(totb, 8) == 0))))
    )
}

/// Dereferences arena wrappers and reifies single-level heap hrefs (pairs, vecs, boxed f64, BigInt) from virtual memory.
pub fn xaire_deref_mem(v: Val, dead_gens: XaaeGenSet, mem: XaaeMemMap) -> (bool, Val) {
    if (!pairp(v)) {
        (true, v)
    } else {
        let (ok, dv): (bool, _) = xaire_deref(v, dead_gens);
        if ok.is_none() {
            (None, dv)
        } else if (pairp(dv) && al_eq(head(dv), sym("xaire-href")) && (!mem.is_none())) {
            let addr = head(tail(dv));
            let htag = head(tail(tail(dv)));
            if (htag == 1) {
                (true, cons(xaire_mem_load(mem, (addr + 8), "val"), xaire_mem_load(mem, (addr + 16), "val")))
            } else if (htag == 5) {
                let hk = xaire_href_hdr_kind(addr, mem);
                if (numberp(hk) && (hk == 104)) {
                    let vlen = xaire_unwrap_int(xaire_mem_load(mem, (addr + 8), "i64"));
                    if al_truthy(&(xaire_href_vec_len_ok_p(addr, vlen, mem))) {
                        (true, xaire_list_to_vec(xaire_href_vec_to_list(mem, addr, 0, vlen, None)))
                    } else {
                        (true, dv)
                    }
                } else if (numberp(hk) && (hk == 216)) {
                    (true, xaire_unwrap_f64(xaire_mem_load(mem, (addr + 8), "f64")))
                } else {
                    (true, dv)
                }
            } else if (htag == 6) {
                let iv = xaire_href_bigint_val(addr, mem);
                if numberp(iv) {
                    (true, iv)
                } else {
                    (true, dv)
                }
            } else {
                (true, dv)
            }
        } else {
            (true, dv)
        }
    }
}

/// Walks a cons spine (unwrapping arena wrappers and tag-1 heap hrefs) with cycle detection and node budget.
pub fn xaire_reify_mem_collect_spine(cur: Val, mem: XaaeMemMap, rev_acc: XaaeAnyList, vis: XaaeGenSet, sp_vis: XaaeGenSet, budget: i64) -> Val {
    if (budget <= 0) {
        (reverse(rev_acc), cur, 0)
    } else if al_truthy(&(xaire_tag_head_p(cur, sym("xaire-aobj")))) {
        xaire_reify_mem_collect_spine(nth(2, cur), mem, rev_acc, vis, sp_vis, al_wrap((budget - 1)))
    } else if cur.is_none() {
        (reverse(rev_acc), None, budget)
    } else if (al_truthy(&(xaire_tag_head_p(cur, sym("xaire-href")))) &&
        (nth(2, cur) == 1) &&
        (!mem.is_none())) {
        let addr = nth(1, cur);
        if (vis.contains_key(addr) || sp_vis.contains_key(addr)) {
            (reverse(rev_acc), cur, budget)
        } else {
            xaire_reify_mem_collect_spine(xaire_mem_load(mem, (addr + 16), "val"), mem, cons(xaire_mem_load(mem, (addr + 8), "val"), rev_acc), vis, map_put(sp_vis, addr, true), al_wrap((budget - 1)))
        }
    } else if (pairp(cur) && (!al_truthy(&(xaire_raw_p(cur)))) && (!al_truthy(&(xaire_special_val_p(cur))))) {
        xaire_reify_mem_collect_spine(tail(cur), mem, cons(head(cur), rev_acc), vis, sp_vis, al_wrap((budget - 1)))
    } else {
        (reverse(rev_acc), cur, budget)
    }
}

/// Enters an AIR-L heap href during iterative reification, bounding cycles, DAG expansion, and forged header sizes.
// local
fn xaire_reify_enter_href(v: Val, stk: XaaeAnyList, mem: XaaeMemMap, vis: XaaeGenSet, budget: i64) -> Val {
    let addr = nth(1, v);
    let htag = nth(2, v);
    if ((budget <= 0) || vis.contains_key(addr)) {
        xaire_reify_mem_loop(sym("ret"), v, stk, mem, vis, budget)
    } else {
        let vis1 = map_put(vis, addr, true);
        let stk1 = cons(vec![sym("leave-href"), addr], stk);
        let b1 = al_wrap((budget - 1));
        if (htag == 1) {
            let (elems, tail_2, b2) = xaire_reify_mem_collect_spine(v, mem, None, vis, HashMap::new(), b1);
            if elems.is_none() {
                xaire_reify_mem_loop(sym("ret"), v, stk, mem, vis, b2)
            } else {
                xaire_reify_mem_loop(sym("enter"), head(elems), cons(vec![sym("list-elems"), tail(elems), None, (!tail_2.is_none()), tail_2], stk1), mem, vis1, b2)
            }
        } else if (htag == 5) {
            let hk = xaire_href_hdr_kind(addr, mem);
            if (numberp(hk) && (hk == 104)) {
                let vlen = xaire_unwrap_int(xaire_mem_load(mem, (addr + 8), "i64"));
                if (al_truthy(&(xaire_href_vec_len_ok_p(addr, vlen, mem))) && (vlen <= b1)) {
                    let items = xaire_href_vec_to_list(mem, addr, 0, vlen, None);
                    if items.is_none() {
                        xaire_reify_mem_loop(sym("ret"), vec![], stk, mem, vis, b1)
                    } else {
                        xaire_reify_mem_loop(sym("enter"), head(items), cons(vec![sym("vec-items"), tail(items), None], stk1), mem, vis1, al_wrap((b1 - vlen)))
                    }
                } else {
                    xaire_reify_mem_loop(sym("ret"), v, stk, mem, vis, b1)
                }
            } else if (numberp(hk) && ((hk == 120) || (hk == 152))) {
                let totb = xaire_href_totb(addr, mem);
                if (al_truthy(&(xaire_href_raw_totb_ok_p(totb))) && (al_div((totb - 16), 8) <= b1)) {
                    let fs = xaire_href_raw_struct_fields(mem, addr, 16, totb, (hk == 120), None);
                    xaire_reify_mem_loop(sym("enter"), xaire_mem_load(mem, (addr + 8), "val"), cons(vec![sym("raw-struct"), fs], stk1), mem, vis1, al_wrap((b1 - al_div((totb - 16), 8))))
                } else {
                    xaire_reify_mem_loop(sym("ret"), v, stk, mem, vis, b1)
                }
            } else if (numberp(hk) && (hk == 216)) {
                xaire_reify_mem_loop(sym("ret"), xaire_unwrap_f64(xaire_mem_load(mem, (addr + 8), "f64")), stk, mem, vis, b1)
            } else {
                xaire_reify_mem_loop(sym("ret"), v, stk, mem, vis, b1)
            }
        } else if (htag == 6) {
            let iv = xaire_href_bigint_val(addr, mem);
            xaire_reify_mem_loop(sym("ret"), (if numberp(iv) { iv } else { v }), stk, mem, vis, b1)
        } else {
            xaire_reify_mem_loop(sym("ret"), v, stk, mem, vis, b1)
        }
    }
}

/// Explicit-stack iterative loop materializing AIR-L heap hrefs and arena wrappers with cycle and work-budget bounds.
pub fn xaire_reify_mem_loop(mode: Symbol, v: Val, stk: XaaeAnyList, mem: XaaeMemMap, vis: XaaeGenSet, budget: i64) -> Val {
    if al_eq(mode, sym("enter")) {
        if (budget <= 0) {
            xaire_reify_mem_loop(sym("ret"), v, stk, mem, vis, 0)
        } else if al_truthy(&(xaire_tag_head_p(v, sym("xaire-aobj")))) {
            xaire_reify_mem_loop(sym("enter"), nth(2, v), stk, mem, vis, al_wrap((budget - 1)))
        } else if (al_truthy(&(xaire_tag_head_p(v, sym("xaire-href")))) && (!mem.is_none())) {
            xaire_reify_enter_href(v, stk, mem, vis, budget)
        } else if (pairp(v) && (!al_truthy(&(xaire_raw_p(v)))) && (!al_truthy(&(xaire_special_val_p(v))))) {
            let (elems, tail_2, b2) = xaire_reify_mem_collect_spine(v, mem, None, vis, HashMap::new(), budget);
            if elems.is_none() {
                xaire_reify_mem_loop(sym("ret"), v, stk, mem, vis, b2)
            } else {
                xaire_reify_mem_loop(sym("enter"), head(elems), cons(vec![sym("list-elems"), tail(elems), None, (!tail_2.is_none()), tail_2], stk), mem, vis, b2)
            }
        } else if vecp(v) {
            let items = xaire_vec_to_list(v);
            if items.is_none() {
                xaire_reify_mem_loop(sym("ret"), vec![], stk, mem, vis, al_wrap((budget - 1)))
            } else {
                xaire_reify_mem_loop(sym("enter"), head(items), cons(vec![sym("vec-items"), tail(items), None], stk), mem, vis, al_wrap((budget - 1)))
            }
        } else if mapp(v) {
            let kvs = xaire_map_plain_pairs(v);
            if kvs.is_none() {
                xaire_reify_mem_loop(sym("ret"), HashMap::new(), stk, mem, vis, al_wrap((budget - 1)))
            } else {
                xaire_reify_mem_loop(sym("enter"), head(head(kvs)), cons(vec![sym("map-kvs"), tail(kvs), None, sym("key"), tail(head(kvs)), None], stk), mem, vis, al_wrap((budget - 1)))
            }
        } else {
            xaire_reify_mem_loop(sym("ret"), v, stk, mem, vis, al_wrap((budget - 1)))
        }
    } else if stk.is_none() {
        v
    } else {
        let fr = head(stk);
        let rest = tail(stk);
        let ftag = head(fr);
        if al_eq(ftag, sym("leave-href")) {
            xaire_reify_mem_loop(sym("ret"), v, rest, mem, map_del(vis, nth(1, fr)), budget)
        } else if al_eq(ftag, sym("vec-items")) {
            let rem = nth(1, fr);
            let ndone = cons(v, nth(2, fr));
            if rem.is_none() {
                xaire_reify_mem_loop(sym("ret"), xaire_list_to_vec(reverse(ndone)), rest, mem, vis, budget)
            } else {
                xaire_reify_mem_loop(sym("enter"), head(rem), cons(vec![sym("vec-items"), tail(rem), ndone], rest), mem, vis, budget)
            }
        } else if al_eq(ftag, sym("raw-struct")) {
            xaire_reify_mem_loop(sym("ret"), xaire_list_to_vec(cons(v, nth(1, fr))), rest, mem, vis, budget)
        } else if al_eq(ftag, sym("list-elems")) {
            let rem = nth(1, fr);
            let ndone = cons(v, nth(2, fr));
            let has_tail = nth(3, fr);
            let raw_tail = nth(4, fr);
            if (!rem.is_none()) {
                xaire_reify_mem_loop(sym("enter"), head(rem), cons(vec![sym("list-elems"), tail(rem), ndone, has_tail, raw_tail], rest), mem, vis, budget)
            } else if al_truthy(&(has_tail)) {
                xaire_reify_mem_loop(sym("enter"), raw_tail, cons(vec![sym("list-tail"), ndone], rest), mem, vis, budget)
            } else {
                xaire_reify_mem_loop(sym("ret"), reverse(ndone), rest, mem, vis, budget)
            }
        } else if al_eq(ftag, sym("list-tail")) {
            xaire_reify_mem_loop(sym("ret"), xaire_rt_append_prefix(nth(1, fr), v), rest, mem, vis, budget)
        } else {
            let rem_kvs = nth(1, fr);
            let phase = nth(3, fr);
            let slot = nth(4, fr);
            let rpairs = nth(5, fr);
            if al_eq(phase, sym("key")) {
                xaire_reify_mem_loop(sym("enter"), slot, cons(vec![sym("map-kvs"), rem_kvs, None, sym("val"), v, rpairs], rest), mem, vis, budget)
            } else {
                let np = cons(cons(slot, v), rpairs);
                if rem_kvs.is_none() {
                    xaire_reify_mem_loop(sym("ret"), xaire_map_from_reified(np, HashMap::new()), rest, mem, vis, budget)
                } else {
                    xaire_reify_mem_loop(sym("enter"), head(head(rem_kvs)), cons(vec![sym("map-kvs"), tail(rem_kvs), None, sym("key"), tail(head(rem_kvs)), np], rest), mem, vis, budget)
                }
            }
        }
    }
}

/// Host map of reified (key . value) entries; a key containing NaN gets its own entry with its value kept in the map's
/// registry (as xaire-map-put-key does), so displaying the reified map still shows it.
pub fn xaire_map_from_reified(ps: XaaePairList<Val, Val>, m: XaaeAnyMap) -> XaaeAnyMap {
    if ps.is_none() {
        m
    } else {
        let k = head(head(ps));
        let v = tail(head(ps));
        xaire_map_from_reified(tail(ps), if (k == k) {
            map_put(m, k, v)
        } else {
            map_put(map_put(m, k, xaire_mkv_tag), xaire_nanreg_key(), cons(vec![xaire_mkv_tag, k, v, k], xaire_map_nanreg(m)))
        })
    }
}

/// Converts AIR-L heap hrefs (pairs, vecs, raw structs, boxed f64, BigInt) and arena wrappers into host values iteratively.
pub fn xaire_reify_mem_val(v: Val, mem: XaaeMemMap) -> Val {
    xaire_reify_mem_loop(sym("enter"), v, None, mem, HashMap::new(), 65536)
}

/// Worklist walk: true when a (dereferenced) map key is an AIR-L heap href, or reaches an href, arena wrapper, or
/// internal map-entry box (xaire-mkv / nanreg) through pairs, vectors, structs or maps; such keys need a canonical form
/// because host `equal` would compare their addresses, generations, or internal wrapper boxes.
pub fn xaire_key_canon_loop(wl: XaaeAnyList, top: bool) -> bool {
    if wl.is_none() {
        None
    } else {
        let v = head(wl);
        let rem = tail(wl);
        if al_truthy(&(xaire_tag_head_p(v, sym("xaire-href")))) {
            true
        } else if al_truthy(&(xaire_tag_head_p(v, sym("xaire-aobj")))) {
            if al_truthy(&(top)) {
                xaire_key_canon_loop(cons(nth(2, v), rem), None)
            } else {
                true
            }
        } else if al_truthy(&(xaire_tag_head_p(v, sym("xaire-struct")))) {
            xaire_key_canon_loop(append(nth(2, v), rem), None)
        } else if (al_truthy(&(xaire_mkv_p(v))) || al_truthy(&(xaire_nanreg_key_p(v)))) {
            true
        } else if (pairp(v) && (!al_truthy(&(xaire_raw_p(v)))) && (!al_truthy(&(xaire_special_val_p(v))))) {
            xaire_key_canon_loop(cons(head(v), cons(tail(v), rem)), None)
        } else if vecp(v) {
            xaire_key_canon_loop(append(xaire_vec_to_list(v), rem), None)
        } else if mapp(v) {
            xaire_key_canon_loop(xaire_push_map_wl(map_keys(v), v, rem), None)
        } else {
            xaire_key_canon_loop(rem, None)
        }
    }
}

/// Canonical host map key: a key reaching AIR-L heap hrefs (raw structs, pairs, vecs, boxed f64, BigInt) is reified to a
/// host value, so lookups use the same structural `equal` (and map-keys the same order) as native code and alien-eval
/// instead of the virtual address of one particular copy; other keys are used as-is.
pub fn xaire_map_key(dk: Val, mem: XaaeMemMap) -> Val {
    if ((!mem.is_none()) && al_truthy(&(xaire_key_canon_loop(vec![dk], true)))) {
        xaire_reify_mem_val(dk, mem)
    } else {
        dk
    }
}

/// Unforgeable private tag of a map entry stored under a canonical key: #(tag original-key value), or
/// #(tag original-key value canonical-key) for an entry whose key contains NaN (see xaire-map-put-key).
pub fn xaire_mkv_tag(x: Val) -> Val {
    x
}

/// True when a stored map value is a canonical-key entry box.
pub fn xaire_mkv_p(v: Val) -> bool {
    (vecp(v) && ((v.len() >= 3) && ((v.len() <= 4) && al_eq(al_at(v, 0), xaire_mkv_tag))))
}

/// Stored map value -> program value (unboxing a canonical-key entry).
pub fn xaire_mkv_val(v: Val) -> Val {
    if al_truthy(&(xaire_mkv_p(v))) {
        al_at(v, 2)
    } else {
        v
    }
}

/// Stored map key/value -> the key object the program inserted (raw-struct hrefs stay usable by accessors).
pub fn xaire_mkv_key(k: Val, v: Val) -> Val {
    if al_truthy(&(xaire_mkv_p(v))) {
        al_at(v, 1)
    } else {
        k
    }
}

/// Host key of a map's NaN-key registry: it holds a private host closure, so no program key is ever equal to it.
pub fn xaire_nanreg_key() -> Val {
    vec![xaire_mkv_tag, sym("nanreg")]
}

/// True for the registry key in a host key list.
pub fn xaire_nanreg_key_p(k: Val) -> bool {
    (vecp(k) && ((k.len() == 2) && al_eq(al_at(k, 0), xaire_mkv_tag)))
}

/// The NaN-key entry boxes #(tag original-key value canonical-key) of a host map (nil when it has none).
pub fn xaire_map_nanreg(m: XaaeAnyMap) -> XaaeAnyList {
    al_map_get_or(m, xaire_nanreg_key(), None)
}

/// Insert KEY -> VAL with structural key semantics. A key needing canonicalization is stored under its reified form with
/// the value boxed together with the original key object, so map-keys returns what the program put. A key containing
/// NaN never equals itself, so (exactly as natively) each such put adds an entry that no get/has/del can find; its host
/// entry only orders it among the keys, and its data lives in the map's registry, matched back by xaire-map-entries.
pub fn xaire_map_put_key(m: XaaeAnyMap, k: Val, v: Val, mem: XaaeMemMap) -> XaaeAnyMap {
    let ck = xaire_map_key(k, mem);
    if (!(ck == ck)) {
        map_put(map_put(m, ck, xaire_mkv_tag), xaire_nanreg_key(), cons(vec![xaire_mkv_tag, k, v, ck], xaire_map_nanreg(m)))
    } else if al_eq(ck, k) {
        map_put(m, k, v)
    } else {
        map_put(m, ck, vec![xaire_mkv_tag, k, v])
    }
}

/// Look up KEY with structural key semantics, unboxing canonical-key entries (nil when absent).
pub fn xaire_map_get_key(m: XaaeAnyMap, k: Val, mem: XaaeMemMap) -> Val {
    xaire_mkv_val(m.get(xaire_map_key(k, mem)))
}

/// Number of program entries of a host map (the NaN-key registry is not one).
pub fn xaire_map_count(m: XaaeAnyMap) -> i64 {
    if m.contains_key(xaire_nanreg_key()) {
        (m.len() - 1)
    } else {
        m.len()
    }
}

/// Merge two host maps like map-merge: NaN-key entries never collide, so both registries survive.
pub fn xaire_map_merge(a: XaaeAnyMap, b: XaaeAnyMap) -> XaaeAnyMap {
    let ra = xaire_map_nanreg(a);
    let rb = xaire_map_nanreg(b);
    let m = map_merge(a, b);
    if (ra.is_none() || rb.is_none()) {
        m
    } else {
        map_put(m, xaire_nanreg_key(), append(rb, ra))
    }
}

/// Element-wise equality of two f64-vec or f32-vec values treating two NaNs as equal.
pub fn xaire_fvec_nan_eq_p(a: Val, b: Val, i: i64, n: i64, is_f32: bool) -> bool {
    if (i >= n) {
        true
    } else {
        let x = (if al_truthy(&(is_f32)) { al_vec_ref(a, i) } else { al_vec_ref(a, i) });
        let y = (if al_truthy(&(is_f32)) { al_vec_ref(b, i) } else { al_vec_ref(b, i) });
        if ((al_truthy(&(xaire_f64_nan_p(x))) && al_truthy(&(xaire_f64_nan_p(y)))) || (x == y)) {
            xaire_fvec_nan_eq_p(a, b, (i + 1), n, is_f32)
        } else {
            None
        }
    }
}

/// Structural equality treating two NaNs as equal (worklist of pairs), used to match a NaN host key to its registry box.
pub fn xaire_nan_equal_wl(wl: XaaePairList<Val, Val>) -> bool {
    if wl.is_none() {
        true
    } else {
        let a = head(head(wl));
        let b = tail(head(wl));
        let rem = tail(wl);
        if (f64p(a) && f64p(b)) {
            if ((al_truthy(&(xaire_f64_nan_p(a))) && al_truthy(&(xaire_f64_nan_p(b)))) || (a == b)) {
                xaire_nan_equal_wl(rem)
            } else {
                None
            }
        } else if (pairp(a) && pairp(b)) {
            xaire_nan_equal_wl(cons(cons(head(a), head(b)), cons(cons(tail(a), tail(b)), rem)))
        } else if (vecp(a) && vecp(b)) {
            if (a.len() == b.len()) {
                xaire_nan_equal_wl(xaire_push_zip_wl(xaire_vec_to_list(a), xaire_vec_to_list(b), rem))
            } else {
                None
            }
        } else if (mapp(a) && mapp(b)) {
            if (xaire_map_count(a) == xaire_map_count(b)) {
                xaire_nan_equal_wl(xaire_push_zip_wl(xaire_map_plain_pairs(a), xaire_map_plain_pairs(b), rem))
            } else {
                None
            }
        } else if (f64_vecp(a) && f64_vecp(b)) {
            if ((a.len() == b.len()) && al_truthy(&(xaire_fvec_nan_eq_p(a, b, 0, a.len(), None)))) {
                xaire_nan_equal_wl(rem)
            } else {
                None
            }
        } else if (f32_vecp(a) && f32_vecp(b)) {
            if ((a.len() == b.len()) && al_truthy(&(xaire_fvec_nan_eq_p(a, b, 0, a.len(), true)))) {
                xaire_nan_equal_wl(rem)
            } else {
                None
            }
        } else if (a == b) {
            xaire_nan_equal_wl(rem)
        } else {
            None
        }
    }
}

/// Remove and return the first registry box whose canonical key matches CK up to NaN: (values box rest-of-registry).
pub fn xaire_nanreg_take(reg: XaaeAnyList, ck: Val, acc: XaaeAnyList) -> Val {
    if reg.is_none() {
        (None, reverse(acc))
    } else if al_truthy(&(xaire_nan_equal_wl(vec![cons(al_at(head(reg), 3), ck)]))) {
        (head(reg), append(reverse(acc), tail(reg)))
    } else {
        xaire_nanreg_take(tail(reg), ck, cons(head(reg), acc))
    }
}

/// (host-key . stored-value) entries of a host map in its (canonical, native-matching) key order, without the registry;
/// each NaN key takes one matching registry box (entries with equal-up-to-NaN keys are indistinguishable natively).
pub fn xaire_map_entries_loop(ks: XaaeAnyList, m: XaaeAnyMap, reg: XaaeAnyList, acc: XaaePairList<Val, Val>) -> XaaePairList<Val, Val> {
    if ks.is_none() {
        reverse(acc)
    } else if al_truthy(&(xaire_nanreg_key_p(head(ks)))) {
        xaire_map_entries_loop(tail(ks), m, reg, acc)
    } else if (head(ks) == head(ks)) {
        xaire_map_entries_loop(tail(ks), m, reg, cons(cons(head(ks), m.get(head(ks))), acc))
    } else {
        let (box_, reg1) = xaire_nanreg_take(reg, head(ks), None);
        xaire_map_entries_loop(tail(ks), m, reg1, cons(cons(head(ks), box_), acc))
    }
}

/// All program entries of a host map as (host-key . stored-value), in key order.
pub fn xaire_map_entries(m: XaaeAnyMap) -> XaaePairList<Val, Val> {
    xaire_map_entries_loop(map_keys(m), m, xaire_map_nanreg(m), None)
}

/// Original key objects of a host map in its (canonical, native-matching) key order.
pub fn xaire_map_orig_keys(m: XaaeAnyMap) -> XaaeAnyList {
    xaire_entries_orig_keys(xaire_map_entries(m), None)
}

/// Original key objects of host-map entries.
pub fn xaire_entries_orig_keys(es: XaaePairList<Val, Val>, acc: XaaeAnyList) -> XaaeAnyList {
    if es.is_none() {
        reverse(acc)
    } else {
        xaire_entries_orig_keys(tail(es), cons(xaire_mkv_key(head(head(es)), tail(head(es))), acc))
    }
}

/// True when any stored value of the map is a canonical-key entry box.
pub fn xaire_map_has_mkv_p(ks: XaaeAnyList, m: XaaeAnyMap) -> bool {
    if ks.is_none() {
        None
    } else if al_truthy(&(xaire_mkv_p(m.get(head(ks))))) {
        true
    } else {
        xaire_map_has_mkv_p(tail(ks), m)
    }
}

/// Rebuild a host map with canonical-key entry boxes replaced by their values and no registry (for printing, equality
/// and reification, where the canonical key prints and compares exactly like the original object).
pub fn xaire_map_plain(m: XaaeAnyMap) -> XaaeAnyMap {
    if ((!m.contains_key(xaire_nanreg_key())) &&
        (!(al_truthy(&(xaire_map_has_mkv_p(map_keys(m), m)))))) {
        m
    } else {
        xaire_plain_from_entries(xaire_map_entries(m), HashMap::new())
    }
}

/// Host map of (host-key -> program-value) from entries (a NaN key is re-added as its own entry, as natively).
pub fn xaire_plain_from_entries(es: XaaePairList<Val, Val>, acc: XaaeAnyMap) -> XaaeAnyMap {
    if es.is_none() {
        acc
    } else {
        xaire_plain_from_entries(tail(es), map_put(acc, head(head(es)), xaire_mkv_val(tail(head(es)))))
    }
}

/// (canonical-key . program-value) pairs of a host map in key order, unboxing canonical-key entries.
pub fn xaire_map_plain_pairs(m: XaaeAnyMap) -> XaaePairList<Val, Val> {
    xaire_entries_plain_pairs(xaire_map_entries(m), None)
}

/// (host-key . program-value) pairs of host-map entries.
pub fn xaire_entries_plain_pairs(es: XaaePairList<Val, Val>, acc: XaaePairList<Val, Val>) -> XaaePairList<Val, Val> {
    if es.is_none() {
        reverse(acc)
    } else {
        xaire_entries_plain_pairs(tail(es), cons(cons(head(head(es)), xaire_mkv_val(tail(head(es)))), acc))
    }
}

/// Reifies a list of return values from virtual memory before finalizing interpreter output.
pub fn xaire_reify_mem_list(vals: XaaeAnyList, mem: XaaeMemMap, dgen: XaaeGenSet, acc: XaaeAnyList) -> XaaeAnyList {
    if vals.is_none() {
        reverse(acc)
    } else {
        xaire_reify_mem_list(tail(vals), mem, dgen, cons(xaire_reify_mem_val(head(vals), mem), acc))
    }
}

/// Compares raw f64 or i64 payload words of two raw-struct heap objects word-by-word.
pub fn xaire_href_raw_payload_eq(a1: Val, a2: Val, off: i64, totb: i64, is_f64: bool, mem: XaaeMemMap) -> bool {
    if (off >= totb) {
        true
    } else if al_truthy(&(is_f64)) {
        let f1 = xaire_unwrap_f64(xaire_mem_load(mem, (a1 + off), "f64"));
        let f2 = xaire_unwrap_f64(xaire_mem_load(mem, (a2 + off), "f64"));
        if (f64p(f1) && f64p(f2) && (f1 == f2)) {
            xaire_href_raw_payload_eq(a1, a2, (off + 8), totb, is_f64, mem)
        } else {
            None
        }
    } else {
        let i1 = xaire_unwrap_int(xaire_mem_load(mem, (a1 + off), "i64"));
        let i2 = xaire_unwrap_int(xaire_mem_load(mem, (a2 + off), "i64"));
        if (numberp(i1) && numberp(i2) && (i1 == i2)) {
            xaire_href_raw_payload_eq(a1, a2, (off + 8), totb, is_f64, mem)
        } else {
            None
        }
    }
}

/// Pushes element pairs of two heap-allocated vec hrefs onto the structural-equality worklist.
pub fn xaire_href_vec_push_wl(a1: Val, a2: Val, i: i64, n: i64, wl: XaaePairList<Val, Val>, mem: XaaeMemMap) -> XaaePairList<Val, Val> {
    if (i >= n) {
        wl
    } else {
        let e1 = xaire_mem_load(mem, (a1 + 16 + (i * 8)), "val");
        let e2 = xaire_mem_load(mem, (a2 + 16 + (i * 8)), "val");
        xaire_href_vec_push_wl(a1, a2, (i + 1), n, cons(cons(e1, e2), wl), mem)
    }
}

/// Compares raw-f64/raw-i64 heap struct payload fields against a host vector's boxed elements.
pub fn xaire_href_raw_vs_vec_eq(a1: Val, v2: XaaeAnyVec, i: i64, k: i64, is_f64: bool, dead_gens: XaaeGenSet, mem: XaaeMemMap) -> Val {
    if (i > k) {
        (true, true)
    } else {
        let (ok2, el2) = xaire_deref_mem(al_vec_ref(v2, i), dead_gens, mem);
        if ok2.is_none() {
            (None, el2)
        } else if al_truthy(&(is_f64)) {
            let f1 = xaire_unwrap_f64(xaire_mem_load(mem, (a1 + 8 + (i * 8)), "f64"));
            let f2 = xaire_unwrap_f64(el2);
            if (f64p(f1) && f64p(f2) && (f1 == f2)) {
                xaire_href_raw_vs_vec_eq(a1, v2, (i + 1), k, is_f64, dead_gens, mem)
            } else {
                (true, None)
            }
        } else {
            let i1 = xaire_unwrap_int(xaire_mem_load(mem, (a1 + 8 + (i * 8)), "i64"));
            let i2 = xaire_unwrap_strict_int(el2);
            if (numberp(i1) && numberp(i2) && (i1 == i2)) {
                xaire_href_raw_vs_vec_eq(a1, v2, (i + 1), k, is_f64, dead_gens, mem)
            } else {
                (true, None)
            }
        }
    }
}

/// Tail-recursive structural equality across host values and heap hrefs with cycle/step budget and forged-header caps.
// local
fn xaire_deep_equal_wl_step(wl: XaaePairList<Val, Val>, dead_gens: XaaeGenSet, mem: XaaeMemMap, budget: i64) -> Val {
    if wl.is_none() {
        (true, true)
    } else if (budget <= 0) {
        (None, vec![sym("trap"), "fuel", "equal step or cycle limit exceeded"])
    } else {
        let pr = head(wl);
        let rem = tail(wl);
        let b1 = al_wrap((budget - 1));
        let (ok1, dx) = xaire_deref_mem(head(pr), dead_gens, mem);
        if ok1.is_none() {
            (None, dx)
        } else {
            let (ok2, dy) = xaire_deref_mem(tail(pr), dead_gens, mem);
            if ok2.is_none() {
                (None, dy)
            } else if (al_truthy(&(xaire_tag_head_p(dx, sym("xaire-clo")))) &&
                al_truthy(&(xaire_tag_head_p(dy, sym("xaire-clo"))))) {
                if al_eq(dx, dy) {
                    xaire_deep_equal_wl_step(rem, dead_gens, mem, b1)
                } else {
                    (true, None)
                }
            } else if (al_truthy(&(xaire_tag_head_p(dx, sym("xaire-clo")))) ||
                al_truthy(&(xaire_tag_head_p(dy, sym("xaire-clo"))))) {
                (true, None)
            } else if (al_truthy(&(xaire_tag_head_p(dx, sym("xaire-fut")))) &&
                al_truthy(&(xaire_tag_head_p(dy, sym("xaire-fut"))))) {
                if al_eq(dx, dy) {
                    xaire_deep_equal_wl_step(rem, dead_gens, mem, b1)
                } else {
                    (true, None)
                }
            } else if (al_truthy(&(xaire_tag_head_p(dx, sym("xaire-fut")))) ||
                al_truthy(&(xaire_tag_head_p(dy, sym("xaire-fut"))))) {
                (true, None)
            } else if (al_truthy(&(xaire_tag_head_p(dx, sym("xaire-href")))) &&
                al_truthy(&(xaire_tag_head_p(dy, sym("xaire-href"))))) {
                if ((nth(1, dx) == nth(1, dy)) &&
                    (nth(2, dx) == nth(2, dy)) &&
                    (!((nth(2, dx) == 5) && (!mem.is_none()) && (xaire_href_hdr_kind(nth(1, dx), mem) == 120)))) {
                    xaire_deep_equal_wl_step(rem, dead_gens, mem, b1)
                } else if ((nth(2, dx) == 5) && (nth(2, dy) == 5) && (!mem.is_none())) {
                    let a1 = nth(1, dx);
                    let a2 = nth(1, dy);
                    let hk1 = xaire_href_hdr_kind(a1, mem);
                    let hk2 = xaire_href_hdr_kind(a2, mem);
                    let tb1 = xaire_href_totb(a1, mem);
                    let tb2 = xaire_href_totb(a2, mem);
                    if (numberp(hk1) &&
                        numberp(hk2) &&
                        (hk1 == hk2) &&
                        ((hk1 == 120) || (hk1 == 152)) &&
                        (tb1 == tb2) &&
                        al_truthy(&(xaire_href_raw_totb_ok_p(tb1)))) {
                        if al_truthy(&(xaire_href_raw_payload_eq(a1, a2, 16, tb1, (hk1 == 120), mem))) {
                            let t1 = xaire_mem_load(mem, (a1 + 8), "val");
                            let t2 = xaire_mem_load(mem, (a2 + 8), "val");
                            xaire_deep_equal_wl_step(cons(cons(t1, t2), rem), dead_gens, mem, b1)
                        } else {
                            (true, None)
                        }
                    } else if (numberp(hk1) && numberp(hk2) && (hk1 == 104) && (hk2 == 104)) {
                        let n1 = xaire_unwrap_int(xaire_mem_load(mem, (a1 + 8), "i64"));
                        let n2 = xaire_unwrap_int(xaire_mem_load(mem, (a2 + 8), "i64"));
                        if (al_truthy(&(xaire_href_vec_len_ok_p(a1, n1, mem))) &&
                            al_truthy(&(xaire_href_vec_len_ok_p(a2, n2, mem))) &&
                            (n1 == n2)) {
                            xaire_deep_equal_wl_step(xaire_href_vec_push_wl(a1, a2, 0, n1, rem, mem), dead_gens, mem, b1)
                        } else {
                            (true, None)
                        }
                    } else {
                        (true, None)
                    }
                } else {
                    (true, None)
                }
            } else if (((al_truthy(&(xaire_tag_head_p(dx, sym("xaire-href")))) && (nth(2, dx) == 5) && vecp(dy)) ||
                    (al_truthy(&(xaire_tag_head_p(dy, sym("xaire-href")))) && (nth(2, dy) == 5) && vecp(dx))) &&
                (!mem.is_none())) {
                let hv = (if al_truthy(&(xaire_tag_head_p(dx, sym("xaire-href")))) { dx } else { dy });
                let vv = (if al_truthy(&(xaire_tag_head_p(dx, sym("xaire-href")))) { dy } else { dx });
                let a1 = nth(1, hv);
                let hk = xaire_href_hdr_kind(a1, mem);
                let tb = xaire_href_totb(a1, mem);
                if (numberp(hk) &&
                    ((hk == 120) || (hk == 152)) &&
                    al_truthy(&(xaire_href_raw_totb_ok_p(tb))) &&
                    (vv.len() == al_div((tb - 8), 8))) {
                    let k = al_div((tb - 16), 8);
                    let (okc, eqp) = xaire_href_raw_vs_vec_eq(a1, vv, 1, k, (hk == 120), dead_gens, mem);
                    if okc.is_none() {
                        (None, eqp)
                    } else if eqp.is_none() {
                        (true, None)
                    } else {
                        let t1 = xaire_mem_load(mem, (a1 + 8), "val");
                        xaire_deep_equal_wl_step(cons(cons(t1, vv[0]), rem), dead_gens, mem, b1)
                    }
                } else {
                    (true, None)
                }
            } else if (al_truthy(&(xaire_tag_head_p(dx, sym("xaire-struct")))) &&
                al_truthy(&(xaire_tag_head_p(dy, sym("xaire-struct"))))) {
                let fx = nth(2, dx);
                let fy = nth(2, dy);
                if ((nth(1, dx) == nth(1, dy)) && (xaire_list_len(fx) == xaire_list_len(fy))) {
                    xaire_deep_equal_wl_step(xaire_push_zip_wl(fx, fy, rem), dead_gens, mem, b1)
                } else {
                    (true, None)
                }
            } else if (pairp(dx) &&
                (!al_truthy(&(xaire_raw_p(dx)))) &&
                (!al_truthy(&(xaire_special_val_p(dx)))) &&
                pairp(dy) &&
                (!al_truthy(&(xaire_raw_p(dy)))) &&
                (!al_truthy(&(xaire_special_val_p(dy))))) {
                xaire_deep_equal_wl_step(cons(cons(head(dx), head(dy)), cons(cons(tail(dx), tail(dy)), rem)), dead_gens, mem, b1)
            } else if (vecp(dx) && vecp(dy)) {
                if (dx.len() == dy.len()) {
                    xaire_deep_equal_wl_step(xaire_push_zip_wl(xaire_vec_to_list(dx), xaire_vec_to_list(dy), rem), dead_gens, mem, b1)
                } else {
                    (true, None)
                }
            } else if (mapp(dx) && mapp(dy)) {
                if (!(xaire_map_count(dx) == xaire_map_count(dy))) {
                    (true, None)
                } else {
                    let (okm, nwl) = xaire_push_map_cmp_wl(map_keys(xaire_map_plain(dx)), xaire_map_plain(dx), xaire_map_plain(dy), rem);
                    if okm.is_none() {
                        (true, None)
                    } else {
                        xaire_deep_equal_wl_step(nwl, dead_gens, mem, b1)
                    }
                }
            } else if (dx == dy) {
                xaire_deep_equal_wl_step(rem, dead_gens, mem, b1)
            } else {
                (true, None)
            }
        }
    }
}

/// Tail-recursive structural equality across host values and heap hrefs, checking dead arenas and comparing closures by eq.
pub fn xaire_deep_equal_wl(wl: XaaePairList<Val, Val>, dead_gens: XaaeGenSet, mem: XaaeMemMap) -> Val {
    xaire_deep_equal_wl_step(wl, dead_gens, mem, 262144)
}

/// Computes proper-list length while dereferencing each cons link against dead-arena generations.
pub fn xaire_list_len_deref(xs: Val, dead_gens: XaaeGenSet, n: i64) -> Val {
    let (ok, dv) = xaire_deref(xs, dead_gens);
    if ok.is_none() {
        (None, dv)
    } else if dv.is_none() {
        (true, n)
    } else if (pairp(dv) && (!al_truthy(&(xaire_raw_p(dv)))) && (!al_truthy(&(xaire_special_val_p(dv))))) {
        xaire_list_len_deref(tail(dv), dead_gens, al_wrap((n + 1)))
    } else {
        (true, None)
    }
}

/// Cycle-guarded helper computing runtime list length across host pairs and tag-1 heap pair hrefs.
// local
fn xaire_rt_list_length_vis(xs: Val, dead_gens: XaaeGenSet, mem: XaaeMemMap, n: i64, vis: XaaeGenSet) -> Val {
    let (ok, dv) = xaire_deref(xs, dead_gens);
    if ok.is_none() {
        (None, dv)
    } else if (al_truthy(&(xaire_tag_head_p(dv, sym("xaire-href")))) && (nth(2, dv) == 1)) {
        let addr = nth(1, dv);
        if vis.contains_key(addr) {
            (None, vec![sym("trap"), "fuel", "cyclic heap list in length"])
        } else {
            xaire_rt_list_length_vis(xaire_mem_load(mem, (addr + 16), "val"), dead_gens, mem, al_wrap((n + 1)), map_put(vis, addr, true))
        }
    } else if (pairp(dv) && (!al_truthy(&(xaire_raw_p(dv)))) && (!al_truthy(&(xaire_special_val_p(dv))))) {
        xaire_rt_list_length_vis(tail(dv), dead_gens, mem, al_wrap((n + 1)), vis)
    } else {
        (true, vec![n])
    }
}

/// Computes runtime list length across both host cons lists and tag-1 heap pair hrefs for rt_b_length.
pub fn xaire_rt_list_length(xs: Val, dead_gens: XaaeGenSet, mem: XaaeMemMap, n: i64) -> Val {
    xaire_rt_list_length_vis(xs, dead_gens, mem, n, HashMap::new())
}

/// Cycle-guarded helper reversing a list (host pairs or tag-1 hrefs) onto a tail while checking arena liveness.
// local
fn xaire_rev_append_deref_vis(xs: Val, tail_2: XaaeAnyList, dead_gens: XaaeGenSet, mem: XaaeMemMap, vis: XaaeGenSet) -> Val {
    let (ok0, dv0) = xaire_deref(xs, dead_gens);
    if ok0.is_none() {
        (None, dv0)
    } else if (al_truthy(&(xaire_tag_head_p(dv0, sym("xaire-href")))) &&
        (nth(2, dv0) == 1) &&
        (!mem.is_none())) {
        let addr = nth(1, dv0);
        if vis.contains_key(addr) {
            (None, vec![sym("trap"), "fuel", "cyclic heap list in h.rev.reuse"])
        } else {
            xaire_rev_append_deref_vis(xaire_mem_load(mem, (addr + 16), "val"), cons(xaire_mem_load(mem, (addr + 8), "val"), tail_2), dead_gens, mem, map_put(vis, addr, true))
        }
    } else if dv0.is_none() {
        (true, tail_2)
    } else if (pairp(dv0) && (!al_truthy(&(xaire_raw_p(dv0)))) && (!al_truthy(&(xaire_special_val_p(dv0))))) {
        xaire_rev_append_deref_vis(tail(dv0), cons(head(dv0), tail_2), dead_gens, mem, vis)
    } else {
        (None, vec![sym("trap"), "type", "h.rev.reuse expects proper list"])
    }
}

/// Reverses a list (host pairs or tag-1 hrefs) onto a tail while checking arena liveness; traps on improper lists.
pub fn xaire_rev_append_deref(xs: Val, tail_2: XaaeAnyList, dead_gens: XaaeGenSet, mem: XaaeMemMap) -> Val {
    xaire_rev_append_deref_vis(xs, tail_2, dead_gens, mem, HashMap::new())
}

/// Marks every 8-byte aligned word of a heap allocation with its owning arena generation for UAF checks.
pub fn xaire_record_alloc_gen(agen: XaaeIntMap, base: Val, off: i64, limit: i64, gen: i64) -> XaaeIntMap {
    if (off >= limit) {
        agen
    } else {
        xaire_record_alloc_gen(map_put(agen, (base + off), gen), base, (off + 8), limit, gen)
    }
}

/// Tail-recursive explicit-stack evacuator for h.arena.exit and h.catch-ret.
/// evst = (list mem hp agen asize)
pub fn xaire_evac_href_step(src_addr: Val, dst_base: Val, off: i64, limit: i64, tag: i64, stk: XaaeAnyList, dead_gens: XaaeGenSet, outer_gen: i64, evst: XaaeAnyList) -> Val {
    if (off >= limit) {
        xaire_evac_finish(xaire_mk_href(dst_base, tag), stk, dead_gens, outer_gen, evst)
    } else {
        let mem = nth(0, evst);
        let sw = mem.get((src_addr + off));
        if al_truthy(&(xaire_tag_head_p(sw, sym("wval")))) {
            xaire_evac_push(nth(1, sw), cons(vec![sym("ev-href-slot"), src_addr, dst_base, off, limit, tag], stk), dead_gens, outer_gen, evst)
        } else if sw.is_none() {
            xaire_evac_href_step(src_addr, dst_base, (off + 8), limit, tag, stk, dead_gens, outer_gen, evst)
        } else {
            let nm = map_put(mem, (dst_base + off), sw);
            xaire_evac_href_step(src_addr, dst_base, (off + 8), limit, tag, stk, dead_gens, outer_gen, vec![nm, nth(1, evst), nth(2, evst), nth(3, evst)])
        }
    }
}

/// Unwinds explicit evacuation continuation frames, rebuilding copied values in the surviving outer generation.
pub fn xaire_evac_finish(val: Val, stk: XaaeAnyList, dead_gens: XaaeGenSet, outer_gen: i64, evst: XaaeAnyList) -> Val {
    if stk.is_none() {
        (true, cons(val, evst))
    } else {
        let fr = head(stk);
        let rem = tail(stk);
        let tag = nth(0, fr);
        if al_eq(tag, sym("ev-aobj")) {
            let og = nth(1, fr);
            xaire_evac_finish((if (og == 0) { val } else { xaire_mk_aobj(og, val) }), rem, dead_gens, outer_gen, evst)
        } else if al_eq(tag, sym("ev-href-slot")) {
            let src_addr = nth(1, fr);
            let dst_base = nth(2, fr);
            let off = nth(3, fr);
            let limit = nth(4, fr);
            let htag = nth(5, fr);
            let nm = map_put(nth(0, evst), (dst_base + off), vec![sym("wval"), val]);
            let nev = vec![nm, nth(1, evst), nth(2, evst), nth(3, evst)];
            xaire_evac_href_step(src_addr, dst_base, (off + 8), limit, htag, rem, dead_gens, outer_gen, nev)
        } else if al_eq(tag, sym("ev-cons-l")) {
            xaire_evac_push(nth(2, fr), cons(vec![sym("ev-cons-r"), nth(1, fr), val], rem), dead_gens, outer_gen, evst)
        } else if al_eq(tag, sym("ev-cons-r")) {
            let p = cons(nth(2, fr), val);
            xaire_evac_finish(p, rem, dead_gens, outer_gen, evst)
        } else if al_eq(tag, sym("ev-vec")) {
            let done = cons(val, nth(2, fr));
            let todo = nth(3, fr);
            if todo.is_none() {
                xaire_evac_finish(xaire_list_to_vec(reverse(done)), rem, dead_gens, outer_gen, evst)
            } else {
                xaire_evac_push(head(todo), cons(vec![sym("ev-vec"), nth(1, fr), done, tail(todo)], rem), dead_gens, outer_gen, evst)
            }
        } else if al_eq(tag, sym("ev-struct")) {
            let done = cons(val, nth(3, fr));
            let todo = nth(4, fr);
            if todo.is_none() {
                xaire_evac_finish(xaire_mk_struct(nth(2, fr), reverse(done)), rem, dead_gens, outer_gen, evst)
            } else {
                xaire_evac_push(head(todo), cons(vec![sym("ev-struct"), nth(1, fr), nth(2, fr), done, tail(todo)], rem), dead_gens, outer_gen, evst)
            }
        } else if al_eq(tag, sym("ev-clo")) {
            let done = cons(val, nth(3, fr));
            let todo = nth(4, fr);
            if todo.is_none() {
                let nclo = if al_truthy(&(nth(1, fr))) {
                    vec![sym("xaire-clo"), nth(2, fr), reverse(done), sym("builtin")]
                } else {
                    xaire_mk_clo(nth(2, fr), reverse(done))
                };
                xaire_evac_finish(nclo, rem, dead_gens, outer_gen, evst)
            } else {
                xaire_evac_push(head(todo), cons(vec![sym("ev-clo"), nth(1, fr), nth(2, fr), done, tail(todo)], rem), dead_gens, outer_gen, evst)
            }
        } else if al_eq(tag, sym("ev-fut")) {
            xaire_evac_finish(xaire_mk_fut(val), rem, dead_gens, outer_gen, evst)
        } else if al_eq(tag, sym("ev-map-k")) {
            let cur_pair = nth(1, fr);
            xaire_evac_push(tail(cur_pair), cons(vec![sym("ev-map-v"), val, nth(2, fr), nth(3, fr)], rem), dead_gens, outer_gen, evst)
        } else if al_eq(tag, sym("ev-map-v")) {
            let done = cons(cons(nth(1, fr), val), nth(3, fr));
            let todo = nth(2, fr);
            if todo.is_none() {
                xaire_evac_finish(map_from_pairs(reverse(done)), rem, dead_gens, outer_gen, evst)
            } else {
                xaire_evac_push(head(head(todo)), cons(vec![sym("ev-map-k"), head(todo), tail(todo), done], rem), dead_gens, outer_gen, evst)
            }
        } else {
            xaire_evac_finish(val, rem, dead_gens, outer_gen, evst)
        }
    }
}

/// Extracts a map's entries into an explicit (key . val) list for tail-recursive evacuation and formatting.
pub fn xaire_evac_map_pairs<Kt, Vt>(ks: Vec<Kt>, m: HashMap<Kt, Vt>, acc: XaaePairList<Kt, Vt>) -> XaaePairList<Kt, Vt> {
    if ks.is_none() {
        reverse(acc)
    } else {
        let k = head(ks);
        xaire_evac_map_pairs(tail(ks), m, cons(cons(k, m.get(k)), acc))
    }
}

/// Inspects a value during arena evacuation, deep-copying younger-generation aobj/href allocations into outer-gen.
pub fn xaire_evac_push(v: Val, stk: XaaeAnyList, dead_gens: XaaeGenSet, outer_gen: i64, evst: XaaeAnyList) -> Val {
    if al_truthy(&(xaire_tag_head_p(v, sym("xaire-aobj")))) {
        let gen = nth(1, v);
        let pl = nth(2, v);
        if dead_gens.contains_key(gen) {
            (None, vec![
                sym("trap"),
                "arena-use-after-free",
                concat("evacuate dead arena generation ", gen.to_string())
            ])
        } else if (gen > outer_gen) {
            xaire_evac_push(pl, cons(vec![sym("ev-aobj"), outer_gen], stk), dead_gens, outer_gen, evst)
        } else {
            xaire_evac_finish(v, stk, dead_gens, outer_gen, evst)
        }
    } else if al_truthy(&(xaire_raw_p(v))) {
        xaire_evac_finish(v, stk, dead_gens, outer_gen, evst)
    } else if al_truthy(&(xaire_tag_head_p(v, sym("xaire-href")))) {
        let addr = nth(1, v);
        let htag = nth(2, v);
        let agen = nth(2, evst);
        let g = agen.get(addr);
        if (numberp(g) && dead_gens.contains_key(g)) {
            (None, vec![sym("trap"), "arena-use-after-free", concat("evacuate dead arena href 0x", xaire_to_hex(addr))])
        } else if (numberp(g) && (g > outer_gen)) {
            let asize = nth(3, evst);
            let asz = al_map_get_or(asize, addr, 8);
            let hp = nth(1, evst);
            let nhp = (hp + asz);
            let agen1 = (if (outer_gen > 0) { xaire_record_alloc_gen(agen, hp, 0, asz, outer_gen) } else { agen });
            let __th_1 = asz;
            let __th_2 = map_put(asize, hp, __th_1);
            let __th_3 = vec![nth(0, evst), nhp, agen1, __th_2];
            xaire_evac_href_step(addr, hp, 0, asz, htag, stk, dead_gens, outer_gen, __th_3)
        } else {
            xaire_evac_finish(v, stk, dead_gens, outer_gen, evst)
        }
    } else if al_truthy(&(xaire_tag_head_p(v, sym("xaire-clo")))) {
        let caps = nth(2, v);
        let is_bclo = (pairp(tail(tail(tail(v)))) && al_eq(nth(3, v), sym("builtin")));
        if caps.is_none() {
            xaire_evac_finish(v, stk, dead_gens, outer_gen, evst)
        } else {
            xaire_evac_push(head(caps), cons(vec![sym("ev-clo"), is_bclo, nth(1, v), None, tail(caps)], stk), dead_gens, outer_gen, evst)
        }
    } else if al_truthy(&(xaire_tag_head_p(v, sym("xaire-fut")))) {
        xaire_evac_push(nth(1, v), cons(vec![sym("ev-fut")], stk), dead_gens, outer_gen, evst)
    } else if al_truthy(&(xaire_tag_head_p(v, sym("xaire-struct")))) {
        let fs = nth(2, v);
        if fs.is_none() {
            xaire_evac_finish(v, stk, dead_gens, outer_gen, evst)
        } else {
            xaire_evac_push(head(fs), cons(vec![sym("ev-struct"), 0, nth(1, v), None, tail(fs)], stk), dead_gens, outer_gen, evst)
        }
    } else if pairp(v) {
        xaire_evac_push(head(v), cons(vec![sym("ev-cons-l"), 0, tail(v)], stk), dead_gens, outer_gen, evst)
    } else if vecp(v) {
        let xs = xaire_vec_to_list(v);
        if xs.is_none() {
            xaire_evac_finish(v, stk, dead_gens, outer_gen, evst)
        } else {
            xaire_evac_push(head(xs), cons(vec![sym("ev-vec"), 0, None, tail(xs)], stk), dead_gens, outer_gen, evst)
        }
    } else if mapp(v) {
        let ks = map_keys(v);
        if ks.is_none() {
            xaire_evac_finish(v, stk, dead_gens, outer_gen, evst)
        } else {
            let kvs = xaire_evac_map_pairs(ks, v, None);
            xaire_evac_push(head(head(kvs)), cons(vec![sym("ev-map-k"), head(kvs), tail(kvs), None], stk), dead_gens, outer_gen, evst)
        }
    } else {
        xaire_evac_finish(v, stk, dead_gens, outer_gen, evst)
    }
}

/// Evacuates a list of escaping values (from h.arena.exit or h.catch-ret) out of dying arena generations.
pub fn xaire_evacuate_list(vals: XaaeAnyList, dead_gens: XaaeGenSet, outer_gen: i64, evst: XaaeAnyList, acc: XaaeAnyList) -> Val {
    if vals.is_none() {
        (true, cons(reverse(acc), evst))
    } else {
        let (ok, res) = xaire_evac_push(head(vals), None, dead_gens, outer_gen, evst);
        if ok.is_none() {
            (None, res)
        } else {
            xaire_evacuate_list(tail(vals), dead_gens, outer_gen, tail(res), cons(head(res), acc))
        }
    }
}

/// Canonical formatter (tail-recursive explicit stack)
/// Formats a host f64 using canonical lowercase nan, inf, and -inf spellings for non-finite values.
pub fn xaire_fmt_f64(x: f64) -> String {
    if al_truthy(&(xaire_f64_nan_p(x))) {
        "nan"
    } else if (x == xaire_f64_inf()) {
        "inf"
    } else if (x == xaire_f64_ninf()) {
        "-inf"
    } else {
        f64_to_str(x)
    }
}

/// Joins a list of strings with a separator string using tail-recursive accumulation.
pub fn xaire_fmt_list_join(xs: XaaeStrList, sep: String, acc: XaaeStrList) -> String {
    if xs.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let nxt = tail(xs);
        if nxt.is_none() {
            bytes_concat(reverse(cons(head(xs), acc)))
        } else {
            xaire_fmt_list_join(nxt, sep, cons(sep, cons(head(xs), acc)))
        }
    }
}

/// Schedules reversed map key:value entries onto the explicit formatter stack.
pub fn xaire_push_map_fmt_rev(rkvs: XaaePairList<Val, Val>, stk: XaaeFmtStk) -> XaaeFmtStk {
    if rkvs.is_none() {
        stk
    } else {
        let kv = head(rkvs);
        let nxt = tail(rkvs);
        let s1 = cons(cons(1, head(kv)), cons(cons(0, ":"), cons(cons(1, tail(kv)), stk)));
        if nxt.is_none() {
            s1
        } else {
            xaire_push_map_fmt_rev(nxt, cons(cons(0, " "), s1))
        }
    }
}

/// Decodes raw f64/f32 bit lanes of a SIMD vector into printable floats before formatting.
pub fn xaire_fmt_vec_elems(ety: String, elems: XaaeAnyList, acc: XaaeAnyList) -> XaaeAnyList {
    if elems.is_none() {
        reverse(acc)
    } else {
        let el = head(elems);
        xaire_fmt_vec_elems(ety, tail(elems), cons(
            (if (ety == "f64") { xaire_bits_to_f64(el) } else { (if (ety == "f32") { xaire_bits32_to_f64(el) } else { el }) }),
            acc
        ))
    }
}

/// Tail-recursive explicit-stack value printer handling raw AIR values, hrefs, closures, structs, lists, vecs, and maps.
pub fn xaire_fmt_loop(stk: XaaeFmtStk, out: XaaeStrList) -> String {
    if stk.is_none() {
        bytes_concat(reverse(out))
    } else {
        let top = head(stk);
        let rem = tail(stk);
        let tag = head(top);
        let item = tail(top);
        if (tag == 0) {
            xaire_fmt_loop(rem, cons(item, out))
        } else if al_truthy(&(xaire_tag_head_p(item, sym("xaire-aobj")))) {
            xaire_fmt_loop(cons(cons(1, nth(2, item)), rem), out)
        } else if al_truthy(&(xaire_tag_head_p(item, sym("xaire-i64")))) {
            xaire_fmt_loop(rem, cons((nth(1, item)).to_string(), out))
        } else if al_truthy(&(xaire_tag_head_p(item, sym("xaire-f64")))) {
            xaire_fmt_loop(rem, cons(xaire_fmt_f64(nth(1, item)), out))
        } else if al_truthy(&(xaire_tag_head_p(item, sym("xaire-b1")))) {
            xaire_fmt_loop(rem, cons((if al_truthy(&(nth(1, item))) { "t" } else { "nil" }), out))
        } else if al_truthy(&(xaire_tag_head_p(item, sym("xaire-ptr")))) {
            xaire_fmt_loop(rem, cons(concat("#<ptr 0x", concat(xaire_to_hex(nth(1, item)), ">")), out))
        } else if al_truthy(&(xaire_tag_head_p(item, sym("xaire-href")))) {
            xaire_fmt_loop(rem, cons(concat("#<href 0x", concat(xaire_to_hex((nth(1, item) + nth(2, item))), ">")), out))
        } else if al_truthy(&(xaire_tag_head_p(item, sym("xaire-clo")))) {
            xaire_fmt_loop(rem, cons(concat("#<closure ", concat(nth(1, item), ">")), out))
        } else if al_truthy(&(xaire_tag_head_p(item, sym("xaire-fut")))) {
            xaire_fmt_loop(rem, cons("#<future>", out))
        } else if al_truthy(&(xaire_tag_head_p(item, sym("xaire-hamt-fallback")))) {
            xaire_fmt_loop(rem, cons("#<hamt-fallback>", out))
        } else if al_truthy(&(xaire_tag_head_p(item, sym("xaire-struct")))) {
            let fs = nth(2, item);
            xaire_fmt_loop(xaire_push_sep_items(fs, cons(cons(0, ">"), rem)), cons(concat("#<struct ", concat(nth(1, item), " ")), out))
        } else if al_truthy(&(xaire_tag_head_p(item, sym("xaire-vec")))) {
            let es = xaire_fmt_vec_elems(nth(1, item), nth(2, item), None);
            xaire_fmt_loop(xaire_push_sep_items(es, cons(cons(0, ")"), rem)), cons("#(", out))
        } else if pairp(item) {
            let col = xaire_collect_pair(item, None);
            if (tail(col).is_none() && al_truthy(&(xaire_quote_form_rev_p(head(col))))) {
                xaire_fmt_loop(cons(cons(1, head(head(col))), rem), cons("'", out))
            } else {
                xaire_fmt_loop(xaire_push_sep_items(reverse(head(col)), if tail(col).is_none() {
                    cons(cons(0, ")"), rem)
                } else {
                    cons(cons(0, " . "), cons(cons(1, tail(col)), cons(cons(0, ")"), rem)))
                }), cons("(", out))
            }
        } else if vecp(item) {
            let es = xaire_vec_to_list(item);
            xaire_fmt_loop(xaire_push_sep_items(es, cons(cons(0, ")"), rem)), cons("#(", out))
        } else if mapp(item) {
            let ks = map_keys(item);
            if ks.is_none() {
                xaire_fmt_loop(rem, cons("#{}", out))
            } else {
                let kvs = xaire_map_plain_pairs(item);
                xaire_fmt_loop(xaire_push_map_fmt_rev(reverse(kvs), cons(cons(0, "}"), rem)), cons("#{", out))
            }
        } else if f64p(item) {
            xaire_fmt_loop(rem, cons(xaire_fmt_f64(item), out))
        } else {
            xaire_fmt_loop(rem, cons(format_sexp(item), out))
        }
    }
}

/// True when reversed proper-list elements spell `(quote x)`, which the native printer abbreviates as `'x`.
pub fn xaire_quote_form_rev_p(ritems: XaaeAnyList) -> bool {
    (
        pairp(ritems) &&
        (
            pairp(tail(ritems)) &&
            (tail(tail(ritems)).is_none() && al_eq(head(tail(ritems)), sym("quote")))
        )
    )
}

/// Walks a cons spine (unwrapping arena objects) to separate list elements from any non-nil dotted tail.
pub fn xaire_collect_pair(p: Val, acc: XaaeAnyList) -> (XaaeAnyList, Val) {
    if al_truthy(&(xaire_tag_head_p(p, sym("xaire-aobj")))) {
        xaire_collect_pair(nth(2, p), acc)
    } else if (pairp(p) && (!al_truthy(&(xaire_raw_p(p)))) && (!al_truthy(&(xaire_special_val_p(p))))) {
        xaire_collect_pair(tail(p), cons(head(p), acc))
    } else {
        cons(acc, p)
    }
}

/// Pushes reversed items separated by space tokens onto the explicit formatter stack.
pub fn xaire_push_sep_items_rev(ritems: XaaeAnyList, stk: XaaeFmtStk) -> XaaeFmtStk {
    if ritems.is_none() {
        stk
    } else {
        let it = head(ritems);
        let nxt = tail(ritems);
        let s1 = cons(cons(1, it), stk);
        if nxt.is_none() {
            s1
        } else {
            xaire_push_sep_items_rev(nxt, cons(cons(0, " "), s1))
        }
    }
}

/// Schedules a sequence of values onto the formatter stack in forward order with space separators.
pub fn xaire_push_sep_items(items: XaaeAnyList, stk: XaaeFmtStk) -> XaaeFmtStk {
    xaire_push_sep_items_rev(reverse(items), stk)
}

/// Formats any interpreter runtime value into its canonical printable string representation.
pub fn xaire_format_val(v: Val) -> String {
    xaire_fmt_loop(vec![cons(1, v)], None)
}

/// Kind info: (list kind-num tag)
pub fn xaire_kind_info(name: String) -> XaaeIntList {
    if (name == "pair") {
        vec![8, 1]
    } else if (name == "string") {
        vec![16, 2]
    } else if (name == "symbol") {
        vec![24, 3]
    } else if (name == "closure") {
        vec![32, 4]
    } else if (name == "cell") {
        vec![40, 5]
    } else if (name == "bigint") {
        vec![48, 6]
    } else if (name == "f64-vec") {
        vec![56, 5]
    } else if (name == "ext-bytes") {
        vec![64, 5]
    } else if (name == "pid") {
        vec![72, 5]
    } else if (name == "f32-vec") {
        vec![88, 5]
    } else if (name == "vec") {
        vec![104, 5]
    } else if (name == "raw-f64-struct") {
        vec![120, 5]
    } else if (name == "i64-vec") {
        vec![136, 5]
    } else if (name == "raw-i64-struct") {
        vec![152, 5]
    } else if (name == "map") {
        vec![168, 5]
    } else if (name == "future") {
        vec![176, 5]
    } else if (name == "i32-vec") {
        vec![184, 5]
    } else if (name == "slice") {
        vec![200, 5]
    } else if (name == "strbuf") {
        vec![208, 5]
    } else if (name == "f64") {
        vec![216, 5]
    } else if (name == "hnode") {
        vec![232, 5]
    } else if (name == "u8-vec") {
        vec![248, 5]
    } else {
        None
    }
}

/// Maps a Thread Context (TC) slot name to its byte offset and GC-root boolean flag per the Alien runtime ABI.
pub fn xaire_tc_slot_info(name: String) -> XaaeAnyList {
    if (name == "base") {
        vec![0, None]
    } else if (name == "thread-kind") {
        vec![8, None]
    } else if (name == "nursery-start") {
        vec![16, None]
    } else if (name == "nursery-end") {
        vec![24, None]
    } else if (name == "nursery-size") {
        vec![32, None]
    } else if (name == "old-start") {
        vec![40, None]
    } else if (name == "old-end") {
        vec![48, None]
    } else if (name == "old-bump") {
        vec![56, None]
    } else if (name == "old-alt-start") {
        vec![64, None]
    } else if (name == "old-alt-end") {
        vec![72, None]
    } else if (name == "semi-size") {
        vec![80, None]
    } else if (name == "is-major") {
        vec![96, None]
    } else if (name == "weak-sym-head") {
        vec![104, None]
    } else if (name == "weak-sym-dirty") {
        vec![112, None]
    } else if (name == "remset-buf") {
        vec![120, None]
    } else if (name == "remset-count") {
        vec![128, None]
    } else if (name == "remset-cap") {
        vec![136, None]
    } else if (name == "gc-minor-cnt") {
        vec![144, None]
    } else if (name == "gc-major-cnt") {
        vec![152, None]
    } else if (name == "gc-bytes-alloc") {
        vec![160, None]
    } else if (name == "gc-bytes-live") {
        vec![168, None]
    } else if (name == "extra-argc") {
        vec![200, None]
    } else if (name == "catch-top") {
        vec![208, None]
    } else if (name == "mv-count") {
        vec![216, None]
    } else if (name == "mv-marker") {
        vec![224, None]
    } else if (name == "mv-roots") {
        vec![232, true]
    } else if (name == "non-main") {
        vec![272, None]
    } else if (name == "jit-roots") {
        vec![280, true]
    } else if (name == "sandbox") {
        vec![320, None]
    } else if (name == "jit-chain") {
        vec![400, true]
    } else if (name == "equal-depth") {
        vec![440, None]
    } else if (name == "fmt-depth") {
        vec![448, None]
    } else if (name == "caps-mask") {
        vec![496, None]
    } else if (name == "stack-limit") {
        vec![504, None]
    } else if (name == "extra-args") {
        vec![512, true]
    } else if (name == "catch-records") {
        vec![8704, None]
    } else if (name == "arena-stack") {
        vec![63424, None]
    } else if (name == "sb-stack-limit") {
        vec![65472, None]
    } else if (name == "root-stash") {
        vec![65480, true]
    } else if (name == "arena-base") {
        vec![65488, None]
    } else if (name == "arena-depth") {
        vec![65496, None]
    } else if (name == "arena-epoch") {
        vec![70112, None]
    } else if (name == "arena-epoch-gen") {
        vec![70120, None]
    } else if (name == "arena-epochs") {
        vec![72192, None]
    } else if (name == "errbuf") {
        vec![65536, None]
    } else if (name == "efw") {
        vec![66560, None]
    } else if (name == "ffi-saved-hp") {
        vec![70016, None]
    } else if (name == "ffi-saved-hl") {
        vec![70024, None]
    } else if (name == "ffi-host-gs") {
        vec![70032, None]
    } else if (name == "ffi-depth") {
        vec![70040, None]
    } else if (name == "ffi-last-err") {
        vec![70048, None]
    } else if (name == "ffi-saved-fp") {
        vec![70056, None]
    } else if (name == "ffi-cleanup-top") {
        vec![70064, None]
    } else if (name == "ffi-tramp-prev") {
        vec![70072, None]
    } else {
        None
    }
}

/// Returns the qword array capacity of a named TC slot for bounds-checking indexed l.tc.load/l.tc.store.
pub fn xaire_tc_slot_qwords(name: String) -> i64 {
    if (name == "mv-roots") {
        4
    } else if (name == "extra-args") {
        1024
    } else if (name == "jit-roots") {
        2
    } else if (name == "sandbox") {
        10
    } else if (name == "catch-records") {
        6836
    } else if (name == "arena-stack") {
        256
    } else if (name == "arena-epochs") {
        64
    } else if (name == "errbuf") {
        128
    } else if (name == "efw") {
        8
    } else if (!xaire_tc_slot_info(name).is_none()) {
        1
    } else {
        0
    }
}

/// Computes the 3-bit Alien runtime tag (0..7, or -1 for raw values) of a dereferenced value for (tag N) fact checks.
pub fn xaire_val_tag(v: Val, dead_gens: XaaeGenSet, mem: XaaeMemMap) -> Val {
    let (ok, dv) = xaire_deref(v, dead_gens);
    if ok.is_none() {
        (None, dv)
    } else {
        (true, (if al_truthy(&(xaire_raw_p(dv))) { -1 } else { (if al_truthy(&(xaire_tag_head_p(dv, sym("xaire-href")))) { nth(2, dv) } else { (if al_truthy(&(xaire_fixnum_p(dv))) { 0 } else { (if numberp(dv) { 6 } else { (if dv.is_none() { 7 } else { (if stringp(dv) { 2 } else { (if symbolp(dv) { 3 } else { (if al_truthy(&(xaire_tag_head_p(dv, sym("xaire-clo")))) { 4 } else { (if al_truthy(&(xaire_tag_head_p(dv, sym("xaire-fut")))) { 5 } else { (if al_truthy(&(xaire_tag_head_p(dv, sym("xaire-struct")))) { 5 } else { (if al_truthy(&(xaire_tag_head_p(dv, sym("xaire-hamt-fallback")))) { 5 } else { (if pairp(dv) { 1 } else { (if (vecp(dv) ||
            mapp(dv) ||
            f64p(dv) ||
            f64_vecp(dv) ||
            f32_vecp(dv) ||
            i64_vecp(dv) ||
            i32_vecp(dv) ||
            u8_vecp(dv) ||
            al_truthy(&(slicep(dv))) ||
            al_truthy(&(strbufp(dv))) ||
            al_truthy(&(pidp(dv))) ||
            al_truthy(&(futurep(dv)))) { 5 } else { -1 }) }) }) }) }) }) }) }) }) }) }) }) }))
    }
}

/// Reads the masked object-kind subtag (bits 3..7) from an AIR-L heap object's header word at its base address.
pub fn xaire_href_hdr_kind(addr: Val, mem: XaaeMemMap) -> Val {
    let w = mem.get(addr);
    if w.is_none() {
        None
    } else if al_truthy(&(xaire_tag_head_p(w, sym("wraw")))) {
        (al_mod(nth(1, w), 256) & 248)
    } else if numberp(w) {
        (al_mod(w, 256) & 248)
    } else {
        None
    }
}

/// Recognizes special guard categories (fix, nil, number, list) alongside heap-header kinds.
pub fn xaire_guard_kind_p(k: Val) -> bool {
    (
        stringp(k) &&
        (
            (!xaire_kind_info(k).is_none()) ||
            ((k == "fix") || ((k == "nil") || ((k == "number") || (k == "list"))))
        )
    )
}

/// Checks whether a dereferenced value or heap href matches an AIR kind name (fix, nil, number, list, pair, vec, etc.).
pub fn xaire_val_is_kind_p(v: Val, kname: String, dead_gens: XaaeGenSet, mem: XaaeMemMap) -> Val {
    let (ok, dv) = xaire_deref(v, dead_gens);
    if ok.is_none() {
        (None, dv)
    } else if (kname == "fix") {
        (true, xaire_fixnum_p(dv))
    } else if (kname == "nil") {
        (true, dv.is_none())
    } else if (kname == "number") {
        (true, (if al_truthy(&(xaire_tag_head_p(dv, sym("xaire-href")))) { {
            let tg = nth(2, dv);
            let hk = xaire_href_hdr_kind(nth(1, dv), mem);
            ((tg == 6) || ((tg == 5) && (numberp(hk) && (hk == 216))))
        } } else { (numberp(dv) || f64p(dv)) }))
    } else if (kname == "list") {
        (true, (if al_truthy(&(xaire_tag_head_p(dv, sym("xaire-href")))) { (nth(2, dv) == 1) } else { (
            dv.is_none() ||
            (pairp(dv) && ((!al_truthy(&(xaire_raw_p(dv)))) && (!al_truthy(&(xaire_special_val_p(dv))))))
        ) }))
    } else if al_truthy(&(xaire_tag_head_p(dv, sym("xaire-href")))) {
        let ki = xaire_kind_info(kname);
        let addr = nth(1, dv);
        let tg = nth(2, dv);
        let hk = xaire_href_hdr_kind(addr, mem);
        (true, if (kname == "vec") {
            ((tg == 5) && (numberp(hk) && ((hk == 104) || ((hk == 120) || (hk == 152)))))
        } else {
            ((!ki.is_none()) && ((tg == nth(1, ki)) && (numberp(hk) && (hk == nth(0, ki)))))
        })
    } else {
        (true, (if al_truthy(&(xaire_raw_p(dv))) { None } else { (if (kname == "pair") { (pairp(dv) && (!al_truthy(&(xaire_special_val_p(dv))))) } else { (if (kname == "string") { stringp(dv) } else { (if (kname == "symbol") { ((!dv.is_none()) && symbolp(dv)) } else { (if (kname == "closure") { xaire_tag_head_p(dv, sym("xaire-clo")) } else { (if (kname == "bigint") { (numberp(dv) && (!al_truthy(&(xaire_fixnum_p(dv))))) } else { (if (kname == "f64-vec") { f64_vecp(dv) } else { (if (kname == "pid") { pidp(dv) } else { (if (kname == "f32-vec") { f32_vecp(dv) } else { (if (kname == "vec") { if vecp(dv) {
            true
        } else {
            if al_truthy(&(xaire_tag_head_p(dv, sym("xaire-struct")))) {
                (
                    (nth(1, dv) == "vec") ||
                    ((nth(1, dv) == "raw-f64-struct") || (nth(1, dv) == "raw-i64-struct"))
                )
            } else {
                None
            }
        } } else { (if (kname == "raw-f64-struct") { if al_truthy(&(xaire_tag_head_p(dv, sym("xaire-struct")))) {
            (nth(1, dv) == "raw-f64-struct")
        } else {
            None
        } } else { (if (kname == "i64-vec") { i64_vecp(dv) } else { (if (kname == "raw-i64-struct") { if al_truthy(&(xaire_tag_head_p(dv, sym("xaire-struct")))) {
            (nth(1, dv) == "raw-i64-struct")
        } else {
            None
        } } else { (if (kname == "map") { mapp(dv) } else { (if (kname == "future") { al_or(futurep(dv), || xaire_tag_head_p(dv, sym("xaire-fut"))) } else { (if (kname == "i32-vec") { i32_vecp(dv) } else { (if (kname == "slice") { slicep(dv) } else { (if (kname == "strbuf") { strbufp(dv) } else { (if (kname == "f64") { f64p(dv) } else { (if (kname == "u8-vec") { u8_vecp(dv) } else { (if (kname == "cell") { if al_truthy(&(xaire_tag_head_p(dv, sym("xaire-struct")))) {
            (nth(1, dv) == "cell")
        } else {
            None
        } } else { (if (kname == "hnode") { if al_truthy(&(xaire_tag_head_p(dv, sym("xaire-struct")))) {
            (nth(1, dv) == "hnode")
        } else {
            None
        } } else { (if (kname == "ext-bytes") { if al_truthy(&(xaire_tag_head_p(dv, sym("xaire-struct")))) {
            (nth(1, dv) == "ext-bytes")
        } else {
            None
        } } else { None }) }) }) }) }) }) }) }) }) }) }) }) }) }) }) }) }) }) }) }) }) }) }))
    }
}

/// Computes logical length of a collection, string, struct, href, or list for dynamic (len-of ...) fact verification.
pub fn xaire_val_len(v: Val, dead_gens: XaaeGenSet, mem: XaaeMemMap) -> Val {
    let (ok, dv) = xaire_deref(v, dead_gens);
    if ok.is_none() {
        (None, dv)
    } else if vecp(dv) {
        (true, dv.len())
    } else if stringp(dv) {
        (true, dv.len())
    } else if mapp(dv) {
        (true, xaire_map_count(dv))
    } else if f64_vecp(dv) {
        (true, dv.len())
    } else if f32_vecp(dv) {
        (true, dv.len())
    } else if i64_vecp(dv) {
        (true, dv.len())
    } else if i32_vecp(dv) {
        (true, dv.len())
    } else if u8_vecp(dv) {
        (true, dv.len())
    } else if al_truthy(&(slicep(dv))) {
        (true, dv.len())
    } else if al_truthy(&(xaire_tag_head_p(dv, sym("xaire-struct")))) {
        (true, xaire_list_len(nth(2, dv)))
    } else if (al_truthy(&(xaire_tag_head_p(dv, sym("xaire-href")))) && (!mem.is_none())) {
        let addr = nth(1, dv);
        let htag = nth(2, dv);
        if (htag == 1) {
            let (okl, rlen) = xaire_rt_list_length(dv, dead_gens, mem, 0);
            if okl.is_none() {
                (None, rlen)
            } else {
                (true, head(rlen))
            }
        } else if (htag == 5) {
            let hk = xaire_href_hdr_kind(addr, mem);
            if ((hk == 104) ||
                (hk == 168) ||
                (hk == 56) ||
                (hk == 88) ||
                (hk == 136) ||
                (hk == 184) ||
                (hk == 248)) {
                (true, xaire_unwrap_int(xaire_mem_load(mem, (addr + 8), "i64")))
            } else if ((hk == 120) || (hk == 152)) {
                (true, al_div((xaire_href_totb(addr, mem) - 8), 8))
            } else if (hk == 200) {
                (true, xaire_unwrap_int(xaire_mem_load(mem, (addr + 24), "i64")))
            } else {
                (true, None)
            }
        } else {
            (true, None)
        }
    } else if (pairp(dv) && (!al_truthy(&(xaire_raw_p(dv)))) && (!al_truthy(&(xaire_special_val_p(dv))))) {
        xaire_list_len_deref(dv, dead_gens, 0)
    } else if dv.is_none() {
        (true, 0)
    } else {
        (true, None)
    }
}

/// Marks an unbound SSA slot without confusing it with a bound AIR nil value.
pub fn xaire_missing_operand() -> Val {
    None
}

/// Looks up an SSA variable by name in the register-file vector via its slot-map at index 1.
pub fn xaire_env_get_by_name(env: XaaeEnvMap, nm: String) -> Val {
    if vecp(env) {
        let sl = al_map_get_or(al_at(env, 1), nm, -1);
        if (sl >= 2) {
            al_at(env, sl)
        } else {
            xaire_missing_operand
        }
    } else {
        al_map_get_or(env, nm, xaire_missing_operand)
    }
}

/// Dynamically verifies a single AIR §4.2 fact (fix, nonzero, kind, tag, range, len-of, len-lin, shape) under --check-facts.
pub fn xaire_check_fact(v: Val, fact: Val, env: XaaeEnvMap, dead_gens: XaaeGenSet, mem: XaaeMemMap, ctx: String) -> Val {
    let (ok0, dv) = xaire_deref(v, dead_gens);
    if ok0.is_none() {
        (None, dv)
    } else if stringp(fact) {
        if (fact == "fix") {
            if al_truthy(&(xaire_fixnum_p(dv))) {
                (true, None)
            } else {
                (None, vec![sym("fact-fail"), concat(ctx, ": expected fix, got ", xaire_format_val(v))])
            }
        } else if (fact == "nonzero") {
            let nv = xaire_unwrap_strict_int(dv);
            let fv = xaire_unwrap_f64(dv);
            if numberp(nv) {
                if (!(nv == 0)) {
                    (true, None)
                } else {
                    (None, vec![sym("fact-fail"), concat(ctx, ": expected nonzero, got 0")])
                }
            } else if f64p(fv) {
                if (!(fv == f64(0))) {
                    (true, None)
                } else {
                    (None, vec![sym("fact-fail"), concat(ctx, ": expected nonzero f64, got 0.0")])
                }
            } else {
                (None, vec![sym("fact-fail"), concat(ctx, ": nonzero on non-numeric ", xaire_format_val(v))])
            }
        } else {
            (true, None)
        }
    } else if pairp(fact) {
        let hd = head(fact);
        if (hd == "kind") {
            let k = nth(1, fact);
            let (ok, res) = xaire_val_is_kind_p(dv, k, dead_gens, mem);
            if ok.is_none() {
                (None, res)
            } else if al_truthy(&(res)) {
                (true, None)
            } else {
                (None, vec![
                    sym("fact-fail"),
                    concat(ctx, ": expected (kind ", concat(k, concat("), got ", xaire_format_val(v))))
                ])
            }
        } else if (hd == "tag") {
            let tg = nth(1, fact);
            let (ok, actual) = xaire_val_tag(dv, dead_gens, mem);
            if ok.is_none() {
                (None, actual)
            } else if (actual == tg) {
                (true, None)
            } else {
                (None, vec![
                    sym("fact-fail"),
                    concat(ctx, ": expected (tag ", concat(tg.to_string(), concat("), got tag ", actual.to_string())))
                ])
            }
        } else if (hd == "range") {
            let lo = nth(1, fact);
            let hi = nth(2, fact);
            let nv = xaire_unwrap_strict_int(dv);
            if (numberp(nv) && (nv >= lo) && (nv <= hi)) {
                (true, None)
            } else {
                (None, vec![
                    sym("fact-fail"),
                    concat(ctx, ": expected (range ", concat(lo.to_string(), concat(" ", concat(hi.to_string(), concat("), got ", xaire_format_val(v))))))
                ])
            }
        } else if (hd == "len-of") {
            let tname = nth(1, fact);
            let nv = xaire_unwrap_strict_int(dv);
            let tv = xaire_env_get_by_name(env, tname);
            if al_eq(tv, xaire_missing_operand) {
                (None, vec![sym("fact-fail"), concat(ctx, ": len-of target not in scope: ", tname)])
            } else {
                let (ok, tlen) = xaire_val_len(tv, dead_gens, mem);
                if ok.is_none() {
                    (None, tlen)
                } else if (numberp(nv) && numberp(tlen) && (nv == tlen)) {
                    (true, None)
                } else {
                    (None, vec![
                        sym("fact-fail"),
                        concat(ctx, ": expected (len-of ", concat(tname, concat(")=", concat(tlen.to_string(), concat(", got ", xaire_format_val(v))))))
                    ])
                }
            }
        } else if (hd == "len-is") {
            let k = nth(1, fact);
            let (ok, l) = xaire_val_len(v, dead_gens, mem);
            if ok.is_none() {
                (None, l)
            } else if (numberp(l) && (l == k)) {
                (true, None)
            } else {
                (None, vec![
                    sym("fact-fail"),
                    concat(ctx, ": expected (len-is ", concat(k.to_string(), concat("), got ", l.to_string())))
                ])
            }
        } else if (hd == "len-class") {
            (true, None)
        } else if (hd == "len-lin") {
            xaire_check_len_lin(v, fact, env, dead_gens, mem, ctx)
        } else if (hd == "shape") {
            xaire_check_shape(dv, (nth(1, fact)).to_string(), ctx)
        } else {
            (true, None)
        }
    } else {
        (true, None)
    }
}

/// Exact `K + sum C*len(P)` of the `(C P)` peer terms `ts` of a `len-lin` fact in `env`, or `(values nil err)`.
pub fn xaire_len_lin_rhs(ts: Val, acc: Val, env: XaaeEnvMap, dead_gens: XaaeGenSet, mem: XaaeMemMap, ctx: String) -> Val {
    if ts.is_none() {
        (true, acc)
    } else {
        let pn = (nth(1, head(ts))).to_string();
        let pv = xaire_env_get_by_name(env, pn);
        if al_eq(pv, xaire_missing_operand) {
            (None, vec![sym("fact-fail"), concat(ctx, ": len-lin peer not in scope: ", pn)])
        } else {
            let (ok, l) = xaire_val_len(pv, dead_gens, mem);
            if ok.is_none() {
                (None, l)
            } else if (!numberp(l)) {
                (None, vec![sym("fact-fail"), concat(ctx, ": len-lin peer ", concat(pn, " has no length"))])
            } else {
                xaire_len_lin_rhs(tail(ts), (acc + (nth(0, head(ts)) * l)), env, dead_gens, mem, ctx)
            }
        }
    }
}

/// Dynamically verifies a W13-C `(len-lin K (C P) ...)` claim under --check-facts with exact arithmetic.
pub fn xaire_check_len_lin(v: Val, fact: Val, env: XaaeEnvMap, dead_gens: XaaeGenSet, mem: XaaeMemMap, ctx: String) -> Val {
    let (ok, l) = xaire_val_len(v, dead_gens, mem);
    if ok.is_none() {
        (None, l)
    } else {
        let (okr, rhs) = xaire_len_lin_rhs(tail(tail(fact)), nth(1, fact), env, dead_gens, mem, ctx);
        if okr.is_none() {
            (None, rhs)
        } else if (numberp(l) && (l == rhs)) {
            (true, None)
        } else {
            (None, vec![
                sym("fact-fail"),
                concat(ctx, ": expected len-lin length ", concat(rhs.to_string(), concat(", got ", l.to_string())))
            ])
        }
    }
}

/// Dynamically verifies a W13-C `(shape NAME)` claim: the value is a struct whose name (or slot-0 symbol) is `NAME`.
pub fn xaire_check_shape(dv: Val, nm: String, ctx: String) -> Val {
    let ok = (if al_truthy(&(xaire_tag_head_p(dv, sym("xaire-struct")))) { ((nth(1, dv)).to_string() == nm) } else { (if (vecp(dv) && (dv.len() > 0)) { {
        let s0 = dv[0].to_string();
        ((s0 == nm) || (s0 == concat("__struct_", nm)))
    } } else { None }) });
    if al_truthy(&(ok)) {
        (true, None)
    } else {
        (None, vec![
            sym("fact-fail"),
            concat(ctx, ": expected (shape ", concat(nm, concat("), got ", xaire_format_val(dv))))
        ])
    }
}

/// Checks a list of AIR facts against a value, halting on the first fact-fail or dead-arena trap.
pub fn xaire_check_facts_list(v: Val, facts: XaaeAnyList, env: XaaeEnvMap, dead_gens: XaaeGenSet, mem: XaaeMemMap, ctx: String) -> Val {
    if facts.is_none() {
        (true, None)
    } else {
        let (ok, err) = xaire_check_fact(v, head(facts), env, dead_gens, mem, ctx);
        if ok.is_none() {
            (None, err)
        } else {
            xaire_check_facts_list(v, tail(facts), env, dead_gens, mem, ctx)
        }
    }
}

