% [Alien pure view (erlang) | 11 fns, 0 structs | 11 effectful]
-module(alien_mod).
-export([xae_test_t15/0, xae_test_t15_mp_traits/0, xae_test_t15_mp_errors/0, xae_test_t15_assoc/0, xae_test_t15_modules/0, xae_test_t15_records_rt/0, xae_test_t15_records_static/0, xae_test_t15_records_refine/0, xae_test_t15_rev_regress/0, xae_test_t15_mrev_om1_om4/0, xae_test_t15_mrev_om4d_om5/0]).

%% Suite 19: Wave-T15 reference-evaluator tests. Split into focused groups to stay well below the function cap.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_test_t15() ->
    case al_truthy(xae_test_t15_mp_traits()) of
        true ->
            case al_truthy(xae_test_t15_mp_errors()) of
                true ->
                    case al_truthy(xae_test_t15_assoc()) of
                        true ->
                            case al_truthy(xae_test_t15_modules()) of
                                true ->
                                    case al_truthy(xae_test_t15_records_rt()) of
                                        true ->
                                            case al_truthy(xae_test_t15_records_static()) of
                                                true ->
                                                    case al_truthy(xae_test_t15_records_refine()) of
                                                        true ->
                                                            case al_truthy(xae_test_t15_rev_regress()) of
                                                                true ->
                                                                    case al_truthy(xae_test_t15_mrev_om1_om4()) of
                                                                        true ->
                                                                            xae_test_t15_mrev_om4d_om5();
                                                                        false -> nil
                                                                    end;
                                                                false -> nil
                                                            end;
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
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

%% Suite 19 part 1: multi-parameter traits, concrete & parameterized impls, return-only resolution via
%% typed let / declared return / callee parameter / cons / lambda return, and (def- ...) concrete impls.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_test_t15_mp_traits() ->
    case al_truthy(xae_assert_run(
        "t15-convert-concrete-and-want",
        "(trait (Convert a b) (convert ((x a)) -> b))\n       (impl (Convert i64 str) (def convert ((x i64)) -> str (number-to-string x)))\n       (impl (Convert str i64) (def convert ((x str)) -> i64 (string-to-number x)))\n       (def join2 ((x str) (y str)) -> str (cat x y))\n       (def ret-str ((n i64)) -> str (convert n))\n       (def mk-pair ((n i64)) -> (pair i64 str) (cons n (convert n)))\n       (let* (((s str) (convert 42))\n              ((k i64) (convert \"99\"))\n              (p (mk-pair 7)))\n         (list s k (ret-str 5) (join2 s (convert 8)) (car p) (cdr p)))",
        ["42", 99, "5", "428", 7, "7"],
        xae_make_env()
    )) of
        true ->
            case al_truthy(xae_assert_run(
                "t15-pimpl-pair-and-where",
                "(trait (Show a) (shw ((v a)) -> str))\n       (impl (Show i64) (def shw ((v i64)) -> str (number-to-string v)))\n       (impl (Show str) (def shw ((v str)) -> str v))\n       (trait (Convert a b) (convert ((x a)) -> b))\n       (impl ((a Show) (b Show)) (Convert (pair a b) str)\n         (def convert ((x (pair a b))) -> str (cat (shw (car x)) (cat \",\" (shw (cdr x))))))\n       (def (id-conv a b :where (Convert a b)) ((x a) (y b)) -> b y)\n       (let (((p (pair i64 str)) (cons 1 \"x\")))\n         (let (((s str) (convert p)))\n           (id-conv p s)))",
                "1,x",
                xae_make_env()
            )) of
                true ->
                    case al_truthy(xae_assert_run(
                        "t15-arg-determined-mp-dispatch",
                        "(trait (Combine a b) (comb ((x a) (y b)) -> str))\n       (impl (Combine i64 str) (def comb ((x i64) (y str)) -> str (cat (number-to-string x) y)))\n       (impl (Combine str i64) (def comb ((x str) (y i64)) -> str (cat x (number-to-string y))))\n       (list (comb 3 \"a\") (comb \"b\" 4))",
                        ["3a", "b4"],
                        xae_make_env()
                    )) of
                        true ->
                            case al_truthy(xae_assert_run(
                                "t15-impl-defminus-is-concrete",
                                "(trait (Tag a) (tag ((x a)) -> i64))\n       (impl (Tag i64) (def- tag ((x i64)) -> i64 (+ x 1)))\n       (tag 41)",
                                42,
                                xae_make_env()
                            )) of
                                true ->
                                    xae_assert_run(
                                        "t15-lambda-return-want",
                                        "(trait (Convert a b) (convert ((x a)) -> b))\n       (impl (Convert i64 str) (def convert ((x i64)) -> str (number-to-string x)))\n       (let ((f (lambda ((n i64)) -> str (convert n))))\n         (funcall f 123))",
                                        "123",
                                        xae_make_env()
                                    );
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Suite 19 part 2: multi-parameter trait diagnostics (duplicates, missing param mention, arity, overlap,
%% unanchored blanket, non-linear pattern, empty :where, keyword tparam, undetermined param, header ambiguity).
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_test_t15_mp_errors() ->
    case al_truthy(xae_assert_err_msg(
        "t15-dup-trait-tparam",
        "(trait (Bad a a) (m ((x a)) -> a))",
        "declares type parameter a twice",
        xae_make_env()
    )) of
        true ->
            case al_truthy(xae_assert_err_msg(
                "t15-method-missing-tparam",
                "(trait (Convert a b) (m ((x a)) -> a))",
                "does not mention type parameter b",
                xae_make_env()
            )) of
                true ->
                    case al_truthy(xae_assert_err_msg(
                        "t15-impl-arity-mismatch",
                        "(trait (Convert a b) (convert ((x a)) -> b))\n       (impl (Convert i64) (def convert ((x i64)) -> i64 x))",
                        "expects 2 type arguments, got 1",
                        xae_make_env()
                    )) of
                        true ->
                            case al_truthy(xae_assert_err_msg(
                                "t15-overlap-concrete-blanket",
                                "(trait (Convert a b) (convert ((x a)) -> b))\n       (impl (Convert i64 str) (def convert ((x i64)) -> str \"a\"))\n       (impl (a) (Convert a str) (def convert ((x a)) -> str \"b\"))",
                                "overlapping impls of trait convert",
                                xae_make_env()
                            )) of
                                true ->
                                    case al_truthy(xae_assert_err_msg(
                                        "t15-unanchored-blanket",
                                        "(trait (Convert a b) (convert ((x a)) -> b))\n       (impl (a b) (Convert a b) (def convert ((x a)) -> b x))",
                                        "must anchor at least one position",
                                        xae_make_env()
                                    )) of
                                        true ->
                                            case al_truthy(xae_assert_err_msg(
                                                "t15-nonlinear-pattern",
                                                "(trait (Convert a b) (convert ((x a)) -> b))\n       (impl (a) (Convert (list a) a) (def convert ((x (list a))) -> a (car x)))",
                                                "occurs twice in the target",
                                                xae_make_env()
                                            )) of
                                                true ->
                                                    case al_truthy(xae_assert_err_msg(
                                                        "t15-empty-where",
                                                        "(def (f a :where) ((x a)) -> a x)",
                                                        ":where needs at least one constraint",
                                                        xae_make_env()
                                                    )) of
                                                        true ->
                                                            case al_truthy(xae_assert_err_msg(
                                                                "t15-keyword-tparam",
                                                                "(def (f :foo) ((x i64)) -> i64 x)",
                                                                "keyword :foo is not a type parameter",
                                                                xae_make_env()
                                                            )) of
                                                                true ->
                                                                    case al_truthy(xae_assert_err_msg(
                                                                        "t15-undetermined-return-only",
                                                                        "(trait (Convert a b) (convert ((x a)) -> b))\n       (impl (Convert i64 str) (def convert ((x i64)) -> str \"s\"))\n       (convert 42)",
                                                                        "cannot determine type parameter b of trait convert",
                                                                        xae_make_env()
                                                                    )) of
                                                                        true ->
                                                                            case al_truthy(xae_assert_err_msg(
                                                                                "t15-hdr-ambiguity",
                                                                                "(trait (Seq c) (:type Elem) (seq-len ((xs c)) -> i64))\n       (def (g c :where (Seq c)) ((e (Elem c))) -> i64 0)",
                                                                                "not determined by its parameters or result",
                                                                                xae_make_env()
                                                                            )) of
                                                                                true ->
                                                                                    case al_truthy(xae_assert_err_msg(
                                                                                        "t15-lead-space-struct-rej",
                                                                                        "(struct | rec:c| (x i64))",
                                                                                        "names may not start with a space",
                                                                                        xae_make_env()
                                                                                    )) of
                                                                                        true ->
                                                                                            xae_assert_err_msg(
                                                                                                "t15-lead-space-alias-rej",
                                                                                                "(type | bad| i64)",
                                                                                                "names may not start with a space",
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

%% Suite 19 part 3: associated types, bindings, bounds, projections, and rejection of !, refined, missing, and colliding bindings.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_test_t15_assoc() ->
    case al_truthy(xae_assert_run(
        "t15-assoc-seq-basic",
        "(trait (Seq c)\n         (:type Elem)\n         (seq-head ((xs c)) -> (? Elem))\n         (seq-len ((xs c)) -> i64))\n       (impl (a) (Seq (list a))\n         (:type Elem a)\n         (def seq-head ((xs (list a))) -> (? a) (if (null xs) nil (car xs)))\n         (def seq-len ((xs (list a))) -> i64 (len xs)))\n       (impl (Seq str)\n         (:type Elem i64)\n         (def seq-head ((xs str)) -> (? i64) (if (fx= (len xs) 0) nil (byte xs 0)))\n         (def seq-len ((xs str)) -> i64 (len xs)))\n       (def (first-or c :where (Seq c)) ((xs c) (d (Elem c))) -> (Elem c)\n         (let ((h (seq-head xs))) (if (null h) d h)))\n       (+ (first-or (list 4 5) 0) (first-or \"A\" 0))",
        69,
        xae_make_env()
    )) of
        true ->
            case al_truthy(xae_assert_err_msg(
                "t15-assoc-missing-binding",
                "(trait (Seq c) (:type Elem) (seq-len ((xs c)) -> i64))\n       (impl (Seq str) (def seq-len ((xs str)) -> i64 (len xs)))",
                "does not bind associated type elem",
                xae_make_env()
            )) of
                true ->
                    case al_truthy(xae_assert_err_msg(
                        "t15-assoc-unique-binding-rej",
                        "(trait (Seq c) (:type Elem) (seq-len ((xs c)) -> i64))\n       (impl (Seq str) (:type Elem !map) (def seq-len ((xs str)) -> i64 (len xs)))",
                        "cannot be bound to a unique type",
                        xae_make_env()
                    )) of
                        true ->
                            case al_truthy(xae_assert_err_msg(
                                "t15-assoc-refined-binding-rej",
                                "(type Port (i64 p (and (>= p 1) (<= p 65535))))\n       (trait (Seq c) (:type Elem) (seq-len ((xs c)) -> i64))\n       (impl (Seq str) (:type Elem Port) (def seq-len ((xs str)) -> i64 (len xs)))",
                                "cannot be bound to the refined alias",
                                xae_make_env()
                            )) of
                                true ->
                                    case al_truthy(xae_assert_err_msg(
                                        "t15-assoc-namespace-collide",
                                        "(struct Elem (v i64))\n       (trait (Seq c) (:type Elem) (seq-len ((xs c)) -> i64))",
                                        "collides with type elem",
                                        xae_make_env()
                                    )) of
                                        true ->
                                            xae_assert_err_msg(
                                                "t15-assoc-outside-constrained-scope",
                                                "(trait (Seq c) (:type Elem) (seq-len ((xs c)) -> i64))\n       (def bad ((x (Elem str))) -> i64 0)",
                                                "used outside a trait-constrained scope",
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
    end.

%% Suite 19 part 4: module flattening for multi-parameter traits, associated types, :where, and records.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_test_t15_modules() ->
    case al_truthy(xae_assert_run(
        "t15-module-mp-and-assoc",
        "(module m\n         (export Seq seq-len)\n         (trait (Seq c)\n           (:type Elem)\n           (seq-len ((xs c)) -> i64))\n         (impl (Seq str)\n           (:type Elem i64)\n           (def seq-len ((xs str)) -> i64 (len xs))))\n       (import m)\n       (seq-len \"hello\")",
        5,
        xae_make_env()
    )) of
        true ->
            xae_assert_run(
                "t15-module-record-type",
                "(module cfg\n         (export Config get-host)\n         (type Config (record (:host str) (:port i64) (:timeout :opt i64)))\n         (def get-host ((c Config)) -> str (get c ':host)))\n       (import cfg)\n       (get-host (map ':host \"localhost\" ':port 8080))",
                "localhost",
                xae_make_env()
            );
        false -> nil
    end.

%% Suite 19 part 5: structural record runtime guards (params, returns, lambdas, struct fields), open & optional keys, !record.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_test_t15_records_rt() ->
    case al_truthy(xae_assert_run(
        "t15-record-config-demo",
        "(type Port (i64 p (and (>= p 1) (<= p 65535))))\n       (type Config (record (:host str) (:port Port) (:tls (? bool)) (:timeout :opt i64)))\n       (def endpoint ((c Config)) -> str (cat (get c ':host) (cat \":\" (number-to-string (get c ':port)))))\n       (def timeout-ms ((c Config)) -> i64 (get-or c ':timeout 5000))\n       (def secure ((c Config)) -> Config (put c ':port 443))\n       (def (get-host r) ((cfg (record (:host str) &open r))) -> str (get cfg ':host))\n       (def (with-host r) ((cfg (record (:host str) &open r)) (h str)) -> (record (:host str) &open r)\n         (put cfg ':host h))\n       (let* (((c Config) (map ':host \"127.0.0.1\" ':port 8080 ':tls nil))\n              (c2 (with-host (secure c) \"example.org\")))\n         (+ (get c2 ':port) (+ (len (get-host c2)) (timeout-ms c2))))",
        5454,
        xae_make_env()
    )) of
        true ->
            case al_truthy(xae_assert_run(
                "t15-record-open-and-unique",
                "(def read-h ((c (record (:host str) &open))) -> str (get c ':host))\n       (def bump ((c (!record (:host str) (:port i64)))) -> (!record (:host str) (:port i64))\n         (put c ':port 443))\n       (def merged () -> (record (:a i64) (:b str))\n         (map-merge (map ':a 1 ':b \"old\") (map ':b \"new\")))\n       (def opt-check ((c (record (:k :opt i64)))) -> i64\n         (if (has c ':k) (get c ':k) (get-or c ':k 77)))\n       (list (read-h (map ':host \"a\" ':extra 99))\n             (get (bump (map ':host \"b\" ':port 80)) ':port)\n             (get (merged) ':b)\n             (opt-check (map ':k 12))\n             (opt-check (map))\n             (len (map-keys (merged))))",
                ["a", 443, "new", 12, 77, 2],
                xae_make_env()
            )) of
                true ->
                    case al_truthy(xae_assert_run(
                        "t15-record-list-literal-into-container-param",
                        "(type Entry (record (:k i64) (:v str)))\n       (def ksum ((rs (list Entry))) -> i64 (len rs))\n       (def kfirst ((rs (vec Entry))) -> i64 (get (vec-ref rs 0) ':k))\n       (list (ksum (list (map ':k 1 ':v \"a\") (map ':k 2 ':v \"b\"))) (kfirst (vec (map ':k 5 ':v \"x\"))))",
                        [2, 5],
                        xae_make_env()
                    )) of
                        true ->
                            case al_truthy(xae_assert_err_msg(
                                "t15-record-list-literal-untyped-elem-rej",
                                "(type Entry (record (:k i64) (:v str)))\n       (def ksum ((rs (list Entry))) -> i64 (len rs))\n       (def g (x) -> i64 (ksum (list (map ':k 1 ':v \"a\") x)))",
                                "container holding a record",
                                xae_make_env()
                            )) of
                                true ->
                                    case al_truthy(xae_assert_err_msg(
                                        "t15-record-list-literal-shadowed-list-rej",
                                        "(type Entry (record (:k i64) (:v str)))\n       (def ksum ((rs (list Entry))) -> i64 (len rs))\n       (def g ((list (fn (any) any))) -> i64 (ksum (list (map ':k 1 ':v \"a\"))))",
                                        "container holding a record",
                                        xae_make_env()
                                    )) of
                                        true ->
                                            case al_truthy(xae_assert_err(
                                                "t15-record-param-guard-missing-key",
                                                "(def f ((c (record (:host str) (:port i64)))) -> str (get c ':host))\n       (def untyped (x) x)\n       (f (untyped (map ':host \"a\")))",
                                                xae_make_env()
                                            )) of
                                                true ->
                                                    case al_truthy(xae_assert_err(
                                                        "t15-record-param-guard-extra-key-closed",
                                                        "(def f ((c (record (:host str)))) -> str (get c ':host))\n       (def untyped (x) x)\n       (f (untyped (map ':host \"a\" ':extra 1)))",
                                                        xae_make_env()
                                                    )) of
                                                        true ->
                                                            case al_truthy(xae_assert_err(
                                                                "t15-record-param-guard-bad-opt-val",
                                                                "(def f ((c (record (:host str) (:timeout :opt i64)))) -> str (get c ':host))\n       (def untyped (x) x)\n       (f (untyped (map ':host \"a\" ':timeout \"bad\")))",
                                                                xae_make_env()
                                                            )) of
                                                                true ->
                                                                    case al_truthy(xae_assert_err(
                                                                        "t15-record-lambda-guard-reject",
                                                                        "(let ((f (lambda ((c (record (:host str)))) -> str (get c ':host))))\n         (def untyped (x) x)\n         (funcall f (untyped (map ':host 123))))",
                                                                        xae_make_env()
                                                                    )) of
                                                                        true ->
                                                                            xae_assert_err(
                                                                                "t15-record-struct-field-guard-reject",
                                                                                "(struct Holder (cfg (record (:host str))))\n       (def untyped (x) x)\n       (make-holder (untyped (map ':host 99)))",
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

%% Suite 19 part 6: R-list static record diagnostics (malformed field, non-keyword key, duplicate key, unknown key,
%% wrong put type, missing required key, delete required key, unguarded let cast, record as impl target, depth > 16).
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_test_t15_records_static() ->
    case al_truthy(xae_assert_err_msg(
        "t15-rec-malformed-field",
        "(type Bad (record (:host)))",
        "malformed record field",
        xae_make_env()
    )) of
        true ->
            case al_truthy(xae_assert_err_msg(
                "t15-rec-non-keyword-key",
                "(type Bad (record (host str)))",
                "record key must be a keyword symbol",
                xae_make_env()
            )) of
                true ->
                    case al_truthy(xae_assert_err_msg(
                        "t15-rec-dup-key",
                        "(type Bad (record (:host str) (:host i64)))",
                        "duplicate record key :host",
                        xae_make_env()
                    )) of
                        true ->
                            case al_truthy(xae_assert_err_msg(
                                "t15-rec-unknown-key-get",
                                "(type Cfg (record (:host str) (:port i64)))\n       (def f ((c Cfg)) -> i64 (get c ':prot))",
                                "record has no key :prot",
                                xae_make_env()
                            )) of
                                true ->
                                    case al_truthy(xae_assert_err_msg(
                                        "t15-rec-wrong-put-val",
                                        "(type Cfg (record (:host str) (:port i64)))\n       (def f ((c Cfg)) -> Cfg (put c ':port \"nope\"))",
                                        "record key :port expects i64, got str",
                                        xae_make_env()
                                    )) of
                                        true ->
                                            case al_truthy(xae_assert_err_msg(
                                                "t15-rec-missing-req-key-lit",
                                                "(type Cfg (record (:host str) (:port i64)))\n       (def f () -> Cfg (map ':host \"a\"))",
                                                "record is missing required key :port",
                                                xae_make_env()
                                            )) of
                                                true ->
                                                    case al_truthy(xae_assert_err_msg(
                                                        "t15-rec-del-required-key",
                                                        "(type Cfg (record (:host str) (:timeout :opt i64)))\n       (def f ((c Cfg)) -> Cfg (del c ':host))",
                                                        "cannot delete required record key :host",
                                                        xae_make_env()
                                                    )) of
                                                        true ->
                                                            case al_truthy(xae_assert_err_msg(
                                                                "t15-rec-unguarded-let-cast",
                                                                "(type Cfg (record (:host str)))\n       (def f (x) -> str (let (((c Cfg) x)) (get c ':host)))",
                                                                "cannot cast an untyped value into (record ...) at a let binder",
                                                                xae_make_env()
                                                            )) of
                                                                true ->
                                                                    case al_truthy(xae_assert_err_msg(
                                                                        "t15-rec-any-into-named-row-rej",
                                                                        "(def (f r) ((c (record (:host str) &open r))) -> str (get c ':host))\n       (def g (x) -> str (f x))",
                                                                        "record with a named row variable",
                                                                        xae_make_env()
                                                                    )) of
                                                                        true ->
                                                                            case al_truthy(xae_assert_err_msg(
                                                                                "t15-rec-as-impl-target-rej",
                                                                                "(type Cfg (record (:host str)))\n       (trait (Show a) (shw ((v a)) -> str))\n       (impl (Show Cfg) (def shw ((v Cfg)) -> str (get v ':host)))",
                                                                                "structural record type cannot be an impl target",
                                                                                xae_make_env()
                                                                            )) of
                                                                                true ->
                                                                                    case al_truthy(xae_assert_err_msg(
                                                                                        "t15-rec-reserved-struct-name",
                                                                                        "(struct record (x i64))",
                                                                                        "invalid type name record",
                                                                                        xae_make_env()
                                                                                    )) of
                                                                                        true ->
                                                                                            case al_truthy(xae_assert_err_msg(
                                                                                                "t15-rec-misplaced-open",
                                                                                                "(type Bad (record &open (:host str)))",
                                                                                                "&open must end a record type",
                                                                                                xae_make_env()
                                                                                            )) of
                                                                                                true ->
                                                                                                    case al_truthy(xae_assert_err_msg(
                                                                                                        "t15-rec-depth-over-16",
                                                                                                        "(type R0 (record (:a i64))) (type R1 (record (:a R0))) (type R2 (record (:a R1)))\n       (type R3 (record (:a R2))) (type R4 (record (:a R3))) (type R5 (record (:a R4)))\n       (type R6 (record (:a R5))) (type R7 (record (:a R6))) (type R8 (record (:a R7)))\n       (type R9 (record (:a R8))) (type R10 (record (:a R9))) (type R11 (record (:a R10)))\n       (type R12 (record (:a R11))) (type R13 (record (:a R12))) (type R14 (record (:a R13)))\n       (type R15 (record (:a R14))) (type R16 (record (:a R15)))\n       (def f ((x R16)) -> i64 0)",
                                                                                                        "nests deeper than 16 levels",
                                                                                                        xae_make_env()
                                                                                                    )) of
                                                                                                        true ->
                                                                                                            case al_truthy(xae_assert_err_msg(
                                                                                                                "t15-rec-dotted-tail",
                                                                                                                "(def f ((r (record (:a i64) . bad))) -> i64 1) 1",
                                                                                                                "malformed record type tail bad",
                                                                                                                xae_make_env()
                                                                                                            )) of
                                                                                                                true ->
                                                                                                                    xae_assert_err_msg(
                                                                                                                        "t15-rec-open-dotted-tail",
                                                                                                                        "(def f ((r (record &open . bad))) -> i64 1) 1",
                                                                                                                        "&open must end a record type",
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

%% Suite 19 part 7: record-alias refinements under --check-contracts (required + optional absent/present).
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_test_t15_records_refine() ->
    case al_truthy(xae_assert_run(
        "t15-rec-refine-ok-and-absent-opt",
        "(type Port (i64 p (and (>= p 1) (<= p 65535))))\n       (type Cfg (record (:host str) (:port Port) (:alt :opt Port)))\n       (def f ((c Cfg)) -> i64 (get c ':port))\n       (list (f (map ':host \"a\" ':port 8080))\n             (f (map ':host \"a\" ':port 443 ':alt 8443)))",
        [8080, 443],
        xae_make_env_ct()
    )) of
        true ->
            case al_truthy(xae_assert_err(
                "t15-rec-refine-bad-req-port",
                "(type Port (i64 p (and (>= p 1) (<= p 65535))))\n       (type Cfg (record (:host str) (:port Port)))\n       (def f ((c Cfg)) -> i64 (get c ':port))\n       (f (map ':host \"a\" ':port 0))",
                xae_make_env_ct()
            )) of
                true ->
                    xae_assert_err(
                        "t15-rec-refine-bad-opt-port",
                        "(type Port (i64 p (and (>= p 1) (<= p 65535))))\n       (type Cfg (record (:host str) (:port Port) (:alt :opt Port)))\n       (def f ((c Cfg)) -> i64 (get c ':port))\n       (f (map ':host \"a\" ':port 80 ':alt 99999))",
                        xae_make_env_ct()
                    );
                false -> nil
            end;
        false -> nil
    end.

%% Suite 19 part 8: adversarial-review regression suite (C1 contracts preservation, H1 :where generics & Bijection
%% defaults, H2 cond/case/match expected types, H3 concrete struct in param impl, H4 list vs pair specificity,
%% H5 module associated type signatures, and MEDIUM tuple/vecn field guards, eq constraint, bind cast, R-list msg).
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_test_t15_rev_regress() ->
    case al_truthy(xae_assert_err(
        "t15-rev-c1-contracts-preserved-with-record-fn",
        "(def- record ((x i64)) -> i64 x)\n       (def f ((x i64)) -> i64 (requires (> x 0)) (ensures (> result 0)) (record x))\n       (f -1)",
        xae_make_env_ct()
    )) of
        true ->
            case al_truthy(xae_assert_run(
                "t15-rev-h1-where-generics-and-bijection",
                "(trait (Convert a b) (convert ((x a)) -> b))\n       (impl (Convert i64 str) (def convert ((x i64)) -> str (number-to-string x)))\n       (impl (Convert str i64) (def convert ((x str)) -> i64 (string-to-number x)))\n       (trait (Bijection a b) :super ((Convert a b) (Convert b a))\n         (def consistent-p ((x a) (y b)) -> bool\n           (and (equal (convert x) y) (equal (convert y) x))))\n       (impl (Bijection i64 str))\n       (def (to-pair a b :where (Convert a b)) ((x a)) -> (pair a b) (cons x (convert x)))\n       (def (as-str a :where (Convert a str)) ((x a)) -> str (convert x))\n       (let (((p (pair i64 str)) (to-pair 7)))\n         (list (car p) (cdr p) (as-str 9) (consistent-p 42 \"42\")))",
                [7, "7", "9", true],
                xae_make_env()
            )) of
                true ->
                    case al_truthy(xae_assert_run(
                        "t15-rev-h2-cond-case-want",
                        "(trait (Convert a b) (convert ((x a)) -> b))\n       (impl (Convert i64 str) (def convert ((x i64)) -> str (number-to-string x)))\n       (def f1 () -> str (cond (t (convert 42))))\n       (def f2 ((n i64)) -> str (case n (1 (convert 99)) (else \"x\")))\n       (list (f1) (f2 1))",
                        ["42", "99"],
                        xae_make_env()
                    )) of
                        true ->
                            case al_truthy(xae_assert_run(
                                "t15-rev-h3-pimpl-concrete-struct",
                                "(struct Pt (x i64))\n       (trait (Mk a b) (mk ((x a)) -> b))\n       (impl (a) (Mk i64 (list a)) (def mk ((x i64)) -> (list a) nil))\n       (impl (a) (Mk Pt (list a)) (def mk ((x Pt)) -> (list a) (list (pt-x x))))\n       (def go ((p Pt)) -> (list i64) (mk p))\n       (def gi () -> (list i64) (mk 5))\n       (list (go (make-pt 7)) (gi))",
                                [[7], nil],
                                xae_make_env()
                            )) of
                                true ->
                                    case al_truthy(xae_assert_run(
                                        "t15-rev-h4-list-beats-pair-rt",
                                        "(trait (Mix a b) (mix ((x a) (y b)) -> str))\n       (impl (a) (Mix (list a) i64) (def mix ((x (list a)) (y i64)) -> str \"L\"))\n       (impl (a b) (Mix (pair a b) i64) (def mix ((x (pair a b)) (y i64)) -> str \"P\"))\n       (let (((p (pair i64 i64)) (cons 1 2)))\n         (list (mix (list 1) 5) (mix p 5)))",
                                        ["L", "P"],
                                        xae_make_env()
                                    )) of
                                        true ->
                                            case al_truthy(xae_assert_run(
                                                "t15-rev-h5-module-assoc-sig",
                                                "(module sq\n         (export Seq seq-head seq-len Elem first-or)\n         (trait (Seq c) (:type Elem) (seq-head ((xs c)) -> (? Elem)) (seq-len ((xs c)) -> i64))\n         (impl (a) (Seq (list a)) (:type Elem a)\n           (def seq-head ((xs (list a))) -> (? a) (if (null xs) nil (car xs)))\n           (def seq-len ((xs (list a))) -> i64 (len xs)))\n         (def (first-or c :where (Seq c)) ((xs c) (d (Elem c))) -> (Elem c)\n           (let ((h (seq-head xs))) (if (null h) d h))))\n       (import sq)\n       (+ (sq/seq-len (list 1 2 3)) (sq/first-or (list 7) 0))",
                                                10,
                                                xae_make_env()
                                            )) of
                                                true ->
                                                    case al_truthy(xae_assert_err(
                                                        "t15-rev-m1-rec-tuple-field-guard",
                                                        "(def f ((r (record (:a (tuple i64 i64))))) -> i64 0)\n       (def u (x) x)\n       (f (u (map ':a (vec 1 2 3))))",
                                                        xae_make_env()
                                                    )) of
                                                        true ->
                                                            case al_truthy(xae_assert_err_msg(
                                                                "t15-rev-m2-assoc-eq-constraint-rej",
                                                                "(trait (Seq c) (:type Elem) (seq-len ((xs c)) -> i64))\n       (impl (a) (Seq (list a)) (:type Elem a) (def seq-len ((xs (list a))) -> i64 (len xs)))\n       (def (sum-seq c :where (Seq c) (= (Elem c) i64)) ((xs c)) -> i64 (seq-len xs))\n       (sum-seq (list \"a\"))",
                                                                "requires i64",
                                                                xae_make_env()
                                                            )) of
                                                                true ->
                                                                    case al_truthy(xae_assert_err_msg(
                                                                        "t15-rev-m3-bind-unguarded-cast",
                                                                        "(type Cfg (record (:host str)))\n       (def u (x) x)\n       (def f () -> str (bind ((c Cfg) (n i64)) (values (u (map)) 1) (get c ':host)))",
                                                                        "cannot cast an untyped value into (record ...)",
                                                                        xae_make_env()
                                                                    )) of
                                                                        true ->
                                                                            xae_assert_err_msg(
                                                                                "t15-rev-m4-lit-field-err-msg",
                                                                                "(type Cfg (record (:port i64)))\n       (def f () -> Cfg (map ':port \"bad\"))",
                                                                                "record key :port expects i64, got str",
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

%% Suite 19 part 9: merge-review fixes OM1 (self-named refinement binder in record field), OM4(a) (N-ary
%% index-mapped supertraits), OM4(b) (associated-type bounds), and OM4(c) (record returned via assoc trait method).
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_test_t15_mrev_om1_om4() ->
    case al_truthy(xae_assert_run(
        "t15-om1-refine-same-binder-ok",
        "(type Port (i64 port (and (>= port 1) (<= port 65535))))\n       (type Cfg (record (:host str) (:port Port)))\n       (def f ((c Cfg)) -> i64 (get c ':port))\n       (f (map ':host \"h\" ':port 80))",
        80,
        xae_make_env()
    )) of
        true ->
            case al_truthy(xae_assert_run(
                "t15-om1-refine-same-binder-ctr-ok",
                "(type Port (i64 port (and (>= port 1) (<= port 65535))))\n       (type Cfg (record (:host str) (:port Port)))\n       (def f ((c Cfg)) -> i64 (get c ':port))\n       (f (map ':host \"h\" ':port 80))",
                80,
                xae_make_env_ct()
            )) of
                true ->
                    case al_truthy(xae_assert_err(
                        "t15-om1-refine-same-binder-ctr-rej",
                        "(type Port (i64 port (and (>= port 1) (<= port 65535))))\n       (type Cfg (record (:host str) (:port Port)))\n       (def f ((c Cfg)) -> i64 (get c ':port))\n       (f (map ':host \"h\" ':port 0))",
                        xae_make_env_ct()
                    )) of
                        true ->
                            case al_truthy(xae_assert_err_msg(
                                "t15-om1-refine-assoc-rec-rej",
                                "(trait (Seq c) (:type Elem) (seq-len ((xs c)) -> i64))\n       (type P (i64 p (> p 0)))\n       (impl (Seq i64) (:type Elem (record (:a P))) (def seq-len ((xs i64)) -> i64 1))",
                                "cannot be bound to the refined alias",
                                xae_make_env()
                            )) of
                                true ->
                                    case al_truthy(xae_assert_err_msg(
                                        "t15-om4a-nary-missing-super-rej",
                                        "(trait (Eqv a b) (eqv ((x a) (y b)) -> bool))\n       (trait (Ord2 a b) :super ((Eqv a b)) (lt ((x a) (y b)) -> bool))\n       (impl (Ord2 i64 str) (def lt ((x i64) (y str)) -> bool nil))",
                                        "must implement supertrait eqv required by ord2",
                                        xae_make_env()
                                    )) of
                                        true ->
                                            case al_truthy(xae_assert_err_msg(
                                                "t15-om4a-nary-swapped-super-rej",
                                                "(trait (Eqv a b) (eqv ((x a) (y b)) -> bool))\n       (trait (Rev a b) :super ((Eqv b a)) (rv ((x a) (y b)) -> bool))\n       (impl (Eqv i64 str) (def eqv ((x i64) (y str)) -> bool t))\n       (impl (Rev i64 str) (def rv ((x i64) (y str)) -> bool nil))",
                                                "must implement supertrait eqv required by rev",
                                                xae_make_env()
                                            )) of
                                                true ->
                                                    case al_truthy(xae_assert_run(
                                                        "t15-om4a-nary-swapped-super-ok",
                                                        "(trait (Eqv a b) (eqv ((x a) (y b)) -> bool))\n       (trait (Rev a b) :super ((Eqv b a)) (rv ((x a) (y b)) -> bool))\n       (impl (Rev i64 str) (def rv ((x i64) (y str)) -> bool nil))\n       (impl (Eqv str i64) (def eqv ((x str) (y i64)) -> bool t))\n       (list (rv 1 \"a\") (eqv \"a\" 1))",
                                                        [nil, true],
                                                        xae_make_env()
                                                    )) of
                                                        true ->
                                                            case al_truthy(xae_assert_err_msg(
                                                                "t15-om4a-nary-par-super-rej",
                                                                "(trait (Eqv a b) (eqv ((x a) (y b)) -> bool))\n       (trait (Rev a b) :super ((Eqv b a)) (rv ((x a) (y b)) -> bool))\n       (impl (a) (Eqv a str) (def eqv ((x a) (y str)) -> bool t))\n       (impl (a) (Rev a str) (def rv ((x a) (y str)) -> bool nil))",
                                                                "must implement supertrait eqv required by rev",
                                                                xae_make_env()
                                                            )) of
                                                                true ->
                                                                    case al_truthy(xae_assert_err_msg(
                                                                        "t15-om4b-assoc-bound-rej",
                                                                        "(trait (Show a) (shw ((v a)) -> str))\n       (trait (Seq c) (:type Elem Show) (seq-first ((xs c)) -> Elem))\n       (impl (Seq i64) (:type Elem bool) (def seq-first ((xs i64)) -> bool t))",
                                                                        "does not implement its bound show",
                                                                        xae_make_env()
                                                                    )) of
                                                                        true ->
                                                                            case al_truthy(xae_assert_run(
                                                                                "t15-om4b-assoc-bound-ok",
                                                                                "(trait (Show a) (shw ((v a)) -> str))\n       (impl (Show bool) (def shw ((v bool)) -> str \"b\"))\n       (trait (Seq c) (:type Elem Show) (seq-first ((xs c)) -> Elem))\n       (impl (Seq i64) (:type Elem bool) (def seq-first ((xs i64)) -> bool t))\n       (shw (seq-first 3))",
                                                                                "b",
                                                                                xae_make_env()
                                                                            )) of
                                                                                true ->
                                                                                    case al_truthy(xae_assert_err_msg(
                                                                                        "t15-om4b-assoc-bound-pimpl-rej",
                                                                                        "(trait (Show a) (shw ((v a)) -> str))\n       (impl (Show i64) (def shw ((v i64)) -> str \"i\"))\n       (impl ((a Show)) (Show (list a)) (def shw ((v (list a))) -> str \"l\"))\n       (trait (Seq c) (:type Elem Show) (seq-len ((xs c)) -> i64))\n       (impl (Seq i64) (:type Elem (list bool)) (def seq-len ((xs i64)) -> i64 1))",
                                                                                        "does not implement its bound show",
                                                                                        xae_make_env()
                                                                                    )) of
                                                                                        true ->
                                                                                            case al_truthy(xae_assert_err_msg(
                                                                                                "t15-om4b-assoc-bound-unconstrained-var-rej",
                                                                                                "(trait (Show a) (shw ((v a)) -> str))\n       (trait (Seq c) (:type Elem Show) (seq-len ((xs c)) -> i64))\n       (impl (a) (Seq (list a)) (:type Elem a) (def seq-len ((xs (list a))) -> i64 (len xs)))",
                                                                                                "does not implement its bound show",
                                                                                                xae_make_env()
                                                                                            )) of
                                                                                                true ->
                                                                                                    case al_truthy(xae_assert_run(
                                                                                                        "t15-om4c-assoc-record-ok",
                                                                                                        "(trait (Box c) (:type Elem) (unbox ((x c)) -> Elem))\n       (type R (record (:a i64) (:b :opt str)))\n       (impl (Box i64) (:type Elem R) (def unbox ((x i64)) -> R (map ':a x)))\n       (let ((r (unbox 5))) (list (get r ':a) (get-or r ':b \"d\") (len r)))",
                                                                                                        [5, "d", 1],
                                                                                                        xae_make_env()
                                                                                                    )) of
                                                                                                        true ->
                                                                                                            xae_assert_err_msg(
                                                                                                                "t15-om4c-assoc-record-bad-key-rej",
                                                                                                                "(trait (Box c) (:type Elem) (unbox ((x c)) -> Elem))\n       (type R (record (:a i64) (:b :opt str)))\n       (impl (Box i64) (:type Elem R) (def unbox ((x i64)) -> R (map ':a x)))\n       (get (unbox 5) ':zz)",
                                                                                                                "record has no key :zz",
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

%% Suite 19 part 10: merge-review fixes OM4(d) (no inference from untyped empty/map/cons literals) and OM5
%% (substituting associated types inside record parameter types for both static checks and runtime guards).
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_test_t15_mrev_om4d_om5() ->
    case al_truthy(xae_assert_err_msg(
        "t15-om4d-empty-list-rej",
        "(trait (Seq c) (:type Elem) (seq-head ((xs c)) -> (? Elem)))\n       (impl (a) (Seq (list a)) (:type Elem a) (def seq-head ((xs (list a))) -> (? a) (if (null xs) nil (car xs))))\n       (def (first-or c :where (Seq c)) ((xs c) (d (Elem c))) -> (Elem c) (let ((h (seq-head xs))) (if (null h) d h)))\n       (first-or (list) 5)",
        "cannot infer type argument c",
        xae_make_env()
    )) of
        true ->
            case al_truthy(xae_assert_err_msg(
                "t15-om4d-het-list-rej",
                "(trait (Seq c) (:type Elem) (seq-head ((xs c)) -> (? Elem)))\n       (impl (a) (Seq (list a)) (:type Elem a) (def seq-head ((xs (list a))) -> (? a) (if (null xs) nil (car xs))))\n       (def (first-or c :where (Seq c)) ((xs c) (d (Elem c))) -> (Elem c) (let ((h (seq-head xs))) (if (null h) d h)))\n       (first-or (list 4 \"a\") 0)",
                "cannot infer type argument c",
                xae_make_env()
            )) of
                true ->
                    case al_truthy(xae_assert_err_msg(
                        "t15-om4d-list-of-map-lit-rej",
                        "(trait (Seq c) (:type Elem) (seq-head ((xs c)) -> (? Elem)))\n       (impl (a) (Seq (list a)) (:type Elem a) (def seq-head ((xs (list a))) -> (? a) (if (null xs) nil (car xs))))\n       (type R (record (:a i64)))\n       (def (h c :where (Seq c) (= (Elem c) R)) ((xs c)) -> i64 (let ((r (seq-head xs))) (if (null r) 0 (get r ':a))))\n       (h (list (map ':a 4)))",
                        "cannot infer type argument c",
                        xae_make_env()
                    )) of
                        true ->
                            case al_truthy(xae_assert_err_msg(
                                "t15-om4d-untyped-cons-rej",
                                "(trait (Show a) (shw ((v a)) -> str))\n       (impl (Show i64) (def shw ((v i64)) -> str (number-to-string v)))\n       (impl (Show str) (def shw ((v str)) -> str v))\n       (trait (Convert a b) (convert ((x a)) -> b))\n       (impl ((a Show) (b Show)) (Convert (pair a b) str)\n         (def convert ((x (pair a b))) -> str (cat (shw (car x)) (cat \",\" (shw (cdr x))))))\n       (let (((s str) (convert (cons 1 \"x\")))) s)",
                                "cannot determine type parameter a of trait convert",
                                xae_make_env()
                            )) of
                                true ->
                                    case al_truthy(xae_assert_err_msg(
                                        "t15-om4d-untyped-map-to-unw-rej",
                                        "(trait (Seq c) (:type Elem) (hd ((xs c)) -> Elem))\n       (impl (Seq i64) (:type Elem str) (def hd ((xs i64)) -> str \"h\"))\n       (def (unw c :where (Seq c)) ((r (record (:e (Elem c)) (:x c)))) -> (Elem c) (get r ':e))\n       (unw (map ':e \"z\" ':x 5))",
                                        "cannot infer type argument c",
                                        xae_make_env()
                                    )) of
                                        true ->
                                            case al_truthy(xae_assert_run(
                                                "t15-om5-rec-assoc-field-ok",
                                                "(trait (Seq c) (:type Elem) (hd ((xs c)) -> Elem))\n       (impl (Seq i64) (:type Elem str) (def hd ((xs i64)) -> str \"h\"))\n       (def (unw c :where (Seq c)) ((r (record (:e (Elem c)) (:x c)))) -> (Elem c) (get r ':e))\n       (let (((r (record (:e str) (:x i64))) (map ':e \"z\" ':x 5))) (unw r))",
                                                "z",
                                                xae_make_env()
                                            )) of
                                                true ->
                                                    case al_truthy(xae_assert_err_msg(
                                                        "t15-om5-rec-assoc-field-static-rej",
                                                        "(trait (Seq c) (:type Elem) (hd ((xs c)) -> Elem))\n       (impl (Seq i64) (:type Elem str) (def hd ((xs i64)) -> str \"h\"))\n       (def (unw c :where (Seq c)) ((r (record (:e (Elem c)) (:x c)))) -> (Elem c) (get r ':e))\n       (let (((r (record (:e i64) (:x i64))) (map ':e 3 ':x 5))) (unw r))",
                                                        "record key :e expects str, got i64",
                                                        xae_make_env()
                                                    )) of
                                                        true ->
                                                            case al_truthy(xae_assert_err_msg(
                                                                "t15-om5-rec-assoc-lit-static-rej",
                                                                "(trait (Seq c) (:type Elem) (hd ((xs c)) -> Elem))\n       (impl (Seq i64) (:type Elem str) (def hd ((xs i64)) -> str \"h\"))\n       (def (unw2 c :where (Seq c)) ((x c) (r (record (:e (Elem c)) (:x c)))) -> (Elem c) (get r ':e))\n       (unw2 5 (map ':e 3 ':x 5))",
                                                                "record key :e expects str, got i64",
                                                                xae_make_env()
                                                            )) of
                                                                true ->
                                                                    case al_truthy(xae_assert_err(
                                                                        "t15-om5-rec-assoc-any-rt-guard-rej",
                                                                        "(trait (Seq c) (:type Elem) (hd ((xs c)) -> Elem))\n       (impl (Seq i64) (:type Elem str) (def hd ((xs i64)) -> str \"h\"))\n       (def (unw2 c :where (Seq c)) ((x c) (r (record (:e (Elem c)) (:x c)))) -> (Elem c) (get r ':e))\n       (def id ((x any)) -> any x)\n       (unw2 5 (id (map ':e 3 ':x 5)))",
                                                                        xae_make_env()
                                                                    )) of
                                                                        true ->
                                                                            xae_assert_run(
                                                                                "t15-ctrl-cond-match-some-infer",
                                                                                "(trait (Conv a b) (conv ((x a)) -> b))\n       (impl (Conv i64 str) (def conv ((x i64)) -> str (cat \"i:\" (str x))))\n       (impl (Conv str i64) (def conv ((x str)) -> i64 (len x)))\n       (data BoxI (BI (v i64)))\n       (def fc ((b bool) (x i64) (y i64)) -> str (conv (cond (b x) (t y))))\n       (def fis ((x (? i64))) -> str (if-some (v x) (conv v) \"none\"))\n       (def fws ((x (? i64))) -> (? str) (when-some (v x) (conv v)))\n       (def fma ((b BoxI)) -> str (match b ((BI v) (conv v))))\n       (def fim ((b BoxI)) -> str (if-match (BI v) b (conv v) \"none\"))\n       (def fwm ((b BoxI)) -> (? str) (when-match (BI v) b (conv v)))\n       (def fme ((k i64) (x i64) (y i64)) -> str (conv (match k (1 x) (_ y))))\n       (list (fc t 5 6) (fis nil) (fis 5) (fws nil) (fws 5) (fma (BI 5)) (fim (BI 5)) (fwm (BI 5)) (fme 1 5 6))",
                                                                                ["i:5", "none", "i:5", nil, "i:5", "i:5", "i:5", "i:5", "i:5"],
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

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

