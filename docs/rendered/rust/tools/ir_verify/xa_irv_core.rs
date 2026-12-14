// [Alien pure view (rust) | 116 fns, 0 structs | 13 effectful]
// effects: sys-exec=4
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
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Homogeneous container & callback type aliases shared across IR, AIR, and MIR verification.
pub type XaiStrList = Vec<String>;

pub type XaiIntList = Vec<i64>;

pub type XaiStrSet = HashMap<String, bool>;

pub type XaiIntSet = HashMap<i64, bool>;

pub type XaiStrIntMap = HashMap<String, i64>;

pub type XaiBlkMetaMap = HashMap<String, (bool, bool)>;

pub type XaiIntIntMap = HashMap<i64, i64>;

pub type XaiIntListMap = HashMap<i64, XaiIntList>;

pub type XaiJtblMap = HashMap<String, XaiIntList>;

pub type XaiFpMap = HashMap<i64, Val>;

pub type XaiDomMap = HashMap<i64, XaiIntSet>;

pub type XaiStrStrMap = HashMap<String, String>;

pub type XaiStrPair = (String, String);

pub type XaiStrPairList = Vec<XaiStrPair>;

pub type XaiIntPair = (i64, i64);

pub type XaiIntPairList = Vec<XaiIntPair>;

pub type XaiRslotsMap = Val;

pub type XaiRslotsOv = HashMap<i64, Val>;

pub type XaiBlkVec = Vec<XaiIntPair>;

pub type XaiInstMap = HashMap<i64, Vec<Val>>;

pub type XaiInstVec = Vec<Val>;

pub type XaiAmirSt = Vec<Val>;

pub type XaiStateMap = HashMap<i64, XaiAmirSt>;

pub type XaiCfgMap = HashMap<String, Val>;

pub type XaiSymCache = HashMap<&str, Symbol>;

pub type XaiP1State = Vec<XaiStrSet>;

pub type XaiP1StateMap = HashMap<i64, XaiP1State>;

pub type XaiRpoFrame = (i64, XaiIntList);

pub type XaiEdge = (i64, XaiAmirSt);

pub type XaiEdgeList = Vec<XaiEdge>;

pub type XaiPred<A> = Box<dyn Fn(A) -> bool>;

pub type XaiNegChecker = Box<dyn Fn(Val) -> (bool, String)>;

pub type XaiNegCaseList = Vec<(String, Val)>;

/// Inline operand extractors for short IR instruction lists (avoid out-of-line rt_b_nth calls on hot paths).
// macro
pub fn xav_i1(x: Val) -> Val {
    vec![sym("car"), vec![sym("cdr"), x]]
}

/// Extract 3rd element (index 2) of a proper instruction list via inline car/cdr loads.
// macro
pub fn xav_i2(x: Val) -> Val {
    vec![sym("car"), vec![sym("cdr"), vec![sym("cdr"), x]]]
}

/// Extract 4th element (index 3) of a proper instruction list via inline car/cdr loads.
// macro
pub fn xav_i3(x: Val) -> Val {
    vec![sym("car"), vec![sym("cdr"), vec![sym("cdr"), vec![sym("cdr"), x]]]]
}

/// Extract 5th element (index 4) of a proper instruction list via inline car/cdr loads.
// macro
pub fn xav_i4(x: Val) -> Val {
    vec![sym("car"), vec![sym("cdr"), vec![sym("cdr"), vec![sym("cdr"), vec![sym("cdr"), x]]]]]
}

/// Extract 6th element (index 5) of a proper instruction list via inline car/cdr loads.
// macro
pub fn xav_i5(x: Val) -> Val {
    vec![sym("car"), vec![sym("cdr"), vec![sym("cdr"), vec![sym("cdr"), vec![sym("cdr"), vec![sym("cdr"), x]]]]]]
}

/// Inline single-bit register mask (1 << r) for hot MIR dataflow loops.
// macro
pub fn xav_bitm(r: Val) -> Val {
    vec![sym("fxshl"), 1, r]
}

/// Inline bit-test predicate on an abstract-state flags word.
// macro
pub fn xav_flag_pm(flags: Val, bit: Val) -> Val {
    vec![sym("not"), vec![sym("fx="), vec![sym("fxand"), flags, bit], 0]]
}

/// Hygienic multi-value error-chain binder.
/// Each step is:
///   ((ok-var ... err-var) expr [custom-err-expr])
///   (let ((var expr) ...))
///   (guard pred-expr err-expr)
// macro
pub fn xav_bind_ok(fail_fn: Val, steps: Val, body: Val) -> Val {
    if steps.is_none() {
        if body.is_none() {
            None
        } else if tail(body).is_none() {
            head(body)
        } else {
            vec![sym("progn"), unquote_splicing(body)]
        }
    } else {
        let st = head(steps);
        if al_eq(head(st), sym("let")) {
            vec![sym("let*"), head(tail(st)), vec![sym("xav-bind-ok"), fail_fn, tail(steps), unquote_splicing(body)]]
        } else if al_eq(head(st), sym("guard")) {
            vec![sym("if"), vec![sym("not"), head(tail(st))], vec![fail_fn, nth(2, st)], vec![sym("xav-bind-ok"), fail_fn, tail(steps), unquote_splicing(body)]]
        } else {
            let vars = head(st);
            let expr = head(tail(st));
            let okv = head(vars);
            let err_expr = (if pairp(tail(tail(st))) { nth(2, st) } else { head(reverse(vars)) });
            vec![sym("bind"), vars, expr, vec![sym("if"), vec![sym("null"), okv], vec![fail_fn, err_expr], vec![sym("xav-bind-ok"), fail_fn, tail(steps), unquote_splicing(body)]]]
        }
    }
}

/// Prepend multiple (list ...) instruction specs onto acc in order.
// macro
pub fn xav_push_insts(acc: Val, specs: Val) -> Val {
    if specs.is_none() {
        acc
    } else {
        vec![sym("cons"), vec![sym("list"), unquote_splicing(head(specs))], vec![sym("xav-push-insts"), acc, unquote_splicing(tail(specs))]]
    }
}

/// Negative fault-injection test builders (unframed / framed with canonical prologue & epilogue).
// macro
pub fn xav_neg_case(name: Val, noalloc: Val, insts: Val) -> Val {
    vec![sym("cons"), name, vec![sym("list"), vec![sym("list"), vec![sym("quote"), sym("xa-ir-dump")], noalloc, None, vec![sym("list"), unquote_splicing(insts)]]]]
}

/// Build a negative IR fault-injection test wrapped in canonical framed prologue/epilogue.
// macro
pub fn xav_neg_framed(name: Val, noalloc: Val, fn_name: Val, nslots: Val, body: Val) -> Val {
    vec![sym("xav-neg-case"), name, noalloc, vec![sym("list"), 0, fn_name], vec![sym("list"), 18, 5], vec![sym("list"), 1, 5, 4], vec![sym("list"), 20, nslots], vec![sym("list"), 18, 3], vec![sym("list"), 18, 14], vec![sym("list"), 18, 15], unquote_splicing(body), vec![sym("list"), 2, 15, 5, -32], vec![sym("list"), 2, 14, 5, -24], vec![sym("list"), 2, 3, 5, -16], vec![sym("list"), 1, 4, 5], vec![sym("list"), 19, 5], vec![sym("list"), 21]]
}

/// Return a 3-value failure tuple for xav-bind-ok error-chaining.
pub fn xav_fail3(msg: String) -> (bool, Val, String) {
    (None, None, msg)
}

/// Write text to stdout without duplicating a trailing newline.
// !caps: !io
pub fn xav_write_stdout(s: String) -> Val {
    let n = s.len();
    if (n == 0) {
        None
    } else if (al_at(s, al_wrap((n - 1))) == 10) {
        print((&s[0..al_wrap((n - 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else {
        print(s)
    }
}

/// Write text to stderr (falling back to stdout when /dev/stderr is absent).
// !caps: (!io !fs-ro)
pub fn xav_write_stderr(s: String) -> Val {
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
        xav_write_stdout(s)
    }
}

/// Print a formatted CLI error to stderr and return failure exit code 1.
// !caps: (!io !fs-ro)
pub fn xav_err(msg: String) -> i64 {
    xav_write_stderr(concat("alien-ir-verify: error: ", msg, "\n"));
    1
}

/// Tail-recursively prepend reversed list elements onto a tail without stack growth.
pub fn xav_rev_append<A>(rxs: Vec<A>, tail_2: Vec<A>) -> Vec<A> {
    if rxs.is_none() {
        tail_2
    } else {
        xav_rev_append(tail(rxs), cons(head(rxs), tail_2))
    }
}

/// Concatenate two lists in O(n) via tail-recursive reverse-append for large IR streams.
pub fn xav_append_fast<A>(xs: Vec<A>, ys: Vec<A>) -> Vec<A> {
    xav_rev_append(reverse(xs), ys)
}

/// Return true if every element of a list satisfies an effect-polymorphic predicate.
// !caps: !e
pub fn xav_list_all_p<A>(pred: impl Fn(A) -> bool, xs: Vec<A>) -> bool {
    if xs.is_none() {
        true
    } else if al_truthy(&(pred(head(xs)))) {
        xav_list_all_p(pred, tail(xs))
    } else {
        None
    }
}

/// Return true if any element of a list satisfies an effect-polymorphic predicate.
// !caps: !e
pub fn xav_list_any_p<A>(pred: impl Fn(A) -> bool, xs: Vec<A>) -> bool {
    if xs.is_none() {
        None
    } else if al_truthy(&(pred(head(xs)))) {
        true
    } else {
        xav_list_any_p(pred, tail(xs))
    }
}

/// Left-fold a list using an effect-polymorphic accumulator step function.
// !caps: !e
pub fn xav_list_fold<A, B>(f: impl Fn(B, A) -> B, acc: B, xs: Vec<A>) -> B {
    if xs.is_none() {
        acc
    } else {
        xav_list_fold(f, f(acc, head(xs)), tail(xs))
    }
}

/// Tail-recursive proper-list length counter returning -1 on improper/dotted lists (4x unrolled).
pub fn xav_list_len_loop(xs: Val, acc: i64) -> i64 {
    if xs.is_none() {
        acc
    } else if (!pairp(xs)) {
        -1
    } else {
        let t1 = tail(xs);
        if t1.is_none() {
            al_wrap((acc + 1))
        } else if (!pairp(t1)) {
            -1
        } else {
            let t2 = tail(t1);
            if t2.is_none() {
                al_wrap((acc + 2))
            } else if (!pairp(t2)) {
                -1
            } else {
                let t3 = tail(t2);
                if t3.is_none() {
                    al_wrap((acc + 3))
                } else if (!pairp(t3)) {
                    -1
                } else {
                    xav_list_len_loop(tail(t3), al_wrap((acc + 4)))
                }
            }
        }
    }
}

/// Return proper list length or -1 for dotted lists during strict instruction arity checks.
/// Unrolls lengths 0..6 inline to avoid recursive calls on 1..6-element IR instructions.
pub fn xav_list_len(xs: Val) -> i64 {
    if xs.is_none() {
        0
    } else if (!pairp(xs)) {
        -1
    } else {
        let t1 = tail(xs);
        if t1.is_none() {
            1
        } else if (!pairp(t1)) {
            -1
        } else {
            let t2 = tail(t1);
            if t2.is_none() {
                2
            } else if (!pairp(t2)) {
                -1
            } else {
                let t3 = tail(t2);
                if t3.is_none() {
                    3
                } else if (!pairp(t3)) {
                    -1
                } else {
                    let t4 = tail(t3);
                    if t4.is_none() {
                        4
                    } else if (!pairp(t4)) {
                        -1
                    } else {
                        let t5 = tail(t4);
                        if t5.is_none() {
                            5
                        } else if (!pairp(t5)) {
                            -1
                        } else {
                            let t6 = tail(t5);
                            if t6.is_none() {
                                6
                            } else if (!pairp(t6)) {
                                -1
                            } else {
                                xav_list_len_loop(t6, 6)
                            }
                        }
                    }
                }
            }
        }
    }
}

/// Compute clamped non-negative elapsed milliseconds since a sys-time-ns timestamp.
// !caps: !io
pub fn xav_ms_since(t0: Val) -> i64 {
    let dt = (sys_time_ns() - t0);
    if (dt < 0) {
        0
    } else {
        al_div(dt, 1000000)
    }
}

/// Return true if a byte is ASCII space, tab, LF, or CR.
pub fn xav_is_ws(cc: i64) -> bool {
    ((cc == 32) || ((cc == 9) || ((cc == 10) || (cc == 13))))
}

/// Scan forward past leading ASCII whitespace and return the first non-whitespace index.
pub fn xav_trim_left(s: String, i: i64, n: i64) -> i64 {
    if (i >= n) {
        n
    } else if al_truthy(&(xav_is_ws(al_at(s, i)))) {
        xav_trim_left(s, al_wrap((i + 1)), n)
    } else {
        i
    }
}

/// Scan backward past trailing ASCII whitespace and return the trimmed end index.
pub fn xav_trim_right(s: String, end: i64, lo: i64) -> i64 {
    if (end <= lo) {
        lo
    } else if al_truthy(&(xav_is_ws(al_at(s, al_wrap((end - 1)))))) {
        xav_trim_right(s, al_wrap((end - 1)), lo)
    } else {
        end
    }
}

/// Strip leading and trailing ASCII whitespace from a string.
pub fn xav_trim(s: String) -> String {
    let n = s.len();
    let lo = xav_trim_left(s, 0, n);
    let hi = xav_trim_right(s, n, lo);
    if (lo >= hi) {
        ""
    } else {
        (&s[lo..hi] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }
}

/// Tail-recursively trim trailing CR/LF bytes from command output.
pub fn xav_rstrip_nl_loop(s: String, end: i64) -> String {
    if (end <= 0) {
        ""
    } else {
        let cc = al_at(s, al_wrap((end - 1)));
        if ((cc == 10) || (cc == 13)) {
            xav_rstrip_nl_loop(s, al_wrap((end - 1)))
        } else {
            (&s[0..end] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        }
    }
}

/// Strip trailing CR/LF characters from a string.
pub fn xav_rstrip_nl(s: String) -> String {
    xav_rstrip_nl_loop(s, s.len())
}

/// Cap diagnostic stdout/stderr snippets to a maximum byte length.
pub fn xav_trunc(s: String, maxn: i64) -> String {
    if (s.len() <= maxn) {
        s
    } else {
        (&s[0..maxn] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }
}

/// Match a literal prefix without an interpreted per-byte loop.
pub fn xav_str_starts_with_p(s: String, pfx: String) -> bool {
    string_eq_at(s, 0, pfx)
}

/// Match a literal suffix, rejecting shorter strings before computing the offset.
pub fn xav_str_ends_with_p(s: String, sfx: String) -> bool {
    let start = al_wrap((s.len() - sfx.len()));
    (if (start >= 0) { string_eq_at(s, start, sfx) } else { None })
}

/// Return true if haystack contains the literal substring.
pub fn xav_str_contains_p(hay: String, needle: String) -> bool {
    (string_find(hay, needle, 0) >= 0)
}

/// Verify that every byte in a string slice is an ASCII decimal digit (0-9).
pub fn xav_all_digits_p(s: String, i: i64, end: i64) -> bool {
    if (i >= end) {
        true
    } else {
        let cc = al_at(s, i);
        if ((cc >= 48) && (cc <= 57)) {
            xav_all_digits_p(s, al_wrap((i + 1)), end)
        } else {
            None
        }
    }
}

/// Return true if a byte is an ASCII hexadecimal digit.
pub fn xav_is_hex_char_p(cc: i64) -> bool {
    (((cc >= 48) && (cc <= 57)) || (((cc >= 97) && (cc <= 102)) || ((cc >= 65) && (cc <= 70))))
}

/// Tail-recursive hex-character check over a string range.
pub fn xav_all_hex_loop(s: String, i: i64, end: i64) -> bool {
    if (i >= end) {
        true
    } else if al_truthy(&(xav_is_hex_char_p(al_at(s, i)))) {
        xav_all_hex_loop(s, al_wrap((i + 1)), end)
    } else {
        None
    }
}

/// Return true if a non-empty string consists solely of hexadecimal digits.
pub fn xav_all_hex_p(s: String) -> bool {
    let n = s.len();
    if (n == 0) {
        None
    } else {
        xav_all_hex_loop(s, 0, n)
    }
}

/// Decode a single ASCII hex digit byte to 0..15, or -1 if invalid.
pub fn xav_hex_val(cc: i64) -> i64 {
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

/// Accumulate an unsigned hexadecimal integer from ASCII bytes, returning nil on invalid bytes.
pub fn xav_parse_hex_loop(s: String, i: i64, n: i64, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let d = xav_hex_val(al_at(s, i));
        if (d < 0) {
            None
        } else {
            xav_parse_hex_loop(s, al_wrap((i + 1)), n, ((acc * 16) + d))
        }
    }
}

/// Parse an optional-0x hexadecimal string (used for objdump addresses and immediates).
pub fn xav_parse_hex(s: String) -> Val {
    let s1 = if al_truthy(&(xav_str_starts_with_p(s, "0x"))) {
        (&s[2..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else {
        s
    };
    let n = s1.len();
    if (n == 0) {
        None
    } else {
        xav_parse_hex_loop(s1, 0, n, 0)
    }
}

/// Join a directory path and filename with a single slash separator.
pub fn xav_path_join(dir: String, name: String) -> String {
    let n = dir.len();
    if (n == 0) {
        name
    } else if (al_at(dir, al_wrap((n - 1))) == 47) {
        concat(dir, name)
    } else {
        concat(dir, "/", name)
    }
}

/// Return true if path exists and is a regular file (S_IFREG) under guarded sys-stat (failing closed on EACCES/ELOOP/FIFO).
// !caps: (!fs-ro !try)
pub fn xav_file_exists_p(path: String) -> bool {
    let sr = xa_try(
        (|| {
            sys_stat(path)
        })
    );
    let st = (if (vecp(sr) && al_eq(al_at(sr, 0), sym("ok"))) { al_at(sr, 1) } else { None });
    ((!st.is_none()) && ((nth(2, st) & 61440) == 32768))
}

/// Return true if path is an existing regular file (S_IFREG) with any execute bit set, failing closed on stat errors.
// !caps: (!fs-ro !try)
pub fn xav_executable_p(path: String) -> bool {
    let sr = xa_try(
        (|| {
            sys_stat(path)
        })
    );
    let st = (if (vecp(sr) && al_eq(al_at(sr, 0), sym("ok"))) { al_at(sr, 1) } else { None });
    ((!st.is_none()) && (((nth(2, st) & 61440) == 32768) && (!((nth(2, st) & 73) == 0))))
}

/// Locate an optional host binary (objdump, as) in standard bin dirs, safe ~/.local/bin, or PATH.
// !caps: (!fs-ro !exec !try)
pub fn xav_resolve_tool(name: String) -> Option<String> {
    if al_truthy(&(xav_executable_p(concat("/usr/bin/", name)))) {
        concat("/usr/bin/", name)
    } else if al_truthy(&(xav_executable_p(concat("/bin/", name)))) {
        concat("/bin/", name)
    } else if al_truthy(&(xav_executable_p(concat("/usr/local/bin/", name)))) {
        concat("/usr/local/bin/", name)
    } else {
        let sh_cmd = "chk() { [ -O \"$1\" ] || return 1; m=$(ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ????????w*) return 1;; ?????w*) set -- \"$1\" $m; g=$(id -gn 2>/dev/null) || return 1; [ \"$5\" = \"$g\" ] || return 1;; esac; return 0; }; case \"$1\" in ''|.|*/*|*..*) exit 1;; esac; nl='\n'; case \"$HOME\" in /*) case \"$HOME\" in */..|*/../*|*\"$nl\"*) ;; *) p=\"$HOME/.local/bin/$1\"; if [ -f \"$p\" ] && [ -x \"$p\" ] && chk \"$HOME/.local/bin\" && chk \"$p\"; then printf '%s' \"$p\"; exit 0; fi ;; esac ;; esac; p=$(command -v \"$1\" 2>/dev/null); case \"$p\" in /*) printf '%s' \"$p\" ;; esac";
        let ex = sys_exec(vec!["/bin/sh", "-c", sh_cmd, "_", name], "");
        let found = (if (nth(0, ex) == 0) { xav_trim(nth(1, ex)) } else { "" });
        if ((found.len() > 0) && al_truthy(&(xav_executable_p(found)))) {
            found
        } else {
            None
        }
    }
}

/// Create a umask-077 private scratch directory for temporary IR, ELF, and GAS artifacts.
// !caps: !exec
pub fn xav_mktemp_dir() -> (bool, String) {
    let ex = sys_exec(
        vec![
            "/bin/sh",
            "-c",
            "PATH=/usr/bin:/bin; umask 077; mktemp -d \"${TMPDIR:-/tmp}/xa_irv.XXXXXXXX\""
        ],
        ""
    );
    let rc = nth(0, ex);
    let td = xav_rstrip_nl(nth(1, ex));
    if ((rc == 0) && (td.len() > 0) && (al_at(td, 0) == 47)) {
        cons(true, td)
    } else {
        cons(None, "failed to create private temporary directory")
    }
}

/// Recursively delete an absolute scratch directory after verification completes.
// !caps: !exec
pub fn xav_rm_rf(td: Option<String>) -> Val {
    if ((!td.is_none()) && (td.len() > 0) && (al_at(td, 0) == 47)) {
        sys_exec(vec!["/bin/rm", "-rf", "--", td], "")
    } else {
        None
    }
}

/// Run a subprocess via sys-exec and flag signal crashes or non-zero exits with truncated diagnostics.
// !caps: !exec
pub fn xav_run_cmd(argv: XaiStrList, label: String) -> (bool, String) {
    let res = sys_exec(argv, "");
    let rc = nth(0, res);
    let out = nth(1, res);
    let err = nth(2, res);
    if ((rc < 0) || (rc >= 128)) {
        (None, concat(label, " SIGNAL CRASH rc=", rc.to_string(), " out=", xav_trunc(out, 180), " err=", xav_trunc(err, 180)))
    } else if (!(rc == 0)) {
        (None, concat(label, " failed rc=", rc.to_string(), " out=", xav_trunc(out, 180), " err=", xav_trunc(err, 180)))
    } else {
        (true, out)
    }
}

/// Tail-recursively split a buffer on LF bytes using bytes-find-byte.
pub fn xav_split_lines_loop(s: String, i: i64, n: i64, acc: XaiStrList) -> XaiStrList {
    if (i >= n) {
        reverse(acc)
    } else {
        let nl = bytes_find_byte(s, i, 10);
        if (nl < 0) {
            reverse(cons((&s[i..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc))
        } else {
            xav_split_lines_loop(s, al_wrap((nl + 1)), n, cons((&s[i..nl] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc))
        }
    }
}

/// Split subprocess output into a list of newline-delimited lines.
pub fn xav_split_lines(s: String) -> XaiStrList {
    xav_split_lines_loop(s, 0, s.len(), None)
}

/// Insert the entries of set `src` missing from set `dst` into `dst` (an unordered zero-allocation map-fold: the
/// union does not depend on the visiting order, so no sorted key list is built).
// local
fn xav_map_union_into(src: XaiStrSet, dst: XaiStrSet) -> XaiStrSet {
    al_map_fold((|acc: XaiStrSet, k, v| -> XaiStrSet {
        if acc.contains_key(k) {
            acc
        } else {
            map_put(acc, k, v)
        }
    }), dst, src)
}

/// Union the P1 sets, retaining either input unchanged when they already agree.
pub fn xav_map_union(a: XaiStrSet, b: XaiStrSet) -> XaiStrSet {
    if al_eq(a, b) {
        a
    } else if (a.len() == 0) {
        b
    } else if (b.len() == 0) {
        a
    } else if (a.len() < b.len()) {
        xav_map_union_into(a, b)
    } else {
        xav_map_union_into(b, a)
    }
}

/// Compare boolean sets without materializing and sorting their keys.
pub fn xav_set_eq_p<K>(a: HashMap<K, bool>, b: HashMap<K, bool>) -> bool {
    (a == b)
}

/// Encode a live rslots tag (`nil`, `'fx`, `'nfx`, `'nfx-nil`, `'uninit`, `t`, `'clob`, `'adr`) into a 3-bit code
/// `0..7`, or `-1` for any other tag (such as legacy `'alloc`, which routes to the overflow HAMT map losslessly).
/// `'clob` (code 6) marks a frame spill of a call-clobbered dead register (top of the join lattice); `'adr` (code 7)
/// marks an R2-03 address spill right below `'clob`.
// local
fn xav_rs_enc(v: Val) -> i64 {
    if v.is_none() {
        0
    } else if al_eq(v, sym("fx")) {
        1
    } else if al_eq(v, sym("nfx")) {
        2
    } else if al_eq(v, sym("nfx-nil")) {
        3
    } else if al_eq(v, sym("uninit")) {
        4
    } else if al_eq(v, true) {
        5
    } else if al_eq(v, sym("clob")) {
        6
    } else if al_eq(v, sym("adr")) {
        7
    } else {
        -1
    }
}

/// Decode a 3-bit rslots code `0..7` back to its symbolic/boolean tag.
// local
fn xav_rs_dec(c: i64) -> Val {
    match c {
        0 => {
            None
        }
        1 => {
            sym("fx")
        }
        2 => {
            sym("nfx")
        }
        3 => {
            sym("nfx-nil")
        }
        4 => {
            sym("uninit")
        }
        6 => {
            sym("clob")
        }
        7 => {
            sym("adr")
        }
        _ => {
            true
        }
    }
}

/// Replace 3-bit lane `slot` (`0..18`, bits `0..56`, leaving bits `57..60` always zero) in word `w` with code `c` (`0..7`).
// local
fn xav_rs_set_lane(w: i64, slot: i64, c: i64) -> i64 {
    let sh = al_wrap((slot * 3));
    ((w & (al_wrap((7 << (sh & 63))) ^ -1)) | al_wrap((c << (sh & 63))))
}

/// Read slot tag at rbp-relative offset `off` from compact bit-packed `rs` (`i64` for slots 0..18, or `(w0 w1 . ov)`).
pub fn xav_rs_get(rs: XaiRslotsMap, off: i64) -> Val {
    if al_eq(rs, 0) {
        None
    } else if (((off & 7) == 0) && (off <= -16)) {
        let slot = (al_wrap((-16 - off)) >> 3);
        if (slot < 19) {
            let w0 = (if numberp(rs) { rs } else { head(rs) });
            let c = ((w0 >> (al_wrap((slot * 3)) & 63)) & 7);
            if (!(c == 0)) {
                xav_rs_dec(c)
            } else if numberp(rs) {
                None
            } else {
                let ov = tail(tail(rs));
                if (ov.len() == 0) {
                    None
                } else {
                    ov.get(off)
                }
            }
        } else if numberp(rs) {
            None
        } else if (slot < 38) {
            let c = ((head(tail(rs)) >> (al_wrap((al_wrap((slot - 19)) * 3)) & 63)) & 7);
            if (!(c == 0)) {
                xav_rs_dec(c)
            } else {
                let ov = tail(tail(rs));
                if (ov.len() == 0) {
                    None
                } else {
                    ov.get(off)
                }
            }
        } else {
            let ov = tail(tail(rs));
            if (ov.len() == 0) {
                None
            } else {
                ov.get(off)
            }
        }
    } else if numberp(rs) {
        None
    } else {
        let ov = tail(tail(rs));
        if (ov.len() == 0) {
            None
        } else {
            ov.get(off)
        }
    }
}

/// Update slot tag at rbp-relative offset `off` in compact bit-packed `rs`, preserving eq when unchanged,
/// keeping slots `0..18` (`-16..-160`) as an unboxed 57-bit fixnum, slots `19..37` (`-168..-312`) in `w1`,
/// and routing deeper slots or unknown tags to the overflow HAMT map `ov`.
pub fn xav_rs_put(rs: XaiRslotsMap, off: i64, val: Val) -> XaiRslotsMap {
    let c = xav_rs_enc(val);
    if ((c >= 0) && ((off & 7) == 0) && (off <= -16) && (off >= -160)) {
        let slot = (al_wrap((-16 - off)) >> 3);
        let w0 = (if numberp(rs) { rs } else { head(rs) });
        let nw0 = xav_rs_set_lane(w0, slot, c);
        if numberp(rs) {
            if (nw0 == w0) {
                rs
            } else {
                nw0
            }
        } else {
            let w1 = head(tail(rs));
            let ov = tail(tail(rs));
            let nov = (if ((ov.len() > 0) && ov.contains_key(off)) { map_del(ov, off) } else { ov });
            if ((nw0 == w0) && al_eq(nov, ov)) {
                rs
            } else if ((w1 == 0) && (nov.len() == 0)) {
                nw0
            } else {
                cons(nw0, cons(w1, nov))
            }
        }
    } else if ((c >= 0) && ((off & 7) == 0) && (off <= -168) && (off >= -312)) {
        let slot = al_wrap(((al_wrap((-16 - off)) >> 3) - 19));
        let w0 = (if numberp(rs) { rs } else { head(rs) });
        let w1 = (if numberp(rs) { 0 } else { head(tail(rs)) });
        let ov = (if numberp(rs) { HashMap::new() } else { tail(tail(rs)) });
        let nw1 = xav_rs_set_lane(w1, slot, c);
        let nov = (if ((ov.len() > 0) && ov.contains_key(off)) { map_del(ov, off) } else { ov });
        if ((nw1 == w1) && al_eq(nov, ov)) {
            rs
        } else if ((nw1 == 0) && (nov.len() == 0)) {
            w0
        } else {
            cons(w0, cons(nw1, nov))
        }
    } else {
        let w0a = (if numberp(rs) { rs } else { head(rs) });
        let w1a = (if numberp(rs) { 0 } else { head(tail(rs)) });
        let ov = (if numberp(rs) { HashMap::new() } else { tail(tail(rs)) });
        let w0 = if (((off & 7) == 0) && (off <= -16) && (off >= -160)) {
            xav_rs_set_lane(w0a, (al_wrap((-16 - off)) >> 3), 0)
        } else {
            w0a
        };
        let w1 = if (((off & 7) == 0) && (off <= -168) && (off >= -312)) {
            xav_rs_set_lane(w1a, al_wrap(((al_wrap((-16 - off)) >> 3) - 19)), 0)
        } else {
            w1a
        };
        let oldv = (if (ov.len() == 0) { None } else { ov.get(off) });
        if ((w0 == w0a) && (w1 == w1a) && al_eq(oldv, val)) {
            rs
        } else {
            let nov = (if val.is_none() { map_del(ov, off) } else { map_put(ov, off, val) });
            if ((w1 == 0) && (nov.len() == 0)) {
                w0
            } else {
                cons(w0, cons(w1, nov))
            }
        }
    }
}

/// Delete slot tag at rbp-relative offset `off` from compact bit-packed `rs`.
pub fn xav_rs_del(rs: XaiRslotsMap, off: i64) -> XaiRslotsMap {
    if al_eq(rs, 0) {
        rs
    } else {
        xav_rs_put(rs, off, None)
    }
}

/// Join two 3-bit slot codes `ca`, `cb` using the exact `xav-rslots-merge-val` lattice.
// local
fn xav_rs_merge_code(ca: i64, cb: i64) -> i64 {
    if ((ca == 6) || (cb == 6)) {
        6
    } else if ((ca == 7) || (cb == 7)) {
        7
    } else if ((ca == 5) || (cb == 5)) {
        5
    } else if ((ca == 4) || (cb == 4)) {
        4
    } else if ((ca == 2) || (cb == 2)) {
        2
    } else if ((ca == 3) || (cb == 3)) {
        3
    } else if ((ca == 1) && (cb == 1)) {
        1
    } else {
        0
    }
}

/// Merge differing 3-bit lanes of two 57-bit fixnum slot words `wa`, `wb` (19 lanes, bounded by `sh < 57`).
// local
fn xav_rs_merge_word(wa: i64, wb: i64, diff: i64, sh: i64) -> i64 {
    if ((diff == 0) || (sh >= 57)) {
        wa
    } else if ((diff & 7) == 0) {
        xav_rs_merge_word(wa, wb, (diff >> 3), al_wrap((sh + 3)))
    } else {
        let ca = ((wa >> (sh & 63)) & 7);
        let cb = ((wb >> (sh & 63)) & 7);
        let cm = xav_rs_merge_code(ca, cb);
        let wa1 = if (cm == ca) {
            wa
        } else {
            ((wa & (al_wrap((7 << (sh & 63))) ^ -1)) | al_wrap((cm << (sh & 63))))
        };
        xav_rs_merge_word(wa1, wb, (diff >> 3), al_wrap((sh + 3)))
    }
}

/// Join stack-slot taints. A call-clobbered dead spill (`'clob`) dominates `'adr`, which dominates plain raw taint;
/// an allocation pointer survives only when both paths agree.
pub fn xav_rslots_merge_val(va: Val, vb: Val) -> Val {
    if (al_eq(va, sym("clob")) || al_eq(vb, sym("clob"))) {
        sym("clob")
    } else if (al_eq(va, sym("adr")) || al_eq(vb, sym("adr"))) {
        sym("adr")
    } else if (al_eq(va, true) || al_eq(vb, true)) {
        true
    } else if (al_eq(va, sym("alloc")) && al_eq(vb, sym("alloc"))) {
        sym("alloc")
    } else if (al_eq(va, sym("alloc")) || al_eq(vb, sym("alloc"))) {
        true
    } else if (al_eq(va, sym("uninit")) || al_eq(vb, sym("uninit"))) {
        sym("uninit")
    } else if (al_eq(va, sym("nfx")) || al_eq(vb, sym("nfx"))) {
        sym("nfx")
    } else if (al_eq(va, sym("nfx-nil")) || al_eq(vb, sym("nfx-nil"))) {
        sym("nfx-nil")
    } else if (al_eq(va, sym("fx")) && al_eq(vb, sym("fx"))) {
        sym("fx")
    } else {
        None
    }
}

/// Update only left-hand overflow slots whose taint changes in the join.
pub fn xav_rslots_merge_left(ks: XaiIntList, a: XaiRslotsOv, b: XaiRslotsOv) -> XaiRslotsOv {
    if ks.is_none() {
        a
    } else {
        let k = head(ks);
        let old = a.get(k);
        let v = xav_rslots_merge_val(old, b.get(k));
        xav_rslots_merge_left(tail(ks), (if al_eq(v, old) { a } else { (if v.is_none() { map_del(a, k) } else { map_put(a, k, v) }) }), b)
    }
}

/// Add right-only overflow slots not in `orig-a`, demoting allocation pointers that lack left-hand proof.
pub fn xav_rslots_merge_right(ks: XaiIntList, orig_a: XaiRslotsOv, acc: XaiRslotsOv, b: XaiRslotsOv) -> XaiRslotsOv {
    if ks.is_none() {
        acc
    } else {
        let k = head(ks);
        let v = (if orig_a.contains_key(k) { None } else { xav_rslots_merge_val(None, b.get(k)) });
        xav_rslots_merge_right(tail(ks), orig_a, (if v.is_none() { acc } else { map_put(acc, k, v) }), b)
    }
}

/// Compare two overflow HAMT rslots maps by key/value eq without invoking generic equal.
// local
fn xav_rslots_ov_eq_loop(ks: XaiIntList, a: XaiRslotsOv, b: XaiRslotsOv) -> bool {
    if ks.is_none() {
        true
    } else if al_truthy(&({
        let k = head(ks);
        (b.contains_key(k) && al_eq(a.get(k), b.get(k)))
    })) {
        xav_rslots_ov_eq_loop(tail(ks), a, b)
    } else {
        None
    }
}

/// Fast pointer-first equality for overflow HAMT rslots maps.
// local
fn xav_rslots_ov_eq_p(a: XaiRslotsOv, b: XaiRslotsOv) -> bool {
    if al_eq(a, b) {
        true
    } else if (!(a.len() == b.len())) {
        None
    } else if (a.len() == 0) {
        true
    } else {
        xav_rslots_ov_eq_loop(map_keys(a), a, b)
    }
}

/// Merge two overflow HAMT rslots maps keeping `a` pointer-identical when unchanged.
// local
fn xav_rslots_ov_merge(a: XaiRslotsOv, b: XaiRslotsOv) -> XaiRslotsOv {
    if al_eq(a, b) {
        a
    } else if (a.len() == 0) {
        xav_rslots_merge_right(map_keys(b), a, a, b)
    } else if (b.len() == 0) {
        xav_rslots_merge_left(map_keys(a), a, b)
    } else {
        xav_rslots_merge_right(map_keys(b), a, xav_rslots_merge_left(map_keys(a), a, b), b)
    }
}

/// Fast O(1) equality for compact bit-packed `rslots` (1 instruction for <= 19-slot frames).
pub fn xav_rslots_eq_p(a: XaiRslotsMap, b: XaiRslotsMap) -> bool {
    if al_eq(a, b) {
        true
    } else if (numberp(a) || numberp(b)) {
        None
    } else {
        if (head(a) == head(b)) {
            if (head(tail(a)) == head(tail(b))) {
                xav_rslots_ov_eq_p(tail(tail(a)), tail(tail(b)))
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Fold overflow keys `ks` into `acc` using full `(xav-rs-get a k)` / `(xav-rs-get b k)` so mixed packed+overflow slots stay canonical.
// local
fn xav_rslots_merge_ov_keys(ks: XaiIntList, a: XaiRslotsMap, b: XaiRslotsMap, acc: XaiRslotsMap) -> XaiRslotsMap {
    if ks.is_none() {
        acc
    } else {
        let k = head(ks);
        let v = xav_rslots_merge_val(xav_rs_get(a, k), xav_rs_get(b, k));
        xav_rslots_merge_ov_keys(tail(ks), a, b, xav_rs_put(acc, k, v))
    }
}

/// True when any overflow key in `ks` falls in the 38-slot packed range (`-312..-16`, 8-aligned; only synthetic legacy `'alloc` slots).
// local
fn xav_rs_ov_has_packed_p(ks: XaiIntList) -> bool {
    if ks.is_none() {
        None
    } else if al_truthy(&({
        let k = head(ks);
        ((k <= -16) && ((k >= -312) && ((k & 7) == 0)))
    })) {
        true
    } else {
        xav_rs_ov_has_packed_p(tail(ks))
    }
}

/// Merge two compact bit-packed `rslots` values with zero allocation for <= 19-slot frames and shared-HAMT fast paths.
pub fn xav_rslots_merge(a: XaiRslotsMap, b: XaiRslotsMap) -> XaiRslotsMap {
    if al_eq(a, b) {
        a
    } else if (numberp(a) && numberp(b)) {
        xav_rs_merge_word(a, b, (a ^ b), 0)
    } else {
        let w0a = (if numberp(a) { a } else { head(a) });
        let w1a = (if numberp(a) { 0 } else { head(tail(a)) });
        let ova = (if numberp(a) { HashMap::new() } else { tail(tail(a)) });
        let w0b = (if numberp(b) { b } else { head(b) });
        let w1b = (if numberp(b) { 0 } else { head(tail(b)) });
        let ovb = (if numberp(b) { HashMap::new() } else { tail(tail(b)) });
        let nw0 = (if (w0a == w0b) { w0a } else { xav_rs_merge_word(w0a, w0b, (w0a ^ w0b), 0) });
        let nw1 = (if (w1a == w1b) { w1a } else { xav_rs_merge_word(w1a, w1b, (w1a ^ w1b), 0) });
        if (al_eq(ova, ovb) || ((ova.len() == 0) && (ovb.len() == 0))) {
            if ((nw1 == 0) && (ova.len() == 0)) {
                nw0
            } else if ((!numberp(a)) && (nw0 == w0a) && (nw1 == w1a)) {
                a
            } else {
                cons(nw0, cons(nw1, ova))
            }
        } else {
            let ka = (if (ova.len() == 0) { None } else { map_keys(ova) });
            let kb = (if (ovb.len() == 0) { None } else { map_keys(ovb) });
            if (al_truthy(&(xav_rs_ov_has_packed_p(ka))) || al_truthy(&(xav_rs_ov_has_packed_p(kb)))) {
                let base = (if (nw1 == 0) { nw0 } else { cons(nw0, cons(nw1, HashMap::new())) });
                let r1 = (if ka.is_none() { base } else { xav_rslots_merge_ov_keys(ka, a, b, base) });
                let r2 = (if kb.is_none() { r1 } else { xav_rslots_merge_ov_keys(kb, a, b, r1) });
                if al_truthy(&(xav_rslots_eq_p(a, r2))) {
                    a
                } else {
                    r2
                }
            } else {
                let nov0 = (if ka.is_none() { ova } else { xav_rslots_merge_left(ka, ova, ovb) });
                let nov = (if kb.is_none() { nov0 } else { xav_rslots_merge_right(kb, ova, nov0, ovb) });
                if ((nw1 == 0) && (nov.len() == 0)) {
                    nw0
                } else if ((!numberp(a)) && (nw0 == w0a) && (nw1 == w1a) && al_eq(nov, ova)) {
                    a
                } else {
                    cons(nw0, cons(nw1, nov))
                }
            }
        }
    }
}

/// True when any slot in 57-bit word `w` (starting at `slot`, bounded to `rem` lanes) is raw (`5/6/7`) below `hi` or `'uninit` (`4`) below `lo`.
pub fn xav_rs_word_bad_p(w: i64, slot: i64, rem: i64, lo: i64, hi: i64) -> bool {
    if ((w == 0) || (rem <= 0) || (slot >= hi)) {
        None
    } else {
        let c = (w & 7);
        if ((c >= 5) || ((c == 4) && (slot < lo))) {
            true
        } else {
            xav_rs_word_bad_p((w >> 3), al_wrap((slot + 1)), al_wrap((rem - 1)), lo, hi)
        }
    }
}

/// Clear every `'fx` (code 1) 3-bit lane in 57-bit word `w` to `0` (`nil`), bounded by `sh < 57`.
pub fn xav_rs_word_drop_fx(w: i64, cur: i64, sh: i64) -> i64 {
    if ((cur == 0) || (sh >= 57)) {
        w
    } else if ((cur & 7) == 1) {
        xav_rs_word_drop_fx((w & (al_wrap((7 << (sh & 63))) ^ -1)), (cur >> 3), al_wrap((sh + 3)))
    } else {
        xav_rs_word_drop_fx(w, (cur >> 3), al_wrap((sh + 3)))
    }
}

/// Test whether GPR `r` is marked non-fixnum-tagged in the 16-bit `nfx` mask.
pub fn xav_nfx_p(nfx: i64, r: i64) -> bool {
    (!((nfx & xav_bit(r)) == 0))
}

/// Set GPR `r`'s non-fixnum bit in the 16-bit `nfx` mask.
pub fn xav_nfx_set(nfx: i64, r: i64) -> i64 {
    (nfx | xav_bit(r))
}

/// Clear GPR `r`'s non-fixnum bit in the 16-bit `nfx` mask.
pub fn xav_nfx_clr(nfx: i64, r: i64) -> i64 {
    (nfx & ((xav_bit(r) ^ 65535) & 65535))
}

/// Set or clear GPR `r`'s non-fixnum bit in `nfx` according to `flag`.
pub fn xav_nfx_put(nfx: i64, r: i64, flag: Val) -> i64 {
    if al_truthy(&(flag)) {
        xav_nfx_set(nfx, r)
    } else {
        xav_nfx_clr(nfx, r)
    }
}

/// Format an x86-64 GPR index (0..15) as its canonical register name for diagnostics.
pub fn xav_reg_name(r: i64) -> String {
    match r {
        0 => {
            "rax"
        }
        1 => {
            "rcx"
        }
        2 => {
            "rdx"
        }
        3 => {
            "rbx"
        }
        4 => {
            "rsp"
        }
        5 => {
            "rbp"
        }
        6 => {
            "rsi"
        }
        7 => {
            "rdi"
        }
        8 => {
            "r8"
        }
        9 => {
            "r9"
        }
        10 => {
            "r10"
        }
        11 => {
            "r11"
        }
        12 => {
            "r12"
        }
        13 => {
            "r13"
        }
        14 => {
            "r14"
        }
        15 => {
            "r15"
        }
        _ => {
            concat("r?", r.to_string())
        }
    }
}

/// Normalize numeric or string IR labels into a unified map key.
pub fn xav_lbl_key(lbl: Val) -> Val {
    if numberp(lbl) {
        concat(".L#", lbl.to_string())
    } else {
        lbl
    }
}

/// Validate that a conditional jump/cmov mnemonic suffix is one of the 14 supported x86-64 codes.
pub fn xav_valid_cc_p(cc: Val) -> bool {
    if (!stringp(cc)) {
        None
    } else {
        (
            (cc == "e") ||
            (
                (cc == "ne") ||
                (
                    (cc == "l") ||
                    (
                        (cc == "le") ||
                        (
                            (cc == "g") ||
                            (
                                (cc == "ge") ||
                                (
                                    (cc == "b") ||
                                    (
                                        (cc == "be") ||
                                        (
                                            (cc == "a") ||
                                            ((cc == "ae") || ((cc == "o") || ((cc == "no") || ((cc == "s") || (cc == "ns")))))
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

/// Non-returning trap/error/unwind labels in Alien runtime (audited against src/xa_rt_*.aln;
/// NEVER wildcard rt_sb_ or rt_sandbox_ because rt_sandbox_tick & rt_sb_chk_cap return normally!).
/// Dispatches on byte 3 after confirming the "rt_" prefix for O(1) rejection of non-trap symbols.
pub fn xav_trap_label_p(lbl: Val) -> bool {
    if (!(stringp(lbl) && (lbl.len() >= 6) && al_truthy(&(string_eq_at(lbl, 0, "rt_"))))) {
        None
    } else {
        match al_at(lbl, 3) {
            98 => {
                (
                    (lbl == "rt_b_error") ||
                    ((lbl == "rt_b_error_sb") || ((lbl == "rt_bytes_notstr") || (lbl == "rt_bad_ret")))
                )
            }
            99 => {
                ((lbl == "rt_cap_err") || (lbl == "rt_contract_err"))
            }
            100 => {
                (lbl == "rt_div_zero")
            }
            101 => {
                string_eq_at(lbl, 0, "rt_err_")
            }
            102 => {
                ((lbl == "rt_fatal") || (lbl == "rt_fx_ovf"))
            }
            103 => {
                (lbl == "rt_gc_oom")
            }
            105 => {
                (lbl == "rt_io_err")
            }
            111 => {
                ((lbl == "rt_oom") || (lbl == "rt_oob_err"))
            }
            112 => {
                (lbl == "rt_prim_oob")
            }
            115 => {
                al_or(
                    string_eq_at(lbl, 0, "rt_sb_unwind"),
                    || (
                        (lbl == "rt_sandbox_fuel_err") ||
                        (
                            (lbl == "rt_sandbox_mem_err") ||
                            (
                                (lbl == "rt_sandbox_stack_err") ||
                                (
                                    (lbl == "rt_sb_stack_err") ||
                                    (
                                        (lbl == "rt_sb_cap_err") ||
                                        (
                                            (lbl == "rt_sb_bad_lim") ||
                                            (
                                                (lbl == "rt_sb_bad_arity") ||
                                                (
                                                    (lbl == "rt_sb_fn_notstr") ||
                                                    (
                                                        (lbl == "rt_sb_nested_err") ||
                                                        (
                                                            (lbl == "rt_sb_nested_sb_err") ||
                                                            ((lbl == "rt_sb_nested_try_err") || (lbl == "rt_sb_do_longjmp"))
                                                        )
                                                    )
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
            116 => {
                (lbl == "rt_type_err")
            }
            117 => {
                (lbl == "rt_unwind_return")
            }
            _ => {
                None
            }
        }
    }
}

/// O(1) byte-dispatched check for variadic `(rdi=argc, rsi=argv)` runtime helpers matching `xa-be-x64-rt-variadic-p`.
pub fn xav_rt_variadic_name_p(lbl: String) -> bool {
    if (!((lbl.len() >= 8) && al_truthy(&(string_eq_at(lbl, 0, "rt_b_"))))) {
        None
    } else {
        match al_at(lbl, 5) {
            97 => {
                ((lbl == "rt_b_append") || ((lbl == "rt_b_apply") || (lbl == "rt_b_add")))
            }
            101 => {
                (lbl == "rt_b_error")
            }
            102 => {
                ((lbl == "rt_b_funcall") || (lbl == "rt_b_fx_sub_v"))
            }
            108 => {
                (lbl == "rt_b_list")
            }
            109 => {
                ((lbl == "rt_b_mul") || (lbl == "rt_b_map_new"))
            }
            112 => {
                ((lbl == "rt_b_print") || (lbl == "rt_b_print_err"))
            }
            115 => {
                ((lbl == "rt_b_string_append") || (lbl == "rt_b_sub"))
            }
            118 => {
                (lbl == "rt_b_vec")
            }
            120 => {
                (
                    (lbl == "rt_b_xa_jit_sandbox") ||
                    ((lbl == "rt_b_xa_jit_sandbox_stats") || (lbl == "rt_b_xa_jit_sandbox_isolated"))
                )
            }
            _ => {
                None
            }
        }
    }
}

/// Populate a HAMT membership set from a list of keys via checked higher-order fold.
pub fn xav_build_set_loop<K>(xs: Vec<K>, m: HashMap<K, bool>) -> HashMap<K, bool> {
    xav_list_fold((|acc: HashMap<K, bool>, x: K| -> HashMap<K, bool> {
        map_put(acc, x, true)
    }), m, xs)
}

/// Map a list of keys to a shared value via checked higher-order fold.
pub fn xav_build_mask_map_loop<K, V>(xs: Vec<K>, mask: V, m: HashMap<K, V>) -> HashMap<K, V> {
    xav_list_fold((|acc: HashMap<K, V>, x: K| -> HashMap<K, V> {
        map_put(acc, x, mask)
    }), m, xs)
}

/// Identifies runtime calls whose result in `rax` is raw/unboxed or undefined/clobbered (never a valid GC-traced
/// Alien `val`): integer/u64/bool unboxers and probes, float/vector-scratch helpers returning in `xmm0` or frame
/// scratch, void helpers, and raw/void-returning `rt_ffi_*` helpers.
pub fn xav_rt_i64_unbox_p(tgt: Val) -> Val {
    if (tgt == "rt_val_to_i64") {
        true
    } else {
        if (tgt == "rt_val_to_raw_i64") {
            true
        } else {
            if (tgt == "rt_w1d_val_to_low_u64") {
                true
            } else {
                if (tgt == "rt_w1d_in_nursery") {
                    true
                } else {
                    if (tgt == "rt_w1d_strbuf_writable") {
                        true
                    } else {
                        if (tgt == "rt_w1d_vec_writable") {
                            true
                        } else {
                            if (tgt == "rt_w1d_hash_seed") {
                                true
                            } else {
                                if (tgt == "rt_b_i64_bit_raw") {
                                    true
                                } else {
                                    if (tgt == "rt_cmp") {
                                        true
                                    } else {
                                        if (tgt == "rt_cmp_i") {
                                            true
                                        } else {
                                            if (tgt == "rt_equal_bool") {
                                                true
                                            } else {
                                                if (tgt == "rt_f32_to_f16") {
                                                    true
                                                } else {
                                                    if (tgt == "rt_f64_unbox") {
                                                        true
                                                    } else {
                                                        if (tgt == "rt_f64_from_i64_u") {
                                                            true
                                                        } else {
                                                            if (tgt == "rt_f64_both") {
                                                                true
                                                            } else {
                                                                if (tgt == "rt_f16_to_f32") {
                                                                    true
                                                                } else {
                                                                    if (tgt == "rt_b_f64_vec_sum_u") {
                                                                        true
                                                                    } else {
                                                                        if (tgt == "rt_b_f64_vec_dot_u") {
                                                                            true
                                                                        } else {
                                                                            if (tgt == "rt_ext_bytes_f32_dot_at_u") {
                                                                                true
                                                                            } else {
                                                                                if (tgt == "rt_ext_bytes_f32_l2_at_u") {
                                                                                    true
                                                                                } else {
                                                                                    if (tgt == "rt_fma_soft_f64") {
                                                                                        true
                                                                                    } else {
                                                                                        if (tgt == "rt_fma_soft_f32") {
                                                                                            true
                                                                                        } else {
                                                                                            if (tgt == "rt_fmsub_soft_f64") {
                                                                                                true
                                                                                            } else {
                                                                                                if (tgt == "rt_fmsub_soft_f32") {
                                                                                                    true
                                                                                                } else {
                                                                                                    if (tgt == "rt_soft_f64_floor") {
                                                                                                        true
                                                                                                    } else {
                                                                                                        if (tgt == "rt_soft_f64_ceil") {
                                                                                                            true
                                                                                                        } else {
                                                                                                            if (tgt == "rt_soft_f64_trunc") {
                                                                                                                true
                                                                                                            } else {
                                                                                                                if (tgt == "rt_soft_f64_round") {
                                                                                                                    true
                                                                                                                } else {
                                                                                                                    if (tgt == "rt_rem_slot") {
                                                                                                                        true
                                                                                                                    } else {
                                                                                                                        if (tgt == "rt_arena_enter") {
                                                                                                                            true
                                                                                                                        } else {
                                                                                                                            if (tgt == "rt_arena_unwind_to") {
                                                                                                                                true
                                                                                                                            } else {
                                                                                                                                if (tgt == "rt_arena_unwind_to_depth") {
                                                                                                                                    true
                                                                                                                                } else {
                                                                                                                                    if (tgt == "rt_arena_exit_mv") {
                                                                                                                                        true
                                                                                                                                    } else {
                                                                                                                                        if (tgt == "rt_sandbox_tick") {
                                                                                                                                            true
                                                                                                                                        } else {
                                                                                                                                            if (tgt == "rt_ffi_f64_dot_ptr_u") {
                                                                                                                                                true
                                                                                                                                            } else {
                                                                                                                                                if (tgt == "rt_ffi_cleanup_pop_one") {
                                                                                                                                                    true
                                                                                                                                                } else {
                                                                                                                                                    if (tgt == "rt_ffi_cleanup_unwind") {
                                                                                                                                                        true
                                                                                                                                                    } else {
                                                                                                                                                        if (tgt == "rt_ffi_set_last_err") {
                                                                                                                                                            true
                                                                                                                                                        } else {
                                                                                                                                                            if (tgt == "rt_ffi_clear_last_err") {
                                                                                                                                                                true
                                                                                                                                                            } else {
                                                                                                                                                                if (tgt == "rt_ffi_set_last_err_val") {
                                                                                                                                                                    true
                                                                                                                                                                } else {
                                                                                                                                                                    al_or(
                                                                                                                                                                        (if stringp(tgt) { string_eq_at(tgt, 0, "rt_ffi_val_to_") } else { None }),
                                                                                                                                                                        || (xav_amir_vec_scratch_size(tgt) > 0)
                                                                                                                                                                    )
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
            }
        }
    }
}

/// Strictly non-allocating rt_* helpers (verified via CFG fixed-point over src/xa_rt_*.aln)
pub fn xav_rt_strict_noalloc_set() -> XaiStrSet {
    xav_build_set_loop(vec![
        "rt_b_car",
        "rt_b_cdr",
        "rt_b_cadr",
        "rt_b_cddr",
        "rt_b_caar",
        "rt_b_cdar",
        "rt_b_null",
        "rt_b_not",
        "rt_b_pairp",
        "rt_b_symbolp",
        "rt_b_stringp",
        "rt_b_numberp",
        "rt_b_vecp",
        "rt_b_mapp",
        "rt_b_slicep",
        "rt_b_pidp",
        "rt_b_f64p",
        "rt_b_i64_vecp",
        "rt_b_f64_vecp",
        "rt_b_f32_vecp",
        "rt_b_i32_vecp",
        "rt_b_u8_vecp",
        "rt_b_functionp",
        "rt_b_futurep",
        "rt_b_string_length",
        "rt_b_vec_len",
        "rt_b_map_len",
        "rt_b_slice_len",
        "rt_b_i64_vec_len",
        "rt_b_f64_vec_len",
        "rt_b_f32_vec_len",
        "rt_b_i32_vec_len",
        "rt_b_u8_vec_len",
        "rt_b_len",
        "rt_b_length",
        "rt_b_char_code",
        "rt_b_char_code_at",
        "rt_b_string_ref",
        "rt_b_eq",
        "rt_b_equal",
        "rt_equal_bool",
        "rt_cmp",
        "rt_cmp_i",
        "rt_b_fx_add",
        "rt_b_fx_sub",
        "rt_b_fx_sub_v",
        "rt_b_fx_mul",
        "rt_b_fx_div",
        "rt_b_fx_mod",
        "rt_b_fx_lt",
        "rt_b_fx_gt",
        "rt_b_fx_le",
        "rt_b_fx_ge",
        "rt_b_fx_eq",
        "rt_b_lt",
        "rt_b_le",
        "rt_b_gt",
        "rt_b_ge",
        "rt_b_num_eq",
        "rt_b_fxand",
        "rt_b_fxor",
        "rt_b_fxxor",
        "rt_b_fxshl",
        "rt_b_fxshr",
        "rt_b_bytes_skip_ws",
        "rt_b_bytes_scan_atom",
        "rt_b_bytes_find_byte",
        "rt_b_bytes_u32_at",
        "rt_b_bytes_u16_at",
        "rt_b_bytes_u56_at",
        "rt_b_bytes_u16be_at",
        "rt_b_bytes_u32be_at",
        "rt_b_fxmulhi",
        "rt_w1d_val_to_low_u64",
        "rt_b_u64_add_carry",
        "rt_b_u64_sub_borrow",
        "rt_b_u64_eq",
        "rt_b_u64_lt",
        "rt_b_u64_le",
        "rt_b_u64_gt",
        "rt_b_u64_ge",
        "rt_b_i64_bit_raw",
        "rt_b_i64_popcnt",
        "rt_b_i64_ctz",
        "rt_b_i64_clz",
        "rt_b_bytes_byte",
        "rt_b_bytes_find_non_ascii",
        "rt_b_bytes_find_byte_in",
        "rt_b_crc32_ieee_str",
        "rt_b_crc32_ieee_u8_vec",
        "rt_b_adler32_update",
        "rt_b_adler32_combine",
        "rt_ext_bytes_len",
        "rt_ext_bytes_u8_at",
        "rt_ext_bytes_u16_at",
        "rt_ext_bytes_u32_at",
        "rt_ext_bytes_eq",
        "rt_ext_bytes_eq_str_at",
        "rt_ext_bytes_cmp_str_range",
        "rt_ext_bytes_crc32c",
        "rt_ext_bytes_f32_dot_at_u",
        "rt_ext_bytes_f32_l2_at_u",
        "rt_mut_bytes_len",
        "rt_mut_bytes_u8_at",
        "rt_mut_bytes_u16_at",
        "rt_mut_bytes_u32_at",
        "rt_mut_bytes_set_u8",
        "rt_mut_bytes_set_u16",
        "rt_mut_bytes_set_u32",
        "rt_mut_bytes_set_i64",
        "rt_mut_bytes_fill",
        "rt_mut_bytes_copy_from",
        "rt_mut_bytes_swizzle4",
        "rt_mut_bytes_color_conv",
        "rt_mut_bytes_png_unfilter",
        "rt_mut_bytes_yuv420_to_rgba",
        "rt_b_bytes_find_json_special",
        "rt_b_bytes_skip_json_ws",
        "rt_b_bytes_find_html_special",
        "rt_fma_soft_f64",
        "rt_fma_soft_f32",
        "rt_fmsub_soft_f64",
        "rt_fmsub_soft_f32",
        "rt_w1d_strbuf_writable",
        "rt_w1d_in_nursery",
        "rt_w1d_vec_writable",
        "rt_w1d_hash_seed",
        "rt_x64_wr_slow",
        "rt_b_i32_vec_ref",
        "rt_b_u8_vec_ref",
        "rt_b_u8_vec_u16_at",
        "rt_b_u8_vec_u32_at",
        "rt_b_u8_vec_u56_at",
        "rt_b_u8_vec_find",
        "rt_b_u8_vec_sum",
        "rt_b_nth",
        "rt_b_assoc",
        "rt_b_member",
        "rt_b_f64_vec_sum_u",
        "rt_b_f64_vec_dot_u",
        "rt_b_map_get",
        "rt_b_map_has",
        "rt_b_map_get_raw",
        "rt_b_map_has_raw",
        "rt_b_map_get_sym_raw",
        "rt_b_map_has_sym_raw",
        "rt_b_map_get_id_sub",
        "rt_b_map_get_str_sub",
        "rt_map_get_str_range",
        "rt_b_string_eq_at",
        "rt_b_string_find",
        "rt_b_slice_ref",
        "rt_b_slice_eq",
        "rt_str_range_eq",
        "rt_b_f64_eq",
        "rt_b_f64_lt",
        "rt_b_f64_gt",
        "rt_f64_unbox",
        "rt_f64_from_i64_u",
        "rt_f64_both",
        "rt_big_cmp_abs",
        "rt_crc32c_hw",
        "rt_el_core",
        "rt_ryu_ent_mv",
        "rt_slice_chk",
        "rt_sha256_blocks_shani",
        "rt_sha1_blocks_shani",
        "rt_ffi_find_json_special",
        "rt_ffi_skip_json_ws",
        "rt_ffi_span_eq",
        "rt_ffi_memeq",
        "rt_ffi_copy_at",
        "rt_ffi_memcpy",
        "rt_ffi_read_u8",
        "rt_ffi_write_u8",
        "rt_ffi_read_i64_fx",
        "rt_ffi_read_i32",
        "rt_ffi_read_u32",
        "rt_ffi_write_i32",
        "rt_ffi_write_i64",
        "rt_ffi_write_f64",
        "rt_ffi_write_f32",
        "rt_ffi_read_u32_be",
        "rt_ffi_write_u32_be",
        "rt_ffi_write_u64_be",
        "rt_ffi_f64_dot_ptr_u",
        "rt_ffi_scan_copy_json_str",
        "rt_ffi_parse_i64_to",
        "rt_ffi_parse_f64_to",
        "rt_ffi_read_leb128_to",
        "rt_ffi_read_zigzag_to",
        "rt_ffi_read_zigzag_array",
        "rt_ffi_write_i64_dec",
        "rt_ffi_write_leb128",
        "rt_ffi_write_zigzag",
        "rt_ffi_write_zigzag_from",
        "rt_ffi_write_zigzag_array",
        "rt_val_to_i64",
        "rt_val_to_raw_i64",
        "rt_rem_slot",
        "rt_cell_set",
        "rt_sandbox_tick",
        "rt_sb_chk_cap",
        "rt_tail_guard_chk",
        "rt_arena_unwind_to",
        "rt_arena_unwind_to_depth",
        "rt_fma_soft_f64",
        "rt_fma_soft_f32",
        "rt_fmsub_soft_f64",
        "rt_fmsub_soft_f32",
        "rt_fma_soft_v2f64",
        "rt_fma_soft_v4f32",
        "rt_f16_to_f32",
        "rt_f32_to_f16",
        "rt_f16_widen_v",
        "rt_f16_narrow_v",
        "rt_soft_f64_floor",
        "rt_soft_f64_ceil",
        "rt_soft_f64_trunc",
        "rt_soft_f64_round"
    ], HashMap::new())
}

/// Decode an uncounted no-heap-regs `[rbp - 8]` tag `0x5A5A5A00 | (q12 << 4) | q13` into its 8-bit `(q12<<4)|q13`
/// payload (with `q12`/`q13` in `{0, 2..6}`, at least one non-zero and distinct), or `0` for any other immediate.
pub fn xav_amir_nhr_hdr_meta(imm: i64) -> i64 {
    if (!((imm >> 8) == 5921370)) {
        0
    } else {
        let q12 = ((imm >> 4) & 15);
        let q13 = (imm & 15);
        let ok12 = ((q12 == 0) || ((q12 >= 2) && (q12 <= 6)));
        let ok13 = ((q13 == 0) || ((q13 >= 2) && (q13 <= 6)));
        if (al_truthy(&(ok12)) &&
            al_truthy(&(ok13)) &&
            ((q12 > 0) || (q13 > 0)) &&
            ((q12 == 0) || (q13 == 0) || (!(q12 == q13)))) {
            (imm & 255)
        } else {
            0
        }
    }
}

/// Leaf rt_* helpers proven to ONLY write rax(0) (preserve all other GPRs and all XMM0..15)
pub fn xav_rt_rax_only_set() -> XaiStrSet {
    xav_build_set_loop(vec![
        "rt_b_car",
        "rt_b_cdr",
        "rt_b_vec_len",
        "rt_b_map_len",
        "rt_b_slice_len",
        "rt_b_string_length",
        "rt_b_i64_vec_len",
        "rt_b_f64_vec_len",
        "rt_b_char_code",
        "rt_sandbox_tick",
        "rt_sb_chk_cap"
    ], HashMap::new())
}

/// rt_* helpers proven to clobber only (rax, rcx, rdx, rsi) and preserve r8..r11 + XMM0..15
/// (rt_cmp / rt_cmp_i: the O1 branch codegen keeps chained-compare operands in r8..r11 across the call; the integer,
/// BigInt and dynamic boxed-f64 slow paths touch only rax/rcx/rdx and the f64 wrappers save and restore the rest.)
pub fn xav_rt_cca_preserve_set() -> XaiStrSet {
    xav_build_set_loop(vec!["rt_b_char_code_at", "rt_b_string_ref", "rt_cmp", "rt_cmp_i"], HashMap::new())
}

/// Audited allowlist of rt_* helpers proven XMM-preserving (xmm_clob == 0 across all returning
/// paths in src/xa_rt_*.aln). Any rt_* helper NOT listed here or in xav-rt-xmm-partial-map
/// fails closed and clobbers ALL xmm0..15 (65535)!
pub fn xav_rt_xmm_preserve_set() -> XaiStrSet {
    xav_build_set_loop(vec![
        "rt_alloc",
        "rt_gc",
        "rt_alloc_cell",
        "rt_alloc_clo",
        "rt_cons_slow",
        "rt_f64_box_slow",
        "rt_f64_xmm0_to_int",
        "rt_rem_slot",
        "rt_cell_set",
        "rt_val_to_i64",
        "rt_val_to_raw_i64",
        "rt_i64_to_val",
        "rt_intern_buf",
        "rt_cstr_to_num",
        "rt_slice_chk",
        "rt_sandbox_tick",
        "rt_sb_chk_cap",
        "rt_add2",
        "rt_sub2",
        "rt_mul2",
        "rt_div2",
        "rt_mod2",
        "rt_neg",
        "rt_cmp",
        "rt_cmp_i",
        "rt_b_add",
        "rt_b_sub",
        "rt_b_mul",
        "rt_b_fx_add",
        "rt_b_fx_sub",
        "rt_b_fx_sub_v",
        "rt_b_fx_mul",
        "rt_b_fx_div",
        "rt_b_fx_mod",
        "rt_b_fx_lt",
        "rt_b_fx_gt",
        "rt_b_fx_le",
        "rt_b_fx_ge",
        "rt_b_fx_eq",
        "rt_b_fxand",
        "rt_b_fxor",
        "rt_b_fxxor",
        "rt_b_fxshl",
        "rt_b_fxshr",
        "rt_b_eq",
        "rt_b_lt",
        "rt_b_gt",
        "rt_b_le",
        "rt_b_ge",
        "rt_b_num_eq",
        "rt_b_cons",
        "rt_b_car",
        "rt_b_cdr",
        "rt_b_cadr",
        "rt_b_cddr",
        "rt_b_caar",
        "rt_b_cdar",
        "rt_b_list",
        "rt_b_append",
        "rt_b_reverse",
        "rt_fbip_reverse",
        "rt_b_nth",
        "rt_b_null",
        "rt_b_not",
        "rt_b_pairp",
        "rt_b_symbolp",
        "rt_b_stringp",
        "rt_b_numberp",
        "rt_b_vecp",
        "rt_b_mapp",
        "rt_b_slicep",
        "rt_b_pidp",
        "rt_b_f64p",
        "rt_b_i64_vecp",
        "rt_b_f64_vecp",
        "rt_b_f32_vecp",
        "rt_b_i32_vecp",
        "rt_b_u8_vecp",
        "rt_b_functionp",
        "rt_b_futurep",
        "rt_b_len",
        "rt_b_length",
        "rt_b_elt",
        "rt_b_string_length",
        "rt_b_vec_len",
        "rt_b_map_len",
        "rt_b_slice_len",
        "rt_b_i64_vec_len",
        "rt_b_f64_vec_len",
        "rt_b_f32_vec_len",
        "rt_b_i32_vec_len",
        "rt_b_u8_vec_len",
        "rt_b_vec",
        "rt_b_vec_ref",
        "rt_b_vec_set",
        "rt_fbip_vec_set",
        "rt_b_i64_vec_make",
        "rt_b_i64_vec_from_list",
        "rt_b_i64_vec_ref",
        "rt_b_i64_vec_set",
        "rt_fbip_i64_vec_set",
        "rt_b_i64_vec_sum",
        "rt_b_i32_vec_make",
        "rt_b_i32_vec_from_list",
        "rt_b_i32_vec_ref",
        "rt_b_i32_vec_set",
        "rt_fbip_i32_vec_set",
        "rt_b_i32_vec_sum",
        "rt_b_u8_vec_make",
        "rt_b_u8_vec_from_list",
        "rt_b_u8_vec_ref",
        "rt_b_u8_vec_u16_at",
        "rt_b_u8_vec_u32_at",
        "rt_b_u8_vec_u56_at",
        "rt_b_u8_vec_set",
        "rt_fbip_u8_vec_set",
        "rt_b_u8_vec_sum",
        "rt_b_f64_vec_ref",
        "rt_b_char_code",
        "rt_b_char_code_at",
        "rt_b_string_ref",
        "rt_b_string_append",
        "rt_str_append2",
        "rt_b_string_downcase",
        "rt_b_string_join",
        "rt_b_string_eq_at",
        "rt_b_string_find",
        "rt_str_range_eq",
        "rt_b_substring",
        "rt_b_sub",
        "rt_b_slice",
        "rt_b_slice_eq",
        "rt_b_slice_ref",
        "rt_b_slice_to_string",
        "rt_b_slice_to_symbol",
        "rt_str_range_to_str",
        "rt_str_range_to_sym",
        "rt_b_string_to_number",
        "rt_b_number_to_string",
        "rt_b_string_to_symbol",
        "rt_b_symbol_to_string",
        "rt_b_sym",
        "rt_b_bytes_byte",
        "rt_b_bytes_concat",
        "rt_b_bytes_scan_atom",
        "rt_b_bytes_u32",
        "rt_b_bytes_u32_at",
        "rt_b_bytes_u64",
        "rt_b_bytes_u64_at",
        "rt_b_bytes_u16_at",
        "rt_b_bytes_u56_at",
        "rt_b_bytes_u16be_at",
        "rt_b_bytes_u32be_at",
        "rt_b_fxmulhi",
        "rt_w1d_val_to_low_u64",
        "rt_w1d_u64_to_val",
        "rt_w1d_i64_to_val",
        "rt_b_u64",
        "rt_b_u64_to_i64",
        "rt_b_u64_not",
        "rt_b_u64_bswap",
        "rt_b_u64_add",
        "rt_b_u64_sub",
        "rt_b_u64_mul",
        "rt_b_u64_mulhi",
        "rt_b_u64_div",
        "rt_b_u64_rem",
        "rt_b_u64_add_carry",
        "rt_b_u64_sub_borrow",
        "rt_b_u64_and",
        "rt_b_u64_or",
        "rt_b_u64_xor",
        "rt_b_u64_shl",
        "rt_b_u64_shr",
        "rt_b_u64_sar",
        "rt_b_u64_rotl",
        "rt_b_u64_rotr",
        "rt_b_u64_eq",
        "rt_b_u64_lt",
        "rt_b_u64_le",
        "rt_b_u64_gt",
        "rt_b_u64_ge",
        "rt_b_i64_bit_raw",
        "rt_b_i64_popcnt",
        "rt_b_i64_ctz",
        "rt_b_i64_clz",
        "rt_w1d_strbuf_writable",
        "rt_b_bytes_i64_at",
        "rt_b_bytes_patch_u32",
        "rt_b_bytes_write_file",
        "rt_b_make_map",
        "rt_b_map_get_sym_raw",
        "rt_b_map_get_id_sub",
        "rt_b_map_has_sym_raw",
        "rt_map_get_str_range",
        "rt_b_read_file",
        "rt_b_read_line",
        "rt_b_write_file",
        "rt_b_write_stdout",
        "rt_b_print_str",
        "rt_b_print_err_str",
        "rt_b_append_file",
        "rt_b_write_elf_raw",
        "rt_b_mmap_file",
        "rt_b_sys_argv",
        "rt_b_cli_args",
        "rt_b_sys_mkdir",
        "rt_b_sys_readdir",
        "rt_b_sys_rename",
        "rt_b_sys_stat",
        "rt_b_sys_lstat",
        "rt_b_sys_readlink",
        "rt_b_sys_getcwd",
        "rt_b_sys_time_ns",
        "rt_b_sys_wall_seconds",
        "rt_b_sys_unlink",
        "rt_b_self",
        "rt_b_send",
        "rt_b_make_pid",
        "rt_b_monitor",
        "rt_b_node_listen",
        "rt_b_unix_accept",
        "rt_b_unix_close",
        "rt_b_unix_connect",
        "rt_b_unix_listen",
        "rt_b_unix_read_line",
        "rt_b_unix_read_line_bounded",
        "rt_b_unix_write",
        "rt_b_unix_write_bounded",
        "rt_b_proc_spawn",
        "rt_b_proc_write",
        "rt_b_proc_read_line",
        "rt_b_proc_wait"
    ], HashMap::new())
}

/// Audited partial XMM clobber masks for rt_* helpers that touch a bounded subset of XMM/YMMs
/// (verified via fixed-point CFG audit of src/xa_rt_*.aln; axpy clobbers xmm0..8 = 511!)
pub fn xav_rt_xmm_partial_map() -> XaiStrIntMap {
    let m0 = HashMap::new();
    let m1 = xav_build_mask_map_loop(vec![
        "rt_equal_bool",
        "rt_b_equal",
        "rt_b_assoc",
        "rt_b_member",
        "rt_b_bytes_find_byte",
        "rt_b_u8_vec_find",
        "rt_b_map_get",
        "rt_b_map_get_raw",
        "rt_b_map_get_str_sub",
        "rt_b_map_has",
        "rt_b_map_has_raw",
        "rt_b_map_put",
        "rt_b_map_del",
        "rt_b_map_merge",
        "rt_b_map_from_pairs",
        "rt_fbip_map_put",
        "rt_b_recv",
        "rt_b_recv_timeout"
    ], 3, m0);
    let m2 = xav_build_mask_map_loop(vec![
        "rt_b_f64",
        "rt_b_f64_i64",
        "rt_b_f64_add",
        "rt_b_f64_sub",
        "rt_b_f64_mul",
        "rt_b_f64_div",
        "rt_b_f64_sqrt",
        "rt_b_f64_floor",
        "rt_b_f64_ceil",
        "rt_b_f64_trunc",
        "rt_b_f64_eq",
        "rt_b_f64_lt",
        "rt_b_f64_gt",
        "rt_b_f64_to_int",
        "rt_b_f64_to_str",
        "rt_b_int",
        "rt_b_f64_vec_add",
        "rt_b_f64_vec_mul",
        "rt_b_f64_vec_set",
        "rt_fbip_f64_vec_set",
        "rt_b_f64_vec_scale",
        "rt_b_f64_vec_from_list",
        "rt_b_print",
        "rt_b_print_err",
        "rt_b_at",
        "rt_b_put",
        "rt_b_str",
        "rt_b_format_sexp"
    ], 15, m1);
    let m3 = map_put(map_put(m2, "rt_b_f64_vec_sum", 31), "rt_b_f64_vec_sum_u", 31);
    let m4 = map_put(map_put(m3, "rt_b_f64_vec_dot", 63), "rt_b_f64_vec_dot_u", 63);
    let m5 = map_put(m4, "rt_b_bytes_skip_ws", 255);
    let m6 = map_put(m5, "rt_b_f64_vec_axpy", 511);
    let m7 = map_put(m6, "rt_fbip_f64_vec_axpy", 511);
    xav_build_mask_map_loop(vec!["rt_b_sha256", "rt_b_hmac_sha256", "rt_b_node_connect"], 2047, m7)
}

/// Tables record passed around: (list strict-noalloc-set rax-only-set cca-set xmm-preserve-set xmm-partial-map)
pub fn xav_make_rt_tables() -> Vec<Val> {
    vec![
        xav_rt_strict_noalloc_set(),
        xav_rt_rax_only_set(),
        xav_rt_cca_preserve_set(),
        xav_rt_xmm_preserve_set(),
        xav_rt_xmm_partial_map()
    ]
}

/// Fallback k-step walk for legacy list-shaped runtime tables.
// local
fn xav_rt_tbl_list(rt_tbls: Val, k: i64, dflt: Val) -> Val {
    if (!pairp(rt_tbls)) {
        dflt
    } else if (k <= 0) {
        head(rt_tbls)
    } else {
        xav_rt_tbl_list(tail(rt_tbls), al_wrap((k - 1)), dflt)
    }
}

/// Slot `k` of the runtime tables record (O(1) on vec `tbls`, k-step walk on legacy list `rt-tbls`), or `dflt`.
pub fn xav_rt_tbl(rt_tbls: Val, k: i64, dflt: Val) -> Val {
    if vecp(rt_tbls) {
        if ((k >= 0) && (k < rt_tbls.len())) {
            al_at(rt_tbls, k)
        } else {
            dflt
        }
    } else {
        xav_rt_tbl_list(rt_tbls, k, dflt)
    }
}

/// Return true if `fn-name` is in `mir-nhr` (O(1) cached slot 18 on per-fn vec `rt-tbls`, else map lookup).
pub fn xav_rt_in_nhr_p(rt_tbls: Val, fn_name: String) -> bool {
    if (vecp(rt_tbls) && (rt_tbls.len() >= 22)) {
        al_at(rt_tbls, 18)
    } else {
        let mnhr = xav_rt_tbl(rt_tbls, 5, None);
        ((!mnhr.is_none()) && mnhr.contains_key(fn_name))
    }
}

/// Return true if `fn-name` is a bound AIR-L `raw-mv` function (O(1) cached slot 19 on per-fn vec `rt-tbls`).
pub fn xav_rt_in_raw_mv_p(rt_tbls: Val, fn_name: String) -> bool {
    if (vecp(rt_tbls) && (rt_tbls.len() >= 22)) {
        al_at(rt_tbls, 19)
    } else {
        let rm = xav_rt_tbl(rt_tbls, 16, None);
        ((!rm.is_none()) && rm.contains_key(fn_name))
    }
}

/// Return true if `fn-name` is in `mir-ipra` (O(1) cached slot 21 on per-fn vec `rt-tbls`).
pub fn xav_rt_in_ipra_p(rt_tbls: Val, fn_name: String) -> bool {
    if (vecp(rt_tbls) && (rt_tbls.len() >= 22)) {
        al_at(rt_tbls, 21)
    } else {
        let mp = xav_rt_tbl(rt_tbls, 13, None);
        ((!mp.is_none()) && mp.contains_key(fn_name))
    }
}

/// Convert a register index 0..15 into its single-bit 16-bit mask.
pub fn xav_bit(r: i64) -> i64 {
    al_wrap((1 << (r & 63)))
}

/// Normalize a callee label: strip "$u" suffix so xfn_12$u resolves to xfn_12
pub fn xav_norm_callee_fn(lbl: Val) -> Val {
    if (stringp(lbl) && al_truthy(&(xav_str_ends_with_p(lbl, "$u")))) {
        (&lbl[0..al_wrap((lbl.len() - 2))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else {
        lbl
    }
}

/// True for an indirect call, a direct user-function call, or a closure dispatcher that runs the callee and
/// forwards its multi-value return registers (rt_b_funcall tail-jumps into rt_call_clo; rt_b_apply into its apply loop).
pub fn xav_mv_user_call_p(lbl: Val) -> bool {
    (
        lbl.is_none() ||
        (
            (lbl == "rt_call_clo") ||
            (
                (lbl == "rt_b_apply") ||
                ((lbl == "rt_b_funcall") || (!(al_truthy(&(xav_str_starts_with_p(lbl, "rt_"))))))
            )
        )
    )
}

/// Returns (values gpr-set-clob gpr-clear-clob xmm-set-clob xmm-clear-clob) for a call target
pub fn xav_call_clobber_masks(lbl: Val, rt_tbls: Val, fn_mv_min: XaiStrIntMap) -> (i64, i64, i64, i64) {
    let rax_only = (if vecp(rt_tbls) { al_at(rt_tbls, 1) } else { nth(1, rt_tbls) });
    let cca_set = (if vecp(rt_tbls) { al_at(rt_tbls, 2) } else { nth(2, rt_tbls) });
    let xmm_pres = (if vecp(rt_tbls) { al_at(rt_tbls, 3) } else { nth(3, rt_tbls) });
    let xmm_part = (if vecp(rt_tbls) { al_at(rt_tbls, 4) } else { nth(4, rt_tbls) });
    if al_truthy(&(xav_mv_user_call_p(lbl))) {
        let is_f64abi = (if stringp(lbl) { xav_str_ends_with_p(lbl, "$f64") } else { None });
        let mvn0 = if ((!lbl.is_none()) && (!(al_truthy(&(xav_str_starts_with_p(lbl, "rt_")))))) {
            al_map_get_or(fn_mv_min, xav_norm_callee_fn(lbl), 1)
        } else {
            1
        };
        let mvn = (if (mvn0 > 4) { 1 } else { mvn0 });
        let gclr = (if (mvn >= 4) { 263 } else { (if (mvn == 3) { 7 } else { (if (mvn == 2) { 5 } else { 1 }) }) });
        let gset = (4038 & (gclr ^ 65535));
        if al_truthy(&(is_f64abi)) {
            (4039, 0, 65534, 1)
        } else {
            (gset, gclr, 65535, 0)
        }
    } else if (lbl == "rt_apply_tp") {
        (3014, 1025, 65535, 0)
    } else if (lbl == "rt_x64_wr_slow") {
        (2048, 1024, 0, 0)
    } else if rax_only.contains_key(lbl) {
        (0, 1, 0, 0)
    } else if cca_set.contains_key(lbl) {
        (70, 1, 0, 0)
    } else if xmm_pres.contains_key(lbl) {
        (4038, 1, 0, 0)
    } else if xmm_part.contains_key(lbl) {
        (4038, 1, xmm_part.get(lbl), 0)
    } else if (xav_amir_vec_scratch_size(lbl) > 0) {
        (4038, 65537, 65535, 0)
    } else {
        (4038, 1, 65535, 0)
    }
}

/// Check that an operand is a valid x86-64 GPR/XMM/YMM register index in 0..15 (an exact fixnum, never an f64).
pub fn xav_reg_ok_p(x: Val) -> bool {
    (if al_truthy(&(fixnump(x))) { ((x >= 0) && (x <= 15)) } else { None })
}

/// Check that a displacement or immediate is an exact integer (never an f64) fitting in a signed 32-bit integer.
pub fn xav_i32_ok_p(x: Val) -> bool {
    (if al_truthy(&(fixnump(x))) { ((x >= -2147483648) && (x <= 2147483647)) } else { None })
}

/// Check that a 64-bit immediate is an exact integer (never an f64) within signed/unsigned 64-bit bounds.
pub fn xav_i64_ok_p(x: Val) -> bool {
    (numberp(x) && ((!f64p(x)) && ((x >= -9223372036854775808) && (x <= 18446744073709551615i128))))
}

/// Check exact arity and register/immediate classes for the W13-D numeric MIR forms.
pub fn xav_check_fpx_inst(ins: Val, fn_name: String, idx: i64, op: i64, alen: i64) -> Option<String> {
    let s = xav_i2(ins);
    let u = xav_i3(ins);
    let ok = if al_truthy(&(xav_reg_ok_p(xav_i1(ins)))) {
        {
            match op {
                215 | 216 => {
                    if (alen == 4) {
                        (if al_truthy(&(xav_reg_ok_p(s))) { xav_reg_ok_p(u) } else { None })
                    } else {
                        None
                    }
                }
                220 => {
                    if (alen == 3) {
                        (if al_truthy(&(fixnump(s))) { ((s >= 0) && (s <= 255)) } else { None })
                    } else {
                        None
                    }
                }
                221 | 223 => {
                    if (alen == 4) {
                        if al_truthy(&(xav_reg_ok_p(s))) {
                            (if al_truthy(&(fixnump(u))) { ((u >= 0) && (u <= 255)) } else { None })
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                }
                226 => {
                    if (alen == 4) {
                        if al_truthy(&(xav_reg_ok_p(s))) {
                            (if al_truthy(&(fixnump(u))) { (u == 0) } else { None })
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                }
                _ => {
                    (if (alen == 3) { xav_reg_ok_p(s) } else { None })
                }
            }
        }
    } else {
        None
    };
    if al_truthy(&(ok)) {
        None
    } else {
        concat(fn_name, "@", idx.to_string(), ": invalid numeric SIMD operand in op ", op.to_string())
    }
}

/// Check that a branch, call, or RIP-relative label operand is a non-empty string or numeric ID.
pub fn xav_lbl_operand_ok_p(x: Val) -> bool {
    ((stringp(x) && (x.len() > 0)) || numberp(x))
}

/// Analysis 1: validate opcode range 0..139, arity, register/immediate bounds, SIB rsp-index ban, and label targets.
pub fn xav_check_inst_bounds<V>(ins: Val, fn_name: String, idx: i64, local_lbls: HashMap<String, V>, fn_entries: XaiStrSet) -> Val {
    if (!pairp(ins)) {
        concat(fn_name, "@", idx.to_string(), ": instruction is not a list")
    } else {
        let op = head(ins);
        let alen = xav_list_len(ins);
        if ((!numberp(op)) || (op < 0) || ((op > 139) && (!(op == 142)))) {
            concat(fn_name, "@", idx.to_string(), ": opcode out of range 0..139 (or 142): ", op.to_string())
        } else {
            match op {
                0 => {
                    if (!((alen == 2) && al_truthy(&(xav_lbl_operand_ok_p(nth(1, ins)))))) {
                        concat(fn_name, "@", idx.to_string(), ": malformed label inst")
                    } else {
                        let lbl = nth(1, ins);
                        if (stringp(lbl) && al_truthy(&(xav_str_starts_with_p(lbl, "rt_")))) {
                            concat(fn_name, "@", idx.to_string(), ": forbidden rt_* label definition in user/std IR: ", lbl)
                        } else if (stringp(lbl) &&
                            (al_truthy(&(xav_str_ends_with_p(lbl, "$u"))) ||
                                al_truthy(&(xav_str_ends_with_p(lbl, "_body"))) ||
                                al_truthy(&(xav_str_ends_with_p(lbl, "_ret"))) ||
                                al_truthy(&(xav_is_tg_sublabel_p(lbl)))) &&
                            (!((lbl == fn_name) ||
                                (lbl == concat(fn_name, "$u")) ||
                                (lbl == concat(fn_name, "_body")) ||
                                (lbl == concat(fn_name, "_ret")) ||
                                al_truthy(&(xav_str_starts_with_p(lbl, concat(fn_name, "_tg"))))))) {
                            concat(fn_name, "@", idx.to_string(), ": foreign sublabel inside ", fn_name, ": ", lbl)
                        } else {
                            None
                        }
                    }
                }
                1 | 22 | 23 | 24 | 25 | 26 | 27 | 28 | 263 | 29 | 30 | 37 | 56 | 69 | 78 | 79 | 80 | 82 | 83 | 84 | 85 | 86 | 87 | 88 | 89 | 90 | 91 | 92 | 93 | 94 | 99 | 100 | 101 | 102 | 116 | 117 | 118 | 119 | 132 | 133 | 139 => {
                    if ((alen == 3) &&
                        al_truthy(&(xav_reg_ok_p(xav_i1(ins)))) &&
                        al_truthy(&(xav_reg_ok_p(xav_i2(ins))))) {
                        None
                    } else {
                        concat(fn_name, "@", idx.to_string(), ": invalid reg-reg operand in op ", op.to_string())
                    }
                }
                2 | 14 | 38 | 81 | 95 | 97 | 106 | 111 | 114 | 121 | 126 | 127 | 134 | 135 | 261 => {
                    if ((alen == 4) &&
                        al_truthy(&(xav_reg_ok_p(xav_i1(ins)))) &&
                        al_truthy(&(xav_reg_ok_p(xav_i2(ins)))) &&
                        al_truthy(&(xav_i32_ok_p(xav_i3(ins))))) {
                        None
                    } else {
                        concat(fn_name, "@", idx.to_string(), ": invalid reg-mem operand/disp in op ", op.to_string())
                    }
                }
                3 | 39 | 72 | 73 | 74 | 96 | 98 | 107 | 115 | 122 | 128 | 136 => {
                    if ((alen == 4) &&
                        al_truthy(&(xav_reg_ok_p(xav_i1(ins)))) &&
                        al_truthy(&(xav_i32_ok_p(xav_i2(ins)))) &&
                        al_truthy(&(xav_reg_ok_p(xav_i3(ins))))) {
                        None
                    } else {
                        concat(fn_name, "@", idx.to_string(), ": invalid mem-reg operand/disp in op ", op.to_string())
                    }
                }
                4 => {
                    if ((alen == 3) &&
                        al_truthy(&(xav_reg_ok_p(xav_i1(ins)))) &&
                        al_truthy(&(xav_i64_ok_p(xav_i2(ins))))) {
                        None
                    } else {
                        concat(fn_name, "@", idx.to_string(), ": invalid mov-ri operand/imm64")
                    }
                }
                5 | 6 => {
                    if (!((alen == 3) &&
                        al_truthy(&(xav_valid_cc_p(xav_i1(ins)))) &&
                        al_truthy(&(xav_lbl_operand_ok_p(xav_i2(ins)))))) {
                        concat(fn_name, "@", idx.to_string(), ": invalid jcc condition/label in op ", op.to_string())
                    } else {
                        let tgt = xav_i2(ins);
                        let k = xav_lbl_key(tgt);
                        if (local_lbls.contains_key(k) || al_truthy(&(xav_trap_label_p(tgt)))) {
                            None
                        } else {
                            concat(fn_name, "@", idx.to_string(), ": jcc target neither local nor known trap: ", tgt.to_string())
                        }
                    }
                }
                7 | 8 => {
                    if (!((alen == 2) && al_truthy(&(xav_lbl_operand_ok_p(xav_i1(ins)))))) {
                        concat(fn_name, "@", idx.to_string(), ": invalid jmp label in op ", op.to_string())
                    } else {
                        let tgt = xav_i1(ins);
                        let k = xav_lbl_key(tgt);
                        if (local_lbls.contains_key(k) ||
                            fn_entries.contains_key(k) ||
                            (stringp(tgt) && al_truthy(&(string_eq_at(tgt, 0, "rt_"))))) {
                            None
                        } else {
                            concat(fn_name, "@", idx.to_string(), ": jmp target neither local nor valid fn entry/rt_*: ", tgt.to_string())
                        }
                    }
                }
                9 => {
                    if (!((alen == 2) && al_truthy(&(xav_lbl_operand_ok_p(xav_i1(ins)))))) {
                        concat(fn_name, "@", idx.to_string(), ": invalid call label")
                    } else {
                        let tgt = xav_i1(ins);
                        let k = xav_lbl_key(tgt);
                        if (fn_entries.contains_key(k) || (stringp(tgt) && al_truthy(&(string_eq_at(tgt, 0, "rt_"))))) {
                            None
                        } else {
                            concat(fn_name, "@", idx.to_string(), ": call target not a valid fn entry or rt_* helper: ", tgt.to_string())
                        }
                    }
                }
                _ => {
                    xav_check_inst_operands(ins, fn_name, idx, op, alen)
                }
            }
        }
    }
}

/// Analysis 1 operand checks for immediate ALU, rip-relative, push/pop, shift/rotate and SIB opcodes.
// local
fn xav_check_inst_operands(ins: Val, fn_name: String, idx: i64, op: Val, alen: i64) -> Val {
    match op {
        10 | 11 | 12 | 13 | 31 | 32 | 33 | 70 => {
            if ((alen == 3) &&
                al_truthy(&(xav_reg_ok_p(xav_i1(ins)))) &&
                al_truthy(&(xav_i32_ok_p(xav_i2(ins))))) {
                None
            } else {
                concat(fn_name, "@", idx.to_string(), ": invalid alu/gs imm32 operand in op ", op.to_string())
            }
        }
        15 | 16 => {
            if ((alen == 3) &&
                al_truthy(&(xav_reg_ok_p(xav_i1(ins)))) &&
                al_truthy(&(xav_lbl_operand_ok_p(xav_i2(ins))))) {
                None
            } else {
                concat(fn_name, "@", idx.to_string(), ": invalid rip-load operand in op ", op.to_string())
            }
        }
        17 => {
            if ((alen == 3) &&
                al_truthy(&(xav_lbl_operand_ok_p(xav_i1(ins)))) &&
                al_truthy(&(xav_reg_ok_p(xav_i2(ins))))) {
                None
            } else {
                concat(fn_name, "@", idx.to_string(), ": invalid mov-ripr operand")
            }
        }
        18 | 19 | 57 | 58 | 59 | 60 | 61 | 62 | 63 | 64 | 65 | 66 | 67 | 138 | 207 | 235 | 236 | 238 => {
            if ((alen == 2) && al_truthy(&(xav_reg_ok_p(xav_i1(ins))))) {
                None
            } else {
                concat(fn_name, "@", idx.to_string(), ": invalid unary reg operand in op ", op.to_string())
            }
        }
        20 => {
            if ((alen == 2) && al_truthy(&(xav_i32_ok_p(xav_i1(ins))))) {
                None
            } else {
                concat(fn_name, "@", idx.to_string(), ": invalid push-i imm32")
            }
        }
        21 | 50 | 51 | 52 | 53 | 54 | 55 | 68 | 75 | 103 | 104 | 105 | 227 | 228 | 229 | 230 | 231 | 232 | 233 | 234 | 237 | 243 | 244 => {
            if (alen == 1) {
                None
            } else {
                concat(fn_name, "@", idx.to_string(), ": unexpected operands on 0-arg op ", op.to_string())
            }
        }
        34 | 35 | 36 => {
            if ((alen == 3) &&
                al_truthy(&(xav_reg_ok_p(xav_i1(ins)))) &&
                numberp(xav_i2(ins)) &&
                (xav_i2(ins) >= 0) &&
                (xav_i2(ins) <= 63)) {
                None
            } else {
                concat(fn_name, "@", idx.to_string(), ": shift immediate out of 0..63 in op ", op.to_string())
            }
        }
        137 => {
            if ((alen == 3) &&
                al_truthy(&(xav_reg_ok_p(xav_i1(ins)))) &&
                numberp(xav_i2(ins)) &&
                (xav_i2(ins) >= 0) &&
                (xav_i2(ins) <= 31)) {
                None
            } else {
                concat(fn_name, "@", idx.to_string(), ": rotate immediate out of 0..31 in op 137")
            }
        }
        40 | 42 | 44 | 120 => {
            if (!((alen == 4) &&
                al_truthy(&(xav_reg_ok_p(nth(1, ins)))) &&
                al_truthy(&(xav_reg_ok_p(nth(2, ins)))) &&
                al_truthy(&(xav_reg_ok_p(nth(3, ins)))))) {
                concat(fn_name, "@", idx.to_string(), ": invalid SIB load regs in op ", op.to_string())
            } else if (nth(3, ins) == 4) {
                concat(fn_name, "@", idx.to_string(), ": forbidden rsp (reg 4) as SIB index in op ", op.to_string())
            } else {
                None
            }
        }
        41 | 43 | 45 => {
            if (!((alen == 4) &&
                al_truthy(&(xav_reg_ok_p(nth(1, ins)))) &&
                al_truthy(&(xav_reg_ok_p(nth(2, ins)))) &&
                al_truthy(&(xav_reg_ok_p(nth(3, ins)))))) {
                concat(fn_name, "@", idx.to_string(), ": invalid SIB store regs in op ", op.to_string())
            } else if (nth(2, ins) == 4) {
                concat(fn_name, "@", idx.to_string(), ": forbidden rsp (reg 4) as SIB index in op ", op.to_string())
            } else {
                None
            }
        }
        _ => {
            xav_check_inst_operands_b(ins, fn_name, idx, op, alen)
        }
    }
}

/// Analysis 1 operand checks for mov-mi64, data pseudo-ops, gs:/cmov/imul-rri and VEX opcodes; others are unhandled.
// local
fn xav_check_inst_operands_b(ins: Val, fn_name: String, idx: i64, op: Val, alen: i64) -> Val {
    match op {
        142 => {
            if ((alen == 4) &&
                al_truthy(&(xav_reg_ok_p(nth(1, ins)))) &&
                al_truthy(&(xav_i32_ok_p(nth(2, ins)))) &&
                al_truthy(&(xav_i32_ok_p(nth(3, ins))))) {
                None
            } else {
                concat(fn_name, "@", idx.to_string(), ": invalid mov-mi64 operand")
            }
        }
        46 => {
            if ((alen == 2) && numberp(nth(1, ins))) {
                None
            } else {
                concat(fn_name, "@", idx.to_string(), ": invalid quad-data")
            }
        }
        47 => {
            if ((alen == 2) && al_truthy(&(xav_lbl_operand_ok_p(nth(1, ins))))) {
                None
            } else {
                concat(fn_name, "@", idx.to_string(), ": invalid quad-label")
            }
        }
        48 => {
            if ((alen == 2) && (stringp(nth(1, ins)) || (numberp(nth(1, ins)) && (nth(1, ins) >= 0)))) {
                None
            } else {
                concat(fn_name, "@", idx.to_string(), ": invalid ascii pseudo")
            }
        }
        49 => {
            if ((alen == 2) && numberp(nth(1, ins)) && (nth(1, ins) >= 0)) {
                None
            } else {
                concat(fn_name, "@", idx.to_string(), ": invalid zero-bytes pseudo")
            }
        }
        71 => {
            if ((alen == 3) &&
                al_truthy(&(xav_i32_ok_p(nth(1, ins)))) &&
                al_truthy(&(xav_reg_ok_p(nth(2, ins))))) {
                None
            } else {
                concat(fn_name, "@", idx.to_string(), ": invalid mov-gsr operand")
            }
        }
        76 => {
            if ((alen == 4) &&
                al_truthy(&(xav_valid_cc_p(nth(1, ins)))) &&
                al_truthy(&(xav_reg_ok_p(nth(2, ins)))) &&
                al_truthy(&(xav_reg_ok_p(nth(3, ins))))) {
                None
            } else {
                concat(fn_name, "@", idx.to_string(), ": invalid cmovcc operand")
            }
        }
        77 => {
            if ((alen == 4) &&
                al_truthy(&(xav_reg_ok_p(nth(1, ins)))) &&
                al_truthy(&(xav_reg_ok_p(nth(2, ins)))) &&
                al_truthy(&(xav_i32_ok_p(nth(3, ins))))) {
                None
            } else {
                concat(fn_name, "@", idx.to_string(), ": invalid imul-rri operand")
            }
        }
        108 | 109 | 110 | 113 | 123 | 124 | 125 | 129 | 130 | 131 => {
            if (((alen == 4) || ((alen == 5) && ((op == 110) || (op == 125)) && (nth(4, ins) == 0))) &&
                al_truthy(&(xav_reg_ok_p(nth(1, ins)))) &&
                al_truthy(&(xav_reg_ok_p(nth(2, ins)))) &&
                al_truthy(&(xav_reg_ok_p(nth(3, ins))))) {
                None
            } else {
                concat(fn_name, "@", idx.to_string(), ": invalid VEX yyy operand in op ", op.to_string())
            }
        }
        112 => {
            if ((alen == 4) &&
                al_truthy(&(xav_reg_ok_p(nth(1, ins)))) &&
                al_truthy(&(xav_reg_ok_p(nth(2, ins)))) &&
                numberp(nth(3, ins)) &&
                (nth(3, ins) >= 0) &&
                (nth(3, ins) <= 255)) {
                None
            } else {
                concat(fn_name, "@", idx.to_string(), ": invalid vextractf128 operand/imm8")
            }
        }
        _ => {
            concat(fn_name, "@", idx.to_string(), ": unhandled opcode ", op.to_string())
        }
    }
}

/// Recognize param-type-guard sublabel "<fn>_tg<digits>"
pub fn xav_is_tg_sublabel_p(lbl: String) -> bool {
    let pos = string_find(lbl, "_tg", 0);
    if (pos < 0) {
        None
    } else {
        let after = al_wrap((pos + 3));
        let n = lbl.len();
        (if (after < n) { xav_all_digits_p(lbl, after, n) } else { None })
    }
}

/// Index function instructions into map (idx -> ins), lbl-to-idx map, local-lbls list, block-starts set
/// Return true if an instruction terminates a basic block (branch, jump, ret, jmp-r, or trap call).
pub fn xav_is_term_inst_p(ins: Vec<Val>) -> bool {
    let op = head(ins);
    if (op == 5) {
        true
    } else {
        if (op == 6) {
            true
        } else {
            if (op == 7) {
                true
            } else {
                if (op == 8) {
                    true
                } else {
                    if (op == 21) {
                        true
                    } else {
                        if (op == 60) {
                            true
                        } else {
                            if (op == 9) {
                                (if pairp(tail(ins)) { xav_trap_label_p(xav_i1(ins)) } else { None })
                            } else {
                                None
                            }
                        }
                    }
                }
            }
        }
    }
}

/// True when MIR instruction `ins` (opcode `op`) can consume unsigned upper bounds: a jump-table dispatch or table
/// address (`lea-rip` of an `xjtbl_*` label, whose loads are bounded), a staged-array call, or a multi-value count store.
// local
fn xav_inst_needs_ubnd_p(ins: Vec<Val>, op: i64) -> bool {
    if (op == 60) {
        true
    } else if (op == 15) {
        let l = xav_i2(ins);
        (if stringp(l) { xav_str_contains_p(l, "xjtbl_") } else { None })
    } else if (op == 71) {
        (xav_i1(ins) == 216)
    } else if (((op == 5) || (op == 6)) && pairp(tail(ins)) && pairp(tail(tail(ins)))) {
        let tgt = xav_i2(ins);
        if stringp(tgt) {
            if (tgt == "rt_call_clo") {
                true
            } else {
                (if (tgt == "rt_f16_widen_v") { true } else { xav_rt_variadic_name_p(tgt) })
            }
        } else {
            None
        }
    } else if (((op == 7) || (op == 8) || (op == 9)) && pairp(tail(ins))) {
        let tgt = xav_i1(ins);
        if stringp(tgt) {
            if (tgt == "rt_call_clo") {
                true
            } else {
                (if (tgt == "rt_f16_widen_v") { true } else { xav_rt_variadic_name_p(tgt) })
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// True when MIR instruction `ins` (opcode `op`) can read `cd.ptr60` or distinguish `'nfx` from `'nfx-nil`
/// (`cmp-ri`, whose `r != 7` edge clears a nil-only `nfx` (xav-nonnil-guard-edge), `and-rr`, non-tag `and-ri`, lock RMW,
/// GPR->XMM, XMM/YMM loads, `mov-ripr`, writable-TC `mov-gsr`, or `'tcb` base load `gs:[0]`).
// local
fn xav_inst_needs_ptr60_p(ins: Vec<Val>, op: i64) -> bool {
    match op {
        10 | 17 | 26 | 72 | 73 | 74 | 79 | 81 | 92 | 95 | 97 | 106 | 111 | 114 | 121 | 126 | 127 | 134 | 171 | 259 => {
            true
        }
        31 => {
            if pairp(tail(ins)) {
                if (!(xav_i1(ins) == 4)) {
                    if pairp(tail(tail(ins))) {
                        {
                            let imm = xav_i2(ins);
                            (!(numberp(imm) && (imm >= 0) && (imm <= 7)))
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
        70 => {
            (pairp(tail(ins)) && (pairp(tail(tail(ins))) && (xav_i2(ins) == 0)))
        }
        71 => {
            if pairp(tail(ins)) {
                {
                    let off = xav_i1(ins);
                    (
                        numberp(off) &&
                        (((off < 232) && (al_wrap((off + 8)) > 216)) || ((off < 336) && (al_wrap((off + 8)) > 328)))
                    )
                }
            } else {
                None
            }
        }
        _ => {
            None
        }
    }
}

/// True when MIR instruction `ins` (opcode `op`) reads the closure CFI or fuel state of Section 9d (a static CFI sink):
/// an indirect call or jump, a sandbox fuel store, or a direct transfer to a closure-taking runtime routine
/// (xav-amir-cfi-rt-kind). A function with no such sink and no direct transfer into an r10-reading closure body is
/// verified with fail-closed constant CFI slots (xav-amir-verify-fn), so no CFI word is computed for it.
// local
fn xav_inst_needs_cfi_p(ins: Vec<Val>, op: i64) -> bool {
    match op {
        59 | 60 => {
            true
        }
        71 => {
            (pairp(tail(ins)) && (xav_i1(ins) == 328))
        }
        5 | 6 => {
            (pairp(tail(ins)) && (pairp(tail(tail(ins))) && (xav_amir_cfi_rt_kind(xav_i2(ins)) > 0)))
        }
        7 | 8 | 9 => {
            (pairp(tail(ins)) && (xav_amir_cfi_rt_kind(xav_i1(ins)) > 0))
        }
        _ => {
            None
        }
    }
}

/// Single-pass CFG builder: builds flat block-range vector `(cons start end)`, block count, `l2b`, label list, packed
/// need bits (bit 0 = `need-ubnd`, bit 1 = `need-ptr60`, bit 2 = the static CFI sink flag `need-cfi`,
/// xav-inst-needs-cfi-p), the user function entries whose exact address a lea-rip takes (`erefs`) and the
/// `(idx . lbl)` static closure records it takes (`crefs`, xav-sclo-roots), without intermediate
/// `bstarts`/`l2i`/`i2b` sorting.
pub fn xav_index_fn_loop(insts: Vec<Val>, idx: i64, cur_start: i64, nb: i64, prev_term: bool, bacc: Vec<Val>, l2b: XaiStrIntMap, llist: Vec<Val>, nf_bits: i64, erefs: Vec<Val>, crefs: Vec<Val>) -> Vec<Val> {
    if insts.is_none() {
        let has_tail = (cur_start < idx);
        let bacc2 = (if al_truthy(&(has_tail)) { cons(cons(cur_start, idx), bacc) } else { bacc });
        let nb2 = (if al_truthy(&(has_tail)) { al_wrap((nb + 1)) } else { nb });
        vec![
            idx,
            apply(vec, reverse(bacc2)),
            nb2,
            l2b,
            reverse(llist),
            (!((nf_bits & 1) == 0)),
            (!((nf_bits & 2) == 0)),
            (!((nf_bits & 4) == 0)),
            erefs,
            crefs
        ]
    } else {
        let ins = head(insts);
        let op = head(ins);
        let is_lbl = ((op == 0) && pairp(tail(ins)));
        let new_blk = (if (idx > cur_start) { (if al_truthy(&(is_lbl)) { is_lbl } else { prev_term }) } else { None });
        let bacc1 = (if al_truthy(&(new_blk)) { cons(cons(cur_start, idx), bacc) } else { bacc });
        let nb1 = (if al_truthy(&(new_blk)) { al_wrap((nb + 1)) } else { nb });
        let cs1 = (if al_truthy(&(new_blk)) { idx } else { cur_start });
        let l2b1 = (if al_truthy(&(is_lbl)) { map_put(l2b, xav_lbl_key(xav_i1(ins)), nb1) } else { l2b });
        let llist1 = (if al_truthy(&(is_lbl)) { cons(xav_i1(ins), llist) } else { llist });
        let term_p = xav_is_term_inst_p(ins);
        let nf1 = if (((nf_bits & 1) == 0) && al_truthy(&(xav_inst_needs_ubnd_p(ins, op)))) {
            (nf_bits | 1)
        } else {
            nf_bits
        };
        let nf2 = if (((nf1 & 2) == 0) && al_truthy(&(xav_inst_needs_ptr60_p(ins, op)))) {
            (nf1 | 2)
        } else {
            nf1
        };
        let nf3 = if (((nf2 & 4) == 0) && al_truthy(&(xav_inst_needs_cfi_p(ins, op)))) {
            (nf2 | 4)
        } else {
            nf2
        };
        let lrip = ((op == 15) && (pairp(tail(ins)) && (pairp(tail(tail(ins))) && stringp(xav_i2(ins)))));
        let er1 = if (al_truthy(&(lrip)) &&
                (string_find(xav_i2(ins), "xfn", 0) >= 0) &&
                (al_truthy(&(xav_amir_user_ns_p(xav_i2(ins), "xfn_"))) ||
                    al_truthy(&(xav_amir_user_ns_p(xav_i2(ins), "xfn:"))))) {
            cons(xav_i2(ins), erefs)
        } else {
            erefs
        };
        let cr1 = if (al_truthy(&(lrip)) &&
                (string_find(xav_i2(ins), "xclo", 0) >= 0) &&
                al_truthy(&(xav_sclo_lbl_p(xav_i2(ins))))) {
            cons(cons(idx, xav_i2(ins)), crefs)
        } else {
            crefs
        };
        xav_index_fn_loop(tail(insts), al_wrap((idx + 1)), cs1, nb1, term_p, bacc1, l2b1, llist1, nf3, er1, cr1)
    }
}

/// Build O(1) instruction vector, flat block vector, block count, `l2b` map, label list, `need-ubnd`, `need-ptr60`, the
/// static CFI sink flag, the lea-rip user entry references and the lea-rip static closure records (xav-index-fn-loop)
/// in one pass: (n imap bvec nb l2b llist need-ubnd need-ptr60 need-cfi erefs crefs).
pub fn xav_index_fn(insts: Vec<Val>) -> Vec<Val> {
    let res = xav_index_fn_loop(insts, 0, 0, 0, None, None, HashMap::new(), None, 0, None, None);
    vec![
        nth(0, res),
        apply(vec, insts),
        nth(1, res),
        nth(2, res),
        nth(3, res),
        nth(4, res),
        nth(5, res),
        nth(6, res),
        nth(7, res),
        nth(8, res),
        nth(9, res)
    ]
}

/// Check if jmp-r at last-idx is a case jump-table dispatch:
/// Pattern: (15 base "...Lctbl_<tid>") followed by (44 dst base idx) followed by (60 dst)
/// Returns jump-table label string or nil
pub fn xav_jtbl_label_at(imap: XaiInstVec, start_idx: i64, last_idx: i64, dst_reg: i64) -> Val {
    if (al_wrap((last_idx - start_idx)) < 2) {
        None
    } else {
        let i1 = al_at(imap, al_wrap((last_idx - 1)));
        let i2 = al_at(imap, al_wrap((last_idx - 2)));
        if ((head(i1) == 44) &&
            (xav_i1(i1) == dst_reg) &&
            (head(i2) == 15) &&
            (xav_i1(i2) == xav_i2(i1)) &&
            stringp(xav_i2(i2)) &&
            al_truthy(&(xav_str_contains_p(xav_i2(i2), ".Lctbl_")))) {
            xav_i2(i2)
        } else {
            None
        }
    }
}

/// Given tlbl = "<pfx>.Lctbl_<tid>", collect all local block IDs matching "<pfx>.Lcta_<tid>_" or "<pfx>.Lctd_<tid>"
pub fn xav_collect_jtbl_succs_loop(llist: Vec<Val>, arm_pfx: String, def_lbl: String, l2b: XaiStrIntMap, acc: XaiIntList) -> XaiIntList {
    if llist.is_none() {
        acc
    } else {
        let lbl = head(llist);
        if (stringp(lbl) && (al_truthy(&(xav_str_starts_with_p(lbl, arm_pfx))) || (lbl == def_lbl))) {
            let b = l2b.get(xav_lbl_key(lbl));
            xav_collect_jtbl_succs_loop(tail(llist), arm_pfx, def_lbl, l2b, cons(b, acc))
        } else {
            xav_collect_jtbl_succs_loop(tail(llist), arm_pfx, def_lbl, l2b, acc)
        }
    }
}

/// Resolve a case jump-table label (.Lctbl_<tid>) to all matching local arm (.Lcta_) and default (.Lctd_) blocks.
pub fn xav_jtbl_succs(tlbl: String, llist: Vec<Val>, l2b: XaiStrIntMap) -> XaiIntList {
    let pos = string_find(tlbl, ".Lctbl_", 0);
    let pfx = (&tlbl[0..pos] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
    let tid = (&tlbl[al_wrap((pos + 7))..tlbl.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
    let arm_pfx = concat(pfx, ".Lcta_", tid, "_");
    let def_lbl = concat(pfx, ".Lctd_", tid);
    xav_collect_jtbl_succs_loop(llist, arm_pfx, def_lbl, l2b, None)
}

/// Compute successors of block b: (values succs is-jtbl-p fall-err)
/// Rejects any reachable fallthrough off the end of a function (b == nb - 1)!
pub fn xav_block_succs(b: i64, nb: i64, bmap: XaiBlkVec, imap: XaiInstVec, llist: Vec<Val>, l2b: XaiStrIntMap, fn_name: String) -> Val {
    let br = al_at(bmap, b);
    let s = head(br);
    let e = tail(br);
    let last_idx = al_wrap((e - 1));
    let ins = al_at(imap, last_idx);
    let op = head(ins);
    let has_fall = (al_wrap((b + 1)) < nb);
    let fall = (if al_truthy(&(has_fall)) { vec![al_wrap((b + 1))] } else { None });
    if ((op == 7) || (op == 8)) {
        let k = xav_lbl_key(xav_i1(ins));
        if l2b.contains_key(k) {
            (vec![l2b.get(k)], None, None)
        } else {
            (None, None, None)
        }
    } else if ((op == 5) || (op == 6)) {
        if (!al_truthy(&(has_fall))) {
            (None, None, concat(fn_name, "@", last_idx.to_string(), ": conditional branch falls off end of function without ret/jmp/trap"))
        } else {
            let k = xav_lbl_key(xav_i2(ins));
            if l2b.contains_key(k) {
                (cons(l2b.get(k), fall), None, None)
            } else {
                (fall, None, None)
            }
        }
    } else if (op == 21) {
        (None, None, None)
    } else if (op == 60) {
        let tlbl = xav_jtbl_label_at(imap, s, last_idx, xav_i1(ins));
        if tlbl.is_none() {
            (None, None, None)
        } else {
            let js = xav_jtbl_succs(tlbl, llist, l2b);
            if js.is_none() {
                (None, None, None)
            } else {
                (js, true, None)
            }
        }
    } else if ((op == 9) && al_truthy(&(xav_trap_label_p(xav_i1(ins))))) {
        (None, None, None)
    } else {
        if (!al_truthy(&(has_fall))) {
            (None, None, concat(fn_name, "@", last_idx.to_string(), ": control falls off end of function without ret/jmp/trap"))
        } else {
            (fall, None, None)
        }
    }
}

/// Rows `(KEY PRED (add EDGE ...) (remove EDGE ...))`: KEY an AIR-L op or terminator, or `(fn KIND)` for a
/// function-level emission owned by no occurrence; PRED names the backend predicate under which the row applies.
pub fn xav_x64_lower_edges() -> Vec<Val> {
    vec![
        vec![
            "l.sdiv",
            sym("always"),
            vec![sym("add"), vec![sym("call"), "rt_div_zero"]],
            vec![sym("remove")]
        ],
        vec![
            "l.udiv",
            sym("always"),
            vec![sym("add"), vec![sym("call"), "rt_div_zero"]],
            vec![sym("remove")]
        ],
        vec![
            "l.srem",
            sym("always"),
            vec![sym("add"), vec![sym("call"), "rt_div_zero"]],
            vec![sym("remove")]
        ],
        vec![
            "l.urem",
            sym("always"),
            vec![sym("add"), vec![sym("call"), "rt_div_zero"]],
            vec![sym("remove")]
        ],
        vec!["l.alloc", sym("always"), vec![sym("add"), vec![sym("call"), "rt_alloc"]], vec![sym("remove")]],
        vec![
            "l.alloc.fill",
            sym("always"),
            vec![sym("add"), vec![sym("call"), "rt_alloc"], vec![sym("call"), "rt_rem_slot"]],
            vec![sym("remove")]
        ],
        vec![
            "l.store.wb",
            sym("always"),
            vec![sym("add"), vec![sym("call"), "rt_rem_slot"]],
            vec![sym("remove")]
        ],
        vec![
            "h.clo.new",
            sym("always"),
            vec![sym("add"), vec![sym("call"), "rt_alloc_clo"], vec![sym("call"), "rt_rem_slot"]],
            vec![sym("remove")]
        ],
        vec![
            "call.clo",
            sym("always"),
            vec![sym("add"), vec![sym("call"), "rt_call_clo"]],
            vec![sym("remove")]
        ],
        vec![
            "h.mv.call",
            sym("always"),
            vec![sym("add"), vec![sym("call"), "rt_call_clo"]],
            vec![sym("remove")]
        ],
        vec![
            "h.arena.enter",
            sym("always"),
            vec![sym("add"), vec![sym("call"), "rt_arena_enter"]],
            vec![sym("remove")]
        ],
        vec![
            "h.arena.exit",
            sym("one-value"),
            vec![sym("add"), vec![sym("call"), "rt_arena_exit"]],
            vec![sym("remove")]
        ],
        vec![
            "h.arena.exit",
            sym("multi-value"),
            vec![sym("add"), vec![sym("call"), "rt_arena_exit_mv"]],
            vec![sym("remove")]
        ],
        vec![
            "h.catch.enter",
            sym("always"),
            vec![sym("add"), vec![sym("call"), "rt_err_catch_depth"]],
            vec![sym("remove")]
        ],
        vec![
            "call.rt",
            sym("rt-in-nursery-1x1"),
            vec![sym("add")],
            vec![sym("remove"), vec![sym("call"), "rt_w1d_in_nursery"]]
        ],
        vec![
            "call.rt",
            sym("rt-vec-writable-1x1"),
            vec![sym("add"), vec![sym("call"), "rt_x64_wr_slow"]],
            vec![sym("remove"), vec![sym("call"), "rt_w1d_vec_writable"]]
        ],
        vec![
            "call.rt",
            sym("rt-hash-seed-0x1"),
            vec![sym("add")],
            vec![sym("remove"), vec![sym("call"), "rt_w1d_hash_seed"]]
        ],
        vec![
            "br",
            sym("fused-writable-probe"),
            vec![sym("add"), vec![sym("call"), "rt_x64_wr_slow"]],
            vec![
                sym("remove"),
                vec![sym("call"), "rt_w1d_in_nursery"],
                vec![sym("call"), "rt_w1d_vec_writable"]
            ]
        ],
        vec![
            "tailcall.clo",
            sym("unguarded"),
            vec![sym("add"), vec![sym("call"), "rt_call_clo"]],
            vec![sym("remove")]
        ],
        vec![
            "tailcall.clo",
            sym("guarded"),
            vec![
                sym("add"),
                vec![sym("call"), "rt_call_clo"],
                vec![sym("tail"), "rt_tail_guard"],
                vec![sym("call"), "rt_tail_guard_chk"]
            ],
            vec![sym("remove")]
        ],
        vec![
            "tailcall",
            sym("self-unguarded"),
            vec![sym("add")],
            vec![sym("remove"), vec![sym("tail"), "F"]]
        ],
        vec![
            "tailcall",
            sym("guarded"),
            vec![sym("add"), vec![sym("addr"), "F"], vec![sym("tail"), "rt_tail_guard"]],
            vec![sym("remove"), vec![sym("tail"), "F"]]
        ],
        vec![
            "tailcall.u",
            sym("self-unguarded"),
            vec![sym("add")],
            vec![sym("remove"), vec![sym("tail"), "F"]]
        ],
        vec![
            "tailcall.u",
            sym("guarded"),
            vec![sym("add"), vec![sym("addr"), "F"], vec![sym("tail"), "rt_tail_guard"]],
            vec![sym("remove"), vec![sym("tail"), "F"]]
        ],
        vec![
            "tailcall.rt",
            sym("self-unguarded"),
            vec![sym("add")],
            vec![sym("remove"), vec![sym("tail"), "F"]]
        ],
        vec![
            "tailcall.rt",
            sym("guarded"),
            vec![sym("add"), vec![sym("addr"), "F"], vec![sym("tail"), "rt_tail_guard"]],
            vec![sym("remove"), vec![sym("tail"), "F"]]
        ],
        vec![
            "tailcall.rt",
            sym("variadic"),
            vec![sym("add"), vec![sym("call"), "F"], vec![sym("call"), "rt_tail_guard_chk"]],
            vec![sym("remove"), vec![sym("tail"), "F"]]
        ],
        vec!["trap", sym("type"), vec![sym("add"), vec![sym("call"), "rt_err_type"]], vec![sym("remove")]],
        vec!["trap", sym("pair"), vec![sym("add"), vec![sym("call"), "rt_err_pair"]], vec![sym("remove")]],
        vec!["trap", sym("int"), vec![sym("add"), vec![sym("call"), "rt_err_not_num"]], vec![sym("remove")]],
        vec!["trap", sym("i64"), vec![sym("add"), vec![sym("call"), "rt_err_i64_val"]], vec![sym("remove")]],
        vec!["trap", sym("bounds"), vec![sym("add"), vec![sym("call"), "rt_prim_oob"]], vec![sym("remove")]],
        vec!["trap", sym("arity"), vec![sym("add"), vec![sym("call"), "rt_err_arity"]], vec![sym("remove")]],
        vec![
            "trap",
            sym("overflow"),
            vec![sym("add"), vec![sym("call"), "rt_err_i64raw_ovf"]],
            vec![sym("remove")]
        ],
        vec!["trap", sym("cap"), vec![sym("add"), vec![sym("call"), "rt_sb_cap_err"]], vec![sym("remove")]],
        vec![
            "trap",
            sym("stack"),
            vec![sym("add"), vec![sym("call"), "rt_sb_stack_err"]],
            vec![sym("remove")]
        ],
        vec![
            "trap",
            sym("fuel"),
            vec![sym("add"), vec![sym("call"), "rt_sandbox_fuel_err"]],
            vec![sym("remove")]
        ],
        vec!["trap", sym("oom"), vec![sym("add"), vec![sym("call"), "rt_gc_oom"]], vec![sym("remove")]],
        vec!["trap", sym("user"), vec![sym("add"), vec![sym("call"), "rt_b_error"]], vec![sym("remove")]],
        vec![
            "unreachable",
            sym("always"),
            vec![sym("add"), vec![sym("call"), "rt_err_type"]],
            vec![sym("remove")]
        ],
        vec![
            "h.catch-ret",
            sym("values-0-1"),
            vec![sym("add"), vec![sym("tail"), "rt_unwind_return"]],
            vec![sym("remove")]
        ],
        vec![
            "h.catch-ret",
            sym("values-n"),
            vec![sym("add"), vec![sym("cjmp"), "rt_unwind_return"], vec![sym("call"), "rt_arena_unwind_to"]],
            vec![sym("remove")]
        ],
        vec![
            vec![sym("fn"), sym("prologue")],
            sym("stack-guard"),
            vec![sym("add"), vec![sym("cjmp"), "rt_sb_stack_err"]],
            vec![sym("remove")]
        ],
        vec![
            vec![sym("fn"), sym("prologue")],
            sym("frame-above-i32"),
            vec![sym("add"), vec![sym("tail"), "rt_sb_stack_err"]],
            vec![sym("remove")]
        ],
        vec![
            vec![sym("fn"), sym("prologue")],
            sym("sandbox-fuel"),
            vec![sym("add"), vec![sym("cjmp"), "rt_sandbox_fuel_err"]],
            vec![sym("remove")]
        ],
        vec![
            vec![sym("fn"), sym("loop-header")],
            sym("sandbox-fuel-frameless"),
            vec![sym("add"), vec![sym("cjmp"), "rt_sandbox_fuel_err"]],
            vec![sym("remove")]
        ],
        vec![
            vec![sym("fn"), sym("loop-header")],
            sym("sandbox-fuel-framed"),
            vec![sym("add"), vec![sym("call"), "rt_sandbox_fuel_err"]],
            vec![sym("remove")]
        ]
    ]
}

/// Runtime names the x86-64 selectors only compare and never emit as an edge: the syscall name table, the `nogc` /
/// `nhr` / `tco-rt-ok` whitelists, the noreturn-label predicate, the stack-guard matcher, name-prefix tests and the JIT-only init.
pub fn xav_x64_lower_edge_non_edges() -> Vec<Val> {
    vec![
        "rt_sigaction",
        "rt_",
        "rt_err_",
        "rt_arena_",
        "rt_fatal_str",
        "rt_prim_oob_val",
        "rt_map_get_str_range",
        "rt_ffi_memset",
        "rt_equal_bool",
        "rt_b_recv_stash_put",
        "rt_b_map_has_sym_raw",
        "rt_b_map_has_raw",
        "rt_b_map_has",
        "rt_b_map_get_sym_raw",
        "rt_b_map_get_raw",
        "rt_b_map_get_id_sub",
        "rt_b_map_get_str_sub",
        "rt_b_map_get",
        "rt_b_fx_sub",
        "rt_b_fx_mul",
        "rt_b_fx_mod",
        "rt_b_fx_div",
        "rt_b_fx_add",
        "rt_b_equal",
        "rt_w1d_strbuf_writable",
        "rt_w2s_jit_init_freeze",
        "rt_sha1_blocks_shani",
        "rt_alloc_slow",
        "rt_b_cons"
    ]
}

/// RW data words the lowering reads RIP-relative (CPU feature flags): data references, never code-item edges.
pub fn xav_x64_lower_edge_data_syms() -> Vec<Val> {
    vec![
        "rt_has_fsgsbase",
        "rt_has_avx2_fma",
        "rt_has_f16c",
        "rt_has_sse41",
        "rt_has_avx512vl_dq",
        "rt_hash_seed"
    ]
}

/// True for a well-formed edge `(KIND CALLEE)` of the lowering edge table.
// local
fn xav_x64_edge_ok_p(e: Val) -> bool {
    (
        pairp(e) &&
        (
            (xav_list_len(e) == 2) &&
            (
                stringp(nth(1, e)) &&
                (
                    al_eq(head(e), sym("call")) ||
                    (al_eq(head(e), sym("tail")) || (al_eq(head(e), sym("cjmp")) || al_eq(head(e), sym("addr"))))
                )
            )
        )
    )
}

/// True when every element of `es` is a well-formed edge.
// local
fn xav_x64_edges_ok_p(es: Val) -> bool {
    if es.is_none() {
        true
    } else if al_truthy(&(xav_x64_edge_ok_p(head(es)))) {
        xav_x64_edges_ok_p(tail(es))
    } else {
        None
    }
}

/// First malformed row of the lowering edge table as a diagnostic, or "" when every row is well formed.
pub fn xav_x64_lower_edges_err(rows: Vec<Val>) -> String {
    if rows.is_none() {
        ""
    } else {
        let r = head(rows);
        if (pairp(r) &&
            (xav_list_len(r) == 4) &&
            (stringp(nth(0, r)) || pairp(nth(0, r))) &&
            symbolp(nth(1, r)) &&
            pairp(nth(2, r)) &&
            al_eq(head(nth(2, r)), sym("add")) &&
            al_truthy(&(xav_x64_edges_ok_p(tail(nth(2, r))))) &&
            pairp(nth(3, r)) &&
            al_eq(head(nth(3, r)), sym("remove")) &&
            al_truthy(&(xav_x64_edges_ok_p(tail(nth(3, r))))) &&
            (pairp(tail(nth(2, r))) || pairp(tail(nth(3, r))))) {
            xav_x64_lower_edges_err(tail(rows))
        } else {
            concat("malformed x86-64 lowering edge row: ", r.to_string())
        }
    }
}

/// Callee names of every edge in `es` onto `acc`.
// local
fn xav_x64_edge_names(es: Val, acc: Val) -> Val {
    if es.is_none() {
        acc
    } else {
        xav_x64_edge_names(tail(es), cons(nth(1, head(es)), acc))
    }
}

/// Every runtime name the table accounts for (row add / remove callees, non-edges, data symbols), for the static scan.
pub fn xav_x64_lower_edge_names(rows: Vec<Val>, acc: Val) -> Vec<Val> {
    if rows.is_none() {
        append(acc, xav_x64_lower_edge_non_edges(), xav_x64_lower_edge_data_syms())
    } else {
        xav_x64_lower_edge_names(tail(rows), xav_x64_edge_names(tail(nth(2, head(rows))), xav_x64_edge_names(tail(nth(3, head(rows))), acc)))
    }
}

