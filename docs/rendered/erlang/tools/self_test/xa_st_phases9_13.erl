% [Alien pure view (erlang) | 129 fns, 0 structs | 78 effectful]
% effects: sys-exec=20
-module(alien_mod).
-export([xat_p9_err_cases/0, xat_check_p9_type_errs/3, xat_run_phase9/2, xat_sec_hide/0, xat_sec_d1_bad_cases/0, xat_sec_fn_defs_caps/4, xat_sec_fn_defs/3, xat_sec_run_bad/4, xat_sec_ok_src/0, xat_sec_cut_bt/1, xat_sec_run1/3, xat_sec_compile/6, xat_sec_d1_one/4, xat_sec_d1_ok_one/5, xat_sec_d2_unbound_cases/0, xat_sec_d2_names/0, xat_sec_d2_bad_loop/6, xat_sec_d2_ok_src/0, xat_sec_d2_pure_rej_src/0, xat_sec_d2_pure_rej_loop/5, xat_sec_d2_ok_one/4, xat_sec_d2_sandbox/2, xat_sec_d2_xao/3, xat_sec_d3_cases/0, xat_sec_d3_extra_defs/0, xat_sec_d3_cmp/4, xat_sec_par_caps/7, xat_sec_par/6, xat_sec_d3/3, xat_sec_sink_defs/0, xat_sec_sink_cases/0, xat_sec_gread_defs/0, xat_sec_gread_cases/0, xat_sec_else_defs/0, xat_sec_else_cases/0, xat_sec_par_extra/3, xat_sec_slice_user_fn/3, xat_sec_ar_cases/0, xat_sec_ar_loop/5, xat_sec_ar_ok/3, xat_sec_ar_sandbox/2, xat_sec_ar_xao/3, xat_sec_ax_build/7, xat_sec_ax_run/9, xat_private_group_p/2, xat_check_xao_ancestors/7, xat_check_xao_ancestors_shared/8, xat_check_xao_output_input_aliases/4, xat_check_xao_alias_exec_budget/4, xat_sec_xao_auth/3, xat_sec_arity/4, xat_sec_sh_entries/0, xat_sec_sh_plist/3, xat_sec_sh_lam/1, xat_sec_sh_binder_cases/4, xat_sec_sh_par_def/3, xat_sec_sh_batch_exprs/6, xat_sec_sh_batch_entries/4, xat_sec_sh_udef_cases/3, xat_sec_sh_udef_loop/4, xat_sec_sh_driver_calls/3, xat_count_sub_loop/5, xat_first_diff_idx/5, xat_diff_snippet/2, xat_sec_sh_run_batch/5, xat_sec_shadow/3, xat_sec_cap_src/1, xat_sec_cap_fns/0, xat_sec_cap_run_fns/3, xat_sec_cap_no_files/2, xat_sec_cap_one/4, xat_sec_cap_daemon/3, xat_sec_cap_evil/2, xat_sec_cap/3, xat_rtfix_dot_src/0, xat_rtfix_dot_ext_exp/0, xat_rtfix_sandbox_src/0, xat_rtfix_dot/3, xat_rtfix_dot_sandbox/2, xat_rtfix_apply_src/0, xat_rtfix_apply/3, xat_rtfix_prefix/0, xat_rtfix_err_cases/0, xat_rtfix_errs_one/4, xat_rtfix_try/3, xat_f64v_src/0, xat_f64v_one/4, xat_f64v_keys/1, xat_f64v_run/3, xat_rtfix_run/3, xat_sec_types_run/2, xat_p10_perf_src/0, xat_run_p10a/2, xat_expect_fail_tokens/3, xat_expect_fail_stdout_tokens/3, xat_expect_ok_tokens/3, xat_expect_ok_exact/3, xat_run_p10b/3, xat_run_p10c/3, xat_run_p10d/2, xat_run_p10e_daemon/4, xat_check_daemon_client_isolation/3, xat_check_daemon_client_deadline/3, xat_check_build_publication/3, xat_run_p10e/3, xat_check_compiler_safety_output/2, xat_run_compiler_safety/2, xat_native_runtime_safety_src/0, xat_check_native_runtime_safety/2, xat_run_native_runtime_safety/2, xat_run_phase10/2, xat_p11_simd_i64_src/0, xat_run_p11a/2, xat_p11_adt_src/0, xat_run_p11b/3, xat_run_p11c/2, xat_run_p11d/3, xat_run_p11e/3, xat_run_phase11/2, xat_p12_rt_src/0, xat_p12_sb_src/0, xat_run_phase12/2, xat_p13a_src/0, xat_run_p13a/2, xat_p13b_src/0, xat_run_p13b/2, xat_p13c_src/0, xat_run_p13c/2, xat_sec_sandbox_src/0]).

%% Return 4 negative type-checker cases (arg mismatch, struct mismatch, bad return type, bad builtin arg).
xat_p9_err_cases() ->
    [
        ["err1-i64-str", "(defun e1-f ((n i64)) -> i64 n)\n(defun xa-cli-main () (e1-f \"bad\"))\n"],
        [
            "err2-struct-mismatch",
            "(defstruct pt2 (x i64) (y i64))\n(defstruct box1 (val i64))\n(defun e2-f ((p pt2)) -> i64 (pt2-x p))\n(defun xa-cli-main () (e2-f (make-box1 7)))\n"
        ],
        ["err3-bad-ret", "(defun bad-ret ((x i64)) -> i64 \"nope\")\n(defun xa-cli-main () (bad-ret 1))\n"],
        ["err4-bad-bi", "(defun bad-bi ((n i64)) (string-length n))\n(defun xa-cli-main () (bad-bi 5))\n"]
    ].

%% Verify each negative Phase 9 case fails compilation with a `Type error` diagnostic.
% !caps: (!fs !exec)
xat_check_p9_type_errs(Comp, Td, Cases) ->
    case (Cases =:= nil orelse Cases =:= []) of
        true -> nil;
        false ->
            C = al_car(Cases),
            Lbl = al_car(C),
            Src = al_car(al_cdr(C)),
            Lp = xat_put_file(Td, ("p9_" ++ Lbl ++ ".aln"), Src),
            Bp = xat_path_join(Td, ("p9_" ++ Lbl ++ "_elf")),
            Res = sys_exec(
                [Comp, "--call", "xa-compile-air-m4b-elf-packed", "--aln-file-arg", Lp, "--out-elf", Bp],
                ""
            ),
            Rc = al_car(Res),
            Comb = (al_car(al_cdr(Res)) ++ al_nth(2, Res)),
            case (Rc =:= 0) of
                true -> ("Phase9 " ++ Lbl ++ " expected non-zero rc, got 0");
                false -> case al_null(xat_contains(Comb, "Type error")) of
                    true -> ("Phase9 " ++ Lbl ++ " missing 'Type error' in output: " ++ xat_trunc(Comb, 200));
                    false -> xat_check_p9_type_errs(Comp, Td, al_cdr(Cases))
                end
            end
    end.

%% Phase 9: verify gradual typing, unboxed f64, polymorphic ops across -O1/-O2/GC64K, static type rejects, and the `xat-sec-types-run` security suite.
% !caps: (!io !fs !net !exec !try)
xat_run_phase9(Cfg, Td) ->
    T0 = sys_time_ns(),
    Comp = maps:get("compiler", Cfg, nil),
    Lp = xat_put_file(Td, "p9_types.aln", xat_p9_types_src()),
    Bp1 = xat_path_join(Td, "p9_o1_elf"),
    Bp2 = xat_path_join(Td, "p9_o2_elf"),
    ExpOut = "(42 198 5 42 33 (0 10 10 2 2 3 3 4 4 5 5 6 6) 9003000 (t nil t 11 22 33) 10 (98 101 101 98) (t t t t t t nil) 69 7 9 nil (6 11 6 48 8) 42 77 31 25 (9 3 18 2 nil t nil 12 21 31 42) ((6 3 4 0 3 4 4 2 3) (98 30 4 99 3 22 33) (4 40 t nil 3 88 99 1) (\"55\" \"3.0\" \"ok\" \"bcde\" \"abcdef\") (foo bcd bar) (3 123 55) (\"\" \"x\" \"ab\" \"abcd\") (\"bcd\" 97)) (bcd \"bcd\" 77) ((4 67 \"2\" dynsym 42 2 4 \"abc\") (3 20 \"1\" dynsym 42 1 3 \"abc\") (3 33 \"2\" dynsym 42 2 3 \"abc\") (4 98 \"0\" dynsym 42 1 4 \"abc\")))",
    Ce1 = xat_compile_elf(Comp, "xa-compile-air-m4b-elf-packed", Lp, Bp1, "Phase9 -O1"),
    Ce2 = xat_compile_elf(Comp, "xa-compile-air-m4b-elf-o2", Lp, Bp2, "Phase9 -O2"),
    case xat_first_err([Ce1, Ce2]) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xat_first_err(
                [
                    xat_check_ldd_static(Bp1, "Phase9 -O1 ELF64"),
                    xat_check_objdump_elf(Bp1, "Phase9 -O1 ELF64"),
                    xat_check_ldd_static(Bp2, "Phase9 -O2 ELF64"),
                    xat_check_objdump_elf(Bp2, "Phase9 -O2 ELF64")
                ]
            ) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    xat_bind_ok(
                        ok1(out1, err1),
                        xat_exec_check([Bp1, "--call", "p9-run-all"], "", "Phase9 -O1 run"),
                        xat_bind_ok(
                            ok2(out2, err2),
                            xat_exec_check([Bp2, "--call", "p9-run-all"], "", "Phase9 -O2 run"),
                            begin
                                S1 = xat_trim(out1),
                                S2 = xat_trim(out2),
                                case (not (S1 =:= ExpOut)) of
                                    true -> ("Phase9 -O1 expected mismatch:\n  GOT=" ++ S1 ++ "\n  EXP=" ++ ExpOut);
                                    false -> case (not (S1 =:= S2)) of
                                        true -> ("Phase9 -O1 vs -O2 parity mismatch:\n  O1=" ++ S1 ++ "\n  O2=" ++ S2);
                                        false -> {values, Ok1g, Out1g, Err1g} = xat_exec_check([Bp1, "--gc-size", "65536", "--call", "p9-run-all"], "", "Phase9 -O1 GC64K"),
                                        case ((Ok1g =:= nil orelse Ok1g =:= []) orelse (not (xat_trim(Out1g) =:= S1))) of
                                            true -> ("Phase9 -O1 GC64K mismatch: " ++ Out1g);
                                            false ->
                                                {values, Ok2g, Out2g, Err2g} = xat_exec_check(
                                                    [Bp2, "--gc-size", "65536", "--gc-stats", "--call", "p9-run-all"],
                                                    "",
                                                    "Phase9 -O2 GC64K"
                                                ),
                                                case ((Ok2g =:= nil orelse Ok2g =:= []) orelse (not (xat_trim(Out2g) =:= S1))) of
                                                    true -> ("Phase9 -O2 GC64K mismatch: " ++ Out2g);
                                                    false ->
                                                        case xat_check_p9_type_errs(Comp, Td, xat_p9_err_cases()) of
                                                            AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                                            _ ->
                                                                case xat_sec_types_run(Cfg, Td) of
                                                                    AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                                                    _ ->
                                                                        begin
                                                                            GcN = xat_extract_int_after(Err2g, "GC_COLLECTIONS="),
                                                                            Ms = xat_ms_since(T0),
                                                                            print(("  [PASS] Phase 9 (" ++ al_str(Ms) ++ " ms): " ++ "gradual types + unboxed f64 + vec(0..6) + struct->vec + " ++ "-O1 == -O2 == GC64K(" ++ al_str(GcN) ++ ") + 4x Type error OK")),
                                                                            nil
                                                                        end
                                                                end
                                                        end
                                                end
                                        end
                                    end
                                end
                            end
                        )
                    )
            end
    end.

%% Return an opaque `(def hide (x) ...)` helper that defeats constant folding so runtime tag/bounds checks execute.
xat_sec_hide() ->
    "(def hide (x) (car (cdr (list 0 x))))\n".

%% Return 33 dynamic type/bounds failure cases for string and symbol builtins (D1 regression).
xat_sec_d1_bad_cases() ->
    [
        ["strlen-fixnum", "(string-length (hide 1000))", "Expected string"],
        ["strlen-sym", "(string-length (hide 'abc))", "Expected string"],
        ["strlen-vec", "(string-length (hide (vec 1 2 3)))", "Expected string"],
        ["strlen-nil", "(string-length (hide nil))", "Expected string"],
        ["charcode-fixnum", "(char-code (hide 1000))", "Expected string"],
        ["sref-fixnum", "(string-ref (hide 77) 0)", "Expected string"],
        ["sref-fixnum-var", "(string-ref (hide 77) (hide 0))", "Expected string"],
        ["sref-oob-var", "(string-ref (hide \"abc\") (hide 1000000))", "Index out of bounds"],
        ["sref-oob-neg", "(string-ref (hide \"abc\") (hide -9))", "Index out of bounds"],
        ["sref-oob-const", "(string-ref (hide \"abc\") 100)", "Index out of bounds"],
        ["sref-badidx", "(string-ref (hide \"abc\") (hide 'x))", "Expected integer"],
        ["chcode-sref-oob", "(char-code (string-ref (hide \"abc\") (hide 99)))", "Index out of bounds"],
        ["chcode-sref-oob-const", "(char-code (string-ref (hide \"abc\") 99))", "Index out of bounds"],
        ["chcode-sref-tag", "(char-code (string-ref (hide 5) (hide 0)))", "Expected string"],
        ["chcode-sref-tag-const", "(char-code (string-ref (hide 5) 0))", "Expected string"],
        ["eqat-fixnum", "(string-eq-at (hide 1000) 0 \"a\")", "Expected string"],
        ["eqat-needle", "(string-eq-at \"abc\" 0 (hide 1000))", "Expected string"],
        ["find-fixnum", "(string-find (hide 1000) \"a\" 0)", "Expected string"],
        ["find-needle-sym", "(string-find \"abc\" (hide 'a) 0)", "Expected string"],
        ["sub-fixnum", "(sub (hide 1000) 0 1)", "Expected string"],
        ["sub-badidx", "(sub (hide \"abc\") (hide 'x) 1)", "Expected integer"],
        ["cat2-fixnum", "(cat \"a\" (hide 1000))", "Expected string"],
        ["cat2-sym", "(cat (hide 'abc) \"\")", "Expected string"],
        ["cat1-fixnum", "(cat (hide 1000))", "Expected string"],
        ["cat3-sym", "(cat \"a\" \"b\" (hide 'sym))", "Expected string"],
        ["sappend1-fixnum", "(string-append (hide 1000))", "Expected string"],
        ["downcase-fixnum", "(string-downcase (hide 1000))", "Expected string"],
        ["tosym-fixnum", "(string-to-symbol (hide 1000))", "Expected string"],
        ["tonum-fixnum", "(string-to-number (hide 1000))", "Expected string"],
        ["sym2str-fixnum", "(symbol-to-string (hide 1000))", "Runtime type error"],
        ["sym2str-str", "(symbol-to-string (hide \"abc\"))", "Runtime type error"],
        ["elt-str-badidx", "(elt (hide \"abc\") (hide 'x))", "Expected integer"],
        ["funcall-strlen", "(funcall (hide string-length) (hide 1000))", "Expected string"]
    ].

%% Wrap a list of test expressions into numbered `(def sN () ...)` functions with inferred or forced capability annotations.
xat_sec_fn_defs_caps(Cases, Idx, ForceCaps, Acc) ->
    case (Cases =:= nil orelse Cases =:= []) of
        true -> string_join(lists:reverse(Acc), "\n");
        false ->
            Body = al_nth(1, al_car(Cases)),
            Caps = case (not (ForceCaps =:= "")) of
                true -> ForceCaps;
                false -> case (al_truthy(xat_contains(Body, "print \"S\"")) orelse al_truthy(xat_contains(Body, "(shp-"))) of
                    true -> " (!io !dyn)";
                    false -> case (al_truthy(xat_contains(Body, "(print ")) orelse al_truthy(xat_contains(Body, "(sk6 "))) of
                        true -> " !io";
                        false -> case al_truthy(xat_contains(Body, "(xa-try ")) of
                            true -> " !try";
                            false -> case al_truthy(xat_contains(Body, "(xa-jit-call ")) of
                                true -> " !jit";
                                false -> ""
                            end
                        end
                    end
                end
            end,
            xat_sec_fn_defs_caps(
                al_cdr(Cases),
                al_wrap((Idx + 1)),
                ForceCaps,
                al_cons(("(def s" ++ al_str(Idx) ++ " ()" ++ Caps ++ " " ++ Body ++ ")"), Acc)
            )
    end.

%% Wrap test cases into numbered `(def sN () ...)` functions with automatically inferred capability annotations.
xat_sec_fn_defs(Cases, Idx, Acc) ->
    xat_sec_fn_defs_caps(Cases, Idx, "", Acc).

%% Invoke every generated `sN` error case in a compiled binary and assert non-zero exit with its expected diagnostic.
% !caps: !exec
xat_sec_run_bad(Bin, Cases, Idx, Label) ->
    case (Cases =:= nil orelse Cases =:= []) of
        true -> nil;
        false ->
            C = al_car(Cases),
            case xat_expect_fail_tokens(
                [Bin, "--call", ("s" ++ al_str(Idx))],
                [al_nth(2, C)],
                (Label ++ " " ++ al_car(C))
            ) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xat_sec_run_bad(Bin, al_cdr(Cases), al_wrap((Idx + 1)), Label)
            end
    end.

%% Return the positive D1 string-builtin fixture verifying valid dynamic string operations succeed.
xat_sec_ok_src() ->
    (xat_sec_hide() ++ "(def ok1 () (list (string-length (hide \"abc\")) (char-code (hide \"A\")) (string-ref (hide \"abc\") 1)" ++ " (string-ref (hide \"abc\") (hide -1)) (cat (hide \"a\") \"b\" (hide \"c\")) (cat (hide \"x\"))" ++ " (sub (hide \"abcdef\") 1 3) (symbol-to-string (hide 'foo)) (symbol-to-string (hide nil))" ++ " (string-downcase (hide \"AbC\")) (string-to-symbol (hide \"q\")) (string-to-number (hide \"42\"))" ++ " (string-eq-at (hide \"abc\") 1 (hide \"bc\")) (string-find (hide \"abcabc\") (hide \"ca\") 0)" ++ " (char-code (string-ref (hide \"xyz\") 1)) (elt (hide \"abc\") 2) (len (hide \"abcd\"))))\n").

%% Strip trailing `Backtrace:` lines from stderr so -O1 and -O2 error diagnostics compare cleanly.
xat_sec_cut_bt(S) ->
    I = string_find(S, "Backtrace:", 0),
    case (I < 0) of
        true -> S;
        false -> xat_trim(al_sub(S, 0, I))
    end.

%% Execute one function (optionally under 64KB GC) and format `rc=... out=... err=...` for differential comparison.
% !caps: !exec
xat_sec_run1(Bin, Fn, Gc) ->
    Argv = case al_truthy(Gc) of
        true -> [Bin, "--gc-size", "65536", "--call", Fn];
        false -> [Bin, "--call", Fn]
    end,
    Res = sys_exec(Argv, ""),
    ("rc=" ++ al_str(al_car(Res)) ++ " out=" ++ xat_trim(al_car(al_cdr(Res))) ++ " err=" ++ xat_sec_cut_bt(xat_trim(al_nth(2, Res)))).

%% Write a temporary `.aln` snippet and compile it at -O1 or -O2, returning `(err bin-path)`.
% !caps: (!fs !net !exec)
xat_sec_compile(Dm, Comp, Td, Tag, Src, O2) ->
    Lp = xat_path_join(Td, ("sec_" ++ Tag ++ ".aln")),
    Bp = xat_path_join(
        Td,
        ("sec_" ++ Tag ++ case al_truthy(O2) of
            true -> "_o2";
            false -> "_o1"
        end)
    ),
    E = begin
        write_file(Lp, Src),
        xat_dm_compile_elf(
            Dm,
            Comp,
            Lp,
            Bp,
            O2,
            ("SecTypes " ++ Tag ++ case al_truthy(O2) of
                true -> " -O2";
                false -> " -O1"
            end)
        )
    end,
    {values, E, Bp}.

%% Compile and run all 33 D1 string-builtin runtime tag/bounds failure cases at -O1 or -O2.
% !caps: (!fs !net !exec)
xat_sec_d1_one(Dm, Comp, Td, O2) ->
    Label = case al_truthy(O2) of
        true -> "SecD1 -O2";
        false -> "SecD1 -O1"
    end,
    Cases = xat_sec_d1_bad_cases(),
    xat_bind_err(
        e(bp),
        xat_sec_compile(
            Dm,
            Comp,
            Td,
            case al_truthy(O2) of
                true -> "d1o2";
                false -> "d1o1"
            end,
            (xat_sec_hide() ++ xat_sec_fn_defs(Cases, 0, nil) ++ "\n"),
            O2
        ),
        begin
            R = xat_sec_run_bad(bp, Cases, 0, Label),
            xat_safe_unlink(bp),
            R
        end
    ).

%% Compile and verify the D1 valid-string fixture matches expected output under normal and 64KB GC.
% !caps: (!fs !net !exec)
xat_sec_d1_ok_one(Dm, Comp, Td, O2, Exp) ->
    xat_bind_err(
        e(bp),
        xat_sec_compile(
            Dm,
            Comp,
            Td,
            case al_truthy(O2) of
                true -> "d1ko2";
                false -> "d1ko1"
            end,
            xat_sec_ok_src(),
            O2
        ),
        begin
            Got = xat_sec_run1(bp, "ok1", nil),
            Gotg = xat_sec_run1(bp, "ok1", true),
            _U = xat_safe_unlink(bp),
            case (not (Got =:= Exp)) of
                true -> ("SecD1 valid-string results " ++ case al_truthy(O2) of
            true -> "-O2";
            false -> "-O1"
        end ++ " mismatch got=" ++ Got ++ " exp=" ++ Exp);
                false -> case (not (Gotg =:= Exp)) of
                    true -> ("SecD1 valid-string results GC64K mismatch got=" ++ Gotg);
                    false -> nil
                end
            end
        end
    ).

%% D2 -- unbound variables
%% Return 7 unbound-variable cases (including dead branches and dead `let` bindings) that must fail compilation.
xat_sec_d2_unbound_cases() ->
    [
        ["read", "(def p () (list 1 undefined-zzz))"],
        ["strlen", "(def p () (string-length undefined-zzz))"],
        ["call", "(def p () (undefined-fn-zzz 1 2))"],
        ["later-fn-body", "(def a () (b))\n(def b () nope-zzz)\n"],
        ["dead-if", "(def p () (if nil undefined6 1))"],
        ["dead-let", "(def p () (let ((x undefined9)) 1))"],
        ["dead-let-fn", "(def p () (let ((f undefined13)) 1))"]
    ].

%% Return the expected unbound symbol names corresponding to `xat-sec-d2-unbound-cases`.
xat_sec_d2_names() ->
    [
        "undefined-zzz",
        "undefined-zzz",
        "undefined-fn-zzz",
        "nope-zzz",
        "undefined6",
        "undefined9",
        "undefined13"
    ].

%% Verify every D2 unbound-variable case fails at both -O1 and -O2 with `Unbound variable: <name>`.
% !caps: (!fs !net !exec)
xat_sec_d2_bad_loop(Dm, Comp, Td, Cases, Names, Idx) ->
    case (Cases =:= nil orelse Cases =:= []) of
        true -> nil;
        false ->
            C = al_car(Cases),
            Lp = xat_put_file(Td, ("sec_unb" ++ al_str(Idx) ++ ".aln"), al_nth(1, C)),
            Bp = xat_path_join(Td, ("sec_unb" ++ al_str(Idx) ++ "_elf")),
            E2 = xat_dm_expect_fail_tokens(
                Dm,
                Comp,
                Lp,
                Bp,
                nil,
                [("Unbound variable: " ++ al_car(Names))],
                ("SecD2 -O1 " ++ al_car(C))
            ),
            E3 = xat_dm_expect_fail_tokens(
                Dm,
                Comp,
                Lp,
                Bp,
                true,
                [("Unbound variable: " ++ al_car(Names))],
                ("SecD2 -O2 " ++ al_car(C))
            ),
            case xat_first_err([E2, E3]) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xat_sec_d2_bad_loop(Dm, Comp, Td, al_cdr(Cases), al_cdr(Names), al_wrap((Idx + 1)))
            end
    end.

%% Return the positive D2 fixture verifying forward function references, mutual recursion, and `cond` `else`/`otherwise` still work.
xat_sec_d2_ok_src() ->
    ("(def read-later () (+ (later-val) 1))\n" ++ "(def make-41 () 41)\n" ++ "(def later-val () 10)\n" ++ "(def even-p (n) (if (= n 0) t (odd-p (- n 1))))\n" ++ "(def odd-p (n) (if (= n 0) nil (even-p (- n 1))))\n" ++ "(def sec-ok () (list (read-later) (make-41) (even-p 10) (let ((f (lambda (x) (+ x (later-val))))) (f 1))" ++ " (cond ((= 1 2) 'a) (else 'b)) (cond ((= 1 2) 'a) (otherwise 'c))))\n").

%% Return pure-mode rejection cases (`defvar`, `setq`, `while`) tested alongside D2.
xat_sec_d2_pure_rej_src() ->
    [
        ["defvar", "(defvar g 1)\n(def f () g)\n"],
        ["setq", "(def f () (let ((x 1)) (setq x 2) x))\n"],
        ["while", "(def f () (while t 1))\n"]
    ].

%% Verify D2 pure-mode reject cases fail compilation with `Pure error` at -O1 or -O2.
% !caps: (!fs !net !exec)
xat_sec_d2_pure_rej_loop(Dm, Comp, Td, Cases, O2) ->
    case (Cases =:= nil orelse Cases =:= []) of
        true -> nil;
        false ->
            C = al_car(Cases),
            Lp = xat_put_file(Td, ("sec_prej_" ++ al_car(C) ++ ".aln"), al_nth(1, C)),
            Bp = xat_path_join(Td, ("sec_prej_" ++ al_car(C) ++ "_elf")),
            case xat_dm_expect_fail_tokens(
                Dm,
                Comp,
                Lp,
                Bp,
                O2,
                ["Pure error"],
                ("SecD2 pure-reject " ++ al_car(C) ++ case al_truthy(O2) of
                    true -> " -O2";
                    false -> " -O1"
                end)
            ) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xat_sec_d2_pure_rej_loop(Dm, Comp, Td, al_cdr(Cases), O2)
            end
    end.

%% Verify D2 positive forward-reference/mutual-recursion execution and pure-mode rejects at -O1 or -O2.
% !caps: (!fs !net !exec)
xat_sec_d2_ok_one(Dm, Comp, Td, O2) ->
    xat_bind_err(
        e(bp),
        xat_sec_compile(
            Dm,
            Comp,
            Td,
            case al_truthy(O2) of
                true -> "d2o2";
                false -> "d2o1"
            end,
            xat_sec_d2_ok_src(),
            O2
        ),
        begin
            Got = xat_sec_run1(bp, "sec-ok", nil),
            _U = xat_safe_unlink(bp),
            case (not (Got =:= "rc=0 out=(11 41 t 11 b c) err=")) of
                true ->
                    ("SecD2 valid forward refs/mutual-rec " ++ case al_truthy(O2) of
            true -> "-O2";
            false -> "-O1"
        end ++ " got " ++ Got);
                false -> xat_sec_d2_pure_rej_loop(Dm, Comp, Td, xat_sec_d2_pure_rej_src(), O2)
            end
        end
    ).

%% Verify unbound variables and D1 string tag errors inside `xa-jit-sandbox` return clean error vectors.
% !caps: (!fs !exec)
xat_sec_d2_sandbox(Comp, Td) ->
    Lp = xat_put_file(
        Td,
        "sec_sbx.aln",
        "(def p1 () !jit (xa-jit-sandbox '((def f (x) (string-length undefined-zzz))) \"f\" (list 9) \"none\" 1048576 100000))\n(def p2 () !jit (xa-jit-sandbox '((def h (x) (car (cdr (list 0 x)))) (def f (x) (string-length (h 1000)))) \"f\" (list 9) \"none\" 1048576 100000))\n(def p3 () !jit (xa-jit-sandbox '((def h (x) (car (cdr (list 0 x)))) (def f (x) (cat \"\" (h 'some-symbol-name)))) \"f\" (list 9) \"none\" 1048576 100000))\n"
    ),
    xat_checks(
        a__ok(
            Comp("--jit-aln", Lp, "--call", "p1"),
            ("Unbound variable: undefined-zzz")(),
            "SecD2 sandbox unbound"
        ),
        a__ok(
            Comp("--jit-aln", Lp, "--call", "p2"),
            ("Expected string")(),
            "SecD1 sandbox string-length(fixnum)"
        ),
        a__ok(Comp("--jit-aln", Lp, "--call", "p3"), ("Expected string")(), "SecD1 sandbox cat(symbol)")
    ).

%% Verify cross-module XAO linking accepts valid cross-unit calls and rejects undefined variables.
% !caps: (!io !fs !exec)
xat_sec_d2_xao(Linker, Comp, Td) ->
    case ((Linker =:= nil orelse Linker =:= []) orelse
        (Linker =:= "") orelse
        al_null(xat_stat_exists(Linker))) of
        true -> nil;
        false ->
            Xa = xat_put_file(Td, "sec_xa.aln", "(defun counter () 5)\n"),
            Xb = xat_put_file(Td, "sec_xb.aln", "(defun xa-cli-main () (counter))\n"),
            Xm = xat_path_join(Td, "sec_xao.manifest"),
            Xc = xat_path_join(Td, "sec_xao_cache"),
            Xe = xat_path_join(Td, "sec_xao_elf"),
            write_file(Xm, (Xa ++ "\n" ++ Xb ++ "\n")),
            OkRes = sys_exec([Linker, "--manifest", Xm, "--out-elf", Xe, "--compiler", Comp, "--cache-dir", Xc], ""),
            case (not (al_car(OkRes) =:= 0)) of
                true -> ("SecD2 xao cross-module link failed: " ++ xat_trunc((al_car(al_cdr(OkRes)) ++ al_nth(2, OkRes)), 200));
                false ->
                    Run = sys_exec([Xe], ""),
                    case (not (al_car(Run) =:= 5)) of
                        true -> ("SecD2 xao cross-module read expected rc=5 got " ++ al_str(al_car(Run)));
                        false ->
                            write_file(Xb, "(defun xa-cli-main () zzz-nowhere)\n"),
                            xat_expect_fail_tokens(
                                [
                                    Linker,
                                    "--manifest",
                                    Xm,
                                    "--out-elf",
                                    xat_path_join(Td, "sec_xao_elf2"),
                                    "--compiler",
                                    Comp,
                                    "--cache-dir",
                                    xat_path_join(Td, "sec_xao_cache2")
                                ],
                                ["Unbound variable", "zzz-nowhere"],
                                "SecD2 xao undefined var rejected"
                            )
                    end
            end
    end.

%% D3 -- -O2 slice bounds parity
%% Return 20 slice bounds, trapping, and valid-slice parity cases comparing -O1 and -O2.
xat_sec_d3_cases() ->
    [
        ["neg-start", "(slice-to-string (slice \"abcdef\" (hide -2) (hide 5)))", "Index out of bounds"],
        [
            "neg-start-far",
            "(slice-to-string (slice \"abcdef\" (hide -100) (hide 3)))",
            "Index out of bounds"
        ],
        ["end-past-len", "(slice-to-string (slice \"abcdef\" (hide 2) (hide 100)))", "Index out of bounds"],
        ["reversed", "(slice-to-string (slice \"abcdef\" (hide 4) (hide 2)))", "Index out of bounds"],
        ["str-form", "(str (slice \"abcdef\" (hide -1) (hide 2)))", "Index out of bounds"],
        ["sym-form", "(sym (slice \"abcdef\" (hide 5) (hide 2)))", "Index out of bounds"],
        ["get-form", "(get (map) (slice \"abcdef\" (hide -1) (hide 2)))", "Index out of bounds"],
        ["slice-eq-form", "(slice-eq (slice \"abcdef\" (hide 3) (hide 1)) \"ab\")", "Index out of bounds"],
        ["unused-sink", "(let* ((sl (slice \"abcdef\" (hide 4) (hide 2)))) 7)", "Index out of bounds"],
        [
            "untaken-branch",
            "(let ((sl (slice \"abcdef\" (hide -1) (hide 2)))) (if (hide nil) (slice-to-string sl) 0))",
            "Index out of bounds"
        ],
        [
            "sink-bad-then-print",
            "(let* ((sl (slice \"abcdef\" (hide 1) (hide 9)))) (progn (print \"SIDE-EFFECT\") (slice-to-string sl)))",
            "Index out of bounds"
        ],
        [
            "slice-of-slice-oob",
            "(slice-to-string (slice (slice \"abcdef\" 1 5) (hide 2) (hide 9)))",
            "Index out of bounds"
        ],
        ["non-string-src", "(slice-to-string (slice (hide 5) 0 1))", "Expected string"],
        ["valid-str", "(str (slice \"abcdef\" (hide 1) (hide 4)))", "bcd"],
        ["valid-sym", "(sym (slice \"abcdef\" (hide 1) (hide 3)))", "bc"],
        ["valid-empty", "(slice-to-string (slice \"abcdef\" (hide 3) (hide 3)))", "\"\""],
        ["valid-slice-of-slice", "(slice-to-string (slice (slice \"abcdef\" 1 5) (hide 1) (hide 3)))", "cd"],
        [
            "valid-sink",
            "(let* ((sl (slice \"abcdef\" (hide 1) (hide 4)))) (list (slice-to-string sl) (slice-eq sl \"bcd\")))",
            "bcd"
        ],
        ["rebind-after-slice", "(f-ig (hide \"hello world\") (hide 1))", "ello"],
        ["sibling-fx-trap", "(xa-try (lambda () (f-sib \"hello\" (hide \"x\") 3)))", "Index out of bounds"]
    ].

%% Return helper defs testing index rebinding after `slice` and sibling `fx+` traps.
xat_sec_d3_extra_defs() ->
    ("(def f-ig (s i) (let ((sl (slice s i 5))) (let ((i 9)) (list i (str sl)))))\n" ++ "(def f-sib (s i j) (let ((sl (slice s i j)) (k (fx+ i 1))) (cons k (str sl))))\n").

%% Run every case in a parity suite on -O1, -O2, and -O2 GC64K and assert exact rc/stdout/stderr identity.
% !caps: !exec
xat_sec_d3_cmp(B1, B2, Cases, Idx) ->
    case (Cases =:= nil orelse Cases =:= []) of
        true -> nil;
        false ->
            C = al_car(Cases),
            Fn = ("s" ++ al_str(Idx)),
            R1 = xat_sec_run1(B1, Fn, nil),
            R2 = xat_sec_run1(B2, Fn, nil),
            R2g = xat_sec_run1(B2, Fn, true),
            case (not (R1 =:= R2)) of
                true -> ("SecD3 -O1 != -O2 for " ++ al_car(C) ++ ": O1=" ++ xat_trunc(R1, 120) ++ " O2=" ++ xat_trunc(R2, 120));
                false -> case (not (R1 =:= R2g)) of
                    true -> ("SecD3 -O1 != -O2 GC64K for " ++ al_car(C) ++ ": O1=" ++ xat_trunc(R1, 120) ++ " O2g=" ++ xat_trunc(R2g, 120));
                    false -> case (not al_truthy(xat_contains(R1, al_nth(2, C)))) of
                        true -> ("SecD3 " ++ al_car(C) ++ " missing '" ++ al_nth(2, C) ++ "' in " ++ xat_trunc(R1, 120));
                        false -> case (al_truthy(xat_contains(al_car(C), "then-print")) andalso
                            al_truthy(xat_contains(R1, "SIDE-EFFECT"))) of
                            true -> ("SecD3 slice bounds error must precede later side effects: " ++ xat_trunc(R1, 120));
                            false -> xat_sec_d3_cmp(B1, B2, al_cdr(Cases), al_wrap((Idx + 1)))
                        end
                    end
                end
            end
    end.

%% Compile a parity case list at -O1 and -O2 with explicit capabilities and run differential comparison.
% !caps: (!fs !net !exec)
xat_sec_par_caps(Dm, Comp, Td, Tag, Prefix, ForceCaps, Cases) ->
    Src = (Prefix ++ xat_sec_fn_defs_caps(Cases, 0, ForceCaps, nil) ++ "\n"),
    xat_bind_err(
        e1(b1),
        xat_sec_compile(Dm, Comp, Td, (Tag ++ "o1"), Src, nil),
        begin
            {values, E2, B2} = xat_sec_compile(Dm, Comp, Td, (Tag ++ "o2"), Src, true),
            case (not (E2 =:= nil orelse E2 =:= [])) of
                true ->
                    xat_safe_unlink(b1),
                    E2;
                false ->
                    R = xat_sec_d3_cmp(b1, B2, Cases, 0),
                    xat_safe_unlink(b1),
                    xat_safe_unlink(B2),
                    R
            end
        end
    ).

%% Compile a parity case list at -O1 and -O2 with inferred capabilities and run differential comparison.
% !caps: (!fs !net !exec)
xat_sec_par(Dm, Comp, Td, Tag, Prefix, Cases) ->
    xat_sec_par_caps(Dm, Comp, Td, Tag, Prefix, "", Cases).

%% Run the D3 slice-bounds -O1/-O2/GC64K differential suite.
% !caps: (!fs !net !exec)
xat_sec_d3(Dm, Comp, Td) ->
    xat_sec_par(Dm, Comp, Td, "d3", (xat_sec_hide() ++ xat_sec_d3_extra_defs()), xat_sec_d3_cases()).

%% -O1 == -O2 for sunk slices with plain lexical atoms (the let-sink / __xa_slice_chk path), shadowed
%% slice consumers, trapping siblings, and non-foldable traps the optimizer must not delete/move.
%% Return helpers exercising let-sunk slices (`__xa_slice_chk`), inner rebindings, and shadowed slice consumers.
xat_sec_sink_defs() ->
    ("(def sk1 (s i j) (let ((v (slice s i j))) (slice-to-string v)))\n" ++ "(def sk2 (s i j) (let ((v (slice s i j))) (str v)))\n" ++ "(def sk3 (s i j) (let ((v (slice s i j))) (slice-to-symbol v)))\n" ++ "(def sk4 (s i j) (let* ((v (slice s i j)) (w (car i))) (slice-to-string v)))\n" ++ "(def sk5 (s i j) (let ((v (slice s i j)) (w (car i))) (slice-to-string v)))\n" ++ "(def sk6 (s i j) !io (let ((v (slice s i j))) (progn (print \"SIDE-EFFECT\") (slice-to-string v))))\n" ++ "(def sk7 (s i j) (let ((v (slice s i j))) 7))\n" ++ "(def sk8 (s i j) (let ((v (slice s i j))) (if (< i 0) 0 (slice-to-string v))))\n" ++ "(def sk9 (s i j) (let ((v (slice s i j))) (let ((i 5)) (slice-to-string v))))\n" ++ "(def ska (s i j) (let ((v (slice s i j))) (let* ((i 5) (j 6)) (slice-to-string v))))\n" ++ "(def skb (s i j) (let ((v (slice s i j))) (let ((str (lambda (y) 77))) (str v))))\n" ++ "(def skc (s i j) (let ((v (slice s i j))) (list (slice-to-string v) (slice-eq v \"bcd\"))))\n" ++ "(def skd (s i j) (let ((slice-to-string (lambda (y) 78))) (slice-to-string (slice s i j))))\n" ++ "(def ske (s i j) (let ((v (slice s i j))) (let ((v \"other\")) (slice-to-string v))))\n").

%% Return 21 parity cases for let-sunk slices ensuring -O2 preserves bounds errors, evaluation order, and shadowing.
xat_sec_sink_cases() ->
    [
        ["sk1-ok", "(sk1 \"abcdef\" 1 4)", "bcd"],
        ["sk1-reversed", "(sk1 \"abcdef\" 3 1)", "Index out of bounds"],
        ["sk1-neg", "(sk1 \"abcdef\" -1 3)", "Index out of bounds"],
        ["sk1-past-len", "(sk1 \"abcdef\" 1 100)", "Index out of bounds"],
        ["sk1-nonfix", "(sk1 \"abcdef\" \"x\" 3)", "Index out of bounds"],
        ["sk1-nonstr", "(sk1 5 1 3)", "Expected string"],
        ["sk2-reversed", "(sk2 \"abcdef\" 3 1)", "Index out of bounds"],
        ["sk3-ok", "(sk3 \"abcdef\" 1 3)", "bc"],
        ["sk3-past-len", "(sk3 \"abcdef\" 1 100)", "Index out of bounds"],
        ["sk4-letstar-trap", "(sk4 \"abcdef\" 3 1)", "Index out of bounds"],
        ["sk5-let-sibling-trap", "(sk5 \"abcdef\" 3 1)", "Index out of bounds"],
        ["sk6-bad-then-print", "(sk6 \"abcdef\" 3 1)", "Index out of bounds"],
        ["sk7-unused", "(sk7 \"abcdef\" 3 1)", "Index out of bounds"],
        ["sk8-branch", "(sk8 \"abcdef\" 3 1)", "Index out of bounds"],
        ["sk9-inner-rebind", "(sk9 \"abcdef\" 1 4)", "bcd"],
        ["ska-letstar-rebind", "(ska \"abcdef\" 1 4)", "bcd"],
        ["skb-shadow-str", "(skb \"abcdef\" 1 4)", "77"],
        ["skc-two-uses", "(skc \"abcdef\" 1 4)", "bcd"],
        ["skd-shadow-consumer", "(skd \"abcdef\" 1 4)", "78"],
        ["ske-inner-v", "(ske \"abcdef\" 1 4)", "Expected slice"],
        ["ske-outer-oob", "(ske \"abcdef\" 3 1)", "Index out of bounds"]
    ].

%% the optimizer must keep trapping expressions and effect order in unused/folded positions.
%% Return helpers with trapping expressions in unused bindings, `(fx* ... 0)`, `(car (cons ...))`, and ordered I/O.
xat_sec_gread_defs() ->
    ("(def gr2 () (let ((x (car (hide 1)))) 1))\n" ++ "(def gr3 () (let ((x (car (hide 1))) (y 2)) y))\n" ++ "(def gr6 () (let* ((x (car (hide 1)))) 3))\n" ++ "(def gr5 () (let ((x (cons (car (hide 1)) nil))) 10))\n" ++ "(def gr10 () (fx* (car (hide 1)) 0))\n" ++ "(def gr11 () (car (cons 1 (car (hide 1)))))\n" ++ "(def grcp () !io (let ((x (progn (print \"G1\") 5))) (let ((_ (print \"G2\"))) x)))\n").

%% Return 7 cases ensuring -O2 never drops traps or reorders side effects.
xat_sec_gread_cases() ->
    [
        ["dead-let", "(gr2)", "Expected pair"],
        ["dead-let-sibling", "(gr3)", "Expected pair"],
        ["dead-letstar", "(gr6)", "Expected pair"],
        ["dead-let-cons", "(gr5)", "Expected pair"],
        ["fx-times-zero", "(gr10)", "Expected pair"],
        ["car-cons", "(gr11)", "Expected pair"],
        ["let-order-io", "(grcp)", "out=G1\nG2\n5 "]
    ].

%% else/otherwise are catch-all keywords only while unbound as local/parameter/function
%% Return helpers shadowing `else` and `otherwise` as parameters or `let` bindings.
xat_sec_else_defs() ->
    ("(def c3 (else) (cond (else 1) (t 2)))\n" ++ "(def l1 () (let ((else nil)) (cond (else 1) (t 2))))\n" ++ "(def l2 () (let ((otherwise nil)) (cond (otherwise 1) (t 2))))\n").

%% Return 6 cases verifying `else`/`otherwise` act as `cond` catch-alls only when lexically unbound.
xat_sec_else_cases() ->
    [
        ["catchall-else", "(cond ((= 1 2) 9) (else 1) (t 2))", "out=1 "],
        ["catchall-otherwise", "(cond ((= 1 2) 9) (otherwise 1) (t 2))", "out=1 "],
        ["let-else-nil", "(l1)", "out=2 "],
        ["let-otherwise-nil", "(l2)", "out=2 "],
        ["param-else-nil", "(c3 nil)", "out=2 "],
        ["param-else-true", "(c3 5)", "out=1 "]
    ].

%% Run the sunk-slice, trap/effect-preservation, and `cond` `else`/`otherwise` -O1/-O2 parity suites.
% !caps: (!fs !net !exec)
xat_sec_par_extra(Dm, Comp, Td) ->
    case xat_sec_par(Dm, Comp, Td, "sk", (xat_sec_hide() ++ xat_sec_sink_defs()), xat_sec_sink_cases()) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xat_sec_par_caps(
                Dm,
                Comp,
                Td,
                "gr",
                (xat_sec_hide() ++ xat_sec_gread_defs()),
                " !io",
                xat_sec_gread_cases()
            ) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    xat_sec_par(Dm, Comp, Td, "el", xat_sec_else_defs(), xat_sec_else_cases())
            end
    end.

%% user-defined slice / consumer functions must not be rewritten away at -O2
% !caps: (!fs !net !exec)
xat_sec_slice_user_fn(Dm, Comp, Td) ->
    xat_sec_par(
        Dm,
        Comp,
        Td,
        "usl",
        ("(def slice (a b c) (cat \"U\" a))\n" ++ "(def f1 (s) (str (slice s 1 2)))\n" ++ "(def f2 (s) (let ((v (slice s 1 2))) (str v)))\n"),
        [["user-slice", "(f1 \"hello\")", "Uhello"], ["user-slice-sink", "(f2 \"hello\")", "Uhello"]]
    ).

%% Direct calls are arity-checked at compile time (missing args used to be read from leftover registers)
%% Return 25 compile-time direct-call arity mismatch cases (builtins, user defs, structs, ADTs, lambdas, top-level).
xat_sec_ar_cases() ->
    [
        [
            "vec-set",
            "(def p () (vec-set (vec 1 2 3) 0))",
            "Arity mismatch: vec-set expects 3 arguments, got 2"
        ],
        ["cons", "(def p () (cons 1))", "Arity mismatch: cons expects 2 arguments, got 1"],
        ["cons-many", "(def p () (cons 1 2 3))", "Arity mismatch: cons expects 2 arguments, got 3"],
        ["map-put", "(def p () (map-put (map) 1))", "Arity mismatch: map-put expects 3 arguments, got 2"],
        [
            "string-ref",
            "(def p () (string-ref \"abc\"))",
            "Arity mismatch: string-ref expects 2 arguments, got 1"
        ],
        [
            "i64-vec-set",
            "(def p () (i64-vec-set (i64-vec-make 2 0) 0))",
            "Arity mismatch: i64-vec-set expects 3 arguments, got 2"
        ],
        ["sha256", "(def p () (sha256))", "Arity mismatch: sha256 expects 1 argument, got 0"],
        [
            "hmac-few",
            "(def p () (hmac-sha256 \"k\"))",
            "Arity mismatch: hmac-sha256 expects 2 arguments, got 1"
        ],
        [
            "hmac-many",
            "(def p () (hmac-sha256 \"k\" \"m\" \"x\"))",
            "Arity mismatch: hmac-sha256 expects 2 arguments, got 3"
        ],
        [
            "string-length",
            "(def p () (string-length))",
            "Arity mismatch: string-length expects 1 argument, got 0"
        ],
        ["car", "(def p () (car))", "Arity mismatch: car expects 1 argument, got 0"],
        ["fx-many", "(def p () (fx- 1 2 3))", "Arity mismatch: fx- expects 1 to 2 arguments, got 3"],
        [
            "apply-1",
            "(def p () (apply (lambda () 1)))",
            "Arity mismatch: apply expects at least 2 arguments, got 1"
        ],
        ["minus-0", "(def p () (-))", "Arity mismatch: - expects at least 1 argument, got 0"],
        [
            "user-few",
            "(def f (a b) (list a b))\n(def p () (f 1))",
            "Arity mismatch: f expects 2 arguments, got 1"
        ],
        [
            "user-many",
            "(def f (a b) (list a b))\n(def p () (f 1 2 3))",
            "Arity mismatch: f expects 2 arguments, got 3"
        ],
        [
            "user-dead-branch",
            "(def f (a b) a)\n(def p () (if nil (f 1) 2))",
            "Arity mismatch: f expects 2 arguments, got 1"
        ],
        ["user-inlinable", "(def f (a) a)\n(def p () (f))", "Arity mismatch: f expects 1 argument, got 0"],
        [
            "user-local-def",
            "(def- f (a b) a)\n(def p () (f 1))",
            "Arity mismatch: f expects 2 arguments, got 1"
        ],
        [
            "struct-ctor",
            "(struct pt (x i64) (y i64))\n(def p () (make-pt 1))",
            "Arity mismatch: make-pt expects 2 arguments, got 1"
        ],
        [
            "struct-accessor",
            "(struct pt (x i64) (y i64))\n(def p () (pt-x))",
            "Arity mismatch: pt-x expects 1 argument, got 0"
        ],
        [
            "adt-ctor",
            "(data Shape (Circle (r i64)) (Rect (w i64) (h i64)))\n(def p () (Rect 1))",
            "Arity mismatch: rect expects 2 arguments, got 1"
        ],
        [
            "adt-accessor",
            "(data Shape (Circle (r i64)) (Rect (w i64) (h i64)))\n(def p () (rect-w))",
            "Arity mismatch: rect-w expects 1 argument, got 0"
        ],
        [
            "lambda-body",
            "(def p () (lambda (x) (cons x)))",
            "Arity mismatch: cons expects 2 arguments, got 1"
        ],
        ["top-level", "(print (cons 1))\n(def p () 1)", "Arity mismatch: cons expects 2 arguments, got 1"]
    ].

%% Verify every compile-time arity case fails at both -O1 and -O2 with the exact expected `Arity mismatch` message.
% !caps: (!fs !net !exec)
xat_sec_ar_loop(Dm, Comp, Td, Cases, Idx) ->
    case (Cases =:= nil orelse Cases =:= []) of
        true -> nil;
        false ->
            C = al_car(Cases),
            Lp = xat_put_file(Td, ("sec_ar" ++ al_str(Idx) ++ ".aln"), al_nth(1, C)),
            Bp = xat_path_join(Td, ("sec_ar" ++ al_str(Idx) ++ "_elf")),
            case xat_first_err(
                [
                    xat_dm_expect_fail_tokens(Dm, Comp, Lp, Bp, nil, [al_nth(2, C)], ("SecArity -O1 " ++ al_car(C))),
                    xat_dm_expect_fail_tokens(Dm, Comp, Lp, Bp, true, [al_nth(2, C)], ("SecArity -O2 " ++ al_car(C)))
                ]
            ) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xat_sec_ar_loop(Dm, Comp, Td, al_cdr(Cases), al_wrap((Idx + 1)))
            end
    end.

%% valid variadic / optional-looking calls keep working at -O1 and -O2
% !caps: (!fs !net !exec)
xat_sec_ar_ok(Dm, Comp, Td) ->
    xat_sec_par(
        Dm,
        Comp,
        Td,
        "arok",
        "(def f (a b) (list a b))\n",
        [
            [
                "variadics",
                "(list (+) (*) (- 5) (- 10 1 2) (list) (vec) (cat) (string-append \"a\" \"b\" \"c\") (append) (fx- 5) (fx- 5 1))",
                "(0 1 -5 7 nil #() \"\" \"abc\" nil -5 4)"
            ],
            ["user-exact", "(f 1 2)", "(1 2)"],
            ["closure-arity-runtime", "(xa-try (lambda () (funcall f 1)))", "Arity mismatch"]
        ]
    ).

%% sandbox / JIT: compile-time arity errors come back as #(err ...) with the host alive
% !caps: (!fs !exec)
xat_sec_ar_sandbox(Comp, Td) ->
    Lp = xat_put_file(
        Td,
        "sec_ar_sbx.aln",
        "(def p1 () !jit (xa-jit-sandbox '((def f (x) (cons 1))) \"f\" (list 9) \"none\" 1048576 100000))\n(def p2 () !jit (xa-jit-sandbox '((def g (a b) (list a b)) (def f (x) (g 1))) \"f\" (list 9) \"none\" 1048576 100000))\n(def p3 () !jit (xa-jit-sandbox '((def f (x y) (list x y))) \"f\" (list 9) \"none\" 1048576 100000))\n"
    ),
    xat_checks(
        a__ok(
            Comp("--jit-aln", Lp, "--call", "p1"),
            ("Arity mismatch: cons expects 2 arguments, got 1")(),
            "SecArity sandbox builtin"
        ),
        a__ok(
            Comp("--jit-aln", Lp, "--call", "p2"),
            ("Arity mismatch: g expects 2 arguments, got 1")(),
            "SecArity sandbox user fn"
        ),
        a__ok(Comp("--jit-aln", Lp, "--call", "p3"), ("Arity mismatch")(), "SecArity sandbox entry arity")
    ).

%% multi-module .xao: cross-module calls are checked against the exporting module's signature
% !caps: (!io !fs !exec)
xat_sec_ar_xao(Linker, Comp, Td) ->
    case ((Linker =:= nil orelse Linker =:= []) orelse
        (Linker =:= "") orelse
        al_null(xat_stat_exists(Linker))) of
        true -> nil;
        false ->
            Xa = xat_put_file(Td, "sec_axa.aln", "(defun fa (a b) (list a b))\n"),
            Xb = xat_put_file(Td, "sec_axb.aln", "(defun xa-cli-main () (length (fa 1)))\n"),
            Xm = xat_path_join(Td, "sec_ax.manifest"),
            Xc = xat_path_join(Td, "sec_ax_cache"),
            write_file(Xm, (Xa ++ "\n" ++ Xb ++ "\n")),
            case xat_expect_fail_tokens(
                [
                    Linker,
                    "--manifest",
                    Xm,
                    "--out-elf",
                    xat_path_join(Td, "sec_ax_elf"),
                    "--compiler",
                    Comp,
                    "--cache-dir",
                    Xc
                ],
                ["Arity mismatch: fa expects 2 arguments, got 1"],
                "SecArity xao too few"
            ) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    begin
                        write_file(Xb, "(defun xa-cli-main () (length (fa 1 2 3)))\n"),
                        case xat_expect_fail_tokens(
                            [
                                Linker,
                                "--manifest",
                                Xm,
                                "--out-elf",
                                xat_path_join(Td, "sec_ax_elf"),
                                "--compiler",
                                Comp,
                                "--cache-dir",
                                Xc
                            ],
                            ["Arity mismatch: fa expects 2 arguments, got 3"],
                            "SecArity xao too many"
                        ) of
                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                            _ ->
                                begin
                                    write_file(Xa, "(defun fa (a b c) (list a b c))\n"),
                                    write_file(Xb, "(defun xa-cli-main () (length (fa 1 2)))\n"),
                                    xat_expect_fail_tokens(
                                        [
                                            Linker,
                                            "--manifest",
                                            Xm,
                                            "--out-elf",
                                            xat_path_join(Td, "sec_ax_elf"),
                                            "--compiler",
                                            Comp,
                                            "--cache-dir",
                                            Xc
                                        ],
                                        ["Arity mismatch: fa expects 3 arguments, got 2"],
                                        "SecArity xao sig change invalidates cache"
                                    )
                                end
                        end
                    end
            end
    end.

%% Authenticated XAO cache: a cached object swapped in from another key's cache (content swap, with or without a
%% tag), a symlinked entry, and a tampered plan must never be linked; the build recompiles from trusted source.
%% Invoke `alien-link` with an explicit `ALIEN_XAO_KEY_FILE` for authenticated XAO cache tests.
% !caps: !exec
xat_sec_ax_build(Linker, Comp, Td, Kf, Man, Cache, Elf) ->
    sys_exec(
        [
            "/usr/bin/env",
            ("ALIEN_XAO_KEY_FILE=" ++ Kf),
            Linker,
            "--manifest",
            Man,
            "--out-elf",
            Elf,
            "--compiler",
            Comp,
            "--cache-dir",
            Cache,
            "--workers",
            "2"
        ],
        ""
    ).

%% Build with `xat-sec-ax-build`, run the linked binary, and assert its exit code matches trusted source (no cache poisoning).
% !caps: !exec
xat_sec_ax_run(Linker, Comp, Td, Kf, Man, Cache, Elf, Want, Label) ->
    R = xat_sec_ax_build(Linker, Comp, Td, Kf, Man, Cache, Elf),
    case (not (al_car(R) =:= 0)) of
        true -> (Label ++ " build failed: " ++ xat_trunc((al_car(al_cdr(R)) ++ al_nth(2, R)), 200));
        false ->
            Run = sys_exec([Elf], ""),
            case (al_car(Run) =:= Want) of
                true -> nil;
                false -> (Label ++ " expected rc=" ++ al_str(Want) ++ " got " ++ al_str(al_car(Run)) ++ " (poisoned cache object was linked)")
            end
    end.

%% Oracle for "is this host's primary group private": runs the PRODUCTION pgsafe text (extracted from the linker
%% source) against the real host. Returns "yes", "no" or "unknown" (source not found). Decision logic itself
%% is covered by fixtures in xat-sec-pg-fixtures, so this is not the only check of the logic.
% !caps: !exec
xat_private_group_p(Linker, Td) ->
    Dir = (Td ++ "/pgoracle"),
    Mk = sys_exec(["/bin/mkdir", "-m", "0700", "--", Dir], ""),
    R = sys_exec(
        [
            "/bin/sh",
            "-c",
            string_join(
                [
                    "set -eu; export PATH=/usr/bin:/bin",
                    "lkb=$1; d=$(mktemp -d -- \"$2/o.XXXXXX\") || { echo unknown; exit 0; }",
                    "lk=$(dirname -- \"$lkb\")/../tools/xao_linker/xa_xao_objects.aln",
                    "[ -f \"$lk\" ] || { echo unknown; exit 0; }",
                    "ext() { sed -n \"s/^ *\\\"\\($2() .*\\)\\\"\\$/\\1/p\" \"$1\" | sed 's/\\\\\\([\"\\\\]\\)/\\1/g'; }",
                    "ext \"$lk\" pgdecide > \"$d/odec\"; ext \"$lk\" pgsafe > \"$d/osafe\"",
                    "[ -s \"$d/odec\" ] && [ -s \"$d/osafe\" ] || { echo unknown; exit 0; }",
                    "me=$(id -u); mkdir -m 775 \"$d/odir\"",
                    "if ( . \"$d/odec\"; . \"$d/osafe\"; pgsafe \"$d/odir\" 775 ) 2>/dev/null; then echo yes; else echo no; fi"
                ],
                "\n"
            ),
            "_",
            Linker,
            Dir
        ],
        ""
    ),
    case (al_car(R) =:= 0) of
        true -> xat_trim(al_car(al_cdr(R)));
        false -> "unknown"
    end.

%% Verify XAO cache/output ancestor-directory permission checks against the host's primary-group privacy oracle.
% !caps: (!io !fs !exec)
xat_check_xao_ancestors(Linker, Comp, Td, Key, Manifest, Cache, Root) ->
    xat_check_xao_ancestors_shared(
        Linker,
        Comp,
        Td,
        Key,
        Manifest,
        Cache,
        Root,
        xat_private_group_p(Linker, Td)
    ).

%% Assert XAO accepts 0770 ancestors only when the primary group is private and rejects them when shared.
% !caps: (!io !fs !exec)
xat_check_xao_ancestors_shared(Linker, Comp, Td, Key, Manifest, Cache, Root, Private) ->
    Shared = xat_path_join(Root, "shared"),
    Setup = sys_exec(["/bin/mkdir", "-m", "0770", "--", Shared], ""),
    BadCache = xat_sec_ax_build(
        Linker,
        Comp,
        Td,
        Key,
        Manifest,
        xat_path_join(Shared, "cache"),
        xat_path_join(Root, "elf")
    ),
    BadOut = xat_sec_ax_build(Linker, Comp, Td, Key, Manifest, Cache, xat_path_join(Shared, "elf")),
    case (not (al_car(Setup) =:= 0)) of
        true -> "XAO test could not create shared primary-group directory";
        false -> case (Private =:= "unknown") of
            true -> xat_skip(
                "tools/xao_linker/xa_xao_objects.aln source",
                "XAO group-writable ancestor accept/reject expectation",
                Td
            ),
            nil;
            false -> case (Private =:= "yes") of
                true -> case (not (al_car(BadCache) =:= 0)) of
                    true -> ("XAO rejected a cache under a private-group-writable ancestor: " ++ xat_trunc((al_car(al_cdr(BadCache)) ++ al_nth(2, BadCache)), 200));
                    false -> case (not (al_car(BadOut) =:= 0)) of
                        true -> ("XAO rejected staging under a private-group-writable ancestor: " ++ xat_trunc((al_car(al_cdr(BadOut)) ++ al_nth(2, BadOut)), 200));
                        false -> nil
                    end
                end;
                false -> case (al_car(BadCache) =:= 0) of
                    true -> "XAO accepted a cache under a group-writable ancestor";
                    false -> case (al_car(BadOut) =:= 0) of
                        true -> "XAO accepted executable staging under a group-writable ancestor";
                        false -> nil
                    end
                end
            end
        end
    end.

%% Verify `alien-link` refuses `--out-elf` aliasing the compiler, manifest, or any source input (direct or hardlinked) without clobbering them.
% !caps: !exec
xat_check_xao_output_input_aliases(Linker, Comp, Key, Root) ->
    xat_expect_ok_exact(
        [
            "/bin/sh",
            "-c",
            string_join(
                [
                    "set -eu; umask 077; mkdir \"$1\"; linker=$(realpath -- \"$2\"); cp -- \"$3\" \"$1/compiler\"",
                    "export ALIEN_XAO_KEY_FILE=$4; cd \"$1\"",
                    "printf '%s\\n' '(def xa-cli-main () 7)' > input.aln",
                    "i=0; while [ \"$i\" -lt 19 ]; do p=\"unit $i.aln\"; : > \"$p\"; printf '%s\\n' \"$p\" >> manifest; i=$((i+1)); done",
                    "printf '%s\\n' input.aln >> manifest",
                    "for input in compiler manifest input.aln; do cp -- \"$input\" \"$input.expected\"; done",
                    "for input in compiler manifest input.aln; do",
                    "  ln -- \"$input\" \"$input.link\"",
                    "  for output in \"$input\" \"$input.link\"; do",
                    "    if \"$linker\" --manifest manifest --compiler ./compiler --out-elf \"$output\" > result 2>&1; then",
                    "      printf 'XAO linker accepted aliased output %s\\n' \"$output\" >&2; exit 1",
                    "    fi",
                    "    grep -F 'XAO output aliases a build input' result > /dev/null || { cat result >&2; exit 1; }",
                    "  done",
                    "  test \"$input\" -ef \"$input.link\"; cmp -- \"$input\" \"$input.expected\"",
                    "done; echo ok"
                ],
                "\n"
            ),
            "_",
            xat_path_join(Root, "output-aliases"),
            Linker,
            Comp,
            Key
        ],
        "ok",
        "XAO linker preserves compiler, manifest, and source for aliased outputs"
    ).

%% Verify `alien-link` retries batched alias checks under tight `ARG_MAX` (128 KiB stack) and cleans up temp files on failure.
% !caps: !exec
xat_check_xao_alias_exec_budget(Linker, Comp, Key, Root) ->
    xat_expect_ok_exact(
        [
            "/bin/sh",
            "-c",
            string_join(
                [
                    "set -eu; umask 077; mkdir \"$1\"; linker=$(realpath -- \"$2\"); compiler=$(realpath -- \"$3\"); key=$4; cd \"$1\"",
                    "component=$(printf '%0216d' 0); long=.; i=0",
                    "while [ \"$i\" -lt 18 ]; do long=$long/$component; i=$((i+1)); done",
                    "mkdir -p -- \"$long\"; long=$long/'unit long.aln'; : > \"$long\"",
                    "i=0; while [ \"$i\" -lt 16 ]; do printf '%s\\n' \"$long\"; i=$((i+1)); done > manifest",
                    "printf '%s\\n' input.aln >> manifest; printf '%s\\n' '(def xa-cli-main () 7)' > input.aln; ln input.aln existing",
                    "check() {",
                    "  if /usr/bin/env -i PATH=/usr/bin:/bin ALIEN_XAO_KEY_FILE=\"$key\" /bin/sh -c 'ulimit -s 512; pad=$(printf \"%0*d\" \"$3\" 0); export pad; exec \"$1\" --manifest manifest --compiler \"$2\" --out-elf existing --cache-dir cache' _ \"$linker\" \"$compiler\" \"$1\" > result 2>&1; then",
                    "    printf '%s\\n' 'XAO linker accepted aliased output' >&2; exit 1",
                    "  fi",
                    "  grep -F \"$2\" result > /dev/null || { cat result >&2; exit 1; }",
                    "  [ -z \"$(find . -maxdepth 1 -name '.alien-xao.*' -print -quit)\" ]; test input.aln -ef existing",
                    "}",
                    "check 100000 'XAO output aliases a build input: input.aln'",
                    "check 127200 'Cannot check XAO output against build inputs'",
                    "echo ok"
                ],
                "\n"
            ),
            "_",
            xat_path_join(Root, "alias-exec-budget"),
            Linker,
            Comp,
            Key
        ],
        "ok",
        "XAO linker retries batched alias checks and cleans up a failed single-path check"
    ).

%% Run authenticated XAO cache regression tests: foreign object/MAC swap, missing MAC, tampered plan/runtime/sigs, and symlinked cache entries.
% !caps: (!io !fs !exec)
xat_sec_xao_auth(Linker, Comp, Td) ->
    case ((Linker =:= nil orelse Linker =:= []) orelse
        (Linker =:= "") orelse
        al_null(xat_stat_exists(Linker))) of
        true -> nil;
        false ->
            Root = xat_path_join(Td, "sec_pz"),
            Kd = xat_path_join(Root, "keys"),
            K1 = xat_path_join(Kd, "k1"),
            K2 = xat_path_join(Kd, "k2"),
            Pa = xat_path_join(Root, "a"),
            Pb = xat_path_join(Root, "b"),
            Ca = xat_path_join(Root, "cache_a"),
            Cb = xat_path_join(Root, "cache_b"),
            Ma = xat_path_join(Pa, "m"),
            Mb = xat_path_join(Pb, "m"),
            Mk = sys_exec(
                [
                    "/bin/sh",
                    "-c",
                    "set -e; umask 077; mkdir -p -m 700 \"$1/keys\" \"$1/a\" \"$1/b\"; chmod 700 \"$1/keys\"",
                    "_",
                    Root
                ],
                ""
            ),
            Sa = xat_put_file(Pa, "sec_pz.aln", "(defun xa-cli-main () 7)\n"),
            Sb = xat_put_file(Pb, "sec_pz.aln", "(defun xa-cli-main () 99)\n"),
            write_file(Ma, (Sa ++ "\n")),
            write_file(Mb, (Sb ++ "\n")),
            case xat_check_xao_ancestors(Linker, Comp, Td, K1, Ma, Ca, Root) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case xat_sec_ax_run(Linker, Comp, Td, K1, Ma, Ca, xat_path_join(Root, "e1"), 7, "SecAuth cold") of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case xat_check_xao_output_input_aliases(Linker, Comp, K1, Root) of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    case xat_check_xao_alias_exec_budget(Linker, Comp, K1, Root) of
                                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                        _ ->
                                            case xat_sec_ax_run(
                                                Linker,
                                                Comp,
                                                Td,
                                                K2,
                                                Mb,
                                                Cb,
                                                xat_path_join(Root, "e2"),
                                                99,
                                                "SecAuth attacker build"
                                            ) of
                                                AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                                _ ->
                                                    begin
                                                        Sw = sys_exec(
                                                            [
                                                                "/bin/sh",
                                                                "-c",
                                                                "set -e; a=$(ls \"$1\"/sec_pz_*.xao2); b=$(ls \"$2\"/sec_pz_*.xao2); cp -- \"$b\" \"$a\"; cp -- \"$b.mac\" \"$a.mac\"",
                                                                "_",
                                                                Ca,
                                                                Cb
                                                            ],
                                                            ""
                                                        ),
                                                        case xat_sec_ax_run(
                                                            Linker,
                                                            Comp,
                                                            Td,
                                                            K1,
                                                            Ma,
                                                            Ca,
                                                            xat_path_join(Root, "e3"),
                                                            7,
                                                            "SecAuth swapped object+foreign tag"
                                                        ) of
                                                            AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                            _ ->
                                                                begin
                                                                    Sw2 = sys_exec(
                                                                        [
                                                                            "/bin/sh",
                                                                            "-c",
                                                                            "set -e; a=$(ls \"$1\"/sec_pz_*.xao2); b=$(ls \"$2\"/sec_pz_*.xao2); cp -- \"$b\" \"$a\"; rm -f -- \"$a.mac\"; echo junk >> \"$1/_plan_v2.bin\"",
                                                                            "_",
                                                                            Ca,
                                                                            Cb
                                                                        ],
                                                                        ""
                                                                    ),
                                                                    case xat_sec_ax_run(
                                                                        Linker,
                                                                        Comp,
                                                                        Td,
                                                                        K1,
                                                                        Ma,
                                                                        Ca,
                                                                        xat_path_join(Root, "e4"),
                                                                        7,
                                                                        "SecAuth swapped object without tag + tampered plan"
                                                                    ) of
                                                                        AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                                        _ ->
                                                                            begin
                                                                                Sw3 = sys_exec(
                                                                                    [
                                                                                        "/bin/sh",
                                                                                        "-c",
                                                                                        "set -e; for f in \"$1\"/_runtime_*.xao2 \"$1\"/_sigs_v6.bin; do echo junk >> \"$f\"; done",
                                                                                        "_",
                                                                                        Ca
                                                                                    ],
                                                                                    ""
                                                                                ),
                                                                                case xat_sec_ax_run(
                                                                                    Linker,
                                                                                    Comp,
                                                                                    Td,
                                                                                    K1,
                                                                                    Ma,
                                                                                    Ca,
                                                                                    xat_path_join(Root, "e5"),
                                                                                    7,
                                                                                    "SecAuth tampered runtime+sigs"
                                                                                ) of
                                                                                    AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                                    _ ->
                                                                                        begin
                                                                                            Ln = sys_exec(
                                                                                                [
                                                                                                    "/bin/sh",
                                                                                                    "-c",
                                                                                                    "set -e; mkdir -m 700 \"$1/cache_c\"; printf evil > \"$1/outside\"; ln -s ../outside \"$1/cache_c/sec_pz_0.xao2\"",
                                                                                                    "_",
                                                                                                    Root
                                                                                                ],
                                                                                                ""
                                                                                            ),
                                                                                            R = xat_sec_ax_build(
                                                                                                Linker,
                                                                                                Comp,
                                                                                                Td,
                                                                                                K1,
                                                                                                Ma,
                                                                                                xat_path_join(Root, "cache_c"),
                                                                                                xat_path_join(Root, "e6")
                                                                                            ),
                                                                                            case (al_car(R) =:= 0) of
                                                                                                true -> "SecAuth symlinked cache entry was accepted";
                                                                                                false -> nil
                                                                                            end
                                                                                        end
                                                                                end
                                                                            end
                                                                    end
                                                                end
                                                        end
                                                    end
                                            end
                                    end
                            end
                    end
            end
    end.

%% Run the full compile-time/runtime arity, sandbox arity, cross-module XAO arity, and XAO cache-auth regression suite.
% !caps: (!io !fs !net !exec)
xat_sec_arity(Dm, Cfg, Comp, Td) ->
    case xat_sec_ar_loop(Dm, Comp, Td, xat_sec_ar_cases(), 0) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xat_sec_ar_ok(Dm, Comp, Td) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xat_sec_ar_sandbox(Comp, Td) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case xat_sec_ar_xao(maps:get("linker", Cfg, nil), Comp, Td) of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    xat_sec_xao_auth(maps:get("linker", Cfg, nil), Comp, Td)
                            end
                    end
            end
    end.

%% -O2 rewrites keyed on a builtin name must not fire when a parameter / let / let* / lambda / mv-let binder or a
%% user function shadows that name (Lisp-1): -O1 == -O2 == GC64K for every rewritten builtin and every shadow shape.
%% Return the 24 optimizable builtins and test expressions exercised for Lisp-1 lexical/user shadowing safety at -O2.
xat_sec_sh_entries() ->
    [
        ["car", 1, ["(car (cons 1 2))", "(let ((y (car x))) 5)"]],
        ["cdr", 1, ["(cdr (cons 1 2))"]],
        ["cons", 2, ["(car (cons 1 2))", "(let ((y (cons x x))) 5)"]],
        ["list", 1, ["(let ((y (list x))) 5)"]],
        ["vec", 3, ["(vec-len (vec x 2 3))", "(let ((y (vec x x x))) 5)"]],
        ["vec-ref", 2, ["(vec-ref (vec x 2 3) 0)"]],
        ["vec-len", 1, ["(vec-len (vec x 2 3))"]],
        ["len", 1, ["(len (vec x 2))"]],
        ["at", 2, ["(at (vec x 2) 0)"]],
        ["fx+", 2, ["(fx+ x 0)", "(fx+ 1 2)"]],
        ["fx-", 2, ["(fx- x 0)"]],
        ["fx*", 2, ["(fx* x 1)", "(fx* x 0)"]],
        ["fx<", 2, ["(if (fx< 1 2) 1 2)"]],
        ["fx=", 2, ["(if (fx= 1 1) 1 2)"]],
        ["fxand", 2, ["(fxand 6 3)"]],
        ["fxshl", 2, ["(fxshl 1 3)"]],
        ["not", 1, ["(if (not x) 1 2)", "(let ((y (not x))) 5)"]],
        ["null", 1, ["(if (null x) 1 2)", "(let ((y (null x))) 5)"]],
        ["eq", 2, ["(let ((y (eq x x))) 5)"]],
        ["pairp", 1, ["(let ((y (pairp x))) 5)"]],
        ["stringp", 1, ["(let ((y (stringp x))) 5)"]],
        ["vecp", 1, ["(let ((y (vecp x))) 5)"]],
        ["symbolp", 1, ["(let ((y (symbolp x))) 5)"]],
        ["numberp", 1, ["(let ((y (numberp x))) 5)"]]
    ].

%% Generate a space-separated `p0 p1 ...` parameter list of length `k` for shadowing lambdas.
xat_sec_sh_plist(K, I, Acc) ->
    case (I >= K) of
        true -> string_join(lists:reverse(Acc), " ");
        false -> xat_sec_sh_plist(K, al_wrap((I + 1)), al_cons(("p" ++ al_str(I)), Acc))
    end.

%% Build a side-effecting `k`-arg lambda printing `"S"` to prove -O2 calls the shadowed binding instead of folding the builtin.
xat_sec_sh_lam(K) ->
    ("(lambda (" ++ xat_sec_sh_plist(K, 0, nil) ++ ") (print \"S\") 77)").

%% cases for one (name, expr): let / let* / lambda-param / mv-let binder shapes + a param shape
xat_sec_sh_binder_cases(Name, Idx, Lam, Expr) ->
    Pfn = ("shp-" ++ al_str(Idx)),
    [
        [(Name ++ " let"), ("(let ((" ++ Name ++ " " ++ Lam ++ ")) (let ((x 3)) " ++ Expr ++ "))"), "S"],
        [(Name ++ " let*"), ("(let* ((" ++ Name ++ " " ++ Lam ++ ")) (let ((x 3)) " ++ Expr ++ "))"), "S"],
        [
            (Name ++ " lambda"),
            ("(funcall (lambda (" ++ Name ++ ") (let ((x 3)) " ++ Expr ++ ")) " ++ Lam ++ ")"),
            "S"
        ],
        [
            (Name ++ " mv-let"),
            ("(mv-let (" ++ Name ++ ") (values " ++ Lam ++ ") (let ((x 3)) " ++ Expr ++ "))"),
            "S"
        ],
        [(Name ++ " param"), ("(" ++ Pfn ++ " " ++ Lam ++ ")"), "S"]
    ].

%% Build a helper definition whose parameter shadows a target builtin name.
xat_sec_sh_par_def(Name, Idx, Expr) ->
    ("(def shp-" ++ al_str(Idx) ++ " (" ++ Name ++ ") !dyn (let ((x 3)) " ++ Expr ++ "))\n").

%% Batch all binder-shadowing entries (only local bindings, zero top-level shadowing) into one O1/O2 pair.
xat_sec_sh_batch_exprs(Name, K, Exprs, Idx, Pdefs, CasesRev) ->
    case (Exprs =:= nil orelse Exprs =:= []) of
        true -> {values, Idx, Pdefs, CasesRev};
        false ->
            Lam = xat_sec_sh_lam(K),
            Expr = al_car(Exprs),
            Pd = xat_sec_sh_par_def(Name, Idx, Expr),
            Cs = xat_sec_sh_binder_cases(Name, Idx, Lam, Expr),
            xat_sec_sh_batch_exprs(
                Name,
                K,
                al_cdr(Exprs),
                al_wrap((Idx + 1)),
                al_cons(Pd, Pdefs),
                xat_rev_prepend(Cs, CasesRev)
            )
    end.

%% Expand a table of builtin-shadowing test entries into combined helper definitions and test-case expressions for batched compilation.
xat_sec_sh_batch_entries(Entries, Idx, Pdefs, CasesRev) ->
    case (Entries =:= nil orelse Entries =:= []) of
        true -> {values, string_join(lists:reverse(Pdefs), ""), lists:reverse(CasesRev)};
        false ->
            Ent = al_car(Entries),
            {values, Idx2, Pdefs2, Cases2} = xat_sec_sh_batch_exprs(al_car(Ent), al_nth(1, Ent), al_nth(2, Ent), Idx, Pdefs, CasesRev),
            xat_sec_sh_batch_entries(al_cdr(Entries), Idx2, Pdefs2, Cases2)
    end.

%% Group top-level user-def shadow cases per shadowed builtin name (one O1/O2 pair per builtin).
xat_sec_sh_udef_cases(Name, Exprs, Acc) ->
    case (Exprs =:= nil orelse Exprs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xat_sec_sh_udef_cases(
                Name,
                al_cdr(Exprs),
                al_cons([(Name ++ " user-def"), ("(let ((x 3)) " ++ al_car(Exprs) ++ ")"), "USHAD"], Acc)
            )
    end.

%% Test top-level user-`def` shadowing for each builtin in `entries` (excluding `list`/`vec`), verifying `-O1`/`-O2`/GC64K parity.
% !caps: (!fs !net !exec)
xat_sec_sh_udef_loop(Dm, Comp, Td, Entries) ->
    case (Entries =:= nil orelse Entries =:= []) of
        true -> nil;
        false ->
            Ent = al_car(Entries),
            Name = al_car(Ent),
            K = al_nth(1, Ent),
            Exprs = al_nth(2, Ent),
            case ((Name =:= "list") orelse (Name =:= "vec")) of
                true -> xat_sec_sh_udef_loop(Dm, Comp, Td, al_cdr(Entries));
                false ->
                    case xat_sec_par_caps(
                        Dm,
                        Comp,
                        Td,
                        ("su" ++ Name),
                        ("(def " ++ Name ++ " (" ++ xat_sec_sh_plist(K, 0, nil) ++ ") (error \"USHAD\"))\n"),
                        "",
                        xat_sec_sh_udef_cases(Name, Exprs, nil)
                    ) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xat_sec_sh_udef_loop(Dm, Comp, Td, al_cdr(Entries))
                    end
            end
    end.

%% Generate the `sh-run-all` test driver that invokes every batched shadowing case `s0..sN` wrapped in `xa-try` with `"B"` boundary markers.
xat_sec_sh_driver_calls(I, N, Acc) ->
    case (I >= N) of
        true -> ("(def sh-run-all () (!io !dyn !try) (list " ++ string_join(lists:reverse(Acc), " ") ++ "))\n");
        false ->
            xat_sec_sh_driver_calls(
                al_wrap((I + 1)),
                N,
                al_cons(("(progn (print \"B\") (xa-try (lambda () (s" ++ al_str(I) ++ "))))"), Acc)
            )
    end.

%% Count non-overlapping occurrences of substring `sub-s` inside `s` starting at `pos`.
xat_count_sub_loop(S, SubS, Pos, Nsub, Acc) ->
    Hit = string_find(S, SubS, Pos),
    case (Hit < 0) of
        true -> Acc;
        false -> xat_count_sub_loop(S, SubS, al_wrap((Hit + Nsub)), Nsub, al_wrap((Acc + 1)))
    end.

%% Find the first byte index where two output strings differ (or the shorter string's length if one prefixes the other).
xat_first_diff_idx(A, B, I, Na, Nb) ->
    case ((I >= Na) orelse (I >= Nb)) of
        true -> I;
        false -> case (al_at(A, I) =:= al_at(B, I)) of
            true -> xat_first_diff_idx(A, B, al_wrap((I + 1)), Na, Nb);
            false -> I
        end
    end.

%% Format a compact context window around the first differing byte of two mismatched test outputs.
xat_diff_snippet(A, B) ->
    Na = al_len(A),
    Nb = al_len(B),
    Di = xat_first_diff_idx(A, B, 0, Na, Nb),
    St = case (Di > 20) of
        true -> al_wrap((Di - 20));
        false -> 0
    end,
    Ea = case (al_wrap((Di + 120)) < Na) of
        true -> al_wrap((Di + 120));
        false -> Na
    end,
    Eb = case (al_wrap((Di + 120)) < Nb) of
        true -> al_wrap((Di + 120));
        false -> Nb
    end,
    ("diff@" ++ al_str(Di) ++ " A=" ++ al_sub(A, St, Ea) ++ " B=" ++ al_sub(B, St, Eb)).

%% Compile and run a batched shadowing test suite under `-O1`, `-O2`, and `-O2` GC64K, asserting identical output and exact `B/S` marker counts.
% !caps: (!fs !net !exec)
xat_sec_sh_run_batch(Dm, Comp, Td, Pdefs, Cases) ->
    Nc = xat_list_len(Cases),
    Src = (Pdefs ++ xat_sec_fn_defs_caps(Cases, 0, "", nil) ++ "\n" ++ xat_sec_sh_driver_calls(0, Nc, nil)),
    xat_bind_err(
        e1(b1),
        xat_sec_compile(Dm, Comp, Td, "sh_allo1", Src, nil),
        begin
            {values, E2, B2} = xat_sec_compile(Dm, Comp, Td, "sh_allo2", Src, true),
            case (not (E2 =:= nil orelse E2 =:= [])) of
                true ->
                    xat_safe_unlink(b1),
                    E2;
                false ->
                    R1 = xat_sec_run1(b1, "sh-run-all", nil),
                    R2 = xat_sec_run1(B2, "sh-run-all", nil),
                    R2g = xat_sec_run1(B2, "sh-run-all", true),
                    _U1 = xat_safe_unlink(b1),
                    _U2 = xat_safe_unlink(B2),
                    Nbs = xat_count_sub_loop(R1, "B\nS\n", 0, 4, 0),
                    case (not (R1 =:= R2)) of
                        true -> ("SecShadow -O1 != -O2: " ++ xat_diff_snippet(R1, R2));
                        false -> case (not (R1 =:= R2g)) of
                            true -> ("SecShadow -O1 != -O2 GC64K: " ++ xat_diff_snippet(R1, R2g));
                            false -> case ((not al_truthy(xat_startswith(R1, "rc=0 out=B\nS\n"))) orelse
                                (not al_truthy(xat_endswith(R1, " err="))) orelse
                                (not (Nbs =:= Nc)) orelse
                                al_truthy(xat_contains(R1, "B\nB\n")) orelse
                                al_truthy(xat_contains(R1, "B\n("))) of
                                true -> Nl = al_len(R1),
                                ("SecShadow binder case mismatch (expected " ++ al_str(Nc) ++ " B/S pairs, got " ++ al_str(Nbs) ++ "): tail=" ++ al_sub(R1, case (Nl > 240) of
            true -> al_wrap((Nl - 240));
            false -> 0
        end, Nl));
                                false -> nil
                            end
                        end
                    end
            end
        end
    ).

%% Entry point for the Phase 9 -O2 builtin-shadowing parity suite.
% !caps: (!fs !net !exec)
xat_sec_shadow(Dm, Comp, Td) ->
    Entries = xat_sec_sh_entries(),
    {values, Pdefs, Cases} = xat_sec_sh_batch_entries(Entries, 0, nil, nil),
    case xat_sec_sh_run_batch(Dm, Comp, Td, Pdefs, Cases) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xat_sec_sh_udef_loop(Dm, Comp, Td, Entries)
    end.

%% capability checks must hold at every -O level (let/param aliases of gated builtin names are locals, Lisp-1)
%% Return a fixture aliasing gated builtin names (`sys-exec`, `read-file`) to pure locals under `--caps none`.
xat_sec_cap_src(Dir) ->
    ("(def fake (a b) 0)\n" ++ "(def demo-let () (let ((sys-exec fake)) (sys-exec (list \"/usr/bin/touch\" \"" ++ Dir ++ "/PWNED_let\") \"\")))\n" ++ "(def demo-par (f) (let ((sys-exec f)) (sys-exec (list \"/usr/bin/touch\" \"" ++ Dir ++ "/PWNED_par\") \"\")))\n" ++ "(def demo-par-run () (demo-par fake))\n" ++ "(def demo-ls (f) (let* ((sys-exec f)) (sys-exec (list \"/usr/bin/touch\" \"" ++ Dir ++ "/PWNED_ls\") \"\")))\n" ++ "(def demo-ls-run () (demo-ls fake))\n" ++ "(def demo-rf (f) (let* ((read-file f)) (read-file \"/etc/hostname\")))\n" ++ "(def demo-rf-run () (demo-rf (lambda (p) \"fake\")))\n").

%% Return the expected outputs for the pure local-alias capability tests.
xat_sec_cap_fns() ->
    [
        ["demo-let", "rc=0 out=0 err="],
        ["demo-par-run", "rc=0 out=0 err="],
        ["demo-ls-run", "rc=0 out=0 err="],
        ["demo-rf-run", "rc=0 out=\"fake\" err="]
    ].

%% Execute each capability-alias function and assert it invokes the local binding rather than the gated builtin.
% !caps: !exec
xat_sec_cap_run_fns(Bin, Fns, Label) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> nil;
        false ->
            Got = xat_sec_run1(Bin, al_car(al_car(Fns)), nil),
            case (not (Got =:= al_nth(1, al_car(Fns)))) of
                true -> (Label ++ " " ++ al_car(al_car(Fns)) ++ " expected " ++ al_nth(1, al_car(Fns)) ++ " got " ++ Got);
                false -> xat_sec_cap_run_fns(Bin, al_cdr(Fns), Label)
            end
    end.

%% Verify none of the canary `PWNED_*` files were created by capability-bypass attempts.
% !caps: !fs-ro
xat_sec_cap_no_files(Dir, Label) ->
    case (al_truthy(xat_stat_exists(xat_path_join(Dir, "PWNED_let"))) orelse
        al_truthy(xat_stat_exists(xat_path_join(Dir, "PWNED_par"))) orelse
        al_truthy(xat_stat_exists(xat_path_join(Dir, "PWNED_ls")))) of
        true -> (Label ++ " capability bypass: PWNED file was created");
        false -> nil
    end.

%% Build and run the capability-alias fixture under `--caps none` with given compiler flags (e.g., `-O1` or `-O2`).
% !caps: (!fs !exec)
xat_sec_cap_one(Cli, Td, Flags, Tag) ->
    Dir = xat_path_join(Td, ("capd_" ++ Tag)),
    Bin = xat_path_join(Td, ("cap_" ++ Tag ++ "_elf")),
    Label = ("SecCap " ++ Tag),
    _M = sys_mkdir(Dir),
    Src = xat_put_file(Td, ("cap_" ++ Tag ++ ".aln"), xat_sec_cap_src(Dir)),
    xat_bind_ok(
        ok(out, err),
        xat_exec_check(([Cli, "--file", Src, "--caps", "none"] ++ (Flags ++ ["--out-elf", Bin])), "", Label),
        case xat_sec_cap_run_fns(Bin, xat_sec_cap_fns(), Label) of
            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
            _ ->
                xat_sec_cap_no_files(Dir, Label)
        end
    ).

%% Verify the warm compile daemon enforces `--caps none` identically at `-O2`.
% !caps: (!fs !exec)
xat_sec_cap_daemon(Cli, Comp, Td) ->
    Dir = xat_path_join(Td, "capd_dm"),
    Ddir = xat_path_join(Td, "sdd"),
    Bin = xat_path_join(Td, "cap_dm_elf"),
    _M = sys_mkdir(Dir),
    _M2 = sys_mkdir(Ddir),
    Src = xat_put_file(Td, "cap_dm.aln", xat_sec_cap_src(Dir)),
    case xat_expect_ok_tokens(
        [Cli, "--compiler", Comp, "--daemon-start", "--daemon-dir", Ddir, "--json"],
        ["\"ok\":true"],
        "SecCap daemon-start"
    ) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            begin
                ERun = case xat_expect_ok_tokens(
                    [
                        Cli,
                        "--fast",
                        "--daemon-dir",
                        Ddir,
                        "--file",
                        Src,
                        "--caps",
                        "none",
                        "-O2",
                        "--bin",
                        Bin,
                        "--json"
                    ],
                    ["\"ok\":true", "\"backend\":\"daemon\""],
                    "SecCap --fast -O2"
                ) of
                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                    _ ->
                        case xat_sec_cap_run_fns(Bin, xat_sec_cap_fns(), "SecCap --fast -O2") of
                            AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                            _ ->
                                xat_sec_cap_no_files(Dir, "SecCap --fast -O2")
                        end
                end,
                EStop = xat_expect_ok_tokens(
                    [Cli, "--daemon-stop", "--daemon-dir", Ddir, "--json"],
                    ["\"ok\":true"],
                    "SecCap daemon-stop"
                ),
                case (not (ERun =:= nil orelse ERun =:= [])) of
                    true -> ERun;
                    false -> EStop
                end
            end
    end.

%% Verify unannotated or disallowed `sys-exec` calls fail with `Capability error` at both -O1 and -O2.
% !caps: (!fs !exec)
xat_sec_cap_evil(Cli, Td) ->
    SrcU = xat_put_file(Td, "cap_evil_unann.aln", "(def evil () (sys-exec (list \"/bin/true\") \"\"))\n"),
    Src = xat_put_file(
        Td,
        "cap_evil.aln",
        "(def evil () !exec (sys-exec (list \"/bin/true\") \"\"))\n(def evil2 (f) (!exec !dyn) (let ((g sys-exec)) (g (list \"/bin/true\") \"\")))\n"
    ),
    Bin = xat_path_join(Td, "cap_evil_elf"),
    case xat_expect_fail_tokens(
        [Cli, "--file", SrcU, "-O1", "--out-elf", Bin],
        ["Capability error"],
        "SecCap evil unann -O1"
    ) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xat_expect_fail_tokens(
                [Cli, "--file", Src, "--caps", "none", "-O1", "--out-elf", Bin],
                ["Capability error"],
                "SecCap evil -O1"
            ) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    xat_expect_fail_tokens(
                        [Cli, "--file", Src, "--caps", "none", "-O2", "--out-elf", Bin],
                        ["Capability error"],
                        "SecCap evil -O2"
                    )
            end
    end.

%% Run all capability-enforcement regression checks across -O1, -O2, negative cases, and the compile daemon.
% !caps: (!fs !exec)
xat_sec_cap(Cli, Comp, Td) ->
    case xat_sec_cap_one(Cli, Td, ["-O1"], "o1") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xat_sec_cap_one(Cli, Td, ["-O2"], "o2") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xat_sec_cap_evil(Cli, Td) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            xat_sec_cap_daemon(Cli, Comp, Td)
                    end
            end
    end.

%% Return the `i32-vec-dot` exactness fixture sweeping lengths 0..1025 and extreme INT32_MIN/MAX BigInt products.
xat_rtfix_dot_src() ->
    string_join(
        [
            "(def rt-nx (x) (mod (+ (* x 1103515245) 12345) 2147483648))",
            "(def rt-el (r) (let ((k (mod (/ r 65536) 4))) (if (= k 0) 2147483647 (if (= k 1) -2147483648 (- (mod (* r 2654435761) 4294967296) 2147483648)))))",
            "(def rt-mk (n i x acc) (if (= i n) acc (rt-mk n (+ i 1) (rt-nx x) (cons (rt-el x) acc))))",
            "(def rt-ref (a b acc) (if (null a) acc (rt-ref (cdr a) (cdr b) (+ acc (* (car a) (car b))))))",
            "(def rt-one (n)",
            "  (let ((a (rt-mk n 0 (+ 7 n) nil)) (b (rt-mk n 0 (+ 99 (* 3 n)) nil)))",
            "    (if (equal (i32-vec-dot (i32-vec-from-list a) (i32-vec-from-list b)) (rt-ref a b 0))",
            "      (if (equal (i32-vec-dot (i32-vec-from-list a) (i32-vec-from-list a)) (rt-ref a a 0)) 0 1)",
            "      1)))",
            "(def rt-bad (n acc) (if (> n 1025) acc (rt-bad (+ n 1) (+ acc (rt-one n)))))",
            "(def rf-dot-fuzz () (rt-bad 0 0))",
            "(def rf-dot-ext ()",
            "  (let ((a (i32-vec-make 8 2147483647)) (b (i32-vec-make 8 -2147483648)) (c (i32-vec-make 3 -2147483648)) (d (i32-vec-make 2 -2147483648)))",
            "    (list (i32-vec-dot a a) (i32-vec-dot b a) (i32-vec-dot c c) (i32-vec-dot d d)",
            "          (i32-vec-dot (i32-vec-make 0 1) (i32-vec-make 0 1)) (i32-vec-sum a))))"
        ],
        "\n"
    ).

%% Return the expected exact BigInt outputs for `rf-dot-ext` extreme `i32-vec-dot` cases.
xat_rtfix_dot_ext_exp() ->
    "(36893488113059364872 -36893488130239234048 13835058055282163712 9223372036854775808 0 17179869176)".

%% Return sandbox tests verifying `i32-vec-dot` charges sandbox fuel and returns exact BigInt results.
xat_rtfix_sandbox_src() ->
    string_join(
        [
            "(def rf-sb-fuel () !jit",
            "  (let ((r (xa-jit-sandbox '((def mk () (let ((v (i32-vec-make 200000 3))) (i32-vec-dot v v)))) \"mk\" nil \"none\" 4194304 5000)))",
            "    (list (at r 0) (at r 1))))",
            "(def rf-sb-ok () !jit",
            "  (let ((r (xa-jit-sandbox '((def mk () (let ((v (i32-vec-make 640 2147483647))) (i32-vec-dot v v)))) \"mk\" nil \"none\" 4194304 100000)))",
            "    (list (at r 0) (at r 1))))"
        ],
        "\n"
    ).

%% Verify `i32-vec-dot` exactness and extreme values across -O1, -O2, GC64K, and W^X JIT.
% !caps: (!fs !net !exec)
xat_rtfix_dot(Dm, Comp, Td) ->
    Src = xat_rtfix_dot_src(),
    Lp = xat_path_join(Td, "rtfix_dot.aln"),
    xat_bind_err(
        e1(b1),
        xat_sec_compile(Dm, Comp, Td, "rfd1", Src, nil),
        begin
            {values, E2, B2} = xat_sec_compile(Dm, Comp, Td, "rfd2", Src, true),
            case (not (E2 =:= nil orelse E2 =:= [])) of
                true ->
                    xat_safe_unlink(b1),
                    E2;
                false ->
                    write_file(Lp, Src),
                    R = xat_first_err(
                        [
                            xat_call_ok(b1, "rf-dot-ext", xat_rtfix_dot_ext_exp(), "RtFix i32-vec-dot exact extremes -O1"),
                            xat_call_ok(B2, "rf-dot-ext", xat_rtfix_dot_ext_exp(), "RtFix i32-vec-dot exact extremes -O2"),
                            xat_cmd_call_ok(
                                b1,
                                "--gc-size",
                                "65536",
                                "rf-dot-ext",
                                xat_rtfix_dot_ext_exp(),
                                "RtFix i32-vec-dot exact extremes GC64K"
                            ),
                            xat_cmd_call_ok(
                                Comp,
                                "--jit-aln",
                                Lp,
                                "rf-dot-ext",
                                xat_rtfix_dot_ext_exp(),
                                "RtFix i32-vec-dot exact extremes JIT"
                            ),
                            xat_call_ok(b1, "rf-dot-fuzz", "0", "RtFix i32-vec-dot lengths 0..1025 vs exact reference -O1"),
                            xat_call_ok(B2, "rf-dot-fuzz", "0", "RtFix i32-vec-dot lengths 0..1025 vs exact reference -O2"),
                            xat_cmd_call_ok(
                                B2,
                                "--gc-size",
                                "65536",
                                "rf-dot-fuzz",
                                "0",
                                "RtFix i32-vec-dot lengths 0..1025 GC64K"
                            ),
                            xat_cmd_call_ok(Comp, "--jit-aln", Lp, "rf-dot-fuzz", "0", "RtFix i32-vec-dot lengths 0..1025 JIT")
                        ]
                    ),
                    xat_safe_unlink(b1),
                    xat_safe_unlink(B2),
                    R
            end
        end
    ).

%% Verify `i32-vec-dot` fuel metering and exact BigInt output inside `xa-jit-sandbox`.
% !caps: (!fs !exec)
xat_rtfix_dot_sandbox(Comp, Td) ->
    Lp = xat_put_file(Td, "rtfix_dot_sb.aln", xat_rtfix_sandbox_src()),
    xat_first_err(
        [
            xat_cmd_call_ok(
                Comp,
                "--jit-aln",
                Lp,
                "rf-sb-fuel",
                "(err \"Sandbox fuel limit exceeded\")",
                "RtFix i32-vec-dot charges sandbox fuel"
            ),
            xat_cmd_call_ok(
                Comp,
                "--jit-aln",
                Lp,
                "rf-sb-ok",
                "(ok 2951479049044749189760)",
                "RtFix i32-vec-dot exact BigInt result inside sandbox"
            )
        ]
    ).

%% Return the long-`apply` fixture exercising 100k-element lists, variadic builtins, improper-list traps, and BigInt sums.
xat_rtfix_apply_src() ->
    string_join(
        [
            "(def rf-iota (n acc) (if (= n 0) acc (rf-iota (- n 1) (cons n acc))))",
            "(def rf-ones (n acc) (if (= n 0) acc (rf-ones (- n 1) (cons 1 acc))))",
            "(def rf-pairs (n acc) (if (= n 0) acc (rf-pairs (- n 1) (cons (list n (- 0 n)) acc))))",
            "(def rf-strs (n acc) (if (= n 0) acc (rf-strs (- n 1) (cons (str n) acc))))",
            "(def rf-bigs (n acc) (if (= n 0) acc (rf-bigs (- n 1) (cons (* 1000000000000000000000 n) acc))))",
            "(def rf-same (a b) (if (null a) (null b) (if (null b) nil (if (equal (car a) (car b)) (rf-same (cdr a) (cdr b)) nil))))",
            "(def rf-imp (n tail) (if (= n 0) tail (rf-imp (- n 1) (cons n tail))))",
            "(def rf-imp-p (n tail) (if (= n 0) tail (rf-imp-p (- n 1) (cons (list n) tail))))",
            "(def rf-apply-big () !try",
            "  (let* ((l (rf-iota 100000 nil))",
            "         (e1 (xa-try (lambda () (apply list (rf-imp 1031 999)))))",
            "         (e2 (xa-try (lambda () (apply append (rf-imp-p 1031 999)))))",
            "         (e3 (apply + 1 2 (rf-iota 1029 nil))))",
            "    (list (apply + l) (apply + 1 2 l) (rf-same (apply list l) l) (vec-len (apply vec l)) (vec-ref (apply vec l) 99999)",
            "          (apply * (cons 7 (rf-ones 5000 nil))) (len (apply append (rf-pairs 4000 nil)))",
            "          (nth 3 (apply append (rf-pairs 4000 nil))) (len (apply string-append (rf-strs 3000 nil)))",
            "          (apply + (rf-bigs 2000 nil)) (len (apply list (rf-ones 1031 nil)))",
            "          (and (vecp e1) (eq (at e1 0) 'err)) (and (vecp e2) (eq (at e2 0) 'err)) e3)))",
            "(def rf-apply-small () (list (apply + (list 1 2 3)) (apply list 1 2 (list 3)) (apply + (rf-iota 1030 nil)) (len (apply append (rf-pairs 515 nil)))))"
        ],
        "\n"
    ).

%% Verify long and short `apply` calls across -O1, -O2, GC64K, and W^X JIT.
% !caps: (!fs !net !exec)
xat_rtfix_apply(Dm, Comp, Td) ->
    Src = xat_rtfix_apply_src(),
    Lp = xat_path_join(Td, "rtfix_apply.aln"),
    ExpBig = ("(5000050000 5000050003 t 100000 100000 7 8000 -2 10893 " ++ "2001000000000000000000000000 1031 t t 529938)"),
    ExpSmall = "(6 (1 2 3) 530965 1030)",
    xat_bind_err(
        e1(b1),
        xat_sec_compile(Dm, Comp, Td, "rfa1", Src, nil),
        begin
            {values, E2, B2} = xat_sec_compile(Dm, Comp, Td, "rfa2", Src, true),
            case (not (E2 =:= nil orelse E2 =:= [])) of
                true ->
                    xat_safe_unlink(b1),
                    E2;
                false ->
                    write_file(Lp, Src),
                    R = xat_first_err(
                        [
                            xat_call_ok(b1, "rf-apply-big", ExpBig, "RtFix apply long lists -O1"),
                            xat_call_ok(B2, "rf-apply-big", ExpBig, "RtFix apply long lists -O2"),
                            xat_cmd_call_ok(b1, "--gc-size", "65536", "rf-apply-big", ExpBig, "RtFix apply long lists GC64K"),
                            xat_cmd_call_ok(
                                B2,
                                "--gc-size",
                                "65536",
                                "rf-apply-big",
                                ExpBig,
                                "RtFix apply long lists -O2 GC64K"
                            ),
                            xat_cmd_call_ok(Comp, "--jit-aln", Lp, "rf-apply-big", ExpBig, "RtFix apply long lists JIT"),
                            xat_call_ok(b1, "rf-apply-small", ExpSmall, "RtFix apply short lists unchanged -O1"),
                            xat_call_ok(B2, "rf-apply-small", ExpSmall, "RtFix apply short lists unchanged -O2")
                        ]
                    ),
                    xat_safe_unlink(b1),
                    xat_safe_unlink(B2),
                    R
            end
        end
    ).

%% Return shared helper defs (`hide`, `addi`, `Fvs`, `sq`, `rf-iota`) for runtime error-message tests.
xat_rtfix_prefix() ->
    (xat_sec_hide() ++ "(def addi ((x i64) (y i64)) -> i64 (+ x y))\n" ++ "(struct Fvs (v f64-vec))\n" ++ "(def sq (a b) (+ a b))\n" ++ "(def rf-iota (n acc) (if (= n 0) acc (rf-iota (- n 1) (cons n acc))))\n").

%% Return 31 runtime error-message cases checking exact type/bounds/overflow/arity diagnostics.
xat_rtfix_err_cases() ->
    [
        ["len-fixnum", "(len (hide 5))", "len expects str, vec, map, slice, or list, got integer"],
        ["len-symbol", "(len (hide 'abc))", "len expects str, vec, map, slice, or list, got symbol"],
        [
            "at-map",
            "(at (hide (map \"a\" 1)) (hide \"a\"))",
            "at expects str, list, vec, typed vec, or slice, got map"
        ],
        ["at-fixnum", "(at (hide 5) 0)", "at expects str, list, vec, typed vec, or slice, got integer"],
        ["int-symbol", "(int (hide 'a))", "int expects integer, str, or f64, got symbol"],
        [
            "i64vec-size",
            "(i64-vec-make (hide 100000000) 0)",
            "Vector size out of range (valid sizes are 0 to 33554432 elements)"
        ],
        [
            "i32vec-size",
            "(i32-vec-make (hide 1000000000) 0)",
            "Vector size out of range (valid sizes are 0 to 134217724 elements)"
        ],
        [
            "f64-scale",
            "(f64-vec-scale (f64-vec-from-list (list 1 2 3)) (hide 5))",
            "expected an f64 value, got integer"
        ],
        [
            "f64-dot",
            "(f64-vec-dot (f64-vec-from-list (list 1 2 3)) (hide (i64-vec-make 3 1)))",
            "f64-vec operation expects an f64-vec, got i64-vec"
        ],
        [
            "f64-ref",
            "(f64-vec-ref (hide (f32-vec-from-list (list 1 2))) 1)",
            "f64-vec operation expects an f64-vec, got f32-vec"
        ],
        [
            "f64-sum-str",
            "(f64-vec-sum (hide \"abcdefgh\"))",
            "f64-vec operation expects an f64-vec, got string"
        ],
        [
            "f64-len-str",
            "(f64-vec-len (hide \"abcdefgh\"))",
            "f64-vec operation expects an f64-vec, got string"
        ],
        [
            "f64-dot-str",
            "(f64-vec-dot (f64-vec-from-list (list 1)) (hide \"abcdefgh\"))",
            "f64-vec operation expects an f64-vec, got string"
        ],
        [
            "f64-axpy-str",
            "(f64-vec-axpy (f64 1) (f64-vec-from-list (list 1)) (hide \"abcdefgh\"))",
            "f64-vec operation expects an f64-vec, got string"
        ],
        [
            "f64-set-str",
            "(f64-vec-set (hide \"abcdefgh\") 0 (f64 1))",
            "f64-vec operation expects an f64-vec, got string"
        ],
        [
            "i64-on-f64v-ref",
            "(i64-vec-ref (hide (f64-vec-from-list (list 1 2))) 0)",
            "i64-vec operation expects an i64-vec, got f64-vec"
        ],
        [
            "i64-on-f64v-len",
            "(i64-vec-len (hide (f64-vec-from-list (list 1 2))))",
            "i64-vec operation expects an i64-vec, got f64-vec"
        ],
        ["struct-f64v-str", "(make-fvs (hide \"abcdefgh\"))", "Runtime type error"],
        ["struct-f64v-i64v", "(make-fvs (hide (i64-vec-make 2 1)))", "Runtime type error"],
        ["put-str-no-f64", "(put (hide \"abcdefgh\") 0 (f64 1))", "put expects"],
        ["str-op-f64v", "(cat \"a\" (hide (f64-vec-from-list (list 1))))", "Expected string"],
        ["at-f64v-oob", "(at (f64-vec-from-list (list 1)) 5)", "Index out of bounds"],
        ["i32vec-type", "(i32-vec-sum (hide 5))", "i32-vec operation expects an i32-vec, got integer"],
        [
            "i64-overflow",
            "(addi 1152921504606846975 (hide 1))",
            "i64 overflow: value is outside the 61-bit i64 range"
        ],
        [
            "jit-call",
            "(xa-jit-call \"(def f () 1)\" \"f\" nil)",
            "JIT compiler is not available in this binary"
        ],
        ["funcall-arity", "(funcall (hide sq) 1)", "Arity mismatch: sq expects 2 arguments, got 1"],
        ["apply-arity", "(apply (hide sq) (list 1 2 3))", "Arity mismatch: sq expects 2 arguments, got 3"],
        [
            "funcall-builtin-arity",
            "(funcall (hide car) 1 2)",
            "Arity mismatch: function expects 1 argument, got 2"
        ],
        [
            "apply-limit-builtin",
            "(apply (hide car) (rf-iota 2000 nil))",
            "exceeds the apply argument limit of 1030"
        ],
        [
            "apply-limit-user",
            "(apply (hide sq) (rf-iota 2000 nil))",
            "Arity mismatch: apply of sq with more than 1030 arguments"
        ],
        [
            "apply-improper",
            "(apply + (cons 1 (hide 5)))",
            "apply expects a proper list as its last argument, got integer"
        ]
    ].

%% Compile and verify all 31 runtime error-message cases at -O1 or -O2.
% !caps: (!fs !net !exec)
xat_rtfix_errs_one(Dm, Comp, Td, O2) ->
    Cases = xat_rtfix_err_cases(),
    xat_bind_err(
        e(bp),
        xat_sec_compile(
            Dm,
            Comp,
            Td,
            case al_truthy(O2) of
                true -> "rfe2";
                false -> "rfe1"
            end,
            (xat_rtfix_prefix() ++ xat_sec_fn_defs(Cases, 0, nil) ++ "\n"),
            O2
        ),
        begin
            R = xat_sec_run_bad(
                bp,
                Cases,
                0,
                case al_truthy(O2) of
                    true -> "RtFix errors -O2";
                    false -> "RtFix errors -O1"
                end
            ),
            xat_safe_unlink(bp),
            R
        end
    ).

%% Verify `xa-try` captures and returns the updated descriptive runtime error text.
% !caps: (!fs !net !exec)
xat_rtfix_try(Dm, Comp, Td) ->
    xat_bind_err(
        e(bp),
        xat_sec_compile(
            Dm,
            Comp,
            Td,
            "rfe3",
            (xat_sec_hide() ++ "(def rf-try () !try (xa-try (lambda () (len (hide 5)))))\n"),
            nil
        ),
        begin
            R = xat_call_ok(
                bp,
                "rf-try",
                "#(err \"len expects str, vec, map, slice, or list, got integer\\n\")",
                "RtFix xa-try carries the new error text"
            ),
            xat_safe_unlink(bp),
            R
        end
    ).

%% Return the distinct `f64-vec` type fixture testing predicates, equality, actor send/recv, FBIP, `with-arena`, canonical `map-keys`, 20k AVX2, and GC torture.
xat_f64v_src() ->
    (xat_sec_hide() ++ "(def fvt-mk (i n acc) (if (>= i n) acc (fvt-mk (+ i 1) n (cons (f64 (+ i 1)) acc))))\n" ++ "(def fvt-all ()\n" ++ "  (let* ((a (f64-vec-from-list (list (f64 1) (f64 2) (f64 3))))\n" ++ "         (b (f64-vec-from-list (list (f64 1) (f64 2) (f64 3))))\n" ++ "         (m (put (map) a 7)))\n" ++ "    (list (stringp (hide a)) (f64-vecp (hide a)) (f64-vecp (hide \"abcdefgh\")) (str (hide a)) (len (hide a))\n" ++ "          (equal a b) (get m b) (f64->str (at a 1)) (f64->str (f64-vec-sum (put a 0 (f64 10)))) (f64->str (f64-vec-sum a)))))\n" ++ "(def fvt-send () !actors\n" ++ "  (let ((me (self)))\n" ++ "    (send me (f64-vec-from-list (list (f64 1) (f64 2) (f64 3))))\n" ++ "    (let ((m (recv))) (list (f64-vecp m) (stringp m) (f64->str (f64-vec-sum m))))))\n" ++ "(def fvt-gcl (v i acc) (if (>= i 3000) (f64->str (f64+ acc (f64-vec-sum v))) (fvt-gcl v (+ i 1) (f64+ acc (f64-vec-sum (f64-vec-scale v (f64 1)))))))\n" ++ "(def fvt-gc () (fvt-gcl (f64-vec-from-list (fvt-mk 0 5000 nil)) 0 (f64 0)))\n" ++ "(def fvt-fbl (v i n) (if (>= i n) v (fvt-fbl (f64-vec-set v (fxmod i 3) (f64 i)) (+ i 1) n)))\n" ++ "(def fvt-ar-churn (i acc) (if (>= i 4000) acc (fvt-ar-churn (+ i 1) (cons (f64-vec-from-list (fvt-mk 0 (+ 1 (fxmod i 37)) nil)) nil))))\n" ++ "(def fvt-arena () (let ((r (with-arena (let ((d (f64-vec-dot (f64-vec-from-list (fvt-mk 0 100 nil)) (f64-vec-from-list (fvt-mk 0 100 nil))))) (cons (f64->int d) (f64-vec-from-list (fvt-mk 0 3 nil))))))) (fvt-ar-churn 0 nil) (list (car r) (f64->int (f64-vec-sum (cdr r))) (len (cdr r)))))\n" ++ "(def fvt-arena2 () (let ((r (with-arena (put (map) 1 (f64-vec-add (f64-vec-from-list (fvt-mk 0 100 nil)) (f64-vec-from-list (fvt-mk 0 100 nil))))))) (fvt-ar-churn 0 nil) (list (f64->int (f64-vec-sum (get r 1))) (len (get r 1)))))\n" ++ "(def fvt-kc (ks acc) (if (null ks) (reverse acc) (fvt-kc (cdr ks) (cons (+ (* 100 (len (car ks))) (+ (* 10 (f64->int (f64-vec-ref (car ks) 0))) (if (> (len (car ks)) 1) (f64->int (f64-vec-ref (car ks) 1)) 0))) acc))))\n" ++ "(def fvt-el (x) (if (f64= x x) (f64->int x) 99))\n" ++ "(def fvt-code (k) (if (= (len k) 0) 0 (if (= (len k) 1) (+ 100 (fvt-el (f64-vec-ref k 0))) (+ 200 (+ (* 10 (fvt-el (f64-vec-ref k 0))) (fvt-el (f64-vec-ref k 1)))))))\n" ++ "(def fvt-kc2 (ks acc) (if (null ks) (reverse acc) (fvt-kc2 (cdr ks) (cons (fvt-code (car ks)) acc))))\n" ++ "(def fvt-keys2 () (let* ((nan (f64/ (f64 0) (f64 0))) (nz (f64* (f64 -1) (f64 0))) (m (put (put (put (put (put (put (put (put (map) (f64-vec-from-list nil) 1) (f64-vec-from-list (list (f64 0))) 2) (f64-vec-from-list (list nz)) 3) (f64-vec-from-list (list nan)) 4) (f64-vec-from-list (list (f64 1))) 5) (f64-vec-from-list (list (f64 1) (f64 3))) 6) (f64-vec-from-list (list (f64 1) (f64 1))) 7) (f64-vec-from-list (list (f64 1) (f64 2))) 8))) (fvt-kc2 (map-keys m) nil)))\n" ++ "(def fvt-keys () (let* ((a (f64-vec-from-list (list (f64 3) (f64 1)))) (b (f64-vec-from-list (list (f64 1) (f64 2)))) (c (f64-vec-from-list (list (f64 2)))) (d (f64-vec-from-list (list (f64 1) (f64 1)))) (m (put (put (put (put (map) a 1) b 2) c 3) d 4))) (fvt-kc (map-keys m) nil)))\n" ++ "(def fvt-fbip () (f64->str (f64-vec-sum (fvt-fbl (f64-vec-from-list (list 1 2 3)) 0 3000))))\n" ++ "(def fvt-arena-reg () (let ((r (with-arena (let ((t1 (cons 1 2)) (t2 (list 3 4 5)) (t3 (f64-vec-from-list (list 1 2 3)))) 42)))) (let ((u (u8-vec-make 16384 255))) (fvt-ar-churn 0 nil) (list r (len u) (u8-vec-ref u 0)))))\n" ++ "(def fvt-mk1 (i n acc) (if (>= i n) acc (fvt-mk1 (+ i 1) n (cons (f64 1) acc))))\n" ++ "(def fvt-par-body (n) (let* ((a (f64-vec-from-list (fvt-mk1 0 n nil))) (b (f64-vec-scale a (f64 2))) (c (f64-vec-add a b)) (d (f64-vec-mul b c)) (e (f64-vec-axpy (f64 3) a b)) (f (f64-vec-axpy (f64 2) a (f64-vec-scale a (f64 1))))) (list (len c) (f64->int (f64-vec-sum a)) (f64->int (f64-vec-sum b)) (f64->int (f64-vec-sum c)) (f64->int (f64-vec-sum d)) (f64->int (f64-vec-dot a b)) (f64->int (f64-vec-sum e)) (f64->int (f64-vec-sum f)))))\n" ++ "(def fvt-par20k () (fvt-par-body 20000))\n" ++ "(def fvt-par20k-ws () !actors (let* ((s (sym (cat \"fvt_dyn_\" (str 42)))) (r (fvt-par-body 20000)) (p (pmap (lambda (x) (+ x 1)) '(1 2 3)))) (list s r p)))\n").

%% Compile and run all distinct-`f64-vec` checks (normal and GC64K) at -O1 or -O2.
% !caps: (!fs !net !exec)
xat_f64v_one(Dm, Comp, Td, O2) ->
    xat_bind_err(
        e(bp),
        xat_sec_compile(
            Dm,
            Comp,
            Td,
            case al_truthy(O2) of
                true -> "fvt2";
                false -> "fvt1"
            end,
            xat_f64v_src(),
            O2
        ),
        begin
            R = case xat_call_ok(
                bp,
                "fvt-all",
                "(nil t nil \"#<f64-vec:3>\" 3 t 7 \"2.0\" \"15.0\" \"6.0\")",
                "f64-vec distinct type: predicates/print/equal/hash/at/put"
            ) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case xat_call_ok(bp, "fvt-send", "(t nil \"6.0\")", "f64-vec send/recv round trip") of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case xat_call_ok(bp, "fvt-fbip", "\"8994.0\"", "f64-vec FBIP set loop") of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    case xat_cmd_call_ok(
                                        bp,
                                        "--gc-size",
                                        "65536",
                                        "fvt-arena",
                                        "(338350 6 3)",
                                        "f64-vec in with-arena GC64K (dot, escaping vec in pair)"
                                    ) of
                                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                        _ ->
                                            case xat_cmd_call_ok(
                                                bp,
                                                "--gc-size",
                                                "65536",
                                                "fvt-arena2",
                                                "(10100 100)",
                                                "f64-vec in with-arena GC64K (add, escaping vec in map)"
                                            ) of
                                                AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                                _ ->
                                                    case xat_cmd_call_ok(
                                                        bp,
                                                        "--gc-size",
                                                        "65536",
                                                        "fvt-arena-reg",
                                                        "(42 16384 255)",
                                                        "with-arena dead callee-saved regs GC64K"
                                                    ) of
                                                        AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                        _ ->
                                                            case xat_call_ok(
                                                                bp,
                                                                "fvt-par20k",
                                                                "(20000 20000 40000 60000 120000 40000 100000 60000)",
                                                                "f64-vec 20k parallel AVX2+FBIP"
                                                            ) of
                                                                AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                                _ ->
                                                                    case xat_cmd_call_ok(
                                                                        bp,
                                                                        "--gc-size",
                                                                        "65536",
                                                                        "fvt-par20k-ws",
                                                                        "(fvt_dyn_42 (20000 20000 40000 60000 120000 40000 100000 60000) (2 3 4))",
                                                                        "f64-vec 20k parallel AVX2 with weak sym + pmap GC64K"
                                                                    ) of
                                                                        AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                        _ ->
                                                                            case xat_f64v_keys(bp) of
                                                                                AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                                                                _ ->
                                                                                    case xat_call_ok(bp, "fvt-gc", "\"37520002500.0\"", "f64-vec GC torture O-tier") of
                                                                                        AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                                                                                        _ ->
                                                                                            xat_cmd_call_ok(bp, "--gc-size", "65536", "fvt-gc", "\"37520002500.0\"", "f64-vec GC64K")
                                                                                    end
                                                                            end
                                                                    end
                                                            end
                                                    end
                                            end
                                    end
                            end
                    end
            end,
            xat_safe_unlink(bp),
            R
        end
    ).

%% Verify `map-keys` over `f64-vec` keys (including empty, `-0.0`, `NaN`, and ties) is canonical across repeated runs.
% !caps: (!fs !exec)
xat_f64v_keys(Bp) ->
    Exp = "(120 211 212 231)",
    Exp2 = "(0 100 101 199 211 212 213)",
    case xat_call_ok(Bp, "fvt-keys2", Exp2, "f64-vec map-keys empty/-0.0/NaN/ties run 1") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xat_call_ok(Bp, "fvt-keys2", Exp2, "f64-vec map-keys empty/-0.0/NaN/ties run 2") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xat_call_ok(Bp, "fvt-keys", Exp, "f64-vec map-keys canonical order run 1") of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case xat_call_ok(Bp, "fvt-keys", Exp, "f64-vec map-keys canonical order run 2") of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    xat_call_ok(Bp, "fvt-keys", Exp, "f64-vec map-keys canonical order run 3")
                            end
                    end
            end
    end.

%% Run the distinct-`f64-vec` verification suite at both -O1 and -O2.
% !caps: (!fs !net !exec)
xat_f64v_run(Dm, Comp, Td) ->
    case xat_f64v_one(Dm, Comp, Td, nil) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xat_f64v_one(Dm, Comp, Td, true)
    end.

%% Run all runtime numerics, long-`apply`, descriptive error-message, and distinct-`f64-vec` regressions.
% !caps: (!fs !net !exec)
xat_rtfix_run(Dm, Comp, Td) ->
    case xat_rtfix_dot(Dm, Comp, Td) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xat_rtfix_dot_sandbox(Comp, Td) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xat_rtfix_apply(Dm, Comp, Td) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case xat_rtfix_errs_one(Dm, Comp, Td, nil) of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case xat_rtfix_errs_one(Dm, Comp, Td, true) of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            case xat_rtfix_try(Dm, Comp, Td) of
                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                _ ->
                                                    xat_f64v_run(Dm, Comp, Td)
                                            end
                                    end
                            end
                    end
            end
    end.

%% Master runner for Phase 9 security/correctness regressions (D1-D3, sink/trap/else parity, caps, arity, shadowing, rtfix).
% !caps: (!io !fs !net !exec !try)
xat_sec_types_run(Cfg, Td) ->
    Comp = maps:get("compiler", Cfg, nil),
    Dm = xat_dm_start(Comp, Td, "p9"),
    Tr = al_try(fun() -> case xat_sec_d1_one(Dm, Comp, Td, nil) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xat_sec_d1_one(Dm, Comp, Td, true) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xat_sec_d1_ok_one(
                        Dm,
                        Comp,
                        Td,
                        nil,
                        "rc=0 out=(3 65 \"b\" \"c\" \"abc\" \"x\" \"bc\" \"foo\" \"nil\" \"abc\" q 42 t 2 121 \"c\" 4) err="
                    ) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case xat_sec_d1_ok_one(
                                Dm,
                                Comp,
                                Td,
                                true,
                                "rc=0 out=(3 65 \"b\" \"c\" \"abc\" \"x\" \"bc\" \"foo\" \"nil\" \"abc\" q 42 t 2 121 \"c\" 4) err="
                            ) of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case xat_sec_d2_bad_loop(Dm, Comp, Td, xat_sec_d2_unbound_cases(), xat_sec_d2_names(), 0) of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            case xat_sec_d2_ok_one(Dm, Comp, Td, nil) of
                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                _ ->
                                                    case xat_sec_d2_ok_one(Dm, Comp, Td, true) of
                                                        AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                        _ ->
                                                            case xat_sec_d2_sandbox(Comp, Td) of
                                                                AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                _ ->
                                                                    case xat_sec_d2_xao(maps:get("linker", Cfg, nil), Comp, Td) of
                                                                        AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                                                        _ ->
                                                                            case xat_sec_d3(Dm, Comp, Td) of
                                                                                AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                                                                                _ ->
                                                                                    case xat_sec_par_extra(Dm, Comp, Td) of
                                                                                        AlOr_11 when AlOr_11 =/= nil, AlOr_11 =/= false -> AlOr_11;
                                                                                        _ ->
                                                                                            case xat_sec_slice_user_fn(Dm, Comp, Td) of
                                                                                                AlOr_12 when AlOr_12 =/= nil, AlOr_12 =/= false -> AlOr_12;
                                                                                                _ ->
                                                                                                    case xat_sec_cap(maps:get("cli", Cfg, nil), Comp, Td) of
                                                                                                        AlOr_13 when AlOr_13 =/= nil, AlOr_13 =/= false -> AlOr_13;
                                                                                                        _ ->
                                                                                                            case xat_sec_arity(Dm, Cfg, Comp, Td) of
                                                                                                                AlOr_14 when AlOr_14 =/= nil, AlOr_14 =/= false -> AlOr_14;
                                                                                                                _ ->
                                                                                                                    case xat_sec_shadow(Dm, Comp, Td) of
                                                                                                                        AlOr_15 when AlOr_15 =/= nil, AlOr_15 =/= false -> AlOr_15;
                                                                                                                        _ ->
                                                                                                                            xat_rtfix_run(Dm, Comp, Td)
                                                                                                                    end
                                                                                                            end
                                                                                                    end
                                                                                            end
                                                                                    end
                                                                            end
                                                                    end
                                                            end
                                                    end
                                            end
                                    end
                            end
                    end
            end
    end end),
    xat_dm_stop(Dm),
    case ((is_tuple(Tr) andalso element(1, Tr) =:= al_vec) andalso (al_at(Tr, 0) =:= ok)) of
        true -> al_at(Tr, 1);
        false -> ("Phase9 exception: " ++ al_str(al_at(Tr, 1)))
    end.

%% Return the Phase 10A performance fixture testing `f64`-struct/XMM TCO, `i64-vec`/`f64-vec`, HAMT, tokenization, and swap-TCO register reclaim.
xat_p10_perf_src() ->
    string_join(
        [
            "(struct p10v3 (x f64) (y f64) (z f64))",
            "(def- p10-dot-loop ((n i64) (a p10v3) (b p10v3) (acc f64)) -> f64",
            "  (if (fx<= n 0)",
            "    acc",
            "    (p10-dot-loop (fx- n 1) a b",
            "      (f64+ acc",
            "        (f64+ (f64* (p10v3-x a) (p10v3-x b))",
            "              (f64+ (f64* (p10v3-y a) (p10v3-y b))",
            "                    (f64* (p10v3-z a) (p10v3-z b))))))))",
            "(def- p10-xmm4-loop ((n i64) (x f64) (y f64) (z f64) (acc f64)) -> f64",
            "  (if (fx<= n 0)",
            "    acc",
            "    (p10-xmm4-loop (fx- n 1) x y z (f64+ acc (f64+ x (f64+ y z))))))",
            "(def- p10-scan-tok ((s str) (i i64) (n i64)) -> i64",
            "  (if (fx>= i n)",
            "    i",
            "    (if (fx= (char-code-at s i) 32)",
            "      i",
            "      (p10-scan-tok s (fx+ i 1) n))))",
            "(def- br-tokenize-loop (s i n acc)",
            "  (if (fx>= i n)",
            "    (reverse acc)",
            "    (if (fx= (char-code-at s i) 32)",
            "      (br-tokenize-loop s (fx+ i 1) n acc)",
            "      (let* ((j (p10-scan-tok s i n))",
            "             (tok (sub s i j)))",
            "        (br-tokenize-loop s j n (cons tok acc))))))",
            "(def- p10-swap-tco (a b c n acc)",
            "  (if (fx<= n 0)",
            "    (list a b c acc)",
            "    (let* ((x (+ a 1))",
            "           (y (+ b 2)))",
            "      (p10-swap-tco y x c (- n 1) (+ acc x y)))))",
            "(def p10-run-all ()",
            "  (let* (((va p10v3) (make-p10v3 (f64 1) (f64 2) (f64 3)))",
            "         ((vb p10v3) (make-p10v3 (f64 4) (f64 5) (f64 6)))",
            "         ((va2 p10v3) (p10v3-with-x va (f64 9)))",
            "         ((vz1 p10v3) (make-p10v3 (f64 0) (f64 2) (f64 3)))",
            "         ((vz2 p10v3) (make-p10v3 (f64* (f64 0) (f64 -1)) (f64 2) (f64 3)))",
            "         ((iv0 i64-vec) (i64-vec-make 4 10))",
            "         ((iv1 i64-vec) (i64-vec-from-list '(1 2 3 4)))",
            "         ((iv2 i64-vec) (i64-vec-set iv0 1 25))",
            "         ((iv3 i64-vec) (put iv1 2 99))",
            "         ((fv1 f64-vec) (f64-vec-from-list (list (f64 1) (f64 2) (f64 3) (f64 4))))",
            "         ((fv2 f64-vec) (f64-vec-from-list (list (f64 10) (f64 20) (f64 30) (f64 40))))",
            "         ((fv-add f64-vec) (f64-vec-add fv1 fv2))",
            "         ((fv-mul f64-vec) (f64-vec-mul fv1 fv2))",
            "         ((fv-sc f64-vec) (f64-vec-scale fv1 (f64 3)))",
            "         ((m0 map) (map))",
            "         ((m1 map) (map 'a 10 'b 20))",
            "         (ts \"  alpha   beta gamma  delta \"))",
            "    (list",
            "      (list (vecp va) (len va) (at va 0) (int (at va 1)) (int (at va 2)) (int (at va 3))",
            "            (vecp va2) (int (p10v3-x va2)) (int (p10v3-y va2))",
            "            (equal va (make-p10v3 (f64 1) (f64 2) (f64 3)))",
            "            (equal va va2) (equal vz1 vz2)",
            "            (format-sexp va) (int (p10v3-x va)) (int (p10v3-y va)) (int (p10v3-z va)))",
            "      (f64->int (p10-dot-loop 5000 va vb (f64 0)))",
            "      (f64->int (p10-xmm4-loop 5000 (f64 1) (f64 2) (f64 3) (f64 0)))",
            "      (list (i64-vecp iv0) (i64-vecp '(1 2)) (i64-vec-len iv0)",
            "            (i64-vec-ref iv2 1) (i64-vec-ref iv0 1) (i64-vec-ref iv1 -1)",
            "            (i64-vec-sum iv1) (i64-vec-sum iv2)",
            "            (len iv1) (at iv1 2) (i64-vec-ref iv3 2)",
            "            (equal iv1 (i64-vec-from-list '(1 2 3 4))) (equal iv1 iv3)",
            "            (format-sexp iv1))",
            "      (list (f64->int (f64-vec-sum fv-add))",
            "            (f64->int (f64-vec-sum fv-mul))",
            "            (f64->int (f64-vec-sum fv-sc))",
            "            (f64->int (f64-vec-sum fv1)))",
            "      (list (len m0) (has m0 'a) (get m0 'a)",
            "            (len m1) (has m1 'a) (get m1 'a) (get m1 'b) (has m1 'c) (get m1 'c))",
            "      (br-tokenize-loop ts 0 (len ts) nil)",
            "      (p10-swap-tco 1 2 10 5 0))))"
        ],
        "\n"
    ).

%% Phase 10A: compile and verify performance/TCO-reclaim fixture across -O1, -O2, GC64K, static `ldd`, and `objdump`.
% !caps: (!io !fs !exec)
xat_run_p10a(Comp, Td) ->
    Lp = xat_put_file(Td, "p10_perf.aln", xat_p10_perf_src()),
    Bp1 = xat_path_join(Td, "p10_o1_elf"),
    Bp2 = xat_path_join(Td, "p10_o2_elf"),
    ExpOut = "((t 4 __struct_p10v3 1 2 3 t 9 2 t nil t \"#(__struct_p10v3 1.0 2.0 3.0)\" 1 2 3) 160000 30000 (t nil 4 25 10 4 10 55 4 3 99 t nil \"#<i64-vec:4>\") (110 300 30 10) (0 nil nil 2 t 10 20 nil nil) (\"alpha\" \"beta\" \"gamma\" \"delta\") (10 8 10 60))",
    xat_parity_bins(Comp, Lp, Bp1, Bp2, "p10-run-all", ExpOut, "Phase10A").

%% Assert a subprocess exits non-zero and its combined stdout+stderr contains all required tokens.
% !caps: !exec
xat_expect_fail_tokens(Argv, Toks, Label) ->
    Res = sys_exec(Argv, ""),
    Rc = al_car(Res),
    Comb = (al_car(al_cdr(Res)) ++ al_nth(2, Res)),
    case (Rc =:= 0) of
        true -> (Label ++ " expected non-zero rc, got 0 (out=" ++ xat_trunc(Comb, 180) ++ ")");
        false ->
            Miss = xat_check_all_tokens(Comb, Toks),
            case (Miss =:= nil orelse Miss =:= []) of
                true -> nil;
                false -> (Label ++ " " ++ Miss ++ " in: " ++ xat_trunc(Comb, 200))
            end
    end.

%% Assert a subprocess exits non-zero and its stdout specifically contains all required tokens (for `--json` errors).
% !caps: !exec
xat_expect_fail_stdout_tokens(Argv, Toks, Label) ->
    Res = sys_exec(Argv, ""),
    Rc = al_car(Res),
    Out = al_car(al_cdr(Res)),
    Err = al_nth(2, Res),
    case (Rc =:= 0) of
        true -> (Label ++ " expected non-zero rc, got 0 (out=" ++ xat_trunc(Out, 180) ++ ")");
        false ->
            Miss = xat_check_all_tokens(Out, Toks),
            case (Miss =:= nil orelse Miss =:= []) of
                true -> nil;
                false -> (Label ++ " " ++ Miss ++ " in stdout: " ++ xat_trunc(Out, 200) ++ " stderr: " ++ xat_trunc(Err, 120))
            end
    end.

%% Assert a subprocess exits 0 and its stdout contains all required tokens.
% !caps: !exec
xat_expect_ok_tokens(Argv, Toks, Label) ->
    xat_bind_ok(
        ok(out, err),
        xat_exec_check(Argv, "", Label),
        begin
            Miss = xat_check_all_tokens(out, Toks),
            case (Miss =:= nil orelse Miss =:= []) of
                true -> nil;
                false -> (Label ++ " " ++ Miss ++ " in stdout: " ++ xat_trunc(out, 200))
            end
        end
    ).

%% Assert a subprocess exits 0 and its trimmed stdout matches an exact expected string.
% !caps: !exec
xat_expect_ok_exact(Argv, Exp, Label) ->
    xat_bind_ok(
        ok(out, err),
        xat_exec_check(Argv, "", Label),
        begin
            Got = xat_trim(out),
            case (Got =:= Exp) of
                true -> nil;
                false -> (Label ++ " mismatch got=" ++ xat_trunc(Got, 160) ++ " exp=" ++ Exp)
            end
        end
    ).

%% Phase 10B: verify `requires`/`ensures` contracts are stripped at `-O2` and enforced under `--check-contracts` (even if user shadows `error`).
% !caps: (!fs !exec)
xat_run_p10b(CliBin, Comp, Td) ->
    BO2 = xat_path_join(Td, "p10_con_o2"),
    BChk = xat_path_join(Td, "p10_con_chk"),
    Lp = xat_put_file(
        Td,
        "p10_contracts.aln",
        string_join(
            [
                "(def error (message) -1)",
                "(def clamp (x lo hi)",
                "  (requires (<= lo hi))",
                "  (ensures (and (>= result lo) (<= result hi)))",
                "  (if (< x lo) lo (if (> x hi) hi x)))",
                "(def bad-ens (x)",
                "  (ensures (> result 100))",
                "  (+ x 1))"
            ],
            "\n"
        )
    ),
    xat_checks(
        begin
            {values, Ok1, Out1, Err1} = xat_exec_check(
                [CliBin, "--compiler", Comp, "--file", Lp, "-O2", "--bin", BO2],
                "",
                "Phase10B build -O2"
            ),
            case al_truthy(Ok1) of
                true -> nil;
                false -> Out1
            end
        end,
        a__exact(BO2("--call", "clamp", "--args", "(5 1 10)"), "5", "Phase10B -O2 valid clamp"),
        a__exact(BO2("--call", "clamp", "--args", "(5 10 1)"), "10", "Phase10B -O2 stripped requires"),
        begin
            {values, Ok2, Out2, Err2} = xat_exec_check(
                [CliBin, "--compiler", Comp, "--file", Lp, "--check-contracts", "--bin", BChk],
                "",
                "Phase10B build --check-contracts"
            ),
            case al_truthy(Ok2) of
                true -> nil;
                false -> Out2
            end
        end,
        a__exact(BChk("--call", "clamp", "--args", "(5 1 10)"), "5", "Phase10B chk valid clamp"),
        a__fail(
            BChk("--call", "clamp", "--args", "(5 10 1)"),
            ("Contract violation: requires in clamp")(),
            "Phase10B chk requires"
        ),
        a__fail(
            BChk("--call", "bad-ens", "--args", "(5)"),
            ("Contract violation: ensures in bad-ens")(),
            "Phase10B chk ensures"
        )
    ).

%% Phase 10C: verify static `--caps` enforcement (`none`, `io`, `fs-ro`, `fs`, `exec`) on the CLI.
% !caps: (!fs !exec)
xat_run_p10c(CliBin, Comp, Td) ->
    PPure = xat_put_file(Td, "p10_pure.aln", "(def p10-pure-ans () 42)\n"),
    PFsro = xat_put_file(Td, "p10_cap_fsro.aln", "(def p10-read-cfg (p) !fs-ro (read-file p))\n"),
    PIo = xat_put_file(Td, "p10_cap_io.aln", "(def p10-say-hi () !io (print \"hi\"))\n"),
    PExec = xat_put_file(Td, "p10_cap_exec.aln", "(def p10-run-cmd () !exec (sys-exec (list \"true\") \"\"))\n"),
    OutB = xat_path_join(Td, "p10_cap_out"),
    xat_checks(
        a__ok(
            CliBin("--compiler", Comp, "--file", PPure, "--caps", "none", "--bin", OutB),
            nil,
            "Phase10C pure --caps none"
        ),
        a__fail(
            CliBin("--compiler", Comp, "--file", PFsro, "--caps", "none", "--bin", OutB),
            ("Capability error")("fs-ro"),
            "Phase10C fs-ro rejected by none"
        ),
        a__fail(
            CliBin("--compiler", Comp, "--file", PFsro, "--caps", "io", "--bin", OutB),
            ("Capability error")("fs-ro"),
            "Phase10C fs-ro rejected by io"
        ),
        a__ok(
            CliBin("--compiler", Comp, "--file", PFsro, "--caps", "fs-ro", "--bin", OutB),
            nil,
            "Phase10C fs-ro accepted by fs-ro"
        ),
        a__ok(
            CliBin("--compiler", Comp, "--file", PFsro, "--caps", "fs", "--bin", OutB),
            nil,
            "Phase10C fs-ro accepted by fs"
        ),
        a__fail(
            CliBin("--compiler", Comp, "--file", PIo, "--caps", "none", "--bin", OutB),
            ("Capability error")("io"),
            "Phase10C io rejected by none"
        ),
        a__ok(
            CliBin("--compiler", Comp, "--file", PIo, "--caps", "io", "--bin", OutB),
            nil,
            "Phase10C io accepted by io"
        ),
        a__fail(
            CliBin("--compiler", Comp, "--file", PExec, "--caps", "io,fs", "--bin", OutB),
            ("Capability error")("exec"),
            "Phase10C exec rejected by io,fs"
        )
    ).

%% Phase 10D: verify W^X `xa-jit-sandbox` return values, fuel/memory limits, capability denial, error handling, and recovery under GC64K.
% !caps: (!fs !exec)
xat_run_p10d(Comp, Td) ->
    ExpSb = "(#(ok 42) #(err \"Sandbox fuel limit exceeded\") #(err \"Sandbox memory limit exceeded\") #(err \"Capability error in bad: requires !fs-ro (functions are pure by default; annotate !fs-ro if intended)\") #(err \"boom-msg\") #(ok 42))",
    Lp = xat_put_file(
        Td,
        "p10_sb.aln",
        string_join(
            [
                "(def p10-run-sb () !jit",
                "  (list",
                "    (xa-jit-sandbox '((def sb-ok (x) (+ x 2))) \"sb-ok\" '(40) \"none\" 1048576 100000)",
                "    (xa-jit-sandbox '((def sb-inf (n) (sb-inf (+ n 1)))) \"sb-inf\" '(0) \"none\" 1048576 200)",
                "    (xa-jit-sandbox '((def sb-oom (n acc) (if (<= n 0) acc (sb-oom (- n 1) (cons n acc))))) \"sb-oom\" '(500 nil) \"none\" 4096 100000)",
                "    (xa-jit-sandbox '((def bad (p) (read-file p))) \"bad\" '(\"/etc/hosts\") \"none\" 1048576 100000)",
                "    (xa-jit-sandbox '((def sb-boom () (error \"boom-msg\"))) \"sb-boom\" nil \"none\" 1048576 100000)",
                "    (xa-jit-sandbox '((def sb-ok2 (x) (* x 6))) \"sb-ok2\" '(7) \"none\" 1048576 100000)))"
            ],
            "\n"
        )
    ),
    xat_first_err(
        [
            xat_cmd_call_ok(Comp, "--jit-aln", Lp, "p10-run-sb", ExpSb, "Phase10D sandbox JIT"),
            xat_expect_ok_exact(
                [Comp, "--gc-size", "65536", "--jit-aln", Lp, "--call", "p10-run-sb"],
                ExpSb,
                "Phase10D sandbox JIT GC64K"
            )
        ]
    ).

%% Phase 10E daemon check: start the warm compile daemon, build with `--fast --json`, run the binary, and stop the daemon.
% !caps: (!fs !exec)
xat_run_p10e_daemon(CliBin, Comp, PPure, Td) ->
    Ddir = xat_path_join(Td, "daemon"),
    FastElf = xat_path_join(Td, "p10_fast_elf"),
    _Mk = sys_mkdir(Ddir),
    case xat_expect_ok_tokens(
        [CliBin, "--compiler", Comp, "--daemon-start", "--daemon-dir", Ddir, "--json"],
        ["\"ok\":true"],
        "Phase10E daemon-start"
    ) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            begin
                EFast = xat_first_err(
                    [
                        xat_expect_ok_tokens(
                            [CliBin, "--fast", "--daemon-dir", Ddir, "--file", PPure, "--bin", FastElf, "--json"],
                            ["\"ok\":true", "\"backend\":\"daemon\""],
                            "Phase10E --fast"
                        ),
                        xat_call_ok(FastElf, "p10-pure-ans", "42", "Phase10E fast elf run")
                    ]
                ),
                EStop = xat_expect_ok_tokens(
                    [CliBin, "--daemon-stop", "--daemon-dir", Ddir, "--json"],
                    ["\"ok\":true"],
                    "Phase10E daemon-stop"
                ),
                case (not (EFast =:= nil orelse EFast =:= [])) of
                    true -> EFast;
                    false -> EStop
                end
            end
    end.

%% Verify warm daemon resolves relative paths per client CWD, rejects aliased outputs, preserves binaries on failed builds, and detects compiler replacement.
% !caps: !exec
xat_check_daemon_client_isolation(Cli, Comp, Td) ->
    Script = string_join(
        [
            "set -eu",
            "cli=$(readlink -f -- \"$1\"); comp=$(readlink -f -- \"$2\"); cd \"$3\"",
            "root=$PWD/daemon-isolation; mkdir -p \"$root/a\" \"$root/b\"",
            "cp -- \"$comp\" \"$root/compiler\"",
            "export PATH=/usr/bin:/bin",
            "trap '\"$cli\" --daemon-stop --daemon-dir \"$root/daemon\" >/dev/null 2>&1 || true' EXIT",
            "printf '%s\\n' '(def answer () 11)' > \"$root/a/input.aln\"",
            "printf '%s\\n' '(def answer () 22)' > \"$root/b/input.aln\"",
            "(cd \"$root/a\" && \"$cli\" --compiler \"$root/compiler\" --daemon-start --daemon-dir \"$root/daemon\")",
            "cd \"$root/b\"",
            "build() { \"$cli\" --compiler \"$root/compiler\" --daemon-dir \"$root/daemon\" --json \"$@\"; }",
            "build --file input.aln --bin direct --fast > fast.json",
            "grep -F '\"backend\":\"daemon\"' fast.json",
            "[ \"$(./direct --call answer)\" = 22 ]",
            "printf '%s\\n' input.aln > ../manifest",
            "build --aln-manifest ../manifest --bin warm --fast > fast.json",
            "grep -F '\"backend\":\"daemon\"' fast.json",
            "build --aln-manifest ../manifest --bin cold",
            "[ \"$(./warm --call answer)\" = \"$(./cold --call answer)\" ]",
            "cp -- warm original",
            "ln -- input.aln alias",
            "if build --file input.aln --bin alias; then exit 1; fi",
            "grep -Fx '(def answer () 22)' input.aln",
            "printf '%s\\n' '(def incomplete (' > input.aln",
            "if build --file input.aln --bin warm; then exit 1; fi",
            "cmp -- original warm",
            "if build --file input.aln --bin warm --fast; then exit 1; fi",
            "cmp -- original warm",
            "printf '%s\\n' '(def answer () 33)' > input.aln",
            "cp -- \"$comp\" ../replacement; mv -T -- ../replacement ../compiler",
            "if build --daemon-start; then exit 1; fi",
            "build --file input.aln --bin warm --fast > fast.json",
            "grep -F '\"backend\":\"x86-64\"' fast.json",
            "[ \"$(./warm --call answer)\" = 33 ]"
        ],
        "\n"
    ),
    Res = sys_exec(["/bin/sh", "-c", Script, "_", Cli, Comp, Td], ""),
    case (al_car(Res) =:= 0) of
        true -> nil;
        false -> ("daemon client isolation: " ++ al_car(al_cdr(Res)) ++ al_nth(2, Res))
    end.

%% Verify daemon CLI clients time out cleanly against a stalled peer socket without deleting the socket.
% !caps: (!fs !exec)
xat_check_daemon_client_deadline(Cli, Comp, Td) ->
    Source = xat_put_file(
        Td,
        "daemon-delayed-peer.aln",
        ("(def delayed (path) (!net !exec)\n" ++ "  (let* ((listener (unix-listen path))\n" ++ "         (first (unix-accept listener))\n" ++ "         (_ping (unix-read-line-bounded first 128 2000))\n" ++ "         (second (unix-accept listener))\n" ++ "         (_quit (unix-read-line-bounded second 128 2000)))\n" ++ "    (sys-exec (list \"/bin/sleep\" \"4\") \"\")\n" ++ "    (unix-close second) (unix-close first) (unix-close listener)))\n")
    ),
    Peer = xat_path_join(Td, "daemon-delayed-peer"),
    Script = string_join(
        [
            "set -eu",
            "mkdir -m 700 -- \"$3\"",
            "\"$2\" --call delayed --arg \"$3/alien.sock\" >/dev/null 2>&1 & peer=$!",
            "trap 'kill \"$peer\" 2>/dev/null || true; wait \"$peer\" 2>/dev/null || true' EXIT",
            "i=0; until [ -S \"$3/alien.sock\" ]; do [ \"$i\" -lt 100 ]; i=$((i+1)); sleep 0.02; done",
            "/usr/bin/timeout 3s \"$1\" --daemon-status --daemon-dir \"$3\" --json > \"$3/reply\"",
            "grep -F '\"running\":false' \"$3/reply\"",
            "rc=0; /usr/bin/timeout 3s \"$1\" --daemon-stop --daemon-dir \"$3\" --json > \"$3/reply\" || rc=$?",
            "[ \"$rc\" = 1 ]",
            "grep -F 'RPC deadline' \"$3/reply\"",
            "[ -S \"$3/alien.sock\" ]"
        ],
        "\n"
    ),
    case xat_compile_elf(
        Comp,
        "xa-compile-air-m4b-elf-packed",
        Source,
        Peer,
        "daemon client deadline fixture"
    ) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            begin
                Res = sys_exec(["/bin/sh", "-c", Script, "_", Cli, Peer, xat_path_join(Td, "daemon-delayed")], ""),
                case (al_car(Res) =:= 0) of
                    true -> nil;
                    false -> ("daemon client deadline: " ++ al_car(al_cdr(Res)) ++ al_nth(2, Res))
                end
            end
    end.

%% Verify atomic CLI build artifact publication rejects input-aliasing outputs, preserves prior binaries on compiler failure, and creates nested output dirs.
% !caps: (!io !fs-ro !fs-rw !exec)
xat_check_build_publication(Cli, Comp, Td) ->
    Script = string_join(
        [
            "set -eu",
            "cli=$(readlink -f -- \"$1\"); comp=$(readlink -f -- \"$2\"); cd \"$3\"",
            "mkdir -m 700 build-publication; cd build-publication",
            "export PATH=/usr/bin:/bin",
            "cp -- \"$comp\" compiler",
            "printf '%s\\n' '(def answer () 42)' > input.aln",
            "printf '%s\\n' input.aln > manifest",
            "printf '%s\\n' '(module helper (export value) (def value () 42))' > helper.aln",
            "printf '%s\\n' '(import helper)' '(def answer () (value))' > importer.aln",
            "build() { \"$cli\" --compiler ./compiler --json \"$@\"; }",
            "reject() { if build \"$@\" > reply; then exit 1; fi; grep -F alias reply; }",
            "reject --file input.aln --bin compiler",
            "reject --aln-manifest manifest --bin manifest",
            "reject --file importer.aln --bin helper.aln",
            "cmp -- \"$comp\" compiler",
            "build --file input.aln --bin result",
            "[ \"$(./result --call answer)\" = 42 ]",
            "cp -- result original",
            "printf '%s\\n' '(def answer () 43)' > input.aln",
            "printf '%s\\n' '#!/bin/sh' 'exit 1' > broken-compiler",
            "chmod +x broken-compiler",
            "if build --compiler ./broken-compiler --file input.aln --bin result; then exit 1; fi",
            "cmp -- original result",
            "build --file input.aln --xao-cache cache --bin new/nested/app",
            "[ \"$(new/nested/app --call answer)\" = 43 ]"
        ],
        "\n"
    ),
    Res = sys_exec(["/bin/sh", "-c", Script, "_", Cli, Comp, Td], ""),
    case (al_car(Res) =:= 0) of
        true -> nil;
        false -> ("build artifact publication: " ++ al_car(al_cdr(Res)) ++ al_nth(2, Res))
    end.

%% Phase 10E: verify `--json` diagnostics, `--setup-git-diff --dry-run`, removal of legacy `--*-lisp*` flags, daemon lifecycle, and build publication.
% !caps: (!io !fs !exec)
xat_run_p10e(CliBin, Comp, Td) ->
    PPure = xat_path_join(Td, "p10_pure.aln"),
    PFsro = xat_path_join(Td, "p10_cap_fsro.aln"),
    PTerr = xat_put_file(
        Td,
        "p10_type_err.aln",
        "(defun p10-te ((n i64)) -> i64 n)\n(defun xa-cli-main () (p10-te \"bad\"))\n"
    ),
    OutB = xat_path_join(Td, "p10_json_elf"),
    xat_checks(
        a__ok(
            CliBin("--compiler", Comp, "--file", PPure, "--bin", OutB, "--json"),
            ("\"ok\":true")("\"stage\":\"compile\""),
            "Phase10E --json compile"
        ),
        a__fail_out(
            CliBin("--compiler", Comp, "--file", PTerr, "--json"),
            ("\"ok\":false")("\"kind\":\"type_error\""),
            "Phase10E --json type_error"
        ),
        a__fail_out(
            CliBin("--compiler", Comp, "--file", PFsro, "--caps", "none", "--json"),
            ("\"ok\":false")("\"kind\":\"capability_error\""),
            "Phase10E --json capability_error"
        ),
        a__ok(
            CliBin("--setup-git-diff", "py", "--dry-run", "--json"),
            ("\"ok\":true")("diff.alien.textconv", "\"attr\":\"*.aln diff=alien\""),
            "Phase10E --setup-git-diff --dry-run --json"
        ),
        a__fail(
            CliBin("--lisp-file-arg", PPure),
            ("unknown argument")(),
            "Phase10E CLI rejects removed --lisp-file-arg"
        ),
        a__fail(
            CliBin("--lisp-manifest", PPure),
            ("unknown argument")(),
            "Phase10E CLI rejects removed --lisp-manifest"
        ),
        a__fail(
            CliBin("--jit-lisp", PPure),
            ("unknown argument")(),
            "Phase10E CLI rejects removed --jit-lisp"
        ),
        a__fail(
            Comp("--call", "xa-compile-air-m4b-elf-packed", "--lisp-file-arg", PPure),
            ("unknown option")(),
            "Phase10E runtime rejects removed --lisp-file-arg"
        ),
        a__fail(
            Comp("--call", "xa-compile-air-m4b-elf-packed", "--lisp-manifest", PPure),
            ("unknown option")(),
            "Phase10E runtime rejects removed --lisp-manifest"
        ),
        a__fail(
            Comp("--jit-lisp", PPure),
            ("unknown option")(),
            "Phase10E runtime rejects removed --jit-lisp"
        ),
        xat_run_p10e_daemon(CliBin, Comp, PPure, Td),
        xat_check_daemon_client_isolation(CliBin, Comp, Td),
        xat_check_daemon_client_deadline(CliBin, Comp, Td),
        xat_check_build_publication(CliBin, Comp, Td)
    ).

%% Verify compiler safety binary outputs for lexical shadowing, conditional `bind`, nested slice bounds, string bounds, and fixnum traps.
% !caps: !exec
xat_check_compiler_safety_output(Bin, Extra) ->
    xat_first_err(
        [
            xat_expect_ok_exact(
                ([Bin, "--call", "safe-calls"] ++ Extra),
                "(11 12 13 (15 nil) 17 19)",
                "compiler lexical binding parity"
            ),
            xat_expect_ok_exact(
                ([Bin, "--call", "safe-values"] ++ Extra),
                "((nil nil) (1 2) (nil nil) (5 6))",
                "conditional bind result counts"
            ),
            xat_expect_ok_exact(
                ([Bin, "--call", "safe-slices"] ++ Extra),
                "(\"cd\" \"cd\" cd t 32)",
                "nested slice parity"
            ),
            xat_expect_fail_tokens(
                ([Bin, "--call", "nested-slice", "--args", "(5)"] ++ Extra),
                ["out of bounds"],
                "nested slice uses view bounds"
            ),
            xat_expect_ok_exact(
                ([Bin, "--call", "safe-strings", "--args", "(\"abc\" -1)"] ++ Extra),
                "(\"c\" \"c\" 99 3)",
                "compiler string access parity"
            ),
            xat_expect_fail_tokens(
                ([Bin, "--call", "safe-strings", "--args", "(\"abc\" 3)"] ++ Extra),
                ["out of bounds"],
                "native string bounds check"
            ),
            xat_expect_fail_tokens(
                ([Bin, "--call", "fixed-operand", "--args", "(\"abc\")"] ++ Extra),
                ["Expected integer"],
                "native fixnum operand check"
            )
        ]
    ).

%% Compile and run the compiler lexical-binding, slice-view, and native bounds/fixnum safety suite across -O1/-O2/GC64K.
% !caps: (!fs !exec)
xat_run_compiler_safety(Comp, Td) ->
    Bin1 = xat_path_join(Td, "compiler-safety-o1"),
    Bin2 = xat_path_join(Td, "compiler-safety-o2"),
    Input = xat_put_file(
        Td,
        "compiler-safety.aln",
        string_join(
            [
                "(def not (x) (if (eq x 'sentinel) t (if x nil t)))",
                "(def pair-values (x) (values x x))",
                "(def module-predicate () (if (not 'sentinel) 11 0))",
                "(def local-predicate () (let ((not (lambda (x) t))) (if (not t) 12 0)))",
                "(def scalar-call () (let ((cons (lambda (x y) (list y x)))) (car (cons 0 13))))",
                "(def bound-producer () (let ((pair-values (lambda (x) x))) (bind (a b) (pair-values 15) (list a b))))",
                "(def matching (__xm_1) (match 0 (0 __xm_1) (_ nil)))",
                "(def alias-call (target) (let ((alias target)) (alias)))",
                "(def safe-calls () (list (module-predicate) (local-predicate) (scalar-call) (bound-producer) (matching 17) (alias-call (lambda () 19))))",
                "(def safe-strings (s i) (list (string-ref s i) (funcall string-ref s i) (char-code (string-ref s i)) (string-length s)))",
                "(def conditional-values (else) (cond (else (values 1 2))))",
                "(def case-values (key) (case key (1 (values 3 4)) (otherwise (values 5 6))))",
                "(def safe-values ()",
                "  (list (bind (a b) (conditional-values nil) (list a b))",
                "        (bind (a b) (conditional-values t) (list a b))",
                "        (bind (a b) (case-values 0) (list a b))",
                "        (bind (a b) (case-values 'otherwise) (list a b))))",
                "(def nested-slice (end) (slice-to-string (slice (slice \"abcdef\" 1 5) 1 end)))",
                "(def safe-slices ()",
                "  (let* ((outer (slice \"abcdef\" 1 5)) (inner (slice outer 1 3)))",
                "    (list (slice-to-string inner) (str inner) (sym inner) (slice-eq inner \"cd\")",
                "          (get (map (slice \"xxcdxx\" 2 4) 32) inner))))",
                "(def fixed-operand (x) (fx+ x 0))"
            ],
            "\n"
        )
    ),
    case xat_compile_elf(Comp, "xa-compile-air-m4b-elf-packed", Input, Bin1, "compiler safety -O1") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xat_compile_elf(Comp, "xa-compile-air-m4b-elf-o2", Input, Bin2, "compiler safety -O2") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xat_check_compiler_safety_output(Bin1, nil) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case xat_check_compiler_safety_output(Bin2, nil) of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case xat_check_compiler_safety_output(Bin1, ["--gc-size", "65536"]) of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            xat_check_compiler_safety_output(Bin2, ["--gc-size", "65536"])
                                    end
                            end
                    end
            end
    end.

%% Return fixture testing captured slices outliving actor exit, `mmap-file` truncation snapshots, Unix socket ownership/generations, and BigInt multiply fuel.
xat_native_runtime_safety_src() ->
    string_join(
        [
            "(def captured-worker (parent) !actors",
            "  (let* ((owned (cat \"pref\" \"ix-abc\"))",
            "         (view (slice owned (- (len owned) 3) (len owned)))",
            "         (through-vector (vec (lambda () (slice-to-string view))))",
            "         (child (spawn (lambda ()",
            "                          (progn (recv)",
            "                                 (send parent",
            "                                   (list (slice-to-string view)",
            "                                         (funcall (at through-vector 0))))))",
            "                       nil)))",
            "    (send parent child)",
            "    (recv)))",
            "",
            "(def actor-lifetime () !actors",
            "  (let* ((parent (self))",
            "         (origin (spawn captured-worker (list parent)))",
            "         (_watch (monitor origin))",
            "         (child (recv))",
            "         (_release (send origin 'done))",
            "         (exit-note (recv)))",
            "    (if (eq (car exit-note) 'down)",
            "      (progn (send child 'read) (cdr (recv-timeout 2000)))",
            "      nil)))",
            "",
            "(def file-snapshot (path) !fs",
            "  (write-file path \"snapshot\")",
            "  (let ((previous (mmap-file path)))",
            "    (write-file path \"\")",
            "    (let ((result (list previous (len (mmap-file path)))))",
            "      (sys-unlink path)",
            "      result)))",
            "",
            "(def sockets (path) (!net !fs)",
            "  (let* ((first (unix-listen path))",
            "         (mode (fxand (nth 2 (sys-stat path)) 511))",
            "         (occupied (unix-listen path))",
            "         (client (unix-connect path))",
            "         (server (unix-accept first))",
            "         (sent (unix-write-bounded client (cat \"hello\" (bytes-byte 10) \"partial\") 1000))",
            "         (payload (unix-read-line-bounded server 5 1000))",
            "         (_closed-client (unix-close client))",
            "         (partial (unix-read-line-bounded server 8 1000))",
            "         (_closed-server (unix-close server))",
            "         (closed (unix-close first))",
            "         (stale-path (unix-listen path))",
            "         (_unlinked (sys-unlink path))",
            "         (second (unix-listen path))",
            "         (stale-handle (unix-close first)))",
            "    (unix-close second)",
            "    (sys-unlink path)",
            "    (list mode occupied closed stale-path (not (eq first second)) stale-handle sent payload partial)))",
            "",
            "(def product-fuel () !jit",
            "  (let ((forms '((def multiply (a b) (* a b))))",
            "        (args '(18446744073709551617 18446744073709551617)))",
            "    (list",
            "      (at (xa-jit-sandbox forms \"multiply\" args \"none\" 1048576 3) 0)",
            "      (at (xa-jit-sandbox forms \"multiply\" args \"none\" 1048576 100) 0))))"
        ],
        "\n"
    ).

%% Run the native runtime safety checks under 64KB GC for actor slice lifetimes, file snapshots, and Unix sockets.
% !caps: !exec
xat_check_native_runtime_safety(Bin, Scratch) ->
    Flags = [Bin, "--gc-size", "65536", "--call"],
    xat_first_err(
        [
            xat_expect_ok_exact(
                (Flags ++ ["actor-lifetime"]),
                "(\"abc\" \"abc\")",
                "captured actor slices survive parent exit"
            ),
            xat_expect_ok_exact(
                (Flags ++ ["file-snapshot", "--arg", xat_path_join(Scratch, "snapshot.txt")]),
                "(\"snapshot\" 0)",
                "file snapshots survive truncation"
            ),
            xat_expect_ok_exact(
                (Flags ++ ["sockets", "--arg", xat_path_join(Scratch, "native.sock")]),
                "(384 nil t nil t nil t \"hello\" nil)",
                "Unix listener ownership, handle generations and bounded framing"
            )
        ]
    ).

%% Compile and verify native runtime safety at -O1/-O2 plus sandbox BigInt multiply fuel metering.
% !caps: (!fs !exec)
xat_run_native_runtime_safety(Comp, Td) ->
    Input = xat_put_file(Td, "native-runtime-safety.aln", xat_native_runtime_safety_src()),
    Bin1 = xat_path_join(Td, "native-runtime-safety-o1"),
    Bin2 = xat_path_join(Td, "native-runtime-safety-o2"),
    case xat_compile_elf(Comp, "xa-compile-air-m4b-elf-packed", Input, Bin1, "native runtime safety -O1") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xat_compile_elf(Comp, "xa-compile-air-m4b-elf-o2", Input, Bin2, "native runtime safety -O2") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xat_check_native_runtime_safety(Bin1, Td) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case xat_check_native_runtime_safety(Bin2, Td) of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    xat_cmd_call_ok(
                                        Comp,
                                        "--jit-aln",
                                        Input,
                                        "product-fuel",
                                        "(err ok)",
                                        "sandbox BigInt multiply charges fuel"
                                    )
                            end
                    end
            end
    end.

%% Phase 10: run Proposals 1-5 (10A perf/TCO, 10B contracts + compiler/runtime safety, 10C caps, 10D W^X sandbox, 10E agent DX/daemon).
% !caps: (!io !fs !exec)
xat_run_phase10(Cfg, Td) ->
    T0 = sys_time_ns(),
    Comp = maps:get("compiler", Cfg, nil),
    CliBin = maps:get("cli", Cfg, nil),
    case ((CliBin =:= "") orelse al_null(xat_stat_exists(CliBin))) of
        true -> ("Phase10 missing alien CLI binary: " ++ CliBin);
        false ->
            xat_bind_err(
                e10a('gc-n'),
                xat_run_p10a(Comp, Td),
                case xat_run_p10b(CliBin, Comp, Td) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        case xat_run_compiler_safety(Comp, Td) of
                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                            _ ->
                                case xat_run_native_runtime_safety(Comp, Td) of
                                    AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                    _ ->
                                        case xat_run_p10c(CliBin, Comp, Td) of
                                            AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                            _ ->
                                                case xat_run_p10d(Comp, Td) of
                                                    AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                                    _ ->
                                                        case xat_run_p10e(CliBin, Comp, Td) of
                                                            AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                            _ ->
                                                                xat_pass(
                                                                    T0,
                                                                    "Phase 10",
                                                                    ("f64-struct+xmm-TCO + i64/f64-vec + HAMT + TCO-reclaim(-O1==-O2==GC64K(" ++ al_str('gc-n') ++ ")) + " ++ "contracts + caps + W^X sandbox(6) + DX(--json/git-diff/daemon) OK")
                                                                )
                                                        end
                                                end
                                        end
                                end
                        end
                end
            )
    end.

%% Return the Phase 11A fixture testing `RAW_I64_STRUCT` (incl. BigInt fields), `mmap-file` parity, and SSE2 `f64-vec` ops across lengths 0..17.
xat_p11_simd_i64_src() ->
    string_join(
        [
            "(struct p11span (lo i64) (hi i64))\n(def- p11-dyn ((x any)) -> any x)",
            "(def- p11-seq-list ((i i64) (n i64) (base f64) (acc list)) -> list",
            "  (if (fx>= i n)",
            "    (reverse acc)",
            "    (p11-seq-list (fx+ i 1) n base (cons (f64+ base (f64 i)) acc))))",
            "(def- p11-check-simd-len ((n i64))",
            "  (let* ((xs (p11-seq-list 0 n (f64 1) nil))",
            "         (ys (p11-seq-list 0 n (f64 2) nil))",
            "         (fx (f64-vec-from-list xs))",
            "         (fy (f64-vec-from-list ys))",
            "         (fd (f64-vec-dot fx fy))",
            "         (fa (f64-vec-add fx fy))",
            "         (fm (f64-vec-mul fx fy))",
            "         (fs (f64-vec-scale fx (f64 3)))",
            "         (fxp (f64-vec-axpy (f64 2) fx fy)))",
            "    (list (f64-vec-len fx)",
            "          (f64->int fd)",
            "          (f64->int (f64-vec-sum fx))",
            "          (f64->int (f64-vec-sum fa))",
            "          (f64->int (f64-vec-sum fm))",
            "          (f64->int (f64-vec-sum fs))",
            "          (f64->int (f64-vec-sum fxp)))))",
            "(def p11-run-a () !fs-ro",
            "  (let* ((s0 (make-p11span 10 20))",
            "         (s1 (p11span-with-lo s0 99))",
            "         (s2 (p11span-with-hi s0 42))",
            "         (sb (put (p11-dyn s0) 1 \"str\"))",
            "         (tn (+ 1152921504606846976 9876543210))",
            "         (tbig (+ tn 1234567))",
            "         (st (make-p11span tn tbig))",
            "         (mf (mmap-file \"Makefile\"))",
            "         (rf (read-file \"Makefile\"))",
            "         (sl (slice mf 0 16)))",
            "    (list",
            "      (list (vecp s0) (p11span-p s0) (len s0)",
            "            (at s0 0) (at s0 1) (at s0 2)",
            "            (p11span-lo s1) (p11span-hi s2) (p11span-p s1) (at s0 1)",
            "            (vecp sb) (len sb) (at sb 0) (at sb 1) (at sb 2)",
            "            (equal s0 (make-p11span 10 20)) (equal s0 s1) (equal s0 sb)",
            "            (format-sexp s0) (format-sexp sb)",
            "            (> tn 1152921504606846976)",
            "            (= (p11span-lo st) tn) (= (p11span-hi st) tbig)",
            "            (= (at st 1) tn) (= (at st 2) tbig)",
            "            (equal st (make-p11span tn tbig)))",
            "      (list (equal mf rf) (= (len mf) (len rf)) (> (len mf) 100)",
            "            (equal (sub mf 0 16) (sub rf 0 16))",
            "            (len sl) (equal (str sl) (sub rf 0 16)))",
            "      (list (p11-check-simd-len 0)",
            "            (p11-check-simd-len 1)",
            "            (p11-check-simd-len 3)",
            "            (p11-check-simd-len 8)",
            "            (p11-check-simd-len 17)))))"
        ],
        "\n"
    ).

%% Phase 11A: verify SSE2 SIMD, `RAW_I64_STRUCT`, and `mmap-file` across -O1, -O2, GC64K, `ldd`, and `objdump`.
% !caps: (!io !fs !exec)
xat_run_p11a(Comp, Td) ->
    Lp = xat_put_file(Td, "p11_simd_i64.aln", xat_p11_simd_i64_src()),
    Bp1 = xat_path_join(Td, "p11_a_o1_elf"),
    Bp2 = xat_path_join(Td, "p11_a_o2_elf"),
    ExpOut = "((t t 3 __struct_p11span 10 20 99 42 t 10 t 3 __struct_p11span \"str\" 20 t nil nil \"#(__struct_p11span 10 20)\" \"#(__struct_p11span \\\"str\\\" 20)\" t t t t t t) (t t t t 16 t) ((0 0 0 0 0 0 0) (1 2 1 3 2 3 4) (3 20 6 15 20 18 21) (8 240 36 80 240 108 116) (17 1938 153 323 1938 459 476)))",
    xat_parity_bins(Comp, Lp, Bp1, Bp2, "p11-run-a", ExpOut, "Phase11A").

%% Return the Phase 11B fixture exercising recursive ADTs (`Expr`, `Opt`), exhaustive `match`, `decreases` contracts, and `t`-shadowing.
xat_p11_adt_src() ->
    string_join(
        [
            "(data Expr (Lit (n i64)) (Add (a Expr) (b Expr)) (Neg (e Expr)))",
            "(data Opt (None) (Some (val i64)))",
            "(def eval-expr ((e Expr)) -> i64",
            "  (match e",
            "    ((Lit n) n)",
            "    ((Add a b) (+ (eval-expr a) (eval-expr b)))",
            "    ((Neg x) (- 0 (eval-expr x)))))",
            "(def opt-or ((o Opt) (d i64)) -> i64",
            "  (match o",
            "    (None d)",
            "    ((Some v) v)))",
            "(def sum-to ((n i64)) -> i64",
            "  (requires (>= n 0))",
            "  (decreases n)",
            "  (ensures (>= result 0))",
            "  (if (= n 0) 0 (+ n (sum-to (- n 1)))))",
            "(def t-shadow-len ((t str)) -> i64 (len t))",
            "(def run-p11-adt ()",
            "  (let ((e (Add (Lit 5) (Neg (Lit 2)))))",
            "    (list",
            "      (expr-p e)",
            "      (add-p e)",
            "      (lit-n (add-a e))",
            "      (eval-expr e)",
            "      (and (opt-p (None)) (and (none-p (None)) (and (some-p (Some 9)) (= (t-shadow-len \"ok\") 2))))",
            "      (opt-or (Some 9) 77)",
            "      (opt-or (None) 77)",
            "      (sum-to 10))))"
        ],
        "\n"
    ).

%% Phase 11B: verify ADT/`match` at -O1/-O2, `--check-contracts` violation trapping, and 3 compile-time match errors (non-exhaustive, dup, arity).
% !caps: (!fs !exec)
xat_run_p11b(CliBin, Comp, Td) ->
    Lp = xat_put_file(Td, "p11_adt.aln", xat_p11_adt_src()),
    Bp1 = xat_path_join(Td, "p11_b_o1_elf"),
    Bp2 = xat_path_join(Td, "p11_b_o2_elf"),
    BChk = xat_path_join(Td, "p11_b_chk_elf"),
    Me1 = xat_put_file(
        Td,
        "p11_me1_nonexh.aln",
        ("(data Color (Red) (Green) (Blue))\n" ++ "(def cval ((c Color)) -> i64 (match c (Red 1) (Green 2)))\n" ++ "(def xa-cli-main () (cval (Red)))\n")
    ),
    Me2 = xat_put_file(
        Td,
        "p11_me2_dup.aln",
        ("(data Color (Red) (Green) (Blue))\n" ++ "(def cval ((c Color)) -> i64 (match c (Red 1) (Red 2) (Green 3) (Blue 4)))\n" ++ "(def xa-cli-main () (cval (Red)))\n")
    ),
    Me3 = xat_put_file(
        Td,
        "p11_me3_arity.aln",
        ("(data Opt2 (None2) (Some2 (v i64)))\n" ++ "(def oval ((o Opt2)) -> i64 (match o (None2 0) ((Some2 a b) (+ a b))))\n" ++ "(def xa-cli-main () (oval (None2)))\n")
    ),
    MeElf = xat_path_join(Td, "p11_me_elf"),
    ExpOut = "(t t 5 3 t 9 77 55)",
    xat_checks(
        xat_compile_elf(Comp, "xa-compile-air-m4b-elf-packed", Lp, Bp1, "Phase11B -O1"),
        xat_compile_elf(Comp, "xa-compile-air-m4b-elf-o2", Lp, Bp2, "Phase11B -O2"),
        xat_call_ok(Bp1, "run-p11-adt", ExpOut, "Phase11B -O1 run"),
        xat_call_ok(Bp2, "run-p11-adt", ExpOut, "Phase11B -O2 run"),
        a__ok(
            CliBin("--compiler", Comp, "--file", Lp, "--check-contracts", "--bin", BChk),
            nil,
            "Phase11B build --check-contracts"
        ),
        a__fail(
            BChk("--call", "sum-to", "--args", "(-3)"),
            ("Contract violation")(),
            "Phase11B sum-to(-3) Contract violation"
        ),
        a__fail(
            Comp("--call", "xa-compile-air-m4b-elf-packed", "--aln-file-arg", Me1, "--out-elf", MeElf),
            ("Non-exhaustive match")(),
            "Phase11B non-exhaustive match"
        ),
        a__fail_out(
            CliBin("--compiler", Comp, "--file", Me1, "--json"),
            ("\"ok\":false")("\"kind\":\"match_error\""),
            "Phase11B --json match_error"
        ),
        a__fail(
            Comp("--call", "xa-compile-air-m4b-elf-packed", "--aln-file-arg", Me2, "--out-elf", MeElf),
            ("Match error: duplicate pattern")(),
            "Phase11B duplicate pattern"
        ),
        a__fail(
            Comp("--call", "xa-compile-air-m4b-elf-packed", "--aln-file-arg", Me3, "--out-elf", MeElf),
            ("Match error: variant")(),
            "Phase11B wrong variant arity"
        )
    ).

%% Phase 11C: verify `--verify-native` (with/without `--opt`, spoofed opt count rejection, conflicting flags) and Lean 4 `--verify` when installed.
% !caps: (!io !fs !exec)
xat_run_p11c(CliBin, Td) ->
    LpBad = xat_put_file(
        Td,
        "p11_verify_bad.aln",
        "(def bad-c ((x i64)) -> i64 (requires (>= x 0)) (ensures (> result 100)) (+ x 1))\n"
    ),
    Noexec = xat_put_file(Td, "p11_noexec_bin", "#!/bin/sh\nexit 0\n"),
    Lp = xat_put_file(
        Td,
        "p11_verify.aln",
        string_join(
            [
                "(data Expr (Lit (n i64)) (Add (a Expr) (b Expr)))",
                "(def size-expr ((e Expr)) -> i64",
                "  (ensures (and (>= result 1) (<= result 1000000)))",
                "  (match e",
                "    ((Lit _) 1)",
                "    ((Add a b) (let ((s (+ 1 (+ (size-expr a) (size-expr b))))) (if (> s 1000000) 1000000 s)))))",
                "(def sum-to ((n i64)) -> i64",
                "  (requires (and (>= n 0) (<= n 1000000)))",
                "  (decreases n)",
                "  (ensures (and (>= result 0) (<= result (* n 1000000))))",
                "  (if (= n 0) 0 (+ n (sum-to (- n 1)))))"
            ],
            "\n"
        )
    ),
    LpOpt = xat_put_file(
        Td,
        "p11_verify_opt.aln",
        string_join(
            [
                "(def mul2 ((x i64)) -> i64",
                "  (requires (and (>= x -1000) (<= x 1000)))",
                "  (ensures (= result (* x 2)))",
                "  (fx* x 2))"
            ],
            "\n"
        )
    ),
    LpReq = xat_put_file(Td, "p11_verify_req.aln", "(def pos-only ((x i64 (> x 0))) -> i64 x)\n"),
    LpModimp = xat_put_file(
        Td,
        "p11_verify_modimp.aln",
        string_join(
            [
                "(module m (export Box make-Box) (struct (Box a) (v a)))",
                "(module app",
                "  (import m :only (Box make-Box))",
                "  (export f)",
                "  (def f ((b (Box (list i64)))) -> (Box (list i64)) b))"
            ],
            "\n"
        )
    ),
    SpoofOpt = xat_put_file(
        Td,
        "p11_spoof_opt.sh",
        string_join(
            [
                "#!/bin/sh",
                "src=\"\"; out=\"\"",
                "while [ $# -gt 0 ]; do",
                "  if [ \"$1\" = \"--file\" ]; then src=\"$2\"; shift 2",
                "  elif [ \"$1\" = \"--out\" ]; then out=\"$2\"; shift 2",
                "  else shift; fi",
                "done",
                "cp \"$src\" \"$out\"",
                "echo \"OPT defuns=1 rewritten=9 verified=9\""
            ],
            "\n"
        )
    ),
    sys_exec(["/bin/chmod", "+x", SpoofOpt], ""),
    xat_checks(
        a__ok(
            CliBin("--verify-native", "--file", Lp, "--json"),
            ("\"ok\":true")("\"stage\":\"verify-native\"", "\"backend\":\"native\"", "\"contracts\":2", "\"specs\":2"),
            "Phase11C --verify-native --json"
        ),
        a__ok(
            CliBin("--verify", "--native", "--opt", "--file", Lp, "--json"),
            ("\"ok\":true")("\"stage\":\"verify-native\"", "\"optimized_contracts_checked\":true", "\"opt_equiv_verified\":true", "\"specs\":2"),
            "Phase11C --verify --native --opt --json"
        ),
        a__ok(
            CliBin("--verify-native", "--opt", "--file", LpOpt, "--json"),
            ("\"ok\":true")("\"stage\":\"verify-native\"", "\"opt_rewrites_verified\":1", "\"opt_equiv_verified\":true", "\"opt_equiv_certs\":"),
            "Phase11C --verify-native --opt fx*2->fxshl equiv"
        ),
        a__ok(
            CliBin("--verify-native", "--file", LpReq, "--json"),
            ("\"ok\":true")("\"contracts\":1", "\"specs\":1", "\"laws\":0"),
            "Phase11C --verify-native param-refinement specs=1"
        ),
        a__ok(
            CliBin("--verify-native", "--file", LpModimp, "--json"),
            ("\"ok\":true")("\"contracts\":0", "\"specs\":0"),
            "Phase11C --verify-native out-of-order module import"
        ),
        a__fail_out(
            CliBin("--verify-native", "--file", LpBad, "--json"),
            ("\"ok\":false")(),
            "Phase11C --verify-native rejects false ensures"
        ),
        a__fail_out(
            CliBin("--verify-native", "--opt", "--opt-bin", SpoofOpt, "--file", LpOpt, "--json"),
            ("\"ok\":false")("mismatch"),
            "Phase11C --verify-native rejects spoofed opt rewritten count"
        ),
        a__fail_out(
            CliBin("--verify-native", "--opt", "--opt-laws", "/dev/null", "--file", Lp, "--json"),
            ("\"ok\":false")("built-in optimizer laws"),
            "Phase11C --verify-native rejects --opt-laws"
        ),
        a__fail_out(
            CliBin("--verify-native", "--caps", "io", "--file", Lp, "--json"),
            ("\"ok\":false")("--caps none"),
            "Phase11C --verify-native rejects --caps io"
        ),
        a__fail_out(
            CliBin("--verify-native", "--run", "sum-to", "--file", Lp, "--json"),
            ("\"ok\":false")("cannot be combined with --run"),
            "Phase11C --verify-native rejects --run"
        ),
        a__fail_out(
            CliBin("--verify-native", "--daemon-status", "--file", LpBad, "--json"),
            ("\"ok\":false")("cannot be combined with --daemon-status"),
            "Phase11C --verify-native rejects --daemon-status preemption"
        ),
        a__fail_out(
            CliBin("--verify-native", "--eval-fast", "(def f () 1)", "--file", LpBad, "--json"),
            ("\"ok\":false")("cannot be combined with --eval-fast"),
            "Phase11C --verify-native rejects --eval-fast preemption"
        ),
        a__fail_out(
            CliBin("--verify-native", "--shake", "--file", Lp, "--json"),
            ("\"ok\":false")("cannot be combined with --shake"),
            "Phase11C --verify-native rejects --shake"
        ),
        a__fail_out(
            CliBin("--verify-native", "--args", "(1)", "--file", Lp, "--json"),
            ("\"ok\":false")("cannot be combined with --args"),
            "Phase11C --verify-native rejects --args"
        ),
        a__fail_out(
            CliBin("--native", "--file", Lp, "--json"),
            ("\"ok\":false")("--native is only valid with --verify"),
            "Phase11C rejects standalone --native"
        ),
        a__fail_out(
            CliBin("--assemble", "src", "--native", "--json"),
            ("\"ok\":false")("--native is only valid with --verify"),
            "Phase11C rejects --assemble --native"
        ),
        a__fail_out(
            CliBin("--verify-native", "--verify-bin", Noexec, "--file", Lp, "--json"),
            ("\"ok\":false")("not executable"),
            "Phase11C rejects non-executable --verify-bin"
        ),
        a__fail_out(
            CliBin("--verify-native", "--verify-bin", "", "--file", Lp, "--json"),
            ("\"ok\":false")("cannot be empty"),
            "Phase11C rejects empty --verify-bin"
        ),
        a__lean(
            Lp,
            a__ok(
                CliBin("--verify", "--file", Lp, "--json"),
                ("\"ok\":true")("\"stage\":\"verify\"", "\"sorry\":0", "\"lean_exit\":0"),
                "Phase11C --verify --json"
            )
        )
    ).

%% Phase 11D: verify AF_UNIX warm compile daemon (`--daemon-status`, `--fast -O2 --caps none`, `--eval-fast` ok and capability_error).
% !caps: (!fs !exec)
xat_run_p11d(CliBin, Comp, Td) ->
    Ddir = xat_path_join(Td, "uxd"),
    PAdt = xat_path_join(Td, "p11_adt.aln"),
    UxElf = xat_path_join(Td, "p11_ux_elf"),
    _Mk = sys_mkdir(Ddir),
    case xat_expect_ok_tokens(
        [CliBin, "--compiler", Comp, "--daemon-start", "--daemon-dir", Ddir, "--json"],
        ["\"ok\":true"],
        "Phase11D daemon-start"
    ) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            begin
                EBody = xat_checks(
                    a__ok(
                        CliBin("--daemon-status", "--daemon-dir", Ddir, "--json"),
                        ("\"running\":true")(),
                        "Phase11D daemon-status"
                    ),
                    a__ok(
                        CliBin("--fast", "--daemon-dir", Ddir, "--file", PAdt, "-O2", "--caps", "none", "--bin", UxElf, "--json"),
                        ("\"ok\":true")("\"backend\":\"daemon\""),
                        "Phase11D --fast -O2 --caps none"
                    ),
                    xat_call_ok(UxElf, "run-p11-adt", "(t t 5 3 t 9 77 55)", "Phase11D --fast elf run"),
                    a__ok(
                        CliBin("--eval-fast", "(def sq (x) (* x x))", "--run", "sq", "--args", "(9)", "--daemon-dir", Ddir, "--json"),
                        ("\"ok\":true")("81"),
                        "Phase11D --eval-fast sq(9)"
                    ),
                    a__fail_out(
                        CliBin("--eval-fast", "(def bad () (read-file \"/etc/passwd\"))", "--run", "bad", "--daemon-dir", Ddir, "--json"),
                        ("\"ok\":false")("\"kind\":\"capability_error\""),
                        "Phase11D --eval-fast capability_error"
                    )
                ),
                EStop = xat_expect_ok_tokens(
                    [CliBin, "--daemon-stop", "--daemon-dir", Ddir, "--json"],
                    ["\"ok\":true"],
                    "Phase11D daemon-stop"
                ),
                case (not (EBody =:= nil orelse EBody =:= [])) of
                    true -> EBody;
                    false -> EStop
                end
            end
    end.

%% Phase 11E: verify `xa-jit-sandbox-stats` telemetry, `--profile-json`, and `--trace` JSON output.
% !caps: (!fs !exec)
xat_run_p11e(CliBin, Comp, Td) ->
    LpAdt = xat_path_join(Td, "p11_adt.aln"),
    ExpSb = "(ok 42 t t err \"Sandbox fuel limit exceeded\" t err \"Sandbox memory limit exceeded\" t)",
    LpSb = xat_put_file(
        Td,
        "p11_sb_stats.aln",
        string_join(
            [
                "(def p11-run-sb-stats () !jit",
                "  (let ((r1 (xa-jit-sandbox-stats '((def sb-ok (x) (+ x 2))) \"sb-ok\" '(40) \"none\" 1048576 100000))",
                "        (r2 (xa-jit-sandbox-stats '((def sb-inf (n) (sb-inf (+ n 1)))) \"sb-inf\" '(0) \"none\" 1048576 200))",
                "        (r3 (xa-jit-sandbox-stats '((def sb-oom (n acc) (if (<= n 0) acc (sb-oom (- n 1) (cons n acc))))) \"sb-oom\" '(500 nil) \"none\" 4096 100000)))",
                "    (list (at r1 0) (at r1 1) (>= (at r1 2) 0) (>= (at r1 4) 0)",
                "          (at r2 0) (at r2 1) (>= (at r2 2) 200)",
                "          (at r3 0) (at r3 1) (>= (at r3 3) 0))))"
            ],
            "\n"
        )
    ),
    xat_first_err(
        [
            xat_cmd_call_ok(Comp, "--jit-aln", LpSb, "p11-run-sb-stats", ExpSb, "Phase11E xa-jit-sandbox-stats"),
            xat_bind_ok(
                ok_p('out-p', 'err-p'),
                xat_exec_check(
                    [CliBin, "--compiler", Comp, "--file", LpAdt, "--profile-json", "--run", "run-p11-adt"],
                    "",
                    "Phase11E --profile-json"
                ),
                case al_truthy(xat_contains('err-p', "{\"profile\":[")) of
                    true -> nil;
                    false -> ("Phase11E --profile-json missing header in stderr: " ++ xat_trunc('err-p', 200))
                end
            ),
            xat_bind_ok(
                ok_t('out-t', 'err-t'),
                xat_exec_check(
                    [CliBin, "--compiler", Comp, "--file", LpAdt, "-O2", "--trace", "eval-expr", "--run", "run-p11-adt"],
                    "",
                    "Phase11E --trace eval-expr"
                ),
                begin
                    GotT = xat_trim('out-t'),
                    case (not al_truthy(xat_contains(GotT, "(t t 5 3 t 9 77 55)"))) of
                        true -> ("Phase11E --trace stdout mismatch: " ++ xat_trunc(GotT, 160));
                        false -> case al_truthy(xat_contains('err-t', "TRACE {\"fn\":\"eval-expr\"")) of
                            true -> nil;
                            false -> ("Phase11E --trace missing TRACE line in stderr: " ++ xat_trunc('err-t', 200))
                        end
                    end
                end
            )
        ]
    ).

%% Phase 11: run SSE2/raw-i64/mmap (11A), ADT/match (11B), verification (11C), AF_UNIX daemon (11D), and telemetry (11E).
% !caps: (!io !fs !exec)
xat_run_phase11(Cfg, Td) ->
    T0 = sys_time_ns(),
    Comp = maps:get("compiler", Cfg, nil),
    CliBin = maps:get("cli", Cfg, nil),
    case ((CliBin =:= "") orelse al_null(xat_stat_exists(CliBin))) of
        true -> ("Phase11 missing alien CLI binary: " ++ CliBin);
        false ->
            xat_bind_err(
                e11a('gc-n'),
                xat_run_p11a(Comp, Td),
                case xat_run_p11b(CliBin, Comp, Td) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        case xat_run_p11c(CliBin, Td) of
                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                            _ ->
                                case xat_run_p11d(CliBin, Comp, Td) of
                                    AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                    _ ->
                                        case xat_run_p11e(CliBin, Comp, Td) of
                                            AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                            _ ->
                                                xat_pass(
                                                    T0,
                                                    "Phase 11",
                                                    ("SSE2(axpy/0..17)+RAW_I64_STRUCT+mmap(-O1==-O2==GC64K(" ++ al_str('gc-n') ++ ")) + " ++ "ADT/match(3x err)+decreases + --verify(sorry=0) + AF_UNIX daemon(--fast/--eval-fast) + " ++ "sandbox-stats/--profile-json/--trace OK")
                                                )
                                        end
                                end
                        end
                end
            )
    end.

%% Return the Phase 12 58-check runtime hardening fixture (tag/bounds traps, NaN/Inf, forged ADTs/raw structs, FBIP/LICM shadowing, stack overflow).
xat_p12_rt_src() ->
    string_join([
        "(data P12D (P12A (x i64)) (P12B (y str)))",
        "(struct p12f (a f64) (b f64))",
        "(struct p12i (lo i64) (hi i64))",
        "(struct p12box (a any) (b any))",
        "(struct p12big (f1 str) (f2 i64) (f3 i64) (f4 i64) (f5 i64) (f6 i64) (f7 i64) (f8 i64))",
        "(def p12-dyn (v) v)",
        "(def p12-oob-vec () (let ((v (vec 'p12big))) (vec-ref v 8)))",
        "(def p12-fake-raw () -> p12f (p12-dyn (vec 'p12f)))",
        "(def p12-typed-add1 ((x i64)) -> i64 (fx+ x 1))",
        "(def p12-call-bad (v) (p12-typed-add1 v))",
        "(def p12-tco-f64 ((x f64) y (n i64)) -> f64",
        "  (if (fx<= n 0) x (p12-tco-f64 y x (fx- n 1))))",
        "(def p12-tco-i64 ((x i64) y (n i64)) -> i64",
        "  (if (fx<= n 0) x (p12-tco-i64 y x (fx- n 1))))",
        "(def p12-forge-i64 (x) -> i64 (p12-dyn x))",
        "(def p12-forge-p12f (x) -> p12f (p12-dyn x))",
        "(def p12-take-box ((b p12box)) (p12box-a b))",
        "(def p12-chk ((x i64)) (fx> x 0))",
        "(def p12-br-inl (v) (if (p12-chk v) 1 2))",
        "(def p12-fbip-shad (shared)",
        "  (let ((r (let ((list (lambda (a b) shared)))",
        "             (reverse (list 1 2)))))",
        "    (and (equal shared '(10 20)) (equal r '(20 10)))))",
        "(def p12-mk-map (i m)",
        "  (if (fx<= i 0) m (p12-mk-map (fx- i 1) (put m i (fx* i 3)))))",
        "(def p12-eq-loop (n m1 m2)",
        "  (if (fx<= n 0) t (if (equal m1 m2) (p12-eq-loop (fx- n 1) m1 m2) nil)))",
        "(def p12-err-p (r) (and (vecp r) (eq (at r 0) 'err)))",
        "(def p12-ok-p (r) (and (vecp r) (eq (at r 0) 'ok)))",
        "(def p12-let-shad ((x i64) (y i64) (z i64) g)",
        "  (let ((a (cons x y)) (fx+ g))",
        "    (fx+ (fx+ x y) (fx+ (car a) z))))",
        "(def p12-let-box ((x i64) (y i64) (z i64) (f i64))",
        "  (if (fx= f 1)",
        "    (let ((bx 0)) (lambda () (fx+ bx 1)))",
        "    (let* ((a (cons x y)) (bx 10))",
        "      (fx+ (car a) (fx+ bx (fx+ x (fx+ y z)))))))",
        "(def- __vlin:p12vfoo (v n)",
        "  (if (null v) n (__vlin:p12vfoo (cons 1 (cdr v)) (- n 1))))",
        "(def p12vfoo (v n)",
        "  (if (<= n 0) v (p12vfoo (i64-vec-set v 0 99) (- n 1))))",
        "(def- p12-spill-t (v i)",
        "  (if (<= i 0) v",
        "    (p12-spill-t (i64-vec-set v 999 i) (fx+ (len v) (p12-dyn \"bad\")))))",
        "(def- p12-licm-cap ((a f64) (b f64) (n i64)) -> f64",
        "  (if (fx<= n 0) a",
        "    (let ((__xa_licm_0 (f64 999)))",
        "      (p12-licm-cap (f64+ a (f64+ b b)) b (fx- n 1)))))",
        "(def p12-leaf-sref (s idx) (progn (string-ref s idx) s))",
        "(def p12-nonalloc-blow ((n i64)) -> i64",
        "  (if (fx<= n 0) 0 (fx+ 1 (p12-nonalloc-blow (fx- n 1)))))",
        "(def p12-run-rt () (!try !net !actors)",
        "  (let* ((e-fx1 (xa-try (lambda () (fx+ (p12-dyn \"bad\") 1))))",
        "         (e-fx2 (xa-try (lambda () (if (fx< (p12-dyn \"a\") 1) 1 0))))",
        "         (e-fx3 (xa-try (lambda () (fx- (p12-dyn \"a\")))))",
        "         (e-tg1 (xa-try (lambda () (p12-call-bad \"boom\"))))",
        "         (e-nan (xa-try (lambda () (f64->int (f64/ (f64 0) (f64 0))))))",
        "         (e-inf (xa-try (lambda () (f64->int (f64/ (f64 1) (f64 0))))))",
        "         (e-ret (xa-try (lambda () (return-val 99))))",
        "         (e-adt (xa-try (lambda () (p12a-x (P12B \"hi\")))))",
        "         (e-fd1 (null (unix-close 1)))",
        "         (e-fd2 (null (unix-close -1)))",
        "         (e-fd3 (null (unix-write 1 \"x\")))",
        "         (f-clo (format-sexp (lambda (x) x)))",
        "         (tail '(10 20))",
        "         (c1 (cons 1 tail))",
        "         (rev1 (reverse c1))",
        "         (m-t (match (P12B \"hi\") ((P12A x) x) (t 42)))",
        "         (forged (vec (at (P12A 7) 0)))",
        "         (e-arity (xa-try (lambda () (match forged ((P12A x) x) ((P12B y) 0)))))",
        "         (e-tco-f (xa-try (lambda () (p12-tco-f64 (f64 1) \"not-f64\" 1))))",
        "         (e-tco-i (xa-try (lambda () (p12-tco-i64 1 \"not-i64\" 1))))",
        "         (e-ret-i (xa-try (lambda () (p12-forge-i64 \"bad\"))))",
        "         (e-ret-s (xa-try (lambda () (p12-forge-p12f (vec 1 2 3)))))",
        "         (e-box (xa-try (lambda () (p12-take-box (p12-dyn (vec 0 1 2))))))",
        "         (big1 (+ 1152921504606846976 12345))",
        "         (sw (p12i-with-lo (make-p12i 1 2) big1))",
        "         (ok-i64w (and (p12i-p sw) (and (= (p12i-lo sw) big1) (= (p12i-hi sw) 2))))",
        "         (e-i64w (xa-try (lambda () (p12i-with-lo (make-p12i 1 2) (p12-dyn \"str\")))))",
        "         (min64-i (- 0 (* 1073741824 (* 1073741824 8))))",
        "         (min64-f (f64* (f64 -8) (f64* (f64 1073741824) (f64 1073741824))))",
        "         (e-f2i-fx (xa-try (lambda () (fx+ (f64->int min64-f) 1))))",
        "         (e-raw-fx (xa-try (lambda () (fx+ (p12i-lo (make-p12i big1 0)) 1))))",
        "         (e-br-inl (xa-try (lambda () (p12-br-inl \"bad\"))))",
        "         (e-oob-v (xa-try (lambda () (p12-oob-vec))))",
        "         (e-fake-r (xa-try (lambda () (p12-fake-raw))))",
        "         (e-cca1 (xa-try (lambda () (char-code-at \"abc\" (p12-dyn nil)))))",
        "         (e-cca2 (xa-try (lambda () (char-code-at \"abc\" (p12-dyn t)))))",
        "         (e-sr1 (xa-try (lambda () (string-ref \"a\" 1000))))",
        "         (e-sr2 (xa-try (lambda () (string-ref \"a\" -1000))))",
        "         (e-sr3 (xa-try (lambda () (string-ref (p12-dyn 0) 0))))",
        "         (e-sub (xa-try (lambda () (substring (p12-dyn 0) 0 1))))",
        "         (e-slen (xa-try (lambda () (string-length (p12-dyn 0)))))",
        "         (e-cc (xa-try (lambda () (char-code (p12-dyn 0)))))",
        "         (e-sdown (xa-try (lambda () (string-downcase (p12-dyn 0)))))",
        "         (e-sapp (xa-try (lambda () (string-append (p12-dyn 0) \"a\"))))",
        "         (e-seq (xa-try (lambda () (string-eq-at (p12-dyn 0) 0 \"a\"))))",
        "         (e-sfind (xa-try (lambda () (string-find (p12-dyn 0) \"a\" 0))))",
        "         (e-sym2s (xa-try (lambda () (symbol-to-string (p12-dyn 0)))))",
        "         (e-s2num (xa-try (lambda () (string-to-number (p12-dyn 0)))))",
        "         (ok-ivsum (= (i64-vec-sum (i64-vec-from-list '(1000000000000000000 1000000000000000000))) 2000000000000000000))",
        "         (ok-rc1a (let ((s (i64-vec-sum (i64-vec-from-list (list 1152921504606846975 1))))) (= (+ s 1) 1152921504606846977)))",
        "         (ok-rc1b (= (i64-vec-sum (i64-vec-make 10 1000000000000000000)) 10000000000000000000))",
        "         (ok-rc2 (equal (p12-leaf-sref \"hello\" -1) \"hello\"))",
        "         (e-rm1 (xa-try (lambda () (p12-nonalloc-blow 200000))))",
        "         (ok-rm1 (and (p12-err-p e-rm1) (equal (at e-rm1 1) \"Stack overflow\\n\")))",
        "         (ok-fvneg (fx= (f64->int (f64-vec-ref (f64-vec-from-list (list (f64 1) (f64 9))) -1)) 9))",
        "         (ok-lshad (fx= (p12-let-shad 10 20 30 (lambda (u v) (+ u (* v 2)))) 190))",
        "         (ok-lbox (fx= (p12-let-box 1 2 3 0) 17))",
        "         (vfoo-a (i64-vec-make 2 10))",
        "         (vfoo-b (p12vfoo vfoo-a 1))",
        "         (ok-vfoo (and (fx= (__vlin:p12vfoo nil 5) 5) (and (fx= (i64-vec-ref vfoo-a 0) 10) (fx= (i64-vec-ref vfoo-b 0) 99))))",
        "         (e-spill (xa-try (lambda () (p12-spill-t (i64-vec-make 2 0) 1))))",
        "         (e-spill-ref (xa-try (lambda () (i64-vec-set (i64-vec-make 2 0) 999 1))))",
        "         (ok-spill (and (p12-err-p e-spill) (equal e-spill e-spill-ref)))",
        "         (ok-licm (fx= (f64->int (p12-licm-cap (f64 0) (f64 1) 3)) 6))",
        "         (sh (list 10 20))",
        "         (e-act (xa-try (lambda () (let ((p (spawn (lambda () 1) nil))) (send p (lambda (x) x))))))",
        "         (m40a (p12-mk-map 40 (map)))",
        "         (m40b (p12-mk-map 40 (map)))",
        "         (m40c (put m40b 20 999)))",
        "    (list",
        "      (p12-err-p e-fx1) (p12-err-p e-fx2) (p12-err-p e-fx3)",
        "      (p12-err-p e-tg1) (p12-err-p e-nan) (p12-err-p e-inf)",
        "      (p12-err-p e-ret) (p12-err-p e-adt)",
        "      e-fd1 e-fd2 e-fd3",
        "      (equal f-clo \"#<fn>\")",
        "      (equal tail '(10 20)) (equal rev1 '(20 10 1))",
        "      (fx= m-t 42) (p12-err-p e-arity)",
        "      (and (p12-err-p e-tco-f) (fx= (f64->int (p12-tco-f64 (f64 5) (f64 9) 2)) 5))",
        "      (p12-err-p e-tco-i) (fx= (p12-tco-i64 7 9 2) 7)",
        "      (p12-err-p e-ret-i) (p12-err-p e-ret-s) (fx= (p12-forge-i64 41) 41)",
        "      (p12-err-p e-box) (fx= (p12-take-box (make-p12box 11 22)) 11)",
        "      ok-i64w (p12-err-p e-i64w)",
        "      (= (f64->int min64-f) min64-i) (p12-err-p e-f2i-fx) (p12-err-p e-raw-fx)",
        "      (p12-err-p e-br-inl) (p12-fbip-shad sh)",
        "      (and (p12-err-p e-act) (and (p12-eq-loop 12 m40a m40b) (not (equal m40a m40c))))",
        "      (p12-err-p e-oob-v) (p12-err-p e-fake-r) (and (p12-err-p e-cca1) (p12-err-p e-cca2))",
        "      (p12-err-p e-sr1) (p12-err-p e-sr2) (p12-err-p e-sr3)",
        "      (p12-err-p e-sub) (p12-err-p e-slen) (p12-err-p e-cc)",
        "      (p12-err-p e-sdown) (p12-err-p e-sapp) (p12-err-p e-seq)",
        "      (p12-err-p e-sfind) (p12-err-p e-sym2s) (p12-err-p e-s2num)",
        "      ok-ivsum ok-fvneg ok-lshad ok-lbox ok-vfoo ok-spill ok-licm",
        "      ok-rc1a ok-rc1b ok-rc2 ok-rm1)))"
    ], "\n").

%% Return the Phase 12 19-check sandbox hardening fixture (fuel/mem/stack guards, actor stack, DAG bombs, closure/spawn/jit-cap isolation, `fs-ro`).
xat_p12_sb_src() ->
    string_join(
        [
            "(def p12-sb-ok (r) (and (vecp r) (eq (at r 0) 'ok)))",
            "(def p12-sb-err (r) (and (vecp r) (eq (at r 0) 'err)))",
            "(def p12-sb-err-loop (n) !jit",
            "  (if (fx<= n 0)",
            "    (let ((ok (xa-jit-sandbox '((def mk () 99)) \"mk\" nil \"none\" 1048576 10000)))",
            "      (and (p12-sb-ok ok) (fx= (at ok 1) 99)))",
            "    (let ((r (xa-jit-sandbox '((def mk () (error \"sb-err\"))) \"mk\" nil \"none\" 1048576 10000)))",
            "      (if (p12-sb-err r) (p12-sb-err-loop (fx- n 1)) nil))))",
            "(def p12-run-sb () (!jit !actors)",
            "  (let* ((s-whl (xa-jit-sandbox '((def lp (i) (if (< i 1000000) (lp (+ i 1)) i))) \"lp\" '(0) \"none\" 1048576 200))",
            "         (s-clo (xa-jit-sandbox '((def mk () (lambda (x) (+ x 1)))) \"mk\" nil \"none\" 1048576 10000))",
            "         (s-slc (xa-jit-sandbox '((def mk () (slice \"abcdef\" 1 4))) \"mk\" nil \"none\" 1048576 10000))",
            "         (s-big (xa-jit-sandbox '((def mk () (+ 1152921504606846976 77))) \"mk\" nil \"none\" 1048576 10000))",
            "         (s-f64s (xa-jit-sandbox '((struct sf (a f64) (b f64)) (def mk () (make-sf (f64 1) (f64 2)))) \"mk\" nil \"none\" 1048576 10000))",
            "         (s-i64s (xa-jit-sandbox '((struct si (lo i64) (hi i64)) (def mk () (make-si 11 22))) \"mk\" nil \"none\" 1048576 10000))",
            "         (s-lst300 (xa-jit-sandbox '((def mk (n acc) (if (<= n 0) acc (mk (- n 1) (cons n acc))))) \"mk\" '(300 nil) \"none\" 1048576 100000))",
            "         (s-map (xa-jit-sandbox '((def mk () (map 'a 10 'b 20))) \"mk\" nil \"none\" 1048576 10000))",
            "         (s-spwn (xa-jit-sandbox '((def mk () !actors (spawn (lambda () 1) nil))) \"mk\" nil \"actors\" 1048576 10000))",
            "         (s-dag-err (xa-jit-sandbox '((def mk () (let* ((a (cons 1 1)) (a (cons a a)) (a (cons a a)) (a (cons a a)) (a (cons a a)) (a (cons a a)) (a (cons a a)) (a (cons a a)) (a (cons a a)) (a (cons a a)) (a (cons a a)) (a (cons a a)) (a (cons a a)) (a (cons a a)) (a (cons a a)) (a (cons a a)) (a (cons a a)) (a (cons a a)) (a (cons a a)) (a (cons a a)) (a (cons a a)) (a (cons a a)) (a (cons a a)) (a (cons a a)) (a (cons a a))) (error a)))) \"mk\" nil \"none\" 8192 200))",
            "         (s-dag-ret (xa-jit-sandbox '((def mk () (let* ((a (cons 1 1)) (a (cons a a)) (a (cons a a)) (a (cons a a)) (a (cons a a)) (a (cons a a)) (a (cons a a)) (a (cons a a)) (a (cons a a)) (a (cons a a)) (a (cons a a)) (a (cons a a)) (a (cons a a)) (a (cons a a)) (a (cons a a)) (a (cons a a)) (a (cons a a)) (a (cons a a)) (a (cons a a)) (a (cons a a)) (a (cons a a)) (a (cons a a)) (a (cons a a)) (a (cons a a)) (a (cons a a))) a))) \"mk\" nil \"none\" 8192 200))",
            "         (s-oom-ret (xa-jit-sandbox '((def mk (n acc) (if (<= n 0) acc (mk (- n 1) (cons n acc))))) \"mk\" '(500 nil) \"none\" 8192 5000))",
            "         (s-stk (xa-jit-sandbox '((def blow (n) (if (<= n 0) 0 (+ 1 (blow (- n 1)))))) \"blow\" '(400000) \"none\" 1048576 10000000))",
            "         (me (self))",
            "         (_pa (spawn (lambda (par) (send par (xa-jit-sandbox '((def blow (n) (if (<= n 0) 0 (+ 1 (blow (- n 1)))))) \"blow\" '(400000) \"none\" 1048576 10000000))) (list me)))",
            "         (s-act-stk (recv))",
            "         (s-jit-call (xa-jit-sandbox '((def mk () !jit (xa-jit-call '((def g () 1)) \"g\" nil))) \"mk\" nil \"jit\" 1048576 10000))",
            "         (s-c-argv (xa-jit-sandbox '((def mk () (sys-argv))) \"mk\" nil \"none\" 1048576 10000))",
            "         (s-c-cli (xa-jit-sandbox '((def mk () (cli-args))) \"mk\" nil \"none\" 1048576 10000))",
            "         (s-c-time (xa-jit-sandbox '((def mk () (sys-time-ns))) \"mk\" nil \"none\" 1048576 10000))",
            "         (s-c-self (xa-jit-sandbox '((def mk () (self))) \"mk\" nil \"none\" 1048576 10000))",
            "         (s-c-pid (xa-jit-sandbox '((def mk () (make-pid 0 1))) \"mk\" nil \"none\" 1048576 10000))",
            "         (s-ioall-rf (xa-jit-sandbox '((def mk () !fs-ro (read-file \"/dev/null\"))) \"mk\" nil \"io,all\" 1048576 10000))",
            "         (s-fsro-ok (xa-jit-sandbox '((def mk () !fs-ro (not (null (sys-stat \"/dev/null\"))))) \"mk\" nil \"fs-ro\" 1048576 10000))",
            "         (s-fsro-wf (xa-jit-sandbox '((def mk () !fs (write-file \"/tmp/p12_fsro_denied.tmp\" \"x\"))) \"mk\" nil \"fs-ro\" 1048576 10000)))",
            "    (list",
            "      (and (p12-sb-err s-whl) (equal (at s-whl 1) \"Sandbox fuel limit exceeded\"))",
            "      (and (p12-sb-err s-clo) (stringp (at s-clo 1)))",
            "      (and (p12-sb-ok s-slc) (equal (str (at s-slc 1)) \"bcd\"))",
            "      (and (p12-sb-ok s-big) (= (at s-big 1) (+ 1152921504606846976 77)))",
            "      (and (p12-sb-ok s-f64s) (fx= (len (at s-f64s 1)) 3))",
            "      (and (p12-sb-ok s-i64s) (fx= (at (at s-i64s 1) 2) 22))",
            "      (and (p12-sb-ok s-lst300) (and (fx= (len (at s-lst300 1)) 300) (fx= (car (at s-lst300 1)) 1)))",
            "      (and (p12-sb-ok s-map) (and (fx= (get (at s-map 1) 'a) 10) (fx= (get (at s-map 1) 'b) 20)))",
            "      (p12-sb-err s-spwn)",
            "      (p12-sb-err-loop 8)",
            "      (and (p12-sb-err s-dag-err) (equal (at s-dag-err 1) \"Sandbox runtime error\"))",
            "      (and (p12-sb-ok s-dag-ret) (and (eq (car (at s-dag-ret 1)) (cdr (at s-dag-ret 1))) (and (p12-sb-err s-oom-ret) (equal (at s-oom-ret 1) \"Sandbox memory limit exceeded\"))))",
            "      (and (p12-sb-err s-stk) (equal (at s-stk 1) \"Sandbox stack limit exceeded\"))",
            "      (and (p12-sb-err s-act-stk) (equal (at s-act-stk 1) \"Sandbox stack limit exceeded\"))",
            "      (p12-sb-err s-jit-call)",
            "      (and (p12-sb-err s-c-argv) (and (p12-sb-err s-c-cli) (and (p12-sb-err s-c-time) (and (p12-sb-err s-c-self) (p12-sb-err s-c-pid)))))",
            "      (p12-sb-err s-ioall-rf)",
            "      (and (p12-sb-ok s-fsro-ok) (eq (at s-fsro-ok 1) t))",
            "      (p12-sb-err s-fsro-wf))))"
        ],
        "\n"
    ).

%% Phase 12: run 58x runtime hardening (-O1/-O2/GC64K), 19x sandbox guards, internal-op/dup-ADT/forged-raw rejects, hygienic `--trace`, `--verify`, caps, and daemon.
% !caps: (!io !fs !exec)
xat_run_phase12(Cfg, Td) ->
    T0 = sys_time_ns(),
    Comp = maps:get("compiler", Cfg, nil),
    CliBin = maps:get("cli", Cfg, nil),
    LpRt = xat_put_file(Td, "p12_rt.aln", xat_p12_rt_src()),
    LpSb = xat_put_file(Td, "p12_sb.aln", xat_p12_sb_src()),
    Bp1 = xat_path_join(Td, "p12_rt_o1"),
    Bp2 = xat_path_join(Td, "p12_rt_o2"),
    LpInt = xat_put_file(Td, "p12_internal.aln", "(def bad (v) (__xa_raw_f64_ref v 1))\n"),
    LpDup = xat_put_file(Td, "p12_dupvar.aln", "(data DupD (DupV) (DupV (x i64)))\n(def f () 1)\n"),
    LpDpv = xat_put_file(
        Td,
        "p12_duppvar.aln",
        "(data PairD (MkP (a i64) (b i64)))\n(def f ((p PairD)) (match p ((MkP x x) x)))\n"
    ),
    LpDupdata = xat_put_file(Td, "p12_dupdata.aln", "(data DupT (DA))\n(data DupT (DB))\n(def f () 1)\n"),
    LpDupna = xat_put_file(Td, "p12_dupna.aln", "(def f (p) (match p ((cons x x) x) (_ 0)))\n"),
    LpFakeraw = xat_put_file(Td, "p12_fakeraw.aln", "(struct pf (x f64) (y f64))\n(def fake () -> pf (vec 'pf))\n"),
    LpHtr = xat_put_file(
        Td,
        "p12_htrace.aln",
        "(def htr (list cat str) (if (fx= list 1) (+ cat str) 0))\n(def run-htr () (htr 1 20 22))\n"
    ),
    LpVbad1 = xat_put_file(
        Td,
        "p12_vbad1.aln",
        "(def vbad1 ((x i64)) -> i64 (ensures (= result -1)) (car (cons x 0)))\n"
    ),
    LpVbad2 = xat_put_file(Td, "p12_vbad2.aln", "(def vbad2 ((x i64)) -> i64 (ensures (= result 0)) (/ x 0))\n"),
    LpVopt = xat_put_file(
        Td,
        "p12_vopt.aln",
        "(def p12-vopt-fn ((x i64) (y i64)) -> i64 (requires (and (>= x 0) (>= y 0))) (ensures (>= result 0)) (+ (if t x 0) (if nil 0 y)))\n"
    ),
    LpEvillaw = xat_put_file(Td, "p12_evillaw.aln", "(law add-zero-r (x) (+ x 0) 999)\n"),
    LpCap1 = xat_put_file(Td, "p12_cap_elf.aln", "(def f () !fs (xa-write-elf-raw \"/tmp/no\" nil))\n"),
    LpCap2 = xat_put_file(Td, "p12_cap_rl.aln", "(def f () !io (read-line))\n"),
    LpCap3 = xat_put_file(Td, "p12_cap_try.aln", "(def f () !try (xa-try (lambda () 1)))\n"),
    LpCap4 = xat_put_file(Td, "p12_cap_tr.aln", "(def f (x) (+ x 1))\n"),
    OutBad = xat_path_join(Td, "p12_bad_elf"),
    ExpRt = "(t t t t t t t t t t t t t t t t t t t t t t t t t t t t t t t t t t t t t t t t t t t t t t t t t t t t t t t t t t)",
    ExpSb = "(t t t t t t t t t t t t t t t t t t t)",
    case xat_checks(
        xat_compile_elf(Comp, "xa-compile-air-m4b-elf-packed", LpRt, Bp1, "Phase12 RT -O1"),
        xat_compile_elf(Comp, "xa-compile-air-m4b-elf-o2", LpRt, Bp2, "Phase12 RT -O2"),
        xat_call_ok(Bp1, "p12-run-rt", ExpRt, "Phase12 RT -O1 run"),
        xat_call_ok(Bp2, "p12-run-rt", ExpRt, "Phase12 RT -O2 run"),
        xat_cmd_call_ok(Bp1, "--gc-size", "65536", "p12-run-rt", ExpRt, "Phase12 RT -O1 GC64K"),
        xat_cmd_call_ok(Bp2, "--gc-size", "65536", "p12-run-rt", ExpRt, "Phase12 RT -O2 GC64K"),
        xat_cmd_call_ok(
            Comp,
            "--jit-aln",
            LpSb,
            "p12-run-sb",
            ExpSb,
            "Phase12 Sandbox evac/fuel/clo/list300/map/spawn"
        ),
        a__exact(
            Comp("--gc-size", "65536", "--jit-aln", LpSb, "--call", "p12-run-sb"),
            ExpSb,
            "Phase12 Sandbox GC64K"
        ),
        a__fail(
            Comp("--call", "xa-compile-air-m4b-elf-packed", "--aln-file-arg", LpInt, "--out-elf", OutBad),
            ("internal")(),
            "Phase12 internal op blocked"
        ),
        a__fail(
            Comp("--call", "xa-compile-air-m4b-elf-packed", "--aln-file-arg", LpDup, "--out-elf", OutBad),
            ("duplicate")(),
            "Phase12 dup variant blocked"
        ),
        a__fail(
            Comp("--call", "xa-compile-air-m4b-elf-packed", "--aln-file-arg", LpDpv, "--out-elf", OutBad),
            ("duplicate")(),
            "Phase12 dup pvar blocked"
        ),
        a__fail(
            Comp("--call", "xa-compile-air-m4b-elf-packed", "--aln-file-arg", LpDupdata, "--out-elf", OutBad),
            ("duplicate")(),
            "Phase12 dup data type blocked"
        ),
        a__fail(
            Comp("--call", "xa-compile-air-m4b-elf-packed", "--aln-file-arg", LpDupna, "--out-elf", OutBad),
            ("duplicate")(),
            "Phase12 non-ADT dup pvar blocked"
        ),
        a__fail(
            Comp("--call", "xa-compile-air-m4b-elf-packed", "--aln-file-arg", LpFakeraw, "--out-elf", OutBad),
            ("Type error")(),
            "Phase12 forged vec raw-struct static type error"
        ),
        xat_bind_ok(
            ok_ht('out-ht', 'err-ht'),
            xat_exec_check(
                [CliBin, "--compiler", Comp, "--file", LpHtr, "--trace", "htr", "--run", "run-htr"],
                "",
                "Phase12 hygienic --trace"
            ),
            case (not al_truthy(xat_contains('out-ht', "\n42"))) of
                true -> ("Phase12 hygienic --trace stdout mismatch: " ++ xat_trunc('out-ht', 120));
                false -> case al_truthy(xat_contains('err-ht', "TRACE {\"fn\":\"htr\"")) of
                    true -> nil;
                    false -> ("Phase12 hygienic --trace missing TRACE line: " ++ xat_trunc('err-ht', 160))
                end
            end
        ),
        a__lean(
            LpVbad1,
            a__fail_out(
                CliBin("--verify", "--file", LpVbad1, "--json"),
                ("\"ok\":false")(),
                "Phase12 --verify fails closed on untranslatable contract"
            )
        ),
        a__lean(
            LpVbad1,
            a__fail_out(
                CliBin("--verify", "--file", LpVbad2, "--json"),
                ("\"ok\":false")(),
                "Phase12 --verify rejects div-by-zero"
            )
        ),
        a__lean(
            LpVbad1,
            a__fail_out(
                CliBin("--verify", "--file", LpVbad1, "--aln-manifest", "/dev/null", "--json"),
                ("\"ok\":false")(),
                "Phase12 --verify rejects --aln-manifest"
            )
        ),
        a__lean(
            LpVbad1,
            a__ok(
                CliBin("--verify", "--opt", "--file", LpVopt, "--json"),
                ("\"ok\":true")("\"stage\":\"verify\"", "\"opt_theorems\":3", "\"sorry\":0", "\"lean_exit\":0"),
                "Phase12 --verify --opt passes on valid file"
            )
        ),
        a__lean(
            LpVbad1,
            a__fail_out(
                CliBin("--verify", "--opt", "--opt-laws", LpEvillaw, "--file", LpVopt, "--json"),
                ("\"ok\":false")(),
                "Phase12 --verify --opt rejects --opt-laws"
            )
        ),
        a__lean(
            LpVbad1,
            a__fail_out(
                CliBin("--verify", "--file", LpVbad1, "--opt", "--opt-laws", "/dev/null", "--json"),
                ("\"ok\":false")("requires built-in optimizer laws"),
                "Phase12 --verify rejects custom optimizer laws"
            )
        ),
        a__fail(
            CliBin("--compiler", Comp, "--file", LpCap1, "--caps", "none", "--bin", OutBad),
            ("Capability")(),
            "Phase12 xa-write-elf-raw cap"
        ),
        a__fail(
            CliBin("--compiler", Comp, "--file", LpCap2, "--caps", "none", "--bin", OutBad),
            ("Capability")(),
            "Phase12 read-line cap"
        ),
        a__fail(
            CliBin("--compiler", Comp, "--file", LpCap3, "--caps", "none", "--bin", OutBad),
            ("Capability")(),
            "Phase12 xa-try cap"
        ),
        a__fail(
            CliBin("--compiler", Comp, "--file", LpCap4, "--caps", "none", "--trace", "f", "--bin", OutBad),
            ("Capability")(),
            "Phase12 --trace cap"
        )
    ) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            begin
                Ddir = xat_path_join(Td, "p12d"),
                _Mk = sys_mkdir(Ddir),
                case xat_expect_ok_tokens(
                    [CliBin, "--compiler", Comp, "--daemon-start", "--daemon-dir", Ddir, "--json"],
                    ["\"ok\":true"],
                    "Phase12 daemon-start"
                ) of
                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                    _ ->
                        begin
                            Eb = xat_checks(
                                a__fail_out(
                                    CliBin("--eval-fast", "(def bad () (read-file \"/etc/passwd\"))", "--caps", "fs", "--run", "bad", "--daemon-dir", Ddir, "--json"),
                                    ("\"ok\":false")(),
                                    "Phase12 daemon blocks fs cap in eval-fast"
                                ),
                                a__fail_out(
                                    CliBin("--eval-fast", "(def bad () (spawn (lambda () 1)))", "--caps", "actors", "--run", "bad", "--daemon-dir", Ddir, "--json"),
                                    ("\"ok\":false")(),
                                    "Phase12 daemon blocks actors cap in eval-fast"
                                ),
                                a__fail_out(
                                    CliBin("--eval-fast", "(def ok () 42)", "--caps", "io", "--run", "ok", "--daemon-dir", Ddir, "--json"),
                                    ("\"ok\":false")(),
                                    "Phase12 daemon blocks io cap in eval-fast"
                                ),
                                a__fail_out(
                                    CliBin("--eval-fast", "(def bad (x) (__xa_raw_f64_ref x 1))", "--run", "bad", "--args", "(1)", "--daemon-dir", Ddir, "--json"),
                                    ("\"ok\":false")(),
                                    "Phase12 daemon survives bad eval-fast"
                                ),
                                a__ok(
                                    CliBin("--eval-fast", "(def ok (x) (+ x 5))", "--run", "ok", "--args", "(37)", "--daemon-dir", Ddir, "--json"),
                                    ("\"ok\":true")("42"),
                                    "Phase12 daemon recovery after error"
                                )
                            ),
                            Est = xat_expect_ok_tokens(
                                [CliBin, "--daemon-stop", "--daemon-dir", Ddir, "--json"],
                                ["\"ok\":true"],
                                "Phase12 daemon-stop"
                            ),
                            case (not (Eb =:= nil orelse Eb =:= [])) of
                                true -> Eb;
                                false -> case (not (Est =:= nil orelse Est =:= [])) of
                                    true -> Est;
                                    false -> xat_pass(
                                        T0,
                                        "Phase 12",
                                        "58x RT(-O1/-O2/GC64K)+19x SB(stack-guard/actor/jit-cap/fs-ro/list300/map/spawn/evac)+self-TCO/FBIP/LICM/verify-opt/daemon OK"
                                    )
                                end
                            end
                        end
                end
            end
    end.

%% Return the Phase 13A AVX2+FMA3 fixture sweeping `f64-vec` lengths 0..33, self-aliasing ops, negative indexing, and BigInt-to-f64 sets.
xat_p13a_src() ->
    string_join(
        [
            "(def- p13a-seq ((i i64) (n i64) (base f64) (acc list)) -> list",
            "  (if (fx>= i n) (reverse acc)",
            "    (p13a-seq (fx+ i 1) n base (cons (f64+ base (f64 i)) acc))))",
            "(def- p13a-id (x) x)",
            "(def- p13a-dyn-put (v) (put v -1 (f64 9)))",
            "(def- p13a-check-len ((n i64))",
            "  (let* ((xs (p13a-seq 0 n (f64 1) nil))",
            "         (ys (p13a-seq 0 n (f64 2) nil))",
            "         (fx (f64-vec-from-list xs))",
            "         (fy (f64-vec-from-list ys))",
            "         (fd (f64-vec-dot fx fy))",
            "         (fa (f64-vec-add fx fy))",
            "         (fm (f64-vec-mul fx fy))",
            "         (fs (f64-vec-scale fx (f64 3)))",
            "         (fxp (f64-vec-axpy (f64 2) fx fy))",
            "         (s0 (if (fx> n 0) (f64-vec-set fx 0 (f64 100)) fx))",
            "         (s1 (if (fx> n 0) (f64-vec-set fx -1 (f64 200)) fx))",
            "         (exp-sum (fx/ (fx* n (fx+ n 1)) 2)))",
            "    (list (f64-vec-len fx)",
            "          (f64->int fd)",
            "          (f64->int (f64-vec-sum fx))",
            "          (f64->int (f64-vec-sum fa))",
            "          (f64->int (f64-vec-sum fm))",
            "          (f64->int (f64-vec-sum fs))",
            "          (f64->int (f64-vec-sum fxp))",
            "          (if (fx> n 0) (f64->int (f64-vec-sum s0)) 0)",
            "          (if (fx> n 0) (f64->int (f64-vec-sum s1)) 0)",
            "          (fx= (f64->int (f64-vec-sum fx)) exp-sum))))",
            "(def- p13a-lens-loop ((ns list) (acc list)) -> list",
            "  (if (null ns) (reverse acc)",
            "    (p13a-lens-loop (cdr ns) (cons (p13a-check-len (car ns)) acc))))",
            "(def p13a-run ()",
            "  (let* ((lens (p13a-lens-loop '(0 1 2 3 4 5 7 8 9 15 16 17 31 32 33) nil))",
            "         (a33 (f64-vec-from-list (p13a-seq 0 33 (f64 1) nil)))",
            "         (alias (list (f64->int (f64-vec-dot a33 a33))",
            "                      (f64->int (f64-vec-sum (f64-vec-add a33 a33)))",
            "                      (f64->int (f64-vec-sum (f64-vec-axpy (f64 2) a33 a33)))",
            "                      (f64->int (f64-vec-sum a33))))",
            "         (big 1152921504606846976)",
            "         (fv0 (f64-vec-from-list (list (f64 1) (f64 2) (f64 3))))",
            "         (fv1 (f64-vec-set fv0 -1 5))",
            "         (fv2 (f64-vec-set fv1 0 big))",
            "         (fv3 (p13a-dyn-put fv2))",
            "         (fv4 (put (p13a-id fv2) -1 (f64 11))))",
            "    (list lens alias",
            "          (list (f64->int (f64-vec-ref fv1 2))",
            "                (f64->int (f64-vec-ref fv0 2))",
            "                (f64> (f64-vec-ref fv2 0) (f64 1000000000000000000))",
            "                (= (f64->int (f64-vec-ref fv2 0)) big)",
            "                (f64->int (f64-vec-ref fv3 2))",
            "                (f64->int (f64-vec-ref fv2 2))",
            "                (f64->int (f64-vec-ref fv4 2))))))"
        ],
        "\n"
    ).

%% Phase 13A: verify AVX2+FMA3 `f64-vec` operations across -O1, -O2, GC64K, `ldd`, and `objdump`.
% !caps: (!io !fs !exec)
xat_run_p13a(Comp, Td) ->
    Lp = xat_put_file(Td, "p13a_avx2.aln", xat_p13a_src()),
    Bp1 = xat_path_join(Td, "p13a_o1_elf"),
    Bp2 = xat_path_join(Td, "p13a_o2_elf"),
    ExpLens = "((0 0 0 0 0 0 0 0 0 t) (1 2 1 3 2 3 4 100 200 t) (2 8 3 8 8 9 11 102 201 t) (3 20 6 15 20 18 21 105 203 t) (4 40 10 24 40 30 34 109 206 t) (5 70 15 35 70 45 50 114 210 t) (7 168 28 63 168 84 91 127 221 t) (8 240 36 80 240 108 116 135 228 t) (9 330 45 99 330 135 144 144 236 t) (15 1360 120 255 1360 360 375 219 305 t) (16 1632 136 288 1632 408 424 235 320 t) (17 1938 153 323 1938 459 476 252 336 t) (31 10912 496 1023 10912 1488 1519 595 665 t) (32 11968 528 1088 11968 1584 1616 627 696 t) (33 13090 561 1155 13090 1683 1716 660 728 t))",
    ExpOut = ("(" ++ ExpLens ++ " (12529 1122 1683 561) (5 3 t t 9 5 11))"),
    xat_parity_bins(Comp, Lp, Bp1, Bp2, "p13a-run", ExpOut, "Phase13A").

%% Return the Phase 13B flat-vector FBIP fixture (`i64-vec`, `vec`, `f64-vec`, `axpy`, aliasing CoW safety, const literals, and `rev-vlin-log` eval order).
xat_p13b_src() ->
    string_join(
        [
            "(def- fbip-i64-fill ((i i64) (n i64) (v i64-vec)) -> i64-vec",
            "  (if (fx>= i n) v",
            "    (fbip-i64-fill (fx+ i 1) n (i64-vec-set v i (fx+ i 1)))))",
            "(def- fbip-vec-fill ((i i64) (n i64) (v vec)) -> vec",
            "  (if (fx>= i n) v",
            "    (fbip-vec-fill (fx+ i 1) n (vec-set v (fxmod i 10) (fx+ i 1)))))",
            "(def- p13b-vec-sum ((v vec) (i i64) (n i64) (acc i64)) -> i64",
            "  (if (fx>= i n) acc",
            "    (p13b-vec-sum v (fx+ i 1) n (fx+ acc (vec-ref v i)))))",
            "(def- p13b-f64-list ((n i64) (val f64) (acc list)) -> list",
            "  (if (fx<= n 0) acc (p13b-f64-list (fx- n 1) val (cons val acc))))",
            "(def- fbip-f64-set ((i i64) (n i64) (v f64-vec)) -> f64-vec",
            "  (if (fx>= i n) v",
            "    (fbip-f64-set (fx+ i 1) n (f64-vec-set v (fxmod i 20) (f64 (fx+ i 1))))))",
            "(def- fbip-f64-axpy ((i i64) (n i64) (x f64-vec) (y f64-vec)) -> f64-vec",
            "  (if (fx>= i n) y",
            "    (fbip-f64-axpy (fx+ i 1) n x (f64-vec-axpy (f64 1) x y))))",
            "(def- p13b-const-step ((v vec) (n i64)) -> vec",
            "  (if (fx<= n 0) v (p13b-const-step (vec-set v 1 (fx+ n 10)) (fx- n 1))))",
            "(def- rev-vlin-log ((v i64-vec) (n i64)) !io",
            "  (if (<= n 0) v",
            "    (rev-vlin-log",
            "      (i64-vec-set v 0 (let ((_ (print \"A\"))) (- n 1)))",
            "      (let ((_ (print \"B\"))) (- (i64-vec-ref v 0) 1)))))",
            "(def p13b-run () !io",
            "  (let* ((vi (fbip-i64-fill 0 2000 (i64-vec-make 2000 0)))",
            "         (vv (fbip-vec-fill 0 50 (vec 0 0 0 0 0 0 0 0 0 0)))",
            "         (vf (fbip-f64-set 0 500 (f64-vec-from-list (p13b-f64-list 20 (f64 0) nil))))",
            "         (x32 (f64-vec-from-list (p13b-f64-list 32 (f64 1) nil)))",
            "         (va (fbip-f64-axpy 0 500 x32 (f64-vec-from-list (p13b-f64-list 32 (f64 0) nil))))",
            "         (al (let ((x (i64-vec-make 10 7)))",
            "               (let ((y (fbip-i64-fill 0 10 x)))",
            "                 (list (i64-vec-sum x) (i64-vec-sum y)))))",
            "         (c #(1 2 3 4))",
            "         (u1 (vec-set c 1 99))",
            "         (u2 (p13b-const-step #(1 2 3 4) 5))",
            "         (rl (rev-vlin-log (i64-vec-make 2 10) 3)))",
            "    (list (i64-vec-sum vi)",
            "          (p13b-vec-sum vv 0 10 0)",
            "          (f64->int (f64-vec-sum vf))",
            "          (f64->int (f64-vec-sum va))",
            "          (f64->int (f64-vec-sum x32))",
            "          al",
            "          (list (vec-ref c 1) (vec-ref u1 1) (vec-ref u2 1) (equal c #(1 2 3 4)))",
            "          (i64-vec-sum rl)",
            "          (i64-vec-ref rl 0)",
            "          (i64-vec-ref rl 1))))"
        ],
        "\n"
    ).

%% Phase 13B: verify flat-vector FBIP and aliasing CoW preservation across -O1, -O2, GC64K, `ldd`, and `objdump`.
% !caps: (!io !fs !exec)
xat_run_p13b(Comp, Td) ->
    Lp = xat_put_file(Td, "p13b_fbip.aln", xat_p13b_src()),
    Bp1 = xat_path_join(Td, "p13b_o1_elf"),
    Bp2 = xat_path_join(Td, "p13b_o2_elf"),
    ExpOut = ("A\nB\nA\nB\nA\nB\nA\nB\n" ++ "(2001000 455 9810 16000 32 (70 55) (2 99 11 t) 16 6 10)"),
    xat_parity_bins(Comp, Lp, Bp1, Bp2, "p13b-run", ExpOut, "Phase13B").

%% Return the Phase 13C fixture testing self-TCO LICM (`xmm12..15` + shadowing), call-free GPR regalloc (`cf-let-bug`, 6-arg str), and leaf string `case`.
xat_p13c_src() ->
    string_join(
        [
            "(struct vec3 (x f64) (y f64) (z f64))",
            "(def- p13c-dot-loop ((i i64) (n i64) (a vec3) (b vec3) (acc f64)) -> f64",
            "  (if (fx>= i n) acc",
            "    (p13c-dot-loop (fx+ i 1) n a b",
            "      (f64+ acc (f64+ (f64* (vec3-x a) (vec3-x b))",
            "                      (f64+ (f64* (vec3-y a) (vec3-y b))",
            "                            (f64* (vec3-z a) (vec3-z b))))))))",
            "(def- p13c-licm-shadow ((i i64) (n i64) (a vec3) (other vec3) (acc f64)) -> f64",
            "  (if (fx>= i n) acc",
            "    (let ((ax (vec3-x a))",
            "          (ox (let ((a other)) (vec3-x a))))",
            "      (p13c-licm-shadow (fx+ i 1) n a other (f64+ acc (f64+ ax ox))))))",
            "(def- p13c-licm-shadow2 ((i i64) (n i64) (a vec3) (other vec3) (acc f64)) -> f64",
            "  (if (fx>= i n) acc",
            "    (let ((ay (vec3-y a))",
            "          (oy (let* ((tmp a) (a other)) (f64+ (vec3-y tmp) (vec3-y a)))))",
            "      (p13c-licm-shadow2 (fx+ i 1) n a other (f64+ acc (f64+ ay oy))))))",
            "(def- cf-let-bug ((n i64) (p1 i64) (p2 i64) (p3 i64) (acc i64)) -> i64",
            "  (if (fx<= n 0) acc",
            "    (let ((a (fx+ p1 1))",
            "          (b (fx+ p2 2)))",
            "      (cf-let-bug (fx- n 1) (fx+ p1 1) (fx+ p2 1) (fx+ p3 1) (fx+ acc (fx+ a (fx+ b p3)))))))",
            "(def- p13c-cf6-str ((s str) (i i64) (n i64) (k1 i64) (k2 i64) (acc i64)) -> i64",
            "  (if (fx>= i n) acc",
            "    (let ((j (if (fx>= k1 n) (fx- k1 n) k1)))",
            "      (let ((c1 (byte s i))",
            "            (c2 (char-code-at s j)))",
            "        (p13c-cf6-str s (fx+ i 1) n (fx+ j 1) (fx+ k2 c1) (fx+ acc (fx+ c1 (fx+ c2 k2))))))))",
            "(def- es-drop-fact-bridges (xs)",
            "  (if (null xs) nil",
            "    (case (car xs)",
            "      ((\"about\" \"of\" \"on\" \"out\" \"regarding\" \"that\" \"to\")",
            "       (es-drop-fact-bridges (cdr xs)))",
            "      (else xs))))",
            "(def p13c-run ()",
            "  (let ((a (make-vec3 (f64 1) (f64 2) (f64 3)))",
            "        (b (make-vec3 (f64 4) (f64 5) (f64 6)))",
            "        (s1 (make-vec3 (f64 3) (f64 5) (f64 0)))",
            "        (s2 (make-vec3 (f64 10) (f64 20) (f64 0))))",
            "    (list (f64->int (p13c-dot-loop 0 0 a b (f64 0)))",
            "          (f64->int (p13c-dot-loop 0 10000 a b (f64 0)))",
            "          (f64->int (p13c-licm-shadow 0 100 s1 s2 (f64 0)))",
            "          (f64->int (p13c-licm-shadow2 0 50 s1 s2 (f64 0)))",
            "          (cf-let-bug 10 1 2 3 0)",
            "          (p13c-cf6-str \"ABCD\" 0 4 2 1 0)",
            "          (p13c-cf6-str \"Z\" 0 0 0 5 42)",
            "          (es-drop-fact-bridges '(\"about\" \"of\" \"on\" \"out\" \"regarding\" \"that\" \"to\" \"fact\" \"on\"))",
            "          (es-drop-fact-bridges '(\"of\" \"that\"))",
            "          (es-drop-fact-bridges nil))))"
        ],
        "\n"
    ).

%% Phase 13C: verify self-TCO LICM, call-free GPR allocation, and leaf string `case` across -O1, -O2, GC64K, `ldd`, and `objdump`.
% !caps: (!io !fs !exec)
xat_run_p13c(Comp, Td) ->
    Lp = xat_put_file(Td, "p13c_licm_cf.aln", xat_p13c_src()),
    Bp1 = xat_path_join(Td, "p13c_o1_elf"),
    Bp2 = xat_path_join(Td, "p13c_o2_elf"),
    ExpOut = "(0 320000 1300 1500 225 930 42 (\"fact\" \"on\") nil nil)",
    xat_parity_bins(Comp, Lp, Bp1, Bp2, "p13c-run", ExpOut, "Phase13C").

%% Return the 33-check JIT sandbox capability/nesting/cost/stack fixture (blocks `jit` escalation, `xa-try` nesting, deep ASTs, and compile-time DoS).
xat_sec_sandbox_src() ->
    string_join(
        [
            "(def sec-err (r m) (and (vecp r) (and (eq (at r 0) 'err) (equal (at r 1) m))))",
            "(def sec-ok-val (r v) (and (vecp r) (and (eq (at r 0) 'ok) (equal (at r 1) v))))",
            "(def sec-sb (forms caps) !jit (xa-jit-sandbox forms \"f\" (list 9) caps 1048576 100000))",
            "(def sec-sbb (forms caps) !jit (xa-jit-sandbox forms \"f\" (list 9) caps 268435456 100000000))",
            "(def sec-rec () !jit (xa-jit-sandbox '((def g (n) (+ 1 (g (+ n 1)))) (def f (x) (g 0))) \"f\" (list 9) \"none\" 1048576 100000000))",
            "(def sec-nest (n acc) (if (<= n 0) acc (sec-nest (- n 1) (list '+ 1 acc))))",
            "(def sec-iota (n acc) (if (<= n 0) acc (sec-iota (- n 1) (cons n acc))))",
            "(def sec-rep (n x acc) (if (<= n 0) acc (sec-rep (- n 1) x (cons x acc))))",
            "(def sec-an (i) (sym (cat \"a\" (str i))))",
            "(def sec-binds (n acc) (if (<= n 0) acc (sec-binds (- n 1) (cons (list (sec-an n) n) acc))))",
            "(def sec-xbinds (n acc) (if (<= n 0) acc (sec-xbinds (- n 1) (cons (list (sec-an n) 'x) acc))))",
            "(def sec-vars (n acc) (if (<= n 0) acc (sec-vars (- n 1) (cons (sec-an n) acc))))",
            "(def sec-nlam (n acc) (if (<= n 0) acc (sec-nlam (- n 1) (list 'lambda '() acc))))",
            "(def sec-cost () \"Sandbox source too expensive to compile (n-ary + - * argument budget, lambda nesting > 24 or lambda capture budget exceeded)\")",
            "(def sec-def (body) (list (list 'def 'f '(x) body)))",
            "(def sec-timed (body) (!io !jit)",
            "  (let* ((t0 (sys-time-ns))",
            "         (r (sec-sb (sec-def body) \"none\"))",
            "         (ms (/ (- (sys-time-ns) t0) 1000000)))",
            "    (list r ms)))",
            "(def sec-fast-err (tr m) (and (sec-err (car tr) m) (< (car (cdr tr)) 2000)))",
            "(def sec-fast-ok (tr v) (and (sec-ok-val (car tr) v) (< (car (cdr tr)) 2000)))",
            "(def sec-fast-clo (tr) (and (sec-err (car tr) \"JIT function cannot return closure\") (< (car (cdr tr)) 2000)))",
            "(def sec-capbody (n) (list 'let (sec-binds n nil) (list 'len (list 'funcall (list 'lambda '() (cons 'list (sec-vars n nil)))))))",
            "(def sec-calls (n acc) (if (<= n 0) acc (sec-calls (- n 1) (cons (list (sec-an n)) acc))))",
            "(def sec-worker (parent) (!actors !jit) (send parent (sec-rec)))",
            "(def sec-actor () (!actors !jit) (progn (spawn sec-worker (list (self))) (sec-err (recv) \"Sandbox stack limit exceeded\")))",
            "(def sec-loop (n) !jit (if (<= n 0) t (if (sec-err (sec-rec) \"Sandbox stack limit exceeded\") (sec-loop (- n 1)) nil)))",
            "(def sec-run () (!io !jit !try !actors !dyn)",
            "  (let* ((r-jit (sec-sb '((def f (x) !jit (xa-jit-call '((def h () 42)) \"h\" nil))) \"jit\"))",
            "         (r-all (sec-sb '((def f (x) !jit (xa-jit-call '((def h () 42)) \"h\" nil))) \"all\"))",
            "         (r-alias (sec-sb '((def f (x) (!jit !dyn) (let ((k xa-jit-call)) (k '((def h () 42)) \"h\" nil)))) \"all\"))",
            "         (r-nest (sec-sb '((def f (x) !jit (xa-jit-sandbox '((def h (y) 42)) \"h\" (list 1) \"all\" 100000000 100000000))) \"all\"))",
            "         (r-argcall (xa-jit-sandbox '((def f (k) (k '((def h () 42)) \"h\" nil))) \"f\" (list xa-jit-call) \"none\" 1048576 100000))",
            "         (r-argsb (xa-jit-sandbox '((def f (k) (k '((def h (y) 42)) \"h\" (list 1) \"none\" 100000 100000))) \"f\" (list xa-jit-sandbox) \"none\" 1048576 100000))",
            "         (r-argtry (xa-jit-sandbox '((def f (k) (k (lambda () 1)))) \"f\" (list xa-try) \"none\" 1048576 100000))",
            "         (r-nest2 (sec-sb '((def f (x) !jit (xa-jit-sandbox '((def h (y) 42)) \"h\" (list 1) \"jit\" 100000 100000))) \"jit\"))",
            "         (r-try-jit (sec-sb '((def f (x) !try (xa-try (lambda () 1)))) \"jit\"))",
            "         (r-try (sec-sb '((def f (x) !try (xa-try (lambda () 1)))) \"try\"))",
            "         (r-try-all (sec-sb '((def f (x) !try (xa-try (lambda () 1)))) \"all\"))",
            "         (h-jit (xa-jit-call '((def h (x) (* x 6))) \"h\" (list 7)))",
            "         (h-try (xa-try (lambda () (+ 1 2))))",
            "         (r-rec (sec-rec))",
            "         (r-ok (sec-sb '((def f (x) (* x 2))) \"none\"))",
            "         (r-vec (sec-sbb '((def deepv (n x) (if (<= n 0) x (deepv (- n 1) (vec x)))) (def f (x) (len (str (deepv 1000000 nil))))) \"none\"))",
            "         (r-send (sec-sbb '((def deep (n x) (if (<= n 0) x (deep (- n 1) (list x)))) (def f (x) !actors (send (self) (deep 1000000 nil)))) \"actors\"))",
            "         (r-src (sec-sb (list (list 'def 'f '(x) (sec-nest 100000 0))) \"none\"))",
            "         (r-wide (sec-sb (list (list 'def 'f '(x) (list 'len (list 'quote (sec-iota 100000 nil))))) \"none\"))",
            "         (c-dos (sec-timed (list 'progn (cons '+ (sec-rep 2040 'x nil)) 'x)))",
            "         (c-plus-ok (sec-timed (cons '+ (sec-rep 300 'x nil))))",
            "         (c-plus-big (sec-timed (cons '* (sec-rep 600 'x nil))))",
            "         (c-lam25 (sec-timed (sec-nlam 25 1)))",
            "         (c-lam24 (sec-timed (sec-nlam 24 1)))",
            "         (c-cap-big (sec-timed (sec-capbody 2000)))",
            "         (c-cap-ok (sec-timed (sec-capbody 1000)))",
            "         (c-head-big (sec-timed (list 'let (sec-xbinds 1000 nil) (sec-nlam 24 (cons 'progn (sec-calls 1000 nil))))))",
            "         (c-head-ok (sec-timed (list 'let (sec-xbinds 300 nil) (sec-nlam 1 (cons 'progn (sec-calls 300 nil))))))",
            "         (r-src-ok (sec-sb (list (list 'def 'f '(x) (sec-nest 100 0))) \"none\"))",
            "         (r-bigframe (sec-sbb '((def g (k) (let ((a1 1) (a2 2) (a3 3) (a4 4) (a5 5) (a6 6) (a7 7) (a8 8) (a9 9) (a10 10) (a11 11) (a12 12)) (+ a1 (+ a12 (g (+ k 1)))))) (def f (x) (g 0))) \"none\")))",
            "    (list",
            "      (sec-err r-jit \"Capability error in f: declared !jit not allowed by module --caps\")",
            "      (sec-err r-all \"Capability error in f: declared !jit not allowed by module --caps\")",
            "      (sec-err r-alias \"Capability error in f: declared !jit not allowed by module --caps\")",
            "      (sec-err r-nest \"Capability error in f: declared !jit not allowed by module --caps\")",
            "      (sec-err r-argcall \"xa-jit-call is not allowed inside a sandbox\")",
            "      (sec-err r-argsb \"xa-jit-sandbox cannot be nested inside a sandbox or xa-try\")",
            "      (sec-err r-argtry \"xa-try is not available inside a sandbox\")",
            "      (sec-err r-nest2 \"Capability error in f: declared !jit not allowed by module --caps\")",
            "      (sec-err r-try-jit \"Capability error in f: declared !try not allowed by module --caps\")",
            "      (sec-err r-try \"xa-try is not available inside a sandbox\")",
            "      (sec-err r-try-all \"xa-try is not available inside a sandbox\")",
            "      (equal h-jit 42)",
            "      (and (vecp h-try) (eq (at h-try 0) 'ok))",
            "      (sec-err r-rec \"Sandbox stack limit exceeded\")",
            "      (sec-ok-val r-ok 18)",
            "      (sec-err r-vec \"Sandbox stack limit exceeded\")",
            "      (sec-err r-send \"Unserializable message value\\n\")",
            "      (sec-err r-src \"Sandbox source too large (list nesting > 256, > 2048 elements per list or > 10000 in total)\")",
            "      (sec-err r-wide \"Sandbox source too large (list nesting > 256, > 2048 elements per list or > 10000 in total)\")",
            "      (sec-ok-val r-src-ok 100)",
            "      (sec-err r-bigframe \"Sandbox stack limit exceeded\")",
            "      (sec-fast-err c-dos (sec-cost))",
            "      (sec-fast-ok c-plus-ok 2700)",
            "      (sec-fast-err c-plus-big (sec-cost))",
            "      (sec-fast-err c-lam25 (sec-cost))",
            "      (sec-fast-clo c-lam24)",
            "      (sec-fast-err c-cap-big (sec-cost))",
            "      (sec-fast-ok c-cap-ok 1000)",
            "      (sec-fast-err c-head-big (sec-cost))",
            "      (sec-fast-clo c-head-ok)",
            "      (sec-loop 12)",
            "      (sec-actor)",
            "      (equal (xa-jit-call '((def h (x) (* x 7))) \"h\" (list 6)) 42))))"
        ],
        "\n"
    ).

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_wrap(X) when is_integer(X) ->
    ((X + (1 bsl 60)) band ((1 bsl 61) - 1)) - (1 bsl 60).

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

al_try(Thunk) ->
    try {al_vec, [ok, Thunk()]}
    catch _:Reason -> {al_vec, [err, Reason]}
    end.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

