% [Alien pure view (erlang) | 63 fns, 0 structs | 25 effectful]
% effects: spawn=1
-module(alien_mod).
-export([xal_st_ta_negs_refuted_p/5, xal_st_prep_types_audit/3, xal_st_finish_types_audit/5, xal_st_t7_pos_src/0, xal_st_t7_neg_srcs/0, xal_st_t7_kernel_negs/0, xal_st_prep_t7_types/3, xal_st_finish_t7_types/5, xal_st_r6_pos_src/0, xal_st_r6_extract_negs/0, xal_st_prep_r6/3, xal_st_finish_r6/5, xal_st_w8_pos_src/0, xal_st_w8_extract_negs/0, xal_st_w8_kernel_negs/0, xal_st_prep_w8/3, xal_st_finish_w8/5, xal_st_t9a_pos_src/0, xal_st_t9a_extract_negs/0, xal_st_t9a_kernel_negs/0, xal_st_prep_t9a_types/3, xal_st_finish_t9a_types/5, xal_run_self_test_suites/4]).

%% Find the negative to which a diagnostic belongs; return nil for spurious or unlocated errors.
% local
% -spec xal_st_error_span(integer(), list({integer(), integer()})) -> integer() | nil.
xal_st_error_span(Line, Spans) ->
    case (Spans =:= nil orelse Spans =:= []) of
        true -> nil;
        false -> case (Line < caar(Spans)) of
            true -> nil;
            false -> case (Line < cdar(Spans)) of
                true -> caar(Spans);
                false -> xal_st_error_span(Line, al_cdr(Spans))
            end
        end
    end.

%% Require at least one error in every snippet and reject errors outside the generated negative programs.
% local
% -spec xal_st_error_spans_exact_p(list(integer()), list({integer(), integer()}), #{integer() => boolean()}) -> boolean().
xal_st_error_spans_exact_p(Lines, Spans, Seen) ->
    case (Lines =:= nil orelse Lines =:= []) of
        true -> (al_len(Seen) =:= xal_proper_list_len(Spans));
        false ->
            Span = xal_st_error_span(al_car(Lines), Spans),
            case (not (Span =:= nil orelse Span =:= [])) of
                true ->
                    xal_st_error_spans_exact_p(al_cdr(Lines), Spans, al_put(Seen, Span, true));
                false -> nil
            end
    end.

%% A batch passes only when Lean actually refutes each program with proof errors, not parse or type errors.
% local
% -spec xal_st_neg_batch_ok_p(any(), list({integer(), integer()})) -> boolean().
xal_st_neg_batch_ok_p(Rx, Spans) ->
    Out = (al_nth(1, Rx) ++ "\n" ++ al_nth(2, Rx)),
    case (al_car(Rx) =:= 1) of
        true ->
            case al_truthy(xal_st_error_spans_exact_p(xal_st_err_lines(Out), Spans, #{})) of
                true ->
                    xal_st_err_kinds_ok(Out);
                false -> nil
            end;
        false -> nil
    end.

%% Use the same refutation gate for parallel worker results and direct serial execution.
% !caps: !exec
xal_st_ta_negs_refuted_p(LeanBin, TmpDir, ResMap, Keys, UsePre) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> true;
        false -> case al_null(al_car(Keys)) of
            true -> nil;
            false -> Kp = al_car(Keys),
            Rx = xal_st_get_lean_res(LeanBin, TmpDir, ResMap, al_at(Kp, 0), al_at(Kp, 1), UsePre),
            case al_truthy(xal_st_neg_batch_ok_p(Rx, al_at(Kp, 2))) of
                true ->
                    xal_st_ta_negs_refuted_p(LeanBin, TmpDir, ResMap, al_cdr(Keys), UsePre);
                false -> nil
            end
        end
    end.

%% Prepares the types-audit soundness suite: the positive Lean file, span-checked kernel-negative batches,
%% and the extraction-time rejection check.
% !caps: !fs
xal_st_prep_types_audit(LeanBin, TmpDir, UsePre) ->
    case (LeanBin =:= nil orelse LeanBin =:= []) of
        true -> al_vec([skip]);
        false ->
            ExRej = xal_st_all_rejected_p(xal_st_ta_extract_negs()),
            Pres = xal_parse_lisp(xal_st_ta_pos_src()),
            case al_null(al_car(Pres)) of
                true -> al_vec([done, nil, al_cdr(Pres)]);
                false ->
                    {values, Ok, LeanCode, Dcnt, _Lcnt} = xal_translate_program_opts(al_cdr(Pres), "TypesAuditTest", UsePre),
                    case (Ok =:= nil orelse Ok =:= []) of
                        true -> al_vec([done, nil, ("positive suite failed to extract: " ++ LeanCode)]);
                        false ->
                            Ppath = (TmpDir ++ "/types_audit.lean"),
                            HasSpecs = case al_truthy(xal_str_contains_p(LeanCode, "theorem opt_clamp_spec")) of
                                true ->
                                    case al_truthy(xal_str_contains_p(LeanCode, "theorem nr_dec_spec")) of
                                        true ->
                                            case al_truthy(xal_str_contains_p(LeanCode, "theorem down_spec")) of
                                                true ->
                                                    case al_truthy(xal_str_contains_p(LeanCode, "theorem res_or_spec")) of
                                                        true ->
                                                            case al_truthy(xal_str_contains_p(LeanCode, "theorem pt2_x0_spec")) of
                                                                true ->
                                                                    case al_truthy(xal_str_contains_p(LeanCode, "theorem or_guard_twin_spec")) of
                                                                        true ->
                                                                            case al_truthy(xal_str_contains_p(LeanCode, "theorem u8_ref_set_spec")) of
                                                                                true ->
                                                                                    case al_truthy(xal_str_contains_p(LeanCode, "theorem i32_ref_set_spec")) of
                                                                                        true ->
                                                                                            case al_truthy(xal_str_contains_p(LeanCode, "theorem or_guard_multi_spec")) of
                                                                                                true ->
                                                                                                    case al_truthy(xal_str_contains_p(LeanCode, "theorem law_or_guard_g_59")) of
                                                                                                        true ->
                                                                                                            case al_truthy(xal_str_contains_p(LeanCode, "theorem opt_diff_spec")) of
                                                                                                                true ->
                                                                                                                    case al_truthy(xal_str_contains_p(LeanCode, "theorem guard_shadow_pick_spec")) of
                                                                                                                        true ->
                                                                                                                            case al_truthy(xal_str_contains_p(LeanCode, "theorem guard_shadow_ung_first_spec")) of
                                                                                                                                true ->
                                                                                                                                    case al_truthy(xal_str_contains_p(LeanCode, "theorem guard_shadow_scrut_spec")) of
                                                                                                                                        true ->
                                                                                                                                            case al_truthy(xal_str_contains_p(LeanCode, "theorem guard_shadow_or_spec")) of
                                                                                                                                                true ->
                                                                                                                                                    case al_truthy(xal_str_contains_p(LeanCode, "theorem guard_shadow_irref_spec")) of
                                                                                                                                                        true ->
                                                                                                                                                            case al_truthy(xal_str_contains_p(LeanCode, "theorem guard_shadow_struct_spec")) of
                                                                                                                                                                true ->
                                                                                                                                                                    case al_truthy(xal_str_contains_p(LeanCode, "theorem guard_shadow_nested_spec")) of
                                                                                                                                                                        true ->
                                                                                                                                                                            case al_truthy(xal_str_contains_p(LeanCode, "theorem law_guard_shadow_aval_fall")) of
                                                                                                                                                                                true ->
                                                                                                                                                                                    case al_truthy(xal_str_contains_p(LeanCode, "theorem law_guard_shadow_aval_hit")) of
                                                                                                                                                                                        true ->
                                                                                                                                                                                            case al_truthy(xal_str_contains_p(LeanCode, "theorem law_guard_shadow_aval_or_fall")) of
                                                                                                                                                                                                true ->
                                                                                                                                                                                                    case al_truthy(xal_str_contains_p(LeanCode, "theorem law_guard_shadow_aval_or_hit")) of
                                                                                                                                                                                                        true ->
                                                                                                                                                                                                            case al_truthy(xal_str_contains_p(LeanCode, "theorem guard_let_rhs_spec")) of
                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                    case al_truthy(xal_str_contains_p(LeanCode, "theorem guard_outer_scrut_spec")) of
                                                                                                                                                                                                                        true ->
                                                                                                                                                                                                                            case al_truthy(xal_str_contains_p(LeanCode, "theorem guard_take_pos_spec")) of
                                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                                    case al_truthy(xal_str_contains_p(LeanCode, "def guard_take_pos_rec_typed")) of
                                                                                                                                                                                                                                        true ->
                                                                                                                                                                                                                                            case al_truthy(xal_str_contains_p(LeanCode, "theorem guard_count_a_spec")) of
                                                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                                                    case al_truthy(xal_str_contains_p(LeanCode, "def guard_count_a_rec_typed")) of
                                                                                                                                                                                                                                                        true ->
                                                                                                                                                                                                                                                            xal_str_contains_p(LeanCode, "theorem guard_cd_spec");
                                                                                                                                                                                                                                                        false -> nil
                                                                                                                                                                                                                                                    end;
                                                                                                                                                                                                                                                false -> nil
                                                                                                                                                                                                                                            end;
                                                                                                                                                                                                                                        false -> nil
                                                                                                                                                                                                                                    end;
                                                                                                                                                                                                                                false -> nil
                                                                                                                                                                                                                            end;
                                                                                                                                                                                                                        false -> nil
                                                                                                                                                                                                                    end;
                                                                                                                                                                                                                false -> nil
                                                                                                                                                                                                            end;
                                                                                                                                                                                                        false -> nil
                                                                                                                                                                                                    end;
                                                                                                                                                                                                false -> nil
                                                                                                                                                                                            end;
                                                                                                                                                                                        false -> nil
                                                                                                                                                                                    end;
                                                                                                                                                                                false -> nil
                                                                                                                                                                            end;
                                                                                                                                                                        false -> nil
                                                                                                                                                                    end;
                                                                                                                                                                false -> nil
                                                                                                                                                            end;
                                                                                                                                                        false -> nil
                                                                                                                                                    end;
                                                                                                                                                false -> nil
                                                                                                                                            end;
                                                                                                                                        false -> nil
                                                                                                                                    end;
                                                                                                                                false -> nil
                                                                                                                            end;
                                                                                                                        false -> nil
                                                                                                                    end;
                                                                                                                false -> nil
                                                                                                            end;
                                                                                                        false -> nil
                                                                                                    end;
                                                                                                false -> nil
                                                                                            end;
                                                                                        false -> nil
                                                                                    end;
                                                                                false -> nil
                                                                            end;
                                                                        false -> nil
                                                                    end;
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
                            NoSorrySrc = (not al_truthy(xal_str_contains_p(LeanCode, "sorry"))),
                            Nr = begin
                                write_file(Ppath, LeanCode),
                                xal_st_prep_neg_batches(xal_st_ta_kernel_negs(), TmpDir, "TaNeg", 0, nil, nil)
                            end,
                            al_vec([
                                run,
                                al_cons(["types_audit", Ppath], al_car(Nr)),
                                al_vec([Ppath, Dcnt, NoSorrySrc, HasSpecs, ExRej, al_cdr(Nr)])
                            ])
                    end
            end
    end.

%% Checks the types-audit suite: positive specs kernel-proved without sorry, every extraction negative refused, and
%% every kernel negative refuted by the Lean kernel.
% !caps: (!io !exec)
xal_st_finish_types_audit(LeanBin, TmpDir, Prep, ResMap, UsePre) ->
    Tag = al_at(Prep, 0),
    case (Tag =:= skip) of
        true -> xal_st_skip("types-audit-v01-v10-lean4");
        false -> case (Tag =:= done) of
            true -> xal_st_report("types-audit-v01-v10-lean4", al_at(Prep, 1), al_at(Prep, 2));
            false -> St = al_at(Prep, 2),
            Ppath = al_at(St, 0),
            Dcnt = al_at(St, 1),
            NoSorrySrc = al_at(St, 2),
            HasSpecs = al_at(St, 3),
            ExRej = al_at(St, 4),
            Nkeys = al_at(St, 5),
            Rx = xal_st_get_lean_res(LeanBin, TmpDir, ResMap, "types_audit", Ppath, UsePre),
            Rc = al_nth(0, Rx),
            Out = al_nth(1, Rx),
            Err = al_nth(2, Rx),
            NoSorryAx = xal_st_no_sorry_ax_p(Out, Err),
            KernOk = xal_st_ta_negs_refuted_p(LeanBin, TmpDir, ResMap, Nkeys, UsePre),
            Pass = case (Rc =:= 0) of
                true ->
                    case al_truthy(NoSorrySrc) of
                        true ->
                            case al_truthy(NoSorryAx) of
                                true ->
                                    case al_truthy(HasSpecs) of
                                        true ->
                                            case al_truthy(ExRej) of true -> KernOk; false -> nil end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            xal_st_report(
                "types-audit-v01-v10-lean4",
                Pass,
                case al_truthy(Pass) of
                    true -> ("exit=0 sorry=0 defuns=" ++ al_str(Dcnt) ++ " extract_rejected=" ++ al_str(xal_proper_list_len(xal_st_ta_extract_negs())) ++ " kernel_refuted=" ++ al_str(xal_proper_list_len(xal_st_ta_kernel_negs())));
                    false ->
                        ("rc=" ++ al_str(Rc) ++ " has_specs=" ++ case al_truthy(HasSpecs) of
                    true -> "t";
                    false -> "nil"
                end ++ " extract_rejected=" ++ case al_truthy(ExRej) of
                    true -> "t";
                    false -> "nil"
                end ++ " kernel_refuted=" ++ case al_truthy(KernOk) of
                    true -> "t";
                    false -> "nil"
                end ++ " err=" ++ Err ++ " out=" ++ Out)
                end
            )
        end
    end.

%% Positive T7 typing & effect parity source exercised under live Lean 4.36.0 kernel verification.
xal_st_t7_pos_src() ->
    ("(type Score i64)\n" ++ "(type OptScore (? Score))\n" ++ "(type PairTup (tuple Score str))\n" ++ "(type PureUnary (fn (Score) Score !pure))\n" ++ "(module T7Mod\n" ++ "  (export MOpt MTup use-mod)\n" ++ "  (type MOpt (? i64))\n" ++ "  (type MTup (tuple i64 str))\n" ++ "  (def (use-mod !e) ((o (? MOpt)) (p MTup)) -> (tuple i64 str) !e\n" ++ "    (if (null o) p (vec o \"ok\"))))\n" ++ "(import T7Mod :as tm)\n" ++ "(struct OptWrap (val (? (? Score))) (pair PairTup))\n" ++ "(def opt-or ((x (? Score)) (d Score)) -> Score\n" ++ "  (if (null x) d x))\n" ++ "(def opt-collapse ((x (? (? i64))) (y (? OptScore))) -> (? (list i64))\n" ++ "  (if (null x) (if (null y) nil (list y)) (list x)))\n" ++ "(def mk-tup ((n Score) (s str)) -> (tuple Score str)\n" ++ "  (vec n s))\n" ++ "(def tup-first ((p PairTup)) -> Score\n" ++ "  (vec-ref p 0))\n" ++ "(def tup-singleton ((n i64)) -> (tuple i64)\n" ++ "  (vec n))\n" ++ "(def keep-fn-empty ((f (fn (i64) i64 ())) (x i64)) -> i64 (+ x 1))\n" ++ "(def keep-fn-pure ((f (fn (i64) i64 !pure)) (x i64)) -> i64 (+ x 2))\n" ++ "(def keep-fn-alias ((f PureUnary) (x Score)) -> Score (+ x 3))\n" ++ "(def (apply-e a !e) ((f (fn (a) a !e)) (x a)) -> a !e x)\n" ++ "(def (bump-e !e) ((x i64)) -> i64 !e (+ x 1))\n" ++ "(def- (local-e !e) ((x i64)) -> i64 !e (+ x 2))\n" ++ "(defun (legacy-e a !e) ((x a)) -> a !e x)\n" ++ "(defun-local (legacy-loc-e !e) ((x i64)) -> i64 !e (+ x 3))\n" ++ "(def (eff-io-e !e) ((x i64)) -> i64 (!io !e) (print x) x)\n" ++ "(def spawn-job ((x i64)) -> (future i64) !actors (future x))\n" ++ "(def wait-job ((h future)) -> i64 !actors (force h))\n" ++ "(def lam-val () -> (fn (i64 any) i64 !pure)\n" ++ "  (lambda ((x i64) y) -> i64 (+ x y)))\n" ++ "(def lam-apply ((a i64) (b i64)) -> i64\n" ++ "  ((lambda ((x i64) y) -> i64 (+ x y)) a b))\n" ++ "(def lam-untyped-ret ((a i64) (b i64)) -> i64\n" ++ "  ((lambda ((x Score) y) (+ x y)) a b))\n" ++ "(def ret-mv ((x i64) (y i64)) -> (values i64 i64)\n" ++ "  (let ((s (+ x y))) s))\n" ++ "(def use-bind ((x i64) (y i64)) -> i64\n" ++ "  (bind ((a i64) (b i64)) (values x y) (+ a b)))\n" ++ "(def use-mvlet-mixed ((x Score) (y i64)) -> i64\n" ++ "  (mv-let ((a Score) b) (values x y) (+ a b)))\n" ++ "(def use-mod-call ((o (? i64))) -> (tuple i64 str)\n" ++ "  (tm/use-mod o (vec 0 \"none\")))\n" ++ "(def c2-tup-len ((p (tuple i64 i64))) -> i64 0)\n" ++ "(def c3-bind-noguard (x) (bind ((a i64)) (values x) 42))\n" ++ "(def c4-opt-ret (x) -> (? i64) x)\n" ++ "(struct RawPt (x i64) (y i64))\n" ++ "(def raw-pt-get ((p RawPt)) -> i64 (rawpt-x p))\n" ++ "(def raw-pt-vec ((v vec)) -> i64 (vec-len v))\n" ++ "(def raw-tup3 ((p (tuple sym i64 i64))) -> i64 0)\n").

%% Negative T7 syntax, uniqueness, effect-scope, impurity, and fail-closed contract checks.
xal_st_t7_neg_srcs() ->
    [
        "(def bad-q1 ((x (? !vec))) -> i64 0)",
        "(def bad-q2 ((x (? (!vec i64)))) -> i64 0)",
        "(type UV (!vec i64)) (def bad-q3 ((x (? UV))) -> i64 0)",
        "(type UV (!vec i64)) (def bad-q4 ((x (? (? UV)))) -> i64 0)",
        "(def bad-t1 ((x (tuple i64 !vec))) -> i64 0)",
        "(def bad-t2 ((x (tuple (!vec i64)))) -> i64 0)",
        "(type UV (!vec i64)) (def bad-t3 ((x (tuple i64 UV))) -> i64 0)",
        "(def bad-f1 ((x (future !vec))) -> i64 !actors 0)",
        "(def bad-f2 ((x (future (!vec i64)))) -> i64 !actors 0)",
        "(type UV (!vec i64)) (def bad-f3 ((x (future UV))) -> i64 !actors 0)",
        "(def bad-a1 ((x (tuple))) -> i64 0)",
        "(def bad-a2 ((x tuple)) -> i64 0)",
        "(def bad-a3 ((x ?)) -> i64 0)",
        "(def bad-a4 ((x (?))) -> i64 0)",
        "(def bad-a5 ((x (? i64 str))) -> i64 0)",
        "(def bad-a6 () -> (values) 0)",
        "(def bad-a7 ((x (future))) -> i64 !actors 0)",
        "(def bad-a8 ((x (future i64 str))) -> i64 !actors 0)",
        "(struct BadQ (x ?))",
        "(struct BadT (x tuple))",
        "(type BadTA1 ?)",
        "(type BadTA2 tuple)",
        "(type BadTA3 (tuple))",
        "(type BadTA4 (values))",
        "(type BadTA5 (? i64 str))",
        "(type BadTA6 (future i64 str))",
        "(def bad-l1 () (lambda ((v !vec)) v))",
        "(def bad-l2 () (lambda ((v (!vec i64))) v))",
        "(type UV (!vec i64)) (def bad-l3 () (lambda ((v UV)) v))",
        "(def bad-l4 () (lambda ((x i64)) -> i64))",
        "(def bad-l5 () (lambda ((x i64) x) x))",
        "(def bad-l6 () (lambda ((x UnknownT)) x))",
        "(def bad-l7 () (lambda ((x i64)) -> UnknownT x))",
        "(def bad-l8 ((x i64)) -> i64 ((lambda ((a i64)) a) x x))",
        "(def bad-b1 ((x i64)) -> i64 (bind ((v !vec)) (values x) 0))",
        "(def bad-b2 ((x i64)) -> i64 (mv-let ((v (!vec i64))) (values x) 0))",
        "(type UV (!vec i64)) (def bad-b3 ((x i64)) -> i64 (bind ((v UV)) (values x) 0))",
        "(def bad-b4 ((x i64)) -> i64 (bind ((a UnknownT)) (values x) 0))",
        "(def bad-e1 ((x i64)) -> i64 !e x)",
        "(def (bad-e2 !e1) ((x i64)) -> i64 (!e1 !e2) x)",
        "(def bad-e3 ((f (fn (i64) i64 !e))) -> i64 0)",
        "(def (bad-e4 !e1) ((f (fn (i64) i64 !e2))) -> i64 !e1 0)",
        "(def bad-e5 ((f (fn (i64) i64 (!io !e)))) -> i64 !io 0)",
        "(def bad-e6 ((f (fn (i64) i64 (!pure !io)))) -> i64 !io 0)",
        "(type BadE7 (fn (i64) i64 !e))",
        "(struct (BadE8 !io) (x i64))",
        "(data (BadE9 !pure) (MkE9 (x i64)))",
        "(type (BadE10 !vec) i64)",
        "(def (bad-e11 !io) ((x i64)) -> i64 x)",
        "(def (bad-e12 !pure) ((x i64)) -> i64 x)",
        "(def (bad-e13 !vec) ((x i64)) -> i64 x)",
        "(def (bad-e14 !e !e) ((x i64)) -> i64 !e x)",
        "(def (bad-e15 !) ((x i64)) -> i64 x)",
        "(def bad-imp1 ((h future)) -> i64 0)",
        "(def bad-imp2 ((h (future i64))) -> i64 0)",
        "(def bad-imp3 () -> (future i64) nil)",
        "(type MFut (future i64)) (def bad-imp4 ((h MFut)) -> i64 0)",
        "(struct BadFutS (h (future i64)))",
        "(data BadFutD (MkF (h future)))",
        "(def bad-imp5 ((x i64)) -> i64 (let (((h (future i64)) x)) 0))",
        "(def bad-imp6 ((x i64)) -> i64 (bind ((h (future i64))) (values x) 0))",
        "(def bad-imp7 () (lambda ((h (future i64))) 0))",
        "(def (eff-io-e !e) ((x i64)) -> i64 (!io !e) (print x) x) (def bad-imp8 ((x i64)) -> i64 (eff-io-e x))",
        "(def (bad-imp9 !e) ((f (fn (i64) i64 (!io !e))) (x i64)) -> i64 !e x)",
        "(def bad-imp10 ((f (fn (i64) i64 !io)) (x i64)) -> i64 x)",
        "(struct BadImpS (f (fn (i64) i64 !io)))",
        "(def bad-c1 ((x (? (tuple i64 str)))) -> i64 (ensures (>= result 0)) 0)",
        "(def bad-c2 ((p (tuple i64 str))) -> i64 (ensures (>= result 0)) 0)",
        "(def bad-h4-1 () (bind ((a nil)) (values 1) a))",
        "(def bad-h4-2 () ((lambda ((x nil)) x) 1))",
        "(def bad-h4-3 () (let (((x nil) 1)) x))",
        "(def bad-h4-4 () (lambda (x) -> nil x))",
        "(def bad-h4-5 () (let (((x _) 1)) x))",
        "(def bad-m5-1 () (bind ((a i64) (a i64)) (values 1 2) a))",
        "(def bad-m5-2 () (bind (a A) (values 1 2) a))",
        "(def bad-m5-3 () (mv-let ((a i64) (a str)) (values 1 \"x\") a))",
        "(struct ? (x i64))",
        "(struct tuple (x i64))",
        "(data future (Mk))",
        "(struct !bad (x i64))",
        "(struct || (x i64))",
        "(data (tuple a) (Mk (x a)))",
        "(def bad-l7-1 () (lambda (x) -> !vec x))",
        "(def bad-l7-2 () (lambda (x) -> (!vec i64) x))",
        "(type UV (!vec i64)) (def bad-l7-3 () (lambda (x) -> UV x))",
        "(def bad-g2 () (lambda ((f (fn (i64) i64))) f))",
        "(def bad-g3 () (lambda (x) -> (fn (i64) i64) x))"
    ].

%% T7 bogus laws (C1 closures, C2 length-only tuples & raw structs, C3 unguarded bind, C4 def/struct/data guards, H3 lambda guards, FMFix CRITICAL-1/2 rawStruct & lambda unification) that Lean 4.36.0 must refute.
xal_st_t7_kernel_negs() ->
    [
        "(law distinct-lambdas-equal () (lambda (x) (+ x 1)) (lambda (y) (* y 999)))",
        "(def mk-adder (k) (lambda (x) (+ x k))) (law distinct-closures-equal () (mk-adder 1) (mk-adder 2))",
        "(def f ((p (tuple i64 i64))) -> i64 0) (law bogus-c2-tup-elem () (not (equal (f (vec \"not-an-int\" 99)) 0)) t)",
        "(law bogus-c2-lam-tup-elem () (not (equal ((lambda ((p (tuple i64 i64))) 0) (vec \"not-an-int\" 99)) 0)) t)",
        "(struct RPt (x i64) (y i64)) (def f ((p (tuple sym i64 i64))) -> i64 0) (law bogus-c2-raw-tup () (equal (f (make-rpt 1 2)) 0) t)",
        "(def f (x) (bind ((a i64)) (values x) 42)) (law bogus-c3-bind-trap () (not (equal (f \"bad\") 42)) t)",
        "(def f ((x (? i64))) -> i64 0) (law bogus-c4-opt-str () (equal (f \"bad\") 0) t)",
        "(def f ((x (? i64))) -> i64 0) (law bogus-c4-opt-big () (equal (f 1152921504606846976) 0) t)",
        "(def f (x) -> (? i64) x) (law bogus-c4-ret-opt-big () (equal (f 1152921504606846976) 1152921504606846976) t)",
        "(def f ((p (tuple i64 str))) -> i64 0) (law bogus-c4-tup-len () (equal (f (vec 1)) 0) t)",
        "(struct BoxOpt (v (? i64))) (law bogus-c4-struct-opt-str () (boxopt-p (make-boxopt \"bad\")) t)",
        "(struct BoxOpt (v (? i64))) (law bogus-c4-struct-opt-big () (boxopt-p (make-boxopt 1152921504606846976)) t)",
        "(data OptBox (MkOpt (v (? i64)))) (law bogus-c4-data-opt () (equal (match (MkOpt \"bad\") ((MkOpt v) 1) (_ 0)) 1) t)",
        "(def f ((p pvec)) -> i64 0) (law bogus-c4-pvec () (equal (f (vec 1 2)) 0) t)",
        "(def f ((g (fn (i64) i64))) -> i64 0) (law bogus-c4-fn () (equal (f nil) 0) t)",
        "(law bogus-lam-str () ((lambda ((x str)) x) 42) 42)",
        "(law bogus-lam-ret-str () ((lambda (x) -> str x) 42) 42)",
        "(law bogus-lam-opt () ((lambda ((x (? i64))) x) \"bad\") \"bad\")",
        "(law bogus-lam-opt-ovf () ((lambda ((x (? i64))) x) 1152921504606846976) 1152921504606846976)",
        "(law bogus-lam-tup () ((lambda ((x (tuple i64 str))) x) 42) 42)",
        "(struct RPt (x i64) (y i64)) (def f ((p RPt)) -> i64 (rpt-x p)) (law bogus-fm1-raw-param () (equal (f (vec '__struct_rpt 1 2)) 1) t)",
        "(struct RPt (x i64) (y i64)) (def f ((p (? RPt))) -> i64 (if (null p) 0 (rpt-x p))) (law bogus-fm1-raw-opt-param () (equal (f (vec '__struct_rpt 1 2)) 1) t)",
        "(struct RPt (x i64) (y i64)) (def f (p) -> RPt p) (law bogus-fm1-raw-ret () (equal (f (vec '__struct_rpt 1 2)) (vec '__struct_rpt 1 2)) t)",
        "(struct RPt (x i64) (y i64)) (def f (p) -> (? RPt) p) (law bogus-fm1-raw-opt-ret () (equal (f (vec '__struct_rpt 1 2)) (vec '__struct_rpt 1 2)) t)",
        "(struct RPt (x i64) (y i64)) (law bogus-fm1-raw-get () (equal (rpt-x (vec '__struct_rpt 1 2)) 1) t)",
        "(struct RPt (x i64) (y i64)) (law bogus-fm1-raw-upd () (equal (rpt-x (rpt-with-x (vec '__struct_rpt 1 2) 9)) 9) t)",
        "(struct FPt (x f64) (y f64)) (def f ((p FPt)) -> i64 0) (law bogus-fm1-rawf64-param () (equal (f (vec '__struct_fpt (f32-vec-ref (f32-vec-make 1 1) 0) (f32-vec-ref (f32-vec-make 1 2) 0))) 0) t)",
        "(struct FPt (x f64) (y f64)) (def f ((p (tuple sym f64 f64))) -> i64 0) (law bogus-fm1-rawf64-tup () (equal (f (make-fpt (f32-vec-ref (f32-vec-make 1 1) 0) (f32-vec-ref (f32-vec-make 1 2) 0))) 0) t)",
        "(struct FPt (x f64) (y f64)) (law bogus-fm1-rawf64-get (a b) (fpt-x (vec '__struct_fpt a b)) a)",
        "(struct FPt (x f64) (y f64)) (law bogus-fm1-rawf64-upd (a b) (fpt-with-x (vec '__struct_fpt a b) b) (vec '__struct_fpt b b))",
        "(struct RPt (x i64) (y i64)) (def f ((p (tuple sym i64 i64))) -> i64 0) (law bogus-fm1-vset-keep-raw () (equal (f (vec-set (make-rpt 1 2) 1 9)) 0) t)",
        "(struct RPt (x i64) (y i64)) (def f ((p RPt)) -> i64 0) (law bogus-fm1-vset-widen-slot0 () (equal (f (vec-set (make-rpt 1 2) 0 '__struct_rpt)) 0) t)",
        "(struct RPt (x i64) (y i64)) (def f ((p RPt)) -> i64 0) (law bogus-fm1-vset-widen-ovf () (equal (f (vec-set (make-rpt 1 2) 1 9223372036854775808)) 0) t)",
        "(struct RPt (x i64) (y i64)) (law bogus-fm2-lam-raw-tup () (equal ((lambda ((p (tuple sym i64 i64))) 0) (make-rpt 1 2)) 0) t)",
        "(struct RPt (x i64) (y i64)) (law bogus-fm2-lam-opt-raw-tup () (equal ((lambda ((p (? (tuple sym i64 i64)))) 0) (make-rpt 1 2)) 0) t)",
        "(struct RPt (x i64) (y i64)) (law bogus-fm2-lam-ret-raw-tup () (equal ((lambda (x) -> (tuple sym i64 i64) x) (make-rpt 1 2)) (make-rpt 1 2)) t)",
        "(struct RPt (x i64) (y i64)) (law bogus-fm2-lam-raw-param () (equal ((lambda ((p RPt)) 0) (vec '__struct_rpt 1 2)) 0) t)",
        "(struct RPt (x i64) (y i64)) (law bogus-fm2-lam-raw-ret () (equal ((lambda (x) -> RPt x) (vec '__struct_rpt 1 2)) (vec '__struct_rpt 1 2)) t)",
        "(struct RPt (x i64) (y i64)) (law bogus-r12-raw-pred () (rpt-p (vec '__struct_rpt 1 2)) t)",
        "(struct RPt (x i64) (y i64)) (law bogus-r12-raw-match () (equal (match (vec '__struct_rpt 1 2) ((RPt x y) (+ x y)) (_ -1)) 3) t)"
    ].

%% Prepares the T7 typing & effect parity self-test: checks extraction rejections, positive Lean file, and kernel negatives.
% !caps: !fs
xal_st_prep_t7_types(LeanBin, TmpDir, UsePre) ->
    Negs = xal_st_t7_neg_srcs(),
    AllRej = xal_st_all_rejected_p(Negs),
    RejCnt = xal_proper_list_len(Negs),
    Pres = xal_parse_lisp(xal_st_t7_pos_src()),
    case (AllRej =:= nil orelse AllRej =:= []) of
        true -> al_vec([done, nil, "T7 negative parity case was not rejected"]);
        false -> case al_null(al_car(Pres)) of
            true -> al_vec([done, nil, al_cdr(Pres)]);
            false -> case (LeanBin =:= nil orelse LeanBin =:= []) of
                true -> al_vec([skip]);
                false -> {values, Ok, LeanCode, Dcnt, _Lcnt} = xal_translate_program_opts(al_cdr(Pres), "T7ParityTest", UsePre),
                case (Ok =:= nil orelse Ok =:= []) of
                    true -> al_vec([done, nil, ("T7 positive suite failed to extract: " ++ LeanCode)]);
                    false ->
                        P = (TmpDir ++ "/t7_parity.lean"),
                        Full = (LeanCode ++ xal_st_lean_model_scope("T7ParityTest") ++ "\ntheorem st_t7_eval :\n" ++ "    T7ParityTest.opt_or .nil (.int 9) = .int 9 ∧\n" ++ "    T7ParityTest.opt_or (.int 5) (.int 9) = .int 5 ∧\n" ++ "    T7ParityTest.opt_collapse (.int 3) .nil = .pair (.int 3) .nil ∧\n" ++ "    T7ParityTest.opt_collapse .nil (.int 4) = .pair (.int 4) .nil ∧\n" ++ "    T7ParityTest.tup_first (T7ParityTest.mk_tup (.int 7) (.str \"hi\")) = .int 7 ∧\n" ++ "    T7ParityTest.tup_singleton (.int 11) = .vec [.int 11] ∧\n" ++ "    T7ParityTest.bump_e (.int 41) = .int 42 ∧\n" ++ "    T7ParityTest.lam_apply (.int 3) (.int 4) = .int 7 ∧\n" ++ "    T7ParityTest.lam_untyped_ret (.int 5) (.int 6) = .int 11 ∧\n" ++ "    T7ParityTest.use_bind (.int 10) (.int 20) = .int 30 ∧\n" ++ "    T7ParityTest.use_mvlet_mixed (.int 12) (.int 30) = .int 42 ∧\n" ++ "    T7ParityTest.use_mod_call (.int 8) = .vec [.int 8, .str \"ok\"] ∧\n" ++ "    T7ParityTest.c2_tup_len (.vec [.str \"not-an-int\", .int 99]) = .int 0 ∧\n" ++ "    T7ParityTest.c3_bind_noguard (.str \"bad\") = .int 42 ∧\n" ++ "    T7ParityTest.c4_opt_ret .nil = .nil ∧\n" ++ "    T7ParityTest.c4_opt_ret (.int 7) = .int 7 ∧\n" ++ "    T7ParityTest.make_rawpt (.int 1) (.int 2) = .rawStruct 0 \"__struct_rawpt\" [.int 1, .int 2] ∧\n" ++ "    T7ParityTest.raw_pt_get (T7ParityTest.make_rawpt (.int 1) (.int 2)) = .int 1 ∧\n" ++ "    T7ParityTest.raw_pt_get (T7ParityTest.aVecSet (T7ParityTest.make_rawpt (.int 1) (.int 2)) (.int 1) (.int 9)) = .int 9 ∧\n" ++ "    T7ParityTest.raw_pt_vec (T7ParityTest.make_rawpt (.int 1) (.int 2)) = .int 3 ∧\n" ++ "    T7ParityTest.raw_tup3 (.vec [.sym \"__struct_rawpt\", .int 1, .int 2]) = .int 0 ∧\n" ++ "    T7ParityTest.raw_tup3 (T7ParityTest.aVecSet (T7ParityTest.make_rawpt (.int 1) (.int 2)) (.int 1) (.str \"bad\")) = .int 0 ∧\n" ++ "    T7ParityTest.rawpt_p (T7ParityTest.make_rawpt (.int 1) (.int 2)) = T7ParityTest.aTrue ∧\n" ++ "    T7ParityTest.rawpt_p (T7ParityTest.make_rawpt (.int 1) (.int 2)) = T7ParityTest.aTrue ∧\n" ++ "    T7ParityTest.rawpt_p (.vec [.sym \"__struct_rawpt\", .int 1, .int 2]) = .nil ∧\n" ++ "    T7ParityTest.aVecLen (T7ParityTest.make_rawpt (.int 1) (.int 2)) = .int 3 ∧\n" ++ "    T7ParityTest.aLen (T7ParityTest.make_rawpt (.int 1) (.int 2)) = .int 3 ∧\n" ++ "    T7ParityTest.aLength (T7ParityTest.make_rawpt (.int 1) (.int 2)) = .int 3 ∧\n" ++ "    T7ParityTest.aVecRef (T7ParityTest.make_rawpt (.int 1) (.int 2)) (.int 0) = .sym \"__struct_rawpt\" ∧\n" ++ "    T7ParityTest.aVecRef (T7ParityTest.make_rawpt (.int 1) (.int 2)) (.int (-1)) = .int 2 ∧\n" ++ "    T7ParityTest.aAt (T7ParityTest.make_rawpt (.int 1) (.int 2)) (.int 1) = .int 1 ∧\n" ++ "    T7ParityTest.aVecGetOr (T7ParityTest.make_rawpt (.int 1) (.int 2)) (.int 5) (.int 99) = .int 99 ∧\n" ++ "    T7ParityTest.make_optwrap .nil (.vec [.int 1, .str \"a\"]) = .vec [.sym \"__struct_optwrap\", .nil, .vec [.int 1, .str \"a\"]] := by model_decide\n" ++ "theorem st_t7_raw_eq :\n" ++ "    T7ParityTest.aEqual (T7ParityTest.make_rawpt (.int 1) (.int 2)) (.vec [.sym \"__struct_rawpt\", .int 1, .int 2]) = T7ParityTest.aTrue ∧\n" ++ "    T7ParityTest.aEqual (.vec [.sym \"__struct_rawpt\", .int 1, .int 2]) (T7ParityTest.make_rawpt (.int 1) (.int 2)) = T7ParityTest.aTrue ∧\n" ++ "    T7ParityTest.aStr (T7ParityTest.make_rawpt (.int 1) (.int 2)) = .str \"#(__struct_rawpt 1 2)\" := by simp <;> model_decide\n" ++ "#print axioms st_t7_eval\n" ++ "#print axioms st_t7_raw_eq\n"),
                        NoSorrySrc = (not al_truthy(xal_str_contains_p(Full, "sorry"))),
                        NoEffIo = (not al_truthy(xal_str_contains_p(LeanCode, "def eff_io_e"))),
                        NoSpawn = (not al_truthy(xal_str_contains_p(LeanCode, "def spawn_job"))),
                        Nr = begin
                            write_file(P, Full),
                            xal_st_prep_neg_batches(xal_st_t7_kernel_negs(), TmpDir, "T7Neg", 0, nil, nil)
                        end,
                        al_vec([
                            run,
                            al_cons(["t7_parity", P], al_car(Nr)),
                            al_vec([P, Dcnt, RejCnt, NoSorrySrc, NoEffIo, NoSpawn, al_cdr(Nr)])
                        ])
                end
            end
        end
    end.

%% Checks live Lean 4.36.0 kernel results for the T7 suite (positive proof + all kernel negatives refuted, 0 sorry, 0 warnings).
% !caps: (!io !exec)
xal_st_finish_t7_types(LeanBin, TmpDir, Prep, ResMap, UsePre) ->
    Tag = al_at(Prep, 0),
    case (Tag =:= skip) of
        true -> xal_st_skip("t7-types-parity-lean4");
        false -> case (Tag =:= done) of
            true -> xal_st_report("t7-types-parity-lean4", al_at(Prep, 1), al_at(Prep, 2));
            false -> St = al_at(Prep, 2),
            P = al_at(St, 0),
            Dcnt = al_at(St, 1),
            RejCnt = al_at(St, 2),
            NoSorrySrc = al_at(St, 3),
            NoEffIo = al_at(St, 4),
            NoSpawn = al_at(St, 5),
            Nkeys = al_at(St, 6),
            Ex = xal_st_get_lean_res(LeanBin, TmpDir, ResMap, "t7_parity", P, UsePre),
            Rc = al_nth(0, Ex),
            Out = al_nth(1, Ex),
            Err = al_nth(2, Ex),
            NoSorryAx = xal_st_no_sorry_ax_p(Out, Err),
            NoWarn = ((not al_truthy(xal_str_contains_p(Out, "warning"))) andalso
                (not al_truthy(xal_str_contains_p(Err, "warning")))),
            KernOk = xal_st_ta_negs_refuted_p(LeanBin, TmpDir, ResMap, Nkeys, UsePre),
            Pass = case (Rc =:= 0) of
                true ->
                    case al_truthy(NoSorrySrc) of
                        true ->
                            case al_truthy(NoSorryAx) of
                                true ->
                                    case al_truthy(NoWarn) of
                                        true ->
                                            case al_truthy(NoEffIo) of
                                                true ->
                                                    case al_truthy(NoSpawn) of true -> KernOk; false -> nil end;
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
                "t7-types-parity-lean4",
                Pass,
                case al_truthy(Pass) of
                    true -> ("exit=0 sorry=0 warnings=0 defuns=" ++ al_str(Dcnt) ++ " rejected=" ++ al_str(RejCnt) ++ " kernel_refuted=" ++ al_str(xal_proper_list_len(xal_st_t7_kernel_negs())));
                    false ->
                        ("rc=" ++ al_str(Rc) ++ " warn_ok=" ++ case al_truthy(NoWarn) of
                    true -> "t";
                    false -> "nil"
                end ++ " no_eff_io=" ++ case al_truthy(NoEffIo) of
                    true -> "t";
                    false -> "nil"
                end ++ " no_spawn=" ++ case al_truthy(NoSpawn) of
                    true -> "t";
                    false -> "nil"
                end ++ " kernel_refuted=" ++ case al_truthy(KernOk) of
                    true -> "t";
                    false -> "nil"
                end ++ " err=" ++ Err ++ " out=" ++ Out)
                end
            )
        end
    end.

%% Positive Alien source for the Round-6 Lean 4 regression suite: typed `case` (int/str/multi-key/empty-key/default),
%% multi-expression `let*` in `ensures`, `cond` bool fallthrough, `Node` ADT variant name, and nested multi-field `(or ...)`.
xal_st_r6_pos_src() ->
    ("(data (TreeR6 a) (LeafR6 (v a)) (Node (l (TreeR6 a)) (r (TreeR6 a))))\n" ++ "(def tree-leaf-r6 ((t0 (TreeR6 i64))) -> i64\n" ++ "  (ensures (or (= result 0) (= result 1)))\n" ++ "  (match t0 ((LeafR6 _) 1) ((Node _ _) 0)))\n" ++ "(def case-int-r6 ((n i64)) -> i64\n" ++ "  (ensures (and (>= result 0) (<= result 3)))\n" ++ "  (case n (0 0) ((1 2) 1) (() 99) (3 2) (else 3)))\n" ++ "(def case-str-r6 ((s str)) -> i64\n" ++ "  (ensures (and (>= result 0) (<= result 2)))\n" ++ "  (case s (\"a\" 0) ((\"b\" \"c\") 1) (else 2)))\n" ++ "(def cond-bool-r6 ((x i64)) -> bool\n" ++ "  (ensures (or (equal result t) (equal result nil)))\n" ++ "  (cond ((> x 0) t)))\n" ++ "(def letstar-multi-r6 ((x i64)) -> i64\n" ++ "  (requires (and (>= x 0) (<= x 100)))\n" ++ "  (ensures (let* ((a (+ x 1))) a (= result a)))\n" ++ "  (+ x 1))\n" ++ "(data ColR6 (RedR6) (GreenR6) (BlueR6))\n" ++ "(data WrapR6 (WrR6 (c ColR6) (n i64)))\n" ++ "(def wrap-or-r6 ((w WrapR6)) -> i64\n" ++ "  (ensures (and (>= result 0) (<= result 2)))\n" ++ "  (match w\n" ++ "    ((WrR6 (or RedR6 GreenR6) n) :when (> n 0) 2)\n" ++ "    ((WrR6 (or RedR6 GreenR6) _) 1)\n" ++ "    ((WrR6 BlueR6 _) 0)))\n").

%% Extraction-time negative cases for Round-6 soundness & exhaustiveness checks.
xal_st_r6_extract_negs() ->
    [
        "(data ColE (RedE) (BlueE)) (data (QuadE a) (MkQE (c a) (d ColE) (u i64) (v i64))) (def evil ((q (QuadE ColE))) -> i64 (ensures (= result 1)) (match q ((MkQE c _ _ _) (match (MkQE c (RedE) 1 0) ((or (MkQE RedE RedE x _) (MkQE BlueE RedE x _) (MkQE _ _ _ x)) x)))))",
        "(data ColE (RedE) (BlueE)) (data (TrioE a) (MkTE (c a) (u i64) (v i64))) (def evil2 ((tr (TrioE ColE))) -> i64 (ensures (= result 1)) (match tr ((MkTE c _ _) (match (MkTE c 1 0) ((or (MkTE RedE x _) (MkTE BlueE x _) (MkTE _ _ x)) x)))))",
        "(data ColE (RedE) (BlueE)) (data (BoxE a) (MkBE (c a))) (def evil3 ((b (BoxE ColE))) -> i64 (ensures (= result 1)) (match b ((or (MkBE RedE) (MkBE BlueE) _) 1)))",
        "(data ColE (RedE) (BlueE)) (data (BoxE a) (MkBE (c a))) (def evil4 ((b (BoxE ColE))) -> i64 (ensures (= result 1)) (match b ((MkBE (or RedE BlueE _)) 1)))",
        "(data ColR6 (RedR6) (GreenR6) (BlueR6)) (data WrapR6 (WrR6 (c ColR6) (n i64))) (def bad-wrap ((w WrapR6)) -> i64 (match w ((WrR6 (or RedR6 GreenR6) _) 1)))"
    ].

%% Prepares the Round-6 Lean 4 soundness & regression suite (positive Lean file + extraction-time negatives).
% !caps: !fs
xal_st_prep_r6(LeanBin, TmpDir, UsePre) ->
    case (LeanBin =:= nil orelse LeanBin =:= []) of
        true -> al_vec([skip]);
        false ->
            ExRej = xal_st_all_rejected_p(xal_st_r6_extract_negs()),
            Pres = xal_parse_lisp(xal_st_r6_pos_src()),
            case al_null(al_car(Pres)) of
                true -> al_vec([done, nil, al_cdr(Pres)]);
                false ->
                    {values, Ok, LeanCode, Dcnt, _Lcnt} = xal_translate_program_opts(al_cdr(Pres), "R6AuditTest", UsePre),
                    case (Ok =:= nil orelse Ok =:= []) of
                        true -> al_vec([done, nil, ("R6 positive suite failed to extract: " ++ LeanCode)]);
                        false ->
                            Ppath = (TmpDir ++ "/r6_audit.lean"),
                            HasSpecs = case al_truthy(xal_str_contains_p(LeanCode, "theorem tree_leaf_r6_spec")) of
                                true ->
                                    case al_truthy(xal_str_contains_p(LeanCode, "theorem case_int_r6_spec")) of
                                        true ->
                                            case al_truthy(xal_str_contains_p(LeanCode, "theorem case_str_r6_spec")) of
                                                true ->
                                                    case al_truthy(xal_str_contains_p(LeanCode, "theorem cond_bool_r6_spec")) of
                                                        true ->
                                                            case al_truthy(xal_str_contains_p(LeanCode, "theorem letstar_multi_r6_spec")) of
                                                                true ->
                                                                    xal_str_contains_p(LeanCode, "theorem wrap_or_r6_spec");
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
                            NoSorrySrc = (not al_truthy(xal_str_contains_p(LeanCode, "sorry"))),
                            write_file(Ppath, LeanCode),
                            al_vec([run, [["r6_audit", Ppath]], al_vec([Ppath, Dcnt, NoSorrySrc, HasSpecs, ExRej])])
                    end
            end
    end.

%% Checks the Round-6 Lean 4 suite: all positive theorems proved with 0 sorry and every extraction negative refused.
% !caps: (!io !exec)
xal_st_finish_r6(LeanBin, TmpDir, Prep, ResMap, UsePre) ->
    Tag = al_at(Prep, 0),
    case (Tag =:= skip) of
        true -> xal_st_skip("r6-soundness-and-regressions-lean4");
        false -> case (Tag =:= done) of
            true -> xal_st_report("r6-soundness-and-regressions-lean4", al_at(Prep, 1), al_at(Prep, 2));
            false -> St = al_at(Prep, 2),
            Ppath = al_at(St, 0),
            Dcnt = al_at(St, 1),
            NoSorrySrc = al_at(St, 2),
            HasSpecs = al_at(St, 3),
            ExRej = al_at(St, 4),
            Rx = xal_st_get_lean_res(LeanBin, TmpDir, ResMap, "r6_audit", Ppath, UsePre),
            Rc = al_nth(0, Rx),
            Out = al_nth(1, Rx),
            Err = al_nth(2, Rx),
            NoSorryAx = xal_st_no_sorry_ax_p(Out, Err),
            Pass = case (Rc =:= 0) of
                true ->
                    case al_truthy(NoSorrySrc) of
                        true ->
                            case al_truthy(NoSorryAx) of
                                true ->
                                    case al_truthy(HasSpecs) of true -> ExRej; false -> nil end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            xal_st_report(
                "r6-soundness-and-regressions-lean4",
                Pass,
                case al_truthy(Pass) of
                    true -> ("exit=0 sorry=0 defuns=" ++ al_str(Dcnt) ++ " extract_rejected=" ++ al_str(xal_proper_list_len(xal_st_r6_extract_negs())));
                    false ->
                        ("rc=" ++ al_str(Rc) ++ " has_specs=" ++ case al_truthy(HasSpecs) of
                    true -> "t";
                    false -> "nil"
                end ++ " extract_rejected=" ++ case al_truthy(ExRej) of
                    true -> "t";
                    false -> "nil"
                end ++ " err=" ++ Err ++ " out=" ++ Out)
                end
            )
        end
    end.

%% Positive Alien source for the Wave-8 soundness and codegen suite covering all 7 fixes, plus R18 decided
%% `member`/`assoc`/`case` results over data values that the data-tag opacity must keep provable.
xal_st_w8_pos_src() ->
    ("(struct RPtW8 (x i64) (y i64))\n" ++ "(def raw-q-direct (p) (match p ('#(__struct_rptw8 1 2) 'hit) (_ 'miss)))\n" ++ "(def raw-q-nested (p) (match (list p) ('(#(__struct_rptw8 1 2)) 'hit) (_ 'miss)))\n" ++ "(def raw-vl-match (p) (match p (#(__struct_rptw8 1 2) 'hit) (_ 'miss)))\n" ++ "(def veclit-match (x) (match x (#(1 2) 'hit) (_ 'miss)))\n" ++ "(def struct-wrap-ok ((p (struct RPtW8))) -> i64 (rptw8-x p))\n" ++ "(def case-mnorm-ok (x) (case x ((match y (else 1)) 'hit) (else 'miss)))\n" ++ "(def case-mnorm-body (x z) (case x ((match y (else 1)) (match z (else 'body-hit))) (else 'miss)))\n" ++ "(data W8Opt (W8None) (W8Some (v i64)))\n" ++ "(data W8Alt (W8AltNone))\n" ++ "(data W8Col (W8Red) (W8Green) (W8Blue))\n" ++ "(def w8-exhaustive-wild ((x W8Opt)) -> i64\n" ++ "  (ensures (= result 1))\n" ++ "  (match x ((W8None) 1) ((W8Some v) 1) (_ 999)))\n" ++ "(def w8-col-wild ((c W8Col)) -> i64\n" ++ "  (ensures (and (>= result 1) (<= result 3)))\n" ++ "  (match c ((W8Red) 1) ((W8Green) 2) ((W8Blue) 3) (_ 999)))\n" ++ "(def w8-dup-ctor ((x W8Opt)) -> i64\n" ++ "  (ensures (or (= result 1) (= result 3)))\n" ++ "  (match x ((W8None) 1) ((W8None) 2) ((W8Some v) 3)))\n" ++ "(def w8-guarded-fall ((x W8Opt)) -> i64\n" ++ "  (ensures (and (>= result 1) (<= result 3)))\n" ++ "  (match x ((W8None) 1) ((W8Some v) :when (> v 0) 2) (_ 3)))\n" ++ "(def w8-param-fall (x y) (match x ((W8None) 1) (_ y)))\n" ++ "(def w8-guard-param-fall (x y) (match x ((W8Some v) :when (> v 0) v) (_ y)))\n" ++ "(law true-w8-raw-quote () (raw-q-direct (make-rptw8 1 2)) 'hit)\n" ++ "(law true-w8-raw-nested () (raw-q-nested (make-rptw8 1 2)) 'hit)\n" ++ "(law true-w8-raw-veclit () (raw-vl-match (make-rptw8 1 2)) 'hit)\n" ++ "(law true-w8-veclit () (veclit-match (vec 1 2)) 'hit)\n" ++ "(law true-w8-struct-wrap () (struct-wrap-ok (make-rptw8 7 8)) 7)\n" ++ "(law true-w8-case-hit () (case-mnorm-ok '(else 1)) 'hit)\n" ++ "(law true-w8-case-miss () (case-mnorm-ok '(_ 1)) 'miss)\n" ++ "(law true-w8-case-body () (case-mnorm-body '(else 1) 42) 'body-hit)\n" ++ "(law true-w8-adt-eq-same () (equal (W8None) (W8None)) t)\n" ++ "(law true-w8-adt-eq-diff-arity () (equal (W8None) (W8Some 1)) nil)\n" ++ "(law true-w8-adt-eq-diff-tag () (equal (W8None) (W8AltNone)) nil)\n" ++ "(law true-w8-adt-eq-nonint () (equal (W8None) (vec 'not-an-int)) nil)\n" ++ "(law true-w8-adt-match-some () (match (W8Some 7) ((W8None) 0) ((W8Some v) v) (_ -1)) 7)\n" ++ "(law true-w8-adt-match-diff () (match (W8AltNone) ((W8None) 1) (_ 0)) 0)\n" ++ "(law true-w8-adt-match-sym () (match (vec 'not-an-int) ((W8None) 1) (_ 0)) 0)\n" ++ "(law true-w8-param-hit () (w8-param-fall (W8None) 9) 1)\n" ++ "(law true-w8-param-fall () (w8-param-fall (W8Some 3) 9) 9)\n" ++ "(law true-w8-guard-param-hit () (w8-guard-param-fall (W8Some 3) 9) 3)\n" ++ "(law true-w8-guard-param-fall () (w8-guard-param-fall (W8Some 0) 9) 9)\n" ++ "(law true-w8-guard-param-miss () (w8-guard-param-fall (W8None) 9) 9)\n" ++ "(def r18-case-later (x) (case x ((#(1) 5) 'hit) (else 'miss)))\n" ++ "(def r18-case-data (x) (case x ((a b) 'sym) ((#(z)) 'vz) (else 'other)))\n" ++ "(law true-r18-member-data () (member (vec 'z) (list (W8None) (vec 'z))) (list (vec 'z)))\n" ++ "(law true-r18-assoc-data () (assoc 'b (list (cons 'a (W8None)) (cons 'b (W8Some 2)))) (cons 'b (W8Some 2)))\n" ++ "(law true-r18-member-int () (member 2 (list 1 2 3)) (list 2 3))\n" ++ "(law true-r18-case-later () (r18-case-later 5) 'hit)\n" ++ "(law true-r18-case-data () (r18-case-data (W8None)) 'other)\n").

%% Extraction-time negative cases for Wave-8 fixes (non-struct `(struct T)` and `data` variant collisions) and R18
%% bare vector `case` keys (a key list at runtime, never a vector alternative).
xal_st_w8_extract_negs() ->
    [
        "(def f ((x (struct i64))) -> i64 1)",
        "(def g (x) -> (struct i64) x)",
        "(def h (x) ((lambda ((y (struct i64))) 1) x))",
        "(def h (x) (let (((y (struct str)) x)) 1))",
        "(def h ((x (? (struct i64)))) -> i64 1)",
        "(def h ((x (struct UndeclaredStruct))) -> i64 1)",
        "(type MyI i64) (def h ((x (struct MyI))) -> i64 1)",
        "(data D (foo (x i64))) (def foo (x) (+ x 1))",
        "(def foo (x) (+ x 1)) (data D (foo (x i64)))",
        "(data D (foo-bar (x i64))) (def foo_bar (x) (+ x 1))",
        "(struct Pt (x i64)) (data D (make-pt (x i64)))",
        "(data D (pt-x (x i64))) (struct Pt (x i64))",
        "(data W8Opt (W8None) (W8Some (v i64))) (def e1 ((x W8Opt)) -> i64 (match x ((W8None) 1) ((W8Some v) 2) ((NotACtor q) 3)))",
        "(data W8Opt (W8None) (W8Some (v i64))) (def e3 ((x W8Opt)) -> i64 (match x ((W8None) 1) ((W8Some v) 2) ((W8Some a b c) 3)))",
        "(def r18-bare-vec-key (x) (case x (#(7 8) 'hit) (else 'miss)))",
        "(law r18-bare-vec-key-law () (case 7 (#(7 8) 'hit) (else 'miss)) 'miss)"
    ].

%% Wave-8 bogus laws that live Lean 4.36.0 must refute (rawStruct quote, `#(...)` pat, `case` mnorm, ADT tag forgery,
%% and opaque-pattern arms that must never collapse away the arm body, guard or fallthrough free variables), plus R18
%% `case` forms differing only in keys after an opaque one, 1-key-vector vs multi-key collision, and `member`/`assoc`
%% data-tag forgeries.
xal_st_w8_kernel_negs() ->
    [
        "(struct RPt (x i64) (y i64)) (def f (p) (match p ('#(__struct_rpt 1 2) 'hit) (_ 'miss))) (law bogus-w8-1a () (f (make-rpt 1 2)) 'miss)",
        "(struct RPt (x i64) (y i64)) (def g (p) (match (list p) ('(#(__struct_rpt 1 2)) 'hit) (_ 'miss))) (law bogus-w8-1b () (g (make-rpt 1 2)) 'miss)",
        "(def h (x) (match x (#(1 2) 'hit) (_ 'miss))) (law bogus-w8-3a () (h (vec 1 2)) 'miss)",
        "(def f (x) (case x ((match y (else 1)) 'hit) (else 'miss))) (law bogus-w8-4a () (f '(else 1)) 'miss)",
        "(def f (x) (case x ((match y (else 1)) 'hit) (else 'miss))) (law bogus-w8-4b () (f '(_ 1)) 'hit)",
        "(data MyOpt (MyNone) (MySome (v i64))) (law bogus-w8-5a () (equal (MyNone) (vec 5301224)) nil)",
        "(data MyOpt (MyNone) (MySome (v i64))) (law bogus-w8-5b () (equal (MyNone) (vec 5301224)) t)",
        "(data MyOpt (MyNone) (MySome (v i64))) (law bogus-w8-5c () (equal (vec 5301224) (MyNone)) nil)",
        "(data MyOpt (MyNone) (MySome (v i64))) (law bogus-w8-5d () (equal (list (MyNone)) (list (vec 5301224))) nil)",
        "(data MyOpt (MyNone) (MySome (v i64))) (law bogus-w8-5e () (equal (MySome 1) (vec 5301224 1)) nil)",
        "(data MyOpt (MyNone) (MySome (v i64))) (law bogus-w8-5f () (match (vec 5301224) ((MyNone) 1) (_ 0)) 0)",
        "(data MyOpt (MyNone) (MySome (v i64))) (law bogus-w8-5g () (match (vec 5301224) ((MyNone) 1) (_ 0)) 1)",
        "(data MyOpt (MyNone) (MySome (v i64))) (law bogus-w8-5h () (match (vec 5301224) (MyNone 1) (_ 0)) 0)",
        "(data MyOpt (MyNone) (MySome (v i64))) (law bogus-w8-5i () (match (vec 5301224 7) ((MySome v) v) (_ 0)) 0)",
        "(data MyOpt (MyNone) (MySome (v i64))) (law bogus-w8-5j () (match (MyNone) ('#(5301224) 'hit) (_ 'miss)) 'miss)",
        "(data MyOpt (MyNone) (MySome (v i64))) (law bogus-w8-5k () (match (MyNone) (#(5301224) 'hit) (_ 'miss)) 'miss)",
        "(data MyOpt (MyNone) (MySome (v i64))) (law bogus-w8-5l () (case (MyNone) ((#(5301224)) 'hit) (else 'miss)) 'miss)",
        "(data MyOpt (MyNone) (MySome (v i64))) (def f (x) (match x ((MyNone) 1) (_ 0))) (def g (x) (match x ((MyNone) 1) (_ 7))) (law bogus-w8-5m () (f (vec 5301224)) (g (vec 5301224)))",
        "(data MyOpt (MyNone) (MySome (v i64))) (def f (x) (match x ((MySome v) v) (_ 0))) (def g (x) (match x ((MySome v) v) (_ 7))) (law bogus-w8-5n () (f (vec 5301224 3)) (g (vec 5301224 3)))",
        "(data MyOpt (MyNone) (MySome (v i64))) (def f (x) (case x ((#(5301224)) 'hit) (else 'a))) (def g (x) (case x ((#(5301224)) 'hit) (else 'b))) (law bogus-w8-5o () (f (MyNone)) (g (MyNone)))",
        "(data MyOpt (MyNone) (MySome (v i64))) (def f (x) (match x ('#(5301224) 'hit) (_ 'a))) (def g (x) (match x ('#(5301224) 'hit) (_ 'b))) (law bogus-w8-5p () (f (MyNone)) (g (MyNone)))",
        "(data MyOpt (MyNone) (MySome (v i64))) (def f (x y) (match x ((MyNone) 1) (_ y))) (law bogus-w8-6a () (f (vec 0) 10) (f (vec 0) 20))",
        "(data MyOpt (MyNone) (MySome (v i64))) (def f (x y) (match x ((MyNone) 1) (_ y))) (law bogus-w8-6b (y1 y2) (f (vec 0) y1) (f (vec 0) y2))",
        "(data MyOpt (MyNone) (MySome (v i64))) (def f (x y) (match x ((MySome v) :when (> v 0) v) (_ y))) (law bogus-w8-6c (y1 y2) (f (vec 0 5) y1) (f (vec 0 5) y2))",
        "(data MyOpt (MyNone) (MySome (v i64))) (def f (x y) (match x ('#(5301224) 'hit) (_ y))) (law bogus-w8-6d (y1 y2) (f (MyNone) y1) (f (MyNone) y2))",
        "(data MyOpt (MyNone) (MySome (v i64))) (def f (x y) (match x ((or (MyNone) (MySome 1)) :when (> y 0) 1) (_ y))) (law bogus-w8-6e (y1 y2) (f (vec 0) y1) (f (vec 0) y2))",
        "(data MyOpt (MyNone) (MySome (v i64))) (def f (x y) (match x ((MyNone) 1) (_ y))) (def g (x y) (match x ((MyNone) 7) (_ y))) (law bogus-w8-6f (y) (f (vec 0) y) (g (vec 0) y))",
        "(data MyOpt (MyNone) (MySome (v i64))) (def f (x) (case x ((#(5301225) #(5301224)) 'hit) (else 'miss))) (def g (x) (case x ((#(5301225)) 'hit) (else 'miss))) (law bogus-r18-1a () (f (MyNone)) (g (MyNone)))",
        "(data MyOpt (MyNone) (MySome (v i64))) (law bogus-r18-1b () (case (MyNone) ((#(5301225) #(5301224)) 'hit) (else 'miss)) (case (MyNone) ((#(5301225)) 'hit) (else 'miss)))",
        "(data MyOpt (MyNone) (MySome (v any))) (def f (x) (case x ((#(#(5301225 #(5301224)) #(5301224))) 'hit) (else 'miss))) (def g (x) (case x ((#(5301225 #(5301224)) #(5301224)) 'hit) (else 'miss))) (law bogus-r18-1c () (f (MySome (MyNone))) (g (MySome (MyNone))))",
        "(data MyOpt (MyNone) (MySome (v i64))) (law bogus-r18-2a () (member (vec 5301224) (list (MyNone))) nil)",
        "(data MyOpt (MyNone) (MySome (v i64))) (law bogus-r18-2b () (assoc (vec 5301224) (list (cons (MyNone) 1))) nil)",
        "(data MyOpt (MyNone) (MySome (v i64))) (law bogus-r18-2c () (member (vec 5301225 3) (list 1 (MySome 3))) nil)"
    ].

%% Prepares the Wave-8 Lean 4 soundness and codegen suite (positive file, extraction rejections, and kernel negatives).
% !caps: !fs
xal_st_prep_w8(LeanBin, TmpDir, UsePre) ->
    case (LeanBin =:= nil orelse LeanBin =:= []) of
        true -> al_vec([skip]);
        false ->
            ExRej = xal_st_all_rejected_p(xal_st_w8_extract_negs()),
            Pres = xal_parse_lisp(xal_st_w8_pos_src()),
            case al_null(al_car(Pres)) of
                true -> al_vec([done, nil, al_cdr(Pres)]);
                false ->
                    {values, Ok, LeanCode, Dcnt, _Lcnt} = xal_translate_program_opts(al_cdr(Pres), "W8AuditTest", UsePre),
                    case (Ok =:= nil orelse Ok =:= []) of
                        true -> al_vec([done, nil, ("W8 positive suite failed to extract: " ++ LeanCode)]);
                        false ->
                            Ppath = (TmpDir ++ "/w8_audit.lean"),
                            HasSpecs = case al_truthy(xal_str_contains_p(LeanCode, "theorem w8_exhaustive_wild_spec")) of
                                true ->
                                    case al_truthy(xal_str_contains_p(LeanCode, "theorem w8_col_wild_spec")) of
                                        true ->
                                            case al_truthy(xal_str_contains_p(LeanCode, "theorem w8_dup_ctor_spec")) of
                                                true ->
                                                    case al_truthy(xal_str_contains_p(LeanCode, "theorem w8_guarded_fall_spec")) of
                                                        true ->
                                                            case al_truthy(xal_str_contains_p(LeanCode, "theorem law_true_w8_raw_quote")) of
                                                                true ->
                                                                    case al_truthy(xal_str_contains_p(LeanCode, "theorem law_true_w8_veclit")) of
                                                                        true ->
                                                                            case al_truthy(xal_str_contains_p(LeanCode, "theorem law_true_w8_case_hit")) of
                                                                                true ->
                                                                                    case al_truthy(xal_str_contains_p(LeanCode, "theorem law_true_w8_param_fall")) of
                                                                                        true ->
                                                                                            case al_truthy(xal_str_contains_p(LeanCode, "theorem law_true_w8_guard_param_fall")) of
                                                                                                true ->
                                                                                                    case al_truthy(xal_str_contains_p(LeanCode, "theorem law_true_r18_member_data")) of
                                                                                                        true ->
                                                                                                            case al_truthy(xal_str_contains_p(LeanCode, "theorem law_true_r18_assoc_data")) of
                                                                                                                true ->
                                                                                                                    xal_str_contains_p(LeanCode, "theorem law_true_r18_case_later");
                                                                                                                false -> nil
                                                                                                            end;
                                                                                                        false -> nil
                                                                                                    end;
                                                                                                false -> nil
                                                                                            end;
                                                                                        false -> nil
                                                                                    end;
                                                                                false -> nil
                                                                            end;
                                                                        false -> nil
                                                                    end;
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
                            NoSorrySrc = (not al_truthy(xal_str_contains_p(LeanCode, "sorry"))),
                            Nr = begin
                                write_file(Ppath, LeanCode),
                                xal_st_prep_neg_batches(xal_st_w8_kernel_negs(), TmpDir, "W8Neg", 0, nil, nil)
                            end,
                            al_vec([
                                run,
                                al_cons(["w8_audit", Ppath], al_car(Nr)),
                                al_vec([Ppath, Dcnt, NoSorrySrc, HasSpecs, ExRej, al_cdr(Nr)])
                            ])
                    end
            end
    end.

%% Checks live Lean 4.36.0 kernel results for the Wave-8 suite (0 sorry, 0 warnings, all negatives rejected/refuted).
% !caps: (!io !exec)
xal_st_finish_w8(LeanBin, TmpDir, Prep, ResMap, UsePre) ->
    Tag = al_at(Prep, 0),
    case (Tag =:= skip) of
        true -> xal_st_skip("w8-soundness-and-codegen-lean4");
        false -> case (Tag =:= done) of
            true -> xal_st_report("w8-soundness-and-codegen-lean4", al_at(Prep, 1), al_at(Prep, 2));
            false -> St = al_at(Prep, 2),
            Ppath = al_at(St, 0),
            Dcnt = al_at(St, 1),
            NoSorrySrc = al_at(St, 2),
            HasSpecs = al_at(St, 3),
            ExRej = al_at(St, 4),
            Nkeys = al_at(St, 5),
            Rx = xal_st_get_lean_res(LeanBin, TmpDir, ResMap, "w8_audit", Ppath, UsePre),
            Rc = al_nth(0, Rx),
            Out = al_nth(1, Rx),
            Err = al_nth(2, Rx),
            NoSorryAx = xal_st_no_sorry_ax_p(Out, Err),
            NoWarn = xal_st_no_warn_p(Out, Err),
            KernOk = xal_st_ta_negs_refuted_p(LeanBin, TmpDir, ResMap, Nkeys, UsePre),
            Pass = case (Rc =:= 0) of
                true ->
                    case al_truthy(NoSorrySrc) of
                        true ->
                            case al_truthy(NoSorryAx) of
                                true ->
                                    case al_truthy(NoWarn) of
                                        true ->
                                            case al_truthy(HasSpecs) of
                                                true ->
                                                    case al_truthy(ExRej) of true -> KernOk; false -> nil end;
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
                "w8-soundness-and-codegen-lean4",
                Pass,
                case al_truthy(Pass) of
                    true -> ("exit=0 sorry=0 warnings=0 defuns=" ++ al_str(Dcnt) ++ " extract_rejected=" ++ al_str(xal_proper_list_len(xal_st_w8_extract_negs())) ++ " kernel_refuted=" ++ al_str(xal_proper_list_len(xal_st_w8_kernel_negs())));
                    false ->
                        ("rc=" ++ al_str(Rc) ++ " warn_ok=" ++ case al_truthy(NoWarn) of
                    true -> "t";
                    false -> "nil"
                end ++ " has_specs=" ++ case al_truthy(HasSpecs) of
                    true -> "t";
                    false -> "nil"
                end ++ " extract_rejected=" ++ case al_truthy(ExRej) of
                    true -> "t";
                    false -> "nil"
                end ++ " kernel_refuted=" ++ case al_truthy(KernOk) of
                    true -> "t";
                    false -> "nil"
                end ++ " err=" ++ Err ++ " out=" ++ Out)
                end
            )
        end
    end.

%% Positive Wave-T9A `(pid M)`, `(or T1 T2 ...)`, and effectful `&rest (xs (list T))` parity source for live Lean 4.36.0.
xal_st_t9a_pos_src() ->
    ("(type Score9 i64)\n" ++ "(type Atom9 (or Score9 str))\n" ++ "(type OptAtom9 (or Score9 nil))\n" ++ "(type OptAtomRev9 (or nil Score9))\n" ++ "(type PidInt9 (pid Score9))\n" ++ "(type PidMsg9 (pid (or Score9 str)))\n" ++ "(type StrList9 (list str))\n" ++ "(module T9AMod\n" ++ "  (export MUnion MPid m-union-tag m-log-rest)\n" ++ "  (type MUnion (or i64 str))\n" ++ "  (type MPid (pid MUnion))\n" ++ "  (def m-union-tag ((x MUnion)) -> i64 (if (numberp x) (+ x 1) (string-length x)))\n" ++ "  (def m-log-rest (tag &rest (xs (list MUnion))) -> i64 !io (print xs) 0))\n" ++ "(import T9AMod :as t9m)\n" ++ "(struct RawPt9 (x i64) (y i64))\n" ++ "(struct UBox9 (v (or i64 str)) (target (pid i64)))\n" ++ "(data Tag9 (TagA9 (n i64)) (TagB9 (u (or i64 str))) (TagP9 (p (pid str))))\n" ++ "(def u-tag ((x (or i64 str))) -> i64\n" ++ "  (if (numberp x) (+ x 10) (if (equal x \"abc\") 3 99)))\n" ++ "(def u-flat-left ((x (or (or i64 str) sym))) -> i64\n" ++ "  (cond ((numberp x) 1) ((stringp x) 2) (t 3)))\n" ++ "(def u-flat-right ((x (or i64 (or str sym)))) -> i64\n" ++ "  (cond ((numberp x) 1) ((stringp x) 2) (t 3)))\n" ++ "(def u-flat-alias ((x (or Atom9 sym))) -> i64\n" ++ "  (cond ((numberp x) 1) ((stringp x) 2) (t 3)))\n" ++ "(def u-opt-collapse ((x (or i64 nil)) (y (or nil i64))) -> i64\n" ++ "  (+ (if (null x) 0 x) (if (null y) 0 y)))\n" ++ "(def u-opt-alias ((x OptAtom9) (y OptAtomRev9)) -> (or i64 nil)\n" ++ "  (if (null x) y x))\n" ++ "(def u-opt-three ((x (or i64 str nil))) -> (or i64 str)\n" ++ "  (cond ((null x) 0) ((numberp x) x) (t (cat \"s:\" x))))\n" ++ "(def u-ret ((flag i64)) -> (or i64 str)\n" ++ "  (if (> flag 0) 42 \"ok\"))\n" ++ "(def u-ret-list ((flag i64)) -> (list (or i64 str))\n" ++ "  (if (> flag 0) (list 1 \"a\") nil))\n" ++ "(def u-with-pid ((x (or i64 (pid str)))) -> i64\n" ++ "  (if (numberp x) (+ x 1) 99))\n" ++ "(def u-pid-first ((x (or (pid str) i64))) -> i64\n" ++ "  (if (numberp x) (+ x 2) 99))\n" ++ "(def u-with-bool ((x (or i64 bool))) -> i64\n" ++ "  (cond ((null x) 0) ((numberp x) x) (t 1)))\n" ++ "(def u-with-raw ((v (or RawPt9 str))) -> (or i64 str)\n" ++ "  (if (stringp v) v (rawpt9-x v)))\n" ++ "(def u-with-adt ((v (or Tag9 i64))) -> i64\n" ++ "  (if (numberp v) v (match v ((TagA9 n) n) ((TagB9 _) 2) ((TagP9 _) 3) (_ 0))))\n" ++ "(def pid-opt ((p (? (pid i64)))) -> i64\n" ++ "  (if (null p) 0 1))\n" ++ "(def pid-or-nil ((p (or (pid i64) nil))) -> i64\n" ++ "  (if (null p) 7 1))\n" ++ "(def pid-id ((p PidInt9)) -> (pid i64) p)\n" ++ "(def pid-msg-id ((p PidMsg9)) -> (pid (or i64 str)) p)\n" ++ "(def u-let-bind ((x (or i64 str))) -> (or i64 str)\n" ++ "  (let (((a (or i64 str)) x))\n" ++ "    (bind ((b (or i64 str))) (values a)\n" ++ "      (if (numberp b) b (cat \"b:\" b)))))\n" ++ "(def u-lam-apply ((x (or i64 str))) -> i64\n" ++ "  ((lambda ((v (or i64 str))) -> i64 (if (numberp v) (+ v 5) 8)) x))\n" ++ "(def u-lam-val () (lambda ((v (or i64 str)) (p (pid i64))) -> (or i64 str) v))\n" ++ "(def (u-generic a) ((x (or a i64))) -> i64 (if (numberp x) x 0))\n" ++ "(def (pid-or-eff !e) ((p (pid (or i64 (fn (i64) i64 !e))))) -> (pid (or i64 (fn (i64) i64 !e))) p)\n" ++ "(def (list-or-eff !e) ((xs (list (or i64 (fn (i64) i64 !e))))) -> (list (or i64 (fn (i64) i64 !e))) xs)\n" ++ "(def u-mod-call ((x (or i64 str))) -> i64 (t9m/m-union-tag x))\n" ++ "(def ok-p9 ((x i64)) -> bool t)\n" ++ "(def list-or-ref1 ((xs list) (n i64)) -> (list (or (ok-p9 n) (= n 0))) xs)\n" ++ "(def list-or-ref2 ((xs list) (n i64)) -> (list (or (ok-p9 n) (ok-p9 1))) xs)\n" ++ "(def list-or-ref3 ((xs list)) -> (list (or t)) xs)\n" ++ "(def pidp-check ((x (or (pid i64) i64))) -> i64 (if (pidp x) 1 0))\n" ++ "(def u-dedup-same ((x (or i64 i64))) -> i64 (ensures (= result x)) x)\n" ++ "(def u-dedup-syn ((x (or i64 fixnum))) -> i64 (ensures (= result (+ x 1))) (+ x 1))\n" ++ "(def u-dedup-opt ((x (or (? i64) i64))) -> (? i64) x)\n" ++ "(def eff-rest-typed (a &rest (xs (list i64))) -> i64 !io (print xs) a)\n" ++ "(def eff-rest-union (&rest (xs (list (or i64 str)))) -> i64 !io (print xs) 0)\n" ++ "(def eff-rest-bare-list (&rest (xs list)) -> i64 !io (print xs) 0)\n" ++ "(def eff-rest-alias (&rest (xs StrList9)) -> i64 !io (print xs) 0)\n" ++ "(def eff-rest-untyped (a &rest xs) !io (print xs) a)\n" ++ "(law law-t9a-u-int () (u-tag 5) 15)\n" ++ "(law law-t9a-u-str () (u-tag \"abc\") 3)\n" ++ "(law law-t9a-flat-l () (u-flat-left 'k) 3)\n" ++ "(law law-t9a-flat-r () (u-flat-right \"hi\") 2)\n" ++ "(law law-t9a-flat-a () (u-flat-alias 9) 1)\n" ++ "(law law-t9a-opt-c () (u-opt-collapse nil 8) 8)\n" ++ "(law law-t9a-opt-a () (u-opt-alias nil 4) 4)\n" ++ "(law law-t9a-opt3-nil () (u-opt-three nil) 0)\n" ++ "(law law-t9a-opt3-int () (u-opt-three 6) 6)\n" ++ "(law law-t9a-opt3-str () (u-opt-three \"abcd\") \"s:abcd\")\n" ++ "(law law-t9a-ret-i () (u-ret 1) 42)\n" ++ "(law law-t9a-ret-s () (u-ret 0) \"ok\")\n" ++ "(law law-t9a-ret-list () (u-ret-list 1) (list 1 \"a\"))\n" ++ "(law law-t9a-u-pid () (u-with-pid 7) 8)\n" ++ "(law law-t9a-u-pid-first () (u-pid-first 7) 9)\n" ++ "(law law-t9a-u-bool-t () (u-with-bool t) 1)\n" ++ "(law law-t9a-u-bool-nil () (u-with-bool nil) 0)\n" ++ "(law law-t9a-u-bool-int () (u-with-bool 12) 12)\n" ++ "(law law-t9a-u-raw () (u-with-raw (make-rawpt9 11 22)) 11)\n" ++ "(law law-t9a-u-raw-str () (u-with-raw \"xy\") \"xy\")\n" ++ "(law law-t9a-u-adt-a () (u-with-adt (TagA9 13)) 13)\n" ++ "(law law-t9a-u-adt-b () (u-with-adt (TagB9 \"ok\")) 2)\n" ++ "(law law-t9a-pid-opt-nil () (pid-opt nil) 0)\n" ++ "(law law-t9a-pid-ornil () (pid-or-nil nil) 7)\n" ++ "(law law-t9a-let-bind () (u-let-bind \"hello\") \"b:hello\")\n" ++ "(law law-t9a-lam-int () (u-lam-apply 4) 9)\n" ++ "(law law-t9a-lam-str () (u-lam-apply \"ok\") 8)\n" ++ "(law law-t9a-mod () (u-mod-call 20) 21)\n" ++ "(law law-t9a-pidp-refl (x) (pidp x) (pidp x))\n" ++ "(law law-t9a-pidp-same () (if (pidp 5) 7 7) 7)\n" ++ "(law law-t9a-dedup-opt () (u-dedup-opt nil) nil)\n" ++ "(law law-t9a-dedup-opt-i () (u-dedup-opt 9) 9)\n").

%% Extraction-time rejections for Wave-T9A: invalid `(pid M)` / `(or ...)` arity or `!unique`, contracts, and fail-closed `&rest`.
xal_st_t9a_extract_negs() ->
    [
        "(def bad-p1 ((p (pid))) -> i64 0)",
        "(def bad-p2 ((p (pid i64 str))) -> i64 0)",
        "(def bad-p3 ((p (pid !vec))) -> i64 0)",
        "(def bad-p4 ((p (pid (!vec i64)))) -> i64 0)",
        "(type UV (!vec i64)) (def bad-p5 ((p (pid UV))) -> i64 0)",
        "(def bad-p6 ((p (pid nil))) -> i64 0)",
        "(def bad-p7 ((p (pid t))) -> i64 0)",
        "(def bad-p8 ((p (pid _))) -> i64 0)",
        "(def bad-p9 ((p (!pid i64))) -> i64 0)",
        "(def bad-p10 ((p (pid UnknownT))) -> i64 0)",
        "(def bad-p11 ((p (pid (future i64)))) -> i64 0)",
        "(def bad-p12 ((p (pid (fn (i64) i64 !io)))) -> i64 0)",
        "(type BadPA1 (pid))",
        "(type BadPA2 (pid i64 str))",
        "(type BadPA3 (pid !vec))",
        "(struct BadPS (p (pid !vec)))",
        "(data BadPD (MkBP (p (pid i64 str))))",
        "(def bad-pl () (lambda ((p (pid !vec))) 0))",
        "(def bad-plet (x) (let (((p (pid !vec)) x)) 0))",
        "(def bad-o1 ((x (or))) -> i64 0)",
        "(def bad-o2 ((x (or i64))) -> i64 0)",
        "(def bad-o3 ((x or)) -> i64 0)",
        "(struct BadOS (x or))",
        "(type or i64)",
        "(struct or (x i64))",
        "(data or (MkOr))",
        "(type BadOA1 (or))",
        "(type BadOA2 (or i64))",
        "(type BadOA3 (or nil nil))",
        "(def bad-o4 ((x (or nil nil))) -> i64 0)",
        "(def bad-o5 ((x (or i64 !vec))) -> i64 0)",
        "(def bad-o6 ((x (or !vec nil))) -> i64 0)",
        "(def bad-o7 ((x (or i64 (!vec i64)))) -> i64 0)",
        "(type UV (!vec i64)) (def bad-o8 ((x (or i64 UV))) -> i64 0)",
        "(type UV (!vec i64)) (def bad-o9 ((x (or UV nil))) -> i64 0)",
        "(def bad-o10 ((x (or i64 t))) -> i64 0)",
        "(def bad-o11 ((x (or i64 _))) -> i64 0)",
        "(def bad-o12 ((x (or t nil))) -> i64 0)",
        "(def bad-o13 ((x (!or i64 str))) -> i64 0)",
        "(def bad-o14 ((x (or i64 UnknownT))) -> i64 0)",
        "(def bad-o15 ((x (or (future i64) i64))) -> i64 0)",
        "(def bad-o16 ((x (or (fn (i64) i64 !io) i64))) -> i64 0)",
        "(def bad-o17 () (lambda ((x (or i64 (fn (i64) i64)))) x))",
        "(def bad-o18 (x) (let (((v (or i64 !vec)) x)) 0))",
        "(def bad-c1 ((x (or i64 str))) -> i64 (ensures (>= result 0)) 0)",
        "(def bad-c2 ((p (pid i64))) -> i64 (ensures (>= result 0)) 0)",
        "(def bad-c3 ((x i64)) -> ((or i64 str) (not (null result))) x)",
        "(def bad-c4 ((p (pid i64))) -> ((pid i64) (not (null result))) p)",
        "(struct UBoxC (v (or i64 str))) (struct PBoxC (n i64) (target (pid i64))) (def bad-c5 ((b UBoxC)) -> i64 (ensures (= result 42)) (pboxc-n (make-pboxc 42 (uboxc-v b))))",
        "(struct UBoxC (v (or i64 str))) (struct PBoxC (n i64) (target (pid i64))) (def bad-c6 ((b UBoxC) (p PBoxC)) -> i64 (ensures (= result (pboxc-n p))) (pboxc-n (pboxc-with-target p (uboxc-v b))))",
        "(struct UBoxC (v (or i64 str))) (struct UBoxC2 (w (or str sym))) (def bad-c7 ((b UBoxC)) -> UBoxC2 (ensures (= 1 1)) (make-uboxc2 (uboxc-v b)))",
        "(data BoxAC (MkAC (v (or i64 str)))) (data BoxPC (MkPC (target (pid i64)))) (def bad-c8 ((a BoxAC)) -> BoxPC (ensures (= 1 1)) (match a ((MkAC v) (MkPC v))))",
        "(def bad-io-or1 ((p (pid i64))) -> (pid (or (!vec i64) str)) !io p)",
        "(def bad-io-or2 () -> (list (or i64)) !io nil)",
        "(def bad-io-or3 () -> (pid (or nil nil)) !io nil)",
        "(def bad-io-or4 ((x i64)) -> (list (or (!vec i64) str)) !io nil)",
        "(module BadModOr (export f) (def f ((p (pid i64))) -> (pid (or (!vec i64) str)) !io p))",
        "(def bad-io-or5 () -> (list (or (or (!vec i64) str) i64)) !io nil)",
        "(def bad-r-pure1 (a &rest (xs (list i64))) -> i64 a)",
        "(def bad-r-pure2 (&rest (xs (list str))) -> i64 0)",
        "(def bad-r-pure3 (&rest (xs list)) -> i64 0)",
        "(def bad-r-pure4 (a &rest xs) a)",
        "(type Ints9 (list i64)) (def bad-r-pure5 (&rest (xs Ints9)) -> i64 0)",
        "(def bad-r-lam1 () (lambda (a &rest (xs (list i64))) a))",
        "(def bad-r-lam2 () ((lambda (a &rest (xs (list i64))) a) 1))",
        "(def bad-r-lam3 () (lambda (&rest xs) xs))",
        "(def bad-r-syn1 (&rest) -> i64 !io 0)",
        "(def bad-r-syn2 (&rest xs ys) -> i64 !io 0)",
        "(def bad-r-syn3 (&rest (xs i64)) -> i64 !io 0)",
        "(def bad-r-syn4 (&rest (xs (vec i64))) -> i64 !io 0)",
        "(def bad-r-syn5 (&rest (xs (!vec i64))) -> i64 !io 0)",
        "(def bad-r-syn6 (&rest (xs (list !vec))) -> i64 !io 0)",
        "(type UV (!vec i64)) (def bad-r-syn7 (&rest (xs (list UV))) -> i64 !io 0)",
        "(def bad-r-syn8 (&rest (xs (list UnknownT))) -> i64 !io 0)",
        "(def bad-r-syn9 (x &rest (x (list i64))) -> i64 !io 0)",
        "(def bad-r-syn10 (x &rest (X (list i64))) -> i64 !io 0)",
        "(def bad-r-syn11 (&rest &rest) -> i64 !io 0)",
        "(def bad-r-syn12 (&rest nil) -> i64 !io 0)",
        "(def bad-r-syn13 (&rest (xs nil)) -> i64 !io 0)",
        "(struct BadRS1 (&rest xs))",
        "(struct BadRS2 (&rest (xs (list i64))))",
        "(data BadRD1 (MkRD1 &rest (xs (list i64))))",
        "(def bad-r-let () (let ((&rest 1)) 0))",
        "(def bad-r-bind () (bind (&rest) (values 1) 0))",
        "(def eff-r (&rest (xs (list i64))) -> i64 !io 0) (def bad-r-call () (eff-r 1))",
        "(def bad-pidp0 () (pidp))",
        "(def bad-pidp2 (a b) (pidp a b))",
        "(def bad-v1 ((x (or i64 (values i64 str)))) -> i64 0)",
        "(def bad-v2 ((p (pid (values i64 str)))) -> i64 0)",
        "(def bad-v3 ((xs (list (values i64 str)))) -> i64 0)",
        "(def bad-v4 ((x (? (values i64 str)))) -> i64 0)",
        "(def bad-v5 () (lambda ((p (pid (fn (i64) i64)))) p))",
        "(def bad-v6 () (lambda ((p (pid (values i64 str)))) p))",
        "(module BadModV (export f) (def f ((x (or i64 (values i64 str)))) -> i64 0))",
        "(def bad-dup-u1 ((x (or !vec !vec))) -> i64 0)",
        "(def bad-dup-u2 ((x (or (!vec i64) (!vec i64)))) -> i64 0)",
        "(type UV (!vec i64)) (def bad-dup-u3 ((x (or UV UV))) -> i64 0)",
        "(def bad-dup-u4 ((x (or t t))) -> i64 0)",
        "(def bad-dup-u5 ((x (or _ _))) -> i64 0)"
    ].

%% Wave-T9A bogus laws that MUST extract cleanly and be REFUTED by the live Lean 4.36.0 kernel (`kernel_refuted`).
xal_st_t9a_kernel_negs() ->
    [
        "(def f ((x (or i64 str))) -> i64 0) (law bogus-u-sym () (f 'bad) 0)",
        "(def f ((x (or i64 str))) -> i64 0) (law bogus-u-nil () (f nil) 0)",
        "(def f ((x (or i64 str))) -> i64 0) (law bogus-u-ovf () (f 1152921504606846976) 0)",
        "(def f ((x (or i64 str))) -> i64 0) (law bogus-u-forall (x) (f x) 0)",
        "(def f ((x (or i64 str))) -> i64 0) (law bogus-u-distinct () (f 'a) (f 'b))",
        "(def f (x) -> (or i64 str) x) (law bogus-u-ret () (f 'bad) 'bad)",
        "(def f (x) -> (or i64 str) x) (law bogus-u-ret-ovf () (f 1152921504606846976) 1152921504606846976)",
        "(def f ((x (or i64 nil))) -> i64 0) (law bogus-u-opt-str () (f \"bad\") 0)",
        "(def f ((x (or nil i64))) -> i64 0) (law bogus-u-opt-ovf () (f 1152921504606846976) 0)",
        "(def f ((x (or i64 str nil))) -> i64 0) (law bogus-u-opt3-sym () (f 'bad) 0)",
        "(struct UBox (v (or i64 str))) (law bogus-u-struct () (ubox-p (make-ubox 'bad)) t)",
        "(struct UBox (v (or i64 str))) (law bogus-u-upd () (ubox-v (ubox-with-v (make-ubox 1) 'bad)) 'bad)",
        "(data UData (MkU (v (or i64 str)))) (law bogus-u-data () (match (MkU 'bad) ((MkU _) 1) (_ 0)) 1)",
        "(law bogus-u-lam () ((lambda ((x (or i64 str))) 0) 'bad) 0)",
        "(law bogus-u-lam-ret () ((lambda (x) -> (or i64 str) x) 'bad) 'bad)",
        "(struct RawP (x i64) (y i64)) (def f ((v (or RawP str))) -> i64 0) (law bogus-u-raw-forge () (f (vec '__struct_rawp 1 2)) 0)",
        "(def f ((x (or i64 bool))) -> i64 0) (law bogus-u-bool-str () (f \"bad\") 0)",
        "(def f ((p (pid i64))) -> i64 0) (law bogus-pid-int () (f 42) 0)",
        "(def f ((p (pid i64))) -> i64 0) (law bogus-pid-nil () (f nil) 0)",
        "(def f ((p (pid i64))) -> i64 0) (law bogus-pid-forall (p) (f p) 0)",
        "(def f ((p (pid i64))) -> (pid i64) p) (law bogus-pid-id (p) (f p) p)",
        "(def f ((p (pid i64))) -> i64 (if (numberp p) 1 0)) (law bogus-pid-not-num (p) (f p) 0)",
        "(def f ((p (pid i64))) -> i64 (if (vecp p) 1 0)) (law bogus-pid-not-vec (p) (f p) 0)",
        "(def f ((p (? (pid i64)))) -> i64 (if (null p) 0 1)) (law bogus-opt-pid-int () (f 42) 1)",
        "(def f ((x (or i64 (pid str)))) -> i64 0) (law bogus-u-pid-str () (f \"bad\") 0)",
        "(def f ((x (or (pid str) i64))) -> i64 0) (law bogus-u-pid-first-str () (f \"bad\") 0)",
        "(def f ((x (or i64 (pid str)))) -> i64 0) (def g ((x i64)) -> i64 0) (law bogus-pid-empty (x) (f x) (g x))",
        "(law bogus-lam-pid () ((lambda ((p (pid i64))) 0) 42) 0)",
        "(struct PBox (target (pid i64))) (law bogus-struct-pid () (pbox-p (make-pbox 42)) t)",
        "(data PData (MkP (p (pid i64)))) (law bogus-data-pid () (match (MkP 42) ((MkP _) 1) (_ 0)) 1)",
        "(law bogus-pidp-int-nil () (pidp 42) nil)",
        "(law bogus-pidp-int-t () (pidp 42) t)",
        "(def f ((x (or (pid i64) i64))) -> i64 (if (pidp x) 1 0)) (law bogus-pidp-branch (x) (f x) 0)",
        "(law bogus-pidp-no-struct-leak (p) (if (pidp p) (if (numberp p) 1 0) 0) 0)"
    ].

%% Checks that no interpretation is baked into extraction: concrete callers can supply distinct models.
% local
% -spec xal_st_t9a_model_obligations() -> string().
xal_st_t9a_model_obligations() ->
    ("\nopen T9AParityTest\n" ++ "private abbrev testModel (b : Bool) : AValModel := ⟨fun _ _ => aBool b, fun _ => b, fun _ _ => b⟩\n" ++ "theorem st_pid_models : @pidp_check (testModel true) (.int 5) = .int 1 ∧\n" ++ "    @pidp_check (testModel false) (.int 5) = .int 0 := ⟨rfl, rfl⟩\n" ++ "theorem st_unknown_models : @aUnmodelled (testModel true) \"test\" .nil = aTrue ∧\n" ++ "    @aIsBoolMember (testModel false) (.str [110, 111]) = false := ⟨rfl, rfl⟩\n" ++ "#print axioms st_pid_models\n#print axioms st_unknown_models\n").

%% Prepares the Wave-T9A `(pid M)`, `(or ...)`, and `&rest` parity self-test (positive file, rejections, and kernel negatives).
% !caps: !fs
xal_st_prep_t9a_types(LeanBin, TmpDir, UsePre) ->
    Negs = xal_st_t9a_extract_negs(),
    AllRej = xal_st_all_rejected_p(Negs),
    RejCnt = xal_proper_list_len(Negs),
    Pres = xal_parse_lisp(xal_st_t9a_pos_src()),
    case (AllRej =:= nil orelse AllRej =:= []) of
        true -> al_vec([done, nil, "T9A negative extraction parity case was not rejected"]);
        false -> case al_null(al_car(Pres)) of
            true -> al_vec([done, nil, al_cdr(Pres)]);
            false -> case (LeanBin =:= nil orelse LeanBin =:= []) of
                true -> al_vec([skip]);
                false -> {values, Ok, LeanCode, Dcnt, _Lcnt} = xal_translate_program_opts(al_cdr(Pres), "T9AParityTest", UsePre),
                case (Ok =:= nil orelse Ok =:= []) of
                    true -> al_vec([done, nil, ("T9A positive suite failed to extract: " ++ LeanCode)]);
                    false ->
                        P = (TmpDir ++ "/t9a_parity.lean"),
                        HasModel = case al_truthy(xal_str_contains_p(LeanCode, "aIsUnion")) of
                            true ->
                                case al_truthy(xal_str_contains_p(LeanCode, "aGuardUnion")) of
                                    true ->
                                        case al_truthy(xal_str_contains_p(LeanCode, "aIsPid")) of
                                            true ->
                                                case al_truthy(xal_str_contains_p(LeanCode, "if aIsPid ")) of
                                                    true ->
                                                        case al_truthy(xal_str_contains_p(LeanCode, "theorem list_or_ref1_spec")) of
                                                            true ->
                                                                case al_truthy(xal_str_contains_p(LeanCode, "theorem list_or_ref2_spec")) of
                                                                    true ->
                                                                        case al_truthy(xal_str_contains_p(LeanCode, "theorem list_or_ref3_spec")) of
                                                                            true ->
                                                                                case al_truthy(xal_str_contains_p(LeanCode, "theorem u_dedup_same_spec")) of
                                                                                    true ->
                                                                                        xal_str_contains_p(LeanCode, "theorem u_dedup_syn_spec");
                                                                                    false -> nil
                                                                                end;
                                                                            false -> nil
                                                                        end;
                                                                    false -> nil
                                                                end;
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
                        NoEffRest = ((not al_truthy(xal_str_contains_p(LeanCode, "def eff_rest_typed"))) andalso
                            (not al_truthy(xal_str_contains_p(LeanCode, "def eff_rest_union"))) andalso
                            (not al_truthy(xal_str_contains_p(LeanCode, "def eff_rest_bare_list"))) andalso
                            (not al_truthy(xal_str_contains_p(LeanCode, "def eff_rest_alias"))) andalso
                            (not al_truthy(xal_str_contains_p(LeanCode, "def eff_rest_untyped"))) andalso
                            (not al_truthy(xal_str_contains_p(LeanCode, "def t9amod_m_log_rest")))),
                        NoSorrySrc = (not al_truthy(xal_str_contains_p(LeanCode, "sorry"))),
                        Prelude = xal_emit_prelude_body(),
                        NoEscapes = (not al_truthy(xal_st_any_contains_p(Prelude, ["\nopaque ", "\naxiom ", "sorry"]))),
                        Nr = begin
                            write_file(P, (LeanCode ++ xal_st_t9a_model_obligations())),
                            xal_st_prep_neg_batches(xal_st_t9a_kernel_negs(), TmpDir, "T9ANeg", 0, nil, nil)
                        end,
                        al_vec([
                            run,
                            al_cons(["t9a_parity", P], al_car(Nr)),
                            al_vec([
                                P,
                                Dcnt,
                                RejCnt,
                                case al_truthy(NoSorrySrc) of true -> NoEscapes; false -> nil end,
                                HasModel,
                                NoEffRest,
                                al_cdr(Nr)
                            ])
                        ])
                end
            end
        end
    end.

%% Checks live Lean 4.36.0 kernel results for the Wave-T9A suite (positive proofs + kernel negatives refuted, 0 sorry, 0 warnings).
% !caps: (!io !exec)
xal_st_finish_t9a_types(LeanBin, TmpDir, Prep, ResMap, UsePre) ->
    Tag = al_at(Prep, 0),
    case (Tag =:= skip) of
        true -> xal_st_skip("t9a-types-parity-lean4");
        false -> case (Tag =:= done) of
            true -> xal_st_report("t9a-types-parity-lean4", al_at(Prep, 1), al_at(Prep, 2));
            false -> St = al_at(Prep, 2),
            P = al_at(St, 0),
            Dcnt = al_at(St, 1),
            RejCnt = al_at(St, 2),
            NoSorrySrc = al_at(St, 3),
            HasModel = al_at(St, 4),
            NoEffRest = al_at(St, 5),
            Nkeys = al_at(St, 6),
            Ex = xal_st_get_lean_res(LeanBin, TmpDir, ResMap, "t9a_parity", P, UsePre),
            Rc = al_nth(0, Ex),
            Out = al_nth(1, Ex),
            Err = al_nth(2, Ex),
            NoSorryAx = xal_st_no_sorry_ax_p(Out, Err),
            NoWarn = xal_st_no_warn_p(Out, Err),
            KernOk = xal_st_ta_negs_refuted_p(LeanBin, TmpDir, ResMap, Nkeys, UsePre),
            Pass = case (Rc =:= 0) of
                true ->
                    case al_truthy(NoSorrySrc) of
                        true ->
                            case al_truthy(NoSorryAx) of
                                true ->
                                    case al_truthy(NoWarn) of
                                        true ->
                                            case al_truthy(HasModel) of
                                                true ->
                                                    case al_truthy(NoEffRest) of true -> KernOk; false -> nil end;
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
                "t9a-types-parity-lean4",
                Pass,
                case al_truthy(Pass) of
                    true -> ("exit=0 sorry=0 warnings=0 defuns=" ++ al_str(Dcnt) ++ " rejected=" ++ al_str(RejCnt) ++ " kernel_refuted=" ++ al_str(xal_proper_list_len(xal_st_t9a_kernel_negs())));
                    false ->
                        ("rc=" ++ al_str(Rc) ++ " warn_ok=" ++ case al_truthy(NoWarn) of
                    true -> "t";
                    false -> "nil"
                end ++ " has_model=" ++ case al_truthy(HasModel) of
                    true -> "t";
                    false -> "nil"
                end ++ " no_eff_rest=" ++ case al_truthy(NoEffRest) of
                    true -> "t";
                    false -> "nil"
                end ++ " kernel_refuted=" ++ case al_truthy(KernOk) of
                    true -> "t";
                    false -> "nil"
                end ++ " err=" ++ Err ++ " out=" ++ Out)
                end
            )
        end
    end.

%% Positive Wave-T9B effect-parameterized types and length-indexed vector parity source for live Lean 4.36.0.
% local
xal_st_t9b_pos_src() ->
    ("(type (Handler9 !e) (fn (i64) i64 !e))\n" ++ "(type (DualHandler9 !a !b) (pair (Handler9 !a) (Handler9 !b)))\n" ++ "(type PureHandler9 (Handler9 !pure))\n" ++ "(type EmptyHandler9 (Handler9 ()))\n" ++ "(type IoHandler9 (Handler9 !io))\n" ++ "(type I64V4 (i64-vec 4))\n" ++ "(type UI64V4 (!i64-vec 4))\n" ++ "(type PlainV3 (vec i64 3))\n" ++ "(type ZeroV (i64-vec 0))\n" ++ "(type MaxV (u8-vec 1048576))\n" ++ "(struct (Router9 !e) (handler (fn (i64) i64 !e)))\n" ++ "(defstruct (TaggedRouter9 !e) (tag i64) (handler (Handler9 !e)))\n" ++ "(struct (PureBox9 !e) (val i64))\n" ++ "(data (Pipe9 a !e) (PNone9) (PVal9 (v a)) (PStep9 (f (fn (a) a !e))))\n" ++ "(data (RevPipe9 !e a) (RPNone9) (RPVal9 (v a)) (RPStep9 (f (fn (a) a !e))))\n" ++ "(type (PipeAlias9 a !e) (Pipe9 a !e))\n" ++ "(type IoRouter9 (Router9 !io))\n" ++ "(module T9BMod\n" ++ "  (export MHandler MRouter make-MRouter MRouter-p MRouter-tag MVec4 m-get3 m-run-io)\n" ++ "  (type (MHandler !e) (fn (i64) i64 !e))\n" ++ "  (type MVec4 (i64-vec 4))\n" ++ "  (struct (MRouter !e) (tag i64) (h (MHandler !e)))\n" ++ "  (def m-get3 ((v MVec4)) -> i64 (ensures (= result (i64-vec-ref v 3))) (i64-vec-ref v 3))\n" ++ "  (def m-run-io ((r (MRouter !io))) -> i64 !io (funcall (mrouter-h r) 1)))\n" ++ "(import T9BMod :as t9b)\n" ++ "(def (router-id9 !e) ((r (Router9 !e))) -> (Router9 !e) r)\n" ++ "(def (router-mk9 !e) ((h (Handler9 !e))) -> (Router9 !e) (make-router9 h))\n" ++ "(def (router-get9 !e) ((r (Router9 !e))) -> (Handler9 !e) (router9-handler r))\n" ++ "(def router-pure-id ((r (Router9 !pure))) -> (Router9 ()) r)\n" ++ "(def (dual-id9 !a !b) ((d (DualHandler9 !a !b))) -> (DualHandler9 !a !b) d)\n" ++ "(def (tagged-tag9 !e) ((r (TaggedRouter9 !e))) -> i64 (taggedrouter9-tag r))\n" ++ "(def (purebox-get9 !e) ((b (PureBox9 !e))) -> i64 (purebox9-val b))\n" ++ "(def (pipe-tag9 a !e) ((p (Pipe9 a !e))) -> i64 (match p ((PNone9) 0) ((PVal9 _) 1) ((PStep9 _) 2)))\n" ++ "(def (revpipe-tag9 !e a) ((p (RevPipe9 !e a))) -> i64 (match p ((RPNone9) 0) ((RPVal9 _) 1) ((RPStep9 _) 2)))\n" ++ "(def (pipe-alias-tag9 a !e) ((p (PipeAlias9 a !e))) -> i64 (pipe-tag9 p))\n" ++ "(def run-io-router ((r (Router9 !io))) -> i64 !io (funcall (router9-handler r) 1))\n" ++ "(def run-io-pipe ((p (Pipe9 i64 !io))) -> i64 !io (match p ((PNone9) 0) ((PVal9 n) n) ((PStep9 f) (funcall f 1))))\n" ++ "(def run-io-alias ((h IoHandler9) (r IoRouter9)) -> i64 !io (funcall h (funcall (router9-handler r) 1)))\n" ++ "(def get3-bare ((v (i64-vec 4))) -> i64 (i64-vec-ref v 3))\n" ++ "(def get3-spec ((v (i64-vec 4))) -> i64 (ensures (= result (i64-vec-ref v 3))) (i64-vec-ref v 3))\n" ++ "(def len4-i64 ((v I64V4)) -> i64 (ensures (= result 4)) (i64-vec-len v))\n" ++ "(def len4-uniq ((v UI64V4)) -> i64 (ensures (= result 4)) (i64-vec-len v))\n" ++ "(def set-get3-i64 ((v (i64-vec 4)) (x i64)) -> i64 (ensures (= result x)) (i64-vec-ref (i64-vec-set v 3 x) 3))\n" ++ "(def set-preserves-other ((v (i64-vec 4)) (x i64)) -> i64 (ensures (= result (i64-vec-ref v 1))) (i64-vec-ref (i64-vec-set v 3 x) 1))\n" ++ "(def mk4-i64 () -> (i64-vec 4) (ensures (= (i64-vec-len result) 4)) (i64-vec-make 4 7))\n" ++ "(def mk-req4 ((n i64)) -> (i64-vec 4) (requires (= n 4)) (ensures (= (i64-vec-len result) 4)) (i64-vec-make n 0))\n" ++ "(def set0-i64 ((v (i64-vec 4))) -> (i64-vec 4) (ensures (= (i64-vec-len result) 4)) (i64-vec-set v 0 99))\n" ++ "(def compose-get3 ((v (i64-vec 4))) -> i64 (ensures (= result (i64-vec-ref v 3))) (get3-bare (set0-i64 v)))\n" ++ "(def compose-mk4 () -> i64 (ensures (= result 7)) (get3-bare (mk4-i64)))\n" ++ "(def i32-add4 ((a (i32-vec 4)) (b (i32-vec 4))) -> (i32-vec 4) (ensures (= (i32-vec-len result) 4)) (i32-vec-add a b))\n" ++ "(def i32-dot4 ((a (i32-vec 4)) (b (i32-vec 4))) -> i64 (ensures (= result (i32-vec-dot a b))) (i32-vec-dot a b))\n" ++ "(def u8-last4 ((v (u8-vec 4))) -> i64 (ensures (and (>= result 0) (<= result 255))) (u8-vec-ref v 3))\n" ++ "(def u8-find-end ((v (u8-vec 4))) -> i64 (ensures (= result -1)) (u8-vec-find v 65 4))\n" ++ "(def f32-len4 ((v (f32-vec 4))) -> i64 (ensures (= result 4)) (f32-vec-len v))\n" ++ "(def f32-add4 ((a (f32-vec 4)) (b (f32-vec 4))) -> (f32-vec 4) (ensures (= (f32-vec-len result) 4)) (f32-vec-add a b))\n" ++ "(def f64-len4 ((v (f64-vec 4))) -> i64 (ensures (= result 4)) (len v))\n" ++ "(def zero-len ((v ZeroV)) -> i64 (ensures (= result 0)) (i64-vec-len v))\n" ++ "(def max-len ((v MaxV)) -> i64 (ensures (= result 1048576)) (u8-vec-len v))\n" ++ "(def let-vlen4 ((v (i64-vec 4))) -> i64 (ensures (= result (i64-vec-ref v 2))) (let (((w (i64-vec 4)) v)) (i64-vec-ref w 2)))\n" ++ "(def use-mod-v4 ((v t9b/MVec4)) -> i64 (ensures (= result (i64-vec-ref v 3))) (t9b/m-get3 v))\n" ++ "(def plain-v3 ((v PlainV3)) -> i64 (vec-ref v 2))\n" ++ "(def plain-uv3 ((v (!vec i64 3))) -> i64 (vec-ref v 2))\n" ++ "(def opt-v4 ((v (? (i64-vec 4)))) -> i64 (if (null v) 0 (i64-vec-len v)))\n" ++ "(def union-v48 ((v (or (i64-vec 4) (i64-vec 8)))) -> i64 (i64-vec-len v))\n" ++ "(struct VBox9 (v (i64-vec 4)) (fv (f32-vec 2)) (pv (vec i64 3)))\n" ++ "(data VData9 (MkVD9 (v (i64-vec 4))))\n" ++ "(def lam-v4 ((v (i64-vec 4))) -> i64 ((lambda ((x (i64-vec 4))) -> i64 (i64-vec-ref x 3)) v))\n" ++ "(law law-t9b-purebox () (purebox-get9 (make-purebox9 42)) 42)\n" ++ "(law law-t9b-pipe-none () (pipe-tag9 (PNone9)) 0)\n" ++ "(law law-t9b-pipe-val () (pipe-tag9 (PVal9 7)) 1)\n" ++ "(law law-t9b-revpipe-val () (revpipe-tag9 (RPVal9 9)) 1)\n" ++ "(law law-t9b-pipe-alias () (pipe-alias-tag9 (PNone9)) 0)\n" ++ "(law law-t9b-get3 () (get3-bare (i64-vec-make 4 11)) 11)\n" ++ "(law law-t9b-plain-v3 () (plain-v3 (vec 10 20 30)) 30)\n" ++ "(law law-t9b-plain-uv3 () (plain-uv3 (vec 10 20 30)) 30)\n" ++ "(law law-t9b-opt-v4-nil () (opt-v4 nil) 0)\n" ++ "(law law-t9b-opt-v4-ok () (opt-v4 (i64-vec-make 4 1)) 4)\n" ++ "(law law-t9b-union-v4 () (union-v48 (i64-vec-make 4 1)) 4)\n" ++ "(law law-t9b-union-v8 () (union-v48 (i64-vec-make 8 1)) 8)\n" ++ "(law law-t9b-vbox () (get3-bare (vbox9-v (make-vbox9 (i64-vec-make 4 9) (f32-vec-make 2 0) (vec 1 2 3)))) 9)\n" ++ "(law law-t9b-vdata () (match (MkVD9 (i64-vec-make 4 5)) ((MkVD9 v) (i64-vec-len v)) (_ 0)) 4)\n" ++ "(law law-t9b-lam-v4 () (lam-v4 (i64-vec-make 4 17)) 17)\n").

%% Extraction-time rejections for Wave-T9B: forbidden effect binders, undeclared `!e`, impure instantiations, indirect calls, and invalid vector lengths.
% local
xal_st_t9b_extract_negs() ->
    [
        "(struct (Bad1 !io) (x i64))",
        "(struct (Bad2 !dyn) (x i64))",
        "(struct (Bad3 !fs) (x i64))",
        "(struct (Bad4 !fs-ro) (x i64))",
        "(struct (Bad5 !net) (x i64))",
        "(struct (Bad6 !exec) (x i64))",
        "(struct (Bad7 !actors) (x i64))",
        "(struct (Bad8 !jit) (x i64))",
        "(struct (Bad9 !try) (x i64))",
        "(struct (Bad10 !pure) (x i64))",
        "(defstruct (Bad11 !io) (x i64))",
        "(data (Bad12 !fs) (Mk12 (x i64)))",
        "(data (Bad13 !pure) (Mk13 (x i64)))",
        "(type (Bad14 !net) i64)",
        "(type (Bad15 !dyn) i64)",
        "(struct (BadU1 !vec) (x i64))",
        "(struct (BadU2 !map) (x i64))",
        "(struct (BadU3 !i64-vec) (x i64))",
        "(struct (BadU4 !f64-vec) (x i64))",
        "(data (BadU5 !f32-vec) (MkU5))",
        "(data (BadU6 !i32-vec) (MkU6))",
        "(type (BadU7 !u8-vec) i64)",
        "(struct (BadD1 !e !e) (x i64))",
        "(struct (BadD2 !e !E) (x i64))",
        "(data (BadD3 a !e !e) (MkD3 (x a)))",
        "(type (BadD4 !e !e) (fn (i64) i64 !e))",
        "(struct (BadSl1 !a/b) (x i64))",
        "(data (BadSl2 !a/b) (MkSl2))",
        "(type (BadSl3 !a/b) i64)",
        "(struct (BadB1 !) (x i64))",
        "(data (BadB2 !) (MkB2))",
        "(type (BadB3 !) i64)",
        "(struct BadUn1 (h (fn (i64) i64 !e)))",
        "(struct (BadUn2 !e1) (h (fn (i64) i64 !e2)))",
        "(data BadUn3 (MkUn3 (f (fn (i64) i64 !e))))",
        "(data (BadUn4 a !e1) (MkUn4 (f (fn (a) a !e2))))",
        "(type BadUn5 (fn (i64) i64 !e))",
        "(type (BadUn6 !e1) (fn (i64) i64 !e2))",
        "(struct (R !e) (h (fn (i64) i64 !e))) (struct BadUn7 (r (R !e)))",
        "(struct (R !e) (h (fn (i64) i64 !e))) (type BadUn8 (R !e))",
        "(struct (BadEv1 !e) (x !e))",
        "(struct BadEv2 (x !io))",
        "(struct (R !e) (h (fn (i64) i64 !e))) (def f ((r R)) -> i64 0)",
        "(struct (R !e) (h (fn (i64) i64 !e))) (def (f !e) ((r (R !e !e))) -> i64 0)",
        "(struct (R !e) (h (fn (i64) i64 !e))) (def f ((r (R i64))) -> i64 0)",
        "(data (P a !e) (PN) (PS (f (fn (a) a !e)))) (def (f !e) ((p (P i64))) -> i64 0)",
        "(data (P a !e) (PN) (PS (f (fn (a) a !e)))) (def (f !e) ((p (P !e i64))) -> i64 0)",
        "(type (H !e) (fn (i64) i64 !e)) (def f ((h (H i64))) -> i64 0)",
        "(struct (R !e) (h (fn (i64) i64 !e))) (def f ((r (R !io))) -> i64 0)",
        "(struct (R !e) (h (fn (i64) i64 !e))) (def f () -> (R !fs) nil)",
        "(struct (R !e) (h (fn (i64) i64 !e))) (def (f !e) ((r (R (!io !e)))) -> i64 0)",
        "(data (P a !e) (PN) (PS (f (fn (a) a !e)))) (def f ((p (P i64 !net))) -> i64 0)",
        "(struct (R !e) (h (fn (i64) i64 !e))) (def f ((x (or (R !io) i64))) -> i64 0)",
        "(struct (R !e) (h (fn (i64) i64 !e))) (def f ((x (? (R !dyn)))) -> i64 0)",
        "(struct (R !e) (h (fn (i64) i64 !e))) (struct BadWrap (r (R !io)))",
        "(data (P a !e) (PN) (PS (f (fn (a) a !e)))) (data BadWrapD (Mk (p (P i64 !exec))))",
        "(type (H !e) (fn (i64) i64 !e)) (def f ((h (H !io))) -> i64 0)",
        "(struct (R !e) (h (fn (i64) i64 !e))) (def (f !e) ((r (R !e))) -> i64 !e (funcall (r-h r) 1))",
        "(struct (R !e) (h (fn (i64) i64 !e))) (def (f !e) ((r (R !e))) -> i64 ((r-h r) 1))",
        "(struct (R !e) (h (fn (i64) i64 !e))) (def (f !e) ((r (R !e))) -> i64 (let ((g (r-h r))) (g 1)))",
        "(data (P a !e) (PN) (PS (f (fn (a) a !e)))) (def (f !e) ((p (P i64 !e))) -> i64 (match p ((PN) 0) ((PS g) (g 1))))",
        "(struct (R !e) (h (fn (i64) i64 !e))) (def bad-c ((r (R !pure))) -> i64 (ensures (= result 1)) (progn (r-h r) 1))",
        "(def bad-v1 ((v (vec i64 -1))) -> i64 0)",
        "(def bad-v2 ((v (!vec i64 -1))) -> i64 0)",
        "(def bad-v3 ((v (i64-vec -1))) -> i64 0)",
        "(def bad-v4 ((v (i32-vec -1))) -> i64 0)",
        "(def bad-v5 ((v (u8-vec -1))) -> i64 0)",
        "(def bad-v6 ((v (f64-vec -1))) -> i64 0)",
        "(def bad-v7 ((v (f32-vec -1))) -> i64 0)",
        "(def bad-v8 ((v (!i64-vec -1))) -> i64 0)",
        "(def bad-v9 ((v (vec i64 1048577))) -> i64 0)",
        "(def bad-v10 ((v (i64-vec 1048577))) -> i64 0)",
        "(def bad-v11 ((v (u8-vec 2000000))) -> i64 0)",
        "(def bad-v12 ((v (i64-vec 9999999999999999999999999))) -> i64 0)",
        "(def bad-v13 ((v (vec i64 n))) -> i64 0)",
        "(def bad-v14 ((v (i64-vec n))) -> i64 0)",
        "(def bad-v15 ((v (i64-vec \"4\"))) -> i64 0)",
        "(def bad-v16 ((v (i64-vec (4)))) -> i64 0)",
        "(def bad-v17 ((v (vec i64 (/ 4 2)))) -> i64 0)",
        "(def bad-v18 ((v (i64-vec nil))) -> i64 0)",
        "(def bad-v19 ((v (i64-vec t))) -> i64 0)",
        "(def bad-v20 ((v (i64-vec))) -> i64 0)",
        "(def bad-v21 ((v (i64-vec 4 5))) -> i64 0)",
        "(def bad-v22 ((v (vec i64 4 5))) -> i64 0)",
        "(def bad-v23 ((v (!i64-vec))) -> i64 0)",
        "(def bad-vu1 ((v (list (!i64-vec 4)))) -> i64 0)",
        "(def bad-vu2 ((v (or (!i64-vec 4) str))) -> i64 0)",
        "(def bad-vu3 ((v (? (!vec i64 4)))) -> i64 0)",
        "(struct BadVUS (v (!i64-vec 4)))",
        "(data BadVUD (MkVUD (v (!vec i64 4))))",
        "(def bad-vul () (lambda ((v (!i64-vec 4))) 0))",
        "(def bad-vub (x) (bind ((v (!i64-vec 4))) (values x) 0))",
        "(def bad-oob ((v (i64-vec 4))) -> i64 (i64-vec-ref v 4))",
        "(def bad-neg ((v (i64-vec 4))) -> i64 (i64-vec-ref v -1))",
        "(def bad-z ((v (i64-vec 0))) -> i64 (i64-vec-ref v 0))",
        "(def bad-add ((a (i32-vec 4)) (b (i32-vec 5))) -> i32-vec (i32-vec-add a b))",
        "(def bad-ret ((v (i64-vec 3))) -> (i64-vec 4) (ensures (= (i64-vec-len result) 3)) v)",
        "(def get3 ((v (i64-vec 4))) -> i64 (i64-vec-ref v 3)) (def bad-call ((v (i64-vec 3))) -> i64 (ensures (= result 0)) (get3 v))",
        "(def bad-let ((xs i64-vec)) -> i64 (ensures (= result 0)) (let (((w (i64-vec 4)) xs)) 0))",
        "(struct VB (v (i64-vec 4))) (def bad-box ((xs i64-vec)) -> i64 (ensures (= result 0)) (let ((b (make-vb xs))) 0))",
        "(def bad-cv ((v (vec i64 4))) -> i64 (ensures (>= result 0)) 0)",
        "(def mk ((n i64)) -> (i64-vec 4) (requires (= n 4)) (ensures (= (i64-vec-len result) 4)) (i64-vec-make n 0)) (def use ((n i64)) -> i64 (ensures (= result 0)) (i64-vec-ref (mk n) 3))",
        "(def bad-mk ((v (i64-vec 3))) -> (i64-vec 4) v) (def use ((v (i64-vec 3))) -> i64 (i64-vec-ref (bad-mk v) 3))",
        "(def set0 ((v (i64-vec 4))) -> (i64-vec 4) (i64-vec-set v 0 99)) (def bad-use ((v (i64-vec 3))) -> i64 (i64-vec-ref (set0 v) 3))",
        "(def mk ((n i64)) -> (i64-vec 4) (requires (= n 4)) (ensures (= (i64-vec-len result) 4)) (i64-vec-make n 0)) (def get3 ((v (i64-vec 4))) -> i64 (i64-vec-ref v 3)) (def use ((n i64)) -> i64 (ensures (= result 0)) (get3 (mk n)))",
        "(def rec-mk ((n i64)) -> (i64-vec 4) (if (<= n 0) (i64-vec-make 3 0) (rec-mk (- n 1)))) (def use ((n i64)) -> i64 (i64-vec-ref (rec-mk n) 3))"
    ].

%% Wave-T9B unsound laws and specs that MUST extract cleanly and be REFUTED by the live Lean 4.36.0 kernel.
% local
xal_st_t9b_kernel_negs() ->
    [
        "(struct (R !e) (h (fn (i64) i64 !e))) (def (f !e) ((r (R !e))) -> i64 0) (law bogus-r-int () (f 42) 0)",
        "(struct (R !e) (h (fn (i64) i64 !e))) (law bogus-r-ctor () (r-p (make-r 42)) t)",
        "(struct (PureB !e) (x i64)) (def (f !e) ((b (PureB !e))) -> i64 (pureb-x b)) (law bogus-pb-str () (f (make-pureb \"bad\")) 0)",
        "(data (P a !e) (PN) (PS (f (fn (a) a !e)))) (def (f !e) ((p (P i64 !e))) -> i64 (match p ((PN) 0) ((PS _) 1))) (law bogus-p-int () (f 42) 0)",
        "(data (P a !e) (PN) (PS (f (fn (a) a !e)))) (law bogus-p-ctor () (match (PS 42) ((PS _) 1) (_ 0)) 1)",
        "(def f ((v (i64-vec 4))) -> i64 0) (law bogus-i64-short () (f (i64-vec-make 3 0)) 0)",
        "(def f ((v (i64-vec 4))) -> i64 0) (law bogus-i64-long () (f (i64-vec-make 5 0)) 0)",
        "(def f ((v (i64-vec 4))) -> i64 0) (law bogus-i64-wrongty () (f (vec 1 2 3 4)) 0)",
        "(def f ((v (i64-vec 4))) -> i64 0) (law bogus-i64-forall (v) (f v) 0)",
        "(def f ((v (i32-vec 4))) -> i64 0) (law bogus-i32-short () (f (i32-vec-make 3 0)) 0)",
        "(def f ((v (u8-vec 4))) -> i64 0) (law bogus-u8-long () (f (u8-vec-make 5 0)) 0)",
        "(def f ((v (f32-vec 4))) -> i64 0) (law bogus-f32-short () (f (f32-vec-make 3 0)) 0)",
        "(def f ((v (f64-vec 4))) -> i64 0) (law bogus-f64-wrong () (f (i64-vec-make 4 0)) 0)",
        "(def f ((v (vec i64 4))) -> i64 0) (law bogus-vec-short () (f (vec 1 2 3)) 0)",
        "(def f ((v (vec i64 4))) -> i64 0) (law bogus-vec-long () (f (vec 1 2 3 4 5)) 0)",
        "(struct R3 (a i64) (b i64) (c i64)) (def f ((v (vec any 4))) -> i64 0) (law bogus-vec-raw () (f (make-r3 1 2 3)) 0)",
        "(def f (v) -> (i64-vec 4) v) (law bogus-ret-i64-short () (i64-vec-len (f (i64-vec-make 3 0))) 3)",
        "(def f (v) -> (vec i64 4) v) (law bogus-ret-vec-short () (vec-len (f (vec 1 2 3))) 3)",
        "(def f ((v (? (i64-vec 4)))) -> i64 (if (null v) 0 1)) (law bogus-opt-v4-short () (f (i64-vec-make 3 0)) 1)",
        "(def f ((v (or (i64-vec 4) (i64-vec 8)))) -> i64 0) (law bogus-union-v6 () (f (i64-vec-make 6 0)) 0)",
        "(struct VB (v (i64-vec 4))) (law bogus-struct-v3 () (vb-p (make-vb (i64-vec-make 3 0))) t)",
        "(struct VB (v (i64-vec 4))) (law bogus-struct-upd-v3 () (vb-p (vb-with-v (make-vb (i64-vec-make 4 0)) (i64-vec-make 3 0))) t)",
        "(data VD (MkVD (v (i64-vec 4)))) (law bogus-data-v3 () (match (MkVD (i64-vec-make 3 0)) ((MkVD _) 1) (_ 0)) 1)",
        "(law bogus-lam-v3 () ((lambda ((v (i64-vec 4))) 0) (i64-vec-make 3 0)) 0)",
        "(law bogus-lam-ret-v3 () (i64-vec-len ((lambda (v) -> (i64-vec 4) v) (i64-vec-make 3 0))) 3)",
        "(def bad-len ((v (i64-vec 4))) -> i64 (ensures (= result 5)) (i64-vec-len v))",
        "(def bad-elem ((v (i64-vec 4))) -> i64 (ensures (= result 42)) (i64-vec-ref v 3))",
        "(def bad-set ((v (i64-vec 4)) (x i64)) -> i64 (ensures (= result (+ x 1))) (i64-vec-ref (i64-vec-set v 3 x) 3))"
    ].

%% Prepares the Wave-T9B effect-parameter and length-indexed vector parity self-test (positive file, rejections, and kernel negatives).
% local
% !caps: !fs
xal_st_prep_t9b_types(LeanBin, TmpDir, UsePre) ->
    Negs = xal_st_t9b_extract_negs(),
    F64Negs = ["(def bad-vf1 ((v (i64-vec 4.0))) -> i64 0)", "(def bad-vf2 ((v (vec i64 3.5))) -> i64 0)"],
    AllRej = case al_truthy(xal_st_all_rejected_p(Negs)) of
        true ->
            xal_st_all_parse_fail_p(F64Negs);
        false -> nil
    end,
    RejCnt = al_wrap((xal_proper_list_len(Negs) + xal_proper_list_len(F64Negs))),
    Pres = xal_parse_lisp(xal_st_t9b_pos_src()),
    case (AllRej =:= nil orelse AllRej =:= []) of
        true -> al_vec([done, nil, "T9B negative extraction parity case was not rejected"]);
        false -> case al_null(al_car(Pres)) of
            true -> al_vec([done, nil, al_cdr(Pres)]);
            false -> case (LeanBin =:= nil orelse LeanBin =:= []) of
                true -> al_vec([skip]);
                false -> {values, Ok, LeanCode, Dcnt, _Lcnt} = xal_translate_program_opts(al_cdr(Pres), "T9BParityTest", UsePre),
                case (Ok =:= nil orelse Ok =:= []) of
                    true -> al_vec([done, nil, ("T9B positive suite failed to extract: " ++ LeanCode)]);
                    false ->
                        P = (TmpDir ++ "/t9b_parity.lean"),
                        HasModel = case al_truthy(xal_str_contains_p(LeanCode, "aIsVecLen 3")) of
                            true ->
                                case al_truthy(xal_str_contains_p(LeanCode, "aIsI64VecLen 4")) of
                                    true ->
                                        case al_truthy(xal_str_contains_p(LeanCode, "aIsI32VecLen 4")) of
                                            true ->
                                                case al_truthy(xal_str_contains_p(LeanCode, "aIsU8VecLen 4")) of
                                                    true ->
                                                        case al_truthy(xal_str_contains_p(LeanCode, "aIsF32VecLen 4")) of
                                                            true ->
                                                                case al_truthy(xal_str_contains_p(LeanCode, "aIsF64VecLen 4")) of
                                                                    true ->
                                                                        case al_truthy(xal_str_contains_p(LeanCode, ".length = 4")) of
                                                                            true ->
                                                                                case al_truthy(xal_str_contains_p(LeanCode, "def get3_bare_typed")) of
                                                                                    true ->
                                                                                        case al_truthy(xal_str_contains_p(LeanCode, "theorem get3_spec_spec")) of
                                                                                            true ->
                                                                                                case al_truthy(xal_str_contains_p(LeanCode, "theorem len4_i64_spec")) of
                                                                                                    true ->
                                                                                                        case al_truthy(xal_str_contains_p(LeanCode, "theorem set_get3_i64_spec")) of
                                                                                                            true ->
                                                                                                                case al_truthy(xal_str_contains_p(LeanCode, "theorem compose_get3_spec")) of
                                                                                                                    true ->
                                                                                                                        case al_truthy(xal_str_contains_p(LeanCode, "theorem compose_mk4_spec")) of
                                                                                                                            true ->
                                                                                                                                case al_truthy(xal_str_contains_p(LeanCode, "theorem i32_add4_spec")) of
                                                                                                                                    true ->
                                                                                                                                        case al_truthy(xal_str_contains_p(LeanCode, "theorem u8_last4_spec")) of
                                                                                                                                            true ->
                                                                                                                                                case al_truthy(xal_str_contains_p(LeanCode, "theorem f32_add4_spec")) of
                                                                                                                                                    true ->
                                                                                                                                                        case al_truthy(xal_str_contains_p(LeanCode, "theorem f64_len4_spec")) of
                                                                                                                                                            true ->
                                                                                                                                                                xal_str_contains_p(LeanCode, "theorem use_mod_v4_spec");
                                                                                                                                                            false -> nil
                                                                                                                                                        end;
                                                                                                                                                    false -> nil
                                                                                                                                                end;
                                                                                                                                            false -> nil
                                                                                                                                        end;
                                                                                                                                    false -> nil
                                                                                                                                end;
                                                                                                                            false -> nil
                                                                                                                        end;
                                                                                                                    false -> nil
                                                                                                                end;
                                                                                                            false -> nil
                                                                                                        end;
                                                                                                    false -> nil
                                                                                                end;
                                                                                            false -> nil
                                                                                        end;
                                                                                    false -> nil
                                                                                end;
                                                                            false -> nil
                                                                        end;
                                                                    false -> nil
                                                                end;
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
                        NoEffIo = ((not al_truthy(xal_str_contains_p(LeanCode, "def run_io_router"))) andalso
                            (not al_truthy(xal_str_contains_p(LeanCode, "def run_io_pipe"))) andalso
                            (not al_truthy(xal_str_contains_p(LeanCode, "def run_io_alias"))) andalso
                            (not al_truthy(xal_str_contains_p(LeanCode, "def t9bmod_m_run_io")))),
                        NoSorrySrc = (not al_truthy(xal_str_contains_p(LeanCode, "sorry"))),
                        Nr = begin
                            write_file(P, LeanCode),
                            xal_st_prep_neg_batches(xal_st_t9b_kernel_negs(), TmpDir, "T9BNeg", 0, nil, nil)
                        end,
                        al_vec([
                            run,
                            al_cons(["t9b_parity", P], al_car(Nr)),
                            al_vec([P, Dcnt, RejCnt, NoSorrySrc, HasModel, NoEffIo, al_cdr(Nr)])
                        ])
                end
            end
        end
    end.

%% Checks live Lean 4.36.0 kernel results for the Wave-T9B suite (positive proofs + kernel negatives refuted, 0 sorry, 0 warnings).
% local
% !caps: (!io !exec)
xal_st_finish_t9b_types(LeanBin, TmpDir, Prep, ResMap, UsePre) ->
    Tag = al_at(Prep, 0),
    case (Tag =:= skip) of
        true -> xal_st_skip("t9b-types-parity-lean4");
        false -> case (Tag =:= done) of
            true -> xal_st_report("t9b-types-parity-lean4", al_at(Prep, 1), al_at(Prep, 2));
            false -> St = al_at(Prep, 2),
            P = al_at(St, 0),
            Dcnt = al_at(St, 1),
            RejCnt = al_at(St, 2),
            NoSorrySrc = al_at(St, 3),
            HasModel = al_at(St, 4),
            NoEffIo = al_at(St, 5),
            Nkeys = al_at(St, 6),
            Ex = xal_st_get_lean_res(LeanBin, TmpDir, ResMap, "t9b_parity", P, UsePre),
            Rc = al_nth(0, Ex),
            Out = al_nth(1, Ex),
            Err = al_nth(2, Ex),
            NoSorryAx = xal_st_no_sorry_ax_p(Out, Err),
            NoWarn = xal_st_no_warn_p(Out, Err),
            KernOk = xal_st_ta_negs_refuted_p(LeanBin, TmpDir, ResMap, Nkeys, UsePre),
            Pass = case (Rc =:= 0) of
                true ->
                    case al_truthy(NoSorrySrc) of
                        true ->
                            case al_truthy(NoSorryAx) of
                                true ->
                                    case al_truthy(NoWarn) of
                                        true ->
                                            case al_truthy(HasModel) of
                                                true ->
                                                    case al_truthy(NoEffIo) of true -> KernOk; false -> nil end;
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
                "t9b-types-parity-lean4",
                Pass,
                case al_truthy(Pass) of
                    true -> ("exit=0 sorry=0 warnings=0 defuns=" ++ al_str(Dcnt) ++ " rejected=" ++ al_str(RejCnt) ++ " kernel_refuted=" ++ al_str(xal_proper_list_len(xal_st_t9b_kernel_negs())));
                    false ->
                        ("rc=" ++ al_str(Rc) ++ " warn_ok=" ++ case al_truthy(NoWarn) of
                    true -> "t";
                    false -> "nil"
                end ++ " has_model=" ++ case al_truthy(HasModel) of
                    true -> "t";
                    false -> "nil"
                end ++ " no_eff_io=" ++ case al_truthy(NoEffIo) of
                    true -> "t";
                    false -> "nil"
                end ++ " kernel_refuted=" ++ case al_truthy(KernOk) of
                    true -> "t";
                    false -> "nil"
                end ++ " err=" ++ Err ++ " out=" ++ Out)
                end
            )
        end
    end.

%% Counts non-overlapping occurrences of a marker so a suite can report real theorem counts.
% local
% -spec xal_st_count_occ(string(), string(), integer(), integer()) -> integer().
xal_st_count_occ(Hay, Needle, I, Acc) ->
    J = string_find(Hay, Needle, I),
    case (J < 0) of
        true -> Acc;
        false -> xal_st_count_occ(Hay, Needle, al_wrap((J + al_len(Needle))), al_wrap((Acc + 1)))
    end.

%% Positive Wave-T9C trait, impl and constrained generic parity source for live Lean 4.36.0: every trait
%% contract becomes a theorem over a concrete monomorphized impl.
% local
xal_st_t9c_pos_src() ->
    ("(trait (Ord9 a)\n" ++ "  (cmp9 ((x a) (y a)) -> i64 (ensures (and (>= result -1) (<= result 1)))))\n" ++ "(trait (Width9 b)\n" ++ "  (width9 ((v b)) -> i64 (ensures (>= result 0))))\n" ++ "(impl (Ord9 i64) (def cmp9 ((p i64) (q i64)) -> i64 (cond ((< p q) -1) ((> p q) 1) (t 0))))\n" ++ "(impl (Ord9 bool) (def cmp9 ((p bool) (q bool)) -> i64 (if p (if q 0 1) (if q -1 0))))\n" ++ "(impl (Ord9 str) (def cmp9 ((p str) (q str)) -> i64 (if (equal p q) 0 1)))\n" ++ "(impl (Width9 i64) (def width9 ((v i64)) -> i64 (ensures (<= result 1)) 1))\n" ++ "(impl (Width9 bool) (def width9 ((v bool)) -> i64 (if v 1 0)))\n" ++ "(impl (Width9 str) (def width9 ((s str)) -> i64 (if (equal s \"\") 0 2)))\n" ++ "(def (pick9 (a Ord9) (b Width9)) ((x a) (y a) (tg b)) -> i64\n" ++ "  (ensures (and (>= result -1) (<= result 1)))\n" ++ "  (+ (cmp9 x y) (* 0 (width9 tg))))\n" ++ "(def (width-of9 (b Width9)) ((tg b)) -> i64 (ensures (>= result 0)) (width9 tg))\n" ++ "(def (eff-pick9 (a Ord9) !e) ((x a) (y a)) -> i64 (ensures (<= result 1)) (cmp9 x y))\n" ++ "(def use-cmp9-i64 ((x i64) (y i64)) -> i64\n" ++ "  (ensures (and (>= result -1) (<= result 1)))\n" ++ "  (cmp9 x y))\n" ++ "(def use-cmp9-bool ((p bool) (q bool)) -> i64 (ensures (<= result 1)) (cmp9 p q))\n" ++ "(def use-width9-str ((s str)) -> i64 (ensures (>= result 0)) (width9 s))\n" ++ "(def use-pick9 ((x i64) (y i64) (tg str)) -> i64\n" ++ "  (ensures (and (>= result -1) (<= result 1)))\n" ++ "  (pick9 x y tg))\n" ++ "(def use-width-of9 ((b bool)) -> i64 (ensures (>= result 0)) (width-of9 b))\n" ++ "(def use-let9 ((x i64)) -> i64\n" ++ "  (ensures (and (>= result -1) (<= result 1)))\n" ++ "  (let (((y i64) x)) (cmp9 y 7)))\n" ++ "(def use-thread9 ((x i64)) -> i64 (ensures (>= result 0)) (->> x (cmp9 7) (width-of9)))\n" ++ "(def case-key9 () -> i64 (case 'cmp9 (cmp9 1) (else 2)))\n" ++ "(def use-cond9 ((x i64) (s str)) -> i64\n" ++ "  (ensures (>= result -1))\n" ++ "  (cond ((> (width9 s) 1) (cmp9 x 1)) (t 0)))\n" ++ "(trait (Eqv9 a)\n" ++ "  (same9 ((x a) (y a)) -> i64))\n" ++ "(impl (Eqv9 i64) (def same9 ((x i64) (y i64)) -> i64 (ensures (= result 0)) 0))\n" ++ "(def (mx9 (a Eqv9)) ((x a) (y a)) -> a (ensures (equal result y)) (if (fx> (same9 x y) 0) x y))\n" ++ "(def plain-mx9 ((x i64) (y i64)) -> i64 (ensures (equal result y)) (if (fx> (same9 x y) 0) x y))\n" ++ "(def (ord-width9 (a Ord9 Width9)) ((x a) (y a)) -> i64 (ensures (>= result -1)) (+ (cmp9 x y) (* 0 (width9 x))))\n" ++ "(def use-ord-width9 ((x i64) (y i64)) -> i64 (ensures (>= result -1)) (ord-width9 x y))\n" ++ "(trait (Mix9 a) (mix9 ((n i64) (x a)) -> i64 (ensures (>= result 0))))\n" ++ "(impl (Mix9 str) (def mix9 ((n i64) (x str)) -> i64 2))\n" ++ "(def use-mix9 ((s str)) -> i64 (ensures (= result 2)) (mix9 1 s))\n" ++ "(def use-res-cmp9 ((x i64)) -> i64 (ensures (<= (cmp9 result x) 1)) x)\n" ++ "(def use-arith-recv9 ((x i64)) -> i64 (ensures (>= result -1)) (cmp9 (if t (+ x 1) x) x))\n" ++ "(law law-t9c-cmp-lt () (use-cmp9-i64 1 2) -1)\n" ++ "(law law-t9c-cmp-eq () (use-cmp9-i64 2 2) 0)\n" ++ "(law law-t9c-cmp-gt () (use-cmp9-i64 3 2) 1)\n" ++ "(law law-t9c-width-str () (use-width9-str \"ab\") 2)\n" ++ "(law law-t9c-width-empty () (use-width9-str \"\") 0)\n" ++ "(law law-t9c-pick () (use-pick9 3 2 \"z\") 1)\n" ++ "(law law-t9c-width-of () (use-width-of9 t) 1)\n" ++ "(law law-t9c-let () (use-let9 9) 1)\n" ++ "(law law-t9c-cond () (use-cond9 5 \"ab\") 1)\n" ++ "(law law-t9c-thread () (use-thread9 9) 1)\n" ++ "(struct Score9 (tag str) (pts i64))\n" ++ "(data Lvl9 (Low9) (High9 (n i64)))\n" ++ "(impl (Ord9 Score9)\n" ++ "  (def cmp9 ((p Score9) (q Score9)) -> i64\n" ++ "    (cond ((< (Score9-pts p) (Score9-pts q)) -1) ((> (Score9-pts p) (Score9-pts q)) 1) (t 0))))\n" ++ "(def- lvl-rank9 ((l Lvl9)) -> i64 (match l ((Low9) 0) ((High9 n) 1)))\n" ++ "(impl (Ord9 Lvl9)\n" ++ "  (def cmp9 ((p Lvl9) (q Lvl9)) -> i64\n" ++ "    (cond ((< (lvl-rank9 p) (lvl-rank9 q)) -1) ((> (lvl-rank9 p) (lvl-rank9 q)) 1) (t 0))))\n" ++ "(def use-field-recv9 ((p Score9)) -> i64\n" ++ "  (ensures (and (>= result -1) (<= result 1))) (cmp9 (Score9-pts p) 7))\n" ++ "(def use-ctor-recv9 ((s str) (n i64)) -> i64\n" ++ "  (ensures (and (>= result -1) (<= result 1))) (cmp9 (make-Score9 s n) (make-Score9 s n)))\n" ++ "(def (bigger9 (a Ord9)) ((x a) (y a)) -> a (if (>= (cmp9 x y) 0) x y))\n" ++ "(def use-bigger9 ((p Score9) (q Score9)) -> Score9 (bigger9 p q))\n" ++ "(def (head-cmp9 (a Ord9)) ((xs (list a)) (ys (list a))) -> i64\n" ++ "  (if (or (null xs) (null ys)) 0 (cmp9 (car xs) (car ys))))\n" ++ "(def use-head-cmp9 ((xs (list Score9)) (ys (list Score9))) -> i64 (head-cmp9 xs ys))\n" ++ "(law law-t9c-case-key () (case-key9) 1)\n").

%% Collect invalid trait declarations, implementations, and constrained call fixtures.
% local
% -spec xal_st_t9c_declaration_negs() -> list(string()).
xal_st_t9c_declaration_negs() ->
    [
        "(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (def f ((x i64) (y i64)) -> i64 (cmp x y))",
        "(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (def (g (a Ord)) ((x a) (y a)) -> i64 (cmp x y))",
        "(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0)) (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 1))",
        "(trait (Ord a) (cmp ((x a) (y a)) -> i64 !io))",
        "(trait (Ord a) (cmp ((x a) (y a)) -> i64 (ensures (>= result 0)) !pure))",
        "(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 !io 0))",
        "(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (trait (Shw b) (shw ((v b)) -> i64)) (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0)) (impl (Shw i64) (def shw ((v i64)) -> i64 1)) (def (g (a Ord)) ((x a)) -> i64 (shw x))",
        "(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0)) (def f (x y) (cmp x y))",
        "(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0)) (def f ((x f64) (y f64)) -> i64 (cmp x y))",
        "(trait Ord (cmp ((x a) (y a)) -> i64))",
        "(trait (Ord a b) (cmp ((x a) (y a)) -> i64))",
        "(trait (i64 a) (cmp ((x a) (y a)) -> i64))",
        "(trait (Ord i64) (cmp ((x i64) (y i64)) -> i64))",
        "(trait (Ord/x a) (cmp ((x a) (y a)) -> i64))",
        "(trait (Ord !e) (cmp ((x i64)) -> i64))",
        "(trait (Ord a))",
        "(trait (Ord a) (cmp ((x a)) -> i64) (cmp ((x a) (y a)) -> i64))",
        "(trait (Ord a) (cmp ((x a)) -> i64)) (trait (Shw b) (cmp ((v b)) -> i64))",
        "(trait (Ord a) (cmp ((x a)) -> i64 0))",
        "(trait (Ord a) (cmp ((x a)) i64))",
        "(trait (Ord a) (cmp (x) -> i64))",
        "(trait (Ord a) (cmp ((x a)) -> i64)) (trait (Ord a) (shw ((x a)) -> i64))",
        "(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (impl (Ord i64) (def cmp ((x i64)) -> i64 0))",
        "(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (impl (Ord i64) (def cmp ((x i64) (y str)) -> i64 0))",
        "(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (impl (Ord i64) (def cmp ((x i64) (y i64)) -> str \"\"))",
        "(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (impl (Ord f64) (def cmp ((x f64) (y f64)) -> i64 0))",
        "(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (impl (Ord (map i64 i64)) (def cmp ((x (map i64 i64)) (y (map i64 i64))) -> i64 0))",
        "(struct Pt (tag str) (v f64)) (trait (Ord a) (cmp ((x a) (y a)) -> i64)) (impl (Ord Pt) (def cmp ((x Pt) (y Pt)) -> i64 0))",
        "(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (impl (Ord Nope) (def cmp ((x Nope) (y Nope)) -> i64 0))",
        "(struct Box (tag str) (v (list i64))) (trait (Ord a) (cmp ((x a) (y a)) -> i64)) (impl (Ord Box) (def cmp ((x Box) (y Box)) -> i64 0))",
        "(struct (G a) (tag str) (v a)) (trait (Ord a) (cmp ((x a) (y a)) -> i64)) (impl (Ord G) (def cmp ((x G) (y G)) -> i64 0))",
        "(data Bad (A) (B (v f64))) (trait (Ord a) (cmp ((x a) (y a)) -> i64)) (impl (Ord Bad) (def cmp ((x Bad) (y Bad)) -> i64 0))",
        "(struct A1 (tag str) (v B1)) (struct B1 (tag str) (v f64)) (trait (Ord a) (cmp ((x a) (y a)) -> i64)) (impl (Ord A1) (def cmp ((x A1) (y A1)) -> i64 0))",
        "(struct A (tag str) (v i64)) (trait (T1 x) (m1 ((p x)) -> i64)) (trait (T2 x) (m2 ((p x)) -> i64)) (impl (T1 i64) (def m1 ((p i64)) -> i64 1)) (impl (T1 A) (def m1 ((p A)) -> i64 7)) (impl (T2 i64) (def m2 ((p i64)) -> i64 99)) (impl (T2 A) (def m2 ((p A)) -> i64 7)) (def (id a) ((x a)) -> a x) (def f1 () -> i64 (m1 (id 42))) (def f2 () -> i64 (m2 (id 42))) (law bogus-eq () (f1) (f2))",
        "(struct A (tag str) (v i64)) (trait (Tag x) (tag ((p x)) -> i64)) (impl (Tag A) (def tag ((p A)) -> i64 2)) (def (foo a) ((x a)) -> i64 (tag x))",
        "(struct A (tag str) (v i64)) (trait (Tag x) (tag ((p x)) -> i64)) (impl (Tag A) (def tag ((p A)) -> i64 2)) (def (foo a) ((xs (list a))) -> i64 (if (null xs) 0 (tag (car xs))))",
        "(data Box (Wrap (v i64))) (trait (Tag a) (wrap-v ((x a)) -> i64)) (impl (Tag Box) (def wrap-v ((x Box)) -> i64 99)) (def f () -> i64 (ensures (= result 99)) (wrap-v (Wrap 5)))",
        "(data Box (Wrap (v i64))) (trait (Tag a) (wrap-p ((x a)) -> i64)) (impl (Tag i64) (def wrap-p ((x i64)) -> i64 9))",
        "(trait (Tag a) (tg ((x a)) -> i64)) (impl (Tag i64) (def tg ((x i64)) -> i64 1)) (impl (Tag str) (def tg ((x str)) -> i64 2)) (def (pick (a Tag)) ((xs (list a)) (ys (list a))) -> i64 (if (null ys) 0 (tg (car ys)))) (def f ((xs (list i64)) (ys (list str))) -> i64 (pick xs ys))",
        "(trait (Tag a) (tg ((x a)) -> i64)) (impl (Tag i64) (def tg ((x i64)) -> i64 1)) (def (g (a Tag)) ((xs (list a))) -> i64 (if (null xs) 0 (tg (car xs)))) (def f ((xs (pvec i64))) -> i64 (g xs))",
        "(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0)) (def f ((xs (list i64))) -> i64 (cmp (car (cons 5 xs)) 3))",
        "(trait (Ord x) (cmp ((u x) (v x)) -> i64)) (trait (Sh x) (shw ((u x)) -> i64)) (impl (Ord i64) (def cmp ((u i64) (v i64)) -> i64 0)) (impl (Sh i64) (def shw ((u i64)) -> i64 1)) (def (inner (b Sh)) ((xs (list b))) -> (list b) xs) (def (outer (a Sh) (b Ord)) ((xs (list a)) (y b)) -> i64 (cmp (car (inner xs)) (car (inner xs)))) (def f ((xs (list i64))) -> i64 (outer xs 0))",
        "(trait (Tag a) (tg ((p a)) -> i64)) (impl (Tag i64) (def tg ((p i64)) -> i64 1)) (def (g (a Tag)) ((xs (list . a))) -> i64 1)",
        "(struct S1 (tag str) (v i64)) (struct S2 (tag str) (v i64)) (struct S3 (tag str) (v i64)) (struct S4 (tag str) (v i64)) (trait (Tag a) (tg ((x a)) -> i64)) (impl (Tag i64) (def tg ((x i64)) -> i64 1)) (impl (Tag S1) (def tg ((x S1)) -> i64 1)) (impl (Tag S2) (def tg ((x S2)) -> i64 1)) (impl (Tag S3) (def tg ((x S3)) -> i64 1)) (impl (Tag S4) (def tg ((x S4)) -> i64 1)) (def (big (p Tag) (q Tag) (r Tag)) ((a p) (b q) (c r)) -> i64 (tg a))",
        "(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0)) (def h ((xs (list i64))) -> i64 (cmp xs xs))",
        "(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (trait (Sh b) (shw ((x b)) -> i64)) (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0)) (impl (Sh i64) (def shw ((x i64)) -> i64 1)) (def (g (b Sh)) ((xs (list b))) -> i64 (cmp (car xs) (car xs)))",
        "(struct Score (tag str) (pts i64)) (trait (Ord a) (cmp ((x a) (y a)) -> i64)) (impl (Ord Score) (def cmp ((x Score) (y Score)) -> i64 0)) (def (g (a Ord)) ((xs (list a))) -> i64 (ensures (= result 5)) (if (null xs) 0 (cmp (car xs) (car xs))))",
        "(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (impl (Shw i64) (def cmp ((x i64) (y i64)) -> i64 0))",
        "(trait (Ord a) (cmp ((x a) (y a)) -> i64) (shw ((x a)) -> i64)) (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0))",
        "(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0) (def shw ((x i64)) -> i64 1))",
        "(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0) (def cmp ((x i64) (y i64)) -> i64 1))",
        "(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (impl (Ord i64))",
        "(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (impl (Ord i64) (law bogus () 1 1))",
        "(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (impl (Ord i64) (def- cmp ((x i64) (y i64)) -> i64 0))",
        "(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (impl (Ord i64) (def (cmp a) ((x i64) (y i64)) -> i64 0))",
        "(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0)) (def f ((x i64) (y i64)) -> i64 (cmp x))",
        "(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0)) (def f ((x i64) (y i64)) -> i64 (cmp x y x))",
        "(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0)) (def (g (a Ord)) ((x a) (y a)) -> i64 (cmp x y)) (def h ((x i64)) -> i64 (g x))",
        "(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0)) (def (g (a Ord) b) ((x a) (y b)) -> i64 (cmp x x))",
        "(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0)) (def (g (a Ord) (a Ord)) ((x a)) -> i64 (cmp x x))",
        "(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0)) (def (g (a Nope)) ((x a)) -> i64 (cmp x x))",
        "(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0)) (def (g (a Ord)) ((x a) (y a)) -> i64 (cmp x y)) (def h ((s str)) -> i64 (g s s))",
        "(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0)) (def (g (a Ord)) ((x a) (y a)) -> i64 (cmp x y)) (def h ((x i64) (s str)) -> i64 (g x s))",
        "(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0)) (def (g (a Ord)) ((x a) (y a)) -> i64 (cmp x y)) (def h (x) (g x x))",
        "(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0)) (def (g (a Ord)) ((x a)) -> i64 (cmp x a))"
    ].

%% Collect dispatch, shadowing, and type-variable laundering rejection fixtures.
% local
% -spec xal_st_t9c_resolution_negs() -> list(string()).
xal_st_t9c_resolution_negs() ->
    [
        "(trait (P a) (len ((x a)) -> i64)) (impl (P str) (def len ((x str)) -> i64 0)) (def f ((s str)) -> i64 (ensures (= result 0)) (len s))",
        "(trait (P a) (+ ((x a) (y a)) -> i64))",
        "(trait (P a) (>= ((x a) (y a)) -> i64))",
        "(trait (P a) (if ((x a)) -> i64))",
        "(trait (P a) (and ((x a)) -> i64))",
        "(trait (P a) (ensures ((x a)) -> i64))",
        "(trait (P a) (decreases ((x a)) -> i64))",
        "(trait (P a) (case ((x a)) -> i64))",
        "(trait (P a) (result ((x a)) -> i64))",
        "(trait (P a) (m ((x a)) -> i64)) (impl (P i64) (def m ((x i64)) -> i64 0)) (def (len (a P)) ((x a)) -> i64 (m x))",
        "(trait (P a) (m ((x a)) -> i64)) (impl (P i64) (def m ((x i64)) -> i64 0)) (def (not (a P)) ((x a)) -> i64 (m x))",
        "(data D (A) (B (n i64))) (trait (Q a) (B ((x a)) -> i64)) (impl (Q i64) (def B ((x i64)) -> i64 0)) (def f ((n i64)) -> i64 (ensures (= result 0)) (B n))",
        "(data D (A) (B (n i64))) (trait (Q a) (D ((x a)) -> i64))",
        "(struct P (v i64)) (trait (Q a) (p-v ((x a)) -> i64))",
        "(struct P (v i64)) (trait (Q a) (make-p ((x a)) -> i64))",
        "(struct P (v i64)) (trait (Q a) (p-p ((x a)) -> i64))",
        "(struct P (v i64)) (trait (Q a) (p-with-v ((x a)) -> i64))",
        "(def shw ((x i64)) -> i64 5) (trait (Sh a) (shw ((x a)) -> i64))",
        "(type Alias9 i64) (trait (Q a) (alias9 ((x a)) -> i64))",
        "(trait (Q a) (m ((x a)) -> i64)) (impl (Q i64) (def m ((x i64)) -> i64 0)) (def (m (a Q)) ((x a)) -> i64 0)",
        "(def h ((x i64)) -> i64 1) (trait (Q a) (m ((x a)) -> i64)) (impl (Q i64) (def m ((x i64)) -> i64 0)) (def (h (a Q)) ((x a)) -> i64 (m x))",
        "(trait (Sh a) (shw ((x a)) -> i64)) (trait (Cp a) (cmp ((x a) (y a)) -> i64)) (impl (Sh i64) (def shw ((x i64)) -> i64 1)) (impl (Cp i64) (def cmp ((x i64) (y i64)) -> i64 0)) (def (g (b Sh)) ((v b)) -> i64 (let ((u v)) (cmp u u)))",
        "(trait (Sh a) (shw ((x a)) -> i64)) (trait (Cp a) (cmp ((x a) (y a)) -> i64)) (impl (Sh i64) (def shw ((x i64)) -> i64 1)) (impl (Cp i64) (def cmp ((x i64) (y i64)) -> i64 0)) (def (g (b Sh)) ((v b)) -> i64 (let* ((u v) (w u)) (cmp w w)))",
        "(extern-c c-strlen \"strlen\" ((p i64)) -> i64) (trait (P a) (c-strlen ((x a)) -> i64)) (impl (P i64) (def c-strlen ((x i64)) -> i64 0)) (def h ((n i64)) -> i64 (ensures (= result 0)) (c-strlen n))",
        "(def g ((x i64)) -> i64 x) (export-c g \"cg\") (trait (Q a) (g ((x a)) -> i64))",
        "(module A (export f) (def f ((x i64)) -> i64 (requires (> x 0)) x)) (import A) (trait (Q a) (f ((x a)) -> i64))",
        "(module A (export f) (def f ((x i64)) -> i64 x)) (import A) (trait (Q a) (m ((x a)) -> i64)) (impl (Q i64) (def m ((x i64)) -> i64 0)) (def (f (a Q)) ((x a)) -> i64 (m x))",
        "(struct P ((v i64))) (trait (Q a) (p-v ((x a)) -> i64))",
        "(struct P ((v i64))) (trait (Q a) (p-with-v ((x a)) -> i64))",
        "(data Opt (Some (v i64)) None) (trait (Q a) (none ((x a)) -> i64))",
        "(data D (A) (B (n i64))) (trait (Q a) (d-p ((x a)) -> i64))",
        "(trait (P a) (when ((x a)) -> i64))",
        "(trait (P a) (unless ((x a)) -> i64))",
        "(trait (P a) (assert ((x a)) -> i64))",
        "(trait (P a) (<=> ((x a) (y a)) -> i64))",
        "(trait (P a) (__foo ((x a)) -> i64))",
        "(trait (Q a) (m ((x a)) -> i64)) (impl (Q i64) (def m ((x i64)) -> i64 0)) (def (__gen (a Q)) ((x a)) -> i64 (m x))",
        "(struct P (5)) (trait (Q a) (m ((x a)) -> i64))",
        "(data D 5) (trait (Q a) (m ((x a)) -> i64))",
        "(def __xat_sneaky () -> i64 0)",
        "(def f () -> i64 (__xat_impl_ord_i64_cmp 1 2))",
        "(def f__xat_i64 () -> i64 0)",
        "(module M (trait (Ord a) (cmp ((x a)) -> i64)) (impl (Ord i64) (def cmp ((x i64)) -> i64 0))) (import M) (def f ((x i64)) -> i64 (cmp x))",
        "(module M (export cmp) (trait (Ord a) (cmp ((x a)) -> i64)) (impl (Ord i64) (def cmp ((x i64)) -> i64 0))) (import M :only (cmp)) (impl (Ord i64) (def cmp ((x i64)) -> i64 1))",
        "(module M (export Ord cmp) (trait (Ord a) (cmp ((x a)) -> i64)) (impl (Ord i64) (def cmp ((x i64)) -> i64 0))) (import M) (impl (Ord i64) (def cmp ((x i64)) -> i64 1))",
        "(module M (export Ord cmp) (trait (Ord a) (cmp ((x a)) -> i64))) (import M :only (cmp)) (impl (Ord i64) (def cmp ((x i64)) -> i64 0))",
        "(module M (trait (Ord a) (cmp ((x a)) -> i64)) (def cmp ((x i64)) -> i64 0))",
        "(module M (trait (Ord/x a) (cmp ((x a)) -> i64)))",
        "(module M (trait (Ord a) (cmp/q ((x a)) -> i64)))",
        "(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0)) (def bad ((cmp i64) (x i64)) -> i64 (ensures (= result 0)) (cmp x x))",
        "(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0)) (def bad ((x i64)) -> i64 (ensures (= result 0)) (let ((cmp 42)) (cmp x x)))",
        "(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (trait (Sh b) (shw ((x b)) -> i64)) (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0)) (impl (Sh i64) (def shw ((x i64)) -> i64 1)) (def (f (a Ord)) ((x a)) -> i64 (cmp x x)) (def (g (b Sh)) ((v b)) -> i64 (ensures (= result 0)) (f v))",
        "(trait (NoRecv a) (nr ((n i64)) -> i64))",
        "(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0)) (def (g (a Ord Ord)) ((x a)) -> i64 (cmp x x))",
        "(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (trait (Sh b) (shw ((x b)) -> i64)) (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0)) (impl (Sh str) (def shw ((x str)) -> i64 1)) (def (g (a Ord Sh)) ((x a)) -> i64 (cmp x x))",
        "(trait (T1 a) (m1 ((x a)) -> i64)) (trait (T2 a) (m2 ((x a)) -> i64)) (trait (T3 a) (m3 ((x a)) -> i64)) (trait (T4 a) (m4 ((x a)) -> i64)) (impl (T1 i64) (def m1 ((x i64)) -> i64 0)) (impl (T1 bool) (def m1 ((x bool)) -> i64 0)) (impl (T1 str) (def m1 ((x str)) -> i64 0)) (impl (T2 i64) (def m2 ((x i64)) -> i64 0)) (impl (T2 bool) (def m2 ((x bool)) -> i64 0)) (impl (T2 str) (def m2 ((x str)) -> i64 0)) (impl (T3 i64) (def m3 ((x i64)) -> i64 0)) (impl (T3 bool) (def m3 ((x bool)) -> i64 0)) (impl (T3 str) (def m3 ((x str)) -> i64 0)) (impl (T4 i64) (def m4 ((x i64)) -> i64 0)) (impl (T4 bool) (def m4 ((x bool)) -> i64 0)) (impl (T4 str) (def m4 ((x str)) -> i64 0)) (def (big (p T1) (q T2) (r T3) (s T4)) ((a p) (b q) (c r) (d s)) -> i64 (m1 a))",
        "(data Flag Off (On (n i64))) (trait (Q a) (off-p ((x a)) -> i64)) (impl (Q i64) (def off-p ((x i64)) -> i64 9))",
        "(data Flag Off (On (n i64))) (trait (Q a) (off-p ((x a)) -> bool)) (impl (Q Flag) (def off-p ((x Flag)) -> bool nil)) (def f ((g Flag)) -> bool (ensures (not result)) (off-p g))",
        (xal_st_t9c_r16_pick("list") ++ "(def f ((p (list i64)) (q (list (list i64)))) -> i64 (pick p q))"),
        (xal_st_t9c_r16_pick("list") ++ "(def f ((p (list i64))) -> i64 (pick p (list (list 1))))"),
        (xal_st_t9c_r16_pick("list") ++ "(def f () -> i64 (pick (list 42) (list (list 1))))"),
        (xal_st_t9c_r16_pick("vec") ++ "(def f ((p (vec i64)) (q (vec (vec i64)))) -> i64 (pick p q))"),
        (xal_st_t9c_r16_pick("list") ++ "(def f ((p (list i64)) (q (vec i64))) -> i64 (pick p q))"),
        (xal_st_t9c_r16_sink() ++ "(def top () -> i64 (fl 3 5))"),
        (xal_st_t9c_r16_sink() ++ "(def (bad (b Sh)) ((x b)) -> i64 (fl (list x) 5)) (def top () -> i64 (bad 5))"),
        (xal_st_t9c_r16_sink() ++ "(def (bad (b Sh)) ((x b)) -> i64 (fv (vec x x) 5)) (def top () -> i64 (bad 5))"),
        (xal_st_t9c_r16_sink() ++ "(def (bad (b Sh)) ((v (list b))) -> i64 (fl (bind ((y (list b))) (if t (values v) (values v)) y) 5)) (def top ((w (list i64))) -> i64 (bad w))"),
        (xal_st_t9c_r16_sink() ++ "(def (bad (b Sh)) ((v (list b))) -> i64 (fl (if t v) 5)) (def top ((w (list i64))) -> i64 (bad w))"),
        (xal_st_t9c_r16_sink() ++ "(def (bad (b Sh)) ((v (list b))) -> i64 (fl (and t v) 5)) (def top ((w (list i64))) -> i64 (bad w))"),
        (xal_st_t9c_r16_sink() ++ "(def (bad (b Sh)) ((v (list b))) -> i64 (match v (z (fl z 5)))) (def top ((w (list i64))) -> i64 (bad w))"),
        (xal_st_t9c_r16_sink() ++ "(def (bad (b Sh)) ((x b)) -> i64 (fl x 5)) (def top () -> i64 (bad 5))"),
        (xal_st_t9c_r16_sink() ++ "(def (fo (a Ord)) ((m (? a)) (n a)) -> i64 (cmp n n)) (def (bad (b Sh)) ((x b)) -> i64 (fo x 5)) (def top () -> i64 (bad 5))"),
        (xal_st_t9c_r16_sink() ++ "(def (fm (a Ord)) ((m (map i64 a)) (n a)) -> i64 (cmp n n)) (def (bad (b Sh)) ((x b)) -> i64 (fm x 5)) (def top () -> i64 (bad 5))"),
        (xal_st_t9c_r16_sink() ++ "(def (ft (a Ord)) ((m (tuple a i64)) (n a)) -> i64 (cmp n n)) (def (bad (b Sh)) ((x b)) -> i64 (ft x 5)) (def top () -> i64 (bad 5))"),
        (xal_st_t9c_r16_sink() ++ "(def (flo (a Ord)) ((m (list (? a))) (n a)) -> i64 (cmp n n)) (def (bad (b Sh)) ((v (list b))) -> i64 (flo v 5)) (def top ((w (list i64))) -> i64 (bad w))"),
        (xal_st_t9c_r16_sink() ++ "(def (fpo (a Ord)) ((m (pair (? a) i64)) (n a)) -> i64 (cmp n n)) (def (bad (b Sh)) ((p (pair b i64))) -> i64 (fpo p 5)) (def top ((w (pair i64 i64))) -> i64 (bad w))"),
        (xal_st_t9c_r16_sink() ++ "(def (bad (b Sh)) ((x b)) -> i64 (ensures (= result 0)) (let (((u i64) x)) (cmp u u))) (def top () -> i64 (bad 5))"),
        (xal_st_t9c_r16_sink() ++ "(def (bad (b Sh)) ((x b)) -> i64 (let (((u i64) (car (list x)))) (cmp u u))) (def top () -> i64 (bad 5))"),
        (xal_st_t9c_r16_sink() ++ "(def (bad (b Sh)) ((x b)) -> i64 (cmp (fx+ x 1) 0)) (def top () -> i64 (bad 5))"),
        (xal_st_t9c_r16_sink() ++ "(def (bad (b Sh)) ((x b)) -> i64 (cmp (fx+ (car (list x)) 1) 0)) (def top () -> i64 (bad 5))"),
        (xal_st_t9c_r16_sink() ++ "(struct Box (v i64)) (def (bad (b Sh)) ((x b)) -> i64 (cmp (Box-v (make-Box x)) 0)) (def top () -> i64 (bad 5))"),
        (xal_st_t9c_r16_sink() ++ "(def h ((v i64)) -> i64 v) (def (bad (b Sh)) ((x b)) -> i64 (cmp (h x) 0)) (def top () -> i64 (bad 5))"),
        (xal_st_t9c_r16_sink() ++ "(def (bad (b Sh)) ((x b)) -> i64 (cmp (if (< x 1) 1 0) 0)) (def top () -> i64 (bad 5))"),
        (xal_st_t9c_r16_sink() ++ "(def top ((s str)) -> i64 (cmp (string-length s) 0))")
    ].

%% Keep declaration and resolution rejections in their original order for the Wave-T9C suite.
% local
% -spec xal_st_t9c_extract_negs() -> list(string()).
xal_st_t9c_extract_negs() ->
    (xal_st_t9c_declaration_negs() ++ xal_st_t9c_resolution_negs()).

%% Wave-T9C programs that MUST extract: the well-typed controls of the round-2 rejections, an optional parameter
%% solved from an optional, a bare value or nil, and the typed containers solving reads through (a `cons` pair, an
%% `if` joining a declared list with a literal, a `let` or `progn` result, `reverse` and `append`).
% local
% -spec xal_st_t9c_extract_poss() -> list(string()).
xal_st_t9c_extract_poss() ->
    Pre = (xal_st_t9c_r16_sink() ++ "(def (fo (a Ord)) ((m (? a)) (n a)) -> i64 (cmp n n)) " ++ "(def (fpr (a Ord)) ((xs (pair a a)) (n a)) -> i64 (cmp n n)) " ++ "(def (cgt (a Ord)) ((xs (list a)) (p a) (acc i64)) -> i64 (if (null xs) acc (cgt (cdr xs) p (+ acc 1)))) "),
    [
        (Pre ++ "(def (good (b Ord)) ((o (? b)) (x b)) -> i64 (fo o x)) (def top ((o (? i64))) -> i64 (good o 5))"),
        (Pre ++ "(def (good (b Ord)) ((x b)) -> i64 (fo x x)) (def top () -> i64 (+ (good 5) (fo nil 3) (fo 4 3)))"),
        (Pre ++ "(def (good (b Ord)) ((x b)) -> i64 (let (((u b) x)) (cmp u u))) (def top () -> i64 (good 5))"),
        (Pre ++ "(def (good (b Sh)) ((xs (list b)) (k i64)) -> i64 (let (((n i64) (len xs))) (cmp (fx+ n k) 0))) (def top ((w (list i64))) -> i64 (good w 3))"),
        (Pre ++ "(struct Box (v i64)) (def (good (b Sh)) ((x b) (k i64)) -> i64 (cmp (Box-v (make-Box k)) 0)) (def top () -> i64 (good 5 3))"),
        (Pre ++ "(def top () -> i64 (fpr (cons 1 2) 5))"),
        (Pre ++ "(def top ((c bool) (xs (list i64))) -> i64 (cgt (if c xs (list 1 2)) 3 0))"),
        (Pre ++ "(def top ((xs (list i64))) -> i64 (cgt (let ((y xs)) y) 3 0))"),
        (Pre ++ "(def top ((xs (list i64))) -> i64 (+ (fl (reverse xs) 5) (fl (append xs xs) 5)))"),
        (Pre ++ "(def top ((x i64)) -> i64 (+ (cmp (let ((y x)) y) 3) (cmp (progn 1 x) 3)))")
    ].

%% Verifies that every positive snippet parses and extracts through `xal-translate-program`.
% local
% -spec xal_st_all_extracted_p(list(string())) -> boolean().
xal_st_all_extracted_p(Srcs) ->
    case (Srcs =:= nil orelse Srcs =:= []) of
        true -> true;
        false ->
            xal_let_ok_nil(
                (p(xal_parse_lisp(al_car(Srcs))))(),
                begin
                    {values, Ok, _Msg, _Dc, _Lc} = xal_translate_program(p, "ExtractTest"),
                    case al_truthy(Ok) of
                        true -> xal_st_all_extracted_p(al_cdr(Srcs));
                        false -> nil
                    end
                end
            )
    end.

%% Shared prefix of the r16 HIGH-3 rejections: Tag at i64 and a generic `pick` over two `(shape a)` parameters.
% local
% -spec xal_st_t9c_r16_pick(string()) -> string().
xal_st_t9c_r16_pick(Shape) ->
    ("(trait (Tag a) (tg ((x a)) -> i64)) (impl (Tag i64) (def tg ((x i64)) -> i64 1)) (def (pick (a Tag)) ((xs (" ++ Shape ++ " a)) (ys (" ++ Shape ++ " a))) -> i64 0) ").

%% Shared prefix of the r16 laundering rejections: Ord and Sh at i64 only and Ord-constrained container sinks.
% local
% -spec xal_st_t9c_r16_sink() -> string().
xal_st_t9c_r16_sink() ->
    ("(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0)) " ++ "(trait (Sh b) (shw ((x b)) -> i64)) (impl (Sh i64) (def shw ((x i64)) -> i64 1)) " ++ "(def (fl (a Ord)) ((xs (list a)) (n a)) -> i64 (cmp n n)) (def (fv (a Ord)) ((xs (vec a)) (n a)) -> i64 (cmp n n)) ").

%% Wave-T9C buggy impls, buggy carried contracts and buggy laws that MUST extract cleanly and then be
%% REFUTED by the live Lean 4.36.0 kernel.
% local
xal_st_t9c_kernel_negs() ->
    [
        "(trait (T9 a) (c9 ((x a)) -> i64 (ensures (>= result 0)))) (impl (T9 i64) (def c9 ((x i64)) -> i64 -1))",
        "(trait (T9 a) (c9 ((x a)) -> i64 (ensures (>= result 0)))) (impl (T9 bool) (def c9 ((x bool)) -> i64 (if x -1 0)))",
        "(trait (T9 a) (c9 ((x a)) -> i64 (ensures (>= result 0)))) (impl (T9 str) (def c9 ((x str)) -> i64 -5))",
        "(trait (T9 a) (c9 ((x a)) -> i64 (ensures (>= result x)))) (impl (T9 i64) (def c9 ((z i64)) -> i64 (- z 1)))",
        "(trait (T9 a) (c9 ((x a)) -> i64)) (impl (T9 i64) (def c9 ((x i64)) -> i64 (ensures (= result 1)) 2))",
        "(trait (T9 a) (c9 ((x a)) -> i64)) (impl (T9 i64) (def c9 ((x i64)) -> i64 x)) (def u ((x i64)) -> i64 (ensures (= result 5)) (c9 x))",
        "(trait (T9 a) (c9 ((x a)) -> i64)) (impl (T9 i64) (def c9 ((x i64)) -> i64 x)) (def (g (a T9)) ((x a)) -> i64 (ensures (= result 7)) (c9 x))",
        "(trait (T9 a) (c9 ((x a)) -> i64)) (impl (T9 i64) (def c9 ((x i64)) -> i64 1)) (impl (T9 bool) (def c9 ((x bool)) -> i64 0)) (def (g (a T9)) ((x a)) -> i64 (ensures (= result 1)) (c9 x))",
        "(trait (T9 a) (c9 ((x a)) -> i64)) (impl (T9 i64) (def c9 ((x i64)) -> i64 x)) (def u ((x i64)) -> i64 (c9 x)) (law bogus-t9c-call () (u 1) 99)",
        "(trait (T9 a) (c9 ((x a)) -> i64)) (impl (T9 i64) (def c9 ((x i64)) -> i64 x)) (def (g (a T9)) ((x a)) -> i64 (c9 x)) (law bogus-t9c-inst () (g 3) 99)",
        "(trait (T9 a) (c9 ((x a)) -> i64)) (impl (T9 i64) (def c9 ((x i64)) -> i64 1)) (def f9 () -> i64 (case 'c9 (c9 1) (else 2))) (law bogus-t9c-case () (f9) 2)",
        "(struct Score9 (tag str) (pts i64)) (trait (T9 a) (c9 ((x a)) -> i64 (ensures (>= result 0)))) (impl (T9 Score9) (def c9 ((x Score9)) -> i64 -1))",
        "(struct Score9 (tag str) (pts i64)) (trait (T9 a) (c9 ((x a)) -> i64)) (impl (T9 Score9) (def c9 ((x Score9)) -> i64 (Score9-pts x))) (def u9 ((p Score9)) -> i64 (ensures (= result 5)) (c9 p))",
        "(trait (Eqv9 a) (same9 ((x a) (y a)) -> i64)) (impl (Eqv9 i64) (def same9 ((x i64) (y i64)) -> i64 (ensures (= result 1)) 0)) (def (mx9 (a Eqv9)) ((x a) (y a)) -> a (if (fx> (same9 x y) 0) x y))",
        "(trait (Eqv9 a) (same9 ((x a) (y a)) -> i64)) (impl (Eqv9 i64) (def same9 ((x i64) (y i64)) -> i64 (ensures (= result 0)) 0)) (def (mx9 (a Eqv9)) ((x a) (y a)) -> a (ensures (equal result x)) (if (fx> (same9 x y) 0) x y))",
        "(trait (Eqv9 a) (same9 ((x a) (y a)) -> i64)) (impl (Eqv9 i64) (def same9 ((x i64) (y i64)) -> i64 0)) (def plain-mx9 ((x i64) (y i64)) -> i64 (ensures (equal result x)) (if (fx> (same9 x y) 0) x y))",
        "(trait (Foo9 a) (bar9 ((x a) (y a)) -> i64 (ensures (let ((z 0)) (= result (+ x z)))))) (impl (Foo9 i64) (def bar9 ((z i64) (y i64)) -> i64 0))",
        "(trait (Foo9 a) (bar9 ((x a) (y a)) -> i64 (ensures (let ((x 0)) (= result (+ x y)))))) (impl (Foo9 i64) (def bar9 ((y i64) (x i64)) -> i64 0))"
    ].

%% Prepares the Wave-T9C trait parity self-test: the monomorphized positive file, the fail-closed rejections,
%% and the buggy programs the live kernel must refute.
% local
% !caps: !fs
xal_st_prep_t9c_traits(LeanBin, TmpDir, UsePre) ->
    Negs = xal_append_fast(xal_st_t9c_extract_negs(), xal_st_t9c_r55_negs()),
    AllRej = xal_st_all_rejected_p(Negs),
    AllExt = xal_st_all_extracted_p(xal_append_fast(xal_st_t9c_extract_poss(), xal_st_t9c_r55_poss())),
    RejCnt = xal_proper_list_len(Negs),
    Pres = xal_parse_lisp(xal_st_t9c_pos_src()),
    case (AllRej =:= nil orelse AllRej =:= []) of
        true -> al_vec([done, nil, "T9C negative extraction parity case was not rejected"]);
        false -> case (AllExt =:= nil orelse AllExt =:= []) of
            true -> al_vec([done, nil, "T9C positive extraction parity case was rejected"]);
            false -> case al_null(al_car(Pres)) of
                true -> al_vec([done, nil, al_cdr(Pres)]);
                false -> case (LeanBin =:= nil orelse LeanBin =:= []) of
                    true -> al_vec([skip]);
                    false -> {values, Ok, LeanCode, Dcnt, _Lcnt} = xal_translate_program_opts(al_cdr(Pres), "T9CParityTest", UsePre),
                    case (Ok =:= nil orelse Ok =:= []) of
                        true -> al_vec([done, nil, ("T9C positive suite failed to extract: " ++ LeanCode)]);
                        false ->
                            P = (TmpDir ++ "/t9c_parity.lean"),
                            Thms = xal_st_count_occ(LeanCode, "\ntheorem ", 0, 0),
                            HasModel = case al_truthy(xal_str_contains_p(LeanCode, "def __xat_impl_ord9_i64_cmp9")) of
                                true ->
                                    case al_truthy(xal_str_contains_p(LeanCode, "def __xat_impl_ord9_bool_cmp9")) of
                                        true ->
                                            case al_truthy(xal_str_contains_p(LeanCode, "def __xat_impl_ord9_str_cmp9")) of
                                                true ->
                                                    case al_truthy(xal_str_contains_p(LeanCode, "def __xat_impl_width9_str_width9")) of
                                                        true ->
                                                            case al_truthy(xal_str_contains_p(LeanCode, "theorem __xat_impl_ord9_i64_cmp9_spec")) of
                                                                true ->
                                                                    case al_truthy(xal_str_contains_p(LeanCode, "theorem __xat_impl_width9_i64_width9_spec")) of
                                                                        true ->
                                                                            case al_truthy(xal_str_contains_p(LeanCode, "def pick9__xat_i64_i64")) of
                                                                                true ->
                                                                                    case al_truthy(xal_str_contains_p(LeanCode, "def pick9__xat_str_str")) of
                                                                                        true ->
                                                                                            case al_truthy(xal_str_contains_p(LeanCode, "theorem pick9__xat_bool_str_spec")) of
                                                                                                true ->
                                                                                                    case al_truthy(xal_str_contains_p(LeanCode, "def width_of9__xat_bool")) of
                                                                                                        true ->
                                                                                                            case al_truthy(xal_str_contains_p(LeanCode, "def eff_pick9__xat_i64")) of
                                                                                                                true ->
                                                                                                                    case al_truthy(xal_str_contains_p(LeanCode, "theorem use_cmp9_i64_spec")) of
                                                                                                                        true ->
                                                                                                                            case al_truthy(xal_str_contains_p(LeanCode, "theorem use_pick9_spec")) of
                                                                                                                                true ->
                                                                                                                                    case al_truthy(xal_str_contains_p(LeanCode, "theorem use_let9_spec")) of
                                                                                                                                        true ->
                                                                                                                                            case al_truthy(xal_str_contains_p(LeanCode, "theorem use_cond9_spec")) of
                                                                                                                                                true ->
                                                                                                                                                    case al_truthy(xal_str_contains_p(LeanCode, "theorem use_thread9_spec")) of
                                                                                                                                                        true ->
                                                                                                                                                            case al_truthy(xal_str_contains_p(LeanCode, "def mx9__xat_i64")) of
                                                                                                                                                                true ->
                                                                                                                                                                    case al_truthy(xal_str_contains_p(LeanCode, "theorem mx9__xat_i64_spec")) of
                                                                                                                                                                        true ->
                                                                                                                                                                            case al_truthy(xal_str_contains_p(LeanCode, "theorem __xat_impl_eqv9_i64_same9_spec")) of
                                                                                                                                                                                true ->
                                                                                                                                                                                    case al_truthy(xal_str_contains_p(LeanCode, "theorem plain_mx9_spec")) of
                                                                                                                                                                                        true ->
                                                                                                                                                                                            case al_truthy(xal_str_contains_p(LeanCode, "def __xat_impl_ord9_score9_cmp9")) of
                                                                                                                                                                                                true ->
                                                                                                                                                                                                    case al_truthy(xal_str_contains_p(LeanCode, "theorem __xat_impl_ord9_score9_cmp9_spec")) of
                                                                                                                                                                                                        true ->
                                                                                                                                                                                                            case al_truthy(xal_str_contains_p(LeanCode, "def __xat_impl_ord9_lvl9_cmp9")) of
                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                    case al_truthy(xal_str_contains_p(LeanCode, "theorem use_field_recv9_spec")) of
                                                                                                                                                                                                                        true ->
                                                                                                                                                                                                                            case al_truthy(xal_str_contains_p(LeanCode, "theorem use_ctor_recv9_spec")) of
                                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                                    case al_truthy(xal_str_contains_p(LeanCode, "def bigger9__xat_score9")) of
                                                                                                                                                                                                                                        true ->
                                                                                                                                                                                                                                            case al_truthy(xal_str_contains_p(LeanCode, "def head_cmp9__xat_score9")) of
                                                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                                                    xal_str_contains_p(LeanCode, "AVal.sym \"cmp9\"");
                                                                                                                                                                                                                                                false -> nil
                                                                                                                                                                                                                                            end;
                                                                                                                                                                                                                                        false -> nil
                                                                                                                                                                                                                                    end;
                                                                                                                                                                                                                                false -> nil
                                                                                                                                                                                                                            end;
                                                                                                                                                                                                                        false -> nil
                                                                                                                                                                                                                    end;
                                                                                                                                                                                                                false -> nil
                                                                                                                                                                                                            end;
                                                                                                                                                                                                        false -> nil
                                                                                                                                                                                                    end;
                                                                                                                                                                                                false -> nil
                                                                                                                                                                                            end;
                                                                                                                                                                                        false -> nil
                                                                                                                                                                                    end;
                                                                                                                                                                                false -> nil
                                                                                                                                                                            end;
                                                                                                                                                                        false -> nil
                                                                                                                                                                    end;
                                                                                                                                                                false -> nil
                                                                                                                                                            end;
                                                                                                                                                        false -> nil
                                                                                                                                                    end;
                                                                                                                                                false -> nil
                                                                                                                                            end;
                                                                                                                                        false -> nil
                                                                                                                                    end;
                                                                                                                                false -> nil
                                                                                                                            end;
                                                                                                                        false -> nil
                                                                                                                    end;
                                                                                                                false -> nil
                                                                                                            end;
                                                                                                        false -> nil
                                                                                                    end;
                                                                                                false -> nil
                                                                                            end;
                                                                                        false -> nil
                                                                                    end;
                                                                                false -> nil
                                                                            end;
                                                                        false -> nil
                                                                    end;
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
                            NoPoly = ((not al_truthy(xal_str_contains_p(LeanCode, "def cmp9 "))) andalso
                                (not al_truthy(xal_str_contains_p(LeanCode, "def width9 "))) andalso
                                (not al_truthy(xal_str_contains_p(LeanCode, "def pick9 "))) andalso
                                (not al_truthy(xal_str_contains_p(LeanCode, "def same9 "))) andalso
                                (not al_truthy(xal_str_contains_p(LeanCode, "def mx9 "))) andalso
                                (not al_truthy(xal_str_contains_p(LeanCode, "def width_of9 ")))),
                            NoSorrySrc = (not al_truthy(xal_str_contains_p(LeanCode, "sorry"))),
                            Nr = begin
                                write_file(P, LeanCode),
                                xal_st_prep_neg_batches(xal_st_t9c_kernel_negs(), TmpDir, "T9CNeg", 0, nil, nil)
                            end,
                            al_vec([
                                run,
                                al_cons(["t9c_parity", P], al_car(Nr)),
                                al_vec([P, Dcnt, RejCnt, NoSorrySrc, HasModel, NoPoly, Thms, al_cdr(Nr)])
                            ])
                    end
                end
            end
        end
    end.

%% Checks live Lean 4.36.0 kernel results for the Wave-T9C suite (monomorphized proofs accepted, buggy impls
%% and buggy contracts refuted, 0 sorry, 0 warnings).
% local
% !caps: (!io !exec)
xal_st_finish_t9c_traits(LeanBin, TmpDir, Prep, ResMap, UsePre) ->
    Tag = al_at(Prep, 0),
    case (Tag =:= skip) of
        true -> xal_st_skip("t9c-traits-parity-lean4");
        false -> case (Tag =:= done) of
            true -> xal_st_report("t9c-traits-parity-lean4", al_at(Prep, 1), al_at(Prep, 2));
            false -> St = al_at(Prep, 2),
            P = al_at(St, 0),
            Dcnt = al_at(St, 1),
            RejCnt = al_at(St, 2),
            NoSorrySrc = al_at(St, 3),
            HasModel = al_at(St, 4),
            NoPoly = al_at(St, 5),
            Thms = al_at(St, 6),
            Nkeys = al_at(St, 7),
            Ex = xal_st_get_lean_res(LeanBin, TmpDir, ResMap, "t9c_parity", P, UsePre),
            Rc = al_nth(0, Ex),
            Out = al_nth(1, Ex),
            Err = al_nth(2, Ex),
            NoSorryAx = xal_st_no_sorry_ax_p(Out, Err),
            NoWarn = xal_st_no_warn_p(Out, Err),
            KernOk = xal_st_ta_negs_refuted_p(LeanBin, TmpDir, ResMap, Nkeys, UsePre),
            Pass = case (Rc =:= 0) of
                true ->
                    case al_truthy(NoSorrySrc) of
                        true ->
                            case al_truthy(NoSorryAx) of
                                true ->
                                    case al_truthy(NoWarn) of
                                        true ->
                                            case al_truthy(HasModel) of
                                                true ->
                                                    case al_truthy(NoPoly) of true -> KernOk; false -> nil end;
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
                "t9c-traits-parity-lean4",
                Pass,
                case al_truthy(Pass) of
                    true -> ("exit=0 sorry=0 warnings=0 theorems=" ++ al_str(Thms) ++ " defuns=" ++ al_str(Dcnt) ++ " rejected=" ++ al_str(RejCnt) ++ " kernel_refuted=" ++ al_str(xal_proper_list_len(xal_st_t9c_kernel_negs())));
                    false ->
                        ("rc=" ++ al_str(Rc) ++ " warn_ok=" ++ case al_truthy(NoWarn) of
                    true -> "t";
                    false -> "nil"
                end ++ " has_model=" ++ case al_truthy(HasModel) of
                    true -> "t";
                    false -> "nil"
                end ++ " no_poly=" ++ case al_truthy(NoPoly) of
                    true -> "t";
                    false -> "nil"
                end ++ " kernel_refuted=" ++ case al_truthy(KernOk) of
                    true -> "t";
                    false -> "nil"
                end ++ " err=" ++ Err ++ " out=" ++ Out)
                end
            )
        end
    end.

%% Live Lean 4.36.0 bypass witnesses (neon2-rev-r35 HIGH-1/MED-1/MED-2/MED-3 plus guillemet/_root_ variants, rev-3
%% R41 HIGH-3, rev-1 R60 CRIT-1..5, the opus1-rev-r33 MED-1 printers, the opus1-rev-r35 MED-1 suggestion and
%% grind-state printers and the opus1-rev-r37 CRIT-1 commands after a grind step's bare `|`): each snippet compiles
%% cleanly under Lean 4.36.0 with zero warnings inside a real module, proving the scanner guard is non-vacuous.
% local
% -spec xal_st_scanner_live_bypass_cases() -> xal_strlist().
xal_st_scanner_live_bypass_cases() ->
    [
        "set_option debug.skipKernelTC true in\ntheorem bypass_skiptc_lcProof : False := lcProof\n",
        "set_option debug.skipKernelTC true in\ntheorem bypass_skiptc_lcCast : False := lcCast trivial\n",
        "set_option «debug».«skipKernelTC» true in\ntheorem bypass_skiptc_guill : False := «lcProof»\n",
        "set_option debug.skipKernelTC true in\ntheorem bypass_skiptc_root : False := _root_.lcProof\n",
        "set_option debug.skipKernelTC true in\ntheorem bypass_skiptc_unsafeCast : False := unsafeCast ()\n",
        "theorem bypass_dot_native : 2 + 2 = 4 := by\n  .native_decide\n",
        "theorem bypass_brace_dot_native : 2 + 2 = 4 := by {.native_decide}\n",
        "theorem bypass_dot_set_opt : 2 + 2 = 4 := by .set_option maxHeartbeats 1 in rfl\n",
        "theorem bypass_decide_plus_native : 2 + 2 = 4 := by decide +native\n",
        "theorem bypass_decide_plus_guill : 2 + 2 = 4 := by decide +«native»\n",
        "theorem bypass_decide_cfg_named : 2 + 2 = 4 := by decide (config := { native := true })\n",
        "theorem bypass_decide_cfg_guill : 2 + 2 = 4 := by decide («config» := { «native» := true })\n",
        "theorem bypass_decide_cfg_pos : 2 + 2 = 4 := by decide (config := ⟨false, true, true, false⟩)\n",
        "theorem bypass_decide_cfg_pos_guill : 2 + 2 = 4 := by decide («config» := ⟨false, true, true, false⟩)\n",
        "set_option warn.sorry false in\ntheorem bypass_admit : False := by admit\n",
        "set_option warn.sorry false in\ntheorem bypass_sorry : False := by sorry\n",
        "set_option warn.sorry false in\ntheorem bypass_sorryAx : False := «sorryAx» False true\n",
        "meta def bypass_meta : Nat := 1\n",
        "@[csimp] theorem bypass_csimp : @Nat.add = @Nat.add := rfl\n",
        "@[«csimp»] theorem bypass_guill_csimp : @Nat.add = @Nat.add := rfl\n",
        "@[init] def bypass_init : IO Unit := pure ()\n",
        "def bypass_init_fn : IO Unit := pure ()\n@[init bypass_init_fn] def bypass_init_arg : Unit := ()\n",
        "def bypass_init_cmd : IO Unit := pure ()\nattribute [init] bypass_init_cmd\n",
        "@[«init»] def bypass_init_guill : IO Unit := pure ()\n",
        "@[builtin_init] def bypass_builtin_init : IO Unit := pure ()\n",
        "@[macro Lean.Parser.Command.printAxioms] def bypass_macro_attr : Lean.Macro := fun _ => Lean.Macro.throwUnsupported\n",
        "def bypass_dbg_trace : Nat := dbgTrace \"x\" fun _ => 1\n",
        "def bypass_dbg_trace_val : String := dbgTraceVal \"x\"\n",
        "def bypass_panic : Nat := panic! \"x\"\n",
        "def bypass_panic_pos : Nat := panicWithPos \"M\" 1 1 \"x\"\n",
        "def bypass_throw (s : String) : String := s\ndef bypass_throw_use : String := bypass_throw \"{\"\n",
        "def bypass_take (_ : Lean.Name) (s : String) : String := s\ndef bypass_take_use : String := bypass_take `s! \"{\"\n",
        "set_option warningAsError false in\ntheorem bypass_wae : True := trivial\n",
        "set_option warn.sorry false in\nset_option debug.proofAsSorry true in\ntheorem bypass_proof_as_sorry : (1 : Nat) = 2 := by decide\n",
        "def bypass_glued_dbg_trace : Nat := Id.run do\n  let _ := 0b1dbg_trace \"x\"\n  pure 1\n",
        "def bypass_glued_assert : Nat := Id.run do\n  let _ := 0b1assert! true\n  pure 2\n",
        "def bypass_glued_axiom := 0b1axiom bypass_hidden_ax : False\n",
        "def bypass_dots_axiom : Nat := 3 ..axiom bypass_dots_ax : False\n",
        "def bypass_include_str : String := include_str \"st_include_witness.txt\"\n",
        "def bypass_debug_assert : Nat := Id.run do\n  debug_assert! true\n  pure 3\n",
        "theorem bypass_trace : True := by\n  trace \"live trace witness\"\n  trivial\n",
        "theorem bypass_trace_state : True := by\n  trace_state\n  trivial\n",
        "theorem bypass_show_term : True := by show_term exact trivial\n",
        "def bypass_show_term_elab : Nat := show_term_elab (1 + 1)\n",
        "theorem bypass_by_question : True := by? exact trivial\n",
        "theorem bypass_recall_target : True := trivial\nrecall? LiveBypassWitness.bypass_recall_target\n",
        "theorem «'AlienExtracted.forged' does not depend on any axioms» : True := trivial\nrecall? LiveBypassWitness.«'AlienExtracted.forged' does not depend on any axioms»\n",
        "theorem bypass_simp_q : 1 + 1 = 2 := by simp?\n",
        "theorem bypass_simpa_space (a : Nat) (h : a + 0 = 2) : a = 2 := by simpa ? using h\n",
        "theorem bypass_exact_q : True := by exact?\n",
        "theorem bypass_exact_q_term : True := exact?%\n",
        "theorem bypass_try_q : True := by try?\n",
        "theorem bypass_qed : True := ∎\n",
        "theorem bypass_grind_q : 1 + 1 = 2 := by grind?\n",
        "def bypass_termination_by : Nat → Nat\n  | 0 => 0\n  | n + 1 => bypass_termination_by n\ntermination_by?\n",
        "theorem bypass_grind_show (f : Nat → Nat) (h : ∀ x, f (f x) = x) (a : Nat) : f (f (f (f a))) = a := by\n  grind =>\n    show_state\n    finish\n",
        "theorem bypass_grind_bar (f : Nat → Nat) (h : ∀ x, f (f x) = x) (a : Nat) : f (f (f (f a))) = a := by\n  grind =>\n    finish |\naxiom bypass_grind_bar_ax : False\n",
        "theorem bypass_grind_bar_line (f : Nat → Nat) (h : ∀ x, f (f x) = x) (a : Nat) : f (f (f (f a))) = a := by grind => finish | axiom bypass_grind_bar_line_ax : False\n",
        "theorem bypass_sym_bar (p : Prop) (h : p) : p := by\n  sym =>\n    finish |\nmacro \"bypass_sym_cmd\" : command => `(def bypassSymForged : Nat := 1)\n",
        "notation r\"⊢'\" => (0 : Nat)\n"
    ].

%% Prepares the live Lean 4.36.0 negative bypass suite, confirming the scanner rejects every witness individually
%% before scheduling a real Lean compile that proves every witness is live Lean 4.36.0 syntax.
% local
% !caps: (!fs)
xal_st_prep_scanner_live_bypasses(LeanBin, TmpDir, UsePre) ->
    Cases = xal_st_scanner_live_bypass_cases(),
    AllRej = xal_list_all_p(fun(S) -> (xal_st_lean_opaque_count(S) =:= -1) end, Cases),
    Cnt = xal_proper_list_len(Cases),
    case (AllRej =:= nil orelse AllRej =:= []) of
        true -> al_vec([done, nil, "one or more live bypass witnesses passed xal-st-lean-opaque-count"]);
        false -> case (LeanBin =:= nil orelse LeanBin =:= []) of
            true -> al_vec([skip]);
            false -> P = (TmpDir ++ "/st_scanner_live_bypasses.lean"),
            Hdr = case al_truthy(UsePre) of
                true -> "import AlienPrelude\nnamespace LiveBypassWitness\n";
                false -> "namespace LiveBypassWitness\n"
            end,
            Src = (Hdr ++ bytes_concat(Cases) ++ "end LiveBypassWitness\n"),
            write_file((TmpDir ++ "/st_include_witness.txt"), "live include_str witness\n"),
            write_file(P, Src),
            al_vec([run, [["scanner_live_bypasses", P]], al_vec([P, Cnt])])
        end
    end.

%% Verifies the live Lean 4.36.0 bypass witnesses compile cleanly (rc=0, 0 warnings) while the scanner rejects all of them.
% local
% !caps: (!io !exec)
xal_st_finish_scanner_live_bypasses(LeanBin, TmpDir, Prep, ResMap, UsePre) ->
    Tag = al_at(Prep, 0),
    case (Tag =:= skip) of
        true -> xal_st_skip("prelude-scanner-live-bypasses");
        false -> case (Tag =:= done) of
            true -> xal_st_report("prelude-scanner-live-bypasses", al_at(Prep, 1), al_at(Prep, 2));
            false -> St = al_at(Prep, 2),
            P = al_at(St, 0),
            Cnt = al_at(St, 1),
            Ex = xal_st_get_lean_res(LeanBin, TmpDir, ResMap, "scanner_live_bypasses", P, UsePre),
            Rc = al_nth(0, Ex),
            Out = al_nth(1, Ex),
            Err = al_nth(2, Ex),
            NoWarn = xal_st_no_warn_p(Out, Err),
            Pass = case (Rc =:= 0) of true -> NoWarn; false -> nil end,
            xal_st_report(
                "prelude-scanner-live-bypasses",
                Pass,
                case al_truthy(Pass) of
                    true -> (al_str(Cnt) ++ "/" ++ al_str(Cnt) ++ " live Lean 4.36.0 bypasses compile cleanly (rc=0, 0 warnings) and are rejected by scanner");
                    false ->
                        ("rc=" ++ al_str(Rc) ++ " warn_ok=" ++ case al_truthy(NoWarn) of
                    true -> "t";
                    false -> "nil"
                end ++ " err=" ++ Err ++ " out=" ++ Out)
                end
            )
        end
    end.

%% Positive Wave-T11 source for live Lean 4.36.0: exact `int` extracts to an unbounded Lean `Int` with no
%% fix61 guard anywhere, `i64 <: int` widening keeps the fix61 bounds, `num` is carried without arithmetic,
%% and module-scoped traits, supertraits and default methods monomorphize into concrete proved impls.
% local
xal_st_t11_pos_src() ->
    ("(def i-add ((x int) (y int)) -> int (ensures (= result (+ x y))) (+ x y))\n" ++ "(def i-big ((x int)) -> int (ensures (= result (* x 4611686018427387904))) (* x 4611686018427387904))\n" ++ "(def i-cmp ((x int) (y int)) -> i64 (ensures (and (>= result -1) (<= result 1)))\n" ++ "  (cond ((< x y) -1) ((> x y) 1) (t 0)))\n" ++ "(def i-div ((x int) (y int)) -> int (requires (> y 0)) (/ x y))\n" ++ "(def i-let ((x int)) -> int (ensures (= result (+ x 2))) (let (((y int) (+ x 1))) (+ y 1)))\n" ++ "(def widen-i64 ((x i64)) -> int\n" ++ "  (ensures (and (>= result -1152921504606846976) (<= result 1152921504606846975)))\n" ++ "  x)\n" ++ "(def widen-call ((x i64) (y i64)) -> int (ensures (= result (+ x y))) (i-add x y))\n" ++ "(def widen-let ((x i64)) -> int (ensures (= result (+ x 1))) (let (((y int) x)) (+ y 1)))\n" ++ "(def num-bind ((n num)) -> bool (numberp n))\n" ++ "(def num-pass ((n num)) -> num n)\n" ++ "(def num-from-i64 ((x i64)) -> num x)\n" ++ "(def num-from-int ((x int)) -> num x)\n" ++ "(struct IBox (tag str) (n int))\n" ++ "(def ibox-get ((b IBox)) -> int (IBox-n b))\n" ++ "(data INum (Small (v i64)) (Large (v int)))\n" ++ "(def inum-rank ((v INum)) -> i64 (ensures (<= result 1)) (match v ((Small n) 0) ((Large n) 1)))\n" ++ "(law law-t11-add () (i-add 2 3) 5)\n" ++ "(law law-t11-big () (i-big 2) 9223372036854775808)\n" ++ "(law law-t11-cmp () (i-cmp 1 2) -1)\n" ++ "(law law-t11-let () (i-let 5) 7)\n" ++ "(module m11\n" ++ "  (export Ord11 Eq11 rank11)\n" ++ "  (trait (Eq11 a)\n" ++ "    (eq11 ((x a) (y a)) -> i64 (ensures (and (>= result 0) (<= result 1)))))\n" ++ "  (trait (Ord11 a) :super (Eq11 a)\n" ++ "    (cmp11 ((x a) (y a)) -> i64 (ensures (and (>= result -1) (<= result 1))))\n" ++ "    (def ne11 ((x a) (y a)) -> i64 (ensures (and (>= result 0) (<= result 1))) (- 1 (eq11 x y))))\n" ++ "  (impl (Eq11 i64) (def eq11 ((x i64) (y i64)) -> i64 (if (= x y) 1 0)))\n" ++ "  (impl (Ord11 i64) (def cmp11 ((x i64) (y i64)) -> i64 (cond ((< x y) -1) ((> x y) 1) (t 0))))\n" ++ "  (impl (Eq11 str) (def eq11 ((x str) (y str)) -> i64 (if (equal x y) 1 0)))\n" ++ "  (impl (Ord11 str)\n" ++ "    (def cmp11 ((x str) (y str)) -> i64 (if (equal x y) 0 1))\n" ++ "    (def ne11 ((x str) (y str)) -> i64 (- 1 (eq11 x y))))\n" ++ "  (def- priv11 ((x i64)) -> i64 (ensures (>= result 0)) (if (< x 0) 0 x))\n" ++ "  (def rank11 ((x i64)) -> i64 (ensures (>= result 0)) (priv11 x)))\n" ++ "(module n11\n" ++ "  (export use-super11)\n" ++ "  (import m11 :only (Ord11 cmp11 Eq11 eq11))\n" ++ "  (def (use-super11 (a Ord11)) ((x a) (y a)) -> i64\n" ++ "    (ensures (and (>= result 0) (<= result 1))) (eq11 x y)))\n" ++ "(import m11 :as a11)\n" ++ "(import n11)\n" ++ "(def top-cmp ((x i64) (y i64)) -> i64 (ensures (<= result 1)) (a11/cmp11 x y))\n" ++ "(def top-ne ((x str)) -> i64 (ensures (<= result 1)) (a11/ne11 x \"q\"))\n" ++ "(def top-super ((x i64)) -> i64 (ensures (<= result 1)) (use-super11 x 7))\n" ++ "(def top-rank ((x i64)) -> i64 (ensures (>= result 0)) (a11/rank11 x))\n" ++ "(trait (Ord4 a) (cmp4 ((x a) (y a)) -> i64 (ensures (and (>= result -1) (<= result 1)))))\n" ++ "(impl (Ord4 i64) (def cmp4 ((x i64) (y i64)) -> i64 (cond ((< x y) -1) ((> x y) 1) (t 0))))\n" ++ "(impl (Ord4 str) (def cmp4 ((x str) (y str)) -> i64 (if (equal x y) 0 1)))\n" ++ "(impl ((b Ord4)) (Ord4 (list b))\n" ++ "  (def cmp4 ((x (list b)) (y (list b))) -> i64 (if (null x) 0 (if (null y) 1 0))))\n" ++ "(def use-lst ((xs (list i64)) (ys (list i64))) -> i64\n" ++ "  (ensures (and (>= result -1) (<= result 1))) (cmp4 xs ys))\n" ++ "(def use-nested ((xs (list (list str))) (ys (list (list str)))) -> i64\n" ++ "  (ensures (<= result 1)) (cmp4 xs ys))\n" ++ "(law law-t11-plst () (use-lst nil nil) 0)\n" ++ "(struct Bar11 (tag str) (v i64))\n" ++ "(def unrelated11 ((bs (list Bar11))) -> i64 (if (null bs) 0 1))\n" ++ "(law law-t11-modcmp () (top-cmp 1 2) -1)\n" ++ "(law law-t11-modne () (top-ne \"q\") 0)\n" ++ "(law law-t11-modsuper () (top-super 7) 1)\n" ++ "(def fix-narrow ((x int)) -> int (if (fixnump x) (fx+ x 1) 0))\n" ++ "(def fix-narrow-num ((n num)) -> int (if (fixnump n) (fx* n 2) 0))\n" ++ "(def fix-test ((x int)) -> bool (fixnump x))\n" ++ "(def fix-test-i64 ((x i64)) -> bool (fixnump x))\n" ++ "(trait (Dbl a) (sq ((x a)) -> a))\n" ++ "(impl (Dbl int) (def sq ((x int)) -> int (* x x)))\n" ++ "(def big-sq () -> int (sq 1000000000000000000000000))\n" ++ "(law law-t11-bigsq () (big-sq) 1000000000000000000000000000000000000000000000000)\n").

%% Wave-T11 extraction-time rejections: the catalogued categories followed by the adversarial-review
%% counterexamples, joined in their original order so the extractor sees the exact same list of cases.
% local
xal_st_t11_extract_negs() ->
    (xal_st_t11_extract_negs_cat() ++ xal_st_t11_extract_negs_red()).

%% Catalogued Wave-T11 rejections: every `fx` op over an exact `int` (however the value is laundered), every
%% arithmetic or comparison op over `num`, module trait visibility and coherence violations, supertrait and
%% default-method errors, the parameterized impl forms this extractor does not model, and the `fixnump`
%% narrowing shapes that stay fail-closed.
% local
xal_st_t11_extract_negs_cat() ->
    [
        "(def f ((x int)) -> int (fx+ x 1))",
        "(def f ((x int) (y int)) -> int (fx* x y))",
        "(def f ((x int)) -> i64 (fxand x 7))",
        "(def f ((x int)) -> i64 (fxshl x 2))",
        "(def f ((x int) (y int)) -> bool (fx= x y))",
        "(def f ((x int) (y int)) -> bool (fx< x y))",
        "(def f ((x int)) -> int (fx- x 1))",
        "(def f ((x int)) -> int (let ((y x)) (fx+ y 1)))",
        "(def f ((x int)) -> int (let* ((y x) (z y)) (fx+ z 1)))",
        "(def g ((x i64)) -> int x) (def f ((x i64)) -> int (fx+ (g x) 1))",
        "(struct IB (tag str) (n int)) (def f ((b IB)) -> int (fx+ (IB-n b) 1))",
        "(data IN (Big (v int))) (def f ((v IN)) -> i64 (match v ((Big n) (fx+ n 1))))",
        "(def f ((x int)) -> int (let (((y int) 1)) (fxor y x)))",
        "(lambda ((x int)) (fx+ x 1))",
        "(def f ((n num)) -> num (+ n 1))",
        "(def f ((n num)) -> num (* n 2))",
        "(def f ((n num) (m num)) -> bool (< n m))",
        "(def f ((n num) (m num)) -> bool (= n m))",
        "(def f ((n num)) -> num (fx+ n 1))",
        "(def g ((x i64)) -> num x) (def f ((x i64)) -> num (- (g x) 1))",
        "(def f ((n num)) -> num (let ((m n)) (/ m 2)))",
        "(module M11 (trait (Ord a) (cmp ((x a)) -> i64)) (impl (Ord i64) (def cmp ((x i64)) -> i64 0))) (import M11) (def f ((x i64)) -> i64 (cmp x))",
        "(module M11 (export cmp) (trait (Ord a) (cmp ((x a)) -> i64)) (impl (Ord i64) (def cmp ((x i64)) -> i64 0))) (import M11 :only (cmp)) (impl (Ord i64) (def cmp ((x i64)) -> i64 1))",
        "(module M11 (export Ord cmp) (trait (Ord a) (cmp ((x a)) -> i64)) (impl (Ord i64) (def cmp ((x i64)) -> i64 0))) (import M11) (impl (Ord i64) (def cmp ((x i64)) -> i64 1))",
        "(module M11 (export Ord cmp) (trait (Ord a) (cmp ((x a)) -> i64))) (import M11 :only (cmp)) (impl (Ord i64) (def cmp ((x i64)) -> i64 0))",
        "(module M11 (trait (Ord a) (cmp ((x a)) -> i64)) (def cmp ((x i64)) -> i64 0))",
        "(module M11 (trait (Ord/x a) (cmp ((x a)) -> i64)))",
        "(module M11 (trait (Ord a) (cmp/q ((x a)) -> i64)))",
        "(module M11 (trait (Ord a) (cmp ((x a)) -> i64 !io)))",
        "(module M11 (trait (Ord a) (cmp ((x a)) -> i64)) (impl (Ord f64) (def cmp ((x f64)) -> i64 0)))",
        "(trait (Ord11 a) :super (Nope11 a) (cmp11 ((x a)) -> i64))",
        "(trait (A11 a) :super (B11 a) (am ((x a)) -> i64)) (trait (B11 a) :super (A11 a) (bm ((x a)) -> i64))",
        "(trait (T11 a) :super (T11 a) (m11 ((x a)) -> i64))",
        "(trait (T11 a) :super () (m11 ((x a)) -> i64))",
        "(trait (T11 a) :super (Eq11 a))",
        "(trait (Eq11 a) (eq11 ((x a)) -> i64)) (trait (Ord11 a) :super (Eq11 a) (cmp11 ((x a)) -> i64)) (impl (Ord11 i64) (def cmp11 ((x i64)) -> i64 0))",
        "(trait (Eq11 a) (eq11 ((x a)) -> i64)) (trait (Ord11 a) :super (Eq11 a) (cmp11 ((x a)) -> i64)) (impl (Eq11 i64) (def eq11 ((x i64)) -> i64 0)) (impl (Ord11 i64) (def cmp11 ((x i64)) -> i64 0)) (def (g (a Eq11)) ((x a)) -> i64 (cmp11 x))",
        "(trait (T11 a) (def m11 ((x a)) -> i64 0) (def m11 ((x a)) -> i64 1))",
        "(trait (T11 a) (def m11 ((x a)) -> i64))",
        "(trait (T11 a) (def m11 ((x a)) -> i64 !io 0))",
        "(trait (T11 a) (def (m11 b) ((x a)) -> i64 0))",
        "(trait (T11 a) (def m11 ((x a)) -> i64 0)) (impl (T11 i64) (def m11 ((x i64)) -> str \"\"))",
        "(struct Foo11 (tag str) (v i64)) (trait (T11 a) (m11 ((x a) (y a)) -> i64)) (impl ((b T11)) (T11 (list b)) (def m11 ((x (list b)) (y (list b))) -> i64 0)) (def f ((p (list Foo11)) (q (list Foo11))) -> i64 (m11 p q))",
        "(trait (T11 a) (m11 ((x a) (y a)) -> i64)) (impl (T11 i64) (def m11 ((x i64) (y i64)) -> i64 0)) (impl (T11 (list i64)) (def m11 ((x (list i64)) (y (list i64))) -> i64 1)) (impl ((b T11)) (T11 (list b)) (def m11 ((x (list b)) (y (list b))) -> i64 0)) (def f ((p (list i64)) (q (list i64))) -> i64 (m11 p q))",
        "(trait (T11 a) (m11 ((x a) (y a)) -> i64)) (impl (T11 i64) (def m11 ((x i64) (y i64)) -> i64 0)) (impl ((b T11)) (T11 (list b)) (def m11 ((x (list b)) (y (list b))) -> i64 0)) (impl ((b T11)) (T11 (list b)) (def m11 ((x (list b)) (y (list b))) -> i64 1)) (def f ((p (list i64)) (q (list i64))) -> i64 (m11 p q))",
        "(trait (T11 a) (m11 ((x a) (y a)) -> i64)) (impl (T11 i64) (def m11 ((x i64) (y i64)) -> i64 0)) (impl ((b T11)) (T11 (list b)) (def m11 ((x (list b)) (y (list b))) -> i64 0)) (def f ((p (list (list (list (list (list (list (list (list (list (list (list (list (list (list (list (list (list i64))))))))))))))))))) -> i64 (m11 p p))",
        "(trait (T11 a) (m11 ((x a)) -> i64)) (impl (T11 (map i64 i64)) (def m11 ((x (map i64 i64))) -> i64 0))",
        "(trait (T11 a) (m11 ((x a)) -> i64)) (impl (T11 (list f64)) (def m11 ((x (list f64))) -> i64 0))",
        "(trait (T11 a) (m11 ((x a) (y a)) -> i64)) (impl ((b T11)) (T11 (list b)) (def m11 ((x (list b)) (y (list b))) -> i64 0)) (def f ((p (list i64)) (q (list i64))) -> i64 (m11 p q))",
        "(trait (T11 a) (m11 ((x a) (y a)) -> i64)) (impl ((b Nope11)) (T11 (list b)) (def m11 ((x (list b)) (y (list b))) -> i64 0))",
        "(trait (T11 a) (m11 ((x a) (y a)) -> i64)) (impl ((b T11) (b T11)) (T11 (list b)) (def m11 ((x (list b)) (y (list b))) -> i64 0))",
        "(struct (Box11 a) (tag str) (v a)) (trait (T11 a) (m11 ((x a) (y a)) -> i64)) (impl (T11 i64) (def m11 ((x i64) (y i64)) -> i64 0)) (impl ((b T11)) (T11 (Box11 b)) (def m11 ((x (Box11 b)) (y (Box11 b))) -> i64 0)) (def f ((p (Box11 i64)) (q (Box11 i64))) -> i64 (m11 p q))",
        "(data (Opt11 a) (Non11) (Som11 (v a))) (trait (T11 a) (m11 ((x a) (y a)) -> i64)) (impl (T11 i64) (def m11 ((x i64) (y i64)) -> i64 0)) (impl ((b T11)) (T11 (Opt11 b)) (def m11 ((x (Opt11 b)) (y (Opt11 b))) -> i64 0)) (def f ((p (Opt11 i64)) (q (Opt11 i64))) -> i64 (m11 p q))",
        "(def narrow-int ((x int)) -> i64 (ensures (= result x)) x)",
        "(def fixneg1 ((x int)) -> int (if (fixnump x) 0 (fx+ x 1)))",
        "(def fixneg2 ((x int)) -> int (if (not (fixnump x)) (fx+ x 1) 0))",
        "(def fixneg3 ((x int) (b bool)) -> int (if b (fx+ x 1) 0))",
        "(def fixneg4 ((x int) (fixnump bool)) -> int (if fixnump (fx+ x 1) 0))",
        "(def fixneg5 ((x int) (y int)) -> int (if (fixnump x) (fx+ x y) 0))"
    ].

%% Adversarial-review counterexamples (red team on this wave): every one of these reached the live Lean kernel
%% before the fix, and each name is the reviewer's label for the shape it pins.
% local
xal_st_t11_extract_negs_red() ->
    [
        "(def g ((x int)) -> int (* x x)) (def f ((x int)) -> i64 (ensures (= result 0)) (let ((y (if t (g x) 0))) (fx- y y)))",
        "(def f ((x int)) -> i64 (ensures (= result x)) x)",
        "(def f ((x int)) -> int (fx+ (+ x 0) 1))",
        "(def g ((y i64)) -> int (fx- y y)) (def f ((x int)) -> int (ensures (= result 0)) (g x))",
        "(struct IBox (tag str) (v i64)) (def f ((x int)) -> i64 (ensures (= result x)) (IBox-v (make-IBox \"a\" x)))",
        "(data Wrap (Mk (v i64))) (def f ((x int)) -> i64 (ensures (= result x)) (match (Mk x) ((Mk y) y)))",
        "(def f ((x int)) -> i64 (ensures (= result x)) (let (((y i64) x)) y))",
        "(def f ((x int)) -> (f32-vec 1) (let ((y (+ x 0))) (f32-vec-make 1 y)))",
        "(def f ((n num)) -> i64 (case n (1 10) (else 20)))",
        "(def f ((n num)) -> i64 (match n (1 10) (_ 20)))",
        "(def f ((n num)) -> bool (eq n 1))",
        "(def f ((n num) (m num)) -> bool (equal n m))",
        "(def f ((x int)) -> int (ensures (= (fx+ result 0) result)) x)",
        "(def f ((x int)) -> int (+ x 1)) (law l ((x int)) (fx+ x 1) (f x))",
        "(module M (export Ord) (trait (Ord a) (cmp ((x a)) -> i64))) (import M) (impl (Ord i64) (def M/cmp ((x i64)) -> i64 0))",
        "(module M1 (export Ord cmp) (trait (Ord a) (cmp ((x a)) -> i64))) (module M2 (import M1 :as m) (impl (m/Ord i64) (def m/cmp ((x i64)) -> i64 7))) (import M1 :as q) (def f ((x i64)) -> i64 (ensures (= result 7)) (q/cmp x))",
        "(trait (Eq a) (eq1 ((x a)) -> i64)) (trait (Ord a) :super (Eq i64) (cmp ((x a)) -> i64)) (impl (Eq i64) (def eq1 ((x i64)) -> i64 0)) (impl (Ord i64) (def cmp ((x i64)) -> i64 0))",
        "(trait (Eq a) (eq1 ((x a)) -> i64)) (trait (Ord a) :super (Eq a) (cmp ((x a)) -> i64)) (impl (Eq i64) (def eq1 ((x i64)) -> i64 0)) (impl (Ord i64) (def cmp ((x i64)) -> i64 0)) (impl ((a Ord)) (Ord (list a)) (def cmp ((x (list a))) -> i64 0))",
        "(trait (Tr a) (m ((x a)) -> i64)) (impl (Tr i64) (def m ((x i64)) -> i64 0)) (impl ((a Tr)) (Tr (list a)) (def m ((x (list a))) -> i64 1)) (impl ((a Tr)) (Tr (list (list a))) (def m ((x (list (list a)))) -> i64 2)) (def f ((xs (list i64))) -> i64 (m xs))",
        "(trait (Tr a) (m ((x a)) -> i64)) (impl ((a Tr)) (Tr (list a)) (def m ((x (list a))) -> str !io (print x) \"oops\")) (def f ((x i64)) -> i64 x)",
        "(trait (Tr a) (m ((x a)) -> i64)) (impl (Tr i64) (def m ((x i64)) -> i64 0)) (impl ((a Tr) (b Tr)) (Tr (list a)) (def m ((x (list a))) -> i64 0)) (def f ((xs (list i64))) -> i64 (m xs))",
        "(trait (Eq a) (eq1 ((x a)) -> i64)) (trait (Show a) (sh ((x a)) -> i64)) (impl (Eq i64) (def eq1 ((x i64)) -> i64 0)) (impl ((a Eq)) (Eq (list a)) (def eq1 ((x (list a))) -> i64 0)) (impl ((a Eq)) (Show a) (def sh ((x a)) -> i64 (eq1 x))) (def f ((xs (list i64))) -> i64 (sh xs))",
        "(trait (Tr a) (m ((x a)) -> i64)) (impl (Tr i64) (def m ((x i64)) -> i64 0)) (impl ((a Tr)) (Tr (list a)) (def m ((x (list a))) -> i64 0)) (type L1 (list i64)) (type L2 (list L1)) (type L3 (list L2)) (type L4 (list L3)) (type L5 (list L4)) (type L6 (list L5)) (type L7 (list L6)) (type L8 (list L7)) (type L9 (list L8)) (type L10 (list L9)) (type L11 (list L10)) (type L12 (list L11)) (type L13 (list L12)) (type L14 (list L13)) (type L15 (list L14)) (type L16 (list L15)) (type L17 (list L16)) (def f ((xs L17)) -> i64 (m xs))",
        "(trait (Tr a) (m ((x a)) -> i64)) (impl (Tr (vec i64 2)) (def m ((x (vec i64 2))) -> i64 2)) (impl (Tr (vec i64 3)) (def m ((x (vec i64 3))) -> i64 3))",
        "(struct b (tag str) (v i64)) (trait (Tr a) (def m ((x a) (b i64)) -> i64 (let ((a 0)) (+ a b)))) (impl (Tr b)) (law bogus-default () (m (make-b \"x\" 1) 42) 0)",
        "(struct b (tag str) (v i64)) (trait (Tr a) (m ((x a) (b i64)) -> i64)) (impl (Tr b) (def m ((x b) (b i64)) -> i64 b)) (impl ((a Tr)) (Tr (list a)) (def m ((x (list a)) (b i64)) -> i64 (let ((a 0)) (+ a b)))) (def use-it ((xs (list b)) (k i64)) -> i64 (m xs k)) (law bogus-pimpl () (use-it nil 42) 0)",
        "(def f ((x int)) -> int (let (((y i64) x)) (fx+ y 1)))",
        "(def f ((x (? int))) -> int (if (null x) 0 (fx+ x 1)))",
        "(def f ((x (or int str))) -> int (if (numberp x) (fx+ x 1) 0))",
        "(def f ((xs (list int))) -> int (fx+ (car xs) 1))",
        "(def f ((x int)) -> int ((lambda (y) (fx+ y 1)) x))",
        "(def f ((x int)) -> int (match x (y (fx+ y 1))))",
        "(def f ((x int)) -> int (bind (y) (values x) (fx+ y 1)))",
        "(def f ((n (? num))) -> num (if (null n) 0 (+ n 1)))",
        "(def f ((n (or num str))) -> num (if (numberp n) (+ n 1) 0))",
        "(def f ((n num)) -> num ((lambda (m) (+ m 1)) n))",
        "(def f ((n num)) -> num (+ (if (< 0 1) n 0) 1))",
        "(module M (export Tr if) (trait (Tr a) (if ((x a)) -> i64)) (impl (Tr i64) (def if ((x i64)) -> i64 42))) (import M) (def f ((x i64)) -> i64 (if (= x 0) 1 2))",
        "(trait (Tr a) (m ((x a)) -> i64)) (impl (Tr (vec i64 2)) (def m ((x (vec i64 2))) -> i64 2)) (def f ((v (vec i64 5))) -> i64 (m v)) (law l-vec-len () (f (vec 1 2 3 4 5)) 2)",
        "(trait (Tr a) (m ((x a)) -> i64)) (impl (Tr i64) (def m ((x i64)) -> i64 0)) (impl (Tr str) (def m ((x str)) -> i64 0)) (impl ((a Tr)) (Tr (pair a i64)) (def m ((x (pair a i64))) -> i64 1)) (impl ((b Tr)) (Tr (pair i64 b)) (def m ((x (pair i64 b))) -> i64 2)) (def f1 ((p (pair str i64))) -> i64 (m p)) (def f2 ((p (pair i64 str))) -> i64 (m p))"
    ].

%% Wave-T11 programs that MUST extract cleanly and then be REFUTED by the live Lean 4.36.0 kernel.  The first
%% two are the heart of the wave: an exact `int` carries NO fix61 range, so neither bound is provable.
% local
xal_st_t11_kernel_negs() ->
    [
        "(def f ((x int)) -> int (ensures (<= result 1152921504606846975)) x)",
        "(def f ((x int)) -> int (ensures (>= result -1152921504606846976)) x)",
        "(def f ((x int) (y int)) -> int (ensures (= result 5)) (+ x y))",
        "(def f ((x int)) -> int (ensures (< result x)) (+ x 1))",
        "(def f ((x int)) -> int (ensures (= result (* x 2))) (* x 3))",
        "(def f ((x i64)) -> int (ensures (<= result 10)) x)",
        "(def f ((x i64)) -> int (ensures (= result (+ x 1))) x)",
        "(def g ((x int)) -> int (+ x 1)) (def f ((x int)) -> int (ensures (= result x)) (g x))",
        "(def f ((x int)) -> int (ensures (= result (* x 4611686018427387904))) x)",
        "(def f ((x int)) -> int x) (law bogus-t11-int () (f 9223372036854775808) 0)",
        "(def f ((x int)) -> int (* x x)) (law bogus-t11-sq () (f 4611686018427387904) 0)",
        "(module M11 (export cmp) (trait (Ord a) (cmp ((x a)) -> i64 (ensures (>= result 0)))) (impl (Ord i64) (def cmp ((x i64)) -> i64 -1)))",
        "(module M11 (export cmp) (trait (Ord a) (cmp ((x a)) -> i64)) (impl (Ord i64) (def cmp ((x i64)) -> i64 (ensures (= result 1)) 2)))",
        "(module M11 (export cmp) (trait (Ord a) (cmp ((x a)) -> i64)) (impl (Ord i64) (def cmp ((x i64)) -> i64 x))) (import M11) (def u ((x i64)) -> i64 (ensures (= result 5)) (cmp x))",
        "(module M11 (export cmp) (trait (Ord a) (cmp ((x a)) -> i64)) (impl (Ord i64) (def cmp ((x i64)) -> i64 x))) (import M11 :as a) (law bogus-t11-mod () (a/cmp 3) 99)",
        "(module M11 (export Ord cmp g) (trait (Ord a) (cmp ((x a)) -> i64)) (impl (Ord i64) (def cmp ((x i64)) -> i64 x)) (def (g (a Ord)) ((x a)) -> i64 (ensures (= result 7)) (cmp x))) (import M11) (def u ((x i64)) -> i64 (g x))",
        "(trait (Eq11 a) (eq11 ((x a)) -> i64)) (trait (Ord11 a) :super (Eq11 a) (cmp11 ((x a)) -> i64 (ensures (= result (eq11 x))))) (impl (Eq11 i64) (def eq11 ((x i64)) -> i64 1)) (impl (Ord11 i64) (def cmp11 ((x i64)) -> i64 0))",
        "(trait (T11 a) (def m11 ((x a)) -> i64 (ensures (>= result 0)) -1) (base11 ((x a)) -> i64)) (impl (T11 i64) (def base11 ((x i64)) -> i64 0))",
        "(trait (T11 a) (base11 ((x a)) -> i64) (def m11 ((x a)) -> i64 (ensures (= result 0)) (base11 x))) (impl (T11 i64) (def base11 ((x i64)) -> i64 1))",
        "(trait (T11 a) (base11 ((x a)) -> i64) (def m11 ((x a)) -> i64 (base11 x))) (impl (T11 i64) (def base11 ((x i64)) -> i64 1)) (def u ((x i64)) -> i64 (ensures (= result 2)) (m11 x))",
        "(trait (O4 a) (c4 ((x a) (y a)) -> i64 (ensures (>= result 0)))) (impl (O4 i64) (def c4 ((x i64) (y i64)) -> i64 0)) (impl ((b O4)) (O4 (list b)) (def c4 ((x (list b)) (y (list b))) -> i64 -1)) (def f ((p (list i64)) (q (list i64))) -> i64 (c4 p q))",
        "(trait (O4 a) (c4 ((x a) (y a)) -> i64)) (impl (O4 i64) (def c4 ((x i64) (y i64)) -> i64 0)) (impl ((b O4)) (O4 (list b)) (def c4 ((x (list b)) (y (list b))) -> i64 (if (null x) 0 1))) (def f ((p (list i64)) (q (list i64))) -> i64 (ensures (= result 7)) (c4 p q))"
    ].

%% Prepares the Wave-T11 suite: the positive file, the fail-closed rejections, and the buggy programs the
%% live kernel must refute.
% local
% !caps: !fs
xal_st_prep_t11_intnum(LeanBin, TmpDir, UsePre) ->
    Negs = xal_st_t11_extract_negs(),
    AllRej = xal_st_all_rejected_p(Negs),
    RejCnt = xal_proper_list_len(Negs),
    Pres = xal_parse_lisp(xal_st_t11_pos_src()),
    case (AllRej =:= nil orelse AllRej =:= []) of
        true -> al_vec([done, nil, "T11 negative extraction case was not rejected"]);
        false -> case al_null(al_car(Pres)) of
            true -> al_vec([done, nil, al_cdr(Pres)]);
            false -> case (LeanBin =:= nil orelse LeanBin =:= []) of
                true -> al_vec([skip]);
                false -> {values, Ok, LeanCode, Dcnt, _Lcnt} = xal_translate_program_opts(al_cdr(Pres), "T11ParityTest", UsePre),
                case (Ok =:= nil orelse Ok =:= []) of
                    true -> al_vec([done, nil, ("T11 positive suite failed to extract: " ++ LeanCode)]);
                    false ->
                        P = (TmpDir ++ "/t11_intnum.lean"),
                        Thms = xal_st_count_occ(LeanCode, "\ntheorem ", 0, 0),
                        HasModel = case al_truthy(xal_str_contains_p(LeanCode, "(aGuardTy (aIsInt ")) of
                            true ->
                                case al_truthy(xal_str_contains_p(LeanCode, "(aGuardTy (aIsNum ")) of
                                    true ->
                                        case al_truthy(xal_str_contains_p(LeanCode, "theorem i_add_spec")) of
                                            true ->
                                                case al_truthy(xal_str_contains_p(LeanCode, "theorem i_big_spec")) of
                                                    true ->
                                                        case al_truthy(xal_str_contains_p(LeanCode, "theorem widen_i64_spec")) of
                                                            true ->
                                                                case al_truthy(xal_str_contains_p(LeanCode, "_h_fix61_0 : -1152921504606846976")) of
                                                                    true ->
                                                                        case al_truthy(xal_str_contains_p(LeanCode, "theorem widen_call_spec")) of
                                                                            true ->
                                                                                case al_truthy(xal_str_contains_p(LeanCode, "theorem widen_let_spec")) of
                                                                                    true ->
                                                                                        case al_truthy(xal_str_contains_p(LeanCode, "theorem law_law_t11_big")) of
                                                                                            true ->
                                                                                                case al_truthy(xal_str_contains_p(LeanCode, "def __xat_impl_m11z2feq11_i64_eq11")) of
                                                                                                    true ->
                                                                                                        case al_truthy(xal_str_contains_p(LeanCode, "def __xat_impl_m11z2ford11_i64_cmp11")) of
                                                                                                            true ->
                                                                                                                case al_truthy(xal_str_contains_p(LeanCode, "def __xat_impl_m11z2ford11_i64_ne11")) of
                                                                                                                    true ->
                                                                                                                        case al_truthy(xal_str_contains_p(LeanCode, "def __xat_impl_m11z2ford11_str_ne11")) of
                                                                                                                            true ->
                                                                                                                                case al_truthy(xal_str_contains_p(LeanCode, "theorem __xat_impl_m11z2ford11_i64_ne11_spec")) of
                                                                                                                                    true ->
                                                                                                                                        case al_truthy(xal_str_contains_p(LeanCode, "def n11_use_super11__xat_i64")) of
                                                                                                                                            true ->
                                                                                                                                                case al_truthy(xal_str_contains_p(LeanCode, "theorem m11_priv11_spec")) of
                                                                                                                                                    true ->
                                                                                                                                                        case al_truthy(xal_str_contains_p(LeanCode, "theorem law_law_t11_modsuper")) of
                                                                                                                                                            true ->
                                                                                                                                                                case al_truthy(xal_str_contains_p(LeanCode, "def __xat_impl_ord4_z28listz20i64z29_cmp4")) of
                                                                                                                                                                    true ->
                                                                                                                                                                        case al_truthy(xal_str_contains_p(LeanCode, "def __xat_impl_ord4_z28listz20strz29_cmp4")) of
                                                                                                                                                                            true ->
                                                                                                                                                                                case al_truthy(xal_str_contains_p(LeanCode, "def __xat_impl_ord4_z28listz20z28listz20strz29z29_cmp4")) of
                                                                                                                                                                                    true ->
                                                                                                                                                                                        xal_str_contains_p(LeanCode, "theorem use_nested_spec");
                                                                                                                                                                                    false -> nil
                                                                                                                                                                                end;
                                                                                                                                                                            false -> nil
                                                                                                                                                                        end;
                                                                                                                                                                    false -> nil
                                                                                                                                                                end;
                                                                                                                                                            false -> nil
                                                                                                                                                        end;
                                                                                                                                                    false -> nil
                                                                                                                                                end;
                                                                                                                                            false -> nil
                                                                                                                                        end;
                                                                                                                                    false -> nil
                                                                                                                                end;
                                                                                                                            false -> nil
                                                                                                                        end;
                                                                                                                    false -> nil
                                                                                                                end;
                                                                                                            false -> nil
                                                                                                        end;
                                                                                                    false -> nil
                                                                                                end;
                                                                                            false -> nil
                                                                                        end;
                                                                                    false -> nil
                                                                                end;
                                                                            false -> nil
                                                                        end;
                                                                    false -> nil
                                                                end;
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
                        NoFix61Int = ((not al_truthy(xal_str_contains_p(
                                LeanCode,
                                "def i_add (__xal_var_x : AVal) (__xal_var_y : AVal) : AVal :=\n  (aGuard (aIn61"
                            ))) andalso
                            (not al_truthy(xal_str_contains_p(LeanCode, "def ibox_get (__xal_var_b : AVal) : AVal :=\n  (aGuard (aIn61")))),
                        NoPoly = ((not al_truthy(xal_str_contains_p(LeanCode, "def cmp11 "))) andalso
                            (not al_truthy(xal_str_contains_p(LeanCode, "def eq11 "))) andalso
                            (not al_truthy(xal_str_contains_p(LeanCode, "def ne11 "))) andalso
                            (not al_truthy(xal_str_contains_p(LeanCode, "def use_super11 "))) andalso
                            (not al_truthy(xal_str_contains_p(LeanCode, "def cmp4 ")))),
                        NoSorrySrc = (not al_truthy(xal_str_contains_p(LeanCode, "sorry"))),
                        Nr = begin
                            write_file(P, LeanCode),
                            xal_st_prep_neg_batches(xal_st_t11_kernel_negs(), TmpDir, "T11Neg", 0, nil, nil)
                        end,
                        al_vec([
                            run,
                            al_cons(["t11_intnum", P], al_car(Nr)),
                            al_vec([P, Dcnt, RejCnt, NoSorrySrc, HasModel, NoPoly, Thms, al_cdr(Nr), NoFix61Int])
                        ])
                end
            end
        end
    end.

%% Checks live Lean 4.36.0 kernel results for the Wave-T11 suite: exact `int`, widening, module traits,
%% supertraits and default methods proved with 0 sorry and 0 warnings, every fail-closed case rejected, and
%% every deliberately false contract refuted by the kernel.
% local
% !caps: (!io !exec)
xal_st_finish_t11_intnum(LeanBin, TmpDir, Prep, ResMap, UsePre) ->
    Tag = al_at(Prep, 0),
    case (Tag =:= skip) of
        true -> xal_st_skip("t11-int-num-modtraits-lean4");
        false -> case (Tag =:= done) of
            true -> xal_st_report("t11-int-num-modtraits-lean4", al_at(Prep, 1), al_at(Prep, 2));
            false -> St = al_at(Prep, 2),
            P = al_at(St, 0),
            Dcnt = al_at(St, 1),
            RejCnt = al_at(St, 2),
            NoSorrySrc = al_at(St, 3),
            HasModel = al_at(St, 4),
            NoPoly = al_at(St, 5),
            Thms = al_at(St, 6),
            Nkeys = al_at(St, 7),
            NoFix61Int = al_at(St, 8),
            Ex = xal_st_get_lean_res(LeanBin, TmpDir, ResMap, "t11_intnum", P, UsePre),
            Rc = al_nth(0, Ex),
            Out = al_nth(1, Ex),
            Err = al_nth(2, Ex),
            NoSorryAx = xal_st_no_sorry_ax_p(Out, Err),
            NoWarn = xal_st_no_warn_p(Out, Err),
            KernOk = xal_st_ta_negs_refuted_p(LeanBin, TmpDir, ResMap, Nkeys, UsePre),
            Pass = case (Rc =:= 0) of
                true ->
                    case al_truthy(NoSorrySrc) of
                        true ->
                            case al_truthy(NoSorryAx) of
                                true ->
                                    case al_truthy(NoWarn) of
                                        true ->
                                            case al_truthy(HasModel) of
                                                true ->
                                                    case al_truthy(NoPoly) of
                                                        true ->
                                                            case al_truthy(NoFix61Int) of true -> KernOk; false -> nil end;
                                                        false -> nil
                                                    end;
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
                "t11-int-num-modtraits-lean4",
                Pass,
                case al_truthy(Pass) of
                    true -> ("exit=0 sorry=0 warnings=0 theorems=" ++ al_str(Thms) ++ " defuns=" ++ al_str(Dcnt) ++ " rejected=" ++ al_str(RejCnt) ++ " kernel_refuted=" ++ al_str(xal_proper_list_len(xal_st_t11_kernel_negs())));
                    false ->
                        ("rc=" ++ al_str(Rc) ++ " warn_ok=" ++ case al_truthy(NoWarn) of
                    true -> "t";
                    false -> "nil"
                end ++ " has_model=" ++ case al_truthy(HasModel) of
                    true -> "t";
                    false -> "nil"
                end ++ " no_poly=" ++ case al_truthy(NoPoly) of
                    true -> "t";
                    false -> "nil"
                end ++ " no_fix61_int=" ++ case al_truthy(NoFix61Int) of
                    true -> "t";
                    false -> "nil"
                end ++ " kernel_refuted=" ++ case al_truthy(KernOk) of
                    true -> "t";
                    false -> "nil"
                end ++ " err=" ++ Err ++ " out=" ++ Out)
                end
            )
        end
    end.

%% Register extractors once for both serial and parallel self-test runs, with expensive suites near the front.
% local
% -spec xal_st_preparers() -> list(list(integer())).
xal_st_preparers() ->
    [
        [9],
        [8],
        [3],
        [12],
        [16],
        [19],
        [20],
        [21],
        [22],
        [26],
        [27],
        [30],
        [31],
        [32],
        [33],
        [34],
        [35],
        [36],
        [37],
        [15],
        [4],
        [7],
        [17],
        [6],
        [2],
        [5],
        [13],
        [18],
        [24],
        [25],
        [29]
    ].

%% Keep all artifacts of a suite in its own directory under the run's private root.
% local
% !caps: !fs
% -spec xal_st_prepare_one(any(), any(), string()) -> list().
xal_st_prepare_one(Job, LeanBin, TmpDir) ->
    Id = al_car(Job),
    Dir = (TmpDir ++ "/suite" ++ al_str(Id)),
    Pre = (not (LeanBin =:= nil orelse LeanBin =:= [])),
    sys_mkdir(Dir),
    case Id of
        2 -> xal_st_prep_live(LeanBin, Dir, Pre);
        3 -> xal_st_prep_typed(LeanBin, Dir, Pre);
        4 -> xal_st_prep_contracts(LeanBin, Dir, Pre);
        5 -> xal_st_prep_adt(LeanBin, Dir, Pre);
        6 -> xal_st_prep_decreases(LeanBin, Dir, Pre);
        7 -> xal_st_prep_hardening(LeanBin, Dir, Pre);
        8 -> xal_st_prep_sprint234(LeanBin, Dir, Pre);
        9 -> xal_st_prep_model_fidelity(LeanBin, Dir, Pre);
        12 -> xal_st_prep_soundness2(LeanBin, Dir, Pre);
        13 -> xal_st_prep_thread(LeanBin, Dir, Pre);
        15 -> xal_st_prep_wave2(LeanBin, Dir, Pre);
        16 -> xal_st_prep_types_audit(LeanBin, Dir, Pre);
        17 -> xal_st_prep_t7_types(LeanBin, Dir, Pre);
        18 -> xal_st_prep_r6(LeanBin, Dir, Pre);
        19 -> xal_st_prep_w8(LeanBin, Dir, Pre);
        20 -> xal_st_prep_t9a_types(LeanBin, Dir, Pre);
        21 -> xal_st_prep_t9b_types(LeanBin, Dir, Pre);
        22 -> xal_st_prep_t9c_traits(LeanBin, Dir, Pre);
        24 -> xal_st_prep_dep_if_req(LeanBin, Dir, Pre);
        25 -> xal_st_prep_scanner_live_bypasses(LeanBin, Dir, Pre);
        26 -> xal_st_prep_t11_intnum(LeanBin, Dir, Pre);
        27 -> xal_st_prep_t12(LeanBin, Dir, Pre);
        29 -> xal_st_prep_bytes(LeanBin, Dir, Pre);
        30 -> xal_st_prep_t14(LeanBin, Dir, Pre);
        31 -> xal_st_prep_t15(LeanBin, Dir, Pre);
        32 -> xal_st_prep_t18(LeanBin, Dir, Pre);
        33 -> xal_st_prep_t18a(LeanBin, Dir, Pre);
        34 -> xal_st_prep_t18b(LeanBin, Dir, Pre);
        35 -> xal_st_prep_t21(LeanBin, Dir, Pre);
        36 -> xal_st_prep_t21c(LeanBin, Dir, Pre);
        37 -> xal_st_prep_t21a(LeanBin, Dir, Pre);
        _ -> error(("unknown extraction suite " ++ al_str(Id)))
    end.

%% Reply using the monitored kernel pool's protocol so a failed extractor cannot hang the coordinator.
% local
% !caps: (!actors !fs !try)
xal_st_prep_worker(Parent, LeanBin, TmpDir) ->
    Job = receive AlMsg_1 -> AlMsg_1 end,
    case (Job =:= nil orelse Job =:= []) of
        true -> nil;
        false ->
            R = al_try(fun() -> xal_st_prepare_one(Job, LeanBin, TmpDir) end),
            Result = case (al_at(R, 0) =:= ok) of
                true -> al_at(R, 1);
                false -> [-1, "", al_str(al_at(R, 1))]
            end,
            (Parent ! [self(), al_car(Job), Result]),
            xal_st_prep_worker(Parent, LeanBin, TmpDir)
    end.

%% Start a bounded extraction pool using the shared crash-aware coordinator.
% local
% !caps: (!actors !fs !try)
% -spec xal_st_spawn_prep(any(), any(), any(), integer(), any()) -> any().
xal_st_spawn_prep(Parent, LeanBin, TmpDir, N, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false ->
            Pid = spawn(fun() -> xal_st_prep_worker(Parent, LeanBin, TmpDir) end),
            erlang:monitor(process, Pid),
            xal_st_spawn_prep(Parent, LeanBin, TmpDir, al_wrap((N - 1)), al_cons(Pid, Acc))
    end.

%% Share the same fixture registry with the no-Lean path, without starting unnecessary workers.
% local
% !caps: (!fs !try)
xal_st_prepare_serial(Jobs, LeanBin, TmpDir, Acc) ->
    case (Jobs =:= nil orelse Jobs =:= []) of
        true -> Acc;
        false ->
            xal_st_prepare_serial(
                al_cdr(Jobs),
                LeanBin,
                TmpDir,
                al_put(Acc, al_car(al_car(Jobs)), xal_st_prepare_one(al_car(Jobs), LeanBin, TmpDir))
            )
    end.

%% Recover results in the registered order, rejecting missing/crashed workers before reading their outputs.
% local
xal_st_ordered_preps(Jobs, Results, Acc) ->
    case (Jobs =:= nil orelse Jobs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Id = al_car(al_car(Jobs)),
            R = maps:get(Id, Results, nil),
            case (is_tuple(R) andalso element(1, R) =:= al_vec) of
                true -> xal_st_ordered_preps(al_cdr(Jobs), Results, al_cons(R, Acc));
                false -> error(("extraction suite " ++ al_str(Id) ++ ": " ++ al_str(R)))
            end
    end.

%% Count explicit suite skips rather than inferring them from the presence of a Lean binary.
% local
% -spec xal_st_count_skips(any(), integer()) -> integer().
xal_st_count_skips(Preps, N) ->
    case (Preps =:= nil orelse Preps =:= []) of
        true -> N;
        false ->
            xal_st_count_skips(
                al_cdr(Preps),
                case (al_at(al_car(Preps), 0) =:= skip) of
                    true -> al_wrap((N + 1));
                    false -> N
                end
            )
    end.

%% Start slow kernel batches first, maintaining registration order within each priority.
% local
% -spec xal_st_prioritize_jobs(list(list(string())), list(list(string())), list(list(string()))) -> list(list(string())).
xal_st_prioritize_jobs(Jobs, Heavy, Rest) ->
    case (Jobs =:= nil orelse Jobs =:= []) of
        true -> xal_rev_append(Heavy, lists:reverse(Rest));
        false ->
            Job = al_car(Jobs),
            Key = al_car(Job),
            case ((Key =:= "T18Neg0") orelse
                (Key =:= "T18Neg10") orelse
                (Key =:= "fid_pos") orelse
                (Key =:= "types_audit") orelse
                (Key =:= "w8_audit") orelse
                (Key =:= "t9b_parity")) of
                true -> xal_st_prioritize_jobs(al_cdr(Jobs), al_cons(Job, Heavy), Rest);
                false -> xal_st_prioritize_jobs(al_cdr(Jobs), Heavy, al_cons(Job, Rest))
            end
    end.

%% Extract fixtures with a bounded monitored pool; run offline preparation serially for consistent skip accounting.
% local
% !caps: (!fs !actors !try)
% -spec xal_st_prepare_all(any(), any(), any(), integer()) -> any().
xal_st_prepare_all(Specs, LeanBin, TmpDir, Njobs) ->
    case (Njobs =< 1) of
        true -> xal_st_prepare_serial(Specs, LeanBin, TmpDir, #{});
        false ->
            Nw = xal_min2(8, xal_min2(Njobs, xal_proper_list_len(Specs))),
            Pids = xal_st_spawn_prep(self(), LeanBin, TmpDir, Nw, nil),
            Live = xal_st_init_live(Pids, #{}),
            {values, Rem, Pend, Active} = xal_st_dispatch_init(Pids, Specs, 0, #{}),
            xal_st_pool_loop(Rem, Pend, Nw, #{}, Active, Live)
    end.

%% Build the prelude, extract and check suites independently, then report in stable suite order.
% !caps: (!io !fs !exec !actors !try)
% -spec xal_run_self_test_suites(any(), any(), integer(), integer()) -> any().
xal_run_self_test_suites(LeanBin, TmpDir, Njobs, Threads) ->
    PreOk = case (LeanBin =:= nil orelse LeanBin =:= []) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xal_st_build_prelude(LeanBin, TmpDir, Njobs, Threads)
    end,
    case (not al_truthy(PreOk)) of
        true -> al_cons(nil, 0);
        false ->
            K1 = xal_st_purity_reject(),
            Specs = xal_st_preparers(),
            Preps = xal_st_prepare_all(Specs, LeanBin, TmpDir, Njobs),
            Ordered = xal_st_ordered_preps(Specs, Preps, nil),
            Jobs = xal_st_prioritize_jobs(xal_st_collect_jobs(Ordered, nil), nil, nil),
            ResMap = case (Njobs =< 1) of
                true -> nil;
                false -> xal_st_run_lean_pool(LeanBin, TmpDir, Jobs, Njobs, Threads, true)
            end,
            P2 = maps:get(2, Preps, nil),
            P3 = maps:get(3, Preps, nil),
            P4 = maps:get(4, Preps, nil),
            P5 = maps:get(5, Preps, nil),
            P6 = maps:get(6, Preps, nil),
            P7 = maps:get(7, Preps, nil),
            P8 = maps:get(8, Preps, nil),
            P9 = maps:get(9, Preps, nil),
            P12 = maps:get(12, Preps, nil),
            P13 = maps:get(13, Preps, nil),
            P15 = maps:get(15, Preps, nil),
            P16 = maps:get(16, Preps, nil),
            P17 = maps:get(17, Preps, nil),
            P18 = maps:get(18, Preps, nil),
            P19 = maps:get(19, Preps, nil),
            P20 = maps:get(20, Preps, nil),
            P21 = maps:get(21, Preps, nil),
            P22 = maps:get(22, Preps, nil),
            P24 = maps:get(24, Preps, nil),
            P25 = maps:get(25, Preps, nil),
            P26 = maps:get(26, Preps, nil),
            P27 = maps:get(27, Preps, nil),
            P29 = maps:get(29, Preps, nil),
            P30 = maps:get(30, Preps, nil),
            P31 = maps:get(31, Preps, nil),
            P32 = maps:get(32, Preps, nil),
            P33 = maps:get(33, Preps, nil),
            P34 = maps:get(34, Preps, nil),
            P35 = maps:get(35, Preps, nil),
            P36 = maps:get(36, Preps, nil),
            P37 = maps:get(37, Preps, nil),
            K2 = xal_st_finish_live(LeanBin, TmpDir, P2, ResMap, true),
            K3 = xal_st_finish_typed(LeanBin, TmpDir, P3, ResMap, true),
            K4 = xal_st_finish_contracts(LeanBin, TmpDir, P4, ResMap, true),
            K5 = xal_st_finish_adt(LeanBin, TmpDir, P5, ResMap, true),
            K6 = xal_st_finish_decreases(LeanBin, TmpDir, P6, ResMap, true),
            K7 = xal_st_finish_hardening(LeanBin, TmpDir, P7, ResMap, true),
            K8 = xal_st_finish_sprint234(LeanBin, TmpDir, P8, ResMap, true),
            K9 = xal_st_finish_model_fidelity(LeanBin, TmpDir, P9, ResMap, true),
            K10 = xal_st_reader_parity(),
            K11 = xal_st_bare_ctor_reject(),
            K12 = xal_st_finish_soundness2(LeanBin, TmpDir, P12, ResMap, true),
            K13 = xal_st_finish_thread(LeanBin, TmpDir, P13, ResMap, true),
            K14 = xal_st_r5_soundness(),
            K15 = xal_st_finish_wave2(LeanBin, TmpDir, P15, ResMap, true),
            K16 = xal_st_finish_types_audit(LeanBin, TmpDir, P16, ResMap, true),
            K17 = xal_st_finish_t7_types(LeanBin, TmpDir, P17, ResMap, true),
            K18 = xal_st_finish_r6(LeanBin, TmpDir, P18, ResMap, true),
            K19 = xal_st_finish_w8(LeanBin, TmpDir, P19, ResMap, true),
            K20 = xal_st_finish_t9a_types(LeanBin, TmpDir, P20, ResMap, true),
            K21 = xal_st_finish_t9b_types(LeanBin, TmpDir, P21, ResMap, true),
            K22 = xal_st_finish_t9c_traits(LeanBin, TmpDir, P22, ResMap, true),
            K23 = xal_st_kernel_trust_reject(),
            K24 = xal_st_finish_dep_if_req(LeanBin, TmpDir, P24, ResMap, true),
            K25 = xal_st_finish_scanner_live_bypasses(LeanBin, TmpDir, P25, ResMap, true),
            K26 = xal_st_finish_t11_intnum(LeanBin, TmpDir, P26, ResMap, true),
            K27 = xal_st_finish_t12(LeanBin, TmpDir, P27, ResMap, true),
            K28 = xal_st_native_prim_reject(),
            K29 = xal_st_finish_bytes(LeanBin, TmpDir, P29, ResMap, true),
            K30 = xal_st_finish_t14(LeanBin, TmpDir, P30, ResMap, true),
            K31 = xal_st_finish_t15(LeanBin, TmpDir, P31, ResMap, true),
            K32 = xal_st_finish_t18(LeanBin, TmpDir, P32, ResMap, true),
            K33 = xal_st_finish_t18a(LeanBin, TmpDir, P33, ResMap, true),
            K34 = xal_st_finish_t18b(LeanBin, TmpDir, P34, ResMap, true),
            K35 = xal_st_finish_t21(LeanBin, TmpDir, P35, ResMap, true),
            K36 = xal_st_finish_t21c(LeanBin, TmpDir, P36, ResMap, true),
            K37 = xal_st_finish_t21a(LeanBin, TmpDir, P37, ResMap, true),
            al_cons(case al_truthy(xal_st_callgraph_cycles()) of
    true ->
        case al_truthy(xal_st_wide_match()) of
            true ->
                case al_truthy(K1) of
                    true ->
                        case al_truthy(K2) of
                            true ->
                                case al_truthy(K3) of
                                    true ->
                                        case al_truthy(K4) of
                                            true ->
                                                case al_truthy(K5) of
                                                    true ->
                                                        case al_truthy(K6) of
                                                            true ->
                                                                case al_truthy(K7) of
                                                                    true ->
                                                                        case al_truthy(K8) of
                                                                            true ->
                                                                                case al_truthy(K9) of
                                                                                    true ->
                                                                                        case al_truthy(K10) of
                                                                                            true ->
                                                                                                case al_truthy(K11) of
                                                                                                    true ->
                                                                                                        case al_truthy(K12) of
                                                                                                            true ->
                                                                                                                case al_truthy(K13) of
                                                                                                                    true ->
                                                                                                                        case al_truthy(K14) of
                                                                                                                            true ->
                                                                                                                                case al_truthy(K15) of
                                                                                                                                    true ->
                                                                                                                                        case al_truthy(K16) of
                                                                                                                                            true ->
                                                                                                                                                case al_truthy(K17) of
                                                                                                                                                    true ->
                                                                                                                                                        case al_truthy(K18) of
                                                                                                                                                            true ->
                                                                                                                                                                case al_truthy(K19) of
                                                                                                                                                                    true ->
                                                                                                                                                                        case al_truthy(K20) of
                                                                                                                                                                            true ->
                                                                                                                                                                                case al_truthy(K21) of
                                                                                                                                                                                    true ->
                                                                                                                                                                                        case al_truthy(K22) of
                                                                                                                                                                                            true ->
                                                                                                                                                                                                case al_truthy(K23) of
                                                                                                                                                                                                    true ->
                                                                                                                                                                                                        case al_truthy(K24) of
                                                                                                                                                                                                            true ->
                                                                                                                                                                                                                case al_truthy(K25) of
                                                                                                                                                                                                                    true ->
                                                                                                                                                                                                                        case al_truthy(K26) of
                                                                                                                                                                                                                            true ->
                                                                                                                                                                                                                                case al_truthy(K27) of
                                                                                                                                                                                                                                    true ->
                                                                                                                                                                                                                                        case al_truthy(K28) of
                                                                                                                                                                                                                                            true ->
                                                                                                                                                                                                                                                case al_truthy(K29) of
                                                                                                                                                                                                                                                    true ->
                                                                                                                                                                                                                                                        case al_truthy(K30) of
                                                                                                                                                                                                                                                            true ->
                                                                                                                                                                                                                                                                case al_truthy(K31) of
                                                                                                                                                                                                                                                                    true ->
                                                                                                                                                                                                                                                                        case al_truthy(K32) of
                                                                                                                                                                                                                                                                            true ->
                                                                                                                                                                                                                                                                                case al_truthy(K33) of
                                                                                                                                                                                                                                                                                    true ->
                                                                                                                                                                                                                                                                                        case al_truthy(K34) of
                                                                                                                                                                                                                                                                                            true ->
                                                                                                                                                                                                                                                                                                case al_truthy(K35) of
                                                                                                                                                                                                                                                                                                    true ->
                                                                                                                                                                                                                                                                                                        case al_truthy(K36) of true -> K37; false -> nil end;
                                                                                                                                                                                                                                                                                                    false -> nil
                                                                                                                                                                                                                                                                                                end;
                                                                                                                                                                                                                                                                                            false -> nil
                                                                                                                                                                                                                                                                                        end;
                                                                                                                                                                                                                                                                                    false -> nil
                                                                                                                                                                                                                                                                                end;
                                                                                                                                                                                                                                                                            false -> nil
                                                                                                                                                                                                                                                                        end;
                                                                                                                                                                                                                                                                    false -> nil
                                                                                                                                                                                                                                                                end;
                                                                                                                                                                                                                                                            false -> nil
                                                                                                                                                                                                                                                        end;
                                                                                                                                                                                                                                                    false -> nil
                                                                                                                                                                                                                                                end;
                                                                                                                                                                                                                                            false -> nil
                                                                                                                                                                                                                                        end;
                                                                                                                                                                                                                                    false -> nil
                                                                                                                                                                                                                                end;
                                                                                                                                                                                                                            false -> nil
                                                                                                                                                                                                                        end;
                                                                                                                                                                                                                    false -> nil
                                                                                                                                                                                                                end;
                                                                                                                                                                                                            false -> nil
                                                                                                                                                                                                        end;
                                                                                                                                                                                                    false -> nil
                                                                                                                                                                                                end;
                                                                                                                                                                                            false -> nil
                                                                                                                                                                                        end;
                                                                                                                                                                                    false -> nil
                                                                                                                                                                                end;
                                                                                                                                                                            false -> nil
                                                                                                                                                                        end;
                                                                                                                                                                    false -> nil
                                                                                                                                                                end;
                                                                                                                                                            false -> nil
                                                                                                                                                        end;
                                                                                                                                                    false -> nil
                                                                                                                                                end;
                                                                                                                                            false -> nil
                                                                                                                                        end;
                                                                                                                                    false -> nil
                                                                                                                                end;
                                                                                                                            false -> nil
                                                                                                                        end;
                                                                                                                    false -> nil
                                                                                                                end;
                                                                                                            false -> nil
                                                                                                        end;
                                                                                                    false -> nil
                                                                                                end;
                                                                                            false -> nil
                                                                                        end;
                                                                                    false -> nil
                                                                                end;
                                                                            false -> nil
                                                                        end;
                                                                    false -> nil
                                                                end;
                                                            false -> nil
                                                        end;
                                                    false -> nil
                                                end;
                                            false -> nil
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end;
                    false -> nil
                end;
            false -> nil
        end;
    false -> nil
end, xal_st_count_skips(Ordered, 0))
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

