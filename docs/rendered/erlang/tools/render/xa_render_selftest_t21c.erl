% [Alien pure view (erlang) | 11 fns, 0 structs | 9 effectful]
% effects: sys-exec=8
-module(alien_mod).
-export([xar_st_t21c/1]).

%% Check that no internal `__xar_t21_vecop` marker leaked into rendered output.
% local
% -spec xar_t21_st_clean_p(string()) -> boolean().
xar_t21_st_clean_p(Out) ->
    ((al_len(Out) > 0) andalso (not al_truthy(xar_str_contains_p(Out, "__xar_t21_vecop")))).

%% Build the six-family compound-length and six-builtin Alien fixture rendered across all 10 targets.
% local
% -spec xar_t21_st_fixture_src() -> string().
xar_t21_st_fixture_src() ->
    ("(def (join-vec M N) ((a (vec i64 M)) (b (vec i64 N))) -> (vec i64 (+ M N))\n" ++ "  (vec-append a b))\n" ++ "(def (push-i64 N) ((v (i64-vec N)) (x i64)) -> (i64-vec (+ N 1))\n" ++ "  (vec-push v x))\n" ++ "(def (push-f64 N) ((v (f64-vec N)) (x f64)) -> (f64-vec (+ N 1))\n" ++ "  (vec-push v x))\n" ++ "(def (push-f32 N) ((v (f32-vec N)) (x f64)) -> (f32-vec (+ N 1))\n" ++ "  (vec-push v x))\n" ++ "(def (push-i32 N) ((v (i32-vec N)) (x i64)) -> (i32-vec (+ N 1))\n" ++ "  (vec-push v x))\n" ++ "(def (push-u8 N) ((v (u8-vec N)) (x i64)) -> (u8-vec (+ N 1))\n" ++ "  (vec-push v x))\n" ++ "(def (join-u8 M N) ((a (u8-vec M)) (b (u8-vec N))) -> (u8-vec (+ M N))\n" ++ "  (vec-append a b))\n" ++ "(def (slice-i64 N) ((v (i64-vec N)) (lo i64) (hi i64)) -> i64-vec\n" ++ "  (vec-sub v lo hi))\n" ++ "(def (take-f64 N) ((v (f64-vec N)) (k i64)) -> f64-vec\n" ++ "  (vec-take v k))\n" ++ "(def (drop-i32 N) ((v (i32-vec N)) (k i64)) -> i32-vec\n" ++ "  (vec-drop v k))\n" ++ "(def (tail-u8 N) ((v (u8-vec (+ N 1)))) -> (u8-vec N)\n" ++ "  (vec-tail v))\n" ++ "(def (double-len N) ((v (f64-vec (* 2 N)))) -> (f64-vec (- (* 2 N) 1))\n" ++ "  (vec-tail v))\n" ++ "(def (bor-join M N) ((a (&f64-vec M)) (b (&f64-vec N))) -> (f64-vec (+ M N))\n" ++ "  (vec-append a b))\n").

%% Verify all 10 targets render compound linear lengths and six-family checked helpers with zero marker leaks.
% local
% !caps: !try
% -spec xar_t21_st_all_targets() -> boolean().
xar_t21_st_all_targets() ->
    Src = xar_t21_st_fixture_src(),
    {values, OkPy, Py} = xar_t15_test_try_render(Src, "py"),
    {values, OkJs, Js} = xar_t15_test_try_render(Src, "js"),
    {values, OkTs, Ts} = xar_t15_test_try_render(Src, "ts"),
    {values, OkRs, Rs} = xar_t15_test_try_render(Src, "rust"),
    {values, OkGo, Go} = xar_t15_test_try_render(Src, "go"),
    {values, OkCpp, Cpp} = xar_t15_test_try_render(Src, "cpp"),
    {values, OkErl, Erl} = xar_t15_test_try_render(Src, "erl"),
    {values, OkSw, Sw} = xar_t15_test_try_render(Src, "swift"),
    {values, OkKt, Kt} = xar_t15_test_try_render(Src, "kotlin"),
    {values, OkCmp, Cmp} = xar_t15_test_try_render(Src, "compact"),
    case al_truthy(OkPy) of
        true ->
            case al_truthy(xar_t21_st_clean_p(Py)) of
                true ->
                    case al_truthy(xar_t15_test_has_list(
                        Py,
                        [
                            "from typing import",
                            "Annotated",
                            "Sequence[float]",
                            "Annotated[Sequence[float], \"M\"]",
                            "\"(+ M N)\"",
                            "\"(- (* 2 N) 1)\"",
                            "al_vec_append(",
                            "al_i64_vec_push(",
                            "al_f64_vec_push(",
                            "al_f32_vec_push(",
                            "al_i32_vec_push(",
                            "al_u8_vec_push(",
                            "al_vec_sub(",
                            "al_vec_take(",
                            "al_vec_drop(",
                            "al_vec_tail("
                        ]
                    )) of
                        true ->
                            case al_truthy(OkJs) of
                                true ->
                                    case al_truthy(xar_t21_st_clean_p(Js)) of
                                        true ->
                                            case al_truthy(xar_t15_test_has_list(
                                                Js,
                                                [
                                                    "alVecAppend(",
                                                    "alVecPushI64(",
                                                    "alVecPush(",
                                                    "alVecSub(",
                                                    "alVecTake(",
                                                    "alVecDrop(",
                                                    "alVecTail("
                                                ]
                                            )) of
                                                true ->
                                                    case al_truthy(OkTs) of
                                                        true ->
                                                            case al_truthy(xar_t21_st_clean_p(Ts)) of
                                                                true ->
                                                                    case al_truthy(xar_t15_test_has_list(
                                                                        Ts,
                                                                        [
                                                                            "/* len=(+ M N) */",
                                                                            "/* len=(* 2 N) */",
                                                                            "/* len=(- (* 2 N) 1) */",
                                                                            "Readonly<Float64Array> /* len=M */",
                                                                            "alVecAppend(",
                                                                            "alVecPushI64(",
                                                                            "alVecPush(",
                                                                            "alVecSub("
                                                                        ]
                                                                    )) of
                                                                        true ->
                                                                            case (not al_truthy(xar_str_contains_p(Ts, "function joinVec<"))) of
                                                                                true ->
                                                                                    case al_truthy(OkRs) of
                                                                                        true ->
                                                                                            case al_truthy(xar_t21_st_clean_p(Rs)) of
                                                                                                true ->
                                                                                                    case al_truthy(xar_t15_test_has_list(
                                                                                                        Rs,
                                                                                                        [
                                                                                                            "/* len=(+ M N) */",
                                                                                                            "/* len=(* 2 N) */",
                                                                                                            "al_vec_append(a, b)",
                                                                                                            "al_vec_append(",
                                                                                                            "al_vec_append_u8(",
                                                                                                            "al_vec_push(",
                                                                                                            "al_vec_push_i32(",
                                                                                                            "al_vec_push_u8(",
                                                                                                            "al_vec_push_f32(",
                                                                                                            "al_vec_sub(",
                                                                                                            "al_vec_take(",
                                                                                                            "al_vec_drop(",
                                                                                                            "al_vec_tail("
                                                                                                        ]
                                                                                                    )) of
                                                                                                        true ->
                                                                                                            case (not al_truthy(xar_str_contains_p(Rs, "fn join_vec<"))) of
                                                                                                                true ->
                                                                                                                    case al_truthy(OkGo) of
                                                                                                                        true ->
                                                                                                                            case al_truthy(xar_t21_st_clean_p(Go)) of
                                                                                                                                true ->
                                                                                                                                    case al_truthy(xar_t15_test_has_list(
                                                                                                                                        Go,
                                                                                                                                        [
                                                                                                                                            "/* len=(+ M N) */",
                                                                                                                                            "/* len=(* 2 N) */",
                                                                                                                                            "alVecAppend(",
                                                                                                                                            "alVecPush(",
                                                                                                                                            "alVecPushI32(",
                                                                                                                                            "alVecPushU8(",
                                                                                                                                            "alVecPushF32(",
                                                                                                                                            "alVecSub(",
                                                                                                                                            "alVecTake(",
                                                                                                                                            "alVecDrop(",
                                                                                                                                            "alVecTail("
                                                                                                                                        ]
                                                                                                                                    )) of
                                                                                                                                        true ->
                                                                                                                                            case (not al_truthy(xar_str_contains_p(Go, "func joinVec["))) of
                                                                                                                                                true ->
                                                                                                                                                    case al_truthy(OkCpp) of
                                                                                                                                                        true ->
                                                                                                                                                            case al_truthy(xar_t21_st_clean_p(Cpp)) of
                                                                                                                                                                true ->
                                                                                                                                                                    case al_truthy(xar_t15_test_has_list(
                                                                                                                                                                        Cpp,
                                                                                                                                                                        [
                                                                                                                                                                            "/* len=(+ M N) */",
                                                                                                                                                                            "/* len=(* 2 N) */",
                                                                                                                                                                            "al_vec_append(",
                                                                                                                                                                            "al_vec_push(",
                                                                                                                                                                            "al_vec_sub(",
                                                                                                                                                                            "al_vec_take(",
                                                                                                                                                                            "al_vec_drop(",
                                                                                                                                                                            "al_vec_tail("
                                                                                                                                                                        ]
                                                                                                                                                                    )) of
                                                                                                                                                                        true ->
                                                                                                                                                                            case al_truthy(OkErl) of
                                                                                                                                                                                true ->
                                                                                                                                                                                    case al_truthy(xar_t21_st_clean_p(Erl)) of
                                                                                                                                                                                        true ->
                                                                                                                                                                                            case al_truthy(xar_t15_test_has_list(
                                                                                                                                                                                                Erl,
                                                                                                                                                                                                [
                                                                                                                                                                                                    "al_vec_append(",
                                                                                                                                                                                                    "al_vec_append_u8(",
                                                                                                                                                                                                    "al_i64_vec_push(",
                                                                                                                                                                                                    "al_f64_vec_push(",
                                                                                                                                                                                                    "al_f32_vec_push(",
                                                                                                                                                                                                    "al_i32_vec_push(",
                                                                                                                                                                                                    "al_u8_vec_push(",
                                                                                                                                                                                                    "al_vec_sub(",
                                                                                                                                                                                                    "al_vec_take(",
                                                                                                                                                                                                    "al_vec_drop(",
                                                                                                                                                                                                    "al_vec_tail("
                                                                                                                                                                                                ]
                                                                                                                                                                                            )) of
                                                                                                                                                                                                true ->
                                                                                                                                                                                                    case al_truthy(OkSw) of
                                                                                                                                                                                                        true ->
                                                                                                                                                                                                            case al_truthy(xar_t21_st_clean_p(Sw)) of
                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                    case al_truthy(xar_t15_test_has_list(
                                                                                                                                                                                                                        Sw,
                                                                                                                                                                                                                        [
                                                                                                                                                                                                                            "/* len=(+ M N) */",
                                                                                                                                                                                                                            "alVecAppend(",
                                                                                                                                                                                                                            "alVecPush(",
                                                                                                                                                                                                                            "alVecPushI32(",
                                                                                                                                                                                                                            "alVecPushU8(",
                                                                                                                                                                                                                            "alVecPushF32(",
                                                                                                                                                                                                                            "alVecSub(",
                                                                                                                                                                                                                            "alVecTake(",
                                                                                                                                                                                                                            "alVecDrop(",
                                                                                                                                                                                                                            "alVecTail("
                                                                                                                                                                                                                        ]
                                                                                                                                                                                                                    )) of
                                                                                                                                                                                                                        true ->
                                                                                                                                                                                                                            case (not al_truthy(xar_str_contains_p(Sw, "func joinVec<"))) of
                                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                                    case al_truthy(OkKt) of
                                                                                                                                                                                                                                        true ->
                                                                                                                                                                                                                                            case al_truthy(xar_t21_st_clean_p(Kt)) of
                                                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                                                    case al_truthy(xar_t15_test_has_list(
                                                                                                                                                                                                                                                        Kt,
                                                                                                                                                                                                                                                        [
                                                                                                                                                                                                                                                            "/* len=(+ M N) */",
                                                                                                                                                                                                                                                            "alVecAppend(",
                                                                                                                                                                                                                                                            "alVecPush(",
                                                                                                                                                                                                                                                            "alVecSub(",
                                                                                                                                                                                                                                                            "alVecTake(",
                                                                                                                                                                                                                                                            "alVecDrop(",
                                                                                                                                                                                                                                                            "alVecTail("
                                                                                                                                                                                                                                                        ]
                                                                                                                                                                                                                                                    )) of
                                                                                                                                                                                                                                                        true ->
                                                                                                                                                                                                                                                            case (not al_truthy(xar_str_contains_p(Kt, "fun <M"))) of
                                                                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                                                                    case al_truthy(OkCmp) of
                                                                                                                                                                                                                                                                        true ->
                                                                                                                                                                                                                                                                            xar_t15_test_has_list(
                                                                                                                                                                                                                                                                                Cmp,
                                                                                                                                                                                                                                                                                [
                                                                                                                                                                                                                                                                                    "(vec i64 (+ M N))",
                                                                                                                                                                                                                                                                                    "(f64-vec (- (* 2 N) 1))",
                                                                                                                                                                                                                                                                                    "(vec-append a b)",
                                                                                                                                                                                                                                                                                    "(vec-push v x)",
                                                                                                                                                                                                                                                                                    "(vec-sub v lo hi)",
                                                                                                                                                                                                                                                                                    "(vec-take v k)",
                                                                                                                                                                                                                                                                                    "(vec-drop v k)",
                                                                                                                                                                                                                                                                                    "(vec-tail v)"
                                                                                                                                                                                                                                                                                ]
                                                                                                                                                                                                                                                                            );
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

%% Execute rendered Python fixture and verify all six families, fresh results, and checked range/bounds/type traps.
% local
% !caps: (!io !fs !exec !try)
% -spec xar_t21_st_run_py(any()) -> boolean().
xar_t21_st_run_py(Td) ->
    {values, Ok, Py} = xar_t15_test_try_render(xar_t21_st_fixture_src(), "py"),
    case (not al_truthy(Ok)) of
        true -> nil;
        false ->
            Tail = ("def _tr(f):\n" ++ "    try: f(); return 'NOERR'\n" ++ "    except Exception as e: return type(e).__name__\n" ++ "r1 = join_vec([1, 2], [3])\n" ++ "r2 = push_i64([10, 20], 30)\n" ++ "r3 = push_f64([1.5], 2)\n" ++ "r4 = push_f32([1.0], 0.1)\n" ++ "r5 = push_i32([1], -2147483648)\n" ++ "r6 = push_u8([0], 255)\n" ++ "r7 = slice_i64([10, 20, 30, 40], 1, 3)\n" ++ "r8 = take_f64([1.0, 2.0, 3.0], 2)\n" ++ "r9 = drop_i32([1, 2, 3], 1)\n" ++ "r10 = tail_u8([9, 8, 7])\n" ++ "e_u8 = _tr(lambda: push_u8([1], 256))\n" ++ "e_i32 = _tr(lambda: push_i32([1], 2147483648))\n" ++ "e_i64 = _tr(lambda: push_i64([1], 1 << 63))\n" ++ "e_neg = _tr(lambda: slice_i64([1, 2], -1, 1))\n" ++ "e_bool = _tr(lambda: slice_i64([1, 2], True, 2))\n" ++ "e_empty = _tr(lambda: tail_u8([]))\n" ++ "e_kind = _tr(lambda: join_vec(42, [1]))\n" ++ "print(f'{r1}|{r2}|{r3}|{len(r4)}|{r4[1] != 0.1}|{r5}|{r6}|{r7}|{r8}|{r9}|{r10}|{e_u8}|{e_i32}|{e_i64}|{e_neg}|{e_bool}|{e_empty}|{e_kind}')\n"),
            xar_st_run_py(
                Td,
                "t21c-py",
                Py,
                Tail,
                "[1, 2, 3]|[10, 20, 30]|[1.5, 2.0]|2|True|[1, -2147483648]|[0, 255]|[20, 30]|[1.0, 2.0]|[2, 3]|[8, 7]|ValueError|ValueError|ValueError|IndexError|TypeError|IndexError|TypeError"
            )
    end.

%% Execute rendered JS fixture in Node and verify TypedArray family preservation, fresh copies, and checked traps.
% local
% !caps: (!io !fs !exec !try)
% -spec xar_t21_st_run_js(any()) -> boolean().
xar_t21_st_run_js(Td) ->
    Nb = xar_which_cached("node", (Td ++ "/x")),
    case (Nb =:= "") of
        true ->
            xar_skip("node", "t21c js run", (Td ++ "/x")),
            true;
        false ->
            {values, Ok, Js} = xar_t15_test_try_render(xar_t21_st_fixture_src(), "js"),
            case (not al_truthy(Ok)) of
                true -> nil;
                false ->
                    Tail = ("function _tr(f) { try { f(); return 'NOERR'; } catch (e) { return e.name; } }\n" ++ "const a = new Uint8Array([1, 2]), b = new Uint8Array([3, 4]);\n" ++ "const u = joinU8(a, b);\n" ++ "const f64 = pushF64(new Float64Array([1.5]), 2n);\n" ++ "const f32 = pushF32(new Float32Array([1.0]), 0.1);\n" ++ "const i32 = pushI32(new Int32Array([5]), 2147483647n);\n" ++ "const i64 = pushI64([10n], 20n);\n" ++ "const sl = takeF64(f64, 1n);\n" ++ "sl[0] = 99.0;\n" ++ "const fresh = f64[0] === 1.5;\n" ++ "const tl = tailU8(u);\n" ++ "const eFam = _tr(() => alVecAppend(new Float64Array([1]), new Int32Array([1])));\n" ++ "const eU8 = _tr(() => pushU8(a, 256n));\n" ++ "const eI32 = _tr(() => pushI32(i32, -2147483649n));\n" ++ "const eI64 = _tr(() => pushI64(i64, 1n << 63n));\n" ++ "const eNeg = _tr(() => sliceI64([1n, 2n], -1n, 1n));\n" ++ "const eEmpty = _tr(() => tailU8(new Uint8Array([])));\n" ++ "console.log([u instanceof Uint8Array, f64 instanceof Float64Array, f32 instanceof Float32Array, i32 instanceof Int32Array, fresh, Array.from(tl).join(','), eFam, eU8, eI32, eI64, eNeg, eEmpty].join('|'));\n"),
                    Fp = xar_path_join(Td, "t21c_js.mjs"),
                    _W = write_file(Fp, (Js ++ "\n" ++ Tail)),
                    R = sys_exec([Nb, Fp], ""),
                    _U = xar_safe_unlink(Fp),
                    Want = "true|true|true|true|true|2,3,4|TypeError|RangeError|RangeError|RangeError|RangeError|RangeError",
                    case ((al_car(R) =:= 0) andalso (xar_trim(al_car(al_cdr(R))) =:= Want)) of
                        true -> true;
                        false ->
                            print(("  t21c js run: rc=" ++ al_str(al_car(R)) ++ " out=" ++ xar_trim(al_car(al_cdr(R))) ++ " err=" ++ xar_trim(al_nth(2, R)))),
                            nil
                    end
            end
    end.

%% Build and execute rendered Go fixture (`go vet` + `go build`), verifying all six families and checked panics.
% local
% !caps: (!io !fs !exec !try)
% -spec xar_t21_st_run_go(any()) -> boolean().
xar_t21_st_run_go(Td) ->
    Gob = xar_which_cached("go", (Td ++ "/x")),
    case (Gob =:= "") of
        true ->
            xar_skip("go", "t21c go build+run", (Td ++ "/x")),
            true;
        false ->
            {values, Ok, Go} = xar_t15_test_try_render(xar_t21_st_fixture_src(), "go"),
            case (not al_truthy(Ok)) of
                true -> nil;
                false ->
                    Dir = xar_path_join(Td, "t21c_go"),
                    _Mk = sys_mkdir(Dir),
                    Pos = string_find(Go, "package alien\n", 0),
                    View = case (Pos >= 0) of
                        true -> (al_sub(Go, 0, Pos) ++ "package main\n" ++ al_sub(Go, al_wrap((Pos + 14)), al_len(Go)));
                        false -> Go
                    end,
                    Drv = ("package main\nimport \"fmt\"\n" ++ "func traps(f func()) (ok bool) { defer func() { if recover() != nil { ok = true } }(); f(); return false }\n" ++ "func main() {\n" ++ "\tu := joinU8([]uint8{1, 2}, []uint8{3})\n" ++ "\tp := pushU8(u, 255)\n" ++ "\ts := sliceI64([]int64{10, 20, 30}, 1, 3)\n" ++ "\ttl := tailU8(u)\n" ++ "\tpi32 := pushI32([]int32{1}, 2147483647)\n" ++ "\tpf32 := pushF32([]float32{1.0}, 2.5)\n" ++ "\teU8 := traps(func() { pushU8(u, 256) })\n" ++ "\teI32 := traps(func() { pushI32(pi32, 2147483648) })\n" ++ "\teOob := traps(func() { sliceI64([]int64{1, 2}, -1, 1) })\n" ++ "\teEmp := traps(func() { tailU8([]uint8{}) })\n" ++ "\tfmt.Printf(\"%d|%d|%v|%v|%d|%.1f|%v|%v|%v|%v\\n\", len(p), p[3], s, tl, pi32[1], pf32[1], eU8, eI32, eOob, eEmp)\n" ++ "}\n"),
                    _M = write_file(xar_path_join(Dir, "go.mod"), "module t21c\n\ngo 1.21\n"),
                    _V = write_file(xar_path_join(Dir, "view.go"), View),
                    _D = write_file(xar_path_join(Dir, "driver_main.go"), Drv),
                    Sh = "cd \"$2\" && export GOFLAGS=-mod=mod GOTOOLCHAIN=local GOPROXY=off && \"$1\" vet ./... && \"$1\" build -o run_bin ./... && ./run_bin",
                    R = sys_exec(["/bin/sh", "-c", Sh, "_", Gob, Dir], ""),
                    _Rm = sys_exec(["/bin/rm", "-rf", "--", Dir], ""),
                    Want = "4|255|[20 30]|[2 3]|2147483647|2.5|true|true|true|true",
                    case ((al_car(R) =:= 0) andalso (xar_trim(al_car(al_cdr(R))) =:= Want)) of
                        true -> true;
                        false ->
                            print(("  t21c go run: rc=" ++ al_str(al_car(R)) ++ " out=" ++ xar_trim(al_car(al_cdr(R))) ++ " err=" ++ xar_trim(al_nth(2, R)))),
                            nil
                    end
            end
    end.

%% Compile and execute rendered C++20 fixture via `g++ -std=c++20`, verifying all six families and checked exceptions.
% local
% !caps: (!io !fs !exec !try)
% -spec xar_t21_st_run_cpp(any()) -> boolean().
xar_t21_st_run_cpp(Td) ->
    Gpp = xar_which_cached("g++", (Td ++ "/x")),
    case (Gpp =:= "") of
        true ->
            xar_skip("g++", "t21c cpp build+run", (Td ++ "/x")),
            true;
        false ->
            {values, Ok, Cpp} = xar_t15_test_try_render(xar_t21_st_fixture_src(), "cpp"),
            case (not al_truthy(Ok)) of
                true -> nil;
                false ->
                    SrcP = xar_path_join(Td, "t21c_cpp.cpp"),
                    BinP = xar_path_join(Td, "t21c_cpp_bin"),
                    Drv = ("\n#include <iostream>\n" ++ "template <typename F> static bool traps(F f) { try { f(); return false; } catch (const std::exception&) { return true; } }\n" ++ "int main() {\n" ++ "  auto u = join_u8(std::vector<uint8_t>{1, 2}, std::vector<uint8_t>{3});\n" ++ "  auto p = push_u8(u, int64_t{255});\n" ++ "  auto s = slice_i64(std::vector<int64_t>{10, 20, 30}, 1, 3);\n" ++ "  auto tl = tail_u8(u);\n" ++ "  auto pi32 = push_i32(std::vector<int32_t>{1}, int64_t{2147483647});\n" ++ "  auto pf32 = push_f32(std::vector<float>{1.0f}, 2.5);\n" ++ "  bool eU8 = traps([&]{ (void)push_u8(u, int64_t{256}); });\n" ++ "  bool eI32 = traps([&]{ (void)push_i32(pi32, int64_t{2147483648LL}); });\n" ++ "  bool eOob = traps([&]{ (void)slice_i64(std::vector<int64_t>{1, 2}, -1, 1); });\n" ++ "  bool eEmp = traps([&]{ (void)tail_u8(std::vector<uint8_t>{}); });\n" ++ "  std::cout << p.size() << '|' << int(p[3]) << '|' << s[0] << ',' << s[1] << '|' << int(tl[0]) << ',' << int(tl[1]) << '|' << pi32[1] << '|' << pf32[1] << '|' << eU8 << '|' << eI32 << '|' << eOob << '|' << eEmp << '\\n';\n" ++ "  return 0;\n}\n"),
                    _W = write_file(SrcP, (Cpp ++ Drv)),
                    Cr = sys_exec([Gpp, "-std=c++20", "-O0", "-o", BinP, SrcP], ""),
                    _U1 = xar_safe_unlink(SrcP),
                    case (not (al_car(Cr) =:= 0)) of
                        true ->
                            print(("  t21c cpp compile: " ++ xar_trim(al_nth(2, Cr)))),
                            nil;
                        false ->
                            Rr = sys_exec([BinP], ""),
                            _U2 = xar_safe_unlink(BinP),
                            Want = "4|255|20,30|2,3|2147483647|2.5|1|1|1|1",
                            case ((al_car(Rr) =:= 0) andalso (xar_trim(al_car(al_cdr(Rr))) =:= Want)) of
                                true -> true;
                                false ->
                                    print(("  t21c cpp run: got=" ++ xar_trim(al_car(al_cdr(Rr))) ++ " want=" ++ Want)),
                                    nil
                            end
                    end
            end
    end.

%% Verify every non-compact target fails closed with exact `render: <op> on <fam> is not supported in <target>`.
% local
% !caps: (!io !try)
% -spec xar_t21_st_fail_closed_one(string(), string(), any()) -> boolean().
xar_t21_st_fail_closed_one(Src, ExpectPfx, Langs) ->
    case (Langs =:= nil orelse Langs =:= []) of
        true -> true;
        false ->
            Lang = al_car(Langs),
            {values, Ok, Msg} = xar_t15_test_try_render(Src, Lang),
            Want = (ExpectPfx ++ " is not supported in " ++ Lang),
            case ((not al_truthy(Ok)) andalso al_truthy(xar_str_contains_p(Msg, Want))) of
                true -> xar_t21_st_fail_closed_one(Src, ExpectPfx, al_cdr(Langs));
                false ->
                    print(("  t21c fail-closed [" ++ Lang ++ "]: ok=" ++ al_str(Ok) ++ " got=" ++ Msg ++ " want=" ++ Want)),
                    nil
            end
    end.

%% Test fail-closed diagnostics for unknown family, mismatched families, and non-vector operand, plus shadowing.
% local
% !caps: (!io !try)
% -spec xar_t21_st_fail_closed_and_shadow() -> boolean().
xar_t21_st_fail_closed_and_shadow() ->
    Langs = ["py", "js", "ts", "rust", "go", "cpp", "erl", "swift", "kotlin"],
    OkUnkP = xar_t21_st_fail_closed_one("(def f (v) (vec-push v 1))\n", "render: vec-push on unknown", Langs),
    OkUnkA = xar_t21_st_fail_closed_one(
        "(def f (a b) (vec-append a b))\n",
        "render: vec-append on unknown",
        Langs
    ),
    OkUnkS = xar_t21_st_fail_closed_one("(def f (v) (vec-sub v 0 1))\n", "render: vec-sub on unknown", Langs),
    OkMis = xar_t21_st_fail_closed_one(
        "(def f ((a (vec i64)) (b i64-vec)) (vec-append a b))\n",
        "render: vec-append on vec and i64-vec",
        Langs
    ),
    OkNonv = xar_t21_st_fail_closed_one("(def f ((n i64)) (vec-tail n))\n", "render: vec-tail on i64", Langs),
    ShadowSrc = ("(def vec-push ((v i64) (x i64)) -> i64 (+ v x))\n" ++ "(def use-top ((a i64)) -> i64 (vec-push a 1))\n" ++ "(def use-loc ((x i64)) -> i64 (let ((vec-tail (lambda ((n i64)) -> i64 n))) (funcall vec-tail x)))\n"),
    {values, OkShPy, ShPy} = xar_t15_test_try_render(ShadowSrc, "py"),
    {values, OkShGo, ShGo} = xar_t15_test_try_render(ShadowSrc, "go"),
    {values, OkCmpUnk, CmpUnk} = xar_t15_test_try_render("(def f (v) (vec-push v 1))\n", "compact"),
    case al_truthy(OkUnkP) of
        true ->
            case al_truthy(OkUnkA) of
                true ->
                    case al_truthy(OkUnkS) of
                        true ->
                            case al_truthy(OkMis) of
                                true ->
                                    case al_truthy(OkNonv) of
                                        true ->
                                            case al_truthy(OkShPy) of
                                                true ->
                                                    case al_truthy(xar_t21_st_clean_p(ShPy)) of
                                                        true ->
                                                            case (not al_truthy(xar_str_contains_p(ShPy, "al_vec_push("))) of
                                                                true ->
                                                                    case al_truthy(OkShGo) of
                                                                        true ->
                                                                            case al_truthy(xar_t21_st_clean_p(ShGo)) of
                                                                                true ->
                                                                                    case (not al_truthy(xar_str_contains_p(ShGo, "alVecPush("))) of
                                                                                        true ->
                                                                                            case al_truthy(OkCmpUnk) of
                                                                                                true ->
                                                                                                    xar_str_contains_p(CmpUnk, "(vec-push v 1)");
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

%% Run optional `tsc --noEmit --strict` and `rustc` checks on rendered TS/Rust views (`[SKIP]` when absent).
% local
% !caps: (!io !fs !exec !try)
% -spec xar_t21_st_run_opt_tools(any()) -> boolean().
xar_t21_st_run_opt_tools(Td) ->
    Src = xar_t21_st_fixture_src(),
    {values, OkTs, Ts} = xar_t15_test_try_render(Src, "ts"),
    {values, OkRs, Rs} = xar_t15_test_try_render(Src, "rust"),
    Tsc = xar_which_cached("tsc", Td),
    OkTsc = case (Tsc =:= "") of
        true -> xar_skip("tsc", "t21c ts tsc --noEmit --strict", (Td ++ "/x")),
        true;
        false -> case (not al_truthy(OkTs)) of
            true -> nil;
            false -> Tp = xar_path_join(Td, "t21c_strict.ts"),
            _W = write_file(Tp, Ts),
            R = sys_exec([Tsc, "--noEmit", "--strict", "--target", "ES2022", "--module", "ES2022", Tp], ""),
            _U = xar_safe_unlink(Tp),
            case (al_car(R) =:= 0) of
                true -> true;
                false ->
                    print(("  t21c tsc: " ++ xar_trim(al_car(al_cdr(R))) ++ " " ++ xar_trim(al_nth(2, R)))),
                    nil
            end
        end
    end,
    Rc = xar_which_cached("rustc", Td),
    OkRc = case (Rc =:= "") of
        true -> xar_skip("rustc", "t21c rust check", (Td ++ "/x")),
        true;
        false -> case (not al_truthy(OkRs)) of
            true -> nil;
            false -> Rp = xar_path_join(Td, "t21c_rs.rs"),
            Bp = xar_path_join(Td, "t21c_rs_bin"),
            Tail = "\nfn main() { let u = join_u8(vec![1, 2], vec![3]); let p = push_u8(u, 255); println!(\"{}|{:?}\", p.len(), p); }\n",
            _W_1 = write_file(Rp, (Rs ++ Tail)),
            Cr = sys_exec([Rc, "--edition=2021", "-o", Bp, Rp], ""),
            _U1 = xar_safe_unlink(Rp),
            case (not (al_car(Cr) =:= 0)) of
                true ->
                    print(("  t21c rustc: " ++ xar_trim(al_nth(2, Cr)))),
                    nil;
                false ->
                    Rr = sys_exec([Bp], ""),
                    _U2 = xar_safe_unlink(Bp),
                    case ((al_car(Rr) =:= 0) andalso (xar_trim(al_car(al_cdr(Rr))) =:= "4|[1, 2, 3, 255]")) of
                        true -> true;
                        false ->
                            print(("  t21c rust run: " ++ xar_trim(al_car(al_cdr(Rr))))),
                            nil
                    end
            end
        end
    end,
    case al_truthy(OkTsc) of true -> OkRc; false -> nil end.

%% Run all Wave-T21 Pillar C renderer self-tests (10 targets, live execution, fail-closed diagnostics, shadowing).
% !caps: (!io !fs !exec !try)
% -spec xar_st_t21c(any()) -> boolean().
xar_st_t21c(Td) ->
    OkAll = xar_t21_st_all_targets(),
    OkPy = xar_t21_st_run_py(Td),
    OkJs = xar_t21_st_run_js(Td),
    OkGo = xar_t21_st_run_go(Td),
    OkCpp = xar_t21_st_run_cpp(Td),
    OkOpt = xar_t21_st_run_opt_tools(Td),
    OkFc = xar_t21_st_fail_closed_and_shadow(),
    AllOk = case al_truthy(OkAll) of
        true ->
            case al_truthy(OkPy) of
                true ->
                    case al_truthy(OkJs) of
                        true ->
                            case al_truthy(OkGo) of
                                true ->
                                    case al_truthy(OkCpp) of
                                        true ->
                                            case al_truthy(OkOpt) of true -> OkFc; false -> nil end;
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
        "t21c-linear-vecn-and-six-family-builtins",
        AllOk,
        "10 targets compound lengths, 6-family checked helpers (py/js/go/cpp live + opt tsc/rustc), fail-closed diagnostics, shadowing"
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

al_vec_append_max({al_vec, A}, {al_vec, B}, Max) when is_list(A), is_list(B) ->
    case length(A) + length(B) =< Max of true -> {al_vec, A ++ B}; false -> erlang:error(badarg) end;
al_vec_append_max(_, _, _) -> erlang:error(badarg).

al_vec_append(A, B) -> al_vec_append_max(A, B, 33554432).

al_vec_append_u8(A, B) -> al_vec_append_max(A, B, 268435456).

al_vec_push({al_vec, V}, X) when is_list(V) ->
    case length(V) < 33554432 of true -> {al_vec, V ++ [X]}; false -> erlang:error(badarg) end;
al_vec_push(_, _) -> erlang:error(badarg).

al_i64_vec_push({al_vec, V}, X) when is_list(V), is_integer(X), X >= -9223372036854775808, X =< 9223372036854775807 ->
    case length(V) < 33554432 of true -> {al_vec, V ++ [X]}; false -> erlang:error(badarg) end;
al_i64_vec_push(_, _) -> erlang:error(badarg).

al_i32_vec_push({al_vec, V}, X) when is_list(V), is_integer(X), X >= -2147483648, X =< 2147483647 ->
    case length(V) < 134217724 of true -> {al_vec, V ++ [X]}; false -> erlang:error(badarg) end;
al_i32_vec_push(_, _) -> erlang:error(badarg).

al_u8_vec_push({al_vec, V}, X) when is_list(V), is_integer(X), X >= 0, X =< 255 ->
    case length(V) < 268435456 of true -> {al_vec, V ++ [X]}; false -> erlang:error(badarg) end;
al_u8_vec_push(_, _) -> erlang:error(badarg).

al_f64_vec_push({al_vec, V}, X) when is_list(V), is_number(X) ->
    case length(V) < 33554432 of true -> {al_vec, V ++ [float(X)]}; false -> erlang:error(badarg) end;
al_f64_vec_push(_, _) -> erlang:error(badarg).

al_f32_vec_push({al_vec, V}, X) when is_list(V), is_number(X) ->
    <<F:32/float>> = <<(float(X)):32/float>>,
    case length(V) < 134217724 of true -> {al_vec, V ++ [F]}; false -> erlang:error(badarg) end;
al_f32_vec_push(_, _) -> erlang:error(badarg).

al_vec_sub({al_vec, V}, Lo, Hi) when is_list(V), is_integer(Lo), is_integer(Hi), Lo >= 0, Lo =< Hi ->
    case Hi =< length(V) of true -> {al_vec, lists:sublist(V, Lo + 1, Hi - Lo)}; false -> erlang:error(badarg) end;
al_vec_sub(_, _, _) -> erlang:error(badarg).

al_vec_take({al_vec, V}, K) when is_list(V), is_integer(K) -> al_vec_sub({al_vec, V}, 0, K);
al_vec_take(_, _) -> erlang:error(badarg).

al_vec_drop({al_vec, V}, K) when is_list(V), is_integer(K) -> al_vec_sub({al_vec, V}, K, length(V));
al_vec_drop(_, _) -> erlang:error(badarg).

al_vec_tail({al_vec, V}) when is_list(V) -> al_vec_sub({al_vec, V}, 1, length(V));
al_vec_tail(_) -> erlang:error(badarg).

