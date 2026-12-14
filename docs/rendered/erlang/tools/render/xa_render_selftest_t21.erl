% [Alien pure view (erlang) | 14 fns, 0 structs | 7 effectful]
% effects: sys-exec=4
-module(alien_mod).
-export([xar_st_t18c_borrows/1]).

%% Fixture exercising every Section 3.5 borrow parameter type across all 10 targets.
% local
% -spec xar_t21b_all_types_src() -> string().
xar_t21b_all_types_src() ->
    ("(struct Pt (x i64))\n" ++ "(struct Buf (raw i64))\n" ++ "(def- sum-i64 ((p &i64-vec) (i i64)) -> i64 (+ (i64-vec-sum p) (i64-vec-ref p i)))\n" ++ "(def rd ((v (&vec i64)) (pts (&vec Pt)) (m (&map str i64)) (p &i64-vec) (u &u8-vec) (i32v &i32-vec)\n" ++ "         (f64v &f64-vec) (f32v &f32-vec) (s &strbuf) (r (&record (:k i64))) (b &Buf)) -> i64\n" ++ "  (+ (len v) (+ (sum-i64 p 0) (len pts))))\n" ++ "(def caller () -> i64\n" ++ "  (let* (((p !i64-vec) (i64-vec-from-list '(1 2 3))))\n" ++ "    (sum-i64 p 1)))\n").

%% Self-contained runnable fixture exercising borrowed `&vec`, `&i64-vec`, re-lending, slice indexing, and `par-let`.
% local
% -spec xar_t21b_live_src() -> string().
xar_t21b_live_src() ->
    ("(def- pick-i64 ((p &i64-vec) (i i64)) -> i64 (+ (i64-vec-ref p 0) (i64-vec-ref p i)))\n" ++ "(def- relend-slice ((p &i64-vec) (v (&vec i64))) -> i64\n" ++ "  (+ (pick-i64 p 2) (vec-ref v 1)))\n" ++ "(def run-bor () -> i64\n" ++ "  (let* (((p !i64-vec) (i64-vec-make 3 10))\n" ++ "         ((v (!vec i64)) (vec 7 8)))\n" ++ "    (par-let ((a (relend-slice p v)) (c (pick-i64 p 1)))\n" ++ "      (+ a c))))\n").

%% Rust-specific live fixture verifying `i64-vec-sum`, negative literal/runtime slice indices, `match` binder
%% shadowing of a borrowed param, `&Buf` lending, re-lending, and `par-let` under `rustc`.
% local
% -spec xar_t21b_rust_extra_src() -> string().
xar_t21b_rust_extra_src() ->
    ("(struct Buf (tag i64))\n" ++ "(data OptVec (NoVec) (OneVec (v i64-vec)))\n" ++ "(def- sum-slice ((p &i64-vec) (i i64)) -> i64 (+ (i64-vec-sum p) (i64-vec-ref p i)))\n" ++ "(def- last-el ((p &i64-vec)) -> i64 (i64-vec-ref p -1))\n" ++ "(def- shadow-match ((p &i64-vec) (o OptVec)) -> i64\n" ++ "  (match o ((OneVec p) (sum-slice p -1)) (NoVec (sum-slice p 0))))\n" ++ "(def- relend-buf ((p &i64-vec) (b &Buf)) -> i64 (+ (sum-slice p -1) (match b ((Buf tag) tag))))\n" ++ "(def run-rs-bor () -> i64\n" ++ "  (let* (((p !i64-vec) (i64-vec-make 3 10))\n" ++ "         (q (i64-vec-make 2 4))\n" ++ "         (b (make-buf 5)))\n" ++ "    (par-let ((a (relend-buf p b))\n" ++ "              (c (last-el p))\n" ++ "              (d (shadow-match p (OneVec q))))\n" ++ "      (+ a (+ c d)))))\n").

%% Go-runnable live fixture using `len` / `i64-vec-len` + re-lending + `par-let` (`alLen` returns typed `int64` in Go).
% local
% -spec xar_t21b_go_live_src() -> string().
xar_t21b_go_live_src() ->
    ("(def- len-slice ((p &i64-vec)) -> i64 (i64-vec-len p))\n" ++ "(def- relend-go ((p &i64-vec) (v (&vec i64))) -> i64 (+ (len-slice p) (len v)))\n" ++ "(def run-go-bor ((p !i64-vec) (v (!vec i64))) -> i64\n" ++ "  (par-let ((a (relend-go p v)) (c (len-slice p)))\n" ++ "    (+ a c)))\n").

%% Check Python, TypeScript, Rust, and C++20 rendered text for every Section 3.5 borrow spelling.
% local
% -spec xar_t21b_chk_primary(string(), string(), string(), string()) -> boolean().
xar_t21b_chk_primary(Py, Ts, Rs, Cpp) ->
    case al_truthy(xar_has_all(
        Py,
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
    )) of
        true ->
            case al_truthy(xar_has_all(
                Ts,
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
            )) of
                true ->
                    case al_truthy(xar_has_all(
                        Rs,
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
                    )) of
                        true ->
                            xar_has_all(
                                Cpp,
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
                            );
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Check Go, Swift, Kotlin, Erlang, and compact rendered text for every Section 3.5 borrow spelling.
% local
% -spec xar_t21b_chk_secondary(string(), string(), string(), string(), string()) -> boolean().
xar_t21b_chk_secondary(GoS, Sw, Kt, Erl, Cpt) ->
    case al_truthy(xar_has_all(
        GoS,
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
    )) of
        true ->
            case al_truthy(xar_has_all(
                Sw,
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
            )) of
                true ->
                    case al_truthy(xar_has_all(
                        Kt,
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
                    )) of
                        true ->
                            case al_truthy(xar_has_all(
                                Erl,
                                "% &borrow:",
                                "list(integer())",
                                "list(pt())",
                                "#{string() => integer()}",
                                "list(float())",
                                "strbuf()",
                                "buf()"
                            )) of
                                true ->
                                    case al_truthy(xar_has_all(
                                        Cpt,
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
                                    )) of
                                        true ->
                                            (not al_null(al_car(xar_parse_lisp(Cpt))));
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Compile and run the live C++20 borrow fixture under `g++ -std=c++20`, or emit `[SKIP]` if absent.
% local
% !caps: (!io !fs !exec)
% -spec xar_t21b_run_cpp(any(), string(), string()) -> boolean().
xar_t21b_run_cpp(Td, Cpp, Want) ->
    Gp = xar_which_cached("g++", Td),
    case (Gp =:= "") of
        true ->
            xar_skip("g++", "t21b-borrows g++ -std=c++20", (Td ++ "/x")),
            true;
        false ->
            Src = xar_path_join(Td, "t21b_bor.cpp"),
            Exe = xar_path_join(Td, "t21b_bor_cpp"),
            Drv = "\n#include <iostream>\nint main() { std::cout << run_bor() << \"\\n\"; return 0; }\n",
            _W = write_file(Src, (Cpp ++ Drv)),
            Cr = sys_exec([Gp, "-std=c++20", "-O1", "-o", Exe, Src], ""),
            xar_safe_unlink(Src),
            case (not (al_car(Cr) =:= 0)) of
                true ->
                    print(("  t21b-borrows g++: " ++ xar_trim(al_nth(2, Cr)))),
                    nil;
                false ->
                    Rr = sys_exec([Exe], ""),
                    xar_safe_unlink(Exe),
                    case ((al_car(Rr) =:= 0) andalso (xar_trim(al_car(al_cdr(Rr))) =:= Want)) of
                        true -> true;
                        false ->
                            print(("  t21b-borrows cpp run: got=" ++ xar_trim(al_car(al_cdr(Rr))) ++ " want=" ++ Want)),
                            nil
                    end
            end
    end.

%% C++20 fixture whose borrowed element types carry their own record/length comments inside template arguments.
% local
% -spec xar_t21b_cpp_nested_src() -> string().
xar_t21b_cpp_nested_src() ->
    ("(def- mk-k ((k i64)) -> (record (:k i64)) (map ':k k))\n" ++ "(def- nrec ((rs (&vec (record (:k i64))))) -> i64 (+ (len rs) (get (vec-ref rs 0) ':k)))\n" ++ "(def- nrec1 ((r (&record (:k i64)))) -> i64 (get r ':k))\n" ++ "(def- nopt ((os (&vec (? (record (:k i64)))))) -> i64 (len os))\n" ++ "(def- nlen ((vv (&vec (vec i64 3)))) -> i64 (len vv))\n" ++ "(def- nkey ((m (&map (record (:k i64)) i64))) -> i64 (len m))\n" ++ "(def- nfns ((fs (&vec (fn ((record (:k i64))) i64)))) -> i64 (len fs))\n" ++ "(def- nfix ((v (&vec i64 3))) -> i64 (len v))\n" ++ "(def run-bor () -> i64\n" ++ "  (let* (((rs (vec (record (:k i64)))) (vec (mk-k 5) (mk-k 6))))\n" ++ "    (+ (nrec rs) (nrec1 (mk-k 3)))))\n").

%% A borrowed C++20 parameter is `const T&` around the whole type: the `&` goes before a top-level trailing comment
%% only, never into a nested `std::vector<AlMap /* record */>` argument (which formed `std::vector<AlMap&>`).
% local
% !caps: (!io !fs !exec)
% -spec xar_t21b_chk_cpp_nested(any()) -> boolean().
xar_t21b_chk_cpp_nested(Td) ->
    Src = xar_t21b_cpp_nested_src(),
    Cpp = xar_st_m_rs(Src, al_cdr(xar_parse_lisp(Src)), "cpp", nil),
    ShapeOk = case al_truthy(xar_has_all(
        Cpp,
        "const std::vector<AlMap /* record {:k: int64_t} */>& rs",
        "const AlMap& /* record {:k: int64_t} */ r",
        "const std::vector<std::optional<AlMap /* record {:k: int64_t} */>>& os",
        "const std::vector<std::vector<int64_t> /* len=3 */>& vv",
        "const std::unordered_map<AlMap /* record {:k: int64_t} */, int64_t>& m",
        "const std::vector<std::function<int64_t(AlMap /* record {:k: int64_t} */)>>& fs",
        "const std::vector<int64_t>& /* len=3 */ v"
    )) of
        true ->
            ((not al_truthy(xar_str_contains_p(Cpp, "AlMap& /* record {:k: int64_t} */>"))) andalso
                (not al_truthy(xar_str_contains_p(Cpp, "AlMap& /* record {:k: int64_t} */)"))) andalso
                (not al_truthy(xar_str_contains_p(Cpp, "int64_t>& /* len=3 */>"))));
        false -> nil
    end,
    case (not al_truthy(ShapeOk)) of
        true -> print("  t21b-borrows cpp nested: a borrow `&` landed inside a template argument");
        false -> nil
    end,
    case al_truthy(ShapeOk) of true -> xar_t21b_run_cpp(Td, Cpp, "10"); false -> nil end.

%% Verify singleton symbol types and JSDoc docblocks containing `*/`, `/*`, `opt/*/bin`, `/*/*/`, and `/**/*/`
%% are sanitized across Rust, Go, C++20, JS, and TS and pass live toolchains (`rustc`, `gofmt`, `g++`, `node`).
% local
% !caps: (!io !fs !exec)
% -spec xar_t21b_chk_sym_cmt(any()) -> boolean().
xar_t21b_chk_sym_cmt(Td) ->
    Src = (";; path opt/*/bin and a/*/ globalThis.pwned = 1; //\n" ++ "(def sym-cmt ((a '|a*/b|) (b '|c/*d|) (c '|opt/*/bin|) (d '|/*/*/|) (e '|/**/*/|) (f '|/*/|) (g '|*/*|)) -> '|opt/*/bin| c)\n" ++ "(def run-bor () -> i64 (if (equal (sym-cmt '|a*/b| '|c/*d| '|opt/*/bin| '|/*/*/| '|/**/*/| '|/*/| '|*/*|) '|opt/*/bin|) 10 0))\n"),
    Forms = al_cdr(xar_parse_lisp(Src)),
    Rs = xar_st_m_rs(Src, Forms, "rust", nil),
    GoS = xar_st_m_rs(Src, Forms, "go", nil),
    Cpp = xar_st_m_rs(Src, Forms, "cpp", nil),
    Js = xar_st_m_rs(Src, Forms, "js", nil),
    Ts = xar_st_m_rs(Src, Forms, "ts", nil),
    TxtOk = case al_truthy(xar_has_all(
        Rs,
        "Symbol /* 'a* /b */",
        "Symbol /* 'c/ *d */",
        "Symbol /* 'opt/ * /bin */",
        "Symbol /* '/ * / * / */",
        "Symbol /* '/ ** / * / */",
        "Symbol /* '/ * / */",
        "Symbol /* '* / * */"
    )) of
        true ->
            case al_truthy(xar_has_all(GoS, "AlSym /* 'opt/ * /bin */", "AlSym /* '/ * / * / */", "AlSym /* '/ ** / * / */")) of
                true ->
                    case al_truthy(xar_has_all(Cpp, "AlSym /* 'opt/ * /bin */", "AlSym /* '/ * / * / */", "AlSym /* '/ ** / * / */")) of
                        true ->
                            case al_truthy(xar_has_all(Js, "opt/ * /bin", "a/ * / globalThis.pwned = 1; //")) of
                                true ->
                                    case al_truthy(xar_has_all(Ts, "opt/ * /bin", "a/ * / globalThis.pwned = 1; //")) of
                                        true ->
                                            ((not al_truthy(xar_str_contains_p(Rs, "'a*/b"))) andalso
                                                (not al_truthy(xar_str_contains_p(Rs, "'c/*d"))) andalso
                                                (not al_truthy(xar_str_contains_p(Rs, "opt/ */bin"))) andalso
                                                (not al_truthy(xar_str_contains_p(Js, "opt/ */bin"))) andalso
                                                (not al_truthy(xar_str_contains_p(Js, "a/ */"))) andalso
                                                (not al_truthy(xar_str_contains_p(Ts, "opt/ */bin"))));
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    FJs = xar_path_join(Td, "t21b_symcmt.js"),
    _Wj = write_file(FJs, Js),
    JsOk = begin
        {values, Ok, _E} = xar_validate_js(FJs),
        Ok
    end,
    _Uj = xar_safe_unlink(FJs),
    FGo = xar_path_join(Td, "t21b_symcmt.go"),
    _Wg = write_file(FGo, GoS),
    GfOk = begin
        {values, Ok_1, _E_1} = xar_validate_go(FGo),
        Ok_1
    end,
    _Ug = xar_safe_unlink(FGo),
    CppOk = xar_t21b_run_cpp(Td, Cpp, "10"),
    RsPre = "type Symbol = &'static str;\nfn sym(s: &'static str) -> Symbol { s }\n",
    RsOk = xar_t18_st_run_rust(
        Td,
        "t21b_symcmt",
        RsPre,
        Rs,
        "fn main() { println!(\"{}\", run_bor()); }\n",
        "10"
    ),
    case al_truthy(TxtOk) of
        true ->
            case al_truthy(JsOk) of
                true ->
                    case al_truthy(GfOk) of
                        true ->
                            case al_truthy(CppOk) of true -> RsOk; false -> nil end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Verify record-field key comments containing overlapping `/*`/`*/` (such as `:p/*/q`, `:/*/*/`, `:/**/*/`, `:*/*`)
%% use the 1-byte advance in `xar-cpp-sanitize-comment` across Rust, Go, C++20, Swift, and Kotlin and pass live toolchains.
% local
% !caps: (!io !fs !exec)
% -spec xar_t21b_chk_rec_cmt(any()) -> boolean().
xar_t21b_chk_rec_cmt(Td) ->
    Src = ("(def rec-cmt ((r (record (|:p/*/q| i64) (|:/*/*/| i64) (|:/**/*/| i64) (|:*/*| i64)))) -> i64 10)\n" ++ "(def run-bor () -> i64 10)\n"),
    Forms = al_cdr(xar_parse_lisp(Src)),
    Rs = xar_st_m_rs(Src, Forms, "rust", nil),
    GoS = xar_st_m_rs(Src, Forms, "go", nil),
    Cpp = xar_st_m_rs(Src, Forms, "cpp", nil),
    Sw = xar_st_m_rs(Src, Forms, "swift", nil),
    Kt = xar_st_m_rs(Src, Forms, "kotlin", nil),
    UnitOk = ((xar_cpp_sanitize_comment(":p/*/q", true) =:= ":p/ * /q") andalso
        (xar_cpp_sanitize_comment(":/*/*/", true) =:= ":/ * / * /") andalso
        (xar_cpp_sanitize_comment(":/**/*/", true) =:= ":/ ** / * /") andalso
        (xar_cpp_sanitize_comment(":*/*", true) =:= ":* / *")),
    TxtOk = case al_truthy(UnitOk) of
        true ->
            case al_truthy(xar_has_all(Rs, ":p/ * /q: i64", ":* / *: i64", ":* /: i64")) of
                true ->
                    case al_truthy(xar_has_all(GoS, ":p/ * /q int64", ":* / * int64", ":* / int64")) of
                        true ->
                            case al_truthy(xar_has_all(Cpp, ":p/ * /q: int64_t", ":* / *: int64_t", ":* /: int64_t")) of
                                true ->
                                    case al_truthy(xar_has_all(Sw, ":p/ * /q: Int64", ":* / *: Int64", ":* /: Int64")) of
                                        true ->
                                            case al_truthy(xar_has_all(Kt, ":p/ * /q: Long", ":* / *: Long", ":* /: Long")) of
                                                true ->
                                                    ((not al_truthy(xar_str_contains_p(Rs, ":p/ */q"))) andalso
                                                        (not al_truthy(xar_str_contains_p(GoS, ":p/ */q"))) andalso
                                                        (not al_truthy(xar_str_contains_p(Cpp, ":p/ */q"))) andalso
                                                        (not al_truthy(xar_str_contains_p(Sw, ":p/ */q"))) andalso
                                                        (not al_truthy(xar_str_contains_p(Kt, ":p/ */q"))));
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    FGo = xar_path_join(Td, "t21b_reccmt.go"),
    _Wg = write_file(FGo, GoS),
    GfOk = begin
        {values, Ok, _E} = xar_validate_go(FGo),
        Ok
    end,
    _Ug = xar_safe_unlink(FGo),
    CppOk = xar_t21b_run_cpp(Td, Cpp, "10"),
    RsPre = "use std::collections::HashMap;\n#[derive(Clone, Eq, PartialEq, Hash)] struct Val;\n",
    RsOk = xar_t18_st_run_rust(
        Td,
        "t21b_reccmt",
        RsPre,
        Rs,
        "fn main() { println!(\"{}\", run_bor()); }\n",
        "10"
    ),
    case al_truthy(TxtOk) of
        true ->
            case al_truthy(GfOk) of
                true ->
                    case al_truthy(CppOk) of true -> RsOk; false -> nil end;
                false -> nil
            end;
        false -> nil
    end.

%% Syntax/type-check the live Swift and Kotlin borrow views when their optional compilers exist, else emit `[SKIP]`.
% local
% !caps: (!io !fs !exec)
% -spec xar_t21b_check_swift_kotlin(any(), string(), string()) -> boolean().
xar_t21b_check_swift_kotlin(Td, Sw, Kt) ->
    Swb = xar_which_cached("swiftc", Td),
    SwOk = case (Swb =:= "") of
        true ->
            xar_skip("swiftc", "t21b-borrows swiftc", (Td ++ "/x")),
            true;
        false ->
            P = xar_path_join(Td, "t21b_bor.swift"),
            _W = write_file(P, Sw),
            R = sys_exec([Swb, "-typecheck", P], ""),
            xar_safe_unlink(P),
            (al_car(R) =:= 0)
    end,
    Ktb = xar_which_cached("kotlinc", Td),
    KtOk = case (Ktb =:= "") of
        true ->
            xar_skip("kotlinc", "t21b-borrows kotlinc", (Td ++ "/x")),
            true;
        false ->
            P_1 = xar_path_join(Td, "t21b_bor.kt"),
            Jar = xar_path_join(Td, "t21b_bor.jar"),
            _W_1 = write_file(P_1, Kt),
            R_1 = sys_exec([Ktb, P_1, "-d", Jar], ""),
            xar_safe_unlink(P_1),
            xar_safe_unlink(Jar),
            (al_car(R_1) =:= 0)
    end,
    case al_truthy(SwOk) of true -> KtOk; false -> nil end.

%% Run live host toolchain checks on the rendered borrow views (`python3`, `node`, `tsc`, `rustc`, `g++`, `gofmt`/`go`, `erlc`, `swiftc`, `kotlinc`).
% local
% !caps: (!io !fs !exec)
% -spec xar_t21b_check_toolchains(any(), string(), string(), string(), string(), string(), string(), string(), string(), string()) -> boolean().
xar_t21b_check_toolchains(Td, Py, Js, Ts, Rs, Cpp, GoS, Erl, Sw, Kt) ->
    PyOk = xar_t18_st_run_py(Td, "t21b-borrows", Py, "print(run_bor())", "48", true),
    FJs = xar_path_join(Td, "t21b_bor.js"),
    _Wj = write_file(FJs, Js),
    JsOk = begin
        {values, Ok, _E} = xar_validate_js(FJs),
        Ok
    end,
    _Uj = xar_safe_unlink(FJs),
    TsOk = begin
        {values, Ok_1, _E_1} = xar_t15_test_check_tsc(Td, "t21b_bor", Ts),
        Ok_1
    end,
    RsTail = "fn main() { println!(\"{}\", run_bor()); }\n",
    RsOk = xar_t18_st_run_rust(Td, "t21b_bor", "", Rs, RsTail, "48"),
    RsxSrc = xar_t21b_rust_extra_src(),
    RsxOut = xar_st_m_rs(RsxSrc, al_cdr(xar_parse_lisp(RsxSrc)), "rust", nil),
    RsxOk = case al_truthy(xar_has_all(RsxOut, "sum_slice(&p_2, -1)", "al_vec_ref(p, -1)")) of
        true ->
            xar_t18_st_run_rust(
                Td,
                "t21b_bor_extra",
                "",
                RsxOut,
                "fn main() { println!(\"{}\", run_rs_bor()); }\n",
                "67"
            );
        false -> nil
    end,
    CppOk = xar_t21b_run_cpp(Td, Cpp, "48"),
    FGo = xar_path_join(Td, "t21b_bor.go"),
    _Wg = write_file(FGo, GoS),
    GfOk = begin
        {values, Ok_2, _E_2} = xar_validate_go(FGo),
        Ok_2
    end,
    _Ug = xar_safe_unlink(FGo),
    GoxSrc = xar_t21b_go_live_src(),
    GoxOut = xar_st_m_rs(GoxSrc, al_cdr(xar_parse_lisp(GoxSrc)), "go", nil),
    GoOk = case al_truthy(GfOk) of
        true ->
            xar_t18_st_run_go(
                Td,
                "t21bbor",
                GoxOut,
                "fmt.Println(runGoBor([]int64{10, 20, 30}, []int64{7, 8}))",
                "8"
            );
        false -> nil
    end,
    FErl = xar_path_join(Td, "alien_mod.erl"),
    _We = write_file(FErl, Erl),
    ErlOk = begin
        {values, Ok_3, _E_3} = xar_validate_erl(FErl, Td),
        Ok_3
    end,
    _Ue = xar_safe_unlink(FErl),
    SkOk = xar_t21b_check_swift_kotlin(Td, Sw, Kt),
    Ok_4 = case al_truthy(PyOk) of
        true ->
            case al_truthy(JsOk) of
                true ->
                    case al_truthy(TsOk) of
                        true ->
                            case al_truthy(RsOk) of
                                true ->
                                    case al_truthy(RsxOk) of
                                        true ->
                                            case al_truthy(CppOk) of
                                                true ->
                                                    case al_truthy(GoOk) of
                                                        true ->
                                                            case al_truthy(ErlOk) of true -> SkOk; false -> nil end;
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    case (not al_truthy(Ok_4)) of
        true -> print(("  t21b-borrows tc flags: py=" ++ al_str(PyOk) ++ " js=" ++ al_str(JsOk) ++ " ts=" ++ al_str(TsOk) ++ " rs=" ++ al_str(RsOk) ++ " rsx=" ++ al_str(RsxOk) ++ " cpp=" ++ al_str(CppOk) ++ " gf=" ++ al_str(GfOk) ++ " go=" ++ al_str(GoOk) ++ " erl=" ++ al_str(ErlOk) ++ " sk=" ++ al_str(SkOk)));
        false -> nil
    end,
    Ok_4.

%% Wave-T21 Pillar B render check: idiomatic `&T` borrow views across all 9 targets, exact compact round-trip,
%% and live toolchain verification (`rustc`, `g++ -std=c++20`, `tsc`, `python3`, `node`, `gofmt`/`go`, `erlc`, `swiftc`, `kotlinc`).
% !caps: (!io !fs !exec !try)
% -spec xar_st_t18c_borrows(any()) -> boolean().
xar_st_t18c_borrows(Td) ->
    Sa = xar_t21b_all_types_src(),
    Fa = al_cdr(xar_parse_lisp(Sa)),
    Py = xar_st_m_rs(Sa, Fa, "py", nil),
    Ts = xar_st_m_rs(Sa, Fa, "ts", nil),
    Rs = xar_st_m_rs(Sa, Fa, "rust", nil),
    Cpp = xar_st_m_rs(Sa, Fa, "cpp", nil),
    GoS = xar_st_m_rs(Sa, Fa, "go", nil),
    Sw = xar_st_m_rs(Sa, Fa, "swift", nil),
    Kt = xar_st_m_rs(Sa, Fa, "kotlin", nil),
    Erl = xar_st_m_rs(Sa, Fa, "erl", nil),
    Cpt = xar_st_m_rcmp_src(Sa, Fa, #{}),
    POk = xar_t21b_chk_primary(Py, Ts, Rs, Cpp),
    SOk = xar_t21b_chk_secondary(GoS, Sw, Kt, Erl, Cpt),
    Sl = xar_t21b_live_src(),
    Fl = al_cdr(xar_parse_lisp(Sl)),
    TcOk = xar_t21b_check_toolchains(
        Td,
        xar_st_m_rs(Sl, Fl, "py", nil),
        xar_st_m_rs(Sl, Fl, "js", nil),
        xar_st_m_rs(Sl, Fl, "ts", nil),
        xar_st_m_rs(Sl, Fl, "rust", nil),
        xar_st_m_rs(Sl, Fl, "cpp", nil),
        xar_st_m_rs(Sl, Fl, "go", nil),
        xar_st_m_rs(Sl, Fl, "erl", nil),
        xar_st_m_rs(Sl, Fl, "swift", nil),
        xar_st_m_rs(Sl, Fl, "kotlin", nil)
    ),
    NestOk = xar_t21b_chk_cpp_nested(Td),
    ScmtOk = xar_t21b_chk_sym_cmt(Td),
    RcmtOk = xar_t21b_chk_rec_cmt(Td),
    Ok = case al_truthy(POk) of
        true ->
            case al_truthy(SOk) of
                true ->
                    case al_truthy(TcOk) of
                        true ->
                            case al_truthy(NestOk) of
                                true ->
                                    case al_truthy(ScmtOk) of true -> RcmtOk; false -> nil end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    xar_st_report(
        "t21b-borrow-views (9 views + compact + live toolchains)",
        Ok,
        case al_truthy(Ok) of
            true -> "all 9 idiomatic &T views, compact round-trip, Rust &arg/re-lend/slice-idx, nested C++ const&, sym-cmt/rec-cmt sanitize, and live toolchains OK";
            false -> ("primary=" ++ al_str(POk) ++ " secondary=" ++ al_str(SOk) ++ " toolchains=" ++ al_str(TcOk) ++ " cpp-nested=" ++ al_str(NestOk) ++ " sym-cmt=" ++ al_str(ScmtOk) ++ " rec-cmt=" ++ al_str(RcmtOk))
        end
    ).

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_nth(I, L) when is_list(L), I >= 0 ->
    case I < length(L) of
        true -> lists:nth(I + 1, L);
        false -> nil
    end;
al_nth(_, _) -> nil.

al_car([H | _]) -> H;
al_car(_) -> nil.

al_cdr([_ | T]) -> T;
al_cdr(_) -> nil.

al_str(X) when is_integer(X) -> integer_to_list(X);
al_str(X) when is_float(X) -> float_to_list(X, [{decimals, 16}, compact]);
al_str(X) when is_atom(X) -> atom_to_list(X);
al_str(X) when is_list(X) -> X;
al_str(X) -> lists:flatten(io_lib:format("~p", [X])).

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

