% [Alien pure view (erlang) | 12 fns, 0 structs | 4 effectful]
-module(alien_mod).
-export([xal_st_prep_t18a/3, xal_st_finish_t18a/5]).

%% The positive program: the contract's worked examples plus BigInt-versus-i64, lazy and trapping defaults, a
%% closed record pattern that skips a required key, a default visible to its guard and the binding forms.
% local
% -spec xal_st_t18a_src() -> string().
xal_st_t18a_src() ->
    ("(type Req (record (:method str) (:path str) (:timeout :opt i64)))\n" ++ "(def route ((q Req)) -> i64 (match q\n" ++ "  ((record (:method \"GET\") (:path p) (:timeout :opt tmo 5000)) (+ (len p) tmo))\n" ++ "  ((record (:method m) (:path _) (:timeout :opt _)) (len m))))\n" ++ "(def describe (v) (match v (nil 0) ((: n i64) n) ((: s str) (len s)) ((record (:path p) &open) (len p))))\n" ++ "(def f (v) (match v ((record (:a x)) x) (_ 'no)))\n" ++ "(def g (v) (if-match (record (:a (: x i64)) &open) v (* x 2) -1))\n" ++ "(def h (a b) (if-some ((x a) (y (+ x b))) (list x y) 'none))\n" ++ "(def w (a) (when-some (x a) (+ x 1)))\n" ++ "(def wm (v) (when-match (: s str) v (len s)))\n" ++ "(def k (v) (match v ((: n i64) 1) ((: b int) 2)))\n" ++ "(def lazy (v) (match v ((record (:a :opt x (sym 5)) &open) x) (_ 'later)))\n" ++ "(type R2 (record (:a i64) (:b i64)))\n" ++ "(def cr ((r R2)) -> i64 (match r ((record (:a x)) 1) ((record (:a x) (:b y)) 2)))\n" ++ "(def gd (v) (match v ((record (:t :opt x 5) &open) :when (> x 3) x) (_ 0)))\n" ++ "(data Sh (Circle (r i64)) (Sq (s i64)))\n" ++ "(def sh (v) (match v ((: c Sh) 1) ((: o (? (or str sym))) 2)))\n" ++ "(data Opt (None) (Some (v i64)))\n" ++ "(def u (o) (match o ((Some x) x) (nil 0) ((None) 1)))\n" ++ "(def u5 (o) (match o ((Some x) x) (nil 0)))\n").

%% Lean map literal over `(key . value-text)` entries.
% local
% -spec xal_st_t18a_m(any()) -> string().
xal_st_t18a_m(Kvs) ->
    ("(AVal.map [" ++ xal_join(
    xal_list_map(fun(Kv) -> ("(AVal.sym \"" ++ al_car(Kv) ++ "\", " ++ al_cdr(Kv) ++ ")") end, Kvs),
    ", "
) ++ "])").

%% Lean string value text.
% local
% -spec xal_st_t18a_s(string()) -> string().
xal_st_t18a_s(X) ->
    ("(AVal.str (" ++ xal_lean_bytes(X) ++ "))").

%% Positive theorems, each closed by `rfl` (the model evaluates the arms; no unmodelled marker is reached).
% local
% -spec xal_st_t18a_pos_thms() -> string().
xal_st_t18a_pos_thms() ->
    Get = al_cons(":method", xal_st_t18a_s("GET")),
    xal_join(
        [
            ("theorem t18a_route1 : route " ++ xal_st_t18a_m([Get, al_cons(":path", xal_st_t18a_s("/ab"))]) ++ " = AVal.int 5003 := by rfl"),
            ("theorem t18a_route2 : route " ++ xal_st_t18a_m([Get, al_cons(":path", xal_st_t18a_s("/ab")), al_cons(":timeout", "AVal.int 7")]) ++ " = AVal.int 10 := by rfl"),
            ("theorem t18a_route3 : route " ++ xal_st_t18a_m([al_cons(":method", xal_st_t18a_s("POST")), al_cons(":path", xal_st_t18a_s("/"))]) ++ " = AVal.int 4 := by rfl"),
            "theorem t18a_desc_nil : describe AVal.nil = AVal.int 0 := by rfl",
            "theorem t18a_desc_int : describe (AVal.int 7) = AVal.int 7 := by rfl",
            ("theorem t18a_desc_str : describe " ++ xal_st_t18a_s("abc") ++ " = AVal.int 3 := by rfl"),
            ("theorem t18a_desc_rec : describe " ++ xal_st_t18a_m([al_cons(":path", xal_st_t18a_s("xy")), al_cons(":z", "AVal.int 1")]) ++ " = AVal.int 2 := by rfl"),
            "theorem t18a_desc_sym : describe (AVal.sym \"q\") = AVal.err \"Match failure\" := by rfl",
            "theorem t18a_desc_big : describe (AVal.int 4611686018427387904) = AVal.err \"Match failure\" := by rfl",
            "theorem t18a_desc_fix_edge : describe (AVal.int 1152921504606846975) = AVal.int 1152921504606846975 := by rfl",
            ("theorem t18a_f1 : f " ++ xal_st_t18a_m([al_cons(":a", "AVal.int 1")]) ++ " = AVal.int 1 := by rfl"),
            ("theorem t18a_f_closed : f " ++ xal_st_t18a_m([al_cons(":a", "AVal.int 1"), al_cons(":b", "AVal.int 2")]) ++ " = AVal.sym \"no\" := by rfl"),
            ("theorem t18a_f_nil : f " ++ xal_st_t18a_m([al_cons(":a", "AVal.nil")]) ++ " = AVal.nil := by rfl"),
            "theorem t18a_f_empty : f (AVal.map []) = AVal.sym \"no\" := by rfl",
            ("theorem t18a_g1 : g " ++ xal_st_t18a_m([al_cons(":a", "AVal.int 4"), al_cons(":q", "AVal.int 0")]) ++ " = AVal.int 8 := by rfl"),
            ("theorem t18a_g2 : g " ++ xal_st_t18a_m([al_cons(":a", xal_st_t18a_s("s"))]) ++ " = AVal.int (-1) := by rfl"),
            "theorem t18a_h1 : h (AVal.int 1) (AVal.int 2) = aList [AVal.int 1, AVal.int 3] := by rfl",
            "theorem t18a_h2 : h AVal.nil (AVal.int 2) = AVal.sym \"none\" := by rfl",
            "theorem t18a_w : w (AVal.int 1) = AVal.int 2 ∧ w AVal.nil = AVal.nil := by constructor <;> rfl",
            ("theorem t18a_wm : wm " ++ xal_st_t18a_s("ab") ++ " = AVal.int 2 ∧ wm (AVal.int 1) = AVal.nil := by constructor <;> rfl"),
            "theorem t18a_k_big : k (AVal.int 1152921504606846976) = AVal.int 2 := by rfl",
            "theorem t18a_k_fix : k (AVal.int (-1152921504606846976)) = AVal.int 1 := by rfl",
            ("theorem t18a_lazy_present : lazy " ++ xal_st_t18a_m([al_cons(":a", "AVal.int 3")]) ++ " = AVal.int 3 := by rfl"),
            "theorem t18a_trap_absent : lazy (AVal.map []) = AVal.err \"type\" := by rfl",
            ("theorem t18a_cr : cr " ++ xal_st_t18a_m([al_cons(":a", "AVal.int 1"), al_cons(":b", "AVal.int 2")]) ++ " = AVal.int 2 := by rfl"),
            "theorem t18a_gd_dflt : gd (AVal.map []) = AVal.int 5 := by rfl",
            ("theorem t18a_gd_guard : gd " ++ xal_st_t18a_m([al_cons(":t", "AVal.int 1")]) ++ " = AVal.int 0 := by rfl"),
            "theorem t18a_u : u AVal.nil = AVal.int 0 ∧ u (AVal.vec [AVal.err \"__data_3:opt:some\", AVal.int 3]) = AVal.int 3 ∧ u (AVal.vec [AVal.err \"__data_3:opt:none\"]) = AVal.int 1 := by refine ⟨?_, ?_, ?_⟩ <;> rfl",
            "theorem t18a_u5 : u5 (AVal.vec [AVal.err \"__data_3:opt:none\"]) = AVal.err \"Match failure\" := by rfl",
            ("theorem t18a_sh : sh " ++ xal_st_t18a_s("x") ++ " = AVal.int 2 ∧ sh AVal.nil = AVal.int 2 ∧ sh (AVal.int 1) = AVal.err \"Match failure\" := by refine ⟨?_, ?_, ?_⟩ <;> rfl")
        ],
        "\n"
    ).

%% Number of positive theorems in xal-st-t18a-pos-thms.
% local
% -spec xal_st_t18a_pos_count() -> integer().
xal_st_t18a_pos_count() ->
    30.

%% Kernel negatives: each false claim, appended alone to the extracted program, must be refuted (`simp` reduces it
%% to an unsolved `False`).
% local
xal_st_t18a_neg_thms() ->
    [
        "theorem t18a_neg_fix61 : k (AVal.int 1152921504606846976) = AVal.int 1 := by simp [k]",
        "theorem t18a_neg_desc : describe (AVal.int 1152921504606846976) = AVal.int 1152921504606846976 := by simp [describe]",
        "theorem t18a_neg_trap : lazy (AVal.map []) = AVal.sym \"later\" := by simp [lazy]",
        ("theorem t18a_neg_lazy : lazy " ++ xal_st_t18a_m([al_cons(":a", "AVal.int 3")]) ++ " = AVal.err \"type\" := by simp [lazy]"),
        ("theorem t18a_neg_closed : cr " ++ xal_st_t18a_m([al_cons(":a", "AVal.int 1"), al_cons(":b", "AVal.int 2")]) ++ " = AVal.int 1 := by simp [cr]"),
        ("theorem t18a_neg_f : f " ++ xal_st_t18a_m([al_cons(":a", "AVal.int 1"), al_cons(":b", "AVal.int 2")]) ++ " = AVal.int 1 := by simp [f]"),
        "theorem t18a_neg_fall : describe (AVal.sym \"q\") = AVal.nil := by simp [describe]",
        "theorem t18a_neg_adt_fall : u5 (AVal.vec [AVal.err \"__data_3:opt:none\"]) = AVal.nil := by simp [u5]"
    ].

%% Programs that must be rejected at extraction, each for its own reason: `(source . message-substring)`.
% local
xal_st_t18a_extract_negs() ->
    [
        al_cons("(def f (v) (match v ((: g fn) 1) (_ 0)))", "Unmodelled type pattern fn"),
        al_cons("(def f (v) (match v ((: g slice) 1) (_ 0)))", "Unmodelled type pattern slice"),
        al_cons("(def f (v) (match v ((: g pid) 1) (_ 0)))", "Unmodelled type pattern pid"),
        al_cons("(def f (v) (match v ((: g future) 1) (_ 0)))", "Unmodelled type pattern future"),
        al_cons("(def f (v) (match v ((: g (fn (i64) i64)) 1) (_ 0)))", "Unmodelled type pattern (fn"),
        al_cons("(def (f a) ((v a)) -> i64 (match v ((: x a) 1) (_ 0)))", "Match error: type pattern cannot test a"),
        al_cons("(def f (v) (match v ((: x NoSuchType) 1) (_ 0)))", "Match error: type pattern cannot test nosuchtype"),
        al_cons("(type P (i64 p (> p 0))) (def f (v) (match v ((: x P) 1) (_ 0)))", "Unmodelled type pattern p"),
        al_cons("(type R (record (:a i64))) (def f (v) (match v ((: x R) 1) (_ 0)))", "Unmodelled type pattern r"),
        al_cons("(def f (v) (match v ((record (a x)) 1) (_ 0)))", "Match error: record pattern key must be a keyword symbol, got a"),
        al_cons("(def f (v) (match v ((record (:a x) (:a y)) 1) (_ 0)))", "Match error: duplicate record pattern key :a"),
        al_cons("(def f (v) (match v ((record (:a x y z q)) 1) (_ 0)))", "Match error: malformed record field pattern (:a x y z q)"),
        al_cons("(def f (v) (match v ((record (:a :opt (cons x y) 1)) 1) (_ 0)))", "needs a binder or _ (a refutable pattern cannot follow a default)"),
        al_cons("(def f (v) (match v ((record (:t)) 1) (_ 0)))", "Match error: record pattern pun (:t) cannot bind t; write (:t name)"),
        al_cons("(def f (v) (match v ((or (record (:a :opt x 1)) (record (:b x))) 1) (_ 0)))", "defaults are not allowed inside an or pattern"),
        al_cons("(def f (v) (match v ((record &open (:a x)) 1) (_ 0)))", "Match error: &open must end a record pattern"),
        al_cons("(def f (v) (match v ((: x) 1) (_ 0)))", "Match error: type pattern expects (: pattern type), got (: x)"),
        al_cons("(def f (a) (if-some (1 a) 1 0))", "if-some: expected (var expr) or ((var expr) ...) with valid variable symbols"),
        al_cons("(def f (a) (if-some (x a) 1 0 2))", "if-some: expected at most 1 else expression"),
        al_cons("(def f (a) (if-match x a))", "if-match: expected (if-match pattern expr then [else])"),
        al_cons("(def f (a) (when-match x))", "when-match: expected (when-match pattern expr body ...)"),
        al_cons("(def f (m) (match m ((record (:a x) (:b :opt y x)) 1) (_ 0)))", "a default names x"),
        al_cons("(def f (a) (let ((__xt18a_g0_0 a)) 1))", "Reserved extractor name")
    ].

%% Every extraction negative is rejected with its expected message; returns `(cons ok count-or-detail)`.
% local
% -spec xal_st_t18a_rejects(any(), integer()) -> any().
xal_st_t18a_rejects(Cases, N) ->
    case (Cases =:= nil orelse Cases =:= []) of
        true -> al_cons(true, N);
        false ->
            Pr = xal_parse_lisp(al_car(al_car(Cases))),
            case al_null(al_car(Pr)) of
                true -> al_cons(nil, ("unparsable negative: " ++ al_car(al_car(Cases))));
                false ->
                    {values, Ok, Msg, _Dc, _Lc} = xal_translate_program(al_cdr(Pr), "T18aReject"),
                    case al_truthy(Ok) of
                        true -> al_cons(nil, ("accepted: " ++ al_car(al_car(Cases))));
                        false -> case (not al_truthy(xal_str_contains_p(Msg, al_cdr(al_car(Cases))))) of
                            true -> al_cons(nil, ("wrong reason (" ++ Msg ++ ") for: " ++ al_car(al_car(Cases))));
                            false -> xal_st_t18a_rejects(al_cdr(Cases), al_wrap((N + 1)))
                        end
                    end
            end
    end.

%% Write each kernel negative as its own Lean file; returns `(cons jobs keys)`.
% local
% !caps: !fs
% -spec xal_st_t18a_write_negs(any(), string(), string(), integer(), any(), any()) -> any().
xal_st_t18a_write_negs(Negs, Code, TmpDir, I, Jobs, Keys) ->
    case (Negs =:= nil orelse Negs =:= []) of
        true -> al_cons(lists:reverse(Jobs), lists:reverse(Keys));
        false ->
            Key = ("t18a_neg_" ++ al_str(I)),
            P = (TmpDir ++ "/" ++ Key ++ ".lean"),
            write_file(P, xal_st_t15_insert(Code, "T18aTest", al_car(Negs))),
            xal_st_t18a_write_negs(
                al_cdr(Negs),
                Code,
                TmpDir,
                al_wrap((I + 1)),
                al_cons([Key, P], Jobs),
                al_cons(al_cons(Key, P), Keys)
            )
    end.

%% Prepares the Wave-T18A suite: extraction-time rejections, the positive file and one file per kernel negative.
% !caps: !fs
xal_st_prep_t18a(LeanBin, TmpDir, UsePre) ->
    Rj = xal_st_t18a_rejects(xal_st_t18a_extract_negs(), 0),
    Pres = xal_parse_lisp(xal_st_t18a_src()),
    case al_null(al_car(Rj)) of
        true -> al_vec([done, nil, al_cdr(Rj)]);
        false -> case al_null(al_car(Pres)) of
            true -> al_vec([done, nil, al_cdr(Pres)]);
            false -> case (LeanBin =:= nil orelse LeanBin =:= []) of
                true -> al_vec([skip]);
                false -> {values, Ok, Code, Dcnt, _Lcnt} = xal_translate_program_opts(al_cdr(Pres), "T18aTest", UsePre),
                case (Ok =:= nil orelse Ok =:= []) of
                    true -> al_vec([done, nil, ("T18A positive suite failed to extract: " ++ Code)]);
                    false ->
                        P = (TmpDir ++ "/t18a_patterns.lean"),
                        Full = xal_st_t15_insert(Code, "T18aTest", xal_st_t18a_pos_thms()),
                        HasModel = case al_truthy(xal_str_contains_p(Code, "aIsFix61 __xal_m")) of
                            true ->
                                case al_truthy(xal_str_contains_p(Code, "aMapHasB __xal_m (AVal.sym \":timeout\")")) of
                                    true ->
                                        case al_truthy(xal_str_contains_p(Code, "if aIsErr __xal_t18d0 then __xal_t18d0 else")) of
                                            true ->
                                                case al_truthy(xal_str_contains_p(Code, "(AVal.err \"Match failure\")")) of
                                                    true ->
                                                        xal_str_contains_p(Code, "aMapLenN __xal_m =");
                                                    false -> nil
                                                end;
                                            false -> nil
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end,
                        NoSorrySrc = (not al_truthy(xal_str_contains_p(Full, "sorry"))),
                        Nr = begin
                            write_file(P, Full),
                            xal_st_t18a_write_negs(xal_st_t18a_neg_thms(), Code, TmpDir, 0, nil, nil)
                        end,
                        al_vec([
                            run,
                            al_cons(["t18a_patterns", P], al_car(Nr)),
                            al_vec([P, Dcnt, al_cdr(Rj), NoSorrySrc, HasModel, al_cdr(Nr)])
                        ])
                end
            end
        end
    end.

%% True when every kernel negative was refuted: non-zero exit with `simp` reducing the false claim to `False`.
% local
% !caps: !exec
xal_st_t18a_refuted_p(LeanBin, TmpDir, ResMap, Keys, UsePre) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> true;
        false -> Ex = xal_st_get_lean_res(LeanBin, TmpDir, ResMap, al_car(al_car(Keys)), al_cdr(al_car(Keys)), UsePre),
        Both = (al_nth(1, Ex) ++ "\n" ++ al_nth(2, Ex)),
        case (not (al_nth(0, Ex) =:= 0)) of
            true ->
                case al_truthy(xal_str_contains_p(Both, "unsolved goals")) of
                    true ->
                        case al_truthy(xal_str_contains_p(Both, "⊢ False")) of
                            true ->
                                case (not al_truthy(xal_str_contains_p(Both, "sorry"))) of
                                    true ->
                                        xal_st_t18a_refuted_p(LeanBin, TmpDir, ResMap, al_cdr(Keys), UsePre);
                                    false -> nil
                                end;
                            false -> nil
                        end;
                    false -> nil
                end;
            false -> nil
        end
    end.

%% Checks the live Lean results for the Wave-T18A suite.
% !caps: (!io !exec)
xal_st_finish_t18a(LeanBin, TmpDir, Prep, ResMap, UsePre) ->
    Tag = al_at(Prep, 0),
    case (Tag =:= skip) of
        true -> xal_st_skip("t18a-patterns-lean4");
        false -> case (Tag =:= done) of
            true -> xal_st_report("t18a-patterns-lean4", al_at(Prep, 1), al_at(Prep, 2));
            false -> St = al_at(Prep, 2),
            Ex = xal_st_get_lean_res(LeanBin, TmpDir, ResMap, "t18a_patterns", al_at(St, 0), UsePre),
            Out = al_nth(1, Ex),
            Err = al_nth(2, Ex),
            NoSorryAx = xal_st_no_sorry_ax_p(Out, Err),
            NoWarn = xal_st_no_warn_p(Out, Err),
            KernOk = xal_st_t18a_refuted_p(LeanBin, TmpDir, ResMap, al_at(St, 5), UsePre),
            Pass = case (al_nth(0, Ex) =:= 0) of
                true ->
                    case al_truthy(al_at(St, 3)) of
                        true ->
                            case al_truthy(NoSorryAx) of
                                true ->
                                    case al_truthy(NoWarn) of
                                        true ->
                                            case al_truthy(al_at(St, 4)) of true -> KernOk; false -> nil end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            xal_st_report(
                "t18a-patterns-lean4",
                Pass,
                case al_truthy(Pass) of
                    true -> ("exit=0 sorry=0 sorryAx=0 warnings=0 defuns=" ++ al_str(al_at(St, 1)) ++ " positive_theorems=" ++ al_str(xal_st_t18a_pos_count()) ++ " kernel_refuted=" ++ al_str(xal_proper_list_len(al_at(St, 5))) ++ " extract_rejected=" ++ al_str(al_at(St, 2)));
                    false ->
                        ("rc=" ++ al_str(al_nth(0, Ex)) ++ " warn_ok=" ++ case al_truthy(NoWarn) of
                    true -> "t";
                    false -> "nil"
                end ++ " has_model=" ++ case al_truthy(al_at(St, 4)) of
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

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

