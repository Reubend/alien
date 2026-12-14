// [Alien pure view (rust) | 189 fns, 0 structs | 7 effectful]
// Alien `int` is an exact integer; this Rust view spells it i128 (AlienInt): int arithmetic is checked and
// panics past the i128 range, and an integer literal outside it is a compile error.
pub type AlienInt = i128;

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

/// Hygienic Result short-circuiting binders for (cons t val) / (cons nil err)
// macro
pub fn xal_let_ok(bnds: Val, body: Val) -> Val {
    if bnds.is_none() {
        if tail(body).is_none() {
            head(body)
        } else {
            vec![sym("progn"), unquote_splicing(body)]
        }
    } else {
        let b = head(bnds);
        vec![sym("let"), vec![vec![sym("res#"), nth(1, b)]], vec![sym("if"), vec![sym("null"), vec![sym("car"), sym("res#")]], sym("res#"), vec![sym("let"), vec![vec![head(b), vec![sym("cdr"), sym("res#")]]], vec![sym("xal-let-ok"), tail(bnds), unquote_splicing(body)]]]]
    }
}

/// Short-circuiting Result binder that maps the first error through err-fn before aborting.
// macro
pub fn xal_let_ok_or(err_fn: Val, bnds: Val, body: Val) -> Val {
    if bnds.is_none() {
        if tail(body).is_none() {
            head(body)
        } else {
            vec![sym("progn"), unquote_splicing(body)]
        }
    } else {
        let b = head(bnds);
        vec![sym("let"), vec![vec![sym("res#"), nth(1, b)]], vec![sym("if"), vec![sym("null"), vec![sym("car"), sym("res#")]], vec![err_fn, vec![sym("cdr"), sym("res#")]], vec![sym("let"), vec![vec![head(b), vec![sym("cdr"), sym("res#")]]], vec![sym("xal-let-ok-or"), err_fn, tail(bnds), unquote_splicing(body)]]]]
    }
}

/// Short-circuiting Result binder that collapses any error pair into nil for optional parsers.
// macro
pub fn xal_let_ok_nil(bnds: Val, body: Val) -> Val {
    if bnds.is_none() {
        if tail(body).is_none() {
            head(body)
        } else {
            vec![sym("progn"), unquote_splicing(body)]
        }
    } else {
        let b = head(bnds);
        vec![sym("let"), vec![vec![sym("res#"), nth(1, b)]], vec![sym("if"), vec![sym("null"), vec![sym("car"), sym("res#")]], None, vec![sym("let"), vec![vec![head(b), vec![sym("cdr"), sym("res#")]]], vec![sym("xal-let-ok-nil"), tail(bnds), unquote_splicing(body)]]]]
    }
}

/// Discovered pure macros (via alien-fmt --discover-macros)
/// Checks whether an AST/IR node pair starts with the given tag symbol.
// macro
pub fn xaln_tag_p(node: Val, tag: Val) -> Val {
    vec![sym("eq"), vec![sym("car"), node], tag]
}

/// Emits a typed Lean binary-operator application when both operands match expected scalar types.
// macro
pub fn xaln_emit_binop(e0: Val, e1: Val, t0: Val, t1: Val, ret_ty: Val, pfx: Val) -> Val {
    vec![sym("let*"), vec![vec![sym("v0#"), e0], vec![sym("v1#"), e1]], vec![sym("if"), vec![sym("and"), vec![sym("not"), vec![sym("null"), sym("v0#")]], vec![sym("not"), vec![sym("null"), sym("v1#")]], vec![sym("xaln-tag-p"), sym("v0#"), t0], vec![sym("xaln-tag-p"), sym("v1#"), t1]], vec![sym("cons"), ret_ty, vec![sym("cat"), pfx, vec![sym("cdr"), sym("v0#")], " ", vec![sym("cdr"), sym("v1#")], ")"]], None]]
}

/// Type aliases for common Alien-to-Lean extractor container, result, and predicate shapes.
pub type XalStrList = Vec<String>;

pub type XalSymList = Vec<Symbol>;

pub type XalStrMap = HashMap<String, String>;

pub type XalStrSet = HashMap<String, bool>;

pub type XalSymSet = HashMap<Symbol, bool>;

pub type XalSymUSet = HashMap<Symbol, bool>;

pub type XalSymIntUMap = HashMap<Symbol, i64>;

pub type XalSymAnyUMap = HashMap<Symbol, Val>;

pub type XalSymListUMap = HashMap<Symbol, Vec<Symbol>>;

pub type XalStrPair = (String, String);

pub type XalResPair = (bool, Val);

pub type XalRes<A> = (bool, A);

pub type XalPred<A> = Box<dyn Fn(A) -> bool>;

/// Discards an error message and returns the empty failure sentinel (nil . nil).
pub fn xal_fail_cons(_msg: Val) -> (bool, Val) {
    cons(None, None)
}

/// Packs an extraction failure message into a 3-slot result vector for callers expecting a triple.
pub fn xal_fail_vec3(msg: String) -> Vec<Val> {
    vec![None, msg, None]
}

/// Writes a string to stdout, stripping a trailing newline because Alien's print appends one.
// !caps: !io
pub fn xal_write_stdout(s: String) -> Val {
    let n = s.len();
    if (n == 0) {
        None
    } else if (al_at(s, -1) == 10) {
        print((&s[0..al_wrap((n - 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else {
        print(s)
    }
}

/// Writes diagnostics to stderr when /dev/stderr exists, falling back to stdout otherwise.
// !caps: (!io !fs)
pub fn xal_write_stderr(s: String) -> Val {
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
        xal_write_stdout(s)
    }
}

/// Prints a prefixed alien-lean error diagnostic to stderr and returns the specified exit status.
// !caps: (!io !fs)
pub fn xal_err_code(msg: String, code: i64) -> i64 {
    xal_write_stderr(concat("alien-lean: error: ", msg, "\n"));
    code
}

/// Prints a prefixed alien-lean error diagnostic to stderr and returns exit code 1.
// !caps: (!io !fs)
pub fn xal_err(msg: String) -> i64 {
    xal_err_code(msg, 1)
}

/// Returns the smaller of two fixnums.
pub fn xal_min2(a: i64, b: i64) -> i64 {
    if (a < b) {
        a
    } else {
        b
    }
}

/// Tail-recursively prepends a reversed list onto a tail list without stack growth.
pub fn xal_rev_append<A>(rxs: Vec<A>, tail_2: Vec<A>) -> Vec<A> {
    if rxs.is_none() {
        tail_2
    } else {
        xal_rev_append(tail(rxs), cons(head(rxs), tail_2))
    }
}

/// Concatenates two lists in linear time using tail-recursive reversal.
pub fn xal_append_fast<A>(xs: Vec<A>, ys: Vec<A>) -> Vec<A> {
    xal_rev_append(reverse(xs), ys)
}

/// Tail-recursively checks that every element of a list satisfies a predicate function.
pub fn xal_list_all_p<A>(pred: XalPred<A>, xs: Vec<A>) -> bool {
    if xs.is_none() {
        true
    } else if al_truthy(&(pred(head(xs)))) {
        xal_list_all_p(pred, tail(xs))
    } else {
        None
    }
}

/// Tail-recursively maps a function over a list into a reversed accumulator.
pub fn xal_list_map_rev<A, B>(f: impl Fn(A) -> B, xs: Vec<A>, acc: Vec<B>) -> Vec<B> {
    if xs.is_none() {
        reverse(acc)
    } else {
        xal_list_map_rev(f, tail(xs), cons(f(head(xs)), acc))
    }
}

/// Maps a pure function over a list in linear time preserving element order.
pub fn xal_list_map<A, B>(f: impl Fn(A) -> B, xs: Vec<A>) -> Vec<B> {
    xal_list_map_rev(f, xs, None)
}

/// Tail-recursively counts elements of a proper list, returning -1 if an improper tail is encountered.
pub fn xal_proper_list_len_loop(xs: Val, acc: i64) -> i64 {
    if xs.is_none() {
        acc
    } else if pairp(xs) {
        xal_proper_list_len_loop(tail(xs), al_wrap((acc + 1)))
    } else {
        -1
    }
}

/// Returns the length of a proper list, or -1 for dotted/non-list values.
pub fn xal_proper_list_len(xs: Val) -> i64 {
    xal_proper_list_len_loop(xs, 0)
}

/// Tests whether a value is a nil-terminated proper list.
pub fn xal_proper_list_p(xs: Val) -> bool {
    (xal_proper_list_len(xs) >= 0)
}

/// Validates that a value is a proper list whose elements are all symbols (e.g. law binder lists).
pub fn xal_all_symbols_p(xs: Val) -> bool {
    if xs.is_none() {
        true
    } else if (pairp(xs) && symbolp(head(xs))) {
        xal_all_symbols_p(tail(xs))
    } else {
        None
    }
}

/// Checks the 5-element syntactic shape of law/bidi-law/verify-theorem forms before purity checking.
pub fn xal_law_form_valid_p(f: Val) -> Val {
    if (xal_proper_list_len(f) == 5) {
        if symbolp(head(tail(f))) {
            if (!head(tail(f)).is_none()) {
                (if (!(al_eq(head(tail(f)), true))) { xal_all_symbols_p(nth(2, f)) } else { None })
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

/// Builds a uniform error result for syntactically invalid law or verify-theorem declarations.
pub fn xal_malformed_law(f: Val) -> Val {
    cons(None, concat("Malformed ", head(f).to_string(), ": expected (name (vars...) lhs rhs)"))
}

/// Computes non-negative elapsed milliseconds since a monotonic nanosecond timestamp.
// !caps: !io
pub fn xal_ms_since(t0: Val) -> Val {
    let dt = (sys_time_ns() - t0);
    if (dt < 0) {
        0
    } else {
        al_div(dt, 1000000)
    }
}

/// Formats a nanosecond duration as rounded milliseconds with one decimal digit for CLI timing logs.
pub fn xal_format_ms(dt_ns: Val) -> Val {
    let safe_dt = (if (dt_ns < 0) { 0 } else { dt_ns });
    let tenths = al_div((safe_dt + 50000), 100000);
    let whole = al_div(tenths, 10);
    let frac = al_mod(tenths, 10);
    concat(whole.to_string(), ".", frac.to_string())
}

/// Checks via guarded sys-stat that a path exists and is a regular file (S_IFREG), failing closed on EACCES/ELOOP/FIFO.
// !caps: (!fs-ro !try)
pub fn xal_regular_file_p(path: String) -> bool {
    let sr = xa_try(
        (|| {
            sys_stat(path)
        })
    );
    let st = (if (vecp(sr) && al_eq(al_at(sr, 0), sym("ok"))) { al_at(sr, 1) } else { None });
    ((!st.is_none()) && ((nth(2, st) & 61440) == 32768))
}

/// Checks via guarded sys-stat that a path is a regular file (S_IFREG) with any POSIX execute permission bit (0o111) set.
// !caps: (!fs-ro !try)
pub fn xal_executable_p(path: String) -> bool {
    let sr = xa_try(
        (|| {
            sys_stat(path)
        })
    );
    let st = (if (vecp(sr) && al_eq(al_at(sr, 0), sym("ok"))) { al_at(sr, 1) } else { None });
    ((!st.is_none()) && (((nth(2, st) & 61440) == 32768) && (!((nth(2, st) & 73) == 0))))
}

/// Scans backwards to strip trailing ASCII space, tab, CR, and LF bytes from a string.
pub fn xal_trim_ws_right(s: String, i: i64) -> String {
    if (i <= 0) {
        ""
    } else {
        let c = al_at(s, al_wrap((i - 1)));
        if ((c == 32) || (c == 10) || (c == 13) || (c == 9)) {
            xal_trim_ws_right(s, al_wrap((i - 1)))
        } else {
            (&s[0..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        }
    }
}

/// Trims trailing ASCII whitespace from a string.
pub fn xal_trim_right(s: String) -> String {
    xal_trim_ws_right(s, s.len())
}

/// Tail-recursively counts newline bytes in a string using fast byte-search scans.
pub fn xal_count_lines_loop(s: String, i: i64, n: i64, acc: i64) -> i64 {
    let hit = bytes_find_byte(s, i, 10);
    if (hit < 0) {
        acc
    } else {
        xal_count_lines_loop(s, al_wrap((hit + 1)), n, al_wrap((acc + 1)))
    }
}

/// Counts display lines in emitted Lean source, counting a non-newline-terminated final line.
pub fn xal_count_lines(s: String) -> i64 {
    let n = s.len();
    if (n == 0) {
        0
    } else {
        let nls = xal_count_lines_loop(s, 0, n, 0);
        if (al_at(s, al_wrap((n - 1))) == 10) {
            nls
        } else {
            al_wrap((nls + 1))
        }
    }
}

/// Reports whether a string contains a literal byte substring.
pub fn xal_str_contains_p(hay: String, needle: String) -> bool {
    (string_find(hay, needle, 0) >= 0)
}

/// Reports whether a string starts with a given literal byte prefix.
pub fn xal_str_starts_with_p(s: String, pfx: String) -> bool {
    string_eq_at(s, 0, pfx)
}

/// Joins Lean source fragments in one allocation without building an interleaved list.
pub fn xal_join(items: XalStrList, sep: String) -> String {
    string_join(items, sep)
}

/// Walks a vector backwards to construct its element list in original order.
pub fn xal_vec_to_list_loop<A>(v: Vec<A>, i: i64, acc: Vec<A>) -> Vec<A> {
    if (i < 0) {
        acc
    } else {
        xal_vec_to_list_loop(v, al_wrap((i - 1)), cons(al_at(v, i), acc))
    }
}

/// Converts a vector into a proper list for uniform AST traversal.
pub fn xal_vec_to_list<A>(v: Vec<A>) -> Vec<A> {
    xal_vec_to_list_loop(v, al_wrap((v.len() - 1)), None)
}

/// Source reader.  The extractor MUST read a program exactly as the compiler does, so it uses the builtin `parse-lisp`
/// (the compiler's own reader: `|...|` escaped symbols, string escapes, `#(..)`, quote/quasiquote chains, dotted tails,
/// ASCII case folding of symbols) instead of a private re-implementation; a re-implementation drifted (it did not know
/// `|"|`, so `(quote |"|)` read as two atoms and a one-argument `eq` was extracted).  Guarded parsing uses pure `try-parse-lisp`.
/// f64 values have no faithful Lean model (a Lean Float is not the runtime's IEEE double under every operation and the
/// printed form is only opaque), so a float literal anywhere in a program -- code or quoted data -- is rejected here
/// rather than modelled as exact.  (`|1.5|` is a symbol, not a float literal, and is accepted.)
/// Checks that every byte in a string slice is an ASCII decimal digit.
pub fn xal_all_digits(s: String, idx: i64, n: i64) -> bool {
    if (idx >= n) {
        true
    } else {
        let cc = al_at(s, idx);
        if ((cc < 48) || (cc > 57)) {
            None
        } else {
            xal_all_digits(s, al_wrap((idx + 1)), n)
        }
    }
}

/// Recognizes signed or unsigned base-10 integer spellings to distinguish exact ints from floats.
pub fn xal_is_int_str(s: String) -> bool {
    let n = s.len();
    if (n == 0) {
        None
    } else {
        let c0 = al_at(s, 0);
        if ((c0 == 45) && (n > 1)) {
            xal_all_digits(s, 1, n)
        } else {
            xal_all_digits(s, 0, n)
        }
    }
}

/// Iteratively walks parsed S-expressions and vectors to detect any unmodelled f64 literal.
pub fn xal_has_f64_p(stk: Vec<Val>) -> bool {
    if stk.is_none() {
        None
    } else {
        let x = head(stk);
        let rest = tail(stk);
        if f64p(x) {
            true
        } else if pairp(x) {
            xal_has_f64_p(cons(head(x), cons(tail(x), rest)))
        } else if vecp(x) {
            xal_has_f64_p(xal_rev_append(reverse(xal_vec_to_list(x)), rest))
        } else {
            xal_has_f64_p(rest)
        }
    }
}

/// Tests whether a byte is a UTF-8 continuation byte (0x80..0xBF).
pub fn xal_utf8_cont_p(b: i64) -> bool {
    ((b >= 128) && (b <= 191))
}

/// Lean reads its source as UTF-8 and silently turns every invalid byte sequence into U+FFFD, so a literal is
/// modelled faithfully only when bytes [i, n) are strict RFC 3629 UTF-8 (no overlongs, surrogates or > U+10FFFF).
pub fn xal_utf8_valid_p(s: String, i: i64, n: i64) -> bool {
    if (i >= n) {
        true
    } else {
        let b0 = al_at(s, i);
        if (b0 < 128) {
            xal_utf8_valid_p(s, al_wrap((i + 1)), n)
        } else if ((b0 >= 194) && (b0 <= 223)) {
            if ((al_wrap((i + 1)) < n) && al_truthy(&(xal_utf8_cont_p(al_at(s, al_wrap((i + 1))))))) {
                xal_utf8_valid_p(s, al_wrap((i + 2)), n)
            } else {
                None
            }
        } else if ((b0 >= 224) && (b0 <= 239)) {
            if ((al_wrap((i + 2)) < n) &&
                al_truthy(&({
                    let b1 = al_at(s, al_wrap((i + 1)));
                    if (b0 == 224) {
                        ((b1 >= 160) && (b1 <= 191))
                    } else if (b0 == 237) {
                        ((b1 >= 128) && (b1 <= 159))
                    } else {
                        xal_utf8_cont_p(b1)
                    }
                })) &&
                al_truthy(&(xal_utf8_cont_p(al_at(s, al_wrap((i + 2))))))) {
                xal_utf8_valid_p(s, al_wrap((i + 3)), n)
            } else {
                None
            }
        } else if ((b0 >= 240) && (b0 <= 244)) {
            if ((al_wrap((i + 3)) < n) &&
                al_truthy(&({
                    let b1 = al_at(s, al_wrap((i + 1)));
                    if (b0 == 240) {
                        ((b1 >= 144) && (b1 <= 191))
                    } else if (b0 == 244) {
                        ((b1 >= 128) && (b1 <= 143))
                    } else {
                        xal_utf8_cont_p(b1)
                    }
                })) &&
                al_truthy(&(xal_utf8_cont_p(al_at(s, al_wrap((i + 2)))))) &&
                al_truthy(&(xal_utf8_cont_p(al_at(s, al_wrap((i + 3))))))) {
                xal_utf8_valid_p(s, al_wrap((i + 4)), n)
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Iteratively walks parsed S-expressions and vectors for any string or symbol name whose bytes are not valid UTF-8
/// (a runtime byte string that no Lean `String` can represent); returns t when one is found.
pub fn xal_has_non_utf8_p(stk: Vec<Val>) -> bool {
    if stk.is_none() {
        None
    } else {
        let x = head(stk);
        let rest = tail(stk);
        if stringp(x) {
            if al_truthy(&(xal_utf8_valid_p(x, 0, x.len()))) {
                xal_has_non_utf8_p(rest)
            } else {
                true
            }
        } else if symbolp(x) {
            let nm = symbol_to_string(x);
            if al_truthy(&(xal_utf8_valid_p(nm, 0, nm.len()))) {
                xal_has_non_utf8_p(rest)
            } else {
                true
            }
        } else if pairp(x) {
            xal_has_non_utf8_p(cons(head(x), cons(tail(x), rest)))
        } else if vecp(x) {
            xal_has_non_utf8_p(xal_rev_append(reverse(xal_vec_to_list(x)), rest))
        } else {
            xal_has_non_utf8_p(rest)
        }
    }
}

/// Fail-closed message for a string or symbol whose bytes Lean would read back as a different (U+FFFD) value.
pub fn xal_non_utf8_msg() -> String {
    "string literal or symbol name is not valid UTF-8 (Lean would decode it as a different string; extraction fails closed)"
}

/// Parses Alien source via the compiler's own parse-lisp reader and fails closed on any f64 or non-UTF-8 literal.
pub fn xal_parse_lisp(src: String) -> XalResPair {
    let forms = parse_lisp(src);
    if al_truthy(&(xal_has_f64_p(vec![forms]))) {
        cons(
            None,
            "float literal is not modelled by the Lean extractor (f64 values are unmodelled; extraction fails closed)"
        )
    } else if al_truthy(&(xal_has_non_utf8_p(vec![forms]))) {
        cons(None, xal_non_utf8_msg())
    } else {
        cons(true, forms)
    }
}

/// Parses Alien source with pure `try-parse-lisp`, returning `(t . forms)` or `(nil . msg)` without `!try`.
pub fn xal_parse_lisp_guarded(src: String) -> XalResPair {
    let r = try_parse_lisp(src);
    if (!(al_eq(al_at(r, 0), sym("ok")))) {
        cons(None, concat("parse error: ", (al_at(r, 1)).to_string()))
    } else if al_truthy(&(xal_has_f64_p(vec![al_at(r, 1)]))) {
        cons(
            None,
            "float literal is not modelled by the Lean extractor (f64 values are unmodelled; extraction fails closed)"
        )
    } else if al_truthy(&(xal_has_non_utf8_p(vec![al_at(r, 1)]))) {
        cons(None, xal_non_utf8_msg())
    } else {
        cons(true, al_at(r, 1))
    }
}

/// Pushes right-hand-side expressions of let-style bindings onto a traversal worklist.
pub fn xal_push_bind_vals(binds: Val, stk: Val) -> Val {
    if binds.is_none() {
        stk
    } else {
        let b = head(binds);
        if (pairp(b) && pairp(tail(b))) {
            xal_push_bind_vals(tail(binds), cons(head(tail(b)), stk))
        } else {
            xal_push_bind_vals(tail(binds), stk)
        }
    }
}

/// Pushes all test and body expressions from cond clauses onto a traversal worklist.
pub fn xal_push_cond_clauses(clauses: Val, stk: Val) -> Val {
    if clauses.is_none() {
        stk
    } else {
        let cl = head(clauses);
        if pairp(cl) {
            xal_push_cond_clauses(tail(clauses), xal_rev_append(cl, stk))
        } else {
            xal_push_cond_clauses(tail(clauses), stk)
        }
    }
}

/// Recognizes the case-insensitive :when guard keyword inside match clauses.
pub fn xal_when_kw_p(x: Val) -> Val {
    (symbolp(x) && (string_downcase(x.to_string()) == ":when"))
}

/// Returns (vec ok pat has-guard guard body-list)
pub fn xal_split_match_clause(cl: Val) -> Val {
    if ((!pairp(cl)) || (!al_truthy(&(xal_proper_list_p(cl))))) {
        vec![None, None, None, None, None]
    } else {
        let pat = head(cl);
        let rest = tail(cl);
        if (pairp(rest) && al_truthy(&(xal_when_kw_p(head(rest))))) {
            if (pairp(tail(rest)) && pairp(tail(tail(rest)))) {
                vec![true, pat, true, nth(1, rest), tail(tail(rest))]
            } else {
                vec![None, None, None, None, None]
            }
        } else {
            vec![true, pat, None, true, rest]
        }
    }
}

/// Pushes body expressions of case clauses (skipping datum key lists) onto a traversal worklist.
pub fn xal_push_case_clauses(clauses: Val, stk: Val) -> Val {
    if clauses.is_none() {
        stk
    } else {
        let cl = head(clauses);
        if (pairp(cl) && pairp(tail(cl))) {
            xal_push_case_clauses(tail(clauses), xal_rev_append(tail(cl), stk))
        } else {
            xal_push_case_clauses(tail(clauses), stk)
        }
    }
}

/// Validates match clause structure and pushes each arm's optional :when guard and body onto the stack.
pub fn xal_push_match_clauses(clauses: Val, stk: Val) -> Val {
    if clauses.is_none() {
        cons(true, stk)
    } else {
        let sr = xal_split_match_clause(head(clauses));
        if (al_at(sr, 0)).is_none() {
            cons(None, None)
        } else {
            let hasg = al_at(sr, 2);
            let guard = al_at(sr, 3);
            let body = al_at(sr, 4);
            let __th_1 = (if al_truthy(&(hasg)) { cons(guard, stk) } else { stk });
            let __th_2 = xal_rev_append(body, __th_1);
            xal_push_match_clauses(tail(clauses), __th_2)
        }
    }
}

/// Identifies stateful, I/O, actor, FFI, JIT, or unmodelled float-vector primitives forbidden in pure code.
pub fn xal_impure_op_p(sym_2: Val) -> Val {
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
                                                                                    (s == "future") ||
                                                                                    (
                                                                                        (s == "force") ||
                                                                                        (
                                                                                            (s == "futurep") ||
                                                                                            (
                                                                                                (s == "self") ||
                                                                                                (
                                                                                                    (s == "send") ||
                                                                                                    (
                                                                                                        (s == "recv") ||
                                                                                                        (
                                                                                                            (s == "recv-timeout") ||
                                                                                                            (
                                                                                                                (s == "monitor") ||
                                                                                                                (
                                                                                                                    (s == "make-pid") ||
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
    }
}

/// Recognizes pure core special forms accepted by the Lean extractor.
pub fn xal_pure_special_p(op: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("quote") {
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
    } else if __xar_case_k == sym("lambda") {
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
    } else {
        None
    }
}

/// Builtin argument-count ranges, mirrored from the compiler (xa-builtin-info / xa-builtin-arity-range in
/// src/xa_comp_mac.aln): (min . max), max -1 = unbounded; nil = not checked here (+ * list append vec cat
/// string-append and map accept any count).
pub fn xal_builtin_arity_range(op: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("/") || __xar_case_k == sym("mod") || __xar_case_k == sym("fx+") || __xar_case_k == sym("fx*") || __xar_case_k == sym("fx/") || __xar_case_k == sym("fxmod") || __xar_case_k == sym("fxand") || __xar_case_k == sym("fxor") || __xar_case_k == sym("fxxor") || __xar_case_k == sym("fxshl") || __xar_case_k == sym("fxshr") || __xar_case_k == sym("fxmulhi") || __xar_case_k == sym("<") || __xar_case_k == sym(">") || __xar_case_k == sym("<=") || __xar_case_k == sym(">=") || __xar_case_k == sym("=") || __xar_case_k == sym("fx<") || __xar_case_k == sym("fx>") || __xar_case_k == sym("fx<=") || __xar_case_k == sym("fx>=") || __xar_case_k == sym("fx=") || __xar_case_k == sym("eq") || __xar_case_k == sym("equal") || __xar_case_k == sym("cons") || __xar_case_k == sym("nth") || __xar_case_k == sym("assoc") || __xar_case_k == sym("member") || __xar_case_k == sym("vec-ref") || __xar_case_k == sym("vec-append") || __xar_case_k == sym("vec-push") || __xar_case_k == sym("vec-take") || __xar_case_k == sym("vec-drop") || __xar_case_k == sym("i64-vec-make") || __xar_case_k == sym("i64-vec-ref") || __xar_case_k == sym("f32-vec-make") || __xar_case_k == sym("f32-vec-ref") || __xar_case_k == sym("f32-vec-add") || __xar_case_k == sym("f32-vec-scale") || __xar_case_k == sym("i32-vec-make") || __xar_case_k == sym("i32-vec-ref") || __xar_case_k == sym("i32-vec-add") || __xar_case_k == sym("i32-vec-dot") || __xar_case_k == sym("u8-vec-make") || __xar_case_k == sym("u8-vec-ref") || __xar_case_k == sym("map-get") || __xar_case_k == sym("map-has") || __xar_case_k == sym("map-del") || __xar_case_k == sym("get") || __xar_case_k == sym("has") || __xar_case_k == sym("del") || __xar_case_k == sym("char-code-at") || __xar_case_k == sym("byte") || __xar_case_k == sym("at") || __xar_case_k == sym("list-head-or") {
        cons(2, 2)
    } else if __xar_case_k == sym("car") || __xar_case_k == sym("cdr") || __xar_case_k == sym("cadr") || __xar_case_k == sym("cddr") || __xar_case_k == sym("caar") || __xar_case_k == sym("cdar") || __xar_case_k == sym("reverse") || __xar_case_k == sym("length") || __xar_case_k == sym("null") || __xar_case_k == sym("not") || __xar_case_k == sym("pairp") || __xar_case_k == sym("numberp") || __xar_case_k == sym("fixnump") || __xar_case_k == sym("symbolp") || __xar_case_k == sym("stringp") || __xar_case_k == sym("vecp") || __xar_case_k == sym("mapp") || __xar_case_k == sym("pidp") || __xar_case_k == sym("i64-vecp") || __xar_case_k == sym("f64-vecp") || __xar_case_k == sym("f32-vecp") || __xar_case_k == sym("i32-vecp") || __xar_case_k == sym("u8-vecp") || __xar_case_k == sym("vec-len") || __xar_case_k == sym("vec-tail") || __xar_case_k == sym("i64-vec-from-list") || __xar_case_k == sym("i64-vec-len") || __xar_case_k == sym("i64-vec-sum") || __xar_case_k == sym("i64-popcnt") || __xar_case_k == sym("i64-ctz") || __xar_case_k == sym("i64-clz") || __xar_case_k == sym("f32-vec-from-list") || __xar_case_k == sym("f32-vec-len") || __xar_case_k == sym("i32-vec-from-list") || __xar_case_k == sym("i32-vec-len") || __xar_case_k == sym("i32-vec-sum") || __xar_case_k == sym("u8-vec-from-list") || __xar_case_k == sym("u8-vec-len") || __xar_case_k == sym("u8-vec-sum") || __xar_case_k == sym("map-len") || __xar_case_k == sym("string-length") || __xar_case_k == sym("symbol-to-string") || __xar_case_k == sym("string-to-symbol") || __xar_case_k == sym("sym") || __xar_case_k == sym("number-to-string") || __xar_case_k == sym("str") || __xar_case_k == sym("string-to-number") || __xar_case_k == sym("int") || __xar_case_k == sym("len") {
        cons(1, 1)
    } else if __xar_case_k == sym("vec-set") || __xar_case_k == sym("vec-sub") || __xar_case_k == sym("i64-vec-set") || __xar_case_k == sym("f32-vec-set") || __xar_case_k == sym("i32-vec-set") || __xar_case_k == sym("u8-vec-set") || __xar_case_k == sym("u8-vec-find") || __xar_case_k == sym("map-put") || __xar_case_k == sym("put") || __xar_case_k == sym("substring") || __xar_case_k == sym("sub") || __xar_case_k == sym("map-get-or") || __xar_case_k == sym("get-or") || __xar_case_k == sym("vec-get-or") {
        cons(3, 3)
    } else if __xar_case_k == sym("make-map") {
        cons(0, 0)
    } else if __xar_case_k == sym("-") {
        cons(1, -1)
    } else if __xar_case_k == sym("fx-") {
        cons(1, 2)
    } else {
        xal_bytes_builtin_arity(op)
    }
}

/// Formats a compiler-compatible arity mismatch diagnostic from a builtin's (min . max) range.
pub fn xal_arity_error_text(name: String, rng: (i64, i64), argc: i64) -> String {
    concat("Arity mismatch: ", name, " expects ", (if (rng.0 == rng.1) { concat(rng.0.to_string(), (if (rng.0 == 1) { " argument" } else { " arguments" })) } else { (if (rng.1 < 0) { concat("at least ", rng.0.to_string(), (if (rng.0 == 1) { " argument" } else { " arguments" })) } else { concat(rng.0.to_string(), " to ", rng.1.to_string(), " arguments") }) }), ", got ", argc.to_string())
}

/// nil when the call is fine (or not a checked builtin), else the compiler's error text
pub fn xal_builtin_arity_problem(hd: Val, args: Val) -> Val {
    let rng = xal_builtin_arity_range(hd);
    if rng.is_none() {
        None
    } else {
        let n = xal_proper_list_len(args);
        if ((n >= head(rng)) && ((tail(rng) < 0) || (n <= tail(rng)))) {
            None
        } else {
            xal_arity_error_text(hd.to_string(), rng, n)
        }
    }
}

/// Reserve native byte and word primitives without admitting them to the Lean model: the float loads and appends,
/// ASCII case maps, range hashes, back-references, the boxed vec-make fill and the IEEE-754 bit casts have no AVal
/// definition yet (the integer word loads and appends are modelled byte-exactly in xa_lean_prelude_bytes.aln).
// local
fn xal_unmodeled_bytes_p(op: Symbol) -> bool {
    if al_eq(op, sym("bytes-find-non-ascii")) {
        true
    } else {
        if al_eq(op, sym("u8-vec-copy-str")) {
            true
        } else {
            if al_eq(op, sym("strbuf-push-backref!")) {
                true
            } else {
                {
                    let __xar_case_k = op;
                    if __xar_case_k == sym("u8-vec-copy-str-2d") || __xar_case_k == sym("u8-vec-blit-2d") || __xar_case_k == sym("bytes-find-html-special") || __xar_case_k == sym("bytes-f64-at") || __xar_case_k == sym("bytes-f32-at") || __xar_case_k == sym("bytes-f64be-at") || __xar_case_k == sym("bytes-ascii-upcase") || __xar_case_k == sym("bytes-ascii-downcase") || __xar_case_k == sym("bytes-xxh32") || __xar_case_k == sym("bytes-xxh64") || __xar_case_k == sym("bytes-xxh64-low") || __xar_case_k == sym("strbuf-push-f64!") || __xar_case_k == sym("strbuf-push-f32!") || __xar_case_k == sym("vec-make") || __xar_case_k == sym("f64->bits") || __xar_case_k == sym("bits->f64") || __xar_case_k == sym("f64-fma") || __xar_case_k == sym("f32-fma") || __xar_case_k == sym("f64-floor") || __xar_case_k == sym("f64-ceil") || __xar_case_k == sym("f64-trunc") || __xar_case_k == sym("f16-bits->f32") || __xar_case_k == sym("f32->f16-bits") || __xar_case_k == sym("i64-popcnt") || __xar_case_k == sym("i64-ctz") || __xar_case_k == sym("i64-clz") {
                        true
                    } else {
                        None
                    }
                }
            }
        }
    }
}

/// Whitelists every pure Alien builtin that has a faithful definition in the Lean AVal prelude.
pub fn xal_pure_builtin_p(op: Val) -> Val {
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
    } else if __xar_case_k == sym("fxmulhi") {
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
    } else if __xar_case_k == sym("list-head-or") {
        true
    } else if __xar_case_k == sym("null") {
        true
    } else if __xar_case_k == sym("not") {
        true
    } else if __xar_case_k == sym("pairp") {
        true
    } else if __xar_case_k == sym("numberp") {
        true
    } else if __xar_case_k == sym("fixnump") {
        true
    } else if __xar_case_k == sym("symbolp") {
        true
    } else if __xar_case_k == sym("stringp") {
        true
    } else if __xar_case_k == sym("vecp") {
        true
    } else if __xar_case_k == sym("mapp") {
        true
    } else if __xar_case_k == sym("pidp") {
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
    } else if __xar_case_k == sym("len") {
        true
    } else if __xar_case_k == sym("at") {
        true
    } else {
        xal_bytes_builtin_p(op)
    }
}

/// Recognizes the variadic `&rest` parameter delimiter symbol (case-insensitively).
pub fn xal_rest_sym_p(x: Val) -> Val {
    (
        symbolp(x) &&
        ((!x.is_none()) && ((!(al_eq(x, true))) && (string_downcase(x.to_string()) == "&rest")))
    )
}

/// Parses a let/bind/lambda target into `(vec sym has-ty ty)` (or nil on nil/t/&rest rebinding or bad shape).
pub fn xal_let_lhs_parts(lhs: Val) -> Val {
    if (symbolp(lhs) &&
        (!lhs.is_none()) &&
        (!(al_eq(lhs, true))) &&
        (!al_truthy(&(xal_rest_sym_p(lhs))))) {
        vec![lhs, None, None]
    } else if (pairp(lhs) &&
        (xal_proper_list_len(lhs) == 2) &&
        symbolp(head(lhs)) &&
        (!head(lhs).is_none()) &&
        (!(al_truthy(&(xaln_tag_p(lhs, true))))) &&
        (!al_truthy(&(xal_rest_sym_p(head(lhs)))))) {
        vec![head(lhs), true, head(tail(lhs))]
    } else {
        None
    }
}

/// Extracts the bound variable symbol from a possibly type-annotated let binding target.
pub fn xal_let_lhs_sym(lhs: Val) -> Val {
    let lp = xal_let_lhs_parts(lhs);
    if lp.is_none() {
        None
    } else {
        al_at(lp, 0)
    }
}

/// Rejects duplicate binding names (case-insensitively) within parallel let/par-let headers.
pub fn xal_let_binds_no_dup_p(binds: Val, seen: Val) -> Val {
    if binds.is_none() {
        true
    } else {
        let b = head(binds);
        let vs = (if (pairp(b) && (xal_proper_list_len(b) == 2)) { xal_let_lhs_sym(head(b)) } else { None });
        if vs.is_none() {
            None
        } else {
            let key = string_downcase(vs.to_string());
            if seen.contains_key(key) {
                None
            } else {
                xal_let_binds_no_dup_p(tail(binds), map_put(seen, key, true))
            }
        }
    }
}

/// Checks whether an Alien type expression has a faithful `AVal` runtime type guard (failing closed on unmodeled types).
pub fn xal_aval_guard_supported_p(ty: Val) -> Val {
    if ty.is_none() {
        true
    } else if symbolp(ty) {
        let s = xal_unbang_type_str(ty);
        (!((s == "fn") || (s == "function") || (s == "slice") || (s == "future")))
    } else if (pairp(ty) && al_truthy(&(xal_proper_list_p(ty))) && symbolp(head(ty))) {
        let s = xal_unbang_type_str(head(ty));
        let args = tail(ty);
        if ((s == "fn") || (s == "function") || (s == "values") || (s == "future")) {
            None
        } else if (s == "?") {
            (if pairp(args) { xal_aval_guard_supported_p(head(args)) } else { None })
        } else if (s == "pid") {
            if pairp(args) {
                (if tail(args).is_none() { xal_aval_guard_supported_p(head(args)) } else { None })
            } else {
                None
            }
        } else if (s == "or") {
            if (xal_proper_list_len(args) >= 2) {
                xal_opt_types_aval_guard_supported_p(args)
            } else {
                None
            }
        } else if (s == "tuple") {
            true
        } else if (s == "struct") {
            (if pairp(args) { xal_aval_guard_supported_p(head(args)) } else { None })
        } else {
            true
        }
    } else {
        None
    }
}

/// Checks `AVal` runtime type-guard coverage across a list of optional type expressions.
pub fn xal_opt_types_aval_guard_supported_p(tys: Val) -> Val {
    if tys.is_none() {
        true
    } else if (head(tys).is_none() || al_truthy(&(xal_aval_guard_supported_p(head(tys))))) {
        xal_opt_types_aval_guard_supported_p(tail(tys))
    } else {
        None
    }
}

/// Validates the shape, type annotations (including effect vars), and purity of all bindings in a let/let*/par-let form.
pub fn xal_valid_let_binds_eff_p(binds: Val, tmap: Val, epset: Val) -> Val {
    if binds.is_none() {
        true
    } else if (!pairp(binds)) {
        None
    } else {
        let b = head(binds);
        if (pairp(b) && (xal_proper_list_len(b) == 2)) {
            let lp = xal_let_lhs_parts(head(b));
            if ((!lp.is_none()) &&
                ((al_at(lp, 1)).is_none() ||
                    (al_truthy(&(xal_type_expr_p_with_eff(al_at(lp, 2), tmap, epset, true, true))) &&
                        al_truthy(&(xal_type_pure_ok_p(al_at(lp, 2)))) &&
                        (!(al_truthy(&(xal_t21c_type_has_lin_p(al_at(lp, 2))))))))) {
                xal_valid_let_binds_eff_p(tail(binds), tmap, epset)
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Extracts bound variable symbols in order from a bind/mv-let binder list supporting bare sym and typed (sym T).
pub fn xal_mv_binder_syms(bnds: Val, acc: Val) -> Val {
    if bnds.is_none() {
        reverse(acc)
    } else {
        let vs = xal_let_lhs_sym(head(bnds));
        xal_mv_binder_syms(tail(bnds), (if vs.is_none() { acc } else { cons(vs, acc) }))
    }
}

/// Validates every binder in a bind/mv-let header, rejecting duplicates, `!` unique types, and invalid/nil annotations.
pub fn xal_valid_mv_binders_p(bnds: Val, tmap: Val, epset: Val, seen: Val) -> Val {
    if bnds.is_none() {
        true
    } else if (!pairp(bnds)) {
        None
    } else {
        let lp = xal_let_lhs_parts(head(bnds));
        if lp.is_none() {
            None
        } else {
            let key = string_downcase((al_at(lp, 0)).to_string());
            if ((!seen.contains_key(key)) &&
                ((al_at(lp, 1)).is_none() ||
                    (al_truthy(&(xal_type_expr_p_with_eff(al_at(lp, 2), tmap, epset, None, true))) &&
                        al_truthy(&(xal_type_pure_ok_p(al_at(lp, 2)))) &&
                        (!(al_truthy(&(xal_t21c_type_has_lin_p(al_at(lp, 2))))))))) {
                xal_valid_mv_binders_p(tail(bnds), tmap, epset, map_put(seen, key, true))
            } else {
                None
            }
        }
    }
}

/// Parses a lambda parameter list of bare or typed (sym T) binders plus optional trailing `&rest` param, rejecting duplicates and invalid types.
pub fn xal_parse_lambda_params_loop(ps: Val, seen: Val, names: Val, types: Val) -> Val {
    if ps.is_none() {
        cons(true, vec![reverse(names), reverse(types), None, None, None])
    } else if (!pairp(ps)) {
        cons(None, None)
    } else if al_truthy(&(xal_rest_sym_p(head(ps)))) {
        if (pairp(tail(ps)) && tail(tail(ps)).is_none()) {
            let lp = xal_let_lhs_parts(head(tail(ps)));
            if (lp.is_none() ||
                (al_truthy(&(al_at(lp, 1))) &&
                    ((al_at(lp, 2)).is_none() || al_eq(al_at(lp, 2), true) || al_eq(al_at(lp, 2), sym("_"))))) {
                cons(None, None)
            } else {
                let key = string_downcase((al_at(lp, 0)).to_string());
                if seen.contains_key(key) {
                    cons(None, None)
                } else {
                    cons(
                        true,
                        vec![
                            reverse(names),
                            reverse(types),
                            true,
                            al_at(lp, 0),
                            (if al_truthy(&(al_at(lp, 1))) { al_at(lp, 2) } else { None })
                        ]
                    )
                }
            }
        } else {
            cons(None, None)
        }
    } else {
        let lp = xal_let_lhs_parts(head(ps));
        if (lp.is_none() ||
            (al_truthy(&(al_at(lp, 1))) &&
                ((al_at(lp, 2)).is_none() || al_eq(al_at(lp, 2), true) || al_eq(al_at(lp, 2), sym("_"))))) {
            cons(None, None)
        } else {
            let key = string_downcase((al_at(lp, 0)).to_string());
            if seen.contains_key(key) {
                cons(None, None)
            } else {
                xal_parse_lambda_params_loop(tail(ps), map_put(seen, key, true), cons(al_at(lp, 0), names), cons((if al_truthy(&(al_at(lp, 1))) { al_at(lp, 2) } else { None }), types))
            }
        }
    }
}

/// Parses `(lambda ((x T1) y [&rest (xs (list T))]) [-> RetType] body...)` into an 8-slot vector or nil on bad syntax.
pub fn xal_parse_lambda_form(expr: Val) -> Val {
    if (pairp(expr) &&
        al_truthy(&(xal_proper_list_p(expr))) &&
        al_eq(head(expr), sym("lambda")) &&
        (xal_proper_list_len(expr) >= 3) &&
        al_truthy(&(xal_proper_list_p(head(tail(expr)))))) {
        let pr = xal_parse_lambda_params_loop(head(tail(expr)), HashMap::new(), None, None);
        if head(pr).is_none() {
            None
        } else {
            let pi = tail(pr);
            let params = al_at(pi, 0);
            let ptypes = al_at(pi, 1);
            let has_rest = al_at(pi, 2);
            let rname = al_at(pi, 3);
            let rty = al_at(pi, 4);
            let rest = tail(tail(expr));
            if (pairp(rest) && al_truthy(&(xal_arrow_sym_p(head(rest))))) {
                if (pairp(tail(rest)) && pairp(tail(tail(rest)))) {
                    vec![params, ptypes, true, head(tail(rest)), tail(tail(rest)), has_rest, rname, rty]
                } else {
                    None
                }
            } else if pairp(rest) {
                vec![params, ptypes, None, None, rest, has_rest, rname, rty]
            } else {
                None
            }
        }
    } else {
        None
    }
}

/// Ensures every clause in a cond form is a non-empty proper list.
pub fn xal_valid_clauses_p(clauses: Val) -> Val {
    if clauses.is_none() {
        true
    } else if (!pairp(clauses)) {
        None
    } else {
        let cl = head(clauses);
        if (pairp(cl) && al_truthy(&(xal_proper_list_p(cl)))) {
            xal_valid_clauses_p(tail(clauses))
        } else {
            None
        }
    }
}

/// Records a bindable symbol in the lexical-scope map while ignoring nil and t constants.
pub fn xal_pure_add_sym(s: Val, bnd: XalSymSet) -> XalSymSet {
    if (symbolp(s) && (!s.is_none()) && (!(al_eq(s, true)))) {
        map_put(bnd, s, true)
    } else {
        bnd
    }
}

/// Inserts a list of parameter or binder symbols into the purity checker's lexical environment.
pub fn xal_pure_add_syms(syms: Vec<Val>, bnd: XalSymSet) -> XalSymSet {
    if syms.is_none() {
        bnd
    } else {
        xal_pure_add_syms(tail(syms), xal_pure_add_sym(head(syms), bnd))
    }
}

/// Extends the lexical environment with pattern variables from a list of match sub-patterns.
pub fn xal_pure_add_pat_vars_list(pats: Val, bnd: Val, vmap: Val) -> Val {
    if pats.is_none() {
        bnd
    } else {
        xal_pure_add_pat_vars_list(tail(pats), xal_pure_add_pat_vars(head(pats), bnd, vmap), vmap)
    }
}

/// Adds variables bound by a match pattern (excluding wildcards, quotes, and nullary data ctors) to scope; patterns
/// are pre-normalized by `xal-mnorm-pat`, so any `else` left in a pattern is an ordinary binder.
pub fn xal_pure_add_pat_vars(pat: Val, bnd: Val, vmap: Val) -> Val {
    if (pat.is_none() || al_eq(pat, true) || numberp(pat) || stringp(pat)) {
        bnd
    } else if symbolp(pat) {
        if (al_eq(pat, sym("_")) ||
            ((!vmap.is_none()) && vmap.contains_key(pat) && (al_at(vmap.get(pat), 2)).is_none())) {
            bnd
        } else {
            map_put(bnd, pat, true)
        }
    } else if (pairp(pat) && al_truthy(&(xal_proper_list_p(pat))) && symbolp(head(pat))) {
        if (al_truthy(&(xaln_tag_p(pat, sym("quote")))) || al_eq(head(pat), sym("__xa_vec_lit"))) {
            bnd
        } else {
            xal_pure_add_pat_vars_list(tail(pat), bnd, vmap)
        }
    } else {
        bnd
    }
}

/// Pushes a list of expressions paired with a shared lexical environment onto the purity worklist.
pub fn xal_pure_push(exprs: Val, bnd: Val, stk: Val) -> Val {
    if exprs.is_none() {
        stk
    } else {
        xal_pure_push(tail(exprs), bnd, cons(cons(head(exprs), bnd), stk))
    }
}

/// The native comparator first checks object identity and raises on deep trees.
/// A bounded query with only exact scalar leaves is independent of either case.
/// Store a size bound in lexical bindings. Ordinary bindings carry the symbol t.
/// Sums bounded structural sizes across compound key constructor arguments, aborting if budget runs out.
pub fn xal_key_parts_size(args: Val, bnd: Val, budget: Val) -> Val {
    if args.is_none() {
        0
    } else if ((budget <= 0) || (!pairp(args))) {
        None
    } else {
        let n = xal_key_size(head(args), bnd, budget);
        if n.is_none() {
            None
        } else {
            let rest = xal_key_parts_size(tail(args), bnd, al_wrap((budget - n)));
            if rest.is_none() {
                None
            } else {
                al_wrap((n + rest))
            }
        }
    }
}

/// Bounds the structural size of a map/member/assoc key expression to guarantee identity-independent equality.
pub fn xal_key_size(expr: Val, bnd: Val, budget: Val) -> Val {
    if (budget <= 0) {
        None
    } else if (expr.is_none() || al_eq(expr, true) || stringp(expr)) {
        1
    } else if numberp(expr) {
        if al_truthy(&(xal_is_int_str(expr.to_string()))) {
            1
        } else {
            None
        }
    } else if symbolp(expr) {
        let n = bnd.get(expr);
        if (numberp(n) && (n <= budget)) {
            n
        } else {
            None
        }
    } else if (!pairp(expr)) {
        None
    } else if (al_truthy(&(xaln_tag_p(expr, sym("quote")))) &&
        (xal_proper_list_len(expr) == 2) &&
        (symbolp(head(tail(expr))) || stringp(head(tail(expr))) || head(tail(expr)).is_none())) {
        1
    } else if ((!bnd.contains_key(head(expr))) &&
        al_truthy(&(member(head(expr), vec![sym("map"), sym("vec"), sym("list"), sym("cons")])))) {
        let n = xal_key_parts_size(tail(expr), bnd, al_wrap((budget - 1)));
        if n.is_none() {
            None
        } else {
            al_wrap((n + 1))
        }
    } else {
        None
    }
}

/// Verifies that every key position in a (map k v ...) literal satisfies the bounded scalar-leaf key check.
pub fn xal_map_literal_keys_ok(args: Val, bnd: Val) -> Val {
    if args.is_none() {
        true
    } else {
        if pairp(args) {
            if pairp(tail(args)) {
                if al_truthy(&(xal_key_size(head(args), bnd, 64))) {
                    xal_map_literal_keys_ok(tail(tail(args)), bnd)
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

/// Enforces bounded, identity-independent keys on map, member, and assoc calls so Lean and runtime agree.
pub fn xal_verified_keys_p(expr: Val, bnd: Val) -> Val {
    let hd = head(expr);
    if al_eq(hd, sym("map")) {
        xal_map_literal_keys_ok(tail(expr), bnd)
    } else if al_truthy(&(member(
        hd,
        vec![
            sym("get"),
            sym("map-get"),
            sym("get-or"),
            sym("map-get-or"),
            sym("put"),
            sym("map-put"),
            sym("has"),
            sym("map-has"),
            sym("del"),
            sym("map-del")
        ]
    ))) {
        (if pairp(tail(tail(expr))) { xal_key_size(nth(2, expr), bnd, 64) } else { None })
    } else if al_truthy(&(member(hd, vec![sym("member"), sym("assoc")]))) {
        (if pairp(tail(expr)) { xal_key_size(head(tail(expr)), bnd, 64) } else { None })
    } else {
        true
    }
}

/// Refines a lexical variable's key size to 1 in the then-branch of (symbolp x) or (stringp x) guards.
pub fn xal_key_refine_then(test: Val, bnd: Val) -> Val {
    if (pairp(test) &&
        (xal_proper_list_len(test) == 2) &&
        al_truthy(&(member(head(test), vec![sym("symbolp"), sym("stringp")]))) &&
        (!bnd.contains_key(head(test))) &&
        symbolp(head(tail(test))) &&
        bnd.contains_key(head(tail(test)))) {
        map_put(bnd, head(tail(test)), 1)
    } else {
        bnd
    }
}

/// Queues let/let* initializer expressions and propagates bounded key sizes into the body scope.
pub fn xal_pure_push_let_loop(binds: Val, eval_bnd: Val, body_bnd: Val, seq_p: Val, rvals: Val) -> Val {
    if binds.is_none() {
        cons(rvals, body_bnd)
    } else {
        let b = head(binds);
        let vsym = xal_let_lhs_sym(head(b));
        let rvals1 = cons(cons(head(tail(b)), eval_bnd), rvals);
        let size = xal_key_size(head(tail(b)), eval_bnd, 64);
        let body_bnd1 = if (symbolp(vsym) && (!vsym.is_none()) && (!(al_eq(vsym, true)))) {
            map_put(body_bnd, vsym, (if al_truthy(&(size)) { size } else { true }))
        } else {
            body_bnd
        };
        xal_pure_push_let_loop(tail(binds), (if al_truthy(&(seq_p)) { body_bnd1 } else { eval_bnd }), body_bnd1, seq_p, rvals1)
    }
}

/// Schedules let/let*/par-let initializers and body forms in evaluation order for the purity verifier.
pub fn xal_pure_push_let(binds: Val, body: Val, bnd: Val, seq_p: Val, rem: Val) -> Val {
    let lr = xal_pure_push_let_loop(binds, bnd, bnd, seq_p, None);
    let rvals = head(lr);
    let body_bnd = tail(lr);
    let stk1 = xal_pure_push(reverse(body), body_bnd, rem);
    xal_rev_append(rvals, stk1)
}

/// Pushes reversed cond clauses onto the purity stack so clauses are checked left-to-right.
pub fn xal_pure_push_cond_clauses_rev(rclauses: Val, bnd: Val, stk: Val) -> Val {
    if rclauses.is_none() {
        stk
    } else {
        let cl = head(rclauses);
        xal_pure_push_cond_clauses_rev(tail(rclauses), bnd, (if pairp(cl) { xal_pure_push(reverse(cl), bnd, stk) } else { stk }))
    }
}

/// Pushes reversed case clause bodies onto the purity stack without treating key datums as expressions.
pub fn xal_pure_push_case_clauses_rev(rclauses: Val, bnd: Val, stk: Val) -> Val {
    if rclauses.is_none() {
        stk
    } else {
        let cl = head(rclauses);
        xal_pure_push_case_clauses_rev(tail(rclauses), bnd, (if (pairp(cl) && pairp(tail(cl))) { xal_pure_push(reverse(tail(cl)), bnd, stk) } else { stk }))
    }
}

/// Validates reversed match arms and queues each arm's :when guard and body under its pattern bindings.
pub fn xal_pure_push_match_clauses_rev(rclauses: Val, bnd: Val, vmap: Val, stk: Val) -> Val {
    if rclauses.is_none() {
        cons(true, stk)
    } else {
        let sr = xal_split_match_clause(head(rclauses));
        if (al_at(sr, 0)).is_none() {
            cons(None, None)
        } else {
            let arm_bnd = xal_pure_add_pat_vars(al_at(sr, 1), bnd, vmap);
            let stk1 = xal_pure_push(reverse(al_at(sr, 4)), arm_bnd, stk);
            let stk2 = (if al_truthy(&(al_at(sr, 2))) { cons(cons(al_at(sr, 3), arm_bnd), stk1) } else { stk1 });
            xal_pure_push_match_clauses_rev(tail(rclauses), bnd, vmap, stk2)
        }
    }
}

/// Check lambda applications and special call heads before inspecting the argument worklist.
// local
fn xal_check_pure_call_head(hd: Val, expr: Val, bnd: Val, rem: Val, ctx: Val, allowed: Val, effects: Val, vmap: Val, tmap: Val, epset: Val) -> Val {
    if (pairp(hd) && al_eq(head(hd), sym("lambda"))) {
        let li = xal_parse_lambda_form(hd);
        if li.is_none() {
            cons(None, concat("purity violation in ", ctx, ": malformed or invalid lambda application"))
        } else if al_truthy(&(al_at(li, 5))) {
            if ((!((al_at(li, 7)).is_none())) &&
                (!(al_truthy(&(xal_rest_list_type_p(al_at(li, 7), tmap, epset)))))) {
                cons(None, concat("Type error: invalid &rest parameter type in lambda in ", ctx))
            } else {
                cons(
                    None,
                    concat("Lean verify error: variadic &rest parameter in lambda in ", ctx, " is unsupported in pure Lean extraction")
                )
            }
        } else if (al_truthy(&(xal_proper_list_p(tail(expr)))) &&
            (xal_proper_list_len(tail(expr)) == xal_proper_list_len(al_at(li, 0))) &&
            al_truthy(&(xal_check_opt_types_valid_eff_p(al_at(li, 1), tmap, epset, None, true))) &&
            al_truthy(&(xal_opt_types_pure_ok_p(al_at(li, 1)))) &&
            al_truthy(&(xal_opt_types_aval_guard_supported_p(al_at(li, 1)))) &&
            ((al_at(li, 2)).is_none() ||
                (al_truthy(&(xal_type_expr_p_with_eff(al_at(li, 3), tmap, epset, None, true))) &&
                    al_truthy(&(xal_type_pure_ok_p(al_at(li, 3)))) &&
                    al_truthy(&(xal_aval_guard_supported_p(al_at(li, 3))))))) {
            let body_bnd = xal_pure_add_syms(al_at(li, 0), bnd);
            let stk1 = xal_pure_push(reverse(al_at(li, 4)), body_bnd, rem);
            let stk2 = xal_pure_push(reverse(tail(expr)), bnd, stk1);
            xal_check_expr_pure_loop(stk2, ctx, allowed, effects, vmap, tmap, epset)
        } else {
            cons(None, concat("purity violation in ", ctx, ": malformed or invalid lambda application"))
        }
    } else if (!symbolp(hd)) {
        cons(None, concat("purity violation in ", ctx, ": non-symbol call head"))
    } else if (al_eq(hd, sym("quote")) || al_eq(hd, sym("__xa_vec_lit"))) {
        xal_check_expr_pure_loop(rem, ctx, allowed, effects, vmap, tmap, epset)
    } else if al_truthy(&(xal_impure_op_p(hd))) {
        cons(
            None,
            concat("purity violation in ", ctx, ": forbidden impure form (", hd.to_string(), " ...)")
        )
    } else if al_eq(hd, sym("lambda")) {
        let li = xal_parse_lambda_form(expr);
        if li.is_none() {
            cons(None, concat("purity violation in ", ctx, ": malformed or invalid lambda form"))
        } else if al_truthy(&(al_at(li, 5))) {
            if ((!((al_at(li, 7)).is_none())) &&
                (!(al_truthy(&(xal_rest_list_type_p(al_at(li, 7), tmap, epset)))))) {
                cons(None, concat("Type error: invalid &rest parameter type in lambda in ", ctx))
            } else {
                cons(
                    None,
                    concat("Lean verify error: variadic &rest parameter in lambda in ", ctx, " is unsupported in pure Lean extraction")
                )
            }
        } else if (al_truthy(&(xal_check_opt_types_valid_eff_p(al_at(li, 1), tmap, epset, None, true))) &&
            al_truthy(&(xal_opt_types_pure_ok_p(al_at(li, 1)))) &&
            al_truthy(&(xal_opt_types_aval_guard_supported_p(al_at(li, 1)))) &&
            ((al_at(li, 2)).is_none() ||
                (al_truthy(&(xal_type_expr_p_with_eff(al_at(li, 3), tmap, epset, None, true))) &&
                    al_truthy(&(xal_type_pure_ok_p(al_at(li, 3)))) &&
                    al_truthy(&(xal_aval_guard_supported_p(al_at(li, 3))))))) {
            let body_bnd = xal_pure_add_syms(al_at(li, 0), bnd);
            let stk1 = xal_pure_push(reverse(al_at(li, 4)), body_bnd, rem);
            xal_check_expr_pure_loop(stk1, ctx, allowed, effects, vmap, tmap, epset)
        } else {
            cons(None, concat("purity violation in ", ctx, ": malformed or invalid lambda form"))
        }
    } else {
        xal_check_pure_call_forms(hd, expr, bnd, rem, ctx, allowed, effects, vmap, tmap, epset)
    }
}

/// Validate structured forms and extend the worklist with their scoped subexpressions.
// local
fn xal_check_pure_call_forms(hd: Val, expr: Val, bnd: Val, rem: Val, ctx: Val, allowed: Val, effects: Val, vmap: Val, tmap: Val, epset: Val) -> Val {
    if (al_eq(hd, sym("if")) && (xal_proper_list_len(expr) == 4)) {
        let test = head(tail(expr));
        xal_check_expr_pure_loop(cons(
            cons(test, bnd),
            cons(cons(nth(2, expr), xal_key_refine_then(test, bnd)), cons(cons(nth(3, expr), bnd), rem))
        ), ctx, allowed, effects, vmap, tmap, epset)
    } else if (al_eq(hd, sym("map")) &&
        (bnd.contains_key(sym("make-map")) ||
            bnd.contains_key(sym("map-put")) ||
            ((!effects.is_none()) && effects.contains_key(sym("make-map"))) ||
            ((!effects.is_none()) && effects.contains_key(sym("map-put"))))) {
        cons(None, concat("Lean verify error: shadowed map constructor in ", ctx))
    } else if (!(al_truthy(&(xal_verified_keys_p(expr, bnd))))) {
        cons(
            None,
            concat("Lean verify error: unbounded or identity-sensitive key in ", ctx, " (", hd.to_string(), ")")
        )
    } else if (al_eq(hd, sym("let")) || al_eq(hd, sym("par-let")) || al_eq(hd, sym("let*"))) {
        if (al_truthy(&(xal_proper_list_p(expr))) &&
            (xal_proper_list_len(expr) >= 3) &&
            al_truthy(&(xal_valid_let_binds_eff_p(head(tail(expr)), tmap, epset))) &&
            (al_eq(hd, sym("let*")) ||
                al_truthy(&(xal_let_binds_no_dup_p(head(tail(expr)), HashMap::new()))))) {
            xal_check_expr_pure_loop(xal_pure_push_let(head(tail(expr)), tail(tail(expr)), bnd, al_eq(hd, sym("let*")), rem), ctx, allowed, effects, vmap, tmap, epset)
        } else {
            cons(
                None,
                concat("purity violation in ", ctx, ": malformed or duplicate ", hd.to_string(), " bindings")
            )
        }
    } else if (al_eq(hd, sym("mv-let")) || al_eq(hd, sym("bind"))) {
        if (al_truthy(&(xal_proper_list_p(expr))) &&
            (xal_proper_list_len(expr) >= 4) &&
            al_truthy(&(xal_proper_list_p(head(tail(expr))))) &&
            al_truthy(&(xal_valid_mv_binders_p(head(tail(expr)), tmap, epset, HashMap::new())))) {
            let prod = nth(2, expr);
            let body_bnd = xal_pure_add_syms(xal_mv_binder_syms(head(tail(expr)), None), bnd);
            let stk1 = xal_pure_push(reverse(tail(tail(tail(expr)))), body_bnd, rem);
            let stk2 = if (pairp(prod) &&
                    al_truthy(&(xaln_tag_p(prod, sym("values")))) &&
                    al_truthy(&(xal_proper_list_p(prod)))) {
                xal_pure_push(reverse(tail(prod)), bnd, stk1)
            } else {
                cons(cons(prod, bnd), stk1)
            };
            xal_check_expr_pure_loop(stk2, ctx, allowed, effects, vmap, tmap, epset)
        } else {
            cons(None, concat("purity violation in ", ctx, ": malformed ", hd.to_string(), " form"))
        }
    } else if (al_eq(hd, sym("values")) && (!(xal_proper_list_len(tail(expr)) == 1))) {
        cons(
            None,
            concat("unsupported in verified model in ", ctx, ": (values ...) with ", xal_proper_list_len(tail(expr)).to_string(), " value(s) is only modelled as the direct producer of bind/mv-let (the runtime returns only the first value in every other context)")
        )
    } else if al_eq(hd, sym("cond")) {
        if (al_truthy(&(xal_proper_list_p(expr))) && al_truthy(&(xal_valid_clauses_p(tail(expr))))) {
            xal_check_expr_pure_loop(xal_pure_push_cond_clauses_rev(reverse(tail(expr)), bnd, rem), ctx, allowed, effects, vmap, tmap, epset)
        } else {
            cons(None, concat("purity violation in ", ctx, ": malformed cond clauses"))
        }
    } else if (al_eq(hd, sym("case")) &&
        al_truthy(&(xal_proper_list_p(expr))) &&
        al_truthy(&(xal_case_bare_vec_key_p(tail(expr))))) {
        cons(
            None,
            concat("Lean verify error: bare vector case key in ", ctx, " (the compiler reads #(a ...) as the key list (__xa_vec_lit a ...), so it matches each element", " and the symbol __xa_vec_lit, never the vector; write ((#(a ...)) ...) to match the vector)")
        )
    } else if al_eq(hd, sym("case")) {
        if (al_truthy(&(xal_proper_list_p(expr))) &&
            (xal_proper_list_len(expr) >= 2) &&
            al_truthy(&(xal_valid_case_clauses_p(tail(tail(expr)), None)))) {
            let scrut = head(tail(expr));
            let stk1 = xal_pure_push_case_clauses_rev(reverse(tail(tail(expr))), bnd, rem);
            xal_check_expr_pure_loop(cons(cons(scrut, bnd), stk1), ctx, allowed, effects, vmap, tmap, epset)
        } else {
            cons(None, concat("purity violation in ", ctx, ": malformed case form"))
        }
    } else if al_eq(hd, sym("match")) {
        if (al_truthy(&(xal_proper_list_p(expr))) &&
            (xal_proper_list_len(expr) >= 2) &&
            al_truthy(&(xal_proper_list_p(tail(tail(expr)))))) {
            let scrut = head(tail(expr));
            let mr = xal_pure_push_match_clauses_rev(reverse(tail(tail(expr))), bnd, vmap, rem);
            if head(mr).is_none() {
                cons(
                    None,
                    concat("purity violation in ", ctx, ": malformed match clause (check :when guard and body)")
                )
            } else {
                xal_check_expr_pure_loop(cons(cons(scrut, bnd), tail(mr)), ctx, allowed, effects, vmap, tmap, epset)
            }
        } else {
            cons(None, concat("purity violation in ", ctx, ": malformed match form"))
        }
    } else {
        xal_check_pure_regular_call(hd, expr, bnd, rem, ctx, allowed, effects, vmap, tmap, epset)
    }
}

/// Reject unmodelled or effectful calls and enqueue arguments of recognized calls.
// local
fn xal_check_pure_regular_call(hd: Val, expr: Val, bnd: Val, rem: Val, ctx: Val, allowed: Val, effects: Val, vmap: Val, tmap: Val, epset: Val) -> Val {
    if ((!effects.is_none()) && effects.contains_key(hd)) {
        cons(
            None,
            concat("purity violation in ", ctx, ": pure code cannot call effectful function ", hd.to_string(), " (", effects.get(hd), ")")
        )
    } else if (al_truthy(&(xal_unmodeled_bytes_p(hd))) && (!bnd.contains_key(hd))) {
        cons(None, concat("No Lean model for native primitive ", hd.to_string(), " in ", ctx))
    } else if (al_eq(hd, sym("ffi-callback")) && (!bnd.contains_key(hd))) {
        cons(
            None,
            concat("purity violation in ", ctx, ": ffi-callback is an opaque !ffi effect (static C callback address) with no Lean 4 model; annotate the function !ffi")
        )
    } else if (al_truthy(&(xal_proper_list_p(tail(expr)))) &&
        al_truthy(&(xal_pure_builtin_p(hd))) &&
        (!bnd.contains_key(hd)) &&
        (!((!allowed.is_none()) && allowed.contains_key(hd))) &&
        al_truthy(&(xal_builtin_arity_problem(hd, tail(expr))))) {
        cons(None, xal_builtin_arity_problem(hd, tail(expr)))
    } else if (al_truthy(&(xal_pure_special_p(hd))) ||
        al_truthy(&(xal_pure_builtin_p(hd))) ||
        al_truthy(&(xal_t18_contract_head_p(hd))) ||
        al_truthy(&(xal_t18a_expr_head_p(hd))) ||
        ((!allowed.is_none()) && allowed.contains_key(hd))) {
        if al_truthy(&(xal_proper_list_p(tail(expr)))) {
            xal_check_expr_pure_loop(xal_pure_push(reverse(tail(expr)), bnd, rem), ctx, allowed, effects, vmap, tmap, epset)
        } else {
            cons(None, concat("purity violation in ", ctx, ": improper call form (", hd.to_string(), " ...)"))
        }
    } else {
        cons(
            None,
            concat("purity violation in ", ctx, ": disallowed or unmodeled op (", hd.to_string(), " ...)")
        )
    }
}

/// Tail-recursive static purity, arity, key-safety, and model-coverage verifier over an expression worklist.
pub fn xal_check_expr_pure_loop(stk: Val, ctx: Val, allowed: Val, effects: Val, vmap: Val, tmap: Val, epset: Val) -> Val {
    if stk.is_none() {
        cons(true, None)
    } else {
        let item = head(stk);
        let expr = head(item);
        let bnd = tail(item);
        let rem = tail(stk);
        if vecp(expr) {
            xal_check_expr_pure_loop(rem, ctx, allowed, effects, vmap, tmap, epset)
        } else if (!pairp(expr)) {
            if ((!symbolp(expr)) || expr.is_none() || al_eq(expr, true) || bnd.contains_key(expr)) {
                xal_check_expr_pure_loop(rem, ctx, allowed, effects, vmap, tmap, epset)
            } else if ((!vmap.is_none()) && vmap.contains_key(expr) && (al_at(vmap.get(expr), 2)).is_none()) {
                cons(
                    None,
                    concat("Lean verify error: bare nullary constructor ", expr.to_string(), " is a function value at runtime (write (", expr.to_string(), ") to construct it)")
                )
            } else if (al_truthy(&(xal_impure_op_p(expr))) || ((!effects.is_none()) && effects.contains_key(expr))) {
                cons(
                    None,
                    concat("Lean verify error: effectful op/function cannot be used as value: ", expr.to_string())
                )
            } else if al_truthy(&(xal_pure_special_p(expr))) {
                cons(None, concat("Lean verify error: special form cannot be used as value: ", expr.to_string()))
            } else if al_truthy(&(xal_unmodeled_bytes_p(expr))) {
                cons(None, concat("No Lean model for native primitive ", expr.to_string(), " in ", ctx))
            } else if ((((!allowed.is_none()) && allowed.contains_key(expr)) || al_truthy(&(xal_pure_builtin_p(expr)))) &&
                (!((!vmap.is_none()) && vmap.contains_key(expr) && (al_at(vmap.get(expr), 2)).is_none()))) {
                cons(
                    None,
                    concat("Lean verify error: first-class function value is unsupported: ", expr.to_string())
                )
            } else if al_truthy(&(xal_known_type_sym_p(expr))) {
                cons(
                    None,
                    concat("Lean verify error: unbound variable ", expr.to_string(), " in ", ctx, " (a type name used as a value, e.g. a return type written after the parameter list; the compiler rejects it with Unbound variable)")
                )
            } else {
                xal_check_expr_pure_loop(rem, ctx, allowed, effects, vmap, tmap, epset)
            }
        } else {
            let hd = head(expr);
            xal_check_pure_call_head(hd, expr, bnd, rem, ctx, allowed, effects, vmap, tmap, epset)
        }
    }
}

/// Lists collection type names that permit Alien's linear-ownership '!' prefix (e.g. !map, !vec).
pub fn xal_bang_base_p(s: Val) -> Val {
    (
        (s == "vec") ||
        (
            (s == "map") ||
            (
                (s == "i64-vec") ||
                (
                    (s == "f64-vec") ||
                    ((s == "f32-vec") || ((s == "i32-vec") || ((s == "u8-vec") || (s == "strbuf"))))
                )
            )
        )
    )
}

/// Recognizes packed numeric vector base type names supporting length-indexed `(T N)` syntax.
// local
fn xal_packed_vec_base_p(s: String) -> bool {
    (
        (s == "i64-vec") ||
        ((s == "i32-vec") || ((s == "u8-vec") || ((s == "f64-vec") || (s == "f32-vec"))))
    )
}

/// Validates a length-indexed vector bound: exact non-negative integer literal <= 1048576.
// local
fn xal_vec_len_lit_p(n: Val) -> bool {
    if numberp(n) {
        if (!f64p(n)) {
            (if al_truthy(&(xal_is_int_str(n.to_string()))) { ((n >= 0) && (n <= 1048576)) } else { None })
        } else {
            None
        }
    } else {
        None
    }
}

/// Returns the exact length literal of a length-indexed packed numeric vector type, or nil otherwise.
// local
fn xal_packed_vec_type_len(ty: Val) -> Val {
    if (pairp(ty) &&
        al_truthy(&(xal_proper_list_p(ty))) &&
        (xal_proper_list_len(ty) == 2) &&
        symbolp(head(ty)) &&
        (!head(ty).is_none()) &&
        (!(al_eq(head(ty), true))) &&
        al_truthy(&(xal_packed_vec_base_p(xal_unbang_type_str(head(ty))))) &&
        al_truthy(&(xal_vec_len_lit_p(head(tail(ty)))))) {
        head(tail(ty))
    } else {
        None
    }
}

/// Returns the exact length literal of any length-indexed vector type (`(vec T N)` or packed), or nil otherwise.
// local
fn xal_vec_type_len(ty: Val) -> Val {
    if (pairp(ty) &&
        al_truthy(&(xal_proper_list_p(ty))) &&
        (xal_proper_list_len(ty) == 3) &&
        symbolp(head(ty)) &&
        (!head(ty).is_none()) &&
        (!(al_eq(head(ty), true))) &&
        (xal_unbang_type_str(head(ty)) == "vec") &&
        al_truthy(&(xal_vec_len_lit_p(nth(2, ty))))) {
        nth(2, ty)
    } else {
        xal_packed_vec_type_len(ty)
    }
}

/// Lowercases a type name and strips a valid leading linear-ownership '!' sigil.
pub fn xal_unbang_type_str(sym_2: Val) -> Val {
    let s = string_downcase((if symbolp(sym_2) { sym_2.to_string() } else { sym_2 }));
    if ((s.len() > 1) && (al_at(s, 0) == 33)) {
        let base = (&s[1..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        if al_truthy(&(xal_bang_base_p(base))) {
            base
        } else {
            s
        }
    } else {
        s
    }
}

/// Recognizes built-in Alien type keywords (scalars, vectors, maps, lists, pairs, pids, futures).
pub fn xal_known_type_sym_p(sym_2: Val) -> Val {
    if (!symbolp(sym_2)) {
        None
    } else {
        let s = xal_unbang_type_str(sym_2);
        if (s == "i64") {
            true
        } else {
            if (s == "int") {
                true
            } else {
                if (s == "integer") {
                    true
                } else {
                    if (s == "fixnum") {
                        true
                    } else {
                        if (s == "num") {
                            true
                        } else {
                            if (s == "number") {
                                true
                            } else {
                                if (s == "f64") {
                                    true
                                } else {
                                    if (s == "float") {
                                        true
                                    } else {
                                        if (s == "bool") {
                                            true
                                        } else {
                                            if (s == "boolean") {
                                                true
                                            } else {
                                                if (s == "str") {
                                                    true
                                                } else {
                                                    if (s == "string") {
                                                        true
                                                    } else {
                                                        if (s == "sym") {
                                                            true
                                                        } else {
                                                            if (s == "symbol") {
                                                                true
                                                            } else {
                                                                if (s == "slice") {
                                                                    true
                                                                } else {
                                                                    if (s == "f64-vec") {
                                                                        true
                                                                    } else {
                                                                        if (s == "i64-vec") {
                                                                            true
                                                                        } else {
                                                                            if (s == "f32-vec") {
                                                                                true
                                                                            } else {
                                                                                if (s == "i32-vec") {
                                                                                    true
                                                                                } else {
                                                                                    if (s == "u8-vec") {
                                                                                        true
                                                                                    } else {
                                                                                        if (s == "vec") {
                                                                                            true
                                                                                        } else {
                                                                                            if (s == "vector") {
                                                                                                true
                                                                                            } else {
                                                                                                if (s == "pvec") {
                                                                                                    true
                                                                                                } else {
                                                                                                    if (s == "map") {
                                                                                                        true
                                                                                                    } else {
                                                                                                        if (s == "pid") {
                                                                                                            true
                                                                                                        } else {
                                                                                                            if (s == "any") {
                                                                                                                true
                                                                                                            } else {
                                                                                                                if (s == "val") {
                                                                                                                    true
                                                                                                                } else {
                                                                                                                    if (s == "strbuf") {
                                                                                                                        true
                                                                                                                    } else {
                                                                                                                        if (s == "list") {
                                                                                                                            true
                                                                                                                        } else {
                                                                                                                            if (s == "pair") {
                                                                                                                                true
                                                                                                                            } else {
                                                                                                                                if (s == "fn") {
                                                                                                                                    true
                                                                                                                                } else {
                                                                                                                                    if (s == "function") {
                                                                                                                                        true
                                                                                                                                    } else {
                                                                                                                                        (if (s == "future") { true } else { xal_t15_rec_sym_ok_p(s) })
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

/// Typed runtime guards of the AVal model (see the SOUNDNESS POLICY): AOT enforces runtime parameter, return,
/// and struct/data constructor field guards across i64 (61-bit fixnum, 64-bit for raw all-i64 structs), nullable
/// `(? T)`, length-only `(tuple ...)`, `pvec`, primitives, structs, and ADTs.
/// Tests whether a type annotation denotes a 61-bit fixnum-checked integer (Wave-T11: `i64`/`fixnum` only, never
/// the exact arbitrary-precision `int`, which carries no fix61 range).
pub fn xal_i64_type_p(ty: Val) -> Val {
    if (ty.is_none() || (!symbolp(ty))) {
        None
    } else {
        let s = xal_unbang_type_str(ty);
        ((s == "i64") || (s == "fixnum"))
    }
}

/// Tests whether a type annotation denotes the exact arbitrary-precision integer type `int` (alias `integer`).
pub fn xal_int_exact_type_p(ty: Val) -> Val {
    if (ty.is_none() || (!symbolp(ty))) {
        None
    } else {
        let s = xal_unbang_type_str(ty);
        ((s == "int") || (s == "integer"))
    }
}

/// Tests whether a type annotation denotes the numeric union `num` (alias `number`), which widens i64, int and f64.
pub fn xal_num_type_p(ty: Val) -> Val {
    if (ty.is_none() || (!symbolp(ty))) {
        None
    } else {
        let s = xal_unbang_type_str(ty);
        ((s == "num") || (s == "number"))
    }
}

/// Tests whether a type annotation denotes an IEEE-754 float (f64 or float).
pub fn xal_f64_type_p(ty: Val) -> Val {
    if (ty.is_none() || (!symbolp(ty))) {
        None
    } else {
        let s = xal_unbang_type_str(ty);
        ((s == "f64") || (s == "float"))
    }
}

/// Detects all-i64 field type lists used for raw-i64 struct detection.
pub fn xal_all_i64_types_p(ftypes: Vec<Val>) -> bool {
    xal_list_all_p((|ty| {
        xal_i64_type_p(ty)
    }), ftypes)
}

/// Detects whether a struct declaration qualifies for AOT's unboxed raw-i64 layout (non-generic, 1..6 i64 fields).
pub fn xal_struct_raw_i64_p(srec: Val) -> Val {
    let ftypes = al_at(srec, 2);
    let has_t = al_at(srec, 3);
    let tparams = al_at(srec, 4);
    let eparams = (if (srec.len() >= 6) { al_at(srec, 5) } else { None });
    if al_truthy(&(has_t)) {
        if tparams.is_none() {
            if eparams.is_none() {
                if pairp(ftypes) {
                    (if (xal_proper_list_len(ftypes) <= 6) { xal_all_i64_types_p(ftypes) } else { None })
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

/// Detects whether a struct declaration qualifies for AOT's unboxed raw-f64 layout (non-generic, 1..6 f64 fields).
pub fn xal_struct_raw_f64_p(srec: Val) -> Val {
    let ftypes = al_at(srec, 2);
    let has_t = al_at(srec, 3);
    let tparams = al_at(srec, 4);
    let eparams = (if (srec.len() >= 6) { al_at(srec, 5) } else { None });
    if al_truthy(&(has_t)) {
        if tparams.is_none() {
            if eparams.is_none() {
                if pairp(ftypes) {
                    if (xal_proper_list_len(ftypes) <= 6) {
                        xal_list_all_p((|ty| {
                            xal_f64_type_p(ty)
                        }), ftypes)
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

/// Emits the Lean `AVal -> Bool` runtime type-guard predicate matching AOT's subtag check for struct `sn` (152/120/104).
pub fn xal_struct_guard_pred(sn: Val, srec: Val) -> Val {
    if al_truthy(&(xal_t21a_nt_srec_p(srec))) {
        xal_t21a_nt_guard_pred(srec)
    } else {
        let tag = xal_lean_str(concat("__struct_", sn.to_string()));
        let nf = (xal_proper_list_len(al_at(srec, 1))).to_string();
        if al_truthy(&(xal_struct_raw_i64_p(srec))) {
            concat("(aIsRawStruct 0 ", tag, " ", nf, ")")
        } else if al_truthy(&(xal_struct_raw_f64_p(srec))) {
            concat("(aIsRawStruct 1 ", tag, " ", nf, ")")
        } else {
            concat("(aIsBoxedStruct ", tag, " ", nf, ")")
        }
    }
}

/// Strips one or more leading `(? ...)` nullable wrappers, returning `(cons is-opt inner-type)`.
pub fn xal_unwrap_opt_type(ty: Val, is_opt: Val) -> Val {
    if (pairp(ty) &&
        al_truthy(&(xal_proper_list_p(ty))) &&
        symbolp(head(ty)) &&
        (xal_unbang_type_str(head(ty)) == "?") &&
        pairp(tail(ty)) &&
        tail(tail(ty)).is_none()) {
        xal_unwrap_opt_type(head(tail(ty)), true)
    } else {
        cons(is_opt, ty)
    }
}

/// Unwraps `(struct Name)` to `Name` only when `Name` is a declared struct or ADT in `tenv`.
pub fn xal_unwrap_struct_type(ty: Val, tenv: Val) -> Val {
    if (pairp(ty) &&
        al_truthy(&(xal_proper_list_p(ty))) &&
        symbolp(head(ty)) &&
        (xal_unbang_type_str(head(ty)) == "struct") &&
        pairp(tail(ty)) &&
        tail(tail(ty)).is_none() &&
        symbolp(head(tail(ty))) &&
        al_truthy(&({
            let nm = head(tail(ty));
            let smap = xal_tenv_smap(tenv);
            let dmap = xal_tenv_dmap(tenv);
            (((!smap.is_none()) && smap.contains_key(nm)) || ((!dmap.is_none()) && dmap.contains_key(nm)))
        }))) {
        head(tail(ty))
    } else {
        ty
    }
}

/// Wraps an emitted AVal function body with AOT-faithful parameter and return runtime type guards.
pub fn xal_fn_i64_guard(d: Val, bstr: Val, tenv: Val) -> Val {
    let pnames = xal_list_map((|p| {
        xal_lean_var(p)
    }), al_at(d, 1));
    let rbody = xal_aval_wrap_ret_guard_def(al_at(d, 4), bstr, tenv);
    xal_aval_wrap_params_guards(pnames, al_at(d, 3), rbody, tenv, None)
}

/// Wraps a constructor or struct body expression with AOT-faithful runtime field type guards.
pub fn xal_field_conds(ftypes: Val, names: Val, body: Val, tenv: Val, allow_big: Val) -> Val {
    xal_aval_wrap_params_guards(names, ftypes, body, tenv, allow_big)
}

/// data-constructor application: bind the already-emitted arguments so the guard and the value share one evaluation.
pub fn xal_data_ctor_wrap(tag: String, ftypes: Vec<Val>, es: XalStrList, tenv: Val) -> String {
    let names = xal_data_ctor_names(xal_proper_list_len(es), 1, None);
    let elems = cons(concat("AVal.err ", xal_lean_str(tag)), names);
    let vecs = concat("(AVal.vec [", xal_join(elems, ", "), "])");
    let inner = xal_field_conds(ftypes, names, vecs, tenv, None);
    concat("(", xal_data_ctor_lets(names, es), inner, ")")
}

/// Generates temporary Lean let-binder names (__xg1, __xg2, ...) to evaluate constructor args once.
pub fn xal_data_ctor_names(n: i64, i: i64, acc: XalStrList) -> XalStrList {
    if (i > n) {
        reverse(acc)
    } else {
        xal_data_ctor_names(n, al_wrap((i + 1)), cons(concat("__xg", i.to_string()), acc))
    }
}

/// Formats chained Lean `let __xgN := expr;` bindings preceding a guarded data constructor vector.
pub fn xal_data_ctor_lets(names: XalStrList, es: XalStrList) -> String {
    if names.is_none() {
        ""
    } else {
        concat("let ", head(names), " := ", head(es), "; ", xal_data_ctor_lets(tail(names), tail(es)))
    }
}

/// Tail-recursively parses bare, typed (x ty), refined (x ty pred), and optional trailing `&rest` parameter declarations.
pub fn xal_parse_param_list_loop(ps: Val, allow_rest: Val, names: Val, types: Val, has_t: Val, preqs: Val) -> Val {
    if ps.is_none() {
        cons(true, vec![reverse(names), reverse(types), has_t, reverse(preqs), None, None, None])
    } else if (!pairp(ps)) {
        cons(None, None)
    } else {
        let p = head(ps);
        if al_truthy(&(xal_rest_sym_p(p))) {
            if (al_truthy(&(allow_rest)) && pairp(tail(ps)) && tail(tail(ps)).is_none()) {
                let rp = head(tail(ps));
                if (symbolp(rp) && (!rp.is_none()) && (!(al_eq(rp, true))) && (!al_truthy(&(xal_rest_sym_p(rp))))) {
                    cons(true, vec![reverse(names), reverse(types), has_t, reverse(preqs), true, rp, None])
                } else if (pairp(rp) &&
                    al_truthy(&(xal_proper_list_p(rp))) &&
                    (xal_proper_list_len(rp) == 2) &&
                    symbolp(head(rp)) &&
                    (!head(rp).is_none()) &&
                    (!(al_eq(head(rp), true))) &&
                    (!al_truthy(&(xal_rest_sym_p(head(rp))))) &&
                    (!head(tail(rp)).is_none()) &&
                    (!(al_eq(head(tail(rp)), true))) &&
                    (!(al_eq(head(tail(rp)), sym("_"))))) {
                    cons(
                        true,
                        vec![reverse(names), reverse(types), true, reverse(preqs), true, head(rp), head(tail(rp))]
                    )
                } else {
                    cons(None, None)
                }
            } else {
                cons(None, None)
            }
        } else if symbolp(p) {
            xal_parse_param_list_loop(tail(ps), allow_rest, cons(p, names), cons(None, types), has_t, preqs)
        } else if (pairp(p) &&
            (xal_proper_list_len(p) == 2) &&
            symbolp(head(p)) &&
            (!head(p).is_none()) &&
            (!al_truthy(&(xal_rest_sym_p(head(p)))))) {
            xal_parse_param_list_loop(tail(ps), allow_rest, cons(head(p), names), cons(head(tail(p)), types), true, preqs)
        } else if (pairp(p) &&
            (xal_proper_list_len(p) == 3) &&
            symbolp(head(p)) &&
            (!head(p).is_none()) &&
            (!al_truthy(&(xal_rest_sym_p(head(p)))))) {
            xal_parse_param_list_loop(tail(ps), allow_rest, cons(head(p), names), cons(head(tail(p)), types), true, cons(nth(2, p), preqs))
        } else {
            cons(None, None)
        }
    }
}

/// Parses a parameter list with explicit control over whether a trailing `&rest` parameter is permitted.
pub fn xal_parse_param_list_with(ps: Val, allow_rest: Val) -> Val {
    xal_parse_param_list_loop(ps, allow_rest, None, None, None, None)
}

/// Parses a struct/variant field list (disallowing `&rest`) into names, type annotations, typed-flag, and preconditions.
pub fn xal_parse_param_list(ps: Val) -> Val {
    xal_parse_param_list_with(ps, None)
}

/// Recognizes the `->` return-type delimiter symbol in function headers.
pub fn xal_arrow_sym_p(x: Val) -> Val {
    (symbolp(x) && (x.to_string() == "->"))
}

/// Checks whether a form is a symbol starting with `!`, identifying capability annotations.
pub fn xal_sym_bang_p(x: Val) -> Val {
    if symbolp(x) {
        {
            let s = x.to_string();
            ((s.len() > 0) && (al_at(s, 0) == 33))
        }
    } else {
        None
    }
}

/// Validates a normalized capability name against Alien's supported effect capabilities.
pub fn xal_cap_name_valid_p(low: Val) -> Val {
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

/// Tests whether a symbol is a valid effect variable (`!e` where `e` is not a builtin cap, `pure`, or unique base).
pub fn xal_eff_var_sym_p(sym_2: Val) -> Val {
    if (!symbolp(sym_2)) {
        None
    } else {
        let raw = sym_2.to_string();
        if ((raw.len() < 2) || (!(al_at(raw, 0) == 33))) {
            None
        } else {
            let low = string_downcase((&raw[1..raw.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
            (
                (xal_last_slash_loop(low, 0, -1) < 0) &&
                (
                    (!(low == "pure")) &&
                    ((!al_truthy(&(xal_cap_name_valid_p(low)))) && (!al_truthy(&(xal_bang_base_p(low)))))
                )
            )
        }
    }
}

/// Tests whether an effect specifier contains any concrete impure capability (`!io`, `!fs`, ..., `!dyn`).
pub fn xal_eff_has_concrete_cap_p(eff: Val) -> Val {
    if eff.is_none() {
        None
    } else if symbolp(eff) {
        let raw = eff.to_string();
        if (raw.len() >= 2) {
            if (al_at(raw, 0) == 33) {
                xal_cap_name_valid_p(string_downcase((&raw[1..raw.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)))
            } else {
                None
            }
        } else {
            None
        }
    } else if pairp(eff) {
        al_or(xal_eff_has_concrete_cap_p(head(eff)), || xal_eff_has_concrete_cap_p(tail(eff)))
    } else {
        None
    }
}

/// Detects whether a type expression mentions `future` or `(future T)` anywhere (impure concurrency).
pub fn xal_type_has_future_p(ty: Val) -> Val {
    if ty.is_none() {
        None
    } else if symbolp(ty) {
        (xal_unbang_type_str(ty) == "future")
    } else if pairp(ty) {
        al_or(xal_type_has_future_p(head(ty)), || xal_type_has_future_p(tail(ty)))
    } else {
        None
    }
}

/// Detects whether a type expression contains any 3-arg `(fn (...) R eff)` with a concrete impure capability.
pub fn xal_type_has_impure_fn_p(ty: Val) -> Val {
    if (ty.is_none() || (!pairp(ty))) {
        None
    } else if (al_truthy(&(xal_proper_list_p(ty))) &&
        symbolp(head(ty)) &&
        al_truthy(&({
            let s = xal_unbang_type_str(head(ty));
            ((s == "fn") || (s == "function"))
        })) &&
        (xal_proper_list_len(tail(ty)) == 3)) {
        al_or(
            xal_eff_has_concrete_cap_p(nth(3, ty)),
            || al_or(xal_type_has_impure_fn_p(nth(1, ty)), || xal_type_has_impure_fn_p(nth(2, ty)))
        )
    } else {
        al_or(xal_type_has_impure_fn_p(head(ty)), || xal_type_has_impure_fn_p(tail(ty)))
    }
}

/// Checks that a type expression is admissible in pure Lean extraction (no `future`, concrete impure `fn` caps, or impure effect instantiations).
pub fn xal_type_pure_ok_p(ty: Val) -> Val {
    (
        (!al_truthy(&(xal_type_has_future_p(ty)))) &&
        (
            (!al_truthy(&(xal_type_has_impure_fn_p(ty)))) &&
            (!al_truthy(&(xal_eff_has_concrete_cap_p(ty))))
        )
    )
}

/// Verifies pure-type admissibility across a list of optional type expressions (nil entries are untyped).
pub fn xal_opt_types_pure_ok_p(tys: Val) -> Val {
    if tys.is_none() {
        true
    } else if (head(tys).is_none() || al_truthy(&(xal_type_pure_ok_p(head(tys))))) {
        xal_opt_types_pure_ok_p(tail(tys))
    } else {
        None
    }
}

/// Verifies pure-type admissibility across all variant field types of a `data` declaration.
pub fn xal_variants_types_pure_ok_p(vs: Val) -> Val {
    if vs.is_none() {
        true
    } else if al_truthy(&(xal_opt_types_pure_ok_p(al_at(head(vs), 2)))) {
        xal_variants_types_pure_ok_p(tail(vs))
    } else {
        None
    }
}

/// Validates each capability or effect variable inside a parenthesized `(fn (...) R (!c1 !e))` effect list.
pub fn xal_fn_eff_list_valid_p(xs: Val, epset: Val, allow_any_eff: Val) -> Val {
    if xs.is_none() {
        true
    } else if (!pairp(xs)) {
        None
    } else {
        let el = head(xs);
        if (!symbolp(el)) {
            None
        } else {
            let raw = el.to_string();
            if ((raw.len() < 2) || (!(al_at(raw, 0) == 33))) {
                None
            } else {
                let low = string_downcase((&raw[1..raw.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
                if (al_truthy(&(xal_cap_name_valid_p(low))) ||
                    (al_truthy(&(xal_eff_var_sym_p(el))) &&
                        (al_truthy(&(allow_any_eff)) ||
                            ((!epset.is_none()) && epset.contains_key(string_downcase(raw)))))) {
                    xal_fn_eff_list_valid_p(tail(xs), epset, allow_any_eff)
                } else {
                    None
                }
            }
        }
    }
}

/// Validates the 3rd effect argument of `(fn (A ...) R eff)`: `()`, `!pure`, `!cap`, declared `!e`, or `(!c1 !e)`.
pub fn xal_fn_eff_spec_valid_with_p(eff: Val, epset: Val, allow_any_eff: Val) -> Val {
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
                    xal_cap_name_valid_p(low),
                    || if al_truthy(&(xal_eff_var_sym_p(eff))) {
                        if al_truthy(&(allow_any_eff)) {
                            allow_any_eff
                        } else {
                            ((!epset.is_none()) && epset.contains_key(string_downcase(raw)))
                        }
                    } else {
                        None
                    }
                )
            }
        }
    } else if (pairp(eff) && al_truthy(&(xal_proper_list_p(eff)))) {
        xal_fn_eff_list_valid_p(eff, epset, allow_any_eff)
    } else {
        None
    }
}

/// Validates a `(fn (...) R eff)` effect argument against the function's declared effect-variable set.
pub fn xal_fn_eff_spec_valid_p(eff: Val, epset: Val) -> Val {
    xal_fn_eff_spec_valid_with_p(eff, epset, None)
}

/// Checks syntactic validity of a `(fn (...) R eff)` effect argument before per-definition effect-scope binding.
pub fn xal_fn_eff_spec_shape_p(eff: Val) -> Val {
    xal_fn_eff_spec_valid_with_p(eff, None, true)
}

/// Tests whether a header token is a single `!cap` symbol or a `(!cap1 !cap2 ...)` capability list.
pub fn xal_cap_form_p(c0: Val) -> Val {
    al_or(xal_sym_bang_p(c0), || (if pairp(c0) { xal_sym_bang_p(head(c0)) } else { None }))
}

/// Parses one `!cap` or declared `!e` annotation on a `def` header, rejecting `!pure` and undeclared effect vars.
pub fn xal_parse_one_cap_with(sym_2: Val, epset: Val) -> Val {
    if (!symbolp(sym_2)) {
        cons(None, concat("Unknown capability annotation: ", sym_2.to_string()))
    } else {
        let raw = sym_2.to_string();
        if ((raw.len() < 2) || (!(al_at(raw, 0) == 33))) {
            cons(None, concat("Unknown capability annotation: ", raw))
        } else {
            let low = string_downcase((&raw[1..raw.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
            let full_low = string_downcase(raw);
            if (low == "pure") {
                cons(None, "Capability error: functions are pure by default; !pure is removed")
            } else if al_truthy(&(xal_cap_name_valid_p(low))) {
                cons(true, cons(sym("concrete"), low))
            } else if (al_truthy(&(xal_eff_var_sym_p(sym_2))) && (!epset.is_none()) && epset.contains_key(full_low)) {
                cons(true, cons(sym("evar"), full_low))
            } else if al_truthy(&(xal_eff_var_sym_p(sym_2))) {
                cons(None, concat("Capability error: undeclared effect variable ", raw))
            } else {
                cons(None, concat("Unknown capability annotation: ", raw))
            }
        }
    }
}

/// Validates every capability or effect variable in a parenthesized cap list, marking `'effect` if any concrete cap appears.
pub fn xal_parse_cap_list_loop_with(xs: Val, epset: Val, hasother: Val, has_concrete: Val, acc: Val) -> Val {
    if xs.is_none() {
        if hasother.is_none() {
            cons(None, "Unknown capability annotation: empty capability list")
        } else {
            cons(
                true,
                vec![
                    (if al_truthy(&(has_concrete)) { sym("effect") } else { sym("pure") }),
                    None,
                    bytes_concat(reverse(cons(")", acc)))
                ]
            )
        }
    } else if (!pairp(xs)) {
        cons(None, "Unknown capability annotation: invalid capability list")
    } else {
        xal_let_ok((pr(xal_parse_one_cap_with(head(xs), epset)))(), {
            let sep = (if tail(acc).is_none() { "" } else { " " });
            let nacc = cons(head(xs).to_string(), cons(sep, acc));
            let nc = (if al_truthy(&(has_concrete)) { has_concrete } else { al_eq(head(pr), sym("concrete")) });
            xal_parse_cap_list_loop_with(tail(xs), epset, true, nc, nacc)
        })
    }
}

/// Parses a `def` capability spec with declared effect variables, returning `(vec cap-mode cap-err cap-spec)`.
pub fn xal_parse_fn_cap_spec_with(c0: Val, epset: Val) -> Val {
    if symbolp(c0) {
        let pr = xal_parse_one_cap_with(c0, epset);
        if head(pr).is_none() {
            vec![sym("effect"), tail(pr), c0.to_string()]
        } else {
            vec![
                (if al_eq(head(tail(pr)), sym("concrete")) { sym("effect") } else { sym("pure") }),
                None,
                c0.to_string()
            ]
        }
    } else if (pairp(c0) && al_truthy(&(xal_proper_list_p(c0)))) {
        let res = xal_parse_cap_list_loop_with(c0, epset, None, None, vec!["("]);
        if head(res).is_none() {
            vec![sym("effect"), tail(res), ""]
        } else {
            tail(res)
        }
    } else {
        vec![sym("effect"), "Unknown capability annotation: invalid capability spec", ""]
    }
}

/// Returns `(vec cap-mode cap-err cap-spec)` for a `def` capability spec with no effect variables in scope.
pub fn xal_parse_fn_cap_spec(c0: Val) -> Val {
    xal_parse_fn_cap_spec_with(c0, None)
}

/// Validates that every element of a type-argument list is a well-formed Alien type expression under `epset`.
pub fn xal_type_expr_list_eff_p(xs: Val, tmap: Val, epset: Val, allow_bang: Val) -> Val {
    if xs.is_none() {
        true
    } else if (pairp(xs) && al_truthy(&(xal_type_expr_p_with_eff(head(xs), tmap, epset, allow_bang, true)))) {
        xal_type_expr_list_eff_p(tail(xs), tmap, epset, allow_bang)
    } else {
        None
    }
}

/// Validates union `(or T1 T2 ...)` members: forbids `!unique`, rejects all-nil unions, allows `nil` beside non-nil types.
pub fn xal_or_member_list_eff_p(xs: Val, tmap: Val, epset: Val, has_non_nil: Val, in_arg: Val) -> Val {
    if xs.is_none() {
        has_non_nil
    } else if (!pairp(xs)) {
        None
    } else if head(xs).is_none() {
        xal_or_member_list_eff_p(tail(xs), tmap, epset, has_non_nil, in_arg)
    } else if (!xal_t12_symlit_name(head(xs)).is_none()) {
        if in_arg.is_none() {
            xal_or_member_list_eff_p(tail(xs), tmap, epset, true, in_arg)
        } else {
            None
        }
    } else if al_truthy(&(xal_type_expr_p_with_eff(head(xs), tmap, epset, None, true))) {
        xal_or_member_list_eff_p(tail(xs), tmap, epset, true, in_arg)
    } else {
        None
    }
}

/// Converts a header's ordered parameter list into a `tmap` entry (`0` for arity-0, else `'type`/`'eff` kind list).
// local
fn xal_tmap_entry_from_params_loop(ps: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        xal_tmap_entry_from_params_loop(tail(ps), cons((if al_truthy(&(xal_eff_var_sym_p(head(ps)))) { sym("eff") } else { sym("type") }), acc))
    }
}

/// Encodes a type declaration's header parameter list as `0` or an ordered `'type`/`'eff` kind list.
// local
fn xal_tmap_entry_from_params(all_params: Val) -> Val {
    if all_params.is_none() {
        0
    } else {
        xal_tmap_entry_from_params_loop(all_params, None)
    }
}

/// Tests whether a `tmap` entry denotes an arity-0 type or bound type parameter.
// local
fn xal_tmap_entry_is_zero_p(ent: Val) -> Val {
    (numberp(ent) && (ent == 0))
}

/// Returns the total parameter arity of a `tmap` entry (`0` for arity-0, list length for generic, `-1` if absent).
// local
fn xal_tmap_entry_arity(ent: Val) -> Val {
    if numberp(ent) {
        ent
    } else if pairp(ent) {
        xal_proper_list_len(ent)
    } else {
        -1
    }
}

/// Validates positional type and effect arguments against a generic declaration's `'type`/`'eff` kind list.
// local
fn xal_check_type_app_args_eff_p(args: Val, kinds: Val, tmap: Val, epset: Val) -> Val {
    if (args.is_none() && kinds.is_none()) {
        true
    } else if (args.is_none() || kinds.is_none() || (!pairp(args)) || (!pairp(kinds))) {
        None
    } else if al_eq(head(kinds), sym("eff")) {
        if al_truthy(&(xal_fn_eff_spec_valid_p(head(args), epset))) {
            xal_check_type_app_args_eff_p(tail(args), tail(kinds), tmap, epset)
        } else {
            None
        }
    } else if al_truthy(&(xal_type_expr_p_with_eff(head(args), tmap, epset, None, true))) {
        xal_check_type_app_args_eff_p(tail(args), tail(kinds), tmap, epset)
    } else {
        None
    }
}

/// Filters only value-type arguments from a use-site argument list matching a declaration's ordered header params.
// local
fn xal_filter_type_args(targs: Val, all_params: Val, acc: Val) -> Val {
    if (targs.is_none() || all_params.is_none()) {
        reverse(acc)
    } else if al_truthy(&(xal_eff_var_sym_p(head(all_params)))) {
        xal_filter_type_args(tail(targs), tail(all_params), acc)
    } else {
        xal_filter_type_args(tail(targs), tail(all_params), cons(head(targs), acc))
    }
}

/// Verifies that no effect-position argument in a generic type application contains a concrete impure capability.
// local
fn xal_eff_args_pure_p(targs: Val, all_params: Val) -> Val {
    if (targs.is_none() || all_params.is_none()) {
        true
    } else if al_truthy(&(xal_eff_var_sym_p(head(all_params)))) {
        if al_truthy(&(xal_eff_has_concrete_cap_p(head(targs)))) {
            None
        } else {
            xal_eff_args_pure_p(tail(targs), tail(all_params))
        }
    } else {
        xal_eff_args_pure_p(tail(targs), tail(all_params))
    }
}

/// Recognizes valid built-in, nullable, union, parameterized pid, length-indexed vec, tuple, future, effect-annotated fn, and user Alien type expressions.
pub fn xal_type_expr_p_with_eff(expr: Val, tmap: Val, epset: Val, allow_bang: Val, in_arg: Val) -> Val {
    if al_truthy(&(xal_t14_ref_type_p(expr))) {
        xal_type_expr_p_with_eff(head(tail(expr)), tmap, epset, None, None)
    } else if al_truthy(&(xal_t18_ctr_type_p(expr))) {
        true
    } else if expr.is_none() {
        in_arg.is_none()
    } else if symbolp(expr) {
        if (al_eq(expr, true) || al_eq(expr, sym("_"))) {
            in_arg.is_none()
        } else if al_truthy(&(xal_sym_bang_p(expr))) {
            (if al_truthy(&(allow_bang)) { xal_known_type_sym_p(expr) } else { None })
        } else {
            al_or(
                xal_known_type_sym_p(expr),
                || if (!tmap.is_none()) {
                    (if tmap.contains_key(expr) { xal_tmap_entry_is_zero_p(tmap.get(expr)) } else { None })
                } else {
                    None
                }
            )
        }
    } else if (pairp(expr) &&
        al_truthy(&(xal_proper_list_p(expr))) &&
        symbolp(head(expr)) &&
        (!head(expr).is_none()) &&
        (!(al_truthy(&(xaln_tag_p(expr, true)))))) {
        let hd = head(expr);
        let args = tail(expr);
        let has_bang = xal_sym_bang_p(hd);
        let s = xal_unbang_type_str(hd);
        let n = xal_proper_list_len(args);
        if al_eq(hd, sym("quote")) {
            (in_arg.is_none() && (!xal_t12_symlit_name(expr).is_none()))
        } else if al_truthy(&(has_bang)) {
            if al_truthy(&(allow_bang)) {
                (if (s == "vec") { (if (n == 1) { xal_type_expr_p_with_eff(head(args), tmap, epset, None, true) } else { (if (n == 2) { if al_truthy(&(xal_type_expr_p_with_eff(head(args), tmap, epset, None, true))) {
                    xal_t12_vlen_slot_ok_p(head(tail(args)), tmap)
                } else {
                    None
                } } else { None }) }) } else { (if al_truthy(&(xal_packed_vec_base_p(s))) { (if (n == 1) { xal_t12_vlen_slot_ok_p(head(args), tmap) } else { None }) } else { (if (s == "map") { (if (n == 2) { xal_type_expr_list_eff_p(args, tmap, epset, None) } else { None }) } else { None }) }) })
            } else {
                None
            }
        } else if (s == "vec") {
            if (n == 1) {
                xal_type_expr_p_with_eff(head(args), tmap, epset, None, true)
            } else if (n == 2) {
                if al_truthy(&(xal_type_expr_p_with_eff(head(args), tmap, epset, None, true))) {
                    xal_t12_vlen_slot_ok_p(head(tail(args)), tmap)
                } else {
                    None
                }
            } else {
                None
            }
        } else if al_truthy(&(xal_packed_vec_base_p(s))) {
            (if (n == 1) { xal_t12_vlen_slot_ok_p(head(args), tmap) } else { None })
        } else if ((s == "list") || (s == "pvec") || (s == "?") || (s == "future") || (s == "pid")) {
            (if (n == 1) { xal_type_expr_p_with_eff(head(args), tmap, epset, None, true) } else { None })
        } else if (s == "or") {
            (if (n >= 2) { xal_or_member_list_eff_p(args, tmap, epset, None, in_arg) } else { None })
        } else if ((s == "map") || (s == "pair")) {
            (if (n == 2) { xal_type_expr_list_eff_p(args, tmap, epset, None) } else { None })
        } else if (s == "tuple") {
            (if (n >= 1) { xal_type_expr_list_eff_p(args, tmap, epset, None) } else { None })
        } else if (s == "values") {
            if in_arg.is_none() {
                (if (n >= 1) { xal_type_expr_list_eff_p(args, tmap, epset, None) } else { None })
            } else {
                None
            }
        } else if (s == "struct") {
            if (n == 1) {
                if symbolp(head(args)) {
                    if (!head(args).is_none()) {
                        if (!(al_eq(head(args), true))) {
                            if (!al_truthy(&(xal_known_type_sym_p(head(args))))) {
                                if (!tmap.is_none()) {
                                    if tmap.contains_key(head(args)) {
                                        xal_tmap_entry_is_zero_p(tmap.get(head(args)))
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
        } else if ((s == "fn") || (s == "function")) {
            if ((n == 2) || (n == 3)) {
                if al_truthy(&(xal_proper_list_p(head(args)))) {
                    if al_truthy(&(xal_type_expr_list_eff_p(head(args), tmap, epset, None))) {
                        if al_truthy(&(xal_type_expr_p_with_eff(head(tail(args)), tmap, epset, None, true))) {
                            (if (n == 2) { true } else { xal_fn_eff_spec_valid_p(nth(2, args), epset) })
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
            let ent = (if tmap.is_none() { None } else { tmap.get(hd) });
            if pairp(ent) {
                if (n == xal_proper_list_len(ent)) {
                    xal_check_type_app_args_eff_p(args, ent, tmap, epset)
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

/// Validates that a `&rest` parameter's expanded type annotation is `list` or `(list T)` with a valid non-unique element type.
pub fn xal_rest_list_type_p(ty: Val, tmap: Val, epset: Val) -> Val {
    if (symbolp(ty) && (!ty.is_none()) && (!(al_eq(ty, true))) && (!al_truthy(&(xal_sym_bang_p(ty))))) {
        (string_downcase(ty.to_string()) == "list")
    } else if (pairp(ty) &&
        al_truthy(&(xal_proper_list_p(ty))) &&
        (xal_proper_list_len(ty) == 2) &&
        symbolp(head(ty)) &&
        (!head(ty).is_none()) &&
        (!al_truthy(&(xal_sym_bang_p(head(ty))))) &&
        (string_downcase(head(ty).to_string()) == "list")) {
        xal_type_expr_p_with_eff(head(tail(ty)), tmap, epset, None, true)
    } else {
        None
    }
}

/// Tail-recursive worklist mirror of the compiler's xa-ret-mentions-result-loop: does an unquoted `result` occur
/// anywhere in a return-refinement candidate, call heads included (V-03: the compiler splits on any mention)?
pub fn xal_ret_mentions_result_loop(stk: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let expr = head(stk);
        let rem = tail(stk);
        if symbolp(expr) {
            if (string_downcase(expr.to_string()) == "result") {
                true
            } else {
                xal_ret_mentions_result_loop(rem)
            }
        } else if pairp(expr) {
            let hd = head(expr);
            if (symbolp(hd) &&
                ((string_downcase(hd.to_string()) == "quote") || (hd.to_string() == "__xa_vec_lit"))) {
                xal_ret_mentions_result_loop(rem)
            } else {
                xal_ret_mentions_result_loop(cons(hd, cons(tail(expr), rem)))
            }
        } else {
            xal_ret_mentions_result_loop(rem)
        }
    }
}

/// Detects whether a candidate return refinement mentions `result` (skipping quoted datums).
pub fn xal_ret_mentions_result_p(expr: Val) -> Val {
    xal_ret_mentions_result_loop(vec![expr])
}

/// Checks whether a 2-element return spec's second item starts with a known refinement predicate head.
pub fn xal_ret_pred_head_p(p0: Val) -> Val {
    if pairp(p0) {
        if symbolp(head(p0)) {
            {
                let s = string_downcase(head(p0).to_string());
                (
                    (s == "=") ||
                    (
                        (s == "<") ||
                        (
                            (s == ">") ||
                            (
                                (s == "<=") ||
                                (
                                    (s == ">=") ||
                                    (
                                        (s == "fx=") ||
                                        (
                                            (s == "fx<") ||
                                            (
                                                (s == "fx>") ||
                                                (
                                                    (s == "fx<=") ||
                                                    (
                                                        (s == "fx>=") ||
                                                        (
                                                            (s == "f64=") ||
                                                            (
                                                                (s == "f64<") ||
                                                                (
                                                                    (s == "f64>") ||
                                                                    (
                                                                        (s == "f64<=") ||
                                                                        (
                                                                            (s == "f64>=") ||
                                                                            (
                                                                                (s == "and") ||
                                                                                (
                                                                                    (s == "or") ||
                                                                                    (
                                                                                        (s == "not") ||
                                                                                        (
                                                                                            (s == "eq") ||
                                                                                            (
                                                                                                (s == "equal") ||
                                                                                                (
                                                                                                    (s == "null") ||
                                                                                                    (
                                                                                                        (s == "pairp") ||
                                                                                                        (
                                                                                                            (s == "vecp") ||
                                                                                                            (
                                                                                                                (s == "pvecp") ||
                                                                                                                (
                                                                                                                    (s == "mapp") ||
                                                                                                                    ((s == "pidp") || ((s == "numberp") || ((s == "stringp") || (s == "symbolp"))))
                                                                                                                )
                                                                                                            )
                                                                                                        )
                                                                                                    )
                                                                                                )
                                                                                            )
                                                                                        )
                                                                                    )
                                                                                )
                                                                            )
                                                                        )
                                                                    )
                                                                )
                                                            )
                                                        )
                                                    )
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
        } else {
            None
        }
    } else {
        None
    }
}

/// Checks whether a list of type-parameter symbols contains a given lowercased name (e.g. `"result"`).
pub fn xal_tparams_has_name_p(tps: Val, name: Val) -> Val {
    if tps.is_none() {
        None
    } else if (string_downcase(head(tps).to_string()) == name) {
        true
    } else {
        xal_tparams_has_name_p(tail(tps), name)
    }
}

/// Splits a return type `(ty pred)` into base type and postcondition exactly like the compiler's return splitter
/// (xa-split-ret-refinement-tp), so a refinement the compiler checks at runtime is never read as a type (V-03).
pub fn xal_split_ret_refinement_in(rawret: Val, tmap: Val, epset: Val, res_is_tp: Val) -> Val {
    if (pairp(rawret) && (xal_proper_list_len(rawret) == 2)) {
        let t0 = head(rawret);
        let p0 = nth(1, rawret);
        let mres = (if (!al_truthy(&(res_is_tp))) { xal_ret_mentions_result_p(p0) } else { None });
        if (!pairp(p0)) {
            cons(rawret, None)
        } else if (!symbolp(t0)) {
            cons(t0, p0)
        } else {
            let ts = string_downcase(t0.to_string());
            let ent = (if (tmap.is_none() || (!tmap.contains_key(t0))) { None } else { tmap.get(t0) });
            let nt = xal_tmap_entry_arity(ent);
            if ((ts == "values") ||
                (ts == "fn") ||
                (ts == "function") ||
                (ts == "struct") ||
                (ts == "?") ||
                (ts == "tuple") ||
                (ts == "or")) {
                cons(rawret, None)
            } else if (nt > 0) {
                if ((nt == 1) &&
                    (!al_truthy(&(mres))) &&
                    pairp(ent) &&
                    al_truthy(&(if al_eq(head(ent), sym("eff")) {
                        xal_fn_eff_spec_valid_p(p0, epset)
                    } else {
                        xal_type_expr_p_with_eff(p0, tmap, epset, None, true)
                    }))) {
                    cons(rawret, None)
                } else if al_truthy(&(mres)) {
                    cons(t0, p0)
                } else {
                    cons(rawret, None)
                }
            } else if ((ts == "list") ||
                (ts == "vec") ||
                (ts == "pvec") ||
                (ts == "!vec") ||
                (ts == "future") ||
                (ts == "pid")) {
                if ((!al_truthy(&(mres))) &&
                    symbolp(head(p0)) &&
                    (string_downcase(head(p0).to_string()) == "or") &&
                    al_truthy(&(xal_type_expr_p_with_eff(p0, tmap, epset, None, true)))) {
                    cons(rawret, None)
                } else if (al_truthy(&(mres)) || al_truthy(&(xal_ret_pred_head_p(p0)))) {
                    cons(t0, p0)
                } else {
                    cons(rawret, None)
                }
            } else if al_truthy(&(xal_packed_vec_base_p(xal_unbang_type_str(t0)))) {
                if (al_truthy(&(mres)) || al_truthy(&(xal_ret_pred_head_p(p0)))) {
                    cons(t0, p0)
                } else {
                    cons(rawret, None)
                }
            } else {
                cons(t0, p0)
            }
        }
    } else {
        cons(rawret, None)
    }
}

/// Strips leading `(requires ...)`, `(ensures ...)`, and `(decreases ...)` clauses from a function body.
pub fn xal_split_contracts_loop(forms: Val, reqs_rev: Val, ens_rev: Val, decs_rev: Val) -> Val {
    if (pairp(forms) && pairp(tail(forms)) && pairp(head(forms)) && symbolp(head(head(forms)))) {
        let hd = string_downcase(head(head(forms)).to_string());
        let tail_2 = tail(head(forms));
        if ((hd == "requires") && al_truthy(&(xal_proper_list_p(tail_2)))) {
            xal_split_contracts_loop(tail(forms), xal_rev_append(tail_2, reqs_rev), ens_rev, decs_rev)
        } else if ((hd == "ensures") && al_truthy(&(xal_proper_list_p(tail_2)))) {
            xal_split_contracts_loop(tail(forms), reqs_rev, xal_rev_append(tail_2, ens_rev), decs_rev)
        } else if ((hd == "decreases") && al_truthy(&(xal_proper_list_p(tail_2)))) {
            xal_split_contracts_loop(tail(forms), reqs_rev, ens_rev, xal_rev_append(tail_2, decs_rev))
        } else {
            vec![reverse(reqs_rev), reverse(ens_rev), reverse(decs_rev), forms]
        }
    } else {
        vec![reverse(reqs_rev), reverse(ens_rev), reverse(decs_rev), forms]
    }
}

/// Recognizes reserved type/declaration names forbidden as generic type parameters or type alias names.
pub fn xal_reserved_type_name_p(sym_2: Val) -> Val {
    if (!symbolp(sym_2)) {
        None
    } else {
        let s = xal_unbang_type_str(sym_2);
        al_or(
            xal_known_type_sym_p(sym_2),
            || (
                (s == "?") ||
                (
                    (s == "tuple") ||
                    (
                        (s == "future") ||
                        (
                            (s == "or") ||
                            (
                                (s == "&rest") ||
                                (
                                    (s == "values") ||
                                    ((s == "struct") || ((s == "data") || ((s == "type") || ((s == "module") || (s == "import")))))
                                )
                            )
                        )
                    )
                )
            )
        )
    }
}

/// Reserved names a DECLARATION may not take. The Wave-T11 numeric names `num` and `number` are not among
/// them: an explicit user `(struct Num ...)`, `(data Num ...)`, `(type Num i64)` or `(trait (Num a) ...)`
/// shadows the builtin cleanly, exactly as the compiler, `alien-eval`, `alien-verify` and
/// `lib/semver.aln` expect. Generic type PARAMETER positions keep using `xal-reserved-type-name-p`
/// and so keep rejecting both names outright.
pub fn xal_decl_reserved_type_name_p(sym_2: Val) -> Val {
    if al_truthy(&(xal_reserved_type_name_p(sym_2))) {
        {
            let s = xal_unbang_type_str(sym_2);
            (!((s == "num") || (s == "number")))
        }
    } else {
        None
    }
}

/// Validates a generic type parameter symbol, rejecting constants, wildcards, capabilities, slashes, and builtin types.
pub fn xal_tparam_sym_valid_p(tp: Val) -> Val {
    if symbolp(tp) {
        if (!tp.is_none()) {
            if (!(al_eq(tp, true))) {
                if (!(al_eq(tp, sym("_")))) {
                    {
                        let s = string_downcase(tp.to_string());
                        (
                            (s.len() > 0) &&
                            (
                                (!(al_at(s, 0) == 33)) &&
                                ((xal_last_slash_loop(s, 0, -1) < 0) && (!al_truthy(&(xal_reserved_type_name_p(tp)))))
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

/// Validates a generic function header parameter list, partitioning value type params from `!e` effect params.
pub fn xal_parse_defun_tparams_checked(tps: Val, nstr: Val, seen_tp: Val, seen_ep: Val, tacc: Val, eacc: Val) -> Val {
    if tps.is_none() {
        cons(true, cons(reverse(tacc), reverse(eacc)))
    } else if (!pairp(tps)) {
        cons(None, concat("Type error: malformed type parameter list in ", nstr))
    } else {
        let tp = head(tps);
        if al_truthy(&(xal_tparam_sym_valid_p(tp))) {
            let low = string_downcase(tp.to_string());
            if seen_tp.contains_key(low) {
                cons(None, concat("Type error: duplicate type parameter ", low, " in ", nstr))
            } else {
                xal_parse_defun_tparams_checked(tail(tps), nstr, map_put(seen_tp, low, true), seen_ep, cons(tp, tacc), eacc)
            }
        } else if al_truthy(&(xal_eff_var_sym_p(tp))) {
            let low = string_downcase(tp.to_string());
            if seen_ep.contains_key(low) {
                cons(None, concat("Type error: duplicate effect parameter ", low, " in ", nstr))
            } else {
                xal_parse_defun_tparams_checked(tail(tps), nstr, seen_tp, map_put(seen_ep, low, true), tacc, cons(tp, eacc))
            }
        } else {
            cons(None, concat("Type error: invalid type parameter ", tp.to_string(), " in ", nstr))
        }
    }
}

/// Parses a plain `name` or generic `(name a !e ...)` function header into `(t . (vec name tparams eparams))` or `(nil . "Type error: ...")`.
pub fn xal_parse_defun_header_checked(hdr: Val) -> Val {
    if (symbolp(hdr) && (!hdr.is_none()) && (!(al_eq(hdr, true)))) {
        cons(true, vec![hdr, None, None])
    } else if pairp(hdr) {
        if (!al_truthy(&(xal_proper_list_p(hdr)))) {
            cons(None, concat("Type error: malformed function header ", format_sexp(hdr)))
        } else {
            let fn_ = head(hdr);
            if ((!symbolp(fn_)) || fn_.is_none() || al_eq(fn_, true)) {
                cons(None, concat("Type error: invalid function name in header ", format_sexp(hdr)))
            } else if tail(hdr).is_none() {
                cons(
                    None,
                    concat("Type error: generic function ", fn_.to_string(), " expects at least 1 type parameter")
                )
            } else {
                xal_let_ok((te(xal_parse_defun_tparams_checked(tail(hdr), fn_.to_string(), HashMap::new(), HashMap::new(), None, None)))(), cons(true, vec![fn_, head(te), tail(te)]))
            }
        }
    } else {
        cons(None, concat("Type error: invalid function name ", format_sexp(hdr)))
    }
}

/// Parses a plain `Alias` or generic `(Alias tp1 !e ...)` type alias header, returning `(t . (vec name all-params tparams eparams))`.
pub fn xal_parse_type_alias_header_checked(hdr: Val) -> Val {
    if (symbolp(hdr) && (!hdr.is_none()) && (!(al_eq(hdr, true))) && (!(al_eq(hdr, sym("_"))))) {
        let s = string_downcase(hdr.to_string());
        if ((s.len() == 0) || (al_at(s, 0) == 33) || al_truthy(&(xal_decl_reserved_type_name_p(hdr)))) {
            cons(None, concat("Type error: invalid type alias name ", hdr.to_string()))
        } else {
            cons(true, vec![hdr, None, None, None])
        }
    } else if pairp(hdr) {
        if (!al_truthy(&(xal_proper_list_p(hdr)))) {
            cons(None, concat("Type error: malformed type alias header ", format_sexp(hdr)))
        } else {
            let nm = head(hdr);
            if ((!symbolp(nm)) ||
                nm.is_none() ||
                al_eq(nm, true) ||
                al_eq(nm, sym("_")) ||
                al_truthy(&({
                    let s = string_downcase(nm.to_string());
                    if (s.len() == 0) {
                        true
                    } else {
                        (if (al_at(s, 0) == 33) { true } else { xal_decl_reserved_type_name_p(nm) })
                    }
                }))) {
                cons(None, concat("Type error: invalid type alias name ", format_sexp(nm)))
            } else if tail(hdr).is_none() {
                cons(
                    None,
                    concat("Type error: generic type alias ", nm.to_string(), " expects at least 1 type parameter")
                )
            } else {
                xal_let_ok((te(xal_parse_defun_tparams_checked(tail(hdr), nm.to_string(), HashMap::new(), HashMap::new(), None, None)))(), cons(true, vec![nm, tail(hdr), head(te), tail(te)]))
            }
        }
    } else {
        cons(None, concat("Type error: invalid type alias header ", format_sexp(hdr)))
    }
}

/// Returns nil or (vec nm params body ptypes ret-ty has-t reqs ens decs cap-mode cap-err cap-spec tparams eparams has-rest rest-name rest-ty)
pub fn xal_parse_defun_form_with(f: Val, tmap: Val) -> Val {
    if (pairp(f) &&
        (al_truthy(&(xaln_tag_p(f, sym("defun")))) ||
            al_truthy(&(xaln_tag_p(f, sym("defun-local")))) ||
            al_truthy(&(xaln_tag_p(f, sym("def")))) ||
            al_truthy(&(xaln_tag_p(f, sym("def-"))))) &&
        (xal_proper_list_len(f) >= 4)) {
        xal_let_ok_nil(hdr(xal_parse_defun_header_checked(head(tail(f))))(info(xal_parse_param_list_with(nth(2, f), true))), {
            let fnm = al_at(hdr, 0);
            let tparams = al_at(hdr, 1);
            let eparams = al_at(hdr, 2);
            let epset = (if eparams.is_none() { None } else { xal_mod_str_list_to_map(eparams, HashMap::new()) });
            let tmap2 = if tparams.is_none() {
                tmap
            } else {
                xal_tmap_with_tparams((if tmap.is_none() { HashMap::new() } else { tmap }), tparams)
            };
            let params = al_at(info, 0);
            let ptypes = al_at(info, 1);
            let has_pt = al_at(info, 2);
            let preqs = al_at(info, 3);
            let has_rest = al_at(info, 4);
            let rest_name = al_at(info, 5);
            let rest_ty = al_at(info, 6);
            let after = tail(tail(tail(f)));
            if (pairp(after) && al_truthy(&(xal_arrow_sym_p(head(after))))) {
                if (xal_proper_list_len(after) >= 3) {
                    let rr = xal_split_ret_refinement_in(head(tail(after)), tmap2, epset, xal_tparams_has_name_p(tparams, "result"));
                    let ret_ty = head(rr);
                    let ret_pred = tail(rr);
                    let rest1 = tail(tail(after));
                    let hascap = (if pairp(rest1) { xal_cap_form_p(head(rest1)) } else { None });
                    if (al_truthy(&(hascap)) && tail(rest1).is_none()) {
                        None
                    } else {
                        let cvec = if al_truthy(&(hascap)) {
                            xal_parse_fn_cap_spec_with(head(rest1), epset)
                        } else {
                            vec![sym("pure"), None, ""]
                        };
                        let bforms = (if al_truthy(&(hascap)) { tail(rest1) } else { rest1 });
                        let cinfo = xal_split_contracts_loop(bforms, None, None, None);
                        let reqs = xal_append_fast(preqs, al_at(cinfo, 0));
                        let ens = (if ret_pred.is_none() { al_at(cinfo, 1) } else { cons(ret_pred, al_at(cinfo, 1)) });
                        vec![
                            fnm,
                            params,
                            al_at(cinfo, 3),
                            ptypes,
                            ret_ty,
                            true,
                            reqs,
                            ens,
                            al_at(cinfo, 2),
                            al_at(cvec, 0),
                            al_at(cvec, 1),
                            al_at(cvec, 2),
                            tparams,
                            eparams,
                            has_rest,
                            rest_name,
                            rest_ty
                        ]
                    }
                } else {
                    None
                }
            } else {
                let hascap = (if pairp(after) { xal_cap_form_p(head(after)) } else { None });
                if (al_truthy(&(hascap)) && tail(after).is_none()) {
                    None
                } else {
                    let cvec = if al_truthy(&(hascap)) {
                        xal_parse_fn_cap_spec_with(head(after), epset)
                    } else {
                        vec![sym("pure"), None, ""]
                    };
                    let bforms = (if al_truthy(&(hascap)) { tail(after) } else { after });
                    let cinfo = xal_split_contracts_loop(bforms, None, None, None);
                    let reqs = xal_append_fast(preqs, al_at(cinfo, 0));
                    vec![
                        fnm,
                        params,
                        al_at(cinfo, 3),
                        ptypes,
                        None,
                        has_pt,
                        reqs,
                        al_at(cinfo, 1),
                        al_at(cinfo, 2),
                        al_at(cvec, 0),
                        al_at(cvec, 1),
                        al_at(cvec, 2),
                        tparams,
                        eparams,
                        has_rest,
                        rest_name,
                        rest_ty
                    ]
                }
            }
        })
    } else {
        None
    }
}

/// Validates a struct or data declaration name, rejecting nil, t, `_`, empty symbols, `!`-prefixed names, and reserved type names.
pub fn xal_type_decl_name_valid_p(nm: Val) -> Val {
    if symbolp(nm) {
        if (!nm.is_none()) {
            if (!(al_eq(nm, true))) {
                if (!(al_eq(nm, sym("_")))) {
                    {
                        let s = string_downcase(nm.to_string());
                        (
                            (s.len() > 0) &&
                            ((!(al_at(s, 0) == 33)) && (!al_truthy(&(xal_decl_reserved_type_name_p(nm)))))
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

/// Parses a struct or data header (`Name` or `(Name T1 !e ...)`) into `(vec name all-params tparams eparams)` or nil.
pub fn xal_parse_type_header(hdr: Val) -> Val {
    if al_truthy(&(xal_type_decl_name_valid_p(hdr))) {
        vec![hdr, None, None, None]
    } else if (pairp(hdr) &&
        al_truthy(&(xal_proper_list_p(hdr))) &&
        (xal_proper_list_len(hdr) >= 2) &&
        al_truthy(&(xal_type_decl_name_valid_p(head(hdr))))) {
        let te = xal_parse_defun_tparams_checked(tail(hdr), head(hdr).to_string(), HashMap::new(), HashMap::new(), None, None);
        if al_truthy(&(head(te))) {
            vec![head(hdr), tail(hdr), head(tail(te)), tail(tail(te))]
        } else {
            None
        }
    } else {
        None
    }
}

/// Pre-scans top-level struct/data forms to map each user type name to its generic param-kind entry.
pub fn xal_collect_type_names_loop(forms: Vec<Val>, tmap: XalSymAnyUMap) -> XalSymAnyUMap {
    if forms.is_none() {
        tmap
    } else {
        let f = head(forms);
        if (pairp(f) &&
            (al_truthy(&(xaln_tag_p(f, sym("defstruct")))) ||
                al_truthy(&(xaln_tag_p(f, sym("struct")))) ||
                al_truthy(&(xaln_tag_p(f, sym("data"))))) &&
            (xal_proper_list_len(f) >= 2)) {
            let hdr = xal_parse_type_header(head(tail(f)));
            if (!hdr.is_none()) {
                xal_collect_type_names_loop(tail(forms), map_put(tmap, al_at(hdr, 0), xal_tmap_entry_from_params(al_at(hdr, 1))))
            } else {
                xal_collect_type_names_loop(tail(forms), tmap)
            }
        } else {
            xal_collect_type_names_loop(tail(forms), tmap)
        }
    }
}

/// Normalizes both parenthesized `((x i64) (y i64))` and flat `(x i64) (y i64)` defstruct field lists.
pub fn xal_defstruct_raw_fields_with(r2: Val, tmap: Val, tparams: Val) -> Val {
    if r2.is_none() {
        None
    } else if (tail(r2).is_none() && (head(r2).is_none() || pairp(head(r2)))) {
        let f0 = head(r2);
        if f0.is_none() {
            None
        } else if (symbolp(head(f0)) &&
            pairp(tail(f0)) &&
            tail(tail(f0)).is_none() &&
            (al_truthy(&(xal_known_type_sym_p(head(tail(f0))))) ||
                al_truthy(&(xal_sym_bang_p(head(tail(f0))))) ||
                al_truthy(&(xal_reserved_type_name_p(head(tail(f0))))) ||
                pairp(head(tail(f0))) ||
                (symbolp(head(tail(f0))) && (xal_last_slash_loop(head(tail(f0)).to_string(), 0, -1) >= 0)) ||
                ((!tparams.is_none()) && (!((member(head(tail(f0)), tparams)).is_none()))) ||
                ((!tmap.is_none()) && tmap.contains_key(head(tail(f0)))))) {
            vec![f0]
        } else {
            f0
        }
    } else {
        r2
    }
}

/// Returns nil or (vec sname fields ftypes has-t tparams eparams all-params)
pub fn xal_parse_defstruct_form_with(f: Val, tmap: Val) -> Val {
    if (pairp(f) &&
        (al_truthy(&(xaln_tag_p(f, sym("defstruct")))) || al_truthy(&(xaln_tag_p(f, sym("struct"))))) &&
        (xal_proper_list_len(f) >= 2)) {
        let hdr = xal_parse_type_header(head(tail(f)));
        if hdr.is_none() {
            None
        } else {
            let sn = al_at(hdr, 0);
            let all_params = al_at(hdr, 1);
            let tparams = al_at(hdr, 2);
            let eparams = al_at(hdr, 3);
            let r2 = tail(tail(f));
            let raw = xal_defstruct_raw_fields_with(r2, tmap, tparams);
            let nt_sr = xal_t21a_parse_nt_struct(sn, raw, tparams, eparams, all_params);
            if (!nt_sr.is_none()) {
                nt_sr
            } else {
                let pres = xal_parse_param_list(raw);
                if (head(pres).is_none() || (!((al_at(tail(pres), 3)).is_none()))) {
                    None
                } else {
                    let info = tail(pres);
                    let has_t = al_or(al_at(info, 2), || (!all_params.is_none()));
                    vec![sn, al_at(info, 0), al_at(info, 1), has_t, tparams, eparams, all_params]
                }
            }
        }
    } else {
        None
    }
}

/// Returns nil or (vec vname fields ftypes)
pub fn xal_parse_data_variant(v: Val) -> Val {
    if (symbolp(v) && (!(al_eq(v, true)))) {
        vec![v, None, None]
    } else if (pairp(v) && al_truthy(&(xal_proper_list_p(v))) && symbolp(head(v))) {
        let pres = xal_parse_param_list(tail(v));
        if (head(pres).is_none() || (!((al_at(tail(pres), 3)).is_none()))) {
            None
        } else {
            let info = tail(pres);
            vec![head(v), al_at(info, 0), al_at(info, 1)]
        }
    } else {
        None
    }
}

/// Parses all variant clauses of a `data` ADT declaration into variant descriptor vectors.
pub fn xal_parse_data_variants_loop(vs: Val, acc: Val) -> Val {
    if vs.is_none() {
        cons(true, reverse(acc))
    } else {
        let vr = xal_parse_data_variant(head(vs));
        if vr.is_none() {
            cons(None, None)
        } else {
            xal_parse_data_variants_loop(tail(vs), cons(vr, acc))
        }
    }
}

/// Returns nil or (vec tname variants tparams eparams all-params) where each variant is (vec vname fields ftypes)
pub fn xal_parse_data_form(f: Val) -> Val {
    if (pairp(f) && al_truthy(&(xaln_tag_p(f, sym("data")))) && (xal_proper_list_len(f) >= 2)) {
        let hdr = xal_parse_type_header(head(tail(f)));
        if hdr.is_none() {
            None
        } else {
            xal_let_ok_nil((vres(xal_parse_data_variants_loop(tail(tail(f)), None)))(), vec![al_at(hdr, 0), vres, al_at(hdr, 2), al_at(hdr, 3), al_at(hdr, 1)])
        }
    } else {
        None
    }
}

/// Finds the index of the final `/` byte in a module-qualified identifier string.
pub fn xal_last_slash_loop(s: String, i: i64, last: i64) -> i64 {
    if (i >= s.len()) {
        last
    } else {
        xal_last_slash_loop(s, al_wrap((i + 1)), (if (al_at(s, i) == 47) { i } else { last }))
    }
}

/// Splits 'mod/name -> (cons "mod/" "name"), 'name -> (cons "" "name")
pub fn xal_mod_split_prefix(sym_2: Val) -> XalStrPair {
    let s = sym_2.to_string();
    let sl = xal_last_slash_loop(s, 0, -1);
    if (sl < 0) {
        cons("", s)
    } else {
        cons(
            (&s[0..al_wrap((sl + 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
            (&s[al_wrap((sl + 1))..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        )
    }
}

/// Interns a freshly sliced copy of a string as a permanent symbol safe across arena lifetimes.
pub fn xal_sym_perm(s: String) -> Symbol {
    string_to_symbol((&s[0..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
}

/// Synthesizes the module-preserving constructor symbol `mod/make-Name` for a struct.
pub fn xal_struct_op_sym_make(sn: Val) -> Val {
    let sp = xal_mod_split_prefix(sn);
    xal_sym_perm(concat(head(sp), "make-", tail(sp)))
}

/// Synthesizes the module-preserving predicate symbol `mod/Name-p` for a struct.
pub fn xal_struct_op_sym_pred(sn: Val) -> Val {
    let sp = xal_mod_split_prefix(sn);
    xal_sym_perm(concat(head(sp), tail(sp), "-p"))
}

/// Synthesizes the module-preserving field accessor symbol `mod/Name-field` for a struct.
pub fn xal_struct_op_sym_get(sn: Val, fn_: Val) -> Val {
    let sp = xal_mod_split_prefix(sn);
    xal_sym_perm(concat(head(sp), tail(sp), "-", fn_.to_string()))
}

/// Synthesizes the module-preserving functional updater symbol `mod/Name-with-field` for a struct.
pub fn xal_struct_op_sym_set(sn: Val, fn_: Val) -> Val {
    let sp = xal_mod_split_prefix(sn);
    xal_sym_perm(concat(head(sp), tail(sp), "-with-", fn_.to_string()))
}

/// Registers all generated field getter and `-with-` setter symbols of a struct as allowed pure ops.
pub fn xal_allow_struct_fields(sn: Val, fields: Val, allowed: Val) -> Val {
    if fields.is_none() {
        allowed
    } else {
        let fn_ = head(fields);
        let m1 = map_put(allowed, xal_struct_op_sym_get(sn, fn_), true);
        let m2 = map_put(m1, xal_struct_op_sym_set(sn, fn_), true);
        xal_allow_struct_fields(sn, tail(fields), m2)
    }
}

/// Registers all constructor symbols of a `data` declaration as allowed pure ops.
pub fn xal_allow_data_variants(vs: Val, allowed: Val) -> Val {
    if vs.is_none() {
        allowed
    } else {
        xal_allow_data_variants(tail(vs), map_put(allowed, al_at(head(vs), 0), true))
    }
}

/// Partitions top-level declarations into pure callable symbols (functions/structs/variants) and effectful fns.
pub fn xal_collect_allowed_ops_loop(forms: Val, tmap: Val, allowed: Val, effects: Val, parsed: Val) -> Val {
    if forms.is_none() {
        vec![allowed, effects, reverse(parsed)]
    } else {
        let f = head(forms);
        let drec = xal_parse_defun_form_with(f, tmap);
        let srec = (if drec.is_none() { xal_parse_defstruct_form_with(f, tmap) } else { None });
        let darec = (if (drec.is_none() && srec.is_none()) { xal_parse_data_form(f) } else { None });
        if (!drec.is_none()) {
            let pitem = vec![sym("defun"), f, drec];
            if al_eq(al_at(drec, 9), sym("effect")) {
                xal_collect_allowed_ops_loop(tail(forms), tmap, allowed, map_put(effects, al_at(drec, 0), al_at(drec, 11)), cons(pitem, parsed))
            } else {
                xal_collect_allowed_ops_loop(tail(forms), tmap, map_put(allowed, al_at(drec, 0), true), effects, cons(pitem, parsed))
            }
        } else if (!srec.is_none()) {
            let sn = al_at(srec, 0);
            let m1 = map_put(allowed, xal_struct_op_sym_make(sn), true);
            let m2 = map_put(m1, xal_struct_op_sym_pred(sn), true);
            let m3 = xal_allow_struct_fields(sn, al_at(srec, 1), m2);
            xal_collect_allowed_ops_loop(tail(forms), tmap, m3, effects, cons(vec![sym("struct"), f, srec], parsed))
        } else if (!darec.is_none()) {
            xal_collect_allowed_ops_loop(tail(forms), tmap, xal_allow_data_variants(al_at(darec, 1), allowed), effects, cons(vec![sym("data"), f, darec], parsed))
        } else if (pairp(f) &&
            al_truthy(&(xaln_tag_p(f, sym("extern-c")))) &&
            pairp(tail(f)) &&
            symbolp(head(tail(f)))) {
            xal_collect_allowed_ops_loop(tail(forms), tmap, allowed, map_put(effects, head(tail(f)), "!ffi"), cons(vec![sym("other"), f, None], parsed))
        } else {
            xal_collect_allowed_ops_loop(tail(forms), tmap, allowed, effects, cons(vec![sym("other"), f, None], parsed))
        }
    }
}

/// Populate the ADT variant-constructor map from already-parsed `'data` entries so purity checks recognize constructors without re-parsing.
pub fn xal_collect_vmap_from_parsed(parsed: Vec<Val>, acc: XalSymAnyUMap) -> XalSymAnyUMap {
    if parsed.is_none() {
        acc
    } else {
        let it = head(parsed);
        if al_eq(al_at(it, 0), sym("data")) {
            let darec = al_at(it, 2);
            xal_collect_vmap_from_parsed(tail(parsed), xal_reg_variants_loop(al_at(darec, 0), al_at(darec, 1), al_at(darec, 2), acc))
        } else {
            xal_collect_vmap_from_parsed(tail(parsed), acc)
        }
    }
}

/// Extends a type-arity map with generic type parameter symbols bound at arity 0.
pub fn xal_tmap_with_tparams(tmap: Val, tps: Val) -> Val {
    if tps.is_none() {
        tmap
    } else {
        xal_tmap_with_tparams(map_put(tmap, head(tps), 0), tail(tps))
    }
}

/// Validates a list of optional type expressions under declared effect vars with explicit `!` and `in-arg` control.
pub fn xal_check_opt_types_valid_eff_p(tys: Val, tmap: Val, epset: Val, allow_bang: Val, in_arg: Val) -> Val {
    if tys.is_none() {
        true
    } else if (head(tys).is_none() ||
        al_truthy(&(xal_type_expr_p_with_eff(head(tys), tmap, epset, allow_bang, in_arg)))) {
        xal_check_opt_types_valid_eff_p(tail(tys), tmap, epset, allow_bang, in_arg)
    } else {
        None
    }
}

/// Validates all field type annotations across every variant of a parsed data declaration under declared effect vars (rejecting `!` fields).
pub fn xal_check_variants_types_valid_eff_p(vs: Val, tmap: Val, epset: Val) -> Val {
    if vs.is_none() {
        true
    } else if al_truthy(&(xal_check_opt_types_valid_eff_p(al_at(head(vs), 2), tmap, epset, None, None))) {
        xal_check_variants_types_valid_eff_p(tail(vs), tmap, epset)
    } else {
        None
    }
}

/// Collects all type parameters declared by generic structs and data types into tmap for defun signature validation.
pub fn xal_collect_all_tparams_tmap(parsed: Val, tmap: Val) -> Val {
    if parsed.is_none() {
        tmap
    } else {
        let it = head(parsed);
        let tag = al_at(it, 0);
        if al_eq(tag, sym("struct")) {
            xal_collect_all_tparams_tmap(tail(parsed), xal_tmap_with_tparams(tmap, al_at(al_at(it, 2), 4)))
        } else if al_eq(tag, sym("data")) {
            xal_collect_all_tparams_tmap(tail(parsed), xal_tmap_with_tparams(tmap, al_at(al_at(it, 2), 2)))
        } else {
            xal_collect_all_tparams_tmap(tail(parsed), tmap)
        }
    }
}

/// Builds an identity substitution map `{tp -> tp, "!e" -> !e}` so active generic type and effect parameters shadow globals.
pub fn xal_ta_id_subst(tps: Val, acc: Val) -> Val {
    if tps.is_none() {
        acc
    } else {
        let p = head(tps);
        if al_truthy(&(xal_eff_var_sym_p(p))) {
            xal_ta_id_subst(tail(tps), map_put(acc, string_downcase(p.to_string()), p))
        } else {
            xal_ta_id_subst(tail(tps), map_put(acc, p, p))
        }
    }
}

/// Zips alias type and effect parameters with expanded argument values into a substitution map.
pub fn xal_ta_bind_subst(tps: Val, args: Val, acc: Val) -> Val {
    if (tps.is_none() || args.is_none()) {
        acc
    } else {
        let p = head(tps);
        if al_truthy(&(xal_eff_var_sym_p(p))) {
            xal_ta_bind_subst(tail(tps), tail(args), map_put(acc, string_downcase(p.to_string()), head(args)))
        } else {
            xal_ta_bind_subst(tail(tps), tail(args), map_put(acc, p, head(args)))
        }
    }
}

/// Substitutes effect variables across elements of a parenthesized effect list, flattening nested lists and dropping pure identities.
// local
fn xal_ta_subst_eff_list(xs: Val, subst: Val, acc: Val) -> Val {
    if xs.is_none() {
        if acc.is_none() {
            None
        } else {
            reverse(acc)
        }
    } else {
        let sv = xal_ta_subst_eff(head(xs), subst);
        if (sv.is_none() || (symbolp(sv) && (string_downcase(sv.to_string()) == "!pure"))) {
            xal_ta_subst_eff_list(tail(xs), subst, acc)
        } else if (pairp(sv) && al_truthy(&(xal_proper_list_p(sv)))) {
            xal_ta_subst_eff_list(tail(xs), subst, xal_rev_append(reverse(sv), acc))
        } else {
            xal_ta_subst_eff_list(tail(xs), subst, cons(sv, acc))
        }
    }
}

/// Substitutes bound effect variables inside an effect specifier (`()`, `!pure`, `!cap`, `!e`, or `(!c1 !e ...)`).
// local
fn xal_ta_subst_eff(eff: Val, subst: Val) -> Val {
    if eff.is_none() {
        None
    } else if symbolp(eff) {
        let low = string_downcase(eff.to_string());
        if ((!subst.is_none()) && subst.contains_key(low)) {
            subst.get(low)
        } else {
            eff
        }
    } else if (pairp(eff) && al_truthy(&(xal_proper_list_p(eff)))) {
        xal_ta_subst_eff_list(eff, subst, None)
    } else {
        eff
    }
}

/// Charges the node count of a substituted type tree against the expansion budget, returning -1 on exhaustion.
pub fn xal_ta_charge_size(stk: Val, budget: Val) -> Val {
    if (budget < 0) {
        -1
    } else if stk.is_none() {
        budget
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if pairp(x) {
            xal_ta_charge_size(cons(head(x), cons(tail(x), rem)), al_wrap((budget - 1)))
        } else {
            xal_ta_charge_size(rem, al_wrap((budget - 1)))
        }
    }
}

/// Expands positional type and effect arguments according to a declaration's `'type`/`'eff` kind list under a shared budget.
// local
fn xal_ta_expand_app_args_budget(args: Val, kinds: Val, taenv: Val, subst: Val, active: Val, depth: Val, budget: Val, acc: Val) -> Val {
    if (args.is_none() || kinds.is_none()) {
        cons(true, cons(reverse(acc), budget))
    } else if al_eq(head(kinds), sym("eff")) {
        let raw = head(args);
        if (!al_truthy(&(xal_fn_eff_spec_shape_p(raw)))) {
            cons(None, concat("Type error: invalid effect argument ", format_sexp(raw)))
        } else {
            let se = xal_ta_subst_eff(raw, subst);
            let b2 = xal_ta_charge_size(vec![se], budget);
            if (b2 < 0) {
                cons(None, "Type error: type alias expansion limit exceeded")
            } else {
                xal_ta_expand_app_args_budget(tail(args), tail(kinds), taenv, subst, active, depth, b2, cons(se, acc))
            }
        }
    } else {
        xal_let_ok((er(xal_ta_expand_type_budget(head(args), taenv, subst, active, depth, budget)))(), xal_ta_expand_app_args_budget(tail(args), tail(kinds), taenv, subst, active, depth, tail(er), cons(head(er), acc)))
    }
}

/// Expands type aliases across a list of type expressions while threading the remaining expansion budget.
pub fn xal_ta_expand_type_list_budget(xs: Val, amap: Val, subst: Val, active: Val, depth: Val, budget: Val, acc: Val) -> Val {
    if xs.is_none() {
        cons(true, cons(reverse(acc), budget))
    } else {
        xal_let_ok((er(xal_ta_expand_type_budget(head(xs), amap, subst, active, depth, budget)))(), xal_ta_expand_type_list_budget(tail(xs), amap, subst, active, depth, tail(er), cons(head(er), acc)))
    }
}

/// Wraps a type in `(? ...)` while collapsing idempotent `(? (? T))` to `(? T)`.
pub fn xal_ta_make_opt(inner: Val) -> Val {
    if (pairp(inner) &&
        al_truthy(&(xal_proper_list_p(inner))) &&
        symbolp(head(inner)) &&
        (string_downcase(head(inner).to_string()) == "?") &&
        (xal_proper_list_len(tail(inner)) == 1)) {
        inner
    } else {
        vec![sym("?"), inner]
    }
}

/// Canonicalizes built-in primitive type synonym symbols (int/fixnum -> i64, string -> str, etc.) for union deduplication.
pub fn xal_canon_prim_sym(s: Val) -> Val {
    let low = string_downcase(s.to_string());
    if ((low == "i64") || (low == "fixnum")) {
        sym("i64")
    } else if ((low == "int") || (low == "integer")) {
        sym("int")
    } else if ((low == "num") || (low == "number")) {
        sym("num")
    } else if ((low == "f64") || (low == "float")) {
        sym("f64")
    } else if ((low == "bool") || (low == "boolean")) {
        sym("bool")
    } else if ((low == "str") || (low == "string")) {
        sym("str")
    } else if ((low == "sym") || (low == "symbol")) {
        sym("sym")
    } else if ((low == "vec") || (low == "vector")) {
        sym("vec")
    } else if ((low == "fn") || (low == "function")) {
        sym("fn")
    } else if ((low == "any") || (low == "val")) {
        sym("any")
    } else if (low == "list") {
        sym("list")
    } else if (low == "pair") {
        sym("pair")
    } else if (low == "map") {
        sym("map")
    } else if (low == "pvec") {
        sym("pvec")
    } else if (low == "pid") {
        sym("pid")
    } else if (low == "tuple") {
        sym("tuple")
    } else if (low == "or") {
        sym("or")
    } else if (low == "?") {
        sym("?")
    } else if (low == "i64-vec") {
        sym("i64-vec")
    } else if (low == "f64-vec") {
        sym("f64-vec")
    } else if (low == "f32-vec") {
        sym("f32-vec")
    } else if (low == "i32-vec") {
        sym("i32-vec")
    } else if (low == "u8-vec") {
        sym("u8-vec")
    } else {
        s
    }
}

/// Recursively canonicalizes built-in primitive type synonyms across a list of type expressions.
pub fn xal_canon_prim_type_list(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xal_canon_prim_type_list(tail(xs), cons(xal_canon_prim_type_expr(head(xs)), acc))
    }
}

/// Recursively canonicalizes primitive type synonyms inside a type expression for union member deduplication.
pub fn xal_canon_prim_type_expr(ty: Val) -> Val {
    if (ty.is_none() || al_eq(ty, true)) {
        ty
    } else if symbolp(ty) {
        xal_canon_prim_sym(ty)
    } else if (pairp(ty) && al_truthy(&(xal_proper_list_p(ty))) && symbolp(head(ty)) && (!head(ty).is_none())) {
        let hd = head(ty);
        let hs = string_downcase(hd.to_string());
        let n = xal_proper_list_len(ty);
        if (hs == "struct") {
            ty
        } else if (((hs == "fn") || (hs == "function")) &&
            ((n == 3) || (n == 4)) &&
            al_truthy(&(xal_proper_list_p(head(tail(ty)))))) {
            let ps = xal_canon_prim_type_list(head(tail(ty)), None);
            let rt = xal_canon_prim_type_expr(nth(2, ty));
            if (n == 4) {
                vec![sym("fn"), ps, rt, nth(3, ty)]
            } else {
                vec![sym("fn"), ps, rt]
            }
        } else {
            cons(xal_canon_prim_sym(hd), xal_canon_prim_type_list(tail(ty), None))
        }
    } else {
        ty
    }
}

/// Checks structural membership of a canonicalized type expression in a list.
pub fn xal_type_member_p(ty: Val, xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if (ty == head(xs)) {
        true
    } else {
        xal_type_member_p(ty, tail(xs))
    }
}

/// Detects top-level `!unique` type forms (bare `!vec` or compound `(!vec T)` / `(!map K V)`) forbidden in unions.
pub fn xal_type_is_unique_p(ty: Val) -> Val {
    if symbolp(ty) {
        if (!ty.is_none()) {
            (if (!(al_eq(ty, true))) { xal_sym_bang_p(ty) } else { None })
        } else {
            None
        }
    } else if (pairp(ty) && symbolp(head(ty)) && (!head(ty).is_none())) {
        xal_sym_bang_p(head(ty))
    } else {
        None
    }
}

/// Flattens nested `(or ...)` and `(? T)`, rejects `!unique`/`t`/`_`/`(values ...)`, canonicalizes synonyms, and deduplicates members.
pub fn xal_ta_flatten_or(xs: Val, non_nil_rev: Val, has_nil: Val) -> Val {
    if xs.is_none() {
        cons(true, cons(has_nil, reverse(non_nil_rev)))
    } else {
        let m = head(xs);
        if m.is_none() {
            xal_ta_flatten_or(tail(xs), non_nil_rev, true)
        } else if (al_eq(m, true) || al_eq(m, sym("_"))) {
            cons(None, concat("Type error: invalid member ", m.to_string(), " in union type or"))
        } else if al_truthy(&(xal_type_is_unique_p(m))) {
            cons(
                None,
                concat("Type error: unique '!' type is not allowed inside (or ...) union: ", format_sexp(m))
            )
        } else if (pairp(m) &&
            al_truthy(&(xal_proper_list_p(m))) &&
            symbolp(head(m)) &&
            (!head(m).is_none()) &&
            (!al_truthy(&(xal_sym_bang_p(head(m))))) &&
            (string_downcase(head(m).to_string()) == "values")) {
            cons(None, "Type error: (values ...) is not allowed inside (or ...) union")
        } else if (pairp(m) &&
            al_truthy(&(xal_proper_list_p(m))) &&
            symbolp(head(m)) &&
            (!head(m).is_none()) &&
            (!al_truthy(&(xal_sym_bang_p(head(m))))) &&
            (string_downcase(head(m).to_string()) == "or")) {
            xal_ta_flatten_or(xal_append_fast(tail(m), tail(xs)), non_nil_rev, has_nil)
        } else if (pairp(m) &&
            al_truthy(&(xal_proper_list_p(m))) &&
            (xal_proper_list_len(m) == 2) &&
            symbolp(head(m)) &&
            (!head(m).is_none()) &&
            (!al_truthy(&(xal_sym_bang_p(head(m))))) &&
            (string_downcase(head(m).to_string()) == "?")) {
            xal_ta_flatten_or(cons(head(tail(m)), tail(xs)), non_nil_rev, true)
        } else {
            let cm = xal_canon_prim_type_expr(m);
            if al_truthy(&(xal_type_member_p(cm, non_nil_rev))) {
                xal_ta_flatten_or(tail(xs), non_nil_rev, has_nil)
            } else {
                xal_ta_flatten_or(tail(xs), cons(cm, non_nil_rev), has_nil)
            }
        }
    }
}

