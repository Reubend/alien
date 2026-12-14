% [Alien pure view (erlang) | 54 fns, 0 structs | 27 effectful]
% effects: sys-exec=14
-module(alien_mod).
-export([xar_st_t18/1]).

%% Render Alien source inside `xa-try`, returning `(values ok output-or-error)`.
% local
% !caps: !try
% -spec xar_t18_st_try_render(string(), string()) -> any().
xar_t18_st_try_render(Src, Lang) ->
    Pres = xar_parse_lisp(Src),
    case al_null(al_car(Pres)) of
        true -> {values, nil, al_cdr(Pres)};
        false ->
            Forms = al_cdr(Pres),
            Tr = al_try(fun() -> case (Lang =:= "compact-src") of
        true -> xar_st_m_rcmp_src(Src, Forms, #{});
        false -> case (Lang =:= "compact-ast") of
            true -> xar_st_m_rcmp(Forms, "", #{});
            false -> xar_st_m_rs(Src, Forms, Lang, nil)
        end
    end end),
            case ((is_tuple(Tr) andalso element(1, Tr) =:= al_vec) andalso (al_at(Tr, 0) =:= ok)) of
                true -> {values, true, al_str(al_at(Tr, 1))};
                false ->
                    {values, nil, al_str(case (is_tuple(Tr) andalso element(1, Tr) =:= al_vec) of
    true -> al_at(Tr, 1);
    false -> Tr
end)}
            end
    end.

%% Confirm rendered output is non-empty and leaks zero internal Wave-T18 or Wave-T15 markers.
% local
% -spec xar_t18_st_no_markers_p(string()) -> boolean().
xar_t18_st_no_markers_p(Out) ->
    case (al_len(Out) > 0) of
        true ->
            xar_st_m_has_none(
                Out,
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
            );
        false -> nil
    end.

%% Verify a fail-closed diagnostic uses the exact Section 10.2 unsupported-construct format for `lang`.
% local
% -spec xar_t18_st_unsupported_p(string(), string()) -> boolean().
xar_t18_st_unsupported_p(Msg, Lang) ->
    case al_truthy(xar_str_contains_p(Msg, "render: ")) of
        true ->
            xar_str_contains_p(Msg, (" is not supported in " ++ Lang));
        false -> nil
    end.

%% Probe whether the resolved `python3` binary is Python 3.12+ (supporting PEP 695 `type X = ...`).
% local
% !caps: !exec
% -spec xar_t18_st_py312_p(string()) -> boolean().
xar_t18_st_py312_p(Pyb) ->
    case (Pyb =:= "") of
        true -> nil;
        false ->
            R = sys_exec([Pyb, "-c", "import sys; sys.exit(0 if sys.version_info >= (3, 12) else 1)"], ""),
            (al_car(R) =:= 0)
    end.

%% Rewrite top-level PEP 695 `type Name = ...` lines to `Name = ...` for Python < 3.12 live execution.
% local
% -spec xar_t18_st_py_compat_loop(string(), integer(), integer(), any()) -> string().
xar_t18_st_py_compat_loop(S, I, N, Acc) ->
    case (I >= N) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Nl = string_find(S, "\n", I),
            End = case (Nl < 0) of
                true -> N;
                false -> al_wrap((Nl + 1))
            end,
            Ln = al_sub(S, I, End),
            Ln2 = case ((al_len(Ln) > 5) andalso
                al_truthy(string_eq_at(Ln, 0, "type ")) andalso
                (string_find(Ln, " = ", 5) >= 0)) of
                true -> al_sub(Ln, 5, al_len(Ln));
                false -> Ln
            end,
            xar_t18_st_py_compat_loop(S, End, N, al_cons(Ln2, Acc))
    end.

%% Adapt rendered Python for live execution on Python < 3.12 while keeping Python 3.12+ input unmodified.
% local
% -spec xar_t18_st_py_compat(string(), boolean()) -> string().
xar_t18_st_py_compat(Py, Is312) ->
    case al_truthy(Is312) of
        true -> Py;
        false -> xar_t18_st_py_compat_loop(Py, 0, al_len(Py), nil)
    end.

%% Prefer `/usr/bin/python3` when executable to avoid wrapper overhead, else fall back to cached `python3`.
% local
% !caps: (!fs !exec)
% -spec xar_t18_st_py_bin(any()) -> string().
xar_t18_st_py_bin(Td) ->
    case al_truthy(xar_exec_file_p("/usr/bin/python3")) of
        true -> "/usr/bin/python3";
        false -> xar_which_cached("python3", Td)
    end.

%% Syntax-check and execute rendered Python with `tail`, adapting PEP 695 aliases only on Python < 3.12.
% local
% !caps: (!io !fs !exec)
% -spec xar_t18_st_run_py(any(), string(), string(), string(), string(), boolean()) -> boolean().
xar_t18_st_run_py(Td, Label, Py, Tail, Want, Is312) ->
    Pyb = xar_t18_st_py_bin(Td),
    case (Pyb =:= "") of
        true ->
            xar_skip("python3", Label, (Td ++ "/x")),
            true;
        false ->
            Code = xar_t18_st_py_compat(Py, Is312),
            R = sys_exec([Pyb, "-"], (Code ++ "\n" ++ Tail ++ "\n")),
            Got = xar_trim(al_car(al_cdr(R))),
            case ((al_car(R) =:= 0) andalso (Got =:= Want)) of
                true -> true;
                false ->
                    print(("  " ++ Label ++ " py: rc=" ++ al_str(al_car(R)) ++ " got=" ++ Got ++ " want=" ++ Want ++ " err=" ++ xar_trim(al_nth(2, R)))),
                    nil
            end
    end.

%% Compile and execute the typed Swift view, or report the underlying tool is absent.
% local
% !caps: (!io !fs !exec)
% -spec xar_t18_st_check_swift(any(), string(), string()) -> boolean().
xar_t18_st_check_swift(Td, Stem, Code) ->
    Swb = xar_which_cached("swiftc", Td),
    case (Swb =:= "") of
        true ->
            xar_skip("swiftc", (Stem ++ " swift build+run"), (Td ++ "/x")),
            true;
        false ->
            P = xar_path_join(Td, (Stem ++ ".swift")),
            Bin = xar_path_join(Td, Stem),
            Tail = ("\nprint([classify(1), classify(2), opt(nil), opt(3), " ++ "closed([\":a\": 7]), closed([\":a\": 7, \":b\": 8]), closed([\":b\": 8])].map { String($0) }.joined(separator: \"|\"))\n"),
            _W = write_file(P, (Code ++ Tail)),
            R = sys_exec([Swb, P, "-o", Bin], ""),
            Run = case (al_car(R) =:= 0) of
                true -> sys_exec([Bin], "");
                false -> R
            end,
            xar_safe_unlink(P),
            xar_safe_unlink(Bin),
            ((al_car(Run) =:= 0) andalso (xar_trim(al_car(al_cdr(Run))) =:= "7|8|0|3|1|1|0"))
    end.

%% Compile and execute the typed Kotlin view, checking both the compiler and Java launcher.
% local
% !caps: (!io !fs !exec)
% -spec xar_t18_st_check_kotlin(any(), string(), string()) -> boolean().
xar_t18_st_check_kotlin(Td, Stem, Code) ->
    Ktb = xar_which_cached("kotlinc", Td),
    Java = xar_which_cached("java", Td),
    case (Ktb =:= "") of
        true -> xar_skip("kotlinc", (Stem ++ " kotlin build+run"), (Td ++ "/x")),
        true;
        false -> case (Java =:= "") of
            true -> xar_skip("java", (Stem ++ " kotlin build+run"), (Td ++ "/x")),
            true;
            false -> P = xar_path_join(Td, (Stem ++ ".kt")),
            Jar = xar_path_join(Td, (Stem ++ ".jar")),
            Tail = ("\nfun main() { println(listOf(classify(1L), classify(2L), opt(null), opt(3L), " ++ "closed(mapOf(\":a\" to 7L)), closed(mapOf(\":a\" to 7L, \":b\" to 8L)), " ++ "closed(mapOf(\":b\" to 8L))).joinToString(\"|\")) }\n"),
            _W = write_file(P, (Code ++ Tail)),
            R = sys_exec([Ktb, P, "-include-runtime", "-d", Jar], ""),
            Run = case (al_car(R) =:= 0) of
                true -> sys_exec([Java, "-jar", Jar], "");
                false -> R
            end,
            xar_safe_unlink(P),
            xar_safe_unlink(Jar),
            ((al_car(Run) =:= 0) andalso (xar_trim(al_car(al_cdr(Run))) =:= "7|8|0|3|1|1|0"))
        end
    end.

%% Build, vet, and execute a rendered Go view with a `main` driver in an offline temporary Go module.
% local
% !caps: (!io !fs !exec)
% -spec xar_t18_st_run_go(any(), string(), string(), string(), string()) -> boolean().
xar_t18_st_run_go(Td, Tag, GoSrc, DriverBody, Want) ->
    Gob = xar_which_cached("go", (Td ++ "/x")),
    case (Gob =:= "") of
        true ->
            xar_skip("go", (Tag ++ " go build+run"), (Td ++ "/x")),
            true;
        false ->
            Dir = xar_path_join(Td, (Tag ++ "_go")),
            _Mk = sys_mkdir(Dir),
            PkgLine = "package alien\n",
            Pos = string_find(GoSrc, PkgLine, 0),
            View = case (Pos >= 0) of
                true -> (al_sub(GoSrc, 0, Pos) ++ "package main\n" ++ al_sub(GoSrc, al_wrap((Pos + al_len(PkgLine))), al_len(GoSrc)));
                false -> GoSrc
            end,
            Drv = ("package main\nimport \"fmt\"\nfunc main() {\n" ++ DriverBody ++ "\n}\n"),
            _M = write_file(xar_path_join(Dir, "go.mod"), ("module " ++ Tag ++ "\n\ngo 1.21\n")),
            _V = write_file(xar_path_join(Dir, "view.go"), View),
            _D = write_file(xar_path_join(Dir, "driver_main.go"), Drv),
            Sh = "cd \"$2\" && export GOFLAGS=-mod=mod GOTOOLCHAIN=local GOPROXY=off && \"$1\" vet ./... && \"$1\" build -o run_bin ./... && ./run_bin",
            R = sys_exec(["/bin/sh", "-c", Sh, "_", Gob, Dir], ""),
            sys_exec(["/bin/rm", "-rf", "--", Dir], ""),
            case ((al_car(R) =:= 0) andalso (xar_trim(al_car(al_cdr(R))) =:= Want)) of
                true -> true;
                false ->
                    print(("  " ++ Tag ++ " go: rc=" ++ al_str(al_car(R)) ++ " out=" ++ xar_trim(al_car(al_cdr(R))) ++ " err=" ++ xar_trim(al_nth(2, R)))),
                    nil
            end
    end.

%% Compile and execute a rendered Rust program with optional prelude and `main` tail under `rustc`.
% local
% !caps: (!io !fs !exec)
% -spec xar_t18_st_run_rust(any(), string(), string(), string(), string(), string()) -> boolean().
xar_t18_st_run_rust(Td, Stem, Hdr, Rs, Tail, Want) ->
    Rc = xar_which_cached("rustc", Td),
    case (Rc =:= "") of
        true ->
            xar_skip("rustc", (Stem ++ " rust run"), (Td ++ "/x")),
            true;
        false ->
            Src = xar_path_join(Td, (Stem ++ ".rs")),
            Exe = xar_path_join(Td, (Stem ++ "_bin")),
            Full = (case (al_len(Hdr) > 0) of
    true -> (Hdr ++ "\n");
    false -> ""
end ++ Rs ++ "\n" ++ Tail ++ "\n"),
            _W = write_file(Src, Full),
            Cr = sys_exec([Rc, "--edition=2021", "-o", Exe, Src], ""),
            xar_safe_unlink(Src),
            case (not (al_car(Cr) =:= 0)) of
                true ->
                    print(("  " ++ Stem ++ " rustc: " ++ xar_trim(al_nth(2, Cr)))),
                    nil;
                false ->
                    Rr = sys_exec([Exe], ""),
                    xar_safe_unlink(Exe),
                    case ((al_car(Rr) =:= 0) andalso (xar_trim(al_car(al_cdr(Rr))) =:= Want)) of
                        true -> true;
                        false ->
                            print(("  " ++ Stem ++ " rust run: rc=" ++ al_str(al_car(Rr)) ++ " out=" ++ xar_trim(al_car(al_cdr(Rr))) ++ " err=" ++ xar_trim(al_nth(2, Rr)))),
                            nil
                    end
            end
    end.

%% Verbatim Contract Section 7 worked examples fixture (`route`, `describe`, `f`, `g`, `h`).
% local
% -spec xar_t18_st_sec7_src() -> string().
xar_t18_st_sec7_src() ->
    ("(type Req (record (:method str) (:path str) (:timeout :opt i64)))\n" ++ "(def route ((q Req)) -> i64\n" ++ "  (match q\n" ++ "    ((record (:method \"GET\") (:path p) (:timeout :opt tmo 5000)) (+ (len p) tmo))\n" ++ "    ((record (:method m) (:path _) (:timeout :opt _)) (len m))))\n" ++ "(def describe (v)\n" ++ "  (match v\n" ++ "    (nil 0)\n" ++ "    ((: n i64) n)\n" ++ "    ((: s str) (len s))\n" ++ "    ((record (:path p) &open) (len p))))\n" ++ "(def f (v) (match v ((record (:a x)) x) (_ 'no)))\n" ++ "(def g (v) (if-match (record (:a (: x i64)) &open) v (* x 2) -1))\n" ++ "(def h (a b) (if-some ((x a) (y (+ x b))) (list x y) 'none))\n").

%% Reduced Erlang Section 7 fixture omitting only `(: s str)` (which BEAM erases with integer lists).
% local
% -spec xar_t18_st_sec7_erl_src() -> string().
xar_t18_st_sec7_erl_src() ->
    ("(type Req (record (:method str) (:path str) (:timeout :opt i64)))\n" ++ "(def route ((q Req)) -> i64\n" ++ "  (match q\n" ++ "    ((record (:method \"GET\") (:path p) (:timeout :opt tmo 5000)) (+ (len p) tmo))\n" ++ "    ((record (:method m) (:path _) (:timeout :opt _)) (len m))))\n" ++ "(def describe (v)\n" ++ "  (match v\n" ++ "    (nil 0)\n" ++ "    ((: n i64) n)\n" ++ "    ((record (:path p) &open) (len p))))\n" ++ "(def f (v) (match v ((record (:a x)) x) (_ 'no)))\n" ++ "(def g (v) (if-match (record (:a (: x i64)) &open) v (* x 2) -1))\n" ++ "(def h (a b) (if-some ((x a) (y (+ x b))) (list x y) 'none))\n").

%% Python driver exercising all 17 Contract Section 7 assertions including Match failure and BigInt rejection.
% local
% -spec xar_t18_st_sec7_py_drv() -> string().
xar_t18_st_sec7_py_drv() ->
    ("def _mf(fn):\n" ++ "    try:\n" ++ "        fn()\n" ++ "        return 'noerr'\n" ++ "    except Exception as e:\n" ++ "        return 'mf' if 'Match failure' in str(e) else 'other:' + str(e)\n" ++ "out = [\n" ++ "    str(route({sym(':method'): 'GET', sym(':path'): '/ab'})),\n" ++ "    str(route({sym(':method'): 'GET', sym(':path'): '/ab', sym(':timeout'): 7})),\n" ++ "    str(route({sym(':method'): 'POST', sym(':path'): '/'})),\n" ++ "    str(describe(None)), str(describe(7)), str(describe('abc')),\n" ++ "    str(describe({sym(':path'): 'xy', sym(':z'): 1})),\n" ++ "    _mf(lambda: describe(sym('q'))),\n" ++ "    _mf(lambda: describe(1152921504606846976 * 4)),\n" ++ "    str(f({sym(':a'): 1})), str(f({sym(':a'): 1, sym(':b'): 2}) == sym('no')),\n" ++ "    str(f({sym(':a'): None}) is None), str(f({}) == sym('no')),\n" ++ "    str(g({sym(':a'): 4, sym(':q'): 0})), str(g({sym(':a'): 's'})),\n" ++ "    str(h(1, 2)), str(h(None, 2) == sym('none')),\n" ++ "]\n" ++ "print('|'.join(out))\n").

%% JavaScript/TypeScript driver exercising all 17 Contract Section 7 assertions.
% local
% -spec xar_t18_st_sec7_js_drv(boolean()) -> string().
xar_t18_st_sec7_js_drv(IsTs) ->
    Ta = case al_truthy(IsTs) of
        true -> ": () => unknown";
        false -> ""
    end,
    Tr = case al_truthy(IsTs) of
        true -> ": string";
        false -> ""
    end,
    Ea = case al_truthy(IsTs) of
        true -> ": any";
        false -> ""
    end,
    Ma = case al_truthy(IsTs) of
        true -> "<any, any>";
        false -> ""
    end,
    ("function _mf(fn" ++ Ta ++ ")" ++ Tr ++ " {\n" ++ "  try { fn(); return 'noerr'; }\n" ++ "  catch (e" ++ Ea ++ ") { return String(e && e.message || e).includes('Match failure') ? 'mf' : 'other'; }\n" ++ "}\n" ++ "const out = [\n" ++ "  String(route(new Map" ++ Ma ++ "([[sym(':method'), 'GET'], [sym(':path'), '/ab']]))),\n" ++ "  String(route(new Map" ++ Ma ++ "([[sym(':method'), 'GET'], [sym(':path'), '/ab'], [sym(':timeout'), 7n]]))),\n" ++ "  String(route(new Map" ++ Ma ++ "([[sym(':method'), 'POST'], [sym(':path'), '/']]))),\n" ++ "  String(describe(null)), String(describe(7n)), String(describe('abc')),\n" ++ "  String(describe(new Map" ++ Ma ++ "([[sym(':path'), 'xy'], [sym(':z'), 1n]]))),\n" ++ "  _mf(() => describe(sym('q'))),\n" ++ "  _mf(() => describe(1152921504606846976n * 4n)),\n" ++ "  String(f(new Map" ++ Ma ++ "([[sym(':a'), 1n]]))),\n" ++ "  String(f(new Map" ++ Ma ++ "([[sym(':a'), 1n], [sym(':b'), 2n]])) === sym('no')),\n" ++ "  String(f(new Map" ++ Ma ++ "([[sym(':a'), null]])) === null),\n" ++ "  String(f(new Map" ++ Ma ++ "()) === sym('no')),\n" ++ "  String(g(new Map" ++ Ma ++ "([[sym(':a'), 4n], [sym(':q'), 0n]]))),\n" ++ "  String(g(new Map" ++ Ma ++ "([[sym(':a'), 's']]))),\n" ++ "  (h(1n, 2n)" ++ case al_truthy(IsTs) of
    true -> " as any";
    false -> ""
end ++ ").map(String).join(','),\n" ++ "  String(h(null, 2n) === sym('none')),\n" ++ "];\n" ++ "console.log(out.join('|'));\n").

%% Erlang eval expression checking all 16 reduced Contract Section 7 assertions.
% local
% -spec xar_t18_st_sec7_erl_expr() -> string().
xar_t18_st_sec7_erl_expr() ->
    ("begin MF = fun(Fn) -> try Fn(), noerr catch error:match_failure -> mf end end, " ++ "{alien_mod:route(#{':method' => \"GET\", ':path' => \"/ab\"}), " ++ "alien_mod:route(#{':method' => \"GET\", ':path' => \"/ab\", ':timeout' => 7}), " ++ "alien_mod:route(#{':method' => \"POST\", ':path' => \"/\"}), " ++ "alien_mod:describe(nil), alien_mod:describe(7), " ++ "alien_mod:describe(#{':path' => \"xy\", ':z' => 1}), " ++ "MF(fun() -> alien_mod:describe(q) end), " ++ "MF(fun() -> alien_mod:describe(1152921504606846976 * 4) end), " ++ "alien_mod:f(#{':a' => 1}), alien_mod:f(#{':a' => 1, ':b' => 2}), " ++ "alien_mod:f(#{':a' => nil}), alien_mod:f(#{}), " ++ "alien_mod:g(#{':a' => 4, ':q' => 0}), alien_mod:g(#{':a' => \"s\"}), " ++ "alien_mod:h(1, 2), alien_mod:h(nil, 2)} end").

%% Self-test 1: Contract Section 7 worked examples across Py/JS/TS/Erlang plus Erlang fail-closed str check.
% local
% !caps: (!io !fs !exec !try)
% -spec xar_t18_st_sec7_dyn(any(), boolean()) -> boolean().
xar_t18_st_sec7_dyn(Td, Is312) ->
    Src = xar_t18_st_sec7_src(),
    Esrc = xar_t18_st_sec7_erl_src(),
    Py = xar_t15_test_render(Src, "py"),
    Js = xar_t15_test_render(Src, "js"),
    Ts = xar_t15_test_render(Src, "ts"),
    Erl = xar_t15_test_render(Esrc, "erl"),
    PyWant = "5003|10|4|0|7|3|2|mf|mf|1|True|True|True|8|-1|[1, 3]|True",
    JsWant = "5003|10|4|0|7|3|2|mf|mf|1|true|true|true|8|-1|1,3|true",
    ErlWant = "{5003,10,4,0,7,2,mf,mf,1,no,nil,no,8,-1,[1,3],none}",
    Nom = case al_truthy(xar_t18_st_no_markers_p(Py)) of
        true ->
            case al_truthy(xar_t18_st_no_markers_p(Js)) of
                true ->
                    case al_truthy(xar_t18_st_no_markers_p(Ts)) of
                        true ->
                            xar_t18_st_no_markers_p(Erl);
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    OkPy = xar_t18_st_run_py(Td, "t18-sec7-py", Py, xar_t18_st_sec7_py_drv(), PyWant, Is312),
    OkJs = xar_st_run_js(Td, "t18-sec7-js", Js, xar_t18_st_sec7_js_drv(nil), JsWant),
    OkTs = xar_st_run_ts(Td, "t18_sec7_ts", Ts, xar_t18_st_sec7_js_drv(true), JsWant),
    OkErl = xar_st_run_erl(Td, "t18-sec7-erl", Erl, xar_t18_st_sec7_erl_expr(), ErlWant),
    {values, EfOk, EfMsg} = xar_t18_st_try_render(Src, "erl"),
    {values, TscOk, TscErr} = xar_t15_test_check_tsc(Td, "t18_sec7", Ts),
    ErlFc = case (not al_truthy(EfOk)) of
        true ->
            xar_str_contains_p(EfMsg, "render: type pattern str is not supported in erl");
        false -> nil
    end,
    Ok = case al_truthy(Nom) of
        true ->
            case al_truthy(OkPy) of
                true ->
                    case al_truthy(OkJs) of
                        true ->
                            case al_truthy(OkTs) of
                                true ->
                                    case al_truthy(TscOk) of
                                        true ->
                                            case al_truthy(OkErl) of true -> ErlFc; false -> nil end;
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
        "t18-sec7-dynamic",
        Ok,
        case al_truthy(Ok) of
            true -> "Contract sec 7 (route/describe/f/g/h) live parity on py/js/ts/erl + erl fail-closed (: s str) ok";
            false ->
                (xar_st_m_flags(
            ("nom")(Nom),
            ("py")(OkPy),
            ("js")(OkJs),
            ("ts")(OkTs),
            ("erl")(OkErl),
            ("erl-fc")(ErlFc)
        ) ++ " tsc=" ++ xar_okstr(TscOk, TscErr) ++ case al_truthy(ErlFc) of
            true -> "";
            false -> (" erl-msg=" ++ EfMsg)
        end)
        end
    ).

%% Shared edge-case fixture avoiding `(: s str)` and PEP 634 ADT match so it executes on `/usr/bin/python3`, js, ts, and erl.
% local
% -spec xar_t18_st_sem_src() -> string().
xar_t18_st_sem_src() ->
    ("(def phase-order (v)\n" ++ "  (match v\n" ++ "    ((record (:a :opt x (error \"d1\")) (:b 1)) x)\n" ++ "    (_ 42)))\n" ++ "(def nested-phase (v)\n" ++ "  (match v\n" ++ "    ((record (:left (record (:x :opt xv (error \"ld\")))) (:right (record (:ok 1)))) xv)\n" ++ "    (_ 99)))\n" ++ "(def dflt-order (v)\n" ++ "  (match v\n" ++ "    ((record (:a :opt x (error \"first\")) (:b :opt y (error \"second\"))) (list x y))\n" ++ "    (_ 'miss)))\n" ++ "(def dflt-scope (v)\n" ++ "  (let ((x 100))\n" ++ "    (match v\n" ++ "      ((record (:x x) (:y :opt y (+ x 1))) (list x y))\n" ++ "      (_ 'miss))))\n" ++ "(def dflt-guard-trap (v)\n" ++ "  (match v\n" ++ "    ((record (:a :opt x (error \"boom\"))) :when nil x)\n" ++ "    (_ 55)))\n" ++ "(def dflt-once (v bump)\n" ++ "  (match v\n" ++ "    ((record (:a :opt x (funcall bump))) :when (> x 0) (+ x x))\n" ++ "    (_ -1)))\n" ++ "(def nil-cases (v)\n" ++ "  (match v\n" ++ "    ((record (:a nil)) 'req-nil)\n" ++ "    ((record (:a x)) (list 'req-val x))\n" ++ "    ((record (:b :opt nil)) 'opt-nil)\n" ++ "    ((record (:b :opt x)) (list 'opt-val x))\n" ++ "    (_ 'other)))\n" ++ "(def dflt-nil (v)\n" ++ "  (match v\n" ++ "    ((record (:a :opt x 99)) (if (null x) -1 x))\n" ++ "    (_ -2)))\n" ++ "(def strict-bool (v)\n" ++ "  (match v\n" ++ "    ((: b bool) (if b 'bt 'bf))\n" ++ "    ((: n i64) 'int)\n" ++ "    (_ 'other)))\n" ++ "(def strict-bool-rec (v)\n" ++ "  (match v\n" ++ "    ((: r (record (:b bool))) 'ok)\n" ++ "    (_ 'bad)))\n" ++ "(def bool-or-sym (v)\n" ++ "  (match v\n" ++ "    ((: x (or bool sym)) 'bs)\n" ++ "    (_ 'no)))\n" ++ "(def sym-only (v)\n" ++ "  (match v\n" ++ "    ((: s sym) 'sym)\n" ++ "    (nil 'was-nil)\n" ++ "    (_ 'other)))\n" ++ "(def fix61-kind (v)\n" ++ "  (match v\n" ++ "    ((: n i64) 'fix61)\n" ++ "    ((: b int) 'bigint)\n" ++ "    ((: f f64) 'float)\n" ++ "    (_ 'other)))\n" ++ "(def fixnum-test (v) (match v ((: n fixnum) 1) ((: _ int) 2) (_ 0)))\n" ++ "(def pun-demo (v) (match v ((record (:host) (:port p) &open) (list host p)) (_ 'no)))\n" ++ "(def when-some-demo (a b) (when-some ((x a) ((y i64) (+ x b))) (+ x y)))\n" ++ "(def when-match-demo (v) (when-match (record (:k (: n i64)) &open) v (+ n 1)))\n" ++ "(def if-some-short (a) (if-some ((x a) (y (error \"second-ran\"))) (+ x y) 'short))\n").

%% Mixed ADT + nil typed-match fixture, a parameterized `data` included (separated so Python 3.9 runs the core
%% semantics without PEP 634 `match`).
% local
% -spec xar_t18_st_adt_mix_src() -> string().
xar_t18_st_adt_mix_src() ->
    ("(data BoxA (Aa (v i64)))\n" ++ "(data BoxB (Bb (v i64)))\n" ++ "(def mk-aa ((v i64)) -> BoxA (Aa v))\n" ++ "(def mk-bb ((v i64)) -> BoxB (Bb v))\n" ++ "(def adt-mix (x) (match x (nil 0) ((Aa n) n) ((Bb n) (+ n 10))))\n" ++ "(data (BoxP a) (Pp (v a)) (Pe))\n" ++ "(def mk-pp ((v i64)) -> (BoxP i64) (Pp v))\n" ++ "(def adt-mix-p (x) (match x (nil 0) ((Pp n) (+ n 100)) (Pe 1)))\n").

%% Python driver for Section 3 verifying phases, nil, strict bool, fix61, puns, binding forms, and mixed ADTs.
% local
% -spec xar_t18_st_sem_py_drv() -> string().
xar_t18_st_sem_py_drv() ->
    ("def _err(fn):\n" ++ "    try: fn(); return 'noerr'\n" ++ "    except Exception as e: return str(e)\n" ++ "c = [0]\n" ++ "def _b(v):\n" ++ "    def _f(): c[0] += 1; return v\n" ++ "    return _f\n" ++ "c[0] = 0; o1 = dflt_once({}, _b(5)); c1 = c[0]\n" ++ "c[0] = 0; o2 = dflt_once({}, _b(0)); c2 = c[0]\n" ++ "c[0] = 0; o3 = dflt_once({sym(':a'): 3}, _b(5)); c3 = c[0]\n" ++ "c[0] = 0; o4 = dflt_once({sym(':a'): 3, sym(':z'): 1}, _b(5)); c4 = c[0]\n" ++ "MN, MX = -1152921504606846976, 1152921504606846975\n" ++ "res = [\n" ++ "    phase_order({sym(':b'): 2}), phase_order({sym(':a'): 10, sym(':b'): 1}),\n" ++ "    phase_order({sym(':a'): None, sym(':b'): 1}) is None, _err(lambda: phase_order({sym(':b'): 1})),\n" ++ "    nested_phase({sym(':left'): {}, sym(':right'): {sym(':ok'): 2}}),\n" ++ "    _err(lambda: dflt_order({})), _err(lambda: dflt_order({sym(':a'): 1})), dflt_order({sym(':a'): 1, sym(':b'): 2}),\n" ++ "    dflt_scope({sym(':x'): 7}), dflt_scope({sym(':x'): 7, sym(':y'): 20}),\n" ++ "    _err(lambda: dflt_guard_trap({})), dflt_guard_trap({sym(':a'): 9}),\n" ++ "    (o1, c1, o2, c2, o3, c3, o4, c4),\n" ++ "    nil_cases({sym(':a'): None}), nil_cases({sym(':a'): 7}), nil_cases({}),\n" ++ "    nil_cases({sym(':b'): None}), nil_cases({sym(':b'): 9}), nil_cases({sym(':c'): 1}),\n" ++ "    (dflt_nil({}), dflt_nil({sym(':a'): None}), dflt_nil({sym(':a'): 5}), dflt_nil({sym(':a'): 5, sym(':b'): 1})),\n" ++ "    [strict_bool(v) for v in (True, None, 0, 1, sym('yes'), 'true')],\n" ++ "    [strict_bool_rec(v) for v in ({sym(':b'): True}, {sym(':b'): None}, {sym(':b'): 1}, {sym(':b'): 0}, {sym(':b'): sym('yes')}, {}, {sym(':b'): True, sym(':x'): 1})],\n" ++ "    [bool_or_sym(v) for v in (True, None, sym('a'), 0, 1, 'a')],\n" ++ "    [sym_only(v) for v in (sym('a'), sym(':k'), True, None, 1)],\n" ++ "    [fix61_kind(v) for v in (0, MN, MX, MN - 1, MX + 1, 1152921504606846976 * 4, 1.5, True, None)],\n" ++ "    [fixnum_test(v) for v in (MN, MX, MN - 1, MX + 1, True)],\n" ++ "    pun_demo({sym(':host'): 'srv', sym(':port'): 80, sym(':x'): 1}),\n" ++ "    (when_some_demo(3, 4), when_some_demo(None, 4) is None),\n" ++ "    (when_match_demo({sym(':k'): 5, sym(':z'): 0}), when_match_demo({sym(':k'): 'no'}) is None),\n" ++ "    if_some_short(None),\n" ++ "]\n" ++ "print('|'.join(str(x) for x in res))\n").

%% Expected Python output string for the Section 3 semantics edge battery.
% local
% -spec xar_t18_st_sem_py_want() -> string().
xar_t18_st_sem_py_want() ->
    ("42|10|True|d1|99|first|second|[1, 2]|[7, 101]|[7, 20]|boom|55|" ++ "(10, 1, -1, 1, 6, 0, -1, 0)|" ++ "req-nil|[req-val, 7]|opt-nil|opt-nil|[opt-val, 9]|other|" ++ "(99, -1, 5, -2)|" ++ "[bt, bf, int, int, other, other]|" ++ "[ok, ok, bad, bad, bad, bad, bad]|" ++ "[bs, bs, bs, no, no, no]|" ++ "[sym, sym, sym, was-nil, other]|" ++ "[fix61, fix61, fix61, bigint, bigint, bigint, float, other, other]|" ++ "[1, 1, 2, 2, 0]|" ++ "['srv', 80]|(10, True)|(6, True)|short").

%% JS/TS driver for Section 3 verifying phases, nil, strict bool, fix61, puns, binding forms, and mixed ADTs.
% local
% -spec xar_t18_st_sem_js_drv(boolean()) -> string().
xar_t18_st_sem_js_drv(IsTs) ->
    Ta = case al_truthy(IsTs) of
        true -> ": () => unknown";
        false -> ""
    end,
    Ea = case al_truthy(IsTs) of
        true -> ": any";
        false -> ""
    end,
    Va = case al_truthy(IsTs) of
        true -> ": any";
        false -> ""
    end,
    Ma = case al_truthy(IsTs) of
        true -> "<any, any>";
        false -> ""
    end,
    ("const _err = (fn" ++ Ta ++ ") => { try { fn(); return 'noerr'; } catch (e" ++ Ea ++ ") { return String(e && e.message || e); } };\n" ++ "const _s = (x" ++ Va ++ ")" ++ case al_truthy(IsTs) of
    true -> ": string";
    false -> ""
end ++ " => typeof x === 'symbol' ? (Symbol.keyFor(x) ?? '') : (x === null ? 'nil' : (Array.isArray(x) ? '[' + x.map(_s).join(',') + ']' : String(x)));\n" ++ "const _m = (ps" ++ case al_truthy(IsTs) of
    true -> ": [any, any][]";
    false -> ""
end ++ ") => new Map" ++ Ma ++ "(ps);\n" ++ "let cnt = 0;\n" ++ "const _b = (v" ++ case al_truthy(IsTs) of
    true -> ": bigint";
    false -> ""
end ++ ") => () => { cnt++; return v; };\n" ++ "cnt = 0; const o1 = dfltOnce(_m([]), _b(5n)), c1 = cnt;\n" ++ "cnt = 0; const o2 = dfltOnce(_m([]), _b(0n)), c2 = cnt;\n" ++ "cnt = 0; const o3 = dfltOnce(_m([[sym(':a'), 3n]]), _b(5n)), c3 = cnt;\n" ++ "cnt = 0; const o4 = dfltOnce(_m([[sym(':a'), 3n], [sym(':z'), 1n]]), _b(5n)), c4 = cnt;\n" ++ "const MN = -1152921504606846976n, MX = 1152921504606846975n;\n" ++ "const out = [\n" ++ "  _s(phaseOrder(_m([[sym(':b'), 2n]]))), _s(phaseOrder(_m([[sym(':a'), 10n], [sym(':b'), 1n]]))),\n" ++ "  _s(phaseOrder(_m([[sym(':a'), null], [sym(':b'), 1n]]))), _err(() => phaseOrder(_m([[sym(':b'), 1n]]))),\n" ++ "  _s(nestedPhase(_m([[sym(':left'), _m([])], [sym(':right'), _m([[sym(':ok'), 2n]])]]))),\n" ++ "  _err(() => dfltOrder(_m([]))), _err(() => dfltOrder(_m([[sym(':a'), 1n]]))), _s(dfltOrder(_m([[sym(':a'), 1n], [sym(':b'), 2n]]))),\n" ++ "  _s(dfltScope(_m([[sym(':x'), 7n]]))), _s(dfltScope(_m([[sym(':x'), 7n], [sym(':y'), 20n]]))),\n" ++ "  _err(() => dfltGuardTrap(_m([]))), _s(dfltGuardTrap(_m([[sym(':a'), 9n]]))),\n" ++ "  [o1, c1, o2, c2, o3, c3, o4, c4].map(String).join(','),\n" ++ "  _s(nilCases(_m([[sym(':a'), null]]))), _s(nilCases(_m([[sym(':a'), 7n]]))), _s(nilCases(_m([]))),\n" ++ "  _s(nilCases(_m([[sym(':b'), null]]))), _s(nilCases(_m([[sym(':b'), 9n]]))), _s(nilCases(_m([[sym(':c'), 1n]]))),\n" ++ "  [dfltNil(_m([])), dfltNil(_m([[sym(':a'), null]])), dfltNil(_m([[sym(':a'), 5n]])), dfltNil(_m([[sym(':a'), 5n], [sym(':b'), 1n]]))].map(String).join(','),\n" ++ "  [true, null, 0n, 1n, sym('yes'), 'true'].map((v) => _s(strictBool(v))).join(','),\n" ++ "  [_m([[sym(':b'), true]]), _m([[sym(':b'), null]]), _m([[sym(':b'), 1n]]), _m([[sym(':b'), 0n]]), _m([[sym(':b'), sym('yes')]]), _m([]), _m([[sym(':b'), true], [sym(':x'), 1n]])].map((v) => _s(strictBoolRec(v))).join(','),\n" ++ "  [true, null, sym('a'), 0n, 1n, 'a'].map((v) => _s(boolOrSym(v))).join(','),\n" ++ "  [sym('a'), sym(':k'), true, null, 1n].map((v) => _s(symOnly(v))).join(','),\n" ++ "  [0n, MN, MX, MN - 1n, MX + 1n, 1152921504606846976n * 4n, 1.5, true, null].map((v) => _s(fix61Kind(v))).join(','),\n" ++ "  [MN, MX, MN - 1n, MX + 1n, true].map((v) => String(fixnumTest(v))).join(','),\n" ++ "  _s(punDemo(_m([[sym(':host'), 'srv'], [sym(':port'), 80n], [sym(':x'), 1n]]))),\n" ++ "  _s(whenSomeDemo(3n, 4n)) + ',' + _s(whenSomeDemo(null, 4n)),\n" ++ "  _s(whenMatchDemo(_m([[sym(':k'), 5n], [sym(':z'), 0n]]))) + ',' + _s(whenMatchDemo(_m([[sym(':k'), 'no']]))),\n" ++ "  _s(ifSomeShort(null)),\n" ++ "];\n" ++ "console.log(out.join('|'));\n").

%% Expected JS/TS output string for the Section 3 semantics edge battery.
% local
% -spec xar_t18_st_sem_js_want() -> string().
xar_t18_st_sem_js_want() ->
    ("42|10|nil|d1|99|first|second|[1,2]|[7,101]|[7,20]|boom|55|" ++ "10,1,-1,1,6,0,-1,0|" ++ "req-nil|[req-val,7]|opt-nil|opt-nil|[opt-val,9]|other|" ++ "99,-1,5,-2|" ++ "bt,bf,int,int,other,other|" ++ "ok,ok,bad,bad,bad,bad,bad|" ++ "bs,bs,bs,no,no,no|" ++ "sym,sym,sym,was-nil,other|" ++ "fix61,fix61,fix61,bigint,bigint,bigint,float,other,other|" ++ "1,1,2,2,0|" ++ "[srv,80]|10,nil|6,nil|short").

%% Erlang eval expression for Section 3 comparing the full result tuple directly to avoid ~p line wrapping.
% local
% -spec xar_t18_st_sem_erl_expr() -> string().
xar_t18_st_sem_erl_expr() ->
    ("begin Err = fun(Fn) -> try Fn(), noerr catch error:R -> R end end, " ++ "MkB = fun(V) -> fun() -> put(c, get(c) + 1), V end end, " ++ "put(c, 0), O1 = alien_mod:dflt_once(#{}, MkB(5)), C1 = get(c), " ++ "put(c, 0), O2 = alien_mod:dflt_once(#{}, MkB(0)), C2 = get(c), " ++ "put(c, 0), O3 = alien_mod:dflt_once(#{':a' => 3}, MkB(5)), C3 = get(c), " ++ "put(c, 0), O4 = alien_mod:dflt_once(#{':a' => 3, ':z' => 1}, MkB(5)), C4 = get(c), " ++ "MN = -1152921504606846976, MX = 1152921504606846975, " ++ "Got = {alien_mod:phase_order(#{':b' => 2}), alien_mod:phase_order(#{':a' => 10, ':b' => 1}), " ++ "alien_mod:phase_order(#{':a' => nil, ':b' => 1}), Err(fun() -> alien_mod:phase_order(#{':b' => 1}) end), " ++ "alien_mod:nested_phase(#{':left' => #{}, ':right' => #{':ok' => 2}}), " ++ "Err(fun() -> alien_mod:dflt_order(#{}) end), Err(fun() -> alien_mod:dflt_order(#{':a' => 1}) end), " ++ "alien_mod:dflt_order(#{':a' => 1, ':b' => 2}), " ++ "alien_mod:dflt_scope(#{':x' => 7}), alien_mod:dflt_scope(#{':x' => 7, ':y' => 20}), " ++ "Err(fun() -> alien_mod:dflt_guard_trap(#{}) end), alien_mod:dflt_guard_trap(#{':a' => 9}), " ++ "{O1, C1, O2, C2, O3, C3, O4, C4}, " ++ "alien_mod:nil_cases(#{':a' => nil}), alien_mod:nil_cases(#{':a' => 7}), alien_mod:nil_cases(#{}), " ++ "alien_mod:nil_cases(#{':b' => nil}), alien_mod:nil_cases(#{':b' => 9}), alien_mod:nil_cases(#{':c' => 1}), " ++ "{alien_mod:dflt_nil(#{}), alien_mod:dflt_nil(#{':a' => nil}), alien_mod:dflt_nil(#{':a' => 5}), alien_mod:dflt_nil(#{':a' => 5, ':b' => 1})}, " ++ "[alien_mod:strict_bool(V) || V <- [true, nil, 0, 1, yes, \"true\"]], " ++ "[alien_mod:strict_bool_rec(V) || V <- [#{':b' => true}, #{':b' => nil}, #{':b' => 1}, #{':b' => 0}, #{':b' => yes}, #{}, #{':b' => true, ':x' => 1}]], " ++ "[alien_mod:bool_or_sym(V) || V <- [true, nil, a, 0, 1, \"a\"]], " ++ "[alien_mod:sym_only(V) || V <- [a, ':k', true, nil, 1]], " ++ "[alien_mod:fix61_kind(V) || V <- [0, MN, MX, MN - 1, MX + 1, 1152921504606846976 * 4, 1.5, true, nil]], " ++ "[alien_mod:fixnum_test(V) || V <- [MN, MX, MN - 1, MX + 1, true]], " ++ "alien_mod:pun_demo(#{':host' => \"srv\", ':port' => 80, ':x' => 1}), " ++ "{alien_mod:when_some_demo(3, 4), alien_mod:when_some_demo(nil, 4)}, " ++ "{alien_mod:when_match_demo(#{':k' => 5, ':z' => 0}), alien_mod:when_match_demo(#{':k' => \"no\"})}, " ++ "alien_mod:if_some_short(nil)}, " ++ "Want = {42,10,nil,\"d1\",99,\"first\",\"second\",[1,2],[7,101],[7,20],\"boom\",55," ++ "{10,1,-1,1,6,0,-1,0},'req-nil',['req-val',7],'opt-nil','opt-nil',['opt-val',9],other," ++ "{99,-1,5,-2},[bt,bf,int,int,other,other],[ok,ok,bad,bad,bad,bad,bad],[bs,bs,bs,no,no,no]," ++ "[sym,sym,sym,'was-nil',other],[fix61,fix61,fix61,bigint,bigint,bigint,float,other,other]," ++ "[1,1,2,2,0],[\"srv\",80],{10,nil},{6,nil},short}, " ++ "case Got =:= Want of true -> ok; false -> Got end end").

%% Execute the mixed ADT + nil typed-match fixture across py (>=3.10 for PEP 634), js, ts, and erl.
% local
% !caps: (!io !fs !exec)
% -spec xar_t18_st_adt_mix_dyn(any()) -> boolean().
xar_t18_st_adt_mix_dyn(Td) ->
    Src = xar_t18_st_adt_mix_src(),
    Py = xar_t15_test_render(Src, "py"),
    Js = xar_t15_test_render(Src, "js"),
    Ts = xar_t15_test_render(Src, "ts"),
    Erl = xar_t15_test_render(Src, "erl"),
    PyDrv = ("def _mf(fn):\n" ++ "    try: fn(); return 'noerr'\n" ++ "    except Exception as e: return 'mf' if 'Match failure' in str(e) else str(e)\n" ++ "print(f'{adt_mix(None)}|{adt_mix(mk_aa(5))}|{adt_mix(mk_bb(7))}|{_mf(lambda: adt_mix(99))}|'" ++ "f'{adt_mix_p(None)}|{adt_mix_p(mk_pp(5))}|{_mf(lambda: adt_mix_p(99))}')\n"),
    JsDrv = ("function _mf(fn) { try { fn(); return 'noerr'; } catch (e) { return String(e && e.message || e).includes('Match failure') ? 'mf' : 'other'; } }\n" ++ "console.log([adtMix(null), adtMix(mkAa(5n)), adtMix(mkBb(7n)), _mf(() => adtMix(99n))," ++ " adtMixP(null), adtMixP(mkPp(5n)), _mf(() => adtMixP(99n))].map(String).join('|'));\n"),
    TsDrv = ("function _mf(fn: () => unknown): string { try { fn(); return 'noerr'; } catch (e: any) { return String(e && e.message || e).includes('Match failure') ? 'mf' : 'other'; } }\n" ++ "console.log([adtMix(null), adtMix(mkAa(5n)), adtMix(mkBb(7n)), _mf(() => adtMix(99n))," ++ " adtMixP(null), adtMixP(mkPp(5n)), _mf(() => adtMixP(99n))].map(String).join('|'));\n"),
    ErlExpr = ("begin MF = fun(Fn) -> try Fn(), noerr catch error:match_failure -> mf end end, {alien_mod:adt_mix(nil), alien_mod:adt_mix(alien_mod:mk_aa(5)), alien_mod:adt_mix(alien_mod:mk_bb(7)), MF(fun() -> alien_mod:adt_mix(99) end), " ++ "alien_mod:adt_mix_p(nil), alien_mod:adt_mix_p(alien_mod:mk_pp(5)), MF(fun() -> alien_mod:adt_mix_p(99) end)} end"),
    case al_truthy(xar_t18_st_no_markers_p(Py)) of
        true ->
            case al_truthy(xar_t18_st_no_markers_p(Js)) of
                true ->
                    case al_truthy(xar_t18_st_no_markers_p(Ts)) of
                        true ->
                            case al_truthy(xar_t18_st_no_markers_p(Erl)) of
                                true ->
                                    case al_truthy(xar_st_run_py(Td, "t18-adt-mix-py", Py, PyDrv, "0|5|17|mf|0|105|mf")) of
                                        true ->
                                            case al_truthy(xar_st_run_js(Td, "t18-adt-mix-js", Js, JsDrv, "0|5|17|mf|0|105|mf")) of
                                                true ->
                                                    case al_truthy(xar_st_run_ts(Td, "t18_adt_mix_ts", Ts, TsDrv, "0|5|17|mf|0|105|mf")) of
                                                        true ->
                                                            xar_st_run_erl(Td, "t18-adt-mix-erl", Erl, ErlExpr, "{0,5,17,mf,0,105,mf}");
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

%% Self-test 2: defaults-phase ordering, absent/present nil, strict bool, fix61, binding forms across py/js/ts/erl.
% local
% !caps: (!io !fs !exec)
% -spec xar_t18_st_sem_dyn(any(), boolean()) -> boolean().
xar_t18_st_sem_dyn(Td, Is312) ->
    Src = xar_t18_st_sem_src(),
    Py = xar_t15_test_render(Src, "py"),
    Js = xar_t15_test_render(Src, "js"),
    Ts = xar_t15_test_render(Src, "ts"),
    Erl = xar_t15_test_render(Src, "erl"),
    Nom = case al_truthy(xar_t18_st_no_markers_p(Py)) of
        true ->
            case al_truthy(xar_t18_st_no_markers_p(Js)) of
                true ->
                    case al_truthy(xar_t18_st_no_markers_p(Ts)) of
                        true ->
                            xar_t18_st_no_markers_p(Erl);
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    OkPy = xar_t18_st_run_py(Td, "t18-sem-py", Py, xar_t18_st_sem_py_drv(), xar_t18_st_sem_py_want(), Is312),
    OkJs = xar_st_run_js(Td, "t18-sem-js", Js, xar_t18_st_sem_js_drv(nil), xar_t18_st_sem_js_want()),
    OkTs = xar_st_run_ts(Td, "t18_sem_ts", Ts, xar_t18_st_sem_js_drv(true), xar_t18_st_sem_js_want()),
    OkErl = xar_st_run_erl(Td, "t18-sem-erl", Erl, xar_t18_st_sem_erl_expr(), "ok"),
    OkAdt = xar_t18_st_adt_mix_dyn(Td),
    Ok = case al_truthy(Nom) of
        true ->
            case al_truthy(OkPy) of
                true ->
                    case al_truthy(OkJs) of
                        true ->
                            case al_truthy(OkTs) of
                                true ->
                                    case al_truthy(OkErl) of true -> OkAdt; false -> nil end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    xar_st_report(
        "t18-semantics-edge",
        Ok,
        case al_truthy(Ok) of
            true -> "defaults-phase ordering (2-phase, nested, scope, guard, once), absent/present nil, strict bool, fix61, puns, when-*/if-*, mixed ADT live across py/js/ts/erl ok";
            false ->
                xar_st_m_flags(
                    ("nom")(Nom),
                    ("py")(OkPy),
                    ("js")(OkJs),
                    ("ts")(OkTs),
                    ("erl")(OkErl),
                    ("adt")(OkAdt)
                )
        end
    ).

%% Go-compilable T18 fixture using typed arithmetic operands (Go `+` does not accept `any` operands).
% local
% -spec xar_t18_st_go_src() -> string().
xar_t18_st_go_src() ->
    ("(type Req (record (:method str) (:path str) (:timeout :opt i64)))\n" ++ "(def route ((q Req)) -> i64\n" ++ "  (match q\n" ++ "    ((record (:method \"GET\") (:path p) (:timeout :opt tmo 5000)) (+ (len p) (int tmo)))\n" ++ "    ((record (:method m) (:path _) (:timeout :opt _)) (len m))))\n" ++ "(def describe (v) -> i64\n" ++ "  (match v\n" ++ "    (nil 0)\n" ++ "    ((: n i64) n)\n" ++ "    ((: s str) (len s))\n" ++ "    ((record (:path p) &open) (len p))))\n" ++ "(def f (v) (match v ((record (:a x)) x) (_ 'no)))\n" ++ "(def g (v) -> i64 (if-match (record (:a (: x i64)) &open) v (* x 2) -1))\n" ++ "(def h ((a (? i64)) (b i64)) -> any (if-some (((x i64) a) ((y i64) (+ x b))) (list x y) 'none))\n" ++ "(def phase-order (v)\n" ++ "  (match v ((record (:a :opt x (error \"d1\")) (:b 1)) x) (_ 42)))\n" ++ "(def dflt-nil (v) -> i64\n" ++ "  (match v ((record (:a :opt x 99)) (if (null x) -1 (int x))) (_ -2)))\n" ++ "(def strict-bool (v) -> i64\n" ++ "  (match v ((: b bool) (if b 1 2)) ((: n i64) 3) (_ 4)))\n" ++ "(def strict-bool-rec (v) -> i64\n" ++ "  (match v ((: r (record (:b bool))) 1) (_ 0)))\n" ++ "(def fix61-kind (v) -> i64\n" ++ "  (match v ((: n i64) 1) ((: b int) 2) ((: f f64) 3) (_ 4)))\n" ++ "(def if-some-short ((a (? i64))) -> i64\n" ++ "  (if-some (((x i64) a) ((y i64) (error \"second-ran\"))) (+ x y) 77))\n").

%% Go `main` driver body executing Section 7, phases, nil, strict bool, and fix61 boundaries live.
% local
% -spec xar_t18_st_go_drv() -> string().
xar_t18_st_go_drv() ->
    ("catchP := func(fn func()) (msg string) {\n" ++ "\tdefer func() { if r := recover(); r != nil { msg = fmt.Sprint(r) } }()\n" ++ "\tfn(); return \"noerr\"\n" ++ "}\n" ++ "var a1 int64 = 1\n" ++ "const mn int64 = -1152921504606846976\n" ++ "const mx int64 = 1152921504606846975\n" ++ "r1 := route(map[any]any{alSym(\":method\"): \"GET\", alSym(\":path\"): \"/ab\"})\n" ++ "r2 := route(map[any]any{alSym(\":method\"): \"GET\", alSym(\":path\"): \"/ab\", alSym(\":timeout\"): int64(7)})\n" ++ "r3 := route(map[any]any{alSym(\":method\"): \"POST\", alSym(\":path\"): \"/\"})\n" ++ "d1 := describe(nil); d2 := describe(int64(7)); d3 := describe(\"abc\")\n" ++ "d4 := describe(map[any]any{alSym(\":path\"): \"xy\", alSym(\":z\"): int64(1)})\n" ++ "d5 := catchP(func() { _ = describe(alSym(\"q\")) })\n" ++ "d6 := catchP(func() { _ = describe(int64(1152921504606846976) * 4) })\n" ++ "f1 := f(map[any]any{alSym(\":a\"): int64(1)})\n" ++ "f2 := f(map[any]any{alSym(\":a\"): int64(1), alSym(\":b\"): int64(2)}) == alSym(\"no\")\n" ++ "f3 := f(map[any]any{alSym(\":a\"): nil}) == nil\n" ++ "f4 := f(map[any]any{}) == alSym(\"no\")\n" ++ "g1 := g(map[any]any{alSym(\":a\"): int64(4), alSym(\":q\"): int64(0)})\n" ++ "g2 := g(map[any]any{alSym(\":a\"): \"s\"})\n" ++ "h1 := fmt.Sprint(h(&a1, 2)); h2 := h(nil, 2) == alSym(\"none\")\n" ++ "p1 := phaseOrder(map[any]any{alSym(\":b\"): int64(2)})\n" ++ "p2 := catchP(func() { _ = phaseOrder(map[any]any{alSym(\":b\"): int64(1)}) })\n" ++ "n1 := dfltNil(map[any]any{}); n2 := dfltNil(map[any]any{alSym(\":a\"): nil}); n3 := dfltNil(map[any]any{alSym(\":a\"): int64(5)})\n" ++ "sb := fmt.Sprintf(\"%d,%d,%d,%d,%d\", strictBool(true), strictBool(nil), strictBool(int64(0)), strictBool(int64(1)), strictBool(alSym(\"yes\")))\n" ++ "sr := fmt.Sprintf(\"%d,%d,%d,%d\", strictBoolRec(map[any]any{alSym(\":b\"): true}), strictBoolRec(map[any]any{alSym(\":b\"): nil}), strictBoolRec(map[any]any{alSym(\":b\"): int64(1)}), strictBoolRec(map[any]any{}))\n" ++ "fx := fmt.Sprintf(\"%d,%d,%d,%d,%d,%d,%d\", fix61Kind(mn), fix61Kind(mx), fix61Kind(mn-1), fix61Kind(mx+1), fix61Kind(1.5), fix61Kind(true), fix61Kind(nil))\n" ++ "sh := ifSomeShort(nil)\n" ++ "fmt.Printf(\"%d|%d|%d|%d|%d|%d|%d|%s|%s|%v|%v|%v|%v|%d|%d|%s|%v|%v|%s|%d,%d,%d|%s|%s|%s|%d\\n\", r1, r2, r3, d1, d2, d3, d4, d5, d6, f1, f2, f3, f4, g1, g2, h1, h2, p1, p2, n1, n2, n3, sb, sr, fx, sh)").

%% Self-test 3: Go builds the native-typed fixture and declines erased arithmetic in verbatim Section 7.
% local
% !caps: (!io !fs !exec !try)
% -spec xar_t18_st_static_go(any()) -> boolean().
xar_t18_st_static_go(Td) ->
    S7 = xar_t18_st_sec7_src(),
    Gs = xar_t18_st_go_src(),
    Want = "5003|10|4|0|7|3|2|Match failure|Match failure|1|true|true|true|8|-1|[1 3]|true|42|d1|99,-1,5|1,2,3,3,4|1,1,0,0|1,1,2,2,3,4,4|77",
    {values, Ok7, G7} = xar_t18_st_try_render(S7, "go"),
    {values, Okg, GoOut} = xar_t18_st_try_render(Gs, "go"),
    Diag = case (not al_truthy(Ok7)) of
        true ->
            xar_str_contains_p(
                G7,
                "render: optional binding with erased numeric operands is not supported in go"
            );
        false -> nil
    end,
    case (not al_truthy(Okg)) of
        true -> xar_st_report("t18-static-go", nil, ("render err: " ++ GoOut));
        false ->
            xar_st_m_with_val(
                Td,
                (gf_ok('gf-err', "t18_sec7.go", GoOut, "go"))(),
                begin
                    Nom = xar_t18_st_no_markers_p(GoOut),
                    RunOk = xar_t18_st_run_go(Td, "t18go", GoOut, xar_t18_st_go_drv(), Want),
                    Ok = case al_truthy(Diag) of
                        true ->
                            case al_truthy(Nom) of
                                true ->
                                    case al_truthy('gf-ok') of true -> RunOk; false -> nil end;
                                false -> nil
                            end;
                        false -> nil
                    end,
                    xar_st_report(
                        "t18-static-go",
                        Ok,
                        case al_truthy(Ok) of
                            true -> "Go compiles and runs the typed sec 7 and edge fixtures; erased arithmetic fails closed";
                            false -> (xar_st_m_flags(("diag")(Diag), ("nom")(Nom), ("run")(RunOk)) ++ " gofmt=" ++ xar_okstr('gf-ok', 'gf-err'))
                        end
                    )
                end
            )
    end.

%% C++20 `main` driver executing all 17 verbatim Contract Section 7 assertions under `g++ -std=c++20 -Werror`.
% local
% -spec xar_t18_st_cpp_sec7_tail() -> string().
xar_t18_st_cpp_sec7_tail() ->
    ("#include <iostream>\n" ++ "int main() {\n" ++ "  auto mf = [](auto fn) -> std::string {\n" ++ "    try { (void)fn(); return \"noerr\"; }\n" ++ "    catch (const std::exception& e) { return std::string(e.what()).find(\"Match failure\") != std::string::npos ? \"mf\" : e.what(); }\n" ++ "  };\n" ++ "  auto r1 = route(AlMap{{al_sym(\":method\"), \"GET\"}, {al_sym(\":path\"), \"/ab\"}});\n" ++ "  auto r2 = route(AlMap{{al_sym(\":method\"), \"GET\"}, {al_sym(\":path\"), \"/ab\"}, {al_sym(\":timeout\"), int64_t{7}}});\n" ++ "  auto r3 = route(AlMap{{al_sym(\":method\"), \"POST\"}, {al_sym(\":path\"), \"/\"}});\n" ++ "  auto d1 = static_cast<int64_t>(describe(AlVal(nullptr)));\n" ++ "  auto d2 = static_cast<int64_t>(describe(AlVal(int64_t{7})));\n" ++ "  auto d3 = static_cast<int64_t>(describe(AlVal(std::string(\"abc\"))));\n" ++ "  auto d4 = static_cast<int64_t>(describe(AlVal(AlMap{{al_sym(\":path\"), \"xy\"}, {al_sym(\":z\"), int64_t{1}}})));\n" ++ "  auto d5 = mf([&]() { return describe(AlVal(al_sym(\"q\"))); });\n" ++ "  auto d6 = mf([&]() { return describe(AlVal(int64_t{1152921504606846976LL} * 4)); });\n" ++ "  auto f1 = static_cast<int64_t>(f(AlVal(AlMap{{al_sym(\":a\"), int64_t{1}}})));\n" ++ "  auto f2 = (f(AlVal(AlMap{{al_sym(\":a\"), int64_t{1}}, {al_sym(\":b\"), int64_t{2}}})) == AlVal(al_sym(\"no\"))) ? 1 : 0;\n" ++ "  auto f3 = f(AlVal(AlMap{{al_sym(\":a\"), nullptr}})).is_null() ? 1 : 0;\n" ++ "  auto f4 = (f(AlVal(AlMap{})) == AlVal(al_sym(\"no\"))) ? 1 : 0;\n" ++ "  auto g1 = static_cast<int64_t>(g(AlVal(AlMap{{al_sym(\":a\"), int64_t{4}}, {al_sym(\":q\"), int64_t{0}}})));\n" ++ "  auto g2 = static_cast<int64_t>(g(AlVal(AlMap{{al_sym(\":a\"), \"s\"}})));\n" ++ "  auto hv = static_cast<std::vector<AlVal>>(h(AlVal(int64_t{1}), AlVal(int64_t{2})));\n" ++ "  auto h1 = (hv.size() == 2 && static_cast<int64_t>(hv[0]) == 1 && static_cast<int64_t>(hv[1]) == 3) ? 1 : 0;\n" ++ "  auto h2 = (h(AlVal(nullptr), AlVal(int64_t{2})) == AlVal(al_sym(\"none\"))) ? 1 : 0;\n" ++ "  std::cout << r1 << \"|\" << r2 << \"|\" << r3 << \"|\" << d1 << \"|\" << d2 << \"|\" << d3 << \"|\" << d4 << \"|\"\n" ++ "            << d5 << \"|\" << d6 << \"|\" << f1 << \"|\" << f2 << \"|\" << f3 << \"|\" << f4 << \"|\"\n" ++ "            << g1 << \"|\" << g2 << \"|\" << h1 << \"|\" << h2 << \"\\n\";\n" ++ "  return 0;\n" ++ "}\n").

%% C++20 semantics fixture exercising phases, absent/present nil, strict bool, fix61, puns, and when-*/if-*.
% local
% -spec xar_t18_st_cpp_sem_src() -> string().
xar_t18_st_cpp_sem_src() ->
    ("(def phase-order (v) (match v ((record (:a :opt x (error \"d1\")) (:b 1)) x) (_ 42)))\n" ++ "(def nested-phase (v)\n" ++ "  (match v ((record (:left (record (:x :opt xv (error \"ld\")))) (:right (record (:ok 1)))) xv) (_ 99)))\n" ++ "(def dflt-scope (v)\n" ++ "  (let ((x 100)) (match v ((record (:x x) (:y :opt y (+ x 1))) (+ (* x 1000) y)) (_ -1))))\n" ++ "(def dflt-nil (v) (match v ((record (:a :opt x 99)) (if (null x) -1 x)) (_ -2)))\n" ++ "(def strict-bool (v) (match v ((: b bool) (if b 1 2)) ((: n i64) 3) (_ 4)))\n" ++ "(def strict-bool-rec (v) (match v ((: r (record (:b bool))) 1) (_ 0)))\n" ++ "(def fix61-kind (v) (match v ((: n i64) 1) ((: b int) 2) ((: f f64) 3) (_ 4)))\n" ++ "(def when-some-demo (a b) (when-some ((x a) ((y i64) (+ x b))) (+ x y)))\n" ++ "(def if-some-short (a) (if-some ((x a) (y (error \"second-ran\"))) (+ x y) 77))\n").

%% C++20 `main` driver for the semantics edge fixture.
% local
% -spec xar_t18_st_cpp_sem_tail() -> string().
xar_t18_st_cpp_sem_tail() ->
    ("#include <iostream>\n" ++ "int main() {\n" ++ "  auto em = [](auto fn) -> std::string {\n" ++ "    try { (void)fn(); return \"noerr\"; }\n" ++ "    catch (const std::exception& e) { return e.what(); }\n" ++ "  };\n" ++ "  const int64_t mn = -1152921504606846976LL, mx = 1152921504606846975LL;\n" ++ "  std::cout << static_cast<int64_t>(phase_order(AlVal(AlMap{{al_sym(\":b\"), int64_t{2}}}))) << \"|\"\n" ++ "            << em([&]() { return phase_order(AlVal(AlMap{{al_sym(\":b\"), int64_t{1}}})); }) << \"|\"\n" ++ "            << static_cast<int64_t>(nested_phase(AlVal(AlMap{{al_sym(\":left\"), AlMap{}}, {al_sym(\":right\"), AlMap{{al_sym(\":ok\"), int64_t{2}}}}}))) << \"|\"\n" ++ "            << static_cast<int64_t>(dflt_scope(AlVal(AlMap{{al_sym(\":x\"), int64_t{7}}}))) << \"|\"\n" ++ "            << static_cast<int64_t>(dflt_nil(AlVal(AlMap{}))) << \",\"\n" ++ "            << static_cast<int64_t>(dflt_nil(AlVal(AlMap{{al_sym(\":a\"), nullptr}}))) << \",\"\n" ++ "            << static_cast<int64_t>(dflt_nil(AlVal(AlMap{{al_sym(\":a\"), int64_t{5}}}))) << \"|\"\n" ++ "            << static_cast<int64_t>(strict_bool(AlVal(true))) << \",\"\n" ++ "            << static_cast<int64_t>(strict_bool(AlVal(nullptr))) << \",\"\n" ++ "            << static_cast<int64_t>(strict_bool(AlVal(int64_t{0}))) << \",\"\n" ++ "            << static_cast<int64_t>(strict_bool(AlVal(int64_t{1}))) << \",\"\n" ++ "            << static_cast<int64_t>(strict_bool(AlVal(al_sym(\"yes\")))) << \"|\"\n" ++ "            << static_cast<int64_t>(strict_bool_rec(AlVal(AlMap{{al_sym(\":b\"), true}}))) << \",\"\n" ++ "            << static_cast<int64_t>(strict_bool_rec(AlVal(AlMap{{al_sym(\":b\"), nullptr}}))) << \",\"\n" ++ "            << static_cast<int64_t>(strict_bool_rec(AlVal(AlMap{{al_sym(\":b\"), int64_t{1}}}))) << \",\"\n" ++ "            << static_cast<int64_t>(strict_bool_rec(AlVal(AlMap{}))) << \"|\"\n" ++ "            << static_cast<int64_t>(fix61_kind(AlVal(mn))) << \",\"\n" ++ "            << static_cast<int64_t>(fix61_kind(AlVal(mx))) << \",\"\n" ++ "            << static_cast<int64_t>(fix61_kind(AlVal(mn - 1))) << \",\"\n" ++ "            << static_cast<int64_t>(fix61_kind(AlVal(mx + 1))) << \",\"\n" ++ "            << static_cast<int64_t>(fix61_kind(AlVal(1.5))) << \",\"\n" ++ "            << static_cast<int64_t>(fix61_kind(AlVal(true))) << \",\"\n" ++ "            << static_cast<int64_t>(fix61_kind(AlVal(nullptr))) << \"|\"\n" ++ "            << static_cast<int64_t>(when_some_demo(AlVal(int64_t{3}), AlVal(int64_t{4}))) << \",\"\n" ++ "            << (when_some_demo(AlVal(nullptr), AlVal(int64_t{4})).is_null() ? 1 : 0) << \"|\"\n" ++ "            << static_cast<int64_t>(if_some_short(AlVal(nullptr))) << \"\\n\";\n" ++ "  return 0;\n" ++ "}\n").

%% Self-test 4: C++20 renderer compiles and executes verbatim Section 7 and semantics edge battery under g++ -std=c++20 -Werror.
% local
% !caps: (!io !fs !exec !try)
% -spec xar_t18_st_static_cpp(any()) -> boolean().
xar_t18_st_static_cpp(Td) ->
    S7 = xar_t18_st_sec7_src(),
    Ss = xar_t18_st_cpp_sem_src(),
    W7 = "5003|10|4|0|7|3|2|mf|mf|1|1|1|1|8|-1|1|1",
    Ws = "42|d1|99|7101|99,-1,5|1,2,3,3,4|1,1,0,0|1,1,2,2,3,4,4|10,1|77",
    {values, Ok7, C7} = xar_t18_st_try_render(S7, "cpp"),
    {values, Oks, Cs} = xar_t18_st_try_render(Ss, "cpp"),
    case ((not al_truthy(Ok7)) orelse (not al_truthy(Oks))) of
        true ->
            xar_st_report(
                "t18-static-cpp",
                nil,
                ("render err: s7=" ++ case al_truthy(Ok7) of
                    true -> "ok";
                    false -> C7
                end ++ " sem=" ++ case al_truthy(Oks) of
                    true -> "ok";
                    false -> Cs
                end)
            );
        false ->
            Nom = case al_truthy(xar_t18_st_no_markers_p(C7)) of
                true ->
                    xar_t18_st_no_markers_p(Cs);
                false -> nil
            end,
            R7 = xar_st_run_cpp_one(Td, "t18_sec7_cpp", C7, xar_t18_st_cpp_sec7_tail(), W7),
            Rs = xar_st_run_cpp_one(Td, "t18_sem_cpp", Cs, xar_t18_st_cpp_sem_tail(), Ws),
            Ok = case al_truthy(Nom) of
                true ->
                    case al_truthy(R7) of true -> Rs; false -> nil end;
                false -> nil
            end,
            xar_st_report(
                "t18-static-cpp",
                Ok,
                case al_truthy(Ok) of
                    true -> "C++20 compiles (-std=c++20 -Werror) and executes verbatim sec 7 (17 checks) + phases/nil/strict-bool/fix61 ok";
                    false -> xar_st_m_flags(("nom")(Nom), ("sec7-run")(R7), ("sem-run")(Rs))
                end
            )
    end.

%% Self-contained Rust fixture exercising typed `if-match` / `when-match` over ADTs (always natively compilable in Rust).
% local
% -spec xar_t18_st_rust_typed_src() -> string().
xar_t18_st_rust_typed_src() ->
    ("(data OptI64 (OptNone) (OptSome (v i64)))\n" ++ "(def opt-double ((o OptI64)) -> i64 (if-match (OptSome x) o (* x 2) -1))\n" ++ "(def opt-or-zero ((o OptI64)) -> i64 (if-match (OptSome x) o x 0))\n").

%% Check Swift or Kotlin target on `src`: deterministic, balanced delimiters, zero markers, plus optional compiler.
% local
% !caps: (!io !fs !exec !try)
% -spec xar_t18_st_check_sk_lang(any(), string(), string(), string()) -> any().
xar_t18_st_check_sk_lang(Td, Stem, Src, Lang) ->
    {values, Ok1, O1} = xar_t18_st_try_render(Src, Lang),
    {values, Ok2, O2} = xar_t18_st_try_render(Src, Lang),
    case (al_truthy(Ok1) andalso al_truthy(Ok2)) of
        true ->
            Det = (O1 =:= O2),
            Bal = xar_st_sk_balanced_p(O1),
            Nom = xar_t18_st_no_markers_p(O1),
            Tool = case (Lang =:= "swift") of
                true -> xar_t18_st_check_swift(Td, Stem, O1);
                false -> xar_t18_st_check_kotlin(Td, Stem, O1)
            end,
            Ok = case al_truthy(Det) of
                true ->
                    case al_truthy(Bal) of
                        true ->
                            case al_truthy(Nom) of true -> Tool; false -> nil end;
                        false -> nil
                    end;
                false -> nil
            end,
            al_vec([
                Ok,
                (Lang ++ ":" ++ xar_st_m_flags(("det")(Det), ("bal")(Bal), ("nom")(Nom), ("tool")(Tool)))
            ]);
        false ->
            Fc = case (not al_truthy(Ok1)) of true -> xar_t18_st_unsupported_p(O1, Lang); false -> nil end,
            al_vec([
                Fc,
                (Lang ++ ":" ++ case al_truthy(Fc) of
                    true -> "unsupported-ok";
                    false -> ("err=" ++ O1)
                end)
            ])
    end.

%% A reduced Swift/Kotlin fixture keeps native arithmetic typed where the verbatim union fixture cannot.
% local
% -spec xar_t18_st_sk_typed_src() -> string().
xar_t18_st_sk_typed_src() ->
    ("(def classify ((x i64)) -> i64 (match x (1 7) ((: _ i64) 8) (_ 9)))\n" ++ "(def opt ((x (? i64))) -> i64 (if-some (y x) y 0))\n" ++ "(def closed ((x (record (:a i64) (:b :opt i64)))) -> i64\n" ++ "  (if-match (record (:a _) (:b :opt _)) x 1 0))\n").

%% Run the native-review reproducers for homogeneous maps, optionals, and literal precedence.
% local
% -spec xar_t18_st_native_review_src() -> string().
xar_t18_st_native_review_src() ->
    ("(def test-map ((x (map sym i64))) -> i64 (if-match (record (:a :opt a 4)) x a 0))\n" ++ "(def test-opt-map ((x (map sym (? i64)))) -> i64 (if-match (record (:a (: a i64)) &open) x a 0))\n" ++ "(def test-multi ((a (? i64)) (b i64)) -> i64 (if-some ((x a) (y (+ x b))) y 0))\n" ++ "(def test-literal ((x (? i64))) -> i64 (match x (1 7) ((: _ i64) 8) (nil 9)))\n").

%% Run the same typed cases through native Go and Rust compilers and compare their outputs.
% local
% !caps: (!io !fs !exec)
% -spec xar_t18_st_native_review(any()) -> boolean().
xar_t18_st_native_review(Td) ->
    Src = xar_t18_st_native_review_src(),
    GoOut = xar_t15_test_render(Src, "go"),
    RsOut = xar_t15_test_render(Src, "rust"),
    Header = "use std::collections::HashMap;\npub type Symbol = &'static str;\nfn sym(s: &'static str) -> Symbol { s }\n",
    Tail = ("fn main() { println!(\"{}|{}|{}|{}|{}|{}|{}|{}\", " ++ "test_map(HashMap::new()), test_map(HashMap::from([(\":a\", 7)])), " ++ "test_opt_map(HashMap::from([(\":a\", None)])), test_opt_map(HashMap::from([(\":a\", Some(7))])), " ++ "test_multi(Some(1), 2), test_multi(None, 2), test_literal(Some(1)), test_literal(None)); }"),
    Driver = ("one, seven := int64(1), int64(7)\n" ++ "fmt.Printf(\"%d|%d|%d|%d|%d|%d|%d|%d\\n\", " ++ "testMap(map[AlSym]int64{}), testMap(map[AlSym]int64{alSym(\":a\"): 7}), " ++ "testOptMap(map[AlSym]*int64{alSym(\":a\"): nil}), testOptMap(map[AlSym]*int64{alSym(\":a\"): &seven}), " ++ "testMulti(&one, 2), testMulti(nil, 2), testLiteral(&one), testLiteral(nil))"),
    Want = "4|7|0|7|3|0|7|9",
    GoOk = xar_t18_st_run_go(Td, "t18gonative", GoOut, Driver, Want),
    RsOk = xar_t18_st_run_rust(Td, "t18_rust_native", Header, RsOut, Tail, Want),
    xar_st_report(
        "t18-native-review-regressions",
        case al_truthy(GoOk) of true -> RsOk; false -> nil end,
        xar_st_m_flags(("go")(GoOk), ("rust")(RsOk))
    ).

%% Self-test 5: Rust live execution + fail-closed mixed nominal check, plus Swift and Kotlin views (with explicit [SKIP]).
% local
% !caps: (!io !fs !exec !try)
% -spec xar_t18_st_static_rust_sk(any()) -> boolean().
xar_t18_st_static_rust_sk(Td) ->
    S7 = xar_t18_st_sec7_src(),
    Rsrc = xar_t18_st_rust_typed_src(),
    MixSrc = "(data A (Aa (v i64)))\n(def m (x) (match x (nil 0) ((Aa n) n)))\n",
    RsTail = "fn main() { println!(\"{}|{}|{}\", opt_double(OptI64::OptSome(4)), opt_double(OptI64::OptNone), opt_or_zero(OptI64::OptSome(9))); }\n",
    {values, OkR, RsOut} = xar_t18_st_try_render(Rsrc, "rust"),
    {values, OkR7, Rs7} = xar_t18_st_try_render(S7, "rust"),
    {values, OkRm, Rsm} = xar_t18_st_try_render(MixSrc, "rust"),
    RRun = case al_truthy(OkR) of
        true ->
            case al_truthy(xar_t18_st_no_markers_p(RsOut)) of
                true ->
                    xar_t18_st_run_rust(Td, "t18_rust_typed", "", RsOut, RsTail, "8|-1|9");
                false -> nil
            end;
        false -> nil
    end,
    R7Ok = case al_truthy(OkR7) of
        true ->
            case al_truthy(xar_t18_st_no_markers_p(Rs7)) of
                true ->
                    xar_st_sk_balanced_p(Rs7);
                false -> nil
            end;
        false -> xar_t18_st_unsupported_p(Rs7, "rust")
    end,
    RmFc = case (not al_truthy(OkRm)) of
        true ->
            xar_str_contains_p(Rsm, "render: mixed nominal match is not supported in rust");
        false -> nil
    end,
    Sw = xar_t18_st_check_sk_lang(Td, "t18_swift_typed", xar_t18_st_sk_typed_src(), "swift"),
    Kt = xar_t18_st_check_sk_lang(Td, "t18_kotlin_typed", xar_t18_st_sk_typed_src(), "kotlin"),
    SwFc = xar_t18_st_diag_all(
        S7,
        ["swift"],
        "render: optional binding with erased numeric operands is not supported in swift"
    ),
    KtFc = xar_t18_st_diag_all(
        S7,
        ["kotlin"],
        "render: optional binding with erased numeric operands is not supported in kotlin"
    ),
    Ok = case al_truthy(RRun) of
        true ->
            case al_truthy(R7Ok) of
                true ->
                    case al_truthy(RmFc) of
                        true ->
                            case al_truthy(al_at(Sw, 0)) of
                                true ->
                                    case al_truthy(al_at(Kt, 0)) of
                                        true ->
                                            case al_truthy(SwFc) of true -> KtFc; false -> nil end;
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
        "t18-static-rust-swift-kotlin",
        Ok,
        case al_truthy(Ok) of
            true -> "Rust live ADT if-match + sec 7 render/fail-closed + mixed-nominal fail-closed + Swift/Kotlin balanced/deterministic (optional swiftc/kotlinc [SKIP]) ok";
            false -> (xar_st_m_flags(("rs-run")(RRun), ("rs7")(R7Ok), ("rs-mix-fc")(RmFc)) ++ " " ++ al_at(Sw, 1) ++ " " ++ al_at(Kt, 1))
        end
    ).

%% Assert that rendering `src` fails closed with `needle` for every language in `langs`.
% local
% !caps: !try
% -spec xar_t18_st_diag_all(string(), any(), string()) -> boolean().
xar_t18_st_diag_all(Src, Langs, Needle) ->
    case (Langs =:= nil orelse Langs =:= []) of
        true -> true;
        false ->
            {values, Ok, Msg} = xar_t18_st_try_render(Src, al_car(Langs)),
            case ((not al_truthy(Ok)) andalso al_truthy(xar_str_contains_p(Msg, Needle))) of
                true -> xar_t18_st_diag_all(Src, al_cdr(Langs), Needle);
                false -> nil
            end
    end.

%% Verify source-preserving and AST compact views preserve all Wave-T18 forms, re-parse, and are idempotent.
% local
% -spec xar_t18_st_check_compact() -> boolean().
xar_t18_st_check_compact() ->
    S7 = xar_t18_st_sec7_src(),
    Ss = xar_t18_st_sem_src(),
    C7s = xar_t15_test_render(S7, "compact-src"),
    C7a = xar_t15_test_render(S7, "compact-ast"),
    C7s2 = xar_t15_test_render(C7s, "compact-src"),
    Css = xar_t15_test_render(Ss, "compact-src"),
    Csa = xar_t15_test_render(Ss, "compact-ast"),
    P7s = xar_parse_lisp(C7s),
    P7a = xar_parse_lisp(C7a),
    P7std = xa_std_parse_lisp(C7s),
    Pss = xar_parse_lisp(Css),
    Psa = xar_parse_lisp(Csa),
    case al_truthy(xar_t18_st_no_markers_p(C7s)) of
        true ->
            case al_truthy(xar_t18_st_no_markers_p(C7a)) of
                true ->
                    case al_truthy(xar_t18_st_no_markers_p(Css)) of
                        true ->
                            case al_truthy(xar_t18_st_no_markers_p(Csa)) of
                                true ->
                                    case (C7s =:= C7s2) of
                                        true ->
                                            case (not al_null(al_car(P7s))) of
                                                true ->
                                                    case (not al_null(al_car(P7a))) of
                                                        true ->
                                                            case (xar_proper_list_len(P7std) =:= 6) of
                                                                true ->
                                                                    case (xar_proper_list_len(al_cdr(P7s)) =:= 6) of
                                                                        true ->
                                                                            case (not al_null(al_car(Pss))) of
                                                                                true ->
                                                                                    case (not al_null(al_car(Psa))) of
                                                                                        true ->
                                                                                            case al_truthy(xar_t15_test_has_list(
                                                                                                C7s,
                                                                                                [
                                                                                                    "(record (:method \"GET\") (:path p) (:timeout :opt tmo 5000))",
                                                                                                    "(: n i64)",
                                                                                                    "(: s str)",
                                                                                                    "(record (:path p) &open)",
                                                                                                    "(if-match (record (:a (: x i64)) &open) v (* x 2) -1)",
                                                                                                    "(if-some ((x a) (y (+ x b))) (list x y) 'none)"
                                                                                                ]
                                                                                            )) of
                                                                                                true ->
                                                                                                    case al_truthy(xar_t15_test_has_list(
                                                                                                        Css,
                                                                                                        [
                                                                                                            "(record (:host) (:port p) &open)",
                                                                                                            "(when-some ((x a) ((y i64) (+ x b))) (+ x y))",
                                                                                                            "(when-match (record (:k (: n i64)) &open) v (+ n 1))"
                                                                                                        ]
                                                                                                    )) of
                                                                                                        true ->
                                                                                                            case al_truthy(xar_t15_test_has_list(C7a, ["(record", "(: n i64)", "(: s str)", "(if-match", "(if-some"])) of
                                                                                                                true ->
                                                                                                                    xar_t15_test_has_list(Csa, ["(when-some", "(when-match"]);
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

%% Verify Contract Section 6 pattern/binding diagnostics and Section 10.2 unsupported-construct diagnostics.
% local
% !caps: !try
xar_t18_st_check_diags() ->
    Dyn4 = ["py", "js", "ts", "erl"],
    D1 = xar_t18_st_diag_all(
        "(def b (v) (match v ((record (a 1)) 1)))",
        Dyn4,
        "Match error: record pattern key must be a keyword symbol, got a"
    ),
    D2 = xar_t18_st_diag_all(
        "(def b (v) (match v ((record (:a x) (:a y)) x)))",
        Dyn4,
        "Match error: duplicate record pattern key :a"
    ),
    D3 = xar_t18_st_diag_all(
        "(def b (v) (match v ((record (:a 1 2)) 1)))",
        Dyn4,
        "Match error: malformed record field pattern (:a 1 2), expected (:k), (:k p), (:k :opt p) or (:k :opt binder default)"
    ),
    D4 = xar_t18_st_diag_all(
        "(def b (v) (match v ((record (:a :opt (cons x y) 1)) x)))",
        Dyn4,
        "Match error: record pattern default for :a needs a binder or _ (a refutable pattern cannot follow a default)"
    ),
    D5 = xar_t18_st_diag_all(
        "(def b (v) (match v ((record (:t)) 1)))",
        Dyn4,
        "Match error: record pattern pun (:t) cannot bind t; write (:t name)"
    ),
    D6 = xar_t18_st_diag_all(
        "(def b (v) (match v ((record (:nil)) 1)))",
        Dyn4,
        "Match error: record pattern pun (:nil) cannot bind nil; write (:nil name)"
    ),
    D7 = xar_t18_st_diag_all(
        "(def b (v) (match v ((record (:a :opt t 1)) 1)))",
        Dyn4,
        "Match error: record pattern pun (:a :opt t 1) cannot bind t; write (:a name)"
    ),
    D8 = xar_t18_st_diag_all(
        "(def b (v) (match v ((record &open (:a x)) x)))",
        Dyn4,
        "Match error: &open must end a record pattern"
    ),
    D9 = xar_t18_st_diag_all(
        "(def b (v) (match v ((: x) 1)))",
        Dyn4,
        "Match error: type pattern expects (: pattern type), got (: x)"
    ),
    D10 = xar_t18_st_diag_all(
        "(def b (v) (if-some (1 v) 1 2))",
        Dyn4,
        "if-some: expected (var expr) or ((var expr) ...) with valid variable symbols"
    ),
    D11 = xar_t18_st_diag_all(
        "(def b (v) (if-some (x v) 1 2 3))",
        Dyn4,
        "if-some: expected at most 1 else expression"
    ),
    D12 = xar_t18_st_diag_all(
        "(def b (v) (when-some (t v) 1))",
        Dyn4,
        "when-some: expected (var expr) or ((var expr) ...) with valid variable symbols"
    ),
    D13 = xar_t18_st_diag_all(
        "(def b (v) (if-match x v))",
        Dyn4,
        "if-match: expected (if-match pattern expr then [else])"
    ),
    D14 = xar_t18_st_diag_all(
        "(def b (v) (when-match x v))",
        Dyn4,
        "when-match: expected (when-match pattern expr body ...)"
    ),
    D15 = xar_t18_st_diag_all("(def b (v) (->> v (if-some (x 1) x)))", ["py", "js", "ts"], "Invalid ->> step"),
    D16 = xar_t18_st_diag_all(
        "(def b () (recv-match ((record (:a x)) x)))",
        ["py", "js", "erl"],
        "render: Wave-T18 recv-match pattern is not supported in "
    ),
    Ok = case al_truthy(D1) of
        true ->
            case al_truthy(D2) of
                true ->
                    case al_truthy(D3) of
                        true ->
                            case al_truthy(D4) of
                                true ->
                                    case al_truthy(D5) of
                                        true ->
                                            case al_truthy(D6) of
                                                true ->
                                                    case al_truthy(D7) of
                                                        true ->
                                                            case al_truthy(D8) of
                                                                true ->
                                                                    case al_truthy(D9) of
                                                                        true ->
                                                                            case al_truthy(D10) of
                                                                                true ->
                                                                                    case al_truthy(D11) of
                                                                                        true ->
                                                                                            case al_truthy(D12) of
                                                                                                true ->
                                                                                                    case al_truthy(D13) of
                                                                                                        true ->
                                                                                                            case al_truthy(D14) of
                                                                                                                true ->
                                                                                                                    case al_truthy(D15) of true -> D16; false -> nil end;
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
    end,
    {values, Ok, case al_truthy(Ok) of
    true -> "";
    false ->
        (xar_st_m_flags(
    ("d1")(D1),
    ("d2")(D2),
    ("d3")(D3),
    ("d4")(D4),
    ("d5")(D5),
    ("d6")(D6),
    ("d7")(D7),
    ("d8")(D8)
) ++ xar_st_m_flags(
    ("d9")(D9),
    ("d10")(D10),
    ("d11")(D11),
    ("d12")(D12),
    ("d13")(D13),
    ("d14")(D14),
    ("d15")(D15),
    ("d16")(D16)
))
end}.

%% Self-test 6: compact round-trip (src + ast, re-parse, idempotent) and all Contract Section 6/10.2 diagnostics.
% local
% !caps: (!io !try)
% -spec xar_t18_st_compact_diags() -> boolean().
xar_t18_st_compact_diags() ->
    CmpOk = xar_t18_st_check_compact(),
    {values, DiagOk, DiagDetail} = xar_t18_st_check_diags(),
    Ok = case al_truthy(CmpOk) of true -> DiagOk; false -> nil end,
    xar_st_report(
        "t18-compact-and-diagnostics",
        Ok,
        case al_truthy(Ok) of
            true -> "compact src/ast round-trip + idempotence + all Contract sec 6 and sec 10.2 fail-closed diagnostics ok";
            false -> (xar_st_m_flags(("compact")(CmpOk), ("diagnostics")(DiagOk)) ++ DiagDetail)
        end
    ).

%% Exercise review regressions: lexical alias scopes, nested ADT projections, and escaped BEAM symbols.
% local
% -spec xar_t18_st_review_src() -> string().
xar_t18_st_review_src() ->
    ("(def __xar_t18_kind (a b) 9)\n" ++ "(def marker () (__xar_t18_kind 'i64 1))\n" ++ "(def identity (if-some) if-some)\n" ++ "(module One (export test) (type R (record (:a i64)))\n" ++ "  (def test (v) (if-match (: _ R) v 11 12)))\n" ++ "(module Two (export test) (type R (record (:b i64)))\n" ++ "  (def test (v) (if-match (: _ R) v 21 22)))\n" ++ "(data Box (Wrap (x any)))\n" ++ "(def extract (v) (if-match (Wrap (: n i64)) v n 0))\n" ++ "(def nested (v) (if-match (Wrap (record (:x :opt n 42))) v n 0))\n" ++ "(def driver ()\n" ++ "  (list (marker) (identity 7) (one/test (map ':a 4)) (two/test (map ':a 4))\n" ++ "        (extract nil) (extract (Wrap 7)) (nested nil) (nested (Wrap (map)))\n" ++ "        (if-match (: _ bool) 'true 1 0) (if-match (: _ bool) 'false 1 0)\n" ++ "        (if-match (: _ bool) t 1 0)))\n").

%% Verify scope and nesting regressions against Python, JS, and Erlang, not only emitted text.
% local
% !caps: (!io !fs !exec)
% -spec xar_t18_st_review_run(any(), boolean()) -> boolean().
xar_t18_st_review_run(Td, Is312) ->
    Src = xar_t18_st_review_src(),
    Py = xar_t15_test_render(Src, "py"),
    Js = xar_t15_test_render(Src, "js"),
    Erl = xar_t15_test_render(Src, "erl"),
    P = xar_t18_st_run_py(
        Td,
        "t18-review-py",
        Py,
        "print(driver())",
        "[9, 7, 11, 22, 0, 7, 0, 42, 0, 0, 1]",
        Is312
    ),
    J = xar_st_run_js(
        Td,
        "t18-review-js",
        Js,
        "console.log(driver().map(String).join(','));",
        "9,7,11,22,0,7,0,42,0,0,1"
    ),
    E = xar_st_run_erl(Td, "t18-review-erl", Erl, "alien_mod:driver()", "[9,7,11,22,0,7,0,42,0,0,1]"),
    xar_st_report(
        "t18-review-regressions",
        case al_truthy(P) of true -> case al_truthy(J) of true -> E; false -> nil end; false -> nil end,
        xar_st_m_flags(("py")(P), ("js")(J), ("erl")(E))
    ).

%% Positive fixture exercising str-disjoint `sym` type patterns across unions, i64 newtypes, and non-binder patterns.
% local
% -spec xar_t18_st_sk_sym_src() -> string().
xar_t18_st_sk_sym_src() ->
    ("(type JobReq (record (:kind str) (:path str) (:timeout :opt i64)))\n" ++ "(type EventPayload (or i64 sym (? JobReq)))\n" ++ "(newtype Score i64)\n" ++ "(type ScoreOrSym (or Score sym))\n" ++ "(def describe-payload ((v EventPayload)) -> i64\n" ++ "  (match v (nil 0) ((: n i64) n) ((: tag sym) (len (str tag))) ((record (:path p) &open) 99)))\n" ++ "(def score-or-sym ((v ScoreOrSym)) -> i64\n" ++ "  (match v ((: tag sym) (len (str tag))) (_ 0)))\n" ++ "(def match-sym-t ((v (or i64 sym))) -> i64\n" ++ "  (match v ((: 't sym) 1) (_ 0)))\n" ++ "(def match-sym-or ((v (or i64 sym))) -> i64\n" ++ "  (match v ((: (or t 'hello) sym) 1) (_ 0)))\n").

%% Compile and execute the str-disjoint `sym` Swift fixture when `swiftc` is present, else emit `[SKIP]`.
% local
% !caps: (!io !fs !exec)
% -spec xar_t18_st_run_swift_sym(any(), string()) -> boolean().
xar_t18_st_run_swift_sym(Td, Code) ->
    Swb = xar_which_cached("swiftc", Td),
    case (Swb =:= "") of
        true ->
            xar_skip("swiftc", "t18_swift_sym swift build+run", (Td ++ "/x")),
            true;
        false ->
            P = xar_path_join(Td, "t18_swift_sym.swift"),
            Bin = xar_path_join(Td, "t18_swift_sym"),
            Tail = ("\nprint([describePayload(nil), describePayload(Int64(17)), describePayload(\"hello\"), " ++ "describePayload(true), describePayload([\":path\": \"/jobs\"]), scoreOrSym(\"xy\"), " ++ "scoreOrSym(Score(val: 7)), matchSymT(true), matchSymT(\"hello\"), matchSymT(Int64(5)), " ++ "matchSymOr(true), matchSymOr(\"hello\"), matchSymOr(\"other\"), matchSymOr(Int64(5))]" ++ ".map { String($0) }.joined(separator: \"|\"))\n"),
            _W = write_file(P, (Code ++ Tail)),
            R = sys_exec([Swb, P, "-o", Bin], ""),
            Run = case (al_car(R) =:= 0) of
                true -> sys_exec([Bin], "");
                false -> R
            end,
            xar_safe_unlink(P),
            xar_safe_unlink(Bin),
            ((al_car(Run) =:= 0) andalso
                (xar_trim(al_car(al_cdr(Run))) =:= "0|17|5|1|99|2|0|1|0|0|1|1|0|0"))
    end.

%% Compile and execute the str-disjoint `sym` Kotlin fixture when `kotlinc` and `java` are present, else `[SKIP]`.
% local
% !caps: (!io !fs !exec)
% -spec xar_t18_st_run_kotlin_sym(any(), string()) -> boolean().
xar_t18_st_run_kotlin_sym(Td, Code) ->
    Ktb = xar_which_cached("kotlinc", Td),
    Java = xar_which_cached("java", Td),
    case (Ktb =:= "") of
        true -> xar_skip("kotlinc", "t18_kotlin_sym kotlin build+run", (Td ++ "/x")),
        true;
        false -> case (Java =:= "") of
            true -> xar_skip("java", "t18_kotlin_sym kotlin build+run", (Td ++ "/x")),
            true;
            false -> P = xar_path_join(Td, "t18_kotlin_sym.kt"),
            Jar = xar_path_join(Td, "t18_kotlin_sym.jar"),
            Tail = ("\nfun main() { println(listOf(describePayload(null), describePayload(17L), " ++ "describePayload(\"hello\"), describePayload(true), describePayload(mapOf(\":path\" to \"/jobs\")), " ++ "scoreOrSym(\"xy\"), scoreOrSym(Score(7L)), matchSymT(true), matchSymT(\"hello\"), matchSymT(5L), " ++ "matchSymOr(true), matchSymOr(\"hello\"), matchSymOr(\"other\"), matchSymOr(5L))" ++ ".joinToString(\"|\")) }\n"),
            _W = write_file(P, (Code ++ Tail)),
            R = sys_exec([Ktb, P, "-include-runtime", "-d", Jar], ""),
            Run = case (al_car(R) =:= 0) of
                true -> sys_exec([Java, "-jar", Jar], "");
                false -> R
            end,
            xar_safe_unlink(P),
            xar_safe_unlink(Jar),
            ((al_car(Run) =:= 0) andalso
                (xar_trim(al_car(al_cdr(Run))) =:= "0|17|5|1|99|2|0|1|0|0|1|1|0|0"))
        end
    end.

%% Verify non-binder `(: 't sym)` and `(: (or t 'hello) sym)` compare `v` directly without `__xar_t18_sym_as` narrowing.
% local
% !caps: !try
% -spec xar_t18_st_sk_sym_lit_no_narrow() -> boolean().
xar_t18_st_sk_sym_lit_no_narrow() ->
    Src = ("(def match-sym-t ((v (or i64 sym))) -> i64 (match v ((: 't sym) 1) (_ 0)))\n" ++ "(def match-sym-or ((v (or i64 sym))) -> i64 (match v ((: (or t 'hello) sym) 1) (_ 0)))\n"),
    {values, SwOk, SwOut} = xar_t18_st_try_render(Src, "swift"),
    {values, KtOk, KtOut} = xar_t18_st_try_render(Src, "kotlin"),
    case al_truthy(SwOk) of
        true ->
            case al_truthy(KtOk) of
                true ->
                    case al_truthy(xar_t18_st_no_markers_p(SwOut)) of
                        true ->
                            case al_truthy(xar_t18_st_no_markers_p(KtOut)) of
                                true ->
                                    case al_truthy(xar_st_sk_balanced_p(SwOut)) of
                                        true ->
                                            case al_truthy(xar_st_sk_balanced_p(KtOut)) of
                                                true ->
                                                    case (not al_truthy(xar_str_contains_p(SwOut, "if let b = x as? Bool, b { return \"t\" }"))) of
                                                        true ->
                                                            case (not al_truthy(xar_str_contains_p(KtOut, "is String -> _x; true -> \"t\""))) of
                                                                true ->
                                                                    case al_truthy(xar_str_contains_p(SwOut, ", true)")) of
                                                                        true ->
                                                                            case al_truthy(xar_str_contains_p(SwOut, ", \"hello\")")) of
                                                                                true ->
                                                                                    case al_truthy(xar_str_contains_p(KtOut, "== (true as Any?)")) of
                                                                                        true ->
                                                                                            xar_str_contains_p(KtOut, "== (\"hello\" as Any?)");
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

%% Assert that every fixture in `srcs` fails closed on `sym` in both Swift and Kotlin.
% local
% !caps: !try
% -spec xar_t18_st_sk_sym_fail_all(any()) -> boolean().
xar_t18_st_sk_sym_fail_all(Srcs) ->
    case (Srcs =:= nil orelse Srcs =:= []) of
        true -> true;
        false ->
            case al_truthy(xar_t18_st_diag_all(al_car(Srcs), ["swift"], "render: type pattern sym is not supported in swift")) of
                true ->
                    case al_truthy(xar_t18_st_diag_all(al_car(Srcs), ["kotlin"], "render: type pattern sym is not supported in kotlin")) of
                        true ->
                            xar_t18_st_sk_sym_fail_all(al_cdr(Srcs));
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Verify fail-closed rejection of `sym` patterns whenever `str`, `bool`, shadowing binders, or type params are possible.
% local
% !caps: !try
% -spec xar_t18_st_sk_sym_fail_closed() -> boolean().
xar_t18_st_sk_sym_fail_closed() ->
    xar_t18_st_sk_sym_fail_all(
        [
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
        ]
    ).

%% Self-test 9: Swift/Kotlin str-disjoint `sym` patterns render cleanly and fail closed whenever `str` or `bool` is possible.
% local
% !caps: (!io !fs !exec !try)
% -spec xar_t18_st_sk_sym_disjoint(any()) -> boolean().
xar_t18_st_sk_sym_disjoint(Td) ->
    Src = xar_t18_st_sk_sym_src(),
    {values, SwOk, SwOut} = xar_t18_st_try_render(Src, "swift"),
    {values, KtOk, KtOut} = xar_t18_st_try_render(Src, "kotlin"),
    SwShape = case al_truthy(SwOk) of
        true ->
            case al_truthy(xar_t18_st_no_markers_p(SwOut)) of
                true ->
                    case al_truthy(xar_st_sk_balanced_p(SwOut)) of
                        true ->
                            case al_truthy(xar_str_contains_p(SwOut, "if v is String { return true }; if let b = v as? Bool { return b }")) of
                                true ->
                                    xar_str_contains_p(SwOut, "if let b = x as? Bool, b { return \"t\" }");
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    KtShape = case al_truthy(KtOk) of
        true ->
            case al_truthy(xar_t18_st_no_markers_p(KtOut)) of
                true ->
                    case al_truthy(xar_st_sk_balanced_p(KtOut)) of
                        true ->
                            case al_truthy(xar_str_contains_p(KtOut, "_x is String || _x == true")) of
                                true ->
                                    xar_str_contains_p(KtOut, "is String -> _x; true -> \"t\"");
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    LitOk = xar_t18_st_sk_sym_lit_no_narrow(),
    SwRun = case al_truthy(SwShape) of
        true -> xar_t18_st_run_swift_sym(Td, SwOut);
        false -> nil
    end,
    KtRun = case al_truthy(KtShape) of
        true -> xar_t18_st_run_kotlin_sym(Td, KtOut);
        false -> nil
    end,
    FcOk = xar_t18_st_sk_sym_fail_closed(),
    Ok = case al_truthy(SwShape) of
        true ->
            case al_truthy(KtShape) of
                true ->
                    case al_truthy(LitOk) of
                        true ->
                            case al_truthy(SwRun) of
                                true ->
                                    case al_truthy(KtRun) of true -> FcOk; false -> nil end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    xar_st_report(
        "t18-sk-sym-disjoint",
        Ok,
        case al_truthy(Ok) of
            true -> "Swift/Kotlin str-disjoint sym pattern (EventPayload, i64 newtype, non-binder 't/or) renders cleanly; str/bool/shadowed/tvar/impl fail closed";
            false ->
                xar_st_m_flags(
                    ("sw")(SwShape),
                    ("kt")(KtShape),
                    ("lit")(LitOk),
                    ("sw-run")(SwRun),
                    ("kt-run")(KtRun),
                    ("fc")(FcOk)
                )
        end
    ).

%% Run all Wave-T18 Pillar A renderer self-tests across all 10 targets (hook into `xar-st-run-one`).
% !caps: (!io !fs !exec !try)
% -spec xar_st_t18(any()) -> boolean().
xar_st_t18(Td) ->
    Pyb = xar_t18_st_py_bin(Td),
    Is312 = xar_t18_st_py312_p(Pyb),
    Ok1 = xar_t18_st_sec7_dyn(Td, Is312),
    Ok2 = xar_t18_st_sem_dyn(Td, Is312),
    Ok3 = xar_t18_st_static_go(Td),
    Ok4 = xar_t18_st_static_cpp(Td),
    Ok5 = xar_t18_st_static_rust_sk(Td),
    Ok6 = xar_t18_st_compact_diags(),
    Ok7 = xar_t18_st_review_run(Td, Is312),
    Ok8 = xar_t18_st_native_review(Td),
    Ok9 = xar_t18_st_sk_sym_disjoint(Td),
    case al_truthy(Ok1) of
        true ->
            case al_truthy(Ok2) of
                true ->
                    case al_truthy(Ok3) of
                        true ->
                            case al_truthy(Ok4) of
                                true ->
                                    case al_truthy(Ok5) of
                                        true ->
                                            case al_truthy(Ok6) of
                                                true ->
                                                    case al_truthy(Ok7) of
                                                        true ->
                                                            case al_truthy(Ok8) of true -> Ok9; false -> nil end;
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

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_wrap(X) when is_integer(X) ->
    ((X + (1 bsl 60)) band ((1 bsl 61) - 1)) - (1 bsl 60).

al_vec(Xs) -> {al_vec, Xs}.

al_at(nil, _) -> nil;
al_at({al_vec, L}, I) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    lists:nth(K + 1, L);
al_at(L, I) when is_list(L) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    lists:nth(K + 1, L).

al_len(nil) -> 0;
al_len({al_vec, L}) -> length(L);
al_len(M) when is_map(M) -> map_size(M);
al_len(L) when is_list(L) -> length(L);
al_len(B) when is_binary(B) -> byte_size(B).

al_sub({al_vec, L}, I, J) -> {al_vec, lists:sublist(L, I + 1, J - I)};
al_sub(L, I, J) when is_list(L) -> lists:sublist(L, I + 1, J - I).

al_nth(I, L) when is_list(L), I >= 0 ->
    case I < length(L) of
        true -> lists:nth(I + 1, L);
        false -> nil
    end;
al_nth(_, _) -> nil.

al_cons(H, nil) -> [H];
al_cons(H, T) -> [H | T].

al_car([H | _]) -> H;
al_car(_) -> nil.

al_cdr([_ | T]) -> T;
al_cdr(_) -> nil.

al_str(X) when is_integer(X) -> integer_to_list(X);
al_str(X) when is_float(X) -> float_to_list(X, [{decimals, 16}, compact]);
al_str(X) when is_atom(X) -> atom_to_list(X);
al_str(X) when is_list(X) -> X;
al_str(X) -> lists:flatten(io_lib:format("~p", [X])).

al_sym(S) when is_list(S) -> list_to_atom(S);
al_sym(A) when is_atom(A) -> A.

al_try(Thunk) ->
    try {al_vec, [ok, Thunk()]}
    catch _:Reason -> {al_vec, [err, Reason]}
    end.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

