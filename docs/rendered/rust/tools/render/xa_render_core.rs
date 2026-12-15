// [Alien pure view (rust) | 202 fns, 0 structs | 7 effectful]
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

/// Hygienic 3-way language dispatch (evaluates lang once): py | js/ts | rust.
// macro
pub fn xar_lang_case(lang: Val, py_expr: Val, js_expr: Val, rs_expr: Val) -> Val {
    vec![sym("let"), vec![vec![sym("lang#"), lang]], vec![sym("if"), vec![sym("equal"), sym("lang#"), "py"], py_expr, vec![sym("if"), vec![sym("or"), vec![sym("equal"), sym("lang#"), "js"], vec![sym("equal"), sym("lang#"), "ts"]], js_expr, rs_expr]]]
}

/// Discovered pure macro (via alien-fmt --discover-macros)
/// Two-way string-equality shorthand used across dispatch checks to avoid repeating `equal`.
// macro
pub fn xar_str_eq2(x: Val, a: Val, b: Val) -> Val {
    vec![sym("or"), vec![sym("equal"), x, a], vec![sym("equal"), x, b]]
}

/// Flush the pending source span [seg, i) of a byte-slicing scanner onto its reversed output list.
// macro
pub fn xar_core_m_flush(s: Val, seg: Val, i: Val, acc: Val) -> Val {
    vec![sym("if"), vec![sym("fx>"), i, seg], vec![sym("cons"), vec![sym("sub"), s, seg, i], acc], acc]
}

/// Hygienic multi-substring assertion helper (evaluates hay once).
// macro
pub fn xar_has_all_in(h: Val, needles: Val) -> Val {
    if needles.is_none() {
        vec![sym("not"), None]
    } else if tail(needles).is_none() {
        vec![sym("xar-str-contains-p"), h, head(needles)]
    } else {
        vec![sym("and"), vec![sym("xar-str-contains-p"), h, head(needles)], vec![sym("xar-has-all-in"), h, unquote_splicing(tail(needles))]]
    }
}

/// Evaluate the haystack once and assert that every listed substring appears in it.
// macro
pub fn xar_has_all(hay: Val, needles: Val) -> Val {
    if needles.is_none() {
        vec![sym("progn"), hay, vec![sym("not"), None]]
    } else {
        vec![sym("let"), vec![vec![sym("h#"), hay]], vec![sym("xar-has-all-in"), sym("h#"), unquote_splicing(needles)]]
    }
}

/// Self-test parse-and-report wrapper (single-eval, 0-body safe).
// macro
pub fn xar_with_parsed(label: Val, forms_var: Val, src_expr: Val, body: Val) -> Val {
    let bforms = (if body.is_none() { vec![None] } else { body });
    vec![sym("let"), vec![vec![sym("lbl#"), label], vec![sym("pres#"), vec![sym("xar-parse-lisp"), src_expr]]], vec![sym("if"), vec![sym("null"), vec![sym("car"), sym("pres#")]], vec![sym("xar-st-report"), sym("lbl#"), None, vec![sym("cdr"), sym("pres#")]], vec![sym("let"), vec![vec![forms_var, vec![sym("cdr"), sym("pres#")]]], unquote_splicing(bforms)]]]
}

/// Write rendered py/js to temp dir, validate with python3/node, unlink, run body.
// macro
pub fn xar_with_py_js_check(td: Val, stem: Val, py_out: Val, js_out: Val, py_ok: Val, py_err: Val, js_ok: Val, js_err: Val, body: Val) -> Val {
    let bforms = (if body.is_none() { vec![None] } else { body });
    vec![sym("let*"), vec![vec![sym("td#"), td], vec![sym("stem#"), stem], vec![sym("pyo#"), py_out], vec![sym("jso#"), js_out], vec![sym("pyp#"), vec![sym("xar-path-join"), sym("td#"), vec![sym("cat"), sym("stem#"), ".py"]]], vec![sym("jsp#"), vec![sym("xar-path-join"), sym("td#"), vec![sym("cat"), sym("stem#"), ".js"]]]], vec![sym("progn"), vec![sym("write-file"), sym("pyp#"), sym("pyo#")], vec![sym("write-file"), sym("jsp#"), sym("jso#")], vec![sym("bind"), vec![py_ok, py_err], vec![sym("xar-validate-py"), sym("pyp#")], vec![sym("bind"), vec![js_ok, js_err], vec![sym("xar-validate-js"), sym("jsp#")], vec![sym("progn"), vec![sym("xar-safe-unlink"), sym("pyp#")], vec![sym("xar-safe-unlink"), sym("jsp#")], unquote_splicing(bforms)]]]]]
}

/// Shared type aliases for common renderer containers and pure higher-order callbacks.
pub type XarStrList = Vec<String>;

pub type XarStrSet = HashMap<String, bool>;

pub type XarStrMap = HashMap<String, String>;

pub type XarParseRes = (bool, Val);

pub type XarMapFn<A, B> = Box<dyn Fn(A) -> B>;

pub type XarPred<A> = Box<dyn Fn(A) -> bool>;

/// Write rendered output bytes directly to stdout (fd 1) without appending an extraneous trailing newline.
// !caps: !io
pub fn xar_write_stdout(s: String) -> Val {
    if (s.len() == 0) {
        None
    } else {
        write_stdout(s)
    }
}

/// Write a diagnostic directly to stderr (fd 2), never falling back to stdout.
// !caps: !io
pub fn xar_write_stderr(s: String) -> Val {
    let n = s.len();
    if (n == 0) {
        None
    } else if (al_at(s, -1) == 10) {
        print_err((&s[0..al_wrap((n - 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else {
        print_err(s)
    }
}

/// Emit a prefixed `alien-render: error:` message to stderr and return CLI exit code 1.
// !caps: (!io !fs)
pub fn xar_err(msg: String) -> i64 {
    xar_write_stderr(concat("alien-render: error: ", msg, "\n"));
    1
}

/// Tail-recursive `rev-append` prepending reversed list elements onto an existing tail without stack
/// growth.
pub fn xar_rev_append<A>(rxs: Vec<A>, tail_2: Val) -> Val {
    if rxs.is_none() {
        tail_2
    } else {
        xar_rev_append(tail(rxs), cons(head(rxs), tail_2))
    }
}

/// Tail-recursive list concatenation built on `xar-rev-append` for pure-by-default stack safety.
pub fn xar_append_fast<A>(xs: Vec<A>, ys: Vec<A>) -> Vec<A> {
    xar_rev_append(reverse(xs), ys)
}

/// Tail-recursively apply a pure transform function to every element of a list.
pub fn xar_map_list_loop<A, B>(xs: Vec<A>, f: XarMapFn<A, B>, acc: Vec<B>) -> Vec<B> {
    if xs.is_none() {
        reverse(acc)
    } else {
        xar_map_list_loop(tail(xs), f, cons(f(head(xs)), acc))
    }
}

/// Map a pure checked function over a list preserving element order.
pub fn xar_map_list<A, B>(xs: Vec<A>, f: XarMapFn<A, B>) -> Vec<B> {
    xar_map_list_loop(xs, f, None)
}

/// Check whether a pure predicate holds for every element of a list.
pub fn xar_all_p<A>(xs: Vec<A>, pred: XarPred<A>) -> bool {
    if xs.is_none() {
        true
    } else if al_truthy(&(pred(head(xs)))) {
        xar_all_p(tail(xs), pred)
    } else {
        None
    }
}

/// Tail-recursive accumulator keeping only the list elements a pure predicate accepts.
pub fn xar_filter_loop<A>(xs: Vec<A>, pred: XarPred<A>, acc: Vec<A>) -> Vec<A> {
    if xs.is_none() {
        reverse(acc)
    } else if pairp(xs) {
        xar_filter_loop(tail(xs), pred, (if al_truthy(&(pred(head(xs)))) { cons(head(xs), acc) } else { acc }))
    } else {
        reverse(acc)
    }
}

/// Keep the elements of a list a pure predicate accepts, preserving order and tolerating a dotted tail.
pub fn xar_filter<A>(xs: Vec<A>, pred: XarPred<A>) -> Vec<A> {
    xar_filter_loop(xs, pred, None)
}

/// Tail-recursive accumulator measuring a proper list's length, returning -1 if a dotted tail is
/// encountered.
pub fn xar_proper_list_len_loop(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else if pairp(xs) {
        xar_proper_list_len_loop(tail(xs), al_wrap((acc + 1)))
    } else {
        -1
    }
}

/// Return the length of a proper list, or -1 for improper/dotted lists.
pub fn xar_proper_list_len(xs: Val) -> Val {
    xar_proper_list_len_loop(xs, 0)
}

/// Predicate checking that a value is nil or a nil-terminated proper list.
pub fn xar_proper_list_p(xs: Val) -> Val {
    (xar_proper_list_len(xs) >= 0)
}

/// Tail-recursively collect the proper-list prefix of a possibly dotted list.
// local
fn xar_proper_prefix_loop(xs: Val, acc: Val) -> Val {
    if pairp(xs) {
        xar_proper_prefix_loop(tail(xs), cons(head(xs), acc))
    } else {
        reverse(acc)
    }
}

/// Return the proper-list prefix of a possibly dotted list (preserving proper lists without allocation).
pub fn xar_proper_prefix(xs: Val) -> Val {
    if al_truthy(&(xar_proper_list_p(xs))) {
        xs
    } else {
        xar_proper_prefix_loop(xs, None)
    }
}

/// Compute non-negative elapsed milliseconds since a monotonic nanosecond timestamp.
// !caps: !io
pub fn xar_ms_since(t0: Val) -> Val {
    let dt = (sys_time_ns() - t0);
    if (dt < 0) {
        0
    } else {
        al_div(dt, 1000000)
    }
}

/// Format a nanosecond duration as rounded milliseconds with one decimal digit (e.g. `12.3`).
pub fn xar_format_ms(dt_ns: Val) -> Val {
    let safe_dt = (if (dt_ns < 0) { 0 } else { dt_ns });
    let tenths = al_div((safe_dt + 50000), 100000);
    let whole = al_div(tenths, 10);
    let frac = al_mod(tenths, 10);
    concat(whole.to_string(), ".", frac.to_string())
}

/// Return true if a path exists on disk and is not a directory.
// !caps: !fs-ro
pub fn xar_regular_file_p(path: Val) -> Val {
    let st = sys_stat(path);
    ((!st.is_none()) && (!(al_truthy(&(nth(3, st))))))
}

/// Return true if a path exists on disk and is a regular file (S_IFREG), failing closed on stat errors (ELOOP/EACCES).
// !caps: (!fs-ro !try)
pub fn xar_try_regular_file_p(path: String) -> bool {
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

/// Unlink a temporary file only if the path is non-nil and refers to an existing regular file.
// !caps: !fs
pub fn xar_safe_unlink(path: Val) -> Val {
    if ((!path.is_none()) && al_truthy(&(xar_regular_file_p(path)))) {
        sys_unlink(path)
    } else {
        None
    }
}

/// Join a directory prefix and child path with `/`, avoiding duplicate slashes.
pub fn xar_path_join(dir: String, name: String) -> String {
    if (dir.len() == 0) {
        name
    } else if (al_at(dir, al_wrap((dir.len() - 1))) == 47) {
        concat(dir, name)
    } else {
        concat(dir, "/", name)
    }
}

/// Tail-recursively count newline bytes in a buffer using SSE2 `bytes-find-byte`.
pub fn xar_count_lines_loop(s: String, i: i64, n: i64, acc: i64) -> i64 {
    let hit = bytes_find_byte(s, i, 10);
    if (hit < 0) {
        acc
    } else {
        xar_count_lines_loop(s, al_wrap((hit + 1)), n, al_wrap((acc + 1)))
    }
}

/// Count logical lines in a rendered source string, counting a final unterminated line as one.
pub fn xar_count_lines(s: String) -> i64 {
    let n = s.len();
    if (n == 0) {
        0
    } else {
        let nls = xar_count_lines_loop(s, 0, n, 0);
        if (al_at(s, al_wrap((n - 1))) == 10) {
            nls
        } else {
            al_wrap((nls + 1))
        }
    }
}

/// Return true if a haystack byte string contains the given substring.
pub fn xar_str_contains_p(hay: String, needle: String) -> bool {
    if (needle.len() == 0) {
        true
    } else {
        (string_find(hay, needle, 0) >= 0)
    }
}

/// Build a run of spaces in 8-space chunks for deep indentation levels beyond the precomputed cache.
pub fn xar_spaces_loop(n: i64, acc: XarStrList) -> String {
    if (n <= 0) {
        bytes_concat(acc)
    } else if (n >= 8) {
        xar_spaces_loop(al_wrap((n - 8)), cons("        ", acc))
    } else {
        xar_spaces_loop(al_wrap((n - 1)), cons(" ", acc))
    }
}

/// Return 4-space indentation for Python and Rust output, fast-pathing depths 0..6 and capping at 256 levels.
pub fn xar_indent(lvl: i64) -> String {
    let clvl = (if (lvl > 256) { 256 } else { lvl });
    match clvl {
        0 => {
            ""
        }
        1 => {
            "    "
        }
        2 => {
            "        "
        }
        3 => {
            "            "
        }
        4 => {
            "                "
        }
        5 => {
            "                    "
        }
        6 => {
            "                        "
        }
        _ => {
            xar_spaces_loop(al_wrap((clvl * 4)), None)
        }
    }
}

/// Return 2-space indentation for JS/TS output, fast-pathing depths 0..6 and capping at 256 levels.
pub fn xar_indent2(lvl: i64) -> String {
    let clvl = (if (lvl > 256) { 256 } else { lvl });
    match clvl {
        0 => {
            ""
        }
        1 => {
            "  "
        }
        2 => {
            "    "
        }
        3 => {
            "      "
        }
        4 => {
            "        "
        }
        5 => {
            "          "
        }
        6 => {
            "            "
        }
        _ => {
            xar_spaces_loop(al_wrap((clvl * 2)), None)
        }
    }
}

/// Select 2-space indentation for JS/TS and 4-space indentation for Python/Rust.
pub fn xar_lang_indent(lang: String, lvl: i64) -> String {
    if al_truthy(&(xar_str_eq2(lang, "js", "ts"))) {
        xar_indent2(lvl)
    } else {
        xar_indent(lvl)
    }
}

/// Return one indentation step string for any supported human target language.
pub fn xar_lang_unit(lang: String) -> String {
    if al_truthy(&(xar_str_eq2(lang, "js", "ts"))) {
        "  "
    } else if (lang == "go") {
        "\t"
    } else {
        "    "
    }
}

/// Tail-recursively prepend PAD after every non-trailing newline that is not followed by another newline.
pub fn xar_indent_cont_loop(s: String, i: i64, n: i64, pad: String, seg: i64, acc: XarStrList) -> String {
    let pos = string_find(s, "\n", i);
    if (pos < 0) {
        bytes_concat(reverse(xar_core_m_flush(s, seg, n, acc)))
    } else {
        let nxt = al_wrap((pos + 1));
        if ((nxt >= n) || (al_at(s, nxt) == 10)) {
            xar_indent_cont_loop(s, nxt, n, pad, nxt, cons((&s[seg..nxt] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc))
        } else {
            xar_indent_cont_loop(s, nxt, n, pad, nxt, cons(pad, cons((&s[seg..nxt] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)))
        }
    }
}

/// Align continuation lines (lines 2..N) of a multi-line expression string S to indent prefix PAD.
pub fn xar_indent_cont(s: String, pad: String) -> String {
    if ((pad.len() == 0) || (string_find(s, "\n", 0) < 0)) {
        s
    } else {
        xar_indent_cont_loop(s, 0, s.len(), pad, 0, None)
    }
}

/// Tail-recursively prepend elements of REVS in reverse order onto TAIL.
pub fn xar_chain_rev_append(revs: XarStrList, tail_2: XarStrList) -> XarStrList {
    if revs.is_none() {
        tail_2
    } else {
        xar_chain_rev_append(tail(revs), cons(head(revs), tail_2))
    }
}

/// Return DEPTH copies of LANG's indent unit, capped at CAP units to prevent O(N^2) space DoS.
pub fn xar_chain_pad(lang: String, depth: i64, cap: i64) -> String {
    let d = (if (depth > cap) { cap } else { depth });
    if (d <= 0) {
        ""
    } else if al_truthy(&(xar_str_eq2(lang, "js", "ts"))) {
        xar_spaces_loop(al_wrap((d * 2)), None)
    } else if (lang == "cpp") {
        xar_spaces_loop(al_wrap((d * 2)), None)
    } else {
        xar_spaces_loop(al_wrap((d * 4)), None)
    }
}

/// Format one inline candidate for a chained `and`/`or`/conditional frame around ACC.
// local
fn xar_andor_frame_inline(kind: Val, a: String, b: String, acc: String, lang: String) -> String {
    if al_eq(kind, sym("bool")) {
        concat("(", a, " ", b, " ", acc, ")")
    } else if al_eq(kind, sym("or-fn")) {
        concat("al_or(", a, ", ", b, acc, ")")
    } else if al_eq(kind, sym("and")) {
        xar_lang_case(lang, concat("(", acc, " if ", a, " else ", b, ")"), concat("(", a, " ? ", acc, " : ", b, ")"), concat("(if ", a, " { ", acc, " } else { ", b, " })"))
    } else {
        xar_lang_case(lang, concat("(", b, " if ", a, " else ", acc, ")"), concat("(", a, " ? ", b, " : ", acc, ")"), concat("(if ", a, " { ", b, " } else { ", acc, " })"))
    }
}

/// Build multiline prefix, suffix, and next indent depth for one outer `and`/`or`/conditional frame.
// local
fn xar_andor_frame_ml(kind: Val, a: String, b: String, lang: String, depth: i64) -> Val {
    let is_js = xar_str_eq2(lang, "js", "ts");
    let p0 = xar_chain_pad(lang, depth, 200);
    let p1 = xar_chain_pad(lang, al_wrap((depth + 1)), 200);
    let p2 = xar_chain_pad(lang, al_wrap((depth + 2)), 200);
    if al_eq(kind, sym("bool")) {
        (concat("(\n", p1, xar_indent_cont(a, p1), " ", b, "\n", p1), concat("\n", p0, ")"), al_wrap((depth + 1)))
    } else if al_eq(kind, sym("or-fn")) {
        (concat("al_or(\n", p1, xar_indent_cont(a, p1), ",\n", p1, b), concat("\n", p0, ")"), al_wrap((depth + 1)))
    } else if al_eq(kind, sym("and")) {
        xar_lang_case(lang, (concat("(\n", p1), concat("\n", p1, "if ", xar_indent_cont(a, p1), "\n", p1, "else ", xar_indent_cont(b, p1), "\n", p0, ")"), al_wrap((depth + 1))), (concat("(\n", p1, xar_indent_cont(a, p1), "\n", p2, "? "), concat("\n", p2, ": ", xar_indent_cont(b, p2), "\n", p0, ")"), al_wrap((depth + 2))), (concat("if ", xar_indent_cont(a, p1), " {\n", p1), concat("\n", p0, "} else {\n", p1, xar_indent_cont(b, p1), "\n", p0, "}"), al_wrap((depth + 1))))
    } else {
        xar_lang_case(lang, (concat("(\n", p1, xar_indent_cont(b, p1), "\n", p1, "if ", xar_indent_cont(a, p1), "\n", p1, "else "), concat("\n", p0, ")"), al_wrap((depth + 1))), (concat("(\n", p1, xar_indent_cont(a, p1), "\n", p2, "? ", xar_indent_cont(b, p2), "\n", p2, ": "), concat("\n", p0, ")"), al_wrap((depth + 2))), (concat("if ", xar_indent_cont(a, p1), " {\n", p1, xar_indent_cont(b, p1), "\n", p0, "} else {\n", p1), concat("\n", p0, "}"), (if al_truthy(&(is_js)) { al_wrap((depth + 2)) } else { al_wrap((depth + 1)) })))
    }
}

/// Assemble outer multiline `and`/`or`/conditional frames in O(N) with a single `bytes-concat`.
// local
fn xar_andor_chain_ml(frames: Val, acc: String, lang: String, depth: i64, rev_pfxs: XarStrList, sfxs: XarStrList) -> String {
    if frames.is_none() {
        let mid = xar_indent_cont(acc, xar_chain_pad(lang, depth, 200));
        bytes_concat(xar_chain_rev_append(rev_pfxs, cons(mid, sfxs)))
    } else {
        let fr = head(frames);
        let (pfx, sfx, nxt_d) = xar_andor_frame_ml(fr[0], fr[1], fr[2], lang, depth);
        xar_andor_chain_ml(tail(frames), acc, lang, nxt_d, cons(pfx, rev_pfxs), cons(sfx, sfxs))
    }
}

/// Fold inner `and`/`or`/conditional frames inline while <= 96 chars with no newline, then assemble outer frames in O(N).
pub fn xar_andor_chain(frames: Val, acc: String, lang: String) -> String {
    if frames.is_none() {
        acc
    } else {
        let fr = head(frames);
        let can_in = ((acc.len() <= 96) && (string_find(acc, "\n", 0) < 0));
        let inline = (if al_truthy(&(can_in)) { xar_andor_frame_inline(fr[0], fr[1], fr[2], acc, lang) } else { "" });
        if (al_truthy(&(can_in)) && (inline.len() <= 96) && (string_find(inline, "\n", 0) < 0)) {
            xar_andor_chain(tail(frames), inline, lang)
        } else {
            xar_andor_chain_ml(reverse(frames), acc, lang, 0, None, None)
        }
    }
}

/// Assemble outer multiline Python IIFE lambda frames in O(N) with a single `bytes-concat`, capping at 512 4-space units.
// local
fn xar_py_iife_chain_ml(frames: Val, acc: String, depth: i64, rev_pfxs: XarStrList, sfxs: XarStrList) -> String {
    if frames.is_none() {
        let mid = xar_indent_cont(acc, xar_chain_pad("py", depth, 512));
        bytes_concat(xar_chain_rev_append(rev_pfxs, cons(mid, sfxs)))
    } else {
        let fr = head(frames);
        let ps_s = fr[0];
        let arg_s = fr[1];
        let p0 = xar_chain_pad("py", depth, 512);
        let p1 = xar_chain_pad("py", al_wrap((depth + 1)), 512);
        let p2 = xar_chain_pad("py", al_wrap((depth + 2)), 512);
        let pfx = concat("(\n", p1, "lambda ", ps_s, ":\n", p2);
        let sfx = concat("\n", p0, ")(", xar_indent_cont(arg_s, p1), ")");
        xar_py_iife_chain_ml(tail(frames), acc, al_wrap((depth + 2)), cons(pfx, rev_pfxs), cons(sfx, sfxs))
    }
}

/// Fold Python expression-mode IIFE lambda frames inline while <= 96 chars with no newline, then assemble in O(N).
pub fn xar_py_iife_chain(frames: Val, acc: String) -> String {
    if frames.is_none() {
        acc
    } else {
        let fr = head(frames);
        let ps_s = fr[0];
        let arg_s = fr[1];
        let can_in = ((acc.len() <= 96) && (string_find(acc, "\n", 0) < 0));
        let inline = (if al_truthy(&(can_in)) { concat("(lambda ", ps_s, ": ", acc, ")(", arg_s, ")") } else { "" });
        if (al_truthy(&(can_in)) && (inline.len() <= 96) && (string_find(inline, "\n", 0) < 0)) {
            xar_py_iife_chain(tail(frames), inline)
        } else {
            xar_py_iife_chain_ml(reverse(frames), acc, 0, None, None)
        }
    }
}

/// Check whether a sequence of rendered items contains any newline or exceeds LIMIT columns on one line.
pub fn xar_list_needs_wrap_p(items: XarStrList, total: i64, limit: i64) -> bool {
    if items.is_none() {
        (total > limit)
    } else {
        let it = head(items);
        if (string_find(it, "\n", 0) >= 0) {
            true
        } else {
            let next_tot = al_wrap((total + al_wrap((it.len() + (if tail(items).is_none() { 0 } else { 2 })))));
            if (next_tot > limit) {
                true
            } else {
                xar_list_needs_wrap_p(tail(items), next_tot, limit)
            }
        }
    }
}

/// Render wrapped delimited items one per indented line, optionally omitting the trailing comma on the last item.
pub fn xar_fmt_delim_items_loop(items: XarStrList, unit: String, trail: bool, acc: XarStrList) -> String {
    if items.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let it = xar_indent_cont(head(items), unit);
        let rem = tail(items);
        let end_s = (if ((!rem.is_none()) || al_truthy(&(trail))) { ",\n" } else { "\n" });
        xar_fmt_delim_items_loop(rem, unit, trail, cons(concat(unit, it, end_s), acc))
    }
}

/// Return true when any rendered item exceeds `cap` bytes (preventing O(D^3) repeated indentation on deep trees).
// local
fn xar_any_item_over_p(items: XarStrList, cap: i64) -> bool {
    if items.is_none() {
        None
    } else if (head(items).len() > cap) {
        true
    } else {
        xar_any_item_over_p(tail(items), cap)
    }
}

/// Format OPEN + ITEMS + CLOSE inline when short and single-line, or wrapped across indented lines when long.
pub fn xar_fmt_delim(open: String, close: String, items: XarStrList, unit: String, trail: bool, limit: i64) -> String {
    if items.is_none() {
        concat(open, close)
    } else if (tail(items).is_none() && (string_find(head(items), "\n", 0) < 0)) {
        concat(open, head(items), close)
    } else if al_truthy(&(xar_any_item_over_p(items, 8192))) {
        concat(open, string_join(items, ", "), close)
    } else if al_truthy(&(xar_list_needs_wrap_p(items, al_wrap((open.len() + close.len())), limit))) {
        concat(open, "\n", xar_fmt_delim_items_loop(items, unit, trail, None), close)
    } else {
        concat(open, string_join(items, ", "), close)
    }
}

/// Scan bytes of a rendered token to reject whitespace, commas, semicolons, and bracket delimiters.
// local
fn xar_simple_scalar_atom_loop(s: String, i: i64, n: i64) -> bool {
    if (i >= n) {
        true
    } else {
        let cc = al_at(s, i);
        if ((cc == 10) ||
            (cc == 13) ||
            (cc == 9) ||
            (cc == 32) ||
            (cc == 40) ||
            (cc == 41) ||
            (cc == 44) ||
            (cc == 59) ||
            (cc == 91) ||
            (cc == 93) ||
            (cc == 123) ||
            (cc == 125)) {
            None
        } else {
            xar_simple_scalar_atom_loop(s, al_wrap((i + 1)), n)
        }
    }
}

/// True when S is a short (1..24 byte), single-line scalar token free of delimiters and whitespace.
pub fn xar_simple_scalar_atom_p(s: String) -> bool {
    let n = s.len();
    if (n > 0) {
        (if (n <= 24) { xar_simple_scalar_atom_loop(s, 0, n) } else { None })
    } else {
        None
    }
}

/// True when every rendered item in ITEMS satisfies `xar-simple-scalar-atom-p`.
// local
fn xar_all_simple_scalar_atoms_p(items: XarStrList) -> bool {
    if items.is_none() {
        true
    } else if al_truthy(&(xar_simple_scalar_atom_p(head(items)))) {
        xar_all_simple_scalar_atoms_p(tail(items))
    } else {
        None
    }
}

/// Pack short scalar items onto indented lines up to PLIM columns per line, preserving commas and trailing-comma policy.
// local
fn xar_fmt_delim_packed_loop(items: XarStrList, unit: String, trail: bool, plim: i64, ulen: i64, cur: XarStrList, cur_len: i64, lines: XarStrList) -> String {
    if items.is_none() {
        if cur.is_none() {
            bytes_concat(reverse(lines))
        } else {
            let last_line = concat(unit, string_join(reverse(cur), ", "), (if al_truthy(&(trail)) { ",\n" } else { "\n" }));
            bytes_concat(reverse(cons(last_line, lines)))
        }
    } else {
        let it = head(items);
        let rem = tail(items);
        let ilen = it.len();
        let comma_len = (if ((!rem.is_none()) || al_truthy(&(trail))) { 1 } else { 0 });
        if cur.is_none() {
            xar_fmt_delim_packed_loop(rem, unit, trail, plim, ulen, cons(it, None), al_wrap((ulen + ilen)), lines)
        } else {
            let cand_len = al_wrap((cur_len + al_wrap((2 + ilen))));
            if (al_wrap((cand_len + comma_len)) <= plim) {
                xar_fmt_delim_packed_loop(rem, unit, trail, plim, ulen, cons(it, cur), cand_len, lines)
            } else {
                let line = concat(unit, string_join(reverse(cur), ", "), ",\n");
                xar_fmt_delim_packed_loop(rem, unit, trail, plim, ulen, cons(it, None), al_wrap((ulen + ilen)), cons(line, lines))
            }
        }
    }
}

/// Format OPEN + ITEMS + CLOSE like `xar-fmt-delim`, packing 4+ short scalar items onto compact wrapped lines.
pub fn xar_fmt_delim_packed(open: String, close: String, items: XarStrList, unit: String, trail: bool, limit: i64) -> String {
    if items.is_none() {
        concat(open, close)
    } else if (tail(items).is_none() && (string_find(head(items), "\n", 0) < 0)) {
        concat(open, head(items), close)
    } else if al_truthy(&(xar_any_item_over_p(items, 8192))) {
        concat(open, string_join(items, ", "), close)
    } else if (!(al_truthy(&(xar_list_needs_wrap_p(items, al_wrap((open.len() + close.len())), limit))))) {
        concat(open, string_join(items, ", "), close)
    } else if ((xar_proper_list_len(items) >= 4) && al_truthy(&(xar_all_simple_scalar_atoms_p(items)))) {
        let plim = (if (limit > 80) { 80 } else { limit });
        concat(open, "\n", xar_fmt_delim_packed_loop(items, unit, trail, plim, unit.len(), None, 0, None), close)
    } else {
        concat(open, "\n", xar_fmt_delim_items_loop(items, unit, trail, None), close)
    }
}

/// Render wrapped binary-operator operands with trailing OP and no newline before `)` so Go ASI, JS/TS, Rust, Python, and Erlang all parse cleanly.
pub fn xar_fmt_bin_chain_loop(parts: XarStrList, op: String, unit: String, first: bool, acc: XarStrList) -> String {
    if parts.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let it = xar_indent_cont(head(parts), unit);
        let rem = tail(parts);
        let pfx = (if al_truthy(&(first)) { "(" } else { unit });
        let end_s = (if rem.is_none() { ")" } else { concat(" ", op, "\n") });
        xar_fmt_bin_chain_loop(rem, op, unit, None, cons(concat(pfx, it, end_s), acc))
    }
}

/// Format an n-ary logical operator chain inline when short, or wrapped inside parens with trailing operators when long.
pub fn xar_fmt_bin_chain(parts: XarStrList, op: String, unit: String, limit: i64) -> String {
    let sep = concat(" ", op, " ");
    let np = xar_proper_list_len(parts);
    let gaps = (if (np > 1) { al_wrap((np - 1)) } else { 0 });
    if (!(al_truthy(&(xar_list_needs_wrap_p(parts, al_wrap((2 + al_wrap((op.len() * gaps)))), limit))))) {
        concat("(", string_join(parts, sep), ")")
    } else {
        xar_fmt_bin_chain_loop(parts, op, unit, true, None)
    }
}

/// Scan string S for any newline occurring at delimiter depth 0 outside quoted string literals.
pub fn xar_has_depth0_nl_loop(s: String, i: i64, n: i64, depth: i64, in_str: i64, esc: bool) -> bool {
    if (i >= n) {
        None
    } else {
        let cc = al_at(s, i);
        if (!(in_str == 0)) {
            if al_truthy(&(esc)) {
                xar_has_depth0_nl_loop(s, al_wrap((i + 1)), n, depth, in_str, None)
            } else if (cc == 92) {
                xar_has_depth0_nl_loop(s, al_wrap((i + 1)), n, depth, in_str, true)
            } else if (cc == in_str) {
                xar_has_depth0_nl_loop(s, al_wrap((i + 1)), n, depth, 0, None)
            } else {
                xar_has_depth0_nl_loop(s, al_wrap((i + 1)), n, depth, in_str, None)
            }
        } else if ((cc == 34) || (cc == 39)) {
            xar_has_depth0_nl_loop(s, al_wrap((i + 1)), n, depth, cc, None)
        } else if ((cc == 40) || (cc == 91) || (cc == 123)) {
            xar_has_depth0_nl_loop(s, al_wrap((i + 1)), n, al_wrap((depth + 1)), 0, None)
        } else if ((cc == 41) || (cc == 93) || (cc == 125)) {
            xar_has_depth0_nl_loop(s, al_wrap((i + 1)), n, (if (depth > 0) { al_wrap((depth - 1)) } else { 0 }), 0, None)
        } else if ((cc == 10) && (depth == 0)) {
            true
        } else {
            xar_has_depth0_nl_loop(s, al_wrap((i + 1)), n, depth, 0, None)
        }
    }
}

/// Parenthesize a multi-line Python condition whenever a newline occurs at delimiter depth 0 so `if`/`elif`/`case` headers stay syntax-valid.
pub fn xar_wrap_py_cond(c: String) -> String {
    if (string_find(c, "\n", 0) < 0) {
        c
    } else if al_truthy(&(xar_has_depth0_nl_loop(c, 0, c.len(), 0, 0, None))) {
        concat("(\n    ", xar_indent_cont(c, "    "), "\n)")
    } else {
        c
    }
}

/// Convert a 0..15 nibble into its lowercase ASCII hexadecimal byte.
pub fn xar_hex_nibble(v: i64) -> String {
    if (v < 10) {
        bytes_byte(al_wrap((48 + v)))
    } else {
        bytes_byte(al_wrap((87 + v)))
    }
}

/// Escape quotes, backslashes, and ASCII control bytes for double-quoted target string literals.
pub fn xar_escape_ctrl(cc: i64) -> String {
    match cc {
        10 => {
            "\\n"
        }
        13 => {
            "\\r"
        }
        9 => {
            "\\t"
        }
        34 => {
            "\\\""
        }
        92 => {
            "\\\\"
        }
        _ => {
            concat("\\x", xar_hex_nibble(((cc >> 4) & 15)), xar_hex_nibble((cc & 15)))
        }
    }
}

/// Tail-recursively slice and escape a byte string into a double-quoted host string literal.
pub fn xar_escape_str_loop(s: String, i: i64, n: i64, seg: i64, acc: XarStrList) -> String {
    if (i >= n) {
        let acc2 = xar_core_m_flush(s, seg, i, acc);
        bytes_concat(cons("\"", reverse(cons("\"", acc2))))
    } else {
        let cc = al_at(s, i);
        if ((cc == 34) || (cc == 92) || (cc < 32) || (cc == 127)) {
            let acc2 = xar_core_m_flush(s, seg, i, acc);
            xar_escape_str_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons(xar_escape_ctrl(cc), acc2))
        } else {
            xar_escape_str_loop(s, al_wrap((i + 1)), n, seg, acc)
        }
    }
}

/// Render an Alien string as a double-quoted literal with standard escapes for quotes, backslashes,
/// and control bytes.
pub fn xar_escape_str(s: String) -> String {
    xar_escape_str_loop(s, 0, s.len(), 0, None)
}

/// ---- non-UTF-8 string bytes -------------------------------------------------------------------------------------
/// Alien strings are byte strings. Python/JS/TS/Rust source must be valid UTF-8, so every byte of the rendered text that
/// is not part of a well-formed UTF-8 sequence is written as an escape: Python/JS/TS use the surrogateescape convention
/// the views' al_* helpers already assume (byte 0xB -> U+DC<B>, `\udcXX`); Rust (str literals cannot hold raw bytes)
/// uses U+FFFD (`\u{FFFD}`), a documented lossy view. Well-formed sequences pass through untouched.
/// Verify that a byte at the given index is in bounds and within an inclusive UTF-8 byte range.
pub fn xar_cont_p(s: Val, i: Val, n: Val, lo: Val, hi: Val) -> Val {
    ((i < n) && ((al_at(s, i) >= lo) && (al_at(s, i) <= hi)))
}

/// Return the valid UTF-8 sequence length (1..4) starting at the current offset, or 0 for
/// ill-formed/surrogate/overlong bytes.
pub fn xar_utf8_seq_len(s: Val, i: Val, n: Val) -> Val {
    let c = al_at(s, i);
    if (c < 128) {
        1
    } else if ((c >= 194) && (c <= 223)) {
        if al_truthy(&(xar_cont_p(s, al_wrap((i + 1)), n, 128, 191))) {
            2
        } else {
            0
        }
    } else if (c == 224) {
        if (al_truthy(&(xar_cont_p(s, al_wrap((i + 1)), n, 160, 191))) &&
            al_truthy(&(xar_cont_p(s, al_wrap((i + 2)), n, 128, 191)))) {
            3
        } else {
            0
        }
    } else if (c == 237) {
        if (al_truthy(&(xar_cont_p(s, al_wrap((i + 1)), n, 128, 159))) &&
            al_truthy(&(xar_cont_p(s, al_wrap((i + 2)), n, 128, 191)))) {
            3
        } else {
            0
        }
    } else if ((c >= 225) && (c <= 239)) {
        if (al_truthy(&(xar_cont_p(s, al_wrap((i + 1)), n, 128, 191))) &&
            al_truthy(&(xar_cont_p(s, al_wrap((i + 2)), n, 128, 191)))) {
            3
        } else {
            0
        }
    } else if (c == 240) {
        if (al_truthy(&(xar_cont_p(s, al_wrap((i + 1)), n, 144, 191))) &&
            al_truthy(&(xar_cont_p(s, al_wrap((i + 2)), n, 128, 191))) &&
            al_truthy(&(xar_cont_p(s, al_wrap((i + 3)), n, 128, 191)))) {
            4
        } else {
            0
        }
    } else if ((c >= 241) && (c <= 243)) {
        if (al_truthy(&(xar_cont_p(s, al_wrap((i + 1)), n, 128, 191))) &&
            al_truthy(&(xar_cont_p(s, al_wrap((i + 2)), n, 128, 191))) &&
            al_truthy(&(xar_cont_p(s, al_wrap((i + 3)), n, 128, 191)))) {
            4
        } else {
            0
        }
    } else if (c == 244) {
        if (al_truthy(&(xar_cont_p(s, al_wrap((i + 1)), n, 128, 143))) &&
            al_truthy(&(xar_cont_p(s, al_wrap((i + 2)), n, 128, 191))) &&
            al_truthy(&(xar_cont_p(s, al_wrap((i + 3)), n, 128, 191)))) {
            4
        } else {
            0
        }
    } else {
        0
    }
}

/// Format an isolated non-UTF-8 byte as `\udcXX` surrogateescape (Py/JS/TS) or `\u{FFFD}` (Rust).
pub fn xar_bad_byte_esc(c: Val, lang: Val) -> Val {
    if (lang == "rust") {
        "\\u{FFFD}"
    } else {
        concat("\\udc", xar_hex_nibble(((c >> 4) & 15)), xar_hex_nibble((c & 15)))
    }
}

/// Format a 2- or 3-byte UTF-8 bidi control sequence as a Rust `\u{XXXX}` or Py/JS/TS `\uXXXX` escape.
// local
fn xar_bidi_esc(s: String, i: i64, bk: i64, lang: String) -> String {
    let c0 = al_at(s, i);
    let c1 = al_at(s, al_wrap((i + 1)));
    let cp = if (bk == 2) {
        (al_wrap(((c0 & 31) << 6)) | (c1 & 63))
    } else {
        ((al_wrap(((c0 & 15) << 12)) | al_wrap(((c1 & 63) << 6))) | (al_at(s, al_wrap((i + 2))) & 63))
    };
    let h = concat(xar_hex_nibble(((cp >> 12) & 15)), xar_hex_nibble(((cp >> 8) & 15)), xar_hex_nibble(((cp >> 4) & 15)), xar_hex_nibble((cp & 15)));
    if (lang == "rust") {
        concat("\\u{", h, "}")
    } else {
        concat("\\u", h)
    }
}

/// SWAR fast-path scanning 4 bytes at a time with `0x80808080` to skip pure-ASCII spans in string literals.
pub fn xar_ascii_scan4(s: Val, i: Val, lim: Val) -> Val {
    if (i > lim) {
        i
    } else if ((bytes_u32_at(s, i) & 2155905152) == 0) {
        xar_ascii_scan4(s, al_wrap((i + 4)), lim)
    } else {
        i
    }
}

/// Find the first non-ASCII byte (>= 128) at or after `i` by combining 4-byte SWAR scanning with a scalar tail scan.
pub fn xar_find_non_ascii(s: Val, i: Val, n: Val) -> Val {
    let i0 = xar_ascii_scan4(s, i, al_wrap((n - 4)));
    xar_find_non_ascii_tail(s, i0, n)
}

/// Finish scanning for a byte >= 128 one byte at a time after `xar-ascii-scan4` stops at a high bit or the final <4 bytes.
pub fn xar_find_non_ascii_tail(s: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        n
    } else if (al_at(s, i) >= 128) {
        i
    } else {
        xar_find_non_ascii_tail(s, al_wrap((i + 1)), n)
    }
}

/// Find the next NUL once per span; n is the sentinel when no more remain.
// local
fn xar_find_nul(s: String, i: i64, n: i64) -> i64 {
    let p = bytes_find_byte(s, i, 0);
    if (p < 0) {
        n
    } else {
        p
    }
}

/// Preserve valid UTF-8, escaping malformed bytes and replacing raw NULs without rescanning the suffix.
// local
fn xar_fix_bytes_loop(s: String, i: i64, n: i64, seg: i64, nul: i64, lang: String, acc: XarStrList) -> String {
    if (i >= n) {
        if (acc.is_none() && (seg == 0)) {
            s
        } else {
            bytes_concat(reverse(xar_core_m_flush(s, seg, n, acc)))
        }
    } else {
        let c = al_at(s, i);
        if (c == 0) {
            let next = al_wrap((i + 1));
            xar_fix_bytes_loop(s, next, n, next, xar_find_nul(s, next, n), lang, cons("?", xar_core_m_flush(s, seg, i, acc)))
        } else if (c < 128) {
            xar_fix_bytes_loop(s, xar_find_non_ascii(s, al_wrap((i + 1)), nul), n, seg, nul, lang, acc)
        } else {
            let bk = xar_cpp_bidi_len(s, i, n);
            if (bk > 0) {
                xar_fix_bytes_loop(s, al_wrap((i + bk)), n, al_wrap((i + bk)), nul, lang, cons(xar_bidi_esc(s, i, bk, lang), xar_core_m_flush(s, seg, i, acc)))
            } else {
                let k = xar_utf8_seq_len(s, i, n);
                if (k > 0) {
                    xar_fix_bytes_loop(s, al_wrap((i + k)), n, seg, nul, lang, acc)
                } else {
                    xar_fix_bytes_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), nul, lang, cons(xar_bad_byte_esc(c, lang), xar_core_m_flush(s, seg, i, acc)))
                }
            }
        }
    }
}

/// Sanitize rendered target source so every non-UTF-8 byte becomes a valid host escape sequence and
/// zero raw NUL bytes remain.
pub fn xar_fix_bytes(s: String, lang: String) -> String {
    let n = s.len();
    let nul = xar_find_nul(s, 0, n);
    let p = xar_find_non_ascii(s, 0, nul);
    if (p >= n) {
        s
    } else {
        xar_fix_bytes_loop(s, p, n, 0, nul, lang, None)
    }
}

/// Tail-recursively populate a unique map-backed membership set from a list of keys.
// !unique: m: (!map a bool), -> (!map a bool)
pub fn xar_list_to_set_loop<A>(xs: Vec<A>, m: HashMap<A, bool>) -> HashMap<A, bool> {
    if xs.is_none() {
        m
    } else {
        xar_list_to_set_loop(tail(xs), map_put(m, head(xs), true))
    }
}

/// Convert a list of keys into an O(1)-lookup map set.
pub fn xar_list_to_set<A>(xs: Vec<A>) -> HashMap<A, bool> {
    xar_list_to_set_loop(xs, HashMap::new())
}

/// Tail-recursively copy vector elements from back to front into a cons list.
pub fn xar_vec_to_list_loop<A>(v: Vec<A>, i: i64, acc: Vec<A>) -> Vec<A> {
    if (i < 0) {
        acc
    } else {
        xar_vec_to_list_loop(v, al_wrap((i - 1)), cons(al_at(v, i), acc))
    }
}

/// Convert a vector into a proper list preserving element order.
pub fn xar_vec_to_list<A>(v: Vec<A>) -> Vec<A> {
    xar_vec_to_list_loop(v, al_wrap((v.len() - 1)), None)
}

/// Detect the 3-byte UTF-8 U+2028/U+2029 line/paragraph separators (E2 80 A8/A9) that start at byte I.
// local
fn xar_core_m_ls_ps_p(s: Val, i: Val, n: Val, cc: Val) -> bool {
    (
        (cc == 226) &&
        (
            (al_wrap((i + 2)) < n) &&
            (
                (al_at(s, al_wrap((i + 1))) == 128) &&
                ((al_at(s, al_wrap((i + 2))) == 168) || (al_at(s, al_wrap((i + 2))) == 169))
            )
        )
    )
}

/// Collapse whitespace (including UTF-8 U+2028/U+2029), replace NUL and ill-formed UTF-8 bytes, and
/// truncate to 120 bytes for `--annotate` comments.
pub fn xar_compact_str_loop(s: Val, i: Val, n: Val, seg: Val, acc: Val, last_ws: Val) -> Val {
    if ((i >= n) || (i >= 120)) {
        let acc2 = xar_core_m_flush(s, seg, i, acc);
        let out = (if (acc.is_none() && (seg == 0) && (i >= n)) { s } else { bytes_concat(reverse(acc2)) });
        if (i < n) {
            concat(out, "...")
        } else {
            out
        }
    } else {
        let cc = al_at(s, i);
        if (cc == 0) {
            let acc2 = xar_core_m_flush(s, seg, i, acc);
            xar_compact_str_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons("?", acc2), None)
        } else if al_truthy(&(xar_core_m_ls_ps_p(s, i, n, cc))) {
            let acc2 = xar_core_m_flush(s, seg, i, acc);
            xar_compact_str_loop(s, al_wrap((i + 3)), n, al_wrap((i + 3)), (if al_truthy(&(last_ws)) { acc2 } else { cons(" ", acc2) }), true)
        } else if ((cc == 10) || (cc == 13) || (cc == 9) || (cc == 32)) {
            let acc2 = xar_core_m_flush(s, seg, i, acc);
            xar_compact_str_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), (if al_truthy(&(last_ws)) { acc2 } else { cons(" ", acc2) }), true)
        } else if (cc >= 128) {
            let bk = xar_cpp_bidi_len(s, i, n);
            if (bk > 0) {
                let acc2 = xar_core_m_flush(s, seg, i, acc);
                xar_compact_str_loop(s, al_wrap((i + bk)), n, al_wrap((i + bk)), cons("?", acc2), None)
            } else {
                let k = xar_utf8_seq_len(s, i, n);
                if (k > 0) {
                    xar_compact_str_loop(s, al_wrap((i + k)), n, seg, acc, None)
                } else {
                    let acc2 = xar_core_m_flush(s, seg, i, acc);
                    xar_compact_str_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons("?", acc2), None)
                }
            }
        } else {
            xar_compact_str_loop(s, al_wrap((i + 1)), n, seg, acc, None)
        }
    }
}

/// Strip line breaks (including U+2028/U+2029), NUL bytes, bidi control characters, and ill-formed UTF-8 bytes, and break `*/`
/// and `/*` inside block comments so rendered comments stay syntactically safe across all targets (including Rust nested comments).
pub fn xar_sanitize_comment_loop(s: Val, i: Val, n: Val, seg: Val, is_block: Val, acc: Val) -> Val {
    if (i >= n) {
        if (acc.is_none() && (seg == 0)) {
            s
        } else {
            bytes_concat(reverse(xar_core_m_flush(s, seg, i, acc)))
        }
    } else {
        let cc = al_at(s, i);
        if (cc == 0) {
            let acc2 = xar_core_m_flush(s, seg, i, acc);
            xar_sanitize_comment_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), is_block, cons("?", acc2))
        } else if ((cc == 10) || (cc == 13)) {
            let acc2 = xar_core_m_flush(s, seg, i, acc);
            xar_sanitize_comment_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), is_block, cons(" ", acc2))
        } else if al_truthy(&(xar_core_m_ls_ps_p(s, i, n, cc))) {
            let acc2 = xar_core_m_flush(s, seg, i, acc);
            xar_sanitize_comment_loop(s, al_wrap((i + 3)), n, al_wrap((i + 3)), is_block, cons(" ", acc2))
        } else if (al_truthy(&(is_block)) &&
            (al_wrap((i + 1)) < n) &&
            al_truthy(&({
                let d = al_at(s, al_wrap((i + 1)));
                (((cc == 42) && (d == 47)) || ((cc == 47) && (d == 42)))
            }))) {
            let acc2 = xar_core_m_flush(s, seg, al_wrap((i + 1)), acc);
            xar_sanitize_comment_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), is_block, cons(" ", acc2))
        } else if (cc >= 128) {
            let bk = xar_cpp_bidi_len(s, i, n);
            if (bk > 0) {
                let acc2 = xar_core_m_flush(s, seg, i, acc);
                xar_sanitize_comment_loop(s, al_wrap((i + bk)), n, al_wrap((i + bk)), is_block, cons("?", acc2))
            } else {
                let k = xar_utf8_seq_len(s, i, n);
                if (k > 0) {
                    xar_sanitize_comment_loop(s, al_wrap((i + k)), n, seg, is_block, acc)
                } else {
                    let acc2 = xar_core_m_flush(s, seg, i, acc);
                    xar_sanitize_comment_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), is_block, cons("?", acc2))
                }
            }
        } else {
            xar_sanitize_comment_loop(s, al_wrap((i + 1)), n, seg, is_block, acc)
        }
    }
}

/// Make arbitrary text safe to embed inside a single-line or block comment in any target language.
pub fn xar_sanitize_comment(s: Val, is_block: Val) -> Val {
    xar_sanitize_comment_loop(s, 0, s.len(), 0, is_block, None)
}

/// Format a single-line source annotation comment showing the original Alien S-expression for
/// `--annotate`.
pub fn xar_annotate_line(form: Val, lang: Val) -> Val {
    if al_truthy(&(xar_t11_synth_def_p(form))) {
        ""
    } else {
        let pfx = (if (lang == "py") { "# Alien: " } else { (if (lang == "erl") { "% Alien: " } else { (if (lang == "compact") { "; Alien: " } else { "// Alien: " }) }) });
        let raw = format_sexp(xar_t11_src_view(form));
        let cmp = xar_compact_str_loop(raw, 0, raw.len(), 0, None, None);
        concat(pfx, cmp, "\n")
    }
}

/// True for a shared default function the Wave-T11 desugaring synthesized (a `def-` whose name has the
/// `-default-` stem), which `--annotate` must never present as user source.
pub fn xar_t11_synth_def_p(form: Val) -> bool {
    if pairp(form) {
        if symbolp(head(form)) {
            if (head(form).to_string() == "def-") {
                if pairp(tail(form)) {
                    {
                        let h = head(tail(form));
                        (string_find(string_downcase((if pairp(h) { head(h) } else { h }).to_string()), "-default-", 0) >= 0)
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

/// Source view of a prepared form for `--annotate`: drop internal markers and synthesized default
/// stubs, and spell checked numeric helper calls back as the arithmetic they stand for.
pub fn xar_t11_src_view(form: Val) -> Val {
    if (!pairp(form)) {
        form
    } else if (al_truthy(&(xar_proper_list_p(form))) &&
        al_truthy(&(xar_impl_form_p(form))) &&
        (!xar_impl_default_stub_lows(form).is_none())) {
        xar_t11_src_view_list(xar_filter(form, (|d| {
            (!(al_truthy(&(xar_t11_marker_p(d))) ||
                (pairp(d) && al_truthy(&(xar_np_def_p(d))) && al_truthy(&(xar_impl_member_stub_p(form, d))))))
        })), None)
    } else if (symbolp(head(form)) && al_truthy(&(xar_t11_helper_op(head(form).to_string())))) {
        let op = xar_t11_helper_op(head(form).to_string());
        let args = xar_t11_src_view_list(tail(form), None);
        if ((op == "from") && pairp(args)) {
            head(args)
        } else if (pairp(args) &&
            pairp(head(args)) &&
            symbolp(head(head(args))) &&
            (head(head(args)).to_string() == op) &&
            al_truthy(&(xar_str_in_list_p(op, vec!["+", "-", "*"])))) {
            cons(head(head(args)), xar_append_fast(tail(head(args)), tail(args)))
        } else {
            cons(string_to_symbol(op), args)
        }
    } else {
        xar_t11_src_view_list(form, None)
    }
}

/// Map `xar-t11-src-view` over a proper or dotted list while dropping internal Wave-T11 markers.
// local
fn xar_t11_src_view_list(xs: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        xar_rev_append(acc, xar_t11_src_view(xs))
    } else if al_truthy(&(xar_t11_marker_p(head(xs)))) {
        xar_t11_src_view_list(tail(xs), acc)
    } else {
        xar_t11_src_view_list(tail(xs), cons(xar_t11_src_view(head(xs)), acc))
    }
}

/// Source operator of a checked numeric helper name (`al-int-add` -> `+`), or `nil`.
// local
fn xar_t11_helper_op(nm: String) -> Val {
    if al_truthy(&(xar_str_eq2(nm, "al-int-add", "al-num-add"))) {
        "+"
    } else if al_truthy(&(xar_str_eq2(nm, "al-int-sub", "al-num-sub"))) {
        "-"
    } else if al_truthy(&(xar_str_eq2(nm, "al-int-mul", "al-num-mul"))) {
        "*"
    } else if (nm == "al-num-from") {
        "from"
    } else if (nm == "al-num-lt") {
        "<"
    } else if (nm == "al-num-gt") {
        ">"
    } else if (nm == "al-num-le") {
        "<="
    } else if (nm == "al-num-ge") {
        ">="
    } else {
        None
    }
}

/// Return the byte offset immediately after an optional Unix `#!` shebang line at offset 0 (0 if absent).
pub fn xar_skip_shebang(s: Val, n: Val) -> Val {
    if ((n >= 2) && (al_at(s, 0) == 35) && (al_at(s, 1) == 33)) {
        let nl = bytes_find_byte(s, 2, 10);
        if (nl < 0) {
            n
        } else {
            al_wrap((nl + 1))
        }
    } else {
        0
    }
}

/// Advance past ASCII whitespace and `;`-to-newline comments during raw-source scanning.
pub fn xar_skip_ws(s: Val, idx: Val, n: Val) -> Val {
    let p = bytes_skip_ws(s, idx);
    if (p >= n) {
        n
    } else if (al_at(s, p) == 59) {
        let nl = bytes_find_byte(s, al_wrap((p + 1)), 10);
        if (nl < 0) {
            n
        } else {
            xar_skip_ws(s, al_wrap((nl + 1)), n)
        }
    } else {
        p
    }
}

/// Locate the first backslash before a closing quote, or return -1 when the string needs no
/// unescaping.
pub fn xar_find_bs_before(s: Val, idx: Val, end: Val) -> Val {
    if (idx >= end) {
        -1
    } else if (al_at(s, idx) == 92) {
        idx
    } else {
        xar_find_bs_before(s, al_wrap((idx + 1)), end)
    }
}

/// |...| raw-text token scanner for the span-preserving rewriters below: at a token start `|` the token runs to the matching
/// unescaped `|` (backslash escapes the next byte), exactly like the compiler's reader; elsewhere `|` is an ordinary atom byte.
pub fn xar_bar_end(s: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        n
    } else {
        let c = al_at(s, i);
        if (c == 92) {
            xar_bar_end(s, al_wrap((i + 2)), n)
        } else if (c == 124) {
            al_wrap((i + 1))
        } else {
            xar_bar_end(s, al_wrap((i + 1)), n)
        }
    }
}

/// Return the end offset of an atom token, matching `|...|` escaped symbols identically to the
/// compiler reader.
pub fn xar_atom_end(s: Val, i: Val, n: Val, from: Val) -> Val {
    if (al_at(s, i) == 124) {
        xar_bar_end(s, al_wrap((i + 1)), n)
    } else {
        bytes_scan_atom(s, from)
    }
}

/// Skip a balanced S-expression body (starting with `depth >= 1` inside `(`) using native scanners.
// local
fn xar_fast_skip_sexpr(src: String, idx: i64, n: i64, depth: i64) -> i64 {
    let p = bytes_skip_ws(src, idx);
    if (p >= n) {
        n
    } else {
        let cc = al_at(src, p);
        if (cc == 41) {
            if (depth <= 1) {
                al_wrap((p + 1))
            } else {
                xar_fast_skip_sexpr(src, al_wrap((p + 1)), n, al_wrap((depth - 1)))
            }
        } else if (cc == 40) {
            xar_fast_skip_sexpr(src, al_wrap((p + 1)), n, al_wrap((depth + 1)))
        } else if (cc == 59) {
            let nl = bytes_find_byte(src, al_wrap((p + 1)), 10);
            if (nl < 0) {
                n
            } else {
                xar_fast_skip_sexpr(src, al_wrap((nl + 1)), n, depth)
            }
        } else if (cc == 34) {
            xar_fast_skip_sexpr(src, xar_cs_skip_str(src, al_wrap((p + 1)), n), n, depth)
        } else if (cc == 124) {
            xar_fast_skip_sexpr(src, xar_bar_end(src, al_wrap((p + 1)), n), n, depth)
        } else if ((cc == 35) && (al_wrap((p + 1)) < n) && (al_at(src, al_wrap((p + 1))) == 40)) {
            xar_fast_skip_sexpr(src, al_wrap((p + 2)), n, al_wrap((depth + 1)))
        } else if ((cc == 39) || (cc == 96)) {
            xar_fast_skip_sexpr(src, al_wrap((p + 1)), n, depth)
        } else if (cc == 44) {
            let step = (if ((al_wrap((p + 1)) < n) && (al_at(src, al_wrap((p + 1))) == 64)) { 2 } else { 1 });
            xar_fast_skip_sexpr(src, al_wrap((p + step)), n, depth)
        } else {
            let end = bytes_scan_atom(src, al_wrap((p + 1)));
            xar_fast_skip_sexpr(src, (if (end <= p) { al_wrap((p + 1)) } else { end }), n, depth)
        }
    }
}

/// Reader: the compiler's own builtin parse-lisp (authoritative). The only adaptation is the renderer's AST convention for
/// vector literals: #(a b) is carried as (__xa_vec_lit a b).
/// Tail-recursively rewrite vector literals inside a cons list (preserving dotted tails) into
/// `(__xa_vec_lit ...)` forms.
pub fn xar_vl_list(x: Val, acc: Val) -> Val {
    if pairp(x) {
        xar_vl_list(tail(x), cons(xar_vl(head(x)), acc))
    } else {
        xar_rev_append(acc, xar_vl(x))
    }
}

/// Rewrite a parsed vector literal into the renderer's `(__xa_vec_lit elem ...)` AST representation.
pub fn xar_vl_vec(v: Val, i: Val, acc: Val) -> Val {
    if (i < 0) {
        cons(sym("__xa_vec_lit"), acc)
    } else {
        xar_vl_vec(v, al_wrap((i - 1)), cons(xar_vl(al_at(v, i)), acc))
    }
}

/// Recursively adapt `parse-lisp` output by converting vector literals into `(__xa_vec_lit ...)` AST
/// nodes.
pub fn xar_vl(x: Val) -> Val {
    if pairp(x) {
        xar_vl_list(x, None)
    } else if vecp(x) {
        xar_vl_vec(x, al_wrap((x.len() - 1)), None)
    } else {
        x
    }
}

/// the compiler's error messages start with a capital letter; this tool reports them lower-cased (its historical wording)
pub fn xar_lc_first(msg: Val) -> Val {
    if (stringp(msg) && (msg.len() > 0)) {
        concat(string_downcase((&msg[0..1] /* approximate: byte-string sub, panics off a UTF-8 boundary */)), (&msg[1..msg.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else {
        msg
    }
}

/// Zero-allocation check: does parsed AST contain any vector literal #( ... )?
pub fn xar_has_vec_loop(x: Val) -> Val {
    if pairp(x) {
        let a = head(x);
        if (vecp(a) || (pairp(a) && al_truthy(&(xar_has_vec_loop(a))))) {
            true
        } else {
            xar_has_vec_loop(tail(x))
        }
    } else if vecp(x) {
        true
    } else {
        None
    }
}

/// Push vector elements onto an explicit `#(expr call-depth total-depth)` worklist in O(1) stack.
// local
fn xar_ast_depth_push_vec(v: Val, i: i64, d: i64, t1: i64, stk: Val) -> Val {
    if (i < 0) {
        stk
    } else {
        let el = al_at(v, i);
        xar_ast_depth_push_vec(v, al_wrap((i - 1)), d, t1, (if (pairp(el) || vecp(el)) { cons(vec![el, d, t1], stk) } else { stk }))
    }
}

/// Push compound child `x` onto worklist `stk` at `(d, tot)` if it is a list or vector.
// local
fn xar_ast_depth_push(x: Val, d: i64, tot: i64, stk: Val) -> Val {
    if (pairp(x) || vecp(x)) {
        cons(vec![x, d, tot], stk)
    } else {
        stk
    }
}

/// Push every `(cond ...)` clause onto worklist `stk`: tests increment call depth, clause bodies stay tail-flattened.
// local
fn xar_ast_depth_push_cond(cs: Val, d: i64, t1: i64, stk: Val) -> Val {
    if (!pairp(cs)) {
        xar_ast_depth_push(cs, al_wrap((d + 1)), t1, stk)
    } else {
        let cl = head(cs);
        xar_ast_depth_push_cond(tail(cs), d, t1, if pairp(cl) {
            xar_ast_depth_push(head(cl), al_wrap((d + 1)), t1, xar_ast_depth_push(tail(cl), d, t1, stk))
        } else {
            xar_ast_depth_push(cl, al_wrap((d + 1)), t1, stk)
        })
    }
}

/// Return true when non-flattened AST call depth exceeds `cap` (2048) or total nesting exceeds `tot-cap` (8192) (O(1) stack).
/// Tail-flattened `if`/`cond` bodies, `cons` tails, `quote` payloads, and `#(...)` vectors count against `tot-cap` only.
// local
fn xar_ast_depth_exceeds_p(stk: Val, cap: i64, tot_cap: i64) -> bool {
    if stk.is_none() {
        None
    } else {
        let item = head(stk);
        let x = al_at(item, 0);
        let d = al_at(item, 1);
        let tot = al_at(item, 2);
        let rest = tail(stk);
        if ((d > cap) || (tot > tot_cap)) {
            true
        } else if pairp(x) {
            let a = head(x);
            let b = tail(x);
            if (al_eq(a, sym("if")) &&
                pairp(b) &&
                pairp(tail(b)) &&
                (tail(tail(b)).is_none() || (pairp(tail(tail(b))) && tail(tail(tail(b))).is_none()))) {
                let s1 = if pairp(tail(tail(b))) {
                    xar_ast_depth_push(head(tail(tail(b))), d, al_wrap((tot + 1)), rest)
                } else {
                    rest
                };
                let s2 = xar_ast_depth_push(head(tail(b)), d, al_wrap((tot + 1)), s1);
                let s3 = xar_ast_depth_push(head(b), al_wrap((d + 1)), al_wrap((tot + 1)), s2);
                xar_ast_depth_exceeds_p(s3, cap, tot_cap)
            } else if (al_eq(a, sym("cond")) && pairp(b)) {
                xar_ast_depth_exceeds_p(xar_ast_depth_push_cond(b, d, al_wrap((tot + 1)), rest), cap, tot_cap)
            } else if (al_eq(a, sym("cons")) && pairp(b) && pairp(tail(b)) && tail(tail(b)).is_none()) {
                let s1 = xar_ast_depth_push(head(tail(b)), d, al_wrap((tot + 1)), rest);
                let s2 = xar_ast_depth_push(head(b), al_wrap((d + 1)), al_wrap((tot + 1)), s1);
                xar_ast_depth_exceeds_p(s2, cap, tot_cap)
            } else if (al_eq(a, sym("quote")) && pairp(b) && tail(b).is_none()) {
                xar_ast_depth_exceeds_p(xar_ast_depth_push(head(b), d, al_wrap((tot + 1)), rest), cap, tot_cap)
            } else {
                let s1 = xar_ast_depth_push(b, d, tot, rest);
                let s2 = xar_ast_depth_push(a, al_wrap((d + 1)), al_wrap((tot + 1)), s1);
                xar_ast_depth_exceeds_p(s2, cap, tot_cap)
            }
        } else if vecp(x) {
            xar_ast_depth_exceeds_p(xar_ast_depth_push_vec(x, al_wrap((x.len() - 1)), d, al_wrap((tot + 1)), rest), cap, tot_cap)
        } else {
            xar_ast_depth_exceeds_p(rest, cap, tot_cap)
        }
    }
}

/// Parse Alien source via pure `try-parse-lisp`, enforcing AST nesting caps (2048 call / 8192 total), normalizing vector literals, and
/// lower-casing error text.
pub fn xar_parse_lisp(src: String) -> XarParseRes {
    let r = try_parse_lisp(src);
    if al_eq(al_at(r, 0), sym("ok")) {
        let ast = al_at(r, 1);
        if al_truthy(&(xar_ast_depth_exceeds_p(vec![vec![ast, 0, 0]], 2048, 8192))) {
            cons(None, "AST nesting depth exceeds maximum (2048)")
        } else {
            cons(
                true,
                if ((string_find(src, "#(", 0) < 0) || (!al_truthy(&(xar_has_vec_loop(ast))))) {
                    ast
                } else {
                    xar_vl(ast)
                }
            )
        }
    } else {
        cons(None, xar_lc_first(al_at(r, 1)))
    }
}

/// Reserved Python 3 keywords (including soft keywords `match`/`case`/`type`) that cannot be emitted
/// as bare identifiers.
pub fn xar_kw_py() -> HashMap<Val, Val> {
    xar_list_to_set(vec![
        "False",
        "None",
        "True",
        "and",
        "as",
        "assert",
        "async",
        "await",
        "break",
        "class",
        "continue",
        "def",
        "del",
        "elif",
        "else",
        "except",
        "finally",
        "for",
        "from",
        "global",
        "if",
        "import",
        "in",
        "is",
        "lambda",
        "nonlocal",
        "not",
        "or",
        "pass",
        "raise",
        "return",
        "try",
        "while",
        "with",
        "yield",
        "match",
        "case",
        "type"
    ])
}

/// Reserved JavaScript/TypeScript keywords and strict-mode forbidden identifiers.
pub fn xar_kw_js() -> HashMap<Val, Val> {
    xar_list_to_set(vec![
        "var",
        "let",
        "const",
        "function",
        "return",
        "class",
        "new",
        "delete",
        "in",
        "of",
        "default",
        "switch",
        "case",
        "break",
        "continue",
        "try",
        "catch",
        "finally",
        "throw",
        "typeof",
        "void",
        "this",
        "super",
        "import",
        "export",
        "null",
        "true",
        "false",
        "do",
        "while",
        "for",
        "if",
        "else",
        "with",
        "yield",
        "await",
        "async",
        "enum",
        "interface",
        "package",
        "private",
        "protected",
        "public",
        "static",
        "implements",
        "debugger",
        "arguments",
        "eval",
        "extends",
        "instanceof"
    ])
}

/// Reserved Rust keywords (including strict and reserved-for-future keywords).
pub fn xar_kw_rust() -> HashMap<Val, Val> {
    xar_list_to_set(vec![
        "fn",
        "let",
        "mut",
        "match",
        "if",
        "else",
        "loop",
        "while",
        "for",
        "in",
        "return",
        "struct",
        "enum",
        "impl",
        "trait",
        "pub",
        "use",
        "mod",
        "type",
        "const",
        "static",
        "ref",
        "move",
        "self",
        "Self",
        "super",
        "crate",
        "where",
        "as",
        "break",
        "continue",
        "true",
        "false",
        "async",
        "await",
        "dyn",
        "box",
        "extern",
        "unsafe",
        "abstract",
        "become",
        "do",
        "final",
        "macro",
        "override",
        "priv",
        "try",
        "typeof",
        "unsized",
        "virtual",
        "yield"
    ])
}

/// Return the reserved-keyword map for the selected target language.
pub fn xar_kw_map(lang: String) -> HashMap<Val, Val> {
    if (lang == "py") {
        xar_kw_py()
    } else if al_truthy(&(xar_str_eq2(lang, "js", "ts"))) {
        xar_kw_js()
    } else {
        xar_kw_rust()
    }
}

/// Test whether an ASCII byte is alphanumeric or an underscore.
pub fn xar_is_alnum_or_under(cc: Val) -> Val {
    (
        ((cc >= 97) && (cc <= 122)) ||
        (((cc >= 65) && (cc <= 90)) || (((cc >= 48) && (cc <= 57)) || (cc == 95)))
    )
}

/// Uppercase an ASCII lowercase letter byte while leaving other bytes unchanged.
pub fn xar_cap_cc(cc: Val) -> Val {
    if ((cc >= 97) && (cc <= 122)) {
        bytes_byte(al_wrap((cc - 32)))
    } else {
        bytes_byte(cc)
    }
}

/// Return true for targets that use camelCase identifier sanitization (JS and TS).
pub fn xar_is_camel(lang: Val) -> Val {
    xar_str_eq2(lang, "js", "ts")
}

/// Map Lisp punctuation (`?`, `!`, `+`, `*`, `/`, `<`, `>`, `=`, `.`, `:`) to valid snake_case or
/// camelCase identifier tokens.
pub fn xar_san_special(cc: Val, camel: Val, has_out: Val) -> Val {
    match cc {
        63 => {
            if al_truthy(&(camel)) {
                "P"
            } else {
                "_p"
            }
        }
        33 => {
            if al_truthy(&(camel)) {
                "Bang"
            } else {
                "_bang"
            }
        }
        43 => {
            if al_truthy(&(camel)) {
                "Plus"
            } else {
                "_plus_"
            }
        }
        42 => {
            if al_truthy(&(camel)) {
                "Star"
            } else {
                "_star_"
            }
        }
        47 => {
            if al_truthy(&(camel)) {
                "Div"
            } else {
                "_div_"
            }
        }
        60 => {
            if al_truthy(&(camel)) {
                "Lt"
            } else {
                "_lt_"
            }
        }
        62 => {
            if al_truthy(&(camel)) {
                "Gt"
            } else {
                "_gt_"
            }
        }
        61 => {
            if al_truthy(&(camel)) {
                "Eq"
            } else {
                "_eq_"
            }
        }
        46 => {
            if al_truthy(&(camel)) {
                "Dot"
            } else {
                "_dot_"
            }
        }
        58 => {
            "_"
        }
        _ => {
            if al_truthy(&(has_out)) {
                "_"
            } else {
                "_"
            }
        }
    }
}

/// Tail-recursively sanitize an Alien symbol into a valid snake_case or camelCase identifier, turning
/// `->` into `to`/`_to_`.
pub fn xar_san_loop(s: Val, i: Val, n: Val, seg: Val, camel: Val, cap_next: Val, acc: Val) -> Val {
    if (i >= n) {
        if (acc.is_none() && (seg == 0)) {
            s
        } else {
            bytes_concat(reverse(xar_core_m_flush(s, seg, i, acc)))
        }
    } else {
        let cc = al_at(s, i);
        if ((cc == 45) && (al_wrap((i + 1)) < n) && (al_at(s, al_wrap((i + 1))) == 62)) {
            let acc2 = xar_core_m_flush(s, seg, i, acc);
            let tok = (if al_truthy(&(camel)) { (if acc2.is_none() { "to" } else { "To" }) } else { "_to_" });
            xar_san_loop(s, al_wrap((i + 2)), n, al_wrap((i + 2)), camel, camel, cons(tok, acc2))
        } else if (cc == 45) {
            let acc2 = xar_core_m_flush(s, seg, i, acc);
            if al_truthy(&(camel)) {
                xar_san_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), camel, (!acc2.is_none()), (if acc2.is_none() { cons("_", acc2) } else { acc2 }))
            } else {
                xar_san_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), camel, None, cons("_", acc2))
            }
        } else if al_truthy(&(xar_is_alnum_or_under(cc))) {
            if (al_truthy(&(cap_next)) && (cc >= 97) && (cc <= 122)) {
                let acc2 = xar_core_m_flush(s, seg, i, acc);
                xar_san_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), camel, None, cons(xar_cap_cc(cc), acc2))
            } else {
                xar_san_loop(s, al_wrap((i + 1)), n, seg, camel, None, acc)
            }
        } else {
            let acc2 = xar_core_m_flush(s, seg, i, acc);
            let tok = xar_san_special(cc, camel, (!acc2.is_none()));
            xar_san_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), camel, None, cons(tok, acc2))
        }
    }
}

/// Ensure a sanitized identifier is non-empty, does not start with a digit, and does not collide with
/// a target keyword.
pub fn xar_fix_ident_head(s: Val, kw: Val) -> Val {
    let s1 = (if (s.len() == 0) { "_" } else { s });
    let c0 = al_at(s1, 0);
    let s2 = (if ((c0 >= 48) && (c0 <= 57)) { concat("_", s1) } else { s1 });
    if kw.contains_key(s2) {
        concat(s2, "_")
    } else {
        s2
    }
}

/// Find the byte index of the last `/` in a symbol name, or -1 if none exists.
pub fn xar_last_slash_loop(s: Val, i: Val, n: Val, last: Val) -> Val {
    if (i >= n) {
        last
    } else {
        xar_last_slash_loop(s, al_wrap((i + 1)), n, (if (al_at(s, i) == 47) { i } else { last }))
    }
}

/// Return the `mod/member` split index of a symbol name (its last `/`), or -1 for slash-free names and
/// the division operators `/`, `fx/` and `f64/`.
// local
fn xar_core_m_sym_slash(raw: Val, n: Val) -> Val {
    if ((raw == "/") || (raw == "fx/") || (raw == "f64/") || (bytes_find_byte(raw, 0, 47) < 0)) {
        -1
    } else {
        xar_last_slash_loop(raw, 0, n, -1)
    }
}

/// Split an optional `alias/` qualifier from head symbol HN, returning `(values prefix bare)` with `""` when unqualified.
pub fn xar_bare_head(hn: String) -> Val {
    let n = hn.len();
    let sl = xar_core_m_sym_slash(hn, n);
    if ((sl > 0) && (al_wrap((sl + 1)) < n)) {
        ((&hn[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */), (&hn[al_wrap((sl + 1))..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else {
        ("", hn)
    }
}

/// Split a dotted module path (e.g. `a.b.c`) into its component segment strings.
pub fn xar_split_dot_loop(s: String, i: i64, n: i64, start: i64, acc: XarStrList) -> XarStrList {
    if (i >= n) {
        reverse(cons((&s[start..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc))
    } else if (al_at(s, i) == 46) {
        xar_split_dot_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons((&s[start..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc))
    } else {
        xar_split_dot_loop(s, al_wrap((i + 1)), n, start, acc)
    }
}

/// Sanitize each segment of a dotted module path into a target-valid identifier.
pub fn xar_fmt_mod_segs(segs: XarStrList, lang: String, kw: HashMap<Val, Val>, acc: XarStrList) -> XarStrList {
    if acc.is_none() {
        xar_map_list(segs, (|seg| {
            xar_sanitize_ident(seg, lang, kw)
        }))
    } else {
        xar_append_fast(reverse(acc), xar_map_list(segs, (|seg| {
            xar_sanitize_ident(seg, lang, kw)
        })))
    }
}

/// Render a dotted Alien module path using `::` in Rust and `.` in Python/JS/TS.
pub fn xar_fmt_mod_path(modraw: String, lang: String, kw: HashMap<Val, Val>) -> String {
    let sep = (if (lang == "rust") { "::" } else { "." });
    let segs = xar_split_dot_loop(modraw, 0, modraw.len(), 0, None);
    let fsegs = xar_fmt_mod_segs(segs, lang, kw, None);
    string_join(fsegs, sep)
}

/// Infer the target language (`rust`, `py`, or `ts`) from sentinel keys present in a keyword map.
pub fn xar_kw_lang_from_map(kw: Val) -> Val {
    if kw.contains_key("mut") {
        "rust"
    } else if kw.contains_key("elif") {
        "py"
    } else {
        "ts"
    }
}

/// Sanitize a raw symbol using the precomputed injective mangling override (`mg:`) when available,
/// preserving `_`.
pub fn xar_sanitize_ident(raw: Val, lang: Val, kw: Val) -> Val {
    if (raw == "_") {
        "_"
    } else {
        let sc = kw.get(sym("scache"));
        let hit = (if sc.is_none() { None } else { sc.get(raw) });
        if (!hit.is_none()) {
            hit
        } else {
            let mg = kw.get(concat("mg: ", raw));
            if (!mg.is_none()) {
                mg
            } else {
                xar_sanitize_ident_base(raw, lang, kw)
            }
        }
    }
}

/// `p/m` is a module-qualified reference only when p names a module or import alias declared by the program
/// (the keyword map built by xar-build-mangle carries "qm: <lowercase name>") and the whole symbol is not itself
/// a top-level declaration or one of its helpers ("tl: <lowercase name>", e.g. accessor `|m/s-x|` of struct `|m/s|`).
/// Any other name containing `/` (a def, let or lambda binder such as `a/b`) is an ordinary symbol: `/` is sanitized
/// like every other special char, never turned into `a.b` / `a::b`. Without a mangling table the legacy rule applies.
pub fn xar_qual_prefix_ok(raw: Val, pfx: Val, kw: Val) -> Val {
    (
        (!(al_truthy(&(xar_top_slash_sym_p(raw, kw))))) &&
        ((!kw.contains_key("qm-on")) || kw.contains_key(concat("qm: ", string_downcase(pfx))))
    )
}

/// Test whether a whole symbol was marked as a top-level slash-bearing declaration (or a derived
/// helper of one), so splitting it at the slash would resolve it to the wrong entity.
pub fn xar_top_slash_sym_p(raw: Val, kw: Val) -> Val {
    ((!kw.is_none()) && kw.contains_key(concat("tl: ", string_downcase(raw))))
}

/// Base non-injective identifier sanitizer that splits declared `mod/member` paths and sanitizes bare
/// Lisp names.
pub fn xar_sanitize_ident_base(raw: Val, lang: Val, kw: Val) -> Val {
    if (raw == "_") {
        "_"
    } else {
        let n = raw.len();
        let sl = xar_core_m_sym_slash(raw, n);
        if ((sl > 0) &&
            (al_wrap((sl + 1)) < n) &&
            al_truthy(&(xar_qual_prefix_ok(raw, (&raw[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */), kw)))) {
            let pfx = (&raw[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            let mem = (&raw[al_wrap((sl + 1))..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            let sep = (if (lang == "rust") { "::" } else { "." });
            concat(xar_fmt_mod_path(pfx, lang, kw), sep, xar_sanitize_ident(mem, lang, kw))
        } else {
            let camel = xar_is_camel(lang);
            let base = xar_san_loop(raw, 0, n, 0, camel, None, None);
            let fixed = xar_fix_ident_head(base, kw);
            if ((lang == "rust") && (fixed == "_")) {
                "_wild"
            } else {
                fixed
            }
        }
    }
}

/// Tail-recursively convert an Alien type or variant name into PascalCase, expanding `->` to `To`.
pub fn xar_pascal_loop(s: Val, i: Val, n: Val, cap_next: Val, acc: Val) -> Val {
    if (i >= n) {
        bytes_concat(reverse(acc))
    } else {
        let cc = al_at(s, i);
        if ((cc == 45) && (al_wrap((i + 1)) < n) && (al_at(s, al_wrap((i + 1))) == 62)) {
            xar_pascal_loop(s, al_wrap((i + 2)), n, true, cons("To", acc))
        } else if ((cc == 45) || (cc == 95)) {
            xar_pascal_loop(s, al_wrap((i + 1)), n, true, acc)
        } else if al_truthy(&(xar_is_alnum_or_under(cc))) {
            let ch = (if al_truthy(&(cap_next)) { xar_cap_cc(cc) } else { bytes_byte(cc) });
            xar_pascal_loop(s, al_wrap((i + 1)), n, None, cons(ch, acc))
        } else {
            let tok = xar_san_special(cc, true, (!acc.is_none()));
            xar_pascal_loop(s, al_wrap((i + 1)), n, true, cons(tok, acc))
        }
    }
}

/// Sanitize a raw type or variant name into a keyword-safe PascalCase identifier.
pub fn xar_pascal_ident(raw: Val, kw: Val) -> Val {
    let base = xar_pascal_loop(raw, 0, raw.len(), true, None);
    xar_fix_ident_head(base, kw)
}

/// Sanitize dotted module segments and join them with `_` for flattened single-file Py/JS prefixes.
pub fn xar_mod_flat_segs_loop(segs: XarStrList, lang: String, kw: HashMap<Val, Val>, acc: XarStrList) -> String {
    if segs.is_none() {
        string_join(reverse(acc), "_")
    } else {
        xar_mod_flat_segs_loop(tail(segs), lang, kw, cons(xar_sanitize_ident(head(segs), lang, kw), acc))
    }
}

/// Convert dotted module segments into concatenated PascalCase tokens for flattened Py/JS type
/// prefixes.
pub fn xar_mod_pascal_segs_loop(segs: XarStrList, kw: HashMap<Val, Val>, acc: XarStrList) -> String {
    if segs.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let p = xar_pascal_loop(head(segs), 0, head(segs).len(), true, None);
        xar_mod_pascal_segs_loop(tail(segs), kw, cons(xar_fix_ident_head(p, kw), acc))
    }
}

/// Build the flattened `mod_sub` value prefix used when lowering inline modules into top-level Py/JS
/// code.
pub fn xar_mod_flat_pfx(mlow: String, lang: String, kw: HashMap<Val, Val>) -> String {
    let segs = xar_split_dot_loop(mlow, 0, mlow.len(), 0, None);
    xar_mod_flat_segs_loop(segs, lang, kw, None)
}

/// Build the flattened PascalCase type prefix used when lowering inline module types into Py/JS.
pub fn xar_mod_pascal_pfx(mlow: String, kw: HashMap<Val, Val>) -> String {
    let segs = xar_split_dot_loop(mlow, 0, mlow.len(), 0, None);
    xar_mod_pascal_segs_loop(segs, kw, None)
}

/// Check whether a lowercased module name was declared inline in the current file's symbol table.
pub fn xar_inline_mod_p(mlow: Val, stbl: Val) -> Val {
    ((!stbl.is_none()) && ((!mlow.is_none()) && stbl.contains_key(concat("__inline_mod_", mlow))))
}

/// Check whether a lowercased alias name collides with the root namespace segment of any inline module.
pub fn xar_inline_mod_root_p(alow: Val, stbl: Val) -> Val {
    (
        (!stbl.is_none()) &&
        ((!alow.is_none()) && stbl.contains_key(concat("__inline_mod_root_", alow)))
    )
}

/// Resolve a TypeScript qualified `alias/member` reference to its effective prefix (`alias` rename for
/// disambiguated external ES imports, or full `a.b` namespace path when an inline alias collides with
/// an inline module root).
pub fn xar_ts_resolve_alias_pfx(raw: Val, env: Val, stbl: Val) -> Val {
    if (env.is_none() || stbl.is_none()) {
        (None, None)
    } else {
        let n = raw.len();
        let sl = xar_core_m_sym_slash(raw, n);
        if ((sl > 0) &&
            (al_wrap((sl + 1)) < n) &&
            (!(al_truthy(&(xar_top_slash_sym_p(raw, xar_env_kw(env))))))) {
            let pfx = string_downcase((&raw[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
            let mem = (&raw[al_wrap((sl + 1))..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            let al = xar_env_aliases(env);
            let ts_al = (if al.is_none() { None } else { al.get(concat("__ts_alias_", pfx)) });
            if (!ts_al.is_none()) {
                (ts_al, mem)
            } else {
                let tm = (if al.is_none() { None } else { al.get(pfx) });
                if ((!tm.is_none()) &&
                    al_truthy(&(xar_inline_mod_p(tm, stbl))) &&
                    al_truthy(&(xar_inline_mod_root_p(pfx, stbl)))) {
                    (xar_fmt_mod_path(tm, "ts", xar_env_kw(env)), mem)
                } else {
                    (None, None)
                }
            }
        } else {
            (None, None)
        }
    }
}

/// Check whether an inline module defines a given value/function/accessor symbol.
pub fn xar_mod_has_def_p(mlow: Val, syml: Val, stbl: Val) -> Val {
    if (!stbl.is_none()) {
        if (!mlow.is_none()) {
            {
                let md = stbl.get(concat("__mod_defs_", mlow));
                ((!md.is_none()) && md.contains_key(syml))
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Check whether an inline module declares a given struct, type alias, or algebraic data type/variant.
pub fn xar_mod_has_type_p(mlow: Val, syml: Val, stbl: Val) -> Val {
    (
        (!stbl.is_none()) &&
        ((!mlow.is_none()) && stbl.contains_key(concat("__mod_type_", mlow, "/", syml)))
    )
}

/// Return true when a raw type/variant name was declared directly at top level (never a module member).
pub fn xar_top_type_p(raw: Val, stbl: Val) -> Val {
    ((!stbl.is_none()) && stbl.contains_key(concat("__top_type_", string_downcase(raw))))
}

/// Resolve a qualified, module-local, or unqualified-imported symbol to its owning inline module and
/// bare member name.
pub fn xar_resolve_mod_sym(raw: Val, is_type: Val, env: Val, stbl: Val) -> Val {
    if stbl.is_none() {
        (None, None)
    } else {
        let low = string_downcase(raw);
        let cm = xar_env_curmod(env);
        if (al_truthy(&(is_type)) && al_truthy(&(xar_mod_has_type_p(cm, low, stbl)))) {
            (cm, raw)
        } else {
            let n = raw.len();
            let sl = xar_core_m_sym_slash(raw, n);
            if ((sl > 0) && (al_wrap((sl + 1)) < n)) {
                let pfx = string_downcase((&raw[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
                let mem = (&raw[al_wrap((sl + 1))..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                let al = xar_env_aliases(env);
                let tm = (if al.is_none() { pfx } else { al_map_get_or(al, pfx, pfx) });
                if (al_truthy(&(xar_inline_mod_p(tm, stbl))) &&
                    (!(al_truthy(&(xar_top_slash_sym_p(raw, xar_env_kw(env)))))) &&
                    (!(al_truthy(&(is_type)) &&
                        (!(al_truthy(&(xar_mod_has_type_p(tm, string_downcase(mem), stbl))))) &&
                        al_truthy(&(xar_top_type_p(raw, stbl)))))) {
                    (tm, mem)
                } else {
                    (None, None)
                }
            } else {
                let hit_cm = if al_truthy(&(is_type)) {
                    xar_mod_has_type_p(cm, low, stbl)
                } else {
                    xar_mod_has_def_p(cm, low, stbl)
                };
                if al_truthy(&(hit_cm)) {
                    (cm, raw)
                } else {
                    let uq = xar_env_unqual(env);
                    let tm = (if uq.is_none() { None } else { uq.get(low) });
                    if al_truthy(&(xar_inline_mod_p(tm, stbl))) {
                        (tm, raw)
                    } else {
                        (None, None)
                    }
                }
            }
        }
    }
}

/// Return the collision-resolved `__pascal_<key>` base recorded by the pre-scan, or NAME's plain
/// PascalCase spelling when the symbol table has no entry.
// local
fn xar_core_m_pascal_base(stbl: Val, key: Val, name: Val) -> Val {
    let hit = (if stbl.is_none() { None } else { stbl.get(concat("__pascal_", key)) });
    if hit.is_none() {
        xar_pascal_loop(name, 0, name.len(), true, None)
    } else {
        hit
    }
}

/// Look up the PascalCase base the enclosing inline module declared for a type name, or nil outside a
/// module or when the module declares no such type.
// local
fn xar_core_m_curmod_pascal(raw: Val, env: Val, stbl: Val) -> Val {
    let cm = (if env.is_none() { None } else { xar_env_curmod(env) });
    if ((!cm.is_none()) && (!stbl.is_none())) {
        stbl.get(concat("__pascal_", cm, "/", string_downcase(raw)))
    } else {
        None
    }
}

/// Resolve a type/variant name to its collision-free PascalCase identifier, prefixing inline-module
/// types in Py/JS and honoring module-local declaration casing and colliding TS namespace aliases.
pub fn xar_lookup_pascal_in(raw: Val, env: Val, stbl: Val, kw: Val, lang: Val) -> Val {
    if al_truthy(&(xar_str_eq2(lang, "py", "js"))) {
        let (tmod, mem) = xar_resolve_mod_sym(raw, true, env, stbl);
        if (!tmod.is_none()) {
            let mbase = xar_core_m_pascal_base(stbl, concat(tmod, "/", string_downcase(mem)), mem);
            xar_fix_ident_head(concat(xar_mod_pascal_pfx(tmod, kw), "__", mbase), kw)
        } else {
            xar_lookup_pascal(raw, stbl, kw)
        }
    } else if (lang == "ts") {
        let hit_cm = xar_core_m_curmod_pascal(raw, env, stbl);
        if (!hit_cm.is_none()) {
            xar_fix_ident_head(hit_cm, kw)
        } else if al_truthy(&(xar_top_type_p(raw, stbl))) {
            xar_lookup_pascal(raw, stbl, kw)
        } else {
            let (tpfx, mem) = xar_ts_resolve_alias_pfx(raw, env, stbl);
            if (!tpfx.is_none()) {
                let al = xar_env_aliases(env);
                let sl = xar_last_slash_loop(raw, 0, raw.len(), -1);
                let pfx_low = string_downcase((&raw[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
                let tm = (if al.is_none() { None } else { al.get(pfx_low) });
                let qlow = (if tm.is_none() { string_downcase(mem) } else { concat(tm, "/", string_downcase(mem)) });
                let mbase = xar_core_m_pascal_base(stbl, qlow, mem);
                concat(tpfx, ".", xar_fix_ident_head(mbase, kw))
            } else {
                xar_lookup_pascal(raw, stbl, kw)
            }
        }
    } else {
        let hit_cm = xar_core_m_curmod_pascal(raw, env, stbl);
        if (!hit_cm.is_none()) {
            xar_fix_ident_head(hit_cm, kw)
        } else {
            xar_lookup_pascal(raw, stbl, kw)
        }
    }
}

/// Look up a type or variant's collision-resolved PascalCase name in the symbol table, supporting
/// `mod/Type` paths only when the prefix is a declared module/alias and the name is not a top-level bare type.
pub fn xar_lookup_pascal(raw: Val, stbl: Val, kw: Val) -> Val {
    let n = raw.len();
    let sl = xar_core_m_sym_slash(raw, n);
    if ((sl > 0) &&
        (al_wrap((sl + 1)) < n) &&
        al_truthy(&(xar_qual_prefix_ok(raw, (&raw[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */), kw))) &&
        (!(al_truthy(&(xar_top_type_p(raw, stbl)))))) {
        let pfx = (&raw[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        let mem = (&raw[al_wrap((sl + 1))..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        let lang = xar_kw_lang_from_map(kw);
        let sep = (if (lang == "rust") { "::" } else { "." });
        let mbase = xar_core_m_pascal_base(stbl, string_downcase(raw), mem);
        concat(xar_fmt_mod_path(pfx, lang, kw), sep, xar_fix_ident_head(mbase, kw))
    } else {
        xar_fix_ident_head(xar_core_m_pascal_base(stbl, string_downcase(raw), raw), kw)
    }
}

/// Scope env: (vec rmap used kw curmod aliases unqual)
/// Create a fresh scope environment initialized with the target language's plain keyword map.
pub fn xar_env_empty(lang: Val) -> Val {
    vec![HashMap::new(), HashMap::new(), xar_kw_map(lang), None, HashMap::new(), HashMap::new()]
}

/// Create a fresh scope environment initialized with the program's injective-mangled keyword map from
/// the symbol table.
pub fn xar_env_empty_s(lang: Val, stbl: Val) -> Val {
    vec![HashMap::new(), HashMap::new(), xar_stbl_kw(stbl, lang), None, HashMap::new(), HashMap::new()]
}

/// Read the raw-symbol-to-rendered-identifier rename map from a scope environment vector.
pub fn xar_env_rmap(env: Vec<Val>) -> Val {
    al_at(env, 0)
}

/// Read the set of rendered identifiers already bound in the current lexical scope.
pub fn xar_env_used(env: Vec<Val>) -> Val {
    al_at(env, 1)
}

/// Read the keyword and injective-mangling table from a scope environment vector.
pub fn xar_env_kw(env: Vec<Val>) -> Val {
    al_at(env, 2)
}

/// Read the enclosing inline module name (or nil at top level) from a scope environment.
pub fn xar_env_curmod(env: Vec<Val>) -> Val {
    al_vec_get_or(env, 3, None)
}

/// Read the import-alias map (`alias -> module`) from a scope environment.
pub fn xar_env_aliases(env: Vec<Val>) -> Val {
    al_vec_get_or(env, 4, None)
}

/// Read the unqualified-import map (`member -> module`) from a scope environment.
pub fn xar_env_unqual(env: Vec<Val>) -> Val {
    al_vec_get_or(env, 5, None)
}

/// Return a copy of the scope environment updated with a new module context, import aliases, and
/// unqualified imports.
pub fn xar_env_with_mod(env: Vec<Val>, curmod: Val, aliases: Val, unqual: Val) -> Vec<Val> {
    vec![xar_env_rmap(env), xar_env_used(env), xar_env_kw(env), curmod, aliases, unqual]
}

/// Return a copy of the scope environment with an updated set of used rendered names.
pub fn xar_env_with_used(env: Vec<Val>, used: Val) -> Vec<Val> {
    vec![
        xar_env_rmap(env),
        used,
        xar_env_kw(env),
        xar_env_curmod(env),
        xar_env_aliases(env),
        xar_env_unqual(env)
    ]
}

/// Merge a list of rendered identifier names into a `used` set to prevent inner shadow collisions.
pub fn xar_merge_used_loop(ks: XarStrList, dst: XarStrSet) -> XarStrSet {
    if ks.is_none() {
        dst
    } else {
        xar_merge_used_loop(tail(ks), map_put(dst, head(ks), true))
    }
}

/// Pick the lowest unused `base_N` suffix that collides with neither local bindings nor program-wide
/// mangled names.
pub fn xar_env_fresh_loop(base: Val, k: Val, used: Val, kw: Val) -> Val {
    let cand = concat(base, "_", k.to_string());
    if (used.contains_key(cand) || kw.contains_key(concat("out: ", cand))) {
        xar_env_fresh_loop(base, al_wrap((k + 1)), used, kw)
    } else {
        cand
    }
}

/// Allocate a lexical binder in the scope environment, deduplicating shadows and renaming away from
/// renderer-internal names.
pub fn xar_env_alloc(raw_sym: Val, env: Val, lang: Val, dedup_always: Val) -> Val {
    let raw = (if symbolp(raw_sym) { raw_sym.to_string() } else { "_v" });
    let kw = xar_env_kw(env);
    let base = xar_sanitize_ident(raw, lang, kw);
    let rmap = xar_env_rmap(env);
    let used = xar_env_used(env);
    let need_fresh = al_or(
        if al_truthy(&(al_or(xar_is_camel(lang), || dedup_always))) {
            used.contains_key(base)
        } else {
            None
        },
        || al_or(
            (if al_truthy(&(dedup_always)) { used.contains_key(base) } else { None }),
            || kw.contains_key(concat("int: ", base))
        )
    );
    let chosen = (if al_truthy(&(need_fresh)) { xar_env_fresh_loop(base, 2, used, kw) } else { base });
    let nrmap = map_put(rmap, raw, chosen);
    let nused = map_put(map_put(used, chosen, true), concat("__xar_loc_", raw), true);
    (chosen, vec![nrmap, nused, kw, xar_env_curmod(env), xar_env_aliases(env), xar_env_unqual(env)])
}

/// Collect the `__xar_loc_*` shadow markers from a `used` map so a rebuilt body scope keeps knowing
/// which raw names a binder masks.
pub fn xar_env_loc_marks_loop(ks: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else if ((head(ks).len() >= 10) &&
        ((&head(ks)[0..10] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__xar_loc_")) {
        xar_env_loc_marks_loop(tail(ks), cons(head(ks), acc))
    } else {
        xar_env_loc_marks_loop(tail(ks), acc)
    }
}

/// Return the `__xar_loc_*` marker keys of a `used` map.
pub fn xar_env_loc_marks(used: Val) -> Val {
    if used.is_none() {
        None
    } else {
        xar_env_loc_marks_loop(map_keys(used), None)
    }
}

/// Allocate a binder like `xar-env-alloc`, keeping wildcard `_` unrenamed unless deduplication is
/// forced.
pub fn xar_env_alloc_wild(raw_sym: Val, env: Val, lang: Val, dedup_always: Val) -> Val {
    let raw = (if symbolp(raw_sym) { raw_sym.to_string() } else { "_" });
    if ((raw == "_") && (!al_truthy(&(dedup_always)))) {
        ("_", env)
    } else {
        xar_env_alloc(raw_sym, env, lang, dedup_always)
    }
}

/// Resolve a symbol reference through lexical renames and module scoping, optionally qualifying a
/// bare Rust trait method with an unambiguous bound in scope.
pub fn xar_env_lookup_in_opt(raw: Val, env: Val, stbl: Val, lang: Val, qual_bound: bool) -> Val {
    let hit = xar_env_rmap(env).get(raw);
    if (al_truthy(&(hit)) && (!((lang == "rust") && (hit == "_")))) {
        hit
    } else if al_truthy(&(xar_str_eq2(lang, "py", "js"))) {
        let (tmod, mem) = xar_resolve_mod_sym(raw, None, env, stbl);
        if (!tmod.is_none()) {
            let kw = xar_env_kw(env);
            xar_fix_ident_head(concat(xar_mod_flat_pfx(tmod, lang, kw), "__", xar_sanitize_ident(mem, lang, kw)), kw)
        } else {
            xar_sanitize_ident(raw, lang, xar_env_kw(env))
        }
    } else if (lang == "ts") {
        let (tpfx, mem) = xar_ts_resolve_alias_pfx(raw, env, stbl);
        if (!tpfx.is_none()) {
            let kw = xar_env_kw(env);
            concat(tpfx, ".", xar_sanitize_ident(mem, "ts", kw))
        } else {
            let kw = xar_env_kw(env);
            let low = string_downcase(raw);
            let cm = xar_env_curmod(env);
            let uq = xar_env_unqual(env);
            let has_tr = ((!stbl.is_none()) && stbl.contains_key("__has_traits"));
            let tm = (if (uq.is_none() || (!al_truthy(&(has_tr)))) { None } else { uq.get(low) });
            let cm_tkey = if (al_truthy(&(has_tr)) && (!cm.is_none())) {
                xar_method_trait(concat(cm, "/", low), stbl)
            } else {
                None
            };
            let cm_ext_fwd = if (!cm_tkey.is_none()) {
                {
                    let recs = xar_trait_impl_recs(cm_tkey, stbl);
                    ((!recs.is_none()) && (!(xar_impl_rec_mod(xar_list_last(recs)) == cm)))
                }
            } else {
                None
            };
            if ((!tm.is_none()) && al_truthy(&(xar_inline_mod_p(tm, stbl)))) {
                concat(xar_fmt_mod_path(tm, "ts", kw), ".", xar_sanitize_ident(raw, "ts", kw))
            } else if al_truthy(&(cm_ext_fwd)) {
                concat(xar_fmt_mod_path(cm, "ts", kw), ".", xar_sanitize_ident(raw, "ts", kw))
            } else {
                xar_sanitize_ident(raw, lang, kw)
            }
        }
    } else if (lang == "rust") {
        let kw = xar_env_kw(env);
        let id = xar_sanitize_ident(raw, lang, kw);
        let tv = (if al_truthy(&(qual_bound)) { xar_cur_bound_tv_in(raw, env, stbl) } else { None });
        let cm = xar_env_curmod(env);
        if (!tv.is_none()) {
            concat(tv, "::", xar_sanitize_ident(xar_key_base(raw), lang, kw))
        } else if (id == "_") {
            "_wild"
        } else if ((!cm.is_none()) &&
            (!stbl.is_none()) &&
            stbl.contains_key("__has_traits") &&
            (bytes_find_byte(raw, 0, 47) < 0) &&
            (!(al_truthy(&(xar_mod_has_def_p(cm, string_downcase(raw), stbl))))) &&
            al_truthy(&({
                let (tl, mlow) = xar_method_trait_in(raw, env, stbl);
                if (!tl.is_none()) {
                    if (xar_trait_key_mod(tl, stbl)).is_none() {
                        xar_trait_owns_method_p(tl, mlow, stbl)
                    } else {
                        None
                    }
                } else {
                    None
                }
            }))) {
            concat("crate::", id)
        } else {
            id
        }
    } else {
        xar_sanitize_ident(raw, lang, xar_env_kw(env))
    }
}

/// Resolve a symbol reference through lexical renames first, then inline-module flattening (Py/JS) or
/// colliding TS namespace alias expansion, then base sanitization.
pub fn xar_env_lookup_in(raw: Val, env: Val, stbl: Val, lang: Val) -> Val {
    xar_env_lookup_in_opt(raw, env, stbl, lang, true)
}

/// Look up a symbol's rendered identifier in the current lexical environment without inline-module
/// resolution.
pub fn xar_env_lookup(sym_2: Val, env: Val, lang: Val) -> Val {
    xar_env_lookup_in(sym_2.to_string(), env, None, lang)
}

/// Look up a raw symbol string's rendered identifier in the current lexical environment.
pub fn xar_env_lookup_str(raw: Val, env: Val, lang: Val) -> Val {
    xar_env_lookup_in(raw, env, None, lang)
}

/// Exclude the reader's two distinguished constants from identifier mangling.
// local
fn xar_mangle_symbol_p(x: Val) -> bool {
    (symbolp(x) && ((!x.is_none()) && (!(al_eq(x, true)))))
}

/// Walk list spines directly, saving a continuation only for a compound child with remaining siblings.
// local
// !unique: seen: (!map any bool)
fn xar_collect_syms(x: Val, stk: Vec<Val>, seen: HashMap<Val, bool>, acc: XarStrList) -> XarStrList {
    if pairp(x) {
        let head_2 = head(x);
        let tail_2 = tail(x);
        if (pairp(head_2) || vecp(head_2)) {
            xar_collect_syms(head_2, (if tail_2.is_none() { stk } else { cons(tail_2, stk) }), seen, acc)
        } else if (al_truthy(&(xar_mangle_symbol_p(head_2))) && (!seen.contains_key(head_2))) {
            xar_collect_syms(tail_2, stk, map_put(seen, head_2, true), cons(head_2.to_string(), acc))
        } else {
            xar_collect_syms(tail_2, stk, seen, acc)
        }
    } else if vecp(x) {
        xar_collect_syms(xar_vec_to_list(x), stk, seen, acc)
    } else {
        let found = (if al_truthy(&(xar_mangle_symbol_p(x))) { (!seen.contains_key(x)) } else { None });
        if stk.is_none() {
            reverse((if al_truthy(&(found)) { cons(x.to_string(), acc) } else { acc }))
        } else if al_truthy(&(found)) {
            xar_collect_syms(head(stk), tail(stk), map_put(seen, x, true), cons(x.to_string(), acc))
        } else {
            xar_collect_syms(head(stk), tail(stk), seen, acc)
        }
    }
}

/// Find the lowest `base_N` candidate unused by both already-assigned names and every symbol's base
/// form.
pub fn xar_mangle_fresh(base: String, k: i64, taken: HashMap<Val, Val>, bases: XarStrSet) -> String {
    let cand = concat(base, "_", k.to_string());
    if (taken.contains_key(cand) || bases.contains_key(cand)) {
        xar_mangle_fresh(base, al_wrap((k + 1)), taken, bases)
    } else {
        cand
    }
}

/// Seed the taken-name table with all `al_*` runtime helper names so user identifiers never shadow
/// emitted helpers.
pub fn xar_mangle_reserved(lang: String) -> HashMap<Val, Val> {
    xar_list_to_set(xar_helper_names())
}

/// Identifiers the renderer itself emits (quote/cons helpers, prelude names, host-language builtins it calls). A user
/// name that sanitizes onto one of them is renamed (`sym` -> `sym_2`), so user code can never capture or forge a helper;
/// the builtin that legitimately owns the name (not defined by the program) keeps it.
pub fn xar_internal_names() -> XarStrSet {
    xar_list_to_set(vec![
        "sym",
        "cons",
        "head",
        "tail",
        "concat",
        "apply",
        "isStruct",
        "raise_err",
        "catch_return",
        "return_val",
        "string_to_symbol",
        "map_put",
        "map_del",
        "force",
        "par_let",
        "parLet",
        "print",
        "str",
        "int",
        "list",
        "sum",
        "max",
        "min",
        "abs",
        "len",
        "isinstance",
        "float",
        "bool",
        "range",
        "dict",
        "set",
        "tuple",
        "String",
        "Number",
        "BigInt",
        "Math",
        "Array",
        "Map",
        "Error",
        "Object",
        "TextEncoder",
        "TextDecoder",
        "Float32Array",
        "Float64Array",
        "Int32Array",
        "Uint8Array",
        "Infinity",
        "NaN",
        "undefined",
        "vec",
        "Vec",
        "Some",
        "None",
        "Ok",
        "Err",
        "Box",
        "Val",
        "Option",
        "Result",
        "String",
        "f64",
        "i64",
        "AlienTruthy",
        "is_alien_truthy",
        "alien_truthy_always"
    ])
}

/// Record every final program-wide mangled identifier under `out: <name>` so local fresh-name
/// allocation avoids them.
pub fn xar_mangle_marks(ks: XarStrList, kw: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if ks.is_none() {
        kw
    } else {
        xar_mangle_marks(tail(ks), map_put(kw, concat("out: ", head(ks)), true))
    }
}

/// Names of top-level defs (raw), anywhere in the program including module bodies.
pub fn xar_user_defs_loop(stk: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else {
        let f = head(stk);
        let rest = tail(stk);
        if (!(pairp(f) && symbolp(head(f)))) {
            xar_user_defs_loop(rest, acc)
        } else if ((al_eq(head(f), sym("def")) ||
                al_eq(head(f), sym("defun")) ||
                al_eq(head(f), sym("def-")) ||
                al_eq(head(f), sym("defun-local"))) &&
            pairp(tail(f)) &&
            al_truthy(&(xar_fn_hdr_p(head(tail(f)))))) {
            let (_fsym, fraw, _tps) = xar_split_fn_hdr(head(tail(f)));
            xar_user_defs_loop(rest, map_put(acc, fraw, true))
        } else if (al_eq(head(f), sym("defmacro")) && pairp(tail(f)) && symbolp(head(tail(f)))) {
            xar_user_defs_loop(rest, map_put(acc, head(tail(f)).to_string(), true))
        } else if (al_eq(head(f), sym("module")) && pairp(tail(f))) {
            xar_user_defs_loop(xar_append_fast(tail(tail(f)), rest), acc)
        } else {
            xar_user_defs_loop(rest, acc)
        }
    }
}

/// Declared module names and import aliases (lowercase), for the `p/m` qualification rule.
pub fn xar_qual_mods_loop(stk: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else {
        let f = head(stk);
        let rest = tail(stk);
        if (!(pairp(f) && symbolp(head(f)) && pairp(tail(f)) && symbolp(head(tail(f))))) {
            xar_qual_mods_loop(rest, acc)
        } else if al_eq(head(f), sym("module")) {
            xar_qual_mods_loop(xar_append_fast(tail(tail(f)), rest), map_put(acc, concat("qm: ", string_downcase(head(tail(f)).to_string())), true))
        } else if al_eq(head(f), sym("import")) {
            let (has_al, alias, _ho, _on) = xar_parse_import_opts(tail(tail(f)), None, None, None, None);
            let a1 = map_put(acc, concat("qm: ", string_downcase(head(tail(f)).to_string())), true);
            xar_qual_mods_loop(rest, if (al_truthy(&(has_al)) && symbolp(alias)) {
                map_put(a1, concat("qm: ", string_downcase(alias.to_string())), true)
            } else {
                a1
            })
        } else {
            xar_qual_mods_loop(rest, acc)
        }
    }
}

/// Insert a list of keys into a map under a shared string prefix (e.g. `int: ` for internal names).
pub fn xar_mangle_marks_pfx(ks: XarStrList, pfx: String, kw: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if ks.is_none() {
        kw
    } else {
        xar_mangle_marks_pfx(tail(ks), pfx, map_put(kw, concat(pfx, head(ks)), true))
    }
}

/// Precompute sanitized target-language base identifiers in one pass, returning both the occupied base set and raw-to-base map for collision avoidance.
pub fn xar_mangle_bases_and_map(names: XarStrList, lang: String, kw: HashMap<Val, Val>, bases: XarStrSet, bmap: XarStrMap) -> Val {
    if names.is_none() {
        (bases, bmap)
    } else {
        let raw = head(names);
        let b = xar_sanitize_ident_base(raw, lang, kw);
        xar_mangle_bases_and_map(tail(names), lang, kw, map_put(bases, b, true), map_put(bmap, raw, b))
    }
}

/// Assign injective `mg:` renames across all program symbols while allowing non-redefined builtins to
/// keep internal host names.
pub fn xar_mangle_assign2(names: XarStrList, lang: String, kw: HashMap<Val, Val>, bases: XarStrSet, bmap: XarStrMap, taken: HashMap<Val, Val>, ov: XarStrMap, scache: XarStrMap, udefs: XarStrSet, inames: XarStrSet) -> Val {
    if names.is_none() {
        (taken, ov, scache)
    } else {
        let raw = head(names);
        let b = bmap.get(raw);
        let owner_ok = ((taken.get(b) == sym("internal")) && udefs.get(raw).is_none());
        let cacheable = (bytes_find_byte(raw, 0, 47) < 0);
        if ((raw == "_") || (!taken.contains_key(b)) || al_truthy(&(owner_ok))) {
            xar_mangle_assign2(tail(names), lang, kw, bases, bmap, map_put(taken, b, raw), ov, (if al_truthy(&(cacheable)) { map_put(scache, raw, b) } else { scache }), udefs, inames)
        } else {
            let cand = xar_mangle_fresh(b, 2, taken, bases);
            xar_mangle_assign2(tail(names), lang, kw, bases, bmap, map_put(taken, cand, raw), map_put(ov, concat("mg: ", raw), cand), (if al_truthy(&(cacheable)) { map_put(scache, raw, cand) } else { scache }), udefs, inames)
        }
    }
}

/// Tag renderer-internal and host-builtin names in the taken map so user defs colliding with them get
/// renamed.
pub fn xar_mark_internal(ks: XarStrList, taken: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if ks.is_none() {
        taken
    } else {
        xar_mark_internal(tail(ks), map_put(taken, head(ks), sym("internal")))
    }
}

/// Record one `tl:` mark for a slash-bearing top-level name, unless the module its prefix names
/// defines that exact member itself, so genuine `module/member` references keep splitting.
pub fn xar_top_slash_mark_one(nm: Val, stbl: Val, kw: Val) -> Val {
    let low = string_downcase(nm);
    let n = low.len();
    let sl = xar_last_slash_loop(low, 0, n, -1);
    if ((sl > 0) &&
        (al_wrap((sl + 1)) < n) &&
        (!(al_truthy(&(xar_mod_has_def_p((&low[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */), (&low[al_wrap((sl + 1))..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */), stbl))))) &&
        (!(al_truthy(&(xar_mod_has_type_p((&low[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */), (&low[al_wrap((sl + 1))..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */), stbl)))))) {
        map_put(kw, concat("tl: ", low), true)
    } else {
        kw
    }
}

/// Mark a top-level struct's field accessors and updaters (`X-field`, `X-with-field`) so they stay
/// whole names when the struct's own name contains a slash.
pub fn xar_top_slash_field_marks(base: Val, fields: Val, stbl: Val, kw: Val) -> Val {
    if fields.is_none() {
        kw
    } else {
        let f = string_downcase(head(fields).to_string());
        xar_top_slash_field_marks(base, tail(fields), stbl, xar_top_slash_mark_one(concat(base, "-with-", f), stbl, xar_top_slash_mark_one(concat(base, "-", f), stbl, kw)))
    }
}

/// Walk the symbol table and mark every slash-bearing top-level declaration plus its derived
/// `make-`/`-p`/field helpers, so `|m/s-x|` reads as an accessor of top-level `|m/s|`, not module `m`.
pub fn xar_top_slash_marks_loop(ks: Val, stbl: Val, kw: Val) -> Val {
    if ks.is_none() {
        kw
    } else {
        let k = head(ks);
        if ((k.len() > 11) &&
            ((&k[0..11] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__top_type_") &&
            (xar_last_slash_loop(k, 11, k.len(), -1) > 0)) {
            let base = (&k[11..k.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            let kw1 = xar_top_slash_mark_one(base, stbl, kw);
            let kw2 = xar_top_slash_mark_one(concat("make-", base), stbl, kw1);
            let kw3 = xar_top_slash_mark_one(concat(base, "-p"), stbl, kw2);
            xar_top_slash_marks_loop(tail(ks), stbl, xar_top_slash_field_marks(base, stbl.get(base), stbl, kw3))
        } else {
            xar_top_slash_marks_loop(tail(ks), stbl, kw)
        }
    }
}

/// Seed a keyword table with the program's top-level slash-name marks before any identifier is
/// sanitized, so mangling and rendering agree on which names are module-qualified.
pub fn xar_top_slash_marks(stbl: Val, kw: Val) -> Val {
    if stbl.is_none() {
        kw
    } else {
        xar_top_slash_marks_loop(map_keys(stbl), stbl, kw)
    }
}

/// Collect the raw `make-<struct>` constructor names the Rust backend synthesizes. They never appear as symbols in
/// the source, so without them the mangling table is not injective over the names actually emitted: `(struct a-b ...)`
/// beside `(struct a_b ...)`, or `(struct point ...)` beside a user `make_point` def, would collide on one `pub fn`.
pub fn xar_synth_ctor_names(stk: Val, seen: Val, acc: Val) -> Val {
    if stk.is_none() {
        reverse(acc)
    } else {
        let f = head(stk);
        let rest = tail(stk);
        if (!(pairp(f) && symbolp(head(f)))) {
            xar_synth_ctor_names(rest, seen, acc)
        } else if (al_eq(head(f), sym("module")) && pairp(tail(f))) {
            xar_synth_ctor_names(xar_append_fast(tail(tail(f)), rest), seen, acc)
        } else if ((al_eq(head(f), sym("struct")) || al_eq(head(f), sym("defstruct"))) && pairp(tail(f))) {
            let (_ssym, sraw, _tps) = xar_split_type_hdr(head(tail(f)));
            let nm = concat("make-", sraw);
            if ((sraw.len() == 0) || seen.contains_key(nm)) {
                xar_synth_ctor_names(rest, seen, acc)
            } else {
                xar_synth_ctor_names(rest, map_put(seen, nm, true), cons(nm, acc))
            }
        } else {
            xar_synth_ctor_names(rest, seen, acc)
        }
    }
}

/// Build the seen-set of already-collected program symbols so a synthesized constructor name is never mangled twice.
pub fn xar_name_set(names: XarStrList, acc: XarStrSet) -> XarStrSet {
    if names.is_none() {
        acc
    } else {
        xar_name_set(tail(names), map_put(acc, head(names), true))
    }
}

/// Build the per-target keyword + injective-mangling table (`qm:`, `tl:`, `int:`, `mg:`, `out:`) for
/// an entire parsed program.
pub fn xar_build_mangle(forms: Val, lang: String, stbl: Val) -> HashMap<Val, Val> {
    let kw00 = map_put(xar_kw_map(lang), "qm-on", true);
    let kw0 = xar_top_slash_marks(stbl, xar_merge_map(kw00, xar_qual_mods_loop(forms, HashMap::new())));
    let names0 = xar_collect_syms(forms, None, HashMap::new(), None);
    let names = if (lang == "rust") {
        xar_append_fast(names0, xar_synth_ctor_names(forms, xar_name_set(names0, HashMap::new()), None))
    } else {
        names0
    };
    let udefs = xar_user_defs_loop(forms, HashMap::new());
    let inames = xar_internal_names();
    let taken0 = xar_mark_internal(map_keys(inames), xar_mangle_reserved(lang));
    let kw1 = xar_mangle_marks_pfx(map_keys(inames), "int: ", kw0);
    let (bases, bmap) = xar_mangle_bases_and_map(names, lang, kw0, HashMap::new(), HashMap::new());
    let (taken, ov, scache) = xar_mangle_assign2(names, lang, kw0, bases, bmap, taken0, HashMap::new(), HashMap::new(), udefs, inames);
    map_put(xar_mangle_marks(map_keys(taken), xar_merge_map(kw1, ov)), sym("scache"), scache)
}

/// Return a map containing all entries of the base map overlaid with entries from an extra map.
pub fn xar_merge_map<K, V>(m: HashMap<K, V>, extra: HashMap<K, V>) -> HashMap<K, V> {
    xar_merge_keys(m, extra, map_keys(extra))
}

/// Tail-recursively copy a key list from an overlay map into a target map.
pub fn xar_merge_keys<K, V>(m: HashMap<K, V>, extra: HashMap<K, V>, ks: Vec<K>) -> HashMap<K, V> {
    if ks.is_none() {
        m
    } else {
        xar_merge_keys(map_put(m, head(ks), extra.get(head(ks))), extra, tail(ks))
    }
}

/// Keyword map for LANG that carries the program's mangling table (falls back to plain).
pub fn xar_stbl_kw(stbl: Val, lang: String) -> HashMap<Val, Val> {
    let k = (if stbl.is_none() { None } else { stbl.get(concat("__kw_", lang)) });
    if k.is_none() {
        xar_kw_map(lang)
    } else {
        k
    }
}

/// Type / variant names go through PascalCase, which is not injective either
/// (`foo-bar` and `foo_bar` -> FooBar).  Disambiguate with a numeric suffix.
/// Check whether a symbol-table key is a recorded PascalCase type or variant entry (`__pascal_*`).
pub fn xar_pascal_key_p(k: String) -> bool {
    (
        (k.len() > 9) &&
        ((&k[0..9] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__pascal_")
    )
}

/// Extract the unqualified lowercased type/variant name from a `__pascal_*` symbol-table key,
/// preserving slashes inside top-level bare symbols while stripping inline module prefixes.
pub fn xar_pascal_ulow(k: String, stbl: HashMap<Val, Val>) -> String {
    let low = (&k[9..k.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
    if stbl.contains_key(concat("__top_type_", low)) {
        low
    } else {
        let sl = bytes_find_byte(low, 0, 47);
        if ((sl > 0) &&
            (al_wrap((sl + 1)) < low.len()) &&
            al_truthy(&(xar_inline_mod_p((&low[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */), stbl)))) {
            (&low[al_wrap((sl + 1))..low.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            low
        }
    }
}

/// Collect unique unqualified PascalCase keys and their base rendered names to detect case-folding
/// collisions.
pub fn xar_pascal_collect(ks: XarStrList, stbl: HashMap<Val, Val>, bases: HashMap<Val, Val>, order: XarStrList) -> Val {
    if ks.is_none() {
        (bases, reverse(order))
    } else {
        let k = head(ks);
        if (al_truthy(&(xar_pascal_key_p(k))) &&
            (!(bases.contains_key(concat("low: ", xar_pascal_ulow(k, stbl)))))) {
            let ul = xar_pascal_ulow(k, stbl);
            xar_pascal_collect(tail(ks), stbl, map_put(map_put(bases, concat("low: ", ul), stbl.get(k)), concat("all: ", stbl.get(k)), true), cons(ul, order))
        } else {
            xar_pascal_collect(tail(ks), stbl, bases, order)
        }
    }
}

/// Pick the first unused numeric suffix (`Name2`, `Name3`, ...) that avoids both assigned and base
/// PascalCase names.
pub fn xar_pascal_fresh(b: String, k: i64, taken: XarStrSet, all: HashMap<Val, Val>) -> String {
    let cand = concat(b, k.to_string());
    if (taken.contains_key(cand) || all.contains_key(concat("all: ", cand))) {
        xar_pascal_fresh(b, al_wrap((k + 1)), taken, all)
    } else {
        cand
    }
}

/// Assign disambiguated PascalCase names for any distinct Alien types/variants that collapse to the
/// same PascalCase spelling.
pub fn xar_pascal_assign(lows: XarStrList, bases: HashMap<Val, Val>, taken: XarStrSet, final_: XarStrMap) -> XarStrMap {
    if lows.is_none() {
        final_
    } else {
        let low = head(lows);
        let b = bases.get(concat("low: ", low));
        if taken.contains_key(b) {
            let cand = xar_pascal_fresh(b, 2, taken, bases);
            xar_pascal_assign(tail(lows), bases, map_put(taken, cand, true), map_put(final_, low, cand))
        } else {
            xar_pascal_assign(tail(lows), bases, map_put(taken, b, true), final_)
        }
    }
}

/// Rewrite colliding `__pascal_*` entries in the symbol table with their disambiguated names.
pub fn xar_pascal_apply(ks: XarStrList, stbl: HashMap<Val, Val>, final_: XarStrMap) -> HashMap<Val, Val> {
    if ks.is_none() {
        stbl
    } else {
        let k = head(ks);
        let hit = (if al_truthy(&(xar_pascal_key_p(k))) { final_.get(xar_pascal_ulow(k, stbl)) } else { None });
        xar_pascal_apply(tail(ks), (if hit.is_none() { stbl } else { map_put(stbl, k, hit) }), final_)
    }
}

/// Make PascalCase type and variant rendering injective across the whole file so distinct types never
/// share a class/enum name.
pub fn xar_fix_pascal_collisions(stbl: Val) -> Val {
    let ks = map_keys(stbl);
    let (bases, lows) = xar_pascal_collect(ks, stbl, HashMap::new(), None);
    let final_ = xar_pascal_assign(lows, bases, HashMap::new(), HashMap::new());
    xar_pascal_apply(ks, stbl, final_)
}

/// Strip a leading `!` uniqueness sigil from a type-name string, returning `(values had-bang
/// base-name)`.
pub fn xar_strip_bang(s: Val) -> Val {
    if ((s.len() > 1) && (al_at(s, 0) == 33)) {
        (true, (&s[1..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else if al_truthy(&(xar_t18c_bor_head_p(s))) {
        (None, (&s[1..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else {
        (None, s)
    }
}

/// True for any `&`-prefixed borrow head (`&vec`, `&strbuf`, `&Buf`, ...), excluding `&rest` and `&open`.
pub fn xar_t18c_bor_head_p(s: Val) -> bool {
    (
        stringp(s) &&
        ((s.len() > 1) && ((al_at(s, 0) == 38) && ((!(s == "&rest")) && (!(s == "&open")))))
    )
}

/// Scan `s[i..last)` tracking double-quoted strings and `(open, close)` nesting depth to verify `s[0]` matches `s[last]`.
pub fn xar_balanced_wrap_loop(s: Val, i: i64, last: i64, depth: i64, open: i64, close: i64, in_str: Val, esc: Val) -> bool {
    if (i >= last) {
        (depth == 1)
    } else {
        let c = al_at(s, i);
        if al_truthy(&(in_str)) {
            if al_truthy(&(esc)) {
                xar_balanced_wrap_loop(s, al_wrap((i + 1)), last, depth, open, close, true, None)
            } else if (c == 92) {
                xar_balanced_wrap_loop(s, al_wrap((i + 1)), last, depth, open, close, true, true)
            } else if (c == 34) {
                xar_balanced_wrap_loop(s, al_wrap((i + 1)), last, depth, open, close, None, None)
            } else {
                xar_balanced_wrap_loop(s, al_wrap((i + 1)), last, depth, open, close, true, None)
            }
        } else if (c == 34) {
            xar_balanced_wrap_loop(s, al_wrap((i + 1)), last, depth, open, close, true, None)
        } else if (c == open) {
            xar_balanced_wrap_loop(s, al_wrap((i + 1)), last, al_wrap((depth + 1)), open, close, None, None)
        } else if (c == close) {
            let nd = al_wrap((depth - 1));
            if (nd <= 0) {
                None
            } else {
                xar_balanced_wrap_loop(s, al_wrap((i + 1)), last, nd, open, close, None, None)
            }
        } else {
            xar_balanced_wrap_loop(s, al_wrap((i + 1)), last, depth, open, close, None, None)
        }
    }
}

/// True only when `s` is wrapped in one balanced `(open, close)` delimiter pair spanning `s[0]` to `s[n-1]`.
pub fn xar_balanced_wrap_p(s: Val, open: i64, close: i64) -> bool {
    let n = s.len();
    if (n >= 2) {
        if (al_at(s, 0) == open) {
            if (al_at(s, al_wrap((n - 1))) == close) {
                xar_balanced_wrap_loop(s, 1, al_wrap((n - 1)), 1, open, close, None, None)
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

/// Split a quoted list into leading elements, improper-tail flag, and tail datum (stopping before `__xa_vec_lit`).
// local
fn xar_quote_split_list(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        (reverse(acc), None, None)
    } else if (pairp(xs) && (!(symbolp(head(xs)) && al_eq(head(xs), sym("__xa_vec_lit"))))) {
        xar_quote_split_list(tail(xs), cons(head(xs), acc))
    } else {
        (reverse(acc), true, xs)
    }
}

/// Push `n` copies of `item` onto `ops` in O(n) tail-recursively.
// local
fn xar_push_repeat(n: i64, item: Val, ops: Val) -> Val {
    if (n <= 0) {
        ops
    } else {
        xar_push_repeat(al_wrap((n - 1)), item, cons(item, ops))
    }
}

/// Push comma-separated `('val . e)` stream ops onto `tail-ops` from reversed elements `relems`.
// local
fn xar_quote_push_seq(relems: Val, sep: String, tail_ops: Val, first: bool) -> Val {
    if relems.is_none() {
        tail_ops
    } else {
        let op1 = cons(sym("val"), head(relems));
        let ops1 = if al_truthy(&(first)) {
            cons(op1, tail_ops)
        } else {
            cons(op1, cons(cons(sym("lit"), sep), tail_ops))
        };
        xar_quote_push_seq(tail(relems), sep, ops1, None)
    }
}

/// Push nested `dot-open e dot-sep ... tail dot-close...` stream ops onto `tail-ops` from reversed elements `relems`.
// local
fn xar_quote_push_cons_ops(relems: Val, dopen: String, dsep: String, tail_ops: Val) -> Val {
    if relems.is_none() {
        tail_ops
    } else {
        xar_quote_push_cons_ops(tail(relems), dopen, dsep, cons(
            cons(sym("lit"), dopen),
            cons(cons(sym("val"), head(relems)), cons(cons(sym("lit"), dsep), tail_ops))
        ))
    }
}

/// Flat O(N) explicit-stack quote fragment streamer used beyond nesting depth 16 to avoid O(D^3) indentation blowup.
/// cfg = #(open close vopen vclose empty-list dot-mode dot-open dot-sep dot-close)
// local
fn xar_quote_stream_loop(ops: Val, atom_fn: Val, cfg: Val, rev_frags: XarStrList) -> String {
    if ops.is_none() {
        bytes_concat(reverse(rev_frags))
    } else {
        let op = head(ops);
        let rem = tail(ops);
        let tag = head(op);
        let val = tail(op);
        if al_eq(tag, sym("lit")) {
            xar_quote_stream_loop(rem, atom_fn, cfg, cons(val, rev_frags))
        } else if vecp(val) {
            xar_quote_stream_loop(cons(cons(sym("lst"), cons(true, xar_vec_to_list(val))), rem), atom_fn, cfg, rev_frags)
        } else if (al_eq(tag, sym("val")) && pairp(val)) {
            let is_vec = (symbolp(head(val)) && al_eq(head(val), sym("__xa_vec_lit")));
            xar_quote_stream_loop(cons(cons(sym("lst"), cons(is_vec, (if al_truthy(&(is_vec)) { tail(val) } else { val }))), rem), atom_fn, cfg, rev_frags)
        } else if al_eq(tag, sym("val")) {
            xar_quote_stream_loop(rem, atom_fn, cfg, cons(atom_fn(val), rev_frags))
        } else {
            let is_vec = head(val);
            let xs = tail(val);
            let (elems, imp, tail_2) = xar_quote_split_list(xs, None);
            if ((!al_truthy(&(imp))) && elems.is_none()) {
                let s = (if al_truthy(&(is_vec)) { concat(al_at(cfg, 2), al_at(cfg, 3)) } else { al_at(cfg, 4) });
                xar_quote_stream_loop(rem, atom_fn, cfg, cons(s, rev_frags))
            } else if (!al_truthy(&(imp))) {
                let opn = (if al_truthy(&(is_vec)) { al_at(cfg, 2) } else { al_at(cfg, 0) });
                let cls = (if al_truthy(&(is_vec)) { al_at(cfg, 3) } else { al_at(cfg, 1) });
                let ops1 = xar_quote_push_seq(reverse(elems), ", ", cons(cons(sym("lit"), cls), rem), true);
                xar_quote_stream_loop(cons(cons(sym("lit"), opn), ops1), atom_fn, cfg, rev_frags)
            } else if al_eq(al_at(cfg, 5), sym("erl-bar")) {
                let ops0 = (if al_truthy(&(is_vec)) { cons(cons(sym("lit"), "}"), rem) } else { rem });
                let ops1 = cons(cons(sym("lit"), al_at(cfg, 8)), ops0);
                let ops2 = cons(cons(sym("lit"), al_at(cfg, 7)), cons(cons(sym("val"), tail_2), ops1));
                let ops3 = xar_quote_push_seq(reverse(elems), ", ", ops2, true);
                let ops4 = cons(cons(sym("lit"), al_at(cfg, 6)), ops3);
                let ops5 = (if al_truthy(&(is_vec)) { cons(cons(sym("lit"), "{al_vec, "), ops4) } else { ops4 });
                xar_quote_stream_loop(ops5, atom_fn, cfg, rev_frags)
            } else {
                let n = xar_proper_list_len(elems);
                let ops1 = xar_push_repeat(n, cons(sym("lit"), al_at(cfg, 8)), rem);
                let ops2 = cons(cons(sym("val"), tail_2), ops1);
                let ops3 = xar_quote_push_cons_ops(reverse(elems), al_at(cfg, 6), al_at(cfg, 7), ops2);
                xar_quote_stream_loop(ops3, atom_fn, cfg, rev_frags)
            }
        }
    }
}

/// Fold reversed leading elements of a dotted quoted list onto `tail-s` according to `cfg`.
// local
fn xar_quote_fold_dot(cfg: Val, is_vec: bool, racc: XarStrList, tail_s: String) -> String {
    if al_eq(al_at(cfg, 5), sym("erl-bar")) {
        let inner = concat(al_at(cfg, 6), string_join(reverse(racc), ", "), al_at(cfg, 7), tail_s, al_at(cfg, 8));
        if al_truthy(&(is_vec)) {
            concat("{al_vec, ", inner, "}")
        } else {
            inner
        }
    } else {
        xar_wrap_cons_chain(al_at(cfg, 6), al_at(cfg, 7), al_at(cfg, 8), reverse(racc), tail_s)
    }
}

/// Explicit-stack iterative quote renderer: preserves exact `fmt-list-fn` formatting for depth < 16 and switches to O(N) streaming at depth >= 16.
// local
fn xar_render_quote_loop(mode: Symbol, cur: Val, stk: Val, depth: i64, atom_fn: Val, fmt_list_fn: Val, cfg: Val) -> String {
    if al_eq(mode, sym("enter")) {
        if (depth >= 16) {
            xar_render_quote_loop(sym("ret"), xar_quote_stream_loop(vec![cons(sym("val"), cur)], atom_fn, cfg, None), stk, depth, atom_fn, fmt_list_fn, cfg)
        } else if vecp(cur) {
            let elems = xar_vec_to_list(cur);
            if elems.is_none() {
                xar_render_quote_loop(sym("ret"), fmt_list_fn(None, true), stk, depth, atom_fn, fmt_list_fn, cfg)
            } else {
                xar_render_quote_loop(sym("enter"), head(elems), cons(vec![sym("qlist"), true, None, tail(elems), None, None], stk), al_wrap((depth + 1)), atom_fn, fmt_list_fn, cfg)
            }
        } else if pairp(cur) {
            let is_vec = (symbolp(head(cur)) && al_eq(head(cur), sym("__xa_vec_lit")));
            let xs = (if al_truthy(&(is_vec)) { tail(cur) } else { cur });
            let (elems, imp, tail_2) = xar_quote_split_list(xs, None);
            if ((!al_truthy(&(imp))) && elems.is_none()) {
                xar_render_quote_loop(sym("ret"), fmt_list_fn(None, is_vec), stk, depth, atom_fn, fmt_list_fn, cfg)
            } else if elems.is_none() {
                xar_render_quote_loop(sym("enter"), tail_2, stk, depth, atom_fn, fmt_list_fn, cfg)
            } else {
                xar_render_quote_loop(sym("enter"), head(elems), cons(vec![sym("qlist"), is_vec, imp, tail(elems), tail_2, None], stk), al_wrap((depth + 1)), atom_fn, fmt_list_fn, cfg)
            }
        } else {
            xar_render_quote_loop(sym("ret"), atom_fn(cur), stk, depth, atom_fn, fmt_list_fn, cfg)
        }
    } else if stk.is_none() {
        cur
    } else {
        let fr = head(stk);
        let rest = tail(stk);
        let tag = al_at(fr, 0);
        if al_eq(tag, sym("qtail")) {
            xar_render_quote_loop(sym("ret"), xar_quote_fold_dot(cfg, al_at(fr, 1), al_at(fr, 2), cur), rest, al_wrap((depth - 1)), atom_fn, fmt_list_fn, cfg)
        } else {
            let is_vec = al_at(fr, 1);
            let imp = al_at(fr, 2);
            let rem = al_at(fr, 3);
            let tail_2 = al_at(fr, 4);
            let nacc = cons(cur, al_at(fr, 5));
            if (!rem.is_none()) {
                xar_render_quote_loop(sym("enter"), head(rem), cons(vec![sym("qlist"), is_vec, imp, tail(rem), tail_2, nacc], rest), depth, atom_fn, fmt_list_fn, cfg)
            } else if al_truthy(&(imp)) {
                xar_render_quote_loop(sym("enter"), tail_2, cons(vec![sym("qtail"), is_vec, nacc], rest), depth, atom_fn, fmt_list_fn, cfg)
            } else {
                xar_render_quote_loop(sym("ret"), fmt_list_fn(reverse(nacc), is_vec), rest, al_wrap((depth - 1)), atom_fn, fmt_list_fn, cfg)
            }
        }
    }
}

/// Entry point for O(N) stack-safe quoted-datum rendering across all target languages.
pub fn xar_render_quote_iter(q: Val, atom_fn: Val, fmt_list_fn: Val, cfg: Val) -> String {
    xar_render_quote_loop(sym("enter"), q, None, 0, atom_fn, fmt_list_fn, cfg)
}

/// Peel nested 1-element `#(...)` / `(__xa_vec_lit x)` wrappers iteratively in O(1) stack.
pub fn xar_peel_singleton_vec(expr: Val, count: i64) -> Val {
    if (vecp(expr) && (expr.len() == 1)) {
        xar_peel_singleton_vec(expr[0], al_wrap((count + 1)))
    } else if (pairp(expr) &&
        symbolp(head(expr)) &&
        al_eq(head(expr), sym("__xa_vec_lit")) &&
        pairp(tail(expr)) &&
        tail(tail(expr)).is_none()) {
        xar_peel_singleton_vec(head(tail(expr)), al_wrap((count + 1)))
    } else {
        (count, expr)
    }
}

/// Wrap `inner` with `count` nested copies of `open` and `close` in one O(N) `bytes-concat`.
pub fn xar_repeat_wrap(open: String, close: String, count: i64, inner: String) -> String {
    let sfxs = xar_push_repeat(count, close, None);
    let parts = xar_push_repeat(count, open, cons(inner, sfxs));
    bytes_concat(parts)
}

/// Peel a right-nested unshadowed `(cons h1 (cons h2 ... tail))` chain iteratively in O(1) stack.
pub fn xar_peel_cons_chain(expr: Val, env: Val, heads_rev: Val, count: i64) -> Val {
    if (pairp(expr) &&
        symbolp(head(expr)) &&
        (head(expr).to_string() == "cons") &&
        xar_env_rmap(env).get("cons").is_none() &&
        (xar_proper_list_len(tail(expr)) == 2)) {
        xar_peel_cons_chain(head(tail(tail(expr))), env, cons(head(tail(expr)), heads_rev), al_wrap((count + 1)))
    } else {
        (count, reverse(heads_rev), expr)
    }
}

/// Assemble `open h1 sep open h2 sep ... tail-s close...` in O(N) with a single `bytes-concat`.
// local
fn xar_wrap_cons_loop(open: String, sep: String, close: String, hs: XarStrList, rev_pfxs: XarStrList, sfxs: XarStrList, tail_s: String) -> String {
    if hs.is_none() {
        bytes_concat(xar_chain_rev_append(rev_pfxs, cons(tail_s, sfxs)))
    } else {
        xar_wrap_cons_loop(open, sep, close, tail(hs), cons(sep, cons(head(hs), cons(open, rev_pfxs))), cons(close, sfxs), tail_s)
    }
}

/// Render a peeled right-nested `cons` chain as one O(N) `bytes-concat`.
pub fn xar_wrap_cons_chain(open: String, sep: String, close: String, heads: XarStrList, tail_s: String) -> String {
    xar_wrap_cons_loop(open, sep, close, heads, None, None, tail_s)
}

/// Check whether an unshadowed `and`/`or` expression nests the same head `limit` or more levels deep.
// local
fn xar_andor_deep_loop(hn: String, xs: Val, limit: i64) -> bool {
    if (limit <= 0) {
        true
    } else if (!pairp(xs)) {
        None
    } else {
        let last_e = xar_list_last(xs);
        let first_e = head(xs);
        if (pairp(last_e) &&
            symbolp(head(last_e)) &&
            (head(last_e).to_string() == hn) &&
            pairp(tail(last_e))) {
            xar_andor_deep_loop(hn, tail(last_e), al_wrap((limit - 1)))
        } else if (pairp(first_e) &&
            symbolp(head(first_e)) &&
            (head(first_e).to_string() == hn) &&
            pairp(tail(first_e))) {
            xar_andor_deep_loop(hn, tail(first_e), al_wrap((limit - 1)))
        } else {
            None
        }
    }
}

/// Iteratively flatten associative nested `(hn ...)` operands via an explicit worklist in O(N) time and O(1) stack.
// local
fn xar_flatten_andor_wl(hn: String, wl: Val, acc: Val) -> Val {
    if wl.is_none() {
        reverse(acc)
    } else {
        let cur = head(wl);
        let rem = tail(wl);
        if (pairp(cur) &&
            symbolp(head(cur)) &&
            (head(cur).to_string() == hn) &&
            pairp(tail(cur)) &&
            al_truthy(&(xar_proper_list_p(tail(cur))))) {
            xar_flatten_andor_wl(hn, xar_append_fast(tail(cur), rem), acc)
        } else {
            xar_flatten_andor_wl(hn, rem, cons(cur, acc))
        }
    }
}

/// Flatten deeply nested unshadowed `(and ...)` / `(or ...)` trees (depth >= 8) to prevent O(D^3) indentation DoS.
pub fn xar_flatten_andor_args(hn: String, args: Val, env: Val) -> Val {
    if (xar_env_rmap(env).get(hn).is_none() && al_truthy(&(xar_andor_deep_loop(hn, args, 8)))) {
        xar_flatten_andor_wl(hn, args, None)
    } else {
        args
    }
}

