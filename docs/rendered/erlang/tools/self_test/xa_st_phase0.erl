% [Alien pure view (erlang) | 179 fns, 0 structs | 25 effectful]
% effects: sys-exec=3
-module(alien_mod).
-export([xat_phase0_t7_selfcheck/0, xat_phase0_t9a_selfcheck/0, xat_phase0_t9b_selfcheck/0, xat_phase0_t11_selfcheck/0, xat_phase0_t9c_selfcheck/0, xat_phase0_regress_lint/1, xat_phase0_regress_lint_loop/2, xat_sl_root/1, xat_sl_loc/1, xat_sl_scan_defs/1, xat_sl_parse_ratchet/1, xat_sl_check/2, xat_sl_errs/1, xat_sl_discover/1, xat_phase0_size_lint/1, xat_phase0_r2_lint/1, xat_phase0_modlist_sync/1, xat_phase0_t18_selfcheck/1, xat_phase0_irv_parity/1, xat_phase0_size_lint_selfcheck/0, xat_phase0_init_prefix_budget/0, xat_phase0_init_prefix_host_p/1, xat_phase0_init_prefix/1, xat_run_phase0/1, xat_ir_test_args_str/0, xat_t18c_bor_head_p/1, xat_phase0_t18c_borrow_guard/1, xat_t18c_guard_loop/1, xat_phase0_t18c_guard_selfcheck/0, xat_phase0_forward_macro_guard/1, xat_phase0_forward_macro_guard_compiler/1, xat_phase0_forward_macro_selfcheck/0]).

%% Verify Phase 0 auditor handles Wave T7 forms (typed lambda/bind, effect-poly def, ?/tuple/future/values) while catching bugs and non-tail recursion.
xat_phase0_t7_selfcheck() ->
    OkSrc = ("(type xa-OptInt (? i64))\n" ++ "(type xa-PairIS (tuple i64 str))\n" ++ "(type xa-FutInt (future i64))\n" ++ "(type xa-MvIS (values i64 str))\n" ++ "(struct xa-s-opt (v ?))\n" ++ "(struct xa-s-tup (v tuple))\n" ++ "(struct xa-s-fut (v future))\n" ++ "(struct xa-s-val (v values))\n" ++ "(def (xa-t7-poly a !e) ((x a) (f (fn (a) a !e))) -> a !e (funcall f x))\n" ++ "(def (xa-t7-poly2 a !e) ((x a) (f (fn (a) a !e))) -> a (!io !e) (funcall f x))\n" ++ "(def xa-t7-tail-bind ((x i64)) -> i64\n" ++ "  (if (fx<= x 0) 0 (bind ((a i64)) (values (fx- x 1)) (xa-t7-tail-bind a))))\n" ++ "(def xa-t7-use ((o (? i64)) (p (tuple i64 str)) (fut (future i64))) -> (values i64 str)\n" ++ "  (let ((inc (lambda ((n i64) d) -> i64 (+ n d)))\n" ++ "        (so (make-xa-s-opt o))\n" ++ "        (st (make-xa-s-tup p))\n" ++ "        (sf (make-xa-s-fut fut))\n" ++ "        (sv (make-xa-s-val (values 1 2))))\n" ++ "    (bind ((a i64) (b str)) (values (funcall inc (if (null o) 0 o) (at p 0)) (at p 1))\n" ++ "      (mv-let ((k i64) s) (values (+ a (force fut)) b)\n" ++ "        (let ((_keep (list so st sf sv)))\n" ++ "          (values (xa-t7-poly k inc) s))))))\n"),
    Btr = xat_audit_tail_rec(xa_std_parse_lisp(("(def xa-t7-nt-lam ((x i64)) -> i64 (let ((f (lambda ((y i64)) -> i64 (xa-t7-nt-lam y)))) (funcall f x)))\n" ++ "(def xa-t7-nt-bind1 ((x i64)) -> i64 (bind ((a i64)) (values (xa-t7-nt-bind1 x)) a))\n" ++ "(def xa-t7-nt-bind2 ((x i64)) -> i64 (bind ((a i64)) (values x) (+ 1 (xa-t7-nt-bind2 a))))\n"))),
    Bst = xat_sc_audit(xa_std_parse_lisp(("(def xa-t7-ub-lam ((x i64)) -> i64 (funcall (lambda ((y i64)) -> i64 (+ y z)) x))\n" ++ "(def xa-t7-ub-bind ((x i64)) -> i64 (bind ((a i64)) (values x) (+ a w)))\n" ++ "(def xa-t7-bad-lu () (lambda ((v !vec)) (at v 0)))\n" ++ "(def xa-t7-bad-lup () (lambda ((v (!vec i64))) (at v 0)))\n" ++ "(def xa-t7-bad-lus () (lambda ((v \"!vec\")) (at v 0)))\n" ++ "(def xa-t7-bad-lret () (lambda ((x i64)) -> !vec x))\n" ++ "(def xa-t7-bad-ldup () (lambda ((x i64) x) x))\n" ++ "(def xa-t7-bad-lnb () (lambda ((x i64)) -> i64))\n" ++ "(def xa-t7-bad-bu () (bind ((v !vec)) (values (vec 1)) v))\n" ++ "(def xa-t7-bad-bus () (bind ((v \"!vec\")) (values (vec 1)) v))\n" ++ "(def xa-t7-bad-bd () (bind ((a i64) (a str)) (values 1 \"x\") a))\n" ++ "(def (xa-t7-bad-cl a !e) ((x a)) -> a (!io missing-v) x)\n" ++ "(type (xa-t7-bad-te !io) i64)\n" ++ "(struct (xa-t7-bad-se !vec) (x i64))\n" ++ "(data (xa-t7-bad-de !dyn) (xa-c i64))\n"))),
    Bcap = xat_static_audit(xa_std_parse_lisp("(def (xa-t7-bad-cap !io) ((x i64)) x)\n"), #{}),
    Buniq = xat_static_audit(xa_std_parse_lisp("(def (xa-t7-bad-uniq !vec) ((x i64)) x)\n"), #{}),
    Bemp = xat_static_audit(xa_std_parse_lisp("(def (xa-t7-bad-empty !) ((x i64)) x)\n"), #{}),
    {values, OkErr, _Ar, _Names, _Tnames} = xat_sc_positive("t7 positive", OkSrc),
    case al_truthy(OkErr) of
        true -> OkErr;
        false -> case al_truthy(xat_missing_any(Btr, ["xa-t7-nt-lam", "xa-t7-nt-bind1", "xa-t7-nt-bind2"])) of
            true -> "t7 missed non-tail self-rec in typed lambda or bind";
            false -> case al_truthy(xat_missing_any(
                Bst,
                ["xa-t7-ub-lam:unbound:z", "xa-t7-ub-bind:unbound:w", "xa-t7-bad-cl:unbound:missing-v"]
            )) of
                true -> "t7 missed unbound var in typed lambda, bind, or malformed cap list";
                false -> case al_truthy(xat_missing_any(
                    Bst,
                    [
                        "xa-t7-bad-lu:bad_lambda",
                        "xa-t7-bad-lup:bad_lambda",
                        "xa-t7-bad-lus:bad_lambda",
                        "xa-t7-bad-lret:bad_lambda",
                        "xa-t7-bad-ldup:bad_lambda",
                        "xa-t7-bad-lnb:bad_lambda",
                        "xa-t7-bad-bu:bad_mv_let",
                        "xa-t7-bad-bus:bad_mv_let",
                        "xa-t7-bad-bd:bad_mv_let"
                    ]
                )) of
                    true -> "t7 missed invalid typed lambda or bind form";
                    false -> case (al_null(member("def:bad_hdr", Bcap)) orelse
                        al_null(member("def:bad_hdr", Buniq)) orelse
                        al_null(member("def:bad_hdr", Bemp)) orelse
                        al_truthy(xat_missing_any(Bst, ["type:bad_decl", "struct:bad_hdr", "data:bad_hdr"]))) of
                        true -> "t7 missed invalid effect/type parameter header";
                        false -> nil
                    end
                end
            end
        end
    end.

%% Verify the Phase 0 auditor reads Wave-T9A forms (typed &rest binders, typed actors (pid M), closed unions)
%% cleanly: no false static issues, arity counts only the fixed leading parameters, a variadic call with
%% any number of rest arguments passes, and under-application plus bad rest/lambda shapes are still caught.
xat_phase0_t9a_selfcheck() ->
    OkSrc = ("(type xa-t9a-u (or i64 str))\n" ++ "(type xa-t9a-ou (? (or i64 str)))\n" ++ "(struct xa-s-t9a (v (or i64 str)) (p (pid i64)))\n" ++ "(def xa-t9a-pick ((x (or i64 str))) -> (or i64 str) x)\n" ++ "(def xa-t9a-pid ((p (pid i64))) -> (pid i64) p)\n" ++ "(def xa-t9a-rest ((a i64) &rest (xs (list i64))) -> i64 (fx+ a (len xs)))\n" ++ "(def xa-t9a-rest-bare ((a i64) &rest xs) -> i64 (fx+ a (len xs)))\n" ++ "(def xa-t9a-use ((n i64) (p (pid i64))) -> i64\n" ++ "  (let ((f (lambda ((a i64) &rest (zs (list i64))) -> i64 (fx+ a (len zs)))))\n" ++ "    (fx+ (xa-t9a-rest n)\n" ++ "         (fx+ (xa-t9a-rest n n n)\n" ++ "              (fx+ (xa-t9a-rest-bare n n)\n" ++ "                   (fx+ (funcall f n n n)\n" ++ "                        (len (list (xa-t9a-pick n)\n" ++ "                                   (make-xa-s-t9a n (xa-t9a-pid p))))))))))\n"),
    BadIss = xat_sc_audit(xa_std_parse_lisp(("(def xa-t9a-bad-lu () (lambda ((a i64) &rest (zs !vec)) a))\n" ++ "(def xa-t9a-bad-ub ((a i64) &rest (zs (list i64))) (fx+ a (len qq)))\n"))),
    BaIss = xat_sc_audit(xa_std_parse_lisp(("(def xa-t9a-r2 ((a i64) &rest (xs (list i64))) -> i64 a)\n" ++ "(def xa-t9a-f1 ((a i64)) -> i64 a)\n" ++ "(def xa-t9a-call3 ((a i64)) -> i64 (xa-t9a-r2 a a a))\n" ++ "(def xa-t9a-call1 ((a i64)) -> i64 (xa-t9a-r2 a))\n" ++ "(def xa-t9a-call0 () -> i64 (xa-t9a-r2))\n" ++ "(def xa-t9a-call2 ((a i64)) -> i64 (xa-t9a-f1 a a))\n"))),
    {values, OkErr, OkAr, _Names, _Tnames} = xat_sc_positive("t9a positive", OkSrc),
    case al_truthy(OkErr) of
        true -> OkErr;
        false -> case (not (al_map_get_or(OkAr, "xa-t9a-rest", -1) =:= 1)) of
            true -> "t9a &rest arity must count only the fixed leading parameters";
            false -> case (not (al_map_get_or(OkAr, "xa-t9a-rest-bare", -1) =:= 1)) of
                true -> "t9a bare &rest arity must count only the fixed leading parameters";
                false -> case (not maps:is_key(xat_varfn_key("xa-t9a-rest"), OkAr)) of
                    true -> "t9a arity table lost the variadic marker for a typed &rest def";
                    false -> case (not maps:is_key(xat_varfn_key("xa-t9a-rest-bare"), OkAr)) of
                        true -> "t9a arity table lost the variadic marker for a bare &rest def";
                        false -> case maps:is_key(xat_varfn_key("xa-t9a-pick"), OkAr) of
                            true -> "t9a marked a fixed-arity def as variadic";
                            false -> case al_null(member("xa-t9a-bad-lu:bad_lambda", BadIss)) of
                                true -> "t9a missed a !unique typed &rest lambda binder";
                                false -> case al_null(member("xa-t9a-bad-ub:unbound:qq", BadIss)) of
                                    true -> "t9a missed an unbound variable in a typed &rest def body";
                                    false -> case (not al_null(member("xa-t9a-call3:arity:xa-t9a-r2", BaIss))) of
                                        true -> "t9a flagged a valid variadic call with two rest arguments as over-application";
                                        false -> case (not al_null(member("xa-t9a-call1:arity:xa-t9a-r2", BaIss))) of
                                            true -> "t9a flagged a valid variadic call with zero rest arguments as an arity error";
                                            false -> case al_null(member("xa-t9a-call0:arity:xa-t9a-r2", BaIss)) of
                                                true -> "t9a missed an under-applied call to a typed &rest def";
                                                false -> case al_null(member("xa-t9a-call2:arity:xa-t9a-f1", BaIss)) of
                                                    true -> "t9a missed an over-applied call to a fixed-arity def";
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
    end.

%% Verify the Phase 0 auditor handles Wave-T9B forms (effect-parameterized struct/data/type headers and
%% length-indexed vector annotations) while still catching body bugs and rejecting concrete capability binders.
xat_phase0_t9b_selfcheck() ->
    OkSrc = ("(type (xa-t9b-handler !e) (fn (i64) i64 !e))\n" ++ "(type xa-t9b-v4 (f64-vec 4))\n" ++ "(struct (xa-s-t9b !e) (h (fn (i64) i64 !e)) (v (f64-vec 4)))\n" ++ "(data (xa-d-t9b !e) (xa-t9b-mk (f (fn () i64 !e))))\n" ++ "(def (xa-t9b-run !e) ((s (xa-s-t9b !e)) (x i64)) -> i64 !e (funcall (xa-s-t9b-h s) x))\n" ++ "(def xa-t9b-lanes ((v (f64-vec 4)) (w (vec i64 3)) (b (!i64-vec 2))) -> i64\n" ++ "  (fx+ (f64-vec-len v) (fx+ (len w) (i64-vec-len b))))\n" ++ "(def xa-t9b-use ((s (xa-s-t9b !io)) (v xa-t9b-v4) (w (vec i64 3)) (b (!i64-vec 2))) -> i64\n" ++ "  (fx+ (xa-t9b-run s 1) (xa-t9b-lanes v w b)))\n"),
    BadIss = xat_sc_audit(xa_std_parse_lisp("(def xa-t9b-bad-ub ((v (f64-vec 4))) -> i64 (fx+ (f64-vec-len v) qq))\n")),
    BadHdrTnames = xat_collect_type_names_loop(
        xa_std_parse_lisp(("(struct (xa-s-t9b-bad !io) (x i64))\n" ++ "(type (xa-t9b-bad-u !vec) i64)\n" ++ "(struct (xa-s-t9b-dup !e !e) (x i64))\n")),
        nil
    ),
    {values, OkErr, OkAr, _Names, OkTnames} = xat_sc_positive("t9b positive", OkSrc),
    case al_truthy(OkErr) of
        true -> OkErr;
        false -> case al_null(member("xa-s-t9b", OkTnames)) of
            true -> "t9b dropped an effect-parameterized struct type name";
            false -> case al_null(member("xa-t9b-handler", OkTnames)) of
                true -> "t9b dropped an effect-parameterized type alias name";
                false -> case (not (al_map_get_or(OkAr, "xa-t9b-run", -1) =:= 2)) of
                    true -> "t9b miscounted the arity of a def taking an effect-parameterized struct";
                    false -> case (not (al_map_get_or(OkAr, "xa-t9b-lanes", -1) =:= 3)) of
                        true -> "t9b miscounted the arity of a def taking length-indexed vector parameters";
                        false -> case (not (al_map_get_or(OkAr, "make-xa-s-t9b", -1) =:= 2)) of
                            true -> "t9b miscounted the constructor arity of an effect-parameterized struct";
                            false -> case (not (al_map_get_or(OkAr, "xa-s-t9b-h", -1) =:= 1)) of
                                true -> "t9b lost a field accessor of an effect-parameterized struct";
                                false -> case (not (BadHdrTnames =:= nil orelse BadHdrTnames =:= [])) of
                                    true -> "t9b accepted a concrete capability, uniqueness, or duplicate effect binder in a type header";
                                    false -> case al_null(member("xa-t9b-bad-ub:unbound:qq", BadIss)) of
                                        true -> "t9b missed an unbound variable in a length-indexed vector def body";
                                        false -> nil
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Verify the Phase 0 auditor handles Wave-T9C forms (trait declarations, impl method clauses, and
%% trait-constrained generic def headers) while still catching body bugs, non-tail impl recursion, and
%% malformed trait/impl declarations.
%% Verify the Phase 0 auditor handles Wave T11 syntax: `int`/`num` primitive type annotations, a trait header
%% carrying `:super <spec>`, default `(def ...)` methods inside a trait body, and parameterized
%% `(impl ((a Ord)) (Ord (list a)) ...)` blocks, while still catching real bugs inside both of the new shapes.
xat_phase0_t11_selfcheck() ->
    OkSrc = ("(struct xa-t11-pi (v int))\n" ++ "(struct xa-t11-pn (v num))\n" ++ "(trait (xa-t11-eq a) (xa-t11-eqp ((x a) (y a)) -> bool))\n" ++ "(trait (xa-t11-ord a) :super (xa-t11-eq a)\n" ++ "  (xa-t11-cmp ((x a) (y a)) -> int)\n" ++ "  (def xa-t11-lt ((x a) (y a)) -> bool (fx< (xa-t11-cmp x y) 0)))\n" ++ "(impl (xa-t11-ord i64)\n" ++ "  (def xa-t11-cmp ((x int) (y int)) -> int (fx- x y)))\n" ++ "(impl ((a xa-t11-ord)) (xa-t11-ord (list a))\n" ++ "  (def xa-t11-cmp ((x (list a)) (y (list a))) -> int 0))\n" ++ "(def xa-t11-scale ((x num) (k num)) -> num (* x k))\n" ++ "(def (xa-t11-max (a xa-t11-ord)) ((x a) (y a)) -> a (if (xa-t11-lt x y) y x))\n"),
    BadIss = xat_sc_audit(xa_std_parse_lisp(("(trait (xa-t11-ord a)\n" ++ "  (xa-t11-cmp ((x a) (y a)) -> int)\n" ++ "  (def xa-t11-lt ((x a) (y a)) -> bool (fx< (xa-t11-cmp x y) 0)))\n" ++ "(impl ((a xa-t11-ord)) (xa-t11-ord (list a))\n" ++ "  (def xa-t11-cmp ((x (list a)) (y (list a))) -> int (fx+ 1 zz)))\n" ++ "(def xa-t11-call ((x int)) -> bool (xa-t11-lt x))\n"))),
    BadDefIss = xat_sc_audit(xa_std_parse_lisp(("(trait (xa-t11-bad a) :super (xa-t11-eq a)\n" ++ "  (def xa-t11-dflt ((x a)) -> int (fx+ 1 ww)))\n"))),
    BadTr = xat_audit_tail_rec(xa_std_parse_lisp(("(trait (xa-t11-num a)\n" ++ "  (def xa-t11-dbl ((x a)) -> int (if (fx= x 0) 0 (fx+ 1 (xa-t11-dbl (fx- x 1))))))\n" ++ "(impl ((a xa-t11-num)) (xa-t11-num (list a))\n" ++ "  (def xa-t11-tri ((x (list a))) -> int (fx+ 1 (xa-t11-tri x))))\n"))),
    BadDeclIss = xat_sc_audit(xa_std_parse_lisp(("(trait (xa-t11-bad2 a) :super (xa-t11-eq a) (xa-t11-m))\n" ++ "(impl ((a xa-t11-bad2)) xa-t11-bad2 (def xa-t11-m ((x int)) -> int 1))\n"))),
    {values, OkErr, OkAr, OkNames, OkTnames} = xat_sc_positive("t11 positive", OkSrc),
    case al_truthy(OkErr) of
        true -> OkErr;
        false -> case (not (al_map_get_or(OkAr, "make-xa-t11-pi", -1) =:= 1)) of
            true -> "t11 misread an `int` struct field type as a second field";
            false -> case (not (al_map_get_or(OkAr, "make-xa-t11-pn", -1) =:= 1)) of
                true -> "t11 misread a `num` struct field type as a second field";
                false -> case al_null(member("xa-t11-ord", OkTnames)) of
                    true -> "t11 dropped the type name of a trait declaring a supertrait";
                    false -> case (not (al_map_get_or(OkAr, "xa-t11-cmp", -1) =:= 2)) of
                        true -> "t11 miscounted the declared arity of a trait method past a :super entry";
                        false -> case (not (al_map_get_or(OkAr, "xa-t11-lt", -1) =:= 2)) of
                            true -> "t11 miscounted the arity of a trait default method";
                            false -> case al_null(member("xa-t11-lt", OkNames)) of
                                true -> "t11 dropped a trait default method from the namespace audit";
                                false -> case maps:is_key("def", OkAr) of
                                    true -> "t11 registered a trait default method under the `def` keyword";
                                    false -> case al_null(member("xa-t11-cmp:unbound:zz", BadIss)) of
                                        true -> "t11 missed an unbound variable in a parameterized impl method body";
                                        false -> case al_null(member("xa-t11-call:arity:xa-t11-lt", BadIss)) of
                                            true -> "t11 missed an under-applied call to a trait default method";
                                            false -> case al_null(member("xa-t11-dflt:unbound:ww", BadDefIss)) of
                                                true -> "t11 missed an unbound variable in a trait default method body";
                                                false -> case al_null(member("xa-t11-dbl", BadTr)) of
                                                    true -> "t11 missed non-tail direct self-recursion in a trait default method";
                                                    false -> case al_null(member("xa-t11-tri", BadTr)) of
                                                        true -> "t11 missed non-tail direct self-recursion in a parameterized impl method";
                                                        false -> case al_null(member("trait:bad_hdr", BadDeclIss)) of
                                                            true -> "t11 accepted a trait method signature with no parameter list past a :super entry";
                                                            false -> case al_null(member("impl:bad_hdr", BadDeclIss)) of
                                                                true -> "t11 accepted a parameterized impl with no (Trait Type) header";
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
        end
    end.

xat_phase0_t9c_selfcheck() ->
    OkSrc = ("(trait (xa-t9c-ord a) (xa-t9c-cmp ((x a) (y a)) -> i64))\n" ++ "(trait (xa-t9c-show b) (xa-t9c-shw ((x b)) -> str))\n" ++ "(impl (xa-t9c-ord i64)\n" ++ "  (def xa-t9c-cmp ((x i64) (y i64)) -> i64 (if (fx< x y) -1 1)))\n" ++ "(impl (xa-t9c-show sym)\n" ++ "  (def xa-t9c-shw ((x sym)) -> str (str x)))\n" ++ "(def (xa-t9c-max (a xa-t9c-ord) (b xa-t9c-show) !e) ((x a) (y a) (tg b)) -> str !e\n" ++ "  (cat (xa-t9c-shw tg) (str (if (fx> (xa-t9c-cmp x y) 0) x y))))\n"),
    BadIss = xat_sc_audit(xa_std_parse_lisp(("(trait (xa-t9c-ord a) (xa-t9c-cmp ((x a) (y a)) -> i64))\n" ++ "(impl (xa-t9c-ord i64)\n" ++ "  (def xa-t9c-cmp ((x i64) (y i64)) -> i64 (fx+ x qq)))\n" ++ "(def xa-t9c-call ((x i64)) -> i64 (xa-t9c-cmp x))\n"))),
    BadTr = xat_audit_tail_rec(xa_std_parse_lisp(("(trait (xa-t9c-num a) (xa-t9c-dbl ((x a)) -> a))\n" ++ "(impl (xa-t9c-num i64)\n" ++ "  (def xa-t9c-dbl ((x i64)) -> i64 (if (fx= x 0) 0 (fx+ 1 (xa-t9c-dbl (fx- x 1))))))\n"))),
    BadDeclIss = xat_sc_audit(xa_std_parse_lisp(("(trait xa-t9c-flat (xa-t9c-m ((x a)) -> i64))\n" ++ "(impl xa-t9c-ord (def xa-t9c-m ((x i64)) -> i64 1))\n"))),
    ModSrc = ("(trait (xa-t9cm/ord a) (xa-t9cm/cmp ((x a) (y a)) -> i64))\n" ++ "(struct xa-t9cm/pt (x i64))\n" ++ "(impl (xa-t9cm/ord xa-t9cm/pt)\n" ++ "  (def xa-t9cm/cmp ((p xa-t9cm/pt) (q xa-t9cm/pt)) -> i64\n" ++ "    (fx- (xa-t9cm/pt-x p) (xa-t9cm/pt-x q))))\n" ++ "(def (xa-t9cm/max (a xa-t9cm/ord)) ((x a) (y a)) -> a\n" ++ "  (if (fx> (xa-t9cm/cmp x y) 0) x y))\n"),
    {values, OkErr, OkAr, OkNames, OkTnames} = xat_sc_positive("t9c positive", OkSrc),
    {values, ModErr, ModAr, ModNames, ModTnames} = xat_sc_positive("t9c module-scoped", ModSrc),
    case al_truthy(OkErr) of
        true -> OkErr;
        false -> case al_null(member("xa-t9c-ord", OkTnames)) of
            true -> "t9c dropped a trait declaration type name";
            false -> case (not (al_map_get_or(OkAr, "xa-t9c-cmp", -1) =:= 2)) of
                true -> "t9c miscounted the declared arity of a trait method";
                false -> case (not (al_map_get_or(OkAr, "xa-t9c-max", -1) =:= 3)) of
                    true -> "t9c miscounted the arity of a trait-constrained generic def";
                    false -> case al_null(member("xa-t9c-cmp", OkNames)) of
                        true -> "t9c dropped a trait method from the namespace audit";
                        false -> case al_truthy(ModErr) of
                            true -> ModErr;
                            false -> case al_null(member("xa-t9cm/ord", ModTnames)) of
                                true -> "t9c dropped the type name of a trait declared inside a module";
                                false -> case (not (al_map_get_or(ModAr, "xa-t9cm/cmp", -1) =:= 2)) of
                                    true -> "t9c miscounted the declared arity of a module trait method";
                                    false -> case (not (al_map_get_or(ModAr, "xa-t9cm/max", -1) =:= 2)) of
                                        true -> "t9c miscounted the arity of a module constrained generic def";
                                        false -> case al_null(member("xa-t9cm/cmp", ModNames)) of
                                            true -> "t9c dropped a module trait method from the namespace audit";
                                            false -> case al_null(member("xa-t9c-cmp:unbound:qq", BadIss)) of
                                                true -> "t9c missed an unbound variable in an impl method body";
                                                false -> case al_null(member("xa-t9c-call:arity:xa-t9c-cmp", BadIss)) of
                                                    true -> "t9c missed an under-applied call to a trait method";
                                                    false -> case al_null(member("xa-t9c-dbl", BadTr)) of
                                                        true -> "t9c missed non-tail direct self-recursion in an impl method body";
                                                        false -> case al_null(member("trait:bad_hdr", BadDeclIss)) of
                                                            true -> "t9c accepted a trait declaration without a (Name a) header";
                                                            false -> case al_null(member("impl:bad_hdr", BadDeclIss)) of
                                                                true -> "t9c accepted an impl declaration without a (Trait Type) header";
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
        end
    end.

%% Phase 0 lint of the Phase 23 corpus: a missing or malformed `;; regress:` header or NAME.expected fails here, in the
%% cheap static gate, instead of only in a full corpus run. Returns nil, or the first problem found.
% !caps: !fs-ro
xat_phase0_regress_lint(Rdir) ->
    St = sys_stat(Rdir),
    case ((St =:= nil orelse St =:= []) orelse (not ((al_nth(2, St) band 61440) =:= 16384))) of
        true -> nil;
        false -> xat_phase0_regress_lint_loop(Rdir, xat_rg_collect_files(sys_readdir(Rdir), nil))
    end.

%% Applies Phase 23's case checks (header prefix, strict mode list, NAME.expected) to each corpus file in turn.
% !caps: !fs-ro
xat_phase0_regress_lint_loop(Rdir, Files) ->
    case (Files =:= nil orelse Files =:= []) of
        true -> nil;
        false ->
            F = al_car(Files),
            Name = al_sub(F, 0, al_wrap((al_len(F) - 4))),
            Hdr = xat_first_line(read_file(xat_path_join(Rdir, F))),
            HdrOk = xat_startswith(Hdr, ";; regress:"),
            Mpos = string_find(Hdr, "modes=", 0),
            Mres = case al_truthy(HdrOk) of
                true ->
                    xat_rg_modes_loop(
                        case (Mpos < 0) of
                            true -> "o1,o2,gc64k,eval";
                            false -> al_sub(Hdr, al_wrap((Mpos + 6)), al_len(Hdr))
                        end,
                        nil
                    );
                false -> [nil]
            end,
            case (not al_truthy(HdrOk)) of
                true -> (F ++ ": first line must be ';; regress: modes=o1,o2,gc64k,eval' (got '" ++ xat_trunc(Hdr, 80) ++ "')");
                false -> case (not al_null(al_car(Mres))) of
                    true -> (F ++ ": bad header modes: " ++ al_car(Mres));
                    false -> case al_null(al_cdr(Mres)) of
                        true -> (F ++ ": no modes would execute");
                        false -> case (not al_truthy(xat_stat_exists(xat_path_join(Rdir, (Name ++ ".expected"))))) of
                            true -> (F ++ ": missing " ++ Name ++ ".expected");
                            false -> xat_phase0_regress_lint_loop(Rdir, al_cdr(Files))
                        end
                    end
                end
            end
    end.

%% Map the Phase 0 `--dir` source directory to its checkout root (`.` for a bare relative `src`).
xat_sl_root(Dir) ->
    D = al_sub(Dir, 0, xat_strip_trailing_slash(Dir, al_len(Dir))),
    case al_truthy(xat_contains(D, "/")) of
        true -> xat_dirname(D);
        false -> "."
    end.

%% Return the smaller of two fixnum indices.
% local
xat_sl_min(A, B) ->
    case (A < B) of
        true -> A;
        false -> B
    end.

%% Return the next index >= i of byte b (n when absent), reusing a cached hit p that is still at or past i.
% local
xat_sl_next(S, I, N, B, P) ->
    case (P >= I) of
        true -> P;
        false ->
            Q = bytes_find_byte(S, I, B),
            case (Q < 0) of
                true -> N;
                false -> Q
            end
    end.

%% Recognize the shared reader's atom delimiters: whitespace, `"`, `'`, `(`, `)`, `,`, `;` and backtick.
% local
xat_sl_delim_p(Cc) ->
    ((Cc =:= 32) orelse
        (Cc =:= 10) orelse
        (Cc =:= 9) orelse
        (Cc =:= 13) orelse
        (Cc =:= 34) orelse
        (Cc =:= 39) orelse
        (Cc =:= 40) orelse
        (Cc =:= 41) orelse
        (Cc =:= 44) orelse
        (Cc =:= 59) orelse
        (Cc =:= 96)).

%% Count the run of backslashes ending just before index q, stopping at lo.
% local
xat_sl_bs_run(S, Q, Lo, K) ->
    case ((Q > Lo) andalso (al_at(S, al_wrap((Q - 1))) =:= 92)) of
        true -> xat_sl_bs_run(S, al_wrap((Q - 1)), Lo, al_wrap((K + 1)));
        false -> K
    end.

%% Return the index just past the closing `term` of a `"..."` or `|...|` body starting at lo; a `term` preceded by an
%% odd backslash run is escaped (the shared reader's backslash-escapes-next-byte rule). -1 when unterminated.
% local
xat_sl_delim_end(S, I, Lo, Term) ->
    Q = bytes_find_byte(S, I, Term),
    case (Q < 0) of
        true -> -1;
        false -> case ((xat_sl_bs_run(S, Q, Lo, 0) band 1) =:= 0) of
            true -> al_wrap((Q + 1));
            false -> xat_sl_delim_end(S, al_wrap((Q + 1)), Lo, Term)
        end
    end.

%% Report whether a `|` at m opens a quoted symbol: only at a token start (after a delimiter, a `,@` prefix, or the
%% end le of the previous string or `|sym|` token), since the reader keeps a mid-atom `|` inside the atom.
% local
xat_sl_bar_start_p(S, M, Le) ->
    case (M =:= 0) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (M =:= Le) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xat_sl_delim_p(al_at(S, al_wrap((M - 1)))) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            ((M >= 2) andalso
                                (al_at(S, al_wrap((M - 1))) =:= 64) andalso
                                (al_at(S, al_wrap((M - 2))) =:= 44))
                    end
            end
    end.

%% Return the index just past the `)` closing the list being skipped at the given depth, hopping between cached next
%% `(` po, `)` pc, `"` pq, `;` ps and `|` pb hits (each the first at or after the cursor, n when absent); -1 when
%% unterminated. Parens refresh only their own cache; xat-sl-skip-rare handles the reader's other tokens.
% local
xat_sl_skip(S, N, Depth, Po, Pc, Pq, Ps, Pb, Le) ->
    M = xat_sl_min(xat_sl_min(xat_sl_min(Po, Pc), xat_sl_min(Pq, Ps)), Pb),
    case (M >= N) of
        true -> -1;
        false -> case (M =:= Po) of
            true -> Q = bytes_find_byte(S, al_wrap((M + 1)), 40),
            xat_sl_skip(
                S,
                N,
                al_wrap((Depth + 1)),
                case (Q < 0) of
                    true -> N;
                    false -> Q
                end,
                Pc,
                Pq,
                Ps,
                Pb,
                Le
            );
            false -> case (M =:= Pc) of
                true -> case (Depth =:= 1) of
                    true -> al_wrap((M + 1));
                    false ->
                        Q_1 = bytes_find_byte(S, al_wrap((M + 1)), 41),
                        xat_sl_skip(
                            S,
                            N,
                            al_wrap((Depth - 1)),
                            Po,
                            case (Q_1 < 0) of
                                true -> N;
                                false -> Q_1
                            end,
                            Pq,
                            Ps,
                            Pb,
                            Le
                        )
                end;
                false -> xat_sl_skip_rare(S, M, N, Depth, Po, Pc, Pq, Ps, Pb, Le)
            end
        end
    end.

%% Handle a `;` comment, a `"..."` string, or a `|` (a quoted symbol only at a token start) at m inside a skipped
%% list, then resume xat-sl-skip with every stale cache refreshed past the consumed token.
% local
xat_sl_skip_rare(S, M, N, Depth, Po, Pc, Pq, Ps, Pb, Le) ->
    C = al_at(S, M),
    M1 = al_wrap((M + 1)),
    E = case (C =:= 59) of
        true -> Nl = bytes_find_byte(S, M1, 10),
        case (Nl < 0) of
            true -> -1;
            false -> al_wrap((Nl + 1))
        end;
        false -> case ((C =:= 124) andalso (not al_truthy(xat_sl_bar_start_p(S, M, Le)))) of
            true -> M1;
            false -> xat_sl_delim_end(S, M1, M1, C)
        end
    end,
    case (E < 0) of
        true -> -1;
        false ->
            xat_sl_skip(
                S,
                N,
                Depth,
                xat_sl_next(S, E, N, 40, Po),
                xat_sl_next(S, E, N, 41, Pc),
                xat_sl_next(S, E, N, 34, Pq),
                xat_sl_next(S, E, N, 59, Ps),
                xat_sl_next(S, E, N, 124, Pb),
                case ((C =:= 34) orelse ((C =:= 124) andalso (not (E =:= M1)))) of
                    true -> E;
                    false -> Le
                end
            )
    end.

%% Skip the rest of a list from body index i (depth 1), where le is the end of a just-read string or `|sym|` token.
% local
xat_sl_skip_from(S, I, N, Le) ->
    xat_sl_skip(
        S,
        N,
        1,
        xat_sl_next(S, I, N, 40, -1),
        xat_sl_next(S, I, N, 41, -1),
        xat_sl_next(S, I, N, 34, -1),
        xat_sl_next(S, I, N, 59, -1),
        xat_sl_next(S, I, N, 124, -1),
        Le
    ).

%% Skip whitespace and `;` line comments from i, returning the next datum index (n at EOF).
% local
xat_sl_ws(S, I, N) ->
    J = bytes_skip_ws(S, I),
    case ((J < N) andalso (al_at(S, J) =:= 59)) of
        true ->
            E = bytes_find_byte(S, J, 10),
            case (E < 0) of
                true -> N;
                false -> xat_sl_ws(S, al_wrap((E + 1)), N)
            end;
        false -> J
    end.

%% Return the index just past the datum at i (after any `'`, backtick, `,` or `,@` prefixes), or -1 when it is missing
%% or unterminated.
% local
xat_sl_skip_datum(S, I, N) ->
    J = xat_sl_ws(S, I, N),
    case (J >= N) of
        true -> -1;
        false ->
            C = al_at(S, J),
            J1 = al_wrap((J + 1)),
            case (C =:= 40) of
                true -> xat_sl_skip_from(S, J1, N, -1);
                false -> case (C =:= 41) of
                    true -> -1;
                    false -> case ((C =:= 35) andalso (J1 < N) andalso (al_at(S, J1) =:= 40)) of
                        true -> xat_sl_skip_from(S, al_wrap((J + 2)), N, -1);
                        false -> case ((C =:= 39) orelse (C =:= 96)) of
                            true -> xat_sl_skip_datum(S, J1, N);
                            false -> case (C =:= 44) of
                                true -> xat_sl_skip_datum(
                                    S,
                                    case ((J1 < N) andalso (al_at(S, J1) =:= 64)) of
                                        true -> al_wrap((J + 2));
                                        false -> J1
                                    end,
                                    N
                                );
                                false -> case ((C =:= 34) orelse (C =:= 124)) of
                                    true -> xat_sl_delim_end(S, J1, J1, C);
                                    false -> bytes_scan_atom(S, J)
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Read the symbol at i (bare atom or unescaped `|sym|`) as `(values text end)`; text is nil for any other datum.
% local
xat_sl_token(S, I, N) ->
    J = xat_sl_ws(S, I, N),
    case (J >= N) of
        true -> {values, nil, J};
        false ->
            C = al_at(S, J),
            case (C =:= 124) of
                true -> {values, Ni, Sv} = xa_std_read_delimited(S, al_wrap((J + 1)), N, 124),
                case (Ni =:= nil orelse Ni =:= []) of
                    true -> {values, nil, N};
                    false -> {values, Sv, Ni}
                end;
                false -> case al_truthy(xat_sl_delim_p(C)) of
                    true -> {values, nil, J};
                    false -> E = bytes_scan_atom(S, J),
                    {values, al_sub(S, J, E), E}
                end
            end
    end.

%% Recognize the definition heads the fn cap applies to (`def`, `def-`, `defun`, `defun-local`, `defmacro`).
% local
xat_sl_def_head_p(H) ->
    ((H =:= "def") orelse
        (H =:= "def-") orelse
        (H =:= "defun") orelse
        (H =:= "defun-local") orelse
        (H =:= "defmacro")).

%% Return the name after a definition head, also inside a generic `(name a !e)` header, or nil.
% local
xat_sl_def_name(S, I, N) ->
    J = xat_sl_ws(S, I, N),
    {values, Nm, _E} = xat_sl_token(
        S,
        case ((J < N) andalso (al_at(S, J) =:= 40)) of
            true -> al_wrap((J + 1));
            false -> J
        end,
        N
    ),
    Nm.

%% Parse an `impl` header at i into `(values trait types end)` (trait nil when malformed): the concrete
%% `(Trait T1 ... Tn)` or, for a parameterized `(impl (vars ...) (Trait P1 ... Pn) ...)`, the trait application after
%% the variable list (the shared Wave-T15 rule: the second element is a list headed by a symbol that is no
%% definition keyword and no keyword). Each target keeps its raw source text, the tuple space-joined, so distinct
%% instantiations never share a scope and a single-target key reads exactly as before.
% local
xat_sl_impl_hdr(S, I, N) ->
    J = xat_sl_ws(S, I, N),
    case ((J >= N) orelse (not (al_at(S, J) =:= 40))) of
        true -> {values, nil, nil, J};
        false ->
            Xe = xat_sl_skip_datum(S, J, N),
            K = case (Xe < 0) of
                true -> N;
                false -> xat_sl_ws(S, Xe, N)
            end,
            case al_truthy(xat_sl_pimpl_y_p(S, K, N)) of
                true -> xat_sl_hdr_list(S, K, N);
                false -> xat_sl_hdr_list(S, J, N)
            end
    end.

%% Report whether the datum at k is a list headed by a symbol that is no definition keyword (by base name) and no
%% keyword: the trait application of a parameterized impl.
% local
xat_sl_pimpl_y_p(S, K, N) ->
    case (K < N) of
        true ->
            case (al_at(S, K) =:= 40) of
                true ->
                    begin
                        {values, H, _He} = xat_sl_token(S, al_wrap((K + 1)), N),
                        ((not (H =:= nil orelse H =:= [])) andalso
                            (al_len(H) > 0) andalso
                            (not (al_at(H, 0) =:= 58)) andalso
                            (not al_truthy(xat_sl_def_head_p(string:lowercase(xat_sl_base_name(H))))))
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Base name of a possibly module-qualified symbol text: everything after its last `/`.
% local
xat_sl_base_name(H) ->
    Sl = xat_sl_last_slash(H, 0, -1),
    case (Sl < 0) of
        true -> H;
        false -> al_sub(H, al_wrap((Sl + 1)), al_len(H))
    end.

%% Index of the last `/` of a string, or -1.
% local
xat_sl_last_slash(H, I, Best) ->
    case (I >= al_len(H)) of
        true -> Best;
        false -> case (al_at(H, I) =:= 47) of
            true -> xat_sl_last_slash(H, al_wrap((I + 1)), I);
            false -> xat_sl_last_slash(H, al_wrap((I + 1)), Best)
        end
    end.

%% Read the trait application list at j as `(values trait "T1 ... Tn" end)`, trait nil when malformed or empty.
% local
xat_sl_hdr_list(S, J, N) ->
    {values, Tr, Te} = xat_sl_token(S, al_wrap((J + 1)), N),
    case (Tr =:= nil orelse Tr =:= []) of
        true -> {values, nil, nil, J};
        false -> xat_sl_hdr_tys(S, Te, N, Tr, nil, J)
    end.

%% Collect the raw target texts of a trait application up to its `)`.
% local
xat_sl_hdr_tys(S, I, N, Tr, Acc, J0) ->
    K = xat_sl_ws(S, I, N),
    case (K >= N) of
        true -> {values, nil, nil, J0};
        false -> case (al_at(S, K) =:= 41) of
            true -> case (Acc =:= nil orelse Acc =:= []) of
                true -> {values, nil, nil, J0};
                false -> {values, Tr, string_join(lists:reverse(Acc), " "), al_wrap((K + 1))}
            end;
            false -> Ke = xat_sl_skip_datum(S, K, N),
            case (Ke < 0) of
                true -> {values, nil, nil, J0};
                false -> xat_sl_hdr_tys(S, Ke, N, Tr, al_cons(al_sub(S, K, Ke), Acc), J0)
            end
        end
    end.

%% Classify the list at j by its head: a definition is recorded as `(vec scope name start end)` and skipped whole (so
%% quoted templates inside it never count), `module`/`impl` bodies are walked at their allowed depth, and any other list
%% is skipped; returns `(values end acc err)`.
% local
xat_sl_form(S, J, N, Mode, Scope, Mname, Acc) ->
    {values, Head, He} = xat_sl_token(S, al_wrap((J + 1)), N),
    H = case (Head =:= nil orelse Head =:= []) of
        true -> "";
        false -> string:lowercase(Head)
    end,
    case al_truthy(xat_sl_def_head_p(H)) of
        true -> E = xat_sl_skip_from(S, He, N, He),
        case (E < 0) of
            true -> {values, N, Acc, "unterminated definition"};
            false ->
                Nm = xat_sl_def_name(S, He, N),
                {values, E, case (Nm =:= nil orelse Nm =:= []) of
    true -> Acc;
    false -> al_cons(al_vec([Scope, string:lowercase(Nm), J, E]), Acc)
end, nil}
        end;
        false -> case ((Mode =:= 0) andalso (H =:= "module")) of
            true -> {values, Mn, Me} = xat_sl_token(S, He, N),
            case (Mn =:= nil orelse Mn =:= []) of
                true -> xat_sl_skip_list(S, J, N, Acc);
                false -> xat_sl_body(S, Me, N, 1, format_sexp([mod, Mn]), Mn, Acc)
            end;
            false -> case ((Mode < 2) andalso (H =:= "impl")) of
                true -> {values, Tr, Ty, Ie} = xat_sl_impl_hdr(S, He, N),
                case (Tr =:= nil orelse Tr =:= []) of
                    true -> xat_sl_skip_list(S, J, N, Acc);
                    false -> case (Mode =:= 0) of
                        true -> xat_sl_body(S, Ie, N, 2, format_sexp([impl, Tr, Ty]), Mname, Acc);
                        false -> xat_sl_body(S, Ie, N, 3, format_sexp(['mod-impl', Mname, Tr, Ty]), Mname, Acc)
                    end
                end;
                false -> xat_sl_skip_list(S, J, N, Acc)
            end
        end
    end.

%% Skip the uninteresting list opening at j, returning `(values end acc err)`.
% local
xat_sl_skip_list(S, J, N, Acc) ->
    E = xat_sl_skip_from(S, al_wrap((J + 1)), N, -1),
    case (E < 0) of
        true -> {values, N, Acc, "unterminated list"};
        false -> {values, E, Acc, nil}
    end.

%% Walk a form sequence from i (mode 0 top level to EOF; 1 module, 2 impl, 3 module impl bodies ending at their `)`),
%% collecting definitions onto acc; returns `(values end acc err)`.
% local
xat_sl_body(S, I, N, Mode, Scope, Mname, Acc) ->
    J = xat_sl_ws(S, I, N),
    case (J >= N) of
        true ->
            {values, N, Acc, case (Mode =:= 0) of
    true -> nil;
    false -> ("unterminated " ++ Scope ++ " body")
end};
        false ->
            C = al_at(S, J),
            case (C =:= 41) of
                true -> case (Mode =:= 0) of
                    true -> {values, J, Acc, "unbalanced ')'"};
                    false -> {values, al_wrap((J + 1)), Acc, nil}
                end;
                false -> case (C =:= 40) of
                    true -> {values, E, Acc2, Err} = xat_sl_form(S, J, N, Mode, Scope, Mname, Acc),
                    case (Err =:= nil orelse Err =:= []) of
                        true -> xat_sl_body(S, E, N, Mode, Scope, Mname, Acc2);
                        false -> {values, J, Acc2, Err}
                    end;
                    false -> E_1 = xat_sl_skip_datum(S, J, N),
                    case (E_1 < 0) of
                        true -> {values, J, Acc, "unterminated datum"};
                        false -> xat_sl_body(S, E_1, N, Mode, Scope, Mname, Acc)
                    end
                end
            end
    end.

%% Count LF bytes in s[i, lim) by hopping between hits, accumulating onto acc.
% local
xat_sl_count_nl(S, I, Lim, Acc) ->
    Q = bytes_find_byte(S, I, 10),
    case ((Q < 0) orelse (Q >= Lim)) of
        true -> Acc;
        false -> xat_sl_count_nl(S, al_wrap((Q + 1)), Lim, al_wrap((Acc + 1)))
    end.

%% Physical line count with `wc -l` semantics plus one for a non-empty final line lacking its LF.
xat_sl_loc(S) ->
    N = al_len(S),
    K = xat_sl_count_nl(S, 0, N, 0),
    case ((N > 0) andalso (not (al_at(S, al_wrap((N - 1))) =:= 10))) of
        true -> al_wrap((K + 1));
        false -> K
    end.

%% Scan one source text into `(values defs err)` with defs in source order, skipping a line-0 `#!` like the reader.
xat_sl_scan_defs(S) ->
    N = al_len(S),
    E0 = case ((N >= 2) andalso al_truthy(string_eq_at(S, 0, "#!"))) of
        true -> bytes_find_byte(S, 0, 10);
        false -> 0
    end,
    I0 = case (E0 < 0) of
        true -> N;
        false -> E0
    end,
    {values, E, Acc, Err} = xat_sl_body(S, I0, N, 0, "top", "", nil),
    {values, lists:reverse(Acc), case (Err =:= nil orelse Err =:= []) of
    true -> nil;
    false -> (Err ++ " near line " ++ al_str(al_wrap((xat_sl_count_nl(S, 0, xat_sl_min(E, N), 0) + 1))))
end}.

%% Attach line facts to ordered definitions with one forward LF cursor: each becomes `(vec scope name line span w)`,
%% where w is the docblock waiver state (0, 1, or an error string) when wok says the text has a waiver marker.
% local
xat_sl_spans(S, Defs, Pos, Line, Wok, Acc) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            D = al_car(Defs),
            St = al_at(D, 2),
            Cl = al_wrap((al_at(D, 3) - 1)),
            L1 = xat_sl_count_nl(S, Pos, St, Line),
            L2 = xat_sl_count_nl(S, St, Cl, L1),
            xat_sl_spans(
                S,
                al_cdr(Defs),
                Cl,
                L2,
                Wok,
                al_cons(al_vec([
                    al_at(D, 0),
                    al_at(D, 1),
                    al_wrap((L1 + 1)),
                    al_wrap((al_wrap((L2 - L1)) + 1)),
                    case al_truthy(Wok) of
                        true -> xat_sl_waiver(S, St);
                        false -> 0
                    end
                ]), Acc)
            )
    end.

%% Pure per-file facts for the lint fold (run in parallel): `(vec path loc scan-err defs)` with spanned definitions.
% local
xat_sl_file_facts(Src) ->
    Path = al_car(Src),
    S = al_cdr(Src),
    Loc = xat_sl_loc(S),
    {values, Defs, Err} = xat_sl_scan_defs(S),
    case (Err =:= nil orelse Err =:= []) of
        true -> al_vec([Path, Loc, nil, xat_sl_spans(S, Defs, 0, 0, xat_contains(S, "lint:allow-long-fn"), nil)]);
        false -> al_vec([Path, Loc, Err, nil])
    end.

%% Return the index of the first byte of the line containing p.
% local
xat_sl_line_start(S, P) ->
    case (P =< 0) of
        true -> 0;
        false -> case (al_at(S, al_wrap((P - 1))) =:= 10) of
            true -> P;
            false -> xat_sl_line_start(S, al_wrap((P - 1)))
        end
    end.

%% Report whether s[i, j) holds only spaces and tabs.
% local
xat_sl_blank_p(S, I, J) ->
    case (I >= J) of
        true -> true;
        false -> case ((al_at(S, I) =:= 32) orelse (al_at(S, I) =:= 9)) of
            true -> xat_sl_blank_p(S, al_wrap((I + 1)), J);
            false -> nil
        end
    end.

%% Walk the contiguous `;;` docblock ending just above line start ls (a blank or code line ends it); returns found
%% (0 none, 1 waived) or an error string for a waiver marker without a reason.
% local
xat_sl_doc_waiver(S, Ls, Found) ->
    case (Ls =< 0) of
        true -> Found;
        false ->
            Ps = xat_sl_line_start(S, al_wrap((Ls - 1))),
            Ln = xat_trim(al_sub(S, Ps, al_wrap((Ls - 1)))),
            case (not al_truthy(xat_startswith(Ln, ";;"))) of
                true -> Found;
                false -> case al_truthy(xat_startswith(Ln, ";; lint:allow-long-fn")) of
                    true -> Rest = al_sub(Ln, 21, al_len(Ln)),
                    case ((xat_trim(Rest) =:= "") orelse (not al_truthy(xat_is_ws_cc(al_at(Rest, 0))))) of
                        true -> "`;; lint:allow-long-fn` waiver needs a non-empty reason";
                        false -> xat_sl_doc_waiver(S, Ps, 1)
                    end;
                    false -> xat_sl_doc_waiver(S, Ps, Found)
                end
            end
    end.

%% Waiver state of the definition starting at p: its `(` must lead its line so the adjacent docblock attaches.
% local
xat_sl_waiver(S, P) ->
    Ls = xat_sl_line_start(S, P),
    case al_truthy(xat_sl_blank_p(S, Ls, P)) of
        true -> xat_sl_doc_waiver(S, Ls, 0);
        false -> 0
    end.

%% File LOC cap for a repo-relative path: 2,000 under lib/, 3,000 under src/ and tools/.
% local
xat_sl_file_cap(P) ->
    case al_truthy(xat_startswith(P, "lib/")) of
        true -> 2000;
        false -> 3000
    end.

%% Report whether a ratchet path is canonical: relative, `.aln`, under src/, tools/ or lib/, with no `./`, `..` or `//`.
% local
xat_sl_canon_path_p(P) ->
    case is_list(P) of
        true ->
            case (al_len(P) > 4) of
                true ->
                    case al_truthy(xat_endswith(P, ".aln")) of
                        true ->
                            case (al_truthy(xat_startswith(P, "src/")) orelse
                                al_truthy(xat_startswith(P, "tools/")) orelse
                                al_truthy(xat_startswith(P, "lib/"))) of
                                true ->
                                    ((not al_truthy(xat_contains(P, "//"))) andalso
                                        (not al_truthy(xat_contains(P, "/./"))) andalso
                                        (not al_truthy(xat_contains(P, ".."))));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Report whether every element of a proper list is a string.
% local
xat_sl_all_str_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case ((is_list(Xs) andalso Xs =/= []) andalso is_list(al_car(Xs))) of
            true -> xat_sl_all_str_p(al_cdr(Xs));
            false -> nil
        end
    end.

%% Validate a ratchet scope datum (`top`, `(mod M)`, `(impl T Ty)`, `(mod-impl M T Ty)`, string fields) and return its
%% canonical printed text (the same text the scanner builds), or nil.
% local
xat_sl_scope_text(Sc) ->
    case is_atom(Sc) of
        true -> case (al_str(Sc) =:= "top") of
            true -> "top";
            false -> nil
        end;
        false -> case ((is_list(Sc) andalso Sc =/= []) andalso
            is_atom(al_car(Sc)) andalso
            al_truthy(xat_sl_all_str_p(al_cdr(Sc)))) of
            true -> H = al_str(al_car(Sc)),
            K = xat_list_len(al_cdr(Sc)),
            case (((H =:= "mod") andalso (K =:= 1)) orelse
                ((H =:= "impl") andalso (K =:= 2)) orelse
                ((H =:= "mod-impl") andalso (K =:= 3))) of
                true -> format_sexp(Sc);
                false -> nil
            end;
            false -> nil
        end
    end.

%% Report whether x is an integer limit in (lo, 10^9].
% local
xat_sl_limit_p(X, Lo) ->
    (is_number(X) andalso (not is_float(X)) andalso (X > Lo) andalso (X =< 1000000000)).

%% Join the path, scope text and lowercase name of a definition into its ratchet map key.
% local
xat_sl_key(Path, Scope, Name) ->
    (Path ++ "\t" ++ Scope ++ "\t" ++ Name).

%% Validate `(files ...)` entries `("path" ceiling)` into `(values err fmap order)`, rejecting non-canonical paths,
%% duplicates and ceilings that do not exceed the path's file cap.
% local
xat_sl_parse_files(Es, Fmap, Order) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> {values, nil, Fmap, lists:reverse(Order)};
        false ->
            E = al_car(Es),
            Txt = format_sexp(E),
            Ok = case (is_list(E) andalso E =/= []) of
                true ->
                    case (xat_list_len(E) =:= 2) of
                        true ->
                            case al_truthy(xat_sl_canon_path_p(al_car(E))) of
                                true ->
                                    xat_sl_limit_p(al_nth(1, E), 0);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            case (not al_truthy(Ok)) of
                true -> {values, ("bad (files ...) entry " ++ Txt ++ " (want (\"<canonical path>\" <positive ceiling>))"), Fmap, Order};
                false -> case maps:is_key(al_car(E), Fmap) of
                    true -> {values, ("duplicate (files ...) entry " ++ Txt), Fmap, Order};
                    false -> case (al_nth(1, E) =< xat_sl_file_cap(al_car(E))) of
                        true -> {values, ("(files ...) entry " ++ Txt ++ " is within the " ++ al_str(xat_sl_file_cap(al_car(E))) ++ "-LOC cap; remove it"), Fmap, Order};
                        false -> xat_sl_parse_files(al_cdr(Es), al_put(Fmap, al_car(E), al_nth(1, E)), al_cons(al_car(E), Order))
                    end
                end
            end
    end.

%% Validate `(funcs ...)` entries `("path" scope "name" ceiling)` into `(values err fnmap order)`, rejecting bad scopes,
%% non-lowercase names, duplicate keys and ceilings that do not exceed the 150-LOC fn cap.
% local
xat_sl_parse_funcs(Es, Fnmap, Order) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> {values, nil, Fnmap, lists:reverse(Order)};
        false ->
            E = al_car(Es),
            Txt = format_sexp(E),
            Ok = case (is_list(E) andalso E =/= []) of
                true ->
                    case (xat_list_len(E) =:= 4) of
                        true ->
                            case al_truthy(xat_sl_canon_path_p(al_car(E))) of
                                true ->
                                    case (not al_null(xat_sl_scope_text(al_nth(1, E)))) of
                                        true ->
                                            case is_list(al_nth(2, E)) of
                                                true ->
                                                    case (al_len(al_nth(2, E)) > 0) of
                                                        true ->
                                                            case (al_nth(2, E) =:= string:lowercase(al_nth(2, E))) of
                                                                true ->
                                                                    xat_sl_limit_p(al_nth(3, E), 0);
                                                                false -> nil
                                                            end;
                                                        false -> nil
                                                    end;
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
            Key = case al_truthy(Ok) of
                true -> xat_sl_key(al_car(E), xat_sl_scope_text(al_nth(1, E)), al_nth(2, E));
                false -> ""
            end,
            case (not al_truthy(Ok)) of
                true -> {values, ("bad (funcs ...) entry " ++ Txt ++ " (want (\"<canonical path>\" <scope> \"<lowercase name>\" <ceiling>))"), Fnmap, Order};
                false -> case maps:is_key(Key, Fnmap) of
                    true -> {values, ("duplicate (funcs ...) entry " ++ Txt), Fnmap, Order};
                    false -> case (al_nth(3, E) =< 150) of
                        true -> {values, ("(funcs ...) entry " ++ Txt ++ " is within the 150-LOC fn cap; remove it"), Fnmap, Order};
                        false -> xat_sl_parse_funcs(
                            al_cdr(Es),
                            al_put(Fnmap, Key, al_nth(3, E)),
                            al_cons(al_vec([Key, Txt, al_nth(3, E), al_car(E)]), Order)
                        )
                    end
                end
            end
    end.

%% Report whether form f is a list headed by the symbol named h.
% local
xat_sl_head_p(F, H) ->
    ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)) andalso (al_str(al_car(F)) =:= H)).

%% Parse and validate tools/size_ratchet.sexp text into a state map (`max-waivers`, `fmap`, `forder`, `fnmap`,
%% `fnorder`) or an error string, enforcing the exact `(size-ratchet (caps ...) (max-waivers N) (files ...) (funcs ...))`
%% shape with the fixed caps.
xat_sl_parse_ratchet(Txt) ->
    R = xa_std_parse_lisp_try(Txt),
    case (not (al_at(R, 0) =:= ok)) of
        true -> ("tools/size_ratchet.sexp: unreadable: " ++ al_at(R, 1));
        false ->
            Forms = al_at(R, 1),
            F = case ((is_list(Forms) andalso Forms =/= []) andalso al_null(al_cdr(Forms))) of
                true -> al_car(Forms);
                false -> nil
            end,
            Ok = case al_truthy(xat_sl_head_p(F, "size-ratchet")) of
                true ->
                    case (xat_list_len(F) =:= 5) of
                        true ->
                            case al_truthy(xat_sl_head_p(al_nth(1, F), "caps")) of
                                true ->
                                    case al_truthy(xat_sl_head_p(al_nth(2, F), "max-waivers")) of
                                        true ->
                                            case al_truthy(xat_sl_head_p(al_nth(3, F), "files")) of
                                                true ->
                                                    xat_sl_head_p(al_nth(4, F), "funcs");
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
            Mw = case al_truthy(Ok) of
                true -> al_nth(2, F);
                false -> nil
            end,
            case (not al_truthy(Ok)) of
                true -> "tools/size_ratchet.sexp: want exactly one (size-ratchet (caps ...) (max-waivers N) (files ...) (funcs ...)) form";
                false -> case (not (format_sexp(al_nth(1, F)) =:= "(caps (lib-file 2000) (src-file 3000) (tools-file 3000) (fn 150))")) of
                    true -> "tools/size_ratchet.sexp: (caps ...) must stay exactly (caps (lib-file 2000) (src-file 3000) (tools-file 3000) (fn 150))";
                    false -> case (not ((xat_list_len(Mw) =:= 2) andalso al_truthy(xat_sl_limit_p(al_nth(1, Mw), -1)))) of
                        true -> "tools/size_ratchet.sexp: want (max-waivers <non-negative integer>)";
                        false -> {values, E1, Fmap, Forder} = xat_sl_parse_files(al_cdr(al_nth(3, F)), #{}, nil),
                        {values, E2, Fnmap, Fnorder} = case (E1 =:= nil orelse E1 =:= []) of
                            true -> xat_sl_parse_funcs(al_cdr(al_nth(4, F)), #{}, nil);
                            false -> {values, nil, nil, nil}
                        end,
                        case (not (E1 =:= nil orelse E1 =:= [])) of
                            true -> ("tools/size_ratchet.sexp: " ++ E1);
                            false -> case (not (E2 =:= nil orelse E2 =:= [])) of
                                true -> ("tools/size_ratchet.sexp: " ++ E2);
                                false -> M = al_put(#{}, "max-waivers", al_nth(1, Mw)),
                                M_1 = al_put(M, "fmap", Fmap),
                                M_2 = al_put(M_1, "forder", Forder),
                                M_3 = al_put(M_2, "fnmap", Fnmap),
                                al_put(M_3, "fnorder", Fnorder)
                            end
                        end
                    end
                end
            end
    end.

%% Push one violation onto the lint state's error list.
% local
xat_sl_err(St, Msg) ->
    al_put(St, "errs", al_cons(Msg, maps:get("errs", St, nil))).

%% Check one definition: waiver accounting, ratcheted keys (max span recorded for the final pass, looked up only in
%% files with funcs entries) and the fn cap.
% local
xat_sl_check_def(St, Path, D, Rat) ->
    Scope = al_at(D, 0),
    Nm = al_at(D, 1),
    Span = al_at(D, 3),
    Wr = al_at(D, 4),
    W = case is_list(Wr) of
        true -> 0;
        false -> Wr
    end,
    Key = case al_truthy(Rat) of
        true -> xat_sl_key(Path, Scope, Nm);
        false -> ""
    end,
    St_1 = case (W =:= 1) of
        true -> al_put(St, "waivers", al_wrap((maps:get("waivers", St, nil) + 1)));
        false -> St
    end,
    case is_list(Wr) of
        true -> xat_sl_err(
            St_1,
            (Path ++ ":" ++ al_str(al_at(D, 2)) ++ " " ++ Scope ++ " \"" ++ Nm ++ "\": " ++ Wr)
        );
        false -> case (al_truthy(Rat) andalso maps:is_key(Key, maps:get("fnmap", St_1, nil))) of
            true -> Fs = maps:get("fspan", St_1, nil),
            al_put(St_1, "fspan", al_put(Fs, Key, case (W =:= 1) of
    true -> -1;
    false -> case maps:is_key(Key, Fs) of
        true -> xat_sl_max_span(maps:get(Key, Fs, nil), Span);
        false -> Span
    end
end));
            false -> case ((Span > 150) andalso (W =:= 0)) of
                true -> xat_sl_err(
                    St_1,
                    (Path ++ ":" ++ al_str(al_at(D, 2)) ++ " " ++ Scope ++ " \"" ++ Nm ++ "\": " ++ al_str(Span) ++ " LOC exceeds the 150-LOC fn cap (decompose it into named helpers;" ++ " tools/size_ratchet.sexp admits no new exemptions)")
                );
                false -> St_1
            end
        end
    end.

%% Combine two recorded spans for a duplicated key, keeping the waiver sentinel -1 sticky.
% local
xat_sl_max_span(A, B) ->
    case (A < 0) of
        true -> A;
        false -> case (A > B) of
            true -> A;
            false -> B
        end
    end.

%% Fold xat-sl-check-def over a file's definitions.
% local
xat_sl_check_defs(St, Path, Ds, Rat) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> St;
        false -> xat_sl_check_defs(xat_sl_check_def(St, Path, al_car(Ds), Rat), Path, al_cdr(Ds), Rat)
    end.

%% Fold one file's facts: record ratcheted file LOC, flag new over-cap files and scan errors, then check definitions.
% local
xat_sl_check_file(St, F) ->
    Path = al_at(F, 0),
    Loc = al_at(F, 1),
    Cap = xat_sl_file_cap(Path),
    St_1 = al_put(St, "nfiles", al_wrap((maps:get("nfiles", St, nil) + 1))),
    St_2 = case maps:is_key(Path, maps:get("fmap", St_1, nil)) of
        true -> al_put(St_1, "floc", al_put(maps:get("floc", St_1, nil), Path, Loc));
        false -> case (Loc > Cap) of
            true -> xat_sl_err(
                St_1,
                (Path ++ ": " ++ al_str(Loc) ++ " LOC exceeds the " ++ al_str(Cap) ++ "-LOC file cap (split it; tools/size_ratchet.sexp admits no new exemptions)")
            );
            false -> St_1
        end
    end,
    case (not al_null(al_at(F, 2))) of
        true -> xat_sl_err(St_2, (Path ++ ": size-lint scanner: " ++ al_at(F, 2)));
        false ->
            xat_sl_check_defs(
                al_put(St_2, "ndefs", al_wrap((maps:get("ndefs", St_2, nil) + xat_list_len(al_at(F, 3))))),
                Path,
                al_at(F, 3),
                maps:is_key(Path, maps:get("fnpaths", St_2, nil))
            )
    end.

%% Final pass over `(files ...)` entries in ratchet order: stale, now-under-cap, and over-ceiling checks.
% local
xat_sl_final_files(St, Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> St;
        false ->
            P = al_car(Ps),
            C = maps:get(P, maps:get("fmap", St, nil), nil),
            Cap = xat_sl_file_cap(P),
            Fl = maps:get("floc", St, nil),
            St_1 = case (not maps:is_key(P, Fl)) of
                true -> xat_sl_err(
                    St,
                    ("stale tools/size_ratchet.sexp (files ...) entry " ++ P ++ ": file not found; remove it")
                );
                false -> case (maps:get(P, Fl, nil) =< Cap) of
                    true -> xat_sl_err(
                        St,
                        (P ++ ": " ++ al_str(maps:get(P, Fl, nil)) ++ " LOC is now within the " ++ al_str(Cap) ++ "-LOC cap; remove its (files ...) entry from tools/size_ratchet.sexp")
                    );
                    false -> case (maps:get(P, Fl, nil) > C) of
                        true -> xat_sl_err(
                            St,
                            (P ++ ": " ++ al_str(maps:get(P, Fl, nil)) ++ " LOC exceeds its tools/size_ratchet.sexp ceiling " ++ al_str(C) ++ " (ceilings only ratchet down)")
                        );
                        false -> St
                    end
                end
            end,
            xat_sl_final_files(St_1, al_cdr(Ps))
    end.

%% Final pass over `(funcs ...)` entries in ratchet order: stale, waived, now-under-cap, and over-ceiling checks.
% local
xat_sl_final_funcs(St, Es) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> St;
        false ->
            E = al_car(Es),
            Key = al_at(E, 0),
            Txt = al_at(E, 1),
            C = al_at(E, 2),
            Fs = maps:get("fspan", St, nil),
            Sp = case maps:is_key(Key, Fs) of
                true -> maps:get(Key, Fs, nil);
                false -> 0
            end,
            St_1 = case (not maps:is_key(Key, Fs)) of
                true -> xat_sl_err(
                    St,
                    ("stale tools/size_ratchet.sexp (funcs ...) entry " ++ Txt ++ ": definition not found; remove it")
                );
                false -> case (Sp < 0) of
                    true -> xat_sl_err(St, (Txt ++ ": waived definition must not also have a (funcs ...) entry"));
                    false -> case (Sp =< 150) of
                        true -> xat_sl_err(
                            St,
                            (Txt ++ ": " ++ al_str(Sp) ++ " LOC is now within the 150-LOC fn cap;" ++ " remove its (funcs ...) entry from tools/size_ratchet.sexp")
                        );
                        false -> case (Sp > C) of
                            true -> xat_sl_err(
                                St,
                                (Txt ++ ": " ++ al_str(Sp) ++ " LOC exceeds its tools/size_ratchet.sexp ceiling " ++ al_str(C) ++ " (ceilings only ratchet down)")
                            );
                            false -> St
                        end
                    end
                end
            end,
            xat_sl_final_funcs(St_1, al_cdr(Es))
    end.

%% Fold xat-sl-check-file over the facts list in source order.
% local
xat_sl_check_files(St, Fs) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> St;
        false -> xat_sl_check_files(xat_sl_check_file(St, al_car(Fs)), al_cdr(Fs))
    end.

%% Insert an `(idx size . src)` item into a list kept in descending size order.
% local
xat_sl_ins_desc(X, Xs, Acc) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (al_car(al_cdr(X)) >= al_car(al_cdr(al_car(Xs))))) of
        true -> xat_rev_prepend(Acc, al_cons(X, Xs));
        false -> xat_sl_ins_desc(X, al_cdr(Xs), al_cons(al_car(Xs), Acc))
    end.

%% Tag each source with its index and byte size, sorted largest first for longest-processing-time packing.
% local
xat_sl_by_size(Srcs, I, Acc) ->
    case (Srcs =:= nil orelse Srcs =:= []) of
        true -> Acc;
        false ->
            xat_sl_by_size(
                al_cdr(Srcs),
                al_wrap((I + 1)),
                xat_sl_ins_desc([I | al_cons(al_len(al_cdr(al_car(Srcs))), al_car(Srcs))], Acc, nil)
            )
    end.

%% Add item x to the least-loaded `(load . items)` group (first on ties), rebuilding the group list.
% local
xat_sl_add_min(Gs, X) ->
    Lo = xat_sl_min_load(Gs, al_car(al_car(Gs))),
    xat_sl_add_at(Gs, X, Lo, nil).

%% Return the smallest group load.
% local
xat_sl_min_load(Gs, M) ->
    case (Gs =:= nil orelse Gs =:= []) of
        true -> M;
        false -> xat_sl_min_load(al_cdr(Gs), xat_sl_min(M, al_car(al_car(Gs))))
    end.

%% Put x into the first group whose load equals lo.
% local
xat_sl_add_at(Gs, X, Lo, Acc) ->
    G = al_car(Gs),
    case (al_car(G) =:= Lo) of
        true ->
            xat_rev_prepend(
                Acc,
                al_cons([al_wrap((Lo + al_car(al_cdr(X)))) | al_cons(X, al_cdr(G))], al_cdr(Gs))
            );
        false -> xat_sl_add_at(al_cdr(Gs), X, Lo, al_cons(G, Acc))
    end.

%% Pack size-sorted items greedily into the least-loaded group.
% local
xat_sl_pack(Items, Gs) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> Gs;
        false -> xat_sl_pack(al_cdr(Items), xat_sl_add_min(Gs, al_car(Items)))
    end.

%% Pure worker: facts for one packed group as `(idx . facts)` pairs.
% local
xat_sl_group_facts(G) ->
    xat_sl_group_facts_loop(al_cdr(G), nil).

%% Accumulate `(idx . facts)` for each `(idx size . src)` item of a group.
% local
xat_sl_group_facts_loop(Items, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> Acc;
        false ->
            X = al_car(Items),
            xat_sl_group_facts_loop(
                al_cdr(Items),
                al_cons(al_cons(al_car(X), xat_sl_file_facts(al_cdr(al_cdr(X)))), Acc)
            )
    end.

%% Index every `(idx . facts)` pair of every group result into one map.
% local
xat_sl_index_facts(Rs, I, M) ->
    case (I >= al_len(Rs)) of
        true -> M;
        false -> xat_sl_index_facts(Rs, al_wrap((I + 1)), xat_sl_index_pairs(al_at(Rs, I), M))
    end.

%% Insert a group's `(idx . facts)` pairs into the index map.
% local
xat_sl_index_pairs(Ps, M) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> M;
        false -> xat_sl_index_pairs(al_cdr(Ps), al_put(M, al_car(al_car(Ps)), al_cdr(al_car(Ps))))
    end.

%% Rebuild the facts list in source order from the index map.
% local
xat_sl_facts_in_order(M, I, Acc) ->
    case (I < 0) of
        true -> Acc;
        false -> xat_sl_facts_in_order(M, al_wrap((I - 1)), al_cons(maps:get(I, M, nil), Acc))
    end.

%% Compute per-file facts in parallel: files are packed largest first into 32 byte-balanced groups (pmap-vec splits
%% its input into contiguous chunks, so one group per chunk keeps the critical path near the largest file).
% local
xat_sl_facts_par(Srcs) ->
    N = xat_list_len(Srcs),
    Gs = xat_sl_pack(xat_sl_by_size(Srcs, 0, nil), xat_sl_rep_list([0], 32, nil)),
    Rs = pmap_vec(fun xat_sl_group_facts/1, al_apply(vec, Gs)),
    xat_sl_facts_in_order(xat_sl_index_facts(Rs, 0, #{}), al_wrap((N - 1)), nil).

%% Build a list of k copies of x.
% local
xat_sl_rep_list(X, K, Acc) ->
    case (K =< 0) of
        true -> Acc;
        false -> xat_sl_rep_list(X, al_wrap((K - 1)), al_cons(X, Acc))
    end.

%% Collect the set of paths that own at least one `(funcs ...)` entry.
% local
xat_sl_fn_paths(Es, M) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> M;
        false -> xat_sl_fn_paths(al_cdr(Es), al_put(M, al_at(al_car(Es), 3), true))
    end.

%% Pure size-lint core over ratchet text and `(path . text)` sources: returns the final state map whose "errs" holds
%% every violation in order (empty when the tree conforms), or a ratchet schema error string.
xat_sl_check(Rtxt, Srcs) ->
    St0 = xat_sl_parse_ratchet(Rtxt),
    case is_list(St0) of
        true -> St0;
        false ->
            St = al_put(al_put(al_put(St0, "errs", nil), "floc", #{}), "fspan", #{}),
            St_1 = al_put(al_put(al_put(St, "waivers", 0), "nfiles", 0), "ndefs", 0),
            St_2 = al_put(St_1, "fnpaths", xat_sl_fn_paths(maps:get("fnorder", St_1, nil), #{})),
            St_3 = xat_sl_check_files(St_2, xat_sl_facts_par(Srcs)),
            St_4 = xat_sl_final_files(St_3, maps:get("forder", St_3, nil)),
            St_5 = xat_sl_final_funcs(St_4, maps:get("fnorder", St_4, nil)),
            St_6 = case (maps:get("waivers", St_5, nil) > maps:get("max-waivers", St_5, nil)) of
                true ->
                    xat_sl_err(
                        St_5,
                        (al_str(maps:get("waivers", St_5, nil)) ++ " `;; lint:allow-long-fn` waivers exceed (max-waivers " ++ al_str(maps:get("max-waivers", St_5, nil)) ++ ") in tools/size_ratchet.sexp")
                    );
                false -> St_5
            end,
            al_put(St_6, "errs", lists:reverse(maps:get("errs", St_6, nil)))
    end.

%% Return the violation list of a lint result (a schema error string becomes a one-element list).
xat_sl_errs(Res) ->
    case is_list(Res) of
        true -> [Res];
        false -> maps:get("errs", Res, nil)
    end.

%% Take at most k leading elements of a list.
% local
xat_sl_take(Xs, K, Acc) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (K =< 0)) of
        true -> lists:reverse(Acc);
        false -> xat_sl_take(al_cdr(Xs), al_wrap((K - 1)), al_cons(al_car(Xs), Acc))
    end.

%% Report whether a path names a generated compiler source exempt from the size policy.
% local
xat_sl_generated_p(P) ->
    case (P =:= "src/xa_compiler_all.aln") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xat_startswith(P, "src/xa_air_rt_x64_tmpl_")
    end.

%% Split entries into `prefix/name` `.aln` files (minus generated ones) and visible subdirectories that are not symlinks.
% local
% !caps: !fs-ro
xat_sl_ls(Dir, Prefix, Ents, Files, Dirs) ->
    case (Ents =:= nil orelse Ents =:= []) of
        true -> {values, Files, Dirs};
        false ->
            E = al_car(Ents),
            St = case al_truthy(xat_startswith(E, ".")) of
                true -> nil;
                false -> sys_stat(xat_path_join(Dir, E))
            end,
            case (St =:= nil orelse St =:= []) of
                true -> xat_sl_ls(Dir, Prefix, al_cdr(Ents), Files, Dirs);
                false -> case al_truthy(al_nth(3, St)) of
                    true -> xat_sl_ls(
                        Dir,
                        Prefix,
                        al_cdr(Ents),
                        Files,
                        case al_truthy(al_nth(3, sys_lstat(xat_path_join(Dir, E)))) of
                            true -> al_cons(E, Dirs);
                            false -> Dirs
                        end
                    );
                    false -> case (al_truthy(xat_endswith(E, ".aln")) andalso (not al_truthy(xat_sl_generated_p((Prefix ++ E))))) of
                        true -> xat_sl_ls(Dir, Prefix, al_cdr(Ents), al_cons((Prefix ++ E), Files), Dirs);
                        false -> xat_sl_ls(Dir, Prefix, al_cdr(Ents), Files, Dirs)
                    end
                end
            end
    end.

%% Prefix each name with `pfx`.
% local
xat_sl_prefix_all(Pfx, Names, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false -> xat_sl_prefix_all(Pfx, al_cdr(Names), al_cons((Pfx ++ al_car(Names)), Acc))
    end.

%% Collect `.aln` files of each pending repo-relative directory, recursing into every subdirectory when deep.
% local
% !caps: !fs-ro
xat_sl_walk(Root, Pend, Deep, Acc) ->
    Abs = case (Pend =:= nil orelse Pend =:= []) of
        true -> "";
        false -> xat_path_join(Root, al_car(Pend))
    end,
    case (Pend =:= nil orelse Pend =:= []) of
        true -> Acc;
        false -> case (not al_truthy(xat_stat_exists(Abs))) of
            true -> xat_sl_walk(Root, al_cdr(Pend), Deep, Acc);
            false -> {values, Fs, Ds} = xat_sl_ls(Abs, (al_car(Pend) ++ "/"), sys_readdir(Abs), nil, nil),
            xat_sl_walk(
                Root,
                xat_append_list(
                    case al_truthy(Deep) of
                        true -> xat_sl_prefix_all((al_car(Pend) ++ "/"), Ds, nil);
                        false -> nil
                    end,
                    al_cdr(Pend)
                ),
                Deep,
                xat_append_list(Fs, Acc)
            )
        end
    end.

%% Discover every policy-scoped hand-written `.aln` file (src/*.aln, tools/** and lib/** at any depth), sorted.
% !caps: !fs-ro
xat_sl_discover(Root) ->
    xat_sort_strs(
        xat_append_list(
            xat_sl_walk(Root, ["src"], nil, nil),
            xat_sl_walk(Root, ["tools", "lib"], true, nil)
        )
    ).

%% Read each repo-relative path into a `(path . text)` pair, preserving order.
% local
% !caps: !fs-ro
xat_sl_read_all(Root, Rels, Acc) ->
    case (Rels =:= nil orelse Rels =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xat_sl_read_all(
                Root,
                al_cdr(Rels),
                al_cons(al_cons(al_car(Rels), read_file(xat_path_join(Root, al_car(Rels)))), Acc)
            )
    end.

%% Phase 0 size ratchet lint (docs/REFACTORING-PLAN.md sections 2.1 and 2.2): nil when every policy-scoped file and
%% definition conforms to tools/size_ratchet.sexp, else a summary; a missing ratchet fails closed if a Makefile exists.
% !caps: !fs-ro
xat_phase0_size_lint(Root) ->
    Rp = xat_path_join(Root, "tools/size_ratchet.sexp"),
    case (not al_truthy(xat_stat_exists(Rp))) of
        true ->
            case al_truthy(xat_stat_exists(xat_path_join(Root, "Makefile"))) of
                true -> (Rp ++ " is missing from a checkout (fail closed)");
                false -> nil
            end;
        false ->
            Errs = xat_sl_errs(xat_sl_check(read_file(Rp), xat_sl_read_all(Root, xat_sl_discover(Root), nil))),
            case (Errs =:= nil orelse Errs =:= []) of
                true -> nil;
                false ->
                    (al_str(xat_list_len(Errs)) ++ " violation(s): " ++ string_join(xat_sl_take(Errs, 8, nil), "; ") ++ case (xat_list_len(Errs) > 8) of
    true -> "; ...";
    false -> ""
end)
            end
    end.

%% Strip an optional `src/` prefix and `.aln` suffix from a module path, yielding its bare `xa_*` stem.
% local
xat_ms_stem(P) ->
    A = case al_truthy(xat_startswith(P, "src/")) of
        true -> al_sub(P, 4, al_len(P));
        false -> P
    end,
    case al_truthy(xat_endswith(A, ".aln")) of
        true -> al_sub(A, 0, al_wrap((al_len(A) - 4)));
        false -> A
    end.

%% Map module paths to stems, adding an `xa_` prefix to bare Makefile names.
% local
xat_ms_stems(Ps, Pfx, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xat_ms_stems(
                al_cdr(Ps),
                Pfx,
                case (al_car(Ps) =:= "") of
                    true -> Acc;
                    false -> al_cons((Pfx ++ xat_ms_stem(al_car(Ps))), Acc)
                end
            )
    end.

%% Return the index of the first ASCII whitespace byte (space, tab, LF, VT, FF, CR) in s[i, n), or n.
% local
xat_ms_word_end(S, I, N) ->
    case ((I >= N) orelse (al_at(S, I) =:= 32) orelse ((al_at(S, I) >= 9) andalso (al_at(S, I) =< 13))) of
        true -> I;
        false -> xat_ms_word_end(S, al_wrap((I + 1)), N)
    end.

%% Split s[i, n) on runs of ASCII whitespace into non-empty words.
% local
xat_ms_words(S, I, N, Acc) ->
    E = xat_ms_word_end(S, I, N),
    case (I >= N) of
        true -> lists:reverse(Acc);
        false -> case (E =:= I) of
            true -> xat_ms_words(S, al_wrap((I + 1)), N, Acc);
            false -> xat_ms_words(S, E, N, al_cons(al_sub(S, I, E), Acc))
        end
    end.

%% Extract the ordered `COMPILER_MODULES` stems from the Makefile's single-line `$(addprefix src/xa_,...)`, or nil.
% local
xat_ms_makefile_mods(Txt) ->
    Pat = "\nCOMPILER_MODULES := $(addprefix src/xa_,",
    P = string_find(Txt, Pat, 0),
    case (P < 0) of
        true -> nil;
        false ->
            St = al_wrap((P + al_len(Pat))),
            En = bytes_find_byte(Txt, St, 41),
            Nl = bytes_find_byte(Txt, St, 10),
            case ((En < 0) orelse ((Nl >= 0) andalso (Nl < En))) of
                true -> nil;
                false -> xat_ms_stems(xat_ms_words(Txt, St, En, nil), "xa_", nil)
            end
    end.

%% Return the module stems of the first top-level definition named name among a text's scanned defs, or nil.
% local
xat_ms_def_mods_in(Txt, Defs, Name) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> nil;
        false -> case (not ((al_at(al_car(Defs), 0) =:= "top") andalso (al_at(al_car(Defs), 1) =:= Name))) of
            true -> xat_ms_def_mods_in(Txt, al_cdr(Defs), Name);
            false -> R = xa_std_parse_lisp_try(al_sub(Txt, al_at(al_car(Defs), 2), al_at(al_car(Defs), 3))),
            case (al_at(R, 0) =:= ok) of
                true -> xat_ms_stems(lists:reverse(xat_collect_strs(al_car(al_at(R, 1)), nil)), "", nil);
                false -> nil
            end
        end
    end.

%% Return the ordered module stems listed by the top-level `(def name ...)` in a source text (any line, head case or
%% spacing, via the size lint's scanner), or nil when absent.
% local
xat_ms_def_mods(Txt, Name) ->
    {values, Defs, Err} = xat_sl_scan_defs(Txt),
    case (Err =:= nil orelse Err =:= []) of
        true -> xat_ms_def_mods_in(Txt, Defs, Name);
        false -> nil
    end.

%% Describe the first ordered difference between two module lists, or nil when equal.
% local
xat_ms_diff(A, B, K) ->
    case ((A =:= nil orelse A =:= []) andalso (B =:= nil orelse B =:= [])) of
        true -> nil;
        false -> case (A =:= nil orelse A =:= []) of
            true -> ("extra module " ++ al_car(B) ++ " at position " ++ al_str(K));
            false -> case (B =:= nil orelse B =:= []) of
                true -> ("missing module " ++ al_car(A) ++ " at position " ++ al_str(K));
                false -> case (al_car(A) =:= al_car(B)) of
                    true -> xat_ms_diff(al_cdr(A), al_cdr(B), al_wrap((K + 1)));
                    false -> ("position " ++ al_str(K) ++ ": Makefile has " ++ al_car(A) ++ " but found " ++ al_car(B))
                end
            end
        end
    end.

%% Check each `(rel-path . def-name)` list source against the Makefile order, returning the first mismatch.
% local
% !caps: !fs-ro
xat_ms_check_all(Root, Want, Srcs) ->
    case (Srcs =:= nil orelse Srcs =:= []) of
        true -> nil;
        false ->
            Rel = al_car(al_car(Srcs)),
            P = xat_path_join(Root, Rel),
            Got = case al_truthy(xat_stat_exists(P)) of
                true -> xat_ms_def_mods(read_file(P), al_cdr(al_car(Srcs)));
                false -> nil
            end,
            D = case (Got =:= nil orelse Got =:= []) of
                true -> "list not found";
                false -> xat_ms_diff(Want, Got, 0)
            end,
            case (D =:= nil orelse D =:= []) of
                true -> xat_ms_check_all(Root, Want, al_cdr(Srcs));
                false -> (Rel ++ " (" ++ al_cdr(al_car(Srcs)) ++ "): " ++ D)
            end
    end.

%% Extract the substring of `txt` for `(routine "<rname>" ...` up to the next `(routine "` or EOF.
% local
xat_r2_routine_slice(Txt, Rname) ->
    Needle = ("(routine \"" ++ (Rname ++ "\"")),
    S = string_find(Txt, Needle, 0),
    case (S < 0) of
        true -> "";
        false ->
            E = string_find(Txt, "(routine \"", al_wrap((S + al_len(Needle)))),
            case (E < 0) of
                true -> al_sub(Txt, S, al_len(Txt));
                false -> al_sub(Txt, S, E)
            end
    end.

%% Parse a non-negative decimal integer starting at index `i` in `s`, returning `(val . next-i)` or `nil`.
% local
xat_r2_parse_nat(S, I, Acc, Any) ->
    case (I >= al_len(S)) of
        true ->
            case al_truthy(Any) of
                true -> al_cons(Acc, I);
                false -> nil
            end;
        false ->
            C = al_at(S, I),
            case ((C >= 48) andalso (C =< 57)) of
                true -> xat_r2_parse_nat(S, al_wrap((I + 1)), al_wrap((al_wrap((Acc * 10)) + al_wrap((C - 48)))), true);
                false -> case al_truthy(Any) of
                    true -> al_cons(Acc, I);
                    false -> nil
                end
            end
    end.

%% Scan all `(+ tc <N>)` raw offsets in `txt` and fail if any 8-byte access overlaps TC+73728..73759.
% local
xat_r2_scan_raw_tc_offs(Rel, Txt, Pos) ->
    Hit = string_find(Txt, "(+ tc ", Pos),
    case (Hit < 0) of
        true -> nil;
        false ->
            P0 = al_wrap((Hit + 6)),
            Pr = xat_r2_parse_nat(Txt, P0, 0, nil),
            case ((not (Pr =:= nil orelse Pr =:= [])) andalso
                (al_car(Pr) >= 73721) andalso
                (al_car(Pr) =< 73759)) of
                true -> (Rel ++ ": raw (+ tc " ++ (al_str(al_car(Pr)) ++ ") overlaps TC+73728..73759 (ext-bytes slots)"));
                false -> xat_r2_scan_raw_tc_offs(Rel, Txt, P0)
            end
    end.

%% Check one file for stale pre-R2 bitmasks and (optionally) forbidden raw `(+ tc N)` overlaps.
% local
% !caps: !fs-ro
xat_r2_kind64_check_file(Root, Rel, ChkTc) ->
    P = xat_path_join(Root, Rel),
    Txt = case al_truthy(xat_stat_exists(P)) of
        true -> read_file(P);
        false -> ""
    end,
    case (al_len(Txt) =:= 0) of
        true -> nil;
        false -> case al_truthy(xat_contains(Txt, "38305832")) of
            true -> (Rel ++ ": stale one-slot bitmask 38305832 (missing kind 64 -> 38306088)");
            false -> case al_truthy(xat_contains(Txt, "577282104")) of
                true -> (Rel ++ ": stale ptr-bearing bitmask 577282104 (missing kind 64 -> 577282360)");
                false -> case al_truthy(xat_contains(Txt, "577282106")) of
                    true -> (Rel ++ ": stale freeze bitmask 577282106 (missing kind 64 -> 577282362)");
                    false -> case al_truthy(ChkTc) of
                        true -> xat_r2_scan_raw_tc_offs(Rel, Txt, 0);
                        false -> nil
                    end
                end
            end
        end
    end.

%% Verify each `(rel rname token)` entry contains `token` inside that specific routine's body.
% local
% !caps: !fs-ro
xat_r2_check_routines(Root, Specs) ->
    case (Specs =:= nil orelse Specs =:= []) of
        true -> nil;
        false ->
            Sp = al_car(Specs),
            Rel = al_nth(0, Sp),
            Rname = al_nth(1, Sp),
            Tok = al_nth(2, Sp),
            P = xat_path_join(Root, Rel),
            Txt = case al_truthy(xat_stat_exists(P)) of
                true -> read_file(P);
                false -> ""
            end,
            case (al_len(Txt) =:= 0) of
                true -> xat_r2_check_routines(Root, al_cdr(Specs));
                false ->
                    Body = xat_r2_routine_slice(Txt, Rname),
                    case (al_len(Body) =:= 0) of
                        true -> (Rel ++ ": missing expected R2 scanner routine " ++ Rname);
                        false -> case (not al_truthy(xat_contains(Body, Tok))) of
                            true -> (Rel ++ ": routine " ++ (Rname ++ (" missing kind-64 marker " ++ Tok)));
                            false -> xat_r2_check_routines(Root, al_cdr(Specs))
                        end
                    end
            end
    end.

%% Scan the R2 kind-64 inventory files and return the first violation, or nil.
% local
% !caps: !fs-ro
xat_r2_kind64_loop(Root, Files, ChkTc) ->
    case (Files =:= nil orelse Files =:= []) of
        true -> nil;
        false ->
            E = xat_r2_kind64_check_file(Root, al_car(Files), ChkTc),
            case (E =:= nil orelse E =:= []) of
                true -> xat_r2_kind64_loop(Root, al_cdr(Files), ChkTc);
                false -> E
            end
    end.

%% Verify TC+73728..73759 named slots exist in src/xa_air.aln and no other TC slot or raw (+ tc N) overlaps them.
% local
% !caps: !fs-ro
xat_r2_tc_overlap_check(Root) ->
    AirP = xat_path_join(Root, "src/xa_air.aln"),
    AirS = case al_truthy(xat_stat_exists(AirP)) of
        true -> read_file(AirP);
        false -> ""
    end,
    case (al_len(AirS) =:= 0) of
        true -> nil;
        false -> case (not (al_truthy(xat_contains(AirS, "\"ext-bytes-owner-id\"")) andalso
            al_truthy(xat_contains(AirS, "(73728 nil)")) andalso
            al_truthy(xat_contains(AirS, "\"ext-bytes-tab-ptr\"")) andalso
            al_truthy(xat_contains(AirS, "(73736 nil)")) andalso
            al_truthy(xat_contains(AirS, "\"ext-bytes-tab-cap\"")) andalso
            al_truthy(xat_contains(AirS, "(73744 nil)")) andalso
            al_truthy(xat_contains(AirS, "\"ext-bytes-live-cnt\"")) andalso
            al_truthy(xat_contains(AirS, "(73752 nil)")))) of
            true -> "src/xa_air.aln: missing ext-bytes TC+73728..73759 named slot definitions";
            false -> xat_r2_kind64_loop(
                Root,
                [
                    "src/xa_acr_runtime_core.aln",
                    "src/xa_acr_runtime.aln",
                    "src/xa_acr_par.aln",
                    "src/xa_air_rt_core.aln",
                    "src/xa_air_rt_w1_sys_gc.aln",
                    "src/xa_air_rt_w1_sys_gc_b.aln",
                    "src/xa_air_rt_w2_par.aln",
                    "src/xa_air_rt_w2_par_lock.aln",
                    "src/xa_air_rt_w2_par_pool.aln",
                    "src/xa_air_rt_w2_par_tcp.aln",
                    "src/xa_air_rt_w2_sb.aln",
                    "src/xa_air_rt_w2_sb_iso.aln",
                    "src/xa_air_rt_w1_data_hamt_a.aln",
                    "src/xa_air_rt_w1_data_poly.aln"
                ],
                true
            )
        end
    end.

%% Combined Phase 0 R2 lint returning nil on success or an error message.
% !caps: !fs-ro
xat_phase0_r2_lint(Root) ->
    Rerr = xat_r2_check_routines(
        Root,
        [
            ["src/xa_air_rt_core.aln", "rt_gc_scan_obj", "38306088"],
            ["src/xa_air_rt_w1_sys_gc_b.aln", "rt_w1s_gc_scan_obj_2gen", "(== sub 64)"],
            ["src/xa_air_rt_w1_sys_gc.aln", "rt_w1s_evac_slots", "(== sub 64)"],
            ["src/xa_air_rt_w1_sys_gc.aln", "rt_w1s_remset_ptr_obj_p", "(== sub 64)"],
            ["src/xa_air_rt_w1_sys_gc_b.aln", "rt_w1s_gc_scan_obj_minor", "(== sub 64)"],
            ["src/xa_air_rt_w1_sys_gc_b.aln", "rt_w1s_freeze_copy_nolock", "577282362"],
            ["src/xa_air_rt_w1_sys_gc_b.aln", "rt_w1s_fwd_obj", "38306088"],
            ["src/xa_air_rt_w2_par_tcp.aln", "rt_w2p_xf_fields", "(== sub 64)"],
            ["src/xa_air_rt_w2_par_tcp.aln", "rt_w2p_xf_reloc_range", "(== sub 64)"],
            ["src/xa_air_rt_w2_sb_iso.aln", "rt_w2s_jev_rec", "(== sub 64)"],
            ["src/xa_air_rt_w2_sb.aln", "rt_w2s_iso_enc_val", "(== sub 64)"],
            ["src/xa_air_rt_w1_data_siv.aln", "rt_ext_bytes_prescan_no_host_chk", "(== sub 64)"]
        ]
    ),
    case (Rerr =:= nil orelse Rerr =:= []) of
        true -> xat_r2_tc_overlap_check(Root);
        false -> Rerr
    end.

%% True when non-comment line txt[pos..end) contains a bare (non-`$(...)`/`${...}`) occurrence of `var-name`.
%% Only lines whose first non-whitespace byte is `#` are treated as comments, so mid-line `\#$(eval ...)` is scanned.
% local
xat_ms_line_assigns_var_p(Txt, VarName, Pos, End) ->
    I = xat_ms_skip_hws(Txt, Pos, End),
    case ((I >= End) orelse (al_at(Txt, I) =:= 35)) of
        true -> nil;
        false ->
            Line = al_sub(Txt, I, End),
            xat_ms_line_bare_var_p(Line, VarName, al_len(VarName), 0, al_len(Line))
    end.

%% Count consecutive backslashes immediately before index `j` in `txt` (for Make `\` line-continuation detection).
% local
xat_ms_trailing_bs(Txt, J, Acc) ->
    case ((J >= 0) andalso (al_at(Txt, J) =:= 92)) of
        true -> xat_ms_trailing_bs(Txt, al_wrap((J - 1)), al_wrap((Acc + 1)));
        false -> Acc
    end.

%% True when the line immediately preceding newline index `p` in `padded` ends with an odd count of backslashes.
% local
xat_ms_prev_line_continued_p(Padded, P) ->
    case (P =< 0) of
        true -> nil;
        false ->
            J0 = al_wrap((P - 1)),
            J = case ((J0 >= 0) andalso (al_at(Padded, J0) =:= 13)) of
                true -> al_wrap((J0 - 1));
                false -> J0
            end,
            ((xat_ms_trailing_bs(Padded, J, 0) band 1) =:= 1)
    end.

%% Scan `line` from `i` for a whole-word occurrence of `var-name` not immediately preceded by `$(` or `${`.
% local
xat_ms_line_bare_var_p(Line, VarName, Vlen, I, N) ->
    Hit = string_find(Line, VarName, I),
    case (Hit < 0) of
        true -> nil;
        false ->
            After = al_wrap((Hit + Vlen)),
            PrevOk = ((Hit =:= 0) orelse (not al_truthy(xat_ms_ident_byte_p(al_at(Line, al_wrap((Hit - 1))))))),
            NextOk = ((After >= N) orelse (not al_truthy(xat_ms_ident_byte_p(al_at(Line, After))))),
            IsRef = ((Hit >= 2) andalso
                (al_at(Line, al_wrap((Hit - 2))) =:= 36) andalso
                ((al_at(Line, al_wrap((Hit - 1))) =:= 40) orelse (al_at(Line, al_wrap((Hit - 1))) =:= 123))),
            case (al_truthy(PrevOk) andalso al_truthy(NextOk) andalso (not al_truthy(IsRef))) of
                true -> true;
                false -> xat_ms_line_bare_var_p(Line, VarName, Vlen, al_wrap((Hit + 1)), N)
            end
    end.

%% True when byte `c` is an ASCII identifier character (`A-Z`, `a-z`, `0-9`, `_`).
% local
xat_ms_ident_byte_p(C) ->
    (((C >= 65) andalso (C =< 90)) orelse
        ((C >= 97) andalso (C =< 122)) orelse
        ((C >= 48) andalso (C =< 57)) orelse
        (C =:= 95)).

%% Count non-comment Makefile lines containing a bare (non-`$(...)`) occurrence of `var-name` (catches `override`, `!=`, `+=`, `\#$(eval ...)`, etc.).
% local
xat_ms_count_var_assigns(Txt, VarName, Pos, N, Acc) ->
    case (Pos >= N) of
        true -> Acc;
        false ->
            Nl = bytes_find_byte(Txt, Pos, 10),
            End = case (Nl < 0) of
                true -> N;
                false -> Nl
            end,
            Hit = xat_ms_line_assigns_var_p(Txt, VarName, Pos, End),
            xat_ms_count_var_assigns(
                Txt,
                VarName,
                al_wrap((End + 1)),
                N,
                case al_truthy(Hit) of
                    true -> al_wrap((Acc + 1));
                    false -> Acc
                end
            )
    end.

%% Skip leading spaces and tabs in txt[i..end).
% local
xat_ms_skip_hws(Txt, I, End) ->
    case ((I < End) andalso ((al_at(Txt, I) =:= 32) orelse (al_at(Txt, I) =:= 9))) of
        true -> xat_ms_skip_hws(Txt, al_wrap((I + 1)), End);
        false -> I
    end.

%% Extract the ordered `COMPILER_SELFTEST_MODULES` relative paths from the Makefile's unique single-line
%% `$(addprefix tests/compiler/selftest/xa_,...)`, or nil on missing/duplicate/continued/malformed assignments.
% local
xat_ms_makefile_selftest_mods(Txt) ->
    case (not (xat_ms_count_var_assigns(Txt, "COMPILER_SELFTEST_MODULES", 0, al_len(Txt), 0) =:= 1)) of
        true -> nil;
        false ->
            Padded = ("\n" ++ Txt),
            Pat = "\nCOMPILER_SELFTEST_MODULES := $(addprefix tests/compiler/selftest/xa_,",
            P = string_find(Padded, Pat, 0),
            case ((P < 0) orelse al_truthy(xat_ms_prev_line_continued_p(Padded, P))) of
                true -> nil;
                false ->
                    St = al_wrap((P + al_len(Pat))),
                    En = bytes_find_byte(Padded, St, 41),
                    Nl = bytes_find_byte(Padded, St, 10),
                    RawEnd = case (Nl < 0) of
                        true -> al_len(Padded);
                        false -> Nl
                    end,
                    LineEnd = case ((Nl >= 0) andalso (RawEnd > St) andalso (al_at(Padded, al_wrap((RawEnd - 1))) =:= 13)) of
                        true -> al_wrap((RawEnd - 1));
                        false -> RawEnd
                    end,
                    Trail = case (En < 0) of
                        true -> LineEnd;
                        false -> xat_ms_skip_hws(Padded, al_wrap((En + 1)), LineEnd)
                    end,
                    case ((En < 0) orelse
                        (En >= LineEnd) orelse
                        ((Trail < LineEnd) andalso (not (al_at(Padded, Trail) =:= 35)))) of
                        true -> nil;
                        false -> xat_ms_prefix_words(xat_ms_words(Padded, St, En, nil), "tests/compiler/selftest/xa_", nil)
                    end
            end
    end.

%% Prepend prefix to each word in xs, returning the resulting list in order.
% local
xat_ms_prefix_words(Xs, Pfx, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> xat_ms_prefix_words(al_cdr(Xs), Pfx, al_cons((Pfx ++ al_car(Xs)), Acc))
    end.

%% Keep only strings in xs that begin with prefix pfx, preserving order.
% local
xat_ms_filter_prefix(Xs, Pfx, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            S = al_car(Xs),
            xat_ms_filter_prefix(
                al_cdr(Xs),
                Pfx,
                case al_truthy(xat_startswith(S, Pfx)) of
                    true -> al_cons(S, Acc);
                    false -> Acc
                end
            )
    end.

%% Extract ordered selftest module paths from the first definition matching scope and name in defs, or nil.
% local
xat_ms_selftest_mods_in(Txt, Defs, Scope, Name) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> nil;
        false -> case (not ((al_at(al_car(Defs), 0) =:= Scope) andalso (al_at(al_car(Defs), 1) =:= Name))) of
            true -> xat_ms_selftest_mods_in(Txt, al_cdr(Defs), Scope, Name);
            false -> R = xa_std_parse_lisp_try(al_sub(Txt, al_at(al_car(Defs), 2), al_at(al_car(Defs), 3))),
            case (al_at(R, 0) =:= ok) of
                true ->
                    xat_ms_filter_prefix(
                        lists:reverse(xat_collect_strs(al_car(al_at(R, 1)), nil)),
                        "tests/compiler/selftest/",
                        nil
                    );
                false -> nil
            end
        end
    end.

%% Return ordered selftest module paths from `(def name ...)` at `scope` in source text `txt`, or nil.
% local
xat_ms_def_selftest_mods(Txt, Scope, Name) ->
    {values, Defs, Err} = xat_sl_scan_defs(Txt),
    case (Err =:= nil orelse Err =:= []) of
        true -> xat_ms_selftest_mods_in(Txt, Defs, Scope, Name);
        false -> nil
    end.

%% Verify every selftest module path in `paths` exists on disk under `root`, returning the first missing error or nil.
% local
% !caps: !fs-ro
xat_ms_selftest_check_files(Root, Paths) ->
    case (Paths =:= nil orelse Paths =:= []) of
        true -> nil;
        false -> case (not al_truthy(xat_stat_exists(xat_path_join(Root, al_car(Paths))))) of
            true -> ("COMPILER_SELFTEST_MODULES: missing file " ++ al_car(Paths));
            false -> xat_ms_selftest_check_files(Root, al_cdr(Paths))
        end
    end.

%% Check each `(rel-path scope def-name)` selftest list against Makefile order, returning the first mismatch.
% local
% !caps: !fs-ro
xat_ms_selftest_check_all(Root, Want, Srcs) ->
    case (Srcs =:= nil orelse Srcs =:= []) of
        true -> nil;
        false ->
            Sp = al_car(Srcs),
            Rel = al_nth(0, Sp),
            Scope = al_nth(1, Sp),
            Dname = al_nth(2, Sp),
            P = xat_path_join(Root, Rel),
            Got = case al_truthy(xat_stat_exists(P)) of
                true -> xat_ms_def_selftest_mods(read_file(P), Scope, Dname);
                false -> nil
            end,
            D = case (Got =:= nil orelse Got =:= []) of
                true -> "list not found";
                false -> xat_ms_diff(Want, Got, 0)
            end,
            case (D =:= nil orelse D =:= []) of
                true -> xat_ms_selftest_check_all(Root, Want, al_cdr(Srcs));
                false -> (Rel ++ " (" ++ Dname ++ "): " ++ D)
            end
    end.

%% Verify Makefile COMPILER_SELFTEST_MODULES exists on disk and matches all hardcoded copies in exact order.
% local
% !caps: !fs-ro
xat_phase0_selftest_modlist_sync(Root, MkTxt) ->
    Want = xat_ms_makefile_selftest_mods(MkTxt),
    case (Want =:= nil orelse Want =:= []) of
        true -> "Makefile: single-line COMPILER_SELFTEST_MODULES := $(addprefix tests/compiler/selftest/xa_,...) not found";
        false ->
            FErr = xat_ms_selftest_check_files(Root, Want),
            case (not (FErr =:= nil orelse FErr =:= [])) of
                true -> FErr;
                false ->
                    xat_ms_selftest_check_all(
                        Root,
                        Want,
                        [
                            ["lib/testkit.aln", "(mod \"testkit\")", "selftest-inputs"],
                            ["tools/xa_run_tests.aln", "top", "xrt-compiler-selftest-modules"],
                            ["tools/self_test/xa_st_phases18plus.aln", "top", "xat-rg-selftest-modules"]
                        ]
                    )
            end
    end.

%% Phase 0 module-list parity (docs/REFACTORING-PLAN.md section 3.1): Makefile COMPILER_MODULES and
%% COMPILER_SELFTEST_MODULES must equal, in order, every hardcoded copy; fails closed if Makefile is absent.
% !caps: !fs-ro
xat_phase0_modlist_sync(Root) ->
    Mk = xat_path_join(Root, "Makefile"),
    case (not al_truthy(xat_stat_exists(Mk))) of
        true -> "Makefile: missing (cannot verify COMPILER_MODULES and COMPILER_SELFTEST_MODULES)";
        false ->
            MkTxt = read_file(Mk),
            Want = xat_ms_makefile_mods(MkTxt),
            Self = case (Want =:= nil orelse Want =:= []) of
                true -> nil;
                false -> xat_ms_diff(Want, xat_compiler_modules(), 0)
            end,
            case (Want =:= nil orelse Want =:= []) of
                true -> "Makefile: single-line COMPILER_MODULES := $(addprefix src/xa_,...) not found";
                false -> case (not (Self =:= nil orelse Self =:= [])) of
                    true -> ("tools/xa_self_test.aln (xat-compiler-modules): " ++ Self);
                    false -> CErr = xat_ms_check_all(
                        Root,
                        Want,
                        [
                            al_cons("tools/xa_cli.aln", "xac-compiler-modules"),
                            al_cons("tools/xa_run_tests.aln", "xrt-compiler-modules"),
                            al_cons("tests/run_air_m5b_selftest.aln", "compiler-module-paths"),
                            al_cons("tests/run_alien_s_num_selftest.aln", "compiler-modules")
                        ]
                    ),
                    case (not (CErr =:= nil orelse CErr =:= [])) of
                        true -> CErr;
                        false -> xat_phase0_selftest_modlist_sync(Root, MkTxt)
                    end
                end
            end
    end.

%% Wave-T18 Stage-0 source guard: compiler modules may not use record or type patterns, the four optional binding
%% forms, `pack-dyn` or a borrow type (exact symbols, so `&rest` / `&open` never trip it). Returns nil or a message.
% !caps: !fs-ro
xat_phase0_t18_selfcheck(Root) ->
    case (not al_truthy(xat_stat_exists(xat_path_join(Root, "Makefile")))) of
        true -> nil;
        false -> xat_t18_mods_loop(Root, xat_compiler_modules())
    end.

%% Scans each compiler module in turn for a Wave-T18 form.
% local
% !caps: !fs-ro
xat_t18_mods_loop(Root, Mods) ->
    case (Mods =:= nil orelse Mods =:= []) of
        true -> nil;
        false ->
            Rel = ("src/" ++ al_car(Mods) ++ ".aln"),
            Hit = xat_t18_scan(xa_std_parse_lisp(read_file(xat_path_join(Root, Rel))), 0),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> xat_t18_mods_loop(Root, al_cdr(Mods));
                false -> (Rel ++ ": " ++ Hit)
            end
    end.

%% True for a symbol spelling one of the Wave-T18 forms or borrow types a compiler module may not use.
% local
% -spec xat_t18_bad_sym_p(string()) -> boolean().
xat_t18_bad_sym_p(S) ->
    xat_member_str_p(
        S,
        [
            "if-some",
            "when-some",
            "if-match",
            "when-match",
            "pack-dyn",
            "&vec",
            "&map",
            "&record",
            "&strbuf",
            "&i64-vec",
            "&f64-vec",
            "&f32-vec",
            "&i32-vec",
            "&u8-vec"
        ]
    ).

%% True when `s` is `equal` to an element of `xs`.
% local
% -spec xat_member_str_p(string(), list(string())) -> boolean().
xat_member_str_p(S, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (S =:= al_car(Xs)) of
            true -> true;
            false -> xat_member_str_p(S, al_cdr(Xs))
        end
    end.

%% Lowercased head name of a list form, or "".
% local
xat_t18_head(X) ->
    case ((is_list(X) andalso X =/= []) andalso is_atom(al_car(X)) andalso (not al_null(al_car(X)))) of
        true -> string:lowercase(al_str(al_car(X)));
        false -> ""
    end.

%% True when a `match` clause list holds a record or type pattern at any depth of a clause pattern.
% local
xat_t18_cls_rich_p(Cls) ->
    case al_null((is_list(Cls) andalso Cls =/= [])) of
        true -> nil;
        false -> case (al_pairp(al_car(Cls)) andalso al_truthy(xat_t18_pat_rich_p([al_car(al_car(Cls))]))) of
            true -> true;
            false -> xat_t18_cls_rich_p(al_cdr(Cls))
        end
    end.

%% Explicit-stack scan of patterns for a `record` or `:` head (quoted data skipped).
% local
xat_t18_pat_rich_p(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case al_null(al_pairp(al_car(Stk))) of
            true -> xat_t18_pat_rich_p(al_cdr(Stk));
            false -> case al_truthy(xat_member_str_p(xat_t18_head(al_car(Stk)), ["record", ":"])) of
                true -> true;
                false -> case al_truthy(xat_member_str_p(xat_t18_head(al_car(Stk)), ["quote", "__xa_vec_lit"])) of
                    true -> xat_t18_pat_rich_p(al_cdr(Stk));
                    false -> xat_t18_pat_rich_p(xat_t18_push(al_cdr(al_car(Stk)), al_cdr(Stk)))
                end
            end
        end
    end.

%% Pushes the elements of a (possibly dotted) list.
% local
xat_t18_push(Xs, Stk) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true -> xat_t18_push(al_cdr(Xs), al_cons(al_car(Xs), Stk));
        false -> case (Xs =:= nil orelse Xs =:= []) of
            true -> Stk;
            false -> al_cons(Xs, Stk)
        end
    end.

%% Explicit-stack scan of forms: a banned symbol anywhere outside quoted data, or a rich `match` clause pattern.
% local
xat_t18_scan(Stk, N) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case is_atom(al_car(Stk)) of
            true -> case ((not al_null(al_car(Stk))) andalso
                al_truthy(xat_t18_bad_sym_p(string:lowercase(al_str(al_car(Stk)))))) of
                true -> ("Wave-T18 form " ++ al_str(al_car(Stk)) ++ " is not allowed in a Stage-0 compiler module");
                false -> xat_t18_scan(al_cdr(Stk), N)
            end;
            false -> case al_null(al_pairp(al_car(Stk))) of
                true -> xat_t18_scan(al_cdr(Stk), N);
                false -> case al_truthy(xat_member_str_p(xat_t18_head(al_car(Stk)), ["quote", "__xa_vec_lit"])) of
                    true -> xat_t18_scan(al_cdr(Stk), N);
                    false -> case ((xat_t18_head(al_car(Stk)) =:= "match") andalso
                        al_pairp(al_cdr(al_car(Stk))) andalso
                        al_truthy(xat_t18_cls_rich_p(al_cdr(al_cdr(al_car(Stk)))))) of
                        true -> "a record or type pattern is not allowed in a Stage-0 compiler module";
                        false -> xat_t18_scan(xat_t18_push(al_car(Stk), al_cdr(Stk)), (N + 1))
                    end
                end
            end
        end
    end.

%% Build size-ratchet text with the fixed caps, a waiver budget, and raw `(files ...)` / `(funcs ...)` entry text.
% local
xat_sl_rt(Maxw, Files, Funcs) ->
    ("(size-ratchet\n  (caps (lib-file 2000) (src-file 3000) (tools-file 3000) (fn 150))\n  (max-waivers " ++ al_str(Maxw) ++ ")\n  (files" ++ Files ++ ")\n  (funcs" ++ Funcs ++ "))\n").

%% Repeat a string k times.
% local
xat_sl_rep(S, K, Acc) ->
    case (K =< 0) of
        true -> string_join(Acc, "");
        false -> xat_sl_rep(S, al_wrap((K - 1)), al_cons(S, Acc))
    end.

%% Build an n-line (n >= 2) `(head name () ...)` definition ending in a newline, as a lint fixture.
% local
xat_sl_fake_fn(Head, Name, N) ->
    ("(" ++ Head ++ " " ++ Name ++ " ()\n" ++ xat_sl_rep("  1\n", al_wrap((N - 2)), nil) ++ "  0)\n").

%% Report whether any string in xs contains needle.
% local
xat_sl_any_has(Xs, Needle) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case al_truthy(xat_contains(al_car(Xs), Needle)) of
            true -> true;
            false -> xat_sl_any_has(al_cdr(Xs), Needle)
        end
    end.

%% Run one lint fixture: a nil needle demands zero violations, otherwise some violation must contain needle.
% local
xat_sl_expect(Label, Rtxt, Srcs, Needle) ->
    Errs = xat_sl_errs(xat_sl_check(Rtxt, Srcs)),
    case (Needle =:= nil orelse Needle =:= []) of
        true -> case (Errs =:= nil orelse Errs =:= []) of
            true -> nil;
            false -> (Label ++ ": unexpected violation: " ++ al_car(Errs))
        end;
        false -> case al_truthy(xat_sl_any_has(Errs, Needle)) of
            true -> nil;
            false -> (Label ++ ": expected a violation containing '" ++ Needle ++ "', got " ++ case (Errs =:= nil orelse Errs =:= []) of
    true -> "none";
    false -> al_car(Errs)
end)
        end
    end.

%% Ratchet schema fixtures: modified caps, unknown forms, duplicates, non-canonical paths, bad limits and scopes.
% local
xat_sl_selfcheck_schema() ->
    Ok = [al_cons("src/a.aln", "(def a () 1)\n")],
    Caps = "(caps (lib-file 2000) (src-file 3000) (tools-file 3000) (fn 150))",
    xat_first_err(
        [
            xat_sl_expect("schema-clean", xat_sl_rt(0, "", ""), Ok, nil),
            xat_sl_expect(
                "caps-modified",
                "(size-ratchet (caps (lib-file 2000) (src-file 3000) (tools-file 3000) (fn 200)) (max-waivers 0) (files) (funcs))",
                Ok,
                "(caps ...) must stay"
            ),
            xat_sl_expect(
                "unknown-form",
                ("(size-ratchet " ++ Caps ++ " (max-waivers 0) (files) (funcs) (extra 1))"),
                Ok,
                "want exactly one"
            ),
            xat_sl_expect("second-top-form", (xat_sl_rt(0, "", "") ++ "(files)"), Ok, "want exactly one"),
            xat_sl_expect(
                "bad-max-waivers",
                ("(size-ratchet " ++ Caps ++ " (max-waivers -1) (files) (funcs))"),
                Ok,
                "max-waivers <non-negative"
            ),
            xat_sl_expect("unreadable", "(size-ratchet", Ok, "unreadable"),
            xat_sl_expect(
                "dup-file",
                xat_sl_rt(0, " (\"src/b.aln\" 3100) (\"src/b.aln\" 3200)", ""),
                Ok,
                "duplicate (files"
            ),
            xat_sl_expect(
                "dup-func",
                xat_sl_rt(0, "", " (\"src/b.aln\" top \"f\" 170) (\"src/b.aln\" top \"f\" 180)"),
                Ok,
                "duplicate (funcs"
            ),
            xat_sl_expect("path-dot", xat_sl_rt(0, " (\"./src/b.aln\" 3100)", ""), Ok, "bad (files"),
            xat_sl_expect("path-abs", xat_sl_rt(0, " (\"/src/b.aln\" 3100)", ""), Ok, "bad (files"),
            xat_sl_expect("path-dslash", xat_sl_rt(0, " (\"src//b.aln\" 3100)", ""), Ok, "bad (files"),
            xat_sl_expect("path-dotdot", xat_sl_rt(0, " (\"src/../b.aln\" 3100)", ""), Ok, "bad (files"),
            xat_sl_expect("path-func", xat_sl_rt(0, "", " (\"tools/./x.aln\" top \"f\" 170)"), Ok, "bad (funcs"),
            xat_sl_expect("limit-zero", xat_sl_rt(0, " (\"src/b.aln\" 0)", ""), Ok, "bad (files"),
            xat_sl_expect("limit-neg", xat_sl_rt(0, "", " (\"src/b.aln\" top \"f\" -3)"), Ok, "bad (funcs"),
            xat_sl_expect("limit-float", xat_sl_rt(0, " (\"src/b.aln\" 3100.5)", ""), Ok, "bad (files"),
            xat_sl_expect(
                "file-ceiling-at-cap",
                xat_sl_rt(0, " (\"src/b.aln\" 3000)", ""),
                Ok,
                "-LOC cap; remove it"
            ),
            xat_sl_expect(
                "lib-ceiling-at-cap",
                xat_sl_rt(0, " (\"lib/b.aln\" 2000)", ""),
                Ok,
                "2000-LOC cap; remove it"
            ),
            xat_sl_expect(
                "fn-ceiling-at-cap",
                xat_sl_rt(0, "", " (\"src/b.aln\" top \"f\" 150)"),
                Ok,
                "fn cap; remove it"
            ),
            xat_sl_expect("bad-scope", xat_sl_rt(0, "", " (\"src/b.aln\" (mod) \"f\" 170)"), Ok, "bad (funcs"),
            xat_sl_expect(
                "bad-scope-sym",
                xat_sl_rt(0, "", " (\"src/b.aln\" module \"f\" 170)"),
                Ok,
                "bad (funcs"
            ),
            xat_sl_expect("upper-name", xat_sl_rt(0, "", " (\"src/b.aln\" top \"F\" 170)"), Ok, "bad (funcs"),
            xat_sl_expect("short-entry", xat_sl_rt(0, "", " (\"src/b.aln\" top 170)"), Ok, "bad (funcs")
        ]
    ).

%% Cap, ceiling, stale, under-cap and waiver fixtures over synthetic sources.
% local
xat_sl_selfcheck_caps() ->
    Big = xat_sl_fake_fn("def", "xa-big", 155),
    One = [al_cons("src/a.aln", ("(def a () 1)\n" ++ Big))],
    Rt0 = xat_sl_rt(0, "", ""),
    Doc = ";; Declarative opcode table.\n",
    WOk = (Doc ++ ";; lint:allow-long-fn declarative opcode table\n" ++ Big),
    xat_first_err(
        [
            xat_sl_expect("new-long-fn", Rt0, One, "\"xa-big\": 155 LOC exceeds the 150-LOC fn cap"),
            xat_sl_expect("fn-150-ok", Rt0, [al_cons("src/a.aln", xat_sl_fake_fn("def-", "xa-ok", 150))], nil),
            xat_sl_expect("fn-ratcheted", xat_sl_rt(0, "", " (\"src/a.aln\" top \"xa-big\" 165)"), One, nil),
            xat_sl_expect(
                "fn-over-ceiling",
                xat_sl_rt(0, "", " (\"src/a.aln\" top \"xa-big\" 154)"),
                One,
                "ceiling 154"
            ),
            xat_sl_expect(
                "fn-under-cap",
                xat_sl_rt(0, "", " (\"src/a.aln\" top \"xa-big\" 165) (\"src/a.aln\" top \"a\" 160)"),
                One,
                "now within the 150-LOC fn cap"
            ),
            xat_sl_expect(
                "fn-stale",
                xat_sl_rt(0, "", " (\"src/a.aln\" top \"xa-big\" 165) (\"src/a.aln\" top \"gone\" 160)"),
                One,
                "definition not found"
            ),
            xat_sl_expect(
                "fn-wrong-scope",
                xat_sl_rt(0, "", " (\"src/a.aln\" (mod \"m\") \"xa-big\" 165)"),
                One,
                "definition not found"
            ),
            xat_sl_expect(
                "file-stale",
                xat_sl_rt(0, " (\"src/gone.aln\" 3100)", ""),
                [al_cons("src/a.aln", "1\n")],
                "file not found"
            ),
            xat_sl_expect(
                "file-under-cap",
                xat_sl_rt(0, " (\"src/a.aln\" 3100)", ""),
                [al_cons("src/a.aln", "1\n")],
                "now within the 3000-LOC cap"
            ),
            xat_sl_expect(
                "lib-over-cap",
                Rt0,
                [al_cons("lib/x.aln", xat_sl_rep("1\n", 2001, nil))],
                "2001 LOC exceeds the 2000-LOC"
            ),
            xat_sl_expect("lib-at-cap", Rt0, [al_cons("lib/x.aln", xat_sl_rep("1\n", 2000, nil))], nil),
            xat_sl_expect(
                "lib-ratcheted",
                xat_sl_rt(0, " (\"lib/x.aln\" 2100)", ""),
                [al_cons("lib/x.aln", xat_sl_rep("1\n", 2001, nil))],
                nil
            ),
            xat_sl_expect(
                "tools-over-cap",
                Rt0,
                [al_cons("tools/x/y.aln", (xat_sl_rep("1\n", 3000, nil) ++ "2"))],
                "3001 LOC exceeds"
            ),
            xat_sl_expect(
                "file-over-ceiling",
                xat_sl_rt(0, " (\"src/a.aln\" 3050)", ""),
                [al_cons("src/a.aln", xat_sl_rep("1\n", 3100, nil))],
                "ceiling 3050"
            ),
            xat_sl_expect("waiver-ok", xat_sl_rt(1, "", ""), [al_cons("src/a.aln", WOk)], nil),
            xat_sl_expect("waiver-budget", Rt0, [al_cons("src/a.aln", WOk)], "exceed (max-waivers 0)"),
            xat_sl_expect(
                "waiver-blank-line",
                xat_sl_rt(1, "", ""),
                [al_cons("src/a.aln", (Doc ++ ";; lint:allow-long-fn declarative table\n\n" ++ Big))],
                "150-LOC fn cap"
            ),
            xat_sl_expect(
                "waiver-empty-reason",
                xat_sl_rt(1, "", ""),
                [al_cons("src/a.aln", (Doc ++ ";; lint:allow-long-fn   \n" ++ Big))],
                "non-empty reason"
            ),
            xat_sl_expect(
                "waiver-glued",
                xat_sl_rt(1, "", ""),
                [al_cons("src/a.aln", (";; lint:allow-long-fnx reason\n" ++ Big))],
                "non-empty reason"
            ),
            xat_sl_expect(
                "waiver-and-entry",
                xat_sl_rt(1, "", " (\"src/a.aln\" top \"xa-big\" 165)"),
                [al_cons("src/a.aln", WOk)],
                "must not also have"
            )
        ]
    ).

%% Render scanned definitions as `scope name line span` strings for exact scanner assertions.
% local
xat_sl_def_strs(S) ->
    {values, Defs, Err} = xat_sl_scan_defs(S),
    case (not (Err =:= nil orelse Err =:= [])) of
        true -> [("ERR " ++ Err)];
        false -> xat_sl_def_strs_loop(xat_sl_spans(S, Defs, 0, 0, nil, nil), nil)
    end.

%% Accumulate the rendering of each spanned definition in order.
% local
xat_sl_def_strs_loop(Ds, Acc) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> lists:reverse(Acc);
        false ->
            D = al_car(Ds),
            xat_sl_def_strs_loop(
                al_cdr(Ds),
                al_cons((al_at(D, 0) ++ " " ++ al_at(D, 1) ++ " " ++ al_str(al_at(D, 2)) ++ " " ++ al_str(al_at(D, 3))), Acc)
            )
    end.

%% Compare a fixture's scanned definitions with the expected renderings.
% local
xat_sl_expect_defs(Label, S, Want) ->
    Got = xat_sl_def_strs(S),
    case (Got =:= Want) of
        true -> nil;
        false -> (Label ++ ": scanned " ++ format_sexp(Got) ++ " want " ++ format_sexp(Want))
    end.

%% Reader-compatibility and scope fixtures: strings, comments, `|sym|`, mid-atom bars, `#(`, quote prefixes, macro
%% templates, generic headers, and module / impl / module-impl nesting.
% local
xat_sl_selfcheck_scan() ->
    Big = xat_sl_fake_fn("def", "xa-big", 155),
    Tricky = ("#!/usr/bin/env alien-run\n(def a () \"(def x) \\\" ) (\")\n; (def y (\n" ++ "(def b () '|odd ) \\| sym| x|y #(1 2 \")\") `(def w ,@(list 1)) ,@|p)|)\n" ++ "'(def q () 1)\n`(def r () 1)\n,(def u () 1)\n#((def v))\n\"(def s)\"\n|(def t|\n" ++ "(defmacro c (x)\n  `(def ,x ()\n     (def inner () 1)))\n(DEF-  Up () 1)\n" ++ "(def (xa-gen a !e) (x) 1)\n(defun-local |Bar Name| () 1)\n(foo (def nested () 1))\n"),
    Nest = ("(module m (export xa-big)\n  (def- f () 1)\n  (impl (Ord str)\n    (def cmp (x y) 0))\n" ++ "  (foo (def no () 1)))\n(impl (Show (list i64))\n  (def show (x) \"s\"))\n(defun g () 2)\n"),
    Rt0 = xat_sl_rt(0, "", ""),
    xat_first_err(
        [
            xat_sl_expect_defs(
                "scan-tricky",
                Tricky,
                ["top a 2 1", "top b 4 1", "top c 11 3", "top up 14 1", "top xa-gen 15 1", "top bar name 16 1"]
            ),
            xat_sl_expect_defs(
                "scan-nest",
                Nest,
                [
                    "(mod \"m\") f 2 1",
                    "(mod-impl \"m\" \"Ord\" \"str\") cmp 4 1",
                    "(impl \"Show\" \"(list i64)\") show 7 1",
                    "top g 8 1"
                ]
            ),
            xat_sl_expect_defs(
                "scan-unterminated",
                "(def a ()\n  \"oops)\n",
                ["ERR unterminated definition near line 1"]
            ),
            xat_sl_expect_defs("scan-stray-close", "(def a () 1))\n", ["ERR unbalanced ')' near line 1"]),
            xat_sl_expect(
                "macro-template",
                Rt0,
                [al_cons("src/a.aln", ("(defmacro xa-m (x)\n  `(def ,x ()\n" ++ xat_sl_rep("  1\n", 100, nil) ++ "  0))\n'" ++ Big ++ "`" ++ Big ++ "\"" ++ Big ++ "\"\n"))],
                nil
            ),
            xat_sl_expect(
                "module-long",
                Rt0,
                [al_cons("src/a.aln", ("(module m\n" ++ Big ++ ")\n"))],
                "(mod \"m\") \"xa-big\": 155 LOC"
            ),
            xat_sl_expect(
                "module-ratcheted",
                xat_sl_rt(0, "", " (\"src/a.aln\" (mod \"m\") \"xa-big\" 170)"),
                [al_cons("src/a.aln", ("(module m\n" ++ Big ++ ")\n"))],
                nil
            ),
            xat_sl_expect(
                "impl-long",
                Rt0,
                [al_cons("src/a.aln", ("(impl (Show i64)\n" ++ Big ++ ")\n"))],
                "(impl \"Show\" \"i64\") \"xa-big\": 155 LOC"
            ),
            xat_sl_expect(
                "impl-nary-long",
                Rt0,
                [al_cons("src/a.aln", ("(impl (Convert i64 str)\n" ++ Big ++ ")\n"))],
                "(impl \"Convert\" \"i64 str\") \"xa-big\": 155 LOC"
            ),
            xat_sl_expect(
                "impl-param-151",
                Rt0,
                [al_cons("src/a.aln", ("(impl ((a Show) b) (Convert (pair a b) str)\n" ++ xat_sl_fake_fn("def", "xa-p", 151) ++ ")\n"))],
                "(impl \"Convert\" \"(pair a b) str\") \"xa-p\": 151 LOC"
            ),
            xat_sl_expect(
                "impl-param-150-ok",
                Rt0,
                [al_cons("src/a.aln", ("(impl (a) (Seq (list a))\n  (:type Elem a)\n" ++ xat_sl_fake_fn("def", "xa-p", 150) ++ ")\n"))],
                nil
            ),
            xat_sl_expect(
                "impl-defminus-151",
                Rt0,
                [al_cons("src/a.aln", ("(impl (T i64)\n" ++ xat_sl_fake_fn("def-", "xa-q", 151) ++ ")\n"))],
                "(impl \"T\" \"i64\") \"xa-q\": 151 LOC"
            ),
            xat_sl_expect(
                "mod-impl-long",
                Rt0,
                [al_cons("lib/a.aln", ("(module m\n  (impl (Ord str)\n" ++ Big ++ "))\n"))],
                "(mod-impl \"m\" \"Ord\" \"str\") \"xa-big\": 155 LOC"
            ),
            xat_sl_expect(
                "generic-long",
                Rt0,
                [al_cons("tools/t.aln", xat_sl_fake_fn("def", "(xa-gen a !e)", 155))],
                "top \"xa-gen\": 155 LOC"
            ),
            xat_sl_expect(
                "defmacro-long",
                Rt0,
                [al_cons("tools/t.aln", xat_sl_fake_fn("defmacro", "xa-mac", 151))],
                "top \"xa-mac\": 151 LOC"
            )
        ]
    ).

%% Return top-level `def`/`def-` forms in `forms` whose name is in `names`.
% local
xat_irvp_defs(Forms, Names, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            xat_irvp_defs(
                al_cdr(Forms),
                Names,
                case ((is_list(F) andalso F =/= []) andalso
                    al_pairp(al_cdr(F)) andalso
                    is_atom(al_car(F)) andalso
                    is_atom(al_car(al_cdr(F))) andalso
                    ((al_str(al_car(F)) =:= "def") orelse (al_str(al_car(F)) =:= "def-")) andalso
                    al_truthy(xat_member_str_p(al_str(al_car(al_cdr(F))), Names))) of
                    true -> al_cons(F, Acc);
                    false -> Acc
                end
            )
    end.

%% Collect string literals inside S-expression worklist `todo` matching predicate `pred` into set map `acc`.
% local
xat_irvp_strs(Todo, Pred, Acc) ->
    case (Todo =:= nil orelse Todo =:= []) of
        true -> Acc;
        false ->
            X = al_car(Todo),
            R = al_cdr(Todo),
            case is_list(X) of
                true -> xat_irvp_strs(
                    R,
                    Pred,
                    case al_truthy(Pred(X)) of
                        true -> al_put(Acc, X, true);
                        false -> Acc
                    end
                );
                false -> case (is_list(X) andalso X =/= []) of
                    true -> xat_irvp_strs([al_car(X) | al_cons(al_cdr(X), R)], Pred, Acc);
                    false -> xat_irvp_strs(R, Pred, Acc)
                end
            end
    end.

%% True when string `s` is an `rt_*` runtime symbol literal.
% local
xat_irvp_rt_p(S) ->
    ((al_len(S) > 3) andalso (al_sub(S, 0, 3) =:= "rt_")).

%% Return the first key in list `ks` absent from map `have`, or nil.
% local
xat_irvp_first_missing(Ks, Have) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> nil;
        false -> case al_null(maps:get(al_car(Ks), Have, nil)) of
            true -> al_car(Ks);
            false -> xat_irvp_first_missing(al_cdr(Ks), Have)
        end
    end.

%% Collect `(builtin-name . "rt_clo_...")` pairs from `xa-builtin-info` clauses in worklist `todo`.
% local
xat_irvp_bi_pairs(Todo, Acc) ->
    case (Todo =:= nil orelse Todo =:= []) of
        true -> Acc;
        false ->
            X = al_car(Todo),
            R = al_cdr(Todo),
            case (not (is_list(X) andalso X =/= [])) of
                true -> xat_irvp_bi_pairs(R, Acc);
                false ->
                    Hit = case al_pairp(al_car(X)) of
                        true ->
                            case al_pairp(al_cdr(X)) of
                                true ->
                                    case al_pairp(al_car(al_cdr(X))) of
                                        true ->
                                            case al_null(al_cdr(al_cdr(X))) of
                                                true ->
                                                    begin
                                                        Tst = al_car(X),
                                                        Res = al_car(al_cdr(X)),
                                                        ((al_car(Tst) =:= equal) andalso
                                                            al_pairp(al_cdr(Tst)) andalso
                                                            (al_car(al_cdr(Tst)) =:= name) andalso
                                                            al_pairp(al_cdr(al_cdr(Tst))) andalso
                                                            is_list(al_nth(2, Tst)) andalso
                                                            (al_car(Res) =:= list) andalso
                                                            (xat_list_len(Res) =:= 4) andalso
                                                            is_list(al_nth(3, Res)) andalso
                                                            (al_len(al_nth(3, Res)) > 7) andalso
                                                            (al_sub(al_nth(3, Res), 0, 7) =:= "rt_clo_"))
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end,
                    xat_irvp_bi_pairs(
                        [al_car(X) | al_cons(al_cdr(X), R)],
                        case al_truthy(Hit) of
                            true -> al_cons(al_cons(al_nth(2, al_car(X)), al_nth(3, al_car(al_cdr(X)))), Acc);
                            false -> Acc
                        end
                    )
            end
    end.

%% Collect `"rt_clo_<name>"` keys from `xa-air-rt-bclo-table-{a,b}` descriptors in worklist `todo`.
% local
xat_irvp_bclo_descs(Todo, Acc) ->
    case (Todo =:= nil orelse Todo =:= []) of
        true -> Acc;
        false ->
            X = al_car(Todo),
            R = al_cdr(Todo),
            case (not (is_list(X) andalso X =/= [])) of
                true -> xat_irvp_bclo_descs(R, Acc);
                false ->
                    Acc1 = case (is_list(al_car(X)) andalso al_pairp(al_cdr(X)) andalso is_number(al_car(al_cdr(X)))) of
                        true -> al_put(Acc, ("rt_clo_" ++ al_car(X)), true);
                        false -> Acc
                    end,
                    xat_irvp_bclo_descs([al_car(X) | al_cons(al_cdr(X), R)], Acc1)
            end
    end.

%% Return the first builtin in `pairs` whose closure is in `descs` but whose name is absent from `have`, or nil.
% local
xat_irvp_bclo_missing(Pairs, Descs, Have) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> nil;
        false ->
            P = al_car(Pairs),
            case ((not al_null(maps:get(al_cdr(P), Descs, nil))) andalso al_null(maps:get(al_car(P), Have, nil))) of
                true -> al_car(P);
                false -> xat_irvp_bclo_missing(al_cdr(Pairs), Descs, Have)
            end
    end.

%% Parse top-level forms of `rel` under `root` and extract definitions named in `names`.
% local
% !caps: !fs-ro
xat_irvp_read_defs(Root, Rel, Names) ->
    xat_irvp_defs(xa_std_parse_lisp(read_file(xat_path_join(Root, Rel))), Names, nil).

%% True when string `s` is an `l.*` AIR-L opcode literal.
% local
xat_irvp_lop_p(S) ->
    ((al_len(S) > 2) andalso (al_sub(S, 0, 2) =:= "l.")).

%% Return the first relative path in `rels` missing under `root`, or nil.
% local
% !caps: !fs-ro
xat_irvp_missing_file(Root, Rels) ->
    case (Rels =:= nil orelse Rels =:= []) of
        true -> nil;
        false -> case (not al_truthy(xat_stat_exists(xat_path_join(Root, al_car(Rels))))) of
            true -> al_car(Rels);
            false -> xat_irvp_missing_file(Root, al_cdr(Rels))
        end
    end.

%% Check bidirectional AArch64 NHR runtime-exclusion and forbidden `l.*` opcode parity between compiler and verifier.
% local
% !caps: !fs-ro
xat_irvp_check_nhr(Root) ->
    NhrSrc = xat_irvp_strs(
        (xat_irvp_read_defs(Root, "src/xa_be_a64_peep.aln", ["xa-be-a64-rt-nhr-p"]) ++ xat_irvp_read_defs(Root, "src/xa_be_a64_abi.aln", ["xa-be-a64-rt-variadic-p"])),
        fun xat_irvp_rt_p/1,
        #{}
    ),
    NhrIrv = xat_irvp_strs(
        xat_irvp_read_defs(Root, "tools/ir_verify/xa_irv_a64_csp.aln", ["xav-a64-csp-rt-nhr-excl-p"]),
        fun xat_irvp_rt_p/1,
        #{}
    ),
    MNhr = xat_irvp_first_missing(maps:keys(NhrSrc), NhrIrv),
    XNhr = xat_irvp_first_missing(maps:keys(NhrIrv), NhrSrc),
    LopSrc = xat_irvp_strs(
        xat_irvp_read_defs(Root, "src/xa_be_a64_peep.aln", ["xa-be-a64-nhr-l-op-ok-p"]),
        fun xat_irvp_lop_p/1,
        #{}
    ),
    LopIrv = xat_irvp_strs(
        xat_irvp_read_defs(Root, "tools/ir_verify/xa_irv_a64_csp.aln", ["xav-a64-csp-nhr-l-bad-p"]),
        fun xat_irvp_lop_p/1,
        #{}
    ),
    MLop = xat_irvp_first_missing(maps:keys(LopSrc), LopIrv),
    XLop = xat_irvp_first_missing(maps:keys(LopIrv), LopSrc),
    case (al_len(NhrSrc) < 20) of
        true -> "failed to extract AArch64 NHR exclusions from src/";
        false -> case (al_len(LopSrc) < 10) of
            true -> "failed to extract AArch64 NHR forbidden l.* ops from src/xa_be_a64_peep.aln";
            false -> case (not (MNhr =:= nil orelse MNhr =:= [])) of
                true -> ("tools/ir_verify/xa_irv_a64_csp.aln (xav-a64-csp-rt-nhr-excl-p) missing compiler NHR exclusion: " ++ MNhr);
                false -> case (not (XNhr =:= nil orelse XNhr =:= [])) of
                    true -> ("tools/ir_verify/xa_irv_a64_csp.aln (xav-a64-csp-rt-nhr-excl-p) has stale NHR exclusion absent from src/: " ++ XNhr);
                    false -> case (not (MLop =:= nil orelse MLop =:= [])) of
                        true -> ("tools/ir_verify/xa_irv_a64_csp.aln (xav-a64-csp-nhr-l-bad-p) missing forbidden NHR l.* op: " ++ MLop);
                        false -> case (not (XLop =:= nil orelse XLop =:= [])) of
                            true -> ("tools/ir_verify/xa_irv_a64_csp.aln (xav-a64-csp-nhr-l-bad-p) has stale NHR l.* op absent from src/: " ++ XLop);
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Self-check for the Phase 0 compiler<->verifier helper-table parity helpers (both directions & fail-closed guards).
% local
xat_irvp_selfcheck() ->
    SrcM = xat_irvp_strs(
        xat_irvp_defs(
            xa_std_parse_lisp("(def f () (or (equal x \"rt_a\") (equal x \"rt_b\")))"),
            ["f"],
            nil
        ),
        fun xat_irvp_rt_p/1,
        #{}
    ),
    LopM = xat_irvp_strs(
        xat_irvp_defs(
            xa_std_parse_lisp("(def g () (or (equal op \"l.alloc\") (equal op \"l.sys\")))"),
            ["g"],
            nil
        ),
        fun xat_irvp_lop_p/1,
        #{}
    ),
    IrvOk = al_put(al_put(#{}, "rt_a", true), "rt_b", true),
    IrvMiss = al_put(#{}, "rt_a", true),
    IrvExtra = al_put(al_put(al_put(#{}, "rt_a", true), "rt_b", true), "rt_stale", true),
    xat_first_err(
        [
            case al_null(xat_irvp_first_missing(maps:keys(SrcM), IrvOk)) of
                true -> nil;
                false -> "irv-parity false positive"
            end,
            case (xat_irvp_first_missing(maps:keys(SrcM), IrvMiss) =:= "rt_b") of
                true -> nil;
                false -> "irv-parity missed dropped rt_b"
            end,
            case (xat_irvp_first_missing(maps:keys(IrvExtra), SrcM) =:= "rt_stale") of
                true -> nil;
                false -> "irv-parity missed stale verifier helper"
            end,
            case (xat_irvp_first_missing(maps:keys(LopM), al_put(#{}, "l.alloc", true)) =:= "l.sys") of
                true -> nil;
                false -> "irv-parity missed dropped l.sys"
            end,
            case (xat_irvp_bclo_missing([al_cons("foo", "rt_clo_foo")], al_put(#{}, "rt_clo_foo", true), #{}) =:= "foo") of
                true -> nil;
                false -> "irv-parity missed dropped builtin closure"
            end
        ]
    ).

%% Phase 0 compiler<->verifier helper-table parity gate: verifies bidirectional AArch64 nogc & NHR equality,
%% x86-64 fpx-soft nogc coverage, and bclo builtin closure parity; fails closed on missing verifier files or empty defs.
% !caps: !fs-ro
xat_phase0_irv_parity(Root) ->
    case (not al_truthy(xat_stat_exists(xat_path_join(Root, "src/xa_be_a64_abi.aln")))) of
        true -> nil;
        false ->
            MissF = xat_irvp_missing_file(
                Root,
                [
                    "src/xa_be_a64_peep.aln",
                    "src/xa_air.aln",
                    "src/xa_comp_word.aln",
                    "src/xa_be_x64.aln",
                    "src/xa_comp_mac.aln",
                    "src/xa_air_rt_link.aln",
                    "tools/ir_verify/xa_irv_a64_csp.aln",
                    "tools/ir_verify/xa_irv_core.aln",
                    "tools/ir_verify/xa_irv_air.aln"
                ]
            ),
            case (not (MissF =:= nil orelse MissF =:= [])) of
                true -> ("missing required compiler/verifier parity source file: " ++ MissF);
                false ->
                    A64Src = xat_irvp_strs(
                        (xat_irvp_read_defs(Root, "src/xa_be_a64_abi.aln", ["xa-be-a64-rt-nogc-p"]) ++ (xat_irvp_read_defs(Root, "src/xa_air.aln", ["xa-air-ffi-nogc-p"]) ++ xat_irvp_read_defs(
                            Root,
                            "src/xa_comp_word.aln",
                            ["xa-word-rt-nogc-p", "xa-word-rt-fix-p", "xa-word-rt-bitop-p"]
                        ))),
                        fun xat_irvp_rt_p/1,
                        #{}
                    ),
                    A64Irv = xat_irvp_strs(
                        xat_irvp_read_defs(Root, "tools/ir_verify/xa_irv_a64_csp.aln", ["xav-a64-csp-rt-nogc-names"]),
                        fun xat_irvp_rt_p/1,
                        #{}
                    ),
                    MA64 = xat_irvp_first_missing(maps:keys(A64Src), A64Irv),
                    XA64 = xat_irvp_first_missing(maps:keys(A64Irv), A64Src),
                    NhrErr = xat_irvp_check_nhr(Root),
                    FpxSrc = xat_irvp_strs(
                        xat_irvp_read_defs(Root, "src/xa_be_x64.aln", ["xa-be-x64-fpx-soft-nogc-p"]),
                        fun xat_irvp_rt_p/1,
                        #{}
                    ),
                    FpxIrv = xat_irvp_strs(
                        xat_irvp_read_defs(Root, "tools/ir_verify/xa_irv_core.aln", ["xav-rt-strict-noalloc-set"]),
                        fun xat_irvp_rt_p/1,
                        #{}
                    ),
                    MFpx = xat_irvp_first_missing(maps:keys(FpxSrc), FpxIrv),
                    BiPairs = xat_irvp_bi_pairs(xa_std_parse_lisp(read_file(xat_path_join(Root, "src/xa_comp_mac.aln"))), nil),
                    BcloDescs = xat_irvp_bclo_descs(
                        (xat_irvp_read_defs(
                            Root,
                            "src/xa_air_rt_link.aln",
                            ["xa-air-rt-bclo-table-a", "xa-air-rt-bclo-table-b"]
                        ) ++ xat_irvp_read_defs(Root, "src/xa_comp_word.aln", ["xa-word-u64-bclo-specs"])),
                        #{}
                    ),
                    BcloIrv = xat_irvp_strs(
                        xat_irvp_read_defs(Root, "tools/ir_verify/xa_irv_air.aln", ["xav-air-builtin-clo-names"]),
                        fun(S) -> is_list(S) end,
                        #{}
                    ),
                    MBclo = xat_irvp_bclo_missing(BiPairs, BcloDescs, BcloIrv),
                    case (al_len(A64Src) < 150) of
                        true -> "failed to extract AArch64 nogc helpers from src/ (check predicate names)";
                        false -> case (al_len(FpxSrc) < 8) of
                            true -> "failed to extract x86-64 fpx-soft nogc helpers from src/xa_be_x64.aln";
                            false -> case (xat_list_len(BiPairs) < 100) of
                                true -> "failed to extract xa-builtin-info clauses from src/xa_comp_mac.aln";
                                false -> case (al_len(BcloDescs) < 100) of
                                    true -> "failed to extract xa-air-rt-bclo-table descriptors from src/xa_air_rt_link.aln";
                                    false -> case (not (MA64 =:= nil orelse MA64 =:= [])) of
                                        true -> ("tools/ir_verify/xa_irv_a64_csp.aln (xav-a64-csp-rt-nogc-names) missing compiler nogc helper: " ++ MA64);
                                        false -> case (not (XA64 =:= nil orelse XA64 =:= [])) of
                                            true -> ("tools/ir_verify/xa_irv_a64_csp.aln (xav-a64-csp-rt-nogc-names) has stale/unsound nogc helper absent from src/: " ++ XA64);
                                            false -> case (not (NhrErr =:= nil orelse NhrErr =:= [])) of
                                                true -> NhrErr;
                                                false -> case (not (MFpx =:= nil orelse MFpx =:= [])) of
                                                    true -> ("tools/ir_verify/xa_irv_core.aln (xav-rt-strict-noalloc-set) missing fpx-soft nogc helper: " ++ MFpx);
                                                    false -> case (not (MBclo =:= nil orelse MBclo =:= [])) of
                                                        true -> ("tools/ir_verify/xa_irv_air.aln (xav-air-builtin-clo-names) missing bclo builtin: " ++ MBclo);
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
    end.

%% Phase 0 unit self-test for the size ratchet lint and module-list parity helpers (positive and negative fixtures).
xat_phase0_size_lint_selfcheck() ->
    Mk = "all:\nCOMPILER_MODULES := $(addprefix src/xa_,ir_asm.aln obj_elf.aln)\nX := 1\n",
    Src = "x\n(def xx-mods ()\n  (list \"src/xa_ir_asm.aln\" ;; first\n        \"xa_obj_elf\"))\n",
    xat_first_err(
        [
            case ([xat_sl_loc(""), xat_sl_loc("a"), xat_sl_loc("a\n"), xat_sl_loc("a\n\nb")] =:= [0, 1, 1, 3]) of
                true -> nil;
                false -> "xat-sl-loc disagrees with wc -l semantics"
            end,
            case ([xat_sl_root("src"), xat_sl_root("/r/x/src/"), xat_sl_root("./src")] =:= [".", "/r/x", "."]) of
                true -> nil;
                false -> "xat-sl-root mis-derived the checkout root"
            end,
            case (xat_ms_makefile_mods(Mk) =:= ["xa_ir_asm", "xa_obj_elf"]) of
                true -> nil;
                false -> "Makefile COMPILER_MODULES parse"
            end,
            case (xat_ms_def_mods(Src, "xx-mods") =:= ["xa_ir_asm", "xa_obj_elf"]) of
                true -> nil;
                false -> "def module-list parse"
            end,
            case ((xat_ms_makefile_mods("\nCOMPILER_MODULES := $(addprefix src/xa_,a\tb \t\r c)\n") =:= ["xa_a", "xa_b", "xa_c"]) andalso
                (xat_ms_def_mods(
                    "(DEF xx-mods\t()\n (list \"xa_a\"))\n(def xx-mods-b () (list \"xa_b\"))",
                    "xx-mods"
                ) =:= ["xa_a"])) of
                true -> nil;
                false -> "COMPILER_MODULES tab/CR split or line-1 DEF module-list parse"
            end,
            case al_null(xat_ms_diff(["a", "b"], ["a", "b"], 0)) of
                true -> nil;
                false -> "modlist diff false positive"
            end,
            case al_null(xat_ms_diff(["a", "b"], ["b", "a"], 0)) of
                true -> "modlist diff missed a reorder";
                false -> nil
            end,
            case al_null(xat_ms_diff(["a", "b"], ["a"], 0)) of
                true -> "modlist diff missed a dropped module";
                false -> nil
            end,
            xat_sl_selfcheck_schema(),
            xat_sl_selfcheck_caps(),
            xat_sl_selfcheck_scan(),
            xat_irvp_selfcheck()
        ]
    ).

%% Init-prefix budget in bytes: the heap `xa_init_program` builds before any `--call` code runs (interned symbols and
%% the quotes below `xa-qs-min-cells`), read as ALLOC_BYTES of an allocation-free call. 0.80 MiB when this gate landed;
%% quotes split under the old 1,024-cell static-image bound had grown it to 8.1 MiB (docs/internals.md).
xat_phase0_init_prefix_budget() ->
    1572864.

%% True on host OS/arch combinations whose native ELF `_start` prints `ALLOC_BYTES=` under `--gc-stats`
%% and whose compiler emits global static-quote DAG images.
xat_phase0_init_prefix_host_p(Sm) ->
    ((Sm =:= "Linux x86_64\n") orelse (Sm =:= "Linux aarch64\n")).

%% Phase 0 init-prefix gate: run the compiler's allocation-free `--gc-stats --call xa-qs-min-cells` and check its
%% ALLOC_BYTES against the budget. Returns the byte count, -1 where it does not apply (no compiler binary, or a host
%% outside Linux x86_64 / Linux aarch64), or a failure string.
% !caps: (!fs-ro !exec)
xat_phase0_init_prefix(Comp) ->
    case ((not al_truthy(xat_stat_exists(Comp))) orelse
        (not al_truthy(xat_phase0_init_prefix_host_p(al_car(al_cdr(sys_exec(["uname", "-sm"], ""))))))) of
        true -> -1;
        false ->
            Res = sys_exec([Comp, "--gc-stats", "--call", "xa-qs-min-cells"], ""),
            Ab = xat_extract_int_after(al_nth(2, Res), "ALLOC_BYTES="),
            case ((not (al_car(Res) =:= 0)) orelse (Ab < 0)) of
                true -> ("probe `" ++ Comp ++ " --gc-stats --call xa-qs-min-cells` failed (rc " ++ al_str(al_car(Res)) ++ "): " ++ xat_trunc(xat_trim(al_nth(2, Res)), 200));
                false -> case (Ab > xat_phase0_init_prefix_budget()) of
                    true -> ("compiler init prefix " ++ al_str(Ab) ++ " B exceeds the " ++ al_str(xat_phase0_init_prefix_budget()) ++ " B budget; quoted data or symbols built at startup grew (see xa-qs-min-cells in src/xa_comp_mod_m4b.aln)");
                    false -> Ab
                end
            end
    end.

%% Phase 0: verify module assembly, embedded-stdlib parity, static/tail-rec/namespace audits, objdump self-check, 0 src/tools
%% collisions (tools/<subdir> shards included), tests/regress headers, the size ratchet lint, module-list parity, and the
%% compiler init-prefix budget.
% !caps: (!io !fs-ro !exec)
xat_run_phase0(Cfg) ->
    T0 = sys_time_ns(),
    Dir = maps:get("dir", Cfg, nil),
    Comp = maps:get("compiler", Cfg, nil),
    ParentDir = xat_dirname(Dir),
    AllPath = xat_path_join(Dir, "xa_compiler_all.aln"),
    Assembled = xat_read_mods_loop(Dir, xat_compiler_modules(), nil),
    Existing = case al_truthy(xat_stat_exists(AllPath)) of
        true -> read_file(AllPath);
        false -> ""
    end,
    case ((not (Existing =:= "")) andalso (not (Assembled =:= Existing))) of
        true -> ("Phase 0: " ++ al_str(xat_list_len(xat_compiler_modules())) ++ "-module concat != xa_compiler_all.aln (" ++ al_str(al_len(Assembled)) ++ " vs " ++ al_str(al_len(Existing)) ++ ")");
        false ->
            RawForms = xa_std_parse_lisp(Assembled),
            HasMac = xat_forms_has_defmacro(RawForms),
            BadMns = case al_truthy(HasMac) of
                true -> xat_check_defmacro_ns(RawForms);
                false -> nil
            end,
            case (not (BadMns =:= nil orelse BadMns =:= [])) of
                true -> ("Phase 0 defmacro namespace violation: " ++ BadMns);
                false ->
                    ExpRes = case al_truthy(HasMac) of
                        true ->
                            case (Existing =:= "") of
                                true -> al_cons(nil, ("Phase 0: missing " ++ AllPath ++ " (run make assemble first)"));
                                false ->
                                    Ex = sys_exec([Comp, "--call", "xa-expand-program", "--aln-file-arg", AllPath, "--format-program"], ""),
                                    Rc = al_nth(0, Ex),
                                    case (Rc =:= 0) of
                                        true -> al_cons(true, xa_std_parse_lisp(al_nth(1, Ex)));
                                        false -> al_cons(nil, ("Phase 0 defmacro expansion failed: " ++ xat_trim(al_nth(2, Ex))))
                                    end
                            end;
                        false -> al_cons(true, RawForms)
                    end,
                    case al_null(al_car(ExpRes)) of
                        true -> al_cdr(ExpRes);
                        false ->
                            Forms = al_cdr(ExpRes),
                            Tnames = xat_collect_type_names_loop(Forms, nil),
                            Tdecls = xat_map_put_list(#{}, Tnames),
                            {values, Arities, Names} = xat_collect_arities_loop(Forms, #{}, nil, Tdecls),
                            Ndefs = xat_list_len(Names),
                            DupDefs = xat_find_dup_names_loop(Names, #{}, nil),
                            DupTypes = xat_find_dup_names_loop(Tnames, #{}, nil),
                            Issues = xat_static_audit(Forms, Arities),
                            BadTr = xat_audit_tail_rec(Forms),
                            BadNs = xat_append_list(xat_check_ns_loop(Names, nil), xat_check_type_ns_loop(Tnames, nil)),
                            BorG = xat_phase0_t21_selfcheck(RawForms),
                            FmG = case xat_phase0_forward_macro_selfcheck() of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    xat_phase0_forward_macro_guard_compiler(RawForms)
                            end,
                            T18g = case xat_phase0_t18c_guard_selfcheck() of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    case xat_phase0_t18c_borrow_guard(RawForms) of
                                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                        _ ->
                                            xat_phase0_t21a_guard(RawForms)
                                    end
                            end,
                            case al_truthy(BorG) of
                                true -> ("Phase 0 linear length source guard: " ++ BorG);
                                false -> case al_truthy(FmG) of
                                    true -> ("Phase 0 forward-macro ordering guard: " ++ FmG);
                                    false -> case al_truthy(T18g) of
                                        true -> ("Phase 0 Wave-T18 borrow source guard: " ++ T18g);
                                        false -> case (not (DupDefs =:= nil orelse DupDefs =:= [])) of
                                            true -> ("Phase 0 duplicate def: " ++ al_car(DupDefs));
                                            false -> case (not (DupTypes =:= nil orelse DupTypes =:= [])) of
                                                true -> ("Phase 0 duplicate type alias: " ++ al_car(DupTypes));
                                                false -> case (not (Issues =:= nil orelse Issues =:= [])) of
                                                    true -> ("Phase 0 static issues (" ++ al_str(xat_list_len(Issues)) ++ "): " ++ string_join(Issues, ", "));
                                                    false -> case (not (BadTr =:= nil orelse BadTr =:= [])) of
                                                        true -> ("Phase 0 non-tail self-rec: " ++ al_car(BadTr));
                                                        false -> case (not (BadNs =:= nil orelse BadNs =:= [])) of
                                                            true -> ("Phase 0 namespace violation: " ++ al_car(BadNs));
                                                            false -> ToolsDir = case al_truthy(xat_contains(Dir, "/")) of
                                                                true -> xat_path_join(ParentDir, "tools");
                                                                false -> "tools"
                                                            end,
                                                            Entries = sys_readdir(ToolsDir),
                                                            {values, SibMap0, Fcnt0} = xat_scan_siblings_loop(ToolsDir, Entries, #{}, 0),
                                                            {values, SibMap, Fcnt} = xat_scan_tool_subdirs_loop(ToolsDir, Entries, SibMap0, Fcnt0),
                                                            Dups = xat_find_collisions_loop(Names, SibMap, nil),
                                                            W12Sc = xat_phase0_wave12_selfcheck(),
                                                            T7Sc = xat_phase0_t7_selfcheck(),
                                                            T9aSc = xat_phase0_t9a_selfcheck(),
                                                            T9bSc = xat_phase0_t9b_selfcheck(),
                                                            T9cSc = xat_phase0_t9c_selfcheck(),
                                                            T11Sc = xat_phase0_t11_selfcheck(),
                                                            SlSc = xat_phase0_size_lint_selfcheck(),
                                                            ObjErr = case (al_truthy(Dups) orelse
                                                                al_truthy(W12Sc) orelse
                                                                al_truthy(T7Sc) orelse
                                                                al_truthy(T9aSc) orelse
                                                                al_truthy(T9bSc) orelse
                                                                al_truthy(T9cSc) orelse
                                                                al_truthy(T11Sc) orelse
                                                                al_truthy(SlSc)) of
                                                                true -> nil;
                                                                false -> xat_objdump_selfcheck()
                                                            end,
                                                            EmbedErr = case (al_truthy(Dups) orelse
                                                                al_truthy(W12Sc) orelse
                                                                al_truthy(T7Sc) orelse
                                                                al_truthy(T9aSc) orelse
                                                                al_truthy(T9bSc) orelse
                                                                al_truthy(T9cSc) orelse
                                                                al_truthy(T11Sc) orelse
                                                                al_truthy(SlSc) orelse
                                                                al_truthy(ObjErr)) of
                                                                true -> nil;
                                                                false -> xat_check_std_embed_parity(Dir)
                                                            end,
                                                            RgErr = case (al_truthy(Dups) orelse
                                                                al_truthy(W12Sc) orelse
                                                                al_truthy(T7Sc) orelse
                                                                al_truthy(T9aSc) orelse
                                                                al_truthy(T9bSc) orelse
                                                                al_truthy(T9cSc) orelse
                                                                al_truthy(T11Sc) orelse
                                                                al_truthy(SlSc) orelse
                                                                al_truthy(ObjErr) orelse
                                                                al_truthy(EmbedErr)) of
                                                                true -> nil;
                                                                false -> xat_phase0_regress_lint(maps:get("regress-dir", Cfg, nil))
                                                            end,
                                                            Root = xat_sl_root(Dir),
                                                            TSl = sys_time_ns(),
                                                            MlErr = case (al_truthy(Dups) orelse
                                                                al_truthy(W12Sc) orelse
                                                                al_truthy(T7Sc) orelse
                                                                al_truthy(T9aSc) orelse
                                                                al_truthy(T9bSc) orelse
                                                                al_truthy(T9cSc) orelse
                                                                al_truthy(T11Sc) orelse
                                                                al_truthy(SlSc) orelse
                                                                al_truthy(ObjErr) orelse
                                                                al_truthy(EmbedErr) orelse
                                                                al_truthy(RgErr)) of
                                                                true -> nil;
                                                                false -> xat_phase0_modlist_sync(Root)
                                                            end,
                                                            T18Err = case (al_truthy(Dups) orelse
                                                                al_truthy(W12Sc) orelse
                                                                al_truthy(T7Sc) orelse
                                                                al_truthy(T9aSc) orelse
                                                                al_truthy(T9bSc) orelse
                                                                al_truthy(T9cSc) orelse
                                                                al_truthy(T11Sc) orelse
                                                                al_truthy(SlSc) orelse
                                                                al_truthy(ObjErr) orelse
                                                                al_truthy(EmbedErr) orelse
                                                                al_truthy(RgErr) orelse
                                                                al_truthy(MlErr)) of
                                                                true -> nil;
                                                                false -> xat_phase0_t18_selfcheck(Root)
                                                            end,
                                                            SizeErr = case (al_truthy(Dups) orelse
                                                                al_truthy(W12Sc) orelse
                                                                al_truthy(T7Sc) orelse
                                                                al_truthy(T9aSc) orelse
                                                                al_truthy(T9bSc) orelse
                                                                al_truthy(T9cSc) orelse
                                                                al_truthy(T11Sc) orelse
                                                                al_truthy(SlSc) orelse
                                                                al_truthy(ObjErr) orelse
                                                                al_truthy(EmbedErr) orelse
                                                                al_truthy(RgErr) orelse
                                                                al_truthy(MlErr) orelse
                                                                al_truthy(T18Err)) of
                                                                true -> nil;
                                                                false -> xat_phase0_size_lint(Root)
                                                            end,
                                                            R2Err = case (al_truthy(Dups) orelse
                                                                al_truthy(W12Sc) orelse
                                                                al_truthy(T7Sc) orelse
                                                                al_truthy(T9aSc) orelse
                                                                al_truthy(T9bSc) orelse
                                                                al_truthy(T9cSc) orelse
                                                                al_truthy(T11Sc) orelse
                                                                al_truthy(SlSc) orelse
                                                                al_truthy(ObjErr) orelse
                                                                al_truthy(EmbedErr) orelse
                                                                al_truthy(RgErr) orelse
                                                                al_truthy(MlErr) orelse
                                                                al_truthy(T18Err) orelse
                                                                al_truthy(SizeErr)) of
                                                                true -> nil;
                                                                false -> xat_phase0_r2_lint(Root)
                                                            end,
                                                            IrvpErr = case (al_truthy(Dups) orelse
                                                                al_truthy(W12Sc) orelse
                                                                al_truthy(T7Sc) orelse
                                                                al_truthy(T9aSc) orelse
                                                                al_truthy(T9bSc) orelse
                                                                al_truthy(T9cSc) orelse
                                                                al_truthy(T11Sc) orelse
                                                                al_truthy(SlSc) orelse
                                                                al_truthy(ObjErr) orelse
                                                                al_truthy(EmbedErr) orelse
                                                                al_truthy(RgErr) orelse
                                                                al_truthy(MlErr) orelse
                                                                al_truthy(T18Err) orelse
                                                                al_truthy(SizeErr) orelse
                                                                al_truthy(R2Err)) of
                                                                true -> nil;
                                                                false -> xat_phase0_irv_parity(Root)
                                                            end,
                                                            SlMs = xat_ms_since(TSl),
                                                            Ip = case (al_truthy(Dups) orelse
                                                                al_truthy(W12Sc) orelse
                                                                al_truthy(T7Sc) orelse
                                                                al_truthy(T9aSc) orelse
                                                                al_truthy(T9bSc) orelse
                                                                al_truthy(T9cSc) orelse
                                                                al_truthy(T11Sc) orelse
                                                                al_truthy(SlSc) orelse
                                                                al_truthy(ObjErr) orelse
                                                                al_truthy(EmbedErr) orelse
                                                                al_truthy(RgErr) orelse
                                                                al_truthy(MlErr) orelse
                                                                al_truthy(T18Err) orelse
                                                                al_truthy(SizeErr) orelse
                                                                al_truthy(R2Err) orelse
                                                                al_truthy(IrvpErr)) of
                                                                true -> nil;
                                                                false -> xat_phase0_init_prefix(Comp)
                                                            end,
                                                            Ms = xat_ms_since(T0),
                                                            case (not (Dups =:= nil orelse Dups =:= [])) of
                                                                true -> ("Phase 0 tools/src name collision: " ++ al_car(Dups));
                                                                false -> case (not (W12Sc =:= nil orelse W12Sc =:= [])) of
                                                                    true -> ("Phase 0 Wave 1+2 auditor self-check: " ++ W12Sc);
                                                                    false -> case (not (T7Sc =:= nil orelse T7Sc =:= [])) of
                                                                        true -> ("Phase 0 Wave T7 auditor self-check: " ++ T7Sc);
                                                                        false -> case (not (T9aSc =:= nil orelse T9aSc =:= [])) of
                                                                            true -> ("Phase 0 Wave T9A auditor self-check: " ++ T9aSc);
                                                                            false -> case (not (T9bSc =:= nil orelse T9bSc =:= [])) of
                                                                                true -> ("Phase 0 Wave T9B auditor self-check: " ++ T9bSc);
                                                                                false -> case (not (T9cSc =:= nil orelse T9cSc =:= [])) of
                                                                                    true -> ("Phase 0 Wave T9C auditor self-check: " ++ T9cSc);
                                                                                    false -> case (not (T11Sc =:= nil orelse T11Sc =:= [])) of
                                                                                        true -> ("Phase 0 Wave T11 auditor self-check: " ++ T11Sc);
                                                                                        false -> case (not (SlSc =:= nil orelse SlSc =:= [])) of
                                                                                            true -> ("Phase 0 size-lint self-check: " ++ SlSc);
                                                                                            false -> case al_truthy(ObjErr) of
                                                                                                true -> ("Phase 0 objdump sanity self-check: " ++ ObjErr);
                                                                                                false -> case al_truthy(EmbedErr) of
                                                                                                    true -> EmbedErr;
                                                                                                    false -> case al_truthy(RgErr) of
                                                                                                        true -> ("Phase 0 regress corpus lint: " ++ RgErr);
                                                                                                        false -> case al_truthy(MlErr) of
                                                                                                            true -> ("Phase 0 compiler module-list parity: " ++ MlErr);
                                                                                                            false -> case al_truthy(T18Err) of
                                                                                                                true -> ("Phase 0 Wave-T18 Stage-0 source guard: " ++ T18Err);
                                                                                                                false -> case al_truthy(SizeErr) of
                                                                                                                    true -> ("Phase 0 size ratchet (docs/REFACTORING-PLAN.md section 2): " ++ SizeErr);
                                                                                                                    false -> case al_truthy(R2Err) of
                                                                                                                        true -> ("Phase 0 R2 kind-64 / TC-offset lint: " ++ R2Err);
                                                                                                                        false -> case al_truthy(IrvpErr) of
                                                                                                                            true -> ("Phase 0 compiler<->ir-verify helper-table parity: " ++ IrvpErr);
                                                                                                                            false -> case is_list(Ip) of
                                                                                                                                true -> ("Phase 0 init-prefix budget (docs/internals.md): " ++ Ip);
                                                                                                                                false -> case (Fcnt < 8) of
                                                                                                                                    true -> ("Phase 0 tools scan found only " ++ al_str(Fcnt) ++ " tools/*.aln files (expected >= 8) in " ++ ToolsDir);
                                                                                                                                    false -> print(
                                                                                                                                        ("  [PASS] Phase 0 (" ++ al_str(Ms) ++ " ms): " ++ al_str(Ndefs) ++ " defuns (" ++ al_str(al_len(Assembled)) ++ " B), " ++ al_str(xat_list_len(xat_compiler_modules())) ++ "-mod==all, stdlib==embed, 0 static, 0 non-tail, xa- ns, 0 src/tools name collisions across " ++ al_str(al_len(SibMap)) ++ " tool defuns (" ++ al_str(Fcnt) ++ " tools/*.aln + tools/<subdir>/*.aln files), tests/regress headers OK, " ++ case (Ip < 0) of
                                                                                                                                            true -> "init prefix skipped (unsupported host), ";
                                                                                                                                            false -> ("init prefix " ++ al_str(Ip) ++ " B <= " ++ al_str(xat_phase0_init_prefix_budget()) ++ " B, ")
                                                                                                                                        end ++ case al_truthy(xat_stat_exists(xat_path_join(Root, "tools/size_ratchet.sexp"))) of
                                                                                                                                            true -> "module lists in sync + size ratchet OK (";
                                                                                                                                            false -> "module lists + size ratchet skipped (scratch --dir without a Makefile) ("
                                                                                                                                        end ++ al_str(SlMs) ++ " ms)")
                                                                                                                                    ),
                                                                                                                                    nil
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
    end.

%% Build the serialized IR/data/BSS program exercising x86-64 IR opcodes 0..75 (RIP-rel, SIB, rep-movsq, popcnt, lock atomics, pause).
xat_ir_test_args_str() ->
    format_sexp(
        [
            [
                ["label", "_start"],
                ["push", 5],
                ["mov-rr", 5, 4],
                ["sub-ri", 4, 64],
                ["lea-rip", 12, "xa_bss_base"],
                ["mov-ri", 8, 100],
                ["mov-ripr", "g_slot", 8],
                ["mov-rrip", 9, "g_slot"],
                ["cmp-ri", 9, 100],
                ["jcc", "ne", "fail_exit"],
                ["mov-mr", 12, 0, 9],
                ["mov-rm", 10, 12, 0],
                ["mov-rr", 13, 12],
                ["mov-mr", 13, 0, 10],
                ["mov-rm", 11, 13, 0],
                ["mov-mr", 5, -8, 11],
                ["mov-rm", 14, 5, -8],
                ["mov-mr", 4, 16, 14],
                ["mov-rm", 15, 4, 16],
                ["cmp-rr", 15, 8],
                ["jcc", "ne", "fail_exit"],
                ["mov-ri", 1, 3],
                ["mov-ri", 0, 305419896],
                ["mov-xr32", 12, 1, 0],
                ["mov-rx32", 2, 12, 1],
                ["cmp-rr", 2, 0],
                ["jcc", "ne", "fail_exit"],
                ["mov-ri", 0, 18838586676582],
                ["mov-xr64", 12, 1, 0],
                ["mov-rx64", 2, 12, 1],
                ["cmp-rr", 2, 0],
                ["jcc", "ne", "fail_exit"],
                ["mov-ri", 0, 0],
                ["mov-ri", 8, 0],
                ["mov-ri", 15, 0],
                ["cmp-rr", 0, 15],
                ["jcc", "ne", "fail_exit"],
                ["mov-ri", 3, 7],
                ["test-ri", 3, 7],
                ["jcc", "e", "fail_exit"],
                ["mov-ri", 7, 8],
                ["test-ri", 7, 7],
                ["jcc", "ne", "fail_exit"],
                ["mov-ri", 15, 16],
                ["test-ri", 15, 7],
                ["jcc", "ne", "fail_exit"],
                ["push-i", 7],
                ["pop", 0],
                ["cmp-ri", 0, 7],
                ["jcc", "ne", "fail_exit"],
                ["push-i", 1000],
                ["pop", 0],
                ["cmp-ri", 0, 1000],
                ["jcc", "ne", "fail_exit"],
                ["mov-ri", 0, 18838586676582],
                ["mov-mr", 12, 64, 0],
                ["mov-mr", 12, 72, 0],
                ["lea-rm", 6, 12, 64],
                ["lea-rm", 7, 12, 96],
                ["mov-ri", 1, 2],
                ["rep-movsq"],
                ["mov-rm", 2, 12, 104],
                ["cmp-rr", 2, 0],
                ["jcc", "ne", "fail_exit"],
                ["align16"],
                ["lea-rip", 3, "sum_sq"],
                ["mov-ri", 7, 10],
                ["call-r", 3],
                ["cmp-ri", 0, 385],
                ["jcc", "ne", "fail_exit"],
                ["mov-ri", 0, -17],
                ["cqo"],
                ["mov-ri", 1, 5],
                ["idiv-r", 1],
                ["cmp-ri", 0, -3],
                ["jcc", "ne", "fail_exit"],
                ["cmp-ri", 2, -2],
                ["jcc", "ne", "fail_exit"],
                ["mov-ri", 0, 7],
                ["shl-ri", 0, 3],
                ["sar-ri", 0, 1],
                ["neg-r", 0],
                ["cmp-ri", 0, -28],
                ["jcc", "ne", "fail_exit"],
                ["mov-ri", 8, 21930],
                ["popcnt-rr", 9, 8],
                ["cmp-ri", 9, 8],
                ["jcc", "ne", "fail_exit"],
                ["mov-ri", 0, 10],
                ["mov-mr", 12, 128, 0],
                ["mov-ri", 1, 5],
                ["lock-xadd-mr", 12, 128, 1],
                ["cmp-ri", 1, 10],
                ["jcc", "ne", "fail_exit"],
                ["mov-rm", 0, 12, 128],
                ["cmp-ri", 0, 15],
                ["jcc", "ne", "fail_exit"],
                ["mov-ri", 1, 20],
                ["lock-xchg-mr", 12, 128, 1],
                ["cmp-ri", 1, 15],
                ["jcc", "ne", "fail_exit"],
                ["mov-ri", 0, 20],
                ["mov-ri", 1, 33],
                ["lock-cmpxchg-mr", 12, 128, 1],
                ["jcc", "ne", "fail_exit"],
                ["mov-rm", 0, 12, 128],
                ["cmp-ri", 0, 33],
                ["jcc", "ne", "fail_exit"],
                ["pause"],
                ["lea-rip", 6, "msg_ok"],
                ["mov-ri", 1, 0],
                ["label", "cp_loop"],
                ["cmp-ri", 1, 7],
                ["jcc", "ge", "cp_done"],
                ["movzx-rx8", 0, 6, 1],
                ["mov-xr8", 12, 1, 0],
                ["add-ri", 1, 1],
                ["jmp", "cp_loop"],
                ["label", "cp_done"],
                ["mov-ri", 0, 1],
                ["mov-ri", 7, 1],
                ["mov-rr", 6, 12],
                ["mov-ri", 2, 7],
                ["syscall"],
                ["mov-ri", 0, 60],
                ["mov-ri", 7, 42],
                ["syscall"],
                ["label", "fail_exit"],
                ["mov-ri", 0, 60],
                ["mov-ri", 7, 1],
                ["syscall"],
                ["label", "sum_sq"],
                ["mov-ri", 0, 0],
                ["label", "sq_loop"],
                ["cmp-ri", 7, 0],
                ["jcc", "le", "sq_done"],
                ["mov-rr", 1, 7],
                ["imul-rr", 1, 7],
                ["add-rr", 0, 1],
                ["sub-ri", 7, 1],
                ["jmp", "sq_loop"],
                ["label", "sq_done"],
                ["ret"]
            ],
            [["label", "g_slot"], ["quad-data", 0], ["label", "msg_ok"], ["ascii", "OK:385\n"], ["align8"]],
            256
        ]
    ).

%% True for an exact Wave-T18 borrow head name (lowercased): never a prefix match, so `&rest` and `&open` are not.
% -spec xat_t18c_bor_head_p(string()) -> boolean().
xat_t18c_bor_head_p(S) ->
    ((S =:= "&vec") orelse
        (S =:= "&map") orelse
        (S =:= "&record") orelse
        (S =:= "&strbuf") orelse
        (S =:= "&i64-vec") orelse
        (S =:= "&f64-vec") orelse
        (S =:= "&f32-vec") orelse
        (S =:= "&i32-vec") orelse
        (S =:= "&u8-vec")).

%% Wave-T18 Stage-0 source guard (docs/WAVE-T18-DESIGN.md Section 11.5, borrow part): no compiler module may use a
%% `&` borrow type, so the cold bootstrap never needs to understand one. String literals naming the heads (the
%% compiler's own tables) are not symbols and pass. Returns an error string or nil.
xat_phase0_t18c_borrow_guard(Forms) ->
    xat_t18c_guard_loop([Forms]).

%% Explicit-stack worker of `xat-phase0-t18c-borrow-guard`: a message naming the offending symbol, or nil.
xat_t18c_guard_loop(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            X = al_car(Stk),
            case (is_list(X) andalso X =/= []) of
                true -> xat_t18c_guard_loop([al_car(X) | al_cons(al_cdr(X), al_cdr(Stk))]);
                false -> case (is_atom(X) andalso
                    (not (X =:= nil orelse X =:= [])) andalso
                    al_truthy(xat_t18c_bor_head_p(string:lowercase(al_str(X))))) of
                    true -> ("borrow type " ++ (al_str(X) ++ " used in a compiler module"));
                    false -> xat_t18c_guard_loop(al_cdr(Stk))
                end
            end
    end.

%% Self-check of the borrow guard: a `(&vec i64)` parameter is caught, while `&rest`, `&open` and a string are not.
xat_phase0_t18c_guard_selfcheck() ->
    case al_null(xat_phase0_t18c_borrow_guard(xa_std_parse_lisp("(def xa-f ((v (&vec i64))) 0)"))) of
        true -> "auditor self-check: a (&vec i64) parameter was not caught";
        false -> case al_truthy(xat_phase0_t18c_borrow_guard(xa_std_parse_lisp("(def xa-g (a &rest r) (list a \"&vec\" (quote &open)))"))) of
            true -> "auditor self-check: &rest, &open or a string literal was taken for a borrow type";
            false -> nil
        end
    end.

%% Lowercase symbol name string, or nil when `x` is not a non-nil symbol.
% local
xat_fm_sym_name(X) ->
    case (is_atom(X) andalso (not (X =:= nil orelse X =:= []))) of
        true -> string:lowercase(al_str(X));
        false -> nil
    end.

%% Collect `(defmacro <name> ...)` inside a `(module <name> <body...>)` form, failing on duplicate `defmacro`.
% local
% -spec xat_fm_collect_mod_defs(any(), integer(), any()) -> any().
xat_fm_collect_mod_defs(Body, Idx, Defs) ->
    case (not (is_list(Body) andalso Body =/= [])) of
        true -> al_cons(true, Defs);
        false ->
            F = al_car(Body),
            H = case (is_list(F) andalso F =/= []) of
                true -> xat_fm_sym_name(al_car(F));
                false -> nil
            end,
            case ((H =:= "defmacro") andalso al_pairp(al_cdr(F))) of
                true ->
                    Mn = xat_fm_sym_name(al_car(al_cdr(F))),
                    case (Mn =:= nil orelse Mn =:= []) of
                        true -> xat_fm_collect_mod_defs(al_cdr(Body), Idx, Defs);
                        false -> case maps:is_key(Mn, Defs) of
                            true -> al_cons(nil, ("duplicate defmacro " ++ Mn ++ " inside module at top-level form #" ++ al_str(Idx) ++ " (first defined at form #" ++ al_str(maps:get(Mn, Defs, nil)) ++ ")"));
                            false -> xat_fm_collect_mod_defs(al_cdr(Body), Idx, al_put(Defs, Mn, Idx))
                        end
                    end;
                false -> xat_fm_collect_mod_defs(al_cdr(Body), Idx, Defs)
            end
    end.

%% Collect top-level and module-level `(defmacro <name> ...)` first definition indices; fails on duplicate `defmacro`.
% local
% -spec xat_fm_collect_defs(any(), integer(), any()) -> any().
xat_fm_collect_defs(Forms, Idx, Defs) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_cons(true, Defs);
        false ->
            F = al_car(Forms),
            H = case (is_list(F) andalso F =/= []) of
                true -> xat_fm_sym_name(al_car(F));
                false -> nil
            end,
            case ((H =:= "defmacro") andalso al_pairp(al_cdr(F))) of
                true -> Mn = xat_fm_sym_name(al_car(al_cdr(F))),
                case (Mn =:= nil orelse Mn =:= []) of
                    true -> xat_fm_collect_defs(al_cdr(Forms), al_wrap((Idx + 1)), Defs);
                    false -> case maps:is_key(Mn, Defs) of
                        true -> al_cons(nil, ("duplicate defmacro " ++ Mn ++ " at top-level form #" ++ al_str(Idx) ++ " (first defined at form #" ++ al_str(maps:get(Mn, Defs, nil)) ++ ")"));
                        false -> xat_fm_collect_defs(al_cdr(Forms), al_wrap((Idx + 1)), al_put(Defs, Mn, Idx))
                    end
                end;
                false -> case ((H =:= "module") andalso al_pairp(al_cdr(F)) andalso al_pairp(al_cdr(al_cdr(F)))) of
                    true -> Mr = xat_fm_collect_mod_defs(al_cdr(al_cdr(F)), Idx, Defs),
                    case al_null(al_car(Mr)) of
                        true -> Mr;
                        false -> xat_fm_collect_defs(al_cdr(Forms), al_wrap((Idx + 1)), al_cdr(Mr))
                    end;
                    false -> xat_fm_collect_defs(al_cdr(Forms), al_wrap((Idx + 1)), Defs)
                end
            end
    end.

%% Bind parameter names from a `def`/`lambda`/`fn` parameter list (supporting typed `(p T)` and `&rest`) into `env`.
% local
xat_fm_bind_params(Ps, Env) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Env;
        false ->
            P = al_car(Ps),
            Pn = case is_atom(P) of
                true -> xat_fm_sym_name(P);
                false -> case ((is_list(P) andalso P =/= []) andalso is_atom(al_car(P))) of
                    true -> xat_fm_sym_name(al_car(P));
                    false -> nil
                end
            end,
            case ((Pn =:= nil orelse Pn =:= []) orelse (Pn =:= "&rest")) of
                true -> xat_fm_bind_params(al_cdr(Ps), Env);
                false -> xat_fm_bind_params(al_cdr(Ps), al_put(Env, Pn, true))
            end
    end.

%% Skip optional `-> <ret>` and `!cap` / `(!cap ...)` effect specs at the start of a `def` body.
% local
xat_fm_skip_def_sig(Body) ->
    B1 = case ((is_list(Body) andalso Body =/= []) andalso
        (xat_fm_sym_name(al_car(Body)) =:= "->") andalso
        al_pairp(al_cdr(Body))) of
        true -> al_cdr(al_cdr(Body));
        false -> Body
    end,
    H = case (is_list(B1) andalso B1 =/= []) of
        true -> al_car(B1);
        false -> nil
    end,
    IsEff = ((is_atom(H) andalso
            (not (H =:= nil orelse H =:= [])) andalso
            (al_len(al_str(H)) > 1) andalso
            (al_at(al_str(H), 0) =:= 33)) orelse
        ((is_list(H) andalso H =/= []) andalso
            is_atom(al_car(H)) andalso
            (not al_null(al_car(H))) andalso
            (al_len(al_str(al_car(H))) > 1) andalso
            (al_at(al_str(al_car(H)), 0) =:= 33))),
    case (al_truthy(IsEff) andalso al_pairp(al_cdr(B1))) of
        true -> al_cdr(B1);
        false -> B1
    end.

%% Push every expression in `xs` onto the forward-macro walker stack with `(env . qq-depth)`.
% local
% -spec xat_fm_push_all(any(), any(), integer(), any()) -> any().
xat_fm_push_all(Xs, Env, Qq, Stk) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> Stk;
        false -> xat_fm_push_all(al_cdr(Xs), Env, Qq, al_cons(al_vec([al_car(Xs), Env, Qq]), Stk))
    end.

%% Push `let` binding init expressions in `env` and collect bound variable names into `env2`.
% local
xat_fm_push_let(Binds, Env, Stk, Env2) ->
    case (not (is_list(Binds) andalso Binds =/= [])) of
        true -> al_cons(Stk, Env2);
        false ->
            B = al_car(Binds),
            case ((is_list(B) andalso B =/= []) andalso is_atom(al_car(B))) of
                true -> Vn = xat_fm_sym_name(al_car(B)),
                Stk1 = case al_pairp(al_cdr(B)) of
                    true -> al_cons(al_vec([al_car(al_cdr(B)), Env, 0]), Stk);
                    false -> Stk
                end,
                xat_fm_push_let(
                    al_cdr(Binds),
                    Env,
                    Stk1,
                    case al_truthy(Vn) of
                        true -> al_put(Env2, Vn, true);
                        false -> Env2
                    end
                );
                false -> case is_atom(B) of
                    true -> Vn_1 = xat_fm_sym_name(B),
                    xat_fm_push_let(
                        al_cdr(Binds),
                        Env,
                        Stk,
                        case al_truthy(Vn_1) of
                            true -> al_put(Env2, Vn_1, true);
                            false -> Env2
                        end
                    );
                    false -> xat_fm_push_let(al_cdr(Binds), Env, Stk, Env2)
                end
            end
    end.

%% Push `let*` binding init expressions sequentially, extending `env` after each binding.
% local
xat_fm_push_let_star(Binds, Env, Stk) ->
    case (not (is_list(Binds) andalso Binds =/= [])) of
        true -> al_cons(Stk, Env);
        false ->
            B = al_car(Binds),
            case ((is_list(B) andalso B =/= []) andalso is_atom(al_car(B))) of
                true -> Vn = xat_fm_sym_name(al_car(B)),
                Stk1 = case al_pairp(al_cdr(B)) of
                    true -> al_cons(al_vec([al_car(al_cdr(B)), Env, 0]), Stk);
                    false -> Stk
                end,
                xat_fm_push_let_star(
                    al_cdr(Binds),
                    case al_truthy(Vn) of
                        true -> al_put(Env, Vn, true);
                        false -> Env
                    end,
                    Stk1
                );
                false -> case is_atom(B) of
                    true -> Vn_1 = xat_fm_sym_name(B),
                    xat_fm_push_let_star(
                        al_cdr(Binds),
                        case al_truthy(Vn_1) of
                            true -> al_put(Env, Vn_1, true);
                            false -> Env
                        end,
                        Stk
                    );
                    false -> xat_fm_push_let_star(al_cdr(Binds), Env, Stk)
                end
            end
    end.

%% Push `cond` clause test and body expressions onto `stk` without treating clause heads as calls.
% local
xat_fm_push_cond(Clauses, Env, Stk) ->
    case (not (is_list(Clauses) andalso Clauses =/= [])) of
        true -> Stk;
        false ->
            Cl = al_car(Clauses),
            xat_fm_push_cond(
                al_cdr(Clauses),
                Env,
                case (is_list(Cl) andalso Cl =/= []) of
                    true -> xat_fm_push_all(Cl, Env, 0, Stk);
                    false -> Stk
                end
            )
    end.

%% Push `case` clause body expressions onto `stk` while skipping quoted key datums.
% local
xat_fm_push_case(Clauses, Env, Stk) ->
    case (not (is_list(Clauses) andalso Clauses =/= [])) of
        true -> Stk;
        false ->
            Cl = al_car(Clauses),
            xat_fm_push_case(
                al_cdr(Clauses),
                Env,
                case ((is_list(Cl) andalso Cl =/= []) andalso al_pairp(al_cdr(Cl))) of
                    true -> xat_fm_push_all(al_cdr(Cl), Env, 0, Stk);
                    false -> Stk
                end
            )
    end.

%% Bind pattern variable names from a `match` pattern (skipping `_`, literals, and constructor heads) into `env`.
% local
xat_fm_bind_pat_stk(Pstk, Env) ->
    case (Pstk =:= nil orelse Pstk =:= []) of
        true -> Env;
        false ->
            P = al_car(Pstk),
            Rest = al_cdr(Pstk),
            case (is_atom(P) andalso (not (P =:= nil orelse P =:= []))) of
                true -> Pn = xat_fm_sym_name(P),
                case ((Pn =:= nil orelse Pn =:= []) orelse (Pn =:= "_") orelse (Pn =:= "t") orelse (Pn =:= "nil")) of
                    true -> xat_fm_bind_pat_stk(Rest, Env);
                    false -> xat_fm_bind_pat_stk(Rest, al_put(Env, Pn, true))
                end;
                false -> case (is_list(P) andalso P =/= []) of
                    true -> xat_fm_bind_pat_stk(xat_fm_push_pat_args(al_cdr(P), Rest), Env);
                    false -> xat_fm_bind_pat_stk(Rest, Env)
                end
            end
    end.

%% Push sub-patterns of a compound `match` pattern onto the pattern-binding stack.
% local
xat_fm_push_pat_args(Xs, Pstk) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> Pstk;
        false -> xat_fm_push_pat_args(al_cdr(Xs), al_cons(al_car(Xs), Pstk))
    end.

%% Push `match` clause bodies onto `stk` with each clause's pattern variables bound in `env`.
% local
xat_fm_push_match(Clauses, Env, Stk) ->
    case (not (is_list(Clauses) andalso Clauses =/= [])) of
        true -> Stk;
        false ->
            Cl = al_car(Clauses),
            case ((is_list(Cl) andalso Cl =/= []) andalso al_pairp(al_cdr(Cl))) of
                true ->
                    Env2 = xat_fm_bind_pat_stk([al_car(Cl)], Env),
                    xat_fm_push_match(al_cdr(Clauses), Env, xat_fm_push_all(al_cdr(Cl), Env2, 0, Stk));
                false -> xat_fm_push_match(al_cdr(Clauses), Env, Stk)
            end
    end.

%% Explicit-stack worker checking one top-level form at `idx` for calls to any `defmacro` defined at `def-idx > idx`.
%% Returns `(cons err used)` where `err` is nil on success and `used` tracks hit allowlist keys.
% local
% -spec xat_fm_walk(any(), integer(), string(), any(), any(), any()) -> any().
xat_fm_walk(Stk, Idx, Caller, Defs, Allow, Used) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> al_cons(nil, Used);
        false ->
            Item = al_car(Stk),
            Rest = al_cdr(Stk),
            Ex = al_at(Item, 0),
            Env = al_at(Item, 1),
            Qq = al_at(Item, 2),
            case (not (is_list(Ex) andalso Ex =/= [])) of
                true -> xat_fm_walk(Rest, Idx, Caller, Defs, Allow, Used);
                false ->
                    H = xat_fm_sym_name(al_car(Ex)),
                    Args = al_cdr(Ex),
                    case (Qq > 0) of
                        true -> case (H =:= "quasiquote") of
                            true -> xat_fm_walk(
                                case (is_list(Args) andalso Args =/= []) of
                                    true -> al_cons(al_vec([al_car(Args), Env, al_wrap((Qq + 1))]), Rest);
                                    false -> Rest
                                end,
                                Idx,
                                Caller,
                                Defs,
                                Allow,
                                Used
                            );
                            false -> case ((H =:= "unquote") orelse (H =:= "unquote-splicing")) of
                                true -> xat_fm_walk(
                                    case (is_list(Args) andalso Args =/= []) of
                                        true -> al_cons(al_vec([al_car(Args), Env, al_wrap((Qq - 1))]), Rest);
                                        false -> Rest
                                    end,
                                    Idx,
                                    Caller,
                                    Defs,
                                    Allow,
                                    Used
                                );
                                false -> xat_fm_walk(
                                    [al_vec([al_car(Ex), Env, Qq]) | al_cons(al_vec([Args, Env, Qq]), Rest)],
                                    Idx,
                                    Caller,
                                    Defs,
                                    Allow,
                                    Used
                                )
                            end
                        end;
                        false -> case ((H =:= "quote") orelse (H =:= "defmacro") orelse (H =:= "struct") orelse (H =:= "defstruct")) of
                            true -> xat_fm_walk(Rest, Idx, Caller, Defs, Allow, Used);
                            false -> case (H =:= "quasiquote") of
                                true -> xat_fm_walk(
                                    case (is_list(Args) andalso Args =/= []) of
                                        true -> al_cons(al_vec([al_car(Args), Env, 1]), Rest);
                                        false -> Rest
                                    end,
                                    Idx,
                                    Caller,
                                    Defs,
                                    Allow,
                                    Used
                                );
                                false -> case ((H =:= "def") orelse (H =:= "def-") orelse (H =:= "defun") orelse (H =:= "defun-local")) of
                                    true -> case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                        true ->
                                            Env2 = xat_fm_bind_params(al_car(al_cdr(Args)), Env),
                                            Body = xat_fm_skip_def_sig(al_cdr(al_cdr(Args))),
                                            xat_fm_walk(xat_fm_push_all(Body, Env2, 0, Rest), Idx, Caller, Defs, Allow, Used);
                                        false -> xat_fm_walk(Rest, Idx, Caller, Defs, Allow, Used)
                                    end;
                                    false -> case ((H =:= "lambda") orelse (H =:= "fn")) of
                                        true -> case (is_list(Args) andalso Args =/= []) of
                                            true ->
                                                Env2_1 = xat_fm_bind_params(al_car(Args), Env),
                                                xat_fm_walk(xat_fm_push_all(al_cdr(Args), Env2_1, 0, Rest), Idx, Caller, Defs, Allow, Used);
                                            false -> xat_fm_walk(Rest, Idx, Caller, Defs, Allow, Used)
                                        end;
                                        false -> case (H =:= "let") of
                                            true -> case (is_list(Args) andalso Args =/= []) of
                                                true ->
                                                    case (is_atom(al_car(Args)) andalso (not al_null(al_car(Args))) andalso al_pairp(al_cdr(Args))) of
                                                        true ->
                                                            Ln = xat_fm_sym_name(al_car(Args)),
                                                            Lr = xat_fm_push_let(
                                                                al_car(al_cdr(Args)),
                                                                Env,
                                                                Rest,
                                                                case al_truthy(Ln) of
                                                                    true -> al_put(Env, Ln, true);
                                                                    false -> Env
                                                                end
                                                            ),
                                                            xat_fm_walk(
                                                                xat_fm_push_all(al_cdr(al_cdr(Args)), al_cdr(Lr), 0, al_car(Lr)),
                                                                Idx,
                                                                Caller,
                                                                Defs,
                                                                Allow,
                                                                Used
                                                            );
                                                        false ->
                                                            Lr_1 = xat_fm_push_let(al_car(Args), Env, Rest, Env),
                                                            xat_fm_walk(
                                                                xat_fm_push_all(al_cdr(Args), al_cdr(Lr_1), 0, al_car(Lr_1)),
                                                                Idx,
                                                                Caller,
                                                                Defs,
                                                                Allow,
                                                                Used
                                                            )
                                                    end;
                                                false -> xat_fm_walk(Rest, Idx, Caller, Defs, Allow, Used)
                                            end;
                                            false -> case (H =:= "let*") of
                                                true -> case (is_list(Args) andalso Args =/= []) of
                                                    true ->
                                                        Lr_2 = xat_fm_push_let_star(al_car(Args), Env, Rest),
                                                        xat_fm_walk(
                                                            xat_fm_push_all(al_cdr(Args), al_cdr(Lr_2), 0, al_car(Lr_2)),
                                                            Idx,
                                                            Caller,
                                                            Defs,
                                                            Allow,
                                                            Used
                                                        );
                                                    false -> xat_fm_walk(Rest, Idx, Caller, Defs, Allow, Used)
                                                end;
                                                false -> case (H =:= "bind") of
                                                    true -> case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                                        true ->
                                                            Env2_2 = xat_fm_bind_params(al_car(Args), Env),
                                                            Stk1 = al_cons(al_vec([al_car(al_cdr(Args)), Env, 0]), Rest),
                                                            xat_fm_walk(xat_fm_push_all(al_cdr(al_cdr(Args)), Env2_2, 0, Stk1), Idx, Caller, Defs, Allow, Used);
                                                        false -> xat_fm_walk(Rest, Idx, Caller, Defs, Allow, Used)
                                                    end;
                                                    false -> case (H =:= "cond") of
                                                        true -> xat_fm_walk(xat_fm_push_cond(Args, Env, Rest), Idx, Caller, Defs, Allow, Used);
                                                        false -> case (H =:= "case") of
                                                            true -> case (is_list(Args) andalso Args =/= []) of
                                                                true ->
                                                                    Stk1_1 = al_cons(al_vec([al_car(Args), Env, 0]), xat_fm_push_case(al_cdr(Args), Env, Rest)),
                                                                    xat_fm_walk(Stk1_1, Idx, Caller, Defs, Allow, Used);
                                                                false -> xat_fm_walk(Rest, Idx, Caller, Defs, Allow, Used)
                                                            end;
                                                            false -> case (H =:= "match") of
                                                                true -> case (is_list(Args) andalso Args =/= []) of
                                                                    true ->
                                                                        Stk1_2 = al_cons(al_vec([al_car(Args), Env, 0]), xat_fm_push_match(al_cdr(Args), Env, Rest)),
                                                                        xat_fm_walk(Stk1_2, Idx, Caller, Defs, Allow, Used);
                                                                    false -> xat_fm_walk(Rest, Idx, Caller, Defs, Allow, Used)
                                                                end;
                                                                false -> case ((not (H =:= nil orelse H =:= [])) andalso
                                                                    maps:is_key(H, Defs) andalso
                                                                    (not maps:is_key(H, Env)) andalso
                                                                    (Idx < maps:get(H, Defs, nil))) of
                                                                    true -> Akey = (Caller ++ ":" ++ H),
                                                                    case (al_truthy(Allow) andalso maps:is_key(Akey, Allow)) of
                                                                        true -> xat_fm_walk(xat_fm_push_all(Args, Env, 0, Rest), Idx, Caller, Defs, Allow, al_put(Used, Akey, true));
                                                                        false -> al_cons(("forward macro call (" ++ H ++ ") in " ++ Caller ++ " (top-level form #" ++ al_str(Idx) ++ ") before (defmacro " ++ H ++ " ...) at form #" ++ al_str(maps:get(H, Defs, nil))), Used)
                                                                    end;
                                                                    false -> Stk1_3 = case al_pairp(al_car(Ex)) of
                                                                        true -> al_cons(al_vec([al_car(Ex), Env, 0]), Rest);
                                                                        false -> Rest
                                                                    end,
                                                                    xat_fm_walk(xat_fm_push_all(Args, Env, 0, Stk1_3), Idx, Caller, Defs, Allow, Used)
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

%% Extract a human-readable top-level caller name for diagnostics.
% local
% -spec xat_fm_caller_name(any(), integer()) -> string().
xat_fm_caller_name(F, Idx) ->
    H = case (is_list(F) andalso F =/= []) of
        true -> xat_fm_sym_name(al_car(F));
        false -> nil
    end,
    case (((H =:= "def") orelse (H =:= "def-") orelse (H =:= "defun") orelse (H =:= "defun-local")) andalso
        al_pairp(al_cdr(F))) of
        true ->
            Hdr = al_car(al_cdr(F)),
            case is_atom(Hdr) of
                true -> al_str(Hdr);
                false -> case ((is_list(Hdr) andalso Hdr =/= []) andalso is_atom(al_car(Hdr))) of
                    true -> al_str(al_car(Hdr));
                    false -> ("top-level#" ++ al_str(Idx))
                end
            end;
        false -> ("top-level#" ++ al_str(Idx))
    end.

%% Verify every key in `allow` was exercised by the scan so stale allowlist entries fail closed as a ratchet.
% local
xat_fm_check_stale_allow(Keys, Used) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> nil;
        false ->
            K = al_car(Keys),
            case (not maps:is_key(K, Used)) of
                true -> ("stale forward-macro allowlist entry: " ++ K ++ " (remove from allowlist)");
                false -> xat_fm_check_stale_allow(al_cdr(Keys), Used)
            end
    end.

%% Scan all top-level forms in order, failing on any forward macro invocation or stale allowlist entry.
% local
% -spec xat_fm_scan_forms(any(), integer(), any(), any(), any()) -> any().
xat_fm_scan_forms(Forms, Idx, Defs, Allow, Used) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true ->
            case al_truthy(Allow) of
                true -> xat_fm_check_stale_allow(maps:keys(Allow), Used);
                false -> nil
            end;
        false ->
            F = al_car(Forms),
            Caller = xat_fm_caller_name(F, Idx),
            Wr = xat_fm_walk([al_vec([F, #{}, 0])], Idx, Caller, Defs, Allow, Used),
            case al_truthy(al_car(Wr)) of
                true -> al_car(Wr);
                false -> xat_fm_scan_forms(al_cdr(Forms), al_wrap((Idx + 1)), Defs, Allow, al_cdr(Wr))
            end
    end.

%% Run the forward-macro ordering guard with an optional allowlist (ratcheted for stale entries).
% local
xat_fm_run_guard(RawForms, Allow) ->
    Dr = xat_fm_collect_defs(RawForms, 0, #{}),
    case al_null(al_car(Dr)) of
        true -> al_cdr(Dr);
        false -> case (al_len(al_cdr(Dr)) =:= 0) of
            true -> case al_truthy(Allow) of
                true -> xat_fm_check_stale_allow(maps:keys(Allow), #{});
                false -> nil
            end;
            false -> xat_fm_scan_forms(RawForms, 0, al_cdr(Dr), Allow, #{})
        end
    end.

%% Phase 0 static forward-macro ordering guard (strict, zero allowlist): every call to a `defmacro` must appear
%% after its `(defmacro ...)` definition so cold Stage-0 bootstrap never fails where warm Stage-2 passes.
xat_phase0_forward_macro_guard(RawForms) ->
    xat_fm_run_guard(RawForms, nil).

%% Compiler-tree wrapper for `xat-phase0-forward-macro-guard`: strictly zero waivers (`nil` allowlist).
xat_phase0_forward_macro_guard_compiler(RawForms) ->
    xat_fm_run_guard(RawForms, nil).

%% Self-check of the forward-macro ordering guard covering post-def use, forward use, lexical shadowing,
%% struct/match/named-let forms, quote/quasiquote data, duplicate defmacro (top & module), and stale allowlist.
xat_phase0_forward_macro_selfcheck() ->
    OkPost = "(defmacro xa-m (x) x) (def xa-f (a) (xa-m a))",
    BadFwd = "(def xa-f (a) (xa-m a)) (defmacro xa-m (x) x)",
    OkShadow = "(def xa-f (xa-m) (xa-m 1)) (def xa-g (x) (let ((xa-m x)) (xa-m 1))) (def xa-h (x) (let* ((xa-m x)) (xa-m 1))) (def xa-k () (lambda (xa-m) (xa-m 1))) (defmacro xa-m (x) x)",
    OkForms = "(struct xa-s (xa-m i64)) (defstruct xa-s2 (xa-m i64)) (def xa-f (v) (match v ((Some xa-m) (xa-m 1)))) (def xa-g () (let xa-m ((n 0)) (if (= n 0) 0 (xa-m 0)))) (defmacro xa-m (x) x)",
    OkQuote = "(def xa-f () (list '(xa-m 1) `(xa-m 2))) (defmacro xa-m (x) x)",
    BadUnq = "(def xa-f () `(ok ,(xa-m 1))) (defmacro xa-m (x) x)",
    BadDup = "(defmacro xa-m (x) x) (defmacro xa-m (x) x)",
    BadMdup = "(module M (defmacro xa-m (x) x) (defmacro xa-m (y) y))",
    case al_truthy(xat_phase0_forward_macro_guard(xa_std_parse_lisp(OkPost))) of
        true -> "forward-macro self-check: valid post-defmacro use was rejected";
        false -> case al_null(xat_phase0_forward_macro_guard(xa_std_parse_lisp(BadFwd))) of
            true -> "forward-macro self-check: forward macro call before defmacro was not caught";
            false -> case al_truthy(xat_phase0_forward_macro_guard(xa_std_parse_lisp(OkShadow))) of
                true -> "forward-macro self-check: lexically shadowed macro name was falsely rejected";
                false -> case al_truthy(xat_phase0_forward_macro_guard(xa_std_parse_lisp(OkForms))) of
                    true -> "forward-macro self-check: struct/match/named-let binding was falsely rejected";
                    false -> case al_truthy(xat_phase0_forward_macro_guard(xa_std_parse_lisp(OkQuote))) of
                        true -> "forward-macro self-check: quoted/quasiquoted macro name was falsely rejected";
                        false -> case al_null(xat_phase0_forward_macro_guard(xa_std_parse_lisp(BadUnq))) of
                            true -> "forward-macro self-check: unquoted forward macro call inside quasiquote was not caught";
                            false -> case al_null(xat_phase0_forward_macro_guard(xa_std_parse_lisp(BadDup))) of
                                true -> "forward-macro self-check: duplicate defmacro was not caught";
                                false -> case al_null(xat_phase0_forward_macro_guard(xa_std_parse_lisp(BadMdup))) of
                                    true -> "forward-macro self-check: duplicate defmacro inside module was not caught";
                                    false -> case al_null(xat_fm_run_guard(xa_std_parse_lisp(OkPost), #{"xa-f:xa-m" => true})) of
                                        true -> "forward-macro self-check: stale allowlist entry was not caught";
                                        false -> nil
                                    end
                                end
                            end
                        end
                    end
                end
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

al_apply(F, Args) when is_function(F) -> erlang:apply(F, Args).

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

