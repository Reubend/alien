% [Alien pure view (erlang) | 41 fns, 0 structs | 13 effectful]
-module(alien_mod).
-export([xan_st_r6_soundness_and_regressions/0, xan_st_typed_lets/0, xan_st_w8_bug_fixes/0, xan_st_t9a_unions_pid_rest/0, xan_st_t9b_eff_data_and_len_vecs/0, xan_st_t9c_traits_constrained_generics/0, xan_st_all_rejected_with/3, xan_st_eqv_rejected/3, xan_st_eqv_first_fail/2, xan_st_equiv_trap_model/0, xan_st_contract_guards/0, xan_st_rejected_why/1, xan_st_eqv_rejected_why/2, xan_st_r29_contract_mode/0, xan_st_values_slot_events/0, xan_st_r32_contract_equiv/0, xan_st_int_ok_readbacks/0, xan_st_values_forward_events/0, xan_st_r34_contract_equiv/0, xan_st_t11_int_num_modtraits_v2/0, xan_st_deep_vc_scaling/0]).

%% Round-6 soundness & regression suite: intra-clause `(or ...)` V-05 bypass rejection, exact impure op names
%% (`Node` ADT variant), n-ary subtraction, `(pair A B)` cons, bidirectional `if` ADT inference, empty `case` keys,
%% `cond`/`case` list fallthrough, and multi-field nested `(or ...)` ADT exhaustiveness.
% !caps: (!io !try)
xan_st_r6_soundness_and_regressions() ->
    OkSrc = ("(data (Tree a) (Leaf (v a)) (Node (l (Tree a)) (r (Tree a))))\n" ++ "(def tree-leaf-p ((t0 (Tree i64))) -> i64 (ensures (or (= result 0) (= result 1))) (match t0 ((Leaf _) 1) ((Node _ _) 0)))\n" ++ "(type IntOp (fn (i64) i64))\n" ++ "(type BinOp (fn (i64 i64) i64))\n" ++ "(def keep-pair-fn ((f IntOp) (g BinOp)) -> (pair IntOp BinOp) (cons f g))\n" ++ "(def cond-list ((x i64)) -> (list i64) (ensures (>= (len result) 0)) (cond ((> x 0) (list x))))\n" ++ "(def case-list ((x i64)) -> (list i64) (ensures (>= (len result) 0)) (case x (1 (list x)) (() (list 9))))\n" ++ "(data (OptR6 a) (NoneR6) (SomeR6 (v a)))\n" ++ "(def phantom-let ((x i64)) -> (OptR6 i64) (let ((o (if (> x 0) (NoneR6) (SomeR6 x)))) o))\n" ++ "(data ColR6 (RedR6) (GreenR6) (BlueR6))\n" ++ "(data WrapR6 (WrR6 (c ColR6) (n i64)))\n" ++ "(def wrap-score ((w WrapR6)) -> i64 (ensures (and (>= result 0) (<= result 2)))\n" ++ "  (match w ((WrR6 (or RedR6 GreenR6) n) :when (> n 0) 2) ((WrR6 (or RedR6 GreenR6) _) 1) ((WrR6 BlueR6 _) 0)))\n" ++ "(def sub3 ((a i64) (b i64) (c i64)) -> i64\n" ++ "  (requires (and (>= a 0) (<= a 100) (>= b 0) (<= b 100) (>= c 0) (<= c 100)))\n" ++ "  (ensures (= result (- (- a b) c))) (- a b c))\n"),
    OkR = xan_verify_source(OkSrc),
    BadSrcs = [
        "(data ColE (RedE) (BlueE)) (data (QuadE a) (MkQE (c a) (d ColE) (u i64) (v i64))) (def evil ((q (QuadE ColE))) -> i64 (ensures (= result 1)) (match q ((MkQE c _ _ _) (match (MkQE c (RedE) 1 0) ((or (MkQE RedE RedE x _) (MkQE BlueE RedE x _) (MkQE _ _ _ x)) x)))))",
        "(data ColE (RedE) (BlueE)) (data (TrioE a) (MkTE (c a) (u i64) (v i64))) (def evil2 ((tr (TrioE ColE))) -> i64 (ensures (= result 1)) (match tr ((MkTE c _ _) (match (MkTE c 1 0) ((or (MkTE RedE x _) (MkTE BlueE x _) (MkTE _ _ x)) x)))))",
        "(data ColE (RedE) (BlueE)) (data (BoxE a) (MkBE (c a))) (def evil3 ((b (BoxE ColE))) -> i64 (ensures (= result 1)) (match b ((or (MkBE RedE) (MkBE BlueE) _) 1)))",
        "(data ColE (RedE) (BlueE)) (data (BoxE a) (MkBE (c a))) (def evil4 ((b (BoxE ColE))) -> i64 (ensures (= result 1)) (match b ((MkBE (or RedE BlueE _)) 1)))",
        "(data ColR6 (RedR6) (GreenR6) (BlueR6)) (data WrapR6 (WrR6 (c ColR6) (n i64))) (def bad-wrap ((w WrapR6)) -> i64 (match w ((WrR6 (or RedR6 GreenR6) _) 1)))"
    ],
    BadR = xan_st_all_rejected(BadSrcs, 0),
    Ok = case al_truthy(al_car(OkR)) of true -> al_car(BadR); false -> nil end,
    xan_st_report(
        "r6-soundness-and-regressions",
        Ok,
        case al_truthy(Ok) of
            true -> V = al_cdr(OkR),
            ("defuns=" ++ al_str(al_at(V, 0)) ++ " specs=" ++ al_str(al_at(V, 1)) ++ " " ++ xan_st_rej_count(BadR, BadSrcs));
            false -> case al_null(al_car(OkR)) of
                true -> ("positive suite failed: " ++ al_str(al_cdr(OkR)));
                false -> al_cdr(BadR)
            end
        end
    ).

%% Verify typed let/let*/par-let bindings (plain, !unique, with-arena, aliased, and module-qualified) and reject invalid let types.
% !caps: (!io !try)
xan_st_typed_lets() ->
    OkSrc = ("(type Pos i64)\n" ++ "(def (typed-id a) ((x a)) -> a (let (((y a) x)) y))\n" ++ "(def typed-let-any () -> i64 (let (((unused any) (typed-id 1))) 0))\n" ++ "(module tm\n" ++ "  (export wrap-id Box)\n" ++ "  (struct Box (v i64))\n" ++ "  (def wrap-id ((n i64 (>= n 0))) -> (i64 (>= result 0))\n" ++ "    (let (((a i64) n)) a)))\n" ++ "(module tm2\n" ++ "  (import tm)\n" ++ "  (export gid gid-imp)\n" ++ "  (struct a (x i64))\n" ++ "  (def (gid a) ((v a)) -> a\n" ++ "    (let (((y a) v)) y))\n" ++ "  (def (gid-imp Box) ((v Box)) -> Box\n" ++ "    (if t (let* (((y Box) v)) y) v)))\n" ++ "(import tm)\n" ++ "(import tm2)\n" ++ "(def typed-let-mod-gen ((n i64)) -> (i64 (= result n))\n" ++ "  (gid-imp (gid n)))\n" ++ "(def typed-let-i64 ((n i64 (and (>= n 0) (<= n 1000)))) -> (i64 (>= result 1))\n" ++ "  (let (((a Pos) (+ n 1)))\n" ++ "    (let* (((b i64) (+ a 1)))\n" ++ "      (par-let (((c i64) a) ((d i64) b))\n" ++ "        (+ (wrap-id c) (- d b))))))\n" ++ "(def arena-typed-let ((n i64 (and (>= n 1) (<= n 1024)))) -> (i64 (= result n))\n" ++ "  (with-arena\n" ++ "    (let* (((v0 !i64-vec) (i64-vec-make n 0))\n" ++ "           ((v1 !i64-vec) (i64-vec-set v0 0 42)))\n" ++ "      (i64-vec-len v1))))\n"),
    OkR = xan_verify_source(OkSrc),
    BadSrcs = [
        "(def f () (let (((x i64) \"bad\")) 0))",
        "(def f () -> i64 (let (((x i64) \"bad\")) 0))",
        "(def f () -> i64 (let* (((x i64) 1) ((x str) x)) 0))",
        "(def f () -> i64 (par-let (((x i64) 1) ((y str) 2)) x))",
        "(def f ((n i64)) -> i64 (let (((x NoSuchType) n)) x))",
        "(def f ((v (vec i64))) -> i64 (let (((x (!vec !vec)) v)) 0))",
        "(def f ((n i64)) -> i64 (let (((x i64 extra) n)) x))"
    ],
    BadR = xan_st_all_rejected(BadSrcs, 0),
    Ok = case al_truthy(al_car(OkR)) of true -> al_car(BadR); false -> nil end,
    xan_st_report(
        "typed-let-bindings",
        Ok,
        case al_truthy(Ok) of
            true -> ("typed let/let*/par-let/!unique/with-arena proved, invalid let types and RHS mismatches rejected=" ++ al_str(al_cdr(BadR)) ++ "/" ++ al_str(xan_proper_list_len(BadSrcs)));
            false -> case al_null(al_car(OkR)) of
                true -> ("valid typed-let suite failed: " ++ al_str(al_cdr(OkR)));
                false -> al_cdr(BadR)
            end
        end
    ).

%% Verify Wave-8 verifier bug fixes: unguarded def (values ...), bare lambda params, unannotated lambda returns,
%% effectful typed-let auditing, T7 --equiv-orig (values/tuple/fn/!e), and (? T) cond/and/or narrowing.
% !caps: (!io !try)
xan_st_w8_bug_fixes() ->
    OkSrc = ("(def good-1v ((x i64)) -> (values i64) (requires (< x 100)) (values (+ x 1)))\n" ++ "(def good-mv ((x i64)) -> (values i64 str) (values x \"ok\"))\n" ++ "(def good-lam-mv ((v (vec i64))) -> (fn () (values i64 i64)) (lambda () -> (values i64 i64) (values (vec-get-or v 0 0) 0)))\n" ++ "(def mk-typed () -> (fn (i64) i64) (lambda ((x i64)) -> i64 (if (> x 1152921504606846975) (/ 1 0) (fx+ x 0))))\n" ++ "(def mk-valid-unann () -> (fn (i64) i64) (lambda ((x i64)) (fx+ x 0)))\n" ++ "(def eff-shadow () -> i64 !io (let (((lambda (fn (i64) i64)) (lambda ((z i64)) -> i64 z))) (lambda 2)))\n" ++ "(def f-cond-opt ((x i64)) -> (? i64) (cond ((> x 0) x)))\n" ++ "(def f-and-val ((x (? i64))) -> bool (and (not (null x)) (> x 0)))\n" ++ "(def f-or-val ((x (? i64))) -> bool (or (null x) (> x 0)))\n" ++ "(def f-or-cond ((x (? i64))) -> i64 (if (or (null x) (> x 0)) 1 0))\n" ++ "(def f-or-else ((x (? i64)) (y (? i64))) -> i64 (if (or (null x) (null y)) 0 (if (and (< x 100) (< y 100) (> x -100) (> y -100)) (+ x y) 0)))\n"),
    OkR = xan_verify_source(OkSrc),
    BadSrcs = [
        "(def prove-false-1v ((v (vec i64))) -> (values i64) (ensures (<= result 1152921504606846975)) (values (vec-get-or v 0 0)))",
        "(def rec-mv ((n i64) (v (vec i64))) -> (values i64 i64) (requires (>= n 0)) (decreases n) (if (= n 0) (values (vec-get-or v 0 0) 0) (rec-mv (- n 1) v)))",
        "(def bad-def-mv ((v (vec i64))) -> (values i64 str) (values (vec-get-or v 0 0) \"ok\"))",
        "(def mk-bad () -> (fn (i64) i64) (lambda (x) -> i64 (if (> x 1152921504606846975) (/ 1 0) (fx+ x 0))))",
        "(def mk-bad-fx () -> (fn (i64) i64) (lambda (x) -> i64 (fx+ x 0)))",
        "(def mk-bad-tup () -> (fn ((tuple i64 str)) i64) (lambda (tp) -> i64 (if (= (vec-len tp) 2) 0 (/ 1 0))))",
        "(def mk-bad-ret ((v (vec i64))) -> (fn () i64) (lambda () (vec-get-or v 0 0)))",
        "(def mk-bad-ret-mv ((v (vec i64))) -> (fn () (values i64 i64)) (lambda () (values (vec-get-or v 0 0) 0)))",
        "(def eff-bad () -> i64 !io (let (((x i64) (lambda ((v !vec)) -> !vec v))) 0))",
        "(def eff-bad-star () -> i64 !io (let* (((x i64) 1) ((y i64) (lambda ((v !vec)) -> i64 0))) 0))",
        "(def bad-opt-bool ((b (? bool))) -> bool (and (not (null b)) (equal b t)))",
        "(def bad-shadow-null ((x (? i64))) -> bool (let ((null (lambda ((z (? i64))) -> bool nil))) (and (not (null x)) (> x 0))))",
        "(def bad-or-bool ((b (? bool))) -> bool (or (null b) (equal b t)))"
    ],
    BadR = xan_st_all_rejected(BadSrcs, 0),
    EqGood = [
        al_cons("(def f-val ((n i64)) -> (values i64 str) (values (fx+ n 0) \"ok\"))\n(def f-tup ((n i64)) -> (tuple i64 str) (vec (fx+ n 0) \"ok\"))", "(def f-val ((n i64)) -> (values i64 str) (values n \"ok\"))\n(def f-tup ((n i64)) -> (tuple i64 str) (vec n \"ok\"))"),
        al_cons("(def lam-f ((n i64)) -> (fn (i64) i64) (lambda ((x i64)) -> i64 (fx+ n 0)))", "(def lam-f ((n i64)) -> (fn (i64) i64) (lambda ((x i64)) -> i64 n))"),
        al_cons("(def (eff-f !e) ((g (fn (i64) i64 !e)) (n i64)) -> i64 !e (fx+ n 0))", "(def (eff-f !e) ((g (fn (i64) i64 !e)) (n i64)) -> i64 !e n)")
    ],
    EqBad = [
        al_cons("(def f-val ((n i64)) -> (values i64 str) (values (fx+ n 0) \"ok\"))", "(def f-val ((n i64)) -> (values i64 str) (values (fx+ n 1) \"ok\"))"),
        al_cons("(def f-tup ((n i64)) -> (tuple i64 str) (vec (fx+ n 0) \"ok\"))", "(def f-tup ((n i64)) -> (tuple i64 str) (vec n \"bad\"))"),
        al_cons("(def lam-f ((n i64)) -> (fn (i64) i64) (lambda ((x i64)) -> i64 (fx+ n 0)))", "(def lam-f ((n i64)) -> (fn (i64) i64) (lambda ((x i64)) -> i64 (fx+ n 1)))"),
        al_cons("(def (eff-f !e) ((g (fn (i64) i64 !e)) (n i64)) -> i64 !e (fx+ n 0))", "(def (eff-f !e) ((g (fn (i64) i64 !e)) (n i64)) -> i64 !e (fx+ n 1))"),
        al_cons("(def (eff-imp !e) ((g (fn (i64) i64 !e)) (n i64)) -> i64 !e (funcall g (fx+ n 0)))", "(def (eff-imp !e) ((g (fn (i64) i64 !e)) (n i64)) -> i64 !e (funcall g n))"),
        al_cons("(type Foo i64)\n(def (f !e) ((n i64)) -> (fn (i64) i64) !e (lambda ((x Foo)) -> i64 0))", "(type Foo any)\n(def (f !e) ((n i64)) -> (fn (i64) i64) !e (lambda ((x Foo)) -> i64 (if (> x 1152921504606846975) (/ 1 0) 0)))")
    ],
    EqFail = xan_st_equiv_suite_fail(
        EqGood,
        EqBad,
        "eq",
        "an invalid T7 equivalence was unexpectedly accepted",
        1
    ),
    Ok = case al_truthy(al_car(OkR)) of
        true ->
            case al_truthy(al_car(BadR)) of true -> (EqFail =:= nil orelse EqFail =:= []); false -> nil end;
        false -> nil
    end,
    xan_st_report(
        "w8-bug-fixes",
        Ok,
        case al_truthy(Ok) of
            true -> ("positive=ok " ++ xan_st_rej_count(BadR, BadSrcs) ++ xan_st_equiv_counts(EqGood, EqBad));
            false -> case al_null(al_car(OkR)) of
                true -> ("positive suite failed: " ++ al_str(al_cdr(OkR)));
                false -> case al_null(al_car(BadR)) of
                    true -> al_cdr(BadR);
                    false -> EqFail
                end
            end
        end
    ).

%% Self-test table chunk 1/2 of xan-st-t9a-unions-pid-rest ok-src (source lines).
% local
xan_st_t9a_unions_pid_rest_ok_src_1() ->
    ("(type IntPid (pid i64))\n" ++ "(type (BoxPid m) (pid m))\n" ++ "(struct Worker (w (pid i64)) (id i64))\n" ++ "(data Target (TNone) (TWorker (wp (pid i64))))\n" ++ "(def pid-id ((p (pid i64))) -> IntPid p)\n" ++ "(def pid-opt ((p (? (pid i64)))) -> (? (pid i64)) (if (null p) nil p))\n" ++ "(def pid-union-msg ((p (pid (or i64 str)))) -> (pid (or str i64)) p)\n" ++ "(def pid-list-msg ((p (pid (list i64)))) -> (pid (list i64)) p)\n" ++ "(def (pid-poly m) ((p (pid m))) -> (BoxPid m) p)\n" ++ "(def pid-let-bind ((p (pid i64))) -> (pid i64)\n" ++ "  (let (((q (pid i64)) p))\n" ++ "    (bind ((r (pid i64)) (n i64)) (values q 1) r)))\n" ++ "(def pid-lam () -> (fn ((pid i64)) (pid i64))\n" ++ "  (lambda ((p (pid i64))) -> (pid i64) p))\n" ++ "(def pid-struct ((p (pid i64))) -> i64\n" ++ "  (ensures (= result 7))\n" ++ "  (let ((wk (make-worker p 7))) (worker-id wk)))\n" ++ "(def pid-data ((tgt Target)) -> i64\n" ++ "  (match tgt (TNone 0) ((TWorker p) 1)))\n" ++ "(def pid-narrow ((x (or (pid i64) i64))) -> i64\n" ++ "  (if (pidp x) 1 (if (and (>= x 0) (< x 100)) (+ x 1) 0)))\n" ++ "(def pid-opt-narrow ((x (? (pid i64)))) -> i64\n" ++ "  (if (pidp x) 1 (if (null x) 0 (/ 1 0))))\n" ++ "(type Atom (or i64 str sym))\n" ++ "(type (Either a b) (or a b))\n" ++ "(type (Maybe a) (or a nil))\n" ++ "(type FlatU (or i64 (or str sym)))\n" ++ "(type CollI (or i64 i64))\n" ++ "(type CollInt (or i64 fixnum))\n" ++ "(struct Cell (v (or i64 str)))\n" ++ "(data UBox (UVal (v (or i64 str))))\n" ++ "(def u-from-int ((n i64)) -> (or i64 str) n)\n" ++ "(def u-from-str ((s str)) -> (or i64 str) s)\n" ++ "(def u-reorder ((x (or i64 str))) -> (or str i64) x)\n" ++ "(def u-flat ((x FlatU)) -> Atom x)\n" ++ "(def u-widen ((x (or i64 str))) -> Atom x)\n" ++ "(def u-collapse-i ((x CollI) (y CollInt)) -> i64\n" ++ "  (requires (and (>= x 0) (< x 100) (>= y 0) (< y 100)))\n" ++ "  (ensures (= result (+ x y)))\n" ++ "  (+ x y))\n" ++ "(def u-maybe-opt ((x (Maybe i64))) -> (? i64) x)\n" ++ "(def u-opt-maybe ((x (? i64))) -> (or nil i64) x)\n" ++ "(def u-opt-union ((x (or (? i64) str))) -> (? (or i64 str)) x)\n" ++ "(def u-nil-union ((x (or i64 str nil))) -> (or (? i64) str) x)\n" ++ "(def u-let-bind ((x (or i64 str))) -> (or i64 str)\n" ++ "  (let (((y (or i64 str)) x))\n" ++ "    (bind ((z (or i64 str)) (k i64)) (values y 1) z)))\n" ++ "(def u-lam () -> (fn ((or i64 str)) i64)\n" ++ "  (lambda ((x (or i64 str))) -> i64 (if (stringp x) (len x) 0)))\n" ++ "(def u-struct-data ((x (or i64 str))) -> i64\n" ++ "  (let ((c (make-cell x)) (b (UVal x)))\n" ++ "    (match b ((UVal v) 1))))\n" ++ "(def n-if-num ((x (or i64 str))) -> i64\n" ++ "  (ensures (>= result 0))\n" ++ "  (if (numberp x)\n" ++ "    (if (and (>= x 0) (< x 100)) (+ x 1) 0)\n" ++ "    (len x)))\n" ++ "(def n-if-str ((x (or i64 str))) -> i64\n" ++ "  (ensures (>= result 0))\n" ++ "  (if (stringp x)\n" ++ "    (len x)\n" ++ "    (if (and (>= x 0) (< x 100)) (+ x 1) 0)))\n" ++ "(def n-if-not ((x (or i64 str))) -> i64\n" ++ "  (if (not (numberp x)) (len x) (if (and (>= x 0) (< x 100)) (+ x 1) 0)))\n" ++ "(def n-if-sym ((x (or i64 sym))) -> i64\n" ++ "  (if (symbolp x)\n" ++ "    (if (eq x 'ok) 1 2)\n" ++ "    (if (and (>= x 0) (< x 100)) (+ x 1) 0)))\n" ++ "(def n-cond-tri ((x Atom)) -> i64\n" ++ "  (ensures (>= result 0))\n" ++ "  (cond\n" ++ "    ((numberp x) (if (and (>= x 0) (< x 100)) (+ x 1) 0))\n" ++ "    ((stringp x) (len x))\n" ++ "    ((symbolp x) (if (eq x 'a) 1 2))\n" ++ "    (t (/ 1 0))))\n" ++ "(def n-and-chain ((x Atom)) -> bool\n" ++ "  (and (not (stringp x)) (not (symbolp x)) (> x 0)))\n" ++ "(def n-or-demorgan ((x Atom)) -> bool\n" ++ "  (or (stringp x) (symbolp x) (> x 0)))\n" ++ "(def n-or-not ((x (or i64 str))) -> bool\n" ++ "  (or (not (numberp x)) (> x 0)))\n" ++ "(def n-opt-union-null ((x (or i64 str nil))) -> i64\n" ++ "  (ensures (>= result 0))\n" ++ "  (if (null x)\n" ++ "    0\n" ++ "    (if (numberp x) (if (and (>= x 0) (< x 100)) (+ x 1) 0) (len x))))\n" ++ "(def n-opt-union-direct ((x (or i64 str nil))) -> i64\n" ++ "  (ensures (>= result 0))\n" ++ "  (cond\n" ++ "    ((numberp x) 1)\n" ++ "    ((stringp x) (len x))\n" ++ "    ((null x) 0)\n" ++ "    (t (/ 1 0))))\n" ++ "(def n-pair-int ((x (or (pair i64 str) i64))) -> i64\n" ++ "  (if (pairp x) 1 (if (and (>= x 0) (< x 100)) (+ x 1) 0)))\n" ++ "(def n-list-str ((x (or (list i64) str))) -> i64\n" ++ "  (ensures (>= result 0))\n" ++ "  (if (pairp x) (len x) (if (stringp x) (len x) (len x))))\n" ++ "(def n-vec-int ((x (or (vec i64) i64))) -> i64\n" ++ "  (ensures (>= result 0))\n" ++ "  (if (vecp x) (vec-len x) (if (and (>= x 0) (< x 100)) (+ x 1) 0)))\n" ++ "(def n-i64vec-int ((x (or i64-vec i64))) -> i64\n" ++ "  (ensures (>= result 0))\n" ++ "  (if (i64-vecp x) (i64-vec-len x) (if (and (>= x 0) (< x 100)) (+ x 1) 0)))\n" ++ "(def n-req-narrow ((x (or i64 str))) -> i64\n" ++ "  (requires (and (numberp x) (>= x 0) (< x 100)))\n" ++ "  (ensures (= result (+ x 1)))\n").

%% Self-test table chunk 2/2 of xan-st-t9a-unions-pid-rest ok-src (source lines).
% local
xan_st_t9a_unions_pid_rest_ok_src_2() ->
    ("  (+ x 1))\n" ++ "(def n-either ((x (Either i64 str))) -> i64\n" ++ "  (if (numberp x) (if (and (>= x 0) (< x 100)) (+ x 1) 0) (len x)))\n" ++ "(type IntList (list i64))\n" ++ "(def rest-typed ((tag str) &rest (xs (list i64))) -> i64 !io (print tag) 0)\n" ++ "(def rest-only (&rest (xs (list str))) -> i64 !io 0)\n" ++ "(def rest-alias ((a i64) &rest (xs IntList)) -> i64 !io a)\n" ++ "(def rest-bare-list (&rest (xs list)) -> i64 !io 0)\n" ++ "(def rest-untyped (a &rest xs) !io a)\n" ++ "(def rest-lam-eff () -> i64 !io\n" ++ "  (let ((f (lambda ((a i64) &rest (xs (list str))) -> i64 a))) 0))\n" ++ "(def rest-syn-or (&rest (xs (or (list i64) (list fixnum)))) -> i64 !io 0)\n" ++ "(def (pid-eff-or !e) ((p (pid (or (fn (i64) i64 !e) i64)))) -> (pid (or (fn (i64) i64 !e) i64)) !e p)\n" ++ "(def (list-eff-or !e) ((xs (list (or (fn (i64) i64 !e) i64)))) -> (list (or (fn (i64) i64 !e) i64)) xs)\n" ++ "(module t9am\n" ++ "  (export Msg MsgPid MBox handle-msg log-msgs box-or pid-ref-or)\n" ++ "  (type Msg (or i64 str))\n" ++ "  (type MsgPid (pid Msg))\n" ++ "  (struct (MBox a) (v a))\n" ++ "  (def m-ok () -> bool t)\n" ++ "  (def box-or ((msg (MBox (or Msg str)))) -> (MBox (or Msg str)) msg)\n" ++ "  (def pid-ref-or ((p pid)) -> (pid (or (m-ok) (= 1 1))) p)\n" ++ "  (def handle-msg ((m Msg)) -> i64\n" ++ "    (ensures (>= result 0))\n" ++ "    (if (stringp m) (len m) (if (and (>= m 0) (< m 100)) (+ m 1) 0)))\n" ++ "  (def log-msgs ((p MsgPid) &rest (ms (list Msg))) -> i64 !io 0))\n" ++ "(import t9am :as m9)\n" ++ "(def use-m9 ((m m9/Msg) (p m9/MsgPid)) -> i64\n" ++ "  (ensures (>= result 0))\n" ++ "  (m9/handle-msg m))\n").

%% Assemble the ok-src table of xan-st-t9a-unions-pid-rest from its ordered chunks.
% local
xan_st_t9a_unions_pid_rest_ok_src() ->
    (xan_st_t9a_unions_pid_rest_ok_src_1() ++ xan_st_t9a_unions_pid_rest_ok_src_2()).

%% Self-test table: the bad-srcs binding of xan-st-t9a-unions-pid-rest.
% local
xan_st_t9a_unions_pid_rest_bad_srcs() ->
    [
        "(def bad ((p (pid))) -> i64 0)",
        "(def bad ((p (pid i64 str))) -> i64 0)",
        "(def bad ((p (pid !vec))) -> i64 0)",
        "(def bad ((p (pid (!vec i64)))) -> i64 0)",
        "(type UV (!vec i64)) (def bad ((p (pid UV))) -> i64 0)",
        "(def bad ((p (pid nil))) -> i64 0)",
        "(def bad ((p (pid (values i64 str)))) -> i64 0)",
        "(def bad ((p (pid i64))) -> (pid str) p)",
        "(def bad ((p (pid i64))) -> i64 (send p 1))",
        "(def bad () -> i64 (recv))",
        "(def bad () -> i64 (recv-timeout 10))",
        "(def bad () -> (pid i64) (self))",
        "(def bad () -> (pid i64) (make-pid 1 2))",
        "(def bad ((p (pid i64))) -> i64 (monitor p))",
        "(def bad () -> i64 (spawn (lambda () 0) nil))",
        "(def bad () -> i64 (recv-match (x x)))",
        "(def bad ((x (or))) -> i64 0)",
        "(def bad ((x (or i64))) -> i64 0)",
        "(def bad ((x (or nil))) -> i64 0)",
        "(def bad ((x (or nil nil))) -> i64 0)",
        "(def bad ((x (or i64 !vec))) -> i64 0)",
        "(def bad ((x (or i64 (!vec i64)))) -> i64 0)",
        "(type UV (!vec i64)) (def bad ((x (or i64 UV))) -> i64 0)",
        "(type UV (!vec i64)) (def bad ((x (or UV UV))) -> i64 0)",
        "(type or i64)",
        "(def bad ((x (or i64 any))) -> (or i64 any) x)",
        "(def bad ((x (or i64 any))) -> i64 (if (numberp x) (fx+ x 0) 0))",
        "(def bad ((x (or i64 (values i64 str)))) -> i64 0)",
        "(def bad () -> (or i64 str) (+ 1152921504606846975 1))",
        "(def bad () -> (or i64 str) nil)",
        "(def bad ((x (or i64 str))) -> i64 (+ x 1))",
        "(def bad ((x (or i64 str))) -> i64 (len x))",
        "(def bad ((x (or i64 str))) -> bool (< x 10))",
        "(def bad ((x (or i64 str))) -> i64 x)",
        "(def bad ((x (or i64 str))) -> bool (if x t nil))",
        "(def bad ((x (or i64 str))) -> bool (equal x 1))",
        "(def bad ((x (or i64 str))) -> i64 (if (numberp x) (len x) 0))",
        "(def bad ((x (or i64 str))) -> i64 (if (stringp x) 0 (len x)))",
        "(def bad ((x (or i64 str sym))) -> i64 (if (stringp x) (len x) (+ x 1)))",
        "(def bad ((x (or (vec i64) (pvec i64)))) -> i64 (if (vecp x) (vec-len x) 0))",
        "(def bad ((x (or (list i64) str))) -> i64 (if (pairp x) 0 (len x)))",
        "(def bad ((x (or bool i64))) -> bool (and (not (numberp x)) (equal x t)))",
        "(def bad ((x (or bool i64))) -> i64 (if (numberp x) (fx+ x 0) 0))",
        "(def bad ((v (vec (or i64 str)))) -> i64 (requires (> (len v) 0)) (let ((x (vec-ref v 0))) (if (symbolp x) (/ 1 0) 0)))",
        "(def bad ((x (or i64 str))) -> bool (let ((numberp (lambda ((z (or i64 str))) -> bool t))) (and (numberp x) (> x 0))))",
        "(def bad ((a i64)) -> i64 (let ((x (= a 0))) (if (symbolp x) (/ 1 0) 0)))",
        "(def bad () -> i64 (if (symbolp t) (/ 1 0) 0))",
        "(def bad () -> bool (ensures (not (symbolp result))) t)",
        "(def bad ((a i64)) -> i64 (bind ((x (or bool i64)) (y i64)) (values (= a 0) 1) (if (symbolp x) (/ 1 0) 0)))",
        "(def bad ((x (or i64 str))) -> i64 (let ((r (or (numberp x) (len x)))) (if (symbolp r) (/ 1 0) 0)))",
        "(def bad ((m (map str (or i64 str)))) -> i64 (let ((v (map-get-or m \"k\" (+ 1152921504606846975 1)))) 0))",
        "(def __xa_recv_mbox_raw () -> i64 0)",
        "(def bad ((a i64) &rest (xs (list i64))) -> i64 a)",
        "(def bad (a &rest xs) a)",
        "(def bad () -> i64 (let ((f (lambda ((a i64) &rest (xs (list i64))) -> i64 a))) 0))",
        "(def bad (a &rest) !io a)",
        "(def bad (a &rest xs ys) !io a)",
        "(def bad (&rest &rest) !io 0)",
        "(def bad ((a i64) &rest (a (list i64))) -> i64 !io a)",
        "(def bad (&rest (xs i64)) -> i64 !io 0)",
        "(def bad (&rest (xs (vec i64))) -> i64 !io 0)",
        "(def bad (&rest (xs (? (list i64)))) -> i64 !io 0)",
        "(def bad (&rest (xs (list !vec))) -> i64 !io 0)",
        "(type UV (!vec i64)) (def bad (&rest (xs (list UV))) -> i64 !io 0)",
        "(def bad () -> i64 !io (let ((f (lambda (&rest (xs i64)) -> i64 0))) 0))",
        "(def bad () -> i64 (let ((&rest 1)) 0))",
        "(def bad () -> i64 (let (((&rest i64) 1)) 0))",
        "(def bad () -> i64 (let* ((&rest 1)) 0))",
        "(def bad () -> i64 (par-let (((&rest i64) 1)) 0))",
        "(module mrest (def bad () -> i64 (let ((&rest 1)) 0)))"
    ].

%% Test 18: Wave-T9A (pid M), (or T1 T2 ...) unions + flow-sensitive narrowing, and &rest (xs (list T)) validation.
% !caps: (!io !try)
xan_st_t9a_unions_pid_rest() ->
    OkSrc = xan_st_t9a_unions_pid_rest_ok_src(),
    OkR = xan_verify_source(OkSrc),
    BadSrcs = xan_st_t9a_unions_pid_rest_bad_srcs(),
    BadR = xan_st_all_rejected(BadSrcs, 0),
    EqGood = [
        al_cons("(def f ((x (or i64 (or str sym)))) -> (or i64 str sym) x)", "(def f ((x (or i64 str sym))) -> (or (or i64 str) sym) x)"),
        al_cons("(def f ((x (or i64 nil))) -> (or nil i64) (if (null x) nil x))", "(def f ((x (? i64))) -> (? i64) (if (null x) nil x))"),
        al_cons("(def f ((x (or i64 i64))) -> i64 (requires (and (>= x 0) (< x 100))) (+ x 0))", "(def f ((x i64)) -> i64 (requires (and (>= x 0) (< x 100))) x)"),
        al_cons("(def f ((x (or i64 str))) -> i64 (if (numberp x) (fx+ x 0) (len x)))", "(def f ((x (or i64 str))) -> i64 (if (stringp x) (len x) x))"),
        al_cons("(def f ((x (or i64 fixnum))) -> i64 x)", "(def f ((x i64)) -> i64 x)")
    ],
    EqBad = [
        al_cons("(def f ((x (or i64 str))) -> (or i64 str) x)", "(def f ((x (or i64 sym))) -> (or i64 sym) x)"),
        al_cons("(def f ((x (or i64 str))) -> i64 (if (numberp x) (if (and (>= x 0) (< x 100)) (+ x 0) 0) (len x)))", "(def f ((x (or i64 str))) -> i64 (if (numberp x) (if (and (>= x 0) (< x 100)) (+ x 1) 0) (len x)))"),
        al_cons("(def f ((p (pid i64))) -> (pid i64) p)", "(def f ((p (pid str))) -> (pid str) p)"),
        al_cons("(def f ((xs (list i64))) -> i64 !io 0)", "(def f (&rest (xs (list i64))) -> i64 !io 0)"),
        al_cons("(def f ((a i64)) -> i64 (if (symbolp (= a 0)) 1 0))", "(def f ((a i64)) -> i64 0)")
    ],
    EqFail = xan_st_equiv_suite_fail(
        EqGood,
        EqBad,
        "eq",
        "an invalid T9A equivalence was unexpectedly accepted",
        1
    ),
    Ok = case al_truthy(al_car(OkR)) of
        true ->
            case al_truthy(al_car(BadR)) of true -> (EqFail =:= nil orelse EqFail =:= []); false -> nil end;
        false -> nil
    end,
    xan_st_report(
        "t9a-unions-pid-rest",
        Ok,
        case al_truthy(Ok) of
            true -> ("positive=ok " ++ xan_st_rej_count(BadR, BadSrcs) ++ xan_st_equiv_counts(EqGood, EqBad));
            false -> case al_null(al_car(OkR)) of
                true -> ("positive suite failed: " ++ al_str(al_cdr(OkR)));
                false -> case al_null(al_car(BadR)) of
                    true -> al_cdr(BadR);
                    false -> EqFail
                end
            end
        end
    ).

%% Self-test table: the ok-src binding of xan-st-t9b-eff-data-and-len-vecs.
% local
xan_st_t9b_eff_data_and_len_vecs_ok_src() ->
    ("(type (Handler !e) (fn (i64) i64 !e))\n" ++ "(type Vec4 (i64-vec 4))\n" ++ "(struct (Router !e) (handler (fn (i64) i64 !e)) (tag i64))\n" ++ "(struct (Slot a !e) (h (fn (a) a !e)) (n i64))\n" ++ "(data (Pipe a !e) (PNone) (PStep (f (fn (a) a !e))))\n" ++ "(def (r-tag !e) ((r (Router !e))) -> i64 (ensures (= result (Router-tag r))) (Router-tag r))\n" ++ "(def r-tag-io ((r (Router !io))) -> i64 (Router-tag r))\n" ++ "(def r-tag-pure ((r (Router ()))) -> i64 (Router-tag r))\n" ++ "(def (r-mk !e) ((h (Handler !e))) -> (Router !e) (make-Router h 7))\n" ++ "(def (p-mk !e) () -> (Pipe i64 !e) (PNone))\n" ++ "(def h-io ((h (Handler !io))) -> i64 1)\n" ++ "(def (read-slot-n !e) ((p (Slot i64 !e))) -> i64 (Slot-n p))\n" ++ "(def (pipe-tag !e) ((p (Pipe i64 !e))) -> i64\n" ++ "  (ensures (>= result 0))\n" ++ "  (match p ((PNone) 0) ((PStep f) 1)))\n" ++ "(def len-i64 ((v (i64-vec 4))) -> i64 (ensures (= result 4)) (i64-vec-len v))\n" ++ "(def get-u8 ((v (u8-vec 4))) -> i64\n" ++ "  (ensures (and (>= result 0) (<= result 255)))\n" ++ "  (u8-vec-ref v 3))\n" ++ "(def sum-i32 ((v (i32-vec 2))) -> i64 (+ (i32-vec-ref v 0) (i32-vec-ref v 1)))\n" ++ "(def third ((v (vec i64 3))) -> i64 (vec-ref v 2))\n" ++ "(def uniq-len ((v (!i64-vec 8))) -> i64 (ensures (= result 8)) (i64-vec-len v))\n" ++ "(def uniq-vec ((v (!vec i64 3))) -> i64 (ensures (= result 3)) (vec-len v))\n" ++ "(def zero-len ((v (i64-vec 0))) -> i64 (ensures (= result 0)) (i64-vec-len v))\n" ++ "(def big-ok ((v (u8-vec 1048576))) -> i64 (ensures (= result 1048576)) (u8-vec-len v))\n" ++ "(def alias-len ((v Vec4)) -> i64 (ensures (= result 4)) (i64-vec-len v))\n" ++ "(def eff-len ((v (i64-vec 4))) -> i64 !io (i64-vec-len v))\n" ++ "(def mk4 () -> (i64-vec 4) (i64-vec-make 4 0))\n" ++ "(def chain () -> i64 (ensures (= result 4)) (len-i64 (mk4)))\n" ++ "(module t9bm\n" ++ "  (export Gate Gate-tag gate-sum)\n" ++ "  (struct (Gate !e) (h (fn (i64) i64 !e)) (tag i64))\n" ++ "  (def gate-sum ((v (u8-vec 2))) -> i64\n" ++ "    (ensures (>= result 0))\n" ++ "    (+ (u8-vec-ref v 0) (u8-vec-ref v 1))))\n" ++ "(import t9bm :as g9)\n" ++ "(def use-g9 ((v (u8-vec 2))) -> i64 (ensures (>= result 0)) (g9/gate-sum v))\n" ++ "(def use-gate ((r (g9/Gate !io))) -> i64 (g9/Gate-tag r))\n" ++ "(struct (Two !a !b) (f (fn (i64) i64 !a)) (g (fn (i64) i64 !b)))\n" ++ "(def (two-same !a !b) ((x (Two !a !b))) -> (fn (i64) i64 !a) (Two-f x))\n" ++ "(def two-mk-io ((h (fn (i64) i64 !io))) -> (Router !io) (make-Router h 1))\n" ++ "(def two-pure ((r (Router ()))) -> (fn (i64) i64) (Router-handler r))\n" ++ "(type (WrapEff !e) (fn (i64) i64 (!io !e)))\n" ++ "(type (WrapEff2 !e) (Handler (!io !e)))\n" ++ "(def wrap-eff-pure ((h (WrapEff !pure))) -> (fn (i64) i64 !io) h)\n" ++ "(def wrap-eff-empty ((h (WrapEff ()))) -> (fn (i64) i64 !io) h)\n" ++ "(def wrap-eff-list ((h (WrapEff (!fs !net)))) -> (fn (i64) i64 (!io !fs !net)) h)\n" ++ "(def wrap-eff2-pure ((h (WrapEff2 !pure))) -> (fn (i64) i64 !io) h)\n").

%% Self-test table: the bad-srcs binding of xan-st-t9b-eff-data-and-len-vecs.
% local
xan_st_t9b_eff_data_and_len_vecs_bad_srcs() ->
    [
        "(struct (S !io) (x i64))",
        "(struct (S !dyn) (x i64))",
        "(data (D !io) (Mk (x i64)))",
        "(type (Tz !io) (fn (i64) i64 !io))",
        "(struct (S !vec) (x i64))",
        "(struct (S !i64-vec) (x i64))",
        "(struct (S !pure) (x i64))",
        "(struct (S !e !e) (x i64))",
        "(struct (S !) (x i64))",
        "(struct (S !e2) (h (fn (i64) i64 !e)))",
        "(data (D !e2) (Mk (f (fn (i64) i64 !e))))",
        "(type (Tz !e2) (fn (i64) i64 !e))",
        "(struct (Router !e) (tag i64)) (def bad ((r (Router i64))) -> i64 (Router-tag r))",
        "(struct (Router !e) (tag i64)) (def bad ((r (Router !vec))) -> i64 (Router-tag r))",
        "(struct (Router !e) (tag i64)) (def bad ((r Router)) -> i64 (Router-tag r))",
        "(struct (Router !e) (tag i64)) (def bad ((r (Router !e !io))) -> i64 7)",
        "(struct (Router !e) (tag i64)) (def bad ((r (Router !e))) -> i64 7)",
        "(struct (Router a) (tag a)) (def bad ((r (Router !io))) -> i64 7)",
        "(struct (S !e) (x i64)) (def bad ((s (S i64))) -> i64 (S-x s))",
        "(type (Handler !e) (fn (i64) i64 !e)) (def bad ((h (Handler i64))) -> i64 7)",
        ("(struct (Two !a !b) (f (fn (i64) i64 !a)) (g (fn (i64) i64 !b)))" ++ " (def (p !a !b) ((x (Two !b !a))) -> (fn (i64) i64 !a) (Two-f x))"),
        ("(struct (Router !e) (h (fn (i64) i64 !e)) (tag i64))" ++ " (def (f !e) ((r (Router !io))) -> (fn (i64) i64 !e) (Router-h r))"),
        ("(struct (Router !e) (h (fn (i64) i64 !e)) (tag i64))" ++ " (def bad ((r (Router !io))) -> (fn (i64) i64) (Router-h r))"),
        ("(struct (Router !e) (h (fn (i64) i64 !e)) (tag i64))" ++ " (def bad ((h (fn (i64) i64 !io))) -> (Router ()) (make-Router h 1))"),
        ("(struct (Router !e) (h (fn (i64) i64 !e)))" ++ " (def (c !e) ((s (Router !e)) (x i64)) -> i64 (funcall (Router-h s) x))"),
        ("(struct (Router !e) (tag i64)) (def p ((r (Router ()))) -> i64 (Router-tag r))" ++ " (def q ((r (Router !io))) -> i64 (p r))"),
        "(def bad ((v (i64-vec -1))) -> i64 0)",
        "(def bad ((v (i64-vec 1048577))) -> i64 0)",
        "(def bad ((v (i64-vec x))) -> i64 0)",
        "(def bad ((v (i64-vec))) -> i64 0)",
        "(def bad ((v (i64-vec 4 4))) -> i64 0)",
        "(def bad ((v (vec i64 -3))) -> i64 0)",
        "(def bad ((v (vec i64 4 4))) -> i64 0)",
        "(def bad ((v (!vec i64 -1))) -> i64 0)",
        "(def bad ((v (!i64-vec -1))) -> i64 0)",
        "(def bad ((v (u8-vec \"4\"))) -> i64 0)",
        "(def bad ((v (pvec i64 3))) -> i64 0)",
        "(def bad ((v (map i64 str 2))) -> i64 0)",
        "(struct S (v (i64-vec -2)))",
        "(def bad ((v (list (i64-vec -1)))) -> i64 0)",
        "(type Vec4 (i64-vec 4)) (def bad ((v (Vec4 3))) -> i64 0)",
        "(struct Holder (v (i64-vec 4)) (k i64))",
        "(data Dv (Mk (v (u8-vec 4))))",
        "(def bad () -> i64 (let (((w (u8-vec 4)) (u8-vec-make 1 0))) 7))",
        "(def bad () -> i64 (let ((g (lambda ((v (i64-vec 4))) -> i64 0))) 0))",
        "(def bad () -> i64 (let ((g (lambda ((v i64)) -> (i64-vec 4) (i64-vec-make 4 0)))) 0))",
        "(def bad ((v (list (i64-vec 4)))) -> i64 0)",
        "(def bad ((v (vec (i64-vec 2) 3))) -> i64 0)",
        "(def bad ((p (pair (i64-vec 4) i64))) -> i64 0)",
        "(def bad ((v (? (i64-vec 4)))) -> i64 0)",
        "(def bad ((v (or (i64-vec 4) str))) -> i64 0)",
        "(def bad (&rest (xs (list (i64-vec 4)))) -> i64 !io 0)",
        "(def bad () -> (values (i64-vec 4) i64) (values (i64-vec-make 4 0) 1))",
        "(type Vec4 (i64-vec 4)) (struct Holder (v Vec4))",
        "(def bad ((v (u8-vec 4))) -> i64 (u8-vec-ref v 4))",
        "(def bad ((v (i32-vec 2))) -> i64 (i32-vec-ref v 2))",
        "(def bad ((v (vec i64 3))) -> i64 (vec-ref v 3))",
        "(def bad ((v (u8-vec 4))) -> i64 (ensures (= result 5)) (u8-vec-len v))",
        "(def bad () -> (i64-vec 4) (i64-vec-make 5 0))",
        "(def g3 ((v (u8-vec 4))) -> i64 (u8-vec-ref v 3)) (def bad ((w u8-vec)) -> i64 (g3 w))",
        "(def g3 ((v (u8-vec 4))) -> i64 (u8-vec-ref v 3)) (def bad ((w (u8-vec 3))) -> i64 (g3 w))",
        "(def bad-f64 ((v (f64-vec 8))) -> (f64-vec 4) v)",
        "(def bad-f32 ((v (f32-vec 8))) -> (f32-vec 4) v)",
        "(def bad ((v (f64-vec 4))) -> (f64-vec 4) v)",
        "(def bad ((v (f32-vec 2))) -> (f32-vec 2) v)",
        "(def bad ((v (f64-vec 4))) -> i64 7)",
        "(def bad ((v (!f64-vec 4))) -> i64 7)",
        "(def bad ((v (!f32-vec 4))) -> i64 7)",
        "(def bad ((v f64-vec)) -> (f64-vec 4) v)",
        "(def bad ((v f32-vec)) -> (f32-vec 4) v)",
        "(type Cells (f64-vec 4)) (def bad ((v Cells)) -> i64 7)",
        "(struct Lanes (v (f64-vec 4)))",
        "(def bad ((v (list (f64-vec 4)))) -> i64 0)",
        "(def bad ((v (f32-vec 4))) -> i64 (ensures (= result 4)) (f32-vec-len v))",
        "(def bad ((v (f64-vec 4))) -> f64 (f64-vec-ref v 0))"
    ].

%% Test 19: Wave-T9B effect-parameterized struct/data/type headers and length-indexed vectors, proving bounds
%% obligations discharge from the injected length invariant alone and that every unmodelled form fails closed.
% !caps: (!io !try)
xan_st_t9b_eff_data_and_len_vecs() ->
    OkSrc = xan_st_t9b_eff_data_and_len_vecs_ok_src(),
    OkR = xan_verify_source(OkSrc),
    BadSrcs = xan_st_t9b_eff_data_and_len_vecs_bad_srcs(),
    BadR = xan_st_all_rejected(BadSrcs, 0),
    EqGood = [
        al_cons("(def f ((v (i64-vec 4))) -> i64 (+ (i64-vec-len v) 0))", "(def f ((v (i64-vec 4))) -> i64 4)"),
        al_cons(("(struct (Router !e) (tag i64))" ++ " (def (f !e) ((r (Router !e)) (x i64)) -> i64" ++ " (requires (and (>= x 0) (< x 100))) (+ x 0))"), ("(struct (Router !e) (tag i64))" ++ " (def (f !e) ((r (Router !e)) (x i64)) -> i64" ++ " (requires (and (>= x 0) (< x 100))) x)")),
        al_cons("(def f ((v (vec i64 3))) -> i64 (vec-len v))", "(def f ((v (vec i64 3))) -> i64 3)")
    ],
    EqBad = [
        al_cons("(def f ((v (i64-vec 4))) -> i64 (i64-vec-len v))", "(def f ((v (i64-vec 4))) -> i64 5)"),
        al_cons("(def f ((v (i64-vec 4))) -> i64 (i64-vec-len v))", "(def f ((v (i64-vec 5))) -> i64 (i64-vec-len v))"),
        al_cons("(def f ((v (u8-vec 4))) -> i64 (u8-vec-ref v 3))", "(def f ((v (u8-vec 4))) -> i64 (u8-vec-ref v 2))"),
        al_cons(("(struct (Router !e) (tag i64))" ++ " (def f ((r (Router !io)) (x i64)) -> i64" ++ " (requires (and (>= x 0) (< x 100))) x)"), ("(struct (Router !e) (tag i64))" ++ " (def f ((r (Router ())) (x i64)) -> i64" ++ " (requires (and (>= x 0) (< x 100))) x)"))
    ],
    EqFail = xan_st_equiv_suite_fail(
        EqGood,
        EqBad,
        "eq",
        "an invalid T9B equivalence was unexpectedly accepted",
        1
    ),
    Ok = case al_truthy(al_car(OkR)) of
        true ->
            case al_truthy(al_car(BadR)) of true -> (EqFail =:= nil orelse EqFail =:= []); false -> nil end;
        false -> nil
    end,
    xan_st_report(
        "t9b-eff-data-and-len-vecs",
        Ok,
        case al_truthy(Ok) of
            true -> ("positive=ok " ++ xan_st_rej_count(BadR, BadSrcs) ++ xan_st_equiv_counts(EqGood, EqBad));
            false -> case al_null(al_car(OkR)) of
                true -> ("positive suite failed: " ++ al_str(al_cdr(OkR)));
                false -> case al_null(al_car(BadR)) of
                    true -> al_cdr(BadR);
                    false -> EqFail
                end
            end
        end
    ).

%% Self-test table: the ok-src binding of xan-st-t9c-traits-constrained-generics.
% local
xan_st_t9c_traits_constrained_generics_ok_src(Ord, OrdImpl) ->
    (Ord ++ "(trait (Show b) (shw ((x b)) -> i64 (ensures (>= result 0))))\n" ++ "(trait (Tag c) (tg ((x c)) -> i64))\n" ++ OrdImpl ++ "(impl (Show i64) (def shw ((x i64)) -> i64 (ensures (>= result 1)) 1))\n" ++ "(impl (Show str) (def shw ((x str)) -> i64 2))\n" ++ "(impl (Tag bool) (def tg ((x bool)) -> i64 (if x 1 0)))\n" ++ "(def (max-of (a Ord) (b Show) !e) ((x a) (y a) (tag b)) -> a\n" ++ "  (ensures (and (>= result x) (>= result y)))\n" ++ "  (if (>= (cmp x y) 0) x y))\n" ++ "(def (tagged (b Show)) ((v b)) -> i64 (ensures (>= result 0)) (shw v))\n" ++ "(def (flag (c Tag)) ((v c)) -> i64\n" ++ "  (ensures (>= result 0))\n" ++ "  (let ((r (tg v))) (if (>= r 0) r 0)))\n" ++ "(def max-i64 ((p i64) (q i64)) -> i64\n" ++ "  (ensures (and (>= result p) (>= result q))) (max-of p q 0))\n" ++ "(def max-i64-str ((p i64) (q i64)) -> i64 (ensures (>= result q)) (max-of p q \"k\"))\n" ++ "(def tag-both ((n i64) (s str)) -> i64 (ensures (>= result 0)) (+ (tagged n) (tagged s)))\n" ++ "(def flag-bool ((b bool)) -> i64 (ensures (>= result 0)) (flag b))\n" ++ "(def cmp-direct ((p i64) (q i64)) -> i64\n" ++ "  (ensures (or (not (>= result 0)) (>= p q))) (cmp p q))\n" ++ "(def let-recv ((p i64)) -> i64 (ensures (>= result 1)) (let (((u i64) p)) (shw u)))\n" ++ "(def sum-recv ((p i64)) -> i64 (requires (and (>= p 0) (< p 100)))\n" ++ "  (ensures (>= result 1)) (shw (+ p 1)))\n" ++ "(def nested ((p i64) (q i64)) -> i64 (ensures (>= result 1)) (shw (max-of p q 7)))\n" ++ "(def threaded ((p i64) (q i64)) -> i64 (ensures (>= result 1)) (->> p (max-of q 7) (shw)))\n" ++ "(def (ord-show (a Ord Show)) ((x a) (y a)) -> i64\n" ++ "  (ensures (>= result 1))\n" ++ "  (if (>= (cmp x y) 0) (shw x) (shw y)))\n" ++ "(def use-ord-show ((p i64) (q i64)) -> i64 (ensures (>= result 1)) (ord-show p q))\n" ++ "(def ens-result-trait ((p i64)) -> i64\n" ++ "  (requires (and (>= p 0) (< p 100)))\n" ++ "  (ensures (>= (cmp result p) 0))\n" ++ "  (+ p 1))\n" ++ "(def ref-param-trait ((p i64 (> p 0))) -> i64 (ensures (>= result 1)) (shw p))\n" ++ "(def parlet-rebind-trait ((x i64)) -> i64 (ensures (= result 2)) (par-let ((x \"k\")) (shw x)))\n").

%% Self-test table: the str-src binding of xan-st-t9c-traits-constrained-generics.
% local
xan_st_t9c_traits_constrained_generics_str_src(Ordb, OrdbImpl) ->
    ("(struct Score (tag str) (pts i64))\n" ++ "(struct Seg (tag str) (lo Score))\n" ++ "(data Lvl (Low) (High (n i64)))\n" ++ Ordb ++ OrdbImpl ++ "(impl (Ord Score) (def cmp ((x Score) (y Score)) -> i64\n" ++ "  (cond ((fx< (Score-pts x) (Score-pts y)) -1) ((fx> (Score-pts x) (Score-pts y)) 1) (t 0))))\n" ++ "(impl (Ord Seg) (def cmp ((x Seg) (y Seg)) -> i64 (cmp (Seg-lo x) (Seg-lo y))))\n" ++ "(def- lvl-rank ((l Lvl)) -> i64 (match l ((Low) 0) ((High n) 1)))\n" ++ "(impl (Ord Lvl) (def cmp ((x Lvl) (y Lvl)) -> i64 (cmp (lvl-rank x) (lvl-rank y))))\n" ++ "(def ctor-recv ((s str) (p i64)) -> i64\n" ++ "  (ensures (and (>= result -1) (<= result 1))) (cmp (make-Score s p) (make-Score s p)))\n" ++ "(def (bigger (a Ord)) ((x a) (y a)) -> a (if (>= (cmp x y) 0) x y))\n" ++ "(def top-score ((p Score) (q Score)) -> Score (bigger p q))\n" ++ "(def top-lvl ((p Lvl) (q Lvl)) -> Lvl (bigger p q))\n" ++ "(def (vhead (a Ord)) ((v (vec a 4))) -> i64\n" ++ "  (ensures (and (>= result -1) (<= result 1))) (cmp (vec-ref v 0) (vec-ref v 1)))\n" ++ "(def vhead-score ((v (vec Score 4))) -> i64\n" ++ "  (ensures (and (>= result -1) (<= result 1))) (vhead v))\n").

%% Self-test table chunk 1/3 of xan-st-t9c-traits-constrained-generics bad-srcs (list items).
% local
xan_st_t9c_traits_constrained_generics_bad_srcs_1(Ord, OrdImpl, Ordb, OrdPlain, ShPlain) ->
    [
        ("(struct Bad (tag str) (v f64)) " ++ Ord ++ "(impl (Ord Bad) (def cmp ((x Bad) (y Bad)) -> i64 0))"),
        (Ord ++ "(impl (Ord Nope) (def cmp ((x Nope) (y Nope)) -> i64 0))"),
        ("(struct Box (tag str) (v (list i64))) " ++ Ord ++ "(impl (Ord Box) (def cmp ((x Box) (y Box)) -> i64 0))"),
        ("(struct (G a) (tag str) (v a)) " ++ Ord ++ "(impl (Ord G) (def cmp ((x G) (y G)) -> i64 0))"),
        ("(data Bad (A) (B (v f64))) " ++ Ord ++ "(impl (Ord Bad) (def cmp ((x Bad) (y Bad)) -> i64 0))"),
        ("(struct A (tag str) (v B)) (struct B (tag str) (v f64)) " ++ Ord ++ "(impl (Ord A) (def cmp ((x A) (y A)) -> i64 0))"),
        ("(struct Score (tag str) (pts i64)) " ++ Ordb ++ "(impl (Ord Score) (def cmp ((x Score) (y Score)) -> i64 5))"),
        ("(struct Score (tag str) (pts i64)) " ++ Ordb ++ "(impl (Ord Score) (def cmp ((x Score) (y Score)) -> i64 0))" ++ " (def h ((xs (list Score))) -> i64 (cmp xs xs))"),
        (Ord ++ OrdImpl ++ "(trait (Sh b) (shw ((x b)) -> i64))" ++ " (impl (Sh i64) (def shw ((x i64)) -> i64 1))" ++ " (def (g (b Sh)) ((xs (list b))) -> i64 (cmp (car xs) (car xs)))" ++ " (def top ((v (list i64))) -> i64 (g v))"),
        (Ord ++ OrdImpl ++ "(trait (Sh b) (shw ((x b)) -> i64))" ++ " (impl (Sh i64) (def shw ((x i64)) -> i64 1))" ++ " (def (inner (b Sh)) ((ys (list b))) -> i64 (if (null ys) 0 (shw (car ys))))" ++ " (def (outer (a Ord)) ((xs (list a))) -> i64 (inner xs))" ++ " (def top ((v (list i64))) -> i64 (outer v))"),
        ("(struct A (tag str) (v i64)) (trait (Tag x) (tag ((p x)) -> i64))" ++ " (impl (Tag i64) (def tag ((p i64)) -> i64 1))" ++ " (impl (Tag A) (def tag ((p A)) -> i64 2))" ++ " (def (foo a) ((x a)) -> i64 (ensures (= result 2)) (tag x))" ++ " (def top () -> i64 (ensures (= result 2)) (foo 42))"),
        (OrdPlain ++ ShPlain ++ " (def (id a) ((x a)) -> a x)" ++ " (def (bad (b Sh)) ((x b)) -> i64 (ensures (= result 0)) (cmp (id x) (id x)))" ++ " (def top () -> i64 (bad 5))"),
        (OrdPlain ++ ShPlain ++ " (def (ord-vec (a Ord)) ((v (vec a 2))) -> i64 0)" ++ " (def (bad (b Sh)) ((v (vec b 2))) -> (vec b 2) (ensures (= (ord-vec result) 0)) v)" ++ " (def top ((v (vec i64 2))) -> (vec i64 2) (bad v))"),
        (OrdPlain ++ ShPlain ++ " (def (bad (b Sh)) ((x b)) -> i64 (ensures (= result 0))" ++ "   (bind ((y b) (z b)) (if t (values x x) (values x x)) (cmp y z)))" ++ " (def top () -> i64 (bad 5))"),
        (OrdPlain ++ ShPlain ++ " (def (bad (a Ord) (b Sh)) ((x a) (y b)) -> i64 (ensures (= result 0)) (cmp x y))" ++ " (def top () -> i64 (bad 1 2))"),
        ("(trait (Tag a) (tg ((x a)) -> i64)) (impl (Tag i64) (def tg ((x i64)) -> i64 1))" ++ " (def top () -> i64 (ensures (= result 1)) (let (((y any) 42)) (tg y)))"),
        ("(trait (Tag a) (tg ((x a)) -> i64)) (impl (Tag i64) (def tg ((x i64)) -> i64 1))" ++ " (impl (Tag str) (def tg ((x str)) -> i64 2))" ++ " (def (g (a Tag)) ((x (vec a 2)) (y (vec a 2))) -> i64 (tg (vec-ref y 0)))" ++ " (def top ((x (vec i64 2)) (y (vec str 2))) -> i64 (ensures (= result 1)) (g x y))"),
        ("(struct S1 (tag str) (v i64)) (struct S2 (tag str) (v i64))" ++ " (struct S3 (tag str) (v i64)) (struct S4 (tag str) (v i64))" ++ " (trait (Tag a) (tg ((x a)) -> i64))" ++ " (impl (Tag i64) (def tg ((x i64)) -> i64 1))" ++ " (impl (Tag S1) (def tg ((x S1)) -> i64 1)) (impl (Tag S2) (def tg ((x S2)) -> i64 1))" ++ " (impl (Tag S3) (def tg ((x S3)) -> i64 1)) (impl (Tag S4) (def tg ((x S4)) -> i64 1))" ++ " (def (big (p Tag) (q Tag) (r Tag)) ((a p) (b q) (c r)) -> i64 (tg a))"),
        ("(trait (Ord a) (cmp ((x a) (y a)) -> i64" ++ " (requires (and (>= x 0) (< x 100))) (ensures (>= result 0))))" ++ " (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (if (fx< x y) 0 1)))" ++ " (def h ((v (vec i64 4))) -> i64 (ensures (>= result 0)) (cmp (vec-ref v 0) 1))"),
        (Ord ++ "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0))"),
        (Ord ++ "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64" ++ " (cond ((< x y) 1) ((> x y) -1) (t 0))))"),
        (Ord ++ OrdImpl ++ "(impl (Ord bool) (def cmp ((x bool) (y bool)) -> i64 0))"),
        "(trait Ord (cmp ((x a) (y a)) -> i64))",
        "(trait (Ord a b) (cmp ((x a) (y a)) -> i64))",
        "(trait (Ord a))",
        "(trait (i64 a) (cmp ((x a) (y a)) -> i64))",
        "(trait (Ord i64) (cmp ((x i64) (y i64)) -> i64))",
        "(trait (Ord !e) (cmp ((x !e) (y !e)) -> i64))",
        "(trait (Ord a) (cmp ((x a) (y a)) i64))",
        "(trait (Ord a) (cmp ((x a) (y f64)) -> i64))",
        "(trait (Ord a) (cmp ((x a) (y a)) -> f64))",
        "(trait (Ord a) (cmp ((x i64) (y a)) -> i64))",
        "(trait (Ord a) (cmp () -> i64))",
        "(trait (Ord a) (cmp ((x a) (x a)) -> i64))",
        "(trait (Ord a) (cmp ((x a) (y a)) -> i64 0))",
        "(trait (Ord a) (cmp ((x a) (y a)) -> i64 !io))",
        "(trait (Ord a) (cmp ((x a) (y a)) -> i64) (cmp ((x a)) -> i64))",
        "(trait (P a) (len ((x a)) -> i64)) (impl (P str) (def len ((x str)) -> i64 0))",
        "(trait (P a) (+ ((x a) (y a)) -> i64)) (impl (P i64) (def + ((x i64) (y i64)) -> i64 0))",
        "(trait (P a) (>= ((x a) (y a)) -> bool)) (impl (P i64) (def >= ((x i64) (y i64)) -> bool t))",
        "(trait (P a) (if ((x a)) -> i64)) (impl (P i64) (def if ((x i64)) -> i64 0))",
        "(trait (P a) (and ((x a)) -> i64)) (impl (P i64) (def and ((x i64)) -> i64 0))",
        "(trait (P a) (ensures ((x a)) -> i64)) (impl (P i64) (def ensures ((x i64)) -> i64 0))",
        "(trait (P a) (decreases ((x a)) -> i64)) (impl (P i64) (def decreases ((x i64)) -> i64 0))",
        "(trait (P a) (case ((x a)) -> i64)) (impl (P i64) (def case ((x i64)) -> i64 0))",
        "(trait (P a) (result ((x a)) -> i64)) (impl (P i64) (def result ((x i64)) -> i64 0))"
    ].

%% Self-test table chunk 2/3 of xan-st-t9c-traits-constrained-generics bad-srcs (list items).
% local
xan_st_t9c_traits_constrained_generics_bad_srcs_2(Ord, OrdImpl, Ordb, OrdPlain, ShPlain) ->
    [
        ("(trait (P a) (quasiquote ((x a)) -> i64))" ++ " (impl (P i64) (def quasiquote ((x i64)) -> i64 0))" ++ " (def h ((n i64)) -> i64 (ensures (= result 0)) `5)"),
        "(trait (P a) (assert ((x a)) -> i64)) (impl (P i64) (def assert ((x i64)) -> i64 0))",
        "(trait (P a) (when ((x a)) -> i64)) (impl (P i64) (def when ((x i64)) -> i64 0))",
        "(trait (P a) (unless ((x a)) -> i64)) (impl (P i64) (def unless ((x i64)) -> i64 0))",
        "(trait (P a) (defmacro ((x a)) -> i64)) (impl (P i64) (def defmacro ((x i64)) -> i64 0))",
        "(trait (P a) (unquote ((x a)) -> i64)) (impl (P i64) (def unquote ((x i64)) -> i64 0))",
        "(trait (P a) (setq ((x a)) -> i64)) (impl (P i64) (def setq ((x i64)) -> i64 0))",
        ("(extern-c c-strlen \"strlen\" ((p i64)) -> i64)" ++ " (trait (P a) (c-strlen ((x a)) -> i64))" ++ " (impl (P i64) (def c-strlen ((x i64)) -> i64 0))" ++ " (def h ((n i64)) -> i64 (ensures (= result 0)) (c-strlen n))"),
        ("(module a (export f) (def f ((x i64)) -> i64 (requires (> x 0)) (ensures (> result 0)) x))" ++ " (import a) (trait (Q b) (f ((x b)) -> i64)) (impl (Q i64) (def f ((x i64)) -> i64 0))" ++ " (def g ((n i64)) -> i64 (ensures (= result 0)) (f -5))"),
        ("(type Alias9 i64) (trait (Q b) (Alias9 ((x b)) -> i64))" ++ " (impl (Q i64) (def Alias9 ((x i64)) -> i64 0))"),
        ("(struct P ((v i64))) (trait (Q a) (make-P ((x a)) -> i64))" ++ " (impl (Q i64) (def make-P ((x i64)) -> i64 0))" ++ " (def f ((n i64)) -> i64 (ensures (= result 0)) (make-P n))"),
        ("(data Opt (Some (v i64)) None) (trait (Q a) (none-p ((x a)) -> bool))" ++ " (impl (Q i64) (def none-p ((x i64)) -> bool t))" ++ " (def f ((n i64)) -> bool (ensures result) (none-p n))"),
        ("(data shape (circ r)) (trait (P zz) (ff ((x zz)) -> i64))" ++ " (impl (P i64) (def ff ((x i64)) -> i64 0)) (def h ((n i64)) -> i64 (ff n))"),
        ("(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (trait (Shw b) (shw ((x b)) -> i64))" ++ " (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0))" ++ " (impl (Shw str) (def shw ((x str)) -> i64 0))" ++ " (def (gen (a Ord) (b Shw)) ((p a) (q b)) -> i64 (let ((q p) (r q)) (cmp r r)))" ++ " (def top ((n i64) (s str)) -> i64 (gen n s))"),
        ("(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (impl (Ord str) (def cmp ((x str) (y str)) -> i64 0))" ++ " (def (len (a Ord)) ((x a)) -> i64 (ensures (= result 0)) 0)" ++ " (def f ((s str)) -> i64 (ensures (= result 0)) (len s))"),
        ("(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0))" ++ " (def (not (a Ord)) ((x a)) -> i64 0) (def f ((p i64)) -> i64 (not p))"),
        ("(trait (Ord a) (cmp ((x a) (y a)) -> i64))" ++ " (trait (Cmp2 b) (cmp ((x b) (y b)) -> i64))"),
        (Ord ++ Ord),
        "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0))",
        (Ord ++ "(impl (Ord f64) (def cmp ((x f64) (y f64)) -> i64 0))"),
        (Ord ++ "(impl (Ord (vec i64)) (def cmp ((x i64) (y i64)) -> i64 0))"),
        (Ord ++ "(impl Ord (def cmp ((x i64) (y i64)) -> i64 0))"),
        (Ord ++ "(impl (Ord i64))"),
        (Ord ++ OrdImpl ++ OrdImpl),
        (Ord ++ "(impl (Ord i64) (def cmp ((x i64)) -> i64 0))"),
        (Ord ++ "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> bool t))"),
        (Ord ++ "(impl (Ord i64) (def cmp ((p i64) (q i64)) -> i64 0))"),
        (Ord ++ "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 !io 0))"),
        (Ord ++ "(impl (Ord i64) (def- cmp ((x i64) (y i64)) -> i64 0))"),
        (Ord ++ "(impl (Ord i64) (struct S (v i64)))"),
        (Ord ++ "(impl (Ord i64) (def zzz ((x i64)) -> i64 0))"),
        ("(trait (Ord a) (cmp ((x a) (y a)) -> i64) (eqv ((x a) (y a)) -> bool))" ++ " (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0))"),
        (Ord ++ "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (cond ((< x y) -1) ((> x y) 1) (t 0)))" ++ " (def cmp ((x i64) (y i64)) -> i64 0))"),
        (Ord ++ "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (cmp x y)))"),
        (Ord ++ OrdImpl ++ "(def (f (a Ord) b) ((x a) (y b)) -> i64 (cmp x x))"),
        (Ord ++ OrdImpl ++ "(def (f (a Ord) (a Ord)) ((x a) (y a)) -> i64 (cmp x y))"),
        (Ord ++ OrdImpl ++ "(def (f (a Nope)) ((x a)) -> i64 (cmp x x))"),
        (Ord ++ OrdImpl ++ "(def (f (a Ord) (b Ord)) ((x a) &rest (ys (list b))) -> i64 (cmp x x))"),
        (Ord ++ OrdImpl ++ "(def (f (i64 Ord)) ((x i64)) -> i64 (cmp x x))"),
        (Ord ++ "(def (f (a Ord)) ((x a)) -> i64 (cmp x x))"),
        ("(trait (Show b) (shw ((x b)) -> i64 (ensures (>= result 0))))" ++ " (impl (Show i64) (def shw ((x i64)) -> i64 1))" ++ " (impl (Show str) (def shw ((x str)) -> i64 0))" ++ " (def (g (b Show)) ((v b)) -> i64 (ensures (>= result 1)) (shw v))"),
        (Ord ++ OrdImpl ++ " (def (mx (a Ord)) ((x a) (y a)) -> a (ensures (> result x)) (if (>= (cmp x y) 0) x y))"),
        (Ord ++ OrdImpl ++ "(def h ((v (vec i64))) -> i64 (cmp (vec-ref v 0) 1))"),
        (Ord ++ OrdImpl ++ "(def h ((x i64)) -> i64 (cmp x))"),
        (Ord ++ OrdImpl ++ "(def h ((x i64)) -> i64 (cmp x x x))"),
        (Ord ++ OrdImpl ++ "(def h ((x i64)) -> i64 (funcall cmp x x))"),
        (Ord ++ OrdImpl ++ "(def h ((s str)) -> i64 (cmp s s))"),
        (Ord ++ OrdImpl ++ "(def h ((x bool)) -> i64 (cmp x x))"),
        (Ord ++ OrdImpl ++ "(trait (Show b) (shw ((x b)) -> i64))" ++ " (impl (Show i64) (def shw ((x i64)) -> i64 1))" ++ " (def (g (a Show)) ((x a)) -> i64 (cmp x x))"),
        (Ord ++ OrdImpl ++ "(def (mx (a Ord)) ((x a) (y a)) -> a (if (>= (cmp x y) 0) x y))" ++ " (def h ((x i64)) -> i64 (mx x))"),
        (Ord ++ OrdImpl ++ "(def (mx (a Ord)) ((x a) (y a)) -> a (if (>= (cmp x y) 0) x y))" ++ " (def h ((x i64) (s str)) -> i64 (mx x s))"),
        (Ord ++ OrdImpl ++ "(def (mx (a Ord)) ((x a) (y a)) -> a (if (>= (cmp x y) 0) x y))" ++ " (def h ((x i64)) -> i64 (funcall mx x x))"),
        (Ord ++ OrdImpl ++ "(def h ((x i64)) -> i64 (let ((cmp 1)) (+ cmp 1)))"),
        (Ord ++ OrdImpl ++ "(def h ((cmp i64)) -> i64 (+ cmp 1))"),
        (Ord ++ OrdImpl ++ "(def (mx (a Ord)) ((x a) (y a)) -> a (if (>= (cmp x y) 0) x y))" ++ " (def h ((x i64)) -> i64 (let ((mx 1)) (+ mx 1)))"),
        (Ord ++ OrdImpl ++ "(def cmp ((x i64)) -> i64 0)"),
        ("(struct P (v i64)) " ++ OrdImpl ++ "(trait (Q a) (P-v ((x a)) -> i64)) (impl (Q i64) (def P-v ((x i64)) -> i64 0))"),
        ("(struct P (v i64)) (trait (Q a) (make-P ((x a)) -> i64))" ++ " (impl (Q i64) (def make-P ((x i64)) -> i64 0))"),
        ("(data D (A) (B (n i64))) (trait (Q a) (B ((x a)) -> i64))" ++ " (impl (Q i64) (def B ((x i64)) -> i64 0))"),
        ("(data D (A) (B (n i64))) (trait (Q a) (cmp ((x a)) -> i64))" ++ " (impl (Q i64) (def cmp ((x i64)) -> i64 0))" ++ " (def (d-p (a Q)) ((x a)) -> i64 0)")
    ].

%% Self-test table chunk 3/3 of xan-st-t9c-traits-constrained-generics bad-srcs (list items).
% local
xan_st_t9c_traits_constrained_generics_bad_srcs_3(Ord, OrdImpl, Ordb, OrdPlain, ShPlain) ->
    [
        ("(trait (Sh a) (shw ((x a)) -> i64)) (impl (Sh i64) (def shw ((x i64)) -> i64 1))" ++ " (def f () -> i64 (ensures (= result 2)) (case 'shw (shw 1) (else 2)))"),
        ("(trait (Sh a) (shw ((x a)) -> i64)) (impl (Sh i64) (def shw ((x i64)) -> i64 1))" ++ " (def f ((s sym)) -> i64 (ensures (= result 2)) (case s (shw 1) (else 2)))"),
        ("(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (trait (Sh b) (shw ((x b)) -> i64))" ++ " (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0))" ++ " (impl (Sh i64) (def shw ((x i64)) -> i64 1))" ++ " (def (g (b Sh)) ((v b)) -> i64 (let ((u v)) (cmp u u)))" ++ " (def top ((n i64)) -> i64 (g n))"),
        ("(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (trait (Sh b) (shw ((x b)) -> i64))" ++ " (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0))" ++ " (impl (Sh i64) (def shw ((x i64)) -> i64 1))" ++ " (def (g (a Ord) (b Sh)) ((u a) (v b)) -> i64 (ensures (= result 0)) (par-let ((u v)) (cmp u u)))"),
        ("(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (trait (Sh b) (shw ((x b)) -> i64))" ++ " (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0))" ++ " (impl (Sh i64) (def shw ((x i64)) -> i64 1))" ++ " (def (g (a Ord) (b Sh)) ((u a) (v b)) -> i64 (ensures (= result 0)) (bind (u) (values v) (cmp u u)))"),
        ("(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (trait (Sh b) (shw ((x b)) -> i64))" ++ " (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0))" ++ " (impl (Sh i64) (def shw ((x i64)) -> i64 1))" ++ " (def (g (b Sh)) ((v b)) -> i64 (ensures (= result 0)) (cmp (if t v v) v))"),
        ("(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (trait (Sh b) (shw ((x b)) -> i64))" ++ " (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0))" ++ " (impl (Sh i64) (def shw ((x i64)) -> i64 1))" ++ " (def (g (b Sh)) ((v b)) -> i64 (ensures (= result 0)) (let ((u (if t v v))) (cmp u u)))"),
        ("(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (trait (Sh b) (shw ((x b)) -> i64))" ++ " (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0))" ++ " (impl (Sh i64) (def shw ((x i64)) -> i64 1))" ++ " (def (f (a Ord)) ((x a)) -> i64 (cmp x x))" ++ " (def (g (b Sh)) ((v b)) -> i64 (ensures (= result 0)) (f v))"),
        (Ord ++ OrdImpl ++ "(def (f (a Ord Ord)) ((x a)) -> i64 (cmp x x))"),
        (Ord ++ OrdImpl ++ "(trait (OnlyStr b) (os ((x b)) -> i64))" ++ " (impl (OnlyStr str) (def os ((x str)) -> i64 0))" ++ " (def (f (a Ord OnlyStr)) ((x a)) -> i64 (cmp x x))"),
        (Ord ++ OrdImpl ++ "(def __xat_impl_ord_i64_cmp ((x i64) (y i64)) -> i64 0)"),
        (Ord ++ OrdImpl ++ "(def h ((__xat_x i64)) -> i64 __xat_x)"),
        (Ord ++ OrdImpl ++ "(def (mx (a Ord)) ((x a) (y a)) -> a (if (>= (cmp x y) 0) x y))" ++ " (def h ((x i64)) -> i64 (mx__xat_i64 x x))"),
        ("(module m (export f) " ++ Ord ++ OrdImpl ++ " (def f ((x i64)) -> i64 (cmp x x)))" ++ " (module n (export g) (def g ((x i64)) -> i64 (cmp x x)))"),
        ("(module m (export f)" ++ " (trait (Ord a) (cmp ((x a) (y a)) -> i64) (eqp ((x a) (y a)) -> bool))" ++ " (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0))" ++ " (def f ((x i64)) -> i64 (cmp x x)))")
    ].

%% Assemble the bad-srcs table of xan-st-t9c-traits-constrained-generics from its ordered chunks.
% local
xan_st_t9c_traits_constrained_generics_bad_srcs(Ord, OrdImpl, Ordb, OrdPlain, ShPlain) ->
    (xan_st_t9c_traits_constrained_generics_bad_srcs_1(Ord, OrdImpl, Ordb, OrdPlain, ShPlain) ++ (xan_st_t9c_traits_constrained_generics_bad_srcs_2(Ord, OrdImpl, Ordb, OrdPlain, ShPlain) ++ xan_st_t9c_traits_constrained_generics_bad_srcs_3(Ord, OrdImpl, Ordb, OrdPlain, ShPlain))).

%% Self-test table: the eq-good binding of xan-st-t9c-traits-constrained-generics.
% local
xan_st_t9c_traits_constrained_generics_eq_good(Tag) ->
    [
        al_cons((Tag ++ "(def h ((p i64)) -> i64 (+ (tg p) 0))"), (Tag ++ "(def h ((p i64)) -> i64 (tg p))")),
        al_cons(("(trait (Tag c) (tg ((x c)) -> i64))" ++ " (impl (Tag i64) (def tg ((x i64)) -> i64 (+ 7 0)))" ++ " (def h ((p i64)) -> i64 (tg p))"), (Tag ++ "(def h ((p i64)) -> i64 (tg p))")),
        al_cons((Tag ++ "(def (gg (c Tag)) ((x c)) -> i64 (+ (tg x) 0))" ++ " (def h ((p i64)) -> i64 (gg p))"), (Tag ++ "(def (gg (c Tag)) ((x c)) -> i64 (tg x))" ++ " (def h ((p i64)) -> i64 (gg p))"))
    ].

%% Self-test table: the eq-bad binding of xan-st-t9c-traits-constrained-generics.
% local
xan_st_t9c_traits_constrained_generics_eq_bad(Tag) ->
    [
        al_cons((Tag ++ "(def h ((p i64)) -> i64 (tg p))"), ("(trait (Tag c) (tg ((x c)) -> i64))" ++ " (impl (Tag i64) (def tg ((x i64)) -> i64 8))" ++ " (def h ((p i64)) -> i64 (tg p))")),
        al_cons((Tag ++ "(def (gg (c Tag)) ((x c)) -> i64 (tg x))" ++ " (def h ((p i64)) -> i64 (gg p))"), (Tag ++ "(def (gg (c Tag)) ((x c)) -> i64 (+ (tg x) 1))" ++ " (def h ((p i64)) -> i64 (gg p))")),
        al_cons((Tag ++ "(def h ((p i64)) -> i64 (tg p))"), ("(trait (Tag c) (tg ((x c)) -> i64 (ensures (>= result 7))))" ++ " (impl (Tag i64) (def tg ((x i64)) -> i64 7))" ++ " (def h ((p i64)) -> i64 (tg p))")),
        al_cons((Tag ++ "(def h ((p i64)) -> i64 (tg p))"), ("(trait (Tag c) (tg ((x c)) -> i64))" ++ " (impl (Tag i64) (def tg ((x i64)) -> i64 7))" ++ " (impl (Tag str) (def tg ((x str)) -> i64 7))" ++ " (def h ((p i64)) -> i64 (tg p))"))
    ].

%% Self-test table: the launder-srcs binding of xan-st-t9c-traits-constrained-generics.
% local
xan_st_t9c_traits_constrained_generics_launder_srcs(Sink, LstTop) ->
    [
        (Sink ++ " (def (bad (b Sh)) ((x b)) -> i64 (ensures (= result 0))" ++ " (let (((u b) (bind ((y b)) (if t (values x) (values x)) y))) (cmp u u))) (def top () -> i64 (bad 5))"),
        (Sink ++ " (def (bad (b Sh)) ((v (list b))) -> i64" ++ " (fl (bind ((y (list b))) (if t (values v) (values v)) y) 5))" ++ LstTop),
        (Sink ++ " (def (bad (b Sh)) ((x b)) -> i64 (fl (list x) 5)) (def top () -> i64 (bad 5))"),
        (Sink ++ " (def (bad (b Sh)) ((x b)) -> i64 (fv (vec x x) 5)) (def top () -> i64 (bad 5))"),
        (Sink ++ " (def (bad (b Sh)) ((x b)) -> i64 (let ((l (list x))) (fl l 5))) (def top () -> i64 (bad 5))"),
        (Sink ++ " (def (bad (b Sh)) ((x b)) -> i64 (fp (pvec x) 5)) (def top () -> i64 (bad 5))"),
        (Sink ++ " (def (bad (b Sh)) ((x b)) -> i64 (fv (vec-make 2 x) 5)) (def top () -> i64 (bad 5))"),
        (Sink ++ " (def (bad (b Sh)) ((x b) (v (vec b))) -> i64 (fv (vec-set v 0 x) 5))" ++ " (def top ((w (vec i64))) -> i64 (bad 5 w))"),
        (Sink ++ " (def (bad (b Sh)) ((v (list b))) -> i64 (fl (append v v) 5))" ++ LstTop),
        (Sink ++ " (def (bad (b Sh)) ((v (list b))) -> i64 (fl (reverse v) 5))" ++ LstTop),
        (Sink ++ " (def (bad (b Sh)) ((x b) (pv (pvec b))) -> i64 (fp (pvec-push pv x) 5))" ++ " (def top ((w (pvec i64))) -> i64 (bad 5 w))"),
        (Sink ++ " (def (bad (b Sh)) ((x b) (pv (pvec b))) -> i64 (fp (pvec-set pv 0 x) 5))" ++ " (def top ((w (pvec i64))) -> i64 (bad 5 w))"),
        (Sink ++ " (def (bad (b Sh)) ((v (list b))) -> i64 (fl (if t v) 5))" ++ LstTop),
        (Sink ++ " (def (bad (b Sh)) ((v (list b))) -> i64 (fl (and t v) 5))" ++ LstTop),
        (Sink ++ " (def (bad (b Sh)) ((v (list b))) -> i64 (match v (z (fl z 5))))" ++ LstTop),
        (Sink ++ " (def (bad (b Sh)) ((x b)) -> i64 (cmp (fx+ x 1) 0)) (def top () -> i64 (bad 5))"),
        (Sink ++ " (def (bad (b Sh)) ((x b)) -> i64 (cmp (string-length x) 0)) (def top () -> i64 (bad 5))"),
        (Sink ++ " (def (bad (b Sh)) ((x b)) -> i64 (cmp (char-code x) 0)) (def top () -> i64 (bad 5))"),
        (Sink ++ " (def len ((x any)) -> any x) (def (bad (b Sh)) ((x b)) -> i64 (cmp (len x) 0))" ++ " (def top () -> i64 (bad 5))"),
        (Sink ++ " (def (bad (b Sh)) ((x b)) -> i64 (let ((len (lambda (q) x))) (cmp (len 1) 0)))" ++ " (def top () -> i64 (bad 5))")
    ].

%% Test 20: Wave-T9C traits, impls, and constrained generics. Every trait contract must prove at every impl,
%% every constrained generic must prove at every monomorphic instance, concrete callers must inherit those
%% contracts through the lowered names, and every unresolved, duplicated, impure, shadowed, or unmodelled trait
%% construct must fail closed instead of passing vacuously.
% !caps: (!io !try)
xan_st_t9c_traits_constrained_generics() ->
    Ord = ("(trait (Ord a)\n" ++ "  (cmp ((x a) (y a)) -> i64\n" ++ "    (ensures (and (or (not (>= result 0)) (>= x y))\n" ++ "                  (or (not (< result 0)) (< x y))))))\n"),
    OrdImpl = ("(impl (Ord i64)\n" ++ "  (def cmp ((x i64) (y i64)) -> i64 (cond ((< x y) -1) ((> x y) 1) (t 0))))\n"),
    Tag = ("(trait (Tag c) (tg ((x c)) -> i64))" ++ " (impl (Tag i64) (def tg ((x i64)) -> i64 7)) "),
    Ordb = ("(trait (Ord a)\n" ++ "  (cmp ((x a) (y a)) -> i64 (ensures (and (>= result -1) (<= result 1)))))\n"),
    OrdbImpl = ("(impl (Ord i64)\n" ++ "  (def cmp ((x i64) (y i64)) -> i64" ++ " (cond ((fx< x y) -1) ((fx> x y) 1) (t 0))))\n"),
    OrdPlain = ("(trait (Ord a) (cmp ((x a) (y a)) -> i64))" ++ " (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0))"),
    ShPlain = (" (trait (Sh b) (shw ((x b)) -> i64))" ++ " (impl (Sh i64) (def shw ((x i64)) -> i64 1))"),
    OkSrc = xan_st_t9c_traits_constrained_generics_ok_src(Ord, OrdImpl),
    OkR = xan_verify_source(OkSrc),
    StrSrc = xan_st_t9c_traits_constrained_generics_str_src(Ordb, OrdbImpl),
    StrR = xan_verify_source(StrSrc),
    BadSrcs = xan_st_t9c_traits_constrained_generics_bad_srcs(Ord, OrdImpl, Ordb, OrdPlain, ShPlain),
    BadR = xan_st_all_rejected(BadSrcs, 0),
    EqGood = xan_st_t9c_traits_constrained_generics_eq_good(Tag),
    EqBad = xan_st_t9c_traits_constrained_generics_eq_bad(Tag),
    EqFail = xan_st_equiv_suite_fail(
        EqGood,
        EqBad,
        "eq",
        "an invalid T9C equivalence was unexpectedly accepted",
        1
    ),
    Sink = (OrdPlain ++ ShPlain ++ " (def (fl (a Ord)) ((xs (list a)) (n a)) -> i64 (cmp n n))" ++ " (def (fv (a Ord)) ((xs (vec a)) (n a)) -> i64 (cmp n n))" ++ " (def (fp (a Ord)) ((xs (pvec a)) (n a)) -> i64 (cmp n n))"),
    LstTop = " (def top ((w (list i64))) -> i64 (bad w))",
    Ordb2 = (OrdPlain ++ " (impl (Ord bool) (def cmp ((x bool) (y bool)) -> i64 (if x 1 0)))" ++ ShPlain),
    LaunderSrcs = xan_append_fast(
        xan_st_t9c_traits_constrained_generics_launder_srcs(Sink, LstTop),
        xan_st_t9c_r55_launder_srcs(Sink)
    ),
    LaunderR = xan_st_all_rejected_with(LaunderSrcs, "Unconstrained", 0),
    LaunderOkSrcs = xan_append_fast(
        [
            (Sink ++ " (def (good (b Ord)) ((x b)) -> i64 (fl (list x) x)) (def top () -> i64 (good 5))"),
            (Sink ++ " (def (good (b Ord Sh)) ((x b) (v (list b))) -> i64 (+ (fl (cons x v) x) (shw x)))" ++ " (def top ((w (list i64))) -> i64 (good 5 w))"),
            (Sink ++ " (def (good (b Ord)) ((x b)) -> i64" ++ " (let (((u b) (bind ((y b)) (if t (values x) (values x)) y))) (cmp u u))) (def top () -> i64 (good 5))"),
            (Ordb2 ++ " (def (good (b Sh)) ((xs (list b))) -> i64 (cmp (len xs) 0))" ++ " (def top ((w (list i64))) -> i64 (good w))"),
            (Ordb2 ++ " (def (good (b Sh)) ((x b) (y b)) -> i64 (+ (cmp (equal x y) t) (cmp (eq x y) t)))" ++ " (def top () -> i64 (good 1 2))"),
            (Ordb2 ++ " (def (good (b Sh)) ((xs (list b))) -> i64 (cmp (null xs) nil))" ++ " (def top ((w (list i64))) -> i64 (good w))")
        ],
        xan_st_t9c_r55_ok_srcs(Sink)
    ),
    LaunderOkR = xan_st_all_rejected_not(LaunderOkSrcs, 0),
    BombR = xan_st_all_rejected_with(xan_st_t9c_r63_bomb_srcs(Sink), "size limit exceeded", 0),
    CsBombR = xan_st_all_rejected_with(xan_st_t9c_r65_callsub_bomb_srcs(Sink), "type size budget", 0),
    Ok = case al_truthy(al_car(OkR)) of
        true ->
            case al_truthy(al_car(StrR)) of
                true ->
                    case al_truthy(al_car(BadR)) of
                        true ->
                            case (EqFail =:= nil orelse EqFail =:= []) of
                                true ->
                                    case al_truthy(al_car(LaunderR)) of
                                        true ->
                                            case al_truthy(al_car(LaunderOkR)) of
                                                true ->
                                                    case al_truthy(al_car(BombR)) of true -> al_car(CsBombR); false -> nil end;
                                                false -> nil
                                            end;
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
    xan_st_report(
        "t9c-traits-constrained-generics",
        Ok,
        case al_truthy(Ok) of
            true -> ("positive=ok defuns=" ++ al_str(al_at(al_cdr(OkR), 0)) ++ " kernel_certs=" ++ al_str(al_at(al_cdr(OkR), 4)) ++ " struct_adt_container_positive=ok defuns=" ++ al_str(al_at(al_cdr(StrR), 0)) ++ " kernel_certs=" ++ al_str(al_at(al_cdr(StrR), 4)) ++ " " ++ xan_st_rej_count(BadR, BadSrcs) ++ xan_st_equiv_counts(EqGood, EqBad) ++ " launder_rejected=" ++ al_str(al_cdr(LaunderR)) ++ "/" ++ al_str(xan_proper_list_len(LaunderSrcs)) ++ " launder_controls_ok=" ++ al_str(al_cdr(LaunderOkR)) ++ "/" ++ al_str(xan_proper_list_len(LaunderOkSrcs)));
            false -> case al_null(al_car(OkR)) of
                true -> ("positive suite failed: " ++ al_str(al_cdr(OkR)));
                false -> case al_null(al_car(StrR)) of
                    true -> ("struct/ADT/container suite failed: " ++ al_str(al_cdr(StrR)));
                    false -> case al_null(al_car(BadR)) of
                        true -> al_cdr(BadR);
                        false -> case al_null(al_car(LaunderR)) of
                            true -> al_cdr(LaunderR);
                            false -> case al_null(al_car(LaunderOkR)) of
                                true -> al_cdr(LaunderOkR);
                                false -> case al_null(al_car(BombR)) of
                                    true -> al_cdr(BombR);
                                    false -> case al_null(al_car(CsBombR)) of
                                        true -> al_cdr(CsBombR);
                                        false -> EqFail
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    ).

%% Assert that every source is rejected by the verifier with an error message containing `token`, so a case refused
%% for an unrelated reason (an unmodelled op checked later, say) cannot pass for the property under test.
% -spec xan_st_all_rejected_with(xan_strlist(), string(), integer()) -> xan_respair().
xan_st_all_rejected_with(Srcs, Token, Idx) ->
    case (Srcs =:= nil orelse Srcs =:= []) of
        true -> al_cons(true, Idx);
        false ->
            R = xan_verify_source(al_car(Srcs)),
            case al_truthy(al_car(R)) of
                true -> al_cons(nil, ("case #" ++ al_str(Idx) ++ " unexpectedly PASSED: " ++ al_car(Srcs)));
                false -> case (string_find(al_str(al_cdr(R)), Token, 0) < 0) of
                    true -> al_cons(nil, ("case #" ++ al_str(Idx) ++ " was rejected without '" ++ Token ++ "' (" ++ al_str(al_cdr(R)) ++ "): " ++ al_car(Srcs)));
                    false -> xan_st_all_rejected_with(al_cdr(Srcs), Token, al_wrap((Idx + 1)))
                end
            end
    end.

%% Run --equiv-orig on each (orig-f . opt-f) pair over shared declarations and count the rejected pairs.
xan_st_eqv_rejected(Decls, Pairs, N) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> N;
        false ->
            R = xan_verify_opt_equiv(
                (Decls ++ " " ++ al_car(al_car(Pairs))),
                (Decls ++ " " ++ al_cdr(al_car(Pairs)))
            ),
            xan_st_eqv_rejected(
                Decls,
                al_cdr(Pairs),
                case al_truthy(al_car(R)) of
                    true -> N;
                    false -> al_wrap((N + 1))
                end
            )
    end.

%% Return nil when every (orig-f . opt-f) pair is proved equivalent over shared declarations, else the first failure.
xan_st_eqv_first_fail(Decls, Pairs) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> nil;
        false ->
            R = xan_verify_opt_equiv(
                (Decls ++ " " ++ al_car(al_car(Pairs))),
                (Decls ++ " " ++ al_cdr(al_car(Pairs)))
            ),
            case al_truthy(al_car(R)) of
                true -> xan_st_eqv_first_fail(Decls, al_cdr(Pairs));
                false -> (al_car(al_car(Pairs)) ++ ": " ++ al_cdr(R))
            end
    end.

%% Test 19 (R17): --equiv-orig trap model. Most bad pairs have equal values on every returning path, yet on a guard-passing
%% forged input (float or BigInt element, forged boxed field, payload-less ADT) exactly one side traps (live-verified at
%% -O1/-O2/GC64K/alien-eval, see tests/regress/sol3_r17_equiv_trap_asym.aln); the last two fail closed by design.
% !caps: !io
xan_st_equiv_trap_model() ->
    Decls = ("(data Sm (S0) (S1 (v i64))) (data W (Wr (m Sm))) (struct bx (a i64) (s str)) (struct (G a) (v a) (n i64)) " ++ "(def id64 ((x i64)) -> i64 x) (def h ((v (vec i64))) -> i64 (let ((e (vec-get-or v 0 0))) (- (+ e 1) e)))"),
    Bad = [
        al_cons("(def f ((v (vec i64))) -> i64 (let ((e (vec-get-or v 0 0))) (- (+ e 1) e)))", "(def f ((v (vec i64))) -> i64 (let ((e (vec-get-or v 0 0))) 1))"),
        al_cons("(def f ((v (vec i64))) -> i64 (let ((e (vec-get-or v 0 0))) (if (> e 1152921504606846975) 1 0)))", "(def f ((v (vec i64))) -> i64 (let ((e (vec-get-or v 0 0))) (let ((z (id64 e))) (if (> e 1152921504606846975) 1 0))))"),
        al_cons("(def f ((p bx)) -> i64 (let ((d (bx-a p))) 0))", "(def f ((p bx)) -> i64 0)"),
        al_cons("(def f ((m Sm)) -> i64 (match m ((S0) 0) ((S1 q) 0)))", "(def f ((m Sm)) -> i64 0)"),
        al_cons("(def f ((v (vec i64))) -> i64 (let ((d (h v))) 1))", "(def f ((v (vec i64))) -> i64 1)"),
        al_cons("(def f ((v (vec i64))) -> i64 (let ((z (+ (vec-get-or v 0 0) (vec-get-or v 1 0)))) 0))", "(def f ((v (vec i64))) -> i64 0)"),
        al_cons("(def f ((v (vec i64))) -> i64 (let ((w (S1 (vec-get-or v 0 0)))) 0))", "(def f ((v (vec i64))) -> i64 0)"),
        al_cons("(def f ((v (vec i64))) -> i64 (let ((w (make-bx (vec-get-or v 0 0) \"s\"))) 0))", "(def f ((v (vec i64))) -> i64 0)"),
        al_cons("(def f ((p bx) (v (vec i64))) -> i64 (let ((q (bx-with-a p (vec-get-or v 0 0)))) 0))", "(def f ((p bx) (v (vec i64))) -> i64 0)"),
        al_cons("(def f ((m Sm)) -> i64 (match m ((S0) 0) ((S1 q) 1)))", "(def f ((m Sm)) -> i64 (match m ((S0) 0) (_ 1)))"),
        al_cons("(def f ((v (vec i64))) -> i64 (let ((e (vec-get-or v 0 0))) (if (= e 0) e 0)))", "(def f ((v (vec i64))) -> i64 0)"),
        al_cons("(def f ((m Sm)) -> i64 (match (Wr m) ((Wr (S1 q)) 1) ((Wr (S0)) 1)))", "(def f ((m Sm)) -> i64 1)"),
        al_cons("(def f ((g (G i64)) (w (vec i64))) -> i64 (let ((q (G-with-v g (vec-get-or w 0 0)))) 0))", "(def f ((g (G i64)) (w (vec i64))) -> i64 (let ((q (G-with-n g (vec-get-or w 0 0)))) 0))"),
        al_cons("(def f ((m Sm)) -> i64 (match m ((S1 q) :when (> q 0) 1) (_ 0)))", "(def f ((m Sm)) -> i64 (+ (match m ((S1 q) :when (> q 0) 1) (_ 0)) 0))"),
        al_cons("(def f ((v (vec i64))) -> (list i64) (list (+ (vec-get-or v 0 0) (vec-get-or v 1 0))))", "(def f ((v (vec i64))) -> (list i64) (list (+ (vec-get-or v 1 0) (vec-get-or v 0 0))))")
    ],
    Good = [
        al_cons("(def f ((v (vec i64)) (p bx) (m Sm)) -> i64 (mod (+ (+ (vec-get-or v 0 0) 1) (+ (bx-a p) (match m ((S0) 0) ((S1 q) 1)))) 100))", "(def f ((v (vec i64)) (p bx) (m Sm)) -> i64 (mod (+ (+ 1 (vec-get-or v 0 0)) (+ (+ (bx-a p) 0) (match m ((S0) 0) ((S1 r) 1)))) 100))"),
        al_cons("(def f ((v (vec i64))) -> i64 (let ((e (vec-get-or v 0 0))) (if (and (< e 5) (> e 0)) (+ e 1) 0)))", "(def f ((v (vec i64))) -> i64 (let ((e (vec-get-or v 0 0))) (if (and (> e 0) (< e 5)) (+ 1 e) 0)))"),
        al_cons("(def f ((v (vec i64))) -> i64 (let ((e (vec-get-or v 0 0))) (if (and (> e 0) (< e 5)) e 0)))", "(def f ((v (vec i64))) -> i64 (let ((e (vec-get-or v 0 0))) (if (and (> e 0) (< e 5)) (+ e 0) 0)))"),
        al_cons("(def f ((v (vec i64))) -> i64 (+ (h v) 0))", "(def f ((v (vec i64))) -> i64 (h v))"),
        al_cons("(def f ((v (vec i64))) -> Sm (S1 (vec-get-or v 0 0)))", "(def f ((v (vec i64))) -> Sm (let ((e (vec-get-or v 0 0))) (S1 e)))"),
        al_cons("(def f ((v (vec i64)) (p bx)) -> bx (bx-with-a p (vec-get-or v 0 0)))", "(def f ((v (vec i64)) (p bx)) -> bx (let ((e (vec-get-or v 0 0))) (bx-with-a p e)))"),
        al_cons("(def f ((v (vec i64))) -> i64 (let ((z (+ (vec-get-or v 0 0) (vec-get-or v 1 0)))) 0))", "(def f ((v (vec i64))) -> i64 (let ((a (vec-get-or v 0 0)) (b (vec-get-or v 1 0))) (let ((z (+ a b))) 0)))"),
        al_cons("(def f ((v (vec i64))) -> i64 (* 2 (mod (+ (vec-get-or v 0 0) (vec-get-or v 1 0)) 9)))", "(def f ((v (vec i64))) -> i64 (let ((m (mod (+ (vec-get-or v 0 0) (vec-get-or v 1 0)) 9))) (+ m m)))"),
        al_cons("(def f ((x i64)) -> i64 (requires (< x 100)) (match (S1 (+ x 1)) ((S1 q) (+ q 0)) ((S0) 0)))", "(def f ((x i64)) -> i64 (requires (< x 100)) (+ (+ x 1) 0))"),
        al_cons("(def f ((x i64)) -> i64 (requires (< x 100)) (+ (G-v (make-G (+ x 1) 0)) 0))", "(def f ((x i64)) -> i64 (requires (< x 100)) (+ x 1))")
    ],
    Rej = xan_st_eqv_rejected(Decls, Bad, 0),
    Gfail = xan_st_eqv_first_fail(Decls, Good),
    Nbad = xan_proper_list_len(Bad),
    DupSrcs = [
        "(def f ((s str)) -> i64 (case s (\"abc\" 1) ((\"\" \"abc\") 2) (else 3)))",
        "(def f ((x i64)) -> i64 (case x ((1 2) 7) ((3 2) 8) (else 0)))",
        "(def f ((x i64)) -> i64 (case x ((4 4) 7) (else 0)))",
        "(def f ((y sym)) -> i64 (case y (aa 1) (bb 2) (aa 3) (else 0)))",
        "(def f ((x i64)) -> i64 (if (> x 0) 1 (if (< x 1) 0 (case x ((1 2) 7) ((3 2) 8) (else 0)))))",
        "(def f ((s str)) -> i64 (ensures (or (= result 1) (= 0 (case s (\"k\" 1) ((\"k\") 2) (else 0))))) 1)"
    ],
    DupR = xan_st_all_rejected(DupSrcs, 0),
    DupOk = al_car(xan_verify_source("(def f ((s str)) -> i64 (case s (\"abc\" 1) ((\"\" \"k\") 2) (nil 4) (else 3)))")),
    Ok = case (Rej =:= Nbad) of
        true ->
            case (Gfail =:= nil orelse Gfail =:= []) of
                true ->
                    case al_truthy(al_car(DupR)) of true -> DupOk; false -> nil end;
                false -> nil
            end;
        false -> nil
    end,
    xan_st_report(
        "equiv-trap-model",
        Ok,
        case al_truthy(Ok) of
            true -> ("same runtime checks proved valid=" ++ al_str(xan_proper_list_len(Good)) ++ "/" ++ al_str(xan_proper_list_len(Good)) ++ " trap-asymmetric/fail-closed rejected=" ++ al_str(Rej) ++ "/" ++ al_str(Nbad) ++ " dup-case-keys rejected=" ++ al_str(al_cdr(DupR)) ++ "/" ++ al_str(xan_proper_list_len(DupSrcs)));
            false -> case (not (Gfail =:= nil orelse Gfail =:= [])) of
                true -> ("valid trap-equivalent pair failed: " ++ Gfail);
                false -> case (not al_truthy(al_car(DupR))) of
                    true -> al_cdr(DupR);
                    false -> case (not al_truthy(DupOk)) of
                        true -> "a case with distinct keys was rejected";
                        false -> ("a trap-asymmetric equivalence was accepted: rejected=" ++ al_str(Rej) ++ "/" ++ al_str(Nbad))
                    end
                end
            end
        end
    ).

%% Test 20 (R17): contracts never run, so a guarded call inside a requires/ensures/decreases predicate on an unvalidated
%% value must not assume its guard. All four bad programs were accepted before, yet `g`/`k` return 0 at runtime despite
%% `(ensures (= result 1))` (live-verified, see tests/regress/sol3_r17_contract_guard_leak.aln); validated uses verify.
% !caps: !io
xan_st_contract_guards() ->
    KRec = ("(def id64 ((x i64)) -> i64 x) " ++ "(def k ((xs (list i64)) (n i64)) -> i64 (requires (>= n 0)) (decreases n) "),
    Bad = [
        (KRec ++ "(ensures (= (id64 (list-head-or xs 0)) (id64 (list-head-or xs 0)))) (if (= n 0) 0 (k xs (- n 1)))) " ++ "(def g ((xs (list i64))) -> i64 (ensures (= result 1)) " ++ "(let ((d (k xs 0))) (if (<= (+ (list-head-or xs 0) 0) 1152921504606846975) 1 0))))"),
        ("(def id64 ((x i64)) -> i64 x) " ++ "(def k ((xs (list i64)) (n i64)) -> i64 (requires (and (>= n 0) (> (id64 (list-head-or xs 0)) 0))) " ++ "(decreases n) (ensures (= result 1)) " ++ "(if (= n 0) (if (<= (+ (list-head-or xs 0) 0) 1152921504606846975) 1 0) (k xs (- n 1)))) " ++ "(def g ((xs (list i64))) -> i64 (ensures (= result 1)) (if (> (+ (list-head-or xs 0) 0) 0) (k xs 0) 1))"),
        ("(def gethead ((xs (list i64))) -> i64 (list-head-or xs 0)) " ++ "(def k ((xs (list i64)) (n i64)) -> i64 (requires (>= n 0)) (decreases n) " ++ "(ensures (= (gethead xs) (gethead xs))) (if (= n 0) 0 (k xs (- n 1)))) " ++ "(def g ((xs (list i64))) -> i64 (ensures (= result 1)) " ++ "(let ((d (k xs 0))) (if (<= (+ (list-head-or xs 0) 0) 1152921504606846975) 1 0))))"),
        ("(def id64 ((x i64)) -> i64 x) " ++ "(def k ((xs (list i64)) (n i64)) -> i64 (requires (and (>= n 0) (>= (+ (list-head-or xs 0) 0) 0))) " ++ "(decreases n (id64 (list-head-or xs 0))) (ensures (= result 1)) " ++ "(if (= n 0) (if (<= (+ (list-head-or xs 0) 0) 1152921504606846975) 1 0) (k xs (- n 1))))")
    ],
    Good = [
        (KRec ++ "(ensures (= result (id64 n))) (if (= n 0) 0 (+ 1 (k xs (- n 1))))) " ++ "(def g ((xs (list i64)) (m i64)) -> i64 (requires (and (>= m 0) (<= m 1000))) (ensures (= result m)) (k xs m))"),
        ("(struct bx (a i64) (s str)) (def h ((p bx) (n i64)) -> i64 (requires (>= n 0)) (decreases n) " ++ "(ensures (>= (bx-a p) (- result 1))) (if (= n 0) (bx-a p) (h p (- n 1)))) " ++ "(def f ((p bx)) -> i64 (+ (h p 0) 0))")
    ],
    BadR = xan_st_all_rejected(Bad, 0),
    GoodR = xan_st_all_rejected_not(Good, 0),
    Ok = case al_truthy(al_car(BadR)) of true -> al_car(GoodR); false -> nil end,
    xan_st_report(
        "contract-guards-never-run",
        Ok,
        case al_truthy(Ok) of
            true -> ("guarded calls on unvalidated values in requires/ensures/decreases rejected=" ++ al_str(al_cdr(BadR)) ++ "/" ++ al_str(xan_proper_list_len(Bad)) ++ ", validated uses verified=" ++ al_str(xan_proper_list_len(Good)) ++ "/" ++ al_str(xan_proper_list_len(Good)));
            false -> case (not al_truthy(al_car(BadR))) of
                true -> al_cdr(BadR);
                false -> ("valid contract suite failed: " ++ al_str(al_cdr(GoodR)))
            end
        end
    ).

%% Return nil when every (src . needle) case is rejected with an error mentioning needle, else the first case that
%% verified or failed for another reason (a fail-closed regression must fail for its intended reason).
xan_st_rejected_why(Cases) ->
    case (Cases =:= nil orelse Cases =:= []) of
        true -> nil;
        false ->
            R = xan_verify_source(al_car(al_car(Cases))),
            case al_truthy(al_car(R)) of
                true -> ("unexpectedly PASSED: " ++ al_car(al_car(Cases)));
                false -> case (not al_truthy(xan_str_contains_p(al_str(al_cdr(R)), al_cdr(al_car(Cases))))) of
                    true -> ("rejected for another reason (" ++ al_str(al_cdr(R)) ++ "), expected '" ++ al_cdr(al_car(Cases)) ++ "': " ++ al_car(al_car(Cases)));
                    false -> xan_st_rejected_why(al_cdr(Cases))
                end
            end
    end.

%% Return nil when every (orig opt needle) --equiv-orig case over shared declarations is rejected with an error
%% mentioning needle, else the first pair that was accepted or rejected for another reason.
xan_st_eqv_rejected_why(Decls, Cases) ->
    case (Cases =:= nil orelse Cases =:= []) of
        true -> nil;
        false ->
            C = al_car(Cases),
            R = xan_verify_opt_equiv((Decls ++ " " ++ al_nth(0, C)), (Decls ++ " " ++ al_nth(1, C))),
            case al_truthy(al_car(R)) of
                true -> ("trap-asymmetric pair unexpectedly ACCEPTED: " ++ al_nth(0, C));
                false -> case (not al_truthy(xan_str_contains_p(al_str(al_cdr(R)), al_nth(2, C)))) of
                    true -> ("pair rejected for another reason (" ++ al_str(al_cdr(R)) ++ "), expected '" ++ al_nth(2, C) ++ "': " ++ al_nth(0, C));
                    false -> xan_st_eqv_rejected_why(Decls, al_cdr(Cases))
                end
            end
    end.

%% Test 21 (rev-1 R29): requires/ensures/decreases/law are never executed, so no runtime guard inside one may be assumed
%% and no trap event logged there may justify a body check. Every bad case verified OK before, yet at runtime returns 0
%% despite `(ensures (= result 1))` on a BigInt head, or has exactly one side trap on a forged input (live-verified at
%% -O1/-O2/GC64K/alien-eval, see tests/regress/sol4_r19_contract_mode.aln); each now fails closed for its intended reason.
% !caps: !io
xan_st_r29_contract_mode() ->
    BigOk = "(if (<= (+ (list-head-or xs 0) 0) 1152921504606846975) 1 0)",
    Id64 = "(def id64 ((x i64)) -> i64 x) ",
    Gethead = "(def gethead ((xs (list i64))) -> i64 (list-head-or xs 0)) ",
    Bx = "(struct bx (a i64) (s str)) ",
    KHd = "(def k ((xs (list i64)) (n i64)) -> i64 (requires (>= n 0)) (decreases n) ",
    GHd = ("(def g ((xs (list i64))) -> i64 (ensures (= result 1)) (let ((d (k xs 0))) " ++ BigOk ++ "))"),
    Cg = "Contract calls ",
    Bad = [
        al_cons((Id64 ++ "(def g ((xs (list i64))) -> i64 (requires (= (id64 (list-head-or xs 0)) " ++ "(id64 (list-head-or xs 0)))) (ensures (= result 1)) " ++ BigOk ++ ")"), (Cg ++ "id64")),
        al_cons((Gethead ++ "(def g ((xs (list i64))) -> i64 (requires (= (gethead xs) (gethead xs))) " ++ "(ensures (= result 1)) " ++ BigOk ++ ")"), "requires int operands"),
        al_cons((Gethead ++ "(def g ((xs (list i64))) -> i64 (requires (>= (gethead xs) 0)) (ensures (= result 1)) " ++ BigOk ++ ")"), "could not prove ensures in g"),
        al_cons((Bx ++ KHd ++ "(ensures (= (bx-a (make-bx (list-head-or xs 0) \"s\")) (bx-a (make-bx (list-head-or xs 0) \"s\")))) " ++ "(if (= n 0) 0 (k xs (- n 1)))) " ++ GHd), (Cg ++ "make-bx")),
        al_cons((Bx ++ "(def k ((xs (list i64)) (n i64)) -> i64 (requires (and (>= n 0) (>= (+ (list-head-or xs 0) 0) 0))) " ++ "(decreases n (bx-a (make-bx (list-head-or xs 0) \"s\"))) (ensures (= result 1)) " ++ "(if (= n 0) " ++ BigOk ++ " (k xs (- n 1))))"), (Cg ++ "make-bx")),
        al_cons((Bx ++ "(def k ((p bx) (xs (list i64)) (n i64)) -> i64 (requires (>= n 0)) (decreases n) " ++ "(ensures (= (bx-a (bx-with-a p (list-head-or xs 0))) (bx-a (bx-with-a p (list-head-or xs 0))))) " ++ "(if (= n 0) 0 (k p xs (- n 1)))) " ++ "(def g ((p bx) (xs (list i64))) -> i64 (ensures (= result 1)) (let ((d (k p xs 0))) " ++ BigOk ++ "))"), (Cg ++ "bx-with-a")),
        al_cons((Bx ++ "(def g ((xs (list i64))) -> i64 (requires (= (bx-a (make-bx (list-head-or xs 0) \"s\")) " ++ "(bx-a (make-bx (list-head-or xs 0) \"s\")))) (ensures (= result 1)) " ++ BigOk ++ ")"), (Cg ++ "make-bx")),
        al_cons(("(data Sm (S0) (S1 (v i64))) (def g ((xs (list i64))) -> i64 " ++ "(requires (let ((w (S1 (list-head-or xs 0)))) (= 1 1))) (ensures (= result 1)) " ++ BigOk ++ ")"), (Cg ++ "s1")),
        al_cons((Bx ++ "(def g ((xs (list i64))) -> i64 (requires (let ((w (make-bx (list-head-or xs 0) \"s\"))) (= 1 1))) " ++ "(ensures (= result 1)) " ++ BigOk ++ ")"), (Cg ++ "make-bx")),
        al_cons(("(def f ((v (vec i64)) (n i64)) -> i64 (requires (>= n 0)) (decreases n) " ++ "(ensures (= result (+ (vec-get-or v 0 0) 0))) (if (= n 0) (vec-get-or v 0 0) (f v (- n 1)))) " ++ "(def k ((v (vec i64)) (n i64)) -> i64 (requires (and (>= n 0) (= (f v 0) (+ (vec-get-or v 0 0) 0)))) " ++ "(decreases n) (ensures (= result 1)) " ++ "(if (= n 0) (if (<= (+ (vec-get-or v 0 0) 0) 1152921504606846975) 1 0) (k v (- n 1)))) " ++ "(def g ((v (vec i64))) -> i64 (ensures (= result 1)) (k v 0))"), "could not prove ensures in k")
    ],
    Good = [
        (Id64 ++ "(def g ((x i64)) -> i64 (requires (> (id64 x) 0)) (ensures (> result 0)) x)"),
        (Bx ++ "(def h ((p bx)) -> i64 (requires (> (bx-a p) 0)) (ensures (> result 0)) (bx-a p)) " ++ "(def m ((x i64)) -> i64 (requires (and (> x 0) (< x 100))) (ensures (= result (bx-a (make-bx x \"s\")))) x)"),
        ("(def s ((n i64)) -> i64 (requires (and (>= n 0) (<= n 100))) (decreases n) " ++ "(ensures (and (>= result 0) (<= result n))) (if (= n 0) 0 (+ 1 (s (- n 1))))) " ++ "(def u ((n i64)) -> i64 (requires (and (>= n 0) (<= n 100))) (ensures (and (= result (s n)) (>= result 0))) (s n))")
    ],
    EqvDecls = "(struct bx (a i64) (s str))",
    EqvBad = [
        [
            ("(def f ((v (vec i64))) -> i64 (requires (= (+ (vec-get-or v 0 0) 0) (+ (vec-get-or v 0 0) 0))) " ++ "(let ((e (vec-get-or v 0 0))) (- (+ e 1) e)))"),
            "(def f ((v (vec i64))) -> i64 (requires (= (+ (vec-get-or v 0 0) 0) (+ (vec-get-or v 0 0) 0))) 1)",
            "runtime check (int)"
        ],
        [
            "(def f ((p bx)) -> i64 (requires (= (+ (bx-a p) 0) (+ (bx-a p) 0))) (let ((d (bx-a p))) 0))",
            "(def f ((p bx)) -> i64 (requires (= (+ (bx-a p) 0) (+ (bx-a p) 0))) 0)",
            "runtime check ((acc"
        ],
        [
            "(def f ((v (vec i64))) -> (fn (i64) i64) (lambda ((x i64)) -> i64 (let ((e (vec-get-or v 0 0))) (- (+ e x) e))))",
            "(def f ((v (vec i64))) -> (fn (i64) i64) (lambda ((x i64)) -> i64 x))",
            "runtime check (int)"
        ],
        [
            "(def f ((v (vec i64))) -> (fn (i64) i64) (lambda ((x i64)) -> i64 x))",
            "(def f ((v (vec i64))) -> (fn (i64) i64) (lambda ((x i64)) -> i64 (let ((e (vec-get-or v 0 0))) (- (+ e x) e))))",
            "runtime check (int)"
        ],
        [
            ("(def f ((v (vec i64))) -> (fn () (values i64 i64)) " ++ "(lambda () -> (values i64 i64) (let ((e (vec-get-or v 0 0))) (values (- (+ e 1) e) 0))))"),
            "(def f ((v (vec i64))) -> (fn () (values i64 i64)) (lambda () -> (values i64 i64) (values 1 0)))",
            "runtime check (int)"
        ]
    ],
    EqvGood = [
        al_cons("(def f ((v (vec i64))) -> i64 (requires (> (+ (vec-get-or v 0 0) 0) 0)) (mod (+ (vec-get-or v 0 0) 1) 10))", "(def f ((v (vec i64))) -> i64 (requires (> (+ (vec-get-or v 0 0) 0) 0)) (mod (+ 1 (vec-get-or v 0 0)) 10))"),
        al_cons("(def f ((v (vec i64))) -> (fn (i64) i64) (lambda ((x i64)) -> i64 (mod (+ (vec-get-or v 0 0) x) 100)))", "(def f ((v (vec i64))) -> (fn (i64) i64) (lambda ((x i64)) -> i64 (mod (+ x (vec-get-or v 0 0)) 100)))"),
        al_cons(("(def f ((v (vec i64))) -> (fn (i64) i64) (let ((e (vec-get-or v 0 0))) (let ((z (+ e 0))) " ++ "(lambda ((x i64)) -> i64 (mod (+ e x) 100)))))"), ("(def f ((v (vec i64))) -> (fn (i64) i64) (let ((e (vec-get-or v 0 0))) (let ((z (+ e 0))) " ++ "(lambda ((x i64)) -> i64 (mod (+ x z) 100)))))")),
        al_cons("(def f ((v (vec i64))) -> (fn () (values i64 i64)) (lambda () -> (values i64 i64) (values (vec-get-or v 0 0) 0)))", "(def f ((v (vec i64))) -> (fn () (values i64 i64)) (lambda () -> (values i64 i64) (values (vec-get-or v 0 0) (+ 0 0))))")
    ],
    Bfail = xan_st_rejected_why(Bad),
    Gr = xan_st_all_rejected_not(Good, 0),
    Efail = xan_st_eqv_rejected_why(EqvDecls, EqvBad),
    Egfail = xan_st_eqv_first_fail(EqvDecls, EqvGood),
    Ok = case (Bfail =:= nil orelse Bfail =:= []) of
        true ->
            case al_truthy(al_car(Gr)) of
                true ->
                    ((Efail =:= nil orelse Efail =:= []) andalso (Egfail =:= nil orelse Egfail =:= []));
                false -> nil
            end;
        false -> nil
    end,
    xan_st_report(
        "r29-contract-mode",
        Ok,
        case al_truthy(Ok) of
            true -> ("contract-mode leaks rejected=" ++ al_str(xan_proper_list_len(Bad)) ++ "/" ++ al_str(xan_proper_list_len(Bad)) ++ " requires/lambda trap asymmetries rejected=" ++ al_str(xan_proper_list_len(EqvBad)) ++ "/" ++ al_str(xan_proper_list_len(EqvBad)) ++ " valid contracts verified=" ++ al_str(xan_proper_list_len(Good)) ++ "/" ++ al_str(xan_proper_list_len(Good)) ++ " valid equivalences proved=" ++ al_str(xan_proper_list_len(EqvGood)) ++ "/" ++ al_str(xan_proper_list_len(EqvGood)));
            false -> case (not (Bfail =:= nil orelse Bfail =:= [])) of
                true -> Bfail;
                false -> case (not al_truthy(al_car(Gr))) of
                    true -> ("valid contract suite failed: " ++ al_str(al_cdr(Gr)));
                    false -> case (not (Efail =:= nil orelse Efail =:= [])) of
                        true -> Efail;
                        false -> ("valid equivalence failed: " ++ Egfail)
                    end
                end
            end
        end
    ).

%% MED-1 white-box check: a guarded lambda `(values ...)` slot holding an unvalidated non-int value is re-checked by the
%% slot's return guard, so normal mode logs that trap event (none for a validated slot), check mode demands it from the
%% log (failing closed on an empty one) and an unguarded `(values ...)` rejects the slot. Nil on success, else the failure.
xan_st_values_slot_events() ->
    A1 = xan_st_alloc_fresh(xan_st_init(), al_vec([var, "s", str])),
    Sid = al_car(A1),
    A2 = xan_st_alloc_fresh(al_cdr(A1), al_vec([var, "w", str])),
    Wid = al_car(A2),
    St = al_cdr(A2),
    Uk = xan_utd_kind(str),
    Rn = xan_vc_check_values_ret_ranges([Sid, Wid], [Uk, str], [str, str], true, St, "slot test"),
    Evs = case al_truthy(al_car(Rn)) of
        true -> xan_st_evs(al_cdr(Rn));
        false -> nil
    end,
    Rc = xan_vc_check_values_ret_ranges(
        [Sid],
        [Uk],
        [str],
        true,
        xan_st_with_evs(St, nil, true),
        "slot test"
    ),
    Ru = xan_vc_check_values_ret_ranges([Sid], [Uk], [str], nil, St, "slot test"),
    case (not al_truthy(al_car(Rn))) of
        true -> ("guarded (values str str) slot check failed: " ++ al_str(al_cdr(Rn)));
        false -> case (not ((xan_proper_list_len(Evs) =:= 1) andalso
            (al_at(al_car(Evs), 0) =:= xan_ev_guard_kind(str)) andalso
            (al_at(al_car(Evs), 1) =:= [Sid]))) of
            true -> ("expected exactly one (ret . \"str\") event on the unvalidated slot, got " ++ al_str(Evs));
            false -> case al_truthy(al_car(Rc)) of
                true -> "check mode accepted an unjustified guarded (values ...) str slot re-check";
                false -> case (not al_truthy(xan_str_contains_p(al_str(al_cdr(Rc)), "runtime check"))) of
                    true -> ("check mode rejected the slot for another reason: " ++ al_str(al_cdr(Rc)));
                    false -> case al_truthy(al_car(Ru)) of
                        true -> "an unguarded (values ...) accepted an unvalidated slot";
                        false -> nil
                    end
                end
            end
        end
    end.

%% Test 22 (rev-1 R32): four more contract-mode and trap-model gaps, each verified OK before although it is unsound or
%% unguarded at runtime (live-verified at -O1/-O2/GC64K/alien-eval, see tests/regress/sol1_r21_contract_equiv.aln). An
%% opaque multi-value call bound inside a requires leaked its slots' fix61 facts (CRIT-1); dropping a guarded read of a
%% generic struct's concrete field or a (? T)/tuple field left no trap event (CRIT-2); generic struct/ADT constructors
%% and updaters skipped the contract guard check on concrete fields (HIGH-1); a guarded lambda (values ...) slot's
%% non-int re-check logged no trap event (MED-1). Each now fails closed for its intended reason.
% !caps: !io
xan_st_r32_contract_equiv() ->
    BigOk = "(if (<= (+ (vec-get-or v 0 0) 0) 1152921504606846975) 1 0)",
    MvF = ("(def id64 ((x i64)) -> i64 x) " ++ "(def f ((v (vec i64)) (n i64)) -> (values i64 i64) (requires (>= n 0)) (decreases n) " ++ "(if (= n 0) (values (id64 (vec-get-or v 0 0)) 0) (f v (- n 1)))) " ++ "(def k ((v (vec i64)) (n i64)) -> i64 (requires (and (>= n 0) "),
    KTl = (")) (decreases n) (ensures (= result 1)) (if (= n 0) " ++ BigOk ++ " (k v (- n 1))))"),
    Kfail = "could not prove ensures in k",
    Gdecl = "(struct (G a) (v a) (n i64)) (struct (Gs a) (v a) (s str)) (data (D a) (C (x a) (n i64)) (E)) ",
    Cg = "Contract calls ",
    Bad = [
        al_cons((MvF ++ "(bind (a b) (f v 0) (= a (+ (vec-get-or v 0 0) 0)))" ++ KTl), Kfail),
        al_cons((MvF ++ "(bind (a b) (f v 0) (>= a (+ (vec-get-or v 0 0) 0)))" ++ KTl), Kfail),
        al_cons((MvF ++ "(bind ((a i64) (b i64)) (f v 0) (= a (+ (vec-get-or v 0 0) 0)))" ++ KTl), Kfail),
        al_cons((MvF ++ "(mv-let (a b) (f v 0) (= a (+ (vec-get-or v 0 0) 0)))" ++ KTl), Kfail),
        al_cons((Gdecl ++ "(def r ((xs (list i64))) -> i64 (requires (let ((q (make-G 1 (list-head-or xs 0)))) (= 1 1))) 0)"), (Cg ++ "make-g ")),
        al_cons((Gdecl ++ "(def r ((xs (list i64)) (q (G i64))) -> i64 " ++ "(requires (let ((q2 (G-with-n q (list-head-or xs 0)))) (= 1 1))) 0)"), (Cg ++ "g-with-n ")),
        al_cons((Gdecl ++ "(def r ((xs (list i64))) -> i64 (requires (let ((d (C 1 (list-head-or xs 0)))) (= 1 1))) 0)"), (Cg ++ "c ")),
        al_cons((Gdecl ++ "(def r ((ss (list str))) -> i64 (requires (let ((q (make-Gs 1 (list-head-or ss \"\")))) (= 1 1))) 0)"), (Cg ++ "make-gs ")),
        al_cons((Gdecl ++ "(def r ((xs (list i64)) (n i64)) -> i64 (requires (>= n 0)) (decreases n) " ++ "(ensures (let ((q (make-G 1 (list-head-or xs 0)))) (= 1 1))) (if (= n 0) 0 (r xs (- n 1))))"), (Cg ++ "make-g "))
    ],
    Good = [
        ("(def f ((v (vec i64)) (n i64)) -> (values i64 i64) (requires (>= n 0)) (decreases n) " ++ "(if (= n 0) (values 1 2) (f v (- n 1)))) " ++ "(def k ((v (vec i64)) (m i64)) -> i64 (requires (bind (a b) (f v 0) (= a m))) (ensures (= result m)) " ++ "(bind (a b) (f v 0) a))"),
        (Gdecl ++ "(def r ((xs (list i64)) (m i64) (q (G i64))) -> i64 " ++ "(requires (let ((p (make-G (list-head-or xs 0) m)) (p2 (G-with-v q (list-head-or xs 0)))) (= 1 1))) 0)"),
        (Gdecl ++ "(def r ((x i64) (q (G i64))) -> i64 (requires (and (> x 0) (< x 100) " ++ "(let ((p (make-G 1 x)) (p2 (G-with-n q x)) (d (C 2 x))) (= 1 1)))) (ensures (= result (+ x 0))) x)"),
        (Gdecl ++ "(def r ((xs (list i64))) -> (G i64) (make-G 1 (list-head-or xs 0)))")
    ],
    EqvDecls = ("(struct (G a) (v a) (n i64)) (struct (Gs a) (v a) (s str)) (struct (Gl a) (xs (list a))) " ++ "(struct mb (o (? i64)) (tp (tuple i64 i64))) (struct (Go a) (o (? a)) (b bool) (w any) (u a))"),
    Acc = "runtime check ((acc",
    EqvBad = [
        ["(def f ((g (G i64))) -> i64 (let ((d (G-n g))) 0))", "(def f ((g (G i64))) -> i64 0)", Acc],
        ["(def f ((g (Gs i64))) -> i64 (let ((d (Gs-s g))) 0))", "(def f ((g (Gs i64))) -> i64 0)", Acc],
        ["(def f ((g (Gl i64))) -> i64 (let ((d (Gl-xs g))) 0))", "(def f ((g (Gl i64))) -> i64 0)", Acc],
        ["(def f ((p mb)) -> i64 (let ((d (mb-o p))) 0))", "(def f ((p mb)) -> i64 0)", Acc],
        ["(def f ((p mb)) -> i64 (let ((d (mb-tp p))) 0))", "(def f ((p mb)) -> i64 0)", Acc],
        ["(def f ((g (G i64))) -> i64 0)", "(def f ((g (G i64))) -> i64 (let ((d (G-n g))) 0))", Acc],
        [
            "(def f ((g (G i64))) -> i64 (let ((d (G-v g))) 0))",
            "(def f ((g (G i64))) -> i64 (let ((d (G-n g))) 0))",
            Acc
        ]
    ],
    EqvGood = [
        al_cons("(def f ((g (Go i64))) -> i64 (let ((d (Go-o g)) (e (Go-b g)) (w (Go-w g)) (u (Go-u g))) 0))", "(def f ((g (Go i64))) -> i64 0)"),
        al_cons("(def f ((g (G i64))) -> i64 (let ((d (G-n g))) (if (> d 0) 1 0)))", "(def f ((g (G i64))) -> i64 (let ((e (G-n g))) (if (> e 0) 1 0)))"),
        al_cons("(def f ((x i64)) -> i64 (let ((g (make-G 1 x))) (G-n g)))", "(def f ((x i64)) -> i64 (G-n (make-G 1 x)))"),
        al_cons("(def f ((x i64)) -> i64 (requires (< x 100)) (+ (G-v (make-G (+ x 1) 0)) 0))", "(def f ((x i64)) -> i64 (requires (< x 100)) (+ x 1))"),
        al_cons(("(def f ((ss (list str))) -> (fn () (values i64 str)) " ++ "(lambda () -> (values i64 str) (values 1 (list-head-or ss \"\"))))"), ("(def f ((ss (list str))) -> (fn () (values i64 str)) " ++ "(lambda () -> (values i64 str) (values (+ 0 1) (list-head-or ss \"\"))))"))
    ],
    Bfail = xan_st_rejected_why(Bad),
    Gr = xan_st_all_rejected_not(Good, 0),
    Efail = xan_st_eqv_rejected_why(EqvDecls, EqvBad),
    Egfail = xan_st_eqv_first_fail(EqvDecls, EqvGood),
    Mfail = xan_st_values_slot_events(),
    Ok = case (Bfail =:= nil orelse Bfail =:= []) of
        true ->
            case al_truthy(al_car(Gr)) of
                true ->
                    ((Efail =:= nil orelse Efail =:= []) andalso
                        (Egfail =:= nil orelse Egfail =:= []) andalso
                        (Mfail =:= nil orelse Mfail =:= []));
                false -> nil
            end;
        false -> nil
    end,
    xan_st_report(
        "r32-contract-equiv",
        Ok,
        case al_truthy(Ok) of
            true -> ("contract-mode leaks rejected=" ++ al_str(xan_proper_list_len(Bad)) ++ "/" ++ al_str(xan_proper_list_len(Bad)) ++ " accessor trap asymmetries rejected=" ++ al_str(xan_proper_list_len(EqvBad)) ++ "/" ++ al_str(xan_proper_list_len(EqvBad)) ++ " values-slot guard events=ok valid contracts verified=" ++ al_str(xan_proper_list_len(Good)) ++ "/" ++ al_str(xan_proper_list_len(Good)) ++ " valid equivalences proved=" ++ al_str(xan_proper_list_len(EqvGood)) ++ "/" ++ al_str(xan_proper_list_len(EqvGood)));
            false -> case (not (Bfail =:= nil orelse Bfail =:= [])) of
                true -> Bfail;
                false -> case (not al_truthy(al_car(Gr))) of
                    true -> ("valid contract suite failed: " ++ al_str(al_cdr(Gr)));
                    false -> case (not (Efail =:= nil orelse Efail =:= [])) of
                        true -> Efail;
                        false -> case (not (Egfail =:= nil orelse Egfail =:= [])) of
                            true -> ("valid equivalence failed: " ++ Egfail);
                            false -> Mfail
                        end
                    end
                end
            end
        end
    ).

%% HIGH-2 white-box check: an int-ok fact justifies exactly the read-backs of its constructor argument (the argument term
%% itself, an accessor applied directly to an smake of it, a derivation over such terms), never a term that a requires
%% equality made provably equal to the argument, nor an accessor on a receiver that is not an smake; and a check on such
%% a read-back, which can never trap, is not logged as a trap event. Nil on success, else the failure.
xan_st_int_ok_readbacks() ->
    A1 = xan_st_alloc_fresh(xan_st_init(), al_vec([var, "x", int])),
    Xid = al_car(A1),
    A2 = xan_st_alloc_fresh(al_cdr(A1), al_vec([var, "e", int])),
    Eid = al_car(A2),
    A3 = xan_st_alloc_fresh(al_cdr(A2), al_vec([var, "p", [struct, g, int]])),
    Pid = al_car(A3),
    St0 = xan_st_add_ev_fact(xan_st_add_teq(al_cdr(A3), Xid, Eid), 'int-ok', [Xid]),
    Cr = xan_st_int_const(St0, 0),
    Sm = xan_st_app(al_cdr(Cr), "smake:g", al_cons(smake, g), [Xid, al_car(Cr)], [struct, g, int]),
    Gv = xan_st_app(al_cdr(Sm), "sget:g:0", [sget | al_cons(g, 0)], [al_car(Sm)], int),
    Pv = xan_st_app(al_cdr(Gv), "sget:g:0", [sget | al_cons(g, 0)], [Pid], int),
    Ur = xan_st_alloc_cached(al_cdr(Pv), "utdarith:+:wb", al_vec([var, "__utd_arith", int])),
    St = xan_st_add_ev_fact(al_cdr(Ur), deriv, [al_car(Ur), al_car(Gv), Xid]),
    Nv = xan_st_event(St, int, [al_car(Gv)]),
    Ne = xan_st_event(St, int, [Eid]),
    N0 = xan_proper_list_len(xan_st_evs(St)),
    case (not al_truthy(xan_ev_int_known_p(St, Xid))) of
        true -> "the validated constructor argument itself is not integer-known";
        false -> case (not al_truthy(xan_ev_int_known_p(St, al_car(Gv)))) of
            true -> "an accessor read-back of a fresh smake argument is not integer-known";
            false -> case (not al_truthy(xan_ev_int_known_p(St, al_car(Ur)))) of
                true -> "a derivation over read-backs is not integer-known";
                false -> case al_truthy(xan_ev_int_known_p(St, Eid)) of
                    true -> "a term equal to the argument only through a requires equality is integer-known";
                    false -> case al_truthy(xan_ev_int_known_p(St, al_car(Pv))) of
                        true -> "an accessor on a receiver that is not an smake is integer-known";
                        false -> case (not (al_truthy(al_car(Nv)) andalso (xan_proper_list_len(xan_st_evs(al_cdr(Nv))) =:= N0))) of
                            true -> "a vacuous integer check on a read-back was logged as a trap event";
                            false -> case (not (al_truthy(al_car(Ne)) andalso
                                (xan_proper_list_len(xan_st_evs(al_cdr(Ne))) =:= al_wrap((N0 + 1))))) of
                                true -> "a real integer check on an unvalidated term was not logged";
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

%% LOW-1 white-box check: a guarded lambda forwarding an opaque `(values str i64)` producer re-checks its slots like an
%% explicit `(values ...)` of them: normal mode logs exactly one (ret . "str") event, on the producer's (val-slot 0) term
%% (the term a bind of the producer binds), check mode demands it (failing closed on an empty log, passing on the bind
%% form's log), and an unguarded return rejects the unvalidated slot. Nil on success, else the failure.
xan_st_values_forward_events() ->
    A1 = xan_st_alloc_fresh(xan_st_init(), al_vec([var, "e", str])),
    Pr = xan_st_app(al_cdr(A1), "fn:mk", al_cons(fn, mk), [al_car(A1)], [values, str, int]),
    Rid = al_car(Pr),
    St = al_cdr(Pr),
    Rk = [values, xan_utd_kind(str), int],
    RetK = [values, str, int],
    Bp = xan_vc_project_val_slots(Rid, al_cdr(Rk), 0, St, nil, nil),
    Slot0 = al_car(al_at(Bp, 0)),
    Rn = xan_vc_check_ret_value(Rid, Rk, RetK, true, St, "forward test"),
    Evs = case al_truthy(al_car(Rn)) of
        true -> xan_st_evs(al_cdr(Rn));
        false -> nil
    end,
    Rc = xan_vc_check_ret_value(Rid, Rk, RetK, true, xan_st_with_evs(St, nil, true), "forward test"),
    Rb = xan_vc_check_values_ret_ranges(
        al_at(Bp, 0),
        al_at(Bp, 1),
        al_cdr(RetK),
        true,
        al_at(Bp, 2),
        "bind test"
    ),
    Rj = case al_truthy(al_car(Rb)) of
        true ->
            xan_vc_check_ret_value(
                Rid,
                Rk,
                RetK,
                true,
                xan_st_with_evs(al_cdr(Rb), xan_st_evs(al_cdr(Rb)), true),
                "forward test"
            );
        false -> Rb
    end,
    Ru = xan_vc_check_ret_value(Rid, Rk, RetK, nil, St, "forward test"),
    case (not al_truthy(al_car(Rn))) of
        true -> ("guarded forwarding of (values str i64) failed: " ++ al_str(al_cdr(Rn)));
        false -> case (not ((xan_proper_list_len(Evs) =:= 1) andalso
            (al_at(al_car(Evs), 0) =:= xan_ev_guard_kind(str)) andalso
            (al_at(al_car(Evs), 1) =:= [Slot0]))) of
            true -> ("expected exactly one (ret . \"str\") event on the producer's slot-0 term, got " ++ al_str(Evs));
            false -> case al_truthy(al_car(Rc)) of
                true -> "check mode accepted an unjustified forwarded slot re-check";
                false -> case (not al_truthy(xan_str_contains_p(al_str(al_cdr(Rc)), "runtime check"))) of
                    true -> ("check mode rejected the forwarded slot for another reason: " ++ al_str(al_cdr(Rc)));
                    false -> case (not al_truthy(al_car(Rj))) of
                        true -> ("the bind form's slot event did not justify the forwarded re-check: " ++ al_str(al_cdr(Rj)));
                        false -> case al_truthy(al_car(Ru)) of
                            true -> "an unguarded return accepted a forwarded unvalidated slot";
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Test 23 (rev-1 R34): three more contract-mode and trap-model gaps, each verified OK before although it is unsound at
%% runtime (live-verified at -O1/-O2/GC64K/alien-eval/a64, see tests/regress/sol4_r22_*.aln). A self-recursive, 5-deep or
%% otherwise opaque call inside a contract kept a validated result kind, so a (? i64) narrowing assumed fix61, a tuple
%% vec-len assumed the length and a guarded callee skipped the contract guard check (CRIT-1); a polymorphic parameter with
%% a concrete outer type, guarded at runtime, skipped that check (HIGH-1); a constructor call on a validated x made every
%% term a requires equality equated with x "integer-known" in --equiv-orig, and a check that merely re-reads x out of such a
%% constructor (it can never trap) counted as a trap event that justified one on such a term (HIGH-2). A guarded lambda
%% forwarding an opaque (values ...) now logs its slot guards like an explicit (values ...) (LOW-1). Each fails closed for
%% its intended reason.
% !caps: !io
xan_st_r34_contract_equiv() ->
    BigOk = "(if (<= (+ (vec-get-or v 0 0) 0) 1152921504606846975) 1 0)",
    Id64 = "(def id64 ((x i64)) -> i64 x) ",
    Frec = (Id64 ++ "(def f ((v (vec i64)) (n i64)) -> (? i64) (requires (>= n 0)) (decreases n) " ++ "(if (= n 0) (id64 (vec-get-or v 0 0)) (f v (- n 1)))) "),
    Deep = (Id64 ++ "(def d5 ((v (vec i64))) -> (? i64) (id64 (vec-get-or v 0 0))) " ++ "(def d4 ((v (vec i64))) -> (? i64) (d5 v)) (def d3 ((v (vec i64))) -> (? i64) (d4 v)) " ++ "(def d2 ((v (vec i64))) -> (? i64) (d3 v)) (def d1 ((v (vec i64))) -> (? i64) (d2 v)) "),
    KHd = "(def k ((v (vec i64)) (n i64)) -> i64 (requires (and (>= n 0) ",
    KTl = (")) (decreases n) (ensures (= result 1)) (if (= n 0) " ++ BigOk ++ " (k v (- n 1))))"),
    Kfail = "could not prove ensures in k",
    Cg = "Contract calls ",
    Pdecl = ("(struct (G a) (v a) (n i64)) (def (h-list a) ((xs (list a))) -> i64 0) " ++ "(def (h-g a) ((g (G a))) -> i64 0) (def (h-vec a) ((v (vec a))) -> i64 0) " ++ "(def (h-map k v) ((m (map k v))) -> i64 0) (def (h-pair a b) ((p (pair a b))) -> i64 0) " ++ "(def (h-fn a b) ((f (fn (a) b))) -> i64 0) (def (h-any a) ((x a)) -> i64 0) "),
    Bad = [
        al_cons((Frec ++ KHd ++ "(let ((o (f v 0))) (and (not (null o)) (= o (+ (vec-get-or v 0 0) 0))))" ++ KTl), Kfail),
        al_cons((Deep ++ KHd ++ "(let ((o (d1 v))) (and (not (null o)) (= o (+ (vec-get-or v 0 0) 0))))" ++ KTl), Kfail),
        al_cons((Frec ++ "(def unwrap0 ((o (? i64))) -> i64 (if (null o) 0 o)) " ++ KHd ++ "(= (unwrap0 (f v 0)) (+ (vec-get-or v 0 0) 0))" ++ KTl), "Type mismatch in call to unwrap0"),
        al_cons((Id64 ++ "(def f ((v (vec i64)) (n i64)) -> (tuple i64 i64) (requires (>= n 0)) (decreases n) " ++ "(if (= n 0) (vec (id64 (vec-get-or v 0 0)) 0) (f v (- n 1)))) " ++ "(def k ((v (vec i64)) (w (vec i64)) (n i64)) -> i64 " ++ "(requires (and (>= n 0) (= (vec-len (f v 0)) (vec-len w)))) (decreases n) (ensures (= result 1)) " ++ "(if (= n 0) (if (= (vec-len w) 2) 1 0) (k v w (- n 1))))"), "vec-len unsupported on type (utd"),
        al_cons(("(struct bx (a i64) (s str)) " ++ Id64 ++ "(def f ((v (vec i64)) (n i64)) -> bx (requires (>= n 0)) (decreases n) " ++ "(if (= n 0) (make-bx (id64 (vec-get-or v 0 0)) \"s\") (f v (- n 1)))) " ++ "(def use-bx ((p bx)) -> i64 (bx-a p)) " ++ KHd ++ "(= (use-bx (f v 0)) (+ (vec-get-or v 0 0) 0))" ++ KTl), (Cg ++ "use-bx ")),
        al_cons((Pdecl ++ "(def r ((v (vec (list i64)))) -> i64 (requires (= (h-list (vec-get-or v 0 nil)) 0)) 0)"), (Cg ++ "h-list ")),
        al_cons((Pdecl ++ "(def r ((v (vec (G i64)))) -> i64 (requires (= (h-g (vec-get-or v 0 (make-G 1 2))) 0)) 0)"), (Cg ++ "h-g ")),
        al_cons((Pdecl ++ "(def r ((xs (list (vec i64))) (d (vec i64))) -> i64 (requires (= (h-vec (list-head-or xs d)) 0)) 0)"), (Cg ++ "h-vec ")),
        al_cons((Pdecl ++ "(def r ((xs (list (map i64 i64))) (d (map i64 i64))) -> i64 " ++ "(requires (= (h-map (list-head-or xs d)) 0)) 0)"), (Cg ++ "h-map ")),
        al_cons((Pdecl ++ "(def r ((xs (list (pair i64 i64))) (d (pair i64 i64))) -> i64 " ++ "(requires (= (h-pair (list-head-or xs d)) 0)) 0)"), (Cg ++ "h-pair ")),
        al_cons((Pdecl ++ "(def r ((xs (list (fn (i64) i64))) (d (fn (i64) i64))) -> i64 " ++ "(requires (= (h-fn (list-head-or xs d)) 0)) 0)"), (Cg ++ "h-fn "))
    ],
    Good = [
        ("(def s ((n i64)) -> i64 (requires (and (>= n 0) (<= n 100))) (decreases n) " ++ "(ensures (and (>= result 0) (<= result n))) (if (= n 0) 0 (+ 1 (s (- n 1))))) " ++ "(def u ((n i64)) -> i64 (requires (and (>= n 0) (<= n 100))) (ensures (and (= result (s n)) (>= result 0))) (s n))"),
        ("(def fo ((v (vec i64)) (n i64)) -> (? i64) (requires (>= n 0)) (decreases n) (if (= n 0) nil (fo v (- n 1)))) " ++ "(def w ((v (vec i64))) -> i64 (requires (null (fo v 0))) (ensures (= result 1)) 1) " ++ "(def even ((n i64)) -> bool (requires (>= n 0)) (decreases n) (if (= n 0) t (if (= n 1) nil (even (- n 2))))) " ++ "(def ev2 ((n i64)) -> i64 (requires (and (>= n 0) (even n))) (ensures (>= result 0)) n)"),
        (Pdecl ++ "(def r ((xs (list i64)) (vs (list (vec i64))) (d (vec i64))) -> i64 " ++ "(requires (and (= (h-any (list-head-or xs 0)) 0) (= (h-list xs) 0) (= (h-vec d) 0))) 0)")
    ],
    EqvDecls = "(data Sm (S0) (S1 (v i64))) (struct bx (a i64) (s str)) (struct (G a) (v a) (n i64))",
    Rq = "(requires (= x (+ (vec-get-or v 0 0) 0))) ",
    RqLe = "(requires (and (<= x (+ (vec-get-or v 0 0) 0)) (<= (+ (vec-get-or v 0 0) 0) x))) ",
    RqM = "(requires (match m ((S1 q) (= q x)) ((S0) nil))) ",
    Fxv = "(def f ((x i64) (v (vec i64))) -> i64 ",
    Rci = "runtime check (int)",
    EqvBad = [
        [
            (Fxv ++ Rq ++ "(let ((w (S1 x)) (e (vec-get-or v 0 0))) (- (+ e 1) e)))"),
            (Fxv ++ Rq ++ "(let ((w (S1 x))) 1))"),
            Rci
        ],
        [
            (Fxv ++ Rq ++ "(let ((w (make-G 1 x))) (vec-get-or v 0 0)))"),
            (Fxv ++ Rq ++ "(let ((w (make-G 1 x))) x))"),
            "runtime check (fix)"
        ],
        [
            (Fxv ++ RqLe ++ "(let ((w (S1 x)) (e (vec-get-or v 0 0))) (- (+ e 1) e)))"),
            (Fxv ++ RqLe ++ "(let ((w (S1 x))) 1))"),
            Rci
        ],
        [
            (Fxv ++ "(requires (= x (vec-get-or v 0 0))) (let ((w (make-bx x \"s\")) (e (vec-get-or v 0 0))) (- (+ e 1) e)))"),
            (Fxv ++ "(requires (= x (vec-get-or v 0 0))) (let ((w (make-bx x \"s\"))) 1))"),
            Rci
        ],
        [
            ("(def f ((x i64) (m Sm)) -> i64 " ++ RqM ++ "(let ((w (S1 x))) (match m ((S1 q) (- (+ q 1) q)) ((S0) 1))))"),
            ("(def f ((x i64) (m Sm)) -> i64 " ++ RqM ++ "(let ((w (S1 x))) (match m ((S1 q) 1) ((S0) 1))))"),
            Rci
        ],
        [
            (Fxv ++ Rq ++ "(let ((e (vec-get-or v 0 0))) (- (+ e 1) e)))"),
            (Fxv ++ Rq ++ "(- (+ (G-v (make-G x 0)) 1) x))"),
            Rci
        ],
        [
            (Fxv ++ Rq ++ "(let ((e (vec-get-or v 0 0))) (- (+ e 1) e)))"),
            (Fxv ++ Rq ++ "(match (S1 x) ((S1 q) (- (+ q 1) x)) ((S0) 1)))"),
            Rci
        ],
        [(Fxv ++ Rq ++ "(vec-get-or v 0 0))"), (Fxv ++ Rq ++ "(G-v (make-G x 0)))"), "runtime check (fix)"]
    ],
    EqvGood = [
        al_cons((Fxv ++ Rq ++ "(match (S1 x) ((S1 q) (+ q 0)) ((S0) 0)))"), (Fxv ++ Rq ++ "x)")),
        al_cons("(def f ((x i64)) -> i64 (requires (< x 100)) (+ (G-v (make-G x 0)) 0))", "(def f ((x i64)) -> i64 (requires (< x 100)) x)"),
        al_cons("(def f ((x i64)) -> i64 (requires (< x 100)) (+ (G-v (G-with-v (make-G 0 0) x)) 0))", "(def f ((x i64)) -> i64 (requires (< x 100)) (let ((w (S1 x))) x))"),
        al_cons("(def f ((x i64)) -> i64 (requires (< x 100)) (match (S1 x) ((S1 q) (mod (+ q q) 9)) ((S0) 1)))", "(def f ((x i64)) -> i64 (requires (< x 100)) (match (S1 x) ((S1 r) (+ (mod (+ r r) 9) 0)) ((S0) 1)))"),
        al_cons("(def f ((x i64)) -> i64 (requires (< x 100)) (G-v (make-G x 0)))", "(def f ((x i64)) -> i64 (requires (< x 100)) x)")
    ],
    Bfail = xan_st_rejected_why(Bad),
    Gr = xan_st_all_rejected_not(Good, 0),
    Efail = xan_st_eqv_rejected_why(EqvDecls, EqvBad),
    Egfail = xan_st_eqv_first_fail(EqvDecls, EqvGood),
    Ifail = xan_st_int_ok_readbacks(),
    Vfail = xan_st_values_forward_events(),
    Ok = case (Bfail =:= nil orelse Bfail =:= []) of
        true ->
            case al_truthy(al_car(Gr)) of
                true ->
                    ((Efail =:= nil orelse Efail =:= []) andalso
                        (Egfail =:= nil orelse Egfail =:= []) andalso
                        (Ifail =:= nil orelse Ifail =:= []) andalso
                        (Vfail =:= nil orelse Vfail =:= []));
                false -> nil
            end;
        false -> nil
    end,
    xan_st_report(
        "r34-contract-equiv",
        Ok,
        case al_truthy(Ok) of
            true -> ("contract call/param leaks rejected=" ++ al_str(xan_proper_list_len(Bad)) ++ "/" ++ al_str(xan_proper_list_len(Bad)) ++ " int-ok requires-equality justifications rejected=" ++ al_str(xan_proper_list_len(EqvBad)) ++ "/" ++ al_str(xan_proper_list_len(EqvBad)) ++ " int-ok read-backs=ok values-forward slot events=ok" ++ " valid contracts verified=" ++ al_str(xan_proper_list_len(Good)) ++ "/" ++ al_str(xan_proper_list_len(Good)) ++ " valid equivalences proved=" ++ al_str(xan_proper_list_len(EqvGood)) ++ "/" ++ al_str(xan_proper_list_len(EqvGood)));
            false -> case (not (Bfail =:= nil orelse Bfail =:= [])) of
                true -> Bfail;
                false -> case (not al_truthy(al_car(Gr))) of
                    true -> ("valid contract suite failed: " ++ al_str(al_cdr(Gr)));
                    false -> case (not (Efail =:= nil orelse Efail =:= [])) of
                        true -> Efail;
                        false -> case (not (Egfail =:= nil orelse Egfail =:= [])) of
                            true -> ("valid equivalence failed: " ++ Egfail);
                            false -> case (not (Ifail =:= nil orelse Ifail =:= [])) of
                                true -> Ifail;
                                false -> Vfail
                            end
                        end
                    end
                end
            end
        end
    ).

%% Test 26 (Wave-T11): the exact unbounded `int`, the numeric `num` union, module-scoped traits and impls,
%% and traits v2 (`:super` supertraits, default methods and parameterized impls monomorphized on demand).
%% Every positive carries real kernel certificates,
%% every negative fails closed for its own stated reason, and the equivalence checker still sees through the
%% lowered impls. The headline obligations are that `int` carries no fix61 range (so `fx` ops on one are
%% refused and a 2^62 literal is a fine `int` but never an `i64`), that nothing narrows back out of `int` or
%% `num` without a proof, and that a module's trait is private unless the module exports it.
% !caps: (!io !try)
xan_st_t11_int_num_modtraits_v2() ->
    Eqtr = ("(trait (Eqv a) (eqp ((x a) (y a)) -> bool))" ++ " (impl (Eqv i64) (def eqp ((x i64) (y i64)) -> bool (= x y)))"),
    Ordtr = ("(trait (Ordr a) :super (Eqv a)" ++ " (cmp ((x a) (y a)) -> i64 (ensures (and (>= result -1) (<= result 1))))" ++ " (def le ((x a) (y a)) -> bool (<= (cmp x y) 0)))"),
    Ordim = ("(impl (Ordr i64)" ++ " (def cmp ((x i64) (y i64)) -> i64 (cond ((fx< x y) -1) ((fx> x y) 1) (t 0))))"),
    Modtr = ("(module m (export f)" ++ " (trait (Ordr a) (cmp ((x a) (y a)) -> i64))" ++ " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0))" ++ " (def f ((x i64)) -> i64 (cmp x x)))"),
    Ptr = ("(trait (Ordr a) (cmp ((x a) (y a)) -> i64))" ++ " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0))"),
    Pim = (" (impl ((a Ordr)) (Ordr (list a))" ++ "  (def cmp ((x (list a)) (y (list a))) -> i64 (if (null x) 0 1)))"),
    Deepty = "(list (list (list (list (list (list (list (list (list (list (list (list (list (list (list (list (list (list i64))))))))))))))))))",
    Good = (xan_st_t11_good_core(Eqtr, Ordtr, Ordim, Modtr, Ptr, Pim) ++ xan_st_t11_good_containers(Eqtr, Ptr, Pim)),
    Bad = (xan_st_t11_bad_core(Eqtr, Ordtr, Modtr, Ptr, Pim, Deepty) ++ xan_st_t11_bad_redteam(Ptr, Pim)),
    Gr = xan_st_all_rejected_not(Good, 0),
    Br = xan_st_all_rejected(Bad, 0),
    Cnt = xan_verify_source((Eqtr ++ Ordtr ++ Ordim ++ " (def (same (a Ordr)) ((x a) (y a)) -> bool (eqp x y))" ++ " (def usesame ((p i64)) -> bool (same p p))" ++ " (def usele ((p i64) (q i64)) -> bool (le p q))")),
    Eq1 = xan_verify_opt_equiv("(def f ((x int)) -> int (+ x 0))", "(def f ((x int)) -> int x)"),
    Eq2 = xan_verify_opt_equiv(
        (Modtr ++ " (import m) (def h ((p i64)) -> i64 (+ (m/f p) 0))"),
        (Modtr ++ " (import m) (def h ((p i64)) -> i64 (m/f p))")
    ),
    Eq3 = xan_verify_opt_equiv(
        (Eqtr ++ Ordtr ++ Ordim ++ " (def h ((p i64) (q i64)) -> bool (le p q))"),
        (Eqtr ++ Ordtr ++ Ordim ++ " (def h ((p i64) (q i64)) -> bool (le p q))")
    ),
    Eqb1 = xan_verify_opt_equiv("(def f ((x int)) -> int (+ x 0))", "(def f ((x int)) -> int (+ x 1))"),
    Eqb2 = xan_verify_opt_equiv(
        (Eqtr ++ Ordtr ++ Ordim ++ " (def h ((p i64) (q i64)) -> bool (le p q))"),
        (Eqtr ++ "(trait (Ordr a) :super (Eqv a)" ++ " (cmp ((x a) (y a)) -> i64 (ensures (and (>= result -1) (<= result 1))))" ++ " (def le ((x a) (y a)) -> bool (< (cmp x y) 0)))" ++ Ordim ++ " (def h ((p i64) (q i64)) -> bool (le p q))")
    ),
    Eqb3 = xan_verify_opt_equiv(
        (Modtr ++ " (import m) (def h ((p i64)) -> i64 (m/f p))"),
        ("(module m (export f)" ++ " (trait (Ordr a) (cmp ((x a) (y a)) -> i64))" ++ " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 1))" ++ " (def f ((x i64)) -> i64 (cmp x x)))" ++ " (import m) (def h ((p i64)) -> i64 (m/f p))")
    ),
    Ok = case al_truthy(al_car(Gr)) of
        true ->
            case al_truthy(al_car(Br)) of
                true ->
                    case al_truthy(al_car(Cnt)) of
                        true ->
                            case al_truthy(al_car(Eq1)) of
                                true ->
                                    case al_truthy(al_car(Eq2)) of
                                        true ->
                                            case al_truthy(al_car(Eq3)) of
                                                true ->
                                                    (al_null(al_car(Eqb1)) andalso al_null(al_car(Eqb2)) andalso al_null(al_car(Eqb3)));
                                                false -> nil
                                            end;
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
    xan_st_report(
        "t11-int-num-modtraits-v2",
        Ok,
        case (not al_truthy(al_car(Gr))) of
            true -> ("positive suite failed: " ++ al_str(al_cdr(Gr)));
            false -> case (not al_truthy(al_car(Br))) of
                true -> ("negative suite failed: " ++ al_str(al_cdr(Br)));
                false -> case (not al_truthy(al_car(Cnt))) of
                    true -> ("counted positive failed: " ++ al_str(al_cdr(Cnt)));
                    false -> case (not al_truthy(al_car(Eq1))) of
                        true -> ("int equivalence failed: " ++ al_str(al_cdr(Eq1)));
                        false -> case (not al_truthy(al_car(Eq2))) of
                            true -> ("module-trait equivalence failed: " ++ al_str(al_cdr(Eq2)));
                            false -> case (not al_truthy(al_car(Eq3))) of
                                true -> ("default-method equivalence failed: " ++ al_str(al_cdr(Eq3)));
                                false -> case al_truthy(al_car(Eqb1)) of
                                    true -> "a drifted exact-int body was accepted as equivalent";
                                    false -> case al_truthy(al_car(Eqb2)) of
                                        true -> "a drifted default-method body was accepted as equivalent";
                                        false -> case al_truthy(al_car(Eqb3)) of
                                            true -> "a drifted module impl was accepted as equivalent";
                                            false -> ("positive=" ++ al_str(al_cdr(Gr)) ++ " rejected=" ++ al_str(al_cdr(Br)) ++ "/" ++ al_str(al_cdr(Br)) ++ " defuns=" ++ al_str(al_at(al_cdr(Cnt), 0)) ++ " vcs=" ++ al_str(al_at(al_cdr(Cnt), 3)) ++ " kernel_certs=" ++ al_str(al_at(al_cdr(Cnt), 4)) ++ " equiv_valid=3/3 equiv_bad_rejected=3/3")
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    ).

%% Wave-T11 positives, part 1: exact `int` arithmetic and widening, traits at `int`, module-scoped traits and
%% impls, `:super` bounds, default methods, and the first parameterized-impl monomorphizations.
% local
xan_st_t11_good_core(Eqtr, Ordtr, Ordim, Modtr, Ptr, Pim) ->
    [
        "(def sq ((x int)) -> int (ensures (= result (* x x))) (* x x))",
        "(def addx ((x int) (y int)) -> int (+ x y))",
        "(def big () -> int 4611686018427387904)",
        "(def pos ((x int)) -> bool (> x 0))",
        "(def m0 ((x int)) -> int (match x (0 1) (_ (* x 2))))",
        "(def wid ((x i64)) -> int x)",
        "(def widn ((x i64)) -> num x)",
        "(def widi ((x int)) -> num x)",
        "(def keeps ((x i64)) -> int (requires (and (>= x 0) (<= x 10))) (fx+ x 1))",
        "(def passn ((x num)) -> num x)",
        "(def opti ((x (? int))) -> int (if (null x) 0 x))",
        "(struct Rec (v int) (n i64)) (def getv ((r Rec)) -> int (Rec-v r))",
        ("(trait (Tg c) (tg ((x c)) -> i64))" ++ " (impl (Tg int) (def tg ((x int)) -> i64 (cond ((< x 0) -1) (t 1))))" ++ " (def useit ((p int)) -> i64 (tg p))"),
        Modtr,
        ("(trait (Ordr a) (cmp ((x a) (y a)) -> i64))" ++ " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0))" ++ " (module m (export g) (def g ((x i64)) -> i64 (cmp x x)))"),
        ("(module m (export f)" ++ " (trait (Ordr a) (cmp ((x a) (y a)) -> i64))" ++ " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0))" ++ " (def- (mx (a Ordr)) ((x a) (y a)) -> a (if (>= (cmp x y) 0) x y))" ++ " (def f ((x i64)) -> i64 (mx x x)))"),
        ("(module m (export Ordr cmp)" ++ " (trait (Ordr a) (cmp ((x a) (y a)) -> i64))" ++ " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0)))" ++ " (module n (import m) (export h) (def h ((x i64)) -> i64 (cmp x x)))"),
        (Eqtr ++ Ordtr ++ Ordim ++ " (def (same (a Ordr)) ((x a) (y a)) -> bool (eqp x y))" ++ " (def usesame ((p i64)) -> bool (same p p))"),
        (Eqtr ++ Ordtr ++ Ordim ++ " (def usele ((p i64) (q i64)) -> bool (le p q))"),
        (Eqtr ++ Ordtr ++ " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0) (def le ((x i64) (y i64)) -> bool t))" ++ " (def usele ((p i64) (q i64)) -> bool (le p q))"),
        ("(module m (export f)" ++ " (trait (Eqv a) (eqp ((x a) (y a)) -> bool))" ++ " (trait (Ordr a) :super (Eqv a) (cmp ((x a) (y a)) -> i64)" ++ "   (def ne ((x a) (y a)) -> bool (not (eqp x y))))" ++ " (impl (Eqv i64) (def eqp ((x i64) (y i64)) -> bool (= x y)))" ++ " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0))" ++ " (def f ((p i64) (q i64)) -> bool (ne p q)))"),
        (Eqtr ++ "(trait (Ordr a) :super ((Eqv a)) (cmp ((x a) (y a)) -> i64))" ++ " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0))" ++ " (def (same (a Ordr)) ((x a) (y a)) -> bool (eqp x y))" ++ " (def usesame ((p i64)) -> bool (same p p))"),
        (Ptr ++ " (impl (Ordr (list i64)) (def cmp ((x (list i64)) (y (list i64))) -> i64 0))" ++ " (def h ((xs (list i64))) -> i64 (cmp xs xs))"),
        (Ptr ++ Pim ++ " (def h ((xs (list i64))) -> i64 (cmp xs xs))"),
        (Ptr ++ Pim ++ " (def h ((xs (list (list i64)))) -> i64 (cmp xs xs))"),
        (Ptr ++ Pim ++ " (def h ((xs (list i64)) (n i64)) -> i64 (+ (cmp xs xs) (cmp n n)))"),
        (Ptr ++ " (impl (Ordr str) (def cmp ((x str) (y str)) -> i64 0))" ++ " (impl ((a Ordr) (b Ordr)) (Ordr (pair a b))" ++ "  (def cmp ((x (pair a b)) (y (pair a b))) -> i64 7))" ++ " (def h ((p (pair i64 str))) -> i64 (cmp p p))"),
        ("(struct Score (tag str) (pts i64))" ++ " (trait (Ordr a) (cmp ((x a) (y a)) -> i64" ++ "   (ensures (and (>= result -1) (<= result 1)))))" ++ " (impl (Ordr Score) (def cmp ((x Score) (y Score)) -> i64 0))" ++ " (impl ((a Ordr)) (Ordr (list a))" ++ "  (def cmp ((x (list a)) (y (list a))) -> i64 (if (null x) 0 1)))" ++ " (def h ((xs (list Score))) -> i64 (cmp xs xs))"),
        ("(trait (Ordr a) (cmp ((x a) (y a)) -> i64))" ++ " (impl (Ordr int)" ++ "  (def cmp ((x int) (y int)) -> i64 (cond ((< x y) -1) ((> x y) 1) (t 0))))" ++ Pim ++ " (def h ((xs (list int))) -> i64 (cmp xs xs))")
    ].

%% Wave-T11 positives, part 2: constrained generics at container instances, supertrait chains over parameterized
%% impls, and the red-team and review-finding programs that must still verify.
% local
xan_st_t11_good_containers(Eqtr, Ptr, Pim) ->
    [
        (Ptr ++ Pim ++ " (def (mx (c Ordr)) ((x c) (y c)) -> i64 (cmp x y))" ++ " (def h ((xs (list i64))) -> i64 (mx xs xs))"),
        ("(module m (export f)" ++ " (trait (Ordr a) (cmp ((x a) (y a)) -> i64))" ++ " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0))" ++ " (impl ((a Ordr)) (Ordr (list a))" ++ "  (def cmp ((x (list a)) (y (list a))) -> i64 (if (null x) 0 1)))" ++ " (def f ((xs (list i64))) -> i64 (cmp xs xs)))"),
        (Eqtr ++ "(trait (Ordr a) :super (Eqv a) (cmp ((x a) (y a)) -> i64))" ++ " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0))" ++ " (impl ((a Eqv)) (Eqv (list a))" ++ "  (def eqp ((x (list a)) (y (list a))) -> bool (null x)))" ++ Pim ++ " (def h ((xs (list i64))) -> i64 (cmp xs xs))"),
        "(def f ((x int)) -> int (+ x x)) (def g ((x i64) (y int)) -> int (+ x y))",
        ("(trait (Ordr a) (cmp ((x a) (y a)) -> i64)" ++ "  (def le ((x a) (y a)) -> bool (<= (cmp x y) 0)))" ++ " (impl (Ordr (list i64))" ++ "  (def cmp ((x (list i64)) (y (list i64))) -> i64 0))" ++ " (def h ((xs (list i64))) -> bool (le xs xs))"),
        (Ptr ++ " (module m (export f)" ++ "  (def (f (a Ordr)) ((x a) (y a)) -> i64 (cmp x y)))"),
        ("(module m (export Ordr cmp)" ++ " (trait (Ordr a) (cmp ((x a) (y a)) -> i64))" ++ " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0)))" ++ " (import m) (struct Bx (w i64))" ++ " (impl (m/Ordr Bx) (def cmp ((x Bx) (y Bx)) -> i64 0))" ++ " (def h ((b Bx)) -> i64 (cmp b b))"),
        ("(module m (export Ordr)" ++ " (trait (Ordr a) (cmp ((x a) (y a)) -> i64))" ++ " (impl (Ordr i64)" ++ "  (def cmp ((x i64) (y i64)) -> i64 (cond ((fx< x y) -1) ((fx> x y) 1) (t 0)))))" ++ " (import m) (def h ((p i64)) -> i64 (cmp p p))"),
        ("(trait (Dbl a) (sq ((x a)) -> a))" ++ " (impl (Dbl int) (def sq ((x int)) -> int (* x x)))" ++ " (def main () -> int (sq 1000000000000000000000000))"),
        "(def f ((x int)) -> i64 (if (fixnump x) (fx+ x 0) 0))",
        "(def f ((x num)) -> i64 (if (fixnump x) (fx+ x 0) 0))",
        "(def f ((x int)) -> bool (fixnump x))",
        "(def f ((x int)) -> i64 (if (and (fixnump x) (fx> x 0)) (fx- x 1) 0))",
        "(def f ((x int)) -> (i64 (>= result 0)) (if (fixnump x) (if (fx>= x 0) x 0) 0))",
        ("(trait (Ab a) (v ((x a)) -> i64)" ++ " (def absv ((x a)) -> (i64 (>= result 0))" ++ "  (let ((n (v x))) (if (fx>= n 0) n 0))))" ++ " (impl (Ab i64) (def v ((x i64)) -> i64 x))" ++ " (def g ((p i64)) -> i64 (absv p))"),
        ("(trait (Sc a) (sc ((x a)) -> (i64 (>= result 0))))" ++ " (impl (Sc i64) (def sc ((x i64)) -> (i64 (>= result 0)) 1))" ++ " (def g ((p i64)) -> i64 (sc p))"),
        ("(trait (Sc a) (sc ((x a) (y i64)) -> i64))" ++ " (impl (Sc i64)" ++ "  (def sc ((x i64 (and (>= x 0) (<= x 10))) (y i64 (and (> y 0) (< y 10)))) -> i64 (fx+ x y)))" ++ " (def g ((p i64)) -> i64 (requires (and (>= p 0) (<= p 10))) (sc p 1))"),
        "(struct Num (v int)) (def f ((n Num)) -> int (Num-v n))",
        "(type Num i64) (def f ((n Num)) -> i64 n)",
        "(data Num (Small (v i64)) (Big (v int))) (def f ((n Num)) -> i64 (match n ((Small v) 0) ((Big v) 1)))",
        ("(trait (Num a) (nv ((x a)) -> i64))" ++ " (impl (Num i64) (def nv ((x i64)) -> i64 x))" ++ " (def g ((p i64)) -> i64 (nv p))"),
        "(def f ((x num)) -> num x)"
    ].

%% Wave-T11 negatives, part 1: fixnum-only operators and narrowing out of `int`/`num`, unmodelled `num` and `f64`
%% impl types, module trait privacy, supertrait and default-method obligations, and parameterized-impl errors.
% local
xan_st_t11_bad_core(Eqtr, Ordtr, Modtr, Ptr, Pim, Deepty) ->
    [
        "(def f ((x int)) -> int (fx+ x 1))",
        "(def f ((x int) (y int)) -> int (fx* x y))",
        "(def f ((x int) (y int)) -> bool (fx< x y))",
        "(def f ((x int)) -> int (fxshl x 2))",
        "(def f ((x int)) -> i64 x)",
        "(def f ((x num)) -> i64 x)",
        "(def f ((x num)) -> int x)",
        "(def f ((x int)) -> i64 (requires (and (>= x 0) (<= x 10))) x)",
        "(def big () -> i64 4611686018427387904)",
        "(def f ((v (vec i64)) (i int)) -> i64 (requires (and (>= i 0) (< i (len v)))) (vec-ref v i))",
        "(def f ((x num) (y num)) -> num (+ x y))",
        "(def f ((x num) (y num)) -> bool (< x y))",
        "(def f ((x num) (y num)) -> bool (= x y))",
        "(def f ((x (or i64 int))) -> int (+ x 0))",
        "(trait (Tg c) (tg ((x c)) -> i64)) (impl (Tg num) (def tg ((x num)) -> i64 0))",
        "(trait (Tg c) (tg ((x c)) -> i64)) (impl (Tg f64) (def tg ((x f64)) -> i64 0))",
        (Modtr ++ " (module n (export g) (def g ((x i64)) -> i64 (cmp x x)))"),
        ("(module m (export f) (trait (Int a) (cm ((x a)) -> i64))" ++ " (impl (Int i64) (def cm ((x i64)) -> i64 0)) (def f ((x i64)) -> i64 (cm x)))"),
        ("(module m (export f)" ++ " (trait (Ordr a) (cmp ((x a) (y a)) -> i64) (eqp ((x a) (y a)) -> bool))" ++ " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0))" ++ " (def f ((x i64)) -> i64 (cmp x x)))"),
        "(trait (Ordr a) :super (Nope a) (cmp ((x a) (y a)) -> i64))",
        "(trait (Ordr a) :super (Ordr a) (cmp ((x a) (y a)) -> i64))",
        (Eqtr ++ "(trait (Ordr a) :super (Eqv b) (cmp ((x a) (y a)) -> i64))"),
        (Eqtr ++ "(trait (Ordr a) :super ((Eqv a) (Eqv a)) (cmp ((x a) (y a)) -> i64))"),
        ("(trait (Eqv a) (eqp ((x a) (y a)) -> bool))" ++ " (trait (Ordr a) :super (Eqv a) (cmp ((x a) (y a)) -> i64))" ++ " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0))" ++ " (def u ((p i64)) -> i64 (cmp p p))"),
        ("(trait (Ordr a) (cmp ((x a) (y a)) -> i64" ++ "   (ensures (and (>= result -1) (<= result 1))))" ++ "  (def dbl ((x a) (y a)) -> i64 (ensures (>= result 0)) (cmp x y)))" ++ " (impl (Ordr i64)" ++ "  (def cmp ((x i64) (y i64)) -> i64 (cond ((fx< x y) -1) ((fx> x y) 1) (t 0))))"),
        (Eqtr ++ "(trait (Ordr a) :super (Eqv a) (cmp ((x a) (y a)) -> i64)" ++ "  (shw ((x a)) -> str))" ++ " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0))"),
        (Eqtr ++ Ordtr ++ " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0)" ++ "  (def zz ((x i64) (y i64)) -> bool t))"),
        ("(trait (Ordr a) (cmp ((x a) (y a)) -> i64))" ++ Pim ++ " (def h ((xs (list str))) -> i64 (cmp xs xs))"),
        (Ptr ++ Pim ++ " (impl ((b Ordr)) (Ordr (list b)) (def cmp ((x (list b)) (y (list b))) -> i64 1))"),
        (Ptr ++ Pim ++ " (def h ((xs " ++ Deepty ++ ")) -> i64 (cmp xs xs))"),
        (Eqtr ++ "(trait (Ordr a) :super (Eqv a) (cmp ((x a) (y a)) -> i64))" ++ " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0))" ++ Pim ++ " (def h ((xs (list i64))) -> i64 (cmp xs xs))"),
        (Ptr ++ " (impl ((a Ordr)) (Ordr (list a))" ++ "  (def cmp ((x (list a)) (y (list a))) -> i64 (ensures (>= result 1)) 0))" ++ " (def h ((xs (list i64))) -> i64 (cmp xs xs))"),
        (Ptr ++ " (impl ((a Ordr)) (Ordr a) (def cmp ((x a) (y a)) -> i64 0))"),
        (Ptr ++ " (impl ((a Ordr) (b Ordr)) (Ordr (list a))" ++ "  (def cmp ((x (list a)) (y (list a))) -> i64 0))"),
        (Ptr ++ " (impl ((a Ordr)) (Ordr (list a))" ++ "  (def cmp ((x (list a)) (y (list a))) -> str !io 0))" ++ " (def h ((n i64)) -> i64 n)"),
        (Ptr ++ " (impl ((a Ordr)) (Ordr (list a))" ++ "  (def zzz ((x (list a)) (y (list a))) -> i64 0))" ++ " (def h ((n i64)) -> i64 n)"),
        ("(trait (Ordr a) (cmp ((x a) (y a)) -> i64) (shw ((x a)) -> str))" ++ " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0)" ++ "  (def shw ((x i64)) -> str \"i\"))" ++ " (impl ((a Ordr)) (Ordr (list a))" ++ "  (def cmp ((x (list a)) (y (list a))) -> i64 0))" ++ " (def h ((n i64)) -> i64 n)")
    ].

%% Wave-T11 negatives, part 2: the red-team regressions and adversarial-review findings, each a verified-OK false
%% pass before this wave, which must now fail closed.
% local
xan_st_t11_bad_redteam(Ptr, Pim) ->
    [
        "(data Bxx (Mkx (v int))) (def f ((b Bxx)) -> i64 (match b ((Mkx v) (+ v v))))",
        "(def f ((x int)) -> i64 (let (((y i64) (+ x 0))) y))",
        "(struct ISx (n i64) (s str)) (def f ((x int)) -> ISx (make-ISx (+ x x) \"a\"))",
        ("(def (id-rec a) ((n i64) (x a)) -> a (requires (>= n 0)) (decreases n)" ++ "  (if (= n 0) x (id-rec (- n 1) x)))" ++ " (def f ((x int)) -> i64 (ensures (<= result 1152921504606846975))" ++ "  (+ (id-rec 0 x) (id-rec 0 x)))"),
        ("(trait (Tgx a) (tgx ((x a)) -> i64))" ++ " (impl (Tgx int) (def tgx ((x int)) -> i64 1))" ++ " (impl (Tgx integer) (def tgx ((x integer)) -> i64 2))" ++ " (def f ((x int)) -> i64 (ensures (= result 3)) (+ (tgx x) (tgx x)))"),
        "(def f ((x i64)) -> i64 (let (((y num) x)) (fx+ y 0)))",
        "(def f ((x i64)) -> i64 (bind ((y num)) (values x) (fx+ y 0)))",
        "(def f ((x i64)) -> i64 (let (((y int) x)) (fx+ y 0)))",
        ("(module m (export f)" ++ " (trait (Sec a) (sec ((x a)) -> i64))" ++ " (impl (Sec i64) (def sec ((x i64)) -> i64 42))" ++ " (def f ((x i64)) -> i64 (sec x)))" ++ " (def g ((s i64)) -> i64 (m__sec s))"),
        (Ptr ++ " (impl (Ordr (list i64))" ++ "  (def cmp ((x (list i64)) (y (list i64))) -> i64 1))" ++ Pim ++ " (def h ((xs (list i64))) -> i64 (cmp xs xs))"),
        ("(module m (export Ordr cmp)" ++ " (trait (Ordr a) (cmp ((x a) (y a)) -> i64))" ++ " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0)))" ++ " (import m) (struct Bx (w i64))" ++ " (impl (m/Ordr Bx) (def m/cmp ((x Bx) (y Bx)) -> i64 0))" ++ " (def h ((b Bx)) -> i64 (cmp b b))"),
        "(def f ((x int)) -> i64 (if (fixnump x) 0 (fx+ x 0)))",
        "(def f ((x int)) -> i64 (if (not (fixnump x)) (fx+ x 0) 0))",
        "(def f ((x int) (b bool)) -> i64 (if b (fx+ x 0) 0))",
        "(def fixnump ((y int)) -> bool t) (def f ((x int)) -> i64 (if (fixnump x) (fx+ x 0) 0))",
        "(def f ((x num)) -> i64 (if (fixnump x) 0 (fx+ x 0)))",
        ("(trait (Dbl a) (sq ((x a)) -> a))" ++ " (impl (Dbl i64) (def sq ((x i64)) -> i64 (fx* x x)))" ++ " (def main () -> i64 (sq 1000000000000000000000000))"),
        ("(trait (Ab a) (v ((x a)) -> i64) (def absv ((x a)) -> (i64 (>= result 0)) (fx- 0 1)))" ++ " (impl (Ab i64) (def v ((x i64)) -> i64 x))" ++ " (def g ((p i64)) -> i64 (absv p))"),
        ("(trait (Sc a) (sc ((x a) (y i64)) -> i64))" ++ " (impl (Sc i64)" ++ "  (def sc ((x i64 (and (>= x 0) (<= x 10))) (y i64 (and (> y 0) (< y 10)))) -> i64 (fx+ x y)))" ++ " (def g ((p i64)) -> i64 (sc p 1))"),
        "(trait (Ord num) (cmp ((x num)) -> i64)) (def f ((p i64)) -> i64 1)",
        "(trait (Ord number) (cmp ((x number)) -> i64)) (def f ((p i64)) -> i64 1)",
        ("(trait (Shw a) (shw ((x a)) -> i64)) (impl (Shw i64) (def shw ((x i64)) -> i64 0))" ++ " (def (pick (num Shw)) ((x num)) -> i64 (shw x)) (def g ((p i64)) -> i64 (pick p))"),
        ("(trait (Shw a) (shw ((x a)) -> i64)) (impl (Shw i64) (def shw ((x i64)) -> i64 0))" ++ " (impl ((num Shw)) (Shw (list num)) (def shw ((x (list num))) -> i64 1))" ++ " (def g ((p (list i64))) -> i64 (shw p))")
    ].

%% Build a nested Alien source fragment `pre` repeated `n` times around `core` with `suf` repeated `n` times.
% local
% -spec xan_st_nest_src(string(), integer(), string(), string(), list(string()), list(string())) -> string().
xan_st_nest_src(Pre, N, Core, Suf, Ps, Ss) ->
    case (N =< 0) of
        true -> bytes_concat(xan_append_fast(Ps, al_cons(Core, Ss)));
        false -> xan_st_nest_src(Pre, al_wrap((N - 1)), Core, Suf, al_cons(Pre, Ps), al_cons(Suf, Ss))
    end.

%% Verify deep `(cons 1 ...)`, `(and ...)`, and `(if ...)` chains discharge kernel-certified VCs without O(N^3) blowup.
% !caps: !io
% -spec xan_st_deep_vc_scaling() -> boolean().
xan_st_deep_vc_scaling() ->
    SCons = ("(def f () -> (list i64) " ++ xan_st_nest_src("(cons 1 ", 300, "nil", ")", nil, nil) ++ ")"),
    SAnd = ("(def f ((x i64)) -> bool (requires (fx> x 0)) " ++ xan_st_nest_src("(and (fx> x 0) ", 600, "t", ")", nil, nil) ++ ")"),
    SIf = ("(def f ((x i64)) -> i64 (requires (fx>= x 0)) " ++ xan_st_nest_src("(if (fx> x 0) 1 ", 600, "0", ")", nil, nil) ++ ")"),
    RCons = xan_verify_source(SCons),
    RAnd = xan_verify_source(SAnd),
    RIf = xan_verify_source(SIf),
    Ok = case al_truthy(al_car(RCons)) of
        true ->
            case al_truthy(al_car(RAnd)) of true -> al_car(RIf); false -> nil end;
        false -> nil
    end,
    print(
        (case al_truthy(Ok) of
            true -> "[PASS] ";
            false -> "[FAIL] "
        end ++ "deep-vc-scaling -- cons=300 and=600 if=600 kernel-certified ok")
    ),
    Ok.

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

