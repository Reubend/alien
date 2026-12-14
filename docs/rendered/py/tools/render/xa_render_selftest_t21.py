# [Alien pure view (python) | 14 fns, 0 structs | 7 effectful]
# effects: sys-exec=4
from __future__ import annotations
from collections.abc import Mapping, Sequence
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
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
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error

# Fixture exercising every Section 3.5 borrow parameter type across all 10 targets.
# local
def xar_t21b_all_types_src() -> str:
    return ("(struct Pt (x i64))\n" + "(struct Buf (raw i64))\n" + "(def- sum-i64 ((p &i64-vec) (i i64)) -> i64 (+ (i64-vec-sum p) (i64-vec-ref p i)))\n" + "(def rd ((v (&vec i64)) (pts (&vec Pt)) (m (&map str i64)) (p &i64-vec) (u &u8-vec) (i32v &i32-vec)\n" + "         (f64v &f64-vec) (f32v &f32-vec) (s &strbuf) (r (&record (:k i64))) (b &Buf)) -> i64\n" + "  (+ (len v) (+ (sum-i64 p 0) (len pts))))\n" + "(def caller () -> i64\n" + "  (let* (((p !i64-vec) (i64-vec-from-list '(1 2 3))))\n" + "    (sum-i64 p 1)))\n")

# Self-contained runnable fixture exercising borrowed `&vec`, `&i64-vec`, re-lending, slice indexing, and `par-let`.
# local
def xar_t21b_live_src() -> str:
    return ("(def- pick-i64 ((p &i64-vec) (i i64)) -> i64 (+ (i64-vec-ref p 0) (i64-vec-ref p i)))\n" + "(def- relend-slice ((p &i64-vec) (v (&vec i64))) -> i64\n" + "  (+ (pick-i64 p 2) (vec-ref v 1)))\n" + "(def run-bor () -> i64\n" + "  (let* (((p !i64-vec) (i64-vec-make 3 10))\n" + "         ((v (!vec i64)) (vec 7 8)))\n" + "    (par-let ((a (relend-slice p v)) (c (pick-i64 p 1)))\n" + "      (+ a c))))\n")

# Rust-specific live fixture verifying `i64-vec-sum`, negative literal/runtime slice indices, `match` binder
# shadowing of a borrowed param, `&Buf` lending, re-lending, and `par-let` under `rustc`.
# local
def xar_t21b_rust_extra_src() -> str:
    return ("(struct Buf (tag i64))\n" + "(data OptVec (NoVec) (OneVec (v i64-vec)))\n" + "(def- sum-slice ((p &i64-vec) (i i64)) -> i64 (+ (i64-vec-sum p) (i64-vec-ref p i)))\n" + "(def- last-el ((p &i64-vec)) -> i64 (i64-vec-ref p -1))\n" + "(def- shadow-match ((p &i64-vec) (o OptVec)) -> i64\n" + "  (match o ((OneVec p) (sum-slice p -1)) (NoVec (sum-slice p 0))))\n" + "(def- relend-buf ((p &i64-vec) (b &Buf)) -> i64 (+ (sum-slice p -1) (match b ((Buf tag) tag))))\n" + "(def run-rs-bor () -> i64\n" + "  (let* (((p !i64-vec) (i64-vec-make 3 10))\n" + "         (q (i64-vec-make 2 4))\n" + "         (b (make-buf 5)))\n" + "    (par-let ((a (relend-buf p b))\n" + "              (c (last-el p))\n" + "              (d (shadow-match p (OneVec q))))\n" + "      (+ a (+ c d)))))\n")

# Go-runnable live fixture using `len` / `i64-vec-len` + re-lending + `par-let` (`alLen` returns typed `int64` in Go).
# local
def xar_t21b_go_live_src() -> str:
    return ("(def- len-slice ((p &i64-vec)) -> i64 (i64-vec-len p))\n" + "(def- relend-go ((p &i64-vec) (v (&vec i64))) -> i64 (+ (len-slice p) (len v)))\n" + "(def run-go-bor ((p !i64-vec) (v (!vec i64))) -> i64\n" + "  (par-let ((a (relend-go p v)) (c (len-slice p)))\n" + "    (+ a c)))\n")

# Check Python, TypeScript, Rust, and C++20 rendered text for every Section 3.5 borrow spelling.
# local
def xar_t21b_chk_primary(py: str, ts: str, rs: str, cpp: str) -> bool:
    return (
        (
            (
                xar_has_all(
                    cpp,
                    "const std::vector<int64_t>& v",
                    "const std::vector<Pt>& pts",
                    "const std::unordered_map<std::string, int64_t>& m",
                    "const std::vector<int64_t>& p",
                    "const std::vector<uint8_t>& u",
                    "const std::vector<int32_t>& i32v",
                    "const std::vector<double>& f64v",
                    "const std::vector<float>& f32v",
                    "const Strbuf& s",
                    "const AlMap& /* record {",
                    "const Buf& b"
                )
                if al_truthy(xar_has_all(
                    rs,
                    "v: &[i64]",
                    "pts: &[Pt]",
                    "m: &HashMap<String, i64>",
                    "p: &[i64]",
                    "u: &[u8]",
                    "i32v: &[i32]",
                    "f64v: &[f64]",
                    "f32v: &[f32]",
                    "s: &Strbuf",
                    "r: &HashMap<Val, Val> /* record {",
                    "b: &Buf",
                    "al_vec_ref(p, i)",
                    "fn al_vec_ref<T: Clone>(v: impl AsRef<[T]>, i: i64)",
                    "sum_i64(p, 0)",
                    "sum_i64(&p, 1)"
                ))
                else None
            )
            if al_truthy(xar_has_all(
                ts,
                "v: readonly bigint[]",
                "pts: readonly Pt[]",
                "m: ReadonlyMap<string, bigint>",
                "p: readonly bigint[]",
                "u: Readonly<Uint8Array>",
                "i32v: Readonly<Int32Array>",
                "f64v: Readonly<Float64Array>",
                "f32v: Readonly<Float32Array>",
                "s: Readonly<Strbuf>",
                "Readonly<AlRecord<{ \":k\": bigint }>>",
                "b: Readonly<Buf>"
            ))
            else None
        )
        if al_truthy(xar_has_all(
            py,
            "from collections.abc import Mapping, Sequence",
            "v: Sequence[int]",
            "pts: Sequence[Pt]",
            "m: Mapping[str, int]",
            "p: Sequence[int]",
            "u: Sequence[int]",
            "i32v: Sequence[int]",
            "f64v: Sequence[float]",
            "f32v: Sequence[float]",
            "s: Strbuf",
            "b: Buf"
        ))
        else None
    )

# Check Go, Swift, Kotlin, Erlang, and compact rendered text for every Section 3.5 borrow spelling.
# local
def xar_t21b_chk_secondary(go_s: str, sw: str, kt: str, erl: str, cpt: str) -> bool:
    return (
        (
            (
                (
                    (
                        al_bool((not (head(xar_parse_lisp(cpt)) is None)))
                        if al_truthy(xar_has_all(
                            cpt,
                            "(&vec i64)",
                            "(&vec Pt)",
                            "(&map str i64)",
                            "&i64-vec",
                            "&u8-vec",
                            "&i32-vec",
                            "&f64-vec",
                            "&f32-vec",
                            "&strbuf",
                            "(&record (:k i64))",
                            "&Buf"
                        ))
                        else None
                    )
                    if al_truthy(xar_has_all(
                        erl,
                        "% &borrow:",
                        "list(integer())",
                        "list(pt())",
                        "#{string() => integer()}",
                        "list(float())",
                        "strbuf()",
                        "buf()"
                    ))
                    else None
                )
                if al_truthy(xar_has_all(
                    kt,
                    "v: List<Long>",
                    "pts: List<Pt>",
                    "m: Map<String, Long>",
                    "p: LongArray",
                    "u: ByteArray",
                    "i32v: IntArray",
                    "f64v: DoubleArray",
                    "f32v: FloatArray",
                    "s: Strbuf",
                    "b: Buf"
                ))
                else None
            )
            if al_truthy(xar_has_all(
                sw,
                "_ v: [Int64]",
                "_ pts: [Pt]",
                "_ m: [String: Int64]",
                "_ p: [Int64]",
                "_ u: [UInt8]",
                "_ i32v: [Int32]",
                "_ f64v: [Double]",
                "_ f32v: [Float]",
                "_ s: Strbuf",
                "_ b: Buf"
            ))
            else None
        )
        if al_truthy(xar_has_all(
            go_s,
            "// &borrow:",
            "v []int64",
            "pts []Pt",
            "m map[string]int64",
            "p []int64",
            "u []uint8",
            "i32v []int32",
            "f64v []float64",
            "f32v []float32",
            "s Strbuf",
            "r map[any]any /* record {",
            "b Buf"
        ))
        else None
    )

# Compile and run the live C++20 borrow fixture under `g++ -std=c++20`, or emit `[SKIP]` if absent.
# local
# !caps: (!io !fs !exec)
def xar_t21b_run_cpp(td, cpp: str, want: str) -> bool:
    gp = xar_which_cached("g++", td)
    if al_equal(gp, ""):
        xar_skip("g++", "t21b-borrows g++ -std=c++20", (td + "/x"))
        return True
    else:
        src = xar_path_join(td, "t21b_bor.cpp")
        exe = xar_path_join(td, "t21b_bor_cpp")
        drv = "\n#include <iostream>\nint main() { std::cout << run_bor() << \"\\n\"; return 0; }\n"
        _w = write_file(src, (cpp + drv))
        cr = sys_exec([gp, "-std=c++20", "-O1", "-o", exe, src], "")
        xar_safe_unlink(src)
        if (not al_num_eq(head(cr), 0)):
            print(("  t21b-borrows g++: " + xar_trim(nth(2, cr))))
            return None
        else:
            rr = sys_exec([exe], "")
            xar_safe_unlink(exe)
            if (al_num_eq(head(rr), 0) and al_equal(xar_trim(head(tail(rr))), want)):
                return True
            else:
                print(("  t21b-borrows cpp run: got=" + xar_trim(head(tail(rr))) + " want=" + want))
                return None

# C++20 fixture whose borrowed element types carry their own record/length comments inside template arguments.
# local
def xar_t21b_cpp_nested_src() -> str:
    return ("(def- mk-k ((k i64)) -> (record (:k i64)) (map ':k k))\n" + "(def- nrec ((rs (&vec (record (:k i64))))) -> i64 (+ (len rs) (get (vec-ref rs 0) ':k)))\n" + "(def- nrec1 ((r (&record (:k i64)))) -> i64 (get r ':k))\n" + "(def- nopt ((os (&vec (? (record (:k i64)))))) -> i64 (len os))\n" + "(def- nlen ((vv (&vec (vec i64 3)))) -> i64 (len vv))\n" + "(def- nkey ((m (&map (record (:k i64)) i64))) -> i64 (len m))\n" + "(def- nfns ((fs (&vec (fn ((record (:k i64))) i64)))) -> i64 (len fs))\n" + "(def- nfix ((v (&vec i64 3))) -> i64 (len v))\n" + "(def run-bor () -> i64\n" + "  (let* (((rs (vec (record (:k i64)))) (vec (mk-k 5) (mk-k 6))))\n" + "    (+ (nrec rs) (nrec1 (mk-k 3)))))\n")

# A borrowed C++20 parameter is `const T&` around the whole type: the `&` goes before a top-level trailing comment
# only, never into a nested `std::vector<AlMap /* record */>` argument (which formed `std::vector<AlMap&>`).
# local
# !caps: (!io !fs !exec)
def xar_t21b_chk_cpp_nested(td) -> bool:
    src = xar_t21b_cpp_nested_src()
    cpp = xar_st_m_rs(src, tail(xar_parse_lisp(src)), "cpp", None)
    shape_ok = (
        (
            al_bool((not al_truthy(xar_str_contains_p(cpp, "AlMap& /* record {:k: int64_t} */>")))) and
            (
                al_bool((not al_truthy(xar_str_contains_p(cpp, "AlMap& /* record {:k: int64_t} */)")))) and
                al_bool((not al_truthy(xar_str_contains_p(cpp, "int64_t>& /* len=3 */>"))))
            )
        )
        if al_truthy(xar_has_all(
            cpp,
            "const std::vector<AlMap /* record {:k: int64_t} */>& rs",
            "const AlMap& /* record {:k: int64_t} */ r",
            "const std::vector<std::optional<AlMap /* record {:k: int64_t} */>>& os",
            "const std::vector<std::vector<int64_t> /* len=3 */>& vv",
            "const std::unordered_map<AlMap /* record {:k: int64_t} */, int64_t>& m",
            "const std::vector<std::function<int64_t(AlMap /* record {:k: int64_t} */)>>& fs",
            "const std::vector<int64_t>& /* len=3 */ v"
        ))
        else None
    )
    if (not al_truthy(shape_ok)):
        print("  t21b-borrows cpp nested: a borrow `&` landed inside a template argument")
    return (xar_t21b_run_cpp(td, cpp, "10") if al_truthy(shape_ok) else None)

# Verify singleton symbol types and JSDoc docblocks containing `*/`, `/*`, `opt/*/bin`, `/*/*/`, and `/**/*/`
# are sanitized across Rust, Go, C++20, JS, and TS and pass live toolchains (`rustc`, `gofmt`, `g++`, `node`).
# local
# !caps: (!io !fs !exec)
def xar_t21b_chk_sym_cmt(td) -> bool:
    src = (";; path opt/*/bin and a/*/ globalThis.pwned = 1; //\n" + "(def sym-cmt ((a '|a*/b|) (b '|c/*d|) (c '|opt/*/bin|) (d '|/*/*/|) (e '|/**/*/|) (f '|/*/|) (g '|*/*|)) -> '|opt/*/bin| c)\n" + "(def run-bor () -> i64 (if (equal (sym-cmt '|a*/b| '|c/*d| '|opt/*/bin| '|/*/*/| '|/**/*/| '|/*/| '|*/*|) '|opt/*/bin|) 10 0))\n")
    forms = tail(xar_parse_lisp(src))
    rs = xar_st_m_rs(src, forms, "rust", None)
    go_s = xar_st_m_rs(src, forms, "go", None)
    cpp = xar_st_m_rs(src, forms, "cpp", None)
    js = xar_st_m_rs(src, forms, "js", None)
    ts = xar_st_m_rs(src, forms, "ts", None)
    txt_ok = (
        (
            (
                (
                    (
                        (
                            al_bool((not al_truthy(xar_str_contains_p(rs, "'a*/b")))) and
                            (
                                al_bool((not al_truthy(xar_str_contains_p(rs, "'c/*d")))) and
                                (
                                    al_bool((not al_truthy(xar_str_contains_p(rs, "opt/ */bin")))) and
                                    (
                                        al_bool((not al_truthy(xar_str_contains_p(js, "opt/ */bin")))) and
                                        (
                                            al_bool((not al_truthy(xar_str_contains_p(js, "a/ */")))) and
                                            al_bool((not al_truthy(xar_str_contains_p(ts, "opt/ */bin"))))
                                        )
                                    )
                                )
                            )
                        )
                        if al_truthy(xar_has_all(ts, "opt/ * /bin", "a/ * / globalThis.pwned = 1; //"))
                        else None
                    )
                    if al_truthy(xar_has_all(js, "opt/ * /bin", "a/ * / globalThis.pwned = 1; //"))
                    else None
                )
                if al_truthy(xar_has_all(cpp, "AlSym /* 'opt/ * /bin */", "AlSym /* '/ * / * / */", "AlSym /* '/ ** / * / */"))
                else None
            )
            if al_truthy(xar_has_all(go_s, "AlSym /* 'opt/ * /bin */", "AlSym /* '/ * / * / */", "AlSym /* '/ ** / * / */"))
            else None
        )
        if al_truthy(xar_has_all(
            rs,
            "Symbol /* 'a* /b */",
            "Symbol /* 'c/ *d */",
            "Symbol /* 'opt/ * /bin */",
            "Symbol /* '/ * / * / */",
            "Symbol /* '/ ** / * / */",
            "Symbol /* '/ * / */",
            "Symbol /* '* / * */"
        ))
        else None
    )
    f_js = xar_path_join(td, "t21b_symcmt.js")
    _wj = write_file(f_js, js)
    js_ok = (lambda ok, _e: ok)(*(xar_validate_js(f_js)))
    _uj = xar_safe_unlink(f_js)
    f_go = xar_path_join(td, "t21b_symcmt.go")
    _wg = write_file(f_go, go_s)
    gf_ok = (lambda ok, _e: ok)(*(xar_validate_go(f_go)))
    _ug = xar_safe_unlink(f_go)
    cpp_ok = xar_t21b_run_cpp(td, cpp, "10")
    rs_pre = "type Symbol = &'static str;\nfn sym(s: &'static str) -> Symbol { s }\n"
    rs_ok = xar_t18_st_run_rust(
        td,
        "t21b_symcmt",
        rs_pre,
        rs,
        "fn main() { println!(\"{}\", run_bor()); }\n",
        "10"
    )
    return (
        (
            ((rs_ok if al_truthy(cpp_ok) else None) if al_truthy(gf_ok) else None)
            if al_truthy(js_ok)
            else None
        )
        if al_truthy(txt_ok)
        else None
    )

# Verify record-field key comments containing overlapping `/*`/`*/` (such as `:p/*/q`, `:/*/*/`, `:/**/*/`, `:*/*`)
# use the 1-byte advance in `xar-cpp-sanitize-comment` across Rust, Go, C++20, Swift, and Kotlin and pass live toolchains.
# local
# !caps: (!io !fs !exec)
def xar_t21b_chk_rec_cmt(td) -> bool:
    src = ("(def rec-cmt ((r (record (|:p/*/q| i64) (|:/*/*/| i64) (|:/**/*/| i64) (|:*/*| i64)))) -> i64 10)\n" + "(def run-bor () -> i64 10)\n")
    forms = tail(xar_parse_lisp(src))
    rs = xar_st_m_rs(src, forms, "rust", None)
    go_s = xar_st_m_rs(src, forms, "go", None)
    cpp = xar_st_m_rs(src, forms, "cpp", None)
    sw = xar_st_m_rs(src, forms, "swift", None)
    kt = xar_st_m_rs(src, forms, "kotlin", None)
    unit_ok = (
        al_equal(xar_cpp_sanitize_comment(":p/*/q", True), ":p/ * /q") and
        (
            al_equal(xar_cpp_sanitize_comment(":/*/*/", True), ":/ * / * /") and
            (
                al_equal(xar_cpp_sanitize_comment(":/**/*/", True), ":/ ** / * /") and
                al_equal(xar_cpp_sanitize_comment(":*/*", True), ":* / *")
            )
        )
    )
    txt_ok = (
        (
            (
                (
                    (
                        (
                            (
                                al_bool((not al_truthy(xar_str_contains_p(rs, ":p/ */q")))) and
                                (
                                    al_bool((not al_truthy(xar_str_contains_p(go_s, ":p/ */q")))) and
                                    (
                                        al_bool((not al_truthy(xar_str_contains_p(cpp, ":p/ */q")))) and
                                        (
                                            al_bool((not al_truthy(xar_str_contains_p(sw, ":p/ */q")))) and
                                            al_bool((not al_truthy(xar_str_contains_p(kt, ":p/ */q"))))
                                        )
                                    )
                                )
                            )
                            if al_truthy(xar_has_all(kt, ":p/ * /q: Long", ":* / *: Long", ":* /: Long"))
                            else None
                        )
                        if al_truthy(xar_has_all(sw, ":p/ * /q: Int64", ":* / *: Int64", ":* /: Int64"))
                        else None
                    )
                    if al_truthy(xar_has_all(cpp, ":p/ * /q: int64_t", ":* / *: int64_t", ":* /: int64_t"))
                    else None
                )
                if al_truthy(xar_has_all(go_s, ":p/ * /q int64", ":* / * int64", ":* / int64"))
                else None
            )
            if al_truthy(xar_has_all(rs, ":p/ * /q: i64", ":* / *: i64", ":* /: i64"))
            else None
        )
        if al_truthy(unit_ok)
        else None
    )
    f_go = xar_path_join(td, "t21b_reccmt.go")
    _wg = write_file(f_go, go_s)
    gf_ok = (lambda ok, _e: ok)(*(xar_validate_go(f_go)))
    _ug = xar_safe_unlink(f_go)
    cpp_ok = xar_t21b_run_cpp(td, cpp, "10")
    rs_pre = "use std::collections::HashMap;\n#[derive(Clone, Eq, PartialEq, Hash)] struct Val;\n"
    rs_ok = xar_t18_st_run_rust(
        td,
        "t21b_reccmt",
        rs_pre,
        rs,
        "fn main() { println!(\"{}\", run_bor()); }\n",
        "10"
    )
    return (
        ((rs_ok if al_truthy(cpp_ok) else None) if al_truthy(gf_ok) else None)
        if al_truthy(txt_ok)
        else None
    )

# Syntax/type-check the live Swift and Kotlin borrow views when their optional compilers exist, else emit `[SKIP]`.
# local
# !caps: (!io !fs !exec)
def xar_t21b_check_swift_kotlin(td, sw: str, kt: str) -> bool:
    swb = xar_which_cached("swiftc", td)
    sw_ok = (
        (xar_skip("swiftc", "t21b-borrows swiftc", (td + "/x")), True)[-1]
        if al_equal(swb, "")
        else (
            lambda p:
                (
                    lambda _w:
                        (
                            lambda r:
                                (xar_safe_unlink(p), al_bool(al_num_eq(head(r), 0)))[-1]
                        )(sys_exec([swb, "-typecheck", p], ""))
                )(write_file(p, sw))
        )(xar_path_join(td, "t21b_bor.swift"))
    )
    ktb = xar_which_cached("kotlinc", td)
    kt_ok = (
        (xar_skip("kotlinc", "t21b-borrows kotlinc", (td + "/x")), True)[-1]
        if al_equal(ktb, "")
        else (
            lambda p:
                (
                    lambda jar:
                        (
                            lambda _w:
                                (
                                    lambda r:
                                        (xar_safe_unlink(p), xar_safe_unlink(jar), al_bool(al_num_eq(head(r), 0)))[-1]
                                )(sys_exec([ktb, p, "-d", jar], ""))
                        )(write_file(p, kt))
                )(xar_path_join(td, "t21b_bor.jar"))
        )(xar_path_join(td, "t21b_bor.kt"))
    )
    return (kt_ok if al_truthy(sw_ok) else None)

# Run live host toolchain checks on the rendered borrow views (`python3`, `node`, `tsc`, `rustc`, `g++`, `gofmt`/`go`, `erlc`, `swiftc`, `kotlinc`).
# local
# !caps: (!io !fs !exec)
def xar_t21b_check_toolchains(td, py: str, js: str, ts: str, rs: str, cpp: str, go_s: str, erl: str, sw: str, kt: str) -> bool:
    py_ok = xar_t18_st_run_py(td, "t21b-borrows", py, "print(run_bor())", "48", True)
    f_js = xar_path_join(td, "t21b_bor.js")
    _wj = write_file(f_js, js)
    js_ok = (lambda ok, _e: ok)(*(xar_validate_js(f_js)))
    _uj = xar_safe_unlink(f_js)
    ts_ok = (lambda ok, _e: ok)(*(xar_t15_test_check_tsc(td, "t21b_bor", ts)))
    rs_tail = "fn main() { println!(\"{}\", run_bor()); }\n"
    rs_ok = xar_t18_st_run_rust(td, "t21b_bor", "", rs, rs_tail, "48")
    rsx_src = xar_t21b_rust_extra_src()
    rsx_out = xar_st_m_rs(rsx_src, tail(xar_parse_lisp(rsx_src)), "rust", None)
    rsx_ok = (
        xar_t18_st_run_rust(
            td,
            "t21b_bor_extra",
            "",
            rsx_out,
            "fn main() { println!(\"{}\", run_rs_bor()); }\n",
            "67"
        )
        if al_truthy(xar_has_all(rsx_out, "sum_slice(&p_2, -1)", "al_vec_ref(p, -1)"))
        else None
    )
    cpp_ok = xar_t21b_run_cpp(td, cpp, "48")
    f_go = xar_path_join(td, "t21b_bor.go")
    _wg = write_file(f_go, go_s)
    gf_ok = (lambda ok, _e: ok)(*(xar_validate_go(f_go)))
    _ug = xar_safe_unlink(f_go)
    gox_src = xar_t21b_go_live_src()
    gox_out = xar_st_m_rs(gox_src, tail(xar_parse_lisp(gox_src)), "go", None)
    go_ok = (
        xar_t18_st_run_go(
            td,
            "t21bbor",
            gox_out,
            "fmt.Println(runGoBor([]int64{10, 20, 30}, []int64{7, 8}))",
            "8"
        )
        if al_truthy(gf_ok)
        else None
    )
    f_erl = xar_path_join(td, "alien_mod.erl")
    _we = write_file(f_erl, erl)
    erl_ok = (lambda ok, _e: ok)(*(xar_validate_erl(f_erl, td)))
    _ue = xar_safe_unlink(f_erl)
    sk_ok = xar_t21b_check_swift_kotlin(td, sw, kt)
    ok = (
        (
            (
                (
                    (
                        (
                            ((sk_ok if al_truthy(erl_ok) else None) if al_truthy(go_ok) else None)
                            if al_truthy(cpp_ok)
                            else None
                        )
                        if al_truthy(rsx_ok)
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
    if (not al_truthy(ok)):
        print(("  t21b-borrows tc flags: py=" + str(py_ok) + " js=" + str(js_ok) + " ts=" + str(ts_ok) + " rs=" + str(rs_ok) + " rsx=" + str(rsx_ok) + " cpp=" + str(cpp_ok) + " gf=" + str(gf_ok) + " go=" + str(go_ok) + " erl=" + str(erl_ok) + " sk=" + str(sk_ok)))
    return ok

# Wave-T21 Pillar B render check: idiomatic `&T` borrow views across all 9 targets, exact compact round-trip,
# and live toolchain verification (`rustc`, `g++ -std=c++20`, `tsc`, `python3`, `node`, `gofmt`/`go`, `erlc`, `swiftc`, `kotlinc`).
# !caps: (!io !fs !exec !try)
def xar_st_t18c_borrows(td) -> bool:
    sa = xar_t21b_all_types_src()
    fa = tail(xar_parse_lisp(sa))
    py = xar_st_m_rs(sa, fa, "py", None)
    ts = xar_st_m_rs(sa, fa, "ts", None)
    rs = xar_st_m_rs(sa, fa, "rust", None)
    cpp = xar_st_m_rs(sa, fa, "cpp", None)
    go_s = xar_st_m_rs(sa, fa, "go", None)
    sw = xar_st_m_rs(sa, fa, "swift", None)
    kt = xar_st_m_rs(sa, fa, "kotlin", None)
    erl = xar_st_m_rs(sa, fa, "erl", None)
    cpt = xar_st_m_rcmp_src(sa, fa, {})
    p_ok = xar_t21b_chk_primary(py, ts, rs, cpp)
    s_ok = xar_t21b_chk_secondary(go_s, sw, kt, erl, cpt)
    sl = xar_t21b_live_src()
    fl = tail(xar_parse_lisp(sl))
    tc_ok = xar_t21b_check_toolchains(td, xar_st_m_rs(sl, fl, "py", None), xar_st_m_rs(sl, fl, "js", None), xar_st_m_rs(sl, fl, "ts", None), xar_st_m_rs(sl, fl, "rust", None), xar_st_m_rs(sl, fl, "cpp", None), xar_st_m_rs(sl, fl, "go", None), xar_st_m_rs(sl, fl, "erl", None), xar_st_m_rs(sl, fl, "swift", None), xar_st_m_rs(sl, fl, "kotlin", None))
    nest_ok = xar_t21b_chk_cpp_nested(td)
    scmt_ok = xar_t21b_chk_sym_cmt(td)
    rcmt_ok = xar_t21b_chk_rec_cmt(td)
    ok = (
        (
            (
                ((rcmt_ok if al_truthy(scmt_ok) else None) if al_truthy(nest_ok) else None)
                if al_truthy(tc_ok)
                else None
            )
            if al_truthy(s_ok)
            else None
        )
        if al_truthy(p_ok)
        else None
    )
    return xar_st_report(
        "t21b-borrow-views (9 views + compact + live toolchains)",
        ok,
        (
            "all 9 idiomatic &T views, compact round-trip, Rust &arg/re-lend/slice-idx, nested C++ const&, sym-cmt/rec-cmt sanitize, and live toolchains OK"
            if al_truthy(ok)
            else ("primary=" + str(p_ok) + " secondary=" + str(s_ok) + " toolchains=" + str(tc_ok) + " cpp-nested=" + str(nest_ok) + " sym-cmt=" + str(scmt_ok) + " rec-cmt=" + str(rcmt_ok))
        )
    )

