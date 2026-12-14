// [Alien pure view (rust) | 251 fns, 0 structs | 55 effectful]
// effects: sys-exec=7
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

/// Short-circuiting Result binder: (cons t val) binds val, (cons nil err) returns early.
// macro
pub fn xac_let_ok(bnds: Val, body: Val) -> Val {
    if bnds.is_none() {
        if tail(body).is_none() {
            head(body)
        } else {
            vec![sym("progn"), unquote_splicing(body)]
        }
    } else {
        let b = head(bnds);
        vec![sym("let"), vec![vec![sym("res#"), nth(1, b)]], vec![sym("if"), vec![sym("null"), vec![sym("car"), sym("res#")]], sym("res#"), vec![sym("let"), vec![vec![head(b), vec![sym("cdr"), sym("res#")]]], vec![sym("xac-let-ok"), tail(bnds), unquote_splicing(body)]]]]
    }
}

/// Result binder with custom error handler (err-var err-expr) on (cons nil err).
// macro
pub fn xac_let_ok_with(err_spec: Val, bnds: Val, body: Val) -> Val {
    if bnds.is_none() {
        if tail(body).is_none() {
            head(body)
        } else {
            vec![sym("progn"), unquote_splicing(body)]
        }
    } else {
        let b = head(bnds);
        let evar = head(err_spec);
        let ebody = head(tail(err_spec));
        vec![sym("let"), vec![vec![sym("res#"), nth(1, b)]], vec![sym("if"), vec![sym("null"), vec![sym("car"), sym("res#")]], vec![sym("let"), vec![vec![evar, vec![sym("cdr"), sym("res#")]]], ebody], vec![sym("let"), vec![vec![head(b), vec![sym("cdr"), sym("res#")]]], vec![sym("xac-let-ok-with"), err_spec, tail(bnds), unquote_splicing(body)]]]]
    }
}

/// Tagged-error binder with custom error handler (err-var err-expr) on ('err . msg).
// macro
pub fn xac_let_err_with(err_spec: Val, bnds: Val, body: Val) -> Val {
    if bnds.is_none() {
        if tail(body).is_none() {
            head(body)
        } else {
            vec![sym("progn"), unquote_splicing(body)]
        }
    } else {
        let b = head(bnds);
        let evar = head(err_spec);
        let ebody = head(tail(err_spec));
        vec![sym("let"), vec![vec![sym("res#"), nth(1, b)]], vec![sym("if"), vec![sym("eq"), vec![sym("car"), sym("res#")], vec![sym("quote"), sym("err")]], vec![sym("let"), vec![vec![evar, vec![sym("cdr"), sym("res#")]]], ebody], vec![sym("let"), vec![vec![head(b), vec![sym("cdr"), sym("res#")]]], vec![sym("xac-let-err-with"), err_spec, tail(bnds), unquote_splicing(body)]]]]
    }
}

/// Tagged-pair binder for ('err . msg) | (pair-tag . (pair . val)) | (_ . val).
// macro
pub fn xac_let_tagged(err_spec: Val, pair_tag: Val, val_var: Val, pair_var: Val, expr: Val, body: Val) -> Val {
    let evar = head(err_spec);
    let ebody = head(tail(err_spec));
    let bforms = (if body.is_none() { vec![None] } else { body });
    vec![sym("let"), vec![vec![sym("res#"), expr]], vec![sym("if"), vec![sym("eq"), vec![sym("car"), sym("res#")], vec![sym("quote"), sym("err")]], vec![sym("let"), vec![vec![evar, vec![sym("cdr"), sym("res#")]]], ebody], vec![sym("let*"), vec![vec![sym("ptag#"), pair_tag], vec![sym("hit#"), vec![sym("eq"), vec![sym("car"), sym("res#")], sym("ptag#")]], vec![val_var, vec![sym("if"), sym("hit#"), vec![sym("cdr"), vec![sym("cdr"), sym("res#")]], vec![sym("cdr"), sym("res#")]]], vec![pair_var, vec![sym("if"), sym("hit#"), vec![sym("cdr"), sym("res#")], None]]], unquote_splicing(bforms)]]]
}

/// List of string tokens, paths, or lines.
pub type XacStrList = Vec<String>;

/// CLI options map keyed by option name.
pub type XacOpts = HashMap<String, Val>;

/// String set represented as a map from key to boolean presence.
pub type XacStrSet = HashMap<String, bool>;

/// Symbol set represented as a map from symbol to boolean presence.
pub type XacSymSet = HashMap<Symbol, bool>;

/// String-to-integer map (e.g., declared type arity table).
pub type XacStrIntMap = HashMap<String, i64>;

/// String-to-string map.
pub type XacStrMap = HashMap<String, String>;

/// Per-module exported type sets indexed by lowercased module name.
pub type XacModTypeMap = HashMap<String, XacStrSet>;

/// Duplicate-definition tracker mapping symbol name to (first-path . public-path-or-nil).
pub type XacDupSeenMap = HashMap<String, (String, Val)>;

/// Pair of strings (e.g., (tmpdir . filepath) or (path . source)).
pub type XacStrPair = (String, String);

/// Standard (ok-flag . value-or-error) result pair.
pub type XacResult<A> = (bool, A);

/// Tagged (tag . payload) result pair (e.g., 'ok/'err/'sec/'direct/'bundled/'expanded).
pub type XacTagged<A> = (Symbol, A);

/// Write non-empty text to stdout without duplicating a trailing newline.
// !caps: !io
pub fn xac_write_stdout(s: String) -> Val {
    let n = s.len();
    if (n == 0) {
        None
    } else if (al_at(s, -1) == 10) {
        print((&s[0..al_wrap((n - 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else {
        print(s)
    }
}

/// print-err writes to fd 2 without truncating/seeking (unlike write-file on
/// /dev/stderr) and appends one newline; drop a trailing newline so the text
/// is emitted exactly once.
// !caps: !io
pub fn xac_print_err_raw(s: String, n: i64) -> Val {
    if (al_at(s, -1) == 10) {
        print_err((&s[0..al_wrap((n - 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else {
        print_err(s)
    }
}

/// Write text to stderr when /dev/stderr is present, falling back to stdout otherwise.
// !caps: (!io !fs)
pub fn xac_write_stderr(s: String) -> Val {
    let n = s.len();
    if (n == 0) {
        None
    } else if (!sys_stat("/dev/stderr").is_none()) {
        xac_print_err_raw(s, n)
    } else {
        xac_write_stdout(s)
    }
}

/// Print a formatted xa_cli error line to stderr and return exit code 1.
// !caps: (!io !fs)
pub fn xac_err(msg: String) -> i64 {
    xac_write_stderr(concat("xa_cli: error: ", msg, "\n"));
    1
}

/// Convert negative signal exit codes from sys-exec into standard POSIX 128+sig status codes.
pub fn xac_norm_rc(rc: i64) -> i64 {
    if (rc < 0) {
        al_wrap((128 + al_wrap((0 - rc))))
    } else {
        rc
    }
}

/// Relay captured child stdout and stderr verbatim to the CLI's own streams.
// !caps: (!io !fs)
pub fn xac_forward_io(out: String, err: String) -> Val {
    xac_write_stdout(out);
    xac_write_stderr(err);
    None
}

/// Encode a 4-bit nibble (0..15) as a lowercase hexadecimal ASCII byte.
pub fn xac_hex_nibble(v: i64) -> String {
    if (v < 10) {
        bytes_byte(al_wrap((48 + v)))
    } else {
        bytes_byte(al_wrap((87 + v)))
    }
}

/// Escape a single special or invalid byte into its JSON string escape sequence.
pub fn xac_json_esc_char(cc: i64) -> String {
    if (cc == 92) {
        "\\\\"
    } else if (cc == 34) {
        "\\\""
    } else if (cc == 10) {
        "\\n"
    } else if (cc == 13) {
        "\\r"
    } else if (cc == 9) {
        "\\t"
    } else {
        concat("\\u00", xac_hex_nibble(((cc >> 4) & 15)), xac_hex_nibble((cc & 15)))
    }
}

/// Check whether the byte at index i is in bounds and within the UTF-8 continuation range [lo, hi].
pub fn xac_cont_at_p(s: String, i: i64, n: i64, lo: i64, hi: i64) -> bool {
    ((i < n) && ((al_at(s, i) >= lo) && (al_at(s, i) <= hi)))
}

/// Length (2..4) of the strictly valid UTF-8 sequence starting at i whose lead
/// byte is >= 128, or 0 when the bytes there are not valid UTF-8 (overlong,
/// surrogate, > U+10FFFF, truncated, lone continuation).
pub fn xac_utf8_len(s: String, i: i64, n: i64) -> i64 {
    let c = al_at(s, i);
    if ((c >= 194) && (c <= 223)) {
        if al_truthy(&(xac_cont_at_p(s, al_wrap((i + 1)), n, 128, 191))) {
            2
        } else {
            0
        }
    } else if (c == 224) {
        if (al_truthy(&(xac_cont_at_p(s, al_wrap((i + 1)), n, 160, 191))) &&
            al_truthy(&(xac_cont_at_p(s, al_wrap((i + 2)), n, 128, 191)))) {
            3
        } else {
            0
        }
    } else if (c == 237) {
        if (al_truthy(&(xac_cont_at_p(s, al_wrap((i + 1)), n, 128, 159))) &&
            al_truthy(&(xac_cont_at_p(s, al_wrap((i + 2)), n, 128, 191)))) {
            3
        } else {
            0
        }
    } else if ((c >= 225) && (c <= 239)) {
        if (al_truthy(&(xac_cont_at_p(s, al_wrap((i + 1)), n, 128, 191))) &&
            al_truthy(&(xac_cont_at_p(s, al_wrap((i + 2)), n, 128, 191)))) {
            3
        } else {
            0
        }
    } else if (c == 240) {
        if (al_truthy(&(xac_cont_at_p(s, al_wrap((i + 1)), n, 144, 191))) &&
            al_truthy(&(xac_cont_at_p(s, al_wrap((i + 2)), n, 128, 191))) &&
            al_truthy(&(xac_cont_at_p(s, al_wrap((i + 3)), n, 128, 191)))) {
            4
        } else {
            0
        }
    } else if (c == 244) {
        if (al_truthy(&(xac_cont_at_p(s, al_wrap((i + 1)), n, 128, 143))) &&
            al_truthy(&(xac_cont_at_p(s, al_wrap((i + 2)), n, 128, 191))) &&
            al_truthy(&(xac_cont_at_p(s, al_wrap((i + 3)), n, 128, 191)))) {
            4
        } else {
            0
        }
    } else if ((c >= 241) && (c <= 243)) {
        if (al_truthy(&(xac_cont_at_p(s, al_wrap((i + 1)), n, 128, 191))) &&
            al_truthy(&(xac_cont_at_p(s, al_wrap((i + 2)), n, 128, 191))) &&
            al_truthy(&(xac_cont_at_p(s, al_wrap((i + 3)), n, 128, 191)))) {
            4
        } else {
            0
        }
    } else {
        0
    }
}

/// Valid UTF-8 passes through unchanged; every byte of an invalid sequence
/// becomes \u00XX; quote, backslash and controls are escaped.
pub fn xac_json_esc_loop(s: String, i: i64, n: i64, seg: i64, acc: XacStrList) -> String {
    if (i >= n) {
        let acc2 = if (i > seg) {
            cons((&s[seg..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)
        } else {
            acc
        };
        bytes_concat(reverse(acc2))
    } else {
        let cc = al_at(s, i);
        if (cc < 128) {
            if ((cc == 34) || (cc == 92) || (cc < 32)) {
                let acc2 = if (i > seg) {
                    cons((&s[seg..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)
                } else {
                    acc
                };
                xac_json_esc_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons(xac_json_esc_char(cc), acc2))
            } else {
                xac_json_esc_loop(s, al_wrap((i + 1)), n, seg, acc)
            }
        } else {
            let ul = xac_utf8_len(s, i, n);
            if (ul > 0) {
                xac_json_esc_loop(s, al_wrap((i + ul)), n, seg, acc)
            } else {
                let acc2 = if (i > seg) {
                    cons((&s[seg..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)
                } else {
                    acc
                };
                xac_json_esc_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons(xac_json_esc_char(cc), acc2))
            }
        }
    }
}

/// Escape an arbitrary byte string for safe inclusion inside a JSON string literal.
pub fn xac_json_esc(s: Val) -> String {
    if s.is_none() {
        ""
    } else {
        let n = s.len();
        if (n == 0) {
            ""
        } else {
            xac_json_esc_loop(s, 0, n, 0, None)
        }
    }
}

/// Wrap a JSON-escaped string in double quotes.
pub fn xac_json_str(s: Val) -> String {
    concat("\"", xac_json_esc(s), "\"")
}

/// Identify unsafe ASCII control bytes (NUL..US except tab/LF/CR, plus DEL) rejected in IPC/CLI inputs.
pub fn xac_bad_ctrl_byte_p(cc: i64) -> bool {
    ((cc == 127) || ((cc < 32) && (!((cc == 9) || (cc == 10) || (cc == 13)))))
}

/// Tail-recursively scan a string for disallowed ASCII control bytes.
pub fn xac_has_bad_ctrl_loop(s: String, i: i64, n: i64) -> bool {
    if (i >= n) {
        None
    } else if al_truthy(&(xac_bad_ctrl_byte_p(al_at(s, i)))) {
        true
    } else {
        xac_has_bad_ctrl_loop(s, al_wrap((i + 1)), n)
    }
}

/// Return true if a string contains any unsafe control byte that could corrupt IPC or generated code.
pub fn xac_has_bad_ctrl_p(s: Val) -> bool {
    if s.is_none() {
        None
    } else {
        xac_has_bad_ctrl_loop(s, 0, s.len())
    }
}

/// Identify any ASCII control byte (NUL..US including tab/LF/CR, plus DEL) forbidden in filesystem paths.
pub fn xac_bad_path_ctrl_byte_p(cc: i64) -> bool {
    ((cc < 32) || (cc == 127))
}

/// Tail-recursively scan a path string for disallowed ASCII control bytes (including tab/LF/CR).
pub fn xac_has_bad_path_ctrl_loop(s: String, i: i64, n: i64) -> bool {
    if (i >= n) {
        None
    } else if al_truthy(&(xac_bad_path_ctrl_byte_p(al_at(s, i)))) {
        true
    } else {
        xac_has_bad_path_ctrl_loop(s, al_wrap((i + 1)), n)
    }
}

/// Return true if a filesystem path contains any ASCII control byte (NUL..US or DEL).
pub fn xac_has_bad_path_ctrl_p(s: Val) -> bool {
    if s.is_none() {
        None
    } else {
        xac_has_bad_path_ctrl_loop(s, 0, s.len())
    }
}

/// Map a special byte to its Alien string literal escape sequence, dropping raw control bytes.
pub fn xac_lisp_esc_char(cc: i64) -> String {
    if (cc == 92) {
        "\\\\"
    } else if (cc == 34) {
        "\\\""
    } else if (cc == 10) {
        "\\n"
    } else if (cc == 13) {
        "\\r"
    } else if (cc == 9) {
        "\\t"
    } else {
        ""
    }
}

/// Tail-recursively accumulate escaped chunks for an Alien string literal.
pub fn xac_lisp_esc_loop(s: String, i: i64, n: i64, seg: i64, acc: XacStrList) -> String {
    if (i >= n) {
        let acc2 = if (i > seg) {
            cons((&s[seg..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)
        } else {
            acc
        };
        bytes_concat(reverse(acc2))
    } else {
        let cc = al_at(s, i);
        if ((cc == 34) || (cc == 92) || (cc < 32) || (cc == 127)) {
            let acc2 = if (i > seg) {
                cons((&s[seg..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)
            } else {
                acc
            };
            let rep = xac_lisp_esc_char(cc);
            let acc3 = (if (rep.len() > 0) { cons(rep, acc2) } else { acc2 });
            xac_lisp_esc_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), acc3)
        } else {
            xac_lisp_esc_loop(s, al_wrap((i + 1)), n, seg, acc)
        }
    }
}

/// Escape quotes, backslashes, and control bytes for embedding a string inside generated Alien source.
pub fn xac_lisp_esc(s: Val) -> String {
    if s.is_none() {
        ""
    } else {
        let n = s.len();
        if (n == 0) {
            ""
        } else {
            xac_lisp_esc_loop(s, 0, n, 0, None)
        }
    }
}

/// Format a string as a double-quoted Alien string literal.
pub fn xac_lisp_str(s: Val) -> String {
    concat("\"", xac_lisp_esc(s), "\"")
}

/// Tail-recursively escape embedded single quotes for POSIX single-quoted shell strings.
pub fn xac_sh_quote_loop(s: String, i: i64, n: i64, seg: i64, acc: XacStrList) -> String {
    if (i >= n) {
        let acc2 = if (i > seg) {
            cons((&s[seg..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)
        } else {
            acc
        };
        bytes_concat(reverse(acc2))
    } else if (al_at(s, i) == 39) {
        let acc2 = if (i > seg) {
            cons((&s[seg..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)
        } else {
            acc
        };
        xac_sh_quote_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons("'\\''", acc2))
    } else {
        xac_sh_quote_loop(s, al_wrap((i + 1)), n, seg, acc)
    }
}

/// Safely wrap a string in POSIX single quotes for shell commands and git textconv config.
pub fn xac_sh_quote(s: Val) -> String {
    if s.is_none() {
        "''"
    } else {
        concat("'", xac_sh_quote_loop(s, 0, s.len(), 0, None), "'")
    }
}

/// Test list membership by structural equality.
pub fn xac_list_contains_p<A>(xs: Vec<A>, target: A) -> bool {
    if xs.is_none() {
        None
    } else if (head(xs) == target) {
        true
    } else {
        xac_list_contains_p(tail(xs), target)
    }
}

/// Check whether a byte code is ASCII whitespace (space, tab, LF, CR).
pub fn xac_ws_byte_p(cc: i64) -> bool {
    ((cc == 32) || ((cc == 9) || ((cc == 10) || (cc == 13))))
}

/// Advance past leading ASCII whitespace to find the first non-blank index.
pub fn xac_trim_left(s: String, i: i64, n: i64) -> i64 {
    if (i >= n) {
        i
    } else if al_truthy(&(xac_ws_byte_p(al_at(s, i)))) {
        xac_trim_left(s, al_wrap((i + 1)), n)
    } else {
        i
    }
}

/// Retreat past trailing ASCII whitespace to find the trimmed exclusive end index.
pub fn xac_trim_right(s: String, lo: i64, hi: i64) -> i64 {
    if (hi <= lo) {
        lo
    } else if al_truthy(&(xac_ws_byte_p(al_at(s, al_wrap((hi - 1)))))) {
        xac_trim_right(s, lo, al_wrap((hi - 1)))
    } else {
        hi
    }
}

/// Strip leading and trailing ASCII whitespace, returning empty string for nil.
pub fn xac_trim(s: Val) -> String {
    if s.is_none() {
        ""
    } else {
        let n = s.len();
        let lo = xac_trim_left(s, 0, n);
        let hi = xac_trim_right(s, lo, n);
        (&s[lo..hi] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }
}

/// Check whether a string begins with the given prefix.
pub fn xac_starts_with_p(s: Val, pfx: Val) -> bool {
    if (s.is_none() || pfx.is_none()) {
        None
    } else {
        let sn = s.len();
        let pn = pfx.len();
        (
            (sn >= pn) &&
            ((&s[0..pn] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == pfx)
        )
    }
}

/// Compare needle bytes against haystack starting at pos.
pub fn xac_match_at_loop(hay: String, pos: i64, needle: String, j: i64, nlen: i64) -> bool {
    if (j >= nlen) {
        true
    } else if (al_at(hay, al_wrap((pos + j))) == al_at(needle, j)) {
        xac_match_at_loop(hay, pos, needle, al_wrap((j + 1)), nlen)
    } else {
        None
    }
}

/// Linearly scan haystack positions for the first occurrence of needle.
pub fn xac_str_find_loop(hay: String, pos: i64, maxpos: i64, needle: String, nlen: i64) -> i64 {
    if (pos > maxpos) {
        -1
    } else if al_truthy(&(xac_match_at_loop(hay, pos, needle, 0, nlen))) {
        pos
    } else {
        xac_str_find_loop(hay, al_wrap((pos + 1)), maxpos, needle, nlen)
    }
}

/// Find the first index of needle in hay at or after start, returning -1 if absent.
pub fn xac_str_find_from(hay: Val, needle: Val, start: i64) -> i64 {
    if (hay.is_none() || needle.is_none()) {
        -1
    } else {
        let hlen = hay.len();
        let nlen = needle.len();
        if (nlen == 0) {
            start
        } else if ((start < 0) || (al_wrap((start + nlen)) > hlen)) {
            -1
        } else {
            xac_str_find_loop(hay, start, al_wrap((hlen - nlen)), needle, nlen)
        }
    }
}

/// Return true if needle occurs anywhere in hay.
pub fn xac_str_contains_p(hay: Val, needle: Val) -> bool {
    (xac_str_find_from(hay, needle, 0) >= 0)
}

/// Scan forward to the next LF or CR line break, or end of string.
pub fn xac_find_nl(s: String, i: i64, n: i64) -> i64 {
    if (i >= n) {
        n
    } else {
        let cc = al_at(s, i);
        if ((cc == 10) || (cc == 13)) {
            i
        } else {
            xac_find_nl(s, al_wrap((i + 1)), n)
        }
    }
}

/// Advance past leading whitespace and blank lines before extracting an error summary.
pub fn xac_skip_ws_nl(s: String, i: i64, n: i64) -> i64 {
    if (i >= n) {
        i
    } else if al_truthy(&(xac_ws_byte_p(al_at(s, i)))) {
        xac_skip_ws_nl(s, al_wrap((i + 1)), n)
    } else {
        i
    }
}

/// Extract the headline diagnostic line before any Backtrace section, stripping a leading LispError prefix.
pub fn xac_first_err_line(s: Val) -> String {
    if s.is_none() {
        ""
    } else {
        let n = s.len();
        let st = xac_skip_ws_nl(s, 0, n);
        let s1 = (&s[st..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        let bt = xac_str_find_from(s1, "\nBacktrace:", 0);
        let s2 = if (bt >= 0) {
            (&s1[0..bt] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            s1
        };
        let nl = xac_find_nl(s2, 0, s2.len());
        let line = (&s2[0..nl] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        let ln = line.len();
        if ((ln >= 11) &&
            ((&line[0..11] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "LispError: ")) {
            (&line[11..ln] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            line
        }
    }
}

/// Map a compiler or runtime error message to a structured JSON diagnostic error kind.
pub fn xac_classify_err(msg: String) -> String {
    if al_truthy(&(xac_str_contains_p(msg, "Security error"))) {
        "security_error"
    } else if al_truthy(&(xac_str_contains_p(msg, "Module error"))) {
        "module_error"
    } else if (al_truthy(&(xac_str_contains_p(msg, "Type error"))) ||
        al_truthy(&(xac_str_contains_p(msg, "Strict type error"))) ||
        al_truthy(&(xac_str_contains_p(msg, "type error")))) {
        "type_error"
    } else if al_truthy(&(xac_str_contains_p(msg, "Capability error"))) {
        "capability_error"
    } else if (al_truthy(&(xac_str_contains_p(msg, "Pure error"))) ||
        al_truthy(&(xac_str_contains_p(msg, "Pure mode forbids")))) {
        "pure_error"
    } else if al_truthy(&(xac_str_contains_p(msg, "Contract violation"))) {
        "contract_violation"
    } else if (al_truthy(&(xac_str_contains_p(msg, "Non-exhaustive match"))) ||
        al_truthy(&(xac_str_contains_p(msg, "Match error")))) {
        "match_error"
    } else if (al_truthy(&(xac_str_contains_p(msg, "parse error"))) ||
        al_truthy(&(xac_str_contains_p(msg, "Parse error")))) {
        "parse_error"
    } else if (al_truthy(&(xac_str_contains_p(msg, "Unbound variable"))) ||
        al_truthy(&(xac_str_contains_p(msg, "Unbound function"))) ||
        al_truthy(&(xac_str_contains_p(msg, "Undefined function")))) {
        "name_error"
    } else {
        "runtime_error"
    }
}

/// Scan forward to the delimiter ending a function name inside an error diagnostic.
pub fn xac_fn_end_loop(s: String, i: i64, n: i64) -> i64 {
    if (i >= n) {
        i
    } else {
        let cc = al_at(s, i);
        if ((cc == 58) || (cc == 32) || (cc == 9) || (cc == 10) || (cc == 13) || (cc == 41) || (cc == 44)) {
            i
        } else {
            xac_fn_end_loop(s, al_wrap((i + 1)), n)
        }
    }
}

/// Parse the failing function name following 'in ' in a compiler or runtime error headline.
pub fn xac_extract_err_fn(msg: Val) -> String {
    if msg.is_none() {
        ""
    } else {
        let p0 = xac_str_find_from(msg, " in ", 0);
        let start = (if (p0 >= 0) { al_wrap((p0 + 4)) } else { (if al_truthy(&(xac_starts_with_p(msg, "in "))) { 3 } else { -1 }) });
        if (start < 0) {
            ""
        } else {
            let end = xac_fn_end_loop(msg, start, msg.len());
            if (end > start) {
                (&msg[start..end] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
            } else {
                ""
            }
        }
    }
}

/// Print a single-line JSON error envelope with stage, kind, function name, exit code, and elapsed ms.
// !caps: !io
pub fn xac_emit_json_err_fn(stage: String, msg: String, default_fn: String, rc: i64, t0: i64) -> i64 {
    let core = xac_first_err_line(msg);
    let kind = (if (stage == "cli") { "cli_error" } else { xac_classify_err(core) });
    let efn = xac_extract_err_fn(core);
    let fn_ = (if (efn.len() > 0) { efn } else { default_fn });
    let ms = xac_format_ms((sys_time_ns() - t0));
    print(
        bytes_concat(
            vec![
                "{\"ok\":false,\"stage\":",
                xac_json_str(stage),
                ",\"kind\":",
                xac_json_str(kind),
                ",\"fn\":",
                xac_json_str(fn_),
                ",\"error\":",
                xac_json_str(core),
                ",\"rc\":",
                rc.to_string(),
                ",\"ms\":",
                ms,
                "}"
            ]
        )
    );
    rc
}

/// Emit a JSON error envelope without a default function name.
// !caps: !io
pub fn xac_emit_json_err(stage: String, msg: String, rc: i64, t0: i64) -> i64 {
    xac_emit_json_err_fn(stage, msg, "", rc, t0)
}

/// Report a CLI error as structured JSON when --json is set, or as a stderr message otherwise.
// !caps: (!io !fs)
pub fn xac_err_opts(opts: XacOpts, stage: String, msg: String, rc: i64, t0: i64) -> i64 {
    if al_truthy(&(opts.get("json"))) {
        xac_emit_json_err(stage, msg, rc, t0)
    } else {
        xac_write_stderr(concat("xa_cli: error: ", msg, "\n"));
        rc
    }
}

/// Choose the best available failure message, preferring non-empty stderr, then stdout, then a fallback.
pub fn xac_pick_err_msg(out: String, err: String, fallback: String) -> String {
    let te = xac_trim(err);
    if (te.len() > 0) {
        err
    } else {
        let to = xac_trim(out);
        if (to.len() > 0) {
            out
        } else {
            fallback
        }
    }
}

/// Scan newline-separated output for the first line matching a Lean diagnostic needle (`: error:`, `: warning:`, `sorryAx`).
pub fn xac_find_line_with(s: String, pos: i64, n: i64, needle: String) -> Val {
    if (pos >= n) {
        None
    } else {
        let nl = xac_find_nl(s, pos, n);
        let line = xac_trim((&s[pos..nl] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
        let nxt = (if (nl < n) { al_wrap((nl + 1)) } else { n });
        if ((line.len() > 0) && al_truthy(&(xac_str_contains_p(line, needle)))) {
            line
        } else {
            xac_find_line_with(s, nxt, n, needle)
        }
    }
}

/// Pick the actual Lean 4 error/warning diagnostic line ahead of informational `#print axioms` stdout lines.
pub fn xac_pick_lean_err_msg(out: String, err: String, fallback: String) -> String {
    let full = concat(err, "\n", out);
    al_or(
        xac_find_line_with(full, 0, full.len(), ": error:"),
        || al_or(
            xac_find_line_with(full, 0, full.len(), "error:"),
            || al_or(
                xac_find_line_with(full, 0, full.len(), "sorryAx"),
                || al_or(
                    xac_find_line_with(full, 0, full.len(), ": warning:"),
                    || xac_pick_err_msg(out, err, fallback)
                )
            )
        )
    )
}

/// Format a nanosecond duration as milliseconds rounded to one decimal place.
pub fn xac_format_ms(dt_ns: i64) -> String {
    let safe_dt = (if (dt_ns < 0) { 0 } else { dt_ns });
    let tenths = al_div((safe_dt + 50000), 100000);
    let whole = al_div(tenths, 10);
    let frac = al_mod(tenths, 10);
    concat(whole.to_string(), ".", frac.to_string())
}

/// Tail-recursively parse unsigned base-10 ASCII digits in signed 61-bit fixnum range, returning nil on non-digits or overflow.
pub fn xac_parse_uint_loop(s: String, i: i64, n: i64, acc: i64) -> Val {
    if (i >= n) {
        acc
    } else {
        let c = al_at(s, i);
        if ((c >= 48) && (c <= 57)) {
            let d = al_wrap((c - 48));
            if ((acc > 115292150460684697) || ((acc == 115292150460684697) && (d > 5))) {
                None
            } else {
                xac_parse_uint_loop(s, al_wrap((i + 1)), n, al_wrap((al_wrap((acc * 10)) + d)))
            }
        } else {
            None
        }
    }
}

/// Parse a non-empty unsigned decimal integer string for numeric CLI flags and PIDs.
pub fn xac_parse_uint(s: Val) -> Val {
    if (s.is_none() || (!stringp(s))) {
        None
    } else {
        let n = s.len();
        if (n == 0) {
            None
        } else {
            xac_parse_uint_loop(s, 0, n, 0)
        }
    }
}

/// Scan backward to find the last '/' separator in a path, or -1 if none.
pub fn xac_last_slash(s: String, i: i64) -> i64 {
    if (i < 0) {
        -1
    } else if (al_at(s, i) == 47) {
        i
    } else {
        xac_last_slash(s, al_wrap((i - 1)))
    }
}

/// Return the parent directory portion of a POSIX path.
pub fn xac_dirname(path: String) -> String {
    let n = path.len();
    let idx = xac_last_slash(path, al_wrap((n - 1)));
    if (idx < 0) {
        "."
    } else if (idx == 0) {
        "/"
    } else {
        (&path[0..idx] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }
}

/// Join a directory and filename with a single slash separator.
pub fn xac_path_join(dir: String, name: String) -> String {
    let n = dir.len();
    if (n == 0) {
        name
    } else if (al_at(dir, -1) == 47) {
        concat(dir, name)
    } else {
        concat(dir, "/", name)
    }
}

/// Test whether a CLI token starts with '-', indicating an option flag.
pub fn xac_starts_with_dash(s: String) -> bool {
    ((s.len() > 0) && (al_at(s, 0) == 45))
}

/// Probe sys-stat under xa-try, returning nil on I/O errors (e.g. EACCES, ELOOP) so CLI file checks emit diagnostics.
// !caps: (!fs-ro !try)
pub fn xac_try_stat(path: String) -> Val {
    let r = xa_try(
        (|| {
            sys_stat(path)
        })
    );
    if al_eq(al_at(r, 0), sym("ok")) {
        al_at(r, 1)
    } else {
        None
    }
}

/// Probe sys-lstat under xa-try, returning nil on I/O errors (e.g. EACCES, ELOOP) so symlink/path checks fail closed.
// !caps: (!fs-ro !try)
pub fn xac_try_lstat(path: String) -> Val {
    let r = xa_try(
        (|| {
            sys_lstat(path)
        })
    );
    if al_eq(al_at(r, 0), sym("ok")) {
        al_at(r, 1)
    } else {
        None
    }
}

/// Read a file under xa-try, returning `(cons t bytes)` or `(cons nil err-msg)` so CLI/JSON modes never backtrace on EACCES.
// !caps: (!fs-ro !try)
pub fn xac_try_read_file(path: String) -> XacResult<Val> {
    let r = xa_try(
        (|| {
            read_file(path)
        })
    );
    if (vecp(r) && al_eq(al_at(r, 0), sym("ok"))) {
        cons(true, al_at(r, 1))
    } else {
        cons(None, concat("cannot read file: ", path))
    }
}

/// Check via sys-stat that a path exists and is a regular file (S_IFREG).
// !caps: (!fs-ro !try)
pub fn xac_regular_file_p(path: String) -> bool {
    let st = xac_try_stat(path);
    ((!st.is_none()) && ((!(al_truthy(&(nth(3, st))))) && ((nth(2, st) & 61440) == 32768)))
}

/// Check via sys-stat that a non-directory path has at least one execute permission bit.
// !caps: (!fs-ro !try)
pub fn xac_executable_p(path: String) -> bool {
    let st = xac_try_stat(path);
    ((!st.is_none()) && ((!(al_truthy(&(nth(3, st))))) && (!((nth(2, st) & 73) == 0))))
}

/// Return a file's byte length from sys-stat, or 0 if stat fails.
// !caps: (!fs-ro !try)
pub fn xac_file_size(path: String) -> i64 {
    al_list_head_or(xac_try_stat(path), 0)
}

/// Check whether a path is non-empty and starts with '/'.
pub fn xac_abs_path_p(p: Val) -> bool {
    ((!p.is_none()) && ((p.len() > 0) && (al_at(p, 0) == 47)))
}

/// Check via a precomputed sys-stat tuple whether a path is a regular file (S_IFREG).
// local
fn xac_stat_regular_p(st: Val) -> bool {
    ((!st.is_none()) && ((!(al_truthy(&(nth(3, st))))) && ((nth(2, st) & 61440) == 32768)))
}

/// Check via a precomputed sys-stat tuple whether a path is an executable regular file (S_IFREG + x-bit).
// local
fn xac_stat_regular_exec_p(st: Val) -> bool {
    if (!st.is_none()) {
        if (!(al_truthy(&(nth(3, st))))) {
            {
                let mode = nth(2, st);
                (((mode & 61440) == 32768) && (!((mode & 73) == 0)))
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Check via a single sys-stat that a path exists, is a regular file (S_IFREG), and has an execute bit.
// !caps: (!fs-ro !try)
pub fn xac_regular_exec_p(path: String) -> bool {
    xac_stat_regular_exec_p(xac_try_stat(path))
}

/// Return (path . stat-tuple) for the first absolute, regular, executable path from a candidate list, or nil.
// local
// !caps: (!fs-ro !try)
fn xac_probe_exec_st(paths: XacStrList) -> Val {
    if paths.is_none() {
        None
    } else {
        let p = head(paths);
        if al_truthy(&(xac_abs_path_p(p))) {
            let st = xac_try_stat(p);
            if al_truthy(&(xac_stat_regular_exec_p(st))) {
                cons(p, st)
            } else {
                xac_probe_exec_st(tail(paths))
            }
        } else {
            xac_probe_exec_st(tail(paths))
        }
    }
}

/// Return the first absolute, regular, executable path from a candidate list.
// !caps: (!fs-ro !try)
pub fn xac_probe_exec(paths: XacStrList) -> Val {
    let hit = xac_probe_exec_st(paths);
    if hit.is_none() {
        None
    } else {
        head(hit)
    }
}

/// Security: only absolute $PATH entries without "."/".." segments are searched (never `command -v`, which in bash's
/// POSIX mode turns an empty or "." entry into "$PWD/./tool"), so a CWD-relative or repo-planted tool is never run.
// !caps: (!fs-ro !exec !try)
pub fn xac_which(name: String) -> Val {
    let ex = sys_exec(
        vec![
            "/bin/sh",
            "-c",
            "set -f; unset -f printf test 2>/dev/null; case \"$1\" in ''|*/*) exit 1;; esac; IFS=:; for _d in $PATH; do case \"$_d\" in /*) ;; *) continue;; esac; case \"$_d/\" in */./*|*/../*) continue;; esac; _p=\"$_d/$1\"; if [ -f \"$_p\" ] && [ -x \"$_p\" ]; then printf %s \"$_p\"; exit 0; fi; done; exit 1",
            "_",
            name
        ],
        ""
    );
    let rc = nth(0, ex);
    let out = xac_trim(nth(1, ex));
    if ((rc == 0) && al_truthy(&(xac_abs_path_p(out))) && al_truthy(&(xac_executable_p(out)))) {
        out
    } else {
        None
    }
}

/// POSIX shell trust predicates for tool discovery (the lib/sh.aln policy): same-named shell functions are unset
/// and external tools run with PATH pinned; upg_ok/chk/anc_ok vet ownership and writability of every ancestor up to /,
/// chk_hit vets a hit and its readlink -f target, and path_hit prints the first vetted absolute-$PATH match.
pub fn xac_sh_trust_fns() -> String {
    "set -f; unset -f ls id getent readlink printf test 2>/dev/null; upg_ok() { u=$(PATH=/usr/bin:/bin id -un 2>/dev/null) || return 1; [ \"$1\" = \"$u\" ] || return 1; ent=$(PATH=/usr/bin:/bin getent group \"$1\" 2>/dev/null) || return 1; mem=\"${ent##*:}\"; [ -z \"$mem\" ] || [ \"$mem\" = \"$u\" ]; }; chk() { [ -O \"$1\" ] || return 1; m=$(PATH=/usr/bin:/bin ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ????????w*) return 1;; ?????w*) set -- \"$1\" $m; upg_ok \"$5\" || return 1;; esac; return 0; }; anc_ok() { d=\"$1\"; while :; do m=$(PATH=/usr/bin:/bin ls -ldL -- \"$d\" 2>/dev/null) || return 1; case \"$m\" in ????????w[tT]*) ;; ????????w*) return 1;; ?????w*) set -- \"$d\" $m; upg_ok \"$5\" || return 1; d=\"$1\";; esac; [ \"$d\" = / ] && return 0; n=\"${d%/*}\"; [ -n \"$n\" ] || n=/; d=\"$n\"; done; }; no_ww() { m=$(PATH=/usr/bin:/bin ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ????????w*) return 1;; esac; return 0; }; under_home() { case \"$HOME\" in /*) ;; *) return 1;; esac; h=\"$HOME\"; while [ \"${#h}\" -gt 1 ]; do case \"$h\" in */) h=\"${h%/}\";; *) break;; esac; done; [ \"$h\" != \"/\" ] || return 1; case \"$1\" in \"$h\"|\"$h\"/*) return 0;; esac; rh=$(PATH=/usr/bin:/bin readlink -f -- \"$h\" 2>/dev/null || true); rp=$(PATH=/usr/bin:/bin readlink -f -- \"$1\" 2>/dev/null || true); if [ -n \"$rh\" ] && [ \"$rh\" != \"/\" ] && [ -n \"$rp\" ]; then case \"$rp\" in \"$rh\"|\"$rh\"/*) return 0;; esac; fi; return 1; }; chk_hit() { [ -f \"$1\" ] && [ -x \"$1\" ] || return 1; hd=\"${1%/*}\"; [ -n \"$hd\" ] || hd=\"/\"; no_ww \"$hd\" && no_ww \"$1\" && anc_ok \"$hd\" || return 1; rp=$(PATH=/usr/bin:/bin readlink -f -- \"$1\" 2>/dev/null) || return 1; [ -n \"$rp\" ] || return 1; rhd=\"${rp%/*}\"; [ -n \"$rhd\" ] || rhd=\"/\"; no_ww \"$rhd\" && no_ww \"$rp\" && anc_ok \"$rhd\" || return 1; if under_home \"$1\"; then chk \"$hd\" && chk \"$1\" || return 1; fi; if under_home \"$rp\"; then chk \"$rhd\" && chk \"$rp\" || return 1; fi; return 0; }; path_hit() ( _ifs=\"$IFS\"; IFS=:; set -f; for _d in $PATH; do IFS=\"$_ifs\"; case \"$_d\" in /*) ;; *) continue;; esac; case \"$_d/\" in */./*|*/../*) continue;; esac; _p=\"$_d/$1\"; if [ -f \"$_p\" ] && [ -x \"$_p\" ] && chk_hit \"$_p\"; then printf '%s' \"$_p\"; exit 0; fi; done; exit 1 )"
}

/// Strip trailing '/' characters from a non-root path so lstat inspects the link itself.
pub fn xac_strip_trailing_slashes_loop(p: String, hi: i64) -> String {
    if ((hi > 1) && (al_at(p, al_wrap((hi - 1))) == 47)) {
        xac_strip_trailing_slashes_loop(p, al_wrap((hi - 1)))
    } else {
        (&p[0..hi] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }
}

/// Return path with any redundant trailing slashes removed while preserving root "/".
pub fn xac_strip_trailing_slashes(p: String) -> String {
    let n = p.len();
    if (n <= 1) {
        p
    } else {
        xac_strip_trailing_slashes_loop(p, n)
    }
}

/// Check via sys-lstat whether a path entry itself is a symbolic link (S_IFLNK = 0120000).
// !caps: (!fs-ro !try)
pub fn xac_lstat_symlink_p(p: String) -> bool {
    let st = xac_try_lstat(p);
    ((!st.is_none()) && ((nth(2, st) & 61440) == 40960))
}

/// Check via sys-lstat whether a path entry itself is a non-symlink regular file (S_IFREG = 0100000).
// !caps: (!fs-ro !try)
pub fn xac_lstat_regular_p(p: String) -> bool {
    let st = xac_try_lstat(p);
    ((!st.is_none()) && ((nth(2, st) & 61440) == 32768))
}

/// Tail-recursively split a path string on '/' into non-empty path segments.
pub fn xac_split_path_segs_loop(s: String, i: i64, n: i64, start: i64, acc: XacStrList) -> XacStrList {
    if (i >= n) {
        reverse(
            if (i > start) {
                cons((&s[start..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)
            } else {
                acc
            }
        )
    } else if (al_at(s, i) == 47) {
        let acc2 = if (i > start) {
            cons((&s[start..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)
        } else {
            acc
        };
        xac_split_path_segs_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), acc2)
    } else {
        xac_split_path_segs_loop(s, al_wrap((i + 1)), n, start, acc)
    }
}

/// Split a POSIX path into its non-empty '/' delimited segments.
pub fn xac_split_path_segs(s: String) -> XacStrList {
    xac_split_path_segs_loop(s, 0, s.len(), 0, None)
}

/// Pop the last component of a canonical absolute path, clamping at root "/".
pub fn xac_path_parent(cur: String) -> String {
    let n = cur.len();
    if (n <= 1) {
        "/"
    } else {
        let idx = xac_last_slash(cur, al_wrap((n - 1)));
        if (idx <= 0) {
            "/"
        } else {
            (&cur[0..idx] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        }
    }
}

/// Walk canonical path segments via sys-lstat and sys-readlink (capped at 40 hops), matching readlink -f or -m.
// !caps: (!fs-ro !try)
pub fn xac_realpath_loop(cur: String, segs: XacStrList, hops: i64, allow_missing: bool, trail: bool) -> Val {
    if (hops > 40) {
        None
    } else if segs.is_none() {
        if ((!al_truthy(&(allow_missing))) && al_truthy(&(trail)) && (!(cur == "/"))) {
            let st = xac_try_lstat(cur);
            if ((!st.is_none()) && (nth(3, st)).is_none()) {
                None
            } else {
                cur
            }
        } else {
            cur
        }
    } else {
        let seg = head(segs);
        let rem = tail(segs);
        if ((seg == "") || (seg == ".")) {
            xac_realpath_loop(cur, rem, hops, allow_missing, trail)
        } else if (seg == "..") {
            xac_realpath_loop(xac_path_parent(cur), rem, hops, allow_missing, trail)
        } else {
            let next_p = (if (cur == "/") { concat("/", seg) } else { concat(cur, "/", seg) });
            let st = xac_try_lstat(next_p);
            if ((!st.is_none()) && ((nth(2, st) & 61440) == 40960)) {
                let target = sys_readlink(next_p);
                if (target.is_none() || (target.len() == 0) || al_truthy(&(xac_has_bad_ctrl_p(target)))) {
                    None
                } else {
                    let ttrail = ((target.len() > 1) && (al_at(target, -1) == 47));
                    let tsegs = xac_split_path_segs(target);
                    let ntrail = (if rem.is_none() { (if al_truthy(&(trail)) { trail } else { ttrail }) } else { trail });
                    let base = (if al_truthy(&(xac_abs_path_p(target))) { "/" } else { cur });
                    xac_realpath_loop(base, append(tsegs, rem), al_wrap((hops + 1)), allow_missing, ntrail)
                }
            } else if al_truthy(&(allow_missing)) {
                xac_realpath_loop(next_p, rem, hops, true, trail)
            } else if rem.is_none() {
                xac_realpath_loop(next_p, None, hops, None, trail)
            } else if ((!st.is_none()) && (!((nth(3, st)).is_none()))) {
                xac_realpath_loop(next_p, rem, hops, None, trail)
            } else {
                None
            }
        }
    }
}

/// Canonicalize path using native syscalls without forking; allow-missing selects readlink -m vs -f rules.
// !caps: (!fs-ro !try)
pub fn xac_realpath_core(path: Val, allow_missing: bool) -> Val {
    if (path.is_none() || (path.len() == 0) || al_truthy(&(xac_has_bad_ctrl_p(path)))) {
        None
    } else {
        let trail = ((path.len() > 1) && (al_at(path, -1) == 47));
        let abs_p = if al_truthy(&(xac_abs_path_p(path))) {
            path
        } else {
            {
                let cwd = xac_current_dir();
                if cwd.is_none() {
                    None
                } else {
                    xac_path_join(cwd, path)
                }
            }
        };
        if abs_p.is_none() {
            None
        } else {
            xac_realpath_loop("/", xac_split_path_segs(abs_p), 0, allow_missing, trail)
        }
    }
}

/// Canonical absolute path of PATH (symlinks resolved, matching readlink -f) or nil.
// !caps: (!fs-ro !try)
pub fn xac_realpath(path: Val) -> Val {
    xac_realpath_core(path, None)
}

/// Canonical absolute path of PATH allowing missing components (matching readlink -m) or nil.
// !caps: (!fs-ro !try)
pub fn xac_realpath_missing(path: Val) -> Val {
    xac_realpath_core(path, true)
}

/// Directory of the running binary, read from /proc/self/exe without forking (Linux, never argv[0]/CWD); without
/// /proc (macOS) an absolute argv[0], or a relative one containing '/' (`build/alien`) canonicalized against the CWD.
// !caps: (!fs-ro !try)
pub fn xac_real_self_dir(argv0: String) -> String {
    let out = sys_readlink("/proc/self/exe");
    if ((!out.is_none()) && (out.len() > 1) && al_truthy(&(xac_abs_path_p(out)))) {
        xac_dirname(out)
    } else if al_truthy(&(xac_abs_path_p(argv0))) {
        xac_dirname(argv0)
    } else if ((argv0.len() > 0) && (string_find(argv0, "/", 0) >= 0)) {
        let rp = xac_realpath(argv0);
        if (stringp(rp) && al_truthy(&(xac_abs_path_p(rp)))) {
            xac_dirname(rp)
        } else {
            ""
        }
    } else {
        ""
    }
}

/// Zero-fork macOS host probe for the BSD userland and Apple OS symlink rules: no /proc and the SystemVersion.plist
/// every macOS install ships is a regular file, so every Linux code path stays unchanged.
// !caps: (!fs-ro !try)
pub fn xac_host_is_macos_p() -> bool {
    if xac_try_lstat("/proc/self").is_none() {
        xac_regular_file_p("/System/Library/CoreServices/SystemVersion.plist")
    } else {
        None
    }
}

/// Physical directory ("/private/tmp" or "/private/var") behind the two root-owned Apple OS symlinks /tmp and /var
/// on a macOS host, or nil for every other path, link target or host (which the symlink guards keep refusing).
// !caps: (!fs-ro !try)
pub fn xac_apple_os_symlink_target(p: String) -> Val {
    if (((p == "/tmp") || (p == "/var")) && al_truthy(&(xac_host_is_macos_p()))) {
        let r = xa_try(
            (|| {
                sys_readlink(p)
            })
        );
        let tg = (if al_eq(al_at(r, 0), sym("ok")) { al_at(r, 1) } else { None });
        let phys = concat("/private", p);
        if (stringp(tg) &&
            ((tg == concat("private", p)) || (tg == phys)) &&
            (!al_truthy(&(xac_lstat_symlink_p("/private")))) &&
            (!al_truthy(&(xac_lstat_symlink_p(phys)))) &&
            al_truthy(&(xac_dir_p(phys)))) {
            phys
        } else {
            None
        }
    } else {
        None
    }
}

/// POSIX shell prelude for macOS-reachable scripts (GNU coreutils on Linux, BSD userland on macOS): `st FMT ARGS`
/// runs GNU `stat -c FMT` or the BSD `stat -f` translation (%a %h %Y %Z %s %f %A), `cm_d` applies a directory mode
/// clearing setgid (GNU 5-digit form), `mv_t` replaces a non-directory (`mv -fT` / `mv -fh`), `cp_mode` copies a
/// mode (`chmod --reference`), `os_lnk` admits only the Apple /tmp and /var root symlinks, `sha256_` hashes stdin.
pub fn xac_sh_portable_fns() -> String {
    "xp_bsd() { [ ! -e /proc/self ] && [ -f /System/Library/CoreServices/SystemVersion.plist ]; }; st() { _sf=$1; shift; if ! xp_bsd; then stat -c \"$_sf\" \"$@\"; return; fi; _so=; _sa=0; while [ -n \"$_sf\" ]; do case $_sf in %a*) _so=\"$_so@%Mp%Lp\"; _sa=1;; %h*) _so=\"$_so%l\";; %Y*) _so=\"$_so%m\";; %Z*) _so=\"$_so%c\";; %s*) _so=\"$_so%z\";; %f*) _so=\"$_so%Xp\";; %A*) _so=\"$_so%Sp\";; %?*) _so=\"$_so${_sf%\"${_sf#??}\"}\";; *) _so=\"$_so${_sf%\"${_sf#?}\"}\"; _sf=${_sf#?}; continue;; esac; _sf=${_sf#??}; done; if [ \"$_sa\" = 0 ]; then stat -f \"$_so\" \"$@\"; return; fi; _sr=$(stat -f \"$_so\" \"$@\") || return 1; printf '%s\\n' \"$_sr\" | sed 's/@0*\\([0-7]\\)/\\1/g'; }; cm_d() { chmod -- \"0$1\" \"$2\" 2>/dev/null || chmod -- \"$1\" \"$2\"; }; mv_t() { if xp_bsd; then if [ -d \"$2\" ] && [ ! -L \"$2\" ]; then return 1; fi; mv -fh -- \"$1\" \"$2\"; else mv -fT -- \"$1\" \"$2\"; fi; }; cp_mode() { if xp_bsd; then _cm=$(stat -f %Mp%Lp -- \"$1\") && chmod -- \"$_cm\" \"$2\"; else chmod --reference=\"$1\" -- \"$2\"; fi; }; os_lnk() { case $1 in /tmp|/var) ;; *) return 1;; esac; xp_bsd || return 1; _ot=$(readlink -- \"$1\" 2>/dev/null) || return 1; case $_ot in \"private$1\"|\"/private$1\") ;; *) return 1;; esac; [ ! -L /private ] && [ -d \"/private$1\" ] && [ ! -L \"/private$1\" ]; }; sha256_() { if xp_bsd; then shasum -a 256; else sha256sum; fi; }; "
}

/// Join a candidate binary name onto dir only when dir is an absolute path.
pub fn xac_abs_join(dir: String, name: String) -> String {
    if al_truthy(&(xac_abs_path_p(dir))) {
        xac_path_join(dir, name)
    } else {
        ""
    }
}

/// Tail-recursively join candidate tool binary names onto an absolute directory path.
pub fn xac_join_all_loop(dir: String, names: XacStrList, acc: XacStrList) -> XacStrList {
    if names.is_none() {
        reverse(acc)
    } else {
        xac_join_all_loop(dir, tail(names), cons(xac_abs_join(dir, head(names)), acc))
    }
}

/// NOTE: the "self-dir" parameter threaded through the CLI is really argv[0]; the
/// real directory of the running binary is computed lazily via /proc/$PPID/exe.
/// Map candidate tool binary names onto an absolute directory path for sibling probing.
pub fn xac_join_all(dir: String, names: XacStrList) -> XacStrList {
    xac_join_all_loop(dir, names, None)
}

/// The real executable (kernel view, symlinks resolved) is always consulted first;
/// argv0 is only a fallback when /proc is unavailable.  Never trust a dir next to a symlink.
/// Returns (path . stat-tuple-or-nil), or nil if no tool is found.
// local
// !caps: (!fs-ro !exec !try)
fn xac_find_tool_st(argv0: String, names: XacStrList) -> Val {
    let d = xac_real_self_dir(argv0);
    let hit = xac_probe_exec_st(xac_join_all(d, names));
    if (!hit.is_none()) {
        hit
    } else {
        let w = xac_which_first(names);
        if w.is_none() {
            None
        } else {
            cons(w, None)
        }
    }
}

/// Resolve a sibling tool next to the running binary or via trusted PATH lookup.
// !caps: (!fs-ro !exec !try)
pub fn xac_find_tool(argv0: String, names: XacStrList) -> Val {
    let hit = xac_find_tool_st(argv0, names);
    if hit.is_none() {
        None
    } else {
        head(hit)
    }
}

/// Resolve the first candidate tool name available via trusted absolute PATH lookup.
// !caps: (!fs-ro !exec !try)
pub fn xac_which_first(names: XacStrList) -> Val {
    if names.is_none() {
        None
    } else {
        let hit = xac_which(head(names));
        if (!hit.is_none()) {
            hit
        } else {
            xac_which_first(tail(names))
        }
    }
}

/// Read $TMPDIR without forking via /proc/self/environ, defaulting to /tmp when unset or empty.
// local
// !caps: (!fs-ro !exec !try)
fn xac_tmp_base() -> String {
    let td = xac_getenv("TMPDIR");
    if (stringp(td) && (td.len() > 0)) {
        td
    } else {
        "/tmp"
    }
}

/// Create a mode-0700 private temporary directory under $TMPDIR or /tmp using a single mktemp exec when possible.
// !caps: (!fs-ro !exec !try)
pub fn xac_mktemp_dir(pfx: String) -> XacResult<String> {
    let template = xac_path_join(xac_tmp_base(), concat(pfx, ".XXXXXX"));
    let ex = sys_exec(vec!["mktemp", "-d", "--", template], "");
    let rc = nth(0, ex);
    let out = xac_trim(nth(1, ex));
    if ((rc == 0) && (out.len() > 0)) {
        let st = xac_try_lstat(out);
        if ((!st.is_none()) && ((nth(2, st) & 4095) == 448)) {
            cons(true, out)
        } else {
            let ch0 = sys_exec(vec!["chmod", "--", "00700", out], "");
            let ch = (if (nth(0, ch0) == 0) { ch0 } else { sys_exec(vec!["chmod", "--", "0700", out], "") });
            if (nth(0, ch) == 0) {
                cons(true, out)
            } else {
                xac_rm_temp_dir(out);
                cons(None, "failed to create private temporary directory")
            }
        }
    } else {
        cons(None, "failed to create private temporary directory")
    }
}

/// Recursively delete a temporary directory created by the CLI.
// !caps: !exec
pub fn xac_rm_temp_dir(dir: Val) -> Val {
    if ((!dir.is_none()) && (dir.len() > 0)) {
        let _ = sys_exec(vec!["/bin/rm", "-rf", "--", dir], "");
        None
    } else {
        None
    }
}

/// Return true when every byte of s is an ASCII hex digit or '-'.
// local
fn xac_uuid_chars_p(s: String, i: i64, n: i64) -> bool {
    if (i >= n) {
        true
    } else {
        let c = al_at(s, i);
        if (((c >= 48) && (c <= 57)) || ((c >= 97) && (c <= 102)) || ((c >= 65) && (c <= 70)) || (c == 45)) {
            xac_uuid_chars_p(s, al_wrap((i + 1)), n)
        } else {
            None
        }
    }
}

/// Read a 36-byte kernel CSPRNG UUID from /proc/sys/kernel/random/uuid without forking, or nil if unavailable.
// local
// !caps: (!fs-ro !try)
fn xac_read_proc_uuid() -> Val {
    let r = xa_try(
        (|| {
            read_file("/proc/sys/kernel/random/uuid")
        })
    );
    if (!(al_eq(al_at(r, 0), sym("ok")))) {
        None
    } else {
        let s = xac_trim(al_at(r, 1));
        let n = s.len();
        if ((n >= 36) && (n <= 64) && al_truthy(&(xac_uuid_chars_p(s, 0, n)))) {
            s
        } else {
            None
        }
    }
}

/// Read the effective UID from procfs, or return nil if it cannot be established without a fork.
// local
// !caps: (!fs-ro !try)
fn xac_proc_euid() -> Val {
    let r = xa_try(
        (|| {
            read_file("/proc/self/status")
        })
    );
    if (!(al_eq(al_at(r, 0), sym("ok")))) {
        None
    } else {
        let txt = al_at(r, 1);
        let n = txt.len();
        let pos = string_find(txt, "\nUid:\t", 0);
        if (pos < 0) {
            None
        } else {
            let p0 = al_wrap((pos + 6));
            let t1 = bytes_find_byte(txt, p0, 9);
            if ((t1 < 0) || (al_wrap((t1 + 1)) >= n)) {
                None
            } else {
                let p1 = al_wrap((t1 + 1));
                let t2 = bytes_find_byte(txt, p1, 9);
                let euid = if (t2 > p1) {
                    (&txt[p1..t2] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                } else {
                    ""
                };
                if ((euid.len() > 0) && al_truthy(&(xac_all_digits_p(euid)))) {
                    euid
                } else {
                    None
                }
            }
        }
    }
}

/// Restrict the pre-created staging-file path to callers proven not to be root.
// local
// !caps: (!fs-ro !try)
fn xac_proc_euid_nonzero_p() -> bool {
    let euid = xac_proc_euid();
    (if al_truthy(&(euid)) { (!(euid == "0")) } else { None })
}

/// Check whether Linux kernel fs.protected_symlinks is enabled ("1") via /proc without forking.
// local
// !caps: (!fs-ro !try)
fn xac_protected_symlinks_p() -> bool {
    let r = xa_try(
        (|| {
            read_file("/proc/sys/fs/protected_symlinks")
        })
    );
    (al_eq(al_at(r, 0), sym("ok")) && (xac_trim(al_at(r, 1)) == "1"))
}

/// Verify dir is safe for a pre-created mode-0600 CSPRNG staging file without a staging subdirectory:
/// standard root-owned sticky temp dirs (/tmp, /var/tmp, /dev/shm) verified via lstat (non-symlink + sticky bit)
/// under a non-root EUID with kernel protected_symlinks enabled, or a non-group/world-writable dir under a non-root EUID.
// local
// !caps: (!fs-ro !try)
fn xac_staging_dir_safe_for_file_p(dir: String) -> bool {
    if ((dir == "/tmp") || (dir == "/var/tmp") || (dir == "/dev/shm")) {
        let st = xac_try_lstat(dir);
        if (!st.is_none()) {
            if (!((nth(3, st)).is_none())) {
                {
                    let mode = nth(2, st);
                    if ((mode & 61440) == 16384) {
                        if (!((mode & 512) == 0)) {
                            (if al_truthy(&(xac_proc_euid_nonzero_p())) { xac_protected_symlinks_p() } else { None })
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
        let st = xac_try_stat(dir);
        if (!st.is_none()) {
            if (!((nth(3, st)).is_none())) {
                {
                    let mode = nth(2, st);
                    if ((mode & 61440) == 16384) {
                        (if ((mode & 18) == 0) { xac_proc_euid_nonzero_p() } else { None })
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

/// Write a private mode-0600 staging file with a kernel CSPRNG name, or return nil for directory staging.
// local
// !caps: (!fs !try)
fn xac_alloc_staging_file(dir: String, body: String) -> Val {
    if ((dir.len() == 0) || (!al_truthy(&(xac_staging_dir_safe_for_file_p(dir))))) {
        None
    } else {
        let uuid = xac_read_proc_uuid();
        if uuid.is_none() {
            None
        } else {
            let path = xac_path_join(dir, concat(".alien-build.", uuid));
            if (!xac_try_lstat(path).is_none()) {
                None
            } else {
                let w = xa_try(
                    (|| {
                        bytes_write_file(body, path, 384)
                    })
                );
                if (!(al_eq(al_at(w, 0), sym("ok")))) {
                    let st_fail = xac_try_lstat(path);
                    if ((!st_fail.is_none()) && (nth(3, st_fail)).is_none() && ((nth(2, st_fail) & 61440) == 32768)) {
                        let _ = xa_try(
                            (|| {
                                sys_unlink(path)
                            })
                        );
                        None
                    } else {
                        None
                    }
                } else {
                    let st = xac_try_lstat(path);
                    if ((!st.is_none()) &&
                        (nth(3, st)).is_none() &&
                        ((nth(2, st) & 61440) == 32768) &&
                        (nth(0, st) == body.len()) &&
                        ((nth(2, st) & 511) == 384)) {
                        cons(sym("file"), path)
                    } else {
                        if ((!st.is_none()) && (nth(3, st)).is_none() && ((nth(2, st) & 61440) == 32768)) {
                            let _ = xa_try(
                                (|| {
                                    sys_unlink(path)
                                })
                            );
                            None;
                        }
                        None
                    }
                }
            }
        }
    }
}

/// An explicit tool path without a slash is taken relative to the CWD ("./name"): the
/// runtime never execs a bare name from the CWD, so make the intent explicit.
pub fn xac_explicit_path(p: Val) -> Val {
    if (p.is_none() || (p.len() == 0) || (xac_last_slash(p, al_wrap((p.len() - 1))) >= 0)) {
        p
    } else {
        concat("./", p)
    }
}

/// Verify via kernel eaccess (test -x) that the current user can execute path, respecting noexec mounts and POSIX ACLs.
// !caps: (!fs-ro !exec !try)
pub fn xac_exec_ok_p(path: String) -> bool {
    let st = xac_try_stat(path);
    if (st.is_none() ||
        al_truthy(&(nth(3, st))) ||
        (!((nth(2, st) & 61440) == 32768)) ||
        ((nth(2, st) & 73) == 0)) {
        None
    } else {
        let rc = nth(0, sys_exec(vec!["test", "-x", path], ""));
        if (rc == 127) {
            (nth(0, sys_exec(vec!["/bin/sh", "-c", "[ -x \"$1\" ]", "_", path], "")) == 0)
        } else {
            (rc == 0)
        }
    }
}

/// Resolve a helper tool binary from an explicit CLI override, sibling executable dir, or trusted PATH.
// !caps: (!fs-ro !exec !try)
pub fn xac_resolve_tool(opts: XacOpts, key: String, self_dir: String, names: XacStrList, label: String, flag: String) -> XacResult<String> {
    let explicit = xac_explicit_path(opts.get(key));
    if (!explicit.is_none()) {
        if (explicit.len() == 0) {
            cons(None, concat(label, " binary path cannot be empty"))
        } else {
            let st = xac_try_stat(explicit);
            if (!al_truthy(&(xac_stat_regular_p(st)))) {
                cons(None, concat(label, " binary not found: ", explicit))
            } else if (!(al_truthy(&(xac_stat_regular_exec_p(st))) && al_truthy(&(xac_exec_ok_p(explicit))))) {
                cons(None, concat(label, " binary is not executable: ", explicit))
            } else {
                cons(true, explicit)
            }
        }
    } else {
        let hit = xac_find_tool(self_dir, names);
        if (!hit.is_none()) {
            cons(true, hit)
        } else {
            cons(None, concat("no native ", head(names), " found (pass ", flag, " <path> or run 'make all')"))
        }
    }
}

/// Resolve the native Alien compiler binary along with its cached stat tuple (when probed), avoiding redundant stats.
// local
// !caps: (!fs-ro !exec !try)
fn xac_resolve_compiler_st(opts: XacOpts, self_dir: String) -> XacResult<Val> {
    let explicit = xac_explicit_path(opts.get("compiler"));
    if (!explicit.is_none()) {
        if (explicit.len() == 0) {
            cons(None, "compiler binary path cannot be empty")
        } else {
            let st = xac_try_stat(explicit);
            if (!al_truthy(&(xac_stat_regular_p(st)))) {
                cons(None, concat("compiler binary not found: ", explicit))
            } else if (!(al_truthy(&(xac_stat_regular_exec_p(st))) && al_truthy(&(xac_exec_ok_p(explicit))))) {
                cons(None, concat("compiler binary is not executable: ", explicit))
            } else {
                cons(true, cons(explicit, st))
            }
        }
    } else {
        let hit = xac_find_tool_st(self_dir, vec!["alien-compiler", "xa_stage2"]);
        if (!hit.is_none()) {
            cons(true, hit)
        } else {
            cons(None, "no native compiler found (pass --compiler <path> or run 'make all')")
        }
    }
}

/// Resolve the native Alien compiler binary (alien-compiler or xa_stage2) from --compiler, sibling dir, or PATH.
// !caps: (!fs-ro !exec !try)
pub fn xac_resolve_compiler(opts: XacOpts, self_dir: String) -> XacResult<String> {
    let r = xac_resolve_compiler_st(opts, self_dir);
    if al_truthy(&(head(r))) {
        cons(true, head(tail(r)))
    } else {
        r
    }
}

/// Resolve the native incremental XAO linker binary (alien-link or xa_xao_linker).
// !caps: (!fs-ro !exec !try)
pub fn xac_resolve_xao_linker(opts: XacOpts, self_dir: String) -> XacResult<String> {
    xac_resolve_tool(opts, "xao-linker", self_dir, vec!["alien-link", "xa_xao_linker"], "xao linker", "--xao-linker")
}

/// Resolve the native E-Graph optimizer binary (alien-opt).
// !caps: (!fs-ro !exec !try)
pub fn xac_resolve_opt_bin(opts: XacOpts, self_dir: String) -> XacResult<String> {
    xac_resolve_tool(opts, "opt-bin", self_dir, vec!["alien-opt"], "optimizer", "--opt-bin")
}

/// Resolve the native Lean 4 extractor binary (alien-lean).
// !caps: (!fs-ro !exec !try)
pub fn xac_resolve_lean_bin(opts: XacOpts, self_dir: String) -> XacResult<String> {
    xac_resolve_tool(opts, "lean-bin", self_dir, vec!["alien-lean"], "lean extractor", "--lean-bin")
}

/// Resolve the native zero-dependency certifying verifier binary (alien-verify).
// !caps: (!fs-ro !exec !try)
pub fn xac_resolve_verify_bin(opts: XacOpts, self_dir: String) -> XacResult<String> {
    xac_resolve_tool(opts, "verify-bin", self_dir, vec!["alien-verify"], "native verifier", "--verify-bin")
}

/// Resolve the native Alien source renderer binary (alien-render).
// !caps: (!fs-ro !exec !try)
pub fn xac_resolve_render_bin(opts: XacOpts, self_dir: String) -> XacResult<String> {
    xac_resolve_tool(opts, "render-bin", self_dir, vec!["alien-render"], "render", "--render-bin")
}

/// Resolve the native Alien formatter binary (alien-fmt).
// !caps: (!fs-ro !exec !try)
pub fn xac_resolve_fmt_bin(opts: XacOpts, self_dir: String) -> XacResult<String> {
    xac_resolve_tool(opts, "fmt-bin", self_dir, vec!["alien-fmt"], "formatter", "--fmt-bin")
}

/// Resolve the native AIR/MIR verifier binary (alien-ir-verify).
// !caps: (!fs-ro !exec !try)
pub fn xac_resolve_ir_verify_bin(opts: XacOpts, self_dir: String) -> XacResult<String> {
    xac_resolve_tool(opts, "ir-verify-bin", self_dir, vec!["alien-ir-verify"], "ir verifier", "--ir-verify-bin")
}

/// Reverse-append a reversed prefix list onto a tail list in O(n) tail-recursive steps.
pub fn xac_rev_append<A>(rxs: Vec<A>, tail_2: Vec<A>) -> Vec<A> {
    if rxs.is_none() {
        tail_2
    } else {
        xac_rev_append(tail(rxs), cons(head(rxs), tail_2))
    }
}

/// Unlink a path only if it exists as a regular file.
// !caps: (!fs !try)
pub fn xac_safe_unlink(path: Val) -> Val {
    if ((!path.is_none()) && al_truthy(&(xac_regular_file_p(path)))) {
        sys_unlink(path)
    } else {
        None
    }
}

/// Print complete CLI usage, mode flags, backend options, and execution flags.
// !caps: !io
pub fn xac_print_help() -> i64 {
    print(" .-- --.   Alien -- Agent Language: Immutable, Effect-safe, Native");
    print("(  \\ /  )  Pure-by-Default Native x86-64 / AArch64 / ELF64 Compiler CLI");
    print(" \\     /");
    print("  `- -'");
    print("");
    print("Usage: alien [options]");
    print("");
    print("Modes:");
    print(concat("  --assemble [dir]          Assemble ", xac_compiler_modules().len().to_string(), " compiler .aln modules -> <dir>/xa_compiler_all.aln"));
    print("  --file <path>             Input .aln source file to compile or extract");
    print("  --aln-manifest <path>     Manifest file listing .aln sources to compile");
    print("  --check-only              Run every compile check (types, uniqueness, caps), discard the artifact, never run");
    print("  --jit-aln <path>          Run in-process W^X JIT directly via native compiler");
    print("  --no-macro-cache          Bypass the private macro expansion cache");
    print("  --sandbox                 Run --jit-aln in Tier 1 hardened in-process sandbox");
    print("  --safe-jit                Run --jit-aln in Tier 2 OS-isolated seccomp-bpf sandbox (--caps none)");
    print("  --compile-daemon          Invoke native compiler --compile-daemon");
    print("  --daemon-input <file>     Batch stdin file for --compile-daemon");
    print("  --daemon-start            Start persistent background compile daemon in --daemon-dir");
    print("  --daemon-stop             Stop persistent background compile daemon");
    print("  --daemon-status           Report persistent compile daemon status");
    print("  --daemon-dir <dir>        Daemon socket/PID directory (default: private per-user 0700 dir)");
    print("  --eval-fast <code-str>    Evaluate Lisp snippet in warm daemon sandbox (with --run <fn>)");
    print("  --reader-self-test        Check the source readers against the compiler reader (tests/reader_corpus.aln)");
    print("  --verify                  Verify pure compilation + Lean 4 extraction + Lean 4 kernel");
    print("  --verify-native           Verify pure compilation + zero-dep native certifying verifier (alien-verify)");
    print("  --native                  Use native verifier backend with --verify (alias for --verify-native)");
    print("  --lean                    Extract pure Alien --file to Lean 4 via alien-lean");
    print("  --render <py|js|ts|rust|go|erl|cpp|compact>");
    print("                            Render Alien --file to human-readable or compact Alien syntax via alien-render");
    print("  --fmt                     Format/flatten Alien --file (let->let*, ->>, cond, and/or) via alien-fmt");
    print("  --fmt-in-place, -i        Format --file in place (implies --fmt; requires regular file)");
    print("  --fmt-check               Check if --file needs formatting (implies --fmt; exits non-zero on diff)");
    print("  --expand-macros           Expand pure defmacro forms in --file via native sandbox (stdout or --out <path>)");
    print("  --macroexpand             Alias for --expand-macros");
    print("  --emit-air                Emit verified AIR-H IR for --file (stdout or --out <path>)");
    print("  --emit-air-l              Emit verified AIR-L IR for --file (stdout or --out <path>)");
    print("  --setup-git-diff <py|js|ts|rust|go|erl>");
    print("                            Configure git diff.alien.textconv + .gitattributes for Alien files");
    print("");
    print("Target & Output:");
    print("  --acr                     Opt-in ACR M:N preemptive green-actor runtime (zero stock overhead)");
    print("  --runtime <stock|acr>     Actor runtime: stock (default) or acr (alias for --acr)");
    print("  --acr-coop                Cooperative ACR mode without preemption checkpoints (with --acr)");
    print("  --acr-rt-qos              Opt-in soft-real-time QoS build: stamps lib/acr_qos.aln enabled (with --acr)");
    print("  --acr-workers <N>         ACR worker thread count 1..256 (sets ALIEN_ACR_WORKERS=<N>)");
    print("  --no-actor-fastpath       Disable automatic stock delegation for actor-free programs under --acr");
    print("  --target <triple>         Target OS/arch (default: x86-64-linux; aarch64-apple-darwin on a macOS arm64 host)");
    print("                            Supported: x86-64-linux (x86_64-linux, x86-64), aarch64-linux (arm64-linux, aarch64),");
    print("                            aarch64-apple-darwin (arm64-apple-darwin, arm64-macos, arm64-apple-macos),");
    print("                            aarch64-apple-ios (arm64-ios), aarch64-apple-ios-sim (arm64-ios-sim),");
    print("                            aarch64-linux-android (arm64-android, android-arm64),");
    print("                            x86-64-linux-android (x86_64-linux-android, android-x64),");
    print("                            x86-64-pc-windows-msvc (x86_64-pc-windows-msvc, x86-64-windows, win64),");
    print("                            wasm32-unknown-unknown (wasm32, wasm32-web), wasm32-wasi (wasm32-wasip1),");
    print("                            x86-64-none (x86_64-none, x86_64-unknown-none, x86-64-unknown-none, x86_64-none-elf),");
    print("                            aarch64-none (arm64-none, aarch64-unknown-none, aarch64-none-elf)");
    print("  --a64-lse                 Force ARMv8.1-A LSE atomics on any AArch64 target (auto-ON on macOS, iOS-sim, iOS >= 16)");
    print("  --no-a64-lse              Force ARMv8.0 LL/SC atomics on any AArch64 target (overrides auto-LSE and ALIEN_A64_LSE)");
    print("  --a64-dotprod             Emit ARMv8.2-A +dotprod sdot on AArch64 (OFF by default on every AArch64 target)");
    print("  --no-a64-dotprod          Force ARMv8.0 baseline NEON for v.sdot on AArch64 (default on every AArch64 target)");
    print("  --bin, --out-elf <path>   Output ELF64 path (x86-64-linux/aarch64-linux; a clang-linked Mach-O on a macOS host;");
    print("                            default: temp file cleaned up after run)");
    print("  --out-obj <path>          Emit a relocatable object: ELF64 .o (Linux/Android), Mach-O .o (Apple),");
    print("                            COFF .obj (Windows) or a .wasm module (wasm32); zero external tools");
    print("  --lib                     Library mode (valid with --out-obj/--link-*; required on iOS targets, implied there)");
    print("  --lib-prefix <ident>      ASCII C identifier prefix for the 5 library lifecycle exports");
    print("  --lib-tc=gs|r15           x86-64-linux --lib TC base register: gs (default) or r15 (closed bundle, no %gs/arch_prctl)");
    print("  --freestanding            native --lib --out-obj (x86-64/aarch64-linux): zero-GC, zero-libc, 0-undef leaf .o");
    print("  --strict-c-abi            Reject narrow 61-bit i64/fixnum Alien params for C i64/int64_t export-c/callback entries");
    print("  --win64-leaf-tier2        x86-64-pc-windows-msvc --lib: allow Tier-2 bailout leaf exports (live-qualified baseline)");
    xac_print_help_wasm();
    print("  --emit-header <path>      Emit deterministic C99/C++ header for exported C-ABI symbols");
    print("  --emit-modulemap <path>   Emit a Clang/Swift module.modulemap for the --emit-header header");
    print("  --android-api <N>         Android API level 21..99 for NDK linking (default: 26)");
    print("  --minos <ver>             Apple LC_BUILD_VERSION minos (major.minor[.patch], Apple targets only)");
    print("  --sdk-version <ver>       Apple LC_BUILD_VERSION sdk (major.minor[.patch], Apple targets only)");
    print("  --link-exe <path>         Emit temp .o and link native executable via host cc");
    print("  --link-shared <path>      Emit temp .o (--lib) and link shared library (.so/.dylib) via host cc");
    print("                            Android: <arch>-linux-android<N>-clang (NDK); Windows: lld-link or link.exe");
    print("                            with kernel32.lib ws2_32.lib bcrypt.lib; wasm32 has no link step (.wasm is final)");
    print("  --link-staticlib <path>   Emit temp .o (--lib) and archive static library (.a/.lib) via host ar");
    print("                            Apple: llvm-ar rcsD --format=darwin ($LLVM_AR or PATH; host ar only on macOS)");
    print("  --soname <name>           ELF DT_SONAME for --link-shared (Android: default output name, -z noexecstack -z text)");
    print("  --link-lib <name>         Repeatable library name (-l<name>) for --link-exe/--link-shared");
    print("  --link-dir <dir>          Repeatable library search dir (-L<dir>) for --link-exe/--link-shared");
    print("  --check-contracts         Enable runtime requires/ensures contract checks");
    print("  --verify-ir               Verify user AIR and backend invariants for ELF, native object, XAO, and Wasm32 builds");
    print("  --no-typecheck            Skip offline static type checking for fast scripting/JIT iteration");
    print("                            (preserves runtime type/memory safety guards and capability checks)");
    print("  --strict-types            Require explicit type annotations on all top-level defs and reject implicit any");
    print("  --caps <list>             Restrict static capabilities: none, all, or a comma list of io, fs-ro, fs-rw, fs, net, exec, actors, jit, try, ffi");
    print("                            Valid names: io, fs-ro, fs-rw, fs, net, exec, actors, jit, try, ffi (unknown names are an error)");
    print("  --                        End of options; arguments after -- are rejected (use --args for function arguments)");
    print("  --fast                    Use warm background compile daemon when eligible (x86-64; falls back to cold)");
    print("  --json                    Emit machine-readable single-line JSON output and diagnostics");
    print("  --dry-run                 Preview --setup-git-diff changes without writing config or files");
    print("  --opt                     Run proof-carrying E-Graph AST optimizer (alien-opt) before compile");
    print("  --opt-laws <path>         Custom agent rewrite laws file for --opt");
    print("  --opt-stats               Pass --stats to alien-opt and print OPT summary before compile");
    print("  --opt-bin <path>          Path to native alien-opt binary");
    print("  --out, --lean-out, --render-out <path>");
    print("                            Output path for --lean, --render, --expand-macros, --emit-air* (default: stdout)");
    print("  --module, --lean-module <Name>");
    print("                            Lean 4 namespace name for --lean (default: AlienExtracted)");
    print("  --stats                   Print stats summary in --lean or --render mode");
    print("  --lean-bin <path>         Path to native alien-lean binary");
    print("  --verify-bin <path>       Path to native alien-verify binary");
    print("  --annotate                Include original Alien signature comments in --render output");
    print("  --render-bin <path>       Path to native alien-render binary");
    print("  --fmt-bin <path>          Path to native alien-fmt binary");
    print("  --no-letstar              Disable nested let -> let* in --fmt mode");
    print("  --no-thread               Disable linear let* -> ->> in --fmt mode");
    print("  --no-cond                 Disable else-if -> cond in --fmt mode");
    print("  --no-and                  Disable then-guard/and/or flattening in --fmt mode");
    print("  --shake                   Dead-code elimination (tree-shaken ELF64; the default)");
    print("  --no-shake                Disable dead-code elimination");
    print("  -O1, --O1                 Default fast optimization tier (~45 ms cold compile)");
    print("  -O2, --O2                 Release optimization tier (leaf loops, peel inline, escape, FBIP, O2 peephole)");
    print("  -g, --debug-info          Add DWARF debug info, unwind tables and symbols (x86-64/AArch64 Linux, Apple Mach-O, wasm32); docs/DEBUG-INFO.md");
    print("  --debug-prefix-map O=N    With -g, write source paths under O as under N (repeatable; O may be relative)");
    print("  --diag-format=FMT         Diagnostic format: rich (source snippets + carets, default) or plain (also ALIEN_DIAG_PLAIN=1)");
    print("  --warn=KIND               Opt-in static warnings: unused, shadow, unreachable, non-exhaustive, implicit-any, or all (off by default; comma-list or repeatable)");
    print("  -Werror, --warn-error     Treat any emitted compiler warning as a fatal compile error");
    print("  --profile                 Compile instrumented ELF64 and pass --profile on run");
    print("  --profile-json            Compile instrumented ELF64 and pass --profile-json on run");
    print("  --trace <fn>              Trace function calls (or \"*\") during compiled execution");
    print("  --max-bytes <N>           Sandbox heap limit in bytes (--eval-fast: 1048576, --sandbox/--safe-jit: 4194304)");
    print("  --max-steps <N>           Sandbox step limit (default: 1000000)");
    print("  --timeout-ms <N>          Wall-clock timeout in ms for --safe-jit (default: 5000)");
    print("  --xao-cache <dir>         Incremental .xao object cache via native alien-link (xa_xao_linker)");
    print("  --auto-xao                Auto incremental .xao cache in <entry_dir>/.alien_xao_cache");
    print("  --mod-cache [dir]         All-target content-addressed module frontend cache (or ALIEN_MOD_CACHE)");
    print("  --lib-dir <dir>           Additional trusted search root for (import ...) modules");
    print("  --xao-linker <path>       Path to native alien-link (xa_xao_linker) binary");
    print("  --workers <N>             Parallel compile workers for --xao-cache");
    print("  --compiler, --native-compiler <path>");
    print("                            Native stage-2 compiler binary (auto-probes alien-compiler, xa_stage2)");
    xac_print_help_freestanding();
    xac_print_help_run();
    print("  --help, -h                Show this help message");
    0
}

/// Print the opt-in freestanding wasm32 flags of the Target & Output help section (all off by default).
// !caps: !io
pub fn xac_print_help_wasm() -> i64 {
    print("  --wasm-no-eh              wasm32: emit no exception handling (no tag section, try or throw; errors trap)");
    print("                            a host exception thrown out of an extern-c import needs alien_wasm_reset()");
    print("                            from top level before the instance is reused");
    print("  --wasm-no-simd            wasm32: emit no v128 (runtime copies lowered to i64; loops stay scalar)");
    print("  --wasm-no-tail-call       wasm32: emit call + return instead of return_call / return_call_indirect");
    print("                            (self tail loops stay in constant stack; other tail-call chains use the host stack)");
    print("  --wasm-compact            wasm32: 192 KiB shadow stack, 4 KiB output buffer, 64 KiB FFI arena and nursery");
    print("  --wasm-strip              wasm32: omit the custom name section");
    print("  --wasm-min-pages <N>      wasm32: initial memory floor in 64 KiB pages, 1..65536 (default: min(128, max-pages))");
    print("  --wasm-max-pages <N>      wasm32: linear memory maximum in 64 KiB pages, 1..65536 (default: 4096)");
    print("  --wasm-stack-size <KiB>   wasm32: shadow root stack size in KiB, 128..16384 (default: 1024; 192 compact)");
    print("  --wasm-import-memory      wasm32-web: import non-shared env.memory (min/max pages) and omit section 5");
    print("  --wasm-embedded           wasm32: --wasm-no-eh --wasm-no-simd --wasm-no-tail-call --wasm-compact --wasm-strip");
    print("                            --wasm-min-pages 1 (no exception-handling, SIMD or tail-call proposal needed)");
    0
}

/// Print the Execution help section (run-time flags forwarded to --run / --call / --jit-aln).
// !caps: !io
pub fn xac_print_help_run() -> i64 {
    print("");
    print("Execution (--run / --call / --jit-aln):");
    print("  --run, --call <fn>        Exported function to invoke on compiled binary or JIT");
    print("  --args <sexp>             S-expression argument list for --run/--call");
    print("  --file-arg <path>         Pass file contents as string arg to --run/--call");
    print("  --aln-file-arg <path>     Pass parsed Alien forms from file as arg to --run/--call");
    print("  --raw                     Print raw string return value");
    print("  --format-program          Format returned Lisp forms as program");
    print("  --bench <N>               Run benchmark loop N iterations");
    print("  --gc-stats                Print GC statistics");
    print("  --gc-size <bytes>         Override the GC nursery size (1..4294967296 bytes; clamped to 64 KiB..1 GiB)");
    print("  --gc-max-heap <bytes>     Hard old-gen heap cap for native ELFs (1..4294967296 bytes; env ALIEN_MAX_HEAP)");
    0
}

/// Construct the initial (empty) CLI options map.
pub fn xac_default_opts() -> XacOpts {
    HashMap::new()
}

/// Consume a required string flag argument and continue parsing CLI options.
pub fn xac_take_str(flag: String, rest: XacStrList, opts: XacOpts, key: String) -> XacResult<Val> {
    if rest.is_none() {
        cons(None, concat("missing value for ", flag))
    } else {
        xac_parse_args_loop(tail(rest), map_put(opts, key, head(rest)))
    }
}

/// Validates one proper argument list, preserving its spelling and treating whitespace or comments as no arguments.
pub fn xac_validate_args(raw: Val) -> XacResult<Val> {
    if raw.is_none() {
        cons(true, None)
    } else {
        let parsed = xac_parse_lisp(raw);
        let forms = tail(parsed);
        if head(parsed).is_none() {
            cons(None, concat("invalid --args: ", forms))
        } else if forms.is_none() {
            cons(true, None)
        } else if (pairp(forms) && tail(forms).is_none() && (xac_proper_list_len_loop(head(forms), 0) >= 0)) {
            cons(true, raw)
        } else {
            cons(None, "invalid --args: expected exactly one proper list")
        }
    }
}

/// Consume and validate a non-negative decimal integer flag argument and continue parsing.
pub fn xac_take_uint(flag: String, rest: XacStrList, opts: XacOpts, key: String) -> XacResult<Val> {
    if rest.is_none() {
        cons(None, concat("missing integer value for ", flag))
    } else {
        let raw = head(rest);
        let val = xac_parse_uint(raw);
        if val.is_none() {
            if ((key == "max-bytes") || (key == "max-steps") || (key == "timeout-ms")) {
                cons(None, concat(flag, " must be a positive decimal integer (in 61-bit range): ", raw))
            } else {
                cons(None, concat("invalid non-negative integer for ", flag, ": ", raw))
            }
        } else {
            xac_parse_args_loop(tail(rest), map_put(opts, key, raw))
        }
    }
}

/// Consume a positive byte count up to 4294967296 into option `key` (shared by `--gc-size` and `--gc-max-heap`).
pub fn xac_take_gc_bytes(flag: String, rest: XacStrList, opts: XacOpts, key: String) -> XacResult<Val> {
    if rest.is_none() {
        cons(None, concat("missing integer value for ", flag))
    } else {
        let raw = head(rest);
        let val = xac_parse_uint(raw);
        if (val.is_none() || (val < 1) || (val > 4294967296)) {
            cons(None, concat("invalid ", flag, " (expected a byte count from 1 to 4294967296): ", raw))
        } else {
            xac_parse_args_loop(tail(rest), map_put(opts, key, raw))
        }
    }
}

/// Consume --gc-size: a positive byte count up to 4294967296, forwarded unchanged to every build and run mode, each
/// of which clamps it to the runtime's 64 KiB..1 GiB nursery range. 0 is rejected (it used to mean the default heap for
/// --file / --jit-aln runs but a 64 KiB nursery for --out-obj objects).
pub fn xac_take_gc_size(flag: String, rest: XacStrList, opts: XacOpts) -> XacResult<Val> {
    xac_take_gc_bytes(flag, rest, opts, "gc-size")
}

/// Record the hidden `--fp-contract=fast|off` float-contraction mode (forwarded to the compiler, inert until W13-D).
pub fn xac_set_fp_contract(val: String, rest: XacStrList, opts: XacOpts) -> XacResult<Val> {
    if ((val == "fast") || (val == "off")) {
        xac_parse_args_loop(rest, map_put(opts, "fp-contract", val))
    } else {
        cons(None, concat("invalid --fp-contract value: ", val, " (expected fast or off)"))
    }
}

/// Validate and store `--diag-format=rich|plain` into opts.
pub fn xac_set_diag_format(val: String, rest: XacStrList, opts: XacOpts) -> XacResult<Val> {
    if ((val == "rich") || (val == "plain")) {
        xac_parse_args_loop(rest, map_put(opts, "diag-format", val))
    } else {
        cons(None, concat("invalid --diag-format value: ", val, " (expected rich or plain)"))
    }
}

/// Consume and validate `--diag-format <rich|plain>`.
pub fn xac_take_diag_format(rest: XacStrList, opts: XacOpts) -> XacResult<Val> {
    if rest.is_none() {
        cons(None, "missing value for --diag-format")
    } else {
        xac_set_diag_format(head(rest), tail(rest), opts)
    }
}

/// Validate and store a --runtime value ("stock" or "acr") into opts.
pub fn xac_set_runtime(val: String, rest: XacStrList, opts: XacOpts) -> XacResult<Val> {
    if (val == "acr") {
        xac_parse_args_loop(rest, map_put(map_put(opts, "acr", true), "runtime-set", true))
    } else if (val == "stock") {
        xac_parse_args_loop(rest, map_put(map_put(opts, "acr", None), "runtime-set", true))
    } else {
        cons(None, concat("invalid --runtime value: ", val, " (expected stock or acr)"))
    }
}

/// Consume and validate the --runtime <stock|acr> flag.
pub fn xac_take_runtime(rest: XacStrList, opts: XacOpts) -> XacResult<Val> {
    if rest.is_none() {
        cons(None, "missing value for --runtime (expected stock or acr)")
    } else {
        xac_set_runtime(head(rest), tail(rest), opts)
    }
}

/// Validate and store an --acr-workers integer in 1..256 into opts.
pub fn xac_set_acr_workers(raw: String, rest: XacStrList, opts: XacOpts) -> XacResult<Val> {
    let val = xac_parse_uint(raw);
    if (val.is_none() || (val < 1) || (val > 256)) {
        cons(None, concat("invalid --acr-workers value: ", raw, " (expected integer 1..256)"))
    } else {
        xac_parse_args_loop(rest, map_put(opts, "acr-workers", val.to_string()))
    }
}

/// Consume and validate the --acr-workers <1..256> flag.
pub fn xac_take_acr_workers(rest: XacStrList, opts: XacOpts) -> XacResult<Val> {
    if rest.is_none() {
        cons(None, "missing integer value for --acr-workers (expected 1..256)")
    } else {
        xac_set_acr_workers(head(rest), tail(rest), opts)
    }
}

/// Return the canonical target triple selected in opts (defaulting to x86-64-linux).
pub fn xac_target_name(opts: XacOpts) -> String {
    al_map_get_or(opts, "target", "x86-64-linux")
}

/// Check whether the parsed CLI options target aarch64-linux.
pub fn xac_a64_target_p(opts: XacOpts) -> bool {
    (opts.get("target") == "aarch64-linux")
}

/// Check whether the parsed CLI options target any AArch64 platform (Linux, Android, Darwin, iOS, or iOS Simulator).
pub fn xac_any_a64_target_p(opts: XacOpts) -> bool {
    xac_starts_with_p(xac_target_name(opts), "aarch64-")
}

/// Check whether the parsed CLI options target aarch64-apple-darwin.
pub fn xac_darwin_target_p(opts: XacOpts) -> bool {
    (opts.get("target") == "aarch64-apple-darwin")
}

/// Check whether the parsed CLI options target iOS or iOS Simulator.
pub fn xac_ios_target_p(opts: XacOpts) -> bool {
    ((opts.get("target") == "aarch64-apple-ios") || (opts.get("target") == "aarch64-apple-ios-sim"))
}

/// Check whether the parsed CLI options target any Apple Silicon platform (Darwin, iOS, or iOS Simulator).
pub fn xac_apple_target_p(opts: XacOpts) -> bool {
    al_or(xac_darwin_target_p(opts), || xac_ios_target_p(opts))
}

/// Check whether the parsed CLI options explicitly select a non-x86-64-linux target.
pub fn xac_non_x64_target_p(opts: XacOpts) -> bool {
    let tgt = opts.get("target");
    ((!tgt.is_none()) && (!(tgt == "x86-64-linux")))
}

/// Check whether any object-emission or host-linking output flag is active (including the native macOS temporary
/// link `darwin-tmp-link`).
pub fn xac_obj_mode_p(opts: XacOpts) -> bool {
    if (!opts.get("out-obj").is_none()) {
        true
    } else {
        al_or(
            opts.get("darwin-tmp-link"),
            || (
                (!opts.get("link-exe").is_none()) ||
                ((!opts.get("link-shared").is_none()) || (!opts.get("link-staticlib").is_none()))
            )
        )
    }
}

/// Check whether library mode is active (explicit --lib, iOS target, or --link-shared/--link-staticlib).
pub fn xac_effective_lib_p(opts: XacOpts) -> bool {
    if (!opts.get("lib").is_none()) {
        true
    } else {
        al_or(
            xac_ios_target_p(opts),
            || ((!opts.get("link-shared").is_none()) || (!opts.get("link-staticlib").is_none()))
        )
    }
}

/// Normalize target aliases to canonical triples before invoking the compiler.
pub fn xac_target_table() -> Val {
    vec![
        vec!["x86-64-linux", "x86_64-linux", "x86-64"],
        vec!["aarch64-linux", "arm64-linux", "aarch64"],
        vec![
            "aarch64-apple-darwin",
            "arm64-apple-darwin",
            "arm64-macos",
            "arm64-apple-macos",
            "aarch64-darwin"
        ],
        vec!["aarch64-apple-ios", "arm64-ios"],
        vec!["aarch64-apple-ios-sim", "arm64-ios-sim"],
        vec!["aarch64-linux-android", "aarch64-android", "arm64-android", "android-arm64"],
        vec!["x86-64-linux-android", "x86_64-linux-android", "android-x64"],
        vec!["x86-64-pc-windows-msvc", "x86_64-pc-windows-msvc", "x86-64-windows", "win64"],
        vec!["wasm32-unknown-unknown", "wasm32", "wasm32-web"],
        vec!["wasm32-wasi", "wasm32-wasip1"],
        vec!["x86-64-none", "x86_64-none", "x86_64-unknown-none", "x86-64-unknown-none", "x86_64-none-elf"],
        vec!["aarch64-none", "arm64-none", "aarch64-unknown-none", "aarch64-none-elf"]
    ]
}

/// Scan the target table for a row whose canonical name or alias equals tgt, returning the canonical triple or nil.
pub fn xac_normalize_target_loop(rows: Val, tgt: String) -> Val {
    if rows.is_none() {
        None
    } else if al_truthy(&(xac_list_contains_p(head(rows), tgt))) {
        head(head(rows))
    } else {
        xac_normalize_target_loop(tail(rows), tgt)
    }
}

/// Normalize a --target triple or accepted alias to its canonical triple, or nil if unsupported.
pub fn xac_normalize_target(tgt: String) -> Val {
    xac_normalize_target_loop(xac_target_table(), tgt)
}

/// Human-readable list of the 12 canonical --target triples for diagnostics.
pub fn xac_target_expected_msg() -> String {
    "expected x86-64-linux, aarch64-linux, aarch64-apple-darwin, aarch64-apple-ios, aarch64-apple-ios-sim, aarch64-linux-android, x86-64-linux-android, x86-64-pc-windows-msvc, wasm32-unknown-unknown, wasm32-wasi, x86-64-none, or aarch64-none"
}

/// Consume and normalize the --target flag against all supported canonical triples and aliases, rejecting duplicates.
pub fn xac_take_target(rest: XacStrList, opts: XacOpts) -> XacResult<Val> {
    if al_truthy(&(opts.get("target-set"))) {
        cons(None, "duplicate --target flag")
    } else if rest.is_none() {
        cons(None, concat("missing value for --target (", xac_target_expected_msg(), ")"))
    } else {
        let tgt = head(rest);
        let canon = xac_normalize_target(tgt);
        if canon.is_none() {
            cons(None, concat("invalid --target value: ", tgt, " (", xac_target_expected_msg(), ")"))
        } else {
            xac_parse_args_loop(tail(rest), map_put(map_put(opts, "target", canon), "target-set", true))
        }
    }
}

/// Consume and validate --android-api <N> (Android API level 21..99; 64-bit NDK targets start at API 21).
pub fn xac_take_android_api(rest: XacStrList, opts: XacOpts) -> XacResult<Val> {
    if rest.is_none() {
        cons(None, "missing value for --android-api (expected an integer API level 21..99)")
    } else {
        let n = xac_parse_uint(head(rest));
        if ((!n.is_none()) && (n >= 21) && (n <= 99) && (head(rest).len() <= 2)) {
            xac_parse_args_loop(tail(rest), map_put(opts, "android-api", head(rest)))
        } else {
            cons(
                None,
                concat("invalid --android-api value: ", head(rest), " (expected an integer API level 21..99)")
            )
        }
    }
}

/// Return the selected Android API level string (default 26, Android 8.0).
pub fn xac_android_api(opts: XacOpts) -> String {
    al_map_get_or(opts, "android-api", "26")
}

/// Check whether the parsed CLI options target Android (aarch64-linux-android or x86-64-linux-android).
pub fn xac_android_target_p(opts: XacOpts) -> bool {
    (
        (opts.get("target") == "aarch64-linux-android") ||
        (opts.get("target") == "x86-64-linux-android")
    )
}

/// Check whether the parsed CLI options target Windows x64 (x86-64-pc-windows-msvc).
pub fn xac_windows_target_p(opts: XacOpts) -> bool {
    (opts.get("target") == "x86-64-pc-windows-msvc")
}

/// Check whether the parsed CLI options target WebAssembly (wasm32-unknown-unknown or wasm32-wasi).
pub fn xac_wasm_target_p(opts: XacOpts) -> bool {
    ((opts.get("target") == "wasm32-unknown-unknown") || (opts.get("target") == "wasm32-wasi"))
}

/// Check whether the parsed CLI options target a freestanding bare-metal platform (x86-64-none or aarch64-none).
pub fn xac_freestanding_target_p(opts: XacOpts) -> bool {
    ((opts.get("target") == "x86-64-none") || (opts.get("target") == "aarch64-none"))
}

/// Check whether any opt-in wasm32 flag (--wasm-no-eh/-no-simd/-no-tail-call/-compact/-strip/-embedded/
/// -import-memory/-min-pages/-max-pages/-stack-size) is set.
pub fn xac_wasm_flags_p(opts: XacOpts) -> bool {
    al_or(
        opts.get("wasm-no-eh"),
        || al_or(
            opts.get("wasm-no-simd"),
            || al_or(
                opts.get("wasm-no-tail-call"),
                || al_or(
                    opts.get("wasm-compact"),
                    || al_or(
                        opts.get("wasm-strip"),
                        || al_or(
                            opts.get("wasm-embedded"),
                            || al_or(
                                opts.get("wasm-import-memory"),
                                || (
                                    (!opts.get("wasm-min-pages").is_none()) ||
                                    ((!opts.get("wasm-max-pages").is_none()) || (!opts.get("wasm-stack-size").is_none()))
                                )
                            )
                        )
                    )
                )
            )
        )
    )
}

/// Canonical `alien-link --target` triple for the 6 XAO-capable targets (Linux, Apple Silicon, Win64), or nil.
pub fn xac_xao_link_target(opts: XacOpts) -> Val {
    let tgt = xac_target_name(opts);
    if (tgt == "x86-64-linux") {
        "x86_64-linux"
    } else if (tgt == "aarch64-linux") {
        "aarch64-linux"
    } else if (tgt == "aarch64-apple-darwin") {
        "aarch64-apple-darwin"
    } else if (tgt == "aarch64-apple-ios") {
        "aarch64-apple-ios"
    } else if (tgt == "aarch64-apple-ios-sim") {
        "aarch64-apple-ios-sim"
    } else if (tgt == "x86-64-pc-windows-msvc") {
        "x86_64-pc-windows-msvc"
    } else {
        None
    }
}

/// True when the selected target is supported by `alien-link` (`--xao-cache` / `--auto-xao`).
pub fn xac_xao_target_p(opts: XacOpts) -> bool {
    (!xac_xao_link_target(opts).is_none())
}

/// Check whether the selected target can build a static --out-elf executable directly (Linux glibc-free ELF only).
pub fn xac_elf_exe_target_p(opts: XacOpts) -> bool {
    let tgt = xac_target_name(opts);
    ((tgt == "x86-64-linux") || (tgt == "aarch64-linux"))
}

/// Return the object-only artifact hint used when a target cannot emit --out-elf executables.
pub fn xac_obj_only_hint(opts: XacOpts) -> String {
    if al_truthy(&(xac_wasm_target_p(opts))) {
        "use --out-obj <path.wasm>"
    } else if al_truthy(&(xac_windows_target_p(opts))) {
        "use --out-obj <path.obj>, --link-exe, --link-shared, or --link-staticlib"
    } else if al_truthy(&(xac_android_target_p(opts))) {
        "use --out-obj <path.o>, --link-shared, --link-exe, or --link-staticlib"
    } else {
        "use --out-obj <path.o>"
    }
}

/// Return true if byte cc is an ASCII letter or underscore ([A-Za-z_]).
pub fn xac_c_ident_head_p(cc: i64) -> bool {
    (((cc >= 65) && (cc <= 90)) || (((cc >= 97) && (cc <= 122)) || (cc == 95)))
}

/// Return true if byte cc is an ASCII alphanumeric or underscore ([A-Za-z0-9_]).
pub fn xac_c_ident_body_p(cc: i64) -> bool {
    al_or(xac_c_ident_head_p(cc), || ((cc >= 48) && (cc <= 57)))
}

/// Tail-recursively verify all remaining bytes in a C identifier satisfy [A-Za-z0-9_].
pub fn xac_c_ident_loop(s: String, i: i64, n: i64) -> bool {
    if (i >= n) {
        true
    } else if al_truthy(&(xac_c_ident_body_p(al_at(s, i)))) {
        xac_c_ident_loop(s, al_wrap((i + 1)), n)
    } else {
        None
    }
}

/// Return true iff s matches the strict ASCII C identifier grammar ^[A-Za-z_][A-Za-z0-9_]*$.
pub fn xac_c_ident_p(s: String) -> bool {
    let n = s.len();
    if (n > 0) {
        (if al_truthy(&(xac_c_ident_head_p(al_at(s, 0)))) { xac_c_ident_loop(s, 1, n) } else { None })
    } else {
        None
    }
}

/// Consume and validate --lib-prefix <ident> against ^[A-Za-z_][A-Za-z0-9_]*$.
pub fn xac_take_lib_prefix(rest: XacStrList, opts: XacOpts) -> XacResult<Val> {
    if rest.is_none() {
        cons(None, "missing value for --lib-prefix")
    } else {
        let pfx = head(rest);
        if al_truthy(&(xac_c_ident_p(pfx))) {
            xac_parse_args_loop(tail(rest), map_put(opts, "lib-prefix", pfx))
        } else {
            cons(None, concat("invalid --lib-prefix value: ", pfx, " (must match ^[A-Za-z_][A-Za-z0-9_]*$)"))
        }
    }
}

/// Validate and record --lib-tc value (`gs` or `r15`).
pub fn xac_set_lib_tc(v: String, rest: XacStrList, opts: XacOpts) -> XacResult<Val> {
    if ((v == "gs") || (v == "r15")) {
        xac_parse_args_loop(rest, map_put(opts, "lib-tc", v))
    } else {
        cons(None, concat("invalid --lib-tc value: ", v, " (expected gs or r15)"))
    }
}

/// Consume and validate space-separated --lib-tc gs|r15.
pub fn xac_take_lib_tc(rest: XacStrList, opts: XacOpts) -> XacResult<Val> {
    if rest.is_none() {
        cons(None, "missing value for --lib-tc (expected gs or r15)")
    } else {
        xac_set_lib_tc(head(rest), tail(rest), opts)
    }
}

/// Split a dot-separated Apple version string into raw component strings without empty-segment loss.
pub fn xac_split_dots_loop(s: String, i: i64, n: i64, start: i64, acc: XacStrList) -> XacStrList {
    if (i >= n) {
        reverse(cons((&s[start..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc))
    } else if (al_at(s, i) == 46) {
        xac_split_dots_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons((&s[start..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc))
    } else {
        xac_split_dots_loop(s, al_wrap((i + 1)), n, start, acc)
    }
}

/// Parse a numeric Apple version component and check that it lies within [0, maxv].
pub fn xac_apple_ver_part_ok_p(part: String, maxv: i64) -> bool {
    let v = xac_parse_uint(part);
    ((!v.is_none()) && ((v >= 0) && (v <= maxv)))
}

/// Validate an Apple version string major.minor[.patch] against Mach-O LC_BUILD_VERSION ranges.
pub fn xac_valid_apple_ver_p(s: String) -> bool {
    if ((s.len() == 0) || al_truthy(&(xac_has_bad_path_ctrl_p(s)))) {
        None
    } else {
        let parts = xac_split_dots_loop(s, 0, s.len(), 0, None);
        let cnt = parts.len();
        if (cnt == 2) {
            if al_truthy(&(xac_apple_ver_part_ok_p(nth(0, parts), 65535))) {
                xac_apple_ver_part_ok_p(nth(1, parts), 255)
            } else {
                None
            }
        } else if (cnt == 3) {
            if al_truthy(&(xac_apple_ver_part_ok_p(nth(0, parts), 65535))) {
                if al_truthy(&(xac_apple_ver_part_ok_p(nth(1, parts), 255))) {
                    xac_apple_ver_part_ok_p(nth(2, parts), 255)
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

/// Consume and validate --minos or --sdk-version as major.minor[.patch].
pub fn xac_take_apple_ver(flag: String, rest: XacStrList, opts: XacOpts, key: String) -> XacResult<Val> {
    if rest.is_none() {
        cons(None, concat("missing value for ", flag, " (expected major.minor[.patch])"))
    } else {
        let ver = head(rest);
        if al_truthy(&(xac_valid_apple_ver_p(ver))) {
            xac_parse_args_loop(tail(rest), map_put(opts, key, ver))
        } else {
            cons(None, concat("invalid ", flag, " value: ", ver, " (expected numeric major.minor[.patch])"))
        }
    }
}

/// Consume and validate repeatable --link-lib / --link-dir arguments, rejecting empty, control-char, or flag-injecting prefixes.
pub fn xac_take_link_arg(flag: String, rest: XacStrList, opts: XacOpts, key: String) -> XacResult<Val> {
    if rest.is_none() {
        cons(None, concat("missing value for ", flag))
    } else {
        let val = head(rest);
        let c0 = (if (val.len() > 0) { al_at(val, 0) } else { -1 });
        if ((val.len() == 0) || al_truthy(&(xac_has_bad_path_ctrl_p(val)))) {
            cons(None, concat("invalid ", flag, " value (empty or contains control characters)"))
        } else if (c0 == 45) {
            cons(None, concat("invalid ", flag, " value: ", val, " (leading '-' is forbidden)"))
        } else if ((flag == "--link-lib") && ((c0 == 47) || (c0 == 92) || (c0 == 64))) {
            cons(None, concat("invalid --link-lib value: ", val, " (leading '/', '\\', or '@' is forbidden)"))
        } else {
            let prev = al_map_get_or(opts, key, None);
            xac_parse_args_loop(tail(rest), map_put(opts, key, cons(val, prev)))
        }
    }
}

/// Validate a --render target language alias (py, js, ts, rust, go, erl, cpp/c++/cxx, compact/alien).
pub fn xac_valid_render_lang_p(raw: String) -> bool {
    let low = string_downcase(raw);
    (
        (low == "py") ||
        (
            (low == "python") ||
            (
                (low == "js") ||
                (
                    (low == "javascript") ||
                    (
                        (low == "ts") ||
                        (
                            (low == "typescript") ||
                            (
                                (low == "rust") ||
                                (
                                    (low == "rs") ||
                                    (
                                        (low == "go") ||
                                        (
                                            (low == "golang") ||
                                            (
                                                (low == "erl") ||
                                                (
                                                    (low == "erlang") ||
                                                    (
                                                        (low == "cpp") ||
                                                        ((low == "c++") || ((low == "cxx") || ((low == "compact") || (low == "alien"))))
                                                    )
                                                )
                                            )
                                        )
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

/// Consume and validate the --render language option.
pub fn xac_take_render(rest: XacStrList, opts: XacOpts) -> XacResult<Val> {
    if rest.is_none() {
        cons(None, "missing value for --render (expected py, js, ts, rust, go, erl, cpp, or compact)")
    } else {
        let lang = head(rest);
        if al_truthy(&(xac_valid_render_lang_p(lang))) {
            xac_parse_args_loop(tail(rest), map_put(opts, "render", lang))
        } else {
            cons(
                None,
                concat("invalid --render value: ", lang, " (expected py, js, ts, rust, go, erl, cpp, or compact)")
            )
        }
    }
}

/// Normalize a --setup-git-diff language alias to its canonical short name (py, js, ts, rust, go, erl).
pub fn xac_normalize_git_diff_lang(raw: String) -> Val {
    let low = string_downcase(raw);
    if ((low == "py") || (low == "python")) {
        "py"
    } else if ((low == "js") || (low == "javascript")) {
        "js"
    } else if ((low == "ts") || (low == "typescript")) {
        "ts"
    } else if ((low == "rust") || (low == "rs")) {
        "rust"
    } else if ((low == "go") || (low == "golang")) {
        "go"
    } else if ((low == "erl") || (low == "erlang")) {
        "erl"
    } else {
        None
    }
}

/// Consume and validate the --setup-git-diff language option.
pub fn xac_take_git_diff(rest: XacStrList, opts: XacOpts) -> XacResult<Val> {
    if rest.is_none() {
        cons(None, "missing value for --setup-git-diff (expected py, js, ts, rust, go, or erl)")
    } else {
        let raw = head(rest);
        let norm = xac_normalize_git_diff_lang(raw);
        if norm.is_none() {
            cons(
                None,
                concat("invalid --setup-git-diff value: ", raw, " (expected py, js, ts, rust, go, or erl)")
            )
        } else {
            xac_parse_args_loop(tail(rest), map_put(opts, "setup-git-diff", norm))
        }
    }
}

/// Check whether a single capability token is one of the 10 supported static capability names.
pub fn xac_caps_flag_name_ok_p(s: String) -> bool {
    (
        (s == "io") ||
        (
            (s == "fs-ro") ||
            (
                (s == "fs-rw") ||
                (
                    (s == "fs") ||
                    (
                        (s == "net") ||
                        ((s == "exec") || ((s == "actors") || ((s == "jit") || ((s == "try") || (s == "ffi")))))
                    )
                )
            )
        )
    )
}

/// Validate each comma-separated capability name in a --caps list.
pub fn xac_caps_parts_valid_loop(s: String, n: i64, start: i64, i: i64) -> bool {
    if (i >= n) {
        xac_caps_flag_name_ok_p((&s[start..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else if (al_at(s, i) == 44) {
        if al_truthy(&(xac_caps_flag_name_ok_p((&s[start..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */)))) {
            xac_caps_parts_valid_loop(s, n, al_wrap((i + 1)), al_wrap((i + 1)))
        } else {
            None
        }
    } else {
        xac_caps_parts_valid_loop(s, n, start, al_wrap((i + 1)))
    }
}

/// "none" / "all" / "*" / "" stand alone; otherwise every comma-separated name must be a known capability.
pub fn xac_caps_valid_p(s: String) -> bool {
    if (s == "") {
        true
    } else {
        if (s == "none") {
            true
        } else {
            if (s == "all") {
                true
            } else {
                (if (s == "*") { true } else { xac_caps_parts_valid_loop(s, s.len(), 0, 0) })
            }
        }
    }
}

/// Consume, lowercase, and validate the --caps static capability specification.
pub fn xac_take_caps(rest: XacStrList, opts: XacOpts) -> XacResult<Val> {
    if rest.is_none() {
        cons(None, "missing value for --caps")
    } else {
        let v = string_downcase(head(rest));
        if al_truthy(&(xac_caps_valid_p(v))) {
            xac_parse_args_loop(tail(rest), map_put(opts, "caps", v))
        } else {
            cons(
                None,
                concat("invalid --caps value: ", head(rest), " (valid: none, all, or a comma-separated list of io, fs-ro, fs-rw, fs, net, exec, actors, jit, try, ffi)")
            )
        }
    }
}

/// Consume the --assemble flag and its optional directory argument (defaulting to '.').
pub fn xac_take_assemble(rest: XacStrList, opts: XacOpts) -> XacResult<Val> {
    if ((!rest.is_none()) && (!al_truthy(&(xac_starts_with_dash(head(rest)))))) {
        xac_parse_args_loop(tail(rest), map_put(opts, "assemble", head(rest)))
    } else {
        xac_parse_args_loop(rest, map_put(opts, "assemble", "."))
    }
}

/// Consume the --mod-cache flag and its optional directory argument ("" means auto-default dir).
pub fn xac_take_mod_cache(rest: XacStrList, opts: XacOpts) -> XacResult<Val> {
    if ((!rest.is_none()) && (!al_truthy(&(xac_starts_with_dash(head(rest)))))) {
        xac_parse_args_loop(tail(rest), map_put(opts, "mod-cache", head(rest)))
    } else {
        xac_parse_args_loop(rest, map_put(opts, "mod-cache", ""))
    }
}

/// Map simple single-key boolean CLI flags to their options map key, or nil when not a simple boolean flag.
// local
fn xac_bool_flag_key(a: String) -> Val {
    if ((a == "--help") || (a == "-h")) {
        "help"
    } else if (a == "--no-macro-cache") {
        "no-macro-cache"
    } else if (a == "--reader-self-test") {
        "reader-self-test"
    } else if (a == "--sandbox") {
        "sandbox"
    } else if (a == "--safe-jit") {
        "safe-jit"
    } else if (a == "--compile-daemon") {
        "compile-daemon"
    } else if (a == "--daemon-start") {
        "daemon-start"
    } else if (a == "--daemon-stop") {
        "daemon-stop"
    } else if (a == "--daemon-status") {
        "daemon-status"
    } else if (a == "--fast") {
        "fast"
    } else if (a == "--verify") {
        "verify"
    } else if (a == "--verify-native") {
        "verify-native"
    } else if ((a == "--expand-macros") || (a == "--macroexpand")) {
        "expand-macros"
    } else if (a == "--emit-air") {
        "emit-air"
    } else if (a == "--emit-air-l") {
        "emit-air-l"
    } else if (a == "--native") {
        "native"
    } else if (a == "--json") {
        "json"
    } else if (a == "--dry-run") {
        "dry-run"
    } else if (a == "--check-only") {
        "check-only"
    } else if (a == "--check-contracts") {
        "check-contracts"
    } else if (a == "--verify-ir") {
        "verify-ir"
    } else if (a == "--no-typecheck") {
        "no-typecheck"
    } else if (a == "--strict-types") {
        "strict-types"
    } else if (a == "--strict-c-abi") {
        "strict-c-abi"
    } else if (a == "--win64-leaf-tier2") {
        "win64-leaf-tier2"
    } else if (a == "--acr-coop") {
        "acr-coop"
    } else if (a == "--acr-rt-qos") {
        "acr-rt-qos"
    } else if (a == "--no-actor-fastpath") {
        "no-actor-fastpath"
    } else if (a == "--lib") {
        "lib"
    } else if (a == "--freestanding") {
        "freestanding"
    } else if (a == "--wasm-no-eh") {
        "wasm-no-eh"
    } else if (a == "--wasm-no-simd") {
        "wasm-no-simd"
    } else if (a == "--wasm-no-tail-call") {
        "wasm-no-tail-call"
    } else if (a == "--wasm-compact") {
        "wasm-compact"
    } else if (a == "--wasm-strip") {
        "wasm-strip"
    } else if (a == "--wasm-import-memory") {
        "wasm-import-memory"
    } else if (a == "--wasm-embedded") {
        "wasm-embedded"
    } else if (a == "--auto-xao") {
        "auto-xao"
    } else if (a == "--raw") {
        "raw"
    } else if (a == "--format-program") {
        "format-program"
    } else if (a == "--gc-stats") {
        "gc-stats"
    } else if (a == "--opt") {
        "opt"
    } else if (a == "--opt-stats") {
        "opt-stats"
    } else if (a == "--lean") {
        "lean"
    } else if (a == "--annotate") {
        "annotate"
    } else if (a == "--fmt") {
        "fmt"
    } else if (a == "--no-letstar") {
        "no-letstar"
    } else if (a == "--no-thread") {
        "no-thread"
    } else if (a == "--no-cond") {
        "no-cond"
    } else if (a == "--no-and") {
        "no-and"
    } else if (a == "--stats") {
        "stats"
    } else if (a == "--profile") {
        "profile"
    } else if ((a == "-g") || (a == "--debug-info")) {
        "debug-info"
    } else if ((a == "-Werror") || (a == "--warn-error")) {
        "warn-error"
    } else if (a == "--alien-s") {
        "alien-s"
    } else if (a == "--allow-priv-isa") {
        "allow-priv-isa"
    } else if (a == "--allow-fp-simd") {
        "allow-fp-simd"
    } else if (a == "--standalone-leaves") {
        "standalone-leaves"
    } else if (a == "--emit-prelude") {
        "emit-prelude"
    } else if (a == "--import-prelude") {
        "import-prelude"
    } else if (a == "--model-unchecked-as-checked") {
        "model-unchecked-as-checked"
    } else if (a == "--check") {
        "check"
    } else if (a == "--verify-lean") {
        "verify-lean"
    } else {
        None
    }
}

/// Map simple string-valued CLI flags to their options map key, or nil when not a simple string flag.
// local
fn xac_str_flag_key(a: String) -> Val {
    if (a == "--file") {
        "file"
    } else if (a == "--aln-manifest") {
        "manifest"
    } else if (a == "--jit-aln") {
        "jit-aln"
    } else if (a == "--daemon-input") {
        "daemon-input"
    } else if (a == "--daemon-dir") {
        "daemon-dir"
    } else if (a == "--eval-fast") {
        "eval-fast"
    } else if (a == "--verify-bin") {
        "verify-bin"
    } else if (a == "--trace") {
        "trace"
    } else if ((a == "--bin") || (a == "--out-elf")) {
        "bin"
    } else if (a == "--out-obj") {
        "out-obj"
    } else if (a == "--emit-header") {
        "emit-header"
    } else if (a == "--emit-modulemap") {
        "emit-modulemap"
    } else if (a == "--link-exe") {
        "link-exe"
    } else if (a == "--link-shared") {
        "link-shared"
    } else if (a == "--link-staticlib") {
        "link-staticlib"
    } else if (a == "--soname") {
        "soname"
    } else if ((a == "--native-compiler") || (a == "--compiler")) {
        "compiler"
    } else if (a == "--xao-cache") {
        "xao-cache"
    } else if (a == "--lib-dir") {
        "lib-dir"
    } else if (a == "--xao-linker") {
        "xao-linker"
    } else if ((a == "--run") || (a == "--call")) {
        "run"
    } else if (a == "--args") {
        "args"
    } else if (a == "--file-arg") {
        "file-arg"
    } else if (a == "--aln-file-arg") {
        "aln-file-arg"
    } else if (a == "--opt-laws") {
        "opt-laws"
    } else if (a == "--opt-bin") {
        "opt-bin"
    } else if ((a == "--lean-module") || (a == "--module")) {
        "lean-module"
    } else if (a == "--lean-bin") {
        "lean-bin"
    } else if (a == "--render-bin") {
        "render-bin"
    } else if (a == "--fmt-bin") {
        "fmt-bin"
    } else if (a == "--out-bin") {
        "out-bin"
    } else if (a == "--emit-symmap") {
        "emit-symmap"
    } else if (a == "--emit-mir") {
        "emit-mir"
    } else if (a == "--base-addr") {
        "base-addr"
    } else if (a == "--phys-addr") {
        "phys-addr"
    } else if (a == "--entry") {
        "entry"
    } else if (a == "--section") {
        "section"
    } else if (a == "--sym-prefix") {
        "sym-prefix"
    } else if (a == "--leaf-align") {
        "leaf-align"
    } else if (a == "--trap-mode") {
        "trap-mode"
    } else if (a == "--ir-verify-bin") {
        "ir-verify-bin"
    } else if (a == "--roots") {
        "roots"
    } else if (a == "--prelude-module") {
        "prelude-module"
    } else if (a == "--mmio-model") {
        "mmio-model"
    } else if (a == "--isa-oracle") {
        "isa-oracle"
    } else if (a == "--lean-exe") {
        "lean-exe"
    } else {
        None
    }
}

/// Consume and validate --wasm-min-pages / --wasm-max-pages as an integer in 1..65536.
pub fn xac_take_wasm_pages(flag: String, rest: XacStrList, opts: XacOpts, key: String) -> XacResult<Val> {
    if rest.is_none() {
        cons(None, concat("missing value for ", flag, " (expected integer 1..65536)"))
    } else {
        let raw = head(rest);
        let n = xac_parse_uint(raw);
        if ((!n.is_none()) && (n >= 1) && (n <= 65536)) {
            xac_parse_args_loop(tail(rest), map_put(opts, key, n.to_string()))
        } else {
            cons(None, concat(flag, " expects a page count from 1 to 65536, got: ", raw))
        }
    }
}

/// Consume and validate --wasm-stack-size as a KiB integer in 128..16384.
pub fn xac_take_wasm_stack(flag: String, rest: XacStrList, opts: XacOpts) -> XacResult<Val> {
    if rest.is_none() {
        cons(None, concat("missing value for ", flag, " (expected integer KiB 128..16384)"))
    } else {
        let raw = head(rest);
        let n = xac_parse_uint(raw);
        if ((!n.is_none()) && (n >= 128) && (n <= 16384)) {
            xac_parse_args_loop(tail(rest), map_put(opts, "wasm-stack-size", n.to_string()))
        } else {
            cons(None, concat(flag, " expects a KiB stack size from 128 to 16384, got: ", raw))
        }
    }
}

/// Map one --warn category token to its bitmask (0 on unknown).
// local
fn xac_warn_cat_bit(val: String) -> i64 {
    if (val == "unused") {
        1
    } else if (val == "shadow") {
        2
    } else if (val == "unreachable") {
        4
    } else if (val == "non-exhaustive") {
        8
    } else if (val == "implicit-any") {
        16
    } else if (val == "all") {
        15
    } else {
        0
    }
}

/// Merge a comma-separated --warn list into `cur`, returning `(cons t mask)` or `(cons nil err)`.
// local
fn xac_warn_parse_list(val: String, i: i64, n: i64, cur: i64) -> XacResult<Val> {
    let cm = string_find(val, ",", i);
    let end = (if (cm < 0) { n } else { cm });
    let tok = (&val[i..end] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
    let bit = xac_warn_cat_bit(tok);
    if (bit == 0) {
        cons(
            None,
            concat("unknown --warn category (expected unused, shadow, unreachable, non-exhaustive, implicit-any, or all): ", tok)
        )
    } else if (cm < 0) {
        cons(true, (cur | bit))
    } else {
        xac_warn_parse_list(val, al_wrap((cm + 1)), n, (cur | bit))
    }
}

/// Validate and merge one or more comma-separated --warn categories into the options warn-mask bitset.
// local
fn xac_set_warn(val: String, rest: XacStrList, opts: XacOpts) -> XacResult<Val> {
    let cur = al_map_get_or(opts, "warn-mask", 0);
    let r = xac_warn_parse_list(val, 0, val.len(), cur);
    if al_truthy(&(head(r))) {
        xac_parse_args_loop(rest, map_put(opts, "warn-mask", tail(r)))
    } else {
        r
    }
}

/// Consume the argument following --warn and merge it into the options warn-mask bitset.
// local
fn xac_take_warn(rest: XacStrList, opts: XacOpts) -> XacResult<Val> {
    if rest.is_none() {
        cons(
            None,
            "missing value for --warn (expected unused, shadow, unreachable, non-exhaustive, implicit-any, or all)"
        )
    } else {
        xac_set_warn(head(rest), tail(rest), opts)
    }
}

/// Map unsigned-integer CLI flags to their options map key, or nil when not a simple uint flag.
// local
fn xac_uint_flag_key(a: String) -> Val {
    if (a == "--timeout-ms") {
        "timeout-ms"
    } else if (a == "--max-bytes") {
        "max-bytes"
    } else if (a == "--max-steps") {
        "max-steps"
    } else if (a == "--workers") {
        "workers"
    } else if (a == "--bench") {
        "bench"
    } else {
        None
    }
}

/// Parse all CLI argv tokens into a HAMT options map, rejecting unknown flags and post-'--' args.
pub fn xac_parse_args_loop(args: XacStrList, opts: XacOpts) -> XacResult<Val> {
    if args.is_none() {
        cons(true, opts)
    } else {
        let a = head(args);
        let rest = tail(args);
        let bk = xac_bool_flag_key(a);
        let sk = (if bk.is_none() { xac_str_flag_key(a) } else { None });
        let uk = (if (bk.is_none() && sk.is_none()) { xac_uint_flag_key(a) } else { None });
        if (!bk.is_none()) {
            xac_parse_args_loop(rest, map_put(opts, bk, true))
        } else if (!sk.is_none()) {
            xac_take_str(a, rest, opts, sk)
        } else if (!uk.is_none()) {
            xac_take_uint(a, rest, opts, uk)
        } else if (a == "--assemble") {
            xac_take_assemble(rest, opts)
        } else if (a == "--mod-cache") {
            xac_take_mod_cache(rest, opts)
        } else if (a == "--setup-git-diff") {
            xac_take_git_diff(rest, opts)
        } else if (a == "--caps") {
            xac_take_caps(rest, opts)
        } else if (a == "--acr") {
            xac_parse_args_loop(rest, map_put(map_put(opts, "acr", true), "runtime-set", true))
        } else if (a == "--runtime") {
            xac_take_runtime(rest, opts)
        } else if al_truthy(&(xac_starts_with_p(a, "--runtime="))) {
            xac_set_runtime((&a[10..a.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), rest, opts)
        } else if al_truthy(&(xac_starts_with_p(a, "--fp-contract="))) {
            xac_set_fp_contract((&a[14..a.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), rest, opts)
        } else if (a == "--diag-format") {
            xac_take_diag_format(rest, opts)
        } else if al_truthy(&(xac_starts_with_p(a, "--diag-format="))) {
            xac_set_diag_format((&a[14..a.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), rest, opts)
        } else if (a == "--warn") {
            xac_take_warn(rest, opts)
        } else if al_truthy(&(xac_starts_with_p(a, "--warn="))) {
            xac_set_warn((&a[7..a.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), rest, opts)
        } else if (a == "--acr-workers") {
            xac_take_acr_workers(rest, opts)
        } else if al_truthy(&(xac_starts_with_p(a, "--acr-workers="))) {
            xac_set_acr_workers((&a[14..a.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), rest, opts)
        } else if (a == "--target") {
            xac_take_target(rest, opts)
        } else if (a == "--wasm-min-pages") {
            xac_take_wasm_pages(a, rest, opts, "wasm-min-pages")
        } else if (a == "--wasm-max-pages") {
            xac_take_wasm_pages(a, rest, opts, "wasm-max-pages")
        } else if (a == "--wasm-stack-size") {
            xac_take_wasm_stack(a, rest, opts)
        } else if (a == "--a64-lse") {
            xac_parse_args_loop(rest, map_put(opts, "a64-lse", "on"))
        } else if (a == "--no-a64-lse") {
            xac_parse_args_loop(rest, map_put(opts, "a64-lse", "off"))
        } else if (a == "--a64-dotprod") {
            xac_parse_args_loop(rest, map_put(opts, "a64-dotprod", "on"))
        } else if (a == "--no-a64-dotprod") {
            xac_parse_args_loop(rest, map_put(opts, "a64-dotprod", "off"))
        } else if (a == "--lib-prefix") {
            xac_take_lib_prefix(rest, opts)
        } else if (a == "--lib-tc") {
            xac_take_lib_tc(rest, opts)
        } else if al_truthy(&(xac_starts_with_p(a, "--lib-tc="))) {
            xac_set_lib_tc((&a[9..a.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), rest, opts)
        } else if (a == "--android-api") {
            xac_take_android_api(rest, opts)
        } else if (a == "--minos") {
            xac_take_apple_ver(a, rest, opts, "minos")
        } else if (a == "--sdk-version") {
            xac_take_apple_ver(a, rest, opts, "sdk-version")
        } else if (a == "--link-lib") {
            xac_take_link_arg(a, rest, opts, "link-libs-rev")
        } else if (a == "--link-dir") {
            xac_take_link_arg(a, rest, opts, "link-dirs-rev")
        } else if (a == "--debug-prefix-map") {
            xac_take_link_arg(a, rest, opts, "debug-prefix-map-rev")
        } else if (a == "--quoted-def") {
            xac_take_rep_str(a, rest, opts, "quoted-defs-rev")
        } else if (a == "--source") {
            xac_take_rep_str(a, rest, opts, "sources-rev")
        } else if (a == "--gc-size") {
            xac_take_gc_size(a, rest, opts)
        } else if (a == "--gc-max-heap") {
            xac_take_gc_bytes(a, rest, opts, "gc-max-heap")
        } else if ((a == "--lean-out") || (a == "--out") || (a == "--render-out")) {
            let prev = opts.get("lean-out-flag");
            let flg = (if ((!prev.is_none()) && (!(prev == "--out"))) { prev } else { a });
            xac_take_str(a, rest, map_put(opts, "lean-out-flag", flg), "lean-out")
        } else if (a == "--render") {
            xac_take_render(rest, opts)
        } else if ((a == "--fmt-in-place") || (a == "-i")) {
            xac_parse_args_loop(rest, map_put(map_put(opts, "fmt", true), "fmt-in-place", true))
        } else if (a == "--fmt-check") {
            xac_parse_args_loop(rest, map_put(map_put(opts, "fmt", true), "fmt-check", true))
        } else if (a == "--shake") {
            xac_parse_args_loop(rest, map_put(map_put(opts, "shake", true), "no-shake", None))
        } else if (a == "--no-shake") {
            xac_parse_args_loop(rest, map_put(map_put(opts, "shake", None), "no-shake", true))
        } else if ((a == "-O0") || (a == "--O0")) {
            xac_parse_args_loop(rest, map_put(map_put(map_put(map_put(opts, "o0", true), "o2", None), "opt-size", None), "o1-set", None))
        } else if ((a == "-O1") || (a == "--O1")) {
            xac_parse_args_loop(rest, map_put(map_put(map_put(map_put(opts, "o0", None), "o2", None), "opt-size", None), "o1-set", true))
        } else if ((a == "-O2") || (a == "--O2")) {
            xac_parse_args_loop(rest, map_put(map_put(map_put(opts, "o0", None), "o2", true), "opt-size", None))
        } else if ((a == "-Os") || (a == "--Os")) {
            xac_parse_args_loop(rest, map_put(map_put(map_put(opts, "o0", None), "o2", true), "opt-size", true))
        } else if (a == "--profile-json") {
            xac_parse_args_loop(rest, map_put(map_put(opts, "profile", true), "profile-json", true))
        } else if (a == "--") {
            if rest.is_none() {
                cons(true, opts)
            } else {
                cons(
                    None,
                    concat("arguments after -- are not supported (they would be silently ignored): ", head(rest), " (use --args for function arguments)")
                )
            }
        } else {
            cons(None, concat("unknown argument: ", a))
        }
    }
}

/// Return true when a numeric option string parses to a strictly positive integer.
pub fn xac_pos_uint_str(s: Val) -> bool {
    if s.is_none() {
        None
    } else {
        let v = xac_parse_uint(s);
        ((!v.is_none()) && (v > 0))
    }
}

/// Prepend a flag/value pair onto a reversed argv accumulator when val is non-nil.
pub fn xac_push_opt_kv(rev: XacStrList, flag: String, val: Val) -> XacStrList {
    if val.is_none() {
        rev
    } else {
        cons(val, cons(flag, rev))
    }
}

/// Prepend a boolean flag onto a reversed argv accumulator when enabled.
pub fn xac_push_opt_flag(rev: XacStrList, flag: String, on: Val) -> XacStrList {
    if on.is_none() {
        rev
    } else {
        cons(flag, rev)
    }
}

/// Append execution-time flags (--args, --file-arg, --bench, GC, profiling) to a compiled binary command.
pub fn xac_append_run_flags(base_cmd: XacStrList, opts: XacOpts) -> XacStrList {
    let r0 = reverse(base_cmd);
    let r1 = xac_push_opt_kv(r0, "--args", opts.get("args"));
    let r2 = xac_push_opt_kv(r1, "--file-arg", opts.get("file-arg"));
    let r3 = xac_push_opt_kv(r2, "--aln-file-arg", opts.get("aln-file-arg"));
    let r4 = xac_push_opt_flag(r3, "--raw", opts.get("raw"));
    let r5 = xac_push_opt_flag(r4, "--format-program", opts.get("format-program"));
    let bench_s = opts.get("bench");
    let r6 = if al_truthy(&(xac_pos_uint_str(bench_s))) {
        xac_push_opt_kv(r5, "--bench", bench_s)
    } else {
        r5
    };
    let r7 = xac_push_opt_flag(r6, "--gc-stats", opts.get("gc-stats"));
    let gcsz_s = opts.get("gc-size");
    let r8 = if al_truthy(&(xac_pos_uint_str(gcsz_s))) {
        xac_push_opt_kv(r7, "--gc-size", gcsz_s)
    } else {
        r7
    };
    let r9 = (if al_truthy(&(opts.get("profile-json"))) { xac_push_opt_flag(r8, "--profile-json", true) } else { (if al_truthy(&(opts.get("profile"))) { xac_push_opt_flag(r8, "--profile", true) } else { r8 }) });
    reverse(r9)
}

/// True when identifier name should be ignored by unused/shadow warnings (_-prefixed or keywords).
// local
fn xac_warn_ignored_p(s: String) -> bool {
    (
        (s.len() == 0) ||
        ((al_at(s, 0) == 95) || ((s == "&rest") || ((s == "->") || ((s == "t") || (s == "nil")))))
    )
}

/// Lowercased symbol string for non-nil symbols, or "" for all other values.
// local
fn xac_warn_sym_str(x: Val) -> String {
    if (symbolp(x) && (!x.is_none())) {
        string_downcase(x.to_string())
    } else {
        ""
    }
}

/// Lowercased head symbol name of a pair form, or "".
// local
fn xac_warn_head(f: Val) -> String {
    if pairp(f) {
        xac_warn_sym_str(head(f))
    } else {
        ""
    }
}

/// Extract lowercased definition name from `foo` or `(foo a !e)`.
// local
fn xac_warn_def_name(hdr: Val) -> String {
    if (symbolp(hdr) && (!hdr.is_none())) {
        string_downcase(hdr.to_string())
    } else if pairp(hdr) {
        xac_warn_sym_str(head(hdr))
    } else {
        ""
    }
}

/// Extract binder symbol name from `x` or `(x T)`.
// local
fn xac_warn_binder_name(b: Val) -> String {
    if (symbolp(b) && (!b.is_none())) {
        string_downcase(b.to_string())
    } else if pairp(b) {
        xac_warn_sym_str(head(b))
    } else {
        ""
    }
}

/// Add parameter names from a parameter list into `env`.
// local
fn xac_warn_bind_params(ps: Val, env: XacStrSet) -> XacStrSet {
    if (!pairp(ps)) {
        env
    } else {
        let nm = xac_warn_binder_name(head(ps));
        xac_warn_bind_params(tail(ps), (if ((nm == "") || (nm == "&rest")) { env } else { map_put(env, nm, true) }))
    }
}

/// True when every element of `xs` is a `!`-prefixed capability/effect symbol (e.g. `(!io !fs)`).
// local
fn xac_warn_eff_list_loop(xs: Val) -> bool {
    if xs.is_none() {
        true
    } else if (!pairp(xs)) {
        None
    } else {
        let s = xac_warn_sym_str(head(xs));
        if ((s.len() > 1) && (al_at(s, 0) == 33)) {
            xac_warn_eff_list_loop(tail(xs))
        } else {
            None
        }
    }
}

/// True when `xs` is a non-empty proper list of `!`-prefixed effect symbols, never a function call like `(!fn x)`.
// local
fn xac_warn_eff_list_p(xs: Val) -> bool {
    if (!pairp(xs)) {
        None
    } else {
        xac_warn_eff_list_loop(xs)
    }
}

/// Skip an optional `-> RetType` before a lambda body: lambdas take no body effect tag, so a leading `!x` or `(!f !x)` is an expression.
// local
fn xac_warn_skip_ret(body: Val) -> Val {
    if (pairp(body) && (xac_warn_sym_str(head(body)) == "->") && pairp(tail(body))) {
        tail(tail(body))
    } else {
        body
    }
}

/// Skip optional `-> RetType` and optional effect tag (`!io` or `(!io !fs)`) before a function body.
// local
fn xac_warn_skip_ret_eff(body: Val) -> Val {
    let b1 = if (pairp(body) && (xac_warn_sym_str(head(body)) == "->") && pairp(tail(body))) {
        tail(tail(body))
    } else {
        body
    };
    let h = (if pairp(b1) { head(b1) } else { None });
    let hs = xac_warn_sym_str(h);
    let is_eff = (if ((hs.len() > 1) && (al_at(hs, 0) == 33)) { true } else { xac_warn_eff_list_p(h) });
    if (al_truthy(&(is_eff)) && pairp(tail(b1))) {
        tail(b1)
    } else {
        b1
    }
}

/// Push all elements of a list onto worklist `stk`.
// local
fn xac_warn_push_list(xs: Val, stk: Vec<Val>) -> Vec<Val> {
    if (!pairp(xs)) {
        stk
    } else {
        xac_warn_push_list(tail(xs), cons(head(xs), stk))
    }
}

/// Push all elements of vector `v` from `i` to `n` onto worklist `stk`.
// local
fn xac_warn_push_vec(v: Vec<Val>, i: i64, n: i64, stk: Vec<Val>) -> Vec<Val> {
    if (i >= n) {
        stk
    } else {
        xac_warn_push_vec(v, al_wrap((i + 1)), n, cons(al_at(v, i), stk))
    }
}

/// Collect every symbol token appearing in `stk` (including quoted/quasiquoted forms) plus `alias/` prefixes.
/// Index of the last `/` byte in `s`, or -1 when absent.
// local
fn xac_warn_last_slash(s: String, i: i64, n: i64, last: i64) -> i64 {
    if (i >= n) {
        last
    } else {
        xac_warn_last_slash(s, al_wrap((i + 1)), n, (if (al_at(s, i) == 47) { i } else { last }))
    }
}

/// Collect every symbol token appearing in `stk` (including quoted/quasiquoted forms) plus module qualifiers.
// local
fn xac_warn_collect_syms_stk(stk: Vec<Val>, acc: XacStrSet) -> XacStrSet {
    if stk.is_none() {
        acc
    } else {
        let x = head(stk);
        let rest = tail(stk);
        if (symbolp(x) && (!x.is_none())) {
            let s = string_downcase(x.to_string());
            let sl = xac_warn_last_slash(s, 0, s.len(), -1);
            let a1 = map_put(acc, s, true);
            let a2 = if (sl > 0) {
                map_put(a1, concat("@pfx:", (&s[0..al_wrap((sl + 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)), true)
            } else {
                a1
            };
            xac_warn_collect_syms_stk(rest, a2)
        } else if pairp(x) {
            xac_warn_collect_syms_stk(cons(head(x), cons(tail(x), rest)), acc)
        } else if vecp(x) {
            xac_warn_collect_syms_stk(xac_warn_push_vec(x, 0, x.len(), rest), acc)
        } else {
            xac_warn_collect_syms_stk(rest, acc)
        }
    }
}

/// Increment counts in `cnts` for every key in `ks`.
// local
fn xac_warn_bump_counts(ks: XacStrList, cnts: XacStrIntMap) -> XacStrIntMap {
    if ks.is_none() {
        cnts
    } else {
        let k = head(ks);
        xac_warn_bump_counts(tail(ks), map_put(cnts, k, al_wrap((al_map_get_or(cnts, k, 0) + 1))))
    }
}

/// Flatten top-level forms (unpacking `(module M ...)` bodies) while collecting `(export ...)` symbols.
// local
fn xac_warn_flatten_top(forms: Val, acc: Vec<Val>, exps: XacStrSet) -> (Vec<Val>, XacStrSet) {
    if (!pairp(forms)) {
        cons(reverse(acc), exps)
    } else {
        let f = head(forms);
        let h = xac_warn_head(f);
        if ((h == "module") && pairp(tail(f)) && pairp(tail(tail(f)))) {
            xac_warn_flatten_top(append(tail(tail(f)), tail(forms)), acc, exps)
        } else if (h == "export") {
            xac_warn_flatten_top(tail(forms), cons(f, acc), xac_warn_collect_syms_stk(tail(f), exps))
        } else {
            xac_warn_flatten_top(tail(forms), cons(f, acc), exps)
        }
    }
}

/// Build per-form symbol presence counts across all non-import top-level forms so imports never self-count.
// local
fn xac_warn_count_forms(forms: Vec<Val>, cnts: XacStrIntMap) -> XacStrIntMap {
    if forms.is_none() {
        cnts
    } else if (xac_warn_head(head(forms)) == "import") {
        xac_warn_count_forms(tail(forms), cnts)
    } else {
        let fset = xac_warn_collect_syms_stk(vec![head(forms)], HashMap::new());
        xac_warn_count_forms(tail(forms), xac_warn_bump_counts(map_keys(fset), cnts))
    }
}

/// True when any symbol in `:only` list `xs` appears in at least one non-import top-level form.
// local
fn xac_warn_any_only_used_p(xs: Val, cnts: XacStrIntMap) -> bool {
    if (!pairp(xs)) {
        None
    } else {
        let nm = xac_warn_sym_str(head(xs));
        if ((nm.len() > 0) && (al_map_get_or(cnts, nm, 0) > 0)) {
            true
        } else {
            xac_warn_any_only_used_p(tail(xs), cnts)
        }
    }
}

/// Inspect one `(import ...)` form and return a warning tuple `(vec "unused" sym msg "" 'import)` or nil.
// local
fn xac_warn_check_import(f: Val, cnts: XacStrIntMap, exps: XacStrSet) -> Val {
    if (!(pairp(tail(f)) && pairp(tail(tail(f))))) {
        None
    } else {
        let mod_nm = xac_warn_sym_str(nth(1, f));
        let kw = xac_warn_sym_str(nth(2, f));
        let arg = (if pairp(tail(tail(tail(f)))) { nth(3, f) } else { None });
        if (kw == ":as") {
            let al = xac_warn_sym_str(arg);
            if ((!al_truthy(&(xac_warn_ignored_p(al)))) &&
                (al_map_get_or(cnts, concat("@pfx:", al, "/"), 0) == 0) &&
                (!exps.contains_key(al))) {
                vec!["unused", mod_nm, concat("unused import '", mod_nm, "' (alias '", al, "')"), "", sym("import")]
            } else {
                None
            }
        } else if ((kw == ":only") && pairp(arg)) {
            if ((!(al_truthy(&(xac_warn_any_only_used_p(arg, cnts))))) &&
                (al_map_get_or(cnts, concat("@pfx:", mod_nm, "/"), 0) == 0)) {
                vec!["unused", mod_nm, concat("unused import '", mod_nm, "'"), "", sym("import")]
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Check top-level private `def-`/`defun-local` definitions and explicit imports for unused items.
// local
fn xac_warn_top_unused(forms: Vec<Val>, cnts: XacStrIntMap, exps: XacStrSet, acc: Vec<Vec<Val>>) -> Vec<Vec<Val>> {
    if forms.is_none() {
        reverse(acc)
    } else {
        let f = head(forms);
        let h = xac_warn_head(f);
        if (((h == "def-") || (h == "defun-local")) && pairp(tail(f))) {
            let nm = xac_warn_def_name(nth(1, f));
            if ((!al_truthy(&(xac_warn_ignored_p(nm)))) &&
                (!(nm == "main")) &&
                (!(nm == "xa-cli-main")) &&
                (!exps.contains_key(nm)) &&
                (al_map_get_or(cnts, nm, 0) <= 1)) {
                xac_warn_top_unused(tail(forms), cnts, exps, cons(vec!["unused", nm, concat("unused private function '", nm, "'"), "", sym("def")], acc))
            } else {
                xac_warn_top_unused(tail(forms), cnts, exps, acc)
            }
        } else if (h == "import") {
            let w = xac_warn_check_import(f, cnts, exps);
            xac_warn_top_unused(tail(forms), cnts, exps, (if al_truthy(&(w)) { cons(w, acc) } else { acc }))
        } else {
            xac_warn_top_unused(tail(forms), cnts, exps, acc)
        }
    }
}

/// Collect bare nullary constructor names from `(data TypeName Ctor1 (Ctor2 ...) ...)` clauses into `acc`.
// local
fn xac_warn_add_data_ctors(cs: Val, acc: XacStrSet) -> XacStrSet {
    if (!pairp(cs)) {
        acc
    } else {
        let c = head(cs);
        xac_warn_add_data_ctors(tail(cs), if (symbolp(c) && (!c.is_none())) {
            map_put(acc, string_downcase(c.to_string()), true)
        } else {
            acc
        })
    }
}

/// Collect all nullary `(data ...)` constructor names declared in `forms` into a lowercase name set.
// local
fn xac_warn_collect_ctors(forms: Vec<Val>, acc: XacStrSet) -> XacStrSet {
    if forms.is_none() {
        acc
    } else {
        let f = head(forms);
        let h = xac_warn_head(f);
        if ((h == "data") && pairp(tail(f)) && pairp(tail(tail(f)))) {
            xac_warn_collect_ctors(tail(forms), xac_warn_add_data_ctors(tail(tail(f)), acc))
        } else {
            xac_warn_collect_ctors(tail(forms), acc)
        }
    }
}

/// True when symbol `p` in a `match` pattern binds a local variable (not wildcard, bool, keyword, qualified, or nullary ctor).
// local
fn xac_warn_pat_var_p(p: Val, ctors: XacStrSet) -> bool {
    if (!(symbolp(p) && (!p.is_none()))) {
        None
    } else {
        let raw = p.to_string();
        if (raw.len() == 0) {
            None
        } else {
            let c0 = al_at(raw, 0);
            let low = string_downcase(raw);
            (
                (!(c0 == 58)) &&
                (
                    (string_find(raw, "/", 0) < 0) &&
                    (
                        (!ctors.contains_key(low)) &&
                        (
                            (!(low == "_")) &&
                            ((!(low == "t")) && ((!(low == "nil")) && ((!(low == "else")) && (!(low == "&rest")))))
                        )
                    )
                )
            )
        }
    }
}

/// Extract binders and sub-patterns from `(record ...)` field specs, ignoring `:opt` default expressions.
// local
fn xac_warn_bind_rec_fields(fs: Val, stk: Vec<Val>, env: XacStrSet) -> (Vec<Val>, XacStrSet) {
    if (!pairp(fs)) {
        cons(stk, env)
    } else {
        let f = head(fs);
        if (!pairp(f)) {
            xac_warn_bind_rec_fields(tail(fs), stk, env)
        } else {
            let ks = xac_warn_sym_str(head(f));
            let r = tail(f);
            if r.is_none() {
                let e1 = if ((ks.len() > 1) && (al_at(ks, 0) == 58)) {
                    map_put(env, (&ks[1..ks.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), true)
                } else {
                    env
                };
                xac_warn_bind_rec_fields(tail(fs), stk, e1)
            } else if ((xac_warn_sym_str(head(r)) == ":opt") && pairp(tail(r))) {
                xac_warn_bind_rec_fields(tail(fs), cons(nth(1, r), stk), env)
            } else {
                xac_warn_bind_rec_fields(tail(fs), cons(head(r), stk), env)
            }
        }
    }
}

/// Collect `:opt` default expressions and nested sub-patterns from `(record ...)` field specs.
// local
fn xac_warn_rec_dflts(fs: Val, stk: Vec<Val>, acc: Vec<Val>) -> (Vec<Val>, Vec<Val>) {
    if (!pairp(fs)) {
        cons(stk, acc)
    } else {
        let f = head(fs);
        if (pairp(f) && pairp(tail(f))) {
            let r = tail(f);
            if ((xac_warn_sym_str(head(r)) == ":opt") && pairp(tail(r))) {
                let acc1 = (if pairp(tail(tail(r))) { cons(nth(2, r), acc) } else { acc });
                xac_warn_rec_dflts(tail(fs), cons(nth(1, r), stk), acc1)
            } else {
                xac_warn_rec_dflts(tail(fs), cons(head(r), stk), acc)
            }
        } else {
            xac_warn_rec_dflts(tail(fs), stk, acc)
        }
    }
}

/// Collect all `:opt` default expressions embedded in `(record ...)` patterns so free-var and shadow walks visit them.
// local
fn xac_warn_collect_pat_dflts(stk: Vec<Val>, acc: Vec<Val>) -> Vec<Val> {
    if stk.is_none() {
        acc
    } else {
        let p = head(stk);
        let rest = tail(stk);
        if (!pairp(p)) {
            xac_warn_collect_pat_dflts(rest, acc)
        } else {
            let h = xac_warn_sym_str(head(p));
            if ((h == "quote") || (h == "quasiquote")) {
                xac_warn_collect_pat_dflts(rest, acc)
            } else if (h == ":") {
                xac_warn_collect_pat_dflts((if pairp(tail(p)) { cons(nth(1, p), rest) } else { rest }), acc)
            } else if (h == "record") {
                let r = xac_warn_rec_dflts(tail(p), rest, acc);
                xac_warn_collect_pat_dflts(head(r), tail(r))
            } else {
                xac_warn_collect_pat_dflts(xac_warn_push_list(tail(p), rest), acc)
            }
        }
    }
}

/// Bind pattern variables from a `match` pattern into `env`.
// local
fn xac_warn_bind_pat_stk(stk: Vec<Val>, ctors: XacStrSet, env: XacStrSet) -> XacStrSet {
    if stk.is_none() {
        env
    } else {
        let p = head(stk);
        let rest = tail(stk);
        if al_truthy(&(xac_warn_pat_var_p(p, ctors))) {
            xac_warn_bind_pat_stk(rest, ctors, map_put(env, string_downcase(p.to_string()), true))
        } else if pairp(p) {
            let h = xac_warn_sym_str(head(p));
            if ((h == "quote") || (h == "quasiquote")) {
                xac_warn_bind_pat_stk(rest, ctors, env)
            } else if (h == ":") {
                xac_warn_bind_pat_stk((if pairp(tail(p)) { cons(nth(1, p), rest) } else { rest }), ctors, env)
            } else if (h == "record") {
                let r = xac_warn_bind_rec_fields(tail(p), rest, env);
                xac_warn_bind_pat_stk(head(r), ctors, tail(r))
            } else {
                xac_warn_bind_pat_stk(xac_warn_push_list(tail(p), rest), ctors, env)
            }
        } else {
            xac_warn_bind_pat_stk(rest, ctors, env)
        }
    }
}

/// True when `target` is bound by any pair in `bnds` (let binding list).
// local
fn xac_warn_bnds_bind_p(bnds: Val, target: String) -> bool {
    if (!pairp(bnds)) {
        None
    } else {
        let b = head(bnds);
        if (pairp(b) && (xac_warn_binder_name(head(b)) == target)) {
            true
        } else {
            xac_warn_bnds_bind_p(tail(bnds), target)
        }
    }
}

/// Push binding init expressions of `let` onto `stk` with `qq=0`.
// local
fn xac_warn_push_let_inits(bnds: Val, stk: Vec<Val>) -> Vec<Val> {
    if (!pairp(bnds)) {
        stk
    } else {
        let b = head(bnds);
        xac_warn_push_let_inits(tail(bnds), (if (pairp(b) && pairp(tail(b))) { cons(cons(nth(1, b), 0), stk) } else { stk }))
    }
}

/// Push `let*` init expressions (and `body` if `target` is never rebound) onto `stk` until `target` is shadowed.
// local
fn xac_warn_push_letstar_free(bnds: Val, body: Val, target: String, stk: Vec<Val>) -> Vec<Val> {
    if (!pairp(bnds)) {
        xac_warn_push_qlist(body, 0, stk)
    } else {
        let b = head(bnds);
        let s1 = (if (pairp(b) && pairp(tail(b))) { cons(cons(nth(1, b), 0), stk) } else { stk });
        if (pairp(b) && (xac_warn_binder_name(head(b)) == target)) {
            s1
        } else {
            xac_warn_push_letstar_free(tail(bnds), body, target, s1)
        }
    }
}

/// Push list elements paired with quasiquote depth `qq` onto `stk`.
// local
fn xac_warn_push_qlist(xs: Val, qq: i64, stk: Vec<Val>) -> Vec<Val> {
    if (!pairp(xs)) {
        stk
    } else {
        xac_warn_push_qlist(tail(xs), qq, cons(cons(head(xs), qq), stk))
    }
}

/// Push `case` clause body expressions onto `stk`, skipping quoted key datums.
// local
fn xac_warn_push_case_free(cls: Val, stk: Vec<Val>) -> Vec<Val> {
    if (!pairp(cls)) {
        stk
    } else {
        let cl = head(cls);
        xac_warn_push_case_free(tail(cls), (if (pairp(cl) && pairp(tail(cl))) { xac_warn_push_qlist(tail(cl), 0, stk) } else { stk }))
    }
}

/// Push `match` record-pattern defaults and non-shadowed clause bodies onto `stk`.
// local
fn xac_warn_push_match_free(cls: Val, target: String, ctors: XacStrSet, stk: Vec<Val>) -> Vec<Val> {
    if (!pairp(cls)) {
        stk
    } else {
        let cl = head(cls);
        if pairp(cl) {
            let dflts = xac_warn_collect_pat_dflts(vec![head(cl)], None);
            let s1 = xac_warn_push_qlist(dflts, 0, stk);
            let s2 = if (!((xac_warn_bind_pat_stk(vec![head(cl)], ctors, HashMap::new())).contains_key(target))) {
                xac_warn_push_qlist(tail(cl), 0, s1)
            } else {
                s1
            };
            xac_warn_push_match_free(tail(cls), target, ctors, s2)
        } else {
            xac_warn_push_match_free(tail(cls), target, ctors, stk)
        }
    }
}

/// Collect all locally defined `defmacro` names in `forms` into a lowercase name set.
// local
fn xac_warn_collect_local_macros(forms: Vec<Val>, acc: XacStrSet) -> XacStrSet {
    if forms.is_none() {
        acc
    } else {
        let f = head(forms);
        let h = xac_warn_head(f);
        if ((h == "defmacro") && pairp(tail(f))) {
            let nm = xac_warn_def_name(nth(1, f));
            xac_warn_collect_local_macros(tail(forms), (if (nm == "") { acc } else { map_put(acc, nm, true) }))
        } else {
            xac_warn_collect_local_macros(tail(forms), acc)
        }
    }
}

/// Explicit-stack lexical free-variable check: true when `target` appears free in `stk` (or a local macro call could capture it).
// local
fn xac_warn_free_stk(target: String, ctx: (XacStrSet, XacStrSet), stk: Vec<Val>) -> bool {
    if stk.is_none() {
        None
    } else {
        let it = head(stk);
        let ex = head(it);
        let qq = tail(it);
        let rest = tail(stk);
        if (symbolp(ex) && (!ex.is_none())) {
            if ((qq == 0) && (string_downcase(ex.to_string()) == target)) {
                true
            } else {
                xac_warn_free_stk(target, ctx, rest)
            }
        } else if (!pairp(ex)) {
            xac_warn_free_stk(target, ctx, rest)
        } else {
            let h = xac_warn_sym_str(head(ex));
            let args = tail(ex);
            if ((qq == 0) && (h == "quote")) {
                xac_warn_free_stk(target, ctx, rest)
            } else if (h == "quasiquote") {
                xac_warn_free_stk(target, ctx, xac_warn_push_qlist(args, al_wrap((qq + 1)), rest))
            } else if ((h == "unquote") || (h == "unquote-splicing")) {
                if (qq > 0) {
                    xac_warn_free_stk(target, ctx, xac_warn_push_qlist(args, al_wrap((qq - 1)), rest))
                } else {
                    xac_warn_free_stk(target, ctx, rest)
                }
            } else if (qq > 0) {
                xac_warn_free_stk(target, ctx, cons(cons(head(ex), qq), cons(cons(tail(ex), qq), rest)))
            } else if ctx.0.contains_key(h) {
                true
            } else if (((h == "let") || (h == "par-let")) && pairp(args)) {
                let named = ((h == "let") && (symbolp(head(args)) && ((!head(args).is_none()) && pairp(tail(args)))));
                let lname = (if al_truthy(&(named)) { xac_warn_sym_str(head(args)) } else { "" });
                let bnds = (if al_truthy(&(named)) { nth(1, args) } else { head(args) });
                let body = (if al_truthy(&(named)) { tail(tail(args)) } else { tail(args) });
                let s1 = xac_warn_push_let_inits(bnds, rest);
                let s2 = if ((lname == target) || al_truthy(&(xac_warn_bnds_bind_p(bnds, target)))) {
                    s1
                } else {
                    xac_warn_push_qlist(body, 0, s1)
                };
                xac_warn_free_stk(target, ctx, s2)
            } else if ((h == "let*") && pairp(args)) {
                xac_warn_free_stk(target, ctx, xac_warn_push_letstar_free(head(args), tail(args), target, rest))
            } else if ((h == "lambda") && pairp(args)) {
                if (xac_warn_bind_params(head(args), HashMap::new())).contains_key(target) {
                    xac_warn_free_stk(target, ctx, rest)
                } else {
                    xac_warn_free_stk(target, ctx, xac_warn_push_qlist(xac_warn_skip_ret(tail(args)), 0, rest))
                }
            } else if (((h == "bind") || (h == "mv-let")) && pairp(args) && pairp(tail(args))) {
                let s1 = cons(cons(nth(1, args), 0), rest);
                let s2 = if (xac_warn_bind_params(head(args), HashMap::new())).contains_key(target) {
                    s1
                } else {
                    xac_warn_push_qlist(tail(tail(args)), 0, s1)
                };
                xac_warn_free_stk(target, ctx, s2)
            } else if ((h == "case") && pairp(args)) {
                xac_warn_free_stk(target, ctx, cons(cons(head(args), 0), xac_warn_push_case_free(tail(args), rest)))
            } else if (((h == "match") || (h == "recv-match-timeout")) && pairp(args)) {
                xac_warn_free_stk(target, ctx, cons(cons(head(args), 0), xac_warn_push_match_free(tail(args), target, ctx.1, rest)))
            } else if (h == "recv-match") {
                xac_warn_free_stk(target, ctx, xac_warn_push_match_free(args, target, ctx.1, rest))
            } else {
                xac_warn_free_stk(target, ctx, xac_warn_push_qlist(ex, 0, rest))
            }
        }
    }
}

/// Push `(vec expr env qq lenv)` frames for a list of expressions onto `stk`.
// local
fn xac_warn_push_frames(xs: Val, env: XacStrSet, qq: i64, lenv: XacStrSet, stk: Vec<Vec<Val>>) -> Vec<Vec<Val>> {
    if (!pairp(xs)) {
        stk
    } else {
        xac_warn_push_frames(tail(xs), env, qq, lenv, cons(vec![head(xs), env, qq, lenv], stk))
    }
}

/// Check all bindings of one `let`/`par-let` form for unused/shadow warnings and return `(vec body-env new-stk new-warns)`.
// local
fn xac_warn_check_let(bnds: Val, body: Val, env: XacStrSet, benv: XacStrSet, lenv: XacStrSet, blenv: XacStrSet, mask: i64, ctx: (XacStrSet, XacStrSet), fn_: String, lbl: String, stk: Vec<Vec<Val>>, warns: Vec<Vec<Val>>) -> Vec<Val> {
    if (!pairp(bnds)) {
        vec![benv, xac_warn_push_frames(body, benv, 0, blenv, stk), warns]
    } else {
        let b = head(bnds);
        if (!(pairp(b) && pairp(tail(b)))) {
            xac_warn_check_let(tail(bnds), body, env, benv, lenv, blenv, mask, ctx, fn_, lbl, stk, warns)
        } else {
            let nm = xac_warn_binder_name(head(b));
            let ign = xac_warn_ignored_p(nm);
            let stag = (if lenv.contains_key(nm) { sym("shadow-local") } else { sym("shadow-param") });
            let w1 = if ((!al_truthy(&(ign))) && (!((mask & 2) == 0)) && env.contains_key(nm)) {
                cons(vec!["shadow", nm, concat("variable '", nm, "' shadows outer binding"), fn_, stag], warns)
            } else {
                warns
            };
            let w2 = if ((!al_truthy(&(ign))) &&
                    (!((mask & 1) == 0)) &&
                    (!(al_truthy(&(xac_warn_free_stk(nm, ctx, xac_warn_push_qlist(body, 0, None))))))) {
                cons(vec!["unused", nm, concat("unused variable '", nm, "' in ", lbl), fn_, sym("unused")], w1)
            } else {
                w1
            };
            let benv2 = (if (nm == "") { benv } else { map_put(benv, nm, true) });
            let blenv2 = (if (nm == "") { blenv } else { map_put(blenv, nm, true) });
            xac_warn_check_let(tail(bnds), body, env, benv2, lenv, blenv2, mask, ctx, fn_, lbl, cons(vec![nth(1, b), env, 0, lenv], stk), w2)
        }
    }
}

/// Check all bindings of one `let*` form sequentially for unused/shadow warnings and return `(vec new-stk new-warns)`.
// local
fn xac_warn_check_letstar(bnds: Val, body: Val, env: XacStrSet, lenv: XacStrSet, mask: i64, ctx: (XacStrSet, XacStrSet), fn_: String, stk: Vec<Vec<Val>>, warns: Vec<Vec<Val>>) -> Vec<Val> {
    if (!pairp(bnds)) {
        vec![xac_warn_push_frames(body, env, 0, lenv, stk), warns]
    } else {
        let b = head(bnds);
        if (!(pairp(b) && pairp(tail(b)))) {
            xac_warn_check_letstar(tail(bnds), body, env, lenv, mask, ctx, fn_, stk, warns)
        } else {
            let nm = xac_warn_binder_name(head(b));
            let ign = xac_warn_ignored_p(nm);
            let stag = (if lenv.contains_key(nm) { sym("shadow-local") } else { sym("shadow-param") });
            let w1 = if ((!al_truthy(&(ign))) && (!((mask & 2) == 0)) && env.contains_key(nm)) {
                cons(vec!["shadow", nm, concat("variable '", nm, "' shadows outer binding"), fn_, stag], warns)
            } else {
                warns
            };
            let w2 = if ((!al_truthy(&(ign))) &&
                    (!((mask & 1) == 0)) &&
                    (!(al_truthy(&(xac_warn_free_stk(nm, ctx, xac_warn_push_letstar_free(tail(bnds), body, nm, None))))))) {
                cons(vec!["unused", nm, concat("unused variable '", nm, "' in let*"), fn_, sym("unused")], w1)
            } else {
                w1
            };
            let env2 = (if (nm == "") { env } else { map_put(env, nm, true) });
            let lenv2 = (if (nm == "") { lenv } else { map_put(lenv, nm, true) });
            xac_warn_check_letstar(tail(bnds), body, env2, lenv2, mask, ctx, fn_, cons(vec![nth(1, b), env, 0, lenv], stk), w2)
        }
    }
}

/// Push `case` clause body frames onto `stk`, skipping quoted key datums.
// local
fn xac_warn_push_case_frames(cls: Val, env: XacStrSet, lenv: XacStrSet, stk: Vec<Vec<Val>>) -> Vec<Vec<Val>> {
    if (!pairp(cls)) {
        stk
    } else {
        let cl = head(cls);
        xac_warn_push_case_frames(tail(cls), env, lenv, if (pairp(cl) && pairp(tail(cl))) {
            xac_warn_push_frames(tail(cl), env, 0, lenv, stk)
        } else {
            stk
        })
    }
}

/// Push `match` record-pattern defaults (in outer `env`/`lenv`) and clause bodies (with pattern vars bound) onto `stk`.
// local
fn xac_warn_push_match_frames(cls: Val, env: XacStrSet, lenv: XacStrSet, ctors: XacStrSet, stk: Vec<Vec<Val>>) -> Vec<Vec<Val>> {
    if (!pairp(cls)) {
        stk
    } else {
        let cl = head(cls);
        if pairp(cl) {
            let dflts = xac_warn_collect_pat_dflts(vec![head(cl)], None);
            let s1 = xac_warn_push_frames(dflts, env, 0, lenv, stk);
            let env2 = xac_warn_bind_pat_stk(vec![head(cl)], ctors, env);
            let lenv2 = xac_warn_bind_pat_stk(vec![head(cl)], ctors, lenv);
            xac_warn_push_match_frames(tail(cls), env, lenv, ctors, xac_warn_push_frames(tail(cl), env2, 0, lenv2, s1))
        } else {
            xac_warn_push_match_frames(tail(cls), env, lenv, ctors, stk)
        }
    }
}

/// Explicit-stack body walker collecting unused/shadow warnings for one function.
// local
fn xac_warn_walk_fn(stk: Vec<Vec<Val>>, mask: i64, ctx: (XacStrSet, XacStrSet), fn_: String, warns: Vec<Vec<Val>>) -> Vec<Vec<Val>> {
    if stk.is_none() {
        warns
    } else {
        let fr = head(stk);
        let ex = al_at(fr, 0);
        let env = al_at(fr, 1);
        let qq = al_at(fr, 2);
        let lenv = al_at(fr, 3);
        let rest = tail(stk);
        if (!pairp(ex)) {
            xac_warn_walk_fn(rest, mask, ctx, fn_, warns)
        } else {
            let h = xac_warn_sym_str(head(ex));
            let args = tail(ex);
            if ((qq == 0) && (h == "quote")) {
                xac_warn_walk_fn(rest, mask, ctx, fn_, warns)
            } else if (h == "quasiquote") {
                xac_warn_walk_fn(xac_warn_push_frames(args, env, al_wrap((qq + 1)), lenv, rest), mask, ctx, fn_, warns)
            } else if ((h == "unquote") || (h == "unquote-splicing")) {
                if (qq > 0) {
                    xac_warn_walk_fn(xac_warn_push_frames(args, env, al_wrap((qq - 1)), lenv, rest), mask, ctx, fn_, warns)
                } else {
                    xac_warn_walk_fn(rest, mask, ctx, fn_, warns)
                }
            } else if (qq > 0) {
                xac_warn_walk_fn(cons(vec![head(ex), env, qq, lenv], cons(vec![tail(ex), env, qq, lenv], rest)), mask, ctx, fn_, warns)
            } else if (((h == "let") || (h == "par-let")) && pairp(args)) {
                let named = ((h == "let") && (symbolp(head(args)) && ((!head(args).is_none()) && pairp(tail(args)))));
                let lname = (if al_truthy(&(named)) { xac_warn_sym_str(head(args)) } else { "" });
                let bnds = (if al_truthy(&(named)) { nth(1, args) } else { head(args) });
                let body = (if al_truthy(&(named)) { tail(tail(args)) } else { tail(args) });
                let benv0 = (if (lname == "") { env } else { map_put(env, lname, true) });
                let blenv0 = (if (lname == "") { lenv } else { map_put(lenv, lname, true) });
                let r = xac_warn_check_let(bnds, body, env, benv0, lenv, blenv0, mask, ctx, fn_, h, rest, warns);
                xac_warn_walk_fn(al_at(r, 1), mask, ctx, fn_, al_at(r, 2))
            } else if ((h == "let*") && pairp(args)) {
                let r = xac_warn_check_letstar(head(args), tail(args), env, lenv, mask, ctx, fn_, rest, warns);
                xac_warn_walk_fn(al_at(r, 0), mask, ctx, fn_, al_at(r, 1))
            } else if ((h == "lambda") && pairp(args)) {
                let env2 = xac_warn_bind_params(head(args), env);
                let lenv2 = xac_warn_bind_params(head(args), lenv);
                xac_warn_walk_fn(xac_warn_push_frames(xac_warn_skip_ret(tail(args)), env2, 0, lenv2, rest), mask, ctx, fn_, warns)
            } else if (((h == "bind") || (h == "mv-let")) && pairp(args) && pairp(tail(args))) {
                let env2 = xac_warn_bind_params(head(args), env);
                let lenv2 = xac_warn_bind_params(head(args), lenv);
                xac_warn_walk_fn(cons(vec![nth(1, args), env, 0, lenv], xac_warn_push_frames(tail(tail(args)), env2, 0, lenv2, rest)), mask, ctx, fn_, warns)
            } else if ((h == "case") && pairp(args)) {
                xac_warn_walk_fn(cons(vec![head(args), env, 0, lenv], xac_warn_push_case_frames(tail(args), env, lenv, rest)), mask, ctx, fn_, warns)
            } else if (((h == "match") || (h == "recv-match-timeout")) && pairp(args)) {
                xac_warn_walk_fn(cons(vec![head(args), env, 0, lenv], xac_warn_push_match_frames(tail(args), env, lenv, ctx.1, rest)), mask, ctx, fn_, warns)
            } else if (h == "recv-match") {
                xac_warn_walk_fn(xac_warn_push_match_frames(args, env, lenv, ctx.1, rest), mask, ctx, fn_, warns)
            } else {
                xac_warn_walk_fn(xac_warn_push_frames(ex, env, 0, lenv, rest), mask, ctx, fn_, warns)
            }
        }
    }
}

/// Walk all function definitions (including `(impl ...)` bodies) to collect local unused/shadow warnings.
// local
fn xac_warn_walk_defs(forms: Vec<Val>, mask: i64, ctx: (XacStrSet, XacStrSet), acc: Vec<Vec<Val>>) -> Vec<Vec<Val>> {
    if forms.is_none() {
        reverse(acc)
    } else {
        let f = head(forms);
        let h = xac_warn_head(f);
        if (((h == "def") || (h == "def-") || (h == "defun") || (h == "defun-local") || (h == "defmacro")) &&
            pairp(tail(f)) &&
            pairp(tail(tail(f)))) {
            let fn_ = xac_warn_def_name(nth(1, f));
            let env0 = xac_warn_bind_params(nth(2, f), HashMap::new());
            let body = xac_warn_skip_ret_eff(tail(tail(tail(f))));
            let ws = xac_warn_walk_fn(xac_warn_push_frames(body, env0, 0, HashMap::new(), None), mask, ctx, fn_, acc);
            xac_warn_walk_defs(tail(forms), mask, ctx, ws)
        } else if ((h == "impl") && pairp(tail(f)) && pairp(tail(tail(f)))) {
            xac_warn_walk_defs(append(tail(tail(f)), tail(forms)), mask, ctx, acc)
        } else {
            xac_warn_walk_defs(tail(forms), mask, ctx, acc)
        }
    }
}

/// True for ASCII bytes that belong to a bare Lisp symbol token.
// local
fn xac_warn_sym_ch_p(c: i64) -> bool {
    (
        (c > 32) &&
        (
            (c < 127) &&
            (
                (!(c == 40)) &&
                (
                    (!(c == 41)) &&
                    (
                        (!(c == 91)) &&
                        (
                            (!(c == 93)) &&
                            (
                                (!(c == 34)) &&
                                ((!(c == 39)) && ((!(c == 59)) && ((!(c == 44)) && ((!(c == 96)) && (!(c == 124))))))
                            )
                        )
                    )
                )
            )
        )
    )
}

/// Skip a double-quoted string literal starting at `i`, returning `(vec next-i next-ln next-ls)`.
// local
fn xac_warn_skip_str(s: String, i: i64, n: i64, ln: i64, ls: i64) -> Vec<Val> {
    if (i >= n) {
        vec![i, ln, ls]
    } else if (al_at(s, i) == 92) {
        if ((al_wrap((i + 1)) < n) && (al_at(s, al_wrap((i + 1))) == 10)) {
            xac_warn_skip_str(s, al_wrap((i + 2)), n, al_wrap((ln + 1)), al_wrap((i + 2)))
        } else {
            xac_warn_skip_str(s, al_wrap((i + 2)), n, ln, ls)
        }
    } else if (al_at(s, i) == 34) {
        vec![al_wrap((i + 1)), ln, ls]
    } else if (al_at(s, i) == 10) {
        xac_warn_skip_str(s, al_wrap((i + 1)), n, al_wrap((ln + 1)), al_wrap((i + 1)))
    } else {
        xac_warn_skip_str(s, al_wrap((i + 1)), n, ln, ls)
    }
}

/// Scan a `|...|` escaped symbol starting right after the opening `|`, returning `(vec next-i next-ln next-ls content)`.
// local
fn xac_warn_read_pipe_sym(s: String, i: i64, n: i64, ln: i64, ls: i64, acc: XacStrList) -> Vec<Val> {
    if (i >= n) {
        vec![i, ln, ls, bytes_concat(reverse(acc))]
    } else {
        let c = al_at(s, i);
        if ((c == 92) && (al_wrap((i + 1)) < n)) {
            let nc = al_at(s, al_wrap((i + 1)));
            let nln = (if (nc == 10) { al_wrap((ln + 1)) } else { ln });
            let nls = (if (nc == 10) { al_wrap((i + 2)) } else { ls });
            xac_warn_read_pipe_sym(s, al_wrap((i + 2)), n, nln, nls, cons(bytes_byte(nc), acc))
        } else if (c == 124) {
            vec![al_wrap((i + 1)), ln, ls, bytes_concat(reverse(acc))]
        } else if (c == 10) {
            xac_warn_read_pipe_sym(s, al_wrap((i + 1)), n, al_wrap((ln + 1)), al_wrap((i + 1)), cons("\n", acc))
        } else {
            xac_warn_read_pipe_sym(s, al_wrap((i + 1)), n, ln, ls, cons(bytes_byte(c), acc))
        }
    }
}

/// Advance to the end of a bare symbol token starting at `i`.
// local
fn xac_warn_sym_end(s: String, i: i64, n: i64) -> i64 {
    if ((i < n) && al_truthy(&(xac_warn_sym_ch_p(al_at(s, i))))) {
        xac_warn_sym_end(s, al_wrap((i + 1)), n)
    } else {
        i
    }
}

/// Skip ASCII whitespace and `;` line comments from `i`, returning `(vec next-i next-ln next-ls)`.
// local
fn xac_warn_skip_ws(s: String, i: i64, n: i64, ln: i64, ls: i64) -> Vec<Val> {
    if (i >= n) {
        vec![i, ln, ls]
    } else {
        let c = al_at(s, i);
        if (c == 10) {
            xac_warn_skip_ws(s, al_wrap((i + 1)), n, al_wrap((ln + 1)), al_wrap((i + 1)))
        } else if (c <= 32) {
            xac_warn_skip_ws(s, al_wrap((i + 1)), n, ln, ls)
        } else if (c == 59) {
            let nl = string_find(s, "\n", i);
            if (nl < 0) {
                vec![n, ln, ls]
            } else {
                xac_warn_skip_ws(s, al_wrap((nl + 1)), n, al_wrap((ln + 1)), al_wrap((nl + 1)))
            }
        } else {
            vec![i, ln, ls]
        }
    }
}

/// Read one bare or `|...|` symbol at `i`, returning `(vec low start-i ln col end-i end-ln end-ls)` or nil.
// local
fn xac_warn_read_sym(s: String, i: i64, n: i64, ln: i64, ls: i64) -> Val {
    if (i >= n) {
        None
    } else {
        let c = al_at(s, i);
        if (c == 124) {
            let r = xac_warn_read_pipe_sym(s, al_wrap((i + 1)), n, ln, ls, None);
            vec![
                string_downcase(al_at(r, 3)),
                i,
                ln,
                al_wrap((al_wrap((i - ls)) + 1)),
                al_at(r, 0),
                al_at(r, 1),
                al_at(r, 2)
            ]
        } else if al_truthy(&(xac_warn_sym_ch_p(c))) {
            let e = xac_warn_sym_end(s, i, n);
            vec![
                string_downcase((&s[i..e] /* approximate: byte-string sub, panics off a UTF-8 boundary */)),
                i,
                ln,
                al_wrap((al_wrap((i - ls)) + 1)),
                e,
                ln,
                ls
            ]
        } else {
            None
        }
    }
}

/// Skip one balanced S-expression starting at `i` (call with `depth=0`), returning `(vec next-i next-ln next-ls)`.
// local
fn xac_warn_skip_sexp(s: String, i: i64, n: i64, ln: i64, ls: i64, depth: i64) -> Vec<Val> {
    if (i >= n) {
        vec![i, ln, ls]
    } else {
        let c = al_at(s, i);
        if (depth == 0) {
            if ((c == 40) || (c == 91)) {
                xac_warn_skip_sexp(s, al_wrap((i + 1)), n, ln, ls, 1)
            } else if (c == 34) {
                xac_warn_skip_str(s, al_wrap((i + 1)), n, ln, ls)
            } else if (c == 124) {
                let r = xac_warn_read_pipe_sym(s, al_wrap((i + 1)), n, ln, ls, None);
                vec![al_at(r, 0), al_at(r, 1), al_at(r, 2)]
            } else if al_truthy(&(xac_warn_sym_ch_p(c))) {
                vec![xac_warn_sym_end(s, i, n), ln, ls]
            } else {
                vec![al_wrap((i + 1)), ln, ls]
            }
        } else if (c == 10) {
            xac_warn_skip_sexp(s, al_wrap((i + 1)), n, al_wrap((ln + 1)), al_wrap((i + 1)), depth)
        } else if (c == 59) {
            let nl = string_find(s, "\n", i);
            if (nl < 0) {
                vec![n, ln, ls]
            } else {
                xac_warn_skip_sexp(s, al_wrap((nl + 1)), n, al_wrap((ln + 1)), al_wrap((nl + 1)), depth)
            }
        } else if (c == 34) {
            let r = xac_warn_skip_str(s, al_wrap((i + 1)), n, ln, ls);
            xac_warn_skip_sexp(s, al_at(r, 0), n, al_at(r, 1), al_at(r, 2), depth)
        } else if (c == 124) {
            let r = xac_warn_read_pipe_sym(s, al_wrap((i + 1)), n, ln, ls, None);
            xac_warn_skip_sexp(s, al_at(r, 0), n, al_at(r, 1), al_at(r, 2), depth)
        } else if ((c == 40) || (c == 91)) {
            xac_warn_skip_sexp(s, al_wrap((i + 1)), n, ln, ls, al_wrap((depth + 1)))
        } else if ((c == 41) || (c == 93)) {
            if (depth == 1) {
                vec![al_wrap((i + 1)), ln, ls]
            } else {
                xac_warn_skip_sexp(s, al_wrap((i + 1)), n, ln, ls, al_wrap((depth - 1)))
            }
        } else {
            xac_warn_skip_sexp(s, al_wrap((i + 1)), n, ln, ls, depth)
        }
    }
}

/// True when `kw` introduces a top-level or impl function/macro definition.
// local
fn xac_warn_def_kw_p(kw: String) -> bool {
    (
        (kw == "def") ||
        ((kw == "def-") || ((kw == "defun") || ((kw == "defun-local") || (kw == "defmacro"))))
    )
}

/// Match `(def <fn> ...)` or `(def (<fn> ...) ...)` at opening `(` offset `i`, returning header loc or body start `(vec i ln ls)`.
// local
fn xac_warn_match_def_at(s: String, fn_: String, want_hdr: bool, i: i64, n: i64, ln: i64, ls: i64) -> Val {
    let w1 = xac_warn_skip_ws(s, al_wrap((i + 1)), n, ln, ls);
    let kw = xac_warn_read_sym(s, al_at(w1, 0), n, al_at(w1, 1), al_at(w1, 2));
    if (kw.is_none() || (!(al_truthy(&(xac_warn_def_kw_p(al_at(kw, 0))))))) {
        None
    } else {
        let w2 = xac_warn_skip_ws(s, al_at(kw, 4), n, al_at(kw, 5), al_at(kw, 6));
        let j = al_at(w2, 0);
        let gen = ((j < n) && (al_at(s, j) == 40));
        let w3 = if al_truthy(&(gen)) {
            xac_warn_skip_ws(s, al_wrap((j + 1)), n, al_at(w2, 1), al_at(w2, 2))
        } else {
            w2
        };
        let nm = xac_warn_read_sym(s, al_at(w3, 0), n, al_at(w3, 1), al_at(w3, 2));
        if (nm.is_none() || (!(al_at(nm, 0) == fn_))) {
            None
        } else if al_truthy(&(want_hdr)) {
            vec![al_at(nm, 1), al_at(nm, 2), al_at(nm, 3)]
        } else {
            let after_hdr = if al_truthy(&(gen)) {
                xac_warn_skip_sexp(s, j, n, al_at(w2, 1), al_at(w2, 2), 0)
            } else {
                vec![al_at(nm, 4), al_at(nm, 5), al_at(nm, 6)]
            };
            let wp = xac_warn_skip_ws(s, al_at(after_hdr, 0), n, al_at(after_hdr, 1), al_at(after_hdr, 2));
            xac_warn_skip_sexp(s, al_at(wp, 0), n, al_at(wp, 1), al_at(wp, 2), 0)
        }
    }
}

/// Scan `s` for `(def* fn ...)` (respecting strings/comments/`|...|`), returning header loc or post-params body start.
// local
fn xac_warn_find_def(s: String, fn_: String, want_hdr: bool, i: i64, n: i64, ln: i64, ls: i64) -> Val {
    if (i >= n) {
        None
    } else {
        let c = al_at(s, i);
        if (c == 10) {
            xac_warn_find_def(s, fn_, want_hdr, al_wrap((i + 1)), n, al_wrap((ln + 1)), al_wrap((i + 1)))
        } else if (c == 59) {
            let nl = string_find(s, "\n", i);
            if (nl < 0) {
                None
            } else {
                xac_warn_find_def(s, fn_, want_hdr, al_wrap((nl + 1)), n, al_wrap((ln + 1)), al_wrap((nl + 1)))
            }
        } else if (c == 34) {
            let r = xac_warn_skip_str(s, al_wrap((i + 1)), n, ln, ls);
            xac_warn_find_def(s, fn_, want_hdr, al_at(r, 0), n, al_at(r, 1), al_at(r, 2))
        } else if (c == 124) {
            let r = xac_warn_read_pipe_sym(s, al_wrap((i + 1)), n, ln, ls, None);
            xac_warn_find_def(s, fn_, want_hdr, al_at(r, 0), n, al_at(r, 1), al_at(r, 2))
        } else if (c == 40) {
            let hit = xac_warn_match_def_at(s, fn_, want_hdr, i, n, ln, ls);
            if al_truthy(&(hit)) {
                hit
            } else {
                xac_warn_find_def(s, fn_, want_hdr, al_wrap((i + 1)), n, ln, ls)
            }
        } else {
            xac_warn_find_def(s, fn_, want_hdr, al_wrap((i + 1)), n, ln, ls)
        }
    }
}

/// Scan `s` for `(import mod-nm ...)`, returning `(vec start-i ln col)` of `mod-nm` or nil.
// local
fn xac_warn_find_import(s: String, mod_nm: String, i: i64, n: i64, ln: i64, ls: i64) -> Val {
    if (i >= n) {
        None
    } else {
        let c = al_at(s, i);
        if (c == 10) {
            xac_warn_find_import(s, mod_nm, al_wrap((i + 1)), n, al_wrap((ln + 1)), al_wrap((i + 1)))
        } else if (c == 59) {
            let nl = string_find(s, "\n", i);
            if (nl < 0) {
                None
            } else {
                xac_warn_find_import(s, mod_nm, al_wrap((nl + 1)), n, al_wrap((ln + 1)), al_wrap((nl + 1)))
            }
        } else if (c == 34) {
            let r = xac_warn_skip_str(s, al_wrap((i + 1)), n, ln, ls);
            xac_warn_find_import(s, mod_nm, al_at(r, 0), n, al_at(r, 1), al_at(r, 2))
        } else if (c == 124) {
            let r = xac_warn_read_pipe_sym(s, al_wrap((i + 1)), n, ln, ls, None);
            xac_warn_find_import(s, mod_nm, al_at(r, 0), n, al_at(r, 1), al_at(r, 2))
        } else if (c == 40) {
            let w1 = xac_warn_skip_ws(s, al_wrap((i + 1)), n, ln, ls);
            let kw = xac_warn_read_sym(s, al_at(w1, 0), n, al_at(w1, 1), al_at(w1, 2));
            if (al_truthy(&(kw)) && (al_at(kw, 0) == "import")) {
                let w2 = xac_warn_skip_ws(s, al_at(kw, 4), n, al_at(kw, 5), al_at(kw, 6));
                let nm = xac_warn_read_sym(s, al_at(w2, 0), n, al_at(w2, 1), al_at(w2, 2));
                if (al_truthy(&(nm)) && (al_at(nm, 0) == mod_nm)) {
                    vec![al_at(nm, 1), al_at(nm, 2), al_at(nm, 3)]
                } else {
                    xac_warn_find_import(s, mod_nm, al_wrap((i + 1)), n, ln, ls)
                }
            } else {
                xac_warn_find_import(s, mod_nm, al_wrap((i + 1)), n, ln, ls)
            }
        } else {
            xac_warn_find_import(s, mod_nm, al_wrap((i + 1)), n, ln, ls)
        }
    }
}

/// Find `(vec start-i line col end-i end-ln end-ls)` of standalone symbol `sym` (bare or `|...|`) starting at `i`.
// local
fn xac_warn_find_tok(s: String, sym_2: String, i: i64, n: i64, ln: i64, ls: i64, need_lp: bool) -> Val {
    if (i >= n) {
        None
    } else {
        let c = al_at(s, i);
        if (c == 10) {
            xac_warn_find_tok(s, sym_2, al_wrap((i + 1)), n, al_wrap((ln + 1)), al_wrap((i + 1)), need_lp)
        } else if (c == 59) {
            let nl = string_find(s, "\n", i);
            if (nl < 0) {
                None
            } else {
                xac_warn_find_tok(s, sym_2, al_wrap((nl + 1)), n, al_wrap((ln + 1)), al_wrap((nl + 1)), need_lp)
            }
        } else if (c == 34) {
            let r = xac_warn_skip_str(s, al_wrap((i + 1)), n, ln, ls);
            xac_warn_find_tok(s, sym_2, al_at(r, 0), n, al_at(r, 1), al_at(r, 2), need_lp)
        } else if (c == 124) {
            let r = xac_warn_read_pipe_sym(s, al_wrap((i + 1)), n, ln, ls, None);
            let tok = string_downcase(al_at(r, 3));
            if ((tok == sym_2) &&
                ((!al_truthy(&(need_lp))) || ((i > 0) && (al_at(s, al_wrap((i - 1))) == 40)))) {
                vec![i, ln, al_wrap((al_wrap((i - ls)) + 1)), al_at(r, 0), al_at(r, 1), al_at(r, 2)]
            } else {
                xac_warn_find_tok(s, sym_2, al_at(r, 0), n, al_at(r, 1), al_at(r, 2), need_lp)
            }
        } else if al_truthy(&(xac_warn_sym_ch_p(c))) {
            let e = xac_warn_sym_end(s, i, n);
            let tok = string_downcase((&s[i..e] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
            if ((tok == sym_2) &&
                ((!al_truthy(&(need_lp))) || ((i > 0) && (al_at(s, al_wrap((i - 1))) == 40)))) {
                vec![i, ln, al_wrap((al_wrap((i - ls)) + 1)), e, ln, ls]
            } else {
                xac_warn_find_tok(s, sym_2, e, n, ln, ls, need_lp)
            }
        } else {
            xac_warn_find_tok(s, sym_2, al_wrap((i + 1)), n, ln, ls, need_lp)
        }
    }
}

/// Locate `(vec line col)` for a warning `(vec kind sym msg fn tag)` in source text `src`.
// local
fn xac_warn_locate(src: String, w: Vec<Val>) -> Vec<Val> {
    let n = src.len();
    let sym_2 = al_at(w, 1);
    let fn_ = al_at(w, 3);
    let tag = al_at(w, 4);
    if al_eq(tag, sym("import")) {
        let hit = al_or(
            xac_warn_find_import(src, sym_2, 0, n, 1, 0),
            || xac_warn_find_tok(src, sym_2, 0, n, 1, 0, None)
        );
        if al_truthy(&(hit)) {
            vec![al_at(hit, 1), al_at(hit, 2)]
        } else {
            vec![1, 1]
        }
    } else if al_eq(tag, sym("def")) {
        let hit = al_or(
            xac_warn_find_def(src, sym_2, true, 0, n, 1, 0),
            || xac_warn_find_tok(src, sym_2, 0, n, 1, 0, None)
        );
        if al_truthy(&(hit)) {
            vec![al_at(hit, 1), al_at(hit, 2)]
        } else {
            vec![1, 1]
        }
    } else {
        let bpos = (if (fn_.len() > 0) { xac_warn_find_def(src, fn_, None, 0, n, 1, 0) } else { None });
        let i0 = (if al_truthy(&(bpos)) { al_at(bpos, 0) } else { 0 });
        let ln0 = (if al_truthy(&(bpos)) { al_at(bpos, 1) } else { 1 });
        let ls0 = (if al_truthy(&(bpos)) { al_at(bpos, 2) } else { 0 });
        let h1 = xac_warn_find_tok(src, sym_2, i0, n, ln0, ls0, (fn_.len() > 0));
        let hit = if (al_eq(tag, sym("shadow-local")) && al_truthy(&(h1))) {
            al_or(xac_warn_find_tok(src, sym_2, al_at(h1, 3), n, al_at(h1, 4), al_at(h1, 5), true), || h1)
        } else {
            if al_truthy(&(h1)) {
                h1
            } else {
                al_or(
                    xac_warn_find_tok(src, sym_2, i0, n, ln0, ls0, None),
                    || xac_warn_find_tok(src, sym_2, 0, n, 1, 0, None)
                )
            }
        };
        if al_truthy(&(hit)) {
            vec![al_at(hit, 1), al_at(hit, 2)]
        } else {
            vec![1, 1]
        }
    }
}

/// Attach `(line, col)` spans to raw warnings, returning `(vec kind sym msg line col)` entries.
// local
fn xac_warn_attach_locs(src: String, ws: Vec<Vec<Val>>, acc: Vec<Vec<Val>>) -> Vec<Vec<Val>> {
    if ws.is_none() {
        reverse(acc)
    } else {
        let w = head(ws);
        let loc = xac_warn_locate(src, w);
        xac_warn_attach_locs(src, tail(ws), cons(vec![al_at(w, 0), al_at(w, 1), al_at(w, 2), al_at(loc, 0), al_at(loc, 1)], acc))
    }
}

/// Analyze entry source `src` under `warn-mask` (bit 0 = unused, bit 1 = shadow, bit 2 = unreachable) and return located warning vectors.
// !caps: !try
pub fn xac_warn_analyze_src(src: String, mask: i64) -> Vec<Vec<Val>> {
    if (mask == 0) {
        None
    } else {
        let base_ws = if ((mask & 3) == 0) {
            None
        } else {
            {
                let pr = xa_try(
                    (|| {
                        xa_std_parse_lisp(src)
                    })
                );
                if (!(al_eq(al_at(pr, 0), sym("ok")))) {
                    None
                } else {
                    let fl = xac_warn_flatten_top(al_at(pr, 1), None, HashMap::new());
                    let forms = head(fl);
                    let exps = tail(fl);
                    let macs = xac_warn_collect_local_macros(forms, HashMap::new());
                    let ctors = xac_warn_collect_ctors(forms, HashMap::new());
                    let top_ws = if (!((mask & 1) == 0)) {
                        xac_warn_top_unused(forms, xac_warn_count_forms(forms, HashMap::new()), exps, None)
                    } else {
                        None
                    };
                    let fn_ws = xac_warn_walk_defs(forms, mask, cons(macs, ctors), None);
                    xac_warn_attach_locs(src, append(top_ws, fn_ws), None)
                }
            }
        };
        let unreach_ws = (if (!((mask & 4) == 0)) { xac_warn_analyze_unreachable(src) } else { None });
        let nonex_ws = (if (!((mask & 8) == 0)) { xac_warn_analyze_non_exhaustive(src) } else { None });
        let impany_ws = (if (!((mask & 16) == 0)) { xac_warn_analyze_implicit_any(src) } else { None });
        append(base_ws, append(unreach_ws, append(nonex_ws, impany_ws)))
    }
}

/// Extract 1-based line `target` from `text` for warning caret rendering.
// local
fn xac_warn_line_at(text: String, i: i64, n: i64, cur: i64, target: i64) -> String {
    if (i > n) {
        ""
    } else {
        let nl = string_find(text, "\n", i);
        let end = (if (nl < 0) { n } else { nl });
        if (cur == target) {
            let e2 = (if ((end > i) && (al_at(text, al_wrap((end - 1))) == 13)) { al_wrap((end - 1)) } else { end });
            (&text[i..e2] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else if (nl < 0) {
            ""
        } else {
            xac_warn_line_at(text, al_wrap((nl + 1)), n, al_wrap((cur + 1)), target)
        }
    }
}

/// Repeat single-character string `ch` `n` times (clamped to 0..256).
// local
fn xac_warn_rep(ch: String, n: i64, acc: XacStrList) -> String {
    if (n <= 0) {
        bytes_concat(acc)
    } else {
        xac_warn_rep(ch, al_wrap(((if (n > 256) { 256 } else { n }) - 1)), cons(ch, acc))
    }
}

/// Format located warnings for stderr in rich caret format or plain single-line format.
pub fn xac_warn_format_text(file: String, src: String, ws: Vec<Vec<Val>>, plain: bool, acc: XacStrList) -> String {
    if ws.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let w = head(ws);
        let kind = al_at(w, 0);
        let sym_2 = al_at(w, 1);
        let msg = al_at(w, 2);
        let ln = al_at(w, 3);
        let col = al_at(w, 4);
        let lstr = ln.to_string();
        let cstr = col.to_string();
        let txt = if al_truthy(&(plain)) {
            concat(file, ":", lstr, ":", cstr, ": warning[", kind, "]: ", msg, "\n")
        } else {
            {
                let lt = xac_warn_line_at(src, 0, src.len(), 1, ln);
                let c0 = (if (col > 0) { al_wrap((col - 1)) } else { 0 });
                let c1 = (if (c0 > lt.len()) { lt.len() } else { c0 });
                let nl_in_sym = string_find(sym_2, "\n", 0);
                let w0 = (if (nl_in_sym >= 0) { al_wrap((nl_in_sym + 1)) } else { sym_2.len() });
                let wlen = (if (w0 > 0) { w0 } else { 1 });
                let avail = (if (lt.len() > c1) { al_wrap((lt.len() - c1)) } else { 1 });
                let w1 = (if (wlen > avail) { avail } else { wlen });
                let w2 = (if (w1 > 64) { 64 } else { w1 });
                concat("warning[", kind, "]: ", msg, "\n", "  --> ", file, ":", lstr, ":", cstr, "\n", "  ", lstr, " | ", lt, "\n", "  ", xac_warn_rep(" ", lstr.len(), None), " | ", xac_warn_rep(" ", c1, None), xac_warn_rep("^", w2, None), "\n")
            }
        };
        xac_warn_format_text(file, src, tail(ws), plain, cons(txt, acc))
    }
}

/// Serialize located warnings as a JSON array string `[{...},...]`.
pub fn xac_warn_json_array(file: String, ws: Vec<Vec<Val>>, acc: XacStrList) -> String {
    if ws.is_none() {
        concat("[", bytes_concat(reverse(acc)), "]")
    } else {
        let w = head(ws);
        let item = bytes_concat(
            vec![
                (if acc.is_none() { "" } else { "," }),
                "{\"kind\":",
                xac_json_str(al_at(w, 0)),
                ",\"message\":",
                xac_json_str(al_at(w, 2)),
                ",\"file\":",
                xac_json_str(file),
                ",\"line\":",
                (al_at(w, 3)).to_string(),
                ",\"col\":",
                (al_at(w, 4)).to_string(),
                ",\"symbol\":",
                xac_json_str(al_at(w, 1)),
                "}"
            ]
        );
        xac_warn_json_array(file, tail(ws), cons(item, acc))
    }
}

