% [Alien pure view (erlang) | 9 fns, 0 structs | 5 effectful]
% effects: sys-exec=5
-module(alien_mod).
-export([xar_t21a_test_run/1]).

%% Render Alien source string `src` to `lang` (`compact-src` / `compact-ast` supported).
% local
% -spec xar_t21a_test_render(string(), string()) -> string().
xar_t21a_test_render(Src, Lang) ->
    Pres = xar_parse_lisp(Src),
    case al_null(al_car(Pres)) of
        true -> error(("t21a-test parse error: " ++ al_cdr(Pres)));
        false ->
            Forms = al_cdr(Pres),
            case (Lang =:= "compact-src") of
                true -> xar_st_m_rcmp_src(Src, Forms, #{});
                false -> case (Lang =:= "compact-ast") of
                    true -> xar_st_m_rcmp(Forms, "", #{});
                    false -> xar_st_m_rs(Src, Forms, Lang, nil)
                end
            end
    end.

%% True when none of `needles` occurs in `hay`.
% local
% -spec xar_t21a_has_none(string(), any()) -> boolean().
xar_t21a_has_none(Hay, Needles) ->
    case (Needles =:= nil orelse Needles =:= []) of
        true -> true;
        false -> case al_truthy(xar_str_contains_p(Hay, al_car(Needles))) of
            true -> nil;
            false -> xar_t21a_has_none(Hay, al_cdr(Needles))
        end
    end.

%% Compile and execute a rendered Go program with a custom `main` driver body, reporting `[SKIP]` if `go` is absent.
% local
% !caps: (!io !fs !exec)
% -spec xar_t21a_run_go(any(), string(), string(), string(), string()) -> boolean().
xar_t21a_run_go(Td, Tag, Src, Driver, Want) ->
    Gob = xar_which_cached("go", (Td ++ "/x")),
    case (Gob =:= "") of
        true ->
            xar_skip("go", (Tag ++ " go build"), (Td ++ "/x")),
            true;
        false ->
            PkgLine = "package alien\n",
            Pos = string_find(Src, PkgLine, 0),
            Hdr = ("package main\nimport \"fmt\"\nfunc main() { " ++ Driver ++ " }\n"),
            Full = case (Pos >= 0) of
                true -> (al_sub(Src, 0, Pos) ++ Hdr ++ al_sub(Src, al_wrap((Pos + al_len(PkgLine))), al_len(Src)));
                false -> Src
            end,
            Gp = xar_path_join(Td, (Tag ++ "_main.go")),
            Bin = xar_path_join(Td, (Tag ++ "_bin")),
            write_file(Gp, Full),
            Bres = sys_exec([Gob, "build", "-o", Bin, Gp], ""),
            xar_safe_unlink(Gp),
            case (not (al_car(Bres) =:= 0)) of
                true ->
                    xar_safe_unlink(Bin),
                    nil;
                false ->
                    Rres = sys_exec([Bin], ""),
                    xar_safe_unlink(Bin),
                    ((al_car(Rres) =:= 0) andalso (xar_trim(al_car(al_cdr(Rres))) =:= Want))
            end
    end.

%% Run `tsc --noEmit` on `ts` when `tsc` is installed, reporting `[SKIP]` otherwise.
% local
% !caps: (!io !fs !exec)
% -spec xar_t21a_check_tsc(any(), string(), string()) -> boolean().
xar_t21a_check_tsc(Td, Stem, Ts) ->
    Tsc = xar_which_cached("tsc", Td),
    case (Tsc =:= "") of
        true ->
            xar_skip("tsc", ("t21a " ++ Stem ++ " ts"), (Td ++ "/x")),
            true;
        false ->
            Fp = xar_path_join(Td, (Stem ++ ".ts")),
            write_file(Fp, Ts),
            R = sys_exec([Tsc, "--noEmit", "--strict", "--target", "ES2022", Fp], ""),
            xar_safe_unlink(Fp),
            (al_car(R) =:= 0)
    end.

%% Run `swiftc -parse` when `swiftc` is installed, reporting `[SKIP]` otherwise.
% local
% !caps: (!io !fs !exec)
% -spec xar_t21a_check_swift(any(), string(), string()) -> boolean().
xar_t21a_check_swift(Td, Stem, Code) ->
    Sw = xar_which_cached("swiftc", Td),
    case (Sw =:= "") of
        true ->
            xar_skip("swiftc", ("t21a " ++ Stem ++ " swift"), (Td ++ "/x")),
            true;
        false ->
            Fp = xar_path_join(Td, (Stem ++ ".swift")),
            write_file(Fp, Code),
            R = sys_exec([Sw, "-parse", Fp], ""),
            xar_safe_unlink(Fp),
            (al_car(R) =:= 0)
    end.

%% Run `kotlinc` when installed, reporting `[SKIP]` otherwise.
% local
% !caps: (!io !fs !exec)
% -spec xar_t21a_check_kotlin(any(), string(), string()) -> boolean().
xar_t21a_check_kotlin(Td, Stem, Code) ->
    Kt = xar_which_cached("kotlinc", Td),
    case (Kt =:= "") of
        true ->
            xar_skip("kotlinc", ("t21a " ++ Stem ++ " kotlin"), (Td ++ "/x")),
            true;
        false ->
            Fp = xar_path_join(Td, (Stem ++ ".kt")),
            Jar = xar_path_join(Td, (Stem ++ ".jar")),
            write_file(Fp, Code),
            R = sys_exec([Kt, Fp, "-d", Jar], ""),
            xar_safe_unlink(Fp),
            xar_safe_unlink(Jar),
            (al_car(R) =:= 0)
    end.

%% Canonical Section 2.1 / 8.2 newtype fixture covering primitive, custom-field, string, heap, affine, refined, and generic
%% newtypes, plus a `&Scores` borrow of a plain heap newtype.
% local
% -spec xar_t21a_fixture_src() -> string().
xar_t21a_fixture_src() ->
    ("(newtype UserId i64)\n" ++ "(newtype Price f64 amount)\n" ++ "(newtype Name str)\n" ++ "(newtype Scores (vec i64))\n" ++ "(newtype Buf (!vec i64))\n" ++ "(newtype Port (i64 p (and (>= p 1) (<= p 65535))))\n" ++ "(newtype (Tagged a) a)\n" ++ "(def add-ids ((a UserId) (b UserId)) -> UserId\n" ++ "  (make-userid (+ (userid-val a) (userid-val b))))\n" ++ "(def bump-price ((p Price)) -> f64\n" ++ "  (f64+ (price-amount p) 1.5))\n" ++ "(def unwrap-tag ((t (Tagged i64))) -> i64\n" ++ "  (tagged-val t))\n" ++ "(def first-score ((s &Scores)) -> i64\n" ++ "  (if (> (vec-len (scores-val s)) 0) 1 0))\n" ++ "(def run-nt () -> i64\n" ++ "  (+ (userid-val (add-ids (make-userid 20) (make-userid 22)))\n" ++ "     (unwrap-tag (make-tagged 0))))\n").

%% Check exact Section 8.2 text expectations and absence of broken `newtype(` calls across all 9 views.
% local
% -spec xar_t21a_text_ok(string(), string(), string(), string(), string(), string(), string(), string(), string()) -> boolean().
xar_t21a_text_ok(Py, Js, Ts, Rs, Go, Cpp, Sw, Kt, Erl) ->
    NoBroken = ["newtype(", "al_toplevel"],
    case al_truthy(xar_t15_test_has_list(
        Py,
        [
            "from typing import Any, NewType",
            "UserId = NewType(\"UserId\", int)",
            "Price = NewType(\"Price\", float)",
            "UserId("
        ]
    )) of
        true ->
            case al_truthy(xar_t21a_has_none(Py, NoBroken)) of
                true ->
                    case al_truthy(xar_t15_test_has_list(Js, ["@typedef {bigint} UserId", "@typedef {number} Price"])) of
                        true ->
                            case al_truthy(xar_t21a_has_none(Js, NoBroken)) of
                                true ->
                                    case al_truthy(xar_t15_test_has_list(
                                        Ts,
                                        [
                                            "type UserId = bigint & { readonly __brand: \"UserId\" };",
                                            "type Price = number & { readonly __brand: \"Price\" };",
                                            "type Tagged<A> = A & { readonly __brand: \"Tagged\" };",
                                            "as UserId)",
                                            "as bigint)"
                                        ]
                                    )) of
                                        true ->
                                            case al_truthy(xar_t21a_has_none(Ts, NoBroken)) of
                                                true ->
                                                    case al_truthy(xar_t15_test_has_list(
                                                        Rs,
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
                                                    )) of
                                                        true ->
                                                            case al_truthy(xar_t21a_has_none(Rs, NoBroken)) of
                                                                true ->
                                                                    case al_truthy(xar_t15_test_has_list(
                                                                        Go,
                                                                        [
                                                                            "type UserId int64",
                                                                            "type Price float64",
                                                                            "type Tagged[A any] struct{ Val A }",
                                                                            "UserId(",
                                                                            "int64(",
                                                                            ".Val"
                                                                        ]
                                                                    )) of
                                                                        true ->
                                                                            case al_truthy(xar_t21a_has_none(Go, NoBroken)) of
                                                                                true ->
                                                                                    case al_truthy(xar_t15_test_has_list(
                                                                                        Cpp,
                                                                                        [
                                                                                            "struct UserId { int64_t val; bool operator==(const UserId&) const = default; };",
                                                                                            "struct Price { double amount; bool operator==(const Price&) const = default; };",
                                                                                            "struct Tagged { A val; bool operator==(const Tagged&) const = default; };",
                                                                                            "UserId{",
                                                                                            ".val",
                                                                                            ".amount"
                                                                                        ]
                                                                                    )) of
                                                                                        true ->
                                                                                            case al_truthy(xar_t21a_has_none(Cpp, NoBroken)) of
                                                                                                true ->
                                                                                                    case al_truthy(xar_t15_test_has_list(
                                                                                                        Sw,
                                                                                                        [
                                                                                                            "struct UserId: Hashable { var val: Int64 }",
                                                                                                            "struct Price: Equatable { var amount: Double }",
                                                                                                            "struct Tagged<A> { var val: A }",
                                                                                                            "UserId(val: ",
                                                                                                            ".val",
                                                                                                            ".amount"
                                                                                                        ]
                                                                                                    )) of
                                                                                                        true ->
                                                                                                            case al_truthy(xar_t21a_has_none(Sw, NoBroken)) of
                                                                                                                true ->
                                                                                                                    case al_truthy(xar_t15_test_has_list(
                                                                                                                        Kt,
                                                                                                                        [
                                                                                                                            "@JvmInline value class UserId(val `val`: Long)",
                                                                                                                            "@JvmInline value class Price(val amount: Double)",
                                                                                                                            "@JvmInline value class Tagged<A>(val `val`: A)",
                                                                                                                            "UserId(",
                                                                                                                            ".`val`",
                                                                                                                            ".amount"
                                                                                                                        ]
                                                                                                                    )) of
                                                                                                                        true ->
                                                                                                                            case al_truthy(xar_t21a_has_none(Kt, NoBroken)) of
                                                                                                                                true ->
                                                                                                                                    case al_truthy(xar_t15_test_has_list(
                                                                                                                                        Erl,
                                                                                                                                        ["-opaque userid() :: integer().", "-opaque price() :: float().", "-opaque tagged(A) :: A."]
                                                                                                                                    )) of
                                                                                                                                        true ->
                                                                                                                                            xar_t21a_has_none(Erl, NoBroken);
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
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Run live toolchain compilation/execution checks on all 9 rendered views + compact verbatim + `->>` mirror.
% !caps: (!io !fs !exec !try)
% -spec xar_t21a_test_run(any()) -> boolean().
xar_t21a_test_run(Td) ->
    Src = xar_t21a_fixture_src(),
    Py = xar_t21a_test_render(Src, "py"),
    Js = xar_t21a_test_render(Src, "js"),
    Ts = xar_t21a_test_render(Src, "ts"),
    Rs = xar_t21a_test_render(Src, "rust"),
    Go = xar_t21a_test_render(Src, "go"),
    Cpp = xar_t21a_test_render(Src, "cpp"),
    Sw = xar_t21a_test_render(Src, "swift"),
    Kt = xar_t21a_test_render(Src, "kotlin"),
    Erl = xar_t21a_test_render(Src, "erl"),
    Csrc = xar_t21a_test_render(Src, "compact-src"),
    Cast = xar_t21a_test_render(Src, "compact-ast"),
    TxtOk = xar_t21a_text_ok(Py, Js, Ts, Rs, Go, Cpp, Sw, Kt, Erl),
    CmpOk = case al_truthy(xar_t15_test_has_list(Csrc, ["(newtype UserId i64)", "(make-userid 20)", "(userid-val a)"])) of
        true ->
            xar_t15_test_has_list(Cast, ["(newtype userid i64)", "(make-userid 20)", "(userid-val a)"]);
        false -> nil
    end,
    ThOk = case al_truthy(xar_thread_bad_head_p("newtype")) of
        true ->
            case al_truthy(xar_thread_bad_head_p("pack-dyn")) of
                true ->
                    case al_truthy(xar_thread_bad_head_p("quasiquote")) of
                        true ->
                            case al_truthy(xar_thread_bad_head_p("unquote")) of
                                true ->
                                    case al_truthy(xar_thread_bad_head_p("unquote-splicing")) of
                                        true ->
                                            xar_thread_bad_head_p("defmacro");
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
    PyOk = xar_st_run_py(Td, "t21a py", Py, "print(run_nt())", "42"),
    JsOk = xar_st_run_js(Td, "t21a js", Js, "console.log(runNt().toString());", "42"),
    TsOk = xar_t21a_check_tsc(Td, "t21a_nt", Ts),
    RsOk = xar_st_run_rust(Td, "t21a_rs", Rs, "fn main() { println!(\"{}\", run_nt()); }\n", "42"),
    GoOk = xar_t21a_run_go(Td, "t21ant", Go, "fmt.Println(runNt())", "42"),
    CppOk = xar_st_run_cpp_one(
        Td,
        "t21a_cpp",
        Cpp,
        "#include <iostream>\nint main() { std::cout << run_nt() << \"\\n\"; return 0; }\n",
        "42"
    ),
    ErlOk = xar_st_run_erl(Td, "t21a erl", Erl, "alien_mod:run_nt()", "42"),
    SwOk = case al_truthy(xar_st_sk_balanced_p(Sw)) of
        true ->
            xar_t21a_check_swift(Td, "t21a_nt", Sw);
        false -> nil
    end,
    KtOk = case al_truthy(xar_st_sk_balanced_p(Kt)) of
        true ->
            xar_t21a_check_kotlin(Td, "t21a_nt", Kt);
        false -> nil
    end,
    AllOk = case al_truthy(TxtOk) of
        true ->
            case al_truthy(CmpOk) of
                true ->
                    case al_truthy(ThOk) of
                        true ->
                            case al_truthy(PyOk) of
                                true ->
                                    case al_truthy(JsOk) of
                                        true ->
                                            case al_truthy(TsOk) of
                                                true ->
                                                    case al_truthy(RsOk) of
                                                        true ->
                                                            case al_truthy(GoOk) of
                                                                true ->
                                                                    case al_truthy(CppOk) of
                                                                        true ->
                                                                            case al_truthy(ErlOk) of
                                                                                true ->
                                                                                    case al_truthy(SwOk) of true -> KtOk; false -> nil end;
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
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    xar_st_report(
        "t21a-newtype-all-targets",
        AllOk,
        case al_truthy(AllOk) of
            true -> "all 9 targets + compact verbatim + Rust derives + Go u.Val + Kotlin value class + live toolchain checks ok";
            false -> ("txt=" ++ al_str(TxtOk) ++ " cmp=" ++ al_str(CmpOk) ++ " th=" ++ al_str(ThOk) ++ " py=" ++ al_str(PyOk) ++ " js=" ++ al_str(JsOk) ++ " ts=" ++ al_str(TsOk) ++ " rs=" ++ al_str(RsOk) ++ " go=" ++ al_str(GoOk) ++ " cpp=" ++ al_str(CppOk) ++ " erl=" ++ al_str(ErlOk) ++ " sw=" ++ al_str(SwOk) ++ " kt=" ++ al_str(KtOk))
        end
    ).

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_wrap(X) when is_integer(X) ->
    ((X + (1 bsl 60)) band ((1 bsl 61) - 1)) - (1 bsl 60).

al_len(nil) -> 0;
al_len({al_vec, L}) -> length(L);
al_len(M) when is_map(M) -> map_size(M);
al_len(L) when is_list(L) -> length(L);
al_len(B) when is_binary(B) -> byte_size(B).

al_sub({al_vec, L}, I, J) -> {al_vec, lists:sublist(L, I + 1, J - I)};
al_sub(L, I, J) when is_list(L) -> lists:sublist(L, I + 1, J - I).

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

