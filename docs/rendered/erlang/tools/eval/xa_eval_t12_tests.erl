% [Alien pure view (erlang) | 29 fns, 0 structs | 27 effectful]
-module(alien_mod).
-export([xae_test_t12/0, xae_test_t12_sing/0, xae_test_t12_sing_pos/0, xae_test_t12_case/0, xae_test_t12_case_bad/0, xae_test_t12_len/0, xae_test_t12_len_bad/0, xae_test_t12_refine/0, xae_test_t12_refine_bad/0, xae_test_t12_fields/0, xae_test_t12_vecset/0, xae_test_t12_binder/0, xae_test_t12_static/0, xae_test_t12_static_bad/0, xae_test_t12_r63/0, xae_test_t12_r65/0, xae_test_t12_r65_decl/0, xae_test_t12_r67/0, xae_test_t12_r67_mod/0, xae_test_t12_r69/0, xae_test_t12_r71/0, xae_test_t12_r71_mod/0, xae_test_t12_r73/0, xae_test_t12_r73_mod/0, xae_test_t12_r74/0, xae_test_t12_t21pc/0]).

%% Suite 18: Wave-T12 evaluator surface features. Each part is a separate assertion group so no self-test
%% function approaches the function size cap.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_test_t12() ->
    case al_truthy(xae_test_t12_sing()) of
        true ->
            case al_truthy(xae_test_t12_sing_pos()) of
                true ->
                    case al_truthy(xae_test_t12_case()) of
                        true ->
                            case al_truthy(xae_test_t12_case_bad()) of
                                true ->
                                    case al_truthy(xae_test_t12_len()) of
                                        true ->
                                            case al_truthy(xae_test_t12_len_bad()) of
                                                true ->
                                                    case al_truthy(xae_test_t12_refine()) of
                                                        true ->
                                                            case al_truthy(xae_test_t12_refine_bad()) of
                                                                true ->
                                                                    case al_truthy(xae_test_t12_fields()) of
                                                                        true ->
                                                                            case al_truthy(xae_test_t12_vecset()) of
                                                                                true ->
                                                                                    case al_truthy(xae_test_t12_binder()) of
                                                                                        true ->
                                                                                            case al_truthy(xae_test_t12_static()) of
                                                                                                true ->
                                                                                                    case al_truthy(xae_test_t12_static_bad()) of
                                                                                                        true ->
                                                                                                            case al_truthy(xae_test_t12_r63()) of
                                                                                                                true ->
                                                                                                                    case al_truthy(xae_test_t12_r65()) of
                                                                                                                        true ->
                                                                                                                            case al_truthy(xae_test_t12_r65_decl()) of
                                                                                                                                true ->
                                                                                                                                    case al_truthy(xae_test_t12_r67()) of
                                                                                                                                        true ->
                                                                                                                                            case al_truthy(xae_test_t12_r67_mod()) of
                                                                                                                                                true ->
                                                                                                                                                    case al_truthy(xae_test_t12_r69()) of
                                                                                                                                                        true ->
                                                                                                                                                            case al_truthy(xae_test_t12_r71()) of
                                                                                                                                                                true ->
                                                                                                                                                                    case al_truthy(xae_test_t12_r71_mod()) of
                                                                                                                                                                        true ->
                                                                                                                                                                            case al_truthy(xae_test_t12_r73()) of
                                                                                                                                                                                true ->
                                                                                                                                                                                    case al_truthy(xae_test_t12_r73_mod()) of
                                                                                                                                                                                        true ->
                                                                                                                                                                                            case al_truthy(xae_test_t12_r74()) of true -> xae_test_t12_t21pc(); false -> nil end;
                                                                                                                                                                                        false -> nil
                                                                                                                                                                                    end;
                                                                                                                                                                                false -> nil
                                                                                                                                                                            end;
                                                                                                                                                                        false -> nil
                                                                                                                                                                    end;
                                                                                                                                                                false -> nil
                                                                                                                                                            end;
                                                                                                                                                        false -> nil
                                                                                                                                                    end;
                                                                                                                                                false -> nil
                                                                                                                                            end;
                                                                                                                                        false -> nil
                                                                                                                                    end;
                                                                                                                                false -> nil
                                                                                                                            end;
                                                                                                                        false -> nil
                                                                                                                    end;
                                                                                                                false -> nil
                                                                                                            end;
                                                                                                        false -> nil
                                                                                                    end;
                                                                                                false -> nil
                                                                                            end;
                                                                                        false -> nil
                                                                                    end;
                                                                                false -> nil
                                                                            end;
                                                                        false -> nil
                                                                    end;
                                                                false -> nil
                                                            end;
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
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

%% Suite 18 part 1: a singleton symbol literal type guards its one inhabitant, widens into `sym`, and never
%% accepts a different symbol or a non-symbol (`sym` does not narrow into a singleton).
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_test_t12_sing() ->
    case al_truthy(xae_assert_run("t12-sing-accept", "(def f ((x 'ok)) -> i64 1) (f 'ok)", 1, xae_make_env())) of
        true ->
            case al_truthy(xae_assert_run("t12-sing-case-insensitive", "(def f ((x 'ok)) -> i64 1) (f 'OK)", 1, xae_make_env())) of
                true ->
                    case al_truthy(xae_assert_err_msg(
                        "t12-sing-reject-other-sym",
                        "(def f ((x 'ok)) -> i64 1) (f 'nope)",
                        "Type error: expected 'ok",
                        xae_make_env()
                    )) of
                        true ->
                            case al_truthy(xae_assert_err_msg(
                                "t12-sing-reject-nonsym",
                                "(def f ((x 'ok)) -> i64 1) (f 3)",
                                "Type error: expected 'ok",
                                xae_make_env()
                            )) of
                                true ->
                                    case al_truthy(xae_assert_err_msg(
                                        "t12-sing-reject-nil",
                                        "(def f ((x 'ok)) -> i64 1) (f nil)",
                                        "Type error: expected 'ok",
                                        xae_make_env()
                                    )) of
                                        true ->
                                            case al_truthy(xae_assert_run(
                                                "t12-sing-widen-into-sym",
                                                "(def narrow ((x 'ok)) -> sym x) (def wide ((s sym)) -> i64 1) (wide (narrow 'ok))",
                                                1,
                                                xae_make_env()
                                            )) of
                                                true ->
                                                    case al_truthy(xae_assert_err_msg(
                                                        "t12-sing-runtime-guard-from-any",
                                                        "(def wide ((s any)) -> 'ok s) (wide 'other)",
                                                        "Type error: expected 'ok",
                                                        xae_make_env()
                                                    )) of
                                                        true ->
                                                            case al_truthy(xae_assert_run(
                                                                "t12-sing-union-members",
                                                                "(def f ((m (or 'get 'post 'put 'delete))) -> i64 1) (list (f 'get) (f 'delete))",
                                                                [1, 1],
                                                                xae_make_env()
                                                            )) of
                                                                true ->
                                                                    case al_truthy(xae_assert_err_msg(
                                                                        "t12-sing-union-reject",
                                                                        "(def f ((m (or 'get 'post))) -> i64 1) (f 'patch)",
                                                                        "Type error: expected 'get | 'post",
                                                                        xae_make_env()
                                                                    )) of
                                                                        true ->
                                                                            xae_assert_run(
                                                                                "t12-sing-mixed-union",
                                                                                "(def f ((m (or 'ok str))) -> i64 1) (list (f 'ok) (f \"s\"))",
                                                                                [1, 1],
                                                                                xae_make_env()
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
    end.

%% Suite 18 part 2: singleton types are legal in every type position the shared Wave-T12 contract names.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_test_t12_sing_pos() ->
    case al_truthy(xae_assert_run("t12-sing-pos-return", "(def f ((x i64)) -> 'ok 'ok) (f 1)", ok, xae_make_env())) of
        true ->
            case al_truthy(xae_assert_run(
                "t12-sing-pos-opt",
                "(def f ((x (? 'ok))) -> i64 1) (list (f 'ok) (f nil))",
                [1, 1],
                xae_make_env()
            )) of
                true ->
                    case al_truthy(xae_assert_run(
                        "t12-sing-pos-list-vec-pvec",
                        "(def f ((a (list 'ok)) (b (vec 'ok)) (c (pvec 'ok))) -> i64 1)\n       (f (list 'ok) (vec 'ok) (pvec-push (pvec-empty) 'ok))",
                        1,
                        xae_make_env()
                    )) of
                        true ->
                            case al_truthy(xae_assert_run(
                                "t12-sing-pos-map-tuple",
                                "(def f ((m (map str 'ok)) (p (tuple 'ok i64))) -> i64 1)\n       (f (map \"k\" 'ok) (vec 'ok 2))",
                                1,
                                xae_make_env()
                            )) of
                                true ->
                                    case al_truthy(xae_assert_run(
                                        "t12-sing-pos-fn-and-values",
                                        "(def f ((g (fn ('ok) i64))) -> (values 'ok i64) (values 'ok (g 'ok)))\n       (mv-let (a b) (f (lambda ((x 'ok)) -> i64 7)) (list a b))",
                                        [ok, 7],
                                        xae_make_env()
                                    )) of
                                        true ->
                                            case al_truthy(xae_assert_run(
                                                "t12-sing-pos-struct-and-data",
                                                "(struct S (k 'ok) (n i64)) (data D (Leaf (k 'ok)) (Node (n i64)))\n       (list (S-k (make-S 'ok 1)) (Leaf-k (Leaf 'ok)))",
                                                [ok, ok],
                                                xae_make_env()
                                            )) of
                                                true ->
                                                    case al_truthy(xae_assert_err_msg(
                                                        "t12-sing-pos-struct-field-guard",
                                                        "(struct S (k 'ok)) (make-S 'nope)",
                                                        "Type error: expected 'ok",
                                                        xae_make_env()
                                                    )) of
                                                        true ->
                                                            case al_truthy(xae_assert_run(
                                                                "t12-sing-pos-alias-and-bind",
                                                                "(type Status (or 'ok 'err)) (def f ((s Status)) -> i64 1)\n       (bind (a) (values 'err) (f a))",
                                                                1,
                                                                xae_make_env()
                                                            )) of
                                                                true ->
                                                                    case al_truthy(xae_assert_run(
                                                                        "t12-sing-pos-lambda-and-future",
                                                                        "(def f ((g (fn () (future 'ok)))) -> i64 1) (f (lambda () -> (future 'ok) (future 'ok)))",
                                                                        1,
                                                                        xae_make_env()
                                                                    )) of
                                                                        true ->
                                                                            case al_truthy(xae_assert_err_msg(
                                                                                "t12-sing-reject-quoted-nil",
                                                                                "(def f ((x 'nil)) -> i64 1) 1",
                                                                                "Type error: invalid singleton symbol literal type",
                                                                                xae_make_env()
                                                                            )) of
                                                                                true ->
                                                                                    case al_truthy(xae_assert_err_msg(
                                                                                        "t12-sing-reject-quoted-t",
                                                                                        "(def f ((x 't)) -> i64 1) 1",
                                                                                        "Type error: invalid singleton symbol literal type",
                                                                                        xae_make_env()
                                                                                    )) of
                                                                                        true ->
                                                                                            case al_truthy(xae_assert_err_msg(
                                                                                                "t12-sing-reject-quoted-list",
                                                                                                "(def f ((x '(a b))) -> i64 1) 1",
                                                                                                "Type error: invalid singleton symbol literal type",
                                                                                                xae_make_env()
                                                                                            )) of
                                                                                                true ->
                                                                                                    case al_truthy(xae_assert_err_msg(
                                                                                                        "t12-sing-reject-quoted-str",
                                                                                                        "(def f ((x '\"s\")) -> i64 1) 1",
                                                                                                        "Type error: invalid singleton symbol literal type",
                                                                                                        xae_make_env()
                                                                                                    )) of
                                                                                                        true ->
                                                                                                            xae_assert_err_msg(
                                                                                                                "t12-sing-reject-quoted-num",
                                                                                                                "(def f ((x '3)) -> i64 1) 1",
                                                                                                                "Type error: invalid singleton symbol literal type",
                                                                                                                xae_make_env()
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
    end.

%% Suite 18 part 3: accepted `case` forms over a closed singleton union (exhaustive, multi-key arms, and a
%% `t` / `else` arm that absorbs the rest). Case keys are unevaluated datums, so they are spelled bare.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_test_t12_case() ->
    case al_truthy(xae_assert_run(
        "t12-case-exhaustive",
        "(def code ((m (or 'get 'post 'put 'delete))) -> i64\n         (case m ((get) 200) ((post) 201) ((put) 200) ((delete) 204)))\n       (list (code 'get) (code 'post) (code 'put) (code 'delete))",
        [200, 201, 200, 204],
        xae_make_env()
    )) of
        true ->
            case al_truthy(xae_assert_run(
                "t12-case-multi-key-arm",
                "(def code ((m (or 'get 'post 'put 'delete))) -> i64\n         (case m ((get put) 200) ((post) 201) ((delete) 204)))\n       (list (code 'get) (code 'put) (code 'delete))",
                [200, 200, 204],
                xae_make_env()
            )) of
                true ->
                    case al_truthy(xae_assert_run(
                        "t12-case-t-arm-covers",
                        "(def code ((m (or 'get 'post 'put 'delete))) -> i64 (case m ((get) 200) (t 500)))\n       (list (code 'get) (code 'delete))",
                        [200, 500],
                        xae_make_env()
                    )) of
                        true ->
                            case al_truthy(xae_assert_run(
                                "t12-case-else-arm-covers",
                                "(def code ((m (or 'get 'post 'put 'delete))) -> i64 (case m ((get) 200) (else 500)))\n       (list (code 'get) (code 'put))",
                                [200, 500],
                                xae_make_env()
                            )) of
                                true ->
                                    case al_truthy(xae_assert_run(
                                        "t12-case-singleton-scrutinee",
                                        "(def code ((m 'ok)) -> i64 (case m ((ok) 1))) (code 'ok)",
                                        1,
                                        xae_make_env()
                                    )) of
                                        true ->
                                            case al_truthy(xae_assert_run(
                                                "t12-case-mixed-union-needs-no-coverage",
                                                "(def code ((m (or 'ok str))) -> i64 (case m ((ok) 1) (else 2))) (code \"x\")",
                                                2,
                                                xae_make_env()
                                            )) of
                                                true ->
                                                    case al_truthy(xae_assert_run(
                                                        "t12-case-plain-sym-unchecked",
                                                        "(def code ((m sym)) -> i64 (case m ((get) 1) (else 2))) (code 'zzz)",
                                                        2,
                                                        xae_make_env()
                                                    )) of
                                                        true ->
                                                            xae_assert_run(
                                                                "t12-case-shadowed-binder-unchecked",
                                                                "(def code ((m (or 'get 'post))) -> i64 (let ((m 'anything)) (case m ((zzz) 1) (else 2)))) (code 'get)",
                                                                2,
                                                                xae_make_env()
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
    end.

%% Suite 18 part 4: the static `case` rejections over a closed singleton union.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_test_t12_case_bad() ->
    case al_truthy(xae_assert_err_msg(
        "t12-case-missing-member",
        "(def code ((m (or 'get 'post 'put 'delete))) -> i64\n         (case m ((get) 200) ((post) 201) ((put) 200)))\n       1",
        "Type error: non-exhaustive case over 'get | 'post | 'put | 'delete: missing 'delete",
        xae_make_env()
    )) of
        true ->
            case al_truthy(xae_assert_err_msg(
                "t12-case-typo-key",
                "(def code ((m (or 'get 'post 'put 'delete))) -> i64\n         (case m ((geet) 200) ((post) 201) ((put) 200) ((delete) 204)))\n       1",
                "Type error: unreachable case arm key 'geet: not a member of 'get | 'post | 'put | 'delete",
                xae_make_env()
            )) of
                true ->
                    case al_truthy(xae_assert_err_msg(
                        "t12-case-duplicate-across-arms",
                        "(def code ((m (or 'get 'post))) -> i64 (case m ((get) 1) ((post) 2) ((get) 3)))\n       1",
                        "Duplicate case key get",
                        xae_make_env()
                    )) of
                        true ->
                            case al_truthy(xae_assert_err_msg(
                                "t12-case-duplicate-within-arm",
                                "(def code ((m (or 'get 'post))) -> i64 (case m ((get get) 1) ((post) 2)))\n       1",
                                "Duplicate case key get",
                                xae_make_env()
                            )) of
                                true ->
                                    case al_truthy(xae_assert_err_msg(
                                        "t12-case-quoted-key-rejected",
                                        "(def code ((m (or 'get 'post))) -> i64 (case m (('get) 1) ((post) 2)))\n       1",
                                        "never matches a symbol",
                                        xae_make_env()
                                    )) of
                                        true ->
                                            case al_truthy(xae_assert_err_msg(
                                                "t12-case-non-symbol-key",
                                                "(def code ((m (or 'get 'post))) -> i64 (case m ((3) 1) ((get) 2) ((post) 3)))\n       1",
                                                "Type error: unreachable case arm key 3",
                                                xae_make_env()
                                            )) of
                                                true ->
                                                    xae_assert_err_msg(
                                                        "t12-case-missing-two-members",
                                                        "(def code ((m (or 'get 'post 'put))) -> i64 (case m ((get) 1)))\n       1",
                                                        "missing 'post | 'put",
                                                        xae_make_env()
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
    end.

%% Suite 18 part 5: a header length variable erases to the plain container at run time while binding every
%% parameter (and the declared return) that names it to one common length, across all six families.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_test_t12_len() ->
    case al_truthy(xae_assert_run(
        "t12-len-dot-accepted",
        "(def (dot N) ((a (f64-vec N)) (b (f64-vec N))) -> f64 (f64-vec-dot a b))\n       (dot (f64-vec-from-list (list 1.0 2.0 3.0)) (f64-vec-from-list (list 1.0 1.0 1.0)))",
        6.0,
        xae_make_env()
    )) of
        true ->
            case al_truthy(xae_assert_run(
                "t12-len-single-param",
                "(def (norm1 N) ((a (f64-vec N))) -> i64 (f64-vec-len a))\n       (norm1 (f64-vec-from-list (list 1.0 2.0)))",
                2,
                xae_make_env()
            )) of
                true ->
                    case al_truthy(xae_assert_run(
                        "t12-len-families",
                        "(def (fa N) ((a (f64-vec N)) (b (f64-vec N))) -> i64 1)\n       (def (fb N) ((a (i64-vec N)) (b (i64-vec N))) -> i64 2)\n       (def (fc N) ((a (f32-vec N)) (b (f32-vec N))) -> i64 3)\n       (def (fd N) ((a (i32-vec N)) (b (i32-vec N))) -> i64 4)\n       (def (fe N) ((a (u8-vec N)) (b (u8-vec N))) -> i64 5)\n       (def (ff E N) ((a (vec E N)) (b (vec E N))) -> i64 6)\n       (list (fa (f64-vec-from-list (list 1.0)) (f64-vec-from-list (list 2.0)))\n             (fb (i64-vec-make 2 0) (i64-vec-make 2 1))\n             (fc (f32-vec-make 2 0.0) (f32-vec-make 2 1.0))\n             (fd (i32-vec-make 3 0) (i32-vec-make 3 1))\n             (fe (u8-vec-make 4 0) (u8-vec-make 4 1))\n             (ff (vec 1 2) (vec 3 4)))",
                        [1, 2, 3, 4, 5, 6],
                        xae_make_env()
                    )) of
                        true ->
                            case al_truthy(xae_assert_run(
                                "t12-len-unique-spellings",
                                "(def (fa N) ((a (!f64-vec N))) -> i64 (f64-vec-len a))\n       (def (fb E N) ((a (!vec E N))) -> i64 (vec-len a))\n       (list (fa (f64-vec-from-list (list 1.0 2.0))) (fb (vec 1 2 3)))",
                                [2, 3],
                                xae_make_env()
                            )) of
                                true ->
                                    case al_truthy(xae_assert_run(
                                        "t12-len-literal-path-preserved",
                                        "(def f ((v (f64-vec 2))) -> i64 1) (f (f64-vec-from-list (list 1.0 2.0)))",
                                        1,
                                        xae_make_env()
                                    )) of
                                        true ->
                                            case al_truthy(xae_assert_run(
                                                "t12-len-return-annotation",
                                                "(def (idv N) ((a (f64-vec N))) -> (f64-vec N) a)\n       (f64-vec-len (idv (f64-vec-from-list (list 1.0 2.0 3.0))))",
                                                3,
                                                xae_make_env()
                                            )) of
                                                true ->
                                                    xae_assert_run(
                                                        "t12-len-erased-representation",
                                                        "(def (idv N) ((a (f64-vec N))) -> (f64-vec N) a)\n       (f64-vecp (idv (f64-vec-from-list (list 1.0))))",
                                                        true,
                                                        xae_make_env()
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
    end.

%% Suite 18 part 6: length-variable rejections, static and dynamic.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_test_t12_len_bad() ->
    case al_truthy(xae_assert_err_msg(
        "t12-len-mismatch-traps",
        "(def (dot N) ((a (f64-vec N)) (b (f64-vec N))) -> f64 1.0)\n       (dot (f64-vec-from-list (list 1.0 2.0 3.0)) (f64-vec-from-list (list 1.0 2.0)))",
        "Type error: length variable n in dot: expected 3, got 2",
        xae_make_env()
    )) of
        true ->
            case al_truthy(xae_assert_err_msg(
                "t12-len-mismatch-traps-vec",
                "(def (eqv E N) ((a (vec E N)) (b (vec E N))) -> i64 1) (eqv (vec 1 2) (vec 1))",
                "Type error: length variable n in eqv: expected 2, got 1",
                xae_make_env()
            )) of
                true ->
                    case al_truthy(xae_assert_err_msg(
                        "t12-len-return-mismatch-traps",
                        "(def mk (xs) (f64-vec-from-list xs)) (def (grow N) ((a (f64-vec N))) -> (f64-vec N) (mk (list 1.0 2.0 3.0 4.0)))\n       (grow (f64-vec-from-list (list 1.0 2.0)))",
                        "Runtime type error",
                        xae_make_env()
                    )) of
                        true ->
                            case al_truthy(xae_assert_err_msg(
                                "t12-len-undeclared-var",
                                "(def f ((a (f64-vec n))) -> i64 1) 1",
                                "Type error: undeclared length variable n in",
                                xae_make_env()
                            )) of
                                true ->
                                    case al_truthy(xae_assert_err_msg(
                                        "t12-len-undeclared-var-vec",
                                        "(def f ((a (vec i64 k))) -> i64 1) 1",
                                        "Type error: undeclared length variable k in",
                                        xae_make_env()
                                    )) of
                                        true ->
                                            case al_truthy(xae_assert_err_msg(
                                                "t12-len-undeclared-in-generic",
                                                "(def (f N) ((a (f64-vec N)) (b (f64-vec M))) -> i64 1) 1",
                                                "Type error: undeclared length variable m in",
                                                xae_make_env()
                                            )) of
                                                true ->
                                                    case al_truthy(xae_assert_err_msg(
                                                        "t12-len-literal-range-still-checked",
                                                        "(def f ((a (f64-vec 99999999))) -> i64 1) 1",
                                                        "length index 99999999 is out of range",
                                                        xae_make_env()
                                                    )) of
                                                        true ->
                                                            xae_assert_err_msg(
                                                                "t12-len-float-index-still-rejected",
                                                                "(def f ((v (f64-vec 4.0))) -> i64 1) 1",
                                                                "Type error: type f64-vec expects 0 type arguments, got 1",
                                                                xae_make_env()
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
    end.

%% Suite 18 part 7: refinement type aliases and inline refinements expand into entry and exit contracts that
%% only fire under --check-contracts, while the base type's ordinary runtime guard always applies.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_test_t12_refine() ->
    case al_truthy(xae_assert_run(
        "t12-refine-alias-in-range",
        "(type Port (i64 p (and (>= p 1) (<= p 65535)))) (def bindp ((x Port)) -> i64 x) (bindp 80)",
        80,
        xae_make_env_ct()
    )) of
        true ->
            case al_truthy(xae_assert_err_msg(
                "t12-refine-alias-out-of-range",
                "(type Port (i64 p (and (>= p 1) (<= p 65535)))) (def bindp ((x Port)) -> i64 x) (bindp 0)",
                "Contract violation (requires) in bindp",
                xae_make_env_ct()
            )) of
                true ->
                    case al_truthy(xae_assert_run(
                        "t12-refine-not-checked-without-flag",
                        "(type Port (i64 p (and (>= p 1) (<= p 65535)))) (def bindp ((x Port)) -> i64 x) (bindp 0)",
                        0,
                        xae_make_env()
                    )) of
                        true ->
                            case al_truthy(xae_assert_err_msg(
                                "t12-refine-base-guard-always-applies",
                                "(type Port (i64 p (and (>= p 1) (<= p 65535)))) (def bindp ((x Port)) -> i64 x) (bindp \"80\")",
                                "Type error: expected i64",
                                xae_make_env()
                            )) of
                                true ->
                                    case al_truthy(xae_assert_run(
                                        "t12-refine-chained-alias-ok",
                                        "(type Port (i64 p (and (>= p 1) (<= p 65535)))) (type PrivPort (Port p (<= p 1023)))\n       (def bindp ((x PrivPort)) -> i64 x) (bindp 80)",
                                        80,
                                        xae_make_env_ct()
                                    )) of
                                        true ->
                                            case al_truthy(xae_assert_err_msg(
                                                "t12-refine-chained-alias-outer",
                                                "(type Port (i64 p (and (>= p 1) (<= p 65535)))) (type PrivPort (Port p (<= p 1023)))\n       (def bindp ((x PrivPort)) -> i64 x) (bindp 8080)",
                                                "Contract violation (requires) in bindp",
                                                xae_make_env_ct()
                                            )) of
                                                true ->
                                                    case al_truthy(xae_assert_err_msg(
                                                        "t12-refine-chained-alias-inner",
                                                        "(type Port (i64 p (and (>= p 1) (<= p 65535)))) (type PrivPort (Port p (<= p 1023)))\n       (def bindp ((x PrivPort)) -> i64 x) (bindp 0)",
                                                        "Contract violation (requires) in bindp",
                                                        xae_make_env_ct()
                                                    )) of
                                                        true ->
                                                            case al_truthy(xae_assert_run(
                                                                "t12-refine-multi-predicate-ok",
                                                                "(type Even (i64 n (>= n 0) (= (mod n 2) 0))) (def half ((x Even)) -> i64 (/ x 2)) (half 10)",
                                                                5,
                                                                xae_make_env_ct()
                                                            )) of
                                                                true ->
                                                                    case al_truthy(xae_assert_err_msg(
                                                                        "t12-refine-multi-predicate-second",
                                                                        "(type Even (i64 n (>= n 0) (= (mod n 2) 0))) (def half ((x Even)) -> i64 (/ x 2)) (half 7)",
                                                                        "Contract violation (requires) in half",
                                                                        xae_make_env_ct()
                                                                    )) of
                                                                        true ->
                                                                            case al_truthy(xae_assert_run(
                                                                                "t12-refine-anonymous-param-and-return",
                                                                                "(def f ((p (i64 v (>= v 0)))) -> (i64 r (>= r 0)) p) (f 3)",
                                                                                3,
                                                                                xae_make_env_ct()
                                                                            )) of
                                                                                true ->
                                                                                    case al_truthy(xae_assert_err_msg(
                                                                                        "t12-refine-anonymous-param-violation",
                                                                                        "(def f ((p (i64 v (>= v 0)))) -> (i64 r (>= r 0)) p) (f -1)",
                                                                                        "Contract violation (requires) in f",
                                                                                        xae_make_env_ct()
                                                                                    )) of
                                                                                        true ->
                                                                                            case al_truthy(xae_assert_err_msg(
                                                                                                "t12-refine-anonymous-return-violation",
                                                                                                "(def f ((p (i64 v (>= v 0)))) -> (i64 r (> r 0)) 0) (f 1)",
                                                                                                "Contract violation (ensures) in f",
                                                                                                xae_make_env_ct()
                                                                                            )) of
                                                                                                true ->
                                                                                                    case al_truthy(xae_assert_run(
                                                                                                        "t12-refine-alias-return-ok",
                                                                                                        "(type Port (i64 p (and (>= p 1) (<= p 65535)))) (def pick () -> Port 443) (pick)",
                                                                                                        443,
                                                                                                        xae_make_env_ct()
                                                                                                    )) of
                                                                                                        true ->
                                                                                                            case al_truthy(xae_assert_err_msg(
                                                                                                                "t12-refine-alias-return-violation",
                                                                                                                "(type Port (i64 p (and (>= p 1) (<= p 65535)))) (def pick () -> Port 0) (pick)",
                                                                                                                "Contract violation (ensures) in pick",
                                                                                                                xae_make_env_ct()
                                                                                                            )) of
                                                                                                                true ->
                                                                                                                    case al_truthy(xae_assert_run(
                                                                                                                        "t12-refine-module-scoped",
                                                                                                                        "(module Net (export serve) (type Port (i64 p (and (>= p 1) (<= p 65535))))\n         (def serve ((x Port)) -> i64 x))\n       (module Use (export run) (import Net) (def run ((k i64)) -> i64 (Net/serve k)))\n       (import Use)\n       (Use/run 443)",
                                                                                                                        443,
                                                                                                                        xae_make_env_ct()
                                                                                                                    )) of
                                                                                                                        true ->
                                                                                                                            case al_truthy(xae_assert_err_msg(
                                                                                                                                "t12-refine-module-scoped-violation",
                                                                                                                                "(module Net (export serve) (type Port (i64 p (and (>= p 1) (<= p 65535))))\n         (def serve ((x Port)) -> i64 x))\n       (module Use (export run) (import Net) (def run ((k i64)) -> i64 (Net/serve k)))\n       (import Use)\n       (Use/run 0)",
                                                                                                                                "Contract violation (requires) in",
                                                                                                                                xae_make_env_ct()
                                                                                                                            )) of
                                                                                                                                true ->
                                                                                                                                    xae_assert_run(
                                                                                                                                        "t12-refine-str-base",
                                                                                                                                        "(type NonEmptyStr (str s (> (len s) 0))) (def g ((h NonEmptyStr)) -> i64 (len h)) (g \"ab\")",
                                                                                                                                        2,
                                                                                                                                        xae_make_env_ct()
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
    end.

%% Suite 18 part 8: refinement rejections, including the preserved alias cycle detection.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_test_t12_refine_bad() ->
    case al_truthy(xae_assert_err_msg(
        "t12-refine-cycle-still-detected",
        "(type A (B x (> x 0))) (type B (A y (> y 0))) (def f ((z A)) -> i64 z) 1",
        "Type error: cyclic type alias",
        xae_make_env()
    )) of
        true ->
            case al_truthy(xae_assert_err_msg(
                "t12-refine-self-cycle",
                "(type A (A x (> x 0))) (def f ((z A)) -> i64 z) 1",
                "Type error: cyclic type alias",
                xae_make_env()
            )) of
                true ->
                    case al_truthy(xae_assert_err_msg(
                        "t12-refine-unknown-base",
                        "(def f ((x (Bogus b (> b 0)))) -> i64 1) 1",
                        "Type error: ",
                        xae_make_env()
                    )) of
                        true ->
                            case al_truthy(xae_assert_run(
                                "t12-refine-not-a-refinement-two-arg-generic",
                                "(type (Boxed a b) (pair a b)) (def f ((x (Boxed i64 (list str)))) -> i64 1)\n       (f (cons 1 (list \"a\")))",
                                1,
                                xae_make_env()
                            )) of
                                true ->
                                    case al_truthy(xae_assert_run(
                                        "t12-refine-vec-len-two-arg-still-a-vec",
                                        "(def f ((x (vec i64 2))) -> i64 1) (f (vec 1 2))",
                                        1,
                                        xae_make_env()
                                    )) of
                                        true ->
                                            case al_truthy(xae_assert_err_msg(
                                                "t12-refine-free-variable-capture-rejected",
                                                "(type EqY (i64 p (= p y))) (def f ((x EqY) (y i64)) -> i64 x) (f 3 3)",
                                                "Type error: refinement predicate in type eqy references free variable y",
                                                xae_make_env()
                                            )) of
                                                true ->
                                                    case al_truthy(xae_assert_err_msg(
                                                        "t12-refine-free-variable-capture-rejected-module",
                                                        "(module M (export P q) (type P (i64 p (>= p k))) (def q ((x P)) -> i64 x)) (import M) (M/q 5)",
                                                        "Type error: refinement predicate in type m/p references free variable k",
                                                        xae_make_env()
                                                    )) of
                                                        true ->
                                                            case al_truthy(xae_assert_err_msg(
                                                                "t12-refine-self-referential-alias-rejected",
                                                                "(type LoopPort (i64 p (funcall (lambda ((y LoopPort)) -> bool (> y 0)) p))) (def f ((x LoopPort)) -> i64 x) (f 5)",
                                                                "Type error: refinement predicate of loopport may not name the refined type alias loopport",
                                                                xae_make_env()
                                                            )) of
                                                                true ->
                                                                    case al_truthy(xae_assert_run(
                                                                        "t12-refine-predicate-local-let-binding-ok",
                                                                        "(type Ok1 (i64 p (let ((q 2)) (>= p q)))) (def g ((x Ok1)) -> i64 x) (g 5)",
                                                                        5,
                                                                        xae_make_env_ct()
                                                                    )) of
                                                                        true ->
                                                                            case al_truthy(xae_assert_run(
                                                                                "t12-refine-predicate-lambda-binding-ok",
                                                                                "(type Ok3 (i64 p ((lambda (q) (>= q 0)) p))) (def g ((x Ok3)) -> i64 x) (g 5)",
                                                                                5,
                                                                                xae_make_env_ct()
                                                                            )) of
                                                                                true ->
                                                                                    xae_assert_run(
                                                                                        "t12-refine-predicate-call-head-ok",
                                                                                        "(def pos ((n i64)) -> bool (> n 0)) (type Ok2 (i64 p (pos p))) (def g ((x Ok2)) -> i64 x) (g 5)",
                                                                                        5,
                                                                                        xae_make_env_ct()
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
    end.

%% Suite 18 part 9: struct and ADT field invariants, enforced under --check-contracts on the generated
%% constructors and on the functional updaters.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_test_t12_fields() ->
    case al_truthy(xae_assert_run(
        "t12-field-struct-ok",
        "(type NonEmptyStr (str s (> (len s) 0))) (type Port (i64 p (and (>= p 1) (<= p 65535))))\n       (struct Endpoint (host NonEmptyStr) (port Port))\n       (Endpoint-port (make-Endpoint \"h\" 443))",
        443,
        xae_make_env_ct()
    )) of
        true ->
            case al_truthy(xae_assert_err_msg(
                "t12-field-struct-ctor-violation",
                "(type Port (i64 p (and (>= p 1) (<= p 65535))))\n       (struct Endpoint (host str) (port Port)) (make-Endpoint \"h\" 0)",
                "Contract violation (requires) in make-endpoint",
                xae_make_env_ct()
            )) of
                true ->
                    case al_truthy(xae_assert_err_msg(
                        "t12-field-struct-ctor-host-violation",
                        "(type NonEmptyStr (str s (> (len s) 0)))\n       (struct Endpoint (host NonEmptyStr) (port i64)) (make-Endpoint \"\" 1)",
                        "Contract violation (requires) in make-endpoint",
                        xae_make_env_ct()
                    )) of
                        true ->
                            case al_truthy(xae_assert_run(
                                "t12-field-struct-updater-ok",
                                "(type Port (i64 p (and (>= p 1) (<= p 65535))))\n       (struct Endpoint (host str) (port Port))\n       (Endpoint-port (Endpoint-with-port (make-Endpoint \"h\" 1) 8080))",
                                8080,
                                xae_make_env_ct()
                            )) of
                                true ->
                                    case al_truthy(xae_assert_err_msg(
                                        "t12-field-struct-updater-violation",
                                        "(type Port (i64 p (and (>= p 1) (<= p 65535))))\n       (struct Endpoint (host str) (port Port))\n       (Endpoint-with-port (make-Endpoint \"h\" 1) 70000)",
                                        "Contract violation (requires) in endpoint-with-port",
                                        xae_make_env_ct()
                                    )) of
                                        true ->
                                            case al_truthy(xae_assert_run(
                                                "t12-field-inline-raw-struct-ok",
                                                "(struct Interval (lo i64) (hi (i64 h (>= h 0)))) (Interval-hi (make-Interval 0 5))",
                                                5,
                                                xae_make_env_ct()
                                            )) of
                                                true ->
                                                    case al_truthy(xae_assert_err_msg(
                                                        "t12-field-inline-raw-struct-violation",
                                                        "(struct Interval (lo i64) (hi (i64 h (>= h 0)))) (make-Interval 0 -1)",
                                                        "Contract violation (requires) in make-interval",
                                                        xae_make_env_ct()
                                                    )) of
                                                        true ->
                                                            case al_truthy(xae_assert_err_msg(
                                                                "t12-field-inline-raw-updater-violation",
                                                                "(struct Interval (lo i64) (hi (i64 h (>= h 0)))) (Interval-with-hi (make-Interval 0 1) -3)",
                                                                "Contract violation (requires) in interval-with-hi",
                                                                xae_make_env_ct()
                                                            )) of
                                                                true ->
                                                                    case al_truthy(xae_assert_run(
                                                                        "t12-field-inline-raw-no-flag",
                                                                        "(struct Interval (lo i64) (hi (i64 h (>= h 0)))) (Interval-hi (make-Interval 0 -1))",
                                                                        -1,
                                                                        xae_make_env()
                                                                    )) of
                                                                        true ->
                                                                            case al_truthy(xae_assert_run(
                                                                                "t12-field-data-variant-ok",
                                                                                "(type Port (i64 p (and (>= p 1) (<= p 65535))))\n       (data Addr (Tcp (host str) (port Port)) (Unix (path str))) (Tcp-port (Tcp \"h\" 443))",
                                                                                443,
                                                                                xae_make_env_ct()
                                                                            )) of
                                                                                true ->
                                                                                    case al_truthy(xae_assert_err_msg(
                                                                                        "t12-field-data-variant-violation",
                                                                                        "(type Port (i64 p (and (>= p 1) (<= p 65535))))\n       (data Addr (Tcp (host str) (port Port)) (Unix (path str))) (Tcp \"h\" 0)",
                                                                                        "Contract violation (requires) in tcp",
                                                                                        xae_make_env_ct()
                                                                                    )) of
                                                                                        true ->
                                                                                            xae_assert_err_msg(
                                                                                                "t12-field-data-inline-violation",
                                                                                                "(data Span (Range (lo i64) (hi (i64 h (>= h 0))))) (Range 0 -4)",
                                                                                                "Contract violation (requires) in range",
                                                                                                xae_make_env_ct()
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
    end.

%% Suite 18 part 10: `vec-set` on a value whose static type is a declared struct or ADT is an unconditional
%% static error, whether or not the declaration carries a refinement field invariant, matching the compiler,
%% `alien-verify` and `alien-lean`; `vec-set` on an ordinary vector, an untyped binder or a shadowing lambda
%% parameter keeps working.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_test_t12_vecset() ->
    case al_truthy(xae_assert_err_msg(
        "t12-vecset-struct-rejected",
        "(type Port (i64 p (and (>= p 1) (<= p 65535))))\n       (struct Endpoint (host str) (port Port))\n       (def hack ((e Endpoint)) -> i64 (progn (vec-set e 2 -1) 0)) 1",
        "Type error: vec-set on a value of struct or ADT type endpoint is not allowed",
        xae_make_env()
    )) of
        true ->
            case al_truthy(xae_assert_err_msg(
                "t12-vecset-adt-rejected",
                "(data Addr (Tcp (host str) (port (i64 p (>= p 1))))) (def hack ((a Addr)) -> i64 (progn (vec-set a 2 -1) 0)) 1",
                "Type error: vec-set on a value of struct or ADT type addr is not allowed",
                xae_make_env()
            )) of
                true ->
                    case al_truthy(xae_assert_err_msg(
                        "t12-vecset-struct-alias-rejected",
                        "(struct Endpoint (host str) (port (i64 p (>= p 1)))) (type EP Endpoint)\n       (def hack ((e EP)) -> i64 (progn (vec-set e 2 -1) 0)) 1",
                        "Type error: vec-set on a value of struct or ADT type endpoint is not allowed",
                        xae_make_env()
                    )) of
                        true ->
                            case al_truthy(xae_assert_err_msg(
                                "t12-vecset-invariant-free-struct-rejected",
                                "(struct Pt (x i64) (y str)) (def bump ((p Pt)) -> Pt (vec-set p 1 42)) (Pt-x (bump (make-Pt 41 \"a\")))",
                                "Type error: vec-set on a value of struct or ADT type pt is not allowed",
                                xae_make_env()
                            )) of
                                true ->
                                    case al_truthy(xae_assert_err_msg(
                                        "t12-vecset-invariant-free-adt-rejected",
                                        "(data Shape (Circle (r i64)) (Sq (s i64))) (def hack ((s Shape)) -> i64 (progn (vec-set s 1 -1) 0)) 1",
                                        "Type error: vec-set on a value of struct or ADT type shape is not allowed",
                                        xae_make_env()
                                    )) of
                                        true ->
                                            case al_truthy(xae_assert_err_msg(
                                                "t12-put-struct-rejected",
                                                "(struct Pt (x i64) (y str)) (def bump ((p Pt)) -> Pt (put p 1 42)) (Pt-x (bump (make-Pt 1 \"a\")))",
                                                "Type error: put on a value of struct or ADT type pt is not allowed",
                                                xae_make_env()
                                            )) of
                                                true ->
                                                    case al_truthy(xae_assert_err_msg(
                                                        "t12-vecset-union-member-rejected",
                                                        "(struct Pt1 (x i64)) (struct Pt2 (x i64))\n       (def poison ((p (or Pt1 Pt2))) -> i64 (vec-len (vec-set p 1 \"NOT-AN-INT\"))) (poison (make-Pt1 1))",
                                                        "Type error: vec-set on a value of struct or ADT type pt1 is not allowed",
                                                        xae_make_env()
                                                    )) of
                                                        true ->
                                                            case al_truthy(xae_assert_run(
                                                                "t12-vecset-invariant-free-struct-updater-ok",
                                                                "(struct Pt (x i64) (y str)) (def bump ((p Pt)) -> Pt (Pt-with-x p 42)) (Pt-x (bump (make-Pt 41 \"a\")))",
                                                                42,
                                                                xae_make_env()
                                                            )) of
                                                                true ->
                                                                    case al_truthy(xae_assert_run(
                                                                        "t12-vecset-plain-vec-ok",
                                                                        "(def put1 ((v vec)) -> vec (vec-set v 0 9)) (vec-ref (put1 (vec 1 2)) 0)",
                                                                        9,
                                                                        xae_make_env()
                                                                    )) of
                                                                        true ->
                                                                            case al_truthy(xae_assert_run(
                                                                                "t12-vecset-untyped-binder-ok",
                                                                                "(def put1 (v) -> i64 (vec-ref (vec-set v 0 9) 0)) (put1 (vec 1 2))",
                                                                                9,
                                                                                xae_make_env()
                                                                            )) of
                                                                                true ->
                                                                                    xae_assert_run(
                                                                                        "t12-vecset-lambda-shadow-ok",
                                                                                        "(struct Endpoint (host str) (port (i64 p (>= p 1))))\n       (def ok1 ((e Endpoint)) -> i64 ((lambda (e) -> i64 (vec-ref (vec-set e 0 9) 0)) (vec 1 2)))\n       (ok1 (make-Endpoint \"h\" 1))",
                                                                                        9,
                                                                                        xae_make_env()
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
    end.

%% Suite 18 part 11: a refinement binder is a local binding, never a type reference, so it may carry the same
%% name as its own alias (which module qualification would otherwise collide with) and may be reused at every
%% level of a chain; genuine alias cycles, including one through a refinement base, are still rejected.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_test_t12_binder() ->
    case al_truthy(xae_assert_run(
        "t12-binder-equals-alias-name",
        "(type P (i64 p (>= p 1))) (def q ((x P)) -> i64 x) (q 5)",
        5,
        xae_make_env_ct()
    )) of
        true ->
            case al_truthy(xae_assert_err_msg(
                "t12-binder-equals-alias-name-violation",
                "(type P (i64 p (>= p 1))) (def q ((x P)) -> i64 x) (q 0)",
                "Contract violation (requires) in q: (>= x 1)",
                xae_make_env_ct()
            )) of
                true ->
                    case al_truthy(xae_assert_run(
                        "t12-binder-equals-alias-name-module",
                        "(module M (export P q) (type P (i64 p (>= p 1))) (def q ((x P)) -> i64 x))\n       (import M) (M/q 5)",
                        5,
                        xae_make_env_ct()
                    )) of
                        true ->
                            case al_truthy(xae_assert_err_msg(
                                "t12-binder-equals-alias-name-module-violation",
                                "(module M (export P q) (type P (i64 p (>= p 1))) (def q ((x P)) -> i64 x))\n       (import M) (M/q 0)",
                                "Contract violation (requires) in m/q: (>= x 1)",
                                xae_make_env_ct()
                            )) of
                                true ->
                                    case al_truthy(xae_assert_run(
                                        "t12-binder-equals-alias-name-struct-field",
                                        "(type Port (i64 port (>= port 1))) (struct Ep (port Port)) (Ep-port (make-Ep 443))",
                                        443,
                                        xae_make_env_ct()
                                    )) of
                                        true ->
                                            case al_truthy(xae_assert_run(
                                                "t12-binder-reused-across-chain",
                                                "(type Port (i64 port (>= port 1))) (type PrivPort (Port port (<= port 1023)))\n       (def b ((x PrivPort)) -> i64 x) (b 80)",
                                                80,
                                                xae_make_env_ct()
                                            )) of
                                                true ->
                                                    case al_truthy(xae_assert_err_msg(
                                                        "t12-binder-reused-chain-outer-violation",
                                                        "(type Port (i64 port (>= port 1))) (type PrivPort (Port port (<= port 1023)))\n       (def b ((x PrivPort)) -> i64 x) (b 8080)",
                                                        "Contract violation (requires) in b: (<= x 1023)",
                                                        xae_make_env_ct()
                                                    )) of
                                                        true ->
                                                            case al_truthy(xae_assert_err_msg(
                                                                "t12-binder-reused-chain-inner-violation",
                                                                "(type Port (i64 port (>= port 1))) (type PrivPort (Port port (<= port 1023)))\n       (def b ((x PrivPort)) -> i64 x) (b 0)",
                                                                "Contract violation (requires) in b: (>= x 1)",
                                                                xae_make_env_ct()
                                                            )) of
                                                                true ->
                                                                    case al_truthy(xae_assert_run(
                                                                        "t12-binder-reused-chain-module",
                                                                        "(module M (export PrivPort b) (type Port (i64 port (>= port 1)))\n         (type PrivPort (Port port (<= port 1023))) (def b ((x PrivPort)) -> i64 x))\n       (import M) (M/b 80)",
                                                                        80,
                                                                        xae_make_env_ct()
                                                                    )) of
                                                                        true ->
                                                                            case al_truthy(xae_assert_err_msg(
                                                                                "t12-binder-reused-chain-module-violation",
                                                                                "(module M (export PrivPort b) (type Port (i64 port (>= port 1)))\n         (type PrivPort (Port port (<= port 1023))) (def b ((x PrivPort)) -> i64 x))\n       (import M) (M/b 8080)",
                                                                                "Contract violation (requires) in m/b: (<= x 1023)",
                                                                                xae_make_env_ct()
                                                                            )) of
                                                                                true ->
                                                                                    case al_truthy(xae_assert_run(
                                                                                        "t12-binder-named-like-another-alias",
                                                                                        "(type Lim (i64 n (<= n 9))) (type Small (i64 lim (<= lim 3)))\n       (def f ((a Lim) (b Small)) -> i64 (+ a b)) (f 9 3)",
                                                                                        12,
                                                                                        xae_make_env_ct()
                                                                                    )) of
                                                                                        true ->
                                                                                            case al_truthy(xae_assert_run(
                                                                                                "t12-singleton-payload-named-like-alias",
                                                                                                "(type ok i64) (type S 'ok) (def f ((x S)) -> i64 1) (f 'ok)",
                                                                                                1,
                                                                                                xae_make_env()
                                                                                            )) of
                                                                                                true ->
                                                                                                    case al_truthy(xae_assert_run(
                                                                                                        "t12-singleton-payload-equal-to-own-alias",
                                                                                                        "(type ok 'ok) (def f ((x ok)) -> i64 1) (f 'ok)",
                                                                                                        1,
                                                                                                        xae_make_env()
                                                                                                    )) of
                                                                                                        true ->
                                                                                                            case al_truthy(xae_assert_err_msg(
                                                                                                                "t12-binder-cycle-through-refinement-base",
                                                                                                                "(type A (B x (> x 0))) (type B (A y (> y 0))) (def f ((z A)) -> i64 z) 1",
                                                                                                                "Type error: cyclic type alias",
                                                                                                                xae_make_env()
                                                                                                            )) of
                                                                                                                true ->
                                                                                                                    case al_truthy(xae_assert_err_msg(
                                                                                                                        "t12-binder-self-cycle-with-matching-binder",
                                                                                                                        "(type A (A a (> a 0))) (def f ((z A)) -> i64 z) 1",
                                                                                                                        "Type error: cyclic type alias",
                                                                                                                        xae_make_env()
                                                                                                                    )) of
                                                                                                                        true ->
                                                                                                                            case al_truthy(xae_assert_err_msg(
                                                                                                                                "t14-decl-list-typo-rejected",
                                                                                                                                "(def f ((xs (list (or 'get 'post)))) -> i64 (if (pairp xs) (case (car xs) ((get) 1) ((geet) 2) (t 0)) 0)) 1",
                                                                                                                                "Type error: unreachable case arm key 'geet",
                                                                                                                                xae_make_env()
                                                                                                                            )) of
                                                                                                                                true ->
                                                                                                                                    case al_truthy(xae_assert_err_msg(
                                                                                                                                        "t14-decl-generic-typo-rejected",
                                                                                                                                        "(def (id a) ((x a)) -> a x) (def f ((m (or 'get 'post))) -> i64 (case (id m) ((get) 1) ((geet) 2) (t 0))) 1",
                                                                                                                                        "Type error: unreachable case arm key 'geet",
                                                                                                                                        xae_make_env()
                                                                                                                                    )) of
                                                                                                                                        true ->
                                                                                                                                            case al_truthy(xae_assert_err_msg(
                                                                                                                                                "t14-decl-opt-narrow-typo-rejected",
                                                                                                                                                "(def f ((m (? (or 'get 'post)))) -> i64 (if m (case m ((get) 1) ((geet) 2) (t 0)) 0)) 1",
                                                                                                                                                "Type error: unreachable case arm key 'geet",
                                                                                                                                                xae_make_env()
                                                                                                                                            )) of
                                                                                                                                                true ->
                                                                                                                                                    case al_truthy(xae_assert_run(
                                                                                                                                                        "t14-false-branch-narrow-ok",
                                                                                                                                                        "(def f ((x (or 'get 'post 'put))) -> i64 (if (eq x 'get) 0 (case x ((post) 2) ((put) 3)))) (f 'put)",
                                                                                                                                                        3,
                                                                                                                                                        xae_make_env()
                                                                                                                                                    )) of
                                                                                                                                                        true ->
                                                                                                                                                            case al_truthy(xae_assert_run(
                                                                                                                                                                "t14-false-branch-cond-ok",
                                                                                                                                                                "(def f ((x (or 'get 'post 'put))) -> i64 (cond ((eq x 'get) 1) ((eq x 'post) 2) (t (case x ((put) 3))))) (f 'put)",
                                                                                                                                                                3,
                                                                                                                                                                xae_make_env()
                                                                                                                                                            )) of
                                                                                                                                                                true ->
                                                                                                                                                                    case al_truthy(xae_assert_err_msg(
                                                                                                                                                                        "t14-ref-opt-param-violation",
                                                                                                                                                                        "(type Port (i64 p (and (>= p 1) (<= p 65535)))) (def f ((p (? Port))) -> i64 (if p p 0)) (f 0)",
                                                                                                                                                                        "Contract violation (requires) in f",
                                                                                                                                                                        xae_make_env_ct()
                                                                                                                                                                    )) of
                                                                                                                                                                        true ->
                                                                                                                                                                            case al_truthy(xae_assert_run(
                                                                                                                                                                                "t14-ref-opt-nil-ok",
                                                                                                                                                                                "(type Port (i64 p (and (>= p 1) (<= p 65535)))) (def f ((p (? Port))) -> (? Port) p) (list (f nil) (f 80))",
                                                                                                                                                                                [nil, 80],
                                                                                                                                                                                xae_make_env_ct()
                                                                                                                                                                            )) of
                                                                                                                                                                                true ->
                                                                                                                                                                                    case al_truthy(xae_assert_err_msg(
                                                                                                                                                                                        "t14-ref-values-slot1-violation",
                                                                                                                                                                                        "(type Port (i64 p (and (>= p 1) (<= p 65535)))) (def f ((a i64) (b i64)) -> (values Port Port) (values a b)) (f 80 0)",
                                                                                                                                                                                        "Contract violation (ensures) in f",
                                                                                                                                                                                        xae_make_env_ct()
                                                                                                                                                                                    )) of
                                                                                                                                                                                        true ->
                                                                                                                                                                                            case al_truthy(xae_assert_err_msg(
                                                                                                                                                                                                "t14-ref-let-violation",
                                                                                                                                                                                                "(type Port (i64 p (and (>= p 1) (<= p 65535)))) (def f ((x i64)) -> i64 (let (((p Port) x)) p)) (f 0)",
                                                                                                                                                                                                "Contract violation (let) in let",
                                                                                                                                                                                                xae_make_env_ct()
                                                                                                                                                                                            )) of
                                                                                                                                                                                                true ->
                                                                                                                                                                                                    case al_truthy(xae_assert_err_msg(
                                                                                                                                                                                                        "t14-ref-letstar-violation",
                                                                                                                                                                                                        "(type Port (i64 p (and (>= p 1) (<= p 65535)))) (def f ((x i64)) -> i64 (let* (((p Port) x) ((q Port) (+ p 1))) q)) (f 65535)",
                                                                                                                                                                                                        "Contract violation (let*) in let*",
                                                                                                                                                                                                        xae_make_env_ct()
                                                                                                                                                                                                    )) of
                                                                                                                                                                                                        true ->
                                                                                                                                                                                                            xae_assert_err_msg(
                                                                                                                                                                                                                "t14-ref-bind-violation",
                                                                                                                                                                                                                "(type Port (i64 p (and (>= p 1) (<= p 65535)))) (def f ((x i64)) -> i64 (bind ((p Port) (q Port)) (values x 0) (+ p q))) (f 80)",
                                                                                                                                                                                                                "Contract violation (bind) in bind",
                                                                                                                                                                                                                xae_make_env_ct()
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
    end.

%% Suite 18 part 12: the static singleton and length checks (`xa_eval_t12s.aln`) accept every flow the compiler
%% accepts: equality narrowing, singleton joins, matching and forwarded lengths, and a header that keeps its length
%% and value parameters apart. Uncalled definitions are checked too, so each program also defines a bad-free body.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_test_t12_static() ->
    case al_truthy(xae_assert_run(
        "t12s-eq-narrow-both-branches",
        "(def g ((m 'get)) -> i64 1) (def p ((m 'post)) -> i64 2)\n       (def f ((m (or 'get 'post))) -> i64 (if (eq m 'get) (g m) (p m))) (list (f 'get) (f 'post))",
        [1, 2],
        xae_make_env()
    )) of
        true ->
            case al_truthy(xae_assert_run(
                "t12s-sym-narrowed-by-eq",
                "(def g ((m 'get)) -> i64 1) (def f ((s sym)) -> i64 (if (equal 'get s) (g s) 0)) (f 'get)",
                1,
                xae_make_env()
            )) of
                true ->
                    case al_truthy(xae_assert_run(
                        "t12s-unmodeled-test-forgets",
                        "(def g ((m 'get)) -> i64 1) (def f ((s sym)) -> i64 (if (symbolp s) 0 (g s))) (f 'x)",
                        0,
                        xae_make_env()
                    )) of
                        true ->
                            case al_truthy(xae_assert_run(
                                "t12s-shadowed-callee",
                                "(def g ((m 'get)) -> i64 1) (def f ((s sym)) -> i64 (let ((g (lambda (x) 7))) (funcall g s))) (f 'x)",
                                7,
                                xae_make_env()
                            )) of
                                true ->
                                    case al_truthy(xae_assert_run(
                                        "t12s-len-forward-and-keep",
                                        "(def (dot N) ((a (f64-vec N)) (b (f64-vec N))) -> f64 (f64-vec-dot a b))\n       (def (twice N) ((a (f64-vec N))) -> (f64-vec N) (f64-vec-add a a))\n       (def (fwd N) ((a (f64-vec N))) -> f64 (dot (twice a) a))\n       (fwd (f64-vec-from-list (list 1.0 2.0)))",
                                        10.0,
                                        xae_make_env()
                                    )) of
                                        true ->
                                            case al_truthy(xae_assert_run(
                                                "t12s-router-pure-literal",
                                                "(struct (Router !e) (h (fn (i64) i64 !e))) (def inc ((x i64)) -> i64 (+ x 1))\n       (def (pure-run N) ((rs (vec (Router !pure) N))) -> i64 (funcall (Router-h (vec-ref rs 0)) 41))\n       (pure-run (vec (make-Router inc) (make-Router (lambda ((x i64)) -> i64 (* x 2)))))",
                                                42,
                                                xae_make_env()
                                            )) of
                                                true ->
                                                    case al_truthy(xae_assert_run(
                                                        "t12s-runtime-effect-poly-keeps-context",
                                                        "(def (app !e) ((f (fn (i64) i64 !e)) (x i64)) -> i64 !e (funcall f x))\n       (def sq ((x i64)) -> i64 (* x x))\n       (def main () -> i64 !io (+ (sq 2) (app (lambda ((x i64)) -> i64 (print-err x) x) 3)))\n       (main)",
                                                        7,
                                                        xae_make_env()
                                                    )) of
                                                        true ->
                                                            xae_assert_run(
                                                                "t12s-roles-separate",
                                                                "(def (f N E) ((v (vec E N)) (d E)) -> E (if (fx> (len v) 0) (vec-ref v 0) d)) (f (vec 5) 0)",
                                                                5,
                                                                xae_make_env()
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
    end.

%% Suite 18 part 13: the static checks reject, before anything runs, the flows the compiler rejects, with the
%% compiler's wording: a plain `sym` or an extra member into a singleton, a typed actor handle's protocol, an
%% unindexed vector into a length-indexed parameter (the `!pure` router laundering case), an `!io` router literal
%% or an untyped (`any`) value into a `!pure` router, length mismatches, and a header parameter used in both roles.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_test_t12_static_bad() ->
    case al_truthy(xae_assert_err_msg(
        "t12s-sym-return",
        "(def wide ((s sym)) -> 'ok s) 1",
        "Type error in wide: return expected 'ok, got sym",
        xae_make_env()
    )) of
        true ->
            case al_truthy(xae_assert_err_msg(
                "t12s-eq-false-branch",
                "(def g ((m 'get)) -> i64 1) (def f ((m (or 'get 'post))) -> i64 (if (eq m 'get) 0 (g m))) 1",
                "argument to g expected 'get, got 'post",
                xae_make_env()
            )) of
                true ->
                    case al_truthy(xae_assert_err_msg(
                        "t12s-pid-protocol",
                        "(def f ((p (pid 'get))) -> bool !actors (send (car (list p)) 'post)) 1",
                        "argument to send expected 'get, got 'post",
                        xae_make_env()
                    )) of
                        true ->
                            case al_truthy(xae_assert_err_msg(
                                "t12s-router-laundering",
                                "(struct (Router !e) (h (fn (i64) i64 !e))) (def io-fn ((x i64)) -> i64 !io (print \"PWNED\") x)\n       (def as-vec ((v vec)) -> vec v)\n       (def (pure-run N) ((rs (vec (Router !pure) N))) -> i64 (funcall (Router-h (vec-ref rs 0)) 41))\n       (def main () -> i64 !io (pure-run (as-vec (vec (make-Router io-fn))))) (main)",
                                "argument to pure-run expected (vec (router ()) _), got vec",
                                xae_make_env()
                            )) of
                                true ->
                                    case al_truthy(xae_assert_err_msg(
                                        "t12s-router-literal-effect",
                                        "(struct (Router !e) (h (fn (i64) i64 !e))) (def io-fn ((x i64)) -> i64 !io (print \"PWNED\") x)\n       (def (pure-run N) ((rs (vec (Router !pure) N))) -> i64 (funcall (Router-h (vec-ref rs 0)) 41))\n       (def main () -> i64 !io (pure-run (vec (make-Router io-fn)))) (main)",
                                        "argument to pure-run expected (vec (router ()) _), got (vec (router !io))",
                                        xae_make_env()
                                    )) of
                                        true ->
                                            case al_truthy(xae_assert_err_msg(
                                                "t12s-router-any-param",
                                                "(struct (Router !e) (h (fn (i64) i64 !e))) (def pure-r ((r (Router !pure))) -> i64 (funcall (Router-h r) 41))\n       (def launder (x) -> i64 (pure-r x)) 1",
                                                "Type error in launder: argument to pure-r expected (router ()), got any",
                                                xae_make_env()
                                            )) of
                                                true ->
                                                    case al_truthy(xae_assert_err_msg(
                                                        "t12s-runtime-capability-stop",
                                                        "(struct (Router !e) (h (fn (i64) i64 !e))) (def io-fn ((x i64)) -> i64 !io (print \"PWNED\") x)\n       (def pure-r ((r (Router !pure))) -> i64 (funcall (Router-h r) 41)) (def mk () (make-Router io-fn))\n       (def main () -> i64 !io (pure-r (mk))) (main)",
                                                        "Capability error: print requires !io",
                                                        xae_make_env()
                                                    )) of
                                                        true ->
                                                            case al_truthy(xae_assert_err_msg(
                                                                "t12s-rigid-mismatch",
                                                                "(def (dot N) ((a (f64-vec N)) (b (f64-vec N))) -> f64 (f64-vec-dot a b))\n       (def (bad M N) ((a (f64-vec M)) (b (f64-vec N))) -> f64 (dot a b)) 1",
                                                                "length mismatch: m vs n",
                                                                xae_make_env()
                                                            )) of
                                                                true ->
                                                                    case al_truthy(xae_assert_err_msg(
                                                                        "t12s-rigid-return-literal",
                                                                        "(def (grow N) ((a (f64-vec N))) -> (f64-vec N) (f64-vec-from-list (list 1.0 2.0 3.0 4.0))) 1",
                                                                        "Type error in grow: return expected (f64-vec n), got (f64-vec 4)",
                                                                        xae_make_env()
                                                                    )) of
                                                                        true ->
                                                                            xae_assert_err_msg(
                                                                                "t12s-role-clash",
                                                                                "(def (bad A) ((a (f64-vec A)) (b A)) -> i64 1) 1",
                                                                                "parameter a is used both as a vector length and as a value type",
                                                                                xae_make_env()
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
    end.

%% Suite 18 part 14 (Opus-2 R63): a vector template's holes are code to every static check, only element forms are read
%% as forms, a carried trait contract may not read an impl parameter's name by value, a refinement binder naming a type
%% parameter of its scope is the compiler's arity error at any depth, an impl return keeps the trait's signature
%% predicate, and a typed `let` / `bind` binder's check may not call a local.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_test_t12_r63() ->
    case al_truthy(xae_assert_err_msg(
        "t12-r63-qq-vec-free-var",
        "(type Big (i64 p (> p (at `#(,y) 0)))) 1",
        "references free variable y",
        xae_make_env()
    )) of
        true ->
            case al_truthy(xae_assert_err_msg(
                "t12-r63-qq-vec-capture",
                "(def even-p ((n i64)) -> bool (fx= (fxmod n 2) 0)) (type Even (i64 p (at `#(,(even-p p)) 0))) (def f ((x Even) (even-p i64)) -> i64 x) 1",
                "calls even-p, which a local binding of the same name shadows there",
                xae_make_env()
            )) of
                true ->
                    case al_truthy(xae_assert_err_msg(
                        "t12-r63-qq-vec-self",
                        "(def even-p ((n i64)) -> bool (fx= (fxmod n 2) 0)) (type Even (i64 p (and (even-p p) (> (len `(a #(,(lambda ((z Even)) -> i64 z)))) 0)))) 1",
                        "may not name the refined type alias even",
                        xae_make_env()
                    )) of
                        true ->
                            case al_truthy(xae_assert_err_msg(
                                "t12-r63-qq-vec-trait",
                                "(def even-p ((n i64)) -> bool (fx= (fxmod n 2) 0)) (trait (C a) (mk ((x a) (y i64)) -> i64 (requires (at `#(,(even-p y)) 0))))\n       (impl (C i64) (def mk ((x i64) (even-p i64)) -> i64 even-p)) 1",
                                "calls even-p, which an impl parameter of the same name shadows there",
                                xae_make_env()
                            )) of
                                true ->
                                    case al_truthy(xae_assert_err_msg(
                                        "t12-r63-spine-tail",
                                        "(def even-p ((n i64)) -> bool (fx= (fxmod n 2) 0)) (type Even (i64 p (and (even-p p) (let ((quasiquote 1)) (> (len (list quasiquote (lambda ((z Even)) z))) 0))))) 1",
                                        "may not name the refined type alias even",
                                        xae_make_env()
                                    )) of
                                        true ->
                                            case al_truthy(xae_assert_err_msg(
                                                "t12-r63-trait-value-ref",
                                                "(def even-p ((n i64)) -> bool (fx= (fxmod n 2) 0)) (trait (C a) (mk ((x a) (g (fn (i64) bool))) -> i64 (requires (funcall even-p 3))))\n       (impl (C i64) (def mk ((x i64) (even-p (fn (i64) bool))) -> i64 1)) 1",
                                                "references even-p, which an impl parameter of the same name shadows there",
                                                xae_make_env()
                                            )) of
                                                true ->
                                                    case al_truthy(xae_assert_err_msg(
                                                        "t12-r63-tp-ret",
                                                        "(def (f E) ((x E)) -> (i64 E (> E 0)) 1) 1",
                                                        "Type i64 expects 0 type arguments, got 2",
                                                        xae_make_env()
                                                    )) of
                                                        true ->
                                                            case al_truthy(xae_assert_err_msg(
                                                                "t12-r63-tp-nested",
                                                                "(def (f E) ((x E) (ys (list (? (i64 E (> E 0)))))) -> i64 1) 1",
                                                                "Type i64 expects 0 type arguments, got 2",
                                                                xae_make_env()
                                                            )) of
                                                                true ->
                                                                    case al_truthy(xae_assert_err_msg(
                                                                        "t12-r63-tp-let",
                                                                        "(def (f E) ((x E)) -> i64 (let (((y (list (i64 E (> E 0)))) (list 5))) 1)) 1",
                                                                        "Type i64 expects 0 type arguments, got 2",
                                                                        xae_make_env()
                                                                    )) of
                                                                        true ->
                                                                            case al_truthy(xae_assert_run(
                                                                                "t12-r63-tp-implicit-ok",
                                                                                "(struct (Box E) (v E)) (def f ((x (i64 E (> E 0)))) -> i64 x) (f 4)",
                                                                                4,
                                                                                xae_make_env_ct()
                                                                            )) of
                                                                                true ->
                                                                                    case al_truthy(xae_assert_run(
                                                                                        "t12-r63-nested-spec-ctr",
                                                                                        "(def f ((x i64)) -> (list (i64 p (> p 0))) (list x)) (car (f 1))",
                                                                                        1,
                                                                                        xae_make_env()
                                                                                    )) of
                                                                                        true ->
                                                                                            case al_truthy(xae_assert_err_msg(
                                                                                                "t12-r63-nested-spec-fn",
                                                                                                "(def f ((g (fn ((list (i64 p (> p 0)))) i64))) -> i64 7) 1",
                                                                                                "Type i64 expects 0 type arguments, got 2",
                                                                                                xae_make_env()
                                                                                            )) of
                                                                                                true ->
                                                                                                    case al_truthy(xae_assert_run(
                                                                                                        "t12-r63-nested-spec-ok",
                                                                                                        "(def g ((x i64)) -> (values (? (i64 r (> r 0))) i64) (values x 1)) (bind (a b) (g 2) (+ a b))",
                                                                                                        3,
                                                                                                        xae_make_env_ct()
                                                                                                    )) of
                                                                                                        true ->
                                                                                                            case al_truthy(xae_assert_err_msg(
                                                                                                                "t12-r63-impl-sig-pred",
                                                                                                                "(trait (C a) (mk ((x a)) -> i64)) (impl (C i64) (def mk ((x i64)) -> (i64 (> result 0)) x)) (mk 1)",
                                                                                                                "Impl error: method mk of trait c for i64 must return i64",
                                                                                                                xae_make_env()
                                                                                                            )) of
                                                                                                                true ->
                                                                                                                    xae_assert_err_msg(
                                                                                                                        "t12-r63-let-hygiene",
                                                                                                                        "(def even-p ((n i64)) -> bool (fx= (fxmod n 2) 0)) (type Even (i64 p (even-p p))) (def f ((even-p i64)) -> i64 (let (((x Even) 4)) x)) 1",
                                                                                                                        "let binder x calls even-p, which a local binding of the same name shadows there",
                                                                                                                        xae_make_env()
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
    end.

%% Suite 18 part 15 (Opus-2 R65): a `fn` parameter list is a list of types, and every static check reads inline
%% refinement predicates as code through `(? ...)` and into typed `let` / `bind` binder specs: free variables, carried
%% trait-contract captures, use-site hygiene and type-parameter binders alike.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_test_t12_r65() ->
    case al_truthy(xae_assert_run(
        "t12-r65-fn3-ok",
        "(def f ((g (fn (i64 bool (list i64)) i64))) -> i64 (funcall g 1 t (list 2))) (f (lambda ((a i64) (b bool) (c (list i64))) -> i64 (+ a (car c))))",
        3,
        xae_make_env()
    )) of
        true ->
            case al_truthy(xae_assert_err_msg(
                "t12-r65-fn3-nested",
                "(def f ((g (fn ((i64 q (> q 0)) bool (list i64)) i64))) -> i64 7) 1",
                "Type i64 expects 0 type arguments, got 2",
                xae_make_env()
            )) of
                true ->
                    case al_truthy(xae_assert_err_msg(
                        "t12-r65-fv-opt-lam",
                        "(type Sneak (i64 p (= ((lambda ((a (? (i64 q (= q y))))) -> (? i64) a) p) p))) 1",
                        "references free variable y",
                        xae_make_env()
                    )) of
                        true ->
                            case al_truthy(xae_assert_err_msg(
                                "t12-r65-fv-let",
                                "(type Sneak (i64 p (= (let* (((a (i64 q (= q y))) p)) a) p))) 1",
                                "references free variable y",
                                xae_make_env()
                            )) of
                                true ->
                                    case al_truthy(xae_assert_err_msg(
                                        "t12-r65-fv-bind",
                                        "(type Sneak (i64 p (= (bind ((a (i64 q (= q y))) b) (values p 1) a) p))) 1",
                                        "references free variable y",
                                        xae_make_env()
                                    )) of
                                        true ->
                                            case al_truthy(xae_assert_run(
                                                "t12-r65-fv-ok",
                                                "(type Ok (i64 p (= (let* ((k p) ((a (i64 q (= q k))) k)) a) p))) (def f ((x Ok)) -> i64 x) (f 4)",
                                                4,
                                                xae_make_env_ct()
                                            )) of
                                                true ->
                                                    case al_truthy(xae_assert_err_msg(
                                                        "t12-r65-trait-let",
                                                        "(def even-p ((n i64)) -> bool (fx= (fxmod n 2) 0))\n       (trait (C a) (m ((x a) (y i64) (g (fn (i64) bool))) -> i64 (requires (= (let (((z (i64 q (even-p q))) y)) z) y))))\n       (impl (C i64) (def m ((x i64) (y i64) (even-p (fn (i64) bool))) -> i64 y)) 1",
                                                        "calls even-p, which an impl parameter of the same name shadows there",
                                                        xae_make_env()
                                                    )) of
                                                        true ->
                                                            case al_truthy(xae_assert_err_msg(
                                                                "t12-r65-hyg-spec",
                                                                "(def even-p ((n i64)) -> bool (fx= (fxmod n 2) 0)) (type Even (i64 p (even-p p))) (def f ((even-p (fn (i64) bool)) (x (i64 q (= (let (((w Even) q)) w) q)))) -> i64 x) 1",
                                                                "let binder w calls even-p, which a local binding of the same name shadows there",
                                                                xae_make_env()
                                                            )) of
                                                                true ->
                                                                    case al_truthy(xae_assert_err_msg(
                                                                        "t12-r65-hyg-opt-let",
                                                                        "(def even-p ((n i64)) -> bool (fx= (fxmod n 2) 0)) (type Even (i64 p (even-p p))) (def f ((x i64)) -> i64 (let ((even-p 1)) (let (((a (? (i64 q (= (let (((w Even) q)) w) q)))) x)) 0))) 1",
                                                                        "let binder w calls even-p, which a local binding of the same name shadows there",
                                                                        xae_make_env()
                                                                    )) of
                                                                        true ->
                                                                            case al_truthy(xae_assert_err_msg(
                                                                                "t12-r65-tp-spec",
                                                                                "(def (f E) ((x i64)) -> i64 (funcall (lambda ((a (i64 q (= (let (((b (i64 E (> E 0))) q)) b) q)))) -> i64 a) x)) 1",
                                                                                "Type i64 expects 0 type arguments, got 2",
                                                                                xae_make_env()
                                                                            )) of
                                                                                true ->
                                                                                    case al_truthy(xae_assert_run(
                                                                                        "t12-r65-alias-nested-ctr",
                                                                                        "(type A (i64 p (= (let (((b (list (i64 q (> q 0)))) (list p))) p) p))) (def f ((x A)) -> i64 x) (f 5)",
                                                                                        5,
                                                                                        xae_make_env()
                                                                                    )) of
                                                                                        true ->
                                                                                            xae_assert_err_msg(
                                                                                                "t12-r65-alias-nested-uniq",
                                                                                                "(type A (i64 p (= (let (((b (!vec (i64 q (> q 0)))) (!vec p))) p) p))) 1",
                                                                                                "Type i64 expects 0 type arguments, got 2",
                                                                                                xae_make_env()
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
    end.

%% Suite 18 part 16 (Opus-2 R65): a `type` head in an expression calls a local, whose arguments are code to every check
%% and whose first argument is no alias header; a module helper inside `(? spec)` or `(values spec ...)` is qualified
%% while a parameter of the same name stays the parameter.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_test_t12_r65_decl() ->
    case al_truthy(xae_assert_err_msg(
        "t12-r65-type-call-hyg",
        "(def even-p ((n i64)) -> bool (fx= (fxmod n 2) 0)) (type Even (i64 p (even-p p))) (def f ((even-p (fn (i64) bool)) (type (fn (i64) i64)) (y i64)) -> i64 (type (let (((a Even) y)) a))) 1",
        "let binder a calls even-p, which a local binding of the same name shadows there",
        xae_make_env()
    )) of
        true ->
            case al_truthy(xae_assert_run(
                "t12-r65-type-call-ok",
                "(def f ((type (fn (i64 i64) i64)) (p i64)) -> i64 (type (+ 0 p) (let (((a (i64 p (> p 0))) p)) a))) (f (lambda ((u i64) (v i64)) -> i64 v) 3)",
                3,
                xae_make_env_ct()
            )) of
                true ->
                    case al_truthy(xae_assert_run(
                        "t12-r65-mod-param-lex",
                        "(module M (export f g) (def- lim ((x i64)) -> bool (= x 999))\n         (def f ((lim (fn (i64) bool)) (x (? (i64 p (funcall lim p))))) -> (? i64) x)\n         (def g ((lim (fn (i64) bool)) (x i64)) -> (values (i64 p (funcall lim p)) i64) (values x 1)))\n       (import M)\n       (bind (a b) (M/g (lambda ((z i64)) -> bool (> z 0)) 6) (+ a (M/f (lambda ((z i64)) -> bool (> z 0)) 5)))",
                        11,
                        xae_make_env_ct()
                    )) of
                        true ->
                            xae_assert_err_msg(
                                "t12-r65-mod-opt-helper",
                                "(module M (export f) (def- pos-p ((x i64)) -> bool (> x 0)) (def f ((x (? (i64 p (pos-p p))))) -> (? i64) x))\n       (import M)\n       (M/f -5)",
                                "Contract violation (requires) in m/f",
                                xae_make_env_ct()
                            );
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Suite 18 part 17 (Opus-2 R67): a refined type heading a two-element `-> (T pred)` return contributes its predicate
%% (an inline spec and `(? ...)` too, on a trait method as well) and its spec is code to the hygiene and type-parameter
%% walks; a capability clause before `ensures` keeps `result` in scope, and a lambda's leading `(ensures ...)` is a call.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_test_t12_r67() ->
    case al_truthy(xae_assert_err_msg(
        "t12-r67-ret2-spec",
        "(def f ((x i64)) -> ((i64 q (> q 0)) (< result 10)) x) (f -5)",
        "Contract violation (ensures) in f",
        xae_make_env_ct()
    )) of
        true ->
            case al_truthy(xae_assert_err_msg(
                "t12-r67-ret2-opt-alias",
                "(def even-p ((n i64)) -> bool (fx= (fxmod n 2) 0)) (type Even (i64 p (even-p p)))\n       (def f ((x (? i64))) -> ((? Even) (or (null result) (< result 10))) x) (f 3)",
                "Contract violation (ensures) in f",
                xae_make_env_ct()
            )) of
                true ->
                    case al_truthy(xae_assert_run(
                        "t12-r67-ret2-ok",
                        "(def f ((x (? i64))) -> ((? (i64 q (> q 0))) (or (null result) (< result 10))) x) (list (f nil) (f 4))",
                        [nil, 4],
                        xae_make_env_ct()
                    )) of
                        true ->
                            case al_truthy(xae_assert_err_msg(
                                "t12-r67-trait-ret2",
                                "(trait (C a) (g ((x a) (y i64)) -> ((i64 q (> q 0)) (< result 10))))\n       (impl (C i64) (def g ((x i64) (y i64)) -> ((i64 q (> q 0)) (< result 10)) y)) (g 0 -5)",
                                "Contract violation (ensures) in g",
                                xae_make_env_ct()
                            )) of
                                true ->
                                    case al_truthy(xae_assert_err_msg(
                                        "t12-r67-ret2-hyg",
                                        "(def even-p ((n i64)) -> bool (fx= (fxmod n 2) 0)) (type Even (i64 p (even-p p)))\n       (def f ((even-p (fn (i64) bool)) (x i64)) -> ((i64 q (= (let (((w Even) q)) w) q)) (> result 0)) x) 1",
                                        "let binder w calls even-p, which a local binding of the same name shadows there",
                                        xae_make_env()
                                    )) of
                                        true ->
                                            case al_truthy(xae_assert_err_msg(
                                                "t12-r67-ret2-tp",
                                                "(def (f E) ((x i64)) -> ((i64 q (= (let (((b (i64 E (> E 0))) q)) b) q)) (> result 0)) x) 1",
                                                "Type i64 expects 0 type arguments, got 2",
                                                xae_make_env()
                                            )) of
                                                true ->
                                                    case al_truthy(xae_assert_err_msg(
                                                        "t12-r67-cap-ensures",
                                                        "(def result ((n i64)) -> bool (fx= (fxmod n 2) 0)) (type R (i64 p (result p)))\n       (def f ((x i64)) -> (fn (i64) bool) !io (ensures (= (let (((w R) x)) w) x)) (lambda ((z i64)) -> bool t)) 1",
                                                        "let binder w calls result, which a local binding of the same name shadows there",
                                                        xae_make_env()
                                                    )) of
                                                        true ->
                                                            case al_truthy(xae_assert_err_msg(
                                                                "t12-r67-cap-list-ensures",
                                                                "(def result ((n i64)) -> bool (fx= (fxmod n 2) 0)) (type R (i64 p (result p)))\n       (def f ((x i64)) -> (fn (i64) bool) (!io) (ensures (= (let (((w R) x)) w) x)) (lambda ((z i64)) -> bool t)) 1",
                                                                "let binder w calls result, which a local binding of the same name shadows there",
                                                                xae_make_env()
                                                            )) of
                                                                true ->
                                                                    case al_truthy(xae_assert_err_msg(
                                                                        "t12-r67-trait-cap-ensures",
                                                                        "(def result ((n i64)) -> bool (fx= (fxmod n 2) 0)) (type R (i64 p (result p)))\n       (trait (C a) (m ((x a) (y i64)) -> (fn (i64) bool) !io (ensures (= (let (((w R) y)) w) y)))) 1",
                                                                        "let binder w calls result, which a local binding of the same name shadows there",
                                                                        xae_make_env()
                                                                    )) of
                                                                        true ->
                                                                            xae_assert_run(
                                                                                "t12-r67-lam-ensures-call",
                                                                                "(def result ((n i64)) -> bool (fx= (fxmod n 2) 0)) (type R (i64 p (result p)))\n       (def f ((ensures (fn (i64) i64)) (x i64)) -> i64 (funcall (lambda ((y i64)) -> i64 (ensures (let (((w R) y)) w)) y) x))\n       (f (lambda ((z i64)) -> i64 z) 4)",
                                                                                4,
                                                                                xae_make_env_ct()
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
    end.

%% Suite 18 part 18 (Opus-2 R67): module rewriting qualifies a module helper inside a macro template's `(? spec)`,
%% one-slot `(values spec)` and two-element `((spec) pred)` returns, keeps a parameter a parameter inside a compound
%% `(T pred)` head, rewrites a required trait method's `(T pred)` return as its impls' are, and scopes a typed `let`
%% binder over its own spec.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_test_t12_r67_mod() ->
    case al_truthy(xae_assert_err_msg(
        "t12-r67-tpl-opt-ret",
        "(def pos-p ((x i64)) -> bool t)\n       (module M (export mk pos-p) (def pos-p ((x i64)) -> bool (> x 0))\n         (defmacro mk (nm) `(def ,nm ((x i64)) -> (? (i64 p (pos-p p))) x)))\n       (import M :as ma) (ma/mk f) (f -5)",
        "Contract violation (ensures) in f",
        xae_make_env_ct()
    )) of
        true ->
            case al_truthy(xae_assert_err_msg(
                "t12-r67-tpl-values1-ret",
                "(def pos-p ((x i64)) -> bool t)\n       (module M (export mk pos-p) (def pos-p ((x i64)) -> bool (> x 0))\n         (defmacro mk (nm) `(def ,nm ((x i64)) -> (values (i64 p (pos-p p))) x)))\n       (import M :as ma) (ma/mk f) (f -5)",
                "Contract violation (ensures) in f",
                xae_make_env_ct()
            )) of
                true ->
                    case al_truthy(xae_assert_err_msg(
                        "t12-r67-tpl-ret2",
                        "(def pos-p ((x i64)) -> bool t)\n       (module M (export mk pos-p) (def pos-p ((x i64)) -> bool (> x 0))\n         (defmacro mk (nm) `(def ,nm ((x i64)) -> ((i64 p (pos-p p)) (< result 10)) x)))\n       (import M :as ma) (ma/mk f) (f -5)",
                        "Contract violation (ensures) in f",
                        xae_make_env_ct()
                    )) of
                        true ->
                            case al_truthy(xae_assert_run(
                                "t12-r67-mod-ret2-param",
                                "(module M (export f g) (def- lim ((x i64)) -> bool (= x 999))\n         (def f ((lim (fn (i64) bool)) (x i64)) -> ((i64 p (funcall lim p)) (< result 10)) x)\n         (def g ((lim (fn (i64) bool)) (x (? i64))) -> ((? (i64 p (funcall lim p))) (or (null result) (< result 10))) x))\n       (import M)\n       (+ (M/f (lambda ((z i64)) -> bool (> z 0)) 5) (M/g (lambda ((z i64)) -> bool (> z 0)) 4))",
                                9,
                                xae_make_env_ct()
                            )) of
                                true ->
                                    case al_truthy(xae_assert_run(
                                        "t12-r67-mod-trait-ret2",
                                        "(def pos-p ((x i64)) -> bool t)\n       (module M (export C g) (def- pos-p ((x i64)) -> bool (> x 0))\n         (trait (C a) (g ((x a) (y i64)) -> (i64 (pos-p result))))\n         (impl (C i64) (def g ((x i64) (y i64)) -> (i64 (pos-p result)) y)))\n       (import M) (M/g 0 5)",
                                        5,
                                        xae_make_env_ct()
                                    )) of
                                        true ->
                                            case al_truthy(xae_assert_err_msg(
                                                "t12-r67-mod-trait-ret2-trap",
                                                "(def pos-p ((x i64)) -> bool t)\n       (module M (export C g) (def- pos-p ((x i64)) -> bool (> x 0))\n         (trait (C a) (g ((x a) (y i64)) -> (i64 (pos-p result))))\n         (impl (C i64) (def g ((x i64) (y i64)) -> (i64 (pos-p result)) y)))\n       (import M) (M/g 0 -5)",
                                                "Contract violation (ensures) in m/g",
                                                xae_make_env_ct()
                                            )) of
                                                true ->
                                                    case al_truthy(xae_assert_run(
                                                        "t12-r67-mod-let-self",
                                                        "(module M (export f) (def- lim ((x i64)) -> bool (= x 999))\n         (def f ((x i64)) -> i64\n           (+ (let (((lim (i64 p (= p lim))) x)) lim) (let* (((lim (i64 p (= p lim))) x)) lim)\n              (par-let (((lim (i64 p (= p lim))) x)) lim))))\n       (import M) (M/f 5)",
                                                        15,
                                                        xae_make_env_ct()
                                                    )) of
                                                        true ->
                                                            xae_assert_run(
                                                                "t12-r67-tpl-let-self",
                                                                "(module M (export mk) (def- lim ((x i64)) -> bool (= x 999))\n         (defmacro mk (nm) `(def ,nm ((x i64)) -> i64 (let* ((y x) ((lim (i64 p (= p lim))) y)) lim))))\n       (import M :as ma) (ma/mk f) (f 5)",
                                                                5,
                                                                xae_make_env_ct()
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
    end.

%% Suite 18 part 19 (Opus-2 R69): a module macro template's compound return head beside an unquoted predicate, and an
%% unquoted typed parameter or binder name, qualify the module helper; `result` in a template lambda's return stays
%% `result`; a two-element return's atom other than `result` is a type argument; refined record fields are checked.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_test_t12_r69() ->
    case al_truthy(xae_assert_err_msg(
        "t12-r69-tpl-ret2-hole",
        "(def pos-p ((x i64)) -> bool t)\n       (module M (export mk pos-p) (def pos-p ((x i64)) -> bool (> x 0))\n         (defmacro mk (nm pred) `(def ,nm ((x i64)) -> ((i64 p (pos-p p)) ,pred) x)))\n       (import M :as ma) (ma/mk f (< result 10)) (f -5)",
        "Contract violation (ensures) in f",
        xae_make_env_ct()
    )) of
        true ->
            case al_truthy(xae_assert_err_msg(
                "t12-r69-tpl-ret2-opt-hole",
                "(def pos-p ((x i64)) -> bool t)\n       (module M (export mk pos-p) (def pos-p ((x i64)) -> bool (> x 0))\n         (defmacro mk (nm pred) `(def ,nm ((x (? i64))) -> ((? (i64 p (pos-p p))) ,pred) x)))\n       (import M :as ma) (ma/mk f (or (null result) (< result 10))) (f -5)",
                "Contract violation (ensures) in f",
                xae_make_env_ct()
            )) of
                true ->
                    case al_truthy(xae_assert_run(
                        "t12-r69-tpl-param-hole",
                        "(module M (export mk pos-p) (def pos-p ((x i64)) -> bool (> x 0))\n         (defmacro mk (nm p) `(def ,nm ((,p (i64 q (pos-p q)))) -> i64 ,p)))\n       (import M :as ma) (ma/mk f x) (f 5)",
                        5,
                        xae_make_env_ct()
                    )) of
                        true ->
                            case al_truthy(xae_assert_err_msg(
                                "t12-r69-tpl-let-hole",
                                "(def pos-p ((x i64)) -> bool t)\n       (module M (export mk pos-p) (def pos-p ((x i64)) -> bool (> x 0))\n         (defmacro mk (nm v) `(def ,nm ((x i64)) -> i64 (let (((,v (i64 p (pos-p p))) x)) ,v))))\n       (import M :as ma) (ma/mk f z) (f -5)",
                                "Contract violation (let) in let",
                                xae_make_env_ct()
                            )) of
                                true ->
                                    case al_truthy(xae_assert_err_msg(
                                        "t12-r69-tpl-mvlet-hole",
                                        "(def pos-p ((x i64)) -> bool t)\n       (module M (export mk pos-p) (def pos-p ((x i64)) -> bool (> x 0))\n         (defmacro mk (nm a) `(def ,nm ((x i64)) -> i64 (mv-let ((,a (i64 p (pos-p p))) b) (values x 1) (+ ,a b)))))\n       (import M :as ma) (ma/mk f z) (f -5)",
                                        "Contract violation (mv-let) in mv-let",
                                        xae_make_env_ct()
                                    )) of
                                        true ->
                                            case al_truthy(xae_assert_err_msg(
                                                "t12-r69-tpl-lam-result",
                                                "(module M (export mk) (def- result ((x i64)) -> bool (fx= x 999))\n         (defmacro mk (nm) `(def ,nm ((x i64)) -> i64 (funcall (lambda ((y i64)) -> (i64 (< result 10)) y) x))))\n       (import M :as ma) (ma/mk f) (f 5)",
                                                "i64 expects 0 type arguments, got 1",
                                                xae_make_env()
                                            )) of
                                                true ->
                                                    case al_truthy(xae_assert_err_msg(
                                                        "t12-r69-trait-ret2-atom",
                                                        "(def even-p ((n i64)) -> bool (fx= (fxmod n 2) 0)) (type Even (i64 p (even-p p)))\n       (trait (C a) (g ((x a) (b bool) (y i64)) -> (Even b)))\n       (impl (C i64) (def g ((x i64) (b bool) (y i64)) -> i64 y)) (g 0 nil 4)",
                                                        "even expects 0 type arguments, got 1",
                                                        xae_make_env_ct()
                                                    )) of
                                                        true ->
                                                            case al_truthy(xae_assert_err_msg(
                                                                "t12-r69-rec-nested-field",
                                                                "(def f ((r (record (:in (record (:port :opt (? (i64 p (> p 0))))))))) -> i64 1) (f (map ':in (map ':port -5)))",
                                                                "Contract violation (requires) in f",
                                                                xae_make_env_ct()
                                                            )) of
                                                                true ->
                                                                    xae_assert_run(
                                                                        "t12-r69-rec-field-ok",
                                                                        "(def f ((r (record (:in (record (:port :opt (? (i64 p (> p 0))))))))) -> i64 1) (f (map ':in (map ':port 5)))",
                                                                        1,
                                                                        xae_make_env_ct()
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
    end.

%% Suite 18 part 20 (Opus-2 R71): record field specs take the free-variable, use-site hygiene and type-parameter
%% checks inside a refined alias predicate, a record alias, a `def` parameter and a typed `let`, an inline record field
%% typed with a refined alias takes the hygiene check, and a quoted datum is no return predicate.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_test_t12_r71() ->
    case al_truthy(xae_assert_err_msg(
        "t12-r71-alias-rec-fv",
        "(type Bad (i64 p (let (((r (record (:k (i64 q (= q y))))) (map ':k p))) t)))\n       (def f ((x Bad) (y i64)) -> i64 x) (f 5 99)",
        "references free variable y",
        xae_make_env()
    )) of
        true ->
            case al_truthy(xae_assert_err_msg(
                "t12-r71-record-alias-fv",
                "(type E (record (:k (i64 q (= q y))))) (def f ((r E) (y i64)) -> i64 (get r ':k)) (f (map ':k 5) 99)",
                "references free variable y",
                xae_make_env()
            )) of
                true ->
                    case al_truthy(xae_assert_err_msg(
                        "t12-r71-def-rec-hyg",
                        "(def even-p ((n i64)) -> bool (fx= (fxmod n 2) 0)) (type Even (i64 p (even-p p)))\n       (def f ((even-p (fn (i64) bool)) (r (record (:port (i64 p (let (((a Even) p)) (> a 0))))))) -> i64\n         (get r ':port))\n       (f (lambda ((n i64)) -> bool t) (map ':port 3))",
                        "calls even-p, which a local binding",
                        xae_make_env_ct()
                    )) of
                        true ->
                            case al_truthy(xae_assert_err_msg(
                                "t12-r71-let-rec-tparam",
                                "(def (f a) ((x i64)) -> i64\n         (let (((r (record (:port (i64 p (let (((b (i64 a (> a 0))) p)) (> b 0)))))) (map ':port x))) (get r ':port)))\n       (f 5)",
                                "Type i64 expects 0 type arguments, got 2",
                                xae_make_env()
                            )) of
                                true ->
                                    case al_truthy(xae_assert_err_msg(
                                        "t12-r71-inline-rec-alias-hyg",
                                        "(def even-p ((n i64)) -> bool (fx= (fxmod n 2) 0)) (type Even (i64 p (even-p p)))\n       (def f ((even-p (fn (i64) bool)) (r (record (:port Even)))) -> i64 (get r ':port))\n       (f (lambda ((n i64)) -> bool t) (map ':port 3))",
                                        "calls even-p, which a local binding",
                                        xae_make_env_ct()
                                    )) of
                                        true ->
                                            xae_assert_err_msg(
                                                "t12-r71-def-port-quote",
                                                "(type Port (i64 p (> p 0))) (def f ((x i64)) -> (Port 'foo) x) (f -5)",
                                                "port expects 0 type arguments, got 1",
                                                xae_make_env_ct()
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
    end.

%% Suite 18 part 21 (Opus-2 R71): module and module macro rewriting read the type argument behind a template's hole
%% return head as a type, record field specs under the scope their checks see, and `result` beside an imported
%% parameterized `Result` as the return predicate.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_test_t12_r71_mod() ->
    case al_truthy(xae_assert_run(
        "t12-r71-tpl-hole-box",
        "(module M (export mk Box make-Box) (struct (Box a) (v a))\n         (defmacro mk (nm ty) `(def ,nm ((Box i64)) -> (,ty (Box i64)) (list (make-Box Box)))))\n       (import M :as ma) (ma/mk f list) (len (f 1))",
        1,
        xae_make_env()
    )) of
        true ->
            case al_truthy(xae_assert_run(
                "t12-r71-tpl-hole-spec-private-p",
                "(module M (export mk pos-p) (def- p ((x i64)) -> i64 x) (def pos-p ((x i64)) -> bool (> x 0))\n         (defmacro mk (nm ty) `(def ,nm ((x (? i64))) -> (,ty (i64 p (pos-p p))) x)))\n       (import M :as ma) (ma/mk f ?) (f 5)",
                5,
                xae_make_env_ct()
            )) of
                true ->
                    case al_truthy(xae_assert_run(
                        "t12-r71-mod-rec-lim",
                        "(module M (export f) (def- lim ((x i64)) -> bool (= x 999))\n         (def f ((lim (fn (i64) bool)) (r (record (:port (i64 p (funcall lim p)))))) -> i64 (get r ':port)))\n       (import M :as ma) (ma/f (lambda ((n i64)) -> bool (> n 0)) (map ':port 5))",
                        5,
                        xae_make_env_ct()
                    )) of
                        true ->
                            case al_truthy(xae_assert_err_msg(
                                "t12-r71-tpl-rec-ret2",
                                "(def pos-p ((x i64)) -> bool t)\n       (module M (export mk pos-p) (def pos-p ((x i64)) -> bool (> x 0))\n         (defmacro mk (nm pred) `(def ,nm ((x i64)) -> ((record (:port (i64 p (pos-p p)))) ,pred) (map ':port x))))\n       (import M :as ma) (ma/mk g (has result ':port)) (g -5)",
                                "Contract violation (ensures) in g",
                                xae_make_env_ct()
                            )) of
                                true ->
                                    xae_assert_run(
                                        "t12-r71-result-mod-import",
                                        "(module R2 (export Result Ok Err) (data (Result a e) (Ok (v a)) (Err (m e))))\n       (import R2) (type Port (i64 p (> p 0))) (def f ((x i64)) -> (Port result) x) (f 5)",
                                        5,
                                        xae_make_env_ct()
                                    );
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Suite 18 part 22 (Opus-2 R73): a nested `lambda`'s `(Alias pred)` return takes the free-variable check, a refined `let`
%% in a record alias's field spec is enforced on a `let` binder, record alias cycles are rejected, and a record alias's
%% field specs take the declaration's type-parameter check and the use-site hygiene check.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_test_t12_r73() ->
    Ev = "(def even-p ((n i64)) -> bool (fx= (fxmod n 2) 0)) (type Even (i64 p (even-p p)))\n             (type RecLet (record (:k (i64 p (let (((z Even) p)) t)))))",
    case al_truthy(xae_assert_err_msg(
        "t12-r73-recalias-lam-alias-ret-fv",
        "(type Port (i64 n (> n 0)))\n         (type BadRec (record (:k (i64 p (fx> (funcall (lambda ((x i64)) -> (Port (= result y)) x) p) 0)))))\n         (def f ((r BadRec) (y i64)) -> i64 (get r ':k)) (f (map ':k 5) 99)",
        "references free variable y",
        xae_make_env()
    )) of
        true ->
            case al_truthy(xae_assert_err_msg(
                "t12-r73-alias-lam-alias-ret-fv",
                "(type Port (i64 n (> n 0))) (type Bad (i64 p (fx> (funcall (lambda ((x i64)) -> (Port (= result y)) x) p) 0)))\n         (def f ((x Bad) (y i64)) -> i64 x) (f 5 99)",
                "references free variable y",
                xae_make_env()
            )) of
                true ->
                    case al_truthy(xae_assert_err_msg(
                        "t12-r73-reclet-let",
                        (Ev ++ " (let (((r RecLet) (map ':k 3))) (get r ':k))"),
                        "Contract violation (let) in let",
                        xae_make_env_ct()
                    )) of
                        true ->
                            case al_truthy(xae_assert_run(
                                "t12-r73-reclet-ok",
                                (Ev ++ " (let (((r RecLet) (map ':k 4))) (get r ':k))"),
                                4,
                                xae_make_env_ct()
                            )) of
                                true ->
                                    case al_truthy(xae_assert_err_msg(
                                        "t12-r73-recloop",
                                        "(type RecLoop (record (:k (i64 p (let (((r RecLoop) (map ':k p))) t)))))\n         (def f ((r RecLoop)) -> i64 (get r ':k)) (f (map ':k 5))",
                                        "may not name the refined type alias recloop",
                                        xae_make_env_ct()
                                    )) of
                                        true ->
                                            case al_truthy(xae_assert_err_msg(
                                                "t12-r73-mutual",
                                                "(type RecA (record (:k (i64 p (let (((a Bad) p)) t))))) (type Bad (i64 q (let (((r RecA) (map ':k q))) t)))\n         (def f ((r RecA)) -> i64 (get r ':k)) (f (map ':k 5))",
                                                "refinement predicate of bad may not name the refined type alias reca",
                                                xae_make_env_ct()
                                            )) of
                                                true ->
                                                    case al_truthy(xae_assert_err_msg(
                                                        "t12-r73-rece-let-hyg",
                                                        "(def even-p ((n i64)) -> bool (fx= (fxmod n 2) 0)) (type Even (i64 p (even-p p)))\n         (type RecE (record (:k (i64 p (let (((a Even) p)) (> a 0))))))\n         (def f ((even-p (fn (i64) bool)) (x i64)) -> i64 (let (((r RecE) (map ':k x))) (get r ':k)))\n         (f (lambda ((n i64)) -> bool t) 3)",
                                                        "calls even-p, which a local binding",
                                                        xae_make_env_ct()
                                                    )) of
                                                        true ->
                                                            case al_truthy(xae_assert_err_msg(
                                                                "t12-r73-recg-tparam",
                                                                "(type (RecG a) (record (:k (i64 p (let (((b (i64 a (> a 0))) p)) (> b 0)))))) 5",
                                                                "Type i64 expects 0 type arguments, got 2",
                                                                xae_make_env()
                                                            )) of
                                                                true ->
                                                                    xae_assert_run(
                                                                        "t12-r73-recg-ok",
                                                                        "(type (RecG a) (record (:k (i64 p (let (((b (i64 q (> q 0))) p)) (> b 0)))) (:v a)))\n         (def f ((r (RecG i64))) -> i64 (get r ':k)) (f (map ':k 5 ':v 1))",
                                                                        5,
                                                                        xae_make_env_ct()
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
    end.

%% Suite 18 part 23 (Opus-2 R73): behind a module macro template's hole head, a type mentioning `result` or a record
%% field item stays a type and every wrapper item qualifies its spec's helper; an exported record alias over a private
%% helper and a module `((? Port) result)` return beside a 0-arity `Result` are rejected.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_test_t12_r73_mod() ->
    Dc = "(def pos-p ((x i64)) -> bool t) (module M (export mk pos-p) (def pos-p ((x i64)) -> bool (> x 0))",
    case al_truthy(xae_assert_run(
        "t12-r73-tpl-hole-box-result",
        "(module M (export mk Box make-Box Box-v Result make-Result Result-v) (struct Result (v i64)) (struct (Box a) (v a))\n           (defmacro mk (nm ty) `(def ,nm ((Box (? (Box Result)))) -> (,ty (Box Result)) Box)))\n         (import M :as ma) (ma/mk f ?) (let ((b (f (ma/make-Box (ma/make-Result 7))))) (ma/Result-v (ma/Box-v b)))",
        7,
        xae_make_env_ct()
    )) of
        true ->
            case al_truthy(xae_assert_run(
                "t12-r73-tpl-hole-i64-result",
                "(module M (export mk pos-p) (def- i64 ((x i64)) -> i64 x) (def pos-p ((x i64)) -> bool (> x 0))\n           (defmacro mk (nm ty) `(def ,nm ((x (? i64))) -> (,ty (i64 result (pos-p result))) x)))\n         (import M :as ma) (ma/mk f ?) (f 5)",
                5,
                xae_make_env_ct()
            )) of
                true ->
                    case al_truthy(xae_assert_run(
                        "t12-r73-tpl-hole-field-item",
                        "(module M (export mk pos-p) (def- p ((x i64)) -> i64 x) (def pos-p ((x i64)) -> bool (> x 0))\n           (defmacro mk (nm ty) `(def ,nm ((x i64)) -> (,ty (:port (i64 p (pos-p p)))) (map ':port x))))\n         (import M :as ma) (ma/mk f record) (get (f 5) ':port)",
                        5,
                        xae_make_env_ct()
                    )) of
                        true ->
                            case al_truthy(xae_assert_err_msg(
                                "t12-r73-tpl-hole-values-decoy",
                                (Dc ++ " (defmacro mk (nm ty) `(def ,nm ((x i64)) -> (,ty (i64 p (pos-p p)) i64) (values x 1))))\n                 (import M :as ma) (ma/mk f values) (mv-let (a b) (f -5) a)"),
                                "Contract violation (ensures) in f",
                                xae_make_env_ct()
                            )) of
                                true ->
                                    case al_truthy(xae_assert_err_msg(
                                        "t12-r73-tpl-hole-param-decoy",
                                        (Dc ++ " (defmacro mk (nm ty) `(def ,nm ((x (,ty (i64 p (pos-p p))))) -> i64 (if (null x) 0 x))))\n                 (import M :as ma) (ma/mk f ?) (f -5)"),
                                        "Contract violation (requires) in f",
                                        xae_make_env_ct()
                                    )) of
                                        true ->
                                            case al_truthy(xae_assert_err_msg(
                                                "t12-r73-mod-rec-export-private",
                                                "(module M (export Cfg) (def- pos-p ((x i64)) -> bool (> x 0)) (type Cfg (record (:port (i64 p (pos-p p))))))\n         (import M :as ma) 5",
                                                "exported refined type alias m/cfg calls private symbol pos-p",
                                                xae_make_env()
                                            )) of
                                                true ->
                                                    xae_assert_err_msg(
                                                        "t12-r73-mod-opt-result-0ary",
                                                        "(module M (export f Result make-Result) (struct Result (v i64)) (type Port (i64 p (> p 0)))\n           (def f ((x i64)) -> ((? Port) result) x))\n         (import M :as ma) (ma/f -5)",
                                                        "invalid type expression ((? m/port) m/result)",
                                                        xae_make_env_ct()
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
    end.

%% Suite 18 part 24 (Opus-2 R74): with Wave-T18D container-element refinements, a container element or key typed with
%% a refined alias and a container alias take the use-site hygiene check, an element spec in a refinement position is a
%% refinement while one inside a `fn` parameter list is the type application it spells, `match` patterns bind only
%% their variables in the capture check, and a record alias whose field types reach it again is cyclic.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_test_t12_r74() ->
    Ev = "(def even-p ((n i64)) -> bool (fx= (fxmod n 2) 0)) (type Even (i64 p (even-p p)))",
    case al_truthy(xae_assert_err_msg(
        "t12-r74-ctr-elem-hyg",
        (Ev ++ " (def f ((even-p (fn (i64) bool)) (v (vec Even))) -> i64 (len v)) 1"),
        "calls even-p, which a local binding of the same name shadows there",
        xae_make_env()
    )) of
        true ->
            case al_truthy(xae_assert_err_msg(
                "t12-r74-ctr-key-hyg",
                (Ev ++ " (def f ((even-p (fn (i64) bool)) (m (map Even str))) -> i64 (len m)) 1"),
                "calls even-p, which a local binding of the same name shadows there",
                xae_make_env()
            )) of
                true ->
                    case al_truthy(xae_assert_err_msg(
                        "t12-r74-ctr-alias-hyg",
                        (Ev ++ " (type Evens (list Even)) (def f ((even-p (fn (i64) bool)) (v Evens)) -> i64 (len v)) 1"),
                        "calls even-p, which a local binding of the same name shadows there",
                        xae_make_env()
                    )) of
                        true ->
                            case al_truthy(xae_assert_run(
                                "t12-r74-ctr-hyg-ok",
                                (Ev ++ " (type Evens (list Even)) (def f ((ev (fn (i64) bool)) (v (vec Even)) (w Evens)) -> i64 (+ (len v) (len w)))\n                 (f (lambda ((n i64)) -> bool t) (vec 2 4) (list 6))"),
                                3,
                                xae_make_env_ct()
                            )) of
                                true ->
                                    case al_truthy(xae_assert_run(
                                        "t12-r74-ctr-spec-ok",
                                        "(def f ((m (map str (i64 p (> p 0))))) -> i64 (len m)) (f (map \"a\" 1))",
                                        1,
                                        xae_make_env()
                                    )) of
                                        true ->
                                            case al_truthy(xae_assert_err_msg(
                                                "t12-r74-fv-match",
                                                "(type M (i64 p (match p (1 t) (_ (= p y))))) 1",
                                                "references free variable y",
                                                xae_make_env()
                                            )) of
                                                true ->
                                                    case al_truthy(xae_assert_run(
                                                        "t12-r74-fv-match-ok",
                                                        "(type M (i64 p (match p (1 t) (_ nil)))) (def f ((x M)) -> i64 x) (f 1)",
                                                        1,
                                                        xae_make_env_ct()
                                                    )) of
                                                        true ->
                                                            xae_assert_err_msg(
                                                                "t12-r74-rec-self-cycle",
                                                                "(type L (record (:v i64) (:next :opt (? L)))) (def f ((x L)) -> i64 (get x ':v)) (f (map ':v 5))",
                                                                "cyclic type alias l",
                                                                xae_make_env()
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
    end.

%% Suite 18 part 25 (T21 eval parity): lambda inline refinements, container-element refinements and write checks under
%% --check-contracts, record-alias hygiene expansion, generic Cfg shadow, and vector literals in refinement predicates.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_test_t12_t21pc() ->
    Pt = "(type Port (i64 p (and (>= p 1) (<= p 65535)))) (type Ports (vec Port))",
    case al_truthy(xae_assert_run(
        "t21-lam-inline-ok-and-trap",
        (Pt ++ " (def try1 (f) !try (at (xa-try f) 1))\n                  (let ((hi (lambda ((x Port (> x 1023))) (+ x 1)))\n                        (pos (lambda ((x i64 (> x 0)) (y i64)) (+ x y))))\n                    (list (try1 (lambda () (funcall hi 8080)))\n                          (try1 (lambda () (funcall hi 80)))\n                          (try1 (lambda () (funcall pos 1 2)))\n                          (try1 (lambda () (funcall pos 0 2)))))"),
        [
            8081,
            "Type error: lambda parameter x failed refinement check",
            3,
            "Type error: lambda parameter x failed refinement check"
        ],
        xae_make_env()
    )) of
        true ->
            case al_truthy(xae_assert_err_msg(
                "t21-ctr-list-param-trap",
                (Pt ++ " (def f ((xs (list Port))) -> i64 (len xs)) (f (list 80 0))"),
                "Contract violation (requires) in f",
                xae_make_env_ct()
            )) of
                true ->
                    case al_truthy(xae_assert_err_msg(
                        "t21-ctr-vec-param-trap",
                        (Pt ++ " (def f ((xs (vec Port))) -> i64 (len xs)) (f (vec 80 70000))"),
                        "Contract violation (requires) in f",
                        xae_make_env_ct()
                    )) of
                        true ->
                            case al_truthy(xae_assert_err_msg(
                                "t21-ctr-pvec-param-trap",
                                (Pt ++ " (def f ((xs (pvec Port))) -> i64 (pvec-len xs)) (f (pvec-push (pvec-empty) 0))"),
                                "Contract violation (requires) in f",
                                xae_make_env_ct()
                            )) of
                                true ->
                                    case al_truthy(xae_assert_err_msg(
                                        "t21-ctr-map-param-trap",
                                        (Pt ++ " (def f ((m (map str Port))) -> i64 (len m)) (f (map \"a\" 0))"),
                                        "Contract violation (requires) in f",
                                        xae_make_env_ct()
                                    )) of
                                        true ->
                                            case al_truthy(xae_assert_err_msg(
                                                "t21-ctr-ret-trap",
                                                (Pt ++ " (def mk ((n i64)) -> (list Port) (list 1 n)) (mk 0)"),
                                                "Contract violation (ensures) in mk",
                                                xae_make_env_ct()
                                            )) of
                                                true ->
                                                    case al_truthy(xae_assert_err_msg(
                                                        "t21-ctr-write-vec-set",
                                                        (Pt ++ " (def w ((xs (vec Port)) (v i64)) -> (vec i64) (vec-set xs 0 v)) (w (vec 80) 0)"),
                                                        "Contract violation: vec-set element written into xs failed refinement check",
                                                        xae_make_env_ct()
                                                    )) of
                                                        true ->
                                                            case al_truthy(xae_assert_err_msg(
                                                                "t21-ctr-write-put-map",
                                                                (Pt ++ " (def w ((m (map str Port)) (v i64)) -> (map str i64) (put m \"a\" v)) (w (map) 0)"),
                                                                "Contract violation: put element written into m failed refinement check",
                                                                xae_make_env_ct()
                                                            )) of
                                                                true ->
                                                                    case al_truthy(xae_assert_err_msg(
                                                                        "t21-ctr-write-pvec-push",
                                                                        (Pt ++ " (def w ((xs (pvec Port)) (v i64)) -> (pvec i64) (pvec-push xs v)) (w (pvec-empty) 0)"),
                                                                        "Contract violation: pvec-push element written into xs failed refinement check",
                                                                        xae_make_env_ct()
                                                                    )) of
                                                                        true ->
                                                                            case al_truthy(xae_assert_run(
                                                                                "t21-ctr-unchecked-no-trap",
                                                                                (Pt ++ " (def f ((xs (list Port))) -> i64 (len xs))\n                  (def w ((xs (vec Port)) (v i64)) -> (vec i64) (vec-set xs 0 v))\n                  (list (f (list 0)) (w (vec 80) 0))"),
                                                                                [1, al_vec([0])],
                                                                                xae_make_env()
                                                                            )) of
                                                                                true ->
                                                                                    case al_truthy(xae_assert_err_msg(
                                                                                        "t21-rec-alias-hyg-inline",
                                                                                        "(def pos-p ((x i64)) -> bool (> x 0)) (type E (record (:port (i64 p (pos-p p)))))\n         (def f ((r E) (pos-p (fn (i64) bool))) -> i64 0) 0",
                                                                                        "calls pos-p, which a local binding of the same name shadows there",
                                                                                        xae_make_env()
                                                                                    )) of
                                                                                        true ->
                                                                                            case al_truthy(xae_assert_err_msg(
                                                                                                "t21-rec-alias-hyg-ref",
                                                                                                "(def pos-p ((x i64)) -> bool (> x 0)) (type Pos (i64 p (pos-p p))) (type E (record (:port Pos)))\n         (def f ((r E) (pos-p (fn (i64) bool))) -> i64 0) 0",
                                                                                                "calls pos-p, which a local binding of the same name shadows there",
                                                                                                xae_make_env()
                                                                                            )) of
                                                                                                true ->
                                                                                                    case al_truthy(xae_assert_run(
                                                                                                        "t21-rec-alias-cfg-tparam-ok",
                                                                                                        "(def pos-p ((x i64)) -> bool (> x 0)) (type Pos (i64 p (pos-p p))) (type Cfg (record (:port Pos)))\n         (def (id Cfg) ((x Cfg) (pos-p i64)) -> Cfg x) (id 42 0)",
                                                                                                        42,
                                                                                                        xae_make_env()
                                                                                                    )) of
                                                                                                        true ->
                                                                                                            case al_truthy(xae_assert_run(
                                                                                                                "t21-veclit-in-ref-pred",
                                                                                                                "(type Len3 (i64 x (= x (len #(1 2 3))))) (def f ((n Len3)) -> i64 n) (f 3)",
                                                                                                                3,
                                                                                                                xae_make_env_ct()
                                                                                                            )) of
                                                                                                                true ->
                                                                                                                    case al_truthy(xae_assert_err_msg(
                                                                                                                        "t21-opt-recal-hyg-def",
                                                                                                                        "(def ok-p ((n i64)) -> bool (> n 0)) (type Cfg (record (:p (i64 v (ok-p v))))) (type OptCfg (? Cfg))\n         (def f ((c OptCfg) (ok-p (fn (i64) bool))) -> i64 0) 0",
                                                                                                                        "refinement predicate expanded in def f calls ok-p",
                                                                                                                        xae_make_env()
                                                                                                                    )) of
                                                                                                                        true ->
                                                                                                                            case al_truthy(xae_assert_err_msg(
                                                                                                                                "t21-opt-recal-hyg-lam",
                                                                                                                                "(def ok-p ((n i64)) -> bool (> n 0)) (type Cfg (record (:p (i64 v (ok-p v))))) (type OptCfg (? Cfg))\n         (let ((ok-p (lambda ((x i64)) -> bool t))) (funcall (lambda ((c OptCfg)) -> i64 0) nil))",
                                                                                                                                "refinement predicate expanded in lambda calls ok-p",
                                                                                                                                xae_make_env()
                                                                                                                            )) of
                                                                                                                                true ->
                                                                                                                                    case al_truthy(xae_assert_err_msg(
                                                                                                                                        "t21-opt-recal-hyg-vec",
                                                                                                                                        "(def ok-p ((n i64)) -> bool (> n 0)) (type Cfg (record (:p (i64 v (ok-p v))))) (type OptCfg (? Cfg))\n         (def f ((cs (vec OptCfg)) (ok-p (fn (i64) bool))) -> i64 (len cs)) 0",
                                                                                                                                        "refinement predicate expanded in def f calls ok-p",
                                                                                                                                        xae_make_env()
                                                                                                                                    )) of
                                                                                                                                        true ->
                                                                                                                                            case al_truthy(xae_assert_err_msg(
                                                                                                                                                "t21-forbid-op-in-type-qq-vec",
                                                                                                                                                "(type Bad (i64 x (vecp `#(1 ,(__xae_b_eq x 1))))) 0",
                                                                                                                                                "Forbidden internal compiler op in user code: __xae_b_eq",
                                                                                                                                                xae_make_env()
                                                                                                                                            )) of
                                                                                                                                                true ->
                                                                                                                                                    case al_truthy(xae_assert_err_msg(
                                                                                                                                                        "t21-forbid-op-in-type-veclit",
                                                                                                                                                        "(type Bad (i64 x (equal #((__xa_contract_fail \"boom\")) #(1)))) 0",
                                                                                                                                                        "Forbidden internal compiler op in user code: __xa_contract_fail",
                                                                                                                                                        xae_make_env()
                                                                                                                                                    )) of
                                                                                                                                                        true ->
                                                                                                                                                            case (xae_t12_mems_name(["a", "b", "c"], "") =:= "'a | 'b | 'c") of
                                                                                                                                                                true ->
                                                                                                                                                                    case (xae_t12s_uniq(["a", "b", "a", "c", "b"], nil) =:= ["a", "b", "c"]) of
                                                                                                                                                                        true ->
                                                                                                                                                                            case al_truthy(xae_t12s_subset_p(["a", "c"], ["c", "b", "a"])) of
                                                                                                                                                                                true ->
                                                                                                                                                                                    case (not al_truthy(xae_t12s_subset_p(["a", "d"], ["c", "b", "a"]))) of
                                                                                                                                                                                        true ->
                                                                                                                                                                                            case (xae_t12_missing(["a", "b", "c"], ["b"], nil) =:= ["a", "c"]) of
                                                                                                                                                                                                true ->
                                                                                                                                                                                                    case (xae_pt_dedup(["str", 1, "str", "bool", 1], nil) =:= ["str", 1, "bool"]) of
                                                                                                                                                                                                        true ->
                                                                                                                                                                                                            case (xae_xat_unsanitize_loop(
                                                                                                                                                                                                                xae_xat_sanitize("m/foo-bar_z"),
                                                                                                                                                                                                                0,
                                                                                                                                                                                                                al_len(xae_xat_sanitize("m/foo-bar_z")),
                                                                                                                                                                                                                ""
                                                                                                                                                                                                            ) =:= "m/foo-bar_z") of
                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                    begin
                                                                                                                                                                                                                        V600 = xae_t12_nest_ty("(vec ", 600, "i64", ")"),
                                                                                                                                                                                                                        L600 = xae_t12_nest_ty("(list ", 600, "i64", ")"),
                                                                                                                                                                                                                        P600 = xae_t12_nest_ty("(pvec ", 600, "i64", ")"),
                                                                                                                                                                                                                        Pr600 = xae_t12_nest_ty("(pair i64 ", 600, "i64", ")"),
                                                                                                                                                                                                                        case al_truthy(xae_assert_run(
                                                                                                                                                                                                                            "t12-deep-vec-type-linear",
                                                                                                                                                                                                                            ("(def f ((x " ++ V600 ++ ")) -> i64 0) (f (vec))"),
                                                                                                                                                                                                                            0,
                                                                                                                                                                                                                            xae_make_env()
                                                                                                                                                                                                                        )) of
                                                                                                                                                                                                                            true ->
                                                                                                                                                                                                                                case al_truthy(xae_assert_run(
                                                                                                                                                                                                                                    "t12-deep-list-type-linear",
                                                                                                                                                                                                                                    ("(def f ((x " ++ L600 ++ ")) -> i64 0) (f nil)"),
                                                                                                                                                                                                                                    0,
                                                                                                                                                                                                                                    xae_make_env()
                                                                                                                                                                                                                                )) of
                                                                                                                                                                                                                                    true ->
                                                                                                                                                                                                                                        case al_truthy(xae_assert_run(
                                                                                                                                                                                                                                            "t12-deep-pvec-type-linear",
                                                                                                                                                                                                                                            ("(def f ((x " ++ P600 ++ ")) -> i64 0) (f (pvec-empty))"),
                                                                                                                                                                                                                                            0,
                                                                                                                                                                                                                                            xae_make_env()
                                                                                                                                                                                                                                        )) of
                                                                                                                                                                                                                                            true ->
                                                                                                                                                                                                                                                case al_truthy(xae_assert_run(
                                                                                                                                                                                                                                                    "t12-deep-pair-type-linear",
                                                                                                                                                                                                                                                    ("(def f ((x " ++ Pr600 ++ ")) -> i64 0) (f (cons 1 2))"),
                                                                                                                                                                                                                                                    0,
                                                                                                                                                                                                                                                    xae_make_env()
                                                                                                                                                                                                                                                )) of
                                                                                                                                                                                                                                                    true ->
                                                                                                                                                                                                                                                        case al_truthy(xae_assert_err_msg(
                                                                                                                                                                                                                                                            "t12-lazy-vec-disp-err",
                                                                                                                                                                                                                                                            "(def g ((x (vec (vec i64) 2))) -> i64 (len x)) (def f ((y (vec (vec i64)))) -> i64 (g y)) 0",
                                                                                                                                                                                                                                                            "argument to g expected (vec (vec i64) 2), got (vec (vec i64))",
                                                                                                                                                                                                                                                            xae_make_env()
                                                                                                                                                                                                                                                        )) of
                                                                                                                                                                                                                                                            true ->
                                                                                                                                                                                                                                                                xae_test_t12_sc_linear();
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
                                                                                                                                                                                                            end;
                                                                                                                                                                                                        false -> nil
                                                                                                                                                                                                    end;
                                                                                                                                                                                                false -> nil
                                                                                                                                                                                            end;
                                                                                                                                                                                        false -> nil
                                                                                                                                                                                    end;
                                                                                                                                                                                false -> nil
                                                                                                                                                                            end;
                                                                                                                                                                        false -> nil
                                                                                                                                                                    end;
                                                                                                                                                                false -> nil
                                                                                                                                                            end;
                                                                                                                                                        false -> nil
                                                                                                                                                    end;
                                                                                                                                                false -> nil
                                                                                                                                            end;
                                                                                                                                        false -> nil
                                                                                                                                    end;
                                                                                                                                false -> nil
                                                                                                                            end;
                                                                                                                        false -> nil
                                                                                                                    end;
                                                                                                                false -> nil
                                                                                                            end;
                                                                                                        false -> nil
                                                                                                    end;
                                                                                                false -> nil
                                                                                            end;
                                                                                        false -> nil
                                                                                    end;
                                                                                false -> nil
                                                                            end;
                                                                        false -> nil
                                                                    end;
                                                                false -> nil
                                                            end;
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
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

%% Verify O(N) short-circuit `and`/`or` auditing and narrowing parity across deep right/left chains in T12 and T12s.
% local
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_test_t12_sc_linear() ->
    RAnd = xae_t12_nest_ty("(and t ", 2000, "1", ")"),
    ROr = xae_t12_nest_ty("(or nil ", 2000, "1", ")"),
    LAnd = xae_t12_nest_ty("(and ", 2000, "t", " t)"),
    IfAnd = ("(def f ((v (vec i64))) -> i64 (if " ++ xae_t12_nest_ty("(and (> (len v) 0) ", 1000, "t", ")") ++ " 1 2)) (f (vec 1))"),
    case al_truthy(xae_assert_run("t12-sc-right-and-2000-linear", RAnd, 1, xae_make_env())) of
        true ->
            case al_truthy(xae_assert_run("t12-sc-right-or-2000-linear", ROr, 1, xae_make_env())) of
                true ->
                    case al_truthy(xae_assert_run("t12-sc-left-and-2000-linear", LAnd, true, xae_make_env())) of
                        true ->
                            case al_truthy(xae_assert_run("t12s-sc-if-and-1000-linear", IfAnd, 1, xae_make_env())) of
                                true ->
                                    case al_truthy(xae_assert_run(
                                        "t12-sc-nested-and-narrows-ok",
                                        "(def g ((x 'a)) -> sym x) (def f ((x (or 'a 'b))) -> sym (if (and (and (eq x 'a) t) t) (g x) 'a)) (f 'a)",
                                        a,
                                        xae_make_env()
                                    )) of
                                        true ->
                                            case al_truthy(xae_assert_err_msg(
                                                "t12-sc-nested-or-narrows-err",
                                                "(def g ((x 'a)) -> sym x) (def f ((x (or 'a 'b))) -> sym (if (or (or (eq x 'a) nil) nil) 'a (g x))) 0",
                                                "argument to g expected 'a, got 'b",
                                                xae_make_env()
                                            )) of
                                                true ->
                                                    xae_assert_run(
                                                        "t12-sc-cond-and-narrows-ok",
                                                        "(def g ((x 'a)) -> sym x) (def f ((x (or 'a 'b))) -> sym (cond ((and (eq x 'a) t) (g x)) (t 'a))) (f 'a)",
                                                        a,
                                                        xae_make_env()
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
    end.

%% Build a D-deep nested type expression string `pfx...pfx + leaf + sfx...sfx` in O(D) for regression tests.
% local
% -spec xae_t12_nest_ty(string(), integer(), string(), string()) -> string().
xae_t12_nest_ty(Pfx, D, Leaf, Sfx) ->
    xae_t12_nest_ty_loop(Pfx, D, Leaf, Sfx, nil, nil).

%% Tail-recursive chunk accumulator for `xae-t12-nest-ty`.
% local
% -spec xae_t12_nest_ty_loop(string(), integer(), string(), string(), list(string()), list(string())) -> string().
xae_t12_nest_ty_loop(Pfx, D, Leaf, Sfx, Pfxs, Sfxs) ->
    case (D =< 0) of
        true -> bytes_concat(xae_rev_append(Pfxs, al_cons(Leaf, Sfxs)));
        false -> xae_t12_nest_ty_loop(Pfx, al_wrap((D - 1)), Leaf, Sfx, al_cons(Pfx, Pfxs), al_cons(Sfx, Sfxs))
    end.

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_wrap(X) when is_integer(X) ->
    ((X + (1 bsl 60)) band ((1 bsl 61) - 1)) - (1 bsl 60).

al_vec(Xs) -> {al_vec, Xs}.

al_len(nil) -> 0;
al_len({al_vec, L}) -> length(L);
al_len(M) when is_map(M) -> map_size(M);
al_len(L) when is_list(L) -> length(L);
al_len(B) when is_binary(B) -> byte_size(B).

al_cons(H, nil) -> [H];
al_cons(H, T) -> [H | T].

