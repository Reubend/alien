% [Alien pure view (erlang) | 83 fns, 0 structs | 39 effectful]
% effects: spawn=1
-module(alien_mod).
-export([xal_st_get_lean_res/6, xal_st_lean_worker/5, xal_st_spawn_lean_workers/7, xal_st_dispatch_init/4, xal_st_fail_queued/3, xal_st_init_live/2, xal_st_pool_loop/6, xal_st_run_lean_pool/6, xal_st_collect_jobs/2, xal_st_prep_live/3, xal_st_finish_live/5, xal_st_prep_typed/3, xal_st_finish_typed/5, xal_st_prep_contracts/3, xal_st_finish_contracts/5, xal_st_prep_adt/3, xal_st_finish_adt/5, xal_st_prep_decreases/3, xal_st_finish_decreases/5, xal_st_prep_hardening/3, xal_st_finish_hardening/5, xal_st_prep_sprint234/3, xal_st_finish_sprint234/5, xal_st_fid_pos_checks/0, xal_st_fid_tac_decide/0, xal_st_fid_entry/5, xal_st_fid_entry_shape/5, xal_st_fid_table/0, xal_st_fid_pos_lines/1, xal_st_fid_neg_lines/1, xal_st_count_nl/4, xal_st_digit_p/1, xal_st_digits_back/2, xal_st_err_lines_loop/4, xal_st_err_lines/1, xal_st_sublist_p/2, xal_st_seq_lines/3, xal_st_next_err/3, xal_st_any_contains_p/2, xal_st_refutation_kind_p/1, xal_st_kinds_loop/3, xal_st_err_kinds_ok/1, xal_st_fid_prep_neg/4, xal_st_fid_eval_neg/2, xal_st_prep_model_fidelity/3, xal_st_finish_model_fidelity/5, xal_st_translates_with_p/3, xal_st_reader_corpus/0, xal_st_reader_float_bad/0, xal_st_reader_all_agree_p/1, xal_st_reader_parity/0, xal_st_kernel_trust_reject/0, xal_st_bare_ctor_reject/0, xal_st_native_prim_reject/0, xal_st_sound2_entries/0, xal_st_sound2_plain/0, xal_st_sound2_plain_lines/1, xal_st_prep_soundness2/3, xal_st_finish_soundness2/5, xal_st_prep_thread/3, xal_st_finish_thread/5, xal_st_prep_dep_if_req/3, xal_st_finish_dep_if_req/5, xal_st_callgraph_cycles/0, xal_st_r5_soundness/0, xal_st_all_rejected_with_p/2, xal_st_prep_wave2/3, xal_st_finish_wave2/5, xal_st_ta_pos_src/0, xal_st_ta_extract_negs/0, xal_st_ta_kernel_negs/0, xal_st_wide_match/0]).

%% Returns a precomputed Lean kernel result from the parallel pool map, or runs Lean serially with optional precompiled prelude.
% !caps: !exec
xal_st_get_lean_res(LeanBin, TmpDir, ResMap, Key, Path, UsePre) ->
    case (ResMap =:= nil orelse ResMap =:= []) of
        true -> xal_st_run_lean_opts(LeanBin, TmpDir, Path, 1, UsePre, nil);
        false -> al_map_get_or(ResMap, Key, [-1, "", ("missing Lean worker result for " ++ Key)])
    end.

%% Actor worker loop executing queued Lean kernel verification jobs under `xa-try` and replying to the pool coordinator.
% !caps: (!actors !exec !try)
xal_st_lean_worker(Parent, LeanBin, TmpDir, Threads, UsePre) ->
    Cont = receive
        nil -> nil;
        Job -> Key = al_car(Job),
        Path = al_car(al_cdr(Job)),
        Obj = case al_pairp(al_cdr(al_cdr(Job))) of
            true -> al_nth(2, Job);
            false -> nil
        end,
        Tr = al_try(fun() -> xal_st_run_lean_opts(LeanBin, TmpDir, Path, Threads, UsePre, Obj) end),
        Ex = case ((is_tuple(Tr) andalso element(1, Tr) =:= al_vec) andalso (al_at(Tr, 0) =:= ok)) of
            true -> al_at(Tr, 1);
            false -> [-1, "", ("lean worker exception: " ++ al_str(al_at(Tr, 1)))]
        end,
        (Parent ! [self(), Key, Ex]),
        true
    end,
    case al_truthy(Cont) of
        true -> xal_st_lean_worker(Parent, LeanBin, TmpDir, Threads, UsePre);
        false -> nil
    end.

%% Spawns and monitors a fixed pool of Lean kernel worker actors for parallel `--self-test` execution.
% !caps: (!actors !exec !try)
xal_st_spawn_lean_workers(Parent, LeanBin, TmpDir, Threads, UsePre, N, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false ->
            Pid = spawn(fun() -> xal_st_lean_worker(Parent, LeanBin, TmpDir, Threads, UsePre) end),
            erlang:monitor(process, Pid),
            xal_st_spawn_lean_workers(
                Parent,
                LeanBin,
                TmpDir,
                Threads,
                UsePre,
                al_wrap((N - 1)),
                al_cons(Pid, Acc)
            )
    end.

%% Deals the initial wave of Lean self-test jobs to worker actors, shutting down excess idle workers.
% !caps: !actors
xal_st_dispatch_init(Pids, Jobs, Pending, Active) ->
    case (Pids =:= nil orelse Pids =:= []) of
        true -> {values, Jobs, Pending, Active};
        false -> case (Jobs =:= nil orelse Jobs =:= []) of
            true -> (al_car(Pids) ! nil),
            xal_st_dispatch_init(al_cdr(Pids), nil, Pending, Active);
            false -> Wpid = al_car(Pids),
            Job = al_car(Jobs),
            Jkey = al_car(Job),
            (Wpid ! Job),
            xal_st_dispatch_init(al_cdr(Pids), al_cdr(Jobs), al_wrap((Pending + 1)), al_put(Active, Wpid, Jkey))
        end
    end.

%% Marks remaining queued jobs as failed if all worker actors crash before the queue drains.
xal_st_fail_queued(RemJobs, Reason, ResMap) ->
    case (RemJobs =:= nil orelse RemJobs =:= []) of
        true -> ResMap;
        false ->
            Jkey = al_car(al_car(RemJobs)),
            xal_st_fail_queued(
                al_cdr(RemJobs),
                Reason,
                al_put(ResMap, Jkey, [-1, "", ("lean worker crashed: " ++ al_str(Reason))])
            )
    end.

%% Builds the live-worker PID membership set used to filter monitor `down` notices in xal-st-pool-loop.
xal_st_init_live(Pids, M) ->
    case (Pids =:= nil orelse Pids =:= []) of
        true -> M;
        false -> xal_st_init_live(al_cdr(Pids), al_put(M, al_car(Pids), true))
    end.

%% Coordinator loop collecting Lean worker results, dispatching queued jobs, and draining monitored actor `down` notices before exit.
% !caps: !actors
xal_st_pool_loop(RemJobs, Pending, Alive, ResMap, Active, Live) ->
    case ((Pending =< 0) andalso (Alive =< 0)) of
        true -> ResMap;
        false ->
            Msg = receive AlMsg_1 -> AlMsg_1 end,
            case ((is_list(Msg) andalso Msg =/= []) andalso (al_car(Msg) =:= down)) of
                true -> Wpid = al_nth(1, Msg),
                case (not maps:is_key(Wpid, Live)) of
                    true -> xal_st_pool_loop(RemJobs, Pending, Alive, ResMap, Active, Live);
                    false ->
                        Reason = al_nth(2, Msg),
                        Jkey = maps:get(Wpid, Active, nil),
                        Nlive = maps:remove(Wpid, Live),
                        Nalive = al_wrap((Alive - 1)),
                        case (Jkey =:= nil orelse Jkey =:= []) of
                            true -> xal_st_pool_loop(RemJobs, Pending, Nalive, ResMap, Active, Nlive);
                            false ->
                                Nactive = case maps:is_key(Wpid, Active) of
                                    true -> maps:remove(Wpid, Active);
                                    false -> Active
                                end,
                                Nrmap = al_put(ResMap, Jkey, [-1, "", ("lean worker crashed: " ++ al_str(Reason))]),
                                Npend = al_wrap((Pending - 1)),
                                case ((Npend =< 0) andalso (is_list(RemJobs) andalso RemJobs =/= [])) of
                                    true -> xal_st_pool_loop(nil, 0, Nalive, xal_st_fail_queued(RemJobs, Reason, Nrmap), Nactive, Nlive);
                                    false -> xal_st_pool_loop(RemJobs, Npend, Nalive, Nrmap, Nactive, Nlive)
                                end
                        end
                end;
                false -> case ((is_list(Msg) andalso Msg =/= []) andalso maps:is_key(al_nth(0, Msg), Live)) of
                    true -> Wpid_1 = al_nth(0, Msg),
                    Jkey_1 = al_nth(1, Msg),
                    Ex = al_nth(2, Msg),
                    Nactive_1 = case maps:is_key(Wpid_1, Active) of
                        true -> maps:remove(Wpid_1, Active);
                        false -> Active
                    end,
                    Nrmap_1 = al_put(ResMap, Jkey_1, Ex),
                    case (RemJobs =:= nil orelse RemJobs =:= []) of
                        true ->
                            (Wpid_1 ! nil),
                            xal_st_pool_loop(nil, al_wrap((Pending - 1)), Alive, Nrmap_1, Nactive_1, Live);
                        false ->
                            Njob = al_car(RemJobs),
                            Njkey = al_car(Njob),
                            (Wpid_1 ! Njob),
                            xal_st_pool_loop(al_cdr(RemJobs), Pending, Alive, Nrmap_1, al_put(Nactive_1, Wpid_1, Njkey), Live)
                    end;
                    false -> xal_st_pool_loop(RemJobs, Pending, Alive, ResMap, Active, Live)
                end
            end
    end.

%% Runs a batch of Lean kernel check files in parallel across up to `max-jobs` monitored worker actors.
% !caps: (!actors !exec !try)
xal_st_run_lean_pool(LeanBin, TmpDir, Jobs, MaxJobs, Threads, UsePre) ->
    case (Jobs =:= nil orelse Jobs =:= []) of
        true -> #{};
        false ->
            Nw = xal_min2(MaxJobs, xal_proper_list_len(Jobs)),
            Pids = xal_st_spawn_lean_workers(self(), LeanBin, TmpDir, Threads, UsePre, Nw, nil),
            Live0 = xal_st_init_live(Pids, #{}),
            {values, Rem, Pend, Active} = xal_st_dispatch_init(Pids, Jobs, 0, #{}),
            xal_st_pool_loop(Rem, Pend, Nw, #{}, Active, Live0)
    end.

%% Gathers all `(key path)` Lean execution jobs from prepared self-test suites tagged `'run`.
xal_st_collect_jobs(Preps, Acc) ->
    case (Preps =:= nil orelse Preps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Preps),
            case (al_at(P, 0) =:= run) of
                true -> xal_st_collect_jobs(al_cdr(Preps), xal_rev_append(al_at(P, 1), Acc));
                false -> xal_st_collect_jobs(al_cdr(Preps), Acc)
            end
    end.

%% Places handwritten kernel checks under the same arbitrary interpretation as the extracted program; a local
%% coercion lets them write UTF-8 string literals `.str "abc"` for the byte lists the model carries.
% local
% -spec xal_st_lean_model_scope(string()) -> string().
xal_st_lean_model_scope(ModName) ->
    ("\nset_option linter.unusedSectionVars false\n" ++ "local instance : Coe String (List UInt8) := ⟨" ++ ModName ++ ".aUtf8⟩\n" ++ "variable [" ++ ModName ++ ".AValModel]\n" ++ "local macro \"model_decide\" : tactic =>\n" ++ "  `(tactic| first | rfl | decide +kernel | (apply of_decide_eq_true; with_unfolding_all rfl))\n").

%% Prepares the core live-kernel self-test covering maps, pure-Int companions, mutual recursion, and algebraic laws.
% !caps: !fs
xal_st_prep_live(LeanBin, TmpDir, UsePre) ->
    case (LeanBin =:= nil orelse LeanBin =:= []) of
        true -> al_vec([skip]);
        false ->
            Src = ("(defun env-put (env k v) (if (symbolp k) (map-put env k v) env))\n" ++ "(defun env-get (env k) (if (symbolp k) (map-get env k) nil))\n" ++ "(defun poly-factored (a b c) (* a (+ b c)))\n" ++ "(defun poly-expanded (a b c) (+ (* a b) (* a c)))\n" ++ "(defun list-rev-acc (xs acc)\n" ++ "  (if (null xs) acc (list-rev-acc (cdr xs) (cons (car xs) acc))))\n" ++ "(defun list-rev (xs) (list-rev-acc xs nil))\n" ++ "(defun even-p (n) (if (<= n 0) t (odd-p (- n 1))))\n" ++ "(defun odd-p (n) (if (<= n 0) nil (even-p (- n 1))))\n" ++ "(bidi-law mul-distrib (x y z) (* x (+ y z)) (+ (* x y) (* x z)))\n" ++ "(law sub-add-cancel (x y) (- (+ x y) y) x)\n" ++ "(law car-cons (a b) (car (cons a b)) a)\n" ++ "(law cdr-cons (a b) (cdr (cons a b)) b)\n" ++ "(law append-nil-l (xs) (append nil xs) xs)\n" ++ "(law if-true (a b) (if t a b) a)\n"),
            Pres = xal_parse_lisp(Src),
            case al_null(al_car(Pres)) of
                true -> al_vec([done, nil, al_cdr(Pres)]);
                false ->
                    {values, Ok, LeanCode, Dcnt, Lcnt} = xal_translate_program_opts(al_cdr(Pres), "SelfTest", UsePre),
                    case (Ok =:= nil orelse Ok =:= []) of
                        true -> al_vec([done, nil, LeanCode]);
                        false ->
                            Lpath = (TmpDir ++ "/live.lean"),
                            ExtraChecks = ("\n-- Live kernel theorem checks on extracted defs\n" ++ "theorem st_poly_eq (a b c : Int) : SelfTest.poly_expanded_int a b c = SelfTest.poly_factored_int a b c := by\n" ++ "  simp [SelfTest.poly_expanded_int, SelfTest.poly_factored_int, Int.mul_add]\n" ++ "theorem st_env_same (env v : SelfTest.AVal) (s : String) : SelfTest.env_get (SelfTest.env_put env (.sym s) v) (.sym s) = v := by\n" ++ "  cases env <;> simp [SelfTest.env_get, SelfTest.env_put]\n" ++ "theorem st_even_4 : SelfTest.even_p 10 (.int 4) = SelfTest.aTrue := by rfl\n" ++ "theorem st_rev_123 : SelfTest.list_rev 10 (SelfTest.aList [.int 1, .int 2, .int 3]) = SelfTest.aList [.int 3, .int 2, .int 1] := by rfl\n" ++ "#print axioms SelfTest.law_mul_distrib\n" ++ "#print axioms SelfTest.law_sub_add_cancel\n" ++ "#print axioms SelfTest.law_car_cons\n" ++ "#print axioms st_poly_eq\n" ++ "#print axioms st_env_same\n"),
                            FullLean = (LeanCode ++ xal_st_lean_model_scope("SelfTest") ++ ExtraChecks),
                            NoSorrySrc = (not al_truthy(xal_str_contains_p(FullLean, "sorry"))),
                            write_file(Lpath, FullLean),
                            al_vec([run, [["live", Lpath]], al_vec([Lpath, Dcnt, Lcnt, NoSorrySrc])])
                    end
            end
    end.

%% Evaluates the Lean kernel output of the core live self-test and reports zero-sorry verification status.
% !caps: (!io !exec)
xal_st_finish_live(LeanBin, TmpDir, Prep, ResMap, UsePre) ->
    Tag = al_at(Prep, 0),
    case (Tag =:= skip) of
        true -> xal_st_skip("live-lean4-kernel");
        false -> case (Tag =:= done) of
            true -> xal_st_report("live-lean4-kernel", al_at(Prep, 1), al_at(Prep, 2));
            false -> St = al_at(Prep, 2),
            Lpath = al_at(St, 0),
            Dcnt = al_at(St, 1),
            Lcnt = al_at(St, 2),
            NoSorrySrc = al_at(St, 3),
            Ex = xal_st_get_lean_res(LeanBin, TmpDir, ResMap, "live", Lpath, UsePre),
            Rc = al_nth(0, Ex),
            Out = al_nth(1, Ex),
            Err = al_nth(2, Ex),
            NoSorryAx = xal_st_no_sorry_ax_p(Out, Err),
            Pass = case (Rc =:= 0) of
                true ->
                    case al_truthy(NoSorrySrc) of true -> NoSorryAx; false -> nil end;
                false -> nil
            end,
            xal_st_report(
                "live-lean4-kernel",
                Pass,
                case al_truthy(Pass) of
                    true -> ("exit=0 sorry=0 defuns=" ++ al_str(Dcnt) ++ " lean_lines=" ++ al_str(Lcnt) ++ " bin=" ++ LeanBin);
                    false -> ("rc=" ++ al_str(Rc) ++ " err=" ++ Err ++ " out=" ++ Out)
                end
            )
        end
    end.

%% Prepares the typed self-test covering structs, `fdiv`/`fmod`, fixnum wrapping, UTF-8 indexing, and map equality.
% !caps: !fs
xal_st_prep_typed(LeanBin, TmpDir, UsePre) ->
    case (LeanBin =:= nil orelse LeanBin =:= []) of
        true -> al_vec([skip]);
        false ->
            Src = ("(defstruct tseg (a tfpt) (b tfpt))\n" ++ "(defstruct tfpt (x f64) (y f64))\n" ++ "(defstruct tpoint (x i64) (y i64))\n" ++ "(defstruct tbox (val i64))\n" ++ "(struct tpair (fst i64) (snd i64))\n" ++ "(def nested-keys ()\n" ++ "  (let* ((k (map 'a 1 'b 2)) (other (map 'b 2 'a 1))\n" ++ "         (m (map k 7)) (updated (put m other 8)))\n" ++ "    (list (get m other) (has m other) (len updated) (get updated k)\n" ++ "          (len (del m other)) (length (member other (list k)))\n" ++ "          (cdr (assoc other (list (cons k 7)))))))\n" ++ "(defun tadd ((x i64) (y i64)) -> i64 (+ x y))\n" ++ "(defun tdiv ((a i64) (b i64)) -> i64 (requires (not (= b 0))) (/ a b))\n" ++ "(defun tmod ((a i64) (b i64)) -> i64 (requires (not (= b 0))) (mod a b))\n" ++ "(defun safe-div ((a i64) (b i64)) -> i64 (if (= b 0) 0 (/ a b)))\n" ++ "(defun tfxadd ((x i64) (y i64)) -> i64 (fx+ x y))\n" ++ "(defun tplet (x) (let ((x 1) (y x)) (+ x y)))\n" ++ "(defun tfpt-swap ((p tfpt)) -> tfpt (make-tfpt (tfpt-y p) (tfpt-x p)))\n" ++ "(defun tclamp ((x i64) (lo i64) (hi i64)) -> i64 (if (< x lo) lo (if (> x hi) hi x)))\n" ++ "(defun tin-range ((x i64) (lo i64) (hi i64)) -> bool (and (<= lo x) (<= x hi)))\n" ++ "(defun-local tpt-sum ((p tpoint)) -> i64 (tadd (tpoint-x p) (tpoint-y p)))\n" ++ "(def tpair-sum ((p tpair)) -> i64 (tadd (tpair-fst p) (tpair-snd p)))\n" ++ "(def- short-demo (s xs)\n" ++ "  (bind (a b) (values (len s) (byte s 0))\n" ++ "    (let* ((m0 (map \"k\" a))\n" ++ "           (m1 (put m0 \"b\" b))\n" ++ "           (m2 (del m1 \"b\"))\n" ++ "           (s1 (cat (sub s 0 2) (str (+ a (int 3))))))\n" ++ "      (if (has m2 \"k\")\n" ++ "        (list (get m2 \"k\") (at xs 0) (sym s1) (len (map)) (put xs 0 99))\n" ++ "        nil))))\n"),
            Pres = xal_parse_lisp(Src),
            case al_null(al_car(Pres)) of
                true -> al_vec([done, nil, al_cdr(Pres)]);
                false ->
                    {values, Ok, LeanCode, Dcnt, Lcnt} = xal_translate_program_opts(al_cdr(Pres), "TypedTest", UsePre),
                    case (Ok =:= nil orelse Ok =:= []) of
                        true -> al_vec([done, nil, LeanCode]);
                        false ->
                            Lpath = (TmpDir ++ "/typed.lean"),
                            HasDoc = xal_str_contains_p(LeanCode, "/-- Alien type: (x : Int) -> (y : Int) -> Int -/"),
                            HasStruct = xal_str_contains_p(LeanCode, "structure Tpoint where"),
                            HasBox = xal_str_contains_p(LeanCode, "structure Tbox where"),
                            HasPair = xal_str_contains_p(LeanCode, "structure Tpair where"),
                            ExtraChecks = ("\n-- Typed native Lean 4 kernel checks\n" ++ "example : TypedTest.Tpoint := { x := 3, y := 4 }\n" ++ "example : TypedTest.Tbox := { val := 42 }\n" ++ "example : TypedTest.Tpair := { fst := 1, snd := 2 }\n" ++ "theorem st_tadd_comm (x y : Int) : TypedTest.tadd_typed x y = TypedTest.tadd_typed y x := by\n" ++ "  simp [TypedTest.tadd_typed]; omega\n" ++ "theorem st_tclamp_bounds (x lo hi : Int) (h : lo <= hi) :\n" ++ "    lo <= TypedTest.tclamp_typed x lo hi ∧ TypedTest.tclamp_typed x lo hi <= hi := by\n" ++ "  simp [TypedTest.tclamp_typed]; split <;> (try split) <;> omega\n" ++ "theorem st_tin_range (x lo hi : Int) : TypedTest.tin_range_typed x lo hi = true <-> (lo <= x ∧ x <= hi) := by\n" ++ "  simp [TypedTest.tin_range_typed]\n" ++ "theorem st_tpoint_sum (a b : Int) (ha1 : -1152921504606846976 ≤ a) (ha2 : a ≤ 1152921504606846975) (hb1 : -1152921504606846976 ≤ b) (hb2 : b ≤ 1152921504606846975) (hs1 : -1152921504606846976 ≤ a + b) (hs2 : a + b ≤ 1152921504606846975) :\n" ++ "    TypedTest.tpt_sum (TypedTest.make_tpoint (.int a) (.int b)) = .int (a + b) := by\n" ++ "  have h1 : -9223372036854775808 ≤ a := by omega\n" ++ "  have h2 : a ≤ 9223372036854775807 := by omega\n" ++ "  have h3 : -9223372036854775808 ≤ b := by omega\n" ++ "  have h4 : b ≤ 9223372036854775807 := by omega\n" ++ "  simp [TypedTest.tpt_sum, TypedTest.tadd, ha1, ha2, hb1, hb2, hs1, hs2, h1, h2, h3, h4]\n" ++ "theorem st_tpair_sum (a b : Int) (ha1 : -1152921504606846976 ≤ a) (ha2 : a ≤ 1152921504606846975) (hb1 : -1152921504606846976 ≤ b) (hb2 : b ≤ 1152921504606846975) (hs1 : -1152921504606846976 ≤ a + b) (hs2 : a + b ≤ 1152921504606846975) :\n" ++ "    TypedTest.tpair_sum (TypedTest.make_tpair (.int a) (.int b)) = .int (a + b) := by\n" ++ "  have h1 : -9223372036854775808 ≤ a := by omega\n" ++ "  have h2 : a ≤ 9223372036854775807 := by omega\n" ++ "  have h3 : -9223372036854775808 ≤ b := by omega\n" ++ "  have h4 : b ≤ 9223372036854775807 := by omega\n" ++ "  simp [TypedTest.tpair_sum, TypedTest.tadd, ha1, ha2, hb1, hb2, hs1, hs2, h1, h2, h3, h4]\n" ++ "theorem st_short_demo :\n" ++ "    TypedTest.short_demo (.str \"ABC\") (.vec [.int 7]) =\n" ++ "      TypedTest.aList [.int 3, .int 7, .sym \"ab6\", .int 0, .vec [.int 99]] := by\n" ++ "  model_decide\n" ++ "theorem st_fdiv_neg : TypedTest.tdiv_typed 7 (-2) = -4 ∧ TypedTest.tmod_typed 7 (-2) = -1 := by model_decide\n" ++ "theorem st_safe_div : TypedTest.safe_div_typed 7 (-2) = -4 ∧ TypedTest.safe_div_typed 7 0 = 0 := by model_decide\n" ++ "theorem st_div0_err : TypedTest.aDiv (.int 7) (.int 0) = .err \"div0\" ∧ TypedTest.aMod (.int 7) (.int 0) = .err \"div0\" ∧ TypedTest.aFxDiv (.int 7) (.int 0) = .err \"div0\" ∧ TypedTest.aFxMod (.int 7) (.int 0) = .err \"div0\" := by model_decide\n" ++ "theorem st_i64vec_disjoint : TypedTest.aI64VecP (.vec [.str \"a\"]) = .nil ∧ TypedTest.aVecP (TypedTest.aI64VecMake (.int 2) (.int 0)) = .nil ∧ TypedTest.aI64VecP (TypedTest.aI64VecMake (.int 2) (.int 0)) = TypedTest.aTrue := by model_decide\n" ++ "theorem st_neg_idx_set : TypedTest.aVecSet (.vec [.int 1, .int 2]) (.int (-1)) (.int 9) = .vec [.int 1, .int 9] ∧ TypedTest.aI64VecRef (TypedTest.aI64VecSet (TypedTest.aI64VecMake (.int 3) (.int 1)) (.int (-1)) (.int 7)) (.int (-1)) = .int 7 := by model_decide\n" ++ "theorem st_i64vec_sum_exact : TypedTest.aI64VecSum (TypedTest.aI64VecFromList (TypedTest.aList [.int 1152921504606846975, .int 1])) = .int 1152921504606846976 := by model_decide\n" ++ "open TypedTest in\n" ++ "theorem st_f32_int_single_round :\n" ++ "    aValToF32Bits (.int 9007199791611904) = 1509949440 ∧\n" ++ "    aValToF32Bits (.int (-9007199791611905)) = 3657433089 ∧\n" ++ "    aPut (aF32VecMake (.int 1) (.int 0)) (.int 0) (.int 9007199791611905) = .f32vec [1509949441] := by model_decide\n" ++ "theorem st_utf8_bytes : TypedTest.aLen (.str \"\\u00e9\") = .int 2 ∧ TypedTest.aCharCodeAt (.str \"\\u00e9\") (.int 0) = .int 195 ∧ TypedTest.aCharCodeAt (.str \"\\u00e9\") (.int 1) = .int 169 ∧ TypedTest.aCharCodeAt (.str \"\\u00e9\") (.int (-1)) = .int 169 ∧ TypedTest.aSubstring (.str \"\\u00e9a\") (.int 0) (.int 2) = .str \"\\u00e9\" := by model_decide\n" ++ "theorem st_eq_heap_err : TypedTest.aEq (.pair (.int 1) (.int 2)) (.pair (.int 1) (.int 2)) = .err \"eq-heap\" ∧ TypedTest.aEq (.int 1152921504606846976) (.int 1152921504606846976) = .err \"eq-bigint\" ∧ TypedTest.aEqual (.pair (.int 1) (.int 2)) (.pair (.int 1) (.int 2)) = TypedTest.aTrue := by simp\n" ++ "theorem st_map_eq_order : TypedTest.aEqual (TypedTest.aMapPut (TypedTest.aMapPut TypedTest.aMapEmpty (.sym \"a\") (.int 1)) (.sym \"b\") (.int 2)) (TypedTest.aMapPut (TypedTest.aMapPut TypedTest.aMapEmpty (.sym \"b\") (.int 2)) (.sym \"a\") (.int 1)) = TypedTest.aTrue := by simp\n" ++ "open TypedTest in\n" ++ "theorem st_extracted_nested_keys : nested_keys = aList [.int 7, aTrue, .int 1, .int 8, .int 0, .int 1, .int 7] := by simp [nested_keys]\n" ++ "#print axioms st_extracted_nested_keys\n" ++ "theorem st_fx_bigint_err : TypedTest.aFxAdd (.int 1152921504606846976) (.int 0) = .err \"not-fixnum\" ∧ TypedTest.aFxLt (.int 1152921504606846976) (.int 0) = .err \"not-fixnum\" := by model_decide\n" ++ "theorem st_fx_wrap : TypedTest.tfxadd_typed 1152921504606846975 1 = -1152921504606846976 := by model_decide\n" ++ "theorem st_plet_par : TypedTest.tplet_int 10 = 11 := by rfl\n" ++ "theorem st_at_str_byte : TypedTest.aAt (.str \"ABC\") (.int 0) = .int 65 ∧ TypedTest.aAt (.str \"ABC\") (.int (-1)) = .int 67 := by model_decide\n" ++ "theorem st_map_overwrite_len : TypedTest.aMapLen (TypedTest.aMapPut (TypedTest.aMapPut TypedTest.aMapEmpty (.str \"k\") (.int 1)) (.str \"k\") (.int 2)) = .int 1 := by model_decide\n" ++ "#print axioms st_tadd_comm\n" ++ "#print axioms st_tclamp_bounds\n" ++ "#print axioms st_tpoint_sum\n" ++ "#print axioms st_tpair_sum\n" ++ "#print axioms st_short_demo\n" ++ "#print axioms st_fdiv_neg\n" ++ "#print axioms st_safe_div\n" ++ "#print axioms st_div0_err\n" ++ "#print axioms st_i64vec_disjoint\n" ++ "#print axioms st_neg_idx_set\n" ++ "#print axioms st_i64vec_sum_exact\n" ++ "#print axioms st_f32_int_single_round\n" ++ "#print axioms st_utf8_bytes\n" ++ "#print axioms st_eq_heap_err\n" ++ "#print axioms st_map_eq_order\n" ++ "#print axioms st_fx_bigint_err\n" ++ "#print axioms st_fx_wrap\n" ++ "#print axioms st_plet_par\n" ++ "#print axioms st_at_str_byte\n" ++ "#print axioms st_map_overwrite_len\n"),
                            FullLean = (LeanCode ++ xal_st_lean_model_scope("TypedTest") ++ ExtraChecks),
                            NoSorrySrc = (not al_truthy(xal_str_contains_p(FullLean, "sorry"))),
                            write_file(Lpath, FullLean),
                            al_vec([
                                run,
                                [["typed", Lpath]],
                                al_vec([Lpath, Dcnt, Lcnt, HasDoc, HasStruct, HasBox, HasPair, NoSorrySrc])
                            ])
                    end
            end
    end.

%% Verifies Lean kernel acceptance, emitted doc/structure signatures, and zero-sorry status for the typed suite.
% !caps: (!io !exec)
xal_st_finish_typed(LeanBin, TmpDir, Prep, ResMap, UsePre) ->
    Tag = al_at(Prep, 0),
    case (Tag =:= skip) of
        true -> xal_st_skip("typed-lean4-kernel");
        false -> case (Tag =:= done) of
            true -> xal_st_report("typed-lean4-kernel", al_at(Prep, 1), al_at(Prep, 2));
            false -> St = al_at(Prep, 2),
            Lpath = al_at(St, 0),
            Dcnt = al_at(St, 1),
            Lcnt = al_at(St, 2),
            HasDoc = al_at(St, 3),
            HasStruct = al_at(St, 4),
            HasBox = al_at(St, 5),
            HasPair = al_at(St, 6),
            NoSorrySrc = al_at(St, 7),
            Ex = xal_st_get_lean_res(LeanBin, TmpDir, ResMap, "typed", Lpath, UsePre),
            Rc = al_nth(0, Ex),
            Out = al_nth(1, Ex),
            Err = al_nth(2, Ex),
            NoSorryAx = xal_st_no_sorry_ax_p(Out, Err),
            Pass = case (Rc =:= 0) of
                true ->
                    case al_truthy(HasDoc) of
                        true ->
                            case al_truthy(HasStruct) of
                                true ->
                                    case al_truthy(HasBox) of
                                        true ->
                                            case al_truthy(HasPair) of
                                                true ->
                                                    case al_truthy(NoSorrySrc) of true -> NoSorryAx; false -> nil end;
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
            xal_st_report(
                "typed-lean4-kernel",
                Pass,
                case al_truthy(Pass) of
                    true -> ("exit=0 sorry=0 typed_defuns=" ++ al_str(Dcnt) ++ " lean_lines=" ++ al_str(Lcnt));
                    false ->
                        ("rc=" ++ al_str(Rc) ++ " has_doc=" ++ case al_truthy(HasDoc) of
                    true -> "t";
                    false -> "nil"
                end ++ " has_struct=" ++ case al_truthy(HasStruct) of
                    true -> "t";
                    false -> "nil"
                end ++ " has_box=" ++ case al_truthy(HasBox) of
                    true -> "t";
                    false -> "nil"
                end ++ " has_pair=" ++ case al_truthy(HasPair) of
                    true -> "t";
                    false -> "nil"
                end ++ " err=" ++ Err ++ " out=" ++ Out)
                end
            )
        end
    end.

%% Prepares the contract auto-proof self-test covering 11 `requires`/`ensures` theorems over ints, lists, and `i64-vec`.
% !caps: !fs
xal_st_prep_contracts(LeanBin, TmpDir, UsePre) ->
    case (LeanBin =:= nil orelse LeanBin =:= []) of
        true -> al_vec([skip]);
        false ->
            Src = ("(def clamp ((x i64) (lo i64) (hi i64)) -> i64\n" ++ "  (requires (<= lo hi))\n" ++ "  (ensures (and (>= result lo) (<= result hi)))\n" ++ "  (if (< x lo) lo (if (> x hi) hi x)))\n" ++ "(def abs-val ((x i64)) -> i64\n" ++ "  (ensures (>= result 0))\n" ++ "  (if (< x 0) (- 0 x) x))\n" ++ "(def max2 ((a i64) (b i64)) -> i64\n" ++ "  (ensures (and (>= result a) (>= result b)))\n" ++ "  (if (>= a b) a b))\n" ++ "(def half-nonneg ((n i64)) -> i64\n" ++ "  (requires (>= n 0))\n" ++ "  (ensures (>= result 0))\n" ++ "  (/ n 2))\n" ++ "(def plet-contract ((x i64)) -> i64\n" ++ "  (ensures (= result (let ((x 1) (y x)) (+ x y))))\n" ++ "  (let ((x 1) (y x)) (+ x y)))\n" ++ "(def sum-pos ((v i64-vec)) -> i64\n" ++ "  (ensures (>= (i64-vec-len v) 0))\n" ++ "  (i64-vec-sum v))\n" ++ "(def make-len ((n i64)) -> i64\n" ++ "  (requires (and (>= n 0) (<= n 33554432)))\n" ++ "  (ensures (= result n))\n" ++ "  (i64-vec-len (i64-vec-make n 7)))\n" ++ "(def set-len ((v i64-vec) (i i64) (x i64)) -> i64\n" ++ "  (requires (and (>= i 0) (< i (i64-vec-len v))))\n" ++ "  (ensures (= result (i64-vec-len v)))\n" ++ "  (i64-vec-len (i64-vec-set v i x)))\n" ++ "(def ref-set-same ((v i64-vec) (x i64)) -> i64\n" ++ "  (requires (> (i64-vec-len v) 0))\n" ++ "  (ensures (= result x))\n" ++ "  (i64-vec-ref (i64-vec-set v 0 x) 0))\n" ++ "(def list-nonneg ((xs (list i64))) -> i64\n" ++ "  (ensures (>= result 0))\n" ++ "  (length xs))\n" ++ "(def list-empty-len ((xs (list i64))) -> i64\n" ++ "  (requires (null xs))\n" ++ "  (ensures (= result 0))\n" ++ "  (len xs))\n" ++ "(def vec-smoke ((xs i64-vec) (_fv f64-vec)) -> i64\n" ++ "  (+ (i64-vec-len xs) (i64-vec-sum xs)))\n" ++ "(def vec-ops-smoke ()\n" ++ "  (let* ((v0 (i64-vec-make 3 9223372036854775807))\n" ++ "         (v1 (i64-vec-set v0 1 -9223372036854775808))\n" ++ "         (v2 (i64-vec-from-list '(1 -9223372036854775808 9223372036854775807))))\n" ++ "    (list (i64-vecp v1) (i64-vec-ref v1 1) (i64-vec-sum v2))))\n"),
            Pres = xal_parse_lisp(Src),
            case al_null(al_car(Pres)) of
                true -> al_vec([done, nil, al_cdr(Pres)]);
                false ->
                    {values, Ok, LeanCode, Dcnt, Lcnt} = xal_translate_program_opts(al_cdr(Pres), "ContractsTest", UsePre),
                    case (Ok =:= nil orelse Ok =:= []) of
                        true -> al_vec([done, nil, LeanCode]);
                        false ->
                            Lpath = (TmpDir ++ "/contracts.lean"),
                            HasClamp = xal_str_contains_p(LeanCode, "theorem clamp_spec"),
                            HasAbs = xal_str_contains_p(LeanCode, "theorem abs_val_spec"),
                            HasMax2 = xal_str_contains_p(LeanCode, "theorem max2_spec"),
                            HasHalf = xal_str_contains_p(LeanCode, "theorem half_nonneg_spec"),
                            HasPlet = xal_str_contains_p(LeanCode, "theorem plet_contract_spec"),
                            HasSumpos = xal_str_contains_p(LeanCode, "theorem sum_pos_spec"),
                            HasMakelen = xal_str_contains_p(LeanCode, "theorem make_len_spec"),
                            HasSetlen = xal_str_contains_p(LeanCode, "theorem set_len_spec"),
                            HasRefset = xal_str_contains_p(LeanCode, "theorem ref_set_same_spec"),
                            HasListnn = xal_str_contains_p(LeanCode, "theorem list_nonneg_spec"),
                            HasListemp = xal_str_contains_p(LeanCode, "theorem list_empty_len_spec"),
                            HasAxioms = xal_str_contains_p(LeanCode, "#print axioms clamp_spec"),
                            ExtraChecks = ("\n-- Contract auto-proof axiom verification\n" ++ "#print axioms ContractsTest.clamp_spec\n" ++ "#print axioms ContractsTest.abs_val_spec\n" ++ "#print axioms ContractsTest.max2_spec\n" ++ "#print axioms ContractsTest.half_nonneg_spec\n" ++ "#print axioms ContractsTest.plet_contract_spec\n" ++ "#print axioms ContractsTest.sum_pos_spec\n" ++ "#print axioms ContractsTest.make_len_spec\n" ++ "#print axioms ContractsTest.set_len_spec\n" ++ "#print axioms ContractsTest.ref_set_same_spec\n" ++ "#print axioms ContractsTest.list_nonneg_spec\n" ++ "#print axioms ContractsTest.list_empty_len_spec\n" ++ "theorem st_vec_smoke : ContractsTest.vec_smoke (ContractsTest.aI64VecFromList (ContractsTest.aList [.int 1, .int 2, .int 3])) (.f64vec []) = .int 9 := by rfl\n"),
                            FullLean = (LeanCode ++ xal_st_lean_model_scope("ContractsTest") ++ ExtraChecks),
                            NoSorrySrc = (not al_truthy(xal_str_contains_p(FullLean, "sorry"))),
                            write_file(Lpath, FullLean),
                            al_vec([
                                run,
                                [["contracts", Lpath]],
                                al_vec([
                                    Lpath,
                                    Dcnt,
                                    Lcnt,
                                    HasClamp,
                                    HasAbs,
                                    HasMax2,
                                    HasHalf,
                                    HasPlet,
                                    HasSumpos,
                                    HasMakelen,
                                    HasSetlen,
                                    HasRefset,
                                    HasListnn,
                                    HasListemp,
                                    HasAxioms,
                                    NoSorrySrc
                                ])
                            ])
                    end
            end
    end.

%% Verifies all 11 auto-proved `_spec` theorems pass Lean with zero `sorryAx` and zero warnings.
% !caps: (!io !exec)
xal_st_finish_contracts(LeanBin, TmpDir, Prep, ResMap, UsePre) ->
    Tag = al_at(Prep, 0),
    case (Tag =:= skip) of
        true -> xal_st_skip("contracts-lean4-auto-proof");
        false -> case (Tag =:= done) of
            true -> xal_st_report("contracts-lean4-auto-proof", al_at(Prep, 1), al_at(Prep, 2));
            false -> St = al_at(Prep, 2),
            Lpath = al_at(St, 0),
            Dcnt = al_at(St, 1),
            Lcnt = al_at(St, 2),
            HasClamp = al_at(St, 3),
            HasAbs = al_at(St, 4),
            HasMax2 = al_at(St, 5),
            HasHalf = al_at(St, 6),
            HasPlet = al_at(St, 7),
            HasSumpos = al_at(St, 8),
            HasMakelen = al_at(St, 9),
            HasSetlen = al_at(St, 10),
            HasRefset = al_at(St, 11),
            HasListnn = al_at(St, 12),
            HasListemp = al_at(St, 13),
            HasAxioms = al_at(St, 14),
            NoSorrySrc = al_at(St, 15),
            Ex = xal_st_get_lean_res(LeanBin, TmpDir, ResMap, "contracts", Lpath, UsePre),
            Rc = al_nth(0, Ex),
            Out = al_nth(1, Ex),
            Err = al_nth(2, Ex),
            NoSorryAx = xal_st_no_sorry_ax_p(Out, Err),
            NoWarn = xal_st_no_warn_p(Out, Err),
            Pass = case (Rc =:= 0) of
                true ->
                    case al_truthy(HasClamp) of
                        true ->
                            case al_truthy(HasAbs) of
                                true ->
                                    case al_truthy(HasMax2) of
                                        true ->
                                            case al_truthy(HasHalf) of
                                                true ->
                                                    case al_truthy(HasPlet) of
                                                        true ->
                                                            case al_truthy(HasSumpos) of
                                                                true ->
                                                                    case al_truthy(HasMakelen) of
                                                                        true ->
                                                                            case al_truthy(HasSetlen) of
                                                                                true ->
                                                                                    case al_truthy(HasRefset) of
                                                                                        true ->
                                                                                            case al_truthy(HasListnn) of
                                                                                                true ->
                                                                                                    case al_truthy(HasListemp) of
                                                                                                        true ->
                                                                                                            case al_truthy(HasAxioms) of
                                                                                                                true ->
                                                                                                                    case al_truthy(NoSorrySrc) of
                                                                                                                        true ->
                                                                                                                            case al_truthy(NoSorryAx) of true -> NoWarn; false -> nil end;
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
            xal_st_report(
                "contracts-lean4-auto-proof",
                Pass,
                case al_truthy(Pass) of
                    true -> ("exit=0 sorry=0 theorems=11 defuns=" ++ al_str(Dcnt) ++ " lean_lines=" ++ al_str(Lcnt));
                    false ->
                        ("rc=" ++ al_str(Rc) ++ " clamp=" ++ case al_truthy(HasClamp) of
                    true -> "t";
                    false -> "nil"
                end ++ " abs=" ++ case al_truthy(HasAbs) of
                    true -> "t";
                    false -> "nil"
                end ++ " max2=" ++ case al_truthy(HasMax2) of
                    true -> "t";
                    false -> "nil"
                end ++ " half=" ++ case al_truthy(HasHalf) of
                    true -> "t";
                    false -> "nil"
                end ++ " plet=" ++ case al_truthy(HasPlet) of
                    true -> "t";
                    false -> "nil"
                end ++ " sumpos=" ++ case al_truthy(HasSumpos) of
                    true -> "t";
                    false -> "nil"
                end ++ " makelen=" ++ case al_truthy(HasMakelen) of
                    true -> "t";
                    false -> "nil"
                end ++ " setlen=" ++ case al_truthy(HasSetlen) of
                    true -> "t";
                    false -> "nil"
                end ++ " refset=" ++ case al_truthy(HasRefset) of
                    true -> "t";
                    false -> "nil"
                end ++ " listnn=" ++ case al_truthy(HasListnn) of
                    true -> "t";
                    false -> "nil"
                end ++ " listemp=" ++ case al_truthy(HasListemp) of
                    true -> "t";
                    false -> "nil"
                end ++ " axioms=" ++ case al_truthy(HasAxioms) of
                    true -> "t";
                    false -> "nil"
                end ++ " no_sorry=" ++ case al_truthy(NoSorrySrc) of
                    true -> "t";
                    false -> "nil"
                end ++ " no_warn=" ++ case al_truthy(NoWarn) of
                    true -> "t";
                    false -> "nil"
                end ++ " err=" ++ Err ++ " out=" ++ Out)
                end
            )
        end
    end.

%% Prepares the inductive ADT self-test verifying `Expr` emission, structural recursion, `t`/`else` wildcards, and `_spec`.
% !caps: !fs
xal_st_prep_adt(LeanBin, TmpDir, UsePre) ->
    case (LeanBin =:= nil orelse LeanBin =:= []) of
        true -> al_vec([skip]);
        false ->
            Src = ("(data Expr (Lit (n i64)) (Add (a Expr) (b Expr)))\n" ++ "(def eval-expr ((e Expr)) -> i64\n" ++ "  (match e\n" ++ "    ((Lit n) n)\n" ++ "    ((Add a b) (+ (eval-expr a) (eval-expr b)))))\n" ++ "(def size-expr ((e Expr)) -> i64\n" ++ "  (ensures (>= result 1))\n" ++ "  (match e\n" ++ "    ((Lit _) 1)\n" ++ "    ((Add a b) (+ 1 (+ (size-expr a) (size-expr b))))))\n" ++ "(def is-lit ((e Expr)) -> i64\n" ++ "  (match e\n" ++ "    ((Lit _) 1)\n" ++ "    (t 0)))\n" ++ "(def is-add ((e Expr)) -> i64\n" ++ "  (match e\n" ++ "    ((Add _ _) 1)\n" ++ "    (else 0)))\n" ++ "(def sample-expr () -> Expr\n" ++ "  (Add (Lit 2) (Lit 3)))\n"),
            Pres = xal_parse_lisp(Src),
            case al_null(al_car(Pres)) of
                true -> al_vec([done, nil, al_cdr(Pres)]);
                false ->
                    {values, Ok, LeanCode, Dcnt, Lcnt} = xal_translate_program_opts(al_cdr(Pres), "AdtTest", UsePre),
                    case (Ok =:= nil orelse Ok =:= []) of
                        true -> al_vec([done, nil, LeanCode]);
                        false ->
                            Lpath = (TmpDir ++ "/adt.lean"),
                            HasInd = xal_str_contains_p(LeanCode, "inductive Expr"),
                            HasEval = xal_str_contains_p(LeanCode, "def eval_expr_typed"),
                            HasSpec = xal_str_contains_p(LeanCode, "theorem size_expr_spec"),
                            ExtraChecks = ("\n-- Live ADT inductive + structural induction kernel checks\n" ++ "theorem st_eval_expr_typed : AdtTest.eval_expr_typed AdtTest.sample_expr_typed = 5 := by rfl\n" ++ "theorem st_eval_expr_aval : AdtTest.eval_expr 10 AdtTest.sample_expr = .int 5 := by rfl\n" ++ "theorem st_size_expr_typed : AdtTest.size_expr_typed (.add (.lit 1) (.add (.lit 2) (.lit 3))) = 5 := by rfl\n" ++ "theorem st_wild_t : AdtTest.is_lit_typed AdtTest.sample_expr_typed = 0 ∧ AdtTest.is_lit AdtTest.sample_expr = .int 0 := by model_decide\n" ++ "theorem st_wild_else : AdtTest.is_add_typed (.lit 9) = 0 ∧ AdtTest.is_add (.vec [.err \"__data_4:expr:lit\", .int 9]) = .int 0 := by model_decide\n" ++ "#print axioms AdtTest.size_expr_spec\n" ++ "#print axioms st_eval_expr_typed\n" ++ "#print axioms st_eval_expr_aval\n" ++ "#print axioms st_wild_t\n" ++ "#print axioms st_wild_else\n"),
                            FullLean = (LeanCode ++ xal_st_lean_model_scope("AdtTest") ++ ExtraChecks),
                            NoSorrySrc = (not al_truthy(xal_str_contains_p(FullLean, "sorry"))),
                            write_file(Lpath, FullLean),
                            al_vec([run, [["adt", Lpath]], al_vec([Lpath, Dcnt, Lcnt, HasInd, HasEval, HasSpec, NoSorrySrc])])
                    end
            end
    end.

%% Verifies Lean kernel acceptance and zero-sorry proofs for the inductive ADT self-test.
% !caps: (!io !exec)
xal_st_finish_adt(LeanBin, TmpDir, Prep, ResMap, UsePre) ->
    Tag = al_at(Prep, 0),
    case (Tag =:= skip) of
        true -> xal_st_skip("adt-inductive-lean4");
        false -> case (Tag =:= done) of
            true -> xal_st_report("adt-inductive-lean4", al_at(Prep, 1), al_at(Prep, 2));
            false -> St = al_at(Prep, 2),
            Lpath = al_at(St, 0),
            Dcnt = al_at(St, 1),
            Lcnt = al_at(St, 2),
            HasInd = al_at(St, 3),
            HasEval = al_at(St, 4),
            HasSpec = al_at(St, 5),
            NoSorrySrc = al_at(St, 6),
            Ex = xal_st_get_lean_res(LeanBin, TmpDir, ResMap, "adt", Lpath, UsePre),
            Rc = al_nth(0, Ex),
            Out = al_nth(1, Ex),
            Err = al_nth(2, Ex),
            NoSorryAx = xal_st_no_sorry_ax_p(Out, Err),
            Pass = case (Rc =:= 0) of
                true ->
                    case al_truthy(HasInd) of
                        true ->
                            case al_truthy(HasEval) of
                                true ->
                                    case al_truthy(HasSpec) of
                                        true ->
                                            case al_truthy(NoSorrySrc) of true -> NoSorryAx; false -> nil end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            xal_st_report(
                "adt-inductive-lean4",
                Pass,
                case al_truthy(Pass) of
                    true -> ("exit=0 sorry=0 inductive=Expr defuns=" ++ al_str(Dcnt) ++ " lean_lines=" ++ al_str(Lcnt));
                    false ->
                        ("rc=" ++ al_str(Rc) ++ " ind=" ++ case al_truthy(HasInd) of
                    true -> "t";
                    false -> "nil"
                end ++ " eval=" ++ case al_truthy(HasEval) of
                    true -> "t";
                    false -> "nil"
                end ++ " spec=" ++ case al_truthy(HasSpec) of
                    true -> "t";
                    false -> "nil"
                end ++ " no_sorry=" ++ case al_truthy(NoSorrySrc) of
                    true -> "t";
                    false -> "nil"
                end ++ " err=" ++ Err ++ " out=" ++ Out)
                end
            )
        end
    end.

%% Prepares the `decreases` self-test with valid `termination_by`/`fun_induction` proofs plus a non-terminating negative.
% !caps: !fs
xal_st_prep_decreases(LeanBin, TmpDir, UsePre) ->
    case (LeanBin =:= nil orelse LeanBin =:= []) of
        true -> al_vec([skip]);
        false ->
            Src = ("(def sum-to ((n i64)) -> i64\n" ++ "  (requires (>= n 0))\n" ++ "  (decreases n)\n" ++ "  (ensures (>= result 0))\n" ++ "  (if (= n 0) 0 (+ n (sum-to (- n 1)))))\n" ++ "(def double-down ((n i64)) -> i64\n" ++ "  (requires (>= n 0))\n" ++ "  (decreases n)\n" ++ "  (ensures (= result (* 2 n)))\n" ++ "  (if (<= n 0) 0 (+ 2 (double-down (- n 1)))))\n" ++ "(def fact ((n i64)) -> i64\n" ++ "  (requires (>= n 0))\n" ++ "  (decreases n)\n" ++ "  (ensures (>= result 1))\n" ++ "  (if (<= n 0) 1 (* n (fact (- n 1)))))\n"),
            BuggySrc = ("(def buggy-rec ((n i64)) -> i64\n" ++ "  (requires (>= n 0))\n" ++ "  (decreases n)\n" ++ "  (ensures (>= result 0))\n" ++ "  (if (= n 0) 0 (+ n (buggy-rec (- n 2)))))\n"),
            Pres = xal_parse_lisp(Src),
            Bpres = xal_parse_lisp(BuggySrc),
            case (al_null(al_car(Pres)) orelse al_null(al_car(Bpres))) of
                true ->
                    al_vec([
                        done,
                        nil,
                        case al_null(al_car(Pres)) of
                            true -> al_cdr(Pres);
                            false -> al_cdr(Bpres)
                        end
                    ]);
                false ->
                    {values, Ok, LeanCode, Dcnt, Lcnt} = xal_translate_program_opts(al_cdr(Pres), "DecTest", UsePre),
                    case (Ok =:= nil orelse Ok =:= []) of
                        true -> al_vec([done, nil, LeanCode]);
                        false ->
                            {values, Bok, BleanCode, _Bdc, _Blc} = xal_translate_program_opts(al_cdr(Bpres), "BuggyTest", UsePre),
                            case (Bok =:= nil orelse Bok =:= []) of
                                true -> al_vec([done, nil, BleanCode]);
                                false ->
                                    Lpath = (TmpDir ++ "/decreases.lean"),
                                    Bpath = (TmpDir ++ "/decreases_invalid.lean"),
                                    HasTerm = xal_str_contains_p(LeanCode, "termination_by"),
                                    HasSum = xal_str_contains_p(LeanCode, "theorem sum_to_spec"),
                                    HasDbl = xal_str_contains_p(LeanCode, "theorem double_down_spec"),
                                    HasFact = xal_str_contains_p(LeanCode, "theorem fact_spec"),
                                    ExtraChecks = ("\n-- Live recursive termination_by + fun_induction kernel checks\n" ++ "theorem st_sum_to_5 : DecTest.sum_to_typed 5 = 15 := by simp [DecTest.sum_to_typed]\n" ++ "theorem st_double_down_4 : DecTest.double_down_typed 4 = 8 := by simp [DecTest.double_down_typed]\n" ++ "theorem st_fact_5 : DecTest.fact_typed 5 = 120 := by simp [DecTest.fact_typed]\n" ++ "#print axioms DecTest.sum_to_spec\n" ++ "#print axioms DecTest.double_down_spec\n" ++ "#print axioms DecTest.fact_spec\n"),
                                    FullLean = (LeanCode ++ xal_st_lean_model_scope("DecTest") ++ ExtraChecks),
                                    NoSorrySrc = (not al_truthy(xal_str_contains_p(FullLean, "sorry"))),
                                    write_file(Lpath, FullLean),
                                    write_file(Bpath, BleanCode),
                                    al_vec([
                                        run,
                                        [["decreases", Lpath], ["decreases_invalid", Bpath]],
                                        al_vec([Lpath, Bpath, Dcnt, Lcnt, HasTerm, HasSum, HasDbl, HasFact, NoSorrySrc])
                                    ])
                            end
                    end
            end
    end.

%% Verifies that valid `decreases` proofs pass Lean and that the non-terminating negative is rejected by the kernel.
% !caps: (!io !exec)
xal_st_finish_decreases(LeanBin, TmpDir, Prep, ResMap, UsePre) ->
    Tag = al_at(Prep, 0),
    case (Tag =:= skip) of
        true -> xal_st_skip("recursive-decreases-lean4");
        false -> case (Tag =:= done) of
            true -> xal_st_report("recursive-decreases-lean4", al_at(Prep, 1), al_at(Prep, 2));
            false -> St = al_at(Prep, 2),
            Lpath = al_at(St, 0),
            Bpath = al_at(St, 1),
            Dcnt = al_at(St, 2),
            Lcnt = al_at(St, 3),
            HasTerm = al_at(St, 4),
            HasSum = al_at(St, 5),
            HasDbl = al_at(St, 6),
            HasFact = al_at(St, 7),
            NoSorrySrc = al_at(St, 8),
            Ex = xal_st_get_lean_res(LeanBin, TmpDir, ResMap, "decreases", Lpath, UsePre),
            Rc = al_nth(0, Ex),
            Out = al_nth(1, Ex),
            Err = al_nth(2, Ex),
            Bex = xal_st_get_lean_res(LeanBin, TmpDir, ResMap, "decreases_invalid", Bpath, UsePre),
            Brc = al_nth(0, Bex),
            Bdiag = (al_nth(1, Bex) ++ "\n" ++ al_nth(2, Bex)),
            BuggyRejected = case (Brc =:= 1) of
                true ->
                    case al_truthy(xal_str_contains_p(Bdiag, "could not synthesize default value for parameter '_h_req0'")) of
                        true ->
                            (not al_null(xal_st_err_lines(Bdiag)));
                        false -> nil
                    end;
                false -> nil
            end,
            NoSorryAx = xal_st_no_sorry_ax_p(Out, Err),
            Pass = case (Rc =:= 0) of
                true ->
                    case al_truthy(HasTerm) of
                        true ->
                            case al_truthy(HasSum) of
                                true ->
                                    case al_truthy(HasDbl) of
                                        true ->
                                            case al_truthy(HasFact) of
                                                true ->
                                                    case al_truthy(NoSorrySrc) of
                                                        true ->
                                                            case al_truthy(NoSorryAx) of true -> BuggyRejected; false -> nil end;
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
            xal_st_report(
                "recursive-decreases-lean4",
                Pass,
                case al_truthy(Pass) of
                    true -> ("exit=0 sorry=0 theorems=3 buggy_rejected=t defuns=" ++ al_str(Dcnt) ++ " lean_lines=" ++ al_str(Lcnt));
                    false ->
                        ("rc=" ++ al_str(Rc) ++ " brc=" ++ al_str(Brc) ++ " term=" ++ case al_truthy(HasTerm) of
                    true -> "t";
                    false -> "nil"
                end ++ " sum=" ++ case al_truthy(HasSum) of
                    true -> "t";
                    false -> "nil"
                end ++ " dbl=" ++ case al_truthy(HasDbl) of
                    true -> "t";
                    false -> "nil"
                end ++ " fact=" ++ case al_truthy(HasFact) of
                    true -> "t";
                    false -> "nil"
                end ++ " no_sorry=" ++ case al_truthy(NoSorrySrc) of
                    true -> "t";
                    false -> "nil"
                end ++ " err=" ++ Err ++ " out=" ++ Out)
                end
            )
        end
    end.

%% Build the positive hardening fixture used for both unboxed and AVal kernel checks.
% local
% -spec xal_st_hardening_positive_src() -> string().
xal_st_hardening_positive_src() ->
    ("(data Option (NoneV) (SomeV (x i64)))\n" ++ "(def unwrap-or ((o Option) (d i64)) -> i64\n" ++ "  (match o (NoneV d) ((SomeV v) v)))\n" ++ "(def nonrec-inc ((n i64)) -> i64\n" ++ "  (requires (>= n 0))\n" ++ "  (ensures (>= result 1))\n" ++ "  (+ n 1))\n" ++ "(def call-nonrec ((x i64)) -> i64\n" ++ "  (if (>= x 0) (nonrec-inc x) 0))\n" ++ "(def mb ((x i64)) -> i64\n" ++ "  (ensures (>= result 0))\n" ++ "  (match (< x 1) (nil 0) (t 1)))\n" ++ "(def mb-aval (b)\n" ++ "  (match b (t 1) (_ 0)))\n" ++ "(def match-or ((x i64)) -> i64\n" ++ "  (ensures (or (= result 10) (= result 0)))\n" ++ "  (match x ((or 1 2) 10) (_ 0)))\n" ++ "(def match-or-nested (p)\n" ++ "  (match p ((cons (or 1 2) y) y) (_ 0)))\n" ++ "(def hy-temp ((__xal_m i64)) -> i64\n" ++ "  (match __xal_m (1 (+ __xal_m 10)) (_ __xal_m)))\n" ++ "(def string-identity ((s str)) -> str (ensures (equal result s)) s)\n" ++ "(def cond-else ((else bool)) -> i64\n" ++ "  (ensures (= result (if else 1 0))) (cond (else 1) (t 0)))\n" ++ "(data WrapE (WrapElse (item i64)))\n" ++ "(def else-pat ((w WrapE)) -> i64\n" ++ "  (let ((else 1)) (match w ((WrapElse else) else))))\n" ++ "(def else-pat-id ((n i64)) -> i64\n" ++ "  (ensures (= result n)) (let ((else 1)) (match (WrapElse n) ((WrapElse else) else))))\n" ++ "(def else-top ((n i64)) -> i64\n" ++ "  (ensures (= result 7)) (let ((else 7)) (match n (else else))))\n" ++ "(data W10 (A10 (x i64)) (B10 (x i64)) (C10))\n" ++ "(data Wr10 (Wr10c (w W10)))\n" ++ "(def or-nested-bind ((v Wr10)) -> i64\n" ++ "  (let ((x 1)) (match v ((Wr10c (or (A10 x) (B10 x))) x) (_ 0))))\n" ++ "(def or-direct-bind ((w W10)) -> i64\n" ++ "  (let ((x 1)) (match w ((or (A10 x) (B10 x)) x) (C10 0))))\n" ++ "(def guarded-or-disjoint ((e W10)) -> i64\n" ++ "  (match e ((or (A10 x) (B10 x)) :when (> x 0) x) (_ 0)))\n" ++ "(def hy-local ((x-y i64)) -> i64\n" ++ "  (ensures (equal result x-y)) (let ((x_y 16)) x-y))\n" ++ "(def hy-contract ((a-b i64)) -> i64\n" ++ "  (ensures (let ((a_b 16)) (= result a-b))) a-b)\n" ++ "(def f-kw ((noncomputable i64) (exists i64) (forall i64)) -> i64\n" ++ "  (ensures (= result (+ noncomputable (+ exists forall))))\n" ++ "  (+ noncomputable (+ exists forall)))\n" ++ "(def res-inc ((result i64)) -> i64\n" ++ "  (requires (>= result 0))\n" ++ "  (ensures (>= result 1))\n" ++ "  (+ result 1))\n" ++ "(def proc-item ((x i64)) -> i64\n" ++ "  (requires (>= x 0))\n" ++ "  (ensures (>= result 1))\n" ++ "  (+ x 1))\n" ++ "(def call-proc-item ((x i64)) -> i64\n" ++ "  (if (>= x 0) (proc-item x) 1))\n" ++ "(def ok-i32-quoted () -> i64\n" ++ "  (ensures (= result 3)) (i32-vec-len (i32-vec-from-list '(1 2 3))))\n" ++ "(def ok-u8-quoted () -> i64\n" ++ "  (ensures (= result 2)) (u8-vec-len (u8-vec-from-list '(7 255))))\n").

%% Build the rejected hardening fixtures for contract, vector, shadowing, and naming checks.
% local
% -spec xal_st_hardening_negative_srcs() -> list(string()).
xal_st_hardening_negative_srcs() ->
    [
        "(defun bad-ens (x) (ensures (= result x)) x)",
        "(def bad ((x i64)) -> i64 (ensures (= result -1)) (car (cons x 0)))",
        "(def bad-req ((x i64)) -> i64 (requires (> x 0)) (car (cons x 0)))",
        "(def bad-req-untyped (x) (requires (> x 0)) x)",
        "(def bad-bool-ret ((b bool)) -> bool (ensures (or (eq result t) (eq result nil))) b)",
        "(def bad-bool-eqt ((b bool)) -> i64 (ensures (= result 1)) (if b (if (eq b t) 1 0) 1))",
        "(def bad-bool-eqt2 ((b bool)) -> i64 (ensures (= result 1)) (if b (if (eq b t) 1 0) 1)) (def bad-bool-g ((x bool)) -> i64 (bad-bool-eqt2 x))",
        "(struct cfg (flag bool) (n i64)) (def bad-bool-field ((c cfg)) -> i64 (ensures (= result 1)) (if (cfg-flag c) (if (eq (cfg-flag c) t) 1 0) 1))",
        "(data (Opt a) (Non) (Som (val a))) (def bad-bool-payload ((o (Opt bool))) -> i64 (ensures (= result 1)) (match o ((Non) 1) ((Som b) (if b (if (eq b t) 1 0) 1))))",
        "(def bad-bool-match ((b bool)) -> i64 (ensures (>= result 0)) (match b (nil 0) (t 1)))",
        "(def bad-bool-and ((a bool) (b bool)) -> bool (ensures (or (eq result t) (eq result nil))) (and a b))",
        "(def bad-bool-or ((a bool) (b bool)) -> bool (ensures (or (eq result t) (eq result nil))) (or a b))",
        "(struct bcfg (flag bool)) (def bad-bool-structeq ((a bcfg) (b bcfg)) -> bool (ensures (not result)) (equal a b))",
        "(def need-pos ((x i64)) -> i64 (requires (and (>= x 0) (< x 100))) (ensures (>= result 1)) (+ x 1)) (def bad-untyped-caller () (need-pos -5))",
        "(def div0 ((x i64)) -> i64 (ensures (= result 0)) (/ x 0))",
        "(def mod0 ((x i64)) -> i64 (mod x 0))",
        "(def fxdiv0 ((x i64)) -> i64 (fx/ x 0))",
        "(def div-unguarded ((x i64) (y i64)) -> i64 (ensures (= result 0)) (/ x y))",
        "(def div-shadow ((x i64) (y i64)) -> i64 (requires (not (= y 0))) (ensures (= result 0)) (let ((y 0)) (/ x y)))",
        "(def bad-rec ((n i64)) -> i64 (ensures (>= result 0)) (if (<= n 0) 0 (bad-rec (- n 1))))",
        "(def bad-compare ((s str)) -> str (ensures (= result s)) s)",
        "(def bad-order ((s str)) -> str (requires (<= s s)) s)",
        "(def bad-measure ((s str)) -> str (decreases s) s)",
        "(data bad-data (cons (a i64) (b i64)))",
        "(def bad-truth (t) t)",
        "(def bad-default () (cond (else 0)))",
        "(def + ((x i64) (y i64)) -> i64 x)",
        "(def local-call (+ x) (+ x 1))",
        "(def local-let (x) (let ((+ x)) (+ x 1)))",
        "(def local-let-star (x) (let* ((+ x) (y (+ x 1))) y))",
        "(def local-match (x) (match x ((cons + y) (+ y 1)) (_ 0)))",
        "(def bad-int-t ((x i64)) -> i64 (ensures (= result 1)) (match x (0 1) (t 2)))",
        "(defstruct My-Pt (x i64)) (defstruct My_Pt (y i64))",
        "(data Option (NoneV) (SomeV (x i64))) (data Option-Val (Ov))",
        "(data Foo (Var-A)) (data Bar (Var_A))",
        "(defun my-fn (x) x) (defun my_fn (y) y)",
        "(defun dup-p (a-b a_b) (+ a-b a_b))",
        "(defun match-dup (e) (match e ((cons x x) x) (_ 0)))",
        "(defun match-san-dup (e) (match e ((cons a-b a_b) a-b) (_ 0)))",
        "(def eq-big () -> bool (ensures result) (eq (+ 1152921504606846975 1) (+ 1152921504606846975 1)))",
        "(def eq-heap () (let ((p (cons 1 2))) (eq p p)))",
        "(def fx-big () -> i64 (ensures (< result 0)) (fx+ (+ 1152921504606846975 1) 0))",
        "(def fx-big-lit () -> i64 (ensures (< result 0)) (fx+ 1152921504606846976 0))",
        "(def bad-iv-set ((v i64-vec) (i i64) (x i64)) -> i64 (ensures (= result (i64-vec-len v))) (i64-vec-len (i64-vec-set v i x)))",
        "(def bad-iv-ref () -> i64 (ensures (= result 0)) (i64-vec-ref (i64-vec-make 2 7) 99))",
        "(def bad-iv-ref-u () (i64-vec-ref (i64-vec-make 2 7) 99))",
        "(def bad-iv-neg () -> i64 (ensures (= result 0)) (i64-vec-len (i64-vec-make -5 1)))",
        "(def bad-iv-big () -> i64 (ensures (= result 1)) (i64-vec-len (i64-vec-make 1 9223372036854775808)))",
        "(def bad-iv-list () (i64-vec-from-list '(-9223372036854775809)))",
        "(def bad-iv-quoted () (i64-vec-from-list '((+ 1 2))))",
        "(def bad-i32-quoted () -> i64 (ensures (= result 1)) (i32-vec-len (i32-vec-from-list '((+ 1 2)))))",
        "(def bad-u8-quoted () -> i64 (ensures (= result 1)) (u8-vec-len (u8-vec-from-list '((+ 1 2)))))",
        "(def bad-f32-quoted () -> i64 (ensures (= result 1)) (f32-vec-len (f32-vec-from-list '((+ 1 2)))))",
        "(def bad-i32-qsym ((x i64)) -> i64 (requires (and (>= x 0) (< x 10))) (ensures (= result 1)) (i32-vec-len (i32-vec-from-list '(x))))",
        "(def bad-u8-qsym ((x i64)) -> i64 (requires (and (>= x 0) (< x 10))) (ensures (= result 1)) (u8-vec-len (u8-vec-from-list '(x))))",
        "(def bad-f32-qsym ((x i64)) -> i64 (requires (and (>= x 0) (< x 10))) (ensures (= result 1)) (f32-vec-len (f32-vec-from-list '(x))))",
        "(def proc-wait ((x i64)) -> i64 x) (def use-pw () -> i64 (proc-wait 1))",
        "(def use-pr ((h i64)) (proc-read-line h))",
        "(def bad-iv-cap ((n i64)) -> i64 (requires (>= n 0)) (ensures (= result n)) (i64-vec-len (i64-vec-make n 7)))",
        "(def bad-iv-shadow ((v i64-vec) (i i64)) -> i64 (requires (and (>= i 0) (< i (i64-vec-len v)))) (let ((i 999)) (i64-vec-ref v i)))",
        "(def bad-i32-ref ((v i32-vec)) -> i64 (ensures (= result 0)) (i32-vec-ref v 999))",
        "(def bad-i32-set ((v i32-vec) (i i64) (x i64)) -> i64 (ensures (= result (i32-vec-len v))) (i32-vec-len (i32-vec-set v i x)))",
        "(def bad-i32-add ((a i32-vec) (b i32-vec)) -> i32-vec (i32-vec-add a b))",
        "(def bad-i32-dot ((a i32-vec) (b i32-vec)) -> i64 (i32-vec-dot a b))",
        "(def bad-u8-ref ((v u8-vec)) -> i64 (ensures (= result 0)) (u8-vec-ref v 0))",
        "(def bad-u8-find ((v u8-vec)) -> i64 (ensures (= result -1)) (u8-vec-find v 65 999))",
        "(def bad-u8-byte ((v u8-vec)) -> i64 (requires (> (u8-vec-len v) 0)) (u8-vec-find v 300 0))",
        "(def bad-f32-ref ((v f32-vec)) -> f64 (f32-vec-ref v 0))",
        "(def bad-f32-add ((a f32-vec) (b f32-vec)) -> f32-vec (f32-vec-add a b))",
        "(def bad-f32-dot ((a f32-vec) (b f32-vec)) -> f64 (f32-vec-dot a b))",
        "(def bad-f32-sum ((a f32-vec)) -> f64 (f32-vec-sum a))",
        "(def bad-f32-div0 (x y) (f32-vec-make 4 (/ x y)))",
        "(def bad-guard-bool ((b bool) (x i64)) -> i64 (ensures (= result 0)) (match b (nil 0) (t :when (> x 0) 0)))",
        "(def bad-guard-bool-u (b) (match b (nil 0) (t :when (> 1 0) 1)))",
        "(data Opt2 (None2) (Some2 (v i64))) (def bad-guard-adt ((o Opt2)) -> i64 (match o (None2 0) ((Some2 n) :when (> n 0) n)))",
        "(def bad-bool-inc ((b bool)) -> i64 (match b (nil 0)))",
        "(def bad-parlet1 ((v i32-vec) (w i32-vec)) -> i64 (requires (> (i32-vec-len v) 0)) (let ((v w) (m (i32-vec-len v))) (i32-vec-ref v 0)))",
        "(def bad-parlet1b ((v i32-vec) (w i32-vec)) -> i64 (let ((v w) (m (i32-vec-len v))) (let ((i 0)) (if (< i m) (i32-vec-ref v i) 0))))",
        "(def bad-parlet2 ((v i32-vec) (w i32-vec)) -> i64 (let ((m (i32-vec-len v)) (v w)) (if (< 0 m) (i32-vec-ref v 0) 0)))",
        "(def bad-parlet2b ((v i32-vec) (w i32-vec)) -> i64 (let ((m (i32-vec-len v)) (v w)) (let ((i 0)) (if (< i m) (i32-vec-ref v i) 0))))",
        "(def bad-parlet-alias ((v i32-vec)) -> i64 (let ((v (i32-vec-make 5 0)) (a v)) (i32-vec-ref a 0)))",
        "(def bad-parlet1-par ((v i32-vec) (w i32-vec)) -> i64 (requires (> (i32-vec-len v) 0)) (par-let ((v w) (m (i32-vec-len v))) (i32-vec-ref v 0)))",
        "(def bad-parlet-typed ((n i64)) -> i64 (ensures (= result 0)) (par-let (((x str) n)) 0))",
        "(def bad-parlet-unknown ((n i64)) -> i64 (ensures (= result 0)) (par-let (((x BogusTy) n)) 0))",
        "(def bad-parlet-dup ((n i64)) -> i64 (par-let ((x 1) (x 2)) x))",
        "(def bad-let-dup ((n i64)) -> i64 (let ((x 1) (x 2)) x))",
        "(def bad-parlet-bogus-untyped () (par-let (((x BogusTy) 123)) (+ x 1)))",
        "(def bad-parlet-bang-i64 ((n i64)) -> i64 (par-let (((x !i64) n)) x))",
        "(def bad-parlet-bang-i64-c ((n i64)) -> i64 (ensures (= result 1)) (par-let (((y !i64) 1)) y))",
        "(data Opt3 (None3) (Some3 (v i64))) (def bad-or-t ((x Opt3)) -> i64 (match x ((or None3 t) 1)))",
        "(data Opt4 (None4) (Some4 (v i64))) (def bad-or-t2 ((x Opt4)) -> i64 (match x ((or None4 t) 1) ((Some4 v) v)))",
        "(data Opt5 (None5) (Some5 (v i64))) (def bad-or-else ((x Opt5)) -> i64 (match x ((or None5 else) 1)))",
        "(data Col6 (Red6) (Blue6)) (def bad-or-else-asym ((c Col6)) -> i64 (let ((else 1)) (match c ((or Red6 else) else))))",
        "(data W7 (A7 (x i64)) (B7 (y i64))) (def bad-or-asym ((v W7)) -> i64 (let ((x 1)) (match v ((or (A7 x) (B7 y)) x))))",
        "(data W8 (A8 (x i64)) (B8 (y i64))) (data Wr8 (Wr8c (w W8))) (def bad-or-nested-asym ((v Wr8)) -> i64 (let ((x 1)) (match v ((Wr8c (or (A8 x) (B8 y))) x) (_ 1))))",
        "(def bad-or-empty (p) (match p ((cons (or) y) y) (_ 0)))"
    ].

%% Prepares the hardening self-test rejecting unsafe contracts/vectors/shadowing/collisions and proving hygiene positives.
% !caps: !fs
xal_st_prep_hardening(LeanBin, TmpDir, UsePre) ->
    case (LeanBin =:= nil orelse LeanBin =:= []) of
        true -> al_vec([skip]);
        false ->
            RejectSrcs = xal_st_hardening_negative_srcs(),
            AllRej = xal_st_all_rejected_p(RejectSrcs),
            RejCnt = xal_proper_list_len(RejectSrcs),
            GoodSrc = xal_st_hardening_positive_src(),
            Pres = xal_parse_lisp(GoodSrc),
            case al_null(al_car(Pres)) of
                true -> al_vec([done, nil, al_cdr(Pres)]);
                false ->
                    {values, Ok, LeanCode, Dcnt, _Lcnt} = xal_translate_program_opts(al_cdr(Pres), "HardTest", UsePre),
                    case (Ok =:= nil orelse Ok =:= []) of
                        true -> al_vec([done, nil, LeanCode]);
                        false ->
                            Lpath = (TmpDir ++ "/hardening.lean"),
                            HasOpt = xal_str_contains_p(LeanCode, "inductive OptionVal"),
                            HasBoolTrue = xal_str_contains_p(LeanCode, "| true => 1"),
                            HasResBinder = xal_str_contains_p(LeanCode, "let __xal_result := res_inc_typed __xal_var_result"),
                            ExtraChecks = ("\n-- Hardening F1/F2/F5/F6/F7 + W4 checks\n" ++ "theorem st_neg_vec_ref : HardTest.aVecRef (.vec [.int 10, .int 20]) (.int (-1)) = .int 20 ∧ HardTest.aVecRef (.vec [.int 10]) (.int (-2)) = .nil := by model_decide\n" ++ "theorem st_mb_true : HardTest.mb_typed 0 = 1 ∧ HardTest.mb_typed 5 = 0 := by model_decide\n" ++ "theorem st_mb_aval_strict : HardTest.mb_aval (.int 5) = .int 0 ∧ HardTest.mb_aval HardTest.aTrue = .int 1 := by model_decide\n" ++ "theorem st_match_or : HardTest.match_or_typed 1 = 10 ∧ HardTest.match_or_typed 2 = 10 ∧ HardTest.match_or_typed 3 = 0 ∧ HardTest.match_or (.int 2) = .int 10 ∧ HardTest.match_or (.int 3) = .int 0 := by model_decide\n" ++ "theorem st_match_or_nested : HardTest.match_or_nested (.pair (.int 2) (.int 42)) = .int 42 ∧ HardTest.match_or_nested (.pair (.int 9) (.int 42)) = .int 0 := by model_decide\n" ++ "theorem st_hy_temp : HardTest.hy_temp_typed 1 = 11 ∧ HardTest.hy_temp (.int 1) = .int 11 := by model_decide\n" ++ "theorem st_hy_local : HardTest.hy_local_typed 7 = 7 ∧ HardTest.hy_local (.int 7) = .int 7 ∧ HardTest.hy_local_int 7 = 7 := by model_decide\n" ++ "#print axioms HardTest.hy_contract_spec\n" ++ "#print axioms HardTest.string_identity_spec\n" ++ "theorem st_cond_else : HardTest.cond_else_typed false = 0 ∧ HardTest.cond_else .nil = .int 0 := by model_decide\n" ++ "theorem st_else_pat : HardTest.else_pat_typed (.wrapelse 99) = 99 ∧ HardTest.else_pat (.vec [.err \"__data_5:wrape:wrapelse\", .int 99]) = .int 99 := by model_decide\n" ++ "#print axioms HardTest.else_pat_id_spec\n" ++ "#print axioms HardTest.else_top_spec\n" ++ "theorem st_or_nested_bind : HardTest.or_nested_bind (.vec [.err \"__data_4:wr10:wr10c\", .vec [.err \"__data_3:w10:a10\", .int 5]]) = .int 5 ∧ HardTest.or_nested_bind (.vec [.err \"__data_4:wr10:wr10c\", .vec [.err \"__data_3:w10:b10\", .int 6]]) = .int 6 ∧ HardTest.or_nested_bind (.vec [.err \"__data_4:wr10:wr10c\", .vec [.err \"__data_3:w10:c10\"]]) = .int 0 := by model_decide\n" ++ "theorem st_or_direct_bind : HardTest.or_direct_bind_typed (.a10 5) = 5 ∧ HardTest.or_direct_bind_typed (.b10 6) = 6 ∧ HardTest.or_direct_bind_typed .c10 = 0 := by model_decide\n" ++ "theorem st_guarded_or_disjoint : HardTest.guarded_or_disjoint_typed (.a10 5) = 5 ∧ HardTest.guarded_or_disjoint_typed (.b10 (-2)) = 0 ∧ HardTest.guarded_or_disjoint_typed (.b10 3) = 3 := by model_decide\n" ++ "#print axioms HardTest.cond_else_spec\n" ++ "#print axioms HardTest.nonrec_inc_spec\n" ++ "#print axioms HardTest.mb_spec\n" ++ "#print axioms HardTest.match_or_spec\n" ++ "#print axioms HardTest.f_kw_spec\n" ++ "#print axioms HardTest.res_inc_spec\n" ++ "#print axioms HardTest.proc_item_spec\n" ++ "#print axioms HardTest.ok_i32_quoted_spec\n" ++ "#print axioms HardTest.ok_u8_quoted_spec\n" ++ "theorem st_proc_item : HardTest.call_proc_item_typed 4 = 5 ∧ HardTest.call_proc_item_typed (-3) = 1 := by model_decide\n"),
                            FullLean = (LeanCode ++ xal_st_lean_model_scope("HardTest") ++ ExtraChecks),
                            NoSorrySrc = (not al_truthy(xal_str_contains_p(FullLean, "sorry"))),
                            write_file(Lpath, FullLean),
                            al_vec([
                                run,
                                [["hardening", Lpath]],
                                al_vec([Lpath, Dcnt, AllRej, RejCnt, HasOpt, HasBoolTrue, HasResBinder, NoSorrySrc])
                            ])
                    end
            end
    end.

%% Evaluates negative rejections and live Lean kernel proofs for the F1–F7/W4 hardening suite.
% !caps: (!io !exec)
xal_st_finish_hardening(LeanBin, TmpDir, Prep, ResMap, UsePre) ->
    Tag = al_at(Prep, 0),
    case (Tag =:= skip) of
        true -> xal_st_skip("hardening-f1-f7-lean4");
        false -> case (Tag =:= done) of
            true -> xal_st_report("hardening-f1-f7-lean4", al_at(Prep, 1), al_at(Prep, 2));
            false -> St = al_at(Prep, 2),
            Lpath = al_at(St, 0),
            Dcnt = al_at(St, 1),
            AllRej = al_at(St, 2),
            RejCnt = al_at(St, 3),
            HasOpt = al_at(St, 4),
            HasBoolTrue = al_at(St, 5),
            HasResBinder = al_at(St, 6),
            NoSorrySrc = al_at(St, 7),
            Ex = xal_st_get_lean_res(LeanBin, TmpDir, ResMap, "hardening", Lpath, UsePre),
            Rc = al_nth(0, Ex),
            Out = al_nth(1, Ex),
            Err = al_nth(2, Ex),
            NoSorryAx = xal_st_no_sorry_ax_p(Out, Err),
            Pass = case al_truthy(AllRej) of
                true ->
                    case (Rc =:= 0) of
                        true ->
                            case al_truthy(HasOpt) of
                                true ->
                                    case al_truthy(HasBoolTrue) of
                                        true ->
                                            case al_truthy(HasResBinder) of
                                                true ->
                                                    case al_truthy(NoSorrySrc) of true -> NoSorryAx; false -> nil end;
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
            xal_st_report(
                "hardening-f1-f7-lean4",
                Pass,
                case al_truthy(Pass) of
                    true -> ("exit=0 sorry=0 rejected=" ++ al_str(RejCnt) ++ " defuns=" ++ al_str(Dcnt));
                    false ->
                        ("rc=" ++ al_str(Rc) ++ " rej=" ++ case al_truthy(AllRej) of
                    true -> "t";
                    false -> "nil"
                end ++ " opt=" ++ case al_truthy(HasOpt) of
                    true -> "t";
                    false -> "nil"
                end ++ " btrue=" ++ case al_truthy(HasBoolTrue) of
                    true -> "t";
                    false -> "nil"
                end ++ " resb=" ++ case al_truthy(HasResBinder) of
                    true -> "t";
                    false -> "nil"
                end ++ " err=" ++ Err ++ " out=" ++ Out)
                end
            )
        end
    end.

%% Build the positive extraction fixture for module, generic, guard, and packed-vector parity.
% local
% -spec xal_st_sprint234_positive_src() -> string().
xal_st_sprint234_positive_src() ->
    ("(module math\n" ++ "  (export Option None Some Result Ok Err Box make-Box Box-val add-pos)\n" ++ "  (data (Option a) (None) (Some (val a)))\n" ++ "  (data (Result o e) (Ok (val o)) (Err (msg e)))\n" ++ "  (struct (Box a) (val a))\n" ++ "  (def add-pos ((a i64 (> a 0)) (b i64 (> b 0))) -> (i64 (> result 0))\n" ++ "    (+ a b))\n" ++ "  (def box-id ((b (Box i64))) -> (Box i64)\n" ++ "    (make-Box (Box-val b)))\n" ++ "  (law add-zero (x) (+ x 0) x)\n" ++ "  (law let-shadow (x) (let ((x (+ x 1))) x) (+ x 1)))\n" ++ "(module app\n" ++ "  (import math :as m :only (add-pos))\n" ++ "  (export bumped)\n" ++ "  (def bumped ((x i64 (> x 0))) -> (i64 (>= result 2))\n" ++ "    (m/add-pos x 1)))\n" ++ "(import math)\n" ++ "(import app :only (bumped))\n" ++ "(def io-logger ((msg str)) -> i64 (!io !fs-ro)\n" ++ "  (print msg)\n" ++ "  0)\n" ++ "(def dyn-wrapper ((f (fn (i64) i64)) (x i64)) -> i64 !dyn\n" ++ "  (funcall f x))\n" ++ "(def opt-positive-or ((o (Option i64)) (d i64 (>= d 0))) -> (i64 (>= result 0))\n" ++ "  (match o\n" ++ "    (None d)\n" ++ "    ((Some n) :when (> n 0) n)\n" ++ "    ((Some _) 0)))\n" ++ "(def nested-res ((flag bool) (x i64)) -> (Option (Box i64))\n" ++ "  (if flag (Some (make-Box x)) (None)))\n" ++ "(def when-fallthrough ((x i64)) -> (i64 (>= result 0))\n" ++ "  (match x\n" ++ "    (v :when (> v 10) (* v 2))\n" ++ "    (v :when (> v 0) v)\n" ++ "    (_ 0)))\n" ++ "(def when-or-test ((x i64)) -> (i64 (>= result 1))\n" ++ "  (match x\n" ++ "    ((or 1 2) :when (> x 0) (+ x 10))\n" ++ "    (_ 1)))\n" ++ "(def arena-uniq-demo ((xs !i64-vec) (ys !i32-vec) (zs !u8-vec)) -> (i64 (>= result 0))\n" ++ "  (requires (= (i64-vec-len xs) 2) (> (i64-vec-ref xs 0) 0) (> (i64-vec-ref xs 1) 0))\n" ++ "  (with-arena\n" ++ "    (let* ((a (i64-vec-ref xs 0))\n" ++ "           (b (i64-vec-ref xs 1))\n" ++ "           (d (+ (i32-vec-len ys) (u8-vec-len zs))))\n" ++ "      (+ (+ a b) d))))\n" ++ "(def str-len-ok ((s str)) -> (i64 (>= result 0)) (len s))\n" ++ "(def box-str-len ((b (Box str))) -> (i64 (>= result 0))\n" ++ "  (str-len-ok (Box-val b)))\n" ++ "(def packed-aval-smoke (dummy)\n" ++ "  (let* ((fv0 (f32-vec-make 2 3))\n" ++ "         (fv1 (f32-vec-set fv0 1 4))\n" ++ "         (iv0 (i32-vec-make 2 10))\n" ++ "         (iv1 (i32-vec-add iv0 (i32-vec-from-list (list 5 7))))\n" ++ "         (uv0 (u8-vec-from-list (list 10 65 20 65))))\n" ++ "    (list (f32-vec-len fv1) (i32-vec-sum iv1) (u8-vec-find uv0 65 0) (u8-vec-sum uv0))))\n" ++ "(def uniq-aval-smoke ((xs !vec) (m !map) (f !f32-vec) (i !i32-vec) (u !u8-vec) (iv !i64-vec) (fv !f64-vec))\n" ++ "  (with-arena\n" ++ "    (list (vecp xs) (mapp m) (f32-vecp f) (i32-vecp i) (u8-vecp u) (i64-vecp iv) (f64-vecp fv) (len fv))))\n" ++ "(def f64v-len-nn ((fv f64-vec)) -> i64\n" ++ "  (ensures (>= result 0))\n" ++ "  (len fv))\n" ++ "(def caller-bumped ((n i64 (> n 0))) -> (i64 (>= result 2))\n" ++ "  (bumped n))\n" ++ "(struct Point (x i64) (y i64))\n" ++ "(def pt-pos ((x i64 (> x 0))) -> (Point (> (Point-x result) 0))\n" ++ "  (make-Point x 0))\n" ++ "(def list-ne ((xs list)) -> (list (not (null result)))\n" ++ "  (requires (not (null xs)))\n" ++ "  xs)\n" ++ "(def i32-safe-add-len ((a i32-vec) (b i32-vec)) -> i64\n" ++ "  (requires (= (i32-vec-len a) (i32-vec-len b)) (> (i32-vec-len a) 0))\n" ++ "  (ensures (= result (i32-vec-len a)))\n" ++ "  (i32-vec-len (i32-vec-add a b)))\n" ++ "(def u8-safe-find ((v u8-vec) (s i64)) -> i64\n" ++ "  (requires (and (>= s 0) (<= s (u8-vec-len v))))\n" ++ "  (u8-vec-find v 65 s))\n" ++ "(def f32-safe-add-len ((a f32-vec) (b f32-vec) (k f64)) -> i64\n" ++ "  (requires (= (f32-vec-len a) (f32-vec-len b)))\n" ++ "  (ensures (= result (f32-vec-len a)))\n" ++ "  (f32-vec-len (f32-vec-scale (f32-vec-add a b) k)))\n" ++ "(def req-pos ((x i64)) -> i64\n" ++ "  (requires (> x 0))\n" ++ "  (ensures (>= result 2))\n" ++ "  (+ x 1))\n" ++ "(def use-req-let ((a i64) (b i64)) -> i64\n" ++ "  (requires (and (> a 0) (> b 0)))\n" ++ "  (ensures (>= result 4))\n" ++ "  (let ((p (req-pos a)) (q (req-pos b)))\n" ++ "    (+ p q)))\n" ++ "(def use-req-contract ((a i64)) -> i64\n" ++ "  (ensures (= result (if (> a 0) (req-pos a) 1)))\n" ++ "  (if (> a 0) (req-pos a) 1))\n" ++ "(def par-let-shadow ((x i64) (y i64)) -> i64\n" ++ "  (ensures (= result (+ (+ x 10) (+ x y))))\n" ++ "  (par-let (((x i64) (+ x 10))\n" ++ "            (y (+ x y)))\n" ++ "    (+ x y)))\n" ++ "(def par-let-aval (x)\n" ++ "  (par-let ((x 10) (y x))\n" ++ "    (list x y)))\n").

%% Prepares the Sprint 2–4 parity self-test covering modules, capabilities, generics, `:when` guards, and packed vectors.
% !caps: !fs
xal_st_prep_sprint234(LeanBin, TmpDir, UsePre) ->
    case (LeanBin =:= nil orelse LeanBin =:= []) of
        true -> al_vec([skip]);
        false ->
            RejectSrcs = [
                "(def bad-io-caller ((x i64)) -> i64 (eff x)) (def eff ((x i64)) -> i64 !io (print x) x)",
                "(def bad-dyn-caller ((x i64)) -> i64 (dyn-eff x)) (def dyn-eff ((x i64)) -> i64 !dyn (print x) x)",
                "(def bad-pure ((x i64)) -> i64 !pure x)",
                "(def bad-cap ((x i64)) -> i64 !bogus x)",
                "(def bad-mix ((x i64)) -> i64 (!pure !io) x)",
                "(def bad-when ((x i64)) -> i64 (match x (_ :when (> x 0)) (_ 0)))",
                "(def bad-dup-when ((p)) (match p ((cons x x) :when (> x 0) x) (_ 0)))",
                "(module ../evil (defun f (x) x))",
                "(module a (export ghost) (defun x () 1))",
                "(module a (import a) (defun x () 1))",
                "(module a (import b) (defun f () 1)) (module b (import a) (defun g () 1))",
                "(module a (export x) (defun x () 1)) (module b (export x) (defun x () 2)) (module c (import a) (import b) (defun y () (x)))",
                "(module a (export f) (defun f () 1) (defun priv () 2)) (def g () (a/priv))",
                "(module a (export f) (defun f () 1)) (def g () (a/f))",
                "(def bad-i32-oob ((v !i32-vec)) -> i64 (ensures (= result 0)) (i32-vec-ref v 99))",
                "(def bad-u8-oob ((v !u8-vec)) -> i64 (u8-vec-ref v 0))",
                "(def bad-i32-add ((a !i32-vec) (b !i32-vec)) -> !i32-vec (i32-vec-add a b))",
                "(def bad-u8-val ((v !u8-vec)) -> !u8-vec (requires (> (u8-vec-len v) 0)) (u8-vec-set v 0 256))",
                "(def bad-u8-find ((v !u8-vec)) -> i64 (u8-vec-find v 65 -1))",
                "(def eff (x) !io (print x)) (def leak-fn () eff)",
                "(def leak-bi () sys-exec)",
                "(def eff (x) !io (print x)) (def leak-let () (let ((eff 1)) eff) eff)",
                "(def eff (x) !io (print x)) (def leak-par () (let ((eff 1) (y eff)) y))",
                "(def eff (x) !io (print x)) (def leak-par2 () (par-let ((eff 1) (y eff)) y))",
                "(def bad-fut () (future 1))",
                "(def bad-frc (h) (force h))",
                "(def bad-futp (x) (futurep x))",
                "(def bad-pmv (f v) (pmap-vec f v))",
                "(def bad-pfold (f c i xs) (pfold f c i xs))",
                "(def leak-frc () force)",
                "(def leak-pmv () pmap-vec)"
            ],
            AllRej = xal_st_all_rejected_p(RejectSrcs),
            RejCnt = xal_proper_list_len(RejectSrcs),
            PureErrOk = begin
                P1 = xal_parse_lisp("(def bad-pure ((x i64)) -> i64 !pure x)"),
                P2 = xal_parse_lisp("(def bad-mix ((x i64)) -> i64 (!pure !io) x)"),
                case al_truthy(al_car(P1)) of
                    true ->
                        case al_truthy(al_car(P2)) of
                            true ->
                                begin
                                    {values, Ok1, Msg1, _Dc1, _Lc1} = xal_translate_program(al_cdr(P1), "RejPure"),
                                    {values, Ok2, Msg2, _Dc2, _Lc2} = xal_translate_program(al_cdr(P2), "RejMix"),
                                    case (Ok1 =:= nil orelse Ok1 =:= []) of
                                        true ->
                                            case (Ok2 =:= nil orelse Ok2 =:= []) of
                                                true ->
                                                    case al_truthy(xal_str_contains_p(Msg1, "!pure is removed")) of
                                                        true ->
                                                            xal_str_contains_p(Msg2, "!pure is removed");
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end
                                end;
                            false -> nil
                        end;
                    false -> nil
                end
            end,
            ValLeakOk = begin
                P1_1 = xal_parse_lisp("(def eff (x) !io (print x)) (def leak-fn () eff)"),
                P2_1 = xal_parse_lisp("(def leak-bi () sys-exec)"),
                P3 = xal_parse_lisp(("(def eff (x) !io (print x))" ++ " (def ok-q () 'eff)" ++ " (def ok-vl () (__xa_vec_lit eff sys-exec))" ++ " (def ok-c (k) (case k (eff 1) (sys-exec 2) (else 0)))" ++ " (def ok-p (sys-exec) sys-exec)" ++ " (def ok-l () (let ((eff 1)) eff))" ++ " (def ok-ls () (let* ((eff 1) (y eff)) y))" ++ " (def ok-b () (bind (eff) (values 1) eff))" ++ " (def ok-m (v) (match v ((cons eff _) eff) (_ 0)))")),
                case al_truthy(al_car(P1_1)) of
                    true ->
                        case al_truthy(al_car(P2_1)) of
                            true ->
                                case al_truthy(al_car(P3)) of
                                    true ->
                                        begin
                                            R1 = xal_verify_purity_loop(al_cdr(P1_1)),
                                            R2 = xal_verify_purity_loop(al_cdr(P2_1)),
                                            R3 = xal_verify_purity_loop(al_cdr(P3)),
                                            case al_null(al_car(R1)) of
                                                true ->
                                                    case al_null(al_car(R2)) of
                                                        true ->
                                                            case (not al_null(al_car(R3))) of
                                                                true ->
                                                                    case al_truthy(xal_str_contains_p(al_cdr(R1), "effectful op/function cannot be used as value")) of
                                                                        true ->
                                                                            xal_str_contains_p(al_cdr(R2), "effectful op/function cannot be used as value");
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
                                end;
                            false -> nil
                        end;
                    false -> nil
                end
            end,
            GoodSrc = xal_st_sprint234_positive_src(),
            Pres = xal_parse_lisp(GoodSrc),
            case al_null(al_car(Pres)) of
                true -> al_vec([done, nil, al_cdr(Pres)]);
                false ->
                    {values, Ok, LeanCode, Dcnt, Lcnt} = xal_translate_program_opts(al_cdr(Pres), "Sprint234Test", UsePre),
                    case (Ok =:= nil orelse Ok =:= []) of
                        true -> al_vec([done, nil, LeanCode]);
                        false ->
                            Lpath = (TmpDir ++ "/sprint234.lean"),
                            SkippedIo = (not al_truthy(xal_str_contains_p(LeanCode, "io_logger"))),
                            SkippedDyn = (not al_truthy(xal_str_contains_p(LeanCode, "dyn_wrapper"))),
                            HasGenOpt = xal_str_contains_p(LeanCode, "inductive MathOption (a : Type)"),
                            HasGenRes = xal_str_contains_p(LeanCode, "inductive MathResult (o : Type) (e : Type)"),
                            HasGenBox = xal_str_contains_p(LeanCode, "structure MathBox (a : Type)"),
                            HasAddSpec = xal_str_contains_p(LeanCode, "theorem math_add_pos_spec"),
                            HasBumpSpec = xal_str_contains_p(LeanCode, "theorem app_bumped_spec"),
                            HasOptSpec = xal_str_contains_p(LeanCode, "theorem opt_positive_or_spec"),
                            HasWhenSpec = xal_str_contains_p(LeanCode, "theorem when_fallthrough_spec"),
                            HasArenaSpec = xal_str_contains_p(LeanCode, "theorem arena_uniq_demo_spec"),
                            ExtraChecks = ("\n-- Sprint 2-4 Parity Lean 4 Kernel Verification\n" ++ "#print axioms Sprint234Test.math_add_pos_spec\n" ++ "#print axioms Sprint234Test.app_bumped_spec\n" ++ "#print axioms Sprint234Test.caller_bumped_spec\n" ++ "#print axioms Sprint234Test.opt_positive_or_spec\n" ++ "#print axioms Sprint234Test.when_fallthrough_spec\n" ++ "#print axioms Sprint234Test.when_or_test_spec\n" ++ "#print axioms Sprint234Test.arena_uniq_demo_spec\n" ++ "#print axioms Sprint234Test.box_str_len_spec\n" ++ "#print axioms Sprint234Test.pt_pos_spec\n" ++ "#print axioms Sprint234Test.list_ne_spec\n" ++ "#print axioms Sprint234Test.i32_safe_add_len_spec\n" ++ "#print axioms Sprint234Test.f32_safe_add_len_spec\n" ++ "#print axioms Sprint234Test.req_pos_spec\n" ++ "#print axioms Sprint234Test.use_req_let_spec\n" ++ "#print axioms Sprint234Test.use_req_contract_spec\n" ++ "#print axioms Sprint234Test.par_let_shadow_spec\n" ++ "#print axioms Sprint234Test.law_math_add_zero\n" ++ "theorem st_nested_res : Sprint234Test.nested_res_typed true 42 = .math_some ⟨42⟩ ∧ Sprint234Test.nested_res_typed false 42 = .math_none := by model_decide\n" ++ "theorem st_when_fall : Sprint234Test.when_fallthrough_typed 12 = 24 ∧ Sprint234Test.when_fallthrough_typed 5 = 5 ∧ Sprint234Test.when_fallthrough_typed (-3) = 0 := by model_decide\n" ++ "theorem st_when_or : Sprint234Test.when_or_test_typed 2 = 12 ∧ Sprint234Test.when_or_test_typed 9 = 1 := by model_decide\n" ++ "theorem st_packed_smoke : Sprint234Test.packed_aval_smoke .nil = Sprint234Test.aList [.int 2, .int 32, .int 1, .int 160] := by model_decide\n" ++ "theorem st_box_str : Sprint234Test.box_str_len_typed ⟨\"abcd\"⟩ = 4 := by model_decide\n" ++ "theorem st_par_let_shadow : Sprint234Test.par_let_shadow_typed 5 3 = 23 ∧ Sprint234Test.par_let_shadow_int 5 3 = 23 := by model_decide\n" ++ "theorem st_par_let_aval : Sprint234Test.par_let_aval (.int 5) = Sprint234Test.aList [.int 10, .int 5] := by model_decide\n" ++ "#print axioms st_nested_res\n" ++ "#print axioms st_when_fall\n" ++ "#print axioms st_when_or\n" ++ "#print axioms st_packed_smoke\n" ++ "#print axioms st_box_str\n" ++ "#print axioms st_par_let_shadow\n" ++ "#print axioms st_par_let_aval\n"),
                            FullLean = (LeanCode ++ xal_st_lean_model_scope("Sprint234Test") ++ ExtraChecks),
                            NoSorrySrc = (not al_truthy(xal_str_contains_p(FullLean, "sorry"))),
                            write_file(Lpath, FullLean),
                            al_vec([
                                run,
                                [["sprint234", Lpath]],
                                al_vec([
                                    Lpath,
                                    Dcnt,
                                    Lcnt,
                                    RejCnt,
                                    AllRej,
                                    PureErrOk,
                                    ValLeakOk,
                                    SkippedIo,
                                    SkippedDyn,
                                    HasGenOpt,
                                    HasGenRes,
                                    HasGenBox,
                                    HasAddSpec,
                                    HasBumpSpec,
                                    HasOptSpec,
                                    HasWhenSpec,
                                    HasArenaSpec,
                                    NoSorrySrc
                                ])
                            ])
                    end
            end
    end.

%% Evaluates rejections, capability skipping, generic ADT emission, and zero-warning Lean proofs for Sprint 2–4 parity.
% !caps: (!io !exec)
xal_st_finish_sprint234(LeanBin, TmpDir, Prep, ResMap, UsePre) ->
    Tag = al_at(Prep, 0),
    case (Tag =:= skip) of
        true -> xal_st_skip("sprint234-parity-lean4");
        false -> case (Tag =:= done) of
            true -> xal_st_report("sprint234-parity-lean4", al_at(Prep, 1), al_at(Prep, 2));
            false -> St = al_at(Prep, 2),
            Lpath = al_at(St, 0),
            Dcnt = al_at(St, 1),
            Lcnt = al_at(St, 2),
            RejCnt = al_at(St, 3),
            AllRej = al_at(St, 4),
            PureErrOk = al_at(St, 5),
            ValLeakOk = al_at(St, 6),
            SkippedIo = al_at(St, 7),
            SkippedDyn = al_at(St, 8),
            HasGenOpt = al_at(St, 9),
            HasGenRes = al_at(St, 10),
            HasGenBox = al_at(St, 11),
            HasAddSpec = al_at(St, 12),
            HasBumpSpec = al_at(St, 13),
            HasOptSpec = al_at(St, 14),
            HasWhenSpec = al_at(St, 15),
            HasArenaSpec = al_at(St, 16),
            NoSorrySrc = al_at(St, 17),
            Ex = xal_st_get_lean_res(LeanBin, TmpDir, ResMap, "sprint234", Lpath, UsePre),
            Rc = al_nth(0, Ex),
            Out = al_nth(1, Ex),
            Err = al_nth(2, Ex),
            NoSorryAx = xal_st_no_sorry_ax_p(Out, Err),
            NoWarn = xal_st_no_warn_p(Out, Err),
            Pass = case al_truthy(AllRej) of
                true ->
                    case al_truthy(PureErrOk) of
                        true ->
                            case al_truthy(ValLeakOk) of
                                true ->
                                    case (Rc =:= 0) of
                                        true ->
                                            case al_truthy(SkippedIo) of
                                                true ->
                                                    case al_truthy(SkippedDyn) of
                                                        true ->
                                                            case al_truthy(HasGenOpt) of
                                                                true ->
                                                                    case al_truthy(HasGenRes) of
                                                                        true ->
                                                                            case al_truthy(HasGenBox) of
                                                                                true ->
                                                                                    case al_truthy(HasAddSpec) of
                                                                                        true ->
                                                                                            case al_truthy(HasBumpSpec) of
                                                                                                true ->
                                                                                                    case al_truthy(HasOptSpec) of
                                                                                                        true ->
                                                                                                            case al_truthy(HasWhenSpec) of
                                                                                                                true ->
                                                                                                                    case al_truthy(HasArenaSpec) of
                                                                                                                        true ->
                                                                                                                            case al_truthy(NoSorrySrc) of
                                                                                                                                true ->
                                                                                                                                    case al_truthy(NoSorryAx) of true -> NoWarn; false -> nil end;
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
            xal_st_report(
                "sprint234-parity-lean4",
                Pass,
                case al_truthy(Pass) of
                    true -> ("exit=0 sorry=0 warns=0 rejected=" ++ al_str(RejCnt) ++ " defuns=" ++ al_str(Dcnt) ++ " lean_lines=" ++ al_str(Lcnt));
                    false ->
                        ("rc=" ++ al_str(Rc) ++ " rej=" ++ case al_truthy(AllRej) of
                    true -> "t";
                    false -> "nil"
                end ++ " pure_err=" ++ case al_truthy(PureErrOk) of
                    true -> "t";
                    false -> "nil"
                end ++ " val_leak=" ++ case al_truthy(ValLeakOk) of
                    true -> "t";
                    false -> "nil"
                end ++ " skip_io=" ++ case al_truthy(SkippedIo) of
                    true -> "t";
                    false -> "nil"
                end ++ " skip_dyn=" ++ case al_truthy(SkippedDyn) of
                    true -> "t";
                    false -> "nil"
                end ++ " gen_opt=" ++ case al_truthy(HasGenOpt) of
                    true -> "t";
                    false -> "nil"
                end ++ " gen_res=" ++ case al_truthy(HasGenRes) of
                    true -> "t";
                    false -> "nil"
                end ++ " gen_box=" ++ case al_truthy(HasGenBox) of
                    true -> "t";
                    false -> "nil"
                end ++ " add_spec=" ++ case al_truthy(HasAddSpec) of
                    true -> "t";
                    false -> "nil"
                end ++ " bump_spec=" ++ case al_truthy(HasBumpSpec) of
                    true -> "t";
                    false -> "nil"
                end ++ " opt_spec=" ++ case al_truthy(HasOptSpec) of
                    true -> "t";
                    false -> "nil"
                end ++ " when_spec=" ++ case al_truthy(HasWhenSpec) of
                    true -> "t";
                    false -> "nil"
                end ++ " arena_spec=" ++ case al_truthy(HasArenaSpec) of
                    true -> "t";
                    false -> "nil"
                end ++ " no_warn=" ++ case al_truthy(NoWarn) of
                    true -> "t";
                    false -> "nil"
                end ++ " err=" ++ Err ++ " out=" ++ Out)
                end
            )
        end
    end.

%% Model-fidelity regression: every expected value below was observed from the COMPILED runtime
%% (build/alien --run), then proven here by the kernel. The negative file asserts the OLD wrong model
%% values; the kernel must reject every one of them (and the opaque non-UTF-8 sub result).
%% Returns Lean kernel theorems pinning runtime-observed `sym`, `int`, `str`, UTF-8 `sub`, and compound map-key semantics.
xal_st_fid_pos_checks() ->
    ("\n-- Model-fidelity theorems (values observed from the compiled runtime)\n" ++ "theorem st_fid_sym_fold : FidTest.aSym (.str \"Hello World\") = .sym \"hello world\" ∧ FidTest.aEqual (FidTest.aSym (.str \"ABC\")) (.sym \"abc\") = FidTest.aTrue ∧ FidTest.aSymToStr (FidTest.aSym (.str \"ABC\")) = .str \"abc\" ∧ FidTest.aStrToSym (.str \"Zz@[`{\") = .sym \"zz@[`{\" ∧ FidTest.aSym (.str \"\\u00c9\") = .sym \"\\u00c9\" ∧ FidTest.aSymToStr .nil = .str \"nil\" ∧ FidTest.aSymToStr FidTest.aTrue = .str \"t\" := by simp <;> model_decide\n" ++ "theorem st_fid_int_parse : FidTest.aInt (.str \"abc\") = .int 0 ∧ FidTest.aInt (.str \"\") = .int 0 ∧ FidTest.aInt (.str \"12abc\") = .int 12 ∧ FidTest.aInt (.str \" 12\") = .int 12 ∧ FidTest.aInt (.str \"-\") = .int 0 ∧ FidTest.aInt (.str \"1.5\") = .int 1 ∧ FidTest.aInt (.str \"+5\") = .int 5 ∧ FidTest.aInt (.str \"1e3\") = .int 1 ∧ FidTest.aInt (.str \"-007\") = .int (-7) ∧ FidTest.aInt (.str \"\\t\\n\\r  9\") = .int 9 ∧ FidTest.aInt (.str \"\\x0b5\") = .int 0 ∧ FidTest.aInt (.str \"- 5\") = .int 0 ∧ FidTest.aInt (.str \"--5\") = .int 0 ∧ FidTest.aInt (.str \"5-\") = .int 5 ∧ FidTest.aInt (.str \"99999999999999999999999\") = .int 99999999999999999999999 ∧ FidTest.aInt (.str \"-99999999999999999999999\") = .int (-99999999999999999999999) ∧ FidTest.aInt (.str \"0x10\") = .int 0 := by model_decide\n" ++ "theorem st_fid_str_print : FidTest.aStr (FidTest.aList [.int 1, .int 2]) = .str \"(1 2)\" ∧ FidTest.aStr (.pair (.int 1) (.int 2)) = .str \"(1 . 2)\" ∧ FidTest.aStr (.pair (.int 1) (.pair (.int 2) (.int 3))) = .str \"(1 2 . 3)\" ∧ FidTest.aStr (FidTest.aList [.int 1, FidTest.aList [.int 2, .int 3], .nil]) = .str \"(1 (2 3) nil)\" ∧ FidTest.aStr (FidTest.aList [.str \"a\\nb\\\"c\\\\\", .sym \"q\", .int (-5)]) = .str \"(\\\"a\\\\nb\\\\\\\"c\\\\\\\\\\\" q -5)\" ∧ FidTest.aStr (.vec [.int 1, .str \"a\", .sym \"b\", .vec []]) = .str \"#(1 \\\"a\\\" b #())\" ∧ FidTest.aStr (FidTest.aList [.sym \"quote\", .sym \"a\"]) = .str \"'a\" ∧ FidTest.aStr (FidTest.aList [.sym \"quote\", .int 1, .int 2]) = .str \"(quote 1 2)\" ∧ FidTest.aStr (.map []) = .str \"#<map:0>\" ∧ FidTest.aStr (FidTest.aI64VecMake (.int 3) (.int 0)) = .str \"#<i64-vec:3>\" ∧ FidTest.aStr (FidTest.aList [FidTest.aTrue, .nil, .int 100000000000000000000]) = .str \"(t nil 100000000000000000000)\" ∧ FidTest.aStr (.str \"raw\") = .str \"raw\" ∧ FidTest.aNumToStr (.int (-12)) = .str \"-12\" := by first | model_decide | (simp <;> model_decide)\n" ++ "theorem st_fid_sub_valid : FidTest.aSubstring (.str \"h\\u00e9llo\") (.int 0) (.int 3) = .str \"h\\u00e9\" ∧ FidTest.aSubstring (.str \"h\\u00e9llo\") (.int 1) (.int 3) = .str \"\\u00e9\" := by model_decide\n" ++ "theorem st_fid_sym_bar : FidTest.aStr (FidTest.aList [.sym \"a b\", .sym \"nil\", .sym \"12\", .sym \"\", .sym \"x|y\", .sym \"plain\"]) = .str \"(|a b| |nil| |12| || |x\\\\|y| plain)\" ∧ FidTest.aStr (FidTest.aList [.sym \"-3\", .sym \"-\", .sym \"#t\", .sym \"a.b\", .sym \"1.5\", .sym \"q)\"]) = .str \"(|-3| - |#t| a.b |1.5| |q)|)\" ∧ FidTest.aStr (.sym \"a b\") = .str \"a b\" := by first | model_decide | (simp <;> model_decide)\n" ++ "theorem st_fid_sym_float : FidTest.aStr (FidTest.aList [.sym \"1.5\", .sym \"-0.0\", .sym \"1e5\", .sym \"2E-3\", .sym \"+1.25\", .sym \"1.0e+22\", .sym \"1.\", .sym \".5\", .sym \"1e\", .sym \"e5\", .sym \"1e+\", .sym \"1.2.3\", .sym \"0x1f\", .sym \"1/2\", .sym \"inf\", .sym \"nan\"]) = .str \"(|1.5| |-0.0| |1e5| |2E-3| |+1.25| |1.0e+22| 1. .5 1e e5 1e+ 1.2.3 0x1f 1/2 inf nan)\" := by first | model_decide | (simp <;> model_decide)\n" ++ "#print axioms st_fid_sym_fold\n" ++ "#print axioms st_fid_sym_float\n" ++ "#print axioms st_fid_sym_bar\n" ++ "#print axioms st_fid_int_parse\n" ++ "#print axioms st_fid_str_print\n" ++ "theorem st_fid_map_key_get : FidTest.mkey = .sym \"found\" := by simp [FidTest.mkey]\n" ++ "theorem st_fid_map_key_len : FidTest.mlen = .int 1 := by simp [FidTest.mlen]\n" ++ "theorem st_fid_map_key_assoc : FidTest.masc = .pair (.map [(.int 3, .int 4), (.int 1, .int 2)]) (.sym \"v\") := by simp [FidTest.masc]\n" ++ "theorem st_fid_map_key_has : FidTest.mhas = .sym \"yes\" := by simp [FidTest.mhas]\n" ++ "theorem st_fid_map_key_member : FidTest.mmem = .pair (.map [(.int 3, .int 4), (.int 1, .int 2)]) (.pair (.int 9) .nil) := by simp [FidTest.mmem]\n" ++ "theorem st_fid_map_key_del : FidTest.mdel = .int 0 := by simp [FidTest.mdel]\n" ++ "#print axioms st_fid_sub_valid\n" ++ "#print axioms st_fid_map_key_get\n" ++ "#print axioms st_fid_map_key_len\n" ++ "#print axioms st_fid_map_key_assoc\n" ++ "#print axioms st_fid_map_key_has\n" ++ "#print axioms st_fid_map_key_member\n" ++ "#print axioms st_fid_map_key_del\n").

%% (The old `neg_f32_neg0_diff` -- aEqual of two f32 vectors = nil -- is intentionally NOT in the table: it needs Float.beq, which the
%% kernel cannot evaluate, so neither it nor its true counterpart can be decided; a negative that cannot be paired with a
%% provable counterpart would be vacuous.)
%% Negative fidelity table: one entry per OLD (wrong) model value.  Each entry is
%%   #(name lhs wrong-rhs right-rhs tactic)
%% and yields two theorems proved/refuted with the SAME tactic: `neg_<name>` (lhs = wrong) which the kernel must REFUSE
%% and `pos_<name>` (lhs = right) which it must ACCEPT.  The pair makes each negative non-vacuous: it can fail only
%% because the statement is false, not because the tactic is too weak for the term.
%% Shared Lean decision tactic used identically on paired positive and negative model-fidelity theorems.
xal_st_fid_tac_decide() ->
    "first | model_decide | (try simp; try model_decide)".

%% Constructs a paired positive/negative model-fidelity test entry comparing an old wrong value against the true value.
xal_st_fid_entry(Nm, Lhs, Wrong, Right, Tac) ->
    al_vec([Nm, Lhs, Wrong, Right, Tac, nil]).

%% Entry whose TRUE counterpart is a custom proposition (`posfull`, text after "theorem pos_<name> : ") because the exact
%% right-hand value is not kernel-evaluable (Lean's Float arithmetic is irreducible): the counterpart states the
%% constructor shape instead, which is what refutes the old wrong value.
xal_st_fid_entry_shape(Nm, Lhs, Wrong, Posfull, Tac) ->
    al_vec([Nm, Lhs, Wrong, nil, Tac, Posfull]).

%% Table of paired runtime-fidelity assertions proving current semantics and refuting old erroneous model outputs.
xal_st_fid_table() ->
    Td = xal_st_fid_tac_decide(),
    SubOk = ".str [104, 195]",
    SubLhs = "FidTest.aSubstring (.str \"h\\u00e9llo\") (.int 0) (.int 2)",
    Mp = "(.map [(.int 3, .int 4), (.int 1, .int 2)])",
    [
        xal_st_fid_entry("sym_nofold", "FidTest.aSym (.str \"ABC\")", ".sym \"ABC\"", ".sym \"abc\"", Td),
        xal_st_fid_entry("int_nil", "FidTest.aInt (.str \"abc\")", ".nil", ".int 0", Td),
        xal_st_fid_entry("int_lenient", "FidTest.aInt (.str \"12abc\")", ".nil", ".int 12", Td),
        xal_st_fid_entry(
            "sym_bar_raw",
            "FidTest.aStr (FidTest.aList [.sym \"a b\"])",
            ".str \"(a b)\"",
            ".str \"(|a b|)\"",
            Td
        ),
        xal_st_fid_entry(
            "str_empty",
            "FidTest.aStr (FidTest.aList [.int 1, .int 2])",
            ".str \"\"",
            ".str \"(1 2)\"",
            Td
        ),
        xal_st_fid_entry(
            "sub_err",
            SubLhs,
            "FidTest.aUnmodelled \"non-utf8-sub\" (.pair (.str \"h\\u00e9llo\") (.pair (.int 0) (.int 2)))",
            SubOk,
            Td
        ),
        xal_st_fid_entry("sub_str", SubLhs, ".str \"h\"", SubOk, Td),
        xal_st_fid_entry("symstr_nil", "FidTest.aSymToStr .nil", ".nil", ".str \"nil\"", Td),
        xal_st_fid_entry_shape(
            "f32_add_nil",
            "FidTest.aAdd (FidTest.aF32VecRef (FidTest.aF32VecMake (.int 1) (.int 1)) (.int 0)) (FidTest.aF32VecRef (FidTest.aF32VecMake (.int 1) (.int 2)) (.int 0))",
            ".nil",
            "∃ b, FidTest.aAdd (FidTest.aF32VecRef (FidTest.aF32VecMake (.int 1) (.int 1)) (.int 0)) (FidTest.aF32VecRef (FidTest.aF32VecMake (.int 1) (.int 2)) (.int 0)) = FidTest.AVal.float b := ⟨_, rfl⟩",
            Td
        ),
        xal_st_fid_entry("map_key_get", "FidTest.mkey", ".nil", ".sym \"found\"", "simp [FidTest.mkey]"),
        xal_st_fid_entry("map_key_len", "FidTest.mlen", ".int 2", ".int 1", "simp [FidTest.mlen]"),
        xal_st_fid_entry(
            "map_key_assoc",
            "FidTest.masc",
            ".nil",
            (".pair " ++ Mp ++ " (.sym \"v\")"),
            "simp [FidTest.masc]"
        ),
        xal_st_fid_entry(
            "map_key_has",
            "FidTest.mhas",
            ".sym \"no\"",
            ".sym \"yes\"",
            "simp [FidTest.mhas]"
        ),
        xal_st_fid_entry(
            "map_key_member",
            "FidTest.mmem",
            ".nil",
            (".pair " ++ Mp ++ " (.pair (.int 9) .nil)"),
            "simp [FidTest.mmem]"
        ),
        xal_st_fid_entry("map_key_del", "FidTest.mdel", ".int 1", ".int 0", "simp [FidTest.mdel]")
    ].

%% Renders positive `theorem pos_<name>` lines from a fidelity table to confirm tactics prove the true values.
xal_st_fid_pos_lines(Tab) ->
    case (Tab =:= nil orelse Tab =:= []) of
        true -> nil;
        false ->
            E = al_car(Tab),
            al_cons(case al_null(al_at(E, 5)) of
    true -> ("theorem pos_" ++ al_at(E, 0) ++ " : " ++ al_at(E, 1) ++ " = " ++ al_at(E, 3) ++ " := by " ++ al_at(E, 4));
    false -> ("theorem pos_" ++ al_at(E, 0) ++ " : " ++ al_at(E, 5))
end, xal_st_fid_pos_lines(al_cdr(Tab)))
    end.

%% Renders negative `theorem neg_<name>` lines from a fidelity table that the Lean kernel must refute.
xal_st_fid_neg_lines(Tab) ->
    case (Tab =:= nil orelse Tab =:= []) of
        true -> nil;
        false ->
            E = al_car(Tab),
            al_cons(("theorem neg_" ++ al_at(E, 0) ++ " : " ++ al_at(E, 1) ++ " = " ++ al_at(E, 2) ++ " := by " ++ al_at(E, 4)), xal_st_fid_neg_lines(al_cdr(Tab)))
    end.

%% Counts newline bytes in a string prefix to compute exact 1-based line numbers for negative theorem files.
xal_st_count_nl(S, I, N, Acc) ->
    J = bytes_find_byte(S, I, 10),
    case ((J < 0) orelse (J >= N)) of
        true -> Acc;
        false -> xal_st_count_nl(S, al_wrap((J + 1)), N, al_wrap((Acc + 1)))
    end.

%% Line numbers (1-based) of every Lean ": error" diagnostic in `out` ("<file>:<line>:<col>: error: ...").
%% Tests whether a byte is an ASCII decimal digit (`0`..`9`) while parsing Lean diagnostic line numbers.
xal_st_digit_p(C) ->
    ((C >= 48) andalso (C =< 57)).

%% Scans backwards over contiguous ASCII digits to locate the start of a line or column number in Lean diagnostics.
xal_st_digits_back(S, J) ->
    case ((J >= 0) andalso al_truthy(xal_st_digit_p(al_at(S, J)))) of
        true -> xal_st_digits_back(S, al_wrap((J - 1)));
        false -> J
    end.

%% Parses every `<file>:<line>:<col>: error` diagnostic in Lean output into a list of 1-based error line numbers.
xal_st_err_lines_loop(Out, I, N, Acc) ->
    J = string_find(Out, ": error", I),
    case (J < 0) of
        true -> lists:reverse(Acc);
        false ->
            Cend = al_wrap((J - 1)),
            Cstart = xal_st_digits_back(Out, Cend),
            Lend = al_wrap((Cstart - 1)),
            Lstart = xal_st_digits_back(Out, Lend),
            Ok = ((Cstart < Cend) andalso
                (Cstart >= 0) andalso
                (al_at(Out, Cstart) =:= 58) andalso
                (Lstart < Lend) andalso
                (Lstart >= 0) andalso
                (al_at(Out, Lstart) =:= 58)),
            xal_st_err_lines_loop(
                Out,
                al_wrap((J + 7)),
                N,
                al_cons(case al_truthy(Ok) of
                    true -> al_int(al_sub(Out, al_wrap((Lstart + 1)), al_wrap((Lend + 1))));
                    false -> -1
                end, Acc)
            )
    end.

%% Extracts all 1-based line numbers carrying `: error` diagnostics from Lean kernel output.
xal_st_err_lines(Out) ->
    xal_st_err_lines_loop(Out, 0, al_len(Out), nil).

%% Checks whether every element of `xs` occurs in `ys` (used to verify exact line-set equality on negative tests).
xal_st_sublist_p(Xs, Ys) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case al_truthy(member(al_car(Xs), Ys)) of
            true -> xal_st_sublist_p(al_cdr(Xs), Ys);
            false -> nil
        end
    end.

%% Builds the consecutive list of expected 1-based line numbers for a block of one-line negative theorems.
xal_st_seq_lines(Start, N, Acc) ->
    case (N =< 0) of
        true -> lists:reverse(Acc);
        false -> xal_st_seq_lines(al_wrap((Start + 1)), al_wrap((N - 1)), al_cons(Start, Acc))
    end.

%% LOW-3: a negative theorem only counts as REFUTED when Lean reports a refutation-kind error (decide proved the
%% proposition false / rfl failed / simp left an unsolved goal), never an elaboration error (unknown identifier or
%% constructor, parse error, failed instance, ill-typed statement) -- those would "refute" the old value vacuously.
%% Finds the byte offset of the next `: error` marker in Lean output to slice per-diagnostic chunks.
xal_st_next_err(Out, I, N) ->
    J = string_find(Out, ": error", I),
    case (J < 0) of
        true -> N;
        false -> J
    end.

%% Reports whether a diagnostic chunk contains any substring from a list of error-pattern markers.
xal_st_any_contains_p(Hay, Needles) ->
    case (Needles =:= nil orelse Needles =:= []) of
        true -> nil;
        false -> case al_truthy(xal_str_contains_p(Hay, al_car(Needles))) of
            true -> true;
            false -> xal_st_any_contains_p(Hay, al_cdr(Needles))
        end
    end.

%% Ensures a Lean error is a genuine proof refutation rather than a vacuous parse, name, or type-elaboration failure.
%% A failed `_h_reqN` auto-parameter counts: Lean only reports it after the whole `first | ...` tactic block failed
%% to discharge a real precondition at a call site, and its companion diagnostic is the losing tactic's own
%% "could not prove the goal". Neither can be produced by an unknown name, a parse error or an ill-typed statement.
xal_st_refutation_kind_p(Chunk) ->
    case (not al_truthy(xal_st_any_contains_p(
        Chunk,
        [
            "nknown identifier",
            "nknown constant",
            "nknown constructor",
            "nknown namespace",
            "lean.unknown",
            "lean.invalid",
            "nexpected token",
            "failed to synthesize",
            "Invalid dotted",
            "Type mismatch",
            "application type mismatch"
        ]
    ))) of
        true ->
            xal_st_any_contains_p(
                Chunk,
                [
                    "proved that the proposition",
                    "made no progress",
                    "unsolved goals",
                    "`rfl` failed",
                    "rfl' failed",
                    "decide` failed",
                    "failed to reduce",
                    "could not synthesize default value for parameter",
                    "could not prove the goal"
                ]
            );
        false -> nil
    end.

%% Validates that every `: error` diagnostic chunk in Lean output satisfies `xal-st-refutation-kind-p`.
xal_st_kinds_loop(Out, I, N) ->
    J = xal_st_next_err(Out, I, N),
    case (J >= N) of
        true -> true;
        false ->
            K = xal_st_next_err(Out, al_wrap((J + 7)), N),
            case al_truthy(xal_st_refutation_kind_p(al_sub(Out, J, K))) of
                true ->
                    xal_st_kinds_loop(Out, al_wrap((J + 7)), N);
                false -> nil
            end
    end.

%% Verifies that all errors reported on a negative fidelity file are genuine proof refutations.
xal_st_err_kinds_ok(Out) ->
    xal_st_kinds_loop(Out, 0, al_len(Out)).

%% Prepares and writes the generated negative theorems (one per line, each starting at a known line)
%% and returns (vec neg-path want).
% !caps: !fs
xal_st_fid_prep_neg(TmpDir, Name, LeanCode, NegLines) ->
    Prefix = (LeanCode ++ "\n-- Old (wrong) model values: the kernel must refuse every one of these\n"),
    Base = xal_st_count_nl(Prefix, 0, al_len(Prefix), 0),
    NegPath = (TmpDir ++ "/" ++ Name ++ "_neg.lean"),
    Txt = (Prefix ++ xal_join(NegLines, "\n") ++ "\n"),
    Want = xal_st_seq_lines(al_wrap((Base + 1)), xal_proper_list_len(NegLines), nil),
    write_file(NegPath, Txt),
    al_vec([NegPath, Want]).

%% Evaluates a negative theorem run result `nx` against expected error lines `want`,
%% returning (vec ok detail): ok iff the kernel reports an error on EVERY negative line and on NO other line.
xal_st_fid_eval_neg(Nx, Want) ->
    Nout = (al_nth(1, Nx) ++ al_nth(2, Nx)),
    Got = xal_st_err_lines(Nout),
    Ok = case (not (al_car(Nx) =:= 0)) of
        true ->
            case al_truthy(xal_st_sublist_p(Want, Got)) of
                true ->
                    case al_truthy(xal_st_sublist_p(Got, Want)) of
                        true ->
                            xal_st_err_kinds_ok(Nout);
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    al_vec([
        Ok,
        case al_truthy(Ok) of
            true -> ("refused=" ++ al_str(xal_proper_list_len(Want)));
            false -> ("neg_rc=" ++ al_str(al_car(Nx)) ++ " expected_error_lines=" ++ al_str(Want) ++ " got=" ++ al_str(Got) ++ " neg_out=" ++ Nout)
        end
    ]).

%% Prepares the positive and paired-negative Lean files testing runtime-observed `sym`, `int`, `str`, `sub`, and map-key fidelity.
% !caps: !fs
xal_st_prep_model_fidelity(LeanBin, TmpDir, UsePre) ->
    case (LeanBin =:= nil orelse LeanBin =:= []) of
        true -> al_vec([skip]);
        false ->
            Src = ("(defun f-sym (s) (sym s))\n" ++ "(defun f-int (s) (int s))\n" ++ "(defun f-ston (s) (string-to-number s))\n" ++ "(defun f-str (x) (str x))\n" ++ "(defun f-sub (s i j) (sub s i j))\n" ++ "(defun f-sym-eq () (equal (sym \"ABC\") 'abc))\n" ++ "(defun f-symstr () (symbol-to-string (sym \"ABC\")))\n" ++ "(defun f-pr () (str (list 1 2)))\n" ++ "(def mkey () (map-get (map (map 1 2 3 4) 'found) (map 3 4 1 2)))\n" ++ "(def mlen () (map-len (map-put (map-put (map) (map 1 2 3 4) 'a) (map 3 4 1 2) 'b)))\n" ++ "(def masc () (assoc (map 3 4 1 2) (list (cons (map 1 2 3 4) 'v))))\n" ++ "(def mhas () (if (map-has (map (map 1 2 3 4) 1) (map 3 4 1 2)) 'yes 'no))\n" ++ "(def mmem () (member (map 3 4 1 2) (list 7 (map 1 2 3 4) 9)))\n" ++ "(def mdel () (map-len (map-del (map (map 1 2 3 4) 'a) (map 3 4 1 2))))\n"),
            Pres = xal_parse_lisp(Src),
            case al_null(al_car(Pres)) of
                true -> al_vec([done, nil, al_cdr(Pres)]);
                false ->
                    {values, Ok, LeanCode, _Dcnt, _Lcnt} = xal_translate_program_opts(al_cdr(Pres), "FidTest", UsePre),
                    case (Ok =:= nil orelse Ok =:= []) of
                        true -> al_vec([done, nil, LeanCode]);
                        false ->
                            Scoped = (LeanCode ++ xal_st_lean_model_scope("FidTest")),
                            Tab = xal_st_fid_table(),
                            PosPath = (TmpDir ++ "/fid_pos.lean"),
                            PosLean = (Scoped ++ "\ntheorem st_fid_ext : FidTest.f_sym_eq = FidTest.aTrue ∧ FidTest.f_symstr = .str \"abc\" ∧ FidTest.f_pr = .str \"(1 2)\" := by first | model_decide | (simp [FidTest.f_sym_eq, FidTest.f_symstr, FidTest.f_pr] <;> model_decide)\n" ++ xal_st_fid_pos_checks() ++ "\n-- TRUE counterparts of every negative below (same tactic): the negatives fail only because they are false\n" ++ xal_join(xal_st_fid_pos_lines(Tab), "\n") ++ "\n"),
                            NoSorrySrc = (not al_truthy(xal_str_contains_p(PosLean, "sorry"))),
                            NegPrep = xal_st_fid_prep_neg(TmpDir, "fid", Scoped, xal_st_fid_neg_lines(Tab)),
                            NegPath = al_at(NegPrep, 0),
                            Want = al_at(NegPrep, 1),
                            write_file(PosPath, PosLean),
                            al_vec([
                                run,
                                [["fid_pos", PosPath], ["fid_neg", NegPath]],
                                al_vec([PosPath, NegPath, Want, NoSorrySrc])
                            ])
                    end
            end
    end.

%% Verifies positive fidelity proofs pass Lean and every old wrong assertion is refuted on its exact line.
% !caps: (!io !exec)
xal_st_finish_model_fidelity(LeanBin, TmpDir, Prep, ResMap, UsePre) ->
    Tag = al_at(Prep, 0),
    case (Tag =:= skip) of
        true -> xal_st_skip("model-fidelity-lean4");
        false -> case (Tag =:= done) of
            true -> xal_st_report("model-fidelity-lean4", al_at(Prep, 1), al_at(Prep, 2));
            false -> St = al_at(Prep, 2),
            PosPath = al_at(St, 0),
            NegPath = al_at(St, 1),
            Want = al_at(St, 2),
            NoSorrySrc = al_at(St, 3),
            Px = xal_st_get_lean_res(LeanBin, TmpDir, ResMap, "fid_pos", PosPath, UsePre),
            Nx = xal_st_get_lean_res(LeanBin, TmpDir, ResMap, "fid_neg", NegPath, UsePre),
            Nr = xal_st_fid_eval_neg(Nx, Want),
            Prc = al_nth(0, Px),
            Pout = al_nth(1, Px),
            Perr = al_nth(2, Px),
            NoSorryAx = xal_st_no_sorry_ax_p(Pout, Perr),
            NoWarn = xal_st_no_warn_p(Pout, Perr),
            Pass = case (Prc =:= 0) of
                true ->
                    case al_truthy(al_at(Nr, 0)) of
                        true ->
                            case al_truthy(NoSorrySrc) of
                                true ->
                                    case al_truthy(NoSorryAx) of true -> NoWarn; false -> nil end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            xal_st_report(
                "model-fidelity-lean4",
                Pass,
                case al_truthy(Pass) of
                    true -> ("exit=0 sorry=0 old_wrong_values_each_refused (true counterparts proved) " ++ al_at(Nr, 1));
                    false -> ("pos_rc=" ++ al_str(Prc) ++ " pos_err=" ++ Perr ++ " pos_out=" ++ Pout ++ " " ++ al_at(Nr, 1))
                end
            )
        end
    end.

%% t iff the program translates and the emitted Lean contains `needle` ("" = any).
xal_st_translates_with_p(Forms, Mod, Needle) ->
    {values, Ok, LeanCode, Dcnt, Lcnt} = xal_translate_program(Forms, Mod),
    case (Ok =:= nil orelse Ok =:= []) of
        true -> nil;
        false -> xal_str_contains_p(LeanCode, Needle)
    end.

%% Reader parity + fail-closed constructor forms (no lean needed).
%% Corpus of tricky Alien syntax (bar-escaped symbols, strings, dotted pairs, vectors, comments) for reader parity checks.
xal_st_reader_corpus() ->
    [
        "(eq (quote |\"|) (quote |\"|))",
        "'|a b| '|a\\|b| |Mixed Case|",
        "\"x\\qy\\n\" \"tab\\there\" \"\"",
        "(a . b) (a b . c) (a |.| b)",
        "#(1 2 #(3)) '#(a)",
        "; comment with |bar and \"quote\n (x) ; trailing",
        "ABC aBc 'XyZ",
        "'''x ''(a)",
        "-5 +5 007 - -x 1/2 1e 1. .5 0x1f a.b e5",
        "'|1.5| '|-0.0| '|nil| '|| (quote |t|)"
    ].

%% Corpus of float literals (bare, quoted, nested in vectors/pairs) that `xal-parse-lisp` must reject.
xal_st_reader_float_bad() ->
    ["1.5", "-0.0", "'(a 1e5)", "#(1 2.5e3)", "(f (list 2E-3 +1.25 1.0e+22))", "'(a . 1.5)"].

%% Verifies `xal-parse-lisp` returns ASTs `equal` to the compiler's builtin `parse-lisp` on every corpus snippet.
% -spec xal_st_reader_all_agree_p(xal_strlist()) -> boolean().
xal_st_reader_all_agree_p(Srcs) ->
    xal_list_all_p(
        fun(S) -> R = xal_parse_lisp(S),
            case al_truthy(al_car(R)) of true -> (al_cdr(R) =:= parse_lisp(S)); false -> nil end end,
        Srcs
    ).

%% Offline self-test verifying reader parity with `parse-lisp`, bar-escaped symbol extraction, and f64 literal rejection.
% !caps: !io
xal_st_reader_parity() ->
    Agree = xal_st_reader_all_agree_p(xal_st_reader_corpus()),
    BadRej = xal_st_all_parse_fail_p(xal_st_reader_float_bad()),
    R1 = xal_parse_lisp("(eq (quote |\"|) (quote |\"|))"),
    EqForm = al_car(al_cdr(R1)),
    TwoArgs = (xal_proper_list_len(al_cdr(EqForm)) =:= 2),
    Qsym = al_car(al_cdr(al_car(al_cdr(EqForm)))),
    SymOk = (al_str(Qsym) =:= "\""),
    R2 = xal_parse_lisp("'|a\\|b|"),
    EscOk = (al_str(al_car(al_cdr(al_car(al_cdr(R2))))) =:= "a|b"),
    R3 = xal_parse_lisp("(def f (x) (if (eq (quote |\"|) (quote |\"|)) 111 222))"),
    LeanOk = case al_truthy(al_car(R3)) of
        true -> xal_st_translates_with_p(al_cdr(R3), "RdrTest", "(aEq (AVal.sym \"\\\"\") (AVal.sym \"\\\"\"))");
        false -> nil
    end,
    Pass = case al_truthy(Agree) of
        true ->
            case al_truthy(BadRej) of
                true ->
                    case al_truthy(TwoArgs) of
                        true ->
                            case al_truthy(SymOk) of
                                true ->
                                    case al_truthy(EscOk) of true -> LeanOk; false -> nil end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    xal_st_report(
        "reader-parity-parse-lisp",
        Pass,
        case al_truthy(Pass) of
            true -> ("corpus=" ++ al_str(xal_proper_list_len(xal_st_reader_corpus())) ++ " agrees with builtin parse-lisp; |\"| and |a\\|b| symbols; float literals rejected");
            false ->
                ("agree=" ++ case al_truthy(Agree) of
            true -> "t";
            false -> "nil"
        end ++ " bad_rej=" ++ case al_truthy(BadRej) of
            true -> "t";
            false -> "nil"
        end ++ " two_args=" ++ case al_truthy(TwoArgs) of
            true -> "t";
            false -> "nil"
        end ++ " sym=" ++ case al_truthy(SymOk) of
            true -> "t";
            false -> "nil"
        end ++ " esc=" ++ case al_truthy(EscOk) of
            true -> "t";
            false -> "nil"
        end ++ " lean=" ++ case al_truthy(LeanOk) of
            true -> "t";
            false -> "nil"
        end)
        end
    ).

%% Offline self-test confirming the Lean kernel-output gate rejects every compiler-trust escape hatch, not only sorry.
% !caps: !io
xal_st_kernel_trust_reject() ->
    Clean = xal_st_no_sorry_ax_p("'st_ok' does not depend on any axioms\n", ""),
    SorryRej = (not al_truthy(xal_st_no_sorry_ax_p("'st_bad' depends on axioms: [sorryAx]\n", ""))),
    NatRej = (not al_truthy(xal_st_no_sorry_ax_p("'st_bad' depends on axioms: [st_bad._native.decide.ax_1_1]\n", ""))),
    NdRej = (not al_truthy(xal_st_no_sorry_ax_p("", "'st_bad' depends on axioms: [st_bad._native.native_decide.ax_1_1]\n"))),
    OrbRej = (not al_truthy(xal_st_no_sorry_ax_p("'st_bad' depends on axioms: [Lean.ofReduceBool]\n", ""))),
    TcRej = (not al_truthy(xal_st_no_sorry_ax_p("'st_bad' depends on axioms: [Lean.trustCompiler]\n", ""))),
    AllowOk = xal_st_no_sorry_ax_p("'st_ok' depends on axioms: [propext,\n Classical.choice,\n Quot.sound]\n", ""),
    OtherRej = (not al_truthy(xal_st_no_sorry_ax_p("'st_bad' depends on axioms: [propext, Evil.ax]\n", ""))),
    Pass = case al_truthy(Clean) of
        true ->
            case al_truthy(SorryRej) of
                true ->
                    case al_truthy(NatRej) of
                        true ->
                            case al_truthy(NdRej) of
                                true ->
                                    case al_truthy(OrbRej) of
                                        true ->
                                            case al_truthy(TcRej) of
                                                true ->
                                                    case al_truthy(AllowOk) of true -> OtherRej; false -> nil end;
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
    xal_st_report(
        "kernel-trust-axioms-rejected",
        Pass,
        case al_truthy(Pass) of
            true -> "sorryAx, _native.decide, native_decide, ofReduceBool and trustCompiler rejected; only propext/Classical.choice/Quot.sound allowed";
            false ->
                ("clean=" ++ case al_truthy(Clean) of
            true -> "t";
            false -> "nil"
        end ++ " sorry=" ++ case al_truthy(SorryRej) of
            true -> "t";
            false -> "nil"
        end ++ " native=" ++ case al_truthy(NatRej) of
            true -> "t";
            false -> "nil"
        end ++ " native_decide=" ++ case al_truthy(NdRej) of
            true -> "t";
            false -> "nil"
        end ++ " ofReduceBool=" ++ case al_truthy(OrbRej) of
            true -> "t";
            false -> "nil"
        end ++ " trustCompiler=" ++ case al_truthy(TcRej) of
            true -> "t";
            false -> "nil"
        end ++ " allowlist=" ++ case al_truthy(AllowOk) of
            true -> "t";
            false -> "nil"
        end ++ " other_axiom=" ++ case al_truthy(OtherRej) of
            true -> "t";
            false -> "nil"
        end)
        end
    ).

%% Offline self-test confirming bare nullary ADT constructors fail closed in expression position while `(None)` works.
% !caps: !io
xal_st_bare_ctor_reject() ->
    Bad = [
        "(data Opt (Some (v i64)) None) (def m () (str None))",
        "(data Opt (Some (v i64)) None) (def m () (match None ((Some z) z) (None 0)))",
        "(data Opt (Some (v i64)) None) (def m () (equal None None))",
        "(data Opt (Some (v i64)) None) (def m () (list None (Some 1)))"
    ],
    Good = xal_parse_lisp("(data Opt (Some (v i64)) None) (def m () (str (None))) (def n () (match (None) ((Some z) z) (None 0)))"),
    GoodOk = case al_truthy(al_car(Good)) of
        true -> xal_st_translates_with_p(al_cdr(Good), "BareTest", "");
        false -> nil
    end,
    Rej = xal_st_all_rejected_p(Bad),
    Pass = case al_truthy(Rej) of true -> GoodOk; false -> nil end,
    xal_st_report(
        "bare-nullary-ctor-fail-closed",
        Pass,
        case al_truthy(Pass) of
            true -> "bare nullary constructor in expression position rejected (function value at runtime); (None) and the pattern None accepted";
            false ->
                ("rejected=" ++ case al_truthy(Rej) of
            true -> "t";
            false -> "nil"
        end ++ " good=" ++ case al_truthy(GoodOk) of
            true -> "t";
            false -> "nil"
        end)
        end
    ).

%% One negative source per primitive name: a call with the parameter list `params` (also the argument list) when
%% `call` is true, else a bare reference as a value.
% local
% -spec xal_st_native_prim_srcs(list(string()), boolean(), string(), list(string())) -> list(string()).
xal_st_native_prim_srcs(Ops, Call, Params, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Acc;
        false ->
            xal_st_native_prim_srcs(
                al_cdr(Ops),
                Call,
                Params,
                al_cons(case al_truthy(Call) of
                    true -> ("(def f (" ++ Params ++ ") (" ++ al_car(Ops) ++ " " ++ Params ++ "))");
                    false -> ("(def g () " ++ al_car(Ops) ++ ")")
                end, Acc)
            )
    end.

%% Offline self-test confirming every native byte/word primitive without a Lean model fails closed in call and in value
%% position (a first-class reference would otherwise extract to an unbound or user-aliased Lean name), while a local
%% binding that reuses a primitive's name is still an ordinary variable. A constrained generic returning a native byte
%% scan's i64 as its type variable fails in the T9C audit itself, with the trait error.
% !caps: !io
xal_st_native_prim_reject() ->
    Ops = [
        "bytes-find-non-ascii",
        "bytes-find-html-special",
        "u8-vec-copy-str",
        "u8-vec-copy-str-2d",
        "u8-vec-blit-2d",
        "strbuf-push-backref!",
        "bytes-f64-at",
        "bytes-f32-at",
        "bytes-f64be-at",
        "bytes-ascii-upcase",
        "bytes-ascii-downcase",
        "strbuf-push-f64!",
        "strbuf-push-f32!"
    ],
    Ops4 = ["bytes-xxh32", "bytes-xxh64", "bytes-xxh64-low"],
    Ops1 = ["f64->bits", "bits->f64"],
    Calls = xal_st_native_prim_srcs(
        Ops,
        true,
        "a b",
        xal_st_native_prim_srcs(Ops4, true, "s a b k", xal_st_native_prim_srcs(Ops1, true, "a", nil))
    ),
    Values = xal_st_native_prim_srcs(
        Ops,
        nil,
        "",
        xal_st_native_prim_srcs(Ops4, nil, "", xal_st_native_prim_srcs(Ops1, nil, "", nil))
    ),
    Alias = [
        "(def bytes_ascii_upcase () 42) (def h () bytes-ascii-upcase)",
        "(def h ((xs (list i64))) -> (list i64) (cons bytes-f64-at xs))"
    ],
    Good = xal_parse_lisp("(def ok-p (bytes-f64-at) bytes-f64-at) (def ok-l () (let ((fxmulhi 3)) (+ fxmulhi 1)))"),
    GoodOk = case al_truthy(al_car(Good)) of
        true -> xal_st_translates_with_p(al_cdr(Good), "NativeOk", "");
        false -> nil
    end,
    Needle = "No Lean model for native primitive ",
    CallRej = xal_st_all_rejected_with_p(Calls, Needle),
    ValRej = xal_st_all_rejected_with_p((Values ++ Alias), Needle),
    Sh = "(trait (Sh a) (shw ((x a)) -> str)) (impl (Sh i64) (def shw ((x i64)) -> str \"i\")) (def (bad (a Sh)) ((x a) (s str)) -> a ",
    T9cRej = case al_truthy(xal_st_all_rejected_with_p(
        [
            (Sh ++ "(bytes-find-byte s 0 60))"),
            (Sh ++ "(bytes-find-html-special s 0))"),
            (Sh ++ "(crc32-ieee-str 0 s 0 0))"),
            (Sh ++ "(crc32-ieee-u8-vec 0 (u8-vec-make 0 0) 0 0))"),
            (Sh ++ "(adler32-update 1 s 0 0))"),
            (Sh ++ "(adler32-combine 1 1 0))"),
            (Sh ++ "(u8-vec-u16-at (u8-vec-make 8 0) 0))"),
            (Sh ++ "(u8-vec-u32-at (u8-vec-make 8 0) 0))"),
            (Sh ++ "(u8-vec-u56-at (u8-vec-make 8 0) 0))")
        ],
        "Trait error: return in constrained generic bad expected a, got i64"
    )) of
        true ->
            xal_st_all_rejected_with_p(
                [
                    (Sh ++ "(u8-vec-set-u16 (u8-vec-make 8 0) 0 1))"),
                    (Sh ++ "(u8-vec-set-u32 (u8-vec-make 8 0) 0 1))"),
                    (Sh ++ "(u8-vec-set-u56 (u8-vec-make 8 0) 0 1))"),
                    (Sh ++ "(u8-vec-copy (u8-vec-make 8 0) 0 (u8-vec-make 8 0) 0 0))"),
                    (Sh ++ "(u8-vec-fill (u8-vec-make 8 0) 0 0 0))")
                ],
                "Trait error: return in constrained generic bad expected a, got u8-vec"
            );
        false -> nil
    end,
    Pass = case al_truthy(CallRej) of
        true ->
            case al_truthy(ValRej) of
                true ->
                    case al_truthy(GoodOk) of true -> T9cRej; false -> nil end;
                false -> nil
            end;
        false -> nil
    end,
    xal_st_report(
        "native-primitive-fail-closed",
        Pass,
        case al_truthy(Pass) of
            true -> ("15 unmodeled native primitives rejected in call and value position; bound locals with their names accepted; " ++ "i64 byte-scan results returned as a type variable fail the T9C audit");
            false ->
                ("calls=" ++ case al_truthy(CallRej) of
            true -> "t";
            false -> "nil"
        end ++ " values=" ++ case al_truthy(ValRej) of
            true -> "t";
            false -> "nil"
        end ++ " good=" ++ case al_truthy(GoodOk) of
            true -> "t";
            false -> "nil"
        end ++ " t9c=" ++ case al_truthy(T9cRej) of
            true -> "t";
            false -> "nil"
        end)
        end
    ).

%% Findings HIGH-1 (data-constructor representation), HIGH-2 (typed i64 range), LOW (bare nullary constructor).
%% Every expected value was observed from the COMPILED runtime (build/alien --run); the runtime's numeric ADT tag ids
%% (printed as numbers, compilation dependent) are unmodelled, and out-of-range typed i64 values trap (-> AVal.err).
%% Paired fidelity table pinning opaque ADT tags, 61/64-bit typed i64 overflow guards, injective tags, and bigint literal shifts.
xal_st_sound2_entries() ->
    Td = xal_st_fid_tac_decide(),
    Tagv = "Fid2.AVal.vec [.err \"__data_3:opt:some\", .int 5]",
    Ovf = "Fid2.aUnmodelled \"vec-ref-err\" (.pair (.err \"i64-range\") (.int 1))",
    [
        xal_st_fid_entry(
            "data_str",
            "Fid2.dstr",
            ".str \"(#(__data_3:opt:some 5) #(__data_3:opt:none) #(__struct_pt 1 2))\"",
            ("Fid2.aUnmodelled \"str\" (Fid2.aList [" ++ Tagv ++ ", .vec [.err \"__data_3:opt:none\"], .rawStruct 0 \"__struct_pt\" [.int 1, .int 2]])"),
            Td
        ),
        xal_st_fid_entry(
            "data_tag",
            "Fid2.dtag",
            ".sym \"__data_3:opt:some\"",
            ("Fid2.aUnmodelled \"vec-ref-err\" (.pair (" ++ Tagv ++ ") (.int 0))"),
            Td
        ),
        xal_st_fid_entry("i64_ret_ovf", "Fid2.fovf", ".int 1152921504606846976", ".err \"i64-range\"", Td),
        xal_st_fid_entry(
            "i64_param_ovf",
            "Fid2.fnegovf",
            ".int (-1152921504606846977)",
            ".err \"i64-range\"",
            Td
        ),
        xal_st_fid_entry("raw_struct_ovf", "Fid2.prawovf", ".int 9223372036854775808", Ovf, Td),
        xal_st_fid_entry("mixed_struct_ovf", "Fid2.mixovf", ".int 1152921504606846976", Ovf, Td),
        xal_st_fid_entry("struct_with_ovf", "Fid2.mixwith", ".int 1152921504606846976", Ovf, Td),
        xal_st_fid_entry("data_ctor_ovf", "Fid2.optovf", ".int 0", ".err \"i64-range\"", Td),
        xal_st_fid_entry("tag_collision_equal", "Fid2.tce", "Fid2.aTrue", ".nil", Td),
        xal_st_fid_entry("tag_collision_match", "Fid2.tcm", ".int 1", ".int 0", Td),
        xal_st_fid_entry("fxshl_big_equal", "Fid2.fsl", ".nil", "Fid2.aTrue", Td),
        xal_st_fid_entry("fxshl_big_val", "Fid2.fsl2", ".err \"not-fixnum\"", ".int 2", Td),
        xal_st_fid_entry("fxshr_big_val", "Fid2.fsr", ".err \"not-fixnum\"", ".int 4", Td),
        xal_st_fid_entry("fxshl_negbig_val", "Fid2.fsn", ".err \"not-fixnum\"", ".int 0", Td),
        xal_st_fid_entry("fxshl_big_if", "Fid2.fsb", ".int 8", ".int 7", Td),
        xal_st_fid_entry("fxshl_big_null", "Fid2.fsnull", "Fid2.aTrue", ".nil", Td),
        xal_st_fid_entry("match_fall_if", "(Fid2.mfall (.int 42))", ".int 100", ".int 200", Td),
        xal_st_fid_entry("match_fall_null", "(Fid2.mfallnull (.int 42))", ".nil", "Fid2.aTrue", Td),
        xal_st_fid_entry(
            "equal_f64_nan",
            "(Fid2.aEqual (.float 0x7FF8000000000000) (.float 0x7FF8000000000000))",
            ".nil",
            "(Fid2.aUnmodelled \"equal-nan\" (.pair (.float 0x7FF8000000000000) (.float 0x7FF8000000000000)))",
            Td
        ),
        xal_st_fid_entry(
            "equal_f32v_nan",
            "(Fid2.aEqual (.f32vec [0x7FC00000]) (.f32vec [0x7FC00000]))",
            ".nil",
            "(Fid2.aUnmodelled \"equal-nan\" (.pair (.f32vec [0x7FC00000]) (.f32vec [0x7FC00000])))",
            Td
        ),
        xal_st_fid_entry(
            "map_get_nan",
            "(Fid2.aMapGet (.map [(.float 0x7FF8000000000000, .int 1)]) (.float 0x7FF8000000000000))",
            ".nil",
            "(Fid2.aUnmodelled \"map-get-nan\" (.pair (.map [(.float 0x7FF8000000000000, .int 1)]) (.float 0x7FF8000000000000)))",
            Td
        ),
        xal_st_fid_entry(
            "map_has_nan",
            "(Fid2.aMapHas (.map [(.float 0x7FF8000000000000, .int 1)]) (.float 0x7FF8000000000000))",
            ".nil",
            "(Fid2.aUnmodelled \"map-has-nan\" (.pair (.map [(.float 0x7FF8000000000000, .int 1)]) (.float 0x7FF8000000000000)))",
            Td
        ),
        xal_st_fid_entry(
            "assoc_nan",
            "(Fid2.aAssoc (.float 0x7FF8000000000000) (Fid2.aList [.pair (.float 0x7FF8000000000000) (.int 1)]))",
            ".nil",
            "(Fid2.aUnmodelled \"assoc-nan\" (.pair (.float 0x7FF8000000000000) (Fid2.aList [.pair (.float 0x7FF8000000000000) (.int 1)])))",
            Td
        ),
        xal_st_fid_entry(
            "member_nan",
            "(Fid2.aMember (.float 0x7FF8000000000000) (Fid2.aList [.float 0x7FF8000000000000]))",
            ".nil",
            "(Fid2.aUnmodelled \"member-nan\" (.pair (.float 0x7FF8000000000000) (Fid2.aList [.float 0x7FF8000000000000])))",
            Td
        ),
        xal_st_fid_entry(
            "vec_lit_quoted",
            "(Fid2.veclit (.int 5))",
            ".vec [.int 6, .int 2]",
            ".vec [Fid2.aList [.sym \"+\", .sym \"x\", .int 1], .int 2]",
            Td
        ),
        xal_st_fid_entry(
            "member_data_tag",
            "(Fid2.aMember (.vec [.int 402664, .int 5]) (Fid2.aList [.vec [.err \"__data_3:opt:some\", .int 5]]))",
            ".nil",
            "(Fid2.aUnmodelled \"member-data-tag\" (.pair (.vec [.int 402664, .int 5]) (Fid2.aList [.vec [.err \"__data_3:opt:some\", .int 5]])))",
            Td
        ),
        xal_st_fid_entry(
            "assoc_data_tag",
            "(Fid2.aAssoc (.vec [.int 402664, .int 5]) (Fid2.aList [.pair (.vec [.err \"__data_3:opt:some\", .int 5]) (.int 42)]))",
            ".nil",
            "(Fid2.aUnmodelled \"assoc-data-tag\" (.pair (.vec [.int 402664, .int 5]) (Fid2.aList [.pair (.vec [.err \"__data_3:opt:some\", .int 5]) (.int 42)])))",
            Td
        ),
        xal_st_fid_entry(
            "map_get_data_tag",
            "(Fid2.aMapGet (.map [(.vec [.err \"__data_3:opt:some\", .int 5], .int 1)]) (.vec [.int 402664, .int 5]))",
            ".nil",
            "(Fid2.aUnmodelled \"map-get-data-tag\" (.pair (.map [(.vec [.err \"__data_3:opt:some\", .int 5], .int 1)]) (.vec [.int 402664, .int 5])))",
            Td
        ),
        xal_st_fid_entry(
            "map_get_or_data_tag",
            "(Fid2.aMapGetOr (.map [(.vec [.err \"__data_3:opt:some\", .int 5], .int 1)]) (.vec [.int 402664, .int 5]) (.int 99))",
            ".int 99",
            "(Fid2.aUnmodelled \"map-get-or-data-tag\" (.pair (.map [(.vec [.err \"__data_3:opt:some\", .int 5], .int 1)]) (.vec [.int 402664, .int 5])))",
            Td
        ),
        xal_st_fid_entry(
            "map_has_data_tag",
            "(Fid2.aMapHas (.map [(.vec [.err \"__data_3:opt:some\", .int 5], .int 1)]) (.vec [.int 402664, .int 5]))",
            ".nil",
            "(Fid2.aUnmodelled \"map-has-data-tag\" (.pair (.map [(.vec [.err \"__data_3:opt:some\", .int 5], .int 1)]) (.vec [.int 402664, .int 5])))",
            Td
        ),
        xal_st_fid_entry(
            "map_put_data_tag",
            "(Fid2.aMapPut (.map [(.vec [.err \"__data_3:opt:some\", .int 5], .int 1)]) (.vec [.int 402664, .int 5]) (.int 2))",
            "(.map [(.vec [.int 402664, .int 5], .int 2), (.vec [.err \"__data_3:opt:some\", .int 5], .int 1)])",
            "(Fid2.aUnmodelled \"map-put-data-tag\" (.pair (.map [(.vec [.err \"__data_3:opt:some\", .int 5], .int 1)]) (.pair (.vec [.int 402664, .int 5]) (.int 2))))",
            Td
        ),
        xal_st_fid_entry(
            "map_del_data_tag",
            "(Fid2.aMapDel (.map [(.vec [.err \"__data_3:opt:some\", .int 5], .int 1)]) (.vec [.int 402664, .int 5]))",
            "(.map [(.vec [.err \"__data_3:opt:some\", .int 5], .int 1)])",
            "(Fid2.aUnmodelled \"map-del-data-tag\" (.pair (.map [(.vec [.err \"__data_3:opt:some\", .int 5], .int 1)]) (.vec [.int 402664, .int 5])))",
            Td
        ),
        xal_st_fid_entry(
            "adt_guard_corrupt_arity",
            "(Fid2.aBool (Fid2.aIsDataTag \"__data_3:opt:some\" (.vec [.err \"__data_3:opt:some\"])))",
            ".nil",
            "Fid2.aTrue",
            Td
        ),
        xal_st_fid_entry(
            "adt_guard_forged_int",
            "(Fid2.aBool (Fid2.aIsDataTag \"__data_3:opt:some\" (.vec [.int 402664, .int 5])))",
            ".nil",
            "(Fid2.aBool (Fid2.aIsUnmodelledTag \"data:__data_3:opt:some\" (.vec [.int 402664, .int 5])))",
            Td
        ),
        xal_st_fid_entry(
            "sym_bar_upper",
            "(Fid2.aStr (Fid2.aList [.sym \"Foo\"]))",
            ".str \"(Foo)\"",
            ".str \"(|Foo|)\"",
            Td
        )
    ].

%% Positive-only theorems confirming valid ADT equality/matching, in-range i64 values, raw structs, and `_` identifiers.
xal_st_sound2_plain() ->
    Td = xal_st_fid_tac_decide(),
    [
        al_vec(["data_eq", "Fid2.deq", "Fid2.aTrue", Td]),
        al_vec(["data_ne", "Fid2.dne", ".nil", Td]),
        al_vec(["data_len", "Fid2.dlen", "Fid2.aList [.int 2, .int 1, Fid2.aTrue]", Td]),
        al_vec(["data_match", "Fid2.dmatch", ".int 5", Td]),
        al_vec(["data_match_none", "Fid2.dmatch2", ".int 0", Td]),
        al_vec(["i64_ok", "Fid2.fok", ".int 6", Td]),
        al_vec(["tag_collision_match2", "Fid2.tcm2", ".int 1", Td]),
        al_vec(["underscore_ident", "Fid2.usc", ".int 7", Td]),
        al_vec(["i64_min_ok", "Fid2.fmin", ".int (-1152921504606846975)", Td]),
        al_vec(["no_ret_annot_no_ret_check", "Fid2.gnr", ".int 1152921504606846976", Td]),
        al_vec(["raw_struct_2p60_ok", "Fid2.praw", ".int 1152921504606846976", Td]),
        al_vec(["raw_struct_with_i64max_ok", "Fid2.ptwith", ".int 9223372036854775807", Td]),
        al_vec(["reader_bar_quote", "Fid2.rdr", "Fid2.aTrue", Td])
    ].

%% Renders `theorem pos2_<name>` lines from the plain soundness2 positive theorem table.
xal_st_sound2_plain_lines(Items) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> nil;
        false ->
            E = al_car(Items),
            al_cons(("theorem pos2_" ++ al_at(E, 0) ++ " : " ++ al_at(E, 1) ++ " = " ++ al_at(E, 2) ++ " := by " ++ al_at(E, 3)), xal_st_sound2_plain_lines(al_cdr(Items)))
    end.

%% Prepares the positive and negative Lean files testing ADT tag opacity, i64 range guards, and literal bigint shifts.
% !caps: !fs
xal_st_prep_soundness2(LeanBin, TmpDir, UsePre) ->
    case (LeanBin =:= nil orelse LeanBin =:= []) of
        true -> al_vec([skip]);
        false ->
            Src = ("(data Opt (Some (v i64)) None)\n" ++ "(struct pt (x i64) (y i64))\n" ++ "(struct mix (x i64) (s str))\n" ++ "(def f ((x i64)) -> i64 (+ x 1))\n" ++ "(def idf ((x i64)) -> i64 x)\n" ++ "(def g ((x i64)) (+ x 1))\n" ++ "(def dstr () (str (list (Some 5) (None) (make-pt 1 2))))\n" ++ "(def dtag () (vec-ref (Some 5) 0))\n" ++ "(def deq () (equal (Some 5) (Some 5)))\n" ++ "(def dne () (equal (Some 5) (None)))\n" ++ "(def dlen () (list (vec-len (Some 5)) (vec-len (None)) (vecp (Some 5))))\n" ++ "(def dmatch () (match (Some 5) ((Some z) z) ((None) 0)))\n" ++ "(def dmatch2 () (match (None) ((Some z) z) ((None) 0)))\n" ++ "(def fovf () (f 1152921504606846975))\n" ++ "(def fok () (f 5))\n" ++ "(def fmin () (f -1152921504606846976))\n" ++ "(def fnegovf () (idf -1152921504606846977))\n" ++ "(def gnr () (g 1152921504606846975))\n" ++ "(def praw () (pt-x (make-pt 1152921504606846976 1)))\n" ++ "(def prawovf () (pt-x (make-pt 9223372036854775808 1)))\n" ++ "(def mixovf () (mix-x (make-mix 1152921504606846976 \"a\")))\n" ++ "(def mixwith () (mix-x (mix-with-x (make-mix 1 \"a\") 1152921504606846976)))\n" ++ "(def ptwith () (pt-x (pt-with-x (make-pt 1 1) 9223372036854775807)))\n" ++ "(def optovf () (match (Some 1152921504606846976) ((Some z) z) ((None) 0)))\n" ++ "(def rdr () (eq (quote |\"|) (quote |\"|)))\n" ++ "(data a_b (c))\n(data a (b_c))\n" ++ "(def tce () (equal (c) (b_c)))\n(def isc (x) (match x ((c) 1) (_ 0)))\n(def tcm () (isc (b_c)))\n(def tcm2 () (isc (c)))\n" ++ "(def fsl () (equal (fxshl 1 1152921504606846977) 2))\n(def fsl2 () (fxshl 1 1152921504606846977))\n" ++ "(def fsr () (fxshr 8 1152921504606846977))\n(def fsn () (fxshl 1 -1152921504606846977))\n" ++ "(def fsb () (if (fxshl 1 1152921504606846977) 7 8))\n(def fsnull () (null (fxshl 1 1152921504606846977)))\n" ++ "(def _ (x) x)\n(def usc () (_ 7))\n" ++ "(def mfall (x) (if (match x (1 10)) 100 200))\n" ++ "(def mfallnull (x) (null (match x (1 10))))\n" ++ "(def veclit (x) #((+ x 1) 2))\n"),
            Pres = xal_parse_lisp(Src),
            case al_null(al_car(Pres)) of
                true -> al_vec([done, nil, al_cdr(Pres)]);
                false ->
                    {values, Ok, LeanCode, _Dcnt, _Lcnt} = xal_translate_program_opts(al_cdr(Pres), "Fid2", UsePre),
                    case (Ok =:= nil orelse Ok =:= []) of
                        true -> al_vec([done, nil, LeanCode]);
                        false ->
                            Scoped = (LeanCode ++ xal_st_lean_model_scope("Fid2")),
                            Tab = xal_st_sound2_entries(),
                            PosPath = (TmpDir ++ "/sound2_pos.lean"),
                            PosLean = (Scoped ++ "\n-- TRUE statements (runtime-observed values), same tactic as the negatives\n" ++ xal_join(xal_st_sound2_plain_lines(xal_st_sound2_plain()), "\n") ++ "\n" ++ xal_join(xal_st_fid_pos_lines(Tab), "\n") ++ "\n" ++ "-- R29: aPrint has no depth-256 vector truncation (length at depth 257 is 772, matching rt_b_format_sexp).\n" ++ "def mkNestR29 : Nat -> Fid2.AVal | 0 => .int 0 | n + 1 => .vec [mkNestR29 n]\n" ++ "theorem pos2_print_nest_len (n : Nat) : (Fid2.aPrint (mkNestR29 n)).utf8ByteSize = 3 * n + 1 := by\n" ++ "  induction n with\n" ++ "  | zero => simp [mkNestR29, Fid2.aPrint]; decide\n" ++ "  | succ k ih =>\n" ++ "    have h1 : \"#(\".utf8ByteSize = 2 := by decide\n" ++ "    have h2 : \")\".utf8ByteSize = 1 := by decide\n" ++ "    simp [mkNestR29, Fid2.aPrint, Fid2.aPrintItems, Fid2.aPrintItemsTail, String.utf8ByteSize_append, ih, h1, h2]; omega\n" ++ "theorem pos2_print_depth_257 : (Fid2.aPrint (mkNestR29 257)).utf8ByteSize = 772 := by\n" ++ "  simpa using pos2_print_nest_len 257\n" ++ "#print axioms pos_data_str\n#print axioms pos_i64_ret_ovf\n#print axioms pos2_data_match\n#print axioms pos2_print_depth_257\n"),
                            NoSorrySrc = (not al_truthy(xal_str_contains_p(PosLean, "sorry"))),
                            NegPrep = xal_st_fid_prep_neg(TmpDir, "sound2", Scoped, xal_st_fid_neg_lines(Tab)),
                            NegPath = al_at(NegPrep, 0),
                            Want = al_at(NegPrep, 1),
                            write_file(PosPath, PosLean),
                            al_vec([
                                run,
                                [["sound2_pos", PosPath], ["sound2_neg", NegPath]],
                                al_vec([PosPath, NegPath, Want, NoSorrySrc])
                            ])
                    end
            end
    end.

%% Evaluates the Lean kernel results for the soundness2 positive proofs and paired negative refutations.
% !caps: (!io !exec)
xal_st_finish_soundness2(LeanBin, TmpDir, Prep, ResMap, UsePre) ->
    Tag = al_at(Prep, 0),
    case (Tag =:= skip) of
        true -> xal_st_skip("soundness-data-i64-lean4");
        false -> case (Tag =:= done) of
            true -> xal_st_report("soundness-data-i64-lean4", al_at(Prep, 1), al_at(Prep, 2));
            false -> St = al_at(Prep, 2),
            PosPath = al_at(St, 0),
            NegPath = al_at(St, 1),
            Want = al_at(St, 2),
            NoSorrySrc = al_at(St, 3),
            Px = xal_st_get_lean_res(LeanBin, TmpDir, ResMap, "sound2_pos", PosPath, UsePre),
            Nx = xal_st_get_lean_res(LeanBin, TmpDir, ResMap, "sound2_neg", NegPath, UsePre),
            Nr = xal_st_fid_eval_neg(Nx, Want),
            Prc = al_nth(0, Px),
            Pout = al_nth(1, Px),
            Perr = al_nth(2, Px),
            NoSorryAx = xal_st_no_sorry_ax_p(Pout, Perr),
            NoWarn = xal_st_no_warn_p(Pout, Perr),
            Pass = case (Prc =:= 0) of
                true ->
                    case al_truthy(al_at(Nr, 0)) of
                        true ->
                            case al_truthy(NoSorrySrc) of
                                true ->
                                    case al_truthy(NoSorryAx) of true -> NoWarn; false -> nil end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            xal_st_report(
                "soundness-data-i64-lean4",
                Pass,
                case al_truthy(Pass) of
                    true -> ("exit=0 sorry=0 true runtime values proved; old false statements each refused: " ++ al_at(Nr, 1));
                    false -> ("pos_rc=" ++ al_str(Prc) ++ " pos_err=" ++ Perr ++ " pos_out=" ++ Pout ++ " " ++ al_at(Nr, 1))
                end
            )
        end
    end.

%% Prepares offline `->>` rejection checks and a live Lean kernel test verifying `->>` expansion and `cond` semantics.
% !caps: !fs
xal_st_prep_thread(LeanBin, TmpDir, UsePre) ->
    BadOk = xal_st_all_rejected_p(
        [
            "(def b1 () (->>))",
            "(def b2 () (->> 1 42))",
            "(def b3 () (->> 1 quote))",
            "(def b4 () (->> 1 (let ((x 2)) x)))",
            "(def b5 () (->> 1 (->> 2)))",
            "(def b6 () (->> 1 (nil 2)))",
            "(def b7 () (->> 1 (42 2)))",
            "(def b8 () (->> 1 (+ 2) . 3))",
            "(def b9 () (->> 1 t))",
            "(def b10 (x) (case x ((1 . 2) 1) (else 0)))"
        ]
    ),
    ImpRes = begin
        Pr = xal_parse_lisp("(def b8 () (->> 1 (+ 2) . 3))"),
        case al_truthy(al_car(Pr)) of
            true ->
                {values, Ok, Msg, _D, _L} = xal_translate_program(al_cdr(Pr), "ImpTest"),
                case (Ok =:= nil orelse Ok =:= []) of
                    true ->
                        xal_str_contains_p(Msg, "Malformed ->>");
                    false -> nil
                end;
            false -> nil
        end
    end,
    CqOk = begin
        Pr_1 = xal_parse_lisp("(def cq (x) (case x (quote (->> 1 (+ 2))) (else 0)))"),
        case al_truthy(al_car(Pr_1)) of
            true ->
                {values, Ok_1, _Lc, _D_1, _L_1} = xal_translate_program(al_cdr(Pr_1), "CaseQuoteThread"),
                (not (Ok_1 =:= nil orelse Ok_1 =:= []));
            false -> nil
        end
    end,
    Src = ("(module mt (export run)\n" ++ "  (def add1 ((n i64)) -> i64 (+ n 1))\n" ++ "  (def run ((n i64)) -> i64 (->> n add1 (* 2))))\n" ++ "(import mt)\n" ++ "(def sub-from ((a i64) (b i64)) -> i64 (- a b))\n" ++ "(def pipe-test ((x i64)) -> i64\n" ++ "  (->> (->> x (+ 2)) (sub-from 20) mt/run))\n" ++ "(def pipe-id ((x i64)) -> i64 (->> x))\n" ++ "(def cond-t ((x i64)) -> i64 (cond ((= x 1) 10) (t 20)))\n" ++ "(def cond-shadow-else () (let ((else nil)) (cond (else 1) (t 2))))\n"),
    Pres = xal_parse_lisp(Src),
    case ((BadOk =:= nil orelse BadOk =:= []) orelse
        (ImpRes =:= nil orelse ImpRes =:= []) orelse
        (CqOk =:= nil orelse CqOk =:= []) orelse
        al_null(al_car(Pres))) of
        true -> al_vec([
            done,
            nil,
            case (BadOk =:= nil orelse BadOk =:= []) of
                true -> "malformed ->> accepted";
                false -> case (ImpRes =:= nil orelse ImpRes =:= []) of
                    true -> "improper ->> wrong error";
                    false -> case (CqOk =:= nil orelse CqOk =:= []) of
                        true -> "case-quote ->> expansion skipped";
                        false -> al_cdr(Pres)
                    end
                end
            end
        ]);
        false -> case (LeanBin =:= nil orelse LeanBin =:= []) of
            true -> al_vec([skip]);
            false -> {values, Ok_2, LeanCode, Dcnt, _Lcnt} = xal_translate_program_opts(al_cdr(Pres), "ThreadTest", UsePre),
            case (Ok_2 =:= nil orelse Ok_2 =:= []) of
                true -> al_vec([done, nil, LeanCode]);
                false ->
                    P = (TmpDir ++ "/thread_test.lean"),
                    Full = (LeanCode ++ xal_st_lean_model_scope("ThreadTest") ++ "\ntheorem st_thread_eval : ThreadTest.pipe_test_typed 5 = 28 ∧ ThreadTest.pipe_id_typed 42 = 42 ∧ ThreadTest.mt_run_typed 3 = 8 ∧ ThreadTest.cond_t_typed 2 = 20 ∧ ThreadTest.cond_shadow_else = .int 2 := by model_decide\n" ++ "#print axioms st_thread_eval\n"),
                    NoSorrySrc = (not al_truthy(xal_str_contains_p(Full, "sorry"))),
                    write_file(P, Full),
                    al_vec([run, [["thread_test", P]], al_vec([P, Dcnt, NoSorrySrc])])
            end
        end
    end.

%% Evaluates the Lean kernel result for the `->>` thread-last expansion self-test.
% !caps: (!io !exec)
xal_st_finish_thread(LeanBin, TmpDir, Prep, ResMap, UsePre) ->
    Tag = al_at(Prep, 0),
    case (Tag =:= skip) of
        true -> xal_st_skip("thread-last-lean4");
        false -> case (Tag =:= done) of
            true -> xal_st_report("thread-last-lean4", al_at(Prep, 1), al_at(Prep, 2));
            false -> St = al_at(Prep, 2),
            P = al_at(St, 0),
            Dcnt = al_at(St, 1),
            NoSorrySrc = al_at(St, 2),
            Rx = xal_st_get_lean_res(LeanBin, TmpDir, ResMap, "thread_test", P, UsePre),
            Rc = al_nth(0, Rx),
            Out = al_nth(1, Rx),
            Err = al_nth(2, Rx),
            NoSorryAx = xal_st_no_sorry_ax_p(Out, Err),
            NoWarn = xal_st_no_warn_p(Out, Err),
            Pass = case (Rc =:= 0) of
                true ->
                    case al_truthy(NoSorrySrc) of
                        true ->
                            case al_truthy(NoSorryAx) of true -> NoWarn; false -> nil end;
                        false -> nil
                    end;
                false -> nil
            end,
            xal_st_report(
                "thread-last-lean4",
                Pass,
                case al_truthy(Pass) of
                    true -> ("exit=0 sorry=0 bad_rejected=8 defuns=" ++ al_str(Dcnt));
                    false -> ("rc=" ++ al_str(Rc) ++ " err=" ++ Err ++ " out=" ++ Out)
                end
            )
        end
    end.

%% Prepares the W5 regression self-test covering (1) nested dependent-`if` auto-discharge
%% (`agent-check`, mirroring `tests/regress/w5_lean_dependent_if_spec.aln`) and (2) a
%% `requires`-only helper (`caller`/`helper`) that lives solely in `_h_req*` hypotheses.
%% Guards the W5 `unfold` -> per-callee guarded `(try unfold <c> at *);` fix so a helper
%% absent from the main goal never aborts the Lean 4 `_spec` tactic again.
% !caps: !fs
xal_st_prep_dep_if_req(LeanBin, TmpDir, UsePre) ->
    case (LeanBin =:= nil orelse LeanBin =:= []) of
        true -> al_vec([skip]);
        false ->
            Src = (";; (1) Nested dependent-if (agent-check) auto-discharge.\n" ++ "(def strict-eq ((x i64)) -> i64\n" ++ "  (requires (and (>= x -2) (<= x 1)))\n" ++ "  (ensures (and (>= result 0) (<= result 1)))\n" ++ "  (if (= x 1) 1 0))\n" ++ "(def strict-neq ((x i64)) -> i64\n" ++ "  (requires (and (>= x -2) (<= x 1)))\n" ++ "  (ensures (and (>= result 0) (<= result 1)))\n" ++ "  (if (= x 0) 1 0))\n" ++ "(def agent-check ((fw i64) (mode i64)) -> i64\n" ++ "  (requires (and (and (>= fw -2) (<= fw 1)) (and (>= mode -2) (<= mode 1))))\n" ++ "  (ensures (and (>= result 0) (<= result 1)))\n" ++ "  (if (= (strict-eq fw) 1) (strict-neq mode) 0))\n" ++ ";; (2) Helper called ONLY inside (requires ...), never in the body/ensures.\n" ++ ";; With bare `unfold caller_typed helper_typed`, Lean 4 aborts because\n" ++ ";; `helper_typed` does not occur in the main goal; guarded per-callee\n" ++ ";; `(try unfold <c> at *);` emission must keep this `_spec` sorry-free.\n" ++ "(def helper ((x i64)) -> i64 (+ x 1))\n" ++ "(def caller ((x i64)) -> i64\n" ++ "  (requires (> (helper x) 0))\n" ++ "  (ensures (>= result 0))\n" ++ "  (if (>= x 0) x 0))\n"),
            Pres = xal_parse_lisp(Src),
            case al_null(al_car(Pres)) of
                true -> al_vec([done, nil, al_cdr(Pres)]);
                false ->
                    {values, Ok, LeanCode, Dcnt, Lcnt} = xal_translate_program_opts(al_cdr(Pres), "W5DepIfReq", UsePre),
                    case (Ok =:= nil orelse Ok =:= []) of
                        true -> al_vec([done, nil, LeanCode]);
                        false ->
                            Lpath = (TmpDir ++ "/w5_dep_if_req.lean"),
                            HasAgent = xal_str_contains_p(LeanCode, "theorem agent_check_spec"),
                            HasCaller = xal_str_contains_p(LeanCode, "theorem caller_spec"),
                            HasTryUnfold = xal_str_contains_p(LeanCode, "try unfold"),
                            ExtraChecks = ("\n-- W5 dependent-if + requires-only helper axiom verification\n" ++ "#print axioms W5DepIfReq.strict_eq_spec\n" ++ "#print axioms W5DepIfReq.strict_neq_spec\n" ++ "#print axioms W5DepIfReq.agent_check_spec\n" ++ "#print axioms W5DepIfReq.caller_spec\n"),
                            FullLean = (LeanCode ++ xal_st_lean_model_scope("W5DepIfReq") ++ ExtraChecks),
                            NoSorrySrc = (not al_truthy(xal_str_contains_p(FullLean, "sorry"))),
                            write_file(Lpath, FullLean),
                            al_vec([
                                run,
                                [["w5_dep_if_req", Lpath]],
                                al_vec([Lpath, Dcnt, Lcnt, HasAgent, HasCaller, HasTryUnfold, NoSorrySrc])
                            ])
                    end
            end
    end.

%% Verifies the W5 nested-dependent-if and requires-only-helper `_spec` theorems pass Lean
%% with zero `sorryAx` and that the extractor emitted guarded `(try unfold ...);` tactics.
% !caps: (!io !exec)
xal_st_finish_dep_if_req(LeanBin, TmpDir, Prep, ResMap, UsePre) ->
    Tag = al_at(Prep, 0),
    case (Tag =:= skip) of
        true -> xal_st_skip("w5-dep-if-req-lean4");
        false -> case (Tag =:= done) of
            true -> xal_st_report("w5-dep-if-req-lean4", al_at(Prep, 1), al_at(Prep, 2));
            false -> St = al_at(Prep, 2),
            Lpath = al_at(St, 0),
            Dcnt = al_at(St, 1),
            Lcnt = al_at(St, 2),
            HasAgent = al_at(St, 3),
            HasCaller = al_at(St, 4),
            HasTryUnfold = al_at(St, 5),
            NoSorrySrc = al_at(St, 6),
            Ex = xal_st_get_lean_res(LeanBin, TmpDir, ResMap, "w5_dep_if_req", Lpath, UsePre),
            Rc = al_nth(0, Ex),
            Out = al_nth(1, Ex),
            Err = al_nth(2, Ex),
            NoSorryAx = xal_st_no_sorry_ax_p(Out, Err),
            NoWarn = xal_st_no_warn_p(Out, Err),
            Pass = case (Rc =:= 0) of
                true ->
                    case al_truthy(HasAgent) of
                        true ->
                            case al_truthy(HasCaller) of
                                true ->
                                    case al_truthy(HasTryUnfold) of
                                        true ->
                                            case al_truthy(NoSorrySrc) of
                                                true ->
                                                    case al_truthy(NoSorryAx) of true -> NoWarn; false -> nil end;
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
            xal_st_report(
                "w5-dep-if-req-lean4",
                Pass,
                case al_truthy(Pass) of
                    true -> ("exit=0 sorry=0 theorems=4 defuns=" ++ al_str(Dcnt) ++ " lean_lines=" ++ al_str(Lcnt));
                    false ->
                        ("rc=" ++ al_str(Rc) ++ " agent=" ++ case al_truthy(HasAgent) of
                    true -> "t";
                    false -> "nil"
                end ++ " caller=" ++ case al_truthy(HasCaller) of
                    true -> "t";
                    false -> "nil"
                end ++ " try_unfold=" ++ case al_truthy(HasTryUnfold) of
                    true -> "t";
                    false -> "nil"
                end ++ " no_sorry=" ++ case al_truthy(NoSorrySrc) of
                    true -> "t";
                    false -> "nil"
                end ++ " no_warn=" ++ case al_truthy(NoWarn) of
                    true -> "t";
                    false -> "nil"
                end ++ " err=" ++ Err ++ " out=" ++ Out)
                end
            )
        end
    end.

%% Unit self-test for SCC and fuel membership across branching dependencies, cycles, and declaration orders.
% !caps: !io
xal_st_callgraph_cycles() ->
    Diamond = [al_vec([root]), al_vec([left]), al_vec([right]), al_vec([leaf])],
    Cg = al_put(al_put(al_put(#{}, root, [left, right]), left, [leaf]), right, [leaf]),
    Mixed = xal_append_fast(Diamond, [al_vec([wrapper]), al_vec([first]), al_vec([second]), al_vec([self])]),
    MixedCg = al_put(al_put(al_put(al_put(Cg, wrapper, [first, leaf]), first, [second]), second, [first]), self, [self]),
    Forward = xal_find_cycles(Mixed, MixedCg),
    Backward = xal_find_cycles(lists:reverse(Mixed), MixedCg),
    FuelCg = al_put(al_put(al_put(MixedCg, second, [first, helper]), helper, [self, leaf]), outer, [wrapper]),
    FuelOk = begin
        {values, Nf, Mut} = xal_fuel_closures(FuelCg, Forward),
        ((al_len(Nf) =:= 6) andalso
            (al_len(Mut) =:= 4) andalso
            maps:is_key(outer, Nf) andalso
            maps:is_key(wrapper, Nf) andalso
            maps:is_key(helper, Mut) andalso
            (not maps:is_key(wrapper, Mut)) andalso
            (not maps:is_key(leaf, Nf)) andalso
            (maps:get(first, Nf, nil) =:= mutual) andalso
            (maps:get(self, Mut, nil) =:= self))
    end,
    Pass = case al_truthy(FuelOk) of
        true ->
            ((al_len(xal_find_cycles(Diamond, Cg)) =:= 0) andalso
                (al_len(xal_find_cycles(lists:reverse(Diamond), Cg)) =:= 0) andalso
                (al_len(Forward) =:= 3) andalso
                (maps:get(first, Forward, nil) =:= mutual) andalso
                (maps:get(second, Forward, nil) =:= mutual) andalso
                (maps:get(self, Forward, nil) =:= self) andalso
                al_null(maps:get(wrapper, Forward, nil)) andalso
                al_null(maps:get(leaf, Forward, nil)) andalso
                (al_len(Backward) =:= 3) andalso
                (maps:get(first, Backward, nil) =:= mutual) andalso
                (maps:get(second, Backward, nil) =:= mutual) andalso
                (maps:get(self, Backward, nil) =:= self) andalso
                al_null(maps:get(wrapper, Backward, nil)) andalso
                al_null(maps:get(leaf, Backward, nil)));
        false -> nil
    end,
    xal_st_report(
        "callgraph-cycles",
        Pass,
        case al_truthy(Pass) of
            true -> "diamond, mutual and self recursion in both declaration orders; fuel closure stays in its partition";
            false -> "incorrect cycle or fuel membership"
        end
    ).

%% Regression suite covering R5 soundness fixes (match nil fallthrough, NaN equal/map guards, quoted #(...) vecs, and ->> parity).
% !caps: !io
xal_st_r5_soundness() ->
    Src1 = "(def match-fall (x) (if (match x (1 10)) 100 200)) (def match-fall-null (x) (null (match x (1 10))))",
    P1 = xal_parse_lisp(Src1),
    R1 = case al_truthy(al_car(P1)) of
        true ->
            {values, Ok, Lc, _Dc, _Lc} = xal_translate_program(al_cdr(P1), "R5M"),
            case al_truthy(Ok) of
                true ->
                    case (not al_truthy(xal_str_contains_p(Lc, "AVal.err \"match-failure\""))) of
                        true ->
                            xal_str_contains_p(Lc, "then (AVal.int 10) else AVal.nil");
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    Src2 = ("(def nan-eq-self () (let* ((z (f32-vec-ref (f32-vec-make 1 0) 0)) (nan (/ z z))) (equal nan nan)))\n" ++ "(def nan-f32v-eq () (let* ((z (f32-vec-ref (f32-vec-make 1 0) 0)) (nan (/ z z)) (v (f32-vec-from-list (list nan)))) (equal v v)))\n"),
    P2 = xal_parse_lisp(Src2),
    R2 = case al_truthy(al_car(P2)) of
        true ->
            {values, Ok_1, Lc_1, _Dc_1, _Lc_1} = xal_translate_program(al_cdr(P2), "R5N"),
            case al_truthy(Ok_1) of
                true ->
                    case al_truthy(xal_str_contains_p(Lc_1, "aF64IsNaN")) of
                        true ->
                            case al_truthy(xal_str_contains_p(Lc_1, "aF32IsNaN")) of
                                true ->
                                    case al_truthy(xal_str_contains_p(Lc_1, "aHasNaN")) of
                                        true ->
                                            case al_truthy(xal_str_contains_p(Lc_1, "aUnmodelled \"equal-nan\"")) of
                                                true ->
                                                    case al_truthy(xal_str_contains_p(Lc_1, "aUnmodelled \"map-get-nan\"")) of
                                                        true ->
                                                            case al_truthy(xal_str_contains_p(Lc_1, "aUnmodelled \"map-put-nan\"")) of
                                                                true ->
                                                                    case al_truthy(xal_str_contains_p(Lc_1, "aUnmodelled \"map-has-nan\"")) of
                                                                        true ->
                                                                            case al_truthy(xal_str_contains_p(Lc_1, "aUnmodelled \"map-del-nan\"")) of
                                                                                true ->
                                                                                    case al_truthy(xal_str_contains_p(Lc_1, "aUnmodelled \"assoc-nan\"")) of
                                                                                        true ->
                                                                                            xal_str_contains_p(Lc_1, "aUnmodelled \"member-nan\"");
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
    Src3 = "(def vec-eval-test (x) #((+ x 1) 2)) (def vec-div0 () #((/ 1 0))) (def vec-impure () #((print 1)))",
    P3 = xal_parse_lisp(Src3),
    R3 = case al_truthy(al_car(P3)) of
        true ->
            {values, Ok_2, Lc_2, _Dc_2, _Lc_2} = xal_translate_program(al_cdr(P3), "R5V"),
            case al_truthy(Ok_2) of
                true ->
                    case (not al_truthy(xal_str_contains_p(Lc_2, "aAdd __xal_var_x"))) of
                        true ->
                            xal_str_contains_p(
                                Lc_2,
                                "(AVal.vec [(AVal.pair (AVal.sym \"+\") (AVal.pair (AVal.sym \"x\") (AVal.pair (AVal.int 1) AVal.nil))), (AVal.int 2)])"
                            );
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    R4 = xal_st_all_rejected_p(["(def f (x) (->> x t))", "(def f (x) (->> x (defmacro a)))", "(def f (x) (->> x (quasiquote a)))"]),
    Pass = case al_truthy(R1) of
        true ->
            case al_truthy(R2) of
                true ->
                    case al_truthy(R3) of true -> R4; false -> nil end;
                false -> nil
            end;
        false -> nil
    end,
    xal_st_report(
        "r5-soundness-regression",
        Pass,
        case al_truthy(Pass) of
            true -> "R5-1 match nil fallthrough, R5-2 NaN equal aUnmodelled, R5-3 quoted #(...) vec, R4-13 ->> parity";
            false ->
                ("r1=" ++ case al_truthy(R1) of
            true -> "t";
            false -> "nil"
        end ++ " r2=" ++ case al_truthy(R2) of
            true -> "t";
            false -> "nil"
        end ++ " r3=" ++ case al_truthy(R3) of
            true -> "t";
            false -> "nil"
        end ++ " r4=" ++ case al_truthy(R4) of
            true -> "t";
            false -> "nil"
        end)
        end
    ).

%% Verifies that every negative test snippet parses and fails translation with an error containing `needle`.
xal_st_all_rejected_with_p(Srcs, Needle) ->
    case (Srcs =:= nil orelse Srcs =:= []) of
        true -> true;
        false ->
            xal_let_ok_nil(
                (p(xal_parse_lisp(al_car(Srcs))))(),
                begin
                    {values, Ok, Msg, _Dc, _Lc} = xal_translate_program(p, "RejectTest"),
                    case ((Ok =:= nil orelse Ok =:= []) andalso al_truthy(xal_str_contains_p(Msg, Needle))) of
                        true -> xal_st_all_rejected_with_p(al_cdr(Srcs), Needle);
                        false -> nil
                    end
                end
            )
    end.

%% Build the well-typed Wave 2 fixture for extraction and Lean kernel checking.
% local
% -spec xal_st_wave2_positive_src() -> string().
xal_st_wave2_positive_src() ->
    ("(type TopScore i64)\n" ++ "(module TopRefMod\n" ++ "  (export WrapTop make-WrapTop WrapTop-v get-top)\n" ++ "  (struct WrapTop (v TopScore))\n" ++ "  (def get-top ((w WrapTop)) -> TopScore (WrapTop-v w)))\n" ++ "(module ResMod\n" ++ "  (export mod-res-tp)\n" ++ "  (def (mod-res-tp result) ((xs (list result))) -> (list result) xs))\n" ++ "(module M\n" ++ "  (export MScore MTable mswap mbump)\n" ++ "  (type MScore i64)\n" ++ "  (type (MTable v) (map str v))\n" ++ "  (def (mswap a b) ((p (pair a b))) -> (pair b a)\n" ++ "    (cons (cdr p) (car p)))\n" ++ "  (def mbump ((s MScore (> s 0))) -> (MScore (> result 1))\n" ++ "    (+ s 1)))\n" ++ "(module N\n" ++ "  (import M :as mm)\n" ++ "  (export use-m MBox make-MBox MBox-v)\n" ++ "  (struct MBox (v mm/MScore))\n" ++ "  (def use-m ((s mm/MScore (> s 0))) -> (mm/MScore (> result 1))\n" ++ "    (mm/mbump s)))\n" ++ "(import M)\n" ++ "(import N :only (use-m))\n" ++ "(import TopRefMod :as tr)\n" ++ "(import ResMod :as rm)\n" ++ "(type Score i64)\n" ++ "(type Env (map str i64))\n" ++ "(type (Table v) (map str v))\n" ++ "(type ScoreTable (Table Score))\n" ++ "(type (Pair2 x) (pair x x))\n" ++ "(type (Quad x) (Pair2 (Pair2 x)))\n" ++ "(type Thunk (fn () Score))\n" ++ "(type BinOp (fn (Score Score) Score))\n" ++ "(struct Player (name str) (score Score) (bag (Table Score)))\n" ++ "(struct SingleScore (val Score))\n" ++ "(struct Hook (run (fn () i64)) (prio Score))\n" ++ "(struct ShadowT (a i64))\n" ++ "(data Outcome (Win (pts Score)) (Lose (env Env)))\n" ++ "(data (WOpt a) (WNone) (WSome (v a)))\n" ++ "(type (WWrap x) (WOpt x))\n" ++ "(def (id a) ((x a)) -> a x)\n" ++ "(def (swap a b) ((p (pair a b))) -> (pair b a) (cons (cdr p) (car p)))\n" ++ "(def (id-let a) ((x a)) -> a (let (((tmp a) x)) tmp))\n" ++ "(def- (local-second a b) ((x a) (y b)) -> b y)\n" ++ "(defun (dup a) ((x a)) -> (pair a a) (cons x x))\n" ++ "(defun-local (snd-pair a b) ((p (pair a b))) -> b (cdr p))\n" ++ "(def (quad-id a) ((q (Quad a))) -> (Quad a) q)\n" ++ "(def (id-res-tp result) ((xs (list result))) -> (list result) xs)\n" ++ "(def (len-shadow ShadowT) ((xs (list ShadowT))) -> (i64 (>= result 0)) (length xs))\n" ++ "(def wrap-wopt ((w (WWrap a))) -> (WWrap (WOpt a)) (WSome w))\n" ++ "(def is-nonempty ((xs list)) -> bool (not (null xs)))\n" ++ "(def list-ref-pred ((xs list)) -> (list (is-nonempty result))\n" ++ "  (requires (not (null xs)))\n" ++ "  xs)\n" ++ "(def add-scores ((a Score (> a 0)) (b Score (> b 0))) -> (Score (> result 0))\n" ++ "  (let (((s Score) (+ a b))) s))\n" ++ "(def outcome-pts ((o Outcome)) -> Score\n" ++ "  (match o ((Win p) p) ((Lose _) 0)))\n" ++ "(def env-get ((e Env)) -> Score (get-or e \"hp\" 0))\n" ++ "(def tbl-get ((tb ScoreTable)) -> Score (get-or tb \"k\" 0))\n" ++ "(def use-unqual ((s MScore) (tb (MTable MScore))) -> MScore (+ s (get-or tb \"x\" 0)))\n" ++ "(def keep-thunk ((f (fn () i64))) -> (fn () i64) f)\n" ++ "(def keep-binop ((f (fn (i64 i64) i64)) (x i64)) -> i64 (+ x 1))\n" ++ "(def keep-alias-fn ((f Thunk) (g BinOp)) -> (pair Thunk BinOp) (cons f g))\n" ++ "(def (keep-poly-fn a b) ((f (fn (a b) a))) -> (fn (a b) a) f)\n" ++ "(def dyn-binop ((f (fn (i64 i64) i64)) (a i64) (b i64)) -> i64 !dyn (funcall f a b))\n" ++ "(law id-self (x) (id x) x)\n" ++ "(law swap-involutive (x y) (swap (swap (cons x y))) (cons x y))\n" ++ "(law id-let-self (x) (id-let x) x)\n" ++ "(law dup-swap (x) (swap (dup x)) (dup x))\n" ++ "(law mod-swap-invol (x y) (mswap (mswap (cons x y))) (cons x y))\n").

%% Prepares offline Wave 2 negative checks and a live Lean 4.36.0 kernel suite for polymorphic defs, type aliases, and fn types.
% !caps: !fs
xal_st_prep_wave2(LeanBin, TmpDir, UsePre) ->
    CycOk = xal_st_all_rejected_with_p(
        [
            "(type A A) (def f ((x i64)) -> i64 x)",
            "(type A (list A)) (def f ((x i64)) -> i64 x)",
            "(type A B) (type B A) (def f ((x i64)) -> i64 x)",
            "(type (F a) (list (F a))) (def f ((x i64)) -> i64 x)",
            "(type (A x) (B x)) (type (B y) (list (A y))) (def f ((x i64)) -> i64 x)",
            "(type A (fn (A) i64)) (def f ((x i64)) -> i64 x)",
            "(module M (type A B) (type B A) (def f ((x i64)) -> i64 x))"
        ],
        "Type error: cyclic type alias"
    ),
    DosOk = xal_st_all_rejected_with_p(
        ["(type (D0 x) (pair x x)) (type (D1 x) (D0 (D0 x))) (type (D2 x) (D1 (D1 x))) (type (D3 x) (D2 (D2 x))) (type (D4 x) (D3 (D3 x))) (type (D5 x) (D4 (D4 x))) (def f ((x (D5 i64))) -> i64 0)"],
        "Type error: type alias expansion limit exceeded"
    ),
    TerrOk = xal_st_all_rejected_with_p(
        [
            "(type (Table v) (map str v)) (def f ((x Table)) -> i64 0)",
            "(type (Table v) (map str v)) (def f ((x (Table i64 str))) -> i64 0)",
            "(type (Table v) (map str v)) (def f ((x (Table))) -> i64 0)",
            "(type Score i64) (def f ((x (Score i64))) -> i64 0)",
            "(type Score i64) (def f ((x (Score))) -> i64 0)",
            "(type Score) (def f ((x i64)) -> i64 x)",
            "(type Score i64 str) (def f ((x i64)) -> i64 x)",
            "(type (Bad) i64) (def f ((x i64)) -> i64 x)",
            "(type (Bad a a) (pair a a)) (def f ((x i64)) -> i64 x)",
            "(type i64 str) (def f ((x i64)) -> i64 x)",
            "(type Foo i64) (type Foo str) (def f ((x i64)) -> i64 x)",
            "(type Foo i64) (struct Foo (x i64))",
            "(type Bad UnknownType) (def f ((x i64)) -> i64 x)",
            "(type BadNil nil) (def f ((x i64)) -> i64 x)",
            "(type BadT t) (def f ((x i64)) -> i64 x)",
            "(type BadWc _) (def f ((x i64)) -> i64 x)",
            "(def (bad) ((x i64)) -> i64 x)",
            "(def (bad a a) ((x a)) -> a x)",
            "(def (bad i64) ((x i64)) -> i64 x)",
            "(def (bad !io) ((x i64)) -> i64 x)",
            "(def (bad !vec) ((x i64)) -> i64 x)",
            "(type (Bad !io) i64)",
            "(def (bad a/b) ((x i64)) -> i64 x)",
            "(def (bad 123) ((x i64)) -> i64 x)",
            "(def (bad a . b) ((x a)) -> a x)",
            "(module M (def (bad) ((x i64)) -> i64 x))"
        ],
        "Type error:"
    ),
    LeakOk = xal_st_all_rejected_p(
        [
            "(def (id q) ((x q)) -> q x) (def leaked ((x q)) -> q x)",
            "(def (id q) ((x q)) -> q x) (def leaked-let ((x i64)) -> i64 (let (((y q) x)) y))",
            "(type (Table v) (map str v)) (def leaked-tp ((x v)) -> v x)",
            "(def bad-fn1 ((f (fn i64 i64))) -> i64 0)",
            "(def bad-fn2 ((f (fn (i64)))) -> i64 0)",
            "(module M (export f) (type Secret i64) (def f ((x Secret)) -> Secret x)) (import M :as m) (def leak ((x m/Secret)) -> i64 x)",
            "(def bad-nb1 ((v (!vec (!map str i64)))) -> i64 0)",
            "(def bad-nb2 ((v (vec (!vec i64)))) -> i64 0)",
            "(def bad-nb3 ((v (vec !vec))) -> i64 0)",
            "(def bad-nb4 ((v (map str !map))) -> i64 0)",
            "(def bad-nb5 ((v (!list i64))) -> i64 0)",
            "(def bad-arg-nil ((v (vec nil))) -> i64 0)",
            "(def bad-arg-t ((v (list t))) -> i64 0)",
            "(def bad-arg-wc ((v (pair i64 _))) -> i64 0)",
            "(def bad-fn-nil ((f (fn (nil) i64))) -> i64 0)",
            "(struct BadBang1 (v (!vec i64)))",
            "(struct BadBang2 (m (!map str i64)))",
            "(struct BadBang3 (v !vec))",
            "(type UV (!vec i64)) (struct BadBangAlias (v UV))",
            "(struct Foo (a i64)) (def (id Foo) ((x Foo)) -> Foo (ensures (= (Foo-a result) (Foo-a x))) x)",
            "(data Foo (MkFoo (a i64))) (def (id Foo) ((x Foo)) -> Foo (ensures (equal result x)) x)",
            "(data BadDataBang1 (Mk (v (!vec i64))))",
            "(data BadDataBang2 (Mk (v !vec)))",
            "(type UV (!vec i64)) (data BadDataBangAlias (Mk (v UV)))",
            "(def bad-ret1 () -> (list (Bogus)) nil)",
            "(def bad-ret2 () -> (vec (Bogus)) (vec))",
            "(def bad-ret3 () -> (vec (!vec i64)) (vec))",
            "(def bad-ret4 () -> (map (Bogus)) (map))",
            "(type UV (!vec i64)) (def bad-ret5 () -> (vec UV) (vec))",
            "(module M (def bad-ret-mod () -> (vec (Bogus)) (vec)))",
            "(struct (Box a) (v a)) (def bad-ret6 () -> (Box (Bogus)) (make-Box 1))",
            "(def bad-val0 () -> (values) 0)",
            "(def bad-st1 ((x (struct (list i64)))) -> i64 0)",
            "(module M (def bad-val0-m () -> (values) 0))",
            "(module M (def bad-st1-m ((x (struct (list i64)))) -> i64 0))",
            "(data (Opt a) (OEmpty) (OSome (v a))) (def (f b) ((x a)) -> b x)"
        ]
    ),
    Src = xal_st_wave2_positive_src(),
    Pres = xal_parse_lisp(Src),
    case ((CycOk =:= nil orelse CycOk =:= []) orelse
        (DosOk =:= nil orelse DosOk =:= []) orelse
        (TerrOk =:= nil orelse TerrOk =:= []) orelse
        (LeakOk =:= nil orelse LeakOk =:= []) orelse
        al_null(al_car(Pres))) of
        true -> al_vec([
            done,
            nil,
            case (CycOk =:= nil orelse CycOk =:= []) of
                true -> "cyclic type alias not rejected with expected error";
                false -> case (DosOk =:= nil orelse DosOk =:= []) of
                    true -> "exponential type alias bomb not rejected with limit error";
                    false -> case (TerrOk =:= nil orelse TerrOk =:= []) of
                        true -> "arity mismatch or malformed header not rejected with Type error";
                        false -> case (LeakOk =:= nil orelse LeakOk =:= []) of
                            true -> "leaked type param, nested !, bad data !, bad ret, or malformed fn type not rejected";
                            false -> al_cdr(Pres)
                        end
                    end
                end
            end
        ]);
        false -> case (LeanBin =:= nil orelse LeanBin =:= []) of
            true -> al_vec([skip]);
            false -> {values, Ok, LeanCode, Dcnt, _Lcnt} = xal_translate_program_opts(al_cdr(Pres), "Wave2Test", UsePre),
            case (Ok =:= nil orelse Ok =:= []) of
                true -> al_vec([done, nil, LeanCode]);
                false ->
                    P = (TmpDir ++ "/wave2_test.lean"),
                    Full = (LeanCode ++ xal_st_lean_model_scope("Wave2Test") ++ "\ntheorem st_wave2_eval :\n" ++ "    Wave2Test.id (.int 7) = .int 7 ∧\n" ++ "    Wave2Test.swap (.pair (.int 1) (.str \"a\")) = .pair (.str \"a\") (.int 1) ∧\n" ++ "    Wave2Test.add_scores_typed 3 4 (by omega) (by omega) = 7 ∧\n" ++ "    Wave2Test.outcome_pts_typed (Wave2Test.Outcome.win 99) = 99 ∧\n" ++ "    Wave2Test.m_mbump_typed 41 (by omega) = 42 ∧\n" ++ "    Wave2Test.n_use_m_typed 41 (by omega) = 42 ∧\n" ++ "    Wave2Test.toprefmod_get_top_typed (Wave2Test.ToprefmodWraptop.mk 77) = 77 ∧\n" ++ "    Wave2Test.len_shadow_typed [.int 1, .str \"b\"] = 2 ∧\n" ++ "    Wave2Test.m_mswap (.pair (.int 2) (.int 3)) = .pair (.int 3) (.int 2) := by model_decide\n" ++ "#print axioms st_wave2_eval\n"),
                    NoSorrySrc = (not al_truthy(xal_str_contains_p(Full, "sorry"))),
                    HasSpecs = case al_truthy(xal_str_contains_p(LeanCode, "theorem add_scores_spec")) of
                        true ->
                            case al_truthy(xal_str_contains_p(LeanCode, "theorem m_mbump_spec")) of
                                true ->
                                    case al_truthy(xal_str_contains_p(LeanCode, "theorem n_use_m_spec")) of
                                        true ->
                                            case al_truthy(xal_str_contains_p(LeanCode, "theorem len_shadow_spec")) of
                                                true ->
                                                    case al_truthy(xal_str_contains_p(LeanCode, "def len_shadow_typed (__xal_var_xs : List AVal) : Int")) of
                                                        true ->
                                                            case al_truthy(xal_str_contains_p(LeanCode, "theorem law_swap_involutive")) of
                                                                true ->
                                                                    xal_str_contains_p(LeanCode, "theorem law_mod_swap_invol");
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
                    write_file(P, Full),
                    al_vec([run, [["wave2_test", P]], al_vec([P, Dcnt, NoSorrySrc, HasSpecs])])
            end
        end
    end.

%% Evaluates the Lean 4.36.0 kernel result for the Wave 2 Haskell-style typing parity self-test.
% !caps: (!io !exec)
xal_st_finish_wave2(LeanBin, TmpDir, Prep, ResMap, UsePre) ->
    Tag = al_at(Prep, 0),
    case (Tag =:= skip) of
        true -> xal_st_skip("wave2-typing-parity-lean4");
        false -> case (Tag =:= done) of
            true -> xal_st_report("wave2-typing-parity-lean4", al_at(Prep, 1), al_at(Prep, 2));
            false -> St = al_at(Prep, 2),
            P = al_at(St, 0),
            Dcnt = al_at(St, 1),
            NoSorrySrc = al_at(St, 2),
            HasSpecs = al_at(St, 3),
            Rx = xal_st_get_lean_res(LeanBin, TmpDir, ResMap, "wave2_test", P, UsePre),
            Rc = al_nth(0, Rx),
            Out = al_nth(1, Rx),
            Err = al_nth(2, Rx),
            NoSorryAx = xal_st_no_sorry_ax_p(Out, Err),
            NoWarn = xal_st_no_warn_p(Out, Err),
            Pass = case (Rc =:= 0) of
                true ->
                    case al_truthy(NoSorrySrc) of
                        true ->
                            case al_truthy(NoSorryAx) of
                                true ->
                                    case al_truthy(NoWarn) of true -> HasSpecs; false -> nil end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            xal_st_report(
                "wave2-typing-parity-lean4",
                Pass,
                case al_truthy(Pass) of
                    true -> ("exit=0 sorry=0 warns=0 neg_rejected=68 defuns=" ++ al_str(Dcnt));
                    false ->
                        ("rc=" ++ al_str(Rc) ++ " has_specs=" ++ case al_truthy(HasSpecs) of
                    true -> "t";
                    false -> "nil"
                end ++ " err=" ++ Err ++ " out=" ++ Out)
                end
            )
        end
    end.

%% Types-audit (V-01..V-10) sound positives: payload/field arithmetic with validated ints, guarded boundaries, bool
%% truthiness, explicit-ctor matches, non-negative decreases, inductive binder capture, double-paren structs.
xal_st_ta_pos_src() ->
    ("(data (Opt a) (ONone) (OSome (val a)))\n" ++ "(struct (Bx a) (val a))\n" ++ "(data Lst (Empty) (Link (h i64) (tl Lst)))\n" ++ "(data Tk (TNum (n i64)) (TStr (s str)))\n" ++ "(data (Res ok err) (ROk (val ok)) (RErr (err err)))\n" ++ "(struct Pt2 ((x i64) (y i64)))\n" ++ "(type (Wrap a) (list a))\n" ++ "(def opt-clamp ((o (Opt i64))) -> (i64 (>= result 0)) (match o ((ONone) 0) ((OSome n) (if (< n 0) 0 n))))\n" ++ "(def opt-sum2 ((o (Opt i64)) (p (Opt i64))) -> (i64 (>= result 0))\n" ++ "  (match o ((ONone) 0) ((OSome a) (match p ((ONone) 0) ((OSome b) (let ((s (+ a b))) (if (< s 0) 0 s)))))))\n" ++ "(def opt-add ((o (Opt i64)) (k i64 (and (>= k 0) (< k 10)))) -> (i64 (>= result 0))\n" ++ "  (match o ((ONone) k) ((OSome n) (if (< n 0) k (+ n k)))))\n" ++ "(def bx-clamp ((b (Bx i64))) -> (i64 (>= result 1)) (let ((x (Bx-val b))) (if (< x 1) 1 x)))\n" ++ "(def str-len-ok2 ((s str)) -> (i64 (>= result 0)) (len s))\n" ++ "(def bx-str-len ((b (Bx str))) -> (i64 (>= result 0)) (str-len-ok2 (Bx-val b)))\n" ++ "(def b-truth ((b bool) (x i64 (and (>= x 0) (< x 1000)))) -> (i64 (>= result 0)) (if b x (+ x 1)))\n" ++ "(def lst-len ((x Lst)) -> (i64 (>= result 0)) (match x ((Empty) 0) ((Link h tl) (+ 1 (lst-len tl)))))\n" ++ "(def tk-ctor ((x Tk)) -> (i64 (>= result 0)) (match x ((TNum n) 0) ((TStr _) 2)))\n" ++ "(def res-or ((r (Res i64 str))) -> (i64 (>= result 0)) (match r ((ROk v) (if (< v 0) 0 v)) ((RErr _) 0)))\n" ++ "(def nr-dec ((x i64)) -> (i64 (= result x)) (requires (>= x 0)) (decreases x) x)\n" ++ "(def down ((n i64)) -> (i64 (= result 0)) (requires (>= n 0)) (decreases n) (if (<= n 0) 0 (down (- n 1))))\n" ++ "(def pt2-x0 ((p Pt2)) -> (i64 (>= result 0)) (requires (>= (pt2-x p) 0)) (pt2-x p))\n" ++ "(def wrap-id ((xs (Wrap i64))) -> (Wrap i64) xs)\n" ++ "(data P2or (Pr2 (a i64) (b i64)))\n" ++ "(data Qor (QA (x i64) (y i64)) (QC))\n" ++ "(def or-guard-twin () -> (i64 (= result 2)) (match (Pr2 1 9) ((or (Pr2 x _) (Pr2 _ x)) :when (> x 5) 1) (_ 2)))\n" ++ "(def or-guard-multi () -> (i64 (= result 2))\n" ++ "  (match (QA 1 9) ((or (QA x _) (QA _ x)) :when (> x 5) 1) ((QA _ _) 2) ((QC) 3)))\n" ++ "(def or-guard-g (l) (match l ((or (cons x _) (cons _ (cons x _))) :when (> x 6) x) (_ 0)))\n" ++ "(law or-guard-g-59 () (or-guard-g (list 5 9)) 0)\n" ++ "(def opt-diff ((o (Opt i64))) -> (i64 (>= result 0)) (match o ((ONone) 0) ((OSome a) (let ((d (- a a))) (if (< d 0) 0 d)))))\n" ++ "(data T2g (A2g (h i64) (tt T2g)) (B2g (h i64) (tt T2g)) (E2g))\n" ++ "(def guard-shadow-pick ((o (Opt i64)) (n i64)) -> (i64 (or (= result 0) (= result n)))\n" ++ "  (requires (and (>= n 2000) (< n 3000)))\n" ++ "  (match o ((OSome n) :when (> n 1000) 0) ((OSome _) n) ((ONone) 0)))\n" ++ "(def guard-shadow-ung-first ((o (Opt i64)) (n i64)) -> (i64 (or (= result 0) (= result n)))\n" ++ "  (requires (and (>= n 2000) (< n 3000)))\n" ++ "  (match o ((ONone) 0) ((OSome n) :when (> n 1000) 0) ((OSome _) n)))\n" ++ "(def guard-shadow-scrut () -> (i64 (= result 3))\n" ++ "  (let ((l (Link 5 (Link 6 (Empty)))))\n" ++ "    (match l ((Link h l) :when (> h 100) 1) ((Link h l2) :when (> h 5) 2) (_ 3))))\n" ++ "(def guard-shadow-or () -> (i64 (= result 3))\n" ++ "  (let ((l (A2g 5 (B2g 6 (E2g)))))\n" ++ "    (match l ((or (A2g h l) (B2g h l)) :when (> h 100) 1) ((or (A2g h l2) (B2g h l2)) :when (> h 5) 2) (_ 3))))\n" ++ "(def guard-shadow-irref ((o i64) (n i64)) -> (i64 (or (= result 0) (= result n)))\n" ++ "  (requires (and (>= n 2000) (< n 3000)))\n" ++ "  (match o (n :when (> n 1000) 0) (_ n)))\n" ++ "(def guard-shadow-struct ((p Pt2) (x i64)) -> (i64 (or (= result 0) (= result x)))\n" ++ "  (requires (and (>= x 2000) (< x 3000)))\n" ++ "  (match p ((Pt2 x y) :when (> x 1000) 0) (_ x)))\n" ++ "(def guard-shadow-nested ((a (Opt i64)) (b (Opt i64)) (n i64)) -> (i64 (or (= result 0) (= result n)))\n" ++ "  (requires (and (>= n 2000) (< n 3000)))\n" ++ "  (match a ((OSome n) :when (match b ((OSome n) :when (> n 1000) t) (_ nil)) 0) ((OSome _) n) ((ONone) 0)))\n" ++ "(def guard-shadow-aval (o n) (match o (n :when (> n 1000) 0) (_ n)))\n" ++ "(law guard-shadow-aval-fall () (guard-shadow-aval 7 2500) 2500)\n" ++ "(law guard-shadow-aval-hit () (guard-shadow-aval 1500 2500) 0)\n" ++ "(def guard-shadow-aval-or (o n) (match o ((or (cons n _) (vec n _)) :when (> n 1000) 0) (_ n)))\n" ++ "(law guard-shadow-aval-or-fall () (guard-shadow-aval-or (cons 7 9) 2500) 2500)\n" ++ "(law guard-shadow-aval-or-hit () (guard-shadow-aval-or (cons 1500 9) 2500) 0)\n" ++ "(def guard-let-rhs ((x i64)) -> (i64 (>= result 20))\n" ++ "  (let ((v (match x (a :when (> a 100) 1) (_ 2)))) (if (= v 2) 20 30)))\n" ++ "(def guard-outer-scrut ((x i64)) -> (i64 (>= result 10))\n" ++ "  (match (match x (a :when (> a 100) 1) (_ 2)) (1 10) (_ 20)))\n" ++ "(def guard-take-pos ((xs Lst)) -> (i64 (>= result 0))\n" ++ "  (match xs ((Empty) 0) ((Link h tl) :when (> h 0) (+ 1 (guard-take-pos tl))) ((Link _ _) 0)))\n" ++ "(def guard-take-pos-rec ((xs Lst)) -> i64\n" ++ "  (match xs ((Empty) 0) ((Link h tl) :when (> h 0) (+ h (guard-take-pos-rec tl))) ((Link _ tl) (guard-take-pos-rec tl))))\n" ++ "(data Tree3g (Leaf3g) (NodeAg (v i64) (s Tree3g)) (NodeBg (s Tree3g)))\n" ++ "(def guard-count-a ((tr Tree3g)) -> (i64 (>= result 0))\n" ++ "  (match tr ((Leaf3g) 0) ((NodeAg v s) :when (> v 0) (+ 1 (guard-count-a s))) ((NodeAg _ _) 0) ((NodeBg _) 0)))\n" ++ "(def guard-count-a-rec ((tr Tree3g)) -> i64\n" ++ "  (match tr ((Leaf3g) 0) ((NodeAg v s) :when (> v 0) (+ 1 (guard-count-a-rec s))) ((NodeAg _ s) (guard-count-a-rec s)) ((NodeBg s) (guard-count-a-rec s))))\n" ++ "(def guard-cd ((m i64) (n i64)) -> (i64 (= result 0))\n" ++ "  (requires (>= n 0))\n" ++ "  (decreases n)\n" ++ "  (match m (k :when (> k 100) 0) (_ (if (> n 0) (guard-cd m (- n 1)) 0))))\n" ++ "(def u8-ref-set ((buf !u8-vec) (b i64)) -> i64 (requires (and (> (u8-vec-len buf) 0) (>= b 0) (<= b 255))) (ensures (= result b)) (u8-vec-ref (u8-vec-set buf 0 b) 0))\n" ++ "(def i32-ref-set ((buf !i32-vec) (v i64)) -> i64 (requires (and (> (i32-vec-len buf) 0) (>= v -2147483648) (<= v 2147483647))) (ensures (= result v)) (i32-vec-ref (i32-vec-set buf 0 v) 0))\n").

%% Types-audit negatives refused at extraction: equal/eq and two-unvalidated arithmetic on payloads/fields/bools,
%% catch-all arms and `len` on unvalidated values, compiler-split refinements mentioning `result` (V-03), literal
%% patterns (F1) and struct patterns (F3) on unvalidated values.
xal_st_ta_extract_negs() ->
    [
        "(struct (Cell a) (c a)) (def f ((x (Cell i64))) -> (i64 (= result 1)) (let ((v (cell-c x))) (match (- v v) (0 1) (_ 2))))",
        "(data (Box a) (Bx (v a))) (def f ((b (Box i64))) -> (i64 (= result 1)) (match b ((Bx v) (match (- v v) (0 1) (_ 2)))))",
        "(struct (Cell a) (c a)) (def f ((x (Cell i64))) -> (i64 (= result 1)) (let ((v (cell-c x))) (match (- v v) ((or 0 1) 1) (_ 2))))",
        "(data (Box a) (Bx (v a))) (def f ((x (Box i64))) -> (i64 (= result 1)) (match x ((Bx v) (match (Bx (- v v)) ((Bx 0) 1) ((Bx _) 2)))))",
        "(def f ((v (vec i64))) -> (i64 (= result 1)) (let ((a (vec-get-or v 0 0))) (match (- a a) (0 1) (_ 2))))",
        "(data (Box a) (Bx (v a))) (def f ((b (Box i64))) -> (i64 (= result 1)) (match b ((Bx v) (if (match (- v v) (0 t)) 1 2))))",
        "(data Tk (TNum (n i64)) (TStr (s str))) (def f ((x Tk)) -> (i64 (>= result 0)) (match x ((TNum n) 0) ((TStr \"a\") 1) ((TStr _) 2)))",
        "(data (Box a) (Bx (v a))) (def f ((b (Box i64))) -> (i64 (= result 1)) (match b ((Bx v) (match v (0 1) (_ 1)))))",
        "(struct Ps (a i64) (s str)) (struct (Cell a) (c a)) (def f ((x (Cell Ps))) -> (i64 (= result 1)) (if (match (cell-c x) ((Ps a s) t)) 1 2))",
        "(struct Ps (a i64) (s str)) (data (Box a) (Bx (v a))) (def f ((b (Box Ps))) -> (i64 (= result 1)) (match b ((Bx p) (if (match p ((Ps x y) t)) 1 2))))",
        "(struct Ps (a i64) (s str)) (struct Wrapper (inner Ps) (n i64)) (def f ((o Wrapper)) -> (i64 (= result 1)) (if (match o ((Wrapper (Ps a s) n) t)) 1 2))",
        "(def f ((xs (list i64))) -> (i64 (= result 1)) (if (equal xs xs) 1 0))",
        "(type Nums (list i64)) (def f ((xs Nums)) -> (i64 (= result 1)) (if (equal xs xs) 1 0))",
        "(struct Holder (xs (list i64))) (def f ((h Holder)) -> (i64 (= result 1)) (if (equal h h) 1 0))",
        "(data Wrap (Mk (xs (list i64)))) (def f ((w Wrap)) -> (i64 (= result 1)) (if (equal w w) 1 0))",
        "(struct (Bx a) (val a)) (def f ((b (Bx i64))) -> (i64 (= result 1)) (if (equal (Bx-val b) (Bx-val b)) 1 0))",
        "(data (Opt a) (ONone) (OSome (val a))) (def f ((o (Opt i64))) -> (i64 (= result 1)) (match o ((ONone) 1) ((OSome n) (if (= n n) 1 0))))",
        "(data (Opt a) (ONone) (OSome (val a))) (def f ((o (Opt i64)) (p (Opt i64))) -> (i64 (= result 1)) (match o ((ONone) 1) ((OSome a) (match p ((ONone) 1) ((OSome b) (if (= (+ a b) (+ b a)) 1 0))))))",
        "(def f ((b bool)) -> (i64 (= result 1)) (if (equal b b) 1 0))",
        "(def f ((a bool) (b bool)) -> (i64 (= result 1)) (if (equal a b) (if (eq a b) 1 0) 1))",
        "(struct Mixed (n i64) (tag str)) (def f ((m Mixed)) -> (i64 (= result 1)) (if (equal m m) 1 0))",
        "(data Tok (Num (n i64)) (NilTok)) (def f ((x Tok)) -> (i64 (= result 1)) (if (equal x x) 1 0))",
        "(data Tok2 (Num2 (n i64)) (Str2 (s str))) (def f ((x Tok2)) -> (i64 (= result 1)) (match x ((Num2 n) 1) ((Str2 s) (if (equal s s) 1 0))))",
        "(struct P2 (a i64) (b i64)) (def f ((p P2)) -> (i64 (= result 1)) (if (equal p p) 1 0))",
        "(data Lst (Empty) (Link (h i64) (tl Lst))) (def f ((x Lst)) -> (i64 (= result 1)) (match x ((Empty) 1) ((Link h tl) (match tl ((Empty) 1) ((Link a b) 1) (_ 0)))))",
        "(data Lst (Empty) (Link (h i64) (tl Lst))) (def f ((x Lst)) -> (i64 (= result 1)) (match x ((Empty) 1) ((Link h (Empty)) 1) ((Link h (Link a b)) 1) ((Link h _) 0)))",
        "(data Flag (FA) (FB)) (data Wrap (Mk (fl Flag))) (def f ((w Wrap)) -> (i64 (= result 1)) (match w ((Mk (FA)) :when (= 1 1) 1) ((Mk (FB)) 1) ((Mk _) 0)))",
        "(struct (Bx a) (val a)) (def f ((b (Bx str))) -> (i64 (>= result 0)) (len (Bx-val b)))",
        "(type result i64) (type (fail a) i64) (def fail ((xs (list i64))) -> bool nil) (def (bad z) ((x z)) -> (list (fail result)) nil)",
        "(type (result a) i64) (def result ((x i64)) -> bool nil) (def (bad a) ((a i64)) -> (list (result a)) nil)",
        "(data (Result o e) (Ok (v o)) (Err (e e))) (data (Opt a) (ONone) (OSome (val a))) (def f ((x i64)) -> (Opt (Result i64 str)) (ONone))",
        "(def boom ((m i64) (n i64)) -> (i64 (= result result)) (match m (n :when (= n 0) 0) (_ (/ 10 n))))",
        "(struct Pt (x i64) (y i64)) (def boom2 ((p Pt) (x i64)) -> (i64 (= result result)) (match p ((Pt x y) :when (= x 0) 0) (_ (/ 10 x))))"
    ].

%% Negatives that extract but whose spec theorem the Lean kernel must refute: no fix61 range on payloads or generic
%% fields (V-02/V-05), decreases measures that are not provably non-negative on entry (V-06), a guarded `or` clause
%% retried per alternative (F2, typed and AVal/law models), no integer identity on two unvalidated ints (F1), and
%% shadowed `:when` guard continuations in typed and AVal models (single arm, unguarded-first, irrefutable var/struct,
%% scrutinee shadowing, and guarded `(or ...)` groups).
xal_st_ta_kernel_negs() ->
    [
        "(data P (Pr (a i64) (b i64))) (def f () -> (i64 (= result 1)) (match (Pr 1 9) ((or (Pr x _) (Pr _ x)) :when (> x 5) 1) (_ 2)))",
        "(data Q (QA (x i64) (y i64)) (QC)) (def f () -> (i64 (= result 1)) (match (QA 1 9) ((or (QA x _) (QA _ x)) :when (> x 5) 1) ((QA _ _) 2) ((QC) 3)))",
        "(def g (l) (match l ((or (cons x _) (cons _ (cons x _))) :when (> x 6) x) (_ 0))) (law g-59 () (g (list 5 9)) 9)",
        "(data (Opt a) (ONone) (OSome (val a))) (def pick ((o (Opt i64)) (n i64)) -> (i64 (<= result 1000)) (requires (and (>= n 2000) (< n 3000))) (match o ((OSome n) :when (> n 1000) 0) ((OSome _) n) ((ONone) 0)))",
        "(data (Opt a) (ONone) (OSome (val a))) (def pick2 ((o (Opt i64)) (n i64)) -> (i64 (<= result 1000)) (requires (and (>= n 2000) (< n 3000))) (match o ((ONone) 0) ((OSome n) :when (> n 1000) 0) ((OSome _) n)))",
        "(data Lst (Nl) (Cns (h i64) (tl Lst))) (def f () -> (i64 (= result 2)) (let ((l (Cns 5 (Cns 6 (Nl))))) (match l ((Cns h l) :when (> h 100) 1) ((Cns h l2) :when (> h 5) 2) (_ 3))))",
        "(data T2 (A2 (h i64) (tt T2)) (B2 (h i64) (tt T2)) (E2)) (def k () -> (i64 (= result 2)) (let ((l (A2 5 (B2 6 (E2))))) (match l ((or (A2 h l) (B2 h l)) :when (> h 100) 1) ((or (A2 h l2) (B2 h l2)) :when (> h 5) 2) (_ 3))))",
        "(def f ((o i64) (n i64)) -> (i64 (<= result 1000)) (requires (and (>= n 2000) (< n 3000))) (match o (n :when (> n 1000) 0) (_ n)))",
        "(struct Pt (x i64) (y i64)) (def spick ((p Pt) (x i64)) -> (i64 (<= result 1000)) (requires (and (>= x 2000) (< x 3000))) (match p ((Pt x y) :when (> x 1000) 0) (_ x)))",
        "(def k (o n) (match o (n :when (> n 1000) 0) (_ n))) (law k-capture () (k 7 2500) 7)",
        "(def ko (o n) (match o ((or (cons n _) (vec n _)) :when (> n 1000) 0) (_ n))) (law ko-capture () (ko (cons 7 9) 2500) 7)",
        "(data (Box a) (Bx (v a))) (def f ((b (Box i64))) -> (i64 (= result 0)) (match b ((Bx v) (- v v))))",
        "(data (Opt a) (ONone) (OSome (val a))) (def f ((o (Opt i64))) -> (i64 (= result 0)) (match o ((ONone) 0) ((OSome n) (if (> n 1152921504606846975) 1 0))))",
        "(struct (Bx a) (val a)) (def f ((b (Bx i64))) -> (i64 (= result 0)) (if (> (Bx-val b) 1152921504606846975) 1 0))",
        "(data Tok (Num (n i64)) (NilTok)) (def f ((x Tok)) -> (i64 (= result 0)) (match x ((NilTok) 0) ((Num n) (if (> n 1152921504606846975) 1 0))))",
        "(def f ((x i64)) -> (i64 (= result x)) (decreases -1) x)",
        "(def f ((n i64)) -> (i64 (= result 0)) (decreases n) (if (<= n 0) 0 (f (- n 1))))",
        "(def f ((n i64)) -> i64 (requires (>= n 0)) (decreases (- n 10)) n)"
    ].

%% Emit a few independently extracted negatives under distinct namespaces with a single prelude import.
%% Record half-open source line spans; a missing extraction invalidates the batch, not a kernel result.
% local
% -spec xal_st_neg_chunk(list(string()), string(), integer(), integer(), integer(), list(string()), list({integer(), integer()})) -> list() | nil.
xal_st_neg_chunk(Srcs, Prefix, Idx, Remaining, Line, Texts, Spans) ->
    case ((Srcs =:= nil orelse Srcs =:= []) orelse (Remaining =:= 0)) of
        true -> al_vec([Srcs, Idx, bytes_concat(lists:reverse(Texts)), lists:reverse(Spans)]);
        false ->
            Pr = xal_parse_lisp(al_car(Srcs)),
            case al_null(al_car(Pr)) of
                true -> nil;
                false ->
                    {values, Ok, Code, _Dc, _Lc} = xal_translate_program_opts(al_cdr(Pr), (Prefix ++ al_str(Idx)), true),
                    Start = case al_truthy(Ok) of
                        true -> string_find(Code, "namespace ", 0);
                        false -> -1
                    end,
                    case (Start < 0) of
                        true -> nil;
                        false ->
                            Text = (al_sub(Code, Start, al_len(Code)) ++ "\n"),
                            Next = xal_st_count_nl(Text, 0, al_len(Text), Line),
                            xal_st_neg_chunk(
                                al_cdr(Srcs),
                                Prefix,
                                al_wrap((Idx + 1)),
                                al_wrap((Remaining - 1)),
                                Next,
                                al_cons(Text, Texts),
                                al_cons(al_cons(Line, Next), Spans)
                            )
                    end
            end
    end.

%% Build N literal integer match arms `(0 0) ... (N-1 N-1)` tail-recursively for wide-match self-test fixtures.
% local
% -spec xal_st_wide_match_arms(integer(), integer(), list(string())) -> string().
xal_st_wide_match_arms(I, N, Acc) ->
    case (I >= N) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            xal_st_wide_match_arms(
                al_wrap((I + 1)),
                N,
                al_cons(("(" ++ al_str(I) ++ " " ++ al_str(I) ++ ") "), Acc)
            )
    end.

%% Build N small typed defs `(def g0 ((x i64)) -> i64 (fx+ x 0)) ...` for O(N) `tsigs`-cache regression testing.
% local
% -spec xal_st_many_typed_defs(integer(), integer(), list(string())) -> string().
xal_st_many_typed_defs(I, N, Acc) ->
    case (I >= N) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            xal_st_many_typed_defs(
                al_wrap((I + 1)),
                N,
                al_cons(("(def g" ++ al_str(I) ++ " ((x i64)) -> i64 (fx+ x " ++ al_str(I) ++ "))\n"), Acc)
            )
    end.

%% Build a D-deep nested call string `open...open + leaf + close...close` in O(D) for regression tests.
% local
% -spec xal_st_nest_str(string(), integer(), string(), string(), list(string()), list(string())) -> string().
xal_st_nest_str(Open, D, Leaf, Close, Pfxs, Sfxs) ->
    case (D =< 0) of
        true -> bytes_concat(xal_rev_append(Pfxs, al_cons(Leaf, Sfxs)));
        false -> xal_st_nest_str(Open, al_wrap((D - 1)), Leaf, Close, al_cons(Open, Pfxs), al_cons(Close, Sfxs))
    end.

%% Verify wide `match` extraction (1500 arms), 600 typed defs, and 1500-deep arithmetic/fix61 trees run in O(N).
% !caps: !io
xal_st_wide_match() ->
    Arms = xal_st_wide_match_arms(0, 1500, nil),
    S1 = ("(def wm ((x i64)) -> i64 (match x " ++ Arms ++ "(_ 0)))\n"),
    S2 = ("(def wm ((x i64)) -> i64 (match x " ++ Arms ++ "(_ 1)))\n"),
    S3 = xal_st_many_typed_defs(0, 600, nil),
    S4 = ("(def da (x) " ++ xal_st_nest_str("(+ 1 ", 1500, "x", ")", nil, nil) ++ ")\n" ++ "(def dfx ((x i64)) -> i64 " ++ xal_st_nest_str("(fx+ 1 ", 1500, "x", ")", nil, nil) ++ ")\n"),
    S5 = "(def bad ((x int)) -> i64 (fx+ (+ x 1) 2))\n",
    P1 = xal_parse_lisp(S1),
    P2 = xal_parse_lisp(S2),
    P3 = xal_parse_lisp(S3),
    P4 = xal_parse_lisp(S4),
    P5 = xal_parse_lisp(S5),
    Ok = case (al_truthy(al_car(P1)) andalso
        al_truthy(al_car(P2)) andalso
        al_truthy(al_car(P3)) andalso
        al_truthy(al_car(P4)) andalso
        al_truthy(al_car(P5))) of
        true ->
            {values, Ok1, C1, _D1, _L1} = xal_translate_program_opts(al_cdr(P1), "WideMatch1", true),
            {values, Ok2, C2, _D2, _L2} = xal_translate_program_opts(al_cdr(P2), "WideMatch2", true),
            {values, Ok3, C3, D3, _L3} = xal_translate_program_opts(al_cdr(P3), "WideTyped", true),
            {values, Ok4, C4, _D4, _L4} = xal_translate_program_opts(al_cdr(P4), "DeepArith", true),
            {values, Ok5, E5, _D5, _L5} = xal_translate_program_opts(al_cdr(P5), "DeepArithNeg", true),
            I1 = case al_truthy(Ok1) of
                true -> string_find(C1, "match:", 0);
                false -> -1
            end,
            I2 = case al_truthy(Ok2) of
                true -> string_find(C2, "match:", 0);
                false -> -1
            end,
            case al_truthy(Ok1) of
                true ->
                    case al_truthy(Ok2) of
                        true ->
                            case al_truthy(Ok3) of
                                true ->
                                    case al_truthy(Ok4) of
                                        true ->
                                            case (not al_truthy(Ok5)) of
                                                true ->
                                                    case al_truthy(xal_str_contains_p(E5, "fixnum-only operator fx+")) of
                                                        true ->
                                                            case (D3 =:= 600) of
                                                                true ->
                                                                    case al_truthy(xal_str_contains_p(C3, "def g599_typed")) of
                                                                        true ->
                                                                            case al_truthy(xal_str_contains_p(C4, "def dfx_typed")) of
                                                                                true ->
                                                                                    ((I1 >= 0) andalso
                                                                                        (I2 >= 0) andalso
                                                                                        (not (al_sub(C1, I1, al_wrap((I1 + 48))) =:= al_sub(C2, I2, al_wrap((I2 + 48))))));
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
    xal_st_report(
        "wide-match-linear-digest",
        Ok,
        case al_truthy(Ok) of
            true -> "1500-arm match, 600 typed defs, and 1500-deep arith/fx trees extracted in O(N) with distinct Merkle digests";
            false -> "wide match, 600-def typed, or deep arith/fx extraction failed"
        end
    ).

%% Write bounded batches so Lean starts and imports fewer times without serializing all kernel negatives.
% local
% !caps: !fs
% -spec xal_st_prep_neg_batches(list(string()), string(), string(), integer(), list(list(string())), list(any())) -> {list(), list()}.
xal_st_prep_neg_batches(Srcs, TmpDir, Prefix, Idx, Jobs, Keys) ->
    case (Srcs =:= nil orelse Srcs =:= []) of
        true -> al_cons(lists:reverse(Jobs), lists:reverse(Keys));
        false ->
            Chunk = xal_st_neg_chunk(Srcs, Prefix, Idx, 10, 3, nil, nil),
            case (Chunk =:= nil orelse Chunk =:= []) of
                true -> [nil | [nil]];
                false ->
                    Key = (Prefix ++ al_str(Idx)),
                    Path = (TmpDir ++ "/" ++ Key ++ ".lean"),
                    write_file(Path, ("import AlienPrelude\n\n" ++ al_at(Chunk, 2))),
                    xal_st_prep_neg_batches(
                        al_at(Chunk, 0),
                        TmpDir,
                        Prefix,
                        al_at(Chunk, 1),
                        al_cons([Key, Path], Jobs),
                        al_cons(al_vec([Key, Path, al_at(Chunk, 3)]), Keys)
                    )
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

al_try(Thunk) ->
    try {al_vec, [ok, Thunk()]}
    catch _:Reason -> {al_vec, [err, Reason]}
    end.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

