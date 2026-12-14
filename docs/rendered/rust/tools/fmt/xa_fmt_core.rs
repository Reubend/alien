// [Alien pure view (rust) | 146 fns, 0 structs | 0 effectful]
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

/// Rebuild CST item replacing its node while preserving lead-triv & eol-cmt (single-eval).
// macro
pub fn xaf_item_with_node(it: Val, nd: Val) -> Val {
    vec![sym("let"), vec![vec![sym("it#"), it]], vec![sym("xaf-mk-item"), vec![sym("xaf-item-triv"), sym("it#")], nd, vec![sym("xaf-item-eol"), sym("it#")]]]
}

/// Return (values t (xaf-mk-list-node items trail)) if chg, else (values nil orig).
// macro
pub fn xaf_ret_list_if(chg: Val, items: Val, trail: Val, orig: Val) -> Val {
    vec![sym("if"), chg, vec![sym("values"), vec![sym("not"), None], vec![sym("xaf-mk-list-node"), items, trail]], vec![sym("values"), None, orig]]
}

/// Eager self-test runner (runs every form without short-circuiting) + unchanged helper.
// macro
pub fn xaf_all_pass(forms: Val) -> Val {
    if forms.is_none() {
        vec![sym("not"), None]
    } else if tail(forms).is_none() {
        head(forms)
    } else {
        vec![sym("let"), vec![vec![sym("ok#"), head(forms)], vec![sym("rest#"), vec![sym("xaf-all-pass"), unquote_splicing(tail(forms))]]], vec![sym("and"), sym("ok#"), sym("rest#")]]
    }
}

/// Self-test helper asserting that formatting leaves a source snippet byte-identical.
// macro
pub fn xaf_st_unchanged(name: Val, src: Val, flags: Val) -> Val {
    vec![sym("let"), vec![vec![sym("s#"), src]], vec![sym("xaf-st-case"), name, sym("s#"), sym("s#"), flags]]
}

/// Shared type aliases for common formatter containers and pure higher-order callbacks.
pub type XafStrList = Vec<String>;

pub type XafStrSet = HashMap<String, bool>;

pub type XafStrMap = HashMap<String, String>;

pub type XafParseRes = (bool, Val);

pub type XafPred<A> = Box<dyn Fn(A) -> bool>;

pub type XafCmp<A> = Box<dyn Fn(A, A) -> bool>;

/// Classify ASCII whitespace bytes (space, tab, LF, CR) for tokenization.
pub fn xaf_ws_p(cc: i64) -> bool {
    ((cc == 32) || ((cc == 9) || ((cc == 10) || (cc == 13))))
}

/// Identify delimiter bytes that terminate plain atoms in the Alien reader grammar.
pub fn xaf_delim_p(cc: i64) -> bool {
    al_or(
        xaf_ws_p(cc),
        || (
            (cc == 40) ||
            ((cc == 41) || ((cc == 59) || ((cc == 34) || ((cc == 39) || ((cc == 44) || (cc == 96))))))
        )
    )
}

/// Tail-recursive accumulator measuring list length without stack growth.
pub fn xaf_list_len_loop<A>(xs: Vec<A>, n: i64) -> i64 {
    if xs.is_none() {
        n
    } else {
        xaf_list_len_loop(tail(xs), al_wrap((n + 1)))
    }
}

/// Compute proper list length for AST/CST arity and bounds checks.
pub fn xaf_list_len<A>(xs: Vec<A>) -> i64 {
    xaf_list_len_loop(xs, 0)
}

/// Prepend reversed elements onto a tail list in linear time.
pub fn xaf_rev_append<A>(rxs: Vec<A>, tail_2: Vec<A>) -> Vec<A> {
    if rxs.is_none() {
        tail_2
    } else {
        xaf_rev_append(tail(rxs), cons(head(rxs), tail_2))
    }
}

/// Non-destructively concatenate two lists for trivia and AST item splicing.
pub fn xaf_append<A>(xs: Vec<A>, ys: Vec<A>) -> Vec<A> {
    xaf_rev_append(reverse(xs), ys)
}

/// Check whether a pure predicate holds for at least one element of a list.
pub fn xaf_any_p<A>(xs: Vec<A>, pred: XafPred<A>) -> bool {
    if xs.is_none() {
        None
    } else if al_truthy(&(pred(head(xs)))) {
        true
    } else {
        xaf_any_p(tail(xs), pred)
    }
}

/// Check whether a pure predicate holds for every element of a list.
pub fn xaf_all_p<A>(xs: Vec<A>, pred: XafPred<A>) -> bool {
    if xs.is_none() {
        true
    } else if al_truthy(&(pred(head(xs)))) {
        xaf_all_p(tail(xs), pred)
    } else {
        None
    }
}

/// Build an indentation string using 16-, 4-, and 1-space chunks to cut allocations.
pub fn xaf_spaces_loop(n: i64, acc: XafStrList) -> String {
    if (n <= 0) {
        bytes_concat(acc)
    } else if (n >= 16) {
        xaf_spaces_loop(al_wrap((n - 16)), cons("                ", acc))
    } else if (n >= 4) {
        xaf_spaces_loop(al_wrap((n - 4)), cons("    ", acc))
    } else {
        xaf_spaces_loop(al_wrap((n - 1)), cons(" ", acc))
    }
}

/// Produce an indentation prefix of ASCII spaces for emitted lines.
pub fn xaf_spaces(n: i64) -> String {
    if (n <= 0) {
        ""
    } else {
        xaf_spaces_loop(n, None)
    }
}

/// Scan backward from a byte offset to the preceding newline to find its column.
pub fn xaf_line_col_loop(src: String, pos: i64, i: i64) -> i64 {
    if (i < 0) {
        pos
    } else if (al_at(src, i) == 10) {
        al_wrap((pos - al_wrap((i + 1))))
    } else {
        xaf_line_col_loop(src, pos, al_wrap((i - 1)))
    }
}

/// Compute the 0-based source column of a token for span-preserving reindentation.
pub fn xaf_line_col(src: String, pos: i64) -> i64 {
    xaf_line_col_loop(src, pos, al_wrap((pos - 1)))
}

/// Check whether a rendered fragment spans multiple lines to decide inline vs. block layout.
pub fn xaf_has_nl(s: String) -> bool {
    (bytes_find_byte(s, 0, 10) >= 0)
}

/// Strip trailing horizontal whitespace and CR bytes from the end of a comment slice.
pub fn xaf_trim_right_loop(s: String, i: i64) -> String {
    if (i <= 0) {
        ""
    } else {
        let c = al_at(s, al_wrap((i - 1)));
        if ((c == 32) || (c == 9) || (c == 13)) {
            xaf_trim_right_loop(s, al_wrap((i - 1)))
        } else {
            (&s[0..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        }
    }
}

/// Normalize captured comment text by removing trailing spaces, tabs, and CR.
pub fn xaf_trim_right(s: String) -> String {
    xaf_trim_right_loop(s, s.len())
}

/// Locate the first newline byte in a string, or -1 if single-line.
pub fn xaf_first_nl_pos(s: String) -> i64 {
    bytes_find_byte(s, 0, 10)
}

/// Scanner state shared by every raw-text scanner below; it mirrors the builtin reader's tokenizer (parse-lisp) exactly.
/// Mode: nil = at a token start (after whitespace, a delimiter or a closed literal), 1 = inside a plain atom (a `|` there is an
/// ordinary byte), 34 = inside "string", 124 = inside |symbol|. Inside a literal a backslash escapes the next byte and only the
/// matching unescaped terminator closes it (`;` `(` `"` ... are ordinary bytes there). `esc` = previous byte was an escaping
/// backslash.
/// Check whether the raw-text scanner is currently inside a string or |symbol| literal.
pub fn xaf_lit_p(m: Val) -> Val {
    (if al_truthy(&(m)) { ((m == 34) || (m == 124)) } else { None })
}

/// Advance the raw-text scanner mode on one non-literal, non-comment byte.
pub fn xaf_step_mode(c: Val) -> Val {
    if (c == 34) {
        34
    } else if (c == 124) {
        124
    } else if al_truthy(&(xaf_delim_p(c))) {
        None
    } else {
        1
    }
}

/// True when s[i] starts the two-byte `,@` reader token before `end`. Like parse-lisp, the scanners consume it whole and
/// stay at a token start, so `,@|a b|` opens a |symbol| literal (a lone `@` would instead begin a plain atom).
pub fn xaf_splice_at_p(s: String, i: i64, end: i64) -> bool {
    ((al_at(s, i) == 44) && ((al_wrap((i + 1)) < end) && (al_at(s, al_wrap((i + 1))) == 64)))
}

/// True when a `|` at offset `lit` in `s[i..end)` starts a `|symbol|` literal rather than sitting mid-atom.
// local
fn xaf_bar_opens_lit_p(s: String, i: i64, lit: i64, m: Val) -> bool {
    if (lit == i) {
        (!(al_eq(m, 1)))
    } else {
        al_or(
            xaf_delim_p(al_at(s, al_wrap((lit - 1)))),
            || (
                (al_wrap((lit - 2)) >= i) &&
                ((al_at(s, al_wrap((lit - 2))) == 44) && (al_at(s, al_wrap((lit - 1))) == 64))
            )
        )
    }
}

/// SIMD-accelerated mode after consuming s[i,end). A `;` outside a literal skips to `\n`; mode 1 never survives `end`.
pub fn xaf_scan_mode(s: Val, i: Val, end: Val, m: Val, esc: Val) -> Val {
    if (i >= end) {
        if al_eq(m, 1) {
            None
        } else {
            m
        }
    } else if al_truthy(&(xaf_lit_p(m))) {
        let start = (if al_truthy(&(esc)) { al_wrap((i + 1)) } else { i });
        if (start >= end) {
            m
        } else {
            let (ok, nxt, _ls) = xaf_skip_lit_loop_q(s, start, end, m, -1, -1);
            if al_truthy(&(ok)) {
                xaf_scan_mode(s, nxt, end, None, None)
            } else {
                m
            }
        }
    } else {
        let q = bytes_find_byte_in(s, i, end, 34);
        let b = bytes_find_byte_in(s, i, end, 124);
        if ((q < 0) && (b < 0)) {
            None
        } else {
            let lit = (if (q < 0) { b } else { (if (b < 0) { q } else { (if (q < b) { q } else { b }) }) });
            let sc = bytes_find_byte_in(s, i, lit, 59);
            if (sc >= 0) {
                let nl = bytes_find_byte_in(s, sc, end, 10);
                if (nl < 0) {
                    None
                } else {
                    xaf_scan_mode(s, al_wrap((nl + 1)), end, None, None)
                }
            } else if (lit == q) {
                let (ok, nxt, _ls) = xaf_skip_lit_loop_q(s, al_wrap((lit + 1)), end, 34, -1, -1);
                if al_truthy(&(ok)) {
                    xaf_scan_mode(s, nxt, end, None, None)
                } else {
                    34
                }
            } else if al_truthy(&(xaf_bar_opens_lit_p(s, i, lit, m))) {
                let (ok, nxt, _ls) = xaf_skip_lit_loop_q(s, al_wrap((lit + 1)), end, 124, -1, -1);
                if al_truthy(&(ok)) {
                    xaf_scan_mode(s, nxt, end, None, None)
                } else {
                    124
                }
            } else {
                xaf_scan_mode(s, al_wrap((lit + 1)), end, 1, None)
            }
        }
    }
}

/// Does s[i,n) (one line, starting in mode m) contain a `;` comment outside any literal?
pub fn xaf_line_has_cmt_loop(s: Val, i: Val, n: Val, m: Val, esc: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let c = al_at(s, i);
        if al_truthy(&(xaf_lit_p(m))) {
            if al_truthy(&(esc)) {
                xaf_line_has_cmt_loop(s, al_wrap((i + 1)), n, m, None)
            } else if (c == 92) {
                xaf_line_has_cmt_loop(s, al_wrap((i + 1)), n, m, true)
            } else if (c == m) {
                xaf_line_has_cmt_loop(s, al_wrap((i + 1)), n, None, None)
            } else {
                xaf_line_has_cmt_loop(s, al_wrap((i + 1)), n, m, None)
            }
        } else if (c == 59) {
            true
        } else if al_truthy(&(xaf_splice_at_p(s, i, n))) {
            xaf_line_has_cmt_loop(s, al_wrap((i + 2)), n, None, None)
        } else if (al_eq(m, 1) && (c == 124)) {
            xaf_line_has_cmt_loop(s, al_wrap((i + 1)), n, 1, None)
        } else {
            xaf_line_has_cmt_loop(s, al_wrap((i + 1)), n, xaf_step_mode(c), None)
        }
    }
}

/// Detect a live `;` comment on a rendered block's final line so closing parens break safely.
/// Checks the final line for `;` first so deeply nested forms with earlier `;` bytes stay O(1).
pub fn xaf_has_trailing_line_cmt(s: Val) -> Val {
    let n = s.len();
    if (n == 0) {
        None
    } else {
        let ls = xaf_find_last_nl(s, al_wrap((n - 1)));
        let st = al_wrap((ls + 1));
        if ((st >= n) || (bytes_find_byte(s, st, 59) < 0)) {
            None
        } else {
            let m0 = xaf_scan_mode(s, 0, st, None, None);
            xaf_line_has_cmt_loop(s, st, n, m0, None)
        }
    }
}

/// Scan backward for the final newline byte to isolate a string's last line.
pub fn xaf_find_last_nl(s: String, i: i64) -> i64 {
    if (i < 0) {
        -1
    } else if (al_at(s, i) == 10) {
        i
    } else {
        xaf_find_last_nl(s, al_wrap((i - 1)))
    }
}

/// Construct a CST item pairing a node with its leading trivia and end-of-line comment.
// macro
pub fn xaf_mk_item(triv: Val, node: Val, eol: Val) -> Val {
    vec![sym("vec"), vec![sym("quote"), sym("item")], triv, node, eol]
}

/// Access the leading comments and blank-line markers attached to a CST item.
// macro
pub fn xaf_item_triv(it: Val) -> Val {
    vec![sym("at"), it, 1]
}

/// Access the underlying CST node wrapped by an item.
// macro
pub fn xaf_item_node(it: Val) -> Val {
    vec![sym("at"), it, 2]
}

/// Access the trailing same-line comment string attached to a CST item.
// macro
pub fn xaf_item_eol(it: Val) -> Val {
    vec![sym("at"), it, 3]
}

/// Read the structural tag ('atom, 'quote, 'list, 'vec, or 'dot) of a CST node.
// macro
pub fn xaf_node_kind(nd: Val) -> Val {
    vec![sym("at"), nd, 0]
}

/// Read a CST node's original source start offset (-1 for rewritten synthetic nodes).
pub fn xaf_node_start(nd: Vec<Val>) -> i64 {
    if al_eq(al_at(nd, 0), sym("dot")) {
        al_at(nd, 4)
    } else {
        al_at(nd, 3)
    }
}

/// Read a CST node's original source end offset for verbatim span emission.
pub fn xaf_node_end(nd: Vec<Val>) -> i64 {
    if al_eq(al_at(nd, 0), sym("dot")) {
        al_at(nd, 5)
    } else {
        al_at(nd, 4)
    }
}

/// Read a CST node's original starting column to compute reindentation deltas.
pub fn xaf_node_col(nd: Vec<Val>) -> i64 {
    if al_eq(al_at(nd, 0), sym("dot")) {
        al_at(nd, 6)
    } else {
        al_at(nd, 5)
    }
}

/// Distinguish symbol atoms (including |...| escapes) from strings and numeric literals.
// macro
pub fn xaf_is_sym_node(nd: Val) -> Val {
    vec![sym("let"), vec![vec![sym("nd#"), nd]], vec![sym("and"), vec![sym("eq"), vec![sym("at"), sym("nd#"), 0], vec![sym("quote"), sym("atom")]], vec![sym("at"), sym("nd#"), 6]]]
}

/// Exactly parse-lisp's number grammar (xa-std-is-int-str / xa-std-fl-lit-p): an integer is -?DIGITS; an f64 literal is
/// [+-]?DIGITS(.DIGITS)?([eE][+-]?DIGITS)? with a fraction or an exponent and nothing left over. Everything else (`+5`, `1.`,
/// `.5`, `1e`, `1abc`, `0x1f`, `-`) is a symbol.
/// Scan past a contiguous ASCII digit run for reader-exact number classification.
pub fn xaf_digits_end(s: String, i: i64, n: i64) -> i64 {
    if (i >= n) {
        i
    } else {
        let c = al_at(s, i);
        if ((c >= 48) && (c <= 57)) {
            xaf_digits_end(s, al_wrap((i + 1)), n)
        } else {
            i
        }
    }
}

/// Validate and advance past an optional float exponent (`e`/`E` with sign and digits).
pub fn xaf_exp_end(s: String, i: i64, n: i64) -> i64 {
    if ((i < n) &&
        al_truthy(&({
            let c = al_at(s, i);
            ((c == 101) || (c == 69))
        }))) {
        let j = if ((al_wrap((i + 1)) < n) &&
                al_truthy(&({
                    let c1 = al_at(s, al_wrap((i + 1)));
                    ((c1 == 45) || (c1 == 43))
                }))) {
            al_wrap((i + 2))
        } else {
            al_wrap((i + 1))
        };
        let k = xaf_digits_end(s, j, n);
        if (k == j) {
            -1
        } else {
            k
        }
    } else {
        i
    }
}

/// Classify whether an unquoted atom token parses as an integer or f64 literal in parse-lisp.
pub fn xaf_atom_is_num_p(raw: String) -> bool {
    let n = raw.len();
    if (n == 0) {
        None
    } else {
        let c0 = al_at(raw, 0);
        if ((c0 > 57) || (!((c0 >= 48) || (c0 == 45) || (c0 == 43)))) {
            None
        } else {
            let i1 = (if ((c0 == 45) || (c0 == 43)) { 1 } else { 0 });
            let e1 = xaf_digits_end(raw, i1, n);
            if (e1 == i1) {
                None
            } else {
                let dot = ((e1 < n) && (al_at(raw, e1) == 46));
                let e2 = (if al_truthy(&(dot)) { xaf_digits_end(raw, al_wrap((e1 + 1)), n) } else { e1 });
                if (al_truthy(&(dot)) && (e2 == al_wrap((e1 + 1)))) {
                    None
                } else if ((!al_truthy(&(dot))) && (e1 == n)) {
                    (!(c0 == 43))
                } else {
                    let e3 = xaf_exp_end(raw, e2, n);
                    (if (e3 == n) { (if al_truthy(&(dot)) { dot } else { (e3 > e2) }) } else { None })
                }
            }
        }
    }
}

/// Name of a |...| symbol token: the bytes between the bars with `\n` `\t` `\r` unescaped and any other `\x` read as x.
pub fn xaf_bar_name_loop(raw: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= al_wrap((n - 1))) {
        bytes_concat(reverse(acc))
    } else if (al_at(raw, i) == 92) {
        let e = al_at(raw, al_wrap((i + 1)));
        xaf_bar_name_loop(raw, al_wrap((i + 2)), n, cons(
            (if (e == 110) { "\n" } else { (if (e == 116) { "\t" } else { (if (e == 114) { "\r" } else { (&raw[al_wrap((i + 1))..al_wrap((i + 2))] /* approximate: byte-string sub, panics off a UTF-8 boundary */) }) }) }),
            acc
        ))
    } else {
        xaf_bar_name_loop(raw, al_wrap((i + 1)), n, cons(
            (&raw[i..al_wrap((i + 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
            acc
        ))
    }
}

/// Matching key of a symbol token. A plain atom is its lower-cased text; |name| is the SAME symbol as the plain atom `name`
/// (so it keys like it, including |t| / |T| -> "t"), except that names the reader would not read back as a symbol (nil,
/// numbers, `.`, `"`-leading names, the empty name) or names already starting with "|" get a "|" prefix so the map is
/// bijective and no plain atom, string literal, or distinct bar symbol can ever alias another.
pub fn xaf_bar_low(raw: Val) -> Val {
    let name = xaf_bar_name_loop(raw, 1, raw.len(), None);
    let low = string_downcase(name);
    if ((low == "nil") ||
        (name == ".") ||
        (name.len() == 0) ||
        (al_at(low, 0) == 124) ||
        (al_at(low, 0) == 34) ||
        al_truthy(&(xaf_atom_is_num_p(name)))) {
        concat("|", low)
    } else {
        low
    }
}

/// Return the canonical lowercased matching key of a symbol node, or nil for non-symbols.
// macro
pub fn xaf_sym_low(nd: Val) -> Val {
    vec![sym("let"), vec![vec![sym("nd#"), nd]], vec![sym("if"), vec![sym("and"), vec![sym("eq"), vec![sym("at"), sym("nd#"), 0], vec![sym("quote"), sym("atom")]], vec![sym("at"), sym("nd#"), 6]], vec![sym("at"), sym("nd#"), 2], None]]
}

/// Extract the lowercased head symbol name of a non-empty list node for form dispatch.
pub fn xaf_list_head_low(nd: Vec<Val>) -> Val {
    if al_eq(al_at(nd, 0), sym("list")) {
        let hd = al_list_head_or(al_at(nd, 1), None);
        if hd.is_none() {
            None
        } else {
            xaf_sym_low(xaf_item_node(hd))
        }
    } else {
        None
    }
}

/// Advance line-start offset `ls` to the byte immediately after the last `\n` in `[i, end)` using SIMD byte search.
// local
fn xaf_last_nl_in(src: String, i: i64, end: i64, ls: i64) -> i64 {
    let nl = bytes_find_byte_in(src, i, end, 10);
    if (nl < 0) {
        ls
    } else {
        xaf_last_nl_in(src, al_wrap((nl + 1)), end, al_wrap((nl + 1)))
    }
}

/// Scan an escaped string or |symbol| using SIMD delimiter/escape search, caching the closing delimiter `q0` across
/// non-delimiter escapes so escape-heavy literals stay O(n) instead of O(n^2).
// local
fn xaf_skip_lit_loop_q(src: String, i: i64, n: i64, term: i64, ls: i64, q0: i64) -> Val {
    if (i >= n) {
        (None, (if (term == 34) { "Unterminated string literal" } else { "Unterminated |symbol|" }), ls)
    } else {
        let q = (if (q0 < i) { bytes_find_byte_in(src, i, n, term) } else { q0 });
        if (q < 0) {
            (None, (if (term == 34) { "Unterminated string literal" } else { "Unterminated |symbol|" }), ls)
        } else {
            let bs = bytes_find_byte_in(src, i, q, 92);
            if (bs < 0) {
                (true, al_wrap((q + 1)), (if (ls < 0) { ls } else { xaf_last_nl_in(src, i, q, ls) }))
            } else {
                let after = al_wrap((bs + 2));
                if (after >= n) {
                    (None, (if (term == 34) { "Unterminated string literal" } else { "Unterminated |symbol|" }), ls)
                } else {
                    xaf_skip_lit_loop_q(src, after, n, term, (if (ls < 0) { ls } else { xaf_last_nl_in(src, i, after, ls) }), q)
                }
            }
        }
    }
}

/// Scan an escaped string or |symbol| using SIMD delimiter/escape search, carrying the last line start (skip when `ls < 0`).
pub fn xaf_skip_lit_loop(src: String, i: i64, n: i64, term: i64, ls: i64) -> Val {
    xaf_skip_lit_loop_q(src, i, n, term, ls, -1)
}

/// Return `s` lowercased via the runtime SWAR zero-alloc fast path (returns `s` directly when already lowercase).
// macro
pub fn xaf_fast_downcase(s: Val) -> Val {
    vec![sym("string-downcase"), s]
}

/// Advance past contiguous horizontal ASCII whitespace (` `, `\t`, `\r`) in a tight loop.
// local
fn xaf_skip_horiz_ws(src: String, i: i64, n: i64) -> i64 {
    if (i >= n) {
        n
    } else {
        let c = al_at(src, i);
        if ((c == 32) || (c == 9) || (c == 13)) {
            xaf_skip_horiz_ws(src, al_wrap((i + 1)), n)
        } else {
            i
        }
    }
}

/// Consume horizontal whitespace and an optional trailing `;` comment on the same line.
pub fn xaf_scan_eol_cmt(src: String, i: i64, n: i64) -> Val {
    let p = xaf_skip_horiz_ws(src, i, n);
    if ((p < n) && (al_at(src, p) == 59)) {
        let nl = bytes_find_byte(src, p, 10);
        let end = (if (nl < 0) { n } else { nl });
        let txt = xaf_trim_right((&src[p..end] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
        (txt, end)
    } else {
        ("", p)
    }
}

/// Advance past leading trivia, also tracking current line-start offset ls in O(1) via SIMD newline checks.
/// Collect leading comments and blank-line separators preceding the next token.
pub fn xaf_scan_trivia_loop(src: String, i: i64, n: i64, nls: i64, ls: i64, acc: Val) -> Val {
    if (i >= n) {
        ((if acc.is_none() { None } else { reverse(acc) }), i, ls)
    } else {
        let c = al_at(src, i);
        if ((c == 32) || (c == 9) || (c == 13)) {
            xaf_scan_trivia_loop(src, xaf_skip_horiz_ws(src, al_wrap((i + 1)), n), n, nls, ls, acc)
        } else if (c == 10) {
            let i1 = al_wrap((i + 1));
            let next = bytes_skip_ws(src, i1);
            let nl2 = bytes_find_byte_in(src, i1, next, 10);
            if (nl2 < 0) {
                if ((nls == 0) && acc.is_none() && (next < n) && (!(al_at(src, next) == 59))) {
                    (None, next, i1)
                } else {
                    let blank = (nls > 0);
                    xaf_scan_trivia_loop(src, next, n, (if al_truthy(&(blank)) { 2 } else { 1 }), i1, (if (al_truthy(&(blank)) && (nls < 2)) { cons(cons(sym("blank"), 1), acc) } else { acc }))
                }
            } else {
                let ls2 = xaf_last_nl_in(src, al_wrap((nl2 + 1)), next, al_wrap((nl2 + 1)));
                xaf_scan_trivia_loop(src, next, n, 2, ls2, (if (nls < 2) { cons(cons(sym("blank"), 1), acc) } else { acc }))
            }
        } else if (c == 59) {
            let nl = bytes_find_byte(src, i, 10);
            let end = (if (nl < 0) { n } else { nl });
            let txt = xaf_trim_right((&src[i..end] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
            let nxt = (if (nl < 0) { n } else { al_wrap((nl + 1)) });
            let ls2 = (if (nl < 0) { ls } else { al_wrap((nl + 1)) });
            xaf_scan_trivia_loop(src, nxt, n, 1, ls2, cons(cons(sym("cmt"), txt), acc))
        } else {
            ((if acc.is_none() { None } else { reverse(acc) }), i, ls)
        }
    }
}

/// Wrap pending quote prefixes inside-out, scanning for trailing comments only on the complete item.
// local
fn xaf_attach_node(src: String, node: Vec<Val>, end_pos: i64, quotes: Vec<Vec<Val>>, triv: Vec<(Val, Val)>) -> Val {
    if quotes.is_none() {
        let (eol, nxt) = xaf_scan_eol_cmt(src, end_pos, src.len());
        (nxt, xaf_mk_item(triv, node, eol))
    } else {
        let q = head(quotes);
        let inner = xaf_mk_item(triv, node, "");
        let wrapped = vec![sym("quote"), al_at(q, 0), inner, al_at(q, 1), end_pos, al_at(q, 2)];
        xaf_attach_node(src, wrapped, end_pos, tail(quotes), al_at(q, 3))
    }
}

/// Dotted pairs follow parse-lisp exactly: a bare unquoted `.` token is a normal item until its list closes; it is the
/// dotted-pair marker only when it is the PENULTIMATE item and at least one item precedes it (so `(. a)`, `(a . b c)` and
/// `#(. 1)` keep `.` as an ordinary symbol, while `(a . b)` is dotted and `#(a . b)` is rejected). A quoted dot (`'.`) or
/// the symbol |.| is never a marker (those are quote / bar nodes, not the bare atom ".").
/// Recognize a bare unquoted `.` atom that may serve as a dotted-pair separator on list close.
pub fn xaf_bare_dot_item_p(it: Val) -> Val {
    let nd = xaf_item_node(it);
    (al_eq(al_at(nd, 0), sym("atom")) && (al_at(nd, 1) == "."))
}

/// Check whether a reversed list's penultimate item is a bare `.` with at least one head element.
pub fn xaf_dot_penult_p(ritems: Val) -> Val {
    if pairp(ritems) {
        if pairp(tail(ritems)) {
            (if pairp(tail(tail(ritems))) { xaf_bare_dot_item_p(head(tail(ritems))) } else { None })
        } else {
            None
        }
    } else {
        None
    }
}

/// Fold any leading/EOL comments on the `.` separator into the dotted tail item so none are lost.
pub fn xaf_merge_dot_tail(dot_it: Val, tail_it: Val) -> Val {
    let eol = xaf_item_eol(dot_it);
    let extra = (if (eol.len() > 0) { vec![cons(sym("cmt"), eol)] } else { None });
    xaf_mk_item(xaf_append(xaf_item_triv(dot_it), xaf_append(extra, xaf_item_triv(tail_it))), xaf_item_node(tail_it), xaf_item_eol(tail_it))
}

/// Constant 94-entry printable ASCII 1-byte string table (bytes 33..126) stored in read-only data so 1-char atoms avoid `sub` and allocation.
// local
fn xaf_ascii33() -> Vec<Val> {
    vec![
        "!",
        "\"",
        "#",
        "$",
        "%",
        "&",
        "'",
        "(",
        ")",
        "*",
        "+",
        ",",
        "-",
        ".",
        "/",
        "0",
        "1",
        "2",
        "3",
        "4",
        "5",
        "6",
        "7",
        "8",
        "9",
        ":",
        ";",
        "<",
        "=",
        ">",
        "?",
        "@",
        "A",
        "B",
        "C",
        "D",
        "E",
        "F",
        "G",
        "H",
        "I",
        "J",
        "K",
        "L",
        "M",
        "N",
        "O",
        "P",
        "Q",
        "R",
        "S",
        "T",
        "U",
        "V",
        "W",
        "X",
        "Y",
        "Z",
        "[",
        "\\",
        "]",
        "^",
        "_",
        "`",
        "a",
        "b",
        "c",
        "d",
        "e",
        "f",
        "g",
        "h",
        "i",
        "j",
        "k",
        "l",
        "m",
        "n",
        "o",
        "p",
        "q",
        "r",
        "s",
        "t",
        "u",
        "v",
        "w",
        "x",
        "y",
        "z",
        "{",
        "|",
        "}",
        "~"
    ]
}

/// Finish one streaming item at top level; otherwise tail-call the specialized reader.
// macro
pub fn xaf_parse_next(single: Val, loop_: Val, src: Val, pos: Val, n: Val, ls: Val, frames: Val, item: Val, ritems: Val) -> Val {
    let resume = vec![loop_, src, pos, n, ls, frames, None, vec![sym("cons"), item, ritems]];
    if al_truthy(&(single)) {
        vec![sym("if"), vec![sym("null"), frames], vec![sym("values"), vec![sym("quote"), sym("ok")], item, pos, ls], resume]
    } else {
        resume
    }
}

/// Preserve the two reader result protocols without branching on mode at runtime.
// macro
pub fn xaf_parse_error(single: Val, msg: Val, pos: Val, ls: Val) -> Val {
    if al_truthy(&(single)) {
        vec![sym("values"), vec![sym("quote"), sym("err")], msg, pos, ls]
    } else {
        vec![sym("values"), None, msg, None]
    }
}

/// Generate the shared EOL fast path, with the appropriate top-level continuation.
// macro
pub fn xaf_define_parse_add(single: Val, name: Val, loop_: Val) -> Val {
    vec![sym("def-"), name, vec![vec![sym("src"), sym("str")], vec![sym("end-pos"), sym("i64")], vec![sym("n"), sym("i64")], vec![sym("ls"), sym("i64")], vec![sym("frames"), vec![sym("list"), sym("vec")]], vec![sym("quotes"), vec![sym("list"), sym("vec")]], vec![sym("triv"), vec![sym("list"), sym("pair")]], vec![sym("ritems"), vec![sym("list"), sym("vec")]], vec![sym("node"), sym("vec")]], vec![sym("cond"), vec![vec![sym("not"), vec![sym("null"), sym("quotes")]], vec![sym("bind"), vec![sym("next"), sym("item")], vec![sym("xaf-attach-node"), sym("src"), sym("node"), sym("end-pos"), sym("quotes"), sym("triv")], vec![sym("xaf-parse-next"), single, loop_, sym("src"), sym("next"), sym("n"), sym("ls"), sym("frames"), sym("item"), sym("ritems")]]], vec![vec![sym("fx>="), sym("end-pos"), sym("n")], vec![sym("xaf-parse-next"), single, loop_, sym("src"), sym("n"), sym("n"), sym("ls"), sym("frames"), vec![sym("vec"), vec![sym("quote"), sym("item")], sym("triv"), sym("node"), ""], sym("ritems")]], vec![true, vec![sym("let"), vec![vec![sym("c1"), vec![sym("byte"), sym("src"), sym("end-pos")]]], vec![sym("cond"), vec![vec![sym("or"), vec![sym("fx="), sym("c1"), 41], vec![sym("fx="), sym("c1"), 10]], vec![sym("xaf-parse-next"), single, loop_, sym("src"), sym("end-pos"), sym("n"), sym("ls"), sym("frames"), vec![sym("vec"), vec![sym("quote"), sym("item")], sym("triv"), sym("node"), ""], sym("ritems")]], vec![vec![sym("and"), vec![sym("fx="), sym("c1"), 32], vec![sym("fx<"), vec![sym("fx+"), sym("end-pos"), 1], sym("n")], vec![sym("let"), vec![vec![sym("c2"), vec![sym("byte"), sym("src"), vec![sym("fx+"), sym("end-pos"), 1]]]], vec![sym("and"), vec![sym("fx>"), sym("c2"), 32], vec![sym("not"), vec![sym("fx="), sym("c2"), 59]]]]], vec![sym("xaf-parse-next"), single, loop_, sym("src"), vec![sym("fx+"), sym("end-pos"), 1], sym("n"), sym("ls"), sym("frames"), vec![sym("vec"), vec![sym("quote"), sym("item")], sym("triv"), sym("node"), ""], sym("ritems")]], vec![true, vec![sym("bind"), vec![sym("eol"), sym("next")], vec![sym("xaf-scan-eol-cmt"), sym("src"), sym("end-pos"), sym("n")], vec![sym("xaf-parse-next"), single, loop_, sym("src"), sym("next"), sym("n"), sym("ls"), sym("frames"), vec![sym("vec"), vec![sym("quote"), sym("item")], sym("triv"), sym("node"), sym("eol")], sym("ritems")]]]]]]]]
}

/// Inline common-case attach when `quotes` is nil and next byte is `)` or ` ` + non-comment token, skipping the call to `attach`.
// macro
pub fn xaf_parse_attach_fast(single: Val, loop_: Val, attach: Val, src: Val, end_pos: Val, n: Val, ls: Val, frames: Val, quotes: Val, triv: Val, ritems: Val, node: Val) -> Val {
    vec![sym("let"), vec![vec![sym("ep#"), end_pos], vec![sym("nd#"), node]], vec![sym("if"), vec![sym("and"), vec![sym("null"), quotes], vec![sym("fx<"), sym("ep#"), n]], vec![sym("let"), vec![vec![sym("c1#"), vec![sym("byte"), src, sym("ep#")]]], vec![sym("cond"), vec![vec![sym("or"), vec![sym("fx="), sym("c1#"), 41], vec![sym("fx="), sym("c1#"), 10]], vec![sym("xaf-parse-next"), single, loop_, src, sym("ep#"), n, ls, frames, vec![sym("vec"), vec![sym("quote"), sym("item")], triv, sym("nd#"), ""], ritems]], vec![vec![sym("and"), vec![sym("fx="), sym("c1#"), 32], vec![sym("fx<"), vec![sym("fx+"), sym("ep#"), 1], n], vec![sym("let"), vec![vec![sym("c2#"), vec![sym("byte"), src, vec![sym("fx+"), sym("ep#"), 1]]]], vec![sym("and"), vec![sym("fx>"), sym("c2#"), 32], vec![sym("not"), vec![sym("fx="), sym("c2#"), 59]]]]], vec![sym("xaf-parse-next"), single, loop_, src, vec![sym("fx+"), sym("ep#"), 1], n, ls, frames, vec![sym("vec"), vec![sym("quote"), sym("item")], triv, sym("nd#"), ""], ritems]], vec![true, vec![attach, src, sym("ep#"), n, ls, frames, quotes, triv, ritems, sym("nd#")]]]], vec![attach, src, sym("ep#"), n, ls, frames, quotes, triv, ritems, sym("nd#")]]]
}

/// Generate both readers from one scanner so full and streaming mode recognize identical tokens.
// macro
pub fn xaf_define_parse_loop(single: Val, loop_: Val, attach: Val) -> Val {
    vec![sym("def-"), loop_, vec![vec![sym("src"), sym("str")], vec![sym("i"), sym("i64")], vec![sym("n"), sym("i64")], vec![sym("ls"), sym("i64")], vec![sym("frames"), vec![sym("list"), sym("vec")]], vec![sym("quotes"), vec![sym("list"), sym("vec")]], vec![sym("ritems"), vec![sym("list"), sym("vec")]]], vec![sym("bind"), vec![sym("triv"), sym("p"), sym("ls1")], vec![sym("if"), vec![sym("and"), vec![sym("fx<"), sym("i"), sym("n")], vec![sym("let"), vec![vec![sym("c0"), vec![sym("byte"), sym("src"), sym("i")]]], vec![sym("and"), vec![sym("fx>"), sym("c0"), 32], vec![sym("not"), vec![sym("fx="), sym("c0"), 59]]]]], vec![sym("values"), None, sym("i"), sym("ls")], vec![sym("xaf-scan-trivia-loop"), sym("src"), sym("i"), sym("n"), 0, sym("ls"), None]], vec![sym("if"), vec![sym("fx>="), sym("p"), sym("n")], vec![sym("if"), vec![sym("or"), vec![sym("pairp"), sym("frames")], vec![sym("pairp"), sym("quotes")]], vec![sym("xaf-parse-error"), single, "Unclosed '(' or '#(' or dangling quote", sym("n"), sym("ls1")], if al_truthy(&(single)) {
        vec![sym("values"), vec![sym("quote"), sym("eof")], None, sym("n"), sym("ls1")]
    } else {
        vec![
            sym("values"),
            true,
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("null"), sym("ritems")],
                    vec![sym("null"), vec![sym("cdr"), sym("ritems")]]
                ],
                sym("ritems"),
                vec![sym("reverse"), sym("ritems")]
            ],
            sym("triv")
        ]
    }], vec![sym("let"), vec![vec![sym("c"), vec![sym("byte"), sym("src"), sym("p")]]], vec![sym("cond"), vec![vec![sym("or"), vec![sym("fx="), sym("c"), 39], vec![sym("fx="), sym("c"), 96], vec![sym("fx="), sym("c"), 44]], vec![sym("let*"), vec![vec![sym("splice"), vec![sym("and"), vec![sym("fx="), sym("c"), 44], vec![sym("fx<"), vec![sym("fx+"), sym("p"), 1], sym("n")], vec![sym("fx="), vec![sym("byte"), sym("src"), vec![sym("fx+"), sym("p"), 1]], 64]]], vec![sym("qstr"), vec![sym("cond"), vec![vec![sym("fx="), sym("c"), 39], "'"], vec![vec![sym("fx="), sym("c"), 96], "`"], vec![sym("splice"), ",@"], vec![true, ","]]], vec![sym("next"), vec![sym("fx+"), sym("p"), vec![sym("if"), sym("splice"), 2, 1]]]], vec![loop_, sym("src"), sym("next"), sym("n"), sym("ls1"), sym("frames"), vec![sym("cons"), vec![sym("vec"), sym("qstr"), sym("p"), vec![sym("fx-"), sym("p"), sym("ls1")], sym("triv")], sym("quotes")], sym("ritems")]]], vec![vec![sym("or"), vec![sym("fx="), sym("c"), 40], vec![sym("and"), vec![sym("fx="), sym("c"), 35], vec![sym("fx<"), vec![sym("fx+"), sym("p"), 1], sym("n")], vec![sym("fx="), vec![sym("byte"), sym("src"), vec![sym("fx+"), sym("p"), 1]], 40]]], vec![sym("let"), vec![vec![sym("fr"), vec![sym("vec"), vec![sym("if"), vec![sym("fx="), sym("c"), 40], vec![sym("quote"), sym("list")], vec![sym("quote"), sym("vec")]], sym("p"), vec![sym("fx-"), sym("p"), sym("ls1")], sym("ritems"), sym("quotes"), sym("triv")]]], vec![loop_, sym("src"), vec![sym("fx+"), sym("p"), vec![sym("if"), vec![sym("fx="), sym("c"), 40], 1, 2]], sym("n"), sym("ls1"), vec![sym("cons"), sym("fr"), sym("frames")], None, None]]], vec![vec![sym("fx="), sym("c"), 41], vec![sym("if"), vec![sym("or"), vec![sym("null"), sym("frames")], vec![sym("pairp"), sym("quotes")]], vec![sym("xaf-parse-error"), single, "Unexpected ')'", sym("p"), sym("ls1")], vec![sym("let*"), vec![vec![sym("fr"), vec![sym("car"), sym("frames")]], vec![sym("kind"), vec![sym("at"), sym("fr"), 0]], vec![sym("start"), vec![sym("at"), sym("fr"), 1]], vec![sym("col"), vec![sym("at"), sym("fr"), 2]], vec![sym("end-pos"), vec![sym("fx+"), sym("p"), 1]], vec![sym("dotted"), vec![sym("and"), vec![sym("pairp"), sym("ritems")], vec![sym("pairp"), vec![sym("cdr"), sym("ritems")]], vec![sym("pairp"), vec![sym("cddr"), sym("ritems")]], vec![sym("let"), vec![vec![sym("dnd"), vec![sym("at"), vec![sym("cadr"), sym("ritems")], 2]]], vec![sym("and"), vec![sym("eq"), vec![sym("at"), sym("dnd"), 0], vec![sym("quote"), sym("atom")]], vec![sym("let"), vec![vec![sym("draw"), vec![sym("at"), sym("dnd"), 1]]], vec![sym("and"), vec![sym("fx="), vec![sym("len"), sym("draw")], 1], vec![sym("fx="), vec![sym("byte"), sym("draw"), 0], 46]]]]]]]], vec![sym("if"), vec![sym("and"), sym("dotted"), vec![sym("eq"), sym("kind"), vec![sym("quote"), sym("vec")]]], vec![sym("xaf-parse-error"), single, "Dotted pair syntax not allowed inside vector literal", sym("p"), sym("ls1")], vec![sym("let"), vec![vec![sym("node"), vec![sym("if"), sym("dotted"), vec![sym("vec"), vec![sym("quote"), sym("dot")], vec![sym("reverse"), vec![sym("cddr"), sym("ritems")]], vec![sym("xaf-merge-dot-tail"), vec![sym("cadr"), sym("ritems")], vec![sym("car"), sym("ritems")]], sym("triv"), sym("start"), sym("end-pos"), sym("col")], vec![sym("vec"), sym("kind"), vec![sym("if"), vec![sym("or"), vec![sym("null"), sym("ritems")], vec![sym("null"), vec![sym("cdr"), sym("ritems")]]], sym("ritems"), vec![sym("reverse"), sym("ritems")]], sym("triv"), sym("start"), sym("end-pos"), sym("col")]]]], vec![sym("xaf-parse-attach-fast"), single, loop_, attach, sym("src"), sym("end-pos"), sym("n"), sym("ls1"), vec![sym("cdr"), sym("frames")], vec![sym("at"), sym("fr"), 4], vec![sym("at"), sym("fr"), 5], vec![sym("at"), sym("fr"), 3], sym("node")]]]]]], vec![vec![sym("or"), vec![sym("fx="), sym("c"), 34], vec![sym("fx="), sym("c"), 124]], vec![sym("bind"), vec![sym("ok"), sym("end-pos"), sym("ls2")], vec![sym("xaf-skip-lit-loop"), sym("src"), vec![sym("fx+"), sym("p"), 1], sym("n"), sym("c"), sym("ls1")], vec![sym("if"), vec![sym("null"), sym("ok")], vec![sym("xaf-parse-error"), single, sym("end-pos"), sym("p"), sym("ls1")], vec![sym("let*"), vec![vec![sym("raw"), vec![sym("sub"), sym("src"), sym("p"), sym("end-pos")]], vec![sym("node"), vec![sym("vec"), vec![sym("quote"), sym("atom")], sym("raw"), vec![sym("if"), vec![sym("fx="), sym("c"), 34], sym("raw"), vec![sym("xaf-bar-low"), sym("raw")]], sym("p"), sym("end-pos"), vec![sym("fx-"), sym("p"), sym("ls1")], vec![sym("not"), vec![sym("fx="), sym("c"), 34]]]]], vec![attach, sym("src"), sym("end-pos"), sym("n"), sym("ls2"), sym("frames"), sym("quotes"), sym("triv"), sym("ritems"), sym("node")]]]]], vec![true, vec![sym("let"), vec![vec![sym("end-pos"), vec![sym("bytes-scan-atom"), sym("src"), sym("p")]]], vec![sym("if"), vec![sym("and"), vec![sym("fx="), vec![sym("fx-"), sym("end-pos"), sym("p")], 1], vec![sym("fx>="), sym("c"), 33], vec![sym("fx<="), sym("c"), 126]], vec![sym("let*"), vec![vec![sym("tbl"), vec![sym("xaf-ascii33")]], vec![sym("raw"), vec![sym("at"), sym("tbl"), vec![sym("fx-"), sym("c"), 33]]], vec![sym("low"), vec![sym("if"), vec![sym("and"), vec![sym("fx>="), sym("c"), 65], vec![sym("fx<="), sym("c"), 90]], vec![sym("at"), sym("tbl"), vec![sym("fx-"), sym("c"), 1]], sym("raw")]], vec![sym("symp"), vec![sym("not"), vec![sym("and"), vec![sym("fx>="), sym("c"), 48], vec![sym("fx<="), sym("c"), 57]]]], vec![sym("node"), vec![sym("vec"), vec![sym("quote"), sym("atom")], sym("raw"), sym("low"), sym("p"), sym("end-pos"), vec![sym("fx-"), sym("p"), sym("ls1")], sym("symp")]]], vec![sym("xaf-parse-attach-fast"), single, loop_, attach, sym("src"), sym("end-pos"), sym("n"), sym("ls1"), sym("frames"), sym("quotes"), sym("triv"), sym("ritems"), sym("node")]], vec![sym("let*"), vec![vec![sym("raw"), vec![sym("sub"), sym("src"), sym("p"), sym("end-pos")]], vec![sym("numeric"), vec![sym("and"), vec![sym("fx<="), sym("c"), 57], vec![sym("or"), vec![sym("fx>="), sym("c"), 48], vec![sym("fx="), sym("c"), 45], vec![sym("fx="), sym("c"), 43]], vec![sym("xaf-atom-is-num-p"), sym("raw")]]], vec![sym("node"), vec![sym("vec"), vec![sym("quote"), sym("atom")], sym("raw"), vec![sym("string-downcase"), sym("raw")], sym("p"), sym("end-pos"), vec![sym("fx-"), sym("p"), sym("ls1")], vec![sym("not"), sym("numeric")]]]], vec![sym("xaf-parse-attach-fast"), single, loop_, attach, sym("src"), sym("end-pos"), sym("n"), sym("ls1"), sym("frames"), sym("quotes"), sym("triv"), sym("ritems"), sym("node")]]]]]]]]]]
}

/// Return the byte offset immediately after an optional Unix `#!` shebang line at offset 0 (0 if absent).
pub fn xaf_shebang_end(src: String) -> i64 {
    let n = src.len();
    if ((n >= 2) && (al_at(src, 0) == 35) && (al_at(src, 1) == 33)) {
        let nl = bytes_find_byte(src, 2, 10);
        if (nl < 0) {
            n
        } else {
            al_wrap((nl + 1))
        }
    } else {
        0
    }
}

/// Parse Alien source text into top-level CST items plus trailing end-of-file trivia.
pub fn xaf_parse_cst(src: Val) -> Val {
    let n = src.len();
    let sb_end = xaf_shebang_end(src);
    let start = if ((sb_end > 0) && (al_at(src, al_wrap((sb_end - 1))) == 10)) {
        al_wrap((sb_end - 1))
    } else {
        sb_end
    };
    xaf_parse_loop(src, start, n, sb_end, None, None, None)
}

/// Reject special forms and control constructs that cannot be safely rewritten into `->>` steps.
pub fn xaf_thread_bad_head_p(hn: Val) -> Val {
    (
        (hn == "quote") ||
        (
            (hn == "quasiquote") ||
            (
                (hn == "unquote") ||
                (
                    (hn == "unquote-splicing") ||
                    (
                        (hn == "defmacro") ||
                        (
                            (hn == "__xa_vec_lit") ||
                            (
                                (hn == "if") ||
                                (
                                    (hn == "cond") ||
                                    (
                                        (hn == "pack-dyn") ||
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
                                                                                                                                    (hn == "data") ||
                                                                                                                                    (
                                                                                                                                        (hn == "newtype") ||
                                                                                                                                        (
                                                                                                                                            (hn == "module") ||
                                                                                                                                            (
                                                                                                                                                (hn == "trait") ||
                                                                                                                                                (
                                                                                                                                                    (hn == "impl") ||
                                                                                                                                                    (
                                                                                                                                                        (hn == "import") ||
                                                                                                                                                        (
                                                                                                                                                            (hn == "export") ||
                                                                                                                                                            (
                                                                                                                                                                (hn == "extern-c") ||
                                                                                                                                                                (
                                                                                                                                                                    (hn == "export-c") ||
                                                                                                                                                                    (
                                                                                                                                                                        (hn == "ffi-callback") ||
                                                                                                                                                                        (
                                                                                                                                                                            (hn == "c-fn") ||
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
                                                                                                                                                                                                    ((hn == "values") || ((hn == "future") || ((hn == "map") || (hn == "->>"))))
                                                                                                                                                                                                )
                                                                                                                                                                                            )
                                                                                                                                                                                        )
                                                                                                                                                                                    )
                                                                                                                                                                                )
                                                                                                                                                                            )
                                                                                                                                                                        )
                                                                                                                                                                    )
                                                                                                                                                                )
                                                                                                                                                            )
                                                                                                                                                        )
                                                                                                                                                    )
                                                                                                                                                )
                                                                                                                                            )
                                                                                                                                        )
                                                                                                                                    )
                                                                                                                                )
                                                                                                                            )
                                                                                                                        )
                                                                                                                    )
                                                                                                                )
                                                                                                            )
                                                                                                        )
                                                                                                    )
                                                                                                )
                                                                                            )
                                                                                        )
                                                                                    )
                                                                                )
                                                                            )
                                                                        )
                                                                    )
                                                                )
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        )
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

/// Check whether a node is a colon-prefixed keyword symbol (e.g., `:field`).
pub fn xaf_is_kw_sym_p(nd: Val) -> Val {
    if al_truthy(&(xaf_is_sym_node(nd))) {
        {
            let s = al_at(nd, 2);
            ((s.len() > 1) && (al_at(s, 0) == 58))
        }
    } else {
        None
    }
}

/// Detect keyword arguments in a call so keyword-macro invocations are never threaded.
pub fn xaf_has_kw_arg_p(items: Vec<Vec<Val>>) -> bool {
    xaf_any_p(items, (|it| {
        xaf_is_kw_sym_p(xaf_item_node(it))
    }))
}

/// Test whether `name` is registered in `bound`'s macro set without allocating a prefixed lookup key.
// local
fn xaf_has_mac_p(name: String, bound: HashMap<Val, Val>) -> bool {
    let ms = al_map_get_or(bound, sym("__xaf_mac_set__"), None);
    ((!ms.is_none()) && ms.contains_key(name))
}

/// Record one macro name into `bound`'s `'__xaf_mac_set__` sub-map.
// local
fn xaf_put_mac(bmap: HashMap<Val, Val>, name: String) -> HashMap<Val, Val> {
    let ms = al_map_get_or(bmap, sym("__xaf_mac_set__"), None);
    map_put(bmap, sym("__xaf_mac_set__"), map_put((if ms.is_none() { HashMap::new() } else { ms }), name, true))
}

/// Record one local top-level def name into `bound`'s `"__xaf_ldef_set__"` sub-map.
// local
fn xaf_put_ldef(bmap: HashMap<Val, Val>, name: String) -> HashMap<Val, Val> {
    let ls = bmap.get("__xaf_ldef_set__");
    map_put(bmap, "__xaf_ldef_set__", map_put((if ls.is_none() { HashMap::new() } else { ls }), name, true))
}

/// Identify calls to user-defined, compiler-internal, or opaque imported macros to block unsafe rewrites.
pub fn xaf_is_user_mac_p(hn: Val, bound: Val) -> Val {
    if (!hn.is_none()) {
        if ((hn.len() > 2) &&
                (al_at(hn, 0) == 120) &&
                ((hn == "xa-asm") || (hn == "xa-emit") || (hn == "xa-cmod-upd") || (hn == "xa-fnctx-upd"))) {
            true
        } else {
            al_or(
                xaf_has_mac_p(hn, bound),
                || if (!((al_map_get_or(bound, sym("__xaf_ext_imp__"), None)).is_none())) {
                    if al_truthy(&({
                            let ls = bound.get("__xaf_ldef_set__");
                            (ls.is_none() || (!ls.contains_key(hn)))
                        })) {
                        ((!al_truthy(&(xaf_thread_bad_head_p(hn)))) && (!al_truthy(&(xaf_is_core_fn_p(hn)))))
                    } else {
                        None
                    }
                } else {
                    None
                }
            )
        }
    } else {
        None
    }
}

/// Whitelist built-in core functions known not to be macros even when opaque imports are present.
pub fn xaf_is_core_fn_p(hn: Val) -> Val {
    (
        (hn == "+") ||
        (
            (hn == "-") ||
            (
                (hn == "*") ||
                (
                    (hn == "/") ||
                    (
                        (hn == "mod") ||
                        (
                            (hn == "=") ||
                            (
                                (hn == "<") ||
                                (
                                    (hn == ">") ||
                                    (
                                        (hn == "<=") ||
                                        (
                                            (hn == ">=") ||
                                            (
                                                (hn == "fx+") ||
                                                (
                                                    (hn == "fx-") ||
                                                    (
                                                        (hn == "fx*") ||
                                                        (
                                                            (hn == "fx/") ||
                                                            (
                                                                (hn == "fxmod") ||
                                                                (
                                                                    (hn == "fx=") ||
                                                                    (
                                                                        (hn == "fx<") ||
                                                                        (
                                                                            (hn == "fx>") ||
                                                                            (
                                                                                (hn == "fx<=") ||
                                                                                (
                                                                                    (hn == "fx>=") ||
                                                                                    (
                                                                                        (hn == "cons") ||
                                                                                        (
                                                                                            (hn == "car") ||
                                                                                            (
                                                                                                (hn == "cdr") ||
                                                                                                (
                                                                                                    (hn == "cadr") ||
                                                                                                    (
                                                                                                        (hn == "cddr") ||
                                                                                                        (
                                                                                                            (hn == "list") ||
                                                                                                            (
                                                                                                                (hn == "null") ||
                                                                                                                (
                                                                                                                    (hn == "not") ||
                                                                                                                    (
                                                                                                                        (hn == "eq") ||
                                                                                                                        (
                                                                                                                            (hn == "equal") ||
                                                                                                                            (
                                                                                                                                (hn == "pairp") ||
                                                                                                                                (
                                                                                                                                    (hn == "symbolp") ||
                                                                                                                                    (
                                                                                                                                        (hn == "stringp") ||
                                                                                                                                        (
                                                                                                                                            (hn == "numberp") ||
                                                                                                                                            (
                                                                                                                                                (hn == "append") ||
                                                                                                                                                (
                                                                                                                                                    (hn == "reverse") ||
                                                                                                                                                    (
                                                                                                                                                        (hn == "nth") ||
                                                                                                                                                        (
                                                                                                                                                            (hn == "len") ||
                                                                                                                                                            (
                                                                                                                                                                (hn == "at") ||
                                                                                                                                                                (
                                                                                                                                                                    (hn == "put") ||
                                                                                                                                                                    (
                                                                                                                                                                        (hn == "get") ||
                                                                                                                                                                        (
                                                                                                                                                                            (hn == "has") ||
                                                                                                                                                                            (
                                                                                                                                                                                (hn == "del") ||
                                                                                                                                                                                (
                                                                                                                                                                                    (hn == "cat") ||
                                                                                                                                                                                    (
                                                                                                                                                                                        (hn == "sub") ||
                                                                                                                                                                                        (
                                                                                                                                                                                            (hn == "str") ||
                                                                                                                                                                                            (
                                                                                                                                                                                                (hn == "sym") ||
                                                                                                                                                                                                (
                                                                                                                                                                                                    (hn == "int") ||
                                                                                                                                                                                                    (
                                                                                                                                                                                                        (hn == "vec") ||
                                                                                                                                                                                                        (
                                                                                                                                                                                                            (hn == "map-get-or") ||
                                                                                                                                                                                                            (
                                                                                                                                                                                                                (hn == "get-or") ||
                                                                                                                                                                                                                (
                                                                                                                                                                                                                    (hn == "vec-get-or") ||
                                                                                                                                                                                                                    (
                                                                                                                                                                                                                        (hn == "pvec-get-or") ||
                                                                                                                                                                                                                        ((hn == "list-head-or") || ((hn == "try-parse-lisp") || ((hn == "print") || (hn == "error"))))
                                                                                                                                                                                                                    )
                                                                                                                                                                                                                )
                                                                                                                                                                                                            )
                                                                                                                                                                                                        )
                                                                                                                                                                                                    )
                                                                                                                                                                                                )
                                                                                                                                                                                            )
                                                                                                                                                                                        )
                                                                                                                                                                                    )
                                                                                                                                                                                )
                                                                                                                                                                            )
                                                                                                                                                                        )
                                                                                                                                                                    )
                                                                                                                                                                )
                                                                                                                                                            )
                                                                                                                                                        )
                                                                                                                                                    )
                                                                                                                                                )
                                                                                                                                            )
                                                                                                                                        )
                                                                                                                                    )
                                                                                                                                )
                                                                                                                            )
                                                                                                                        )
                                                                                                                    )
                                                                                                                )
                                                                                                            )
                                                                                                        )
                                                                                                    )
                                                                                                )
                                                                                            )
                                                                                        )
                                                                                    )
                                                                                )
                                                                            )
                                                                        )
                                                                    )
                                                                )
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        )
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

/// Register macro names (bare or module-prefixed) into the lexical bound/macro tracking map.
pub fn xaf_add_mac_names(pfx: Val, mns: Val, acc: Val) -> Val {
    if mns.is_none() {
        acc
    } else {
        xaf_add_mac_names(pfx, tail(mns), xaf_put_mac(acc, (if pfx.is_none() { head(mns) } else { concat(pfx, "/", head(mns)) })))
    }
}

/// Gather `defmacro` names declared directly inside a `(module ...)` body.
pub fn xaf_collect_mod_macs(items: Val, acc: Val) -> Val {
    if items.is_none() {
        acc
    } else {
        let nd = xaf_item_node(head(items));
        if (al_eq(al_at(nd, 0), sym("list")) && pairp(al_at(nd, 1))) {
            let xs = al_at(nd, 1);
            let hn = xaf_sym_low(xaf_item_node(head(xs)));
            if ((hn == "defmacro") && pairp(tail(xs))) {
                let mn = xaf_sym_low(xaf_item_node(head(tail(xs))));
                xaf_collect_mod_macs(tail(items), (if mn.is_none() { acc } else { cons(mn, acc) }))
            } else {
                xaf_collect_mod_macs(tail(items), acc)
            }
        } else {
            xaf_collect_mod_macs(tail(items), acc)
        }
    }
}

/// Collect exported symbol names listed inside an `(export ...)` clause.
pub fn xaf_collect_export_syms(items: Val, acc: Val) -> Val {
    if items.is_none() {
        acc
    } else {
        let s = xaf_sym_low(xaf_item_node(head(items)));
        xaf_collect_export_syms(tail(items), (if s.is_none() { acc } else { cons(s, acc) }))
    }
}

/// Aggregate all symbols exported by a `(module ...)` body for import resolution.
pub fn xaf_collect_mod_exports(items: Val, acc: Val) -> Val {
    if items.is_none() {
        acc
    } else {
        let nd = xaf_item_node(head(items));
        if (al_eq(al_at(nd, 0), sym("list")) && pairp(al_at(nd, 1))) {
            let xs = al_at(nd, 1);
            let hn = xaf_sym_low(xaf_item_node(head(xs)));
            if (hn == "export") {
                xaf_collect_mod_exports(tail(items), xaf_collect_export_syms(tail(xs), acc))
            } else {
                xaf_collect_mod_exports(tail(items), acc)
            }
        } else {
            xaf_collect_mod_exports(tail(items), acc)
        }
    }
}

/// First-pass scope scan indexing top-level macros, local defs, and in-file module definitions.
pub fn xaf_collect_top_pass1(items: Val, bmap: Val, mmods: Val, mexports: Val) -> Val {
    if items.is_none() {
        (bmap, mmods, mexports)
    } else {
        let nd = xaf_item_node(head(items));
        if (al_eq(al_at(nd, 0), sym("list")) && pairp(al_at(nd, 1))) {
            let xs = al_at(nd, 1);
            let hn = xaf_sym_low(xaf_item_node(head(xs)));
            if ((hn == "defmacro") && pairp(tail(xs))) {
                let mn = xaf_sym_low(xaf_item_node(head(tail(xs))));
                xaf_collect_top_pass1(tail(items), (if mn.is_none() { bmap } else { xaf_put_mac(bmap, mn) }), mmods, mexports)
            } else if (al_truthy(&(xaf_defun_head_p(hn))) && pairp(tail(xs))) {
                let fn_ = xaf_type_hdr_name(xaf_item_node(head(tail(xs))));
                xaf_collect_top_pass1(tail(items), (if fn_.is_none() { bmap } else { xaf_put_ldef(bmap, fn_) }), mmods, mexports)
            } else if ((hn == "module") && pairp(tail(xs))) {
                let modn = xaf_sym_low(xaf_item_node(head(tail(xs))));
                if modn.is_none() {
                    xaf_collect_top_pass1(tail(items), bmap, mmods, mexports)
                } else {
                    let mmacs = xaf_collect_mod_macs(tail(tail(xs)), None);
                    let mexps = xaf_collect_mod_exports(tail(tail(xs)), None);
                    let b2 = xaf_add_mac_names(modn, mmacs, bmap);
                    xaf_collect_top_pass1(tail(items), b2, map_put(mmods, modn, mmacs), map_put(mexports, modn, mexps))
                }
            } else {
                xaf_collect_top_pass1(tail(items), bmap, mmods, mexports)
            }
        } else {
            xaf_collect_top_pass1(tail(items), bmap, mmods, mexports)
        }
    }
}

/// Second-pass scan resolving `(import ...)` forms to propagate module macro visibility and external-import flags.
// local
fn xaf_collect_imports_pass2_in(items: Val, mmods: Val, bmap: Val, in_mod: bool) -> Val {
    if items.is_none() {
        bmap
    } else {
        let nd = xaf_item_node(head(items));
        if (al_eq(al_at(nd, 0), sym("list")) && pairp(al_at(nd, 1))) {
            let xs = al_at(nd, 1);
            let hn = xaf_sym_low(xaf_item_node(head(xs)));
            if ((hn == "import") && pairp(tail(xs))) {
                let modn = xaf_sym_low(xaf_item_node(head(tail(xs))));
                if modn.is_none() {
                    xaf_collect_imports_pass2_in(tail(items), mmods, bmap, in_mod)
                } else if (!mmods.contains_key(modn)) {
                    xaf_collect_imports_pass2_in(tail(items), mmods, map_put(bmap, sym("__xaf_ext_imp__"), true), in_mod)
                } else {
                    let mmacs = al_map_get_or(mmods, modn, None);
                    let rest = tail(tail(xs));
                    let r0 = al_list_head_or(rest, None);
                    let kw = (if r0.is_none() { None } else { xaf_sym_low(xaf_item_node(r0)) });
                    let b2 = (if ((kw == ":as") && pairp(tail(rest))) { {
                        let al = xaf_sym_low(xaf_item_node(head(tail(rest))));
                        if al.is_none() {
                            bmap
                        } else {
                            xaf_add_mac_names(al, mmacs, bmap)
                        }
                    } } else { xaf_add_mac_names(None, mmacs, bmap) });
                    xaf_collect_imports_pass2_in(tail(items), mmods, b2, in_mod)
                }
            } else if ((!al_truthy(&(in_mod))) && (hn == "module") && pairp(tail(xs)) && pairp(tail(tail(xs)))) {
                xaf_collect_imports_pass2_in(tail(items), mmods, xaf_collect_imports_pass2_in(tail(tail(xs)), mmods, bmap, true), None)
            } else {
                xaf_collect_imports_pass2_in(tail(items), mmods, bmap, in_mod)
            }
        } else {
            xaf_collect_imports_pass2_in(tail(items), mmods, bmap, in_mod)
        }
    }
}

/// Second-pass scan resolving top-level and direct module `(import ...)` forms without unbounded nested-module recursion.
pub fn xaf_collect_imports_pass2(items: Val, mmods: Val, bmap: Val) -> Val {
    xaf_collect_imports_pass2_in(items, mmods, bmap, None)
}

/// Collect direct `(type ...)` alias definitions and nominal `struct`/`data` declarations in one scope.
pub fn xaf_collect_scope_types(items: Val, owner: Val, acc: Val) -> Val {
    if items.is_none() {
        acc
    } else {
        let nd = xaf_item_node(head(items));
        if (al_eq(al_at(nd, 0), sym("list")) && pairp(al_at(nd, 1))) {
            let xs = al_at(nd, 1);
            let hn = xaf_sym_low(xaf_item_node(head(xs)));
            if ((hn == "type") && (xaf_list_len(xs) == 3)) {
                let hdr_nd = xaf_item_node(head(tail(xs)));
                let tname = xaf_type_hdr_name(hdr_nd);
                xaf_collect_scope_types(tail(items), owner, if tname.is_none() {
                    acc
                } else {
                    map_put(acc, tname, vec![xaf_type_hdr_tparams(hdr_nd), xaf_item_node(nth(2, xs)), owner, tname])
                })
            } else if (((hn == "struct") || (hn == "defstruct") || (hn == "data") || (hn == "newtype")) &&
                pairp(tail(xs))) {
                let hdr_nd = xaf_item_node(head(tail(xs)));
                let sname = xaf_type_hdr_name(hdr_nd);
                let tag = if (al_eq(al_at(hdr_nd, 0), sym("list")) &&
                        pairp(al_at(hdr_nd, 1)) &&
                        pairp(tail(al_at(hdr_nd, 1)))) {
                    sym("nominal-param")
                } else {
                    sym("nominal")
                };
                xaf_collect_scope_types(tail(items), owner, (if (sname.is_none() || acc.contains_key(sname)) { acc } else { map_put(acc, sname, tag) }))
            } else {
                xaf_collect_scope_types(tail(items), owner, acc)
            }
        } else {
            xaf_collect_scope_types(tail(items), owner, acc)
        }
    }
}

/// Collect raw local type and struct/data tables for every top-level `(module ...)` body in the file.
pub fn xaf_collect_mod_raw_types(items: Val, acc: Val) -> Val {
    if items.is_none() {
        acc
    } else {
        let nd = xaf_item_node(head(items));
        if (al_eq(al_at(nd, 0), sym("list")) && pairp(al_at(nd, 1))) {
            let xs = al_at(nd, 1);
            let hn = xaf_sym_low(xaf_item_node(head(xs)));
            if ((hn == "module") && pairp(tail(xs))) {
                let modn = xaf_sym_low(xaf_item_node(head(tail(xs))));
                if modn.is_none() {
                    xaf_collect_mod_raw_types(tail(items), acc)
                } else {
                    let mt = xaf_collect_scope_types(tail(tail(xs)), modn, HashMap::new());
                    xaf_collect_mod_raw_types(tail(items), (if (mt.len() > 0) { map_put(acc, modn, mt) } else { acc }))
                }
            } else {
                xaf_collect_mod_raw_types(tail(items), acc)
            }
        } else {
            xaf_collect_mod_raw_types(tail(items), acc)
        }
    }
}

/// Overlay all key-value entries from one scope map onto another.
pub fn xaf_merge_map_keys(ks: Val, src: Val, dst: Val) -> Val {
    if ks.is_none() {
        dst
    } else {
        let k = head(ks);
        xaf_merge_map_keys(tail(ks), src, map_put(dst, k, src.get(k)))
    }
}

/// Bind exported module type aliases and nominal types into an importing scope map respecting `:as` and `:only`.
pub fn xaf_bind_imp_types_loop(exps: Val, mt: Val, pfx: Val, alias: Val, onlymap: Val, has_only: Val, tmap: Val) -> Val {
    if exps.is_none() {
        tmap
    } else {
        let tn = head(exps);
        if (!mt.contains_key(tn)) {
            xaf_bind_imp_types_loop(tail(exps), mt, pfx, alias, onlymap, has_only, tmap)
        } else {
            let ent = mt.get(tn);
            let in_only = ((!al_truthy(&(has_only))) || onlymap.contains_key(tn));
            let t1 = if (alias.is_none() || al_truthy(&(in_only))) {
                map_put(tmap, concat(pfx, "/", tn), ent)
            } else {
                tmap
            };
            let t2 = (if (alias.is_none() && al_truthy(&(in_only))) { map_put(t1, tn, ent) } else { t1 });
            xaf_bind_imp_types_loop(tail(exps), mt, pfx, alias, onlymap, has_only, t2)
        }
    }
}

/// Apply in-file `(import ...)` clauses in one scope to bring exported module type aliases into view.
pub fn xaf_apply_type_imports(items: Val, raw_mtypes: Val, mexports: Val, tmap: Val) -> Val {
    if items.is_none() {
        tmap
    } else {
        let nd = xaf_item_node(head(items));
        if (al_eq(al_at(nd, 0), sym("list")) && pairp(al_at(nd, 1))) {
            let xs = al_at(nd, 1);
            let hn = xaf_sym_low(xaf_item_node(head(xs)));
            if ((hn == "import") && pairp(tail(xs))) {
                let modn = xaf_sym_low(xaf_item_node(head(tail(xs))));
                if (modn.is_none() || (!raw_mtypes.contains_key(modn))) {
                    xaf_apply_type_imports(tail(items), raw_mtypes, mexports, tmap)
                } else {
                    let (ok, alias, onlymap, onlykeys, has_only) = xaf_parse_macros_imp_opts(tail(tail(xs)), None, HashMap::new(), None, None);
                    if ok.is_none() {
                        xaf_apply_type_imports(tail(items), raw_mtypes, mexports, tmap)
                    } else {
                        let pfx = (if alias.is_none() { modn } else { alias });
                        let exps = al_map_get_or(mexports, modn, None);
                        let mt = raw_mtypes.get(modn);
                        xaf_apply_type_imports(tail(items), raw_mtypes, mexports, xaf_bind_imp_types_loop(exps, mt, pfx, alias, onlymap, has_only, tmap))
                    }
                }
            } else {
                xaf_apply_type_imports(tail(items), raw_mtypes, mexports, tmap)
            }
        } else {
            xaf_apply_type_imports(tail(items), raw_mtypes, mexports, tmap)
        }
    }
}

/// Build per-module effective type maps combining top-level types, module imports, and local overrides.
pub fn xaf_build_mod_type_maps(items: Val, top_raw: Val, raw_mtypes: Val, mexports: Val, acc: Val) -> Val {
    if items.is_none() {
        acc
    } else {
        let nd = xaf_item_node(head(items));
        if (al_eq(al_at(nd, 0), sym("list")) && pairp(al_at(nd, 1))) {
            let xs = al_at(nd, 1);
            let hn = xaf_sym_low(xaf_item_node(head(xs)));
            if ((hn == "module") && pairp(tail(xs))) {
                let modn = xaf_sym_low(xaf_item_node(head(tail(xs))));
                if modn.is_none() {
                    xaf_build_mod_type_maps(tail(items), top_raw, raw_mtypes, mexports, acc)
                } else {
                    let m_raw = al_map_get_or(raw_mtypes, modn, HashMap::new());
                    let m_imp = xaf_apply_type_imports(tail(tail(xs)), raw_mtypes, mexports, top_raw);
                    let m_tmap = xaf_merge_map_keys(map_keys(m_raw), m_raw, m_imp);
                    xaf_build_mod_type_maps(tail(items), top_raw, raw_mtypes, mexports, map_put(acc, modn, m_tmap))
                }
            } else {
                xaf_build_mod_type_maps(tail(items), top_raw, raw_mtypes, mexports, acc)
            }
        } else {
            xaf_build_mod_type_maps(tail(items), top_raw, raw_mtypes, mexports, acc)
        }
    }
}

/// Collect the `!`-prefixed effect-variable names of one parameterized header `(Name !e ...)`.
pub fn xaf_collect_hdr_evars(pitems: Val, acc: Val) -> Val {
    if pitems.is_none() {
        acc
    } else {
        let pn = xaf_item_node(head(pitems));
        if (al_truthy(&(xaf_is_sym_node(pn))) &&
            al_truthy(&({
                let s = al_at(pn, 2);
                ((s.len() > 1) && (al_at(s, 0) == 33))
            }))) {
            xaf_collect_hdr_evars(tail(pitems), map_put(acc, al_at(pn, 2), true))
        } else {
            xaf_collect_hdr_evars(tail(pitems), acc)
        }
    }
}

/// Scan a scope's `type`/`struct`/`data`/`def` headers (descending into inline modules) for declared
/// effect variables, so `!e` in a type argument is never mistaken for a unique `!Type` marker.
pub fn xaf_collect_evars_items(items: Val, acc: Val) -> Val {
    if items.is_none() {
        acc
    } else {
        let nd = xaf_item_node(head(items));
        if (!(al_eq(al_at(nd, 0), sym("list")) && pairp(al_at(nd, 1)))) {
            xaf_collect_evars_items(tail(items), acc)
        } else {
            let xs = al_at(nd, 1);
            let hn = xaf_sym_low(xaf_item_node(head(xs)));
            if ((hn == "module") && pairp(tail(xs))) {
                xaf_collect_evars_items(tail(items), xaf_collect_evars_items(tail(tail(xs)), acc))
            } else if (al_truthy(&(xaf_trait_impl_head_p(hn))) && pairp(tail(xs))) {
                let (hdr, members) = xaf_split_trait_impl_hdr(hn, tail(xs));
                let h0 = xaf_item_node(head(hdr));
                let acc1 = (if ((hn == "trait") && al_eq(al_at(h0, 0), sym("list")) && pairp(al_at(h0, 1))) { xaf_collect_hdr_evars(tail(al_at(h0, 1)), acc) } else { (if ((hn == "impl") && pairp(tail(hdr)) && al_eq(al_at(h0, 0), sym("list")) && pairp(al_at(h0, 1))) { xaf_collect_hdr_evars(al_at(h0, 1), acc) } else { acc }) });
                xaf_collect_evars_items(tail(items), xaf_collect_evars_items(members, acc1))
            } else if (((hn == "type") ||
                    (hn == "struct") ||
                    (hn == "defstruct") ||
                    (hn == "data") ||
                    (hn == "newtype") ||
                    (hn == "def") ||
                    (hn == "def-") ||
                    (hn == "defun") ||
                    (hn == "defun-local")) &&
                pairp(tail(xs))) {
                let hdr = xaf_item_node(head(tail(xs)));
                xaf_collect_evars_items(tail(items), if (al_eq(al_at(hdr, 0), sym("list")) && pairp(al_at(hdr, 1))) {
                    xaf_collect_hdr_evars(tail(al_at(hdr, 1)), acc)
                } else {
                    acc
                })
            } else {
                xaf_collect_evars_items(tail(items), acc)
            }
        }
    }
}

/// Attach top-level and per-module type-alias maps onto the scope map when any type declarations exist.
pub fn xaf_attach_type_maps(items: Val, mexports: Val, bmap: Val) -> Val {
    let top_raw = xaf_collect_scope_types(items, "", HashMap::new());
    let raw_mtypes = xaf_collect_mod_raw_types(items, HashMap::new());
    if ((top_raw.len() == 0) && (raw_mtypes.len() == 0)) {
        bmap
    } else {
        let top_tmap = xaf_apply_type_imports(items, raw_mtypes, mexports, top_raw);
        let all_tmaps = xaf_build_mod_type_maps(items, top_raw, raw_mtypes, mexports, map_put(HashMap::new(), "", top_tmap));
        map_put(map_put(bmap, "__xaf_types__", top_tmap), "__xaf_mtypes__", all_tmaps)
    }
}

/// Run both collection passes to build the macro/def/type-alias map alongside per-module macro and export tables.
pub fn xaf_collect_macros_with_mods(items: Val, acc: Val) -> Val {
    let (b1, mmods, mexports) = xaf_collect_top_pass1(items, acc, HashMap::new(), HashMap::new());
    let b2 = xaf_collect_imports_pass2(items, mmods, b1);
    let evars = xaf_collect_evars_items(items, HashMap::new());
    let b2e = (if (evars.len() == 0) { b2 } else { map_put(b2, "__xaf_evars__", evars) });
    let b3 = xaf_attach_type_maps(items, mexports, b2e);
    (b3, mmods, mexports)
}

/// Convenience wrapper returning the collected macro map and per-module macro table.
pub fn xaf_collect_macros_with_mmods(items: Val, acc: Val) -> Val {
    let (b2, mmods, mexports) = xaf_collect_macros_with_mods(items, acc);
    (b2, mmods)
}

/// Convenience wrapper returning only the collected macro/def visibility map.
pub fn xaf_collect_macros_loop(items: Val, acc: Val) -> Val {
    let (b2, mmods, mexports) = xaf_collect_macros_with_mods(items, acc);
    b2
}

/// Push the CST nodes of an item list onto an explicit traversal stack.
pub fn xaf_push_item_nodes(items: Val, stk: Val) -> Val {
    if items.is_none() {
        stk
    } else {
        xaf_push_item_nodes(tail(items), cons(xaf_item_node(head(items)), stk))
    }
}

/// Push CST nodes paired with their current quasiquote nesting depth onto a traversal stack.
pub fn xaf_push_item_nodes_qq(items: Val, qq: Val, stk: Val) -> Val {
    if items.is_none() {
        stk
    } else {
        xaf_push_item_nodes_qq(tail(items), qq, cons(cons(xaf_item_node(head(items)), qq), stk))
    }
}

/// Expand a compound CST node onto the mention-search stack while updating quasiquote depth accurately.
pub fn xaf_mentions_push_children(nd: Val, qq: Val, rem: Val) -> Val {
    let k = al_at(nd, 0);
    if al_eq(k, sym("quote")) {
        let qstr = al_at(nd, 1);
        let inner = xaf_item_node(al_at(nd, 2));
        if (qstr == "'") {
            if (qq == 0) {
                rem
            } else {
                cons(cons(inner, qq), rem)
            }
        } else if (qstr == "`") {
            cons(cons(inner, al_wrap((qq + 1))), rem)
        } else if ((qstr == ",") || (qstr == ",@")) {
            cons(cons(inner, (if (qq > 0) { al_wrap((qq - 1)) } else { 0 })), rem)
        } else {
            cons(cons(inner, qq), rem)
        }
    } else if al_eq(k, sym("vec")) {
        xaf_push_item_nodes_qq(al_at(nd, 1), qq, rem)
    } else if al_eq(k, sym("dot")) {
        cons(cons(xaf_item_node(al_at(nd, 2)), qq), xaf_push_item_nodes_qq(al_at(nd, 1), qq, rem))
    } else if al_eq(k, sym("list")) {
        let items = al_at(nd, 1);
        if items.is_none() {
            rem
        } else {
            let hn = xaf_sym_low(xaf_item_node(head(items)));
            if (hn == "quote") {
                if (qq == 0) {
                    rem
                } else {
                    xaf_push_item_nodes_qq(tail(items), qq, rem)
                }
            } else if (hn == "quasiquote") {
                xaf_push_item_nodes_qq(tail(items), al_wrap((qq + 1)), rem)
            } else if ((hn == "unquote") || (hn == "unquote-splicing")) {
                xaf_push_item_nodes_qq(tail(items), (if (qq > 0) { al_wrap((qq - 1)) } else { 0 }), rem)
            } else {
                xaf_push_item_nodes_qq(items, qq, rem)
            }
        }
    } else {
        rem
    }
}

/// Explicit-stack search checking whether a target symbol appears evaluated (qq=0) in a subtree.
pub fn xaf_mentions_sym_loop(stk: Val, target: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let ent = head(stk);
        let nd = head(ent);
        let qq = tail(ent);
        let rem = tail(stk);
        if al_eq(al_at(nd, 0), sym("atom")) {
            if ((qq == 0) && al_truthy(&(xaf_is_sym_node(nd))) && (al_at(nd, 2) == target)) {
                true
            } else {
                xaf_mentions_sym_loop(rem, target)
            }
        } else {
            xaf_mentions_sym_loop(xaf_mentions_push_children(nd, qq, rem), target)
        }
    }
}

/// Determine if a CST subtree references a symbol in evaluated position (guarding against capture).
pub fn xaf_mentions_sym(nd: Val, target: Val) -> Val {
    xaf_mentions_sym_loop(vec![cons(nd, 0)], target)
}

/// Explicit-stack search checking if any symbol from a map appears evaluated in a subtree.
pub fn xaf_mentions_any_loop(stk: Val, tmap: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let ent = head(stk);
        let nd = head(ent);
        let qq = tail(ent);
        let rem = tail(stk);
        if al_eq(al_at(nd, 0), sym("atom")) {
            if ((qq == 0) && al_truthy(&(xaf_is_sym_node(nd))) && tmap.contains_key(al_at(nd, 2))) {
                true
            } else {
                xaf_mentions_any_loop(rem, tmap)
            }
        } else {
            xaf_mentions_any_loop(xaf_mentions_push_children(nd, qq, rem), tmap)
        }
    }
}

/// Determine if a CST subtree references any symbol in a set (used for parallel-let safety).
pub fn xaf_mentions_any(nd: Val, tmap: Val) -> Val {
    if (tmap.len() == 0) {
        None
    } else {
        xaf_mentions_any_loop(vec![cons(nd, 0)], tmap)
    }
}

/// t if nd contains (at quasiquote depth 0, outside quotes) a call whose head is a user/opaque macro.
/// Such calls may expand to arbitrary symbols, so textual capture checks are unsound.
pub fn xaf_has_user_mac_call_loop(stk: Val, bound: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let ent = head(stk);
        let nd = head(ent);
        let qq = tail(ent);
        let rem = tail(stk);
        let k = al_at(nd, 0);
        if (al_eq(k, sym("list")) && (qq == 0)) {
            let items = al_at(nd, 1);
            let hn = (if pairp(items) { xaf_sym_low(xaf_item_node(head(items))) } else { None });
            if (hn == "quote") {
                xaf_has_user_mac_call_loop(rem, bound)
            } else if al_truthy(&(xaf_is_user_mac_p(hn, bound))) {
                true
            } else {
                xaf_has_user_mac_call_loop(xaf_mentions_push_children(nd, qq, rem), bound)
            }
        } else if (al_eq(k, sym("quote")) ||
            al_eq(k, sym("vec")) ||
            al_eq(k, sym("dot")) ||
            al_eq(k, sym("list"))) {
            xaf_has_user_mac_call_loop(xaf_mentions_push_children(nd, qq, rem), bound)
        } else {
            xaf_has_user_mac_call_loop(rem, bound)
        }
    }
}

/// Check whether an expression contains an unquoted user/opaque macro call whose expansion could capture variables.
pub fn xaf_has_user_mac_call_p(nd: Val, bound: Val) -> Val {
    xaf_has_user_mac_call_loop(vec![cons(nd, 0)], bound)
}

/// Check whether any item in a list contains an unquoted user or opaque macro call.
pub fn xaf_items_have_user_mac_call_p(items: Val, bound: Val) -> Val {
    if items.is_none() {
        None
    } else if al_truthy(&(xaf_has_user_mac_call_p(xaf_item_node(head(items)), bound))) {
        true
    } else {
        xaf_items_have_user_mac_call_p(tail(items), bound)
    }
}

/// t if nd contains (anywhere, including inside quotes) a compiler-internal __xa*/__xam* symbol.
pub fn xaf_has_internal_sym_loop(stk: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let nd = head(stk);
        let rem = tail(stk);
        let k = al_at(nd, 0);
        if al_eq(k, sym("atom")) {
            let low = al_at(nd, 2);
            if (al_truthy(&(xaf_is_sym_node(nd))) &&
                (low.len() >= 4) &&
                al_truthy(&(string_eq_at(low, 0, "__xa")))) {
                true
            } else {
                xaf_has_internal_sym_loop(rem)
            }
        } else if al_eq(k, sym("quote")) {
            xaf_has_internal_sym_loop(cons(xaf_item_node(al_at(nd, 2)), rem))
        } else if (al_eq(k, sym("list")) || al_eq(k, sym("vec"))) {
            xaf_has_internal_sym_loop(xaf_push_item_nodes(al_at(nd, 1), rem))
        } else if al_eq(k, sym("dot")) {
            xaf_has_internal_sym_loop(cons(xaf_item_node(al_at(nd, 2)), xaf_push_item_nodes(al_at(nd, 1), rem)))
        } else {
            xaf_has_internal_sym_loop(rem)
        }
    }
}

/// Check whether any item in a list references compiler-internal `__xa*` symbols.
pub fn xaf_items_have_internal_sym_p(items: Val) -> Val {
    xaf_has_internal_sym_loop(xaf_push_item_nodes(items, None))
}

/// Test whether any item in a list references a given symbol in evaluated position.
pub fn xaf_items_mention_sym(items: Val, target: Val) -> Val {
    if items.is_none() {
        None
    } else if al_truthy(&(xaf_mentions_sym(xaf_item_node(head(items)), target))) {
        true
    } else {
        xaf_items_mention_sym(tail(items), target)
    }
}

/// Check whether a node is an atom or simple quote that cannot have evaluation side effects.
pub fn xaf_pure_atom_p(nd: Val) -> Val {
    let k = al_at(nd, 0);
    if al_eq(k, sym("atom")) {
        true
    } else if al_eq(k, sym("quote")) {
        (al_at(nd, 1) == "'")
    } else if (al_eq(k, sym("list")) && (xaf_list_head_low(nd) == "quote")) {
        true
    } else {
        None
    }
}

/// Verify that all intermediate arguments in a nested call are pure atoms so unwrapping preserves evaluation order.
pub fn xaf_all_pure_atoms_p(items: Vec<Vec<Val>>) -> bool {
    xaf_all_p(items, (|it| {
        xaf_pure_atom_p(xaf_item_node(it))
    }))
}

/// Recognize pure constant literals (nil, t, numbers, strings, quoted atoms) safe to deduplicate in guards.
pub fn xaf_pure_literal_p(nd: Val) -> Val {
    let k = al_at(nd, 0);
    if al_eq(k, sym("atom")) {
        let raw = al_at(nd, 1);
        let low = al_at(nd, 2);
        if (low == "nil") {
            true
        } else {
            if (low == "t") {
                true
            } else {
                (if ((raw.len() > 0) && (al_at(raw, 0) == 34)) { true } else { xaf_atom_is_num_p(raw) })
            }
        }
    } else if al_eq(k, sym("quote")) {
        ((al_at(nd, 1) == "'") && al_eq(al_at(xaf_item_node(al_at(nd, 2)), 0), sym("atom")))
    } else if (al_eq(k, sym("list")) &&
        (xaf_list_head_low(nd) == "quote") &&
        (xaf_list_len(al_at(nd, 1)) == 2)) {
        al_eq(al_at(xaf_item_node(head(tail(al_at(nd, 1)))), 0), sym("atom"))
    } else {
        None
    }
}

/// Recursively compare two item lists for structural AST equality ignoring comments and spans.
pub fn xaf_node_struct_eq_list(xs: Val, ys: Val) -> Val {
    if (xs.is_none() && ys.is_none()) {
        true
    } else if (xs.is_none() || ys.is_none()) {
        None
    } else if al_truthy(&(xaf_node_struct_eq(xaf_item_node(head(xs)), xaf_item_node(head(ys))))) {
        xaf_node_struct_eq_list(tail(xs), tail(ys))
    } else {
        None
    }
}

/// Compare two CST nodes for canonical structural equality (using lowercased symbol keys and atom-kind parity).
pub fn xaf_node_struct_eq(a: Val, b: Val) -> Val {
    let ka = al_at(a, 0);
    let kb = al_at(b, 0);
    if (!(al_eq(ka, kb))) {
        None
    } else if al_eq(ka, sym("atom")) {
        (al_eq(xaf_is_sym_node(a), xaf_is_sym_node(b)) && (al_at(a, 2) == al_at(b, 2)))
    } else if al_eq(ka, sym("quote")) {
        if (al_at(a, 1) == al_at(b, 1)) {
            xaf_node_struct_eq(xaf_item_node(al_at(a, 2)), xaf_item_node(al_at(b, 2)))
        } else {
            None
        }
    } else if (al_eq(ka, sym("list")) || al_eq(ka, sym("vec"))) {
        xaf_node_struct_eq_list(al_at(a, 1), al_at(b, 1))
    } else if al_eq(ka, sym("dot")) {
        if al_truthy(&(xaf_node_struct_eq_list(al_at(a, 1), al_at(b, 1)))) {
            xaf_node_struct_eq(xaf_item_node(al_at(a, 2)), xaf_item_node(al_at(b, 2)))
        } else {
            None
        }
    } else {
        None
    }
}

/// Extract the bound variable name from either a plain `x` or typed `(x Type)` binding LHS.
pub fn xaf_bnd_lhs_sym(bnd_nd: Val) -> Val {
    if (al_eq(al_at(bnd_nd, 0), sym("list")) && (xaf_list_len(al_at(bnd_nd, 1)) == 2)) {
        let lhs = xaf_item_node(head(al_at(bnd_nd, 1)));
        if al_truthy(&(xaf_is_sym_node(lhs))) {
            al_at(lhs, 2)
        } else if (al_eq(al_at(lhs, 0), sym("list")) &&
            pairp(al_at(lhs, 1)) &&
            al_truthy(&(xaf_is_sym_node(xaf_item_node(head(al_at(lhs, 1))))))) {
            al_at(xaf_item_node(head(al_at(lhs, 1))), 2)
        } else {
            None
        }
    } else {
        None
    }
}

/// Extract the bound variable name only when the binding LHS is an untyped plain symbol.
pub fn xaf_bnd_plain_sym(bnd_nd: Val) -> Val {
    if (al_eq(al_at(bnd_nd, 0), sym("list")) && (xaf_list_len(al_at(bnd_nd, 1)) == 2)) {
        let lhs = xaf_item_node(head(al_at(bnd_nd, 1)));
        if al_truthy(&(xaf_is_sym_node(lhs))) {
            al_at(lhs, 2)
        } else {
            None
        }
    } else {
        None
    }
}

/// Return the RHS expression item of a two-element `(lhs rhs)` let-binding node.
pub fn xaf_bnd_rhs_item(bnd_nd: Val) -> Val {
    head(tail(al_at(bnd_nd, 1)))
}

/// Verify that a let-binding node is a well-formed 2-element list with a recognizable LHS symbol.
pub fn xaf_bnd_valid_p(bnd_nd: Val) -> Val {
    (
        al_eq(al_at(bnd_nd, 0), sym("list")) &&
        ((xaf_list_len(al_at(bnd_nd, 1)) == 2) && (!xaf_bnd_lhs_sym(bnd_nd).is_none()))
    )
}

/// Ensure every binding in a let/let* header is well-formed before attempting flattening.
pub fn xaf_all_bnds_valid_p(bitems: Vec<Vec<Val>>) -> bool {
    xaf_all_p(bitems, (|it| {
        xaf_bnd_valid_p(xaf_item_node(it))
    }))
}

/// Walk parallel `let` bindings checking that no RHS or typed-binder annotation mentions an earlier binder in the same header.
pub fn xaf_par_let_seq_safe_loop(bitems: Val, seen: Val, bound: Val) -> Val {
    if bitems.is_none() {
        true
    } else {
        let bnd = xaf_item_node(head(bitems));
        let nm = xaf_bnd_lhs_sym(bnd);
        let lhs = xaf_item_node(head(al_at(bnd, 1)));
        let lhs_tys = if (al_eq(al_at(lhs, 0), sym("list")) && pairp(al_at(lhs, 1))) {
            tail(al_at(lhs, 1))
        } else {
            None
        };
        let rhs = xaf_item_node(xaf_bnd_rhs_item(bnd));
        if (al_truthy(&(xaf_mentions_any(rhs, seen))) ||
            al_truthy(&(xaf_any_p(lhs_tys, (|it| {
                xaf_mentions_any(xaf_item_node(it), seen)
            })))) ||
            ((seen.len() > 0) &&
                (al_truthy(&(xaf_has_user_mac_call_p(rhs, bound))) ||
                    al_truthy(&(xaf_items_have_user_mac_call_p(lhs_tys, bound)))))) {
            None
        } else {
            xaf_par_let_seq_safe_loop(tail(bitems), (if nm.is_none() { seen } else { map_put(seen, nm, true) }), bound)
        }
    }
}

/// Decide whether a parallel `let` can be safely converted to sequential `let*` without changing scoping.
pub fn xaf_par_let_seq_safe_p(bitems: Val, bound: Val) -> Val {
    if (bitems.is_none() || tail(bitems).is_none()) {
        true
    } else {
        xaf_par_let_seq_safe_loop(bitems, HashMap::new(), bound)
    }
}

/// Distinguish effect capability markers (`!io`, `!fs`, `!ffi`, etc.) from linear/unique `!Type` annotations.
pub fn xaf_cap_sym_p(s: Val) -> Val {
    (
        (s == "!io") ||
        (
            (s == "!fs") ||
            (
                (s == "!fs-ro") ||
                (
                    (s == "!fs-rw") ||
                    (
                        (s == "!net") ||
                        (
                            (s == "!exec") ||
                            (
                                (s == "!actors") ||
                                ((s == "!jit") || ((s == "!try") || ((s == "!dyn") || ((s == "!ffi") || (s == "!pure")))))
                            )
                        )
                    )
                )
            )
        )
    )
}

/// Recognize built-in Alien type names and keywords so unresolved external types can be distinguished.
pub fn xaf_is_builtin_type_name_p(s: Val) -> Val {
    (
        (s == "any") ||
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
                                                                                (s == "bytes") ||
                                                                                (
                                                                                    (s == "chan") ||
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
                                                                                                                            (s == "record") ||
                                                                                                                            (
                                                                                                                                (s == "pid") ||
                                                                                                                                (
                                                                                                                                    (s == "pair") ||
                                                                                                                                    (
                                                                                                                                        (s == "list") ||
                                                                                                                                        (
                                                                                                                                            (s == "?") ||
                                                                                                                                            (
                                                                                                                                                (s == "or") ||
                                                                                                                                                (
                                                                                                                                                    (s == "tuple") ||
                                                                                                                                                    (
                                                                                                                                                        (s == "future") ||
                                                                                                                                                        (
                                                                                                                                                            (s == "fn") ||
                                                                                                                                                            (
                                                                                                                                                                (s == "function") ||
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
                                                                                                                                    )
                                                                                                                                )
                                                                                                                            )
                                                                                                                        )
                                                                                                                    )
                                                                                                                )
                                                                                                            )
                                                                                                        )
                                                                                                    )
                                                                                                )
                                                                                            )
                                                                                        )
                                                                                    )
                                                                                )
                                                                            )
                                                                        )
                                                                    )
                                                                )
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        )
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

/// Test whether a symbol string is a non-capability linear/unique `!Type` marker.
pub fn xaf_bang_type_sym_p(s: Val) -> Val {
    ((s.len() > 1) && ((al_at(s, 0) == 33) && (!al_truthy(&(xaf_cap_sym_p(s))))))
}

/// Push type-argument CST nodes onto the uniqueness-resolution worklist under the caller's scope.
pub fn xaf_push_type_items(items: Val, tmap: Val, tps: Val, top_p: Val, stk: Val) -> Val {
    if items.is_none() {
        stk
    } else {
        xaf_push_type_items(tail(items), tmap, tps, top_p, cons(vec![xaf_item_node(head(items)), tmap, tps, top_p], stk))
    }
}

/// Recognize nominal `struct`/`data` entries (0-arity or parameterized) in a scope type table.
pub fn xaf_nominal_entry_p(ent: Val) -> Val {
    (al_eq(ent, sym("nominal")) || al_eq(ent, sym("nominal-param")))
}

/// Recognize a singleton symbol literal type (`'ok` or `(quote ok)`).
pub fn xaf_is_singleton_type_p(nd: Val) -> Val {
    let k = al_at(nd, 0);
    if al_eq(k, sym("quote")) {
        (if (al_at(nd, 1) == "'") { xaf_is_sym_node(xaf_item_node(al_at(nd, 2))) } else { None })
    } else if al_eq(k, sym("list")) {
        let items = al_at(nd, 1);
        if pairp(items) {
            if pairp(tail(items)) {
                if tail(tail(items)).is_none() {
                    if (xaf_sym_low(xaf_item_node(head(items))) == "quote") {
                        xaf_is_sym_node(xaf_item_node(head(tail(items))))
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

/// Check whether any item in a union type arm list is a singleton symbol literal type.
pub fn xaf_items_have_singleton_type_p(items: Vec<Vec<Val>>) -> bool {
    xaf_any_p(items, (|it| {
        xaf_is_singleton_type_p(xaf_item_node(it))
    }))
}

/// Recognize built-in non-parameterized atomic base types valid as refinement bases.
pub fn xaf_is_atomic_base_type_p(s: Val) -> Val {
    (
        (s == "i64") ||
        (
            (s == "int") ||
            (
                (s == "fixnum") ||
                (
                    (s == "f64") ||
                    (
                        (s == "float") ||
                        (
                            (s == "num") ||
                            (
                                (s == "number") ||
                                (
                                    (s == "str") ||
                                    (
                                        (s == "string") ||
                                        (
                                            (s == "bool") ||
                                            (
                                                (s == "boolean") ||
                                                ((s == "sym") || ((s == "symbol") || ((s == "bytes") || ((s == "slice") || (s == "any")))))
                                            )
                                        )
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

/// Recognize built-in parameterized type constructor heads (used to reject non-predicate type arguments).
pub fn xaf_is_type_ctor_head_p(s: Val) -> Val {
    (
        (s == "?") ||
        (
            (s == "list") ||
            (
                (s == "vec") ||
                (
                    (s == "vector") ||
                    (
                        (s == "pvec") ||
                        (
                            (s == "map") ||
                            (
                                (s == "record") ||
                                (
                                    (s == "!record") ||
                                    (
                                        (s == "pair") ||
                                        (
                                            (s == "tuple") ||
                                            (
                                                (s == "future") ||
                                                (
                                                    (s == "fn") ||
                                                    (
                                                        (s == "function") ||
                                                        (
                                                            (s == "values") ||
                                                            (
                                                                (s == "pid") ||
                                                                (
                                                                    (s == "chan") ||
                                                                    (
                                                                        (s == "f64-vec") ||
                                                                        ((s == "i64-vec") || ((s == "f32-vec") || ((s == "i32-vec") || (s == "u8-vec"))))
                                                                    )
                                                                )
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        )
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

/// Reject parameterized type constructors, keywords, and parameterized user types as refinement bases.
pub fn xaf_is_refinement_base_sym_p(s: Val, tmap: Val) -> Val {
    if (!s.is_none()) {
        if (s.len() > 0) {
            if (!(al_at(s, 0) == 58)) {
                if (!(al_at(s, 0) == 33)) {
                    if (!(al_at(s, 0) == 38)) {
                        if (!((s == "or") ||
                                (s == "+") ||
                                (s == "-") ||
                                (s == "*") ||
                                al_truthy(&(xaf_is_type_ctor_head_p(s))) ||
                                (s == "quote") ||
                                (s == "quasiquote") ||
                                (s == "unquote") ||
                                (s == "unquote-splicing") ||
                                (s == "struct") ||
                                (s == "defstruct") ||
                                (s == "data") ||
                                (s == "type") ||
                                (s == "module") ||
                                (s == "import") ||
                                (s == "trait") ||
                                (s == "impl") ||
                                (s == "->") ||
                                (s == "nil") ||
                                (s == "t") ||
                                (s == "_"))) {
                            if ((!tmap.is_none()) && tmap.contains_key(s)) {
                                {
                                    let ent = tmap.get(s);
                                    if al_eq(ent, sym("nominal")) {
                                        true
                                    } else if al_eq(ent, sym("nominal-param")) {
                                        None
                                    } else {
                                        ((al_at(ent, 0)).len() == 0)
                                    }
                                }
                            } else {
                                true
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

/// Disambiguate a Wave-T12 refinement type `(Base b p1 p2 ...)`: length >= 3, allowed base symbol,
/// non-nil symbol binder, and all predicate elements are non-empty pair expressions; unknown imported
/// heads additionally require the binder to occur in the predicates and reject type-constructor arms.
pub fn xaf_is_refinement_type_p(nd: Val, tmap: Val) -> Val {
    if al_eq(al_at(nd, 0), sym("list")) {
        {
            let items = al_at(nd, 1);
            if pairp(items) {
                if pairp(tail(items)) {
                    if pairp(tail(tail(items))) {
                        {
                            let base = xaf_item_node(head(items));
                            let binder = xaf_item_node(head(tail(items)));
                            let preds = tail(tail(items));
                            if al_truthy(&(xaf_is_sym_node(base))) {
                                {
                                    let bs = al_at(base, 2);
                                    if al_truthy(&(xaf_is_refinement_base_sym_p(bs, tmap))) {
                                        if al_truthy(&(xaf_is_sym_node(binder))) {
                                            {
                                                let bnm = al_at(binder, 2);
                                                if (!(bnm == "nil")) {
                                                    if (!al_truthy(&(xaf_is_kw_sym_p(binder)))) {
                                                        if al_truthy(&(xaf_all_p(preds, (|it| {
                                                                let pnd = xaf_item_node(it);
                                                                (al_eq(al_at(pnd, 0), sym("list")) && pairp(al_at(pnd, 1)))
                                                            })))) {
                                                            al_or(
                                                                xaf_is_atomic_base_type_p(bs),
                                                                || if ((!tmap.is_none()) && tmap.contains_key(bs)) {
                                                                    true
                                                                } else {
                                                                    if al_truthy(&(xaf_items_mention_sym(preds, bnm))) {
                                                                        xaf_all_p(preds, (|it| {
                                                                            let ph = xaf_list_head_low(xaf_item_node(it));
                                                                            (ph.is_none() || (!al_truthy(&(xaf_is_type_ctor_head_p(ph)))))
                                                                        }))
                                                                    } else {
                                                                        None
                                                                    }
                                                                }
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

/// Check whether an untouched single-line CST node extends past the given column budget.
pub fn xaf_node_over_col_p(nd: Val, src: Val, limit: Val) -> Val {
    let st = xaf_node_start(nd);
    if (st >= 0) {
        if (!src.is_none()) {
            {
                let en = xaf_node_end(nd);
                let col = xaf_node_col(nd);
                let nl = bytes_find_byte(src, st, 10);
                (((nl < 0) || (nl >= en)) && (al_wrap((col + al_wrap((en - st)))) > limit))
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Return true when a parameterized type alias body can expose a type argument at top-level position.
pub fn xaf_type_alias_arg_top_p(ebody: Val, etps: Val, ntmap: Val) -> Val {
    if al_truthy(&(xaf_is_sym_node(ebody))) {
        etps.contains_key(al_at(ebody, 2))
    } else if (al_eq(al_at(ebody, 0), sym("list")) && pairp(al_at(ebody, 1))) {
        let hd = xaf_item_node(head(al_at(ebody, 1)));
        if (!al_truthy(&(xaf_is_sym_node(hd)))) {
            None
        } else {
            let hs = al_at(hd, 2);
            (
                (hs == "or") ||
                (
                    (!al_truthy(&(xaf_is_builtin_type_name_p(hs)))) &&
                    (!((!ntmap.is_none()) && al_truthy(&(xaf_nominal_entry_p(ntmap.get(hs))))))
                )
            )
        }
    } else {
        None
    }
}

/// True when a `!`-prefixed type argument names an effect variable declared by a header in this file
/// (`(struct (Router !e) ...)`) rather than a linear/unique `!Type` ownership marker.
pub fn xaf_evar_sym_p(s: Val, evars: Val) -> bool {
    ((!evars.is_none()) && evars.contains_key(s))
}

/// Search a type annotation AST (resolving local and module-scoped `(type ...)` aliases safely
/// with cycle/DAG memoization) for any linear/unique `!Type` ownership marker.
pub fn xaf_node_has_bang_type_loop(stk: Val, all_tmaps: Val, has_ext_imp: Val, evars: Val, seen: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let fr = head(stk);
        let rem = tail(stk);
        let nd = al_at(fr, 0);
        let tmap = al_at(fr, 1);
        let tps = al_at(fr, 2);
        let top_p = al_at(fr, 3);
        let k = al_at(nd, 0);
        if al_truthy(&(xaf_is_sym_node(nd))) {
            let s = al_at(nd, 2);
            if al_truthy(&(xaf_bang_type_sym_p(s))) {
                if al_truthy(&(xaf_evar_sym_p(s, evars))) {
                    xaf_node_has_bang_type_loop(rem, all_tmaps, has_ext_imp, evars, seen)
                } else {
                    true
                }
            } else if ((!tps.is_none()) && tps.contains_key(s)) {
                xaf_node_has_bang_type_loop(rem, all_tmaps, has_ext_imp, evars, seen)
            } else if ((!tmap.is_none()) && tmap.contains_key(s)) {
                let ent = tmap.get(s);
                if (al_truthy(&(xaf_nominal_entry_p(ent))) || ((al_at(ent, 0)).len() > 0)) {
                    xaf_node_has_bang_type_loop(rem, all_tmaps, has_ext_imp, evars, seen)
                } else {
                    let eowner = al_at(ent, 2);
                    let ckey = concat(eowner.len().to_string(), ":", eowner, ":", al_at(ent, 3));
                    if seen.contains_key(ckey) {
                        xaf_node_has_bang_type_loop(rem, all_tmaps, has_ext_imp, evars, seen)
                    } else {
                        let ntmap = (if all_tmaps.is_none() { tmap } else { al_map_get_or(all_tmaps, eowner, tmap) });
                        xaf_node_has_bang_type_loop(cons(vec![al_at(ent, 1), ntmap, al_at(ent, 0), top_p], rem), all_tmaps, has_ext_imp, evars, map_put(seen, ckey, true))
                    }
                }
            } else if (al_truthy(&(top_p)) &&
                al_truthy(&(has_ext_imp)) &&
                (!al_truthy(&(xaf_is_builtin_type_name_p(s))))) {
                true
            } else {
                xaf_node_has_bang_type_loop(rem, all_tmaps, has_ext_imp, evars, seen)
            }
        } else if al_eq(k, sym("list")) {
            let items = al_at(nd, 1);
            if items.is_none() {
                xaf_node_has_bang_type_loop(rem, all_tmaps, has_ext_imp, evars, seen)
            } else {
                let hd_nd = xaf_item_node(head(items));
                let args = tail(items);
                if (!al_truthy(&(xaf_is_sym_node(hd_nd)))) {
                    xaf_node_has_bang_type_loop(xaf_push_type_items(items, tmap, tps, None, rem), all_tmaps, has_ext_imp, evars, seen)
                } else {
                    let hs = al_at(hd_nd, 2);
                    if al_truthy(&(xaf_bang_type_sym_p(hs))) {
                        true
                    } else if ((hs == "struct") || (hs == "fn") || (hs == "function") || (hs == "quote")) {
                        xaf_node_has_bang_type_loop(rem, all_tmaps, has_ext_imp, evars, seen)
                    } else if al_truthy(&(xaf_is_refinement_type_p(nd, tmap))) {
                        xaf_node_has_bang_type_loop(cons(vec![hd_nd, tmap, tps, top_p], rem), all_tmaps, has_ext_imp, evars, seen)
                    } else if ((!((!tps.is_none()) && tps.contains_key(hs))) && (!tmap.is_none()) && tmap.contains_key(hs)) {
                        let ent = tmap.get(hs);
                        if al_truthy(&(xaf_nominal_entry_p(ent))) {
                            xaf_node_has_bang_type_loop(xaf_push_type_items(args, tmap, tps, None, rem), all_tmaps, has_ext_imp, evars, seen)
                        } else {
                            let etps = al_at(ent, 0);
                            let ebody = al_at(ent, 1);
                            let eowner = al_at(ent, 2);
                            let ntmap = (if all_tmaps.is_none() { tmap } else { al_map_get_or(all_tmaps, eowner, tmap) });
                            let arg_top = (if al_truthy(&(top_p)) { xaf_type_alias_arg_top_p(ebody, etps, ntmap) } else { None });
                            let rem1 = xaf_push_type_items(args, tmap, tps, arg_top, rem);
                            let ckey = concat(eowner.len().to_string(), ":", eowner, ":", al_at(ent, 3));
                            if seen.contains_key(ckey) {
                                xaf_node_has_bang_type_loop(rem1, all_tmaps, has_ext_imp, evars, seen)
                            } else {
                                xaf_node_has_bang_type_loop(cons(vec![ebody, ntmap, etps, top_p], rem1), all_tmaps, has_ext_imp, evars, map_put(seen, ckey, true))
                            }
                        }
                    } else if (al_truthy(&(top_p)) &&
                        al_truthy(&(has_ext_imp)) &&
                        (!((!tps.is_none()) && tps.contains_key(hs))) &&
                        (!al_truthy(&(xaf_is_builtin_type_name_p(hs))))) {
                        true
                    } else {
                        xaf_node_has_bang_type_loop(xaf_push_type_items(args, tmap, tps, (if (hs == "or") { top_p } else { None }), rem), all_tmaps, has_ext_imp, evars, seen)
                    }
                }
            }
        } else {
            xaf_node_has_bang_type_loop(rem, all_tmaps, has_ext_imp, evars, seen)
        }
    }
}

/// Walk the CST list spines to find uniqueness annotations or imports without a work cell per token.
// local
fn xaf_items_have_uq_or_imp_loop(items: Vec<Vec<Val>>, stack: Vec<Vec<Vec<Val>>>) -> bool {
    if items.is_none() {
        (if pairp(stack) { xaf_items_have_uq_or_imp_loop(head(stack), tail(stack)) } else { None })
    } else {
        let nd = xaf_item_node(head(items));
        let rest = tail(items);
        let kind = al_at(nd, 0);
        if al_eq(kind, sym("list")) {
            let children = al_at(nd, 1);
            if children.is_none() {
                xaf_items_have_uq_or_imp_loop(rest, stack)
            } else if (xaf_sym_low(xaf_item_node(head(children))) == "import") {
                true
            } else {
                xaf_items_have_uq_or_imp_loop(children, (if rest.is_none() { stack } else { cons(rest, stack) }))
            }
        } else if (al_eq(kind, sym("atom")) &&
            al_truthy(&(al_at(nd, 6))) &&
            al_truthy(&({
                let name = al_at(nd, 2);
                ((name.len() > 1) && ((al_at(name, 0) == 33) && (!al_truthy(&(xaf_cap_sym_p(name))))))
            }))) {
            true
        } else {
            xaf_items_have_uq_or_imp_loop(rest, stack)
        }
    }
}

/// Check whether a typed binding or parameter carries (directly or via `(type ...)` aliases) a unique `!Type` annotation.
pub fn xaf_lhs_is_uniq_p(lhs_nd: Val, bmap: Val) -> Val {
    if al_eq(al_at(lhs_nd, 0), sym("list")) {
        if pairp(al_at(lhs_nd, 1)) {
            if pairp(tail(al_at(lhs_nd, 1))) {
                {
                    let tmap = (if bmap.is_none() { None } else { bmap.get("__xaf_types__") });
                    let all_tmaps = (if bmap.is_none() { None } else { bmap.get("__xaf_mtypes__") });
                    let fn_tps = (if bmap.is_none() { None } else { bmap.get("__xaf_fn_tparams__") });
                    let evars = (if bmap.is_none() { None } else { bmap.get("__xaf_evars__") });
                    let has_ext = ((!bmap.is_none()) && (!((al_map_get_or(bmap, sym("__xaf_ext_imp__"), None)).is_none())));
                    xaf_node_has_bang_type_loop(vec![vec![xaf_item_node(head(tail(al_at(lhs_nd, 1)))), tmap, fn_tps, true]], all_tmaps, has_ext, evars, HashMap::new())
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

/// Record function/lambda/bind parameter names (tagging unique `!Type` and Wave-T18 `&` borrow params like unique ones,
/// so no `->>` fold threads through them, and skipping `&rest`) in the lexical scope map.
pub fn xaf_bind_params_map(pitems: Val, bmap: Val) -> Val {
    if pitems.is_none() {
        bmap
    } else {
        let pn = xaf_item_node(head(pitems));
        if al_truthy(&(xaf_is_sym_node(pn))) {
            let s = al_at(pn, 2);
            xaf_bind_params_map(tail(pitems), (if (s == "&rest") { bmap } else { map_put(bmap, s, true) }))
        } else if (al_eq(al_at(pn, 0), sym("list")) &&
            pairp(al_at(pn, 1)) &&
            al_truthy(&(xaf_is_sym_node(xaf_item_node(head(al_at(pn, 1))))))) {
            let nm = al_at(xaf_item_node(head(al_at(pn, 1))), 2);
            if (nm == "&rest") {
                xaf_bind_params_map(tail(pitems), bmap)
            } else {
                let tag = if (al_truthy(&(xaf_lhs_is_uniq_p(pn, bmap))) || al_truthy(&(xaf_t18c_bor_param_p(pn)))) {
                    sym("uniq")
                } else {
                    true
                };
                xaf_bind_params_map(tail(pitems), map_put(bmap, nm, tag))
            }
        } else {
            xaf_bind_params_map(tail(pitems), bmap)
        }
    }
}

/// Record let-binding LHS names (tagging unique `!Type` bindings) in the lexical scope map.
pub fn xaf_bind_let_bnds_map(bitems: Val, bmap: Val) -> Val {
    if bitems.is_none() {
        bmap
    } else {
        let bnd = xaf_item_node(head(bitems));
        let nm = xaf_bnd_lhs_sym(bnd);
        if nm.is_none() {
            xaf_bind_let_bnds_map(tail(bitems), bmap)
        } else {
            let lhs_nd = xaf_item_node(head(al_at(bnd, 1)));
            let tag = (if al_truthy(&(xaf_lhs_is_uniq_p(lhs_nd, bmap))) { sym("uniq") } else { true });
            xaf_bind_let_bnds_map(tail(bitems), map_put(bmap, nm, tag))
        }
    }
}

/// Record let-binding LHS names as shadowed in the lexical scope map.
pub fn xaf_bind_bnds_map(bitems: Val, bmap: Val) -> Val {
    if bitems.is_none() {
        bmap
    } else {
        let nm = xaf_bnd_lhs_sym(xaf_item_node(head(bitems)));
        xaf_bind_bnds_map(tail(bitems), (if nm.is_none() { bmap } else { map_put(bmap, nm, true) }))
    }
}

/// Filter blank-line entries out of trivia lists, retaining only actual comment entries.
pub fn xaf_strip_blank_triv(triv: Val, acc: Val) -> Val {
    if triv.is_none() {
        reverse(acc)
    } else if al_eq(head(head(triv)), sym("cmt")) {
        xaf_strip_blank_triv(tail(triv), cons(head(triv), acc))
    } else {
        xaf_strip_blank_triv(tail(triv), acc)
    }
}

/// Attach relocated comments to the front of a CST item's leading trivia so comments survive rewrites.
pub fn xaf_prepend_triv_to_item(extra: Val, it: Val) -> Val {
    if extra.is_none() {
        it
    } else {
        xaf_mk_item(xaf_append(extra, xaf_item_triv(it)), xaf_item_node(it), xaf_item_eol(it))
    }
}

/// Collect both leading and EOL comments from an absorbed wrapper item for lossless relocation.
pub fn xaf_item_extra_cmts(it: Val) -> Val {
    let lead = xaf_strip_blank_triv(xaf_item_triv(it), None);
    let eol = xaf_item_eol(it);
    if (eol.len() > 0) {
        xaf_append(lead, vec![cons(sym("cmt"), eol)])
    } else {
        lead
    }
}

/// Create a synthetic symbol CST item with no trivia for newly synthesized form heads.
pub fn xaf_mk_sym_item(name: Val) -> Val {
    xaf_mk_item(None, vec![sym("atom"), name, string_downcase(name), -1, -1, -1, true], "")
}

/// Create a synthetic list CST node (start=-1) that will be formatted by the emitter.
pub fn xaf_mk_list_node(items: Val, trail: Val) -> Val {
    vec![sym("list"), items, trail, -1, -1, -1]
}

/// Create a synthetic type-position singleton `(or ...)` list node tagged for 88-column layout.
pub fn xaf_mk_type_or_node(items: Val, trail: Val) -> Val {
    vec![sym("list"), items, trail, -1, -1, -1, sym("type-or")]
}

/// Split a non-empty list into its leading prefix elements and its final element.
pub fn xaf_split_last_loop<A>(xs: Vec<A>, acc: Vec<A>) -> Val {
    if tail(xs).is_none() {
        (reverse(acc), head(xs))
    } else {
        xaf_split_last_loop(tail(xs), cons(head(xs), acc))
    }
}

/// Check whether a CST item carries any leading or end-of-line comments.
pub fn xaf_item_has_cmts_p(it: Vec<Val>) -> bool {
    ((!((xaf_strip_blank_triv(xaf_item_triv(it), None)).is_none())) || (xaf_item_eol(it).len() > 0))
}

/// Check whether any item in a list carries comments that would be lost or reordered by a rewrite.
pub fn xaf_items_have_cmts_p(items: Vec<Vec<Val>>) -> bool {
    xaf_any_p(items, xaf_item_has_cmts_p)
}

/// Match call (fn a1 ... ak target) or nested pure-arg (fn1 a... (fn2 b... target))
/// where target does not occur in intermediate args and comments will not be dropped/reordered.
/// Returns (values t step-pairs-list) in execution order, or (values nil nil).
pub fn xaf_match_thread_step(nd: Val, target: Val, allow_unwrap: Val, bound: Val) -> Val {
    if ((!(al_eq(al_at(nd, 0), sym("list")))) ||
        (!((xaf_strip_blank_triv(al_at(nd, 2), None)).is_none()))) {
        (None, None)
    } else {
        let items = al_at(nd, 1);
        if (items.is_none() || tail(items).is_none()) {
            (None, None)
        } else {
            let hd_it = head(items);
            let hd_nd = xaf_item_node(hd_it);
            let hn = xaf_sym_low(hd_nd);
            if (hn.is_none() ||
                (hn == target) ||
                al_truthy(&(xaf_thread_bad_head_p(hn))) ||
                al_truthy(&(xaf_is_user_mac_p(hn, bound))) ||
                al_truthy(&(xaf_has_kw_arg_p(tail(items)))) ||
                al_truthy(&(xaf_item_has_cmts_p(hd_it)))) {
                (None, None)
            } else {
                let (mid, last_it) = xaf_split_last_loop(tail(items), None);
                let last_nd = xaf_item_node(last_it);
                if (al_truthy(&(xaf_items_mention_sym(mid, target))) ||
                    al_truthy(&(xaf_items_have_user_mac_call_p(mid, bound))) ||
                    al_truthy(&(xaf_item_has_cmts_p(last_it)))) {
                    (None, None)
                } else if (al_truthy(&(xaf_is_sym_node(last_nd))) && (al_at(last_nd, 2) == target)) {
                    let step_nd = if mid.is_none() {
                        hd_nd
                    } else {
                        xaf_mk_list_node(cons(xaf_mk_item(None, hd_nd, ""), mid), None)
                    };
                    (true, vec![cons(None, step_nd)])
                } else if (al_truthy(&(allow_unwrap)) &&
                    (!(hn == "f64-vec-axpy")) &&
                    al_eq(al_at(last_nd, 0), sym("list")) &&
                    al_truthy(&(xaf_all_pure_atoms_p(mid))) &&
                    (!al_truthy(&(xaf_items_have_cmts_p(mid))))) {
                    let (ok, inner_pairs) = xaf_match_thread_step(last_nd, target, allow_unwrap, bound);
                    if ok.is_none() {
                        (None, None)
                    } else {
                        let step_nd = if mid.is_none() {
                            hd_nd
                        } else {
                            xaf_mk_list_node(cons(xaf_mk_item(None, hd_nd, ""), mid), None)
                        };
                        (true, xaf_append(inner_pairs, vec![cons(None, step_nd)]))
                    }
                } else {
                    (None, None)
                }
            }
        }
    }
}

/// Convert matched thread-step nodes into CST items, attaching absorbed leading and EOL comments.
pub fn xaf_pairs_to_step_items(pairs: Val, lead_cmts: Val, tail_eol: Val, firstp: Val, acc: Val) -> Val {
    if pairs.is_none() {
        reverse(acc)
    } else {
        let p = head(pairs);
        let extra = head(p);
        let nd = tail(p);
        let triv = (if al_truthy(&(firstp)) { xaf_append(lead_cmts, extra) } else { extra });
        let eol = (if tail(pairs).is_none() { tail_eol } else { "" });
        let it = xaf_mk_item(triv, nd, eol);
        xaf_pairs_to_step_items(tail(pairs), lead_cmts, tail_eol, None, cons(it, acc))
    }
}

/// Walk bindings backwards from body to find longest sound thread-last suffix.
/// rbitems: reversed list of binding items (b_N, b_{N-1}, ...)
/// cur-step-items: accumulated step items (in forward order)
/// absorbed: number of bindings absorbed so far
/// Returns (values prefix-bitems-rev init-item steps-items absorbed-cnt)
pub fn xaf_thread_suffix_loop(rbitems: Val, cur_var: Val, cur_step_items: Val, absorbed: Val, allow_unwrap: Val, bound: Val) -> Val {
    if rbitems.is_none() {
        (None, None, cur_step_items, absorbed)
    } else {
        let bi = head(rbitems);
        let bnd = xaf_item_node(bi);
        let vnm = xaf_bnd_plain_sym(bnd);
        if (vnm.is_none() || (!(vnm == cur_var))) {
            (rbitems, None, cur_step_items, absorbed)
        } else {
            let lhs_it = head(al_at(bnd, 1));
            let rhs_it = xaf_bnd_rhs_item(bnd);
            let rhs_nd = xaf_item_node(rhs_it);
            let rem_rb = tail(rbitems);
            let b_pre = xaf_append(xaf_strip_blank_triv(xaf_item_triv(bi), None), xaf_item_extra_cmts(lhs_it));
            let b_post = xaf_append(xaf_strip_blank_triv(al_at(bnd, 2), None), (if (xaf_item_eol(bi).len() > 0) { vec![cons(sym("cmt"), xaf_item_eol(bi))] } else { None }));
            let steps_post = if (pairp(cur_step_items) && (!b_post.is_none())) {
                cons(xaf_prepend_triv_to_item(b_post, head(cur_step_items)), tail(cur_step_items))
            } else {
                cur_step_items
            };
            if rem_rb.is_none() {
                (None, xaf_prepend_triv_to_item(b_pre, rhs_it), steps_post, al_wrap((absorbed + 1)))
            } else {
                let prev_bnd = xaf_item_node(head(rem_rb));
                let prev_var = xaf_bnd_plain_sym(prev_bnd);
                if prev_var.is_none() {
                    (rem_rb, xaf_prepend_triv_to_item(b_pre, rhs_it), steps_post, al_wrap((absorbed + 1)))
                } else {
                    let (ok, st_pairs) = xaf_match_thread_step(rhs_nd, prev_var, allow_unwrap, bound);
                    if (ok.is_none() ||
                        ((!(prev_var == cur_var)) &&
                            (al_truthy(&(xaf_items_mention_sym(steps_post, prev_var))) ||
                                al_truthy(&(xaf_items_have_user_mac_call_p(steps_post, bound)))))) {
                        (rem_rb, xaf_prepend_triv_to_item(b_pre, rhs_it), steps_post, al_wrap((absorbed + 1)))
                    } else {
                        let lead = xaf_append(b_pre, xaf_strip_blank_triv(xaf_item_triv(rhs_it), None));
                        let new_its = xaf_pairs_to_step_items(st_pairs, lead, xaf_item_eol(rhs_it), true, None);
                        xaf_thread_suffix_loop(rem_rb, prev_var, xaf_append(new_its, steps_post), al_wrap((absorbed + 1)), allow_unwrap, bound)
                    }
                }
            }
        }
    }
}

/// Return the peelable leaf symbol key if an initial call peels safely to a non-unique symbol
/// without reordering side effects, borrows, or comments; otherwise nil.
pub fn xaf_peel_leaf_safe_sym(nd: Val, bound: Val) -> Val {
    if al_truthy(&(xaf_is_sym_node(nd))) {
        let s = al_at(nd, 2);
        if al_eq(bound.get(s), sym("uniq")) {
            None
        } else {
            s
        }
    } else if (al_eq(al_at(nd, 0), sym("list")) &&
        (xaf_strip_blank_triv(al_at(nd, 2), None)).is_none() &&
        pairp(al_at(nd, 1)) &&
        pairp(tail(al_at(nd, 1)))) {
        let items = al_at(nd, 1);
        let hd_it = head(items);
        let hn = xaf_sym_low(xaf_item_node(hd_it));
        if (hn.is_none() ||
            (hn == "f64-vec-axpy") ||
            al_truthy(&(xaf_thread_bad_head_p(hn))) ||
            al_truthy(&(xaf_is_user_mac_p(hn, bound))) ||
            al_truthy(&(xaf_has_kw_arg_p(tail(items)))) ||
            al_truthy(&(xaf_item_has_cmts_p(hd_it)))) {
            None
        } else {
            let (mid, last_it) = xaf_split_last_loop(tail(items), None);
            if (al_truthy(&(xaf_all_pure_atoms_p(mid))) &&
                (!al_truthy(&(xaf_items_have_cmts_p(mid)))) &&
                (!al_truthy(&(xaf_item_has_cmts_p(last_it))))) {
                let leaf = xaf_peel_leaf_safe_sym(xaf_item_node(last_it), bound);
                if ((!leaf.is_none()) && (!(al_truthy(&(xaf_items_mention_sym(mid, leaf)))))) {
                    leaf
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

/// Optionally peel init-item = (fn a1 ... ak init0) -> init0 + (fn a1 ... ak)
/// recursively while evaluation order, borrow/consume order, comment order, and !T uniqueness are preserved.
pub fn xaf_maybe_peel_init(init_it: Val, steps: Val, bound: Val, allow_nested: Val) -> Val {
    let nd = xaf_item_node(init_it);
    if ((!(al_eq(al_at(nd, 0), sym("list")))) ||
        (!((xaf_strip_blank_triv(al_at(nd, 2), None)).is_none()))) {
        (init_it, steps)
    } else {
        let items = al_at(nd, 1);
        if (items.is_none() || tail(items).is_none()) {
            (init_it, steps)
        } else {
            let hd_it = head(items);
            let hd_nd = xaf_item_node(hd_it);
            let hn = xaf_sym_low(hd_nd);
            if (hn.is_none() ||
                (hn == "f64-vec-axpy") ||
                al_truthy(&(xaf_thread_bad_head_p(hn))) ||
                al_truthy(&(xaf_is_user_mac_p(hn, bound))) ||
                al_truthy(&(xaf_has_kw_arg_p(tail(items)))) ||
                al_truthy(&(xaf_item_has_cmts_p(hd_it)))) {
                (init_it, steps)
            } else {
                let (mid, last_it) = xaf_split_last_loop(tail(items), None);
                let last_nd = xaf_item_node(last_it);
                let ok_sym = if al_truthy(&(xaf_is_sym_node(last_nd))) {
                    (
                        (!(al_eq(bound.get(al_at(last_nd, 2)), sym("uniq")))) &&
                        (
                            (!(al_truthy(&(xaf_items_mention_sym(mid, al_at(last_nd, 2)))))) &&
                            (!(al_truthy(&(xaf_items_have_user_mac_call_p(mid, bound)))))
                        )
                    )
                } else {
                    None
                };
                let nest_leaf = if (al_truthy(&(allow_nested)) &&
                        al_eq(al_at(last_nd, 0), sym("list")) &&
                        al_truthy(&(xaf_all_pure_atoms_p(mid)))) {
                    xaf_peel_leaf_safe_sym(last_nd, bound)
                } else {
                    None
                };
                let ok_nest = ((!nest_leaf.is_none()) && (!(al_truthy(&(xaf_items_mention_sym(mid, nest_leaf))))));
                if ((al_truthy(&(ok_sym)) || al_truthy(&(ok_nest))) &&
                    (!al_truthy(&(xaf_item_has_cmts_p(last_it)))) &&
                    (!al_truthy(&(xaf_items_have_cmts_p(mid))))) {
                    let init_cmts = xaf_strip_blank_triv(xaf_item_triv(init_it), None);
                    let st_nd = if mid.is_none() {
                        hd_nd
                    } else {
                        xaf_mk_list_node(cons(xaf_mk_item(None, hd_nd, ""), mid), None)
                    };
                    let st_it = xaf_mk_item(None, st_nd, xaf_item_eol(init_it));
                    let new_init = xaf_mk_item(init_cmts, last_nd, "");
                    xaf_maybe_peel_init(new_init, cons(st_it, steps), bound, allow_nested)
                } else {
                    (init_it, steps)
                }
            }
        }
    }
}

/// Match body against last-var: either a normal call (fn ... last-var) OR an existing (->> init s1 ...)
/// where init is last-var (or matches last-var) and last-var does not occur in s1...
pub fn xaf_match_thread_body(body_it: Val, last_var: Val, allow_unwrap: Val, bound: Val) -> Val {
    let bnd = xaf_item_node(body_it);
    if ((xaf_list_head_low(bnd) == "->>") &&
        pairp(tail(al_at(bnd, 1))) &&
        (!(al_truthy(&(xaf_item_has_cmts_p(head(al_at(bnd, 1)))))))) {
        let args = tail(al_at(bnd, 1));
        let init_it = head(args);
        let init_nd = xaf_item_node(init_it);
        let steps = tail(args);
        let blead = xaf_strip_blank_triv(xaf_item_triv(body_it), None);
        let beol = if (xaf_item_eol(body_it).len() > 0) {
            vec![cons(sym("cmt"), xaf_item_eol(body_it))]
        } else {
            None
        };
        let btr = xaf_append(xaf_strip_blank_triv(al_at(bnd, 2), None), beol);
        if (al_truthy(&(xaf_items_mention_sym(steps, last_var))) ||
            al_truthy(&(xaf_items_have_user_mac_call_p(steps, bound)))) {
            (None, None, None)
        } else if (al_truthy(&(xaf_is_sym_node(init_nd))) && (al_at(init_nd, 2) == last_var) && pairp(steps)) {
            let icmts = xaf_append(blead, xaf_item_extra_cmts(init_it));
            let steps2 = cons(xaf_prepend_triv_to_item(icmts, head(steps)), tail(steps));
            (true, steps2, btr)
        } else {
            let (ok, bpairs) = xaf_match_thread_step(init_nd, last_var, allow_unwrap, bound);
            if ok.is_none() {
                (None, None, None)
            } else {
                let ilead = xaf_append(blead, xaf_strip_blank_triv(xaf_item_triv(init_it), None));
                let psteps = xaf_pairs_to_step_items(bpairs, ilead, xaf_item_eol(init_it), true, None);
                (true, xaf_append(psteps, steps), btr)
            }
        }
    } else {
        let (ok, bpairs) = xaf_match_thread_step(bnd, last_var, allow_unwrap, bound);
        if ok.is_none() {
            (None, None, None)
        } else {
            let blead = xaf_strip_blank_triv(xaf_item_triv(body_it), None);
            let first_steps = xaf_pairs_to_step_items(bpairs, blead, xaf_item_eol(body_it), true, None);
            (true, first_steps, None)
        }
    }
}

/// Try turning suffix of (let* bnds-it body-it) into (->> ...)
/// Requires >= 2 chained bindings (i.e. >= 3 expressions) so trivial 1-let stays readable.
pub fn xaf_try_thread_letstar(hd_it: Val, bnds_it: Val, body_it: Val, trail: Val, bound: Val) -> Val {
    if bound.contains_key("->>") {
        (None, None)
    } else {
        let bnds_nd = xaf_item_node(bnds_it);
        let bitems = al_at(bnds_nd, 1);
        let allow_unwrap = bound.get("__xaf_uq_file__").is_none();
        if (bitems.is_none() || tail(bitems).is_none()) {
            (None, None)
        } else {
            let rbitems = reverse(bitems);
            let last_bnd = xaf_item_node(head(rbitems));
            let last_var = xaf_bnd_plain_sym(last_bnd);
            if last_var.is_none() {
                (None, None)
            } else {
                let (ok, first_steps0, btrail) = xaf_match_thread_body(body_it, last_var, allow_unwrap, bound);
                if ok.is_none() {
                    (None, None)
                } else {
                    let b_after = xaf_append(xaf_strip_blank_triv(al_at(bnds_nd, 2), None), if (xaf_item_eol(bnds_it).len() > 0) {
                        vec![cons(sym("cmt"), xaf_item_eol(bnds_it))]
                    } else {
                        None
                    });
                    let first_steps = if (pairp(first_steps0) && (!b_after.is_none())) {
                        cons(xaf_prepend_triv_to_item(b_after, head(first_steps0)), tail(first_steps0))
                    } else {
                        first_steps0
                    };
                    let (rem_rb, init_it, steps, absorbed) = xaf_thread_suffix_loop(rbitems, last_var, first_steps, 0, allow_unwrap, bound);
                    if (absorbed < 2) {
                        (None, None)
                    } else {
                        let hd_cmts = xaf_append(xaf_item_extra_cmts(hd_it), xaf_strip_blank_triv(xaf_item_triv(bnds_it), None));
                        let pfx = reverse(rem_rb);
                        let init_bound = xaf_bind_let_bnds_map(pfx, bound);
                        if (init_bound.contains_key("->>") ||
                            ((!pfx.is_none()) && (!tail(pfx).is_none()) && bound.contains_key("let*"))) {
                            (None, None)
                        } else {
                            let (init2, steps2) = xaf_maybe_peel_init(init_it, steps, init_bound, allow_unwrap);
                            let init3 = if (pfx.is_none() && (!hd_cmts.is_none())) {
                                xaf_prepend_triv_to_item(hd_cmts, init2)
                            } else {
                                init2
                            };
                            let th_nd = xaf_mk_list_node(cons(xaf_mk_sym_item("->>"), cons(init3, steps2)), xaf_append(btrail, trail));
                            if pfx.is_none() {
                                (true, th_nd)
                            } else {
                                let hd_sym = (if tail(pfx).is_none() { "let" } else { "let*" });
                                let pfx2 = if hd_cmts.is_none() {
                                    pfx
                                } else {
                                    cons(xaf_prepend_triv_to_item(hd_cmts, head(pfx)), tail(pfx))
                                };
                                (true, xaf_mk_list_node(vec![
                                    xaf_mk_sym_item(hd_sym),
                                    xaf_mk_item(None, xaf_mk_list_node(pfx2, None), ""),
                                    xaf_mk_item(None, th_nd, "")
                                ], None))
                            }
                        }
                    }
                }
            }
        }
    }
}

/// Push CST item child nodes at `depth` onto the explicit depth-check worklist.
// local
fn xaf_depth_push_items(items: Vec<Vec<Val>>, depth: i64, stk: Vec<(Val, Val)>) -> Vec<(Val, Val)> {
    if items.is_none() {
        stk
    } else {
        xaf_depth_push_items(tail(items), depth, cons(cons(xaf_item_node(head(items)), depth), stk))
    }
}

/// Explicit-stack O(1)-call-stack check returning true when any CST list, vec, dot, or quote nests deeper than `limit`.
// local
fn xaf_depth_gt_loop(stk: Vec<(Val, Val)>, limit: i64) -> bool {
    if stk.is_none() {
        None
    } else {
        let fr = head(stk);
        let nd = head(fr);
        let d = tail(fr);
        let rem = tail(stk);
        let k = al_at(nd, 0);
        if (d > limit) {
            true
        } else if (al_eq(k, sym("list")) || al_eq(k, sym("vec"))) {
            xaf_depth_gt_loop(xaf_depth_push_items(al_at(nd, 1), al_wrap((d + 1)), rem), limit)
        } else if al_eq(k, sym("dot")) {
            xaf_depth_gt_loop(cons(
                cons(xaf_item_node(al_at(nd, 2)), al_wrap((d + 1))),
                xaf_depth_push_items(al_at(nd, 1), al_wrap((d + 1)), rem)
            ), limit)
        } else if al_eq(k, sym("quote")) {
            xaf_depth_gt_loop(cons(cons(xaf_item_node(al_at(nd, 2)), al_wrap((d + 1))), rem), limit)
        } else {
            xaf_depth_gt_loop(rem, limit)
        }
    }
}

/// Return true when CST node `nd` exceeds safe recursive transform depth `limit` without using call-stack frames.
pub fn xaf_node_depth_gt_p(nd: Vec<Val>, limit: i64) -> bool {
    xaf_depth_gt_loop(vec![cons(nd, 0)], limit)
}

/// Transform A: Flatten nested (let ...) / (let* ...) into a single (let* ...) in O(N) time.
/// Accumulates merged bindings in reverse (`racc-bnds`) and preserves every comment in exact source order.
pub fn xaf_flatten_let_loop(cur_nd: Val, racc_bnds: Val, acc_trail: Val, any_merged: Val, bound: Val) -> Val {
    let items = al_at(cur_nd, 1);
    let body = tail(tail(items));
    if (any_merged.is_none() &&
        (body.is_none() ||
            (!tail(body).is_none()) ||
            al_truthy(&({
                let b0_hn = xaf_list_head_low(xaf_item_node(head(body)));
                (!((b0_hn == "let") || (b0_hn == "let*")))
            })))) {
        (None, cur_nd)
    } else {
        let hd_it = head(items);
        let hn = xaf_sym_low(xaf_item_node(hd_it));
        let bnds_it = head(tail(items));
        let bnds_nd = xaf_item_node(bnds_it);
        let cur_trail = xaf_strip_blank_triv(al_at(cur_nd, 2), None);
        if ((!(al_eq(al_at(bnds_nd, 0), sym("list")))) ||
            body.is_none() ||
            (!(al_truthy(&(xaf_all_bnds_valid_p(al_at(bnds_nd, 1))))))) {
            (None, cur_nd)
        } else {
            let bitems = al_at(bnds_nd, 1);
            let is_let = (hn == "let");
            let seq_ok = (if al_truthy(&(is_let)) { xaf_par_let_seq_safe_p(bitems, bound) } else { true });
            if (any_merged.is_none() && (!al_truthy(&(seq_ok)))) {
                (None, cur_nd)
            } else {
                let pre_bnds = xaf_append(xaf_item_extra_cmts(hd_it), xaf_strip_blank_triv(xaf_item_triv(bnds_it), None));
                let bitems2 = if (pairp(bitems) && (!pre_bnds.is_none())) {
                    cons(xaf_prepend_triv_to_item(pre_bnds, head(bitems)), tail(bitems))
                } else {
                    bitems
                };
                let nacc = xaf_rev_append(bitems2, racc_bnds);
                let after_bnds0 = xaf_append((if bitems.is_none() { pre_bnds } else { None }), xaf_strip_blank_triv(al_at(bnds_nd, 2), None));
                let after_bnds = if (xaf_item_eol(bnds_it).len() > 0) {
                    xaf_append(after_bnds0, vec![cons(sym("cmt"), xaf_item_eol(bnds_it))])
                } else {
                    after_bnds0
                };
                let ntrail = xaf_append(cur_trail, acc_trail);
                if tail(body).is_none() {
                    let b0_it = head(body);
                    let b0_nd = xaf_item_node(b0_it);
                    let b0_hn = xaf_list_head_low(b0_nd);
                    if (((b0_hn == "let") || (b0_hn == "let*")) &&
                        (xaf_list_len(al_at(b0_nd, 1)) >= 3) &&
                        al_truthy(&({
                            let ib = xaf_item_node(head(tail(al_at(b0_nd, 1))));
                            if al_eq(al_at(ib, 0), sym("list")) {
                                if al_truthy(&(xaf_all_bnds_valid_p(al_at(ib, 1)))) {
                                    (if (b0_hn == "let*") { true } else { xaf_par_let_seq_safe_p(al_at(ib, 1), bound) })
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        }))) {
                        let b0_lead = xaf_append(after_bnds, xaf_strip_blank_triv(xaf_item_triv(b0_it), None));
                        let b0_eol = if (xaf_item_eol(b0_it).len() > 0) {
                            vec![cons(sym("cmt"), xaf_item_eol(b0_it))]
                        } else {
                            None
                        };
                        let iitems = al_at(b0_nd, 1);
                        let ihd_it = xaf_prepend_triv_to_item(b0_lead, head(iitems));
                        let next_nd = xaf_mk_list_node(cons(ihd_it, tail(iitems)), al_at(b0_nd, 2));
                        xaf_flatten_let_loop(next_nd, nacc, xaf_append(b0_eol, ntrail), true, bound)
                    } else if al_truthy(&(any_merged)) {
                        let body2 = if after_bnds.is_none() {
                            body
                        } else {
                            cons(xaf_prepend_triv_to_item(after_bnds, head(body)), tail(body))
                        };
                        (true, xaf_mk_list_node(cons(
                            xaf_mk_sym_item("let*"),
                            cons(xaf_mk_item(None, xaf_mk_list_node(reverse(nacc), None), ""), body2)
                        ), ntrail))
                    } else {
                        (None, cur_nd)
                    }
                } else if al_truthy(&(any_merged)) {
                    let body2 = if after_bnds.is_none() {
                        body
                    } else {
                        cons(xaf_prepend_triv_to_item(after_bnds, head(body)), tail(body))
                    };
                    (true, xaf_mk_list_node(cons(
                        xaf_mk_sym_item("let*"),
                        cons(xaf_mk_item(None, xaf_mk_list_node(reverse(nacc), None), ""), body2)
                    ), ntrail))
                } else {
                    (None, cur_nd)
                }
            }
        }
    }
}

/// Transform C: Nested else-if chains -> (cond ...)
/// Reject `t`/`else`/`otherwise` as `if` tests when building `cond` so default clauses aren't misread.
pub fn xaf_cond_test_safe_p(tst_nd: Val) -> Val {
    let low = xaf_sym_low(tst_nd);
    (!((low == "t") || (low == "else") || (low == "otherwise")))
}

/// Flatten a right-nested chain of 3-arg `if` forms (and trailing `cond`) into `cond` clauses while preserving comments.
pub fn xaf_collect_elseif_loop(cur_nd: Val, acc_cls: Val, acc_trail: Val) -> Val {
    let hn = xaf_list_head_low(cur_nd);
    if ((hn == "if") && (xaf_list_len(al_at(cur_nd, 1)) == 4)) {
        let items = al_at(cur_nd, 1);
        let hd_it = head(items);
        let tst_it = head(tail(items));
        let thn_it = nth(2, items);
        let els_it = nth(3, items);
        if (!al_truthy(&(xaf_cond_test_safe_p(xaf_item_node(tst_it))))) {
            (reverse(acc_cls), xaf_mk_item(None, cur_nd, ""), acc_trail)
        } else {
            let cl_lead = xaf_append(xaf_item_extra_cmts(hd_it), xaf_strip_blank_triv(xaf_item_triv(tst_it), None));
            let cl_nd = xaf_mk_list_node(vec![xaf_mk_item(None, xaf_item_node(tst_it), xaf_item_eol(tst_it)), thn_it], None);
            let cl_it = xaf_mk_item(cl_lead, cl_nd, "");
            let els_cmts = xaf_strip_blank_triv(xaf_item_triv(els_it), None);
            let els_eol = if (xaf_item_eol(els_it).len() > 0) {
                vec![cons(sym("cmt"), xaf_item_eol(els_it))]
            } else {
                None
            };
            let els_nd = xaf_item_node(els_it);
            let cur_tr = xaf_strip_blank_triv(al_at(cur_nd, 2), None);
            let ntrail = xaf_append(cur_tr, acc_trail);
            if ((xaf_list_head_low(els_nd) == "if") &&
                (xaf_list_len(al_at(els_nd, 1)) == 4) &&
                al_truthy(&(xaf_cond_test_safe_p(xaf_item_node(head(tail(al_at(els_nd, 1)))))))) {
                let eitems = al_at(els_nd, 1);
                let ehd = xaf_prepend_triv_to_item(els_cmts, head(eitems));
                let nxt = xaf_mk_list_node(cons(ehd, tail(eitems)), al_at(els_nd, 2));
                xaf_collect_elseif_loop(nxt, cons(cl_it, acc_cls), xaf_append(els_eol, ntrail))
            } else if ((xaf_list_head_low(els_nd) == "cond") && pairp(tail(al_at(els_nd, 1)))) {
                let icls = tail(al_at(els_nd, 1));
                let ihd_cmts = xaf_append(els_cmts, xaf_item_extra_cmts(head(al_at(els_nd, 1))));
                let icls2 = if ihd_cmts.is_none() {
                    icls
                } else {
                    cons(xaf_prepend_triv_to_item(ihd_cmts, head(icls)), tail(icls))
                };
                let all_cls = xaf_append(reverse(cons(cl_it, acc_cls)), icls2);
                let inner_tr = xaf_strip_blank_triv(al_at(els_nd, 2), None);
                (all_cls, None, xaf_append(inner_tr, xaf_append(els_eol, ntrail)))
            } else {
                (reverse(cons(cl_it, acc_cls)), els_it, ntrail)
            }
        }
    } else {
        (reverse(acc_cls), xaf_mk_item(None, cur_nd, ""), acc_trail)
    }
}

/// Transform C: rewrite nested else-if chains into `(cond ...)` when `t` and `cond` are unshadowed.
pub fn xaf_try_elseif_to_cond(nd: Val, bound: Val) -> Val {
    if (bound.contains_key("t") || bound.contains_key("cond")) {
        (None, nd)
    } else {
        let items = al_at(nd, 1);
        if (!(xaf_list_len(items) == 4)) {
            (None, nd)
        } else {
            let els_nd = xaf_item_node(nth(3, items));
            let ehn = xaf_list_head_low(els_nd);
            if (((ehn == "if") && (xaf_list_len(al_at(els_nd, 1)) == 4)) ||
                ((ehn == "cond") && pairp(tail(al_at(els_nd, 1))))) {
                let (cls, last_els, trail) = xaf_collect_elseif_loop(nd, None, None);
                if (cls.is_none() || ((!last_els.is_none()) && tail(cls).is_none())) {
                    (None, nd)
                } else {
                    let all_cls = if last_els.is_none() {
                        cls
                    } else {
                        {
                            let t_cl = xaf_mk_item(xaf_strip_blank_triv(xaf_item_triv(last_els), None), xaf_mk_list_node(vec![xaf_mk_sym_item("t"), xaf_mk_item(None, xaf_item_node(last_els), xaf_item_eol(last_els))], None), "");
                            xaf_append(cls, vec![t_cl])
                        }
                    };
                    (true, xaf_mk_list_node(cons(xaf_mk_sym_item("cond"), all_cls), trail))
                }
            } else {
                (None, nd)
            }
        }
    }
}

/// Transform D: (if c1 (if c2 body alt) alt) -> (if (and c1 c2) body alt)
/// Check that an existing `(and ...)` test has no inner wrapper comments blocking argument splicing.
pub fn xaf_and_splice_ok_p(nd: Val) -> Val {
    if ((xaf_list_head_low(nd) == "and") && pairp(tail(al_at(nd, 1)))) {
        (
            (!(al_truthy(&(xaf_item_has_cmts_p(head(al_at(nd, 1))))))) &&
            (xaf_strip_blank_triv(al_at(nd, 2), None)).is_none()
        )
    } else {
        true
    }
}

/// Extract the operand list of an `(and ...)` node, or wrap a non-`and` test as a singleton list.
pub fn xaf_and_parts(nd: Val) -> Val {
    if ((xaf_list_head_low(nd) == "and") && pairp(tail(al_at(nd, 1)))) {
        tail(al_at(nd, 1))
    } else {
        vec![xaf_mk_item(None, nd, "")]
    }
}

/// Transform D: collapse `(if c1 (if c2 body alt) alt)` with identical pure-literal `alt` into `(if (and c1 c2) body alt)`.
pub fn xaf_try_then_guard(nd: Val, bound: Val) -> Val {
    if bound.contains_key("and") {
        (None, nd)
    } else {
        let items = al_at(nd, 1);
        if (!(xaf_list_len(items) == 4)) {
            (None, nd)
        } else {
            let hd1_it = head(items);
            let tst1_it = head(tail(items));
            let thn1_it = nth(2, items);
            let els1_it = nth(3, items);
            let thn1_nd = xaf_item_node(thn1_it);
            let els1_nd = xaf_item_node(els1_it);
            if ((xaf_list_head_low(thn1_nd) == "if") &&
                (xaf_list_len(al_at(thn1_nd, 1)) == 4) &&
                al_truthy(&(xaf_pure_literal_p(els1_nd))) &&
                al_truthy(&(xaf_node_struct_eq(els1_nd, xaf_item_node(nth(3, al_at(thn1_nd, 1))))))) {
                let titems = al_at(thn1_nd, 1);
                let hd2_it = head(titems);
                let tst2_it = head(tail(titems));
                let body_it = nth(2, titems);
                let els2_it = nth(3, titems);
                if (al_truthy(&(xaf_item_has_cmts_p(hd1_it))) ||
                    al_truthy(&(xaf_item_has_cmts_p(hd2_it))) ||
                    (xaf_item_eol(tst1_it).len() > 0) ||
                    (xaf_item_eol(tst2_it).len() > 0) ||
                    (xaf_item_eol(thn1_it).len() > 0) ||
                    al_truthy(&(xaf_item_has_cmts_p(els2_it))) ||
                    (!((xaf_strip_blank_triv(al_at(thn1_nd, 2), None)).is_none())) ||
                    (!al_truthy(&(xaf_and_splice_ok_p(xaf_item_node(tst1_it))))) ||
                    (!al_truthy(&(xaf_and_splice_ok_p(xaf_item_node(tst2_it)))))) {
                    (None, nd)
                } else {
                    let p1 = xaf_and_parts(xaf_item_node(tst1_it));
                    let p2 = xaf_and_parts(xaf_item_node(tst2_it));
                    let and_nd = xaf_mk_list_node(cons(xaf_mk_sym_item("and"), xaf_append(p1, p2)), None);
                    let cmts = xaf_append(xaf_strip_blank_triv(xaf_item_triv(tst1_it), None), xaf_append(xaf_strip_blank_triv(xaf_item_triv(thn1_it), None), xaf_strip_blank_triv(xaf_item_triv(tst2_it), None)));
                    (true, xaf_mk_list_node(vec![xaf_mk_sym_item("if"), xaf_mk_item(cmts, and_nd, ""), body_it, els1_it], al_at(nd, 2)))
                }
            } else {
                (None, nd)
            }
        }
    }
}

/// True for an exact Wave-T18 borrow head name, never a prefix (`&rest` is not a borrow).
pub fn xaf_t18c_bor_name_p(s: Val) -> bool {
    if stringp(s) {
        {
            let l = string_downcase(s);
            (
                (l == "&vec") ||
                (
                    (l == "&map") ||
                    (
                        (l == "&record") ||
                        (
                            (l == "&strbuf") ||
                            (
                                (l == "&i64-vec") ||
                                ((l == "&f64-vec") || ((l == "&f32-vec") || ((l == "&i32-vec") || (l == "&u8-vec"))))
                            )
                        )
                    )
                )
            )
        }
    } else {
        None
    }
}

/// True when a `(name Type ...)` parameter node's type is a borrow type (`&strbuf` or `(&vec T)`).
pub fn xaf_t18c_bor_param_p(pn: Val) -> bool {
    if al_eq(al_at(pn, 0), sym("list")) {
        if pairp(al_at(pn, 1)) {
            if pairp(tail(al_at(pn, 1))) {
                {
                    let tn = xaf_item_node(head(tail(al_at(pn, 1))));
                    if al_truthy(&(xaf_is_sym_node(tn))) {
                        xaf_t18c_bor_name_p(al_at(tn, 2))
                    } else if (al_eq(al_at(tn, 0), sym("list")) &&
                        pairp(al_at(tn, 1)) &&
                        al_truthy(&(xaf_is_sym_node(xaf_item_node(head(al_at(tn, 1))))))) {
                        xaf_t18c_bor_name_p(al_at(xaf_item_node(head(al_at(tn, 1))), 2))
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

pub fn al_toplevel() {
    xaf_define_parse_add(None, xaf_parse_add_fast, xaf_parse_loop);
    xaf_define_parse_loop(None, xaf_parse_loop, xaf_parse_add_fast);
    xaf_define_parse_add(true, xaf_parse_one_add, xaf_parse_one_loop);
    xaf_define_parse_loop(true, xaf_parse_one_loop, xaf_parse_one_add);
}

