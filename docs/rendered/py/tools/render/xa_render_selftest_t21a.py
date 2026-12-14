# [Alien pure view (python) | 9 fns, 0 structs | 5 effectful]
# effects: sys-exec=5
from __future__ import annotations
# Alien semantics helpers used below
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)
def al_bool(x): return True if x else None  # Alien predicates return True or None (nil)
def al_num_eq(a, b): return type(a) is type(b) and type(a) in (int, float) and a == b  # =: strict numeric equality (bool != int, int != float)
def al_equal(a, b):  # equal: structural (bool != int, int != float, NaN != NaN, type-exact dict keys); returns True or None
    if (a is None or a is False) and (b is None or b is False): return True
    if type(a) is not type(b): return None
    if type(a) is float: return True if a == b else None
    if isinstance(a, (list, tuple)): return True if len(a) == len(b) and all(al_equal(x, y) is True for x, y in zip(a, b)) else None
    if isinstance(a, dict):
        if len(a) != len(b): return None
        bm = {(type(bk), bk): (bk, bv) for bk, bv in b.items()}
        for k, v in a.items():
            hit = bm.get((type(k), k))
            if hit is None or al_equal(k, hit[0]) is not True or al_equal(v, hit[1]) is not True: return None
        return True
    if hasattr(a, "__dataclass_fields__"): return True if all(al_equal(getattr(a, f), getattr(b, f)) is True for f in a.__dataclass_fields__) else None
    return True if (a is b or a == b) else None
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Render Alien source string `src` to `lang` (`compact-src` / `compact-ast` supported).
# local
def xar_t21a_test_render(src: str, lang: str) -> str:
    pres = xar_parse_lisp(src)
    if (head(pres) is None):
        raise RuntimeError(("t21a-test parse error: " + tail(pres)))
    else:
        forms = tail(pres)
        if al_equal(lang, "compact-src"):
            return xar_st_m_rcmp_src(src, forms, {})
        elif al_equal(lang, "compact-ast"):
            return xar_st_m_rcmp(forms, "", {})
        else:
            return xar_st_m_rs(src, forms, lang, None)

# True when none of `needles` occurs in `hay`.
# local
def xar_t21a_has_none(hay: str, needles) -> bool:
    if (needles is None):
        return True
    elif al_truthy(xar_str_contains_p(hay, head(needles))):
        return None
    else:
        return xar_t21a_has_none(hay, tail(needles))

# Compile and execute a rendered Go program with a custom `main` driver body, reporting `[SKIP]` if `go` is absent.
# local
# !caps: (!io !fs !exec)
def xar_t21a_run_go(td, tag: str, src: str, driver: str, want: str) -> bool:
    gob = xar_which_cached("go", (td + "/x"))
    if al_equal(gob, ""):
        xar_skip("go", (tag + " go build"), (td + "/x"))
        return True
    else:
        pkg_line = "package alien\n"
        pos = string_find(src, pkg_line, 0)
        hdr = ("package main\nimport \"fmt\"\nfunc main() { " + driver + " }\n")
        full = (
            (al_sub(src, 0, pos) + hdr + al_sub(src, al_wrap((pos + al_len(pkg_line))), al_len(src)))
            if (pos >= 0)
            else src
        )
        gp = xar_path_join(td, (tag + "_main.go"))
        bin = xar_path_join(td, (tag + "_bin"))
        write_file(gp, full)
        bres = sys_exec([gob, "build", "-o", bin, gp], "")
        xar_safe_unlink(gp)
        if (not al_num_eq(head(bres), 0)):
            xar_safe_unlink(bin)
            return None
        else:
            rres = sys_exec([bin], "")
            xar_safe_unlink(bin)
            return (al_bool(al_num_eq(head(rres), 0)) and al_equal(xar_trim(head(tail(rres))), want))

# Run `tsc --noEmit` on `ts` when `tsc` is installed, reporting `[SKIP]` otherwise.
# local
# !caps: (!io !fs !exec)
def xar_t21a_check_tsc(td, stem: str, ts: str) -> bool:
    tsc = xar_which_cached("tsc", td)
    if al_equal(tsc, ""):
        xar_skip("tsc", ("t21a " + stem + " ts"), (td + "/x"))
        return True
    else:
        fp = xar_path_join(td, (stem + ".ts"))
        write_file(fp, ts)
        r = sys_exec([tsc, "--noEmit", "--strict", "--target", "ES2022", fp], "")
        xar_safe_unlink(fp)
        return al_bool(al_num_eq(head(r), 0))

# Run `swiftc -parse` when `swiftc` is installed, reporting `[SKIP]` otherwise.
# local
# !caps: (!io !fs !exec)
def xar_t21a_check_swift(td, stem: str, code: str) -> bool:
    sw = xar_which_cached("swiftc", td)
    if al_equal(sw, ""):
        xar_skip("swiftc", ("t21a " + stem + " swift"), (td + "/x"))
        return True
    else:
        fp = xar_path_join(td, (stem + ".swift"))
        write_file(fp, code)
        r = sys_exec([sw, "-parse", fp], "")
        xar_safe_unlink(fp)
        return al_bool(al_num_eq(head(r), 0))

# Run `kotlinc` when installed, reporting `[SKIP]` otherwise.
# local
# !caps: (!io !fs !exec)
def xar_t21a_check_kotlin(td, stem: str, code: str) -> bool:
    kt = xar_which_cached("kotlinc", td)
    if al_equal(kt, ""):
        xar_skip("kotlinc", ("t21a " + stem + " kotlin"), (td + "/x"))
        return True
    else:
        fp = xar_path_join(td, (stem + ".kt"))
        jar = xar_path_join(td, (stem + ".jar"))
        write_file(fp, code)
        r = sys_exec([kt, fp, "-d", jar], "")
        xar_safe_unlink(fp)
        xar_safe_unlink(jar)
        return al_bool(al_num_eq(head(r), 0))

# Canonical Section 2.1 / 8.2 newtype fixture covering primitive, custom-field, string, heap, affine, refined, and generic
# newtypes, plus a `&Scores` borrow of a plain heap newtype.
# local
def xar_t21a_fixture_src() -> str:
    return ("(newtype UserId i64)\n" + "(newtype Price f64 amount)\n" + "(newtype Name str)\n" + "(newtype Scores (vec i64))\n" + "(newtype Buf (!vec i64))\n" + "(newtype Port (i64 p (and (>= p 1) (<= p 65535))))\n" + "(newtype (Tagged a) a)\n" + "(def add-ids ((a UserId) (b UserId)) -> UserId\n" + "  (make-userid (+ (userid-val a) (userid-val b))))\n" + "(def bump-price ((p Price)) -> f64\n" + "  (f64+ (price-amount p) 1.5))\n" + "(def unwrap-tag ((t (Tagged i64))) -> i64\n" + "  (tagged-val t))\n" + "(def first-score ((s &Scores)) -> i64\n" + "  (if (> (vec-len (scores-val s)) 0) 1 0))\n" + "(def run-nt () -> i64\n" + "  (+ (userid-val (add-ids (make-userid 20) (make-userid 22)))\n" + "     (unwrap-tag (make-tagged 0))))\n")

# Check exact Section 8.2 text expectations and absence of broken `newtype(` calls across all 9 views.
# local
def xar_t21a_text_ok(py: str, js: str, ts: str, rs: str, go: str, cpp: str, sw: str, kt: str, erl: str) -> bool:
    no_broken = ["newtype(", "al_toplevel"]
    return (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                (
                                                    (
                                                        (
                                                            (
                                                                (
                                                                    (
                                                                        xar_t21a_has_none(erl, no_broken)
                                                                        if al_truthy(xar_t15_test_has_list(
                                                                            erl,
                                                                            ["-opaque userid() :: integer().", "-opaque price() :: float().", "-opaque tagged(A) :: A."]
                                                                        ))
                                                                        else None
                                                                    )
                                                                    if al_truthy(xar_t21a_has_none(kt, no_broken))
                                                                    else None
                                                                )
                                                                if al_truthy(xar_t15_test_has_list(
                                                                    kt,
                                                                    [
                                                                        "@JvmInline value class UserId(val `val`: Long)",
                                                                        "@JvmInline value class Price(val amount: Double)",
                                                                        "@JvmInline value class Tagged<A>(val `val`: A)",
                                                                        "UserId(",
                                                                        ".`val`",
                                                                        ".amount"
                                                                    ]
                                                                ))
                                                                else None
                                                            )
                                                            if al_truthy(xar_t21a_has_none(sw, no_broken))
                                                            else None
                                                        )
                                                        if al_truthy(xar_t15_test_has_list(
                                                            sw,
                                                            [
                                                                "struct UserId: Hashable { var val: Int64 }",
                                                                "struct Price: Equatable { var amount: Double }",
                                                                "struct Tagged<A> { var val: A }",
                                                                "UserId(val: ",
                                                                ".val",
                                                                ".amount"
                                                            ]
                                                        ))
                                                        else None
                                                    )
                                                    if al_truthy(xar_t21a_has_none(cpp, no_broken))
                                                    else None
                                                )
                                                if al_truthy(xar_t15_test_has_list(
                                                    cpp,
                                                    [
                                                        "struct UserId { int64_t val; bool operator==(const UserId&) const = default; };",
                                                        "struct Price { double amount; bool operator==(const Price&) const = default; };",
                                                        "struct Tagged { A val; bool operator==(const Tagged&) const = default; };",
                                                        "UserId{",
                                                        ".val",
                                                        ".amount"
                                                    ]
                                                ))
                                                else None
                                            )
                                            if al_truthy(xar_t21a_has_none(go, no_broken))
                                            else None
                                        )
                                        if al_truthy(xar_t15_test_has_list(
                                            go,
                                            [
                                                "type UserId int64",
                                                "type Price float64",
                                                "type Tagged[A any] struct{ Val A }",
                                                "UserId(",
                                                "int64(",
                                                ".Val"
                                            ]
                                        ))
                                        else None
                                    )
                                    if al_truthy(xar_t21a_has_none(rs, no_broken))
                                    else None
                                )
                                if al_truthy(xar_t15_test_has_list(
                                    rs,
                                    [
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
                                ))
                                else None
                            )
                            if al_truthy(xar_t21a_has_none(ts, no_broken))
                            else None
                        )
                        if al_truthy(xar_t15_test_has_list(
                            ts,
                            [
                                "type UserId = bigint & { readonly __brand: \"UserId\" };",
                                "type Price = number & { readonly __brand: \"Price\" };",
                                "type Tagged<A> = A & { readonly __brand: \"Tagged\" };",
                                "as UserId)",
                                "as bigint)"
                            ]
                        ))
                        else None
                    )
                    if al_truthy(xar_t21a_has_none(js, no_broken))
                    else None
                )
                if al_truthy(xar_t15_test_has_list(js, ["@typedef {bigint} UserId", "@typedef {number} Price"]))
                else None
            )
            if al_truthy(xar_t21a_has_none(py, no_broken))
            else None
        )
        if al_truthy(xar_t15_test_has_list(
            py,
            [
                "from typing import Any, NewType",
                "UserId = NewType(\"UserId\", int)",
                "Price = NewType(\"Price\", float)",
                "UserId("
            ]
        ))
        else None
    )

# Run live toolchain compilation/execution checks on all 9 rendered views + compact verbatim + `->>` mirror.
# !caps: (!io !fs !exec !try)
def xar_t21a_test_run(td) -> bool:
    src = xar_t21a_fixture_src()
    py = xar_t21a_test_render(src, "py")
    js = xar_t21a_test_render(src, "js")
    ts = xar_t21a_test_render(src, "ts")
    rs = xar_t21a_test_render(src, "rust")
    go = xar_t21a_test_render(src, "go")
    cpp = xar_t21a_test_render(src, "cpp")
    sw = xar_t21a_test_render(src, "swift")
    kt = xar_t21a_test_render(src, "kotlin")
    erl = xar_t21a_test_render(src, "erl")
    csrc = xar_t21a_test_render(src, "compact-src")
    cast = xar_t21a_test_render(src, "compact-ast")
    txt_ok = xar_t21a_text_ok(py, js, ts, rs, go, cpp, sw, kt, erl)
    cmp_ok = (
        xar_t15_test_has_list(cast, ["(newtype userid i64)", "(make-userid 20)", "(userid-val a)"])
        if al_truthy(xar_t15_test_has_list(csrc, ["(newtype UserId i64)", "(make-userid 20)", "(userid-val a)"]))
        else None
    )
    th_ok = (
        (
            (
                (
                    (
                        xar_thread_bad_head_p("defmacro")
                        if al_truthy(xar_thread_bad_head_p("unquote-splicing"))
                        else None
                    )
                    if al_truthy(xar_thread_bad_head_p("unquote"))
                    else None
                )
                if al_truthy(xar_thread_bad_head_p("quasiquote"))
                else None
            )
            if al_truthy(xar_thread_bad_head_p("pack-dyn"))
            else None
        )
        if al_truthy(xar_thread_bad_head_p("newtype"))
        else None
    )
    py_ok = xar_st_run_py(td, "t21a py", py, "print(run_nt())", "42")
    js_ok = xar_st_run_js(td, "t21a js", js, "console.log(runNt().toString());", "42")
    ts_ok = xar_t21a_check_tsc(td, "t21a_nt", ts)
    rs_ok = xar_st_run_rust(td, "t21a_rs", rs, "fn main() { println!(\"{}\", run_nt()); }\n", "42")
    go_ok = xar_t21a_run_go(td, "t21ant", go, "fmt.Println(runNt())", "42")
    cpp_ok = xar_st_run_cpp_one(
        td,
        "t21a_cpp",
        cpp,
        "#include <iostream>\nint main() { std::cout << run_nt() << \"\\n\"; return 0; }\n",
        "42"
    )
    erl_ok = xar_st_run_erl(td, "t21a erl", erl, "alien_mod:run_nt()", "42")
    sw_ok = (xar_t21a_check_swift(td, "t21a_nt", sw) if al_truthy(xar_st_sk_balanced_p(sw)) else None)
    kt_ok = (xar_t21a_check_kotlin(td, "t21a_nt", kt) if al_truthy(xar_st_sk_balanced_p(kt)) else None)
    all_ok = (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        ((kt_ok if al_truthy(sw_ok) else None) if al_truthy(erl_ok) else None)
                                        if al_truthy(cpp_ok)
                                        else None
                                    )
                                    if al_truthy(go_ok)
                                    else None
                                )
                                if al_truthy(rs_ok)
                                else None
                            )
                            if al_truthy(ts_ok)
                            else None
                        )
                        if al_truthy(js_ok)
                        else None
                    )
                    if al_truthy(py_ok)
                    else None
                )
                if al_truthy(th_ok)
                else None
            )
            if al_truthy(cmp_ok)
            else None
        )
        if al_truthy(txt_ok)
        else None
    )
    return xar_st_report(
        "t21a-newtype-all-targets",
        all_ok,
        (
            "all 9 targets + compact verbatim + Rust derives + Go u.Val + Kotlin value class + live toolchain checks ok"
            if al_truthy(all_ok)
            else ("txt=" + str(txt_ok) + " cmp=" + str(cmp_ok) + " th=" + str(th_ok) + " py=" + str(py_ok) + " js=" + str(js_ok) + " ts=" + str(ts_ok) + " rs=" + str(rs_ok) + " go=" + str(go_ok) + " cpp=" + str(cpp_ok) + " erl=" + str(erl_ok) + " sw=" + str(sw_ok) + " kt=" + str(kt_ok))
        )
    )

