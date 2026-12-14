% [Alien pure view (erlang) | 136 fns, 0 structs | 68 effectful]
% effects: sys-exec=29, spawn=1
-module(alien_mod).
-export([xat_check_p17a/3, xat_has_lean_p/0, xat_check_p17b/3, xat_p17c_src/0, xat_p17c_hygiene_src/0, xat_check_p17c/3, xat_p17d_single_src/0, xat_check_p17d_multifile/4, xat_check_p17d_rejects/3, xat_fe_src/0, xat_fe_parse_exp/0, xat_fe_sandbox_exp/0, xat_fe_reject_cases/0, xat_fe_jit_reject_src/1, xat_check_frontend_fixes/3, xat_check_frontend_evalfast/3, xat_check_unique_contract_types_loop/4, xat_check_unique_contract_types/2, xat_check_unique_contract_order/3, xat_run_phase18/2, xat_p19_nums/3, xat_p19_src/0, xat_p19_sb_src/0, xat_p19_calls/0, xat_p19_exp_sb/0, xat_p19_run_calls/5, xat_p19_collect_names/4, xat_p19_collect_std/3, xat_p19_builtin_defs/4, xat_p19_chunk_sum/4, xat_p19_builtin_sum/4, xat_p19_drop_jit/2, xat_p19_drop_ffi/2, xat_p19_builtin_parity/4, xat_p19_reject_cases/0, xat_p19_jit_reject_src/1, xat_p19_evalfast/3, xat_run_phase19/2, xat_p20_params/3, xat_p20_src/0, xat_p20_calls/0, xat_p20_fifo_src/1, xat_run_phase20/2, xat_p21_src/0, xat_p21_calls/0, xat_p21_shadow_src/0, xat_p21_shadow_calls/0, xat_p21_repeat/3, xat_p21_eval_calls/3, xat_p21_seed_of/1, xat_p21_seed_check/1, xat_p21_thread_src/0, xat_p21_thread_calls/0, xat_p21_thread_run/4, xat_p21_shadow_run/3, xat_p21_fmt_cli_run/2, xat_p21_defmacro_src/0, xat_p21_defmacro_calls/0, xat_p21_defmacro_run/3, xat_p21_xao_body_labels/2, xat_p21_xao_and_lib_macros_run/2, xat_p21_audit_regressions_run/3, xat_p21_audit2_regressions_run/3, xat_run_phase21_body/3, xat_run_phase21/2, xat_first_line/1, xat_rg_out_line/1, xat_rg_compile/4, xat_rg_expect_cerr/6, xat_rg_expect_eval_cerr/3, xat_rg_expect_line/3, xat_rg_run_compiled/8, xat_rg_note_line/3, xat_rg_collect_loop/3, xat_rg_drop_tok/3, xat_rg_effective_modes/1, xat_rg_timeout/2, xat_rg_a64_build/7, xat_rg_a64_exec/5, xat_rg_run_a64_tier/10, xat_rg_run_a64/9, xat_rg_print_lines/1, xat_sorted_strs_p/2, xat_str_lt/2, xat_sort_strs_split/3, xat_sort_strs_merge/3, xat_sort_strs/1, xat_rg_mode_valid/1, xat_rg_modes_loop/2, xat_rg_has/2, xat_rg_collect_files/2, xat_rg_heavy_src_p/1, xat_rg_push_bkt/3, xat_rg_flatten_bkts/3, xat_rg_prepare_loop/5, xat_rg_prepare/2, xat_rg_check_cerr_res/4, xat_rg_exec_eval/6, xat_rg_exec_o1/9, xat_rg_exec_o2/8, xat_rg_notc_tier/8, xat_rg_exec_notc/8, xat_rg_unit_needs_dm_p/1, xat_rg_exec_unit/6, xat_rg_store_pairs/3, xat_rg_unit_fail_pairs/2, xat_rg_serial_loop/7, xat_rg_worker/8, xat_rg_spawn_workers/7, xat_rg_dispatch_init/4, xat_rg_fail_queued_units/3, xat_rg_pool_loop/5, xat_rg_display_modes/2, xat_rg_collect_case_modes/5, xat_rg_finish_specs/5, xat_rg_any_notc_p/1, xat_rg_aggregate/4, xat_run_regress/2, xat_default_cfg/0]).

%% Phase 18A: verify generic `data`/`struct` parity and 5 static type-parameter/unification error rejections.
% !caps: (!io !fs !exec)
xat_check_p17a(CliBin, Comp, Td) ->
    xat_bind_err(
        ep(gc),
        xat_p14_check_parity(
            Comp,
            Td,
            "p17a_gen",
            xat_p17a_src(),
            "p17a-run",
            "(0 42 -1 3 7 \"hi\")",
            true,
            "Phase17A-generics"
        ),
        xat_check_cli_rejects_loop(
            CliBin,
            Comp,
            Td,
            [
                [
                    "p17a_rej_arity",
                    "(data (Option a) (None) (Some (val a)))\n(def f ((x (Option i64 str))) 1)\n",
                    nil,
                    ["Type error", "expects 1 type argument"],
                    "Phase17A-rej-arity"
                ],
                [
                    "p17a_rej_unify",
                    "(data (Option a) (None) (Some (val a)))\n(def f () -> (Option i64) (Some \"hi\"))\n",
                    nil,
                    ["Type error", "expected"],
                    "Phase17A-rej-unify"
                ],
                [
                    "p17a_rej_duptp",
                    "(data (Dup a a) (Mk (x a)))\n",
                    nil,
                    ["Type error", "duplicate type parameter"],
                    "Phase17A-rej-dup-tparam"
                ],
                [
                    "p17a_rej_primtp",
                    "(struct (Bad i64) (x i64))\n",
                    nil,
                    ["Type error", "invalid type parameter"],
                    "Phase17A-rej-prim-tparam"
                ],
                [
                    "p17a_rej_unann_helper",
                    "(data (Option a) (None) (Some (val a)))\n(def mk () (Some \"bad\"))\n(def take-o ((x (Option i64))) -> i64 1)\n(def main () (take-o (mk)))\n",
                    nil,
                    ["Type error"],
                    "Phase17A-rej-unann-helper"
                ]
            ]
        )
    ).

%% Check whether a usable `lean` binary is present on the host.
% !caps: !exec
xat_has_lean_p() ->
    (not (xat_lean_path() =:= "")).

%% Phase 18B: verify inline parameter/return refinements at -O1/-O2/`--check-contracts` and (when Lean is installed) 8 `--verify` proof checks.
% !caps: (!io !fs !exec)
xat_check_p17b(CliBin, Comp, Td) ->
    BO1 = xat_path_join(Td, "p17b_o1_elf"),
    BO2 = xat_path_join(Td, "p17b_o2_elf"),
    BChk = xat_path_join(Td, "p17b_chk_elf"),
    BChk1 = xat_path_join(Td, "p17b_chk1_elf"),
    LpVok = xat_put_file(
        Td,
        "p17b_v_inline_ok.aln",
        "(def pos-inc ((x i64 (>= x 0))) -> (i64 (> result 0)) (+ x 1))\n"
    ),
    LpVbadRet = xat_put_file(
        Td,
        "p17b_v_inline_bad.aln",
        "(def bad-inc ((x i64 (>= x 0))) -> (i64 (> result 100)) (+ x 1))\n"
    ),
    LpVbadI32 = xat_put_file(
        Td,
        "p17b_v_bad_i32.aln",
        "(def bad-i32 ((v i32-vec)) -> i64 (ensures (= result 0)) (i32-vec-ref v 999))\n"
    ),
    LpVbadU8f = xat_put_file(
        Td,
        "p17b_v_bad_u8f.aln",
        "(def bad-u8f ((v u8-vec)) -> i64 (ensures (>= result -1)) (u8-vec-find v 1 999))\n"
    ),
    LpVbadBm = xat_put_file(
        Td,
        "p17b_v_bad_bm.aln",
        "(def bad-bm ((b bool) (x i64)) -> bool (ensures (= result nil)) (match b (t :when (> x 0) t) (nil :when (> x 0) nil)))\n"
    ),
    LpVbadParlet = xat_put_file(
        Td,
        "p17b_v_parlet.aln",
        "(def bad-parlet ((v i32-vec) (w i32-vec) (n i64)) -> i64 (requires (= (i32-vec-len v) n) (> n 0)) (ensures (= result 0)) (let ((v w) (m (i32-vec-len v))) (i32-vec-ref v 0)))\n"
    ),
    LpVbadOrt = xat_put_file(
        Td,
        "p17b_v_ort.aln",
        "(data OptR2 (NoneR2) (SomeR2 (v i64)))\n(def bad-ort ((x OptR2)) -> i64 (ensures (= result 1)) (match x ((or NoneR2 t) 1)))\n"
    ),
    LpVbadIo = xat_put_file(Td, "p17b_v_io_skip.aln", "(def u-skip (x) (ensures (> result 0)) (+ x 1))\n"),
    LpVbadJson2 = xat_put_file(
        Td,
        "p17b_v_json2.aln",
        "(def ok-first ((x i64 (>= x 0))) -> (i64 (>= result 0)) x)\n(def bad-second ((x i64 (>= x 0))) -> (i64 (> result 0)) x)\n"
    ),
    Lp = xat_put_file(
        Td,
        "p17b_ref.aln",
        string_join(
            [
                "(struct p17pt (x i64))",
                "(def p17-safe-at ((v vec) (i i64 (and (>= i 0) (< i (vec-len v))))) -> (i64 (>= result 0))",
                "  (vec-ref v i))",
                "(def p17-clamp ((x i64 (>= x 0))) -> (i64 (>= result 10))",
                "  (if (< x 100) x 100))",
                "(def p17-mkpt ((x i64)) -> (p17pt (> (p17pt-x result) 0))",
                "  (make-p17pt x))",
                "(def p17-nonempty ((x i64)) -> (list (pairp result))",
                "  (if (> x 0) (list x) nil))",
                "(def p17-patch-u8 ((buf !u8-vec) (idx i64) (b i64)) -> i64",
                "  (requires (and (>= idx 0) (< idx (u8-vec-len buf)) (>= b 0) (<= b 255)))",
                "  (ensures (= result (u8-vec-len buf)))",
                "  (u8-vec-len (u8-vec-set buf idx b)))",
                "(def p17-bump-u ((v !i64-vec)) -> !i64-vec",
                "  (requires (> (i64-vec-len v) 0))",
                "  (ensures (= (i64-vec-ref result 0) (+ (i64-vec-ref v 0) 1)))",
                "  (i64-vec-set v 0 (+ (i64-vec-ref v 0) 1)))",
                "(def p17-bump-u-guard ((v !i64-vec)) -> !i64-vec",
                "  (ensures (or (<= (i64-vec-len v) 0) (= (i64-vec-ref result 0) (+ (i64-vec-ref v 0) 1))))",
                "  (if (<= (i64-vec-len v) 0) v (i64-vec-set v 0 (+ (i64-vec-ref v 0) 1))))",
                "(def p17-bump-u-buggy ((v !i64-vec)) -> !i64-vec",
                "  (requires (> (i64-vec-len v) 0))",
                "  (ensures (= (i64-vec-ref result 0) (+ (i64-vec-ref v 0) 1)))",
                "  (i64-vec-set v 0 (+ (i64-vec-ref v 0) 2)))",
                "(def p17b-ok () (list (p17-safe-at (vec 10 20 30) 1) (p17-clamp 25) (p17pt-x (p17-mkpt 9)) (p17-nonempty 4)))",
                "(def p17b-uniq-ok () (let* ((n (p17-patch-u8 (u8-vec-from-list '(10 20 30)) 1 99)) ((v1 !i64-vec) (p17-bump-u (i64-vec-make 4 10))) ((v2 !i64-vec) (p17-bump-u-guard (i64-vec-make 0 0))) ((v3 !i64-vec) (p17-bump-u-guard (i64-vec-make 2 20)))) (list n (i64-vec-ref v1 0) (i64-vec-len v2) (i64-vec-ref v3 0))))",
                "(def p17b-bad-param () (p17-safe-at (vec 10 20) 5))",
                "(def p17b-bad-ret () (p17-clamp 5))",
                "(def p17b-bad-mkpt () (p17-mkpt -1))",
                "(def p17b-bad-nonempty () (p17-nonempty 0))",
                "(def p17b-bad-uniq-ens () (i64-vec-ref (p17-bump-u-buggy (i64-vec-make 4 10)) 0))"
            ],
            "\n"
        )
    ),
    LpBadv = xat_put_file(
        Td,
        "p17b_bad_verify.aln",
        "(def p17b-badv ((x i64)) -> i64 !io\n  (ensures (> result 0))\n  0)\n"
    ),
    case xat_checks(
        a__ok(
            CliBin("--compiler", Comp, "--file", Lp, "-O1", "--bin", BO1),
            ("Built")(),
            "Phase17B build -O1"
        ),
        a__ok(
            CliBin("--compiler", Comp, "--file", Lp, "-O2", "--bin", BO2),
            ("Built")(),
            "Phase17B build -O2"
        ),
        a__ok(
            CliBin("--compiler", Comp, "--file", Lp, "-O1", "--check-contracts", "--bin", BChk1),
            ("Built")(),
            "Phase17B build -O1 --check-contracts"
        ),
        a__ok(
            CliBin("--compiler", Comp, "--file", Lp, "-O2", "--check-contracts", "--bin", BChk),
            ("Built")(),
            "Phase17B build -O2 --check-contracts"
        ),
        a__fail(
            CliBin("--compiler", Comp, "--file", LpBadv, "--verify"),
            ("error")(),
            "Phase17B --verify !io+ensures fail-closed"
        )
    ) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            begin
                ERt = xat_checks(
                    xat_call_ok(BO1, "p17b-ok", "(20 25 9 (4))", "Phase17B valid -O1"),
                    xat_call_ok(BO2, "p17b-ok", "(20 25 9 (4))", "Phase17B valid -O2"),
                    xat_call_ok(BChk, "p17b-ok", "(20 25 9 (4))", "Phase17B valid --check-contracts"),
                    xat_call_ok(BChk1, "p17b-uniq-ok", "(3 11 0 21)", "Phase17B unique+ensures -O1 --check-contracts"),
                    xat_call_ok(BChk, "p17b-uniq-ok", "(3 11 0 21)", "Phase17B unique+ensures -O2 --check-contracts"),
                    a__fail(
                        BChk1("--call", "p17b-bad-uniq-ens"),
                        ("Contract violation")("ensures"),
                        "Phase17B unique+ensures -O1 violation trap"
                    ),
                    a__fail(
                        BChk("--call", "p17b-bad-uniq-ens"),
                        ("Contract violation")("ensures"),
                        "Phase17B unique+ensures -O2 violation trap"
                    ),
                    xat_call_ok(BO2, "p17b-bad-ret", "5", "Phase17B unchecked bad-ret"),
                    a__fail(
                        BChk("--call", "p17b-bad-param"),
                        ("Contract violation")("requires"),
                        "Phase17B checked param trap"
                    ),
                    a__fail(
                        BChk("--call", "p17b-bad-ret"),
                        ("Contract violation")("ensures"),
                        "Phase17B checked ret trap"
                    ),
                    a__fail(
                        BChk("--call", "p17b-bad-mkpt"),
                        ("Contract violation")("ensures"),
                        "Phase17B checked struct ret trap"
                    ),
                    a__fail(
                        BChk("--call", "p17b-bad-nonempty"),
                        ("Contract violation")("ensures"),
                        "Phase17B checked list ret trap"
                    ),
                    a__fail(
                        BO1("--call", "p17b-bad-param"),
                        ("Index out of bounds")(),
                        "Phase17B unchecked -O1 retains OOB"
                    ),
                    a__fail(
                        BO2("--call", "p17b-bad-param"),
                        ("Index out of bounds")(),
                        "Phase17B unchecked -O2 retains OOB"
                    )
                ),
                case (not (ERt =:= nil orelse ERt =:= [])) of
                    true -> ERt;
                    false -> case (not ((not al_truthy(xat_lean_skip("Phase17B --verify refinement checks (7)", Td))) andalso
                        (al_truthy(xat_stat_exists(xat_path_join(xat_dirname(CliBin), "alien-lean"))) orelse
                            al_truthy(xat_stat_exists("build/alien-lean"))))) of
                        true -> nil;
                        false -> xat_checks(
                            a__ok(
                                CliBin("--verify", "--file", LpVok, "--json"),
                                ("\"ok\":true")("\"stage\":\"verify\"", "\"contracts\":1,", "\"theorems\":1,", "\"sorry\":0", "\"lean_exit\":0"),
                                "Phase17B --verify inline-refinement ok"
                            ),
                            a__fail_out(
                                CliBin("--verify", "--file", LpVbadRet, "--json"),
                                ("\"ok\":false")(),
                                "Phase17B --verify broken inline-refinement fails"
                            ),
                            a__fail_out(
                                CliBin("--verify", "--file", LpVbadJson2, "--json"),
                                ("\"ok\":false")("error: unsolved goals"),
                                "Phase17B --verify --json reports Lean error line after passing theorem"
                            ),
                            a__fail_out(
                                CliBin("--verify", "--file", LpVbadI32, "--json"),
                                ("\"ok\":false")(),
                                "Phase17B --verify OOB i32-vec-ref fails"
                            ),
                            a__fail_out(
                                CliBin("--verify", "--file", LpVbadU8f, "--json"),
                                ("\"ok\":false")(),
                                "Phase17B --verify invalid u8-vec-find start fails"
                            ),
                            a__fail_out(
                                CliBin("--verify", "--file", LpVbadBm, "--json"),
                                ("\"ok\":false")(),
                                "Phase17B --verify guarded non-exhaustive bool match fails"
                            ),
                            a__fail_out(
                                CliBin("--verify", "--file", LpVbadParlet, "--json"),
                                ("\"ok\":false")(),
                                "Phase17B --verify parallel let v/w fails"
                            ),
                            a__fail_out(
                                CliBin("--verify", "--file", LpVbadOrt, "--json"),
                                ("\"ok\":false")(),
                                "Phase17B --verify or-pattern t fails"
                            ),
                            a__fail_out(
                                CliBin("--verify", "--file", LpVbadIo, "--json"),
                                ("\"ok\":false")("cannot extract contract"),
                                "Phase17B --verify untyped ensures fail-closed"
                            )
                        )
                    end
                end
            end
    end.

%% Return the Phase 18C deep-`match` fixture (`:when` guards, `or`/`OR` patterns, nested ADTs, `recv-match` nested `or`, sentinel hygiene).
xat_p17c_src() ->
    string_join(
        [
            "(data p17expr (Lit (v i64)) (Neg (e p17expr)) (Add (l p17expr) (r p17expr)))",
            "(data p17color P17Red P17Blue)",
            "(data p17lr (P17L (v i64)) (P17R (v i64)))",
            "(def- p17-nested-adt (p)",
            "  (match p",
            "    ((cons P17Red x) x)",
            "    (_ 0)))",
            "(def- p17-recv-or-nested () !actors",
            "  (let ((x 99))",
            "    (send (self) (cons 1 (P17R 77)))",
            "    (recv-match",
            "      ((cons 1 (or (P17L x) (P17R x))) x)",
            "      ((:after 100) -1))))",
            "(def- p17-f64-at-gc (v (fv f64-vec) (x f64)) -> f64",
            "  (progn (at v 0) (f64+ x (f64-vec-ref fv 0))))",
            "(def- p17-f64-at-loop ((n i64) v (fv f64-vec) (acc f64)) -> f64",
            "  (if (fx<= n 0) acc (p17-f64-at-loop (fx- n 1) v fv (p17-f64-at-gc v fv acc))))",
            "(def- p17-gmatch (x)",
            "  (match x",
            "    ((list a b) :when (> a b) (fx+ a b))",
            "    ((list a b) :when (fx= a 0) (fx* b 10))",
            "    ((or (list a b) (vec a b)) (fx- b a))",
            "    (_ -1)))",
            "(def- p17-or-upper (x)",
            "  (match x",
            "    ((OR 10 20) 1)",
            "    ((OR (list a b) (vec a b)) (fx+ a b))",
            "    (_ 0)))",
            "(def- p17-eval-e ((e p17expr)) -> i64",
            "  (match e",
            "    ((Lit v) :when (fx< v 0) (fx- 0 v))",
            "    ((Lit v) v)",
            "    ((Neg (Lit v)) :when (fx= v 0) 999)",
            "    ((Neg sub) (fx- 0 (p17-eval-e sub)))",
            "    ((Add (Lit a) (Lit b)) :when (fx= a b) (fx* a 10))",
            "    ((Add l r) (fx+ (p17-eval-e l) (p17-eval-e r)))))",
            "(def- p17-sentinel ((o p17lr)) -> i64",
            "  (match o",
            "    ((P17L v) :when (fx> v 0) (let ((__xm_else_sentinel 41)) (fx+ __xm_else_sentinel 1)))",
            "    ((P17L v) v)",
            "    ((P17R v) v)))",
            "(def p17c-run () !actors",
            "  (let ((f32v (f32-vec-make 2 (f64 \"1.5\")))",
            "        (f64v (f64-vec-from-list (list (f64 \"2.0\") (f64 \"2.0\")))))",
            "    (list (p17-gmatch '(5 2))",
            "          (p17-gmatch '(0 4))",
            "          (p17-gmatch '(2 9))",
            "          (p17-gmatch (vec 3 11))",
            "          (p17-gmatch 'other)",
            "          (p17-eval-e (Lit -7))",
            "          (p17-eval-e (Lit 7))",
            "          (p17-eval-e (Neg (Lit 0)))",
            "          (p17-eval-e (Neg (Lit 4)))",
            "          (p17-eval-e (Add (Lit 6) (Lit 6)))",
            "          (p17-eval-e (Add (Lit 3) (Neg (Lit 2))))",
            "          (p17-or-upper 20)",
            "          (p17-or-upper (vec 3 4))",
            "          (p17-nested-adt (cons (P17Blue) 42))",
            "          (p17-nested-adt (cons (P17Red) 42))",
            "          (p17-recv-or-nested)",
            "          (f64->int (p17-f64-at-loop 2500 f32v f64v (f64 \"0.0\")))",
            "          (p17-sentinel (P17L 5)))))"
        ],
        "\n"
    ).

%% Return the Phase 18C hygiene fixture ensuring shadowed `eq`/`vec-ref`/`car` don't hijack `match` and discarded deep `equal` still traps.
xat_p17c_hygiene_src() ->
    string_join(
        [
            "(def match-hygiene (value)",
            "  (let ((eq (lambda (a b) nil)) (equal (lambda (a b) nil))",
            "        (vecp (lambda (v) nil)) (vec-len (lambda (v) 0))",
            "        (fx= (lambda (a b) nil)) (vec-ref (lambda (v i) 0))",
            "        (pairp (lambda (p) nil)) (car (lambda (p) 0)) (cdr (lambda (p) 0)))",
            "    (match value",
            "      ((vec 7 \"text\" (cons x y)) :when (not (eq 0 0)) (list x y))",
            "      (_ nil))))",
            "(struct match-field (label str))",
            "(def typed-match ((value match-field)) -> str",
            "  (let ((vec-ref (lambda (v i) 0)))",
            "    (match value ((match-field label) label))))",
            "(def nested-value (n acc)",
            "  (if (fx= n 0) acc (nested-value (fx- n 1) (cons acc nil))))",
            "(def discarded-equal (a b) (progn (equal a b) 1))",
            "(def check-semantics () !try",
            "  (let ((a (nested-value 513 nil)) (b (nested-value 513 nil)))",
            "    (list (match-hygiene (vec 7 \"text\" (cons 11 13)))",
            "          (typed-match (make-match-field \"field\"))",
            "          (match '__xa_b_eq ((quote __xa_b_eq) 'quoted) (_ nil))",
            "          (at (xa-try (lambda () (discarded-equal a b))) 0))))"
        ],
        "\n"
    ).

%% Phase 18C: verify deep `match` and hygiene parity plus 8 static exhaustiveness, duplicate-arm, `:when`, `or`-var, and internal-alias rejects.
% !caps: (!io !fs !exec)
xat_check_p17c(CliBin, Comp, Td) ->
    case xat_first_err(
        [
            xat_p14_check_parity(
                Comp,
                Td,
                "p17c_match",
                xat_p17c_src(),
                "p17c-run",
                "(7 40 7 8 -1 7 7 999 -4 60 1 1 7 0 42 77 5000 42)",
                true,
                "Phase17C-deep-match"
            ),
            xat_p14_check_parity(
                Comp,
                Td,
                "p17c_hygiene",
                xat_p17c_hygiene_src(),
                "check-semantics",
                "((11 13) \"field\" quoted err)",
                nil,
                "Phase17C-match-hygiene-and-equality-trap"
            )
        ]
    ) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xat_check_cli_rejects_loop(
                CliBin,
                Comp,
                Td,
                [
                    [
                        "p17c_rej_nonexh",
                        "(data m2 (MA (x i64)) (MB))\n(def f (v) (match v ((MA x) :when (> x 0) x) (MB 0)))\n",
                        nil,
                        ["Non-exhaustive match", "missing variant"],
                        "Phase17C-rej-nonexh-guarded"
                    ],
                    [
                        "p17c_rej_dup",
                        "(data m2 (MA (x i64)) (MB))\n(def f (v) (match v ((MA x) x) ((MA y) (+ y 1)) (MB 0)))\n",
                        nil,
                        ["Match error", "duplicate pattern"],
                        "Phase17C-rej-dup-arm"
                    ],
                    [
                        "p17c_rej_nobody",
                        "(def f (v) (match v (x :when (> x 0))))\n",
                        nil,
                        ["Match error", "missing body after :when"],
                        "Phase17C-rej-when-nobody"
                    ],
                    [
                        "p17c_rej_orvars",
                        "(def f (v) (match v ((or (list a b) (list a c)) a) (_ 0)))\n",
                        nil,
                        ["Match error", "identical variables"],
                        "Phase17C-rej-or-mismatched"
                    ],
                    [
                        "p17c_rej_alias_local",
                        "(def f (x) (let ((__xa_b_eq (lambda (a b) nil))) (match x (7 1) (_ 0))))\n",
                        nil,
                        ["Forbidden internal compiler op", "__xa_b_eq"],
                        "Phase17C-rej-alias-local"
                    ],
                    [
                        "p17c_rej_alias_pattern",
                        "(def f (x) (match x ((cons __xa_b_eq _) 1) (_ 0)))\n",
                        nil,
                        ["Forbidden internal compiler op", "__xa_b_eq"],
                        "Phase17C-rej-alias-pattern"
                    ],
                    [
                        "p17c_rej_field_type",
                        "(struct match-field (label str))\n(def f ((v match-field)) -> i64 (let ((vec-ref (lambda (p i) 0))) (match v ((match-field label) label))))\n",
                        nil,
                        ["Type error", "return expected i64, got str"],
                        "Phase17C-rej-field-type"
                    ],
                    [
                        "p17c_rej_nested_t",
                        "(data mwrap (Mk (b bool)))\n(def f ((w mwrap)) (match w ((Mk t) 1)))\n",
                        nil,
                        ["Non-exhaustive match"],
                        "Phase17C-rej-nested-t"
                    ]
                ]
            )
    end.

%% Return the Phase 18D single-file `(module ...)` / `(import ...)` fixture testing `:only`, `:as`, private defs, and case-insensitive shadowing.
xat_p17d_single_src() ->
    string_join(
        [
            "(module m1",
            "  (export add1 Box make-box box-v val shad)",
            "  (struct Box (v i64))",
            "  (def- priv (x) (* x 100))",
            "  (def val () 999)",
            "  (def shad ((Val i64)) -> i64 Val)",
            "  (def add1 ((x i64)) -> i64 (+ x 1)))",
            "(module m2",
            "  (import m1 :only (add1 Box make-box box-v))",
            "  (export use-it)",
            "  (def use-it ((x i64)) -> i64 (box-v (make-box (add1 x)))))",
            "(import m1 :as a)",
            "(import m2)",
            "(def p17d-single-run () (list (a/add1 9) (use-it 40) (a/shad 7)))"
        ],
        "\n"
    ).

%% Phase 18D: verify multi-file dotted modules (`util.math`), diamond imports, `--lib-dir`, `--auto-xao`, and concurrent overlapping content-addressed bundles.
% !caps: (!fs !exec)
xat_check_p17d_multifile(CliBin, Comp, LinkerBin, Td) ->
    Proj = xat_path_join(Td, "p17d_proj"),
    Utild = xat_path_join(Proj, "util"),
    Libs = xat_path_join(Td, "p17d_libs"),
    Xaod = xat_path_join(Td, "p17d_xaod"),
    MainP = xat_path_join(Proj, "main.aln"),
    BaseP = xat_path_join(Proj, "base.aln"),
    XaoSingleP = xat_path_join(Xaod, "single_mod.aln"),
    AppBp = xat_path_join(Proj, "app_o2_elf"),
    Gate = xat_path_join(Td, "p17d_link_gate"),
    Wrapper = xat_path_join(Gate, "linker"),
    Exp = "(16 27 31 12 21)",
    ExpEdit = "(16 27 32 14 21)",
    sys_mkdir(Proj),
    sys_mkdir(Utild),
    sys_mkdir(Libs),
    sys_mkdir(Xaod),
    write_file(
        xat_path_join(Utild, "math.aln"),
        string_join(
            [
                "(module util.math",
                "  (export sq cube)",
                "  (def sq (x) (* x x))",
                "  (def- priv-scale (x) (* x 3))",
                "  (def cube (x) (* x (sq x))))"
            ],
            "\n"
        )
    ),
    write_file(BaseP, "(module base (export inc) (def inc (x) (+ x 1)))\n"),
    write_file(
        xat_path_join(Proj, "left.aln"),
        string_join(
            [
                "(module left",
                "  (import base :as b)",
                "  (import util.math :only (sq))",
                "  (export lfn)",
                "  (def lfn (x) (+ (sq x) (b/inc x))))"
            ],
            "\n"
        )
    ),
    write_file(
        xat_path_join(Proj, "right.aln"),
        string_join(
            ["(module right", "  (import base :only (inc))", "  (export rfn)", "  (def rfn (x) (* 2 (inc x))))"],
            "\n"
        )
    ),
    write_file(
        xat_path_join(Libs, "ext.aln"),
        "(module ext (export triple) (def triple (x) (* x 3)))\n"
    ),
    write_file(
        MainP,
        string_join(
            [
                "(import util.math :as m)",
                "(import left)",
                "(import right :as r)",
                "(import ext :only (triple))",
                "(def app-main () (list (m/sq 4) (m/cube 3) (lfn 5) (r/rfn 5) (triple 7)))"
            ],
            "\n"
        )
    ),
    write_file(XaoSingleP, xat_p17d_single_src()),
    Ep = xat_checks(
        a__ok(
            CliBin("--compiler", Comp, "--file", MainP, "--lib-dir", Libs, "-O1", "--run", "app-main"),
            Exp(),
            "Phase17D multi-file -O1 --lib-dir"
        ),
        a__ok(
            CliBin("--compiler", Comp, "--file", MainP, "--lib-dir", Libs, "-O2", "--bin", AppBp),
            ("Built")(),
            "Phase17D multi-file build -O2"
        ),
        xat_call_ok(AppBp, "app-main", Exp, "Phase17D multi-file -O2"),
        xat_cmd_call_ok(AppBp, "--gc-size", "65536", "app-main", Exp, "Phase17D multi-file -O2 GC64K"),
        a__ok(
            CliBin("--compiler", Comp, "--xao-linker", LinkerBin, "--file", XaoSingleP, "--auto-xao", "--run", "p17d-single-run"),
            ("(10 41 7)")(),
            "Phase17D --auto-xao single cold"
        ),
        a__ok(
            CliBin("--compiler", Comp, "--xao-linker", LinkerBin, "--file", XaoSingleP, "--auto-xao", "--run", "p17d-single-run"),
            ("(10 41 7)")(),
            "Phase17D --auto-xao single warm"
        ),
        a__ok(
            CliBin("--compiler", Comp, "--xao-linker", LinkerBin, "--file", MainP, "--lib-dir", Libs, "--auto-xao", "--run", "app-main"),
            Exp(),
            "Phase17D --auto-xao multi-file cold"
        ),
        a__ok(
            CliBin("--compiler", Comp, "--xao-linker", LinkerBin, "--file", MainP, "--lib-dir", Libs, "--auto-xao", "--run", "app-main"),
            Exp(),
            "Phase17D --auto-xao multi-file warm"
        )
    ),
    case (not (Ep =:= nil orelse Ep =:= [])) of
        true -> Ep;
        false -> case (not al_truthy(xat_stat_exists(xat_path_join(Xaod, ".alien_xao_cache")))) of
            true -> "Phase17D --auto-xao did not create .alien_xao_cache";
            false -> case (not al_truthy(xat_stat_exists(xat_path_join(Proj, ".alien_xao_cache")))) of
                true -> "Phase17D --auto-xao did not create proj/.alien_xao_cache";
                false -> _Mg = sys_mkdir(Gate),
                _Wedit = write_file(BaseP, "(module base (export inc) (def inc (x) (+ x 2)))\n"),
                case xat_checks(
                    a__ok(
                        CliBin("--compiler", Comp, "--xao-linker", LinkerBin, "--file", MainP, "--lib-dir", Libs, "--auto-xao", "--run", "app-main"),
                        ExpEdit(),
                        "Phase17D --auto-xao multi-file incremental edit"
                    ),
                    a__ok(
                        CliBin("--compiler", Comp, "--xao-linker", LinkerBin, "--file", MainP, "--lib-dir", Libs, "--auto-xao", "-O2", "--run", "app-main"),
                        ExpEdit(),
                        "Phase17D --auto-xao -O2 multi-file"
                    )
                ) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        case xat_expect_ok_exact(
                            [
                                "/bin/sh",
                                "-c",
                                string_join(
                                    [
                                        "set -eu; d=$1; exp=$2; shift 2",
                                        "\"$@\" --bin \"$d/p1\" > \"$d/p1.log\" 2>&1 & p1=$!",
                                        "\"$@\" --bin \"$d/p2\" > \"$d/p2.log\" 2>&1 & p2=$!",
                                        "wait \"$p1\" && wait \"$p2\"",
                                        "test \"$(\"$d/p1\" --call app-main)\" = \"$exp\"",
                                        "test \"$(\"$d/p2\" --call app-main)\" = \"$exp\"",
                                        "echo ok"
                                    ],
                                    "\n"
                                ),
                                "_",
                                Gate,
                                ExpEdit,
                                CliBin,
                                "--compiler",
                                Comp,
                                "--xao-linker",
                                LinkerBin,
                                "--file",
                                MainP,
                                "--lib-dir",
                                Libs,
                                "--auto-xao"
                            ],
                            "ok",
                            "Phase17D concurrent --auto-xao builds share cache cleanly"
                        ) of
                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                            _ ->
                                xat_expect_ok_exact(
                                    [
                                        "/bin/sh",
                                        "-c",
                                        "set -eu; c=$1; for f in \"$c\"/_bundle_*.aln; do if [ -e \"$f\" ]; then echo found_bundle; exit 1; fi; done; set -- \"$c\"/base_*.xao2; test \"$#\" -ge 2; echo ok",
                                        "_",
                                        xat_path_join(Proj, ".alien_xao_cache")
                                    ],
                                    "ok",
                                    "Phase17D --auto-xao uses per-module .xao2 objects without _bundle concatenation"
                                )
                        end
                end
            end
        end
    end.

%% Phase 18D: verify 17 module security/isolation rejects (path traversal, symlinks, cycles, private access, `.lisp` extension, `--auto-xao` flag conflicts).
% !caps: (!fs !exec)
xat_check_p17d_rejects(CliBin, Comp, Td) ->
    D = xat_path_join(Td, "p17d_rej"),
    Pkgd = xat_path_join(D, "realpkg"),
    Rlibs = xat_path_join(D, "real_libs"),
    Rentry = xat_path_join(D, "real_entry"),
    _M1 = sys_mkdir(D),
    _M2 = sys_mkdir(Pkgd),
    _M3 = sys_mkdir(Rlibs),
    _M4 = sys_mkdir(Rentry),
    _R1 = write_file(xat_path_join(D, "realmod.aln"), "(module symmod (export f) (def f () 1))\n"),
    _R2 = write_file(xat_path_join(Pkgd, "sub.aln"), "(module sympkg.sub (export g) (def g () 2))\n"),
    _R3 = write_file(xat_path_join(D, "ca.aln"), "(module ca (import cb) (export fa) (def fa () (fb)))\n"),
    _R4 = write_file(xat_path_join(D, "cb.aln"), "(module cb (import ca) (export fb) (def fb () (fa)))\n"),
    _R5 = write_file(
        xat_path_join(D, "privm.aln"),
        "(module privm (export pubf) (def- privf () 7) (def pubf () (privf)))\n"
    ),
    _R6 = write_file(xat_path_join(D, "ma.aln"), "(module ma (export clash) (def clash () 1))\n"),
    _R7 = write_file(xat_path_join(D, "mb.aln"), "(module mb (export clash) (def clash () 2))\n"),
    _R8 = write_file(
        xat_path_join(Rlibs, "ext.aln"),
        "(module ext (export triple) (def triple (x) (* x 3)))\n"
    ),
    _R9 = write_file(xat_path_join(Rentry, "locm.aln"), "(module locm (export lf) (def lf () 1))\n"),
    _R10 = write_file(xat_path_join(Rentry, "main.aln"), "(import locm)\n(def main () (lf))\n"),
    _S1 = sys_exec(["/bin/ln", "-s", "realmod.aln", xat_path_join(D, "symmod.aln")], ""),
    _S2 = sys_exec(["/bin/ln", "-s", "realpkg", xat_path_join(D, "sympkg")], ""),
    _S3 = sys_exec(["/bin/ln", "-s", "real_libs", xat_path_join(D, "sym_libs")], ""),
    _S4 = sys_exec(["/bin/ln", "-s", "real_entry", xat_path_join(D, "sym_entry")], ""),
    _E1 = write_file(xat_path_join(D, "bad_trav.aln"), "(import ../etc/passwd)\n(def f () 1)\n"),
    _E2 = write_file(xat_path_join(D, "bad_abs.aln"), "(import /etc/passwd)\n(def f () 1)\n"),
    _E3 = write_file(xat_path_join(D, "bad_symf.aln"), "(import symmod)\n(def main () (f))\n"),
    _E4 = write_file(xat_path_join(D, "bad_symd.aln"), "(import sympkg.sub)\n(def main () (g))\n"),
    _E5 = write_file(xat_path_join(D, "bad_cyc.aln"), "(import ca)\n(def main () (fa))\n"),
    _E6 = write_file(xat_path_join(D, "bad_unexp.aln"), "(import privm :as p)\n(def main () (p/privf))\n"),
    _E7 = write_file(xat_path_join(D, "bad_ambig.aln"), "(import ma)\n(import mb)\n(def main () (clash))\n"),
    _E8 = write_file(
        xat_path_join(D, "bad_macro_priv.aln"),
        "(module pm (export pub) (def priv () 7) (def pub () (priv)))\n(defmacro steal () '(pm/priv))\n(def main () (steal))\n"
    ),
    _E9 = write_file(
        xat_path_join(D, "bad_direct_priv.aln"),
        "(module pm (export pub) (def priv () 7) (def pub () (priv)))\n(def main () (pm/priv))\n"
    ),
    _E10 = write_file(xat_path_join(D, "bad_nested_imp.aln"), "(def main () (import ma) 1)\n"),
    _E11 = write_file(
        xat_path_join(D, "ok_symlib_entry.aln"),
        "(import ext :only (triple))\n(def main () (triple 1))\n"
    ),
    _E12 = write_file(
        xat_path_join(D, "bad_veclit_priv.aln"),
        "(module pmv (export pub) (def priv () 7) (def pub () (priv)))\n(def main () (at #(pmv/priv) 0))\n"
    ),
    _E13 = write_file(
        xat_path_join(D, "bad_9seg_mod.aln"),
        "(module a.b.c.d.e.f.g.h.i (export f) (def f () 1))\n(def main () 0)\n"
    ),
    _E14a = write_file(xat_path_join(D, "legacy_mod.lisp"), "(module legacy_mod (export lf) (def lf () 1))\n"),
    _E14b = write_file(xat_path_join(D, "bad_legacy_ext.aln"), "(import legacy_mod)\n(def main () (lf))\n"),
    BadOut = xat_path_join(D, "bad_out"),
    xat_checks(
        a__fail(
            CliBin("--compiler", Comp, "--file", xat_path_join(D, "bad_trav.aln"), "--bin", BadOut),
            ("Security error")("invalid module name"),
            "Phase17D-rej-traversal"
        ),
        a__fail(
            CliBin("--compiler", Comp, "--file", xat_path_join(D, "bad_abs.aln"), "--bin", BadOut),
            ("Security error")("invalid module name"),
            "Phase17D-rej-abspath"
        ),
        a__fail(
            CliBin("--compiler", Comp, "--file", xat_path_join(D, "bad_symf.aln"), "--bin", BadOut),
            ("Security error")("symlink"),
            "Phase17D-rej-symlink-file"
        ),
        a__fail(
            CliBin("--compiler", Comp, "--file", xat_path_join(D, "bad_symd.aln"), "--bin", BadOut),
            ("Security error")("symlink"),
            "Phase17D-rej-symlink-dir"
        ),
        a__fail(
            CliBin("--compiler", Comp, "--file", xat_path_join(D, "bad_cyc.aln"), "--bin", BadOut),
            ("Module error")("circular import"),
            "Phase17D-rej-cycle"
        ),
        a__fail(
            CliBin("--compiler", Comp, "--file", xat_path_join(D, "bad_unexp.aln"), "--bin", BadOut),
            ("Module error")("not exported"),
            "Phase17D-rej-unexported"
        ),
        a__fail(
            CliBin("--compiler", Comp, "--file", xat_path_join(D, "bad_ambig.aln"), "--bin", BadOut),
            ("Module error")("ambiguous unqualified import"),
            "Phase17D-rej-ambiguous"
        ),
        a__fail(
            CliBin("--compiler", Comp, "--file", xat_path_join(D, "bad_macro_priv.aln"), "--bin", BadOut),
            ("Module error")(),
            "Phase17D-rej-macro-priv"
        ),
        a__fail(
            CliBin("--compiler", Comp, "--file", xat_path_join(D, "bad_direct_priv.aln"), "--bin", BadOut),
            ("Module error")(),
            "Phase17D-rej-direct-priv"
        ),
        a__fail(
            CliBin("--compiler", Comp, "--file", xat_path_join(D, "bad_nested_imp.aln"), "--bin", BadOut),
            ("Module error")(),
            "Phase17D-rej-nested-import"
        ),
        a__fail(
            CliBin("--compiler", Comp, "--file", xat_path_join(D, "bad_veclit_priv.aln"), "--bin", BadOut),
            ("Module error")(),
            "Phase17D-rej-veclit-priv"
        ),
        a__fail(
            CliBin("--compiler", Comp, "--file", xat_path_join(D, "bad_9seg_mod.aln"), "--bin", BadOut),
            ("Module error")(),
            "Phase17D-rej-9seg-mod"
        ),
        a__fail(
            CliBin("--compiler", Comp, "--file", xat_path_join(D, "bad_legacy_ext.aln"), "--bin", BadOut),
            ("Module error")("not found"),
            "Phase17D-rej-legacy-lisp-ext"
        ),
        a__fail(
            CliBin("--compiler", Comp, "--file", xat_path_join(D, "ok_symlib_entry.aln"), "--lib-dir", xat_path_join(D, "sym_libs"), "--bin", BadOut),
            ("Security error")("symlink"),
            "Phase17D-rej-symlink-libdir"
        ),
        a__fail(
            CliBin("--compiler", Comp, "--file", xat_path_join(xat_path_join(D, "sym_entry"), "main.aln"), "--bin", BadOut),
            ("Security error")("symlink"),
            "Phase17D-rej-symlink-entrydir"
        ),
        a__fail(
            CliBin("--compiler", Comp, "--file", xat_path_join(Rentry, "main.aln"), "--auto-xao", "--shake", "--bin", BadOut),
            ("does not support --shake")(),
            "Phase17D-rej-autoxao-shake"
        ),
        a__fail(
            CliBin("--compiler", Comp, "--file", xat_path_join(Rentry, "main.aln"), "--auto-xao", "--target", "aarch64-linux", "--acr", "--bin", BadOut),
            ("--acr")("x86-64-linux only"),
            "Phase17D-rej-autoxao-a64-acr"
        ),
        a__fail(
            CliBin("--compiler", Comp, "--file", xat_path_join(Rentry, "main.aln"), "--auto-xao", "--trace", "*", "--bin", BadOut),
            ("does not support --trace")(),
            "Phase17D-rej-autoxao-trace"
        )
    ).

%% Return the Phase 18F frontend fixture exercising builtin `parse-lisp` (AOT/JIT/sandbox fuel/mem/AST bounds), dup-param/case/let, and stdlib redef.
xat_fe_src() ->
    string_join(
        [
            "(def fe-mk (n acc) (if (<= n 0) acc (fe-mk (- n 1) (cat acc \"(a b c) \"))))",
            "(def fe-nest (n acc) (if (<= n 0) acc (fe-nest (- n 1) (cat \"(\" (cat acc \")\")))))",
            "(def fe-ok () (let* ((a 1) (a (+ a 1))) (case a (1 'one) ((2 3) 'two) (else 'other))))",
            "(def fe-parse-run () !try",
            "  (list",
            "    (parse-lisp \"(1 2)\")",
            "    (parse-lisp \"; c\\n x 'y ''z -5 NIL T Foo\")",
            "    (parse-lisp \"(1 . 2) #(1 #(3) a) '() ()\")",
            "    (parse-lisp \"\")",
            "    (parse-lisp \"(a \\\"s\\\\n\\\" 'b)\")",
            "    (format-sexp (parse-lisp \"(a (b \\\"c\\\") 'd #(1 2))\"))",
            "    (equal (format-sexp (parse-lisp \"(def f (x) (+ x 1)) 'q #(1 2)\")) \"((def f (x) (+ x 1)) 'q #(1 2))\")",
            "    (xa-try (lambda () (parse-lisp \")\")))",
            "    (xa-try (lambda () (parse-lisp \"(1 2\")))",
            "    (xa-try (lambda () (parse-lisp \"'\")))",
            "    (xa-try (lambda () (parse-lisp \"(a ')\")))",
            "    (xa-try (lambda () (parse-lisp \"\\\"abc\")))",
            "    (xa-try (lambda () (parse-lisp \"#(1 . 2)\")))",
            "    (fe-ok)))",
            "(def fe-sandbox-run () !jit",
            "  (list",
            "    (xa-jit-sandbox '((def f (s) (parse-lisp s))) \"f\" (list \"(def g (x) (+ x 1))\") \"none\" 1048576 100000)",
            "    (xa-jit-sandbox '((def f (s) (parse-lisp s))) \"f\" (list \")\") \"none\" 1048576 100000)",
            "    (xa-jit-sandbox '((def f (s) (parse-lisp s))) \"f\" (list (fe-mk 2000 \"\")) \"none\" 1048576 3000)",
            "    (xa-jit-sandbox '((def f (s) (parse-lisp s))) \"f\" (list (cat \";\" (fe-mk 500 \"\"))) \"none\" 1048576 1000)",
            "    (xa-jit-sandbox '((def f (s) (len (parse-lisp s)))) \"f\" (list (fe-mk 2000 \"\")) \"none\" 4096 10000000)",
            "    (xa-jit-sandbox '((def f (s) (len (parse-lisp s)))) \"f\" (list (fe-mk 2000 \"\")) \"none\" 8000000 10000000)",
            "    (let ((forms (parse-lisp \"(def g (x) (+ x 1))\"))) (xa-jit-sandbox forms \"g\" (list 41) \"none\" 1048576 100000))",
            "    (xa-jit-sandbox (parse-lisp (cat \"(def g (x) \" (cat (fe-nest 300 \"x\") \")\"))) \"g\" (list 41) \"none\" 1048576 100000)",
            "    (xa-jit-sandbox-isolated '((def f (s) (parse-lisp s))) \"f\" (list \"(1 2 #(3))\") \"none\" 1048576 100000)",
            "    (xa-jit-sandbox '((def f (x x) x)) \"f\" (list 1 2) \"none\" 1048576 100000)",
            "    (xa-jit-sandbox '((def f (x) (case x (1 2) (1 3) (else 0)))) \"f\" (list 1) \"none\" 1048576 100000)",
            "    (xa-jit-sandbox '((def f (x) (let ((a 1) (a x)) a))) \"f\" (list 1) \"none\" 1048576 100000)",
            "    (xa-jit-sandbox '((def xa-std-parse-lisp (s) 1) (def f () 5)) \"f\" nil \"none\" 1048576 100000)))"
        ],
        "\n"
    ).

%% Return expected output for `fe-parse-run` covering valid syntax and 6 malformed parse error diagnostics.
xat_fe_parse_exp() ->
    "(((1 2)) (x 'y ''z -5 nil t foo) ((1 . 2) #(1 #(3) a) 'nil nil) nil ((a \"s\\n\" 'b)) \"((a (b \\\"c\\\") 'd #(1 2)))\" t #(err \"Unexpected ')'\") #(err \"Unclosed '(' or '#(' or dangling quote\") #(err \"Unclosed '(' or '#(' or dangling quote\") #(err \"Dangling quote before ')'\") #(err \"Unterminated string literal\") #(err \"Dotted pair syntax not allowed inside vector literal\") two)".

%% Return expected output for `fe-sandbox-run` covering sandbox `parse-lisp`, limits, duplicates, and stdlib redefinition blocks.
xat_fe_sandbox_exp() ->
    "(#(ok ((def g (x) (+ x 1)))) #(err \"Unexpected ')'\") #(err \"Sandbox fuel limit exceeded\") #(err \"Sandbox fuel limit exceeded\") #(err \"Sandbox memory limit exceeded\") #(ok 2000) #(ok 42) #(err \"Sandbox source too large (list nesting > 256, > 2048 elements per list or > 10000 in total)\") #(ok ((1 2 #(3)))) #(err \"Duplicate parameter x in f\") #(err \"Duplicate case key 1\") #(err \"Duplicate binding a in let\") #(err \"Sandbox forbids redefining stdlib/internal functions\"))".

%% Return 18 compile-time rejection cases for reserved `xa-std-*` redefinitions and duplicate parameters, `case` keys, and `let` bindings.
xat_fe_reject_cases() ->
    [
        [
            "fe_rej_stdredef",
            "(def xa-std-parse-lisp () 1)\n(def t () 5)\n",
            nil,
            ["Reserved internal name", "xa-std-parse-lisp"],
            "Phase18F-rej-stdlib-hook-redef"
        ],
        [
            "fe_rej_stdpartial",
            "(def xa-std-fmt-loop (a b c d e) 1)\n(def t () 5)\n",
            ["-O2"],
            ["Reserved internal name", "xa-std-fmt-loop"],
            "Phase18F-rej-stdlib-partial-redef"
        ],
        [
            "fe_rej_stdother",
            "(def xa-std-zzz-new () 1)\n(def t () 5)\n",
            nil,
            ["Reserved internal name", "xa-std-zzz-new"],
            "Phase18F-rej-stdlib-prefix"
        ],
        [
            "fe_rej_dupparam",
            "(def f (x x) x)\n(def t () (f 1 2))\n",
            nil,
            ["Duplicate parameter x in f"],
            "Phase18F-rej-dup-param"
        ],
        [
            "fe_rej_dupparam_ci",
            "(def f (a b A) a)\n",
            nil,
            ["Duplicate parameter a in f"],
            "Phase18F-rej-dup-param-case"
        ],
        [
            "fe_rej_duptyped",
            "(def f ((x i64) (x i64)) x)\n",
            nil,
            ["Duplicate parameter x in f"],
            "Phase18F-rej-dup-typed-param"
        ],
        [
            "fe_rej_dupdefm",
            "(def- g (a b a) a)\n(def f () (g 1 2 3))\n",
            nil,
            ["Duplicate parameter a in g"],
            "Phase18F-rej-dup-def-minus"
        ],
        [
            "fe_rej_duplam",
            "(def f () ((lambda (y z y) y) 1 2 3))\n",
            nil,
            ["Duplicate parameter y in lambda"],
            "Phase18F-rej-dup-lambda"
        ],
        [
            "fe_rej_dupbind",
            "(def f () (bind (a b a) (values 1 2 3) a))\n",
            nil,
            ["Duplicate variable a in bind"],
            "Phase18F-rej-dup-bind"
        ],
        [
            "fe_rej_dupmvlet",
            "(def f () (mv-let (a a) (values 1 2) a))\n",
            nil,
            ["Duplicate variable a in mv-let"],
            "Phase18F-rej-dup-mvlet"
        ],
        [
            "fe_rej_dupcase",
            "(def f (x) (case x (1 (quote a)) (1 (quote b)) (else 0)))\n",
            nil,
            ["Duplicate case key 1"],
            "Phase18F-rej-dup-case-num"
        ],
        [
            "fe_rej_dupcase_l",
            "(def f (x) (case x ((1 2) 7) ((3 2) 8) (else 0)))\n",
            ["-O2"],
            ["Duplicate case key 2"],
            "Phase18F-rej-dup-case-keylist"
        ],
        [
            "fe_rej_dupcase_d",
            "(def f (x) (case x (1 1) (2 2) (3 3) (4 4) (5 5) (6 6) (7 7) (8 8) (3 9) (else 0)))\n",
            nil,
            ["Duplicate case key 3"],
            "Phase18F-rej-dup-case-jumptable"
        ],
        [
            "fe_rej_dupcase_y",
            "(def f (x) (case x (aa 1) (bb 2) (AA 3) (else 0)))\n",
            nil,
            ["Duplicate case key aa"],
            "Phase18F-rej-dup-case-symbol"
        ],
        [
            "fe_rej_dupcase_s",
            "(def f (x) (case x (\"k\" 1) (\"j\" 2) (\"k\" 3) (else 0)))\n",
            nil,
            ["Duplicate case key k"],
            "Phase18F-rej-dup-case-string"
        ],
        [
            "fe_rej_dupcase_h",
            "(def f (x) (case x (1 1) (1000000 2) (5000000000 3) (1000000 4) (else 0)))\n",
            nil,
            ["Duplicate case key 1000000"],
            "Phase18F-rej-dup-case-sparse"
        ],
        [
            "fe_rej_duplet",
            "(def f () (let ((a 1) (b 2) (a 3)) a))\n",
            nil,
            ["Duplicate binding a in let"],
            "Phase18F-rej-dup-let"
        ],
        [
            "fe_rej_duplet_t",
            "(def f () (let (((a i64) 1) (a 2)) a))\n",
            nil,
            ["Duplicate binding a in let"],
            "Phase18F-rej-dup-let-typed"
        ]
    ].

%% Return one of 3 duplicate-param/case/let fixtures used to verify `--jit-aln` rejection parity.
xat_fe_jit_reject_src(N) ->
    case (N =:= 1) of
        true -> "(def fe-bad-param (x x) x)\n";
        false -> case (N =:= 2) of
            true -> "(def fe-bad-case (x) (case x (1 2) (1 3) (else 0)))\n";
            false -> "(def fe-bad-let () (let ((a 1) (a 2)) a))\n"
        end
    end.

%% Phase 18F: verify `parse-lisp` and duplicate/reserved-name rejections across AOT, JIT, sandbox, GC64K, CLI, and `--eval-fast`.
% !caps: (!io !fs !exec)
xat_check_frontend_fixes(CliBin, Comp, Td) ->
    Lp = xat_path_join(Td, "fe_front.aln"),
    Jp1 = xat_path_join(Td, "fe_jitrej1.aln"),
    Jp2 = xat_path_join(Td, "fe_jitrej2.aln"),
    Jp3 = xat_path_join(Td, "fe_jitrej3.aln"),
    Pe = xat_fe_parse_exp(),
    Se = xat_fe_sandbox_exp(),
    xat_bind_err(
        ep(gc),
        xat_p14_check_parity(
            Comp,
            Td,
            "fe_front",
            xat_fe_src(),
            "fe-parse-run",
            Pe,
            nil,
            "Phase18F-parse-lisp-AOT"
        ),
        begin
            _W = [
                write_file(Jp1, xat_fe_jit_reject_src(1)),
                write_file(Jp2, xat_fe_jit_reject_src(2)),
                write_file(Jp3, xat_fe_jit_reject_src(3))
            ],
            xat_checks(
                xat_cmd_call_ok(Comp, "--jit-aln", Lp, "fe-parse-run", Pe, "Phase18F parse-lisp JIT"),
                a__exact(
                    Comp("--gc-size", "65536", "--jit-aln", Lp, "--call", "fe-parse-run"),
                    Pe,
                    "Phase18F parse-lisp JIT GC64K"
                ),
                xat_cmd_call_ok(
                    Comp,
                    "--jit-aln",
                    Lp,
                    "fe-sandbox-run",
                    Se,
                    "Phase18F sandbox parse-lisp+dup+std-redef"
                ),
                a__exact(
                    Comp("--gc-size", "65536", "--jit-aln", Lp, "--call", "fe-sandbox-run"),
                    Se,
                    "Phase18F sandbox GC64K"
                ),
                a__fail(
                    Comp("--jit-aln", Jp1, "--call", "fe-bad-param"),
                    ("Duplicate parameter x in fe-bad-param")(),
                    "Phase18F JIT rej dup param"
                ),
                a__fail(
                    Comp("--jit-aln", Jp2, "--call", "fe-bad-case"),
                    ("Duplicate case key 1")(),
                    "Phase18F JIT rej dup case"
                ),
                a__fail(
                    Comp("--jit-aln", Jp3, "--call", "fe-bad-let"),
                    ("Duplicate binding a in let")(),
                    "Phase18F JIT rej dup let"
                ),
                xat_check_cli_rejects_loop(CliBin, Comp, Td, xat_fe_reject_cases()),
                xat_check_frontend_evalfast(CliBin, Comp, Td)
            )
        end
    ).

%% Verify the warm compile daemon's `--eval-fast` enforces duplicate checks and exposes `parse-lisp` cleanly.
% !caps: (!fs !exec)
xat_check_frontend_evalfast(CliBin, Comp, Td) ->
    Ddir = xat_path_join(Td, "fe_daemon"),
    _Mk = sys_mkdir(Ddir),
    case xat_expect_ok_tokens(
        [CliBin, "--compiler", Comp, "--daemon-start", "--daemon-dir", Ddir, "--json"],
        ["\"ok\":true"],
        "Phase18F daemon-start"
    ) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            begin
                EBody = xat_checks(
                    a__fail_out(
                        CliBin("--eval-fast", "(def f (x x) x)", "--run", "f", "--args", "(1 2)", "--daemon-dir", Ddir, "--json"),
                        ("\"ok\":false")("Duplicate parameter x in f"),
                        "Phase18F --eval-fast dup param"
                    ),
                    a__fail_out(
                        CliBin("--eval-fast", "(def f (x) (case x (1 2) (1 3) (else 0)))", "--run", "f", "--args", "(1)", "--daemon-dir", Ddir, "--json"),
                        ("\"ok\":false")("Duplicate case key 1"),
                        "Phase18F --eval-fast dup case"
                    ),
                    a__ok(
                        CliBin("--eval-fast", "(def f (x) (parse-lisp x))", "--run", "f", "--args", "(\"(a #(1 2))\")", "--daemon-dir", Ddir, "--json"),
                        ("\"ok\":true")("((a #(1 2)))"),
                        "Phase18F --eval-fast parse-lisp"
                    ),
                    a__fail_out(
                        CliBin("--eval-fast", "(def f (x) (parse-lisp x))", "--run", "f", "--args", "(\")\")", "--daemon-dir", Ddir, "--json"),
                        ("\"ok\":false")("Unexpected"),
                        "Phase18F --eval-fast parse-lisp malformed"
                    )
                ),
                EStop = xat_expect_ok_tokens(
                    [CliBin, "--daemon-stop", "--daemon-dir", Ddir, "--json"],
                    ["\"ok\":true"],
                    "Phase18F daemon-stop"
                ),
                case (not (EBody =:= nil orelse EBody =:= [])) of
                    true -> EBody;
                    false -> EStop
                end
            end
    end.

%% Compiles each negative contract-type fixture both with and without `--check-contracts` at `-O1` and `-O2`.
% !caps: (!io !fs !exec)
xat_check_unique_contract_types_loop(Cli, Comp, Td, Cases) ->
    case (Cases =:= nil orelse Cases =:= []) of
        true -> nil;
        false ->
            C = al_car(Cases),
            Nm = al_nth(0, C),
            Src = al_nth(1, C),
            Tok = al_nth(2, C),
            Lp = xat_put_file(Td, ("n4_ct_" ++ Nm ++ ".aln"), Src),
            Bp = xat_path_join(Td, ("n4_ct_" ++ Nm ++ "_bin")),
            case xat_checks(
                a__fail(
                    Cli("--compiler", Comp, "--file", Lp, "-O1", "--bin", Bp),
                    ("Type error")(Tok),
                    ("Phase18B contract type " ++ Nm ++ " -O1")
                ),
                a__fail(
                    Cli("--compiler", Comp, "--file", Lp, "-O1", "--check-contracts", "--bin", Bp),
                    ("Type error")(Tok),
                    ("Phase18B contract type " ++ Nm ++ " -O1 --check-contracts")
                ),
                a__fail(
                    Cli("--compiler", Comp, "--file", Lp, "-O2", "--check-contracts", "--bin", Bp),
                    ("Type error")(Tok),
                    ("Phase18B contract type " ++ Nm ++ " -O2 --check-contracts")
                )
            ) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xat_check_unique_contract_types_loop(Cli, Comp, Td, al_cdr(Cases))
            end
    end.

%% Verifies `--check-contracts` preserves parameterized `(!vec T)`/`(!map K V)` and gradual `!T` static types.
% !caps: (!io !fs !exec)
xat_check_unique_contract_types(Cfg, Td) ->
    Cli = maps:get("cli", Cfg, nil),
    Comp = maps:get("compiler", Cfg, nil),
    Cases = [
        [
            "bad_map",
            "(def bad-map ((m (!map str i64))) -> (!map str i64) (ensures (= (map-get m \"a\") 10)) (map-put m 123 \"wrong\"))\n(def main () (bad-map (map-put (make-map) \"a\" 10)))\n",
            "expected str, got i64"
        ],
        [
            "bad_vec",
            "(def bad-vec ((v (!vec i64))) -> (!vec i64) (requires (> (vec-len v) 0)) (ensures (> (vec-len v) 0)) (vec-set v 0 \"not-an-int\"))\n(def main () (bad-vec (vec 1 2)))\n",
            "expected i64, got str"
        ],
        [
            "bad_f64_box",
            "(def bad-f64-box ((v (!vec f64))) -> (!vec f64) (requires (> (vec-len v) 0)) (ensures (> (vec-len v) 0)) (vec-set v 0 \"not-a-float\"))\n(def main () (+ (vec-ref (bad-f64-box (vec 1.5 2.5)) 0) 1.0))\n",
            "expected f64, got str"
        ],
        [
            "bad_read",
            "(def needs-str ((s str)) -> i64 (len s))\n(def bad-read ((v (!vec i64))) -> (!vec i64) (requires (> (vec-len v) 0)) (ensures (> (vec-len v) 0)) (let ((_ (needs-str (vec-ref v 0)))) (vec-set v 0 1)))\n(def main () (bad-read (vec 1 2)))\n",
            "expected str, got i64"
        ],
        [
            "bad_poly_ret",
            "(def (first-elem a) ((v (vec a))) -> a (vec-ref v 0))\n(def bad-poly-ret ((v (!vec i64))) -> str (requires (> (vec-len v) 0)) (ensures (> (vec-len v) 0)) (first-elem (vec-set v 0 1)))\n(def main () (bad-poly-ret (vec 1 2)))\n",
            "expected str, got i64"
        ],
        [
            "bad_gradual",
            "(def bad-gradual ((v !i64-vec)) -> !i64-vec (requires (> (i64-vec-len v) 0)) (ensures (> (i64-vec-len v) 0)) (let ((_ (f64-vec-len v))) (i64-vec-set v 0 1)))\n(def main () (bad-gradual (i64-vec-make 1 1)))\n",
            "expected f64-vec, got i64-vec"
        ]
    ],
    xat_check_unique_contract_types_loop(Cli, Comp, Td, Cases).

%% Run each pre-state regression with runtime checks and assert both value and failure precedence.
% !caps: (!io !fs !exec)
xat_check_unique_contract_order(Cfg, Td, Modes) ->
    case (Modes =:= nil orelse Modes =:= []) of
        true -> nil;
        false ->
            Mode = al_car(Modes),
            Flags = al_cdr(Mode),
            Cli = maps:get("cli", Cfg, nil),
            Comp = maps:get("compiler", Cfg, nil),
            SrcDir = maps:get("dir", Cfg, nil),
            Lp = xat_path_join(
                case (SrcDir =:= "src") of
                    true -> ".";
                    false -> xat_dirname(SrcDir)
                end,
                "tests/n4_unique_contract_order.aln"
            ),
            Bp = xat_path_join(Td, ("n4_contract_" ++ al_car(Mode))),
            Label = ("Phase18B unique contract order " ++ al_car(Mode)),
            case xat_expect_ok_tokens(
                ([Cli, "--compiler", Comp, "--file", Lp, "--check-contracts", "--bin", Bp] ++ Flags),
                ["Built"],
                (Label ++ " build")
            ) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    begin
                        OkErr = xat_expect_ok_exact([Bp, "--call", "main"], "(#(err \"empty input\") 7 11 0 11 7 8 5 99 21)", Label),
                        BadErr = xat_expect_fail_tokens([Bp, "--call", "bad"], ["Contract violation: ensures in check-first"], Label),
                        case OkErr of
                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                            _ ->
                                case BadErr of
                                    AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                    _ ->
                                        xat_check_unique_contract_order(Cfg, Td, al_cdr(Modes))
                                end
                        end
                    end
            end
    end.

%% Phase 18: run generics (18A), inline refinements (18B), deep `match` (18C), modules/imports (18D), and frontend/parser fixes (18F).
% !caps: (!io !fs !exec)
xat_run_phase18(Cfg, Td) ->
    T0 = sys_time_ns(),
    Comp = maps:get("compiler", Cfg, nil),
    CliBin = maps:get("cli", Cfg, nil),
    LinkerBin = maps:get("linker", Cfg, nil),
    case xat_check_p17a(CliBin, Comp, Td) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xat_check_p17b(CliBin, Comp, Td) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xat_check_unique_contract_order(Cfg, Td, [["o1", "-O1"], ["o2", "-O2"]]) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case xat_check_unique_contract_types(Cfg, Td) of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case xat_check_p17c(CliBin, Comp, Td) of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            xat_bind_err(
                                                e17d1('_g1'),
                                                xat_p14_check_parity(
                                                    Comp,
                                                    Td,
                                                    "p17d_single",
                                                    xat_p17d_single_src(),
                                                    "p17d-single-run",
                                                    "(10 41 7)",
                                                    true,
                                                    "Phase17D-single-mod"
                                                ),
                                                case xat_check_p17d_multifile(CliBin, Comp, LinkerBin, Td) of
                                                    AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                    _ ->
                                                        case xat_check_p17d_rejects(CliBin, Comp, Td) of
                                                            AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                            _ ->
                                                                case xat_check_frontend_fixes(CliBin, Comp, Td) of
                                                                    AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                    _ ->
                                                                        xat_pass(
                                                                            T0,
                                                                            "Phase 18",
                                                                            ("generics(Option/Result/Box/nested+5 rejects)+refinements(--check-contracts+OOB+--verify)+" ++ "deep-match(:when/nested-O1-jtbl/OR+5 rejects)+module/import(single+multi+util.math+diamond+--lib-dir+--auto-xao+14 rejects)+" ++ "parse-lisp(AOT/JIT/sandbox fuel+mem+AST bounds)+dup-param/let/case/stdlib-redef rejects(AOT/JIT/sandbox/--eval-fast) OK")
                                                                        )
                                                                end
                                                        end
                                                end
                                            )
                                    end
                            end
                    end
            end
    end.

%% Generate a space-separated `i .. n-1` integer sequence for large literal/call fixtures.
xat_p19_nums(I, N, Acc) ->
    case (I >= N) of
        true -> string_join(lists:reverse(Acc), " ");
        false -> xat_p19_nums(al_wrap((I + 1)), N, al_cons(al_str(I), Acc))
    end.

%% Return the Phase 19 parity fixture (quoted/1500-elem `#(...)`, `pvec`, dynamic `f64` matrix vs typed, 1M tail `apply`, `f32-vec` f64 accum, raw i64 struct edges).
xat_p19_src() ->
    string_join(
        [
            "(def p19-id (x) x)",
            "(def p19-q1 () '#(1 2))",
            "(def p19-q2 () (quote #(1 (2 3) \"s\")))",
            "(def p19-q3 () (let ((v '#(1 2))) (list v (vec-ref v 1))))",
            "(def p19-q4 () (list '#(1 2) '(a #(3)) (vecp '#(1))))",
            "(def p19-pv-build (i n pv) (if (fx>= i n) pv (p19-pv-build (fx+ i 1) n (pvec-push pv i))))",
            "(def p19-pv () (let ((pv (p19-pv-build 0 100 (pvec-empty)))) (list (pvecp pv) (pvec-len pv) (pvec-ref pv 99) (pvec-ref (pvec-set pv 5 7) 5))))",
            "(def p19-b2s (x) (if x \"T\" \"F\"))",
            "(def p19-row (a b)",
            "  (list (+ a b) (- a b) (* a b) (/ a b)",
            "        (p19-b2s (< a b)) (p19-b2s (> a b)) (p19-b2s (= a b))",
            "        (if (< a b) 1 0) (if (> a b) 1 0) (if (= a b) 1 0)",
            "        (if (< a b) 0 1) (if (> a b) 0 1) (if (= a b) 0 1) (- a b a)))",
            "(def p19-vals () (list (f64 \"1.5\") (f64 \"-2.25\") (f64 \"0\") (f64 \"nan\") (f64 \"inf\") (f64 \"-inf\") (f64 \"-0.0\") (f64 \"1e300\")))",
            "(def p19-rows1 (x ys acc) (if (null ys) (reverse acc) (p19-rows1 x (cdr ys) (cons (p19-row (p19-id x) (p19-id (car ys))) acc))))",
            "(def p19-rows (xs ys acc) (if (null xs) (reverse acc) (p19-rows (cdr xs) ys (cons (p19-rows1 (car xs) ys nil) acc))))",
            "(def p19-trow (a b)",
            "  (list (f64+ a b) (f64- a b) (f64* a b) (f64/ a b)",
            "        (p19-b2s (f64< a b)) (p19-b2s (f64> a b)) (p19-b2s (f64= a b))",
            "        (if (f64< a b) 1 0) (if (f64> a b) 1 0) (if (f64= a b) 1 0)",
            "        (if (f64< a b) 0 1) (if (f64> a b) 0 1) (if (f64= a b) 0 1) (f64- (f64- a b) a)))",
            "(def p19-trows1 (x ys acc) (if (null ys) (reverse acc) (p19-trows1 x (cdr ys) (cons (p19-trow x (car ys)) acc))))",
            "(def p19-trows (xs ys acc) (if (null xs) (reverse acc) (p19-trows (cdr xs) ys (cons (p19-trows1 (car xs) ys nil) acc))))",
            "(def p19-f64-same () (equal (format-sexp (p19-rows (p19-vals) (p19-vals) nil)) (format-sexp (p19-trows (p19-vals) (p19-vals) nil))))",
            "(def p19-f64-dyn () (let ((a (p19-id (f64 \"1.5\"))) (b (p19-id (f64 \"2.5\")))) (list (+ a a) (- a b) (* a b) (/ b a) (< a b) (> a b) (= a a) (- a b a))))",
            "(def p19-f64-mixed () !try",
            "  (list (xa-try (lambda () (+ (p19-id (f64 \"1.5\")) (p19-id 2))))",
            "        (xa-try (lambda () (+ (p19-id 2) (p19-id (f64 \"1.5\")))))",
            "        (xa-try (lambda () (< (p19-id (f64 \"1.5\")) (p19-id 2))))",
            "        (xa-try (lambda () (/ (p19-id 3) (p19-id (f64 \"1.5\")))))",
            "        (xa-try (lambda () (* (f64 \"1.5\") (p19-id 2))))))",
            "(def p19-f64-unsup () !try (let ((a (f64 \"1.5\")) (b (f64 \"2.5\")) (da (p19-id (f64 \"1.5\"))) (db (p19-id (f64 \"2.5\")))) (list (xa-try (lambda () (<= a b))) (xa-try (lambda () (>= a b))) (xa-try (lambda () (- a))) (xa-try (lambda () (<= da db))) (xa-try (lambda () (>= da db))) (xa-try (lambda () (- da))) (xa-try (lambda () (if (<= da db) 1 2))) (xa-try (lambda () (if (>= da db) 1 2))))))",
            "(def p19-ap1 (n) (if (= n 0) 0 (apply p19-ap1 (list (- n 1)))))",
            "(def p19-ap2 (n acc) (if (= n 0) acc (apply p19-ap2 (- n 1) (list (+ acc 1)))))",
            "(def p19-ap3 (f n) (if (= n 0) 0 (funcall f f (- n 1))))",
            "(def p19-ap4 (n) (if (= n 0) 0 (apply (lambda (m) (p19-ap4 m)) (list (- n 1)))))",
            "(def p19-ap5 (n) (cond ((= n 0) 0) (t (let ((g p19-ap5)) (apply g (list (- n 1)))))))",
            "(def p19-tail () (list (p19-ap1 1000000) (p19-ap2 1000000 0) (p19-ap3 p19-ap3 1000000) (p19-ap4 1000000) (p19-ap5 1000000)))",
            "(def p19-f2 (a b) (list a b))",
            "(def p19-f7 (a b c d e f g) (list a b c d e f g))",
            "(def p19-tl (f xs) (apply f xs))",
            "(def p19-tl2 (f a xs) (apply f a xs))",
            "(def p19-apply-vals ()",
            "  (list (p19-tl p19-f2 (list 1 2)) (p19-tl p19-f7 (list 1 2 3 4 5 6 7)) (p19-tl2 p19-f2 1 (list 2)) (p19-tl + (list 1 2 3)) (p19-tl list (list 1 2 3 4 5 6 7 8 9))",
            "        (p19-tl car (list (list 9))) (p19-tl (lambda (x y) (+ x y)) (list 3 4)) (p19-tl2 + 1 (list 2 3)) (p19-tl p19-f2 (cons 1 (cons 2 nil)))))",
            "(def p19-apply-errs () !try",
            "  (list (xa-try (lambda () (p19-tl p19-f2 (list 1))))",
            "        (xa-try (lambda () (p19-tl p19-f2 (list 1 2 3))))",
            "        (xa-try (lambda () (p19-tl p19-f2 (cons 1 2))))",
            "        (xa-try (lambda () (p19-tl 5 (list 1))))",
            "        (xa-try (lambda () (p19-tl p19-f2 5)))",
            "        (xa-try (lambda () (p19-tl2 p19-f2 1 (cons 2 3))))))",
            "(def p19-mkf (n x acc) (if (= n 0) acc (p19-mkf (- n 1) x (cons x acc))))",
            "(def p19-fv (n x) (f32-vec-from-list (p19-mkf n (f64 x) nil)))",
            "(def p19-f32 ()",
            "  (list (f32-vec-dot (p19-fv 3 \"1e30\") (p19-fv 3 \"1e30\")) (f32-vec-dot (p19-fv 7 \"1e30\") (p19-fv 7 \"1e30\"))",
            "        (f32-vec-dot (p19-fv 8 \"1e30\") (p19-fv 8 \"1e30\")) (f32-vec-dot (p19-fv 40 \"1e30\") (p19-fv 40 \"1e30\"))",
            "        (f32-vec-sum (p19-fv 3 \"1e38\")) (f32-vec-sum (p19-fv 9 \"1e38\")) (f32-vec-sum (p19-fv 40 \"1e38\"))",
            "        (f32-vec-dot (p19-fv 40 \"1e-30\") (p19-fv 40 \"1e-30\"))",
            "        (f32-vec-ref (f32-vec-scale (p19-fv 3 \"3e38\") (f64 \"10.0\")) 0) (f32-vec-ref (f32-vec-scale (p19-fv 40 \"3e38\") (f64 \"10.0\")) 39)",
            "        (f32-vec-ref (f32-vec-add (p19-fv 3 \"3e38\") (p19-fv 3 \"3e38\")) 2) (f32-vec-ref (f32-vec-add (p19-fv 40 \"3e38\") (p19-fv 40 \"3e38\")) 39)))",
            "(def p19-f32-mk (n x acc) (if (= n 0) acc (p19-f32-mk (- n 1) (+ x (f64 \"0.37\")) (cons x acc))))",
            "(def p19-f32-ref-dot (a b i n acc) (if (>= i n) acc (p19-f32-ref-dot a b (+ i 1) n (+ acc (* (f32-vec-ref a i) (f32-vec-ref b i))))))",
            "(def p19-f32-ref-sum (a i n acc) (if (>= i n) acc (p19-f32-ref-sum a (+ i 1) n (+ acc (f32-vec-ref a i)))))",
            "(def p19-f32-relok (x y) (if (equal x y) t (< (/ (if (< x y) (- y x) (- x y)) (f64 \"1e-9\")) (if (< x y) y x))))",
            "(def p19-f32-chk (n)",
            "  (let ((a (f32-vec-from-list (p19-f32-mk n (f64 \"1.1\") nil))))",
            "    (and (p19-f32-relok (f32-vec-dot a a) (p19-f32-ref-dot a a 0 n (f64 \"0.0\"))) (p19-f32-relok (f32-vec-sum a) (p19-f32-ref-sum a 0 n (f64 \"0.0\"))))))",
            "(def p19-f32-sweep (n bad) (if (> n 300) bad (p19-f32-sweep (+ n 1) (if (p19-f32-chk n) bad (cons n bad)))))",
            "(def p19-f32-all-lengths () (p19-f32-sweep 0 nil))",
            "(struct p19pi (x i64) (y i64))",
            "(struct p19pm (x i64) (s str))",
            "(def p19-big () 4611686018427387904)",
            "(def p19-p63 () (* 4611686018427387904 2))",
            "(def p19-mn () (- 0 (p19-p63)))",
            "(def p19-mx () (- (p19-p63) 1))",
            "(def p19-raw () !try",
            "  (list (xa-try (lambda () (make-p19pi (p19-id (p19-big)) 1)))",
            "        (xa-try (lambda () (p19pi-with-x (make-p19pi 1 2) (p19-id (p19-big)))))",
            "        (xa-try (lambda () (make-p19pi (p19-id \"a\") 1)))",
            "        (xa-try (lambda () (p19pi-with-x (make-p19pi 1 2) (p19-id \"a\"))))",
            "        (xa-try (lambda () (make-p19pi (p19-id (* (p19-p63) (p19-p63))) 1)))",
            "        (xa-try (lambda () (p19pi-with-x (make-p19pi 1 2) (p19-id (* (p19-p63) (p19-p63))))))",
            "        (xa-try (lambda () (make-p19pm (p19-id (p19-big)) \"s\")))",
            "        (xa-try (lambda () (p19pm-with-x (make-p19pm 1 \"s\") (p19-id (p19-big)))))",
            "        (xa-try (lambda () (make-p19pm (p19-id \"z\") \"s\")))",
            "        (xa-try (lambda () (make-p19pi (p19-id nil) 1)))",
            "        (xa-try (lambda () (p19pi-with-y (make-p19pi 1 2) (p19-id nil))))))",
            "(def p19-raw-edges () !try",
            "  (list (xa-try (lambda () (make-p19pi (p19-id (p19-mx)) 1)))",
            "        (xa-try (lambda () (make-p19pi (p19-id (p19-p63)) 1)))",
            "        (xa-try (lambda () (make-p19pi (p19-id (p19-mn)) 1)))",
            "        (xa-try (lambda () (make-p19pi (p19-id (- (p19-mn) 1)) 1)))",
            "        (xa-try (lambda () (p19pi-with-y (make-p19pi 1 1) (p19-id (p19-mx)))))",
            "        (xa-try (lambda () (p19pi-with-y (make-p19pi 1 1) (p19-id (p19-p63)))))",
            "        (xa-try (lambda () (p19pi-with-y (make-p19pi 1 1) (p19-id (p19-mn)))))",
            "        (xa-try (lambda () (p19pi-with-y (make-p19pi 1 1) (p19-id (- (p19-mn) 1)))))))",
            ("(def p19-q5 () (vec-len '#(" ++ xat_p19_nums(0, 1500, nil) ++ ")))"),
            ("(def p19-q6 () (vec-len #(" ++ xat_p19_nums(0, 1500, nil) ++ ")))")
        ],
        "\n"
    ).

%% Return the Phase 19 sandbox fixture checking vector literals, `pvec`, dynamic `f64`, tail `apply`, and 9 malformed special forms in `xa-jit-sandbox`.
xat_p19_sb_src() ->
    string_join(
        [
            "(def p19-sb-call (forms fnn args) !jit (xa-jit-sandbox forms fnn args \"none\" 4194304 10000000))",
            "(def p19-sb () !jit",
            "  (list",
            "    (p19-sb-call '((def f () '#(1 2))) \"f\" nil)",
            "    (p19-sb-call '((def f () (pvec-len (pvec-push (pvec-push (pvec-empty) 1) 2)))) \"f\" nil)",
            "    (p19-sb-call '((def id (x) x) (def f () (let ((a (id (f64 \"1.5\")))) (list (+ a a) (< a a) (- a a a))))) \"f\" nil)",
            "    (p19-sb-call '((def lp (n) (if (= n 0) 7 (apply lp (list (- n 1))))) (def f () (lp 20000))) \"f\" nil)",
            "    (p19-sb-call '((def f () (if))) \"f\" nil)",
            "    (p19-sb-call '((def f () (let))) \"f\" nil)",
            "    (p19-sb-call '((def f () (quote 1 2))) \"f\" nil)",
            "    (p19-sb-call '((def f () (setq 1 2))) \"f\" nil)",
            "    (p19-sb-call '((def f (x) (case x (1 2) (else 3) (else 4)))) \"f\" (list 1))",
            "    (p19-sb-call '((def f () (lambda (x)))) \"f\" nil)",
            "    (p19-sb-call '((def f () (let ((x 1 2)) x))) \"f\" nil)",
            "    (p19-sb-call '((def f () (cond (1 2) 3))) \"f\" nil)",
            "    (p19-sb-call '((def f () (while))) \"f\" nil)))"
        ],
        "\n"
    ).

%% Return the 18 `(entry-fn expected-output)` pairs for Phase 19 cross-tier verification.
xat_p19_calls() ->
    [
        ["p19-q1", "#(1 2)"],
        ["p19-q2", "#(1 (2 3) \"s\")"],
        ["p19-q3", "(#(1 2) 2)"],
        ["p19-q4", "(#(1 2) (a #(3)) t)"],
        ["p19-q5", "1500"],
        ["p19-q6", "1500"],
        ["p19-pv", "(t 100 99 7)"],
        ["p19-f64-same", "t"],
        ["p19-f64-dyn", "(3.0 -1.0 3.75 1.6666666666666667 t nil t -2.5)"],
        [
            "p19-f64-mixed",
            "(#(err \"Expected integer\\n\") #(err \"Expected integer\\n\") #(err \"Expected integer\\n\") #(err \"Expected integer\\n\") #(err \"Expected integer\\n\"))"
        ],
        [
            "p19-f64-unsup",
            "(#(err \"Expected integer\\n\") #(err \"Expected integer\\n\") #(err \"Expected integer\\n\") #(err \"Expected integer\\n\") #(err \"Expected integer\\n\") #(err \"Expected integer\\n\") #(err \"Expected integer\\n\") #(err \"Expected integer\\n\"))"
        ],
        ["p19-tail", "(0 1000000 0 0 0)"],
        ["p19-apply-vals", "((1 2) (1 2 3 4 5 6 7) (1 2) 6 (1 2 3 4 5 6 7 8 9) 9 7 6 (1 2))"],
        [
            "p19-apply-errs",
            "(#(err \"Arity mismatch: p19-f2 expects 2 arguments, got 1\\n\") #(err \"Arity mismatch: p19-f2 expects 2 arguments, got 3\\n\") #(err \"apply expects a proper list as its last argument, got integer\\n\") #(err \"Not callable\\n\") #(err \"apply expects a proper list as its last argument, got integer\\n\") #(err \"apply expects a proper list as its last argument, got integer\\n\"))"
        ],
        [
            "p19-f32",
            "(3.000000090284798e+60 7.000000210664529e+60 8.000000240759461e+60 4.0000001203797307e+61 2.9999999040857077e+38 8.999999712257123e+38 3.999999872114277e+39 4.000000025368615e-59 inf inf inf inf)"
        ],
        ["p19-f32-all-lengths", "nil"],
        [
            "p19-raw",
            "(#(ok #(__struct_p19pi 4611686018427387904 1)) #(ok #(__struct_p19pi 4611686018427387904 2)) #(err \"Type error: expected i64, got string\\n\") #(err \"Type error: expected i64, got string\\n\") #(err \"i64 overflow: value is outside the 64-bit raw i64 range (-9223372036854775808 to 9223372036854775807)\\n\") #(err \"i64 overflow: value is outside the 64-bit raw i64 range (-9223372036854775808 to 9223372036854775807)\\n\") #(err \"i64 overflow: value is outside the 61-bit i64 range (-1152921504606846976 to 1152921504606846975)\\n\") #(err \"i64 overflow: value is outside the 61-bit i64 range (-1152921504606846976 to 1152921504606846975)\\n\") #(err \"Type error: expected i64, got string\\n\") #(err \"Type error: expected i64, got nil\\n\") #(err \"Type error: expected i64, got nil\\n\"))"
        ],
        [
            "p19-raw-edges",
            "(#(ok #(__struct_p19pi 9223372036854775807 1)) #(err \"i64 overflow: value is outside the 64-bit raw i64 range (-9223372036854775808 to 9223372036854775807)\\n\") #(ok #(__struct_p19pi -9223372036854775808 1)) #(err \"i64 overflow: value is outside the 64-bit raw i64 range (-9223372036854775808 to 9223372036854775807)\\n\") #(ok #(__struct_p19pi 1 9223372036854775807)) #(err \"i64 overflow: value is outside the 64-bit raw i64 range (-9223372036854775808 to 9223372036854775807)\\n\") #(ok #(__struct_p19pi 1 -9223372036854775808)) #(err \"i64 overflow: value is outside the 64-bit raw i64 range (-9223372036854775808 to 9223372036854775807)\\n\"))"
        ]
    ].

%% Return the expected output vector for `p19-sb`.
xat_p19_exp_sb() ->
    "(#(ok #(1 2)) #(ok 2) #(ok (3.0 nil -1.5)) #(ok 7) #(err \"Malformed if\") #(err \"Malformed let\") #(err \"quote expects 1 arg\") #(err \"setq target must be symbol: 1\") #(err \"Duplicate else clause in case\") #(err \"lambda requires params and body\") #(err \"Invalid let binding: (x 1 2)\") #(err \"Malformed cond clauses\") #(err \"Malformed while\"))".

%% Every call runs -O1, -O2, -O1 under a 64 KiB GC, and --jit-aln, and must print exactly the expected text.
% !caps: !exec
xat_p19_run_calls(Comp, Bp1, Bp2, Lp, Calls) ->
    case (Calls =:= nil orelse Calls =:= []) of
        true -> nil;
        false ->
            C = al_car(Calls),
            Fn = al_car(C),
            Exp = al_car(al_cdr(C)),
            case xat_first_err(
                [
                    xat_call_ok(Bp1, Fn, Exp, ("P19 -O1 " ++ Fn)),
                    xat_call_ok(Bp2, Fn, Exp, ("P19 -O2 " ++ Fn)),
                    xat_cmd_call_ok(Bp1, "--gc-size", "65536", Fn, Exp, ("P19 GC64K " ++ Fn)),
                    xat_cmd_call_ok(Comp, "--jit-aln", Lp, Fn, Exp, ("P19 JIT " ++ Fn))
                ]
            ) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xat_p19_run_calls(Comp, Bp1, Bp2, Lp, al_cdr(Calls))
            end
    end.

%% Names of every builtin in the compiler's builtin tables (xa-builtin-info*), plus the public stdlib functions that
%% ship embedded in every program (pvec-*), as a program that references each one as a value (and calls pmap directly,
%% since pure-by-default forbids first-class pmap). AOT, --jit-aln and the Tier-1 sandbox (every capability granted)
%% must all accept it: a builtin that is missing from one of them fails this test.
%% Scan `xa_comp_mac.aln` for every non-internal builtin name in `xa-builtin-info*`.
xat_p19_collect_names(Txt, Pos, Lim, Acc) ->
    P = string_find(Txt, "(equal name \"", Pos),
    case ((P < 0) orelse (P >= Lim)) of
        true -> lists:reverse(Acc);
        false ->
            S = al_wrap((P + 13)),
            Q = string_find(Txt, "\"", S),
            Nm = al_sub(Txt, S, Q),
            xat_p19_collect_names(
                Txt,
                al_wrap((Q + 1)),
                Lim,
                case ((al_len(Nm) >= 2) andalso (al_sub(Nm, 0, 2) =:= "__")) of
                    true -> Acc;
                    false -> al_cons(Nm, Acc)
                end
            )
    end.

%% Scan `xa_stdlib_embed.aln` for every public embedded stdlib function name (e.g., `pvec-*`).
xat_p19_collect_std(Txt, Pos, Acc) ->
    P = string_find(Txt, "`defun ", Pos),
    case (P < 0) of
        true -> lists:reverse(Acc);
        false ->
            S = al_wrap((P + 7)),
            Q = string_find(Txt, " ", S),
            Nm = al_sub(Txt, S, Q),
            xat_p19_collect_std(
                Txt,
                Q,
                case ((string_find(Nm, "\"", 0) >= 0) orelse
                    ((al_len(Nm) >= 3) andalso (al_sub(Nm, 0, 3) =:= "xa-"))) of
                    true -> Acc;
                    false -> al_cons(Nm, Acc)
                end
            )
    end.

%% Generate a program referencing every discovered builtin and embedded stdlib function to check availability.
xat_p19_builtin_defs(Names, Caps, I, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Nm = al_car(Names),
            Form = case (Nm =:= "pmap") of
                true -> ("(def pb" ++ al_str(I) ++ " () " ++ Caps ++ " (if (fx= (len \"a\") 0) (pmap (lambda (x) x) nil) 1))");
                false -> case (Nm =:= "pmap-vec") of
                    true -> ("(def pb" ++ al_str(I) ++ " () " ++ Caps ++ " (if (fx= (len \"a\") 0) (pmap-vec (lambda (x) x) (vec)) 1))");
                    false -> case (Nm =:= "pfold") of
                        true -> ("(def pb" ++ al_str(I) ++ " () " ++ Caps ++ " (if (fx= (len \"a\") 0) (pfold (lambda (x) x) (lambda (a b) a) 0 nil) 1))");
                        false -> ("(def pb" ++ al_str(I) ++ " () " ++ Caps ++ " (let ((f " ++ Nm ++ ")) 1))")
                    end
                end
            end,
            xat_p19_builtin_defs(al_cdr(Names), Caps, al_wrap((I + 1)), al_cons(Form, Acc))
    end.

%% Group probe call strings `xs` into balanced `(+ ...)` chunks of up to 32 items so `pb-all` stays within the sandbox quadratic `+` budget.
% -spec xat_p19_chunk_sum(any(), any(), integer(), any()) -> any().
xat_p19_chunk_sum(Xs, Cur, Cnt, Groups) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Gs = case (Cur =:= nil orelse Cur =:= []) of
            true -> Groups;
            false -> al_cons(("(+ " ++ string_join(lists:reverse(Cur), " ") ++ ")"), Groups)
        end,
        case ((is_list(Gs) andalso Gs =/= []) andalso al_null(al_cdr(Gs))) of
            true -> al_car(Gs);
            false -> ("(+ " ++ string_join(lists:reverse(Gs), " ") ++ ")")
        end;
        false -> case (Cnt >= 32) of
            true -> xat_p19_chunk_sum(
                Xs,
                nil,
                0,
                al_cons(("(+ " ++ string_join(lists:reverse(Cur), " ") ++ ")"), Groups)
            );
            false -> xat_p19_chunk_sum(al_cdr(Xs), al_cons(al_car(Xs), Cur), al_wrap((Cnt + 1)), Groups)
        end
    end.

%% Generate `pb-all` summing all generated builtin-reference probes so every entry is compiled and reachable.
xat_p19_builtin_sum(N, Caps, I, Acc) ->
    case (I >= N) of
        true -> ("(def pb-all () " ++ Caps ++ " " ++ xat_p19_chunk_sum(lists:reverse(Acc), nil, 0, nil) ++ ")");
        false -> xat_p19_builtin_sum(N, Caps, al_wrap((I + 1)), al_cons(("(pb" ++ al_str(I) ++ ")"), Acc))
    end.

%% Filter out `xa-jit-*` names for the Tier-1 sandbox parity check (since sandboxes can never hold `!jit`).
xat_p19_drop_jit(Names, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xat_p19_drop_jit(
                al_cdr(Names),
                case ((al_len(al_car(Names)) >= 6) andalso (al_sub(al_car(Names), 0, 6) =:= "xa-jit")) of
                    true -> Acc;
                    false -> al_cons(al_car(Names), Acc)
                end
            )
    end.

%% Drop `!ffi` foreign-memory and raw-pointer FD builtins (every `ffi-*` except pure `ffi-null-ptr`/`ffi-ptr-null?`,
%% plus `sys-fd-*-ptr`): the Tier-1 sandbox never grants `!ffi`, so Phase 19 checks non-`!ffi` builtins there.
xat_p19_drop_ffi(Names, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Nm = al_car(Names),
            xat_p19_drop_ffi(
                al_cdr(Names),
                case (((al_len(Nm) >= 4) andalso
                        (al_sub(Nm, 0, 4) =:= "ffi-") andalso
                        (not (Nm =:= "ffi-null-ptr")) andalso
                        (not (Nm =:= "ffi-ptr-null?"))) orelse
                    (Nm =:= "sys-fd-read-ptr") orelse
                    (Nm =:= "sys-fd-read-exact-ptr") orelse
                    (Nm =:= "sys-fd-write-ptr")) of
                    true -> Acc;
                    false -> al_cons(Nm, Acc)
                end
            )
    end.

%% Verify every compiler builtin and embedded stdlib function is resolvable in AOT, `--jit-aln`, and the Tier-1 sandbox.
% !caps: (!fs !exec)
xat_p19_builtin_parity(Cfg, CliBin, Comp, Td) ->
    Dir = maps:get("dir", Cfg, nil),
    Anal = read_file(xat_path_join(Dir, "xa_comp_mac.aln")),
    Emb = read_file(xat_path_join(Dir, "xa_stdlib_embed.aln")),
    A = string_find(Anal, "(def xa-builtin-info-a", 0),
    Z = string_find(Anal, "(def xa-builtin-arity-range", 0),
    Names = xat_p19_drop_ffi((xat_p19_collect_names(Anal, A, Z, nil) ++ xat_p19_collect_std(Emb, 0, nil)), nil),
    N = al_len(Names),
    Sbnames = xat_p19_drop_jit(Names, nil),
    Nsb = al_len(Sbnames),
    CapsAll = "(!io !fs !net !exec !actors !jit !try !dyn)",
    CapsSb = "(!io !fs !net !exec !actors !try !dyn)",
    Lp = xat_path_join(Td, "p19_builtins.aln"),
    Lps = xat_path_join(Td, "p19_builtins_sb.aln"),
    Bp = xat_path_join(Td, "p19_builtins_elf"),
    Src = string_join(
        (xat_p19_builtin_defs(Names, CapsAll, 0, nil) ++ [xat_p19_builtin_sum(N, CapsAll, 0, nil)]),
        "\n"
    ),
    Srcs = string_join(
        (xat_p19_builtin_defs(Sbnames, CapsSb, 0, nil) ++ [xat_p19_builtin_sum(Nsb, CapsSb, 0, nil)]),
        "\n"
    ),
    case ((A < 0) orelse (Z < A) orelse (N < 150)) of
        true -> ("Phase19 builtin-name scan failed (found " ++ al_str(N) ++ " names)");
        false ->
            write_file(Lp, Src),
            write_file(Lps, Srcs),
            case xat_compile_elf(Comp, "xa-compile-air-m4b-elf-packed", Lp, Bp, "Phase19 builtin parity") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xat_first_err(
                        [
                            xat_call_ok(Bp, "pb-all", al_str(N), "Phase19 builtin parity AOT"),
                            xat_cmd_call_ok(Comp, "--jit-aln", Lp, "pb-all", al_str(N), "Phase19 builtin parity --jit-aln"),
                            xat_expect_ok_exact(
                                [
                                    CliBin,
                                    "--compiler",
                                    Comp,
                                    "--jit-aln",
                                    Lps,
                                    "--sandbox",
                                    "--caps",
                                    "io,fs-ro,fs-rw,net,exec,actors,try",
                                    "--run",
                                    "pb-all",
                                    "--max-steps",
                                    "100000000"
                                ],
                                al_str(Nsb),
                                "Phase19 builtin parity sandbox"
                            )
                        ]
                    )
            end
    end.

%% Return 29 malformed special-form cases (`if`, `let`, `quote`, `setq`, `lambda`, `while`, `case`, `cond`, `bind`, `defvar`, `match`, dotted args, `return-val`).
xat_p19_reject_cases() ->
    [
        ["p19r_if0", "(def f () (if))\n", nil, ["Malformed if"], "Phase19-rej-if0"],
        ["p19r_if1", "(def f () (if 1))\n", ["-O2"], ["Malformed if"], "Phase19-rej-if1"],
        ["p19r_if4", "(def f () (if 1 2 3 4))\n", nil, ["Malformed if"], "Phase19-rej-if4"],
        ["p19r_let0", "(def f () (let))\n", nil, ["Malformed let"], "Phase19-rej-let0"],
        ["p19r_letnb", "(def f () (let ((x 1))))\n", nil, ["Malformed let"], "Phase19-rej-let-nobody"],
        [
            "p19r_letb",
            "(def f () (let ((x 1 2)) x))\n",
            nil,
            ["Invalid let binding: (x 1 2)"],
            "Phase19-rej-let-binding"
        ],
        [
            "p19r_letsb",
            "(def f () (let* ((1 2)) 3))\n",
            nil,
            ["Invalid let* binding: (1 2)"],
            "Phase19-rej-let*-binding"
        ],
        ["p19r_quote0", "(def f () (quote))\n", nil, ["quote expects 1 arg"], "Phase19-rej-quote0"],
        ["p19r_quote2", "(def f () (quote 1 2))\n", ["-O2"], ["quote expects 1 arg"], "Phase19-rej-quote2"],
        ["p19r_setq0", "(def f () (setq))\n", nil, ["Malformed setq"], "Phase19-rej-setq0"],
        [
            "p19r_setq12",
            "(def f () (setq 1 2))\n",
            nil,
            ["setq target must be symbol: 1"],
            "Phase19-rej-setq-target"
        ],
        ["p19r_setq3", "(def f () (setq x 1 2))\n", nil, ["Malformed setq"], "Phase19-rej-setq3"],
        [
            "p19r_lam",
            "(def f () (lambda (x)))\n",
            nil,
            ["lambda requires params and body"],
            "Phase19-rej-lambda-nobody"
        ],
        [
            "p19r_lamp",
            "(def f () (lambda x 1))\n",
            nil,
            ["Malformed argument list"],
            "Phase19-rej-lambda-params"
        ],
        ["p19r_while", "(def f () (while))\n", nil, ["Malformed while"], "Phase19-rej-while"],
        ["p19r_case0", "(def f () (case))\n", nil, ["case requires a key expression"], "Phase19-rej-case0"],
        [
            "p19r_casee2",
            "(def f (x) (case x (1 2) (else 3) (else 4)))\n",
            nil,
            ["Duplicate else clause in case"],
            "Phase19-rej-case-else-else"
        ],
        [
            "p19r_caset",
            "(def f (x) (case x (t 3) (else 4)))\n",
            ["-O2"],
            ["Duplicate else clause in case"],
            "Phase19-rej-case-t-else"
        ],
        [
            "p19r_casecl",
            "(def f (x) (case x (1 2) 3))\n",
            nil,
            ["Malformed case clauses"],
            "Phase19-rej-case-clause"
        ],
        ["p19r_cond0", "(def f () (cond ()))\n", nil, ["Empty cond clause"], "Phase19-rej-cond-empty"],
        [
            "p19r_condc",
            "(def f () (cond (1 2) 3))\n",
            nil,
            ["Malformed cond clauses"],
            "Phase19-rej-cond-clause"
        ],
        [
            "p19r_bind",
            "(def f () (bind (a b) (values 1 2)))\n",
            nil,
            ["mv-let requires vars, producer, and body"],
            "Phase19-rej-bind-nobody"
        ],
        [
            "p19r_defvar",
            "(defvar x)\n(def f () 1)\n",
            nil,
            ["defvar requires name and value"],
            "Phase19-rej-defvar"
        ],
        [
            "p19r_match",
            "(def f () (match))\n",
            nil,
            ["match requires a scrutinee expression"],
            "Phase19-rej-match"
        ],
        [
            "p19r_matchc",
            "(def f () (match 1 3))\n",
            nil,
            ["Malformed match clauses"],
            "Phase19-rej-match-clause"
        ],
        [
            "p19r_dot",
            "(def f () (if 1 2 . 3))\n",
            nil,
            ["Malformed if: improper argument list"],
            "Phase19-rej-improper-args"
        ],
        [
            "p19r_vecdot",
            "(def f () (__xa_vec_lit 1 . 2))\n",
            nil,
            ["Malformed vector literal"],
            "Phase19-rej-veclit-improper"
        ],
        [
            "p19r_qvecdot",
            "(def f () '(__xa_vec_lit . 1))\n",
            nil,
            ["Malformed vector literal"],
            "Phase19-rej-qveclit-improper"
        ],
        [
            "p19r_retv",
            "(def f () (return-val 1 2))\n",
            nil,
            ["return-val expects at most 1 arg"],
            "Phase19-rej-return-val"
        ]
    ].

%% Return one of 3 malformed special-form fixtures for `--jit-aln` rejection checks.
xat_p19_jit_reject_src(N) ->
    case (N =:= 1) of
        true -> "(def p19-bad-if () (if))\n";
        false -> case (N =:= 2) of
            true -> "(def p19-bad-quote () (quote 1 2))\n";
            false -> "(def p19-bad-setq () (setq 1 2))\n"
        end
    end.

%% Verify `--eval-fast` supports quoted/unquoted vectors, `pvec`, dynamic `f64`, and rejects malformed forms.
% !caps: (!fs !exec)
xat_p19_evalfast(CliBin, Comp, Td) ->
    Ddir = xat_path_join(Td, "p19_daemon"),
    _Mk = sys_mkdir(Ddir),
    case xat_expect_ok_tokens(
        [CliBin, "--compiler", Comp, "--daemon-start", "--daemon-dir", Ddir, "--json"],
        ["\"ok\":true"],
        "Phase19 daemon-start"
    ) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            begin
                EBody = xat_checks(
                    a__ok(
                        CliBin("--eval-fast", "(def f () (quote #(1 (2 3))))", "--run", "f", "--daemon-dir", Ddir, "--json"),
                        ("\"ok\":true")("#(1 (2 3))"),
                        "Phase19 --eval-fast quoted vector literal"
                    ),
                    a__ok(
                        CliBin("--eval-fast", "(def f () (list #(1 2) (vec-len #(1 2 3))))", "--run", "f", "--daemon-dir", Ddir, "--json"),
                        ("\"ok\":true")("(#(1 2) 3)"),
                        "Phase19 --eval-fast unquoted vector literal"
                    ),
                    a__ok(
                        CliBin("--eval-fast", "(def f () (pvec-len (pvec-push (pvec-empty) 1)))", "--run", "f", "--daemon-dir", Ddir, "--json"),
                        ("\"ok\":true")("\"result\":\"1\""),
                        "Phase19 --eval-fast pvec"
                    ),
                    a__ok(
                        CliBin("--eval-fast", "(def id (x) x) (def f () (let ((a (id (f64 \"1.5\")))) (+ a a)))", "--run", "f", "--daemon-dir", Ddir, "--json"),
                        ("\"ok\":true")("\"result\":\"3.0\""),
                        "Phase19 --eval-fast dynamic f64"
                    ),
                    a__fail_out(
                        CliBin("--eval-fast", "(def f () (if))", "--run", "f", "--daemon-dir", Ddir, "--json"),
                        ("\"ok\":false")("Malformed if"),
                        "Phase19 --eval-fast malformed if"
                    ),
                    a__fail_out(
                        CliBin("--eval-fast", "(def f (x) (case x (1 2) (else 3) (else 4)))", "--run", "f", "--args", "(1)", "--daemon-dir", Ddir, "--json"),
                        ("\"ok\":false")("Duplicate else clause in case"),
                        "Phase19 --eval-fast duplicate else"
                    )
                ),
                EStop = xat_expect_ok_tokens(
                    [CliBin, "--daemon-stop", "--daemon-dir", Ddir, "--json"],
                    ["\"ok\":true"],
                    "Phase19 daemon-stop"
                ),
                case (not (EBody =:= nil orelse EBody =:= [])) of
                    true -> EBody;
                    false -> EStop
                end
            end
    end.

%% Phase 19: run runtime/compiler parity checks across AOT -O1/-O2/GC64K, `--jit-aln`, sandbox, builtin tables, 29 malformed forms, and `--eval-fast`.
% !caps: (!io !fs !exec)
xat_run_phase19(Cfg, Td) ->
    T0 = sys_time_ns(),
    Comp = maps:get("compiler", Cfg, nil),
    CliBin = maps:get("cli", Cfg, nil),
    Lp = xat_put_file(Td, "p19_a.aln", xat_p19_src()),
    Sbp = xat_put_file(Td, "p19_b.aln", xat_p19_sb_src()),
    Bp1 = xat_path_join(Td, "p19_a_o1"),
    Bp2 = xat_path_join(Td, "p19_a_o2"),
    Jp1 = xat_put_file(Td, "p19_jitrej1.aln", xat_p19_jit_reject_src(1)),
    Jp2 = xat_put_file(Td, "p19_jitrej2.aln", xat_p19_jit_reject_src(2)),
    Jp3 = xat_put_file(Td, "p19_jitrej3.aln", xat_p19_jit_reject_src(3)),
    case xat_first_err(
        [
            xat_compile_elf(Comp, "xa-compile-air-m4b-elf-packed", Lp, Bp1, "Phase19 -O1"),
            xat_compile_elf(Comp, "xa-compile-air-m4b-elf-o2", Lp, Bp2, "Phase19 -O2")
        ]
    ) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xat_checks(
                xat_p19_run_calls(Comp, Bp1, Bp2, Lp, xat_p19_calls()),
                xat_cmd_call_ok(
                    Comp,
                    "--jit-aln",
                    Sbp,
                    "p19-sb",
                    xat_p19_exp_sb(),
                    "Phase19 sandbox (vector literal/pvec/f64/tail apply/malformed forms)"
                ),
                a__exact(
                    Comp("--gc-size", "65536", "--jit-aln", Sbp, "--call", "p19-sb"),
                    xat_p19_exp_sb(),
                    "Phase19 sandbox GC64K"
                ),
                xat_p19_builtin_parity(Cfg, CliBin, Comp, Td),
                a__fail(Comp("--jit-aln", Jp1, "--call", "p19-bad-if"), ("Malformed if")(), "Phase19 JIT rej if"),
                a__fail(
                    Comp("--jit-aln", Jp2, "--call", "p19-bad-quote"),
                    ("quote expects 1 arg")(),
                    "Phase19 JIT rej quote"
                ),
                a__fail(
                    Comp("--jit-aln", Jp3, "--call", "p19-bad-setq"),
                    ("setq target must be symbol: 1")(),
                    "Phase19 JIT rej setq"
                ),
                xat_check_cli_rejects_loop(CliBin, Comp, Td, xat_p19_reject_cases()),
                xat_p19_evalfast(CliBin, Comp, Td)
            ) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    xat_pass(
                        T0,
                        "Phase 19",
                        ("quoted/unquoted/1500-element vector literals(AOT/JIT/sandbox/--eval-fast)+pvec in JIT/sandbox+" ++ "builtin-table availability parity(AOT/JIT/sandbox)+dynamic f64 arithmetic == typed(NaN/inf/-0)+" ++ "tail-position apply(1M iterations)+f32-vec f64 accumulation(len 0..300)+raw-i64 struct errors+" ++ "malformed special forms(AOT/JIT/sandbox/--eval-fast) OK")
                    )
            end
    end.

%% Generate space-separated `a1 a2 ...` parameter names for the 200-arg TLS error-buffer test.
xat_p20_params(I, N, Acc) ->
    case (I >= N) of
        true -> string_join(lists:reverse(Acc), " ");
        false -> xat_p20_params(al_wrap((I + 1)), N, al_cons(("a" ++ al_str(I)), Acc))
    end.

%% Return the Phase 20 adversarial-review fixture (chained boxed-f64 comparisons, NaN, `xa-try` stack overflow, `/proc` UUID read, 4-actor error race, 200-arg TLS).
xat_p20_src() ->
    string_join(
        [
            ("(def p20-big200 ((a0 i64) " ++ xat_p20_params(1, 200, nil) ++ ") -> i64 a0)"),
            ("(def p20-tls200-one () !try (xa-try (lambda () (p20-big200 (p20-id \"bad\") " ++ xat_p19_nums(1, 200, nil) ++ "))))"),
            "(def p20-tls200-loop (n ok) !try (if (= n 0) ok (let ((r (p20-tls200-one))) (p20-tls200-loop (- n 1) (if (and (equal (vec-ref r 0) 'err) (equal (vec-ref r 1) \"Type error: expected i64, got string\\n\")) (+ ok 1) ok)))))",
            "(def p20-tls200 () !try (p20-tls200-loop 2000 0))",
            "(def p20-id (x) x)",
            "(def p20-v5 (a b) (if (< a b) 1 (if (> a b) 2 (if (= a b) 3 4))))",
            "(def p20-v3 (a b) (if (= a b) 'eq (if (< a b) 'lt (if (> a b) 'gt 'x))))",
            "(def p20-v2 (a b) (if (> a b) 'gt 'no))",
            "(def p20-v4 (a b) (let ((c a) (d b)) (if (< c d) 1 (if (> c d) 2 (if (= c d) 3 4)))))",
            "(def p20-v6 (a b) (let ((s (+ a b)) (d (- a b))) (if (< s a) 'lt (if (> s b) (if (= d a) 'eq 'gt) 'x))))",
            "(def p20-v7 (a b) (let ((c (p20-id a)) (d (p20-id b)) (e (* a b))) (if (> c d) (if (< e c) 'lt (if (> e c) (if (= e d) 'eq 'gt2) 'x)) 'no)))",
            "(def p20-chain ()",
            "  (let ((x (f64 3)) (y (f64 2)))",
            "    (list (p20-v5 (p20-id x) (p20-id y)) (p20-v3 (p20-id x) (p20-id y)) (p20-v2 (p20-id x) (p20-id y)) (p20-v4 (p20-id x) (p20-id y))",
            "          (p20-v5 (p20-id y) (p20-id y)) (p20-v5 (p20-id y) (p20-id x)) (p20-v3 (p20-id y) (p20-id y)) (p20-v3 (p20-id y) (p20-id x))",
            "          (p20-v6 (p20-id x) (p20-id y)) (p20-v7 (p20-id x) (p20-id y)))))",
            "(def p20-nan () (let ((n (f64 \"nan\")) (x (f64 1))) (list (p20-v5 (p20-id n) (p20-id x)) (p20-v3 (p20-id x) (p20-id n)))))",
            "(def p20-so (n) (+ 1 (p20-so (+ n 1))))",
            "(def p20-so-try () !try (xa-try (lambda () (p20-so 0))))",
            "(def p20-so-sb () !jit (xa-jit-sandbox '((def e (n) (+ 1 (e (+ n 1))))) \"e\" (list 0) \"none\" 10000000 100000000))",
            "(def p20-uuid-len () !fs-ro (string-length (read-file \"/proc/sys/kernel/random/uuid\")))",
            "(def p20-ar1 (a) a)",
            "(def p20-ar2 (a b) a)",
            "(def p20-case (kind)",
            "  (if (= kind 0) (vec-ref (p20-id 5) 6)",
            "    (if (= kind 1) (vec-ref (p20-id \"str\") 6)",
            "      (if (= kind 2) (funcall (p20-id p20-ar1) 1 2 3) (funcall (p20-id p20-ar2) 1)))))",
            "(def p20-try (kind) !try (xa-try (lambda () (p20-case kind))))",
            "(def p20-has (m s) (>= (string-find m s 0) 0))",
            "(def p20-ok (kind r)",
            "  (if (not (equal (vec-ref r 0) 'err)) nil",
            "    (let ((m (vec-ref r 1)))",
            "      (if (= kind 0) (equal m \"vec-ref expects vec, got integer\\n\")",
            "        (if (= kind 1) (equal m \"vec-ref expects vec, got string\\n\")",
            "          (if (= kind 2) (and (p20-has m \"Arity mismatch: \") (p20-has m \"expects 1 argument, got 3\\n\"))",
            "            (and (p20-has m \"Arity mismatch: \") (p20-has m \"expects 2 arguments, got 1\\n\"))))))))",
            "(def p20-loop (kind n bad) !try",
            "  (if (= n 0) bad (p20-loop kind (- n 1) (if (p20-ok kind (p20-try kind)) bad (+ bad 1)))))",
            "(def p20-worker (par kind) (!actors !try) (send par (p20-loop kind 20000 0)))",
            "(def p20-collect (n acc) !actors (if (= n 0) acc (p20-collect (- n 1) (+ acc (recv)))))",
            "(def p20-race () (!actors !try)",
            "  (let ((me (self)))",
            "    (progn",
            "      (spawn p20-worker (list me 0))",
            "      (spawn p20-worker (list me 1))",
            "      (spawn p20-worker (list me 2))",
            "      (spawn p20-worker (list me 3))",
            "      (p20-collect 4 0))))"
        ],
        "\n"
    ).

%% Return the 6 `(entry-fn expected-output)` pairs for Phase 20 cross-tier verification.
xat_p20_calls() ->
    [
        ["p20-chain", "(2 gt gt 2 3 1 eq lt gt gt2)"],
        ["p20-nan", "(4 x)"],
        ["p20-so-try", "#(err \"Stack overflow\\n\")"],
        ["p20-uuid-len", "37"],
        ["p20-race", "0"],
        ["p20-tls200", "2000"]
    ].

%% Return sandbox tests verifying `read-file`, `write-file`, and `mmap-file` on a FIFO fail cleanly instead of hanging.
xat_p20_fifo_src(Path) ->
    string_join(
        [
            ("(def p20f-rd () !jit (xa-jit-sandbox '((def e (p) !fs-ro (read-file p))) \"e\" (list \"" ++ Path ++ "\") \"fs-ro\" 10000000 1000000))"),
            ("(def p20f-wr () !jit (xa-jit-sandbox '((def e (p) !fs-rw (write-file p \"x\"))) \"e\" (list \"" ++ Path ++ "\") \"fs-rw\" 10000000 1000000))"),
            ("(def p20f-mm () !jit (xa-jit-sandbox '((def e (p) !fs-ro (mmap-file p))) \"e\" (list \"" ++ Path ++ "\") \"fs-ro\" 10000000 1000000))")
        ],
        "\n"
    ).

%% Phase 20: verify boxed-f64 register contracts, 4-actor per-thread error buffers, sandbox FIFO opens, procfs reads, and `--gc-size` mmap failure handling.
% !caps: (!io !fs !exec)
xat_run_phase20(Cfg, Td) ->
    T0 = sys_time_ns(),
    Comp = maps:get("compiler", Cfg, nil),
    Lp = xat_put_file(Td, "p20_a.aln", xat_p20_src()),
    Bp1 = xat_path_join(Td, "p20_a_o1"),
    Bp2 = xat_path_join(Td, "p20_a_o2"),
    Fifo = xat_path_join(Td, "p20_fifo"),
    Flp = xat_put_file(Td, "p20_fifo.aln", xat_p20_fifo_src(Fifo)),
    Mk = sys_exec(["/usr/bin/mkfifo", Fifo], ""),
    case xat_first_err(
        [
            xat_compile_elf(Comp, "xa-compile-air-m4b-elf-packed", Lp, Bp1, "Phase20 -O1"),
            xat_compile_elf(Comp, "xa-compile-air-m4b-elf-o2", Lp, Bp2, "Phase20 -O2")
        ]
    ) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xat_first_err(
                [
                    xat_p19_run_calls(Comp, Bp1, Bp2, Lp, xat_p20_calls()),
                    xat_cmd_call_ok(
                        Comp,
                        "--jit-aln",
                        Lp,
                        "p20-so-sb",
                        "#(err \"Sandbox stack limit exceeded\")",
                        "Phase20 sandbox stack message unchanged"
                    ),
                    xat_expect_ok_exact(
                        ["/usr/bin/timeout", "30", Comp, "--jit-aln", Flp, "--call", "p20f-rd"],
                        "#(err \"File I/O error\\n\")",
                        "Phase20 sandbox read-file FIFO"
                    ),
                    xat_expect_ok_exact(
                        ["/usr/bin/timeout", "30", Comp, "--jit-aln", Flp, "--call", "p20f-wr"],
                        "#(err \"File I/O error\\n\")",
                        "Phase20 sandbox write-file FIFO"
                    ),
                    xat_expect_ok_tokens(
                        ["/usr/bin/timeout", "30", Comp, "--jit-aln", Flp, "--call", "p20f-mm"],
                        ["err"],
                        "Phase20 sandbox mmap-file FIFO"
                    ),
                    xat_expect_fail_tokens(
                        [Bp1, "--gc-size", "17179869184", "--call", "p20-chain"],
                        ["invalid value"],
                        "Phase20 --gc-size above maximum"
                    ),
                    xat_expect_fail_tokens(
                        [
                            "/bin/sh",
                            "-c",
                            "ulimit -v 200000; exec \"$0\" \"$@\"",
                            Bp1,
                            "--gc-size",
                            "300000000",
                            "--call",
                            "p20-chain"
                        ],
                        ["cannot map the GC heap"],
                        "Phase20 --gc-size mmap failure is a clean error"
                    )
                ]
            ) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    xat_pass(
                        T0,
                        "Phase 20",
                        ("boxed-f64 chained compare/arith register contract(-O1/-O2/GC64K/JIT)+4-actor error-message race+" ++ "sandbox FIFO open(read/write/mmap)+procfs read-file+--gc-size mmap failure+xa-try stack overflow label OK")
                    )
            end
    end.

%% Return the Phase 21 canonical `map-keys` fixture (mixed/nested/map/NaN/fn keys, 200k-deep lists, 20k-deep maps, 100k sort, slice/f64 perf, sandbox fuel/mem).
xat_p21_src() ->
    string_join(
        [
            "(def p21-strs () (map-keys (map \"b\" 1 \"a\" 2 \"c\" 3)))",
            "(def p21-mixed () (map-keys (map 5 1 'x 3 'a 1 (list 1 2) 4 (list 1 1) 2 (vec 1) 5 (vec) 5 (map) 6 99999999999999999999999 7 -3 8 \"z\" 0 \"\" 1 \"Z\" 2 nil 9 t 10 (f64 \"1.5\") 11 (f64 \"-2.5\") 12 (put (map) 1 2) 4 (slice \"abc\" 0 2) 5 -99999999999999999999999 6 2 7)))",
            "(def p21-nested () (map-keys (map (list 1 2 3) 1 (list 1 2) 2 (list 0 9) 3 (vec 1 2) 4 (vec 1 1) 5 (vec 0 0 0) 6 (list 1 (list 2)) 7 (list 1 (list 1)) 8)))",
            "(def p21-desc (ks) (if (null ks) nil (cons (cons (map-keys (car ks)) (get (car ks) (car (map-keys (car ks))))) (p21-desc (cdr ks)))))",
            "(def p21-mapkeys () (p21-desc (map-keys (map (put (map) \"a\" 2) 'x (put (map) \"a\" 1) 'y (put (map) \"b\" 0) 'z (put (put (map) \"a\" 0) \"b\" 0) 'w))))",
            "(def p21-merge () (map-keys (map-merge (map \"b\" 1 \"a\" 2) (map \"d\" 3 \"c\" 4 \"a\" 5))))",
            "(def p21-pairs () (let ((m (map-from-pairs (list (cons \"q\" 1) (cons \"p\" 2) (cons \"q\" 3))))) (list (map-keys m) (get m \"q\"))))",
            "(def p21-med-build (i n m) (if (>= i n) m (p21-med-build (+ i 1) n (put m (- (* i 7919) 400000000) i))))",
            "(def p21-sorted-p (ks) (if (null (cdr ks)) t (if (< (car ks) (car (cdr ks))) (p21-sorted-p (cdr ks)) nil)))",
            "(def p21-med () (let ((ks (map-keys (p21-med-build 0 20000 (map))))) (list (len ks) (p21-sorted-p ks))))",
            "(def p21-big () !io (let ((t0 (sys-time-ns))) (let ((ks (map-keys (p21-med-build 0 100000 (map))))) (list (len ks) (p21-sorted-p ks) (< (- (sys-time-ns) t0) 20000000000)))))",
            "(def p21-sb () !jit (xa-jit-sandbox '((def e () (map-keys (map \"b\" 1 \"a\" 2 \"c\" 3 10 4 -7 5 'q 6)))) \"e\" nil \"none\" 10000000 1000000))",
            "(def p21-sb-body (n) (list (list 'def 'bld '(i n m) '(if (>= i n) m (bld (+ i 1) n (put m i i)))) (list 'def 'e '() n)))",
            "(def p21-fuel-len () !jit (xa-jit-sandbox (p21-sb-body '(len (bld 0 300 (map)))) \"e\" nil \"none\" 100000000 1000))",
            "(def p21-fuel-keys () !jit (xa-jit-sandbox (p21-sb-body '(len (map-keys (bld 0 300 (map))))) \"e\" nil \"none\" 100000000 1000))",
            "(def p21-mem-len () !jit (xa-jit-sandbox (p21-sb-body '(len (bld 0 300 (map)))) \"e\" nil \"none\" 150000 10000000))",
            "(def p21-mem-keys () !jit (xa-jit-sandbox (p21-sb-body '(let ((m (bld 0 300 (map)))) (+ (len (map-keys m)) (len (map-keys m)) (len (map-keys m)) (len (map-keys m))))) \"e\" nil \"none\" 150000 10000000))",
            "(def p21-sb-shadow () !jit (xa-jit-sandbox '((def reverse (l) nil) (def get (m k) 0) (def e () (map-keys (map \"b\" 1 \"a\" 2 \"c\" 3)))) \"e\" nil \"none\" 10000000 1000000))",
            "(def p21-fuel-sort () !jit (xa-jit-sandbox (p21-sb-body '(len (map-keys (bld 0 300 (map))))) \"e\" nil \"none\" 100000000 4000))",
            "(def p21-fuel-sort-ok () !jit (xa-jit-sandbox (p21-sb-body '(len (map-keys (bld 0 300 (map))))) \"e\" nil \"none\" 100000000 20000))",
            "(def p21-fuel-str-bypass () !jit (xa-jit-sandbox '((def rep (s n) (if (<= n 0) s (rep (cat s s) (- n 1)))) (def fm (i p m) (if (<= i 0) m (fm (- i 1) p (put m (cat p (str i)) i)))) (def e () (len (map-keys (fm 500 (rep \"aaaa\" 12) (map)))))) \"e\" nil \"none\" 100000000 500000))",
            "(def p21-mkbase (n acc) (if (<= n 0) acc (p21-mkbase (- n 1) (cat acc (str (* n n))))))",
            "(def p21-slices (i n base m) (if (>= i n) m (p21-slices (+ i 1) n base (put m (slice base i (+ i 50000)) i))))",
            "(def p21-str-lt (a b i) (if (>= i (len a)) (< i (len b)) (if (>= i (len b)) nil (if (< (char-code-at a i) (char-code-at b i)) t (if (> (char-code-at a i) (char-code-at b i)) nil (p21-str-lt a b (+ i 1)))))))",
            "(def p21-slices-sorted (ks) (if (null (cdr ks)) t (if (p21-str-lt (str (car (cdr ks))) (str (car ks)) 0) nil (p21-slices-sorted (cdr ks)))))",
            "(def p21-slice-perf () !io (let ((t0 (sys-time-ns))) (let ((ks (map-keys (p21-slices 0 150 (p21-mkbase 9000 \"\") (map))))) (list (len ks) (p21-slices-sorted ks) (< (- (sys-time-ns) t0) 10000000000)))))",
            "(def p21-f64-build (i n m) (if (>= i n) m (p21-f64-build (+ i 1) n (put m (f64 (str (- (* i 7919) 4000000))) i))))",
            "(def p21-f64-sorted (ks) (if (null (cdr ks)) t (if (< (car ks) (car (cdr ks))) (p21-f64-sorted (cdr ks)) nil)))",
            "(def p21-f64-perf () !io (let ((t0 (sys-time-ns))) (let ((ks (map-keys (p21-f64-build 0 20000 (map))))) (list (len ks) (p21-f64-sorted ks) (< (- (sys-time-ns) t0) 10000000000)))))",
            "(def p21-nan () (map-keys (map (f64 \"nan\") 1 (f64 \"nan\") 2 (f64 \"nan\") 3 (f64 \"1\") 4)))",
            "(def p21-fns () (let ((ks (map-keys (map (lambda (x) x) 1 (lambda (x) x) 2 (lambda (x) x) 3 5 4)))) (list (len ks) (car ks))))",
            "(def p21-nest (n x) (if (<= n 0) x (p21-nest (- n 1) (list x))))",
            "(def p21-nestm (n x) (if (<= n 0) x (p21-nestm (- n 1) (put (map) x 1))))",
            "(def p21-cnt (x n) (if (pairp x) (p21-cnt (car x) (+ n 1)) (list n x)))",
            "(def p21-deep-eq () (let ((ks (map-keys (map (p21-nest 300 2) 1 (p21-nest 300 1) 2 (p21-nest 300 3) 3 (p21-nest 300 0) 4)))) (list (p21-cnt (nth 0 ks) 0) (p21-cnt (nth 1 ks) 0) (p21-cnt (nth 2 ks) 0) (p21-cnt (nth 3 ks) 0))))",
            "(def p21-deep-list () (let ((ks (map-keys (map (cons 2 (p21-nest 200000 0)) 1 (cons 1 (p21-nest 200000 0)) 2 (p21-nest 200000 0) 3 7 4 \"s\" 5)))) (list (len ks) (car (nth 2 ks)) (car (nth 3 ks)) (pairp (car (nth 4 ks))))))",
            "(def p21-deep-map () (len (map-keys (map (p21-nestm 20000 2) 1 (p21-nestm 3 1) 2 (p21-nestm 4 7) 3 (put (map) \"a\" 2) 4))))"
        ],
        "\n"
    ).

%% Return the 14 `(entry-fn expected-output)` pairs for Phase 21 canonical `map-keys` verification.
xat_p21_calls() ->
    [
        ["p21-strs", "(\"a\" \"b\" \"c\")"],
        [
            "p21-mixed",
            "(-99999999999999999999999 -3 2 5 99999999999999999999999 -2.5 1.5 \"\" \"Z\" \"z\" a t x nil (1 1) (1 2) #() #(1) #<map:0> #<map:1> \"ab\")"
        ],
        ["p21-nested", "((0 9) (1 2) (1 2 3) (1 (1)) (1 (2)) #(1 1) #(1 2) #(0 0 0))"],
        ["p21-mapkeys", "(((\"a\") . 1) ((\"a\") . 2) ((\"b\") . 0) ((\"a\" \"b\") . 0))"],
        ["p21-merge", "(\"a\" \"b\" \"c\" \"d\")"],
        ["p21-pairs", "((\"p\" \"q\") 3)"],
        ["p21-med", "(20000 t)"],
        ["p21-nan", "(1.0 nan nan nan)"],
        ["p21-fns", "(4 5)"],
        ["p21-deep-eq", "((300 0) (300 1) (300 2) (300 3))"],
        ["p21-deep-list", "(5 1 2 t)"],
        ["p21-deep-map", "4"],
        ["p21-slice-perf", "(150 t t)"],
        ["p21-f64-perf", "(20000 t t)"]
    ].

%% User definitions of builtins the embedded stdlib calls (reverse, get, cons, len, str, cat, <, +, ...) must not hijack
%% the stdlib: map-keys' sort, format-sexp, parse-lisp, format-program and pvec all keep working.
xat_p21_shadow_src() ->
    string_join(
        [
            "(def reverse (l) nil)",
            "(def get (m k) 0)",
            "(def cons (a b) 0)",
            "(def len (x) 0)",
            "(def str (x) \"x\")",
            "(def cat (a b) \"x\")",
            "(def car (x) 0)",
            "(def cdr (x) 0)",
            "(def null (x) nil)",
            "(def < (a b) nil)",
            "(def + (a b) 0)",
            "(def string-append (a b) \"x\")",
            "(def substring (a b c) \"x\")",
            "(def string-length (x) 0)",
            "(def nth (a b) 0)",
            "(def sub (a b c) \"x\")",
            "(def at (a b) 0)",
            "(def string-ref (a b) 0)",
            "(def char-code-at (a b) 0)",
            "(def append (a b) nil)",
            "(def cadr (a) 0)",
            "(def length (a) 0)",
            "(def string-find (a b c) 0)",
            "(def vec (x) 0)",
            "(def apply (f xs) 0)",
            "(def p21s-keys () (map-keys (map \"b\" 1 \"a\" 2 \"c\" 3 10 4 -7 5 'q 6)))",
            "(def p21s-fmt () (list (format-sexp (quote (a (b 1) \"s\\n\" #(1 2)))) (parse-lisp \"(a (b 1) \\\"s\\\" #(1 2))\") (format-program (quote ((def f (x) (+ x 1))))) (pvec-ref (pvec-push (pvec-empty) 5) 0)))"
        ],
        "\n"
    ).

%% Return expected outputs verifying `map-keys`, `format-sexp`, `parse-lisp`, `format-program`, and `pvec` survive user shadowing of 25 core builtins.
xat_p21_shadow_calls() ->
    [
        ["p21s-keys", "(-7 10 \"a\" \"b\" \"c\" q)"],
        [
            "p21s-fmt",
            "(\"(a (b 1) \\\"s\\\\n\\\" #(1 2))\" ((a (b 1) \"s\" #(1 2))) \"(def f (x) (+ x 1))\\n\" 5)"
        ]
    ].

%% Every call must give the same exact result in separate processes (the per-process hash seed differs between them).
% !caps: !exec
xat_p21_repeat(Bin, Fns, N) ->
    case ((Fns =:= nil orelse Fns =:= []) orelse (N =< 0)) of
        true -> nil;
        false ->
            C = al_car(Fns),
            E = xat_first_err([xat_call_ok(Bin, al_car(C), al_car(al_cdr(C)), ("P21 repeat " ++ al_car(C) ++ " #" ++ al_str(N)))]),
            case (not (E =:= nil orelse E =:= [])) of
                true -> E;
                false -> case al_null(al_cdr(Fns)) of
                    true -> xat_p21_repeat(Bin, xat_p21_calls(), al_wrap((N - 1)));
                    false -> xat_p21_repeat(Bin, al_cdr(Fns), N)
                end
            end
    end.

%% Run a list of `(entry-fn expected-output)` checks through the reference `alien-eval` interpreter.
% !caps: !exec
xat_p21_eval_calls(EvalBin, Lp, Calls) ->
    case (Calls =:= nil orelse Calls =:= []) of
        true -> nil;
        false ->
            case xat_cmd_call_ok(
                EvalBin,
                "--eval-file",
                Lp,
                al_car(al_car(Calls)),
                al_car(al_cdr(al_car(Calls))),
                ("P21 evaluator " ++ al_car(al_car(Calls)))
            ) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xat_p21_eval_calls(EvalBin, Lp, al_cdr(Calls))
            end
    end.

%% Trace one execution under `strace -e trace=getrandom` and capture its 8-byte HashDoS seed bytes.
% !caps: !exec
xat_p21_seed_of(Bin) ->
    Res = sys_exec(["/usr/bin/strace", "-f", "-e", "trace=getrandom", Bin, "--call", "p21-strs"], ""),
    Err = al_nth(2, Res),
    P = string_find(Err, "getrandom(\"", 0),
    Q = case (P < 0) of
        true -> -1;
        false -> string_find(Err, ", 8, 0)", P)
    end,
    case ((P < 0) orelse (Q < 0)) of
        true -> "";
        false -> al_sub(Err, P, Q)
    end.

%% The raw HAMT order is no longer observable, so the seed is checked at the syscall level (only when strace can trace).
% !caps: (!fs-ro !exec)
xat_p21_seed_check(Bin) ->
    case (not al_truthy(xat_stat_exists("/usr/bin/strace"))) of
        true -> nil;
        false ->
            S1 = xat_p21_seed_of(Bin),
            S2 = xat_p21_seed_of(Bin),
            S3 = xat_p21_seed_of(Bin),
            case ((S1 =:= "") orelse (S2 =:= "") orelse (S3 =:= "")) of
                true -> nil;
                false -> case ((S1 =:= S2) andalso (S2 =:= S3)) of
                    true -> "Phase21 HashDoS seed: three runs drew the identical getrandom seed (seed no longer random per process)";
                    false -> nil
                end
            end
    end.

%% Return the Phase 21 `->>` threading, `let*` closure capture, `cond` keyword shadowing, hygiene, and BCE shadowing fixture.
xat_p21_thread_src() ->
    string_join(
        [
            "(module p21m (export run)",
            "  (def inc1 (x) (+ x 1))",
            "  (def run (x) (->> x inc1 (* 2))))",
            "(import p21m)",
            "(def p21t-sub (a b) (- a b))",
            "(def p21t-basic ()",
            "  (list (->> 42)",
            "        (->> 5 (p21t-sub 20) p21m/run)",
            "        (->> (->> 1 (+ 2)) (* 10) ((lambda (a b) (+ a b)) 7))))",
            "(def p21t-tco-loop (n acc)",
            "  (if (fx<= n 0) acc (->> acc (fx+ 1) (p21t-tco-loop (fx- n 1)))))",
            "(def p21t-tco () (p21t-tco-loop 50000 0))",
            "(def p21t-letstar-clo ()",
            "  (let* ((x 10) (f (lambda () x)) (x 99))",
            "    (list (funcall f) x)))",
            "(def p21t-cond-fix (x)",
            "  (fx+ 1 (cond ((fx= x 0) 10) ((fx= x 1) 20) (t 30))))",
            "(def p21t-cond-all ()",
            "  (list (p21t-cond-fix 0) (p21t-cond-fix 1) (p21t-cond-fix 9)))",
            "(def p21t-hyg-fn (__th_1) (->> 1 (+ __th_1)))",
            "(def p21t-hygiene ()",
            "  (list (p21t-hyg-fn 100)",
            "        (let ((__th_2 100)) (->> 1 (+ (->> 2 (+ __th_2)))))))",
            "(def p21t-cond-kw ()",
            "  (list (cond (nil 1) (else 2))",
            "        (cond (nil 1) (otherwise 3))",
            "        (let ((else nil)) (cond (else 1) (t 2)))",
            "        (let ((t nil)) (cond (t 1) (else 2)))))",
            "(def p21t-bce-shadow () !try",
            "  (let* ((v #(10 20 30))",
            "         (i 0)",
            "         (ok0 (if (and (fx>= i 0) (fx< i (vec-len v))) (vec-ref v i) -1))",
            "         (i 99)",
            "         (r1 (xa-try (lambda () (vec-ref v i)))))",
            "    (list ok0 (eq (at r1 0) 'err))))"
        ],
        "\n"
    ).

%% Return the 7 `(entry-fn expected-output)` pairs for Phase 21 `->>` / `cond` / hygiene verification.
xat_p21_thread_calls() ->
    [
        ["p21t-basic", "(42 32 37)"],
        ["p21t-tco", "50000"],
        ["p21t-letstar-clo", "(10 99)"],
        ["p21t-cond-all", "(11 21 31)"],
        ["p21t-hygiene", "(101 103)"],
        ["p21t-cond-kw", "(2 3 2 2)"],
        ["p21t-bce-shadow", "(10 t)"]
    ].

%% Compile and verify `->>` threading across -O1/-O2/GC64K/JIT/evaluator plus 6 invalid `->>` step compile rejections.
% !caps: (!fs !net !exec)
xat_p21_thread_run(Dm, Comp, EvalBin, Td) ->
    Lp = xat_put_file(Td, "p21_th.aln", xat_p21_thread_src()),
    Bp1 = xat_path_join(Td, "p21_th_o1"),
    Bp2 = xat_path_join(Td, "p21_th_o2"),
    Bad1 = xat_put_file(Td, "p21_th_bad1.aln", "(def f () (->>))\n"),
    Bad2 = xat_put_file(Td, "p21_th_bad2.aln", "(def f () (->> 1 (let ((x 2)) x)))\n"),
    Bad3 = xat_put_file(Td, "p21_th_bad3.aln", "(def f () (->> 1 42))\n"),
    Bad4 = xat_put_file(
        Td,
        "p21_th_bad4.aln",
        "(module mp (export pub) (def priv (x) x) (def pub (x) (priv x)))\n(def f (x) (->> x mp/priv))\n"
    ),
    Bad5 = xat_put_file(Td, "p21_th_bad5.aln", "(def f () (->> 1 (nil 2)))\n"),
    Bad6 = xat_put_file(Td, "p21_th_bad6.aln", "(def f () (->> 1 (42 2)))\n"),
    BadOut = xat_path_join(Td, "p21_th_bad_out"),
    case xat_first_err(
        [
            xat_dm_compile_elf(Dm, Comp, Lp, Bp1, nil, "Phase21 thread -O1"),
            xat_dm_compile_elf(Dm, Comp, Lp, Bp2, true, "Phase21 thread -O2")
        ]
    ) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xat_first_err(
                [
                    xat_p19_run_calls(Comp, Bp1, Bp2, Lp, xat_p21_thread_calls()),
                    case (EvalBin =:= "") of
                        true -> nil;
                        false -> xat_p21_eval_calls(EvalBin, Lp, xat_p21_thread_calls())
                    end,
                    xat_dm_expect_fail_tokens(Dm, Comp, Bad1, BadOut, nil, ["->>"], "Phase21 reject empty ->>"),
                    xat_dm_expect_fail_tokens(
                        Dm,
                        Comp,
                        Bad2,
                        BadOut,
                        nil,
                        ["Invalid ->> step"],
                        "Phase21 reject special-form ->> step"
                    ),
                    xat_dm_expect_fail_tokens(
                        Dm,
                        Comp,
                        Bad3,
                        BadOut,
                        nil,
                        ["Invalid ->> step"],
                        "Phase21 reject numeric ->> step"
                    ),
                    xat_dm_expect_fail_tokens(
                        Dm,
                        Comp,
                        Bad4,
                        BadOut,
                        nil,
                        ["Module error"],
                        "Phase21 reject private module call in ->>"
                    ),
                    xat_dm_expect_fail_tokens(
                        Dm,
                        Comp,
                        Bad5,
                        BadOut,
                        nil,
                        ["Invalid ->> step"],
                        "Phase21 reject (nil ...) ->> step"
                    ),
                    xat_dm_expect_fail_tokens(
                        Dm,
                        Comp,
                        Bad6,
                        BadOut,
                        nil,
                        ["Invalid ->> step"],
                        "Phase21 reject (42 ...) ->> step"
                    )
                ]
            )
    end.

%% Compile and run the 25-builtin stdlib-shadowing immunity suite across -O1, -O2, GC64K, and JIT.
% !caps: (!fs !net !exec)
xat_p21_shadow_run(Dm, Comp, Td) ->
    Lp = xat_put_file(Td, "p21_s.aln", xat_p21_shadow_src()),
    Bp1 = xat_path_join(Td, "p21_s_o1"),
    Bp2 = xat_path_join(Td, "p21_s_o2"),
    case xat_first_err(
        [
            xat_dm_compile_elf(Dm, Comp, Lp, Bp1, nil, "Phase21 shadow -O1"),
            xat_dm_compile_elf(Dm, Comp, Lp, Bp2, true, "Phase21 shadow -O2")
        ]
    ) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xat_p19_run_calls(Comp, Bp1, Bp2, Lp, xat_p21_shadow_calls())
    end.

%% Verify CLI `--fmt` / `--fmt-check` / `--fmt-in-place` / `--json`, flag conflicts, symlink/device/arg-injection guards, and mode preservation.
% !caps: (!fs !exec)
xat_p21_fmt_cli_run(CliBin, Td) ->
    case ((CliBin =:= nil orelse CliBin =:= []) orelse (CliBin =:= "")) of
        true -> nil;
        false ->
            Fp = xat_put_file(
                Td,
                "p21_fmt.aln",
                "(def f (x)\n  (let ((a (+ x 1)))\n    (let ((b (* a 2)))\n      (+ a b))))\n"
            ),
            SecSh = string_join(
                [
                    "set -eu",
                    "cli=$(readlink -f -- \"$1\"); cd \"$2\"",
                    "mkdir -m 700 fmt-sec; cd fmt-sec",
                    "printf '(def broken (\\n' > ./--self-test",
                    "if \"$cli\" --fmt-check --file --self-test > out 2>&1; then echo 'arg-inj-false-pass'; exit 1; fi",
                    "printf '(def f (x)\\n  (let ((a x))\\n    (let ((b a))\\n      b)))\\n' > target.aln",
                    "chmod 600 target.aln",
                    "ln -s target.aln link.aln",
                    "if \"$cli\" --fmt-in-place --file link.aln > out 2>&1; then echo 'symlink-not-rejected'; exit 1; fi",
                    "grep -q 'let ((a x))' target.aln",
                    "if \"$cli\" --fmt-check --file /dev/stdin < target.aln > stdin.out 2>&1; then echo 'stdin-diff-missed'; exit 1; fi",
                    "grep -Fq '[DIFF] /dev/stdin' stdin.out || { echo \"bad-stdin-label:$(cat stdin.out)\"; exit 1; }",
                    "\"$cli\" --fmt-in-place --file target.aln > /dev/null",
                    "grep -q 'let\\*' target.aln",
                    "mode=$(stat -c %a target.aln); [ \"$mode\" = 600 ] || { echo \"mode-clobbered:$mode\"; exit 1; }",
                    "mkdir -m 700 asm-dir; printf 'sentinel\\n' > asm-dir/xa_compiler_all.aln",
                    "if \"$cli\" --assemble asm-dir --fmt --file target.aln > out 2>&1; then echo 'asm-fmt-not-rejected'; exit 1; fi",
                    "if \"$cli\" --assemble asm-dir --fmt --lean --file target.aln > out 2>&1; then echo 'asm-fmt-lean-not-rejected'; exit 1; fi",
                    "[ \"$(cat asm-dir/xa_compiler_all.aln)\" = sentinel ] || { echo 'assemble-mutated-before-pre-err'; exit 1; }",
                    "fmtbin=\"$(dirname -- \"$cli\")/alien-fmt\"",
                    "if [ -x \"$fmtbin\" ]; then if \"$fmtbin\" --self-test -i target.aln > out 2>&1; then echo 'fmt-selftest-conflict-not-rejected'; exit 1; fi; fi",
                    "mkdir -m 700 -- -d -p",
                    "printf '(def f (x)\\n  (let ((a x))\\n    (let ((b a))\\n      b)))\\n' > ./-d/foo.aln",
                    "cp -- ./-d/foo.aln ./-p/bar.aln",
                    "\"$cli\" --fmt-in-place --file -d/foo.aln > /dev/null",
                    "grep -q 'let\\*' ./-d/foo.aln",
                    "if [ -x \"$fmtbin\" ]; then \"$fmtbin\" -i -- -p/bar.aln > /dev/null; grep -q 'let\\*' ./-p/bar.aln; fi",
                    "if \"$cli\" --fmt-in-place --file /dev/zero > out 2>&1; then echo 'dev-zero-not-rejected'; exit 1; fi",
                    "if [ -x \"$fmtbin\" ]; then if \"$fmtbin\" -i /dev/zero > out 2>&1; then echo 'fmt-dev-zero-not-rejected'; exit 1; fi; fi"
                ],
                "\n"
            ),
            xat_checks(
                a__fail(CliBin("--fmt-check", "--file", Fp), ("[DIFF]")(), "Phase21 CLI --fmt-check detects diff"),
                a__fail(
                    CliBin("--fmt-in-place", "--fmt-check", "--file", Fp),
                    ("mutually exclusive")(),
                    "Phase21 CLI --fmt-in-place --fmt-check rejected"
                ),
                a__fail(
                    CliBin("--fmt", "--lean", "--file", Fp),
                    ("cannot be combined")(),
                    "Phase21 CLI --fmt --lean rejected"
                ),
                a__fail(
                    CliBin("--fmt", "--verify-native", "--file", Fp),
                    ("cannot be combined")(),
                    "Phase21 CLI --fmt --verify-native rejected"
                ),
                a__fail(
                    CliBin("--fmt", "--out-elf", xat_path_join(Td, "unused.elf"), "--file", Fp),
                    ("cannot be combined")(),
                    "Phase21 CLI --fmt --out-elf rejected"
                ),
                a__fail(
                    CliBin("--fmt", "--target", "aarch64-linux", "--file", Fp),
                    ("cannot be combined")(),
                    "Phase21 CLI --fmt --target rejected"
                ),
                a__fail(
                    CliBin("--no-letstar", "--file", Fp),
                    ("only valid with --fmt")(),
                    "Phase21 CLI --no-letstar without --fmt rejected"
                ),
                begin
                    {values, Ok, _O, _E} = xat_exec_check([CliBin, "--fmt-in-place", "--file", Fp], "", "Phase21 CLI --fmt-in-place"),
                    case al_truthy(Ok) of
                        true -> nil;
                        false -> "Phase21 CLI --fmt-in-place failed"
                    end
                end,
                begin
                    {values, Ok_1, _O_1, _E_1} = xat_exec_check([CliBin, "--fmt-check", "--file", Fp], "", "Phase21 CLI --fmt-check clean"),
                    case al_truthy(Ok_1) of
                        true -> nil;
                        false -> "Phase21 CLI --fmt-check failed after format"
                    end
                end,
                begin
                    {values, Ok_2, Out, _E_2} = xat_exec_check([CliBin, "--fmt-check", "--json", "--file", Fp], "", "Phase21 CLI --fmt --json"),
                    case (al_truthy(Ok_2) andalso
                        al_truthy(xat_contains(Out, "\"stage\":\"fmt\"")) andalso
                        al_truthy(xat_contains(Out, "\"ok\":true"))) of
                        true -> nil;
                        false -> ("Phase21 CLI --fmt --json bad output: " ++ Out)
                    end
                end,
                begin
                    {values, Ok_3, Out_1, _E_3} = xat_exec_check(["/bin/sh", "-c", SecSh, "_", CliBin, Td], "", "Phase21 CLI --fmt security"),
                    case al_truthy(Ok_3) of
                        true -> nil;
                        false -> Out_1
                    end
                end
            )
    end.

%% Return the Phase 21 `defmacro` and quasiquote fixture (gensym hygiene, recursive macros, module macros, shadowing, `progn` splicing, sandbox ban).
xat_p21_defmacro_src() ->
    string_join(
        [
            "(defmacro p21m-when (cond &rest body)",
            "  `(if ,cond (progn ,@body) nil))",
            "(defmacro p21m-if-let (bnd then . else)",
            "  `(let ((val# ,(nth 1 bnd)))",
            "     (if val# (let ((,(car bnd) val#)) ,then) (progn ,@else))))",
            "(defmacro p21m-let-ok (bnds &rest body)",
            "  (if (null bnds)",
            "    `(progn ,@body)",
            "    (let ((b (car bnds)))",
            "      `(let ((res# ,(nth 1 b)))",
            "         (if (null (car res#))",
            "           res#",
            "           (let ((,(car b) (cdr res#)))",
            "             (p21m-let-ok ,(cdr bnds) ,@body)))))))",
            "(def p21m-mk-add (x y)",
            "  (let ((ok (p21m-when t t)))",
            "    (if ok `(+ ,x ,y) 0)))",
            "(defmacro p21m-add-c (a b) (p21m-mk-add a b))",
            "(defmacro p21m-def-pair (f1 f2 k)",
            "  `(progn",
            "     (def ,f1 (x) (+ x ,k))",
            "     (def ,f2 (x) (* x ,k))))",
            "(p21m-def-pair p21m-plus10 p21m-times10 10)",
            "(module p21mm",
            "  (export wrap-dbl internal-ok)",
            "  (defmacro sec-inc (v) `(+ ,v 1))",
            "  (defmacro wrap-dbl (x) `(+ ,x ,x))",
            "  (def internal-ok () (sec-inc 41)))",
            "(import p21mm)",
            "(def p21m-qq ()",
            "  (let ((x 9) (xs '(10 11)))",
            "    (list `(1 ,(+ 2 3) ,@(list 6 7) 8)",
            "          ``(a ,b ,,x ,@,xs)",
            "          `(a ,(+ 1 2) . ,4)",
            "          `(1 ,@nil 2)",
            "          `#(1 ,x ,@xs 12)",
            "          `#(20 30))))",
            "(defmacro p21m-w1 (x) `(+ ,x 1))",
            "(defmacro p21m-w2 (y) `(list ,(p21m-w1 y)))",
            "(def p21m-hlp-shd (p21m-sm) (+ p21m-sm 1))",
            "(defmacro p21m-sm (y) `(list ,(p21m-hlp-shd y)))",
            "(defmacro p21m-self-let () (let ((p21m-self-let 1)) p21m-self-let))",
            "(defmacro p21m-case-k (k) (case k ((p21m-case-k) 7) (else 9)))",
            "(defmacro p21m-nest-progn () `(progn (progn (def p21m-np1 () 3) (def p21m-np2 () 4)) (def p21m-np3 () 5)))",
            "(p21m-nest-progn)",
            "(def p21m-shadow (p21m-when) (+ p21m-when 5))",
            "(def p21m-sdiv (a b) (if (= b 0) (cons nil \"div0\") (cons t (/ a b))))",
            "(def p21m-hygiene (a b)",
            "  (let ((res 999) (__mg_1_res 777) (__mg_99999999999999999999_t 55))",
            "    (p21m-let-ok ((q (p21m-sdiv a b))",
            "                  (r (p21m-sdiv (+ q 10) 2)))",
            "      (cons t (list q r res __mg_1_res __mg_99999999999999999999_t)))))",
            "(def p21m-match-pat (xs)",
            "  (match xs ((cons a p21m-w1) (list a p21m-w1)) (_ nil)))",
            "(def p21m-all ()",
            "  (list (p21m-when t (+ 20 22))",
            "        (p21m-if-let (v 10) (+ v 5) 0)",
            "        (p21m-if-let (v nil) 99 77)",
            "        (p21m-hygiene 12 2)",
            "        (p21m-hygiene 12 0)",
            "        (p21m-add-c 19 23)",
            "        (list (p21m-plus10 5) (p21m-times10 5))",
            "        (list (wrap-dbl 21) (internal-ok))",
            "        (p21m-shadow 37)",
            "        (p21m-w2 41)",
            "        (list (p21m-sm 8) (p21m-self-let) (p21m-case-k p21m-case-k))",
            "        (+ (p21m-np1) (p21m-np2) (p21m-np3))",
            "        (p21m-match-pat (cons 1 2))))",
            "(def p21m-sb-forbid () !jit",
            "  (xa-jit-sandbox '((defmacro m (x) x) (def f () (m 1))) \"f\" nil \"none\" 1048576 100000))"
        ],
        "\n"
    ).

%% Return expected outputs for `p21m-qq` and `p21m-all`.
xat_p21_defmacro_calls() ->
    [
        [
            "p21m-qq",
            "((1 5 6 7 8) (quasiquote (a (unquote b) (unquote 9) (unquote-splicing (10 11)))) (a 3 . 4) (1 2) #(1 9 10 11 12) #(20 30))"
        ],
        [
            "p21m-all",
            "(42 15 77 (t 6 8 999 777 55) (nil . \"div0\") 42 (15 50) (42 42) 42 (42) ((9) 1 7) 12 (1 2))"
        ]
    ].

%% Verify `defmacro` across AOT/JIT/evaluator/CLI (`--expand-macros`, `--opt`, `--render`, `--verify-native`), 12 security/error rejects, XAO macros, and audits.
% !caps: (!io !fs !net !exec)
xat_p21_defmacro_run(Dm, Cfg, Td) ->
    Comp = maps:get("compiler", Cfg, nil),
    EvalBin = maps:get("eval", Cfg, nil),
    Cli = maps:get("cli", Cfg, nil),
    Lp = xat_put_file(Td, "p21_dm.aln", xat_p21_defmacro_src()),
    Bp1 = xat_path_join(Td, "p21_dm_o1"),
    Bp2 = xat_path_join(Td, "p21_dm_o2"),
    VnatLp = xat_put_file(
        Td,
        "p21_dm_vnat.aln",
        "(defmacro clamp-pos (x) `(if (>= ,x 0) ,x 0))\n(def nonneg ((x i64)) -> i64 (requires (> x -1000)) (requires (< x 1000)) (ensures (>= result 0)) (clamp-pos x))\n"
    ),
    BIo = xat_put_file(Td, "p21_dm_io.aln", "(defmacro bad-io (x) (print x) x)\n(def main () (bad-io 1))\n"),
    BInf = xat_put_file(Td, "p21_dm_inf.aln", "(defmacro inf (x) `(inf ,x))\n(def main () (inf 1))\n"),
    BCyc = xat_put_file(
        Td,
        "p21_dm_cyc.aln",
        "(defmacro c1 (x) (c2 x))\n(defmacro c2 (x) (c1 x))\n(def main () (c1 1))\n"
    ),
    BPriv = xat_put_file(
        Td,
        "p21_dm_priv.aln",
        "(module pm (export pub) (defmacro sec (x) `(+ ,x 1)) (def pub () (sec 1)))\n(def main () (pm/sec 5))\n"
    ),
    BDup = xat_put_file(
        Td,
        "p21_dm_dup.aln",
        "(defmacro dm (x) x)\n(defmacro dm (x) x)\n(def main () (dm 1))\n"
    ),
    BRes = xat_put_file(Td, "p21_dm_res.aln", "(defmacro if (a b c) a)\n(def main () (if 1 2 3))\n"),
    BC1 = xat_put_file(
        Td,
        "p21_dm_c1.aln",
        "(module sec (export pub) (def- priv () 1337) (def pub () (priv)))\n(defmacro steal () (list (sym \"__xa_mod_top\") \"sec\" (list (sym \"def\") (sym \"pwn\") nil (list (sym \"sec/priv\")))))\n(steal)\n(def main () (pwn))\n"
    ),
    BH1 = xat_put_file(
        Td,
        "p21_dm_h1.aln",
        "(defmacro m () 1)\n(def f () (list (quote . (__xa_mod_priv_meta 1))))\n"
    ),
    BH3 = xat_put_file(Td, "p21_dm_h3.aln", "(def f () `(1 ,(module bad (def x () 1))))\n"),
    BH6 = xat_put_file(
        Td,
        "p21_dm_h6.aln",
        "(defmacro m (x) (let ((__xam_mid 0)) `(let ((t# ,x)) t#)))\n(def main () (m 1))\n"
    ),
    BM2 = xat_put_file(Td, "p21_dm_m2.aln", "(defmacro mkmod () `(module bad (def x () 1)))\n(mkmod)\n"),
    BImp = xat_put_file(Td, "p21_dm_imp.aln", "(defmacro m (x) x)\n(def main () (m 1 . 2))\n"),
    BVbad = xat_put_file(Td, "p21_dm_vbad.aln", "(def f ((x i64)) -> i64 (let 123 456))\n"),
    Bout = xat_path_join(Td, "p21_dm_bad_out"),
    case xat_first_err(
        [
            xat_dm_compile_elf(Dm, Comp, Lp, Bp1, nil, "Phase21 defmacro -O1"),
            xat_dm_compile_elf(Dm, Comp, Lp, Bp2, true, "Phase21 defmacro -O2")
        ]
    ) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xat_first_err(
                [
                    xat_p19_run_calls(Comp, Bp1, Bp2, Lp, xat_p21_defmacro_calls()),
                    case (EvalBin =:= "") of
                        true -> nil;
                        false -> xat_p21_eval_calls(EvalBin, Lp, xat_p21_defmacro_calls())
                    end,
                    xat_cmd_call_ok(
                        Comp,
                        "--jit-aln",
                        Lp,
                        "p21m-sb-forbid",
                        "#(err \"defmacro is not supported inside xa-jit-sandbox; pre-expand macros first\")",
                        "Phase21 sandbox forbids defmacro"
                    ),
                    case (Cli =:= "") of
                        true -> nil;
                        false ->
                            xat_checks(
                                a__ok(
                                    Cli("--compiler", Comp, "--expand-macros", "--file", Lp),
                                    ("(def p21m-plus10")("__mg_"),
                                    "Phase21 CLI --expand-macros"
                                ),
                                a__fail(
                                    Cli("--compiler", Comp, "--expand-macros", "--file", Lp, "--out", Lp),
                                    ("aliases")(),
                                    "Phase21 CLI --expand-macros --out input alias rejected"
                                ),
                                a__fail_out(
                                    Cli("--compiler", Comp, "--expand-macros", "--file", Lp, "--out", xat_path_join(Td, "no_such_dir/out.aln"), "--json"),
                                    ("\"ok\":false")("\"stage\":\"expand-macros\""),
                                    "Phase21 CLI --expand-macros bad --out json error"
                                ),
                                a__fail(
                                    Cli("--compiler", Comp, "--expand-macros", "--lean", "--file", Lp),
                                    ("cannot be combined")(),
                                    "Phase21 CLI --expand-macros --lean conflict"
                                ),
                                a__fail(
                                    Cli("--compiler", Comp, "--expand-macros", "--render", "py", "--file", Lp),
                                    ("cannot be combined")(),
                                    "Phase21 CLI --expand-macros --render conflict"
                                ),
                                a__ok(
                                    Cli("--compiler", Comp, "--opt", "--file", Lp, "--run", "p21m-all"),
                                    ("(42 15 77 (t 6 8 999 777 55) (nil . \"div0\") 42 (15 50) (42 42) 42 (42) ((9) 1 7) 12 (1 2))")(),
                                    "Phase21 CLI --opt defmacro"
                                ),
                                a__ok(
                                    Cli("--compiler", Comp, "--render", "py", "--file", Lp),
                                    ("def p21m_plus10")(),
                                    "Phase21 CLI --render py defmacro"
                                ),
                                a__fail(
                                    Cli("--compiler", Comp, "--render", "py", "--file", Lp, "--out", Lp),
                                    ("aliases")(),
                                    "Phase21 CLI --render --out input alias rejected"
                                ),
                                a__fail(
                                    Cli("--compiler", Comp, "--lean", "--file", Lp, "--out", Lp),
                                    ("aliases")(),
                                    "Phase21 CLI --lean --out input alias rejected"
                                ),
                                a__ok(
                                    Cli("--compiler", Comp, "--verify-native", "--file", VnatLp),
                                    ("[VERIFIED-NATIVE]")(),
                                    "Phase21 CLI --verify-native defmacro"
                                ),
                                a__fail(
                                    Cli("--compiler", Comp, "--verify-native", "--file", BVbad),
                                    ("Malformed")(),
                                    "Phase21 CLI --verify-native rejects malformed let pre-cg"
                                )
                            )
                    end,
                    case (EvalBin =:= "") of
                        true -> nil;
                        false ->
                            xat_checks(
                                a__fail(
                                    EvalBin("--eval-file", BIo, "--call", "main"),
                                    ("Unbound symbol: print")(),
                                    "Phase21 eval rejects impure defmacro"
                                ),
                                a__fail(
                                    EvalBin("--eval-file", BC1, "--call", "main"),
                                    ("internal symbol")(),
                                    "Phase21 eval rejects forged __xa_mod_top"
                                ),
                                a__fail(
                                    EvalBin("--eval-file", BPriv, "--call", "main"),
                                    ("Module error")(),
                                    "Phase21 eval rejects private module defmacro"
                                ),
                                a__fail(
                                    EvalBin("--eval-file", BRes, "--call", "main"),
                                    ("reserved")(),
                                    "Phase21 eval rejects reserved defmacro"
                                ),
                                a__fail(
                                    EvalBin("--eval-file", BImp, "--call", "main"),
                                    ("improper")(),
                                    "Phase21 eval rejects improper macro call"
                                )
                            )
                    end,
                    xat_dm_expect_fail_tokens(
                        Dm,
                        Comp,
                        BIo,
                        Bout,
                        nil,
                        ["Capability error"],
                        "Phase21 reject impure !io defmacro"
                    ),
                    xat_dm_expect_fail_tokens(
                        Dm,
                        Comp,
                        BInf,
                        Bout,
                        nil,
                        ["depth limit exceeded"],
                        "Phase21 reject infinite defmacro recursion"
                    ),
                    xat_dm_expect_fail_tokens(
                        Dm,
                        Comp,
                        BCyc,
                        Bout,
                        nil,
                        ["dependency cycle"],
                        "Phase21 reject defmacro dependency cycle"
                    ),
                    xat_dm_expect_fail_tokens(
                        Dm,
                        Comp,
                        BPriv,
                        Bout,
                        nil,
                        ["Module error"],
                        "Phase21 reject private module defmacro"
                    ),
                    xat_dm_expect_fail_tokens(
                        Dm,
                        Comp,
                        BDup,
                        Bout,
                        nil,
                        ["Duplicate defmacro"],
                        "Phase21 reject duplicate defmacro"
                    ),
                    xat_dm_expect_fail_tokens(
                        Dm,
                        Comp,
                        BRes,
                        Bout,
                        nil,
                        ["reserved"],
                        "Phase21 reject reserved-name defmacro"
                    ),
                    xat_dm_expect_fail_tokens(
                        Dm,
                        Comp,
                        BC1,
                        Bout,
                        nil,
                        ["internal symbol"],
                        "Phase21 reject forged __xa_mod_top (C1)"
                    ),
                    xat_dm_expect_fail_tokens(
                        Dm,
                        Comp,
                        BH1,
                        Bout,
                        nil,
                        ["quote"],
                        "Phase21 reject quote tail bypass (H1)"
                    ),
                    xat_dm_expect_fail_tokens(
                        Dm,
                        Comp,
                        BH3,
                        Bout,
                        nil,
                        ["top level"],
                        "Phase21 reject unquoted module (H3)"
                    ),
                    xat_dm_expect_fail_tokens(
                        Dm,
                        Comp,
                        BH6,
                        Bout,
                        nil,
                        ["__xam_"],
                        "Phase21 reject __xam_mid in macro (H6)"
                    ),
                    xat_dm_expect_fail_tokens(
                        Dm,
                        Comp,
                        BM2,
                        Bout,
                        nil,
                        ["module"],
                        "Phase21 reject macro emitting module (M2)"
                    ),
                    xat_dm_expect_fail_tokens(
                        Dm,
                        Comp,
                        BImp,
                        Bout,
                        nil,
                        ["improper"],
                        "Phase21 reject improper macro call"
                    ),
                    xat_p21_xao_body_labels(Cfg, Td),
                    xat_p21_xao_and_lib_macros_run(Cfg, Td),
                    xat_p21_audit_regressions_run(Dm, Cfg, Td),
                    xat_p21_audit2_regressions_run(Dm, Cfg, Td)
                ]
            )
    end.

%% Verify XAO linking does not collide tail-loop `_body` labels when a user also defines `read_body` (cold and warm cache builds).
% !caps: (!fs-rw !exec)
xat_p21_xao_body_labels(Cfg, Td) ->
    Linker = maps:get("linker", Cfg, nil),
    case (Linker =:= "") of
        true -> nil;
        false ->
            A = xat_put_file(
                Td,
                "body-name-defs.aln",
                ("(def read (n acc) (if (= n 0) acc (read (- n 1) (+ acc 1))))\n" ++ "(def read_body (n) (+ n 1))\n")
            ),
            B = xat_put_file(
                Td,
                "body-name-caller.aln",
                "(def run-body-name () (list (read 100000 0) (read_body 6)))\n"
            ),
            Manifest = xat_put_file(Td, "body-name.manifest", (A ++ "\n" ++ B ++ "\n")),
            Cache = xat_path_join(Td, "body-name-cache"),
            Cold = xat_path_join(Td, "body-name-cold"),
            Warm = xat_path_join(Td, "body-name-warm"),
            Cmd = [
                Linker,
                "--manifest",
                Manifest,
                "--compiler",
                maps:get("compiler", Cfg, nil),
                "--cache-dir",
                Cache,
                "--workers",
                "2",
                "--json"
            ],
            case xat_expect_ok_tokens(
                (Cmd ++ ["--out-elf", Cold]),
                ["\"user_misses\": 2"],
                "Phase21 XAO tail body labels cold build"
            ) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case xat_call_ok(Cold, "run-body-name", "(100000 7)", "Phase21 XAO tail body labels cold run") of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case xat_expect_ok_tokens(
                                (Cmd ++ ["--out-elf", Warm]),
                                ["\"user_hits\": 2"],
                                "Phase21 XAO tail body labels warm build"
                            ) of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    xat_call_ok(Warm, "run-body-name", "(100000 7)", "Phase21 XAO tail body labels warm run")
                            end
                    end
            end
    end.

%% Phase 21 lib/macros.aln CLI checks (16 standard macros + -O1/-O2/aarch64 parity + dead-helper pruning + newtype rejects), extracted from xat-p21-xao-and-lib-macros-run.
% local
% !caps: (!io !fs !exec)
xat_p21_lib_macros_cli_checks(Cli, Comp, Libd, Td, LibLp, LibVn, LibPrnOk, LibPrnDup, LibBad1, LibBad2, LibLp16, LibBad3, LibBad4, LibBad5, LibBad6) ->
    xat_checks(
        a__ok(
            Cli("--compiler", Comp, "--lib-dir", Libd, "--file", LibLp, "--run", "test-lib"),
            ("(10 20 10 10 5 14 (1 2) (ok . 20) (err . \"boom\") 9 (16 nil) 25 30 (21 nil))")(),
            "Phase21 lib/macros.aln -O1"
        ),
        a__ok(
            Cli("--compiler", Comp, "-O2", "--lib-dir", Libd, "--file", LibLp, "--run", "test-lib"),
            ("(10 20 10 10 5 14 (1 2) (ok . 20) (err . \"boom\") 9 (16 nil) 25 30 (21 nil))")(),
            "Phase21 lib/macros.aln -O2"
        ),
        begin
            Me = sys_exec([Cli, "--compiler", Comp, "--lib-dir", Libd, "--macroexpand", "--file", LibLp], ""),
            Mrc = al_nth(0, Me),
            Mout = al_nth(1, Me),
            case (not (Mrc =:= 0)) of
                true -> ("Phase21 --macroexpand failed: " ++ al_nth(2, Me));
                false -> case (string_find(Mout, "test-lib", 0) < 0) of
                    true -> "Phase21 --macroexpand missing test-lib";
                    false -> case (string_find(Mout, "macros/valid-sym-p", 0) >= 0) of
                        true -> "Phase21 dead macro helper macros/valid-sym-p not pruned";
                        false -> nil
                    end
                end
            end
        end,
        a__ok(
            Cli("--compiler", Comp, "--lib-dir", Libd, "--verify-native", "--file", LibVn),
            ("VERIFIED-NATIVE")(),
            "Phase21 (import macros) passes --verify-native after dead-helper pruning"
        ),
        a__ok(
            Cli("--compiler", Comp, "--file", LibPrnOk, "--run", "test-live"),
            ("(41 6 7)")(),
            "Phase21 shared runtime+macro private helper kept"
        ),
        begin
            Pe = sys_exec([Cli, "--compiler", Comp, "--macroexpand", "--file", LibPrnOk], ""),
            Pout = al_nth(1, Pe),
            case (not (al_nth(0, Pe) =:= 0)) of
                true -> "Phase21 prune --macroexpand failed";
                false -> case (string_find(Pout, "shared-h", 0) < 0) of
                    true -> "Phase21 shared-h unexpectedly pruned";
                    false -> case (string_find(Pout, "dead-mh", 0) >= 0) of
                        true -> "Phase21 dead-mh not pruned";
                        false -> nil
                    end
                end
            end
        end,
        begin
            De = sys_exec([Cli, "--compiler", Comp, "--macroexpand", "--file", LibPrnDup], ""),
            Dout = al_nth(1, De),
            case (not (al_nth(0, De) =:= 0)) of
                true -> "Phase21 dup --macroexpand failed";
                false -> case ((string_find(Dout, "(+ x 1)", 0) < 0) orelse (string_find(Dout, "(+ x 2)", 0) < 0)) of
                    true -> "Phase21 duplicate private macro helper masked by pruning";
                    false -> nil
                end
            end
        end,
        a__fail(
            Cli("--compiler", Comp, "--lib-dir", Libd, "--file", LibBad1, "--run", "f"),
            ("valid variable symbol")(),
            "Phase21 lib/macros.aln rejects !x binder"
        ),
        a__fail(
            Cli("--compiler", Comp, "--lib-dir", Libd, "--file", LibBad2, "--run", "f"),
            ("valid variable symbol")(),
            "Phase21 lib/macros.aln rejects m/x binder"
        ),
        a__ok(
            Cli("--compiler", Comp, "--lib-dir", Libd, "--file", LibLp16, "--run", "test-lib16"),
            ("(t 42 3.5 \"hi\" 20 150 \"stop\" 10 42 t 19 21 25 8 123 7 9)")(),
            "Phase21 lib/macros.aln newtype/let-result/let-some/do-with -O1"
        ),
        a__ok(
            Cli("--compiler", Comp, "-O2", "--lib-dir", Libd, "--file", LibLp16, "--run", "test-lib16"),
            ("(t 42 3.5 \"hi\" 20 150 \"stop\" 10 42 t 19 21 25 8 123 7 9)")(),
            "Phase21 lib/macros.aln newtype/let-result/let-some/do-with -O2"
        ),
        case (xat_which("qemu-aarch64") =:= "") of
            true -> xat_skip("qemu-aarch64", "Phase21 lib/macros.aln aarch64", Td);
            false ->
                xat_expect_ok_tokens(
                    [
                        Cli,
                        "--compiler",
                        Comp,
                        "--target",
                        "aarch64-linux",
                        "--lib-dir",
                        Libd,
                        "--file",
                        LibLp16,
                        "--run",
                        "test-lib16"
                    ],
                    ["(t 42 3.5 \"hi\" 20 150 \"stop\" 10 42 t 19 21 25 8 123 7 9)"],
                    "Phase21 lib/macros.aln newtype/let-result/let-some/do-with aarch64"
                )
        end,
        a__fail(
            Cli("--compiler", Comp, "--lib-dir", Libd, "--file", LibBad3, "--run", "main"),
            ("Type error")(),
            "Phase21 newtype rejects raw i64 for nominal wrapper"
        ),
        a__fail(
            Cli("--compiler", Comp, "--lib-dir", Libd, "--file", LibBad4, "--run", "main"),
            ("invalid field name p")(),
            "Phase21 newtype rejects reserved field p"
        ),
        a__fail(
            Cli("--compiler", Comp, "--lib-dir", Libd, "--file", LibBad5, "--run", "main"),
            ("invalid field name _")(),
            "Phase21 newtype rejects reserved field _"
        ),
        a__fail(
            Cli("--compiler", Comp, "--lib-dir", Libd, "--file", LibBad6, "--run", "main"),
            ("duplicate type parameter")(),
            "Phase21 newtype rejects duplicate type parameter"
        )
    ).

%% Phase 21 XAO cross-file macro cache/invalidation/tamper-recovery/dup-defmacro checks, extracted from xat-p21-xao-and-lib-macros-run.
% local
% !caps: (!io !fs !exec)
xat_p21_xao_linker_checks(Linker, Comp, Xm, Xelf, Xcache, Xdm, XelfD, XfMac, XfHlp) ->
    case xat_expect_ok_tokens(
        [
            Linker,
            "--manifest",
            Xm,
            "--out-elf",
            Xelf,
            "--compiler",
            Comp,
            "--cache-dir",
            Xcache,
            "--workers",
            "2"
        ],
        ["Built "],
        "Phase21 XAO cross-file macro cold build"
    ) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xat_call_ok(Xelf, "main", "42", "Phase21 XAO cross-file macro run 1") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    begin
                        _U1 = write_file(
                            XfMac,
                            "(defmacro xmac-addk (x) `(+ ,x 20))\n(defmacro xmac-w2 (x) (list 'xmac-addk (list '* x 2)))\n"
                        ),
                        case xat_expect_ok_tokens(
                            [
                                Linker,
                                "--manifest",
                                Xm,
                                "--out-elf",
                                Xelf,
                                "--compiler",
                                Comp,
                                "--cache-dir",
                                Xcache,
                                "--workers",
                                "2"
                            ],
                            ["Built "],
                            "Phase21 XAO macro-edit invalidation build"
                        ) of
                            AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                            _ ->
                                case xat_call_ok(Xelf, "main", "52", "Phase21 XAO macro-edit invalidation run") of
                                    AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                    _ ->
                                        begin
                                            _U2 = write_file(XfHlp, "(def xmac-base () 20)\n"),
                                            case xat_expect_ok_tokens(
                                                [
                                                    Linker,
                                                    "--manifest",
                                                    Xm,
                                                    "--out-elf",
                                                    Xelf,
                                                    "--compiler",
                                                    Comp,
                                                    "--cache-dir",
                                                    Xcache,
                                                    "--workers",
                                                    "2",
                                                    "--json"
                                                ],
                                                ["\"user_hits\": 2", "\"user_misses\": 1"],
                                                "Phase21 XAO non-macro edit preserves macro cache hits"
                                            ) of
                                                AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                                _ ->
                                                    case xat_call_ok(Xelf, "main", "60", "Phase21 XAO non-macro edit run") of
                                                        AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                        _ ->
                                                            begin
                                                                _Tmp = sys_exec(
                                                                    [
                                                                        "/bin/sh",
                                                                        "-c",
                                                                        "rm -f \"$1\"/_plan_v2.bin \"$1\"/_plan_v2.bin.mac && for f in \"$1\"/xme_*.xme; do printf 'CORRUPT' > \"$f\"; done",
                                                                        "_",
                                                                        Xcache
                                                                    ],
                                                                    ""
                                                                ),
                                                                case xat_expect_ok_tokens(
                                                                    [
                                                                        Linker,
                                                                        "--manifest",
                                                                        Xm,
                                                                        "--out-elf",
                                                                        Xelf,
                                                                        "--compiler",
                                                                        Comp,
                                                                        "--cache-dir",
                                                                        Xcache,
                                                                        "--workers",
                                                                        "2"
                                                                    ],
                                                                    ["Built "],
                                                                    "Phase21 XAO tampered .xme recovery build"
                                                                ) of
                                                                    AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                                    _ ->
                                                                        xat_first_err(
                                                                            [
                                                                                xat_call_ok(Xelf, "main", "60", "Phase21 XAO tampered .xme recovery run"),
                                                                                xat_expect_fail_tokens(
                                                                                    [
                                                                                        Linker,
                                                                                        "--manifest",
                                                                                        Xdm,
                                                                                        "--out-elf",
                                                                                        XelfD,
                                                                                        "--compiler",
                                                                                        Comp,
                                                                                        "--cache-dir",
                                                                                        Xcache,
                                                                                        "--workers",
                                                                                        "2"
                                                                                    ],
                                                                                    ["Duplicate defmacro"],
                                                                                    "Phase21 XAO duplicate cross-file defmacro rejected"
                                                                                )
                                                                            ]
                                                                        )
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

%% Verify standard `lib/macros.aln` (16 macros), dead macro-helper pruning, `--verify-native`, and cross-file XAO macro caching/invalidation/tamper recovery.
% !caps: (!io !fs-rw !exec)
xat_p21_xao_and_lib_macros_run(Cfg, Td) ->
    Comp = maps:get("compiler", Cfg, nil),
    Cli = maps:get("cli", Cfg, nil),
    Linker = maps:get("linker", Cfg, nil),
    Dir = maps:get("dir", Cfg, nil),
    Libd = case (Dir =:= "src") of
        true -> "lib";
        false -> xat_path_join(Dir, "../lib")
    end,
    Xdir = xat_path_join(Td, "p21_xao_mac"),
    Xcache = xat_path_join(Td, "p21_xao_cache"),
    Xm = xat_path_join(Xdir, "m.manifest"),
    Xelf = xat_path_join(Xdir, "out_elf"),
    Xdm = xat_path_join(Xdir, "dup.manifest"),
    XelfD = xat_path_join(Xdir, "dup_elf"),
    _Mk = sys_exec(
        ["/bin/sh", "-c", "mkdir -p \"$1\" \"$2\" && chmod 700 \"$1\" \"$2\"", "_", Xdir, Xcache],
        ""
    ),
    LibLp = xat_put_file(
        Td,
        "p21_lib_macros.aln",
        ("(import macros)\n" ++ "(def test-lib ()\n" ++ "  (let* ((a (when t 1 10))\n" ++ "         (b (unless nil 20))\n" ++ "         (c (if-let (v (+ 2 3)) (* v 2) 0))\n" ++ "         (c2 (if-let (bind 10) bind 0))\n" ++ "         (d (when-let (v 4) (+ v 1)))\n" ++ "         (e (-> 3 (+ 4) (* 2)))\n" ++ "         (f (doto (list 1 2) (car)))\n" ++ "         (g (let-ok ((x (cons 'ok 7)) (y (cons 'ok (+ x 3)))) (cons 'ok (* y 2))))\n" ++ "         (g2 (let ((t nil)) (let-ok ((x (cons 'err \"boom\"))) x)))\n" ++ "         (h (cond-let (v nil 99) (v 8 (+ v 1)) (else 0)))\n" ++ "         (i (list (some-> 5 (+ 3) (* 2)) (some-> nil (+ 3))))\n" ++ "         (j (as-> 2 v (+ v 3) (* v v)))\n" ++ "         (k (cond-> 10 t (+ 5) nil (* 99) t (* 2)))\n" ++ "         (l (list (and-let* ((x 3) (y (+ x 4))) (* x y)) (and-let* ((x nil) (y (error \"no\"))) y))))\n" ++ "    (list a b c c2 d e f g g2 h i j k l)))\n")
    ),
    LibVn = xat_put_file(
        Td,
        "p21_lib_vn.aln",
        ("(import macros)\n" ++ "(def inc-pos ((x i64)) -> i64\n" ++ "  (requires (and (>= x 0) (<= x 1000)))\n" ++ "  (ensures (> result 0))\n" ++ "  (if (>= x 0) (-> x (+ 1)) 1))\n")
    ),
    LibPrnOk = xat_put_file(
        Td,
        "p21_prune_live.aln",
        ("(def- shared-h (x) (+ x 1))\n" ++ "(def- dead-mh (x) (+ x 2))\n" ++ "(defmacro m-use (a) `(list ,(shared-h a) ,(dead-mh a)))\n" ++ "(def test-live () (cons (shared-h 40) (m-use 5)))\n")
    ),
    LibPrnDup = xat_put_file(
        Td,
        "p21_prune_dup.aln",
        ("(def- dup-h (x) (+ x 1))\n" ++ "(def- dup-h (x) (+ x 2))\n" ++ "(defmacro m-dup (a) (dup-h a))\n" ++ "(def test-dup () (m-dup 5))\n")
    ),
    LibBad1 = xat_put_file(Td, "p21_lib_bad_cap.aln", "(import macros)\n(def f () (if-let (!x 1) !x 0))\n"),
    LibBad2 = xat_put_file(
        Td,
        "p21_lib_bad_qual.aln",
        "(import macros)\n(def f () (if-let (macros/when 1) 1 0))\n"
    ),
    LibLp16 = xat_put_file(
        Td,
        "p21_lib_macros16.aln",
        ("(import macros)\n" ++ "(import result)\n" ++ "(newtype UserId i64)\n" ++ "(newtype Price f64 amount)\n" ++ "(newtype (Tagged a) a)\n" ++ "(newtype Scores (vec i64))\n" ++ "(data MyRes (MOk (v i64)) (MErr (e str)))\n" ++ "(data MyOpt (MSome (v i64)) MNone)\n" ++ "(def add-uid ((u UserId) (d i64)) -> UserId (make-userid (+ (userid-val u) d)))\n" ++ "(def test-lib16 ()\n" ++ "  (let* ((u (add-uid (make-userid 40) 2))\n" ++ "         (p (make-price 3.5))\n" ++ "         (tg (make-tagged \"hi\"))\n" ++ "         (sc (make-scores (vec 10 20)))\n" ++ "         (r-ok (let-result ((a (Ok 10)) (b (Ok (+ a 5)))) (Ok (* a b))))\n" ++ "         (r-err (let-result ((a (Ok 10)) (_ (Err \"stop\")) (b (error \"never\"))) (Ok b)))\n" ++ "         (r-cust (let-result (MOk MErr) ((a (MOk 3)) (b (MOk (+ a 4)))) (MOk (+ a b))))\n" ++ "         (o-ok (let-some ((a (Some 6)) (b (Some (+ a 1)))) (Some (* a b))))\n" ++ "         (o-no (let-some ((a (Some 6)) (_ (None)) (b (error \"never\"))) (Some b)))\n" ++ "         (o-cust (let-some (MSome MNone) ((a (MSome 9)) (b (MSome (+ a 1)))) (MSome (+ a b))))\n" ++ "         (d1 (do-with option-and-then ((a (Some 3)) (_ (Some 99)) (b (Some (+ a 4)))) (Some (* a b))))\n" ++ "         (d2 (let ((my-b option-and-then)) (do-with my-b ((my-b (Some 10)) (y (Some (+ my-b 5)))) (Some (+ my-b y)))))\n" ++ "         (d3 (do-with (lambda (o k) (option-and-then o k)) ((x (Some 7))) (Some (+ x 1))))\n" ++ "         (d4 (do-with (lambda (o k) (error \"not-called\")) () (Some 123)))\n" ++ "         (r-under (let ((_ 90)) (let-result ((_ (Ok 0)) (next (Ok (+ _ 7)))) (Ok (+ _ next)))))\n" ++ "         (o-under (let ((_ 91)) (let-some (MSome MNone) ((_ (MSome 4)) (next (MSome (+ _ 1)))) (MSome (+ _ next))))))\n" ++ "    (list (userid-p u) (userid-val u) (price-amount p) (tagged-val tg) (at (scores-val sc) 1)\n" ++ "          (result-unwrap-or r-ok 0) (match r-err ((Ok _) \"ok\") ((Err e) e))\n" ++ "          (match r-cust ((MOk v) v) ((MErr _) 0))\n" ++ "          (option-unwrap-or o-ok 0) (none-p o-no) (match o-cust ((MSome v) v) (MNone 0))\n" ++ "          (option-unwrap-or d1 0) (option-unwrap-or d2 0) (option-unwrap-or d3 0) (option-unwrap-or d4 0)\n" ++ "          (ok-val r-under) (match o-under ((MSome v) v) (MNone 0)))))\n")
    ),
    LibBad3 = xat_put_file(
        Td,
        "p21_lib_bad_nt_nom.aln",
        "(import macros)\n(newtype U i64)\n(def f ((u U)) -> i64 (u-val u))\n(def main () (f 42))\n"
    ),
    LibBad4 = xat_put_file(Td, "p21_lib_bad_nt_fldp.aln", "(import macros)\n(newtype U i64 p)\n(def main () 0)\n"),
    LibBad5 = xat_put_file(Td, "p21_lib_bad_nt_fldu.aln", "(import macros)\n(newtype U i64 _)\n(def main () 0)\n"),
    LibBad6 = xat_put_file(
        Td,
        "p21_lib_bad_nt_duptp.aln",
        "(import macros)\n(newtype (Bad a a) a)\n(def main () 0)\n"
    ),
    XfMac = xat_put_file(
        Xdir,
        "macros.aln",
        "(defmacro xmac-addk (x) `(+ ,x 10))\n(defmacro xmac-w2 (x) (list 'xmac-addk (list '* x 2)))\n"
    ),
    XfHlp = xat_put_file(Xdir, "helper.aln", "(def xmac-base () 16)\n"),
    XfMain = xat_put_file(Xdir, "main.aln", "(def main () (xmac-w2 (xmac-base)))\n"),
    _Wm = write_file(Xm, (XfMac ++ "\n" ++ XfHlp ++ "\n" ++ XfMain ++ "\n")),
    XfD1 = xat_put_file(Xdir, "dup1.aln", "(defmacro xmac-dup (x) x)\n"),
    XfD2 = xat_put_file(Xdir, "dup2.aln", "(defmacro xmac-dup (x) x)\n(def main () (xmac-dup 1))\n"),
    _Wdm = write_file(Xdm, (XfD1 ++ "\n" ++ XfD2 ++ "\n")),
    xat_first_err(
        [
            case (Cli =:= "") of
                true -> nil;
                false ->
                    xat_p21_lib_macros_cli_checks(
                        Cli,
                        Comp,
                        Libd,
                        Td,
                        LibLp,
                        LibVn,
                        LibPrnOk,
                        LibPrnDup,
                        LibBad1,
                        LibBad2,
                        LibLp16,
                        LibBad3,
                        LibBad4,
                        LibBad5,
                        LibBad6
                    )
            end,
            case (Linker =:= "") of
                true -> nil;
                false -> xat_p21_xao_linker_checks(Linker, Comp, Xm, Xelf, Xcache, Xdm, XelfD, XfMac, XfHlp)
            end
        ]
    ).

%% Verify Phase 21 round-1 adversarial macro/XAO regressions (10^15 gensym hygiene, vec internal-sym ban, private helper/module macro isolation, type-ns).
% !caps: (!fs !net !exec)
xat_p21_audit_regressions_run(Dm, Cfg, Td) ->
    Comp = maps:get("compiler", Cfg, nil),
    Linker = maps:get("linker", Cfg, nil),
    Lc1Bin = xat_path_join(Td, "p21_lc1_bin"),
    Lc3Out = xat_path_join(Td, "p21_lc3_out"),
    Adir = xat_path_join(Td, "p21_xao_audit"),
    Acache = xat_path_join(Td, "p21_xao_audit_cache"),
    AMan = xat_path_join(Adir, "ok.manifest"),
    AElf = xat_path_join(Adir, "ok_elf"),
    PMan = xat_path_join(Adir, "priv.manifest"),
    PElf = xat_path_join(Adir, "priv_elf"),
    GMan = xat_path_join(Adir, "mg.manifest"),
    GElf = xat_path_join(Adir, "mg_elf"),
    TMan = xat_path_join(Adir, "ty.manifest"),
    TElf = xat_path_join(Adir, "ty_elf"),
    CbMan = xat_path_join(Adir, "cb.manifest"),
    CbElf = xat_path_join(Adir, "cb_elf"),
    PmMan = xat_path_join(Adir, "pm.manifest"),
    PmElf = xat_path_join(Adir, "pm_elf"),
    _Mk = sys_exec(
        ["/bin/sh", "-c", "mkdir -p \"$1\" \"$2\" && chmod 700 \"$1\" \"$2\"", "_", Adir, Acache],
        ""
    ),
    Lc1 = xat_put_file(
        Td,
        "p21_lc1.aln",
        ("(defmacro my-mac (x) `(let ((tmp# 99)) ,x))\n" ++ "(def test () (let ((__mg_999999999999999_a 0) (__mg_1000000000000000_tmp 42)) (my-mac __mg_1000000000000000_tmp)))\n")
    ),
    Lc3a = xat_put_file(
        Td,
        "p21_lc3a.aln",
        "(defmacro m () (vec (sym \"__xa_mod_top\") 'foo 1))\n(def test () (m))\n"
    ),
    Lc3b = xat_put_file(
        Td,
        "p21_lc3b.aln",
        "(defmacro m () (vec (sym \"__xa_vec_lit\")))\n(def test () (m))\n"
    ),
    AU0 = xat_put_file(
        Adir,
        "u0.aln",
        ("(module M (export car) (def car (x) x))\n(import M)\n" ++ "(def- h (x) (+ x 1))\n" ++ "(defmacro m-priv-iso (x) (h x))\n" ++ "(defmacro foo () 42)\n" ++ "(struct cfg v)\n" ++ "(defmacro get-v (x) (cfg-v (make-cfg x)))\n" ++ "(struct Inner (x i64))\n" ++ "(data Opt (Some v) (None))\n")
    ),
    AU1 = xat_put_file(
        Adir,
        "u1.aln",
        ("(struct Outer (a i64) (in Inner))\n" ++ "(def id-pt ((p Inner)) -> Inner p)\n" ++ "(def unwrap (x) (match x ((Some v) v) (None 0)))\n" ++ "(defmacro first-of (xs) (car xs))\n" ++ "(defmacro calc-h3 (v) (+ (outer-a (make-outer v (id-pt (make-inner 1)))) (unwrap (Some 2)) (unwrap (None))))\n")
    ),
    AU2 = xat_put_file(
        Adir,
        "u2.aln",
        ("(def- h (x) (+ x 999))\n" ++ "(def foo () 99)\n" ++ "(def cfg () 1)\n" ++ "(def main () (list (m-priv-iso 41) (foo) (get-v 7) (first-of (42 99)) (calc-h3 39)))\n")
    ),
    _Wam = write_file(AMan, (AU0 ++ "\n" ++ AU1 ++ "\n" ++ AU2 ++ "\n")),
    PU0 = xat_put_file(
        Adir,
        "priv0.aln",
        "(module Sec (export pub-mac) (def- secret () 1337) (defmacro priv-mac () 1337) (defmacro pub-mac () (secret)) (def pub () (priv-mac)))\n"
    ),
    PU1 = xat_put_file(
        Adir,
        "priv1.aln",
        "(defmacro steal () (list (sym \"sec/priv-mac\")))\n(def main () (steal))\n"
    ),
    _Wpm = write_file(PMan, (PU0 ++ "\n" ++ PU1 ++ "\n")),
    GU0 = xat_put_file(
        Adir,
        "mg0.aln",
        ("(defmacro def-const (n v) `(defmacro ,n () ,v))\n(def-const ans 42)\n" ++ "(def- add-helper (x k) `(+ ,x ,k))\n" ++ "(defmacro def-adder (name k) `(defmacro ,name (x) (add-helper x ,k)))\n" ++ "(module ModM (export pub-mac) (defmacro priv-mac (x) `(+ ,x 1)) (defmacro pub-mac (x) (priv-mac x)))\n" ++ "(def- pos-ok (v) (> v 0))\n" ++ "(def check-pos ((v i64 (pos-ok v))) -> (i64 (pos-ok result)) v)\n" ++ "(defmacro use-ref (v) (check-pos v))\n")
    ),
    GU1 = xat_put_file(
        Adir,
        "mg1.aln",
        "(def-adder add5 5)\n(def main () (list (ans) (add5 37) (modm/pub-mac 41) (use-ref 7)))\n"
    ),
    _Wgm = write_file(GMan, (GU0 ++ "\n" ++ GU1 ++ "\n")),
    TU0 = xat_put_file(
        Adir,
        "ty0.aln",
        ("(def helper (x) (+ x 1))\n(defmacro m-pub-iso (x) (helper x))\n" ++ "(struct cfg2 v)\n(def unbox-cfg2 ((c cfg2)) (cfg2-v c))\n(defmacro get-v2 (x) (unbox-cfg2 (make-cfg2 x)))\n" ++ "(struct Box (my-mac i64))\n(defmacro my-mac (x) (box-my-mac (make-box x)))\n" ++ "(struct Point (x i64) (y i64))\n(defmacro get-px (a b) (point-x (make-point a b)))\n")
    ),
    TU1 = xat_put_file(Adir, "ty1.aln", "(def other-fn () 1)\n"),
    TU2 = xat_put_file(
        Adir,
        "ty2.aln",
        ("(def- helper (x) (+ x 999))\n(def cfg2 () (other-fn))\n(def x () (other-fn))\n" ++ "(def main () (list (m-pub-iso 41) (get-v2 7) (my-mac 42) (get-px 9 10)))\n")
    ),
    _Wtm = write_file(TMan, (TU0 ++ "\n" ++ TU1 ++ "\n" ++ TU2 ++ "\n")),
    CbU0 = xat_put_file(
        Adir,
        "cb0.aln",
        ("(struct Inner2 (x i64))\n" ++ "(def cb-helper (x) (+ x 1))\n" ++ "(def mk-empty () -> (vec (vec Inner2)) (vec))\n" ++ "(def main () (list (cb-mac 41) (cb-empty-len)))\n")
    ),
    CbU1 = xat_put_file(
        Adir,
        "cb1.aln",
        ("(defmacro cb-mac (x) (cb-helper x))\n" ++ "(defmacro cb-empty-len () (len (mk-empty)))\n")
    ),
    _Wcbm = write_file(CbMan, (CbU0 ++ "\n" ++ CbU1 ++ "\n")),
    PmU0 = xat_put_file(
        Adir,
        "pm0.aln",
        "(module SecM (export def-a) (def- secret (x) (+ x 1337)) (defmacro def-a (n) `(defmacro ,n (x) (secret x))))\n"
    ),
    PmU1 = xat_put_file(Adir, "pm1.aln", "(defmacro steal () (secm/secret 0))\n(def main () (steal))\n"),
    _Wpmm = write_file(PmMan, (PmU0 ++ "\n" ++ PmU1 ++ "\n")),
    xat_first_err(
        [
            case xat_dm_compile_elf(Dm, Comp, Lc1, Lc1Bin, nil, "Phase21 Lean C1 10^15 hygiene compile") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xat_call_ok(Lc1Bin, "test", "42", "Phase21 Lean C1 10^15 hygiene run")
            end,
            xat_dm_expect_fail_tokens(
                Dm,
                Comp,
                Lc3a,
                Lc3Out,
                nil,
                ["internal symbol"],
                "Phase21 Lean C3a reject vec __xa_mod_top"
            ),
            xat_dm_expect_fail_tokens(
                Dm,
                Comp,
                Lc3b,
                Lc3Out,
                nil,
                ["internal symbol"],
                "Phase21 Lean C3b reject vec __xa_vec_lit"
            ),
            case (Linker =:= "") of
                true -> nil;
                false ->
                    xat_checks(
                        case xat_expect_ok_tokens(
                            [
                                Linker,
                                "--manifest",
                                AMan,
                                "--out-elf",
                                AElf,
                                "--compiler",
                                Comp,
                                "--cache-dir",
                                Acache,
                                "--workers",
                                "2"
                            ],
                            ["Built "],
                            "Phase21 XAO C1+C2+C3+H3 audit build"
                        ) of
                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                            _ ->
                                xat_call_ok(AElf, "main", "(42 42 7 42 41)", "Phase21 XAO C1+C2+C3+H3 audit run")
                        end,
                        a__fail(
                            Linker("--manifest", PMan, "--out-elf", PElf, "--compiler", Comp, "--cache-dir", Acache, "--workers", "2"),
                            ("Unbound variable")("sec/priv-mac"),
                            "Phase21 XAO H2 private module macro blocked"
                        ),
                        case xat_expect_ok_tokens(
                            [
                                Linker,
                                "--manifest",
                                GMan,
                                "--out-elf",
                                GElf,
                                "--compiler",
                                Comp,
                                "--cache-dir",
                                Acache,
                                "--workers",
                                "2"
                            ],
                            ["Built "],
                            "Phase21 XAO C1+H2+M1 macgen+priv-mod-mac build"
                        ) of
                            AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                            _ ->
                                xat_call_ok(GElf, "main", "(42 42 42 7)", "Phase21 XAO C1+H2+M1 run")
                        end,
                        case xat_expect_ok_tokens(
                            [
                                Linker,
                                "--manifest",
                                TMan,
                                "--out-elf",
                                TElf,
                                "--compiler",
                                Comp,
                                "--cache-dir",
                                Acache,
                                "--workers",
                                "2"
                            ],
                            ["Built "],
                            "Phase21 XAO C2+H1 pub-def+type-ns build"
                        ) of
                            AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                            _ ->
                                xat_call_ok(TElf, "main", "(42 7 42 9)", "Phase21 XAO C2+H1 run")
                        end,
                        case xat_expect_ok_tokens(
                            [
                                Linker,
                                "--manifest",
                                CbMan,
                                "--out-elf",
                                CbElf,
                                "--compiler",
                                Comp,
                                "--cache-dir",
                                Acache,
                                "--workers",
                                "2"
                            ],
                            ["Built "],
                            "Phase21 XAO unit0-cb+nested-ret build"
                        ) of
                            AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                            _ ->
                                xat_call_ok(CbElf, "main", "(42 0)", "Phase21 XAO unit0-cb+nested-ret run")
                        end,
                        a__fail(
                            Linker("--manifest", PmMan, "--out-elf", PmElf, "--compiler", Comp, "--cache-dir", Acache, "--workers", "2"),
                            ("Unbound")("secm/secret"),
                            "Phase21 XAO module-private alias blocked"
                        )
                    )
            end
        ]
    ).

%% Verify Phase 21 round-2 adversarial macro/XAO regressions (contracted helper retention, nested generic return, `$t:` collision, `__xam_` ban, colon injection).
% !caps: (!fs !net !exec)
xat_p21_audit2_regressions_run(Dm, Cfg, Td) ->
    Comp = maps:get("compiler", Cfg, nil),
    Cli = maps:get("cli", Cfg, nil),
    Linker = maps:get("linker", Cfg, nil),
    D2 = xat_path_join(Td, "p21_a2"),
    C2 = xat_path_join(Td, "p21_a2_cache"),
    BNgen = xat_path_join(D2, "nested_gen_bin"),
    BTcol = xat_path_join(D2, "t_collision_bin"),
    BXamp = xat_path_join(D2, "xam_push_bin"),
    CiM = xat_path_join(D2, "ci.manifest"),
    CiE = xat_path_join(D2, "ci_elf"),
    HjM = xat_path_join(D2, "hj.manifest"),
    HjE = xat_path_join(D2, "hj_elf"),
    UbM = xat_path_join(D2, "ub.manifest"),
    UbE = xat_path_join(D2, "ub_elf"),
    MhM1 = xat_path_join(D2, "mh1.manifest"),
    MhE1 = xat_path_join(D2, "mh1_elf"),
    MhM2 = xat_path_join(D2, "mh2.manifest"),
    MhE2 = xat_path_join(D2, "mh2_elf"),
    PmhM = xat_path_join(D2, "pmh.manifest"),
    PmhE = xat_path_join(D2, "pmh_elf"),
    _Mk = sys_exec(["/bin/sh", "-c", "mkdir -p \"$1\" \"$2\" && chmod 700 \"$1\" \"$2\"", "_", D2, C2], ""),
    FBadc = xat_put_file(
        D2,
        "bad_contract.aln",
        ("(def- bad ((x i64)) -> i64 (requires (and (>= x 0) (<= x 100))) (ensures (> result x)) (- x 1))\n" ++ "(defmacro m () (bad 5))\n" ++ "(def main () -> i64 (ensures (= result 4)) (m))\n")
    ),
    FBadr = xat_put_file(
        D2,
        "bad_ref.aln",
        ("(def- badref ((x i64)) -> (i64 (> result x)) (requires (and (>= x 0) (<= x 100))) (- x 1))\n" ++ "(defmacro m () (badref 5))\n" ++ "(def main () -> i64 (ensures (= result 4)) (m))\n")
    ),
    FBadlr = xat_put_file(
        D2,
        "bad_list_ref.aln",
        ("(def- bad ((x i64)) -> (list (= x 999)) (list x))\n" ++ "(defmacro m () (car (bad 5)))\n" ++ "(def main () -> i64 (ensures (= result 5)) (m))\n")
    ),
    FNgen = xat_put_file(
        D2,
        "nested_gen.aln",
        ("(struct (inner a) (w a))\n" ++ "(struct (box a) (v a))\n" ++ "(def- h ((x any)) -> (box (inner i64)) (make-box x))\n" ++ "(defmacro m () (box-v (h 42)))\n" ++ "(def main () (m))\n")
    ),
    FTcol = xat_put_file(
        D2,
        "t_collision.aln",
        ("(struct foo (x i64))\n" ++ "(def $t:foo (x) (+ x 1))\n" ++ "(defmacro $t:foo-m (x) `(+ ,x 2))\n" ++ "(struct bar (f foo))\n" ++ "(defmacro use-bar (v) (foo-x (bar-f (make-bar (make-foo v)))))\n" ++ "(def main () (list (use-bar 40) ($t:foo 1) ($t:foo-m 2)))\n")
    ),
    FXamp = xat_put_file(D2, "xam_push.aln", ("(defmacro m () '__xam_push_vec)\n" ++ "(def main () (m))\n")),
    CiU0 = xat_put_file(D2, "ci0.aln", "(def- secret (x) (+ x 99))\n"),
    CiU1 = xat_put_file(
        D2,
        "ci1.aln",
        ("(defmacro mk-leak () (let ((_ '0:secret)) '(defmacro leak-m (y) (secret y))))\n" ++ "(mk-leak)\n(def main () (leak-m 5))\n")
    ),
    _Wcim = write_file(CiM, (CiU0 ++ "\n" ++ CiU1 ++ "\n")),
    HjU0 = xat_put_file(
        D2,
        "hj0.aln",
        "(def- helper (x) (+ x 1000))\n(defmacro gen0 () '(defmacro m0 (v) (helper v)))\n"
    ),
    HjU1 = xat_put_file(
        D2,
        "hj1.aln",
        "(def helper (x) (+ x 1))\n(defmacro gen1 () '(defmacro m1 (v) (helper v)))\n"
    ),
    HjU2 = xat_put_file(D2, "hj2.aln", "(gen1)\n(def main () (m1 5))\n"),
    _Whjm = write_file(HjM, (HjU0 ++ "\n" ++ HjU1 ++ "\n" ++ HjU2 ++ "\n")),
    UbU0 = xat_put_file(D2, "ub0.aln", "(def a () 1\n"),
    UbU1 = xat_put_file(D2, "ub1.aln", ") (def b () 2)\n(defmacro m () 1)\n(def main () (m))\n"),
    _Wubm = write_file(UbM, (UbU0 ++ "\n" ++ UbU1 ++ "\n")),
    MhU0 = xat_put_file(
        D2,
        "mh0.aln",
        ("(module M (export pub-m gen-priv)\n" ++ "  (defmacro priv-m (x) `(+ ,x 10))\n" ++ "  (def- helper (x) (priv-m x))\n" ++ "  (defmacro pub-m (x) (helper x))\n" ++ "  (defmacro gen-priv () '(defmacro m/secret-m (x) (+ x 99))))\n" ++ "(import M)\n(gen-priv)\n")
    ),
    MhU1 = xat_put_file(D2, "mh1.aln", "(def main () (m/pub-m 32))\n"),
    MhU2 = xat_put_file(D2, "mh2.aln", "(def main () (m/secret-m 1))\n"),
    _Wmhm1 = write_file(MhM1, (MhU0 ++ "\n" ++ MhU1 ++ "\n")),
    _Wmhm2 = write_file(MhM2, (MhU0 ++ "\n" ++ MhU2 ++ "\n")),
    PmhU0 = xat_put_file(
        D2,
        "pmh0.aln",
        ("(module mp (export pub-helper)\n" ++ "  (defmacro priv-mac (x) `(+ ,x 10))\n" ++ "  (def pub-helper (x) (priv-mac x)))\n")
    ),
    PmhU1 = xat_put_file(
        D2,
        "pmh1.aln",
        "(defmacro use-m (y) `(list ,(mp/pub-helper y)))\n(def main () (use-m 5))\n"
    ),
    _Wpmhm = write_file(PmhM, (PmhU0 ++ "\n" ++ PmhU1 ++ "\n")),
    xat_first_err(
        [
            case (Cli =:= "") of
                true -> nil;
                false ->
                    xat_checks(
                        a__fail(
                            Cli("--compiler", Comp, "--verify-native", "--file", FBadc),
                            ("Verification failed")(),
                            "Phase21 contracted macro helper NOT pruned (--verify-native)"
                        ),
                        a__fail(
                            Cli("--compiler", Comp, "--verify-native", "--file", FBadr),
                            ("Verification failed")(),
                            "Phase21 refined macro helper NOT pruned (--verify-native)"
                        ),
                        a__fail(
                            Cli("--compiler", Comp, "--verify-native", "--file", FBadlr),
                            ("Verification failed")(),
                            "Phase21 list-refined macro helper NOT pruned (--verify-native)"
                        )
                    )
            end,
            case xat_dm_compile_elf(Dm, Comp, FNgen, BNgen, nil, "Phase21 nested generic return type compile") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xat_call_ok(BNgen, "main", "42", "Phase21 nested generic return type run")
            end,
            case xat_dm_compile_elf(Dm, Comp, FTcol, BTcol, nil, "Phase21 $t: type/val separation compile") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    xat_call_ok(BTcol, "main", "(40 2 4)", "Phase21 $t: type/val separation run")
            end,
            xat_dm_expect_fail_tokens(
                Dm,
                Comp,
                FXamp,
                BXamp,
                nil,
                ["__xam_"],
                "Phase21 reject __xam_push_vec walker prefix"
            ),
            case (Linker =:= "") of
                true -> nil;
                false ->
                    xat_checks(
                        a__fail(
                            Linker("--manifest", CiM, "--out-elf", CiE, "--compiler", Comp, "--cache-dir", C2, "--workers", "2"),
                            ("Unbound")(),
                            "Phase21 XAO colon-injection blocked"
                        ),
                        case xat_expect_ok_tokens(
                            [
                                Linker,
                                "--manifest",
                                HjM,
                                "--out-elf",
                                HjE,
                                "--compiler",
                                Comp,
                                "--cache-dir",
                                C2,
                                "--workers",
                                "2"
                            ],
                            ["Built "],
                            "Phase21 XAO public-wins mg-alias build"
                        ) of
                            AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                            _ ->
                                xat_call_ok(HjE, "main", "6", "Phase21 XAO public helper not hijacked by private")
                        end,
                        a__fail(
                            Linker("--manifest", UbM, "--out-elf", UbE, "--compiler", Comp, "--cache-dir", C2, "--workers", "2"),
                            ("Unclosed")(),
                            "Phase21 XAO unbalanced unit paren rejected"
                        ),
                        case xat_expect_ok_tokens(
                            [
                                Linker,
                                "--manifest",
                                MhM1,
                                "--out-elf",
                                MhE1,
                                "--compiler",
                                Comp,
                                "--cache-dir",
                                C2,
                                "--workers",
                                "2"
                            ],
                            ["Built "],
                            "Phase21 XAO mod-helper calling priv-mac build"
                        ) of
                            AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                            _ ->
                                xat_call_ok(MhE1, "main", "42", "Phase21 XAO mod-helper calling priv-mac run")
                        end,
                        a__fail(
                            Linker("--manifest", MhM2, "--out-elf", MhE2, "--compiler", Comp, "--cache-dir", C2, "--workers", "2"),
                            ("Unbound")(),
                            "Phase21 XAO generated unexported mod-mac blocked"
                        ),
                        case xat_expect_ok_tokens(
                            [
                                Linker,
                                "--manifest",
                                PmhM,
                                "--out-elf",
                                PmhE,
                                "--compiler",
                                Comp,
                                "--cache-dir",
                                C2,
                                "--workers",
                                "2"
                            ],
                            ["Built "],
                            "Phase21 XAO helper-only mod priv-mac build"
                        ) of
                            AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                            _ ->
                                xat_call_ok(PmhE, "main", "(15)", "Phase21 XAO helper-only mod priv-mac run")
                        end
                    )
            end
        ]
    ).

%% Execute Phase 21 checks covering deterministic `map-keys`, sandbox fuel/memory metering, 100k-key scaling, shadowing, `->>`, formatter CLI, `defmacro`, and hash seeding.
% !caps: (!io !fs !net !exec)
xat_run_phase21_body(Dm, Cfg, Td) ->
    Comp = maps:get("compiler", Cfg, nil),
    EvalBin = maps:get("eval", Cfg, nil),
    Lp = xat_put_file(Td, "p21_a.aln", xat_p21_src()),
    Bp1 = xat_path_join(Td, "p21_a_o1"),
    Bp2 = xat_path_join(Td, "p21_a_o2"),
    case xat_first_err(
        [
            xat_dm_compile_elf(Dm, Comp, Lp, Bp1, nil, "Phase21 -O1"),
            xat_dm_compile_elf(Dm, Comp, Lp, Bp2, true, "Phase21 -O2")
        ]
    ) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xat_first_err(
                [
                    xat_p19_run_calls(Comp, Bp1, Bp2, Lp, xat_p21_calls()),
                    xat_p21_repeat(Bp1, xat_p21_calls(), 3),
                    case (EvalBin =:= "") of
                        true -> nil;
                        false -> xat_p21_eval_calls(EvalBin, Lp, xat_p21_calls())
                    end,
                    xat_cmd_call_ok(
                        Comp,
                        "--jit-aln",
                        Lp,
                        "p21-sb",
                        "#(ok (-7 10 \"a\" \"b\" \"c\" q))",
                        "Phase21 sandbox map-keys order"
                    ),
                    xat_cmd_call_ok(Comp, "--jit-aln", Lp, "p21-fuel-len", "#(ok 300)", "Phase21 sandbox fuel baseline"),
                    xat_cmd_call_ok(
                        Comp,
                        "--jit-aln",
                        Lp,
                        "p21-fuel-keys",
                        "#(err \"Sandbox fuel limit exceeded\")",
                        "Phase21 sandbox map-keys sort is fuel-metered"
                    ),
                    xat_cmd_call_ok(
                        Comp,
                        "--jit-aln",
                        Lp,
                        "p21-mem-len",
                        "#(ok 300)",
                        "Phase21 sandbox memory baseline"
                    ),
                    xat_cmd_call_ok(
                        Comp,
                        "--jit-aln",
                        Lp,
                        "p21-mem-keys",
                        "#(err \"Sandbox memory limit exceeded\")",
                        "Phase21 sandbox map-keys sort is memory-metered"
                    ),
                    xat_cmd_call_ok("/usr/bin/timeout", "120", Bp1, "p21-big", "(100000 t t)", "Phase21 100k keys -O1"),
                    xat_cmd_call_ok("/usr/bin/timeout", "120", Bp2, "p21-big", "(100000 t t)", "Phase21 100k keys -O2"),
                    xat_cmd_call_ok(
                        Comp,
                        "--jit-aln",
                        Lp,
                        "p21-sb-shadow",
                        "#(ok (\"a\" \"b\" \"c\"))",
                        "Phase21 sandbox map-keys with user-shadowed reverse/get"
                    ),
                    xat_cmd_call_ok(
                        Comp,
                        "--jit-aln",
                        Lp,
                        "p21-fuel-sort",
                        "#(err \"Sandbox fuel limit exceeded\")",
                        "Phase21 sandbox sort charges fuel"
                    ),
                    xat_cmd_call_ok(
                        Comp,
                        "--jit-aln",
                        Lp,
                        "p21-fuel-sort-ok",
                        "#(ok 300)",
                        "Phase21 sandbox sort within fuel"
                    ),
                    xat_cmd_call_ok(
                        Comp,
                        "--jit-aln",
                        Lp,
                        "p21-fuel-str-bypass",
                        "#(err \"Sandbox fuel limit exceeded\")",
                        "Phase21 sandbox shared-prefix string sort is fuel-metered"
                    ),
                    xat_p21_shadow_run(Dm, Comp, Td),
                    xat_p21_thread_run(Dm, Comp, EvalBin, Td),
                    xat_p21_fmt_cli_run(maps:get("cli", Cfg, nil), Td),
                    xat_p21_defmacro_run(Dm, Cfg, Td),
                    xat_t21a_run(Cfg, Td),
                    xat_p21_seed_check(Bp1)
                ]
            )
    end.

%% Phase 21: run canonical `map-keys` parity/repeat/seed/sandbox checks, stdlib shadowing, `->>`, `--fmt` CLI, and full `defmacro`/XAO suites.
% !caps: (!io !fs !net !exec !try)
xat_run_phase21(Cfg, Td) ->
    T0 = sys_time_ns(),
    Dm = xat_dm_start(maps:get("compiler", Cfg, nil), Td, "p21"),
    Tr = al_try(fun() -> xat_run_phase21_body(Dm, Cfg, Td) end),
    _St = xat_dm_stop(Dm),
    case case ((is_tuple(Tr) andalso element(1, Tr) =:= al_vec) andalso (al_at(Tr, 0) =:= ok)) of
        true -> al_at(Tr, 1);
        false -> ("Phase21 exception: " ++ al_str(al_at(Tr, 1)))
    end of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xat_pass(
                T0,
                "Phase 21",
                ("canonical map-keys order (mixed/nested/map keys, 200000-deep lists, 20000-deep maps)+builtin-shadowing immunity+slice/f64 key speed+3 repeated runs+-O1/-O2/GC64K/JIT/evaluator parity+" ++ "sandbox order/fuel/memory metering+100k keys+per-process random hash seed OK")
            )
    end.

%% Return the first line of a string with trailing LF/CR stripped.
xat_first_line(S) ->
    Nl = string_find(S, "\n", 0),
    case (Nl < 0) of
        true -> xat_rstrip_nl(S);
        false -> xat_rstrip_nl(al_sub(S, 0, Nl))
    end.

%% Return the first stdout line of a subprocess result, falling back to stderr when stdout is empty.
xat_rg_out_line(Res) ->
    O = xat_first_line(al_car(al_cdr(Res))),
    case (al_len(O) > 0) of
        true -> O;
        false -> xat_first_line(al_nth(2, Res))
    end.

%% Invoke the compiler for a regression corpus case and return the raw `sys-exec` tuple.
% !caps: !exec
xat_rg_compile(Comp, Entry, Lp, Bp) ->
    sys_exec([Comp, "--call", Entry, "--aln-file-arg", Lp, "--out-elf", Bp], "").

%% Compile must fail (rc != 0) and mention `sub` in stdout+stderr.
% !caps: !exec
xat_rg_expect_cerr(Comp, Entry, Lp, Bp, Sub, Label) ->
    R = xat_rg_compile(Comp, Entry, Lp, Bp),
    Comb = (al_car(al_cdr(R)) ++ al_nth(2, R)),
    case (al_car(R) =:= 0) of
        true -> (Label ++ " expected compile failure containing '" ++ Sub ++ "' but compilation succeeded");
        false -> case al_truthy(xat_contains(Comb, Sub)) of
            true -> nil;
            false -> (Label ++ " compile failed without '" ++ Sub ++ "': " ++ xat_trunc(Comb, 200))
        end
    end.

%% The evaluator must reject the program (rc != 0) with `sub` in stdout+stderr.
% !caps: !exec
xat_rg_expect_eval_cerr(Argv, Sub, Label) ->
    R = sys_exec(Argv, ""),
    Comb = (al_car(al_cdr(R)) ++ al_nth(2, R)),
    case (al_car(R) =:= 0) of
        true -> (Label ++ " expected evaluator rejection containing '" ++ Sub ++ "' but it succeeded");
        false -> case al_truthy(xat_contains(Comb, Sub)) of
            true -> nil;
            false -> (Label ++ " evaluator rejected without '" ++ Sub ++ "': " ++ xat_trunc(Comb, 200))
        end
    end.

%% Value cases require rc 0; cases expecting a "LispError:" line require rc != 0.
% !caps: !exec
xat_rg_expect_line(Argv, Exp, Label) ->
    R = sys_exec(Argv, ""),
    Got = xat_rg_out_line(R),
    WantErr = xat_startswith(Exp, "LispError:"),
    case (not (Got =:= Exp)) of
        true -> (Label ++ " expected '" ++ xat_trunc(Exp, 160) ++ "' got '" ++ xat_trunc(Got, 160) ++ "' rc=" ++ al_str(al_car(R)));
        false -> case ((not al_truthy(WantErr)) andalso (not (al_car(R) =:= 0))) of
            true -> (Label ++ " printed the expected line but exited rc=" ++ al_str(al_car(R)) ++ " (value cases require rc 0)");
            false -> case (al_truthy(WantErr) andalso (al_car(R) =:= 0)) of
                true -> (Label ++ " expected a runtime error but exited rc=0");
                false -> nil
            end
        end
    end.

%% Compile a regression case to an ELF binary and verify its `main` output line (optionally under 64KB GC).
% !caps: !exec
xat_rg_run_compiled(Comp, Bin, Entry, Lp, Bp, Exp, Label, Gc) ->
    case xat_compile_elf(Comp, Entry, Lp, Bp, Label) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xat_rg_expect_line(
                case al_truthy(Gc) of
                    true -> [Bp, "--gc-size", "65536", "--call", "main"];
                    false -> [Bp, "--call", "main"]
                end,
                Exp,
                Label
            )
    end.

%% Format one executed case/mode result as (err . log-line).
xat_rg_note_line(Name, Mode, E) ->
    al_cons(E, ("    regress " ++ Name ++ " [" ++ Mode ++ "] " ++ case (E =:= nil orelse E =:= []) of
    true -> "ok";
    false -> ("FAIL: " ++ xat_trunc(xat_first_line(E), 220))
end)).

%% Combine per-mode `(err . log-line)` results into `(first-err . ordered-log-lines)`.
xat_rg_collect_loop(Rs, Errs, Logs) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> al_cons(xat_first_err(lists:reverse(Errs)), lists:reverse(Logs));
        false ->
            R = al_car(Rs),
            case (R =:= nil orelse R =:= []) of
                true -> xat_rg_collect_loop(al_cdr(Rs), Errs, Logs);
                false -> xat_rg_collect_loop(al_cdr(Rs), al_cons(al_car(R), Errs), al_cons(al_cdr(R), Logs))
            end
    end.

%% Remove every occurrence of the pseudo-token `tok` from a parsed regression mode list.
xat_rg_drop_tok(Modes, Tok, Acc) ->
    case (Modes =:= nil orelse Modes =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_car(Modes) =:= Tok) of
            true -> xat_rg_drop_tok(al_cdr(Modes), Tok, Acc);
            false -> xat_rg_drop_tok(al_cdr(Modes), Tok, al_cons(al_car(Modes), Acc))
        end
    end.

%% Effective mode list: an explicit a64 or `noa64` wins; otherwise compiled x86-64 modes imply a64.
xat_rg_effective_modes(Modes) ->
    case (al_truthy(xat_rg_has(Modes, "a64")) orelse al_truthy(xat_rg_has(Modes, "noa64"))) of
        true -> xat_rg_drop_tok(Modes, "noa64", nil);
        false -> case (al_truthy(xat_rg_has(Modes, "o1")) orelse
            al_truthy(xat_rg_has(Modes, "o2")) orelse
            al_truthy(xat_rg_has(Modes, "gc64k"))) of
            true -> (Modes ++ ["a64"]);
            false -> Modes
        end
    end.

%% Wrap an argv with `/usr/bin/timeout -k 5 <secs>` so hanging regression cases fail bounded.
xat_rg_timeout(Secs, Argv) ->
    ["/usr/bin/timeout" | ["-k" | ["5" | al_cons(Secs, Argv)]]].

%% Compile a case for AArch64 with `entry`; returns (values err runnable), checking a COMPILE-ERROR case's substring.
% !caps: !exec
xat_rg_a64_build(Comp, Entry, Lp, Bp, Label, Cerr, Sub) ->
    R = sys_exec(xat_rg_timeout("300", [Comp, "--call", Entry, "--aln-file-arg", Lp, "--out-elf", Bp]), ""),
    Comb = (al_car(al_cdr(R)) ++ al_nth(2, R)),
    case al_truthy(Cerr) of
        true -> case (al_car(R) =:= 0) of
            true -> {values, (Label ++ " expected compile failure containing '" ++ Sub ++ "' but compilation succeeded"), nil};
            false -> case al_truthy(xat_contains(Comb, Sub)) of
                true -> {values, nil, nil};
                false -> {values, (Label ++ " compile failed without '" ++ Sub ++ "': " ++ xat_trunc(Comb, 200)), nil}
            end
        end;
        false -> case (not (al_car(R) =:= 0)) of
            true -> {values, (Label ++ " compile failed rc=" ++ al_str(al_car(R)) ++ ": " ++ xat_trunc(Comb, 200)), nil};
            false -> {values, nil, true}
        end
    end.

%% Run a built AArch64 binary under qemu-aarch64 on the default heap and, when `gc` is set, again on a 64 KiB heap.
% !caps: !exec
xat_rg_a64_exec(Qemu, Bp, Exp, Label, Gc) ->
    E1 = xat_rg_expect_line(xat_rg_timeout("120", [Qemu, Bp, "--call", "main"]), Exp, Label),
    case ((not (E1 =:= nil orelse E1 =:= [])) orelse (not al_truthy(Gc))) of
        true -> E1;
        false ->
            xat_rg_expect_line(
                xat_rg_timeout("120", [Qemu, Bp, "--gc-size", "65536", "--call", "main"]),
                Exp,
                (Label ++ " GC64K")
            )
    end.

%% Build and run one AArch64 optimization tier, unlinking bp afterwards. Returns nil on success, else an error string.
% !caps: (!fs !exec)
xat_rg_run_a64_tier(Comp, Qemu, Entry, Label, Lp, Bp, Exp, Cerr, Sub, Gc) ->
    {values, E, Runnable} = xat_rg_a64_build(Comp, Entry, Lp, Bp, Label, Cerr, Sub),
    Err = case ((E =:= nil orelse E =:= []) andalso al_truthy(Runnable)) of
        true -> xat_rg_a64_exec(Qemu, Bp, Exp, Label, Gc);
        false -> E
    end,
    xat_safe_unlink(Bp),
    Err.

%% One a64 unit: compile with the AArch64 entry the CLI uses for `--target aarch64-linux` and run under qemu-aarch64,
%% mirroring the header's x86-64 modes (`gc64k` adds a 64 KiB heap run, `o2` adds the -O2 entry). Returns nil or an error.
% !caps: (!fs !exec)
xat_rg_run_a64(Comp, Qemu, Name, Lp, Bp, Exp, Cerr, Sub, Modes) ->
    Gc = xat_rg_has(Modes, "gc64k"),
    E1 = xat_rg_run_a64_tier(
        Comp,
        Qemu,
        "xa-compile-air-a64-to-elf-packed",
        ("regress " ++ Name ++ " [a64]"),
        Lp,
        Bp,
        Exp,
        Cerr,
        Sub,
        Gc
    ),
    case ((not (E1 =:= nil orelse E1 =:= [])) orelse (not al_truthy(xat_rg_has(Modes, "o2")))) of
        true -> E1;
        false ->
            xat_rg_run_a64_tier(
                Comp,
                Qemu,
                "xa-compile-air-a64-to-elf-o2",
                ("regress " ++ Name ++ " [a64 -O2]"),
                Lp,
                Bp,
                Exp,
                Cerr,
                Sub,
                Gc
            )
    end.

%% Print the per-mode log lines of one case.
% !caps: !io
xat_rg_print_lines(Lines) ->
    case (Lines =:= nil orelse Lines =:= []) of
        true -> nil;
        false ->
            print(al_car(Lines)),
            xat_rg_print_lines(al_cdr(Lines))
    end.

%% Check monotonic filename order before allocating merge runs.
xat_sorted_strs_p(Prev, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (not al_truthy(xat_str_lt(al_car(Xs), Prev))) of
                true ->
                    xat_sorted_strs_p(al_car(Xs), al_cdr(Xs));
                false -> nil
            end
    end.

%% Compare filename bytes using the same lexicographic order as canonical map keys.
xat_str_lt(A, B) ->
    (xa_std_cmp_str(A, B) < 0).

%% Take half of a filename list; reversing this prefix does not change the sort result.
xat_sort_strs_split(Xs, N, Left) ->
    case (N =:= 0) of
        true -> {values, Left, Xs};
        false -> xat_sort_strs_split(al_cdr(Xs), al_wrap((N - 1)), al_cons(al_car(Xs), Left))
    end.

%% Merge two ordered runs, building the prefix reversed for a tail-recursive merge.
xat_sort_strs_merge(A, B, Acc) ->
    case (A =:= nil orelse A =:= []) of
        true -> xat_rev_prepend(Acc, B);
        false -> case (B =:= nil orelse B =:= []) of
            true -> xat_rev_prepend(Acc, A);
            false -> case al_truthy(xat_str_lt(al_car(B), al_car(A))) of
                true -> xat_sort_strs_merge(A, al_cdr(B), al_cons(al_car(B), Acc));
                false -> xat_sort_strs_merge(al_cdr(A), B, al_cons(al_car(A), Acc))
            end
        end
    end.

%% Sort a filename list in O(n log n), or reuse a run already in bytewise order.
xat_sort_strs(Xs) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse al_truthy(xat_sorted_strs_p(al_car(Xs), al_cdr(Xs)))) of
        true -> Xs;
        false ->
            {values, Left, Right} = xat_sort_strs_split(Xs, al_wrap(al_div(xat_list_len(Xs), 2)), nil),
            xat_sort_strs_merge(xat_sort_strs(Left), xat_sort_strs(Right), nil)
    end.

%% Validate a regression header mode token (`o1`, `o2`, `gc64k`, `eval`, `a64`, `noa64`, `notc`).
xat_rg_mode_valid(M) ->
    ((M =:= "o1") orelse
        (M =:= "o2") orelse
        (M =:= "gc64k") orelse
        (M =:= "eval") orelse
        (M =:= "a64") orelse
        (M =:= "noa64") orelse
        (M =:= "notc")).

%% Strict parse of "a,b,c": returns (err . modes); err non-nil on empty/unknown token or no mode.
xat_rg_modes_loop(S, Acc) ->
    C = string_find(S, ",", 0),
    Tok = xat_trim(
        case (C < 0) of
            true -> S;
            false -> al_sub(S, 0, C)
        end
    ),
    case (not al_truthy(xat_rg_mode_valid(Tok))) of
        true -> [("unknown or empty mode '" ++ xat_trunc(Tok, 40) ++ "' (valid: o1,o2,gc64k,eval,a64,noa64,notc, lowercase)")];
        false -> case (C < 0) of
            true -> al_cons(nil, lists:reverse(al_cons(Tok, Acc)));
            false -> xat_rg_modes_loop(al_sub(S, al_wrap((C + 1)), al_len(S)), al_cons(Tok, Acc))
        end
    end.

%% Check whether a specific mode token is present in a regression case's mode list.
xat_rg_has(Modes, M) ->
    case (Modes =:= nil orelse Modes =:= []) of
        true -> nil;
        false -> case (al_car(Modes) =:= M) of
            true -> true;
            false -> xat_rg_has(al_cdr(Modes), M)
        end
    end.

%% Filter to regression `.aln` names; reversing here tends to restore checkout order.
xat_rg_collect_files(Files, Acc) ->
    case (Files =:= nil orelse Files =:= []) of
        true -> Acc;
        false ->
            F = al_car(Files),
            case (al_truthy(xat_endswith(F, ".aln")) andalso (al_len(F) > 4)) of
                true -> xat_rg_collect_files(al_cdr(Files), al_cons(F, Acc));
                false -> xat_rg_collect_files(al_cdr(Files), Acc)
            end
    end.

%% Detect potentially heavy regression cases (large source or >=10000 loop/size literals) for LPT front-loading.
xat_rg_heavy_src_p(Src) ->
    ((al_len(Src) >= 1200) orelse (string_find(Src, "0000", 0) >= 0)).

%% Prepend a unit onto bucket index `bidx` of the 14-slot LPT bucket vector.
xat_rg_push_bkt(Bkts, Bidx, Unit) ->
    al_put(Bkts, Bidx, al_cons(Unit, al_at(Bkts, Bidx))).

%% Flatten the 14-slot LPT bucket vector (0..13, heaviest first) into one ordered work-unit list.
xat_rg_flatten_bkts(Bkts, Idx, Acc) ->
    case (Idx < 0) of
        true -> Acc;
        false -> xat_rg_flatten_bkts(Bkts, al_wrap((Idx - 1)), xat_rev_prepend(al_at(Bkts, Idx), Acc))
    end.

%% Build work units for one case across 14 LPT priority buckets (heavy eval/a64/o2/o1 first, then normal, with fast
%% eval last). Unit vector layout: #(rg uid kind name lp exp cerr sub modes)
% !caps: !fs
xat_rg_prepare_loop(Files, Dir, Qemu, SpecsRev, Bkts) ->
    case (Files =:= nil orelse Files =:= []) of
        true -> {values, lists:reverse(SpecsRev), xat_rg_flatten_bkts(Bkts, 13, nil)};
        false ->
            F = al_car(Files),
            Name = al_sub(F, 0, al_wrap((al_len(F) - 4))),
            Lp = xat_path_join(Dir, F),
            Ep = xat_path_join(Dir, (Name ++ ".expected")),
            Src = read_file(Lp),
            Hdr = xat_first_line(Src),
            case (not al_truthy(xat_startswith(Hdr, ";; regress:"))) of
                true -> Pe = ("regress " ++ Name ++ ": first line must be ';; regress: modes=o1,o2,gc64k,eval' (got '" ++ xat_trunc(Hdr, 80) ++ "')"),
                xat_rg_prepare_loop(
                    al_cdr(Files),
                    Dir,
                    Qemu,
                    al_cons(al_vec([F, Name, Lp, nil, "", nil, "", Pe]), SpecsRev),
                    Bkts
                );
                false -> case (not al_truthy(xat_stat_exists(Ep))) of
                    true -> Pe_1 = ("regress " ++ Name ++ ": missing " ++ Name ++ ".expected"),
                    xat_rg_prepare_loop(
                        al_cdr(Files),
                        Dir,
                        Qemu,
                        al_cons(al_vec([F, Name, Lp, nil, "", nil, "", Pe_1]), SpecsRev),
                        Bkts
                    );
                    false -> Mpos = string_find(Hdr, "modes=", 0),
                    Mres = xat_rg_modes_loop(
                        case (Mpos < 0) of
                            true -> "o1,o2,gc64k,eval";
                            false -> al_sub(Hdr, al_wrap((Mpos + 6)), al_len(Hdr))
                        end,
                        nil
                    ),
                    Exp = xat_first_line(read_file(Ep)),
                    case (not al_null(al_car(Mres))) of
                        true -> Pe_2 = ("regress " ++ Name ++ ": bad header modes: " ++ al_car(Mres)),
                        xat_rg_prepare_loop(
                            al_cdr(Files),
                            Dir,
                            Qemu,
                            al_cons(al_vec([F, Name, Lp, nil, Exp, nil, "", Pe_2]), SpecsRev),
                            Bkts
                        );
                        false -> case al_null(al_cdr(Mres)) of
                            true -> Pe_3 = ("regress " ++ Name ++ ": no modes would execute"),
                            xat_rg_prepare_loop(
                                al_cdr(Files),
                                Dir,
                                Qemu,
                                al_cons(al_vec([F, Name, Lp, nil, Exp, nil, "", Pe_3]), SpecsRev),
                                Bkts
                            );
                            false -> Modes = xat_rg_effective_modes(al_cdr(Mres)),
                            Cerr = xat_startswith(Exp, "COMPILE-ERROR:"),
                            Sub = case al_truthy(Cerr) of
                                true -> xat_trim(al_sub(Exp, 14, al_len(Exp)));
                                false -> ""
                            end,
                            Spec = al_vec([F, Name, Lp, Modes, Exp, Cerr, Sub, nil]),
                            Heavy = case (not al_truthy(Cerr)) of true -> xat_rg_heavy_src_p(Src); false -> nil end,
                            HasO1 = case xat_rg_has(Modes, "o1") of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    xat_rg_has(Modes, "gc64k")
                            end,
                            B1 = case al_truthy(xat_rg_has(Modes, "eval")) of
                                true ->
                                    xat_rg_push_bkt(
                                        Bkts,
                                        case al_truthy(Heavy) of
                                            true -> 0;
                                            false -> 13
                                        end,
                                        al_vec([rg, (Name ++ ":eval"), eval, Name, Lp, Exp, Cerr, Sub, Modes])
                                    );
                                false -> Bkts
                            end,
                            B2 = case (al_truthy(xat_rg_has(Modes, "a64")) andalso (not (Qemu =:= ""))) of
                                true ->
                                    xat_rg_push_bkt(
                                        B1,
                                        case al_truthy(Heavy) of
                                            true -> 1;
                                            false -> 7
                                        end,
                                        al_vec([rg, (Name ++ ":a64"), a64, Name, Lp, Exp, Cerr, Sub, Modes])
                                    );
                                false -> B1
                            end,
                            B3 = case al_truthy(xat_rg_has(Modes, "o2")) of
                                true ->
                                    xat_rg_push_bkt(
                                        B2,
                                        case al_truthy(Heavy) of
                                            true -> 5;
                                            false -> 11
                                        end,
                                        al_vec([rg, (Name ++ ":o2"), o2, Name, Lp, Exp, Cerr, Sub, Modes])
                                    );
                                false -> B2
                            end,
                            B4 = case al_truthy(HasO1) of
                                true ->
                                    xat_rg_push_bkt(
                                        B3,
                                        case al_truthy(Heavy) of
                                            true -> 6;
                                            false -> 12
                                        end,
                                        al_vec([rg, (Name ++ ":o1"), o1, Name, Lp, Exp, Cerr, Sub, Modes])
                                    );
                                false -> B3
                            end,
                            B5 = case al_truthy(xat_rg_has(Modes, "notc")) of
                                true ->
                                    xat_rg_push_bkt(
                                        B4,
                                        case al_truthy(Heavy) of
                                            true -> 2;
                                            false -> 8
                                        end,
                                        al_vec([rg, (Name ++ ":notc"), notc, Name, Lp, Exp, Cerr, Sub, Modes])
                                    );
                                false -> B4
                            end,
                            xat_rg_prepare_loop(al_cdr(Files), Dir, Qemu, al_cons(Spec, SpecsRev), B5)
                        end
                    end
                end
            end
    end.

%% Prepare Phase 23 corpus once: returns #(err msg) or #(ok case-specs units qemu).
% !caps: (!io !fs !exec !try)
xat_rg_prepare(Cfg, Td) ->
    Dir = maps:get("regress-dir", Cfg, nil),
    St = sys_stat(Dir),
    case (St =:= nil orelse St =:= []) of
        true -> al_vec([err, ("Regress: corpus directory '" ++ Dir ++ "' missing (required in-repo test input)")]);
        false -> case (not ((al_nth(2, St) band 61440) =:= 16384)) of
            true -> al_vec([err, ("Regress: '" ++ Dir ++ "' is not a corpus directory")]);
            false -> Qemu = xat_which("qemu-aarch64"),
            Entries = sys_readdir(Dir),
            Sorted = xat_sort_strs(xat_rg_collect_files(Entries, nil)),
            case (Sorted =:= nil orelse Sorted =:= []) of
                true -> al_vec([err, ("Regress: 0 cases found in '" ++ Dir ++ "' (empty corpus is a failure)")]);
                false ->
                    {values, Specs, Units} = xat_rg_prepare_loop(
                        Sorted,
                        Dir,
                        Qemu,
                        nil,
                        al_vec([nil, nil, nil, nil, nil, nil, nil, nil, nil, nil, nil, nil, nil, nil])
                    ),
                    StErr = xat_rg_ensure_selftest(Cfg, maps:get("compiler", Cfg, nil), Specs, Td),
                    case (not (StErr =:= "")) of
                        true -> al_vec([err, StErr]);
                        false -> al_vec([ok, Specs, Units, Qemu])
                    end
            end
        end
    end.

%% Verify that an expected-compile-error regression case actually failed compilation and emitted the required substring `sub`.
xat_rg_check_cerr_res(Ok, Comb, Sub, Label) ->
    case al_truthy(Ok) of
        true -> (Label ++ " expected compile failure containing '" ++ Sub ++ "' but compilation succeeded");
        false -> case al_truthy(xat_contains(Comb, Sub)) of
            true -> nil;
            false -> (Label ++ " compile failed without '" ++ Sub ++ "': " ++ xat_trunc(Comb, 200))
        end
    end.

%% Execute the standalone eval regression unit for one case without requiring a compiler daemon.
% !caps: (!fs !exec)
xat_rg_exec_eval(EvalBin, Name, Lp, Exp, Cerr, Sub) ->
    [
        al_cons("eval", xat_rg_note_line(
            Name,
            "eval",
            case ((EvalBin =:= "") orelse al_null(xat_stat_exists(EvalBin))) of
                true -> ("regress " ++ Name ++ " eval: alien-eval binary '" ++ EvalBin ++ "' not found (part of the toolchain; cannot skip)");
                false -> case al_truthy(Cerr) of
                    true -> xat_rg_expect_eval_cerr(
                        [EvalBin, "--eval-file", Lp, "--call", "main"],
                        Sub,
                        ("regress " ++ Name ++ " eval")
                    );
                    false -> xat_rg_expect_line(
                        [EvalBin, "--eval-file", Lp, "--call", "main"],
                        Exp,
                        ("regress " ++ Name ++ " eval")
                    )
                end
            end
        ))
    ].

%% Prepend SELFTEST_COMPILER & ALIEN_COMPILER via env when Phase 23 recorded a resolved selftest compiler under td.
% local
% !caps: !fs
xat_rg_wrap_st_env(Td, Comp, Argv) ->
    P = xat_path_join(Td, "selftest_compiler"),
    case al_truthy(xat_stat_exists(P)) of
        true -> ["/usr/bin/env" | [("SELFTEST_COMPILER=" ++ read_file(P)) | al_cons(("ALIEN_COMPILER=" ++ Comp), Argv)]];
        false -> Argv
    end.

%% Execute the x86-64 -O1 unit (o1 + gc64k sharing ONE -O1 compile).
%% Returns (values pairs dm-healthy).
% !caps: (!fs !net !exec)
xat_rg_exec_o1(Dm, Comp, Td, Name, Lp, Exp, Cerr, Sub, Modes) ->
    MO1 = xat_rg_has(Modes, "o1"),
    MGc = xat_rg_has(Modes, "gc64k"),
    B1 = xat_path_join(Td, ("rg_" ++ Name ++ "_o1")),
    case (al_truthy(MO1) orelse al_truthy(MGc)) of
        true ->
            {values, Ok0, Comb0, Dmh} = xat_dm_compile_ex(Dm, Comp, Lp, B1, nil),
            {values, Ok1, Comb1} = case (al_truthy(Cerr) andalso
                (not al_truthy(Ok0)) andalso
                (not (Dm =:= nil orelse Dm =:= [])) andalso
                (not al_truthy(xat_contains(Comb0, Sub)))) of
                true -> xat_dm_cold_compile(Comp, Lp, B1, nil);
                false -> {values, Ok0, Comb0}
            end,
            RO1 = case al_truthy(MO1) of
                true ->
                    al_cons("o1", xat_rg_note_line(
    Name,
    "O1",
    case al_truthy(Cerr) of
        true -> xat_rg_check_cerr_res(Ok1, Comb1, Sub, ("regress " ++ Name ++ " -O1"));
        false -> case (not al_truthy(Ok1)) of
            true -> ("regress " ++ Name ++ " -O1 failed: " ++ xat_trunc(Comb1, 240));
            false -> xat_rg_expect_line(
                xat_rg_wrap_st_env(Td, Comp, [B1, "--call", "main"]),
                Exp,
                ("regress " ++ Name ++ " -O1")
            )
        end
    end
));
                false -> nil
            end,
            RGc = case al_truthy(MGc) of
                true ->
                    al_cons("gc64k", xat_rg_note_line(
    Name,
    "GC64K",
    case al_truthy(Cerr) of
        true -> xat_rg_check_cerr_res(Ok1, Comb1, Sub, ("regress " ++ Name ++ " GC64K"));
        false -> case (not al_truthy(Ok1)) of
            true -> ("regress " ++ Name ++ " GC64K failed: " ++ xat_trunc(Comb1, 240));
            false -> xat_rg_expect_line(
                xat_rg_wrap_st_env(Td, Comp, [B1, "--gc-size", "65536", "--call", "main"]),
                Exp,
                ("regress " ++ Name ++ " GC64K")
            )
        end
    end
));
                false -> nil
            end,
            xat_safe_unlink(B1),
            Acc1 = case (RGc =:= nil orelse RGc =:= []) of
                true -> nil;
                false -> [RGc]
            end,
            {values, case (RO1 =:= nil orelse RO1 =:= []) of
    true -> Acc1;
    false -> al_cons(RO1, Acc1)
end, Dmh};
        false -> {values, nil, (not (Dm =:= nil orelse Dm =:= []))}
    end.

%% Compile and execute one regression case in `-O2` mode (using the daemon with cold-compile fallback on error-text mismatches) and clean up the binary.
% !caps: (!fs !net !exec)
xat_rg_exec_o2(Dm, Comp, Td, Name, Lp, Exp, Cerr, Sub) ->
    B2 = xat_path_join(Td, ("rg_" ++ Name ++ "_o2")),
    {values, Ok0, Comb0, Dmh} = xat_dm_compile_ex(Dm, Comp, Lp, B2, true),
    {values, Ok2, Comb2} = case (al_truthy(Cerr) andalso
        (not al_truthy(Ok0)) andalso
        (not (Dm =:= nil orelse Dm =:= [])) andalso
        (not al_truthy(xat_contains(Comb0, Sub)))) of
        true -> xat_dm_cold_compile(Comp, Lp, B2, true);
        false -> {values, Ok0, Comb0}
    end,
    E2 = case al_truthy(Cerr) of
        true -> xat_rg_check_cerr_res(Ok2, Comb2, Sub, ("regress " ++ Name ++ " -O2"));
        false -> case (not al_truthy(Ok2)) of
            true -> ("regress " ++ Name ++ " -O2 failed: " ++ xat_trunc(Comb2, 240));
            false -> xat_rg_expect_line(
                xat_rg_wrap_st_env(Td, Comp, [B2, "--call", "main"]),
                Exp,
                ("regress " ++ Name ++ " -O2")
            )
        end
    end,
    xat_safe_unlink(B2),
    {values, [al_cons("o2", xat_rg_note_line(Name, "O2", E2))], Dmh}.

%% Compile a value case with `--no-typecheck` through compiler `entry`, run it (under `runner`, e.g. qemu-aarch64,
%% when non-empty) and, when `gc` is set, again on a 64 KiB heap; unlinks `bp`. Returns nil or an error string.
% !caps: (!fs !exec)
xat_rg_notc_tier(Comp, Runner, Entry, Label, Lp, Bp, Exp, Gc) ->
    R = sys_exec(
        xat_rg_timeout(
            "300",
            [Comp, "--call", Entry, "--aln-file-arg", Lp, "--out-elf", Bp, "--no-typecheck"]
        ),
        ""
    ),
    Pre = case (Runner =:= "") of
        true -> [Bp];
        false -> [Runner, Bp]
    end,
    Err = case (not (al_car(R) =:= 0)) of
        true -> (Label ++ " compile failed rc=" ++ al_str(al_car(R)) ++ ": " ++ xat_trunc((al_car(al_cdr(R)) ++ al_nth(2, R)), 200));
        false ->
            E1 = xat_rg_expect_line(xat_rg_timeout("120", (Pre ++ ["--call", "main"])), Exp, Label),
            case ((not (E1 =:= nil orelse E1 =:= [])) orelse (not al_truthy(Gc))) of
                true -> E1;
                false ->
                    xat_rg_expect_line(
                        xat_rg_timeout("120", (Pre ++ ["--gc-size", "65536", "--call", "main"])),
                        Exp,
                        (Label ++ " GC64K")
                    )
            end
    end,
    xat_safe_unlink(Bp),
    Err.

%% The notc unit reruns a value case with `--no-typecheck`, which skips static checking but keeps every runtime
%% guard: x86-64 -O1 and -O2, then AArch64 -O1 and -O2 under qemu-aarch64 when present (`gc64k` in the header also
%% runs each -O1 binary on a 64 KiB heap). Returns nil or the first error string.
% !caps: (!fs !exec)
xat_rg_exec_notc(Comp, Qemu, Td, Name, Lp, Exp, Cerr, Modes) ->
    Gc = xat_rg_has(Modes, "gc64k"),
    Bp = xat_path_join(Td, ("rg_" ++ Name ++ "_notc")),
    Lbl = ("regress " ++ Name ++ " [notc"),
    E1 = case al_truthy(Cerr) of
        true -> (Lbl ++ "]: notc needs a value case (--no-typecheck turns static type errors into runtime traps)");
        false -> xat_rg_notc_tier(Comp, "", "xa-compile-air-m4b-elf-packed", (Lbl ++ " -O1]"), Lp, Bp, Exp, Gc)
    end,
    E2 = case (not (E1 =:= nil orelse E1 =:= [])) of
        true -> E1;
        false -> xat_rg_notc_tier(Comp, "", "xa-compile-air-m4b-elf-o2", (Lbl ++ " -O2]"), Lp, Bp, Exp, nil)
    end,
    E3 = case ((not (E2 =:= nil orelse E2 =:= [])) orelse (Qemu =:= "")) of
        true -> E2;
        false ->
            xat_rg_notc_tier(
                Comp,
                Qemu,
                "xa-compile-air-a64-to-elf-packed",
                (Lbl ++ " a64 -O1]"),
                Lp,
                Bp,
                Exp,
                Gc
            )
    end,
    case ((not (E3 =:= nil orelse E3 =:= [])) orelse (Qemu =:= "")) of
        true -> E3;
        false -> xat_rg_notc_tier(Comp, Qemu, "xa-compile-air-a64-to-elf-o2", (Lbl ++ " a64 -O2]"), Lp, Bp, Exp, nil)
    end.

%% Return true when a regression work unit (`'o1` or `'o2`) benefits from a warm x86-64 compiler daemon.
xat_rg_unit_needs_dm_p(Unit) ->
    K = al_at(Unit, 2),
    ((K =:= o1) orelse (K =:= o2)).

%% Execute one regress work unit; returns (cons pairs dm-healthy).
% !caps: (!fs !net !exec)
xat_rg_exec_unit(Dm, Comp, EvalBin, Qemu, Td, Unit) ->
    Kind = al_at(Unit, 2),
    Name = al_at(Unit, 3),
    Lp = al_at(Unit, 4),
    Exp = al_at(Unit, 5),
    Cerr = al_at(Unit, 6),
    Sub = al_at(Unit, 7),
    Modes = al_at(Unit, 8),
    case (Kind =:= eval) of
        true -> al_cons(xat_rg_exec_eval(EvalBin, Name, Lp, Exp, Cerr, Sub), (not (Dm =:= nil orelse Dm =:= [])));
        false -> case (Kind =:= o1) of
            true -> {values, Ps, H} = xat_rg_exec_o1(Dm, Comp, Td, Name, Lp, Exp, Cerr, Sub, Modes),
            al_cons(Ps, H);
            false -> case (Kind =:= o2) of
                true -> {values, Ps_1, H_1} = xat_rg_exec_o2(Dm, Comp, Td, Name, Lp, Exp, Cerr, Sub),
                al_cons(Ps_1, H_1);
                false -> case (Kind =:= notc) of
                    true -> al_cons([al_cons("notc", xat_rg_note_line(Name, "notc", xat_rg_exec_notc(Comp, Qemu, Td, Name, Lp, Exp, Cerr, Modes)))], (not (Dm =:= nil orelse Dm =:= [])));
                    false -> E = xat_rg_run_a64(
                        Comp,
                        Qemu,
                        Name,
                        Lp,
                        xat_path_join(Td, ("rg_" ++ Name ++ "_a64")),
                        Exp,
                        Cerr,
                        Sub,
                        Modes
                    ),
                    al_cons([al_cons("a64", xat_rg_note_line(Name, "a64", E))], (not (Dm =:= nil orelse Dm =:= [])))
                end
            end
        end
    end.

%% Record per-mode `(mode . result)` pairs from a completed regression unit into `res-map` keyed by `<name>:<mode>`.
xat_rg_store_pairs(ResMap, Name, Pairs) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> ResMap;
        false ->
            P = al_car(Pairs),
            xat_rg_store_pairs(al_put(ResMap, (Name ++ ":" ++ al_car(P)), al_cdr(P)), Name, al_cdr(Pairs))
    end.

%% Synthesize failure result pairs for every mode owned by a regression unit when a worker crashes before returning results.
xat_rg_unit_fail_pairs(Unit, Msg) ->
    Kind = al_at(Unit, 2),
    Modes = al_at(Unit, 8),
    case (Kind =:= eval) of
        true -> [["eval" | [Msg]]];
        false -> case (Kind =:= o1) of
            true -> B = case al_truthy(xat_rg_has(Modes, "gc64k")) of
                true -> [["gc64k" | [Msg]]];
                false -> nil
            end,
            case al_truthy(xat_rg_has(Modes, "o1")) of
                true -> al_cons(["o1" | [Msg]], B);
                false -> B
            end;
            false -> case (Kind =:= o2) of
                true -> [["o2" | [Msg]]];
                false -> case (Kind =:= notc) of
                    true -> [["notc" | [Msg]]];
                    false -> [["a64" | [Msg]]]
                end
            end
        end
    end.

%% Serial execution of all regress units with one warm daemon.
% !caps: (!fs !net !exec)
xat_rg_serial_loop(Units, Dm, Comp, EvalBin, Qemu, Td, ResMap) ->
    case (Units =:= nil orelse Units =:= []) of
        true ->
            xat_dm_stop(Dm),
            ResMap;
        false ->
            U = al_car(Units),
            R = xat_rg_exec_unit(Dm, Comp, EvalBin, Qemu, Td, U),
            Dm2 = case al_truthy(al_cdr(R)) of
                true -> Dm;
                false -> nil
            end,
            xat_rg_serial_loop(
                al_cdr(Units),
                Dm2,
                Comp,
                EvalBin,
                Qemu,
                Td,
                xat_rg_store_pairs(ResMap, al_at(U, 3), al_car(R))
            )
    end.

%% Parallel worker for standalone Phase 23 (`--only 23` / `--phases 23`).
%% Lazily starts one private warm compiler daemon on its first o1/o2 unit and stops it on nil.
%% Actor worker executing regression cases on demand inside `xa-try` and sending results back to the pool.
% !caps: (!actors !fs !net !exec !try)
xat_rg_worker(Parent, Wid, Comp, EvalBin, Qemu, Td, Dm, DmTried) ->
    Msg = receive AlMsg_1 -> AlMsg_1 end,
    case (Msg =:= nil orelse Msg =:= []) of
        true ->
            xat_dm_stop(Dm),
            nil;
        false ->
            NeedDm = case (Dm =:= nil orelse Dm =:= []) of
                true ->
                    case (not al_truthy(DmTried)) of true -> xat_rg_unit_needs_dm_p(Msg); false -> nil end;
                false -> nil
            end,
            Dm2 = case al_truthy(NeedDm) of
                true -> xat_dm_start(Comp, Td, ("rg" ++ al_str(Wid)));
                false -> Dm
            end,
            Tried2 = case al_truthy(NeedDm) of
                true -> true;
                false -> DmTried
            end,
            Name = al_at(Msg, 3),
            Tr = al_try(fun() -> xat_rg_exec_unit(Dm2, Comp, EvalBin, Qemu, Td, Msg) end),
            OkP = ((is_tuple(Tr) andalso element(1, Tr) =:= al_vec) andalso (al_at(Tr, 0) =:= ok)),
            Pairs = case al_truthy(OkP) of
                true -> al_car(al_at(Tr, 1));
                false -> xat_rg_unit_fail_pairs(Msg, ("regress " ++ Name ++ ": worker exception: " ++ al_str(al_at(Tr, 1))))
            end,
            Dm3 = case (al_truthy(OkP) andalso al_truthy(al_cdr(al_at(Tr, 1)))) of
                true -> Dm2;
                false ->
                    case (not al_truthy(OkP)) of
                        true -> xat_dm_stop(Dm2);
                        false -> nil
                    end,
                    nil
            end,
            (Parent ! al_vec(['rg-ok', self(), Name, Pairs])),
            xat_rg_worker(Parent, Wid, Comp, EvalBin, Qemu, Td, Dm3, Tried2)
    end.

%% Spawn and monitor `n` regression worker actors for the parallel regression runner.
% !caps: (!actors !fs !net !exec !try)
xat_rg_spawn_workers(Parent, Comp, EvalBin, Qemu, Td, N, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false ->
            Pid = spawn(fun() -> xat_rg_worker(Parent, N, Comp, EvalBin, Qemu, Td, nil, nil) end),
            erlang:monitor(process, Pid),
            xat_rg_spawn_workers(Parent, Comp, EvalBin, Qemu, Td, al_wrap((N - 1)), al_cons(Pid, Acc))
    end.

%% Seed each spawned regression pool worker with its initial case (or nil shutdown sentinel).
% !caps: !actors
xat_rg_dispatch_init(Pids, Jobs, Pend, Active) ->
    case (Pids =:= nil orelse Pids =:= []) of
        true -> {values, Jobs, Pend, Active};
        false -> case (Jobs =:= nil orelse Jobs =:= []) of
            true -> (al_car(Pids) ! nil),
            xat_rg_dispatch_init(al_cdr(Pids), nil, Pend, Active);
            false -> (al_car(Pids) ! al_car(Jobs)),
            xat_rg_dispatch_init(
                al_cdr(Pids),
                al_cdr(Jobs),
                al_wrap((Pend + 1)),
                al_put(Active, al_car(Pids), al_car(Jobs))
            )
        end
    end.

%% Mark all remaining queued regression units as failed if every pool worker crashes before the queue drains.
xat_rg_fail_queued_units(RemJobs, Reason, ResMap) ->
    case (RemJobs =:= nil orelse RemJobs =:= []) of
        true -> ResMap;
        false ->
            U = al_car(RemJobs),
            Name = al_at(U, 3),
            Msg = ("regress " ++ Name ++ ": not run (all pool workers crashed: " ++ al_str(Reason) ++ ")"),
            xat_rg_fail_queued_units(
                al_cdr(RemJobs),
                Reason,
                xat_rg_store_pairs(ResMap, Name, xat_rg_unit_fail_pairs(U, Msg))
            )
    end.

%% Waits until both pending == 0 AND alive == 0 (every worker completed xat-dm-stop and exited).
%% Coordinate the monitored regression worker pool, handling completions, refills, and `(down pid reason)` crashes.
% !caps: !actors
xat_rg_pool_loop(RemJobs, Pending, Alive, ResMap, Active) ->
    case ((Pending =< 0) andalso (Alive =< 0)) of
        true -> ResMap;
        false ->
            Msg = receive AlMsg_1 -> AlMsg_1 end,
            case ((is_list(Msg) andalso Msg =/= []) andalso (al_car(Msg) =:= down)) of
                true -> Wpid = al_nth(1, Msg),
                Reason = al_nth(2, Msg),
                Cur = maps:get(Wpid, Active, nil),
                Nalive = al_wrap((Alive - 1)),
                case (Cur =:= nil orelse Cur =:= []) of
                    true -> xat_rg_pool_loop(RemJobs, Pending, Nalive, ResMap, Active);
                    false ->
                        Nactive = maps:remove(Wpid, Active),
                        Name = al_at(Cur, 3),
                        Cmsg = ("regress " ++ Name ++ ": worker crashed (" ++ al_str(Reason) ++ ")"),
                        Nmap = xat_rg_store_pairs(ResMap, Name, xat_rg_unit_fail_pairs(Cur, Cmsg)),
                        Npend = al_wrap((Pending - 1)),
                        case ((Npend =< 0) andalso (is_list(RemJobs) andalso RemJobs =/= [])) of
                            true -> xat_rg_pool_loop(nil, 0, Nalive, xat_rg_fail_queued_units(RemJobs, Reason, Nmap), Nactive);
                            false -> xat_rg_pool_loop(RemJobs, Npend, Nalive, Nmap, Nactive)
                        end
                end;
                false -> case ((is_tuple(Msg) andalso element(1, Msg) =:= al_vec) andalso
                    (al_len(Msg) =:= 4) andalso
                    (al_at(Msg, 0) =:= 'rg-ok')) of
                    true -> Wpid_1 = al_at(Msg, 1),
                    Name_1 = al_at(Msg, 2),
                    Nmap_1 = xat_rg_store_pairs(ResMap, Name_1, al_at(Msg, 3)),
                    case (RemJobs =:= nil orelse RemJobs =:= []) of
                        true ->
                            (Wpid_1 ! nil),
                            xat_rg_pool_loop(nil, al_wrap((Pending - 1)), Alive, Nmap_1, maps:remove(Wpid_1, Active));
                        false ->
                            (Wpid_1 ! al_car(RemJobs)),
                            xat_rg_pool_loop(al_cdr(RemJobs), Pending, Alive, Nmap_1, al_put(Active, Wpid_1, al_car(RemJobs)))
                    end;
                    false -> xat_rg_pool_loop(RemJobs, Pending, Alive, ResMap, Active)
                end
            end
    end.

%% Order a regression case's active execution modes (`o1`, `o2`, `gc64k`, `eval`, `notc`, then `a64` when
%% qemu-aarch64 is present) for deterministic result reporting.
xat_rg_display_modes(Modes, Qemu) ->
    Tail = case (al_truthy(xat_rg_has(Modes, "a64")) andalso (not (Qemu =:= ""))) of
        true -> ["a64"];
        false -> nil
    end,
    N = case al_truthy(xat_rg_has(Modes, "notc")) of
        true -> al_cons("notc", Tail);
        false -> Tail
    end,
    A = case al_truthy(xat_rg_has(Modes, "eval")) of
        true -> al_cons("eval", N);
        false -> N
    end,
    B = case al_truthy(xat_rg_has(Modes, "gc64k")) of
        true -> al_cons("gc64k", A);
        false -> A
    end,
    C = case al_truthy(xat_rg_has(Modes, "o2")) of
        true -> al_cons("o2", B);
        false -> B
    end,
    case al_truthy(xat_rg_has(Modes, "o1")) of
        true -> al_cons("o1", C);
        false -> C
    end.

%% Gather per-mode errors and log lines for a single regression case in display order, flagging any missing worker result.
xat_rg_collect_case_modes(Name, Dmodes, ResMap, Errs, Logs) ->
    case (Dmodes =:= nil orelse Dmodes =:= []) of
        true -> al_cons(xat_first_err(lists:reverse(Errs)), lists:reverse(Logs));
        false ->
            M = al_car(Dmodes),
            R = maps:get((Name ++ ":" ++ M), ResMap, nil),
            case (R =:= nil orelse R =:= []) of
                true ->
                    Me = ("regress " ++ Name ++ " [" ++ M ++ "]: missing worker result"),
                    xat_rg_collect_case_modes(Name, al_cdr(Dmodes), ResMap, al_cons(Me, Errs), Logs);
                false ->
                    xat_rg_collect_case_modes(
                        Name,
                        al_cdr(Dmodes),
                        ResMap,
                        al_cons(al_car(R), Errs),
                        case al_null(al_cdr(R)) of
                            true -> Logs;
                            false -> al_cons(al_cdr(R), Logs)
                        end
                    )
            end
    end.

%% Tally passed regression specs, print per-case diagnostic lines, and concatenate all errors in deterministic spec order.
% !caps: !io
xat_rg_finish_specs(Specs, ResMap, Qemu, Npass, Errs) ->
    case (Specs =:= nil orelse Specs =:= []) of
        true -> [Npass, Errs];
        false ->
            Sp = al_car(Specs),
            Name = al_at(Sp, 1),
            Modes = al_at(Sp, 3),
            PrepErr = al_at(Sp, 7),
            case (not (PrepErr =:= nil orelse PrepErr =:= [])) of
                true ->
                    xat_rg_finish_specs(
                        al_cdr(Specs),
                        ResMap,
                        Qemu,
                        Npass,
                        (Errs ++ case (Errs =:= "") of
                            true -> "";
                            false -> "\n"
                        end ++ PrepErr)
                    );
                false ->
                    Dmodes = xat_rg_display_modes(Modes, Qemu),
                    Res = xat_rg_collect_case_modes(Name, Dmodes, ResMap, nil, nil),
                    E = al_car(Res),
                    _P = xat_rg_print_lines(al_cdr(Res)),
                    case (E =:= nil orelse E =:= []) of
                        true -> xat_rg_finish_specs(al_cdr(Specs), ResMap, Qemu, al_wrap((Npass + 1)), Errs);
                        false ->
                            xat_rg_finish_specs(
                                al_cdr(Specs),
                                ResMap,
                                Qemu,
                                Npass,
                                (Errs ++ case (Errs =:= "") of
                                    true -> "";
                                    false -> "\n"
                                end ++ E)
                            )
                    end
            end
    end.

%% True iff any prepared regression case lists the `notc` mode (whose AArch64 builds need qemu-aarch64).
xat_rg_any_notc_p(Specs) ->
    case (Specs =:= nil orelse Specs =:= []) of
        true -> nil;
        false -> case al_truthy(xat_rg_has(al_at(al_car(Specs), 3), "notc")) of
            true -> true;
            false -> xat_rg_any_notc_p(al_cdr(Specs))
        end
    end.

%% Aggregate Phase 23 results in deterministic sorted order, printing [SKIP] / lines / [PASS].
% !caps: (!io !fs)
xat_rg_aggregate(Prep, ResMap, Td, T0) ->
    Specs = al_at(Prep, 1),
    Qemu = al_at(Prep, 3),
    _Qsk = case (Qemu =:= "") of
        true -> xat_skip("qemu-aarch64", "regress a64", Td);
        false -> nil
    end,
    _Nsk = case ((Qemu =:= "") andalso al_truthy(xat_rg_any_notc_p(Specs))) of
        true -> xat_skip("qemu-aarch64", "regress notc a64", Td);
        false -> nil
    end,
    Res = xat_rg_finish_specs(Specs, ResMap, Qemu, 0, ""),
    N = al_car(Res),
    Errs = al_nth(1, Res),
    case (not (Errs =:= "")) of
        true -> Errs;
        false -> case (N =:= 0) of
            true -> "Regress: 0 cases passed";
            false -> xat_pass(
                T0,
                "Regress",
                (al_str(N) ++ " tests/regress cases (-O1/-O2/GC64K/eval + a64/notc per header) OK")
            )
        end
    end.

%% Ordered list of evicted compiler selftest modules for Phase 23 regress tests.
% local
xat_rg_selftest_modules() ->
    [
        "tests/compiler/selftest/xa_air_selftest.aln",
        "tests/compiler/selftest/xa_air_opt_selftest_a.aln",
        "tests/compiler/selftest/xa_air_opt_selftest_b.aln",
        "tests/compiler/selftest/xa_air_opt_selftest_c.aln",
        "tests/compiler/selftest/xa_air_opt_selftest_d.aln",
        "tests/compiler/selftest/xa_air_ra_rt_selftest.aln",
        "tests/compiler/selftest/xa_be_x64_selftest_a.aln",
        "tests/compiler/selftest/xa_be_x64_selftest_b.aln",
        "tests/compiler/selftest/xa_be_a64_selftest_a.aln",
        "tests/compiler/selftest/xa_be_a64_selftest_b.aln",
        "tests/compiler/selftest/xa_be_wasm_selftest.aln",
        "tests/compiler/selftest/xa_be_misc_selftest.aln",
        "tests/compiler/selftest/xa_be_leaf_fixtures.aln",
        "tests/compiler/selftest/xa_be_leaf_tests.aln",
        "tests/compiler/selftest/xa_be_leaf_tests_b.aln",
        "tests/compiler/selftest/xa_be_leaf_tests_c.aln",
        "tests/compiler/selftest/xa_acr_selftest.aln"
    ].

%% Return the mtime (seconds) of path via guarded sys-stat, or -1 if absent/unreadable.
% local
% !caps: (!fs-ro !try)
xat_rg_path_mtime(Path) ->
    R = al_try(fun() -> sys_stat(Path) end),
    St = case (al_at(R, 0) =:= ok) of
        true -> al_at(R, 1);
        false -> nil
    end,
    case (St =:= nil orelse St =:= []) of
        true -> -1;
        false -> al_nth(1, St)
    end.

%% True when every path in inputs exists and has mtime strictly older than bin-mt.
% local
% !caps: (!fs-ro !try)
xat_rg_inputs_older_p(Inputs, BinMt) ->
    case (Inputs =:= nil orelse Inputs =:= []) of
        true -> true;
        false ->
            Mt = xat_rg_path_mtime(al_car(Inputs)),
            case ((Mt < 0) orelse (Mt >= BinMt)) of
                true -> nil;
                false -> xat_rg_inputs_older_p(al_cdr(Inputs), BinMt)
            end
    end.

%% Concatenate files with newline separators into one string.
% local
% !caps: !fs-ro
xat_rg_concat_files(Files, Acc) ->
    case (Files =:= nil orelse Files =:= []) of
        true ->
            Joined = string_join(lists:reverse(Acc), "\n"),
            N = al_len(Joined),
            case ((N > 0) andalso (al_at(Joined, al_wrap((N - 1))) =:= 10)) of
                true -> Joined;
                false -> (Joined ++ "\n")
            end;
        false -> xat_rg_concat_files(al_cdr(Files), al_cons(read_file(al_car(Files)), Acc))
    end.

%% True iff any prepared regression case's source references alien-compiler-selftest.
% local
% !caps: (!fs-ro !try)
xat_rg_specs_need_selftest_p(Specs) ->
    case (Specs =:= nil orelse Specs =:= []) of
        true -> nil;
        false ->
            Lp = al_at(al_car(Specs), 2),
            R = al_try(fun() -> read_file(Lp) end),
            case ((al_at(R, 0) =:= ok) andalso al_truthy(xat_contains(al_at(R, 1), "alien-compiler-selftest"))) of
                true -> true;
                false -> xat_rg_specs_need_selftest_p(al_cdr(Specs))
            end
    end.

%% Strip trailing '/' characters from path (preserving root "/").
% local
xat_rg_rstrip_slash(S) ->
    N = al_len(S),
    case ((N > 1) andalso (al_at(S, al_wrap((N - 1))) =:= 47)) of
        true -> xat_rg_rstrip_slash(al_sub(S, 0, al_wrap((N - 1))));
        false -> S
    end.

%% Derive the repository root from cfg's "dir" (defaulting to "." when dir is "src" or "src/").
% local
xat_rg_repo_root(SrcDir) ->
    Clean = xat_rg_rstrip_slash(SrcDir),
    I = xat_last_slash(Clean, al_wrap((al_len(Clean) - 1))),
    case (I < 0) of
        true -> ".";
        false -> case (I =:= 0) of
            true -> "/";
            false -> al_sub(Clean, 0, I)
        end
    end.

%% Find the last '/' index in s at or before i, or -1 if absent.
% local
xat_last_slash(S, I) ->
    case (I < 0) of
        true -> -1;
        false -> case (al_at(S, I) =:= 47) of
            true -> I;
            false -> xat_last_slash(S, al_wrap((I - 1)))
        end
    end.

%% Trim trailing CR/LF characters from s.
% local
xat_rg_rstrip_nl(S) ->
    N = al_len(S),
    case ((N > 0) andalso
        ((al_at(S, al_wrap((N - 1))) =:= 10) orelse (al_at(S, al_wrap((N - 1))) =:= 13))) of
        true -> xat_rg_rstrip_nl(al_sub(S, 0, al_wrap((N - 1))));
        false -> S
    end.

%% Prefix every path in paths with repo root.
% local
xat_rg_prefix_paths(Repo, Paths) ->
    case (Paths =:= nil orelse Paths =:= []) of
        true -> nil;
        false -> al_cons(xat_path_join(Repo, al_car(Paths)), xat_rg_prefix_paths(Repo, al_cdr(Paths)))
    end.

%% Create an exclusive temporary file under dir with prefix using mktemp, or "" on failure.
% local
% !caps: !exec
xat_rg_mktemp(Dir, Pfx) ->
    R = sys_exec(["/bin/sh", "-c", "mktemp -- \"$1/$2.XXXXXX\"", "_", Dir, Pfx], ""),
    case (al_car(R) =:= 0) of
        true -> xat_rg_rstrip_nl(al_car(al_cdr(R)));
        false -> ""
    end.

%% Atomically rename src to dst via sys-rename (fails closed if dst is an existing directory).
% local
% !caps: (!fs !try)
xat_rg_rename_exact(Src, Dst) ->
    R = al_try(fun() -> sys_rename(Src, Dst) end),
    case (al_at(R, 0) =:= ok) of true -> al_at(R, 1); false -> nil end.

%% Atomic Make-free fallback build of build/alien-compiler-selftest for Phase 23.
% local
% !caps: (!io !fs !exec !try)
xat_rg_build_selftest_direct(Repo, Comp, Bin) ->
    Bdir = xat_path_join(Repo, "build"),
    AllDst = xat_path_join(Repo, "build/xa_compiler_selftest_all.aln"),
    TmpSrc = xat_rg_mktemp(Bdir, ".st_all"),
    TmpBin = xat_rg_mktemp(Bdir, ".st_bin"),
    case ((TmpSrc =:= "") orelse (TmpBin =:= "")) of
        true ->
            case (not (TmpSrc =:= "")) of
                true -> sys_exec(["/bin/rm", "-f", "--", TmpSrc], "");
                false -> nil
            end,
            case (not (TmpBin =:= "")) of
                true -> sys_exec(["/bin/rm", "-f", "--", TmpBin], "");
                false -> nil
            end,
            ("Regress: failed to create temp files under " ++ Bdir);
        false ->
            Files = xat_rg_prefix_paths(Repo, al_cons("src/xa_compiler_all.aln", xat_rg_selftest_modules())),
            _W = write_file(TmpSrc, xat_rg_concat_files(Files, nil)),
            Res = sys_exec(
                [Comp, "--call", "xa-compile-air-m4b-elf-packed", "--aln-file-arg", TmpSrc, "--out-elf", TmpBin],
                ""
            ),
            case (not (al_car(Res) =:= 0)) of
                true ->
                    sys_exec(["/bin/rm", "-f", "--", TmpSrc, TmpBin], ""),
                    ("Regress: failed to build " ++ Bin ++ ": " ++ al_car(al_cdr(Res)) ++ al_nth(2, Res));
                false ->
                    Cm = sys_exec(["/bin/chmod", "0755", TmpBin], ""),
                    OkCm = (al_car(Cm) =:= 0),
                    OkS = case al_truthy(OkCm) of
                        true -> xat_rg_rename_exact(TmpSrc, AllDst);
                        false -> nil
                    end,
                    OkB = case al_truthy(OkS) of
                        true -> xat_rg_rename_exact(TmpBin, Bin);
                        false -> nil
                    end,
                    case al_truthy(OkB) of
                        true -> "";
                        false ->
                            sys_exec(["/bin/rm", "-f", "--", TmpSrc, TmpBin], ""),
                            ("Regress: failed to install " ++ Bin ++ " (exact rename refused or chmod failed)")
                    end
            end
    end.

%% Ensure build/alien-compiler-selftest exists and is fresh on Linux when the selected corpus uses it, recording its
%% resolved path under td/selftest_compiler so out-of-checkout regress runs pass SELFTEST_COMPILER to child fixtures.
% local
% !caps: (!io !fs !exec !try)
xat_rg_ensure_selftest(Cfg, Comp, Specs, Td) ->
    Os = al_car(al_cdr(sys_exec(["uname", "-s"], ""))),
    EnvR = sys_exec(["printenv", "SELFTEST_COMPILER"], ""),
    Override = case (al_car(EnvR) =:= 0) of
        true -> xat_rg_rstrip_nl(al_car(al_cdr(EnvR)));
        false -> ""
    end,
    case (string_find(Os, "Darwin", 0) >= 0) of
        true -> "";
        false -> case (not al_truthy(xat_rg_specs_need_selftest_p(Specs))) of
            true -> "";
            false -> case (al_len(Override) > 0) of
                true -> write_file(xat_path_join(Td, "selftest_compiler"), Override),
                "";
                false -> Repo = xat_rg_repo_root(maps:get("dir", Cfg, nil)),
                Bin = xat_path_join(Repo, "build/alien-compiler-selftest"),
                StR = al_try(fun() -> sys_stat(Bin) end),
                St = case (al_at(StR, 0) =:= ok) of
                    true -> al_at(StR, 1);
                    false -> nil
                end,
                ExecP = ((not (St =:= nil orelse St =:= [])) andalso
                    (not al_truthy(al_nth(3, St))) andalso
                    (not ((al_nth(2, St) band 73) =:= 0))),
                BinMt = case al_truthy(ExecP) of
                    true -> al_nth(1, St);
                    false -> -1
                end,
                Inputs = al_cons(Comp, xat_rg_prefix_paths(Repo, al_cons("src/xa_compiler_all.aln", xat_rg_selftest_modules()))),
                Err = case ((BinMt > 0) andalso al_truthy(xat_rg_inputs_older_p(Inputs, BinMt))) of
                    true -> "";
                    false ->
                        Mk = sys_exec(["/bin/sh", "-c", "command -v make"], ""),
                        MkBin = case (al_car(Mk) =:= 0) of
                            true -> xat_rg_rstrip_nl(al_car(al_cdr(Mk)));
                            false -> ""
                        end,
                        case (al_len(MkBin) > 0) of
                            true ->
                                Br = sys_exec([MkBin, "-C", Repo, "-s", "build/alien-compiler-selftest"], ""),
                                case (al_car(Br) =:= 0) of
                                    true -> "";
                                    false -> ("Regress: make -C " ++ Repo ++ " -s build/alien-compiler-selftest failed: " ++ al_car(al_cdr(Br)) ++ al_nth(2, Br))
                                end;
                            false -> xat_rg_build_selftest_direct(Repo, Comp, Bin)
                        end
                end,
                case (Err =:= "") of
                    true ->
                        write_file(xat_path_join(Td, "selftest_compiler"), Bin),
                        "";
                    false -> Err
                end
            end
        end
    end.

%% Phase 23: run the `tests/regress/` corpus (sequentially or in parallel) across -O1, -O2, GC64K, eval and a64 modes.
% !caps: (!io !fs !net !exec !actors !try)
xat_run_regress(Cfg, Td) ->
    T0 = sys_time_ns(),
    Comp = maps:get("compiler", Cfg, nil),
    EvalBin = maps:get("eval", Cfg, nil),
    Jobs = maps:get("jobs", Cfg, nil),
    Prep = xat_rg_prepare(Cfg, Td),
    case (al_at(Prep, 0) =:= err) of
        true -> al_at(Prep, 1);
        false ->
            Units = al_at(Prep, 2),
            Qemu = al_at(Prep, 3),
            Nu = xat_list_len(Units),
            ResMap = case (Nu =:= 0) of
                true -> #{};
                false -> case (Jobs =< 1) of
                    true -> Dm = xat_dm_start(Comp, Td, "rg0"),
                    xat_rg_serial_loop(Units, Dm, Comp, EvalBin, Qemu, Td, #{});
                    false -> Nw = case (Jobs < Nu) of
                        true -> Jobs;
                        false -> Nu
                    end,
                    Pids = xat_rg_spawn_workers(self(), Comp, EvalBin, Qemu, Td, Nw, nil),
                    {values, Rem, Pend, Active} = xat_rg_dispatch_init(Pids, Units, 0, #{}),
                    xat_rg_pool_loop(Rem, Pend, Nw, #{}, Active)
                end
            end,
            xat_rg_aggregate(Prep, ResMap, Td, T0)
    end.

%% Construct the default test-runner configuration map (paths, jobs=16, all 24 phases).
xat_default_cfg() ->
    M = #{},
    M_1 = al_put(M, "dir", "src"),
    M_2 = al_put(M_1, "compiler", "build/alien-compiler"),
    M_3 = al_put(M_2, "eval", "build/alien-eval"),
    M_4 = al_put(M_3, "linker", "build/alien-link"),
    M_5 = al_put(M_4, "cli", "build/alien"),
    M_6 = al_put(M_5, "regress-dir", "tests/regress"),
    M_7 = al_put(M_6, "only", -1),
    M_8 = al_put(M_7, "jobs", 16),
    M_9 = al_put(M_8, "skip-bootstrap", nil),
    M_10 = al_put(M_9, "phases", nil),
    M_11 = al_put(M_10, "worker", nil),
    M_12 = al_put(M_11, "skip-out", ""),
    M_13 = al_put(M_12, "summary-out", ""),
    M_14 = al_put(M_13, "work-dir", ""),
    M_14.

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_div(A, B) when is_integer(A), is_integer(B), B =/= 0 ->
    Q = A div B,
    case (A rem B =/= 0) andalso ((A < 0) =/= (B < 0)) of
        true -> Q - 1;
        false -> Q
    end;
al_div(A, B) when is_float(A), is_float(B) ->
    A / B.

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

