// [Alien pure view (rust) | 198 fns, 0 structs | 4 effectful]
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

/// Hygienic Result short-circuiting binder: (cons t val) continues, (cons nil err) returns early.
// macro
pub fn xan_let_ok(bnds: Val, body: Val) -> Val {
    if bnds.is_none() {
        if tail(body).is_none() {
            head(body)
        } else {
            vec![sym("progn"), unquote_splicing(body)]
        }
    } else {
        let b = head(bnds);
        vec![sym("let"), vec![vec![sym("res#"), nth(1, b)]], vec![sym("if"), vec![sym("null"), vec![sym("car"), sym("res#")]], sym("res#"), vec![sym("let"), vec![vec![head(b), vec![sym("cdr"), sym("res#")]]], vec![sym("xan-let-ok"), tail(bnds), unquote_splicing(body)]]]]
    }
}

/// Discovered pure macro (via alien-fmt --discover-macros)
/// Construct a (cons nil msg) error Result by concatenating two string fragments.
// macro
pub fn xan_err_cat(a: Val, b: Val) -> Val {
    vec![sym("cons"), None, vec![sym("cat"), a, b]]
}

/// Type aliases for common native verifier container, result, and predicate shapes.
pub type XanStrList = Vec<String>;

pub type XanSymList = Vec<Symbol>;

pub type XanIntList = Vec<i64>;

pub type XanStrMap = HashMap<String, String>;

pub type XanStrSet = HashMap<String, bool>;

pub type XanSymSet = HashMap<Symbol, bool>;

pub type XanIntSet = HashMap<i64, bool>;

pub type XanIntUSet = HashMap<i64, bool>;

pub type XanIntAnyUMap = HashMap<i64, Val>;

pub type XanIntCntUMap = HashMap<i64, i64>;

pub type XanAnyUMap = HashMap<Val, Val>;

pub type XanStrPair = (String, String);

pub type XanResPair = (bool, Val);

pub type XanRes<A> = (bool, A);

pub type XanPred<A> = Box<dyn Fn(A) -> bool>;

/// Write text to stdout without duplicating a trailing newline.
// !caps: !io
pub fn xan_write_stdout(s: String) -> Val {
    let n = s.len();
    if (n == 0) {
        None
    } else if (al_at(s, -1) == 10) {
        print((&s[0..al_wrap((n - 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else {
        print(s)
    }
}

/// Write text to stderr, falling back to stdout if /dev/stderr is absent.
// !caps: (!io !fs-ro)
pub fn xan_write_stderr(s: String) -> Val {
    let n = s.len();
    if (n == 0) {
        None
    } else if (!sys_stat("/dev/stderr").is_none()) {
        if (al_at(s, -1) == 10) {
            print_err((&s[0..al_wrap((n - 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
        } else {
            print_err(s)
        }
    } else {
        xan_write_stdout(s)
    }
}

/// Print a formatted alien-verify CLI error to stderr and return exit code 1.
// !caps: (!io !fs-ro)
pub fn xan_err(msg: String) -> i64 {
    xan_write_stderr(concat("alien-verify: error: ", msg, "\n"));
    1
}

/// Tail-recursively prepend reversed list elements onto a tail without stack growth.
pub fn xan_rev_append<A>(rxs: Vec<A>, tail_2: Vec<A>) -> Vec<A> {
    if rxs.is_none() {
        tail_2
    } else {
        xan_rev_append(tail(rxs), cons(head(rxs), tail_2))
    }
}

/// Concatenate two lists in O(n) via tail-recursive reverse-append.
pub fn xan_append_fast<A>(xs: Vec<A>, ys: Vec<A>) -> Vec<A> {
    xan_rev_append(reverse(xs), ys)
}

/// Tail-recursively verify that every element of a list satisfies a predicate function.
pub fn xan_list_all_p<A>(pred: XanPred<A>, xs: Vec<A>) -> bool {
    if xs.is_none() {
        true
    } else if al_truthy(&(pred(head(xs)))) {
        xan_list_all_p(pred, tail(xs))
    } else {
        None
    }
}

/// Tail-recursively check whether some element of a list satisfies a predicate function.
pub fn xan_list_any_p<A>(pred: XanPred<A>, xs: Vec<A>) -> bool {
    if xs.is_none() {
        None
    } else if al_truthy(&(pred(head(xs)))) {
        true
    } else {
        xan_list_any_p(pred, tail(xs))
    }
}

/// Tail-recursively transform each list element through a pure function into a reversed accumulator.
pub fn xan_list_map_rev<A, B>(f: impl Fn(A) -> B, xs: Vec<A>, acc: Vec<B>) -> Vec<B> {
    if xs.is_none() {
        reverse(acc)
    } else {
        xan_list_map_rev(f, tail(xs), cons(f(head(xs)), acc))
    }
}

/// Map a pure function over a list in linear time preserving element order.
pub fn xan_list_map<A, B>(f: impl Fn(A) -> B, xs: Vec<A>) -> Vec<B> {
    xan_list_map_rev(f, xs, None)
}

/// Tail-recursive proper-list length counter returning -1 on improper/dotted lists.
pub fn xan_proper_list_len_loop(xs: Val, acc: i64) -> i64 {
    if xs.is_none() {
        acc
    } else if pairp(xs) {
        xan_proper_list_len_loop(tail(xs), al_wrap((acc + 1)))
    } else {
        -1
    }
}

/// Return the length of a proper list, or -1 if improper/dotted.
pub fn xan_proper_list_len(xs: Val) -> i64 {
    xan_proper_list_len_loop(xs, 0)
}

/// Return true if a value is a proper nil-terminated list.
pub fn xan_proper_list_p(xs: Val) -> bool {
    (xan_proper_list_len(xs) >= 0)
}

/// Verify that every element of a proper list is a symbol.
pub fn xan_all_symbols_p(xs: Val) -> bool {
    if xs.is_none() {
        true
    } else if (pairp(xs) && symbolp(head(xs))) {
        xan_all_symbols_p(tail(xs))
    } else {
        None
    }
}

/// Validate the 5-element shape, non-boolean symbol name, and variable list of a law/verify-theorem form.
pub fn xan_law_form_valid_p(f: Val) -> Val {
    if (xan_proper_list_len(f) == 5) {
        (if al_truthy(&(xan_name_sym_p(head(tail(f))))) { xan_all_symbols_p(nth(2, f)) } else { None })
    } else {
        None
    }
}

/// Compute exact BigInt absolute value for GCD and linear-combination weights.
pub fn xan_abs(n: Val) -> Val {
    if (n < 0) {
        (0 - n)
    } else {
        n
    }
}

/// Euclidean GCD loop over non-negative exact BigInts for Chvatal-Gomory cuts.
pub fn xan_gcd_loop(a: Val, b: Val) -> Val {
    if (b == 0) {
        a
    } else {
        xan_gcd_loop(b, al_mod(a, b))
    }
}

/// Exact ceiling division for d > 0 using Alien's exact floor division / and mod
pub fn xan_ceil_div(a: Val, d: Val) -> Val {
    let q = al_div(a, d);
    let r = al_mod(a, d);
    if (r == 0) {
        q
    } else {
        (q + 1)
    }
}

/// Return true if a filesystem path exists and is a regular file (S_IFREG), failing closed on stat errors (ELOOP/EACCES).
// !caps: (!fs-ro !try)
pub fn xan_regular_file_p(path: String) -> bool {
    let r = xa_try(
        (|| {
            sys_stat(path)
        })
    );
    if (!(vecp(r) && al_eq(al_at(r, 0), sym("ok")))) {
        None
    } else {
        let st = al_at(r, 1);
        ((!st.is_none()) && ((!(al_truthy(&(nth(3, st))))) && ((nth(2, st) & 61440) == 32768)))
    }
}

/// Format a nanosecond duration as milliseconds with one decimal place.
pub fn xan_format_ms(dt_ns: Val) -> String {
    let safe_dt = (if (dt_ns < 0) { 0 } else { dt_ns });
    let tenths = al_div((safe_dt + 50000), 100000);
    let whole = al_div(tenths, 10);
    let frac = al_mod(tenths, 10);
    concat(whole.to_string(), ".", frac.to_string())
}

/// Recognize a literal byte prefix without an interpreted per-byte loop.
pub fn xan_str_starts_with_p(s: String, pfx: String) -> bool {
    string_eq_at(s, 0, pfx)
}

/// Return true if a literal byte substring is present.
pub fn xan_str_contains_p(hay: String, needle: String) -> bool {
    (string_find(hay, needle, 0) >= 0)
}

/// Escape quotes, backslashes, and control characters for --json diagnostic output.
pub fn xan_json_esc_loop(s: String, i: i64, n: i64, acc: XanStrList) -> String {
    if (i >= n) {
        bytes_concat(reverse(acc))
    } else {
        let c = al_at(s, i);
        xan_json_esc_loop(s, al_wrap((i + 1)), n, cons(
            (if (c == 34) { "\\\"" } else { (if (c == 92) { "\\\\" } else { (if (c == 10) { "\\n" } else { (if (c == 13) { "\\r" } else { (if (c == 9) { "\\t" } else { (if (c < 32) { " " } else { string_ref(s, i) }) }) }) }) }) }),
            acc
        ))
    }
}

/// Format a string as a JSON-escaped double-quoted string literal.
pub fn xan_json_str(s: String) -> String {
    concat("\"", xan_json_esc_loop(s, 0, s.len(), None), "\"")
}

/// Convert vector elements from high to low index into a list.
pub fn xan_vec_to_list_loop<A>(v: Vec<A>, i: i64, acc: Vec<A>) -> Vec<A> {
    if (i < 0) {
        acc
    } else {
        xan_vec_to_list_loop(v, al_wrap((i - 1)), cons(al_at(v, i), acc))
    }
}

/// Convert a vector literal into a list for AST scanning.
pub fn xan_vec_to_list<A>(v: Vec<A>) -> Vec<A> {
    xan_vec_to_list_loop(v, al_wrap((v.len() - 1)), None)
}

/// Runtime exact domain bounds (matching compiled Alien runtime & xa_lean)
pub fn xan_fx_min() -> Val {
    (0 - 1152921504606846976)
}

/// Return Alien's maximum signed 61-bit tagged fixnum (2^60 - 1).
pub fn xan_fx_max() -> Val {
    1152921504606846975
}

/// Return the minimum signed 64-bit integer (-2^63) for raw struct fields and packed i64 lanes.
pub fn xan_i64_raw_min() -> Val {
    (0 - 9223372036854775808i128)
}

/// Return the maximum signed 64-bit integer (2^63 - 1) for raw struct fields and packed i64 lanes.
pub fn xan_i64_raw_max() -> Val {
    9223372036854775807
}

/// Return the maximum sound runtime container length bound (2^47).
pub fn xan_vlen_max() -> Val {
    140737488355328
}

/// True for an exact integer literal outside the signed 64-bit range, whose only source type is the
/// arbitrary-precision `int` (`exint`): no `i64` annotation or `i64` impl can ever hold it.
pub fn xan_bigint_lit_p(v: Val) -> bool {
    (numberp(v) && ((v > xan_i64_raw_max()) || (v < xan_i64_raw_min())))
}

/// Return the minimum signed 32-bit element value (-2^31) for i32-vec bounds.
pub fn xan_i32_min() -> Val {
    (0 - 2147483648)
}

/// Return the maximum signed 32-bit element value (2^31 - 1) for i32-vec bounds.
pub fn xan_i32_max() -> Val {
    2147483647
}

/// Return the runtime maximum element count cap for i64-vec and f64-vec allocations.
pub fn xan_i64vec_cap() -> Val {
    33554432
}

/// Return the runtime maximum element count cap for i32-vec allocations.
pub fn xan_i32vec_cap() -> Val {
    134217724
}

/// Return the runtime maximum element count cap for f32-vec allocations.
pub fn xan_f32vec_cap() -> Val {
    134217724
}

/// Return the runtime maximum element count cap for u8-vec allocations.
pub fn xan_u8vec_cap() -> Val {
    268435456
}

/// Return the largest length accepted in a length-indexed vector type such as (i64-vec N) or (vec T N).
pub fn xan_tylen_max() -> Val {
    1048576
}

/// Source reader.  The verifier MUST read a program exactly as the compiler does, so it uses pure `try-parse-lisp` (the
/// compiler's own reader: `|...|` escaped symbols, string escapes, `#(..)`, quote/quasiquote chains, bare-`.` dotted tails, f64 literals,
/// ASCII case folding of symbols) instead of a private re-implementation.  The earlier private tokenizer did not know `|...|`
/// (so `|a b|`, `|;|` or `|"|` desynchronised it from the compiler, and a program could be verified against a different
/// AST than the one compiled) and read `1.5` as a symbol.  f64 values have no faithful model in the integer/Lean encoding, so a
/// float literal anywhere in the source (code or quoted data) is rejected rather than modelled (`|1.5|` is a symbol, not a
/// float literal, and is accepted).
pub fn xan_has_f64_p(stk: Vec<Val>) -> bool {
    if stk.is_none() {
        None
    } else {
        let x = head(stk);
        let rest = tail(stk);
        if f64p(x) {
            true
        } else if pairp(x) {
            xan_has_f64_p(cons(head(x), cons(tail(x), rest)))
        } else if vecp(x) {
            xan_has_f64_p(xan_rev_append(reverse(xan_vec_to_list(x)), rest))
        } else {
            xan_has_f64_p(rest)
        }
    }
}

/// Parses Alien source with pure `try-parse-lisp` without `!try`, reporting syntax and f64-literal errors as `(nil . msg)`.
pub fn xan_parse_lisp(src: String) -> XanResPair {
    let r = try_parse_lisp(src);
    if (!(al_eq(al_at(r, 0), sym("ok")))) {
        cons(None, concat("parse error: ", (al_at(r, 1)).to_string()))
    } else if al_truthy(&(xan_has_f64_p(vec![al_at(r, 1)]))) {
        cons(
            None,
            "float literal is not modelled by the native verifier (f64 values are unmodelled; verification fails closed)"
        )
    } else {
        cons(true, al_at(r, 1))
    }
}

/// Recognize mutable/linear container base types that permit a leading '!' uniqueness sigil.
pub fn xan_bang_base_p(s: Val) -> Val {
    (
        (s == "strbuf") ||
        (
            (s == "vec") ||
            (
                (s == "map") ||
                (
                    (s == "i64-vec") ||
                    ((s == "f64-vec") || ((s == "f32-vec") || ((s == "i32-vec") || (s == "u8-vec"))))
                )
            )
        )
    )
}

/// Recognize a packed vector base name that may carry a length index, as in (i64-vec N).
pub fn xan_packed_vec_base_p(s: Val) -> Val {
    (
        (s == "i64-vec") ||
        ((s == "i32-vec") || ((s == "u8-vec") || ((s == "f32-vec") || (s == "f64-vec"))))
    )
}

/// Validate the N of a length-indexed vector type: an exact non-negative integer no larger than the type-length cap.
pub fn xan_tylen_lit_p(x: Val) -> Val {
    (numberp(x) && ((!f64p(x)) && ((x >= 0) && (x <= xan_tylen_max()))))
}

/// Map a length-indexed vector base name to the length builtin whose invariant is assumed, or nil to stay fail-closed
/// (f32-vec and f64-vec carry no modelled length fact, matching the verifier's refusal to model float lanes).
pub fn xan_tylen_len_op(s: Val) -> Val {
    if (s == "i64-vec") {
        sym("i64-vec-len")
    } else if (s == "i32-vec") {
        sym("i32-vec-len")
    } else if (s == "u8-vec") {
        sym("u8-vec-len")
    } else if ((s == "vec") || (s == "vector")) {
        sym("vec-len")
    } else {
        None
    }
}

/// Strip a valid leading '!' uniqueness prefix from a container type name and lowercase it.
pub fn xan_unbang_type_str(sym_2: Val) -> Val {
    let s = string_downcase((if symbolp(sym_2) { sym_2.to_string() } else { sym_2 }));
    if ((s.len() > 1) && (al_at(s, 0) == 33)) {
        let base = (&s[1..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        if al_truthy(&(xan_bang_base_p(base))) {
            base
        } else {
            s
        }
    } else {
        s
    }
}

/// Recognize reserved built-in type and keyword names forbidden as type parameter or alias names.
pub fn xan_builtin_type_name_p(s: Val) -> Val {
    (
        (s == "any") ||
        (
            (s == "val") ||
            (
                (s == "t") ||
                (
                    (s == "nil") ||
                    (
                        (s == "_") ||
                        (
                            (s == "i64") ||
                            (
                                (s == "int") ||
                                (
                                    (s == "integer") ||
                                    (
                                        (s == "fixnum") ||
                                        (
                                            (s == "num") ||
                                            (
                                                (s == "number") ||
                                                (
                                                    (s == "f64") ||
                                                    (
                                                        (s == "float") ||
                                                        (
                                                            (s == "bool") ||
                                                            (
                                                                (s == "boolean") ||
                                                                (
                                                                    (s == "str") ||
                                                                    (
                                                                        (s == "string") ||
                                                                        (
                                                                            (s == "sym") ||
                                                                            (
                                                                                (s == "symbol") ||
                                                                                (
                                                                                    (s == "slice") ||
                                                                                    (
                                                                                        (s == "strbuf") ||
                                                                                        (
                                                                                            (s == "ext-bytes") ||
                                                                                            (
                                                                                                (s == "mut-bytes") ||
                                                                                                (
                                                                                                    (s == "f64-vec") ||
                                                                                                    (
                                                                                                        (s == "i64-vec") ||
                                                                                                        (
                                                                                                            (s == "f32-vec") ||
                                                                                                            (
                                                                                                                (s == "i32-vec") ||
                                                                                                                (
                                                                                                                    (s == "u8-vec") ||
                                                                                                                    (
                                                                                                                        (s == "vec") ||
                                                                                                                        (
                                                                                                                            (s == "vector") ||
                                                                                                                            (
                                                                                                                                (s == "pvec") ||
                                                                                                                                (
                                                                                                                                    (s == "map") ||
                                                                                                                                    (
                                                                                                                                        (s == "pid") ||
                                                                                                                                        (
                                                                                                                                            (s == "pair") ||
                                                                                                                                            (
                                                                                                                                                (s == "list") ||
                                                                                                                                                (
                                                                                                                                                    (s == "fn") ||
                                                                                                                                                    (
                                                                                                                                                        (s == "function") ||
                                                                                                                                                        (
                                                                                                                                                            (s == "?") ||
                                                                                                                                                            (
                                                                                                                                                                (s == "or") ||
                                                                                                                                                                (
                                                                                                                                                                    (s == "&rest") ||
                                                                                                                                                                    (
                                                                                                                                                                        (s == "tuple") ||
                                                                                                                                                                        (
                                                                                                                                                                            (s == "future") ||
                                                                                                                                                                            (
                                                                                                                                                                                (s == "values") ||
                                                                                                                                                                                (
                                                                                                                                                                                    (s == "struct") ||
                                                                                                                                                                                    (
                                                                                                                                                                                        (s == "defstruct") ||
                                                                                                                                                                                        (
                                                                                                                                                                                            (s == "data") ||
                                                                                                                                                                                            (
                                                                                                                                                                                                (s == "type") ||
                                                                                                                                                                                                ((s == "module") || ((s == "import") || ((s == "export") || (s == "__xan_nom"))))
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
            )
        )
    )
}

/// Builtin type names a DECLARATION may not take. The Wave-T11 numeric names `num` and `number` are not
/// among them: an explicit user `(struct Num ...)`, `(data Num ...)`, `(type Num i64)` or `(trait (Num a) ...)`
/// shadows the builtin cleanly, exactly as the compiler, `alien-eval` and `lib/semver.aln` expect. Type
/// PARAMETER positions keep using `xan-builtin-type-name-p` and so keep rejecting both names outright.
pub fn xan_decl_reserved_type_name_p(s: Val) -> bool {
    if al_truthy(&(xan_builtin_type_name_p(s))) {
        ((!(s == "num")) && (!(s == "number")))
    } else {
        None
    }
}

/// Check whether a symbol names a built-in Alien primitive or container type.
pub fn xan_known_prim_type_p(sym_2: Val) -> Val {
    if (!symbolp(sym_2)) {
        None
    } else {
        let s = xan_unbang_type_str(sym_2);
        (
            (s == "i64") ||
            (
                (s == "int") ||
                (
                    (s == "integer") ||
                    (
                        (s == "fixnum") ||
                        (
                            (s == "num") ||
                            (
                                (s == "number") ||
                                (
                                    (s == "f64") ||
                                    (
                                        (s == "float") ||
                                        (
                                            (s == "bool") ||
                                            (
                                                (s == "boolean") ||
                                                (
                                                    (s == "str") ||
                                                    (
                                                        (s == "string") ||
                                                        (
                                                            (s == "sym") ||
                                                            (
                                                                (s == "symbol") ||
                                                                (
                                                                    (s == "slice") ||
                                                                    (
                                                                        (s == "strbuf") ||
                                                                        (
                                                                            (s == "ext-bytes") ||
                                                                            (
                                                                                (s == "mut-bytes") ||
                                                                                (
                                                                                    (s == "f64-vec") ||
                                                                                    (
                                                                                        (s == "i64-vec") ||
                                                                                        (
                                                                                            (s == "f32-vec") ||
                                                                                            (
                                                                                                (s == "i32-vec") ||
                                                                                                (
                                                                                                    (s == "u8-vec") ||
                                                                                                    (
                                                                                                        (s == "vec") ||
                                                                                                        (
                                                                                                            (s == "vector") ||
                                                                                                            (
                                                                                                                (s == "pvec") ||
                                                                                                                (
                                                                                                                    (s == "map") ||
                                                                                                                    (
                                                                                                                        (s == "pid") ||
                                                                                                                        (
                                                                                                                            (s == "any") ||
                                                                                                                            (
                                                                                                                                (s == "val") ||
                                                                                                                                ((s == "list") || ((s == "pair") || ((s == "fn") || ((s == "function") || (s == "future")))))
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
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    }
}

/// Return true if x is a bindable name: a symbol other than nil and t.
pub fn xan_name_sym_p(x: Val) -> Val {
    (symbolp(x) && ((!x.is_none()) && (!(al_eq(x, true)))))
}

/// Return true if a token is the '->' return-type separator symbol.
pub fn xan_arrow_sym_p(x: Val) -> Val {
    (symbolp(x) && (x.to_string() == "->"))
}

/// Return true if a symbol begins with '!' (capability annotation or uniqueness sigil).
pub fn xan_sym_bang_p(x: Val) -> Val {
    if symbolp(x) {
        {
            let s = x.to_string();
            ((s.len() > 0) && (al_at(s, 0) == 33))
        }
    } else {
        None
    }
}

/// Validate a lowercased capability name against Alien's static capability set.
pub fn xan_cap_name_valid_p(low: Val) -> Val {
    (
        (low == "io") ||
        (
            (low == "fs-ro") ||
            (
                (low == "fs-rw") ||
                (
                    (low == "fs") ||
                    (
                        (low == "net") ||
                        (
                            (low == "exec") ||
                            (
                                (low == "actors") ||
                                ((low == "jit") || ((low == "try") || ((low == "dyn") || (low == "ffi"))))
                            )
                        )
                    )
                )
            )
        )
    )
}

/// Recognize an effect variable (!e): '!' followed by a non-builtin-cap, non-pure, non-unique-base name.
pub fn xan_eff_var_p(x: Val) -> Val {
    if al_truthy(&(xan_name_sym_p(x))) {
        {
            let raw = x.to_string();
            if (raw.len() > 1) {
                if (al_at(raw, 0) == 33) {
                    if (!al_truthy(&(xan_has_slash_p(raw)))) {
                        {
                            let low = string_downcase((&raw[1..raw.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
                            (
                                (!(low == "pure")) &&
                                ((!al_truthy(&(xan_cap_name_valid_p(low)))) && (!al_truthy(&(xan_bang_base_p(low)))))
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
        }
    } else {
        None
    }
}

/// Detect whether a header token is a capability annotation (!cap or (!cap ...)).
pub fn xan_cap_form_p(c0: Val) -> Val {
    al_or(xan_sym_bang_p(c0), || (if pairp(c0) { xan_sym_bang_p(head(c0)) } else { None }))
}

/// Parse a single capability symbol or in-scope effect variable, rejecting removed !pure and undeclared effects.
pub fn xan_parse_one_cap(sym_2: Val, ep_set: Val) -> Val {
    if (!symbolp(sym_2)) {
        xan_err_cat("Unknown capability annotation: ", sym_2.to_string())
    } else {
        let raw = sym_2.to_string();
        if ((raw.len() < 2) || (!(al_at(raw, 0) == 33))) {
            xan_err_cat("Unknown capability annotation: ", raw)
        } else {
            let low = string_downcase((&raw[1..raw.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
            if (low == "pure") {
                cons(None, "Capability error: functions are pure by default; !pure is removed")
            } else if al_truthy(&(xan_cap_name_valid_p(low))) {
                cons(true, low)
            } else if (al_truthy(&(xan_eff_var_p(sym_2))) && (!ep_set.is_none()) && ep_set.contains_key(sym_2)) {
                cons(true, string_downcase(raw))
            } else {
                xan_err_cat("Unknown capability annotation: ", raw)
            }
        }
    }
}

/// Validate and format a parenthesized list of capability annotations and in-scope effect variables.
pub fn xan_parse_cap_list_loop(xs: Val, hasother: Val, acc: Val, ep_set: Val) -> Val {
    if xs.is_none() {
        if hasother.is_none() {
            cons(None, "Unknown capability annotation: empty capability list")
        } else {
            cons(true, vec![sym("effect"), None, bytes_concat(reverse(cons(")", acc)))])
        }
    } else if (!pairp(xs)) {
        cons(None, "Unknown capability annotation: invalid capability list")
    } else {
        xan_let_ok((pr(xan_parse_one_cap(head(xs), ep_set)))(), {
            let sep = (if tail(acc).is_none() { "" } else { " " });
            let nacc = cons(head(xs).to_string(), cons(sep, acc));
            xan_parse_cap_list_loop(tail(xs), true, nacc, ep_set)
        })
    }
}

/// Parse a function header capability clause into (vec cap-mode cap-err cap-spec).
pub fn xan_parse_fn_cap_spec(c0: Val, ep_set: Val) -> Val {
    if symbolp(c0) {
        let pr = xan_parse_one_cap(c0, ep_set);
        if head(pr).is_none() {
            vec![sym("effect"), tail(pr), c0.to_string()]
        } else {
            vec![sym("effect"), None, c0.to_string()]
        }
    } else if (pairp(c0) && al_truthy(&(xan_proper_list_p(c0)))) {
        let res = xan_parse_cap_list_loop(c0, None, vec!["("], ep_set);
        if head(res).is_none() {
            vec![sym("effect"), tail(res), ""]
        } else {
            tail(res)
        }
    } else {
        vec![sym("effect"), "Unknown capability annotation: invalid capability spec", ""]
    }
}

/// Validate every item in a non-empty (fn (...) R (!c1 !e ...)) effect list (rejecting !pure and undeclared !e).
pub fn xan_valid_fn_eff_list_p(xs: Val, ep_set: Val) -> Val {
    if xs.is_none() {
        true
    } else if (!pairp(xs)) {
        None
    } else {
        let c = head(xs);
        if (!symbolp(c)) {
            None
        } else {
            let raw = c.to_string();
            if ((raw.len() < 2) || (!(al_at(raw, 0) == 33))) {
                None
            } else {
                let low = string_downcase((&raw[1..raw.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
                if (al_truthy(&(xan_cap_name_valid_p(low))) ||
                    (al_truthy(&(xan_eff_var_p(c))) && (!ep_set.is_none()) && ep_set.contains_key(c))) {
                    xan_valid_fn_eff_list_p(tail(xs), ep_set)
                } else {
                    None
                }
            }
        }
    }
}

/// Validate the 3rd effect argument of (fn (A ...) R eff): (), !pure, !cap/!e, or (!c1 !e ...).
pub fn xan_valid_fn_eff_p(eff: Val, ep_set: Val) -> Val {
    if eff.is_none() {
        true
    } else if symbolp(eff) {
        let raw = eff.to_string();
        if ((raw.len() < 2) || (!(al_at(raw, 0) == 33))) {
            None
        } else {
            let low = string_downcase((&raw[1..raw.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
            if (low == "pure") {
                true
            } else {
                al_or(
                    xan_cap_name_valid_p(low),
                    || if al_truthy(&(xan_eff_var_p(eff))) {
                        ((!ep_set.is_none()) && ep_set.contains_key(eff))
                    } else {
                        None
                    }
                )
            }
        }
    } else if (pairp(eff) && al_truthy(&(xan_proper_list_p(eff)))) {
        xan_valid_fn_eff_list_p(eff, ep_set)
    } else {
        None
    }
}

/// Compare two strings lexicographically by byte value for deterministic effect-set canonicalization.
pub fn xan_str_lt_loop(a: Val, b: Val, i: Val, na: Val, nb: Val) -> Val {
    if ((i >= na) && (i >= nb)) {
        None
    } else if (i >= na) {
        true
    } else if (i >= nb) {
        None
    } else if (al_at(a, i) < al_at(b, i)) {
        true
    } else if (al_at(a, i) > al_at(b, i)) {
        None
    } else {
        xan_str_lt_loop(a, b, al_wrap((i + 1)), na, nb)
    }
}

/// Insert a lowercased effect name into a strictly sorted deduplicated list.
pub fn xan_insert_str_sorted(s: Val, xs: Val) -> Val {
    if xs.is_none() {
        vec![s]
    } else if (s == head(xs)) {
        xs
    } else if al_truthy(&(xan_str_lt_loop(s, head(xs), 0, s.len(), head(xs).len()))) {
        cons(s, xs)
    } else {
        cons(head(xs), xan_insert_str_sorted(s, tail(xs)))
    }
}

/// Fold a list of validated effect tokens into a sorted deduplicated list of lowercased effect names.
pub fn xan_norm_fn_eff_list(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xan_norm_fn_eff_list(tail(xs), xan_insert_str_sorted(string_downcase(head(xs).to_string()), acc))
    }
}

/// Recognize the ':when' guard keyword inside match clauses.
pub fn xan_when_kw_p(x: Val) -> Val {
    (symbolp(x) && (string_downcase(x.to_string()) == ":when"))
}

/// Decompose a match clause into validity flag, pattern, optional :when guard, and body expressions.
pub fn xan_split_match_clause(cl: Val) -> Val {
    if ((!pairp(cl)) || (!al_truthy(&(xan_proper_list_p(cl))))) {
        vec![None, None, None, None, None]
    } else {
        let pat = head(cl);
        let rest = tail(cl);
        if (pairp(rest) && al_truthy(&(xan_when_kw_p(head(rest))))) {
            if (pairp(tail(rest)) && pairp(tail(tail(rest)))) {
                vec![true, pat, true, nth(1, rest), tail(tail(rest))]
            } else {
                vec![None, None, None, None, None]
            }
        } else if rest.is_none() {
            vec![None, None, None, None, None]
        } else {
            vec![true, pat, None, true, rest]
        }
    }
}

/// Recognize all Alien special forms and top-level keywords that cannot be redefined or used as bare values.
pub fn xan_special_head_p(op: Val) -> Val {
    al_or(xan_pure_special_p(op), || xan_special_decl_head_p(op))
}

/// Recognize the non-expression special heads: ->>, definition, declaration, module, and contract keywords.
// local
fn xan_special_decl_head_p(op: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("->>") {
        true
    } else if __xar_case_k == sym("def") {
        true
    } else if __xar_case_k == sym("defun") {
        true
    } else if __xar_case_k == sym("def-") {
        true
    } else if __xar_case_k == sym("defun-local") {
        true
    } else if __xar_case_k == sym("struct") {
        true
    } else if __xar_case_k == sym("defstruct") {
        true
    } else if __xar_case_k == sym("data") {
        true
    } else if __xar_case_k == sym("law") {
        true
    } else if __xar_case_k == sym("bidi-law") {
        true
    } else if __xar_case_k == sym("verify-theorem") {
        true
    } else if __xar_case_k == sym("module") {
        true
    } else if __xar_case_k == sym("import") {
        true
    } else if __xar_case_k == sym("export") {
        true
    } else if __xar_case_k == sym("extern-c") {
        true
    } else if __xar_case_k == sym("export-c") {
        true
    } else if __xar_case_k == sym("requires") {
        true
    } else if __xar_case_k == sym("ensures") {
        true
    } else if __xar_case_k == sym("decreases") {
        true
    } else {
        None
    }
}

/// Recognize all top-level and module-level function definition heads.
pub fn xan_def_head_p(hd: Val) -> Val {
    (
        al_eq(hd, sym("def")) ||
        (al_eq(hd, sym("defun")) || (al_eq(hd, sym("def-")) || al_eq(hd, sym("defun-local"))))
    )
}

/// Recognize pure special forms permitted inside verified pure expressions.
pub fn xan_pure_special_p(op: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("quote") {
        true
    } else if __xar_case_k == sym("__xa_vec_lit") {
        true
    } else if __xar_case_k == sym("__xan_float") {
        true
    } else if __xar_case_k == sym("if") {
        true
    } else if __xar_case_k == sym("let") {
        true
    } else if __xar_case_k == sym("par-let") {
        true
    } else if __xar_case_k == sym("let*") {
        true
    } else if __xar_case_k == sym("mv-let") {
        true
    } else if __xar_case_k == sym("bind") {
        true
    } else if __xar_case_k == sym("values") {
        true
    } else if __xar_case_k == sym("progn") {
        true
    } else if __xar_case_k == sym("with-arena") {
        true
    } else if __xar_case_k == sym("and") {
        true
    } else if __xar_case_k == sym("or") {
        true
    } else if __xar_case_k == sym("cond") {
        true
    } else if __xar_case_k == sym("case") {
        true
    } else if __xar_case_k == sym("match") {
        true
    } else if __xar_case_k == sym("lambda") {
        true
    } else {
        None
    }
}

/// Identify effectful, mutating, concurrency, dynamic-dispatch, and unmodeled float-reduction ops forbidden in pure code.
pub fn xan_impure_op_p(sym_2: Val) -> Val {
    if (!symbolp(sym_2)) {
        None
    } else {
        let raw = string_downcase(sym_2.to_string());
        let s = if ((raw.len() > 7) &&
                ((&raw[0..7] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__xa_b_")) {
            (&raw[7..raw.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            raw
        };
        (
            (s == "defvar") ||
            (
                (s == "setq") ||
                (
                    (s == "while") ||
                    (
                        (s == "print") ||
                        (
                            (s == "print-err") ||
                            (
                                (s == "write-stdout") ||
                                (
                                    (s == "read-file") ||
                                    (
                                        (s == "write-file") ||
                                        (
                                            (s == "append-file") ||
                                            (
                                                (s == "bytes-write-file") ||
                                                (
                                                    (s == "bytes-patch-u32") ||
                                                    (
                                                        (s == "read-line") ||
                                                        (
                                                            (s == "mmap-file") ||
                                                            (
                                                                (s == "cli-args") ||
                                                                (
                                                                    (s == "spawn") ||
                                                                    (
                                                                        (s == "pmap") ||
                                                                        (
                                                                            (s == "pmap-vec") ||
                                                                            (
                                                                                (s == "pfold") ||
                                                                                (
                                                                                    (s == "par-run") ||
                                                                                    (
                                                                                        (s == "future") ||
                                                                                        (
                                                                                            (s == "force") ||
                                                                                            (
                                                                                                (s == "futurep") ||
                                                                                                (
                                                                                                    (s == "spawn-future") ||
                                                                                                    (
                                                                                                        (s == "await") ||
                                                                                                        (
                                                                                                            (s == "self") ||
                                                                                                            (
                                                                                                                (s == "send") ||
                                                                                                                (
                                                                                                                    (s == "recv") ||
                                                                                                                    (
                                                                                                                        (s == "recv-timeout") ||
                                                                                                                        (
                                                                                                                            (s == "recv-match") ||
                                                                                                                            (
                                                                                                                                (s == "monitor") ||
                                                                                                                                (
                                                                                                                                    (s == "demonitor") ||
                                                                                                                                    (
                                                                                                                                        (s == "make-pid") ||
                                                                                                                                        (
                                                                                                                                            (s == "spawn-link") ||
                                                                                                                                            (
                                                                                                                                                (s == "spawn-monitor") ||
                                                                                                                                                (
                                                                                                                                                    (s == "trap-exit") ||
                                                                                                                                                    (
                                                                                                                                                        (s == "__xa_recv_stash_take") ||
                                                                                                                                                        (
                                                                                                                                                            (s == "__xa_recv_stash_put") ||
                                                                                                                                                            (
                                                                                                                                                                (s == "__xa_recv_deadline") ||
                                                                                                                                                                (
                                                                                                                                                                    (s == "__xa_recv_mbox_raw") ||
                                                                                                                                                                    (
                                                                                                                                                                        (s == "xa-write-elf-raw") ||
                                                                                                                                                                        (
                                                                                                                                                                            (s == "xa-try") ||
                                                                                                                                                                            (
                                                                                                                                                                                (s == "error") ||
                                                                                                                                                                                (
                                                                                                                                                                                    (s == "return-val") ||
                                                                                                                                                                                    (
                                                                                                                                                                                        (s == "catch-return") ||
                                                                                                                                                                                        (
                                                                                                                                                                                            (s == "apply") ||
                                                                                                                                                                                            (
                                                                                                                                                                                                (s == "funcall") ||
                                                                                                                                                                                                (
                                                                                                                                                                                                    (s == "map-fold") ||
                                                                                                                                                                                                    (
                                                                                                                                                                                                        (s == "sys-argv") ||
                                                                                                                                                                                                        (
                                                                                                                                                                                                            (s == "sys-stat") ||
                                                                                                                                                                                                            (
                                                                                                                                                                                                                (s == "sys-lstat") ||
                                                                                                                                                                                                                (
                                                                                                                                                                                                                    (s == "sys-readlink") ||
                                                                                                                                                                                                                    (
                                                                                                                                                                                                                        (s == "sys-getcwd") ||
                                                                                                                                                                                                                        (
                                                                                                                                                                                                                            (s == "sys-mkdir") ||
                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                (s == "sys-rename") ||
                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                    (s == "sys-unlink") ||
                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                        (s == "sys-time-ns") ||
                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                            (s == "sys-wall-seconds") ||
                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                (s == "sys-readdir") ||
                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                    (s == "sys-exec") ||
                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                        (s == "proc-spawn") ||
                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                            (s == "proc-write") ||
                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                (s == "proc-read-line") ||
                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                    (s == "proc-wait") ||
                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                        (s == "unix-listen") ||
                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                            (s == "unix-accept") ||
                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                (s == "unix-connect") ||
                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                    (s == "unix-read-line") ||
                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                        (s == "unix-read-line-bounded") ||
                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                            (s == "unix-write") ||
                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                (s == "unix-write-bounded") ||
                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                    (s == "unix-close") ||
                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                        (s == "node-listen") ||
                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                            (s == "node-connect") ||
                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                (s == "xa-jit-call") ||
                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                    (s == "xa-jit-sandbox") ||
                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                        (s == "xa-jit-sandbox-stats") ||
                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                            (s == "xa-jit-sandbox-isolated") ||
                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                (s == "f64-vec-make") ||
                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                    (s == "f64-vec-from-list") ||
                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                        (s == "f64-vec-len") ||
                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                            (s == "f64-vec-ref") ||
                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                (s == "f64-vec-set") ||
                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                    (s == "f64-vec-add") ||
                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                        (s == "f64-vec-mul") ||
                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                            (s == "f64-vec-scale") ||
                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                (s == "f64-vec-axpy") ||
                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                    (s == "f64-vec-dot") ||
                                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                                        (s == "f64-vec-sum") ||
                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                            (s == "f32-vec-dot") ||
                                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                                (s == "f32-vec-sum") ||
                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                    (s == "ffi-ptr-add") ||
                                                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                                                        (s == "ffi-read-bytes") ||
                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                            (s == "ffi-write-bytes") ||
                                                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                                                (s == "ffi-read-str") ||
                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                    (s == "ffi-read-cstr") ||
                                                                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                                                                        (s == "ffi-read-i64") ||
                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                            (s == "ffi-read-i64-fx") ||
                                                                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                                                                (s == "ffi-write-i64") ||
                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                    (s == "ffi-read-i32") ||
                                                                                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                                                                                        (s == "ffi-read-u32") ||
                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                            (s == "ffi-write-i32") ||
                                                                                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                                                                                (s == "ffi-read-f64") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                    (s == "ffi-write-f64") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                                                                                                        (s == "ffi-read-f32") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                            (s == "ffi-write-f32") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                                                                                                (s == "ffi-read-u32-be") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                    (s == "ffi-write-u32-be") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                                                                                                                        (s == "ffi-read-u64-be") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                            (s == "ffi-write-u64-be") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                (s == "ffi-read-u8") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                    (s == "ffi-write-u8") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (s == "ffi-memcpy") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                            (s == "ffi-memset") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (s == "ffi-find-json-special") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    (s == "ffi-skip-json-ws") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (s == "ffi-span-eq") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            (s == "ffi-memeq") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (s == "ffi-copy-at") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    (s == "ffi-scan-copy-json-str") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (s == "ffi-parse-i64-to") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            (s == "ffi-parse-f64-to") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (s == "ffi-read-leb128-to") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    (s == "ffi-read-zigzag-to") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (s == "ffi-read-zigzag-array") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            (s == "ffi-write-i64-dec") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (s == "ffi-write-leb128") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    (s == "ffi-write-zigzag") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (s == "ffi-write-zigzag-from") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            (s == "ffi-write-zigzag-array") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (s == "ffi-read-f64-vec") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    (s == "ffi-read-f64-vec-into!") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (s == "ffi-write-f64-vec") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            (s == "ffi-read-i64-vec") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (s == "ffi-write-i64-vec") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    (s == "ffi-f64-dot-ptr") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (s == "ffi-f64-dot-norm-ptr") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            (s == "ffi-alloc-buf") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (s == "ffi-free-buf") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    (s == "ffi-state-get") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (s == "ffi-state-set") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            (s == "ffi-secret-alloc") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (s == "ffi-zeroize!") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    (s == "ffi-aes128-gcm-seal") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (s == "ffi-aes128-gcm-open") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            (s == "ffi-aes256-gcm-seal") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (s == "ffi-aes256-gcm-open") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    (s == "ffi-chacha20-poly1305-seal") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (s == "ffi-chacha20-poly1305-open") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            (s == "ffi-sha256") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (s == "ffi-hmac-sha256") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    (s == "ffi-ext-bytes-wrap") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (s == "mut-bytes-set-u8!") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            (s == "mut-bytes-set-u16!") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (s == "mut-bytes-set-u32!") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    (s == "mut-bytes-set-i64!") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (s == "mut-bytes-fill!") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            (s == "mut-bytes-copy-from!") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (s == "mut-bytes-swizzle4!") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    (s == "mut-bytes-color-conv!") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (s == "mut-bytes-png-unfilter-row!") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            (s == "mut-bytes-yuv420-to-rgba!") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (s == "sys-fd-read-ptr") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    (s == "sys-fd-read-exact-ptr") ||
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    ((s == "sys-fd-write-ptr") || ((s == "sys-fd-read-bytes") || (s == "sys-fd-write-bytes")))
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
}

/// Allowlist of pure built-in functions permitted during the static purity audit.
pub fn xan_pure_builtin_p(op: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("+") {
        true
    } else if __xar_case_k == sym("-") {
        true
    } else if __xar_case_k == sym("*") {
        true
    } else if __xar_case_k == sym("/") {
        true
    } else if __xar_case_k == sym("mod") {
        true
    } else if __xar_case_k == sym("fx+") {
        true
    } else if __xar_case_k == sym("fx-") {
        true
    } else if __xar_case_k == sym("fx*") {
        true
    } else if __xar_case_k == sym("fx/") {
        true
    } else if __xar_case_k == sym("fxmod") {
        true
    } else if __xar_case_k == sym("fxand") {
        true
    } else if __xar_case_k == sym("fxor") {
        true
    } else if __xar_case_k == sym("fxxor") {
        true
    } else if __xar_case_k == sym("fxshl") {
        true
    } else if __xar_case_k == sym("fxshr") {
        true
    } else if __xar_case_k == sym("<") {
        true
    } else if __xar_case_k == sym(">") {
        true
    } else if __xar_case_k == sym("<=") {
        true
    } else if __xar_case_k == sym(">=") {
        true
    } else if __xar_case_k == sym("=") {
        true
    } else if __xar_case_k == sym("fx<") {
        true
    } else if __xar_case_k == sym("fx>") {
        true
    } else if __xar_case_k == sym("fx<=") {
        true
    } else if __xar_case_k == sym("fx>=") {
        true
    } else if __xar_case_k == sym("fx=") {
        true
    } else if __xar_case_k == sym("eq") {
        true
    } else if __xar_case_k == sym("equal") {
        true
    } else if __xar_case_k == sym("cons") {
        true
    } else if __xar_case_k == sym("car") {
        true
    } else if __xar_case_k == sym("cdr") {
        true
    } else if __xar_case_k == sym("cadr") {
        true
    } else if __xar_case_k == sym("cddr") {
        true
    } else if __xar_case_k == sym("caar") {
        true
    } else if __xar_case_k == sym("cdar") {
        true
    } else if __xar_case_k == sym("list") {
        true
    } else if __xar_case_k == sym("append") {
        true
    } else if __xar_case_k == sym("reverse") {
        true
    } else if __xar_case_k == sym("length") {
        true
    } else if __xar_case_k == sym("nth") {
        true
    } else if __xar_case_k == sym("assoc") {
        true
    } else if __xar_case_k == sym("member") {
        true
    } else if __xar_case_k == sym("null") {
        true
    } else if __xar_case_k == sym("not") {
        true
    } else if __xar_case_k == sym("pairp") {
        true
    } else if __xar_case_k == sym("numberp") {
        true
    } else if __xar_case_k == sym("symbolp") {
        true
    } else if __xar_case_k == sym("stringp") {
        true
    } else if __xar_case_k == sym("fixnump") {
        true
    } else if __xar_case_k == sym("vecp") {
        true
    } else if __xar_case_k == sym("pvecp") {
        true
    } else if __xar_case_k == sym("mapp") {
        true
    } else if __xar_case_k == sym("pidp") {
        true
    } else if __xar_case_k == sym("f64p") {
        true
    } else if __xar_case_k == sym("slicep") {
        true
    } else if __xar_case_k == sym("strbufp") {
        true
    } else if __xar_case_k == sym("ext-bytes-p") {
        true
    } else if __xar_case_k == sym("mut-bytes-p") {
        true
    } else if __xar_case_k == sym("functionp") {
        true
    } else if __xar_case_k == sym("i64-vecp") {
        true
    } else if __xar_case_k == sym("f64-vecp") {
        true
    } else if __xar_case_k == sym("f32-vecp") {
        true
    } else if __xar_case_k == sym("i32-vecp") {
        true
    } else if __xar_case_k == sym("u8-vecp") {
        true
    } else if __xar_case_k == sym("vec") {
        true
    } else if __xar_case_k == sym("vec-make") {
        true
    } else if __xar_case_k == sym("vec-ref") {
        true
    } else if __xar_case_k == sym("vec-set") {
        true
    } else if __xar_case_k == sym("vec-len") {
        true
    } else if __xar_case_k == sym("vec-get-or") {
        true
    } else if __xar_case_k == sym("vec-append") {
        true
    } else if __xar_case_k == sym("vec-push") {
        true
    } else if __xar_case_k == sym("vec-sub") {
        true
    } else if __xar_case_k == sym("vec-take") {
        true
    } else if __xar_case_k == sym("vec-drop") {
        true
    } else if __xar_case_k == sym("vec-tail") {
        true
    } else if __xar_case_k == sym("pvec-empty") {
        true
    } else if __xar_case_k == sym("pvec-len") {
        true
    } else if __xar_case_k == sym("pvec-ref") {
        true
    } else if __xar_case_k == sym("pvec-set") {
        true
    } else if __xar_case_k == sym("pvec-push") {
        true
    } else if __xar_case_k == sym("pvec-get-or") {
        true
    } else if __xar_case_k == sym("list-head-or") {
        true
    } else if __xar_case_k == sym("try-parse-lisp") {
        true
    } else if __xar_case_k == sym("i64-vec-make") {
        true
    } else if __xar_case_k == sym("i64-vec-from-list") {
        true
    } else if __xar_case_k == sym("i64-vec-len") {
        true
    } else if __xar_case_k == sym("i64-vec-ref") {
        true
    } else if __xar_case_k == sym("i64-vec-set") {
        true
    } else if __xar_case_k == sym("i64-vec-sum") {
        true
    } else if __xar_case_k == sym("f32-vec-make") {
        true
    } else if __xar_case_k == sym("f32-vec-from-list") {
        true
    } else if __xar_case_k == sym("f32-vec-len") {
        true
    } else if __xar_case_k == sym("f32-vec-ref") {
        true
    } else if __xar_case_k == sym("f32-vec-set") {
        true
    } else if __xar_case_k == sym("f32-vec-add") {
        true
    } else if __xar_case_k == sym("f32-vec-scale") {
        true
    } else if __xar_case_k == sym("i32-vec-make") {
        true
    } else if __xar_case_k == sym("i32-vec-from-list") {
        true
    } else if __xar_case_k == sym("i32-vec-len") {
        true
    } else if __xar_case_k == sym("i32-vec-ref") {
        true
    } else if __xar_case_k == sym("i32-vec-set") {
        true
    } else if __xar_case_k == sym("i32-vec-add") {
        true
    } else if __xar_case_k == sym("i32-vec-dot") {
        true
    } else if __xar_case_k == sym("i32-vec-sum") {
        true
    } else if __xar_case_k == sym("u8-vec-make") {
        true
    } else if __xar_case_k == sym("u8-vec-from-list") {
        true
    } else if __xar_case_k == sym("u8-vec-len") {
        true
    } else if __xar_case_k == sym("u8-vec-ref") {
        true
    } else if __xar_case_k == sym("u8-vec-set") {
        true
    } else if __xar_case_k == sym("u8-vec-find") {
        true
    } else if __xar_case_k == sym("u8-vec-sum") {
        true
    } else if __xar_case_k == sym("make-map") {
        true
    } else if __xar_case_k == sym("map") {
        true
    } else if __xar_case_k == sym("map-get") {
        true
    } else if __xar_case_k == sym("map-get-or") {
        true
    } else if __xar_case_k == sym("map-put") {
        true
    } else if __xar_case_k == sym("map-has") {
        true
    } else if __xar_case_k == sym("map-del") {
        true
    } else if __xar_case_k == sym("map-len") {
        true
    } else if __xar_case_k == sym("get") {
        true
    } else if __xar_case_k == sym("get-or") {
        true
    } else if __xar_case_k == sym("put") {
        true
    } else if __xar_case_k == sym("has") {
        true
    } else if __xar_case_k == sym("del") {
        true
    } else if __xar_case_k == sym("string-length") {
        true
    } else if __xar_case_k == sym("string-append") {
        true
    } else if __xar_case_k == sym("cat") {
        true
    } else if __xar_case_k == sym("substring") {
        true
    } else if __xar_case_k == sym("sub") {
        true
    } else if __xar_case_k == sym("char-code-at") {
        true
    } else if __xar_case_k == sym("byte") {
        true
    } else if __xar_case_k == sym("symbol-to-string") {
        true
    } else if __xar_case_k == sym("string-to-symbol") {
        true
    } else if __xar_case_k == sym("sym") {
        true
    } else if __xar_case_k == sym("number-to-string") {
        true
    } else if __xar_case_k == sym("str") {
        true
    } else if __xar_case_k == sym("string-to-number") {
        true
    } else if __xar_case_k == sym("int") {
        true
    } else if __xar_case_k == sym("f64") {
        true
    } else if __xar_case_k == sym("len") {
        true
    } else if __xar_case_k == sym("at") {
        true
    } else {
        None
    }
}

/// Reserve the native byte and word primitives without treating them as proved or exempting their range checks.
pub fn xan_reserved_op_p(sym_2: Val) -> Val {
    al_or(
        xan_special_head_p(sym_2),
        || al_or(
            xan_pure_builtin_p(sym_2),
            || al_or(
                xan_impure_op_p(sym_2),
                || if al_eq(sym_2, sym("bytes-find-non-ascii")) {
                    true
                } else {
                    if al_eq(sym_2, sym("u8-vec-copy-str")) {
                        true
                    } else {
                        {
                            let __xar_case_k = sym_2;
                            if __xar_case_k == sym("u8-vec-copy-str-2d") || __xar_case_k == sym("u8-vec-blit-2d") || __xar_case_k == sym("bytes-find-html-special") || __xar_case_k == sym("bytes-u16-at") || __xar_case_k == sym("bytes-u56-at") || __xar_case_k == sym("bytes-u16be-at") || __xar_case_k == sym("bytes-u32be-at") || __xar_case_k == sym("fxmulhi") || __xar_case_k == sym("strbuf-push-u16!") || __xar_case_k == sym("strbuf-push-u32!") || __xar_case_k == sym("strbuf-push-u56!") || __xar_case_k == sym("strbuf-push-u64!") || __xar_case_k == sym("bytes-f64-at") || __xar_case_k == sym("bytes-f32-at") || __xar_case_k == sym("bytes-f64be-at") || __xar_case_k == sym("bytes-ascii-upcase") || __xar_case_k == sym("bytes-ascii-downcase") || __xar_case_k == sym("bytes-xxh32") || __xar_case_k == sym("bytes-xxh64") || __xar_case_k == sym("bytes-xxh64-low") || __xar_case_k == sym("strbuf-push-f64!") || __xar_case_k == sym("strbuf-push-f32!") || __xar_case_k == sym("vec-make") || __xar_case_k == sym("f64->bits") || __xar_case_k == sym("bits->f64") || __xar_case_k == sym("f64-fma") || __xar_case_k == sym("f32-fma") || __xar_case_k == sym("f64-floor") || __xar_case_k == sym("f64-ceil") || __xar_case_k == sym("f64-trunc") || __xar_case_k == sym("f16-bits->f32") || __xar_case_k == sym("f32->f16-bits") || __xar_case_k == sym("i64-popcnt") || __xar_case_k == sym("i64-ctz") || __xar_case_k == sym("i64-clz") || __xar_case_k == sym("crc32-ieee-str") || __xar_case_k == sym("crc32-ieee-u8-vec") || __xar_case_k == sym("adler32-update") || __xar_case_k == sym("adler32-combine") || __xar_case_k == sym("u8-vec-u16-at") || __xar_case_k == sym("u8-vec-u32-at") || __xar_case_k == sym("u8-vec-u56-at") || __xar_case_k == sym("u8-vec-set-u16") || __xar_case_k == sym("u8-vec-set-u32") || __xar_case_k == sym("u8-vec-set-u56") || __xar_case_k == sym("u8-vec-copy") || __xar_case_k == sym("u8-vec-fill") || __xar_case_k == sym("u8-vec-eq-range") {
                                true
                            } else {
                                None
                            }
                        }
                    }
                }
            )
        )
    )
}

/// Module name validation & flattening
/// Validate the leading ASCII letter or underscore of a module-name path segment.
pub fn xan_mod_seg_start_p(c: Val) -> Val {
    (((c >= 65) && (c <= 90)) || (((c >= 97) && (c <= 122)) || (c == 95)))
}

/// Validate subsequent characters (letter, digit, underscore, hyphen) in a module-name segment.
pub fn xan_mod_seg_char_p(c: Val) -> Val {
    al_or(xan_mod_seg_start_p(c), || (((c >= 48) && (c <= 57)) || (c == 45)))
}

/// Validate dot-separated module name segments (up to 8 segments, no empty segments).
pub fn xan_mod_valid_name_loop(s: Val, i: Val, n: Val, seg_len: Val, seg_cnt: Val) -> Val {
    if (i >= n) {
        ((seg_len > 0) && (seg_cnt <= 8))
    } else {
        let c = al_at(s, i);
        if (c == 46) {
            if ((seg_len == 0) || (seg_cnt >= 8)) {
                None
            } else {
                xan_mod_valid_name_loop(s, al_wrap((i + 1)), n, 0, al_wrap((seg_cnt + 1)))
            }
        } else if (seg_len == 0) {
            if al_truthy(&(xan_mod_seg_start_p(c))) {
                xan_mod_valid_name_loop(s, al_wrap((i + 1)), n, 1, seg_cnt)
            } else {
                None
            }
        } else if al_truthy(&(xan_mod_seg_char_p(c))) {
            xan_mod_valid_name_loop(s, al_wrap((i + 1)), n, al_wrap((seg_len + 1)), seg_cnt)
        } else {
            None
        }
    }
}

/// Validate module name syntax (1..64 chars, valid dot-separated segments, no path traversal).
pub fn xan_mod_valid_name_p(s: Val) -> Val {
    if stringp(s) {
        if (s.len() >= 1) {
            (if (s.len() <= 64) { xan_mod_valid_name_loop(s, 0, s.len(), 0, 1) } else { None })
        } else {
            None
        }
    } else {
        None
    }
}

/// Find the index of the final '/' byte in a symbol/module string, or -1 if none.
pub fn xan_last_slash_loop(s: Val, i: Val, last: Val) -> Val {
    if (i >= s.len()) {
        last
    } else {
        xan_last_slash_loop(s, al_wrap((i + 1)), (if (al_at(s, i) == 47) { i } else { last }))
    }
}

/// Return true if a string contains a '/' qualified-reference separator.
pub fn xan_has_slash_p(s: Val) -> Val {
    (xan_last_slash_loop(s, 0, -1) >= 0)
}

/// Construct the flattened module-qualified symbol <module>__<name>.
pub fn xan_mod_qual_sym(mname: Val, name: Val) -> Val {
    string_to_symbol(concat(mname, "__", name))
}

/// Fast-path check for whether a program contains any top-level module or import forms.
pub fn xan_mod_has_forms_p(forms: Val) -> Val {
    if forms.is_none() {
        None
    } else {
        let f = head(forms);
        if (pairp(f) &&
            symbolp(head(f)) &&
            (al_eq(head(f), sym("module")) || al_eq(head(f), sym("import")))) {
            true
        } else {
            xan_mod_has_forms_p(tail(forms))
        }
    }
}

/// Parse a plain or parameterized struct/data/type header into (name . type-params).
pub fn xan_parse_type_header(hdr: Val) -> Val {
    if al_truthy(&(xan_name_sym_p(hdr))) {
        cons(hdr, None)
    } else if (pairp(hdr) &&
        al_truthy(&(xan_proper_list_p(hdr))) &&
        (xan_proper_list_len(hdr) >= 2) &&
        al_truthy(&(xan_name_sym_p(head(hdr)))) &&
        al_truthy(&(xan_all_symbols_p(tail(hdr))))) {
        hdr
    } else {
        None
    }
}

/// Every entry of a def header's parameter list is a bare type or effect parameter, or a Wave-T9C
/// `(tyvar Trait ...)` trait-constraint entry; anything else leaves the header unreadable.
pub fn xan_hdr_params_ok_p(ps: Val) -> Val {
    if ps.is_none() {
        true
    } else if (!pairp(ps)) {
        None
    } else if xan_hdr_param_tv(head(ps)).is_none() {
        None
    } else {
        xan_hdr_params_ok_p(tail(ps))
    }
}

/// Parse a plain or polymorphic def/defun/def- header into (name . type-params). Unlike a struct or data
/// header, a def header may also bind a constrained type parameter, so `(mx (a Ord))` is read here.
pub fn xan_parse_def_header(hdr: Val) -> Val {
    if (symbolp(hdr) && (!hdr.is_none()) && (!(al_eq(hdr, true)))) {
        cons(hdr, None)
    } else if (pairp(hdr) &&
        al_truthy(&(xan_proper_list_p(hdr))) &&
        (xan_proper_list_len(hdr) >= 2) &&
        symbolp(head(hdr)) &&
        (!head(hdr).is_none()) &&
        (!(al_eq(head(hdr), true))) &&
        al_truthy(&(xan_hdr_params_ok_p(tail(hdr))))) {
        hdr
    } else {
        None
    }
}

/// Split a def header's parameter tail at a Wave-T15 `:where` keyword into `(cons pre post)`: `post` is nil
/// without one and the `(:where c ...)` tail with one, so module flattening can read both halves.
pub fn xan_mod_where_split(ps: Val, acc: Val) -> Val {
    if (!pairp(ps)) {
        cons(reverse(acc), None)
    } else if al_eq(head(ps), sym(":where")) {
        cons(reverse(acc), ps)
    } else {
        xan_mod_where_split(tail(ps), cons(head(ps), acc))
    }
}

/// Read a def header that may carry a `:where` tail: `(cons hdr post)` with `hdr` the pre-`:where` header as
/// xan-parse-def-header reads it (nil when unreadable) and `post` the `(:where ...)` tail or nil.
pub fn xan_mod_parse_where_hdr(h: Val) -> Val {
    if (pairp(h) && al_truthy(&(xan_proper_list_p(h)))) {
        let sp = xan_mod_where_split(tail(h), None);
        cons(
            xan_parse_def_header((if head(sp).is_none() { head(h) } else { cons(head(h), head(sp)) })),
            tail(sp)
        )
    } else {
        cons(xan_parse_def_header(h), None)
    }
}

/// Tail-recursively validate generic/function type parameters against builtins, sigils, slashes, and duplicates,
/// admitting Wave-T9B effect binders (!e) alongside value type parameters.
pub fn xan_validate_tparams_loop(tps: Val, seen: Val, ctx: Val) -> Val {
    if tps.is_none() {
        cons(true, None)
    } else {
        let tp = head(tps);
        if ((!symbolp(tp)) || tp.is_none() || al_eq(tp, true)) {
            cons(None, concat("Invalid type parameter in ", ctx, ": ", tp.to_string()))
        } else {
            let raw = tp.to_string();
            let low = string_downcase(raw);
            if ((raw.len() > 0) && (al_at(raw, 0) == 33)) {
                if (!al_truthy(&(xan_eff_var_p(tp)))) {
                    cons(None, concat("Invalid effect parameter '", raw, "' in ", ctx))
                } else if seen.contains_key(low) {
                    cons(None, concat("Duplicate effect parameter '", low, "' in ", ctx))
                } else {
                    xan_validate_tparams_loop(tail(tps), map_put(seen, low, true), ctx)
                }
            } else if ((raw.len() == 0) ||
                al_truthy(&(xan_has_slash_p(raw))) ||
                al_truthy(&(xan_builtin_type_name_p(low)))) {
                cons(None, concat("Invalid type parameter '", raw, "' in ", ctx))
            } else if seen.contains_key(low) {
                cons(None, concat("Duplicate type parameter '", low, "' in ", ctx))
            } else {
                xan_validate_tparams_loop(tail(tps), map_put(seen, low, true), ctx)
            }
        }
    }
}

/// Validate a list of type parameter symbols for struct, data, or type alias declarations.
pub fn xan_validate_tparams(tps: Val, ctx: Val) -> Val {
    xan_validate_tparams_loop(tps, HashMap::new(), ctx)
}

/// Build the positional effect-binder flag list of a struct/data/type header, or nil when it binds no effects.
pub fn xan_tparam_epflags_loop(tps: Val, any: Val, acc: Val) -> Val {
    if tps.is_none() {
        if al_truthy(&(any)) {
            reverse(acc)
        } else {
            None
        }
    } else {
        let e = xan_sym_bang_p(head(tps));
        xan_tparam_epflags_loop(tail(tps), (if al_truthy(&(any)) { any } else { e }), cons(e, acc))
    }
}

/// Return the positional effect-binder flags of a type header so use sites can check each argument's position.
pub fn xan_tparam_epflags(tps: Val) -> Val {
    xan_tparam_epflags_loop(tps, None, None)
}

/// Encode a declared type's arity, folding in positional effect flags only when the header binds effect parameters.
pub fn xan_tmap_entry(tps: Val) -> Val {
    let fl = xan_tparam_epflags(tps);
    if fl.is_none() {
        xan_proper_list_len(tps)
    } else {
        cons(xan_proper_list_len(tps), fl)
    }
}

/// Encode a declared `data` type's arity and effect flags with a `'data` tag so type resolution can distinguish
/// generic ADTs from structs, containers and type aliases before `dmap` is built.
pub fn xan_tmap_entry_data(tps: Val) -> Val {
    vec![sym("data"), xan_proper_list_len(tps), xan_tparam_epflags(tps)]
}

/// Read the declared arity of a type name whose tmap entry may be a bare count, a pair, or a tagged data vector.
pub fn xan_tmap_arity(tmap: Val, tn: Val) -> Val {
    let v = tmap.get(tn);
    if vecp(v) {
        al_at(v, 1)
    } else if pairp(v) {
        head(v)
    } else {
        v
    }
}

/// Read the positional effect-binder flags of a declared type name, or nil when it binds only value parameters.
pub fn xan_tmap_epflags(tmap: Val, tn: Val) -> Val {
    let v = tmap.get(tn);
    if vecp(v) {
        al_at(v, 2)
    } else if pairp(v) {
        tail(v)
    } else {
        None
    }
}

/// True when `tn` is registered in `tmap` as a declared `data` (ADT) type.
pub fn xan_tmap_data_p(tmap: Val, tn: Val) -> Val {
    (
        (!tmap.is_none()) &&
        (tmap.contains_key(tn) && (vecp(tmap.get(tn)) && al_eq(al_at(tmap.get(tn), 0), sym("data"))))
    )
}

/// Type variable one def-header parameter binds: a bare symbol, or the head of a Wave-T9C trait-constraint
/// entry `(tyvar Trait ...)`. Anything else yields nil, which fails the header closed.
pub fn xan_hdr_param_tv(p: Val) -> Val {
    if symbolp(p) {
        p
    } else if (pairp(p) &&
        al_truthy(&(xan_proper_list_p(p))) &&
        (xan_proper_list_len(p) >= 2) &&
        symbolp(head(p)) &&
        al_truthy(&(xan_all_symbols_p(tail(p))))) {
        head(p)
    } else {
        None
    }
}

/// Tail-recursively split and validate polymorphic function header params into value type params and !e effect params.
pub fn xan_split_def_params_loop(ps: Val, seen_tp: Val, seen_ep: Val, tps: Val, eps: Val, ctx: Val) -> Val {
    if ps.is_none() {
        cons(true, cons(reverse(tps), reverse(eps)))
    } else {
        let p = xan_hdr_param_tv(head(ps));
        if ((!symbolp(p)) || p.is_none() || al_eq(p, true)) {
            cons(None, concat("Invalid parameter in ", ctx, ": ", head(ps).to_string()))
        } else {
            let raw = p.to_string();
            let low = string_downcase(raw);
            if ((raw.len() > 0) && (al_at(raw, 0) == 33)) {
                if (!al_truthy(&(xan_eff_var_p(p)))) {
                    cons(None, concat("Invalid effect parameter '", raw, "' in ", ctx))
                } else if seen_ep.contains_key(low) {
                    cons(None, concat("Duplicate effect parameter '", low, "' in ", ctx))
                } else {
                    xan_split_def_params_loop(tail(ps), seen_tp, map_put(seen_ep, low, true), tps, cons(p, eps), ctx)
                }
            } else if ((raw.len() == 0) ||
                al_truthy(&(xan_has_slash_p(raw))) ||
                al_truthy(&(xan_builtin_type_name_p(low)))) {
                cons(None, concat("Invalid type parameter '", raw, "' in ", ctx))
            } else if seen_tp.contains_key(low) {
                cons(None, concat("Duplicate type parameter '", low, "' in ", ctx))
            } else {
                xan_split_def_params_loop(tail(ps), map_put(seen_tp, low, true), seen_ep, cons(p, tps), eps, ctx)
            }
        }
    }
}

/// Split and validate def/def-/defun/defun-local header parameters into (tparams . eparams).
pub fn xan_split_def_params(ps: Val, ctx: Val) -> Val {
    xan_split_def_params_loop(ps, HashMap::new(), HashMap::new(), None, None, ctx)
}

/// Return true if a token is the '&rest' variadic parameter keyword.
pub fn xan_rest_kw_p(x: Val) -> Val {
    (symbolp(x) && (string_downcase(x.to_string()) == "&rest"))
}

/// Validate that an alias-expanded &rest parameter type is bare list or parameterized (list T).
pub fn xan_rest_type_valid_p(ty: Val) -> Val {
    if symbolp(ty) {
        (string_downcase(ty.to_string()) == "list")
    } else if (pairp(ty) &&
        al_truthy(&(xan_proper_list_p(ty))) &&
        (xan_proper_list_len(ty) == 2) &&
        symbolp(head(ty))) {
        (string_downcase(head(ty).to_string()) == "list")
    } else {
        None
    }
}

/// Parse mixed bare symbol and typed (sym T) binder items for bind/mv-let, rejecting duplicates and malformed entries.
pub fn xan_parse_bind_specs_loop(specs: Val, seen: Val, names: Val, has_t: Val, acc: Val, ctx: Val) -> Val {
    if specs.is_none() {
        cons(true, vec![reverse(names), reverse(acc), has_t])
    } else {
        let s = head(specs);
        if (al_truthy(&(xan_name_sym_p(s))) && (!al_truthy(&(xan_rest_kw_p(s))))) {
            if seen.contains_key(s) {
                cons(None, concat("Duplicate binder '", s.to_string(), "' in ", ctx))
            } else {
                xan_parse_bind_specs_loop(tail(specs), map_put(seen, s, true), cons(s, names), has_t, cons(vec![s, None, None], acc), ctx)
            }
        } else if (pairp(s) &&
            al_truthy(&(xan_proper_list_p(s))) &&
            (xan_proper_list_len(s) == 2) &&
            al_truthy(&(xan_name_sym_p(head(s)))) &&
            (!al_truthy(&(xan_rest_kw_p(head(s)))))) {
            let nm = head(s);
            let ty = head(tail(s));
            if seen.contains_key(nm) {
                cons(None, concat("Duplicate binder '", nm.to_string(), "' in ", ctx))
            } else {
                xan_parse_bind_specs_loop(tail(specs), map_put(seen, nm, true), cons(nm, names), true, cons(vec![nm, true, ty], acc), ctx)
            }
        } else {
            cons(None, concat("Malformed binder in ", ctx, ": ", s.to_string()))
        }
    }
}

/// Parse a non-empty bind/mv-let binder list into (vec names parsed-specs has-typed).
pub fn xan_parse_bind_specs(specs: Val, ctx: Val) -> Val {
    if ((!al_truthy(&(xan_proper_list_p(specs)))) || specs.is_none()) {
        cons(None, concat("Malformed binder list in ", ctx))
    } else {
        xan_parse_bind_specs_loop(specs, HashMap::new(), None, None, None, ctx)
    }
}

/// Parse one trailing &rest lambda parameter (bare xs or typed (xs T)), rejecting duplicates and extra items.
pub fn xan_parse_lambda_rest(tail_2: Val, seen: Val, names: Val, has_t: Val, acc: Val, ctx: Val) -> Val {
    if (tail_2.is_none() || (!pairp(tail_2)) || (!tail(tail_2).is_none())) {
        cons(
            None,
            concat("Malformed &rest parameter in ", ctx, ": expected exactly one trailing parameter")
        )
    } else {
        let p = head(tail_2);
        if (al_truthy(&(xan_name_sym_p(p))) && (!al_truthy(&(xan_rest_kw_p(p))))) {
            if seen.contains_key(p) {
                cons(None, concat("Duplicate lambda parameter '", p.to_string(), "' in ", ctx))
            } else {
                cons(true, vec![reverse(cons(p, names)), reverse(acc), has_t, true, vec![p, None, None]])
            }
        } else if (pairp(p) &&
            al_truthy(&(xan_proper_list_p(p))) &&
            (xan_proper_list_len(p) == 2) &&
            al_truthy(&(xan_name_sym_p(head(p)))) &&
            (!al_truthy(&(xan_rest_kw_p(head(p)))))) {
            let nm = head(p);
            let ty = head(tail(p));
            if seen.contains_key(nm) {
                cons(None, concat("Duplicate lambda parameter '", nm.to_string(), "' in ", ctx))
            } else {
                cons(true, vec![reverse(cons(nm, names)), reverse(acc), true, true, vec![nm, true, ty]])
            }
        } else {
            cons(None, concat("Malformed &rest lambda parameter in ", ctx, ": ", p.to_string()))
        }
    }
}

/// Parse mixed bare symbol, typed (sym T), and trailing &rest lambda params into (vec pnames pspecs has-typed has-rest rest-spec).
pub fn xan_parse_lambda_params_loop(ps: Val, seen: Val, names: Val, has_t: Val, acc: Val, ctx: Val) -> Val {
    if ps.is_none() {
        cons(true, vec![reverse(names), reverse(acc), has_t, None, None])
    } else {
        let p = head(ps);
        if al_truthy(&(xan_rest_kw_p(p))) {
            xan_parse_lambda_rest(tail(ps), seen, names, has_t, acc, ctx)
        } else if al_truthy(&(xan_name_sym_p(p))) {
            if seen.contains_key(p) {
                cons(None, concat("Duplicate lambda parameter '", p.to_string(), "' in ", ctx))
            } else {
                xan_parse_lambda_params_loop(tail(ps), map_put(seen, p, true), cons(p, names), has_t, cons(vec![p, None, None], acc), ctx)
            }
        } else if (pairp(p) &&
            al_truthy(&(xan_proper_list_p(p))) &&
            (xan_proper_list_len(p) == 2) &&
            al_truthy(&(xan_name_sym_p(head(p)))) &&
            (!al_truthy(&(xan_rest_kw_p(head(p)))))) {
            let nm = head(p);
            let ty = head(tail(p));
            if seen.contains_key(nm) {
                cons(None, concat("Duplicate lambda parameter '", nm.to_string(), "' in ", ctx))
            } else {
                xan_parse_lambda_params_loop(tail(ps), map_put(seen, nm, true), cons(nm, names), true, cons(vec![nm, true, ty], acc), ctx)
            }
        } else {
            cons(None, concat("Malformed lambda parameter in ", ctx, ": ", p.to_string()))
        }
    }
}

/// Parse (lambda params [-> RetType] body...) into (vec pnames pspecs has-typed has-ret ret-ty body has-rest rest-spec).
pub fn xan_split_lambda(expr: Val, ctx: Val) -> Val {
    if ((!pairp(expr)) ||
        (!al_truthy(&(xan_proper_list_p(expr)))) ||
        (xan_proper_list_len(expr) < 3) ||
        (!al_truthy(&(xan_proper_list_p(head(tail(expr))))))) {
        cons(None, concat("Malformed lambda in ", ctx))
    } else {
        xan_let_ok((pv(xan_parse_lambda_params_loop(head(tail(expr)), HashMap::new(), None, None, None, ctx)))(), {
            let rest = tail(tail(expr));
            if (pairp(rest) && al_truthy(&(xan_arrow_sym_p(head(rest))))) {
                if ((!pairp(tail(rest))) || (!pairp(tail(tail(rest))))) {
                    cons(None, concat("Malformed lambda return annotation or empty body in ", ctx))
                } else {
                    cons(
                        true,
                        vec![
                            al_at(pv, 0),
                            al_at(pv, 1),
                            al_at(pv, 2),
                            true,
                            head(tail(rest)),
                            tail(tail(rest)),
                            al_at(pv, 3),
                            al_at(pv, 4)
                        ]
                    )
                }
            } else if rest.is_none() {
                cons(None, concat("Empty lambda body in ", ctx))
            } else {
                cons(
                    true,
                    vec![al_at(pv, 0), al_at(pv, 1), al_at(pv, 2), None, None, rest, al_at(pv, 3), al_at(pv, 4)]
                )
            }
        })
    }
}

/// Non-failing extractor collecting bound symbol names from mixed bare, typed (sym T), and &rest binder lists.
pub fn xan_extract_binder_names(specs: Val, acc: Val) -> Val {
    if (!pairp(specs)) {
        reverse(acc)
    } else if al_truthy(&(xan_rest_kw_p(head(specs)))) {
        xan_extract_binder_names(tail(specs), acc)
    } else if symbolp(head(specs)) {
        xan_extract_binder_names(tail(specs), cons(head(specs), acc))
    } else if (pairp(head(specs)) && symbolp(head(head(specs)))) {
        xan_extract_binder_names(tail(specs), cons(head(head(specs)), acc))
    } else {
        xan_extract_binder_names(tail(specs), acc)
    }
}

/// Register module-local struct field accessors and updaters while forbidding builtin shadowing.
pub fn xan_mod_add_struct_names(nstr: Val, fields: Val, defmap: Val) -> Val {
    if fields.is_none() {
        cons(true, defmap)
    } else {
        let f0 = head(fields);
        let fsym = (if pairp(f0) { head(f0) } else { f0 });
        if ((!symbolp(fsym)) ||
            fsym.is_none() ||
            al_eq(fsym, true) ||
            al_truthy(&(xan_has_slash_p(fsym.to_string())))) {
            xan_err_cat("Module error: invalid struct field in ", nstr)
        } else {
            let fnm = string_downcase(fsym.to_string());
            let get_nm = concat(nstr, "-", fnm);
            let with_nm = concat(nstr, "-with-", fnm);
            if (al_truthy(&(xan_reserved_op_p(string_to_symbol(get_nm)))) ||
                al_truthy(&(xan_reserved_op_p(string_to_symbol(with_nm))))) {
                xan_err_cat("Module error: struct accessor/updater shadows builtin in ", nstr)
            } else {
                let d1 = map_put(defmap, get_nm, true);
                let d2 = map_put(d1, with_nm, true);
                xan_mod_add_struct_names(nstr, tail(fields), d2)
            }
        }
    }
}

/// Register module-local ADT variant field accessors while forbidding builtin shadowing.
pub fn xan_mod_add_data_var_fields(vn: Val, fspecs: Val, defmap: Val) -> Val {
    if fspecs.is_none() {
        cons(true, defmap)
    } else {
        let f0 = head(fspecs);
        let fsym = (if pairp(f0) { head(f0) } else { f0 });
        if ((!symbolp(fsym)) ||
            fsym.is_none() ||
            al_eq(fsym, true) ||
            al_truthy(&(xan_has_slash_p(fsym.to_string())))) {
            xan_err_cat("Module error: invalid field in variant ", vn)
        } else {
            let acc_nm = concat(vn, "-", string_downcase(fsym.to_string()));
            if al_truthy(&(xan_reserved_op_p(string_to_symbol(acc_nm)))) {
                cons(None, concat("Module error: variant accessor '", acc_nm, "' shadows builtin"))
            } else {
                xan_mod_add_data_var_fields(vn, tail(fspecs), map_put(defmap, acc_nm, true))
            }
        }
    }
}

/// Register module-local ADT variant constructors, predicates, and nullary/ctor tags.
pub fn xan_mod_add_data_vars(tname: Val, vars: Val, defmap: Val, adtset: Val) -> Val {
    if vars.is_none() {
        cons(true, cons(defmap, adtset))
    } else {
        let v = head(vars);
        let vsym = (if symbolp(v) { v } else { (if pairp(v) { head(v) } else { None }) });
        if ((!symbolp(vsym)) ||
            vsym.is_none() ||
            al_eq(vsym, true) ||
            al_truthy(&(xan_has_slash_p(vsym.to_string())))) {
            xan_err_cat("Module error: invalid variant in ", tname)
        } else {
            let vn = string_downcase(vsym.to_string());
            let fspecs = (if symbolp(v) { None } else { (if al_truthy(&(xan_proper_list_p(tail(v)))) { tail(v) } else { None }) });
            if (al_truthy(&(xan_reserved_op_p(vsym))) ||
                al_truthy(&(xan_reserved_op_p(string_to_symbol(concat(vn, "-p")))))) {
                cons(None, concat("Module error: variant '", vn, "' shadows builtin/special op"))
            } else {
                let d1 = map_put(map_put(defmap, concat(vn, "-p"), true), vn, true);
                xan_let_ok((fr(xan_mod_add_data_var_fields(vn, fspecs, d1)))(), {
                    let a1 = map_put(adtset, vn, (if fspecs.is_none() { sym("nullary") } else { sym("ctor") }));
                    xan_mod_add_data_vars(tname, tail(vars), fr, a1)
                })
            }
        }
    }
}

/// Collect and validate symbol names from an (export ...) declaration, keeping each distinct name once.
pub fn xan_mod_collect_exps(syms: Val, mname: Val, exps: Val, seen: Val) -> Val {
    if syms.is_none() {
        cons(true, cons(exps, seen))
    } else {
        let s = head(syms);
        if ((!symbolp(s)) || s.is_none() || al_eq(s, true) || al_truthy(&(xan_has_slash_p(s.to_string())))) {
            xan_err_cat("Module error: invalid export in module ", mname)
        } else {
            let nm = string_downcase(s.to_string());
            if seen.contains_key(nm) {
                xan_mod_collect_exps(tail(syms), mname, exps, seen)
            } else {
                xan_mod_collect_exps(tail(syms), mname, cons(nm, exps), map_put(seen, nm, true))
            }
        }
    }
}

/// A Wave-T15 associated type entry `(:type Name ...)` of a trait or impl body.
pub fn xan_mod_assoc_entry_p(e: Val) -> Val {
    (
        pairp(e) &&
        (
            symbolp(head(e)) &&
            ((!head(e).is_none()) && (string_downcase(head(e).to_string()) == ":type"))
        )
    )
}

/// Lowercased name an associated type declaration `(:type Name Bound ...)` introduces into its module's type
/// scope (exported and imported as `m/Name`, like the compiler); a missing, qualified or builtin name fails.
pub fn xan_mod_assoc_name(e: Val, mname: Val) -> Val {
    let nm = (if pairp(tail(e)) { head(tail(e)) } else { None });
    if ((!symbolp(nm)) ||
        nm.is_none() ||
        al_eq(nm, true) ||
        al_truthy(&(xan_has_slash_p(nm.to_string())))) {
        xan_err_cat("Module error: malformed associated type in module ", mname)
    } else if al_truthy(&(xan_decl_reserved_type_name_p(string_downcase(nm.to_string())))) {
        cons(
            None,
            concat("Module error: associated type '", string_downcase(nm.to_string()), "' shadows a builtin type name in module ", mname)
        )
    } else {
        cons(true, string_downcase(nm.to_string()))
    }
}

/// Register the names a module-scoped trait declaration introduces: the trait name itself, so an impl and a
/// bound can resolve it like a type, and every method name, so a call inside the module qualifies to it.
pub fn xan_mod_scan_trait_items(items: Val, mname: Val, defmap: Val, typmap: Val) -> Val {
    if items.is_none() {
        cons(true, cons(defmap, typmap))
    } else if (symbolp(head(items)) &&
        (string_downcase(head(items).to_string()) == ":super") &&
        pairp(tail(items))) {
        xan_mod_scan_trait_items(tail(tail(items)), mname, defmap, typmap)
    } else if (!(pairp(head(items)) &&
        al_truthy(&(xan_proper_list_p(head(items)))) &&
        symbolp(head(head(items))))) {
        xan_err_cat("Module error: malformed trait member in module ", mname)
    } else if al_truthy(&(xan_mod_assoc_entry_p(head(items)))) {
        xan_let_ok((an(xan_mod_assoc_name(head(items), mname)))(), xan_mod_scan_trait_items(tail(items), mname, defmap, map_put(typmap, an, true)))
    } else {
        let it = head(items);
        let msym = if al_truthy(&(xan_def_head_p(head(it)))) {
            (if pairp(tail(it)) { head(tail(it)) } else { None })
        } else {
            head(it)
        };
        if ((!symbolp(msym)) ||
            msym.is_none() ||
            al_eq(msym, true) ||
            al_truthy(&(xan_has_slash_p(msym.to_string()))) ||
            al_truthy(&(xan_reserved_op_p(msym)))) {
            xan_err_cat("Module error: invalid trait method name in module ", mname)
        } else {
            xan_mod_scan_trait_items(tail(items), mname, map_put(defmap, string_downcase(msym.to_string()), true), typmap)
        }
    }
}

/// True when every entry of a trait header's parameter list is a non-nil symbol; the Wave-T15 trait pass still
/// checks distinctness, keywords and reserved spellings after flattening, as it does for a top-level trait.
pub fn xan_mod_tyvar_list_p(xs: Val) -> Val {
    if xs.is_none() {
        true
    } else if (!(pairp(xs) && symbolp(head(xs)) && (!head(xs).is_none()) && (!(al_eq(head(xs), true))))) {
        None
    } else {
        xan_mod_tyvar_list_p(tail(xs))
    }
}

/// Validate a module-scoped trait header and index the names it contributes to its module's scope.
pub fn xan_mod_scan_trait(f: Val, mname: Val, defmap: Val, typmap: Val) -> Val {
    let hdr = (if pairp(tail(f)) { head(tail(f)) } else { None });
    if (!(pairp(hdr) &&
        al_truthy(&(xan_proper_list_p(hdr))) &&
        (xan_proper_list_len(hdr) >= 2) &&
        symbolp(head(hdr)) &&
        (!head(hdr).is_none()) &&
        (!(al_eq(head(hdr), true))) &&
        (!al_truthy(&(xan_has_slash_p(head(hdr).to_string())))) &&
        al_truthy(&(xan_mod_tyvar_list_p(tail(hdr)))))) {
        xan_err_cat("Module error: malformed trait header in module ", mname)
    } else {
        let tn = string_downcase(head(hdr).to_string());
        if al_truthy(&(xan_decl_reserved_type_name_p(tn))) {
            cons(None, concat("Module error: trait '", tn, "' shadows a builtin type name in module ", mname))
        } else {
            xan_mod_scan_trait_items(tail(tail(f)), mname, defmap, map_put(typmap, tn, true))
        }
    }
}

/// Scan module body -> (cons t (vec exps defmap typmap adtset imps))
pub fn xan_mod_scan_body(body: Val, mname: Val, exps: Val, expseen: Val, defmap: Val, typmap: Val, adtset: Val, imps: Val) -> Val {
    if body.is_none() {
        cons(true, vec![reverse(exps), defmap, typmap, adtset, reverse(imps)])
    } else {
        let f = head(body);
        if ((!pairp(f)) || (!al_truthy(&(xan_proper_list_p(f)))) || (!symbolp(head(f)))) {
            xan_err_cat("Module error: malformed form inside module ", mname)
        } else {
            let hd = head(f);
            if al_eq(hd, sym("module")) {
                cons(None, "Module error: nested modules are not allowed")
            } else if al_eq(hd, sym("import")) {
                if (tail(f).is_none() ||
                    (!symbolp(head(tail(f)))) ||
                    (!al_truthy(&(xan_mod_valid_name_p(string_downcase(head(tail(f)).to_string())))))) {
                    xan_err_cat("Module error: invalid import inside module ", mname)
                } else {
                    xan_mod_scan_body(tail(body), mname, exps, expseen, defmap, typmap, adtset, cons(f, imps))
                }
            } else if al_eq(hd, sym("export")) {
                xan_let_ok((er(xan_mod_collect_exps(tail(f), mname, exps, expseen)))(), xan_mod_scan_body(tail(body), mname, head(er), tail(er), defmap, typmap, adtset, imps))
            } else if al_truthy(&(xan_def_head_p(hd))) {
                let hdr = (if pairp(tail(f)) { head(xan_mod_parse_where_hdr(head(tail(f)))) } else { None });
                if ((xan_proper_list_len(f) < 4) ||
                    hdr.is_none() ||
                    al_truthy(&(xan_has_slash_p(head(hdr).to_string()))) ||
                    (!(al_truthy(&(xan_proper_list_p(nth(2, f))))))) {
                    xan_err_cat("Module error: invalid def in module ", mname)
                } else if al_truthy(&(xan_reserved_op_p(head(hdr)))) {
                    cons(
                        None,
                        concat("Module error: cannot redefine builtin/special op '", head(hdr).to_string(), "' in module ", mname)
                    )
                } else {
                    xan_let_ok((_tchk(xan_split_def_params(tail(hdr), concat("def ", head(hdr).to_string(), " in module ", mname))))(), xan_mod_scan_body(tail(body), mname, exps, expseen, map_put(defmap, string_downcase(head(hdr).to_string()), true), typmap, adtset, imps))
                }
            } else if al_eq(hd, sym("type")) {
                let hdr = (if (xan_proper_list_len(f) == 3) { xan_parse_type_header(head(tail(f))) } else { None });
                if (hdr.is_none() ||
                    al_truthy(&(xan_has_slash_p(head(hdr).to_string()))) ||
                    al_truthy(&(xan_sym_bang_p(head(hdr))))) {
                    xan_err_cat("Module error: invalid type alias in module ", mname)
                } else {
                    let tn = string_downcase(head(hdr).to_string());
                    if (al_truthy(&(xan_reserved_op_p(head(hdr)))) || al_truthy(&(xan_decl_reserved_type_name_p(tn)))) {
                        cons(
                            None,
                            concat("Module error: type alias '", tn, "' shadows reserved/builtin name in module ", mname)
                        )
                    } else {
                        xan_let_ok((_tchk(xan_validate_tparams(tail(hdr), concat("type ", tn, " in module ", mname))))(), xan_mod_scan_body(tail(body), mname, exps, expseen, defmap, map_put(typmap, tn, true), adtset, imps))
                    }
                }
            } else if (al_eq(hd, sym("struct")) || al_eq(hd, sym("defstruct"))) {
                let hdr = (if pairp(tail(f)) { xan_parse_type_header(head(tail(f))) } else { None });
                if (hdr.is_none() || al_truthy(&(xan_has_slash_p(head(hdr).to_string())))) {
                    xan_err_cat("Module error: invalid struct in module ", mname)
                } else {
                    let tn = string_downcase(head(hdr).to_string());
                    if (al_truthy(&(xan_reserved_op_p(head(hdr)))) ||
                        al_truthy(&(xan_reserved_op_p(string_to_symbol(concat("make-", tn))))) ||
                        al_truthy(&(xan_reserved_op_p(string_to_symbol(concat(tn, "-p")))))) {
                        cons(None, concat("Module error: struct '", tn, "' shadows builtin/special op in module ", mname))
                    } else {
                        xan_let_ok((_tchk(xan_validate_tparams(tail(hdr), concat("struct ", tn, " in module ", mname))))(), {
                            let d0 = map_put(map_put(map_put(defmap, concat("make-", tn), true), concat(tn, "-p"), true), tn, true);
                            xan_let_ok((sr(xan_mod_add_struct_names(tn, tail(tail(f)), d0)))(), xan_mod_scan_body(tail(body), mname, exps, expseen, sr, map_put(typmap, tn, true), adtset, imps))
                        })
                    }
                }
            } else if al_eq(hd, sym("data")) {
                let hdr = (if pairp(tail(f)) { xan_parse_type_header(head(tail(f))) } else { None });
                if (hdr.is_none() || al_truthy(&(xan_has_slash_p(head(hdr).to_string())))) {
                    xan_err_cat("Module error: invalid data in module ", mname)
                } else {
                    let tn = string_downcase(head(hdr).to_string());
                    if (al_truthy(&(xan_reserved_op_p(head(hdr)))) ||
                        al_truthy(&(xan_reserved_op_p(string_to_symbol(concat(tn, "-p")))))) {
                        cons(None, concat("Module error: data '", tn, "' shadows builtin/special op in module ", mname))
                    } else {
                        xan_let_ok((_tchk(xan_validate_tparams(tail(hdr), concat("data ", tn, " in module ", mname))))(vr(xan_mod_add_data_vars(tn, tail(tail(f)), map_put(defmap, concat(tn, "-p"), true), adtset))), xan_mod_scan_body(tail(body), mname, exps, expseen, head(vr), map_put(typmap, tn, true), tail(vr), imps))
                    }
                }
            } else if (al_eq(hd, sym("law")) || al_eq(hd, sym("bidi-law")) || al_eq(hd, sym("verify-theorem"))) {
                xan_mod_scan_body(tail(body), mname, exps, expseen, defmap, typmap, adtset, imps)
            } else if al_eq(hd, sym("trait")) {
                xan_let_ok((tr(xan_mod_scan_trait(f, mname, defmap, typmap)))(), xan_mod_scan_body(tail(body), mname, exps, expseen, head(tr), tail(tr), adtset, imps))
            } else if al_eq(hd, sym("impl")) {
                xan_mod_scan_body(tail(body), mname, exps, expseen, defmap, typmap, adtset, imps)
            } else {
                cons(None, concat("Module error: unsupported form (", hd.to_string(), ") inside module ", mname))
            }
        }
    }
}

/// Verify that every symbol listed in a module's export set is actually defined in that module.
pub fn xan_mod_verify_exports(exps: Val, defmap: Val, typmap: Val, mname: Val) -> Val {
    if exps.is_none() {
        cons(true, None)
    } else {
        let nm = head(exps);
        if (defmap.contains_key(nm) || typmap.contains_key(nm)) {
            xan_mod_verify_exports(tail(exps), defmap, typmap, mname)
        } else {
            cons(None, concat("Module error: exported name '", nm, "' not defined in module ", mname))
        }
    }
}

/// Parse :as alias and :only symbol-list options on an (import ...) form.
pub fn xan_mod_parse_import_opts(opts: Val, alias: Val, onlys: Val, has_only: Val) -> Val {
    if opts.is_none() {
        cons(true, vec![alias, onlys, has_only])
    } else {
        let kw = head(opts);
        if (symbolp(kw) &&
            (string_downcase(kw.to_string()) == ":as") &&
            pairp(tail(opts)) &&
            symbolp(head(tail(opts))) &&
            (!al_truthy(&(xan_has_slash_p(head(tail(opts)).to_string()))))) {
            xan_mod_parse_import_opts(tail(tail(opts)), string_downcase(head(tail(opts)).to_string()), onlys, has_only)
        } else if (symbolp(kw) &&
            (string_downcase(kw.to_string()) == ":only") &&
            pairp(tail(opts)) &&
            al_truthy(&(xan_proper_list_p(head(tail(opts))))) &&
            al_truthy(&(xan_all_symbols_p(head(tail(opts)))))) {
            xan_mod_parse_import_opts(tail(tail(opts)), alias, head(tail(opts)), true)
        } else {
            cons(None, "Module error: invalid import option")
        }
    }
}

/// Convert a list of symbols or strings into a lowercased string membership map.
pub fn xan_mod_list_to_str_set<A>(syms: Vec<A>, m: XanStrSet) -> XanStrSet {
    if syms.is_none() {
        m
    } else {
        xan_mod_list_to_str_set(tail(syms), map_put(m, string_downcase(head(syms).to_string()), true))
    }
}

/// Verify that every symbol requested in an import's :only list is exported by the target module.
pub fn xan_mod_check_only_exported(onlys: XanSymList, exp_set: XanStrSet, target: String) -> XanResPair {
    if onlys.is_none() {
        cons(true, None)
    } else {
        let nm = string_downcase(head(onlys).to_string());
        if exp_set.contains_key(nm) {
            xan_mod_check_only_exported(tail(onlys), exp_set, target)
        } else {
            cons(None, concat("Module error: '", nm, "' is not exported by module ", target))
        }
    }
}

/// Check whether an imported symbol's (module . name) origin is a nullary ADT constructor.
pub fn xan_mod_is_nullary_orig_p(orig: Val, mods: Val) -> Val {
    (
        pairp(orig) &&
        (
            mods.contains_key(head(orig)) &&
            al_eq((al_at(mods.get(head(orig)), 3)).get(tail(orig)), sym("nullary"))
        )
    )
}

/// Merge a module's unqualified exports into an import environment, tracking ambiguities and nullary ADT origins.
pub fn xan_mod_add_unqual_exps(exps: Val, target: Val, only_set: Val, has_only: Val, mods: Val, umap: Val, amb: Val, uorig: Val) -> Val {
    if exps.is_none() {
        vec![umap, amb, uorig]
    } else {
        let nm = head(exps);
        if (al_truthy(&(has_only)) && (!only_set.contains_key(nm))) {
            xan_mod_add_unqual_exps(tail(exps), target, only_set, has_only, mods, umap, amb, uorig)
        } else {
            let q = xan_mod_qual_sym(target, nm);
            if (umap.contains_key(nm) && (!(al_eq(umap.get(nm), q)))) {
                let old_o = al_map_get_or(uorig, nm, None);
                let any_null = if al_eq(old_o, sym("amb-null")) {
                    true
                } else {
                    al_or(
                        xan_mod_is_nullary_orig_p(old_o, mods),
                        || xan_mod_is_nullary_orig_p(cons(target, nm), mods)
                    )
                };
                let uorig1 = (if al_truthy(&(any_null)) { map_put(uorig, nm, sym("amb-null")) } else { map_del(uorig, nm) });
                xan_mod_add_unqual_exps(tail(exps), target, only_set, has_only, mods, umap, map_put(amb, nm, true), uorig1)
            } else {
                xan_mod_add_unqual_exps(tail(exps), target, only_set, has_only, mods, map_put(umap, nm, q), amb, map_put(uorig, nm, cons(target, nm)))
            }
        }
    }
}

/// Build import resolution tables: (vec unqual-map ambig-map alias-map imported-set unqual-origin)
pub fn xan_mod_build_impenv(imps: Val, cur_mod: Val, mods: Val, umap: Val, amb: Val, amap: Val, iset: Val, uorig: Val) -> Val {
    if imps.is_none() {
        cons(true, vec![umap, amb, amap, iset, uorig])
    } else {
        let f = head(imps);
        let target = string_downcase(head(tail(f)).to_string());
        if ((!cur_mod.is_none()) && (target == cur_mod)) {
            cons(None, concat("Module error: circular import ", cur_mod, " -> ", cur_mod))
        } else if (!mods.contains_key(target)) {
            cons(None, concat("Module error: unknown imported module '", target, "'"))
        } else {
            xan_let_ok((ov(xan_mod_parse_import_opts(tail(tail(f)), None, None, None)))(), {
                let alias = al_at(ov, 0);
                let onlys = al_at(ov, 1);
                let has_only = al_at(ov, 2);
                let minfo = mods.get(target);
                let exps = al_at(minfo, 0);
                let expset = al_at(minfo, 5);
                xan_let_ok((cr(
                    if al_truthy(&(has_only)) {
                        xan_mod_check_only_exported(onlys, expset, target)
                    } else {
                        cons(true, None)
                    }
                ))(), {
                    let only_set = if al_truthy(&(has_only)) {
                        xan_mod_list_to_str_set(onlys, HashMap::new())
                    } else {
                        HashMap::new()
                    };
                    let amap1 = (if (!alias.is_none()) { map_put(amap, alias, target) } else { amap });
                    let iset1 = map_put(iset, target, true);
                    if (!alias.is_none()) {
                        xan_mod_build_impenv(tail(imps), cur_mod, mods, umap, amb, amap1, iset1, uorig)
                    } else {
                        let ur = xan_mod_add_unqual_exps(exps, target, only_set, has_only, mods, umap, amb, uorig);
                        xan_mod_build_impenv(tail(imps), cur_mod, mods, al_at(ur, 0), al_at(ur, 1), amap1, iset1, al_at(ur, 2))
                    }
                })
            })
        }
    }
}

/// DFS cycle detection across modules
pub fn xan_mod_cycle_dfs(mname: Val, mods: Val, visiting: Val, visited: Val) -> Val {
    if visiting.contains_key(mname) {
        xan_err_cat("Module error: circular import involving ", mname)
    } else if visited.contains_key(mname) {
        cons(true, visited)
    } else {
        let minfo = mods.get(mname);
        let imps = al_at(minfo, 4);
        let vis1 = map_put(visiting, mname, true);
        xan_mod_cycle_imps(imps, mods, vis1, visited, mname)
    }
}

/// Traverse a module's import edges during DFS import-cycle detection.
pub fn xan_mod_cycle_imps(imps: Val, mods: Val, visiting: Val, visited: Val, cur: Val) -> Val {
    if imps.is_none() {
        cons(true, map_put(visited, cur, true))
    } else {
        let target = string_downcase(head(tail(head(imps))).to_string());
        if (!mods.contains_key(target)) {
            xan_err_cat("Module error: unknown module ", target)
        } else {
            xan_let_ok((r(xan_mod_cycle_dfs(target, mods, visiting, visited)))(), xan_mod_cycle_imps(tail(imps), mods, visiting, r, cur))
        }
    }
}

/// Rewrite identifier in module/top-level scope
pub fn xan_mod_rewrite_sym(sym_2: Val, cur_mod: Val, local_defs: Val, local_typs: Val, impenv: Val, mods: Val, bnd: Val) -> Val {
    if ((!symbolp(sym_2)) || sym_2.is_none() || al_eq(sym_2, true) || bnd.contains_key(sym_2)) {
        cons(true, sym_2)
    } else {
        let s = string_downcase(sym_2.to_string());
        let sl = xan_last_slash_loop(s, 0, -1);
        if (sl >= 0) {
            let pfx = (&s[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            let nm = (&s[al_wrap((sl + 1))..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            let amap = al_at(impenv, 2);
            let iset = al_at(impenv, 3);
            let target = (if amap.contains_key(pfx) { amap.get(pfx) } else { (if iset.contains_key(pfx) { pfx } else { None }) });
            if target.is_none() {
                cons(None, concat("Module error: unimported qualified reference '", s, "'"))
            } else {
                let minfo = mods.get(target);
                let expset = al_at(minfo, 5);
                if expset.contains_key(nm) {
                    cons(true, xan_mod_qual_sym(target, nm))
                } else {
                    cons(None, concat("Module error: '", nm, "' is not exported by module ", target))
                }
            }
        } else if ((!cur_mod.is_none()) && (local_defs.contains_key(s) || local_typs.contains_key(s))) {
            cons(true, xan_mod_qual_sym(cur_mod, s))
        } else if (cur_mod.is_none() && (local_defs.contains_key(s) || local_typs.contains_key(s))) {
            cons(true, sym_2)
        } else if (al_at(impenv, 1)).contains_key(s) {
            cons(None, concat("Module error: ambiguous unqualified import '", s, "'"))
        } else if (al_at(impenv, 0)).contains_key(s) {
            cons(true, (al_at(impenv, 0)).get(s))
        } else {
            cons(true, sym_2)
        }
    }
}

/// Qualify user-defined type references inside a type expression during module flattening.
pub fn xan_mod_rw_type(ty: Val, cur_mod: Val, local_typs: Val, impenv: Val, mods: Val, tparams: Val) -> Val {
    if symbolp(ty) {
        if (tparams.contains_key(ty) ||
            al_truthy(&(xan_sym_bang_p(ty))) ||
            al_truthy(&(xan_known_prim_type_p(ty))) ||
            al_truthy(&({
                let s = string_downcase(ty.to_string());
                (
                    (s == "fn") ||
                    (
                        (s == "function") ||
                        (
                            (s == "values") ||
                            (
                                (s == "struct") ||
                                (
                                    (s == "?") ||
                                    (
                                        (s == "or") ||
                                        ((s == "nil") || ((s == "tuple") || ((s == "future") || ((s == "dyn") || (s == "=")))))
                                    )
                                )
                            )
                        )
                    )
                )
            }))) {
            cons(true, ty)
        } else {
            xan_mod_rewrite_sym(ty, cur_mod, HashMap::new(), local_typs, impenv, mods, tparams)
        }
    } else if (pairp(ty) && al_truthy(&(xan_proper_list_p(ty)))) {
        if (symbolp(head(ty)) &&
            (string_downcase(head(ty).to_string()) == "fn") &&
            ((xan_proper_list_len(ty) == 3) || (xan_proper_list_len(ty) == 4)) &&
            al_truthy(&(xan_proper_list_p(head(tail(ty)))))) {
            xan_let_ok((pr(xan_mod_rw_type_list(head(tail(ty)), cur_mod, local_typs, impenv, mods, tparams, None)))(rr(xan_mod_rw_type(nth(2, ty), cur_mod, local_typs, impenv, mods, tparams))), if (xan_proper_list_len(ty) == 4) {
                cons(true, vec![head(ty), pr, rr, nth(3, ty)])
            } else {
                cons(true, vec![head(ty), pr, rr])
            })
        } else {
            xan_mod_rw_type_list(ty, cur_mod, local_typs, impenv, mods, tparams, None)
        }
    } else {
        cons(true, ty)
    }
}

/// Qualify a list of type argument expressions during module flattening.
pub fn xan_mod_rw_type_list(xs: Val, cur_mod: Val, local_typs: Val, impenv: Val, mods: Val, tparams: Val, acc: Val) -> Val {
    if xs.is_none() {
        cons(true, reverse(acc))
    } else {
        xan_let_ok((r(xan_mod_rw_type(head(xs), cur_mod, local_typs, impenv, mods, tparams)))(), xan_mod_rw_type_list(tail(xs), cur_mod, local_typs, impenv, mods, tparams, cons(r, acc)))
    }
}

/// Rewrite symbol references across a list of expressions in module scope.
pub fn xan_mod_rw_expr_list(xs: Val, cur_mod: Val, ldefs: Val, ltyps: Val, impenv: Val, mods: Val, tparams: Val, bnd: Val, acc: Val) -> Val {
    if xs.is_none() {
        cons(true, reverse(acc))
    } else {
        xan_let_ok((r(xan_mod_rw_expr(head(xs), cur_mod, ldefs, ltyps, impenv, mods, tparams, bnd)))(), xan_mod_rw_expr_list(tail(xs), cur_mod, ldefs, ltyps, impenv, mods, tparams, bnd, cons(r, acc)))
    }
}

/// Parse a let/let*/par-let binding LHS as either a bare symbol or a typed `(sym type)` pair, rejecting `&rest`.
pub fn xan_let_lhs_parts(lhs: Val) -> Val {
    if (al_truthy(&(xan_name_sym_p(lhs))) && (!al_truthy(&(xan_rest_kw_p(lhs))))) {
        cons(lhs, None)
    } else if (pairp(lhs) &&
        (xan_proper_list_len(lhs) == 2) &&
        (!head(tail(lhs)).is_none()) &&
        symbolp(head(lhs)) &&
        (!head(lhs).is_none()) &&
        (!(al_eq(head(lhs), true))) &&
        (!al_truthy(&(xan_rest_kw_p(head(lhs)))))) {
        cons(head(lhs), head(tail(lhs)))
    } else {
        None
    }
}

/// Rewrite let/let*/par-let binding RHSes and optional type annotations, extending the local binder mask.
pub fn xan_mod_rw_let_binds(binds: Val, cur_mod: Val, ldefs: Val, ltyps: Val, impenv: Val, mods: Val, tparams: Val, eval_bnd: Val, body_bnd: Val, seq_p: Val, acc: Val) -> Val {
    if binds.is_none() {
        cons(true, cons(reverse(acc), body_bnd))
    } else {
        let b = head(binds);
        let lp = (if (pairp(b) && (xan_proper_list_len(b) == 2)) { xan_let_lhs_parts(head(b)) } else { None });
        if lp.is_none() {
            cons(None, "Module error: malformed let binding")
        } else {
            xan_let_ok((nlhs(
                if tail(lp).is_none() {
                    cons(true, head(lp))
                } else {
                    xan_let_ok((nty(xan_mod_rw_type(tail(lp), cur_mod, ltyps, impenv, mods, tparams)))(), cons(true, vec![head(lp), nty]))
                }
            ))(vr(xan_mod_rw_expr(head(tail(b)), cur_mod, ldefs, ltyps, impenv, mods, tparams, eval_bnd))), {
                let nbnd = map_put(body_bnd, head(lp), true);
                let neval = (if al_truthy(&(seq_p)) { nbnd } else { eval_bnd });
                xan_mod_rw_let_binds(tail(binds), cur_mod, ldefs, ltyps, impenv, mods, tparams, neval, nbnd, seq_p, cons(vec![nlhs, vr], acc))
            })
        }
    }
}

/// Rewrite mixed bare/typed binder lists (for bind/mv-let and lambda) in module scope.
pub fn xan_mod_rw_typed_specs(pspecs: Val, cur_mod: Val, ltyps: Val, impenv: Val, mods: Val, tparams: Val, acc: Val) -> Val {
    if pspecs.is_none() {
        cons(true, reverse(acc))
    } else {
        let sp = head(pspecs);
        if al_truthy(&(al_at(sp, 1))) {
            xan_let_ok((tr(xan_mod_rw_type(al_at(sp, 2), cur_mod, ltyps, impenv, mods, tparams)))(), xan_mod_rw_typed_specs(tail(pspecs), cur_mod, ltyps, impenv, mods, tparams, cons(vec![al_at(sp, 0), tr], acc)))
        } else {
            xan_mod_rw_typed_specs(tail(pspecs), cur_mod, ltyps, impenv, mods, tparams, cons(al_at(sp, 0), acc))
        }
    }
}

/// Rewrite match patterns in module scope, distinguishing nullary ADT constructors from pattern variables (patterns are
/// pre-normalized by `xan-mnorm-eval`, so an `else` left here is an ordinary binder).
pub fn xan_mod_rw_pat(pat: Val, cur_mod: Val, ldefs: Val, ltyps: Val, impenv: Val, mods: Val, bnd: Val) -> Val {
    if (pat.is_none() || al_eq(pat, true) || numberp(pat) || stringp(pat)) {
        cons(true, cons(pat, bnd))
    } else if symbolp(pat) {
        if al_eq(pat, sym("_")) {
            cons(true, cons(pat, bnd))
        } else {
            let s = string_downcase(pat.to_string());
            let is_loc_null = if (!cur_mod.is_none()) {
                if ldefs.contains_key(s) {
                    {
                        let minfo = mods.get(cur_mod);
                        al_eq((al_at(minfo, 3)).get(s), sym("nullary"))
                    }
                } else {
                    None
                }
            } else {
                None
            };
            let imp_orig = al_map_get_or(al_at(impenv, 4), s, None);
            if ((!al_truthy(&(is_loc_null))) &&
                (!((!cur_mod.is_none()) && ldefs.contains_key(s))) &&
                al_eq(imp_orig, sym("amb-null"))) {
                cons(
                    None,
                    concat("Module error: ambiguous imported nullary ADT constructor '", s, "' in match pattern")
                )
            } else if (al_truthy(&(is_loc_null)) ||
                al_truthy(&(xan_mod_is_nullary_orig_p(imp_orig, mods))) ||
                al_truthy(&(xan_has_slash_p(s)))) {
                xan_let_ok((rr(xan_mod_rewrite_sym(pat, cur_mod, ldefs, ltyps, impenv, mods, HashMap::new())))(), cons(true, cons(rr, bnd)))
            } else {
                cons(true, cons(pat, map_put(bnd, pat, true)))
            }
        }
    } else if (pairp(pat) && al_truthy(&(xan_proper_list_p(pat))) && symbolp(head(pat))) {
        let hd = head(pat);
        if (al_eq(hd, sym("quote")) || al_eq(hd, sym("__xa_vec_lit")) || al_eq(hd, sym("__xan_float"))) {
            cons(true, cons(pat, bnd))
        } else if (al_eq(hd, sym("cons")) || al_eq(hd, sym("or"))) {
            xan_let_ok((ar(xan_mod_rw_pat_list(tail(pat), cur_mod, ldefs, ltyps, impenv, mods, bnd, None)))(), cons(true, cons(cons(hd, head(ar)), tail(ar))))
        } else {
            xan_let_ok((hr(xan_mod_rewrite_sym(hd, cur_mod, ldefs, ltyps, impenv, mods, HashMap::new())))(ar(xan_mod_rw_pat_list(tail(pat), cur_mod, ldefs, ltyps, impenv, mods, bnd, None))), cons(true, cons(cons(hr, head(ar)), tail(ar))))
        }
    } else {
        cons(true, cons(pat, bnd))
    }
}

/// Rewrite a list of nested match sub-patterns while threading newly bound pattern variables.
pub fn xan_mod_rw_pat_list(ps: Val, cur_mod: Val, ldefs: Val, ltyps: Val, impenv: Val, mods: Val, bnd: Val, acc: Val) -> Val {
    if ps.is_none() {
        cons(true, cons(reverse(acc), bnd))
    } else {
        xan_let_ok((r(xan_mod_rw_pat(head(ps), cur_mod, ldefs, ltyps, impenv, mods, bnd)))(), xan_mod_rw_pat_list(tail(ps), cur_mod, ldefs, ltyps, impenv, mods, tail(r), cons(head(r), acc)))
    }
}

/// Rewrite match clause patterns, :when guards, and bodies in module scope.
pub fn xan_mod_rw_match_clauses(cls: Val, cur_mod: Val, ldefs: Val, ltyps: Val, impenv: Val, mods: Val, tparams: Val, bnd: Val, acc: Val) -> Val {
    if cls.is_none() {
        cons(true, reverse(acc))
    } else {
        let sr = xan_split_match_clause(head(cls));
        if (al_at(sr, 0)).is_none() {
            cons(None, "Module error: malformed match clause")
        } else {
            xan_let_ok((pr(xan_mod_rw_pat(al_at(sr, 1), cur_mod, ldefs, ltyps, impenv, mods, bnd)))(
                g1(
                    if al_truthy(&(al_at(sr, 2))) {
                        xan_mod_rw_expr(al_at(sr, 3), cur_mod, ldefs, ltyps, impenv, mods, tparams, tail(pr))
                    } else {
                        cons(true, None)
                    }
                ),
                b1(xan_mod_rw_expr_list(al_at(sr, 4), cur_mod, ldefs, ltyps, impenv, mods, tparams, tail(pr), None))
            ), {
                let cl1 = if al_truthy(&(al_at(sr, 2))) {
                    cons(head(pr), cons(sym(":when"), cons(g1, b1)))
                } else {
                    cons(head(pr), b1)
                };
                xan_mod_rw_match_clauses(tail(cls), cur_mod, ldefs, ltyps, impenv, mods, tparams, bnd, cons(cl1, acc))
            })
        }
    }
}

/// Rewrite all test and body expressions in cond clauses within module scope.
pub fn xan_mod_rw_cond_clauses(cls: Val, cur_mod: Val, ldefs: Val, ltyps: Val, impenv: Val, mods: Val, tparams: Val, bnd: Val, acc: Val) -> Val {
    if cls.is_none() {
        cons(true, reverse(acc))
    } else {
        let cl = head(cls);
        if (!(pairp(cl) && al_truthy(&(xan_proper_list_p(cl))))) {
            cons(None, "Module error: malformed cond clause")
        } else {
            xan_let_ok((e1(xan_mod_rw_expr_list(cl, cur_mod, ldefs, ltyps, impenv, mods, tparams, bnd, None)))(), xan_mod_rw_cond_clauses(tail(cls), cur_mod, ldefs, ltyps, impenv, mods, tparams, bnd, cons(e1, acc)))
        }
    }
}

/// Rewrite case branch bodies while keeping literal dispatch keys untouched.
pub fn xan_mod_rw_case_clauses(cls: Val, cur_mod: Val, ldefs: Val, ltyps: Val, impenv: Val, mods: Val, tparams: Val, bnd: Val, acc: Val) -> Val {
    if cls.is_none() {
        cons(true, reverse(acc))
    } else {
        let cl = head(cls);
        if (!(pairp(cl) && al_truthy(&(xan_proper_list_p(cl))) && pairp(tail(cl)))) {
            cons(None, "Module error: malformed case clause")
        } else {
            xan_let_ok((e1(xan_mod_rw_expr_list(tail(cl), cur_mod, ldefs, ltyps, impenv, mods, tparams, bnd, None)))(), xan_mod_rw_case_clauses(tail(cls), cur_mod, ldefs, ltyps, impenv, mods, tparams, bnd, cons(cons(head(cl), e1), acc)))
        }
    }
}

/// Rewrite an expression in module or top-level scope, resolving qualified/imported names and rejecting builtin shadowing.
pub fn xan_mod_rw_expr(expr: Val, cur_mod: Val, ldefs: Val, ltyps: Val, impenv: Val, mods: Val, tparams: Val, bnd: Val) -> Val {
    if symbolp(expr) {
        xan_mod_rewrite_sym(expr, cur_mod, ldefs, (if cur_mod.is_none() { HashMap::new() } else { ltyps }), impenv, mods, bnd)
    } else if (!pairp(expr)) {
        cons(true, expr)
    } else if (!al_truthy(&(xan_proper_list_p(expr)))) {
        cons(true, expr)
    } else {
        let hd = head(expr);
        if (al_eq(hd, sym("quote")) || al_eq(hd, sym("__xa_vec_lit")) || al_eq(hd, sym("__xan_float"))) {
            cons(true, expr)
        } else if (al_eq(hd, sym("let")) || al_eq(hd, sym("par-let")) || al_eq(hd, sym("let*"))) {
            if ((xan_proper_list_len(expr) < 3) || (!al_truthy(&(xan_proper_list_p(head(tail(expr))))))) {
                xan_err_cat("Module error: malformed ", hd.to_string())
            } else {
                xan_let_ok((br(xan_mod_rw_let_binds(head(tail(expr)), cur_mod, ldefs, ltyps, impenv, mods, tparams, bnd, bnd, al_eq(hd, sym("let*")), None)))(bd(xan_mod_rw_expr_list(tail(tail(expr)), cur_mod, ldefs, ltyps, impenv, mods, tparams, tail(br), None))), cons(true, cons(hd, cons(head(br), bd))))
            }
        } else if ((al_eq(hd, sym("bind")) || al_eq(hd, sym("mv-let"))) && (!bnd.contains_key(hd))) {
            if (xan_proper_list_len(expr) < 4) {
                xan_err_cat("Module error: malformed ", hd.to_string())
            } else {
                xan_let_ok((bv(xan_parse_bind_specs(head(tail(expr)), concat("module ", hd.to_string()))))(
                    bs1(xan_mod_rw_typed_specs(al_at(bv, 1), cur_mod, ltyps, impenv, mods, tparams, None)),
                    p1(xan_mod_rw_expr(nth(2, expr), cur_mod, ldefs, ltyps, impenv, mods, tparams, bnd)),
                    bd(xan_mod_rw_expr_list(tail(tail(tail(expr))), cur_mod, ldefs, ltyps, impenv, mods, tparams, xan_mod_bind_syms(al_at(bv, 0), bnd), None))
                ), cons(true, cons(hd, cons(bs1, cons(p1, bd)))))
            }
        } else if (al_eq(hd, sym("lambda")) && (!bnd.contains_key(hd))) {
            xan_let_ok((lv(xan_split_lambda(expr, "module lambda")))(
                ps1(xan_mod_rw_typed_specs(al_at(lv, 1), cur_mod, ltyps, impenv, mods, tparams, None)),
                rps(
                    if al_truthy(&(al_at(lv, 6))) {
                        {
                            let rsp = al_at(lv, 7);
                            if al_truthy(&(al_at(rsp, 1))) {
                                xan_let_ok((rtr(xan_mod_rw_type(al_at(rsp, 2), cur_mod, ltyps, impenv, mods, tparams)))(), cons(true, append(ps1, vec![sym("&rest"), vec![al_at(rsp, 0), rtr]])))
                            } else {
                                cons(true, append(ps1, vec![sym("&rest"), al_at(rsp, 0)]))
                            }
                        }
                    } else {
                        cons(true, ps1)
                    }
                ),
                rr(
                    if al_truthy(&(al_at(lv, 3))) {
                        xan_mod_rw_type(al_at(lv, 4), cur_mod, ltyps, impenv, mods, tparams)
                    } else {
                        cons(true, None)
                    }
                ),
                bd(xan_mod_rw_expr_list(al_at(lv, 5), cur_mod, ldefs, ltyps, impenv, mods, tparams, xan_mod_bind_syms(al_at(lv, 0), bnd), None))
            ), {
                let tail_2 = (if al_truthy(&(al_at(lv, 3))) { cons(sym("->"), cons(rr, bd)) } else { bd });
                cons(true, cons(sym("lambda"), cons(rps, tail_2)))
            })
        } else if al_eq(hd, sym("cond")) {
            xan_let_ok((c1(xan_mod_rw_cond_clauses(tail(expr), cur_mod, ldefs, ltyps, impenv, mods, tparams, bnd, None)))(), cons(true, cons(sym("cond"), c1)))
        } else if al_eq(hd, sym("case")) {
            if (xan_proper_list_len(expr) < 2) {
                cons(None, "Module error: malformed case")
            } else {
                xan_let_ok((s1(xan_mod_rw_expr(head(tail(expr)), cur_mod, ldefs, ltyps, impenv, mods, tparams, bnd)))(c1(xan_mod_rw_case_clauses(tail(tail(expr)), cur_mod, ldefs, ltyps, impenv, mods, tparams, bnd, None))), cons(true, cons(sym("case"), cons(s1, c1))))
            }
        } else if al_eq(hd, sym("match")) {
            if (xan_proper_list_len(expr) < 2) {
                cons(None, "Module error: malformed match")
            } else {
                xan_let_ok((s1(xan_mod_rw_expr(head(tail(expr)), cur_mod, ldefs, ltyps, impenv, mods, tparams, bnd)))(c1(xan_mod_rw_match_clauses(tail(tail(expr)), cur_mod, ldefs, ltyps, impenv, mods, tparams, bnd, None))), cons(true, cons(sym("match"), cons(s1, c1))))
            }
        } else if (al_eq(hd, sym("pack-dyn")) && (!bnd.contains_key(hd)) && (xan_proper_list_len(expr) == 3)) {
            xan_let_ok((sp(xan_mod_rw_type(head(tail(expr)), cur_mod, ltyps, impenv, mods, tparams)))(v1(xan_mod_rw_expr(nth(2, expr), cur_mod, ldefs, ltyps, impenv, mods, tparams, bnd))), cons(true, vec![sym("pack-dyn"), sp, v1]))
        } else {
            let hs = string_downcase(hd.to_string());
            let shadow_res = if al_truthy(&(xan_reserved_op_p(hd))) {
                (((!cur_mod.is_none()) && ldefs.contains_key(hs)) || (al_at(impenv, 0)).contains_key(hs))
            } else {
                None
            };
            if al_truthy(&(shadow_res)) {
                cons(None, concat("Module error: cannot shadow builtin/special op '", hs, "'"))
            } else {
                xan_let_ok((h1(
                    if al_truthy(&(xan_reserved_op_p(hd))) {
                        cons(true, hd)
                    } else {
                        xan_mod_rewrite_sym(hd, cur_mod, ldefs, (if cur_mod.is_none() { HashMap::new() } else { ltyps }), impenv, mods, bnd)
                    }
                ))(a1(xan_mod_rw_expr_list(tail(expr), cur_mod, ldefs, ltyps, impenv, mods, tparams, bnd, None))), cons(true, cons(h1, a1)))
            }
        }
    }
}

/// Insert a list of bound local variable symbols into a lexical binder set.
pub fn xan_mod_bind_syms(syms: Val, bnd: Val) -> Val {
    if syms.is_none() {
        bnd
    } else {
        xan_mod_bind_syms(tail(syms), map_put(bnd, head(syms), true))
    }
}

/// Rewrite function parameter types and inline refinement predicates in module scope, preserving trailing &rest syntax.
pub fn xan_mod_rw_params(ps: Val, cur_mod: Val, ldefs: Val, ltyps: Val, impenv: Val, mods: Val, tparams: Val, bnd: Val, acc: Val) -> Val {
    if ps.is_none() {
        cons(true, cons(reverse(acc), bnd))
    } else if (!pairp(ps)) {
        cons(None, "Module error: malformed parameter list")
    } else {
        let p = head(ps);
        if al_truthy(&(xan_rest_kw_p(p))) {
            if (tail(ps).is_none() || (!pairp(tail(ps))) || (!tail(tail(ps)).is_none())) {
                cons(None, "Module error: malformed &rest parameter")
            } else {
                let rp = head(tail(ps));
                if (al_truthy(&(xan_name_sym_p(rp))) && (!al_truthy(&(xan_rest_kw_p(rp))))) {
                    cons(true, cons(reverse(cons(rp, cons(p, acc))), map_put(bnd, rp, true)))
                } else if (pairp(rp) &&
                    (xan_proper_list_len(rp) == 2) &&
                    symbolp(head(rp)) &&
                    (!head(rp).is_none()) &&
                    (!(al_eq(head(rp), true))) &&
                    (!al_truthy(&(xan_rest_kw_p(head(rp)))))) {
                    xan_let_ok((tr(xan_mod_rw_type(head(tail(rp)), cur_mod, ltyps, impenv, mods, tparams)))(), cons(true, cons(reverse(cons(vec![head(rp), tr], cons(p, acc))), map_put(bnd, head(rp), true))))
                } else if (pairp(rp) &&
                    (xan_proper_list_len(rp) == 3) &&
                    symbolp(head(rp)) &&
                    (!head(rp).is_none()) &&
                    (!(al_eq(head(rp), true))) &&
                    (!al_truthy(&(xan_rest_kw_p(head(rp)))))) {
                    xan_let_ok((tr(xan_mod_rw_type(head(tail(rp)), cur_mod, ltyps, impenv, mods, tparams)))(), {
                        let nbnd = map_put(bnd, head(rp), true);
                        xan_let_ok((pr(xan_mod_rw_expr(nth(2, rp), cur_mod, ldefs, ltyps, impenv, mods, tparams, nbnd)))(), cons(true, cons(reverse(cons(vec![head(rp), tr, pr], cons(p, acc))), nbnd)))
                    })
                } else {
                    cons(None, "Module error: malformed &rest parameter")
                }
            }
        } else if symbolp(p) {
            xan_mod_rw_params(tail(ps), cur_mod, ldefs, ltyps, impenv, mods, tparams, map_put(bnd, p, true), cons(p, acc))
        } else if (pairp(p) && (xan_proper_list_len(p) == 2) && symbolp(head(p))) {
            xan_let_ok((tr(xan_mod_rw_type(head(tail(p)), cur_mod, ltyps, impenv, mods, tparams)))(), xan_mod_rw_params(tail(ps), cur_mod, ldefs, ltyps, impenv, mods, tparams, map_put(bnd, head(p), true), cons(vec![head(p), tr], acc)))
        } else if (pairp(p) && (xan_proper_list_len(p) == 3) && symbolp(head(p))) {
            xan_let_ok((tr(xan_mod_rw_type(head(tail(p)), cur_mod, ltyps, impenv, mods, tparams)))(), {
                let nbnd = map_put(bnd, head(p), true);
                xan_let_ok((pr(xan_mod_rw_expr(nth(2, p), cur_mod, ldefs, ltyps, impenv, mods, tparams, nbnd)))(), xan_mod_rw_params(tail(ps), cur_mod, ldefs, ltyps, impenv, mods, tparams, nbnd, cons(vec![head(p), tr, pr], acc)))
            })
        } else {
            cons(None, "Module error: malformed parameter")
        }
    }
}

/// Rewrite field type expressions in a struct declaration during module flattening.
pub fn xan_mod_rw_struct_fields(fs: Val, cur_mod: Val, ltyps: Val, impenv: Val, mods: Val, tparams: Val, acc: Val) -> Val {
    if fs.is_none() {
        cons(true, reverse(acc))
    } else {
        let f = head(fs);
        if (pairp(f) && (xan_proper_list_len(f) == 2) && symbolp(head(f))) {
            xan_let_ok((tr(xan_mod_rw_type(head(tail(f)), cur_mod, ltyps, impenv, mods, tparams)))(), xan_mod_rw_struct_fields(tail(fs), cur_mod, ltyps, impenv, mods, tparams, cons(vec![head(f), tr], acc)))
        } else {
            xan_mod_rw_struct_fields(tail(fs), cur_mod, ltyps, impenv, mods, tparams, cons(f, acc))
        }
    }
}

/// Qualify ADT variant names and rewrite variant field types during module flattening.
pub fn xan_mod_rw_data_vars(vs: Val, cur_mod: Val, ltyps: Val, impenv: Val, mods: Val, tparams: Val, acc: Val) -> Val {
    if vs.is_none() {
        cons(true, reverse(acc))
    } else {
        let v = head(vs);
        if symbolp(v) {
            let nv = (if cur_mod.is_none() { v } else { xan_mod_qual_sym(cur_mod, string_downcase(v.to_string())) });
            xan_mod_rw_data_vars(tail(vs), cur_mod, ltyps, impenv, mods, tparams, cons(nv, acc))
        } else if (pairp(v) && al_truthy(&(xan_proper_list_p(v))) && symbolp(head(v))) {
            let nv = if cur_mod.is_none() {
                head(v)
            } else {
                xan_mod_qual_sym(cur_mod, string_downcase(head(v).to_string()))
            };
            xan_let_ok((fr(xan_mod_rw_struct_fields(tail(v), cur_mod, ltyps, impenv, mods, tparams, None)))(), xan_mod_rw_data_vars(tail(vs), cur_mod, ltyps, impenv, mods, tparams, cons(cons(nv, fr), acc)))
        } else {
            cons(None, "Module error: malformed data variant")
        }
    }
}

/// Check whether a symbol is a type name or type constructor to disambiguate return refinements from parameterized types.
pub fn xan_mod_is_type_head_p(sym_2: Val, cur_mod: Val, ltyps: Val, impenv: Val, mods: Val) -> Val {
    if (!symbolp(sym_2)) {
        None
    } else {
        let s = string_downcase(sym_2.to_string());
        al_or(
            xan_known_prim_type_p(sym_2),
            || if (s == "fn") {
                true
            } else {
                if (s == "function") {
                    true
                } else {
                    if (s == "values") {
                        true
                    } else {
                        if (s == "struct") {
                            true
                        } else {
                            if (s == "?") {
                                true
                            } else {
                                if (s == "tuple") {
                                    true
                                } else {
                                    if (s == "future") {
                                        true
                                    } else {
                                        if ltyps.contains_key(s) {
                                            true
                                        } else {
                                            al_or(
                                                if (al_at(impenv, 4)).contains_key(s) {
                                                    {
                                                        let orig = (al_at(impenv, 4)).get(s);
                                                        (pairp(orig) && (al_at(mods.get(head(orig)), 2)).contains_key(tail(orig)))
                                                    }
                                                } else {
                                                    None
                                                },
                                                || {
                                                    let sl = xan_last_slash_loop(s, 0, -1);
                                                    if (sl >= 0) {
                                                        let pfx = (&s[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                                                        let nm = (&s[al_wrap((sl + 1))..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                                                        let amap = al_at(impenv, 2);
                                                        let iset = al_at(impenv, 3);
                                                        let tgt = (if amap.contains_key(pfx) { amap.get(pfx) } else { (if iset.contains_key(pfx) { pfx } else { None }) });
                                                        ((!tgt.is_none()) && (al_at(mods.get(tgt), 2)).contains_key(nm))
                                                    } else {
                                                        None
                                                    }
                                                }
                                            )
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        )
    }
}

/// Explicit-stack walk checking whether an expression contains an unquoted value reference to 'result',
/// skipping declared type heads like (Result i64 str) so ADT/type names named Result are not confused with 'result'.
pub fn xan_ret_mentions_result_loop(stk: Val, cur_mod: Val, ltyps: Val, impenv: Val, mods: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let e = head(stk);
        let rem = tail(stk);
        if symbolp(e) {
            if (string_downcase(e.to_string()) == "result") {
                true
            } else {
                xan_ret_mentions_result_loop(rem, cur_mod, ltyps, impenv, mods)
            }
        } else if pairp(e) {
            let hd = head(e);
            if (symbolp(hd) &&
                (al_eq(hd, sym("quote")) || al_eq(hd, sym("__xa_vec_lit")) || al_eq(hd, sym("__xan_float")))) {
                xan_ret_mentions_result_loop(rem, cur_mod, ltyps, impenv, mods)
            } else if (symbolp(hd) && al_truthy(&(xan_mod_is_type_head_p(hd, cur_mod, ltyps, impenv, mods)))) {
                xan_ret_mentions_result_loop(cons(tail(e), rem), cur_mod, ltyps, impenv, mods)
            } else {
                xan_ret_mentions_result_loop(cons(hd, cons(tail(e), rem)), cur_mod, ltyps, impenv, mods)
            }
        } else {
            xan_ret_mentions_result_loop(rem, cur_mod, ltyps, impenv, mods)
        }
    }
}

/// Detect whether a return-annotation subform mentions 'result' as a value, distinguishing refinements from type args.
pub fn xan_ret_mentions_result_p(expr: Val, cur_mod: Val, ltyps: Val, impenv: Val, mods: Val) -> Val {
    xan_ret_mentions_result_loop(vec![expr], cur_mod, ltyps, impenv, mods)
}

/// Check whether every member of an (or ...) subform looks like a type expression rather than a boolean predicate in module scope.
pub fn xan_mod_or_members_type_p(xs: Val, cur_mod: Val, ltyps: Val, impenv: Val, mods: Val, tparams: Val) -> Val {
    if xs.is_none() {
        true
    } else if pairp(xs) {
        let m = head(xs);
        if al_truthy(&((if m.is_none() { true } else { (if symbolp(m) { if tparams.contains_key(m) {
                true
            } else {
                xan_mod_is_type_head_p(m, cur_mod, ltyps, impenv, mods)
            } } else { (if (pairp(m) && al_truthy(&(xan_proper_list_p(m))) && symbolp(head(m))) { if (string_downcase(head(m).to_string()) == "or") {
                xan_mod_or_type_p(m, cur_mod, ltyps, impenv, mods, tparams)
            } else {
                xan_mod_is_type_head_p(head(m), cur_mod, ltyps, impenv, mods)
            } } else { None }) }) }))) {
            xan_mod_or_members_type_p(tail(xs), cur_mod, ltyps, impenv, mods, tparams)
        } else {
            None
        }
    } else {
        None
    }
}

/// Return true if expr is a type-shaped (or T1 T2 ...) union rather than a boolean predicate expression.
pub fn xan_mod_or_type_p(expr: Val, cur_mod: Val, ltyps: Val, impenv: Val, mods: Val, tparams: Val) -> Val {
    if pairp(expr) {
        if al_truthy(&(xan_proper_list_p(expr))) {
            if (xan_proper_list_len(expr) >= 3) {
                if symbolp(head(expr)) {
                    if (string_downcase(head(expr).to_string()) == "or") {
                        xan_mod_or_members_type_p(tail(expr), cur_mod, ltyps, impenv, mods, tparams)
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

/// Rewrite a return type or inline refined return spec (with 'result bound) during module flattening.
pub fn xan_mod_rw_ret_spec(spec: Val, cur_mod: Val, ldefs: Val, ltyps: Val, impenv: Val, mods: Val, tparams: Val, bnd: Val) -> Val {
    if (pairp(spec) &&
        (xan_proper_list_len(spec) == 2) &&
        pairp(head(tail(spec))) &&
        (!(symbolp(head(spec)) &&
            al_truthy(&({
                let s0 = string_downcase(head(spec).to_string());
                (
                    (s0 == "?") ||
                    ((s0 == "or") || ((s0 == "tuple") || ((s0 == "values") || ((s0 == "fn") || (s0 == "struct")))))
                )
            })))) &&
        (!(symbolp(head(spec)) &&
            al_truthy(&({
                let s0 = string_downcase(head(spec).to_string());
                if (s0 == "list") {
                    true
                } else {
                    if (s0 == "vec") {
                        true
                    } else {
                        if (s0 == "pvec") {
                            true
                        } else {
                            if (s0 == "!vec") {
                                true
                            } else {
                                if (s0 == "future") {
                                    true
                                } else {
                                    if (s0 == "pid") {
                                        true
                                    } else {
                                        if (!al_truthy(&(xan_known_prim_type_p(head(spec))))) {
                                            xan_mod_is_type_head_p(head(spec), cur_mod, ltyps, impenv, mods)
                                        } else {
                                            None
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            })) &&
            al_truthy(&(xan_mod_or_type_p(head(tail(spec)), cur_mod, ltyps, impenv, mods, tparams))) &&
            (!(al_truthy(&(xan_ret_mentions_result_p(head(tail(spec)), cur_mod, ltyps, impenv, mods))))))) &&
        (al_truthy(&(xan_ret_mentions_result_p(head(tail(spec)), cur_mod, ltyps, impenv, mods))) ||
            (!(al_truthy(&(xan_mod_is_type_head_p(head(head(tail(spec))), cur_mod, ltyps, impenv, mods))))))) {
        xan_let_ok((tr(xan_mod_rw_type(head(spec), cur_mod, ltyps, impenv, mods, tparams)))(er(xan_mod_rw_expr(head(tail(spec)), cur_mod, ldefs, ltyps, impenv, mods, tparams, map_put(bnd, sym("result"), true)))), cons(true, vec![tr, er]))
    } else {
        xan_mod_rw_type(spec, cur_mod, ltyps, impenv, mods, tparams)
    }
}

/// Rewrite leading requires/ensures/decreases contract clauses and body expressions in module scope.
pub fn xan_mod_rw_clauses_and_body(rest: Val, cur_mod: Val, ldefs: Val, ltyps: Val, impenv: Val, mods: Val, tparams: Val, bnd: Val, acc: Val) -> Val {
    if rest.is_none() {
        cons(true, reverse(acc))
    } else {
        let f = head(rest);
        if (pairp(f) &&
            al_truthy(&(xan_proper_list_p(f))) &&
            symbolp(head(f)) &&
            (al_eq(head(f), sym("requires")) ||
                al_eq(head(f), sym("ensures")) ||
                al_eq(head(f), sym("decreases")))) {
            let ebnd = (if al_eq(head(f), sym("ensures")) { map_put(bnd, sym("result"), true) } else { bnd });
            xan_let_ok((er(xan_mod_rw_expr_list(tail(f), cur_mod, ldefs, ltyps, impenv, mods, tparams, ebnd, None)))(), xan_mod_rw_clauses_and_body(tail(rest), cur_mod, ldefs, ltyps, impenv, mods, tparams, bnd, cons(cons(head(f), er), acc)))
        } else {
            xan_let_ok((br(xan_mod_rw_expr_list(rest, cur_mod, ldefs, ltyps, impenv, mods, tparams, bnd, None)))(), cons(true, xan_rev_append(acc, br)))
        }
    }
}

/// Base name of a possibly `mod/name` qualified source reference: everything after the last `/`.
pub fn xan_mod_base_name(s: Val) -> Val {
    let sl = xan_last_slash_loop(s, 0, -1);
    if (sl < 0) {
        s
    } else {
        (&s[al_wrap((sl + 1))..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }
}

/// Module prefix a resolved trait name carries, found by stripping the trait's own base name off the
/// flattened symbol. An impl's methods take that same prefix, so an impl written in one module still defines
/// the methods of the trait another module declares, exactly as the shared naming contract requires.
pub fn xan_mod_trait_prefix(resolved: Val, raw: Val) -> Val {
    let r = string_downcase(resolved.to_string());
    let b = xan_mod_base_name(string_downcase(raw.to_string()));
    let n = r.len();
    let m = b.len();
    if ((n > m) &&
        ((&r[al_wrap((n - m))..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == b)) {
        (&r[0..al_wrap((n - m))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else {
        ""
    }
}

/// Qualify one list of trait names (a `:super` list or a header bound) through the module's local and
/// imported scopes, so a bound written inside a module names that module's own flattened trait.
pub fn xan_mod_rw_trait_names(ts: Val, cur_mod: Val, ltyps: Val, impenv: Val, mods: Val, acc: Val) -> Val {
    if ts.is_none() {
        cons(true, reverse(acc))
    } else {
        xan_let_ok((r(xan_mod_rewrite_sym(head(ts), cur_mod, HashMap::new(), ltyps, impenv, mods, HashMap::new())))(), xan_mod_rw_trait_names(tail(ts), cur_mod, ltyps, impenv, mods, cons(r, acc)))
    }
}

/// Qualify the trait names a constrained generic header binds, leaving plain type and effect parameters alone.
pub fn xan_mod_rw_hdr_params(ps: Val, cur_mod: Val, ltyps: Val, impenv: Val, mods: Val, acc: Val) -> Val {
    if ps.is_none() {
        cons(true, reverse(acc))
    } else {
        let p = head(ps);
        if (!(pairp(p) &&
            al_truthy(&(xan_proper_list_p(p))) &&
            (xan_proper_list_len(p) >= 2) &&
            symbolp(head(p)))) {
            xan_mod_rw_hdr_params(tail(ps), cur_mod, ltyps, impenv, mods, cons(p, acc))
        } else {
            xan_let_ok((trs(xan_mod_rw_trait_names(tail(p), cur_mod, ltyps, impenv, mods, None)))(), xan_mod_rw_hdr_params(tail(ps), cur_mod, ltyps, impenv, mods, cons(cons(head(p), trs), acc)))
        }
    }
}

/// Qualify the supertrait list of a `:super` option, accepting both the single `(Eq a)` and the
/// `((Eq a) (Show a))` spellings so a supertrait declared in another module resolves through its import.
pub fn xan_mod_rw_supers(sv: Val, cur_mod: Val, ltyps: Val, impenv: Val, mods: Val) -> Val {
    if (!(pairp(sv) && al_truthy(&(xan_proper_list_p(sv))))) {
        cons(None, "Module error: malformed :super list in trait")
    } else if symbolp(head(sv)) {
        xan_let_ok((hr(xan_mod_rewrite_sym(head(sv), cur_mod, HashMap::new(), ltyps, impenv, mods, HashMap::new())))(), cons(true, cons(hr, tail(sv))))
    } else {
        xan_mod_rw_supers_list(sv, cur_mod, ltyps, impenv, mods, None)
    }
}

/// Qualify each `(Trait tyvar)` entry of a multi-supertrait `:super` list.
pub fn xan_mod_rw_supers_list(svs: Val, cur_mod: Val, ltyps: Val, impenv: Val, mods: Val, acc: Val) -> Val {
    if svs.is_none() {
        cons(true, reverse(acc))
    } else {
        let e = head(svs);
        if (!(pairp(e) && al_truthy(&(xan_proper_list_p(e))) && symbolp(head(e)))) {
            cons(None, "Module error: malformed :super entry in trait")
        } else {
            xan_let_ok((hr(xan_mod_rewrite_sym(head(e), cur_mod, HashMap::new(), ltyps, impenv, mods, HashMap::new())))(), xan_mod_rw_supers_list(tail(svs), cur_mod, ltyps, impenv, mods, cons(cons(hr, tail(e)), acc)))
        }
    }
}

/// Flatten one bodyless trait method spec `(m ((x a) ...) -> R contract...)`: qualify the method name and the
/// types it mentions, keeping the trait's own type variables unqualified, and rewrite its contract clauses.
pub fn xan_mod_rw_method_spec(m: Val, cur_mod: Val, ldefs: Val, ltyps: Val, impenv: Val, mods: Val, tps: Val) -> Val {
    if (!((xan_proper_list_len(m) >= 4) &&
        symbolp(head(m)) &&
        al_truthy(&(xan_proper_list_p(head(tail(m))))) &&
        al_truthy(&(xan_arrow_sym_p(nth(2, m)))))) {
        cons(None, "Module error: malformed trait method spec")
    } else {
        xan_let_ok((nm(xan_mod_rewrite_sym(head(m), cur_mod, ldefs, HashMap::new(), impenv, mods, HashMap::new())))(pr(xan_mod_rw_params(head(tail(m)), cur_mod, ldefs, ltyps, impenv, mods, tps, HashMap::new(), None))), {
            let bnd = tail(pr);
            let tail0 = tail(tail(tail(tail(m))));
            let has_cap = (if pairp(tail0) { xan_cap_form_p(head(tail0)) } else { None });
            let tail1 = (if al_truthy(&(has_cap)) { tail(tail0) } else { tail0 });
            xan_let_ok((rr(xan_mod_rw_ret_spec(nth(3, m), cur_mod, ldefs, ltyps, impenv, mods, tps, bnd)))(cr(xan_mod_rw_clauses_and_body(tail1, cur_mod, ldefs, ltyps, impenv, mods, tps, bnd, None))), {
                let tail2 = (if al_truthy(&(has_cap)) { cons(head(tail0), cr) } else { cr });
                cons(true, cons(nm, cons(head(pr), cons(sym("->"), cons(rr, tail2)))))
            })
        })
    }
}

/// Flatten one trait member carrying a body: a Wave-T11 default method `(def m ((x a) ...) -> R body...)`.
/// It is rewritten like an ordinary def except that the trait's type variables stay unqualified.
pub fn xan_mod_rw_trait_def(d: Val, cur_mod: Val, ldefs: Val, ltyps: Val, impenv: Val, mods: Val, tps: Val, nmfx: Val) -> Val {
    if (!((xan_proper_list_len(d) >= 4) &&
        symbolp(head(tail(d))) &&
        al_truthy(&(xan_proper_list_p(nth(2, d)))))) {
        cons(None, "Module error: malformed default trait method")
    } else {
        xan_let_ok((nm(
            (if al_truthy(&(xan_has_slash_p(head(tail(d)).to_string()))) { cons(
                None,
                concat("Module error: an impl or trait method name may not be qualified: ", head(tail(d)).to_string())
            ) } else { (if (!nmfx.is_none()) { cons(true, string_to_symbol(concat(nmfx, string_downcase(head(tail(d)).to_string())))) } else { xan_mod_rewrite_sym(head(tail(d)), cur_mod, ldefs, HashMap::new(), impenv, mods, HashMap::new()) }) })
        ))(pr(xan_mod_rw_params(nth(2, d), cur_mod, ldefs, ltyps, impenv, mods, tps, HashMap::new(), None))), {
            let bnd = tail(pr);
            let rest0 = tail(tail(tail(d)));
            let has_ret = if pairp(rest0) {
                (if al_truthy(&(xan_arrow_sym_p(head(rest0)))) { pairp(tail(rest0)) } else { None })
            } else {
                None
            };
            let rest1 = (if al_truthy(&(has_ret)) { tail(tail(rest0)) } else { rest0 });
            let has_cap = if pairp(rest1) {
                (if al_truthy(&(xan_cap_form_p(head(rest1)))) { pairp(tail(rest1)) } else { None })
            } else {
                None
            };
            let rest2 = (if al_truthy(&(has_cap)) { tail(rest1) } else { rest1 });
            xan_let_ok((rr(
                if al_truthy(&(has_ret)) {
                    xan_mod_rw_ret_spec(head(tail(rest0)), cur_mod, ldefs, ltyps, impenv, mods, tps, bnd)
                } else {
                    cons(true, None)
                }
            ))(br(xan_mod_rw_clauses_and_body(rest2, cur_mod, ldefs, ltyps, impenv, mods, tps, bnd, None))), {
                let br2 = (if al_truthy(&(has_cap)) { cons(head(rest1), br) } else { br });
                cons(
                    true,
                    cons(
                        head(d),
                        cons(nm, cons(head(pr), (if al_truthy(&(has_ret)) { cons(sym("->"), cons(rr, br2)) } else { br2 })))
                    )
                )
            })
        })
    }
}

/// Flatten every member of a trait declaration in order: `:super` options, bodyless method specs and
/// Wave-T11 default methods. An unreadable member fails the module closed rather than passing through.
pub fn xan_mod_rw_trait_items(items: Val, cur_mod: Val, ldefs: Val, ltyps: Val, impenv: Val, mods: Val, tps: Val, acc: Val) -> Val {
    if items.is_none() {
        cons(true, reverse(acc))
    } else if (symbolp(head(items)) &&
        (string_downcase(head(items).to_string()) == ":super") &&
        pairp(tail(items))) {
        xan_let_ok((sr(xan_mod_rw_supers(head(tail(items)), cur_mod, ltyps, impenv, mods)))(), xan_mod_rw_trait_items(tail(tail(items)), cur_mod, ldefs, ltyps, impenv, mods, tps, cons(sr, cons(head(items), acc))))
    } else if (!(pairp(head(items)) &&
        al_truthy(&(xan_proper_list_p(head(items)))) &&
        symbolp(head(head(items))))) {
        cons(None, "Module error: malformed trait member")
    } else if al_truthy(&(xan_mod_assoc_entry_p(head(items)))) {
        xan_let_ok((ar(xan_mod_rw_assoc_decl(head(items), cur_mod, ltyps, impenv, mods)))(), xan_mod_rw_trait_items(tail(items), cur_mod, ldefs, ltyps, impenv, mods, tps, cons(ar, acc)))
    } else if al_truthy(&(xan_def_head_p(head(head(items))))) {
        xan_let_ok((dr(xan_mod_rw_trait_def(head(items), cur_mod, ldefs, ltyps, impenv, mods, tps, None)))(), xan_mod_rw_trait_items(tail(items), cur_mod, ldefs, ltyps, impenv, mods, tps, cons(dr, acc)))
    } else {
        xan_let_ok((sr(xan_mod_rw_method_spec(head(items), cur_mod, ldefs, ltyps, impenv, mods, tps)))(), xan_mod_rw_trait_items(tail(items), cur_mod, ldefs, ltyps, impenv, mods, tps, cons(sr, acc)))
    }
}

/// Flatten a trait's `(:type Name Bound ...)` declaration: the name becomes the module member `m__name` (the
/// spelling every reference in the module's type scope resolves to) and each bound resolves as a trait name.
pub fn xan_mod_rw_assoc_decl(e: Val, cur_mod: Val, ltyps: Val, impenv: Val, mods: Val) -> Val {
    xan_let_ok((an(xan_mod_assoc_name(e, (if cur_mod.is_none() { "<top>" } else { cur_mod }))))(bs(xan_mod_rw_trait_names(tail(tail(e)), cur_mod, ltyps, impenv, mods, None))), cons(
        true,
        cons(
            head(e),
            cons((if cur_mod.is_none() { head(tail(e)) } else { xan_mod_qual_sym(cur_mod, an) }), bs)
        )
    ))
}

/// Flatten an impl's `(:type Name T)` binding: the name resolves through the module's type scope and imports to
/// the trait's own `m__name` member (an unresolvable name stays bare, so the trait pass refuses it) and `T` is
/// rewritten as a type with the impl's own type parameters kept.
pub fn xan_mod_rw_assoc_bind(e: Val, cur_mod: Val, ltyps: Val, impenv: Val, mods: Val, tps: Val) -> Val {
    if (!(al_truthy(&(xan_proper_list_p(e))) &&
        (xan_proper_list_len(e) == 3) &&
        symbolp(head(tail(e))) &&
        (!head(tail(e)).is_none()))) {
        cons(None, "Module error: malformed associated type binding, expected (:type Name T)")
    } else {
        xan_let_ok((nr(xan_mod_rewrite_sym(head(tail(e)), cur_mod, HashMap::new(), ltyps, impenv, mods, tps)))(tr(xan_mod_rw_type(nth(2, e), cur_mod, ltyps, impenv, mods, tps))), cons(true, vec![head(e), nr, tr]))
    }
}

/// Flatten a module-scoped `(trait (Name tv ...) ...)` into a qualified top-level trait, so a trait declared in
/// module m becomes m's own trait with m's own method and associated type names and no two modules collide.
/// A Wave-T15 trait may take several type parameters; all of them stay unqualified in its members.
pub fn xan_mod_rw_trait(f: Val, cur_mod: Val, ldefs: Val, ltyps: Val, impenv: Val, mods: Val) -> Val {
    let hdr = (if pairp(tail(f)) { head(tail(f)) } else { None });
    if (!(pairp(hdr) &&
        al_truthy(&(xan_proper_list_p(hdr))) &&
        (xan_proper_list_len(hdr) >= 2) &&
        symbolp(head(hdr)) &&
        (!head(hdr).is_none()) &&
        al_truthy(&(xan_mod_tyvar_list_p(tail(hdr)))))) {
        cons(None, "Module error: malformed trait header, expected (trait (Name a ...) method ...)")
    } else {
        let tn = head(hdr);
        let tvs = tail(hdr);
        let ntn = if cur_mod.is_none() {
            tn
        } else {
            xan_mod_qual_sym(cur_mod, string_downcase(tn.to_string()))
        };
        let tps = xan_mod_bind_syms(tvs, HashMap::new());
        xan_let_ok((mr(xan_mod_rw_trait_items(tail(tail(f)), cur_mod, ldefs, ltyps, impenv, mods, tps, None)))(), cons(true, vec![cons(sym("trait"), cons(cons(ntn, tvs), mr))]))
    }
}

/// Flatten every member of an impl block, qualifying each method name through the same scope the trait's own
/// declaration used, so an impl's lowered method is the one its trait declares; a Wave-T15 `(:type Name T)`
/// binding resolves its name in the type scope instead.
pub fn xan_mod_rw_impl_defs(ds: Val, cur_mod: Val, ldefs: Val, ltyps: Val, impenv: Val, mods: Val, tps: Val, nmfx: Val, acc: Val) -> Val {
    if ds.is_none() {
        cons(true, reverse(acc))
    } else {
        xan_let_ok((dr(
            if al_truthy(&(xan_mod_assoc_entry_p(head(ds)))) {
                xan_mod_rw_assoc_bind(head(ds), cur_mod, ltyps, impenv, mods, tps)
            } else {
                xan_mod_rw_trait_def(head(ds), cur_mod, ldefs, ltyps, impenv, mods, tps, nmfx)
            }
        ))(), xan_mod_rw_impl_defs(tail(ds), cur_mod, ldefs, ltyps, impenv, mods, tps, nmfx, cons(dr, acc)))
    }
}

/// Flatten a module-scoped `(impl (Trait T ...) def ...)`, including the parameterized
/// `(impl ((a Ord)) (Ord (list a)) def ...)` and bare `(impl (a b) (C a (list b)) ...)` shapes, into a qualified
/// top-level impl block. The parameterized shape is told apart by the trait pass's own rule (`xan-t15-pimpl-p`),
/// so flattening and trait lowering never disagree about a form, and an N-ary header rewrites every type.
pub fn xan_mod_rw_impl(f: Val, cur_mod: Val, ldefs: Val, ltyps: Val, impenv: Val, mods: Val) -> Val {
    let parm = xan_t15_pimpl_p(f);
    let a1 = (if pairp(tail(f)) { head(tail(f)) } else { None });
    let hdr = (if al_truthy(&(parm)) { nth(2, f) } else { a1 });
    let cons_ps = (if al_truthy(&(parm)) { a1 } else { None });
    let ds = (if al_truthy(&(parm)) { tail(tail(tail(f))) } else { (if pairp(tail(f)) { tail(tail(f)) } else { None }) });
    if (!(pairp(hdr) &&
        al_truthy(&(xan_proper_list_p(hdr))) &&
        (xan_proper_list_len(hdr) >= 2) &&
        symbolp(head(hdr)) &&
        (!head(hdr).is_none()) &&
        al_truthy(&(xan_proper_list_p(ds))) &&
        ((!al_truthy(&(parm))) || al_truthy(&(xan_proper_list_p(cons_ps)))))) {
        cons(None, "Module error: malformed impl header, expected (impl (Trait Type ...) def ...)")
    } else {
        let sw = xan_mod_where_split(cons_ps, None);
        let pre_ps = head(sw);
        let wtail = tail(sw);
        let tps = xan_mod_bind_syms(xan_mod_impl_tyvars(pre_ps, None), HashMap::new());
        xan_let_ok((trn(xan_mod_rewrite_sym(head(hdr), cur_mod, HashMap::new(), ltyps, impenv, mods, HashMap::new())))(
            cps0(xan_mod_rw_hdr_params(pre_ps, cur_mod, ltyps, impenv, mods, None)),
            wcs(
                if wtail.is_none() {
                    cons(true, None)
                } else {
                    xan_mod_rw_where_cons(tail(wtail), cur_mod, ltyps, impenv, mods, tps, None)
                }
            ),
            tyr(xan_mod_rw_type_list(tail(hdr), cur_mod, ltyps, impenv, mods, tps, None)),
            dr(xan_mod_rw_impl_defs(ds, cur_mod, ldefs, ltyps, impenv, mods, tps, xan_mod_trait_prefix(trn, head(hdr)), None))
        ), {
            let cps = (if wtail.is_none() { cps0 } else { xan_append_fast(cps0, cons(head(wtail), wcs)) });
            cons(
                true,
                vec![
                    cons(
                        sym("impl"),
                        if al_truthy(&(parm)) {
                            cons(cps, cons(cons(trn, tyr), dr))
                        } else {
                            cons(cons(trn, tyr), dr)
                        }
                    )
                ]
            )
        })
    }
}

/// Type variables a parameterized impl's constraint list binds, which its implemented type may mention.
pub fn xan_mod_impl_tyvars(ps: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        let tv = xan_hdr_param_tv(head(ps));
        xan_mod_impl_tyvars(tail(ps), (if tv.is_none() { acc } else { cons(tv, acc) }))
    }
}

/// Qualify a type/struct/data header name into the current module, keeping its type parameters.
// local
fn xan_mod_qual_type_hdr(tn: Val, tps: Val, cur_mod: Val) -> Val {
    let ntn = if cur_mod.is_none() {
        tn
    } else {
        xan_mod_qual_sym(cur_mod, string_downcase(tn.to_string()))
    };
    if tps.is_none() {
        ntn
    } else {
        cons(ntn, tps)
    }
}

/// Qualify the constraints of a Wave-T15 `:where` tail in module scope, exactly as the compiler's module pass
/// does: each trait name resolves through the module's own declarations and imports, and every type argument
/// and both sides of an `(= (m/Elem c) T)` equality are rewritten as types with the header's parameters `tps` kept.
pub fn xan_mod_rw_where_cons(cs: Val, cur_mod: Val, ltyps: Val, impenv: Val, mods: Val, tps: Val, acc: Val) -> Val {
    if cs.is_none() {
        cons(true, reverse(acc))
    } else if (!pairp(cs)) {
        cons(None, "Module error: malformed :where constraint list")
    } else {
        let c = head(cs);
        if (pairp(c) && al_truthy(&(xan_proper_list_p(c))) && al_eq(head(c), sym("="))) {
            xan_let_ok((r(xan_mod_rw_type_list(tail(c), cur_mod, ltyps, impenv, mods, tps, None)))(), xan_mod_rw_where_cons(tail(cs), cur_mod, ltyps, impenv, mods, tps, cons(cons(head(c), r), acc)))
        } else if (pairp(c) && al_truthy(&(xan_proper_list_p(c))) && symbolp(head(c)) && (!head(c).is_none())) {
            xan_let_ok((tn(xan_mod_rewrite_sym(head(c), cur_mod, HashMap::new(), ltyps, impenv, mods, HashMap::new())))(r(xan_mod_rw_type_list(tail(c), cur_mod, ltyps, impenv, mods, tps, None))), xan_mod_rw_where_cons(tail(cs), cur_mod, ltyps, impenv, mods, tps, cons(cons(tn, r), acc)))
        } else {
            xan_mod_rw_where_cons(tail(cs), cur_mod, ltyps, impenv, mods, tps, cons(c, acc))
        }
    }
}

/// Flatten one def/defun/def-/defun-local form into qualified top-level form: its name, its generic header (the
/// Wave-T9C constraint entries and a Wave-T15 `:where` tail alike), its parameters, return spec and body.
pub fn xan_mod_rw_def_form(f: Val, cur_mod: Val, ldefs: Val, ltyps: Val, impenv: Val, mods: Val) -> Val {
    let hd = head(f);
    let hw = (if pairp(tail(f)) { xan_mod_parse_where_hdr(head(tail(f))) } else { cons(None, None) });
    let hdr = head(hw);
    let wtail = tail(hw);
    if ((xan_proper_list_len(f) < 4) ||
        hdr.is_none() ||
        (!(al_truthy(&(xan_proper_list_p(nth(2, f))))))) {
        cons(None, "Module error: malformed def/defun form")
    } else {
        let nm = head(hdr);
        let raw_ps = tail(hdr);
        let nnm = if cur_mod.is_none() {
            nm
        } else {
            xan_mod_qual_sym(cur_mod, string_downcase(nm.to_string()))
        };
        let ps = nth(2, f);
        xan_let_ok((sp(xan_split_def_params(raw_ps, concat("def ", nm.to_string()))))(rps(xan_mod_rw_hdr_params(raw_ps, cur_mod, ltyps, impenv, mods, None))), {
            let tp_set = xan_mod_bind_syms(head(sp), HashMap::new());
            xan_let_ok((wr(xan_mod_rw_where_cons(tail(wtail), cur_mod, ltyps, impenv, mods, tp_set, None)))(), {
                let nhdr = (if (!wtail.is_none()) { cons(nnm, xan_append_fast(rps, cons(head(wtail), wr))) } else { (if raw_ps.is_none() { nnm } else { cons(nnm, rps) }) });
                xan_let_ok((pr(xan_mod_rw_params(ps, cur_mod, ldefs, ltyps, impenv, mods, tp_set, HashMap::new(), None)))(), xan_mod_rw_def_tail(f, hd, nhdr, head(pr), tail(pr), cur_mod, ldefs, ltyps, impenv, mods, tp_set))
            })
        })
    }
}

/// Rewrite the `-> R [cap] contracts... body...` tail of a def being flattened and assemble the qualified form.
pub fn xan_mod_rw_def_tail(f: Val, hd: Val, nhdr: Val, ps1: Val, bnd: Val, cur_mod: Val, ldefs: Val, ltyps: Val, impenv: Val, mods: Val, tp_set: Val) -> Val {
    let rest0 = tail(tail(tail(f)));
    let has_ret = if pairp(rest0) {
        (if al_truthy(&(xan_arrow_sym_p(head(rest0)))) { pairp(tail(rest0)) } else { None })
    } else {
        None
    };
    xan_let_ok((rr(
        if al_truthy(&(has_ret)) {
            xan_mod_rw_ret_spec(head(tail(rest0)), cur_mod, ldefs, ltyps, impenv, mods, tp_set, bnd)
        } else {
            cons(true, None)
        }
    ))(), {
        let rest1 = (if al_truthy(&(has_ret)) { tail(tail(rest0)) } else { rest0 });
        let has_cap = if pairp(rest1) {
            (if al_truthy(&(xan_cap_form_p(head(rest1)))) { pairp(tail(rest1)) } else { None })
        } else {
            None
        };
        let cap_tok = (if al_truthy(&(has_cap)) { head(rest1) } else { None });
        let rest2 = (if al_truthy(&(has_cap)) { tail(rest1) } else { rest1 });
        xan_let_ok((br(xan_mod_rw_clauses_and_body(rest2, cur_mod, ldefs, ltyps, impenv, mods, tp_set, bnd, None)))(), {
            let tail1 = (if al_truthy(&(has_cap)) { cons(cap_tok, br) } else { br });
            let tail2 = (if al_truthy(&(has_ret)) { cons(sym("->"), cons(rr, tail1)) } else { tail1 });
            cons(true, vec![cons(hd, cons(nhdr, cons(ps1, tail2)))])
        })
    })
}

/// Flatten one top-level or module-body declaration (def, struct, data, law) into qualified top-level form.
pub fn xan_mod_rw_form(f: Val, cur_mod: Val, ldefs: Val, ltyps: Val, impenv: Val, mods: Val) -> Val {
    if ((!pairp(f)) || (!al_truthy(&(xan_proper_list_p(f)))) || (!symbolp(head(f)))) {
        cons(true, vec![f])
    } else {
        let hd = head(f);
        if (al_eq(hd, sym("import")) || al_eq(hd, sym("export"))) {
            cons(true, None)
        } else if al_eq(hd, sym("trait")) {
            xan_mod_rw_trait(f, cur_mod, ldefs, ltyps, impenv, mods)
        } else if al_eq(hd, sym("impl")) {
            xan_mod_rw_impl(f, cur_mod, ldefs, ltyps, impenv, mods)
        } else if al_truthy(&(xan_def_head_p(hd))) {
            xan_mod_rw_def_form(f, cur_mod, ldefs, ltyps, impenv, mods)
        } else if al_eq(hd, sym("type")) {
            let hdr = (if (xan_proper_list_len(f) == 3) { xan_parse_type_header(head(tail(f))) } else { None });
            if hdr.is_none() {
                cons(None, "Module error: malformed type alias")
            } else {
                let tn = head(hdr);
                let tps = tail(hdr);
                let nhdr = xan_mod_qual_type_hdr(tn, tps, cur_mod);
                let tp_set = xan_mod_bind_syms(tps, HashMap::new());
                xan_let_ok((_tchk(xan_validate_tparams(tps, concat("type ", tn.to_string()))))(tr(xan_mod_rw_type(nth(2, f), cur_mod, ltyps, impenv, mods, tp_set))), cons(true, vec![vec![sym("type"), nhdr, tr]]))
            }
        } else if (al_eq(hd, sym("struct")) || al_eq(hd, sym("defstruct"))) {
            let hdr = (if pairp(tail(f)) { xan_parse_type_header(head(tail(f))) } else { None });
            if hdr.is_none() {
                cons(None, "Module error: malformed struct")
            } else {
                let tn = head(hdr);
                let tps = tail(hdr);
                let nhdr = xan_mod_qual_type_hdr(tn, tps, cur_mod);
                let tp_set = xan_mod_bind_syms(tps, HashMap::new());
                xan_let_ok((_tchk(xan_validate_tparams(tps, concat("struct ", tn.to_string()))))(fr(xan_mod_rw_struct_fields(tail(tail(f)), cur_mod, ltyps, impenv, mods, tp_set, None))), cons(true, vec![cons(hd, cons(nhdr, fr))]))
            }
        } else if al_eq(hd, sym("data")) {
            let hdr = (if pairp(tail(f)) { xan_parse_type_header(head(tail(f))) } else { None });
            if hdr.is_none() {
                cons(None, "Module error: malformed data")
            } else {
                let tn = head(hdr);
                let tps = tail(hdr);
                let nhdr = xan_mod_qual_type_hdr(tn, tps, cur_mod);
                let tp_set = xan_mod_bind_syms(tps, HashMap::new());
                xan_let_ok((_tchk(xan_validate_tparams(tps, concat("data ", tn.to_string()))))(vr(xan_mod_rw_data_vars(tail(tail(f)), cur_mod, ltyps, impenv, mods, tp_set, None))), cons(true, vec![cons(sym("data"), cons(nhdr, vr))]))
            }
        } else if (al_eq(hd, sym("law")) || al_eq(hd, sym("bidi-law")) || al_eq(hd, sym("verify-theorem"))) {
            if (!al_truthy(&(xan_law_form_valid_p(f)))) {
                cons(None, "Module error: malformed law form")
            } else {
                let lnm = head(tail(f));
                let nlnm = if cur_mod.is_none() {
                    lnm
                } else {
                    xan_mod_qual_sym(cur_mod, string_downcase(lnm.to_string()))
                };
                let lvars = nth(2, f);
                xan_let_ok((_vchk(xan_check_unique_syms(lvars, HashMap::new(), concat("law ", nlnm.to_string()))))(), {
                    let lbnd = xan_mod_bind_syms(lvars, HashMap::new());
                    xan_let_ok((lr(xan_mod_rw_expr(nth(3, f), cur_mod, ldefs, ltyps, impenv, mods, HashMap::new(), lbnd)))(rr(xan_mod_rw_expr(nth(4, f), cur_mod, ldefs, ltyps, impenv, mods, HashMap::new(), lbnd))), cons(true, vec![vec![hd, nlnm, lvars, lr, rr]]))
                })
            }
        } else {
            xan_let_ok((er(xan_mod_rw_expr(f, cur_mod, ldefs, ltyps, impenv, mods, HashMap::new(), HashMap::new())))(), cons(true, vec![er]))
        }
    }
}

/// Flatten a list of module or top-level forms into a single flat form stream.
pub fn xan_mod_rw_form_list(fs: Val, cur_mod: Val, ldefs: Val, ltyps: Val, impenv: Val, mods: Val, acc: Val) -> Val {
    if fs.is_none() {
        cons(true, reverse(acc))
    } else {
        xan_let_ok((r(xan_mod_rw_form(head(fs), cur_mod, ldefs, ltyps, impenv, mods)))(), xan_mod_rw_form_list(tail(fs), cur_mod, ldefs, ltyps, impenv, mods, xan_rev_append(r, acc)))
    }
}

/// Collect and scan all module declarations, top-level imports, and top-level forms before flattening.
pub fn xan_mod_collect_all(forms: Val, mods: Val, mod_order: Val, top_imps: Val, top_forms: Val) -> Val {
    if forms.is_none() {
        cons(true, vec![mods, reverse(mod_order), reverse(top_imps), reverse(top_forms)])
    } else {
        let f = head(forms);
        if (pairp(f) && al_truthy(&(xan_proper_list_p(f))) && al_eq(head(f), sym("module"))) {
            if ((xan_proper_list_len(f) < 2) || (!symbolp(head(tail(f))))) {
                cons(None, "Module error: malformed module declaration")
            } else {
                let mname = string_downcase(head(tail(f)).to_string());
                if (!al_truthy(&(xan_mod_valid_name_p(mname)))) {
                    cons(None, concat("Module error: invalid module name '", mname, "'"))
                } else if mods.contains_key(mname) {
                    cons(None, concat("Module error: duplicate module '", mname, "'"))
                } else {
                    xan_let_ok((mv(xan_mod_scan_body(tail(tail(f)), mname, None, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), None)))(vr(xan_mod_verify_exports(al_at(mv, 0), al_at(mv, 1), al_at(mv, 2), mname))), {
                        let exps1 = xan_mod_expand_trait_exports(tail(tail(f)), al_at(mv, 0), xan_mod_list_to_str_set(al_at(mv, 0), HashMap::new()), None);
                        let expset = xan_mod_list_to_str_set(exps1, HashMap::new());
                        let rec = vec![exps1, al_at(mv, 1), al_at(mv, 2), al_at(mv, 3), al_at(mv, 4), expset, tail(tail(f))];
                        xan_mod_collect_all(tail(forms), map_put(mods, mname, rec), cons(mname, mod_order), top_imps, top_forms)
                    })
                }
            }
        } else if (pairp(f) && al_truthy(&(xan_proper_list_p(f))) && al_eq(head(f), sym("import"))) {
            if (tail(f).is_none() ||
                (!symbolp(head(tail(f)))) ||
                (!al_truthy(&(xan_mod_valid_name_p(string_downcase(head(tail(f)).to_string())))))) {
                cons(None, "Module error: invalid top-level import")
            } else {
                xan_mod_collect_all(tail(forms), mods, mod_order, cons(f, top_imps), top_forms)
            }
        } else {
            xan_mod_collect_all(tail(forms), mods, mod_order, top_imps, cons(f, top_forms))
        }
    }
}

/// Member names one trait declaration introduces, in declaration order: its methods and, as in the compiler's
/// module pass, its associated types, so exporting a trait exports `m/Elem` with it.
pub fn xan_mod_trait_method_names(items: Val, acc: Val) -> Val {
    if items.is_none() {
        reverse(acc)
    } else if (symbolp(head(items)) &&
        (string_downcase(head(items).to_string()) == ":super") &&
        pairp(tail(items))) {
        xan_mod_trait_method_names(tail(tail(items)), acc)
    } else if (!(pairp(head(items)) &&
        al_truthy(&(xan_proper_list_p(head(items)))) &&
        symbolp(head(head(items))))) {
        reverse(acc)
    } else {
        let it = head(items);
        let msym = if (al_truthy(&(xan_def_head_p(head(it)))) || al_truthy(&(xan_mod_assoc_entry_p(it)))) {
            (if pairp(tail(it)) { head(tail(it)) } else { None })
        } else {
            head(it)
        };
        xan_mod_trait_method_names(tail(items), (if symbolp(msym) { cons(string_downcase(msym.to_string()), acc) } else { acc }))
    }
}

/// Append the method names of every exported trait to a module's export list: exporting a trait exports the
/// methods it declares, so an importer can call them, exactly as the compiler's own trait pass does.
pub fn xan_mod_expand_trait_exports(body: Val, exps: Val, seen: Val, acc: Val) -> Val {
    if body.is_none() {
        xan_append_fast(exps, reverse(acc))
    } else {
        let f = head(body);
        if (!(pairp(f) &&
            al_truthy(&(xan_proper_list_p(f))) &&
            symbolp(head(f)) &&
            al_eq(head(f), sym("trait")) &&
            pairp(tail(f)) &&
            pairp(head(tail(f))) &&
            symbolp(head(head(tail(f)))) &&
            seen.contains_key(string_downcase(head(head(tail(f))).to_string())))) {
            xan_mod_expand_trait_exports(tail(body), exps, seen, acc)
        } else {
            xan_mod_expand_trait_exports(tail(body), exps, seen, xan_mod_add_new_exports(xan_mod_trait_method_names(tail(tail(f)), None), exps, acc))
        }
    }
}

/// Add the method names a trait contributes, skipping any the module already exports by name.
pub fn xan_mod_add_new_exports(ms: Val, exps: Val, acc: Val) -> Val {
    if ms.is_none() {
        acc
    } else {
        xan_mod_add_new_exports(tail(ms), exps, if (al_truthy(&(xan_type_member_p(head(ms), exps))) ||
                al_truthy(&(xan_type_member_p(head(ms), acc)))) {
            acc
        } else {
            cons(head(ms), acc)
        })
    }
}

/// Run DFS cycle detection across all declared modules to reject circular imports.
pub fn xan_mod_check_cycles(morder: Val, mods: Val, visited: Val) -> Val {
    if morder.is_none() {
        cons(true, None)
    } else {
        xan_let_ok((r(xan_mod_cycle_dfs(head(morder), mods, HashMap::new(), visited)))(), xan_mod_check_cycles(tail(morder), mods, r))
    }
}

/// Flatten every module's body in declaration order using its resolved import environment.
pub fn xan_mod_flatten_mods(morder: Val, mods: Val, acc: Val) -> Val {
    if morder.is_none() {
        cons(true, reverse(acc))
    } else {
        let mn = head(morder);
        let minfo = mods.get(mn);
        xan_let_ok((ier(xan_mod_build_impenv(al_at(minfo, 4), mn, mods, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new())))(fr(xan_mod_rw_form_list(al_at(minfo, 6), mn, al_at(minfo, 1), al_at(minfo, 2), ier, mods, None))), xan_mod_flatten_mods(tail(morder), mods, xan_rev_append(fr, acc)))
    }
}

/// Add the associated type names a top-level trait body declares to the top-level type scope.
pub fn xan_mod_top_assoc_typs(items: Val, acc: Val) -> Val {
    if (!pairp(items)) {
        acc
    } else if (al_truthy(&(xan_mod_assoc_entry_p(head(items)))) &&
        pairp(tail(head(items))) &&
        symbolp(head(tail(head(items)))) &&
        (!head(tail(head(items))).is_none())) {
        xan_mod_top_assoc_typs(tail(items), map_put(acc, string_downcase(head(tail(head(items))).to_string()), true))
    } else {
        xan_mod_top_assoc_typs(tail(items), acc)
    }
}

/// Collect top-level struct, data, type alias and associated type names so top-level signatures recognize local
/// type heads, and an unqualified import never captures a name the program itself declares.
pub fn xan_mod_collect_top_typs(forms: Val, acc: Val) -> Val {
    if forms.is_none() {
        acc
    } else {
        let f = head(forms);
        if (pairp(f) && al_truthy(&(xan_proper_list_p(f))) && al_eq(head(f), sym("trait"))) {
            xan_mod_collect_top_typs(tail(forms), xan_mod_top_assoc_typs(tail(tail(f)), acc))
        } else if (pairp(f) &&
            al_truthy(&(xan_proper_list_p(f))) &&
            pairp(tail(f)) &&
            symbolp(head(f)) &&
            (al_eq(head(f), sym("struct")) ||
                al_eq(head(f), sym("defstruct")) ||
                al_eq(head(f), sym("data")) ||
                al_eq(head(f), sym("type")))) {
            let hdr = xan_parse_type_header(head(tail(f)));
            if hdr.is_none() {
                xan_mod_collect_top_typs(tail(forms), acc)
            } else {
                xan_mod_collect_top_typs(tail(forms), map_put(acc, string_downcase(head(hdr).to_string()), true))
            }
        } else {
            xan_mod_collect_top_typs(tail(forms), acc)
        }
    }
}

/// Collect top-level def/defun/def-/defun-local names so top-level value definitions are not hijacked by unqualified imports.
pub fn xan_mod_collect_top_defs(forms: Val, acc: Val) -> Val {
    if forms.is_none() {
        acc
    } else {
        let f = head(forms);
        if (pairp(f) &&
            al_truthy(&(xan_proper_list_p(f))) &&
            pairp(tail(f)) &&
            symbolp(head(f)) &&
            al_truthy(&(xan_def_head_p(head(f))))) {
            let hdr = head(xan_mod_parse_where_hdr(head(tail(f))));
            if hdr.is_none() {
                xan_mod_collect_top_defs(tail(forms), acc)
            } else {
                xan_mod_collect_top_defs(tail(forms), map_put(acc, string_downcase(head(hdr).to_string()), true))
            }
        } else {
            xan_mod_collect_top_defs(tail(forms), acc)
        }
    }
}

/// True when a lowercased symbol spells `<mod>__<name>` for one of the program's declared modules, which is
/// exactly the name module flattening gives that module's members. Source may not spell one: it would reach a
/// module's private definitions, traits and trait methods from outside, straight past its export list.
pub fn xan_mod_forged_name_p(s: Val, mnames: Val) -> Val {
    if mnames.is_none() {
        None
    } else if ((s.len() > al_wrap((head(mnames).len() + 2))) &&
        al_truthy(&(string_eq_at(s, 0, concat(head(mnames), "__"))))) {
        true
    } else {
        xan_mod_forged_name_p(s, tail(mnames))
    }
}

/// Scan every symbol of a program for a forged flattened module member name.
pub fn xan_mod_scan_forged(stk: Val, mnames: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let e = head(stk);
        if pairp(e) {
            xan_mod_scan_forged(cons(head(e), cons(tail(e), tail(stk))), mnames)
        } else if vecp(e) {
            xan_mod_scan_forged(xan_t9c_push_vec(e, al_wrap((e.len() - 1)), tail(stk)), mnames)
        } else if (symbolp(e) &&
            (!e.is_none()) &&
            al_truthy(&(xan_mod_forged_name_p(string_downcase(e.to_string()), mnames)))) {
            e.to_string()
        } else {
            xan_mod_scan_forged(tail(stk), mnames)
        }
    }
}

/// Validate exports, imports, and acyclic module dependencies and flatten all modules into top-level forms.
pub fn xan_flatten_modules(forms: Val) -> Val {
    if (!al_truthy(&(xan_mod_has_forms_p(forms)))) {
        cons(true, forms)
    } else {
        xan_let_ok((cv(xan_mod_collect_all(forms, HashMap::new(), None, None, None)))(), {
            let mods = al_at(cv, 0);
            let morder = al_at(cv, 1);
            let top_imps = al_at(cv, 2);
            let top_forms = al_at(cv, 3);
            let top_defs = xan_mod_collect_top_defs(top_forms, HashMap::new());
            let top_typs = xan_mod_collect_top_typs(top_forms, HashMap::new());
            xan_let_ok((cycr(xan_mod_check_cycles(morder, mods, HashMap::new())))(
                _fg(
                    {
                        let bad = xan_mod_scan_forged(vec![forms], morder);
                        if bad.is_none() {
                            cons(true, None)
                        } else {
                            cons(None, concat("Module error: reserved flattened module name is not allowed in source: ", bad))
                        }
                    }
                )
            ), xan_let_ok((mr(xan_mod_flatten_mods(morder, mods, None)))(
                tier(xan_mod_build_impenv(top_imps, None, mods, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new())),
                tfr(xan_mod_rw_form_list(top_forms, None, top_defs, top_typs, tier, mods, None))
            ), cons(true, xan_append_fast(mr, tfr))))
        })
    }
}

/// Built-in ->> (thread-last) macro expansion (hygienic, runs after module flattening)
/// Reject special forms, keywords, and booleans as step heads inside ->> pipelines.
pub fn xan_thread_bad_head_p(hn: Val) -> Val {
    (
        (hn == "quote") ||
        (
            (hn == "__xa_vec_lit") ||
            (
                (hn == "__xan_float") ||
                (
                    (hn == "if") ||
                    (
                        (hn == "cond") ||
                        (
                            (hn == "case") ||
                            (
                                (hn == "match") ||
                                (
                                    (hn == "recv-match") ||
                                    (
                                        (hn == "if-some") ||
                                        (
                                            (hn == "when-some") ||
                                            (
                                                (hn == "if-match") ||
                                                (
                                                    (hn == "when-match") ||
                                                    (
                                                        (hn == "pack-dyn") ||
                                                        (
                                                            (hn == "let") ||
                                                            (
                                                                (hn == "let*") ||
                                                                (
                                                                    (hn == "par-let") ||
                                                                    (
                                                                        (hn == "mv-let") ||
                                                                        (
                                                                            (hn == "bind") ||
                                                                            (
                                                                                (hn == "lambda") ||
                                                                                (
                                                                                    (hn == "progn") ||
                                                                                    (
                                                                                        (hn == "and") ||
                                                                                        (
                                                                                            (hn == "or") ||
                                                                                            (
                                                                                                (hn == "def") ||
                                                                                                (
                                                                                                    (hn == "defun") ||
                                                                                                    (
                                                                                                        (hn == "def-") ||
                                                                                                        (
                                                                                                            (hn == "defun-local") ||
                                                                                                            (
                                                                                                                (hn == "struct") ||
                                                                                                                (
                                                                                                                    (hn == "defstruct") ||
                                                                                                                    (
                                                                                                                        (hn == "newtype") ||
                                                                                                                        (
                                                                                                                            (hn == "data") ||
                                                                                                                            (
                                                                                                                                (hn == "module") ||
                                                                                                                                (
                                                                                                                                    (hn == "import") ||
                                                                                                                                    (
                                                                                                                                        (hn == "export") ||
                                                                                                                                        (
                                                                                                                                            (hn == "setq") ||
                                                                                                                                            (
                                                                                                                                                (hn == "defvar") ||
                                                                                                                                                (
                                                                                                                                                    (hn == "while") ||
                                                                                                                                                    (
                                                                                                                                                        (hn == "with-arena") ||
                                                                                                                                                        (
                                                                                                                                                            (hn == "catch-return") ||
                                                                                                                                                            (
                                                                                                                                                                (hn == "return-val") ||
                                                                                                                                                                (
                                                                                                                                                                    (hn == "values") ||
                                                                                                                                                                    (
                                                                                                                                                                        (hn == "future") ||
                                                                                                                                                                        (
                                                                                                                                                                            (hn == "map") ||
                                                                                                                                                                            (
                                                                                                                                                                                (hn == "->>") ||
                                                                                                                                                                                (
                                                                                                                                                                                    (hn == "quasiquote") ||
                                                                                                                                                                                    (
                                                                                                                                                                                        (hn == "unquote") ||
                                                                                                                                                                                        (
                                                                                                                                                                                            (hn == "unquote-splicing") ||
                                                                                                                                                                                            (
                                                                                                                                                                                                (hn == "defmacro") ||
                                                                                                                                                                                                (
                                                                                                                                                                                                    (hn == "requires") ||
                                                                                                                                                                                                    (
                                                                                                                                                                                                        (hn == "ensures") ||
                                                                                                                                                                                                        (
                                                                                                                                                                                                            (hn == "decreases") ||
                                                                                                                                                                                                            (
                                                                                                                                                                                                                (hn == "law") ||
                                                                                                                                                                                                                ((hn == "bidi-law") || ((hn == "verify-theorem") || ((hn == "nil") || (hn == "t"))))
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
                            )
                        )
                    )
                )
            )
        )
    )
}

/// Fast-path scan checking whether any form in the AST mentions the ->> thread-last macro.
pub fn xan_has_thread_loop(stk: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let e = head(stk);
        let rem = tail(stk);
        if al_eq(e, sym("->>")) {
            true
        } else if pairp(e) {
            xan_has_thread_loop(cons(head(e), cons(tail(e), rem)))
        } else if vecp(e) {
            xan_has_thread_loop(cons(xan_vec_to_list(e), rem))
        } else {
            xan_has_thread_loop(rem)
        }
    }
}

/// Collect all existing lowercase symbol names in the program so ->> generates collision-free __th_N binders.
pub fn xan_thread_used_loop(stk: Val, used: Val) -> Val {
    if stk.is_none() {
        used
    } else {
        let e = head(stk);
        let rem = tail(stk);
        if symbolp(e) {
            xan_thread_used_loop(rem, map_put(used, string_downcase(e.to_string()), true))
        } else if pairp(e) {
            xan_thread_used_loop(cons(head(e), cons(tail(e), rem)), used)
        } else if vecp(e) {
            xan_thread_used_loop(cons(xan_vec_to_list(e), rem), used)
        } else {
            xan_thread_used_loop(rem, used)
        }
    }
}

/// Allocate the next fresh hygienic __th_N temporary symbol not present in the source AST.
pub fn xan_thread_fresh(n: Val, used: Val) -> Val {
    let nm = concat("__th_", n.to_string());
    if used.contains_key(nm) {
        xan_thread_fresh(al_wrap((n + 1)), used)
    } else {
        (string_to_symbol(nm), al_wrap((n + 1)), map_put(used, nm, true))
    }
}

/// Thread a temporary variable into the final argument position of one ->> pipeline step.
pub fn xan_thread_apply_step(st: Val, tsym: Val) -> Val {
    if symbolp(st) {
        if (st.is_none() ||
            al_eq(st, true) ||
            al_truthy(&(xan_thread_bad_head_p(string_downcase(st.to_string()))))) {
            xan_err_cat("Invalid ->> step: ", format_sexp(st))
        } else {
            cons(true, vec![st, tsym])
        }
    } else if (pairp(st) && al_truthy(&(xan_proper_list_p(st)))) {
        let shd = head(st);
        if (al_truthy(&(xan_name_sym_p(shd))) &&
            (!al_truthy(&(xan_thread_bad_head_p(string_downcase(shd.to_string())))))) {
            cons(true, xan_append_fast(st, vec![tsym]))
        } else {
            xan_err_cat("Invalid ->> step: ", format_sexp(st))
        }
    } else {
        xan_err_cat("Invalid ->> step: ", format_sexp(st))
    }
}

/// Lower a multi-step ->> pipeline into a sequential let* binding chain.
pub fn xan_thread_build_letstar(steps: Val, prev_sym: Val, n: Val, used: Val, acc: Val) -> Val {
    let ar = xan_thread_apply_step(head(steps), prev_sym);
    if head(ar).is_none() {
        (None, tail(ar), n, used)
    } else if tail(steps).is_none() {
        (true, vec![sym("let*"), reverse(acc), tail(ar)], n, used)
    } else {
        let (nsym, n1, u1) = xan_thread_fresh(n, used);
        xan_thread_build_letstar(tail(steps), nsym, n1, u1, cons(vec![nsym, tail(ar)], acc))
    }
}

/// Extend the lexical binder map across a list of match sub-patterns during ->> expansion.
pub fn xan_thread_pat_bind_list(ps: Val, bnd: Val) -> Val {
    if ps.is_none() {
        bnd
    } else {
        xan_thread_pat_bind_list(tail(ps), xan_thread_pat_bind(head(ps), bnd))
    }
}

/// Record variables bound by a match pattern so shadowed ->> calls are rejected as hygiene errors.
pub fn xan_thread_pat_bind(pat: Val, bnd: Val) -> Val {
    if symbolp(pat) {
        if (pat.is_none() || al_eq(pat, true) || al_eq(pat, sym("_"))) {
            bnd
        } else {
            map_put(bnd, pat, true)
        }
    } else if (pairp(pat) && al_truthy(&(xan_proper_list_p(pat)))) {
        let hd = head(pat);
        if (al_eq(hd, sym("quote")) || al_eq(hd, sym("__xa_vec_lit")) || al_eq(hd, sym("__xan_float"))) {
            bnd
        } else {
            xan_thread_pat_bind_list(tail(pat), bnd)
        }
    } else {
        bnd
    }
}

/// Hygienically expand ->> pipelines across a list of expressions.
pub fn xan_thread_expand_list(xs: Val, n: Val, used: Val, bnd: Val, acc: Val) -> Val {
    if xs.is_none() {
        (true, reverse(acc), n, used)
    } else {
        let (ok, v, n1, u1) = xan_thread_expand_expr(head(xs), n, used, bnd);
        if ok.is_none() {
            (None, v, n1, u1)
        } else {
            xan_thread_expand_list(tail(xs), n1, u1, bnd, cons(v, acc))
        }
    }
}

/// Expand ->> in let/let*/par-let binding RHSes while tracking shadowed local binders.
pub fn xan_thread_expand_bnds(bnds: Val, n: Val, used: Val, eval_bnd: Val, body_bnd: Val, seq_p: Val, acc: Val) -> Val {
    if bnds.is_none() {
        (true, reverse(acc), n, used, body_bnd)
    } else {
        let b = head(bnds);
        let lp = if (pairp(b) && al_truthy(&(xan_proper_list_p(b))) && (xan_proper_list_len(b) == 2)) {
            xan_let_lhs_parts(head(b))
        } else {
            None
        };
        if (!lp.is_none()) {
            let (ok, rv, n1, u1) = xan_thread_expand_expr(head(tail(b)), n, used, eval_bnd);
            if ok.is_none() {
                (None, rv, n1, u1, body_bnd)
            } else {
                let nbnd = map_put(body_bnd, head(lp), true);
                let neval = (if al_truthy(&(seq_p)) { nbnd } else { eval_bnd });
                xan_thread_expand_bnds(tail(bnds), n1, u1, neval, nbnd, seq_p, cons(vec![head(b), rv], acc))
            }
        } else {
            xan_thread_expand_bnds(tail(bnds), n, used, eval_bnd, body_bnd, seq_p, cons(b, acc))
        }
    }
}

/// Expand ->> pipelines inside cond clause tests and bodies.
pub fn xan_thread_expand_cond(cls: Val, n: Val, used: Val, bnd: Val, acc: Val) -> Val {
    if cls.is_none() {
        (true, reverse(acc), n, used)
    } else {
        let cl = head(cls);
        if (pairp(cl) && al_truthy(&(xan_proper_list_p(cl)))) {
            let (ok, cl2, n1, u1) = xan_thread_expand_list(cl, n, used, bnd, None);
            if ok.is_none() {
                (None, cl2, n1, u1)
            } else {
                xan_thread_expand_cond(tail(cls), n1, u1, bnd, cons(cl2, acc))
            }
        } else {
            xan_thread_expand_cond(tail(cls), n, used, bnd, cons(cl, acc))
        }
    }
}

/// Expand ->> pipelines inside case branch bodies while keeping literal keys intact.
pub fn xan_thread_expand_case(cls: Val, n: Val, used: Val, bnd: Val, acc: Val) -> Val {
    if cls.is_none() {
        (true, reverse(acc), n, used)
    } else {
        let cl = head(cls);
        if (pairp(cl) && al_truthy(&(xan_proper_list_p(cl)))) {
            let (ok, b2, n1, u1) = xan_thread_expand_list(tail(cl), n, used, bnd, None);
            if ok.is_none() {
                (None, b2, n1, u1)
            } else {
                xan_thread_expand_case(tail(cls), n1, u1, bnd, cons(cons(head(cl), b2), acc))
            }
        } else {
            xan_thread_expand_case(tail(cls), n, used, bnd, cons(cl, acc))
        }
    }
}

/// Expand ->> pipelines inside match :when guards and bodies with pattern variables shadowed.
pub fn xan_thread_expand_match(cls: Val, n: Val, used: Val, bnd: Val, acc: Val) -> Val {
    if cls.is_none() {
        (true, reverse(acc), n, used)
    } else {
        let cl = head(cls);
        if (pairp(cl) && al_truthy(&(xan_proper_list_p(cl))) && pairp(tail(cl))) {
            let pat = head(cl);
            let rest = tail(cl);
            let abnd = xan_thread_pat_bind(pat, bnd);
            if (al_truthy(&(xan_when_kw_p(head(rest)))) && pairp(tail(rest)) && pairp(tail(tail(rest)))) {
                let (ok, g2, n1, u1) = xan_thread_expand_expr(head(tail(rest)), n, used, abnd);
                if ok.is_none() {
                    (None, g2, n1, u1)
                } else {
                    let (ok2, b2, n2, u2) = xan_thread_expand_list(tail(tail(rest)), n1, u1, abnd, None);
                    if ok2.is_none() {
                        (None, b2, n2, u2)
                    } else {
                        xan_thread_expand_match(tail(cls), n2, u2, bnd, cons(cons(pat, cons(head(rest), cons(g2, b2))), acc))
                    }
                }
            } else {
                let (ok, b2, n1, u1) = xan_thread_expand_list(rest, n, used, abnd, None);
                if ok.is_none() {
                    (None, b2, n1, u1)
                } else {
                    xan_thread_expand_match(tail(cls), n1, u1, bnd, cons(cons(pat, b2), acc))
                }
            }
        } else {
            xan_thread_expand_match(tail(cls), n, used, bnd, cons(cl, acc))
        }
    }
}

/// Hygienically expand ->> pipelines within an expression, enforcing syntax and shadowing rules.
pub fn xan_thread_expand_expr(expr: Val, n: Val, used: Val, bnd: Val) -> Val {
    if (!pairp(expr)) {
        (true, expr, n, used)
    } else if (!al_truthy(&(xan_proper_list_p(expr)))) {
        if (symbolp(head(expr)) && al_eq(head(expr), sym("->>"))) {
            (None, "Malformed ->>: improper argument list", n, used)
        } else {
            (true, expr, n, used)
        }
    } else {
        let hd = head(expr);
        let args = tail(expr);
        if (!symbolp(hd)) {
            xan_thread_expand_list(expr, n, used, bnd, None)
        } else if (al_eq(hd, sym("quote")) || al_eq(hd, sym("__xa_vec_lit")) || al_eq(hd, sym("__xan_float"))) {
            (true, expr, n, used)
        } else if al_eq(hd, sym("->>")) {
            if bnd.contains_key(sym("->>")) {
                (None, "Hygiene violation: cannot call local variable '->>' in call-head position", n, used)
            } else if args.is_none() {
                (None, "Syntax error: ->> requires at least 1 argument", n, used)
            } else if tail(args).is_none() {
                xan_thread_expand_expr(head(args), n, used, bnd)
            } else {
                let (tsym, n1, u1) = xan_thread_fresh(n, used);
                let (ok, built, n2, u2) = xan_thread_build_letstar(tail(args), tsym, n1, u1, vec![vec![tsym, head(args)]]);
                if ok.is_none() {
                    (None, built, n2, u2)
                } else {
                    xan_thread_expand_expr(built, n2, u2, bnd)
                }
            }
        } else if ((al_eq(hd, sym("let")) || al_eq(hd, sym("let*")) || al_eq(hd, sym("par-let"))) &&
            pairp(args) &&
            al_truthy(&(xan_proper_list_p(head(args))))) {
            let (ok, b2, n1, u1, nbnd) = xan_thread_expand_bnds(head(args), n, used, bnd, bnd, al_eq(hd, sym("let*")), None);
            if ok.is_none() {
                (None, b2, n1, u1)
            } else {
                let (ok2, bd2, n2, u2) = xan_thread_expand_list(tail(args), n1, u1, nbnd, None);
                if ok2.is_none() {
                    (None, bd2, n2, u2)
                } else {
                    (true, cons(hd, cons(b2, bd2)), n2, u2)
                }
            }
        } else if ((al_eq(hd, sym("mv-let")) || al_eq(hd, sym("bind"))) &&
            (!bnd.contains_key(hd)) &&
            pairp(args) &&
            pairp(tail(args))) {
            let (ok, p2, n1, u1) = xan_thread_expand_expr(head(tail(args)), n, used, bnd);
            if ok.is_none() {
                (None, p2, n1, u1)
            } else {
                let nbnd = if al_truthy(&(xan_proper_list_p(head(args)))) {
                    xan_mod_bind_syms(xan_extract_binder_names(head(args), None), bnd)
                } else {
                    bnd
                };
                let (ok2, bd2, n2, u2) = xan_thread_expand_list(tail(tail(args)), n1, u1, nbnd, None);
                if ok2.is_none() {
                    (None, bd2, n2, u2)
                } else {
                    (true, cons(hd, cons(head(args), cons(p2, bd2))), n2, u2)
                }
            }
        } else if (al_eq(hd, sym("lambda")) && (!bnd.contains_key(hd)) && pairp(args)) {
            let nbnd = if al_truthy(&(xan_proper_list_p(head(args)))) {
                xan_mod_bind_syms(xan_extract_binder_names(head(args), None), bnd)
            } else {
                bnd
            };
            let lrest = tail(args);
            if (pairp(lrest) &&
                al_truthy(&(xan_arrow_sym_p(head(lrest)))) &&
                pairp(tail(lrest)) &&
                pairp(tail(tail(lrest)))) {
                let (ok, bd2, n1, u1) = xan_thread_expand_list(tail(tail(lrest)), n, used, nbnd, None);
                if ok.is_none() {
                    (None, bd2, n1, u1)
                } else {
                    (true, cons(hd, cons(head(args), cons(head(lrest), cons(head(tail(lrest)), bd2)))), n1, u1)
                }
            } else {
                let (ok, bd2, n1, u1) = xan_thread_expand_list(lrest, n, used, nbnd, None);
                if ok.is_none() {
                    (None, bd2, n1, u1)
                } else {
                    (true, cons(hd, cons(head(args), bd2)), n1, u1)
                }
            }
        } else if al_eq(hd, sym("cond")) {
            let (ok, c2, n1, u1) = xan_thread_expand_cond(args, n, used, bnd, None);
            if ok.is_none() {
                (None, c2, n1, u1)
            } else {
                (true, cons(hd, c2), n1, u1)
            }
        } else if (al_eq(hd, sym("case")) && pairp(args)) {
            let (ok, k2, n1, u1) = xan_thread_expand_expr(head(args), n, used, bnd);
            if ok.is_none() {
                (None, k2, n1, u1)
            } else {
                let (ok2, c2, n2, u2) = xan_thread_expand_case(tail(args), n1, u1, bnd, None);
                if ok2.is_none() {
                    (None, c2, n2, u2)
                } else {
                    (true, cons(hd, cons(k2, c2)), n2, u2)
                }
            }
        } else if (al_eq(hd, sym("match")) && pairp(args)) {
            let (ok, s2, n1, u1) = xan_thread_expand_expr(head(args), n, used, bnd);
            if ok.is_none() {
                (None, s2, n1, u1)
            } else {
                let (ok2, c2, n2, u2) = xan_thread_expand_match(tail(args), n1, u1, bnd, None);
                if ok2.is_none() {
                    (None, c2, n2, u2)
                } else {
                    (true, cons(hd, cons(s2, c2)), n2, u2)
                }
            }
        } else {
            let (ok, a2, n1, u1) = xan_thread_expand_list(args, n, used, bnd, None);
            if ok.is_none() {
                (None, a2, n1, u1)
            } else {
                (true, cons(hd, a2), n1, u1)
            }
        }
    }
}

/// Expand ->> pipelines inside inline parameter refinement predicates while binding parameter names.
pub fn xan_thread_expand_params(ps: Val, n: Val, used: Val, bnd: Val, acc: Val) -> Val {
    if ps.is_none() {
        (true, reverse(acc), n, used, bnd)
    } else {
        let p = head(ps);
        if al_truthy(&(xan_rest_kw_p(p))) {
            xan_thread_expand_params(tail(ps), n, used, bnd, cons(p, acc))
        } else if symbolp(p) {
            xan_thread_expand_params(tail(ps), n, used, map_put(bnd, p, true), cons(p, acc))
        } else if (pairp(p) &&
            al_truthy(&(xan_proper_list_p(p))) &&
            (xan_proper_list_len(p) == 2) &&
            symbolp(head(p))) {
            xan_thread_expand_params(tail(ps), n, used, map_put(bnd, head(p), true), cons(p, acc))
        } else if (pairp(p) &&
            al_truthy(&(xan_proper_list_p(p))) &&
            (xan_proper_list_len(p) == 3) &&
            symbolp(head(p))) {
            let nbnd = map_put(bnd, head(p), true);
            let (ok, pr2, n1, u1) = xan_thread_expand_expr(nth(2, p), n, used, nbnd);
            if ok.is_none() {
                (None, pr2, n1, u1, nbnd)
            } else {
                xan_thread_expand_params(tail(ps), n1, u1, nbnd, cons(vec![head(p), head(tail(p)), pr2], acc))
            }
        } else {
            xan_thread_expand_params(tail(ps), n, used, bnd, cons(p, acc))
        }
    }
}

/// Expand ->> pipelines in return refinements, contract clauses, and function body expressions.
pub fn xan_thread_expand_rest(rest: Val, n: Val, used: Val, bnd: Val) -> Val {
    if (pairp(rest) &&
        al_truthy(&(xan_arrow_sym_p(head(rest)))) &&
        pairp(tail(rest)) &&
        pairp(tail(tail(rest)))) {
        let rt = head(tail(rest));
        let after = tail(tail(rest));
        let (ok, rt2, n1, u1) = if (pairp(rt) &&
        al_truthy(&(xan_proper_list_p(rt))) &&
        (xan_proper_list_len(rt) == 2) &&
        pairp(head(tail(rt))) &&
        (!(symbolp(head(rt)) &&
            al_truthy(&({
                let s0 = string_downcase(head(rt).to_string());
                (
                    (s0 == "?") ||
                    ((s0 == "or") || ((s0 == "tuple") || ((s0 == "values") || ((s0 == "fn") || (s0 == "struct")))))
                )
            }))))) {
    {
        let (okp, pr2, np, up) = xan_thread_expand_expr(head(tail(rt)), n, used, map_put(bnd, sym("result"), true));
        if okp.is_none() {
            (None, pr2, np, up)
        } else {
            (true, vec![head(rt), pr2], np, up)
        }
    }
} else {
    (true, rt, n, used)
};
        if ok.is_none() {
            (None, rt2, n1, u1)
        } else if (pairp(after) && al_truthy(&(xan_cap_form_p(head(after)))) && pairp(tail(after))) {
            let (ok2, b2, n2, u2) = xan_thread_expand_list(tail(after), n1, u1, bnd, None);
            if ok2.is_none() {
                (None, b2, n2, u2)
            } else {
                (true, cons(head(rest), cons(rt2, cons(head(after), b2))), n2, u2)
            }
        } else {
            let (ok2, b2, n2, u2) = xan_thread_expand_list(after, n1, u1, bnd, None);
            if ok2.is_none() {
                (None, b2, n2, u2)
            } else {
                (true, cons(head(rest), cons(rt2, b2)), n2, u2)
            }
        }
    } else if (pairp(rest) && al_truthy(&(xan_cap_form_p(head(rest)))) && pairp(tail(rest))) {
        let (ok, b2, n1, u1) = xan_thread_expand_list(tail(rest), n, used, bnd, None);
        if ok.is_none() {
            (None, b2, n1, u1)
        } else {
            (true, cons(head(rest), b2), n1, u1)
        }
    } else {
        xan_thread_expand_list(rest, n, used, bnd, None)
    }
}

/// Expand ->> pipelines across all top-level definitions, laws, and expressions.
pub fn xan_thread_expand_top_loop(forms: Val, n: Val, used: Val, acc: Val) -> Val {
    if forms.is_none() {
        cons(true, reverse(acc))
    } else {
        let f = head(forms);
        if (pairp(f) && al_truthy(&(xan_proper_list_p(f))) && symbolp(head(f))) {
            let hd = head(f);
            if (al_eq(hd, sym("struct")) ||
                al_eq(hd, sym("defstruct")) ||
                al_eq(hd, sym("data")) ||
                al_eq(hd, sym("type")) ||
                al_eq(hd, sym("export")) ||
                al_eq(hd, sym("extern-c")) ||
                al_eq(hd, sym("export-c"))) {
                xan_thread_expand_top_loop(tail(forms), n, used, cons(f, acc))
            } else if (al_truthy(&(xan_def_head_p(hd))) &&
                pairp(tail(f)) &&
                pairp(tail(tail(f))) &&
                al_truthy(&(xan_proper_list_p(nth(2, f))))) {
                let (ok, ps2, n1, u1, bnd) = xan_thread_expand_params(nth(2, f), n, used, HashMap::new(), None);
                if ok.is_none() {
                    cons(None, ps2)
                } else {
                    let (ok2, r2, n2, u2) = xan_thread_expand_rest(tail(tail(tail(f))), n1, u1, bnd);
                    if ok2.is_none() {
                        cons(None, r2)
                    } else {
                        xan_thread_expand_top_loop(tail(forms), n2, u2, cons(cons(hd, cons(head(tail(f)), cons(ps2, r2))), acc))
                    }
                }
            } else if ((al_eq(hd, sym("law")) || al_eq(hd, sym("bidi-law")) || al_eq(hd, sym("verify-theorem"))) &&
                (xan_proper_list_len(f) >= 5) &&
                symbolp(head(tail(f))) &&
                al_truthy(&(xan_proper_list_p(nth(2, f))))) {
                let lbnd = if al_truthy(&(xan_all_symbols_p(nth(2, f)))) {
                    xan_mod_bind_syms(nth(2, f), HashMap::new())
                } else {
                    HashMap::new()
                };
                let (ok1, l2, n1, u1) = xan_thread_expand_expr(nth(3, f), n, used, lbnd);
                if ok1.is_none() {
                    cons(None, l2)
                } else {
                    let (ok2, r2, n2, u2) = xan_thread_expand_expr(nth(4, f), n1, u1, lbnd);
                    if ok2.is_none() {
                        cons(None, r2)
                    } else {
                        xan_thread_expand_top_loop(tail(forms), n2, u2, cons(
                            cons(hd, cons(head(tail(f)), cons(nth(2, f), cons(l2, cons(r2, tail(tail(tail(tail(tail(f)))))))))),
                            acc
                        ))
                    }
                }
            } else {
                let (ok, f2, n1, u1) = xan_thread_expand_expr(f, n, used, HashMap::new());
                if ok.is_none() {
                    cons(None, f2)
                } else {
                    xan_thread_expand_top_loop(tail(forms), n1, u1, cons(f2, acc))
                }
            }
        } else if (pairp(f) && symbolp(head(f)) && al_eq(head(f), sym("->>"))) {
            cons(None, "Malformed ->>: improper argument list")
        } else {
            xan_thread_expand_top_loop(tail(forms), n, used, cons(f, acc))
        }
    }
}

/// Hygienically desugar all ->> thread-last forms across a flattened program.
pub fn xan_expand_thread_forms(forms: Val) -> Val {
    if (!al_truthy(&(xan_has_thread_loop(vec![forms])))) {
        cons(true, forms)
    } else {
        let used = xan_thread_used_loop(vec![forms], HashMap::new());
        xan_thread_expand_top_loop(forms, 1, used, None)
    }
}

