// [Alien pure view (rust) | 9 fns, 0 structs | 5 effectful]
// effects: sys-exec=5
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

/// Render Alien source string `src` to `lang` (`compact-src` / `compact-ast` supported).
// local
fn xar_t21a_test_render(src: String, lang: String) -> String {
    let pres = xar_parse_lisp(src);
    if head(pres).is_none() {
        panic!("{}", concat("t21a-test parse error: ", tail(pres)));
    } else {
        let forms = tail(pres);
        if (lang == "compact-src") {
            xar_st_m_rcmp_src(src, forms, HashMap::new())
        } else if (lang == "compact-ast") {
            xar_st_m_rcmp(forms, "", HashMap::new())
        } else {
            xar_st_m_rs(src, forms, lang, None)
        }
    }
}

/// True when none of `needles` occurs in `hay`.
// local
fn xar_t21a_has_none(hay: String, needles: Val) -> bool {
    if needles.is_none() {
        true
    } else if al_truthy(&(xar_str_contains_p(hay, head(needles)))) {
        None
    } else {
        xar_t21a_has_none(hay, tail(needles))
    }
}

/// Compile and execute a rendered Go program with a custom `main` driver body, reporting `[SKIP]` if `go` is absent.
// local
// !caps: (!io !fs !exec)
fn xar_t21a_run_go(td: Val, tag: String, src: String, driver: String, want: String) -> bool {
    let gob = xar_which_cached("go", concat(td, "/x"));
    if (gob == "") {
        xar_skip("go", concat(tag, " go build"), concat(td, "/x"));
        true
    } else {
        let pkg_line = "package alien\n";
        let pos = string_find(src, pkg_line, 0);
        let hdr = concat("package main\nimport \"fmt\"\nfunc main() { ", driver, " }\n");
        let full = if (pos >= 0) {
            concat((&src[0..pos] /* approximate: byte-string sub, panics off a UTF-8 boundary */), hdr, (&src[al_wrap((pos + pkg_line.len()))..src.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
        } else {
            src
        };
        let gp = xar_path_join(td, concat(tag, "_main.go"));
        let bin = xar_path_join(td, concat(tag, "_bin"));
        write_file(gp, full);
        let bres = sys_exec(vec![gob, "build", "-o", bin, gp], "");
        xar_safe_unlink(gp);
        if (!(head(bres) == 0)) {
            xar_safe_unlink(bin);
            None
        } else {
            let rres = sys_exec(vec![bin], "");
            xar_safe_unlink(bin);
            ((head(rres) == 0) && (xar_trim(head(tail(rres))) == want))
        }
    }
}

/// Run `tsc --noEmit` on `ts` when `tsc` is installed, reporting `[SKIP]` otherwise.
// local
// !caps: (!io !fs !exec)
fn xar_t21a_check_tsc(td: Val, stem: String, ts: String) -> bool {
    let tsc = xar_which_cached("tsc", td);
    if (tsc == "") {
        xar_skip("tsc", concat("t21a ", stem, " ts"), concat(td, "/x"));
        true
    } else {
        let fp = xar_path_join(td, concat(stem, ".ts"));
        write_file(fp, ts);
        let r = sys_exec(vec![tsc, "--noEmit", "--strict", "--target", "ES2022", fp], "");
        xar_safe_unlink(fp);
        (head(r) == 0)
    }
}

/// Run `swiftc -parse` when `swiftc` is installed, reporting `[SKIP]` otherwise.
// local
// !caps: (!io !fs !exec)
fn xar_t21a_check_swift(td: Val, stem: String, code: String) -> bool {
    let sw = xar_which_cached("swiftc", td);
    if (sw == "") {
        xar_skip("swiftc", concat("t21a ", stem, " swift"), concat(td, "/x"));
        true
    } else {
        let fp = xar_path_join(td, concat(stem, ".swift"));
        write_file(fp, code);
        let r = sys_exec(vec![sw, "-parse", fp], "");
        xar_safe_unlink(fp);
        (head(r) == 0)
    }
}

/// Run `kotlinc` when installed, reporting `[SKIP]` otherwise.
// local
// !caps: (!io !fs !exec)
fn xar_t21a_check_kotlin(td: Val, stem: String, code: String) -> bool {
    let kt = xar_which_cached("kotlinc", td);
    if (kt == "") {
        xar_skip("kotlinc", concat("t21a ", stem, " kotlin"), concat(td, "/x"));
        true
    } else {
        let fp = xar_path_join(td, concat(stem, ".kt"));
        let jar = xar_path_join(td, concat(stem, ".jar"));
        write_file(fp, code);
        let r = sys_exec(vec![kt, fp, "-d", jar], "");
        xar_safe_unlink(fp);
        xar_safe_unlink(jar);
        (head(r) == 0)
    }
}

/// Canonical Section 2.1 / 8.2 newtype fixture covering primitive, custom-field, string, heap, affine, refined, and generic
/// newtypes, plus a `&Scores` borrow of a plain heap newtype.
// local
fn xar_t21a_fixture_src() -> String {
    concat("(newtype UserId i64)\n", "(newtype Price f64 amount)\n", "(newtype Name str)\n", "(newtype Scores (vec i64))\n", "(newtype Buf (!vec i64))\n", "(newtype Port (i64 p (and (>= p 1) (<= p 65535))))\n", "(newtype (Tagged a) a)\n", "(def add-ids ((a UserId) (b UserId)) -> UserId\n", "  (make-userid (+ (userid-val a) (userid-val b))))\n", "(def bump-price ((p Price)) -> f64\n", "  (f64+ (price-amount p) 1.5))\n", "(def unwrap-tag ((t (Tagged i64))) -> i64\n", "  (tagged-val t))\n", "(def first-score ((s &Scores)) -> i64\n", "  (if (> (vec-len (scores-val s)) 0) 1 0))\n", "(def run-nt () -> i64\n", "  (+ (userid-val (add-ids (make-userid 20) (make-userid 22)))\n", "     (unwrap-tag (make-tagged 0))))\n")
}

/// Check exact Section 8.2 text expectations and absence of broken `newtype(` calls across all 9 views.
// local
fn xar_t21a_text_ok(py: String, js: String, ts: String, rs: String, go: String, cpp: String, sw: String, kt: String, erl: String) -> bool {
    let no_broken = vec!["newtype(", "al_toplevel"];
    if al_truthy(&(xar_t15_test_has_list(
            py,
            vec![
                "from typing import Any, NewType",
                "UserId = NewType(\"UserId\", int)",
                "Price = NewType(\"Price\", float)",
                "UserId("
            ]
        ))) {
        if al_truthy(&(xar_t21a_has_none(py, no_broken))) {
            if al_truthy(&(xar_t15_test_has_list(js, vec!["@typedef {bigint} UserId", "@typedef {number} Price"]))) {
                if al_truthy(&(xar_t21a_has_none(js, no_broken))) {
                    if al_truthy(&(xar_t15_test_has_list(
                            ts,
                            vec![
                                "type UserId = bigint & { readonly __brand: \"UserId\" };",
                                "type Price = number & { readonly __brand: \"Price\" };",
                                "type Tagged<A> = A & { readonly __brand: \"Tagged\" };",
                                "as UserId)",
                                "as bigint)"
                            ]
                        ))) {
                        if al_truthy(&(xar_t21a_has_none(ts, no_broken))) {
                            if al_truthy(&(xar_t15_test_has_list(
                                    rs,
                                    vec![
                                        "#[repr(transparent)]\n#[derive(Clone, Copy, Debug, PartialEq, Eq, Hash)]\npub struct UserId(pub i64);",
                                        "#[repr(transparent)]\n#[derive(Clone, Copy, Debug, PartialEq)]\npub struct Price(pub f64);",
                                        "#[repr(transparent)]\n#[derive(Clone, Debug, PartialEq, Eq, Hash)]\npub struct Name(pub String);",
                                        "#[repr(transparent)]\n#[derive(Clone, Debug, PartialEq)]\npub struct Scores(pub Vec<i64>);",
                                        "#[repr(transparent)]\n#[derive(Debug)]\npub struct Buf(pub Vec<i64>);",
                                        "#[repr(transparent)]\n#[derive(Clone, Debug, PartialEq)]\npub struct Tagged<A>(pub A);",
                                        "pub fn first_score(s: &Scores) -> i64",
                                        "UserId(",
                                        ".0"
                                    ]
                                ))) {
                                if al_truthy(&(xar_t21a_has_none(rs, no_broken))) {
                                    if al_truthy(&(xar_t15_test_has_list(
                                            go,
                                            vec![
                                                "type UserId int64",
                                                "type Price float64",
                                                "type Tagged[A any] struct{ Val A }",
                                                "UserId(",
                                                "int64(",
                                                ".Val"
                                            ]
                                        ))) {
                                        if al_truthy(&(xar_t21a_has_none(go, no_broken))) {
                                            if al_truthy(&(xar_t15_test_has_list(
                                                    cpp,
                                                    vec![
                                                        "struct UserId { int64_t val; bool operator==(const UserId&) const = default; };",
                                                        "struct Price { double amount; bool operator==(const Price&) const = default; };",
                                                        "struct Tagged { A val; bool operator==(const Tagged&) const = default; };",
                                                        "UserId{",
                                                        ".val",
                                                        ".amount"
                                                    ]
                                                ))) {
                                                if al_truthy(&(xar_t21a_has_none(cpp, no_broken))) {
                                                    if al_truthy(&(xar_t15_test_has_list(
                                                            sw,
                                                            vec![
                                                                "struct UserId: Hashable { var val: Int64 }",
                                                                "struct Price: Equatable { var amount: Double }",
                                                                "struct Tagged<A> { var val: A }",
                                                                "UserId(val: ",
                                                                ".val",
                                                                ".amount"
                                                            ]
                                                        ))) {
                                                        if al_truthy(&(xar_t21a_has_none(sw, no_broken))) {
                                                            if al_truthy(&(xar_t15_test_has_list(
                                                                    kt,
                                                                    vec![
                                                                        "@JvmInline value class UserId(val `val`: Long)",
                                                                        "@JvmInline value class Price(val amount: Double)",
                                                                        "@JvmInline value class Tagged<A>(val `val`: A)",
                                                                        "UserId(",
                                                                        ".`val`",
                                                                        ".amount"
                                                                    ]
                                                                ))) {
                                                                if al_truthy(&(xar_t21a_has_none(kt, no_broken))) {
                                                                    if al_truthy(&(xar_t15_test_has_list(
                                                                            erl,
                                                                            vec!["-opaque userid() :: integer().", "-opaque price() :: float().", "-opaque tagged(A) :: A."]
                                                                        ))) {
                                                                        xar_t21a_has_none(erl, no_broken)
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
        }
    } else {
        None
    }
}

/// Run live toolchain compilation/execution checks on all 9 rendered views + compact verbatim + `->>` mirror.
// !caps: (!io !fs !exec !try)
pub fn xar_t21a_test_run(td: Val) -> bool {
    let src = xar_t21a_fixture_src();
    let py = xar_t21a_test_render(src, "py");
    let js = xar_t21a_test_render(src, "js");
    let ts = xar_t21a_test_render(src, "ts");
    let rs = xar_t21a_test_render(src, "rust");
    let go = xar_t21a_test_render(src, "go");
    let cpp = xar_t21a_test_render(src, "cpp");
    let sw = xar_t21a_test_render(src, "swift");
    let kt = xar_t21a_test_render(src, "kotlin");
    let erl = xar_t21a_test_render(src, "erl");
    let csrc = xar_t21a_test_render(src, "compact-src");
    let cast = xar_t21a_test_render(src, "compact-ast");
    let txt_ok = xar_t21a_text_ok(py, js, ts, rs, go, cpp, sw, kt, erl);
    let cmp_ok = if al_truthy(&(xar_t15_test_has_list(csrc, vec!["(newtype UserId i64)", "(make-userid 20)", "(userid-val a)"]))) {
        xar_t15_test_has_list(cast, vec!["(newtype userid i64)", "(make-userid 20)", "(userid-val a)"])
    } else {
        None
    };
    let th_ok = if al_truthy(&(xar_thread_bad_head_p("newtype"))) {
        if al_truthy(&(xar_thread_bad_head_p("pack-dyn"))) {
            if al_truthy(&(xar_thread_bad_head_p("quasiquote"))) {
                if al_truthy(&(xar_thread_bad_head_p("unquote"))) {
                    if al_truthy(&(xar_thread_bad_head_p("unquote-splicing"))) {
                        xar_thread_bad_head_p("defmacro")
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
    let py_ok = xar_st_run_py(td, "t21a py", py, "print(run_nt())", "42");
    let js_ok = xar_st_run_js(td, "t21a js", js, "console.log(runNt().toString());", "42");
    let ts_ok = xar_t21a_check_tsc(td, "t21a_nt", ts);
    let rs_ok = xar_st_run_rust(td, "t21a_rs", rs, "fn main() { println!(\"{}\", run_nt()); }\n", "42");
    let go_ok = xar_t21a_run_go(td, "t21ant", go, "fmt.Println(runNt())", "42");
    let cpp_ok = xar_st_run_cpp_one(
        td,
        "t21a_cpp",
        cpp,
        "#include <iostream>\nint main() { std::cout << run_nt() << \"\\n\"; return 0; }\n",
        "42"
    );
    let erl_ok = xar_st_run_erl(td, "t21a erl", erl, "alien_mod:run_nt()", "42");
    let sw_ok = if al_truthy(&(xar_st_sk_balanced_p(sw))) {
        xar_t21a_check_swift(td, "t21a_nt", sw)
    } else {
        None
    };
    let kt_ok = if al_truthy(&(xar_st_sk_balanced_p(kt))) {
        xar_t21a_check_kotlin(td, "t21a_nt", kt)
    } else {
        None
    };
    let all_ok = if al_truthy(&(txt_ok)) {
        if al_truthy(&(cmp_ok)) {
            if al_truthy(&(th_ok)) {
                if al_truthy(&(py_ok)) {
                    if al_truthy(&(js_ok)) {
                        if al_truthy(&(ts_ok)) {
                            if al_truthy(&(rs_ok)) {
                                if al_truthy(&(go_ok)) {
                                    if al_truthy(&(cpp_ok)) {
                                        (if al_truthy(&(erl_ok)) { (if al_truthy(&(sw_ok)) { kt_ok } else { None }) } else { None })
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
    xar_st_report(
        "t21a-newtype-all-targets",
        all_ok,
        if al_truthy(&(all_ok)) {
            "all 9 targets + compact verbatim + Rust derives + Go u.Val + Kotlin value class + live toolchain checks ok"
        } else {
            concat("txt=", txt_ok.to_string(), " cmp=", cmp_ok.to_string(), " th=", th_ok.to_string(), " py=", py_ok.to_string(), " js=", js_ok.to_string(), " ts=", ts_ok.to_string(), " rs=", rs_ok.to_string(), " go=", go_ok.to_string(), " cpp=", cpp_ok.to_string(), " erl=", erl_ok.to_string(), " sw=", sw_ok.to_string(), " kt=", kt_ok.to_string())
        }
    )
}

