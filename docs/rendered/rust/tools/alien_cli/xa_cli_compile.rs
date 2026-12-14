// [Alien pure view (rust) | 148 fns, 0 structs | 60 effectful]
// effects: sys-exec=13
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

/// Build the compiler CLI input flags for either --aln-manifest or --aln-file-arg.
pub fn xac_input_flags(opts: XacOpts) -> XacStrlist {
    let man = opts.get("manifest");
    if (!man.is_none()) {
        vec!["--aln-manifest", man]
    } else {
        vec!["--aln-file-arg", opts.get("file")]
    }
}

/// Print the human-readable build summary line using a precomputed byte size when >= 0 to avoid re-statting output.
// local
// !caps: (!io !fs-ro !try)
fn xac_build_summary_sized(opts: XacOpts, bin_path: String, backend: String, t0: i64, known_sz: i64) -> Val {
    let t1 = sys_time_ns();
    let sz = (if (known_sz >= 0) { known_sz } else { xac_file_size(bin_path) });
    let ms = xac_format_ms((t1 - t0));
    let desc = if al_truthy(&(xac_non_x64_target_p(opts))) {
        concat("target=", opts.get("target"))
    } else {
        concat("backend=", backend)
    };
    print(concat("Built ", bin_path, " (", sz.to_string(), " B, ", desc, ") in ", ms, " ms"))
}

/// Print the human-readable build summary line with output size, backend/target, and elapsed ms.
// !caps: (!io !fs-ro !try)
pub fn xac_build_summary(opts: XacOpts, bin_path: String, backend: String, t0: i64) -> Val {
    xac_build_summary_sized(opts, bin_path, backend, t0, -1)
}

/// Emit compile-stage success output as single-line JSON or stderr diagnostics plus build summary, reusing known-sz when >= 0.
// local
// !caps: (!io !fs !try)
fn xac_emit_build_ok_sized(opts: XacOpts, bin_path: String, backend: String, err: String, t0: i64, known_sz: i64) -> Val {
    if al_truthy(&(opts.get("json"))) {
        let t1 = sys_time_ns();
        let sz = (if (known_sz >= 0) { known_sz } else { xac_file_size(bin_path) });
        let ms = xac_format_ms((t1 - t0));
        let tgt_json = if al_truthy(&(xac_non_x64_target_p(opts))) {
            concat(",\"target\":", xac_json_str(opts.get("target")))
        } else {
            ""
        };
        let wjson = opts.get("warn-json");
        let warn_fld = (if stringp(wjson) { concat(",\"warnings\":", wjson) } else { "" });
        print(
            bytes_concat(
                vec![
                    "{\"ok\":true,\"stage\":\"compile\",\"bin\":",
                    xac_json_str(bin_path),
                    ",\"bytes\":",
                    sz.to_string(),
                    ",\"backend\":",
                    xac_json_str(backend),
                    tgt_json,
                    warn_fld,
                    ",\"ms\":",
                    ms,
                    "}"
                ]
            )
        )
    } else {
        xac_write_stderr(err);
        xac_build_summary_sized(opts, bin_path, backend, t0, known_sz)
    }
}

/// Emit compile-stage success output as single-line JSON or stderr diagnostics plus a build summary.
// !caps: (!io !fs !try)
pub fn xac_emit_build_ok(opts: XacOpts, bin_path: String, backend: String, err: String, t0: i64) -> Val {
    xac_emit_build_ok_sized(opts, bin_path, backend, err, t0, -1)
}

/// Build next to the destination so publication is a same-filesystem rename.
// !caps: (!fs-ro !exec !try)
pub fn xac_build_staging_dir(destination: Val) -> XacResult<String> {
    if destination.is_none() {
        xac_mktemp_dir("xa_cli_bin")
    } else {
        let template = xac_path_join(xac_dirname(destination), ".alien-build.XXXXXX");
        let ex = sys_exec(vec!["mktemp", "-d", "--", template], "");
        let out = head(tail(ex));
        if ((head(ex) == 0) && (out.len() > 1)) {
            cons(
                true,
                (&out[0..al_wrap((out.len() - 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
            )
        } else {
            cons(None, "failed to create private staging directory next to output")
        }
    }
}

/// Atomically rename a staged binary into the requested --bin destination and emit build success output with known byte size.
// local
// !caps: (!io !fs !try)
fn xac_finish_build_sized(opts: XacOpts, staged: String, backend: String, err: String, t0: i64, emit_ok: bool, known_sz: i64) -> i64 {
    let destination = opts.get("bin");
    if (al_truthy(&(destination)) && (!(al_truthy(&(sys_rename(staged, destination)))))) {
        xac_err_opts(opts, "compile", concat("could not publish output: ", destination), 1, t0)
    } else {
        if al_truthy(&(emit_ok)) {
            xac_emit_build_ok_sized(opts, (if al_truthy(&(destination)) { destination } else { staged }), backend, err, t0, known_sz);
        }
        0
    }
}

/// Atomically rename a staged binary into the requested --bin destination and emit build success output.
// !caps: (!io !fs !try)
pub fn xac_finish_build(opts: XacOpts, staged: String, backend: String, err: String, t0: i64, emit_ok: bool) -> i64 {
    xac_finish_build_sized(opts, staged, backend, err, t0, emit_ok, -1)
}

/// True when rich diagnostic snippets/carets are disabled via `--diag-format=plain` or `ALIEN_DIAG_PLAIN=1`.
// local
// !caps: (!fs-ro !exec !try)
fn xac_diag_plain_p(opts: XacOpts) -> bool {
    ((opts.get("diag-format") == "plain") || (xac_getenv("ALIEN_DIAG_PLAIN") == "1"))
}

/// Tail-recursive helper repeating single-char string `ch` `n` times.
// local
fn xac_diag_rep_loop(ch: String, n: i64, acc: XacStrlist) -> String {
    if (n <= 0) {
        bytes_concat(acc)
    } else {
        xac_diag_rep_loop(ch, al_wrap((n - 1)), cons(ch, acc))
    }
}

/// Repeat a single-char string `ch` `n` times (clamped to `0..256`).
// local
fn xac_diag_rep(ch: String, n: i64) -> String {
    let c = (if (n < 0) { 0 } else { (if (n > 256) { 256 } else { n }) });
    xac_diag_rep_loop(ch, c, None)
}

/// True for ASCII bytes that belong to a Lisp symbol token.
// local
fn xac_diag_sym_ch_p(c: i64) -> bool {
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
                            ((!(c == 34)) && ((!(c == 39)) && ((!(c == 59)) && ((!(c == 44)) && (!(c == 96))))))
                        )
                    )
                )
            )
        )
    )
}

/// Extract 1-based line `target` from `text` (stripping trailing `\r`), or nil when out of range.
// local
fn xac_diag_line_loop(text: String, i: i64, n: i64, cur: i64, target: i64) -> Val {
    if (i > n) {
        None
    } else {
        let nl = string_find(text, "\n", i);
        let end = (if (nl < 0) { n } else { nl });
        if (cur == target) {
            let e2 = (if ((end > i) && (al_at(text, al_wrap((end - 1))) == 13)) { al_wrap((end - 1)) } else { end });
            (&text[i..e2] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else if (nl < 0) {
            None
        } else {
            xac_diag_line_loop(text, al_wrap((nl + 1)), n, al_wrap((cur + 1)), target)
        }
    }
}

/// First non-space/tab byte offset in `s` (or `len(s)` if blank).
// local
fn xac_diag_first_nonws(s: String, i: i64, n: i64) -> i64 {
    if ((i >= n) || ((!(al_at(s, i) == 32)) && (!(al_at(s, i) == 9)))) {
        i
    } else {
        xac_diag_first_nonws(s, al_wrap((i + 1)), n)
    }
}

/// Format a source-line snippet and caret underline block for `<file>:<lineno>[:<col>]`.
// local
fn xac_diag_render_span(file: String, lineno: i64, col: i64, tlen: i64, line_text: String) -> String {
    let lnum = lineno.to_string();
    let pad = xac_diag_rep(" ", lnum.len());
    let ln = line_text.len();
    let c0 = (if (col > 0) { al_wrap((col - 1)) } else { xac_diag_first_nonws(line_text, 0, ln) });
    let c1 = (if (c0 > ln) { ln } else { c0 });
    let w0 = (if (tlen > 0) { tlen } else { al_wrap((ln - c1)) });
    let w = (if (w0 < 1) { 1 } else { (if (w0 > 64) { 64 } else { w0 }) });
    let loc = if (col > 0) {
        concat(file, ":", lnum, ":", col.to_string())
    } else {
        concat(file, ":", lnum)
    };
    concat("  --> ", loc, "\n", "  ", lnum, " | ", line_text, "\n", "  ", pad, " | ", xac_diag_rep(" ", c1), xac_diag_rep("^", w), "\n")
}

/// Walk backwards from `i` to find the start of a file path token in an error message.
// local
fn xac_diag_path_start(s: String, i: i64) -> i64 {
    if (i <= 0) {
        0
    } else {
        let c = al_at(s, al_wrap((i - 1)));
        if ((c <= 32) || (c == 34) || (c == 39) || (c == 40) || (c == 41) || (c == 91)) {
            i
        } else {
            xac_diag_path_start(s, al_wrap((i - 1)))
        }
    }
}

/// Scan decimal digits starting at `i` in `s`, returning `(cons value next-idx)` or `nil`.
// local
fn xac_diag_scan_digits(s: String, i: i64, n: i64, acc: i64, cnt: i64) -> Val {
    if ((i < n) && (al_at(s, i) >= 48) && (al_at(s, i) <= 57) && (cnt < 9)) {
        xac_diag_scan_digits(s, al_wrap((i + 1)), n, al_wrap((al_wrap((acc * 10)) + al_wrap((al_at(s, i) - 48)))), al_wrap((cnt + 1)))
    } else if (cnt > 0) {
        cons(acc, i)
    } else {
        None
    }
}

/// Parse the first `<path>.aln:<line>[:<col>]` span from `err`, returning `(vec path line col)` or `nil`.
// local
fn xac_diag_parse_span(err: String, from: i64) -> Val {
    let hit = string_find(err, ".aln:", from);
    if (hit < 0) {
        None
    } else {
        let n = err.len();
        let d1 = xac_diag_scan_digits(err, al_wrap((hit + 5)), n, 0, 0);
        if d1.is_none() {
            xac_diag_parse_span(err, al_wrap((hit + 5)))
        } else {
            let ps = xac_diag_path_start(err, hit);
            let path = (&err[ps..al_wrap((hit + 4))] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            let line = head(d1);
            let p2 = tail(d1);
            let d2 = if ((p2 < n) && (al_at(err, p2) == 58)) {
                xac_diag_scan_digits(err, al_wrap((p2 + 1)), n, 0, 0)
            } else {
                None
            };
            let col = (if d2.is_none() { 0 } else { head(d2) });
            if (line > 0) {
                vec![path, line, col]
            } else {
                xac_diag_parse_span(err, al_wrap((hit + 5)))
            }
        }
    }
}

/// Skip a string literal starting at `i` (just after opening `"`) and return `(cons next-i next-line)`.
// local
fn xac_diag_skip_str(s: String, i: i64, n: i64, ln: i64) -> Val {
    if (i >= n) {
        cons(i, ln)
    } else if (al_at(s, i) == 92) {
        let nl = if ((al_wrap((i + 1)) < n) && (al_at(s, al_wrap((i + 1))) == 10)) {
            al_wrap((ln + 1))
        } else {
            ln
        };
        xac_diag_skip_str(s, al_wrap((i + 2)), n, nl)
    } else if (al_at(s, i) == 34) {
        cons(al_wrap((i + 1)), ln)
    } else if (al_at(s, i) == 10) {
        xac_diag_skip_str(s, al_wrap((i + 1)), n, al_wrap((ln + 1)))
    } else {
        xac_diag_skip_str(s, al_wrap((i + 1)), n, ln)
    }
}

/// Find the end of a symbol token starting at `i` in `s`.
// local
fn xac_diag_sym_end(s: String, i: i64, n: i64) -> i64 {
    if ((i < n) && al_truthy(&(xac_diag_sym_ch_p(al_at(s, i))))) {
        xac_diag_sym_end(s, al_wrap((i + 1)), n)
    } else {
        i
    }
}

/// Find the first occurrence of standalone symbol `sym` in `text` (skipping comments/strings; optionally only after `(`).
// local
fn xac_diag_find_tok(text: String, i: i64, n: i64, ln: i64, lstart: i64, sym_2: String, call_only: bool, prev_lp: bool) -> Val {
    if (i >= n) {
        None
    } else {
        let c = al_at(text, i);
        if (c == 10) {
            xac_diag_find_tok(text, al_wrap((i + 1)), n, al_wrap((ln + 1)), al_wrap((i + 1)), sym_2, call_only, None)
        } else if (c == 59) {
            let nl = string_find(text, "\n", i);
            if (nl < 0) {
                None
            } else {
                xac_diag_find_tok(text, al_wrap((nl + 1)), n, al_wrap((ln + 1)), al_wrap((nl + 1)), sym_2, call_only, None)
            }
        } else if (c == 34) {
            let sr = xac_diag_skip_str(text, al_wrap((i + 1)), n, ln);
            xac_diag_find_tok(text, head(sr), n, tail(sr), (if (tail(sr) == ln) { lstart } else { head(sr) }), sym_2, call_only, None)
        } else if (c == 40) {
            xac_diag_find_tok(text, al_wrap((i + 1)), n, ln, lstart, sym_2, call_only, true)
        } else if al_truthy(&(xac_diag_sym_ch_p(c))) {
            let e = xac_diag_sym_end(text, i, n);
            let tok = (&text[i..e] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            if ((tok == sym_2) && ((!al_truthy(&(call_only))) || al_truthy(&(prev_lp)))) {
                vec![ln, al_wrap((al_wrap((i - lstart)) + 1)), sym_2.len()]
            } else {
                xac_diag_find_tok(text, e, n, ln, lstart, sym_2, call_only, None)
            }
        } else if ((c == 32) || (c == 9) || (c == 13)) {
            xac_diag_find_tok(text, al_wrap((i + 1)), n, ln, lstart, sym_2, call_only, prev_lp)
        } else {
            xac_diag_find_tok(text, al_wrap((i + 1)), n, ln, lstart, sym_2, call_only, None)
        }
    }
}

/// Advance `(i, j)` past matching bytes of `a` and `b` for CLI bounded edit distance.
// local
fn xac_diag_skip_eq(a: String, i: i64, na: i64, b: String, j: i64, nb: i64) -> Val {
    if ((i < na) && (j < nb) && (al_at(a, i) == al_at(b, j))) {
        xac_diag_skip_eq(a, al_wrap((i + 1)), na, b, al_wrap((j + 1)), nb)
    } else {
        cons(i, j)
    }
}

/// Tail-recursive bounded Damerau-Levenshtein distance (`<= lim`, `lim <= 2`) for CLI typo hints.
// local
fn xac_diag_ed2_loop(stk: Val, a: String, na: i64, b: String, nb: i64, lim: i64, best: i64) -> i64 {
    if (stk.is_none() || (best == 0)) {
        best
    } else {
        let it = head(stk);
        let rest = tail(stk);
        let used = al_at(it, 2);
        if (used >= best) {
            xac_diag_ed2_loop(rest, a, na, b, nb, lim, best)
        } else {
            let ij = xac_diag_skip_eq(a, al_at(it, 0), na, b, al_at(it, 1), nb);
            let i = head(ij);
            let j = tail(ij);
            if ((i == na) && (j == nb)) {
                xac_diag_ed2_loop(rest, a, na, b, nb, lim, (if (used < best) { used } else { best }))
            } else if (al_wrap((used + 1)) >= best) {
                xac_diag_ed2_loop(rest, a, na, b, nb, lim, best)
            } else {
                let u1 = al_wrap((used + 1));
                let s1 = if ((i < na) && (j < nb)) {
                    cons(vec![al_wrap((i + 1)), al_wrap((j + 1)), u1], rest)
                } else {
                    rest
                };
                let s2 = (if (i < na) { cons(vec![al_wrap((i + 1)), j, u1], s1) } else { s1 });
                let s3 = (if (j < nb) { cons(vec![i, al_wrap((j + 1)), u1], s2) } else { s2 });
                let s4 = if ((al_wrap((i + 1)) < na) &&
                        (al_wrap((j + 1)) < nb) &&
                        (al_at(a, i) == al_at(b, al_wrap((j + 1)))) &&
                        (al_at(a, al_wrap((i + 1))) == al_at(b, j))) {
                    cons(vec![al_wrap((i + 2)), al_wrap((j + 2)), u1], s3)
                } else {
                    s3
                };
                xac_diag_ed2_loop(s4, a, na, b, nb, lim, best)
            }
        }
    }
}

/// Lexicographical byte comparison `a < b` for deterministic CLI suggestion tie-breaking.
// local
fn xac_diag_str_lt(a: String, b: String, i: i64, na: i64, nb: i64) -> bool {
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
        xac_diag_str_lt(a, b, al_wrap((i + 1)), na, nb)
    }
}

/// True when `s` is an internal compiler-generated symbol that should never be suggested.
// local
fn xac_diag_internal_sym_p(s: String) -> bool {
    if (s.len() == 0) {
        true
    } else {
        al_or(
            (if (s.len() >= 5) { string_eq_at(s, 0, "__xa_") } else { None }),
            || al_or(
                (if (s.len() >= 6) { string_eq_at(s, 0, "__xam_") } else { None }),
                || (if (s.len() >= 5) { string_eq_at(s, 0, "__mg_") } else { None })
            )
        )
    }
}

/// Scan `text` for the closest distinct symbol to `sym` within edit distance `<= lim`, returning `(cons best-d best-s)`.
// local
fn xac_diag_suggest_in_src(text: String, i: i64, n: i64, sym_2: String, lim: i64, best_d: i64, best_s: Val) -> Val {
    if (i >= n) {
        cons(best_d, best_s)
    } else {
        let c = al_at(text, i);
        if (c == 59) {
            let nl = string_find(text, "\n", i);
            if (nl < 0) {
                cons(best_d, best_s)
            } else {
                xac_diag_suggest_in_src(text, al_wrap((nl + 1)), n, sym_2, lim, best_d, best_s)
            }
        } else if (c == 34) {
            let sr = xac_diag_skip_str(text, al_wrap((i + 1)), n, 1);
            xac_diag_suggest_in_src(text, head(sr), n, sym_2, lim, best_d, best_s)
        } else if al_truthy(&(xac_diag_sym_ch_p(c))) {
            let e = xac_diag_sym_end(text, i, n);
            let tok = (&text[i..e] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            let na = sym_2.len();
            let nb = tok.len();
            let df = (if (na >= nb) { al_wrap((na - nb)) } else { al_wrap((nb - na)) });
            if ((tok == sym_2) ||
                (df > lim) ||
                al_truthy(&(xac_diag_internal_sym_p(tok))) ||
                ((nb >= 1) && (al_at(tok, 0) >= 48) && (al_at(tok, 0) <= 57))) {
                xac_diag_suggest_in_src(text, e, n, sym_2, lim, best_d, best_s)
            } else {
                let d = xac_diag_ed2_loop(vec![vec![0, 0, 0]], sym_2, na, tok, nb, lim, al_wrap((lim + 1)));
                if ((d <= lim) &&
                    ((d < best_d) ||
                        ((d == best_d) &&
                            (best_s.is_none() || al_truthy(&(xac_diag_str_lt(tok, best_s, 0, nb, best_s.len()))))))) {
                    xac_diag_suggest_in_src(text, e, n, sym_2, lim, d, tok)
                } else {
                    xac_diag_suggest_in_src(text, e, n, sym_2, lim, best_d, best_s)
                }
            }
        } else {
            xac_diag_suggest_in_src(text, al_wrap((i + 1)), n, sym_2, lim, best_d, best_s)
        }
    }
}

/// Scan a candidate list for the closest distinct symbol to `sym` within edit distance `<= lim`.
// local
fn xac_diag_best_in_list(sym_2: String, cands: XacStrlist, lim: i64, best_d: i64, best_s: Val) -> Val {
    if cands.is_none() {
        cons(best_d, best_s)
    } else {
        let c = head(cands);
        let na = sym_2.len();
        let nb = c.len();
        let df = (if (na >= nb) { al_wrap((na - nb)) } else { al_wrap((nb - na)) });
        if ((c == sym_2) || (df > lim) || al_truthy(&(xac_diag_internal_sym_p(c)))) {
            xac_diag_best_in_list(sym_2, tail(cands), lim, best_d, best_s)
        } else {
            let d = xac_diag_ed2_loop(vec![vec![0, 0, 0]], sym_2, na, c, nb, lim, al_wrap((lim + 1)));
            if ((d <= lim) &&
                ((d < best_d) ||
                    ((d == best_d) &&
                        (best_s.is_none() || al_truthy(&(xac_diag_str_lt(c, best_s, 0, nb, best_s.len()))))))) {
                xac_diag_best_in_list(sym_2, tail(cands), lim, d, c)
            } else {
                xac_diag_best_in_list(sym_2, tail(cands), lim, best_d, best_s)
            }
        }
    }
}

/// Collect `<sname>-<field>` accessor names from a `struct`/`defstruct` field list.
// local
fn xac_diag_struct_fields(sname: String, fields: Val, acc: XacStrlist) -> XacStrlist {
    if (!pairp(fields)) {
        acc
    } else {
        let f = head(fields);
        let fn_ = (if (symbolp(f) && (!f.is_none())) { string_downcase(f.to_string()) } else { (if (pairp(f) && symbolp(head(f)) && (!head(f).is_none())) { string_downcase(head(f).to_string()) } else { None }) });
        xac_diag_struct_fields(sname, tail(fields), (if al_truthy(&(fn_)) { cons(concat(sname, "-", fn_), acc) } else { acc }))
    }
}

/// Collect generated `make-<S>`, `<S>?`, and `<S>-<field>` names from top-level `struct`/`defstruct` forms.
// local
fn xac_diag_struct_cands_loop(forms: Val, acc: XacStrlist) -> XacStrlist {
    if (!pairp(forms)) {
        acc
    } else {
        let f = head(forms);
        let h = if (pairp(f) && symbolp(head(f)) && (!head(f).is_none())) {
            string_downcase(head(f).to_string())
        } else {
            ""
        };
        if (((h == "struct") || (h == "defstruct")) &&
            pairp(tail(f)) &&
            symbolp(head(tail(f))) &&
            (!head(tail(f)).is_none())) {
            let sn = string_downcase(head(tail(f)).to_string());
            let __th_1 = cons(concat("make-", sn), cons(concat(sn, "?"), acc));
            let __th_2 = xac_diag_struct_fields(sn, tail(tail(f)), __th_1);
            xac_diag_struct_cands_loop(tail(forms), __th_2)
        } else {
            xac_diag_struct_cands_loop(tail(forms), acc)
        }
    }
}

/// Best-effort parse of `src` to collect generated struct accessor candidates (returns nil on parse errors).
// local
// !caps: !try
fn xac_diag_struct_cands(src: String) -> XacStrlist {
    let tr = xa_try(
        (|| {
            parse_lisp(src)
        })
    );
    if al_eq(al_at(tr, 0), sym("ok")) {
        xac_diag_struct_cands_loop(al_at(tr, 1), None)
    } else {
        None
    }
}

/// Choose the closest "did you mean" candidate for `sym`: prefer user-defined / in-file symbols and struct
/// accessors over builtins, require edit distance `<= 1` for length `<= 3`, and skip short builtin false positives.
// local
// !caps: !try
fn xac_diag_suggest(src: String, sym_2: String) -> Val {
    let n = sym_2.len();
    let lim = (if (n <= 3) { 1 } else { 2 });
    let r1 = xac_diag_suggest_in_src(src, 0, src.len(), sym_2, lim, 3, None);
    let r2 = xac_diag_best_in_list(sym_2, xac_diag_struct_cands(src), lim, head(r1), tail(r1));
    if (!tail(r2).is_none()) {
        tail(r2)
    } else if (n < 3) {
        None
    } else {
        tail(xac_diag_best_in_list(sym_2, vec![
            "let",
            "let*",
            "cond",
            "case",
            "progn",
            "lambda",
            "list",
            "vec",
            "map",
            "cat",
            "str",
            "len",
            "put",
            "get",
            "has",
            "del",
            "sub",
            "car",
            "cdr",
            "cons",
            "null",
            "not",
            "and",
            "equal",
            "print",
            "println",
            "error",
            "append",
            "reverse",
            "nth",
            "vec-len",
            "vec-ref",
            "map-get",
            "map-put",
            "string-append",
            "string-find"
        ], lim, 3, None))
    }
}

/// Extract the symbol token immediately following `needle` in `err`, or nil when absent.
// local
fn xac_diag_ident_after(err: String, needle: String) -> Val {
    let p = string_find(err, needle, 0);
    if (p < 0) {
        None
    } else {
        let s0 = al_wrap((p + needle.len()));
        let e = xac_diag_sym_end(err, s0, err.len());
        if (e > s0) {
            (&err[s0..e] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            None
        }
    }
}

/// Stat first and safely read a small regular source file (<= 2 MiB) for diagnostic snippet rendering, or nil.
// local
// !caps: (!fs-ro !try)
fn xac_diag_read_src(path: Val) -> Val {
    if (path.is_none() || (!stringp(path))) {
        None
    } else {
        let st = xac_try_stat(path);
        if (st.is_none() ||
            al_truthy(&(nth(3, st))) ||
            (!((nth(2, st) & 61440) == 32768)) ||
            (head(st) < 0) ||
            (head(st) > 2097152)) {
            None
        } else {
            let tr = xa_try(
                (|| {
                    read_file(path)
                })
            );
            if (al_eq(al_at(tr, 0), sym("ok")) && stringp(al_at(tr, 1)) && ((al_at(tr, 1)).len() <= 2097152)) {
                al_at(tr, 1)
            } else {
                None
            }
        }
    }
}

/// True when `p` looks like an internal CLI temp/staged/bundled/macro-expanded source file.
// local
fn xac_diag_temp_path_p(p: String) -> bool {
    (
        (string_find(p, "/.alien-build.", 0) >= 0) ||
        (
            (string_find(p, "/xa_mac_", 0) >= 0) ||
            ((string_find(p, "/xa_bundle_", 0) >= 0) || (string_find(p, "/xa_src_", 0) >= 0))
        )
    )
}

/// True when span path `sp-path` refers to the user's original source file (never a synthetic temp file).
// local
// !caps: (!fs-ro !exec !try)
fn xac_diag_span_user_p(sp_path: String, user_fp: Val) -> bool {
    if al_truthy(&(xac_diag_temp_path_p(sp_path))) {
        None
    } else if (user_fp.is_none() || (!stringp(user_fp))) {
        true
    } else if (sp_path == user_fp) {
        true
    } else {
        let r1 = xac_realpath(sp_path);
        let r2 = xac_realpath(user_fp);
        (stringp(r1) && (stringp(r2) && (r1 == r2)))
    }
}

/// Render caret snippet and optional "did you mean" hint by searching the user's original source file `fp`.
// local
// !caps: (!fs-ro !try)
fn xac_enrich_diag_from_user(fp: Val, base: String, err: String) -> String {
    let src = xac_diag_read_src(fp);
    if (src.is_none() || (!stringp(fp)) || al_truthy(&(xac_diag_temp_path_p(fp)))) {
        err
    } else {
        let ub = xac_diag_ident_after(err, "Unbound variable: ");
        let ar = (if al_truthy(&(ub)) { None } else { xac_diag_ident_after(err, "Arity mismatch: ") });
        let te = if (al_truthy(&(ub)) || al_truthy(&(ar))) {
            None
        } else {
            xac_diag_ident_after(err, "Type error in ")
        };
        let te2 = if (al_truthy(&(te)) && (te.len() > 0) && (al_at(te, al_wrap((te.len() - 1))) == 58)) {
            (&te[0..al_wrap((te.len() - 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            te
        };
        let tok = (if al_truthy(&(ub)) { ub } else { (if al_truthy(&(ar)) { ar } else { te2 }) });
        let loc = if al_truthy(&(tok)) {
            xac_diag_find_tok(src, 0, src.len(), 1, 0, tok, (!ar.is_none()), None)
        } else {
            None
        };
        let ltxt = (if al_truthy(&(loc)) { xac_diag_line_loop(src, 0, src.len(), 1, al_at(loc, 0)) } else { None });
        let snip = if al_truthy(&(ltxt)) {
            xac_diag_render_span(fp, al_at(loc, 0), al_at(loc, 1), al_at(loc, 2), ltxt)
        } else {
            ""
        };
        let cand = if (al_truthy(&(ub)) && (string_find(err, "did you mean", 0) < 0)) {
            xac_diag_suggest(src, ub)
        } else {
            None
        };
        let hint = (if al_truthy(&(cand)) { concat("  hint: did you mean '", cand, "'?\n") } else { "" });
        if ((snip.len() == 0) && (hint.len() == 0)) {
            err
        } else {
            concat(base, snip, hint)
        }
    }
}

/// Append a source-line caret snippet and optional "did you mean" hint to `err` while preserving `err` intact.
/// Always uses the original user `--file` path (`orig-file`) and never renders internal temp/expanded files.
// local
// !caps: (!fs-ro !exec !try)
fn xac_enrich_diag(opts: XacOpts, err: String) -> String {
    if (al_truthy(&(xac_diag_plain_p(opts))) || (err.len() == 0)) {
        err
    } else {
        let base = (if (al_at(err, al_wrap((err.len() - 1))) == 10) { err } else { concat(err, "\n") });
        let user_fp = xac_orig_label(opts, "file");
        let sp = xac_diag_parse_span(err, 0);
        if ((!sp.is_none()) && al_truthy(&(xac_diag_span_user_p(al_at(sp, 0), user_fp)))) {
            let disp = if (stringp(user_fp) && (!al_truthy(&(xac_diag_temp_path_p(user_fp))))) {
                user_fp
            } else {
                al_at(sp, 0)
            };
            let src = xac_diag_read_src(disp);
            let ltxt = (if al_truthy(&(src)) { xac_diag_line_loop(src, 0, src.len(), 1, al_at(sp, 1)) } else { None });
            if al_truthy(&(ltxt)) {
                concat(base, xac_diag_render_span(disp, al_at(sp, 1), al_at(sp, 2), 0, ltxt))
            } else {
                err
            }
        } else {
            xac_enrich_diag_from_user(user_fp, base, err)
        }
    }
}

/// Report a compile-stage failure via structured JSON or forwarded child stdout/stderr (with rich carets/hints).
// !caps: (!io !fs !exec !try)
pub fn xac_emit_build_fail(opts: XacOpts, out: String, err: String, rc: i64, fallback: String, t0: i64) -> i64 {
    let nrc = xac_norm_rc(rc);
    if al_truthy(&(opts.get("json"))) {
        xac_emit_json_err("compile", xac_pick_err_msg(out, err, fallback), nrc, t0)
    } else {
        xac_forward_io(out, xac_enrich_diag(opts, err));
        nrc
    }
}

/// Push repeatable `--debug-prefix-map <val>` flags onto a reversed argv list.
// local
fn xac_push_debug_prefix_maps(maps: XacStrlist, rev: XacStrlist) -> XacStrlist {
    if maps.is_none() {
        rev
    } else {
        xac_push_debug_prefix_maps(tail(maps), cons(head(maps), cons("--debug-prefix-map", rev)))
    }
}

/// Compile and link via the incremental XAO linker (alien-link), generating a temp manifest for single/bundled files.
// !caps: (!io !fs !exec !try)
pub fn xac_build_xao(opts: XacOpts, compiler: String, self_dir: String, bin_path: String, t0: i64, emit_ok: bool) -> i64 {
    let sec_err = xac_unsupported_xao_flags_err(opts, "--xao-cache");
    let xao_dir = opts.get("xao-cache");
    let bad_xao = if (!xao_dir.is_none()) {
        (if (xao_dir.len() == 0) { true } else { xac_has_bad_path_ctrl_p(xao_dir) })
    } else {
        None
    };
    let xao_hit = if ((!sec_err.is_none()) || xao_dir.is_none() || al_truthy(&(bad_xao))) {
        None
    } else {
        xac_path_symlink_hit(xao_dir)
    };
    if (!sec_err.is_none()) {
        xac_err_opts(opts, "compile", sec_err, 1, t0)
    } else if al_truthy(&(bad_xao)) {
        xac_err_opts(opts, "compile", "invalid --xao-cache path", 1, t0)
    } else if (!xao_hit.is_none()) {
        xac_err_opts(
            opts,
            "compile",
            concat("Security error: refusing symlinked --xao-cache path: ", xao_hit),
            1,
            t0
        )
    } else {
        xac_let_ok_with(
            e(xac_err_opts(opts, "compile", e, 1, t0)),
            (linker(xac_resolve_xao_linker(opts, self_dir)))(),
            if al_truthy(&(xac_output_alias_p(bin_path, linker))) {
                xac_err_opts(opts, "compile", "output aliases the XAO linker", 1, t0)
            } else {
                {
                    let man_opt = opts.get("manifest");
                    let mtxt = if man_opt.is_none() {
                        {
                            let xfiles = opts.get("xao-files");
                            if xfiles.is_none() {
                                concat(opts.get("file"), "\n")
                            } else {
                                concat(string_join(xfiles, "\n"), "\n")
                            }
                        }
                    } else {
                        None
                    };
                    xac_let_ok_with(
                        e(xac_err_opts(opts, "compile", e, 1, t0)),
                        (man_stage((if man_opt.is_none() { xac_stage_source(mtxt) } else { cons(true, None) })))(),
                        {
                            let man_path = (if man_opt.is_none() { tail(man_stage) } else { man_opt });
                            let workers_s = opts.get("workers");
                            let r0 = reverse(
                                vec![
                                    linker,
                                    "--manifest",
                                    man_path,
                                    "--out-elf",
                                    bin_path,
                                    "--compiler",
                                    compiler,
                                    "--cache-dir",
                                    xao_dir
                                ]
                            );
                            let r1 = if al_truthy(&(xac_pos_uint_str(workers_s))) {
                                xac_push_opt_kv(r0, "--workers", workers_s)
                            } else {
                                r0
                            };
                            let xtgt = xac_xao_link_target(opts);
                            let r2 = if (stringp(xtgt) && (!(xtgt == "x86_64-linux"))) {
                                xac_push_opt_kv(r1, "--target", xtgt)
                            } else {
                                r1
                            };
                            let r3 = xac_push_opt_flag(r2, "--verify-ir", opts.get("verify-ir"));
                            let r4 = xac_push_opt_flag(r3, "--strict-types", opts.get("strict-types"));
                            let r5 = xac_push_opt_flag(r4, "--no-typecheck", opts.get("no-typecheck"));
                            let r6 = xac_push_opt_flag(r5, "-O2", opts.get("o2"));
                            let r7 = (if al_truthy(&(opts.get("acr-coop"))) { cons("--acr-coop", r6) } else { (if al_truthy(&(opts.get("acr"))) { cons("--acr", r6) } else { r6 }) });
                            let fpc = opts.get("fp-contract");
                            let r8 = (if fpc.is_none() { r7 } else { cons(concat("--fp-contract=", fpc), r7) });
                            let lse_f = (if al_truthy(&(xac_any_a64_target_p(opts))) { xac_a64_lse_flag(opts) } else { None });
                            let dp_f = (if al_truthy(&(xac_any_a64_target_p(opts))) { xac_a64_dotprod_flag(opts) } else { None });
                            let r9 = (if lse_f.is_none() { r8 } else { cons(lse_f, r8) });
                            let r9b = (if dp_f.is_none() { r9 } else { cons(dp_f, r9) });
                            let r10 = xac_push_opt_flag(r9b, "-g", opts.get("debug-info"));
                            let r11 = xac_push_debug_prefix_maps(reverse(opts.get("debug-prefix-map-rev")), r10);
                            let cmd = reverse(r11);
                            let ex = sys_exec(cmd, "");
                            let rc = nth(0, ex);
                            let out = nth(1, ex);
                            let err = nth(2, ex);
                            xac_cleanup_source_stage(man_stage);
                            if ((!(rc == 0)) &&
                                al_truthy(&(xac_elf_exe_target_p(opts))) &&
                                al_truthy(&(opts.get("xao-nan-fallback"))) &&
                                man_opt.is_none() &&
                                al_truthy(&({
                                    let comb = concat(out, err);
                                    (
                                        (string_find(comb, "Cannot serialize f64 NaN as Alien source", 0) >= 0) ||
                                        (string_find(comb, "defined in a separately compiled unit", 0) >= 0)
                                    )
                                }))) {
                                -2
                            } else if (!(rc == 0)) {
                                xac_emit_build_fail(opts, out, err, rc, "xao linker failed", t0)
                            } else if (!al_truthy(&(xac_regular_file_p(bin_path)))) {
                                if al_truthy(&(opts.get("json"))) {
                                    xac_emit_json_err(
                                        "compile",
                                        xac_pick_err_msg(out, err, concat("xao linker produced no output: ", bin_path)),
                                        1,
                                        t0
                                    )
                                } else {
                                    xac_forward_io(out, err);
                                    xac_err(concat("xao linker produced no output: ", bin_path))
                                }
                            } else {
                                let gcsz_s = opts.get("gc-size");
                                let gcmh_s = opts.get("gc-max-heap");
                                let pr0 = if (al_truthy(&(xac_elf_exe_target_p(opts))) && al_truthy(&(xac_pos_uint_str(gcsz_s)))) {
                                    xac_patch_elf_gc_size(bin_path, gcsz_s)
                                } else {
                                    cons(true, "")
                                };
                                let pr = if (al_truthy(&(head(pr0))) &&
                                        al_truthy(&(xac_elf_exe_target_p(opts))) &&
                                        al_truthy(&(xac_pos_uint_str(gcmh_s)))) {
                                    xac_patch_elf_max_heap(bin_path, gcmh_s)
                                } else {
                                    pr0
                                };
                                if head(pr).is_none() {
                                    xac_err_opts(opts, "compile", tail(pr), 1, t0)
                                } else {
                                    if al_truthy(&(emit_ok)) {
                                        xac_emit_build_ok(opts, bin_path, "xao", err, t0);
                                    }
                                    0
                                }
                            }
                        }
                    )
                }
            }
        )
    }
}

/// Return the effective optimization flag (`-O0`, `-O1`, `-O2`, or `-Os`) from CLI options `opts`.
// local
fn xac_opt_flag(opts: XacOpts) -> String {
    if al_truthy(&(opts.get("o0"))) {
        "-O0"
    } else if al_truthy(&(opts.get("opt-size"))) {
        "-Os"
    } else if al_truthy(&(opts.get("o2"))) {
        "-O2"
    } else {
        "-O1"
    }
}

/// Return the S-expression encoding of the optimization level (`size`, `t`, or `nil`) for compiler `--args`.
// local
fn xac_o2_sexp(opts: XacOpts) -> String {
    if al_truthy(&(opts.get("opt-size"))) {
        "size"
    } else if al_truthy(&(opts.get("o2"))) {
        "t"
    } else {
        "nil"
    }
}

/// Build the argument S-expression for the x86-64 and AArch64 `*-full-prof` entrypoints: caps, shake unless
/// `--no-shake` (matching their packed defaults), profile, packed, O2, contract checks, trace target.
pub fn xac_air_full_prof_args(opts: XacOpts) -> String {
    let trace_raw = opts.get("trace");
    let trace_enc = (if trace_raw.is_none() { "nil" } else { xac_lisp_str(trace_raw) });
    concat("(", xac_lisp_str(al_map_get_or(opts, "caps", "all")), " ", (if al_truthy(&(opts.get("no-shake"))) { "nil " } else { "t " }), (if al_truthy(&(opts.get("profile"))) { "t " } else { "nil " }), "t ", xac_o2_sexp(opts), " ", (if al_truthy(&(opts.get("check-contracts"))) { "t " } else { "nil " }), trace_enc, ")")
}

/// Return `"--a64-lse"`, `"--no-a64-lse"`, or `nil` for the effective AArch64 LSE override in `opts`.
// local
fn xac_a64_lse_flag(opts: XacOpts) -> Val {
    let v = opts.get("a64-lse");
    if (v == "on") {
        "--a64-lse"
    } else if (v == "off") {
        "--no-a64-lse"
    } else {
        None
    }
}

/// Return `"--a64-dotprod"`, `"--no-a64-dotprod"`, or `nil` for the effective AArch64 dotprod override in `opts`.
// local
fn xac_a64_dotprod_flag(opts: XacOpts) -> Val {
    let v = opts.get("a64-dotprod");
    if (v == "on") {
        "--a64-dotprod"
    } else if (v == "off") {
        "--no-a64-dotprod"
    } else {
        None
    }
}

/// Argument S-expression of `xa-compile-air-m4b-elf-dbg` (`-g`): the `*-full-prof` arguments followed by the
/// `xac-debug-spec` source description.
pub fn xac_air_dbg_args(opts: XacOpts, spec: String) -> String {
    let full = xac_air_full_prof_args(opts);
    concat((&full[0..al_wrap((full.len() - 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */), " ", spec, ")")
}

/// True when `-g` is linking a Mach-O executable or shared library on an Apple target (needs `dsymutil` before `.o` removal).
// local
fn xac_apple_debug_link_p(opts: XacOpts) -> bool {
    if (!opts.get("debug-info").is_none()) {
        if al_truthy(&(xac_apple_target_p(opts))) {
            (
                (!opts.get("link-exe").is_none()) ||
                ((!opts.get("link-shared").is_none()) || (!opts.get("darwin-tmp-link").is_none()))
            )
        } else {
            None
        }
    } else {
        None
    }
}

/// True when Apple Mach-O linking can run on this host (native macOS, or explicit `ALIEN_APPLE_DSYM_TEST=1`
/// test hook with both `$CC` and `$DSYMUTIL` set). Arbitrary `CC=gcc` on Linux is NOT treated as an Apple host.
// local
// !caps: (!fs-ro !exec !try)
fn xac_apple_link_host_ok_p() -> bool {
    al_or(
        xac_host_darwin_p(),
        || if (xac_getenv("ALIEN_APPLE_DSYM_TEST") == "1") {
            {
                let cc = xac_getenv("CC");
                let ds = xac_getenv("DSYMUTIL");
                (stringp(cc) && ((cc.len() > 0) && (stringp(ds) && (ds.len() > 0))))
            }
        } else {
            None
        }
    )
}

/// Why `-g` cannot serve these build options (x86-64/AArch64 Linux static ELF/objects, Apple Silicon Mach-O
/// objects/archives/linked binaries on macOS, and Windows x64 COFF `--out-obj` / `--link-staticlib`), or nil when it
/// can or was not given. A `--debug-prefix-map` needs `-g` and the form OLD=NEW with a non-empty OLD.
// !caps: (!fs-ro !exec !try)
pub fn xac_debug_info_err(opts: XacOpts) -> Val {
    let bad_map = xac_debug_bad_map(opts.get("debug-prefix-map-rev"));
    if ((!opts.get("debug-prefix-map-rev").is_none()) && opts.get("debug-info").is_none()) {
        "--debug-prefix-map requires -g"
    } else if (!bad_map.is_none()) {
        concat("--debug-prefix-map expects OLD=NEW with a non-empty OLD, got: ", bad_map)
    } else if opts.get("debug-info").is_none() {
        None
    } else if (al_truthy(&(xac_non_x64_target_p(opts))) &&
        (!al_truthy(&(xac_a64_target_p(opts)))) &&
        (!al_truthy(&(xac_apple_target_p(opts)))) &&
        (!al_truthy(&(xac_android_target_p(opts)))) &&
        (!al_truthy(&(xac_windows_target_p(opts)))) &&
        (!al_truthy(&(xac_wasm_target_p(opts))))) {
        concat("-g is not supported for --target ", opts.get("target"), " yet (x86-64/AArch64 Linux & Android, Apple Silicon Mach-O, Windows x64 COFF, and wasm32 only, see docs/DEBUG-INFO.md)")
    } else if (al_truthy(&(xac_apple_debug_link_p(opts))) && (!al_truthy(&(xac_apple_link_host_ok_p())))) {
        concat("-g with ", (if (!opts.get("link-shared").is_none()) { "--link-shared" } else { (if (!opts.get("link-exe").is_none()) { "--link-exe" } else { "temporary linking" }) }), " on Apple targets requires a macOS host with Apple clang and dsymutil (on Linux cross-compilation, use --out-obj <path.o> -g or --link-staticlib <path.a> -g)")
    } else if (al_truthy(&(xac_windows_target_p(opts))) &&
        ((!opts.get("link-exe").is_none()) || (!opts.get("link-shared").is_none()))) {
        concat("-g is not supported with ", (if (!opts.get("link-shared").is_none()) { "--link-shared" } else { "--link-exe" }), " on Windows targets (use --out-obj <path.obj> -g and link with lld-link /debug:dwarf, or --link-staticlib <path.lib> -g)")
    } else if ((al_truthy(&(opts.get("xao-cache"))) || al_truthy(&(opts.get("auto-xao")))) &&
        (!al_truthy(&(xac_xao_target_p(opts))))) {
        "-g with --xao-cache or --auto-xao is supported on Linux ELF64, Apple Silicon (darwin/ios/ios-sim), and Windows x64 COFF targets"
    } else {
        None
    }
}

/// The first `--debug-prefix-map` value without an `=` after a non-empty OLD, or nil.
pub fn xac_debug_bad_map(vals: Val) -> Val {
    if vals.is_none() {
        None
    } else if (string_find(head(vals), "=", 0) <= 0) {
        head(vals)
    } else {
        xac_debug_bad_map(tail(vals))
    }
}

/// Reject `-O0` combinations that would otherwise silently fall back to `-O1` or `-O2`.
pub fn xac_o0_conflict_err(opts: XacOpts) -> Val {
    if opts.get("o0").is_none() {
        None
    } else {
        let bad = (if al_truthy(&(opts.get("acr"))) { "--acr" } else { (if al_truthy(&(opts.get("verify-ir"))) { "--verify-ir" } else { (if al_truthy(&(opts.get("debug-info"))) { "-g" } else { (if (!opts.get("debug-prefix-map-rev").is_none()) { "--debug-prefix-map" } else { (if al_truthy(&(opts.get("xao-cache"))) { "--xao-cache" } else { (if al_truthy(&(opts.get("auto-xao"))) { "--auto-xao" } else { (if al_truthy(&(opts.get("fast"))) { "--fast" } else { (if al_truthy(&(opts.get("profile"))) { "--profile" } else { (if (!opts.get("trace").is_none()) { "--trace" } else { (if (!opts.get("check-contracts").is_none()) { "--check-contracts" } else { (if (!opts.get("caps").is_none()) { "--caps" } else { (if al_truthy(&(opts.get("no-shake"))) { "--no-shake" } else { (if al_truthy(&(opts.get("freestanding"))) { "--freestanding" } else { (if al_truthy(&(xac_freestanding_target_p(opts))) { "--target freestanding" } else { None }) }) }) }) }) }) }) }) }) }) }) }) }) });
        if bad.is_none() {
            None
        } else {
            concat("-O0 cannot be combined with ", bad, " (use -O1 or -O2)")
        }
    }
}

/// Reject `-O0` when paired with a non-compile CLI mode (eval, JIT, verify, fmt, render, lean, daemons)
/// or any unsupported `-O0` build flag.
pub fn xac_o0_mode_err(opts: XacOpts) -> Val {
    if opts.get("o0").is_none() {
        None
    } else {
        let nc = xac_active_non_compile_flag(opts);
        let ce = xac_o0_conflict_err(opts);
        if (!nc.is_none()) {
            cons("cli", concat("-O0 cannot be combined with ", nc, " (-O0 applies only to AOT builds)"))
        } else if (!ce.is_none()) {
            cons("cli", ce)
        } else {
            None
        }
    }
}

/// `(mode . message)` when `-g` or `--debug-prefix-map` reaches a mode that builds no binary or object (render, lean,
/// verify, the JIT, the daemons, fmt, emit-air ...), which would otherwise drop it silently; nil when none applies.
pub fn xac_debug_info_mode_err(opts: XacOpts) -> Val {
    let nc = xac_active_non_compile_flag(opts);
    if ((!nc.is_none()) &&
        (al_truthy(&(opts.get("debug-info"))) || (!opts.get("debug-prefix-map-rev").is_none()))) {
        cons(
            "cli",
            concat((if al_truthy(&(opts.get("debug-info"))) { "-g" } else { "--debug-prefix-map" }), " cannot be combined with ", nc, " (debug info is only produced by builds)")
        )
    } else {
        None
    }
}

/// `(old . new)` pairs of the `--debug-prefix-map OLD=NEW` values in command-line order, OLD kept as given: the
/// compiler resolves it against the compilation directory, while an OLD made absolute here could gain an `=` from
/// that directory and match nothing once the object path re-splits `--debug-map OLD=NEW` at its first `=`.
pub fn xac_debug_maps(rev: Val, acc: Val) -> Val {
    if rev.is_none() {
        acc
    } else {
        let v = head(rev);
        let e = string_find(v, "=", 0);
        xac_debug_maps(tail(rev), cons(
            cons(
                (&v[0..e] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                (&v[al_wrap((e + 1))..v.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
            ),
            acc
        ))
    }
}

/// Absolute forms of `paths` against `cwd`.
pub fn xac_abs_paths(cwd: String, paths: XacStrlist, acc: XacStrlist) -> XacStrlist {
    if paths.is_none() {
        reverse(acc)
    } else {
        xac_abs_paths(cwd, tail(paths), cons(xac_caller_path(cwd, head(paths)), acc))
    }
}

/// Paths of the modules an entry file imports (after the entry itself, without duplicates), or nil when it has none.
// !caps: (!fs !exec !try)
pub fn xac_debug_import_paths(opts: XacOpts, cwd: String, entry: String) -> XacStrlist {
    let r = xa_try(
        (|| {
            xac_resolve_entry_deps_ex(opts, entry, true)
        })
    );
    if (al_eq(al_at(r, 0), sym("ok")) && pairp(al_at(r, 1)) && al_eq(head(al_at(r, 1)), sym("mods"))) {
        xac_debug_pair_paths(cwd, tail(al_at(r, 1)), entry, None)
    } else {
        None
    }
}

/// Absolute paths of `(path . source)` pairs, skipping `entry`.
pub fn xac_debug_pair_paths(cwd: String, pairs: Val, entry: String, acc: XacStrlist) -> XacStrlist {
    if pairs.is_none() {
        reverse(acc)
    } else {
        let p = xac_caller_path(cwd, head(head(pairs)));
        xac_debug_pair_paths(cwd, tail(pairs), entry, (if (p == entry) { acc } else { cons(p, acc) }))
    }
}

/// Insert string `s` into the ascending list `xs`.
pub fn xac_str_insert(s: String, xs: XacStrlist) -> XacStrlist {
    if xs.is_none() {
        vec![s]
    } else if al_truthy(&(xac_str_lt_p(s, head(xs), 0))) {
        cons(s, xs)
    } else {
        cons(head(xs), xac_str_insert(s, tail(xs)))
    }
}

/// Byte-wise lexicographic `a < b` from index `i`.
pub fn xac_str_lt_p(a: String, b: String, i: i64) -> bool {
    if (i >= b.len()) {
        None
    } else if (i >= a.len()) {
        true
    } else if (al_at(a, i) < al_at(b, i)) {
        true
    } else if (al_at(a, i) > al_at(b, i)) {
        None
    } else {
        xac_str_lt_p(a, b, al_wrap((i + 1)))
    }
}

/// Runtime source files among directory entries `names` (sorted): `xa_air_rt*.aln` except the generated template
/// shards, plus `xa_comp_mod.aln`, its `xa_comp_mod_*.aln` shards (trampolines, init program, runtime data labels),
/// and `xa_stdlib_embed.aln` (the embedded standard library functions); with `acr-p` (`--acr`) also the ACR runtime
/// sources `xa_acr_*.aln` except the routine-free `xa_acr_pass.aln`.
pub fn xac_debug_rt_names(names: Val, acr_p: bool, acc: XacStrlist) -> XacStrlist {
    if names.is_none() {
        acc
    } else {
        let n = head(names);
        xac_debug_rt_names(tail(names), acr_p, if (stringp(n) &&
                al_truthy(&(xac_str_ends_with_p(n, ".aln"))) &&
                ((n == "xa_comp_mod.aln") ||
                    al_truthy(&(xac_starts_with_p(n, "xa_comp_mod_"))) ||
                    (n == "xa_stdlib_embed.aln") ||
                    (al_truthy(&(acr_p)) &&
                        al_truthy(&(xac_starts_with_p(n, "xa_acr_"))) &&
                        (!(n == "xa_acr_pass.aln"))) ||
                    (al_truthy(&(xac_starts_with_p(n, "xa_air_rt"))) && (string_find(n, "_tmpl", 0) < 0)))) {
            xac_str_insert(n, acc)
        } else {
            acc
        })
    }
}

/// Runtime sources for `-g` line info as `(checkout-root . paths)`: those of `<checkout>/src` when the compiler is
/// `<checkout>/build/...`, else `(nil)` (runtime routines are then lined to a pseudo file).
// !caps: (!fs-ro !try)
pub fn xac_debug_rt_sources(cwd: String, compiler: String, acr_p: bool) -> Val {
    let root = xac_dirname(xac_dirname(xac_caller_path(cwd, compiler)));
    let src = xac_path_join(root, "src");
    let r = xa_try(
        (|| {
            sys_readdir(src)
        })
    );
    if (al_eq(al_at(r, 0), sym("ok")) && pairp(al_at(r, 1))) {
        cons(root, xac_abs_paths(src, xac_debug_rt_names(al_at(r, 1), acr_p, None), None))
    } else {
        vec![None]
    }
}

/// Alien list literal of strings.
pub fn xac_lisp_str_list(xs: XacStrlist, acc: XacStrlist) -> String {
    if xs.is_none() {
        concat("(", bytes_concat(reverse(acc)), ")")
    } else {
        xac_lisp_str_list(tail(xs), cons(concat((if acc.is_none() { "" } else { " " }), xac_lisp_str(head(xs))), acc))
    }
}

/// `-g` source description `(comp-dir program-sources runtime-sources prefix-maps runtime-root)`: the original entry
/// file (not its bundle or macro-expanded copy) and its imports, or the manifest's files, then the runtime sources,
/// the `--debug-prefix-map` pairs and the checkout root the runtime sources are named relative to.
// !caps: (!fs !exec !try)
pub fn xac_debug_parts(opts: XacOpts, compiler: String) -> Vec<Val> {
    let cwd = al_or(xac_current_dir(), || "/");
    let man = opts.get("manifest");
    let entry = xac_caller_path(cwd, al_or(xac_orig_label(opts, "file"), || (if al_truthy(&(man)) { man } else { "" })));
    let prog = if al_truthy(&(man)) {
        {
            let mr = xac_try_read_file(man);
            if al_truthy(&(head(mr))) {
                xac_abs_paths(cwd, xac_manifest_dup_paths(tail(mr), 0, xac_dirname(man), None), None)
            } else {
                None
            }
        }
    } else {
        cons(entry, xac_debug_import_paths(opts, cwd, entry))
    };
    let rt = xac_debug_rt_sources(cwd, compiler, (!opts.get("acr").is_none()));
    vec![cwd, prog, tail(rt), xac_debug_maps(opts.get("debug-prefix-map-rev"), None), head(rt)]
}

/// Alien list literal of `(old . new)` string pairs.
pub fn xac_lisp_pair_list(ps: Val, acc: XacStrlist) -> String {
    if ps.is_none() {
        concat("(", bytes_concat(reverse(acc)), ")")
    } else {
        xac_lisp_pair_list(tail(ps), cons(
            concat((if acc.is_none() { "" } else { " " }), "(", xac_lisp_str(head(head(ps))), " . ", xac_lisp_str(tail(head(ps))), ")"),
            acc
        ))
    }
}

/// The `-g` source description as the Alien source text `xa-compile-air-m4b-elf-dbg` takes.
// !caps: (!fs !exec !try)
pub fn xac_debug_spec(opts: XacOpts, compiler: String) -> String {
    let p = xac_debug_parts(opts, compiler);
    concat("(", xac_lisp_str(nth(0, p)), " ", xac_lisp_str_list(nth(1, p), None), " ", xac_lisp_str_list(nth(2, p), None), " ", xac_lisp_pair_list(nth(3, p), None), " ", (if (nth(4, p)).is_none() { "nil" } else { xac_lisp_str(nth(4, p)) }), ")")
}

/// Push the `-g` source description as `xa-compile-air-obj-cli` flags onto the reversed argv `acc` (unchanged for
/// nil): `--debug-comp-dir`, `--debug-src`, `--debug-rt` and `--debug-map` per entry, and `--debug-rt-root`.
pub fn xac_debug_obj_flags(parts: Val, acc: XacStrlist) -> XacStrlist {
    if parts.is_none() {
        acc
    } else {
        let a1 = xac_debug_push_each("--debug-rt", nth(2, parts), xac_debug_push_each("--debug-src", nth(1, parts), cons(nth(0, parts), cons("--debug-comp-dir", acc))));
        xac_push_opt_kv(
            xac_debug_push_each("--debug-map", xac_debug_map_strs(nth(3, parts), None), a1),
            "--debug-rt-root",
            nth(4, parts)
        )
    }
}

/// `OLD=NEW` strings of `(old . new)` pairs, in order.
pub fn xac_debug_map_strs(ps: Val, acc: XacStrlist) -> XacStrlist {
    if ps.is_none() {
        reverse(acc)
    } else {
        xac_debug_map_strs(tail(ps), cons(concat(head(head(ps)), "=", tail(head(ps))), acc))
    }
}

/// Push `flag path` for every path onto the reversed argv `acc`.
pub fn xac_debug_push_each(flag: String, paths: XacStrlist, acc: XacStrlist) -> XacStrlist {
    if paths.is_none() {
        acc
    } else {
        xac_debug_push_each(flag, tail(paths), cons(head(paths), cons(flag, acc)))
    }
}

/// True when an `--acr` ELF build needs the ACR options entry (`xa-acr-compile-elf-opts` / `-a64-elf-opts`): a `--caps`
/// other than `all`, `--check-contracts`, or `-g`; any other build keeps its byte-identical packed ACR entry.
pub fn xac_acr_opts_entry_p(opts: XacOpts) -> bool {
    let caps = opts.get("caps");
    (
        ((!caps.is_none()) && (!(caps == "all"))) ||
        (
            (!opts.get("check-contracts").is_none()) ||
            ((!opts.get("debug-spec").is_none()) || (!opts.get("opt-size").is_none()))
        )
    )
}

/// Argument S-expression of the ACR options entry: `(o2 preempt rt-qos caps contracts dbg)`, dbg being the
/// `xac-debug-spec` source description or nil.
pub fn xac_acr_opts_args(opts: XacOpts) -> String {
    let spec = opts.get("debug-spec");
    concat("(", xac_o2_sexp(opts), " ", (if al_truthy(&(opts.get("acr-coop"))) { "nil " } else { "t " }), (if al_truthy(&(opts.get("acr-rt-qos"))) { "t " } else { "nil " }), xac_lisp_str(al_map_get_or(opts, "caps", "all")), " ", (if al_truthy(&(opts.get("check-contracts"))) { "t " } else { "nil " }), (if spec.is_none() { "nil" } else { spec }), ")")
}

/// Add the ISA and optional DWARF spec to the arguments of the verified-only ELF entry.
// local
fn xac_air_verified_args(opts: XacOpts, is_a64: bool) -> String {
    let full = xac_air_full_prof_args(opts);
    concat((&full[0..al_wrap((full.len() - 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */), (if al_truthy(&(is_a64)) { " t " } else { " nil " }), al_or(opts.get("debug-spec"), || "nil"), ")")
}

/// Dispatch ELF compilation to the native backend, requiring a verified-only entry for --verify-ir.
// !caps: !exec
pub fn xac_run_elf_compile(opts: XacOpts, compiler: String, bin_path: String) -> Vec<Val> {
    if (al_truthy(&(xac_has_bad_ctrl_p(opts.get("caps")))) ||
        al_truthy(&(xac_has_bad_ctrl_p(opts.get("trace"))))) {
        vec![1, "", "unsafe control character in compiler option"]
    } else {
        let is_a64 = xac_a64_target_p(opts);
        let use_full = al_or(
            opts.get("profile"),
            || if (!opts.get("caps").is_none()) {
                true
            } else {
                if (!opts.get("check-contracts").is_none()) {
                    true
                } else {
                    if (!opts.get("trace").is_none()) {
                        true
                    } else {
                        (if (!opts.get("opt-size").is_none()) { true } else { opts.get("no-shake") })
                    }
                }
            }
        );
        let in_flags = xac_input_flags(opts);
        let tail0 = vec!["--out-elf", bin_path];
        let tail1 = (if al_truthy(&(opts.get("no-typecheck"))) { append(tail0, vec!["--no-typecheck"]) } else { (if al_truthy(&(opts.get("strict-types"))) { append(tail0, vec!["--strict-types"]) } else { tail0 }) });
        let lse_f = (if al_truthy(&(is_a64)) { xac_a64_lse_flag(opts) } else { None });
        let dp_f = (if al_truthy(&(is_a64)) { xac_a64_dotprod_flag(opts) } else { None });
        let verify_ir = opts.get("verify-ir");
        let fpc = opts.get("fp-contract");
        let extra = append(
            (if al_truthy(&(verify_ir)) { vec!["--verify-ir"] } else { None }),
            (if al_truthy(&(lse_f)) { vec![lse_f] } else { None }),
            (if al_truthy(&(dp_f)) { vec![dp_f] } else { None }),
            (if fpc.is_none() { None } else { vec![concat("--fp-contract=", fpc)] })
        );
        let tail_2 = (if al_truthy(&(extra)) { append(tail1, cons("--", extra)) } else { tail1 });
        let cmd = (if (al_truthy(&(opts.get("acr"))) && opts.get("acr-fastpath").is_none()) { {
            let coop = opts.get("acr-coop");
            let o2 = opts.get("o2");
            let base = (if (al_truthy(&(is_a64)) && al_truthy(&(coop))) { "xa-acr-compile-a64-elf-coop-packed" } else { (if (al_truthy(&(is_a64)) && al_truthy(&(o2))) { "xa-acr-compile-a64-elf-o2-packed" } else { (if al_truthy(&(is_a64)) { "xa-acr-compile-a64-elf-packed" } else { (if al_truthy(&(coop)) { "xa-acr-compile-elf-coop-packed" } else { (if al_truthy(&(o2)) { "xa-acr-compile-elf-o2-packed" } else { "xa-acr-compile-elf-packed" }) }) }) }) });
            let entry = (if al_truthy(&(opts.get("acr-rt-qos"))) { xac_acr_rt_qos_entry(base) } else { base });
            if al_truthy(&(xac_acr_opts_entry_p(opts))) {
                append(
                    vec![
                        compiler,
                        "--call",
                        (if al_truthy(&(is_a64)) { "xa-acr-compile-a64-elf-opts" } else { "xa-acr-compile-elf-opts" })
                    ],
                    in_flags,
                    vec!["--args", xac_acr_opts_args(opts)],
                    tail_2
                )
            } else {
                append(vec![compiler, "--call", entry], in_flags, tail_2)
            }
        } } else { (if al_truthy(&(verify_ir)) { append(
            vec![compiler, "--call", "xa-compile-air-elf-verified"],
            in_flags,
            vec!["--args", xac_air_verified_args(opts, is_a64)],
            tail_2
        ) } else { (if al_truthy(&(opts.get("debug-spec"))) { append(
            vec![
                compiler,
                "--call",
                (if al_truthy(&(is_a64)) { "xa-compile-air-a64-elf-dbg" } else { "xa-compile-air-m4b-elf-dbg" })
            ],
            in_flags,
            vec!["--args", xac_air_dbg_args(opts, opts.get("debug-spec"))],
            tail_2
        ) } else { (if al_truthy(&(use_full)) { append(
            vec![
                compiler,
                "--call",
                if al_truthy(&(is_a64)) {
                    "xa-compile-air-a64-to-elf-full-prof"
                } else {
                    "xa-compile-air-m4b-elf-full-prof"
                }
            ],
            in_flags,
            vec!["--args", xac_air_full_prof_args(opts)],
            tail_2
        ) } else { (if al_truthy(&(opts.get("o0"))) { append(
            vec![
                compiler,
                "--call",
                if al_truthy(&(is_a64)) {
                    "xa-compile-air-a64-to-elf-o0"
                } else {
                    "xa-compile-air-m4b-elf-o0"
                }
            ],
            in_flags,
            tail_2
        ) } else { (if al_truthy(&(opts.get("o2"))) { append(
            vec![
                compiler,
                "--call",
                if al_truthy(&(is_a64)) {
                    "xa-compile-air-a64-to-elf-o2"
                } else {
                    "xa-compile-air-m4b-elf-o2"
                }
            ],
            in_flags,
            tail_2
        ) } else { append(
            vec![
                compiler,
                "--call",
                if al_truthy(&(is_a64)) {
                    "xa-compile-air-a64-to-elf-packed"
                } else {
                    "xa-compile-air-m4b-elf-packed"
                }
            ],
            in_flags,
            tail_2
        ) }) }) }) }) }) });
        sys_exec(cmd, "")
    }
}

/// Read a little-endian unsigned 16-bit integer from byte string `s` at `off`.
// local
fn xac_elf_u16(s: String, off: i64) -> i64 {
    (al_at(s, off) | al_wrap((al_at(s, al_wrap((off + 1))) << 8)))
}

/// Read a little-endian unsigned 32-bit integer from byte string `s` at `off`.
// local
fn xac_elf_u32(s: String, off: i64) -> i64 {
    ((al_at(s, off) | al_wrap((al_at(s, al_wrap((off + 1))) << 8))) | (al_wrap((al_at(s, al_wrap((off + 2))) << 16)) | al_wrap((al_at(s, al_wrap((off + 3))) << 24))))
}

/// Read a little-endian 64-bit integer from byte string `s` at `off` (valid for file offsets, sizes, and user vaddrs).
// local
fn xac_elf_u64_lo(s: String, off: i64) -> i64 {
    (xac_elf_u32(s, off) + (xac_elf_u32(s, al_wrap((off + 4))) * 4294967296))
}

/// Return true when `rem` consecutive bytes of `s` starting at `off` are all zero.
// local
fn xac_elf_zeros_p(s: String, off: i64, rem: i64) -> bool {
    if (rem <= 0) {
        true
    } else if (!(al_at(s, off) == 0)) {
        None
    } else {
        xac_elf_zeros_p(s, al_wrap((off + 1)), al_wrap((rem - 1)))
    }
}

/// Match the 416-byte runtime global scalar layout around `rt_semi_size` (`33554432`) in RW PT_LOAD: 80 zero bytes, the
/// slot, zero `rt_multicore_active`/`rt_weak_swept`/`rt_node_id`, `rt_next_local_id` = 2, then 296 zero bytes (the
/// split-`.bss` scalars of a direct link, or the inline `rt_actor_buckets` zeros of an XAO link).
// local
fn xac_elf_semi_match_p(seg: String, pos: i64) -> bool {
    if (pos >= 80) {
        if (al_wrap((pos + 336)) <= seg.len()) {
            if (xac_elf_u32(seg, pos) == 33554432) {
                if (xac_elf_u32(seg, al_wrap((pos + 4))) == 0) {
                    if (xac_elf_u32(seg, al_wrap((pos + 32))) == 2) {
                        if (xac_elf_u32(seg, al_wrap((pos + 36))) == 0) {
                            if al_truthy(&(xac_elf_zeros_p(seg, al_wrap((pos - 80)), 80))) {
                                if al_truthy(&(xac_elf_zeros_p(seg, al_wrap((pos + 8)), 24))) {
                                    xac_elf_zeros_p(seg, al_wrap((pos + 40)), 296)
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

/// Scan 8-byte aligned offsets in RW PT_LOAD for a unique `rt_semi_size` structural match; returns offset or -1.
// local
fn xac_elf_find_semi_loop(seg: String, pos: i64, lim: i64, found: i64) -> i64 {
    if (pos > lim) {
        found
    } else if al_truthy(&(xac_elf_semi_match_p(seg, pos))) {
        if (found >= 0) {
            -1
        } else {
            xac_elf_find_semi_loop(seg, al_wrap((pos + 8)), lim, pos)
        }
    } else {
        xac_elf_find_semi_loop(seg, al_wrap((pos + 8)), lim, found)
    }
}

/// Locate `rt_semi_size` in RW PT_LOAD bytes `seg` (fast path at the canonical direct-link offset, else unique scan).
// local
fn xac_elf_find_semi(seg: String, is_a64: bool) -> i64 {
    let fast = (if al_truthy(&(is_a64)) { 1040 } else { 456 });
    if al_truthy(&(xac_elf_semi_match_p(seg, fast))) {
        fast
    } else {
        xac_elf_find_semi_loop(seg, 80, al_wrap((seg.len() - 336)), -1)
    }
}

/// Read the RW PT_LOAD bytes to search: the first page when the canonical slot matches there, else the whole
/// file-backed segment (XAO links place about 68 KiB of unit data ahead of the x86-64 runtime globals), up to 256 MiB.
// local
// !caps: !fs
fn xac_elf_semi_seg(fd: i64, rw_off: i64, rw_sz: i64, is_a64: bool) -> String {
    let head_2 = fd_pread(fd, (if (rw_sz > 4096) { 4096 } else { rw_sz }), rw_off);
    if ((rw_sz <= 4096) ||
        al_truthy(&(xac_elf_semi_match_p(head_2, (if al_truthy(&(is_a64)) { 1040 } else { 456 }))))) {
        head_2
    } else {
        fd_pread(fd, (if (rw_sz > 268435456) { 268435456 } else { rw_sz }), rw_off)
    }
}

/// Locate AArch64 `_start`'s default `movz x21, #64, lsl #16` (0xd2a00815) followed by x23=0, x22=1, cmp x22, x19.
// local
fn xac_elf_find_a64_movz(chunk: String, pos: i64) -> i64 {
    if (al_wrap((pos + 16)) > chunk.len()) {
        -1
    } else if ((xac_elf_u32(chunk, pos) == 3533703189) &&
        (xac_elf_u32(chunk, al_wrap((pos + 4))) == 3531603991) &&
        (xac_elf_u32(chunk, al_wrap((pos + 8))) == 3531604022) &&
        (xac_elf_u32(chunk, al_wrap((pos + 12))) == 3943891679)) {
        pos
    } else {
        xac_elf_find_a64_movz(chunk, al_wrap((pos + 4)))
    }
}

/// Scan ELF64 program headers to find the RX PT_LOAD `(p_offset . p_vaddr)` and RW PT_LOAD `(p_offset . p_filesz)`.
// local
fn xac_elf_scan_phdrs(ph: String, idx: i64, phnum: i64, phent: i64, rx: Val, rw: Val) -> (Val, Val) {
    if (idx >= phnum) {
        cons(rx, rw)
    } else {
        let off = al_wrap((idx * phent));
        let ptype = xac_elf_u32(ph, off);
        let pflags = xac_elf_u32(ph, al_wrap((off + 4)));
        let poff = xac_elf_u64_lo(ph, al_wrap((off + 8)));
        let pvaddr = xac_elf_u64_lo(ph, al_wrap((off + 16)));
        let pfsz = xac_elf_u64_lo(ph, al_wrap((off + 32)));
        let rx1 = (if (rx.is_none() && (ptype == 1) && (!((pflags & 1) == 0))) { cons(poff, pvaddr) } else { rx });
        let rw1 = (if (rw.is_none() && (ptype == 1) && (!((pflags & 2) == 0))) { cons(poff, pfsz) } else { rw });
        xac_elf_scan_phdrs(ph, al_wrap((idx + 1)), phnum, phent, rx1, rw1)
    }
}

/// Clamp and align compile-time `--gc-size` into `[65536, 1073741824]` (4 KiB on x86-64, 64 KiB on AArch64).
// local
fn xac_clamp_elf_gc_size(raw: String, is_a64: bool) -> i64 {
    let v0 = xac_parse_uint(raw);
    let v1 = (if v0.is_none() { 65536 } else { (if (v0 < 65536) { 65536 } else { (if (v0 > 1073741824) { 1073741824 } else { v0 }) }) });
    let v2 = if al_truthy(&(is_a64)) {
        (al_wrap((v1 + 65535)) & -65536)
    } else {
        (al_wrap((v1 + 4095)) & -4096)
    };
    if (v2 > 1073741824) {
        1073741824
    } else {
        v2
    }
}

/// Patch an open ELF64 executable fd in place with compile-time `--gc-size` (x86-64 `rt_semi_size`, AArch64 `rt_semi_size` + `_start` x21).
// local
// !caps: !fs
fn xac_patch_elf_gc_size_fd(fd: i64, gcsz_s: String) -> XacResult<String> {
    let hdr = fd_pread(fd, 64, 0);
    if ((hdr.len() < 64) ||
        (!(al_at(hdr, 0) == 127)) ||
        (!(al_at(hdr, 1) == 69)) ||
        (!(al_at(hdr, 2) == 76)) ||
        (!(al_at(hdr, 3) == 70)) ||
        (!(al_at(hdr, 4) == 2))) {
        cons(None, "cannot apply --gc-size: output is not an ELF64 executable")
    } else {
        let mach = xac_elf_u16(hdr, 18);
        let is_a64 = (mach == 183);
        let e_entry = xac_elf_u64_lo(hdr, 24);
        let phoff = xac_elf_u64_lo(hdr, 32);
        let phent = xac_elf_u16(hdr, 54);
        let phnum = xac_elf_u16(hdr, 56);
        if (((!(mach == 62)) && (!al_truthy(&(is_a64)))) || (phent < 56) || (phnum <= 0) || (phnum > 64)) {
            cons(None, "cannot apply --gc-size: unsupported ELF64 header layout")
        } else {
            let ph = fd_pread(fd, al_wrap((phent * phnum)), phoff);
            let segs = if (ph.len() < al_wrap((phent * phnum))) {
                cons(None, None)
            } else {
                xac_elf_scan_phdrs(ph, 0, phnum, phent, None, None)
            };
            let rx = head(segs);
            let rw = tail(segs);
            if (rx.is_none() || rw.is_none()) {
                cons(None, "cannot apply --gc-size: missing ELF64 PT_LOAD segments")
            } else {
                let rw_off = head(rw);
                let rw_sz = tail(rw);
                let semi_rel = xac_elf_find_semi(xac_elf_semi_seg(fd, rw_off, rw_sz, is_a64), is_a64);
                if (semi_rel < 0) {
                    cons(None, "cannot apply --gc-size: rt_semi_size slot not found in ELF64 image")
                } else {
                    let sz = xac_clamp_elf_gc_size(gcsz_s, is_a64);
                    let sz_bytes = bytes_concat(vec![bytes_u32((sz & 4294967295)), bytes_u32(0)]);
                    let w1 = fd_pwrite(fd, sz_bytes, al_wrap((rw_off + semi_rel)));
                    if (!(w1 == 8)) {
                        cons(None, "cannot apply --gc-size: failed writing rt_semi_size")
                    } else if (!al_truthy(&(is_a64))) {
                        cons(true, "")
                    } else {
                        let entry_off = al_wrap((head(rx) + al_wrap((e_entry - tail(rx)))));
                        let chunk = fd_pread(fd, 256, entry_off);
                        let mrel = (if (xac_elf_find_a64_movz(chunk, 56) == 56) { 56 } else { xac_elf_find_a64_movz(chunk, 0) });
                        if (mrel < 0) {
                            cons(None, "cannot apply --gc-size: AArch64 _start nursery immediate not found")
                        } else {
                            let k = (sz >> 16);
                            let insn = (3533701141 | al_wrap(((k & 65535) << 5)));
                            let w2 = fd_pwrite(fd, bytes_u32(insn), al_wrap((entry_off + mrel)));
                            if (w2 == 4) {
                                cons(true, "")
                            } else {
                                cons(None, "cannot apply --gc-size: failed writing AArch64 _start nursery immediate")
                            }
                        }
                    }
                }
            }
        }
    }
}

/// Propagate compile-time `--gc-size` into a staged ELF64 executable without altering file permissions.
/// Uses portable `fd-open` flags 66 = O_RDWR (2) | O_NOFOLLOW (64) (`O_CREAT` is bit 4 in `rt_w1f_flags`).
// !caps: (!fs !try)
pub fn xac_patch_elf_gc_size(bin_path: String, gcsz_s: String) -> XacResult<String> {
    let fd = fd_open(bin_path, 66, 0);
    if (fd < 0) {
        cons(None, concat("cannot open staged ELF for --gc-size propagation: ", bin_path))
    } else {
        let tr = xa_try(
            (|| -> XacResult<String> {
                xac_patch_elf_gc_size_fd(fd, gcsz_s)
            })
        );
        let _cl = fd_close(fd);
        if al_eq(al_at(tr, 0), sym("ok")) {
            al_at(tr, 1)
        } else {
            cons(None, concat("failed applying --gc-size to ELF64 output: ", (al_at(tr, 1)).to_string()))
        }
    }
}

/// Clamp and align compile-time `--gc-max-heap` into `[65536, 4294967296]` and return 4 KiB units `16..1048576`.
// local
fn xac_clamp_elf_max_heap_4k(raw: String, is_a64: bool) -> i64 {
    let v0 = xac_parse_uint(raw);
    let v1 = (if v0.is_none() { 65536 } else { (if (v0 < 65536) { 65536 } else { (if (v0 > 4294967296) { 4294967296 } else { v0 }) }) });
    let v2 = if al_truthy(&(is_a64)) {
        (al_wrap((v1 + 16383)) & -16384)
    } else {
        (al_wrap((v1 + 4095)) & -4096)
    };
    let v3 = (if (v2 > 4294967296) { 4294967296 } else { v2 });
    (v3 >> 12)
}

/// Scan ELF64 program headers for the first executable PT_LOAD segment `(p_offset . p_filesz)`, or nil.
// local
fn xac_elf_find_rx_span(ph: String, idx: i64, phnum: i64, phent: i64) -> Val {
    if (idx >= phnum) {
        None
    } else {
        let off = al_wrap((idx * phent));
        let ptype = xac_elf_u32(ph, off);
        let pflags = xac_elf_u32(ph, al_wrap((off + 4)));
        if ((ptype == 1) && (!((pflags & 1) == 0))) {
            cons(xac_elf_u64_lo(ph, al_wrap((off + 8))), xac_elf_u64_lo(ph, al_wrap((off + 32))))
        } else {
            xac_elf_find_rx_span(ph, al_wrap((idx + 1)), phnum, phent)
        }
    }
}

/// Find a unique paired `rt_w1s_baked_max_heap` constant pair (`n1` followed by `n2` within `[min-gap, max-gap]`) in `seg`.
/// Returns offset (>= 0), -1 if dead-stripped (zero matches), or -2 if ambiguous (multiple matches).
// local
fn xac_elf_find_mh_loop(seg: String, n1: String, n2: String, min_gap: i64, max_gap: i64, align4: bool, pos: i64, found: i64) -> i64 {
    let p = string_find(seg, n1, pos);
    if (p < 0) {
        found
    } else {
        let hi = al_wrap((p + max_gap));
        let hi_c = (if (hi > seg.len()) { seg.len() } else { hi });
        let lo = al_wrap((p + min_gap));
        let ok = (
            ((!al_truthy(&(align4))) || ((p & 3) == 0)) &&
            (
                (lo < hi_c) &&
                ((string_find(seg, n2, lo) >= lo) && (string_find(seg, n2, lo) <= al_wrap((hi_c - n2.len()))))
            )
        );
        if (al_truthy(&(ok)) && (found >= 0)) {
            -2
        } else if al_truthy(&(ok)) {
            xac_elf_find_mh_loop(seg, n1, n2, min_gap, max_gap, align4, al_wrap((p + 1)), p)
        } else {
            xac_elf_find_mh_loop(seg, n1, n2, min_gap, max_gap, align4, al_wrap((p + 1)), found)
        }
    }
}

/// Patch an open ELF64 executable fd in place with compile-time `--gc-max-heap` in `rt_w1s_baked_max_heap`.
// local
// !caps: !fs
fn xac_patch_elf_max_heap_fd(fd: i64, gcmh_s: String) -> XacResult<String> {
    let hdr = fd_pread(fd, 64, 0);
    if ((hdr.len() < 64) ||
        (!(al_at(hdr, 0) == 127)) ||
        (!(al_at(hdr, 1) == 69)) ||
        (!(al_at(hdr, 2) == 76)) ||
        (!(al_at(hdr, 3) == 70)) ||
        (!(al_at(hdr, 4) == 2))) {
        cons(None, "cannot apply --gc-max-heap: output is not an ELF64 executable")
    } else {
        let mach = xac_elf_u16(hdr, 18);
        let is_a64 = (mach == 183);
        let phoff = xac_elf_u64_lo(hdr, 32);
        let phent = xac_elf_u16(hdr, 54);
        let phnum = xac_elf_u16(hdr, 56);
        if (((!(mach == 62)) && (!al_truthy(&(is_a64)))) || (phent < 56) || (phnum <= 0) || (phnum > 64)) {
            cons(None, "cannot apply --gc-max-heap: unsupported ELF64 header layout")
        } else {
            let ph = fd_pread(fd, al_wrap((phent * phnum)), phoff);
            let rx = if (ph.len() < al_wrap((phent * phnum))) {
                None
            } else {
                xac_elf_find_rx_span(ph, 0, phnum, phent)
            };
            if rx.is_none() {
                cons(None, "cannot apply --gc-max-heap: missing executable PT_LOAD segment")
            } else {
                let rx_off = head(rx);
                let rx_sz = (if (tail(rx) > 134217728) { 134217728 } else { tail(rx) });
                let seg = fd_pread(fd, rx_sz, rx_off);
                let raw4k = xac_clamp_elf_max_heap_4k(gcmh_s, is_a64);
                let n1 = if al_truthy(&(is_a64)) {
                    bytes_concat(vec![bytes_u32(3531604000), bytes_u32(4071271072), bytes_u32(4073302272), bytes_u32(4074850912)])
                } else {
                    bytes_concat(vec![bytes_byte(72), bytes_byte(184), bytes_u32(1431633921), bytes_u32(173231432)])
                };
                let n2 = if al_truthy(&(is_a64)) {
                    bytes_concat(vec![bytes_u32(3531604032), bytes_u32(4071271072), bytes_u32(4073302272), bytes_u32(4074850912)])
                } else {
                    bytes_concat(vec![bytes_byte(72), bytes_byte(184), bytes_u32(1431633922), bytes_u32(173231432)])
                };
                let pos = xac_elf_find_mh_loop(seg, n1, n2, (if al_truthy(&(is_a64)) { 16 } else { 10 }), (if al_truthy(&(is_a64)) { 44 } else { 36 }), is_a64, 0, -1);
                if (pos == -1) {
                    cons(true, "")
                } else if (pos < 0) {
                    cons(None, "cannot apply --gc-max-heap: ambiguous rt_w1s_baked_max_heap site")
                } else if al_truthy(&(is_a64)) {
                    let i0 = (3531603968 | al_wrap(((raw4k & 65535) << 5)));
                    let i1 = (4070572032 | al_wrap((((raw4k >> 16) & 65535) << 5)));
                    let w = fd_pwrite(fd, bytes_concat(vec![bytes_u32(i0), bytes_u32(i1)]), al_wrap((rx_off + pos)));
                    if (w == 8) {
                        cons(true, "")
                    } else {
                        cons(None, "cannot apply --gc-max-heap: failed patching AArch64 cap")
                    }
                } else {
                    let w = fd_pwrite(fd, bytes_u32(raw4k), al_wrap((rx_off + al_wrap((pos + 2)))));
                    if (w == 4) {
                        cons(true, "")
                    } else {
                        cons(None, "cannot apply --gc-max-heap: failed patching x86-64 cap")
                    }
                }
            }
        }
    }
}

/// Propagate compile-time `--gc-max-heap` into a staged ELF64 executable without altering file permissions.
// !caps: (!fs !try)
pub fn xac_patch_elf_max_heap(bin_path: String, gcmh_s: String) -> XacResult<String> {
    let fd = fd_open(bin_path, 66, 0);
    if (fd < 0) {
        cons(None, concat("cannot open staged ELF for --gc-max-heap propagation: ", bin_path))
    } else {
        let tr = xa_try(
            (|| -> XacResult<String> {
                xac_patch_elf_max_heap_fd(fd, gcmh_s)
            })
        );
        let _cl = fd_close(fd);
        if al_eq(al_at(tr, 0), sym("ok")) {
            al_at(tr, 1)
        } else {
            cons(None, concat("failed applying --gc-max-heap to ELF64 output: ", (al_at(tr, 1)).to_string()))
        }
    }
}

/// Invoke ELF compilation, verify the non-empty staged regular output file via lstat, and publish it with known byte size.
// !caps: (!io !fs !exec !try)
pub fn xac_build_elf_as(opts: XacOpts, compiler: String, bin_path: String, bname: String, t0: i64, emit_ok: bool) -> i64 {
    let ex = xac_run_elf_compile(if al_truthy(&(opts.get("debug-info"))) {
        map_put(opts, "debug-spec", xac_debug_spec(opts, compiler))
    } else {
        opts
    }, compiler, bin_path);
    let rc = nth(0, ex);
    let out = nth(1, ex);
    let err = nth(2, ex);
    if (!(rc == 0)) {
        xac_emit_build_fail(opts, out, err, rc, "compiler failed", t0)
    } else {
        let st = xac_try_lstat(bin_path);
        if (st.is_none() ||
            al_truthy(&(nth(3, st))) ||
            (!((nth(2, st) & 61440) == 32768)) ||
            (nth(0, st) <= 0)) {
            if al_truthy(&(opts.get("json"))) {
                xac_emit_json_err("compile", xac_pick_err_msg(out, err, "compiler produced no output"), 1, t0)
            } else {
                xac_forward_io(out, err);
                xac_err("compiler produced no output")
            }
        } else {
            let gcsz_s = opts.get("gc-size");
            let gcmh_s = opts.get("gc-max-heap");
            let pr0 = if al_truthy(&(xac_pos_uint_str(gcsz_s))) {
                xac_patch_elf_gc_size(bin_path, gcsz_s)
            } else {
                cons(true, "")
            };
            let pr = if (al_truthy(&(head(pr0))) && al_truthy(&(xac_pos_uint_str(gcmh_s)))) {
                xac_patch_elf_max_heap(bin_path, gcmh_s)
            } else {
                pr0
            };
            if head(pr).is_none() {
                xac_err_opts(opts, "compile", tail(pr), 1, t0)
            } else {
                xac_finish_build_sized(opts, bin_path, bname, err, t0, emit_ok, nth(0, st))
            }
        }
    }
}

/// Compile an Alien source or manifest to an x86-64 ELF64 binary under the `x86-64` backend label.
// !caps: (!io !fs !exec !try)
pub fn xac_build_elf(opts: XacOpts, compiler: String, bin_path: String, t0: i64, emit_ok: bool) -> i64 {
    xac_build_elf_as(opts, compiler, bin_path, "x86-64", t0, emit_ok)
}

/// Check whether the requested build options are eligible for the warm AF_UNIX background compile daemon
/// (x86-64-linux ELF, without --out-obj/--link-*, XAO, `--gc-size`, `--gc-max-heap`, or profiling).
pub fn xac_fast_eligible_p(opts: XacOpts) -> bool {
    (
        (!opts.get("fast").is_none()) &&
        (
            (!al_truthy(&(xac_non_x64_target_p(opts)))) &&
            (
                (!al_truthy(&(xac_obj_mode_p(opts)))) &&
                (
                    opts.get("emit-air").is_none() &&
                    (
                        opts.get("emit-air-l").is_none() &&
                        (
                            opts.get("xao-cache").is_none() &&
                            (
                                opts.get("gc-size").is_none() &&
                                (
                                    opts.get("gc-max-heap").is_none() &&
                                    (
                                        opts.get("verify-ir").is_none() &&
                                        (
                                            opts.get("opt-size").is_none() &&
                                            (
                                                (!(opts.get("fp-contract") == "fast")) &&
                                                (opts.get("profile").is_none() && opts.get("debug-info").is_none())
                                            )
                                        )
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

/// Resolve the caller's physical working directory via getcwd(2) under xa-try, returning nil on failure.
// !caps: (!fs-ro !try)
pub fn xac_current_dir() -> Val {
    let r = xa_try(
        (|| {
            sys_getcwd()
        })
    );
    if (al_eq(al_at(r, 0), sym("ok")) && al_truthy(&(xac_abs_path_p(al_at(r, 1))))) {
        al_at(r, 1)
    } else {
        None
    }
}

/// Absolutize a relative path against the caller's working directory for daemon IPC requests.
pub fn xac_caller_path(cwd: Val, path: String) -> String {
    if al_truthy(&(xac_abs_path_p(path))) {
        path
    } else {
        xac_path_join(cwd, path)
    }
}

/// Attempt a warm AF_UNIX compile-v2 RPC against a fingerprint-verified daemon, returning nil to fall back to cold compile.
/// Requests carry the explicit `--no-typecheck` slot (14 elements) and shake unless `--no-shake`, mirroring the cold
/// `xa-compile-air-m4b-*` entries.
// !caps: (!fs !exec !try)
pub fn xac_try_build_fast(opts: XacOpts, compiler: String, bin_path: String) -> bool {
    let man = opts.get("manifest");
    let src = (if al_truthy(&(man)) { man } else { opts.get("file") });
    let cwd = xac_current_dir();
    let caps = al_map_get_or(opts, "caps", "all");
    let trace = opts.get("trace");
    if (cwd.is_none() ||
        al_truthy(&(xac_has_bad_ctrl_p(src))) ||
        al_truthy(&(xac_has_bad_ctrl_p(cwd))) ||
        al_truthy(&(xac_has_bad_ctrl_p(bin_path))) ||
        al_truthy(&(xac_has_bad_ctrl_p(caps))) ||
        al_truthy(&(xac_has_bad_ctrl_p(trace)))) {
        None
    } else {
        let endpoint = xac_daemon_client_endpoint(opts, compiler);
        if head(endpoint).is_none() {
            None
        } else {
            let sock = head(tail(endpoint));
            let fingerprint = tail(tail(endpoint));
            if (!(al_truthy(&(xac_daemon_matches_p(sock, fingerprint))))) {
                None
            } else {
                let no_tc_part = (if al_truthy(&(opts.get("no-typecheck"))) { " t" } else { (if al_truthy(&(opts.get("strict-types"))) { " strict" } else { " nil" }) });
                let shk = opts.get("no-shake").is_none();
                let req = bytes_concat(
                    vec![
                        "(compile-v2 ",
                        xac_lisp_str(xac_caller_path(cwd, src)),
                        " ",
                        xac_lisp_str(xac_caller_path(cwd, bin_path)),
                        " ",
                        xac_lisp_str(caps),
                        " ",
                        (if al_truthy(&(shk)) { "t" } else { "nil" }),
                        " t ",
                        (if al_truthy(&(opts.get("o2"))) { "t" } else { "nil" }),
                        " ",
                        (if al_truthy(&(opts.get("check-contracts"))) { "t" } else { "nil" }),
                        " ",
                        (if al_truthy(&(trace)) { xac_lisp_str(trace) } else { "nil" }),
                        " ",
                        (if al_truthy(&(man)) { "t" } else { "nil" }),
                        " nil ",
                        xac_lisp_str(fingerprint),
                        " ",
                        xac_lisp_str(cwd),
                        no_tc_part,
                        ")"
                    ]
                );
                let res = xac_ux_rpc(sock, req, "30s", "30000");
                if al_truthy(&(head(res))) {
                    if al_truthy(&(xac_starts_with_p(tail(res), "OK "))) {
                        xac_regular_file_p(bin_path)
                    } else {
                        None
                    }
                } else {
                    None
                }
            }
        }
    }
}

/// Locate an external host tool (qemu) in standard system bin dirs or an owner-, mode- and ancestor-verified
/// ~/.local/bin (`xac-sh-trust-fns`); the bare name when neither has it.
// !caps: !exec
pub fn xac_resolve_ext_bin(name: String) -> String {
    let sh_cmd = concat(xac_sh_trust_fns(), "; case \"$1\" in ''|.|*/*|*..*) exit 1;; esac; for d in /usr/bin /bin /usr/local/bin; do p=\"$d/$1\"; if [ -f \"$p\" ] && [ -x \"$p\" ]; then printf '%s' \"$p\"; exit 0; fi; done; nl='\n'; case \"$HOME\" in /*) case \"$HOME\" in */..|*/../*|*\"$nl\"*) ;; *) p=\"$HOME/.local/bin/$1\"; if [ -f \"$p\" ] && [ -x \"$p\" ] && chk \"$HOME/.local/bin\" && chk \"$p\" && chk_hit \"$p\"; then printf '%s' \"$p\"; exit 0; fi ;; esac ;; esac");
    let ex = sys_exec(vec!["/bin/sh", "-c", sh_cmd, "_", name], "");
    let p = (if (head(ex) == 0) { head(tail(ex)) } else { "" });
    if (p.len() > 0) {
        p
    } else {
        name
    }
}

/// Execute the built binary's --run/--call entrypoint (or direct standalone execution for --acr without --bin),
/// applying optional ALIEN_ACR_WORKERS and qemu-aarch64 emulation, and cleaning up temporary executables afterward.
// !caps: (!io !fs !exec !try)
pub fn xac_run_built(opts: XacOpts, bin_path: String, tmp_bin: bool, used_backend: String, t0: i64) -> i64 {
    let run_fn = opts.get("run");
    let acr_auto_run = if al_truthy(&(opts.get("acr"))) {
        (if al_truthy(&(tmp_bin)) { run_fn.is_none() } else { None })
    } else {
        None
    };
    if (run_fn.is_none() && (!al_truthy(&(acr_auto_run)))) {
        if al_truthy(&(tmp_bin)) {
            xac_safe_unlink(bin_path);
        }
        0
    } else {
        let need_qemu = if al_truthy(&(opts.get("acr"))) {
            if al_truthy(&(xac_a64_target_p(opts))) {
                (!al_truthy(&(xac_jit_host_a64_p())))
            } else {
                None
            }
        } else {
            None
        };
        let qbin = (if al_truthy(&(need_qemu)) { xac_jit_find_qemu() } else { None });
        if (al_truthy(&(need_qemu)) && qbin.is_none()) {
            if al_truthy(&(tmp_bin)) {
                xac_safe_unlink(bin_path);
            }
            xac_err_opts(
                opts,
                "run",
                "--acr --target aarch64-linux execution requires qemu-aarch64 (not found)",
                1,
                t0
            )
        } else {
            let exe_path = (if al_truthy(&(need_qemu)) { xac_jit_abs_comp(bin_path) } else { xac_explicit_path(bin_path) });
            let base_cmd = (if run_fn.is_none() { vec![exe_path] } else { vec![exe_path, "--call", run_fn] });
            let cmd0 = xac_append_run_flags(base_cmd, opts);
            let cmd1 = (if al_truthy(&(need_qemu)) { cons(qbin, cmd0) } else { cmd0 });
            let acr_w = opts.get("acr-workers");
            let cmd = if (!acr_w.is_none()) {
                cons(
                    "/bin/sh",
                    cons(
                        "-c",
                        cons(
                            "ALIEN_ACR_WORKERS=\"$1\"; shift; export ALIEN_ACR_WORKERS; exec \"$@\"",
                            cons("alien-acr", cons(acr_w, cmd1))
                        )
                    )
                )
            } else {
                cmd1
            };
            let ex = sys_exec(cmd, "");
            let rc = nth(0, ex);
            let out = nth(1, ex);
            let err = nth(2, ex);
            let nrc = xac_norm_rc(rc);
            if al_truthy(&(opts.get("json"))) {
                if (rc == 0) {
                    print(
                        bytes_concat(
                            vec![
                                "{\"ok\":true,\"stage\":\"run\",\"bin\":",
                                xac_json_str((if al_truthy(&(tmp_bin)) { "" } else { bin_path })),
                                ",\"backend\":",
                                xac_json_str(used_backend),
                                ",\"stdout\":",
                                xac_json_str(out),
                                ",\"stderr\":",
                                xac_json_str(err),
                                ",\"rc\":0,\"ms\":",
                                xac_format_ms((sys_time_ns() - t0)),
                                "}"
                            ]
                        )
                    );
                } else {
                    xac_emit_json_err("run", xac_pick_err_msg(out, err, "program exited with non-zero status"), nrc, t0);
                }
            } else {
                xac_forward_io(out, err);
            }
            if al_truthy(&(tmp_bin)) {
                xac_safe_unlink(bin_path);
            }
            nrc
        }
    }
}

/// Check whether --acr builds an object: Apple Mach-O, Android ELF64, or an x86-64-linux / aarch64-linux ELF64 object.
pub fn xac_acr_obj_target_p(opts: XacOpts) -> bool {
    al_or(
        xac_apple_target_p(opts),
        || al_or(
            xac_android_target_p(opts),
            || if al_truthy(&(al_or(xac_effective_lib_p(opts), || xac_obj_mode_p(opts)))) {
                (if (xac_target_name(opts) == "x86-64-linux") { true } else { xac_a64_target_p(opts) })
            } else {
                None
            }
        )
    )
}

/// Object format named in --acr object diagnostics ("a Mach-O" on Apple, "an ELF64" on Android).
pub fn xac_acr_obj_kind(opts: XacOpts) -> String {
    if al_truthy(&(xac_apple_target_p(opts))) {
        "a Mach-O"
    } else {
        "an ELF64"
    }
}

/// Compiler argv for an Apple or Android --acr object: the AArch64 ACR object compiler (Mach-O with the kqueue reactor on
/// Apple, ELF64 with the Linux epoll reactor and Bionic pthreads on aarch64-linux-android) or the tc-r15 x86-64 ACR
/// object compiler (x86-64-linux-android). iOS targets always build a library, like the stock object path.
pub fn xac_apple_acr_obj_argv(opts: XacOpts, compiler: String, obj_path: String) -> XacStrlist {
    let entry = if ((xac_target_name(opts) == "x86-64-linux-android") || (xac_target_name(opts) == "x86-64-linux")) {
        "xa-acr-compile-x64-obj-cli"
    } else {
        "xa-acr-compile-a64-obj-cli"
    };
    let r_base = reverse(vec![compiler, "--call", entry]);
    let r_tc = xac_push_opt_flag(r_base, "--strict-types", opts.get("strict-types"));
    let r0 = append(vec![obj_path, "--out-obj", xac_target_name(opts), "--target", "--"], r_tc);
    let r1 = xac_push_opt_flag(r0, "--lib", xac_effective_lib_p(opts));
    let r1f = xac_push_opt_flag(r1, "--freestanding", opts.get("freestanding"));
    let r2 = xac_push_opt_kv(r1f, "--lib-prefix", opts.get("lib-prefix"));
    let r2a = xac_push_opt_kv(r2, "--gc-size", opts.get("gc-size"));
    let r2b = xac_push_opt_kv(r2a, "--emit-header", opts.get("emit-header"));
    let r2c = xac_push_opt_kv(r2b, "--emit-modulemap", opts.get("emit-modulemap"));
    let r2s = xac_push_opt_flag(r2c, "--strict-c-abi", opts.get("strict-c-abi"));
    let lse_f = (if al_truthy(&(xac_any_a64_target_p(opts))) { xac_a64_lse_flag(opts) } else { None });
    let dp_f = (if al_truthy(&(xac_any_a64_target_p(opts))) { xac_a64_dotprod_flag(opts) } else { None });
    let r2d0 = (if (!lse_f.is_none()) { cons(lse_f, r2s) } else { r2s });
    let r2d = (if (!dp_f.is_none()) { cons(dp_f, r2d0) } else { r2d0 });
    let fpc = opts.get("fp-contract");
    let r2e = (if fpc.is_none() { r2d } else { cons(concat("--fp-contract=", fpc), r2d) });
    let r3 = cons(xac_opt_flag(opts), r2e);
    let r4 = xac_push_opt_kv(r3, "--file", opts.get("file"));
    reverse(r4)
}

/// Build deterministic compiler argv for --out-obj compilation (and --link-* temp object emission).
pub fn xac_obj_compile_argv(opts: XacOpts, compiler: String, obj_path: String) -> XacStrlist {
    if (al_truthy(&(opts.get("acr"))) && al_truthy(&(xac_acr_obj_target_p(opts)))) {
        xac_apple_acr_obj_argv(opts, compiler, obj_path)
    } else {
        xac_stock_obj_compile_argv(opts, compiler, obj_path)
    }
}

/// Build the stock-runtime compiler argv for --out-obj compilation.
pub fn xac_stock_obj_compile_argv(opts: XacOpts, compiler: String, obj_path: String) -> XacStrlist {
    let r0 = reverse(
        vec![
            compiler,
            "--call",
            "xa-compile-air-obj-cli",
            "--",
            "--target",
            xac_target_name(opts),
            "--out-obj",
            obj_path
        ]
    );
    let r1 = xac_push_opt_flag(r0, "--lib", xac_effective_lib_p(opts));
    let r1f = xac_push_opt_flag(r1, "--freestanding", opts.get("freestanding"));
    let r1t = xac_push_opt_kv(r1f, "--lib-tc", opts.get("lib-tc"));
    let r2 = xac_push_opt_kv(r1t, "--lib-prefix", opts.get("lib-prefix"));
    let r3a = xac_push_opt_kv(r2, "--emit-header", opts.get("emit-header"));
    let r3 = xac_push_opt_kv(r3a, "--emit-modulemap", opts.get("emit-modulemap"));
    let r4 = xac_push_opt_kv(r3, "--minos", opts.get("minos"));
    let r5 = xac_push_opt_kv(r4, "--sdk-version", opts.get("sdk-version"));
    let r5a = xac_push_opt_kv(r5, "--gc-size", opts.get("gc-size"));
    let r6 = cons(xac_opt_flag(opts), r5a);
    let r7 = xac_push_opt_kv(r6, "--caps", opts.get("caps"));
    let r8 = (if al_truthy(&(opts.get("no-typecheck"))) { cons("--no-typecheck", r7) } else { (if al_truthy(&(opts.get("strict-types"))) { cons("--strict-types", r7) } else { r7 }) });
    let r9 = cons((if al_truthy(&(opts.get("no-shake"))) { "--no-shake" } else { "--shake" }), r8);
    let r10 = xac_push_opt_flag(
        xac_push_opt_flag(
            xac_push_opt_flag(
                xac_push_opt_flag(r9, "--strict-c-abi", opts.get("strict-c-abi")),
                "--win64-leaf-tier2",
                opts.get("win64-leaf-tier2")
            ),
            "--check-contracts",
            opts.get("check-contracts")
        ),
        "--verify-ir",
        opts.get("verify-ir")
    );
    let lse_f = xac_a64_lse_flag(opts);
    let dp_f = xac_a64_dotprod_flag(opts);
    let r10l = (if (!lse_f.is_none()) { cons(lse_f, r10) } else { r10 });
    let r10a = xac_push_wasm_flags(opts, (if (!dp_f.is_none()) { cons(dp_f, r10l) } else { r10l }));
    let fpc = opts.get("fp-contract");
    let r10b = (if fpc.is_none() { r10a } else { cons(concat("--fp-contract=", fpc), r10a) });
    let man = opts.get("manifest");
    let r10c = xac_push_opt_kv(
        xac_push_opt_kv(r10b, "--mod-cache", opts.get("_mc-dir")),
        "--mod-cache-comp-fp",
        opts.get("_mc-comp-fp")
    );
    let r11 = if (!man.is_none()) {
        xac_push_opt_kv(r10c, "--aln-manifest", man)
    } else {
        xac_push_opt_kv(r10c, "--file", opts.get("file"))
    };
    reverse(xac_debug_obj_flags(opts.get("debug-parts"), r11))
}

/// Prefix each item in a reversed list with pfx in original CLI order (e.g. "-L" or "-l").
pub fn xac_prefix_link_args_loop(items: XacStrlist, pfx: String, acc: XacStrlist) -> XacStrlist {
    if items.is_none() {
        acc
    } else {
        xac_prefix_link_args_loop(tail(items), pfx, cons(concat(pfx, head(items)), acc))
    }
}

/// Locate a host linking tool (cc or ar) in vetted system/user directories, returning its path or nil.
// !caps: (!fs-ro !exec !try)
pub fn xac_find_host_bin(name: String) -> Val {
    xac_jit_find_qemu_one(name)
}

/// Return the Android NDK clang driver name for the selected target and --android-api (e.g. aarch64-linux-android26-clang).
pub fn xac_android_clang_name(opts: XacOpts) -> String {
    let arch = (if (opts.get("target") == "x86-64-linux-android") { "x86_64" } else { "aarch64" });
    concat(arch, "-linux-android", xac_android_api(opts), "-clang")
}

/// Probe one NDK root env var for toolchains/llvm/prebuilt/linux-x86_64/bin/<name>, returning a vetted path or nil.
// !caps: (!fs-ro !exec !try)
pub fn xac_ndk_env_probe(var: String, name: String) -> Val {
    let root = xac_getenv(var);
    if (root.is_none() || (root.len() == 0) || (!al_truthy(&(xac_abs_path_p(root))))) {
        None
    } else {
        let p = xac_path_join(root, concat("toolchains/llvm/prebuilt/linux-x86_64/bin/", name));
        if (al_truthy(&(xac_regular_file_p(p))) && al_truthy(&(xac_executable_p(p)))) {
            p
        } else {
            None
        }
    }
}

/// Locate the Android NDK clang driver via ANDROID_NDK_HOME/ANDROID_NDK_ROOT/ANDROID_NDK or vetted PATH dirs.
// !caps: (!fs-ro !exec !try)
pub fn xac_find_android_clang(opts: XacOpts) -> Val {
    let name = xac_android_clang_name(opts);
    let p1 = xac_ndk_env_probe("ANDROID_NDK_HOME", name);
    let p2 = (if p1.is_none() { xac_ndk_env_probe("ANDROID_NDK_ROOT", name) } else { p1 });
    let p3 = (if p2.is_none() { xac_ndk_env_probe("ANDROID_NDK", name) } else { p2 });
    if p3.is_none() {
        xac_find_host_bin(name)
    } else {
        p3
    }
}

/// Locate a Windows COFF linker (lld-link preferred, then link.exe), returning its path or nil.
// !caps: (!fs-ro !exec !try)
pub fn xac_find_win_linker() -> Val {
    let l1 = xac_find_host_bin("lld-link");
    if l1.is_none() {
        xac_find_host_bin("link.exe")
    } else {
        l1
    }
}

/// Return t when an archiver path names llvm-ar (so Apple archives get `--format=darwin` and a symbol table).
pub fn xac_llvm_ar_path_p(p: String) -> bool {
    (string_find(p, "llvm-ar", 0) >= 0)
}

/// Locate an archiver that writes a Darwin-format symbol table for Apple --link-staticlib: $LLVM_AR (absolute llvm-ar),
/// llvm-ar in vetted dirs, else the host BSD ar only on a macOS host; nil when none qualifies (GNU ar cannot index Mach-O).
// !caps: (!fs-ro !exec !try)
pub fn xac_find_apple_ar() -> Val {
    let ev = xac_getenv("LLVM_AR");
    let p1 = if (stringp(ev) &&
            al_truthy(&(xac_abs_path_p(ev))) &&
            al_truthy(&(xac_llvm_ar_path_p(ev))) &&
            al_truthy(&(xac_regular_file_p(ev))) &&
            al_truthy(&(xac_executable_p(ev)))) {
        ev
    } else {
        None
    };
    let p2 = (if p1.is_none() { xac_find_host_bin("llvm-ar") } else { p1 });
    if (p2.is_none() && al_truthy(&(xac_host_darwin_p()))) {
        xac_find_host_bin("ar")
    } else {
        p2
    }
}

/// Return the active link mode label (link-staticlib, link-shared, link-exe) or nil.
pub fn xac_link_mode(opts: XacOpts) -> Val {
    if (!opts.get("link-staticlib").is_none()) {
        "link-staticlib"
    } else if (!opts.get("link-shared").is_none()) {
        "link-shared"
    } else if (!opts.get("link-exe").is_none()) {
        "link-exe"
    } else {
        None
    }
}

/// Shell-quote each argv entry in order for a copy-pasteable diagnostic command line.
pub fn xac_argv_quote_loop(argv: XacStrlist, acc: XacStrlist) -> XacStrlist {
    if argv.is_none() {
        reverse(acc)
    } else {
        xac_argv_quote_loop(tail(argv), cons(xac_sh_quote(head(argv)), acc))
    }
}

/// Render an argv list as a single shell-quoted command line for diagnostics.
pub fn xac_argv_to_cmdline(argv: XacStrlist) -> String {
    string_join(xac_argv_quote_loop(argv, None), " ")
}

/// Check that the host or cross linker/archiver required by --link-exe/--link-shared/--link-staticlib exists.
/// Android needs the NDK clang driver and Windows needs lld-link/link.exe; missing tools fail with the exact command.
// !caps: (!fs-ro !exec !try)
pub fn xac_preflight_link_tool(opts: XacOpts) -> XacResult<Val> {
    let mode = xac_link_mode(opts);
    let tgt = xac_target_name(opts);
    let dest = al_or(opts.get("link-exe"), || al_or(opts.get("link-shared"), || opts.get("link-staticlib")));
    if mode.is_none() {
        cons(true, None)
    } else if ((mode == "link-staticlib") && al_truthy(&(xac_apple_target_p(opts)))) {
        let ar = xac_find_apple_ar();
        if ar.is_none() {
            cons(
                None,
                concat("--link-staticlib for ", tgt, " requires llvm-ar (Darwin-format archive symbol table; GNU ar cannot index Mach-O):", " set LLVM_AR=/abs/path/llvm-ar or install llvm-ar on PATH; exact command: ", xac_argv_to_cmdline(xac_build_host_link_argv(opts, "llvm-ar", "<staged>/out.o", dest)))
            )
        } else {
            cons(true, ar)
        }
    } else if (mode == "link-staticlib") {
        let ar = xac_find_host_bin("ar");
        if ar.is_none() {
            cons(None, "--link-staticlib requires host archiver 'ar' (not found on PATH)")
        } else {
            cons(true, ar)
        }
    } else if al_truthy(&(xac_android_target_p(opts))) {
        let name = xac_android_clang_name(opts);
        let cl = xac_find_android_clang(opts);
        if cl.is_none() {
            cons(
                None,
                concat("--", mode, " for ", tgt, " requires Android NDK clang '", name, "' (not found on PATH or under $ANDROID_NDK_HOME/toolchains/llvm/prebuilt/linux-x86_64/bin);", " exact command: ", xac_argv_to_cmdline(xac_build_host_link_argv(opts, name, "<staged>/out.o", dest)))
            )
        } else {
            cons(true, cl)
        }
    } else if al_truthy(&(xac_windows_target_p(opts))) {
        let ln = xac_find_win_linker();
        if ln.is_none() {
            cons(
                None,
                concat("--", mode, " for ", tgt, " requires lld-link or link.exe (not found on PATH);", " exact command: ", xac_argv_to_cmdline(xac_build_host_link_argv(opts, "lld-link", "<staged>/out.obj", dest)))
            )
        } else {
            cons(true, ln)
        }
    } else {
        let cc = if al_truthy(&(xac_apple_target_p(opts))) {
            xac_find_apple_cc()
        } else {
            xac_find_host_bin("cc")
        };
        if cc.is_none() {
            cons(None, concat("--", mode, " requires host C compiler 'cc' (not found on PATH)"))
        } else {
            cons(true, cc)
        }
    }
}

/// Host C driver for Apple links: $CC when it names a vetted absolute executable or a bare tool name found by
/// `xac-find-host-bin` (as `cc` is), else `cc` (Apple clang on macOS; SDKROOT reaches it through the environment).
// local
// !caps: (!fs-ro !exec !try)
fn xac_find_apple_cc() -> Val {
    let ev = xac_getenv("CC");
    let hit = (if (ev.is_none() || (ev.len() == 0) || al_truthy(&(xac_has_bad_path_ctrl_p(ev)))) { None } else { (if al_truthy(&(xac_abs_path_p(ev))) { (if al_truthy(&(xac_jit_safe_exec_p(ev))) { ev } else { None }) } else { (if (string_find(ev, "/", 0) >= 0) { None } else { xac_find_host_bin(ev) }) }) });
    if hit.is_none() {
        xac_find_host_bin("cc")
    } else {
        hit
    }
}

/// Prefix each item in a reversed list with pfx and append sfx in original CLI order (Windows /libpath: and .lib).
pub fn xac_wrap_link_args_loop(items: XacStrlist, pfx: String, sfx: String, acc: XacStrlist) -> XacStrlist {
    if items.is_none() {
        acc
    } else {
        xac_wrap_link_args_loop(tail(items), pfx, sfx, cons(concat(pfx, head(items), sfx), acc))
    }
}

/// Build Windows lld-link/link.exe argv for a DLL (/dll /noentry) or console EXE against the staged COFF object.
pub fn xac_build_win_link_argv(opts: XacOpts, tool: String, obj_path: String, out_path: String) -> XacStrlist {
    let dir_args = xac_wrap_link_args_loop(al_map_get_or(opts, "link-dirs-rev", None), "/libpath:", "", None);
    let lib_args = xac_wrap_link_args_loop(al_map_get_or(opts, "link-libs-rev", None), "", ".lib", None);
    let sys_libs = vec!["kernel32.lib", "ws2_32.lib", "bcrypt.lib"];
    let head_2 = if (!opts.get("link-shared").is_none()) {
        vec![tool, "/nologo", "/dll", "/noentry", concat("/out:", out_path), obj_path]
    } else {
        vec![tool, "/nologo", "/subsystem:console", concat("/out:", out_path), obj_path]
    };
    append(
        head_2,
        dir_args,
        lib_args,
        sys_libs,
        (if (!opts.get("link-shared").is_none()) { None } else { vec!["libcmt.lib"] })
    )
}

/// Build linker argv for --link-exe, --link-shared, or --link-staticlib against a staged object file
/// (host cc on Linux/Apple, NDK clang on Android, lld-link/link.exe on Windows, ar for static archives).
pub fn xac_build_host_link_argv(opts: XacOpts, tool: String, obj_path: String, out_path: String) -> XacStrlist {
    let dir_args = xac_prefix_link_args_loop(al_map_get_or(opts, "link-dirs-rev", None), "-L", None);
    let lib_args = xac_prefix_link_args_loop(al_map_get_or(opts, "link-libs-rev", None), "-l", None);
    let apple = xac_apple_target_p(opts);
    let android = xac_android_target_p(opts);
    if ((!opts.get("link-staticlib").is_none()) &&
        al_truthy(&(apple)) &&
        al_truthy(&(xac_llvm_ar_path_p(tool)))) {
        vec![tool, "rcsD", "--format=darwin", out_path, obj_path]
    } else if (!opts.get("link-staticlib").is_none()) {
        vec![tool, "rcs", out_path, obj_path]
    } else if al_truthy(&(xac_windows_target_p(opts))) {
        xac_build_win_link_argv(opts, tool, obj_path, out_path)
    } else if (!opts.get("link-shared").is_none()) {
        let head_2 = (if al_truthy(&(apple)) { append(vec![tool, "-dynamiclib"], xac_darwin_link_arch_args(opts), vec![obj_path]) } else { (if al_truthy(&(android)) { append(vec![tool, "-shared", obj_path], xac_android_shared_args(opts)) } else { append(vec![tool, "-shared", obj_path, "-pthread"], xac_soname_args(opts)) }) });
        append(
            head_2,
            dir_args,
            lib_args,
            (if al_truthy(&(android)) { vec!["-llog", "-o", out_path] } else { vec!["-o", out_path] })
        )
    } else {
        let head_2 = (if al_truthy(&(apple)) { append(vec![tool], xac_darwin_link_arch_args(opts), vec![obj_path]) } else { (if al_truthy(&(android)) { vec![tool, obj_path] } else { vec![tool, obj_path, "-pthread"] }) });
        append(
            head_2,
            dir_args,
            lib_args,
            vec!["-o", out_path],
            (if al_truthy(&(xac_darwin_target_p(opts))) { vec!["-lpthread", "-lm"] } else { None })
        )
    }
}

/// Return the final path component of a POSIX path (the whole path when it has no slash).
// local
fn xac_path_basename(path: String) -> String {
    (&path[al_wrap((xac_last_slash(path, al_wrap((path.len() - 1))) + 1))..path.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
}

/// Return t when every byte from i on is in the portable DT_SONAME set [A-Za-z0-9._+-] (no '/', ',', blanks or controls).
// local
fn xac_soname_chars_ok_p(s: String, i: i64) -> bool {
    if (i >= s.len()) {
        true
    } else {
        let c = al_at(s, i);
        if (((c >= 48) && (c <= 57)) ||
            ((c >= 65) && (c <= 90)) ||
            ((c >= 97) && (c <= 122)) ||
            (c == 46) ||
            (c == 95) ||
            (c == 43) ||
            (c == 45)) {
            xac_soname_chars_ok_p(s, al_wrap((i + 1)))
        } else {
            None
        }
    }
}

/// DT_SONAME of an ELF --link-shared output: --soname when given, else the --link-shared basename on Android
/// (Bionic's loader and Gradle jniLibs resolve libraries by soname); nil when the link sets no soname.
pub fn xac_link_soname(opts: XacOpts) -> Val {
    let explicit = opts.get("soname");
    let dest = opts.get("link-shared");
    if (!explicit.is_none()) {
        explicit
    } else if ((!dest.is_none()) && al_truthy(&(xac_android_target_p(opts)))) {
        xac_path_basename(dest)
    } else {
        None
    }
}

/// Diagnostic for an unusable --soname (or derived Android soname), or nil: it needs an ELF --link-shared output
/// and 1..255 portable bytes other than "." and "..".
pub fn xac_soname_err(opts: XacOpts) -> Val {
    let so = xac_link_soname(opts);
    let explicit = (!opts.get("soname").is_none());
    if (al_truthy(&(explicit)) && opts.get("link-shared").is_none()) {
        "--soname requires --link-shared"
    } else if (al_truthy(&(explicit)) &&
        (al_truthy(&(xac_apple_target_p(opts))) ||
            al_truthy(&(xac_windows_target_p(opts))) ||
            al_truthy(&(xac_wasm_target_p(opts))))) {
        "--soname applies only to ELF (Linux / Android) --link-shared outputs"
    } else if so.is_none() {
        None
    } else if ((so.len() == 0) ||
        (so.len() > 255) ||
        (so == ".") ||
        (so == "..") ||
        (!(al_truthy(&(xac_soname_chars_ok_p(so, 0)))))) {
        concat("invalid ", if al_truthy(&(explicit)) {
            "--soname"
        } else {
            "Android soname derived from the --link-shared file name"
        }, " value: '", so, "' (expected 1..255 bytes of [A-Za-z0-9._+-]", (if al_truthy(&(explicit)) { ")" } else { "; pass --soname <name>)" }))
    } else {
        None
    }
}

/// `-Xlinker -soname -Xlinker <name>` (the -Wl, form would split a name on commas), or nil without a soname.
// local
fn xac_soname_args(opts: XacOpts) -> XacStrlist {
    let so = xac_link_soname(opts);
    if so.is_none() {
        None
    } else {
        vec!["-Xlinker", "-soname", "-Xlinker", so]
    }
}

/// Android .so hardening flags: DT_SONAME, a non-executable PT_GNU_STACK and a hard link error on any text
/// relocation (DF_TEXTREL), which Android 6.0+ refuses to load for 64-bit libraries.
// local
fn xac_android_shared_args(opts: XacOpts) -> XacStrlist {
    append(xac_soname_args(opts), vec!["-Wl,-z,noexecstack", "-Wl,-z,text"])
}

/// clang driver flags pinning a macOS link to arm64 and to the object's LC_BUILD_VERSION minos (--minos, else 14.0), so
/// ld64 never warns that the object targets a newer macOS than the link; iOS links keep the toolchain defaults.
// local
fn xac_darwin_link_arch_args(opts: XacOpts) -> XacStrlist {
    if al_truthy(&(xac_darwin_target_p(opts))) {
        vec!["-arch", "arm64", concat("-mmacosx-version-min=", al_map_get_or(opts, "minos", "14.0"))]
    } else {
        None
    }
}

/// Return the staged object filename matching the target's object format (out.o, out.obj, or out.wasm).
pub fn xac_staged_obj_name(opts: XacOpts) -> String {
    if al_truthy(&(xac_windows_target_p(opts))) {
        "out.obj"
    } else if al_truthy(&(xac_wasm_target_p(opts))) {
        "out.wasm"
    } else {
        "out.o"
    }
}

/// Print the exact Android NDK / Windows cross-link command line to stderr before running it (skipped under --json).
// !caps: (!io !fs)
pub fn xac_echo_cross_link_cmd(opts: XacOpts, argv: XacStrlist) -> Val {
    if (opts.get("json").is_none() &&
        opts.get("link-staticlib").is_none() &&
        (al_truthy(&(xac_android_target_p(opts))) || al_truthy(&(xac_windows_target_p(opts))))) {
        xac_write_stderr(concat("xa_cli: link: ", xac_argv_to_cmdline(argv), "\n"))
    } else {
        None
    }
}

/// Compile to a staged .o file and either publish --out-obj or invoke host cc/ar for --link-exe/--link-shared/--link-staticlib.
/// A native macOS `darwin-tmp-link` build links into a private temporary directory that is removed afterwards.
// !caps: (!io !fs !exec !try)
pub fn xac_do_compile_obj(opts: XacOpts, compiler: String, t0: i64) -> i64 {
    if al_truthy(&(opts.get("darwin-tmp-link"))) {
        xac_let_ok_with(
            e(xac_err_opts(opts, "compile", e, 1, t0)),
            dir(xac_mktemp_dir("xa_cli_bin"))(),
            {
                let rc = xac_do_compile_obj_at(map_put(opts, "link-exe", xac_path_join(dir, "a.out")), compiler, t0);
                xac_rm_temp_dir(dir);
                rc
            }
        )
    } else {
        xac_do_compile_obj_at(opts, compiler, t0)
    }
}

/// Host dsymutil tool for Apple `-g` links: `$DSYMUTIL` when vetted, else `dsymutil` on PATH.
// local
// !caps: (!fs-ro !exec !try)
fn xac_find_apple_dsymutil() -> Val {
    let ev = xac_getenv("DSYMUTIL");
    let hit = (if (ev.is_none() || (ev.len() == 0) || al_truthy(&(xac_has_bad_path_ctrl_p(ev)))) { None } else { (if al_truthy(&(xac_abs_path_p(ev))) { (if al_truthy(&(xac_jit_safe_exec_p(ev))) { ev } else { None }) } else { (if (string_find(ev, "/", 0) >= 0) { None } else { xac_find_host_bin(ev) }) }) });
    if hit.is_none() {
        xac_find_host_bin("dsymutil")
    } else {
        hit
    }
}

/// Preflight `dsymutil` when Apple `-g` linking needs `.dSYM` bundle generation before deleting the temp `.o`.
// local
// !caps: (!fs-ro !exec !try)
fn xac_preflight_apple_dsymutil(opts: XacOpts) -> XacResult<Val> {
    if (!al_truthy(&(xac_apple_debug_link_p(opts)))) {
        cons(true, None)
    } else {
        let ds = xac_find_apple_dsymutil();
        if ds.is_none() {
            cons(
                None,
                concat("-g with --", al_or(xac_link_mode(opts), || "link-exe"), " on Apple targets requires 'dsymutil' to generate <out>.dSYM", " (not found on PATH; install Xcode Command Line Tools or set DSYMUTIL=/abs/path/dsymutil)")
            )
        } else {
            cons(true, ds)
        }
    }
}

/// True when `path` exists as a symbolic link (via `lstat`, S_IFLNK = 0120000 = 40960).
// local
// !caps: (!fs-ro !try)
fn xac_apple_symlink_p(path: String) -> bool {
    let lst = xac_try_lstat(path);
    ((!lst.is_none()) && ((nth(2, lst) & 61440) == 40960))
}

/// Run `dsymutil` into private `tmp-dir` while `staged-obj` exists, guard leading-`-` paths and symlinks, and publish atomically.
// local
// !caps: (!io !fs !exec !try)
fn xac_finish_apple_dsym(opts: XacOpts, dsymutil: String, dest: String, staged_obj: String, tmp_dir: String, emit_ok: bool, will_run: bool, tmp_link: bool, bname: String, lerr: String, t0: i64) -> i64 {
    let dsym_out = concat(dest, ".dSYM");
    let staged_dsym = xac_path_join(tmp_dir, "out.dSYM");
    let dest_arg = (if ((dest.len() > 0) && (al_at(dest, 0) == 45)) { concat("./", dest) } else { dest });
    if al_truthy(&(xac_apple_symlink_p(dsym_out))) {
        xac_safe_unlink(staged_obj);
        xac_rm_temp_dir(tmp_dir);
        xac_safe_unlink(dest);
        xac_err_opts(opts, "compile", concat("refusing symlinked dSYM output: ", dsym_out), 1, t0)
    } else {
        let dex = sys_exec(vec![dsymutil, dest_arg, "-o", staged_dsym], "");
        let drc = nth(0, dex);
        let dout = nth(1, dex);
        let derr = nth(2, dex);
        xac_safe_unlink(staged_obj);
        if (!(drc == 0)) {
            xac_rm_temp_dir(tmp_dir);
            xac_safe_unlink(dest);
            xac_emit_build_fail(opts, dout, derr, drc, "dsymutil failed", t0)
        } else if xac_try_stat(staged_dsym).is_none() {
            xac_rm_temp_dir(tmp_dir);
            xac_safe_unlink(dest);
            xac_err_opts(opts, "compile", concat("dsymutil did not produce expected bundle: ", dsym_out), 1, t0)
        } else if al_truthy(&(xac_apple_symlink_p(dsym_out))) {
            xac_rm_temp_dir(tmp_dir);
            xac_safe_unlink(dest);
            xac_err_opts(opts, "compile", concat("refusing symlinked dSYM output: ", dsym_out), 1, t0)
        } else {
            if (!xac_try_lstat(dsym_out).is_none()) {
                xac_rm_temp_dir(dsym_out);
            }
            let pub_ok = sys_rename(staged_dsym, dsym_out);
            xac_rm_temp_dir(tmp_dir);
            if (!al_truthy(&(pub_ok))) {
                xac_safe_unlink(dest);
                xac_err_opts(opts, "compile", concat("could not publish dSYM bundle: ", dsym_out), 1, t0)
            } else {
                if al_truthy(&(emit_ok)) {
                    xac_emit_build_ok(opts, dest, bname, lerr, t0);
                }
                if al_truthy(&(will_run)) {
                    xac_run_built(opts, dest, tmp_link, bname, t0)
                } else {
                    0
                }
            }
        }
    }
}

/// `xac-do-compile-obj` for a resolved destination: a temporary macOS link runs only under --run or --acr (like the
/// Linux temporary ELF), prints no build line, and its executable is unlinked after the run.
// local
// !caps: (!io !fs !exec !try)
fn xac_do_compile_obj_at(opts: XacOpts, compiler: String, t0: i64) -> i64 {
    xac_let_ok_with(
        e(xac_err_opts(opts, "compile", e, 1, t0)),
        link_tool(xac_preflight_link_tool(opts))(dsymutil_tool(xac_preflight_apple_dsymutil(opts))),
        {
            let out_obj = opts.get("out-obj");
            let link_exe = opts.get("link-exe");
            let link_shared = opts.get("link-shared");
            let link_static = opts.get("link-staticlib");
            let dest = if al_truthy(&(out_obj)) {
                out_obj
            } else {
                if al_truthy(&(link_exe)) {
                    link_exe
                } else {
                    (if al_truthy(&(link_shared)) { link_shared } else { link_static })
                }
            };
            let tmp_link = (!opts.get("darwin-tmp-link").is_none());
            let will_run = if (!link_exe.is_none()) {
                if (!opts.get("run").is_none()) {
                    true
                } else {
                    (if al_truthy(&(tmp_link)) { (!opts.get("acr").is_none()) } else { None })
                }
            } else {
                None
            };
            let emit_ok = (if al_truthy(&(opts.get("json"))) { (!al_truthy(&(will_run))) } else { (if al_truthy(&(tmp_link)) { None } else { true }) });
            xac_let_ok_with(
                e(xac_err_opts(opts, "compile", e, 1, t0)),
                tmp_dir(xac_build_staging_dir(dest))(),
                {
                    let staged_obj = xac_path_join(tmp_dir, xac_staged_obj_name(opts));
                    let cmd = xac_obj_compile_argv(if al_truthy(&(opts.get("debug-info"))) {
                        map_put(opts, "debug-parts", xac_debug_parts(opts, compiler))
                    } else {
                        opts
                    }, compiler, staged_obj);
                    let ex = sys_exec(cmd, "");
                    let rc = nth(0, ex);
                    let out = nth(1, ex);
                    let err = nth(2, ex);
                    if (!(rc == 0)) {
                        xac_rm_temp_dir(tmp_dir);
                        xac_emit_build_fail(opts, out, err, rc, "compiler failed", t0)
                    } else if (!al_truthy(&(xac_regular_file_p(staged_obj)))) {
                        xac_rm_temp_dir(tmp_dir);
                        if al_truthy(&(opts.get("json"))) {
                            xac_emit_json_err(
                                "compile",
                                xac_pick_err_msg(out, err, "compiler produced no object output"),
                                1,
                                t0
                            )
                        } else {
                            xac_forward_io(out, err);
                            xac_err("compiler produced no object output")
                        }
                    } else if (!out_obj.is_none()) {
                        let pub_ok = sys_rename(staged_obj, out_obj);
                        xac_rm_temp_dir(tmp_dir);
                        if (!al_truthy(&(pub_ok))) {
                            xac_err_opts(opts, "compile", concat("could not publish output: ", out_obj), 1, t0)
                        } else {
                            if al_truthy(&(emit_ok)) {
                                xac_emit_build_ok(opts, out_obj, "obj", err, t0);
                            }
                            0
                        }
                    } else {
                        let staged_link = xac_path_join(tmp_dir, "out_linked");
                        let lcmd = xac_build_host_link_argv(opts, link_tool, staged_obj, staged_link);
                        let _echo = xac_echo_cross_link_cmd(opts, lcmd);
                        let lex = sys_exec(lcmd, "");
                        let lrc = nth(0, lex);
                        let lout = nth(1, lex);
                        let lerr = nth(2, lex);
                        let bname = (if (!link_static.is_none()) { "link-staticlib" } else { (if (!link_shared.is_none()) { "link-shared" } else { "link-exe" }) });
                        let need_dsym = (!dsymutil_tool.is_none());
                        if (!al_truthy(&(need_dsym))) {
                            xac_safe_unlink(staged_obj);
                        }
                        if (!(lrc == 0)) {
                            if al_truthy(&(need_dsym)) {
                                xac_safe_unlink(staged_obj);
                            }
                            xac_rm_temp_dir(tmp_dir);
                            xac_emit_build_fail(opts, lout, lerr, lrc, concat(bname, " failed"), t0)
                        } else if (!al_truthy(&(xac_regular_file_p(staged_link)))) {
                            if al_truthy(&(need_dsym)) {
                                xac_safe_unlink(staged_obj);
                            }
                            xac_rm_temp_dir(tmp_dir);
                            if al_truthy(&(opts.get("json"))) {
                                xac_emit_json_err(
                                    "compile",
                                    xac_pick_err_msg(lout, lerr, concat(bname, " produced no output")),
                                    1,
                                    t0
                                )
                            } else {
                                xac_forward_io(lout, lerr);
                                xac_err(concat(bname, " produced no output"))
                            }
                        } else if (!(al_truthy(&(sys_rename(staged_link, dest))))) {
                            if al_truthy(&(need_dsym)) {
                                xac_safe_unlink(staged_obj);
                            }
                            xac_rm_temp_dir(tmp_dir);
                            xac_err_opts(opts, "compile", concat("could not publish output: ", dest), 1, t0)
                        } else if al_truthy(&(need_dsym)) {
                            xac_finish_apple_dsym(opts, dsymutil_tool, dest, staged_obj, tmp_dir, emit_ok, will_run, tmp_link, bname, lerr, t0)
                        } else {
                            xac_rm_temp_dir(tmp_dir);
                            if al_truthy(&(emit_ok)) {
                                xac_emit_build_ok(opts, dest, bname, lerr, t0);
                            }
                            if al_truthy(&(will_run)) {
                                xac_run_built(opts, dest, tmp_link, bname, t0)
                            } else {
                                0
                            }
                        }
                    }
                }
            )
        }
    )
}

/// Allocate staging for a build: returns (cons t (vec tmp-dir staged-file)) or (cons nil err).
// local
// !caps: (!fs !exec !try)
fn xac_alloc_build_stage(opts: XacOpts, destination: Val, xao_destination: Val) -> XacResult<Val> {
    if al_truthy(&(xao_destination)) {
        cons(true, vec![None, None])
    } else if ((!destination.is_none()) &&
        opts.get("xao-cache").is_none() &&
        (!al_truthy(&(xac_fast_eligible_p(opts))))) {
        let stage_dir = xac_dirname(destination);
        let sf = xac_alloc_staging_file(stage_dir, "");
        if (pairp(sf) && al_eq(head(sf), sym("file"))) {
            cons(true, vec![None, tail(sf)])
        } else {
            let dr = xac_build_staging_dir(destination);
            if al_truthy(&(head(dr))) {
                cons(true, vec![tail(dr), None])
            } else {
                dr
            }
        }
    } else {
        let dr = xac_build_staging_dir(destination);
        if al_truthy(&(head(dr))) {
            cons(true, vec![tail(dr), None])
        } else {
            dr
        }
    }
}

/// Stage and execute the selected build (freestanding, object/link, ACR, XAO, AArch64, fast daemon, or cold x86-64) and optionally run it.
// !caps: (!io !fs !net !exec !try)
pub fn xac_do_compile_with(opts: XacOpts, compiler: String, self_dir: String, t0: i64) -> i64 {
    if al_truthy(&(xac_freestanding_target_p(opts))) {
        xac_dispatch_freestanding(opts, self_dir, t0)
    } else if al_truthy(&(xac_obj_mode_p(opts))) {
        xac_do_compile_obj(opts, compiler, t0)
    } else {
        let destination = opts.get("bin");
        let xao_destination = (if al_truthy(&(opts.get("xao-cache"))) { destination } else { None });
        xac_let_ok_with(
            e(xac_err_opts(opts, "compile", e, 1, t0)),
            (stage(xac_alloc_build_stage(opts, destination, xao_destination)))(),
            {
                let tmp_dir = al_at(stage, 0);
                let staged_file = al_at(stage, 1);
                let staged = if al_truthy(&(xao_destination)) {
                    xao_destination
                } else {
                    (if al_truthy(&(staged_file)) { staged_file } else { xac_path_join(tmp_dir, "out_bin") })
                };
                let fast_staged = (if al_truthy(&(tmp_dir)) { xac_path_join(tmp_dir, "out_fast") } else { None });
                let will_run = if (!opts.get("run").is_none()) {
                    true
                } else {
                    (if al_truthy(&(opts.get("acr"))) { destination.is_none() } else { None })
                };
                let emit_ok = (if al_truthy(&(opts.get("check-only"))) { None } else { (if al_truthy(&(opts.get("json"))) { (!al_truthy(&(will_run))) } else { (if (al_truthy(&(opts.get("acr"))) && destination.is_none()) { None } else { true }) }) });
                let res = (if al_truthy(&(opts.get("xao-cache"))) { cons(xac_build_xao(opts, compiler, self_dir, staged, t0, emit_ok), "xao") } else { (if (al_truthy(&(opts.get("acr"))) && opts.get("acr-fastpath").is_none()) { {
                    let bname = (if al_truthy(&(xac_a64_target_p(opts))) { "acr-a64" } else { "acr" });
                    cons(xac_build_elf_as(opts, compiler, staged, bname, t0, emit_ok), bname)
                } } else { (if al_truthy(&(xac_a64_target_p(opts))) { cons(xac_build_elf_as(opts, compiler, staged, "aarch64", t0, emit_ok), "aarch64") } else { (if (al_truthy(&(xac_fast_eligible_p(opts))) &&
                    al_truthy(&(xac_try_build_fast(opts, compiler, fast_staged)))) { cons(xac_finish_build(opts, fast_staged, "daemon", "", t0, emit_ok), "daemon") } else { cons(xac_build_elf(opts, compiler, staged, t0, emit_ok), "x86-64") }) }) }) });
                let brc = head(res);
                let used_backend = tail(res);
                if (brc == -2) {
                    let xfiles = opts.get("xao-files");
                    let multi_x = (pairp(xfiles) && pairp(tail(xfiles)));
                    let fb_file = (if (pairp(xfiles) && (!al_truthy(&(multi_x)))) { head(xfiles) } else { opts.get("file") });
                    let fb_opts = map_put(map_del(map_del(map_del(map_del(opts, "xao-cache"), "auto-xao"), "xao-files"), "xao-nan-fallback"), "file", fb_file);
                    if (!tmp_dir.is_none()) {
                        xac_rm_temp_dir(tmp_dir);
                    } else if (!staged_file.is_none()) {
                        let _ = xa_try(
                            (|| {
                                sys_unlink(staged_file)
                            })
                        );
                        None;
                    } else {
                        None;
                    }
                    if al_truthy(&(multi_x)) {
                        xac_do_compile_file(fb_opts, fb_file, compiler, self_dir, t0)
                    } else {
                        xac_do_compile_with(fb_opts, compiler, self_dir, t0)
                    }
                } else {
                    let run_path = if al_truthy(&(destination)) {
                        destination
                    } else {
                        (if (used_backend == "daemon") { fast_staged } else { staged })
                    };
                    let rc = if (brc == 0) {
                        xac_run_built(opts, run_path, destination.is_none(), used_backend, t0)
                    } else {
                        brc
                    };
                    if (!tmp_dir.is_none()) {
                        xac_rm_temp_dir(tmp_dir);
                    } else if ((!staged_file.is_none()) && (!(brc == 0))) {
                        let _ = xa_try(
                            (|| {
                                sys_unlink(staged_file)
                            })
                        );
                        None;
                    } else {
                        None;
                    }
                    if ((rc == 0) && al_truthy(&(opts.get("check-only")))) {
                        xac_emit_check_ok(opts, t0)
                    } else {
                        rc
                    }
                }
            }
        )
    }
}

/// Report a successful --check-only compile (every front-end and back-end check passed; no artifact kept).
// local
// !caps: !io
fn xac_emit_check_ok(opts: XacOpts, t0: i64) -> i64 {
    let src = al_or(opts.get("orig-file"), || al_or(opts.get("file"), || al_or(opts.get("manifest"), || "")));
    let ms = xac_format_ms((sys_time_ns() - t0));
    if al_truthy(&(opts.get("json"))) {
        print(concat("{\"ok\":true,\"stage\":\"check\",\"file\":", xac_json_str(src), ",\"ms\":", ms, "}"));
    } else {
        print(concat("Checked ", src, " (no errors, no artifact) in ", ms, " ms"));
    }
    0
}

/// Remove the temporary optimized source file and temp directory produced by alien-opt.
// !caps: (!fs !exec !try)
pub fn xac_cleanup_opt_pair(opt_pair: Val) -> Val {
    if (!opt_pair.is_none()) {
        xac_safe_unlink(tail(opt_pair));
        xac_rm_temp_dir(head(opt_pair))
    } else {
        None
    }
}

/// Run the proof-carrying E-Graph optimizer (alien-opt) into a private temp file before compilation or extraction.
// !caps: (!io !fs !exec !try)
pub fn xac_run_egraph_opt(opts: XacOpts, self_dir: String, src_path: String) -> XacResult<Val> {
    xac_let_ok(
        (opt_bin(xac_resolve_opt_bin(opts, self_dir)))(tmp_dir(xac_mktemp_dir("xa_cli_opt"))),
        {
            let tmp_opt = xac_path_join(tmp_dir, "opt.aln");
            let laws_p = opts.get("opt-laws");
            let want_stats = opts.get("opt-stats");
            let r0 = reverse(vec![opt_bin, "--file", src_path, "--out", tmp_opt]);
            let r1 = (if want_stats.is_none() { r0 } else { xac_push_opt_flag(r0, "--stats", true) });
            let r2 = (if laws_p.is_none() { r1 } else { xac_push_opt_kv(r1, "--laws", laws_p) });
            let cmd = reverse(r2);
            let ex = sys_exec(cmd, "");
            let rc = nth(0, ex);
            let out = nth(1, ex);
            let err = nth(2, ex);
            if (!(rc == 0)) {
                xac_rm_temp_dir(tmp_dir);
                if opts.get("json").is_none() {
                    xac_forward_io(out, err);
                }
                cons(
                    None,
                    if al_truthy(&(opts.get("json"))) {
                        xac_pick_err_msg(out, err, "alien-opt failed")
                    } else {
                        "alien-opt failed"
                    }
                )
            } else {
                if opts.get("json").is_none() {
                    if al_truthy(&(want_stats)) {
                        xac_write_stdout(out);
                    }
                    xac_write_stderr(err);
                }
                cons(true, cons(tmp_dir, tmp_opt))
            }
        }
    )
}

/// Invoke alien-lean on a prepared source file with optional --out, --module, and --stats flags.
// !caps: (!io !fs !exec !try)
pub fn xac_run_lean_on(opts: XacOpts, self_dir: String, src_path: String, orig_path: String, t0: i64) -> i64 {
    xac_let_ok_with(
        e(xac_err_opts(opts, "lean", e, 1, t0)),
        (lean_bin(xac_resolve_lean_bin(opts, self_dir)))(),
        {
            let out_p = opts.get("lean-out");
            let mod_p = opts.get("lean-module");
            let stats_p = opts.get("stats");
            let r0 = reverse(vec![lean_bin, "--file", src_path]);
            let r1 = (if out_p.is_none() { r0 } else { xac_push_opt_kv(r0, "--out", out_p) });
            let r2 = (if mod_p.is_none() { r1 } else { xac_push_opt_kv(r1, "--module", mod_p) });
            let r3 = (if stats_p.is_none() { r2 } else { xac_push_opt_flag(r2, "--stats", true) });
            let cmd = reverse(r3);
            let ex = sys_exec(cmd, "");
            let rc = nth(0, ex);
            let out = nth(1, ex);
            let err = nth(2, ex);
            let nrc = xac_norm_rc(rc);
            if al_truthy(&(opts.get("json"))) {
                if (rc == 0) {
                    print(
                        bytes_concat(
                            vec![
                                "{\"ok\":true,\"stage\":\"lean\",\"file\":",
                                xac_json_str(orig_path),
                                ",\"stdout\":",
                                xac_json_str(out),
                                ",\"stderr\":",
                                xac_json_str(err),
                                ",\"rc\":0,\"ms\":",
                                xac_format_ms((sys_time_ns() - t0)),
                                "}"
                            ]
                        )
                    );
                    0
                } else {
                    xac_emit_json_err("lean", xac_pick_err_msg(out, err, "alien-lean failed"), nrc, t0)
                }
            } else {
                xac_forward_io(out, err);
                nrc
            }
        }
    )
}

/// Handle --lean mode: bypass hosted bundling under --alien-s, or bundle imports, expand macros, opt, and extract to Lean 4.
// !caps: (!io !fs !exec !try)
pub fn xac_do_lean(opts: XacOpts, self_dir: String, t0: i64) -> i64 {
    let file_p = opts.get("file");
    if al_truthy(&(opts.get("alien-s"))) {
        xac_do_lean_alien_s(opts, self_dir, t0)
    } else if al_truthy(&(opts.get("no-typecheck"))) {
        xac_err_opts(
            opts,
            "lean",
            "--lean cannot be combined with --no-typecheck (formal verification/extraction requires full static type checking)",
            1,
            t0
        )
    } else if al_truthy(&(xac_non_x64_target_p(opts))) {
        xac_err_opts(opts, "lean", concat("--lean does not support --target ", opts.get("target")), 1, t0)
    } else if file_p.is_none() {
        xac_err_opts(opts, "lean", "--lean requires --file <path>", 1, t0)
    } else if (!al_truthy(&(xac_regular_file_p(file_p)))) {
        xac_err_opts(opts, "lean", concat("input file not found: ", file_p), 1, t0)
    } else if (!((xac_validate_expand_out(opts, opts.get("lean-out"), "")).is_none())) {
        xac_err_opts(opts, "lean", xac_validate_expand_out(opts, opts.get("lean-out"), ""), 1, t0)
    } else {
        xac_let_tagged(
            e(xac_err_opts(opts, "lean", e, 1, t0)),
            sym("bundled"),
            work_path0,
            bpair,
            xac_prepare_bundled_file(opts, file_p, self_dir),
            xac_let_tagged(
                e(
                    {
                        xac_cleanup_bundle(bpair);
                        xac_err_opts(opts, "lean", e, 1, t0)
                    }
                ),
                sym("expanded"),
                work_path,
                mpair,
                xac_maybe_expand_macros(opts, self_dir, work_path0, bpair),
                if al_truthy(&(opts.get("opt"))) {
                    xac_let_ok_with(
                        e(
                            {
                                xac_cleanup_mac(mpair);
                                xac_cleanup_bundle(bpair);
                                xac_err_opts(opts, "opt", e, 1, t0)
                            }
                        ),
                        (opt_pair(xac_run_egraph_opt(opts, self_dir, work_path)))(),
                        {
                            let rc = xac_run_lean_on(opts, self_dir, tail(opt_pair), file_p, t0);
                            xac_cleanup_opt_pair(opt_pair);
                            xac_cleanup_mac(mpair);
                            xac_cleanup_bundle(bpair);
                            rc
                        }
                    )
                } else {
                    {
                        let rc = xac_run_lean_on(opts, self_dir, work_path, file_p, t0);
                        xac_cleanup_mac(mpair);
                        xac_cleanup_bundle(bpair);
                        rc
                    }
                }
            )
        )
    }
}

/// Invoke alien-render on a prepared source file to translate Alien into py, js, ts, rust, go, erl, cpp, or compact syntax.
// !caps: (!io !fs !exec !try)
pub fn xac_run_render_on(opts: XacOpts, self_dir: String, src_path: String, orig_path: String, t0: i64) -> i64 {
    xac_let_ok_with(
        e(xac_err_opts(opts, "render", e, 1, t0)),
        (render_bin(xac_resolve_render_bin(opts, self_dir)))(),
        {
            let lang_p = opts.get("render");
            let out_p = opts.get("lean-out");
            let ann_p = opts.get("annotate");
            let stats_p = opts.get("stats");
            let r0 = reverse(vec![render_bin, "--file", src_path, "--lang", lang_p]);
            let r1 = (if out_p.is_none() { r0 } else { xac_push_opt_kv(r0, "--out", out_p) });
            let r2 = (if ann_p.is_none() { r1 } else { xac_push_opt_flag(r1, "--annotate", true) });
            let r3 = (if stats_p.is_none() { r2 } else { xac_push_opt_flag(r2, "--stats", true) });
            let cmd = reverse(r3);
            let ex = sys_exec(cmd, "");
            let rc = nth(0, ex);
            let out = nth(1, ex);
            let err = nth(2, ex);
            let nrc = xac_norm_rc(rc);
            if al_truthy(&(opts.get("json"))) {
                if (rc == 0) {
                    print(
                        bytes_concat(
                            vec![
                                "{\"ok\":true,\"stage\":\"render\",\"file\":",
                                xac_json_str(orig_path),
                                ",\"lang\":",
                                xac_json_str(lang_p),
                                ",\"stdout\":",
                                xac_json_str(out),
                                ",\"stderr\":",
                                xac_json_str(err),
                                ",\"rc\":0,\"ms\":",
                                xac_format_ms((sys_time_ns() - t0)),
                                "}"
                            ]
                        )
                    );
                    0
                } else {
                    xac_emit_json_err("render", xac_pick_err_msg(out, err, "alien-render failed"), nrc, t0)
                }
            } else {
                xac_forward_io(out, err);
                nrc
            }
        }
    )
}

/// Handle --render mode: bundle imports, expand macros, optionally run alien-opt, and render to the target syntax.
// !caps: (!io !fs !exec !try)
pub fn xac_do_render(opts: XacOpts, self_dir: String, t0: i64) -> i64 {
    let file_p = opts.get("file");
    if al_truthy(&(xac_non_x64_target_p(opts))) {
        xac_err_opts(
            opts,
            "render",
            concat("--render does not support --target ", opts.get("target")),
            1,
            t0
        )
    } else if file_p.is_none() {
        xac_err_opts(opts, "render", "--render requires --file <path>", 1, t0)
    } else if (!al_truthy(&(xac_regular_file_p(file_p)))) {
        xac_err_opts(opts, "render", concat("input file not found: ", file_p), 1, t0)
    } else if (!((xac_validate_expand_out(opts, opts.get("lean-out"), "")).is_none())) {
        xac_err_opts(opts, "render", xac_validate_expand_out(opts, opts.get("lean-out"), ""), 1, t0)
    } else {
        xac_let_tagged(
            e(xac_err_opts(opts, "render", e, 1, t0)),
            sym("bundled"),
            work_path0,
            bpair,
            xac_prepare_bundled_file(opts, file_p, self_dir),
            xac_let_tagged(
                e(
                    {
                        xac_cleanup_bundle(bpair);
                        xac_err_opts(opts, "render", e, 1, t0)
                    }
                ),
                sym("expanded"),
                work_path,
                mpair,
                xac_maybe_expand_macros(opts, self_dir, work_path0, bpair),
                if al_truthy(&(opts.get("opt"))) {
                    xac_let_ok_with(
                        e(
                            {
                                xac_cleanup_mac(mpair);
                                xac_cleanup_bundle(bpair);
                                xac_err_opts(opts, "opt", e, 1, t0)
                            }
                        ),
                        (opt_pair(xac_run_egraph_opt(opts, self_dir, work_path)))(),
                        {
                            let rc = xac_run_render_on(opts, self_dir, tail(opt_pair), file_p, t0);
                            xac_cleanup_opt_pair(opt_pair);
                            xac_cleanup_mac(mpair);
                            xac_cleanup_bundle(bpair);
                            rc
                        }
                    )
                } else {
                    {
                        let rc = xac_run_render_on(opts, self_dir, work_path, file_p, t0);
                        xac_cleanup_mac(mpair);
                        xac_cleanup_bundle(bpair);
                        rc
                    }
                }
            )
        )
    }
}

/// Return true if a path is a symlink or not a regular file via sys-lstat (guards --fmt-in-place without forking).
// !caps: (!fs-ro !try)
pub fn xac_path_not_regular_p(path: Val) -> bool {
    if path.is_none() {
        true
    } else {
        if (path.len() == 0) {
            true
        } else {
            al_or(xac_has_bad_ctrl_p(path), || (!al_truthy(&(xac_lstat_regular_p(path)))))
        }
    }
}

/// Tail-recursively replace every occurrence of needle in text with repl.
pub fn xac_replace_all_loop(text: String, needle: String, repl: String, pos: i64, acc: XacStrlist) -> String {
    let hit = string_find(text, needle, pos);
    if (hit < 0) {
        bytes_concat(reverse(cons((&text[pos..text.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)))
    } else {
        xac_replace_all_loop(text, needle, repl, al_wrap((hit + needle.len())), cons(
            repl,
            cons((&text[pos..hit] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)
        ))
    }
}

/// Rewrite temporary snapshot paths back to the user's original filename in formatter diagnostics.
pub fn xac_replace_all(text: String, needle: String, repl: String) -> String {
    if ((needle.len() == 0) || (needle == repl)) {
        text
    } else {
        xac_replace_all_loop(text, needle, repl, 0, None)
    }
}

/// Handle --fmt / --fmt-in-place / --fmt-check: validate safety constraints and invoke alien-fmt with requested pass toggles.
// !caps: (!io !fs !exec !try)
pub fn xac_do_fmt(opts: XacOpts, self_dir: String, t0: i64) -> i64 {
    let file_p = opts.get("file");
    let orig_p = xac_orig_label(opts, "file");
    let in_place = opts.get("fmt-in-place");
    let check_only = opts.get("fmt-check");
    if file_p.is_none() {
        xac_err_opts(opts, "fmt", "--fmt requires --file <path>", 1, t0)
    } else if (al_truthy(&(in_place)) && al_truthy(&(check_only))) {
        xac_err_opts(opts, "fmt", "--fmt-in-place and --fmt-check are mutually exclusive", 1, t0)
    } else if (al_truthy(&(in_place)) && (!opts.get("orig-file").is_none())) {
        xac_err_opts(
            opts,
            "fmt",
            "--fmt-in-place requires a regular file path (not a pipe/fd stream)",
            1,
            t0
        )
    } else if (al_truthy(&(in_place)) && al_truthy(&(xac_path_not_regular_p(file_p)))) {
        xac_err_opts(
            opts,
            "fmt",
            concat("--fmt-in-place refuses to overwrite symlink or non-regular file: ", orig_p),
            1,
            t0
        )
    } else if (!al_truthy(&(xac_regular_file_p(file_p)))) {
        xac_err_opts(opts, "fmt", concat("input file not found: ", orig_p), 1, t0)
    } else {
        let fres = xac_resolve_fmt_bin(opts, self_dir);
        if head(fres).is_none() {
            xac_err_opts(opts, "fmt", tail(fres), 1, t0)
        } else {
            let fmt_bin = tail(fres);
            let r0 = vec![fmt_bin];
            let r1 = (if al_truthy(&(in_place)) { cons("-i", r0) } else { r0 });
            let r2 = (if al_truthy(&(check_only)) { cons("--check", r1) } else { r1 });
            let r3 = (if al_truthy(&(opts.get("no-letstar"))) { cons("--no-letstar", r2) } else { r2 });
            let r4 = (if al_truthy(&(opts.get("no-thread"))) { cons("--no-thread", r3) } else { r3 });
            let r5 = (if al_truthy(&(opts.get("no-cond"))) { cons("--no-cond", r4) } else { r4 });
            let r6 = (if al_truthy(&(opts.get("no-and"))) { cons("--no-and", r5) } else { r5 });
            let cmd = reverse(cons(file_p, cons("--", r6)));
            let ex = sys_exec(cmd, "");
            let rc = nth(0, ex);
            let out = xac_replace_all(nth(1, ex), file_p, orig_p);
            let err = xac_replace_all(nth(2, ex), file_p, orig_p);
            let nrc = xac_norm_rc(rc);
            if al_truthy(&(opts.get("json"))) {
                if (rc == 0) {
                    print(
                        bytes_concat(
                            vec![
                                "{\"ok\":true,\"stage\":\"fmt\",\"file\":",
                                xac_json_str(orig_p),
                                ",\"in_place\":",
                                (if al_truthy(&(in_place)) { "true" } else { "false" }),
                                ",\"check\":",
                                (if al_truthy(&(check_only)) { "true" } else { "false" }),
                                ",\"stdout\":",
                                xac_json_str(out),
                                ",\"stderr\":",
                                xac_json_str(err),
                                ",\"rc\":0,\"ms\":",
                                xac_format_ms((sys_time_ns() - t0)),
                                "}"
                            ]
                        )
                    );
                    0
                } else {
                    xac_emit_json_err("fmt", xac_pick_err_msg(out, err, "alien-fmt failed"), nrc, t0)
                }
            } else {
                xac_forward_io(out, err);
                nrc
            }
        }
    }
}

/// Validate ownership/permissions along --xao-cache ancestors and atomically cache a SHA-256-keyed multi-file bundle; pgdecide/pgsafe stay byte-identical to the linker's self-contained xal-pgsafe-defs-script (Phase 22 runs them without the st prelude; no /usr/bin/getent, e.g. macOS, rejects).
// !caps: (!fs-ro !exec !try)
pub fn xac_ensure_bundle_cached(xao_dir: Val, bundle_src: String) -> XacResult<String> {
    if (xao_dir.is_none() || (xao_dir.len() == 0) || al_truthy(&(xac_has_bad_path_ctrl_p(xao_dir)))) {
        cons(None, "invalid --xao-cache path")
    } else {
        let shit = xac_path_symlink_hit(xao_dir);
        if (!shit.is_none()) {
            cons(None, concat("Security error: refusing symlinked --xao-cache path: ", shit))
        } else {
            let script = concat("set -eu; PATH=/usr/bin:/bin; umask 077; ", xac_sh_portable_fns(), "chk_pfx() { p=\"$1\"; while [ \"${#p}\" -gt 1 ]; do case \"$p\" in */) p=\"${p%/}\";; *) break;; esac; done; ", "case \"$p\" in /*) ;; *) lp=$(pwd -L 2>/dev/null) || return 1; case \"$lp\" in /) p=\"/$p\";; *) p=\"$lp/$p\";; esac ;; esac; ", "cur=\"/\"; p=\"${p#/}\"; while [ -n \"$p\" ]; do seg=\"${p%%/*}\"; if [ \"$seg\" = \"$p\" ]; then p=\"\"; else p=\"${p#*/}\"; fi; ", "case \"$seg\" in ''|.) continue ;; ..) if [ \"$cur\" != \"/\" ]; then cur=\"${cur%/*}\"; [ -n \"$cur\" ] || cur=\"/\"; fi; continue ;; esac; ", "if [ \"$cur\" = \"/\" ]; then cur=\"/$seg\"; else cur=\"$cur/$seg\"; fi; ", "if [ -L \"$cur\" ]; then os_lnk \"$cur\" || return 1; cur=\"/private$cur\"; fi; done; return 0; }; ", "chk_pfx \"$1\"; [ ! -L \"$1\" ]; directory=$2; case $directory in /*) ;; *) exit 1;; esac; chk_pfx \"$directory\"; me=$(id -u); ", "pgdecide() { dg=$1; dgn=$2; dn=$3; dme=$4; dgr=$5; dpw=$6; gc() { case $1 in 0) return 0;; [1-9]*) case $1 in *[!0-9]*) return 1;; esac; [ ${#1} -le 10 ] && [ \"$1\" -le 4294967295 ];; *) return 1;; esac; }; gc \"$dg\" || return 1; [ -n \"$dgr\" ] && [ -n \"$dpw\" ] || return 1; nl=$(printf '\\n_'); nl=${nl%_}; cnt=0; own=0; bad=0; set -f; IFS=$nl; for l in $dgr; do case $l in ''|'#'*) continue;; esac; r=${l#*:}; r=${r#*:}; case $r in *:*) ;; *) continue;; esac; gv=${r%%:*}; gc \"$gv\" || { bad=1; continue; }; if [ \"$gv\" -eq \"$dg\" ]; then cnt=$((cnt+1)); [ \"${l%%:*}\" = \"$dgn\" ] || bad=1; mem=${r#*:}; case $mem in ''|\"$dn\") ;; *) bad=1;; esac; fi; done; for l in $dpw; do case $l in ''|'#'*) continue;; esac; r=${l#*:}; r=${r#*:}; case $r in *:*:*) ;; *) continue;; esac; pu=${r%%:*}; r=${r#*:}; gv=${r%%:*}; gc \"$gv\" || { bad=1; continue; }; if [ \"$gv\" -eq \"$dg\" ]; then if [ \"$pu\" = \"$dme\" ]; then own=1; else bad=1; fi; fi; done; unset IFS; set +f; [ \"$cnt\" -eq 1 ] && [ \"$own\" -eq 1 ] && [ \"$bad\" -eq 0 ]; }; ", "pgsafe() { g=$(/usr/bin/id -g) && gn=$(/usr/bin/id -gn) && n=$(/usr/bin/id -un) || return 1; [ -n \"$g\" ] && [ -n \"$gn\" ] && [ -n \"$n\" ] || return 1; [ \"$(/usr/bin/stat -c %g -- \"$1\")\" = \"$g\" ] || return 1; [ $((0$2 & 002)) -eq 0 ] || return 1; [ -x /usr/bin/getent ] && [ -r /etc/group ] && [ -r /etc/passwd ] || return 1; gg=$(/usr/bin/getent group) || return 1; pp=$(/usr/bin/getent passwd) || return 1; pgdecide \"$g\" \"$gn\" \"$n\" \"$me\" \"$gg\" \"$pp\" || return 1; eg=$(/usr/bin/cat /etc/group) || return 1; ep=$(/usr/bin/cat /etc/passwd) || return 1; pgdecide \"$g\" \"$gn\" \"$n\" \"$me\" \"$eg\" \"$ep\"; }; ", "parent=$directory; while :; do ", "if [ -e \"$parent\" ]; then ", "owner=$(st %u -- \"$parent\"); [ \"$owner\" = \"$me\" ] || [ \"$owner\" = 0 ]; ", "mode=$(st %a -- \"$parent\"); ", "[ $((0$mode & 022)) -eq 0 ] || [ $((0$mode & 01000)) -ne 0 ] || pgsafe \"$parent\" \"$mode\"; fi; ", "[ \"$parent\" != / ] || break; parent=${parent%/*}; parent=${parent:-/}; done; ", "mkdir -p -- \"$directory\"; chk_pfx \"$directory\"; [ ! -L \"$directory\" ]; _ua=$(st %u:%a -- \"$directory\"); { [ \"$_ua\" = \"$me:700\" ] || [ \"$_ua\" = \"$me:2700\" ]; }; ", "t=$(mktemp -- \"$directory/.bundle.XXXXXXXX\"); trap 'rm -f -- \"$t\"' EXIT; cat > \"$t\"; ", "digest=$(sha256_ < \"$t\"); f=$directory/_bundle_${digest%% *}.aln; ", "if [ ! -L \"$f\" ] && [ -f \"$f\" ] && [ \"$(st %u:%a:%h -- \"$f\")\" = \"$me:600:1\" ] && cmp -s -- \"$t\" \"$f\"; then :; ", "else mv_t \"$t\" \"$f\"; fi; printf %s \"$f\"");
            let phys = xac_realpath_missing(xao_dir);
            let ex = if stringp(phys) {
                sys_exec(vec!["/bin/sh", "-c", script, "_", xao_dir, phys], bundle_src)
            } else {
                vec![1, "", ""]
            };
            if (head(ex) == 0) {
                cons(true, head(tail(ex)))
            } else {
                cons(None, concat("Cannot prepare source bundle in private XAO cache: ", xao_dir))
            }
        }
    }
}

