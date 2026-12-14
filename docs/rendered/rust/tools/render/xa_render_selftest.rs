// [Alien pure view (rust) | 93 fns, 0 structs | 70 effectful]
// effects: sys-exec=20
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
fn al_f64_floor(x: f64) -> f64 { f64::floor(x) }
fn al_f64_ceil(x: f64) -> f64 { f64::ceil(x) }
fn al_f64_trunc(x: f64) -> f64 { f64::trunc(x) }

/// Assert that none of `needles` appear in pre-bound haystack `h`.
// macro
pub fn xar_st_m_has_none_in(h: Val, needles: Val) -> Val {
    if needles.is_none() {
        vec![sym("not"), None]
    } else if tail(needles).is_none() {
        vec![sym("not"), vec![sym("xar-str-contains-p"), h, head(needles)]]
    } else {
        vec![sym("and"), vec![sym("not"), vec![sym("xar-str-contains-p"), h, head(needles)]], vec![sym("xar-st-m-has-none-in"), h, unquote_splicing(tail(needles))]]
    }
}

/// Evaluate `hay` once and assert that none of the listed substrings appear in it.
// macro
pub fn xar_st_m_has_none(hay: Val, needles: Val) -> Val {
    if needles.is_none() {
        vec![sym("progn"), hay, vec![sym("not"), None]]
    } else {
        vec![sym("let"), vec![vec![sym("h#"), hay]], vec![sym("xar-st-m-has-none-in"), sym("h#"), unquote_splicing(needles)]]
    }
}

/// Evaluate `hay` once and check `(:has s1 ...)` and `(:no s1 ...)` substring assertions.
// macro
pub fn xar_st_m_chk(hay: Val, clauses: Val) -> Val {
    let go = (|self_, h, cls, acc| {
        if cls.is_none() {
            reverse(acc)
        } else {
            let cl = head(cls);
            let chk = if al_eq(head(cl), sym(":no")) {
                vec![sym("xar-st-m-has-none-in"), h, unquote_splicing(tail(cl))]
            } else {
                vec![sym("xar-has-all-in"), h, unquote_splicing(tail(cl))]
            };
            self_(self_, h, tail(cls), cons(chk, acc))
        }
    });
    if clauses.is_none() {
        vec![sym("progn"), hay, vec![sym("not"), None]]
    } else {
        vec![sym("let"), vec![vec![sym("h#"), hay]], vec![sym("and"), unquote_splicing(go(go, sym("h#"), clauses, None))]]
    }
}

/// Render `forms` to one or more targets `(var lang [ann])`, binding each output string in a flat `let`.
// macro
pub fn xar_st_m_render(forms: Val, specs: Val, body: Val) -> Val {
    let bforms = (if body.is_none() { vec![None] } else { body });
    let go = (|self_, f, sp, acc| {
        if sp.is_none() {
            reverse(acc)
        } else {
            let it = head(sp);
            let v = head(it);
            let lg = head(tail(it));
            let an = (if tail(tail(it)).is_none() { None } else { head(tail(tail(it))) });
            self_(self_, f, tail(sp), cons(vec![v, vec![sym("xar-st-m-r"), f, lg, an]], acc))
        }
    });
    vec![sym("let"), vec![vec![sym("fs#"), forms]], vec![sym("let"), go(go, sym("fs#"), specs, None), unquote_splicing(bforms)]]
}

/// Render `forms` with original `src` to one or more targets, binding each output string in a flat `let`.
// macro
pub fn xar_st_m_render_src(src: Val, forms: Val, specs: Val, body: Val) -> Val {
    let bforms = (if body.is_none() { vec![None] } else { body });
    let go = (|self_, s, f, sp, acc| {
        if sp.is_none() {
            reverse(acc)
        } else {
            let it = head(sp);
            let v = head(it);
            let lg = head(tail(it));
            let an = (if tail(tail(it)).is_none() { None } else { head(tail(tail(it))) });
            let rhs = (if al_eq(lg, sym(":go")) { vec![sym("xar-st-m-rgo"), s, f, an] } else { (if al_eq(lg, sym(":cmp-src")) { vec![sym("xar-st-m-rcmp-src"), s, f, (if an.is_none() { vec![sym("map")] } else { an })] } else { (if al_eq(lg, sym(":cmp")) { vec![sym("xar-st-m-rcmp"), f, (if an.is_none() { "" } else { an }), vec![sym("map")]] } else { vec![sym("xar-st-m-rs"), s, f, lg, an] }) }) });
            self_(self_, s, f, tail(sp), cons(vec![v, rhs], acc))
        }
    });
    vec![sym("let"), vec![vec![sym("src#"), src], vec![sym("fs#"), forms]], vec![sym("let"), go(go, sym("src#"), sym("fs#"), specs, None), unquote_splicing(bforms)]]
}

/// Validate one or more `(ok-var err-var fname content kind)` specs in `td` with automatic unlink.
// macro
pub fn xar_st_m_with_val(td: Val, specs: Val, body: Val) -> Val {
    let bforms = (if body.is_none() { vec![None] } else { body });
    let go = (|self_, tdv, sp| {
        if sp.is_none() {
            vec![sym("progn"), unquote_splicing(bforms)]
        } else {
            let it = head(sp);
            let okv = head(it);
            let errv = head(tail(it));
            let fn_ = head(tail(tail(it)));
            let cnt = head(tail(tail(tail(it))));
            let knd = head(tail(tail(tail(tail(it)))));
            vec![sym("bind"), vec![okv, errv], vec![sym("xar-st-m-val"), tdv, fn_, cnt, knd], self_(self_, tdv, tail(sp))]
        }
    });
    vec![sym("let"), vec![vec![sym("td#"), td]], go(go, sym("td#"), specs)]
}

/// Format boolean diagnostic flags `((label expr) ...)` into `" k1=<t|nil> k2=<t|nil>..."`.
// macro
pub fn xar_st_m_flags(pairs: Val) -> Val {
    let go = (|self_, ps, acc| {
        if ps.is_none() {
            reverse(acc)
        } else {
            let p = head(ps);
            self_(self_, tail(ps), cons(vec![sym("xar-st-m-tf"), head(tail(p))], cons(concat(" ", head(p), "="), acc)))
        }
    });
    vec![sym("cat"), unquote_splicing(go(go, pairs, None))]
}

/// Format validator result triples `((label ok err) ...)` using `xar-okstr`.
// macro
pub fn xar_st_m_okstrs(triples: Val) -> Val {
    let go = (|self_, ts, first, acc| {
        if ts.is_none() {
            reverse(acc)
        } else {
            let it = head(ts);
            let lbl = (if al_truthy(&(first)) { concat(head(it), "=") } else { concat(" ", head(it), "=") });
            self_(self_, tail(ts), None, cons(vec![sym("xar-okstr"), head(tail(it)), head(tail(tail(it)))], cons(lbl, acc)))
        }
    });
    vec![sym("cat"), unquote_splicing(go(go, triples, true, None))]
}

/// Return `"t"` for truthy and `"nil"` for nil in self-test diagnostic strings.
// local
fn xar_st_m_tf(b: Val) -> Val {
    if al_truthy(&(b)) {
        "t"
    } else {
        "nil"
    }
}

/// Render `forms` to `lang` and return only the rendered output string.
// local
fn xar_st_m_r(forms: Val, lang: Val, ann: Val) -> Val {
    let (out, _d, _s, _i, _l) = xar_render_program(forms, lang, ann);
    out
}

/// Render `forms` with original `src` to `lang` and return only the rendered output string.
// local
fn xar_st_m_rs(src: Val, forms: Val, lang: Val, ann: Val) -> Val {
    let (out, _d, _s, _i, _l) = xar_render_program_src(src, forms, lang, ann);
    out
}

/// Render `forms` with original `src` to Go and return only the rendered output string.
// local
fn xar_st_m_rgo(src: Val, forms: Val, ann: Val) -> Val {
    let (out, _d, _s, _i, _l) = xar_render_go_program_src(src, forms, ann);
    out
}

/// Render `forms` with original `src` to Compact Alien and return only the rendered output string.
// local
fn xar_st_m_rcmp_src(src: Val, forms: Val, docmap: Val) -> Val {
    let (out, _d, _s, _i, _l) = xar_render_compact_src(src, forms, docmap);
    out
}

/// Render `forms` from AST to Compact Alien and return only the rendered output string.
// local
fn xar_st_m_rcmp(forms: Val, pfx: Val, docmap: Val) -> Val {
    let (out, _d, _s, _i, _l) = xar_render_compact(forms, pfx, docmap);
    out
}

/// Write `content` to `td/fname`, validate with `kind`, unlink temp files, and return `(values ok err)`.
// local
// !caps: (!io !fs !exec)
fn xar_st_m_val(td: Val, fname: Val, content: Val, kind: Val) -> Val {
    let p = xar_path_join(td, fname);
    write_file(p, content);
    let (ok, err) = (if (kind == "py") { xar_validate_py(p) } else { (if (kind == "js") { xar_validate_js(p) } else { (if (kind == "ts") { xar_validate_ts(p) } else { (if (kind == "rust") { xar_validate_rust(p, td) } else { (if (kind == "go") { xar_validate_go(p) } else { (if (kind == "erl") { xar_validate_erl(p, td) } else { xar_validate_cpp(p) }) }) }) }) }) });
    xar_safe_unlink(p);
    if ((kind == "erl") && (fname.len() > 4)) {
        xar_safe_unlink(
            xar_path_join(
                td,
                concat((&fname[0..al_wrap((fname.len() - 4))] /* approximate: byte-string sub, panics off a UTF-8 boundary */), ".beam")
            )
        );
    }
    (ok, err)
}

/// Print a `[PASS]` or `[FAIL]` self-test status line with optional detail text and return the boolean
/// outcome.
// !caps: !io
pub fn xar_st_report(name: Val, ok: Val, detail: Val) -> Val {
    print(concat((if al_truthy(&(ok)) { "[PASS] " } else { "[FAIL] " }), name, (if (detail.len() == 0) { "" } else { concat(" -- ", detail) })));
    ok
}

/// ---- Optional-tool preflight (python3/node are OPTIONAL; missing => explicit [SKIP]) ----
/// sys-exec resolves bare names only in /usr/bin:/bin:/usr/local/bin: probe those dirs in that
/// exact order (preferring Python >= 3.10 for PEP 634 match/case checks) plus validated
/// $HOME/.local/bin and exec by absolute path. Skips are appended to <td>/skips.log.
// !caps: !fs-ro
pub fn xar_exec_file_p(p: Val) -> Val {
    let st = sys_stat(p);
    ((!st.is_none()) && ((!(al_truthy(&(nth(3, st))))) && (!((nth(2, st) & 73) == 0))))
}

/// Check that a system directory/binary (e.g. /usr/local/bin/python3) is not world-writable and
/// (if group-writable) is owned by root or current user's group.
// !caps: !exec
pub fn xar_trusted_sys_path_p(p: Val) -> Val {
    let sh_cmd = "chk() { m=$(ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ????????w*) return 1;; ?????w*) set -- \"$1\" $m; [ \"$4\" = root ] || [ -O \"$1\" ] || return 1;; esac; return 0; }; d=$(dirname -- \"$1\"); [ -f \"$1\" ] && [ -x \"$1\" ] && chk \"$d\" && chk \"$1\"";
    let ex = sys_exec(vec!["/bin/sh", "-c", sh_cmd, "_", p], "");
    (head(ex) == 0)
}

/// Probe a list of standard binary directories for an executable regular file matching the requested
/// tool name.
// !caps: !fs-ro
pub fn xar_which_loop(name: Val, dirs: Val) -> Val {
    if dirs.is_none() {
        ""
    } else {
        let p = concat(head(dirs), "/", name);
        if al_truthy(&(xar_exec_file_p(p))) {
            p
        } else {
            xar_which_loop(name, tail(dirs))
        }
    }
}

/// Safely locate an executable in `$HOME/.local/bin` only if both directory and binary pass ownership
/// and non-world-writable checks.
// !caps: !exec
pub fn xar_which_local(name: Val) -> Val {
    let sh_cmd = "chk() { [ -O \"$1\" ] || return 1; m=$(ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ????????w*) return 1;; ?????w*) set -- \"$1\" $m; g=$(id -gn 2>/dev/null) || return 1; [ \"$5\" = \"$g\" ] || return 1;; esac; return 0; }; case \"$1\" in ''|.|*/*|*..*) exit 1;; esac; nl='\n'; case \"$HOME\" in /*) case \"$HOME\" in */..|*/../*|*\"$nl\"*) ;; *) p=\"$HOME/.local/bin/$1\"; if [ -f \"$p\" ] && [ -x \"$p\" ] && chk \"$HOME/.local/bin\" && chk \"$p\"; then printf '%s' \"$p\"; exit 0; fi ;; esac ;; esac";
    let ex = sys_exec(vec!["/bin/sh", "-c", sh_cmd, "_", name], "");
    if (head(ex) == 0) {
        head(tail(ex))
    } else {
        ""
    }
}

/// Probe a candidate Python binary to ensure its version is >= 3.10 as required by rendered Python code.
// !caps: !exec
pub fn xar_py310_ok_p(p: Val) -> Val {
    let ex = sys_exec(vec![p, "-c", "import sys; sys.exit(0 if sys.version_info >= (3, 10) else 1)"], "");
    (head(ex) == 0)
}

/// Scan candidate Python paths with executable and optional `/usr/local/` trust checks, preferring the first >= 3.10 interpreter while keeping an older fallback.
// !caps: (!fs-ro !exec)
pub fn xar_which_py_loop(cands: Val, first_any: Val, check_trust: Val) -> Val {
    if cands.is_none() {
        (None, first_any)
    } else {
        let p = head(cands);
        if ((p.len() > 0) &&
            al_truthy(&(xar_exec_file_p(p))) &&
            ((!al_truthy(&(check_trust))) ||
                (!(al_truthy(&(string_eq_at(p, 0, "/usr/local/"))))) ||
                al_truthy(&(xar_trusted_sys_path_p(p))))) {
            if al_truthy(&(xar_py310_ok_p(p))) {
                (true, p)
            } else {
                xar_which_py_loop(tail(cands), (if (first_any == "") { p } else { first_any }), check_trust)
            }
        } else {
            xar_which_py_loop(tail(cands), first_any, check_trust)
        }
    }
}

/// Resolve the best available `python3` binary across trusted system paths first, then user-owned `~/.local/bin` versioned candidates.
// !caps: (!fs-ro !exec)
pub fn xar_which_py() -> Val {
    let (ok0, p0) = xar_which_py_loop(vec!["/usr/bin/python3", "/bin/python3", "/usr/local/bin/python3"], "", true);
    if al_truthy(&(ok0)) {
        p0
    } else {
        let loc_cands = vec![
            xar_which_local("python3"),
            xar_which_local("python3.12"),
            xar_which_local("python3.11"),
            xar_which_local("python3.10")
        ];
        let (_ok1, p1) = xar_which_py_loop(loc_cands, p0, None);
        p1
    }
}

/// Resolve an optional host tool (`python3`/`node`) to its absolute path across standard bin dirs and
/// validated `$HOME/.local/bin`.
// !caps: (!fs-ro !exec)
pub fn xar_which(name: Val) -> Val {
    if (name == "python3") {
        xar_which_py()
    } else {
        let p = xar_which_loop(name, vec!["/usr/bin", "/bin", "/usr/local/bin"]);
        if (p == "") {
            xar_which_local(name)
        } else {
            p
        }
    }
}

/// Verify that a cached tool path from the self-test temp directory still points to a trusted system or owned `~/.local/bin` executable.
// !caps: (!fs-ro !exec)
pub fn xar_trusted_cached_tool_p(name: Val, p: Val) -> Val {
    if (p == "") {
        true
    } else if ((p == concat("/usr/bin/", name)) || (p == concat("/bin/", name))) {
        xar_exec_file_p(p)
    } else if (p == concat("/usr/local/bin/", name)) {
        (if al_truthy(&(xar_exec_file_p(p))) { xar_trusted_sys_path_p(p) } else { None })
    } else if (name == "python3") {
        (
            (p == xar_which_local("python3")) ||
            (
                (p == xar_which_local("python3.12")) ||
                ((p == xar_which_local("python3.11")) || (p == xar_which_local("python3.10")))
            )
        )
    } else {
        (p == xar_which_local(name))
    }
}

/// Confirm that a self-test cache directory is a non-symlink, user-owned `0700` directory before trusting cached tool paths inside it.
// !caps: !exec
pub fn xar_cache_dir_safe_p(td: Val) -> Val {
    let sh_cmd = "[ -d \"$1\" ] && [ ! -L \"$1\" ] && [ -O \"$1\" ] && [ \"$(stat -c '%a' -- \"$1\" 2>/dev/null)\" = 700 ]";
    let ex = sys_exec(vec!["/bin/sh", "-c", sh_cmd, "_", td], "");
    (head(ex) == 0)
}

/// Atomically write a resolved tool path (`chmod 600` + rename) into `td` so parallel self-test workers skip redundant tool discovery.
// !caps: !exec
pub fn xar_write_tool_cache(td: Val, name: Val, p: Val) -> Val {
    let sh_cmd = "t=$(mktemp \"$1/.tmp.tool.XXXXXX\") || exit 1; printf '%s' \"$3\" > \"$t\" && chmod 600 -- \"$t\" && mv -f -- \"$t\" \"$1/tool_$2.path\" || { rm -f -- \"$t\"; exit 1; }";
    sys_exec(vec!["/bin/sh", "-c", sh_cmd, "_", td, name, p], "")
}

/// Read-only cached lookup inside self-test temp dir (written atomically by xar-preflight-td before
/// spawning workers). Strictly validates both td ownership/mode and the cached executable against
/// the trusted system/$HOME/.local/bin allowlist; refuses any untrusted path.
// !caps: (!fs !exec)
pub fn xar_which_cached(name: Val, ref_path: Val) -> Val {
    let td = xar_td_of(ref_path);
    let cf = (if (td == "") { "" } else { concat(td, "/tool_", name, ".path") });
    if ((cf.len() > 0) && (!sys_stat(cf).is_none()) && al_truthy(&(xar_cache_dir_safe_p(td)))) {
        let p = read_file(cf);
        if al_truthy(&(xar_trusted_cached_tool_p(name, p))) {
            p
        } else {
            xar_which(name)
        }
    } else {
        xar_which(name)
    }
}

/// Extract the `xa_render_st_*` self-test temporary directory prefix from a test file path for skip
/// logging.
pub fn xar_td_of(path: Val) -> Val {
    let pos = string_find(path, "xa_render_st_", 0);
    if (pos < 0) {
        ""
    } else {
        let sl = string_find(path, "/", pos);
        if (sl < 0) {
            path
        } else {
            (&path[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        }
    }
}

/// Extract the enclosing self-test temp directory (including per-case `c_<idx>` subdirectories) from a path so `[SKIP]` notices log to the right `skips.log`.
pub fn xar_skip_td_of(path: Val) -> Val {
    let pos = string_find(path, "xa_render_st_", 0);
    if (pos < 0) {
        ""
    } else {
        let sl = string_find(path, "/", pos);
        if (sl < 0) {
            path
        } else {
            let nxt = al_wrap((sl + 1));
            if al_truthy(&(string_eq_at(path, nxt, "c_"))) {
                let sl2 = string_find(path, "/", nxt);
                if (sl2 < 0) {
                    path
                } else {
                    (&path[0..sl2] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                }
            } else {
                (&path[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
            }
        }
    }
}

/// Emit an explicit `[SKIP]` line for a missing optional tool and record it in the self-test
/// `skips.log`.
// !caps: (!io !fs)
pub fn xar_skip(tool: Val, label: Val, ref_path: Val) -> Val {
    let td = xar_skip_td_of(ref_path);
    print(concat("[SKIP] ", label, ": ", tool, " not found"));
    if (td == "") {
        None;
    } else {
        let lp = concat(td, "/skips.log");
        let old = (if sys_stat(lp).is_none() { "" } else { read_file(lp) });
        write_file(lp, concat(old, tool, "|", label, "\n"));
    }
    None
}

/// Count newline characters in a string (used to tally recorded `[SKIP]` entries in `skips.log`).
pub fn xar_count_nl(s: Val, idx: Val, acc: Val) -> Val {
    if (idx >= s.len()) {
        acc
    } else {
        xar_count_nl(s, al_wrap((idx + 1)), (if (al_at(s, idx) == 10) { al_wrap((acc + 1)) } else { acc }))
    }
}

/// Read `skips.log` from the self-test temp directory and return the total number of skipped
/// optional-tool checks.
// !caps: !fs
pub fn xar_skip_count(td: Val) -> Val {
    let lp = concat(td, "/skips.log");
    if sys_stat(lp).is_none() {
        0
    } else {
        xar_count_nl(read_file(lp), 0, 0)
    }
}

/// "t" / "nil" / "skip" for report details
pub fn xar_okstr(ok: Val, err: Val) -> Val {
    if (err == "SKIPPED") {
        "skip"
    } else if al_truthy(&(ok)) {
        "t"
    } else {
        "nil"
    }
}

/// Run an optional tool and compare trimmed stdout against `want`, returning (values ok-p detail-str).
/// When `tool-path` is empty, logs `[SKIP]` and returns `(values t "SKIPPED")` without substituting expected stdout.
// !caps: (!io !fs !exec)
pub fn xar_exec_expect(tool_name: Val, tool_path: Val, argv: Val, stdin_s: Val, want: Val, label: Val, ref_path: Val) -> Val {
    if (tool_path == "") {
        xar_skip(tool_name, label, ref_path);
        (true, "SKIPPED")
    } else {
        let res = sys_exec(argv, stdin_s);
        let rc = head(res);
        let got = xar_trim(head(tail(res)));
        let err = xar_trim(nth(2, res));
        if ((rc == 0) && (got == want)) {
            (true, got)
        } else {
            (None, concat("rc=", rc.to_string(), " got=", got, " err=", err))
        }
    }
}

/// Boolean form of `xar-exec-expect` for `let*` bindings: true when the live run matched `want` or the
/// optional tool is absent (an explicit `[SKIP]` is logged; expected stdout is never substituted).
// !caps: (!io !fs !exec)
pub fn xar_exec_expect_ok(tool_name: Val, tool_path: Val, argv: Val, stdin_s: Val, want: Val, label: Val, ref_path: Val) -> Val {
    let (ok, _det) = xar_exec_expect(tool_name, tool_path, argv, stdin_s, want, label, ref_path);
    ok
}

/// Return a parenthetical note when either optional live-execution detail is "SKIPPED", or "" when both ran.
pub fn xar_live_skip_note(d1: Val, d2: Val) -> Val {
    if ((d1 == "SKIPPED") || (d2 == "SKIPPED")) {
        " (optional live exec SKIPPED)"
    } else {
        ""
    }
}

/// Run dependency preflight for optional external validator tools, print availability, and cache resolved paths in `td` for parallel workers.
// !caps: (!io !fs !exec)
pub fn xar_preflight_td(td: Val) -> Val {
    print("--- dependency preflight (python3/node/tsc/gofmt/erlc/erl/rustc/g++/go/swiftc/kotlinc are optional; checks needing them [SKIP] when missing) ---");
    {
        let py = xar_which("python3");
        let nd = xar_which("node");
        let tsc = xar_which("tsc");
        let gf = xar_which("gofmt");
        let el = xar_which("erlc");
        let erl = xar_which("erl");
        let rs = xar_which("rustc");
        let gp = xar_which("g++");
        let go = xar_which("go");
        let sw = xar_which("swiftc");
        let kt = xar_which("kotlinc");
        xar_write_tool_cache(td, "go", go);
        xar_write_tool_cache(td, "python3", py);
        xar_write_tool_cache(td, "node", nd);
        xar_write_tool_cache(td, "tsc", tsc);
        xar_write_tool_cache(td, "gofmt", gf);
        xar_write_tool_cache(td, "erlc", el);
        xar_write_tool_cache(td, "erl", erl);
        xar_write_tool_cache(td, "rustc", rs);
        xar_write_tool_cache(td, "g++", gp);
        xar_write_tool_cache(td, "swiftc", sw);
        xar_write_tool_cache(td, "kotlinc", kt);
        print(concat("  python3: ", (if (py == "") { "MISSING" } else { py })));
        print(concat("  node: ", (if (nd == "") { "MISSING" } else { nd })));
        print(concat("  tsc: ", (if (tsc == "") { "MISSING" } else { tsc })));
        print(concat("  gofmt: ", (if (gf == "") { "MISSING" } else { gf })));
        print(concat("  erlc: ", (if (el == "") { "MISSING" } else { el })));
        print(concat("  erl: ", (if (erl == "") { "MISSING" } else { erl })));
        print(concat("  rustc: ", (if (rs == "") { "MISSING" } else { rs })));
        print(concat("  g++: ", (if (gp == "") { "MISSING" } else { gp })));
        print(concat("  go: ", (if (go == "") { "MISSING" } else { go })));
        print(concat("  swiftc: ", (if (sw == "") { "MISSING" } else { sw })));
        print(concat("  kotlinc: ", (if (kt == "") { "MISSING" } else { kt })));
    }
    print("--- end preflight ---")
}

/// Print the startup dependency preflight banner reporting whether optional host validator tools
/// were found.
// !caps: (!io !fs-ro !exec)
pub fn xar_preflight() -> Val {
    print("--- dependency preflight (python3/node/tsc/gofmt/erlc/erl/g++/swiftc/kotlinc are optional; checks needing them [SKIP] when missing) ---");
    {
        let py = xar_which("python3");
        let nd = xar_which("node");
        let tsc = xar_which("tsc");
        let gf = xar_which("gofmt");
        let el = xar_which("erlc");
        let erl = xar_which("erl");
        let gp = xar_which("g++");
        let sw = xar_which("swiftc");
        let kt = xar_which("kotlinc");
        print(concat("  python3: ", (if (py == "") { "MISSING" } else { py })));
        print(concat("  node: ", (if (nd == "") { "MISSING" } else { nd })));
        print(concat("  tsc: ", (if (tsc == "") { "MISSING" } else { tsc })));
        print(concat("  gofmt: ", (if (gf == "") { "MISSING" } else { gf })));
        print(concat("  erlc: ", (if (el == "") { "MISSING" } else { el })));
        print(concat("  erl: ", (if (erl == "") { "MISSING" } else { erl })));
        print(concat("  g++: ", (if (gp == "") { "MISSING" } else { gp })));
        print(concat("  swiftc: ", (if (sw == "") { "MISSING" } else { sw })));
        print(concat("  kotlinc: ", (if (kt == "") { "MISSING" } else { kt })));
    }
    print("--- end preflight ---")
}

/// Syntax-check a rendered Python file via `python3 -c 'import ast...'`, returning `(values t
/// "SKIPPED")` if `python3` is absent.
// !caps: (!io !fs !exec)
pub fn xar_validate_py(path: Val) -> Val {
    let py = xar_which_cached("python3", path);
    if (py == "") {
        xar_skip("python3", concat("python syntax check ", path), path);
        (true, "SKIPPED")
    } else {
        let res = sys_exec(vec![py, "-c", "import ast, sys; ast.parse(open(sys.argv[1]).read())", path], "");
        ((head(res) == 0), nth(2, res))
    }
}

/// Syntax-check a rendered JS file via `node --check`, returning `(values t "SKIPPED")` if `node` is
/// absent.
// !caps: (!io !fs !exec)
pub fn xar_validate_js(path: Val) -> Val {
    let node = xar_which_cached("node", path);
    if (node == "") {
        xar_skip("node", concat("javascript syntax check ", path), path);
        (true, "SKIPPED")
    } else {
        let res = sys_exec(vec![node, "--check", path], "");
        ((head(res) == 0), nth(2, res))
    }
}

/// Validate rendered TypeScript via Node `stripTypeScriptTypes` plus ESM `--check`, returning
/// `(values t "SKIPPED")` if `node` or `stripTypeScriptTypes` is unavailable.
// !caps: (!io !fs !exec)
pub fn xar_validate_ts(path: Val) -> Val {
    let node = xar_which_cached("node", path);
    if (node == "") {
        xar_skip("node", concat("typescript syntax check ", path), path);
        (true, "SKIPPED")
    } else {
        let js_cmd = concat("const fs=require('fs'), m=require('module'), cp=require('child_process');", "if(typeof m.stripTypeScriptTypes!=='function'){process.stdout.write('NO_STRIP_TS');process.exit(0);}", "const out=m.stripTypeScriptTypes(fs.readFileSync(process.argv[1],'utf8'),{mode:'transform'});", "const r=cp.spawnSync(process.execPath,['--input-type=module','--check'],{input:out,encoding:'utf8'});", "if(r.status!==0){process.stderr.write(r.stderr||'esm check failed');process.exit(r.status||1);}");
        let res = sys_exec(vec![node, "-e", js_cmd, path], "");
        if ((head(res) == 0) && (nth(1, res) == "NO_STRIP_TS")) {
            xar_skip("node(stripTypeScriptTypes)", concat("typescript syntax check ", path), path);
            (true, "SKIPPED")
        } else {
            ((head(res) == 0), nth(2, res))
        }
    }
}

/// Validate self-contained rendered Rust via `rustc --edition=2021 --crate-type=lib --emit=metadata`,
/// returning `(values t "SKIPPED")` if `rustc` is absent.
// !caps: (!io !fs !exec)
pub fn xar_validate_rust(path: Val, td: Val) -> Val {
    let rs = xar_which_cached("rustc", path);
    if (rs == "") {
        xar_skip("rustc", concat("rust syntax check ", path), path);
        (true, "SKIPPED")
    } else {
        let rmeta = xar_path_join(td, "check.rmeta");
        let res = sys_exec(vec![rs, "--edition=2021", "--crate-type=lib", "--emit=metadata", "-o", rmeta, path], "");
        xar_safe_unlink(rmeta);
        ((head(res) == 0), nth(2, res))
    }
}

/// Validate rendered Go output syntax via `gofmt -e`, reporting an explicit `[SKIP]` when `gofmt` is absent.
// !caps: (!io !fs !exec)
pub fn xar_validate_go(path: Val) -> Val {
    let gf = xar_which_cached("gofmt", path);
    if (gf == "") {
        xar_skip("gofmt", "go syntax check", path);
        (true, "SKIPPED")
    } else {
        let res = sys_exec(vec![gf, "-e", path], "");
        ((head(res) == 0), nth(2, res))
    }
}

/// Validate rendered Erlang output by compiling with `erlc` into a temp directory, reporting an explicit `[SKIP]` when `erlc` is absent.
// !caps: (!io !fs !exec)
pub fn xar_validate_erl(path: Val, td: Val) -> Val {
    let erlc = xar_which_cached("erlc", path);
    if (erlc == "") {
        xar_skip("erlc", "erlang erlc check", path);
        (true, "SKIPPED")
    } else {
        let res = sys_exec(vec![erlc, "-o", td, path], "");
        ((head(res) == 0), concat(nth(1, res), nth(2, res)))
    }
}

/// Validate rendered C++20 output via `g++ -std=c++20 -Wall -Wextra -Werror -fsyntax-only`, reporting an explicit `[SKIP]` when `g++` is absent.
// !caps: (!io !fs !exec)
pub fn xar_validate_cpp(path: Val) -> Val {
    let gpp = xar_which_cached("g++", path);
    if (gpp == "") {
        xar_skip("g++", "c++20 syntax check", path);
        (true, "SKIPPED")
    } else {
        let res = sys_exec(vec![gpp, "-std=c++20", "-Wall", "-Wextra", "-Werror", "-fsyntax-only", path], "");
        ((head(res) == 0), nth(2, res))
    }
}

/// Compile a rendered C++20 program with `tool` (`g++` or `clang++`) under `-std=c++20 -Wall -Wextra -Werror` and execute it, expecting exit 0 and `want-out`.
// !caps: (!io !fs !exec)
pub fn xar_compile_run_cpp(tool: Val, path: Val, td: Val, want_out: Val) -> Val {
    let bin = xar_which_cached(tool, path);
    if (bin == "") {
        xar_skip(tool, concat("c++20 compile+run (", tool, ")"), path);
        (true, "SKIPPED")
    } else {
        let exe = xar_path_join(td, concat("run_", tool));
        let cres = sys_exec(vec![bin, "-std=c++20", "-Wall", "-Wextra", "-Werror", path, "-o", exe], "");
        if (!(head(cres) == 0)) {
            xar_safe_unlink(exe);
            (None, concat(tool, " compile: ", nth(2, cres)))
        } else {
            let rres = sys_exec(vec![exe], "");
            xar_safe_unlink(exe);
            if ((head(rres) == 0) && (nth(1, rres) == want_out)) {
                (true, "")
            } else {
                (None, concat(tool, " run rc=", head(rres).to_string(), " out=", nth(1, rres), " err=", nth(2, rres)))
            }
        }
    }
}

/// Synthetic Alien program exercising exports, structs, shadowing `let*`, `mv-let`, `case`, `cond`,
/// `match`, f64, vectors, and quotes.
pub fn xar_st_synthetic_src() -> Val {
    concat("(export calc-pt)\n", "(defstruct pt x y)\n", "(defstruct box tag inner)\n", "(defun-local helper-inc (x)\n", "  (let* ((x (fx+ x 1))\n", "         (y (fx* x 2))\n", "         (x (fx+ y 3)))\n", "    x))\n", "(defun match-stmt-demo (bx)\n", "  (match bx\n", "    ((box 'ok (pt px py)) (fx+ px py))\n", "    (_ 0)))\n", "(defun calc-pt (a b s m v)\n", "  (let ((pt1 (make-pt a b))\n", "        (a (fx+ a 10)))\n", "    (mv-let (q r) (values (fx+ a b) (mod a 3))\n", "      (let* ((fn (lambda (k) (fx+ k q)))\n", "             (sub (slice s 0 2))\n", "             (ch (char-code-at sub 0))\n", "             (mv1 (map-put (make-map) 'k r))\n", "             (has (map-has mv1 'k))\n", "             (got (map-get mv1 'k))\n", "             (v0 (vec-ref v 0))\n", "             (fv (f64+ (f64 1) (f64 \"2.5\")))\n", "             (c1 (case got ((0 1) 'low) (2 'two) (else 'other)))\n", "             (c2 (cond ((null has) (error \"missing\")) ((fx> ch 0) (funcall fn r)) (t 0)))\n", "             (m1 (match (make-box 'ok pt1)\n", "                   ((box 'ok (pt px py)) (fx+ px py))\n", "                   (_ (error \"bad box\")))))\n", "        (let ((e1 (+ 1 (let ((z 2)) (if (fx= z 2) (fx+ m1 c2) (error \"never\"))))))\n", "          (values e1 v0 fv c1 (helper-inc 4) #(1 2 3) '(a 1 \"x\")))))))\n")
}

/// Strip trailing ASCII whitespace and newlines from a string.
pub fn xar_trim_ws_end(s: Val, i: Val) -> Val {
    if (i <= 0) {
        ""
    } else {
        let cc = al_at(s, al_wrap((i - 1)));
        if ((cc == 10) || (cc == 13) || (cc == 32) || (cc == 9)) {
            xar_trim_ws_end(s, al_wrap((i - 1)))
        } else {
            (&s[0..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        }
    }
}

/// Convenience wrapper trimming trailing whitespace from a string (e.g. `sys-exec` stdout).
pub fn xar_trim(s: Val) -> Val {
    xar_trim_ws_end(s, s.len())
}

/// Create a scratch `/tmp/xa_render_st_XXXXXX` directory via `mktemp -d` for self-test syntax and
/// execution checks.
// !caps: !exec
pub fn xar_make_temp_dir() -> Val {
    let res = sys_exec(vec!["mktemp", "-d", "/tmp/xa_render_st_XXXXXX"], "");
    if (head(res) == 0) {
        let raw = nth(1, res);
        let td = xar_trim_ws_end(raw, raw.len());
        if (td.len() > 0) {
            td
        } else {
            None
        }
    } else {
        None
    }
}

/// Remove `skips.log` and the self-test temporary directory once all checks complete.
// !caps: (!fs-rw !exec)
pub fn xar_rm_temp_dir(td: Val) -> Val {
    if (!td.is_none()) {
        sys_exec(vec!["/bin/rm", "-rf", "--", td], "")
    } else {
        None
    }
}

/// Self-test rendering the synthetic all-features program to py/js/ts/rust and validating Python/JS
/// syntax and idioms.
// !caps: (!io !fs !exec)
pub fn xar_st_synthetic(td: Val) -> Val {
    xar_with_parsed(
        "synthetic-all-features",
        forms,
        xar_st_synthetic_src(),
        xar_st_m_render(forms, (py_out("py", true))(js_out("js", true), ts_out("ts"), rs_out("rust")), xar_with_py_js_check(
            td,
            "syn",
            py_out,
            js_out,
            py_ok,
            py_err,
            js_ok,
            js_err,
            {
                let has_pure = if al_truthy(&(xar_has_all(py_out, "pure view (python)", "0 effectful"))) {
                    xar_has_all(js_out, "pure view (js)", "0 effectful")
                } else {
                    None
                };
                let has_idioms = if al_truthy(&(xar_has_all(py_out, "@dataclass(frozen=True)", "match "))) {
                    if al_truthy(&(xar_str_contains_p(js_out, "function "))) {
                        if al_truthy(&(xar_str_contains_p(ts_out, "export interface "))) {
                            xar_str_contains_p(rs_out, "pub struct ")
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                };
                let ok = if al_truthy(&(py_ok)) {
                    if al_truthy(&(js_ok)) {
                        (if al_truthy(&(has_pure)) { has_idioms } else { None })
                    } else {
                        None
                    }
                } else {
                    None
                };
                xar_st_report("synthetic-all-features", ok, if al_truthy(&(ok)) {
                    "py ast.parse=0, js node--check=0, ts/rust idioms ok"
                } else {
                    concat(xar_st_m_okstrs("py_ok"(py_ok, py_err), "js_ok"(js_ok, js_err)), xar_st_m_flags("pure"(has_pure), "idioms"(has_idioms)), " py_err=", py_err, " js_err=", js_err)
                })
            }
        ))
    )
}

/// Self-test verifying pure-by-default banners, static capability comments/tags (`!io`, `!fs-ro`,
/// `!dyn`, `!exec`), and absence of legacy `!pure`/`!IMPURE` markers.
// !caps: (!io !fs !exec)
pub fn xar_st_effects_pure_by_default(td: Val) -> Val {
    let src = concat("(def pure-add ((x i64) (y i64)) -> i64 (+ x y))\n", "(def log-msg ((s str)) -> i64 !io (print s) 0)\n", "(def read-and-log ((p str)) -> i64 (!io !fs-ro) (print (read-file p)) 0)\n", "(def apply-dyn ((f (fn (i64) i64)) (x i64)) -> i64 !dyn (funcall f x))\n", "(def run-cmd ((cmd str)) -> i64 !exec (car (sys-exec (list cmd) \"\")))\n");
    xar_with_parsed(
        "effects-pure-by-default",
        forms,
        src,
        {
            let (py_out, _d1, _s1, ef1, _l1) = xar_render_program(forms, "py", None);
            xar_st_m_render(forms, js_out("js")(ts_out("ts"), rs_out("rust")), {
                let (cmp_out, _d5, _s5, ef5, _l5) = xar_render_program(forms, "compact", None);
                xar_with_py_js_check(
                    td,
                    "eff",
                    py_out,
                    js_out,
                    py_ok,
                    py_err,
                    js_ok,
                    js_err,
                    {
                        let re_cmp = xar_parse_lisp(cmp_out);
                        let no_legacy = (
                            (!(al_truthy(&(xar_str_contains_p(py_out, "!IMPURE"))))) &&
                            (
                                (!(al_truthy(&(xar_str_contains_p(js_out, "!IMPURE"))))) &&
                                (
                                    (!(al_truthy(&(xar_str_contains_p(py_out, "!pure"))))) &&
                                    (!(al_truthy(&(xar_str_contains_p(js_out, "@pure")))))
                                )
                            )
                        );
                        let has_banner = if (ef1 == 4) {
                            if (ef5 == 4) {
                                if al_truthy(&(xar_has_all(
                                        py_out,
                                        "[Alien pure view (python) | 5 fns, 0 structs | 4 effectful]",
                                        "effects: sys-exec=1"
                                    ))) {
                                    xar_str_contains_p(js_out, "[Alien pure view (js) | 5 fns, 0 structs | 4 effectful]")
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        };
                        let has_caps = if al_truthy(&(xar_has_all(
                                py_out,
                                "# !caps: !io\n",
                                "# !caps: (!io !fs-ro)\n",
                                "# !caps: !dyn\n",
                                "# !caps: !exec\n"
                            ))) {
                            if al_truthy(&(xar_has_all(js_out, "@caps !io", "@caps (!io !fs-ro)", "@caps !dyn"))) {
                                if al_truthy(&(xar_str_contains_p(ts_out, "@caps !dyn"))) {
                                    if al_truthy(&(xar_has_all(rs_out, "// !caps: !dyn\n", "// !caps: (!io !fs-ro)\n"))) {
                                        if (!head(re_cmp).is_none()) {
                                            xar_has_all(cmp_out, "-> i64 !io", "-> i64 (!io !fs-ro)", "-> i64 !dyn")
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
                        let ok = if al_truthy(&(py_ok)) {
                            if al_truthy(&(js_ok)) {
                                if al_truthy(&(no_legacy)) {
                                    (if al_truthy(&(has_banner)) { has_caps } else { None })
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        };
                        xar_st_report("effects-pure-by-default", ok, if al_truthy(&(ok)) {
                            "py ast.parse=0, js node--check=0, pure-by-default & !io/!fs-ro/!dyn/!exec ok"
                        } else {
                            concat(xar_st_m_okstrs("py_ok"(py_ok, py_err), "js_ok"(js_ok, js_err)), xar_st_m_flags("leg"(no_legacy), "bnr"(has_banner), "caps"(has_caps)), " py_err=", py_err, " js_err=", js_err)
                        })
                    }
                )
            })
        }
    )
}

/// Stress self-test rendering `bench/mini_alien.aln` (when present) to Python and JS and
/// syntax-checking both.
// !caps: (!io !fs !exec)
pub fn xar_st_mini_alien(td: Val) -> Val {
    if (!al_truthy(&(xar_regular_file_p("bench/mini_alien.aln")))) {
        xar_skip("bench/mini_alien.aln", "stress-mini-alien", concat(td, "/x"));
        true
    } else {
        let t0 = sys_time_ns();
        xar_with_parsed(
            "stress-mini-alien",
            forms,
            read_file("bench/mini_alien.aln"),
            {
                let (py_out, df, _st, _imp, pyl) = xar_render_program(forms, "py", None);
                let (js_out, _df2, _st2, _imp2, jsl) = xar_render_program(forms, "js", None);
                let dt_ms = xar_format_ms((sys_time_ns() - t0));
                xar_with_py_js_check(
                    td,
                    "mini",
                    py_out,
                    js_out,
                    py_ok,
                    py_err,
                    js_ok,
                    js_err,
                    {
                        let ok = (if al_truthy(&(py_ok)) { js_ok } else { None });
                        xar_st_report("stress-mini-alien", ok, if al_truthy(&(ok)) {
                            concat("defuns=", df.to_string(), " py_lines=", pyl.to_string(), " js_lines=", jsl.to_string(), " render_ms=", dt_ms)
                        } else {
                            concat(xar_st_m_okstrs("py_ok"(py_ok, py_err), "js_ok"(js_ok, js_err)), " py_err=", py_err, " js_err=", js_err)
                        })
                    }
                )
            }
        )
    }
}

/// Self-test checking gradual type hints, PEP 484 / JSDoc / TS / Rust signatures, typed containers,
/// and short alias ops across all 4 target languages.
// !caps: (!io !fs !exec)
pub fn xar_st_typed_hints(td: Val) -> Val {
    let src = concat("(defstruct point (x i64) (y i64))\n", "(defstruct box (val f64))\n", "(defstruct legacy-pt (x y))\n", "(defstruct node (tag sym) val (next any))\n", "(struct pair-box (a i64) (b str))\n", "(defun add-pts ((a point) (b point)) -> point\n", "  (let (((x i64) (fx+ (point-x a) (point-x b)))\n", "        ((y i64) (fx+ (point-y a) (point-y b))))\n", "    (make-point x y)))\n", "(defun-local stats-fn ((xs (list i64)) (m (map str i64)) (fv f64-vec) n (f (fn (i64) i64))) -> (values i64 str)\n", "  (let* (((k i64) (funcall f (vec-ref xs 0)))\n", "         (v (f64-vec-ref fv 0)))\n", "    (values (fx+ k (map-get m \"a\")) (number-to-string n))))\n", "(def short-ops ((s str) (xs (list i64)) (v f64)) -> (values i64 str)\n", "  (bind (k c) (values (len xs) (byte s 0))\n", "    (let* ((m0 (map))\n", "           (m1 (map \"a\" k \"b\" c))\n", "           (m2 (put m1 \"c\" (int v)))\n", "           (m3 (del m2 \"b\"))\n", "           (ok (has m3 \"a\"))\n", "           (g (get m3 \"a\"))\n", "           (s1 (cat (sub s 0 1) (str g)))\n", "           (x0 (at xs 0))\n", "           (sy (sym s1)))\n", "      (values (if ok (+ x0 g) 0) (str sy)))))\n", "(def- local-inc ((x i64)) -> i64 (+ x 1))\n");
    xar_with_parsed(
        "typed-hints-all-langs",
        forms,
        src,
        xar_st_m_render(forms, py_out("py")(js_out("js"), ts_out("ts"), rs_out("rust")), xar_with_py_js_check(
            td,
            "ty",
            py_out,
            js_out,
            py_ok,
            py_err,
            js_ok,
            js_err,
            {
                let py_chk = xar_has_all(
                    py_out,
                    "def add_pts(a: Point, b: Point) -> Point:",
                    "x: int",
                    "val: float",
                    "list[int]",
                    "dict[str, int]",
                    "list[float]",
                    "tuple[int, str]",
                    "y: object",
                    "class PairBox:",
                    "def short_ops(s: str, xs: list[int], v: float) -> tuple[int, str]:",
                    "al_at(s, 0)",
                    "al_int(v)",
                    "map_del(m2, \"b\")",
                    "def local_inc(x: int) -> int:"
                );
                let js_chk = xar_has_all(
                    js_out,
                    "@param {Point}",
                    "@returns {Point}",
                    "new Map([[\"a\", k], [\"b\", c]])",
                    "al_at(s, 0n)",
                    "al_int(v)"
                );
                let ts_chk = xar_has_all(
                    ts_out,
                    "export function addPts(a: Point, b: Point): Point",
                    "readonly x: bigint;",
                    "readonly val: number;",
                    "ReadonlyMap<string, bigint>",
                    "Float64Array",
                    "export interface PairBox",
                    "export function shortOps(s: string, xs: readonly bigint[], v: number): [bigint, string]",
                    "new Map()",
                    "al_len(xs)"
                );
                let rs_chk = xar_has_all(
                    rs_out,
                    "pub fn add_pts(a: Point, b: Point) -> Point",
                    "pub x: i64,",
                    "pub val: f64,",
                    "HashMap<String, i64>",
                    "Vec<f64>",
                    "pub struct PairBox",
                    "pub fn short_ops(s: String, xs: Vec<i64>, v: f64) -> (i64, String)",
                    "HashMap::new()",
                    "HashMap::from([(\"a\", k), (\"b\", c)])",
                    "al_at(s, 0)",
                    "(v as i64)",
                    "g.to_string()"
                );
                let ok = if al_truthy(&(py_ok)) {
                    if al_truthy(&(js_ok)) {
                        if al_truthy(&(py_chk)) {
                            (if al_truthy(&(js_chk)) { (if al_truthy(&(ts_chk)) { rs_chk } else { None }) } else { None })
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                };
                xar_st_report("typed-hints-all-langs", ok, if al_truthy(&(ok)) {
                    "py ast.parse=0 + PEP484, js node--check=0 + JSDoc, ts/rust typed ok"
                } else {
                    concat(xar_st_m_okstrs("py_ok"(py_ok, py_err), "js_ok"(js_ok, js_err)), xar_st_m_flags("py_chk"(py_chk), "js_chk"(js_chk), "ts_chk"(ts_chk), "rs_chk"(rs_chk)), " py_err=", py_err, " js_err=", js_err)
                })
            }
        ))
    )
}

/// Self-test verifying source-preserving compact rewriting: canonical renames, preserved
/// comments/quotes, shadowing safety, size shrink, and re-parse parity.
// !caps: !io
pub fn xar_st_compact() -> Val {
    let src = concat("; keep-this-comment!\n", "(defstruct pt (x i64) (y i64))\n", "(defun-local helper ((n i64)) -> i64 (fx+ n 1))\n", "(defun process ((s str) (i i64) (v vec) (fv f64-vec)) -> i64\n", "  (mv-let (a b) (values (string-length s) (vec-ref v 0))\n", "    (let* ((m0 (make-map))\n", "           (m1 (map-put m0 \"k\" (number-to-string a)))\n", "           (g (map-get m1 \"k\"))\n", "           (c (char-code-at s i))\n", "           (msg (string-append g \"\\n\\\"ok\\\"\"))\n", "           (q '(defun string-append map-get))\n", "           (fv-ok (fx+ (f64-vec-len fv) (f64->int (f64-vec-ref fv 0))))\n", "           (sh1 (let ((str \"x\")) (number-to-string 5)))\n", "           (sh2 (let ((sub (lambda (x) x))) (sub 1)))\n", "           (sh3 (let ((string-length (lambda (x) x)) (sub 1))\n", "                  (fx+ (string-length sub) (len msg)))))\n", "      (fx+ (helper b) (fx+ c (fx+ (string-length (car q)) (fx+ fv-ok (fx+ (string-length sh1) (fx+ sh2 sh3)))))))))\n");
    xar_with_parsed(
        "compact-rerender-roundtrip",
        forms,
        src,
        {
            let cmp_out = xar_st_m_rcmp_src(src, forms, HashMap::new());
            let has_renames = xar_has_all(
                cmp_out,
                "(def ",
                "(def- ",
                "(struct ",
                "(bind ",
                "(map)",
                "(cat ",
                "(get ",
                "(number-to-string a)",
                "(vec-ref v 0)",
                "(char-code-at s i)"
            );
            let has_comment = xar_str_contains_p(cmp_out, "; keep-this-comment!");
            let has_quote = xar_str_contains_p(cmp_out, "'(defun string-append map-get)");
            let has_f64vec = xar_has_all(cmp_out, "(f64-vec-len fv)", "(f64-vec-ref fv 0)");
            let has_shadow = xar_has_all(cmp_out, "(number-to-string 5)", "(sub 1)", "(string-length sub)");
            let has_types = xar_str_contains_p(cmp_out, "((s str) (i i64) (v vec) (fv f64-vec)) -> i64");
            let shrank_ok = ((cmp_out.len() < src.len()) && (xar_count_lines(cmp_out) == xar_count_lines(src)));
            let reparsed_std = xa_std_parse_lisp(cmp_out);
            let reparsed_fast = xar_parse_lisp(cmp_out);
            let parse_ok = (
                (!head(reparsed_fast).is_none()) &&
                ((xar_proper_list_len(reparsed_std) == 3) && (xar_proper_list_len(tail(reparsed_fast)) == 3))
            );
            let ok = if al_truthy(&(has_renames)) {
                if al_truthy(&(has_comment)) {
                    if al_truthy(&(has_quote)) {
                        if al_truthy(&(has_f64vec)) {
                            if al_truthy(&(has_shadow)) {
                                if al_truthy(&(has_types)) {
                                    (if al_truthy(&(shrank_ok)) { parse_ok } else { None })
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
            xar_st_report("compact-rerender-roundtrip", ok, if al_truthy(&(ok)) {
                "renames, comments, f64-vec, quote-safety, shadowing, shrink, and parse-lisp ok"
            } else {
                concat("renames=", xar_st_m_tf(has_renames), xar_st_m_flags("comment"(has_comment), "quote"(has_quote), "f64vec"(has_f64vec), "shadow"(has_shadow), "types"(has_types), "shrink"(shrank_ok), "parse"(parse_ok)))
            })
        }
    )
}

/// Self-test checking `(requires ...)` / `(ensures ...)` contract emission plus `i64-vec`, `f64-vec`,
/// and `xa-jit-sandbox` rendering across all 5 targets.
// !caps: (!io !fs !exec)
pub fn xar_st_contracts(td: Val) -> Val {
    let src = concat("(def clamp ((x i64) (lo i64) (hi i64)) -> i64\n", "  (requires (<= lo hi))\n", "  (ensures (and (>= result lo) (<= result hi)))\n", "  (if (< x lo) lo (if (> x hi) hi x)))\n", "(def vec-op-demo ((xs i64-vec) (fv f64-vec) (g f64-vec)) -> i64\n", "  (requires (> (vec-len xs) 0))\n", "  (ensures (>= result 0))\n", "  (let* ((v1 (i64-vec-make 3 1))\n", "         (v2 (i64-vec-from-list '(1 2 3)))\n", "         (v3 (i64-vec-set v1 0 9))\n", "         (s1 (i64-vec-sum v3))\n", "         (fv2 (f64-vec-set fv 0 (f64 1)))\n", "         (fsum (f64-vec-sum (f64-vec-scale (f64-vec-mul (f64-vec-add fv2 g) fv) (f64 2))))\n", "         (jb (xa-jit-sandbox '((def id (z) z)) \"id\" '(1))))\n", "    (if (and (i64-vecp v2) (f64-vecp fv)) (+ (i64-vec-len xs) (+ (i64-vec-ref v2 0) (+ s1 (int fsum)))) jb)))\n");
    xar_with_parsed(
        "contracts-and-wave1",
        forms,
        src,
        xar_st_m_render(forms, py_out("py")(js_out("js"), ts_out("ts"), rs_out("rust")), {
            let cmp_out = xar_st_m_rcmp_src(src, forms, HashMap::new());
            xar_with_py_js_check(
                td,
                "ctr",
                py_out,
                js_out,
                py_ok,
                py_err,
                js_ok,
                js_err,
                {
                    let py_chk = xar_has_all(
                        py_out,
                        "assert (lo <= hi), \"requires\"",
                        "assert ((result >= lo) and (result <= hi)), \"ensures\"",
                        "return result",
                        "xs: list[int]",
                        "f64_vec_set(",
                        "isinstance(fv, list)",
                        "sum("
                    );
                    let js_chk = xar_has_all(
                        js_out,
                        "@requires (lo <= hi)",
                        "@ensures ((result >= lo) && (result <= hi))",
                        "f64VecSet(",
                        "(fv instanceof Float64Array)",
                        "@param {bigint[]} xs"
                    );
                    let ts_chk = xar_has_all(
                        ts_out,
                        "@requires (lo <= hi)",
                        "@ensures ((result >= lo) && (result <= hi))",
                        "f64VecSet(",
                        "xs: bigint[]"
                    );
                    let rs_chk = xar_has_all(
                        rs_out,
                        "debug_assert!((lo <= hi));",
                        "debug_assert!(((result >= lo) && (result <= hi)));",
                        "xs: Vec<i64>",
                        "f64_vec_set(",
                        "let result ="
                    );
                    let cmp_chk = xar_has_all(
                        cmp_out,
                        "(requires (<= lo hi))",
                        "(requires (> (vec-len xs) 0))",
                        "(f64-vec-set ",
                        "(f64-vecp fv)",
                        "(ensures (>= result 0))"
                    );
                    let ok = if al_truthy(&(py_ok)) {
                        if al_truthy(&(js_ok)) {
                            if al_truthy(&(py_chk)) {
                                if al_truthy(&(js_chk)) {
                                    (if al_truthy(&(ts_chk)) { (if al_truthy(&(rs_chk)) { cmp_chk } else { None }) } else { None })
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
                    xar_st_report("contracts-and-wave1", ok, if al_truthy(&(ok)) {
                        "py/js/ts/rust/compact contracts + i64-vec/f64-vec/sandbox ok"
                    } else {
                        concat(xar_st_m_okstrs("py_ok"(py_ok, py_err), "js_ok"(js_ok, js_err)), xar_st_m_flags("py_chk"(py_chk), "js_chk"(js_chk), "ts_chk"(ts_chk), "rs_chk"(rs_chk), "cmp_chk"(cmp_chk)), " py_err=", py_err, " js_err=", js_err)
                    })
                }
            )
        })
    )
}

/// Self-test checking `(data ...)` ADTs, recursive Rust `Box<T>`, `t`/`else` match defaults,
/// `(decreases ...)` comments, and mmap/Unix-socket I/O accounting.
// !caps: (!io !fs !exec)
pub fn xar_st_adt_and_decreases(td: Val) -> Val {
    let src = concat("(data Expr (Lit (n i64)) (Add (a Expr) (b Expr)))\n", "(def eval-expr ((e Expr)) -> i64\n", "  (match e\n", "    ((Lit n) n)\n", "    ((Add a b) (+ (eval-expr a) (eval-expr b)))))\n", "(def sample-expr () -> Expr\n", "  (Add (Lit 2) (Lit 3)))\n", "(def is-lit ((e Expr)) -> i64\n", "  (match e\n", "    ((Lit _) 1)\n", "    (t 0)))\n", "(def is-lit-expr ((e Expr)) -> i64\n", "  (+ 0 (match e\n", "         ((Lit _) 1)\n", "         (t 0))))\n", "(def is-add ((e Expr)) -> i64\n", "  (match e\n", "    ((Add _ _) 1)\n", "    (else 0)))\n", "(def bool-t ((b bool)) -> i64\n", "  (match b\n", "    (t 1)\n", "    (else 0)))\n", "(def sum-to ((n i64)) -> i64\n", "  (requires (>= n 0))\n", "  (decreases n)\n", "  (ensures (>= result 0))\n", "  (if (= n 0) 0 (+ n (sum-to (- n 1)))))\n", "(def wave1-demo ((p str) (a f64) (x f64-vec) (y f64-vec)) -> i64\n", "  (let* ((raw (mmap-file p))\n", "         (ax (f64-vec-axpy a x y))\n", "         (st (xa-jit-sandbox-stats))\n", "         (srv (unix-listen \"/tmp/s\"))\n", "         (cli (unix-connect \"/tmp/s\"))\n", "         (acc (unix-accept srv))\n", "         (ln (unix-read-line acc))\n", "         (wr (unix-write cli \"ok\")))\n", "    (unix-close acc)\n", "    (unix-close cli)\n", "    (unix-close srv)\n", "    (+ (len raw) (+ (f64-vec-len ax) (+ (len st) (+ (len ln) wr))))))\n");
    xar_with_parsed(
        "adt-and-decreases",
        forms,
        src,
        xar_st_m_render(forms, py_out("py")(js_out("js"), ts_out("ts"), rs_out("rust")), {
            let cmp_out = xar_st_m_rcmp_src(src, forms, HashMap::new());
            xar_with_py_js_check(
                td,
                "adt",
                py_out,
                js_out,
                py_ok,
                py_err,
                js_ok,
                js_err,
                {
                    let py_chk = xar_has_all(
                        py_out,
                        "@dataclass(frozen=True)",
                        "class Lit:",
                        "class Add:",
                        "Expr = Lit | Add",
                        "case _:",
                        "case True:",
                        "(1 if isinstance(",
                        "# decreases: n",
                        "assert (n >= 0), \"requires\"",
                        "assert (result >= 0), \"ensures\"",
                        "mmap_file(",
                        "f64_vec_axpy(",
                        "xa_jit_sandbox_stats(",
                        "unix_listen(",
                        "effects: xa-jit-call=1, io=9"
                    );
                    let js_chk = xar_has_all(
                        js_out,
                        "@typedef",
                        "function Lit(n)",
                        "function Add(a, b)",
                        "} else {",
                        "(__xar_m === true)",
                        "// decreases: n",
                        "mmapFile(",
                        "f64VecAxpy("
                    );
                    let ts_chk = xar_has_all(
                        ts_out,
                        "export type Expr = ",
                        "export function Lit(",
                        "export function Add(",
                        "} else {",
                        "(__xar_m === true)",
                        "// decreases: n"
                    );
                    let rs_chk = xar_has_all(
                        rs_out,
                        "#[derive(Debug, Clone, PartialEq)]",
                        "pub enum Expr",
                        "Lit(i64),",
                        "Add(Box<Expr>, Box<Expr>),",
                        "Expr::Add(Box::new(Expr::Lit(2)), Box::new(Expr::Lit(3)))",
                        "_ => {",
                        "true => {",
                        "// decreases: n"
                    );
                    let cmp_fast = xar_parse_lisp(cmp_out);
                    let cmp_chk = if (!head(cmp_fast).is_none()) {
                        xar_has_all(cmp_out, "(data Expr (Lit (n i64)) (Add (a Expr) (b Expr)))", "(decreases n)")
                    } else {
                        None
                    };
                    let ok = if al_truthy(&(py_ok)) {
                        if al_truthy(&(js_ok)) {
                            if al_truthy(&(py_chk)) {
                                if al_truthy(&(js_chk)) {
                                    (if al_truthy(&(ts_chk)) { (if al_truthy(&(rs_chk)) { cmp_chk } else { None }) } else { None })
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
                    xar_st_report("adt-and-decreases", ok, if al_truthy(&(ok)) {
                        "py ast.parse=0, js node--check=0, ts/rust/compact data + decreases + wave1 ok"
                    } else {
                        concat(xar_st_m_okstrs("py_ok"(py_ok, py_err), "js_ok"(js_ok, js_err)), xar_st_m_flags("py_chk"(py_chk), "js_chk"(js_chk), "ts_chk"(ts_chk), "rs_chk"(rs_chk), "cmp_chk"(cmp_chk)), " py_err=", py_err, " js_err=", js_err)
                    })
                }
            )
        })
    )
}

/// Self-test checking 0-field ADT constructors, original-case PascalCase preservation, collision-free
/// JS/TS `_tag`, comment `*/`/newline sanitization, and `_xa_m0` hygiene.
// !caps: (!io !fs !exec)
pub fn xar_st_security_fixes(td: Val) -> Val {
    let src = concat("(data Opt (None) (Some (val i64)))\n", "(data TagNode (Leaf (tag sym)) (EmptyVal))\n", "(def opt-or ((o Opt) (d i64)) -> i64\n", "  (match o (None d) ((Some v) v)))\n", "(def mk-none () -> Opt None)\n", "(def mk-empty-tag () -> TagNode EmptyVal)\n", "(def match-tag ((n TagNode)) -> sym\n", "  (match n (EmptyVal 'empty) ((Leaf v) v)))\n", "(def cmt-safe ((s str) (n i64)) -> i64\n", "  (requires (equal s \"*/ alert(1) /*\"))\n", "  (decreases \"a\\nb\")\n", "  n)\n", "(def py-sym-match ((_g0 i64) (x any)) -> i64\n", "  (match x ('ok _g0) (_ 0)))\n");
    xar_with_parsed(
        "security-fixes",
        forms,
        src,
        xar_st_m_render_src(src, forms, py_out("py")(js_out("js"), ts_out("ts"), rs_out("rust")), xar_with_py_js_check(
            td,
            "sec",
            py_out,
            js_out,
            py_ok,
            py_err,
            js_ok,
            js_err,
            {
                let san_nl = (xar_sanitize_comment("a\nb*/c", true) == "a b* /c");
                let py_chk = if al_truthy(&(san_nl)) {
                    xar_has_all(
                        py_out,
                        "return None_()",
                        "case None_():",
                        "class EmptyVal:",
                        "TagNode = Leaf | EmptyVal",
                        "return EmptyVal()",
                        "case EmptyVal():",
                        "_xa_m0",
                        "# decreases: \"a\\nb\""
                    )
                } else {
                    None
                };
                let js_chk = xar_st_m_chk(js_out, _has(
                    "return None();",
                    "=== \"None\"",
                    "_tag: \"Leaf\", tag",
                    "return EmptyVal();",
                    "_tag === \"EmptyVal\"",
                    "// decreases: \"a\\nb\"",
                    "* / alert(1)"
                ), _no("*/ alert(1)"));
                let ts_chk = xar_st_m_chk(ts_out, _has(
                    "return None();",
                    "export type TagNode =",
                    "return EmptyVal();",
                    "{ _tag: \"Leaf\"; tag:",
                    "_tag === \"EmptyVal\"",
                    "// decreases: \"a\\nb\"",
                    "* / alert(1)"
                ), _no("*/ alert(1)"));
                let rs_chk = xar_has_all(
                    rs_out,
                    "Opt::None",
                    "pub enum TagNode",
                    "TagNode::EmptyVal =>",
                    "// decreases: \"a\\nb\""
                );
                let ok = if al_truthy(&(py_ok)) {
                    if al_truthy(&(js_ok)) {
                        if al_truthy(&(py_chk)) {
                            (if al_truthy(&(js_chk)) { (if al_truthy(&(ts_chk)) { rs_chk } else { None }) } else { None })
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                };
                xar_st_report("security-fixes", ok, if al_truthy(&(ok)) {
                    "0-field ADT, CamelCase TagNode/EmptyVal, JS/TS _tag, comment sanitize, py _xa_m0 ok"
                } else {
                    concat(xar_st_m_okstrs("py_ok"(py_ok, py_err), "js_ok"(js_ok, js_err)), xar_st_m_flags("py_chk"(py_chk), "js_chk"(js_chk), "ts_chk"(ts_chk), "rs_chk"(rs_chk)), " py_err=", py_err, " js_err=", js_err)
                })
            }
        ))
    )
}

/// Self-test covering generic ADTs/structs, parameter/return refinements, `:when` guards,
/// `with-arena`, `par-let`, `recv-match`, typed arrays, and `(module ...)`.
// !caps: (!io !fs !exec)
pub fn xar_st_sprint234(td: Val) -> Val {
    let src = concat("(data (Option a) (None) (Some (val a)))\n", "(data (Result a e) (Ok (val a)) (Err (err e)))\n", "(struct (Box a) (val a))\n", "(data Msg (Ping (n i64)))\n", "(def mk-opt ((x i64 (> x 0))) -> (Option i64)\n", "  (Some x))\n", "(def unwrap-pos ((o (Option i64))) -> (i64 (>= result 0)) (!io !fs-ro)\n", "  (match o\n", "    ((Some v) :when (> v 0) v)\n", "    ((Some v) 0)\n", "    (None 0)))\n", "(def dyn-apply ((f (fn (i64) i64)) (x i64)) -> i64 !dyn\n", "  (funcall f x))\n", "(def vec-work ((a !f32-vec) (b i32-vec) (c u8-vec)) -> f64\n", "  (with-arena\n", "    (let (((tmp !f32-vec) (f32-vec-make 4 (f64 \"1.0\"))))\n", "      (let ((d (f32-vec-dot a tmp))\n", "            (s1 (i32-vec-sum b))\n", "            (idx (u8-vec-find c 65 0)))\n", "        (if (>= idx 0) (+ d (f64 s1)) d)))))\n", "(def check-res ((r (Result i64 str))) -> i64\n", "  (match r\n", "    ((Ok v) :when (> v 10) v)\n", "    ((Ok v) (unwrap-pos (Some v)))\n", "    ((Err _) -1)))\n", "(def guard-fall ((x i64)) -> i64\n", "  (match x\n", "    (n :when (> n 5) n)\n", "    (_ 0)))\n", "(def wait-msg () -> i64\n", "  (recv-match\n", "    ((Ping v) :when (> v 0) v)\n", "    ((:after 50) 0)))\n", "(def par-demo ((xs (list i64)) (f (fn (i64) i64))) -> i64\n", "  (par-let (((a i64) (force (future 10)))\n", "            (b (if (futurep (future 1)) 1 0)))\n", "    (let ((ys (pmap-vec f xs)))\n", "      (+ (+ a b) (pfold (lambda (x) x) (lambda (acc v) (+ acc v)) 0 ys)))))\n", "(module Geo\n", "  (export norm2)\n", "  (import Extra :only (helper) :as ex)\n", "  (def norm2 ((x i64)) -> i64\n", "    (+ (ex/helper x) 1)))\n");
    xar_with_parsed(
        "sprint234",
        forms,
        src,
        xar_st_m_render_src(src, forms, py_out("py")(js_out("js"), ts_out("ts"), rs_out("rust"), cmp_src(_cmp_src, None)), {
            let cmp_ast = xar_st_m_r(forms, "compact", None);
            xar_with_py_js_check(
                td,
                "sp234",
                py_out,
                js_out,
                py_ok,
                py_err,
                js_ok,
                js_err,
                {
                    let re_src = xar_parse_lisp(cmp_src);
                    let re_ast = xar_parse_lisp(cmp_ast);
                    let py_chk = xar_st_m_chk(py_out, _has(
                        "Generic[A]",
                        "Option[int]",
                        "Result[int, str]",
                        "f32_vec_dot",
                        "if (v > 0):",
                        "if (n > 5):",
                        "# with-arena",
                        "# par-let",
                        "pmap_vec",
                        "pfold",
                        "futurep",
                        "force(future(10))",
                        "# recv-match",
                        "pure view (python)",
                        "2 effectful",
                        "# !caps: (!io !fs-ro)",
                        "# !caps: !dyn",
                        "ex.helper",
                        "!unique"
                    ), _no("!pure"));
                    let js_chk = xar_st_m_chk(js_out, _has(
                        "f32VecDot",
                        "@caps (!io !fs-ro)",
                        "@caps !dyn",
                        "with-arena",
                        "// par-let",
                        "pmapVec",
                        "pfold",
                        "recv-match",
                        "ex.helper",
                        "&&"
                    ), _no("@pure"));
                    let ts_chk = xar_has_all(
                        ts_out,
                        "type Option<A> =",
                        "type Result<A, E> =",
                        "interface Box<A>",
                        "Option<bigint>",
                        "Result<bigint, string>",
                        "@caps !dyn",
                        "namespace geo",
                        "ex.helper",
                        "// par-let",
                        "pmapVec",
                        "Float32Array"
                    );
                    let rs_chk = xar_has_all(
                        rs_out,
                        "pub enum Option<A>",
                        "pub struct Box<A>",
                        "Option<i64>",
                        "Result<i64, String>",
                        "// !caps: !dyn",
                        "if (v > 0) =>",
                        "pub mod geo",
                        "ex::helper",
                        "// par-let",
                        "pmap_vec",
                        "Vec<f32>"
                    );
                    let cmp_chk = if (!head(re_src).is_none()) {
                        if (!head(re_ast).is_none()) {
                            if al_truthy(&(xar_has_all(
                                    cmp_src,
                                    "(Option a)",
                                    "!f32-vec",
                                    "(!io !fs-ro)",
                                    "-> i64 !dyn",
                                    "(x i64 (> x 0))",
                                    "-> (i64 (>= result 0))",
                                    ":when",
                                    "(with-arena",
                                    "(par-let",
                                    "(recv-match",
                                    "(module Geo"
                                ))) {
                                xar_has_all(
                                    cmp_ast,
                                    "!f32-vec",
                                    "(!io !fs-ro)",
                                    "-> i64 !dyn",
                                    ":when",
                                    "(with-arena",
                                    "(par-let",
                                    "(pmap-vec",
                                    "(pfold",
                                    "(recv-match",
                                    "(module geo"
                                )
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    };
                    let ok = if al_truthy(&(py_ok)) {
                        if al_truthy(&(js_ok)) {
                            if al_truthy(&(py_chk)) {
                                if al_truthy(&(js_chk)) {
                                    (if al_truthy(&(ts_chk)) { (if al_truthy(&(rs_chk)) { cmp_chk } else { None }) } else { None })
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
                    xar_st_report("sprint234", ok, if al_truthy(&(ok)) {
                        "py ast.parse=0, js node--check=0, generics/caps/refinements/vecs/when/arena/recv/module ok"
                    } else {
                        concat(xar_st_m_okstrs("py_ok"(py_ok, py_err), "js_ok"(js_ok, js_err)), xar_st_m_flags("py_chk"(py_chk), "js_chk"(js_chk), "ts_chk"(ts_chk), "rs_chk"(rs_chk), "cmp_chk"(cmp_chk)), " py_err=", py_err, " js_err=", js_err)
                    })
                }
            )
        })
    )
}

/// Alien fixture program exercising injective mangling, floored `/`/`mod`, parallel `let`, Alien
/// truthiness, `eq`/`equal`, negative `at`, `fx` wrap, and BigInt literals.
pub fn xar_st_fid_src() -> Val {
    concat("(def foo-bar (x) (+ x 1))\n", "(def foo_bar (x) (+ x 1000))\n", "(def a? (x) x)\n", "(def a-p (x) x)\n", "(def class (x) x)\n", "(def class_ (x) x)\n", "(def calls () (list (foo-bar 1) (foo_bar 1) (a? 1) (a-p 1) (class 1) (class_ 1)))\n", "(def divs (a b) (list (/ a b) (mod a b) (fx/ a b) (fxmod a b)))\n", "(def lets () (let ((x 1) (y 2)) (let ((x y) (y x)) (list x y))))\n", "(def lets2 () (let ((x 1)) (let* ((f (lambda () x)) (x 2)) (list (f) x))))\n", "(def truthy (x) (if x 'yes 'no))\n", "(def andor (a b) (list (and a b) (or a b) (not a) (or (f a) 0) (and (= a 1) 42) (if (and (< a 1) (g b)) 1 2)))\n", "(def idx (v) (list (at v -1) (at v 0) (vec-ref v -2) (vec-ref v 1)))\n", "(def fxs (a) (list (fx+ a 1) (fx* a a) (fxshl a 3) (fx- a)))\n", "(def eqs (a b) (list (equal a b) (eq a b) (= a b)))\n", "(def big () 100000000000000000000)\n")
}

/// Self-test verifying semantics-preserving rendering of injective mangling, floored division/modulo,
/// parallel `let`, truthiness, equality, indexing, 61-bit wrap, and BigInts.
// !caps: (!io !fs !exec)
pub fn xar_st_fidelity(td: Val) -> Val {
    xar_with_parsed(
        "render-fidelity",
        forms,
        xar_st_fid_src(),
        xar_st_m_render(forms, py("py")(js("js"), ts("ts"), rs("rust")), xar_with_py_js_check(
            td,
            "fid",
            py,
            js,
            py_ok,
            py_err,
            js_ok,
            js_err,
            {
                let m_py = xar_has_all(
                    py,
                    "def foo_bar(x)",
                    "def foo_bar_2(x)",
                    "foo_bar_2(1)",
                    "def a_p_2(x)",
                    "def class__2(x)"
                );
                let m_js = xar_has_all(js, "function fooBar(x)", "function foo_bar(x)", "function aP(x)", "function aP_2(x)");
                let m_rs = xar_has_all(rs, "fn foo_bar(x", "fn foo_bar_2(x", "fn a_p_2(x");
                let d_py = xar_has_all(py, "al_div(a, b)", "def al_div(a, b):", "(a % b)", "al_wrap((a // b))");
                let d_js = xar_st_m_chk(js, _has("al_div(a, b)", "al_mod(a, b)", "function al_div(a, b)", "function al_mod(a, b)"), _no("(a / b)", "(a % b)"));
                let d_ts = xar_has_all(ts, "al_div(a, b)", "function al_mod(a: any, b: any)");
                let d_rs = xar_st_m_chk(rs, _has(
                    "al_div(a, b)",
                    "al_mod(a, b)",
                    "fn al_div(a: i64, b: i64)",
                    "(if (a == 1) { 42 } else { None })"
                ), _no("(a / b)"));
                let l_rs = xar_has_all(rs, "let x_2 = y;", "let y_2 = x;");
                let l_py = xar_has_all(py, "x_2 = y", "y_2 = x", "x_2 = 2");
                let t_py = xar_st_m_chk(py, _has(
                    "if al_truthy(x):",
                    "def al_truthy(x)",
                    "al_truthy(a)",
                    "al_or(",
                    "((a < 1) and al_truthy(g(b)))"
                ), _no("if x:"));
                let t_js = xar_st_m_chk(js, _has("if (al_truthy(x))", "const al_truthy ="), _no("if (x)"));
                let t_ts = xar_str_contains_p(ts, "al_truthy(x)");
                let e_js = xar_has_all(js, "al_equal(a, b)", "al_eq(a, b)", "function al_equal(a, b)");
                let e_py = xar_has_all(py, "al_eq(a, b)", "def al_eq(a, b)");
                let i_all = if al_truthy(&(xar_str_contains_p(py, "al_at(v, -1)"))) {
                    if al_truthy(&(xar_str_contains_p(js, "al_at(v, -1n)"))) {
                        if al_truthy(&(xar_str_contains_p(rs, "al_vec_ref(v, -2)"))) {
                            if al_truthy(&(xar_str_contains_p(js, "al_vec_ref(v, 1n)"))) {
                                xar_str_contains_p(py, "v[1]")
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
                let w_all = if al_truthy(&(xar_has_all(py, "al_wrap((a + 1))", "def al_wrap(x)"))) {
                    if al_truthy(&(xar_str_contains_p(js, "al_wrap((a * a))"))) {
                        if al_truthy(&(xar_str_contains_p(rs, "al_wrap((a << 3))"))) {
                            xar_str_contains_p(ts, "al_wrap((-a))")
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                };
                let b_all = if al_truthy(&(xar_str_contains_p(js, "100000000000000000000n"))) {
                    if al_truthy(&(xar_str_contains_p(py, "return 100000000000000000000"))) {
                        xar_str_contains_p(rs, "100000000000000000000i128")
                    } else {
                        None
                    }
                } else {
                    None
                };
                let ok = if al_truthy(&(py_ok)) {
                    if al_truthy(&(js_ok)) {
                        if al_truthy(&(m_py)) {
                            if al_truthy(&(m_js)) {
                                if al_truthy(&(m_rs)) {
                                    if al_truthy(&(d_py)) {
                                        if al_truthy(&(d_js)) {
                                            if al_truthy(&(d_ts)) {
                                                if al_truthy(&(d_rs)) {
                                                    if al_truthy(&(l_rs)) {
                                                        if al_truthy(&(l_py)) {
                                                            if al_truthy(&(t_py)) {
                                                                if al_truthy(&(t_js)) {
                                                                    if al_truthy(&(t_ts)) {
                                                                        if al_truthy(&(e_js)) {
                                                                            if al_truthy(&(e_py)) {
                                                                                (if al_truthy(&(i_all)) { (if al_truthy(&(w_all)) { b_all } else { None }) } else { None })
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
                xar_st_report("render-fidelity", ok, if al_truthy(&(ok)) {
                    "injective names, floored div/mod, parallel let, truthiness, equality, negative at, fx wrap, bigint ok"
                } else {
                    concat(xar_st_m_okstrs("py_ok"(py_ok, py_err), "js_ok"(js_ok, js_err)), " mangle=", xar_st_m_tf(m_py), xar_st_m_tf(m_js), xar_st_m_tf(m_rs), " div=", xar_st_m_tf(d_py), xar_st_m_tf(d_js), xar_st_m_tf(d_ts), xar_st_m_tf(d_rs), " let=", xar_st_m_tf(l_rs), xar_st_m_tf(l_py), " truthy=", xar_st_m_tf(t_py), xar_st_m_tf(t_js), xar_st_m_tf(t_ts), " eq=", xar_st_m_tf(e_js), xar_st_m_tf(e_py), xar_st_m_flags("at"(i_all), "wrap"(w_all), "big"(b_all)), " py_err=", py_err, " js_err=", js_err)
                })
            }
        ))
    )
}

/// Assert that typed builtins (`string-length`, `vec-ref`, `number-to-string`, etc.) are never
/// rewritten to non-equivalent polymorphic aliases.
pub fn xar_st_cf_kept(o: Val) -> Val {
    xar_has_all(
        o,
        "(number-to-string a)",
        "(symbol-to-string a)",
        "(string-length s)",
        "(vec-ref a 0)",
        "(char-code-at s 0)",
        "(map-put a b 1)",
        "(vec-set a 0 1)",
        "(string-to-number s)",
        "(f64->str a)",
        "(f64->int a)",
        "(string-to-symbol s)",
        "(map-len a)",
        "(vec-len a)"
    )
}

/// Assert that provably identical aliases (`string-append`->`cat`, `substring`->`sub`,
/// `map-get`/`has`/`del`) still canonicalize.
pub fn xar_st_cf_safe(o: Val) -> Val {
    xar_has_all(o, "(cat s s)", "(sub s 0 1)", "(get a b)", "(has a b)", "(del a b)")
}

/// Self-test confirming both source and AST compact rewriters preserve typed builtins, canonicalize
/// exact aliases, and respect pattern-bound shadowing.
// !caps: !io
pub fn xar_st_compact_fidelity() -> Val {
    let src = concat("(def f (a b s)\n", "  (list (number-to-string a) (symbol-to-string a) (string-length s) (vec-ref a 0)\n", "        (char-code-at s 0) (map-put a b 1) (vec-set a 0 1) (string-to-number s)\n", "        (f64->str a) (f64->int a) (string-to-symbol s) (map-len a) (vec-len a)\n", "        (string-append s s) (substring s 0 1) (map-get a b) (map-has a b) (map-del a b)))\n", "(def g (e) (match e ((or (Some sub) (Other sub)) (substring \"ab\" 0 1))))\n");
    xar_with_parsed(
        "compact-fidelity",
        forms,
        src,
        xar_st_m_render_src(src, forms, out(_cmp_src)(out2(_cmp)), {
            let ok = if al_truthy(&(xar_st_cf_kept(out))) {
                if al_truthy(&(xar_st_cf_kept(out2))) {
                    if al_truthy(&(xar_st_cf_safe(out))) {
                        if al_truthy(&(xar_st_cf_safe(out2))) {
                            if al_truthy(&(xar_str_contains_p(out, "(substring \"ab\" 0 1)"))) {
                                xar_str_contains_p(out2, "(substring \"ab\" 0 1)")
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
            xar_st_report("compact-fidelity", ok, if al_truthy(&(ok)) {
                "typed builtins are never rewritten to polymorphic ops; provably identical aliases still canonicalize"
            } else {
                concat("src-rewriter=", out, " ast-rewriter=", out2)
            })
        })
    )
}

/// Self-test verifying inline module flattening/scoping in Py/JS, TS namespaces, Rust `pub mod`, and
/// generic-arity vs refinement return-type disambiguation.
// !caps: (!io !fs !exec)
pub fn xar_st_mod_scope_and_refinements(td: Val) -> Val {
    let src = concat("(struct Point (x i64) (y i64))\n", "(struct (Box a) (val a))\n", "(data (Option a) (None) (Some (val a)))\n", "(def use-list-ref ((xs (list i64))) -> (list (not (null result))) xs)\n", "(def use-point-ref ((x i64)) -> (Point (> (point-x result) 0)) (make-point x 1))\n", "(def use-box-opt ((x i64)) -> (Box (Option i64)) (make-box (Some x)))\n", "(def use-box-ref ((x i64)) -> ((Box i64) (> (box-val result) 0)) (make-box x))\n", "(module Alpha\n", "  (export helper Tag MakeTag EmptyTag)\n", "  (struct Tag (v i64))\n", "  (data TagAdt (MakeTag (n i64)) (EmptyTag))\n", "  (def helper ((x i64)) -> i64 (+ x 1))\n", "  (def use-tag ((tv TagAdt)) -> (Tag (> (tag-v result) 0))\n", "    (match tv ((MakeTag n) (make-tag n)) (EmptyTag (make-tag 1)))))\n", "(module Beta\n", "  (export helper Tag MakeTag EmptyTag)\n", "  (struct Tag (v i64))\n", "  (data TagAdt (MakeTag (n i64)) (EmptyTag))\n", "  (def helper ((x i64)) -> i64 (+ x 10))\n", "  (def use-beta ((x i64)) -> i64 (helper x)))\n", "(module foo-bar (export k) (def k () -> i64 1))\n", "(module foo_bar (export k) (def k () -> i64 2))\n", "(import Alpha :as al)\n", "(import Beta :only (helper))\n", "(import ExtMod :only (extfn))\n", "(def test-mods () -> i64 (+ (+ (al/helper 5) (helper 5)) (extfn 1)))\n");
    xar_with_parsed(
        "mod-scope-and-refinements",
        forms,
        src,
        xar_st_m_render_src(src, forms, py_out("py")(js_out("js"), ts_out("ts"), rs_out("rust")), {
            let cmp_ast = xar_st_m_r(forms, "compact", None);
            xar_with_py_js_check(
                td,
                "r3m2h1",
                py_out,
                js_out,
                py_ok,
                py_err,
                js_ok,
                js_err,
                {
                    let py_chk = xar_st_m_chk(py_out, _has(
                        "def use_box_opt(x: int) -> Box[Option[int]]:",
                        "def use_box_ref(x: int) -> Box[int]:",
                        "def use_point_ref(x: int) -> Point:",
                        "assert (point_x(result) > 0), \"ensures\"",
                        "assert (not (result is None)), \"ensures\"",
                        "assert (box_val(result) > 0), \"ensures\"",
                        "def alpha__helper(",
                        "def beta__helper(",
                        "class Alpha__Tag:",
                        "class Beta__Tag:",
                        "class Alpha__MakeTag:",
                        "class Beta__MakeTag:",
                        "alpha__helper(5)",
                        "beta__helper(5)",
                        "return beta__helper(x)",
                        "from extmod import extfn"
                    ), _no("import alpha", "from beta import"));
                    let js_chk = xar_st_m_chk(js_out, _has(
                        "@returns {Box<Option<bigint>>}",
                        "@ensures (pointX(result) > 0n)",
                        "@ensures (!(result === null))",
                        "function alpha__helper(",
                        "function beta__helper(",
                        "class Alpha__Tag",
                        "class Beta__Tag",
                        "alpha__helper(5n)",
                        "beta__helper(5n)",
                        "// import extmod (extfn)"
                    ), _no("// import alpha", "// import beta"));
                    let ts_rs_cmp_chk = if al_truthy(&(xar_has_all(ts_out, "Box<Option<bigint>>", "@ensures (pointX(result) > 0n)", "import al = alpha;"))) {
                        if al_truthy(&(xar_has_all(
                                rs_out,
                                "Box<Option<i64>>",
                                "pub mod foo_bar",
                                "pub mod foo_bar_2",
                                "use crate::alpha as al;",
                                "debug_assert!((point_x(result) > 0));"
                            ))) {
                            xar_has_all(
                                cmp_ast,
                                "-> (box (option i64))",
                                "-> (point (> (point-x result) 0))",
                                "-> (list (not (null result)))"
                            )
                        } else {
                            None
                        }
                    } else {
                        None
                    };
                    let ok = if al_truthy(&(py_ok)) {
                        if al_truthy(&(js_ok)) {
                            if al_truthy(&(py_chk)) {
                                (if al_truthy(&(js_chk)) { ts_rs_cmp_chk } else { None })
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    };
                    xar_st_report("mod-scope-and-refinements", ok, if al_truthy(&(ok)) {
                        "inline module scoping (py/js) & generic-arity refinements ok"
                    } else {
                        concat(xar_st_m_okstrs("py_ok"(py_ok, py_err), "js_ok"(js_ok, js_err)), xar_st_m_flags("py_chk"(py_chk), "js_chk"(js_chk), "trc"(ts_rs_cmp_chk)), " py_err=", py_err, " js_err=", js_err)
                    })
                }
            )
        })
    )
}

/// Review fix: byte-string semantics for len/at/byte/sub and `case` with a nil key.
/// Alien fixture program exercising finite/subnormal/signed-zero f64 literals, quoted floats, float
/// match patterns, and non-literal symbol tokens.
pub fn xar_st_float_src() -> Val {
    concat("(def area ((r f64)) -> f64 (f64* 3.14159 (f64* r r)))\n", "(def lits () (list 1.5 -0.0 1e22 5e-324 0.1 100000.0 '(2.5 a) #(1.5 2)))\n", "(def odd () (list 'a.b '1e 'e5 '1. '.5 '1.2.3 '1/2 '0x1f))\n", "(def pick ((x f64)) (match x (1.5 'half) (_ 'other)))\n", "(def plain () (list 1.5 1e22 5e-324 0.1 100000.0 0.25))\n")
}

/// f64 literals render as host float literals in every language, quoted floats stay floats, tokens that are not
/// literals (a.b 1e e5 1. .5 1.2.3 1/2 0x1f) stay symbols; python3 / node execution checks SKIP when the tool is missing.
// !caps: (!io !fs !exec)
pub fn xar_st_float_literals(td: Val) -> Val {
    xar_with_parsed(
        "float-literals",
        forms,
        xar_st_float_src(),
        xar_st_m_render(forms, py("py")(js("js"), ts("ts"), rs("rust")), {
            let lits_ok = xar_st_float_check(td, py, js, ts, rs);
            let builtins_ok = xar_st_fpx_check(td);
            (if al_truthy(&(lits_ok)) { builtins_ok } else { None })
        })
    )
}

/// Syntax-check and optionally execute rendered Python and JS float-literal output, asserting exact
/// literal rendering and non-literal symbol preservation.
// !caps: (!io !fs !exec)
pub fn xar_st_float_check(td: Val, py: Val, js: Val, ts: Val, rs: Val) -> Val {
    let pyp = xar_path_join(td, "fl.py");
    let jsp = xar_path_join(td, "fl.js");
    write_file(pyp, py);
    write_file(jsp, js);
    let (py_ok, py_err) = xar_validate_py(pyp);
    let (js_ok, js_err) = xar_validate_js(jsp);
    let pyb = xar_which_cached("python3", td);
    let nodeb = xar_which_cached("node", td);
    let (py_run, py_det) = xar_exec_expect("python3", pyb, vec![pyb, "-"], concat(py, "\nprint(plain())\n"), "[1.5, 1e+22, 5e-324, 0.1, 100000.0, 0.25]", "float-literals python execution", pyp);
    let (js_run, js_det) = xar_exec_expect("node", nodeb, vec![nodeb, "-"], concat(js, "\nconsole.log(plain().join(\",\"));\n"), "1.5,1e+22,5e-324,0.1,100000,0.25", "float-literals node execution", jsp);
    let txt_ok = if al_truthy(&(xar_has_all(
            py,
            "(3.14159 * (r * r))",
            "[1.5, -0.0, 1.0e+22, 5.0e-324, 0.1, 100000.0, [2.5, sym(\"a\")], [1.5, 2]]",
            "al_equal(__xar_m, 1.5)",
            "sym(\"a.b\"), sym(\"1e\"), sym(\"e5\"), sym(\"1.\"), sym(\".5\"), sym(\"1.2.3\"), sym(\"1/2\"), sym(\"0x1f\")"
        ))) {
        if al_truthy(&(xar_has_all(
                js,
                "(3.14159 * (r * r))",
                "[1.5, -0.0, 1.0e+22, 5.0e-324, 0.1, 100000.0,",
                "(__xar_m === 1.5)"
            ))) {
            if al_truthy(&(xar_has_all(ts, "(3.14159 * (r * r))", "-0.0"))) {
                xar_has_all(
                    rs,
                    "(3.14159 * (r * r))",
                    "vec![1.5, -0.0, 1.0e+22, 5.0e-324, 0.1, 100000.0,",
                    "1.5 =>"
                )
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    let run_ok = (if al_truthy(&(py_run)) { js_run } else { None });
    let ok = if al_truthy(&(py_ok)) {
        (if al_truthy(&(js_ok)) { (if al_truthy(&(txt_ok)) { run_ok } else { None }) } else { None })
    } else {
        None
    };
    xar_safe_unlink(pyp);
    xar_safe_unlink(jsp);
    xar_st_report("float-literals", ok, if al_truthy(&(ok)) {
        concat("f64 literals render as py/js/ts/rust float literals (quoted + match patterns too); non-literal tokens stay symbols", xar_live_skip_note(py_det, js_det))
    } else {
        concat("txt=", xar_st_m_tf(txt_ok), " run=", xar_st_m_tf(run_ok), " py_err=", py_err, " js_err=", js_err, " py=", py_det, " js=", js_det, "\n", py)
    })
}

/// Exercise each float builtin in every supported renderer, and run the double-rounding traps on Node and Python.
// local
// !caps: (!io !fs !exec)
fn xar_st_fpx_check(td: Val) -> Val {
    xar_with_parsed(
        "float-builtins",
        forms,
        concat("(def dfma ((a f64) (b f64) (c f64)) -> f64 (f64-fma a b c))\n", "(def sfma ((a f64) (b f64) (c f64)) -> f64 (f32-fma a b c))\n", "(def rfl ((x f64)) -> f64 (f64-floor x))\n", "(def rcl ((x f64)) -> f64 (f64-ceil x))\n", "(def rtr ((x f64)) -> f64 (f64-trunc x))\n", "(def widen-half ((h i64)) -> f64 (f16-bits->f32 h))\n", "(def narrow-half ((x f64)) -> i64 (f32->f16-bits x))\n", "(def negative-zero-bits () -> i64 (f32->f16-bits -0.0))\n"),
        xar_st_m_render(forms, py("py")(
            ts("ts"),
            js("js"),
            rs("rust"),
            cpp("cpp"),
            go("go"),
            sw("swift"),
            kt("kotlin"),
            erl("erl")
        ), {
            let txt_ok = if al_truthy(&(xar_has_all(
                    py,
                    "from math import fma",
                    "return al_round_f32(s)",
                    "struct.pack('>e', x)",
                    "def al_f64_floor(x):",
                    "def al_f64_ceil(x):",
                    "def al_f64_trunc(x):"
                ))) {
                if al_truthy(&(xar_has_all(
                        ts,
                        "function al_soft_fma(a: number",
                        "Math.fround",
                        "h: bigint",
                        "return 0x7e00n",
                        "Math.floor(x)",
                        "Math.ceil(x)",
                        "Math.trunc(x)"
                    ))) {
                    if al_truthy(&(xar_has_all(
                            rs,
                            "f64::mul_add",
                            "f32::mul_add",
                            "f64::from_bits",
                            "(x as f32).to_bits()",
                            "f64::floor(x)",
                            "f64::ceil(x)",
                            "f64::trunc(x)"
                        ))) {
                        if al_truthy(&(xar_has_all(
                                cpp,
                                "#include <bit>",
                                "#include <cmath>",
                                "std::fma(static_cast<float>(a)",
                                "std::floor(x)",
                                "std::ceil(x)",
                                "std::trunc(x)"
                            ))) {
                            if al_truthy(&(xar_has_all(
                                    go,
                                    "import alMath \"math\"",
                                    "alMath.FMA",
                                    "alMath.Nextafter",
                                    "alMath.Float32bits",
                                    "alF16Narrow(alNegZero())",
                                    "alMath.Floor(x)",
                                    "alMath.Ceil(x)",
                                    "alMath.Trunc(x)"
                                ))) {
                                if al_truthy(&(xar_has_all(sw, "x.rounded(.down)", "x.rounded(.up)", "x.rounded(.towardZero)"))) {
                                    if al_truthy(&(xar_has_all(kt, "kotlin.math.floor(x)", "kotlin.math.ceil(x)", "kotlin.math.truncate(x)"))) {
                                        xar_has_all(erl, "math:floor(X)", "math:ceil(X)", "al_f64_trunc(X)")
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
            let nodeb = xar_which_cached("node", td);
            let pyb = xar_which_cached("python3", td);
            let (js_ok, js_det) = xar_exec_expect("node", nodeb, vec![nodeb, "-"], concat(js, "\nconsole.log(dfma(1 + 2**-27, 1 - 2**-27, -1) === -(2**-54)\n", "  && sfma(1 + 2**-12, 1 + 2**-12, 2**-80) === 1 + 2**-11 + 2**-23\n", "  && Object.is(widenHalf(0x18000n), -0) && narrowHalf(NaN) === 0x7e00n\n", "  && narrowHalf(1 + 2**-11 + 2**-30) === 0x3c00n);\n"), "true", "float-builtins node execution", xar_path_join(td, "fpx.js"));
            let (py_ok, py_det) = xar_exec_expect("python3", pyb, vec![pyb, "-"], concat(py, "\nimport math\nassert sfma(1 + 2**-12, 1 + 2**-12, 2**-80) == 1 + 2**-11 + 2**-23\n", "assert math.copysign(1, widen_half(0x18000)) == -1\n", "assert narrow_half(math.nan) == 0x7e00 and narrow_half(1 + 2**-11 + 2**-30) == 0x3c00\n", "print('ok')\n"), "ok", "float-builtins python execution", xar_path_join(td, "fpx.py"));
            let py_fma = if (pyb == "") {
                ""
            } else {
                {
                    let probe = sys_exec(vec![pyb, "-c", "from math import fma"], "");
                    if (head(probe) == 0) {
                        pyb
                    } else {
                        ""
                    }
                }
            };
            let dfma_ok = xar_exec_expect_ok("Python 3.13+ with math.fma", py_fma, vec![py_fma, "-"], concat(py, "\nassert dfma(1 + 2**-27, 1 - 2**-27, -1) == -2**-54\nprint('ok')\n"), "ok", "float-builtins Python f64-fma execution", xar_path_join(td, "fpx-f64.py"));
            xar_st_report("float-builtins", if al_truthy(&(txt_ok)) {
                (if al_truthy(&(js_ok)) { (if al_truthy(&(py_ok)) { dfma_ok } else { None }) } else { None })
            } else {
                None
            }, concat("mappings=", xar_st_m_tf(txt_ok), "; Python=", py_det, "; Node=", js_det))
        })
    )
}

/// JS/TS integers are BigInt: exact beyond 2^53, floored `/` and `mod` on negatives, 61-bit fx wrap,
/// and mixing an integer with an f64 is an error as in Alien.  Executes the rendered JS with node (SKIP when absent).
// !caps: (!io !fs !exec)
pub fn xar_st_js_ints(td: Val) -> Val {
    let src = concat("(def fact (n) (if (<= n 1) 1 (* n (fact (- n 1)))))\n", "(def main () (list (fact 25) (+ 9007199254740993 1) (/ -7 2) (mod -7 2) (/ 7 -2) (mod 7 -2)", " (vec-ref #(10 20 30) (- 3 2)) (at \"abc\" (+ 1 0)) (len \"héllo\") (+ 9007199254740993 1 -5)", " (int \"12abc\") (int 3.7) (fx+ 1152921504606846975 1) (fxshl 1 62)", " (if (= 9007199254740993 (+ 9007199254740992 1)) 1 0) (str (* 99999999999 99999999999))", " (int \" 5\") (int \"\\t5\") (int \"\\n5\") (int \" +5x\") (int \"- 5\") (int \"1e3\")", " (case 7 (1 \"one\") (2 \"two\") (t \"other\")) (case 2 (1 \"one\") (2 \"two\") (t \"other\"))))\n", "(def bad () (+ 1 1.5))\n", "(def idx ((i i64)) (vec-ref #(10 20 30) i))\n");
    let pres = xar_parse_lisp(src);
    if head(pres).is_none() {
        xar_st_report("js-integers", None, tail(pres))
    } else {
        let forms = tail(pres);
        xar_st_m_render(forms, js("js")(ts("ts")), {
            let nodeb = xar_which_cached("node", td);
            let want = "15511210043330985984000000,9007199254740994,-4,1,-4,-1,20,98,6,9007199254740989,12,3,-1152921504606846976,0,1,9999999999800000000001,5,5,5,5,0,1,other,two TypeError 30";
            let (js_run, js_det) = xar_exec_expect("node", nodeb, vec![nodeb, "-"], concat(js, "\nlet e = \"none\"; try { bad(); } catch (x) { e = x.constructor.name; }\n", "console.log(main().map(String).join(\",\"), e, String(idx(2n)));\n"), want, "js-integers execution", concat(td, "/x"));
            let ok = if al_truthy(&(js_run)) {
                if al_truthy(&(xar_has_all(js, "9007199254740993n", "integer model: every Alien integer is a BigInt"))) {
                    xar_str_contains_p(ts, "bigint")
                } else {
                    None
                }
            } else {
                None
            };
            xar_st_report("js-integers", ok, if al_truthy(&(ok)) {
                concat("js/ts integers are exact BigInt (fact 25, 2^53+1, floored negative div/mod, index use, fx wrap); int+f64 throws", xar_live_skip_note(js_det, ""))
            } else {
                concat("js=", js_det)
            })
        })
    }
}

/// Self-test verifying UTF-8 byte-string semantics for `len`/`at`/`byte`/`sub` under Python/Node and
/// confirming a `nil` `case` key never matches.
// !caps: (!io !fs !exec)
pub fn xar_st_bytes_case(td: Val) -> Val {
    let src = concat("(def main () (let ((s \"héllo\")) (list (len s) (at s 1) (byte s 1) (len (sub s 0 3)))))\n", "(def cs (x) (case x ((1 2) 1) (nil 0) (else 9)))\n", "(def cm (x) (case x (nil 0) (else 3)))\n");
    xar_with_parsed(
        "bytes-and-nil-case",
        forms,
        src,
        xar_st_m_render(forms, py("py")(js("js"), rs("rust")), {
            let pyb = xar_which_cached("python3", td);
            let nodeb = xar_which_cached("node", td);
            let (py_run, py_det) = xar_exec_expect("python3", pyb, vec![pyb, "-"], concat(py, "\nprint(main(), cs(None), cm(None), cs(1), cs(2), cs(5))\n"), "[6, 195, 195, 3] 9 3 1 1 9", "bytes-and-nil-case python execution", concat(td, "/x"));
            let (js_run, js_det) = xar_exec_expect("node", nodeb, vec![nodeb, "-"], concat(js, "\nconsole.log(main().join(\",\"), String(cs(null)), String(cm(null)), String(cs(1n)), String(cs(2n)), String(cs(5n)));\n"), "6,195,195,3 9 3 1 1 9", "bytes-and-nil-case javascript execution", concat(td, "/x"));
            let ok = if al_truthy(&(py_run)) {
                if al_truthy(&(js_run)) {
                    if (!(al_truthy(&(xar_str_contains_p(py, "case None"))))) {
                        if (!(al_truthy(&(xar_str_contains_p(js, "case null"))))) {
                            xar_st_m_chk(rs, _has("approximate: byte-string sub"), _no("None =>"))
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
            xar_st_report("bytes-and-nil-case", ok, if al_truthy(&(ok)) {
                concat("py/js len/at/byte/sub use UTF-8 byte semantics; rust marks sub approximate; nil case key never matches", xar_live_skip_note(py_det, js_det))
            } else {
                concat("py=", py_det, " js=", js_det)
            })
        })
    )
}

/// Self-test verifying that `let`/`par-let` bindings never capture outer top-level or imported module
/// defs and deduplicate across all 4 targets.
// !caps: (!io !fs !exec)
pub fn xar_st_shadowing(td: Val) -> Val {
    let src = concat("(def g () 10)\n", "(def- h () 5)\n", "(def f () (par-let ((g 20) (y (+ (g) 1))) (+ g y)))\n", "(def f1 () (let ((x (h))) (let ((h 20)) (+ x h))))\n", "(def f2 (x) (let ((x 20) (y (+ x 1))) y))\n", "(def f3 (g) (+ g 1))\n", "(def f4 (par-let) (+ 1 (par-let ((x 2)) x)))\n", "(module ShMod\n", "  (export mg mf)\n", "  (def mg () 10)\n", "  (def mf () (par-let ((mg 20) (y (+ (mg) 1))) (+ mg y))))\n", "(import ShMod)\n", "(def mf-imp () (par-let ((mg 20) (y (+ (mg) 1))) (+ mg y)))\n");
    xar_with_parsed(
        "shadowing-dedup",
        forms,
        src,
        xar_st_m_render_src(src, forms, py_out("py")(js_out("js"), ts_out("ts"), rs_out("rust")), xar_with_py_js_check(
            td,
            "shad",
            py_out,
            js_out,
            py_ok,
            py_err,
            js_ok,
            js_err,
            {
                let py_chk = xar_st_m_chk(py_out, _has(
                    "g_2 = 20",
                    "y = (g() + 1)",
                    "return (g_2 + y)",
                    "h_2 = 20",
                    "x_2 = 20",
                    "def f3(g):",
                    "def mf_imp():",
                    "mg_2 = 20"
                ), _no("par_let(x("));
                let js_chk = xar_st_m_chk(js_out, _has(
                    "const g_2 = 20n;",
                    "const y = (g() + 1n);",
                    "return (g_2 + y);",
                    "const h_2 = 20n;",
                    "const x_2 = 20n;",
                    "function f3(g)",
                    "const mg_2 = 20n;"
                ), _no("parLet(x("));
                let ts_chk = xar_st_m_chk(ts_out, _has(
                    "const g_2 = 20n;",
                    "const y = (g() + 1n);",
                    "const h_2 = 20n;",
                    "const x_2 = 20n;",
                    "function f3(g: unknown)",
                    "const mg_2 = 20n;"
                ), _no("parLet(x(", "const mg = 20n;"));
                let rs_chk = xar_st_m_chk(rs_out, _has(
                    "let g_2 = 20;",
                    "let y = (g() + 1);",
                    "(g_2 + y)",
                    "let h_2 = 20;",
                    "let x_2 = 20;",
                    "let y = (x + 1);",
                    "pub fn f3(g: Val)",
                    "let mg_2 = 20;"
                ), _no("par_let(x(", "let mg = 20;"));
                let ok = if al_truthy(&(py_ok)) {
                    if al_truthy(&(js_ok)) {
                        if al_truthy(&(py_chk)) {
                            (if al_truthy(&(js_chk)) { (if al_truthy(&(ts_chk)) { rs_chk } else { None }) } else { None })
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                };
                xar_st_report("shadowing-dedup", ok, if al_truthy(&(ok)) {
                    "top-level/module def shadowing & Rust let dedup ok"
                } else {
                    concat(xar_st_m_okstrs("py_ok"(py_ok, py_err), "js_ok"(js_ok, js_err)), xar_st_m_flags("py_chk"(py_chk), "js_chk"(js_chk), "ts_chk"(ts_chk), "rs_chk"(rs_chk)), " py_err=", py_err, " js_err=", js_err)
                })
            }
        ))
    )
}

/// Self-test checking `->>` thread-last desugaring order in Python execution, hygienic `__th_1` temps
/// in JS/Rust, compact preservation, and bad-step rejection.
// !caps: (!io !fs !exec)
pub fn xar_st_thread_last(td: Val) -> Val {
    let src = concat("(def inc (x) (+ x 1))\n", "(def g (a b) (+ a b))\n", "(def h (a b) (- a b))\n", "(def demo () (->> 5 inc (- 20) inc))\n", "(def ord () !io (->> (progn (print 1) 10) (g (progn (print 2) 5)) (h (progn (print 3) 100))))\n", "(print (demo))\n", "(print (ord))\n");
    xar_with_parsed(
        "thread-last-render",
        forms,
        src,
        xar_st_m_render_src(src, forms, py_out("py")(js_out("js"), rs_out("rust")), {
            let cmp_out = xar_compact_src_rewrite(src, forms);
            let py_p = xar_path_join(td, "th.py");
            let _w = write_file(py_p, py_out);
            let pyb = xar_which_cached("python3", td);
            let (py_ok, py_det) = xar_exec_expect("python3", pyb, vec![pyb, py_p], "", "15\n1\n2\n3\n85", "thread-last-render python execution", concat(td, "/x"));
            let _u = xar_safe_unlink(py_p);
            let js_chk = xar_has_all(js_out, "__th_1", "inc(");
            let rs_chk = xar_has_all(rs_out, "__th_1", "inc(");
            let cmp_chk = xar_str_contains_p(cmp_out, "(->> 5 inc (- 20) inc)");
            let bad_chk = (
                (!al_truthy(&(xar_thread_step_ok_p(42)))) &&
                (
                    (!al_truthy(&(xar_thread_step_ok_p(true)))) &&
                    (
                        (!(al_truthy(&(xar_thread_step_ok_p(vec![true, 1]))))) &&
                        (
                            (!(al_truthy(&(xar_thread_step_ok_p(vec![None, 2]))))) &&
                            (
                                (!(al_truthy(&(xar_thread_step_ok_p(vec![42, 2]))))) &&
                                (!(al_truthy(&(xar_thread_step_ok_p(vec![sym("let"), vec![vec![sym("x"), 1]], sym("x")])))))
                            )
                        )
                    )
                )
            );
            let ok = if al_truthy(&(py_ok)) {
                if al_truthy(&(js_chk)) {
                    (if al_truthy(&(rs_chk)) { (if al_truthy(&(cmp_chk)) { bad_chk } else { None }) } else { None })
                } else {
                    None
                }
            } else {
                None
            };
            xar_st_report("thread-last-render", ok, if al_truthy(&(ok)) {
                concat("py=15,1,2,3,85 js/rs/compact/bad-step ok", xar_live_skip_note(py_det, ""))
            } else {
                concat("py=", py_det, xar_st_m_flags("js"(js_chk), "rs"(rs_chk), "cmp"(cmp_chk), "bad"(bad_chk)))
            })
        })
    )
}

/// ---- Reader parity: the renderer reads source with the compiler's own reader (vector literals only re-shaped to the
/// renderer's (__xa_vec_lit ...) convention) and keeps its raw-text scanners (decl-case scan, compact rewrite) in step
/// with |...| tokens. tests/reader_corpus.aln is rendered to every target and syntax-checked where python3/node exist.
/// Corpus of tricky reader edge cases (`|...|` escaped symbols, dotted pairs, floats, strings,
/// comments, and malformed inputs) for reader-parity testing.
pub fn xar_rc_snippets() -> Val {
    vec![
        "(def f (x) (+ x 1) '|;| (+ x 1000))",
        "(def zz () '|nil)|) (def y () 1)",
        "(a |b c| d) |;| |\"| |)| |(| 1.5 -0.0 1e5 a.b 1. .5",
        "(a . b) (a |.| b) '|x| #(|y| 1.5) ''q",
        "\"str \\\" ; | (\" (x) ; comment | \" ( \n (y)",
        "(a",
        "\"abc",
        "(a |b)",
        ")",
        "#(a . b)",
        "'",
        "(a '(",
        "|"
    ]
}

/// Check that two parsed ASTs are structurally equal and format identically via `format-program`.
pub fn xar_rc_same(a: Val, b: Val) -> Val {
    ((a == b) && (format_program(a) == format_program(b)))
}

/// Verify that `xar-parse-lisp` accepts/rejects an input identically to builtin `parse-lisp` and
/// yields the exact adapted AST.
// !caps: !try
pub fn xar_rc_check(txt: Val) -> Val {
    let b = xa_try(
        (|| {
            parse_lisp(txt)
        })
    );
    let m = xar_parse_lisp(txt);
    if al_eq(al_at(b, 0), sym("ok")) {
        if head(m).is_none() {
            "tool rejects input the compiler accepts"
        } else if al_truthy(&(xar_rc_same(xar_vl(al_at(b, 1)), tail(m)))) {
            None
        } else {
            "AST differs from the compiler's reader"
        }
    } else if al_truthy(&(head(m))) {
        "tool accepts input the compiler rejects"
    } else {
        None
    }
}

/// Run `xar-rc-check` across every snippet in the reader-parity test list, returning the first
/// mismatch or nil.
// !caps: !try
pub fn xar_rc_check_all(items: Val, i: Val) -> Val {
    if items.is_none() {
        None
    } else {
        let e = xar_rc_check(head(items));
        if e.is_none() {
            xar_rc_check_all(tail(items), al_wrap((i + 1)))
        } else {
            concat("snippet ", i.to_string(), ": ", e)
        }
    }
}

/// Locate `tests/reader_corpus.aln` relative to either the repo root or a subdirectory.
// !caps: !fs-ro
pub fn xar_rc_corpus_path() -> Val {
    if (!sys_stat("tests/reader_corpus.aln").is_none()) {
        "tests/reader_corpus.aln"
    } else if (!sys_stat("../tests/reader_corpus.aln").is_none()) {
        "../tests/reader_corpus.aln"
    } else {
        None
    }
}

/// names defined by "def NAME(" lines of a python rendering
pub fn xar_rc_py_def_names(py: String, i: i64, n: i64, acc: XarStrlist) -> XarStrlist {
    let p = string_find(py, "\ndef ", i);
    if (p < 0) {
        reverse(acc)
    } else {
        let q = string_find(py, "(", al_wrap((p + 5)));
        if (q < 0) {
            reverse(acc)
        } else {
            xar_rc_py_def_names(py, q, n, cons(
                (&py[al_wrap((p + 5))..q] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                acc
            ))
        }
    }
}

/// Return true when all rendered Python `def` names in a list are pairwise distinct.
pub fn xar_rc_distinct_p(names: XarStrlist, seen: XarStrset) -> bool {
    if names.is_none() {
        true
    } else if seen.contains_key(head(names)) {
        None
    } else {
        xar_rc_distinct_p(tail(names), map_put(seen, head(names), true))
    }
}

/// Self-test checking reader parity on snippets and `tests/reader_corpus.aln`, distinct mangling of
/// `|a b|`/`a_b`/`|a-b|`/`|a;b|`, and compact AST roundtrip.
// !caps: (!io !fs !exec !try)
pub fn xar_st_reader_parity(td: Val) -> Val {
    let e1 = xar_rc_check_all(xar_rc_snippets(), 0);
    let cp = xar_rc_corpus_path();
    let src = (if cp.is_none() { None } else { read_file(cp) });
    let e2 = (if src.is_none() { None } else { xar_rc_check(src) });
    let pres = (if src.is_none() { cons(true, None) } else { xar_parse_lisp(src) });
    let forms = tail(pres);
    let clash_src = "(def |a b| (x) x)\n(def a_b (x) (|a b| x))\n(def |a-b| (x) (a_b x))\n(def |a;b| (x) x)\n(def main () (list (|a b| 1) (a_b 2) (|a-b| 3) (|a;b| 4)))\n";
    let cres = xar_parse_lisp(clash_src);
    if cp.is_none() {
        xar_skip("tests/reader_corpus.aln", "reader-corpus", concat(td, "/x"));
    } else {
        print(concat((if e2.is_none() { "[PASS] " } else { "[FAIL] " }), "reader-corpus ", cp, (if e2.is_none() { "" } else { concat(": ", e2) })));
    }
    let ok1 = e1.is_none();
    let ok2 = e2.is_none();
    print(concat((if al_truthy(&(ok1)) { "[PASS] " } else { "[FAIL] " }), "reader-snippets", (if al_truthy(&(ok1)) { "" } else { concat(": ", e1) })));
    let cpy = xar_st_m_r(tail(cres), "py", None);
    let names = xar_rc_py_def_names(concat("\n", cpy), 0, cpy.len(), None);
    let ok3 = (if (names.len() == 5) { xar_rc_distinct_p(names, HashMap::new()) } else { None });
    print(concat((if al_truthy(&(ok3)) { "[PASS] " } else { "[FAIL] " }), "mangled-names-distinct (|a b| a_b |a-b| |a;b|): ", format_sexp(names)));
    if src.is_none() {
        (if al_truthy(&(ok1)) { ok3 } else { None })
    } else {
        xar_st_m_render(forms, py("py")(js("js"), ts("ts"), rs("rust")), {
            let cmp = xar_compact_src_rewrite(src, forms);
            let cmp_ast = xar_parse_lisp(cmp);
            let ok4 = (if al_truthy(&(head(cmp_ast))) { xar_rc_same(tail(cmp_ast), forms) } else { None });
            let pyp = xar_path_join(td, "rc.py");
            let jsp = xar_path_join(td, "rc.js");
            write_file(pyp, py);
            write_file(jsp, js);
            let (py_ok, py_err) = xar_validate_py(pyp);
            let (js_ok, js_err) = xar_validate_js(jsp);
            let all = if al_truthy(&(ok1)) {
                if al_truthy(&(ok2)) {
                    if al_truthy(&(ok3)) {
                        if al_truthy(&(ok4)) {
                            if al_truthy(&(py_ok)) {
                                if al_truthy(&(js_ok)) {
                                    if al_truthy(&(xar_has_all(py, "sym(\";\")", "sym(\"a b\")", "(x + 1000)"))) {
                                        if al_truthy(&(xar_str_contains_p(js, "(x + 1000n)"))) {
                                            if al_truthy(&(xar_str_contains_p(rs, "(x + 1000)"))) {
                                                xar_str_contains_p(ts, "(x + 1000n)")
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
            } else {
                None
            };
            xar_safe_unlink(pyp);
            xar_safe_unlink(jsp);
            xar_st_report("reader-render-corpus", all, if al_truthy(&(all)) {
                "corpus rendered to py/js/ts/rust, compact rewrite re-reads to the same AST, code after |;| |\"| kept"
            } else {
                concat("compact=", xar_st_m_tf(ok4), " py_err=", py_err, " js_err=", js_err, "\n", py)
            })
        })
    }
}

/// Fix round 3: `/` in binder names, user defs shadowing builtins/helpers, +-inf literals, non-UTF-8 string bytes.
/// Helper rendering an Alien snippet to Python, JS, and Rust for the round-3 regression checks.
// !caps: !io
pub fn xar_st_render_py(src: String) -> Val {
    let pres = xar_parse_lisp(src);
    if head(pres).is_none() {
        cons(None, tail(pres))
    } else {
        xar_st_m_render(tail(pres), py("py")(js("js"), rs("rust")), cons(true, vec![py, js, rs]))
    }
}

/// Execute rendered Python code plus a driver tail under `python3` (skipping cleanly when absent) and
/// compare stdout against expected output.
// !caps: (!io !fs !exec)
pub fn xar_st_run_py(td: Val, label: Val, py: Val, tail_2: Val, want: Val) -> Val {
    let pyb = xar_which_cached("python3", td);
    if (pyb == "") {
        xar_skip("python3", label, concat(td, "/x"));
        true
    } else {
        let r = sys_exec(vec![pyb, "-"], concat(py, "\n", tail_2, "\n"));
        ((head(r) == 0) && (xar_trim(head(tail(r))) == want))
    }
}

/// Self-test verifying `/` inside binder names, user defs shadowing builtins/helpers, `+-inf`
/// literals, and non-UTF-8 byte escaping across Py/JS/Rust.
// !caps: (!io !fs !exec)
pub fn xar_st_fix3(td: Val) -> Val {
    let r1 = xar_st_render_py(concat("(def a/b (x) (+ x 1))\n(def a_div_b (x) 100)\n", "(def main () (let ((c/d 5)) (list (a/b c/d) ((lambda (e/f) (+ e/f 1)) 2) (a_div_b 3))))\n"));
    let r2 = xar_st_render_py(concat("(def sym (x) 42)\n(def len (x) 7)\n(def list (x) 8)\n(def max (a b) 9)\n(def cons (a b) 10)\n", "(def q () 'a)\n", "(def main () (+ (sym 1) (+ (len 2) (+ (max 1 2) (+ (list 3) (let ((head 3) (tail 4)) (+ head tail)))))))\n"));
    let r3 = xar_st_render_py("(def main () (+ 1e999 (+ -1e999 '(1e999)))) (def two () (list 1e999 -1e999 '(1e999 2.5))) (def minf (x) (match x (1e999 1) (-1e999 -1) (_ 0)))\n");
    let r4 = xar_st_render_py(concat("(def main () (len \"a", bytes_byte(255), "b", bytes_byte(128), "\"))\n(def u () \"caf", bytes_byte(195), bytes_byte(169), "\")\n"));
    let ok1 = if al_truthy(&(head(r1))) {
        if (!(al_truthy(&(xar_str_contains_p(head(tail(r1)), "a.b"))))) {
            if (!(al_truthy(&(xar_str_contains_p(head(tail(r1)), "c.d"))))) {
                if (!(al_truthy(&(xar_str_contains_p(nth(2, r1), "a.b"))))) {
                    if (!(al_truthy(&(xar_str_contains_p(nth(3, r1), "a::b"))))) {
                        xar_st_run_py(td, "slash-binders python execution", head(tail(r1)), "print(main())", "[6, 3, 100]")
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
    let ok2 = if al_truthy(&(head(r2))) {
        if al_truthy(&(xar_str_contains_p(head(tail(r2)), "sym_2(1)"))) {
            if (!(al_truthy(&(xar_str_contains_p(head(tail(r2)), "string_to_symbol"))))) {
                if al_truthy(&(xar_str_contains_p(head(tail(r2)), "return sym(\"a\")"))) {
                    if al_truthy(&(xar_str_contains_p(nth(2, r2), "len_2(2n)"))) {
                        if al_truthy(&(xar_str_contains_p(nth(3, r2), "len_2(2)"))) {
                            if (!(al_truthy(&(xar_str_contains_p(head(tail(r2)), "al_len"))))) {
                                xar_st_run_py(td, "shadowed-builtins python execution", head(tail(r2)), "sym = lambda s: s\nprint(main())", "73")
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
    let ok3 = if al_truthy(&(head(r3))) {
        if al_truthy(&(xar_str_contains_p(head(tail(r3)), "float('inf')"))) {
            if al_truthy(&(xar_str_contains_p(nth(2, r3), "Infinity"))) {
                if al_truthy(&(xar_str_contains_p(nth(3, r3), "f64::INFINITY"))) {
                    if al_truthy(&(xar_str_contains_p(nth(3, r3), "f64::NEG_INFINITY"))) {
                        if (!(al_truthy(&(xar_str_contains_p(head(tail(r3)), "case inf:"))))) {
                            if (!(al_truthy(&(xar_str_contains_p(nth(3, r3), "inf =>"))))) {
                                xar_st_run_py(td, "inf-literals python execution", head(tail(r3)), "print(two(), [minf(float('inf')), minf(-float('inf')), minf(42)])", "[inf, -inf, [inf, 2.5]] [1, -1, 0]")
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
    let ok4 = if al_truthy(&(head(r4))) {
        if al_truthy(&(xar_str_contains_p(head(tail(r4)), "\\udcff"))) {
            if al_truthy(&(xar_str_contains_p(head(tail(r4)), "\\udc80"))) {
                if al_truthy(&(xar_str_contains_p(head(tail(r4)), concat("caf", bytes_byte(195), bytes_byte(169))))) {
                    if al_truthy(&(xar_str_contains_p(nth(2, r4), "\\udcff"))) {
                        if al_truthy(&(xar_str_contains_p(nth(3, r4), "\\u{FFFD}"))) {
                            xar_st_run_py(td, "non-utf8-bytes python execution", head(tail(r4)), "print(main())", "4")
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
    let ok = if al_truthy(&(ok1)) {
        (if al_truthy(&(ok2)) { (if al_truthy(&(ok3)) { ok4 } else { None }) } else { None })
    } else {
        None
    };
    xar_st_report("fix3-slash-shadow-inf-bytes", ok, if al_truthy(&(ok)) {
        "slash binders, builtin shadowing, inf literals, non-UTF-8 bytes"
    } else {
        concat("slash=", xar_st_m_tf(ok1), xar_st_m_flags("shadow"(ok2), "inf"(ok3), "bytes"(ok4)))
    })
}

/// Symbol `case` keys, a `t`/`else` default that is not the last clause, and the JS `int` helper on VT / FF / NUL.
/// The rendered code is executed under python3 / node and compared with what Alien itself returns.
// !caps: (!io !fs !exec)
pub fn xar_st_sym_case(td: Val) -> Val {
    let src = concat("(def c9 (x) (case x (t \"all\") (1 \"one\")))\n", "(def c8 (x) (case x (else \"all\") (1 \"one\")))\n", "(def c7 (x) (case x (1 \"one\") (else \"dflt\") (2 \"two\")))\n", "(def cs (x) (case x (a 1) (b 2) (else 3)))\n", "(def cl (x) (case x ((a b) 1) ((c) 2) (otherwise 4) (else 3)))\n", "(def main () (list (c9 1) (c9 5) (c8 1) (c7 1) (c7 2) (cs 'b) (cs 'z) (cl 'b) (cl 'c) (cl 'otherwise) (cl 'q) (cs 'a) (cl 'a)))\n", "(def ints () (list (int \"", bytes_byte(11), "12\") (int \"", bytes_byte(12), "12\") (int \"", bytes_byte(0), "12\") ", "(int \"12", bytes_byte(0), "5\") (int \" ", bytes_byte(11), "-3\") (int \" \t-7x\") (int \"+5\") (int \"\")))\n");
    let want = "all,all,all,one,dflt,2,3,1,2,4,3,1,1";
    let pres = xar_parse_lisp(src);
    if head(pres).is_none() {
        xar_st_report("symbol-case-keys", None, tail(pres))
    } else {
        let forms = tail(pres);
        xar_st_m_render(forms, py("py")(js("js"), ts("ts"), rs("rust")), {
            let pyb = xar_which_cached("python3", td);
            let nodeb = xar_which_cached("node", td);
            let (py_run, py_det) = xar_exec_expect("python3", pyb, vec![pyb, "-"], concat(py, "\nprint(\",\".join(map(str, main())))\n"), want, "symbol-case-keys python execution", concat(td, "/x"));
            let (js_run, js_det) = xar_exec_expect("node", nodeb, vec![nodeb, "-"], concat(js, "\nconsole.log(main().map(String).join(\",\"), ints().map(String).join(\",\"));\n"), concat(want, " 0,0,0,12,0,-7,5,0"), "symbol-case-keys javascript execution", concat(td, "/x"));
            let ok = if al_truthy(&(py_run)) {
                if al_truthy(&(js_run)) {
                    if al_truthy(&(xar_has_all(ts, "const sym = (s: string): symbol => Symbol.for(s)", "case sym(\"a\"):"))) {
                        xar_st_m_chk(rs, _has("== sym(\"a\")"), _no("const sym"))
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            };
            xar_st_report("symbol-case-keys", ok, if al_truthy(&(ok)) {
                concat("symbol case keys (single and list) and a non-last t/else default behave as in Alien under python3/node; js int skips only space/tab/CR/LF (VT, FF, leading NUL give 0; embedded NUL stops the number)", xar_live_skip_note(py_det, js_det))
            } else {
                concat("py=", py_det, " js=", js_det)
            })
        })
    }
}

/// Self-test verifying `;;` docblock preservation, escaping, indentation, `--annotate` interplay, and banner/header filtering across py/js/ts/rust.
// !caps: (!io !fs !exec)
pub fn xar_st_docblocks(td: Val) -> Val {
    let src = concat(";;; FILE-HEADER-MUST-NOT-ATTACH\n", ";;; Second file header line\n", "\n", ";;; ========\n", ";; --------\n", ";; Core math module.\r\n", "(module doc.math\n", "  (export Box make-box Val ok-p add-safe)\n", "  ;; Tagged value ADT.\n", "  (data Val (Empty) (Num (v i64))) ;; TRAILING-MUST-NOT-ATTACH\n", "  (struct Box (x i64))\n", "\n", "  ;; Adds x and y; handles tricky chars: */ alert(1), \"\"\"triple\"\"\", 'q', \\bs, λ.\n", "  ;;\n", "  ;;   - preserves extra leading space\n", "  (def add-safe ((x i64) (y i64)) -> i64\n", "    (+ x y)))\n", "\n", "(import doc.math :as dm)\n", "\n", ";; Private helper after elided inline import.\n", "(def- helper-double ((n i64)) -> i64\n", "  (dm/add-safe n n))\n", "\n", ";;; ========\n", ";;; SECTION-BANNER-MUST-NOT-ATTACH\n", ";;; ========\n", "(def no-doc-after-divider ((n i64)) -> i64 n)\n", "\n", ";; Pipe-escaped function docblock.\n", "(def |pipe-fn| ((x i64)) -> i64 x)\n", "\n", ";; Macro docblock.\n", "(defmacro id-mac (x) x)\n");
    xar_with_parsed(
        "docblocks",
        forms,
        src,
        xar_st_m_render_src(src, forms, py_out("py")(
            js_out("js"),
            ts_out("ts"),
            rs_out("rust"),
            go_out("go"),
            erl_out("erl"),
            py_ann("py", true),
            js_ann("js", true),
            rs_ann("rust", true)
        ), xar_with_py_js_check(
            td,
            "doc",
            py_out,
            js_out,
            py_ok,
            py_err,
            js_ok,
            js_err,
            xar_with_py_js_check(
                td,
                "docann",
                py_ann,
                js_ann,
                pya_ok,
                pya_err,
                jsa_ok,
                jsa_err,
                {
                    let py_chk = if al_truthy(&(xar_has_all(
                            py_out,
                            "# Core math module.\n# module doc.math",
                            "# Tagged value ADT.\n",
                            "# Adds x and y; handles tricky chars: */ alert(1), \"\"\"triple\"\"\", 'q', \\bs, λ.\n#\n#   - preserves extra leading space\n",
                            "# Private helper after elided inline import.\n# local\ndef helper_double",
                            "# Pipe-escaped function docblock.\n",
                            "# Macro docblock.\n"
                        ))) {
                        if al_truthy(&(xar_has_all(py_ann, "# Alien: ", "# Private helper after elided inline import."))) {
                            xar_st_m_has_none(py_out, "FILE-HEADER-MUST-NOT-ATTACH", "SECTION-BANNER-MUST-NOT-ATTACH", "TRAILING-MUST-NOT-ATTACH", "========", "--------", "\r")
                        } else {
                            None
                        }
                    } else {
                        None
                    };
                    let js_chk = if al_truthy(&(xar_has_all(
                            js_out,
                            "/** Core math module. */\n// module doc.math",
                            "/** Tagged value ADT. */\n",
                            "/**\n * Adds x and y; handles tricky chars: * / alert(1), \"\"\"triple\"\"\", 'q', \\bs, λ.\n *\n *   - preserves extra leading space\n */\n",
                            "/** Private helper after elided inline import. */\n// local\n",
                            "/** Macro docblock. */\n"
                        ))) {
                        if al_truthy(&(xar_has_all(js_ann, "// Alien: ", "/** Private helper after elided inline import. */"))) {
                            xar_st_m_has_none(js_out, "*/ alert(1)", "FILE-HEADER-MUST-NOT-ATTACH", "SECTION-BANNER-MUST-NOT-ATTACH", "TRAILING-MUST-NOT-ATTACH", "========")
                        } else {
                            None
                        }
                    } else {
                        None
                    };
                    let ts_chk = xar_st_m_chk(ts_out, _has(
                        "/** Core math module. */\nexport namespace doc.math",
                        "  /** Tagged value ADT. */\n",
                        "  /**\n   * Adds x and y; handles tricky chars: * / alert(1), \"\"\"triple\"\"\", 'q', \\bs, λ.\n   *\n   *   - preserves extra leading space\n   */\n",
                        "/** Private helper after elided inline import. */\n"
                    ), _no(
                        "*/ alert(1)",
                        "FILE-HEADER-MUST-NOT-ATTACH",
                        "SECTION-BANNER-MUST-NOT-ATTACH",
                        "TRAILING-MUST-NOT-ATTACH"
                    ));
                    let rs_chk = if al_truthy(&(xar_has_all(
                            rs_out,
                            "/// Core math module.\npub mod doc {",
                            "        /// Tagged value ADT.\n",
                            "        /// Adds x and y; handles tricky chars: */ alert(1), \"\"\"triple\"\"\", 'q', \\bs, λ.\n        ///\n        ///   - preserves extra leading space\n        pub fn add_safe",
                            "/// Private helper after elided inline import.\n// local\nfn helper_double",
                            "/// Macro docblock.\n"
                        ))) {
                        if al_truthy(&(xar_has_all(rs_ann, "// Alien: ", "/// Private helper after elided inline import."))) {
                            xar_st_m_has_none(rs_out, "FILE-HEADER-MUST-NOT-ATTACH", "SECTION-BANNER-MUST-NOT-ATTACH", "TRAILING-MUST-NOT-ATTACH", "========")
                        } else {
                            None
                        }
                    } else {
                        None
                    };
                    let go_chk = xar_st_m_chk(go_out, _has(
                        "// Core math module.\n// module doc.math",
                        "// Pipe-escaped function docblock.\nfunc pipeFn",
                        "// Private helper after elided inline import.\n// local\nfunc helperDouble"
                    ), _no("FILE-HEADER-MUST-NOT-ATTACH", "SECTION-BANNER-MUST-NOT-ATTACH", "TRAILING-MUST-NOT-ATTACH"));
                    let erl_chk = xar_st_m_chk(erl_out, _has(
                        "%% Core math module.\n% module doc.math",
                        "%% Pipe-escaped function docblock.\n% -spec pipe_fn(",
                        "%% Private helper after elided inline import.\n% local\n"
                    ), _no("FILE-HEADER-MUST-NOT-ATTACH", "SECTION-BANNER-MUST-NOT-ATTACH", "TRAILING-MUST-NOT-ATTACH"));
                    let ok = if al_truthy(&(py_ok)) {
                        if al_truthy(&(js_ok)) {
                            if al_truthy(&(pya_ok)) {
                                if al_truthy(&(jsa_ok)) {
                                    if al_truthy(&(py_chk)) {
                                        if al_truthy(&(js_chk)) {
                                            if al_truthy(&(ts_chk)) {
                                                (if al_truthy(&(rs_chk)) { (if al_truthy(&(go_chk)) { erl_chk } else { None }) } else { None })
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
                    xar_st_report("docblocks", ok, if al_truthy(&(ok)) {
                        "docblocks preserved in py/js/ts/rust/go/erl (nested module indent, */ escape, |pipe-fn|, --annotate, banners/dividers/trailing skipped)"
                    } else {
                        concat(xar_st_m_okstrs("py_ok"(py_ok, py_err), "js_ok"(js_ok, js_err), "pya_ok"(pya_ok, pya_err), "jsa_ok"(jsa_ok, jsa_err)), xar_st_m_flags("py_chk"(py_chk), "js_chk"(js_chk), "ts_chk"(ts_chk), "rs_chk"(rs_chk), "go_chk"(go_chk), "erl_chk"(erl_chk)), " py_err=", py_err, " js_err=", js_err)
                    })
                }
            )
        ))
    )
}

/// Write one rendered Go test program to a temporary `.go` file, syntax-check it via `gofmt`, and unlink it.
// !caps: (!io !fs !exec)
pub fn xar_st_go_check_one(td: Val, stem: Val, src_go: Val) -> Val {
    xar_st_m_with_val(td, (ok(err, concat(stem, ".go"), src_go, "go"))(), (ok, err))
}

/// Self-test verifying the Go renderer across `go`/`golang` aliases, ADTs, generics, injective mangling, docblocks, actors, contracts, and `gofmt`.
// !caps: (!io !fs !exec)
pub fn xar_st_go(td: Val) -> Val {
    let norm_ok = (
        (xar_norm_lang("go") == "go") &&
        ((xar_norm_lang("golang") == "go") && (xar_norm_lang("GoLang") == "go"))
    );
    let rich_src = concat(";;; ============================================================================\n", ";;; Section 1: Should NOT attach as docblock\n", ";;; ============================================================================\n", "(def no-banner-doc ((x i64)) -> i64 x)\n\n", ";; Detached comment before blank line.\n\n", "(def detached-doc ((x i64)) -> i64 x)\n\n", ";; Core ADT module.\n", "(module adt.core\n", "  ;; Generic option sum type.\n", "  (data (Option a) (None) (Some (val a)))\n", "  (data (Result ok err) (Ok (val ok)) (Err (msg err)))\n", "  ;; Boxed value struct.\n", "  (struct (Box a) (val a))\n", "  ;; Unwraps positive option values.\n", "  ;; Falls back when None or non-positive.\n", "  (def unwrap-pos ((opt (Option i64)) (fb i64 (>= fb 0))) -> (i64 (>= result 0))\n", "    (decreases fb)\n", "    (match opt\n", "      (None fb)\n", "      ((Some v) :when (> v 0) v)\n", "      ((Some _) fb)))\n", "  ;; Pure macro inside module.\n", "  (defmacro when-ok (c &rest body)\n", "    `(if ,c (progn ,@body) nil)))\n\n", "(import adt.core :as adt)\n\n", ";; Injective mangling + Go keywords + literals + actors.\n", "(def foo-bar ((type i64) (func i64) (range i64) (select i64)) -> i64\n", "  (+ type func range select))\n", "(def foo_bar ((chan i64) (defer i64) (go i64) (map map)) -> any !actors\n", "  (let* ((big 1000000000000000000000000000000)\n", "         (inf 1e999)\n", "         (ninf -1e999)\n", "         (nan (f64/ (f64 0) (f64 0)))\n", "         (raw \"a\\nb\\t\\\"", bytes_byte(255), bytes_byte(128), "caf", bytes_byte(195), bytes_byte(169), "\")\n", "         (opt (adt/Some (adt/box-val (adt/make-box 42))))\n", "         (res (adt/unwrap-pos opt 0))\n", "         (fut (par-let ((a (force (future 10))) (b 20)) (+ a b)))\n", "         (rm (recv-match\n", "               ((or 'ping 'pong) 1)\n", "               ((:after 100) 0))))\n", "    (with-arena\n", "      (catch-return\n", "        (if (> res 0)\n", "          (return-val (list big inf ninf nan raw fut rm chan defer go (get map 'k)))\n", "          (foo-bar 1 2 3 4))))))\n", "(def punct-arg (|-|) (+ |-| 1))\n");
    let pres1 = xar_parse_lisp(xar_st_synthetic_src());
    let pres2 = xar_parse_lisp(rich_src);
    if (head(pres1).is_none() || head(pres2).is_none()) {
        xar_st_report("go-renderer", None, "failed to parse go self-test sources")
    } else {
        let go_syn = xar_st_m_r(tail(pres1), "go", true);
        xar_st_m_render_src(rich_src, tail(pres2), go_rich("go")(go_rich_ann("go", true)), {
            let (ok1, err1) = xar_st_go_check_one(td, "go_syn", go_syn);
            let (ok2, err2) = xar_st_go_check_one(td, "go_rich", go_rich);
            let (ok3, err3) = xar_st_go_check_one(td, "go_rich_ann", go_rich_ann);
            let syn_chk = xar_has_all(
                go_syn,
                "// [Alien pure view (go)",
                "package alien",
                "// Alien: ",
                "type Pt struct",
                "func makePt(",
                "switch ",
                "alSym(",
                "alWrap("
            );
            let rich_chk = xar_st_m_chk(go_rich, _has(
                "type AdtCore__Option[A any] interface",
                "type AdtCore__None[A any] struct{}",
                "type AdtCore__Some[A any] struct",
                "type AdtCore__Result[Ok any, Err any] interface",
                "\tVal Ok\n",
                "\tMsg Err\n",
                "type AdtCore__Box[A any] struct",
                "func adt_core__whenOk(c any, body ...any)",
                "func fooBar(",
                "func foo_bar(",
                "type_ int64",
                "func_ int64",
                "range_ int64",
                "select_ int64",
                "alBigInt(\"1000000000000000000000000000000\")",
                "alInf(1)",
                "alInf(-1)",
                "\\xff\\x80",
                "alAssert(",
                "// decreases: ",
                "// !caps: !actors",
                "alFuture(",
                "alRecvTimeout(",
                "alCatchReturn(",
                "alQuasiquote(",
                "_, ok := __xar_m.(AdtCore__None[int64])",
                "_, ok := __xar_m.(AdtCore__Some[int64])",
                "if r := recover(); r != nil"
            ), _no("alIsStruct", "func punctArg(_ ", "import \""));
            let doc_chk = if al_truthy(&(xar_st_m_chk(go_rich, _has(
                    "// Core ADT module.\n// module adt.core\n",
                    "// Generic option sum type.\ntype AdtCore__Option",
                    "// Boxed value struct.\ntype AdtCore__Box",
                    "// Unwraps positive option values.\n// Falls back when None or non-positive.\nfunc adt_core__unwrapPos",
                    "// Pure macro inside module.\n// macro\nfunc adt_core__whenOk",
                    "// Injective mangling + Go keywords + literals + actors.\nfunc fooBar"
                ), _no("Should NOT attach", "Detached comment")))) {
                xar_has_all(
                    go_rich_ann,
                    "// Alien: ",
                    "// Injective mangling + Go keywords + literals + actors.\nfunc fooBar"
                )
            } else {
                None
            };
            let ok = if al_truthy(&(norm_ok)) {
                if al_truthy(&(ok1)) {
                    if al_truthy(&(ok2)) {
                        if al_truthy(&(ok3)) {
                            if al_truthy(&(syn_chk)) {
                                (if al_truthy(&(rich_chk)) { doc_chk } else { None })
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
            xar_st_report("go-renderer", ok, if al_truthy(&(ok)) {
                concat("gofmt=", xar_okstr(ok1, err1), "/", xar_okstr(ok2, err2), "/", xar_okstr(ok3, err3), ", go/golang norm, ADT/generics, injective mangling, docblocks & --annotate ok")
            } else {
                concat("norm=", xar_st_m_tf(norm_ok), " ok1=", xar_okstr(ok1, err1), " ok2=", xar_okstr(ok2, err2), " ok3=", xar_okstr(ok3, err3), xar_st_m_flags("syn"(syn_chk), "rich"(rich_chk), "doc"(doc_chk)), " e1=", err1, " e2=", err2, " e3=", err3)
            })
        })
    }
}

/// Self-test verifying the Erlang renderer across `-module`/`-export`, records, ADTs, shadowing, actors, injective mangling, docblocks, and `erlc`.
// !caps: (!io !fs !exec)
pub fn xar_st_erl(td: Val) -> Val {
    let src = concat(";;; ============================================================================\n", ";;; Section 1: Erlang self-test\n", ";;; ============================================================================\n", "\n", ";; Detached comment followed by blank line must NOT attach.\n", "\n", ";; Option ADT for testing tagged tuples.\n", "(data (Option a) (None) (Some (val a)))\n", ";; Point record.\n", "(defstruct pt x y)\n", ";; Helper with shadowed let* bindings.\n", "(def- helper-inc ((x i64))\n", "  (let* ((x (fx+ x 1))\n", "         (y (fx* x 2))\n", "         (x (fx+ y 3)))\n", "    x))\n", ";; Actor demo with spawn, send, recv-match, and timeout.\n", "(def actor-demo ((opt (Option i64))) !actors\n", "  (let* ((me (self))\n", "         (_p (spawn helper-inc (list 5)))\n", "         (_s (send me (Some 42)))\n", "         (v (match opt\n", "              (None 0)\n", "              ((Some n) :when (> n 0) n)\n", "              ((Some _) 0)))\n", "         (r (recv-match\n", "              ((Some m) :when (> m 0) m)\n", "              ((:after 100) nil))))\n", "    (if (and r (> v 0))\n", "      (+ r v 1000000000000000000000000000000)\n", "      (list (f64 \"nan\") (f64 \"inf\") (f64 \"-inf\") #(1 2) (map 'k 1)))))\n", "(def foo-bar (x) x)\n", "(def foo_bar (x) (+ x 1))\n", "(def case (after) (if after 1 2))\n", "(def guard-truthy (v) (match v (x :when x 1) (x :when (and x (> x 0)) 2) (_ 0)))\n", "(def under-arg (__) (+ __ 1))\n");
    let pres = xar_parse_lisp(src);
    if head(pres).is_none() {
        xar_st_report("erlang-renderer", None, tail(pres))
    } else {
        let forms = tail(pres);
        let (out, df, st, ef, _lines) = xar_render_program_src(src, forms, "erl", None);
        let out_ann = xar_st_m_rs(src, forms, "erl", true);
        let out_nodoc = xar_st_m_r(forms, "erl", None);
        let ep = xar_path_join(td, "alien_mod.erl");
        write_file(ep, out);
        let (erlc_ok, erlc_err) = xar_validate_erl(ep, td);
        xar_safe_unlink(ep);
        xar_safe_unlink(xar_path_join(td, "alien_mod.beam"));
        let ok_hdr = xar_has_all(
            out,
            "% [Alien pure view (erlang) | 7 fns, 2 structs | 1 effectful]",
            "-module(alien_mod).",
            "-export([actor_demo/1, foo_bar/1, foo_bar_2/1, case_/1, guard_truthy/1, under_arg/1])."
        );
        let ok_no_priv = (!(al_truthy(&(xar_str_contains_p(out, "helper_inc/1")))));
        let ok_structs = xar_has_all(
            out,
            "-record(pt, {x, y}).",
            "%% -type option(A) :: {none} | {some, A}.",
            "make_pt(X, Y) -> #pt{x = X, y = Y}."
        );
        let ok_shadow = xar_has_all(out, "X_1 = al_wrap((X + 1))", "X_2 = al_wrap((Y + 3))");
        let ok_actors = xar_has_all(
            out,
            "self()",
            "spawn(fun() -> helper_inc(5) end)",
            "(Me ! {some, 42})",
            "receive",
            "{some, M} when (M > 0) -> M",
            "after 100 ->"
        );
        let ok_exprs = xar_st_m_chk(out, _has(
            "case ",
            "true -> ",
            "false -> ",
            "1000000000000000000000000000000",
            "al_vec([1, 2])",
            "#{k => 1}",
            "al_wrap(",
            "al_truthy(",
            "case_(After) ->",
            "when ((X =/= nil) andalso (X =/= false)) -> 1",
            "when (((X_1 =/= nil) andalso (X_1 =/= false)) andalso (X_1 > 0)) -> 2",
            "under_arg(_V) ->"
        ), _no("when al_truthy(", "when (al_truthy(", "under_arg(_)"));
        let ok_no_unused_helpers = (!(al_truthy(&(xar_str_contains_p(out, "al_div(")))));
        let ok_docs = if al_truthy(&(xar_st_m_chk(out, _has(
                "%% Option ADT for testing tagged tuples.\n%% -type option(A)",
                "%% Point record.\n-record(pt, {x, y}).",
                "%% Helper with shadowed let* bindings.\n% local\n",
                "%% Actor demo with spawn, send, recv-match, and timeout.\n% !caps: !actors"
            ), _no("Detached comment", "Section 1: Erlang self-test")))) {
            if al_truthy(&(xar_has_all(out_ann, "% Alien: (def actor-demo", "%% Actor demo with spawn"))) {
                xar_st_m_chk(out_nodoc, _has("-module(alien_mod)."), _no("%% Actor demo with spawn"))
            } else {
                None
            }
        } else {
            None
        };
        let ok_counts = ((df == 7) && ((st == 2) && (ef == 1)));
        let ok = if al_truthy(&(erlc_ok)) {
            if al_truthy(&(ok_hdr)) {
                if al_truthy(&(ok_no_priv)) {
                    if al_truthy(&(ok_structs)) {
                        if al_truthy(&(ok_shadow)) {
                            if al_truthy(&(ok_actors)) {
                                if al_truthy(&(ok_exprs)) {
                                    if al_truthy(&(ok_no_unused_helpers)) {
                                        (if al_truthy(&(ok_docs)) { ok_counts } else { None })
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
        xar_st_report("erlang-renderer", ok, if al_truthy(&(ok)) {
            concat("erlc=", xar_okstr(erlc_ok, erlc_err), " header/export/records/ADTs/shadowing/actors/mangling/docblocks+annotate ok")
        } else {
            concat("erlc=", xar_okstr(erlc_ok, erlc_err), " err=", xar_trim(erlc_err), " hdr=", ok_hdr.to_string(), " nopriv=", ok_no_priv.to_string(), " structs=", ok_structs.to_string(), " shadow=", ok_shadow.to_string(), " actors=", ok_actors.to_string(), " exprs=", ok_exprs.to_string(), " unused=", ok_no_unused_helpers.to_string(), " docs=", ok_docs.to_string(), " counts=", ok_counts.to_string())
        })
    }
}

/// Verify that both AST-level and source-preserving compact renderers keep `map-get-or` un-renamed when `get-or` is shadowed.
pub fn xar_st_compact_shadow_kept_p(src: String) -> bool {
    let pres = xar_parse_lisp(src);
    if head(pres).is_none() {
        None
    } else {
        let forms = tail(pres);
        let (cmp, _a, _b, _c, _d) = xar_render_compact(forms, "", None);
        let cs = xar_st_m_rcmp_src(src, forms, None);
        if al_truthy(&(xar_str_contains_p(cmp, "(map-get-or m"))) {
            xar_str_contains_p(cs, "(map-get-or m")
        } else {
            None
        }
    }
}

/// Self-test verifying parameterized containers (`pvec`/`!vec`/`!map`/`pair`), `@unique` annotations,
/// container/index guards for `map-get-or`/`get-or`/`vec-get-or`/`pvec-get-or`/`list-head-or`/`try-parse-lisp`,
/// compact shadow protection across 7 targets, and the Wave-T15 renderer self-test suite.
// !caps: (!io !fs !exec !try)
pub fn xar_st_containers_and_helpers(td: Val) -> Val {
    let src = concat("(struct Bag (pv (pvec i64)) (uv (!vec str)) (um (!map str i64)) (pr (pair str i64)) (nested (pvec (vec i64))))\n", "(def lookup ((m (!map str i64)) (v (!vec i64)) (p (pvec i64)) (xs (list i64))) -> (pair str i64)\n", "  (let* (((u (!vec i64)) v)\n", "         (a (map-get-or m \"a\" 99))\n", "         (b (get-or m \"nilk\" 99))\n", "         (c (map-get-or m \"missing\" 7))\n", "         (d (vec-get-or u -1 -1))\n", "         (e (vec-get-or u 9 -5))\n", "         (f (pvec-get-or p 0 -2))\n", "         (g (pvec-get-or p -9 -3))\n", "         (h (list-head-or xs 11))\n", "         (k (list-head-or nil 13)))\n", "    (list a b c d e f g h k)))\n", "(def parse-demo ((s str)) (try-parse-lisp s))\n", "(def run-demo ()\n", "  (lookup (map \"a\" 1 \"nilk\" nil) #(10 20) #(30 40) '(5 6)))\n");
    let pres = xar_parse_lisp(src);
    if head(pres).is_none() {
        xar_st_report("containers-and-helpers", None, tail(pres))
    } else {
        let forms = tail(pres);
        xar_st_m_render(forms, py("py")(js("js"), ts("ts"), rs("rust"), go_out("go"), erl_out("erl")), {
            let (cmp, _a7, _b7, _c7, _d7) = xar_render_compact(forms, "", None);
            xar_st_m_with_val(td, (go_fmt_ok(go_fmt_err, "ct_helpers.go", go_out, "go"))(erlc_ok(erlc_err, "alien_mod.erl", erl_out, "erl")), {
                let pyb = xar_which_cached("python3", td);
                let nodeb = xar_which_cached("node", td);
                let py_want = "1,None,7,20,-5,30,-3,5,13|ok|ok|ok|ok|ok|ok";
                let js_want = "1,null,7,20,-5,30,-3,5,13|ok|ok|ok|ok|ok|ok";
                let py_drv = concat(py, "\ndef _chk(fn):\n", "    try:\n", "        fn()\n", "        return 'bad'\n", "    except TypeError:\n", "        return 'ok'\n", "print(\",\".join(map(str, run_demo()))", " + '|' + _chk(lambda: al_vec_get_or([10,20], 5.5, -1))", " + '|' + _chk(lambda: al_vec_get_or([10,20], True, -1))", " + '|' + _chk(lambda: al_vec_get_or('hello', 0, -1))", " + '|' + _chk(lambda: al_map_get_or([0, 20], 0, 99))", " + '|' + _chk(lambda: al_list_head_or('abc', -1))", " + '|' + _chk(lambda: al_list_head_or(42, -1)))\n");
                let js_drv = concat(js, "\nfunction _chk(fn) { try { fn(); return 'bad'; } catch (e) { return e instanceof TypeError ? 'ok' : 'bad:' + e; } }\n", "console.log(runDemo().map(String).join(',')", " + '|' + _chk(() => al_vec_get_or([10n, 20n], 5.5, -1n))", " + '|' + _chk(() => al_vec_get_or([10n, 20n], true, -1n))", " + '|' + _chk(() => al_vec_get_or('hello', 0n, -1n))", " + '|' + _chk(() => al_map_get_or([0n, 20n], 0n, 99n))", " + '|' + _chk(() => al_list_head_or('abc', -1n))", " + '|' + _chk(() => al_list_head_or(42n, -1n)));\n");
                let (py_run, py_det) = xar_exec_expect("python3", pyb, vec![pyb, "-"], py_drv, py_want, "containers-and-helpers python", concat(td, "/x"));
                let (js_run, js_det) = xar_exec_expect("node", nodeb, vec![nodeb, "-"], js_drv, js_want, "containers-and-helpers node", concat(td, "/x"));
                let py_ok = if al_truthy(&(py_run)) {
                    xar_has_all(
                        py,
                        "pv: list[int]",
                        "uv: list[str]",
                        "um: dict[str, int]",
                        "pr: tuple[str, int]",
                        "u: list[int] = v  # !unique",
                        "try_parse_lisp(s)"
                    )
                } else {
                    None
                };
                let js_ok = (if al_truthy(&(js_run)) { xar_str_contains_p(js, "tryParseLisp(s)") } else { None });
                let ts_ok = xar_has_all(
                    ts,
                    "pv: readonly bigint[]",
                    "uv: readonly string[]",
                    "um: ReadonlyMap<string, bigint>",
                    "pr: [string, bigint]",
                    "nested: readonly (readonly bigint[])[]",
                    "const u: readonly bigint[] = v; // !unique",
                    "al_map_get_or",
                    "al_vec_get_or",
                    "al_list_head_or"
                );
                let rs_ok = xar_has_all(
                    rs,
                    "pv: Vec<i64>",
                    "uv: Vec<String>",
                    "um: HashMap<String, i64>",
                    "pr: (String, i64)",
                    "let u: Vec<i64> = v; // !unique",
                    "try_parse_lisp(s)"
                );
                let go_ok = if al_truthy(&(go_fmt_ok)) {
                    xar_has_all(
                        go_out,
                        "Pv []int64",
                        "Uv []string",
                        "Um map[string]int64",
                        "Nested [][]int64",
                        "alMapGetOr(",
                        "alVecGetOr(",
                        "alListHeadOr(",
                        "tryParseLisp(s)"
                    )
                } else {
                    None
                };
                let erl_ok = if al_truthy(&(erlc_ok)) {
                    xar_has_all(
                        erl_out,
                        "list(integer())",
                        "#{string() => integer()}",
                        "al_map_get_or(",
                        "al_vec_get_or(",
                        "al_list_head_or(",
                        "al_try_parse_lisp(S)"
                    )
                } else {
                    None
                };
                let cmp_re = xar_parse_lisp(cmp);
                let sh_ok = if al_truthy(&(xar_st_compact_shadow_kept_p("(defmacro get-or (m k d) 0)\n(def f (m) (map-get-or m \"a\" 1))\n"))) {
                    if al_truthy(&(xar_st_compact_shadow_kept_p("(data D (get-or (x i64)))\n(def f (m) (map-get-or m \"a\" 1))\n"))) {
                        if al_truthy(&(xar_st_compact_shadow_kept_p("(struct get (or i64))\n(def f (m) (map-get-or m \"a\" 1))\n"))) {
                            xar_st_compact_shadow_kept_p("(import ext :only (get-or))\n(def f (m) (map-get-or m \"a\" 1))\n")
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                };
                let cmp_ok = if (!head(cmp_re).is_none()) {
                    if al_truthy(&(xar_has_all(
                            cmp,
                            "(pvec i64)",
                            "(!vec i64)",
                            "(!map str i64)",
                            "(get-or m",
                            "(vec-get-or u",
                            "(pvec-get-or p",
                            "(list-head-or xs",
                            "(try-parse-lisp s)"
                        ))) {
                        sh_ok
                    } else {
                        None
                    }
                } else {
                    None
                };
                let ok = if al_truthy(&(py_ok)) {
                    if al_truthy(&(js_ok)) {
                        if al_truthy(&(ts_ok)) {
                            if al_truthy(&(rs_ok)) {
                                (if al_truthy(&(go_ok)) { (if al_truthy(&(erl_ok)) { cmp_ok } else { None }) } else { None })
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
                let ok_orig = xar_st_report("containers-and-helpers", ok, if al_truthy(&(ok)) {
                    concat("pvec/!vec/!map types, @unique comments, py/js/go/erl container+index guards, gofmt+erlc, compact shadow guards ok", xar_live_skip_note(py_det, js_det))
                } else {
                    concat("py=", py_ok.to_string(), ":", py_det, " js=", js_ok.to_string(), ":", js_det, " ts=", ts_ok.to_string(), " rs=", rs_ok.to_string(), " go=", go_ok.to_string(), ":", go_fmt_err, " erl=", erl_ok.to_string(), ":", erlc_err, " cmp=", cmp_ok.to_string(), " sh=", sh_ok.to_string())
                });
                let ok_t15 = xar_t15_test_run(td);
                let ok_t18b = xar_t18b_test_run(td);
                let ok_t21a = xar_t21a_test_run(td);
                if al_truthy(&(ok_orig)) {
                    (if al_truthy(&(ok_t15)) { (if al_truthy(&(ok_t18b)) { ok_t21a } else { None }) } else { None })
                } else {
                    None
                }
            })
        })
    }
}

/// R4-10: match or-patterns with bindings (py/js/ts/rust + expr + guarded), nested cons-patterns, Rust non-ADT fallback.
// !caps: (!io !fs !exec)
pub fn xar_st_r4_10_match(td: Val) -> Val {
    let src = concat("(data E (A (x i64) (y i64)) (B (y i64) (x i64)))\n", "(def f ((e E)) -> i64 (match e ((or (A x y) (B y x)) (- x y))))\n", "(def fg ((e E)) -> i64 (match e ((or (A x y) (B y x)) :when (> x y) (- x y)) (_ 0)))\n", "(def fexpr ((e E)) -> i64 (+ 1 (match e ((or (A x y) (B y x)) (- x y)))))\n", "(def g (xs) (match xs ((cons a (cons b rest)) (list a b rest)) ((cons a nil) (list a)) (nil 'empty) (_ 'other)))\n", "(def g2 (xs) (match xs ((cons a (list b c)) (list a b c)) (_ 'nope)))\n");
    let pres = xar_parse_lisp(src);
    if head(pres).is_none() {
        xar_st_report("r4-10-match-or-cons-rust", None, tail(pres))
    } else {
        let forms = tail(pres);
        xar_st_m_render(forms, py("py")(js("js"), ts("ts"), rs("rust")), xar_with_py_js_check(
            td,
            "r410",
            py,
            js,
            py_ok,
            py_err,
            js_ok,
            js_err,
            {
                let pyb = xar_which_cached("python3", td);
                let nodeb = xar_which_cached("node", td);
                let py_want = "7 7 7 0 8 8 [1, 2, [3, 4]] [9] empty other [10, 20, 30] nope";
                let js_want = "7,7,7,0,8,8";
                let (py_run, py_det) = xar_exec_expect("python3", pyb, vec![pyb, "-"], concat(py, "\nprint(f(A(10, 3)), f(B(3, 10)), fg(A(10, 3)), fg(B(10, 3)), ", "fexpr(A(10, 3)), fexpr(B(3, 10)), ", "g([1, 2, 3, 4]), g([9]), g(None), g(42), g2([10, 20, 30]), g2([10]))\n"), py_want, "r4-10 python execution", concat(td, "/x"));
                let (js_run, js_det) = xar_exec_expect("node", nodeb, vec![nodeb, "-"], concat(js, "\nconsole.log([f(A(10n, 3n)), f(B(3n, 10n)), fg(A(10n, 3n)), fg(B(10n, 3n)), ", "fexpr(A(10n, 3n)), fexpr(B(3n, 10n))].map(String).join(\",\"));\n"), js_want, "r4-10 node execution", concat(td, "/x"));
                let rs_ok = xar_st_m_chk(rs, _has("E::A(x, y) | E::B(y, x) =>", "is_pair(__xar_m)", ".is_none()"), _no("y_2", "x_2", "===", "null"));
                let ts_ok = xar_has_all(ts, "const x = __xar_m.x;", "const y = __xar_m.y;");
                let py_txt = xar_st_m_chk(py, _has("case A(x, y) | B(y, x):", "case [a, b, *rest]:"), _no("*["));
                let ok = if al_truthy(&(py_ok)) {
                    if al_truthy(&(js_ok)) {
                        if al_truthy(&(py_run)) {
                            if al_truthy(&(js_run)) {
                                (if al_truthy(&(rs_ok)) { (if al_truthy(&(ts_ok)) { py_txt } else { None }) } else { None })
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
                xar_st_report("r4-10-match-or-cons-rust", ok, if al_truthy(&(ok)) {
                    concat("or-pattern bindings (py/js/ts/rust + guarded + expr), flattened cons patterns, Rust non-ADT fallback ok", xar_live_skip_note(py_det, js_det))
                } else {
                    concat(xar_st_m_okstrs("py_ok"(py_ok, py_err), "js_ok"(js_ok, js_err)), " py_run=", py_det, " js_run=", js_det, xar_st_m_flags("rs"(rs_ok), "ts"(ts_ok), "py_txt"(py_txt)))
                })
            }
        ))
    }
}

/// Tests whether rendering a parsed program in `lang` fails closed (raises) instead of producing output.
// !caps: !try
pub fn xar_st_render_raises_p(forms: Val, lang: Val) -> Val {
    let r = xa_try(
        (|| {
            let out = xar_st_m_r(forms, lang, None);
            out
        })
    );
    (!(al_eq(al_at(r, 0), sym("ok"))))
}

/// Tests whether rendering fails closed for every language in a list.
// !caps: !try
pub fn xar_st_render_raises_all_p(forms: Val, langs: Val) -> Val {
    if langs.is_none() {
        true
    } else if al_truthy(&(xar_st_render_raises_p(forms, head(langs)))) {
        xar_st_render_raises_all_p(forms, tail(langs))
    } else {
        None
    }
}

/// Neon-audit #5: nested `else` binds and a top-level `else` head stays the catch-all (live py/node values match the
/// compiler); asymmetric or-patterns and binding ors a target cannot express faithfully fail closed.
// !caps: (!io !fs !exec !try)
pub fn xar_st_else_or_patterns(td: Val) -> Val {
    let src = concat("(data Wrapper (WrapElse (item any)))\n", "(data Pair2 (P2 (a any) (b any)))\n", "(def f ()\n", "  (let ((else 1))\n", "    (list (match (WrapElse 99) ((WrapElse else) else))\n", "          (match (P2 3 4) ((P2 _ else) else))\n", "          (match 7 (else else))\n", "          (match (P2 5 6) ((or (P2 else 0) (P2 else 6)) else) (_ 0))\n", "          (match (WrapElse 8) ((WrapElse else) :when (> else 5) else) (_ 0)))))\n", "(def g (a b) (match (P2 a b) ((or (P2 x _) (P2 _ x)) :when (>= x 1) x) (_ 0)))\n");
    let nogo_src = concat("(data Wrapper (WrapElse (item any)))\n", "(def f () (let ((else 1)) (list (match (WrapElse 99) ((WrapElse else) else)) (match 7 (else else)))))\n");
    let asym_src = "(data Color Red Blue)\n(def f () (let ((else 1)) (match (Blue) ((or Red else) else))))\n";
    let pres = xar_parse_lisp(src);
    let gres = xar_parse_lisp(nogo_src);
    let ares = xar_parse_lisp(asym_src);
    if (head(pres).is_none() || head(gres).is_none() || head(ares).is_none()) {
        xar_st_report("else-or-pattern-semantics", None, "self-test source parse error")
    } else {
        let forms = tail(pres);
        let gforms = tail(gres);
        let aforms = tail(ares);
        xar_st_m_render(forms, py("py")(js("js")), xar_st_m_render(gforms, rs("rust")(er("erl"), go("go")), xar_with_py_js_check(
            td,
            "elsepat",
            py,
            js,
            py_ok,
            py_err,
            js_ok,
            js_err,
            {
                let pyb = xar_which_cached("python3", td);
                let nodeb = xar_which_cached("node", td);
                let py_want = "[99, 4, 1, 5, 8] 0 3 0";
                let js_want = "99,4,1,5,8 0 3 0";
                let (py_run, py_det) = xar_exec_expect("python3", pyb, vec![pyb, "-"], concat(py, "\nprint(f(), g(0, 5), g(3, 0), g(0, 0))\n"), py_want, "else-pattern python execution", concat(td, "/x"));
                let (js_run, js_det) = xar_exec_expect("node", nodeb, vec![nodeb, "-"], concat(js, "\nconsole.log([f().map(String).join(\",\"), g(0n, 5n), g(3n, 0n), g(0n, 0n)].map(String).join(\" \"));\n"), js_want, "else-pattern node execution", concat(td, "/x"));
                let rs_ok = (!(al_truthy(&(xar_str_contains_p(rs, "WrapElse(_)")))));
                let er_ok = (!(al_truthy(&(xar_str_contains_p(er, "{wrapelse, _} -> Else")))));
                let go_ok = xar_has_all(go, "if __xar_v, ok := __xar_m.(", "else__2 := __xar_v.Item", "return else__2");
                let rej_asym = xar_st_render_raises_all_p(aforms, vec!["py", "js", "ts", "rust", "go", "erl"]);
                let rej_guard = xar_st_render_raises_all_p(forms, vec!["rust", "erl"]);
                let ok = if al_truthy(&(py_ok)) {
                    if al_truthy(&(js_ok)) {
                        if al_truthy(&(py_run)) {
                            if al_truthy(&(js_run)) {
                                if al_truthy(&(rs_ok)) {
                                    if al_truthy(&(er_ok)) {
                                        if al_truthy(&(go_ok)) {
                                            (if al_truthy(&(rej_asym)) { rej_guard } else { None })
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
                xar_st_report("else-or-pattern-semantics", ok, if al_truthy(&(ok)) {
                    concat("nested else binds and top-level else stays the catch-all (py/js live, rust/erl/go text); asymmetric or and unfaithful guarded rust/erl binding ors fail closed", xar_live_skip_note(py_det, js_det))
                } else {
                    concat(xar_st_m_okstrs("py_ok"(py_ok, py_err), "js_ok"(js_ok, js_err)), " py_run=", py_det, " js_run=", js_det, xar_st_m_flags("rs"(rs_ok), "erl"(er_ok), "go"(go_ok), "rej_asym"(rej_asym), "rej_guard"(rej_guard)))
                })
            }
        )))
    }
}

/// R4-11: live py + node execution parity for nil/bool predicates, al_eq/al_equal/al_div/al_int, 0-ary (+)/(*), fxshl/fxshr & 63.
// !caps: (!io !fs !exec)
pub fn xar_st_r4_11_sem(td: Val) -> Val {
    let src = concat("(def f ()\n", "  (list (eq t 1) (equal 1 1.0)\n", "        (null (= 1 2)) (eq (= 1 2) nil) (eq (= 1 2) 0)\n", "        (/ 5.0 2.0) (/ -5.0 2.0) (/ -7 2)\n", "        (fxshl 1 64) (fxshl 1 -1) (fxshr -8 64) (fxshr 8 -1)\n", "        (+ (+) 1) (* (*) 5)\n", "        (not t) (not nil)\n", "        (int \"12abc\") (int \"abc\") (int -3.7)\n", "        (equal (list 1 2) (list 1.0 2.0)) (equal (list (= 1 2)) (list nil))\n", "        (case (= 1 2) ((nil) 1) (0 3) (else 9))\n", "        (case (= 1 1) (1 10) (else 20))\n", "        (case 1.0 (1 10) (else 30))))\n", "(def cstmt (x) (case x ((nil) 1) (0 3) (1 10) (else 9)))\n");
    let pres = xar_parse_lisp(src);
    if head(pres).is_none() {
        xar_st_report("r4-11-sem-parity", None, tail(pres))
    } else {
        let forms = tail(pres);
        xar_st_m_render(forms, py("py")(js("js"), ts("ts")), xar_with_py_js_check(
            td,
            "r411",
            py,
            js,
            py_ok,
            py_err,
            js_ok,
            js_err,
            {
                let pyb = xar_which_cached("python3", td);
                let nodeb = xar_which_cached("node", td);
                let py_want = "[None, None, True, True, None, 2.5, -2.5, -4, 1, 0, -8, 0, 1, 5, None, True, 12, 0, -3, None, True, 1, 20, 30] [1, 3, 9, 9]";
                let js_want = "null,null,true,true,null,2.5,-2.5,-4,1,0,-8,0,1,5,null,true,12,0,-3,null,true,1,20,30 1,3,9,9";
                let (py_run, py_det) = xar_exec_expect("python3", pyb, vec![pyb, "-"], concat(py, "\nprint(f(), [cstmt(None), cstmt(0), cstmt(True), cstmt(1.0)])\n"), py_want, "r4-11 python execution", concat(td, "/x"));
                let (js_run, js_det) = xar_exec_expect("node", nodeb, vec![nodeb, "-"], concat(js, "\nconsole.log(f().map(String).join(\",\"), [cstmt(null), cstmt(0n), cstmt(true), cstmt(1.0)].map(String).join(\",\"));\n"), js_want, "r4-11 node execution", concat(td, "/x"));
                let ts_ok = xar_has_all(ts, "0n", "1n", "al_bool", "al_eq", "al_equal", "& 63n");
                let ok = if al_truthy(&(py_ok)) {
                    if al_truthy(&(js_ok)) {
                        (if al_truthy(&(py_run)) { (if al_truthy(&(js_run)) { ts_ok } else { None }) } else { None })
                    } else {
                        None
                    }
                } else {
                    None
                };
                xar_st_report("r4-11-sem-parity", ok, if al_truthy(&(ok)) {
                    concat("py/js/ts nil/bool predicates, al_eq/al_equal/al_div/al_int, 0-ary (+)/(*), fxshl/fxshr & 63 match Alien", xar_live_skip_note(py_det, js_det))
                } else {
                    concat(xar_st_m_okstrs("py_ok"(py_ok, py_err), "js_ok"(js_ok, js_err)), " py=", py_det, " js=", js_det, " ts=", xar_st_m_tf(ts_ok))
                })
            }
        ))
    }
}

/// Rev-FixR5R4Tools H5, M1, M3, M4, L1, L2: live Python + Node parity for numeric match patterns,
/// dict-key al_equal, shadowed-builtin expr-mode :when guards, IEEE 754 f64 div-by-zero, *rest -> None, and strict `=`.
// !caps: (!io !fs !exec)
pub fn xar_st_rev_parity(td: Val) -> Val {
    let src = concat("(data E (A (x any) (y any)) (B (y any) (x any)))\n", "(def mnum (x) (match x (1 'one) (0 'zero) (1.0 'fone) ('1 'qone) (_ 'other)))\n", "(def mcons (xs)\n", "  (match xs\n", "    ((cons a (cons b rest)) :when (null rest) (list 'two a b))\n", "    ((cons a (cons b rest)) (list a b rest))\n", "    (nil 'empty)\n", "    (_ 'other)))\n", "(def mcons-tail (xs) (match xs ((cons a rest) (list a (null rest) rest)) (_ 'other)))\n", "(def mguard-shadow (e)\n", "  (+ 10 (match e\n", "          ((or (A not _) (B _ not)) :when (not 1) 5)\n", "          (_ 0))))\n", "(def sem-extra ()\n", "  (list\n", "    (mnum t) (mnum 1.0) (mnum 1) (mnum nil) (mnum 0)\n", "    (equal (map 1 10) (map t 10))\n", "    (equal (map 1 10) (map 1.0 10))\n", "    (equal (map 1 10) (map 1 10))\n", "    (mguard-shadow (A (lambda (z) 0) 99))\n", "    (mguard-shadow (B 99 (lambda (z) 0)))\n", "    (mguard-shadow (A (lambda (z) nil) 99))\n", "    (= 1 1.0) (= t 1) (= 1 1) (= 1.5 1.5)\n", "    (if (= 1 1.0) 1 0) (if (= t 1) 1 0)\n", "    (/ 1.0 0.0) (/ -1.0 0.0) (/ 1.0 -0.0) (/ -1.0 -0.0) (f64= (/ 0.0 0.0) (/ 0.0 0.0))))\n");
    let pres = xar_parse_lisp(src);
    if head(pres).is_none() {
        xar_st_report("rev-h5-m1-m3-m4-l1-l2", None, tail(pres))
    } else {
        let forms = tail(pres);
        xar_st_m_render(forms, py("py")(js("js")), xar_with_py_js_check(
            td,
            "revp",
            py,
            js,
            py_ok,
            py_err,
            js_ok,
            js_err,
            {
                let pyb = xar_which_cached("python3", td);
                let nodeb = xar_which_cached("node", td);
                let py_want = "[other, fone, one, other, zero, None, None, True, 15, 15, 10, None, None, True, True, 0, 0, inf, -inf, -inf, inf, None] [two, 1, 2] [1, 2, [3]] [9, True, None]";
                let js_want = "Symbol(other),Symbol(fone),Symbol(one),Symbol(other),Symbol(zero),null,null,true,15,15,10,null,null,true,true,0,0,Infinity,-Infinity,-Infinity,Infinity,null";
                let (py_run, py_det) = xar_exec_expect("python3", pyb, vec![pyb, "-"], concat(py, "\nprint(sem_extra(), mcons([1, 2]), mcons([1, 2, 3]), mcons_tail([9]))\n"), py_want, "rev-parity python execution", concat(td, "/x"));
                let (js_run, js_det) = xar_exec_expect("node", nodeb, vec![nodeb, "-"], concat(js, "\nconsole.log(semExtra().map(String).join(\",\"));\n"), js_want, "rev-parity node execution", concat(td, "/x"));
                let py_txt = xar_st_m_chk(py, _has("al_num_eq(", "rest = rest or None"), _no("case 1:"));
                let ok = if al_truthy(&(py_ok)) {
                    if al_truthy(&(js_ok)) {
                        (if al_truthy(&(py_run)) { (if al_truthy(&(js_run)) { py_txt } else { None }) } else { None })
                    } else {
                        None
                    }
                } else {
                    None
                };
                xar_st_report("rev-h5-m1-m3-m4-l1-l2", ok, if al_truthy(&(ok)) {
                    concat("H5 numeric match, M1 dict-key al_equal, M3 shadowed expr guard, M4 IEEE f64/0, L1 *rest->None, L2 strict = ok", xar_live_skip_note(py_det, js_det))
                } else {
                    concat(xar_st_m_okstrs("py_ok"(py_ok, py_err), "js_ok"(js_ok, js_err)), " py=", py_det, " js=", js_det, " txt=", xar_st_m_tf(py_txt))
                })
            }
        ))
    }
}

/// Sol-5: compact mode must track quasiquote/unquote nesting depth and decode pipe-escaped binders like |cat|.
// !caps: !io
pub fn xar_st_sol_5_compact() -> Val {
    let src = concat("(def q () `(defun foo () (string-append \"a\" \"b\")))\n", "(def q2 (x) `(defun foo () ,(string-append x \"b\") `(inner ,(string-append \"c\" \"d\") ,,(string-append x \"e\"))))\n", "(def q3 () (quasiquote (defun bar () (string-append \"x\" \"y\"))))\n", "(def s (|cat|) (string-append \"a\" \"b\"))\n", "(def s2 () (let ((|\\c\\aT| (lambda (a b) 77))) (string-append \"a\" \"b\")))\n", "(def s3 () (let ((|CAT| (lambda (a b) 77))) (string-append \"a\" \"b\")))\n", "(def ok-act () (string-append \"a\" \"b\"))\n");
    xar_with_parsed(
        "sol-5-compact-qq-bar",
        forms,
        src,
        xar_st_m_render_src(src, forms, out_src(_cmp_src)(out_ast(_cmp)), {
            let src_ok = xar_st_m_chk(out_src, _has(
                "`(defun foo () (string-append \"a\" \"b\"))",
                ",(cat x \"b\")",
                "`(inner ,(string-append \"c\" \"d\") ,,(cat x \"e\"))",
                "(quasiquote (defun bar () (string-append \"x\" \"y\")))",
                "(def s (|cat|) (string-append \"a\" \"b\"))",
                "(let ((|\\c\\aT| (lambda (a b) 77))) (string-append \"a\" \"b\"))",
                "(let ((|CAT| (lambda (a b) 77))) (string-append \"a\" \"b\"))",
                "(def ok-act () (cat \"a\" \"b\"))"
            ), _no("`(def foo"));
            let ast_ok = xar_st_m_chk(out_ast, _has(
                "(quasiquote (defun foo nil (string-append \"a\" \"b\")))",
                "(unquote (cat x \"b\"))",
                "(unquote (string-append \"c\" \"d\"))",
                "(unquote (cat x \"e\"))",
                "(def s (cat) (string-append \"a\" \"b\"))",
                "(let ((cat (lambda (a b) 77))) (string-append \"a\" \"b\"))",
                "(def ok-act ()\n  (cat \"a\" \"b\"))"
            ), _no("(quasiquote (def foo"));
            let ok = (if al_truthy(&(src_ok)) { ast_ok } else { None });
            xar_st_report("sol-5-compact-qq-bar", ok, if al_truthy(&(ok)) {
                "compact source & AST rewriters preserve quasiquote depth and decode |cat|/|\\c\\aT|/|CAT| binders"
            } else {
                concat("src_ok=", xar_st_m_tf(src_ok), " ast_ok=", xar_st_m_tf(ast_ok), "\nSRC:\n", out_src, "\nAST:\n", out_ast)
            })
        })
    )
}

/// Regression helper for Wave 2 adversarial findings (H1-H3, M4-M8): nested-module Erlang types,
/// colliding type params with Python `compile()`, `_`/arity-mismatch/built-in Erlang types, `!a` unique params, multiline `(fn () R)`, and Rust `Box<dyn Fn>`.
// !caps: (!io !fs !exec)
pub fn xar_st_wave2_edge_checks(td: Val) -> Val {
    let src = concat("(struct (ColBox a-b a_b) (x a-b) (y a_b))\n", "(type (ColAlias a-b a_b) (pair a-b a_b))\n", "(def (collide a-b a_b) ((x a-b) (y a_b)) -> (pair a-b a_b) (cons x y))\n", "(def (take-uniq a) ((x !a)) -> !a x)\n", "(def higher ((f (fn ((fn (i64) i64)) i64))) -> i64 (f (lambda (n) n)))\n", "(type LongThunk (fn () (map str (map str (map str (map str (pair i64 str)))))))\n", "(module Outer (module Inner (type DeepAlias i64)))\n", "(type (UnderTp _) i64)\n", "(type (UnderUse _) _)\n", "(type (ExtraList a b) (list a b))\n", "(type (ExtraPair a b c) (pair a b c))\n", "(type (ExtraStruct a b) (struct a b))\n", "(type (BadHead a) ((i64 a) i64))\n", "(type (ImpFn a b) (fn (a . b) i64))\n", "(module ValOnly (export foo) (def foo ((x i64)) -> i64 x))\n", "(import ValOnly)\n", "(type foo i64)\n", "(type bar foo)\n", "(type node i64)\n", "(type (list a) a)\n");
    let pres = xar_parse_lisp(src);
    if head(pres).is_none() {
        (None, tail(pres))
    } else {
        let forms = tail(pres);
        xar_st_m_render_src(src, forms, py("py")(js("js"), ts("ts"), rs("rust"), go_out(_go), erl_out("erl"), cmp_ast(_cmp)), {
            let pyp = xar_path_join(td, "w2_edge.py");
            let jsp = xar_path_join(td, "w2_edge.js");
            let gp = xar_path_join(td, "w2_edge.go");
            let ep = xar_path_join(td, "alien_mod.erl");
            write_file(pyp, py);
            write_file(jsp, js);
            write_file(gp, go_out);
            write_file(ep, erl_out);
            let (js_ok, js_err) = xar_validate_js(jsp);
            let (go_ok, go_err) = xar_validate_go(gp);
            let (erlc_ok, erlc_err) = xar_validate_erl(ep, td);
            let pyb = xar_which_cached("python3", td);
            let pyc_res = if (pyb == "") {
                {
                    xar_skip("python3", "wave2-edge python compile", concat(td, "/x"));
                    vec![0, "", "SKIPPED"]
                }
            } else {
                sys_exec(
                    vec![pyb, "-c", "import sys; compile(open(sys.argv[1]).read(), sys.argv[1], 'exec')", pyp],
                    ""
                )
            };
            let py_ok = (head(pyc_res) == 0);
            let py_err = nth(2, pyc_res);
            xar_safe_unlink(pyp);
            xar_safe_unlink(jsp);
            xar_safe_unlink(gp);
            xar_safe_unlink(ep);
            xar_safe_unlink(xar_path_join(td, "alien_mod.beam"));
            let h2_ok = if al_truthy(&(xar_has_all(
                    py,
                    "AB = TypeVar(\"AB\")",
                    "AB2 = TypeVar(\"AB2\")",
                    "class ColBox(Generic[AB, AB2]):",
                    "type ColAlias[AB, AB2] = tuple[AB, AB2]",
                    "def collide[AB, AB2](x: AB, y: AB2) -> tuple[AB, AB2]:"
                ))) {
                if al_truthy(&(xar_has_all(
                        ts,
                        "export type ColAlias<AB, AB2> = [AB, AB2];",
                        "export function collide<AB, AB2>(x: AB, y: AB2): [AB, AB2]"
                    ))) {
                    if al_truthy(&(xar_has_all(
                            rs,
                            "pub type ColAlias<AB, AB2> = (AB, AB2);",
                            "pub fn collide<AB, AB2>(x: AB, y: AB2) -> (AB, AB2)"
                        ))) {
                        xar_has_all(
                            go_out,
                            "type ColAlias[AB any, AB2 any] = struct{ Head AB; Tail AB2 }",
                            "func collide[AB any, AB2 any](x AB, y AB2) struct{ Head AB; Tail AB2 }"
                        )
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            };
            let m4_ok = if al_truthy(&(xar_str_contains_p(py, "def take_uniq[A](x: A) -> A:"))) {
                if al_truthy(&(xar_str_contains_p(js, "@template A @param {A} x @unique x: !a, -> !a @returns {A}"))) {
                    if al_truthy(&(xar_str_contains_p(ts, "export function takeUniq<A>(x: A): A"))) {
                        if al_truthy(&(xar_str_contains_p(rs, "pub fn take_uniq<A>(x: A) -> A"))) {
                            if al_truthy(&(xar_str_contains_p(go_out, "func takeUniq[A any](x A) A"))) {
                                xar_str_contains_p(erl_out, "-spec take_uniq(A) -> A.")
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
            let m6_ok = xar_st_m_chk(cmp_ast, _has("(fn ()"), _no("(fn nil"));
            let m8_ok = xar_str_contains_p(rs, "pub fn higher(f: impl Fn(Box<dyn Fn(i64) -> i64>) -> i64) -> i64");
            let erl_ok = if al_truthy(&(erlc_ok)) {
                if (!(al_truthy(&(xar_str_contains_p(erlc_err, "local redefinition of built-in type"))))) {
                    xar_st_m_chk(erl_out, _has(
                        "inner__deepalias/0",
                        "-type inner__deepalias() :: integer().",
                        "-type undertp(_V) :: integer().",
                        "-type underuse(_V) :: _V.",
                        "-type extralist(A, _B) :: list(A).",
                        "-type extrapair(A, B, _C) :: {A, B}.",
                        "-type extrastruct(_A, _B) :: any().",
                        "-type badhead(_A) :: any().",
                        "-type impfn(_A, _B) :: fun(() -> integer()).",
                        "-type foo() :: integer().",
                        "-type bar() :: foo().",
                        "%% -type node() :: integer().",
                        "%% -type list(A) :: A."
                    ), _no("valonly__foo()", "node/0", "list/1"))
                } else {
                    None
                }
            } else {
                None
            };
            let ok = if al_truthy(&(py_ok)) {
                if al_truthy(&(js_ok)) {
                    if al_truthy(&(go_ok)) {
                        if al_truthy(&(erl_ok)) {
                            if al_truthy(&(h2_ok)) {
                                (if al_truthy(&(m4_ok)) { (if al_truthy(&(m6_ok)) { m8_ok } else { None }) } else { None })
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
            (ok, if al_truthy(&(ok)) {
                ""
            } else {
                concat("edge[py=", xar_okstr(py_ok, py_err), " js=", xar_okstr(js_ok, js_err), " go=", xar_okstr(go_ok, go_err), " erlc=", xar_okstr(erlc_ok, erlc_err), xar_st_m_flags("h2"(h2_ok), "m4"(m4_ok), "m6"(m6_ok), "m8"(m8_ok), "erl"(erl_ok)), "]")
            })
        })
    }
}

