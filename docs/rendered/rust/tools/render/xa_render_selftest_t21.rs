// [Alien pure view (rust) | 14 fns, 0 structs | 7 effectful]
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
fn al_vec_ref<T: Clone>(v: impl AsRef<[T]>, i: i64) -> T { let s = v.as_ref(); let k = if i < 0 { (s.len() as i64) + i } else { i }; s[k as usize].clone() }

/// Fixture exercising every Section 3.5 borrow parameter type across all 10 targets.
// local
fn xar_t21b_all_types_src() -> String {
    concat("(struct Pt (x i64))\n", "(struct Buf (raw i64))\n", "(def- sum-i64 ((p &i64-vec) (i i64)) -> i64 (+ (i64-vec-sum p) (i64-vec-ref p i)))\n", "(def rd ((v (&vec i64)) (pts (&vec Pt)) (m (&map str i64)) (p &i64-vec) (u &u8-vec) (i32v &i32-vec)\n", "         (f64v &f64-vec) (f32v &f32-vec) (s &strbuf) (r (&record (:k i64))) (b &Buf)) -> i64\n", "  (+ (len v) (+ (sum-i64 p 0) (len pts))))\n", "(def caller () -> i64\n", "  (let* (((p !i64-vec) (i64-vec-from-list '(1 2 3))))\n", "    (sum-i64 p 1)))\n")
}

/// Self-contained runnable fixture exercising borrowed `&vec`, `&i64-vec`, re-lending, slice indexing, and `par-let`.
// local
fn xar_t21b_live_src() -> String {
    concat("(def- pick-i64 ((p &i64-vec) (i i64)) -> i64 (+ (i64-vec-ref p 0) (i64-vec-ref p i)))\n", "(def- relend-slice ((p &i64-vec) (v (&vec i64))) -> i64\n", "  (+ (pick-i64 p 2) (vec-ref v 1)))\n", "(def run-bor () -> i64\n", "  (let* (((p !i64-vec) (i64-vec-make 3 10))\n", "         ((v (!vec i64)) (vec 7 8)))\n", "    (par-let ((a (relend-slice p v)) (c (pick-i64 p 1)))\n", "      (+ a c))))\n")
}

/// Rust-specific live fixture verifying `i64-vec-sum`, negative literal/runtime slice indices, `match` binder
/// shadowing of a borrowed param, `&Buf` lending, re-lending, and `par-let` under `rustc`.
// local
fn xar_t21b_rust_extra_src() -> String {
    concat("(struct Buf (tag i64))\n", "(data OptVec (NoVec) (OneVec (v i64-vec)))\n", "(def- sum-slice ((p &i64-vec) (i i64)) -> i64 (+ (i64-vec-sum p) (i64-vec-ref p i)))\n", "(def- last-el ((p &i64-vec)) -> i64 (i64-vec-ref p -1))\n", "(def- shadow-match ((p &i64-vec) (o OptVec)) -> i64\n", "  (match o ((OneVec p) (sum-slice p -1)) (NoVec (sum-slice p 0))))\n", "(def- relend-buf ((p &i64-vec) (b &Buf)) -> i64 (+ (sum-slice p -1) (match b ((Buf tag) tag))))\n", "(def run-rs-bor () -> i64\n", "  (let* (((p !i64-vec) (i64-vec-make 3 10))\n", "         (q (i64-vec-make 2 4))\n", "         (b (make-buf 5)))\n", "    (par-let ((a (relend-buf p b))\n", "              (c (last-el p))\n", "              (d (shadow-match p (OneVec q))))\n", "      (+ a (+ c d)))))\n")
}

/// Go-runnable live fixture using `len` / `i64-vec-len` + re-lending + `par-let` (`alLen` returns typed `int64` in Go).
// local
fn xar_t21b_go_live_src() -> String {
    concat("(def- len-slice ((p &i64-vec)) -> i64 (i64-vec-len p))\n", "(def- relend-go ((p &i64-vec) (v (&vec i64))) -> i64 (+ (len-slice p) (len v)))\n", "(def run-go-bor ((p !i64-vec) (v (!vec i64))) -> i64\n", "  (par-let ((a (relend-go p v)) (c (len-slice p)))\n", "    (+ a c)))\n")
}

/// Check Python, TypeScript, Rust, and C++20 rendered text for every Section 3.5 borrow spelling.
// local
fn xar_t21b_chk_primary(py: String, ts: String, rs: String, cpp: String) -> bool {
    if al_truthy(&(xar_has_all(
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
        ))) {
        if al_truthy(&(xar_has_all(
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
            ))) {
            if al_truthy(&(xar_has_all(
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
                ))) {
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

/// Check Go, Swift, Kotlin, Erlang, and compact rendered text for every Section 3.5 borrow spelling.
// local
fn xar_t21b_chk_secondary(go_s: String, sw: String, kt: String, erl: String, cpt: String) -> bool {
    if al_truthy(&(xar_has_all(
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
        ))) {
        if al_truthy(&(xar_has_all(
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
            ))) {
            if al_truthy(&(xar_has_all(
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
                ))) {
                if al_truthy(&(xar_has_all(
                        erl,
                        "% &borrow:",
                        "list(integer())",
                        "list(pt())",
                        "#{string() => integer()}",
                        "list(float())",
                        "strbuf()",
                        "buf()"
                    ))) {
                    if al_truthy(&(xar_has_all(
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
                        ))) {
                        (!head(xar_parse_lisp(cpt)).is_none())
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

/// Compile and run the live C++20 borrow fixture under `g++ -std=c++20`, or emit `[SKIP]` if absent.
// local
// !caps: (!io !fs !exec)
fn xar_t21b_run_cpp(td: Val, cpp: String, want: String) -> bool {
    let gp = xar_which_cached("g++", td);
    if (gp == "") {
        xar_skip("g++", "t21b-borrows g++ -std=c++20", concat(td, "/x"));
        true
    } else {
        let src = xar_path_join(td, "t21b_bor.cpp");
        let exe = xar_path_join(td, "t21b_bor_cpp");
        let drv = "\n#include <iostream>\nint main() { std::cout << run_bor() << \"\\n\"; return 0; }\n";
        let _w = write_file(src, concat(cpp, drv));
        let cr = sys_exec(vec![gp, "-std=c++20", "-O1", "-o", exe, src], "");
        xar_safe_unlink(src);
        if (!(head(cr) == 0)) {
            print(concat("  t21b-borrows g++: ", xar_trim(nth(2, cr))));
            None
        } else {
            let rr = sys_exec(vec![exe], "");
            xar_safe_unlink(exe);
            if ((head(rr) == 0) && (xar_trim(head(tail(rr))) == want)) {
                true
            } else {
                print(concat("  t21b-borrows cpp run: got=", xar_trim(head(tail(rr))), " want=", want));
                None
            }
        }
    }
}

/// C++20 fixture whose borrowed element types carry their own record/length comments inside template arguments.
// local
fn xar_t21b_cpp_nested_src() -> String {
    concat("(def- mk-k ((k i64)) -> (record (:k i64)) (map ':k k))\n", "(def- nrec ((rs (&vec (record (:k i64))))) -> i64 (+ (len rs) (get (vec-ref rs 0) ':k)))\n", "(def- nrec1 ((r (&record (:k i64)))) -> i64 (get r ':k))\n", "(def- nopt ((os (&vec (? (record (:k i64)))))) -> i64 (len os))\n", "(def- nlen ((vv (&vec (vec i64 3)))) -> i64 (len vv))\n", "(def- nkey ((m (&map (record (:k i64)) i64))) -> i64 (len m))\n", "(def- nfns ((fs (&vec (fn ((record (:k i64))) i64)))) -> i64 (len fs))\n", "(def- nfix ((v (&vec i64 3))) -> i64 (len v))\n", "(def run-bor () -> i64\n", "  (let* (((rs (vec (record (:k i64)))) (vec (mk-k 5) (mk-k 6))))\n", "    (+ (nrec rs) (nrec1 (mk-k 3)))))\n")
}

/// A borrowed C++20 parameter is `const T&` around the whole type: the `&` goes before a top-level trailing comment
/// only, never into a nested `std::vector<AlMap /* record */>` argument (which formed `std::vector<AlMap&>`).
// local
// !caps: (!io !fs !exec)
fn xar_t21b_chk_cpp_nested(td: Val) -> bool {
    let src = xar_t21b_cpp_nested_src();
    let cpp = xar_st_m_rs(src, tail(xar_parse_lisp(src)), "cpp", None);
    let shape_ok = if al_truthy(&(xar_has_all(
            cpp,
            "const std::vector<AlMap /* record {:k: int64_t} */>& rs",
            "const AlMap& /* record {:k: int64_t} */ r",
            "const std::vector<std::optional<AlMap /* record {:k: int64_t} */>>& os",
            "const std::vector<std::vector<int64_t> /* len=3 */>& vv",
            "const std::unordered_map<AlMap /* record {:k: int64_t} */, int64_t>& m",
            "const std::vector<std::function<int64_t(AlMap /* record {:k: int64_t} */)>>& fs",
            "const std::vector<int64_t>& /* len=3 */ v"
        ))) {
        (
            (!(al_truthy(&(xar_str_contains_p(cpp, "AlMap& /* record {:k: int64_t} */>"))))) &&
            (
                (!(al_truthy(&(xar_str_contains_p(cpp, "AlMap& /* record {:k: int64_t} */)"))))) &&
                (!(al_truthy(&(xar_str_contains_p(cpp, "int64_t>& /* len=3 */>")))))
            )
        )
    } else {
        None
    };
    if (!al_truthy(&(shape_ok))) {
        print("  t21b-borrows cpp nested: a borrow `&` landed inside a template argument");
    }
    (if al_truthy(&(shape_ok)) { xar_t21b_run_cpp(td, cpp, "10") } else { None })
}

/// Verify singleton symbol types and JSDoc docblocks containing `*/`, `/*`, `opt/*/bin`, `/*/*/`, and `/**/*/`
/// are sanitized across Rust, Go, C++20, JS, and TS and pass live toolchains (`rustc`, `gofmt`, `g++`, `node`).
// local
// !caps: (!io !fs !exec)
fn xar_t21b_chk_sym_cmt(td: Val) -> bool {
    let src = concat(";; path opt/*/bin and a/*/ globalThis.pwned = 1; //\n", "(def sym-cmt ((a '|a*/b|) (b '|c/*d|) (c '|opt/*/bin|) (d '|/*/*/|) (e '|/**/*/|) (f '|/*/|) (g '|*/*|)) -> '|opt/*/bin| c)\n", "(def run-bor () -> i64 (if (equal (sym-cmt '|a*/b| '|c/*d| '|opt/*/bin| '|/*/*/| '|/**/*/| '|/*/| '|*/*|) '|opt/*/bin|) 10 0))\n");
    let forms = tail(xar_parse_lisp(src));
    let rs = xar_st_m_rs(src, forms, "rust", None);
    let go_s = xar_st_m_rs(src, forms, "go", None);
    let cpp = xar_st_m_rs(src, forms, "cpp", None);
    let js = xar_st_m_rs(src, forms, "js", None);
    let ts = xar_st_m_rs(src, forms, "ts", None);
    let txt_ok = if al_truthy(&(xar_has_all(
            rs,
            "Symbol /* 'a* /b */",
            "Symbol /* 'c/ *d */",
            "Symbol /* 'opt/ * /bin */",
            "Symbol /* '/ * / * / */",
            "Symbol /* '/ ** / * / */",
            "Symbol /* '/ * / */",
            "Symbol /* '* / * */"
        ))) {
        if al_truthy(&(xar_has_all(go_s, "AlSym /* 'opt/ * /bin */", "AlSym /* '/ * / * / */", "AlSym /* '/ ** / * / */"))) {
            if al_truthy(&(xar_has_all(cpp, "AlSym /* 'opt/ * /bin */", "AlSym /* '/ * / * / */", "AlSym /* '/ ** / * / */"))) {
                if al_truthy(&(xar_has_all(js, "opt/ * /bin", "a/ * / globalThis.pwned = 1; //"))) {
                    if al_truthy(&(xar_has_all(ts, "opt/ * /bin", "a/ * / globalThis.pwned = 1; //"))) {
                        (
                            (!(al_truthy(&(xar_str_contains_p(rs, "'a*/b"))))) &&
                            (
                                (!(al_truthy(&(xar_str_contains_p(rs, "'c/*d"))))) &&
                                (
                                    (!(al_truthy(&(xar_str_contains_p(rs, "opt/ */bin"))))) &&
                                    (
                                        (!(al_truthy(&(xar_str_contains_p(js, "opt/ */bin"))))) &&
                                        (
                                            (!(al_truthy(&(xar_str_contains_p(js, "a/ */"))))) &&
                                            (!(al_truthy(&(xar_str_contains_p(ts, "opt/ */bin")))))
                                        )
                                    )
                                )
                            )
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
        } else {
            None
        }
    } else {
        None
    };
    let f_js = xar_path_join(td, "t21b_symcmt.js");
    let _wj = write_file(f_js, js);
    let js_ok = {
        let (ok, _e) = xar_validate_js(f_js);
        ok
    };
    let _uj = xar_safe_unlink(f_js);
    let f_go = xar_path_join(td, "t21b_symcmt.go");
    let _wg = write_file(f_go, go_s);
    let gf_ok = {
        let (ok, _e) = xar_validate_go(f_go);
        ok
    };
    let _ug = xar_safe_unlink(f_go);
    let cpp_ok = xar_t21b_run_cpp(td, cpp, "10");
    let rs_pre = "type Symbol = &'static str;\nfn sym(s: &'static str) -> Symbol { s }\n";
    let rs_ok = xar_t18_st_run_rust(
        td,
        "t21b_symcmt",
        rs_pre,
        rs,
        "fn main() { println!(\"{}\", run_bor()); }\n",
        "10"
    );
    if al_truthy(&(txt_ok)) {
        if al_truthy(&(js_ok)) {
            (if al_truthy(&(gf_ok)) { (if al_truthy(&(cpp_ok)) { rs_ok } else { None }) } else { None })
        } else {
            None
        }
    } else {
        None
    }
}

/// Verify record-field key comments containing overlapping `/*`/`*/` (such as `:p/*/q`, `:/*/*/`, `:/**/*/`, `:*/*`)
/// use the 1-byte advance in `xar-cpp-sanitize-comment` across Rust, Go, C++20, Swift, and Kotlin and pass live toolchains.
// local
// !caps: (!io !fs !exec)
fn xar_t21b_chk_rec_cmt(td: Val) -> bool {
    let src = concat("(def rec-cmt ((r (record (|:p/*/q| i64) (|:/*/*/| i64) (|:/**/*/| i64) (|:*/*| i64)))) -> i64 10)\n", "(def run-bor () -> i64 10)\n");
    let forms = tail(xar_parse_lisp(src));
    let rs = xar_st_m_rs(src, forms, "rust", None);
    let go_s = xar_st_m_rs(src, forms, "go", None);
    let cpp = xar_st_m_rs(src, forms, "cpp", None);
    let sw = xar_st_m_rs(src, forms, "swift", None);
    let kt = xar_st_m_rs(src, forms, "kotlin", None);
    let unit_ok = (
        (xar_cpp_sanitize_comment(":p/*/q", true) == ":p/ * /q") &&
        (
            (xar_cpp_sanitize_comment(":/*/*/", true) == ":/ * / * /") &&
            (
                (xar_cpp_sanitize_comment(":/**/*/", true) == ":/ ** / * /") &&
                (xar_cpp_sanitize_comment(":*/*", true) == ":* / *")
            )
        )
    );
    let txt_ok = if al_truthy(&(unit_ok)) {
        if al_truthy(&(xar_has_all(rs, ":p/ * /q: i64", ":* / *: i64", ":* /: i64"))) {
            if al_truthy(&(xar_has_all(go_s, ":p/ * /q int64", ":* / * int64", ":* / int64"))) {
                if al_truthy(&(xar_has_all(cpp, ":p/ * /q: int64_t", ":* / *: int64_t", ":* /: int64_t"))) {
                    if al_truthy(&(xar_has_all(sw, ":p/ * /q: Int64", ":* / *: Int64", ":* /: Int64"))) {
                        if al_truthy(&(xar_has_all(kt, ":p/ * /q: Long", ":* / *: Long", ":* /: Long"))) {
                            (
                                (!(al_truthy(&(xar_str_contains_p(rs, ":p/ */q"))))) &&
                                (
                                    (!(al_truthy(&(xar_str_contains_p(go_s, ":p/ */q"))))) &&
                                    (
                                        (!(al_truthy(&(xar_str_contains_p(cpp, ":p/ */q"))))) &&
                                        (
                                            (!(al_truthy(&(xar_str_contains_p(sw, ":p/ */q"))))) &&
                                            (!(al_truthy(&(xar_str_contains_p(kt, ":p/ */q")))))
                                        )
                                    )
                                )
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
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    let f_go = xar_path_join(td, "t21b_reccmt.go");
    let _wg = write_file(f_go, go_s);
    let gf_ok = {
        let (ok, _e) = xar_validate_go(f_go);
        ok
    };
    let _ug = xar_safe_unlink(f_go);
    let cpp_ok = xar_t21b_run_cpp(td, cpp, "10");
    let rs_pre = "use std::collections::HashMap;\n#[derive(Clone, Eq, PartialEq, Hash)] struct Val;\n";
    let rs_ok = xar_t18_st_run_rust(
        td,
        "t21b_reccmt",
        rs_pre,
        rs,
        "fn main() { println!(\"{}\", run_bor()); }\n",
        "10"
    );
    if al_truthy(&(txt_ok)) {
        (if al_truthy(&(gf_ok)) { (if al_truthy(&(cpp_ok)) { rs_ok } else { None }) } else { None })
    } else {
        None
    }
}

/// Syntax/type-check the live Swift and Kotlin borrow views when their optional compilers exist, else emit `[SKIP]`.
// local
// !caps: (!io !fs !exec)
fn xar_t21b_check_swift_kotlin(td: Val, sw: String, kt: String) -> bool {
    let swb = xar_which_cached("swiftc", td);
    let sw_ok = if (swb == "") {
        {
            xar_skip("swiftc", "t21b-borrows swiftc", concat(td, "/x"));
            true
        }
    } else {
        {
            let p = xar_path_join(td, "t21b_bor.swift");
            let _w = write_file(p, sw);
            let r = sys_exec(vec![swb, "-typecheck", p], "");
            xar_safe_unlink(p);
            (head(r) == 0)
        }
    };
    let ktb = xar_which_cached("kotlinc", td);
    let kt_ok = if (ktb == "") {
        {
            xar_skip("kotlinc", "t21b-borrows kotlinc", concat(td, "/x"));
            true
        }
    } else {
        {
            let p = xar_path_join(td, "t21b_bor.kt");
            let jar = xar_path_join(td, "t21b_bor.jar");
            let _w = write_file(p, kt);
            let r = sys_exec(vec![ktb, p, "-d", jar], "");
            xar_safe_unlink(p);
            xar_safe_unlink(jar);
            (head(r) == 0)
        }
    };
    (if al_truthy(&(sw_ok)) { kt_ok } else { None })
}

/// Run live host toolchain checks on the rendered borrow views (`python3`, `node`, `tsc`, `rustc`, `g++`, `gofmt`/`go`, `erlc`, `swiftc`, `kotlinc`).
// local
// !caps: (!io !fs !exec)
fn xar_t21b_check_toolchains(td: Val, py: String, js: String, ts: String, rs: String, cpp: String, go_s: String, erl: String, sw: String, kt: String) -> bool {
    let py_ok = xar_t18_st_run_py(td, "t21b-borrows", py, "print(run_bor())", "48", true);
    let f_js = xar_path_join(td, "t21b_bor.js");
    let _wj = write_file(f_js, js);
    let js_ok = {
        let (ok, _e) = xar_validate_js(f_js);
        ok
    };
    let _uj = xar_safe_unlink(f_js);
    let ts_ok = {
        let (ok, _e) = xar_t15_test_check_tsc(td, "t21b_bor", ts);
        ok
    };
    let rs_tail = "fn main() { println!(\"{}\", run_bor()); }\n";
    let rs_ok = xar_t18_st_run_rust(td, "t21b_bor", "", rs, rs_tail, "48");
    let rsx_src = xar_t21b_rust_extra_src();
    let rsx_out = xar_st_m_rs(rsx_src, tail(xar_parse_lisp(rsx_src)), "rust", None);
    let rsx_ok = if al_truthy(&(xar_has_all(rsx_out, "sum_slice(&p_2, -1)", "al_vec_ref(p, -1)"))) {
        xar_t18_st_run_rust(
            td,
            "t21b_bor_extra",
            "",
            rsx_out,
            "fn main() { println!(\"{}\", run_rs_bor()); }\n",
            "67"
        )
    } else {
        None
    };
    let cpp_ok = xar_t21b_run_cpp(td, cpp, "48");
    let f_go = xar_path_join(td, "t21b_bor.go");
    let _wg = write_file(f_go, go_s);
    let gf_ok = {
        let (ok, _e) = xar_validate_go(f_go);
        ok
    };
    let _ug = xar_safe_unlink(f_go);
    let gox_src = xar_t21b_go_live_src();
    let gox_out = xar_st_m_rs(gox_src, tail(xar_parse_lisp(gox_src)), "go", None);
    let go_ok = if al_truthy(&(gf_ok)) {
        xar_t18_st_run_go(
            td,
            "t21bbor",
            gox_out,
            "fmt.Println(runGoBor([]int64{10, 20, 30}, []int64{7, 8}))",
            "8"
        )
    } else {
        None
    };
    let f_erl = xar_path_join(td, "alien_mod.erl");
    let _we = write_file(f_erl, erl);
    let erl_ok = {
        let (ok, _e) = xar_validate_erl(f_erl, td);
        ok
    };
    let _ue = xar_safe_unlink(f_erl);
    let sk_ok = xar_t21b_check_swift_kotlin(td, sw, kt);
    let ok = if al_truthy(&(py_ok)) {
        if al_truthy(&(js_ok)) {
            if al_truthy(&(ts_ok)) {
                if al_truthy(&(rs_ok)) {
                    if al_truthy(&(rsx_ok)) {
                        if al_truthy(&(cpp_ok)) {
                            (if al_truthy(&(go_ok)) { (if al_truthy(&(erl_ok)) { sk_ok } else { None }) } else { None })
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
    if (!al_truthy(&(ok))) {
        print(concat("  t21b-borrows tc flags: py=", py_ok.to_string(), " js=", js_ok.to_string(), " ts=", ts_ok.to_string(), " rs=", rs_ok.to_string(), " rsx=", rsx_ok.to_string(), " cpp=", cpp_ok.to_string(), " gf=", gf_ok.to_string(), " go=", go_ok.to_string(), " erl=", erl_ok.to_string(), " sk=", sk_ok.to_string()));
    }
    ok
}

/// Wave-T21 Pillar B render check: idiomatic `&T` borrow views across all 9 targets, exact compact round-trip,
/// and live toolchain verification (`rustc`, `g++ -std=c++20`, `tsc`, `python3`, `node`, `gofmt`/`go`, `erlc`, `swiftc`, `kotlinc`).
// !caps: (!io !fs !exec !try)
pub fn xar_st_t18c_borrows(td: Val) -> bool {
    let sa = xar_t21b_all_types_src();
    let fa = tail(xar_parse_lisp(sa));
    let py = xar_st_m_rs(sa, fa, "py", None);
    let ts = xar_st_m_rs(sa, fa, "ts", None);
    let rs = xar_st_m_rs(sa, fa, "rust", None);
    let cpp = xar_st_m_rs(sa, fa, "cpp", None);
    let go_s = xar_st_m_rs(sa, fa, "go", None);
    let sw = xar_st_m_rs(sa, fa, "swift", None);
    let kt = xar_st_m_rs(sa, fa, "kotlin", None);
    let erl = xar_st_m_rs(sa, fa, "erl", None);
    let cpt = xar_st_m_rcmp_src(sa, fa, HashMap::new());
    let p_ok = xar_t21b_chk_primary(py, ts, rs, cpp);
    let s_ok = xar_t21b_chk_secondary(go_s, sw, kt, erl, cpt);
    let sl = xar_t21b_live_src();
    let fl = tail(xar_parse_lisp(sl));
    let tc_ok = xar_t21b_check_toolchains(td, xar_st_m_rs(sl, fl, "py", None), xar_st_m_rs(sl, fl, "js", None), xar_st_m_rs(sl, fl, "ts", None), xar_st_m_rs(sl, fl, "rust", None), xar_st_m_rs(sl, fl, "cpp", None), xar_st_m_rs(sl, fl, "go", None), xar_st_m_rs(sl, fl, "erl", None), xar_st_m_rs(sl, fl, "swift", None), xar_st_m_rs(sl, fl, "kotlin", None));
    let nest_ok = xar_t21b_chk_cpp_nested(td);
    let scmt_ok = xar_t21b_chk_sym_cmt(td);
    let rcmt_ok = xar_t21b_chk_rec_cmt(td);
    let ok = if al_truthy(&(p_ok)) {
        if al_truthy(&(s_ok)) {
            if al_truthy(&(tc_ok)) {
                if al_truthy(&(nest_ok)) {
                    (if al_truthy(&(scmt_ok)) { rcmt_ok } else { None })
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
        "t21b-borrow-views (9 views + compact + live toolchains)",
        ok,
        if al_truthy(&(ok)) {
            "all 9 idiomatic &T views, compact round-trip, Rust &arg/re-lend/slice-idx, nested C++ const&, sym-cmt/rec-cmt sanitize, and live toolchains OK"
        } else {
            concat("primary=", p_ok.to_string(), " secondary=", s_ok.to_string(), " toolchains=", tc_ok.to_string(), " cpp-nested=", nest_ok.to_string(), " sym-cmt=", scmt_ok.to_string(), " rec-cmt=", rcmt_ok.to_string())
        }
    )
}

