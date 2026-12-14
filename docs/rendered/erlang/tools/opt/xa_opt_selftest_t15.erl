% [Alien pure view (erlang) | 20 fns, 0 structs | 15 effectful]
-module(alien_mod).
-export([xao_st_test_t15/1]).

%% Run the guarded optimizer on a source text with an explicit certifying mode and literal-get switch, returning
%% `(vec ok out rewritten verified)`; `ok` is nil when the text does not parse.
% local
% !caps: (!fs-ro !try)
% -spec xao_st_t15_run(string(), any(), boolean(), boolean()) -> list().
xao_st_t15_run(Src, Laws, Rlc, Litget) ->
    Pres = xao_parse_lisp(Src),
    case al_null(al_car(Pres)) of
        true -> al_vec([nil, al_cdr(Pres), 0, 0]);
        false ->
            Forms = al_cdr(Pres),
            {values, Oforms, Sv, _Crecs} = xao_optimize_program_guarded_res_lg(
                Forms,
                Laws,
                4,
                250,
                Rlc,
                xao_mg_resolve(Forms, ".", nil),
                Litget
            ),
            al_vec([true, xao_format_out(Oforms), al_at(Sv, 1), al_at(Sv, 2)])
    end.

%% Text assertion over one guarded run: every `present` needle survives, no `absent` needle appears, and exactly
%% `rc` defs are rewritten (`vc` of them verified, the rest using trusted custom laws).
% local
% !caps: (!io !fs-ro !try)
% -spec xao_st_t15_check(string(), string(), list(string()), list(string()), integer(), integer(), any(), boolean(), boolean()) -> boolean().
xao_st_t15_check(Name, Src, Present, Absent, Rc, Vc, Laws, Rlc, Litget) ->
    R = xao_st_t15_run(Src, Laws, Rlc, Litget),
    Out = al_at(R, 1),
    Pass = case al_truthy(al_at(R, 0)) of
        true ->
            case al_truthy(xao_st_t12_all_in_p(Out, Present)) of
                true ->
                    case al_truthy(xao_st_t12_none_in_p(Out, Absent)) of
                        true ->
                            ((al_at(R, 2) =:= Rc) andalso (al_at(R, 3) =:= Vc));
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    xao_st_report(
        Name,
        Pass,
        (Out ++ " (rewritten=" ++ al_str(al_at(R, 2)) ++ " verified=" ++ al_str(al_at(R, 3)) ++ ")")
    ).

%% Default-mode shorthand of xao-st-t15-check (literal-get law on, no Lean certificate).
% local
% !caps: (!io !fs-ro !try)
% -spec xao_st_t15_chk(string(), string(), list(string()), list(string()), integer(), any()) -> boolean().
xao_st_t15_chk(Name, Src, Present, Absent, Rc, Laws) ->
    xao_st_t15_check(Name, Src, Present, Absent, Rc, Rc, Laws, nil, true).

%% The builtin laws plus one trusted custom law, `(- (+ x 1) 1) -> x`, which is wrong for floats: it fires on
%% untyped values and must never fire on an `int`/`num`-tainted operand.
% local
xao_st_t15_claws(Laws) ->
    R = xao_parse_law_forms([[law, 't15-addsub1', [x], ['-', ['+', x, 1], 1], x]]),
    case al_null(al_car(R)) of
        true -> Laws;
        false -> xao_append_fast(Laws, al_cdr(R))
    end.

%% A sibling def that always folds, so a kept-verbatim def is told apart from a program kept whole.
% local
% -spec xao_st_t15_sib() -> string().
xao_st_t15_sib() ->
    "(def sib ((x i64)) -> i64 (fx+ 3 4))\n".

%% Source of the accepted trait program: an N-ary trait and impls, a parameterized impl binding an associated type,
%% `:where` constraints including an equality, and impl members that still fold.
% local
% -spec xao_st_t15_trait_src() -> string().
xao_st_t15_trait_src() ->
    ("(trait (Convert a b) (convert ((x a)) -> b))\n" ++ "(impl (Convert i64 str) (def convert ((x i64)) -> str (number-to-string (fx+ x (fx+ 1 2)))))\n" ++ "(trait (Seq c) (:type Elem Show) (seq-len ((xs c)) -> i64) (seq-head ((xs c)) -> (? Elem)))\n" ++ "(impl (a) (Seq (list a)) (:type Elem a) (def seq-len ((xs (list a))) -> i64 (fx* (fx+ 1 1) 1)) " ++ "(def seq-head ((xs (list a))) -> (? a) (if (null xs) nil (car xs))))\n" ++ "(impl ((a Show) (b Show)) (Convert (pair a b) str) (def convert ((x (pair a b))) -> str (number-to-string (fx+ 2 2))))\n" ++ "(impl (Seq str) (:type Elem i64) (def seq-len ((xs str)) -> i64 (fx- 9 1)) (def seq-head ((xs str)) -> (? i64) nil))\n" ++ "(def (to-pair a b :where (Convert a b)) ((x a)) -> (pair a b) (cons x (convert x)))\n" ++ "(def (first-or c :where (Seq c)) ((xs c) (d (Elem c))) -> (Elem c) (let ((h (seq-head xs))) (if (null h) d h)))\n" ++ "(def (sum-seq c :where (Seq c) (= (Elem c) i64)) ((xs c)) -> i64 (fx+ (seq-len xs) (fx* 2 3)))\n" ++ xao_st_t15_sib()).

%% Wave-T15 trait acceptance: every new form is kept verbatim while the defs and impl members around it optimize.
% local
% !caps: (!io !fs-ro !try)
% -spec xao_st_t15_traits_ok(any()) -> boolean().
xao_st_t15_traits_ok(Laws) ->
    xao_all_pass(
        xao_st_t15_chk(
            "t15-nary-trait-impl-where-accepted",
            xao_st_t15_trait_src(),
            [
                "(trait (convert a b) (convert ((x a)) -> b))",
                "(number-to-string (fx+ x 3))",
                "(impl (a) (seq (list a)) (:type elem a)",
                "(def seq-len ((xs (list a))) -> i64 2)",
                "(impl ((a show) (b show)) (convert (pair a b) str) (def convert ((x (pair a b))) -> str (number-to-string 4)))",
                "(def seq-len ((xs str)) -> i64 8)",
                "(def (sum-seq c :where (seq c) (= (elem c) i64)) ((xs c)) -> i64 (fx+ (seq-len xs) 6))",
                "(def (to-pair a b :where (convert a b))",
                "(def sib ((x i64)) -> i64 7)"
            ],
            nil,
            6,
            Laws
        ),
        xao_st_report(
            "t15-shared-pimpl-rule",
            case al_truthy(xao_opt_param_impl_form_p([impl, [a], [seq, [list, a]], [def, f, [[x, i64]], '->', i64, x]])) of
                true ->
                    case al_truthy(xao_opt_impl_form_p([impl, [seq, str], [':type', elem, i64], [def, f, [[x, i64]], '->', i64, x]])) of
                        true ->
                            case al_truthy(xao_opt_impl_form_p([impl, [tr, i64], ['def-', f, [[x, i64]], '->', i64, x]])) of
                                true ->
                                    case al_truthy(xao_opt_impl_form_p([impl, [tr, i64], ['defun-local', f, [[x, i64]], '->', i64, x]])) of
                                        true ->
                                            case al_truthy(xao_opt_impl_form_p([impl, [convert, i64, str]])) of
                                                true ->
                                                    (al_null(xao_opt_impl_form_p([impl, [a], [seq, [list, a]], [def, f, [[x, i64]], '->', i64, x]])) andalso
                                                        al_null(xao_opt_param_impl_form_p([impl, [tr, i64], ['def-', f, [[x, i64]], '->', i64, x]])) andalso
                                                        al_null(xao_opt_param_impl_form_p([impl, [a, a], [seq, [pair, a, a]], [def, f, [[x, i64]], '->', i64, x]])));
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
            "parameterized iff the third element is a non-def, non-keyword headed list"
        ),
        xao_st_report(
            "t15-header-where-grammar",
            case al_truthy(xao_fn_hdr_valid_p([f, a, b, ':where', [convert, a, b]])) of
                true ->
                    case al_truthy(xao_fn_hdr_valid_p([f, c, ':where', [seq, c], ['=', [elem, c], i64]])) of
                        true ->
                            ((xao_fn_hdr_tparams([f, a, b, ':where', [convert, a, b]]) =:= [a, b]) andalso
                                al_null(xao_fn_hdr_valid_p([f, a, ':where'])) andalso
                                al_null(xao_fn_hdr_valid_p([f, ':where', [seq, c]])) andalso
                                al_null(xao_fn_hdr_valid_p([f, a, ':foo'])) andalso
                                al_null(xao_fn_hdr_valid_p([f, a, ':where', [seq, c], 3])) andalso
                                al_null(xao_fn_hdr_valid_p([f, a, ':where', ['=', elem, i64]])) andalso
                                al_null(xao_fn_hdr_valid_p([f, a, ':where', [':seq', a]])));
                        false -> nil
                    end;
                false -> nil
            end,
            ":where needs a constraint, keywords are never type parameters"
        )
    ).

%% Wave-T15 trait rejections: a def with a malformed header is kept verbatim while its sibling folds; an unreadable
%% trait or impl, or a reserved space-led declaration, keeps the whole program verbatim.
% local
% !caps: (!io !fs-ro !try)
% -spec xao_st_t15_traits_rej(any()) -> boolean().
xao_st_t15_traits_rej(Laws) ->
    xao_all_pass(
        xao_st_t15_chk(
            "t15-where-empty-and-keyword-param-def-kept",
            ("(def (f a :where) ((x a)) -> i64 (fx+ 1 2))\n(def (g a :foo) ((x a)) -> i64 (fx+ 1 2))\n" ++ xao_st_t15_sib()),
            [
                "(def (f a :where) ((x a)) -> i64 (fx+ 1 2))",
                "(def (g a :foo) ((x a)) -> i64 (fx+ 1 2))",
                "(def sib ((x i64)) -> i64 7)"
            ],
            nil,
            1,
            Laws
        ),
        xao_st_t15_chk(
            "t15-dup-trait-param-program-kept",
            ("(trait (C a a) (foo ((x a)) -> a))\n" ++ xao_st_t15_sib()),
            ["(fx+ 3 4)"],
            nil,
            0,
            Laws
        ),
        xao_st_t15_chk(
            "t15-space-led-trait-program-kept",
            ("(trait (| c| a) (foo ((x a)) -> a))\n" ++ xao_st_t15_sib()),
            ["(fx+ 3 4)"],
            nil,
            0,
            Laws
        ),
        xao_st_t15_chk(
            "t15-space-led-assoc-program-kept",
            ("(trait (C a) (:type | e|) (foo ((x a)) -> a))\n" ++ xao_st_t15_sib()),
            ["(fx+ 3 4)"],
            nil,
            0,
            Laws
        ),
        xao_st_t15_chk(
            "t15-space-led-struct-program-kept",
            ("(struct | rec:c| (x i64))\n" ++ xao_st_t15_sib()),
            ["(fx+ 3 4)"],
            nil,
            0,
            Laws
        ),
        xao_st_t15_chk(
            "t15-space-led-impl-target-program-kept",
            ("(impl (Show | rec:c|) (def shw ((v i64)) -> str \"x\"))\n" ++ xao_st_t15_sib()),
            ["(fx+ 3 4)"],
            nil,
            0,
            Laws
        ),
        xao_st_t15_chk(
            "t15-record-impl-target-program-kept",
            ("(impl (Show (record (:a i64))) (def shw ((v i64)) -> str \"x\"))\n" ++ xao_st_t15_sib()),
            ["(fx+ 3 4)"],
            nil,
            0,
            Laws
        ),
        xao_st_t15_chk(
            "t15-keyword-trait-param-program-kept",
            ("(trait (C :a) (foo ((x i64)) -> i64))\n" ++ xao_st_t15_sib()),
            ["(fx+ 3 4)"],
            nil,
            0,
            Laws
        ),
        xao_st_t15_chk(
            "t15-nary-trait-method-shadows-builtin",
            ("(trait (C a b) (car ((x a)) -> b))\n(def h () (car (cons 1 2)))\n" ++ xao_st_t15_sib()),
            ["(def h nil (car (cons 1 2)))", "(def sib ((x i64)) -> i64 7)"],
            nil,
            1,
            Laws
        ),
        xao_st_t15_chk(
            "t15-nary-impl-member-shadows-builtin",
            ("(trait (C a b) (foo ((x a)) -> b))\n(impl (C i64 str) (def car ((x i64)) -> str \"c\"))\n" ++ "(def h () (car (cons 1 2)))\n" ++ xao_st_t15_sib()),
            ["(def h nil (car (cons 1 2)))", "(def sib ((x i64)) -> i64 7)"],
            nil,
            1,
            Laws
        )
    ).

%% Wave-T15 record grammar at the type-expression level.
% local
% !caps: !io
% -spec xao_st_t15_rec_grammar() -> boolean().
xao_st_t15_rec_grammar() ->
    Rs = al_put(#{}, "r", true),
    xao_st_report(
        "t15-record-type-grammar",
        case al_truthy(xao_type_expr_p_with([record, [':host', str], [':port', i64], [':timeout', ':opt', i64]], nil, true)) of
            true ->
                case al_truthy(xao_type_expr_p_with([record], nil, true)) of
                    true ->
                        case al_truthy(xao_type_expr_p_with([record, '&open'], nil, true)) of
                            true ->
                                case al_truthy(xao_type_expr_p_with([record, [':host', str], '&open', r], Rs, true)) of
                                    true ->
                                        case al_truthy(xao_type_expr_p_with(['!record', [':n', i64]], nil, true)) of
                                            true ->
                                                case al_truthy(xao_type_expr_p_with([record, [':inner', [record, [':z', ['?', bool]]]]], nil, true)) of
                                                    true ->
                                                        case al_null(xao_type_expr_p_with([record, [':host', str], '&open', r], nil, true)) of
                                                            true ->
                                                                case al_null(xao_type_expr_p_with([record, [':a', i64], [':a', str]], nil, true)) of
                                                                    true ->
                                                                        case al_null(xao_type_expr_p_with([record, [':a', i64], [':a', str]], nil, true)) of
                                                                            true ->
                                                                                case al_null(xao_type_expr_p_with([record, [host, str]], nil, true)) of
                                                                                    true ->
                                                                                        case al_null(xao_type_expr_p_with([record, [':host']], nil, true)) of
                                                                                            true ->
                                                                                                case al_null(xao_type_expr_p_with([record, [':host', ':opt']], nil, true)) of
                                                                                                    true ->
                                                                                                        case al_null(xao_type_expr_p_with([record, [':host', str, i64]], nil, true)) of
                                                                                                            true ->
                                                                                                                case al_null(xao_type_expr_p_with([record, '&open', [':host', str]], nil, true)) of
                                                                                                                    true ->
                                                                                                                        case al_null(xao_type_expr_p_with([record, [':', str]], nil, true)) of
                                                                                                                            true ->
                                                                                                                                case al_null(xao_type_expr_p_with([list, ['!record', [':a', i64]]], nil, true)) of
                                                                                                                                    true ->
                                                                                                                                        case al_null(xao_type_expr_p_with(record, nil, true)) of
                                                                                                                                            true ->
                                                                                                                                                case al_null(xao_type_expr_p_with(' rec:c', nil, true)) of
                                                                                                                                                    true ->
                                                                                                                                                        case al_null(xao_type_expr_p_with(xao_st_t15_nest(17), nil, true)) of
                                                                                                                                                            true ->
                                                                                                                                                                case al_truthy(xao_type_expr_p_with(xao_st_t15_nest(16), nil, true)) of
                                                                                                                                                                    true ->
                                                                                                                                                                        case al_truthy(xao_reserved_type_alias_name_p("record")) of
                                                                                                                                                                            true ->
                                                                                                                                                                                xao_reserved_type_alias_name_p(" rec:c");
                                                                                                                                                                            false -> nil
                                                                                                                                                                        end;
                                                                                                                                                                    false -> nil
                                                                                                                                                                end;
                                                                                                                                                            false -> nil
                                                                                                                                                        end;
                                                                                                                                                    false -> nil
                                                                                                                                                end;
                                                                                                                                            false -> nil
                                                                                                                                        end;
                                                                                                                                    false -> nil
                                                                                                                                end;
                                                                                                                            false -> nil
                                                                                                                        end;
                                                                                                                    false -> nil
                                                                                                                end;
                                                                                                            false -> nil
                                                                                                        end;
                                                                                                    false -> nil
                                                                                                end;
                                                                                            false -> nil
                                                                                        end;
                                                                                    false -> nil
                                                                                end;
                                                                            false -> nil
                                                                        end;
                                                                    false -> nil
                                                                end;
                                                            false -> nil
                                                        end;
                                                    false -> nil
                                                end;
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
        "fields, optional keys, rows, uniqueness, nesting cap and reserved names"
    ).

%% A record type nested `n` deep through one field.
% local
% -spec xao_st_t15_nest(integer()) -> any().
xao_st_t15_nest(N) ->
    case (N =< 1) of
        true -> [record, [':z', i64]];
        false -> [record, [':z', xao_st_t15_nest(al_wrap((N - 1)))]]
    end.

%% Wave-T15 record acceptance: aliases of records, refined fields, optional keys and rows are accepted and bodies
%% still fold; malformed record annotations keep only their own def.
% local
% !caps: (!io !fs-ro !try)
% -spec xao_st_t15_records(any()) -> boolean().
xao_st_t15_records(Laws) ->
    xao_all_pass(
        xao_st_t15_chk(
            "t15-record-alias-program-optimizes",
            ("(type Port (i64 p (and (>= p 1) (<= p 65535))))\n" ++ "(type Config (record (:host str) (:port Port) (:tls (? bool)) (:timeout :opt i64)))\n" ++ "(def endpoint ((c Config)) -> str (cat (get c ':host) (number-to-string (fx+ 1 2))))\n" ++ "(def (get-host r) ((cfg (record (:host str) &open r))) -> str (cat (get cfg ':host) (number-to-string (fx+ 1 2))))\n" ++ "(def bump ((c (!record (:n i64)))) -> (!record (:n i64)) (put c ':n (fx* 2 3)))\n" ++ xao_st_t15_sib()),
            [
                "(type config (record (:host str) (:port port) (:tls (? bool)) (:timeout :opt i64)))",
                "(number-to-string 3)",
                "-> str (cat (get cfg ':host) (number-to-string 3)))",
                "(put c ':n 6)",
                "(def sib ((x i64)) -> i64 7)"
            ],
            nil,
            4,
            Laws
        ),
        xao_st_t15_chk(
            "t15-malformed-record-def-kept",
            ("(def f ((c (record (:a i64) (:a i64)))) -> i64 (fx+ 1 2))\n" ++ "(def g ((c (record (:a i64) &open r))) -> i64 (fx+ 1 2))\n" ++ "(def h ((c (list (!record (:a i64))))) -> i64 (fx+ 1 2))\n" ++ "(def k ((c record)) -> i64 (fx+ 1 2))\n" ++ xao_st_t15_sib()),
            [
                "(def f ((c (record (:a i64) (:a i64)))) -> i64 (fx+ 1 2))",
                "(def g ((c (record (:a i64) &open r))) -> i64 (fx+ 1 2))",
                "(def h ((c (list (!record (:a i64))))) -> i64 (fx+ 1 2))",
                "(def k ((c record)) -> i64 (fx+ 1 2))",
                "(def sib ((x i64)) -> i64 7)"
            ],
            nil,
            1,
            Laws
        ),
        xao_st_t15_chk(
            "t15-type-named-record-program-kept",
            ("(type record i64)\n" ++ xao_st_t15_sib()),
            ["(fx+ 3 4)"],
            nil,
            0,
            Laws
        )
    ).

%% Source of the taint program: every `t*` def reads a value that may be a BigInt or float through a record field or
%% an associated type projection, every `u*` def reads only fixnum-or-untyped values.
% local
% -spec xao_st_t15_taint_src() -> string().
xao_st_t15_taint_src() ->
    ("(type Config (record (:host str) (:port i64) (:n :opt int)))\n" ++ "(type Deep (record (:j (record (:z num)))))\n" ++ "(type Plain (record (:host str) (:port i64)))\n" ++ "(struct Box (cfg (record (:v int))))\n" ++ "(trait (Seq c) (:type Elem) (seq-head ((xs c)) -> (? Elem)))\n" ++ "(impl (Seq str) (:type Elem int) (def seq-head ((xs str)) -> (? int) nil) " ++ "(def peek ((e Elem)) -> any (- (+ e 1) 1)))\n" ++ "(def t1 ((c Config)) -> any (- (+ (get c ':n) 1) 1))\n" ++ "(def t2 ((c Deep)) -> any (- (+ (get (get c ':j) ':z) 1) 1))\n" ++ "(def (t3 c :where (Seq c)) ((xs c) (d (Elem c))) -> any (- (+ d 1) 1))\n" ++ "(def t4 ((c (? Config))) -> any (- (+ (get c ':n) 1) 1))\n" ++ "(def t5 ((b Box)) -> any (- (+ (get (box-cfg b) ':v) 1) 1))\n" ++ "(def mk () -> (record (:v num)) (map ':v 1.5))\n" ++ "(def t6 () -> any (- (+ (get (mk) ':v) 1) 1))\n" ++ "(def t7 ((c Config)) -> any (let ((d c)) (- (+ (get d ':n) 1) 1)))\n" ++ "(def t8 ((c (list (record (:k int))))) -> any (- (+ (get (car c) ':k) 1) 1))\n" ++ "(def u1 ((c Plain)) -> any (- (+ (get c ':port) 1) 1))\n" ++ "(def u2 (x) (- (+ x 1) 1))\n").

%% Wave-T15 taint safety: the trusted float-unsound custom law fires on the `u*` defs and never on a `t*` def or the
%% impl member reading an associated type.
% local
% !caps: (!io !fs-ro !try)
% -spec xao_st_t15_taint(any()) -> boolean().
xao_st_t15_taint(Laws) ->
    xao_st_t15_check(
        "t15-int-num-taint-through-records-and-assoc",
        xao_st_t15_taint_src(),
        [
            "(def peek ((e elem)) -> any (- (+ e 1) 1))",
            "(def t1 ((c config)) -> any (- (+ (get c ':n) 1) 1))",
            "(def t2 ((c deep)) -> any (- (+ (get (get c ':j) ':z) 1) 1))",
            "(def (t3 c :where (seq c)) ((xs c) (d (elem c))) -> any (- (+ d 1) 1))",
            "(def t4 ((c (? config))) -> any (- (+ (get c ':n) 1) 1))",
            "(def t5 ((b box)) -> any (- (+ (get (box-cfg b) ':v) 1) 1))",
            "(def t6 nil -> any (- (+ (get (mk) ':v) 1) 1))",
            "(let ((d c)) (- (+ (get d ':n) 1) 1))",
            "(def t8 ((c (list (record (:k int))))) -> any (- (+ (get (car c) ':k) 1) 1))",
            "(def u1 ((c plain)) -> any (get c ':port))",
            "(def u2 (x) x)"
        ],
        nil,
        2,
        0,
        xao_st_t15_claws(Laws),
        nil,
        true
    ).

%% Wave-T15 taint classification at the declared-kind level.
% local
% !caps: !io
% -spec xao_st_t15_taint_kinds() -> boolean().
xao_st_t15_taint_kinds() ->
    Al = al_put(al_put(#{}, "cfg", al_vec([alias, nil, [record, [':n', int]]])), xao_t15_assoc_key("elem"), al_vec([alias, nil, num])),
    xao_st_report(
        "t15-declared-kind-taint",
        ((xao_declared_type_kind_al([record, [':n', int]], Al) =:= num) andalso
            (xao_declared_type_kind_al([record, [':n', ':opt', number]], Al) =:= num) andalso
            (xao_declared_type_kind_al(cfg, Al) =:= num) andalso
            (xao_declared_type_kind_al(['?', cfg], Al) =:= num) andalso
            (xao_declared_type_kind_al([elem, c], Al) =:= num) andalso
            (xao_declared_type_kind_al(['m/elem', c], Al) =:= num) andalso
            (xao_declared_type_kind_al(elem, Al) =:= num) andalso
            (xao_declared_type_kind(['!record', [':a', [record, [':b', int]]]]) =:= num) andalso
            al_null(xao_declared_type_kind_al([record, [':n', i64], [':s', str]], Al)) andalso
            al_null(xao_declared_type_kind_al([list, i64], Al)) andalso
            (xao_decl_result_taint_kind_al([record, [':v', int]], Al) =:= 'ret-num')),
        "records reaching int/num and every projection fail closed; fixnum-only records do not"
    ).

%% Wave-T15 literal-get positives: map literals, make-map and put chains and map-get fold when every discarded value
%% is pure and total; an impure selected value is kept (its effect still runs).
% local
% !caps: (!io !fs-ro !try)
% -spec xao_st_t15_litget_ok(any()) -> boolean().
xao_st_t15_litget_ok(Laws) ->
    xao_st_t15_chk(
        "t15-litget-folds",
        ("(def a1 () -> i64 (get (map ':a 1 ':b 2) ':b))\n" ++ "(def a2 ((x i64)) -> i64 (map-get (map-put (map-put (make-map) ':a x) ':b 3) ':a))\n" ++ "(def a3 ((x i64) (y i64)) -> i64 (get (put (map ':a y) ':b x) ':b))\n" ++ "(def a4 ((x i64)) -> any (get (map ':a (print x) ':b \"s\") ':a))\n" ++ "(def a5 ((x i64)) -> any (get (map 'p x 'q nil) 'p))\n"),
        [
            "(def a1 nil -> i64 2)",
            "(def a2 ((x i64)) -> i64 x)",
            "(def a3 ((x i64) (y i64)) -> i64 x)",
            "(def a4 ((x i64)) -> any (print x))",
            "(def a5 ((x i64)) -> any x)"
        ],
        nil,
        5,
        Laws
    ).

%% Wave-T15 literal-get negatives: duplicate and case-folded duplicate keys, non-literal keys, absent keys, impure or
%% trapping discarded values and every kind of shadowing keep the get untouched.
% local
% !caps: (!io !fs-ro !try)
% -spec xao_st_t15_litget_rej(any()) -> boolean().
xao_st_t15_litget_rej(Laws) ->
    xao_st_t15_chk(
        "t15-litget-totality-and-shadow-safety",
        ("(def n1 ((x i64)) -> any (get (map ':a x ':a 2) ':a))\n" ++ "(def n2 ((x i64)) -> any (get (map '|K| x 'k 2 ':b 3) ':b))\n" ++ "(def n3 ((x i64) (k sym)) -> any (get (map k x ':b 2) ':b))\n" ++ "(def n4 ((x i64)) -> any (get (map ':a x) ':zz))\n" ++ "(def n5 ((x i64)) -> any (get (map ':a (print x) ':b 2) ':b))\n" ++ "(def n6 ((x any)) -> any (get (map ':a (car x) ':b 2) ':b))\n" ++ "(def n7 ((x i64) (get any)) -> any (get (map ':a x) ':a))\n" ++ "(def n8 ((x i64)) -> any (let ((map (lambda (k v) 5))) (get (map ':a x) ':a)))\n" ++ "(def n9 ((x i64)) -> any (get (map ':a x ':b (sys-time-ns)) ':a))\n" ++ "(def n10 ((x i64)) -> any (get (map ':a x ':b 2) (quote :a) 7))\n" ++ "(def n11 ((x i64)) -> any (quote (get (map ':a x) ':a)))\n"),
        [
            "(get (map ':a x ':a 2) ':a)",
            "(get (map 'k x 'k 2 ':b 3) ':b)",
            "(get (map k x ':b 2) ':b)",
            "(get (map ':a x) ':zz)",
            "(get (map ':a (print x) ':b 2) ':b)",
            "(get (map ':a (car x) ':b 2) ':b)",
            "(def n7 ((x i64) (get any)) -> any (get (map ':a x) ':a))",
            "(let ((map (lambda (k v) 5))) (get (map ':a x) ':a))",
            "(get (map ':a x ':b (sys-time-ns)) ':a)",
            "(get (map ':a x ':b 2) ':a 7)",
            "'(get (map ':a x) ':a)"
        ],
        nil,
        0,
        Laws
    ).

%% Wave-T15 literal-get under the certifying paths and against a top-level shadow: the law never fires under the
%% Lean-certificate mode, under `--equiv-orig`, or when a program redefines a builtin it relies on.
% local
% !caps: (!io !fs-ro !try)
% -spec xao_st_t15_litget_modes(any()) -> boolean().
xao_st_t15_litget_modes(Laws) ->
    Src = "(def a1 () -> i64 (get (map ':a 1 ':b 2) ':b))\n",
    xao_all_pass(
        xao_st_t15_check(
            "t15-litget-off-under-lean-cert",
            Src,
            ["(get (map ':a 1 ':b 2) ':b)"],
            nil,
            0,
            0,
            Laws,
            true,
            true
        ),
        xao_st_t15_check(
            "t15-litget-off-under-equiv-orig",
            Src,
            ["(get (map ':a 1 ':b 2) ':b)"],
            nil,
            0,
            0,
            Laws,
            nil,
            nil
        ),
        xao_st_t15_chk(
            "t15-litget-off-when-top-level-shadowed",
            ("(def make-map () 7)\n" ++ Src),
            ["(get (map ':a 1 ':b 2) ':b)"],
            nil,
            0,
            Laws
        ),
        xao_st_report(
            "t15-equiv-orig-flag-parsed",
            begin
                R = xao_parse_args_loop(["--file", "x.aln", "--equiv-orig"], xao_default_opts()),
                case al_truthy(al_car(R)) of
                    true ->
                        (maps:get("equiv-orig", al_cdr(R), nil) =:= true);
                    false -> nil
                end
            end,
            "--equiv-orig is a boolean alien-opt flag"
        ),
        xao_st_report(
            "t15-litget-flag-reserved",
            case al_null(al_car(xao_parse_law_forms([[law, xao_t15_litget_flag(), [x], ['fx+', x, 0], x]]))) of
                true ->
                    case al_truthy(xao_t15_litget_on_p(nil, al_put(#{}, xao_t15_litget_flag(), true))) of
                        true ->
                            (al_null(xao_t15_litget_on_p(true, al_put(#{}, xao_t15_litget_flag(), true))) andalso
                                al_null(xao_t15_litget_on_p(nil, #{})));
                        false -> nil
                    end;
                false -> nil
            end,
            "the enabling sentinel cannot be forged by a custom law and is ignored under the Lean mode"
        )
    ).

%% Wave-T15 literal-get verifier: it accepts the rewrites the law makes and rejects forged ones.
% local
% !caps: !io
% -spec xao_st_t15_litget_verifier() -> boolean().
xao_st_t15_litget_verifier() ->
    Sh = al_put(#{}, x, true),
    Iv = al_put(#{}, x, fix),
    xao_st_report(
        "t15-litget-verifier",
        case al_truthy(xao_litget_verify([get, [map, [quote, ':a'], 1, [quote, ':b'], 2], [quote, ':b']], 2, #{}, #{}, nil)) of
            true ->
                case al_truthy(xao_litget_verify([f, [get, [map, [quote, ':a'], x], [quote, ':a']]], [f, x], Sh, Iv, nil)) of
                    true ->
                        (al_null(xao_litget_verify([get, [map, [quote, ':a'], 1, [quote, ':b'], 2], [quote, ':b']], 1, #{}, #{}, nil)) andalso
                            al_null(xao_litget_verify([get, [map, [quote, ':a'], 1, [quote, ':a'], 2], [quote, ':a']], 1, #{}, #{}, nil)) andalso
                            al_null(xao_litget_verify(
                                [get, [map, [quote, ':a'], 1, [quote, ':b'], [car, y]], [quote, ':a']],
                                1,
                                #{},
                                #{},
                                nil
                            )) andalso
                            al_null(xao_litget_verify([quote, [get, [map, [quote, ':a'], 1], [quote, ':a']]], [quote, 1], #{}, #{}, nil)) andalso
                            al_null(xao_litget_verify(
                                ['let', [[get, car]], [get, [map, [quote, ':a'], 1], [quote, ':a']]],
                                ['let', [[get, car]], 1],
                                #{},
                                #{},
                                nil
                            )) andalso
                            al_null(xao_litget_verify([g, 1, 2], [g, 1], #{}, #{}, nil)));
                    false -> nil
                end;
            false -> nil
        end,
        "independent re-check of every literal-get rewrite"
    ).

%% Adversarial-review regressions (T15-VLO red team): binder scoping of the literal-get law (a rebound i64 name, a
%% `bind` producer, lambda type annotations), a module-qualified `:where` header shadowing builtins, and taint through
%% nested associated types, module-scoped record aliases and generic structs holding records.
% local
% !caps: (!io !fs-ro !try)
% -spec xao_st_t15_review(any()) -> boolean().
xao_st_t15_review(Laws) ->
    xao_all_pass(
        xao_st_t15_chk(
            "t15-review-litget-binder-scope",
            ("(def boom ((x i64)) -> i64 (let ((x \"nf\")) (get (map ':a (fx+ x 1) ':b 42) ':b)))\n" ++ "(def f () (bind (a b) (values (get (map ':k a ':m 1) ':m) 2) (+ a b)))\n" ++ "(def g () (lambda ((x i64)) (get (map ':a i64 ':b 2) ':b)))\n" ++ xao_st_t15_sib()),
            [
                "(get (map ':a (fx+ x 1) ':b 42) ':b)",
                "(values (get (map ':k a ':m 1) ':m) 2)",
                "(get (map ':a i64 ':b 2) ':b)",
                "(def sib ((x i64)) -> i64 7)"
            ],
            nil,
            1,
            Laws
        ),
        xao_st_t15_chk(
            "t15-review-qualified-where-shadow",
            ("(module M (export Seq seq-len) (trait (Seq c) (seq-len ((xs c)) -> i64)) (impl (Seq str) (def seq-len ((xs str)) -> i64 (len xs))))\n" ++ "(def (get c :where (M/Seq c)) ((m any) (k any)) -> i64 99)\n(def (fx+ c :where (M/Seq c)) ((a i64) (b i64)) -> i64 777)\n" ++ "(def f () -> i64 (get (map ':a 1 ':b 2) ':b))\n(def g () -> i64 (fx+ 1 2))\n"),
            ["(def f nil -> i64 (get (map ':a 1 ':b 2) ':b))", "(def g nil -> i64 (fx+ 1 2))"],
            nil,
            0,
            Laws
        ),
        xao_st_t15_check(
            "t15-review-taint-nested-assoc-scoped-alias-generic-struct",
            ("(trait (Seq c) (:type Elem) (seq-head ((xs c)) -> (? Elem)))\n" ++ "(impl (Seq str) (:type Elem num) (def seq-head ((xs str)) -> (? num) 1.5))\n" ++ "(def (f c :where (Seq c)) ((xs c) (d (? (Elem c)))) -> any (- (+ d 1) 1))\n" ++ "(def (g c :where (Seq c)) ((xs c)) -> any (- (+ (seq-head xs) 1) 1))\n" ++ "(module M (export Cfg) (type Inner num) (type Cfg (record (:n Inner))))\n(type Outer (record (:c M/Cfg)))\n" ++ "(def h ((o Outer)) -> any (- (+ (get (get o ':c) ':n) 1) 1))\n" ++ "(struct (Box a) (r (record (:v a))))\n(def k ((b (Box num))) -> any (- (+ (get (box-r b) ':v) 1) 1))\n" ++ "(def u2 (x) (- (+ x 1) 1))\n"),
            [
                "(def (f c :where (seq c)) ((xs c) (d (? (elem c)))) -> any (- (+ d 1) 1))",
                "(def (g c :where (seq c)) ((xs c)) -> any (- (+ (seq-head xs) 1) 1))",
                "(def h ((o outer)) -> any (- (+ (get (get o ':c) ':n) 1) 1))",
                "(def k ((b (box num))) -> any (- (+ (get (box-r b) ':v) 1) 1))",
                "(def u2 (x) x)"
            ],
            nil,
            1,
            0,
            xao_st_t15_claws(Laws),
            nil,
            true
        )
    ).

%% Wave-T15 gate for alien-opt: acceptance, rejection, taint safety and literal-get totality/mode safety.
% !caps: (!io !fs-ro !try)
% -spec xao_st_test_t15(any()) -> boolean().
xao_st_test_t15(Laws) ->
    xao_all_pass(
        xao_st_t15_traits_ok(Laws),
        xao_st_t15_traits_rej(Laws),
        xao_st_t15_rec_grammar(),
        xao_st_t15_records(Laws),
        xao_st_t15_taint(Laws),
        xao_st_t15_taint_kinds(),
        xao_st_t15_litget_ok(Laws),
        xao_st_t15_litget_rej(Laws),
        xao_st_t15_litget_modes(Laws),
        xao_st_t15_litget_verifier(),
        xao_st_t15_review(Laws)
    ).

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

