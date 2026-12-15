% [Alien pure view (erlang) | 63 fns, 0 structs | 55 effectful]
% effects: sys-exec=20, spawn=2
-module(alien_mod).
-export([xao_st_test_r3_root/3, xao_st_probe_lean/0, xao_st_rules_file/0, xao_st_cert_worker/5, xao_st_lean_chain/3, xao_st_test_opt_e2e_lean/3, xao_st_e2e_pair/5, xao_st_e2e_pairs/4, xao_st_test_opt_e2e/2, xao_st_test_w8_fixes/2, xao_st_test_t9a/2, xao_st_t9a_type_validation/4, xao_st_t9a_ret_union/2, xao_st_t9a_params_purity/3, xao_st_t9a_law_guards/2, xao_st_t9a_round_trip/2, xao_st_t9a_adversarial/2, xao_st_t9a_round2/2, xao_st_test_t9b/3, xao_st_t9b_eparam_headers/4, xao_st_t9b_eparam_decls/5, xao_st_t9b_vec_lengths/5, xao_st_t9b_ret_split/4, xao_st_t9b_e2e/3, xao_st_t9b_adversarial/3, xao_st_t9b_f4_imported_types/3, xao_st_test_t9c/2, xao_st_t9c_generic_headers/3, xao_st_t9c_macro_guard_impl/2, xao_st_t9c_parallel_parity/2, xao_st_test_t11/2, xao_st_test_t11_types/1, xao_st_test_t11_laws/1, xao_st_test_t11_taint/1, xao_st_test_t11_decl_taint/1, xao_st_test_t11_traits/2, xao_st_test_r29_soundness/2, xao_run_self_test_in/1, xao_self_test_dir_ok_p/1, xao_run_self_test_in_guarded/1, xao_run_self_test/0]).

%% Self-test review round 3: the declared-return root exception (cancel-demo in plain and Lean-cert mode, no exception
%% without a plain matching return type or below the root), trivial dropped if branches, and the run_verify live module.
% !caps: (!io !fs !exec !try)
xao_st_test_r3_root(Laws, TmpDir, Certs) ->
    CdSrc = "(def cancel-demo ((x i64) (y i64)) -> i64 (- (+ x y) y))",
    CdExp = [[def, 'cancel-demo', [[x, i64], [y, i64]], '->', i64, x]],
    CdP = xao_parse_program(CdSrc),
    CdLeanOk = case al_truthy(al_car(CdP)) of
        true ->
            begin
                {values, Of, Sv, Cr} = xao_optimize_program_guarded(al_cdr(CdP), Laws, 4, 250, true, TmpDir),
                case (Of =:= CdExp) of
                    true ->
                        case (al_at(Sv, 1) =:= 1) of
                            true ->
                                case (al_at(Sv, 2) =:= 1) of
                                    true ->
                                        xao_str_contains_p(xao_emit_lean_proof_text(Cr, Laws), "theorem opt_cancel_demo_sound");
                                    false -> nil
                                end;
                            false -> nil
                        end;
                    false -> nil
                end
            end;
        false -> nil
    end,
    OcLean = xao_st_r3_live_cert(Laws, TmpDir),
    OcThmOk = case al_truthy(xao_str_contains_p(OcLean, "theorem opt_cert_laws_certified")) of
        true ->
            case al_truthy(xao_str_contains_p(OcLean, "theorem opt_cert_steps_certified")) of
                true ->
                    case al_truthy(xao_str_contains_p(OcLean, "theorem opt_factor_demo_sound")) of
                        true ->
                            case al_truthy(xao_str_contains_p(OcLean, "theorem opt_cancel_demo_sound")) of
                                true ->
                                    case al_truthy(xao_str_contains_p(OcLean, "theorem opt_strength_demo_sound")) of
                                        true ->
                                            case al_truthy(xao_str_contains_p(OcLean, "theorem opt_dead_branch_demo_sound")) of
                                                true ->
                                                    case al_truthy(xao_str_contains_p(OcLean, "theorem opt_let_demo_sound")) of
                                                        true ->
                                                            case al_truthy(xao_str_contains_p(OcLean, "theorem opt_strict_let_demo_sound")) of
                                                                true ->
                                                                    xao_str_contains_p(OcLean, "(by exact isFixRes_evalFxShl _ _)");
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
    Iv = al_put(al_put(#{}, x, fix), y, fix),
    Lm = xao_build_law_map(Laws),
    St1 = [[['-', ['+', x, y], y], x, 'sub-add-cancel', fwd]],
    St2 = [[[list, ['+', x, 0]], [list, x], 'add-zero-r', fwd]],
    VkOk = case al_truthy(xao_verify_chain_loop_k(['-', ['+', x, y], y], x, St1, Lm, nil, #{}, Iv, i64)) of
        true ->
            case al_null(xao_verify_chain_loop_k(['-', ['+', x, y], y], x, St1, Lm, nil, #{}, Iv, nil)) of
                true ->
                    case al_null(xao_verify_chain_loop_k(['-', ['+', x, y], y], x, St1, Lm, nil, #{}, Iv, str)) of
                        true ->
                            case al_null(xao_verify_chain_loop_k([list, ['+', x, 0]], [list, x], St2, Lm, nil, #{}, Iv, i64)) of
                                true ->
                                    case al_truthy(xao_verify_chain_loop_k(
                                        ['+', 1, 2],
                                        3,
                                        [[['+', 1, 2], 3, 'const-fold', fwd]],
                                        Lm,
                                        nil,
                                        #{},
                                        Iv,
                                        i64
                                    )) of
                                        true ->
                                            al_null(xao_verify_chain_loop_k(
    ['+', 1, 2],
    3,
    [[['+', 1, 2], 3, 'const-fold', fwd]],
    Lm,
    nil,
    #{},
    Iv,
    str
));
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
    xao_all_pass(
        xao_st_check_guarded("r3-root-cancel-demo", CdSrc, CdExp, 1, TmpDir, Laws),
        xao_st_report(
            "r3-root-cancel-demo-lean",
            CdLeanOk,
            "cancel-demo rewritten and certified (opt_cancel_demo_sound) in Lean-cert mode"
        ),
        xao_st_kept_guarded_list(
            [
                al_cons("r3-root-no-return-type", "(def cancel-demo ((x i64) (y i64)) (- (+ x y) y))"),
                al_cons("r3-root-mismatched-type", "(def cancel-demo ((x i64) (y i64)) -> str (- (+ x y) y))")
            ],
            TmpDir,
            Laws
        ),
        xao_st_kept_guarded(
            "r3-root-excluded-defs",
            ("(def f1 ((x i64) (y i64)) -> i64 1 (- (+ x y) y)) (def (f2 a) ((x i64) (y i64) (z a)) -> i64 (- (+ x y) y))" ++ " (def f3 ((x i64) (y i64)) -> i64 (ensures (> result 0)) (- (+ x y) y))" ++ " (def f4 ((x i64) (y i64)) -> (i64 (> result 0)) (- (+ x y) y)) (def f5 ((x i64) (y i64)) -> bool (- (+ x y) y))"),
            TmpDir,
            Laws
        ),
        xao_st_check_guarded(
            "r3-root-forms",
            ("(def a () -> i64 (+ 1 2)) (def b ((x i64)) -> i64 (car (cons x 0))) (def c () -> string (and t \"s\"))" ++ " (def e () -> symbol (car (cons (quote q) 0))) (def g ((x i64)) -> fixnum (* x 1))"),
            [
                [def, a, nil, '->', i64, 3],
                [def, b, [[x, i64]], '->', i64, x],
                [def, c, nil, '->', string, "s"],
                [def, e, nil, '->', symbol, [quote, q]],
                [def, g, [[x, i64]], '->', fixnum, x]
            ],
            5,
            TmpDir,
            Laws
        ),
        xao_st_check_text(
            "r3-root-float",
            "(def d () -> float (or nil 1.5)) (def k () -> f64 (+ 1.5 0))",
            "(def d nil -> float 1.5)\n\n(def k nil -> f64 (+ 1.5 0))\n",
            Laws
        ),
        xao_st_kept_guarded(
            "r3-root-kept-cases",
            ("(def a () (+ 1 2)) (def b () -> str (+ 1 2)) (def c ((x i64) (y i64)) -> i64 (car (cons x (fx+ y 1))))" ++ " (def d ((x i64)) -> i64 (if t x \"s\")) (def e ((x i64) (c bool)) -> i64 (if c (+ x 0) x))" ++ " (def f ((x i64)) -> i64 (list (+ x 0))) (def g () -> i64 (car (cons 1 undefined-var)))"),
            TmpDir,
            Laws
        ),
        xao_st_report(
            "r3-root-verifier",
            VkOk,
            "root narrowing and generic folds verify only on the whole expression with the declared class; nested narrowing never"
        ),
        xao_st_kept_guarded(
            "r3-if-drop-trivial",
            "(def f () (if t 1 (fx+ undefined 1))) (def g ((x i64)) (if nil (fx+ x 1) 5))",
            TmpDir,
            Laws
        ),
        xao_st_report(
            "r3-live-module-8-theorems",
            OcThmOk,
            "run_verify live module: rewritten=6 verified=6 with all 8 required theorems and a direct fx closure guard"
        ),
        case (al_len(OcLean) =:= 0) of
            true -> xao_st_report("r3-live-module-lean-kernel", nil, "no certificate emitted");
            false -> xao_st_defer_kernel_check("r3-live-module-lean-kernel", OcLean, Certs)
        end
    ).

%% Locate a trusted Lean 4 executable like alien-verify does (PATH hit, else an owner-verified ~/.local or ~/.elan
%% install); nil when absent.
% !caps: (!fs-ro !exec)
xao_st_probe_lean() ->
    ShCmd = "chk() { [ -O \"$1\" ] || return 1; m=$(ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ????????w*) return 1;; ?????w*) set -- \"$1\" $m; g=$(id -gn 2>/dev/null) || return 1; [ \"$5\" = \"$g\" ] || return 1;; esac; return 0; }; p=$(command -v lean 2>/dev/null || true); case \"$p\" in /*) ;; *) p=;; esac; if [ -n \"$p\" ] && [ -f \"$p\" ] && [ -x \"$p\" ]; then printf %s \"$p\"; else nl='\n'; case \"$HOME\" in /*) case \"$HOME\" in */..|*/../*|*\"$nl\"*) ;; *) for c in \"$HOME/.local/lean4/bin/lean\" \"$HOME/.local/bin/lean\" \"$HOME/.elan/bin/lean\"; do if [ -f \"$c\" ] && [ -x \"$c\" ] && chk \"${c%/*}\" && chk \"$c\"; then printf %s \"$c\"; break; fi; done ;; esac ;; esac; fi",
    Ex = sys_exec(["/bin/sh", "-c", ShCmd], ""),
    Out = al_nth(1, Ex),
    case ((al_len(Out) > 0) andalso (al_at(Out, 0) =:= 47) andalso al_truthy(xao_executable_p(Out))) of
        true -> Out;
        false -> nil
    end.

%% bench/verify/alien_opt_rules.lean of the checkout this binary was built in, or nil.
% !caps: (!fs-ro !exec)
xao_st_rules_file() ->
    Ex = sys_exec(["/bin/sh", "-c", "exec /usr/bin/readlink -n -- \"/proc/$PPID/exe\""], ""),
    Path = al_nth(1, Ex),
    Cand = case ((al_car(Ex) =:= 0) andalso (al_len(Path) > 0) andalso (al_at(Path, 0) =:= 47)) of
        true -> xao_path_join(xao_dirname(xao_dirname(Path)), "bench/verify/alien_opt_rules.lean");
        false -> nil
    end,
    case ((not (Cand =:= nil orelse Cand =:= [])) andalso al_truthy(xao_regular_file_p(Cand))) of
        true -> Cand;
        false -> nil
    end.

%% Compile the trusted rule module once in private self-test scratch; never reuse a persistent .olean. The module is
%% the critical path of the self-test, so Lean elaborates its independent declarations on 4 threads.
% local
% !caps: (!fs !exec)
% -spec xao_st_prepare_lean(string()) -> list().
xao_st_prepare_lean(TmpDir) ->
    Lean = xao_st_probe_lean(),
    Rules = xao_st_rules_file(),
    case (Lean =:= nil orelse Lean =:= []) of
        true -> al_vec([skip, "lean not found"]);
        false -> case (Rules =:= nil orelse Rules =:= []) of
            true -> al_vec([skip, "bench/verify/alien_opt_rules.lean not found"]);
            false -> Rl = xao_path_join(TmpDir, "alien_opt_rules.lean"),
            _W = write_file(Rl, read_file(Rules)),
            R = sys_exec(
                [Lean, "-j", "4", "-R", TmpDir, "-o", xao_path_join(TmpDir, "alien_opt_rules.olean"), Rl],
                ""
            ),
            Diag = (al_nth(1, R) ++ al_nth(2, R)),
            case ((al_car(R) =:= 0) andalso (not al_truthy(xao_str_contains_p(Diag, "sorry")))) of
                true -> al_vec([ok, Lean]);
                false -> al_vec([fail, ("Lean rule module: " ++ al_str(al_car(R)) ++ " " ++ Diag)])
            end
        end
    end.

%% Lean certificate of the run_verify live module (xao-st-test-r3-root) in Lean-certificate mode, or "" unless all six
%% defs were rewritten and verified.
% local
% !caps: (!fs-ro !try)
% -spec xao_st_r3_live_cert(any(), string()) -> string().
xao_st_r3_live_cert(Laws, TmpDir) ->
    OcP = xao_parse_program(("(def factor-demo ((a i64) (b i64) (c i64)) -> i64 (+ (* a b) (* a c)))\n" ++ "(def cancel-demo ((x i64) (y i64)) -> i64 (- (+ x y) y))\n" ++ "(def strength-demo ((x i64)) -> i64 (fx* x 8))\n" ++ "(def dead-branch-demo ((c bool) (x i64) (y i64)) -> i64 (+ (if t x y) (if c y y)))\n" ++ "(def let-demo ((x i64) (y i64)) -> i64 (let* ((a (+ x 0)) (b (fx* a 4))) (- (+ b y) y)))\n" ++ "(def strict-let-demo (x) (let ((a (car x))) (if a 1 1)))\n")),
    case al_truthy(al_car(OcP)) of
        true ->
            {values, _Of, Sv, Cr} = xao_optimize_program_guarded(al_cdr(OcP), Laws, 4, 250, true, TmpDir),
            case ((al_at(Sv, 1) =:= 6) andalso (al_at(Sv, 2) =:= 6)) of
                true -> xao_emit_lean_proof_text(Cr, Laws);
                false -> ""
            end;
        false -> ""
    end.

%% Lean certificate of the T9B F2 router-let program (xao-st-test-t9b), or "" unless it rewrote exactly as expected.
% local
% -spec xao_st_t9b_f2_cert(any()) -> string().
xao_st_t9b_f2_cert(Laws) ->
    F2P = xao_parse_program(("(struct (Router !e) (h (fn (i64) i64 !e)))\n" ++ "(def (f !e) ((r (Router !e)) (n i64)) -> i64 !e (fx* (let (((w (Router !e)) r)) n) 8))\n")),
    case al_truthy(al_car(F2P)) of
        true ->
            {values, Of, Sv, Cr} = xao_optimize_program_cert_ex(al_cdr(F2P), Laws, 4, 250, true),
            case ((Of =:= [
                    [struct, [router, '!e'], [h, [fn, [i64], i64, '!e']]],
                    [
                        def,
                        [f, '!e'],
                        [[r, [router, '!e']], [n, i64]],
                        '->',
                        i64,
                        '!e',
                        [fxshl, ['let', [[[w, [router, '!e']], r]], n], 3]
                    ]
                ]) andalso
                (al_at(Sv, 1) =:= 1) andalso
                (al_at(Sv, 2) =:= 1)) of
                true -> xao_emit_lean_proof_text(Cr, Laws);
                false -> ""
            end;
        false -> ""
    end.

%% The (name . certificate) list the background Lean chain kernel-checks, in reporting order.
% local
% !caps: (!fs-ro !try)
% -spec xao_st_kernel_certs(any(), string()) -> list(any()).
xao_st_kernel_certs(Laws, TmpDir) ->
    [
        al_cons("r3-live-module-lean-kernel", xao_st_r3_live_cert(Laws, TmpDir)),
        al_cons("opt-e2e-lean-kernel", xao_st_opt_e2e_lean_cert(Laws, TmpDir)),
        al_cons("t9b-f2-lean-kernel-router-let", xao_st_t9b_f2_cert(Laws))
    ].

%% Certificate queued under name, or nil.
% local
% -spec xao_st_cert_text(string(), list(any())) -> any().
xao_st_cert_text(Name, Certs) ->
    case (Certs =:= nil orelse Certs =:= []) of
        true -> nil;
        false -> case (al_car(al_car(Certs)) =:= Name) of
            true -> al_cdr(al_car(Certs));
            false -> xao_st_cert_text(Name, al_cdr(Certs))
        end
    end.

%% A kernel check runs in the background Lean chain and is reported after the last test; at the test's own position
%% only confirm that the certificate it built is exactly the one queued for checking.
% local
% !caps: !io
% -spec xao_st_defer_kernel_check(string(), string(), list(any())) -> boolean().
xao_st_defer_kernel_check(Name, LeanTxt, Certs) ->
    case (xao_st_cert_text(Name, Certs) =:= LeanTxt) of
        true -> true;
        false -> xao_st_report(Name, nil, "certificate differs from the one queued for the kernel check")
    end.

%% Kernel-check worker actor: write one certificate and check it against the compiled rules (LEAN_PATH = scratch),
%% replying (cert name (rc out err)) to parent; a raised error replies rc -1.
% !caps: (!actors !fs !exec !try)
% -spec xao_st_cert_worker(any(), string(), string(), string(), string()) -> any().
xao_st_cert_worker(Parent, Name, Lean, TmpDir, Txt) ->
    Cp = xao_path_join(TmpDir, (Name ++ ".lean")),
    R = al_try(fun() -> write_file(Cp, Txt),
    sys_exec(["/bin/sh", "-c", "LEAN_PATH=\"$1\" exec \"$2\" \"$3\"", "sh", TmpDir, Lean, Cp], "") end),
    (Parent ! [
    cert,
    Name,
    case (al_at(R, 0) =:= ok) of
        true -> al_at(R, 1);
        false -> [-1, "", ("kernel check raised: " ++ al_str(al_at(R, 1)))]
    end
]).

%% Spawn and monitor one kernel-check worker per nonempty certificate; returns the pid -> name map.
% local
% !caps: (!actors !fs !exec !try)
% -spec xao_st_spawn_cert_workers(string(), string(), list(any()), any()) -> any().
xao_st_spawn_cert_workers(Lean, TmpDir, Certs, Pids) ->
    case (Certs =:= nil orelse Certs =:= []) of
        true -> Pids;
        false ->
            C = al_car(Certs),
            case (al_len(al_cdr(C)) =:= 0) of
                true -> xao_st_spawn_cert_workers(Lean, TmpDir, al_cdr(Certs), Pids);
                false ->
                    Pid = spawn(fun() -> xao_st_cert_worker(self(), al_car(C), Lean, TmpDir, al_cdr(C)) end),
                    erlang:monitor(process, Pid),
                    xao_st_spawn_cert_workers(Lean, TmpDir, al_cdr(Certs), al_put(Pids, Pid, al_car(C)))
            end
    end.

%% Collect n worker replies into a name -> (rc out err) map; a worker that dies first counts as a failed check, and
%% the normal-exit notices are ignored.
% local
% !caps: (!actors)
% -spec xao_st_collect_certs(any(), any(), integer()) -> any().
xao_st_collect_certs(Pids, Results, N) ->
    case (N =< 0) of
        true -> Results;
        false ->
            Msg = receive AlMsg_1 -> AlMsg_1 end,
            case ((is_list(Msg) andalso Msg =/= []) andalso (al_car(Msg) =:= cert)) of
                true -> xao_st_collect_certs(Pids, al_put(Results, al_nth(1, Msg), al_nth(2, Msg)), al_wrap((N - 1)));
                false -> case ((is_list(Msg) andalso Msg =/= []) andalso
                    (al_car(Msg) =:= down) andalso
                    maps:is_key(al_nth(1, Msg), Pids) andalso
                    (not (al_nth(2, Msg) =:= normal)) andalso
                    (not maps:is_key(maps:get(al_nth(1, Msg), Pids, nil), Results))) of
                    true -> xao_st_collect_certs(
                        Pids,
                        al_put(Results, maps:get(al_nth(1, Msg), Pids, nil), [-1, "", "kernel check worker crashed"]),
                        al_wrap((N - 1))
                    );
                    false -> xao_st_collect_certs(Pids, Results, N)
                end
            end
    end.

%% Background half of the self-test, started before the first test: compile the trusted rule module once, then
%% kernel-check every queued certificate concurrently against it. Replies (lean-chain rules-result results) to parent.
% !caps: (!actors !fs !exec !try)
% -spec xao_st_lean_chain(any(), string(), list(any())) -> any().
xao_st_lean_chain(Parent, TmpDir, Certs) ->
    Rr = xao_st_prepare_lean(TmpDir),
    Res = case (al_at(Rr, 0) =:= ok) of
        true ->
            Pids = xao_st_spawn_cert_workers(al_at(Rr, 1), TmpDir, Certs, #{}),
            xao_st_collect_certs(Pids, #{}, al_len(Pids));
        false -> #{}
    end,
    (Parent ! ['lean-chain', Rr, Res]).

%% Start the background Lean chain under a monitor; returns its pid.
% local
% !caps: (!actors !fs !exec !try)
% -spec xao_st_start_lean_chain(string(), list(any())) -> any().
xao_st_start_lean_chain(TmpDir, Certs) ->
    Pid = spawn(fun() -> xao_st_lean_chain(self(), TmpDir, Certs) end),
    erlang:monitor(process, Pid),
    Pid.

%% Wait for the background Lean chain; a chain that dies first is reported as a failed rule-module build.
% local
% !caps: !actors
% -spec xao_st_await_lean_chain(any()) -> list().
xao_st_await_lean_chain(Pid) ->
    Msg = receive AlMsg_1 -> AlMsg_1 end,
    case ((is_list(Msg) andalso Msg =/= []) andalso (al_car(Msg) =:= 'lean-chain')) of
        true -> al_vec([al_nth(1, Msg), al_nth(2, Msg)]);
        false -> case ((is_list(Msg) andalso Msg =/= []) andalso
            (al_car(Msg) =:= down) andalso
            (al_nth(1, Msg) =:= Pid)) of
            true -> al_vec([al_vec([fail, ("Lean chain died: " ++ al_str(al_nth(2, Msg)))]), #{}]);
            false -> xao_st_await_lean_chain(Pid)
        end
    end.

%% Report the kernel checks in queue order like the inline checks did: SKIP without lean or rules, the build failure
%% for every check when the rule module failed, else exit 0 with no sorry for each nonempty certificate.
% local
% !caps: !io
% -spec xao_st_report_kernel_certs(list(any()), list(), any(), boolean()) -> boolean().
xao_st_report_kernel_certs(Certs, Rr, Results, Acc) ->
    case (Certs =:= nil orelse Certs =:= []) of
        true -> Acc;
        false ->
            Name = al_car(al_car(Certs)),
            Txt = al_cdr(al_car(Certs)),
            Status = al_at(Rr, 0),
            Detail = al_at(Rr, 1),
            Ok = case (Status =:= skip) of
                true -> print(("[SKIP] " ++ Name ++ ": " ++ Detail)),
                true;
                false -> case (not (Status =:= ok)) of
                    true -> xao_st_report(Name, nil, Detail);
                    false -> case (al_len(Txt) =:= 0) of
                        true -> xao_st_report(Name, nil, "no certificate emitted");
                        false -> R = al_map_get_or(Results, Name, [-1, "", "missing kernel check result"]),
                        Diag = (al_nth(1, R) ++ al_nth(2, R)),
                        Pass = ((al_car(R) =:= 0) andalso (not al_truthy(xao_str_contains_p(Diag, "sorry")))),
                        xao_st_report(
                            Name,
                            Pass,
                            case al_truthy(Pass) of
                                true -> "Lean-mode certificate kernel-checked (exit 0, no sorry)";
                                false ->
                                    ("lean exit " ++ al_str(al_car(R)) ++ " " ++ case (al_len(Diag) < 300) of
                                true -> Diag;
                                false -> al_sub(Diag, 0, 300)
                            end)
                            end
                        )
                    end
                end
            end,
            xao_st_report_kernel_certs(
                al_cdr(Certs),
                Rr,
                Results,
                case al_truthy(Acc) of true -> Ok; false -> nil end
            )
    end.

%% Join the background Lean chain after the last test and report its kernel checks.
% local
% !caps: (!io !actors)
% -spec xao_st_finish_lean_chain(any(), list(any())) -> boolean().
xao_st_finish_lean_chain(Pid, Certs) ->
    R = xao_st_await_lean_chain(Pid),
    xao_st_report_kernel_certs(Certs, al_at(R, 0), al_at(R, 1), true).

%% Source of the Lean-certificate-mode e2e parity program (xao-st-test-opt-e2e-lean): four certified rewrites and
%% three type-narrowing cases that must get no theorem.
% local
% -spec xao_st_opt_e2e_lean_src() -> string().
xao_st_opt_e2e_lean_src() ->
    ("(def fold ((x i64)) -> i64 (fx+ (fx* x 8) (fx+ 2 3)))\n" ++ "(def dead ((x i64) (y i64)) -> i64 (if t (fx+ x 0) y))\n" ++ "(def cancel-demo ((x i64) (y i64)) -> i64 (- (+ x y) y))\n" ++ "(def fold3 () -> i64 (+ 1 2))\n" ++ "(def n1 ((c bool)) (if c (+ (if t t 0) 1) 7))\n" ++ "(def n2 (c) (if c (string-length (car (cons 5 0))) 7))\n" ++ "(def n3 (c (y i64)) (if c (string-length (+ y 0)) 7))\n" ++ "(def main () (list (fold 5) (dead 1 2) (cancel-demo 3 4) (fold3) (n1 nil) (n2 nil) (n3 nil 2)))\n").

%% Lean certificate of the e2e parity program in Lean-certificate mode ("" when it does not parse).
% local
% !caps: (!fs-ro !try)
% -spec xao_st_opt_e2e_lean_cert(any(), string()) -> string().
xao_st_opt_e2e_lean_cert(Laws, TmpDir) ->
    Pres = xao_parse_program(xao_st_opt_e2e_lean_src()),
    case al_null(al_car(Pres)) of
        true -> "";
        false ->
            {values, _Of, _Sv, Cr} = xao_optimize_program_guarded(al_cdr(Pres), Laws, 4, 250, true, TmpDir),
            xao_emit_lean_proof_text(Cr, Laws)
    end.

%% E2E parity in Lean-certificate mode: the cert-mode output compiles and runs like the original, the type-narrowing
%% cases get no theorem, and the certificate kernel-checks with lean when it is installed (in the background chain).
% !caps: (!io !fs !exec !try)
xao_st_test_opt_e2e_lean(Laws, TmpDir, Certs) ->
    Comp = xao_resolve_compiler(),
    case (Comp =:= nil orelse Comp =:= []) of
        true -> xao_st_report("opt-e2e-lean-parity", nil, "alien-compiler binary not found");
        false ->
            Src = xao_st_opt_e2e_lean_src(),
            Pres = xao_parse_program(Src),
            case al_null(al_car(Pres)) of
                true -> xao_st_report("opt-e2e-lean-parity", nil, al_cdr(Pres));
                false ->
                    {values, Oforms, Sv, Cr} = xao_optimize_program_guarded(al_cdr(Pres), Laws, 4, 250, true, TmpDir),
                    LeanTxt = xao_emit_lean_proof_text(Cr, Laws),
                    Sp = xao_path_join(TmpDir, "lean-e2e-orig.aln"),
                    Op = xao_path_join(TmpDir, "lean-e2e-opt.aln"),
                    Sb = xao_path_join(TmpDir, "lean-e2e-orig.elf"),
                    Ob = xao_path_join(TmpDir, "lean-e2e-opt.elf"),
                    _W1 = write_file(Sp, Src),
                    _W2 = write_file(Op, xao_format_out(Oforms)),
                    C1 = sys_exec(
                        [Comp, "--call", "xa-compile-air-m4b-elf-packed", "--aln-file-arg", Sp, "--out-elf", Sb],
                        ""
                    ),
                    C2 = sys_exec(
                        [Comp, "--call", "xa-compile-air-m4b-elf-packed", "--aln-file-arg", Op, "--out-elf", Ob],
                        ""
                    ),
                    R1 = case (al_car(C1) =:= 0) of
                        true -> sys_exec([Sb, "--call", "main"], "");
                        false -> [1, ""]
                    end,
                    R2 = case (al_car(C2) =:= 0) of
                        true -> sys_exec([Ob, "--call", "main"], "");
                        false -> [1, ""]
                    end,
                    Par = ((al_car(C1) =:= 0) andalso
                        (al_car(C2) =:= 0) andalso
                        (al_car(R1) =:= 0) andalso
                        (al_car(R2) =:= 0) andalso
                        (al_nth(1, R1) =:= al_nth(1, R2))),
                    Thm = case al_truthy(xao_str_contains_p(LeanTxt, "theorem opt_fold_sound")) of
                        true ->
                            case al_truthy(xao_str_contains_p(LeanTxt, "theorem opt_dead_sound")) of
                                true ->
                                    case al_truthy(xao_str_contains_p(LeanTxt, "theorem opt_cancel_demo_sound")) of
                                        true ->
                                            case al_truthy(xao_str_contains_p(LeanTxt, "theorem opt_fold3_sound")) of
                                                true ->
                                                    ((not al_truthy(xao_str_contains_p(LeanTxt, "theorem opt_n1_sound"))) andalso
                                                        (not al_truthy(xao_str_contains_p(LeanTxt, "theorem opt_n2_sound"))) andalso
                                                        (not al_truthy(xao_str_contains_p(LeanTxt, "theorem opt_n3_sound"))));
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end,
                    Ok = case al_truthy(Par) of
                        true ->
                            case al_truthy(Thm) of
                                true ->
                                    ((al_at(Sv, 1) =:= 4) andalso (al_at(Sv, 2) =:= 4));
                                false -> nil
                            end;
                        false -> nil
                    end,
                    case al_truthy(xao_st_report(
                        "opt-e2e-lean-parity",
                        Ok,
                        ("cert-mode rewritten=" ++ al_str(al_at(Sv, 1)) ++ " verified=" ++ al_str(al_at(Sv, 2)) ++ case al_truthy(Par) of
                            true -> " parity=EXACT";
                            false -> " parity=MISMATCH"
                        end ++ case al_truthy(Thm) of
                            true -> "";
                            false -> " theorems=WRONG"
                        end)
                    )) of
                        true ->
                            xao_st_defer_kernel_check("opt-e2e-lean-kernel", LeanTxt, Certs);
                        false -> nil
                    end
            end
    end.

%% Compile both sides independently and wait for both exit codes before running either binary.
% local
% !caps: !exec
% -spec xao_st_compile_parity(string(), string(), string(), string(), string()) -> integer().
xao_st_compile_parity(Comp, Sp, Op, Sb, Ob) ->
    al_car(sys_exec(
    [
        "/bin/sh",
        "-c",
        ("\"$1\" --call xa-compile-air-m4b-elf-packed --aln-file-arg \"$2\" --out-elf \"$4\" & orig=$!; " ++ "\"$1\" --call xa-compile-air-m4b-elf-packed --aln-file-arg \"$3\" --out-elf \"$5\"; opt_rc=$?; " ++ "wait \"$orig\" || exit 101; [ \"$opt_rc\" = 0 ] || exit 102"),
        "sh",
        Comp,
        Sp,
        Op,
        Sb,
        Ob
    ],
    ""
)).

%% E2E parity for one program: compile both versions, then require identical run exit codes and output.
% !caps: (!io !fs !exec !try)
xao_st_e2e_pair(Comp, TmpDir, Tag, Src, Laws) ->
    Pres = xao_parse_program(Src),
    case al_null(al_car(Pres)) of
        true -> al_cons(nil, (Tag ++ ": " ++ al_cdr(Pres)));
        false ->
            {values, Oforms, Sv, _Cr} = xao_optimize_program_guarded(al_cdr(Pres), Laws, 4, 250, nil, TmpDir),
            Sp = xao_path_join(TmpDir, (Tag ++ "-orig.aln")),
            Op = xao_path_join(TmpDir, (Tag ++ "-opt.aln")),
            Sb = xao_path_join(TmpDir, (Tag ++ "-orig.elf")),
            Ob = xao_path_join(TmpDir, (Tag ++ "-opt.elf")),
            _W1 = write_file(Sp, Src),
            _W2 = write_file(Op, xao_format_out(Oforms)),
            Rc = xao_st_compile_parity(Comp, Sp, Op, Sb, Ob),
            case (Rc =:= 101) of
                true -> al_cons(nil, (Tag ++ ": original failed to compile"));
                false -> case (not (Rc =:= 0)) of
                    true -> al_cons(nil, (Tag ++ ": optimized output or compile driver failed (exit " ++ al_str(Rc) ++ ")"));
                    false -> R1 = sys_exec([Sb, "--call", "main"], ""),
                    R2 = sys_exec([Ob, "--call", "main"], ""),
                    case ((al_car(R1) =:= al_car(R2)) andalso (al_nth(1, R1) =:= al_nth(1, R2))) of
                        true -> al_cons(true, (Tag ++ " rewritten=" ++ al_str(al_at(Sv, 1))));
                        false -> al_cons(nil, (Tag ++ ": run mismatch " ++ al_str(al_car(R1)) ++ "/" ++ al_str(al_car(R2)) ++ " " ++ format_sexp(al_nth(1, R1)) ++ " vs " ++ format_sexp(al_nth(1, R2))))
                    end
                end
            end
    end.

%% Run every e2e parity program, stopping at the first mismatch; returns (ok . detail).
% !caps: (!io !fs !exec !try)
xao_st_e2e_pairs(Comp, TmpDir, Items, Laws) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> al_cons(true, "");
        false ->
            R = xao_st_e2e_pair(Comp, TmpDir, al_car(al_car(Items)), al_cdr(al_car(Items)), Laws),
            case al_truthy(al_car(R)) of
                true -> xao_st_e2e_pairs(Comp, TmpDir, al_cdr(Items), Laws);
                false -> R
            end
    end.

%% E2E parity for the OPT-1..9 and review-round reproducers: original and optimized programs behave identically when
%% compiled.
% !caps: (!io !fs !exec !try)
xao_st_test_opt_e2e(Laws, TmpDir) ->
    Comp = xao_resolve_compiler(),
    case (Comp =:= nil orelse Comp =:= []) of
        true -> xao_st_report("opt-e2e-parity", nil, "alien-compiler binary not found");
        false ->
            MainSrc = ("(defmacro mym (x) (list (quote quote) x))\n" ++ "(defmacro idm (x) x)\n" ++ "(defmacro mylist (a . rest) `(list ,a ,@rest))\n" ++ "(defmacro quote-it (x) (list (quote quote) x))\n" ++ "(def requires (s) !io (print s) nil)\n" ++ "(def o1a (and) ((if t and and) 10 20))\n" ++ "(def o1b (if) ((if t if if) 10 20))\n" ++ "(def o1c (progn) ((if t progn progn) 10 20))\n" ++ "(def o1d (or) ((if t or or) 10 20))\n" ++ "(def o1e (values) ((if t values values) 10 20))\n" ++ "(def o1f (let) ((if t let let) 10 20))\n" ++ "(def o1g (c) (if c ((if t (lambda (x) x) 0) 1 2) 7))\n" ++ "(def o1i (if) ((car (cons if 0)) 10 20))\n" ++ "(def o1h (c g h) ((if c (car (cons g 0)) h) 10 20))\n" ++ "(def o2a () !io (if t (requires \"SIDE_EFFECT_RAN\") (requires \"SIDE_EFFECT_RAN\")) 42)\n" ++ "(def o2b (->) (if t -> ->))\n" ++ "(def o3a (:when) (match 1 (_ (if t :when :when) nil 42) (_ 99)))\n" ++ "(def o3b (:when) !actors (progn (send (self) 1) (recv-match (_ (if t :when :when) nil 42) (_ 99))))\n" ++ "(def o6a (k) (case k (quote (mym (fx+ 1 2))) (else 0)))\n" ++ "(module A (export f) (def f (x) (idm (+ x 1))))\n" ++ "(def __xao-kept (n) (+ n 100))\n" ++ "(module B (export f) (def f (x) (__xao-kept 0)))\n" ++ "(import B :as b)\n" ++ "(def o8a (x) `(,x . 1))\n" ++ "(def main () (!io !actors)\n" ++ "  (list (o1a (lambda (a b) (+ a b))) (o1b (lambda (a b) (+ a b 30))) (o1c (lambda (a b) (+ a b)))\n" ++ "        (o1d (lambda (a b) (+ a b))) (o1e (lambda (a b) (+ a b))) (o1f (lambda (a b) (+ a b)))\n" ++ "        (o1g nil) (o1h t (lambda (a b) (- a b)) nil) (o1i (lambda (a b) (+ a b 30)))\n" ++ "        (o2a) (o2b 5) (o3a 0) (o3b 0)\n" ++ "        (o6a (quote quote)) (b/f 5) (o8a 42) (mylist 1 2 3) (quote-it (->>))))\n"),
            Items = [
                al_cons("o-main", MainSrc),
                al_cons("o-cap", "(def !io () (/ 1 0))\n(def f () (if t (!io) (!io)) 42)\n(def main () (f))\n"),
                al_cons("o-arrow", "(def f (-> i64) (if t -> ->) (i64 (/ 1 0)) 42)\n(def main () (f (lambda (x) x) 5))\n"),
                al_cons("o-arrow2", "(def f (-> i64 x) (if t -> ->) i64 x)\n(def main () (f 1 2 \"s\"))\n"),
                al_cons("o-strict", "(defmacro gen-fx () (quote (def fx* (a b) 999)))\n(gen-fx)\n(def f ((x i64)) -> i64 (fx* x 8))\n(def main () (f 42))\n"),
                al_cons("o-type", "(def type ((x i64)) -> i64 (fx* x 8))\n(def main () (type 42))\n"),
                al_cons("o-modens", ("(def ensures (x) (+ x 1000))\n(module M (export f) (def ensures (x) (+ x 1)) (def f (x) (if t (ensures x) (ensures x))))\n" ++ "(import M :as m)\n(def main () (m/f 5))\n")),
                al_cons("o-lambda", ("(def apply2 ((g (fn (i64 i64) i64))) -> i64 (g 1 2))\n" ++ "(def k (c) (let ((g (if t (lambda (x y) x) (lambda (x y) x)))) (g 1 2)))\n" ++ "(def m (c) (let ((g (car (cons (lambda (x y) x) 0)))) (g 1 2)))\n" ++ "(def h (c) (apply2 (if c (lambda (x y) x) (lambda (x y) x))))\n" ++ "(def e (c) (let (((g (fn (i64 i64) i64)) (if t (lambda (x y) x) (lambda (x y) x)))) (g 1 2)))\n" ++ "(def q (c) (funcall (car (cons (lambda (x y) x) 0)) 1 2))\n" ++ "(def p (c) !try (xa-try (if c (lambda () 1) (lambda () 1))))\n" ++ "(def main () !try (list (k nil) (m nil) (h nil) (e nil) (q nil) (p nil)))\n")),
                al_cons("o-dotted", ("(defmacro car-of-pair (p) (list (quote quote) (car p)))\n" ++ "(def f (t) (->> 1 t))\n" ++ "(def g (x) (match x ((quote (1 . 2)) 42) (_ 0)))\n" ++ "(def main () (list (car-of-pair (1 . 2)) (case (quote (1 . 2)) (((1 . 2)) 42) (else 0)) (f (lambda (x) (+ x 10))) (g (cons 1 2))))\n")),
                al_cons("r2-vec", ("(data myadt (mk (x i64)))\n(struct box (x str))\n(def take-vec ((v (vec any))) -> i64 (len v))\n" ++ "(def f1 () (take-vec (vec (if t (quote __pvec) (quote __pvec)) 1 2 3 4)))\n" ++ "(def f2 () (take-vec (vec (if t (quote __struct_box) (quote __struct_box)) \"hi\")))\n" ++ "(def f3 () (take-vec (vec (fx+ 4416359 1) 1)))\n" ++ "(def main () (list (f1) (f2) (f3)))\n")),
                al_cons("r2-narrow-a", "(def f ((c bool)) (if c (+ (if t t 0) 1) 7))\n(def main () (f nil))\n"),
                al_cons("r2-narrow-b", "(def f ((c bool)) (if c (let ((tmp (if t t 0))) (let (((x i64) tmp)) (+ x 1))) 7))\n(def main () (f nil))\n"),
                al_cons("r2-narrow-c", ("(def two ((x i64) (y i64)) -> i64 x)\n(def apply1 ((g (fn (i64) i64))) -> i64 (g 1))\n" ++ "(def f (c) (if c (apply1 (if t two nil)) 7))\n(def main () (f nil))\n")),
                al_cons("r2-narrow-d", "(def apply1 ((x i64)) -> i64 (+ x 1))\n(def f (c) (if c (apply1 (car (cons \"bad\" 0))) 7))\n(def main () (f nil))\n"),
                al_cons("r2-narrow-e", "(def g ((x i64)) -> i64 x)\n(def f (c (x i64)) (if c ((if t (+ x 1) g) 1) 7))\n(def main () (f nil 5))\n"),
                al_cons("r2-narrow-arith", "(def f (c (y i64)) (if c (list (string-length (+ y 0)) (string-length (- 0 5))) 7))\n(def main () (f nil 2))\n"),
                al_cons("r3-root", ("(def cancel-demo ((x i64) (y i64)) -> i64 (- (+ x y) y))\n" ++ "(def fold3 () -> i64 (+ 1 2))\n(def cc ((x i64)) -> int (car (cons x 0)))\n" ++ "(def ss () -> string (or nil \"s\"))\n(def apply-o ((g (fn (i64 i64) i64))) -> i64 (g 1 2))\n" ++ "(def no-ret ((y i64)) (+ y 0))\n" ++ "(def main () (list (cancel-demo 5 7) (fold3) (cc 9) (ss) (apply-o cancel-demo) (no-ret 4)))\n")),
                al_cons("r3-root-untyped", ("(def h ((x i64) (y i64)) -> i64 (- (+ x y) y))\n" ++ "(def mism ((x i64) (y i64)) -> str (- (+ x y) y))\n" ++ "(def f (c) (if c (string-length (no-ret 1)) (h 2 3)))\n(def no-ret ((y i64)) (+ y 0))\n" ++ "(def main () (list (f nil) (h 4 5)))\n")),
                al_cons("r2-vecscan", ("(defmacro gen-mac () (list (quote defmacro) (sym (cat \"my\" \"m\")) (quote (x)) (quote (list (quote quote) x))))\n" ++ "(gen-mac)\n(def f () `#(,(mym (->>))))\n(def main () (f))\n"))
            ],
            R = xao_st_e2e_pairs(Comp, TmpDir, Items, Laws),
            xao_st_report(
                "opt-e2e-parity",
                al_car(R),
                case al_truthy(al_car(R)) of
                    true -> "OPT-1..9 and review-round reproducers: identical exit codes and output after optimization";
                    false -> al_cdr(R)
                end
            )
    end.

%% Self-test W8 optimizer regressions: lambda arrow hijack guard, Lean unusedVariables option, unbound if-same
%% condition, and struct/ADT type names that shadow a builtin without naming any runtime value.
% !caps: (!io !fs !try)
xao_st_test_w8_fixes(Laws, TmpDir) ->
    LamSrc1 = "(def f ((-> i64) (str i64)) (funcall (lambda () (if t -> ->) str 42)))",
    LamSrc2 = "(def f ((-> i64) (i64 i64)) (!io !dyn) (let ((list (lambda (v) (print v) (cons v nil)))) (funcall (lambda () (if t -> ->) (list i64) (list 1)))))",
    LamSrc3 = "(def f ((-> i64) (str i64) (n i64)) (funcall (lambda () (if t -> ->) str (fx+ n 0))))",
    LamExp3 = [
        [
            def,
            f,
            [['->', i64], [str, i64], [n, i64]],
            [funcall, [lambda, nil, ['if', true, '->', '->'], str, n]]
        ]
    ],
    R1 = case al_truthy(xao_st_kept_guarded("w8-opt1-lambda-arrow-hijack", LamSrc1, TmpDir, Laws)) of
        true ->
            case al_truthy(xao_st_kept_guarded("w8-opt1-lambda-arrow-drop-call", LamSrc2, TmpDir, Laws)) of
                true ->
                    xao_st_check_prog("w8-opt1-lambda-arrow-tail-opt", LamSrc3, LamExp3, Laws);
                false -> nil
            end;
        false -> nil
    end,
    UnusedSrc = "(def (eff-f !e) ((g (fn (i64) i64 !e)) (n i64)) -> i64 !e (fx+ n 0))\n(def f ((x (? i64)) (n i64)) -> i64 (fx+ n 0))\n",
    UnusedP = xao_parse_program(UnusedSrc),
    UnusedLean = case al_truthy(al_car(UnusedP)) of
        true ->
            {values, _Of, Sv, Cr} = xao_optimize_program_guarded(al_cdr(UnusedP), Laws, 4, 250, true, TmpDir),
            case ((al_at(Sv, 1) =:= 2) andalso (al_at(Sv, 2) =:= 2)) of
                true -> xao_emit_lean_proof_text(Cr, Laws);
                false -> ""
            end;
        false -> ""
    end,
    R2 = xao_st_report(
        "w8-opt2-lean-unused-vars-option",
        case al_truthy(xao_str_contains_p(UnusedLean, "set_option linter.unusedVariables false")) of
            true ->
                case al_truthy(xao_str_contains_p(UnusedLean, "theorem opt_eff_f_sound")) of
                    true ->
                        xao_str_contains_p(UnusedLean, "theorem opt_f_sound");
                    false -> nil
                end;
            false -> nil
        end,
        "Lean cert emits set_option linter.unusedVariables false for unused params"
    ),
    UndefSrc1 = "(def f () -> i64 (if undefined-var 42 42))",
    UndefSrc2 = "(def f () -> i64 (if (numberp undefined-var) 42 42))",
    BoundSrc = "(def f ((c bool)) -> i64 (if c 42 42))",
    BoundExp = [[def, f, [[c, bool]], '->', i64, 42]],
    R3 = case al_truthy(xao_st_kept_guarded("w8-opt3-if-same-undef-var", UndefSrc1, TmpDir, Laws)) of
        true ->
            case al_truthy(xao_st_kept_guarded("w8-opt3-if-same-undef-in-pred", UndefSrc2, TmpDir, Laws)) of
                true ->
                    xao_st_check_prog("w8-opt3-if-same-bound-var", BoundSrc, BoundExp, Laws);
                false -> nil
            end;
        false -> nil
    end,
    TySrc1 = "(struct Pt (x i64))\n(def f () -> i64 (if Pt 1 1))",
    TySrc2 = "(data Opt (None) (Some (v i64)))\n(def f () -> i64 (if (numberp Opt) 1 1))",
    TySrc3 = "(module Q (struct Pt (x i64)))\n(def f () -> i64 (if q/Pt 1 1))",
    TySrc4 = "(module M (export Pt) (struct Pt (x i64)) (def h (x) x))\n(import M)\n(def f () -> i64 (if Pt 1 1))",
    TySrc5 = "(module M (struct Pt (x i64)) (def h (x) x))\n(import M :only (Pt))\n(def f () -> i64 (if Pt 1 1))",
    BndSrc1 = "(struct Pt (x i64))\n(def f (Pt) -> i64 (if Pt 1 1))",
    BndExp1 = [[struct, pt, [x, i64]], [def, f, [pt], '->', i64, 1]],
    BndSrc2 = "(data Opt (None) (Some (v i64)))\n(def f () -> i64 (if None 1 1))",
    BndExp2 = [[data, opt, [none], [some, [v, i64]]], [def, f, nil, '->', i64, 1]],
    BndSrc3 = "(module M (export h) (def h () 1))\n(import M)\n(def f () -> i64 (if h 1 1))",
    BndExp3 = [[module, m, [export, h], [def, h, nil, 1]], [import, m], [def, f, nil, '->', i64, 1]],
    R4 = case al_truthy(xao_st_kept_guarded("w8-opt4-if-same-struct-type-name", TySrc1, TmpDir, Laws)) of
        true ->
            case al_truthy(xao_st_kept_guarded("w8-opt4-if-same-data-type-name-in-pred", TySrc2, TmpDir, Laws)) of
                true ->
                    case al_truthy(xao_st_kept_guarded("w8-opt4-mod-qualified-type-name", TySrc3, TmpDir, Laws)) of
                        true ->
                            case al_truthy(xao_st_kept_guarded("w8-opt4-exported-type-name", TySrc4, TmpDir, Laws)) of
                                true ->
                                    case al_truthy(xao_st_kept_guarded("w8-opt4-only-imported-type-name", TySrc5, TmpDir, Laws)) of
                                        true ->
                                            case al_truthy(xao_st_check_prog("w8-opt4-struct-param-bound", BndSrc1, BndExp1, Laws)) of
                                                true ->
                                                    case al_truthy(xao_st_check_prog("w8-opt4-data-variant-bound", BndSrc2, BndExp2, Laws)) of
                                                        true ->
                                                            xao_st_check_guarded("w8-opt4-exported-defun-bound", BndSrc3, BndExp3, 1, TmpDir, Laws);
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
    case al_truthy(R1) of
        true ->
            case al_truthy(R2) of
                true ->
                    case al_truthy(R3) of true -> R4; false -> nil end;
                false -> nil
            end;
        false -> nil
    end.

%% Self-test Wave-T9A support: (pid M), (or T1 T2 ...) unions, &rest (xs (list T)), return-type vs refinement split, purity, i64 law guards, and round-trip preservation.
% !caps: (!io !fs !try)
xao_st_test_t9a(Laws, TmpDir) ->
    TpA = al_put(#{}, "a", true),
    EpE = al_put(#{}, "!e", true),
    R1 = xao_st_t9a_type_validation(Laws, TmpDir, TpA, EpE),
    R2 = xao_st_t9a_ret_union(Laws, TmpDir),
    R3 = xao_st_t9a_params_purity(Laws, TmpDir, EpE),
    R4 = xao_st_t9a_law_guards(Laws, TmpDir),
    R5 = xao_st_t9a_round_trip(Laws, TmpDir),
    R6 = xao_st_t9a_adversarial(Laws, TmpDir),
    R7 = xao_st_t9a_round2(Laws, TmpDir),
    case al_truthy(R1) of
        true ->
            case al_truthy(R2) of
                true ->
                    case al_truthy(R3) of
                        true ->
                            case al_truthy(R4) of
                                true ->
                                    case al_truthy(R5) of
                                        true ->
                                            case al_truthy(R6) of true -> R7; false -> nil end;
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

%% t9a part 1: type constructors and validation for (pid M) and (or T1 T2 ...).
% !caps: (!io !fs !try)
xao_st_t9a_type_validation(Laws, TmpDir, TpA, EpE) ->
    TTypesOk = case al_truthy(xao_builtin_type_ctor_p("pid")) of
        true ->
            case al_truthy(xao_builtin_type_ctor_p("or")) of
                true ->
                    case al_truthy(xao_type_expr_p_with(pid, nil, nil)) of
                        true ->
                            case al_truthy(xao_type_expr_p_with([pid, i64], nil, nil)) of
                                true ->
                                    case al_truthy(xao_type_expr_p_with([pid, ['or', i64, str]], nil, nil)) of
                                        true ->
                                            case al_truthy(xao_type_expr_p_with([pid, a], TpA, nil)) of
                                                true ->
                                                    case al_truthy(xao_type_expr_p_with(['or', i64, str], nil, nil)) of
                                                        true ->
                                                            case al_truthy(xao_type_expr_p_with(['or', i64, str, bool], nil, nil)) of
                                                                true ->
                                                                    case al_truthy(xao_type_expr_p_with(['or', ['or', i64, str], bool], nil, nil)) of
                                                                        true ->
                                                                            case al_truthy(xao_type_expr_p_with(['or', i64, nil], nil, nil)) of
                                                                                true ->
                                                                                    case al_truthy(xao_type_expr_p_with(['or', nil, i64], nil, nil)) of
                                                                                        true ->
                                                                                            case al_truthy(xao_type_expr_p_with(['or', ['or', i64, nil], str], nil, nil)) of
                                                                                                true ->
                                                                                                    case al_truthy(xao_type_expr_p_with(['or', [pid, i64], str], nil, nil)) of
                                                                                                        true ->
                                                                                                            case al_truthy(xao_type_expr_p_with_eff(['or', [fn, [i64], i64, '!e'], str], nil, EpE, nil)) of
                                                                                                                true ->
                                                                                                                    case al_truthy(xao_type_expr_p_with_eff([pid, [fn, [i64], i64, '!e']], nil, EpE, nil)) of
                                                                                                                        true ->
                                                                                                                            (al_null(xao_type_expr_p_with('or', nil, true)) andalso
                                                                                                                                al_null(xao_type_expr_p_with(['or'], nil, true)) andalso
                                                                                                                                al_null(xao_type_expr_p_with(['or', i64], nil, true)) andalso
                                                                                                                                al_null(xao_type_expr_p_with(['or', nil, nil], nil, true)) andalso
                                                                                                                                al_null(xao_type_expr_p_with(['or', nil, ['or', nil, nil]], nil, true)) andalso
                                                                                                                                al_null(xao_type_expr_p_with(['or', '!vec', i64], nil, true)) andalso
                                                                                                                                al_null(xao_type_expr_p_with(['or', i64, ['!vec', i64]], nil, true)) andalso
                                                                                                                                al_null(xao_type_expr_p_with(['or', i64, ['or', str, '!map']], nil, true)) andalso
                                                                                                                                al_null(xao_type_expr_p_with(['or', [list, nil], i64], nil, true)) andalso
                                                                                                                                al_null(xao_type_expr_p_with([pid], nil, true)) andalso
                                                                                                                                al_null(xao_type_expr_p_with([pid, i64, str], nil, true)) andalso
                                                                                                                                al_null(xao_type_expr_p_with([pid, nil], nil, true)) andalso
                                                                                                                                al_null(xao_type_expr_p_with([pid, '!vec'], nil, true)) andalso
                                                                                                                                al_null(xao_type_expr_p_with([pid, ['!vec', i64]], nil, true)) andalso
                                                                                                                                al_null(xao_type_expr_p_with([pid, ['or', '!vec', i64]], nil, true)) andalso
                                                                                                                                al_null(xao_type_expr_p_with_eff(['or', [fn, [i64], i64, '!e'], str], nil, nil, true)) andalso
                                                                                                                                al_null(xao_type_expr_p_with_eff([pid, [fn, [i64], i64, '!e']], nil, nil, true)));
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
    end,
    R1 = xao_st_report(
        "t9a-type-validation",
        TTypesOk,
        "(pid M) and (or T1 T2 ...) validation, nested or, (or T nil), and !unique/arity rejections"
    ),
    R1.

%% t9a part 2: return type vs refinement disambiguation for unions.
% !caps: (!io !fs !try)
xao_st_t9a_ret_union(Laws, TmpDir) ->
    RetOk = case al_truthy(xao_proper_list_all_p(
        [['or', i64, str], ['or', i64, str, bool], ['or', i64, nil]],
        fun(Ty) -> xao_st_unsplit_type_p(Ty) end
    )) of
        true ->
            case (xao_split_ret_refinement_with([['or', i64, str], ['not', [null, result]]], nil) =:= al_cons(['or', i64, str], ['not', [null, result]])) of
                true ->
                    case al_truthy(xao_proper_list_all_p(
                        [
                            [pid, i64],
                            [pid, [list, i64]],
                            [pid, ['or', i64, str]],
                            [list, ['or', i64, str]],
                            [option, ['or', i64, str]]
                        ],
                        fun(Ty_1) -> xao_st_unsplit_type_p(Ty_1) end
                    )) of
                        true ->
                            ((xao_split_ret_refinement_with([[pid, i64], ['not', [null, result]]], nil) =:= al_cons([pid, i64], ['not', [null, result]])) andalso
                                (xao_split_ret_refinement_with([pid, ['not', [null, result]]], nil) =:= al_cons(pid, ['not', [null, result]])) andalso
                                (xao_split_ret_refinement_with([pid, ['or', [eq, result, p], [null, result]]], nil) =:= al_cons(pid, ['or', [eq, result, p], [null, result]])) andalso
                                (xao_split_ret_refinement_with([list, ['or', ['>', x, 0], ['<', x, 10]]], nil) =:= al_cons(list, ['or', ['>', x, 0], ['<', x, 10]])) andalso
                                (xao_split_ret_refinement_with([i64, ['or', ['>', result, 0], ['=', result, -1]]], nil) =:= al_cons(i64, ['or', ['>', result, 0], ['=', result, -1]])) andalso
                                al_null(xao_user_struct_ret_p(['or', i64, str])) andalso
                                al_null(xao_user_struct_ret_p([pid, i64])) andalso
                                al_null(xao_user_struct_ret_p([['or', i64, str], ['not', [null, result]]])) andalso
                                (not al_null(al_car(xao_parse_program("(def f ((x i64)) -> (or i64 str) (->> x (+ 1)))")))) andalso
                                al_null(al_car(xao_parse_program("(def f ((x i64)) -> ((or i64 str) (->>)) x)"))));
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    R2 = xao_st_report(
        "t9a-ret-union-vs-refinement",
        RetOk,
        "-> (or i64 str) and -> (pid M) parsed as types, not refinements; true refinements preserved"
    ),
    R2.

%% t9a part 3: &rest params, lambda validation and purity classification.
% !caps: (!io !fs !try)
xao_st_t9a_params_purity(Laws, TmpDir, EpE) ->
    ParamsOk = case al_truthy(begin
        {values, Ok, Fp, Rp} = xao_parse_params([[a, i64], '&rest', [xs, [list, str]]]),
        case al_truthy(Ok) of
            true ->
                ((Fp =:= [[a, i64]]) andalso (Rp =:= [xs, [list, str]]));
            false -> nil
        end
    end) of
        true ->
            case al_truthy(begin
                {values, Ok_1, Fp_1, Rp_1} = xao_parse_params(['&rest', [xs, [list, ['or', i64, str]]]]),
                case al_truthy(Ok_1) of
                    true ->
                        ((Fp_1 =:= nil orelse Fp_1 =:= []) andalso (Rp_1 =:= [xs, [list, ['or', i64, str]]]));
                    false -> nil
                end
            end) of
                true ->
                    case al_truthy(begin
                        {values, Ok_2, Fp_2, Rp_2} = xao_parse_params([a, '&rest', xs]),
                        case al_truthy(Ok_2) of true -> ((Fp_2 =:= [a]) andalso (Rp_2 =:= xs)); false -> nil end
                    end) of
                        true ->
                            case al_truthy(begin
                                {values, Ok_3, Fp_3, Rp_3} = xao_parse_params([[p, [pid, i64]], '&rest', [xs, list]]),
                                case al_truthy(Ok_3) of
                                    true ->
                                        ((Fp_3 =:= [[p, [pid, i64]]]) andalso (Rp_3 =:= [xs, list]));
                                    false -> nil
                                end
                            end) of
                                true ->
                                    case al_truthy(begin
                                        {values, Ok_4, _Fp, _Rp} = xao_parse_params([a, '&rest']),
                                        (Ok_4 =:= nil orelse Ok_4 =:= [])
                                    end) of
                                        true ->
                                            case al_truthy(begin
                                                {values, Ok_5, _Fp_1, _Rp_1} = xao_parse_params(['&rest', a, b]),
                                                (Ok_5 =:= nil orelse Ok_5 =:= [])
                                            end) of
                                                true ->
                                                    case al_truthy(begin
                                                        {values, Ok_6, _Fp_2, _Rp_2} = xao_parse_params(['&rest', '&rest']),
                                                        (Ok_6 =:= nil orelse Ok_6 =:= [])
                                                    end) of
                                                        true ->
                                                            case al_truthy(begin
                                                                {values, Ok_7, _Fp_3, _Rp_3} = xao_parse_params([a, '&rest', [xs, i64]]),
                                                                (Ok_7 =:= nil orelse Ok_7 =:= [])
                                                            end) of
                                                                true ->
                                                                    case al_truthy(begin
                                                                        {values, Ok_8, _Fp_4, _Rp_4} = xao_parse_params([a, '&rest', [xs, [list, '!vec']]]),
                                                                        (Ok_8 =:= nil orelse Ok_8 =:= [])
                                                                    end) of
                                                                        true ->
                                                                            case al_truthy(begin
                                                                                {values, Ok_9, _Fp_5, _Rp_5} = xao_parse_params([a, '&rest', [xs, [list, i64, str]]]),
                                                                                (Ok_9 =:= nil orelse Ok_9 =:= [])
                                                                            end) of
                                                                                true ->
                                                                                    case al_truthy(xao_valid_lambda_form_p([lambda, [[x, i64], '&rest', [xs, [list, str]]], '->', ['or', i64, str], x])) of
                                                                                        true ->
                                                                                            case al_truthy(xao_valid_lambda_form_p([lambda, [[p, [pid, i64]], '&rest', [xs, [list, [pid, i64]]]], '->', [pid, i64], p])) of
                                                                                                true ->
                                                                                                    case al_truthy(xao_valid_lambda_form_p([lambda, [x, '&rest', xs], xs])) of
                                                                                                        true ->
                                                                                                            case al_null(xao_valid_lambda_form_p([lambda, [x, '&rest'], x])) of
                                                                                                                true ->
                                                                                                                    case al_null(xao_valid_lambda_form_p([lambda, ['&rest', [xs, i64]], xs])) of
                                                                                                                        true ->
                                                                                                                            case al_null(xao_valid_lambda_form_p([lambda, ['&rest', [xs, [list, '!vec']]], xs])) of
                                                                                                                                true ->
                                                                                                                                    case al_null(xao_valid_lambda_form_p([lambda, [[x, ['or', '!vec', i64]]], x])) of
                                                                                                                                        true ->
                                                                                                                                            case al_null(xao_valid_lambda_form_p([lambda, [[p, [pid, '!vec']]], p])) of
                                                                                                                                                true ->
                                                                                                                                                    case al_null(xao_valid_lambda_form_p([lambda, [[x, i64]], '->', ['or', '!vec', i64], x])) of
                                                                                                                                                        true ->
                                                                                                                                                            case al_null(xao_valid_lambda_form_p([lambda, [[x, i64]], '->', [pid, '!vec'], x])) of
                                                                                                                                                                true ->
                                                                                                                                                                    case al_truthy(xao_valid_lambda_form_with_p(
                                                                                                                                                                        [lambda, [[f, ['or', [fn, [i64], i64, '!e'], str]], '&rest', [xs, [list, i64]]], '->', i64, 1],
                                                                                                                                                                        EpE
                                                                                                                                                                    )) of
                                                                                                                                                                        true ->
                                                                                                                                                                            al_null(xao_valid_lambda_form_p([lambda, [[f, ['or', [fn, [i64], i64, '!e'], str]]], '->', i64, 1]));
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
    end,
    ImpForms = al_cdr(xao_parse_program(("(def pid-pass ((p (pid i64))) -> (pid i64) p)\n" ++ "(def rest-pure ((n i64) &rest (xs (list (or i64 str)))) -> i64 n)\n" ++ "(def actor-send ((p (pid i64)) (m i64)) !actors (send p m))\n" ++ "(def bad-rest ((n i64) &rest (xs i64)) n)\n"))),
    ImpMap = xao_find_impure_defuns(ImpForms),
    PureOk = case al_truthy(xao_pure_expr_p([pidp, p])) of
        true ->
            case al_truthy(xao_pure_expr_p([list, p, q])) of
                true ->
                    case al_truthy(xao_pure_expr_p([lambda, [[p, [pid, i64]]], '->', [pid, i64], p])) of
                        true ->
                            case al_truthy(xao_pure_expr_p([lambda, [[x, ['or', i64, str]]], '->', ['or', i64, str], x])) of
                                true ->
                                    case al_truthy(xao_pure_expr_p([lambda, [[n, i64], '&rest', [xs, [list, i64]]], '->', [list, i64], xs])) of
                                        true ->
                                            case al_truthy(xao_pure_expr_p(['let', [[[x, ['or', i64, str]], 1], [[p, [pid, i64]], q]], [list, x, p]])) of
                                                true ->
                                                    case al_truthy(xao_pure_expr_p([bind, [[x, ['or', i64, str]], [p, [pid, i64]]], q, [list, x, p]])) of
                                                        true ->
                                                            (al_null(xao_pure_expr_p([bind, [[x, ['or', '!vec', i64]]], q, x])) andalso
                                                                al_null(xao_pure_expr_p([bind, [[p, [pid, '!vec']]], q, p])) andalso
                                                                al_null(xao_pure_expr_p([send, p, 1])) andalso
                                                                al_null(xao_pure_expr_p([recv])) andalso
                                                                al_null(xao_pure_expr_p(['recv-match', [m, m]])) andalso
                                                                al_null(xao_pure_expr_p([spawn, worker, 0])) andalso
                                                                al_null(xao_pure_expr_p([self])) andalso
                                                                al_null(xao_pure_expr_p([lambda, [[p, [pid, '!vec']]], p])) andalso
                                                                al_null(xao_pure_expr_p([lambda, [x, '&rest'], x])) andalso
                                                                (not maps:is_key('pid-pass', ImpMap)) andalso
                                                                (not maps:is_key('rest-pure', ImpMap)) andalso
                                                                maps:is_key('actor-send', ImpMap) andalso
                                                                maps:is_key('bad-rest', ImpMap));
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
    R3 = xao_st_report(
        "t9a-params-lambda-purity",
        case al_truthy(ParamsOk) of true -> PureOk; false -> nil end,
        case (al_truthy(ParamsOk) andalso al_truthy(PureOk)) of
            true -> "&rest params, lambda forms, pure (pid M)/union/rest values, and impure actor ops classified";
            false -> ("params=" ++ al_str(ParamsOk) ++ " pure=" ++ al_str(PureOk))
        end
    ),
    R3.

%% t9a part 4: i64 law guards are blocked on union/pid vars and stay active on plain i64 vars.
% !caps: (!io !fs !try)
xao_st_t9a_law_guards(Laws, TmpDir) ->
    LawSrc = ("(def u-union ((x (or i64 str))) (list (fx+ x 0) (fx* x 1) (fx* x 0) (fx* x 8) (fx- x x) (+ x 0)))\n" ++ "(def u-opt ((x (or i64 nil))) (list (fx+ x 0) (fx* x 8)))\n" ++ "(def u-pid ((p (pid i64))) (list (fx+ p 0) (fx* p 8) (fx* p 0)))\n" ++ "(def u-pid-bare ((p pid)) (list (fx+ p 0) (fx* p 8)))\n" ++ "(def u-let () (let (((x (or i64 str)) 5)) (list (fx+ x 0) (fx* x 8))))\n" ++ "(def u-lam () (lambda ((x (or i64 str)) (p (pid i64))) -> (or i64 str) (list (fx+ x 0) (fx* x 8) (fx* p 8))))\n" ++ "(def u-bind ((q (pid i64))) (bind ((x (or i64 str)) (p (pid i64))) (values 5 q) (list (fx+ x 0) (fx* x 8) (fx* p 8))))\n" ++ "(def u-setq ((x (or i64 str))) (progn (setq x 5) (fx* x 8)))\n" ++ "(def ok-i64 ((x i64) (u (or i64 str)) (p (pid i64))) -> (or i64 str) (if (null u) (fx+ x 0) (fx* x 8)))\n" ++ "(def ok-rest ((n i64) &rest (xs (list i64))) -> i64 (if (null xs) (fx+ n 0) (fx* n 8)))\n" ++ "(def keep-rest-var ((n i64) &rest (xs (list i64))) (fx* xs 8))\n" ++ "(def bad-def-union ((x (or !vec i64)) (n i64)) -> i64 (fx+ n 0))\n" ++ "(def bad-def-pid ((p (pid !vec)) (n i64)) -> i64 (fx+ n 0))\n" ++ "(def bad-def-rest ((n i64) &rest (xs i64)) -> i64 (fx+ n 0))\n"),
    LawExp = [
        [
            def,
            'u-union',
            [[x, ['or', i64, str]]],
            [list, ['fx+', x, 0], ['fx*', x, 1], ['fx*', x, 0], ['fx*', x, 8], ['fx-', x, x], ['+', x, 0]]
        ],
        [def, 'u-opt', [[x, ['or', i64, nil]]], [list, ['fx+', x, 0], ['fx*', x, 8]]],
        [def, 'u-pid', [[p, [pid, i64]]], [list, ['fx+', p, 0], ['fx*', p, 8], ['fx*', p, 0]]],
        [def, 'u-pid-bare', [[p, pid]], [list, ['fx+', p, 0], ['fx*', p, 8]]],
        [def, 'u-let', nil, ['let', [[[x, ['or', i64, str]], 5]], [list, ['fx+', x, 0], ['fx*', x, 8]]]],
        [
            def,
            'u-lam',
            nil,
            [
                lambda,
                [[x, ['or', i64, str]], [p, [pid, i64]]],
                '->',
                ['or', i64, str],
                [list, ['fx+', x, 0], ['fx*', x, 8], ['fx*', p, 8]]
            ]
        ],
        [
            def,
            'u-bind',
            [[q, [pid, i64]]],
            [
                bind,
                [[x, ['or', i64, str]], [p, [pid, i64]]],
                [values, 5, q],
                [list, ['fx+', x, 0], ['fx*', x, 8], ['fx*', p, 8]]
            ]
        ],
        [def, 'u-setq', [[x, ['or', i64, str]]], [progn, [setq, x, 5], ['fx*', x, 8]]],
        [
            def,
            'ok-i64',
            [[x, i64], [u, ['or', i64, str]], [p, [pid, i64]]],
            '->',
            ['or', i64, str],
            ['if', [null, u], x, [fxshl, x, 3]]
        ],
        [
            def,
            'ok-rest',
            [[n, i64], '&rest', [xs, [list, i64]]],
            '->',
            i64,
            ['if', [null, xs], n, [fxshl, n, 3]]
        ],
        [def, 'keep-rest-var', [[n, i64], '&rest', [xs, [list, i64]]], ['fx*', xs, 8]],
        [def, 'bad-def-union', [[x, ['or', '!vec', i64]], [n, i64]], '->', i64, ['fx+', n, 0]],
        [def, 'bad-def-pid', [[p, [pid, '!vec']], [n, i64]], '->', i64, ['fx+', n, 0]],
        [def, 'bad-def-rest', [[n, i64], '&rest', [xs, i64]], '->', i64, ['fx+', n, 0]]
    ],
    LawProgOk = xao_st_check_prog("t9a-law-guards-prog", LawSrc, LawExp, Laws),
    Lmap = xao_build_law_map(Laws),
    IvNonint = al_put(al_put(#{}, u, 'non-int'), n, fix),
    VerOk = case al_null(xao_verify_one_step_ctx(['fx*', u, 8], [fxshl, u, 3], 'fxmul-8-r', fwd, Lmap, nil, #{}, IvNonint)) of
        true ->
            case al_null(xao_verify_one_step_ctx(['fx+', u, 0], u, 'fxadd-zero-r', fwd, Lmap, nil, #{}, IvNonint)) of
                true ->
                    case al_truthy(xao_verify_one_step_ctx(['fx*', n, 8], [fxshl, n, 3], 'fxmul-8-r', fwd, Lmap, nil, #{}, IvNonint)) of
                        true ->
                            xao_verify_one_step_ctx(
                                [lambda, [[x, i64], '&rest', [xs, [list, str]]], '->', ['or', i64, str], ['fx+', n, 0]],
                                [lambda, [[x, i64], '&rest', [xs, [list, str]]], '->', ['or', i64, str], n],
                                'fxadd-zero-r',
                                fwd,
                                Lmap,
                                nil,
                                #{},
                                IvNonint
                            );
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    R4 = xao_st_report(
        "t9a-law-guards-and-verifier",
        case al_truthy(LawProgOk) of true -> VerOk; false -> nil end,
        "i64 laws blocked on union/pid/rest vars, active on plain i64, verifier consistent"
    ),
    R4.

%% t9a part 5: round-trip preservation across def/lambda/let/bind/struct/data/type plus Lean cert emission.
% !caps: (!io !fs !try)
xao_st_t9a_round_trip(Laws, TmpDir) ->
    RtSrc = ("(type msg-t (or i64 str))\n" ++ "(struct box-t (val (or i64 str)) (dst (pid msg-t)))\n" ++ "(data ev-t (ping (p (pid i64))) (val-ev (v (or i64 str nil))))\n" ++ "(def rt-fn ((n i64) (p (pid msg-t)) &rest (xs (list (or i64 str)))) -> (or i64 str) (let (((u (or i64 str)) \"ok\")) (bind ((v (or i64 str)) (q (pid msg-t))) (values u p) (funcall (lambda ((k i64) &rest (ys (list i64))) -> (or i64 str) (if (null ys) v (fx+ n 0))) (fx+ n 0)))))\n"),
    RtExp = ("(type msg-t (or i64 str))\n\n" ++ "(struct box-t (val (or i64 str)) (dst (pid msg-t)))\n\n" ++ "(data ev-t (ping (p (pid i64))) (val-ev (v (or i64 str nil))))\n\n" ++ "(def rt-fn ((n i64) (p (pid msg-t)) &rest (xs (list (or i64 str)))) -> (or i64 str) (let (((u (or i64 str)) \"ok\")) (bind ((v (or i64 str)) (q (pid msg-t))) (values u p) (funcall (lambda ((k i64) &rest (ys (list i64))) -> (or i64 str) (if (null ys) v n)) n))))\n"),
    RtOk = xao_st_check_text("t9a-round-trip-text", RtSrc, RtExp, Laws),
    CertP = xao_parse_program(("(def cert-t9a ((n i64) (u (or i64 str)) (p (pid i64)) &rest (xs (list str))) -> i64 (fx+ n 0))\n" ++ "(def cert-t9a-let ((n i64)) -> i64 (let (((u (or i64 str)) 5)) (fx+ n 0)))\n")),
    CertOk = case al_truthy(al_car(CertP)) of
        true ->
            begin
                {values, Of, _Sv, Cr} = xao_optimize_program_cert_ex(al_cdr(CertP), Laws, 4, 250, true),
                LeanTxt = xao_emit_lean_proof_text(Cr, Laws),
                case (Of =:= [
                    [
                        def,
                        'cert-t9a',
                        [[n, i64], [u, ['or', i64, str]], [p, [pid, i64]], '&rest', [xs, [list, str]]],
                        '->',
                        i64,
                        n
                    ],
                    [def, 'cert-t9a-let', [[n, i64]], '->', i64, ['let', [[[u, ['or', i64, str]], 5]], n]]
                ]) of
                    true ->
                        case al_truthy(xao_str_contains_p(LeanTxt, "theorem opt_cert_t9a_sound")) of
                            true ->
                                case al_truthy(xao_str_contains_p(LeanTxt, "theorem opt_cert_t9a_let_sound")) of
                                    true ->
                                        case al_truthy(xao_str_contains_p(LeanTxt, "(p_n : BitVec 61)")) of
                                            true ->
                                                case al_truthy(xao_str_contains_p(LeanTxt, "(p_u : OptVal)")) of
                                                    true ->
                                                        case al_truthy(xao_str_contains_p(LeanTxt, "(p_p : OptVal)")) of
                                                            true ->
                                                                case al_truthy(xao_str_contains_p(LeanTxt, "(p_xs : OptVal)")) of
                                                                    true ->
                                                                        (not al_truthy(xao_str_contains_p(LeanTxt, "p___rest")));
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
                end
            end;
        false -> nil
    end,
    R5 = xao_st_report(
        "t9a-round-trip-and-lean-cert",
        case al_truthy(RtOk) of true -> CertOk; false -> nil end,
        "byte-identical annotation round-trip across def/lambda/let/bind/struct/data/type and Lean cert ok"
    ),
    R5.

%% t9a part 6: adversarial audit regressions CRITICAL-1/2, HIGH-1/2/3 and MEDIUM-1/2.
% !caps: (!io !fs !try)
xao_st_t9a_adversarial(Laws, TmpDir) ->
    AdvUnitOk = case al_truthy(xao_type_expr_p_with([result, i64, str], nil, true)) of
        true ->
            case al_truthy(xao_type_expr_p_with([pid, [result, i64, str]], nil, true)) of
                true ->
                    case al_truthy(xao_type_expr_p_with(['or', [result, i64, str], nil], nil, true)) of
                        true ->
                            case (xao_split_ret_refinement_with([pid, [result, i64, str]], nil) =:= [[pid, [result, i64, str]]]) of
                                true ->
                                    case (xao_split_ret_refinement_with([list, [result, i64, str]], nil) =:= [[list, [result, i64, str]]]) of
                                        true ->
                                            case (xao_split_ret_refinement_with([option, [result, i64, str]], nil) =:= [[option, [result, i64, str]]]) of
                                                true ->
                                                    case (xao_split_ret_refinement_with([pid, ['or', '!vec', i64]], nil) =:= [[pid, ['or', '!vec', i64]]]) of
                                                        true ->
                                                            case (xao_split_ret_refinement_with([option, ['or', '!vec', i64]], nil) =:= [[option, ['or', '!vec', i64]]]) of
                                                                true ->
                                                                    case al_truthy(begin
                                                                        {values, Ok, _Fp, _Rp} = xao_parse_params([a, '&rest', true]),
                                                                        (Ok =:= nil orelse Ok =:= [])
                                                                    end) of
                                                                        true ->
                                                                            case al_null(xao_valid_lambda_form_p([lambda, [a, '&rest', [true, [list, i64]]], a])) of
                                                                                true ->
                                                                                    case al_truthy(begin
                                                                                        {values, Ok_1, _Fp_1, _Rp_1} = xao_parse_params([xs, '&rest', [xs, [list, i64]]]),
                                                                                        (Ok_1 =:= nil orelse Ok_1 =:= [])
                                                                                    end) of
                                                                                        true ->
                                                                                            case al_null(xao_valid_lambda_form_p([lambda, [xs, '&rest', xs], xs])) of
                                                                                                true ->
                                                                                                    case al_truthy(begin
                                                                                                        {values, Ok_2, _Fp_2, _Rp_2} = xao_parse_params(['_', '_', '&rest', [xs, [list, i64]]]),
                                                                                                        Ok_2
                                                                                                    end) of
                                                                                                        true ->
                                                                                                            (al_null(xao_pure_expr_p(['let', [[[x, ['or', '!vec', i64]], 1]], x])) andalso
                                                                                                                al_null(xao_pure_expr_p(['let', [[[p, [pid, '!vec']], q]], p])) andalso
                                                                                                                al_null(xao_pure_expr_p(['let*', [[[x, ['or', nil, nil]], 1]], x])) andalso
                                                                                                                al_null(xao_pure_expr_p(['let', [[['&rest', i64], 1]], 1])) andalso
                                                                                                                al_null(xao_pure_expr_p(['let', [[[x, i64, extra]], 1], x])));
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
    AdvSrc = ("(type msg-t (or i64 str))\n" ++ "(def c1-compound ((u (or i64 str)) (p (pid i64)) &rest (xs (list (or i64 str)))) (list (fx* (let ((y u)) y) 8) (fx* (cond (t u)) 8) (fx* (match u (v v)) 8) (fx* (car xs) 8) (fx* (or u \"hi\") 8) (fx* (and t u) 8) (fx* (case 1 (1 p)) 8) (fx* (bind (a) u a) 8) (fx* (with-arena u) 8) (fx* (pidp p) 8) (fx* (list p) 8) (fx* 'foo 8)))\n" ++ "(def c2-alias ((c bool) (u (or i64 str)) (p (pid i64)) &rest xs) (list (let ((y u)) (fx* y 8)) (let* ((y p)) (fx* y 8)) (let ((y xs)) (fx* y 8)) (let ((y (if c u 5))) (fx* y 8)) (fx* xs 8) (lambda ((n i64) &rest ys) (fx* ys 8))))\n" ++ "(def c2-type-alias ((m msg-t)) (list (fx* m 8) (let (((k msg-t) 5)) (fx+ k 0))))\n" ++ "(def c2-match-setq ((u (or i64 str))) !actors (list (match u (v (fx* v 8))) (match u (u (fx* u 8))) (recv-match (m (fx* m 8))) (let ((y 5)) (setq y u) (fx* y 8))))\n" ++ "(def h1-result-param ((r (Result i64 str)) (n i64)) -> i64 (fx+ n 0))\n" ++ "(def h1-result-ret ((r (Result i64 str)) (n i64)) -> (Result i64 str) (Ok (fx+ 2 3)))\n" ++ "(def h2-bad1 ((n i64)) -> (pid (or !vec i64)) (fx+ n 0))\n" ++ "(def h2-bad2 ((n i64)) -> (list (or !vec i64)) (fx+ n 0))\n" ++ "(def h2-bad3 ((n i64)) -> (pid (or nil nil)) (fx+ n 0))\n" ++ "(def h2-bad4 ((n i64)) -> (pid (or i64)) (fx+ n 0))\n" ++ "(def h2-bad5 ((n i64)) -> (pid (or (fn (i64) i64 !e) str)) (fx+ n 0))\n" ++ "(def h2-bad6 ((n i64)) -> (Option (or !vec i64)) (fx+ n 0))\n" ++ "(def h3-bad-let ((n i64)) -> i64 (let (((x (or !vec i64)) 1)) (fx+ n 0)))\n"),
    AdvExp = [
        [type, 'msg-t', ['or', i64, str]],
        [
            def,
            'c1-compound',
            [[u, ['or', i64, str]], [p, [pid, i64]], '&rest', [xs, [list, ['or', i64, str]]]],
            [
                list,
                ['fx*', ['let', [[y, u]], y], 8],
                ['fx*', ['cond', [true, u]], 8],
                ['fx*', [match, u, [v, v]], 8],
                ['fx*', [car, xs], 8],
                ['fx*', ['or', u, "hi"], 8],
                ['fx*', ['and', true, u], 8],
                ['fx*', ['case', 1, [1, p]], 8],
                ['fx*', [bind, [a], u, a], 8],
                ['fx*', ['with-arena', u], 8],
                ['fx*', [pidp, p], 8],
                ['fx*', [list, p], 8],
                ['fx*', [quote, foo], 8]
            ]
        ],
        [
            def,
            'c2-alias',
            [[c, bool], [u, ['or', i64, str]], [p, [pid, i64]], '&rest', xs],
            [
                list,
                ['let', [[y, u]], ['fx*', y, 8]],
                ['let*', [[y, p]], ['fx*', y, 8]],
                ['let', [[y, xs]], ['fx*', y, 8]],
                ['let', [[y, ['if', c, u, 5]]], ['fx*', y, 8]],
                ['fx*', xs, 8],
                [lambda, [[n, i64], '&rest', ys], ['fx*', ys, 8]]
            ]
        ],
        [
            def,
            'c2-type-alias',
            [[m, 'msg-t']],
            [list, ['fx*', m, 8], ['let', [[[k, 'msg-t'], 5]], ['fx+', k, 0]]]
        ],
        [
            def,
            'c2-match-setq',
            [[u, ['or', i64, str]]],
            '!actors',
            [
                list,
                [match, u, [v, ['fx*', v, 8]]],
                [match, u, [u, ['fx*', u, 8]]],
                ['recv-match', [m, ['fx*', m, 8]]],
                ['let', [[y, 5]], [setq, y, u], ['fx*', y, 8]]
            ]
        ],
        [def, 'h1-result-param', [[r, [result, i64, str]], [n, i64]], '->', i64, n],
        [def, 'h1-result-ret', [[r, [result, i64, str]], [n, i64]], '->', [result, i64, str], [ok, 5]],
        [def, 'h2-bad1', [[n, i64]], '->', [pid, ['or', '!vec', i64]], ['fx+', n, 0]],
        [def, 'h2-bad2', [[n, i64]], '->', [list, ['or', '!vec', i64]], ['fx+', n, 0]],
        [def, 'h2-bad3', [[n, i64]], '->', [pid, ['or', nil, nil]], ['fx+', n, 0]],
        [def, 'h2-bad4', [[n, i64]], '->', [pid, ['or', i64]], ['fx+', n, 0]],
        [def, 'h2-bad5', [[n, i64]], '->', [pid, ['or', [fn, [i64], i64, '!e'], str]], ['fx+', n, 0]],
        [def, 'h2-bad6', [[n, i64]], '->', [option, ['or', '!vec', i64]], ['fx+', n, 0]],
        [def, 'h3-bad-let', [[n, i64]], '->', i64, ['let', [[[x, ['or', '!vec', i64]], 1]], ['fx+', n, 0]]]
    ],
    AdvProgOk = xao_st_check_prog("t9a-adv-regressions-prog", AdvSrc, AdvExp, Laws),
    ResImpMap = xao_find_impure_defuns(al_cdr(xao_parse_program("(def h1-pure ((r (Result i64 str))) -> (Result i64 str) r)"))),
    AdvImpOk = (not maps:is_key('h1-pure', ResImpMap)),
    R6 = xao_st_report(
        "t9a-adversarial-regressions",
        case al_truthy(AdvUnitOk) of
            true ->
                case al_truthy(AdvProgOk) of true -> AdvImpOk; false -> nil end;
            false -> nil
        end,
        case (al_truthy(AdvUnitOk) andalso al_truthy(AdvProgOk) andalso al_truthy(AdvImpOk)) of
            true -> "CRITICAL-1/2, HIGH-1/2/3, MEDIUM-1/2 regressions all verified";
            false -> ("unit=" ++ al_str(AdvUnitOk) ++ " prog=" ++ al_str(AdvProgOk) ++ " imp=" ++ al_str(AdvImpOk))
        end
    ),
    R6.

%% t9a part 7: round-2 cross-tool adversarial regressions (HIGH-1/2, MEDIUM-1/3/4, LOW-1).
% !caps: (!io !fs !try)
xao_st_t9a_round2(Laws, TmpDir) ->
    H2Src = ("(def (f !e) ((g (fn (i64) i64 !e)) (n i64)) -> i64 (let (((h (fn (i64) i64 !e)) g)) (fx+ n 0)))\n" ++ "(def (f2 !e) ((g (fn (i64) i64 !e)) (n i64)) -> i64 (fx* (let (((h (fn (i64) i64 !e)) g)) n) 8))\n" ++ "(def (f3 !e) ((g (fn (i64) i64 !e)) (n i64)) -> i64 (let* (((h (fn (i64) i64 !e)) g)) (fx+ n 0)))\n"),
    H2Exp = [
        [
            def,
            [f, '!e'],
            [[g, [fn, [i64], i64, '!e']], [n, i64]],
            '->',
            i64,
            ['let', [[[h, [fn, [i64], i64, '!e']], g]], n]
        ],
        [
            def,
            [f2, '!e'],
            [[g, [fn, [i64], i64, '!e']], [n, i64]],
            '->',
            i64,
            [fxshl, ['let', [[[h, [fn, [i64], i64, '!e']], g]], n], 3]
        ],
        [
            def,
            [f3, '!e'],
            [[g, [fn, [i64], i64, '!e']], [n, i64]],
            '->',
            i64,
            ['let*', [[[h, [fn, [i64], i64, '!e']], g]], n]
        ]
    ],
    H2P = xao_parse_program(H2Src),
    H2Ok = case al_truthy(al_car(H2P)) of
        true ->
            begin
                {values, Of1, Sv1, _Cr1} = xao_optimize_program_cert_ex(al_cdr(H2P), Laws, 4, 250, nil),
                {values, Of2, Sv2, Cr2} = xao_optimize_program_cert_ex(al_cdr(H2P), Laws, 4, 250, true),
                Lt = xao_emit_lean_proof_text(Cr2, Laws),
                case (Of1 =:= H2Exp) of
                    true ->
                        case (Of2 =:= H2Exp) of
                            true ->
                                case (al_at(Sv1, 1) =:= 3) of
                                    true ->
                                        case (al_at(Sv2, 1) =:= 3) of
                                            true ->
                                                case (al_at(Sv2, 2) =:= 3) of
                                                    true ->
                                                        case al_truthy(xao_str_contains_p(Lt, "theorem opt_f_sound")) of
                                                            true ->
                                                                case al_truthy(xao_str_contains_p(Lt, "theorem opt_f2_sound")) of
                                                                    true ->
                                                                        xao_str_contains_p(Lt, "theorem opt_f3_sound");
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
                end
            end;
        false -> nil
    end,
    H1Src = ("(def h1-a ((u (or i64 str))) (bind (x) (values u) (fx* x 8)))\n" ++ "(def h1-b ((p (pid i64))) (bind (x) (values p) (fx* x 8)))\n" ++ "(def h1-c ((u (or i64 str))) (mv-let (x) (values u) (fx* x 8)))\n" ++ "(def h1-d ((u (or i64 str)) (n i64)) (bind (x y) (values u n) (list (fx* x 8) (fx* y 8))))\n"),
    H1Exp = [
        [def, 'h1-a', [[u, ['or', i64, str]]], [bind, [x], [values, u], ['fx*', x, 8]]],
        [def, 'h1-b', [[p, [pid, i64]]], [bind, [x], [values, p], ['fx*', x, 8]]],
        [def, 'h1-c', [[u, ['or', i64, str]]], ['mv-let', [x], [values, u], ['fx*', x, 8]]],
        [
            def,
            'h1-d',
            [[u, ['or', i64, str]], [n, i64]],
            [bind, [x, y], [values, u, n], [list, ['fx*', x, 8], [fxshl, y, 3]]]
        ]
    ],
    H1Ok = xao_st_check_prog("t9a-r2-h1-bind-mv-prog", H1Src, H1Exp, Laws),
    M1Src = ("(def ok-p ((x i64)) -> bool t)\n" ++ "(def m1-f ((p pid) (n i64)) -> (pid (or (ok-p n) (= n 0))) (progn (fx+ n 0) p))\n" ++ "(def m1-g ((p pid) (n i64)) -> (pid (or (ok-p n) (ok-p 1))) (progn (fx+ n 0) p))\n" ++ "(def m1-g2 ((p pid) (n i64)) -> (pid (or (ok-p n) (ok-p n))) (progn (fx+ n 0) p))\n" ++ "(def m1-h ((p pid)) -> (pid (or t)) p)\n"),
    M1Exp = [
        [def, 'ok-p', [[x, i64]], '->', bool, true],
        [def, 'm1-f', [[p, pid], [n, i64]], '->', [pid, ['or', ['ok-p', n], ['=', n, 0]]], [progn, n, p]],
        [def, 'm1-g', [[p, pid], [n, i64]], '->', [pid, ['or', ['ok-p', n], ['ok-p', 1]]], [progn, n, p]],
        [def, 'm1-g2', [[p, pid], [n, i64]], '->', [pid, ['or', ['ok-p', n], ['ok-p', n]]], [progn, n, p]],
        [def, 'm1-h', [[p, pid]], '->', [pid, ['or', true]], p]
    ],
    M1Ok = xao_st_check_prog("t9a-r2-m1-or-pred-prog", M1Src, M1Exp, Laws),
    M3Ok = case al_truthy(xao_st_check_prog(
        "t9a-r2-m3a-alias-uniq-reject",
        "(type UV (!vec i64))\n(def f ((n i64) (x (or i64 UV)) (p (pid UV))) -> i64 (fx+ n 0))\n",
        [
            [type, uv, ['!vec', i64]],
            [def, f, [[n, i64], [x, ['or', i64, uv]], [p, [pid, uv]]], '->', i64, ['fx+', n, 0]]
        ],
        Laws
    )) of
        true ->
            case al_truthy(xao_st_check_prog(
                "t9a-r2-m3b-alias-rest-list",
                "(type StrList (list str))\n(def f ((n i64) &rest (xs StrList)) -> i64 !io (fx+ n 0))\n",
                [[type, strlist, [list, str]], [def, f, [[n, i64], '&rest', [xs, strlist]], '->', i64, '!io', n]],
                Laws
            )) of
                true ->
                    case al_truthy(xao_st_check_prog(
                        "t9a-r2-m3c-reserved-pid-alias",
                        "(type (pid a) (list a))\n(def f ((n i64) (p (pid i64))) -> i64 (fx+ n 0))\n",
                        [[type, [pid, a], [list, a]], [def, f, [[n, i64], [p, [pid, i64]]], '->', i64, ['fx+', n, 0]]],
                        Laws
                    )) of
                        true ->
                            case al_truthy(xao_st_check_prog(
                                "t9a-r2-m3d-bad-alias-nil-nil",
                                "(type U (or nil nil))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
                                [[type, u, ['or', nil, nil]], [def, f, [[n, i64]], '->', i64, ['fx+', n, 0]]],
                                Laws
                            )) of
                                true ->
                                    case al_truthy(xao_st_check_prog(
                                        "t9a-r2-m3e-bad-alias-arity",
                                        "(type U (or i64))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
                                        [[type, u, ['or', i64]], [def, f, [[n, i64]], '->', i64, ['fx+', n, 0]]],
                                        Laws
                                    )) of
                                        true ->
                                            xao_st_check_prog(
                                                "t9a-r2-m3f-cyclic-alias",
                                                "(type A B)\n(type B A)\n(def f ((n i64) (x A)) -> i64 (fx+ n 0))\n",
                                                [[type, a, b], [type, b, a], [def, f, [[n, i64], [x, a]], '->', i64, ['fx+', n, 0]]],
                                                Laws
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
    end,
    M4L1Ok = case al_null(xao_type_expr_p_with(['or', i64, [values, i64, str]], nil, true)) of
        true ->
            case al_null(xao_type_expr_p_with([pid, [values, i64, str]], nil, true)) of
                true ->
                    case al_null(xao_type_expr_p_with(['or', i64, al_sym("nil")], nil, true)) of
                        true ->
                            case al_truthy(xao_st_check_prog(
                                "t9a-r2-m4-nested-values-reject",
                                "(def f ((n i64) (x (or i64 (values i64 str))) (p (pid (values i64 str)))) -> i64 (fx+ n 0))\n",
                                [
                                    [
                                        def,
                                        f,
                                        [[n, i64], [x, ['or', i64, [values, i64, str]]], [p, [pid, [values, i64, str]]]],
                                        '->',
                                        i64,
                                        ['fx+', n, 0]
                                    ]
                                ],
                                Laws
                            )) of
                                true ->
                                    xao_st_check_prog(
                                        "t9a-r2-l1-escaped-nil-reject",
                                        "(def f ((n i64) (x (or i64 |nil|))) -> i64 (fx+ n 0))\n",
                                        [[def, f, [[n, i64], [x, ['or', i64, al_sym("nil")]]], '->', i64, ['fx+', n, 0]]],
                                        Laws
                                    );
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    R7 = xao_st_report(
        "t9a-round2-cross-tool-regressions",
        case al_truthy(H2Ok) of
            true ->
                case al_truthy(H1Ok) of
                    true ->
                        case al_truthy(M1Ok) of
                            true ->
                                case al_truthy(M3Ok) of true -> M4L1Ok; false -> nil end;
                            false -> nil
                        end;
                    false -> nil
                end;
            false -> nil
        end,
        case (al_truthy(H2Ok) andalso
            al_truthy(H1Ok) andalso
            al_truthy(M1Ok) andalso
            al_truthy(M3Ok) andalso
            al_truthy(M4L1Ok)) of
            true -> "HIGH-2, HIGH-1, MEDIUM-1, MEDIUM-3, MEDIUM-4, LOW-1 all verified";
            false -> ("h2=" ++ al_str(H2Ok) ++ " h1=" ++ al_str(H1Ok) ++ " m1=" ++ al_str(M1Ok) ++ " m3=" ++ al_str(M3Ok) ++ " m4l1=" ++ al_str(M4L1Ok))
        end
    ),
    R7.

%% Check a type-declaration fixture without involving the optimizer or relying on a particular error message.
% local
% -spec xao_st_invalid_decl_p(string()) -> boolean().
xao_st_invalid_decl_p(Src) ->
    al_null(al_car(xao_collect_and_validate_aliases(al_cdr(xao_parse_program(Src)), #{}))).

%% Self-test Wave-T9B support: !e effect parameters in struct/data/type headers, length-indexed vectors, return-refinement preservation, end-to-end round-trips, and adversarial review regressions (F1..F8).
% !caps: (!io !fs !exec !try)
xao_st_test_t9b(Laws, TmpDir, Certs) ->
    TpA = al_put(#{}, "a", true),
    EpE = al_put(#{}, "!e", true),
    EmptySym = al_sym(""),
    R1 = xao_st_t9b_eparam_headers(Laws, TmpDir, Certs, EmptySym),
    R2 = xao_st_t9b_eparam_decls(Laws, TmpDir, Certs, TpA, EpE),
    R3 = xao_st_t9b_vec_lengths(Laws, TmpDir, Certs, TpA, EpE),
    R4 = xao_st_t9b_ret_split(Laws, TmpDir, Certs, EpE),
    R5 = xao_st_t9b_e2e(Laws, TmpDir, Certs),
    R6 = xao_st_t9b_adversarial(Laws, TmpDir, Certs),
    case al_truthy(R1) of
        true ->
            case al_truthy(R2) of
                true ->
                    case al_truthy(R3) of
                        true ->
                            case al_truthy(R4) of
                                true ->
                                    case al_truthy(R5) of true -> R6; false -> nil end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% t9b part 1: effect parameters !e in struct/defstruct/data/type headers, positives and every forbidden
%% binder class.
% !caps: (!io !fs !exec !try)
xao_st_t9b_eparam_headers(Laws, TmpDir, Certs, EmptySym) ->
    HdrOk = case al_truthy(xao_type_hdr_valid_p([router, '!e'])) of
        true ->
            case (xao_type_hdr_name([router, '!e']) =:= router) of
                true ->
                    case (xao_type_hdr_params([router, '!e']) =:= ['!e']) of
                        true ->
                            case al_null(xao_type_hdr_tparams([router, '!e'])) of
                                true ->
                                    case (xao_type_hdr_eparams([router, '!e']) =:= ['!e']) of
                                        true ->
                                            case al_truthy(xao_type_hdr_valid_p([pipe, a, '!e'])) of
                                                true ->
                                                    case (xao_type_hdr_params([pipe, a, '!e']) =:= [a, '!e']) of
                                                        true ->
                                                            case (xao_type_hdr_tparams([pipe, a, '!e']) =:= [a]) of
                                                                true ->
                                                                    case (xao_type_hdr_eparams([pipe, a, '!e']) =:= ['!e']) of
                                                                        true ->
                                                                            case al_truthy(xao_type_hdr_valid_p([handler, '!e1', '!e2'])) of
                                                                                true ->
                                                                                    case (xao_type_hdr_eparams([handler, '!e1', '!e2']) =:= ['!e1', '!e2']) of
                                                                                        true ->
                                                                                            case al_truthy(xao_proper_list_all_p(
                                                                                                [
                                                                                                    '!io',
                                                                                                    '!dyn',
                                                                                                    '!fs',
                                                                                                    '!fs-ro',
                                                                                                    '!fs-rw',
                                                                                                    '!net',
                                                                                                    '!exec',
                                                                                                    '!actors',
                                                                                                    '!jit',
                                                                                                    '!try',
                                                                                                    '!pure',
                                                                                                    '!vec',
                                                                                                    '!map',
                                                                                                    '!i64-vec',
                                                                                                    '!f64-vec',
                                                                                                    '!f32-vec',
                                                                                                    '!i32-vec',
                                                                                                    '!u8-vec',
                                                                                                    '!'
                                                                                                ],
                                                                                                fun(Binder) -> al_null(xao_type_hdr_valid_p([router, Binder])) end
                                                                                            )) of
                                                                                                true ->
                                                                                                    (al_null(xao_type_hdr_valid_p([pipe, true, '!e'])) andalso
                                                                                                        al_null(xao_type_hdr_valid_p([pipe, i64, '!e'])) andalso
                                                                                                        al_null(xao_fn_hdr_valid_p([f, true])) andalso
                                                                                                        al_null(xao_fn_hdr_valid_p([f, i64])) andalso
                                                                                                        al_null(xao_type_hdr_valid_p([router, '!e', '!e'])) andalso
                                                                                                        al_null(xao_type_hdr_valid_p([router, '!e', '!e'])) andalso
                                                                                                        al_null(xao_type_hdr_valid_p([pipe, a, a])) andalso
                                                                                                        al_null(xao_type_hdr_valid_p([pipe, a, a])) andalso
                                                                                                        al_null(xao_type_hdr_valid_p([router, al_sym("!e/x")])) andalso
                                                                                                        al_null(xao_type_hdr_valid_p([router, al_sym("!mod/e")])) andalso
                                                                                                        al_null(xao_type_hdr_valid_p([router, al_sym("!/")])) andalso
                                                                                                        al_null(xao_type_hdr_valid_p([pipe, al_sym("a/b"), '!e'])) andalso
                                                                                                        al_null(xao_eparam_sym_p(al_sym("!e/x"))) andalso
                                                                                                        al_null(xao_fn_hdr_valid_p([f, al_sym("!e/x")])) andalso
                                                                                                        al_null(xao_type_hdr_valid_p([router])) andalso
                                                                                                        al_null(xao_type_hdr_valid_p([router, EmptySym])));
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
    R1 = xao_st_report(
        "t9b-eparam-type-headers",
        HdrOk,
        "struct/data/type !e header binders accepted; caps, unique sigils, reserved binders, duplicates, and '/' rejected"
    ),
    R1.

%% t9b part 2: declaration body validation, undeclared !e rejection and arity/use-site validation.
% !caps: (!io !fs !exec !try)
xao_st_t9b_eparam_decls(Laws, TmpDir, Certs, TpA, EpE) ->
    DeclP = xao_parse_program(("(struct (Router !e) (handler (fn (i64) i64 !e)))\n" ++ "(defstruct (Router2 !e) (handler (fn (i64) i64 !e)))\n" ++ "(data (Pipe a !e) (PNone) (PStep (f (fn (a) a !e))))\n" ++ "(type (Handler !e) (fn (i64) i64 !e))\n" ++ "(type (PipeAlias a !e) (Pipe a !e))\n")),
    DeclAr = case al_truthy(al_car(DeclP)) of
        true -> xao_collect_and_validate_aliases(al_cdr(DeclP), #{});
        false -> [nil]
    end,
    DeclAl = al_cdr(DeclAr),
    TctxE = xao_make_tctx(EpE, DeclAl),
    Tctx0 = xao_make_tctx(nil, DeclAl),
    DeclsOk = case al_truthy(al_car(DeclP)) of
        true ->
            case al_truthy(al_car(DeclAr)) of
                true ->
                    case al_truthy(xao_type_expr_p_with_eff([router, '!e'], nil, TctxE, true)) of
                        true ->
                            case al_truthy(xao_type_expr_p_with_eff([router, '!io'], nil, Tctx0, true)) of
                                true ->
                                    case al_truthy(xao_type_expr_p_with_eff([router, '!pure'], nil, Tctx0, true)) of
                                        true ->
                                            case al_truthy(xao_type_expr_p_with_eff([router, nil], nil, Tctx0, true)) of
                                                true ->
                                                    case al_truthy(xao_type_expr_p_with_eff([router, ['!io', '!fs-ro']], nil, Tctx0, true)) of
                                                        true ->
                                                            case al_truthy(xao_type_expr_p_with_eff([router, ['!io', '!e']], nil, TctxE, true)) of
                                                                true ->
                                                                    case al_truthy(xao_type_expr_p_with_eff([router2, '!io'], nil, Tctx0, true)) of
                                                                        true ->
                                                                            case al_truthy(xao_type_expr_p_with_eff([pipe, i64, '!e'], nil, TctxE, true)) of
                                                                                true ->
                                                                                    case al_truthy(xao_type_expr_p_with_eff([pipe, a, '!e'], TpA, TctxE, true)) of
                                                                                        true ->
                                                                                            case al_truthy(xao_type_expr_p_with_eff([pipe, ['i64-vec', 4], '!io'], nil, Tctx0, true)) of
                                                                                                true ->
                                                                                                    case al_truthy(xao_type_expr_p_with_eff([handler, '!e'], nil, TctxE, true)) of
                                                                                                        true ->
                                                                                                            case al_truthy(xao_type_expr_p_with_eff([handler, '!io'], nil, Tctx0, true)) of
                                                                                                                true ->
                                                                                                                    case al_truthy(xao_type_expr_p_with_eff([handler, ['!io', '!e']], nil, TctxE, true)) of
                                                                                                                        true ->
                                                                                                                            case al_truthy(xao_type_expr_p_with_eff([pipealias, i64, '!e'], nil, TctxE, true)) of
                                                                                                                                true ->
                                                                                                                                    case al_truthy(xao_type_expr_p_with_eff([extrouter, '!e'], nil, EpE, true)) of
                                                                                                                                        true ->
                                                                                                                                            case al_truthy(xao_type_expr_p_with_eff([extrouter, '!io'], nil, nil, true)) of
                                                                                                                                                true ->
                                                                                                                                                    case al_truthy(xao_type_expr_p_with_eff([extpipe, i64, '!e'], nil, EpE, true)) of
                                                                                                                                                        true ->
                                                                                                                                                            case al_truthy(xao_type_expr_p_with_eff([extrouter, ['!io', '!e']], nil, EpE, true)) of
                                                                                                                                                                true ->
                                                                                                                                                                    case al_null(xao_type_expr_p_with_eff([extrouter, '!e'], nil, nil, true)) of
                                                                                                                                                                        true ->
                                                                                                                                                                            case al_null(xao_type_expr_p_with_eff([extrouter, '!vec'], nil, EpE, true)) of
                                                                                                                                                                                true ->
                                                                                                                                                                                    case al_null(xao_type_expr_p_with_eff([extrouter, ['!vec', i64]], nil, EpE, true)) of
                                                                                                                                                                                        true ->
                                                                                                                                                                                            case al_null(xao_type_expr_p_with_eff(router, nil, TctxE, true)) of
                                                                                                                                                                                                true ->
                                                                                                                                                                                                    case al_null(xao_type_expr_p_with_eff([router], nil, TctxE, true)) of
                                                                                                                                                                                                        true ->
                                                                                                                                                                                                            case al_null(xao_type_expr_p_with_eff([router, '!io', '!fs'], nil, TctxE, true)) of
                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                    case al_null(xao_type_expr_p_with_eff([router, i64], nil, TctxE, true)) of
                                                                                                                                                                                                                        true ->
                                                                                                                                                                                                                            case al_null(xao_type_expr_p_with_eff([router, '!vec'], nil, TctxE, true)) of
                                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                                    case al_null(xao_type_expr_p_with_eff([router, '!e'], nil, Tctx0, true)) of
                                                                                                                                                                                                                                        true ->
                                                                                                                                                                                                                                            case al_null(xao_type_expr_p_with_eff([pipe, i64], nil, TctxE, true)) of
                                                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                                                    case al_null(xao_type_expr_p_with_eff([pipe, '!io', i64], nil, TctxE, true)) of
                                                                                                                                                                                                                                                        true ->
                                                                                                                                                                                                                                                            case al_null(xao_type_expr_p_with_eff([pipe, ['!vec', i64], '!io'], nil, Tctx0, true)) of
                                                                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                                                                    case al_null(xao_type_expr_p_with_eff(handler, nil, TctxE, true)) of
                                                                                                                                                                                                                                                                        true ->
                                                                                                                                                                                                                                                                            case al_null(xao_type_expr_p_with_eff([handler], nil, TctxE, true)) of
                                                                                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                                                                                    case al_null(xao_type_expr_p_with_eff([handler, i64], nil, TctxE, true)) of
                                                                                                                                                                                                                                                                                        true ->
                                                                                                                                                                                                                                                                                            case al_null(xao_type_expr_p_with_eff([handler, '!e'], nil, Tctx0, true)) of
                                                                                                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                                                                                                    xao_proper_list_all_p(
                                                                                                                                                                                                                                                                                                        [
                                                                                                                                                                                                                                                                                                            "(struct (Router !e) (handler (fn (i64) i64 !other)))",
                                                                                                                                                                                                                                                                                                            "(struct Router (handler (fn (i64) i64 !e)))",
                                                                                                                                                                                                                                                                                                            "(defstruct (Router !e) (handler (fn (i64) i64 !bad)))",
                                                                                                                                                                                                                                                                                                            "(data (Pipe a !e) (PNone) (PStep (f (fn (a) a !other))))",
                                                                                                                                                                                                                                                                                                            "(data (Pipe a) (PNone) (PStep (f (fn (a) a !e))))",
                                                                                                                                                                                                                                                                                                            "(type (Handler !e) (fn (i64) i64 !other))",
                                                                                                                                                                                                                                                                                                            "(type Handler (fn (i64) i64 !e))",
                                                                                                                                                                                                                                                                                                            "(struct (Bad !e) (x !e))",
                                                                                                                                                                                                                                                                                                            "(type (Bad !e) !e)"
                                                                                                                                                                                                                                                                                                        ],
                                                                                                                                                                                                                                                                                                        fun(Src) -> xao_st_invalid_decl_p(Src) end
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
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    R2 = xao_st_report(
        "t9b-eparam-decls-and-uses",
        DeclsOk,
        "struct/defstruct/data/type !e bodies, arity, and use-site validation verified"
    ),
    R2.

%% t9b part 3: length-indexed vectors, bounds 0..1048576 and negatives.
% !caps: (!io !fs !exec !try)
xao_st_t9b_vec_lengths(Laws, TmpDir, Certs, TpA, EpE) ->
    VlenOk = case al_truthy(xao_proper_list_all_p(
        [
            "i64-vec",
            "!i64-vec",
            "f64-vec",
            "!f64-vec",
            "f32-vec",
            "!f32-vec",
            "i32-vec",
            "!i32-vec",
            "u8-vec",
            "!u8-vec"
        ],
        fun(Name) -> xao_builtin_type_ctor_p(Name) end
    )) of
        true ->
            case al_truthy(xao_type_expr_p_with([vec, i64, 0], nil, nil)) of
                true ->
                    case al_truthy(xao_type_expr_p_with([vec, i64, 4], nil, nil)) of
                        true ->
                            case al_truthy(xao_type_expr_p_with([vec, i64, 1048576], nil, nil)) of
                                true ->
                                    case al_truthy(xao_type_expr_p_with([vec, a, 4], TpA, nil)) of
                                        true ->
                                            case al_truthy(xao_proper_list_all_p(
                                                [
                                                    [vec, ['i64-vec', 4], 8],
                                                    ['!vec', i64, 0],
                                                    ['!vec', i64, 4],
                                                    ['!vec', i64, 1048576],
                                                    ['i64-vec', 0],
                                                    ['i64-vec', 4],
                                                    ['i64-vec', 1048576],
                                                    ['!i64-vec', 4],
                                                    ['f64-vec', 8],
                                                    ['!f64-vec', 8],
                                                    ['f32-vec', 3],
                                                    ['!f32-vec', 3],
                                                    ['i32-vec', 2],
                                                    ['!i32-vec', 2],
                                                    ['u8-vec', 16],
                                                    ['!u8-vec', 16],
                                                    [list, ['i64-vec', 4]],
                                                    ['or', ['i64-vec', 4], str],
                                                    [pid, ['u8-vec', 16]]
                                                ],
                                                fun(Ty) -> xao_type_expr_p_with(Ty, nil, nil) end
                                            )) of
                                                true ->
                                                    case al_truthy(xao_type_expr_p_with_eff([fn, [['f32-vec', 4]], ['f64-vec', 4], '!e'], nil, EpE, nil)) of
                                                        true ->
                                                            case al_truthy(xao_proper_list_all_p(
                                                                [
                                                                    ['i64-vec', -1],
                                                                    ['!i64-vec', -1],
                                                                    [vec, i64, -1],
                                                                    ['!vec', i64, -1],
                                                                    ['f64-vec', -5],
                                                                    ['i64-vec', 1048577],
                                                                    ['!vec', i64, 1048577],
                                                                    ['u8-vec', 1048577],
                                                                    ['i64-vec', 999999999999999999999999999]
                                                                ],
                                                                fun(Ty_1) -> al_null(xao_type_expr_p_with(Ty_1, nil, true)) end
                                                            )) of
                                                                true ->
                                                                    case al_null(xao_type_expr_p_with(['i64-vec', al_f64("4.0")], nil, true)) of
                                                                        true ->
                                                                            case al_truthy(xao_proper_list_all_p(
                                                                                [
                                                                                    ['i64-vec', ['%f64', "4.0"]],
                                                                                    ['i64-vec', "4"],
                                                                                    ['i64-vec', n],
                                                                                    [vec, i64, str],
                                                                                    ['i64-vec'],
                                                                                    ['!i64-vec'],
                                                                                    ['i64-vec', 4, 5],
                                                                                    [vec, i64, 4, 5],
                                                                                    ['!vec', i64, 4, 5],
                                                                                    [list, ['!i64-vec', 4]],
                                                                                    [vec, ['!i64-vec', 4], 2],
                                                                                    [vec, ['!vec', i64, 4], 2],
                                                                                    ['or', ['!i64-vec', 4], str],
                                                                                    [pid, ['!u8-vec', 16]]
                                                                                ],
                                                                                fun(Ty_2) -> al_null(xao_type_expr_p_with(Ty_2, nil, true)) end
                                                                            )) of
                                                                                true ->
                                                                                    case al_null(xao_valid_lambda_form_p([lambda, [[v, ['!i64-vec', 4]]], v])) of
                                                                                        true ->
                                                                                            case al_null(xao_valid_lambda_form_p([lambda, [v], '->', ['!i64-vec', 4], v])) of
                                                                                                true ->
                                                                                                    case al_truthy(xao_valid_lambda_form_p([lambda, [[v, ['i64-vec', 4]]], '->', ['i64-vec', 4], v])) of
                                                                                                        true ->
                                                                                                            case al_null(xao_pure_expr_p([bind, [[v, ['!vec', i64, 4]]], q, v])) of
                                                                                                                true ->
                                                                                                                    xao_pure_expr_p([bind, [[v, ['i64-vec', 4]]], q, v]);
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
    R3 = xao_st_report(
        "t9b-length-indexed-vecs",
        VlenOk,
        "length-indexed vec/!vec/i64-vec/f64-vec/f32-vec/i32-vec/u8-vec validation and bounds enforced"
    ),
    R3.

%% t9b part 4: return-refinement splitting and xao-user-struct-ret-p never strip a length or !e.
% !caps: (!io !fs !exec !try)
xao_st_t9b_ret_split(Laws, TmpDir, Certs, EpE) ->
    SplitOk = case al_truthy(xao_proper_list_all_p(
        [
            ['i64-vec', 4],
            ['i64-vec', ['%f64', "4.0"]],
            ['!i64-vec', 4],
            ['f64-vec', 8],
            ['!f64-vec', 8],
            ['f32-vec', 3],
            ['i32-vec', 2],
            ['u8-vec', 16],
            ['!u8-vec', 16],
            [vec, i64, 4],
            ['!vec', i64, 4]
        ],
        fun(Ty) -> xao_st_unsplit_type_p(Ty) end
    )) of
        true ->
            case (xao_split_ret_refinement_with([['i64-vec', 4], ['>', ['i64-vec-len', result], 0]], nil) =:= al_cons(['i64-vec', 4], ['>', ['i64-vec-len', result], 0])) of
                true ->
                    case (xao_split_ret_refinement_with([['!i64-vec', 4], ['>', ['i64-vec-len', result], 0]], nil) =:= al_cons(['!i64-vec', 4], ['>', ['i64-vec-len', result], 0])) of
                        true ->
                            case (xao_split_ret_refinement_with([[vec, i64, 4], ['>', ['vec-len', result], 0]], nil) =:= al_cons([vec, i64, 4], ['>', ['vec-len', result], 0])) of
                                true ->
                                    case (xao_split_ret_refinement_with(['i64-vec', ['>', ['i64-vec-len', result], 0]], nil) =:= al_cons('i64-vec', ['>', ['i64-vec-len', result], 0])) of
                                        true ->
                                            case (xao_split_ret_refinement_with_eff([router, '!e'], nil, EpE) =:= [[router, '!e']]) of
                                                true ->
                                                    case (xao_split_ret_refinement_with_eff([router, '!io'], nil, nil) =:= [[router, '!io']]) of
                                                        true ->
                                                            case (xao_split_ret_refinement_with_eff([router, ['!io', '!e']], nil, EpE) =:= [[router, ['!io', '!e']]]) of
                                                                true ->
                                                                    case (xao_split_ret_refinement_with_eff([[router, '!e'], ['not', [null, result]]], nil, EpE) =:= al_cons([router, '!e'], ['not', [null, result]])) of
                                                                        true ->
                                                                            case (xao_split_ret_refinement_with_eff([pipe, i64, '!e'], nil, EpE) =:= [[pipe, i64, '!e']]) of
                                                                                true ->
                                                                                    case (xao_split_ret_refinement_with([option, ['i64-vec', 4]], nil) =:= [[option, ['i64-vec', 4]]]) of
                                                                                        true ->
                                                                                            case (xao_split_ret_refinement_with_eff([option, [router, '!e']], nil, EpE) =:= [[option, [router, '!e']]]) of
                                                                                                true ->
                                                                                                    case (xao_split_ret_refinement_with([pid, ['or', ['i64-vec', 4], str]], nil) =:= [[pid, ['or', ['i64-vec', 4], str]]]) of
                                                                                                        true ->
                                                                                                            case (xao_split_ret_refinement_with([list, ['or', [vec, i64, 4], str]], nil) =:= [[list, ['or', [vec, i64, 4], str]]]) of
                                                                                                                true ->
                                                                                                                    case al_null(xao_user_struct_ret_p(['i64-vec', 4])) of
                                                                                                                        true ->
                                                                                                                            case al_null(xao_user_struct_ret_p(['!i64-vec', 4])) of
                                                                                                                                true ->
                                                                                                                                    case al_null(xao_user_struct_ret_p(['f64-vec', 8])) of
                                                                                                                                        true ->
                                                                                                                                            case al_null(xao_user_struct_ret_p(['!u8-vec', 16])) of
                                                                                                                                                true ->
                                                                                                                                                    case al_null(xao_user_struct_ret_p([vec, i64, 4])) of
                                                                                                                                                        true ->
                                                                                                                                                            case al_null(xao_user_struct_ret_p(['!vec', i64, 4])) of
                                                                                                                                                                true ->
                                                                                                                                                                    case al_null(xao_user_struct_ret_p([['i64-vec', 4], ['>', ['i64-vec-len', result], 0]])) of
                                                                                                                                                                        true ->
                                                                                                                                                                            case al_truthy(xao_user_struct_ret_p_with_eff([router, '!e'], nil, EpE)) of
                                                                                                                                                                                true ->
                                                                                                                                                                                    case al_truthy(xao_user_struct_ret_p_with_eff([pipe, i64, '!e'], nil, EpE)) of
                                                                                                                                                                                        true ->
                                                                                                                                                                                            case al_truthy(xao_user_struct_ret_p_with_eff([[router, '!e'], ['not', [null, result]]], nil, EpE)) of
                                                                                                                                                                                                true ->
                                                                                                                                                                                                    ((not al_null(al_car(xao_parse_program("(def f ((v (i64-vec 4))) -> (i64-vec 4) (->> v))")))) andalso
                                                                                                                                                                                                        (not al_null(al_car(xao_parse_program("(def f ((v (i64-vec 4))) -> ((i64-vec 4) (> (i64-vec-len result) 0)) (->> v))")))) andalso
                                                                                                                                                                                                        al_null(al_car(xao_parse_program("(def f ((v (i64-vec 4))) -> ((i64-vec 4) (->>)) v)"))) andalso
                                                                                                                                                                                                        al_null(al_car(xao_parse_program("(def (f !e) ((r (Router !e))) -> ((Router !e) (->>)) !e r)"))));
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
    end,
    R4 = xao_st_report(
        "t9b-ret-split-no-strip",
        SplitOk,
        "-> (i64-vec 4) and -> (Router !e) preserved unsplit; true refinements and xao-user-struct-ret-p exact"
    ),
    R4.

%% t9b part 5: parse, optimize, format and reparse round-trip plus fail-closed negatives.
% !caps: (!io !fs !exec !try)
xao_st_t9b_e2e(Laws, TmpDir, Certs) ->
    RtSrc = ("(struct (Router !e) (handler (fn (i64) i64 !e)))\n" ++ "(defstruct (FixedBuf !e) (buf (i64-vec 4)) (cb (fn ((i64-vec 4)) (i64-vec 4) !e)))\n" ++ "(data (Pipe a !e) (PNone) (PStep (f (fn (a) a !e))))\n" ++ "(type (Handler !e) (fn (i64) i64 !e))\n" ++ "(type Vec4 (i64-vec 4))\n" ++ "(def (use-router !e) ((r (Router !e)) (h (Handler !e)) (n i64)) -> (Router !e) !e (progn (funcall h (fx+ 1 2)) r))\n" ++ "(def use-router-io ((r (Router !io)) (p (Pipe i64 !io)) (n i64)) -> i64 !io (fx+ n 0))\n" ++ "(def (use-pipe a !e) ((p (Pipe a !e)) (n i64)) -> (Pipe a !e) !e (let (((q (Pipe a !e)) p)) (progn (fx+ 2 3) q)))\n" ++ "(def use-v4-ret ((v (i64-vec 4)) (n i64)) -> (i64-vec 4) (progn (fx+ n 0) v))\n" ++ "(def use-v4 ((v (i64-vec 4)) (u (!vec i64 4)) (n i64) &rest (xs (list (u8-vec 16)))) -> ((i64-vec 4) (> (i64-vec-len result) 0)) (let (((tmp (!i64-vec 4)) (i64-vec-make 4 (fx+ n 0)))) (bind ((f (f64-vec 8))) (values (f64-vec-make 8 0.0)) (progn (funcall (lambda ((w (f32-vec 3))) -> (f32-vec 3) w) (f32-vec-make 3 0.0)) (fx* v 8) v))))\n"),
    RtExp = ("(struct (router !e) (handler (fn (i64) i64 !e)))\n\n" ++ "(defstruct (fixedbuf !e) (buf (i64-vec 4)) (cb (fn ((i64-vec 4)) (i64-vec 4) !e)))\n\n" ++ "(data (pipe a !e) (pnone) (pstep (f (fn (a) a !e))))\n\n" ++ "(type (handler !e) (fn (i64) i64 !e))\n\n" ++ "(type vec4 (i64-vec 4))\n\n" ++ "(def (use-router !e) ((r (router !e)) (h (handler !e)) (n i64)) -> (router !e) !e (progn (funcall h 3) r))\n\n" ++ "(def use-router-io ((r (router !io)) (p (pipe i64 !io)) (n i64)) -> i64 !io n)\n\n" ++ "(def (use-pipe a !e) ((p (pipe a !e)) (n i64)) -> (pipe a !e) !e (let (((q (pipe a !e)) p)) (progn 5 q)))\n\n" ++ "(def use-v4-ret ((v (i64-vec 4)) (n i64)) -> (i64-vec 4) (progn n v))\n\n" ++ "(def use-v4 ((v (i64-vec 4)) (u (!vec i64 4)) (n i64) &rest (xs (list (u8-vec 16)))) -> ((i64-vec 4) (> (i64-vec-len result) 0)) (let (((tmp (!i64-vec 4)) (i64-vec-make 4 n))) (bind ((f (f64-vec 8))) (values (f64-vec-make 8 0.0)) (progn (funcall (lambda ((w (f32-vec 3))) -> (f32-vec 3) w) (f32-vec-make 3 0.0)) (fx* v 8) v))))\n"),
    RtP1 = xao_parse_program(RtSrc),
    RtE2eOk = case al_truthy(al_car(RtP1)) of
        true ->
            begin
                {values, Of, _Dc, Rcnt, Vcnt, _On, _Nn} = xao_optimize_program(al_cdr(RtP1), Laws, 4, 250),
                Txt = xao_format_out(Of),
                RtP2 = xao_parse_program(Txt),
                case (Rcnt =:= Vcnt) of
                    true ->
                        case (Rcnt =:= 5) of
                            true ->
                                case (Txt =:= RtExp) of
                                    true ->
                                        case al_truthy(al_car(RtP2)) of true -> (al_cdr(RtP2) =:= Of); false -> nil end;
                                    false -> nil
                                end;
                            false -> nil
                        end;
                    false -> nil
                end
            end;
        false -> nil
    end,
    NegOk = case al_truthy(xao_st_check_prog(
        "t9b-neg-bad-struct-hdr-cap",
        "(struct (Router !io) (h (fn (i64) i64 !io)))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
        [
            [struct, [router, '!io'], [h, [fn, [i64], i64, '!io']]],
            [def, f, [[n, i64]], '->', i64, ['fx+', n, 0]]
        ],
        Laws
    )) of
        true ->
            case al_truthy(xao_st_check_prog(
                "t9b-neg-bad-struct-undeclared-eff",
                "(struct (Router !e) (h (fn (i64) i64 !other)))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
                [
                    [struct, [router, '!e'], [h, [fn, [i64], i64, '!other']]],
                    [def, f, [[n, i64]], '->', i64, ['fx+', n, 0]]
                ],
                Laws
            )) of
                true ->
                    case al_truthy(xao_st_check_prog(
                        "t9b-neg-bad-data-undeclared-eff",
                        "(data (Pipe a !e) (PNone) (PStep (f (fn (a) a !bad))))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
                        [
                            [data, [pipe, a, '!e'], [pnone], [pstep, [f, [fn, [a], a, '!bad']]]],
                            [def, f, [[n, i64]], '->', i64, ['fx+', n, 0]]
                        ],
                        Laws
                    )) of
                        true ->
                            case al_truthy(xao_st_check_prog(
                                "t9b-neg-bad-type-undeclared-eff",
                                "(type (Handler !e) (fn (i64) i64 !bad))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
                                [[type, [handler, '!e'], [fn, [i64], i64, '!bad']], [def, f, [[n, i64]], '->', i64, ['fx+', n, 0]]],
                                Laws
                            )) of
                                true ->
                                    case al_truthy(xao_st_check_prog(
                                        "t9b-neg-use-arity-mismatch",
                                        "(struct (Router !e) (h (fn (i64) i64 !e)))\n(def f ((r (Router !io !fs)) (n i64)) -> i64 (fx+ n 0))\n",
                                        [
                                            [struct, [router, '!e'], [h, [fn, [i64], i64, '!e']]],
                                            [def, f, [[r, [router, '!io', '!fs']], [n, i64]], '->', i64, ['fx+', n, 0]]
                                        ],
                                        Laws
                                    )) of
                                        true ->
                                            case al_truthy(xao_st_check_prog(
                                                "t9b-neg-bad-vec-len-neg",
                                                "(def f ((v (i64-vec -1)) (n i64)) -> i64 (fx+ n 0))\n",
                                                [[def, f, [[v, ['i64-vec', -1]], [n, i64]], '->', i64, ['fx+', n, 0]]],
                                                Laws
                                            )) of
                                                true ->
                                                    case al_truthy(xao_st_check_prog(
                                                        "t9b-neg-bad-vec-len-over",
                                                        "(def f ((n i64)) -> (u8-vec 1048577) (fx+ n 0))\n",
                                                        [[def, f, [[n, i64]], '->', ['u8-vec', 1048577], ['fx+', n, 0]]],
                                                        Laws
                                                    )) of
                                                        true ->
                                                            case al_truthy(xao_st_check_prog(
                                                                "t9b-neg-nested-uniq-vec-len",
                                                                "(def f ((xs (list (!i64-vec 4))) (n i64)) -> i64 (fx+ n 0))\n",
                                                                [[def, f, [[xs, [list, ['!i64-vec', 4]]], [n, i64]], '->', i64, ['fx+', n, 0]]],
                                                                Laws
                                                            )) of
                                                                true ->
                                                                    case al_truthy(xao_st_check_prog(
                                                                        "t9b-neg-ret-union-bad-vec-len",
                                                                        "(def f ((n i64)) -> (pid (or (i64-vec -1) str)) (fx+ n 0))\n",
                                                                        [[def, f, [[n, i64]], '->', [pid, ['or', ['i64-vec', -1], str]], ['fx+', n, 0]]],
                                                                        Laws
                                                                    )) of
                                                                        true ->
                                                                            xao_st_check_prog(
                                                                                "t9b-neg-ret-refined-bad-vec-len",
                                                                                "(def f ((n i64)) -> ((i64-vec -1) (> (i64-vec-len result) 0)) (fx+ n 0))\n",
                                                                                [[def, f, [[n, i64]], '->', [['i64-vec', -1], ['>', ['i64-vec-len', result], 0]], ['fx+', n, 0]]],
                                                                                Laws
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
    end,
    R5 = xao_st_report(
        "t9b-e2e-roundtrip-and-negatives",
        case al_truthy(RtE2eOk) of true -> NegOk; false -> nil end,
        case (al_truthy(RtE2eOk) andalso al_truthy(NegOk)) of
            true -> "end-to-end xao-parse-program round-trip preserved all T9B types and fail-closed negatives held";
            false -> ("e2e=" ++ al_str(RtE2eOk) ++ " neg=" ++ al_str(NegOk))
        end
    ),
    R5.

%% t9b part 6: adversarial review regressions F1..F8 (F2 defers its Lean kernel check to certs).
% !caps: (!io !fs !exec !try)
xao_st_t9b_adversarial(Laws, TmpDir, Certs) ->
    F1Ok = case al_truthy(xao_st_check_prog(
        "t9b-f1-reserved-def-t",
        "(def (f T) ((x T) (n i64)) -> i64 (fx+ n 0))\n",
        [[def, [f, true], [[x, true], [n, i64]], '->', i64, ['fx+', n, 0]]],
        Laws
    )) of
        true ->
            xao_st_check_prog(
                "t9b-f1-reserved-data-t",
                "(data (Pipe T !e) (PNone) (PStep (f (fn (T) T !e))))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
                [
                    [data, [pipe, true, '!e'], [pnone], [pstep, [f, [fn, [true], true, '!e']]]],
                    [def, f, [[n, i64]], '->', i64, ['fx+', n, 0]]
                ],
                Laws
            );
        false -> nil
    end,
    F2Lean = xao_st_t9b_f2_cert(Laws),
    F2Ok = case (al_len(F2Lean) > 0) of
        true ->
            case al_truthy(xao_str_contains_p(F2Lean, "theorem opt_f_sound")) of
                true ->
                    case al_truthy(xao_str_contains_p(F2Lean, "law_fxmul_8_r_sound")) of
                        true ->
                            case (not al_truthy(xao_str_contains_p(F2Lean, "congrArg"))) of
                                true ->
                                    xao_st_defer_kernel_check("t9b-f2-lean-kernel-router-let", F2Lean, Certs);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    F3Ok = case al_truthy(xao_st_check_prog(
        "t9b-f3-alias-val-slot-eff-reject",
        "(type (Wrap a) (ExtBox a))\n(def f ((x (Wrap !io)) (n i64)) -> i64 (fx+ n 0))\n",
        [[type, [wrap, a], [extbox, a]], [def, f, [[x, [wrap, '!io']], [n, i64]], '->', i64, ['fx+', n, 0]]],
        Laws
    )) of
        true ->
            case al_truthy(xao_st_check_prog(
                "t9b-f3-alias-unused-arg-reject",
                "(type (Phantom a) i64)\n(def f ((x (Phantom !io)) (n i64)) -> i64 (fx+ n 0))\n",
                [[type, [phantom, a], i64], [def, f, [[x, [phantom, '!io']], [n, i64]], '->', i64, ['fx+', n, 0]]],
                Laws
            )) of
                true ->
                    case al_truthy(xao_st_check_prog(
                        "t9b-f3-alias-unused-bad-vec-reject",
                        "(type (Phantom a) i64)\n(def f ((x (Phantom (i64-vec -1))) (n i64)) -> i64 (fx+ n 0))\n",
                        [
                            [type, [phantom, a], i64],
                            [def, f, [[x, [phantom, ['i64-vec', -1]]], [n, i64]], '->', i64, ['fx+', n, 0]]
                        ],
                        Laws
                    )) of
                        true ->
                            case al_truthy(xao_st_check_prog(
                                "t9b-f3-alias-union-subst-reject",
                                "(type (Opt a) (or a nil))\n(def f ((x (Opt nil)) (n i64)) -> i64 (fx+ n 0))\n",
                                [[type, [opt, a], ['or', a, nil]], [def, f, [[x, [opt, nil]], [n, i64]], '->', i64, ['fx+', n, 0]]],
                                Laws
                            )) of
                                true ->
                                    xao_st_check_prog(
                                        "t9b-f3-alias-union-uniq-reject",
                                        "(type (U a) (or a str))\n(def f ((x (U (!vec i64))) (n i64)) -> i64 (fx+ n 0))\n",
                                        [
                                            [type, [u, a], ['or', a, str]],
                                            [def, f, [[x, [u, ['!vec', i64]]], [n, i64]], '->', i64, ['fx+', n, 0]]
                                        ],
                                        Laws
                                    );
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    F4Ok = xao_st_t9b_f4_imported_types(Laws, TmpDir, Certs),
    F5Ok = case al_truthy(xao_st_check_prog(
        "t9b-f5-float-len-no-split",
        "(def f ((x i64)) -> (i64-vec 4.0) (fx+ x 0))\n",
        [[def, f, [[x, i64]], '->', ['i64-vec', ['%f64', "4.0"]], ['fx+', x, 0]]],
        Laws
    )) of
        true ->
            xao_st_check_prog(
                "t9b-f5-float-ref-no-split",
                "(def f ((x i64)) -> (i64 4.0) (fx+ x 0))\n",
                [[def, f, [[x, i64]], '->', [i64, ['%f64', "4.0"]], ['fx+', x, 0]]],
                Laws
            );
        false -> nil
    end,
    F6Ok = xao_st_check_prog(
        "t9b-f6-nested-alias-cycle-restore",
        "(type (Box a) (list a))\n(struct Grid (rows (Box (Box i64))))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
        [
            [type, [box, a], [list, a]],
            [struct, grid, [rows, [box, [box, i64]]]],
            [def, f, [[n, i64]], '->', i64, n]
        ],
        Laws
    ),
    F7Ok = case al_truthy(xao_st_check_prog(
        "t9b-f7-legacy-nil-field-ok",
        "(data Choice (One (x nil)) (Two))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
        [[data, choice, [one, [x, nil]], [two]], [def, f, [[n, i64]], '->', i64, n]],
        Laws
    )) of
        true ->
            case al_truthy(xao_st_check_prog(
                "t9b-f7-unique-struct-field-reject",
                "(struct S (v (!vec i64)))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
                [[struct, s, [v, ['!vec', i64]]], [def, f, [[n, i64]], '->', i64, ['fx+', n, 0]]],
                Laws
            )) of
                true ->
                    case al_truthy(xao_st_check_prog(
                        "t9b-f7-dup-decl-reject",
                        "(struct S (x i64))\n(struct S (y str))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
                        [[struct, s, [x, i64]], [struct, s, [y, str]], [def, f, [[n, i64]], '->', i64, ['fx+', n, 0]]],
                        Laws
                    )) of
                        true ->
                            case al_truthy(xao_st_check_prog(
                                "t9b-f7-dup-field-reject",
                                "(struct S (x i64) (x str))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
                                [[struct, s, [x, i64], [x, str]], [def, f, [[n, i64]], '->', i64, ['fx+', n, 0]]],
                                Laws
                            )) of
                                true ->
                                    xao_st_check_prog(
                                        "t9b-f7-dup-variant-reject",
                                        "(data D (A) (A))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
                                        [[data, d, [a], [a]], [def, f, [[n, i64]], '->', i64, ['fx+', n, 0]]],
                                        Laws
                                    );
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    F8Ok = xao_st_check_prog(
        "t9b-f8-user-fn-i64-vec-ret-split",
        "(def i64-vec ((k i64)) -> bool nil)\n(def f ((x any) (n i64)) -> (list (or (i64-vec 4) (futurep x))) (list (fx+ n 0)))\n",
        [
            [def, 'i64-vec', [[k, i64]], '->', bool, nil],
            [def, f, [[x, any], [n, i64]], '->', [list, ['or', ['i64-vec', 4], [futurep, x]]], [list, n]]
        ],
        Laws
    ),
    R6 = xao_st_report(
        "t9b-adversarial-regressions-f1-f8",
        case al_truthy(F1Ok) of
            true ->
                case al_truthy(F2Ok) of
                    true ->
                        case al_truthy(F3Ok) of
                            true ->
                                case al_truthy(F4Ok) of
                                    true ->
                                        case al_truthy(F5Ok) of
                                            true ->
                                                case al_truthy(F6Ok) of
                                                    true ->
                                                        case al_truthy(F7Ok) of true -> F8Ok; false -> nil end;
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
        case (al_truthy(F1Ok) andalso
            al_truthy(F2Ok) andalso
            al_truthy(F3Ok) andalso
            al_truthy(F4Ok) andalso
            al_truthy(F5Ok) andalso
            al_truthy(F6Ok) andalso
            al_truthy(F7Ok) andalso
            al_truthy(F8Ok)) of
            true -> "all 8 adversarial review findings (F1..F8) verified including live Lean 4 kernel check";
            false -> ("f1=" ++ al_str(F1Ok) ++ " f2=" ++ al_str(F2Ok) ++ " f3=" ++ al_str(F3Ok) ++ " f4=" ++ al_str(F4Ok) ++ " f5=" ++ al_str(F5Ok) ++ " f6=" ++ al_str(F6Ok) ++ " f7=" ++ al_str(F7Ok) ++ " f8=" ++ al_str(F8Ok))
        end
    ),
    R6.

%% t9b F4: imported parameterized types enforce arity and effect-slot checks, for an in-file module and
%% for external module files.
% !caps: (!io !fs !exec !try)
xao_st_t9b_f4_imported_types(Laws, TmpDir, Certs) ->
    F4ModPath = xao_path_join(TmpDir, "t9b_extmod.aln"),
    _WF4 = write_file(
        F4ModPath,
        ("(export Box Router)\n" ++ "(struct (Box a) (v a))\n" ++ "(struct (Router !e) (h (fn (i64) i64 !e)))\n" ++ "(struct (Priv a) (p a))\n")
    ),
    F4ExtBadP = xao_parse_program(("(import t9b_extmod)\n" ++ "(def bad-arity ((x (t9b_extmod/Box i64 str)) (n i64)) -> i64 (fx+ n 0))\n" ++ "(def bad-eff ((r (t9b_extmod/Router i64)) (n i64)) -> i64 (fx+ n 0))\n" ++ "(def bad-priv ((p (t9b_extmod/Priv i64)) (n i64)) -> i64 (fx+ n 0))\n" ++ "(def good-use ((x (t9b_extmod/Box i64)) (r (Router !io)) (n i64)) -> i64 !io (fx+ n 0))\n")),
    F4ExtOk = case al_truthy(al_car(F4ExtBadP)) of
        true ->
            begin
                {values, Of, Sv, _Cr} = xao_optimize_program_guarded(al_cdr(F4ExtBadP), Laws, 4, 250, nil, TmpDir),
                ((al_at(Sv, 1) =:= 1) andalso
                    (Of =:= [
                        [import, t9b_extmod],
                        [def, 'bad-arity', [[x, ['t9b_extmod/box', i64, str]], [n, i64]], '->', i64, ['fx+', n, 0]],
                        [def, 'bad-eff', [[r, ['t9b_extmod/router', i64]], [n, i64]], '->', i64, ['fx+', n, 0]],
                        [def, 'bad-priv', [[p, ['t9b_extmod/priv', i64]], [n, i64]], '->', i64, ['fx+', n, 0]],
                        [
                            def,
                            'good-use',
                            [[x, ['t9b_extmod/box', i64]], [r, [router, '!io']], [n, i64]],
                            '->',
                            i64,
                            '!io',
                            n
                        ]
                    ]))
            end;
        false -> nil
    end,
    F4WrapPath = xao_path_join(TmpDir, "t9b_wrapmod.aln"),
    _WF4w = write_file(
        F4WrapPath,
        ("(module t9b_wrapmod\n" ++ "  (export SupNotice SupCtl WrapBox)\n" ++ "  (type PrivId sym)\n" ++ "  (type SupNotice (list (or sym PrivId)))\n" ++ "  (type SupCtl (or sym (pid SupNotice)))\n" ++ "  (struct (WrapBox a) (v a)))\n")
    ),
    F4WrapP = xao_parse_program(("(module client_mod\n" ++ "  (import t9b_wrapmod :as sup)\n" ++ "  (type WsSupCmd sup/SupCtl)\n" ++ "  (type WsSupNotice sup/SupNotice)\n" ++ "  (struct WsServer (sup (pid WsSupCmd)))\n" ++ "  (def- step ((t-idx i64) (w !i64-vec)) -> i64-vec (progn (fx* t-idx 4) w))\n" ++ "  (def bad-arity ((x (sup/WrapBox i64 str)) (n i64)) -> i64 (fx+ n 0))\n" ++ "  (def bad-priv ((x sup/PrivId) (n i64)) -> i64 (fx+ n 0)))\n")),
    F4WrapOk = case al_truthy(al_car(F4WrapP)) of
        true ->
            begin
                {values, Of_1, Sv_1, _Cr_1} = xao_optimize_program_guarded(al_cdr(F4WrapP), Laws, 4, 250, nil, TmpDir),
                ((al_at(Sv_1, 1) =:= 1) andalso
                    (Of_1 =:= [
                        [
                            module,
                            client_mod,
                            [import, t9b_wrapmod, ':as', sup],
                            [type, wssupcmd, 'sup/supctl'],
                            [type, wssupnotice, 'sup/supnotice'],
                            [struct, wsserver, [sup, [pid, wssupcmd]]],
                            ['def-', step, [['t-idx', i64], [w, '!i64-vec']], '->', 'i64-vec', [progn, [fxshl, 't-idx', 2], w]],
                            [def, 'bad-arity', [[x, ['sup/wrapbox', i64, str]], [n, i64]], '->', i64, ['fx+', n, 0]],
                            [def, 'bad-priv', [[x, 'sup/privid'], [n, i64]], '->', i64, ['fx+', n, 0]]
                        ]
                    ]))
            end;
        false -> nil
    end,
    F4Ok = case al_truthy(F4ExtOk) of
        true ->
            case al_truthy(F4WrapOk) of
                true ->
                    case al_truthy(xao_st_check_prog(
                        "t9b-f4-infile-mod-arity-reject",
                        "(module M (export Box) (struct (Box a) (v a)))\n(import M)\n(def bad ((x (M/Box i64 str)) (n i64)) -> i64 (fx+ n 0))\n(def ok ((x (M/Box i64)) (n i64)) -> i64 (fx+ n 0))\n",
                        [
                            [module, m, [export, box], [struct, [box, a], [v, a]]],
                            [import, m],
                            [def, bad, [[x, ['m/box', i64, str]], [n, i64]], '->', i64, ['fx+', n, 0]],
                            [def, ok, [[x, ['m/box', i64]], [n, i64]], '->', i64, n]
                        ],
                        Laws
                    )) of
                        true ->
                            xao_st_check_prog(
                                "t9b-f4-unknown-qual-reject",
                                "(def bad ((x (Unknown/Box i64)) (n i64)) -> i64 (fx+ n 0))\n",
                                [[def, bad, [[x, ['unknown/box', i64]], [n, i64]], '->', i64, ['fx+', n, 0]]],
                                Laws
                            );
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    F4Ok.

%% Self-test Wave-T9C trait support: constrained generic `(tyvar TraitName)` headers, verbatim `(trait ...)` and impl
%% wrapper preservation, impl member optimization, fail-closed malformed constraints, and sequential/parallel parity.
% !caps: (!io !fs-ro !try)
xao_st_test_t9c(Laws, TmpDir) ->
    EmptySym = al_sym(""),
    R1 = xao_st_t9c_generic_headers(Laws, TmpDir, EmptySym),
    R2 = xao_st_check_prog(
        "t9c-trait-roundtrip",
        ("(trait (Ord a) (cmp ((x a) (y a)) -> i64 (ensures (fx>= 1 0))) (eqv ((x a) (y a)) -> bool))\n" ++ "(def plain ((n i64)) -> i64 (fx+ n 0))\n"),
        [
            [
                trait,
                [ord, a],
                [cmp, [[x, a], [y, a]], '->', i64, [ensures, ['fx>=', 1, 0]]],
                [eqv, [[x, a], [y, a]], '->', bool]
            ],
            [def, plain, [[n, i64]], '->', i64, n]
        ],
        Laws
    ),
    R3 = xao_st_check_prog(
        "t9c-impl-members-optimized",
        ("(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (+ x 0))" ++ " (def eqv ((x i64) (y i64)) -> bool (fx= (fx+ x 0) y)))\n"),
        [
            [
                impl,
                [ord, i64],
                [def, cmp, [[x, i64], [y, i64]], '->', i64, x],
                [def, eqv, [[x, i64], [y, i64]], '->', bool, ['fx=', x, y]]
            ]
        ],
        Laws
    ),
    R4 = xao_st_check_prog(
        "t9c-impl-malformed-passthrough",
        ("(impl (Ord) (def c1 ((x i64)) -> i64 (fx+ x 0)))\n" ++ "(impl (i64 i64) (def c2 ((x i64)) -> i64 (fx+ x 0)))\n" ++ "(impl (Ord i64 Extra) (def c3 ((x i64)) -> i64 (fx+ x 0)))\n" ++ "(impl (Ord i64) \"doc\" (def c4 ((x i64)) -> i64 (fx+ x 0)))\n"),
        [
            [impl, [ord], [def, c1, [[x, i64]], '->', i64, ['fx+', x, 0]]],
            [impl, [i64, i64], [def, c2, [[x, i64]], '->', i64, ['fx+', x, 0]]],
            [impl, [ord, i64, extra], [def, c3, [[x, i64]], '->', i64, x]],
            [impl, [ord, i64], "doc", [def, c4, [[x, i64]], '->', i64, x]]
        ],
        Laws
    ),
    R5 = xao_st_check_prog(
        "t9c-constrained-generic-body-optimized",
        "(def (max-of (a Ord) (b Show) !e) ((x a) (y a) (n i64)) -> a (progn (fx* n 8) x))\n",
        [
            [
                def,
                ['max-of', [a, ord], [b, show], '!e'],
                [[x, a], [y, a], [n, i64]],
                '->',
                a,
                [progn, [fxshl, n, 3], x]
            ]
        ],
        Laws
    ),
    R6 = xao_st_check_prog(
        "t9c-malformed-constraint-kept",
        ("(def (bad-ty (a i64)) ((n i64)) -> i64 (fx+ n 0))\n" ++ "(def (bad-dup-tr (a Ord Ord)) ((n i64)) -> i64 (fx+ n 0))\n" ++ "(def (bad-dup (a Ord) (a Show)) ((n i64)) -> i64 (fx+ n 0))\n"),
        [
            [def, ['bad-ty', [a, i64]], [[n, i64]], '->', i64, ['fx+', n, 0]],
            [def, ['bad-dup-tr', [a, ord, ord]], [[n, i64]], '->', i64, ['fx+', n, 0]],
            [def, ['bad-dup', [a, ord], [a, show]], [[n, i64]], '->', i64, ['fx+', n, 0]]
        ],
        Laws
    ),
    R6b = xao_st_check_prog(
        "w10-t9c-multi-constraint-shadow-and-opt",
        ("(trait (Eq a) (same ((x a) (y a)) -> bool))\n" ++ "(trait (Ord a) (cmp ((x a) (y a)) -> i64))\n" ++ "(impl (Eq i64) (def same ((x i64) (y i64)) -> bool (= x y)))\n" ++ "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (- x y)))\n" ++ "(def (fx+ (a Eq Ord)) ((x a) (y a)) -> i64 (if (same x y) (fx* 50 2) (cmp x y)))\n" ++ "(def caller ((x i64)) -> i64 (fx+ x 0))\n"),
        [
            [trait, [eq, a], [same, [[x, a], [y, a]], '->', bool]],
            [trait, [ord, a], [cmp, [[x, a], [y, a]], '->', i64]],
            [impl, [eq, i64], [def, same, [[x, i64], [y, i64]], '->', bool, ['=', x, y]]],
            [impl, [ord, i64], [def, cmp, [[x, i64], [y, i64]], '->', i64, ['-', x, y]]],
            [def, ['fx+', [a, eq, ord]], [[x, a], [y, a]], '->', i64, ['if', [same, x, y], 100, [cmp, x, y]]],
            [def, caller, [[x, i64]], '->', i64, ['fx+', x, 0]]
        ],
        Laws
    ),
    R7 = xao_st_t9c_macro_guard_impl(Laws, TmpDir),
    R8 = xao_st_t9c_parallel_parity(Laws, TmpDir),
    case al_truthy(R1) of
        true ->
            case al_truthy(R2) of
                true ->
                    case al_truthy(R3) of
                        true ->
                            case al_truthy(R4) of
                                true ->
                                    case al_truthy(R5) of
                                        true ->
                                            case al_truthy(R6) of
                                                true ->
                                                    case al_truthy(R6b) of
                                                        true ->
                                                            case al_truthy(R7) of true -> R8; false -> nil end;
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

%% t9c part 1: constrained generic headers, accepted shapes, binder extraction and every malformed
%% constraint class.
% !caps: (!io !fs-ro !try)
xao_st_t9c_generic_headers(Laws, TmpDir, EmptySym) ->
    HdrOk = case al_truthy(xao_fn_hdr_valid_p(['max-of', [a, ord]])) of
        true ->
            case (xao_fn_hdr_name(['max-of', [a, ord], [b, show], '!e']) =:= 'max-of') of
                true ->
                    case (xao_fn_hdr_tparams(['max-of', [a, ord], [b, show], '!e']) =:= [a, b]) of
                        true ->
                            case (xao_fn_hdr_eparams(['max-of', [a, ord], [b, show], '!e']) =:= ['!e']) of
                                true ->
                                    case maps:is_key("a", xao_tparams_set(xao_fn_hdr_tparams(['max-of', [a, ord], [b, show], '!e']), #{})) of
                                        true ->
                                            case maps:is_key("b", xao_tparams_set(xao_fn_hdr_tparams(['max-of', [a, ord], [b, show], '!e']), #{})) of
                                                true ->
                                                    case al_truthy(xao_fn_hdr_valid_p([mix, a, [b, ord], '!e'])) of
                                                        true ->
                                                            case (xao_fn_hdr_tparams([mix, a, [b, ord], '!e']) =:= [a, b]) of
                                                                true ->
                                                                    case (xao_fn_hdr_eparams([mix, a, [b, ord], '!e']) =:= ['!e']) of
                                                                        true ->
                                                                            case al_truthy(xao_fn_hdr_valid_p([rel, [a, eq, ord]])) of
                                                                                true ->
                                                                                    ((xao_fn_hdr_name([rel, [a, eq, ord], '!e']) =:= rel) andalso
                                                                                        (xao_fn_hdr_tparams([rel, [a, eq, ord], '!e']) =:= [a]) andalso
                                                                                        (xao_fn_hdr_eparams([rel, [a, eq, ord], '!e']) =:= ['!e']) andalso
                                                                                        al_null(xao_fn_hdr_valid_p([f, [a, ord, ord]])) andalso
                                                                                        al_null(xao_fn_hdr_valid_p([f, [a, ord, i64]])) andalso
                                                                                        al_null(xao_fn_hdr_valid_p([f, [a, ord, 7]])) andalso
                                                                                        al_null(xao_fn_hdr_valid_p([f, [a, i64]])) andalso
                                                                                        al_null(xao_fn_hdr_valid_p([f, [a, str]])) andalso
                                                                                        al_null(xao_fn_hdr_valid_p([f, [a, bool]])) andalso
                                                                                        al_null(xao_fn_hdr_valid_p([f, [a, vec]])) andalso
                                                                                        al_null(xao_fn_hdr_valid_p([f, [a, map]])) andalso
                                                                                        al_null(xao_fn_hdr_valid_p([f, [a, fn]])) andalso
                                                                                        al_null(xao_fn_hdr_valid_p([f, [a, type]])) andalso
                                                                                        al_null(xao_fn_hdr_valid_p([f, [a]])) andalso
                                                                                        al_null(xao_fn_hdr_valid_p([f, nil])) andalso
                                                                                        al_null(xao_fn_hdr_valid_p([f, [a, "Ord"]])) andalso
                                                                                        al_null(xao_fn_hdr_valid_p([f, [a, 7]])) andalso
                                                                                        al_null(xao_fn_hdr_valid_p([f, [[a], ord]])) andalso
                                                                                        al_null(xao_fn_hdr_valid_p([f, ['!e', ord]])) andalso
                                                                                        al_null(xao_fn_hdr_valid_p([f, [a, '!e']])) andalso
                                                                                        al_null(xao_fn_hdr_valid_p([f, [true, ord]])) andalso
                                                                                        al_null(xao_fn_hdr_valid_p([f, [i64, ord]])) andalso
                                                                                        al_null(xao_fn_hdr_valid_p([f, [al_sym("a/b"), ord]])) andalso
                                                                                        al_null(xao_fn_hdr_valid_p([f, [a, al_sym("m/Ord")]])) andalso
                                                                                        al_null(xao_fn_hdr_valid_p([f, [EmptySym, ord]])) andalso
                                                                                        al_null(xao_fn_hdr_valid_p([f, [a, EmptySym]])) andalso
                                                                                        al_null(xao_fn_hdr_valid_p([f, [a, ord], [a, show]])) andalso
                                                                                        al_null(xao_fn_hdr_valid_p([f, [a, ord], a])));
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
    R1 = xao_st_report(
        "t9c-constrained-generic-headers",
        HdrOk,
        "(tyvar TraitName) binders accepted and typed as value type params; builtin trait names, wrong arity, non-symbols, ! binders, '/' names and duplicates rejected"
    ),
    R1.

%% t9c part 7: impl members count as defuns and a trait/impl file never falls back to strict macro-guard
%% mode; the member calling a known macro is restored verbatim.
% !caps: (!io !fs-ro !try)
xao_st_t9c_macro_guard_impl(Laws, TmpDir) ->
    MgSrc = ("(defmacro twice (e) (list 'fx+ e e))\n" ++ "(trait (Ord a) (cmp ((x a) (y a)) -> i64))\n" ++ "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (twice (fx+ x 0)))" ++ " (def eqv ((x i64) (y i64)) -> bool (fx= (fx+ x 0) y)))\n" ++ "(def plain ((n i64)) -> i64 (fx+ n 0))\n"),
    MgP = xao_parse_program(MgSrc),
    MgOk = case al_truthy(al_car(MgP)) of
        true ->
            begin
                {values, MgOf, MgSv, _MgCr} = xao_optimize_program_guarded(al_cdr(MgP), Laws, 4, 250, nil, TmpDir),
                ((MgOf =:= [
                        [defmacro, twice, [e], [list, [quote, 'fx+'], e, e]],
                        [trait, [ord, a], [cmp, [[x, a], [y, a]], '->', i64]],
                        [
                            impl,
                            [ord, i64],
                            [def, cmp, [[x, i64], [y, i64]], '->', i64, [twice, ['fx+', x, 0]]],
                            [def, eqv, [[x, i64], [y, i64]], '->', bool, ['fx=', x, y]]
                        ],
                        [def, plain, [[n, i64]], '->', i64, n]
                    ]) andalso
                    (al_at(MgSv, 0) =:= 3) andalso
                    (al_at(MgSv, 1) =:= 2))
            end;
        false -> nil
    end,
    R7 = xao_st_report(
        "t9c-macro-guard-impl-member",
        MgOk,
        "trait/impl keep the file out of strict mode; the macro-calling impl member is restored verbatim, defuns=3 rewritten=2"
    ),
    R7.

%% t9c part 8: sequential and pmap-vec parallel paths agree exactly on a trait/impl/constrained-generic
%% program.
% !caps: (!io !fs-ro !try)
xao_st_t9c_parallel_parity(Laws, TmpDir) ->
    ParSrc = ("(trait (Ord a) (cmp ((x a) (y a)) -> i64) (eqv ((x a) (y a)) -> bool))\n" ++ "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (fx- (fx+ x y) y))" ++ " (def eqv ((x i64) (y i64)) -> bool (fx= (fx+ x 0) y)))\n" ++ "(impl (Ord str) (def cmp ((x str) (y str)) -> i64 (fx+ 1 2)))\n" ++ "(def (max-of (a Ord) (b Show) !e) ((x a) (y a) (n i64)) -> a (progn (fx* n 8) x))\n" ++ "(def q0 ((x i64)) -> i64 (fx+ x 0))\n" ++ "(def q1 ((x i64)) -> i64 (fx* x 8))\n" ++ "(def q2 ((x i64)) -> i64 (fx- x x))\n" ++ "(def q3 ((a i64) (b i64) (c i64)) -> i64 (+ (* a b) (* a c)))\n" ++ "(def q4 ((x i64)) -> i64 (fx+ (fx* 3 4) (fx- 10 5)))\n" ++ "(def q5 ((x i64)) -> i64 (if t (fx+ x 0) 9))\n"),
    ParP = xao_parse_lisp(ParSrc),
    ParOk = case al_truthy(al_car(ParP)) of
        true ->
            begin
                Pf = al_cdr(ParP),
                Imp = xao_find_impure_defuns(Pf),
                Sh = xao_collect_top_shadow(Pf, #{}),
                Bmap = xao_builtin_law_names_map(),
                {values, ParOf, ParSv, ParCr} = xao_optimize_program_cert(Pf, Laws, 4, 250),
                {values, SeqOf, SeqCnt, SeqCr} = xao_opt_program_seq_loop(Pf, Laws, 4, 250, Imp, Sh, true, Bmap, nil, nil, nil, 0, 0, 0),
                {values, NcOf, _NcD, NcRc, NcVc, NcOn, NcNn} = xao_optimize_program(Pf, Laws, 4, 250),
                LeanPar = xao_emit_lean_proof_text(ParCr, Laws),
                LeanSeq = xao_emit_lean_proof_text(SeqCr, Laws),
                case (ParOf =:= SeqOf) of
                    true ->
                        case (al_at(ParSv, 0) =:= al_at(SeqCnt, 0)) of
                            true ->
                                case (al_at(ParSv, 1) =:= al_at(SeqCnt, 1)) of
                                    true ->
                                        case (al_at(ParSv, 2) =:= al_at(SeqCnt, 2)) of
                                            true ->
                                                case (LeanPar =:= LeanSeq) of
                                                    true ->
                                                        case (al_at(ParSv, 0) =:= 10) of
                                                            true ->
                                                                case (al_at(ParSv, 1) =:= 9) of
                                                                    true ->
                                                                        case (al_at(ParSv, 2) =:= 9) of
                                                                            true ->
                                                                                case al_truthy(xao_str_contains_p(LeanPar, "theorem opt_cmp_sound ")) of
                                                                                    true ->
                                                                                        case al_truthy(xao_str_contains_p(LeanPar, "theorem opt_cmp_sound_1 ")) of
                                                                                            true ->
                                                                                                case al_truthy(xao_str_contains_p(LeanPar, "theorem opt_eqv_sound ")) of
                                                                                                    true ->
                                                                                                        ((al_nth(0, ParOf) =:= al_nth(0, Pf)) andalso
                                                                                                            (NcRc =:= 10) andalso
                                                                                                            (NcVc =:= 10) andalso
                                                                                                            (NcNn < NcOn) andalso
                                                                                                            (al_nth(3, NcOf) =:= [
                                                                                                                def,
                                                                                                                ['max-of', [a, ord], [b, show], '!e'],
                                                                                                                [[x, a], [y, a], [n, i64]],
                                                                                                                '->',
                                                                                                                a,
                                                                                                                [progn, [fxshl, n, 3], x]
                                                                                                            ]));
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
                end
            end;
        false -> nil
    end,
    R8 = xao_st_report(
        "t9c-trait-impl-parallel-parity",
        ParOk,
        "10 top-forms (trait + 2 impls + constrained generic) pmap-vec AST, count & Lean4 cert exact parity, defuns=10 certified=9 uncertified-rewritten=10"
    ),
    R8.

%% Self-test Wave-T11 semantics: an exact `int` (alias `integer`) and the numeric union `num` (alias `number`) never
%% receive a fixnum-only rewrite, every i64/fixnum rewrite still fires, the i64-only root exception and generic fold
%% fail closed on an `int` return, and Traits v2 supertraits, default methods and parameterized impls survive,
%% shadow their method names, and optimize with sequential == pmap-vec parity.  The five parts run in sequence and
%% every part is evaluated before their results are combined, so each reports whether or not an earlier one failed.
% !caps: (!io !fs-ro !try)
xao_st_test_t11(Laws, TmpDir) ->
    P1 = xao_st_test_t11_types(Laws),
    P2 = xao_st_test_t11_laws(Laws),
    P3 = xao_st_test_t11_taint(Laws),
    P4 = xao_st_test_t11_decl_taint(Laws),
    P5 = xao_st_test_t11_traits(Laws, TmpDir),
    case al_truthy(P1) of
        true ->
            case al_truthy(P2) of
                true ->
                    case al_truthy(P3) of
                        true ->
                            case al_truthy(P4) of true -> P5; false -> nil end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Wave-T11 part 1: int/num are primitive type names of their own, only i64/fixnum carries a fix61 fact, and the
%% parameter-kind split, the zero-trust root-step verifier and the Lean certificate binders all agree on that.
% !caps: (!io !fs-ro !try)
xao_st_test_t11_types(Laws) ->
    Lm = xao_build_law_map(Laws),
    IvFix = al_put(#{}, x, fix),
    IvInt = al_put(#{}, x, 'exact-int'),
    IvNum = al_put(#{}, x, num),
    PredOk = case al_truthy(xao_i64_type_p(i64)) of
        true ->
            case al_truthy(xao_i64_type_p(fixnum)) of
                true ->
                    case al_null(xao_i64_type_p(int)) of
                        true ->
                            case al_null(xao_i64_type_p(integer)) of
                                true ->
                                    case al_null(xao_i64_type_p(num)) of
                                        true ->
                                            case al_null(xao_i64_type_p(number)) of
                                                true ->
                                                    case al_truthy(xao_exact_int_type_p(int)) of
                                                        true ->
                                                            case al_truthy(xao_exact_int_type_p(integer)) of
                                                                true ->
                                                                    case al_truthy(xao_num_type_p(num)) of
                                                                        true ->
                                                                            case al_truthy(xao_num_type_p(number)) of
                                                                                true ->
                                                                                    case al_truthy(xao_int_type_p(int)) of
                                                                                        true ->
                                                                                            case al_truthy(xao_int_type_p(i64)) of
                                                                                                true ->
                                                                                                    case al_null(xao_int_type_p(num)) of
                                                                                                        true ->
                                                                                                            case al_truthy(xao_known_field_type_p(num)) of
                                                                                                                true ->
                                                                                                                    case al_truthy(xao_known_field_type_p(number)) of
                                                                                                                        true ->
                                                                                                                            case al_truthy(xao_known_field_type_p(int)) of
                                                                                                                                true ->
                                                                                                                                    case al_truthy(xao_known_field_type_p(integer)) of
                                                                                                                                        true ->
                                                                                                                                            (al_null(xao_reserved_type_alias_name_p("num")) andalso
                                                                                                                                                al_null(xao_reserved_type_alias_name_p("number")) andalso
                                                                                                                                                (xao_declared_type_kind(int) =:= 'exact-int') andalso
                                                                                                                                                (xao_declared_type_kind(number) =:= num) andalso
                                                                                                                                                al_null(xao_declared_type_kind(i64)) andalso
                                                                                                                                                (xao_def_root_class(nil, ['->', i64], [x]) =:= i64) andalso
                                                                                                                                                (xao_def_root_class(nil, ['->', fixnum], [x]) =:= i64) andalso
                                                                                                                                                al_null(xao_def_root_class(nil, ['->', int], [x])) andalso
                                                                                                                                                al_null(xao_def_root_class(nil, ['->', integer], [x])) andalso
                                                                                                                                                al_null(xao_def_root_class(nil, ['->', num], [x])));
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
    end,
    R1 = xao_st_report(
        "t11-int-num-type-predicates",
        PredOk,
        "int/integer and num/number are primitive types distinct from i64/fixnum, reserve no user type name, and only an i64/fixnum return keeps the root exception"
    ),
    R1b = xao_st_check_prog(
        "t11-user-num-type-still-optimizes",
        ("(struct Num (val i64) (end i64))\n" ++ "(type num2 i64)\n" ++ "(def nf ((x i64)) -> i64 (fx* x 8))\n" ++ "(def ng ((x num2)) -> num2 (fx* x 8))\n"),
        [
            [struct, num, [val, i64], ['end', i64]],
            [type, num2, i64],
            [def, nf, [[x, i64]], '->', i64, [fxshl, x, 3]],
            [def, ng, [[x, num2]], '->', num2, ['fx*', x, 8]]
        ],
        Laws
    ),
    KindsOk = begin
        {values, _Psh, Piv} = xao_split_param_info([[x, i64], [n, int], [m, integer], [y, num], [z, number]], #{}, #{}, nil),
        case (al_map_get_or(Piv, x, nil) =:= fix) of
            true ->
                case (al_map_get_or(Piv, n, nil) =:= 'exact-int') of
                    true ->
                        case (al_map_get_or(Piv, m, nil) =:= 'exact-int') of
                            true ->
                                case (al_map_get_or(Piv, y, nil) =:= num) of
                                    true ->
                                        case (al_map_get_or(Piv, z, nil) =:= num) of
                                            true ->
                                                case al_truthy(xao_var_is_fix_p(x, Piv)) of
                                                    true ->
                                                        case al_null(xao_var_is_fix_p(n, Piv)) of
                                                            true ->
                                                                case al_null(xao_var_is_fix_p(y, Piv)) of
                                                                    true ->
                                                                        case al_truthy(xao_var_is_int_p(n, Piv)) of
                                                                            true ->
                                                                                case al_null(xao_var_is_int_p(y, Piv)) of
                                                                                    true ->
                                                                                        case al_truthy(xao_var_is_nonfix_typed_p(n, Piv)) of
                                                                                            true ->
                                                                                                case al_truthy(xao_var_is_nonfix_typed_p(y, Piv)) of
                                                                                                    true ->
                                                                                                        case al_null(xao_var_is_nonfix_typed_p(x, Piv)) of
                                                                                                            true ->
                                                                                                                case al_truthy(xao_total_int_p(n, #{}, Piv)) of
                                                                                                                    true ->
                                                                                                                        case al_null(xao_total_fix_p(n, #{}, Piv)) of
                                                                                                                            true ->
                                                                                                                                case al_null(xao_total_int_p(y, #{}, Piv)) of
                                                                                                                                    true ->
                                                                                                                                        case al_truthy(xao_expr_has_nonfix_typed_p(['fx+', ['fx*', n, 2], 1], Piv)) of
                                                                                                                                            true ->
                                                                                                                                                case al_truthy(xao_expr_has_nonfix_typed_p([list, [vec, y]], Piv)) of
                                                                                                                                                    true ->
                                                                                                                                                        al_null(xao_expr_has_nonfix_typed_p(['fx+', ['fx*', x, 2], 1], Piv));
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
        end
    end,
    R2 = xao_st_report(
        "t11-int-num-param-kinds",
        KindsOk,
        "int/num parameters carry no fix61 fact, int stays a total exact integer, and the nested-operand scan finds both"
    ),
    VerOk = case al_truthy(xao_verify_root_step(['fx+', x, 0], x, 'fxadd-zero-r', fwd, Lm, nil, #{}, IvFix)) of
        true ->
            case al_null(xao_verify_root_step(['fx+', x, 0], x, 'fxadd-zero-r', fwd, Lm, nil, #{}, IvInt)) of
                true ->
                    case al_null(xao_verify_root_step(['fx+', x, 0], x, 'fxadd-zero-r', fwd, Lm, nil, #{}, IvNum)) of
                        true ->
                            case al_truthy(xao_verify_root_step(['fx*', x, 2], [fxshl, x, 1], 'fxmul-2-r', fwd, Lm, nil, #{}, IvFix)) of
                                true ->
                                    (al_null(xao_verify_root_step(['fx*', x, 2], [fxshl, x, 1], 'fxmul-2-r', fwd, Lm, nil, #{}, IvInt)) andalso
                                        al_null(xao_verify_root_step(['fx*', x, 2], [fxshl, x, 1], 'fxmul-2-r', fwd, Lm, nil, #{}, IvNum)) andalso
                                        al_null(xao_verify_root_step([fxand, x, 0], 0, 'fxand-zero-r', fwd, Lm, nil, #{}, IvInt)));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    R3 = xao_st_report(
        "t11-verifier-rejects-fixnum-step-on-int-num",
        VerOk,
        "the zero-trust step verifier accepts fx laws on a fixnum and rejects the same steps on int and num"
    ),
    CertOk = begin
        {values, Cok, Cbinders, _Cvmap, Cpmap} = xao_build_param_cert_envs([[x, i64], [n, int], [y, num]], nil, #{}, nil, #{}, #{}),
        case al_truthy(Cok) of
            true ->
                ((Cbinders =:= ["(p_x : BitVec 61)", "(p_n : Int)", "(p_y : OptVal)"]) andalso
                    (al_map_get_or(Cpmap, x, nil) =:= tfix) andalso
                    (al_map_get_or(Cpmap, n, nil) =:= tint) andalso
                    (al_map_get_or(Cpmap, y, nil) =:= total));
            false -> nil
        end
    end,
    R4 = xao_st_report(
        "t11-lean-cert-int-is-not-bitvec61",
        CertOk,
        "an int parameter is modelled as a mathematical Int and a num parameter as an opaque total OptVal, never as BitVec 61"
    ),
    case al_truthy(R1) of
        true ->
            case al_truthy(R1b) of
                true ->
                    case al_truthy(R2) of
                        true ->
                            case al_truthy(R3) of true -> R4; false -> nil end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Wave-T11 part 2: whole-program behaviour, where every fixnum-only law fails closed on int/integer and on
%% num/number, i64 and fixnum keep every rewrite, exact ring laws still fire, and no binder launders the taint.
% !caps: (!io !fs-ro !try)
xao_st_test_t11_laws(Laws) ->
    R5 = xao_st_check_prog(
        "t11-int-fixnum-laws-fail-closed",
        ("(def f1 ((x int)) -> int (fx+ x 0))\n" ++ "(def f2 ((x int)) -> int (fx* x 8))\n" ++ "(def f3 ((x int) (y int)) -> int (fx- (fx+ x y) y))\n" ++ "(def f4 ((x int)) -> int (fxand x 0))\n" ++ "(def f5 ((x integer)) -> integer (fx+ x 0))\n" ++ "(def f6 ((x int)) -> int (fxshl x 0))\n"),
        [
            [def, f1, [[x, int]], '->', int, ['fx+', x, 0]],
            [def, f2, [[x, int]], '->', int, ['fx*', x, 8]],
            [def, f3, [[x, int], [y, int]], '->', int, ['fx-', ['fx+', x, y], y]],
            [def, f4, [[x, int]], '->', int, [fxand, x, 0]],
            [def, f5, [[x, integer]], '->', integer, ['fx+', x, 0]],
            [def, f6, [[x, int]], '->', int, [fxshl, x, 0]]
        ],
        Laws
    ),
    R6 = xao_st_check_prog(
        "t11-num-arith-laws-fail-closed",
        ("(def g1 ((y num)) -> num (fx+ y 0))\n" ++ "(def g2 ((y num)) -> num (+ y 0))\n" ++ "(def g3 ((y number)) -> number (fx* y 8))\n" ++ "(def g4 ((y num)) (- y y))\n" ++ "(def g5 ((y num)) (* y 0))\n"),
        [
            [def, g1, [[y, num]], '->', num, ['fx+', y, 0]],
            [def, g2, [[y, num]], '->', num, ['+', y, 0]],
            [def, g3, [[y, number]], '->', number, ['fx*', y, 8]],
            [def, g4, [[y, num]], ['-', y, y]],
            [def, g5, [[y, num]], ['*', y, 0]]
        ],
        Laws
    ),
    R7 = xao_st_check_prog(
        "t11-i64-fixnum-laws-still-fire",
        ("(def h1 ((x i64)) -> i64 (fx* x 8))\n" ++ "(def h2 ((x i64) (y i64)) -> i64 (fx- (fx+ x y) y))\n" ++ "(def h3 ((x fixnum)) -> fixnum (fx+ x 0))\n" ++ "(def h4 ((x i64)) -> i64 (fxand x 0))\n"),
        [
            [def, h1, [[x, i64]], '->', i64, [fxshl, x, 3]],
            [def, h2, [[x, i64], [y, i64]], '->', i64, x],
            [def, h3, [[x, fixnum]], '->', fixnum, x],
            [def, h4, [[x, i64]], '->', i64, 0]
        ],
        Laws
    ),
    R8 = xao_st_check_prog(
        "t11-int-exact-ring-law-ok",
        "(def e1 ((a int) (b int) (c int)) (+ (* a b) (* a c)))\n",
        [[def, e1, [[a, int], [b, int], [c, int]], ['*', a, ['+', b, c]]]],
        Laws
    ),
    R9 = xao_st_check_prog(
        "t11-int-root-exception-fails-closed",
        ("(def a1 () -> int (+ 1 2))\n" ++ "(def a2 () -> i64 (+ 1 2))\n" ++ "(def a3 ((x i64)) -> int (car (cons x 0)))\n" ++ "(def a4 ((x i64)) -> i64 (car (cons x 0)))\n"),
        [
            [def, a1, nil, '->', int, ['+', 1, 2]],
            [def, a2, nil, '->', i64, 3],
            [def, a3, [[x, i64]], '->', int, [car, [cons, x, 0]]],
            [def, a4, [[x, i64]], '->', i64, x]
        ],
        Laws
    ),
    R10 = xao_st_check_prog(
        "t11-int-binders-fail-closed",
        ("(def l1 ((x i64)) (let (((y int) (fx+ x 1))) (fx+ y 0)))\n" ++ "(def l2 ((x i64)) (lambda ((y int)) (fx+ y 0)))\n" ++ "(def l3 ((x i64)) (let* (((y num) (fx+ x 1))) (fx* y 2)))\n" ++ "(def l4 ((x i64)) (bind ((y int)) (values (fx+ x 1)) (fx+ y 0)))\n"),
        [
            [def, l1, [[x, i64]], ['let', [[[y, int], ['fx+', x, 1]]], ['fx+', y, 0]]],
            [def, l2, [[x, i64]], [lambda, [[y, int]], ['fx+', y, 0]]],
            [def, l3, [[x, i64]], ['let*', [[[y, num], ['fx+', x, 1]]], ['fx*', y, 2]]],
            [def, l4, [[x, i64]], [bind, [[y, int]], [values, ['fx+', x, 1]], ['fx+', y, 0]]]
        ],
        Laws
    ),
    R10b = xao_st_check_prog(
        "t11-untyped-binder-taint-fails-closed",
        ("(def b1 ((x int)) -> int (let ((y x)) (fx* y 8)))\n" ++ "(def b2 ((x int)) -> int (let ((y (+ x 1))) (fx* y 4)))\n" ++ "(def b3 ((x int)) -> int (let* ((y x) (z y)) (fx* z 8)))\n" ++ "(def b4 ((x int)) -> int (par-let ((y x)) (fx* y 8)))\n" ++ "(def b5 ((x int)) -> int (bind (y) (values x) (fx* y 8)))\n" ++ "(def b6 ((x int)) -> int (bind (y) x (fx* y 8)))\n" ++ "(def b7 ((x int)) -> int (mv-let (y) (values x) (fx* y 8)))\n" ++ "(def b8 ((x int)) -> int (match x (y (fx* y 8))))\n" ++ "(def b9 ((x int)) -> int (let ((y (fx+ x 1))) (fx* y 8)))\n" ++ "(def b10 ((x num)) -> num (let ((y (if t x 1))) (fx* y 8)))\n"),
        [
            [def, b1, [[x, int]], '->', int, ['let', [[y, x]], ['fx*', y, 8]]],
            [def, b2, [[x, int]], '->', int, ['let', [[y, ['+', x, 1]]], ['fx*', y, 4]]],
            [def, b3, [[x, int]], '->', int, ['let*', [[y, x], [z, y]], ['fx*', z, 8]]],
            [def, b4, [[x, int]], '->', int, ['par-let', [[y, x]], ['fx*', y, 8]]],
            [def, b5, [[x, int]], '->', int, [bind, [y], [values, x], ['fx*', y, 8]]],
            [def, b6, [[x, int]], '->', int, [bind, [y], x, ['fx*', y, 8]]],
            [def, b7, [[x, int]], '->', int, ['mv-let', [y], [values, x], ['fx*', y, 8]]],
            [def, b8, [[x, int]], '->', int, [match, x, [y, ['fx*', y, 8]]]],
            [def, b9, [[x, int]], '->', int, ['let', [[y, ['fx+', x, 1]]], ['fx*', y, 8]]],
            [def, b10, [[x, num]], '->', num, ['let', [[y, ['if', true, x, 1]]], ['fx*', y, 8]]]
        ],
        Laws
    ),
    case al_truthy(R5) of
        true ->
            case al_truthy(R6) of
                true ->
                    case al_truthy(R7) of
                        true ->
                            case al_truthy(R8) of
                                true ->
                                    case al_truthy(R9) of
                                        true ->
                                            case al_truthy(R10) of true -> R10b; false -> nil end;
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

%% Wave-T11 part 3: a trusted custom law is never certified sound over exact integers, expression taint kinds
%% propagate exact-int and num correctly, and a container impl optimizes its members like any other impl.
% !caps: (!io !fs-ro !try)
xao_st_test_t11_taint(Laws) ->
    ClParsed = xao_parse_law_forms([[law, 't11-fx-id', [a], ['fx*', a, 1], ['fx+', a, 0]]]),
    ClLaws = case al_truthy(al_car(ClParsed)) of
        true -> xao_append_fast(Laws, al_cdr(ClParsed));
        false -> Laws
    end,
    R10c = case (not al_null(al_car(ClParsed))) of
        true ->
            xao_st_check_prog(
                "t11-custom-law-blocked-on-int-num",
                ("(def d1 ((x int)) -> int (let ((y x)) (fx* y 1)))\n" ++ "(def d2 ((x num)) -> num (let ((y x)) (fx* y 1)))\n" ++ "(def d3 ((x int)) -> int (fx* x 1))\n" ++ "(def d4 ((x num)) -> num (match x (y (fx* y 1))))\n"),
                [
                    [def, d1, [[x, int]], '->', int, ['let', [[y, x]], ['fx*', y, 1]]],
                    [def, d2, [[x, num]], '->', num, ['let', [[y, x]], ['fx*', y, 1]]],
                    [def, d3, [[x, int]], '->', int, ['fx*', x, 1]],
                    [def, d4, [[x, num]], '->', num, [match, x, [y, ['fx*', y, 1]]]]
                ],
                ClLaws
            );
        false -> nil
    end,
    TaintOk = begin
        {values, _Tsh, Tiv} = xao_split_param_info([[x, i64], [n, int], [y, num]], #{}, #{}, nil),
        (al_null(xao_expr_taint_kind(['fx+', x, 1], #{}, Tiv)) andalso
            (xao_expr_taint_kind(n, #{}, Tiv) =:= 'exact-int') andalso
            (xao_expr_taint_kind(['+', n, 1], #{}, Tiv) =:= 'exact-int') andalso
            (xao_expr_taint_kind(['if', true, n, 1], #{}, Tiv) =:= num) andalso
            (xao_expr_taint_kind(y, #{}, Tiv) =:= num) andalso
            (xao_expr_taint_kind(['+', n, y], #{}, Tiv) =:= num) andalso
            (xao_scrutinee_pvar_kind(n, nil, #{}, Tiv) =:= 'exact-int') andalso
            (xao_scrutinee_pvar_kind(y, true, #{}, Tiv) =:= num) andalso
            (xao_scrutinee_pvar_kind([cons, x, 1], true, #{}, Tiv) =:= 'non-int') andalso
            al_null(xao_scrutinee_pvar_kind(x, nil, #{}, Tiv)) andalso
            (al_map_get_or(xao_intvars_bind_pat_vars([p, q], 'exact-int', #{}), p, nil) =:= 'exact-int') andalso
            (al_map_get_or(xao_intvars_bind_pat_vars([p], 'non-int', #{}), p, nil) =:= 'non-int') andalso
            al_null(al_map_get_or(xao_intvars_bind_pat_vars([p], nil, al_put(#{}, p, fix)), p, nil)))
    end,
    R10d = xao_st_report(
        "t11-expr-taint-kinds",
        TaintOk,
        "an int-valued expression taints a binder as exact-int, anything mentioning num as num, and pattern binders inherit that kind"
    ),
    R10e = xao_st_check_prog(
        "t11-container-impl-members-optimized",
        ("(trait (Ord a) (cmp ((x a) (y a)) -> i64))\n" ++ "(impl (Ord (list i64)) (def cmp ((x i64) (y i64)) -> i64 (fx+ x 0))" ++ " (def len ((x i64)) -> str \"s\"))\n" ++ "(def user ((ys (list i64))) (if t (len ys) 1))\n"),
        [
            [trait, [ord, a], [cmp, [[x, a], [y, a]], '->', i64]],
            [
                impl,
                [ord, [list, i64]],
                [def, cmp, [[x, i64], [y, i64]], '->', i64, x],
                [def, len, [[x, i64]], '->', str, "s"]
            ],
            [def, user, [[ys, [list, i64]]], ['if', true, [len, ys], 1]]
        ],
        Laws
    ),
    case al_truthy(R10c) of
        true ->
            case al_truthy(R10d) of true -> R10e; false -> nil end;
        false -> nil
    end.

%% Wave-T11 part 4: declared `int`/`num` result positions the optimizer only sees through a callee signature or a
%% field (struct fields, ADT variant fields, def returns, module-qualified callees, setq-mutated binders) and the
%% taint index that records them.
% !caps: (!io !fs-ro !try)
xao_st_test_t11_decl_taint(Laws) ->
    ClParsed = xao_parse_law_forms([[law, 't11-fx-id', [a], ['fx*', a, 1], ['fx+', a, 0]]]),
    ClLaws = case al_truthy(al_car(ClParsed)) of
        true -> xao_append_fast(Laws, al_cdr(ClParsed));
        false -> Laws
    end,
    DeclSrc = ("(struct S (v int) (w i64) (q num))\n" ++ "(data T (A (n int)) (B (m i64)) (C (p num)))\n" ++ "(def g ((x i64)) -> int (+ x 1))\n" ++ "(def gn ((x i64)) -> num (+ x 1))\n" ++ "(module mm (def mf ((x i64)) -> int (+ x 1)))\n" ++ "(def e1 ((s S)) (fx* (s-v s) 8))\n" ++ "(def e2 ((s S)) (fx* (s-q s) 8))\n" ++ "(def e3 ((t T)) (fx* (A-n t) 8))\n" ++ "(def e4 ((t T)) (fx* (C-p t) 8))\n" ++ "(def e5 ((x i64)) (fx* (g x) 8))\n" ++ "(def e6 ((x i64)) (fx* (gn x) 8))\n" ++ "(def e7 ((x i64)) (fx* (mm/mf x) 8))\n" ++ "(def e8 ((s S)) (let ((y (s-v s))) (fx* y 8)))\n" ++ "(def e9 ((x i64)) (match (g x) (y (fx* y 8))))\n"),
    DeclExp = [
        [struct, s, [v, int], [w, i64], [q, num]],
        [data, true, [a, [n, int]], [b, [m, i64]], [c, [p, num]]],
        [def, g, [[x, i64]], '->', int, ['+', x, 1]],
        [def, gn, [[x, i64]], '->', num, ['+', x, 1]],
        [module, mm, [def, mf, [[x, i64]], '->', int, ['+', x, 1]]],
        [def, e1, [[s, s]], ['fx*', ['s-v', s], 8]],
        [def, e2, [[s, s]], ['fx*', ['s-q', s], 8]],
        [def, e3, [[true, true]], ['fx*', ['a-n', true], 8]],
        [def, e4, [[true, true]], ['fx*', ['c-p', true], 8]],
        [def, e5, [[x, i64]], ['fx*', [g, x], 8]],
        [def, e6, [[x, i64]], ['fx*', [gn, x], 8]],
        [def, e7, [[x, i64]], ['fx*', ['mm/mf', x], 8]],
        [def, e8, [[s, s]], ['let', [[y, ['s-v', s]]], ['fx*', y, 8]]],
        [def, e9, [[x, i64]], [match, [g, x], [y, ['fx*', y, 8]]]]
    ],
    R10g = xao_st_check_prog("t11-declared-result-taint-fails-closed", DeclSrc, DeclExp, Laws),
    R10h = case (not al_null(al_car(ClParsed))) of
        true ->
            xao_st_check_prog(
                "t11-declared-result-taint-custom-law-blocked",
                ("(struct S (v int) (q num))\n" ++ "(data T (A (n int)) (C (p num)))\n" ++ "(def g ((x i64)) -> int (+ x 1))\n" ++ "(def gn ((x i64)) -> num (+ x 1))\n" ++ "(def c1 ((s S)) (fx* (s-v s) 1))\n" ++ "(def c2 ((s S)) (fx* (s-q s) 1))\n" ++ "(def c3 ((t T)) (fx* (A-n t) 1))\n" ++ "(def c4 ((t T)) (fx* (C-p t) 1))\n" ++ "(def c5 ((x i64)) (fx* (g x) 1))\n" ++ "(def c6 ((x i64)) (fx* (gn x) 1))\n" ++ "(def c7 ((s S)) (let ((y (s-v s))) (fx* y 1)))\n"),
                [
                    [struct, s, [v, int], [q, num]],
                    [data, true, [a, [n, int]], [c, [p, num]]],
                    [def, g, [[x, i64]], '->', int, ['+', x, 1]],
                    [def, gn, [[x, i64]], '->', num, ['+', x, 1]],
                    [def, c1, [[s, s]], ['fx*', ['s-v', s], 1]],
                    [def, c2, [[s, s]], ['fx*', ['s-q', s], 1]],
                    [def, c3, [[true, true]], ['fx*', ['a-n', true], 1]],
                    [def, c4, [[true, true]], ['fx*', ['c-p', true], 1]],
                    [def, c5, [[x, i64]], ['fx*', [g, x], 1]],
                    [def, c6, [[x, i64]], ['fx*', [gn, x], 1]],
                    [def, c7, [[s, s]], ['let', [[y, ['s-v', s]]], ['fx*', y, 1]]]
                ],
                ClLaws
            );
        false -> nil
    end,
    Idx = xao_collect_taint_decls(
        [
            [struct, s, [v, int], [w, i64], [q, num]],
            [data, true, [a, [n, int]], [b, [m, i64]], [c, [p, num]]],
            [def, g, [[x, i64]], '->', int, ['+', x, 1]],
            [def, gn, [[x, i64]], '->', num, ['+', x, 1]],
            [def, gi, [[x, i64]], '->', i64, ['+', x, 1]],
            [def, gr, [[x, i64]], '->', [int, ['>', result, 0]], ['+', x, 1]],
            [module, mm, [def, mf, [[x, i64]], '->', int, ['+', x, 1]]]
        ],
        #{}
    ),
    IdxOk = case (al_map_get_or(Idx, al_sym("s-v"), nil) =:= 'ret-exact-int') of
        true ->
            case (al_map_get_or(Idx, al_sym("s-q"), nil) =:= 'ret-num') of
                true ->
                    case al_null(al_map_get_or(Idx, al_sym("s-w"), nil)) of
                        true ->
                            case al_null(al_map_get_or(Idx, al_sym("s-with-v"), nil)) of
                                true ->
                                    case (al_map_get_or(Idx, al_sym("a-n"), nil) =:= 'ret-exact-int') of
                                        true ->
                                            case (al_map_get_or(Idx, al_sym("c-p"), nil) =:= 'ret-num') of
                                                true ->
                                                    case al_null(al_map_get_or(Idx, al_sym("b-m"), nil)) of
                                                        true ->
                                                            case (al_map_get_or(Idx, g, nil) =:= 'ret-exact-int') of
                                                                true ->
                                                                    case (al_map_get_or(Idx, gn, nil) =:= 'ret-num') of
                                                                        true ->
                                                                            case al_null(al_map_get_or(Idx, gi, nil)) of
                                                                                true ->
                                                                                    case (al_map_get_or(Idx, gr, nil) =:= 'ret-exact-int') of
                                                                                        true ->
                                                                                            case (al_map_get_or(Idx, al_sym("mm/mf"), nil) =:= 'ret-exact-int') of
                                                                                                true ->
                                                                                                    case (xao_decl_result_taint_kind(integer) =:= 'ret-exact-int') of
                                                                                                        true ->
                                                                                                            case (xao_decl_result_taint_kind(number) =:= 'ret-num') of
                                                                                                                true ->
                                                                                                                    case al_null(xao_decl_result_taint_kind([list, int])) of
                                                                                                                        true ->
                                                                                                                            case al_null(xao_decl_result_taint_kind(i64)) of
                                                                                                                                true ->
                                                                                                                                    case al_null(xao_var_is_int_p(g, Idx)) of
                                                                                                                                        true ->
                                                                                                                                            case al_null(xao_var_is_fix_p(g, Idx)) of
                                                                                                                                                true ->
                                                                                                                                                    xao_var_is_nonfix_typed_p(g, Idx);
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
    end,
    R10i = xao_st_report(
        "t11-declared-result-taint-index",
        IdxOk,
        "def, impl and field result types index as ret-exact-int/ret-num under plain and module-qualified names, i64 and field updaters not at all"
    ),
    R10f = case (not al_null(al_car(ClParsed))) of
        true ->
            xao_st_check_prog(
                "t11-setq-mutated-int-stays-fail-closed",
                ("(def m1 ((x int)) -> int (let ((y x)) (setq y y) (fx* y 1)))\n" ++ "(def m2 ((x int)) -> int (let (((y int) x)) (setq y y) (fx* y 1)))\n" ++ "(def m3 ((x num)) -> num (let ((y x)) (setq y y) (fx* y 1)))\n" ++ "(def m4 ((x int)) -> int (let ((y x)) (setq y y) (fx* y 8)))\n"),
                [
                    [def, m1, [[x, int]], '->', int, ['let', [[y, x]], [setq, y, y], ['fx*', y, 1]]],
                    [def, m2, [[x, int]], '->', int, ['let', [[[y, int], x]], [setq, y, y], ['fx*', y, 1]]],
                    [def, m3, [[x, num]], '->', num, ['let', [[y, x]], [setq, y, y], ['fx*', y, 1]]],
                    [def, m4, [[x, int]], '->', int, ['let', [[y, x]], [setq, y, y], ['fx*', y, 8]]]
                ],
                ClLaws
            );
        false -> nil
    end,
    case al_truthy(R10g) of
        true ->
            case al_truthy(R10h) of
                true ->
                    case al_truthy(R10i) of true -> R10f; false -> nil end;
                false -> nil
            end;
        false -> nil
    end.

%% Wave-T11 part 5: Traits v2 supertraits, default methods and parameterized impls survive a roundtrip and
%% optimize, a default method shadows a builtin, malformed impls fail closed, the macro guard stays off, and the
%% sequential and pmap-vec paths agree exactly.
% !caps: (!io !fs-ro !try)
xao_st_test_t11_traits(Laws, TmpDir) ->
    R11 = xao_st_check_prog(
        "t11-traits-v2-roundtrip-and-opt",
        ("(trait (Eq a) (def eqv ((x a) (y a)) -> bool))\n" ++ "(trait (Ord a) :super (Eq a) (def cmp ((x a) (y a)) -> i64)" ++ " (def le ((x a) (y a)) -> bool (fx<= (fx+ (cmp x y) 0) 0)))\n" ++ "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (fx- (fx+ x y) y)))\n" ++ "(impl ((a Ord)) (Ord (list a)) (def cmp ((x (list a)) (y (list a))) -> i64 (fx* 3 1)))\n" ++ "(impl ((a Ord) (b Ord)) (Ord (pair a b)) \"doc\" (def cmp ((x i64) (y i64)) -> i64 (fx+ x 0)))\n" ++ "(def q0 ((x i64)) -> i64 (fx* x 8))\n"),
        [
            [trait, [eq, a], [def, eqv, [[x, a], [y, a]], '->', bool]],
            [
                trait,
                [ord, a],
                ':super',
                [eq, a],
                [def, cmp, [[x, a], [y, a]], '->', i64],
                [def, le, [[x, a], [y, a]], '->', bool, ['fx<=', ['fx+', [cmp, x, y], 0], 0]]
            ],
            [impl, [ord, i64], [def, cmp, [[x, i64], [y, i64]], '->', i64, x]],
            [impl, [[a, ord]], [ord, [list, a]], [def, cmp, [[x, [list, a]], [y, [list, a]]], '->', i64, 3]],
            [
                impl,
                [[a, ord], [b, ord]],
                [ord, [pair, a, b]],
                "doc",
                [def, cmp, [[x, i64], [y, i64]], '->', i64, x]
            ],
            [def, q0, [[x, i64]], '->', i64, [fxshl, x, 3]]
        ],
        Laws
    ),
    R12 = xao_st_check_prog(
        "t11-traits-v2-default-method-shadows-builtin",
        ("(trait (Shown a) (def len ((x a)) -> str \"s\"))\n" ++ "(def user ((ys (list i64))) (if t (len ys) 1))\n"),
        [
            [trait, [shown, a], [def, len, [[x, a]], '->', str, "s"]],
            [def, user, [[ys, [list, i64]]], ['if', true, [len, ys], 1]]
        ],
        Laws
    ),
    R13 = xao_st_check_prog(
        "t11-param-impl-malformed-fail-closed",
        ("(impl ((a)) (Ord (list a)) (def c1 ((x i64)) -> i64 (fx+ x 0)))\n" ++ "(impl ((a Ord)) (Ord) (def c2 ((x i64)) -> i64 (fx+ x 0)))\n" ++ "(impl ((a Ord) (a Show)) (Ord (list a)) (def c3 ((x i64)) -> i64 (fx+ x 0)))\n" ++ "(impl ((a i64)) (Ord (list a)) (def c4 ((x i64)) -> i64 (fx+ x 0)))\n" ++ "(impl () (Ord (list a)) (def c5 ((x i64)) -> i64 (fx+ x 0)))\n"),
        [
            [impl, [[a]], [ord, [list, a]], [def, c1, [[x, i64]], '->', i64, ['fx+', x, 0]]],
            [impl, [[a, ord]], [ord], [def, c2, [[x, i64]], '->', i64, ['fx+', x, 0]]],
            [impl, [[a, ord], [a, show]], [ord, [list, a]], [def, c3, [[x, i64]], '->', i64, ['fx+', x, 0]]],
            [impl, [[a, i64]], [ord, [list, a]], [def, c4, [[x, i64]], '->', i64, ['fx+', x, 0]]],
            [impl, nil, [ord, [list, a]], [def, c5, [[x, i64]], '->', i64, ['fx+', x, 0]]]
        ],
        Laws
    ),
    MgSrc = ("(defmacro twice (e) (list 'fx+ e e))\n" ++ "(trait (Ord a) :super (Eq a) (def cmp ((x a) (y a)) -> i64))\n" ++ "(impl ((a Ord)) (Ord (list a)) (def cmp ((x i64) (y i64)) -> i64 (twice (fx+ x 0)))" ++ " (def eqv ((x i64) (y i64)) -> bool (fx= (fx+ x 0) y)))\n" ++ "(def plain ((n i64)) -> i64 (fx+ n 0))\n"),
    MgP = xao_parse_program(MgSrc),
    MgOk = case al_truthy(al_car(MgP)) of
        true ->
            begin
                {values, MgOf, MgSv, _MgCr} = xao_optimize_program_guarded(al_cdr(MgP), Laws, 4, 250, nil, TmpDir),
                ((MgOf =:= [
                        [defmacro, twice, [e], [list, [quote, 'fx+'], e, e]],
                        [trait, [ord, a], ':super', [eq, a], [def, cmp, [[x, a], [y, a]], '->', i64]],
                        [
                            impl,
                            [[a, ord]],
                            [ord, [list, a]],
                            [def, cmp, [[x, i64], [y, i64]], '->', i64, [twice, ['fx+', x, 0]]],
                            [def, eqv, [[x, i64], [y, i64]], '->', bool, ['fx=', x, y]]
                        ],
                        [def, plain, [[n, i64]], '->', i64, n]
                    ]) andalso
                    (al_at(MgSv, 0) =:= 3) andalso
                    (al_at(MgSv, 1) =:= 2))
            end;
        false -> nil
    end,
    R14 = xao_st_report(
        "t11-param-impl-macro-guard",
        MgOk,
        "a parameterized impl keeps the file out of strict mode; its macro-calling member is restored verbatim, defuns=3 rewritten=2"
    ),
    ParSrc = ("(trait (Eq a) (def eqv ((x a) (y a)) -> bool))\n" ++ "(trait (Ord a) :super (Eq a) (def cmp ((x a) (y a)) -> i64)" ++ " (def le ((x a) (y a)) -> bool (fx<= (fx+ (cmp x y) 0) 0)))\n" ++ "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (fx- (fx+ x y) y)))\n" ++ "(impl ((a Ord)) (Ord (list a)) (def cmp ((x (list a)) (y (list a))) -> i64 (fx* 3 1)))\n" ++ "(def p0 ((x int)) -> int (fx+ x 0))\n" ++ "(def p1 ((y num)) -> num (fx* y 8))\n" ++ "(def p2 ((x i64)) -> i64 (fx* x 8))\n" ++ "(def p3 ((x i64) (y i64)) -> i64 (fx- (fx+ x y) y))\n" ++ "(def p4 ((a int) (b int) (c int)) (+ (* a b) (* a c)))\n" ++ "(def p5 ((x integer)) -> integer (fxshl x 0))\n"),
    ParP = xao_parse_lisp(ParSrc),
    ParOk = case al_truthy(al_car(ParP)) of
        true ->
            begin
                Pf = al_cdr(ParP),
                Imp = xao_find_impure_defuns(Pf),
                Sh = xao_collect_top_shadow(Pf, #{}),
                Bmap = xao_builtin_law_names_map(),
                {values, ParOf, ParSv, ParCr} = xao_optimize_program_cert(Pf, Laws, 4, 250),
                {values, SeqOf, SeqCnt, SeqCr} = xao_opt_program_seq_loop(Pf, Laws, 4, 250, Imp, Sh, true, Bmap, nil, nil, nil, 0, 0, 0),
                ((ParOf =:= SeqOf) andalso
                    (al_at(ParSv, 0) =:= al_at(SeqCnt, 0)) andalso
                    (al_at(ParSv, 1) =:= al_at(SeqCnt, 1)) andalso
                    (al_at(ParSv, 2) =:= al_at(SeqCnt, 2)) andalso
                    (xao_emit_lean_proof_text(ParCr, Laws) =:= xao_emit_lean_proof_text(SeqCr, Laws)) andalso
                    (al_at(ParSv, 0) =:= 8) andalso
                    (al_at(ParSv, 1) =:= 5) andalso
                    (al_at(ParSv, 2) =:= 5) andalso
                    (al_nth(0, ParOf) =:= al_nth(0, Pf)) andalso
                    (al_nth(1, ParOf) =:= al_nth(1, Pf)) andalso
                    (al_nth(4, ParOf) =:= al_nth(4, Pf)) andalso
                    (al_nth(5, ParOf) =:= al_nth(5, Pf)) andalso
                    (al_nth(9, ParOf) =:= al_nth(9, Pf)))
            end;
        false -> nil
    end,
    R15 = xao_st_report(
        "t11-traits-v2-int-num-parallel-parity",
        ParOk,
        "Traits v2 plus int/num program: pmap-vec AST, count and Lean 4 certificate parity with the sequential path"
    ),
    case al_truthy(R11) of
        true ->
            case al_truthy(R12) of
                true ->
                    case al_truthy(R13) of
                        true ->
                            case al_truthy(R14) of true -> R15; false -> nil end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% R29 adversarial soundness regressions: quote arity, lambda totality, module/import visibility, case catch-all, and cert float arith.
% !caps: (!io !fs !try)
xao_st_test_r29_soundness(Laws, TmpDir) ->
    _Wext = write_file(
        xao_path_join(TmpDir, "r29ext.aln"),
        "(module r29ext (export pub) (def pub () 1) (def priv () 2))\n"
    ),
    OkQ2 = xao_st_kept_guarded("r29-quote-2arg-kept", "(def f () (if (quote 1 2) 1 1))", TmpDir, Laws),
    OkQ0 = xao_st_kept_guarded("r29-quote-0arg-kept", "(def f () (if (quote) 1 1))", TmpDir, Laws),
    OkLamTot = al_null(xao_total_expr_p([lambda, [x], 'unbound-r29'], #{}, #{})),
    OkLamVer = al_null(xao_verify_rewrite(
    ['if', [lambda, [x], 'unbound-r29'], 1, 1],
    1,
    [[['if', [lambda, [x], 'unbound-r29'], 1, 1], 1, 'if-same', fwd]],
    Laws
)),
    OkModPriv = xao_st_kept_guarded(
        "r29-mod-private-kept",
        "(module m (export a) (def a () 1) (def secret () 2)) (def f () (if m/secret 1 1))",
        TmpDir,
        Laws
    ),
    OkExtAs = xao_st_kept_guarded(
        "r29-ext-alias-kept",
        "(import r29ext :as em) (def f () (if r29ext/priv 1 1)) (def g () (if r29ext/pub 1 1))",
        TmpDir,
        Laws
    ),
    OkImpOrd = xao_st_kept_guarded(
        "r29-forward-import-kept",
        "(module m (export a) (def a () 1)) (def f () (if a 1 1)) (import m)",
        TmpDir,
        Laws
    ),
    OkNoExp = xao_st_kept_guarded(
        "r29-no-export-mod-kept",
        "(module m (def secret () 2)) (import m) (def f () (if secret 1 1))",
        TmpDir,
        Laws
    ),
    OkCaseNi = case al_truthy(xao_expr_may_be_non_int_p(['case', x, [1, 5], [otherwise, 6]], #{}, al_put(#{}, x, fix))) of
        true ->
            (not al_truthy(xao_expr_may_be_non_int_p(['case', x, [1, 5], [true, 6]], #{}, al_put(#{}, x, fix))));
        false -> nil
    end,
    OkCertFl = (al_null(xao_cert_infer_pred(['+', a, b], al_put(al_put(#{}, a, total), b, total), #{})) andalso
        (xao_cert_infer_pred(['+', a, b], al_put(al_put(#{}, a, int), b, int), #{}) =:= int) andalso
        (xao_cert_infer_pred(['+', a, b], al_put(al_put(#{}, a, tint), b, tint), #{}) =:= tint)),
    OkExtra = xao_st_report(
        "r29-totality-case-cert-guards",
        case al_truthy(OkLamTot) of
            true ->
                case al_truthy(OkLamVer) of
                    true ->
                        case al_truthy(OkCaseNi) of true -> OkCertFl; false -> nil end;
                    false -> nil
                end;
            false -> nil
        end,
        "lambda totality/verifier, case otherwise vs t non-int, and cert float + guard verified"
    ),
    case al_truthy(OkQ2) of
        true ->
            case al_truthy(OkQ0) of
                true ->
                    case al_truthy(OkModPriv) of
                        true ->
                            case al_truthy(OkExtAs) of
                                true ->
                                    case al_truthy(OkImpOrd) of
                                        true ->
                                            case al_truthy(OkNoExp) of true -> OkExtra; false -> nil end;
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

%% Builds d nested `(module m ... (def f (x) x) ...)` source text iteratively.
% local
% -spec xao_st_nested_mod_src(integer(), integer(), list(string()), list(string())) -> string().
xao_st_nested_mod_src(D, I, Open, Close) ->
    case (I >= D) of
        true -> (string_join(Open, "") ++ "(def f (x) x)" ++ string_join(Close, ""));
        false -> xao_st_nested_mod_src(D, al_wrap((I + 1)), al_cons("(module m ", Open), al_cons(")", Close))
    end.

%% Builds a d-deep nested `(+ (+ ... x 0.0) ...)` expression iteratively for O(1)-stack e-graph/codec verification.
% local
% -spec xao_st_deep_float_expr(integer(), any()) -> any().
xao_st_deep_float_expr(D, Acc) ->
    case (D =< 0) of
        true -> Acc;
        false -> xao_st_deep_float_expr(al_wrap((D - 1)), ['+', Acc, ['%f64', "0.0"]])
    end.

%% Regressions for O(D^3) nested-module DoS guard and O(1)-stack xao-add-expr / float-wrapper codec on 50k-deep expressions.
% local
% !caps: (!io !fs-ro !try)
% -spec xao_st_nested_mod_and_deep_add(any(), any()) -> boolean().
xao_st_nested_mod_and_deep_add(Laws, TmpDir) ->
    Msrc = xao_st_nested_mod_src(1000, 0, nil, nil),
    Mpr = xao_parse_program_raw(Msrc),
    Mforms = case al_truthy(al_car(Mpr)) of
        true -> al_cdr(Mpr);
        false -> nil
    end,
    T0 = sys_time_ns(),
    Mres = xao_mg_resolve(Mforms, TmpDir, nil),
    Mok = case al_truthy(al_car(Mpr)) of
        true ->
            case al_truthy(xao_mod_depth_exceeded_p(Mforms)) of
                true ->
                    case al_truthy(al_at(Mres, 1)) of
                        true ->
                            begin
                                {values, Of, Sv, _Cr} = xao_optimize_program_guarded_res(Mforms, Laws, 4, 250, nil, Mres),
                                ((al_at(Sv, 0) =:= 1) andalso (al_at(Sv, 1) =:= 0) andalso (not (Of =:= nil orelse Of =:= [])))
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    MMs = xao_ms_since(T0),
    Dexpr = xao_st_deep_float_expr(50000, x),
    Dec = xao_fl_dec_m(Dexpr, 0),
    Enc = xao_enc_core(Dec),
    Dok = begin
        {values, Rn, Eg} = xao_add_expr(Dexpr, xao_eg_empty(), #{}, #{}),
        ((Rn >= 0) andalso (xao_eg_next(Eg) > 50000) andalso (is_list(Enc) andalso Enc =/= []))
    end,
    Ok = case al_truthy(Mok) of
        true ->
            case (MMs < 2000) of true -> Dok; false -> nil end;
        false -> nil
    end,
    print(
        ("  [" ++ case al_truthy(Ok) of
            true -> "PASS";
            false -> "FAIL"
        end ++ "] hostile-nested-module-1k-and-deep-50k-add-expr (mod_ms=" ++ al_str(MMs) ++ ")")
    ),
    Ok.

%% Execute the full internal optimizer self-test suite inside a pre-validated private scratch directory. The Lean chain
%% (rule module build plus the kernel checks of three precomputed certificates) runs in the background while the
%% in-process tests run, and its checks are reported after them.
% !caps: (!io !fs !exec !actors !try)
xao_run_self_test_in(TmpDir) ->
    T0 = sys_time_ns(),
    Laws = xao_builtin_laws(),
    Certs = xao_st_kernel_certs(Laws, TmpDir),
    Chain = xao_st_start_lean_chain(TmpDir, Certs),
    AllOk = xao_all_pass(
        xao_st_check_prog(
            "greedy-trap-factor",
            "(def f ((a i64) (b i64) (c i64)) -> i64 (+ (* a b) (* a c)))",
            [[def, f, [[a, i64], [b, i64], [c, i64]], '->', i64, ['*', a, ['+', b, c]]]],
            Laws
        ),
        xao_st_check_prog(
            "greedy-trap-cancel-r",
            "(def f ((x i64) (y i64)) -> i64 (fx- (fx+ x y) y))",
            [[def, f, [[x, i64], [y, i64]], '->', i64, x]],
            Laws
        ),
        xao_st_check_prog(
            "greedy-trap-cancel-comm",
            "(def f ((x i64) (y i64)) -> i64 (fx- (fx+ x y) x))",
            [[def, f, [[x, i64], [y, i64]], '->', i64, y]],
            Laws
        ),
        xao_st_opt_list(
            [
                ["strength-reduce-8", ['fx*', x, 8], [fxshl, x, 3]],
                ["strength-reduce-4-l", ['fx*', 4, x], [fxshl, x, 2]],
                [
                    "dead-branch-same",
                    ['let', [[c, 1]], ['if', c, ['+', a, b], ['+', a, b]]],
                    ['let', [[c, 1]], ['+', a, b]]
                ]
            ],
            Laws
        ),
        xao_st_check_opt("dead-branch-const", ['if', true, 1, ['if', nil, 2, 3]], 1, Laws),
        xao_st_check_prog(
            "keep-reverse-copies",
            "(def f (a b) (reverse (reverse (list a b))))",
            [[def, f, [a, b], [reverse, [reverse, [list, a, b]]]]],
            Laws
        ),
        xao_st_kept("stream-fusion-car-cons-typed-any-kept", [car, [cons, [append, nil, xs], ys]], Laws),
        xao_st_check_opt("const-fold-fx", ['fx+', ['fx*', 3, 4], ['fx-', 10, 5]], 17, Laws),
        xao_st_kept_list(
            [
                al_cons("side-effect-mul-zero", ['*', [print, 1], 0]),
                al_cons("side-effect-if-same", ['if', [print, 1], a, a]),
                al_cons("side-effect-distrib", ['+', ['*', [print, 1], b], ['*', [print, 1], c]])
            ],
            Laws
        ),
        xao_st_test_custom_laws(Laws, TmpDir),
        xao_st_test_tampered(Laws),
        xao_st_e2e_parity(Laws, TmpDir),
        xao_st_test_soundness(Laws),
        xao_st_test_emit_lean_proof(Laws),
        xao_st_test_sprint234(Laws),
        xao_st_test_parallel_parity(Laws),
        xao_st_check_prog(
            "par-let-no-ast-corrupt",
            "(def f () (par-let ((car (cons 1 2))) (let ((y 1)) y)))",
            [[def, f, nil, ['par-let', [[car, [cons, 1, 2]]], ['let', [[y, 1]], y]]]],
            Laws
        ),
        xao_st_check_prog(
            "par-let-shadow-intvar",
            "(def f ((x i64)) -> i64 (par-let ((x \"str\")) (+ x 0)))",
            [[def, f, [[x, i64]], '->', i64, ['par-let', [[x, "str"]], ['+', x, 0]]]],
            Laws
        ),
        xao_st_check_prog(
            "par-let-shadow-plus",
            "(def f () (par-let ((+ (lambda (a b) 99))) (+ 1 2)))",
            [[def, f, nil, ['par-let', [['+', [lambda, [a, b], 99]]], ['+', 1, 2]]]],
            Laws
        ),
        xao_st_check_prog(
            "future-opt-preserve",
            "(def f ((x i64)) -> i64 (let ((a (future (/ 1 0))) (b (future (fx+ x 0)))) (force b)))",
            [[def, f, [[x, i64]], '->', i64, ['let', [[a, [future, ['/', 1, 0]]], [b, [future, x]]], [force, b]]]],
            Laws
        ),
        xao_st_test_float_literals(Laws),
        xao_st_test_reader_parity(Laws),
        xao_st_test_encoding(Laws),
        xao_st_check_prog(
            "thread-last-opt-preserve",
            "(def f ((x i64)) -> i64 (->> x (+ 1) (* 2)))",
            [[def, f, [[x, i64]], '->', i64, ['->>', x, ['+', 1], ['*', 2]]]],
            Laws
        ),
        xao_st_check_prog(
            "thread-last-nested-opaque",
            "(def f ((x int)) (+ 1 (->> x (+ 2 0)))) (def g ((x int)) (+ 1 (->> 5 (- x 0))))",
            [
                [def, f, [[x, int]], ['+', 1, ['->>', x, ['+', 2, 0]]]],
                [def, g, [[x, int]], ['+', 1, ['->>', 5, ['-', x, 0]]]]
            ],
            Laws
        ),
        xao_st_check_prog(
            "setq-in-quote-clause-kept",
            "(def s1 ((x i64) (k symbol)) (case k (quote (setq x \"boom\") (+ x 0)) (else 0))) (def s2 ((x i64)) (let ((quote (setq x \"boom\"))) (+ x 0))) (def s3 ((x i64)) (cond (quote (setq x \"boom\") (+ x 0)) (t 0))) (def s4 ((x i64) (k symbol)) (match k (quote (setq x \"boom\") (+ x 0))))",
            [
                [
                    def,
                    s1,
                    [[x, i64], [k, symbol]],
                    ['case', k, [quote, [setq, x, "boom"], ['+', x, 0]], ['else', 0]]
                ],
                [def, s2, [[x, i64]], ['let', [[quote, [setq, x, "boom"]]], ['+', x, 0]]],
                [def, s3, [[x, i64]], ['cond', [quote, [setq, x, "boom"], ['+', x, 0]], [true, 0]]],
                [def, s4, [[x, i64], [k, symbol]], [match, k, [quote, [setq, x, "boom"], ['+', x, 0]]]]
            ],
            Laws
        ),
        xao_st_test_macro_guard_and_laws(Laws),
        xao_st_test_r5_r4_soundness(Laws, TmpDir),
        xao_st_test_w2c(Laws, TmpDir),
        xao_st_test_n07_import_soundness(Laws, TmpDir),
        xao_st_test_r16_import_cache(TmpDir),
        xao_st_test_t7(Laws, TmpDir),
        xao_st_test_syntax_slots(Laws, TmpDir),
        xao_st_test_macro_guard_2(Laws, TmpDir),
        xao_st_test_redteam_fixes(Laws, TmpDir),
        xao_st_test_r2_fixes(Laws, TmpDir),
        xao_st_test_r3_root(Laws, TmpDir, Certs),
        xao_st_test_opt_e2e(Laws, TmpDir),
        xao_st_test_opt_e2e_lean(Laws, TmpDir, Certs),
        xao_st_test_w8_fixes(Laws, TmpDir),
        xao_st_test_t9a(Laws, TmpDir),
        xao_st_test_t9b(Laws, TmpDir, Certs),
        xao_st_test_t9c(Laws, TmpDir),
        xao_st_test_t11(Laws, TmpDir),
        xao_st_test_r29_soundness(Laws, TmpDir),
        begin
            BadVer = xao_verify_one_step_ctx(
                ['->>', 5, ['-', x, 0]],
                ['->>', 5, x],
                "sub_zero_r",
                0,
                xao_build_law_map(Laws),
                #{},
                #{},
                al_put(#{}, x, true)
            ),
            print(
                ("  [" ++ case (BadVer =:= nil orelse BadVer =:= []) of
                    true -> "PASS";
                    false -> "FAIL"
                end ++ "] thread-last-verify-reject")
            ),
            (BadVer =:= nil orelse BadVer =:= [])
        end,
        case al_truthy(xao_st_check_prog(
            "equal-nontotal-depth-trap-preserved",
            "(def f (a b) (if (equal a b) 1 1))\n",
            [[def, f, [a, b], ['if', [equal, a, b], 1, 1]]],
            Laws
        )) of
            true ->
                xao_st_check_prog(
                    "eq-still-total-if-same",
                    "(def f (a b) (if (eq a b) 1 1))\n",
                    [[def, f, [a, b], 1]],
                    Laws
                );
            false -> nil
        end,
        xao_st_test_t12(Laws, TmpDir),
        xao_st_test_t15(Laws),
        xao_st_test_t18(Laws),
        xao_st_test_t18b(Laws),
        xao_st_test_t21(Laws),
        xao_st_test_t21a(Laws),
        xao_st_deep_and_wide_ast(Laws),
        xao_st_nested_mod_and_deep_add(Laws, TmpDir),
        begin
            SymTgt = (TmpDir ++ "/opt_sym_tgt.txt"),
            SymOut = (TmpDir ++ "/opt_sym.out"),
            ElA = (TmpDir ++ "/opt_eloop_a.aln"),
            ElB = (TmpDir ++ "/opt_eloop_b.aln"),
            Ff = (TmpDir ++ "/opt_fifo.aln"),
            _W = write_file(SymTgt, "KEEP"),
            _L = sys_exec(["/bin/ln", "-s", SymTgt, SymOut], ""),
            _La = sys_exec(["/bin/ln", "-s", ElB, ElA], ""),
            _Lb = sys_exec(["/bin/ln", "-s", ElA, ElB], ""),
            Mkf = sys_exec(["/usr/bin/mkfifo", Ff], ""),
            ESym = xao_validate_out_path("--out", SymOut),
            EDir = xao_validate_out_path("--out", TmpDir),
            EOk = xao_validate_out_path("--out", (TmpDir ++ "/opt_ok.aln")),
            PDdBad = xao_parse_args_loop(["--file", SymTgt, "--", "--bogus"], xao_default_opts()),
            PDdOk = xao_parse_args_loop(["--file", SymTgt, "--"], xao_default_opts()),
            OutOk = ((not (ESym =:= nil orelse ESym =:= [])) andalso
                (not (EDir =:= nil orelse EDir =:= [])) andalso
                (EOk =:= nil orelse EOk =:= []) andalso
                (not al_truthy(xao_mod_file_p(ElA))) andalso
                (not al_truthy(xao_mod_file_p("/dev/null"))) andalso
                ((not (al_car(Mkf) =:= 0)) orelse (not al_truthy(xao_mod_file_p(Ff)))) andalso
                al_null(al_car(PDdBad)) andalso
                (not al_null(al_car(PDdOk))) andalso
                (read_file(SymTgt) =:= "KEEP")),
            print(
                ("  [" ++ case al_truthy(OutOk) of
                    true -> "PASS";
                    false -> "FAIL"
                end ++ "] cli-out-symlink-eloop-fifo-and-dashdash-guard")
            ),
            OutOk
        end,
        xao_st_finish_lean_chain(Chain, Certs)
    ),
    Ms = xao_format_ms((sys_time_ns() - T0)),
    print(
        ("SELF-TEST " ++ case al_truthy(AllOk) of
            true -> "ALL PASSED";
            false -> "FAILED"
        end ++ " in " ++ Ms ++ " ms")
    ),
    case al_truthy(AllOk) of
        true -> 0;
        false -> 1
    end.

%% --self-test-in is a hidden entry for the --self-test parent but is reachable by users, and the suite writes fixed file
%% names into <dir>. Refuse unless <dir> is a real directory (not a symlink, no trailing-slash trick), owned by the
%% invoking user, mode 0700 and empty; fail closed if the checking tools are unavailable. Contents are removed afterwards.
% !caps: !exec
% -spec xao_self_test_dir_ok_p(string()) -> boolean().
xao_self_test_dir_ok_p(Dir) ->
    (is_list(Dir) andalso
        (al_len(Dir) > 0) andalso
        (al_car(sys_exec(
            [
                "/bin/sh",
                "-c",
                "d=$1; case $d in */) exit 1;; esac; [ ! -L \"$d\" ] && [ -d \"$d\" ] && [ \"$(/usr/bin/stat -c '%u %a' -- \"$d\")\" = \"$(/usr/bin/id -u) 700\" ] && [ -z \"$(/bin/ls -A -- \"$d\")\" ]",
                "_",
                Dir
            ],
            ""
        )) =:= 0)).

%% Build an n-deep nested expression wrapping leaf with open/close fragments (O(N), O(1) stack).
% local
% -spec xao_st_nest_src(string(), string(), string(), integer(), list(string())) -> string().
xao_st_nest_src(Open, Leaf, Close, N, Acc) ->
    case (N =< 0) of
        true -> (string_join(Acc, "") ++ Leaf ++ string_join(xao_st_rep_list(Close, al_len(Acc), nil), ""));
        false -> xao_st_nest_src(Open, Leaf, Close, al_wrap((N - 1)), al_cons(Open, Acc))
    end.

%% Build a list of n copies of s (O(1) stack).
% local
% -spec xao_st_rep_list(string(), integer(), list(string())) -> list(string()).
xao_st_rep_list(S, N, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false -> xao_st_rep_list(S, al_wrap((N - 1)), al_cons(S, Acc))
    end.

%% Verify hostile deep (20k add/match/let) and wide (100k args) ASTs optimize without stack overflow.
% local
% !caps: !io
% -spec xao_st_deep_and_wide_ast(any()) -> boolean().
xao_st_deep_and_wide_ast(Laws) ->
    SAdd = ("(def f ((x i64)) -> i64 " ++ xao_st_nest_src("(+ x ", "0", ")", 20000, nil) ++ ")\n"),
    SWide = ("(def f () -> i64 (+ " ++ string_join(xao_st_rep_list("1", 100000, nil), " ") ++ "))\n"),
    SMatch = ("(def f ((x i64)) -> i64 " ++ xao_st_nest_src("(match x (_ ", "x", "))", 20000, nil) ++ ")\n"),
    SLet = ("(def f ((x i64)) -> i64 " ++ xao_st_nest_src("(let ((y x)) ", "y", ")", 20000, nil) ++ ")\n"),
    SWlist = ("(def f ((x i64)) (list " ++ string_join(xao_st_rep_list("(fx+ x 0)", 600, nil), " ") ++ "))\n"),
    Ok1 = begin
        R = xao_parse_program_raw(SAdd),
        case al_truthy(al_car(R)) of
            true ->
                begin
                    {values, Of, _Sv, _Cr} = xao_optimize_program_cert_with_shadow_ex_tl(al_cdr(R), Laws, 4, 250, nil, #{}, #{}, #{}, true),
                    (is_list(Of) andalso Of =/= [])
                end;
            false -> nil
        end
    end,
    Ok2 = begin
        R_1 = xao_parse_program_raw(SWide),
        case al_truthy(al_car(R_1)) of
            true ->
                begin
                    {values, Of_1, _Sv_1, _Cr_1} = xao_optimize_program_cert_with_shadow_ex_tl(al_cdr(R_1), Laws, 4, 250, nil, #{}, #{}, #{}, true),
                    (is_list(Of_1) andalso Of_1 =/= [])
                end;
            false -> nil
        end
    end,
    Ok3 = begin
        R_2 = xao_parse_program_raw(SMatch),
        case al_truthy(al_car(R_2)) of
            true ->
                begin
                    {values, Of_2, _Sv_2, _Cr_2} = xao_optimize_program_cert_with_shadow_ex_tl(al_cdr(R_2), Laws, 4, 250, nil, #{}, #{}, #{}, true),
                    (is_list(Of_2) andalso Of_2 =/= [])
                end;
            false -> nil
        end
    end,
    Ok4 = begin
        R_3 = xao_parse_program_raw(SLet),
        case al_truthy(al_car(R_3)) of
            true ->
                begin
                    {values, Of_3, _Sv_3, _Cr_3} = xao_optimize_program_cert_with_shadow_ex_tl(al_cdr(R_3), Laws, 4, 250, nil, #{}, #{}, #{}, true),
                    (is_list(Of_3) andalso Of_3 =/= [])
                end;
            false -> nil
        end
    end,
    Ok5 = begin
        R_4 = xao_parse_program_raw(SWlist),
        case al_truthy(al_car(R_4)) of
            true ->
                begin
                    {values, Of_4, Sv, _Cr_4} = xao_optimize_program_cert_with_shadow_ex_tl(al_cdr(R_4), Laws, 4, 250, nil, #{}, #{}, #{}, true),
                    ((is_list(Of_4) andalso Of_4 =/= []) andalso
                        (al_at(Sv, 1) =:= 1) andalso
                        (al_at(Sv, 2) =:= 1) andalso
                        (not al_truthy(xao_str_contains_p(format_sexp(al_car(Of_4)), "fx+"))))
                end;
            false -> nil
        end
    end,
    Ok6 = begin
        Lm = xao_build_law_map(Laws),
        al_null(xao_vstep_match(
    match,
    [match, x, [0, a]],
    [match, x, [0, ['fx+', a, 0]]],
    'fxadd-zero-r',
    fwd,
    Lm,
    nil,
    #{},
    #{},
    nil
))
    end,
    Ok = case al_truthy(Ok1) of
        true ->
            case al_truthy(Ok2) of
                true ->
                    case al_truthy(Ok3) of
                        true ->
                            case al_truthy(Ok4) of
                                true ->
                                    case al_truthy(Ok5) of true -> Ok6; false -> nil end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    print(
        ("  [" ++ case al_truthy(Ok) of
            true -> "PASS";
            false -> "FAIL"
        end ++ "] hostile-deep-20k-and-wide-100k-no-stack-overflow")
    ),
    Ok.

%% Validate the scratch directory passed to --self-test-in, run the suite, and delete all scratch contents.
% !caps: (!io !fs !exec !actors !try)
% -spec xao_run_self_test_in_guarded(string()) -> integer().
xao_run_self_test_in_guarded(Dir) ->
    case al_truthy(xao_self_test_dir_ok_p(Dir)) of
        true ->
            Rc = xao_run_self_test_in(Dir),
            Cl = sys_exec(["/usr/bin/find", Dir, "-mindepth", "1", "-delete"], ""),
            Rc;
        false -> xao_err("--self-test-in requires a fresh empty directory owned by you with mode 0700 (and not a symlink); use --self-test")
    end.

%% Spawn an isolated child --self-test-in process with a private mktemp -d directory and always clean up.
% !caps: (!io !fs !exec)
% -spec xao_run_self_test() -> integer().
xao_run_self_test() ->
    Ex = sys_exec(
        [
            "/bin/sh",
            "-c",
            "umask 077 && exec /usr/bin/mktemp -d \"$1\"",
            "_",
            "/tmp/alien-opt-test.XXXXXXXX"
        ],
        ""
    ),
    Out = al_nth(1, Ex),
    case ((not (al_car(Ex) =:= 0)) orelse (al_len(Out) =:= 0)) of
        true -> xao_err("could not create private optimizer self-test directory");
        false ->
            TmpDir = case (al_at(Out, -1) =:= 10) of
                true -> al_sub(Out, 0, al_wrap((al_len(Out) - 1)));
                false -> Out
            end,
            Child = sys_exec(["/proc/self/exe", "--self-test-in", TmpDir], ""),
            Cleanup = sys_exec(["/usr/bin/rm", "-rf", "--", TmpDir], ""),
            case is_list(al_nth(1, Child)) of
                true -> xao_write_stdout(al_nth(1, Child));
                false -> nil
            end,
            case (is_list(al_nth(2, Child)) andalso (al_len(al_nth(2, Child)) > 0)) of
                true -> xao_write_stderr(al_nth(2, Child));
                false -> nil
            end,
            case (not (al_car(Cleanup) =:= 0)) of
                true -> xao_err("could not remove private optimizer self-test directory");
                false -> case (al_car(Child) =:= 0) of
                    true -> 0;
                    false -> xao_err(("optimizer self-test failed (child exit " ++ al_str(al_car(Child)) ++ ")"))
                end
            end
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

al_map_get_or(M, K, D) when is_map(M) ->
    case maps:find(K, M) of
        {ok, V} -> V;
        error -> D
    end;
al_map_get_or(_, _, _) -> erlang:error(badarg).

al_put(M, K, V) when is_map(M) -> maps:put(K, V, M);
al_put({al_vec, L}, I, V) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    {Prefix, [_ | Suffix]} = lists:split(K, L),
    {al_vec, Prefix ++ [V | Suffix]}.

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

al_int(X) when is_integer(X) -> X;
al_int(X) when is_float(X) -> trunc(X);
al_int(S) when is_list(S) ->
    case string:to_integer(string:trim(S, leading)) of
        {N, _} when is_integer(N) -> N;
        _ -> 0
    end.

al_f64(X) when is_float(X) -> X;
al_f64(X) when is_integer(X) ->
    try float(X)
    catch
        error:badarg -> case X < 0 of true -> al_neg_inf; false -> al_inf end;
        error:badarith -> case X < 0 of true -> al_neg_inf; false -> al_inf end
    end;
al_f64(S) when is_list(S) ->
    case string:to_float(S) of
        {F, _} when is_float(F) -> F;
        _ -> al_f64(al_int(S))
    end.

al_sym(S) when is_list(S) -> list_to_atom(S);
al_sym(A) when is_atom(A) -> A.

al_try(Thunk) ->
    try {al_vec, [ok, Thunk()]}
    catch _:Reason -> {al_vec, [err, Reason]}
    end.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

