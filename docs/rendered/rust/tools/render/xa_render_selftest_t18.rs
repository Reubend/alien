// [Alien pure view (rust) | 54 fns, 0 structs | 27 effectful]
// effects: sys-exec=14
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
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Render Alien source inside `xa-try`, returning `(values ok output-or-error)`.
// local
// !caps: !try
fn xar_t18_st_try_render(src: String, lang: String) -> Val {
    let pres = xar_parse_lisp(src);
    if head(pres).is_none() {
        (None, tail(pres))
    } else {
        let forms = tail(pres);
        let tr = xa_try(
            (|| {
                if (lang == "compact-src") {
                    xar_st_m_rcmp_src(src, forms, HashMap::new())
                } else if (lang == "compact-ast") {
                    xar_st_m_rcmp(forms, "", HashMap::new())
                } else {
                    xar_st_m_rs(src, forms, lang, None)
                }
            })
        );
        if (vecp(tr) && al_eq(al_at(tr, 0), sym("ok"))) {
            (true, (al_at(tr, 1)).to_string())
        } else {
            (None, (if vecp(tr) { al_at(tr, 1) } else { tr }).to_string())
        }
    }
}

/// Confirm rendered output is non-empty and leaks zero internal Wave-T18 or Wave-T15 markers.
// local
fn xar_t18_st_no_markers_p(out: String) -> bool {
    if (out.len() > 0) {
        xar_st_m_has_none(
            out,
            "__xar_t18_kind",
            "__xar_t18_as",
            "__xar_t18_sym_kind",
            "__xar_t18_sym_as",
            "__xar_t18_map_has",
            "__xar_t18_map_get",
            "__xar_t18_map_size",
            "__xar_t18_failure",
            "__xar_t18_nominal",
            "__xar_t18_field",
            "__xar_t18_nonnil",
            "__xar_t18_equal",
            "__xar_t18_exact",
            "__xar_t18_rs_some",
            "__xar_t15_call",
            "__xar_t15_generic"
        )
    } else {
        None
    }
}

/// Verify a fail-closed diagnostic uses the exact Section 10.2 unsupported-construct format for `lang`.
// local
fn xar_t18_st_unsupported_p(msg: String, lang: String) -> bool {
    if al_truthy(&(xar_str_contains_p(msg, "render: "))) {
        xar_str_contains_p(msg, concat(" is not supported in ", lang))
    } else {
        None
    }
}

/// Probe whether the resolved `python3` binary is Python 3.12+ (supporting PEP 695 `type X = ...`).
// local
// !caps: !exec
fn xar_t18_st_py312_p(pyb: String) -> bool {
    if (pyb == "") {
        None
    } else {
        let r = sys_exec(vec![pyb, "-c", "import sys; sys.exit(0 if sys.version_info >= (3, 12) else 1)"], "");
        (head(r) == 0)
    }
}

/// Rewrite top-level PEP 695 `type Name = ...` lines to `Name = ...` for Python < 3.12 live execution.
// local
fn xar_t18_st_py_compat_loop(s: String, i: i64, n: i64, acc: Val) -> String {
    if (i >= n) {
        bytes_concat(reverse(acc))
    } else {
        let nl = string_find(s, "\n", i);
        let end = (if (nl < 0) { n } else { al_wrap((nl + 1)) });
        let ln = (&s[i..end] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        let ln2 = if ((ln.len() > 5) &&
                al_truthy(&(string_eq_at(ln, 0, "type "))) &&
                (string_find(ln, " = ", 5) >= 0)) {
            (&ln[5..ln.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            ln
        };
        xar_t18_st_py_compat_loop(s, end, n, cons(ln2, acc))
    }
}

/// Adapt rendered Python for live execution on Python < 3.12 while keeping Python 3.12+ input unmodified.
// local
fn xar_t18_st_py_compat(py: String, is312: bool) -> String {
    if al_truthy(&(is312)) {
        py
    } else {
        xar_t18_st_py_compat_loop(py, 0, py.len(), None)
    }
}

/// Prefer `/usr/bin/python3` when executable to avoid wrapper overhead, else fall back to cached `python3`.
// local
// !caps: (!fs !exec)
fn xar_t18_st_py_bin(td: Val) -> String {
    if al_truthy(&(xar_exec_file_p("/usr/bin/python3"))) {
        "/usr/bin/python3"
    } else {
        xar_which_cached("python3", td)
    }
}

/// Syntax-check and execute rendered Python with `tail`, adapting PEP 695 aliases only on Python < 3.12.
// local
// !caps: (!io !fs !exec)
fn xar_t18_st_run_py(td: Val, label: String, py: String, tail_2: String, want: String, is312: bool) -> bool {
    let pyb = xar_t18_st_py_bin(td);
    if (pyb == "") {
        xar_skip("python3", label, concat(td, "/x"));
        true
    } else {
        let code = xar_t18_st_py_compat(py, is312);
        let r = sys_exec(vec![pyb, "-"], concat(code, "\n", tail_2, "\n"));
        let got = xar_trim(head(tail(r)));
        if ((head(r) == 0) && (got == want)) {
            true
        } else {
            print(concat("  ", label, " py: rc=", head(r).to_string(), " got=", got, " want=", want, " err=", xar_trim(nth(2, r))));
            None
        }
    }
}

/// Compile and execute the typed Swift view, or report the underlying tool is absent.
// local
// !caps: (!io !fs !exec)
fn xar_t18_st_check_swift(td: Val, stem: String, code: String) -> bool {
    let swb = xar_which_cached("swiftc", td);
    if (swb == "") {
        xar_skip("swiftc", concat(stem, " swift build+run"), concat(td, "/x"));
        true
    } else {
        let p = xar_path_join(td, concat(stem, ".swift"));
        let bin = xar_path_join(td, stem);
        let tail_2 = concat("\nprint([classify(1), classify(2), opt(nil), opt(3), ", "closed([\":a\": 7]), closed([\":a\": 7, \":b\": 8]), closed([\":b\": 8])].map { String($0) }.joined(separator: \"|\"))\n");
        let _w = write_file(p, concat(code, tail_2));
        let r = sys_exec(vec![swb, p, "-o", bin], "");
        let run = (if (head(r) == 0) { sys_exec(vec![bin], "") } else { r });
        xar_safe_unlink(p);
        xar_safe_unlink(bin);
        ((head(run) == 0) && (xar_trim(head(tail(run))) == "7|8|0|3|1|1|0"))
    }
}

/// Compile and execute the typed Kotlin view, checking both the compiler and Java launcher.
// local
// !caps: (!io !fs !exec)
fn xar_t18_st_check_kotlin(td: Val, stem: String, code: String) -> bool {
    let ktb = xar_which_cached("kotlinc", td);
    let java = xar_which_cached("java", td);
    if (ktb == "") {
        xar_skip("kotlinc", concat(stem, " kotlin build+run"), concat(td, "/x"));
        true
    } else if (java == "") {
        xar_skip("java", concat(stem, " kotlin build+run"), concat(td, "/x"));
        true
    } else {
        let p = xar_path_join(td, concat(stem, ".kt"));
        let jar = xar_path_join(td, concat(stem, ".jar"));
        let tail_2 = concat("\nfun main() { println(listOf(classify(1L), classify(2L), opt(null), opt(3L), ", "closed(mapOf(\":a\" to 7L)), closed(mapOf(\":a\" to 7L, \":b\" to 8L)), ", "closed(mapOf(\":b\" to 8L))).joinToString(\"|\")) }\n");
        let _w = write_file(p, concat(code, tail_2));
        let r = sys_exec(vec![ktb, p, "-include-runtime", "-d", jar], "");
        let run = (if (head(r) == 0) { sys_exec(vec![java, "-jar", jar], "") } else { r });
        xar_safe_unlink(p);
        xar_safe_unlink(jar);
        ((head(run) == 0) && (xar_trim(head(tail(run))) == "7|8|0|3|1|1|0"))
    }
}

/// Build, vet, and execute a rendered Go view with a `main` driver in an offline temporary Go module.
// local
// !caps: (!io !fs !exec)
fn xar_t18_st_run_go(td: Val, tag: String, go_src: String, driver_body: String, want: String) -> bool {
    let gob = xar_which_cached("go", concat(td, "/x"));
    if (gob == "") {
        xar_skip("go", concat(tag, " go build+run"), concat(td, "/x"));
        true
    } else {
        let dir = xar_path_join(td, concat(tag, "_go"));
        let _mk = sys_mkdir(dir);
        let pkg_line = "package alien\n";
        let pos = string_find(go_src, pkg_line, 0);
        let view = if (pos >= 0) {
            concat((&go_src[0..pos] /* approximate: byte-string sub, panics off a UTF-8 boundary */), "package main\n", (&go_src[al_wrap((pos + pkg_line.len()))..go_src.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
        } else {
            go_src
        };
        let drv = concat("package main\nimport \"fmt\"\nfunc main() {\n", driver_body, "\n}\n");
        let _m = write_file(xar_path_join(dir, "go.mod"), concat("module ", tag, "\n\ngo 1.21\n"));
        let _v = write_file(xar_path_join(dir, "view.go"), view);
        let _d = write_file(xar_path_join(dir, "driver_main.go"), drv);
        let sh = "cd \"$2\" && export GOFLAGS=-mod=mod GOTOOLCHAIN=local GOPROXY=off && \"$1\" vet ./... && \"$1\" build -o run_bin ./... && ./run_bin";
        let r = sys_exec(vec!["/bin/sh", "-c", sh, "_", gob, dir], "");
        sys_exec(vec!["/bin/rm", "-rf", "--", dir], "");
        if ((head(r) == 0) && (xar_trim(head(tail(r))) == want)) {
            true
        } else {
            print(concat("  ", tag, " go: rc=", head(r).to_string(), " out=", xar_trim(head(tail(r))), " err=", xar_trim(nth(2, r))));
            None
        }
    }
}

/// Compile and execute a rendered Rust program with optional prelude and `main` tail under `rustc`.
// local
// !caps: (!io !fs !exec)
fn xar_t18_st_run_rust(td: Val, stem: String, hdr: String, rs: String, tail_2: String, want: String) -> bool {
    let rc = xar_which_cached("rustc", td);
    if (rc == "") {
        xar_skip("rustc", concat(stem, " rust run"), concat(td, "/x"));
        true
    } else {
        let src = xar_path_join(td, concat(stem, ".rs"));
        let exe = xar_path_join(td, concat(stem, "_bin"));
        let full = concat((if (hdr.len() > 0) { concat(hdr, "\n") } else { "" }), rs, "\n", tail_2, "\n");
        let _w = write_file(src, full);
        let cr = sys_exec(vec![rc, "--edition=2021", "-o", exe, src], "");
        xar_safe_unlink(src);
        if (!(head(cr) == 0)) {
            print(concat("  ", stem, " rustc: ", xar_trim(nth(2, cr))));
            None
        } else {
            let rr = sys_exec(vec![exe], "");
            xar_safe_unlink(exe);
            if ((head(rr) == 0) && (xar_trim(head(tail(rr))) == want)) {
                true
            } else {
                print(concat("  ", stem, " rust run: rc=", head(rr).to_string(), " out=", xar_trim(head(tail(rr))), " err=", xar_trim(nth(2, rr))));
                None
            }
        }
    }
}

/// Verbatim Contract Section 7 worked examples fixture (`route`, `describe`, `f`, `g`, `h`).
// local
fn xar_t18_st_sec7_src() -> String {
    concat("(type Req (record (:method str) (:path str) (:timeout :opt i64)))\n", "(def route ((q Req)) -> i64\n", "  (match q\n", "    ((record (:method \"GET\") (:path p) (:timeout :opt tmo 5000)) (+ (len p) tmo))\n", "    ((record (:method m) (:path _) (:timeout :opt _)) (len m))))\n", "(def describe (v)\n", "  (match v\n", "    (nil 0)\n", "    ((: n i64) n)\n", "    ((: s str) (len s))\n", "    ((record (:path p) &open) (len p))))\n", "(def f (v) (match v ((record (:a x)) x) (_ 'no)))\n", "(def g (v) (if-match (record (:a (: x i64)) &open) v (* x 2) -1))\n", "(def h (a b) (if-some ((x a) (y (+ x b))) (list x y) 'none))\n")
}

/// Reduced Erlang Section 7 fixture omitting only `(: s str)` (which BEAM erases with integer lists).
// local
fn xar_t18_st_sec7_erl_src() -> String {
    concat("(type Req (record (:method str) (:path str) (:timeout :opt i64)))\n", "(def route ((q Req)) -> i64\n", "  (match q\n", "    ((record (:method \"GET\") (:path p) (:timeout :opt tmo 5000)) (+ (len p) tmo))\n", "    ((record (:method m) (:path _) (:timeout :opt _)) (len m))))\n", "(def describe (v)\n", "  (match v\n", "    (nil 0)\n", "    ((: n i64) n)\n", "    ((record (:path p) &open) (len p))))\n", "(def f (v) (match v ((record (:a x)) x) (_ 'no)))\n", "(def g (v) (if-match (record (:a (: x i64)) &open) v (* x 2) -1))\n", "(def h (a b) (if-some ((x a) (y (+ x b))) (list x y) 'none))\n")
}

/// Python driver exercising all 17 Contract Section 7 assertions including Match failure and BigInt rejection.
// local
fn xar_t18_st_sec7_py_drv() -> String {
    concat("def _mf(fn):\n", "    try:\n", "        fn()\n", "        return 'noerr'\n", "    except Exception as e:\n", "        return 'mf' if 'Match failure' in str(e) else 'other:' + str(e)\n", "out = [\n", "    str(route({sym(':method'): 'GET', sym(':path'): '/ab'})),\n", "    str(route({sym(':method'): 'GET', sym(':path'): '/ab', sym(':timeout'): 7})),\n", "    str(route({sym(':method'): 'POST', sym(':path'): '/'})),\n", "    str(describe(None)), str(describe(7)), str(describe('abc')),\n", "    str(describe({sym(':path'): 'xy', sym(':z'): 1})),\n", "    _mf(lambda: describe(sym('q'))),\n", "    _mf(lambda: describe(1152921504606846976 * 4)),\n", "    str(f({sym(':a'): 1})), str(f({sym(':a'): 1, sym(':b'): 2}) == sym('no')),\n", "    str(f({sym(':a'): None}) is None), str(f({}) == sym('no')),\n", "    str(g({sym(':a'): 4, sym(':q'): 0})), str(g({sym(':a'): 's'})),\n", "    str(h(1, 2)), str(h(None, 2) == sym('none')),\n", "]\n", "print('|'.join(out))\n")
}

/// JavaScript/TypeScript driver exercising all 17 Contract Section 7 assertions.
// local
fn xar_t18_st_sec7_js_drv(is_ts: bool) -> String {
    let ta = (if al_truthy(&(is_ts)) { ": () => unknown" } else { "" });
    let tr = (if al_truthy(&(is_ts)) { ": string" } else { "" });
    let ea = (if al_truthy(&(is_ts)) { ": any" } else { "" });
    let ma = (if al_truthy(&(is_ts)) { "<any, any>" } else { "" });
    concat("function _mf(fn", ta, ")", tr, " {\n", "  try { fn(); return 'noerr'; }\n", "  catch (e", ea, ") { return String(e && e.message || e).includes('Match failure') ? 'mf' : 'other'; }\n", "}\n", "const out = [\n", "  String(route(new Map", ma, "([[sym(':method'), 'GET'], [sym(':path'), '/ab']]))),\n", "  String(route(new Map", ma, "([[sym(':method'), 'GET'], [sym(':path'), '/ab'], [sym(':timeout'), 7n]]))),\n", "  String(route(new Map", ma, "([[sym(':method'), 'POST'], [sym(':path'), '/']]))),\n", "  String(describe(null)), String(describe(7n)), String(describe('abc')),\n", "  String(describe(new Map", ma, "([[sym(':path'), 'xy'], [sym(':z'), 1n]]))),\n", "  _mf(() => describe(sym('q'))),\n", "  _mf(() => describe(1152921504606846976n * 4n)),\n", "  String(f(new Map", ma, "([[sym(':a'), 1n]]))),\n", "  String(f(new Map", ma, "([[sym(':a'), 1n], [sym(':b'), 2n]])) === sym('no')),\n", "  String(f(new Map", ma, "([[sym(':a'), null]])) === null),\n", "  String(f(new Map", ma, "()) === sym('no')),\n", "  String(g(new Map", ma, "([[sym(':a'), 4n], [sym(':q'), 0n]]))),\n", "  String(g(new Map", ma, "([[sym(':a'), 's']]))),\n", "  (h(1n, 2n)", (if al_truthy(&(is_ts)) { " as any" } else { "" }), ").map(String).join(','),\n", "  String(h(null, 2n) === sym('none')),\n", "];\n", "console.log(out.join('|'));\n")
}

/// Erlang eval expression checking all 16 reduced Contract Section 7 assertions.
// local
fn xar_t18_st_sec7_erl_expr() -> String {
    concat("begin MF = fun(Fn) -> try Fn(), noerr catch error:match_failure -> mf end end, ", "{alien_mod:route(#{':method' => \"GET\", ':path' => \"/ab\"}), ", "alien_mod:route(#{':method' => \"GET\", ':path' => \"/ab\", ':timeout' => 7}), ", "alien_mod:route(#{':method' => \"POST\", ':path' => \"/\"}), ", "alien_mod:describe(nil), alien_mod:describe(7), ", "alien_mod:describe(#{':path' => \"xy\", ':z' => 1}), ", "MF(fun() -> alien_mod:describe(q) end), ", "MF(fun() -> alien_mod:describe(1152921504606846976 * 4) end), ", "alien_mod:f(#{':a' => 1}), alien_mod:f(#{':a' => 1, ':b' => 2}), ", "alien_mod:f(#{':a' => nil}), alien_mod:f(#{}), ", "alien_mod:g(#{':a' => 4, ':q' => 0}), alien_mod:g(#{':a' => \"s\"}), ", "alien_mod:h(1, 2), alien_mod:h(nil, 2)} end")
}

/// Self-test 1: Contract Section 7 worked examples across Py/JS/TS/Erlang plus Erlang fail-closed str check.
// local
// !caps: (!io !fs !exec !try)
fn xar_t18_st_sec7_dyn(td: Val, is312: bool) -> bool {
    let src = xar_t18_st_sec7_src();
    let esrc = xar_t18_st_sec7_erl_src();
    let py = xar_t15_test_render(src, "py");
    let js = xar_t15_test_render(src, "js");
    let ts = xar_t15_test_render(src, "ts");
    let erl = xar_t15_test_render(esrc, "erl");
    let py_want = "5003|10|4|0|7|3|2|mf|mf|1|True|True|True|8|-1|[1, 3]|True";
    let js_want = "5003|10|4|0|7|3|2|mf|mf|1|true|true|true|8|-1|1,3|true";
    let erl_want = "{5003,10,4,0,7,2,mf,mf,1,no,nil,no,8,-1,[1,3],none}";
    let nom = if al_truthy(&(xar_t18_st_no_markers_p(py))) {
        if al_truthy(&(xar_t18_st_no_markers_p(js))) {
            (if al_truthy(&(xar_t18_st_no_markers_p(ts))) { xar_t18_st_no_markers_p(erl) } else { None })
        } else {
            None
        }
    } else {
        None
    };
    let ok_py = xar_t18_st_run_py(td, "t18-sec7-py", py, xar_t18_st_sec7_py_drv(), py_want, is312);
    let ok_js = xar_st_run_js(td, "t18-sec7-js", js, xar_t18_st_sec7_js_drv(None), js_want);
    let ok_ts = xar_st_run_ts(td, "t18_sec7_ts", ts, xar_t18_st_sec7_js_drv(true), js_want);
    let ok_erl = xar_st_run_erl(td, "t18-sec7-erl", erl, xar_t18_st_sec7_erl_expr(), erl_want);
    let (ef_ok, ef_msg) = xar_t18_st_try_render(src, "erl");
    let (tsc_ok, tsc_err) = xar_t15_test_check_tsc(td, "t18_sec7", ts);
    let erl_fc = if (!al_truthy(&(ef_ok))) {
        xar_str_contains_p(ef_msg, "render: type pattern str is not supported in erl")
    } else {
        None
    };
    let ok = if al_truthy(&(nom)) {
        if al_truthy(&(ok_py)) {
            if al_truthy(&(ok_js)) {
                if al_truthy(&(ok_ts)) {
                    (if al_truthy(&(tsc_ok)) { (if al_truthy(&(ok_erl)) { erl_fc } else { None }) } else { None })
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
    xar_st_report(
        "t18-sec7-dynamic",
        ok,
        if al_truthy(&(ok)) {
            "Contract sec 7 (route/describe/f/g/h) live parity on py/js/ts/erl + erl fail-closed (: s str) ok"
        } else {
            concat(xar_st_m_flags("nom"(nom), "py"(ok_py), "js"(ok_js), "ts"(ok_ts), "erl"(ok_erl), "erl-fc"(erl_fc)), " tsc=", xar_okstr(tsc_ok, tsc_err), (if al_truthy(&(erl_fc)) { "" } else { concat(" erl-msg=", ef_msg) }))
        }
    )
}

/// Shared edge-case fixture avoiding `(: s str)` and PEP 634 ADT match so it executes on `/usr/bin/python3`, js, ts, and erl.
// local
fn xar_t18_st_sem_src() -> String {
    concat("(def phase-order (v)\n", "  (match v\n", "    ((record (:a :opt x (error \"d1\")) (:b 1)) x)\n", "    (_ 42)))\n", "(def nested-phase (v)\n", "  (match v\n", "    ((record (:left (record (:x :opt xv (error \"ld\")))) (:right (record (:ok 1)))) xv)\n", "    (_ 99)))\n", "(def dflt-order (v)\n", "  (match v\n", "    ((record (:a :opt x (error \"first\")) (:b :opt y (error \"second\"))) (list x y))\n", "    (_ 'miss)))\n", "(def dflt-scope (v)\n", "  (let ((x 100))\n", "    (match v\n", "      ((record (:x x) (:y :opt y (+ x 1))) (list x y))\n", "      (_ 'miss))))\n", "(def dflt-guard-trap (v)\n", "  (match v\n", "    ((record (:a :opt x (error \"boom\"))) :when nil x)\n", "    (_ 55)))\n", "(def dflt-once (v bump)\n", "  (match v\n", "    ((record (:a :opt x (funcall bump))) :when (> x 0) (+ x x))\n", "    (_ -1)))\n", "(def nil-cases (v)\n", "  (match v\n", "    ((record (:a nil)) 'req-nil)\n", "    ((record (:a x)) (list 'req-val x))\n", "    ((record (:b :opt nil)) 'opt-nil)\n", "    ((record (:b :opt x)) (list 'opt-val x))\n", "    (_ 'other)))\n", "(def dflt-nil (v)\n", "  (match v\n", "    ((record (:a :opt x 99)) (if (null x) -1 x))\n", "    (_ -2)))\n", "(def strict-bool (v)\n", "  (match v\n", "    ((: b bool) (if b 'bt 'bf))\n", "    ((: n i64) 'int)\n", "    (_ 'other)))\n", "(def strict-bool-rec (v)\n", "  (match v\n", "    ((: r (record (:b bool))) 'ok)\n", "    (_ 'bad)))\n", "(def bool-or-sym (v)\n", "  (match v\n", "    ((: x (or bool sym)) 'bs)\n", "    (_ 'no)))\n", "(def sym-only (v)\n", "  (match v\n", "    ((: s sym) 'sym)\n", "    (nil 'was-nil)\n", "    (_ 'other)))\n", "(def fix61-kind (v)\n", "  (match v\n", "    ((: n i64) 'fix61)\n", "    ((: b int) 'bigint)\n", "    ((: f f64) 'float)\n", "    (_ 'other)))\n", "(def fixnum-test (v) (match v ((: n fixnum) 1) ((: _ int) 2) (_ 0)))\n", "(def pun-demo (v) (match v ((record (:host) (:port p) &open) (list host p)) (_ 'no)))\n", "(def when-some-demo (a b) (when-some ((x a) ((y i64) (+ x b))) (+ x y)))\n", "(def when-match-demo (v) (when-match (record (:k (: n i64)) &open) v (+ n 1)))\n", "(def if-some-short (a) (if-some ((x a) (y (error \"second-ran\"))) (+ x y) 'short))\n")
}

/// Mixed ADT + nil typed-match fixture, a parameterized `data` included (separated so Python 3.9 runs the core
/// semantics without PEP 634 `match`).
// local
fn xar_t18_st_adt_mix_src() -> String {
    concat("(data BoxA (Aa (v i64)))\n", "(data BoxB (Bb (v i64)))\n", "(def mk-aa ((v i64)) -> BoxA (Aa v))\n", "(def mk-bb ((v i64)) -> BoxB (Bb v))\n", "(def adt-mix (x) (match x (nil 0) ((Aa n) n) ((Bb n) (+ n 10))))\n", "(data (BoxP a) (Pp (v a)) (Pe))\n", "(def mk-pp ((v i64)) -> (BoxP i64) (Pp v))\n", "(def adt-mix-p (x) (match x (nil 0) ((Pp n) (+ n 100)) (Pe 1)))\n")
}

/// Python driver for Section 3 verifying phases, nil, strict bool, fix61, puns, binding forms, and mixed ADTs.
// local
fn xar_t18_st_sem_py_drv() -> String {
    concat("def _err(fn):\n", "    try: fn(); return 'noerr'\n", "    except Exception as e: return str(e)\n", "c = [0]\n", "def _b(v):\n", "    def _f(): c[0] += 1; return v\n", "    return _f\n", "c[0] = 0; o1 = dflt_once({}, _b(5)); c1 = c[0]\n", "c[0] = 0; o2 = dflt_once({}, _b(0)); c2 = c[0]\n", "c[0] = 0; o3 = dflt_once({sym(':a'): 3}, _b(5)); c3 = c[0]\n", "c[0] = 0; o4 = dflt_once({sym(':a'): 3, sym(':z'): 1}, _b(5)); c4 = c[0]\n", "MN, MX = -1152921504606846976, 1152921504606846975\n", "res = [\n", "    phase_order({sym(':b'): 2}), phase_order({sym(':a'): 10, sym(':b'): 1}),\n", "    phase_order({sym(':a'): None, sym(':b'): 1}) is None, _err(lambda: phase_order({sym(':b'): 1})),\n", "    nested_phase({sym(':left'): {}, sym(':right'): {sym(':ok'): 2}}),\n", "    _err(lambda: dflt_order({})), _err(lambda: dflt_order({sym(':a'): 1})), dflt_order({sym(':a'): 1, sym(':b'): 2}),\n", "    dflt_scope({sym(':x'): 7}), dflt_scope({sym(':x'): 7, sym(':y'): 20}),\n", "    _err(lambda: dflt_guard_trap({})), dflt_guard_trap({sym(':a'): 9}),\n", "    (o1, c1, o2, c2, o3, c3, o4, c4),\n", "    nil_cases({sym(':a'): None}), nil_cases({sym(':a'): 7}), nil_cases({}),\n", "    nil_cases({sym(':b'): None}), nil_cases({sym(':b'): 9}), nil_cases({sym(':c'): 1}),\n", "    (dflt_nil({}), dflt_nil({sym(':a'): None}), dflt_nil({sym(':a'): 5}), dflt_nil({sym(':a'): 5, sym(':b'): 1})),\n", "    [strict_bool(v) for v in (True, None, 0, 1, sym('yes'), 'true')],\n", "    [strict_bool_rec(v) for v in ({sym(':b'): True}, {sym(':b'): None}, {sym(':b'): 1}, {sym(':b'): 0}, {sym(':b'): sym('yes')}, {}, {sym(':b'): True, sym(':x'): 1})],\n", "    [bool_or_sym(v) for v in (True, None, sym('a'), 0, 1, 'a')],\n", "    [sym_only(v) for v in (sym('a'), sym(':k'), True, None, 1)],\n", "    [fix61_kind(v) for v in (0, MN, MX, MN - 1, MX + 1, 1152921504606846976 * 4, 1.5, True, None)],\n", "    [fixnum_test(v) for v in (MN, MX, MN - 1, MX + 1, True)],\n", "    pun_demo({sym(':host'): 'srv', sym(':port'): 80, sym(':x'): 1}),\n", "    (when_some_demo(3, 4), when_some_demo(None, 4) is None),\n", "    (when_match_demo({sym(':k'): 5, sym(':z'): 0}), when_match_demo({sym(':k'): 'no'}) is None),\n", "    if_some_short(None),\n", "]\n", "print('|'.join(str(x) for x in res))\n")
}

/// Expected Python output string for the Section 3 semantics edge battery.
// local
fn xar_t18_st_sem_py_want() -> String {
    concat("42|10|True|d1|99|first|second|[1, 2]|[7, 101]|[7, 20]|boom|55|", "(10, 1, -1, 1, 6, 0, -1, 0)|", "req-nil|[req-val, 7]|opt-nil|opt-nil|[opt-val, 9]|other|", "(99, -1, 5, -2)|", "[bt, bf, int, int, other, other]|", "[ok, ok, bad, bad, bad, bad, bad]|", "[bs, bs, bs, no, no, no]|", "[sym, sym, sym, was-nil, other]|", "[fix61, fix61, fix61, bigint, bigint, bigint, float, other, other]|", "[1, 1, 2, 2, 0]|", "['srv', 80]|(10, True)|(6, True)|short")
}

/// JS/TS driver for Section 3 verifying phases, nil, strict bool, fix61, puns, binding forms, and mixed ADTs.
// local
fn xar_t18_st_sem_js_drv(is_ts: bool) -> String {
    let ta = (if al_truthy(&(is_ts)) { ": () => unknown" } else { "" });
    let ea = (if al_truthy(&(is_ts)) { ": any" } else { "" });
    let va = (if al_truthy(&(is_ts)) { ": any" } else { "" });
    let ma = (if al_truthy(&(is_ts)) { "<any, any>" } else { "" });
    concat("const _err = (fn", ta, ") => { try { fn(); return 'noerr'; } catch (e", ea, ") { return String(e && e.message || e); } };\n", "const _s = (x", va, ")", (if al_truthy(&(is_ts)) { ": string" } else { "" }), " => typeof x === 'symbol' ? (Symbol.keyFor(x) ?? '') : (x === null ? 'nil' : (Array.isArray(x) ? '[' + x.map(_s).join(',') + ']' : String(x)));\n", "const _m = (ps", (if al_truthy(&(is_ts)) { ": [any, any][]" } else { "" }), ") => new Map", ma, "(ps);\n", "let cnt = 0;\n", "const _b = (v", (if al_truthy(&(is_ts)) { ": bigint" } else { "" }), ") => () => { cnt++; return v; };\n", "cnt = 0; const o1 = dfltOnce(_m([]), _b(5n)), c1 = cnt;\n", "cnt = 0; const o2 = dfltOnce(_m([]), _b(0n)), c2 = cnt;\n", "cnt = 0; const o3 = dfltOnce(_m([[sym(':a'), 3n]]), _b(5n)), c3 = cnt;\n", "cnt = 0; const o4 = dfltOnce(_m([[sym(':a'), 3n], [sym(':z'), 1n]]), _b(5n)), c4 = cnt;\n", "const MN = -1152921504606846976n, MX = 1152921504606846975n;\n", "const out = [\n", "  _s(phaseOrder(_m([[sym(':b'), 2n]]))), _s(phaseOrder(_m([[sym(':a'), 10n], [sym(':b'), 1n]]))),\n", "  _s(phaseOrder(_m([[sym(':a'), null], [sym(':b'), 1n]]))), _err(() => phaseOrder(_m([[sym(':b'), 1n]]))),\n", "  _s(nestedPhase(_m([[sym(':left'), _m([])], [sym(':right'), _m([[sym(':ok'), 2n]])]]))),\n", "  _err(() => dfltOrder(_m([]))), _err(() => dfltOrder(_m([[sym(':a'), 1n]]))), _s(dfltOrder(_m([[sym(':a'), 1n], [sym(':b'), 2n]]))),\n", "  _s(dfltScope(_m([[sym(':x'), 7n]]))), _s(dfltScope(_m([[sym(':x'), 7n], [sym(':y'), 20n]]))),\n", "  _err(() => dfltGuardTrap(_m([]))), _s(dfltGuardTrap(_m([[sym(':a'), 9n]]))),\n", "  [o1, c1, o2, c2, o3, c3, o4, c4].map(String).join(','),\n", "  _s(nilCases(_m([[sym(':a'), null]]))), _s(nilCases(_m([[sym(':a'), 7n]]))), _s(nilCases(_m([]))),\n", "  _s(nilCases(_m([[sym(':b'), null]]))), _s(nilCases(_m([[sym(':b'), 9n]]))), _s(nilCases(_m([[sym(':c'), 1n]]))),\n", "  [dfltNil(_m([])), dfltNil(_m([[sym(':a'), null]])), dfltNil(_m([[sym(':a'), 5n]])), dfltNil(_m([[sym(':a'), 5n], [sym(':b'), 1n]]))].map(String).join(','),\n", "  [true, null, 0n, 1n, sym('yes'), 'true'].map((v) => _s(strictBool(v))).join(','),\n", "  [_m([[sym(':b'), true]]), _m([[sym(':b'), null]]), _m([[sym(':b'), 1n]]), _m([[sym(':b'), 0n]]), _m([[sym(':b'), sym('yes')]]), _m([]), _m([[sym(':b'), true], [sym(':x'), 1n]])].map((v) => _s(strictBoolRec(v))).join(','),\n", "  [true, null, sym('a'), 0n, 1n, 'a'].map((v) => _s(boolOrSym(v))).join(','),\n", "  [sym('a'), sym(':k'), true, null, 1n].map((v) => _s(symOnly(v))).join(','),\n", "  [0n, MN, MX, MN - 1n, MX + 1n, 1152921504606846976n * 4n, 1.5, true, null].map((v) => _s(fix61Kind(v))).join(','),\n", "  [MN, MX, MN - 1n, MX + 1n, true].map((v) => String(fixnumTest(v))).join(','),\n", "  _s(punDemo(_m([[sym(':host'), 'srv'], [sym(':port'), 80n], [sym(':x'), 1n]]))),\n", "  _s(whenSomeDemo(3n, 4n)) + ',' + _s(whenSomeDemo(null, 4n)),\n", "  _s(whenMatchDemo(_m([[sym(':k'), 5n], [sym(':z'), 0n]]))) + ',' + _s(whenMatchDemo(_m([[sym(':k'), 'no']]))),\n", "  _s(ifSomeShort(null)),\n", "];\n", "console.log(out.join('|'));\n")
}

/// Expected JS/TS output string for the Section 3 semantics edge battery.
// local
fn xar_t18_st_sem_js_want() -> String {
    concat("42|10|nil|d1|99|first|second|[1,2]|[7,101]|[7,20]|boom|55|", "10,1,-1,1,6,0,-1,0|", "req-nil|[req-val,7]|opt-nil|opt-nil|[opt-val,9]|other|", "99,-1,5,-2|", "bt,bf,int,int,other,other|", "ok,ok,bad,bad,bad,bad,bad|", "bs,bs,bs,no,no,no|", "sym,sym,sym,was-nil,other|", "fix61,fix61,fix61,bigint,bigint,bigint,float,other,other|", "1,1,2,2,0|", "[srv,80]|10,nil|6,nil|short")
}

/// Erlang eval expression for Section 3 comparing the full result tuple directly to avoid ~p line wrapping.
// local
fn xar_t18_st_sem_erl_expr() -> String {
    concat("begin Err = fun(Fn) -> try Fn(), noerr catch error:R -> R end end, ", "MkB = fun(V) -> fun() -> put(c, get(c) + 1), V end end, ", "put(c, 0), O1 = alien_mod:dflt_once(#{}, MkB(5)), C1 = get(c), ", "put(c, 0), O2 = alien_mod:dflt_once(#{}, MkB(0)), C2 = get(c), ", "put(c, 0), O3 = alien_mod:dflt_once(#{':a' => 3}, MkB(5)), C3 = get(c), ", "put(c, 0), O4 = alien_mod:dflt_once(#{':a' => 3, ':z' => 1}, MkB(5)), C4 = get(c), ", "MN = -1152921504606846976, MX = 1152921504606846975, ", "Got = {alien_mod:phase_order(#{':b' => 2}), alien_mod:phase_order(#{':a' => 10, ':b' => 1}), ", "alien_mod:phase_order(#{':a' => nil, ':b' => 1}), Err(fun() -> alien_mod:phase_order(#{':b' => 1}) end), ", "alien_mod:nested_phase(#{':left' => #{}, ':right' => #{':ok' => 2}}), ", "Err(fun() -> alien_mod:dflt_order(#{}) end), Err(fun() -> alien_mod:dflt_order(#{':a' => 1}) end), ", "alien_mod:dflt_order(#{':a' => 1, ':b' => 2}), ", "alien_mod:dflt_scope(#{':x' => 7}), alien_mod:dflt_scope(#{':x' => 7, ':y' => 20}), ", "Err(fun() -> alien_mod:dflt_guard_trap(#{}) end), alien_mod:dflt_guard_trap(#{':a' => 9}), ", "{O1, C1, O2, C2, O3, C3, O4, C4}, ", "alien_mod:nil_cases(#{':a' => nil}), alien_mod:nil_cases(#{':a' => 7}), alien_mod:nil_cases(#{}), ", "alien_mod:nil_cases(#{':b' => nil}), alien_mod:nil_cases(#{':b' => 9}), alien_mod:nil_cases(#{':c' => 1}), ", "{alien_mod:dflt_nil(#{}), alien_mod:dflt_nil(#{':a' => nil}), alien_mod:dflt_nil(#{':a' => 5}), alien_mod:dflt_nil(#{':a' => 5, ':b' => 1})}, ", "[alien_mod:strict_bool(V) || V <- [true, nil, 0, 1, yes, \"true\"]], ", "[alien_mod:strict_bool_rec(V) || V <- [#{':b' => true}, #{':b' => nil}, #{':b' => 1}, #{':b' => 0}, #{':b' => yes}, #{}, #{':b' => true, ':x' => 1}]], ", "[alien_mod:bool_or_sym(V) || V <- [true, nil, a, 0, 1, \"a\"]], ", "[alien_mod:sym_only(V) || V <- [a, ':k', true, nil, 1]], ", "[alien_mod:fix61_kind(V) || V <- [0, MN, MX, MN - 1, MX + 1, 1152921504606846976 * 4, 1.5, true, nil]], ", "[alien_mod:fixnum_test(V) || V <- [MN, MX, MN - 1, MX + 1, true]], ", "alien_mod:pun_demo(#{':host' => \"srv\", ':port' => 80, ':x' => 1}), ", "{alien_mod:when_some_demo(3, 4), alien_mod:when_some_demo(nil, 4)}, ", "{alien_mod:when_match_demo(#{':k' => 5, ':z' => 0}), alien_mod:when_match_demo(#{':k' => \"no\"})}, ", "alien_mod:if_some_short(nil)}, ", "Want = {42,10,nil,\"d1\",99,\"first\",\"second\",[1,2],[7,101],[7,20],\"boom\",55,", "{10,1,-1,1,6,0,-1,0},'req-nil',['req-val',7],'opt-nil','opt-nil',['opt-val',9],other,", "{99,-1,5,-2},[bt,bf,int,int,other,other],[ok,ok,bad,bad,bad,bad,bad],[bs,bs,bs,no,no,no],", "[sym,sym,sym,'was-nil',other],[fix61,fix61,fix61,bigint,bigint,bigint,float,other,other],", "[1,1,2,2,0],[\"srv\",80],{10,nil},{6,nil},short}, ", "case Got =:= Want of true -> ok; false -> Got end end")
}

/// Execute the mixed ADT + nil typed-match fixture across py (>=3.10 for PEP 634), js, ts, and erl.
// local
// !caps: (!io !fs !exec)
fn xar_t18_st_adt_mix_dyn(td: Val) -> bool {
    let src = xar_t18_st_adt_mix_src();
    let py = xar_t15_test_render(src, "py");
    let js = xar_t15_test_render(src, "js");
    let ts = xar_t15_test_render(src, "ts");
    let erl = xar_t15_test_render(src, "erl");
    let py_drv = concat("def _mf(fn):\n", "    try: fn(); return 'noerr'\n", "    except Exception as e: return 'mf' if 'Match failure' in str(e) else str(e)\n", "print(f'{adt_mix(None)}|{adt_mix(mk_aa(5))}|{adt_mix(mk_bb(7))}|{_mf(lambda: adt_mix(99))}|'", "f'{adt_mix_p(None)}|{adt_mix_p(mk_pp(5))}|{_mf(lambda: adt_mix_p(99))}')\n");
    let js_drv = concat("function _mf(fn) { try { fn(); return 'noerr'; } catch (e) { return String(e && e.message || e).includes('Match failure') ? 'mf' : 'other'; } }\n", "console.log([adtMix(null), adtMix(mkAa(5n)), adtMix(mkBb(7n)), _mf(() => adtMix(99n)),", " adtMixP(null), adtMixP(mkPp(5n)), _mf(() => adtMixP(99n))].map(String).join('|'));\n");
    let ts_drv = concat("function _mf(fn: () => unknown): string { try { fn(); return 'noerr'; } catch (e: any) { return String(e && e.message || e).includes('Match failure') ? 'mf' : 'other'; } }\n", "console.log([adtMix(null), adtMix(mkAa(5n)), adtMix(mkBb(7n)), _mf(() => adtMix(99n)),", " adtMixP(null), adtMixP(mkPp(5n)), _mf(() => adtMixP(99n))].map(String).join('|'));\n");
    let erl_expr = concat("begin MF = fun(Fn) -> try Fn(), noerr catch error:match_failure -> mf end end, {alien_mod:adt_mix(nil), alien_mod:adt_mix(alien_mod:mk_aa(5)), alien_mod:adt_mix(alien_mod:mk_bb(7)), MF(fun() -> alien_mod:adt_mix(99) end), ", "alien_mod:adt_mix_p(nil), alien_mod:adt_mix_p(alien_mod:mk_pp(5)), MF(fun() -> alien_mod:adt_mix_p(99) end)} end");
    if al_truthy(&(xar_t18_st_no_markers_p(py))) {
        if al_truthy(&(xar_t18_st_no_markers_p(js))) {
            if al_truthy(&(xar_t18_st_no_markers_p(ts))) {
                if al_truthy(&(xar_t18_st_no_markers_p(erl))) {
                    if al_truthy(&(xar_st_run_py(td, "t18-adt-mix-py", py, py_drv, "0|5|17|mf|0|105|mf"))) {
                        if al_truthy(&(xar_st_run_js(td, "t18-adt-mix-js", js, js_drv, "0|5|17|mf|0|105|mf"))) {
                            if al_truthy(&(xar_st_run_ts(td, "t18_adt_mix_ts", ts, ts_drv, "0|5|17|mf|0|105|mf"))) {
                                xar_st_run_erl(td, "t18-adt-mix-erl", erl, erl_expr, "{0,5,17,mf,0,105,mf}")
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

/// Self-test 2: defaults-phase ordering, absent/present nil, strict bool, fix61, binding forms across py/js/ts/erl.
// local
// !caps: (!io !fs !exec)
fn xar_t18_st_sem_dyn(td: Val, is312: bool) -> bool {
    let src = xar_t18_st_sem_src();
    let py = xar_t15_test_render(src, "py");
    let js = xar_t15_test_render(src, "js");
    let ts = xar_t15_test_render(src, "ts");
    let erl = xar_t15_test_render(src, "erl");
    let nom = if al_truthy(&(xar_t18_st_no_markers_p(py))) {
        if al_truthy(&(xar_t18_st_no_markers_p(js))) {
            (if al_truthy(&(xar_t18_st_no_markers_p(ts))) { xar_t18_st_no_markers_p(erl) } else { None })
        } else {
            None
        }
    } else {
        None
    };
    let ok_py = xar_t18_st_run_py(td, "t18-sem-py", py, xar_t18_st_sem_py_drv(), xar_t18_st_sem_py_want(), is312);
    let ok_js = xar_st_run_js(td, "t18-sem-js", js, xar_t18_st_sem_js_drv(None), xar_t18_st_sem_js_want());
    let ok_ts = xar_st_run_ts(td, "t18_sem_ts", ts, xar_t18_st_sem_js_drv(true), xar_t18_st_sem_js_want());
    let ok_erl = xar_st_run_erl(td, "t18-sem-erl", erl, xar_t18_st_sem_erl_expr(), "ok");
    let ok_adt = xar_t18_st_adt_mix_dyn(td);
    let ok = if al_truthy(&(nom)) {
        if al_truthy(&(ok_py)) {
            if al_truthy(&(ok_js)) {
                (if al_truthy(&(ok_ts)) { (if al_truthy(&(ok_erl)) { ok_adt } else { None }) } else { None })
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    xar_st_report(
        "t18-semantics-edge",
        ok,
        if al_truthy(&(ok)) {
            "defaults-phase ordering (2-phase, nested, scope, guard, once), absent/present nil, strict bool, fix61, puns, when-*/if-*, mixed ADT live across py/js/ts/erl ok"
        } else {
            xar_st_m_flags("nom"(nom), "py"(ok_py), "js"(ok_js), "ts"(ok_ts), "erl"(ok_erl), "adt"(ok_adt))
        }
    )
}

/// Go-compilable T18 fixture using typed arithmetic operands (Go `+` does not accept `any` operands).
// local
fn xar_t18_st_go_src() -> String {
    concat("(type Req (record (:method str) (:path str) (:timeout :opt i64)))\n", "(def route ((q Req)) -> i64\n", "  (match q\n", "    ((record (:method \"GET\") (:path p) (:timeout :opt tmo 5000)) (+ (len p) (int tmo)))\n", "    ((record (:method m) (:path _) (:timeout :opt _)) (len m))))\n", "(def describe (v) -> i64\n", "  (match v\n", "    (nil 0)\n", "    ((: n i64) n)\n", "    ((: s str) (len s))\n", "    ((record (:path p) &open) (len p))))\n", "(def f (v) (match v ((record (:a x)) x) (_ 'no)))\n", "(def g (v) -> i64 (if-match (record (:a (: x i64)) &open) v (* x 2) -1))\n", "(def h ((a (? i64)) (b i64)) -> any (if-some (((x i64) a) ((y i64) (+ x b))) (list x y) 'none))\n", "(def phase-order (v)\n", "  (match v ((record (:a :opt x (error \"d1\")) (:b 1)) x) (_ 42)))\n", "(def dflt-nil (v) -> i64\n", "  (match v ((record (:a :opt x 99)) (if (null x) -1 (int x))) (_ -2)))\n", "(def strict-bool (v) -> i64\n", "  (match v ((: b bool) (if b 1 2)) ((: n i64) 3) (_ 4)))\n", "(def strict-bool-rec (v) -> i64\n", "  (match v ((: r (record (:b bool))) 1) (_ 0)))\n", "(def fix61-kind (v) -> i64\n", "  (match v ((: n i64) 1) ((: b int) 2) ((: f f64) 3) (_ 4)))\n", "(def if-some-short ((a (? i64))) -> i64\n", "  (if-some (((x i64) a) ((y i64) (error \"second-ran\"))) (+ x y) 77))\n")
}

/// Go `main` driver body executing Section 7, phases, nil, strict bool, and fix61 boundaries live.
// local
fn xar_t18_st_go_drv() -> String {
    concat("catchP := func(fn func()) (msg string) {\n", "\tdefer func() { if r := recover(); r != nil { msg = fmt.Sprint(r) } }()\n", "\tfn(); return \"noerr\"\n", "}\n", "var a1 int64 = 1\n", "const mn int64 = -1152921504606846976\n", "const mx int64 = 1152921504606846975\n", "r1 := route(map[any]any{alSym(\":method\"): \"GET\", alSym(\":path\"): \"/ab\"})\n", "r2 := route(map[any]any{alSym(\":method\"): \"GET\", alSym(\":path\"): \"/ab\", alSym(\":timeout\"): int64(7)})\n", "r3 := route(map[any]any{alSym(\":method\"): \"POST\", alSym(\":path\"): \"/\"})\n", "d1 := describe(nil); d2 := describe(int64(7)); d3 := describe(\"abc\")\n", "d4 := describe(map[any]any{alSym(\":path\"): \"xy\", alSym(\":z\"): int64(1)})\n", "d5 := catchP(func() { _ = describe(alSym(\"q\")) })\n", "d6 := catchP(func() { _ = describe(int64(1152921504606846976) * 4) })\n", "f1 := f(map[any]any{alSym(\":a\"): int64(1)})\n", "f2 := f(map[any]any{alSym(\":a\"): int64(1), alSym(\":b\"): int64(2)}) == alSym(\"no\")\n", "f3 := f(map[any]any{alSym(\":a\"): nil}) == nil\n", "f4 := f(map[any]any{}) == alSym(\"no\")\n", "g1 := g(map[any]any{alSym(\":a\"): int64(4), alSym(\":q\"): int64(0)})\n", "g2 := g(map[any]any{alSym(\":a\"): \"s\"})\n", "h1 := fmt.Sprint(h(&a1, 2)); h2 := h(nil, 2) == alSym(\"none\")\n", "p1 := phaseOrder(map[any]any{alSym(\":b\"): int64(2)})\n", "p2 := catchP(func() { _ = phaseOrder(map[any]any{alSym(\":b\"): int64(1)}) })\n", "n1 := dfltNil(map[any]any{}); n2 := dfltNil(map[any]any{alSym(\":a\"): nil}); n3 := dfltNil(map[any]any{alSym(\":a\"): int64(5)})\n", "sb := fmt.Sprintf(\"%d,%d,%d,%d,%d\", strictBool(true), strictBool(nil), strictBool(int64(0)), strictBool(int64(1)), strictBool(alSym(\"yes\")))\n", "sr := fmt.Sprintf(\"%d,%d,%d,%d\", strictBoolRec(map[any]any{alSym(\":b\"): true}), strictBoolRec(map[any]any{alSym(\":b\"): nil}), strictBoolRec(map[any]any{alSym(\":b\"): int64(1)}), strictBoolRec(map[any]any{}))\n", "fx := fmt.Sprintf(\"%d,%d,%d,%d,%d,%d,%d\", fix61Kind(mn), fix61Kind(mx), fix61Kind(mn-1), fix61Kind(mx+1), fix61Kind(1.5), fix61Kind(true), fix61Kind(nil))\n", "sh := ifSomeShort(nil)\n", "fmt.Printf(\"%d|%d|%d|%d|%d|%d|%d|%s|%s|%v|%v|%v|%v|%d|%d|%s|%v|%v|%s|%d,%d,%d|%s|%s|%s|%d\\n\", r1, r2, r3, d1, d2, d3, d4, d5, d6, f1, f2, f3, f4, g1, g2, h1, h2, p1, p2, n1, n2, n3, sb, sr, fx, sh)")
}

/// Self-test 3: Go builds the native-typed fixture and declines erased arithmetic in verbatim Section 7.
// local
// !caps: (!io !fs !exec !try)
fn xar_t18_st_static_go(td: Val) -> bool {
    let s7 = xar_t18_st_sec7_src();
    let gs = xar_t18_st_go_src();
    let want = "5003|10|4|0|7|3|2|Match failure|Match failure|1|true|true|true|8|-1|[1 3]|true|42|d1|99,-1,5|1,2,3,3,4|1,1,0,0|1,1,2,2,3,4,4|77";
    let (ok7, g7) = xar_t18_st_try_render(s7, "go");
    let (okg, go_out) = xar_t18_st_try_render(gs, "go");
    let diag = if (!al_truthy(&(ok7))) {
        xar_str_contains_p(
            g7,
            "render: optional binding with erased numeric operands is not supported in go"
        )
    } else {
        None
    };
    if (!al_truthy(&(okg))) {
        xar_st_report("t18-static-go", None, concat("render err: ", go_out))
    } else {
        xar_st_m_with_val(
            td,
            (gf_ok(gf_err, "t18_sec7.go", go_out, "go"))(),
            {
                let nom = xar_t18_st_no_markers_p(go_out);
                let run_ok = xar_t18_st_run_go(td, "t18go", go_out, xar_t18_st_go_drv(), want);
                let ok = if al_truthy(&(diag)) {
                    (if al_truthy(&(nom)) { (if al_truthy(&(gf_ok)) { run_ok } else { None }) } else { None })
                } else {
                    None
                };
                xar_st_report(
                    "t18-static-go",
                    ok,
                    if al_truthy(&(ok)) {
                        "Go compiles and runs the typed sec 7 and edge fixtures; erased arithmetic fails closed"
                    } else {
                        concat(xar_st_m_flags("diag"(diag), "nom"(nom), "run"(run_ok)), " gofmt=", xar_okstr(gf_ok, gf_err))
                    }
                )
            }
        )
    }
}

/// C++20 `main` driver executing all 17 verbatim Contract Section 7 assertions under `g++ -std=c++20 -Werror`.
// local
fn xar_t18_st_cpp_sec7_tail() -> String {
    concat("#include <iostream>\n", "int main() {\n", "  auto mf = [](auto fn) -> std::string {\n", "    try { (void)fn(); return \"noerr\"; }\n", "    catch (const std::exception& e) { return std::string(e.what()).find(\"Match failure\") != std::string::npos ? \"mf\" : e.what(); }\n", "  };\n", "  auto r1 = route(AlMap{{al_sym(\":method\"), \"GET\"}, {al_sym(\":path\"), \"/ab\"}});\n", "  auto r2 = route(AlMap{{al_sym(\":method\"), \"GET\"}, {al_sym(\":path\"), \"/ab\"}, {al_sym(\":timeout\"), int64_t{7}}});\n", "  auto r3 = route(AlMap{{al_sym(\":method\"), \"POST\"}, {al_sym(\":path\"), \"/\"}});\n", "  auto d1 = static_cast<int64_t>(describe(AlVal(nullptr)));\n", "  auto d2 = static_cast<int64_t>(describe(AlVal(int64_t{7})));\n", "  auto d3 = static_cast<int64_t>(describe(AlVal(std::string(\"abc\"))));\n", "  auto d4 = static_cast<int64_t>(describe(AlVal(AlMap{{al_sym(\":path\"), \"xy\"}, {al_sym(\":z\"), int64_t{1}}})));\n", "  auto d5 = mf([&]() { return describe(AlVal(al_sym(\"q\"))); });\n", "  auto d6 = mf([&]() { return describe(AlVal(int64_t{1152921504606846976LL} * 4)); });\n", "  auto f1 = static_cast<int64_t>(f(AlVal(AlMap{{al_sym(\":a\"), int64_t{1}}})));\n", "  auto f2 = (f(AlVal(AlMap{{al_sym(\":a\"), int64_t{1}}, {al_sym(\":b\"), int64_t{2}}})) == AlVal(al_sym(\"no\"))) ? 1 : 0;\n", "  auto f3 = f(AlVal(AlMap{{al_sym(\":a\"), nullptr}})).is_null() ? 1 : 0;\n", "  auto f4 = (f(AlVal(AlMap{})) == AlVal(al_sym(\"no\"))) ? 1 : 0;\n", "  auto g1 = static_cast<int64_t>(g(AlVal(AlMap{{al_sym(\":a\"), int64_t{4}}, {al_sym(\":q\"), int64_t{0}}})));\n", "  auto g2 = static_cast<int64_t>(g(AlVal(AlMap{{al_sym(\":a\"), \"s\"}})));\n", "  auto hv = static_cast<std::vector<AlVal>>(h(AlVal(int64_t{1}), AlVal(int64_t{2})));\n", "  auto h1 = (hv.size() == 2 && static_cast<int64_t>(hv[0]) == 1 && static_cast<int64_t>(hv[1]) == 3) ? 1 : 0;\n", "  auto h2 = (h(AlVal(nullptr), AlVal(int64_t{2})) == AlVal(al_sym(\"none\"))) ? 1 : 0;\n", "  std::cout << r1 << \"|\" << r2 << \"|\" << r3 << \"|\" << d1 << \"|\" << d2 << \"|\" << d3 << \"|\" << d4 << \"|\"\n", "            << d5 << \"|\" << d6 << \"|\" << f1 << \"|\" << f2 << \"|\" << f3 << \"|\" << f4 << \"|\"\n", "            << g1 << \"|\" << g2 << \"|\" << h1 << \"|\" << h2 << \"\\n\";\n", "  return 0;\n", "}\n")
}

/// C++20 semantics fixture exercising phases, absent/present nil, strict bool, fix61, puns, and when-*/if-*.
// local
fn xar_t18_st_cpp_sem_src() -> String {
    concat("(def phase-order (v) (match v ((record (:a :opt x (error \"d1\")) (:b 1)) x) (_ 42)))\n", "(def nested-phase (v)\n", "  (match v ((record (:left (record (:x :opt xv (error \"ld\")))) (:right (record (:ok 1)))) xv) (_ 99)))\n", "(def dflt-scope (v)\n", "  (let ((x 100)) (match v ((record (:x x) (:y :opt y (+ x 1))) (+ (* x 1000) y)) (_ -1))))\n", "(def dflt-nil (v) (match v ((record (:a :opt x 99)) (if (null x) -1 x)) (_ -2)))\n", "(def strict-bool (v) (match v ((: b bool) (if b 1 2)) ((: n i64) 3) (_ 4)))\n", "(def strict-bool-rec (v) (match v ((: r (record (:b bool))) 1) (_ 0)))\n", "(def fix61-kind (v) (match v ((: n i64) 1) ((: b int) 2) ((: f f64) 3) (_ 4)))\n", "(def when-some-demo (a b) (when-some ((x a) ((y i64) (+ x b))) (+ x y)))\n", "(def if-some-short (a) (if-some ((x a) (y (error \"second-ran\"))) (+ x y) 77))\n")
}

/// C++20 `main` driver for the semantics edge fixture.
// local
fn xar_t18_st_cpp_sem_tail() -> String {
    concat("#include <iostream>\n", "int main() {\n", "  auto em = [](auto fn) -> std::string {\n", "    try { (void)fn(); return \"noerr\"; }\n", "    catch (const std::exception& e) { return e.what(); }\n", "  };\n", "  const int64_t mn = -1152921504606846976LL, mx = 1152921504606846975LL;\n", "  std::cout << static_cast<int64_t>(phase_order(AlVal(AlMap{{al_sym(\":b\"), int64_t{2}}}))) << \"|\"\n", "            << em([&]() { return phase_order(AlVal(AlMap{{al_sym(\":b\"), int64_t{1}}})); }) << \"|\"\n", "            << static_cast<int64_t>(nested_phase(AlVal(AlMap{{al_sym(\":left\"), AlMap{}}, {al_sym(\":right\"), AlMap{{al_sym(\":ok\"), int64_t{2}}}}}))) << \"|\"\n", "            << static_cast<int64_t>(dflt_scope(AlVal(AlMap{{al_sym(\":x\"), int64_t{7}}}))) << \"|\"\n", "            << static_cast<int64_t>(dflt_nil(AlVal(AlMap{}))) << \",\"\n", "            << static_cast<int64_t>(dflt_nil(AlVal(AlMap{{al_sym(\":a\"), nullptr}}))) << \",\"\n", "            << static_cast<int64_t>(dflt_nil(AlVal(AlMap{{al_sym(\":a\"), int64_t{5}}}))) << \"|\"\n", "            << static_cast<int64_t>(strict_bool(AlVal(true))) << \",\"\n", "            << static_cast<int64_t>(strict_bool(AlVal(nullptr))) << \",\"\n", "            << static_cast<int64_t>(strict_bool(AlVal(int64_t{0}))) << \",\"\n", "            << static_cast<int64_t>(strict_bool(AlVal(int64_t{1}))) << \",\"\n", "            << static_cast<int64_t>(strict_bool(AlVal(al_sym(\"yes\")))) << \"|\"\n", "            << static_cast<int64_t>(strict_bool_rec(AlVal(AlMap{{al_sym(\":b\"), true}}))) << \",\"\n", "            << static_cast<int64_t>(strict_bool_rec(AlVal(AlMap{{al_sym(\":b\"), nullptr}}))) << \",\"\n", "            << static_cast<int64_t>(strict_bool_rec(AlVal(AlMap{{al_sym(\":b\"), int64_t{1}}}))) << \",\"\n", "            << static_cast<int64_t>(strict_bool_rec(AlVal(AlMap{}))) << \"|\"\n", "            << static_cast<int64_t>(fix61_kind(AlVal(mn))) << \",\"\n", "            << static_cast<int64_t>(fix61_kind(AlVal(mx))) << \",\"\n", "            << static_cast<int64_t>(fix61_kind(AlVal(mn - 1))) << \",\"\n", "            << static_cast<int64_t>(fix61_kind(AlVal(mx + 1))) << \",\"\n", "            << static_cast<int64_t>(fix61_kind(AlVal(1.5))) << \",\"\n", "            << static_cast<int64_t>(fix61_kind(AlVal(true))) << \",\"\n", "            << static_cast<int64_t>(fix61_kind(AlVal(nullptr))) << \"|\"\n", "            << static_cast<int64_t>(when_some_demo(AlVal(int64_t{3}), AlVal(int64_t{4}))) << \",\"\n", "            << (when_some_demo(AlVal(nullptr), AlVal(int64_t{4})).is_null() ? 1 : 0) << \"|\"\n", "            << static_cast<int64_t>(if_some_short(AlVal(nullptr))) << \"\\n\";\n", "  return 0;\n", "}\n")
}

/// Self-test 4: C++20 renderer compiles and executes verbatim Section 7 and semantics edge battery under g++ -std=c++20 -Werror.
// local
// !caps: (!io !fs !exec !try)
fn xar_t18_st_static_cpp(td: Val) -> bool {
    let s7 = xar_t18_st_sec7_src();
    let ss = xar_t18_st_cpp_sem_src();
    let w7 = "5003|10|4|0|7|3|2|mf|mf|1|1|1|1|8|-1|1|1";
    let ws = "42|d1|99|7101|99,-1,5|1,2,3,3,4|1,1,0,0|1,1,2,2,3,4,4|10,1|77";
    let (ok7, c7) = xar_t18_st_try_render(s7, "cpp");
    let (oks, cs) = xar_t18_st_try_render(ss, "cpp");
    if ((!al_truthy(&(ok7))) || (!al_truthy(&(oks)))) {
        xar_st_report(
            "t18-static-cpp",
            None,
            concat("render err: s7=", (if al_truthy(&(ok7)) { "ok" } else { c7 }), " sem=", (if al_truthy(&(oks)) { "ok" } else { cs }))
        )
    } else {
        let nom = (if al_truthy(&(xar_t18_st_no_markers_p(c7))) { xar_t18_st_no_markers_p(cs) } else { None });
        let r7 = xar_st_run_cpp_one(td, "t18_sec7_cpp", c7, xar_t18_st_cpp_sec7_tail(), w7);
        let rs = xar_st_run_cpp_one(td, "t18_sem_cpp", cs, xar_t18_st_cpp_sem_tail(), ws);
        let ok = (if al_truthy(&(nom)) { (if al_truthy(&(r7)) { rs } else { None }) } else { None });
        xar_st_report(
            "t18-static-cpp",
            ok,
            if al_truthy(&(ok)) {
                "C++20 compiles (-std=c++20 -Werror) and executes verbatim sec 7 (17 checks) + phases/nil/strict-bool/fix61 ok"
            } else {
                xar_st_m_flags("nom"(nom), "sec7-run"(r7), "sem-run"(rs))
            }
        )
    }
}

/// Self-contained Rust fixture exercising typed `if-match` / `when-match` over ADTs (always natively compilable in Rust).
// local
fn xar_t18_st_rust_typed_src() -> String {
    concat("(data OptI64 (OptNone) (OptSome (v i64)))\n", "(def opt-double ((o OptI64)) -> i64 (if-match (OptSome x) o (* x 2) -1))\n", "(def opt-or-zero ((o OptI64)) -> i64 (if-match (OptSome x) o x 0))\n")
}

/// Check Swift or Kotlin target on `src`: deterministic, balanced delimiters, zero markers, plus optional compiler.
// local
// !caps: (!io !fs !exec !try)
fn xar_t18_st_check_sk_lang(td: Val, stem: String, src: String, lang: String) -> Val {
    let (ok1, o1) = xar_t18_st_try_render(src, lang);
    let (ok2, o2) = xar_t18_st_try_render(src, lang);
    if (al_truthy(&(ok1)) && al_truthy(&(ok2))) {
        let det = (o1 == o2);
        let bal = xar_st_sk_balanced_p(o1);
        let nom = xar_t18_st_no_markers_p(o1);
        let tool = if (lang == "swift") {
            xar_t18_st_check_swift(td, stem, o1)
        } else {
            xar_t18_st_check_kotlin(td, stem, o1)
        };
        let ok = if al_truthy(&(det)) {
            (if al_truthy(&(bal)) { (if al_truthy(&(nom)) { tool } else { None }) } else { None })
        } else {
            None
        };
        vec![ok, concat(lang, ":", xar_st_m_flags("det"(det), "bal"(bal), "nom"(nom), "tool"(tool)))]
    } else {
        let fc = (if (!al_truthy(&(ok1))) { xar_t18_st_unsupported_p(o1, lang) } else { None });
        vec![fc, concat(lang, ":", (if al_truthy(&(fc)) { "unsupported-ok" } else { concat("err=", o1) }))]
    }
}

/// A reduced Swift/Kotlin fixture keeps native arithmetic typed where the verbatim union fixture cannot.
// local
fn xar_t18_st_sk_typed_src() -> String {
    concat("(def classify ((x i64)) -> i64 (match x (1 7) ((: _ i64) 8) (_ 9)))\n", "(def opt ((x (? i64))) -> i64 (if-some (y x) y 0))\n", "(def closed ((x (record (:a i64) (:b :opt i64)))) -> i64\n", "  (if-match (record (:a _) (:b :opt _)) x 1 0))\n")
}

/// Run the native-review reproducers for homogeneous maps, optionals, and literal precedence.
// local
fn xar_t18_st_native_review_src() -> String {
    concat("(def test-map ((x (map sym i64))) -> i64 (if-match (record (:a :opt a 4)) x a 0))\n", "(def test-opt-map ((x (map sym (? i64)))) -> i64 (if-match (record (:a (: a i64)) &open) x a 0))\n", "(def test-multi ((a (? i64)) (b i64)) -> i64 (if-some ((x a) (y (+ x b))) y 0))\n", "(def test-literal ((x (? i64))) -> i64 (match x (1 7) ((: _ i64) 8) (nil 9)))\n")
}

/// Run the same typed cases through native Go and Rust compilers and compare their outputs.
// local
// !caps: (!io !fs !exec)
fn xar_t18_st_native_review(td: Val) -> bool {
    let src = xar_t18_st_native_review_src();
    let go_out = xar_t15_test_render(src, "go");
    let rs_out = xar_t15_test_render(src, "rust");
    let header = "use std::collections::HashMap;\npub type Symbol = &'static str;\nfn sym(s: &'static str) -> Symbol { s }\n";
    let tail_2 = concat("fn main() { println!(\"{}|{}|{}|{}|{}|{}|{}|{}\", ", "test_map(HashMap::new()), test_map(HashMap::from([(\":a\", 7)])), ", "test_opt_map(HashMap::from([(\":a\", None)])), test_opt_map(HashMap::from([(\":a\", Some(7))])), ", "test_multi(Some(1), 2), test_multi(None, 2), test_literal(Some(1)), test_literal(None)); }");
    let driver = concat("one, seven := int64(1), int64(7)\n", "fmt.Printf(\"%d|%d|%d|%d|%d|%d|%d|%d\\n\", ", "testMap(map[AlSym]int64{}), testMap(map[AlSym]int64{alSym(\":a\"): 7}), ", "testOptMap(map[AlSym]*int64{alSym(\":a\"): nil}), testOptMap(map[AlSym]*int64{alSym(\":a\"): &seven}), ", "testMulti(&one, 2), testMulti(nil, 2), testLiteral(&one), testLiteral(nil))");
    let want = "4|7|0|7|3|0|7|9";
    let go_ok = xar_t18_st_run_go(td, "t18gonative", go_out, driver, want);
    let rs_ok = xar_t18_st_run_rust(td, "t18_rust_native", header, rs_out, tail_2, want);
    xar_st_report(
        "t18-native-review-regressions",
        (if al_truthy(&(go_ok)) { rs_ok } else { None }),
        xar_st_m_flags("go"(go_ok), "rust"(rs_ok))
    )
}

/// Self-test 5: Rust live execution + fail-closed mixed nominal check, plus Swift and Kotlin views (with explicit [SKIP]).
// local
// !caps: (!io !fs !exec !try)
fn xar_t18_st_static_rust_sk(td: Val) -> bool {
    let s7 = xar_t18_st_sec7_src();
    let rsrc = xar_t18_st_rust_typed_src();
    let mix_src = "(data A (Aa (v i64)))\n(def m (x) (match x (nil 0) ((Aa n) n)))\n";
    let rs_tail = "fn main() { println!(\"{}|{}|{}\", opt_double(OptI64::OptSome(4)), opt_double(OptI64::OptNone), opt_or_zero(OptI64::OptSome(9))); }\n";
    let (ok_r, rs_out) = xar_t18_st_try_render(rsrc, "rust");
    let (ok_r7, rs7) = xar_t18_st_try_render(s7, "rust");
    let (ok_rm, rsm) = xar_t18_st_try_render(mix_src, "rust");
    let r_run = if al_truthy(&(ok_r)) {
        if al_truthy(&(xar_t18_st_no_markers_p(rs_out))) {
            xar_t18_st_run_rust(td, "t18_rust_typed", "", rs_out, rs_tail, "8|-1|9")
        } else {
            None
        }
    } else {
        None
    };
    let r7_ok = if al_truthy(&(ok_r7)) {
        (if al_truthy(&(xar_t18_st_no_markers_p(rs7))) { xar_st_sk_balanced_p(rs7) } else { None })
    } else {
        xar_t18_st_unsupported_p(rs7, "rust")
    };
    let rm_fc = if (!al_truthy(&(ok_rm))) {
        xar_str_contains_p(rsm, "render: mixed nominal match is not supported in rust")
    } else {
        None
    };
    let sw = xar_t18_st_check_sk_lang(td, "t18_swift_typed", xar_t18_st_sk_typed_src(), "swift");
    let kt = xar_t18_st_check_sk_lang(td, "t18_kotlin_typed", xar_t18_st_sk_typed_src(), "kotlin");
    let sw_fc = xar_t18_st_diag_all(s7, vec!["swift"], "render: optional binding with erased numeric operands is not supported in swift");
    let kt_fc = xar_t18_st_diag_all(s7, vec!["kotlin"], "render: optional binding with erased numeric operands is not supported in kotlin");
    let ok = if al_truthy(&(r_run)) {
        if al_truthy(&(r7_ok)) {
            if al_truthy(&(rm_fc)) {
                if al_truthy(&(al_at(sw, 0))) {
                    if al_truthy(&(al_at(kt, 0))) {
                        (if al_truthy(&(sw_fc)) { kt_fc } else { None })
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
    xar_st_report(
        "t18-static-rust-swift-kotlin",
        ok,
        if al_truthy(&(ok)) {
            "Rust live ADT if-match + sec 7 render/fail-closed + mixed-nominal fail-closed + Swift/Kotlin balanced/deterministic (optional swiftc/kotlinc [SKIP]) ok"
        } else {
            concat(xar_st_m_flags("rs-run"(r_run), "rs7"(r7_ok), "rs-mix-fc"(rm_fc)), " ", al_at(sw, 1), " ", al_at(kt, 1))
        }
    )
}

/// Assert that rendering `src` fails closed with `needle` for every language in `langs`.
// local
// !caps: !try
fn xar_t18_st_diag_all(src: String, langs: Val, needle: String) -> bool {
    if langs.is_none() {
        true
    } else {
        let (ok, msg) = xar_t18_st_try_render(src, head(langs));
        if ((!al_truthy(&(ok))) && al_truthy(&(xar_str_contains_p(msg, needle)))) {
            xar_t18_st_diag_all(src, tail(langs), needle)
        } else {
            None
        }
    }
}

/// Verify source-preserving and AST compact views preserve all Wave-T18 forms, re-parse, and are idempotent.
// local
fn xar_t18_st_check_compact() -> bool {
    let s7 = xar_t18_st_sec7_src();
    let ss = xar_t18_st_sem_src();
    let c7s = xar_t15_test_render(s7, "compact-src");
    let c7a = xar_t15_test_render(s7, "compact-ast");
    let c7s2 = xar_t15_test_render(c7s, "compact-src");
    let css = xar_t15_test_render(ss, "compact-src");
    let csa = xar_t15_test_render(ss, "compact-ast");
    let p7s = xar_parse_lisp(c7s);
    let p7a = xar_parse_lisp(c7a);
    let p7std = xa_std_parse_lisp(c7s);
    let pss = xar_parse_lisp(css);
    let psa = xar_parse_lisp(csa);
    if al_truthy(&(xar_t18_st_no_markers_p(c7s))) {
        if al_truthy(&(xar_t18_st_no_markers_p(c7a))) {
            if al_truthy(&(xar_t18_st_no_markers_p(css))) {
                if al_truthy(&(xar_t18_st_no_markers_p(csa))) {
                    if (c7s == c7s2) {
                        if (!head(p7s).is_none()) {
                            if (!head(p7a).is_none()) {
                                if (xar_proper_list_len(p7std) == 6) {
                                    if (xar_proper_list_len(tail(p7s)) == 6) {
                                        if (!head(pss).is_none()) {
                                            if (!head(psa).is_none()) {
                                                if al_truthy(&(xar_t15_test_has_list(
                                                        c7s,
                                                        vec![
                                                            "(record (:method \"GET\") (:path p) (:timeout :opt tmo 5000))",
                                                            "(: n i64)",
                                                            "(: s str)",
                                                            "(record (:path p) &open)",
                                                            "(if-match (record (:a (: x i64)) &open) v (* x 2) -1)",
                                                            "(if-some ((x a) (y (+ x b))) (list x y) 'none)"
                                                        ]
                                                    ))) {
                                                    if al_truthy(&(xar_t15_test_has_list(
                                                            css,
                                                            vec![
                                                                "(record (:host) (:port p) &open)",
                                                                "(when-some ((x a) ((y i64) (+ x b))) (+ x y))",
                                                                "(when-match (record (:k (: n i64)) &open) v (+ n 1))"
                                                            ]
                                                        ))) {
                                                        if al_truthy(&(xar_t15_test_has_list(c7a, vec!["(record", "(: n i64)", "(: s str)", "(if-match", "(if-some"]))) {
                                                            xar_t15_test_has_list(csa, vec!["(when-some", "(when-match"])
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
}

/// Verify Contract Section 6 pattern/binding diagnostics and Section 10.2 unsupported-construct diagnostics.
// local
// !caps: !try
fn xar_t18_st_check_diags() -> Val {
    let dyn4 = vec!["py", "js", "ts", "erl"];
    let d1 = xar_t18_st_diag_all("(def b (v) (match v ((record (a 1)) 1)))", dyn4, "Match error: record pattern key must be a keyword symbol, got a");
    let d2 = xar_t18_st_diag_all("(def b (v) (match v ((record (:a x) (:a y)) x)))", dyn4, "Match error: duplicate record pattern key :a");
    let d3 = xar_t18_st_diag_all("(def b (v) (match v ((record (:a 1 2)) 1)))", dyn4, "Match error: malformed record field pattern (:a 1 2), expected (:k), (:k p), (:k :opt p) or (:k :opt binder default)");
    let d4 = xar_t18_st_diag_all("(def b (v) (match v ((record (:a :opt (cons x y) 1)) x)))", dyn4, "Match error: record pattern default for :a needs a binder or _ (a refutable pattern cannot follow a default)");
    let d5 = xar_t18_st_diag_all("(def b (v) (match v ((record (:t)) 1)))", dyn4, "Match error: record pattern pun (:t) cannot bind t; write (:t name)");
    let d6 = xar_t18_st_diag_all("(def b (v) (match v ((record (:nil)) 1)))", dyn4, "Match error: record pattern pun (:nil) cannot bind nil; write (:nil name)");
    let d7 = xar_t18_st_diag_all("(def b (v) (match v ((record (:a :opt t 1)) 1)))", dyn4, "Match error: record pattern pun (:a :opt t 1) cannot bind t; write (:a name)");
    let d8 = xar_t18_st_diag_all("(def b (v) (match v ((record &open (:a x)) x)))", dyn4, "Match error: &open must end a record pattern");
    let d9 = xar_t18_st_diag_all("(def b (v) (match v ((: x) 1)))", dyn4, "Match error: type pattern expects (: pattern type), got (: x)");
    let d10 = xar_t18_st_diag_all("(def b (v) (if-some (1 v) 1 2))", dyn4, "if-some: expected (var expr) or ((var expr) ...) with valid variable symbols");
    let d11 = xar_t18_st_diag_all("(def b (v) (if-some (x v) 1 2 3))", dyn4, "if-some: expected at most 1 else expression");
    let d12 = xar_t18_st_diag_all("(def b (v) (when-some (t v) 1))", dyn4, "when-some: expected (var expr) or ((var expr) ...) with valid variable symbols");
    let d13 = xar_t18_st_diag_all("(def b (v) (if-match x v))", dyn4, "if-match: expected (if-match pattern expr then [else])");
    let d14 = xar_t18_st_diag_all("(def b (v) (when-match x v))", dyn4, "when-match: expected (when-match pattern expr body ...)");
    let d15 = xar_t18_st_diag_all("(def b (v) (->> v (if-some (x 1) x)))", vec!["py", "js", "ts"], "Invalid ->> step");
    let d16 = xar_t18_st_diag_all("(def b () (recv-match ((record (:a x)) x)))", vec!["py", "js", "erl"], "render: Wave-T18 recv-match pattern is not supported in ");
    let ok = if al_truthy(&(d1)) {
        if al_truthy(&(d2)) {
            if al_truthy(&(d3)) {
                if al_truthy(&(d4)) {
                    if al_truthy(&(d5)) {
                        if al_truthy(&(d6)) {
                            if al_truthy(&(d7)) {
                                if al_truthy(&(d8)) {
                                    if al_truthy(&(d9)) {
                                        if al_truthy(&(d10)) {
                                            if al_truthy(&(d11)) {
                                                if al_truthy(&(d12)) {
                                                    if al_truthy(&(d13)) {
                                                        (if al_truthy(&(d14)) { (if al_truthy(&(d15)) { d16 } else { None }) } else { None })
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
    (ok, if al_truthy(&(ok)) {
        ""
    } else {
        concat(xar_st_m_flags("d1"(d1), "d2"(d2), "d3"(d3), "d4"(d4), "d5"(d5), "d6"(d6), "d7"(d7), "d8"(d8)), xar_st_m_flags(
            "d9"(d9),
            "d10"(d10),
            "d11"(d11),
            "d12"(d12),
            "d13"(d13),
            "d14"(d14),
            "d15"(d15),
            "d16"(d16)
        ))
    })
}

/// Self-test 6: compact round-trip (src + ast, re-parse, idempotent) and all Contract Section 6/10.2 diagnostics.
// local
// !caps: (!io !try)
fn xar_t18_st_compact_diags() -> bool {
    let cmp_ok = xar_t18_st_check_compact();
    let (diag_ok, diag_detail) = xar_t18_st_check_diags();
    let ok = (if al_truthy(&(cmp_ok)) { diag_ok } else { None });
    xar_st_report(
        "t18-compact-and-diagnostics",
        ok,
        if al_truthy(&(ok)) {
            "compact src/ast round-trip + idempotence + all Contract sec 6 and sec 10.2 fail-closed diagnostics ok"
        } else {
            concat(xar_st_m_flags("compact"(cmp_ok), "diagnostics"(diag_ok)), diag_detail)
        }
    )
}

/// Exercise review regressions: lexical alias scopes, nested ADT projections, and escaped BEAM symbols.
// local
fn xar_t18_st_review_src() -> String {
    concat("(def __xar_t18_kind (a b) 9)\n", "(def marker () (__xar_t18_kind 'i64 1))\n", "(def identity (if-some) if-some)\n", "(module One (export test) (type R (record (:a i64)))\n", "  (def test (v) (if-match (: _ R) v 11 12)))\n", "(module Two (export test) (type R (record (:b i64)))\n", "  (def test (v) (if-match (: _ R) v 21 22)))\n", "(data Box (Wrap (x any)))\n", "(def extract (v) (if-match (Wrap (: n i64)) v n 0))\n", "(def nested (v) (if-match (Wrap (record (:x :opt n 42))) v n 0))\n", "(def driver ()\n", "  (list (marker) (identity 7) (one/test (map ':a 4)) (two/test (map ':a 4))\n", "        (extract nil) (extract (Wrap 7)) (nested nil) (nested (Wrap (map)))\n", "        (if-match (: _ bool) 'true 1 0) (if-match (: _ bool) 'false 1 0)\n", "        (if-match (: _ bool) t 1 0)))\n")
}

/// Verify scope and nesting regressions against Python, JS, and Erlang, not only emitted text.
// local
// !caps: (!io !fs !exec)
fn xar_t18_st_review_run(td: Val, is312: bool) -> bool {
    let src = xar_t18_st_review_src();
    let py = xar_t15_test_render(src, "py");
    let js = xar_t15_test_render(src, "js");
    let erl = xar_t15_test_render(src, "erl");
    let p = xar_t18_st_run_py(td, "t18-review-py", py, "print(driver())", "[9, 7, 11, 22, 0, 7, 0, 42, 0, 0, 1]", is312);
    let j = xar_st_run_js(
        td,
        "t18-review-js",
        js,
        "console.log(driver().map(String).join(','));",
        "9,7,11,22,0,7,0,42,0,0,1"
    );
    let e = xar_st_run_erl(td, "t18-review-erl", erl, "alien_mod:driver()", "[9,7,11,22,0,7,0,42,0,0,1]");
    xar_st_report(
        "t18-review-regressions",
        (if al_truthy(&(p)) { (if al_truthy(&(j)) { e } else { None }) } else { None }),
        xar_st_m_flags("py"(p), "js"(j), "erl"(e))
    )
}

/// Positive fixture exercising str-disjoint `sym` type patterns across unions, i64 newtypes, and non-binder patterns.
// local
fn xar_t18_st_sk_sym_src() -> String {
    concat("(type JobReq (record (:kind str) (:path str) (:timeout :opt i64)))\n", "(type EventPayload (or i64 sym (? JobReq)))\n", "(newtype Score i64)\n", "(type ScoreOrSym (or Score sym))\n", "(def describe-payload ((v EventPayload)) -> i64\n", "  (match v (nil 0) ((: n i64) n) ((: tag sym) (len (str tag))) ((record (:path p) &open) 99)))\n", "(def score-or-sym ((v ScoreOrSym)) -> i64\n", "  (match v ((: tag sym) (len (str tag))) (_ 0)))\n", "(def match-sym-t ((v (or i64 sym))) -> i64\n", "  (match v ((: 't sym) 1) (_ 0)))\n", "(def match-sym-or ((v (or i64 sym))) -> i64\n", "  (match v ((: (or t 'hello) sym) 1) (_ 0)))\n")
}

/// Compile and execute the str-disjoint `sym` Swift fixture when `swiftc` is present, else emit `[SKIP]`.
// local
// !caps: (!io !fs !exec)
fn xar_t18_st_run_swift_sym(td: Val, code: String) -> bool {
    let swb = xar_which_cached("swiftc", td);
    if (swb == "") {
        xar_skip("swiftc", "t18_swift_sym swift build+run", concat(td, "/x"));
        true
    } else {
        let p = xar_path_join(td, "t18_swift_sym.swift");
        let bin = xar_path_join(td, "t18_swift_sym");
        let tail_2 = concat("\nprint([describePayload(nil), describePayload(Int64(17)), describePayload(\"hello\"), ", "describePayload(true), describePayload([\":path\": \"/jobs\"]), scoreOrSym(\"xy\"), ", "scoreOrSym(Score(val: 7)), matchSymT(true), matchSymT(\"hello\"), matchSymT(Int64(5)), ", "matchSymOr(true), matchSymOr(\"hello\"), matchSymOr(\"other\"), matchSymOr(Int64(5))]", ".map { String($0) }.joined(separator: \"|\"))\n");
        let _w = write_file(p, concat(code, tail_2));
        let r = sys_exec(vec![swb, p, "-o", bin], "");
        let run = (if (head(r) == 0) { sys_exec(vec![bin], "") } else { r });
        xar_safe_unlink(p);
        xar_safe_unlink(bin);
        ((head(run) == 0) && (xar_trim(head(tail(run))) == "0|17|5|1|99|2|0|1|0|0|1|1|0|0"))
    }
}

/// Compile and execute the str-disjoint `sym` Kotlin fixture when `kotlinc` and `java` are present, else `[SKIP]`.
// local
// !caps: (!io !fs !exec)
fn xar_t18_st_run_kotlin_sym(td: Val, code: String) -> bool {
    let ktb = xar_which_cached("kotlinc", td);
    let java = xar_which_cached("java", td);
    if (ktb == "") {
        xar_skip("kotlinc", "t18_kotlin_sym kotlin build+run", concat(td, "/x"));
        true
    } else if (java == "") {
        xar_skip("java", "t18_kotlin_sym kotlin build+run", concat(td, "/x"));
        true
    } else {
        let p = xar_path_join(td, "t18_kotlin_sym.kt");
        let jar = xar_path_join(td, "t18_kotlin_sym.jar");
        let tail_2 = concat("\nfun main() { println(listOf(describePayload(null), describePayload(17L), ", "describePayload(\"hello\"), describePayload(true), describePayload(mapOf(\":path\" to \"/jobs\")), ", "scoreOrSym(\"xy\"), scoreOrSym(Score(7L)), matchSymT(true), matchSymT(\"hello\"), matchSymT(5L), ", "matchSymOr(true), matchSymOr(\"hello\"), matchSymOr(\"other\"), matchSymOr(5L))", ".joinToString(\"|\")) }\n");
        let _w = write_file(p, concat(code, tail_2));
        let r = sys_exec(vec![ktb, p, "-include-runtime", "-d", jar], "");
        let run = (if (head(r) == 0) { sys_exec(vec![java, "-jar", jar], "") } else { r });
        xar_safe_unlink(p);
        xar_safe_unlink(jar);
        ((head(run) == 0) && (xar_trim(head(tail(run))) == "0|17|5|1|99|2|0|1|0|0|1|1|0|0"))
    }
}

/// Verify non-binder `(: 't sym)` and `(: (or t 'hello) sym)` compare `v` directly without `__xar_t18_sym_as` narrowing.
// local
// !caps: !try
fn xar_t18_st_sk_sym_lit_no_narrow() -> bool {
    let src = concat("(def match-sym-t ((v (or i64 sym))) -> i64 (match v ((: 't sym) 1) (_ 0)))\n", "(def match-sym-or ((v (or i64 sym))) -> i64 (match v ((: (or t 'hello) sym) 1) (_ 0)))\n");
    let (sw_ok, sw_out) = xar_t18_st_try_render(src, "swift");
    let (kt_ok, kt_out) = xar_t18_st_try_render(src, "kotlin");
    if al_truthy(&(sw_ok)) {
        if al_truthy(&(kt_ok)) {
            if al_truthy(&(xar_t18_st_no_markers_p(sw_out))) {
                if al_truthy(&(xar_t18_st_no_markers_p(kt_out))) {
                    if al_truthy(&(xar_st_sk_balanced_p(sw_out))) {
                        if al_truthy(&(xar_st_sk_balanced_p(kt_out))) {
                            if (!(al_truthy(&(xar_str_contains_p(sw_out, "if let b = x as? Bool, b { return \"t\" }"))))) {
                                if (!(al_truthy(&(xar_str_contains_p(kt_out, "is String -> _x; true -> \"t\""))))) {
                                    if al_truthy(&(xar_str_contains_p(sw_out, ", true)"))) {
                                        if al_truthy(&(xar_str_contains_p(sw_out, ", \"hello\")"))) {
                                            if al_truthy(&(xar_str_contains_p(kt_out, "== (true as Any?)"))) {
                                                xar_str_contains_p(kt_out, "== (\"hello\" as Any?)")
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
}

/// Assert that every fixture in `srcs` fails closed on `sym` in both Swift and Kotlin.
// local
// !caps: !try
fn xar_t18_st_sk_sym_fail_all(srcs: Val) -> bool {
    if srcs.is_none() {
        true
    } else {
        if al_truthy(&(xar_t18_st_diag_all(head(srcs), vec!["swift"], "render: type pattern sym is not supported in swift"))) {
            if al_truthy(&(xar_t18_st_diag_all(head(srcs), vec!["kotlin"], "render: type pattern sym is not supported in kotlin"))) {
                xar_t18_st_sk_sym_fail_all(tail(srcs))
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Verify fail-closed rejection of `sym` patterns whenever `str`, `bool`, shadowing binders, or type params are possible.
// local
// !caps: !try
fn xar_t18_st_sk_sym_fail_closed() -> bool {
    xar_t18_st_sk_sym_fail_all(vec![
        "(def f ((v (or str sym))) -> i64 (match v ((: tag sym) (len (str tag))) (_ 0)))\n",
        "(def f ((v (or bool sym))) -> i64 (match v ((: tag sym) (len (str tag))) (_ 0)))\n",
        "(def f (v) (match v ((: tag sym) (len (str tag))) (_ 0)))\n",
        "(newtype S str)\n(def f ((v (or S sym))) -> i64 (match v ((: tag sym) (len (str tag))) (_ 0)))\n",
        "(def f ((v any)) -> i64 (match v ((: tag sym) (len (str tag))) (_ 0)))\n",
        "(struct T (x i64))\n(def (f T) ((v (or T sym))) -> i64 (match v ((: tag sym) (len (str tag))) (_ 0)))\n",
        "(struct S (x i64))\n(module M (newtype S str) (def f ((v (or S sym))) -> i64 (match v ((: tag sym) (len (str tag))) (_ 0))))\n",
        "(def f ((v (or i64 sym)) (s any)) -> i64 (match s (v (match v ((: tag sym) (len (str tag))) (_ 0)))))\n",
        "(data Box (Box (x any)))\n(def f ((v (or i64 sym)) (b any)) -> i64 (match b ((Box v) (match v ((: tag sym) (len (str tag))) (_ 0))) (_ 0)))\n",
        "(def f ((v (or i64 sym)) (s any)) -> i64 (if-match v s (match v ((: tag sym) (len (str tag))) (_ 0)) 0))\n",
        "(def f ((v (or i64 sym)) (s any)) (when-match v s (match v ((: tag sym) (len (str tag))) (_ 0))))\n",
        "(data Box (Box (x any)))\n(def f ((v (or i64 sym)) (b (or Box sym))) -> i64 (match b ((Box v) (match v ((: tag sym) (len (str tag))) (_ 0))) ((: tag sym) (len (str tag))) (_ 0)))\n",
        "(struct A (x i64))\n(struct (Wrap t) (val t))\n(trait (Show x) (show ((self x) (v (or x sym))) -> i64))\n(impl ((A Show)) (Show (Wrap A)) (def show ((self (Wrap A)) (v (or A sym))) -> i64 (match v ((: tag sym) (len (str tag))) (_ 0))))\n",
        "(struct A (x i64))\n(impl (Show A) (Wrap A) (def show ((self (Wrap A)) (v (or A sym))) -> i64 (match v ((: tag sym) (len (str tag))) (_ 0))))\n",
        "(struct a (x i64))\n(newtype (Wrap a) a)\n(def f ((v (or (Wrap str) sym))) -> i64 (match v ((: tag sym) (len (str tag))) (_ 0)))\n"
    ])
}

/// Self-test 9: Swift/Kotlin str-disjoint `sym` patterns render cleanly and fail closed whenever `str` or `bool` is possible.
// local
// !caps: (!io !fs !exec !try)
fn xar_t18_st_sk_sym_disjoint(td: Val) -> bool {
    let src = xar_t18_st_sk_sym_src();
    let (sw_ok, sw_out) = xar_t18_st_try_render(src, "swift");
    let (kt_ok, kt_out) = xar_t18_st_try_render(src, "kotlin");
    let sw_shape = if al_truthy(&(sw_ok)) {
        if al_truthy(&(xar_t18_st_no_markers_p(sw_out))) {
            if al_truthy(&(xar_st_sk_balanced_p(sw_out))) {
                if al_truthy(&(xar_str_contains_p(sw_out, "if v is String { return true }; if let b = v as? Bool { return b }"))) {
                    xar_str_contains_p(sw_out, "if let b = x as? Bool, b { return \"t\" }")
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
    let kt_shape = if al_truthy(&(kt_ok)) {
        if al_truthy(&(xar_t18_st_no_markers_p(kt_out))) {
            if al_truthy(&(xar_st_sk_balanced_p(kt_out))) {
                if al_truthy(&(xar_str_contains_p(kt_out, "_x is String || _x == true"))) {
                    xar_str_contains_p(kt_out, "is String -> _x; true -> \"t\"")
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
    let lit_ok = xar_t18_st_sk_sym_lit_no_narrow();
    let sw_run = (if al_truthy(&(sw_shape)) { xar_t18_st_run_swift_sym(td, sw_out) } else { None });
    let kt_run = (if al_truthy(&(kt_shape)) { xar_t18_st_run_kotlin_sym(td, kt_out) } else { None });
    let fc_ok = xar_t18_st_sk_sym_fail_closed();
    let ok = if al_truthy(&(sw_shape)) {
        if al_truthy(&(kt_shape)) {
            if al_truthy(&(lit_ok)) {
                (if al_truthy(&(sw_run)) { (if al_truthy(&(kt_run)) { fc_ok } else { None }) } else { None })
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    xar_st_report(
        "t18-sk-sym-disjoint",
        ok,
        if al_truthy(&(ok)) {
            "Swift/Kotlin str-disjoint sym pattern (EventPayload, i64 newtype, non-binder 't/or) renders cleanly; str/bool/shadowed/tvar/impl fail closed"
        } else {
            xar_st_m_flags(
                "sw"(sw_shape),
                "kt"(kt_shape),
                "lit"(lit_ok),
                "sw-run"(sw_run),
                "kt-run"(kt_run),
                "fc"(fc_ok)
            )
        }
    )
}

/// Run all Wave-T18 Pillar A renderer self-tests across all 10 targets (hook into `xar-st-run-one`).
// !caps: (!io !fs !exec !try)
pub fn xar_st_t18(td: Val) -> bool {
    let pyb = xar_t18_st_py_bin(td);
    let is312 = xar_t18_st_py312_p(pyb);
    let ok1 = xar_t18_st_sec7_dyn(td, is312);
    let ok2 = xar_t18_st_sem_dyn(td, is312);
    let ok3 = xar_t18_st_static_go(td);
    let ok4 = xar_t18_st_static_cpp(td);
    let ok5 = xar_t18_st_static_rust_sk(td);
    let ok6 = xar_t18_st_compact_diags();
    let ok7 = xar_t18_st_review_run(td, is312);
    let ok8 = xar_t18_st_native_review(td);
    let ok9 = xar_t18_st_sk_sym_disjoint(td);
    if al_truthy(&(ok1)) {
        if al_truthy(&(ok2)) {
            if al_truthy(&(ok3)) {
                if al_truthy(&(ok4)) {
                    if al_truthy(&(ok5)) {
                        if al_truthy(&(ok6)) {
                            (if al_truthy(&(ok7)) { (if al_truthy(&(ok8)) { ok9 } else { None }) } else { None })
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

